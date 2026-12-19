/*
 * SEA WAR MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir das descricoes publicas do Sea War (Panda Software,
 * ZX81 16K, 1982): o submarino do jogador navega logo abaixo da
 * superficie contra U-boats, navios de guerra e helicopteros.
 * Cinco comandos: sobe, desce, avanca (sem segurar, deriva de
 * volta para a esquerda), torpedo lateral e missil vertical.
 * Helicoptero so cai com o missil, U-boat so com o torpedo e o
 * navio com qualquer um dos dois; 20/50/100 pontos; submarino
 * extra a 1000, 4500 e intervalos seguintes; tres submarinos.
 * No comeco e a cada vida perdida um navio grande cruza a tela
 * e deposita o submarino na agua, e a superficie esta sempre em
 * movimento. Nenhuma ROM foi baixada e nenhum codigo, desenho ou
 * som do original foi copiado. Sequencia 09 do conjunto
 * "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-08: modo de jogo do
 * MC-1000 (fita -subtype=gaming/TLOAD, pagina 0x0100-0x01FF
 * reinicializada, placar espelhado, IRQ da ROM nao encadeada),
 * tick proprio de 368 Hz, matriz lida direto pelo AY-3-8910
 * (reg7 reescrito a cada varredura), desenho incremental.
 * Tres variantes do mesmo fonte: colorida CG6 (128x192, 4 cores
 * CSS=0, porta $80=$98: ceu amarelo, mar azul, submarino
 * amarelo, inimigos vermelhos/verdes), fiel monocromatica
 * RG6/HGR (-DMONO, 256x192, $80=$9E, preto sobre branco) e
 * blocos SG6 (-DSG6, 64x48 elementos, $80=$60). No MC-1000 de
 * fabrica o A/S e global na porta $80: sem misturar texto com
 * blocos, entao placar e mensagens do SG6 vao em letras de
 * bloco. O EMU1000 nao renderiza SG6; a variante e conferida em
 * harness proprio (tests/smoke_z80.py), sem teste em hardware.
 *
 * Controles: Q sobe, A desce, P avanca (soltar deriva para
 * tras), M/espaco torpedo lateral, N/O missil vertical; ou
 * joystick 1 cima/baixo, direita avanca, fogo torpedo e
 * esquerda missil. Quem comeca escolhe o modo (M = teclado,
 * fogo = joystick), pois o Q e o "baixo" do joystick 1.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT   1
#define MOVE_LEFT    2
#define MOVE_DOWN    4
#define MOVE_UP      8
#define MOVE_FIRE    16
#define MOVE_MISSILE 32

#if defined(SG6)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_AIR    4              /* elemento apagado: preto */
#define C_WATER  4
#define C_HUD    4
#define C_WAVE   2              /* ondas azuis em blocos */
#define C_SEABED 0
#define C_TXT    0
#define C_NUM    1
#define C_TXT2   1
#define C_WIN    4
#elif !defined(MONO)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_AIR    1              /* ceu amarelo */
#define C_WATER  2              /* mar azul */
#define C_HUD    2
#define C_WAVE   0              /* espuma verde */
#define C_SEABED 0
#define C_TXT    0
#define C_NUM    1
#define C_TXT2   2
#define C_WIN    2
#else
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define C_GREEN  0
#define C_YELLOW 0
#define C_BLUE   0
#define C_RED    0
#define C_AIR    1
#define C_WATER  1
#define C_HUD    1
#define C_WAVE   0
#define C_SEABED 0
#define C_TXT    0
#define C_NUM    0
#define C_TXT2   0
#define C_WIN    1
#endif

