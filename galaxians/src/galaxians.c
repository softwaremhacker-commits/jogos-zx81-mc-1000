/*
 * GALAXIANS MC-1000 - conversao para o CCE MC-1000
 * ------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do Galaxians (arcade da
 * Namco; no Sinclair ZX81, a versao da Artic Computing):
 * formacao de 35 alienigenas que balanca no topo, mergulhos
 * individuais e em esquadrilha (nave-capitania com escoltas)
 * atirando, nave do jogador embaixo com UM tiro por vez,
 * bandeiras de fase, vidas e placar, dificuldade crescente.
 * Nenhuma ROM foi baixada e nenhum codigo, grafico ou som
 * original foi copiado; desenhos e sons sao originais, feitos
 * para o hardware do MC-1000 a partir de descricoes publicas
 * das regras.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor reaproveitado dos portes anteriores do conjunto
 * (Freeway/Demon Attack MC-1000, provados no MAME4droid):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de
 *    variaveis 0x0100-0x01FF reinicializada na partida,
 *    placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da ROM
 *    NAO encadeada; tick proprio de 368 Hz.
 *  - Duas versoes do mesmo fonte (-DVIDEO_RG6=0/1), mesma
 *    logica e mesmas coordenadas logicas 128x192:
 *    COLORIDA em CG6 (128x192, 4 cores, porta 0x80 = 0x98,
 *    CSS=0 verde/amarelo/azul/vermelho; sem preto nem roxo no
 *    CG6, o ceu e azul, a fileira roxa vira verde e a azul
 *    vira vermelha de nucleo amarelo) e FIEL MONOCROMATICA
 *    em RG6 (256x192, branco sobre preto, porta 0x80 = 0x9E,
 *    CSS=1), como no ZX81: cada pixel logico vira 2 pixels
 *    RG6 e as fileiras se distinguem so pelo desenho.
 *  - Desenho incremental: a formacao so e redesenhada quando
 *    o balanco muda de pixel ou alguem sai/morre nela;
 *    mergulhadores, nave, tiro e bombas sao apagados e
 *    redesenhados so nas suas caixas. Nada de apagar a tela.
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura.
 *    Joystick 1 em paralelo a linha Y1 (esquerda=Y,
 *    direita=1, fogo=9; Q e o baixo do joystick). Quem
 *    comeca escolhe o modo: fogo = joystick; M/espaco =
 *    teclado (O/P lados, M/espaco atira).
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#ifndef VIDEO_RG6
#define VIDEO_RG6 0
#endif
#if VIDEO_RG6
#define VIDEO_PORT 0x9E         /* RG6, CSS=1 branco/preto */
#define BG_BYTE    0x00
#else
#define VIDEO_PORT 0x98         /* CG6, CSS=0 verde/amarelo/azul/vermelho */
#define BG_BYTE    0xAA
#endif

#define COL_GREEN   0
#define COL_YELLOW  1
#define COL_BLUE    2
#define COL_RED     3

#define HUD_H       14
#define MAX_ALIENS  35
#define MAX_BOMBS   6
#define ALIEN_W     8
#define ALIEN_H     6
#define FLAG_W      12
#define FLAG_H      7
#define PLAYER_W    12
#define PLAYER_H    8
#define PLAYER_Y    168
#define FORM_TOP    18
#define FORM_BOT    63

#if VIDEO_RG6
/* RG6: coordenadas logicas 128x192, cada pixel logico = 2 px
 * RG6 (256x192); cor COL_BLUE = preto, qualquer outra = branco */
static void plot(int x, int y, unsigned char c)
{
    unsigned char *p;
    unsigned char m;
    if (x < 0 || x >= 128 || y < 0 || y >= 192)
        return;
    p = (unsigned char *)(0x8000 + y * 32 + (x >> 2));
    m = (unsigned char)(3 << (6 - (x & 3) * 2));
    if (c == COL_BLUE)
        *p &= (unsigned char)~m;
    else
        *p |= m;
}

static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
    int bx0, bx1, b, r;
    unsigned char m0, m1;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
    bx0 = x >> 2;
    bx1 = (x + w - 1) >> 2;
    m0 = (unsigned char)(0xFF >> ((x & 3) * 2));
    m1 = (unsigned char)(0xFF << (6 - ((x + w - 1) & 3) * 2));
    for (r = 0; r < h; r++) {
        unsigned char *p = (unsigned char *)
            (0x8000 + (y + r) * 32 + bx0);
        for (b = bx0; b <= bx1; b++, p++) {
            unsigned char m = 0xFF;
            if (b == bx0) m &= m0;
            if (b == bx1) m &= m1;
            if (c == COL_BLUE)
                *p &= (unsigned char)~m;
            else
                *p |= m;
        }
    }
}
#else
static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);

/* plot/rect/rect_fast em assembly, reaproveitados do Freeway v2 */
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
plot_x: dw 0
plot_y: dw 0
plot_c: db 0

rect_set_pat:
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


/* ---------------- fonte 3x5 original ---------------- */
struct glyph { char ch; unsigned char rows[5]; };
static const struct glyph font[] = {
    {' ', {0,0,0,0,0}},
    {'0', {7,5,5,5,7}}, {'1', {2,6,2,2,7}}, {'2', {7,1,7,4,7}},
    {'3', {7,1,3,1,7}}, {'4', {5,5,7,1,1}}, {'5', {7,4,7,1,7}},
    {'6', {7,4,7,5,7}}, {'7', {7,1,2,2,2}}, {'8', {7,5,7,5,7}},
    {'9', {7,5,7,1,7}},
    {'A', {2,5,7,5,5}}, {'B', {6,5,6,5,6}}, {'X', {5,5,2,5,5}}, {'Z', {7,1,2,4,7}}, {'C', {3,4,4,4,3}},
    {'D', {6,5,5,5,6}}, {'E', {7,4,6,4,7}}, {'F', {7,4,6,4,4}},
    {'G', {3,4,5,5,3}}, {'H', {5,5,7,5,5}}, {'I', {7,2,2,2,7}}, {'J', {3,1,1,5,2}},
    {'K', {5,5,6,5,5}}, {'L', {4,4,4,4,7}},
    {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}}, {'O', {2,5,5,5,2}},
    {'P', {6,5,6,4,4}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'U', {5,5,5,5,7}},
    {'V', {5,5,5,5,2}}, 
    {'Y', {5,5,2,2,2}}, 
    {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}},
    {0, {0,0,0,0,0}}
};

