/*
 * ALIEN DROPOUT MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir das descricoes publicas do Alien-Dropout (Silversoft,
 * ZX81 16K, 1982, de Andy Glaister): clone do arcade Astro
 * Invader/Zygon. Mariposas assassinas entram uma a uma e se
 * acomodam em dez colunas ("caixas"), cinco de cada lado da
 * mariposa gigante central. Atire nas mariposas dentro das
 * caixas antes que encham: coluna cheia solta as mariposas, que
 * descem sem parar sobre o canhao laser e explodem ao bater no
 * chao. A gigante solta bombas e e indestrutivel na caixa; ao
 * abater 200 mariposas pequenas ela e solta e pode ser morta,
 * abrindo uma nova fase com mariposas mais poderosas. Nivel de
 * habilidade de 1 a 6. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado. Sequencia 09 do
 * conjunto "ZX 81 - MC 1000" (substitui o Orbiter, que e do
 * ZX Spectrum 16K e virou extra fora do placar ZX81).
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-08: modo de jogo do
 * MC-1000 (fita -subtype=gaming/TLOAD, pagina 0x0100-0x01FF
 * reinicializada, placar espelhado, IRQ da ROM nao encadeada),
 * tick proprio de 368 Hz, matriz lida direto pelo AY-3-8910
 * (reg7 reescrito a cada varredura), desenho incremental.
 * Tres variantes do mesmo fonte: colorida CG6 (128x192, 4 cores
 * CSS=0, porta $80=$98: ceu azul, mariposas verdes/amarelas,
 * gigante vermelha/amarela), fiel monocromatica RG6/HGR
 * (-DMONO, 256x192, $80=$9E, preto sobre branco) e blocos SG6
 * (-DSG6, 64x48 elementos, $80=$60). No MC-1000 de fabrica o
 * A/S e global na porta $80: sem misturar texto com blocos,
 * entao placar e mensagens do SG6 vao em letras de bloco. O
 * EMU1000 nao renderiza SG6; a variante e conferida em harness
 * proprio (tests/smoke_z80.py), sem teste em hardware.
 *
 * Controles: O esquerda, P direita, M/espaco laser; ou
 * joystick 1 esquerda/direita/fogo. No titulo, O/P escolhe o
 * nivel de habilidade 1-6. Quem comeca escolhe o modo
 * (M = teclado, fogo = joystick).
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
#define C_AIR    2              /* ceu azul */
#define C_WATER  2              /* mar azul */
#define C_HUD    2
#define C_WAVE   0              /* espuma verde */
#define C_SEABED 0
#define C_TXT    0
#define C_NUM    1
#define C_TXT2   1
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
 * Y1 (0xFD): Y/joy-esq=08 1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y7 (0x7F): O=02   Y5 (0xDF): M=02
 * Y4 (0xEF): espaco=08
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
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joy esquerda ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joy direita ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    {
        static const unsigned char keys[4][3] = {
            {0xFE, 0x04, MOVE_RIGHT},   /* P: direita */
            {0x7F, 0x02, MOVE_LEFT},    /* O: esquerda */
            {0xDF, 0x02, MOVE_FIRE},    /* M: laser */
            {0xEF, 0x08, MOVE_FIRE}     /* espaco: laser */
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
#define NCOL   10
#define CAP    6                /* mariposas por coluna/caixa */
#define NDIV   12
#define NBOMB  4
#define NSHOT  3
#define GROUND_Y 184
#define PLAYER_Y 172

int player_x;
int skill;                      /* nivel de habilidade 1..6 */
int stage;                      /* fase; sobe ao matar a gigante */
unsigned int score;
int lives;
int kills_small;                /* abates rumo aos 200 */
int kills_total;
int deaths_count, extra_lives, next_extra;
int column_count[NCOL];
int entry_active, entry_x, entry_y, entry_col;
int diver_active[NDIV];
int diver_x[NDIV], diver_y[NDIV];
int bomb_active[NBOMB];
int bomb_x[NBOMB], bomb_y[NBOMB];
int shot_active[NSHOT];
int shot_x[NSHOT], shot_y[NSHOT];
int big_state;                  /* 0 na caixa 1 solta */
int big_x, big_y, big_hp;
int big_releases, big_blocked_hits, columns_released;
int ground_hits, shots_fired, bombs_dropped;
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int entry_timer, bomb_timer;

static const int col_x[NCOL] = {2,11,20,29,38,82,91,100,109,118};
static unsigned int hi_score;
static int rng_state;
static int frame_no;
static int shot_cd;
static int invuln_timer;
static int next_col;
static int big_vx;
static int expl_x, expl_y, expl_timer;
static int hud_score, hud_lives, hud_stage, hud_kills;
static int drawn_col[NCOL];     /* colunas ja desenhadas (estatico) */
static int big_drawn;           /* gigante na caixa ja desenhada */
static int static_dirty;        /* explosao/gigante apagou o estatico */
static int dirty_x1, dirty_x2;
static int prev_big_x, prev_big_y, prev_big_state;
static int ground_dirty;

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
    while ((int)score >= next_extra) {
        lives++;
        extra_lives++;
        next_extra += 5000;
        sfx_start(7);
    }
}

static int slot_y(int i)
{
    return 32 + i * 9;
}

/* ---------------- cenario e HUD ---------------------------- */
static void draw_box_col(int c)
{
    rect_fast(col_x[c] - 1, 29, 1, 58, C_TXT2);
    rect_fast(col_x[c] + 8, 29, 1, 58, C_TXT2);
    rect_fast(col_x[c] - 1, 86, 10, 1, C_TXT2);
}

static void draw_boxes(void)
{
    int c;
    for (c = 0; c < NCOL; c++)
        draw_box_col(c);
}

static void draw_ground(void)
{
    rect_fast(0, GROUND_Y, 128, 192 - GROUND_Y, C_GREEN);
    rect_fast(0, GROUND_Y, 128, 1, C_YELLOW);
}

static void draw_hud(int force)
{
    int i;
#ifdef SG6
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 64);
        hud_score = hud_lives = hud_stage = hud_kills = -1;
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
        sg_num_el(26, 0, lives, 1, C_YELLOW);
    }
    if (kills_small != hud_kills) {
        hud_kills = kills_small;
        sg_num_el(36, 0, kills_small, 3, C_GREEN);
    }
    if (stage != hud_stage) {
        hud_stage = stage;
        sg_num_el(56, 0, stage, 2, C_GREEN);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_HUD);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
        draw_text(2, 2, "PONTOS", C_TXT, 1);
        draw_text(2, 11, "CANHOES", C_TXT, 1);
        draw_text(58, 11, "ABATES", C_TXT, 1);
        draw_text(100, 11, "FASE", C_TXT, 1);
        hud_score = hud_lives = hud_stage = hud_kills = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 2, 24, 5, C_HUD);
        draw_num(30, 2, score, 5, C_NUM);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(34, 10, 28, 7, C_HUD);
        for (i = 0; i < lives && i < 3; i++) {
            rect_fast(34 + i * 8, 14, 7, 2, C_YELLOW);
            rect_fast(37 + i * 8, 11, 1, 3, C_RED);
        }
    }
    if (kills_small != hud_kills) {
        hud_kills = kills_small;
        rect_fast(84, 11, 12, 5, C_HUD);
        draw_num(84, 11, kills_small, 3, C_NUM);
    }
    if (stage != hud_stage) {
        hud_stage = stage;
        rect_fast(118, 11, 8, 5, C_HUD);
        draw_num(118, 11, stage, 1, C_NUM);
    }
