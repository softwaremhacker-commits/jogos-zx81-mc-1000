/*
 * CATACOMBS MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do Catacombs (J.K. Greye,
 * Sinclair ZX81, 1981): sozinho nas catacumbas, o jogador explora
 * salas e passagens geradas ao acaso que vao se revelando (a
 * sombra do mapa cresce sobre o vazio inexplorado), com dois
 * numeros no topo - FORCA, que cai em tempo real parado ou
 * andando e so volta comendo comida (F) ou vencendo monstros, e
 * OURO ($), a pontuacao. Monstros por letra (O orc, T troll,
 * M minotauro, D dragao, P fantasma) perseguem e trocam golpes
 * automaticamente ao encostar; da para fugir, lutar andando
 * contra eles ou escavar a parede (fogo+direcao, custa forca).
 * Armadilhas prendem e ferem. Cada nivel tem saida (X, degraus
 * que monstro nao cruza) para o nivel seguinte, mais fundo e
 * com monstros mais fortes, ate 9 salas e 7 monstros; niveis
 * infinitos, sair vivo de cada um e o objetivo. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som do original foi
 * copiado. Sequencia 03 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01/02 (Mazogs/Centipede):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada, placar (ouro) espelhado em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada.
 *  - Tres variantes do mesmo fonte (fiel monocromatica E
 *    paralela colorida; masmorra de grade, entao a colorida sai
 *    em duas leituras):
 *    fiel-colorida SG6 (-DSG6): MC6847 em SG6, 64x48 elementos,
 *    porta 0x80 = 0x60 (CSS=0), cada celula da masmorra (32x21)
 *    e 2x2 elementos - a grade de blocos do ZX81 ja colorida:
 *    vazio inexplorado azul, chao preto, parede vermelha,
 *    jogador e ouro amarelos, comida e monstro verdes, saida
 *    xadrez amarelo. Placar em letras de bloco (A/S global na
 *    porta 0x80: nada de texto misturado com blocos). EMU1000
 *    so renderiza SG4; a SG6 e conferida em harness proprio.
 *    SG4 (64x32) descartado: achataria as 21 fileiras + HUD.
 *    monocromatica fiel (-DMONO): RG6/HGR 256x192, porta
 *    0x80 = 0x9E (CSS=1 branco/preto), como no ZX81: vazio
 *    inexplorado branco, salas pretas reveladas, parede
 *    pontilhada, letras F/$/O/T/M/D/P/X em branco.
 *    colorida CG6 (padrao): 128x192, 4 cores CSS=0, porta
 *    0x80 = 0x98: vazio azul, chao verde, parede vermelha,
 *    jogador/ouro/comida/saida amarelos, monstro vermelho.
 *  - Grade logica 128x192, celulas 4x8 sob HUD de 24 px,
 *    desenho incremental (so celula que muda e redesenhada).
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura.
 *    Joystick 1 em paralelo a linha Y1. Quem comeca escolhe:
 *    fogo = joystick, M/espaco = teclado (nao misturar: o Q e
 *    o "baixo" do joystick). IRQ propria de 368 Hz.
 *
 * Controles: O/P esquerda/direita, Q sobe, A desce (teclado) ou
 * joystick; combinacoes dao as 8 direcoes (diagonais, como as
 * teclas 1-8 do original). M/espaco ou fogo + direcao escava a
 * parede (o SHIFT+5-8 do original). Andar contra o monstro luta.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     4              /* elemento apagado: preto */
#define C_HILITE 1
#elif !defined(MONO)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     2              /* fundo azul */
#define C_HILITE 1
#else
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define C_GREEN  0
#define C_YELLOW 0
#define C_BLUE   0
#define C_RED    0
#define C_BG     1
#define C_HILITE 1              /* detalhe branco na tinta */
#endif

#define HUD_H    24
#define COLS     32
#define ROWS     21
#define CELL_W   4
#define CELL_H   8
#define FIELD_Y  HUD_H
#define MAXMON   8
#if defined(SG6)
#define COL_UNEXP 2
#define COL_FLOOR 4
#define COL_WALL  3
#define COL_PLAYER 1
#define COL_MON   0
#define COL_FOOD  0
#define COL_GOLD  1
#define COL_EXIT  1
#define COL_TRAP  3
#elif defined(MONO)
#define COL_UNEXP 1
#define COL_FLOOR 0
#define COL_WALL  0
#define COL_PLAYER 1
#define COL_MON   1
#define COL_FOOD  1
#define COL_GOLD  1
#define COL_EXIT  1
#define COL_TRAP  1
#else
#define COL_UNEXP 2
#define COL_FLOOR 0
#define COL_WALL  3
#define COL_PLAYER 1
#define COL_MON   3
#define COL_FOOD  1
#define COL_GOLD  1
#define COL_EXIT  1
#define COL_TRAP  3
#endif

static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);
#ifdef SG6
static unsigned char *sg_target;
static void sg_plot_el(int ex, int ey, unsigned char c);
static void sg_text_el(int ex, int ey, const char *str,
                       unsigned char c, int scale);
static void sg_text_el_c(int ex, int ey, const char *str,
                         unsigned char c);
static void sg_num_el(int ex, int ey, unsigned int value,
                      int digits, unsigned char c);
#endif

#ifndef SG6
/* plot/rect_fast em assembly, reaproveitados do Freeway v2.
 * Servem as duas variantes: no RG6 cada pixel logico ocupa os
 * mesmos 2 bits (dobrado na horizontal), entao bx, deslocamento
 * e tabelas de mascara sao identicos; mudam so o padrao de
 * preenchimento (cor 2bpp x branco/preto) e o plot. */
#asm
_plot:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor
    and 3
    ld (plot_c),a
    ld l,(ix+6)         ; y
    ld h,(ix+7)
    ld (plot_y),hl
    ld l,(ix+8)         ; x
    ld h,(ix+9)
    ld (plot_x),hl
    pop ix
plot_core:
    ld hl,(plot_x)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 128
    ret nc
    ld hl,(plot_y)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 192
    ret nc
    ; p = $8000 + y*32 + x/4
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(plot_x)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
#ifdef MONO
    ; mascara = $C0 >> ((x&3)*2); cor 1 acende, 0 apaga os 2 bits
    ld a,(plot_x)
    and 3
    add a,a
    ld b,a
    ld a,$C0
    inc b
plot_msh:
    dec b
    jr z,plot_mdone
    srl a
    jr plot_msh
plot_mdone:
    ld b,a
    ld a,(plot_c)
    or a
    jr z,plot_off
    ld a,b
    or (hl)
    ld (hl),a
    ret
plot_off:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
    ret
#else
    ; shift = 6 - (x&3)*2 ; mascara = 3<<shift ; padrao = cor<<shift
    ld a,(plot_x)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,3
    ld c,a
    ld a,(plot_c)
    inc b
plot_shift:
    dec b
    jr z,plot_done
    sla c
    sla a
    jr plot_shift
plot_done:
    ld b,a              ; padrao
    ld a,c
    cpl
    and (hl)
    or b
    ld (hl),a
    ret
#endif
plot_x: dw 0
plot_y: dw 0
plot_c: db 0