#define HUD_H    24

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
    /* escrita direta por celula (2x3 elementos): a versao
     * elemento a elemento derrubava o quadro no SG6 */
    int ex1, ex2, ey1, ey2, cx, crow, sub;
    if (w <= 0 || h <= 0)
        return;
    ex1 = x >> 1; ey1 = y >> 2;
    ex2 = (x + w - 1) >> 1; ey2 = (y + h - 1) >> 2;
    if (ex1 < 0) ex1 = 0;
    if (ey1 < 0) ey1 = 0;
    if (ex2 > 63) ex2 = 63;
    if (ey2 > 47) ey2 = 47;
    for (crow = ey1 / 3; crow <= ey2 / 3; crow++) {
        unsigned char bits = 0;
        unsigned char *row = sg_target + crow * 32;
        for (sub = 0; sub < 3; sub++) {
            int ey = crow * 3 + sub;
            if (ey >= ey1 && ey <= ey2)
                bits |= (unsigned char)(0x30 >> (sub * 2));
        }
        for (cx = ex1 >> 1; cx <= (ex2 >> 1); cx++) {
            unsigned char m = 0;
            unsigned char *pp = row + cx;
            if (ex1 <= cx * 2 && cx * 2 <= ex2)
                m |= (unsigned char)(bits & 0x2A);
            if (ex1 <= cx * 2 + 1 && cx * 2 + 1 <= ex2)
                m |= (unsigned char)(bits & 0x15);
            if (c >= 4)
                *pp &= (unsigned char)~m;
            else
                *pp = (unsigned char)((*pp & (unsigned char)~m) |
                                      (c << 6) | m);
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
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y6 (0xBF): N=02
 * Y7 (0x7F): O=02   Y4 (0xEF): espaco=08
 * (mapa da matriz conferido na rotina de varredura da ROM) */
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
    if (y1 & 0x08) input |= MOVE_MISSILE; /* joy esquerda ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    {
        static const unsigned char keys[5][3] = {
            {0xFE, 0x04, MOVE_RIGHT},   /* P: avanca */
            {0xDF, 0x02, MOVE_FIRE},    /* M: torpedo */
            {0xEF, 0x08, MOVE_FIRE},    /* espaco: torpedo */
            {0xBF, 0x02, MOVE_MISSILE}, /* N: missil p/ cima */
            {0x7F, 0x02, MOVE_MISSILE}  /* O: missil p/ cima */
        };
        int i;
        input_fire_key = 0;
        for (i = 0; i < 5; i++)
            if (scan_line(keys[i][0]) & keys[i][1]) {
                input |= keys[i][2];
                if (keys[i][2] == MOVE_FIRE)
                    input_fire_key = 1;
            }
    }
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
 * 1 tiro, 2 inimigo abatido, 3 explosao, 4 bonus, 5 morte,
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
    int t;
    if (sfx_frames <= 0)
        return;
    sfx_frames -= dt;
    if (sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
        return;
    }
    t = sfx_frames;
    if (sfx_kind == 1) {
        ay_tone(0, 60 + t * 30, 9);                     /* laser */
    } else if (sfx_kind == 2 || sfx_kind == 3 || sfx_kind == 5) {
        ay_tone(0, 90 + t * 8, 12);                     /* explosao */
        ay_noise(10, 9);
    } else {
        ay_tone(0, 255 - (t / 6) * 32, 11);             /* jingle */
    }
}

/* ---------------- estado exposto (smoke test le pelo .map) -- */
#define NUBOAT 4
#define NHELI  2
#define NTORP  3
#define NMISS  3
#define NESHOT 6
#define SURF_Y 56               /* linha da superficie */
#define SEA_BOT 178             /* fundo do mar */

int player_x, player_y;         /* submarino do jogador */
int scroll_x;                   /* avanco das ondas/fundo */
int level;                      /* dificuldade, sobe com os pontos */
unsigned int score;
int lives;                      /* tres submarinos */
int kills, kills_uboat, kills_ship, kills_heli;
int deaths_count, extra_subs, next_extra;
int uboat_active[NUBOAT];
int uboat_x[NUBOAT], uboat_y[NUBOAT];
int ship_active, ship_x;        /* navio de guerra na superficie */
int heli_active[NHELI];
int heli_x[NHELI], heli_y[NHELI];
int torp_active[NTORP];
int torp_x[NTORP], torp_y[NTORP];
int miss_active[NMISS];
int miss_x[NMISS], miss_y[NMISS];
int eshot_active[NESHOT];
int eshot_x[NESHOT], eshot_y[NESHOT];
int eshot_vx[NESHOT], eshot_vy[NESHOT];
int shots_fired, missiles_fired, enemy_shots;
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int spawn_timer, ship_timer, heli_timer, deposit_timer;

static unsigned int hi_score;
static int rng_state;
static int frame_no;
static int torp_cd, miss_cd;
static int invuln_timer;
static int uboat_fire[NUBOAT], uboat_timer[NUBOAT];
static int ship_fire, heli_fire[NHELI], heli_timer2[NHELI];
static int expl_x, expl_y, expl_timer;
static int hud_score, hud_lives, hud_level;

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

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw <= bx) return 0;
    if (bx + bw <= ax) return 0;
    if (ay + ah <= by) return 0;
    if (by + bh <= ay) return 0;
    return 1;
}

static void add_score(int pts)
{
    score = (unsigned int)((int)score + pts);
    if (score > 60000U)
        score = 60000U;
    level = 1 + (int)(score / 600U);
    if (level > 6)
        level = 6;
    /* submarino extra a 1000, 4500 e intervalos seguintes */
    while ((int)score >= next_extra) {
        lives++;
        extra_subs++;
        if (next_extra == 1000)
            next_extra = 4500;
        else
            next_extra += 3500;
        sfx_start(7);
    }
}