static void draw_text(int x, int y, const char *s, unsigned char c,
                      int scale)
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

static void draw_num(int x, int y, unsigned int value, int digits,
                     unsigned char c)
{
    char buf[7];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c, 1);
}

#if !VIDEO_RG6
/* variantes pre-compostas com o fundo azul:
 * v0 = x multiplo de 4, v2 = x deslocado de 2 px; desenho
 * vira copia direta de bytes na VRAM (a faixa da formacao
 * nao tem estrelas, e azul puro atras dos alienigenas) */
static const unsigned char spr_flagship_v0[] = {0xAA,0x55,0xAA,0xA9,0xFF,0x6A,0xA5,0xD7,0x5A,0x96,0x55,0x96,0x5A,0x7D,0xA5,0x6A,0x55,0xA9,0xAA,0x69,0xAA};
static const unsigned char spr_flagship_v2[] = {0xAA,0xA5,0x5A,0xAA,0xAA,0x9F,0xF6,0xAA,0xAA,0x5D,0x75,0xAA,0xA9,0x65,0x59,0x6A,0xA5,0xA7,0xDA,0x5A,0xA6,0xA5,0x5A,0x9A,0xAA,0xA6,0x9A,0xAA};
static const unsigned char spr_red_v0[] = {0xEB,0xEB,0xFB,0xEF,0xBF,0xFE,0xFD,0x7F,0xBB,0xEE,0xEA,0xAB};
static const unsigned char spr_red_v2[] = {0xAE,0xBE,0xBA,0xAF,0xBE,0xFA,0xAB,0xFF,0xEA,0xAF,0xD7,0xFA,0xAB,0xBE,0xEA,0xAE,0xAA,0xBA};
static const unsigned char spr_green_v0[] = {0x8A,0xA2,0x08,0x20,0x80,0x02,0x03,0xC0,0xA0,0x0A,0x8A,0xA2};
static const unsigned char spr_green_v2[] = {0xA8,0xAA,0x2A,0xA0,0x82,0x0A,0xA8,0x00,0x2A,0xA0,0x3C,0x0A,0xAA,0x00,0xAA,0xA8,0xAA,0x2A};
static const unsigned char spr_crimson_v0[] = {0xEA,0xAB,0xBF,0xFE,0xF7,0xDF,0xBF,0xFE,0xEE,0xBB,0xAB,0xEA};
static const unsigned char spr_crimson_v2[] = {0xAE,0xAA,0xBA,0xAB,0xFF,0xEA,0xAF,0x7D,0xFA,0xAB,0xFF,0xEA,0xAE,0xEB,0xBA,0xAA,0xBE,0xAA};
static const unsigned char spr_yellow_v0[] = {0x69,0x69,0x95,0x56,0x5D,0x75,0x95,0x56,0x66,0x99,0xA9,0x6A};
static const unsigned char spr_yellow_v2[] = {0xA6,0x96,0x9A,0xA9,0x55,0x6A,0xA5,0xD7,0x5A,0xA9,0x55,0x6A,0xA6,0x69,0x9A,0xAA,0x96,0xAA};
static const unsigned char spr_player_v0[] = {0xAA,0x96,0xAA,0xAA,0x96,0xAA,0xAA,0x7D,0xAA,0xAA,0x7D,0xAA,0xA9,0x55,0x6A,0xA5,0xD7,0x5A,0x95,0x55,0x56,0x5A,0x55,0xA5};
static const unsigned char spr_player_v2[] = {0xAA,0xA9,0x6A,0xAA,0xAA,0xA9,0x6A,0xAA,0xAA,0xA7,0xDA,0xAA,0xAA,0xA7,0xDA,0xAA,0xAA,0x95,0x56,0xAA,0xAA,0x5D,0x75,0xAA,0xA9,0x55,0x55,0x6A,0xA5,0xA5,0x5A,0x5A};
#endif
#if VIDEO_RG6
static const unsigned char spr_flagship_rg6[] = {0x00,0xFF,0x00,0x03,0xFF,0xC0,0x0F,0xFF,0xF0,0x3C,0xFF,0x3C,0xF0,0xFF,0x0F,0xC0,0xFF,0x03,0x00,0xC3,0x00};
static const unsigned char spr_red_rg6[] = {0xC3,0xC3,0xF3,0xCF,0x3F,0xFC,0xFF,0xFF,0x33,0xCC,0xC0,0x03};
static const unsigned char spr_green_rg6[] = {0x30,0x0C,0xF3,0xCF,0x3F,0xFC,0xFF,0xFF,0x0F,0xF0,0x30,0x0C};
static const unsigned char spr_crimson_rg6[] = {0xC0,0x03,0x3F,0xFC,0xFF,0xFF,0x3F,0xFC,0xCC,0x33,0x03,0xC0};
static const unsigned char spr_yellow_rg6[] = {0xC3,0xC3,0x3F,0xFC,0xFF,0xFF,0x3F,0xFC,0xCC,0x33,0x03,0xC0};
static const unsigned char spr_player_rg6[] = {0x00,0x3C,0x00,0x00,0x3C,0x00,0x00,0xFF,0x00,0x00,0xFF,0x00,0x03,0xFF,0xC0,0x0F,0xFF,0xF0,0x3F,0xFF,0xFC,0xF0,0xFF,0x0F};
#endif

