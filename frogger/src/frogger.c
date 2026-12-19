/*
 * FROGGER MC-1000 - conversao para o CCE MC-1000
 * ------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do Frogger (arcade da
 * Konami; no Sinclair ZX81, a versao da Cornsoft): o sapo
 * atravessa uma pista de cinco faixas com veiculos e um rio
 * de cinco faixas sobre troncos e tartarugas (que mergulham)
 * ate ocupar as cinco casas do topo, contra o relogio, com
 * vidas, placar, mosca de bonus numa casa vazia e fases cada
 * vez mais rapidas. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som original foi copiado; desenhos e sons sao
 * originais, feitos para o hardware do MC-1000 a partir de
 * descricoes publicas das regras. Sequencia 03 do conjunto
 * "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01/02 (Galaxians/
 * Centipede MC-1000):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de
 *    variaveis 0x0100-0x01FF reinicializada na partida,
 *    placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da ROM
 *    NAO encadeada; tick proprio de 368 Hz, movimento
 *    compensado por dt.
 *  - Tres variantes do mesmo fonte, mesma logica e mesmas
 *    coordenadas logicas 128x192, 13 faixas de 12 px:
 *    FIEL MONOCROMATICA (-DMONO): RG6 256x192, preto sobre
 *    branco (porta 0x80 = 0x9E, CSS=1), como no ZX81; cada
 *    pixel logico vira 2 px RG6.
 *    PARALELA COLORIDA (padrao): CG6 128x192, 4 cores
 *    (porta 0x80 = 0x98, CSS=0 verde/amarelo/azul/vermelho;
 *    sem preto nem cinza no CG6, a pista e vermelha, o rio
 *    azul, o canteiro amarelo e a cerca das casas verde).
 *    FIEL-COLORIDA SG6 (-DSG6), avaliada e adotada: o jogo e
 *    de faixas/blocos, e cada faixa de 12 px logicos e
 *    exatamente 3 elementos dos 64x48 do SG6 (porta
 *    0x80 = 0x60, A/G=0, A/S=1, INT/EXT=1, CSS=0), a grade
 *    de blocos do ZX81 ja colorida, com preto de fundo no
 *    HUD. No MC-1000 de fabrica o A/S e global ($80): nada
 *    de texto misturado com semigrafico, entao placar,
 *    titulo e mensagens da SG6 vao em letras de bloco. O
 *    EMU1000 so renderiza SG4, logo a SG6 e conferida em
 *    harness proprio (tests/smoke_z80.py decodifica o SG6
 *    pelo datasheet do MC6847), sem teste em hardware real.
 *    SG4 (64x32) foi descartado: 32 linhas de elementos nao
 *    comportam 13 faixas de 3 elementos mais o HUD.
 *  - Desenho incremental: cada veiculo/tronco/tartaruga e o
 *    sapo sao apagados so na sua caixa (repondo a cor da
 *    faixa) e redesenhados na posicao nova; a cena inteira
 *    so e refeita em transicao (morte, casa, fase).
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura da
 *    matriz. Joystick 1 em paralelo a linha Y1 (sobe=I,
 *    desce=Q, esquerda=Y, direita=1, fogo=9). Quem comeca
 *    escolhe o modo: fogo = joystick (Q desce); M/espaco =
 *    teclado (Q sobe, A desce, O/P lados). Sem isso Q
 *    geraria sobe+desce e cancelaria.
 *
 * Controles: O/P ou joystick esquerda/direita, Q/A ou
 * joystick cima/baixo; M/espaco ou fogo comeca e volta do
 * fim de jogo. O sapo pula de faixa em faixa (segurar
 * repete o pulo).
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* cores cruas do MC6847 (CSS=0) */
#define COL_GREEN   0
#define COL_YELLOW  1
#define COL_BLUE    2
#define COL_RED     3

#if defined(SG6)
#define COL_BG      4           /* elemento apagado: preto */
#define COL_RIVER   COL_BLUE
#define COL_ROAD    COL_RED
#define COL_GRASS   COL_YELLOW  /* canteiro e partida */
#define COL_HEDGE   COL_GREEN
#define COL_HOME    COL_BLUE
#define COL_FROG    COL_GREEN
#define COL_LOG     COL_YELLOW
#define COL_TURTLE  COL_GREEN
#define COL_DETAIL  COL_BLUE
#define COL_HUD_BG  COL_BG
#define COL_TEXT    COL_GREEN
#define COL_TEXT2   COL_YELLOW
#define COL_LINE    COL_YELLOW
#define TOP_Y       24          /* HUD 6 el.; faixa = 1 linha de celulas */
#elif defined(MONO)
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define COL_BG      1
#define COL_RIVER   1
#define COL_ROAD    1
#define COL_GRASS   1
#define COL_HEDGE   0
#define COL_HOME    1
#define COL_FROG    0
#define COL_LOG     0
#define COL_TURTLE  0
#define COL_DETAIL  1
#define COL_HUD_BG  1
#define COL_TEXT    0
#define COL_TEXT2   0
#define COL_LINE    0
#define TOP_Y       14
#else
#define COL_BG      COL_BLUE
#define COL_RIVER   COL_BLUE
#define COL_ROAD    COL_RED
#define COL_GRASS   COL_YELLOW
#define COL_HEDGE   COL_GREEN
#define COL_HOME    COL_BLUE
#define COL_FROG    COL_GREEN
#define COL_LOG     COL_YELLOW
#define COL_TURTLE  COL_GREEN
#define COL_DETAIL  COL_BLUE
#define COL_HUD_BG  COL_BLUE
#define COL_TEXT    COL_GREEN
#define COL_TEXT2   COL_YELLOW
#define COL_LINE    COL_YELLOW
#define TOP_Y       14
#endif

#define ROW_H       12
#define NROWS       13          /* 0 casas, 1-5 rio, 6 canteiro,
                                   7-11 pista, 12 partida */
#define NLANES      10
#define MAX_OBJ     4
#define FROG_W      10
#define TIME_Y      (TOP_Y + NROWS * ROW_H + 4)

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
    jp z,plot_mdone
    srl a
    jp plot_msh
plot_mdone:
    ld b,a
    ld a,(plot_c)
    or a
    jp z,plot_off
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
    jp z,plot_done
    sla c
    sla a
    jp plot_shift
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
    jp z,rect_pat_done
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
    jp z,span_xok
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
    jp c,span_wok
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
    jp z,span_single
    ld a,(rect_nm1)
    and (hl)
    ld b,a
    ld a,(rect_pat1)
    or b
    ld (hl),a
    inc hl
    ld a,(span_n)
    dec a
    jp z,span_last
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
    jp span_next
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
    jp nz,span_row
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
    jp nz,sgpe_ret
    ld a,(ix+8)         ; ex
    cp 64
    jp nc,sgpe_ret
    ld b,a
    ld a,(ix+7)         ; ey alto
    or a
    jp nz,sgpe_ret
    ld a,(ix+6)         ; ey
    cp 48
    jp nc,sgpe_ret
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
    jp nc,sgpe_clear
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
    jp sgpe_ret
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

/* rect_fast da SG6 e assembly (dm_rect_sg, abaixo) */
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
    char buf[8];  /* 6 digitos + terminador (buf[6] corrompia a pilha) */
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c, 1);
}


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
    char buf[8];  /* 6 digitos + terminador (buf[6] corrompia a pilha) */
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




