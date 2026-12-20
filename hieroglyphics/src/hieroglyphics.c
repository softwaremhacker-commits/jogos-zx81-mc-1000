/*
 * HIEROGLYPHICS MC-1000 - conversao
 * ---------------------------------
 * TROCA DECLARADA: Final Fantasy VII nao teve
 * edicao ZX81 (Square, 1997, PlayStation);
 * entrou HIEROGLYPHICS (Carnell Software,
 * ZX Compendium, ZX81, 1983), decifrar os 39
 * hieroglifos antes que a areia feche a tumba.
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



#ifdef SG6
#define C_TILE 1
#define C_KNOWN 0
#define C_SAND 1
#define C_EXPL 3
#define C_BOARD 2
#define C_PAT 2
#elif defined(MONO)
#define C_TILE 1
#define C_KNOWN 0
#define C_SAND 0
#define C_EXPL 0
#define C_BOARD 1
#define C_PAT 0
#else
#define C_TILE 1
#define C_KNOWN 0
#define C_SAND 1
#define C_EXPL 3
#define C_BOARD 2
#define C_PAT 2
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
 * HIEROGLYPHICS (ZX81, Carnell Software, no
 * ZX Compendium de 1983), confirmado nas
 * descricoes publicas da coletanea: decifrar
 * 39 hieroglifos colocando uma letra ou uma
 * combinacao de vogais sob o simbolo certo,
 * com uma palavra dada pelo computador para
 * ajudar; cada erro faz a areia subir na
 * tumba do explorador Wullie Makeit.
 * TROCA DECLARADA: o jogo pedido era Final
 * Fantasy VII, mas nao se confirmou edicao
 * ZX81 dele nas descricoes publicas: e da
 * Square, lancado em 1997 para PlayStation,
 * sem nenhuma edicao Sinclair. No lugar
 * entrou HIEROGLYPHICS, classico ZX81
 * confirmado. Nao havia pasta hieroglyphics
 * entre os 252 jogos ja convertidos
 * (sequencias 01-63) nem entre os outros da
 * sequencia 64 no momento da reserva,
 * conferido em jogos-zx81-mc1000-github/repo/
 * e na pasta da sequencia 64 antes de codar -
 * a pasta foi reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo ou
 * desenho original foi copiado. Os desenhos
 * dos 39 simbolos sao proprios.
 * Adaptacoes declaradas: os 39 sao 21 letras
 * (alfabeto portugues sem H K Q W Y soltos)
 * mais 18 combinacoes (CH LH NH RR SS QU GU
 * e os ditongos AO OU EI AI EU OI IA IO UA
 * UE UI); as palavras sao portuguesas, com
 * dica, e juntas usam os 39; o mapa simbolo-
 * unidade e sorteado a cada nivel; acerto
 * 100, palavra 250 mais bonus (bonus 300 por
 * palavra, caindo com o tempo; zerado, a
 * areia sobe de tempos em tempos), erro -25
 * e areia +1, dica (tecla B, so teclado)
 * revela o simbolo por -200 e areia +1,
 * nivel decifrado 1000, aos 10000 a areia
 * baixa 2; areia maxima 14/12/10/8 nas 4
 * dificuldades (D no titulo), menos 1 por
 * nivel. Decifrar os 39, palavra de ajuda e
 * areia que sobe a cada erro sao do original
 * descrito.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 64 do conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz direta pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental (so a peca, a casa do quadro, a
 * tumba e o placar que mudam), quem comeca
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
#ifdef MONO
#define C_PATK 1
#else
#define C_PATK C_TXT
#endif
#define NUNITS 39
#define NWORDS 28
#ifdef SG6
#define TILE_Y 9
#define TILE_H 6
#define TILE_W 7
#define LABEL_Y 15
#define BOARD_X 6
#define BOARD_Y 21
#define BCW 4
#define BCH 3
#else
#define TILE_Y 40
#define TILE_H 20
#define TILE_W 14
#define LABEL_Y 62
#define BOARD_X 5
#define BOARD_Y 84
#define BCW 9
#define BCH 11
#endif
int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int start_level, paused, frame_no, demo_t;
int score, lives, level, bonus;
int sand, sand_max, deciphered, word_idx, word_len;
int cursor, sel_unit;
int guesses, correct_guesses, wrong_guesses;
int words_done, levels_done, hints;
unsigned char perm[NUNITS];      /* simbolo -> unidade */
unsigned char inv[NUNITS];       /* unidade -> simbolo */
unsigned char known[NUNITS];     /* por simbolo */
unsigned char cur_units[8];
unsigned char cur_symbols[8];
static int prev_input, last_hud, blink, sand_timer;
static int extra_done;
static unsigned int rng_state;
static char msg[20];