#endif
}

static void draw_scene(void)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, HUD_H, 128, 192 - HUD_H, C_AIR);
#endif
    draw_boxes();
    draw_ground();
    draw_hud(1);
    {
        int c;
        for (c = 0; c < NCOL; c++)
            drawn_col[c] = -1;
    }
    big_drawn = 0;
    prev_big_state = 0;
    static_dirty = 0;
    dirty_x1 = 0;
    dirty_x2 = 127;
    ground_dirty = 0;
}

/* retangulos desenhados, para apagar com o fundo (incremental) */
#define NRECT 40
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
            rect_fast(rect_x[r], y, rect_w[r], h, C_AIR);
        if (y < 92 && (rect_w[r] == 15 || rect_w[r] == 36)) {
            if (!static_dirty) {
                static_dirty = 1;
                dirty_x1 = rect_x[r];
                dirty_x2 = rect_x[r] + rect_w[r];
            } else {
                if (rect_x[r] < dirty_x1)
                    dirty_x1 = rect_x[r];
                if (rect_x[r] + rect_w[r] > dirty_x2)
                    dirty_x2 = rect_x[r] + rect_w[r];
            }
        }
        if (y + h > GROUND_Y)
            ground_dirty = 1;
    }
    n_rect = 0;
}

/* ---------------- desenhos (originais) ---------------------- */
static void draw_moth(int x, int y, unsigned char c)
{
    rect_fast(x + 3, y + 1, 2, 5, c);           /* corpo */
    rect_fast(x, y, 3, 2, c);                   /* asa esquerda */
    rect_fast(x + 5, y, 3, 2, c);               /* asa direita */
    plot(x, y + 4, c);
    plot(x + 7, y + 4, c);
    plot(x + 1, y + 5, c);
    plot(x + 6, y + 5, c);
    plot(x + 3, y + 2, C_AIR);
    plot(x + 4, y + 2, C_AIR);
}