rect_set_pat:
#ifdef MONO
    or a
    ld a,0
    jr z,rect_pat_done
    ld a,$FF
rect_pat_done:
    ld (rect_pat),a
    ret
#else
    and 3
    ld b,a
    rlca
    rlca
    or b
    rlca
    rlca
    or b
    rlca
    rlca
    or b
    ld (rect_pat),a
    ret
#endif

; span_small: retangulo pequeno com y/h ja validos; recorta so x.
; Entrada: span_x (dw, com sinal), span_y/w/h (db), rect_pat.
span_small:
    ld hl,(span_x)
    bit 7,h
    jr z,span_xok
    ld a,(span_w)
    ld e,a
    ld d,0
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld a,l
    ld (span_w),a
    ld hl,0
    ld (span_x),hl
span_xok:
    ld a,(span_x)
    cp 128
    ret nc
    ld b,a
    ld a,(span_w)
    or a
    ret z
    add a,b
    cp 129
    jr c,span_wok
    ld a,128
    sub b
    ld (span_w),a
span_wok:
    ld a,(span_x)
    ld b,a
    ld a,(span_w)
    add a,b
    dec a
    ld (span_x2),a
    ld a,b
    srl a
    srl a
    ld (span_bx),a
    ld a,(span_x2)
    srl a
    srl a
    ld c,a
    ld a,(span_bx)
    ld b,a
    ld a,c
    sub b
    ld (span_n),a
    ld a,(span_x)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m1tab
    add hl,de
    ld a,(hl)
    ld (rect_m1v),a
    ld a,(span_x2)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m2tab
    add hl,de
    ld a,(hl)
    ld (rect_m2v),a
    ld a,(rect_m1v)
    ld b,a
    cpl
    ld (rect_nm1),a
    ld a,(rect_pat)
    and b
    ld (rect_pat1),a
    ld a,(rect_m2v)
    ld b,a
    cpl
    ld (rect_nm2),a
    ld a,(rect_pat)
    and b
    ld (rect_pat2),a
    ld a,(rect_m1v)
    ld b,a
    ld a,(rect_m2v)
    and b
    ld b,a
    cpl
    ld (rect_nm),a
    ld a,(rect_pat)
    and b
    ld (rect_patm),a
    ld a,(span_y)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(span_bx)
    ld e,a
    ld d,0
    add hl,de
    ld a,(span_h)
    ld (span_rows),a
span_row:
    push hl
    ld a,(span_n)
    or a
    jr z,span_single
    ld a,(rect_nm1)
    and (hl)
    ld b,a
    ld a,(rect_pat1)
    or b
    ld (hl),a
    inc hl
    ld a,(span_n)
    dec a
    jr z,span_last
    ld b,a
    ld a,(rect_pat)
span_mid:
    ld (hl),a
    inc hl
    djnz span_mid
span_last:
    ld a,(rect_nm2)
    and (hl)
    ld b,a
    ld a,(rect_pat2)
    or b
    ld (hl),a
    jr span_next
span_single:
    ld a,(rect_nm)
    and (hl)
    ld b,a
    ld a,(rect_patm)
    or b
    ld (hl),a
span_next:
    pop hl
    ld de,32
    add hl,de
    ld a,(span_rows)
    dec a
    ld (span_rows),a
    jr nz,span_row
    ret
rect_pat: db 0
rect_pat1: db 0
rect_pat2: db 0
rect_patm: db 0
rect_m1v: db 0
rect_m2v: db 0
rect_nm1: db 0
rect_nm2: db 0
rect_nm: db 0
span_m1tab: db $FF,$3F,$0F,$03
span_m2tab: db $C0,$F0,$FC,$FF
span_x: dw 0
span_y: db 0
span_w: db 0
span_h: db 0
span_bx: db 0
span_x2: db 0
span_n: db 0
span_rows: db 0

_rect_fast:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    call rect_set_pat
    ld a,(ix+6)
    ld (span_h),a
    ld a,(ix+8)
    ld (span_w),a
    ld a,(ix+10)
    ld (span_y),a
    ld l,(ix+12)
    ld h,(ix+13)
    ld (span_x),hl
    pop ix
    jp span_small
#endasm

#endif /* !SG6: plot/rect_fast em assembly */
#ifdef SG6
/* ---------- desenho SG6: elementos 64x48, celula 2x3 ----------
 * Byte da celula: D7:D6 = cor (CSS=0), D5:D4 = par de cima,
 * D3:D2 = par do meio, D1:D0 = par de baixo; no par, o bit alto
 * e o elemento da esquerda. Elemento apagado = preto.
 * Coordenadas logicas 128x192 mapeiam ex = x/2, ey = y/4. */
static const unsigned int sg_row_off[48] = {
    0,0,0,32,32,32,64,64,64,96,96,96,128,128,128,160,160,160,
    192,192,192,224,224,224,256,256,256,288,288,288,320,320,320,
    352,352,352,384,384,384,416,416,416,448,448,448,480,480,480
};
/* mascara do elemento (esquerda, direita) por linha de elementos */
static const unsigned char sg_mask[48][2] = {
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01}
};

/* sg_plot_el em assembly: o C do sccz80 e lento demais para
 * ser chamado por elemento (titulo levava segundos) */
#asm
_sg_plot_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+9)         ; ex alto
    or a
    jr nz,sgpe_ret
    ld a,(ix+8)         ; ex
    cp 64
    jr nc,sgpe_ret
    ld b,a
    ld a,(ix+7)         ; ey alto
    or a
    jr nz,sgpe_ret
    ld a,(ix+6)         ; ey
    cp 48
    jr nc,sgpe_ret
    ld c,a
    ld l,c
    ld h,0
    add hl,hl
    ld de,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,(_sg_target)
    add hl,de
    ld a,b
    srl a
    ld e,a
    ld d,0
    add hl,de           ; hl = celula
    push hl
    ld l,c
    ld h,0
    add hl,hl
    ld a,b
    and 1
    ld e,a
    ld d,0
    add hl,de
    ld de,_sg_mask
    add hl,de
    ld b,(hl)           ; mascara do elemento
    pop hl
    ld a,(ix+4)         ; cor
    cp 4
    jr nc,sgpe_clear
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a             ; cor << 6
    or b
    ld b,a
    ld a,(hl)
    and $3F
    or b
    ld (hl),a
    jr sgpe_ret
sgpe_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
sgpe_ret:
    pop ix
    ret
#endasm

static void plot(int x, int y, unsigned char c)
{
    sg_plot_el(x >> 1, y >> 2, c);
}

