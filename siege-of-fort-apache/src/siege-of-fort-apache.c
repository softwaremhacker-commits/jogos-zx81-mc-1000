/*
 * THE SIEGE OF FORT APACHE MC-1000 - conversao
 * --------------------------------------------
 * TROCA DECLARADA: Warcraft nao teve edicao
 * ZX81 (Blizzard, 1994; clone Sinclair e ZX
 * Spectrum 128K, 1997); entrou THE SIEGE OF
 * FORT APACHE (Contrast Software, ZX81 16K,
 * 1984), estrategia de sitio com 300 homens.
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
 * THE SIEGE OF FORT APACHE (ZX81 16K, Contrast
 * Software, 1984), descrito publicamente assim
 * (Sinclair User 23, fev/1984): o jogador e um
 * general com 300 homens sitiando um forte;
 * a cada dia aloca os homens em construir
 * rampas, escadas e aríetes, guarnecer canhoes,
 * recolher municao e buscar racoes; depois
 * decide atacar o portao, escalar/derrubar os
 * muros ou cavar um tunel por baixo; no fim do
 * dia vem o relatorio de baixas e de racoes
 * roubadas; perder mais da metade dos homens
 * perde o jogo; deixar poucos homens no
 * acampamento convida uma sortida dos
 * defensores e alimentar mal a tropa causa
 * desercoes; suprimentos acumulam de um dia
 * para o outro.
 * TROCA DECLARADA: o jogo pedido era Warcraft,
 * mas nao se confirmou edicao ZX81 dele nas
 * descricoes publicas: Warcraft e da Blizzard
 * (1994) e a edicao Sinclair encontrada e um
 * clone ZX Spectrum 128K (1997), sem ZX81. No
 * lugar entrou THE SIEGE OF FORT APACHE,
 * classico ZX81 confirmado, no mesmo tema de
 * guerra/estrategia. Nao havia pasta
 * siege-of-fort-apache entre os 240 jogos ja
 * convertidos (sequencias 01-60) nem entre os
 * outros da sequencia 61 no momento da
 * reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 61 antes de codar - a pasta foi
 * reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo ou
 * desenho original foi copiado (o original
 * tinha apresentacao simples, sem graficos).
 * Adaptacoes declaradas: alocacao em 6 tarefas
 * de 10 em 10 homens (construir, canhoes,
 * municao, racoes, acampamento e ataque) mais a
 * escolha do plano (portao/muro/tunel), numeros
 * de dano/baixas/roubo/desercao, muro 100,
 * portao 80, tunel 100, racoes e municao
 * iniciais e 4 dificuldades (forca dos
 * defensores) sao desta conversao; o tema, os
 * 300 homens, as tarefas diarias, os tres
 * planos, o relatorio de baixas e racoes
 * roubadas, a sortida contra acampamento fraco,
 * a desercao por fome e a derrota ao perder
 * mais da metade da tropa sao do original
 * descrito.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 61 do conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz direta pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental (so o que muda), quem comeca
 * escolhe teclado/joystick (Q e o baixo do
 * joystick 1). Tres versoes: CG6 colorida
 * 128x192/4 cores ($80=$98), fiel RG6/HGR mono
 * 256x192 ($80=$9E) e blocos SG6 64x48
 * ($80=$60, letras de bloco; A/S global, sem
 * mistura texto+blocos; EMU1000 nao renderiza
 * SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80
 * miscompila).
 */
int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int start_level, paused, frame_no, won;
int score, men, day_no, wall_hp, gate_hp, tunnel_prog;
int rations, ammo, engines, sel, plan, demo_t;
int casualties, last_cas, last_stolen, last_desert;
int alloc[6];
static int prev_input, last_hud, blink;
static char msg[20];
static unsigned int rng_state;

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}
static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)day_no;
}
static int alloc_sum(void)
{
    int i, s = 0;
    for (i = 0; i < 6; i++)
        s += alloc[i];
    return s;
}
static void txt_at(int x, int y, int xsg, int ysg,
                   const char *s, unsigned char c)
{
#ifdef SG6
    mini_text(xsg, ysg, s, c);
    (void)x; (void)y;
#else
    draw_text_xy(x, y, s, c, 1);
    (void)xsg; (void)ysg;
#endif
}

