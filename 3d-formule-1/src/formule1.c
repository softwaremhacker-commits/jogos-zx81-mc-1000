/*
 * 3D FORMULE 1 MC-1000 - conversao
 * --------------------------------
 * TROCA DECLARADA: Out Run nao teve edicao
 * ZX81 (ZX Spectrum 48K/128K, U.S. Gold,
 * 1987, e outros); entrou 3D FORMULE 1
 * (ERE Informatique, ZX81, 1984), corrida
 * em primeira pessoa nas 24h de Le Mans.
 * Detalhe no comentario do programa.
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
 * 3D FORMULE 1 (ZX81, ERE Informatique, 1984).
 * TROCA DECLARADA: o jogo pedido era Out Run,
 * mas nao se confirmou edicao ZX81 dele nas
 * descricoes publicas: a edicao Sinclair e ZX
 * Spectrum 48K/128K (U.S. Gold, 1987), ao lado
 * de arcade, Master System, C64, CPC, ST,
 * Amiga e outros, sem ZX81. No lugar entrou
 * 3D FORMULE 1, classico ZX81 confirmado:
 * corrida em primeira pessoa nas 24 Horas de
 * Le Mans, ate 4 jogadores em hot seat, ir o
 * mais longe possivel, 3 chances por jogador,
 * manter o carro na pista sem bater e manter
 * a velocidade media: ha um minimo conferido
 * a cada 10 minutos de jogo, comecando em
 * 216 km/h e subindo 36 km/h a cada controle;
 * abaixo do minimo o computador para o carro.
 * Antes da corrida ha uma demonstracao de
 * 30 segundos para examinar a pista. Nao havia
 * pasta 3d-formule-1 entre os 224 jogos ja
 * convertidos (sequencias 01-56) nem entre os
 * outros da sequencia 57 no momento da
 * reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 57 antes de codar - a pasta
 * 3d-formule-1 foi reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo ou
 * desenho original foi copiado. Adaptacoes
 * declaradas: o controle de media vem a cada
 * 1.200 m (escala dos 10 minutos), a
 * demonstracao virou a cena animada do titulo,
 * ha trafego para ultrapassar e os valores de
 * aceleracao, curva e pontos sao proprios;
 * 216 + 36 km/h, 3 chances e 1-4 jogadores
 * sao do original descrito.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 57 do conjunto ZX 81 - MC 1000. Modo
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
#define NTRAF 4
#define ROAD_Y0 44
#define ROAD_Y1 168
#define SEG_LEN 1200

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int start_level, paused, frame_no, won;
int score, lives, level;
int speed, dist, px, invuln;
int min_speed, checks, crashes, overtakes, stops;
int players, player_no, best, offroad, curve_now;
int seg_dist, seg_time, last_avg;
int traf_z[NTRAF], traf_lane[NTRAF], traf_spd[NTRAF];
unsigned char traf_on[NTRAF];
int pscore[4];
static int prev_input;
static int dist_acc, drift_acc, spawn_t, demo_dist;
static int last_hud, road_phase;
static char msg[16];
static unsigned int rng_state;
static const unsigned char band_h[10] = {
    4, 4, 8, 8, 12, 12, 16, 16, 20, 24
};
static const signed char curve_tab[16] = {
    0, 12, 24, 30, 24, 10, 0, -14,
    -26, -30, -20, -8, 0, 16, 26, 12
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
static int curve_at(int d)
{
    return curve_tab[((d >> 8) & 15)];
}

/* ---------------- desenho -------------------------------------- */
static int hud_sig(void)
{
    return score + lives * 3 + speed * 5 + min_speed * 7
        + player_no * 11 + checks * 13;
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
    scat(buf, "KMH ");
    scat_num(buf, "", speed);
    scat(buf, " MIN ");
    scat_num(buf, "", min_speed);
    txt2(2, 0, buf);
    buf[0] = 0;
    scat(buf, "J");
    scat_num(buf, "", player_no);
    scat(buf, " CH ");
    scat_num(buf, "", lives);
    scat(buf, " M ");
    scat_num(buf, "", dist);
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
        txt2(178, 44, "7 ACEL 6 FREIO");
    rect(8, 186, 112, 4, C_MTN);
    if (speed > 0)
        rect(8, 186, speed * 112 / 340, 4, C_GND);
}
/* pista pseudo-3D em faixas: so a area da pista e
 * redesenhada, e so quando a fase muda */