static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
    int ex, ey, ex1, ex2, ey2;
    if (w <= 0 || h <= 0)
        return;
    ex1 = x >> 1; ey = y >> 2;
    ex2 = (x + w - 1) >> 1; ey2 = (y + h - 1) >> 2;
    if (ex1 < 0) ex1 = 0;
    if (ey < 0) ey = 0;
    if (ex2 > 63) ex2 = 63;
    if (ey2 > 47) ey2 = 47;
    for (; ey <= ey2; ey++) {
        unsigned char *row = sg_target + sg_row_off[ey];
        const unsigned char *mr = sg_mask[ey];
        for (ex = ex1; ex <= ex2; ex++) {
            unsigned char *p = row + (ex >> 1);
            unsigned char bit = mr[ex & 1];
            if (c >= 4)
                *p &= (unsigned char)~bit;
            else
                *p = (unsigned char)((*p & 0x3F) | (c << 6) | bit);
        }
    }
}
#endif
struct glyph { char ch; unsigned char rows[5]; };
static const struct glyph font[] = {
    {' ', {0,0,0,0,0}},
    {'0', {7,5,5,5,7}}, {'1', {2,6,2,2,7}}, {'2', {7,1,7,4,7}},
    {'3', {7,1,3,1,7}}, {'4', {5,5,7,1,1}}, {'5', {7,4,7,1,7}},
    {'6', {7,4,7,5,7}}, {'7', {7,1,2,2,2}}, {'8', {7,5,7,5,7}},
    {'9', {7,5,7,1,7}},
    {'A', {2,5,7,5,5}}, {'C', {3,4,4,4,3}},
    {'D', {6,5,5,5,6}}, {'E', {7,4,6,4,7}}, {'F', {7,4,6,4,4}},
    {'G', {3,4,5,5,3}}, {'H', {5,5,7,5,5}}, {'I', {7,2,2,2,7}},
    {'L', {4,4,4,4,7}},
    {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}}, {'O', {2,5,5,5,2}},
    {'P', {6,5,6,4,4}}, {'Q', {2,5,5,6,3}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'V', {5,5,5,5,2}}, {'Y', {5,5,2,2,2}}, {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}}, {'U', {5,5,5,5,7}}, {':', {0,2,0,2,0}},
    {'B', {6,5,6,5,6}}, {'J', {7,1,1,5,2}}, {'K', {5,5,6,5,5}},
    {'W', {5,5,7,7,5}}, {'X', {5,5,2,5,5}}, {'Z', {7,1,2,4,7}}, {'$', {3,6,2,3,6}},
    {'*', {5,2,7,2,5}}, {'+', {0,2,7,2,0}},
    {0, {0,0,0,0,0}}
};

static void draw_text(int x, int y, const char *s, unsigned char c, int scale)
{
    int r, col;
    const struct glyph *g;
    for (; *s; s++) {
        g = font;
        while (g->ch && g->ch != *s) g++;
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g->rows[r] & (4 >> col)) {
                    if (scale == 1)
                        plot(x + col, y + r, c);
                    else
                        rect_fast(x + col * scale, y + r * scale,
                             scale, scale, c);
                }
        x += 4 * scale;
    }
}

static int text_w(const char *s, int scale)
{
    return (int)strlen(s) * 4 * scale - scale;
}

static void draw_text_c(int y, const char *s, unsigned char c, int scale)
{
    draw_text((128 - text_w(s, scale)) / 2, y, s, c, scale);
}

static void draw_num(int x, int y, unsigned int value, int digits, unsigned char c)
{
    char buf[6];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c, 1);
}


static void blit_sprite(int x, int y, int wb, int h,
                        const unsigned char *spr, int mirror);
#ifndef SG6
#asm
_blit_sprite:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; mirror
    ld (bs_mirror),a
    ld l,(ix+6)         ; spr
    ld h,(ix+7)
    ld (bs_spr),hl
    ld a,(ix+8)         ; h
    ld (bs_h),a
    ld a,(ix+10)        ; wb
    ld (bs_wb),a
    ld l,(ix+12)        ; y
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(ix+14)        ; x
    ld b,a
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld (bs_dst),hl
    ld a,b
    and 3
    add a,a
    ld (bs_shift),a
    pop ix
bs_row:
    xor a
    ld (bs_pm),a
    ld (bs_pd),a
    ld (bs_col),a
bs_col_loop:
    xor a
    ld (bs_m),a
    ld (bs_d),a
    ld a,(bs_col)
    ld b,a
    ld a,(bs_wb)
    cp b
    jr z,bs_have
    jr c,bs_have
    ld a,(bs_mirror)
    or a
    jr z,bs_idx_ok
    ld a,(bs_wb)
    dec a
    sub b
    ld b,a
bs_idx_ok:
    ld a,b
    add a,a
    ld e,a
    ld d,0
    ld hl,(bs_spr)
    add hl,de
    ld a,(hl)
    ld (bs_m),a
    inc hl
    ld a,(hl)
    ld (bs_d),a
    ld a,(bs_mirror)
    or a
    jr z,bs_have
    ld a,(bs_m)
    call bs_mirror_byte
    ld (bs_m),a
    ld a,(bs_d)
    call bs_mirror_byte
    ld (bs_d),a
bs_have:
    ld a,(bs_shift)
    or a
    jr z,bs_noshift
    ld b,a
    ld a,(bs_m)
    call bs_shr
    ld c,a
    ld a,(bs_shift)
    ld b,a
    ld a,8
    sub b
    ld b,a
    ld a,(bs_pm)
    call bs_shl
    or c
    ld (bs_om),a
    ld a,(bs_shift)
    ld b,a
    ld a,(bs_d)
    call bs_shr
    ld c,a
    ld a,(bs_shift)
    ld b,a
    ld a,8
    sub b
    ld b,a
    ld a,(bs_pd)
    call bs_shl
    or c
    ld (bs_od),a
    jr bs_write
bs_noshift:
    ld a,(bs_m)
    ld (bs_om),a
    ld a,(bs_d)
    ld (bs_od),a
bs_write:
    ld a,(bs_om)
    or a
    jr z,bs_next
    ld hl,(bs_dst)
    ld a,(bs_col)
    ld e,a
    ld d,0
    add hl,de
    ld a,(bs_om)
    cpl
    and (hl)
    ld b,a
    ld a,(bs_od)
    or b
    ld (hl),a
bs_next:
    ld a,(bs_m)
    ld (bs_pm),a
    ld a,(bs_d)
    ld (bs_pd),a
    ld a,(bs_col)
    inc a
    ld (bs_col),a
    ld b,a
    ld a,(bs_wb)
    cp b
    jp nc,bs_col_loop
    ld hl,(bs_spr)
    ld a,(bs_wb)
    add a,a
    ld e,a
    ld d,0
    add hl,de
    ld (bs_spr),hl
    ld hl,(bs_dst)
    ld de,32
    add hl,de
    ld (bs_dst),hl
    ld a,(bs_h)
    dec a
    ld (bs_h),a
    jp nz,bs_row
    ret
bs_mirror_byte:
#ifdef MONO
    ; RG6 1bpp: reversao completa dos bits do byte
    ld b,8
    ld c,a
    xor a
bs_mir_bit:
    sla c
    rra
    djnz bs_mir_bit
    ret
#else
    ld b,a
    srl a
    srl a
    and $33
    ld c,a
    ld a,b
    sla a
    sla a
    and $CC
    or c
    rlca
    rlca
    rlca
    rlca
    ret
#endif
bs_shr:
    srl a
    djnz bs_shr
    ret
bs_shl:
    sla a
    djnz bs_shl
    ret