/* ---------------- som (AY-3-8910), efeitos originais ----------
 * Canal A: tons. Ruido no canal C: atropelamento/mergulho.
 * Mixer 0x5C: IOA saida (bit6=1), IOB entrada (bit7=0), tom A
 * ligado, tons B/C desligados, ruido so no C. A varredura da
 * matriz reescreve este mesmo valor no reg7. */
static int sfx_frames;
static int sfx_kind; /*1 pulo 2 casa 3 morte 4 fase 5 vida
                        extra 6 mosca 7 aviso de tempo*/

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

static const unsigned char sfx_len[8] = {0, 6, 24, 40, 48, 40, 18, 8};
static const int sfx_base[8] = {0, 320, 200, 520, 255, 191, 150, 90};
static const signed char sfx_step[8] = {0, -38, 6, -11, 4, 4, 10, 0};

static void sfx_start(int kind)
{
    if (sfx_frames > 0 && sfx_kind == 3 && kind == 1)
        return;                 /* morte nao e cortada pelo pulo */
    sfx_kind = kind;
    sfx_frames = sfx_len[kind];
}

static void sfx_tick(int dt)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames -= dt;
    if (sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    } else {
        ay_tone(0, sfx_base[sfx_kind] +
                   sfx_step[sfx_kind] * sfx_frames, 11);
        if (sfx_kind == 3)
            ay_noise(9, 12);
    }
}

/* ---------------- estado exposto (smoke le pelo .map) -------- */
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int frog_x;                     /* ponto fixo 1/16 px */
int frog_row;                   /* 0 casas .. 12 partida */
unsigned int score;
int lives;
int fase;
int homes_mask;                 /* bit i: casa i ocupada */
int homes_filled;
int deaths_count;
int death_kind; /*1 atropelado 2 agua 3 tempo 4 cerca/casa cheia*/
int hops_count;
int time_left;                  /* quadros restantes do sapo */
int fly_home;                   /* casa da mosca, -1 = nenhuma */
int fly_timer;
int dive_clock;                 /* relogio do mergulho das
                                   tartarugas (ciclo de 360) */
int turtles_submerged;          /* faixas de tartaruga submersas */
int obj_x[NLANES * MAX_OBJ];    /* plano, ponto fixo 1/16 px */

static unsigned int hi_score;
static unsigned int rng_state;
static unsigned char frame_no;
static int frog_facing;         /* 0 cima 1 baixo 2 esq 3 dir */
static int best_row;            /* menor fileira alcancada */
static int hop_cooldown;
static int prev_input;
static int banner_frames;
static int banner_drawn;
static int next_extra;
static int time_total;
static int fly_wait;
static int hud_score;
static unsigned char hud_lives, hud_fase;
static int hud_time_w;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

/* faixas moveis: indice 0-4 = rio (fileiras 1-5),
 * 5-9 = pista (fileiras 7-11). kind: 0 tronco, 1 tartarugas,
 * 2 carro, 3 caminhao. speed em 1/16 px por quadro (~30 fps). */
static const signed char lane_dir[NLANES] = {
    1, -1, 1, -1, 1, -1, 1, -1, 1, -1
};
static const unsigned char lane_base_speed[NLANES] = {
    12, 10, 20, 9, 14, 16, 22, 12, 10, 26
};
static const unsigned char lane_len[NLANES] = {
    46, 30, 34, 52, 20, 16, 14, 18, 30, 14
};
static const unsigned char lane_period[NLANES] = {
    87, 53, 81, 90, 49, 48, 47, 73, 79, 71
};
static const unsigned char lane_kind[NLANES] = {
    0, 1, 0, 0, 1, 2, 2, 2, 3, 2
};
#if defined(MONO)
static const unsigned char lane_color[NLANES] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
#else
static const unsigned char lane_color[NLANES] = {
    COL_LOG, COL_TURTLE, COL_LOG, COL_LOG, COL_TURTLE,
    COL_YELLOW, COL_GREEN, COL_BLUE, COL_YELLOW, COL_GREEN
};
#endif
static const unsigned char lane_count[NLANES] = {
    2, 3, 2, 2, 3, 3, 3, 2, 2, 2
};
static const int lane_offset0[NLANES] = {
    0, 20, 40, 10, 5, 30, 0, 44, 12, 60
};
/* y e cor de fundo de cada faixa, pre-calculados */
static const int lane_y_arr[NLANES] = {
    TOP_Y + 12, TOP_Y + 24, TOP_Y + 36, TOP_Y + 48, TOP_Y + 60,
    TOP_Y + 84, TOP_Y + 96, TOP_Y + 108, TOP_Y + 120, TOP_Y + 132
};
static unsigned char lane_bg_arr[NLANES];
static unsigned char lane_speed_cur[NLANES];
static int lane_step[NLANES];       /* dir * velocidade */
static int lane_span_fp[NLANES];    /* periodo total, 1/16 px */
static unsigned char turtle_st[2];  /* cache: faixas 1 e 4 */

static int lane_row(int lane)
{
    return lane < 5 ? lane + 1 : lane + 2;
}

static int row_y(int row)
{
    return TOP_Y + row * ROW_H;
}

static unsigned char row_bg(int row)
{
    if (row == 0) return COL_HEDGE;
    if (row <= 5) return COL_RIVER;
    if (row == 6 || row == 12) return COL_GRASS;
    return COL_ROAD;
}

/* tartarugas: ciclo de 360 quadros por faixa (defasado);
 * 270-299 afundando (aviso), 300-359 submersas (sem apoio).
 * O estado e calculado uma vez por passo em move_objects e
 * fica em turtle_st[] (modulo por objeto era caro no sccz80). */
static int turtle_state(int lane) /* 0 boia 1 afunda 2 submersa */
{
    return turtle_st[lane == 1 ? 0 : 1];
}

static void update_turtles(void)
{
    int i;
    turtles_submerged = 0;
    for (i = 0; i < 2; i++) {
        int ph = dive_clock + i * 180;
        if (ph >= 360)
            ph -= 360;
        turtle_st[i] = ph >= 300 ? 2 : ph >= 270 ? 1 : 0;
        if (turtle_st[i] == 2)
            turtles_submerged++;
    }
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10 > 255 ? 255 : score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 10 > 255 ? 255 : hi_score / 10);
}

static void add_score(int points)
{
    score += (unsigned int)points;
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {
        next_extra += 10000;
        if (lives < 6) {
            lives++;
            sfx_start(5);               /* vida extra */
        }
    }
    mirror_score();
}

/* ---------------- desenho ---------------- */
static const unsigned char home_x[5] = {6, 30, 54, 78, 102};

static void draw_frog_at(int x, int y, int facing)
{
    /* corpo 10x10 original: pernas, tronco, barriga, olhos */
    unsigned char eye = COL_FROG == COL_GREEN ? COL_YELLOW
                                              : COL_DETAIL;
    rect_fast(x, y + 7, 10, 3, COL_FROG);
    rect_fast(x + 1, y + 2, 8, 6, COL_FROG);
    rect_fast(x + 3, y + 5, 4, 3, eye);
    rect_fast(x + 1, y, 3, 3, COL_FROG);
    rect_fast(x + 6, y, 3, 3, COL_FROG);
    rect_fast(x + 1 + (facing == 3 ? 1 : 0),
              y + (facing == 1 ? 1 : 0), 2, 2, eye);
    rect_fast(x + 7 - (facing == 2 ? 1 : 0),
              y + (facing == 1 ? 1 : 0), 2, 2, eye);
}