/* ---------------- som (AY-3-8910), efeitos originais ----------
 * Canal A: tons. Ruido no canal C: explosoes. Mixer 0x5C: IOA
 * saida (bit6=1), IOB entrada (bit7=0), tom A ligado, tons B/C
 * desligados, ruido so no C. A varredura da matriz reescreve
 * este mesmo valor no reg7. */
static unsigned char sfx_frames;
static unsigned char sfx_kind; /*1 tiro 2 mergulho 3 explosao 4 morte
                        5 vida extra 6 fase 7 capitania*/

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
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

static void sound_off(void)
{
    ay_tone(0, 0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

static const unsigned char sfx_len[8] = {0,7,12,20,44,48,36,16};
static const int sfx_base[8] = {0,180,108,500,574,255,191,284};
static const signed char sfx_step[8] = {0,-22,16,0,-11,4,4,-9};

static void sfx_start(int kind)
{
    /* explosao/morte nao sao cortadas pelo tiro */
    if (sfx_frames > 0 && (sfx_kind == 3 || sfx_kind == 4) &&
        kind == 1)
        return;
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
        if (sfx_kind == 3 || sfx_kind == 4 || sfx_kind == 7)
            ay_noise(8, sfx_kind == 3 ? 13 : 8);
        else if (sfx_kind == 2)
            ay_noise(10, 6);
    }
}


/* ---------------- estado exposto (smoke le pelo .map) -------- */
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int player_x;
unsigned int score;
int lives;
int fase;
int aliens_alive;
int kills;
int shots_fired;
int dives_count;
int squadron_count;
int dive_timer;
int flag_timer;
int form_off;                   /* balanco da formacao, px pares */
/* posicoes em ponto fixo 1/16 px, para o smoke posicionar */
int alien_x[MAX_ALIENS], alien_y[MAX_ALIENS];
unsigned char alien_state[MAX_ALIENS]; /*0 morto 1 formacao
    2 mergulha 3 volta 4 explode 5 espera p/ mergulhar*/
int shot_x, shot_y;
unsigned char shot_on;
int bomb_x[MAX_BOMBS], bomb_y[MAX_BOMBS];
unsigned char bomb_on[MAX_BOMBS];

static unsigned int hi_score;
static unsigned int rng_state;
static unsigned char frame_no;
static unsigned char invuln;
static unsigned char drawn_fase;
static unsigned char banner_frames;
static int next_extra;
static unsigned char alien_type[MAX_ALIENS]; /*0 capitania
    1 escolta vermelha 2 verde 3 vermelha 4 amarela*/
static unsigned char alien_base_x[MAX_ALIENS];
static const unsigned char row_y_tab[5] = {19, 29, 38, 47, 56};
static signed char alien_vx[MAX_ALIENS], alien_vy[MAX_ALIENS];
static unsigned char alien_timer[MAX_ALIENS]; /* bomba/espera */
static unsigned char alien_dive_t[MAX_ALIENS];
static signed char bomb_vx[MAX_BOMBS], bomb_vy[MAX_BOMBS];
static signed char form_dir;
static unsigned char form_tick;
static unsigned char form_dirty;
static int form_drawn_off;
static unsigned char flag_escorts; /* escoltas que mergulharam
                                      com a capitania */
static int star_off[48];
static const int row_off_tab[5] = {19*32,29*32,38*32,47*32,56*32};
static int synced_off;
static unsigned char recount_needed;
#if VIDEO_RG6
static const unsigned char *spr_tab[6] = {
    spr_flagship_rg6, spr_red_rg6, spr_green_rg6,
    spr_crimson_rg6, spr_yellow_rg6, spr_player_rg6
};
#else
static const unsigned char *spr_vtab[12] = {
    spr_flagship_v0, spr_flagship_v2, spr_red_v0, spr_red_v2,
    spr_green_v0, spr_green_v2, spr_crimson_v0, spr_crimson_v2,
    spr_yellow_v0, spr_yellow_v2, spr_player_v0, spr_player_v2
};
#endif
/* ajuste do byte do slot por (base_x&2, balanco) */
static const signed char slot_adj[2][7] = {
    {-2, -1, -1, 0, 0, 1, 1},
    {-1, -1, 0, 0, 1, 1, 2}
};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void draw_sprite_v(int x, int y, int tp)
{
    int r, stride, h;
    const unsigned char *p;
    unsigned char *dst;
    h = tp == 0 ? 7 : tp == 5 ? 8 : 6;
#if VIDEO_RG6
    stride = (tp == 0 || tp == 5) ? 3 : 2;
    p = spr_tab[tp];
#else
    stride = (tp == 0 || tp == 5 ? 3 : 2) + ((x & 2) ? 1 : 0);
    p = spr_vtab[(tp << 1) + ((x & 2) ? 1 : 0)];
#endif
    dst = (unsigned char *)(0x8000 + y * 32 + (x >> 2));
    for (r = 0; r < h; r++) {
        dst[0] = p[0];
        dst[1] = p[1];
        if (stride > 2)
            dst[2] = p[2];
        if (stride > 3)
            dst[3] = p[3];
        dst += 32;
        p += stride;
    }
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10 > 255 ? 255 : score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 10 > 255 ? 255 : hi_score / 10);
}

static int hud_score;
static unsigned char hud_lives, hud_fase;

