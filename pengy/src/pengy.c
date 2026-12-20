/*
 * PENGY MC-1000 - conversao
 * -------------------------
 * TROCA DECLARADA: Baldur's Gate nao teve
 * edicao ZX81 (BioWare, 1998, Windows);
 * entrou PENGY (Fawkes Computing, ZX81 16K,
 * 1984), o pinguim que empurra blocos de
 * gelo e esmaga as abelhas.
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
#define C_TRAIL   1
#define C_WAG     0
#define C_CANVAS  1
#define C_OX      0
#define C_DEER    0
#define C_SEL     0
#define C_PLAYER  1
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


#ifdef SG6
#define C_ICE 2
#define C_DIA 1
#define C_PENG 1
#define C_ENEMY 3
#define C_EGG 3
#define C_WALL 1
#elif defined(MONO)
#define C_ICE 0
#define C_DIA 0
#define C_PENG 0
#define C_ENEMY 0
#define C_EGG 0
#define C_WALL 0
#else
#define C_ICE 1
#define C_DIA 3
#define C_PENG 3
#define C_ENEMY 3
#define C_EGG 3
#define C_WALL 1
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
    if (x < 0) { w += x; x = 0; }
    if (w <= 0 || h <= 0 || y < 0 || x >= 128 || y >= 192)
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
    int ew, eh;
    if (x < 0) { w += x; x = 0; }
    if (w <= 0 || x >= 128)
        return;
    ew = w >> 1; eh = h >> 2;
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
            input |= MOVE_FIRE;   /* fogo: salto p/ cima */
        }
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = salto p/ cima */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = fogo */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFB) & 0x01)           /* B = extra */
            bomb_held_g = 1;
        if (scan_line(0xBF) & 0x02)           /* N = extra */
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
 * PENGY (ZX81 16K, Fawkes Computing, 1984),
 * confirmado nas listas publicas de jogos do
 * ZX81 e no acervo de fitas do ZX81: o clone
 * do Pengo para o ZX81. Regras publicas do
 * genero: o pinguim num campo de blocos de
 * gelo empurra os blocos, que deslizam ate
 * bater e esmagam as abelhas do gelo no
 * caminho; bloco encostado se desfaz ao ser
 * empurrado; alguns blocos guardam ovos que
 * eclodem em novas abelhas; tres blocos de
 * diamante alinhados dao bonus; as abelhas
 * perseguem o pinguim e tambem desfazem
 * blocos; limpar o campo passa de nivel.
 * TROCA DECLARADA: o jogo pedido era Baldur's
 * Gate, mas nao se confirmou edicao ZX81 dele
 * nas descricoes publicas: Baldur's Gate e da
 * BioWare, lancado em 1998 para Windows, sem
 * nenhuma edicao Sinclair. No lugar entrou
 * PENGY, classico ZX81 confirmado. Nao havia
 * pasta pengy entre os 248 jogos ja
 * convertidos (sequencias 01-62) nem entre os
 * outros da sequencia 63 no momento da
 * reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 63 antes de codar - a pasta foi
 * reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo ou
 * desenho original foi copiado.
 * Adaptacoes declaradas: campo 13x11, 3
 * abelhas e 4 ovos por nivel, 3 vidas, pontos
 * (esmagar 400 x combo, desfazer gelo 30, ovo
 * 500, joias alinhadas 1000, nivel 500 mais
 * bonus restante), bonus inicial 500 caindo
 * com o tempo (zerado, as abelhas aceleram),
 * vida extra aos 10000, velocidades e 4
 * dificuldades sao desta conversao; empurrar
 * gelo que desliza e esmaga, bloco encostado
 * que se desfaz, ovos que eclodem, tres
 * diamantes alinhados e abelhas que desfazem
 * blocos sao do original descrito. Sem o
 * atordoamento ao empurrar a parede.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 63 do conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz direta pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental (so as celulas que mudam, o
 * pinguim, as abelhas e o placar), quem comeca
 * escolhe teclado/joystick (Q e o baixo do
 * joystick 1).
 * Tres versoes: CG6 colorida 128x192/4 cores
 * ($80=$98), fiel RG6/HGR mono 256x192
 * ($80=$9E) e blocos SG6 64x48 ($80=$60, letras
 * de bloco; A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80
 * miscompila).
 */