/* ---------------- cenario: ceu, mar, ondas, fundo ----------- */
static void draw_waves(void)
{
#ifdef SG6
    /* escrita direta nas celulas da superficie (fileira de
     * elementos 12..14): elemento a elemento pelo rect_fast
     * derrubava o quadro no SG6 */
    int cx;
    for (cx = 0; cx < 32; cx++) {
        unsigned char bits = ((cx + (scroll_x >> 2)) & 1)
            ? 0x03 : 0x0C;
        ((unsigned char *)0x8000)[4 * 32 + cx] =
            (unsigned char)((C_WAVE << 6) | bits);
    }
#else
    int x, wy;
    rect_fast(0, SURF_Y - 4, 128, 4, C_AIR);
    rect_fast(0, SURF_Y, 128, 4, C_WATER);
    for (x = 0; x < 128; x += 4) {
        wy = SURF_Y - 3;
        if (((x + scroll_x) >> 2) & 1)
            wy = SURF_Y - 1;
        rect_fast(x, wy, 4, 2, C_WAVE);
    }
#endif
}

static void draw_seabed(void)
{
#ifdef SG6
    int cx;
    for (cx = 0; cx < 32; cx++) {
        int rock = ((cx + (scroll_x >> 3)) & 7) == 0;
        ((unsigned char *)0x8000)[14 * 32 + cx] = rock ? 0
            : (unsigned char)((C_SEABED << 6) | 0x03);
        ((unsigned char *)0x8000)[15 * 32 + cx] =
            (unsigned char)((C_SEABED << 6) |
                            (rock ? 0x30 : 0x3F));
    }
#else
    int x;
    rect_fast(0, SEA_BOT, 128, 192 - SEA_BOT, C_SEABED);
    for (x = 0; x < 128; x += 16) {
        int rx = x - ((scroll_x >> 1) & 15);
        rect_fast(rx, SEA_BOT + 4, 6, 3, C_WATER);
        rect_fast(rx + 9, SEA_BOT + 9, 4, 2, C_WATER);
    }
#endif
}

static void draw_hud(int force)
{
    int i;
#ifdef SG6
    /* placar em letras de bloco: pontos | subs | nivel (A/S global) */
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 64);
        hud_score = hud_lives = hud_level = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        for (i = 0; i < 2; i++)
            memset((void *)(0x8000 + i * 32), 0, 10);
        sg_num_el(0, 0, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        sg_num_el(30, 0, lives, 1, C_YELLOW);
    }
    if (level != hud_level) {
        hud_level = level;
        sg_num_el(56, 0, level, 2, C_GREEN);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_HUD);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
        draw_text(2, 2, "PONTOS", C_TXT, 1);
        draw_text(2, 11, "SUBS", C_TXT, 1);
        draw_text(84, 11, "NIVEL", C_TXT, 1);
        hud_score = hud_lives = hud_level = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 2, 24, 5, C_HUD);
        draw_num(30, 2, score, 5, C_NUM);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(22, 10, 54, 7, C_HUD);
        for (i = 0; i < lives && i < 6; i++) {
            rect_fast(22 + i * 9, 13, 7, 2, C_YELLOW);
            rect_fast(24 + i * 9, 11, 2, 2, C_RED);
        }
    }
    if (level != hud_level) {
        hud_level = level;
        rect_fast(108, 11, 12, 5, C_HUD);
        draw_num(108, 11, level, 2, C_NUM);
    }
#endif
}

static void draw_scene(void)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, HUD_H, 128, SURF_Y - HUD_H, C_AIR);
    rect_fast(0, SURF_Y, 128, SEA_BOT - SURF_Y, C_WATER);
#endif
    draw_waves();
    draw_seabed();
    draw_hud(1);
}

static void message_box(const char *line1, const char *line2)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000 + 320, 0, 192);
    sg_text_el(14, 31, line1, C_YELLOW, 1);
    sg_text_el(14, 37, line2, C_GREEN, 1);
#else
    rect_fast(14, 76, 100, 34, C_GREEN);
    rect_fast(16, 78, 96, 30, C_WATER);
    draw_text_c(84, line1, C_NUM, 1);
    draw_text_c(94, line2, C_TXT, 1);
#endif
}

/* retangulos desenhados das entidades, para apagar com o fundo
 * (ceu acima da superficie, agua abaixo; desenho incremental) */
#define NRECT 28
static int rect_x[NRECT], rect_y[NRECT], rect_w[NRECT], rect_h[NRECT];
static int n_rect;

static void record_rect(int x, int y, int w, int h)
{
    if (n_rect >= NRECT)
        return;
    rect_x[n_rect] = x;
    rect_y[n_rect] = y;
    rect_w[n_rect] = w;
    rect_h[n_rect] = h;
    n_rect++;
}