static void draw_hud(int force)
{
    int i;
    if (force) {
        rect_fast(0, 0, 128, HUD_H, COL_BLUE);
        rect_fast(0, HUD_H - 1, 128, 1, COL_GREEN);
        draw_text(2, 2, "PONTOS", COL_GREEN, 1);
        draw_text(66, 2, "FASE", COL_GREEN, 1);
        draw_text(98, 2, "VIDAS", COL_GREEN, 1);
        hud_score = -1;
        hud_lives = hud_fase = 255;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(28, 2, 24, 5, COL_BLUE);
        draw_num(28, 2, score, 6, COL_YELLOW);
        mirror_score();
    }
    if ((unsigned char)fase != hud_fase) {
        hud_fase = (unsigned char)fase;
        rect_fast(84, 2, 8, 5, COL_BLUE);
        draw_num(84, 2, (unsigned int)fase, 2, COL_YELLOW);
    }
    if ((unsigned char)lives != hud_lives) {
        hud_lives = (unsigned char)lives;
        rect_fast(98, 8, 28, 5, COL_BLUE);
        for (i = 0; i < lives - 1 && i < 5; i++) {
            rect_fast(98 + i * 6, 8, 4, 2, COL_YELLOW);
            rect_fast(98 + i * 6, 10, 4, 2, COL_RED);
        }
    }
}

static void add_score(int points)
{
    score += (unsigned int)points;
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {
        next_extra += 7000;
        if (lives < 6) {
            lives++;
            sfx_start(5);               /* vida extra */
        }
    }
}

/* pontos: formacao / mergulhando (regra classica) */
static int alien_points(int i)
{
    int diving = alien_state[i] == 2 || alien_state[i] == 3;
    if (alien_type[i] == 0) {
        if (!diving) return 60;
        if (flag_escorts >= 2) return 300;
        if (flag_escorts == 1) return 200;
        return 150;
    }
    if (alien_type[i] == 1) return diving ? 120 : 60;
    if (alien_type[i] == 2) return diving ? 100 : 50;
    if (alien_type[i] == 3) return diving ? 80 : 40;
    return diving ? 60 : 30;
}

static int count_alive(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_ALIENS; i++)
        if (alien_state[i] >= 1 && alien_state[i] <= 3)
            n++;
        else if (alien_state[i] == 5)
            n++;
    aliens_alive = n;
    return n;
}

static void init_stars(void)
{
    unsigned int s = 24680U;
    int i;
    for (i = 0; i < 48; i++) {
        int x;
        s = s * 25173U + 13849U;
        x = (s >> 8) & 127;
        s = s * 25173U + 13849U;
        /* x&3 guardado nos bits altos do offset */
        star_off[i] = (64 + ((s >> 8) % 118)) * 32 + (x >> 2) +
                      ((x & 3) << 13);
    }
}

static void draw_scene(void)
{
    int i, nflags;
    /* ceu azul: padrao 0xAA = quatro pixels da cor 2 */
    memset((void *)(0x8000 + HUD_H * 32), BG_BYTE, (192 - HUD_H) * 32);
    for (i = 0; i < 48; i++) {
        int sx = (star_off[i] >> 13) & 3;
        unsigned char *vram = (unsigned char *)
            (0x8000 + (star_off[i] & 0x1FFF));
        unsigned char m = (unsigned char)(3 << (6 - sx * 2));
#if VIDEO_RG6
        *vram |= m;
#else
        *vram = (unsigned char)((*vram & ~m) |
            ((i % 3 == 0 ? COL_RED : i % 3 == 1 ? COL_YELLOW
                                                 : COL_GREEN)
             << (6 - sx * 2)));
#endif
    }
    /* bandeiras de fase no rodape, uma por fase (max. 12) */
    nflags = fase > 12 ? 12 : fase;
    for (i = 0; i < nflags; i++) {
        int x = 2 + i * 10;
        rect_fast(x, 185, 1, 6, COL_GREEN);
        rect_fast(x + 1, 185, 4, 3,
                  (i & 1) ? COL_YELLOW : COL_RED);
    }
    form_dirty = 1;
    form_drawn_off = 999;
}

static void setup_phase(void)
{
    static const unsigned char row_count[5] = {1, 6, 8, 10, 10};
    static const unsigned char row_y[5] = {19, 29, 38, 47, 56};
    int i, row, col, idx = 0;
    drawn_fase = (unsigned char)fase;
    for (row = 0; row < 5; row++) {
        int start_x = row == 0 ? 58
                      : 64 - (row_count[row] * 12 - 4) / 2;
        for (col = 0; col < row_count[row]; col++, idx++) {
            alien_type[idx] = (unsigned char)row;
            alien_base_x[idx] = (unsigned char)(start_x + col * 12);
            alien_state[idx] = 1;
            alien_x[idx] = alien_base_x[idx] << 4;
            alien_y[idx] = row_y[row] << 4;
            alien_vx[idx] = alien_vy[idx] = 0;
            alien_timer[idx] = 0;
            alien_dive_t[idx] = 0;
        }
    }
    for (i = 0; i < MAX_BOMBS; i++)
        bomb_on[i] = 0;
    shot_on = 0;
    form_off = 0;
    form_dir = 1;
    form_tick = 0;
    flag_escorts = 0;
    synced_off = 999;
    recount_needed = 0;
    dive_timer = 100;                   /* primeiro mergulho */
    flag_timer = 750;                   /* primeira esquadrilha */
    count_alive();
}

/* ---------- desenho incremental ---------- */
static void erase_formation(void)
{
    /* so as faixas das 5 fileiras, nao a banda inteira */
    memset((void *)(0x8000 + 19 * 32), BG_BYTE, 7 * 32);
    memset((void *)(0x8000 + 29 * 32), BG_BYTE, 6 * 32);
    memset((void *)(0x8000 + 38 * 32), BG_BYTE, 6 * 32);
    memset((void *)(0x8000 + 47 * 32), BG_BYTE, 6 * 32);
    memset((void *)(0x8000 + 56 * 32), BG_BYTE, 6 * 32);
}