static void draw_homes(void)
{
    int i;
    rect_fast(0, row_y(0), 128, ROW_H, COL_HEDGE);
    for (i = 0; i < 5; i++) {
        rect_fast(home_x[i], row_y(0) + 1, 16, 10, COL_HOME);
        if (homes_mask & (1 << i))
            draw_frog_at(home_x[i] + 3, row_y(0) + 1, 0);
        else if (fly_home == i) {
            /* mosca de bonus: corpo e asas */
            rect_fast(home_x[i] + 6, row_y(0) + 5, 4, 3,
                      COL_FROG == COL_GREEN ? COL_RED : COL_FROG);
            rect_fast(home_x[i] + 4, row_y(0) + 3, 3, 2,
                      COL_FROG == COL_GREEN ? COL_YELLOW
                                            : COL_FROG);
            rect_fast(home_x[i] + 9, row_y(0) + 3, 3, 2,
                      COL_FROG == COL_GREEN ? COL_YELLOW
                                            : COL_FROG);
        }
    }
}

static void draw_scene(void)
{
    int r, i;
    for (r = 0; r < NROWS; r++)
        rect_fast(0, row_y(r), 128, ROW_H, row_bg(r));
#ifndef SG6
    /* separadores das faixas da pista e margens do rio
     * (na SG6 um separador de 1 px recoloria a celula toda) */
    for (r = 7; r <= 11; r++)
        rect_fast(0, row_y(r), 128, 1,
                  COL_LINE);
    rect_fast(0, row_y(6), 128, 1, COL_LINE);
    rect_fast(0, row_y(12), 128, 1, COL_LINE);
    /* pontinhos do canteiro e da partida */
    for (i = 2; i < 128; i += 8) {
        rect_fast(i, row_y(6) + 5, 2, 2, COL_LINE);
        rect_fast(i + 4, row_y(12) + 5, 2, 2, COL_LINE);
    }
#endif
    draw_homes();
    rect_fast(0, TOP_Y + NROWS * ROW_H, 128, 4, COL_HUD_BG);
}


/* Apagar/desenhar os moveis em assembly: chamar rect_fast do C
 * ~100 vezes por quadro custava ~4 mil ciclos por chamada no
 * sccz80 e derrubava o jogo para ~4 fps. Aqui o laco inteiro
 * roda em asm: CG6/RG6 alimentando span proprio, SG6 escrevendo
 * celulas de semigrafico (faixa alinhada = 1 linha de celulas). */
extern void erase_movers_asm(void);
extern void draw_movers_asm(void);
#asm
dm_rect:
#ifdef SG6
    jp dm_rect_sg
#else
    ; span proprio enxuto (span_small generico custava caro
    ; chamado ~60 vezes por quadro): recorta x, monta mascaras
    ; e escreve as linhas com o ponteiro em HL.
    ld hl,(dm_rx)
    bit 7,h
    jp z,dm_xpos
    ld a,(dm_rw)
    ld e,a
    ld d,0
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld a,l
    ld (dm_rw),a
    ld hl,0
    ld (dm_rx),hl
dm_xpos:
    ld a,l
    cp 128
    ret nc
    ld b,a
    ld a,(dm_rw)
    or a
    ret z
    add a,b
    cp 129
    jp c,dm_wok
    ld a,128
    sub b
    ld (dm_rw),a
dm_wok:
    ld a,(dm_rc)
    call rect_set_pat
    ld a,(dm_rx)
    ld b,a
    ld a,(dm_rw)
    add a,b
    dec a
    ld (dm_x2),a
    ld a,b
    srl a
    srl a
    ld (dm_bx),a
    ld a,(dm_x2)
    srl a
    srl a
    ld c,a
    ld a,(dm_bx)
    ld b,a
    ld a,c
    sub b
    ld (dm_n),a
    ld a,(dm_rx)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m1tab
    add hl,de
    ld a,(hl)
    ld (dm_m1),a
    ld a,(dm_x2)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m2tab
    add hl,de
    ld a,(hl)
    ld (dm_m2),a
    ld a,(dm_m1)
    ld b,a
    cpl
    ld (dm_nm1),a
    ld a,(rect_pat)
    and b
    ld (dm_pat1),a
    ld a,(dm_m2)
    ld b,a
    cpl
    ld (dm_nm2),a
    ld a,(rect_pat)
    and b
    ld (dm_pat2),a
    ld a,(dm_m1)
    ld b,a
    ld a,(dm_m2)
    and b
    ld b,a
    cpl
    ld (dm_nm),a
    ld a,(rect_pat)
    and b
    ld (dm_patm),a
    ld a,(dm_ry)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(dm_bx)
    ld e,a
    ld d,0
    add hl,de
    ld a,(dm_rh)
    ld (dm_rows),a
dm_row:
    push hl
    ld a,(dm_n)
    or a
    jp z,dm_single
    ld a,(dm_nm1)
    and (hl)
    ld b,a
    ld a,(dm_pat1)
    or b
    ld (hl),a
    inc hl
    ld a,(dm_n)
    dec a
    jp z,dm_last
    ld b,a
    ld a,(rect_pat)
dm_mid:
    ld (hl),a
    inc hl
    djnz dm_mid
dm_last:
    ld a,(dm_nm2)
    and (hl)
    ld b,a
    ld a,(dm_pat2)
    or b
    ld (hl),a
    jp dm_next
dm_single:
    ld a,(dm_nm)
    and (hl)
    ld b,a
    ld a,(dm_patm)
    or b
    ld (hl),a
dm_next:
    pop hl
    ld de,32
    add hl,de
    ld a,(dm_rows)
    dec a
    ld (dm_rows),a
    jp nz,dm_row
    ret
#endif

#ifdef SG6
; rect_fast da SG6: mesmos argumentos do C, via dm_*
_rect_fast:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (dm_rc),a
    ld a,(ix+6)
    ld (dm_rh),a
    ld a,(ix+8)
    ld (dm_rw),a
    ld a,(ix+10)
    ld (dm_ry),a
    ld l,(ix+12)
    ld h,(ix+13)
    ld (dm_rx),hl
    pop ix
    jp dm_rect_sg

; retangulo SG6 em coordenadas logicas 128x192.
; Caminho rapido: ey alinhado a celula (ey%3=0, altura de
; 3 elementos) escreve celulas inteiras; senao, elemento a
; elemento pelas tabelas do MC6847.
dm_rect_sg:
    ld hl,(dm_rx)
    bit 7,h
    jp z,sg_xpos
    ld a,(dm_rw)
    ld e,a
    ld d,0
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld a,l
    ld (dm_rw),a
    ld hl,0
    ld (dm_rx),hl
sg_xpos:
    ld a,l
    cp 128
    ret nc
    ld b,a
    ld a,(dm_rw)
    or a
    ret z
    add a,b
    cp 129
    jp c,sg_wok
    ld a,128
    sub b
    ld (dm_rw),a
sg_wok:
    ld a,(dm_ry)
    cp 192
    ret nc
    ld b,a
    ld a,(dm_rh)
    or a
    ret z
    add a,b
    cp 193
    jp c,sg_hok
    ld a,192
    sub b
    ld (dm_rh),a
