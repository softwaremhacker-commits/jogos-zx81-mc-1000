/*
 * CENTIPEDE MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do Centipede (arcade da
 * Atari, 1981; clones para o Sinclair ZX81): uma centopeia
 * segmentada desce pelo campo de cogumelos, virando e descendo
 * uma fileira ao bater num cogumelo ou na parede; o tiro parte
 * a centopeia em duas (o segmento atingido vira cogumelo e o
 * seguinte vira cabeca nova). Aranha ronda a area do jogador
 * comendo cogumelos, a pulga desce semeando cogumelos quando a
 * area do jogador fica vazia e o escorpiao atravessa o campo
 * envenenando cogumelos - cabeca que bate em cogumelo
 * envenenado mergulha direto para a area do jogador. Vidas,
 * placar, vida extra a cada 12000 e fases com centopeia mais
 * rapida, mais curta e com cabecas extras. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som do original foi
 * copiado: grade, sprites e sons sao originais, feitos para o
 * hardware do MC-1000. Sequencia 02 do conjunto
 * "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado da sequencia 01 (Krazy Kong/Mazogs):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada na partida, placar espelhado em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada.
 *  - Tres variantes do mesmo fonte (fiel monocromatica E
 *    paralela colorida; jogo de grade/blocos, entao a colorida
 *    sai em duas leituras):
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/
 *    azul/vermelho) - fundo azul, cogumelos vermelhos, corpo
 *    verde, cabeca e atirador amarelos, aranha vermelha. O
 *    CSS=1 (buff/ciano/magenta/laranja) tiraria o verde do
 *    corpo e daria fundo magenta.
 *    fiel-colorida SG6 (-DSG6): MC6847 em SG6, 64x48 elementos,
 *    porta 0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1, CSS=0), 512
 *    bytes de VRAM, uma cor por celula de 2x3 elementos - a
 *    grade de blocos do ZX81 (32x24 celulas de 2x2) ja
 *    colorida: cada celula do jogo (4x8 logicos) e 2x2
 *    elementos, um bloco por cogumelo/segmento. Fundo preto
 *    (elemento apagado), placar e titulo em letras de bloco
 *    (no MC-1000 de fabrica o A/S e global: nada de texto
 *    misturado com blocos). O EMU1000 so renderiza SG4, entao
 *    a SG6 e conferida em harness proprio (tests/smoke_z80.py
 *    renderiza o SG6 pelo datasheet do MC6847), sem teste em
 *    hardware real. SG4 (64x32) foi avaliado e descartado:
 *    32 linhas de elementos achatariam as 21 fileiras do campo
 *    (1,5 elemento por fileira) e o HUD de letras de bloco.
 *    monocromatica fiel ao ZX81 (-DMONO): MC6847 em RG6/HGR,
 *    256x192, 1 bit/pixel, porta 0x80 = 0x9E (CSS=1: branco/
 *    preto). As coordenadas logicas continuam 128x192 e a
 *    camada de desenho dobra o x (cada pixel logico = 2 px
 *    RG6), entao logica e colisoes sao as mesmas nas tres.
 *  - Grade do jogo: 32 colunas x 21 fileiras de celulas 4x8
 *    sob um HUD de 24 px; as 5 fileiras de baixo sao a area do
 *    jogador. Desenho incremental: o campo de cogumelos so e
 *    redesenhado celula a celula quando muda; entidades apagam
 *    redesenhando as celulas sob a posicao anterior.
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura da
 *    matriz. Joystick 1 em paralelo a linha Y1 (sobe=I,
 *    desce=Q, esquerda=Y, direita=1, fogo=9). Quem comeca
 *    escolhe o modo: fogo = joystick (Q desce); M/espaco =
 *    teclado (Q sobe, A desce, O/P lados, M/espaco atira).
 *    Sem isso Q geraria sobe+desce e cancelaria.
 *  - IRQ propria de 368 Hz so contando ticks; movimento
 *    compensado por dt (passos por quadro).
 *
 * Controles: O/P ou joystick esquerda/direita, Q/A ou joystick
 * cima/baixo (so na area do jogador), M/espaco ou fogo atira
 * (um tiro por vez, como no arcade).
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
#define PLAYER_TOP_ROW 16       /* fileiras 16..20: area do jogador */
#define PLAYER_MIN_Y (FIELD_Y + PLAYER_TOP_ROW * CELL_H)
#define MAXSEG   24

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
    {'W', {5,5,7,7,5}}, {'X', {5,5,2,5,5}}, {'Z', {7,1,2,4,7}},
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
 * Canal A: efeitos. Ruido no canal C: martelada.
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

/* ---------------- estado exposto (smoke test le pelo .map) -- */
int player_x, player_y;
int level_no;                   /* fase, comeca em 1 */
unsigned int score;
int lives;
int deaths_count;
int phases_cleared;
int segs_alive;
int seg_x[MAXSEG], seg_y[MAXSEG], seg_on[MAXSEG];
int seg_head[MAXSEG], seg_dir[MAXSEG];
int shot_on, shot_x, shot_y;
int spider_on, spider_x, spider_y;
int flea_on, flea_x, flea_y;
int scorp_on, scorp_x, scorp_y;
int mushrooms_count;
int poisoned_count;
int invuln;
int shots_fired;
int segs_killed;
int splits_count;
int spiders_killed;
int fleas_killed;
int scorps_killed;
int flea_hp;
unsigned char mush[ROWS * COLS]; /* 0 vazio, 1..4 vida, +8 veneno */

static unsigned int hi_score;
static int title_mode;
static int rng_state;
static int frame_no;
static int next_extra;
static int seg_pred[MAXSEG];
static int seg_vdir[MAXSEG];
static int seg_bottomed[MAXSEG];
static int seg_dive[MAXSEG];
static int seg_timer;           /* quadros ate o proximo passo */
static int seg_interval;        /* quadros por celula */
static int heads_queued;        /* cabecas extras a entrar */
static int heads_timer;
static int spider_timer, spider_vx, spider_vy;
static int flea_timer, flea_last_row;
static int scorp_timer, scorp_vx;
static int hud_score, hud_lives, hud_level, hud_hi;