static void draw_formation(void)
{
    int i, r;
    unsigned char *statep = alien_state;
    unsigned char *typep = alien_type;
    unsigned char *basep = alien_base_x;
    for (i = 0; i < MAX_ALIENS; i++) {
        unsigned char st = *statep++;
        unsigned char tp = *typep++;
        unsigned char bx = *basep++;
        if (st == 1 || st == 5) {
            int stride;
            const unsigned char *p;
            unsigned char *dst = (unsigned char *)(0x8000 +
                row_off_tab[tp] + (bx >> 2) +
                slot_adj[(bx & 2) ? 1 : 0][(form_off + 6) >> 1]);
#if VIDEO_RG6
            stride = tp == 0 ? 3 : 2;
            p = spr_tab[tp];
#else
            stride = (tp == 0 ? 3 : 2) +
                     (((bx + form_off) & 2) ? 1 : 0);
            p = spr_vtab[(tp << 1) +
                         (((bx + form_off) & 2) ? 1 : 0)];
#endif
            for (r = 0; r < (tp == 0 ? 7 : 6); r++) {
                dst[0] = p[0];
                dst[1] = p[1];
                if (stride > 2)
                    dst[2] = p[2];
                if (stride > 3)
                    dst[3] = p[3];
                dst += 32;
                p += stride;
            }
        } else if (st == 4 && (alien_y[i] >> 4) <= FORM_BOT) {
            int x = (alien_x[i] >> 4) & ~1;
            int y = alien_y[i] >> 4;
            int rr = 7 - alien_timer[i] / 2;
            if (rr < 1) rr = 1;
            rect_fast(x + 4 - rr, y + 2, rr * 2, 2, COL_YELLOW);
            rect_fast(x + 3, y + 2 - rr / 4, 2, rr / 2 + 1, COL_RED);
        }
    }
    form_drawn_off = form_off;
    form_dirty = 0;
}

static void erase_movers(void)
{
    int i;
    for (i = 0; i < MAX_ALIENS; i++)
        if (alien_state[i] == 2 || alien_state[i] == 3 ||
            (alien_state[i] == 4 && (alien_y[i] >> 4) > FORM_BOT))
        {
            rect_fast(((alien_x[i] >> 4) & ~1) - 2,
                      alien_y[i] >> 4, (alien_type[i] == 0 ? 12 : 8) + 4,
                      (alien_type[i] == 0 ? 7 : 6) + 1, COL_BLUE);
            if ((alien_y[i] >> 4) <= FORM_BOT)
                form_dirty = 1;
        }
    if (shot_on) {
        rect_fast(shot_x >> 4, shot_y >> 4, 2, 7, COL_BLUE);
        if ((shot_y >> 4) <= FORM_BOT)
            form_dirty = 1;     /* tiro apagou pixel da formacao */
    }
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i])
            rect_fast(bomb_x[i] >> 4, bomb_y[i] >> 4, 2, 5,
                      COL_BLUE);
    rect_fast(player_x - 2, PLAYER_Y, PLAYER_W + 4, PLAYER_H,
              COL_BLUE);
}

static void draw_movers(void)
{
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        if (alien_state[i] == 2 || alien_state[i] == 3)
            draw_sprite_v((alien_x[i] >> 4) & ~1, alien_y[i] >> 4,
                          alien_type[i]);
        else if (alien_state[i] == 4 &&
                 (alien_y[i] >> 4) > FORM_BOT) {
            int x = (alien_x[i] >> 4) & ~1;
            int y = alien_y[i] >> 4;
            int r = 7 - alien_timer[i] / 2;
            if (r < 1) r = 1;
            rect_fast(x + 4 - r, y + 2, r * 2, 2, COL_YELLOW);
            rect_fast(x + 3, y + 2 - r / 4, 2, r / 2 + 1, COL_RED);
        }
    }
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i]) {
            rect_fast(bomb_x[i] >> 4, bomb_y[i] >> 4, 2, 5,
                      COL_RED);
            rect_fast(bomb_x[i] >> 4, (bomb_y[i] >> 4) + 2, 2, 1,
                      COL_YELLOW);
        }
    if (shot_on) {
        rect_fast(shot_x >> 4, shot_y >> 4, 2, 7, COL_YELLOW);
        rect_fast(shot_x >> 4, shot_y >> 4, 2, 2, COL_RED);
    }
    if (!(invuln > 0 && ((frame_no >> 2) & 1)))
        draw_sprite_v(player_x, PLAYER_Y, 5);
}

static void update_stars(void)
{
    int i;
    int *offp = star_off;
    for (i = 0; i < 48; i++, offp++) {
        unsigned char *vram;
        unsigned char m;
        int sx, off;
        if (((frame_no + i) & 3) != 0)
            continue;                   /* um quarto por quadro */
        sx = (*offp >> 13) & 3;
        off = *offp & 0x1FFF;
        m = (unsigned char)(3 << (6 - sx * 2));
        vram = (unsigned char *)(0x8000 + off);
#if VIDEO_RG6
        *vram &= (unsigned char)~m;
#else
        *vram = (unsigned char)((*vram & ~m) |
                                (COL_BLUE << (6 - sx * 2)));
#endif
        off += 32;
        if (off >= 183 * 32)
            off -= 119 * 32;
        *offp = off + (sx << 13);
        vram = (unsigned char *)(0x8000 + off);
#if VIDEO_RG6
        *vram |= m;
#else
        *vram = (unsigned char)((*vram & ~m) |
            ((i % 3 == 0 ? COL_RED : i % 3 == 1 ? COL_YELLOW
                                                 : COL_GREEN)
             << (6 - sx * 2)));
#endif
    }
}