sg_hok:
    ld a,(dm_rx)
    srl a
    ld (dm_ex1),a
    ld a,(dm_rx)
    ld b,a
    ld a,(dm_rw)
    add a,b
    dec a
    srl a
    ld (dm_ex2),a
    ld a,(dm_ry)
    srl a
    srl a
    ld (dm_ey1),a
    ld a,(dm_ry)
    ld b,a
    ld a,(dm_rh)
    add a,b
    dec a
    srl a
    srl a
    ld (dm_ey2),a
    ; alinhado a celula?
    ld a,(dm_ey1)
    ld b,a
    ld a,(dm_ey2)
    sub b
    cp 2
    jp nz,sg_general
    ld a,b
    ; ey1 % 3 == 0?
sg_mod3:
    cp 3
    jp c,sg_mod3_done
    sub 3
    jp sg_mod3
sg_mod3_done:
    or a
    jp nz,sg_general
    ; caminho de celulas: ptr = $8000 + (ey1/3)*32 + ex1/2
    ld a,(dm_ey1)
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,$8000
    add hl,de
    ld a,(dm_ex1)
    srl a
    ld (dm_cx),a
    ld e,a
    ld d,0
    add hl,de
    ld (dm_ptr),hl
    ld a,(dm_ex2)
    srl a
    ld (dm_cx2),a
sg_cell_loop:
    ; mascara dos elementos desta celula
    ld a,(dm_cx)
    add a,a
    ld b,a              ; ex esquerdo da celula
    ld c,0              ; mascara
    ld a,(dm_ex1)
    cp b
    jp z,sg_left_on
    jp nc,sg_left_off
sg_left_on:
    ld a,c
    or $2A
    ld c,a
sg_left_off:
    inc b
    ld a,(dm_ex2)
    cp b
    jp c,sg_mask_done
    ld a,c
    or $15
    ld c,a
sg_mask_done:
    ld hl,(dm_ptr)
    ld a,(dm_rc)
    cp 4
    jp nc,sg_cell_clear
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    ld b,a
    ld a,c
    cpl
    and (hl)
    and $3F
    or c
    or b
    ld (hl),a
    jp sg_cell_next
sg_cell_clear:
    ld a,c
    cpl
    and (hl)
    ld (hl),a
sg_cell_next:
    ld hl,(dm_ptr)
    inc hl
    ld (dm_ptr),hl
    ld a,(dm_cx)
    inc a
    ld (dm_cx),a
    ld b,a
    ld a,(dm_cx2)
    cp b
    jp nc,sg_cell_loop
    ret
sg_general:
    ld a,(dm_ey1)
    ld (dm_ey),a
sg_g_row:
    ld a,(dm_ex1)
    ld (dm_ex),a
sg_g_col:
    ld a,(dm_ey)
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,$8000
    add hl,de
    ld a,(dm_ex)
    srl a
    ld e,a
    ld d,0
    add hl,de
    push hl
    ld a,(dm_ey)
    ld l,a
    ld h,0
    add hl,hl
    ld a,(dm_ex)
    and 1
    ld e,a
    ld d,0
    add hl,de
    ld de,_sg_mask
    add hl,de
    ld b,(hl)
    pop hl
    ld a,(dm_rc)
    cp 4
    jp nc,sg_g_clear
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    or b
    ld b,a
    ld a,(hl)
    and $3F
    or b
    ld (hl),a
    jp sg_g_next
sg_g_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
sg_g_next:
    ld a,(dm_ex)
    inc a
    ld (dm_ex),a
    ld b,a
    ld a,(dm_ex2)
    cp b
    jp nc,sg_g_col
    ld a,(dm_ey)
    inc a
    ld (dm_ey),a
    ld b,a
    ld a,(dm_ey2)
    cp b
    jp nc,sg_g_row
    ret
#endif

; carrega os dados da faixa atual e avanca os ponteiros
dm_lane_load:
    ld hl,(dm_cntp)
    ld a,(hl)
    inc hl
    ld (dm_cntp),hl
    ld (dm_cnt),a
    ld hl,(dm_lenp)
    ld a,(hl)
    inc hl
    ld (dm_lenp),hl
    ld (dm_len),a
    ld hl,(dm_kindp)
    ld a,(hl)
    inc hl
    ld (dm_kindp),hl
    ld (dm_kind),a
    ld hl,(dm_colorp)
    ld a,(hl)
    inc hl
    ld (dm_colorp),hl
    ld (dm_color),a
    ld hl,(dm_dirp)
    ld a,(hl)
    inc hl
    ld (dm_dirp),hl
    ld (dm_dir),a
    ld hl,(dm_yp)
    ld e,(hl)
    inc hl
    ld d,(hl)
    inc hl
    ld (dm_yp),hl
    ld a,e
    add a,2
    ld (dm_y),a
    ld hl,(dm_bgp)
    ld a,(hl)
    inc hl
    ld (dm_bgp),hl
    ld (dm_bg),a
    ret

dm_init:
    ld hl,_obj_x
    ld (dm_p),hl
    ld hl,_lane_count
    ld (dm_cntp),hl
    ld hl,_lane_len
    ld (dm_lenp),hl
    ld hl,_lane_kind
    ld (dm_kindp),hl
    ld hl,_lane_color
    ld (dm_colorp),hl
    ld hl,_lane_dir
    ld (dm_dirp),hl
    ld hl,_lane_y_arr
    ld (dm_yp),hl
    ld hl,_lane_bg_arr
    ld (dm_bgp),hl
    xor a
    ld (dm_lane),a
    ret

; proximo objeto: dm_x = obj_x>>4, avanca dm_p de 2
dm_next_obj:
    ld hl,(dm_p)
    ld e,(hl)
    inc hl
    ld d,(hl)
    inc hl
    ld (dm_p),hl
    sra d
    rr e
    sra d
    rr e
    sra d
    rr e
    sra d
    rr e
    ld (dm_x),de
    ret

; fim da faixa: pula objetos nao usados (4-cnt)*2 bytes
dm_lane_end:
    ld a,4
    ld hl,dm_cnt
    sub (hl)
    add a,a
    ld e,a
    ld d,0
    ld hl,(dm_p)
    add hl,de
    ld (dm_p),hl
    ld a,(dm_lane)
    inc a
    ld (dm_lane),a
    cp 10
    ret

_erase_movers_asm:
    call dm_init
em_lane:
    call dm_lane_load
    ld hl,0
    ld (dm_rx),hl
    ld a,(dm_y)
    dec a
    ld (dm_ry),a
    ld a,128
    ld (dm_rw),a
    ld a,10
    ld (dm_rh),a
    ld a,(dm_bg)
    ld (dm_rc),a
    call dm_rect
    ; avanca dm_p pelos objetos da faixa (nao usados aqui)
    ld a,(dm_cnt)
    add a,a
    ld e,a
    ld d,0
    ld hl,(dm_p)
    add hl,de
    ld (dm_p),hl
    call dm_lane_end
    jp nz,em_lane
    ret

_draw_movers_asm:
    call dm_init
dr_lane:
    call dm_lane_load
    ld a,(dm_cnt)
    ld (dm_i),a