bs_dst: dw 0
bs_spr: dw 0
bs_wb: db 0
bs_h: db 0
bs_shift: db 0
bs_mirror: db 0
bs_col: db 0
bs_m: db 0
bs_d: db 0
bs_pm: db 0
bs_pd: db 0
bs_om: db 0
bs_od: db 0
#endasm
#endif /* !SG6: blit em assembly */

#ifdef SG6
/* letras de bloco: glifo 3x5 da fonte, 1 elemento por pixel
 * (scale multiplica o bloco de cada pixel do glifo) */
static void sg_text_el_sp(int ex, int ey, const char *str,
                          unsigned char c, int scale, int spacing)
{
    int r, col, dx, dy;
    const struct glyph *g;
    for (; *str; str++) {
        g = font;
        while (g->ch && g->ch != *str) g++;
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g->rows[r] & (4 >> col)) {
                    int bx = ex + col * scale;
                    int by = ey + r * scale;
                    for (dy = 0; dy < scale; dy++)
                        for (dx = 0; dx < scale; dx++)
                            sg_plot_el(bx + dx, by + dy, c);
                }
        ex += spacing * scale;
    }
}

static void sg_text_el(int ex, int ey, const char *str,
                       unsigned char c, int scale)
{
    sg_text_el_sp(ex, ey, str, c, scale, 4);
}

/* compacto: glifos encostados, para linhas longas do titulo */
static void sg_text_el_c(int ex, int ey, const char *str,
                         unsigned char c)
{
    sg_text_el_sp(ex, ey, str, c, 1, 3);
}

static void sg_num_el(int ex, int ey, unsigned int value,
                      int digits, unsigned char c)
{
    char buf[6];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    sg_text_el(ex, ey, buf, c, 1);
}
#endif
#define AY_MIXER 0x5C
/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08 */
static unsigned char scan_line(unsigned char latch)
{
    z80_outp(0x20, 7);
    z80_outp(0x60, AY_MIXER);
    z80_outp(0x20, 14);
    z80_outp(0x60, latch);
    z80_outp(0x20, 15);
    return (unsigned char)~z80_inp(0x40);
}

int control_joystick_mode;
static int input_fire_joy;
static int input_fire_key;

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    {
        static const unsigned char keys[4][3] = {
            {0x7F, 0x02, MOVE_LEFT},   /* O */
            {0xFE, 0x04, MOVE_RIGHT},  /* P */
            {0xDF, 0x02, MOVE_FIRE},   /* M */
            {0xEF, 0x08, MOVE_FIRE}    /* espaco */
        };
        int i;
        input_fire_key = 0;
        for (i = 0; i < 4; i++)
            if (scan_line(keys[i][0]) & keys[i][1]) {
                input |= keys[i][2];
                if (keys[i][2] == MOVE_FIRE)
                    input_fire_key = 1;
            }
    }
    if (input_fire_key) input |= MOVE_FIRE;
    return input;
}


/* IRQ propria de 368 Hz, sem encadear a da ROM */
volatile unsigned int ticks;
static unsigned int next_frame;

extern void tick_isr(void);
#asm
_tick_isr:
    push    hl
    ld      hl, (_ticks)
    inc     hl
    ld      (_ticks), hl
    pop     hl
    ei
    reti
#endasm

static void frame_wait(void)
{
    unsigned int guard = 0;
    next_frame += 12;                   /* ~30 fps */
    if ((int)(ticks - next_frame) > 12)
        next_frame = ticks;
    while ((int)(ticks - next_frame) < 0) {
        if (++guard > 20000U) {
            next_frame = ticks;
            break;
        }
    }
}




/* ---------------- som (AY-3-8910) ----------------
 * Canal A: efeitos. Ruido no canal C.
 * Mixer 0x5C: IOA saida (bit6=1), IOB entrada (bit7=0), tom A
 * ligado, tons B/C desligados, ruido so no C. A varredura da
 * matriz reescreve este mesmo valor no reg7. */
static int sfx_frames;
static int sfx_kind; /*1 tiro 2 segmento 3 cogumelo 4 morte
                        5 bicho 6 fase limpa 7 vida extra*/

static void ay_write(unsigned char reg, unsigned char val)
{
    z80_outp(0x20, reg);
    z80_outp(0x60, val);
}

static void ay_tone(int chan, int period, int vol)
{
    ay_write((unsigned char)(chan * 2), (unsigned char)(period & 0xFF));
    ay_write((unsigned char)(chan * 2 + 1),
             (unsigned char)((period >> 8) & 0x0F));
    ay_write((unsigned char)(8 + chan), (unsigned char)vol);
}

static void ay_noise(int period, int vol)
{
    ay_write(6, (unsigned char)(period & 0x1F));
    ay_write(10, (unsigned char)vol);
}

static void ay_init(void)
{
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

static void sound_off(void)
{
    ay_tone(0, 0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

/* ---------------- efeitos sonoros (canal A + ruido no C) ----
 * 1 tiro, 2 segmento, 3 cogumelo, 4 morte, 5 bicho (aranha/
 * pulga/escorpiao), 6 fase limpa, 7 vida extra */
static void sfx_start(int kind)
{
    sfx_kind = kind;
    if (kind == 1) sfx_frames = 6;
    else if (kind == 2) sfx_frames = 10;
    else if (kind == 3) sfx_frames = 5;
    else if (kind == 4) sfx_frames = 45;
    else if (kind == 5) sfx_frames = 16;
    else if (kind == 6) sfx_frames = 60;
    else sfx_frames = 30;
}

static void sfx_tick(int dt)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames -= dt;
    if (sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    } else if (sfx_kind == 1) {
        ay_tone(0, 40 + (6 - sfx_frames) * 30, 9);       /* tiro */
    } else if (sfx_kind == 2) {
        ay_tone(0, 300 - sfx_frames * 20, 11);           /* segmento */
        ay_noise(6, 7);
    } else if (sfx_kind == 3) {
        ay_tone(0, 500, 8);                              /* cogumelo */
    } else if (sfx_kind == 4) {
        ay_tone(0, 80 + (45 - sfx_frames) * 16, 12);     /* morte */
        ay_noise(10, 9);
    } else if (sfx_kind == 5) {
        ay_tone(0, 191 - ((16 - sfx_frames) / 4) * 32, 11);
    } else if (sfx_kind == 6) {
        ay_tone(0, 255 - ((60 - sfx_frames) / 12) * 40, 11);
    } else {
        ay_tone(0, 127 - ((30 - sfx_frames) / 6) * 16, 11);
    }
}

/* ---------------- estado exposto (smoke le pelo .map) ------- */
int player_x, player_y;         /* celula do jogador */
int level_no;
unsigned int score;             /* = ouro acumulado */
unsigned int gold;
int strength;                   /* forca: vida que cai sem parar */
int lives;                      /* 1 enquanto vivo (padrao da casa) */
int deaths_count;
int levels_cleared;
int monsters_alive;
int mon_x[MAXMON], mon_y[MAXMON], mon_on[MAXMON];
int mon_hp[MAXMON], mon_type[MAXMON], mon_atk[MAXMON];
int food_count, gold_count, trap_count;
int explored_count;
int tunnels_dug, traps_sprung, kills, food_eaten, gold_taken;
int exit_x, exit_y, rooms_count;
int stuck;                      /* quadros preso numa armadilha */
unsigned char dungeon[ROWS * COLS]; /* 0 parede 1 chao 2 comida
                                       3 ouro 4 armadilha 5 saida */
unsigned char explored[(ROWS * COLS + 7) / 8]; /* bits: cabe em 16K */

static unsigned int hi_score;
static int rng_state;
static int frame_no;
static int move_timer, mon_timer, drain_timer, combat_timer;
static int hud_strength, hud_gold, hud_level;
static int room_x[9], room_y[9], room_w[9], room_h[9];
static const char mon_letter[5] = { 'O', 'T', 'M', 'D', 'P' };
/* O orc, T troll, M minotauro, D dragao, P fantasma */

static int rnd(int n)
{
    /* xorshift16 + mascara (sem divisao: gerar o nivel com
     * % do sccz80 levava segundos) */
    int mask = 1;
    int r;
    while (mask < n)
        mask = mask + mask;
    mask--;
    do {
        rng_state ^= rng_state << 7;
        rng_state ^= (unsigned int)rng_state >> 9;
        rng_state ^= rng_state << 8;
        r = (rng_state >> 8) & mask;
    } while (r >= n);
    return r;
}

static int iabs(int v) { return v < 0 ? -v : v; }

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 100 > 255 ? 255 : score / 100);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 100 > 255 ? 255 : hi_score / 100);
}