/* ---------- regras ---------- */
static void start_dive(int i)
{
    alien_state[i] = 2;
    alien_x[i] = (alien_base_x[i] + form_off) << 4;
    alien_y[i] = row_y_tab[alien_type[i]] << 4;
    alien_dive_t[i] = 0;
    /* sai em arco para o lado mais perto da borda do seu slot */
    alien_vx[i] = alien_base_x[i] < 64 ? -26 : 26;
    alien_vy[i] = -10;
    alien_timer[i] = (unsigned char)(36 + (rng() & 63));
    dives_count++;
    form_dirty = 1;
    sfx_start(2);                       /* assobio do mergulho */
}

static void schedule_dive(void)
{
    int i, tries, max_divers;
    max_divers = 2 + fase;
    if (max_divers > 5) max_divers = 5;
    {
        int divers = 0;
        for (i = 0; i < MAX_ALIENS; i++)
            if (alien_state[i] == 2 || alien_state[i] == 3)
                divers++;
        if (divers >= max_divers)
            return;
    }
    for (tries = 0; tries < 12; tries++) {
        i = 1 + (int)(rng() % (MAX_ALIENS - 1));
        if (alien_state[i] == 1) {
            start_dive(i);
            return;
        }
    }
    /* sem sorteio: primeiro vivo fora da capitania */
    for (i = 1; i < MAX_ALIENS; i++)
        if (alien_state[i] == 1) {
            start_dive(i);
            return;
        }
}

static void schedule_squadron(void)
{
    int i, escorts = 0;
    if (alien_state[0] != 1)
        return;                         /* capitania ja foi */
    /* escoltas vermelhas (indices 1..6) vivas na formacao,
       as duas mais centrais primeiro */
    {
        static const unsigned char order[6] = {3, 4, 2, 5, 1, 6};
        int k;
        for (k = 0; k < 6 && escorts < 2; k++) {
            i = order[k];
            if (alien_state[i] == 1) {
                alien_state[i] = 5;     /* espera e segue */
                alien_timer[i] = (unsigned char)(14 + escorts * 14);
                escorts++;
            }
        }
    }
    flag_escorts = (unsigned char)escorts;
    squadron_count++;
    start_dive(0);
}

static void alien_shoot(int i)
{
    int b, max_bombs;
    max_bombs = 2 + fase;
    if (max_bombs > MAX_BOMBS) max_bombs = MAX_BOMBS;
    for (b = 0; b < MAX_BOMBS; b++)
        if (!bomb_on[b]) {
            int cx = (alien_x[i] >> 4) + (alien_type[i] == 0 ? 6 : 4);
            int active = 0, k;
            for (k = 0; k < MAX_BOMBS; k++)
                if (bomb_on[k]) active++;
            if (active >= max_bombs)
                return;
            bomb_on[b] = 1;
            bomb_x[b] = cx << 4;
            bomb_y[b] = ((alien_y[i] >> 4) + (alien_type[i] == 0 ? 7 : 6)) << 4;
            bomb_vy[b] = (signed char)(30 + fase * 3);
            if (bomb_vy[b] > 54) bomb_vy[b] = 54;
            bomb_vx[b] = (signed char)
                (player_x + 6 > cx ? 4 : -4);
            return;
        }
}

static void kill_alien(int i)
{
    kills++;
    add_score(alien_points(i));
    if (alien_state[i] == 1 || alien_state[i] == 5) {
        alien_x[i] = (alien_base_x[i] + form_off) << 4;
        alien_y[i] = row_y_tab[alien_type[i]] << 4;
        form_dirty = 1;
    }
    alien_state[i] = 4;                 /* explode */
    recount_needed = 1;
    alien_timer[i] = 12;
    sfx_start(3);
}