static void draw_big(void)
{
    int x = big_x, y = big_y;
    rect_fast(x + 12, y + 4, 8, 14, C_RED);     /* corpo */
    rect_fast(x, y, 12, 6, C_YELLOW);           /* asa esquerda */
    rect_fast(x + 20, y, 12, 6, C_YELLOW);      /* asa direita */
    rect_fast(x + 2, y + 9, 10, 5, C_GREEN);
    rect_fast(x + 20, y + 9, 10, 5, C_GREEN);
    plot(x + 14, y + 6, C_AIR);                 /* olhos */
    plot(x + 17, y + 6, C_AIR);
    rect_fast(x + 10, y + 1, 2, 4, C_RED);      /* antenas */
    rect_fast(x + 20, y + 1, 2, 4, C_RED);
    if (big_state == 0) {
        /* grade da caixa da gigante: indestrutivel aqui */
        rect_fast(x - 2, y - 2, 36, 1, C_TXT2);
        rect_fast(x - 2, y + 21, 36, 1, C_TXT2);
        rect_fast(x - 2, y - 2, 1, 24, C_TXT2);
        rect_fast(x + 33, y - 2, 1, 24, C_TXT2);
    }
}

static void draw_player(void)
{
    int x = player_x;
    record_rect(x, PLAYER_Y, 14, 12);
    rect_fast(x + 6, PLAYER_Y, 2, 6, C_RED);    /* cano do laser */
    rect_fast(x + 3, PLAYER_Y + 5, 8, 3, C_YELLOW);
    rect_fast(x, PLAYER_Y + 8, 14, 3, C_YELLOW);/* base */
    plot(x + 6, PLAYER_Y + 6, C_AIR);
    plot(x + 7, PLAYER_Y + 6, C_AIR);
}