#define GW 13
#define GH 11
#define OX 12
#define OY 26
#define CW 8
#define CH 11
int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int start_level, paused, frame_no, demo_t;
int score, lives, level, bonus, foes_left, eggs_left;
int peng_x, peng_y, face_dx, face_dy;
int deaths, pushes, crushes, levels_done, diamond_done;
unsigned char board[GW * GH];
int enemy_x[4], enemy_y[4], enemy_alive[4];
static int prev_input, last_hud, blink, enemy_tick;
static int demo_dir, extra_done;
static unsigned int rng_state;
static char msg[20];

static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)lives;
}
static void add_score(int n)
{
    score += n;
    if (score >= 10000 && !extra_done) {
        extra_done = 1;
        lives++;
        set_msg("VIDA EXTRA");
    }
    mirror_score();
}
static int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0x7F);
}
static int cell_at(int x, int y)
{
    if (x < 0 || x >= GW || y < 0 || y >= GH)
        return -1;
    return board[y * GW + x];
}
static int alive_count(void)
{
    int i, n = 0;
    for (i = 0; i < 4; i++)
        if (enemy_alive[i])
            n++;
    return n;
}
static int enemy_at(int x, int y, int skip)
{
    int i;
    for (i = 0; i < 4; i++)
        if (i != skip && enemy_alive[i]
            && enemy_x[i] == x && enemy_y[i] == y)
            return i;
    return -1;
}