static int cell_at(int cx, int cy)
{
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return 0;
    return dungeon[cy * COLS + cx];
}

static int monster_at(int cx, int cy)
{
    int i;
    for (i = 0; i < MAXMON; i++)
        if (mon_on[i] && mon_x[i] == cx && mon_y[i] == cy)
            return i;
    return -1;
}

static int is_explored(int cx, int cy)
{
    int i = cy * COLS + cx;
    return (explored[i >> 3] >> (i & 7)) & 1;
}
static void set_explored(int cx, int cy)
{
    int i = cy * COLS + cx;
    explored[i >> 3] |= (unsigned char)(1 << (i & 7));
}

/* ---------------- desenho de celula (incremental) ----------- */
static void draw_cell(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = FIELD_Y + cy * CELL_H;
    int c, mi;
    char buf[2];
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return;
    if (!is_explored(cx, cy)) {
        rect_fast(x, y, CELL_W, CELL_H, COL_UNEXP);
        return;
    }
    c = dungeon[cy * COLS + cx];
    if (c == 0) {                       /* parede explorada */
        rect_fast(x, y, CELL_W, CELL_H, COL_WALL);
#ifndef SG6
        /* textura: pontos da cor do vazio/chao */
        plot(x + 1, y + 2, COL_UNEXP);
        plot(x + 2, y + 5, COL_UNEXP);
#endif
        return;
    }
    rect_fast(x, y, CELL_W, CELL_H, COL_FLOOR);
    buf[1] = 0;
    if (cx == player_x && cy == player_y) {
#ifdef SG6
        rect_fast(x, y, 4, 8, C_YELLOW);
        rect_fast(x + 2, y, 2, 4, C_BG);    /* cabeca: canto preto */
#else
        buf[0] = '*';
        draw_text(x, y + 1, buf, COL_PLAYER, 1);
#endif
        return;
    }
    mi = monster_at(cx, cy);
    if (mi >= 0) {
#ifdef SG6
        rect_fast(x, y, 4, 8, C_GREEN);
        rect_fast(x, y + 4, 2, 4, C_BG);    /* olhos: canto preto */
#else
        buf[0] = mon_letter[mon_type[mi]];
        draw_text(x, y + 1, buf, COL_MON, 1);
#endif
        return;
    }
    if (c == 2) {                       /* comida F */
#ifdef SG6
        rect_fast(x, y, 2, 8, C_GREEN);
        rect_fast(x + 2, y, 2, 4, C_GREEN);
#else
        draw_text(x, y + 1, "F", COL_FOOD, 1);
#endif
    } else if (c == 3) {                /* ouro $ */
#ifdef SG6
        rect_fast(x, y + 4, 4, 4, C_YELLOW);
#else
        draw_text(x, y + 1, "$", COL_GOLD, 1);
#endif
    } else if (c == 4) {                /* armadilha (ja revelada) */
#ifdef SG6
        rect_fast(x + 2, y + 4, 2, 4, C_RED);
#else
        draw_text(x, y + 1, "+", COL_TRAP, 1);
#endif
    } else if (c == 5) {                /* saida X / degraus */
#ifdef SG6
        rect_fast(x, y, 2, 4, C_YELLOW);
        rect_fast(x + 2, y + 4, 2, 4, C_YELLOW);
#else
        draw_text(x, y + 1, "X", COL_EXIT, 1);
#endif
    }
}

static void draw_hud(int force)
{
#ifdef SG6
    /* placar em letras de bloco: F=forca O=ouro N=nivel.
     * Sem texto misturado (A/S global). */
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 96);
        sg_text_el(0, 0, "F", C_GREEN, 1);
        sg_text_el(18, 0, "O", C_YELLOW, 1);
        sg_text_el(44, 0, "N", C_GREEN, 1);
        hud_strength = hud_gold = hud_level = -1;
    }
    if (strength != hud_strength) {
        hud_strength = strength;
        rect_fast(8, 0, 28, 20, C_BG);
        sg_num_el(4, 0, (unsigned int)(strength < 0 ? 0 : strength),
                  3, strength <= 25 ? C_RED : C_GREEN);
    }
    if ((int)gold != hud_gold) {
        hud_gold = (int)gold;
        rect_fast(44, 0, 40, 20, C_BG);
        sg_num_el(22, 0, gold, 5, C_YELLOW);
        mirror_score();
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(96, 0, 24, 20, C_BG);
        sg_num_el(48, 0, (unsigned int)level_no, 2, C_GREEN);
    }
    return;
#endif
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_BG);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
        draw_text(2, 2, "FORCA", C_GREEN, 1);
        draw_text(52, 2, "OURO", C_GREEN, 1);
        draw_text(96, 2, "NIVEL", C_GREEN, 1);
        draw_text(2, 12, "F COMIDA $ OURO X SAIDA", C_GREEN, 1);
        hud_strength = hud_gold = hud_level = -1;
    }
    if (strength != hud_strength) {
        int w;
        hud_strength = strength;
        rect_fast(24, 2, 16, 5, C_BG);
        draw_num(24, 2, (unsigned int)(strength < 0 ? 0 : strength),
                 3, strength <= 25 ? C_RED : C_YELLOW);
        /* barra de forca sob o numero */
        rect_fast(2, 8, 40, 2, C_BG);
        w = strength;
        if (w > 160) w = 160;
        if (w < 0) w = 0;
        rect_fast(2, 8, w / 4, 2, strength <= 25 ? C_RED : C_GREEN);
    }
    if ((int)gold != hud_gold) {
        hud_gold = (int)gold;
        rect_fast(70, 2, 22, 5, C_BG);
        draw_num(70, 2, gold, 5, C_YELLOW);
        mirror_score();
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(118, 2, 10, 5, C_BG);
        draw_num(118, 2, (unsigned int)level_no, 2, C_YELLOW);
    }
}

