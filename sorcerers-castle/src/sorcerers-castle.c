/*
 * SORCERER'S CASTLE MC-1000 - conversao homebrew para o CCE MC-1000
 * -----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do Sorcerer's Castle (aventura
 * /RPG de masmorra do Sinclair ZX81): explorar o castelo sala a
 * sala, lutar com os monstros, juntar tesouros e itens, achar a
 * chave, abrir a porta da camara e enfrentar o feiticeiro.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho, som, texto ou
 * mapa do original foi copiado: os tres andares de 16x12 celulas,
 * os desenhos e os sons sao originais, feitos para o hardware do
 * MC-1000. Sequencia 07 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.
 *
 * Regras desta conversao (combate por turnos): andar contra um
 * monstro ataca; depois de cada acao do jogador os monstros agem
 * (perseguem se estiverem perto, atacam se estiverem ao lado).
 * Tesouro vale 150 pontos e 50 de ouro, chave e espada 100,
 * pocao 25 (fogo bebe a pocao e cura 8), monstro morto 100,
 * abrir a porta 50 e o feiticeiro 1000, deixando a coroa: com a
 * coroa, saia pela escada para subir de andar (3 andares, cada
 * um com mais monstros e monstros mais fortes; o feiticeiro
 * tambem lanca feitico a distancia). Vencer o 3o andar vence o
 * jogo. Uma vida: HP zerado e o fim. Um jogador.
 *
 * Motor no padrao provado das sequencias 01-06:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada na
 *    partida, placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da ROM
 *    NAO encadeada; tick proprio de 368 Hz, matriz lida direto
 *    pelo AY-3-8910 (reg7 reescrito a cada varredura), desenho
 *    incremental (so a celula que muda redesenha).
 *  - Tres variantes do mesmo fonte:
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/
 *    azul/vermelho) - chao azul, paredes vermelhas, cavaleiro e
 *    tesouros amarelos, monstros e feiticeiro verdes.
 *    fiel monocromatica RG6/HGR (-DMONO): 256x192, porta
 *    0x80 = 0x9E (CSS=1: branco/preto), preto sobre branco como
 *    no ZX81; as coordenadas logicas continuam 128x192 e cada
 *    pixel logico ocupa 2 px RG6.
 *    blocos SG6 (-DSG6): semigrafico 6, 64x48 elementos, porta
 *    0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1, CSS=0), 512 bytes de
 *    VRAM, uma cor por celula de 2x3 elementos. Cada celula do
 *    castelo (8x12 logicos) vira 4x3 elementos, exatamente uma
 *    fileira de celulas de caractere de altura, para a cor nao
 *    sangrar entre andares do mapa; chao preto, paredes
 *    vermelhas, cavaleiro amarelo, monstros verdes, feiticeiro
 *    azul. No MC-1000 de fabrica o A/S e global na porta $80: a
 *    tela inteira e texto, SG4 ou SG6, sem misturar texto com
 *    blocos, entao placar e mensagens vao em letras de bloco.
 *    O EMU1000 nao renderiza SG6, entao a variante e conferida
 *    em harness proprio (tests/smoke_z80.py decodifica o SG6
 *    pelo datasheet do MC6847), sem teste em hardware real.
 *  - Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick (Q desce); M/espaco = teclado (Q sobe,
 *    A desce, O/P lados). Sem isso Q geraria sobe+desce e
 *    cancelaria.
 *
 * Controles: O/P esquerda/direita, Q sobe, A desce (teclado) ou
 * joystick 1 nas quatro direcoes; M/espaco ou fogo bebe pocao.
 * Andar contra monstro ataca; andar contra a porta com a chave
 * abre a porta.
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
#define C_WALL   3              /* paredes vermelhas */
#define C_PLAYER 1
#define C_MON    0
#define C_BOSS   2
#define C_ITEM   1
#define C_DOOR   0
#define C_EXIT   2
#define C_POTION 3
#define C_DETAIL 4
#define C_DOT    2
#elif !defined(MONO)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     2              /* chao azul */
#define C_WALL   3              /* paredes vermelhas */
#define C_PLAYER 1
#define C_MON    0
#define C_BOSS   0
#define C_ITEM   1
#define C_DOOR   0
#define C_EXIT   0
#define C_POTION 3
#define C_DETAIL 2
#define C_DOT    0
#else
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define C_GREEN  0
#define C_YELLOW 0
#define C_BLUE   0
#define C_RED    0
#define C_BG     1
#define C_WALL   0
#define C_PLAYER 0
#define C_MON    0
#define C_BOSS   0
#define C_ITEM   0
#define C_DOOR   0
#define C_EXIT   0
#define C_POTION 0
#define C_DETAIL 1
#define C_DOT    0
#endif