static void erase_bg(int x, int y, int w, int h)
{
    if (y < SURF_Y) {
        int hh = h;
        if (y + hh > SURF_Y)
            hh = SURF_Y - y;
        if (hh > 0)
            rect_fast(x, y, w, hh, C_AIR);
    }
    if (y + h > SURF_Y) {
        int yy = y;
        if (yy < SURF_Y)
            yy = SURF_Y;
        rect_fast(x, yy, w, y + h - yy, C_WATER);
    }
}

static void erase_entities(void)
{
    int r;
    for (r = 0; r < n_rect; r++) {
        int y = rect_y[r];
        int h = rect_h[r];
        if (y < HUD_H) {
            h -= HUD_H - y;
            y = HUD_H;
        }
        if (h > 0)
            erase_bg(rect_x[r], y, rect_w[r], h);
    }
    n_rect = 0;
}

/* ---------------- desenhos (originais) ---------------------- */
static void draw_player(void)
{
    int x = player_x, y = player_y;
    record_rect(x - 2, y, 20, 8);
    rect_fast(x + 2, y + 2, 12, 4, C_YELLOW);   /* casco */
    rect_fast(x + 14, y + 3, 3, 2, C_YELLOW);   /* proa */
    rect_fast(x, y + 1, 2, 5, C_RED);           /* leme */
    rect_fast(x + 6, y, 4, 2, C_RED);           /* torre */
    plot(x + 7, y + 3, C_WIN);                  /* vigia */
    plot(x + 10, y + 3, C_WIN);
    if (frame_no & 2)
        plot(x - 2, y + 3, C_WAVE);             /* bolhas */
}

static void draw_uboat(int i)
{
    int x = uboat_x[i], y = uboat_y[i];
    record_rect(x, y, 17, 8);
    rect_fast(x + 2, y + 2, 12, 4, C_RED);      /* casco (proa p/ esquerda) */
    rect_fast(x, y + 3, 2, 2, C_RED);
    rect_fast(x + 14, y + 1, 2, 5, C_YELLOW);   /* leme */
    rect_fast(x + 6, y, 4, 2, C_YELLOW);        /* torre */
    plot(x + 4, y + 3, C_WIN);
}

static void draw_ship_at(int x)
{
    record_rect(x, 40, 26, 24);
    rect_fast(x + 2, 52, 22, 8, C_GREEN);       /* casco ate abaixo da linha */
    rect_fast(x, 54, 2, 4, C_GREEN);            /* proa */
    rect_fast(x + 6, 46, 12, 6, C_RED);         /* superestrutura */
    rect_fast(x + 10, 40, 3, 6, C_RED);         /* chamine */
    rect_fast(x + 18, 48, 5, 2, C_YELLOW);      /* canhao */
    plot(x + 8, 48, C_WIN);
    plot(x + 12, 48, C_WIN);
}

static void draw_heli(int i)
{
    int x = heli_x[i], y = heli_y[i];
    record_rect(x - 4, y - 3, 24, 13);
    rect_fast(x + 2, y + 1, 9, 5, C_RED);       /* cabine */
    rect_fast(x + 11, y + 2, 7, 1, C_RED);      /* cauda */
    rect_fast(x + 17, y, 2, 4, C_YELLOW);       /* rotor de cauda */
    rect_fast(x + 6, y - 1, 1, 2, C_YELLOW);    /* mastro */
    plot(x + 3, y + 2, C_WIN);
    plot(x + 4, y + 2, C_WIN);
    if (frame_no & 2)
        rect_fast(x - 4, y - 3, 20, 1, C_YELLOW); /* rotor girando */
    else
        rect_fast(x, y - 3, 12, 1, C_YELLOW);
    rect_fast(x + 3, y + 7, 8, 1, C_YELLOW);    /* patins */
}