dr_obj:
    call dm_next_obj
    ld a,(dm_kind)
    or a
    jp z,dr_log
    cp 1
    jp z,dr_turtle
    cp 3
    jp z,dr_truck
    ; carro: corpo, cabine, rodas
    ld hl,(dm_x)
    ld (dm_rx),hl
    ld a,(dm_y)
    add a,2
    ld (dm_ry),a
    ld a,(dm_len)
    ld (dm_rw),a
    ld a,5
    ld (dm_rh),a
    ld a,(dm_color)
    ld (dm_rc),a
    call dm_rect
    ld hl,(dm_x)
    inc hl
    inc hl
    inc hl
    ld (dm_rx),hl
    ld a,(dm_y)
    ld (dm_ry),a
    ld a,(dm_len)
    sub 6
    ld (dm_rw),a
    ld a,3
    ld (dm_rh),a
    call dm_rect
    jp dr_next
dr_log:
    ld hl,(dm_x)
    inc hl
    ld (dm_rx),hl
    ld a,(dm_y)
    ld (dm_ry),a
    ld a,(dm_len)
    sub 2
    ld (dm_rw),a
    ld a,8
    ld (dm_rh),a
    ld a,(dm_color)
    ld (dm_rc),a
    call dm_rect
    jp dr_next
dr_truck:
    ; caixa e cabine conforme o sentido
    ld a,(dm_dir)
    bit 7,a
    jp nz,dr_truck_left
    ld hl,(dm_x)
    ld (dm_rx),hl
    ld a,(dm_y)
    ld (dm_ry),a
    ld a,(dm_len)
    sub 8
    ld (dm_rw),a
    ld a,8
    ld (dm_rh),a
    ld a,(dm_color)
    ld (dm_rc),a
    call dm_rect
    ld hl,(dm_x)
    ld a,(dm_len)
    sub 8
    ld e,a
    ld d,0
    add hl,de
    ld (dm_rx),hl
    jp dr_truck_cab
dr_truck_left:
    ld hl,(dm_x)
    ld de,8
    add hl,de
    ld (dm_rx),hl
    ld a,(dm_y)
    ld (dm_ry),a
    ld a,(dm_len)
    sub 8
    ld (dm_rw),a
    ld a,8
    ld (dm_rh),a
    ld a,(dm_color)
    ld (dm_rc),a
    call dm_rect
    ld hl,(dm_x)
    ld (dm_rx),hl
dr_truck_cab:
    ld a,(dm_y)
    add a,2
    ld (dm_ry),a
    ld a,8
    ld (dm_rw),a
    ld a,6
    ld (dm_rh),a
    ld a,(dm_color)
    ld (dm_rc),a
    call dm_rect
    jp dr_next
dr_turtle:
    ld a,(dm_lane)
    cp 1
    jp nz,dr_turtle2
    ld a,(_turtle_st)
    jp dr_turtle_st
dr_turtle2:
    ld a,(_turtle_st+1)
dr_turtle_st:
    ld (dm_st),a
    ld a,(dm_len)
    cp 30
    jp z,dr_seg3
    ld a,2
    jp dr_seg_set
dr_seg3:
    ld a,3
dr_seg_set:
    ld (dm_seg),a
    ld hl,(dm_x)
    ld (dm_tx),hl
dr_seg_loop:
    ld a,(dm_st)
    cp 2
    jp z,dr_seg_sub
    ; casco
    ld hl,(dm_tx)
    inc hl
    ld (dm_rx),hl
    ld a,(dm_st)
    or a
    jp z,dr_shell_y
    ld a,(dm_y)
    add a,3
    jp dr_shell_set
dr_shell_y:
    ld a,(dm_y)
dr_shell_set:
    ld (dm_ry),a
    ld (dm_ty),a
    ld a,7
    ld (dm_rw),a
    ld a,(dm_st)
    or a
    jp z,dr_shell_h
    ld a,5
    jp dr_shell_hset
dr_shell_h:
    ld a,8
dr_shell_hset:
    ld (dm_rh),a
    ld a,(dm_color)
    ld (dm_rc),a
    call dm_rect
    ; cabeca
    ld a,(dm_dir)
    bit 7,a
    jp nz,dr_head_left
    ld hl,(dm_tx)
    ld de,8
    add hl,de
    jp dr_head_set
dr_head_left:
    ld hl,(dm_tx)
dr_head_set:
    ld (dm_rx),hl
    ld a,(dm_ty)
    add a,2
    ld (dm_ry),a
    ld a,2
    ld (dm_rw),a
    ld a,3
    ld (dm_rh),a
    ld a,(dm_color)
    ld (dm_rc),a
    call dm_rect
    jp dr_seg_next
dr_seg_sub:
    ld hl,(dm_tx)
    inc hl
    inc hl
    ld (dm_rx),hl
    ld a,(dm_y)
    add a,4
    ld (dm_ry),a
    ld a,6
    ld (dm_rw),a
    ld a,1
    ld (dm_rh),a
#ifdef MONO
    ld a,1
#else
    ld a,2
#endif
    ld (dm_rc),a
    call dm_rect
dr_seg_next:
    ld hl,(dm_tx)
    ld de,10
    add hl,de
    ld (dm_tx),hl
    ld a,(dm_seg)
    dec a
    ld (dm_seg),a
    jp nz,dr_seg_loop
dr_next:
    ld a,(dm_i)
    dec a
    ld (dm_i),a
    jp nz,dr_obj
    call dm_lane_end
    jp nz,dr_lane
    ret

dm_p: dw 0
dm_cntp: dw 0
dm_lenp: dw 0
dm_kindp: dw 0
dm_colorp: dw 0
dm_dirp: dw 0
dm_yp: dw 0
dm_bgp: dw 0
dm_x: dw 0
dm_rx: dw 0
dm_tx: dw 0
dm_lane: db 0
dm_cnt: db 0
dm_len: db 0
dm_kind: db 0
dm_color: db 0
dm_dir: db 0
dm_y: db 0
dm_bg: db 0
dm_i: db 0
dm_st: db 0
dm_seg: db 0
dm_ty: db 0
dm_ry: db 0
dm_rw: db 0
dm_rh: db 0
dm_rc: db 0
dm_x2: db 0
dm_bx: db 0
dm_n: db 0
dm_m1: db 0
dm_m2: db 0
dm_nm1: db 0
dm_pat1: db 0
dm_nm2: db 0
dm_pat2: db 0
dm_nm: db 0
dm_patm: db 0
dm_rows: db 0
dm_ex1: db 0
dm_ex2: db 0
dm_ey1: db 0
dm_ey2: db 0
dm_ex: db 0
dm_ey: db 0
dm_cx: db 0
dm_cx2: db 0
dm_ptr: dw 0
#endasm

static void erase_movers(void)
{
    erase_movers_asm();
}

static void draw_movers(void)
{
    draw_movers_asm();
}

static void erase_frog(void)
{
    int x = frog_x >> 4;
    rect_fast(x - 1, row_y(frog_row) + 1, FROG_W + 2, 10,
              row_bg(frog_row));
    if (frog_row == 0)
        draw_homes();
    if (frog_row == 6 || frog_row == 12) {
        int i;
        for (i = 2; i < 128; i += 8)
            if (i + 2 > x - 1 && i < x + FROG_W + 1)
                rect_fast(frog_row == 6 ? i : i + 4,
                          row_y(frog_row) + 5, 2, 2, COL_LINE);
    }
}