#define HUD_H    24
#define COLS     16
#define ROWS     12
#define CELL_W   8
#define CELL_H   12
#define NMON     5

/* codigos da grade */
#define G_FLOOR   0
#define G_WALL    1
#define G_DOOR    2
#define G_TREASURE 3
#define G_POTION  4
#define G_KEY     5
#define G_SWORD   6
#define G_EXIT    7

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

#ifndef SG6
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


#endif /* !SG6: texto em pixel */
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
 * 1 ponto, 2 pilula, 3 monstro comido, 4 fruta, 5 morte,
 * 6 fase limpa, 7 vida extra */
static int sfx_kind;

static void sfx_start(int kind)
{
    sfx_kind = kind;
    if (kind == 1) sfx_frames = 4;
    else if (kind == 2) sfx_frames = 18;
    else if (kind == 3) sfx_frames = 20;
    else if (kind == 4) sfx_frames = 16;
    else if (kind == 5) sfx_frames = 45;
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
        ay_tone(0, 160 - sfx_frames * 24, 8);            /* ponto */
    } else if (sfx_kind == 2) {
        ay_tone(0, 320 - (18 - sfx_frames) * 14, 11);    /* pilula */
    } else if (sfx_kind == 3) {
        ay_tone(0, 80 + (20 - sfx_frames) * 10, 12);     /* monstro */
        ay_noise(8, 6);
    } else if (sfx_kind == 4) {
        ay_tone(0, 127 - ((16 - sfx_frames) / 4) * 21, 11);
    } else if (sfx_kind == 5) {
        ay_tone(0, 80 + (45 - sfx_frames) * 16, 12);     /* morte */
        ay_noise(10, 9);
    } else if (sfx_kind == 6) {
        ay_tone(0, 255 - ((60 - sfx_frames) / 12) * 40, 11);
    } else {
        ay_tone(0, 127 - ((30 - sfx_frames) / 6) * 16, 11);
    }
}

/* ---------------- estado exposto (smoke test le pelo .map) -- */
/* posicoes em celulas do castelo: x 0..15, y 0..11 */
int player_x, player_y;
int player_hp, max_hp;
int level_no;                   /* andar, comeca em 1 */
unsigned int score;
int lives;
int deaths_count;
int phases_cleared;
int victory;
int gold;
int potions;
int has_key, has_sword, has_crown;
int kills, treasures_found;
int turns;
int msg_code;
int boss_x, boss_y, boss_hp, boss_alive;
int mon_x[NMON], mon_y[NMON], mon_hp[NMON], mon_alive[NMON];
unsigned char grid[ROWS * COLS];

static unsigned int hi_score;
static int rng_state;
static int frame_no;
static int hud_score, hud_hp, hud_level, hud_gold;
static int level_done;          /* 1 subiu de andar */
static int game_done;           /* 1 morreu ou venceu */

static const char *const castle_def[3][ROWS] = {
    {
        "################",
        "#P....#....#.$Z#",
        "#.....#....#...#",
        "#..M..+....D.X.#",
        "#.########.#...#",
        "#....$.....#####",
        "#.####.###.....#",
        "#K...#...#..M..#",
        "#....#.$.#.###.#",
        "#.M......#...+.#",
        "#....S...#.....#",
        "################"
    },
    {
        "################",
        "#P..#......#Z$.#",
        "#...#..M...#...#",
        "#.+...###..D.X.#",
        "#.....#.#..#...#",
        "###.###.#.######",
        "#...$...#......#",
        "#.#####.####.#.#",
        "#K....#....#.#.#",
        "#..M..#.M..#...#",
        "#..S..#..$...+.#",
        "################"
    },
    {
        "################",
        "#P....#....#.Z$#",
        "#.##..#..M.#...#",
        "#..#..+....D.X.#",
        "#..#.#####.#...#",
        "#....$...#.#####",
        "#.######.#.....#",
        "#K.....#.#.###.#",
        "#.####.#...#...#",
        "#....#...M.#.+.#",
        "#.M..S...$.#...#",
        "################"
    }
};