static void draw_entities(void)
{
    int i;
    if (ship_active)
        draw_ship_at(ship_x);
    if (deposit_timer > 0)
        draw_ship_at(128 - (62 - deposit_timer) * 2);
    for (i = 0; i < NHELI; i++)
        if (heli_active[i])
            draw_heli(i);
    for (i = 0; i < NUBOAT; i++)
        if (uboat_active[i])
            draw_uboat(i);
    for (i = 0; i < NTORP; i++)
        if (torp_active[i]) {
            record_rect(torp_x[i], torp_y[i], 7, 3);
            rect_fast(torp_x[i], torp_y[i] + 1, 6, 1, C_YELLOW);
            plot(torp_x[i] + 6, torp_y[i] + 1, C_RED);
        }
    for (i = 0; i < NMISS; i++)
        if (miss_active[i]) {
            record_rect(miss_x[i], miss_y[i], 3, 8);
            rect_fast(miss_x[i] + 1, miss_y[i], 1, 6, C_RED);
            if (frame_no & 2)
                plot(miss_x[i] + 1, miss_y[i] + 7, C_YELLOW);
        }
    for (i = 0; i < NESHOT; i++)
        if (eshot_active[i]) {
            record_rect(eshot_x[i], eshot_y[i], 6, 3);
            if (eshot_vy[i] > 0)
                rect_fast(eshot_x[i] + 2, eshot_y[i], 2, 3, C_RED);
            else
                rect_fast(eshot_x[i], eshot_y[i] + 1, 5, 1, C_RED);
        }
    if (expl_timer > 0) {
        record_rect(expl_x - 7, expl_y - 7, 15, 15);
        rect_fast(expl_x - 7, expl_y, 15, 2, C_RED);
        rect_fast(expl_x, expl_y - 7, 2, 15, C_RED);
        rect_fast(expl_x - 3, expl_y - 3, 7, 7, C_YELLOW);
    }
    if (invuln_timer <= 0 || (frame_no & 4) || deposit_timer > 0)
        draw_player();
    else
        record_rect(player_x - 2, player_y, 20, 8);
}

/* ---------------- logica ----------------------------------- */
static void start_explosion(int x, int y)
{
    expl_x = x;
    expl_y = y;
    expl_timer = 18;
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < NUBOAT; i++)
        uboat_active[i] = 0;
    for (i = 0; i < NHELI; i++)
        heli_active[i] = 0;
    for (i = 0; i < NTORP; i++)
        torp_active[i] = 0;
    for (i = 0; i < NMISS; i++)
        miss_active[i] = 0;
    for (i = 0; i < NESHOT; i++)
        eshot_active[i] = 0;
    ship_active = 0;
    expl_timer = 0;
    n_rect = 0;
}

static void enemy_shoot(int x, int y, int vx, int vy)
{
    int b;
    for (b = 0; b < NESHOT; b++)
        if (!eshot_active[b])
            break;
    if (b >= NESHOT)
        return;
    eshot_active[b] = 1;
    eshot_x[b] = x;
    eshot_y[b] = y;
    eshot_vx[b] = vx;
    eshot_vy[b] = vy;
    enemy_shots++;
}

static void spawn_uboat(void)
{
    int i;
    for (i = 0; i < NUBOAT; i++)
        if (!uboat_active[i])
            break;
    if (i >= NUBOAT)
        return;
    uboat_active[i] = 1;
    uboat_x[i] = 116;
    uboat_y[i] = 66 + rnd(92);
    uboat_timer[i] = rnd(30);
    uboat_fire[i] = 60 + rnd(80);
}

static int count_uboats(void)
{
    int i, n = 0;
    for (i = 0; i < NUBOAT; i++)
        if (uboat_active[i])
            n++;
    return n;
}

static void update_enemies(void)
{
    int i;
    /* U-boats: vem da direita atirando torpedos */
    for (i = 0; i < NUBOAT; i++) {
        if (!uboat_active[i])
            continue;
        uboat_timer[i]++;
        uboat_x[i]--;
        if (level >= 4 && (uboat_timer[i] & 1))
            uboat_x[i]--;
        if (uboat_timer[i] % 28 == 0) {
            if ((uboat_timer[i] / 28) & 1)
                uboat_y[i] += 3;
            else
                uboat_y[i] -= 3;
        }
        if (uboat_y[i] < 62)
            uboat_y[i] = 62;
        if (uboat_y[i] > 162)
            uboat_y[i] = 162;
        if (uboat_x[i] < -18) {
            uboat_active[i] = 0;
            continue;
        }
        if (uboat_fire[i] > 0)
            uboat_fire[i]--;
        if (uboat_fire[i] <= 0) {
            int gap = 120 - level * 12;
            if (gap < 45)
                gap = 45;
            uboat_fire[i] = gap + rnd(70);
            if (uboat_x[i] > player_x + 26)
                enemy_shoot(uboat_x[i] - 6, uboat_y[i] + 3, -3, 0);
        }
    }
    /* navio de guerra: cruza a superficie, tiro diagonal */
    if (ship_active) {
        if (frame_no & 1)
            ship_x--;
        if (ship_x < -28)
            ship_active = 0;
        else {
            if (ship_fire > 0)
                ship_fire--;
            if (ship_fire <= 0) {
                ship_fire = 85 + rnd(50);
                if (ship_x > player_x + 10)
                    enemy_shoot(ship_x + 2, 58, -2, 2);
            }
        }
    }
    /* helicopteros: sobrevoam e soltam cargas de profundidade */
    for (i = 0; i < NHELI; i++) {
        if (!heli_active[i])
            continue;
        heli_timer2[i]++;
        heli_x[i]--;
        if (heli_timer2[i] % 24 == 0) {
            if ((heli_timer2[i] / 24) & 1)
                heli_y[i] += 2;
            else
                heli_y[i] -= 2;
        }
        if (heli_y[i] < 30)
            heli_y[i] = 30;
        if (heli_y[i] > 42)
            heli_y[i] = 42;
        if (heli_x[i] < -20) {
            heli_active[i] = 0;
            continue;
        }
        if (heli_fire[i] > 0)
            heli_fire[i]--;
        if (heli_fire[i] <= 0) {
            heli_fire[i] = 80 + rnd(60);
            enemy_shoot(heli_x[i] + 5, heli_y[i] + 9, 0, 2);
        }
    }
}