/* ---------------- desenho -------------------------------------- */
static void draw_block_at(int x, int y, int t)
{
    int px = OX + x * CW;
    int py = OY + y * CH;
    if (t == 2) {                 /* diamante */
        rect(px, py, CW, CH, C_DIA);
#ifndef SG6
        rect(px + 2, py + 2, 4, 7, C_TXT);
        rect(px + 3, py + 4, 2, 3, C_DIA);
#endif
    } else if (t == 1 || t == 3) {  /* gelo / gelo com ovo */
        rect(px, py, CW, CH, C_ICE);
#ifndef SG6
        rect(px + 1, py + 1, 6, 9, C_BG);
        rect(px + 2, py + 2, 4, 7, C_ICE);
#endif
        if (t == 3)
            rect(px + 3, py + 4, 2, 3, C_EGG);
    }
}
static void draw_cell(int x, int y)
{
    int t = cell_at(x, y);
    if (t < 0)
        return;
    rect(OX + x * CW, OY + y * CH, CW, CH, C_BG);
    if (t)
        draw_block_at(x, y, t);
}
static void draw_peng(void)
{
    int px = OX + peng_x * CW;
    int py = OY + peng_y * CH;
    rect(px + 1, py + 1, 6, 10, C_PENG);
#ifndef SG6
    rect(px + 2, py + 4, 4, 6, C_TXT);
    rect(px + 2, py + 2, 1, 1, C_BG);
    rect(px + 5, py + 2, 1, 1, C_BG);
    if (face_dx > 0)
        rect(px + 7, py + 3, 1, 2, C_EGG);
    else if (face_dx < 0)
        rect(px, py + 3, 1, 2, C_EGG);
    else if (face_dy > 0)
        rect(px + 3, py + 10, 2, 1, C_EGG);
    else
        rect(px + 3, py, 2, 1, C_EGG);
#endif
}
static void draw_enemy(int i)
{
    int px = OX + enemy_x[i] * CW;
    int py = OY + enemy_y[i] * CH;
    rect(px + 1, py + 2, 6, 8, C_ENEMY);
#ifndef SG6
    rect(px, py + 1, 2, 2, C_TXT);
    rect(px + 6, py + 1, 2, 2, C_TXT);
    rect(px + 1, py + 5, 6, 2, C_TXT);
    rect(px + 2, py + 3, 1, 1, C_BG);
    rect(px + 5, py + 3, 1, 1, C_BG);
#endif
}
static void draw_board(void)
{
    int x, y;
    rect(OX - 2, OY - 2, GW * CW + 4, 2, C_WALL);
    rect(OX - 2, OY + GH * CH, GW * CW + 4, 2, C_WALL);
    rect(OX - 2, OY - 2, 2, GH * CH + 4, C_WALL);
    rect(OX + GW * CW, OY - 2, 2, GH * CH + 4, C_WALL);
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            draw_cell(x, y);
}
static void draw_scene(void)
{
    int i;
    draw_board();
    for (i = 0; i < 4; i++)
        if (enemy_alive[i])
            draw_enemy(i);
    draw_peng();
}
static int hud_sig(void)
{
    return score + lives * 7 + level * 13
        + bonus / 10 + paused * 11 + foes_left * 17;
}
static void draw_hud(void)
{
    char buf[32];
#ifdef SG6
    memset((void *)0x8000, 0, 64);
#else
    rect(0, 0, 128, 24, C_PANEL);
#endif
    buf[0] = 0;
    scat(buf, "PON ");
    scat_num(buf, "", score);
    scat(buf, " VID ");
    scat_num(buf, "", lives);
    txt2(2, 0, buf);
    buf[0] = 0;
    scat(buf, "NIV ");
    scat_num(buf, "", level);
    scat(buf, " BON ");
    scat_num(buf, "", bonus);
    txt2(14, 3, buf);
    last_hud = hud_sig();
}
static void clear_bottom(void)
{
#ifdef SG6
    memset((void *)0x81E0, 0, 32);
#else
    rect(0, 156, 128, 36, C_PANEL);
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
    else {
        scat(buf, "ABELHAS ");
        scat_num(buf, "", foes_left);
    }
    txt2(160, 45, buf);
#ifndef SG6
    if (game_state == 3)
        txt2(176, 45, "M FOGO TITULO");
    else
        txt2(176, 45, "5 6 7 8 M EMPURRA");
#endif
}
static void draw_all(void)
{
    clear_screen();
    draw_hud();
    draw_scene();
    draw_panel_msg();
}
static void draw_head(const char *a, const char *b)
{
#ifdef SG6
    memset((void *)0x8000, 0, 96);
    mini_centered(0, a);
    mini_centered(3, b);
#else
    rect(0, 0, 128, 24, C_PANEL);
    draw_text_xy((128 - slen(a) * 8) / 2, 1, a, C_TXT, 2);
    draw_text_xy((128 - slen(b) * 8) / 2, 13, b, C_TXT, 2);
#endif
}
static void draw_title(void)
{
    char buf[32];
    clear_screen();
    draw_head("PENGY", "ZX81");
    draw_scene();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NIV");
    scat_num(buf, "", start_level);
    scat(buf, " D M FOGO H");
    txt2(166, 45, buf);
}
static const char *help_lines[3] = {
    "EMPURRE O GELO", "ESMAGUE ABELHAS",
    "ALINHE 3 JOIAS"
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

/* ---------------- campo e regras ------------------------------- */
static const char *layout[GH] = {
    "....D...#....",
    ".E#...#...#E.",
    "..#..#D#..#..",
    ".#...#.#...#.",
    "...##...##...",
    "....#...#....",
    "...##...##...",
    ".#...#.#...#.",
    "..#..###..#..",
    ".E#...#...#E.",
    "....#...D...."
};
static void build_board(void)
{
    int x, y, sx, sy;
    char c;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++) {
            sx = (level % 2 == 0) ? GW - 1 - x : x;
            sy = (level % 3 == 0) ? GH - 1 - y : y;
            c = layout[sy][sx];
            if (c == '#')
                board[y * GW + x] = 1;
            else if (c == 'D')
                board[y * GW + x] = 2;
            else if (c == 'E')
                board[y * GW + x] = 3;
            else
                board[y * GW + x] = 0;
        }
    board[5 * GW + 6] = 0;
}
static void reset_positions(void)
{
    static const int cx[4] = {0, 12, 0, 12};
    static const int cy[4] = {0, 0, 10, 10};
    int i, slot = 0;
    peng_x = 6;
    peng_y = 5;
    face_dx = 0;
    face_dy = -1;
    for (i = 0; i < 4; i++)
        if (enemy_alive[i]) {
            enemy_x[i] = cx[slot];
            enemy_y[i] = cy[slot];
            slot++;
        }
}
static void setup_level(void)
{
    int i;
    build_board();
    eggs_left = 4;
    foes_left = 7;
    diamond_done = 0;
    bonus = 500;
    for (i = 0; i < 4; i++)
        enemy_alive[i] = (i < 3) ? 1 : 0;
    reset_positions();
}
static void die(const char *why)
{
    if (game_state != 2)
        return;
    deaths++;
    lives--;
    set_msg(why);
    sfx_bad();
    mirror_score();
    if (lives <= 0) {
        game_state = 3;
        draw_scene();
        draw_hud();
        draw_panel_msg();
        return;
    }
    reset_positions();
    draw_scene();
    draw_hud();
    draw_panel_msg();
}
static int check_contact(void)
{
    if (game_state == 2
        && enemy_at(peng_x, peng_y, -1) >= 0) {
        die("PICADO");
        return 1;
    }
    return 0;
}
static void check_level_clear(void)
{
    if (game_state != 2 || foes_left > 0)
        return;
    levels_done++;
    level++;
    add_score(500 + bonus);
    set_msg("NIVEL COMPLETO");
    sfx_fanfare();
    setup_level();
    draw_all();
}
static void check_diamonds(void)
{
    int x, y;
    if (diamond_done)
        return;
    for (y = 0; y < GH; y++)
        for (x = 0; x + 2 < GW; x++)
            if (board[y * GW + x] == 2
                && board[y * GW + x + 1] == 2
                && board[y * GW + x + 2] == 2)
                goto aligned;
    for (x = 0; x < GW; x++)
        for (y = 0; y + 2 < GH; y++)
            if (board[y * GW + x] == 2
                && board[(y + 1) * GW + x] == 2
                && board[(y + 2) * GW + x] == 2)
                goto aligned;
    return;
aligned:
    diamond_done = 1;
    add_score(1000);
    set_msg("JOIAS ALINHADAS");
    sfx_fanfare();
}
static void hatch_if_needed(void)
{
    int x, y, i;
    while (eggs_left > 0 && alive_count() < 3) {
        i = -1;
        for (x = 0; x < 4; x++)
            if (!enemy_alive[x])
                i = x;
        if (i < 0)
            return;
        for (y = 0; y < GH; y++)
            for (x = 0; x < GW; x++)
                if (board[y * GW + x] == 3) {
                    board[y * GW + x] = 0;
                    eggs_left--;
                    enemy_alive[i] = 1;
                    enemy_x[i] = x;
                    enemy_y[i] = y;
                    draw_cell(x, y);
                    draw_enemy(i);
                    set_msg("OVO ECLODIU");
                    goto hatched;
                }
        return;
    hatched:
        ;
    }
}
static void push_block(void)
{
    int bx = peng_x + face_dx;
    int by = peng_y + face_dy;
    int ox = bx + face_dx;
    int oy = by + face_dy;
    int t = cell_at(bx, by);
    int cx, cy, nx, ny, combo, i;
    if (t <= 0) {
        tone_short(96);
        return;
    }
    if (cell_at(ox, oy) != 0) {
        /* encostado: desfaz, menos o diamante */
        if (t == 2) {
            tone_short(64);
            return;
        }
        board[by * GW + bx] = 0;
        pushes++;
        if (t == 3) {
            eggs_left--;
            foes_left--;
            add_score(500);
            set_msg("OVO QUEBRADO");
        } else {
            add_score(30);
            set_msg("GELO QUEBRADO");
        }
        draw_cell(bx, by);
        sfx_ok();
        check_level_clear();
        if (game_state == 2 && hud_sig() != last_hud)
            draw_hud();
        draw_panel_msg();
        return;
    }
    pushes++;
    board[by * GW + bx] = 0;
    draw_cell(bx, by);
    cx = bx;
    cy = by;
    combo = 0;
    for (;;) {
        nx = cx + face_dx;
        ny = cy + face_dy;
        if (cell_at(nx, ny) != 0)
            break;
        cx = nx;
        cy = ny;
        i = enemy_at(cx, cy, -1);
        if (i >= 0) {
            enemy_alive[i] = 0;
            combo++;
            crushes++;
            foes_left--;
            add_score(400 * combo);
            set_msg("ESMAGADA");
        }
        draw_block_at(cx, cy, t);
        frame_wait();
        nx = cx + face_dx;
        ny = cy + face_dy;
        if (cell_at(nx, ny) == 0)
            draw_cell(cx, cy);
    }
    board[cy * GW + cx] = (unsigned char)t;
    draw_cell(cx, cy);
    draw_peng();
    if (combo)
        sfx_ok();
    else
        tone_short(160);
    hatch_if_needed();
    check_diamonds();
    check_level_clear();
    if (game_state == 2) {
        if (hud_sig() != last_hud)
            draw_hud();
        draw_panel_msg();
    }
}
static void try_move(int dx, int dy)
{
    int nx = peng_x + dx;
    int ny = peng_y + dy;
    face_dx = dx;
    face_dy = dy;
    if (cell_at(nx, ny) != 0) {
        draw_peng();
        return;
    }
    draw_cell(peng_x, peng_y);
    peng_x = nx;
    peng_y = ny;
    draw_peng();
    tone_short(192);
    check_contact();
}
static int enemy_step(int i, int dx, int dy)
{
    int nx = enemy_x[i] + dx;
    int ny = enemy_y[i] + dy;
    int t = cell_at(nx, ny);
    if (t < 0 || enemy_at(nx, ny, i) >= 0)
        return 0;
    if (t == 0) {
        draw_cell(enemy_x[i], enemy_y[i]);
        enemy_x[i] = nx;
        enemy_y[i] = ny;
        draw_enemy(i);
        return 1;
    }
    if (t == 1 && (rnd() % 3) == 0) {
        board[ny * GW + nx] = 0;
        draw_cell(nx, ny);
        return 1;
    }
    return 0;
}
static void update_enemies(void)
{
    int i, period, dx, dy, adx, ady;
    period = 34 - start_level * 4 - level * 2;
    if (bonus <= 0)
        period /= 2;
    if (period < 9)
        period = 9;
    enemy_tick++;
    if (enemy_tick % period)
        return;
    for (i = 0; i < 4; i++) {
        if (!enemy_alive[i])
            continue;
        if (check_contact())
            return;
        dx = 0;
        dy = 0;
        if (peng_x > enemy_x[i])
            dx = 1;
        else if (peng_x < enemy_x[i])
            dx = -1;
        if (peng_y > enemy_y[i])
            dy = 1;
        else if (peng_y < enemy_y[i])
            dy = -1;
        adx = peng_x - enemy_x[i];
        if (adx < 0)
            adx = -adx;
        ady = peng_y - enemy_y[i];
        if (ady < 0)
            ady = -ady;
        if (adx >= ady) {
            if (dx && enemy_step(i, dx, 0))
                goto moved;
            if (dy && enemy_step(i, 0, dy))
                goto moved;
        } else {
            if (dy && enemy_step(i, 0, dy))
                goto moved;
            if (dx && enemy_step(i, dx, 0))
                goto moved;
        }
        if (enemy_step(i, 1, 0))
            goto moved;
        if (enemy_step(i, -1, 0))
            goto moved;
        if (enemy_step(i, 0, 1))
            goto moved;
        enemy_step(i, 0, -1);
    moved:
        if (check_contact())
            return;
    }
}
static void update_demo(void)
{
    int nx;
    if ((frame_no % 14) != 0)
        return;
    nx = peng_x + demo_dir;
    if (cell_at(nx, peng_y) != 0) {
        demo_dir = -demo_dir;
        nx = peng_x + demo_dir;
    }
    face_dx = demo_dir;
    face_dy = 0;
    draw_cell(peng_x, peng_y);
    peng_x = nx;
    draw_peng();
}
static void update_game(int input, int pressed, int fire_edge)
{
    if (fire_edge)
        push_block();
    else if (pressed & MOVE_UP)
        try_move(0, -1);
    else if (pressed & MOVE_DOWN)
        try_move(0, 1);
    else if (pressed & MOVE_LEFT)
        try_move(-1, 0);
    else if (pressed & MOVE_RIGHT)
        try_move(1, 0);
    prev_input = input;
}
static void reset_all(int state)
{
    game_state = state;
    paused = 0;
    score = 0;
    lives = 3;
    level = 1;
    deaths = 0;
    pushes = 0;
    crushes = 0;
    levels_done = 0;
    extra_done = 0;
    demo_t = 0;
    demo_dir = 1;
    blink = 1;
    prev_input = 0;
    enemy_tick = 0;
    rng_state = 12345U + (unsigned int)frame_no;
    setup_level();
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
            update_demo();
            if ((frame_no % 14) == 0) {
                demo_t++;
                blink = blink ? 0 : 1;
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
                update_enemies();
                if (game_state == 2) {
                    if ((frame_no % 4) == 0 && bonus > 0)
                        bonus--;
                    update_game(input, pressed,
                                fire_edge && !combo);
                    if (game_state == 2
                        && hud_sig() != last_hud)
                        draw_hud();
                }
            }
            combo_prev = combo;
        }
        poll_input();
        pending_ev = ev_char;
        frame_wait();
    }
    return 0;
}