/* monstros extras dos andares 2 e 3 (chao livre nos 3 mapas) */
static const int extra_x[2] = { 8, 10 };
static const int extra_y[2] = { 8, 9 };

#define MSG_NONE    0
#define MSG_WALL    1
#define MSG_LOCKED  2
#define MSG_OPEN    3
#define MSG_TREASURE 4
#define MSG_POTION  5
#define MSG_KEY     6
#define MSG_SWORD   7
#define MSG_HIT     8
#define MSG_KILL    9
#define MSG_HURT    10
#define MSG_DRINK   11
#define MSG_NOPOTION 12
#define MSG_BOSS    13
#define MSG_CROWN   14
#define MSG_NOCROWN 15
#define MSG_MAGIC   16
#define MSG_ENTER   17

static const char *const msg_text[18] = {
    "EXPLORE O CASTELO",
    "PAREDE",
    "PORTA TRANCADA",
    "PORTA ABERTA!",
    "TESOURO! OURO +50",
    "PEGOU UMA POCAO",
    "PEGOU A CHAVE!",
    "ESPADA MAGICA!",
    "ACERTOU O MONSTRO",
    "MONSTRO MORTO! +100",
    "MONSTRO FERIU VOCE",
    "BEBEU POCAO HP +8",
    "SEM POCAO",
    "O FEITICEIRO!",
    "COROA! SAIA PELA ESCADA",
    "SEM COROA NAO SAI",
    "FEITICO DO FEITICEIRO!",
    "ACHE A CHAVE E A COROA"
};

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
}

/* ---------------- desenho das celulas e entidades ---------- */
/* sprites 6x10 em pixel (CG6/RG6); no SG6 viram blocos 4x3 */
static const unsigned char spr_player[10] = {
    0x1C, 0x1C, 0x0E, 0x3F, 0x2A, 0x3F, 0x1C, 0x1C, 0x14, 0x22
};
static const unsigned char spr_mon[10] = {
    0x22, 0x3E, 0x2A, 0x3E, 0x1C, 0x3F, 0x2A, 0x1C, 0x14, 0x22
};
static const unsigned char spr_boss[10] = {
    0x08, 0x1C, 0x3E, 0x1C, 0x2A, 0x3F, 0x3F, 0x1C, 0x1C, 0x3E
};

static void draw_sprite(int cx, int cy, const unsigned char *spr,
                        unsigned char c)
{
    int x = cx * CELL_W;
    int y = HUD_H + cy * CELL_H;
#ifdef SG6
    (void)spr;
    rect_fast(x + 1, y + 1, 6, 10, c);
    plot(x + 2, y + 4, C_DETAIL);
    plot(x + 5, y + 4, C_DETAIL);
#else
    int r, col;
    for (r = 0; r < 10; r++)
        for (col = 0; col < 6; col++)
            if (spr[r] & (0x20 >> col))
                plot(x + 1 + col, y + 1 + r, c);
    plot(x + 2, y + 4, C_DETAIL);
    plot(x + 5, y + 4, C_DETAIL);
#endif
}