static void draw_entities(void)
{
    int i, c;
    if (big_state == 1 && prev_big_state == 0 && big_drawn) {
        /* soltou: apaga a grade da caixa uma vez */
        rect_fast(46, 28, 36, 24, C_AIR);
        static_dirty = 1;
        dirty_x1 = 46;
        dirty_x2 = 82;
    } else if (big_state == 1 && big_drawn) {
        /* apaga so a faixa exposta pelo movimento */
        if (big_x > prev_big_x) {
            rect_fast(prev_big_x, prev_big_y, big_x - prev_big_x,
                      20, C_AIR);
            static_dirty = 1;
            dirty_x1 = prev_big_x;
            dirty_x2 = big_x;
        } else if (big_x < prev_big_x) {
            rect_fast(big_x + 32, prev_big_y, prev_big_x - big_x,
                      20, C_AIR);
            static_dirty = 1;
            dirty_x1 = big_x + 32;
            dirty_x2 = prev_big_x + 32;
        }
        if (big_y > prev_big_y)
            rect_fast(prev_big_x, prev_big_y, 32,
                      big_y - prev_big_y, C_AIR);
    }
    if (static_dirty) {
        static_dirty = 0;
        for (c = 0; c < NCOL; c++) {
            if (col_x[c] + 9 >= dirty_x1 && col_x[c] - 1 <= dirty_x2) {
                draw_box_col(c);
                drawn_col[c] = -1;
            }
        }
        if (big_state == 0 && dirty_x2 >= 46 && dirty_x1 <= 82)
            big_drawn = 0;
    }
    if (ground_dirty) {
        ground_dirty = 0;
        draw_ground();
    }
    for (c = 0; c < NCOL; c++) {
        if (drawn_col[c] == column_count[c])
            continue;
        drawn_col[c] = column_count[c];
        rect_fast(col_x[c], 30, 8, 56, C_AIR);
        for (i = 0; i < column_count[c]; i++)
            draw_moth(col_x[c], slot_y(i),
                      (unsigned char)((c & 1) ? C_GREEN : C_YELLOW));
    }
    if (big_state == 1 || !big_drawn) {
        draw_big();
        big_drawn = 1;
        prev_big_x = big_x;
        prev_big_y = big_y;
        prev_big_state = big_state;
    }
    if (entry_active) {
        record_rect(entry_x, entry_y, 8, 7);
        draw_moth(entry_x, entry_y, C_RED);
    }
    for (i = 0; i < NDIV; i++)
        if (diver_active[i]) {
            record_rect(diver_x[i], diver_y[i], 8, 7);
            draw_moth(diver_x[i], diver_y[i], C_RED);
        }
    for (i = 0; i < NBOMB; i++)
        if (bomb_active[i]) {
            record_rect(bomb_x[i], bomb_y[i], 3, 6);
            rect_fast(bomb_x[i] + 1, bomb_y[i], 1, 5, C_RED);
            plot(bomb_x[i], bomb_y[i] + 1, C_YELLOW);
            plot(bomb_x[i] + 2, bomb_y[i] + 1, C_YELLOW);
        }
    for (i = 0; i < NSHOT; i++)
        if (shot_active[i]) {
            record_rect(shot_x[i], shot_y[i], 2, 7);
            rect_fast(shot_x[i], shot_y[i], 2, 6, C_YELLOW);
            plot(shot_x[i], shot_y[i] + 6, C_RED);
            plot(shot_x[i] + 1, shot_y[i] + 6, C_RED);
        }
    if (expl_timer > 0) {
        record_rect(expl_x - 7, expl_y - 7, 15, 15);
        rect_fast(expl_x - 7, expl_y, 15, 2, C_RED);
        rect_fast(expl_x, expl_y - 7, 2, 15, C_RED);
        rect_fast(expl_x - 3, expl_y - 3, 7, 7, C_YELLOW);
    }
    if (invuln_timer <= 0 || (frame_no & 4))
        draw_player();
    else
        record_rect(player_x, PLAYER_Y, 14, 12);
}

/* ---------------- logica ----------------------------------- */
static void start_explosion(int x, int y)
{
    expl_x = x;
    expl_y = y;
    expl_timer = 18;
}

static void clear_moving(void)
{
    int i;
    entry_active = 0;
    for (i = 0; i < NDIV; i++)
        diver_active[i] = 0;
    for (i = 0; i < NBOMB; i++)
        bomb_active[i] = 0;
    for (i = 0; i < NSHOT; i++)
        shot_active[i] = 0;
    expl_timer = 0;
    n_rect = 0;
}

static void reset_stage(void)
{
    int c;
    for (c = 0; c < NCOL; c++)
        column_count[c] = 0;
    clear_moving();
    big_state = 0;
    big_x = 48;
    big_y = 30;
    big_hp = 5;
    big_vx = 1;
    next_col = 0;
    entry_timer = 30;
    bomb_timer = 150;
}

static void release_column(int c)
{
    int i, d;
    columns_released++;
    for (i = 0; i < column_count[c]; i++) {
        for (d = 0; d < NDIV; d++)
            if (!diver_active[d])
                break;
        if (d >= NDIV)
            break;
        diver_active[d] = 1;
        diver_x[d] = col_x[c];
        diver_y[d] = slot_y(i);
    }
    column_count[c] = 0;
    sfx_start(3);
}

static void spawn_entry(void)
{
    int tries;
    for (tries = 0; tries < NCOL; tries++) {
        int c = next_col;
        next_col++;
        if (next_col >= NCOL)
            next_col = 0;
        if (column_count[c] < CAP) {
            entry_active = 1;
            entry_col = c;
            entry_x = (c < 5) ? -8 : 128;
            entry_y = 26;
            return;
        }
    }
}

static void drop_bomb(void)
{
    int i;
    for (i = 0; i < NBOMB; i++)
        if (!bomb_active[i])
            break;
    if (i >= NBOMB)
        return;
    bomb_active[i] = 1;
    bomb_x[i] = big_x + 14 + rnd(4);
    bomb_y[i] = big_y + 20;
    bombs_dropped++;
}