static void draw_frog(void)
{
    draw_frog_at(frog_x >> 4, row_y(frog_row) + 1, frog_facing);
}

static void draw_time_bar(int force)
{
    int w = time_left / (time_total / 96 + 1);
    if (w < 0) w = 0;
    if (w > 96) w = 96;
    if (!force && w == hud_time_w)
        return;
    hud_time_w = w;
#ifdef SG6
    rect_fast(0, TIME_Y, 128, 6, COL_BG);
    rect_fast(0, TIME_Y + 1, w + 16, 4,
              time_left < 300 ? COL_RED : COL_GREEN);
#else
    if (force) {
        rect_fast(0, TIME_Y, 128, 10, COL_HUD_BG);
        draw_text(2, TIME_Y + 2, "TEMPO", COL_TEXT, 1);
        rect_fast(28, TIME_Y + 2, 98, 5, COL_TEXT);
    }
    rect_fast(29, TIME_Y + 3, 96, 3, COL_HUD_BG);
    if (w > 0)
        rect_fast(29, TIME_Y + 3, w, 3,
                  time_left < 300 ? COL_RED : COL_TEXT2);
#endif
}

static void draw_hud(int force)
{
    int i;
#ifdef SG6
    if (force) {
        rect_fast(0, 0, 128, TOP_Y, COL_BG);
        hud_score = -1;
        hud_lives = hud_fase = 255;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(0, 0, 64, TOP_Y, COL_BG);
        sg_num_el(1, 0, score, 6, COL_TEXT2);
    }
    if ((unsigned char)fase != hud_fase) {
        hud_fase = (unsigned char)fase;
        rect_fast(72, 0, 24, TOP_Y, COL_BG);
        sg_text_el(37, 0, "F", COL_TEXT, 1);
        sg_num_el(41, 0, (unsigned int)fase, 2, COL_TEXT2);
    }
    if ((unsigned char)lives != hud_lives) {
        hud_lives = (unsigned char)lives;
        rect_fast(100, 0, 28, TOP_Y, COL_BG);
        for (i = 0; i < lives - 1 && i < 4; i++)
            rect_fast(102 + i * 7, 6, 5, 6, COL_FROG);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, TOP_Y, COL_HUD_BG);
        draw_text(2, 2, "PONTOS", COL_TEXT, 1);
        draw_text(66, 2, "FASE", COL_TEXT, 1);
        draw_text(98, 2, "VIDAS", COL_TEXT, 1);
        hud_score = -1;
        hud_lives = hud_fase = 255;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(28, 2, 24, 5, COL_HUD_BG);
        draw_num(28, 2, score, 6, COL_TEXT2);
    }
    if ((unsigned char)fase != hud_fase) {
        hud_fase = (unsigned char)fase;
        rect_fast(84, 2, 8, 5, COL_HUD_BG);
        draw_num(84, 2, (unsigned int)fase, 2, COL_TEXT2);
    }
    if ((unsigned char)lives != hud_lives) {
        hud_lives = (unsigned char)lives;
        rect_fast(98, 8, 28, 5, COL_HUD_BG);
        for (i = 0; i < lives - 1 && i < 5; i++) {
            rect_fast(98 + i * 6, 8, 4, 3, COL_FROG);
            rect_fast(99 + i * 6, 8, 1, 1, COL_TEXT2);
            rect_fast(101 + i * 6, 8, 1, 1, COL_TEXT2);
        }
    }
#endif
    draw_time_bar(force);
}

/* ---------------- regras ---------------- */
static void reset_frog(void)
{
    frog_x = 59 << 4;
    frog_row = 12;
    frog_facing = 0;
    best_row = 12;
    hop_cooldown = 0;
    time_total = 1800 - (fase - 1) * 120;
    if (time_total < 900)
        time_total = 900;
    time_left = time_total;
    hud_time_w = -1;
}

static void setup_objects(void)
{
    int lane, i, idx = 0;
    for (lane = 0; lane < NLANES; lane++) {
        int sp = lane_base_speed[lane] + (fase - 1) * 2;
        if (sp > lane_base_speed[lane] + 12)
            sp = lane_base_speed[lane] + 12;
        lane_speed_cur[lane] = (unsigned char)sp;
        lane_step[lane] = lane_dir[lane] * sp;
        lane_span_fp[lane] = (lane_count[lane] *
                              lane_period[lane]) << 4;
        lane_bg_arr[lane] = lane < 5 ? COL_RIVER : COL_ROAD;
        for (i = 0; i < MAX_OBJ; i++, idx++)
            obj_x[idx] = (lane_offset0[lane] +
                          i * lane_period[lane] -
                          lane_len[lane]) << 4;
    }
    dive_clock = 0;
    update_turtles();
}


/* Mover os objetos em assembly (o laco em C, dt vezes por
 * quadro, custava varios ticks no sccz80). */
extern void move_objects_asm(void);
#asm
_move_objects_asm:
    ld hl,_obj_x
    ld (mv_p),hl
    ld hl,_lane_count
    ld (mv_cntp),hl
    ld hl,_lane_dir
    ld (mv_dirp),hl
    ld hl,_lane_len
    ld (mv_lenp),hl
    ld hl,_lane_step
    ld (mv_stepp),hl
    ld hl,_lane_span_fp
    ld (mv_spanp),hl
    ld a,10
    ld (mv_lane),a
mv_lane_loop:
    ld hl,(mv_cntp)
    ld a,(hl)
    inc hl
    ld (mv_cntp),hl
    ld (mv_i),a
    ld (mv_cnt),a
    ld hl,(mv_stepp)
    ld e,(hl)
    inc hl
    ld d,(hl)
    inc hl
    ld (mv_stepp),hl
    ld (mv_step),de
    ld hl,(mv_spanp)
    ld e,(hl)
    inc hl
    ld d,(hl)
    inc hl
    ld (mv_spanp),hl
    ld (mv_span),de
    ld hl,(mv_dirp)
    ld a,(hl)
    inc hl
    ld (mv_dirp),hl
    ld (mv_dir),a
    ld hl,(mv_lenp)
    ld a,(hl)
    inc hl
    ld (mv_lenp),hl
    ; lim = -(len<<4)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    xor a
    sub l
    ld e,a
    ld a,0
    sbc a,h
    ld d,a
    ld (mv_lim),de
mv_obj:
    ld hl,(mv_p)
    ld e,(hl)
    inc hl
    ld d,(hl)
    inc hl
    ld (mv_p),hl
    ex de,hl
    ld de,(mv_step)
    add hl,de
    ld a,(mv_dir)
    bit 7,a
    jp nz,mv_left
    ; direita: passou de 128<<4 = $0800? (negativo nao passa)
    bit 7,h
    jp nz,mv_store
    ld a,h
    cp 8
    jp c,mv_store
    jp nz,mv_wrap_r
    ld a,l
    or a
    jp z,mv_store
mv_wrap_r:
    ld de,(mv_span)
    xor a
    sbc hl,de
    jp mv_store
mv_left:
    bit 7,h
    jp z,mv_store       ; objeto >= 0 nunca passou do limite
    ld de,(mv_lim)
    push hl
    xor a
    sbc hl,de
    pop hl
    jp nc,mv_store
    ld de,(mv_span)
    add hl,de