static const char *unit_text[NUNITS] = {
    "A","B","C","D","E","F","G","I","J","L","M",
    "N","O","P","R","S","T","U","V","X","Z",
    "CH","LH","NH","RR","SS","QU","GU","AO","OU",
    "EI","AI","EU","OI","IA","IO","UA","UE","UI"
};
static const char *word_text[NWORDS] = {
    "CHAVE","PAO","BOI","MEU","OURO","PEIXE","CAIXA",
    "GALHO","NINHO","CARRO","PASSO","QUEIJO","GUERRA",
    "ZEBRA","VACA","TIGRE","FOLHA","MAGIA","RIO",
    "SUAVE","DUETO","MUITO","JANELA","PIRAMIDE",
    "TESOURO","FLORESTA","MONTANHA","UVA"
};
static const char *word_clue[NWORDS] = {
    "ABRE A PORTA","SAI DO FORNO","ANIMAL DO CAMPO",
    "DE MIM","METAL AMARELO","VIVE NO RIO",
    "GUARDA COISAS","PARTE DA ARVORE","CASA DO PASSARO",
    "ANDA NA RUA","UM PE DEPOIS","VEM DO LEITE",
    "LUTA ARMADA","ANIMAL LISTRADO","DA LEITE",
    "FELINO FEROZ","CAI NO OUTONO","TRUQUE DO MAGO",
    "AGUA CORRENTE","MACIO AO TOQUE","DOIS CANTANDO",
    "BASTANTE","ABRE NA PAREDE","TUMBA EGIPCIA",
    "OURO ESCONDIDO","MUITAS ARVORES","ALTA E GRANDE",
    "FRUTA ROXA"
};
/* desenhos proprios dos 39 simbolos, 5x5 */
static const unsigned char sym_pat[NUNITS][5] = {
    {24,4,25,22,26},{1,6,26,22,15},{21,11,20,12,18},
    {21,3,24,12,16},{10,18,28,20,28},{22,3,13,24,20},
    {5,5,10,6,26},{27,18,20,5,14},{9,26,14,17,5},
    {10,11,13,8,10},{9,3,1,30,13},{6,17,25,9,8},
    {23,29,22,13,30},{15,22,30,4,24},{3,14,24,18,8},
    {28,17,1,14,19},{29,22,19,17,16},{17,18,13,9,2},
    {25,9,6,1,25},{9,24,15,20,29},{18,22,14,18,6},
    {11,23,24,11,26},{27,22,6,28,4},{3,3,26,15,5},
    {6,20,4,1,29},{1,5,16,7,22},{11,18,19,19,2},
    {1,7,30,3,21},{12,2,10,8,26},{4,3,17,12,9},
    {1,7,4,7,20},{9,3,16,22,7},{30,29,3,18,7},
    {17,14,11,21,16},{6,8,29,4,20},{13,28,19,28,12},
    {24,10,1,2,22},{3,10,20,25,25},{26,23,5,29,14}
};

static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    lives = sand_max - sand;
    if (lives < 0)
        lives = 0;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)lives;
}
static int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0x7F);
}
static int known_unit(int u)
{
    return known[inv[u]];
}
static int lookup1(char c)
{
    int u;
    for (u = 0; u < 21; u++)
        if (unit_text[u][0] == c)
            return u;
    return -1;
}
static int lookup2(char a, char b)
{
    int u;
    for (u = 21; u < NUNITS; u++)
        if (unit_text[u][0] == a && unit_text[u][1] == b)
            return u;
    return -1;
}
static int parse_word(int idx, unsigned char *out)
{
    const char *p = word_text[idx];
    int n = 0, u;
    while (*p && n < 8) {
        u = -1;
        if (p[1])
            u = lookup2(p[0], p[1]);
        if (u >= 0)
            p += 2;
        else {
            u = lookup1(*p);
            p++;
        }
        if (u >= 0)
            out[n++] = (unsigned char)u;
    }
    return n;
}