static void draw_scene(void)
{
    int cx, cy;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 96);          /* HUD preto */
    /* campo todo inexplorado azul (cor 2 = 0xBF por celula) */
    memset((void *)0x8060, 0xBF, 512 - 96);
#else
    /* campo todo inexplorado de uma vez; so o revelado desenha */
    rect_fast(0, FIELD_Y, 128, 192 - FIELD_Y, COL_UNEXP);
#endif
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            if (is_explored(cx, cy))
                draw_cell(cx, cy);
    draw_hud(1);
}

/* a sombra cresce: revela 5x5 ao redor do jogador */
static void reveal(void)
{
    int dx, dy, cx, cy;
    for (dy = -2; dy <= 2; dy++)
        for (dx = -2; dx <= 2; dx++) {
            cx = player_x + dx;
            cy = player_y + dy;
            if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
                continue;
            if (!is_explored(cx, cy)) {
                set_explored(cx, cy);
                explored_count++;
                draw_cell(cx, cy);
            }
        }
}

/* ---------------- geracao do nivel -------------------------- */
static void carve_corridor(int x1, int y1, int x2, int y2)
{
    int x = x1, y = y1;
    while (x != x2) {
        if (dungeon[y * COLS + x] == 0)
            dungeon[y * COLS + x] = 1;
        x += (x2 > x) ? 1 : -1;
    }
    while (y != y2) {
        if (dungeon[y * COLS + x] == 0)
            dungeon[y * COLS + x] = 1;
        y += (y2 > y) ? 1 : -1;
    }
    if (dungeon[y * COLS + x] == 0)
        dungeon[y * COLS + x] = 1;
}

static int place_item(int code, int min_dist)
{
    int guard = 0;
    while (guard < 600) {
        int cx, cy;
        guard++;
        cx = 1 + rnd(COLS - 2);
        cy = 1 + rnd(ROWS - 2);
        if (dungeon[cy * COLS + cx] != 1)
            continue;
        if (iabs(cx - player_x) + iabs(cy - player_y) < min_dist)
            continue;
        if (cx == exit_x && cy == exit_y)
            continue;
        dungeon[cy * COLS + cx] = (unsigned char)code;
        return 1;
    }
    return 0;
}

static void recount(void)
{
    int i;
    food_count = 0; gold_count = 0; trap_count = 0;
    monsters_alive = 0;
    for (i = 0; i < ROWS * COLS; i++) {
        if (dungeon[i] == 2) food_count++;
        else if (dungeon[i] == 3) gold_count++;
        else if (dungeon[i] == 4) trap_count++;
    }
    for (i = 0; i < MAXMON; i++)
        if (mon_on[i]) monsters_alive++;
}

static void setup_level(void)
{
    int i, j, cx, cy, best, d;
    memset(dungeon, 0, sizeof(dungeon));
    memset(explored, 0, sizeof(explored));
    explored_count = 0;
    rooms_count = 0;
    /* ate 9 salas sem sobreposicao (com respiro de 1) */
    for (i = 0; i < 240 && rooms_count < 9; i++) {
        int w = 4 + rnd(5);
        int h = 3 + rnd(3);
        int x = 1 + rnd(COLS - 1 - w);
        int y = 1 + rnd(ROWS - 1 - h);
        int ok = 1;
        for (j = 0; j < rooms_count; j++) {
            if (x - 1 < room_x[j] + room_w[j] &&
                x + w + 1 > room_x[j] &&
                y - 1 < room_y[j] + room_h[j] &&
                y + h + 1 > room_y[j])
                ok = 0;
        }
        if (!ok)
            continue;
        room_x[rooms_count] = x;
        room_y[rooms_count] = y;
        room_w[rooms_count] = w;
        room_h[rooms_count] = h;
        rooms_count++;
    }
    if (rooms_count < 2) {              /* rede de seguranca */
        rooms_count = 2;
        room_x[0] = 2; room_y[0] = 2; room_w[0] = 6; room_h[0] = 4;
        room_x[1] = 24; room_y[1] = 15; room_w[1] = 6; room_h[1] = 4;
    }
    for (i = 0; i < rooms_count; i++)
        for (cy = room_y[i]; cy < room_y[i] + room_h[i]; cy++)
            for (cx = room_x[i]; cx < room_x[i] + room_w[i]; cx++)
                dungeon[cy * COLS + cx] = 1;
    /* passagens ligando as salas em cadeia + um atalho */
    for (i = 1; i < rooms_count; i++)
        carve_corridor(room_x[i - 1] + room_w[i - 1] / 2,
                       room_y[i - 1] + room_h[i - 1] / 2,
                       room_x[i] + room_w[i] / 2,
                       room_y[i] + room_h[i] / 2);
    carve_corridor(room_x[rooms_count - 1] + room_w[rooms_count - 1] / 2,
                   room_y[rooms_count - 1] + room_h[rooms_count - 1] / 2,
                   room_x[0] + room_w[0] / 2,
                   room_y[0] + room_h[0] / 2);
    player_x = room_x[0] + room_w[0] / 2;
    player_y = room_y[0] + room_h[0] / 2;
    /* saida na sala mais longe da entrada */
    best = 0; d = -1;
    for (i = 0; i < rooms_count; i++) {
        int dd = iabs(room_x[i] + room_w[i] / 2 - player_x) +
                 iabs(room_y[i] + room_h[i] / 2 - player_y);
        if (dd > d) { d = dd; best = i; }
    }
    exit_x = room_x[best] + room_w[best] / 2;
    exit_y = room_y[best] + room_h[best] / 2;
    if (exit_x == player_x && exit_y == player_y)
        exit_x++;
    dungeon[exit_y * COLS + exit_x] = 5;
    for (i = 0; i < 4; i++) place_item(2, 3);   /* comida */
    for (i = 0; i < 5; i++) place_item(3, 3);   /* ouro */
    for (i = 0; i < 3; i++) place_item(4, 4);   /* armadilhas */
    /* ate 7 monstros (+ fantasma nos niveis fundos) */
    for (i = 0; i < MAXMON; i++)
        mon_on[i] = 0;
    {
        int want = 3 + level_no;
        int placed = 0, guard = 0;
        if (want > 7) want = 7;
        while (placed < want && guard < 800) {
            int t;
            guard++;
            cx = 1 + rnd(COLS - 2);
            cy = 1 + rnd(ROWS - 2);
            if (dungeon[cy * COLS + cx] != 1)
                continue;
            if (iabs(cx - player_x) + iabs(cy - player_y) < 8)
                continue;
            if (monster_at(cx, cy) >= 0)
                continue;
            t = rnd(4);
            if (level_no >= 3 && placed == want - 1)
                t = 4;                  /* fantasma atravessa parede */
            mon_on[placed] = 1;
            mon_x[placed] = cx;
            mon_y[placed] = cy;
            mon_type[placed] = t;
            mon_hp[placed] = 14 + t * 8 + level_no * 3;
            mon_atk[placed] = 2 + t + level_no / 2;
            placed++;
        }
    }
    move_timer = 0;
    mon_timer = 0;
    drain_timer = 0;
    combat_timer = 0;
    stuck = 0;
    recount();
    draw_scene();
    reveal();
    draw_cell(player_x, player_y);
}