/* devolve 1 se a nave foi atingida neste passo */
static int update_step(int input)
{
    int i, b, hit = 0;
    int dive_speed = 26 + fase * 2;
    if (dive_speed > 44) dive_speed = 44;

    /* nave do jogador */
    if (input & MOVE_LEFT)
        player_x -= 2;
    if (input & MOVE_RIGHT)
        player_x += 2;
    if (player_x < 2) player_x = 2;     /* x par */
    if (player_x > 114) player_x = 114;
    if ((input & MOVE_FIRE) && !shot_on) {
        /* UM tiro por vez, regra classica */
        shot_on = 1;
        shot_x = (player_x + 5) << 4;
        shot_y = (PLAYER_Y - 7) << 4;
        shots_fired++;
        sfx_start(1);
    }
    if (shot_on) {
        shot_y -= 80;                   /* 5 px/passo */
        if (shot_y < (HUD_H << 4))
            shot_on = 0;
    }

    /* balanco da formacao: -6..+6 px, mais rapido a cada fase */
    form_tick++;
    if (form_tick >= (fase >= 4 ? 3 : 5)) {
        form_tick = 0;
        form_off += form_dir * 2;
        if (form_off >= 6) { form_off = 6; form_dir = -1; }
        if (form_off <= -6) { form_off = -6; form_dir = 1; }
    }

    /* agenda de mergulhos e da esquadrilha */
    if (--dive_timer <= 0) {
        int interval = 150 - fase * 15;
        if (interval < 50) interval = 50;
        dive_timer = interval + (int)(rng() & 63);
        schedule_dive();
    }
    if (--flag_timer <= 0) {
        flag_timer = 750;
        schedule_squadron();
    }

    if (form_off != synced_off) {
        synced_off = form_off;
        for (i = 0; i < MAX_ALIENS; i++)
            if (alien_state[i] == 1 || alien_state[i] == 5) {
                alien_x[i] = (alien_base_x[i] + form_off) << 4;
                alien_y[i] = row_y_tab[alien_type[i]] << 4;
            }
    }

    /* alienigenas */
    for (i = 0; i < MAX_ALIENS; i++) {
        int x, y;
        if (alien_state[i] == 0)
            continue;
        if (alien_state[i] == 4) {      /* explosao */
            if (--alien_timer[i] <= 0) {
                alien_state[i] = 0;
                if ((alien_y[i] >> 4) <= FORM_BOT)
                    form_dirty = 1;
            } else if ((alien_y[i] >> 4) <= FORM_BOT) {
                form_dirty = 1;         /* cruz abre na formacao */
            }
            continue;
        }
        if (alien_state[i] == 1)        /* na formacao */
            continue;
        if (alien_state[i] == 5) {      /* escolta aguardando */
            if (--alien_timer[i] <= 0)
                start_dive(i);
            continue;
        }
        if (alien_state[i] == 2) {      /* mergulhando */
            alien_dive_t[i]++;
            if (alien_dive_t[i] < 14) {
                /* arco de saida: sobe um pouco e curva */
                alien_vy[i] += 4;
                alien_x[i] += alien_vx[i];
                alien_y[i] += alien_vy[i];
            } else {
                int cx = (alien_x[i] >> 4) + (alien_type[i] == 0 ? 6 : 4);
                int want = player_x + 6 > cx ? 22 : -22;
                if (alien_vx[i] < want) alien_vx[i] += 3;
                if (alien_vx[i] > want) alien_vx[i] -= 3;
                alien_x[i] += alien_vx[i];
                alien_y[i] += dive_speed;
            }
            x = alien_x[i] >> 4;
            if (x < 0) { alien_x[i] = 0; alien_vx[i] = 18; }
            if (x > 128 - (alien_type[i] == 0 ? 12 : 8)) {
                alien_x[i] = (128 - (alien_type[i] == 0 ? 12 : 8)) << 4;
                alien_vx[i] = -18;
            }
            y = alien_y[i] >> 4;
            if (y < HUD_H + 1)
                alien_y[i] = (HUD_H + 1) << 4;
            /* atira durante o mergulho */
            if (y > 66 && y < 150 && --alien_timer[i] <= 0) {
                alien_timer[i] = (unsigned char)(44 + (rng() & 63));
                alien_shoot(i);
            }
            if (y > 184) {              /* saiu embaixo: volta */
                alien_y[i] = (HUD_H + 2) << 4;
                alien_state[i] = 3;
            }
        } else {                        /* voltando ao slot */
            int tx = alien_base_x[i] + form_off;
            int ty = row_y_tab[alien_type[i]];
            x = alien_x[i] >> 4;
            y = alien_y[i] >> 4;
            if (x < tx) alien_x[i] += 20;
            if (x > tx) alien_x[i] -= 20;
            if (y < ty) alien_y[i] += 20;
            if (y > ty) alien_y[i] -= 20;
            if (x >= tx - 2 && x <= tx + 2 &&
                y >= ty - 2 && y <= ty + 2) {
                alien_state[i] = 1;
                alien_x[i] = tx << 4;
                alien_y[i] = ty << 4;
                form_dirty = 1;
            }
        }
        /* colisao com a nave */
        x = alien_x[i] >> 4;
        y = alien_y[i] >> 4;
        if (invuln <= 0 &&
            y + (alien_type[i] == 0 ? 7 : 6) > PLAYER_Y + 2 &&
            y < PLAYER_Y + PLAYER_H &&
            x + (alien_type[i] == 0 ? 12 : 8) - 2 > player_x &&
            x + 2 < player_x + PLAYER_W)
            hit = 1;
    }

    /* bombas */
    for (b = 0; b < MAX_BOMBS; b++)
        if (bomb_on[b]) {
            bomb_y[b] += bomb_vy[b];
            bomb_x[b] += bomb_vx[b];
            if ((bomb_x[b] >> 4) < 0 || (bomb_x[b] >> 4) > 126 ||
                (bomb_y[b] >> 4) > 182)
                bomb_on[b] = 0;
            else if (invuln <= 0 &&
                     (bomb_x[b] >> 4) + 1 > player_x &&
                     (bomb_x[b] >> 4) < player_x + PLAYER_W &&
                     (bomb_y[b] >> 4) + 5 > PLAYER_Y &&
                     (bomb_y[b] >> 4) < PLAYER_Y + PLAYER_H) {
                bomb_on[b] = 0;
                hit = 1;
            }
        }

    /* tiro x alienigenas */
    if (shot_on) {
        int sx = shot_x >> 4, sy = shot_y >> 4;
        for (i = 0; i < MAX_ALIENS; i++) {
            int ax, ay;
            if (alien_state[i] == 0 || alien_state[i] == 4)
                continue;
            ax = alien_x[i] >> 4;
            ay = alien_y[i] >> 4;
            if (sx + 1 > ax &&
                sx < ax + (alien_type[i] == 0 ? 12 : 8) &&
                sy < ay + (alien_type[i] == 0 ? 7 : 6) &&
                sy + 7 > ay) {
                shot_on = 0;
                kill_alien(i);
                break;
            }
        }
    }
    if (recount_needed) {
        recount_needed = 0;
        count_alive();
    }
    return hit;
}