/* ---------------- desenho -------------------------------------- */
static void nrect(int x, int y, int w, int h, unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x, y, w, h, c);
#endif
}
static void txt_at(int x, int y, const char *s, unsigned char c)
{
#ifdef SG6
    mini_text(x, y, s, c);
#else
    draw_text_xy(x, y, s, c, 1);
#endif
}
static int tile_x(int i)
{
#ifdef SG6
    return (64 - word_len * TILE_W) / 2 + i * TILE_W;
#else
    return (128 - word_len * TILE_W) / 2 + i * TILE_W;
#endif
}
static void draw_tile(int i)
{
    int x = tile_x(i);
    int sym = cur_symbols[i];
    int kn = known[sym];
    int r, col, px, py;
    const char *lab;
    nrect(x, TILE_Y, TILE_W, TILE_H,
          (unsigned char)(kn ? C_KNOWN : C_TILE));
    for (r = 0; r < 5; r++)
        for (col = 0; col < 5; col++)
            if (sym_pat[sym][r] & (16 >> col)) {
#ifdef SG6
                px = x + 1 + col;
                py = TILE_Y + r;
                nrect(px, py, 1, 1,
                      (unsigned char)(kn ? C_PATK : C_PAT));
#else
                px = x + 2 + col * 2;
                py = TILE_Y + 2 + r * 2;
                nrect(px, py, 2, 2,
                      (unsigned char)(kn ? C_PATK : C_PAT));
#endif
            }
    if (i == cursor) {
        nrect(x, TILE_Y, TILE_W, 1, C_SEL);
        nrect(x, TILE_Y + TILE_H - 1, TILE_W, 1, C_SEL);
        nrect(x, TILE_Y, 1, TILE_H, C_SEL);
        nrect(x + TILE_W - 1, TILE_Y, 1, TILE_H, C_SEL);
    }
#ifdef SG6
    nrect(x, LABEL_Y, TILE_W, 3, C_BG);
#else
    nrect(x, LABEL_Y, TILE_W, 7, C_BG);
#endif
    lab = kn ? unit_text[perm[sym]] : "?";
#ifdef SG6
    txt_at(x + (slen(lab) > 1 ? 0 : 2), LABEL_Y, lab, C_TXT);
#else
    txt_at(x + (slen(lab) > 1 ? 3 : 5), LABEL_Y + 1, lab,
           C_TXT);
#endif
}
static void draw_tiles(void)
{
    int i;
    for (i = 0; i < word_len; i++)
        draw_tile(i);
}
static void draw_board_cell(int u)
{
    int x = BOARD_X + (u % 13) * BCW;
    int y = BOARD_Y + (u / 13) * BCH;
    int kn = known_unit(u);
    unsigned char bg, lc;
#ifdef SG6
    bg = (unsigned char)(u == sel_unit ? C_SEL
                         : kn ? C_KNOWN : C_BOARD);
    nrect(x, y, 3, 2, bg);
    (void)lc;
#else
    bg = (unsigned char)(u == sel_unit ? C_SEL
                         : kn ? C_KNOWN : C_BOARD);
    nrect(x, y, 8, 10, bg);
#ifdef MONO
    lc = (unsigned char)((u == sel_unit || kn) ? 1 : 0);
#else
    lc = C_TXT;
#endif
    txt_at(x + (slen(unit_text[u]) > 1 ? 1 : 2), y + 3,
           unit_text[u], lc);
#endif
}
static void draw_board(void)
{
    int u;
    for (u = 0; u < NUNITS; u++)
        draw_board_cell(u);
}
static void draw_sel_label(void)
{
    char buf[20];
    buf[0] = 0;
    scat(buf, "ESCOLHA ");
    scat(buf, unit_text[sel_unit]);
#ifdef SG6
    nrect(0, 18, 64, 3, C_BG);
    mini_centered(18, buf);
#else
    rect(0, 70, 128, 10, C_BG);
    txt2(72, 0, buf);
#endif
}
static void draw_tomb(void)
{
    int sh;
#ifdef SG6
    nrect(22, 33, 20, 9, C_BG);
    nrect(22, 33, 20, 1, C_TXT);
    nrect(22, 41, 20, 1, C_TXT);
    nrect(22, 33, 1, 9, C_TXT);
    nrect(41, 33, 1, 9, C_TXT);
    sh = sand_max > 0 ? sand * 6 / sand_max : 0;
    if (sh > 0)
        nrect(23, 41 - sh, 18, sh, C_SAND);
    nrect(30, 37 - sh, 3, 3, C_EXPL);
    nrect(29, 36 - sh, 5, 1, C_SAND);
#else
    nrect(34, 116, 60, 34, C_BG);
    nrect(39, 118, 50, 2, C_TXT);
    nrect(39, 146, 50, 2, C_TXT);
    nrect(39, 118, 2, 30, C_TXT);
    nrect(87, 118, 2, 30, C_TXT);
    sh = sand_max > 0 ? sand * 26 / sand_max : 0;
    if (sh > 0)
        nrect(41, 146 - sh, 46, sh, C_SAND);
    nrect(61, 132 - sh, 6, 6, C_EXPL);
    nrect(62, 138 - sh, 4, 8, C_EXPL);
    nrect(59, 130 - sh, 10, 2, C_SAND);
#endif
}
static void draw_scene(void)
{
    txt2(26, 6, word_clue[word_idx]);
    draw_tiles();
    draw_sel_label();
    draw_board();
    draw_tomb();
}
static int hud_sig(void)
{
    return score + sand * 7 + deciphered * 13
        + word_idx * 17 + bonus / 10 + paused * 11
        + level * 19;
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
#ifdef SG6
    txt2(2, 0, buf);
    buf[0] = 0;
    scat(buf, "ARE ");
    scat_num(buf, "", sand);
    scat(buf, " SIM ");
    scat_num(buf, "", deciphered);
    txt2(14, 3, buf);
#else
    scat(buf, " ARE ");
    scat_num(buf, "", sand);
    scat(buf, "/");
    scat_num(buf, "", sand_max);
    txt2(2, 0, buf);
    buf[0] = 0;
    scat(buf, "SIMB ");
    scat_num(buf, "", deciphered);
    scat(buf, "/39 PAL ");
    scat_num(buf, "", word_idx + 1);
    scat(buf, " BON ");
    scat_num(buf, "", bonus);
    txt2(14, 3, buf);
#endif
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
        scat(buf, "SIMBOLOS ");
        scat_num(buf, "", deciphered);
        scat(buf, "/39");
    }
    txt2(160, 45, buf);