static void kill_small(int pts, int x, int y)
{
    kills_small++;
    kills_total++;
    start_explosion(x + 4, y + 3);
    sfx_start(2);
    add_score(pts);
    if (kills_small >= 200 && big_state == 0) {
        /* 200 pequenas abatidas: a gigante e solta */
        big_state = 1;
        big_hp = 5;
        big_releases++;
        sfx_start(6);
    }
}

static void fire_laser(void)
{
    int i;
    for (i = 0; i < NSHOT; i++)
        if (!shot_active[i])
            break;
    if (i >= NSHOT)
        return;
    shot_active[i] = 1;
    shot_x[i] = player_x + 6;
    shot_y[i] = PLAYER_Y - 7;
    shots_fired++;
    shot_cd = 8;
    sfx_start(1);
}

static int entry_gap(void)
{
    int gap = 78 - skill * 8 - stage * 4;
    if (gap < 20)
        gap = 20;
    return gap;
}

static void update_entry(void)
{
    int tx, ty;
    if (!entry_active) {
        if (entry_timer > 0)
            entry_timer--;
        if (entry_timer <= 0) {
            spawn_entry();
            entry_timer = entry_gap() + rnd(20);
        }
        return;
    }
    tx = col_x[entry_col];
    ty = slot_y(column_count[entry_col]);
    if (entry_x < tx) {
        entry_x += 2;
        if (entry_x > tx)
            entry_x = tx;
    } else if (entry_x > tx) {
        entry_x -= 2;
        if (entry_x < tx)
            entry_x = tx;
    }
    if (entry_y < ty) {
        entry_y++;
        if (entry_y > ty)
            entry_y = ty;
    } else if (entry_y > ty) {
        entry_y--;
        if (entry_y < ty)
            entry_y = ty;
    }
    if (entry_x == tx && entry_y == ty) {
        entry_active = 0;
        column_count[entry_col]++;
        if (column_count[entry_col] >= CAP)
            release_column(entry_col);
    }
}

static void update_divers(void)
{
    int i;
    int extra = 0;
    if (skill >= 4)
        extra = 1;
    if (stage >= 3)
        extra = 1;
    for (i = 0; i < NDIV; i++) {
        if (!diver_active[i])
            continue;
        diver_y[i]++;
        if (extra && (frame_no & 1))
            diver_y[i]++;
        if ((frame_no & 7) == 0) {
            if (diver_x[i] + 4 < player_x + 7)
                diver_x[i]++;
            else if (diver_x[i] + 4 > player_x + 7)
                diver_x[i]--;
        }
        if (diver_y[i] >= GROUND_Y - 7) {
            diver_active[i] = 0;
            ground_hits++;
            start_explosion(diver_x[i] + 4, GROUND_Y - 4);
            sfx_start(3);
        }
    }
}

static void update_big(void)
{
    int gap;
    if (big_state == 1) {
        big_x += big_vx;
        if (skill >= 5 && (frame_no & 1))
            big_x += big_vx;
        if (big_x < 2) {
            big_x = 2;
            big_vx = 1;
        }
        if (big_x > 94) {
            big_x = 94;
            big_vx = -1;
        }
        if ((frame_no & 3) == 0 && big_y < 96)
            big_y++;
    }
    if (bomb_timer > 0)
        bomb_timer--;
    if (bomb_timer <= 0) {
        gap = 170 - skill * 16 - stage * 8;
        if (big_state == 1)
            gap = gap / 2;
        if (gap < 40)
            gap = 40;
        bomb_timer = gap + rnd(50);
        drop_bomb();
    }
}

static void update_bombs(void)
{
    int i;
    for (i = 0; i < NBOMB; i++) {
        if (!bomb_active[i])
            continue;
        bomb_y[i] += 3;
        if (bomb_y[i] >= GROUND_Y - 6) {
            bomb_active[i] = 0;
            ground_hits++;
            start_explosion(bomb_x[i] + 1, GROUND_Y - 4);
            sfx_start(3);
        }
    }
}

