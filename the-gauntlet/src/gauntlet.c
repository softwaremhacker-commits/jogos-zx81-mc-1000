/*
 * THE GAUNTLET MC-1000 - conversao
 * --------------------------------
 * TROCA DECLARADA: Teenage Mutant Hero
 * Turtles nao teve edicao ZX81 (ZX Spectrum
 * 48K/128K, Image Works, 1990, e outros);
 * entrou THE GAUNTLET (Colourmatic, ZX81
 * 16K, 1982; PSS, 1984), Scramble em seis
 * fases. Detalhe no comentario abaixo.
 * Preparado por Marcelo Coelho Silva.
 */
#include <stdint.h>
#include <string.h>
#include <arch/z80.h>
#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16


/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_PANEL   4
#define C_SKY     4
#define C_GND     0
#define C_MTN     2
#define C_SUN     1
#define C_CLOUD   1
#define C_TREE    0
#define C_TRAIL   1
#define C_WAG     3
#define C_CANVAS  1
#define C_OX      1
#define C_DEER    3
#define C_SEL     3
#define C_PLAYER  1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_PANEL   1
#define C_SKY     1
#define C_GND     0
#define C_MTN     0
#define C_SUN     0
#define C_CLOUD   0
#define C_TREE    0
#define C_TRAIL   0
#define C_WAG     0
#define C_CANVAS  0
#define C_OX      0
#define C_DEER    0
#define C_SEL     0
#define C_PLAYER  0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_PANEL   2
#define C_SKY     2
#define C_GND     0
#define C_MTN     3
#define C_SUN     1
#define C_CLOUD   1
#define C_TREE    0
#define C_TRAIL   1
#define C_WAG     3
#define C_CANVAS  1
#define C_OX      1
#define C_DEER    3
#define C_SEL     3
#define C_PLAYER  1
#define BG_BYTE   0xAA
#endif


#ifndef SG6
static void rect_raw(int x, int y, int w, int h, unsigned char c);
#asm
_rect_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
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
    ld a,(ix+6)
    ld (rect_h),a
    ld a,(ix+8)
    or a
    jp z,rect_done
    ld b,a
    ld a,(ix+12)
    ld c,a
    add a,b
    dec a
    ld (rect_x2),a
    ld a,c
    srl a
    srl a
    ld (rect_bx0),a
    ld a,(rect_x2)
    srl a
    srl a
    ld (rect_bx1),a
    ld a,c
    and 3
    add a,a
    ld b,a
    ld a,$FF
rect_m0lp:
    dec b
    jp m,rect_m0ok
    srl a
    jr rect_m0lp
rect_m0ok:
    ld (rect_m0),a
    ld a,(rect_x2)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,$FF
rect_m1lp:
    dec b
    jp m,rect_m1ok
    sla a
    jr rect_m1lp
rect_m1ok:
    ld (rect_m1),a
    ld l,(ix+10)
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(rect_bx0)
    ld e,a
    ld d,0
    add hl,de
rect_row:
    push hl
    ld a,(rect_bx1)
    ld b,a
    ld a,(rect_bx0)
    cp b
    jr z,rect_single
    ld a,(rect_m0)
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(rect_pat)
    and c
    or b
    ld (hl),a
    inc hl
    ld a,(rect_bx1)
    ld b,a
    ld a,(rect_bx0)
    inc a
    cp b
    jr z,rect_last
    ld c,a
    ld a,b
    sub c
    ld b,a
    ld a,(rect_pat)
rect_mid:
    ld (hl),a
    inc hl
    djnz rect_mid
rect_last:
    ld a,(rect_m1)
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(rect_pat)
    and c
    or b
    ld (hl),a
    jr rect_next
rect_single:
    ld a,(rect_m0)
    ld b,a
    ld a,(rect_m1)
    and b
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(rect_pat)
    and c
    or b
    ld (hl),a
rect_next:
    pop hl
    ld de,32
    add hl,de
    ld a,(rect_h)
    dec a
    ld (rect_h),a
    jr nz,rect_row
rect_done:
    pop ix
    ret
rect_pat: db 0
rect_h: db 0
rect_x2: db 0
rect_bx0: db 0
rect_bx1: db 0
rect_m0: db 0
rect_m1: db 0
#endasm

static void rect(int x, int y, int w, int h, unsigned char c)
{
    if (w <= 0 || h <= 0 || x < 0 || y < 0 || x >= 128 || y >= 192)
        return;
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
#ifdef MONO
    rect_raw(x, y, w, h, c ? 3 : 0);
#else
    rect_raw(x, y, w, h, c);
#endif
}

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
#endasm
#ifdef MONO
#asm
    ld      (hl), 0xFF
    ldir
#endasm
#else
#asm
    ld      (hl), 0xAA
    ldir