static void draw_cell(int cx, int cy)
{
    int x, y, i;
    unsigned char g;
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return;
    x = cx * CELL_W;
    y = HUD_H + cy * CELL_H;
    g = grid[cy * COLS + cx];
    if (g == G_WALL) {
        rect_fast(x, y, CELL_W, CELL_H, C_WALL);
#ifndef SG6
        rect_fast(x, y + 5, CELL_W, 1, C_DETAIL);
        rect_fast(x + 3, y, 1, 5, C_DETAIL);
        rect_fast(x + 6, y + 6, 1, 6, C_DETAIL);
#endif
    } else {
        rect_fast(x, y, CELL_W, CELL_H, C_BG);
        if (g == G_FLOOR) {
            plot(x + 3, y + 6, C_DOT);
            plot(x + 4, y + 6, C_DOT);
        } else if (g == G_DOOR) {
            rect_fast(x + 1, y + 1, 6, 10, C_DOOR);
            rect_fast(x + 3, y + 1, 1, 10, C_DETAIL);
            plot(x + 5, y + 6, C_ITEM);
            plot(x + 5, y + 7, C_ITEM);
        } else if (g == G_TREASURE) {
            rect_fast(x + 1, y + 5, 6, 5, C_ITEM);
            rect_fast(x + 1, y + 7, 6, 1, C_DETAIL);
            plot(x + 3, y + 4, C_ITEM);
            plot(x + 4, y + 4, C_ITEM);
        } else if (g == G_POTION) {
            rect_fast(x + 3, y + 3, 2, 2, C_POTION);
            rect_fast(x + 2, y + 5, 4, 5, C_POTION);
            plot(x + 3, y + 6, C_DETAIL);
        } else if (g == G_KEY) {
            rect_fast(x + 2, y + 3, 3, 3, C_ITEM);
            plot(x + 3, y + 4, C_BG);
            rect_fast(x + 4, y + 6, 1, 4, C_ITEM);
            plot(x + 5, y + 8, C_ITEM);
            plot(x + 5, y + 9, C_ITEM);
        } else if (g == G_SWORD) {
            plot(x + 5, y + 2, C_ITEM);
            plot(x + 4, y + 3, C_ITEM);
            plot(x + 3, y + 4, C_ITEM);
            plot(x + 2, y + 5, C_ITEM);
            rect_fast(x + 1, y + 6, 3, 1, C_ITEM);
            plot(x + 1, y + 7, C_ITEM);
        } else if (g == G_EXIT) {
            rect_fast(x + 1, y + 2, 6, 2, C_EXIT);
            rect_fast(x + 1, y + 5, 6, 2, C_EXIT);
            rect_fast(x + 1, y + 8, 6, 2, C_EXIT);
        }
    }
    if (boss_alive && cx == boss_x && cy == boss_y)
        draw_sprite(cx, cy, spr_boss, C_BOSS);
    for (i = 0; i < NMON; i++)
        if (mon_alive[i] && cx == mon_x[i] && cy == mon_y[i])
            draw_sprite(cx, cy, spr_mon, C_MON);
    if (cx == player_x && cy == player_y)
        draw_sprite(cx, cy, spr_player, C_PLAYER);
}

static void draw_msg(void)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    rect_fast(0, 168, 128, 20, C_BG);
    sg_text_el_c(1, 42, msg_text[msg_code], C_YELLOW);
#else
    rect_fast(0, 168, 128, 9, C_BG);
    draw_text_c(170, msg_text[msg_code], C_YELLOW, 1);
    rect_fast(0, 180, 128, 9, C_BG);
    draw_text(2, 182, "POCAO", C_GREEN, 1);
    draw_num(26, 182, potions, 1, C_YELLOW);
    if (has_key)
        draw_text(36, 182, "CHAVE", C_YELLOW, 1);
    if (has_sword)
        draw_text(62, 182, "ESPADA", C_YELLOW, 1);
    if (has_crown)
        draw_text(92, 182, "COROA", C_YELLOW, 1);
#endif
}

static void set_msg(int code)
{
    msg_code = code;
    draw_msg();
}

static void draw_hud(int force)
{
#ifdef SG6
    /* placar em letras de bloco: pontos | HP | andar.
     * Sem texto misturado com blocos (A/S global). */
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 96);
        hud_score = hud_hp = hud_level = hud_gold = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        memset((void *)0x8000, 0, 10);
        memset((void *)0x8020, 0, 10);
        sg_num_el(0, 0, score, 5, C_YELLOW);
        mirror_score();
    }
    if (player_hp != hud_hp) {
        hud_hp = player_hp;
        memset((void *)0x800B, 0, 9);
        memset((void *)0x802B, 0, 9);
        sg_text_el(22, 0, "HP", C_GREEN, 1);
        sg_num_el(31, 0, player_hp > 0 ? player_hp : 0, 2, C_YELLOW);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        memset((void *)0x8014, 0, 8);
        memset((void *)0x8034, 0, 8);
        sg_text_el(40, 0, "NIV", C_GREEN, 1);
        sg_num_el(53, 0, level_no, 1, C_YELLOW);
    }
    if (gold != hud_gold) {
        hud_gold = gold;
        memset((void *)0x801C, 0, 4);
        memset((void *)0x803C, 0, 4);
        sg_num_el(56, 0, gold, 2, C_YELLOW);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_BG);
        rect_fast(0, HUD_H - 1, 128, 1, C_WALL);
        draw_text(2, 2, "PONTOS", C_GREEN, 1);
        draw_text(2, 10, "RECORDE", C_GREEN, 1);
        draw_text(66, 2, "HP", C_GREEN, 1);
        draw_text(66, 10, "ANDAR", C_GREEN, 1);
        draw_text(102, 2, "OURO", C_GREEN, 1);
        hud_score = hud_hp = hud_level = hud_gold = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 2, 24, 5, C_BG);
        draw_num(30, 2, score, 5, C_YELLOW);
        mirror_score();
    }
    if ((int)hi_score != hud_gold) {
        /* reusa hud_gold como cache do recorde no pixel */
        hud_gold = (int)hi_score;
        rect_fast(34, 10, 24, 5, C_BG);
        draw_num(34, 10, hi_score, 5, C_YELLOW);
    }
    if (player_hp != hud_hp) {
        hud_hp = player_hp;
        rect_fast(78, 2, 12, 5, C_BG);
        draw_num(78, 2, player_hp > 0 ? player_hp : 0, 2, C_YELLOW);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(90, 10, 8, 5, C_BG);
        draw_num(90, 10, level_no, 1, C_YELLOW);
    }
    rect_fast(102, 10, 20, 5, C_BG);
    draw_num(102, 10, gold, 3, C_YELLOW);