/* devolve 1 se a gigante morreu (nova fase) */
static int update_shots(void)
{
    int i, c, d;
    for (i = 0; i < NSHOT; i++) {
        if (!shot_active[i])
            continue;
        shot_y[i] -= 6;   /* acerto varre o rastro (altura 13) */
        if (shot_y[i] < HUD_H + 2) {
            shot_active[i] = 0;
            continue;
        }
        /* mariposa entrando */
        if (entry_active &&
            overlap(shot_x[i], shot_y[i], 2, 13,
                    entry_x, entry_y, 8, 7)) {
            shot_active[i] = 0;
            entry_active = 0;
            kill_small(10, entry_x, entry_y);
            continue;
        }
        /* mergulhadoras */
        for (d = 0; d < NDIV; d++) {
            if (!diver_active[d])
                continue;
            if (overlap(shot_x[i], shot_y[i], 2, 13,
                        diver_x[d], diver_y[d], 8, 7)) {
                shot_active[i] = 0;
                diver_active[d] = 0;
                kill_small(25, diver_x[d], diver_y[d]);
                break;
            }
        }
        if (!shot_active[i])
            continue;
        /* mariposas nas caixas: acerta a mais baixa da coluna */
        for (c = 0; c < NCOL; c++) {
            int n = column_count[c];
            int hit = 0;
            int s;
            if (n <= 0)
                continue;
            for (s = n - 1; s >= 0; s--) {
                if (overlap(shot_x[i], shot_y[i], 2, 13,
                            col_x[c], slot_y(s), 8, 7)) {
                    hit = 1;
                    break;
                }
            }
            if (hit) {
                shot_active[i] = 0;
                column_count[c] = n - 1;
                kill_small(10, col_x[c], slot_y(n - 1));
                break;
            }
        }
        if (!shot_active[i])
            continue;
        /* a gigante */
        if (overlap(shot_x[i], shot_y[i], 2, 13,
                    big_x, big_y, 32, 20)) {
            shot_active[i] = 0;
            big_drawn = 0;
            if (big_state == 0) {
                big_blocked_hits++;     /* indestrutivel na caixa */
                sfx_start(3);
            } else {
                big_hp--;
                start_explosion(shot_x[i], shot_y[i]);
                sfx_start(2);
                add_score(50);
                if (big_hp <= 0) {
                    start_explosion(big_x + 16, big_y + 10);
                    add_score(1000);
                    sfx_start(6);
                    return 1;
                }
            }
        }
    }
    return 0;
}

static int check_player_hit(void)
{
    int i;
    if (invuln_timer > 0)
        return 0;
    for (i = 0; i < NDIV; i++) {
        if (!diver_active[i])
            continue;
        if (overlap(player_x, PLAYER_Y, 14, 12,
                    diver_x[i], diver_y[i], 8, 7))
            return 1;
        /* explosao no chao junto ao canhao tambem mata */
        if (diver_y[i] >= GROUND_Y - 14 &&
            diver_x[i] + 8 > player_x - 4 &&
            diver_x[i] < player_x + 18)
            return 1;
    }
    for (i = 0; i < NBOMB; i++) {
        if (!bomb_active[i])
            continue;
        if (overlap(player_x, PLAYER_Y, 14, 12,
                    bomb_x[i], bomb_y[i], 3, 6))
            return 1;
    }
    if (big_state == 1 &&
        overlap(player_x, PLAYER_Y, 14, 12,
                big_x, big_y, 32, 20))
        return 1;
    return 0;
}