static void fire_torpedo(void)
{
    int i;
    for (i = 0; i < NTORP; i++)
        if (!torp_active[i])
            break;
    if (i >= NTORP)
        return;
    torp_active[i] = 1;
    torp_x[i] = player_x + 17;
    torp_y[i] = player_y + 3;
    shots_fired++;
    torp_cd = 11;
    sfx_start(1);
}

static void fire_missile(void)
{
    int i;
    for (i = 0; i < NMISS; i++)
        if (!miss_active[i])
            break;
    if (i >= NMISS)
        return;
    miss_active[i] = 1;
    miss_x[i] = player_x + 7;
    miss_y[i] = player_y - 8;
    missiles_fired++;
    miss_cd = 15;
    sfx_start(1);
}

static void kill_uboat(int a)
{
    uboat_active[a] = 0;
    kills++;
    kills_uboat++;
    start_explosion(uboat_x[a] + 8, uboat_y[a] + 3);
    sfx_start(2);
    add_score(20);
}

static void kill_ship(void)
{
    ship_active = 0;
    kills++;
    kills_ship++;
    start_explosion(ship_x + 13, 52);
    sfx_start(2);
    add_score(50);
}

static void kill_heli(int a)
{
    heli_active[a] = 0;
    kills++;
    kills_heli++;
    start_explosion(heli_x[a] + 7, heli_y[a] + 4);
    sfx_start(2);
    add_score(100);
}

static void update_shots(void)
{
    int i, a;
    /* torpedo lateral: U-boats e navio (nunca helicoptero) */
    for (i = 0; i < NTORP; i++) {
        if (!torp_active[i])
            continue;
        torp_x[i] += 5;
        if (torp_x[i] > 128) {
            torp_active[i] = 0;
            continue;
        }
        for (a = 0; a < NUBOAT; a++) {
            if (!uboat_active[a])
                continue;
            if (overlap(torp_x[i], torp_y[i], 7, 3,
                        uboat_x[a], uboat_y[a], 17, 8)) {
                torp_active[i] = 0;
                kill_uboat(a);
                break;
            }
        }
        if (torp_active[i] && ship_active &&
            overlap(torp_x[i], torp_y[i], 7, 3,
                    ship_x, 42, 26, 20)) {
            torp_active[i] = 0;
            kill_ship();
        }
    }
    /* missil vertical: navio e helicoptero (nunca U-boat) */
    for (i = 0; i < NMISS; i++) {
        if (!miss_active[i])
            continue;
        miss_y[i] -= 5;
        if (miss_y[i] < HUD_H + 2) {
            miss_active[i] = 0;
            continue;
        }
        for (a = 0; a < NHELI; a++) {
            if (!heli_active[a])
                continue;
            if (overlap(miss_x[i], miss_y[i], 3, 8,
                        heli_x[a], heli_y[a], 18, 10)) {
                miss_active[i] = 0;
                kill_heli(a);
                break;
            }
        }
        if (miss_active[i] && ship_active &&
            overlap(miss_x[i], miss_y[i], 3, 8,
                    ship_x, 42, 26, 20)) {
            miss_active[i] = 0;
            kill_ship();
        }
    }
    /* tiros inimigos */
    for (i = 0; i < NESHOT; i++) {
        if (!eshot_active[i])
            continue;
        eshot_x[i] += eshot_vx[i];
        eshot_y[i] += eshot_vy[i];
        if (eshot_x[i] < -6 || eshot_x[i] > 128 ||
            eshot_y[i] > SEA_BOT - 4)
            eshot_active[i] = 0;
    }
}

static void update_player(int input)
{
    if (input & MOVE_UP)
        player_y -= 2;
    if (input & MOVE_DOWN)
        player_y += 2;
    if (player_y < SURF_Y + 2)
        player_y = SURF_Y + 2;
    if (player_y > 164)
        player_y = 164;
    /* avanco segurado empurra para a direita; soltar deriva
     * de volta para a esquerda, como no classico */
    if (input & MOVE_RIGHT)
        player_x += 2;
    else if (frame_no & 1)
        player_x--;
    if (player_x < 6)
        player_x = 6;
    if (player_x > 100)
        player_x = 100;
    scroll_x++;
    if (scroll_x > 30000)
        scroll_x -= 25600;
}