static void death_animation(void)
{
    int i;
    sfx_start(4);
    for (i = 0; i < 24; i++) {
        int r = i < 8 ? i + 1 : 16 - i / 2;
        int cx = player_x + 6, cy = PLAYER_Y + 4;
        erase_movers();
        if (form_dirty || form_off != form_drawn_off) {
            erase_formation();
            draw_formation();
        }
        draw_movers();
        rect_fast(player_x, PLAYER_Y, PLAYER_W, PLAYER_H, COL_BLUE);
        rect_fast(cx - r, cy - 1, r * 2, 2, COL_YELLOW);
        rect_fast(cx - 1, cy - r / 2, 2, r, COL_RED);
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static int play_game(void)
{
    unsigned int last_ticks = ticks;

    score = 0;
    lives = 3;
    fase = 1;
    kills = 0;
    shots_fired = 0;
    dives_count = 0;
    squadron_count = 0;
    next_extra = 7000;
    player_x = 58;
    invuln = 0;
    rng_state = (unsigned int)(ticks * 977U + 12345U);
    setup_phase();
    draw_scene();
    draw_hud(1);
    banner_frames = 24;

    while (lives > 0) {
        int input, dt, step, hit = 0;
        unsigned int now = ticks;
        dt = (int)((now - last_ticks) / 12U);
        if (dt < 1) dt = 1;
        if (dt > 5) {
            dt = 5;             /* quadro lento: compensa ate 5 */
            last_ticks = now;   /* atraso grande: nao acumula */
        } else {
            last_ticks += (unsigned int)dt * 12U;
        }
        frame_no++;

        if (fase != drawn_fase) {       /* transicao/poke externo */
            setup_phase();
            draw_scene();
            draw_hud(1);
            banner_frames = 24;
        }
        input = read_input();
        erase_movers();
        update_stars();

        if (banner_frames > 0) {
            banner_frames--;
            if (form_dirty || form_off != form_drawn_off) {
                erase_formation();
                draw_formation();
            }
            draw_movers();
            if (banner_frames == 23) {
                draw_text(38, 84, "FASE", COL_YELLOW, 2);
                draw_num(74, 87, (unsigned int)fase, 2, COL_YELLOW);
            }
            if (banner_frames == 0)
                rect_fast(24, 80, 80, 16, COL_BLUE);
            sfx_tick(dt);
            frame_wait();
            continue;
        }

        for (step = 0; step < dt && !hit; step++) {
            hit = update_step(input);
            if (invuln > 0)
                invuln--;
        }

        if (hit) {
            int i;
            lives--;
            draw_movers();
            draw_hud(0);
            death_animation();
            if (lives <= 0)
                return 0;
            /* renasce: bombas e tiro somem, mergulhadores
               voltam aos slots, invencibilidade breve */
            for (i = 0; i < MAX_BOMBS; i++)
                bomb_on[i] = 0;
            shot_on = 0;
            for (i = 0; i < MAX_ALIENS; i++)
                if (alien_state[i] == 2 || alien_state[i] == 3 ||
                    alien_state[i] == 5)
                    alien_state[i] = 1;
            form_dirty = 1;
            player_x = 58;
            invuln = 90;
            draw_scene();
            draw_hud(1);
            last_ticks = ticks;
            continue;
        }

        /* fim da fase: formacao toda abatida */
        if (aliens_alive == 0) {
            int i, exploding = 0;
            for (i = 0; i < MAX_ALIENS; i++)
                if (alien_state[i] == 4)
                    exploding = 1;
            if (!exploding) {
                fase++;
                sfx_start(6);
                setup_phase();
                draw_scene();
                draw_hud(1);
                banner_frames = 24;
                continue;
            }
        }

        if (form_dirty || form_off != form_drawn_off) {
            erase_formation();
            draw_formation();
        }
        draw_movers();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
    return 0;
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_title(void)
{
    int i;
    fase = 1;
    score = 0;
    lives = 3;
    player_x = 58;
    invuln = 0;
    setup_phase();
    for (i = 0; i < MAX_ALIENS; i++)
        alien_state[i] = 0;
    aliens_alive = 0;
    draw_scene();
    rect_fast(0, 0, 128, HUD_H, COL_BLUE);
    draw_text_c(22, "GALAXIANS", COL_RED, 2);
    draw_text_c(20, "GALAXIANS", COL_YELLOW, 2);
    draw_text_c(34, "MC-1000", COL_GREEN, 2);
    /* vitrine: capitania e uma fileira de cada tipo */
    draw_sprite_v(58, 52, 0);
    draw_sprite_v(20, 66, 1);
    draw_sprite_v(44, 66, 2);
    draw_sprite_v(76, 66, 3);
    draw_sprite_v(100, 66, 4);
    draw_sprite_v(player_x, PLAYER_Y, 5);
    draw_text_c(84, "O P MOVE  M ATIRA", COL_GREEN, 1);
    draw_text_c(94, "UM TIRO POR VEZ", COL_GREEN, 1);
    draw_text_c(116, "MARCELO COELHO SILVA", COL_YELLOW, 1);
    draw_text_c(124, "OAB-ES 28266", COL_YELLOW, 1);
    if (hi_score > 0) {
        draw_text(30, 136, "RECORDE", COL_GREEN, 1);
        draw_num(62, 136, hi_score, 6, COL_YELLOW);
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
        frame_wait();
        frame_no++;
        update_stars();
        if ((frame_no & 15) == 0) {
            rect_fast(8, 146, 112, 7, COL_BLUE);
            if ((frame_no >> 4) & 1)
                draw_text_c(147, "M TECLADO - FOGO JOYSTICK",
                            COL_YELLOW, 1);
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 2;
    erase_movers();
    rect_fast(14, 52, 100, 84, COL_GREEN);
    rect_fast(16, 54, 96, 80, COL_BLUE);
    draw_text_c(64, "FIM DE JOGO", COL_RED, 2);
    draw_text_c(62, "FIM DE JOGO", COL_YELLOW, 2);
    draw_text(30, 86, "PONTOS", COL_GREEN, 1);
    draw_num(58, 86, score, 6, COL_YELLOW);
    draw_text(30, 96, "ABATES", COL_GREEN, 1);
    draw_num(58, 96, (unsigned int)kills, 3, COL_YELLOW);
    draw_text(30, 106, "RECORDE", COL_GREEN, 1);
    draw_num(62, 106, hi_score, 6, COL_YELLOW);
    draw_text_c(120, "FOGO VOLTA", COL_GREEN, 1);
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
    int i;
    hi_score = 0;
    init_stars();
    (void)i;
    __asm__("\tdi\n");
    gaming_mode_init();
    z80_outp(0x80, VIDEO_PORT);     /* MC6847 CG6 ou RG6 */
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