/* ---------------- desenho -------------------------------------- */
static void draw_scene(void)
{
    int i, cracks;
    rect(0, 30, 128, 34, C_SKY);          /* ceu */
    rect(0, 64, 128, 26, C_GND);          /* chao */
    rect(104, 36, 6, 6, C_SUN);           /* sol */
    /* forte: muro, torres, portao, bandeira */
    rect(72, 44, 48, 36, C_MTN);
    rect(72, 38, 10, 42, C_MTN);
    rect(110, 38, 10, 42, C_MTN);
    for (i = 0; i < 6; i++)
        rect(74 + i * 8, 40, 4, 4, C_MTN);
    rect(91, 58, 10, 22, gate_hp > 0 ? C_TXT : C_BG);
    rect(95, 58, 2, 22, C_PANEL);
    cracks = (100 - wall_hp) / 15;
    for (i = 0; i < cracks && i < 6; i++)
        rect(76 + i * 7, 48 + (i % 3) * 6, 3, 6, C_BG);
    rect(95, 30, 2, 10, C_TXT);
    rect(97, 30, 7, 4, blink ? C_SEL : C_SUN);
    /* acampamento: tendas e canhao */
    for (i = 0; i < 3; i++) {
        rect(6 + i * 16, 62, 12, 10, C_CANVAS);
        rect(9 + i * 16, 58, 6, 4, C_CANVAS);
        rect(11 + i * 16, 66, 3, 6, C_DEER);
    }
    rect(52, 70, 12, 4, C_DEER);          /* canhao */
    rect(60, 67, 8, 3, C_DEER);
    rect(54, 74, 4, 4, C_DEER);
    if (tunnel_prog > 0)
        rect(52, 84, tunnel_prog / 3, 3, C_TXT);
    /* soldados do ataque */
    for (i = 0; i < alloc[5] / 20 && i < 8; i++)
        rect(56 + i * 4, 78, 2, 5, C_PLAYER);
}
static int hud_sig(void)
{
    return day_no * 3 + men + wall_hp + gate_hp
        + tunnel_prog + rations + ammo + engines
        + paused * 11 + won * 13;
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
    scat(buf, "DIA ");
    scat_num(buf, "", day_no);
    scat(buf, " HOM ");
    scat_num(buf, "", men);
    txt2(2, 0, buf);
    buf[0] = 0;
    scat(buf, "MUR ");
    scat_num(buf, "", wall_hp);
    scat(buf, " POR ");
    scat_num(buf, "", gate_hp);
    scat(buf, " TUN ");
    scat_num(buf, "", tunnel_prog);
    txt2(14, 4, buf);
    last_hud = hud_sig();
}
#ifdef SG6
static const char *task_names[6] = {
    "CONS", "CANH", "MUNI",
    "RACO", "ACAM", "ATAQ"
};
#else
static const char *task_names[6] = {
    "CONSTRUIR", "CANHOES", "MUNICAO",
    "RACOES", "ACAMPAM", "ATAQUE"
};
#endif
static const char *plan_names[3] = {
    "PORTAO", "MURO", "TUNEL"
};
static void draw_alloc(void)
{
    int i;
    char buf[32];
#ifdef SG6
    /* duas colunas de tres tarefas, com respiro */
    memset((void *)0x80E0, 0, 256);
    for (i = 0; i < 6; i++) {
        buf[0] = 0;
        scat(buf, task_names[i]);
        scat(buf, " ");
        scat_num(buf, "", alloc[i]);
        mini_text(i < 3 ? 0 : 32, 23 + (i % 3) * 4, buf,
                  sel == i ? C_SEL : C_TXT);
    }
    buf[0] = 0;
    scat(buf, "PLANO ");
    scat(buf, plan_names[plan]);
    mini_text(0, 35, buf, sel == 6 ? C_SEL : C_TXT);
    buf[0] = 0;
    scat(buf, "LIV ");
    scat_num(buf, "", men - alloc_sum());
    scat(buf, " RAC ");
    scat_num(buf, "", rations);
    mini_text(0, 38, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "MUN ");
    scat_num(buf, "", ammo);
    scat(buf, " ENG ");
    scat_num(buf, "", engines);
    mini_text(0, 41, buf, C_TXT);
#else
    rect(0, 92, 128, 62, C_PANEL);
    for (i = 0; i < 6; i++) {
        buf[0] = 0;
        scat(buf, sel == i ? ">" : " ");
        scat(buf, task_names[i]);
        scat(buf, " ");
        scat_num(buf, "", alloc[i]);
        txt_at(8, 94 + i * 9, 2, 24 + i * 3, buf,
               sel == i ? C_SEL : C_TXT);
    }
    buf[0] = 0;
    scat(buf, sel == 6 ? ">" : " ");
    scat(buf, "PLANO ");
    scat(buf, plan_names[plan]);
    txt_at(8, 148, 2, 42, buf,
           sel == 6 ? C_SEL : C_TXT);
    buf[0] = 0;
    scat(buf, "LIV ");
    scat_num(buf, "", men - alloc_sum());
    txt_at(64, 94, 40, 24, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "RAC ");
    scat_num(buf, "", rations);
    scat(buf, " MUN ");
    scat_num(buf, "", ammo);
    txt_at(64, 103, 40, 27, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "ENG ");
    scat_num(buf, "", engines);
    txt_at(64, 112, 40, 30, buf, C_TXT);
#endif
}
static void clear_bottom(void)
{
#ifdef SG6
    memset((void *)0x81E0, 0, 32);
#else
    rect(0, 158, 128, 34, C_PANEL);
#endif
}
static void draw_panel_msg(void)
{
    char buf[32];
    clear_bottom();
    buf[0] = 0;
    if (paused)
        scat(buf, "PAUSA");
    else if (msg[0])
        scat(buf, msg);
    else
        scat(buf, "ALOQUE OS HOMENS");
    txt2(162, 45, buf);
#ifndef SG6
    txt2(176, 45, "M EXECUTA O DIA");
#endif
}
static void draw_all(void)
{
    clear_screen();
    draw_scene();
    draw_hud();
    draw_alloc();
    draw_panel_msg();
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
    draw_head("FORT", "APACHE ZX81");
    draw_scene();
    draw_alloc();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NIV ");
    scat_num(buf, "", start_level);
    scat(buf, " D M FOGO H");
    txt2(166, 45, buf);
}
static const char *help_lines[3] = {
    "300 HOMENS SITIO", "ALOQUE E ATAQUE",
    "PORTAO MURO TUNEL"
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

/* ---------------- regras do sitio ------------------------------ */
static void clamp_alloc(void)
{
    int i;
    for (i = 5; i >= 0 && alloc_sum() > men; i--) {
        alloc[i] -= 10;
        if (alloc[i] < 0)
            alloc[i] = 0;
    }
}
static void finish(int win, const char *why)
{
    won = win;
    game_state = 3;
    if (win)
        score += men;
    set_msg(why);
    if (win)
        sfx_fanfare();
    else
        sfx_doom();
    mirror_score();
    draw_scene();
    draw_hud();
    draw_alloc();
    draw_panel_msg();
#ifndef SG6
    txt2(176, 45, "M FOGO TITULO");
#endif
}
static void execute_day(void)
{
    int shots, power, cas, stolen, desert;
    char buf[32];
    /* trabalhos do dia */
    engines += alloc[0] / 20;
    if (engines > 20)
        engines = 20;
    ammo += alloc[2] / 10;
    rations += alloc[3] / 4;
    /* canhoes contra o muro */
    shots = alloc[1] / 10;
    if (shots > ammo)
        shots = ammo;
    ammo -= shots;
    if (shots > 0) {
        wall_hp -= shots * 2 + rnd(3);
        ay_noise(10, 9);
        beep(90, 10, 6);
        ay_noise(16, 0);
    }
    /* o plano de ataque */
    power = alloc[5] / 10 + engines;
    if (plan == 0)
        gate_hp -= power + rnd(5);
    else if (plan == 1)
        wall_hp -= power / 2 + engines / 2 + rnd(3);
    else
        tunnel_prog += alloc[5] / 5 + engines / 2;
    if (wall_hp < 0)
        wall_hp = 0;
    if (gate_hp < 0)
        gate_hp = 0;
    if (tunnel_prog > 100)
        tunnel_prog = 100;
    /* baixas do combate */
    cas = alloc[5] / 20 + start_level * 2 + rnd(6);
    if (plan == 2)
        cas = cas / 2;
    last_cas = cas;
    /* sortida contra acampamento fraco */
    stolen = 0;
    if (alloc[4] < 40) {
        stolen = 20 - alloc[4] / 2 + rnd(10);
        rations -= stolen;
        cas += 5;
        last_cas = cas;
    }
    last_stolen = stolen;
    men -= cas;
    casualties += cas;
    /* comida e desercao */
    rations -= men / 6;
    desert = 0;
    if (rations < 0) {
        desert = (0 - rations) / 2;
        if (desert > 30)
            desert = 30;
        men -= desert;
        rations = 0;
    }
    last_desert = desert;
    score = (100 - wall_hp) * 5 + (80 - gate_hp) * 5
        + tunnel_prog * 5 + day_no * 10;
    clamp_alloc();
    mirror_score();
    if (gate_hp <= 0 || wall_hp <= 0
        || tunnel_prog >= 100) {
        finish(1, "FORTE TOMADO");
        return;
    }
    if (men <= 150) {
        finish(0, "TROPA PERDIDA");
        return;
    }
    buf[0] = 0;
    scat(buf, "BAIXAS ");
    scat_num(buf, "", last_cas);
    if (last_stolen > 0) {
        scat(buf, " ROUBO ");
        scat_num(buf, "", last_stolen);
    } else if (last_desert > 0) {
        scat(buf, " DESER ");
        scat_num(buf, "", last_desert);
    }
    set_msg(buf);
    day_no++;
    sfx_ok();
    draw_scene();
    draw_hud();
    draw_alloc();
    draw_panel_msg();
}
static void adjust(int dir)
{
    if (sel == 6) {
        plan += dir;
        if (plan > 2)
            plan = 0;
        if (plan < 0)
            plan = 2;
    } else if (dir > 0) {
        if (alloc_sum() + 10 <= men)
            alloc[sel] += 10;
    } else {
        if (alloc[sel] >= 10)
            alloc[sel] -= 10;
    }
    tone_short(256);
    draw_alloc();
    draw_scene();
}
static void update_game(int input, int pressed, int fire_edge)
{
    if (pressed & MOVE_UP) {
        sel--;
        if (sel < 0)
            sel = 6;
        tone_short(320);
        draw_alloc();
    } else if (pressed & MOVE_DOWN) {
        sel++;
        if (sel > 6)
            sel = 0;
        tone_short(320);
        draw_alloc();
    } else if (pressed & MOVE_LEFT) {
        adjust(-1);
    } else if (pressed & MOVE_RIGHT) {
        adjust(1);
    }
    if (fire_edge && game_state == 2)
        execute_day();
    prev_input = input;
}
static void reset_all(int state)
{
    int i;
    game_state = state;
    paused = 0;
    won = 0;
    score = 0;
    men = 300;
    day_no = 1;
    wall_hp = 100;
    gate_hp = 80;
    tunnel_prog = 0;
    rations = 120;
    ammo = 30;
    engines = 0;
    sel = 0;
    plan = 0;
    casualties = 0;
    last_cas = 0;
    last_stolen = 0;
    last_desert = 0;
    demo_t = 0;
    blink = 1;
    prev_input = 0;
    rng_state = (unsigned int)(0xACE1U
                               + start_level * 131);
    for (i = 0; i < 6; i++)
        alloc[i] = 50;
    set_msg("");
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
    int pending_ev = 0;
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
        if (pending_ev) {
            ev_char = pending_ev;
            pending_ev = 0;
        } else {
            poll_input();
        }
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
            if ((frame_no % 14) == 0) {
                demo_t++;
                blink = blink ? 0 : 1;
                draw_scene();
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
        } else if (game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == 'X') {
                setup_title();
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
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                draw_hud();
                draw_panel_msg();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                draw_hud();
                draw_panel_msg();
            } else if (!paused) {
                update_game(input, pressed,
                            fire_edge && !combo);
            }
            combo_prev = combo;
        }
        poll_input();
        pending_ev = ev_char;
        frame_wait();
    }
    return 0;
}