/* 0 nada, 1 morreu (U-boat, navio ou tiro inimigo) */
static int check_player_hit(void)
{
    int i;
    if (invuln_timer > 0 || deposit_timer > 0)
        return 0;
    for (i = 0; i < NUBOAT; i++) {
        if (!uboat_active[i])
            continue;
        if (overlap(player_x + 1, player_y + 1, 16, 6,
                    uboat_x[i], uboat_y[i], 17, 8))
            return 1;
    }
    if (ship_active &&
        overlap(player_x + 1, player_y + 1, 16, 6,
                ship_x, 42, 26, 20))
        return 1;
    for (i = 0; i < NESHOT; i++) {
        if (!eshot_active[i])
            continue;
        if (overlap(player_x + 1, player_y + 1, 16, 6,
                    eshot_x[i], eshot_y[i], 6, 3))
            return 1;
    }
    return 0;
}

static void start_deposit(void)
{
    /* o navio-mae cruza e deposita o submarino na agua */
    deposit_timer = 62;
    player_x = 24;
    player_y = SURF_Y + 2;
    invuln_timer = 0;
}

static void play_game(void)
{
    score = 0;
    lives = 3;
    level = 1;
    kills = 0;
    kills_uboat = 0;
    kills_ship = 0;
    kills_heli = 0;
    deaths_count = 0;
    extra_subs = 0;
    next_extra = 1000;
    shots_fired = 0;
    missiles_fired = 0;
    enemy_shots = 0;
    rng_state = (int)ticks | 1;
    game_state = 1;
    scroll_x = 0;
    torp_cd = 0;
    miss_cd = 0;
    clear_entities();
    spawn_timer = 90;
    ship_timer = 600;           /* navio depois de ~20 s */
    heli_timer = 1050;          /* helicoptero depois de ~35 s */
    start_deposit();
    draw_scene();
    draw_entities();

    while (lives > 0) {
        int input, dt, step, died = 0;
        unsigned int now = ticks;
        static unsigned int last_ticks;
        static int tick_acc;
        tick_acc += (int)(now - last_ticks);
        last_ticks = now;
        dt = tick_acc / 12;
        tick_acc %= 12;
        if (dt < 1) dt = 1;
        if (dt > 3) dt = 3;
        frame_no++;

        input = read_input();
        erase_entities();
        for (step = 0; step < dt; step++) {
            if (deposit_timer > 0) {
                deposit_timer--;
                player_y = SURF_Y + 2 + (62 - deposit_timer) / 3;
                if (player_y > 84)
                    player_y = 84;
                scroll_x++;
                if (deposit_timer == 0)
                    invuln_timer = 60;
            } else {
                update_player(input);
                if (torp_cd > 0)
                    torp_cd--;
                if (miss_cd > 0)
                    miss_cd--;
                if ((input & MOVE_FIRE) && torp_cd <= 0)
                    fire_torpedo();
                if ((input & MOVE_MISSILE) && miss_cd <= 0)
                    fire_missile();
                update_shots();
                update_enemies();
                /* escalada: U-boats sempre; navio e helicoptero
                 * entram com o tempo e voltam em intervalos */
                if (spawn_timer > 0)
                    spawn_timer--;
                if (spawn_timer <= 0) {
                    int max_on = 1 + level;
                    int gap = 115 - level * 11;
                    if (max_on > NUBOAT)
                        max_on = NUBOAT;
                    if (gap < 42)
                        gap = 42;
                    if (count_uboats() < max_on)
                        spawn_uboat();
                    spawn_timer = gap + rnd(45);
                }
                if (ship_timer > 0)
                    ship_timer--;
                if (ship_timer <= 0 && !ship_active) {
                    ship_active = 1;
                    ship_x = 110;
                    ship_fire = 70;
                    ship_timer = 900 + rnd(400);
                }
                if (heli_timer > 0)
                    heli_timer--;
                if (heli_timer <= 0) {
                    int i, n = 0, max_h = 1;
                    if (level >= 3)
                        max_h = 2;
                    for (i = 0; i < NHELI; i++)
                        if (heli_active[i])
                            n++;
                    if (n < max_h) {
                        for (i = 0; i < NHELI; i++)
                            if (!heli_active[i])
                                break;
                        if (i < NHELI) {
                            heli_active[i] = 1;
                            heli_x[i] = 112;
                            heli_y[i] = 34;
                            heli_fire[i] = 60;
                            heli_timer2[i] = 0;
                        }
                    }
                    heli_timer = 800 + rnd(400);
                }
            }
            if (expl_timer > 0)
                expl_timer--;
            if (invuln_timer > 0)
                invuln_timer--;
            if (check_player_hit()) {
                died = 1;
                break;
            }
        }
        draw_waves();
        draw_seabed();
        draw_entities();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();

        if (died) {
            int f;
            lives--;
            deaths_count++;
            start_explosion(player_x + 8, player_y + 3);
            sfx_start(5);
            for (f = 0; f < 22; f++) {
                erase_entities();
                if (expl_timer > 0)
                    expl_timer--;
                draw_waves();
                draw_entities();
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            if (lives <= 0)
                break;
            /* tela limpa e o navio-mae deposita outro submarino,
             * mesmo placar e mesmo nivel */
            clear_entities();
            spawn_timer = 110;
            if (ship_timer < 300)
                ship_timer = 300;
            if (heli_timer < 400)
                heli_timer = 400;
            start_deposit();
            draw_scene();
            continue;
        }
    }
    game_state = 2;
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title(void)
{
    game_state = 0;
    score = 0;
    lives = 3;
    level = 1;
    kills = 0;
    scroll_x = 30;
    deposit_timer = 0;
    invuln_timer = 0;
    player_x = 16;
    player_y = 118;
    clear_entities();
    ship_active = 1;
    ship_x = 84;
    heli_active[0] = 1;
    heli_x[0] = 18;
    heli_y[0] = 34;
    uboat_active[0] = 1;
    uboat_x[0] = 88;
    uboat_y[0] = 128;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el(4, 0, "SEA WAR", C_YELLOW, 2);
    draw_waves();
    draw_seabed();
    draw_entities();
    ship_active = 0;
    heli_active[0] = 0;
    uboat_active[0] = 0;
    n_rect = 0;
    sg_text_el_c(2, 36, "Q A P MOVE M N ATIRA", C_GREEN);
#else
    draw_scene();
    draw_entities();
    ship_active = 0;
    heli_active[0] = 0;
    uboat_active[0] = 0;
    n_rect = 0;
    rect_fast(8, 62, 112, 34, C_GREEN);
    rect_fast(10, 64, 108, 30, C_HUD);
    draw_text_c(68, "SEA WAR", C_RED, 2);
    draw_text_c(66, "SEA WAR", C_NUM, 2);
    draw_text_c(84, "DR MARCELO COELHO SILVA", C_TXT, 1);
    rect_fast(0, 146, 128, 30, C_WATER);
    draw_text_c(148, "Q SOBE A DESCE P AVANCA", C_TXT, 1);
    draw_text_c(157, "M TORPEDO - N MISSEL P CIMA", C_TXT, 1);
    draw_text_c(166, "UBOAT 20 NAVIO 50 HELI 100", C_NUM, 1);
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
            {
                unsigned char c = ((frame_no >> 4) & 1)
                    ? C_YELLOW : C_GREEN;
                sg_text_el_c(5, 24, "M TECLADO FOGO JOY", c);
            }
#else
            rect_fast(8, 100, 112, 9, C_WATER);
            if ((frame_no >> 4) & 1)
                draw_text_c(102, "M TECLADO - FOGO JOYSTICK",
                            C_NUM, 1);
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
    sg_text_el(9, 2, "FIM DE", C_YELLOW, 2);
    sg_text_el(17, 13, "JOGO", C_YELLOW, 2);
    sg_text_el(8, 25, "PONTOS", C_GREEN, 1);
    sg_num_el(36, 25, score, 5, C_YELLOW);
    sg_text_el(8, 30, "ABATES", C_GREEN, 1);
    sg_num_el(36, 30, kills, 3, C_YELLOW);
    sg_text_el(8, 35, "NIVEL", C_GREEN, 1);
    sg_num_el(36, 35, level, 2, C_YELLOW);
    sg_text_el(8, 42, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(12, 48, 104, 92, C_GREEN);
    rect_fast(14, 50, 100, 88, C_WATER);
    draw_text_c(58, "FIM DE JOGO", C_RED, 2);
    draw_text_c(56, "FIM DE JOGO", C_NUM, 2);
    draw_text(24, 78, "PONTOS", C_TXT, 1);
    draw_num(56, 78, score, 5, C_NUM);
    draw_text(24, 88, "ABATES", C_TXT, 1);
    draw_num(56, 88, kills, 3, C_NUM);
    draw_text(24, 98, "NIVEL", C_TXT, 1);
    draw_num(56, 98, level, 2, C_NUM);
    if (score >= hi_score && score > 0)
        draw_text_c(112, "NOVO RECORDE!", C_RED, 1);
    draw_text_c(124, "FOGO VOLTA", C_TXT, 1);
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