#endif
}

static void draw_scene(void)
{
    int cx, cy;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, HUD_H, 128, 192 - HUD_H, C_BG);
#endif
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    draw_hud(1);
    draw_msg();
}

/* ---------------- andar, combate e turnos ------------------ */
static void setup_level(void)
{
    int cx, cy, i, nmon;
    for (i = 0; i < NMON; i++) {
        mon_alive[i] = 0;
        mon_hp[i] = 0;
        mon_x[i] = -1;
        mon_y[i] = -1;
    }
    boss_alive = 0;
    boss_hp = 0;
    has_key = 0;
    has_crown = 0;
    nmon = 0;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++) {
            char c = castle_def[level_no - 1][cy][cx];
            unsigned char g = G_FLOOR;
            if (c == '#')
                g = G_WALL;
            else if (c == 'D')
                g = G_DOOR;
            else if (c == '$')
                g = G_TREASURE;
            else if (c == '+')
                g = G_POTION;
            else if (c == 'K')
                g = G_KEY;
            else if (c == 'S')
                g = G_SWORD;
            else if (c == 'X')
                g = G_EXIT;
            else if (c == 'P') {
                player_x = cx;
                player_y = cy;
            } else if (c == 'Z') {
                boss_x = cx;
                boss_y = cy;
                boss_alive = 1;
                boss_hp = 14 + level_no * 4;
            } else if (c == 'M') {
                if (nmon < NMON) {
                    mon_x[nmon] = cx;
                    mon_y[nmon] = cy;
                    mon_hp[nmon] = 5 + level_no * 2;
                    mon_alive[nmon] = 1;
                    nmon++;
                }
            }
            grid[cy * COLS + cx] = g;
        }
    /* andares 2 e 3 ganham monstros extras */
    for (i = 0; i < level_no - 1; i++) {
        if (nmon < NMON) {
            mon_x[nmon] = extra_x[i];
            mon_y[nmon] = extra_y[i];
            mon_hp[nmon] = 5 + level_no * 2;
            mon_alive[nmon] = 1;
            nmon++;
        }
    }
    level_done = 0;
    msg_code = MSG_ENTER;
}

static int monster_at(int cx, int cy)
{
    int i;
    for (i = 0; i < NMON; i++)
        if (mon_alive[i] && mon_x[i] == cx && mon_y[i] == cy)
            return i;
    return -1;
}

static int cell_free_for_monster(int cx, int cy)
{
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return 0;
    if (grid[cy * COLS + cx] != G_FLOOR)
        return 0;
    if (cx == player_x && cy == player_y)
        return 0;
    if (monster_at(cx, cy) >= 0)
        return 0;
    if (boss_alive && cx == boss_x && cy == boss_y)
        return 0;
    return 1;
}

static int dist_to_player(int cx, int cy)
{
    int dx = cx - player_x;
    int dy = cy - player_y;
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    return dx + dy;
}