static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7FFF) % n;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 100 > 255 ? 255 : score / 100);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 100 > 255 ? 255 : hi_score / 100);
}

static void add_score(int points)
{
    score = (unsigned int)((int)score + points);
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {     /* vida extra a cada 12000 */
        next_extra += 12000;
        if (lives < 6)
            lives++;
        sfx_start(7);
    }
}

/* ---------------- desenho das celulas e entidades ----------- */
#ifndef SG6
/* sprites originais (mascara+dados 2bpp, blit em assembly;
 * na variante MONO, amarelo vira branco salvo encostando no
 * transparente, onde vira contorno preto; demais cores preto) */
#ifndef MONO
static const unsigned char spr_player[] = { 0x03,0x01,0x00,0x00,0x0F,0x05,0xC0,0x40,0x3F,0x15,0xF0,0x50,0xFF,0x5D,0xFC,0xD4,0xFF,0x55,0xFC,0x54,0xCF,0x45,0xCC,0x44,0xF0,0x50,0x3C,0x14 }; /* 7x7 wb=2 */
static const unsigned char spr_head[] = { 0x3C,0x14,0xFF,0x55,0xFF,0x69,0xFF,0x55,0xFF,0x7D,0x3C,0x14,0xC3,0x41 }; /* 4x7 wb=1 */
static const unsigned char spr_body[] = { 0x3C,0x00,0xFF,0x00,0xFF,0x10,0xFF,0x00,0xFF,0x00,0x3C,0x00,0xC3,0x00 }; /* 4x7 wb=1 */
static const unsigned char spr_spider1[] = { 0xC3,0xC3,0xC3,0xC3,0x3F,0x3F,0xFC,0xFC,0xFF,0xF7,0xFF,0xDF,0x3F,0x3F,0xFC,0xFC,0xCF,0xCF,0xF3,0xF3,0xC0,0xC0,0x03,0x03 }; /* 8x6 wb=2 */
static const unsigned char spr_spider2[] = { 0x33,0x33,0xCC,0xCC,0xFF,0xFF,0xFF,0xFF,0xFF,0xF7,0xFF,0xDF,0xFF,0xFF,0xFF,0xFF,0x33,0x33,0xCC,0xCC,0x0C,0x0C,0x30,0x30 }; /* 8x6 wb=2 */
static const unsigned char spr_flea[] = { 0x3C,0x14,0xFF,0x55,0xFF,0x7D,0xFF,0x55,0x3C,0x14,0xC3,0x41,0xC3,0x41 }; /* 4x7 wb=1 */
static const unsigned char spr_scorp[] = { 0x00,0x00,0x33,0x00,0xFF,0x00,0xFC,0x00,0xFF,0x10,0xFF,0x00,0xFF,0x00,0xF0,0x00,0xCC,0x00,0xCC,0x00,0x00,0x00,0x00,0x00 }; /* 8x6 wb=2 */
static const unsigned char spr_mush_n4[] = { 0x3C,0x3C,0xFF,0xDF,0xFF,0xFF,0x3C,0x14,0x3C,0x14,0x3C,0x14,0x30,0x10 }; /* 4x7 wb=1 */
static const unsigned char spr_mush_n3[] = { 0x3C,0x3C,0xFF,0xFF,0xFC,0xFC,0x3C,0x14,0x3C,0x14,0x3C,0x14,0x30,0x10 }; /* 4x7 wb=1 */
static const unsigned char spr_mush_n2[] = { 0x00,0x00,0x3C,0x3C,0xFF,0xFF,0x3C,0x14,0x3C,0x14,0x3C,0x14,0x30,0x10 }; /* 4x7 wb=1 */
static const unsigned char spr_mush_n1[] = { 0x00,0x00,0x00,0x00,0x3C,0x3C,0x3C,0x14,0x3C,0x14,0x3C,0x14,0x30,0x10 }; /* 4x7 wb=1 */
static const unsigned char spr_mush_p4[] = { 0x3C,0x14,0xFF,0x75,0xFF,0x55,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 */
static const unsigned char spr_mush_p3[] = { 0x3C,0x14,0xFF,0x55,0xFC,0x54,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 */
static const unsigned char spr_mush_p2[] = { 0x00,0x00,0x3C,0x14,0xFF,0x55,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 */
static const unsigned char spr_mush_p1[] = { 0x00,0x00,0x00,0x00,0x3C,0x14,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 */
#else
static const unsigned char spr_player[] = { 0x03,0x00,0x00,0x00,0x0F,0x03,0xC0,0x00,0x3F,0x0F,0xF0,0xC0,0xFF,0x33,0xFC,0x30,0xFF,0x0F,0xFC,0xC0,0xCF,0x00,0xCC,0x00,0xF0,0x00,0x3C,0x00 }; /* 7x7 wb=2 mono */
static const unsigned char spr_head[] = { 0x3C,0x00,0xFF,0x3C,0xFF,0x00,0xFF,0x3C,0xFF,0x00,0x3C,0x00,0xC3,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_body[] = { 0x3C,0x00,0xFF,0x00,0xFF,0x30,0xFF,0x00,0xFF,0x00,0x3C,0x00,0xC3,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_spider1[] = { 0xC3,0x00,0xC3,0x00,0x3F,0x00,0xFC,0x00,0xFF,0x0C,0xFF,0x30,0x3F,0x00,0xFC,0x00,0xCF,0x00,0xF3,0x00,0xC0,0x00,0x03,0x00 }; /* 8x6 wb=2 mono */
static const unsigned char spr_spider2[] = { 0x33,0x00,0xCC,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x0C,0xFF,0x30,0xFF,0x00,0xFF,0x00,0x33,0x00,0xCC,0x00,0x0C,0x00,0x30,0x00 }; /* 8x6 wb=2 mono */
static const unsigned char spr_flea[] = { 0x3C,0x00,0xFF,0x3C,0xFF,0x00,0xFF,0x3C,0x3C,0x00,0xC3,0x00,0xC3,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_scorp[] = { 0x00,0x00,0x33,0x00,0xFF,0x00,0xFC,0x00,0xFF,0x30,0xFF,0x00,0xFF,0x00,0xF0,0x00,0xCC,0x00,0xCC,0x00,0x00,0x00,0x00,0x00 }; /* 8x6 wb=2 mono */
static const unsigned char spr_mush_n4[] = { 0x3C,0x00,0xFF,0x30,0xFF,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_mush_n3[] = { 0x3C,0x00,0xFF,0x00,0xFC,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_mush_n2[] = { 0x00,0x00,0x3C,0x00,0xFF,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_mush_n1[] = { 0x00,0x00,0x00,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_mush_p4[] = { 0x3C,0x00,0xFF,0x0C,0xFF,0x3C,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_mush_p3[] = { 0x3C,0x00,0xFF,0x3C,0xFC,0x30,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_mush_p2[] = { 0x00,0x00,0x3C,0x00,0xFF,0x3C,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 mono */
static const unsigned char spr_mush_p1[] = { 0x00,0x00,0x00,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x30,0x00 }; /* 4x7 wb=1 mono */
#endif
static const unsigned char *const spr_mush_tab[8] = {
    spr_mush_n4, spr_mush_n3, spr_mush_n2, spr_mush_n1,
    spr_mush_p4, spr_mush_p3, spr_mush_p2, spr_mush_p1
};
#endif

static void draw_mushroom(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = FIELD_Y + cy * CELL_H;
    unsigned char m = mush[cy * COLS + cx];
    int hp = m & 7;
    int poisoned = 0;
    if (m & 8)
        poisoned = 1;
#ifdef SG6
    /* bloco 2x2 elementos, uma cor so: vermelho, amarelo se
     * envenenado; dano encolhe o bloco */
    {
        unsigned char c = poisoned ? C_YELLOW : C_RED;
        if (hp >= 4)
            rect_fast(x, y + 1, 4, 6, c);
        else if (hp == 3)
            rect_fast(x, y + 1, 4, 4, c);
        else if (hp == 2)
            rect_fast(x, y + 1, 4, 4, c);
        else
            rect_fast(x, y + 1, 4, 2, c);
        if (hp == 2)
            rect_fast(x + 2, y + 1, 2, 2, C_BG);
    }
#else
    blit_sprite(x, y, 1, 7,
                spr_mush_tab[(poisoned ? 4 : 0) + (4 - hp)], 0);
#endif
}

static void redraw_cell(int cx, int cy)
{
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return;
    rect_fast(cx * CELL_W, FIELD_Y + cy * CELL_H,
              CELL_W, CELL_H, C_BG);
    if (mush[cy * COLS + cx])
        draw_mushroom(cx, cy);
}

static void redraw_rect_cells(int x, int y, int w, int h)
{
    int cx1, cy1, cx2, cy2, cx, cy;
    int rx = x, ry = y, rw = w, rh = h;
    if (rx < 0) { rw += rx; rx = 0; }
    if (ry < FIELD_Y) { rh += ry - FIELD_Y; ry = FIELD_Y; }
    if (rx + rw > 128) rw = 128 - rx;
    if (ry + rh > 192) rh = 192 - ry;
    if (rw > 0 && rh > 0)
        rect_fast(rx, ry, rw, rh, C_BG);
    cx1 = x / CELL_W;
    cy1 = (y - FIELD_Y) / CELL_H;
    cx2 = (x + w - 1) / CELL_W;
    cy2 = (y + h - 1 - FIELD_Y) / CELL_H;
    if (x < 0) cx1 = -1;
    if (y < FIELD_Y) cy1 = -1;
    for (cy = cy1; cy <= cy2; cy++)
        for (cx = cx1; cx <= cx2; cx++)
            if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS)
                if (mush[cy * COLS + cx])
                    draw_mushroom(cx, cy);
}

/* posicoes desenhadas no quadro anterior (para apagar) */
static int drawn_player_x, drawn_player_y, drawn_player;
static int drawn_shot_x, drawn_shot_y, drawn_shot;
static int drawn_spider_x, drawn_spider_y, drawn_spider;
static int drawn_flea_x, drawn_flea_y, drawn_flea;
static int drawn_scorp_x, drawn_scorp_y, drawn_scorp;
static int drawn_seg_x[MAXSEG], drawn_seg_y[MAXSEG];
static int drawn_seg_on[MAXSEG];
static int segs_dirty;          /* centopeia andou ou foi atingida */

static void erase_entities(void)
{
    if (drawn_player)
        redraw_rect_cells(drawn_player_x, drawn_player_y, 7, 7);
    if (drawn_shot)
        redraw_rect_cells(drawn_shot_x, drawn_shot_y, 1, 4);
    if (drawn_spider)
        redraw_rect_cells(drawn_spider_x, drawn_spider_y, 8, 6);
    if (drawn_flea)
        redraw_rect_cells(drawn_flea_x, drawn_flea_y, 4, 7);
    if (drawn_scorp)
        redraw_rect_cells(drawn_scorp_x, drawn_scorp_y, 8, 6);
    drawn_player = 0;
    drawn_shot = 0;
    drawn_spider = 0;
    drawn_flea = 0;
    drawn_scorp = 0;
}

static void draw_entities(void)
{
    int i;
    if (!segs_dirty)
        goto critters;
    for (i = 0; i < MAXSEG; i++)
        if (drawn_seg_on[i])
            redraw_cell(drawn_seg_x[i], drawn_seg_y[i]);
    for (i = 0; i < MAXSEG; i++)
        drawn_seg_on[i] = 0;
    segs_dirty = 0;
    for (i = 0; i < MAXSEG; i++) {
        if (!seg_on[i])
            continue;
        drawn_seg_on[i] = 1;
        drawn_seg_x[i] = seg_x[i];
        drawn_seg_y[i] = seg_y[i];
#ifdef SG6
        rect_fast(seg_x[i] * CELL_W, FIELD_Y + seg_y[i] * CELL_H + 1,
                  4, 6, seg_head[i] ? C_YELLOW : C_GREEN);
        if (seg_head[i]) {
            plot(seg_x[i] * CELL_W, FIELD_Y + seg_y[i] * CELL_H + 1,
                 C_BG);
            plot(seg_x[i] * CELL_W + 3,
                 FIELD_Y + seg_y[i] * CELL_H + 1, C_BG);
        }
#else
        blit_sprite(seg_x[i] * CELL_W, FIELD_Y + seg_y[i] * CELL_H,
                    1, 7, seg_head[i] ? spr_head : spr_body, 0);
#endif
    }
critters:
    if (spider_on) {
        drawn_spider = 1;
        drawn_spider_x = spider_x;
        drawn_spider_y = spider_y;
#ifdef SG6
        rect_fast(spider_x, spider_y + 1, 8, 5, C_RED);
        plot(spider_x, spider_y + 1, C_BG);
        plot(spider_x + 7, spider_y + 1, C_BG);
#else
        blit_sprite(spider_x, spider_y, 2, 6,
                    (frame_no & 4) ? spr_spider1 : spr_spider2, 0);
#endif
    }
    if (flea_on) {
        drawn_flea = 1;
        drawn_flea_x = flea_x;
        drawn_flea_y = flea_y;
#ifdef SG6
        rect_fast(flea_x, flea_y + 1, 4, 6, C_YELLOW);
#else
        blit_sprite(flea_x, flea_y, 1, 7, spr_flea, 0);
#endif
    }
    if (scorp_on) {
        drawn_scorp = 1;
        drawn_scorp_x = scorp_x;
        drawn_scorp_y = scorp_y;
#ifdef SG6
        rect_fast(scorp_x, scorp_y + 1, 8, 5, C_GREEN);
        plot(scorp_x + (scorp_vx > 0 ? 7 : 0), scorp_y + 1, C_BG);
#else
        blit_sprite(scorp_x, scorp_y, 2, 6, spr_scorp, scorp_vx < 0);
#endif
    }
    if (shot_on) {
        drawn_shot = 1;
        drawn_shot_x = shot_x;
        drawn_shot_y = shot_y;
        rect_fast(shot_x, shot_y, 1, 4, C_HILITE);
    }
    if (!title_mode) {
        int blink = 0;
        if (invuln > 0) {
            if (frame_no & 2)
                blink = 1;
        }
        if (!blink) {
            drawn_player = 1;
            drawn_player_x = player_x;
            drawn_player_y = player_y;
#ifdef SG6
            rect_fast(player_x, player_y + 1, 7, 6, C_YELLOW);
            plot(player_x, player_y + 1, C_BG);
            plot(player_x + 6, player_y + 1, C_BG);
            rect_fast(player_x + 3, player_y, 1, 2, C_YELLOW);
#else
            blit_sprite(player_x, player_y, 2, 7, spr_player, 0);
#endif
        }
    }
}

static void draw_hud(int force)
{
    int i;
#ifdef SG6
    /* placar em letras de bloco (elementos 0-4, separador no 5):
     * pontos | vidas | recorde | fase. Sem texto misturado. */
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 96);
        hud_score = hud_lives = hud_level = hud_hi = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(0, 0, 40, 20, C_BG);
        sg_num_el(0, 0, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(42, 0, 24, 20, C_BG);
        for (i = 0; i < lives && i < 6; i++) {
            sg_plot_el(22 + i * 2, 1, C_YELLOW);
            sg_plot_el(22 + i * 2, 2, C_YELLOW);
            sg_plot_el(22 + i * 2, 3, C_YELLOW);
        }
    }
    if ((int)hi_score != hud_hi) {
        hud_hi = (int)hi_score;
        rect_fast(68, 0, 32, 20, C_BG);
        sg_num_el(35, 0, hi_score, 5, C_GREEN);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(104, 0, 24, 20, C_BG);
        sg_num_el(56, 0, level_no, 2, C_YELLOW);
    }
    return;
#endif
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_BG);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
        draw_text(2, 2, "PONTOS", C_GREEN, 1);
        draw_text(2, 10, "RECORDE", C_GREEN, 1);
        draw_text(74, 2, "VIDAS", C_GREEN, 1);
        draw_text(74, 10, "FASE", C_GREEN, 1);
        hud_score = hud_lives = hud_level = hud_hi = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 2, 24, 5, C_BG);
        draw_num(30, 2, score, 5, C_YELLOW);
        mirror_score();
    }
    if ((int)hi_score != hud_hi) {
        hud_hi = (int)hi_score;
        rect_fast(34, 10, 24, 5, C_BG);
        draw_num(34, 10, hi_score, 5, C_YELLOW);
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(98, 1, 30, 7, C_BG);
        for (i = 0; i < lives && i < 6; i++) {
            rect_fast(98 + i * 5, 2, 3, 2, C_YELLOW);
            rect_fast(98 + i * 5, 4, 3, 2, C_RED);
        }
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(98, 10, 12, 5, C_BG);
        draw_num(98, 10, level_no, 2, C_YELLOW);
    }
}

static void draw_scene(void)
{
    int cx, cy;
#ifdef SG6
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, FIELD_Y, 128, 192 - FIELD_Y, C_BG);
#endif
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            if (mush[cy * COLS + cx])
                draw_mushroom(cx, cy);
    /* marcos da area do jogador nas bordas */
    rect_fast(0, PLAYER_MIN_Y, 2, 1, C_RED);
    rect_fast(126, PLAYER_MIN_Y, 2, 1, C_RED);
    drawn_player = 0;
    drawn_shot = 0;
    drawn_spider = 0;
    drawn_flea = 0;
    drawn_scorp = 0;
    for (cx = 0; cx < MAXSEG; cx++)
        drawn_seg_on[cx] = 0;
    segs_dirty = 1;
    draw_hud(1);
}


/* ---------------- campo, fases e renascimento --------------- */
static void recount_mushrooms(void)
{
    int i;
    mushrooms_count = 0;
    poisoned_count = 0;
    for (i = 0; i < ROWS * COLS; i++) {
        if (mush[i]) {
            mushrooms_count++;
            if (mush[i] & 8)
                poisoned_count++;
        }
    }
}

static void scatter_mushrooms(int count, int row_max)
{
    int placed = 0;
    int guard = 0;
    while (placed < count && guard < 400) {
        int cx = rnd(COLS);
        int cy = 1 + rnd(row_max);
        guard++;
        if (mush[cy * COLS + cx])
            continue;
        if (cy >= PLAYER_TOP_ROW && cx >= 13 && cx <= 19)
            continue;                   /* respiro do atirador */
        mush[cy * COLS + cx] = 4;
        placed++;
    }
}

static int free_seg_slot(void)
{
    int i;
    for (i = 0; i < MAXSEG; i++)
        if (!seg_on[i])
            return i;
    return -1;
}

static void spawn_centipede(void)
{
    int i;
    int len = 13 - level_no;
    if (len < 6)
        len = 6;
    for (i = 0; i < MAXSEG; i++) {
        seg_on[i] = 0;
        seg_head[i] = 0;
        seg_pred[i] = -1;
        seg_dive[i] = 0;
        seg_bottomed[i] = 0;
        seg_vdir[i] = 1;
        seg_dir[i] = 1;
    }
    for (i = 0; i < len; i++) {
        seg_on[i] = 1;
        seg_x[i] = 20 - i;
        seg_y[i] = 0;
        seg_dir[i] = 1;
        seg_pred[i] = i - 1;
    }
    seg_head[0] = 1;
    seg_pred[0] = -1;
    segs_alive = len;
    heads_queued = level_no - 1;
    if (heads_queued > 5)
        heads_queued = 5;
    heads_timer = 150;
    seg_interval = 6 - (level_no + 1) / 2;
    if (seg_interval < 2)
        seg_interval = 2;
    seg_timer = seg_interval;
}

static void clear_critters(void)
{
    spider_on = 0;
    flea_on = 0;
    scorp_on = 0;
    shot_on = 0;
    spider_timer = 180 + rnd(180);
    flea_timer = 240;
    scorp_timer = 450 + rnd(300);
}

static void setup_level(int fresh_field)
{
    if (fresh_field) {
        memset(mush, 0, sizeof(mush));
        scatter_mushrooms(34, PLAYER_TOP_ROW - 2);
        scatter_mushrooms(5, ROWS - 2);
        /* a segunda leva cai tambem na area do jogador */
    }
    recount_mushrooms();
    spawn_centipede();
    clear_critters();
}

static void restore_mushrooms(void)
{
    /* cogumelos danificados voltam inteiros (+5 cada), o
     * veneno sai; chamado na morte e na troca de fase */
    int i;
    for (i = 0; i < ROWS * COLS; i++) {
        if (mush[i]) {
            if ((mush[i] & 7) < 4)
                add_score(5);
            mush[i] = 4;
        }
    }
    recount_mushrooms();
}

static void respawn(void)
{
    player_x = 61;
    player_y = 180;
    invuln = 60;
    shot_on = 0;
    spawn_centipede();
    clear_critters();
    draw_scene();
    draw_entities();
}

/* ---------------- centopeia --------------------------------- */
static void spawn_extra_head(void)
{
    int i = free_seg_slot();
    if (i < 0)
        return;
    seg_on[i] = 1;
    seg_head[i] = 1;
    seg_pred[i] = -1;
    seg_y[i] = 0;
    seg_vdir[i] = 1;
    seg_bottomed[i] = 0;
    seg_dive[i] = 0;
    if (rnd(2)) {
        seg_x[i] = 0;
        seg_dir[i] = 1;
    } else {
        seg_x[i] = COLS - 1;
        seg_dir[i] = -1;
    }
    segs_alive++;
}

static void step_centipede(void)
{
    segs_dirty = 1;
    int ox[MAXSEG], oy[MAXSEG];
    int i;
    for (i = 0; i < MAXSEG; i++) {
        ox[i] = seg_x[i];
        oy[i] = seg_y[i];
    }
    for (i = 0; i < MAXSEG; i++) {
        int nx;
        if (!seg_on[i])
            continue;
        if (seg_pred[i] >= 0 && seg_on[seg_pred[i]]) {
            seg_x[i] = ox[seg_pred[i]];
            seg_y[i] = oy[seg_pred[i]];
            seg_dir[i] = seg_dir[seg_pred[i]];
            continue;
        }
        /* cabeca */
        if (seg_dive[i] > 0) {
            seg_dive[i]--;
            if (seg_y[i] < PLAYER_TOP_ROW)
                seg_y[i]++;
            continue;
        }
        nx = seg_x[i] + seg_dir[i];
        if (nx < 0 || nx >= COLS || mush[seg_y[i] * COLS + nx]) {
            if (nx >= 0 && nx < COLS &&
                (mush[seg_y[i] * COLS + nx] & 8) &&
                seg_y[i] < PLAYER_TOP_ROW) {
                /* cogumelo envenenado: mergulha para a area
                 * do jogador */
                seg_dive[i] = PLAYER_TOP_ROW - seg_y[i];
                seg_dir[i] = -seg_dir[i];
                seg_y[i]++;
                continue;
            }
            seg_dir[i] = -seg_dir[i];
            if (seg_vdir[i] > 0) {
                if (seg_y[i] >= ROWS - 1) {
                    seg_vdir[i] = -1;
                    seg_bottomed[i] = 1;
                    seg_y[i]--;
                } else {
                    seg_y[i]++;
                    if (seg_y[i] >= ROWS - 1)
                        seg_bottomed[i] = 1;
                }
            } else {
                if (seg_y[i] <= PLAYER_TOP_ROW) {
                    seg_vdir[i] = 1;
                    seg_y[i]++;
                } else {
                    seg_y[i]--;
                }
            }
        } else {
            seg_x[i] = nx;
        }
    }
}

/* ---------------- bichos ------------------------------------ */
static void update_spider(void)
{
    int cx, cy;
    if (!spider_on) {
        if (spider_timer > 0)
            spider_timer--;
        if (spider_timer <= 0) {
            spider_on = 1;
            spider_y = PLAYER_MIN_Y + rnd(24);
            spider_vy = rnd(2) ? 1 : -1;
            if (rnd(2)) {
                spider_x = -8;
                spider_vx = 1;
            } else {
                spider_x = 128;
                spider_vx = -1;
            }
            if (level_no >= 4)
                spider_vx *= 2;
        }
        return;
    }
    spider_x += spider_vx;
    spider_y += spider_vy;
    if (spider_y < PLAYER_MIN_Y - 6) {
        spider_y = PLAYER_MIN_Y - 6;
        spider_vy = 1;
    }
    if (spider_y > 186) {
        spider_y = 186;
        spider_vy = -1;
    }
    if ((frame_no & 31) == 0 && rnd(2))
        spider_vy = -spider_vy;
    if (spider_x < -10 || spider_x > 130) {
        spider_on = 0;
        spider_timer = 240 + rnd(240);
        return;
    }
    /* come o cogumelo sob o corpo */
    cx = (spider_x + 4) / CELL_W;
    cy = (spider_y + 3 - FIELD_Y) / CELL_H;
    if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS) {
        if (mush[cy * COLS + cx]) {
            mush[cy * COLS + cx] = 0;
            mushrooms_count--;
            redraw_cell(cx, cy);
        }
    }
}

static int player_area_mushrooms(void)
{
    int cx, cy, n = 0;
    for (cy = PLAYER_TOP_ROW; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            if (mush[cy * COLS + cx])
                n++;
    return n;
}

static void update_flea(void)
{
    int row;
    if (!flea_on) {
        if (flea_timer > 0)
            flea_timer--;
        if (flea_timer <= 0) {
            flea_timer = 90;
            if (player_area_mushrooms() < 5) {
                flea_on = 1;
                flea_hp = 2;
                flea_x = rnd(COLS) * CELL_W;
                flea_y = FIELD_Y - 7;
                flea_last_row = -1;
            }
        }
        return;
    }
    flea_y += flea_hp == 2 ? 2 : 3;
    row = (flea_y - FIELD_Y) / CELL_H;
    if (row != flea_last_row) {
        flea_last_row = row;
        if (row >= 0 && row < ROWS && rnd(10) < 6) {
            int cx = flea_x / CELL_W;
            if (!mush[row * COLS + cx]) {
                mush[row * COLS + cx] = 4;
                mushrooms_count++;
                redraw_cell(cx, row);
            }
        }
    }
    if (flea_y > 192) {
        flea_on = 0;
        flea_timer = 180;
    }
}

static void update_scorpion(void)
{
    int cx, cy;
    if (!scorp_on) {
        if (scorp_timer > 0)
            scorp_timer--;
        if (scorp_timer <= 0) {
            scorp_on = 1;
            scorp_y = FIELD_Y + (2 + rnd(10)) * CELL_H + 1;
            if (rnd(2)) {
                scorp_x = -8;
                scorp_vx = 1;
            } else {
                scorp_x = 128;
                scorp_vx = -1;
            }
        }
        return;
    }
    scorp_x += scorp_vx;
    if (scorp_x < -10 || scorp_x > 130) {
        scorp_on = 0;
        scorp_timer = 600 + rnd(450);
        return;
    }
    /* envenena o cogumelo sob o corpo */
    cx = (scorp_x + 4) / CELL_W;
    cy = (scorp_y + 2 - FIELD_Y) / CELL_H;
    if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS) {
        if (mush[cy * COLS + cx] && !(mush[cy * COLS + cx] & 8)) {
            mush[cy * COLS + cx] |= 8;
            poisoned_count++;
            redraw_cell(cx, cy);
        }
    }
}

/* ---------------- tiro e colisoes --------------------------- */
static int boxes_overlap(int x1, int y1, int w1, int h1,
                         int x2, int y2, int w2, int h2)
{
    if (x1 + w1 <= x2) return 0;
    if (x2 + w2 <= x1) return 0;
    if (y1 + h1 <= y2) return 0;
    if (y2 + h2 <= y1) return 0;
    return 1;
}

static void kill_segment(int i)
{
    int j;
    int was_head = seg_head[i];
    add_score(was_head ? 100 : 10);
    segs_killed++;
    /* o segmento vira cogumelo */
    if (!mush[seg_y[i] * COLS + seg_x[i]])
        mushrooms_count++;
    mush[seg_y[i] * COLS + seg_x[i]] = 4;
    redraw_cell(seg_x[i], seg_y[i]);
    seg_on[i] = 0;
    seg_head[i] = 0;
    segs_alive--;
    segs_dirty = 1;
    /* o seguinte vira cabeca nova: a centopeia parte em duas */
    for (j = 0; j < MAXSEG; j++) {
        if (seg_on[j] && seg_pred[j] == i) {
            seg_pred[j] = -1;
            seg_head[j] = 1;
            seg_dir[j] = seg_dir[i];
            seg_vdir[j] = 1;
            splits_count++;
        }
    }
    sfx_start(2);
}

static void update_shot(void)
{
    int step, i, cx, cy;
    if (!shot_on)
        return;
    for (step = 0; step < 3; step++) {
        shot_y -= 2;
        if (shot_y < FIELD_Y) {
            shot_on = 0;
            return;
        }
        /* segmento? */
        cx = shot_x / CELL_W;
        cy = (shot_y - FIELD_Y) / CELL_H;
        for (i = 0; i < MAXSEG; i++) {
            if (seg_on[i] && seg_x[i] == cx && seg_y[i] == cy) {
                kill_segment(i);
                shot_on = 0;
                return;
            }
        }
        if (spider_on &&
            boxes_overlap(shot_x, shot_y, 1, 4,
                          spider_x, spider_y, 8, 6)) {
            int dy = spider_y - player_y;
            if (dy < 0)
                dy = -dy;
            add_score(dy < 16 ? 900 : dy < 40 ? 600 : 300);
            spiders_killed++;
            spider_on = 0;
            spider_timer = 300 + rnd(240);
            shot_on = 0;
            sfx_start(5);
            return;
        }
        if (flea_on &&
            boxes_overlap(shot_x, shot_y, 1, 4,
                          flea_x, flea_y, 4, 7)) {
            flea_hp--;
            shot_on = 0;
            if (flea_hp <= 0) {
                add_score(200);
                fleas_killed++;
                flea_on = 0;
                flea_timer = 240;
                sfx_start(5);
            } else {
                sfx_start(3);
            }
            return;
        }
        if (scorp_on &&
            boxes_overlap(shot_x, shot_y, 1, 4,
                          scorp_x, scorp_y, 8, 6)) {
            add_score(1000);
            scorps_killed++;
            scorp_on = 0;
            scorp_timer = 600 + rnd(450);
            shot_on = 0;
            sfx_start(5);
            return;
        }
        /* cogumelo? */
        if (mush[cy * COLS + cx]) {
            unsigned char m = mush[cy * COLS + cx];
            int hp = (m & 7) - 1;
            shot_on = 0;
            if (hp <= 0) {
                mush[cy * COLS + cx] = 0;
                mushrooms_count--;
                if (m & 8)
                    poisoned_count--;
                add_score(1);
            } else {
                mush[cy * COLS + cx] =
                    (unsigned char)((m & 8) | hp);
            }
            redraw_cell(cx, cy);
            sfx_start(3);
            return;
        }
    }
}

static int player_blocked(int nx, int ny)
{
    /* cogumelo na area do jogador bloqueia o atirador */
    int cx1 = (nx + 1) / CELL_W;
    int cx2 = (nx + 5) / CELL_W;
    int cy1 = (ny + 1 - FIELD_Y) / CELL_H;
    int cy2 = (ny + 6 - FIELD_Y) / CELL_H;
    int cx, cy;
    for (cy = cy1; cy <= cy2; cy++)
        for (cx = cx1; cx <= cx2; cx++)
            if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS)
                if (mush[cy * COLS + cx])
                    return 1;
    return 0;
}

static void update_player(int input)
{
    int nx = player_x;
    int ny = player_y;
    if (input & MOVE_LEFT) nx -= 2;
    if (input & MOVE_RIGHT) nx += 2;
    if (input & MOVE_UP) ny -= 2;
    if (input & MOVE_DOWN) ny += 2;
    if (nx < 0) nx = 0;
    if (nx > 121) nx = 121;
    if (ny < PLAYER_MIN_Y) ny = PLAYER_MIN_Y;
    if (ny > 185) ny = 185;
    if (!player_blocked(nx, player_y))
        player_x = nx;
    if (!player_blocked(player_x, ny))
        player_y = ny;
    if (input & MOVE_FIRE) {
        if (!shot_on) {
            shot_on = 1;
            shot_x = player_x + 3;
            shot_y = player_y - 4;
            shots_fired++;
            sfx_start(1);
        }
    }
}

static int player_hit(void)
{
    int i;
    if (invuln > 0)
        return 0;
    for (i = 0; i < MAXSEG; i++) {
        if (!seg_on[i])
            continue;
        if (boxes_overlap(player_x + 1, player_y + 1, 5, 6,
                          seg_x[i] * CELL_W,
                          FIELD_Y + seg_y[i] * CELL_H, 4, 8))
            return 1;
    }
    if (spider_on &&
        boxes_overlap(player_x + 1, player_y + 1, 5, 6,
                      spider_x, spider_y, 8, 6))
        return 1;
    if (flea_on &&
        boxes_overlap(player_x + 1, player_y + 1, 5, 6,
                      flea_x, flea_y, 4, 7))
        return 1;
    if (scorp_on &&
        boxes_overlap(player_x + 1, player_y + 1, 5, 6,
                      scorp_x, scorp_y, 8, 6))
        return 1;
    return 0;
}


/* ---------------- partida ----------------------------------- */
static void death_animation(void)
{
    int i;
    sfx_start(4);
    for (i = 0; i < 45; i++) {
        erase_entities();
        if (i & 2)
            rect_fast(player_x, player_y, 7, 7, C_RED);
        else
            redraw_rect_cells(player_x, player_y, 7, 7);
        draw_entities();
        /* draw_entities redesenha o atirador; apaga por cima */
        if (i & 2)
            rect_fast(player_x, player_y, 7, 7, C_RED);
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static void play_game(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    deaths_count = 0;
    phases_cleared = 0;
    shots_fired = 0;
    segs_killed = 0;
    splits_count = 0;
    spiders_killed = 0;
    fleas_killed = 0;
    scorps_killed = 0;
    next_extra = 12000;
    rng_state = (int)ticks | 1;
    title_mode = 0;
    setup_level(1);
    respawn();

    while (lives > 0) {
        int input, dt, step, result = 0;
        unsigned int now = ticks;
        static unsigned int last_ticks;
        dt = (int)((now - last_ticks) / 12U);
        last_ticks = now;
        if (dt < 1) dt = 1;
        if (dt > 3) dt = 3;
        frame_no++;

        input = read_input();
        erase_entities();
        for (step = 0; step < dt; step++) {
            if (result != 0)
                break;
            update_player(input);
            update_shot();
            seg_timer--;
            if (seg_timer <= 0) {
                seg_timer = seg_interval;
                step_centipede();
            }
            if (heads_queued > 0) {
                heads_timer--;
                if (heads_timer <= 0) {
                    heads_timer = 150;
                    heads_queued--;
                    spawn_extra_head();
                }
            }
            update_spider();
            update_flea();
            update_scorpion();
            if (invuln > 0)
                invuln--;
            if (segs_alive <= 0 && heads_queued <= 0)
                result = 2;             /* fase limpa */
            else if (player_hit())
                result = 1;             /* morreu */
        }

        if (result == 2) {
            int i;
            phases_cleared++;
            draw_entities();
            draw_hud(0);
            sfx_start(6);
            for (i = 0; i < 60; i++) {
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            level_no++;
            restore_mushrooms();
            scatter_mushrooms(5, PLAYER_TOP_ROW - 2);
            setup_level(0);
            respawn();
            continue;
        }
        if (result == 1) {
            lives--;
            deaths_count++;
            draw_hud(0);
            death_animation();
            if (lives <= 0)
                return;
            restore_mushrooms();
            respawn();
            continue;
        }
        draw_entities();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title(void)
{
    int i;
    level_no = 1;
    score = 0;
    lives = 3;
    rng_state = 12345;
    title_mode = 1;
    setup_level(1);
    /* centopeia posada atravessando o campo */
    for (i = 0; i < MAXSEG; i++)
        seg_on[i] = 0;
    for (i = 0; i < 10; i++) {
        seg_on[i] = 1;
        seg_head[i] = i == 0 ? 1 : 0;
        seg_x[i] = 21 - i;
        seg_y[i] = 5;
    }
    segs_alive = 10;
    spider_on = 1;
    spider_x = 96;
    spider_y = 168;
    flea_on = 0;
    scorp_on = 0;
    shot_on = 0;
    invuln = 0;
    player_x = 61;
    player_y = 180;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el(8, 0, "CENTI-", C_YELLOW, 2);
    sg_text_el(16, 11, "PEDE", C_YELLOW, 2);
    /* fileira de blocos da centopeia */
    for (i = 0; i < 10; i++)
        rect_fast(24 + i * 8, 88, 7, 7,
                  i == 9 ? C_YELLOW : C_GREEN);
    if (hi_score > 0) {
        sg_text_el(10, 27, "RECORDE", C_GREEN, 1);
        sg_num_el(39, 27, hi_score, 5, C_YELLOW);
    } else
        sg_text_el(10, 27, "ATIRE NELES", C_GREEN, 1);
    sg_text_el(8, 33, "O P Q A MOVE", C_GREEN, 1);
    sg_text_el(0, 38, "M ATIRA FOGO JOY", C_GREEN, 1);
    sg_text_el_c(2, 43, "MARCELO COELHO SILVA", C_YELLOW);
    drawn_player = 0;
    drawn_shot = 0;
    drawn_spider = 0;
    drawn_flea = 0;
    drawn_scorp = 0;
    for (i = 0; i < MAXSEG; i++)
        drawn_seg_on[i] = 0;
    return;
#endif
    draw_scene();
    title_mode = 1;
    draw_entities();
    rect_fast(10, 44, 108, 74, C_GREEN);
    rect_fast(12, 46, 104, 70, C_BG);
#ifndef MONO
    draw_text_c(54, "CENTIPEDE", C_RED, 2);
#endif
    draw_text_c(52, "CENTIPEDE", C_YELLOW, 2);
    draw_text_c(68, "MC-1000", C_YELLOW, 2);
    draw_text_c(84, "ATIRE NA CENTOPEIA", C_GREEN, 1);
    draw_text_c(94, "CUIDADO COM A ARANHA", C_GREEN, 1);
    if (hi_score > 0) {
        draw_text(34, 106, "RECORDE", C_GREEN, 1);
        draw_num(66, 106, hi_score, 5, C_YELLOW);
    }
    rect_fast(0, 160, 128, 32, C_BG);
    draw_text_c(162, "O P LADOS Q SOBE A DESCE", C_GREEN, 1);
    draw_text_c(171, "M OU ESPACO ATIRA", C_GREEN, 1);
    draw_text_c(182, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
    /* entidades do titulo nao sao apagadas no loop */
    drawn_player = 0;
    drawn_shot = 0;
    drawn_spider = 0;
    drawn_flea = 0;
    drawn_scorp = 0;
    for (i = 0; i < MAXSEG; i++)
        drawn_seg_on[i] = 0;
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
            sg_text_el(0, 38, "M ATIRA FOGO JOY", c, 1);
#else
            rect_fast(8, 132, 112, 9, C_BG);
            if ((frame_no >> 4) & 1)
                draw_text_c(133, "M TECLADO - FOGO JOYSTICK",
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
    sg_text_el(9, 4, "FIM DE", C_YELLOW, 2);
    sg_text_el(17, 15, "JOGO", C_YELLOW, 2);
    sg_text_el(10, 27, "PONTOS", C_GREEN, 1);
    sg_num_el(35, 27, score, 5, C_YELLOW);
    sg_text_el(10, 32, "FASES", C_GREEN, 1);
    sg_num_el(35, 32, phases_cleared, 2, C_YELLOW);
    sg_text_el(10, 37, "RECORDE", C_GREEN, 1);
    sg_num_el(39, 37, hi_score, 5, C_YELLOW);
    if (score >= hi_score && score > 0)
        sg_text_el(6, 42, "NOVO RECORDE!", C_RED, 1);
    else
        sg_text_el(12, 42, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(14, 52, 100, 84, C_GREEN);
    rect_fast(16, 54, 96, 80, C_BG);
#ifndef MONO
    draw_text_c(64, "FIM DE JOGO", C_RED, 2);
#endif
    draw_text_c(62, "FIM DE JOGO", C_YELLOW, 2);
    draw_text(26, 86, "PONTOS", C_GREEN, 1);
    draw_num(54, 86, score, 5, C_YELLOW);
    draw_text(26, 96, "FASES", C_GREEN, 1);
    draw_num(54, 96, phases_cleared, 2, C_YELLOW);
    draw_text(26, 106, "RECORDE", C_GREEN, 1);
    draw_num(58, 106, hi_score, 5, C_YELLOW);
    if (score >= hi_score) {
        if (score > 0)
            draw_text_c(118, "NOVO RECORDE!", C_RED, 1);
    }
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