static void draw_road(int demo)
{
    int i, y, h, hw, cx, far_cx, near_cx, phase;
    int d = demo ? demo_dist : dist;
    int lat = demo ? 0 : px;
    int cur = curve_at(d + 900);
#ifndef SG6
    rect(0, 28, 128, 16, C_SKY);
    rect(104, 30, 12, 10, C_SUN);
#endif
#ifdef SG6
    /* pista SG6 por bytes diretos: cada byte guarda
     * 3 linhas de elementos, acumuladas juntas
     * (rect por elemento era lento demais) */
    {
        int r, bx, ex, sub, ey, t, c0, col, dd;
        int phase2, cx_el[3], hw_el[3], edge_c[3];
        unsigned char bits;
        static const unsigned char masks[3][2] = {
            {0x20, 0x10}, {0x08, 0x04}, {0x02, 0x01}
        };
        phase2 = (d >> 4) & 1;
        for (r = 4; r < 14; r++) {
            for (sub = 0; sub < 3; sub++) {
                ey = r * 3 + sub;
                t = ey - 12;
                hw_el[sub] = 3 + t * 3 / 5;
                cx_el[sub] = 32 + cur * (29 - t) / 58
                    - lat * t / 58;
                edge_c[sub] = ((ey + phase2) & 1) ? 1 : 3;
            }
            for (bx = 0; bx < 32; bx++) {
                bits = 0;
                col = 0;
                for (sub = 0; sub < 3; sub++) {
                    ey = r * 3 + sub;
                    for (ex = bx * 2; ex < bx * 2 + 2; ex++) {
                        dd = ex - cx_el[sub];
                        if (dd < 0) dd = -dd;
                        if (dd <= hw_el[sub])
                            c0 = 4;
                        else if (dd <= hw_el[sub] + 2)
                            c0 = edge_c[sub];
                        else
                            c0 = 0;
                        if (ex == cx_el[sub]
                            && ((ey + phase2) & 1))
                            c0 = 1;
                        if (c0 != 4) {
                            if (bits == 0)
                                col = c0;
                            if (c0 == col)
                                bits |= masks[sub][ex & 1];
                        }
                    }
                }
                ((unsigned char *)0x8000)[r * 32 + bx] =
                    bits ? (unsigned char)((col << 6) | bits) : 0;
            }
        }
    }
    return;
#endif
    far_cx = 64 + cur;
    near_cx = 64 - lat;
    phase = (d >> 4) & 1;
    y = ROAD_Y0;
    for (i = 0; i < 10; i++) {
        /* alturas multiplas de 4: sem vaos no SG6 */
        h = band_h[i];
        if (y + h > ROAD_Y1)
            h = ROAD_Y1 - y;
        hw = 6 + i * 4;
        cx = far_cx + (near_cx - far_cx) * i / 9;
        /* grama */
        rect(0, y, 128, h, C_GND);
        /* pista */
        rect(cx - hw, y, hw * 2, h, C_PANEL);
        /* zebras alternadas nas bordas */
        rect(cx - hw - 3, y, 3, h,
             ((i + phase) & 1) ? C_TXT : C_SEL);
        rect(cx + hw, y, 3, h,
             ((i + phase) & 1) ? C_TXT : C_SEL);
        /* faixa central tracejada */
        if ((i + phase) & 1)
            rect(cx - 1, y, 2, h, C_TXT);
        y += h;
        if (y >= ROAD_Y1)
            break;
    }
}
static void draw_car_at(int x, int y, int w, unsigned char c)
{
    int h = w / 2;
    if (h < 3) h = 3;
    rect(x - w / 2, y, w, h, c);
    rect(x - w / 4, y - h / 2, w / 2, h / 2 + 1, C_TXT);
    rect(x - w / 2 - 2, y + h - 3, 3, 3, C_BG);
    rect(x + w / 2 - 1, y + h - 3, 3, 3, C_BG);
}
static void draw_traffic(void)
{
    int i, z, y, w, cx, x;
    for (i = 0; i < NTRAF; i++) {
        if (!traf_on[i])
            continue;
        z = traf_z[i];
        if (z < 0 || z > 130)
            continue;
        /* z grande = longe, perto do horizonte */
        y = ROAD_Y1 - 14 - (130 - z) * 100 / 130;
        w = 6 + (130 - z) * 22 / 130;
        cx = 64 - px * z / 130 + curve_at(dist + 900) * (130 - z) / 260;
        x = cx + traf_lane[i] * w / 28;
        draw_car_at(x, y, w, C_SUN);
    }
}
static void draw_player(void)
{
    if (invuln > 0 && (frame_no & 4) && game_state == 2)
        return;
    draw_car_at(64, 148, 30, C_SEL);
}
static void draw_all(void)
{
    draw_road(0);
    draw_traffic();
    draw_player();
    draw_hud();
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
    draw_road(1);
    draw_head("3D FORMULE 1", "LE MANS 24H");
    draw_car_at(64, 148, 30, C_SEL);
    draw_car_at(88, 104, 14, C_SUN);
    clear_bottom();
    buf[0] = 0;
    scat(buf, "JOG ");
    scat_num(buf, "", start_level);
    scat(buf, " D M FOGO H");
    txt2(178, 44, buf);
}
static const char *help_lines[3] = {
    "5 8 DIRECAO", "7 ACEL 6 FREIO",
    "MIN 216 +36"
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
    draw_road(1);
    draw_head("FIM", "FORMULE 1");
    draw_car_at(64, 148, 30, C_SEL);
    clear_bottom();
    buf[0] = 0;
    scat(buf, "PTS ");
    scat_num(buf, "", best);
    scat(buf, " M NOVO");
    txt2(178, 44, buf);
}