#endasm
#endif
}
#else /* SG6 */
static unsigned char *sg_target;
static void sg_plot_el(int ex, int ey, unsigned char c);
static const unsigned int sg_row_off[48] = {
    0,0,0,32,32,32,64,64,64,96,96,96,128,128,128,160,160,160,
    192,192,192,224,224,224,256,256,256,288,288,288,320,320,320,
    352,352,352,384,384,384,416,416,416,448,448,448,480,480,480
};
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
#asm
_sg_plot_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+9)
    or a
    jr nz,sgpe_ret
    ld a,(ix+8)
    cp 64
    jr nc,sgpe_ret
    ld b,a
    ld a,(ix+7)
    or a
    jr nz,sgpe_ret
    ld a,(ix+6)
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
    add hl,de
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
    ld b,(hl)
    pop hl
    ld a,(ix+4)
    cp 4
    jr nc,sgpe_clear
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

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c)
{
    int i, j;
    for (j = 0; j < eh; j++)
        for (i = 0; i < ew; i++)
            sg_plot_el(ex + i, ey + j, c);
}

/* retangulo em coordenadas logicas 128x192 */
static void rect(int x, int y, int w, int h, unsigned char c)
{
    int ew = w >> 1, eh = h >> 2;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
}

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0
    ldir
#endasm
}
#endif

static int slen(const char *s)
{
    int n = 0;
    while (s[n])
        n++;
    return n;
}

static void scopy(char *dst, const char *src)
{
    while ((*dst++ = *src++) != 0)
        ;
}

static void scat(char *dst, const char *src)
{
    scopy(dst + slen(dst), src);
}

static void num_to_str(char *dst, int value)
{
    char tmp[8];
    int i = 0, j = 0;
    if (value < 0) {
        dst[j++] = '-';
        value = -value;
    }
    if (value == 0)
        tmp[i++] = '0';
    while (value > 0) {
        tmp[i++] = (char)('0' + value % 10);
        value /= 10;
    }
    while (i > 0)
        dst[j++] = tmp[--i];
    dst[j] = 0;
}

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

#ifndef SG6
static const unsigned char font[44][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {0,2,0,2,0},
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,2,1,2,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/>";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}
#endif

/* texto em coordenadas nativas: pixels (CG6/RG6, scale 1 ou 2)
 * ou elementos (SG6, glifo 3x5, avanco 4). Linhas de ate 15
 * caracteres cabem nas tres versoes. */
#ifndef SG6
/* pixel direto na VRAM em assembly (o rect por pixel, e
 * depois o plot em C com shifts variaveis, deixavam a
 * folha lenta demais: segundos por redesenho) */
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)         ; x
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a              ; shift = 6-2*(x&3)
    ld a,(ix+4)         ; c
    and 3
    ld c,a
    ld a,3
    inc b
    dec b
    jr z,plot_noshift
plot_shift:
    sla c
    sla a
    djnz plot_shift
plot_noshift:
    cpl
    ld b,a              ; mascara invertida
    ld l,(ix+6)         ; y
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(ix+8)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    and b
    or c
    ld (hl),a
    pop ix
    ret
#endasm

#endif


#ifndef SG6
static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    const unsigned char *g;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    if (scale > 1)
                        rect(x + col * scale, y + r * scale,
                             scale, scale, c);
                    else
                        plot_raw(x + col, y + r, c);
#endif
                }
#ifdef SG6
        x += 4;
#else
        x += 4 * scale;
#endif
    }
}
#endif

/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de evento:
 * linha r pelo latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco) / 01234567 /
 * 89:;,-./ */
#define AY_MIXER 0x5C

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
int input_down_held;
extern int bomb_held_g;
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;

static void poll_input(void)
{
    int r, c;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (c = 0; c < 6 && !ev_char; c++)
        for (r = 0; r < 8; r++)
            if ((rows_now[r] & (1 << c))
                && !(rows_prev[r] & (1 << c))) {
                if (c < 4)
                    ev_char = '@' + c * 8 + r;
                else if (c == 4)
                    ev_char = '0' + r;
                else if (r < 2)
                    ev_char = '8' + r;
                break;
            }
    for (r = 0; r < 8; r++)
        rows_prev[r] = rows_now[r];
}

static void input_reset(void)
{
    int r;
    for (r = 0; r < 8; r++) {
        rows_now[r] = 0;
        rows_prev[r] = 0;
    }
    ev_char = 0;
}

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    bomb_held_g = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe */
        if (y1 & 0x04) {                      /* Q = baixo joy1 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq */
        if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir */
        if (input_fire_joy) {
            input |= MOVE_FIRE;   /* fogo: busca/canhoes */
        }
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = busca/canhoes */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = fogo */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFB) & 0x01)           /* B = torpedo */
            bomb_held_g = 1;
        if (scan_line(0xBF) & 0x02)           /* N = torpedo */
            bomb_held_g = 1;
    }
    return input;
}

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
        if (++guard > 40000U) {
            next_frame = ticks;
            break;
        }
    }
}

/* ---------------- som pelo AY-3-8910 --------------------------- */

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
}

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(0, period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0, 0);
}