static void hurt_player(int dmg, int magic)
{
    player_hp -= dmg;
    if (player_hp <= 0) {
        player_hp = 0;
        lives = 0;
        deaths_count++;
        game_done = 1;
        sfx_start(5);
    } else if (magic) {
        set_msg(MSG_MAGIC);
        sfx_start(2);
    } else {
        set_msg(MSG_HURT);
        sfx_start(4);
    }
    draw_hud(0);
}

static void monster_turn(void)
{
    int i, d, nx, ny, stepx, stepy;
    if (game_done)
        return;
    if (level_done)
        return;
    for (i = 0; i < NMON; i++) {
        if (!mon_alive[i])
            continue;
        if (game_done)
            return;
        d = dist_to_player(mon_x[i], mon_y[i]);
        if (d == 1) {
            hurt_player(1 + rnd(3) + level_no - 1, 0);
            continue;
        }
        nx = mon_x[i];
        ny = mon_y[i];
        if (d <= 7) {
            stepx = 0;
            stepy = 0;
            if (player_x > mon_x[i])
                stepx = 1;
            else if (player_x < mon_x[i])
                stepx = -1;
            if (player_y > mon_y[i])
                stepy = 1;
            else if (player_y < mon_y[i])
                stepy = -1;
            if (rnd(2) == 0) {
                if (stepx != 0 && cell_free_for_monster(nx + stepx, ny))
                    nx += stepx;
                else if (stepy != 0 && cell_free_for_monster(nx, ny + stepy))
                    ny += stepy;
            } else {
                if (stepy != 0 && cell_free_for_monster(nx, ny + stepy))
                    ny += stepy;
                else if (stepx != 0 && cell_free_for_monster(nx + stepx, ny))
                    nx += stepx;
            }
        } else if (rnd(2) == 0) {
            int dir = rnd(4);
            if (dir == 0)
                nx++;
            else if (dir == 1)
                nx--;
            else if (dir == 2)
                ny++;
            else
                ny--;
            if (!cell_free_for_monster(nx, ny)) {
                nx = mon_x[i];
                ny = mon_y[i];
            }
        }
        if (nx != mon_x[i] || ny != mon_y[i]) {
            int ox = mon_x[i];
            int oy = mon_y[i];
            mon_x[i] = nx;
            mon_y[i] = ny;
            draw_cell(ox, oy);
            draw_cell(nx, ny);
        }
    }
    /* o feiticeiro: ao lado bate forte, de longe lanca feitico */
    if (boss_alive && !game_done) {
        d = dist_to_player(boss_x, boss_y);
        if (d == 1) {
            hurt_player(2 + rnd(4) + level_no - 1, 0);
        } else if (d <= 3) {
            if (rnd(2) == 0)
                hurt_player(1 + rnd(3), 1);
        }
    }
}

static void attack_monster(int i)
{
    int dmg = 2 + rnd(4);
    if (has_sword)
        dmg += 3;
    mon_hp[i] -= dmg;
    if (mon_hp[i] <= 0) {
        mon_alive[i] = 0;
        kills++;
        add_score(100);
        set_msg(MSG_KILL);
        sfx_start(3);
        draw_cell(mon_x[i], mon_y[i]);
    } else {
        set_msg(MSG_HIT);
        sfx_start(1);
    }
    draw_hud(0);
}

static void attack_boss(void)
{
    int dmg = 2 + rnd(4);
    if (has_sword)
        dmg += 3;
    boss_hp -= dmg;
    if (boss_hp <= 0) {
        boss_alive = 0;
        kills++;
        has_crown = 1;
        add_score(1000);
        set_msg(MSG_CROWN);
        sfx_start(6);
        draw_cell(boss_x, boss_y);
        draw_msg();
    } else {
        set_msg(MSG_BOSS);
        sfx_start(1);
    }
    draw_hud(0);
}

static void pickup(int cx, int cy)
{
    unsigned char g = grid[cy * COLS + cx];
    if (g == G_TREASURE) {
        treasures_found++;
        gold += 50;
        add_score(150);
        set_msg(MSG_TREASURE);
        sfx_start(4);
    } else if (g == G_POTION) {
        if (potions < 9)
            potions++;
        add_score(25);
        set_msg(MSG_POTION);
        sfx_start(4);
    } else if (g == G_KEY) {
        has_key = 1;
        add_score(100);
        set_msg(MSG_KEY);
        sfx_start(7);
    } else if (g == G_SWORD) {
        has_sword = 1;
        add_score(100);
        set_msg(MSG_SWORD);
        sfx_start(7);
    } else {
        return;
    }
    grid[cy * COLS + cx] = G_FLOOR;
    draw_hud(0);
    draw_msg();
}