/* ---------------- combate, itens, escavar ------------------- */
static void hurt(int dmg)
{
    strength -= dmg;
    if (strength < 0)
        strength = 0;
}

static int try_move_player(int dx, int dy, int tunnel)
{
    int nx = player_x + dx;
    int ny = player_y + dy;
    int c, mi, ox, oy;
    if (nx < 1 || nx >= COLS - 1 || ny < 1 || ny >= ROWS - 1)
        return 0;
    c = dungeon[ny * COLS + nx];
    mi = monster_at(nx, ny);
    if (mi >= 0) {                      /* andar no monstro = lutar */
        mon_hp[mi] -= 5 + rnd(6) + strength / 25;
        sfx_start(2);
        if (mon_hp[mi] <= 0) {
            mon_on[mi] = 0;
            kills++;
            strength += 4 + rnd(6);     /* vitoria alimenta */
            if (strength > 200) strength = 200;
            gold += (unsigned int)(5 + rnd(20));
            score = gold;
            recount();
            draw_cell(nx, ny);
            sfx_start(6);
        } else {
            hurt(1 + rnd(mon_atk[mi] + 1));
        }
        return 1;
    }
    if (c == 0) {
        if (tunnel && strength > 6) {   /* escavar custa forca */
            dungeon[ny * COLS + nx] = 1;
            tunnels_dug++;
            hurt(5);
            set_explored(nx, ny);
            draw_cell(nx, ny);
            sfx_start(3);
            return 1;
        }
        return 0;
    }
    ox = player_x; oy = player_y;
    player_x = nx; player_y = ny;
    if (c == 2) {
        strength += 22 + rnd(24);
        if (strength > 200) strength = 200;
        food_eaten++;
        dungeon[ny * COLS + nx] = 1;
        sfx_start(7);
    } else if (c == 3) {
        gold += (unsigned int)(10 + rnd(81));
        score = gold;
        gold_taken++;
        dungeon[ny * COLS + nx] = 1;
        sfx_start(1);
    } else if (c == 4) {
        hurt(8 + rnd(9));
        traps_sprung++;
        stuck = 45;                     /* preso, forca caindo */
        dungeon[ny * COLS + nx] = 1;
        sfx_start(5);
    }
    recount();
    reveal();
    draw_cell(ox, oy);
    draw_cell(player_x, player_y);
    return 1;
}

static void update_monsters(void)
{
    int i;
    for (i = 0; i < MAXMON; i++) {
        int dx, dy, nx, ny, ox, oy, dist;
        if (!mon_on[i])
            continue;
        dx = player_x - mon_x[i];
        dy = player_y - mon_y[i];
        dist = iabs(dx) + iabs(dy);
        if (dist > 9 && mon_type[i] != 4)
            continue;                   /* longe: dorme no escuro */
        if (dist <= 1) {
            /* encostado: golpe automatico (troca de golpes) */
            {
                hurt(1 + rnd(mon_atk[i] + 2));
                mon_hp[i] -= 2 + rnd(5) + strength / 30;
                sfx_start(2);
                if (mon_hp[i] <= 0) {
                    mon_on[i] = 0;
                    kills++;
                    strength += 4 + rnd(6);
                    if (strength > 200) strength = 200;
                    gold += (unsigned int)(5 + rnd(20));
                    score = gold;
                    recount();
                    sfx_start(6);
                }
                draw_cell(mon_x[i], mon_y[i]);
            }
            continue;
        }
        /* persegue: passo guloso no eixo maior, desvia se travado.
         * Monstro nao cruza os degraus da saida. */
        nx = mon_x[i]; ny = mon_y[i];
        if (iabs(dx) >= iabs(dy) && dx != 0)
            nx += (dx > 0) ? 1 : -1;
        else if (dy != 0)
            ny += (dy > 0) ? 1 : -1;
        if (cell_at(nx, ny) == 0 || cell_at(nx, ny) == 5 ||
            monster_at(nx, ny) >= 0) {
            nx = mon_x[i]; ny = mon_y[i];
            if (dy != 0)
                ny += (dy > 0) ? 1 : -1;
            else if (dx != 0)
                nx += (dx > 0) ? 1 : -1;
        }
        if (mon_type[i] == 4) {         /* fantasma: parede nao para */
            nx = mon_x[i]; ny = mon_y[i];
            if (iabs(dx) >= iabs(dy) && dx != 0)
                nx += (dx > 0) ? 1 : -1;
            else if (dy != 0)
                ny += (dy > 0) ? 1 : -1;
            if (cell_at(nx, ny) == 5) {
                nx = mon_x[i]; ny = mon_y[i];
            }
        }
        if (nx == player_x && ny == player_y)
            continue;                   /* golpe sai no proximo ciclo */
        if (nx < 1 || nx >= COLS - 1 || ny < 1 || ny >= ROWS - 1)
            continue;
        if (cell_at(nx, ny) == 0 && mon_type[i] != 4)
            continue;
        if (cell_at(nx, ny) == 5)
            continue;
        if (monster_at(nx, ny) >= 0)
            continue;
        ox = mon_x[i]; oy = mon_y[i];
        mon_x[i] = nx; mon_y[i] = ny;
        if (is_explored(ox, oy))
            draw_cell(ox, oy);
        if (is_explored(nx, ny))
            draw_cell(nx, ny);
    }
}