static void play_game(void)
{
    score = 0;
    lives = 3;
    stage = 1;
    kills_small = 0;
    kills_total = 0;
    deaths_count = 0;
    extra_lives = 0;
    next_extra = 5000;
    big_releases = 0;
    big_blocked_hits = 0;
    columns_released = 0;
    ground_hits = 0;
    shots_fired = 0;
    bombs_dropped = 0;
    rng_state = (int)ticks | 1;
    game_state = 1;
    player_x = 57;
    shot_cd = 0;
    invuln_timer = 60;
    reset_stage();
    draw_scene();
    draw_entities();

    while (lives > 0) {
        int input, dt, step, died = 0, stage_done = 0;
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
            if (input & MOVE_LEFT)
                player_x -= 2;
            if (input & MOVE_RIGHT)
                player_x += 2;
            if (player_x < 0)
                player_x = 0;
            if (player_x > 114)
                player_x = 114;
            if (shot_cd > 0)
                shot_cd--;
            if ((input & MOVE_FIRE) && shot_cd <= 0)
                fire_laser();
            update_entry();
            update_divers();
            update_big();
            update_bombs();
            if (update_shots()) {
                stage_done = 1;
                break;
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
        draw_entities();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();

        if (stage_done) {
            int f;
            for (f = 0; f < 30; f++) {
                erase_entities();
                if (expl_timer > 0)
                    expl_timer--;
                draw_entities();
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            stage++;
            kills_small = 0;
            player_x = 57;
            invuln_timer = 60;
            reset_stage();
            draw_scene();
            continue;
        }
        if (died) {
            int f;
            lives--;
            deaths_count++;
            start_explosion(player_x + 7, PLAYER_Y + 6);
            sfx_start(5);
            for (f = 0; f < 22; f++) {
                erase_entities();
                if (expl_timer > 0)
                    expl_timer--;
                draw_entities();
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            if (lives <= 0)
                break;
            /* caixas e abates ficam; so o movimento limpa */
            clear_moving();
            entry_timer = 60;
            bomb_timer = 180;
            player_x = 57;
            invuln_timer = 90;
            draw_scene();
            continue;
        }
    }
    game_state = 2;
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title(void)
{
    int c;
    game_state = 0;
    score = 0;
    lives = 3;
    stage = 1;
    kills_small = 0;
    invuln_timer = 0;
    player_x = 57;
    reset_stage();
    for (c = 0; c < NCOL; c++)
        column_count[c] = 2 + (c % 3);
    entry_active = 1;
    entry_x = 16;
    entry_y = 96;
    entry_col = 2;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
    sg_text_el(2, 0, "ALIEN", C_YELLOW, 2);
    sg_text_el(2, 11, "DROPOUT", C_YELLOW, 2);
    draw_boxes();
    draw_ground();
    draw_entities();
    n_rect = 0;
    sg_text_el_c(2, 41, "O P MOVE M ATIRA", C_GREEN);
#else
    draw_scene();
    draw_entities();
    n_rect = 0;
    rect_fast(4, 92, 120, 40, C_GREEN);
    rect_fast(6, 94, 116, 36, C_HUD);
    draw_text_c(98, "ALIEN DROPOUT", C_RED, 2);
    draw_text_c(96, "ALIEN DROPOUT", C_NUM, 2);
    draw_text_c(114, "DR MARCELO COELHO SILVA", C_TXT, 1);
    rect_fast(0, 138, 128, 36, C_AIR);
    draw_text_c(140, "O ESQUERDA P DIREITA", C_TXT, 1);
    draw_text_c(149, "M OU ESPACO: LASER", C_TXT, 1);
    draw_text_c(158, "200 ABATES SOLTAM A GIGANTE", C_NUM, 1);
#endif
    column_count[0] = 0;
}

static void draw_skill(void)
{
#ifdef SG6
    sg_text_el(20, 36, "NIVEL", C_GREEN, 1);
    sg_num_el(44, 36, skill, 1, C_YELLOW);
#else
    rect_fast(4, 176, 52, 9, C_AIR);
    draw_text(6, 178, "NIVEL", C_TXT, 1);
    draw_num(30, 178, skill, 1, C_NUM);
    draw_text(38, 178, "O P", C_TXT, 1);
#endif
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    draw_title();
    draw_skill();
    for (;;) {
        input = read_input();
        if ((input & MOVE_LEFT) && !(prev & MOVE_LEFT)) {
            if (skill > 1)
                skill--;
            draw_skill();
        }
        if ((input & MOVE_RIGHT) && !(prev & MOVE_RIGHT)) {
            if (skill < 6)
                skill++;
            draw_skill();
        }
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
            rect_fast(8, 166, 112, 9, C_AIR);
            if ((frame_no >> 4) & 1)
                draw_text_c(167, "M TECLADO - FOGO JOYSTICK",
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
    sg_num_el(36, 30, kills_total, 3, C_YELLOW);
    sg_text_el(8, 35, "FASE", C_GREEN, 1);
    sg_num_el(36, 35, stage, 2, C_YELLOW);
    sg_text_el(8, 42, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(12, 48, 104, 92, C_GREEN);
    rect_fast(14, 50, 100, 88, C_HUD);
    draw_text_c(58, "FIM DE JOGO", C_RED, 2);
    draw_text_c(56, "FIM DE JOGO", C_NUM, 2);
    draw_text(24, 78, "PONTOS", C_TXT, 1);
    draw_num(56, 78, score, 5, C_NUM);
    draw_text(24, 88, "ABATES", C_TXT, 1);
    draw_num(56, 88, kills_total, 3, C_NUM);
    draw_text(24, 98, "FASE", C_TXT, 1);
    draw_num(56, 98, stage, 2, C_NUM);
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
    skill = 3;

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