#ifndef SG6
    if (game_state == 3)
        txt2(176, 45, "M FOGO TITULO");
    else
        txt2(176, 45, "5 8 7 6 M COLOCA");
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
    draw_head("HIEROGLYPHICS", "ZX81");
    draw_scene();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NIV");
    scat_num(buf, "", start_level);
    scat(buf, " D M FOGO H");
    txt2(166, 45, buf);
}
static const char *help_lines[5] = {
    "DECIFRE OS 39", "LETRA NO SIGNO",
    "ERRO SOBE AREIA", "FECHE A PALAVRA", "B DA DICA"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    txt2(6, 0, "AJUDA");
    for (i = 0; i < 5; i++)
        txt2(44 + i * 20, 9 + i * 6, help_lines[i]);
    txt2(168, 42, "M FOGO VOLTA");
}

/* ---------------- regras --------------------------------------- */
static void setup_word(void)
{
    int i;
    word_len = parse_word(word_idx, cur_units);
    for (i = 0; i < word_len; i++)
        cur_symbols[i] = inv[cur_units[i]];
    cursor = 0;
    for (i = 0; i < word_len; i++)
        if (!known[cur_symbols[i]]) {
            cursor = i;
            break;
        }
}
static void setup_level(void)
{
    int i, j, tmp;
    for (i = 0; i < NUNITS; i++) {
        perm[i] = (unsigned char)i;
        known[i] = 0;
    }
    for (i = NUNITS - 1; i > 0; i--) {
        j = rnd() % (i + 1);
        tmp = perm[i];
        perm[i] = perm[j];
        perm[j] = (unsigned char)tmp;
    }
    for (i = 0; i < NUNITS; i++)
        inv[perm[i]] = (unsigned char)i;
    deciphered = 0;
    sand = 0;
    sand_max = 14 - (start_level - 1) * 2 - (level - 1);
    if (sand_max < 6)
        sand_max = 6;
    bonus = 300;
    sand_timer = 0;
    sel_unit = 0;
    word_idx = ((level - 1) * 7) % NWORDS;
    setup_word();
    mirror_score();
}
static int word_complete(void)
{
    int i;
    for (i = 0; i < word_len; i++)
        if (!known[cur_symbols[i]])
            return 0;
    return 1;
}
static void check_extra(void)
{
    if (score >= 10000 && !extra_done) {
        extra_done = 1;
        sand = sand > 2 ? sand - 2 : 0;
        set_msg("AREIA BAIXOU");
        mirror_score();
    }
}
static void game_over(void)
{
    game_state = 3;
    set_msg("AREIA FECHOU");
    sfx_doom();
    mirror_score();
    draw_hud();
    draw_tomb();
    draw_panel_msg();
}
static void win_level(void)
{
    levels_done++;
    level++;
    score += 1000;
    setup_level();
    check_extra();
    set_msg("TUMBA DECIFRADA");
    sfx_fanfare();
    draw_all();
}
static void advance_word(void)
{
    int k, idx, n, i, done;
    unsigned char units[8];
    words_done++;
    score += 250 + bonus;
    check_extra();
    for (k = 1; k <= NWORDS; k++) {
        idx = (word_idx + k) % NWORDS;
        n = parse_word(idx, units);
        done = 1;
        for (i = 0; i < n; i++)
            if (!known[inv[units[i]]])
                done = 0;
        if (!done) {
            word_idx = idx;
            bonus = 300;
            sand_timer = 0;
            setup_word();
            if (known_unit(sel_unit)) {
                do {
                    sel_unit++;
                    if (sel_unit >= NUNITS)
                        sel_unit = 0;
                } while (known_unit(sel_unit)
                         && deciphered < NUNITS);
            }
            set_msg("PALAVRA FEITA");
            sfx_ok();
            mirror_score();
            draw_all();
            return;
        }
    }
    win_level();
}
static void move_cursor_unknown(void)
{
    int i;
    if (word_complete())
        return;
    for (i = 0; i < word_len; i++) {
        cursor++;
        if (cursor >= word_len)
            cursor = 0;
        if (!known[cur_symbols[cursor]])
            return;
    }
}
static void select_unit(int u)
{
    int old;
    if (u == sel_unit)
        return;
    old = sel_unit;
    sel_unit = u;
    draw_board_cell(old);
    draw_board_cell(sel_unit);
    draw_sel_label();
}
static void cycle_sel(int dir)
{
    int old = sel_unit;
    if (deciphered >= NUNITS)
        return;
    do {
        sel_unit += dir;
        if (sel_unit >= NUNITS)
            sel_unit = 0;
        if (sel_unit < 0)
            sel_unit = NUNITS - 1;
    } while (known_unit(sel_unit));
    if (sel_unit != old) {
        draw_board_cell(old);
        draw_board_cell(sel_unit);
        draw_sel_label();
    }
    tone_short(192);
}
static void after_reveal(void)
{
    mirror_score();
    if (deciphered >= NUNITS) {
        win_level();
        return;
    }
    if (sand >= sand_max) {
        game_over();
        return;
    }
    if (word_complete()) {
        advance_word();
        return;
    }
    if (known[cur_symbols[cursor]])
        move_cursor_unknown();
    draw_tiles();
    if (known_unit(sel_unit))
        cycle_sel(1);
    draw_hud();
    draw_panel_msg();
}
static void reveal_symbol(int sym)
{
    int i;
    known[sym] = 1;
    deciphered++;
    for (i = 0; i < word_len; i++)
        if (cur_symbols[i] == sym)
            draw_tile(i);
    draw_board_cell(perm[sym]);
}
static void guess(void)
{
    int sym;
    if (game_state != 2)
        return;
    sym = cur_symbols[cursor];
    if (known[sym]) {
        tone_short(96);
        return;
    }
    if (known_unit(sel_unit)) {
        set_msg("JA DECIFRADO");
        draw_panel_msg();
        tone_short(96);
        return;
    }
    guesses++;
    if (perm[sym] == sel_unit) {
        correct_guesses++;
        score += 100;
        check_extra();
        set_msg("ACERTOU");
        reveal_symbol(sym);
        sfx_ok();
        after_reveal();
    } else {
        wrong_guesses++;
        sand++;
        score -= 25;
        if (score < 0)
            score = 0;
        set_msg("AREIA SOBIU");
        sfx_bad();
        draw_tomb();
        mirror_score();
        if (sand >= sand_max)
            game_over();
        else {
            draw_hud();
            draw_panel_msg();
        }
    }
}
static void use_hint(void)
{
    int sym;
    if (game_state != 2)
        return;
    sym = cur_symbols[cursor];
    if (known[sym]) {
        tone_short(96);
        return;
    }
    hints++;
    sand++;
    score -= 200;
    if (score < 0)
        score = 0;
    set_msg("DICA USADA");
    reveal_symbol(sym);
    draw_tomb();
    sfx_ok();
    after_reveal();
}
static void step_cursor(int dir)
{
    int old = cursor;
    int i;
    for (i = 0; i < word_len; i++) {
        cursor += dir;
        if (cursor >= word_len)
            cursor = 0;
        if (cursor < 0)
            cursor = word_len - 1;
        if (!known[cur_symbols[cursor]])
            break;
    }
    if (cursor != old) {
        draw_tile(old);
        draw_tile(cursor);
    }
    tone_short(160);
}
static void update_demo(void)
{
    int old;
    if ((frame_no % 14) != 0)
        return;
    old = cursor;
    cursor++;
    if (cursor >= word_len)
        cursor = 0;
    draw_tile(old);
    draw_tile(cursor);
}
static void update_game(int input, int pressed, int fire_edge)
{
    if (fire_edge)
        guess();
    else if (pressed & MOVE_LEFT)
        step_cursor(-1);
    else if (pressed & MOVE_RIGHT)
        step_cursor(1);
    else if (pressed & MOVE_UP)
        cycle_sel(-1);
    else if (pressed & MOVE_DOWN)
        cycle_sel(1);
    prev_input = input;
}
static void reset_all(int state)
{
    game_state = state;
    paused = 0;
    score = 0;
    level = 1;
    guesses = 0;
    correct_guesses = 0;
    wrong_guesses = 0;
    words_done = 0;
    levels_done = 0;
    hints = 0;
    extra_done = 0;
    demo_t = 0;
    blink = 1;
    prev_input = 0;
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
            int u;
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
                if (!control_joystick_mode
                    && ev_char == 'B') {
                    use_hint();
                } else if (!control_joystick_mode
                           && ev_char >= 'A'
                           && ev_char <= 'Z'
                           && ev_char != 'M'
                           && ev_char != 'P'
                           && ev_char != 'X') {
                    u = lookup1((char)ev_char);
                    if (u >= 0 && !known_unit(u))
                        select_unit(u);
                }
                if (game_state == 2) {
                    if ((frame_no % 4) == 0 && bonus > 0)
                        bonus--;
                    if (bonus <= 0) {
                        sand_timer++;
                        if (sand_timer >= 240) {
                            sand_timer = 0;
                            sand++;
                            set_msg("AREIA SOBIU");
                            draw_tomb();
                            mirror_score();
                            if (sand >= sand_max)
                                game_over();
                            else
                                draw_panel_msg();
                        }
                    }
                }
                if (game_state == 2) {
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