/* ---------------- partida ----------------------------------- */
static void play_game(void)
{
    unsigned int last_ticks;
    score = 0;
    gold = 0;
    strength = 120;
    lives = 1;
    level_no = 1;
    deaths_count = 0;
    levels_cleared = 0;
    tunnels_dug = 0;
    traps_sprung = 0;
    kills = 0;
    food_eaten = 0;
    gold_taken = 0;
    rng_state = (int)ticks | 1;
    setup_level();
    last_ticks = ticks;
    while (strength > 0) {
        int input, dt, step, dx, dy;
        unsigned int now = ticks;
        dt = (int)((now - last_ticks) / 12U);
        last_ticks = now;
        if (dt < 1) dt = 1;
        if (dt > 3) dt = 3;
        frame_no++;
        input = read_input();
        for (step = 0; step < dt; step++) {
            /* forca cai em tempo real, parado ou andando */
            drain_timer++;
            if (drain_timer >= 30) {
                drain_timer = 0;
                hurt(1);
            }
            if (stuck > 0)
                stuck--;
            move_timer--;
            if (move_timer <= 0 && stuck <= 0) {
                dx = 0; dy = 0;
                if (input & MOVE_LEFT) dx = -1;
                if (input & MOVE_RIGHT) dx = 1;
                if (input & MOVE_UP) dy = -1;
                if (input & MOVE_DOWN) dy = 1;
                if (dx != 0 || dy != 0) {
                    int tunnel = 0;
                    if (input & MOVE_FIRE)
                        tunnel = 1;
                    if (try_move_player(dx, dy, tunnel))
                        move_timer = 6;
                    else
                        move_timer = 3;
                }
            }
            mon_timer--;
            if (mon_timer <= 0) {
                mon_timer = 16;
                update_monsters();
            }
            if (player_x == exit_x && player_y == exit_y) {
                levels_cleared++;
                level_no++;
                strength += 10;
                if (strength > 200) strength = 200;
                sfx_start(6);
                setup_level();
            }
            if (strength <= 0)
                break;
        }
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
    lives = 0;
    deaths_count++;
    sfx_start(4);
    {
        int i;
        for (i = 0; i < 45; i++) {
            sfx_tick(1);
            frame_wait();
            frame_no++;
        }
    }
    sound_off();
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title(void)
{
    int i;
    level_no = 1;
    score = 0;
    gold = 0;
    strength = 120;
    rng_state = 12345;
    setup_level();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
    sg_text_el_sp(5, 1, "CATACOMBS", C_YELLOW, 2, 3);
    sg_text_el(4, 13, "FORCA CAI SEM", C_GREEN, 1);
    sg_text_el(12, 19, "PARAR", C_GREEN, 1);
    sg_text_el(2, 25, "COMA F OURO $", C_GREEN, 1);
    sg_text_el(2, 31, "M+DIR ESCAVA", C_GREEN, 1);
    sg_text_el(6, 37, "SAIA PELO X", C_RED, 1);
    sg_text_el_c(2, 43, "MARCELO COELHO SILVA", C_YELLOW);
    return;
#endif
    /* mapa em sombra do titulo atras do painel (setup_level
     * ja desenhou; redesenhar tudo atrasaria o titulo) */
    (void)i;
    rect_fast(8, 40, 112, 92, C_GREEN);
    rect_fast(10, 42, 108, 88, C_BG);
#ifndef MONO
    draw_text_c(50, "CATACOMBS", C_RED, 2);
#endif
    draw_text_c(48, "CATACOMBS", C_YELLOW, 2);
    draw_text_c(66, "MC-1000", C_YELLOW, 2);
    draw_text_c(84, "A FORCA CAI SEM PARAR", C_GREEN, 1);
    draw_text_c(93, "COMA F PEGUE OURO $", C_GREEN, 1);
    draw_text_c(102, "FUJA LUTE OU ESCAVE", C_GREEN, 1);
    draw_text_c(111, "SAIA VIVO PELO X", C_GREEN, 1);
    if (hi_score > 0) {
        draw_text(32, 121, "RECORDE", C_GREEN, 1);
        draw_num(64, 121, hi_score, 5, C_YELLOW);
    }
    rect_fast(0, 158, 128, 34, C_BG);
    draw_text_c(160, "O P Q A MOVE DIAGONAL", C_GREEN, 1);
    draw_text_c(169, "M+DIRECAO ESCAVA PAREDE", C_GREEN, 1);
    draw_text_c(182, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    draw_title();
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE)) {
                if (input_fire_joy && !input_fire_key)
                    control_joystick_mode = 1;
                else
                    control_joystick_mode = 0;
                return;
            }
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
#ifdef SG6
            unsigned char c = ((frame_no >> 4) & 1)
                ? C_YELLOW : C_GREEN;
            sg_text_el(2, 31, "M+DIR ESCAVA", c, 1);
#else
            rect_fast(8, 140, 112, 9, C_BG);
            if ((frame_no >> 4) & 1)
                draw_text_c(141, "M TECLADO - FOGO JOYSTICK",
                            C_YELLOW, 1);
#endif
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
    sg_text_el(8, 3, "MORREU", C_RED, 2);
    sg_text_el(10, 16, "OURO", C_GREEN, 1);
    sg_num_el(30, 16, gold, 5, C_YELLOW);
    sg_text_el(10, 22, "NIVEL", C_GREEN, 1);
    sg_num_el(34, 22, (unsigned int)level_no, 2, C_YELLOW);
    sg_text_el(10, 28, "RECORDE", C_GREEN, 1);
    sg_num_el(42, 28, hi_score, 5, C_YELLOW);
    if (score >= hi_score && score > 0)
        sg_text_el(6, 36, "NOVO RECORDE!", C_RED, 1);
    else
        sg_text_el(12, 36, "FOGO VOLTA", C_GREEN, 1);
    sg_text_el_c(2, 43, "MARCELO COELHO SILVA", C_YELLOW);
#else
    rect_fast(14, 52, 100, 84, C_GREEN);
    rect_fast(16, 54, 96, 80, C_BG);
#ifndef MONO
    draw_text_c(64, "MORREU", C_RED, 2);
#endif
    draw_text_c(62, "MORREU", C_YELLOW, 2);
    draw_text(26, 86, "OURO", C_GREEN, 1);
    draw_num(46, 86, gold, 5, C_YELLOW);
    draw_text(26, 96, "NIVEL", C_GREEN, 1);
    draw_num(50, 96, (unsigned int)level_no, 2, C_YELLOW);
    draw_text(26, 106, "RECORDE", C_GREEN, 1);
    draw_num(58, 106, hi_score, 5, C_YELLOW);
    if (score >= hi_score && score > 0)
        draw_text_c(118, "NOVO RECORDE!", C_RED, 1);
    draw_text_c(126, "FOGO VOLTA", C_GREEN, 1);
#endif
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE))
                return;
        }
        prev = input;
        frame_wait();
        frame_no++;
    }
}

/* ---------------- modo de jogo e partida ---------------- */

#define MC_PLAY    ((volatile unsigned char *)0x0104)
#define MC_PLAYMX  ((volatile unsigned char *)0x0105)
#define MC_HEAD    ((volatile unsigned char *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile unsigned char *)0x010B)
#define MC_KEY0    ((volatile unsigned char *)0x011B)
#define MC_JOB     ((volatile unsigned char *)0x0120)
#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)
#define MC_SHAPE0  ((volatile unsigned char *)0x0125)
#define MC_JOBM    ((volatile unsigned char *)0x0130)
#define MC_DSNAM   ((volatile unsigned int *)0x0163)
#define MC_DENAM   ((volatile unsigned int *)0x0165)

static void gaming_mode_init(void)
{
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;             /* musica/shape/etc. desligados */
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
    for (i = 0; i < 4; i++)
        MC_KEY0[i] = 0xFF;
    *MC_JOB = 0xC9;                 /* RET */
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
    *MC_SHAPE0 = 0xFF;
    *MC_JOBM = 0xC9;                /* RET */
    page[0x39] = 0;
    page[0x42] = 0;
    page[0x4B] = 0;
    page[0x5E] = 0;
    *MC_DSNAM = 0x8000;
    *MC_DENAM = 0x8200;
}

int main(void)
{
    hi_score = 0;
    __asm__("\tdi\n");
    gaming_mode_init();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    z80_outp(0x80, 0x60);           /* MC6847 SG6, CSS=0 */
#elif defined(MONO)
    z80_outp(0x80, 0x9E);           /* MC6847 RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);           /* MC6847 CG6, CSS=0 */
#endif
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    __asm__("\tei\n");
    for (;;) {
        title_screen();
        play_game();
        if (score > hi_score)
            hi_score = score;
        mirror_score();
        game_over_screen();
    }
    return 0;
}