static void sfx(int kind)
{
    if (kind == 0) {
        beep(192, 10, 2);
        beep(128, 10, 3);
    } else if (kind == 3) {
        beep(256, 10, 4);
        beep(160, 10, 4);
        beep(96, 10, 10);
    } else {
        ay_noise(12, 8);
        beep(510, 9, 8);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

#ifdef SG6
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = 0;
        if (*s >= 'A' && *s <= 'Z') g = mini[*s - 'A'];
        if (*s >= '0' && *s <= '9') g = mini[26 + *s - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif

#ifndef SG6
static void draw_small_centered(int y, const char *s)
{
    int x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
}
#endif
static void txt2(int y, int ysg, const char *s)
{
#ifdef SG6
    char buf[16];
    int i;
    for (i = 0; i < 15 && s[i]; i++)
        buf[i] = s[i];
    buf[i] = 0;
    mini_centered(ysg, buf);
    (void)y;
#else
    draw_small_centered(y, s);
    (void)ysg;
#endif
}
static void scat_num(char *buf, const char *pre, int v)
{
    char num[10];
    scat(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
}
static void tone_short(int period)
{
    ay_tone(0, period, 9);
    extern int sound_timer_g;
    sound_timer_g = 3;
}
int sound_timer_g;
int fire_prev_g;
int bomb_held_g;



/* ---------------- o programa ---------------------------
 * THE GAUNTLET (ZX81 16K, Colourmatic Computing,
 * 1982; reeditado pela PSS em 1984).
 * TROCA DECLARADA: o jogo pedido era Teenage
 * Mutant Hero Turtles, mas nao se confirmou
 * edicao ZX81 dele nas descricoes publicas: a
 * edicao Sinclair e ZX Spectrum 48K/128K
 * (Image Works, 1990), ao lado de Amiga, CPC,
 * C64, ST, MSX e outros, sem ZX81. No lugar
 * entrou THE GAUNTLET, classico ZX81
 * confirmado: versao de Scramble em que se
 * fazem bombardeios sucessivos sobre territorio
 * inimigo montanhoso, com canhoes e foguetes no
 * solo atirando sem parar; bombas e laser para
 * se defender; destruir depositos de
 * combustivel para reabastecer; seis fases
 * completam o jogo (aberto, cavernas com
 * alienigenas, meteoros, canal estreito e
 * fases finais mais duras); comeca-se com tres
 * naves e ganha-se outra a cada 6.000 pontos;
 * movimento diagonal, para frente, tras, cima
 * e baixo. Nao havia pasta the-gauntlet entre
 * os 220 jogos ja convertidos (sequencias
 * 01-55) nem entre os outros da sequencia 56
 * no momento da reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 56 antes de codar - a pasta
 * the-gauntlet foi reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo ou
 * desenho original foi copiado. Valores
 * numericos (pontos por alvo, combustivel,
 * ritmos) e o perfil do terreno sao
 * adaptacoes declaradas; seis fases, tres
 * naves e nave extra a cada 6.000 sao do
 * original descrito.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 56 do conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz direta pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental, quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1). Tres
 * versoes: CG6 colorida 128x192/4 cores
 * ($80=$98), fiel RG6/HGR mono 256x192 ($80=$9E)
 * e blocos SG6 64x48 ($80=$60, letras de bloco;
 * A/S global, sem mistura texto+blocos; EMU1000
 * nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80
 * miscompila).
 */
#define NBUL 3
#define NBOMB 2
#define NALIEN 4
#define NMISS 4
#define NTARG 5
#define ARENA_Y0 30
#define ARENA_Y1 168

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int start_level, paused, frame_no, won;
int score, lives, level, fuel, stage, dist, world;
int next_extra, extras;
int px, py, invuln;
int shots, bombs_dropped, hits, kills, refuels, deaths;
int aliens_spawned, missiles_launched, targets_down;
int bul_x[NBUL], bul_y[NBUL];
unsigned char bul_on[NBUL];
int bomb_x[NBOMB], bomb_y[NBOMB];
unsigned char bomb_vy[NBOMB], bomb_on[NBOMB];
int alien_x[NALIEN], alien_y[NALIEN];
unsigned char alien_on[NALIEN];
int miss_x[NMISS], miss_y[NMISS];
unsigned char miss_on[NMISS];
int targ_x[NTARG];
unsigned char targ_type[NTARG], targ_on[NTARG];
/* tipo alvo: 0 combustivel 1 deposito misseis 2 instalacao */
static int prev_input, prev_bomb;
static int spawn_t, alien_t, miss_t, targ_cycle, scroll_t;
static int last_hud, last_stage;
static char msg[16];
static unsigned int rng_state;
static const char *stage_names[6] = {
    "ABERTO", "CAVERNA", "METEORO",
    "CANAL", "BASE", "FINAL"
};
static const unsigned char gnd_pat[16] = {
    14,18,24,32,38,32,24,18,22,30,38,30,22,16,12,16
};
static const unsigned char cav_pat[16] = {
    10,14,18,22,18,14,10,12,16,20,16,12,10,12,14,10
};
static const unsigned char ceil_pat[16] = {
    12,18,24,28,24,18,12,16,22,28,22,16,12,14,18,12
};

static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}
static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 100);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)lives;
}
static int narrow(void)
{
    return stage == 3 || stage == 5;
}
static int meteor_phase(void)
{
    return stage == 2 || stage == 5;
}
static int ground_top(int x)
{
    int c = ((world + x) >> 3) & 15;
    if (narrow())
        return ARENA_Y1 - 30 - cav_pat[c];
    if (stage != 0)
        return ARENA_Y1 - cav_pat[c];
    return ARENA_Y1 - gnd_pat[c];
}
static int ceil_bot(int x)
{
    int c;
    if (stage == 0)
        return ARENA_Y0;
    c = ((world + x + 64) >> 3) & 15;
    if (narrow())
        return ARENA_Y0 + 30 + ceil_pat[c];
    return ARENA_Y0 + ceil_pat[c];
}
static int targ_y(int i)
{
    return ground_top(targ_x[i] + 5) - 10;
}