/* uma acao do jogador: direcao ou fogo (pocao) */
static void player_action(int input)
{
    int nx, ny, i;
    unsigned char g;
    if (game_done)
        return;
    if (level_done)
        return;
    if (input & MOVE_FIRE) {
        if (potions > 0) {
            if (player_hp < max_hp) {
                potions--;
                player_hp += 8;
                if (player_hp > max_hp)
                    player_hp = max_hp;
                turns++;
                set_msg(MSG_DRINK);
                sfx_start(4);
                draw_hud(0);
                draw_msg();
                monster_turn();
                return;
            }
        }
        set_msg(MSG_NOPOTION);
        return;
    }
    nx = player_x;
    ny = player_y;
    if (input & MOVE_RIGHT)
        nx++;
    else if (input & MOVE_LEFT)
        nx--;
    else if (input & MOVE_DOWN)
        ny++;
    else if (input & MOVE_UP)
        ny--;
    else
        return;
    if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) {
        set_msg(MSG_WALL);
        return;
    }
    i = monster_at(nx, ny);
    if (i >= 0) {
        turns++;
        attack_monster(i);
        monster_turn();
        return;
    }
    if (boss_alive && nx == boss_x && ny == boss_y) {
        turns++;
        attack_boss();
        monster_turn();
        return;
    }
    g = grid[ny * COLS + nx];
    if (g == G_WALL) {
        set_msg(MSG_WALL);
        sfx_start(1);
        return;
    }
    if (g == G_DOOR) {
        if (!has_key) {
            set_msg(MSG_LOCKED);
            sfx_start(1);
            return;
        }
        grid[ny * COLS + nx] = G_FLOOR;
        add_score(50);
        turns++;
        set_msg(MSG_OPEN);
        sfx_start(7);
        draw_cell(nx, ny);
        draw_hud(0);
        monster_turn();
        return;
    }
    {
        int ox = player_x;
        int oy = player_y;
        player_x = nx;
        player_y = ny;
        turns++;
        draw_cell(ox, oy);
        if (g == G_EXIT) {
            if (has_crown) {
                phases_cleared++;
                add_score(500);
                sfx_start(6);
                draw_cell(nx, ny);
                draw_hud(0);
                if (level_no >= 3) {
                    victory = 1;
                    game_done = 1;
                } else {
                    level_done = 1;
                }
                return;
            }
            set_msg(MSG_NOCROWN);
            draw_cell(nx, ny);
            monster_turn();
            return;
        }
        pickup(nx, ny);
        draw_cell(nx, ny);
        monster_turn();
    }
}

static void play_game(void)
{
    int input, prev, held;
    score = 0;
    lives = 1;
    level_no = 1;
    max_hp = 24;
    player_hp = 20;
    gold = 0;
    potions = 1;
    has_sword = 0;
    kills = 0;
    treasures_found = 0;
    deaths_count = 0;
    phases_cleared = 0;
    victory = 0;
    turns = 0;
    game_done = 0;
    rng_state = 12345 + frame_no * 7;
    while (!game_done) {
        setup_level();
        draw_scene();
        prev = 0xFFFF;
        held = 0;
        while (!game_done && !level_done) {
            input = read_input();
            if (input != 0 && input == prev) {
                held++;
                if (held > 24 && (held % 10) == 0)
                    player_action(input);
            } else {
                held = 0;
                if (input != 0)
                    player_action(input);
            }
            prev = input;
            frame_wait();
            frame_no++;
            sfx_tick(1);
        }
        if (level_done && !game_done) {
            int wait;
            level_no++;
            player_hp += 6;
            if (player_hp > max_hp)
                player_hp = max_hp;
            for (wait = 0; wait < 45; wait++) {
                frame_wait();
                frame_no++;
                sfx_tick(1);
            }
        }
    }
    sound_off();
}