mv_store:
    ex de,hl
    ld hl,(mv_p)
    dec hl
    ld (hl),d
    dec hl
    ld (hl),e
    ld a,(mv_i)
    dec a
    ld (mv_i),a
    jp nz,mv_obj
    ; pula objetos nao usados
    ld a,4
    ld hl,mv_cnt
    sub (hl)
    add a,a
    ld e,a
    ld d,0
    ld hl,(mv_p)
    add hl,de
    ld (mv_p),hl
    ld a,(mv_lane)
    dec a
    ld (mv_lane),a
    jp nz,mv_lane_loop
    ret
mv_p: dw 0
mv_cntp: dw 0
mv_dirp: dw 0
mv_lenp: dw 0
mv_stepp: dw 0
mv_spanp: dw 0
mv_step: dw 0
mv_span: dw 0
mv_lim: dw 0
mv_lane: db 0
mv_i: db 0
mv_cnt: db 0
mv_dir: db 0
#endasm

static void move_objects(void)
{
    dive_clock++;
    if (dive_clock >= 360)
        dive_clock = 0;
    update_turtles();
    move_objects_asm();
}

/* apoio no rio: devolve a faixa se o centro do sapo esta sobre
 * tronco/tartaruga boiando, senao -1 */
static int support_lane(void)
{
    int lane = frog_row - 1;
    int cx = (frog_x >> 4) + FROG_W / 2;
    int i;
    if (frog_row < 1 || frog_row > 5)
        return -1;
    if (lane_kind[lane] == 1 && turtle_state(lane) == 2)
        return -1;
    for (i = 0; i < lane_count[lane]; i++) {
        int ox = obj_x[(lane << 2) + i] >> 4;
        if (cx >= ox + 1 && cx <= ox + lane_len[lane] - 1)
            return lane;
    }
    return -1;
}

static int road_hit(void)
{
    int lane = frog_row - 2;    /* fileiras 7-11 -> faixas 5-9 */
    int fx = frog_x >> 4;
    int i;
    if (frog_row < 7 || frog_row > 11)
        return 0;
    for (i = 0; i < lane_count[lane]; i++) {
        int ox = obj_x[(lane << 2) + i] >> 4;
        if (fx + FROG_W - 2 > ox && fx + 2 < ox + lane_len[lane])
            return 1;
    }
    return 0;
}

/* resultado do passo: 0 segue, 1 morreu, 2 entrou numa casa,
 * 3 completou as cinco casas */
static int check_frog(void)
{
    if (frog_row == 0) {
        int cx = (frog_x >> 4) + FROG_W / 2;
        int i;
        for (i = 0; i < 5; i++)
            if (cx >= home_x[i] + 1 && cx <= home_x[i] + 15) {
                if (homes_mask & (1 << i)) {
                    death_kind = 4;
                    return 1;
                }
                homes_mask |= 1 << i;
                homes_filled++;
                add_score(50 + time_left / 30);
                if (fly_home == i) {
                    add_score(200);
                    fly_home = -1;
                    fly_wait = 600;
                    sfx_start(6);
                } else {
                    sfx_start(2);
                }
                if (homes_filled >= 5) {
                    add_score(1000);
                    return 3;
                }
                return 2;
            }
        death_kind = 4;                 /* cerca entre as casas */
        return 1;
    }
    if (frog_row >= 1 && frog_row <= 5) {
        int lane = support_lane();
        if (lane < 0) {
            death_kind = 2;
            return 1;
        }
        frog_x += lane_dir[lane] * lane_speed_cur[lane];
        if (frog_x < (-4 << 4) || frog_x > (122 << 4)) {
            death_kind = 2;             /* levado para fora */
            return 1;
        }
        return 0;
    }
    if (road_hit()) {
        death_kind = 1;
        return 1;
    }
    return 0;
}

static void hop(int input)
{
    int dir = 0;
    if (hop_cooldown > 0) {
        hop_cooldown--;
        return;
    }
    if (input & MOVE_UP) dir = MOVE_UP;
    else if (input & MOVE_DOWN) dir = MOVE_DOWN;
    else if (input & MOVE_LEFT) dir = MOVE_LEFT;
    else if (input & MOVE_RIGHT) dir = MOVE_RIGHT;
    if (!dir)
        return;
    if (dir == MOVE_UP && frog_row > 0) {
        frog_row--;
        frog_facing = 0;
    } else if (dir == MOVE_DOWN && frog_row < 12) {
        frog_row++;
        frog_facing = 1;
    } else if (dir == MOVE_LEFT) {
        frog_x -= 8 << 4;
        frog_facing = 2;
        if (frog_x < 0)
            frog_x = 0;
    } else if (dir == MOVE_RIGHT) {
        frog_x += 8 << 4;
        frog_facing = 3;
        if (frog_x > (118 << 4))
            frog_x = 118 << 4;
    } else {
        return;
    }
    hops_count++;
    hop_cooldown = 9;
    sfx_start(1);
    if (frog_row < best_row) {
        best_row = frog_row;
        add_score(10);                  /* avanco, regra classica */
    }
}

static void update_fly(void)
{
    if (fly_home >= 0) {
        if (--fly_timer <= 0) {
            fly_home = -1;
            fly_wait = 600 + (int)(rng() & 255);
            draw_homes();
        }
        return;
    }
    if (--fly_wait <= 0) {
        int tries, i;
        fly_wait = 600;
        for (tries = 0; tries < 8; tries++) {
            i = (int)(rng() % 5);
            if (!(homes_mask & (1 << i))) {
                fly_home = i;
                fly_timer = 240;
                draw_homes();
                return;
            }
        }
    }
}