/* ---------------- desenho -------------------------------------- */
static int hud_sig(void)
{
    return score + lives * 3 + fuel * 5 + level * 7
        + stage * 11;
}
static void draw_hud(void)
{
    char buf[32];
#ifdef SG6
    memset((void *)0x8000, 0, 96);
#else
    rect(0, 0, 128, 28, C_PANEL);
#endif
    buf[0] = 0;
    scat(buf, "PTS ");
    scat_num(buf, "", score);
    scat(buf, " VID ");
    scat_num(buf, "", lives);
    txt2(2, 0, buf);
    buf[0] = 0;
    scat(buf, "COMB ");
    scat_num(buf, "", fuel);
    scat(buf, " FASE ");
    scat_num(buf, "", level);
    txt2(14, 4, buf);
    last_hud = hud_sig();
}
static void clear_bottom(void)
{
#ifdef SG6
    memset((void *)0x81C0, 0, 64);
    rect(0, 168, 128, 2, C_TXT);
#else
    rect(0, 172, 128, 20, C_PANEL);
    rect(0, 172, 128, 2, C_TXT);
#endif
}
static void draw_panel(void)
{
    clear_bottom();
    if (paused)
        txt2(178, 44, "PAUSA");
    else if (msg[0])
        txt2(178, 44, msg);
    else
        txt2(178, 44, "M LASER B BOMBA");
    rect(8, 186, 112, 4, C_MTN);
    if (fuel > 0)
        rect(8, 186, fuel * 112 / 100, 4, C_GND);
}
static void draw_terrain(void)
{
    int x, gt, cb;
#ifdef SG6
    /* terreno SG6 por bytes diretos: redesenhar elemento
     * a elemento a cada rolagem era lento demais */
    {
        int bx, r, sub, ey, gt_el, cb_el;
        unsigned char bits, colr;
        for (bx = 0; bx < 32; bx++) {
            gt_el = ground_top(bx * 4 + 2) >> 2;
            cb_el = ceil_bot(bx * 4 + 2) >> 2;
            for (r = 2; r < 14; r++) {
                bits = 0;
                colr = C_GND;
                for (sub = 0; sub < 3; sub++) {
                    ey = r * 3 + sub;
                    if (ey >= gt_el) {
                        bits |= (unsigned char)(0x30 >> (sub * 2));
                        colr = C_GND;
                    } else if (stage != 0 && ey < cb_el) {
                        bits |= (unsigned char)(0x30 >> (sub * 2));
                        colr = C_MTN;
                    }
                }
                ((unsigned char *)0x8000)[r * 32 + bx] =
                    bits ? (unsigned char)((colr << 6) | bits) : 0;
            }
        }
    }
    if (stage == 0)
        rect(104, 34, 12, 12, C_SUN);
    return;
#else
    rect(0, 28, 128, 144, C_SKY);
#endif
    if (stage == 0) {
        rect(104, 34, 12, 12, C_SUN);
    }
    for (x = 0; x < 128; x += 8) {
        gt = ground_top(x + 4);
        rect(x, gt, 8, ARENA_Y1 - gt, C_GND);
        rect(x, gt, 8, 2, C_MTN);
        if (stage != 0) {
            cb = ceil_bot(x + 4);
            rect(x, ARENA_Y0, 8, cb - ARENA_Y0, C_MTN);
            rect(x, cb - 2, 8, 2, C_GND);
        }
    }
}
static void draw_ship(int erase, int x, int y)
{
    if (erase) {
        rect(x - 2, y - 2, 18, 12, C_SKY);
        return;
    }
    if (invuln > 0 && (frame_no & 4) && game_state == 2)
        return;
    rect(x, y + 4, 13, 3, C_PLAYER);
    rect(x + 13, y + 5, 3, 1, C_SEL);
    rect(x + 4, y + 1, 5, 3, C_SEL);
    rect(x, y + 1, 3, 3, C_PLAYER);
    rect(x, y + 7, 3, 3, C_PLAYER);
}
static void draw_alien(int i, int erase, int x, int y)
{
    (void)i;
    if (erase) {
        rect(x - 1, y - 1, 13, 11, C_SKY);
        return;
    }
    if (meteor_phase()) {
        rect(x + 3, y, 5, 3, C_MTN);
        rect(x, y + 3, 11, 4, C_MTN);
        rect(x + 3, y + 7, 5, 2, C_TXT);
        return;
    }
    rect(x + 2, y, 7, 3, C_SEL);
    rect(x, y + 3, 11, 3, C_SEL);
    rect(x + 2, y + 6, 2, 3, C_TXT);
    rect(x + 7, y + 6, 2, 3, C_TXT);
}
static void draw_miss(int erase, int x, int y)
{
    if (erase) {
        rect(x - 2, y - 2, 8, 14, C_SKY);
        return;
    }
    rect(x + 1, y + 2, 3, 8, C_TXT);
    rect(x + 1, y, 3, 2, C_SEL);
    rect(x - 1, y + 8, 7, 3, C_SEL);
}
static void draw_targ(int i, int erase, int x)
{
    int y = ground_top(x + 5) - 10;
    if (erase) {
        rect(x - 1, y - 1, 13, 12, C_SKY);
        return;
    }
    if (targ_type[i] == 0) {
        rect(x + 1, y + 2, 9, 8, C_TXT);
        rect(x + 4, y + 4, 3, 4, C_SEL);
    } else if (targ_type[i] == 1) {
        rect(x, y + 6, 11, 4, C_SEL);
        rect(x + 2, y, 3, 6, C_TXT);
        rect(x + 6, y + 2, 3, 4, C_TXT);
    } else {
        rect(x, y + 3, 11, 7, C_MTN);
        rect(x + 4, y, 3, 3, C_TXT);
    }
}
static void draw_bul(int erase, int x, int y)
{
    rect(x, y, 6, 2, erase ? C_SKY : C_TXT);
}
static void draw_bomb(int erase, int x, int y)
{
    if (erase) {
        rect(x - 1, y - 1, 7, 8, C_SKY);
        return;
    }
    rect(x + 1, y, 3, 5, C_SEL);
    rect(x, y, 5, 2, C_TXT);
}
static void draw_all(void)
{
    int i;
    draw_terrain();
    draw_hud();
    for (i = 0; i < NTARG; i++)
        if (targ_on[i])
            draw_targ(i, 0, targ_x[i]);
    for (i = 0; i < NALIEN; i++)
        if (alien_on[i])
            draw_alien(i, 0, alien_x[i], alien_y[i]);
    for (i = 0; i < NMISS; i++)
        if (miss_on[i])
            draw_miss(0, miss_x[i], miss_y[i]);
    for (i = 0; i < NBUL; i++)
        if (bul_on[i])
            draw_bul(0, bul_x[i], bul_y[i]);
    for (i = 0; i < NBOMB; i++)
        if (bomb_on[i])
            draw_bomb(0, bomb_x[i], bomb_y[i]);
    draw_ship(0, px, py);
    draw_panel();
}
static void draw_head(const char *a, const char *b)
{
#ifdef SG6
    memset((void *)0x8000, 0, 96);
    mini_centered(0, a);
    mini_centered(4, b);
#else
    rect(0, 0, 128, 28, C_PANEL);
    draw_text_xy((128 - slen(a) * 8) / 2, 2, a, C_TXT, 2);
    draw_text_xy((128 - slen(b) * 8) / 2, 14, b, C_TXT, 2);
#endif
}
static void draw_title(void)
{
    char buf[32];
    clear_screen();
    draw_terrain();
    draw_head("GAUNTLET", "6 FASES");
    targ_on[0] = 1; targ_type[0] = 0; targ_x[0] = 84;
    targ_on[1] = 1; targ_type[1] = 1; targ_x[1] = 104;
    draw_targ(0, 0, 84);
    draw_targ(1, 0, 104);
    draw_alien(0, 0, 92, 52);
    draw_miss(0, 70, 96);
    draw_ship(0, px, py);
    draw_bul(0, px + 18, py + 4);
    draw_bomb(0, px + 12, py + 16);
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NV ");
    scat_num(buf, "", start_level);
    scat(buf, " D M FOGO H");
    txt2(178, 44, buf);
}
static const char *help_lines[3] = {
    "5 8 7 6 VOA", "M LASER B BOMBA",
    "6 FASES VENCE"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    txt2(6, 0, "AJUDA");
    for (i = 0; i < 3; i++)
        txt2(56 + i * 20, 10 + i * 6, help_lines[i]);
    txt2(168, 41, "M FOGO VOLTA");
}
static void draw_over(void)
{
    char buf[32];
    clear_screen();
    draw_terrain();
    draw_head(won ? "VITORIA" : "FIM", "GAUNTLET");
    draw_ship(0, px, py);
    clear_bottom();
    buf[0] = 0;
    scat(buf, "PTS ");
    scat_num(buf, "", score);
    scat(buf, " M NOVO");
    txt2(178, 44, buf);
}