/* ---------------- titulo e fim de jogo --------------------- */
static void draw_title(void)
{
    int i;
    level_no = 1;
    score = 0;
    lives = 1;
    player_hp = 20;
    max_hp = 24;
    gold = 0;
    potions = 1;
    has_sword = 0;
    setup_level();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el(0, 0, "SORCERER", C_YELLOW, 2);
    sg_text_el(8, 11, "CASTLE", C_YELLOW, 2);
    /* fila de blocos: cavaleiro, monstros e feiticeiro */
    rect_fast(16, 88, 7, 10, C_YELLOW);
    for (i = 0; i < 3; i++) {
        rect_fast(36 + i * 16, 88, 7, 10, C_GREEN);
        plot(38 + i * 16, 92, C_BG);
        plot(41 + i * 16, 92, C_BG);
    }
    rect_fast(92, 88, 7, 10, C_BLUE);
    plot(94, 92, C_BG);
    plot(97, 92, C_BG);
    if (hi_score > 0) {
        sg_text_el(10, 26, "RECORDE", C_GREEN, 1);
        sg_num_el(39, 26, hi_score, 5, C_YELLOW);
    } else
        sg_text_el(6, 26, "ACHE A COROA", C_GREEN, 1);
    sg_text_el(6, 31, "O P Q A MOVE", C_GREEN, 1);
    sg_text_el_c(5, 36, "M TECLADO FOGO JOY", C_GREEN);
    sg_text_el_c(2, 42, "MARCELO COELHO SILVA", C_YELLOW);
#else
    draw_scene();
    rect_fast(6, 40, 116, 62, C_WALL);
    rect_fast(8, 42, 112, 58, C_BG);
#ifndef MONO
    draw_text_c(48, "SORCERER", C_RED, 2);
    draw_text_c(60, "CASTLE", C_RED, 2);
#endif
    draw_text_c(46, "SORCERER", C_YELLOW, 2);
    draw_text_c(58, "CASTLE", C_YELLOW, 2);
    draw_text_c(74, "MC-1000", C_YELLOW, 2);
    draw_text_c(88, "ACHE A CHAVE E A COROA", C_GREEN, 1);
    if (hi_score > 0) {
        draw_text(34, 94, "RECORDE", C_GREEN, 1);
        draw_num(66, 94, hi_score, 5, C_YELLOW);
    }
    rect_fast(0, 160, 128, 32, C_BG);
    draw_text_c(162, "O P LADOS Q SOBE A DESCE", C_GREEN, 1);
    draw_text_c(171, "ANDE NO MONSTRO P ATACAR", C_GREEN, 1);
    draw_text_c(182, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
    (void)i;
#endif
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
            sg_text_el_c(5, 36, "M TECLADO FOGO JOY", c);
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
    if (victory) {
        sg_text_el(9, 4, "VITORIA", C_YELLOW, 2);
        sg_text_el(13, 15, "COROA!", C_YELLOW, 2);
    } else {
        sg_text_el(9, 4, "FIM DE", C_YELLOW, 2);
        sg_text_el(17, 15, "JOGO", C_YELLOW, 2);
    }
    sg_text_el(10, 27, "PONTOS", C_GREEN, 1);
    sg_num_el(35, 27, score, 5, C_YELLOW);
    sg_text_el(10, 32, "OURO", C_GREEN, 1);
    sg_num_el(35, 32, gold, 3, C_YELLOW);
    sg_text_el(10, 37, "RECORDE", C_GREEN, 1);
    sg_num_el(39, 37, hi_score, 5, C_YELLOW);
    if (score >= hi_score && score > 0)
        sg_text_el(6, 42, "NOVO RECORDE!", C_RED, 1);
    else
        sg_text_el(12, 42, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(14, 52, 100, 84, C_WALL);
    rect_fast(16, 54, 96, 80, C_BG);
    if (victory) {
#ifndef MONO
        draw_text_c(64, "VITORIA!", C_RED, 2);
#endif
        draw_text_c(62, "VITORIA!", C_YELLOW, 2);
        draw_text_c(74, "A COROA E SUA", C_GREEN, 1);
    } else {
#ifndef MONO
        draw_text_c(64, "FIM DE JOGO", C_RED, 2);
#endif
        draw_text_c(62, "FIM DE JOGO", C_YELLOW, 2);
    }
    draw_text(26, 86, "PONTOS", C_GREEN, 1);
    draw_num(54, 86, score, 5, C_YELLOW);
    draw_text(26, 96, "OURO", C_GREEN, 1);
    draw_num(54, 96, gold, 3, C_YELLOW);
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

/* ---------------- modo de jogo e partida ------------------- */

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
    frame_no = 0;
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