static void death_animation(void)
{
    int i;
    int x = frog_x >> 4;
    int y = row_y(frog_row) + 1;
    sfx_start(3);
    for (i = 0; i < 14; i++) {
        int r = i < 7 ? i + 1 : 14 - i / 2;
        erase_frog();
        draw_movers();
        if (death_kind == 2) {          /* aneis na agua */
            rect_fast(x + 5 - r, y + 5, r * 2, 2, COL_DETAIL);
            rect_fast(x + 5 - r / 2, y + 2, r, 1, COL_DETAIL);
            rect_fast(x + 5 - r / 2, y + 8, r, 1, COL_DETAIL);
        } else {                        /* cruz do atropelamento */
            rect_fast(x + 5 - r, y + 4, r * 2, 2,
                      COL_FROG == COL_GREEN ? COL_RED : COL_FROG);
            rect_fast(x + 4, y + 5 - r / 2, 2, r,
                      COL_FROG == COL_GREEN ? COL_YELLOW
                                            : COL_FROG);
        }
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static void draw_banner(void)
{
#ifdef SG6
    rect_fast(16, 84, 96, 24, COL_BG);
    sg_text_el(14, 22, "FASE", COL_TEXT2, 1);
    sg_num_el(31, 22, (unsigned int)fase, 2, COL_TEXT2);
#else
    rect_fast(24, 80, 80, 18, COL_HUD_BG);
    draw_text(38, 84, "FASE", COL_TEXT2, 2);
    draw_num(74, 87, (unsigned int)fase, 2, COL_TEXT2);
#endif
}

static int play_game(void)
{
    unsigned int last_ticks = ticks;
    int step_i;

    score = 0;
    lives = 3;
    fase = 1;
    deaths_count = 0;
    hops_count = 0;
    death_kind = 0;
    next_extra = 10000;
    rng_state = (unsigned int)(ticks * 977U + 12345U);
    homes_mask = 0;
    homes_filled = 0;
    fly_home = -1;
    fly_wait = 900;
    setup_objects();
    reset_frog();
    draw_scene();
    draw_movers();
    draw_frog();
    draw_hud(1);
    mirror_score();
    banner_frames = 12;
    prev_input = 0xFFFF;

    while (lives > 0) {
        int input, dt, result = 0;
        unsigned int now = ticks;
        dt = (int)((now - last_ticks) / 12U);
        if (dt < 1) dt = 1;
        if (dt > 3) {
            dt = 3;
            last_ticks = now;
        } else {
            last_ticks += (unsigned int)dt * 12U;
        }
        frame_no++;
        input = read_input();

        erase_movers();
        erase_frog();
        for (step_i = 0; step_i < dt && result == 0; step_i++) {
            move_objects();
            if (banner_frames > 0) {
                banner_frames--;
            } else {
                hop(input);
                result = check_frog();
                if (result == 0) {
                    time_left--;
                    if (time_left == 300)
                        sfx_start(7);
                    if (time_left <= 0) {
                        death_kind = 3;
                        result = 1;
                    }
                }
                update_fly();
            }
        }
        draw_movers();
        if (result == 0)
            draw_frog();
        if (banner_frames == 11 && !banner_drawn) {
            draw_banner();
            banner_drawn = 1;
        } else if (banner_frames == 0 && banner_drawn) {
            /* apaga o letreiro repondo as faixas sob ele */
            banner_drawn = 0;
            draw_scene();
            draw_movers();
            draw_frog();
            draw_hud(1);
        }
        prev_input = input;
        draw_hud(0);
        sfx_tick(dt);

        if (result == 1) {              /* morreu */
            lives--;
            deaths_count++;
            draw_frog();
            death_animation();
            if (lives <= 0)
                return 0;
            reset_frog();
            draw_scene();
            draw_movers();
            draw_frog();
            draw_hud(1);
            last_ticks = ticks;
            continue;
        }
        if (result == 2) {              /* casa ocupada */
            reset_frog();
            draw_scene();
            draw_movers();
            draw_frog();
            draw_hud(1);
            last_ticks = ticks;
            continue;
        }
        if (result == 3) {              /* cinco casas: fase nova */
            fase++;
            sfx_start(4);
            homes_mask = 0;
            homes_filled = 0;
            fly_home = -1;
            fly_wait = 900;
            setup_objects();
            reset_frog();
            draw_scene();
            draw_movers();
            draw_frog();
            draw_hud(1);
            banner_frames = 12;
            last_ticks = ticks;
            continue;
        }
        frame_wait();
    }
    return 0;
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_title(void)
{
    fase = 1;
    score = 0;
    lives = 3;
    homes_mask = 0;
    homes_filled = 0;
    fly_home = -1;
    setup_objects();
    reset_frog();
    draw_scene();
    draw_movers();
    draw_frog();
#ifdef SG6
    rect_fast(0, 0, 128, TOP_Y, COL_BG);
    sg_text_el(1, 0, "FROGGER", COL_TEXT2, 1);
    sg_text_el(34, 0, "Q A O P", COL_TEXT, 1);
    rect_fast(0, 168, 128, 24, COL_BG);
    sg_text_el_c(2, 42, "MARCELO COELHO SILVA", COL_TEXT2);
#else
    rect_fast(0, 0, 128, TOP_Y, COL_HUD_BG);
    rect_fast(12, 16, 104, 34, COL_HUD_BG);
    draw_text_c(22, "FROGGER", COL_RED == COL_TEXT ? COL_TEXT
                                                   : COL_RED, 2);
    draw_text_c(20, "FROGGER", COL_TEXT2, 2);
    draw_text_c(34, "MC-1000", COL_TEXT, 2);
    draw_text_c(176, "Q A O P PULA", COL_TEXT, 1);
    draw_text_c(184, "MARCELO COELHO SILVA", COL_TEXT2, 1);
#endif
    if (hi_score > 0) {
#ifdef SG6
        sg_text_el(40, 0, "REC", COL_TEXT, 1);
        sg_num_el(52, 0, hi_score, 6, COL_TEXT2);
#else
        rect_fast(24, 44, 80, 9, COL_HUD_BG);
        draw_text(30, 46, "RECORDE", COL_TEXT, 1);
        draw_num(62, 46, hi_score, 6, COL_TEXT2);
#endif
    }
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 0;
    draw_title();
    for (;;) {
        input = read_input();
        if ((input & MOVE_FIRE) && !(prev & MOVE_FIRE)) {
            control_joystick_mode = input_fire_joy && !input_fire_key;
            return;
        }
        prev = input;
        if ((frame_no & 31) == 0) {
#ifdef SG6
            rect_fast(0, 168, 128, 24, COL_BG);
            if ((frame_no >> 5) & 1)
                sg_text_el_c(8, 42, "M OU FOGO COMECA",
                             COL_TEXT2);
            else
                sg_text_el_c(2, 42, "MARCELO COELHO SILVA",
                             COL_TEXT2);
#else
            rect_fast(0, TIME_Y, 128, 10, COL_HUD_BG);
            if ((frame_no >> 5) & 1)
                draw_text_c(TIME_Y + 2, "M TECLADO - FOGO JOYSTICK",
                            COL_TEXT2, 1);
#endif
        }
        frame_wait();
        frame_no++;
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 2;
#ifdef SG6
    rect_fast(8, 64, 112, 64, COL_BG);
    sg_text_el(10, 17, "FIM DE JOGO", COL_TEXT2, 1);
    sg_text_el(10, 24, "PONTOS", COL_TEXT, 1);
    sg_num_el(36, 24, score, 6, COL_TEXT2);
    sg_text_el(10, 30, "RECORDE", COL_TEXT, 1);
    sg_num_el(40, 30, hi_score, 6, COL_TEXT2);
#else
    rect_fast(14, 52, 100, 84, COL_TEXT);
    rect_fast(16, 54, 96, 80, COL_HUD_BG);
    draw_text_c(64, "FIM DE JOGO", COL_RED == COL_TEXT ? COL_TEXT
                                                      : COL_RED, 2);
    draw_text_c(62, "FIM DE JOGO", COL_TEXT2, 2);
    draw_text(30, 86, "PONTOS", COL_TEXT, 1);
    draw_num(58, 86, score, 6, COL_TEXT2);
    draw_text(30, 96, "CASAS", COL_TEXT, 1);
    draw_num(58, 96, (unsigned int)homes_filled, 1, COL_TEXT2);
    draw_text(30, 106, "RECORDE", COL_TEXT, 1);
    draw_num(62, 106, hi_score, 6, COL_TEXT2);
    draw_text_c(120, "FOGO VOLTA", COL_TEXT, 1);
#endif
    for (;;) {
        input = read_input();
        if ((input & MOVE_FIRE) && !(prev & MOVE_FIRE))
            return;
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
    (void)prev_input;
    __asm__("\tdi\n");
    gaming_mode_init();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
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
        game_state = 1;
        play_game();
        if (score > hi_score)
            hi_score = score;
        mirror_score();
        game_over_screen();
    }
    return 0;
}