/* ---------------- regras ---------------------------------------- */
static void clear_entities(void)
{
    memset(bul_on, 0, sizeof(bul_on));
    memset(bomb_on, 0, sizeof(bomb_on));
    memset(alien_on, 0, sizeof(alien_on));
    memset(miss_on, 0, sizeof(miss_on));
    memset(targ_on, 0, sizeof(targ_on));
}
static void spawn_targ(int x, int type)
{
    int i;
    for (i = 0; i < NTARG; i++)
        if (!targ_on[i]) {
            targ_on[i] = 1;
            targ_x[i] = x;
            targ_type[i] = type;
            return;
        }
}
static void spawn_alien(void)
{
    int i;
    for (i = 0; i < NALIEN; i++)
        if (!alien_on[i]) {
            alien_on[i] = 1;
            alien_x[i] = 116;
            alien_y[i] = meteor_phase()
                ? 36 + rnd(30) : 44 + rnd(64);
            aliens_spawned++;
            return;
        }
}
static void spawn_miss(int x)
{
    int i;
    for (i = 0; i < NMISS; i++)
        if (!miss_on[i]) {
            miss_on[i] = 1;
            miss_x[i] = x;
            miss_y[i] = ground_top(x + 2) - 12;
            missiles_launched++;
            tone_short(420);
            return;
        }
}
static void setup_flight(void)
{
    px = 24;
    py = 72;
    invuln = 0;
    stage = 0;
    last_stage = 0;
    dist = 0;
    world = 0;
    scroll_t = 0;
    spawn_t = 70;
    alien_t = 120;
    miss_t = 150;
    targ_cycle = 0;
    clear_entities();
    spawn_targ(88, 0);
    spawn_targ(112, 1);
}
static void game_over(const char *why)
{
    mirror_score();
    game_state = 3;
    set_msg(why);
    draw_over();
    if (won)
        sfx_fanfare();
    else
        sfx_doom();
}
static void die(const char *why)
{
    int i;
    deaths++;
    lives--;
    mirror_score();
    sfx_doom();
    if (lives <= 0) {
        lives = 0;
        won = 0;
        game_over(why);
        return;
    }
    set_msg(why);
    px = 24;
    py = 72;
    if (fuel < 40)
        fuel = 40;
    invuln = 100;
    for (i = 0; i < NALIEN; i++) alien_on[i] = 0;
    for (i = 0; i < NMISS; i++) miss_on[i] = 0;
    for (i = 0; i < NBUL; i++) bul_on[i] = 0;
    for (i = 0; i < NBOMB; i++) bomb_on[i] = 0;
    draw_all();
}
static void hit_targ(int i, int by_bomb)
{
    int t = targ_type[i];
    targ_on[i] = 0;
    targets_down++;
    hits++;
    if (t == 0) {
        score += 200;
        if (by_bomb) {
            fuel += 35;
            if (fuel > 100)
                fuel = 100;
            refuels++;
            set_msg("COMB OK");
        }
    } else if (t == 1) {
        score += 300;
    } else {
        score += 150;
    }
    mirror_score();
    tone_short(140);
    draw_hud();
}
static void fire_laser(void)
{
    int i;
    for (i = 0; i < NBUL; i++)
        if (!bul_on[i]) {
            bul_on[i] = 1;
            bul_x[i] = px + 16;
            bul_y[i] = py + 4;
            shots++;
            tone_short(200);
            return;
        }
}
static void drop_bomb(void)
{
    int i;
    for (i = 0; i < NBOMB; i++)
        if (!bomb_on[i]) {
            bomb_on[i] = 1;
            bomb_x[i] = px + 8;
            bomb_y[i] = py + 10;
            bomb_vy[i] = 1;
            bombs_dropped++;
            tone_short(320);
            return;
        }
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
static void update_game(int input, int pressed)
{
    int i, j, ox, oy, hud_now, bomb_edge, scrolled;
    ox = px;
    oy = py;
    bomb_edge = 0;
    if (bomb_held_g && !prev_bomb)
        bomb_edge = 1;
    if (control_joystick_mode && (input & MOVE_UP)
        && (pressed & MOVE_FIRE))
        bomb_edge = 1;
    if (!control_joystick_mode && bomb_held_g
        && (pressed & MOVE_FIRE))
        bomb_edge = 1;

    if (input & MOVE_LEFT) px -= 2;
    if (input & MOVE_RIGHT) px += 2;
    if (input & MOVE_UP) py -= 2;
    if (input & MOVE_DOWN) py += 2;
    px = clampi(px, 4, 72);
    py = clampi(py, ARENA_Y0 + 2, ARENA_Y1 - 12);

    if (bomb_edge)
        drop_bomb();
    else if (pressed & MOVE_FIRE)
        fire_laser();

    /* rolagem do mundo */
    scrolled = 0;
    scroll_t++;
    if (scroll_t >= 3) {
        scroll_t = 0;
        scrolled = 1;
        world += 2;
        dist += 2;
        for (i = 0; i < NTARG; i++)
            if (targ_on[i]) {
                draw_targ(i, 1, targ_x[i]);
                targ_x[i] -= 2;
                if (targ_x[i] < -12)
                    targ_on[i] = 0;
            }
        for (i = 0; i < NMISS; i++)
            if (miss_on[i])
                miss_x[i] -= 2;
        draw_terrain();
#ifdef SG6
        draw_hud();
#endif
        for (i = 0; i < NTARG; i++)
            if (targ_on[i])
                draw_targ(i, 0, targ_x[i]);
    }
    /* seis fases: aberto, caverna, meteoros,
     * canal estreito, base e final */
    stage = dist / 700;
    if (stage > 5)
        stage = 5;
    level = stage + 1;
    if (dist >= 4200) {
        won = 1;
        game_over("VENCEU");
        return;
    }
    if (stage != last_stage) {
        last_stage = stage;
        set_msg(stage_names[stage]);
        py = narrow() ? clampi(py, 84, 104)
                      : clampi(py, 64, 120);
        invuln = 60;
        draw_all();
        sfx_ok();
        ox = px;
        oy = py;
    }
    /* combustivel */
    if ((frame_no % 22) == 0 && fuel > 0)
        fuel--;
    if (fuel <= 0) {
        fuel = 0;
        die("SEM COMB");
        return;
    }
    if (score >= next_extra) {
        lives++;
        extras++;
        next_extra += 6000;
        set_msg("NAVE EXTRA");
        mirror_score();
        sfx_ok();
    }
    /* geracao */
    if (spawn_t > 0) spawn_t--;
    if (spawn_t == 0) {
        spawn_t = 110 - start_level * 12 - stage * 6;
        if (spawn_t < 55) spawn_t = 55;
        spawn_targ(118, targ_cycle % 3);
        targ_cycle++;
    }
    if (alien_t > 0) alien_t--;
    if (alien_t == 0) {
        alien_t = 175 - start_level * 25 - stage * 12;
        if (alien_t < 65) alien_t = 65;
        if (stage >= 1)
            spawn_alien();
    }
    if (miss_t > 0) miss_t--;
    if (miss_t == 0) {
        miss_t = 190 - start_level * 30 - stage * 12;
        if (miss_t < 80) miss_t = 80;
        spawn_miss(60 + rnd(50));
    }
    /* laser */
    for (i = 0; i < NBUL; i++) {
        if (!bul_on[i])
            continue;
        draw_bul(1, bul_x[i], bul_y[i]);
        bul_x[i] += 5;
        if (bul_x[i] > 122
            || bul_y[i] >= ground_top(bul_x[i])
            || bul_y[i] <= ceil_bot(bul_x[i])) {
            bul_on[i] = 0;
            continue;
        }
        for (j = 0; j < NALIEN; j++)
            if (alien_on[j] && overlap(bul_x[i], bul_y[i],
                    6, 2, alien_x[j], alien_y[j], 11, 9)) {
                alien_on[j] = 0;
                bul_on[i] = 0;
                kills++;
                hits++;
                score += meteor_phase() ? 300 : 200;
                draw_alien(j, 1, alien_x[j], alien_y[j]);
                mirror_score();
                draw_hud();
                tone_short(120);
                break;
            }
        if (!bul_on[i])
            continue;
        for (j = 0; j < NMISS; j++)
            if (miss_on[j] && overlap(bul_x[i], bul_y[i],
                    6, 2, miss_x[j], miss_y[j], 5, 10)) {
                miss_on[j] = 0;
                bul_on[i] = 0;
                kills++;
                hits++;
                score += 100;
                draw_miss(1, miss_x[j], miss_y[j]);
                mirror_score();
                draw_hud();
                tone_short(160);
                break;
            }
        if (!bul_on[i])
            continue;
        for (j = 0; j < NTARG; j++)
            if (targ_on[j] && overlap(bul_x[i], bul_y[i],
                    6, 2, targ_x[j], targ_y(j), 11, 10)) {
                bul_on[i] = 0;
                draw_targ(j, 1, targ_x[j]);
                hit_targ(j, 0);
                break;
            }
        if (bul_on[i])
            draw_bul(0, bul_x[i], bul_y[i]);
    }
    /* bombas */
    for (i = 0; i < NBOMB; i++) {
        if (!bomb_on[i])
            continue;
        draw_bomb(1, bomb_x[i], bomb_y[i]);
        bomb_x[i] += 2;
        bomb_y[i] += bomb_vy[i];
        if ((frame_no & 3) == 0 && bomb_vy[i] < 5)
            bomb_vy[i]++;
        for (j = 0; j < NTARG; j++)
            if (targ_on[j] && overlap(bomb_x[i], bomb_y[i],
                    5, 5, targ_x[j], targ_y(j), 11, 10)) {
                bomb_on[i] = 0;
                draw_targ(j, 1, targ_x[j]);
                hit_targ(j, 1);
                break;
            }
        if (!bomb_on[i])
            continue;
        for (j = 0; j < NALIEN; j++)
            if (alien_on[j] && overlap(bomb_x[i], bomb_y[i],
                    5, 5, alien_x[j], alien_y[j], 11, 9)) {
                alien_on[j] = 0;
                bomb_on[i] = 0;
                kills++;
                hits++;
                score += meteor_phase() ? 300 : 200;
                draw_alien(j, 1, alien_x[j], alien_y[j]);
                mirror_score();
                draw_hud();
                tone_short(120);
                break;
            }
        if (!bomb_on[i])
            continue;
        if (bomb_x[i] > 124
            || bomb_y[i] + 5 >= ground_top(bomb_x[i])) {
            bomb_on[i] = 0;
            tone_short(460);
            continue;
        }
        draw_bomb(0, bomb_x[i], bomb_y[i]);
    }
    /* alienigenas vem ao encontro */
    for (i = 0; i < NALIEN; i++) {
        if (!alien_on[i])
            continue;
        draw_alien(i, 1, alien_x[i], alien_y[i]);
        if (meteor_phase()) {
            alien_x[i] -= 3;
            alien_y[i] += 1;
        } else {
            alien_x[i] -= 2;
            if ((frame_no & 1) == 0) {
                if (alien_y[i] < py) alien_y[i]++;
                if (alien_y[i] > py) alien_y[i]--;
            }
        }
        alien_y[i] = clampi(alien_y[i], ARENA_Y0 + 2,
                            ARENA_Y1 - 34);
        if (alien_x[i] < -12) {
            alien_on[i] = 0;
            continue;
        }
        draw_alien(i, 0, alien_x[i], alien_y[i]);
    }
    /* misseis sobem */
    for (i = 0; i < NMISS; i++) {
        if (!miss_on[i])
            continue;
        draw_miss(1, miss_x[i], miss_y[i]);
        miss_y[i] -= 2 + start_level;
        if (miss_y[i] < ARENA_Y0 - 10 || miss_x[i] < -8) {
            miss_on[i] = 0;
            continue;
        }
        draw_miss(0, miss_x[i], miss_y[i]);
    }
    /* nave */
    if (px != ox || py != oy || scrolled || invuln > 0) {
        draw_ship(1, ox, oy);
        draw_ship(0, px, py);
    }
    if (invuln > 0)
        invuln--;
    /* colisoes da nave */
    if (invuln == 0) {
        if (py + 9 >= ground_top(px + 6)
            || py <= ceil_bot(px + 6)) {
            die("BATEU");
            return;
        }
        for (i = 0; i < NALIEN; i++)
            if (alien_on[i] && overlap(px, py, 16, 10,
                    alien_x[i], alien_y[i], 11, 9)) {
                die("COLISAO");
                return;
            }
        for (i = 0; i < NMISS; i++)
            if (miss_on[i] && overlap(px, py, 16, 10,
                    miss_x[i], miss_y[i], 5, 10)) {
                die("MISSIL");
                return;
            }
        for (i = 0; i < NTARG; i++)
            if (targ_on[i] && overlap(px, py, 16, 10,
                    targ_x[i], targ_y(i), 11, 10)) {
                die("COLISAO");
                return;
            }
    }
    prev_bomb = bomb_held_g;
    hud_now = hud_sig();
    if (game_state == 2 && hud_now != last_hud)
        draw_hud();
    if ((frame_no % 45) == 0)
        draw_panel();
}
static void reset_all(int state)
{
    game_state = state;
    score = 0;
    lives = 3;
    level = 1;
    fuel = 100;
    stage = 0;
    shots = 0;
    bombs_dropped = 0;
    hits = 0;
    kills = 0;
    refuels = 0;
    deaths = 0;
    aliens_spawned = 0;
    missiles_launched = 0;
    targets_down = 0;
    next_extra = 6000;
    extras = 0;
    won = 0;
    paused = 0;
    prev_input = 0;
    prev_bomb = 0;
    rng_state = (unsigned int)(0xACE1U + start_level * 7919
                               + frame_no * 131);
    set_msg("");
    setup_flight();
    mirror_score();
    last_hud = -1;
    if (state == 0)
        draw_title();
    else
        draw_all();
}
static void setup_title(void) { reset_all(0); }
static void new_game(void) { reset_all(2); }


/* ---------------- modo de jogo e partida ------------------------ */
#define MC_PLAY    ((volatile unsigned char *)0x0104)
#define MC_PLAYMX  ((volatile unsigned char *)0x0105)
#define MC_HEAD    ((volatile unsigned char *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile unsigned char *)0x010B)
#define MC_JOB     ((volatile unsigned char *)0x0120)
#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)
#define MC_JOBM    ((volatile unsigned char *)0x0130)
#define MC_DSNAM   ((volatile unsigned int *)0x0163)
#define MC_DENAM   ((volatile unsigned int *)0x0165)

static void gaming_mode_init(void)
{
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
    *MC_JOB = 0xC9;
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
    *MC_JOBM = 0xC9;
    page[0x39] = 0;
    page[0x42] = 0;
    page[0x4B] = 0;
    page[0x5E] = 0;
    *MC_DSNAM = 0x8000;
    *MC_DENAM = 0x8200;
}

int main(void)
{
    int combo_prev = 0;
    start_level = 1;
    frame_no = 0;
    sound_timer_g = 0;
    bomb_held_g = 0;
    rng_state = 0xACE1U;
    set_msg("");
    control_joystick_mode = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);
#elif defined(MONO)
    z80_outp(0x80, 0x9E);
#else
    z80_outp(0x80, 0x98);
#endif
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    setup_title();
    for (;;) {
        int input, fire_held, fire_edge, combo, pressed;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (sound_timer_g > 0) {
            sound_timer_g--;
            if (sound_timer_g == 0)
                ay_tone(0, 0, 0);
        }
        if (!paused)
            frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_level++;
                if (start_level > 3)
                    start_level = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            combo = 0;
            if (control_joystick_mode && fire_held
                && input_down_held)
                combo = 1;
            pressed = input & ~prev_input;
            prev_input = input;
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'A'
                       && !control_joystick_mode
                       && !paused) {
                won = 0;
                game_over("FIM");
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                draw_panel();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                draw_panel();
            } else if (!paused) {
                update_game(input, pressed);
            }
            combo_prev = combo;
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'
                               || ev_char == '['))) {
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            }
        }
        frame_wait();
    }
    return 0;
}