/* ---------------- regras ---------------------------------------- */
static void clear_traffic(void)
{
    memset(traf_on, 0, sizeof(traf_on));
}
static void spawn_traffic(void)
{
    int i;
    for (i = 0; i < NTRAF; i++)
        if (!traf_on[i]) {
            traf_on[i] = 1;
            traf_z[i] = 125;
            traf_lane[i] = (rnd(3) - 1) * 20;
            traf_spd[i] = 130 + rnd(60);
            return;
        }
}
static void setup_race(void)
{
    speed = 0;
    dist = 0;
    px = 0;
    invuln = 0;
    min_speed = 216;
    checks = 0;
    level = 1;
    seg_dist = 0;
    seg_time = 0;
    last_avg = 0;
    dist_acc = 0;
    drift_acc = 0;
    spawn_t = 240;
    offroad = 0;
    curve_now = 0;
    clear_traffic();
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
static void end_turn(const char *why)
{
    pscore[player_no - 1] = score;
    if (score > best)
        best = score;
    if (player_no < players) {
        player_no++;
        lives = 3;
        score = 0;
        setup_race();
        set_msg(why);
        draw_all();
        sfx_ok();
        return;
    }
    won = 0;
    game_over(why);
}
static void crash(const char *why)
{
    crashes++;
    lives--;
    mirror_score();
    sfx_doom();
    if (lives <= 0) {
        lives = 0;
        end_turn(why);
        return;
    }
    set_msg(why);
    speed = 0;
    px = 0;
    invuln = 100;
    clear_traffic();
    draw_all();
}
static void update_game(int input, int pressed)
{
    int i, hud_now, accel, brake, steer;
    (void)pressed;
    accel = 0;
    brake = 0;
    steer = 0;
    if (input & MOVE_UP) accel = 1;
    if (input & MOVE_FIRE) accel = 1;
    if (input & MOVE_DOWN) brake = 1;
    if (bomb_held_g) brake = 1;
    if (input & MOVE_LEFT) steer = -1;
    if (input & MOVE_RIGHT) steer = 1;

    if (accel && speed < 340)
        speed += 7;
    if (brake)
        speed -= 10;
    if (!accel && speed > 0)
        speed -= 1;
    if (speed < 0) speed = 0;
    if (speed > 340) speed = 340;

    curve_now = curve_at(dist + 300);
    /* direcao: mais efeito com velocidade */
    if (steer != 0 && speed > 20)
        px += steer * (speed > 180 ? 2 : 1);
    /* a curva empurra o carro para fora */
    drift_acc += curve_now * speed;
    while (drift_acc > 9000) {
        px++;
        drift_acc -= 9000;
    }
    while (drift_acc < -9000) {
        px--;
        drift_acc += 9000;
    }
    px = clampi(px, -62, 62);
    offroad = iabs(px) > 34 ? 1 : 0;
    if (offroad) {
        if (speed > 90)
            speed -= 4;
        if (iabs(px) > 52 && speed > 190 && invuln == 0) {
            crash("BATEU");
            return;
        }
    }
    /* distancia e relogio do trecho */
    dist_acc += speed;
    while (dist_acc >= 108) {
        dist++;
        seg_dist++;
        dist_acc -= 108;
    }
    seg_time++;
    score = dist / 10 + overtakes * 100;
    mirror_score();
    /* controle da velocidade media (216 + 36) */
    if (seg_dist >= SEG_LEN) {
        last_avg = seg_time > 0
            ? (int)((long)seg_dist * 108L / seg_time) : 999;
        if (last_avg < min_speed) {
            stops++;
            set_msg("PARADO");
            end_turn("MEDIA BAIXA");
            return;
        }
        checks++;
        level = checks + 1;
        min_speed += 36;
        if (min_speed > 360)
            min_speed = 360;
        seg_dist = 0;
        seg_time = 0;
        set_msg("MEDIA OK");
        sfx_ok();
    }
    /* trafego */
    if (spawn_t > 0) spawn_t--;
    if (spawn_t == 0) {
        spawn_t = 300;
        spawn_traffic();
    }
    for (i = 0; i < NTRAF; i++) {
        if (!traf_on[i])
            continue;
        traf_z[i] -= (speed - traf_spd[i]) / 22;
        if (traf_z[i] < -8) {
            traf_on[i] = 0;
            overtakes++;
            score = dist / 10 + overtakes * 100;
            set_msg("ULTRAPASSOU");
            tone_short(140);
            continue;
        }
        if (traf_z[i] > 150)
            traf_on[i] = 0;
        if (invuln == 0 && traf_z[i] >= 0 && traf_z[i] < 7
            && iabs(traf_lane[i] - px) < 15
            && speed > traf_spd[i] + 20) {
            crash("COLISAO");
            return;
        }
    }
    if (invuln > 0)
        invuln--;
    /* desenho: pista so quando a fase muda */
#ifdef SG6
    if (((dist >> 5) != road_phase && (frame_no & 3) == 0)
        || (frame_no & 15) == 0) {
        road_phase = dist >> 5;
#else
    if ((dist >> 4) != road_phase || steer != 0
        || (frame_no & 7) == 0) {
        road_phase = dist >> 4;
#endif
        draw_road(0);
        draw_traffic();
        draw_player();
    }
    hud_now = hud_sig();
    if (game_state == 2 && hud_now != last_hud
        && (frame_no % 10) == 0)
        draw_hud();
    if ((frame_no % 45) == 0)
        draw_panel();
    prev_input = input;
}
static void reset_all(int state)
{
    int i;
    game_state = state;
    score = 0;
    lives = 3;
    level = 1;
    crashes = 0;
    overtakes = 0;
    stops = 0;
    players = start_level;
    player_no = 1;
    best = 0;
    won = 0;
    paused = 0;
    prev_input = 0;
    demo_dist = 0;
    road_phase = -1;
    for (i = 0; i < 4; i++)
        pscore[i] = 0;
    rng_state = (unsigned int)(0xACE1U + start_level * 7919
                               + frame_no * 131);
    set_msg("");
    setup_race();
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
            demo_dist += 3;
            if ((frame_no % 6) == 0) {
                draw_road(1);
                draw_car_at(64, 148, 30, C_SEL);
            }
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_level++;
                if (start_level > 4)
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
