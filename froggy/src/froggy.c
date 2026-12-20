/*
 * FROGGY MC-1000 - conversao
 * --------------------------------------
 * TROCA DECLARADA: Dishonored nao teve
 * edicao ZX81 confirmada (Arkane/Bethesda,
 * 2012, PC/PS3/Xbox 360); entrou FROGGY
 * (DJL Software, ZX81, 1982): atravessar a
 * estrada e o rio sobre troncos e
 * tartarugas ate as cinco casas. Detalhe
 * no comentario do programa.
 * Preparado por Marcelo Coelho Silva.
 */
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
static const unsigned char mini_punct[6][3] = {
    {2,0,2},{4,2,4},{5,2,5},{1,2,4},{0,7,0},{2,2,0}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = 0;
        if (*s >= 'A' && *s <= 'Z') g = mini[*s - 'A'];
        if (*s >= '0' && *s <= '9') g = mini[26 + *s - '0'];
        if (*s == ':') g = mini_punct[0];
        if (*s == '>') g = mini_punct[1];
        if (*s == '*') g = mini_punct[2];
        if (*s == '/') g = mini_punct[3];
        if (*s == '-') g = mini_punct[4];
        if (*s == '!') g = mini_punct[5];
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
 * FROGGY (ZX81, DJL Software, 1982),
 * confirmado nas descricoes publicas (lista
 * de jogos ZX81; anuncios da epoca o chamavam
 * de conversao ZX81 do Frogger, e a versao
 * Spectrum posterior e da mesma DJL): guiar
 * o sapo pela estrada movimentada sem ser
 * atropelado e depois pelo rio sobre troncos
 * e cascos de tartaruga sem cair na agua,
 * ate uma das cinco casas na margem oposta.
 * Estrada de 3 faixas com caminhoes e carros
 * rapidos; rio de 4 faixas alternando troncos
 * e tartarugas, que afundam de tempos em
 * tempos; cinco vidas; de vez em quando um
 * bebe-sapo desce o rio num tronco e resgata-
 * lo ate em casa vale 200 pontos; quatro
 * telas cada vez mais dificeis (depois a
 * quarta se repete), com jacares no rio e
 * nas casas e cobra na margem; contra o
 * relogio (cerca de 25 s na primeira tela,
 * menos nas seguintes). Casa cheia nao vale
 * outra; as cinco cheias abrem a tela
 * seguinte, mais rapida.
 * TROCA DECLARADA: o jogo pedido era
 * Dishonored, mas nao se confirmou edicao
 * ZX81 dele nas descricoes publicas: e da
 * Arkane/Bethesda, lancado em 2012 para PC,
 * PS3 e Xbox 360, sem nenhuma edicao
 * Sinclair. No lugar entrou FROGGY, classico
 * ZX81 confirmado e ainda nao convertido.
 * Nao havia pasta froggy entre os 276 jogos
 * ja convertidos (sequencias 01-69) nem
 * outra pasta froggy na sequencia 70 no
 * momento da reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta
 * da sequencia 70 antes de codar - a pasta
 * foi reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo,
 * texto ou desenho original foi copiado.
 * Adaptacoes declaradas: pontos por avanco
 * (10), por casa (100 + bonus de tempo) e
 * nivel D (1 a 3) de velocidade; fogo salta
 * para cima, alem das direcoes.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 70 do conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz direta
 * pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so o que
 * muda), quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1).
 * Tres versoes: CG6 colorida 128x192/4 cores
 * ($80=$98), fiel RG6/HGR mono 256x192
 * ($80=$9E) e blocos SG6 64x48 ($80=$60,
 * letras de bloco; A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (o
 * sccz80 miscompila esse padrao).
 */
#if defined(SG6)
#define K_RIVER 2
#define K_BANK  0
#define K_ROAD  4
#define K_VEH   1
#define K_VEH2  3
#define K_LOG   0
#define K_TURT  0
#define K_FROG  1
#define K_OUT   4
#define K_HOME  4
#define K_CROC  3
#define K_SNAKE 3
#define K_LINE  1
#elif defined(MONO)
#define K_RIVER 1
#define K_BANK  0
#define K_ROAD  1
#define K_VEH   0
#define K_VEH2  0
#define K_LOG   0
#define K_TURT  0
#define K_FROG  1
#define K_OUT   0
#define K_HOME  1
#define K_CROC  1
#define K_SNAKE 1
#define K_LINE  0
#else
#define K_RIVER 2
#define K_BANK  0
#define K_ROAD  3
#define K_VEH   1
#define K_VEH2  0
#define K_LOG   3
#define K_TURT  0
#define K_FROG  1
#define K_OUT   3
#define K_HOME  2
#define K_CROC  3
#define K_SNAKE 3
#define K_LINE  1
#endif

int game_state; /*0 titulo 1 ajuda 2 jogo 3 fim*/
int paused, frame_no, demo_t;
int difficulty, score, lives, level;
int frog_x, frog_row, best_row, hop_cd;
int homes[5], homes_filled, croc_home;
int time_left, deaths, baby_carried, baby_active;
int baby_x, snake_x, lane_t;
int lane_dir[7], lane_spd[7], lane_w[7], lane_kind[7];
int lane_state[7]; /*tartaruga: 0 cima 1 aviso 2 fundo*/
int obj_x[7][2];
static int prev_input;
static unsigned int rng_state;
static char msg[20];

static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)level;
}
static int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0x7F);
}
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static void clear_line(int line)
{
#ifdef SG6
    rect_el(0, line * 4, 64, 4, C_BG);
#else
    rect(0, line * 16, 128, 16, C_BG);
#endif
}
static void text_line(int line, const char *s)
{
    int x;
    clear_line(line);
#ifdef SG6
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, line * 4, s, C_TXT);
#else
    x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line * 16 + 3, s, C_TXT, 2);
#endif
}
static void text_left(int line, const char *s)
{
    clear_line(line);
#ifdef SG6
    mini_text(1, line * 4, s, C_TXT);
#else
    draw_text_xy(2, line * 16 + 3, s, C_TXT, 2);
#endif
}

/* fileiras: 0 casas, 1-4 rio, 5 margem, 6-8 estrada,
 * 9 partida. Faixas 0-3 rio (fileiras 1-4), 4-6
 * estrada (fileiras 6-8). */
static int row_y(int r) { return 32 + r * 16; }
static int lane_row(int lane)
{
    return lane < 4 ? lane + 1 : lane + 2;
}
static unsigned char lane_bg(int lane)
{
    return lane < 4 ? K_RIVER : K_ROAD;
}
static int home_x(int i) { return 8 + i * 24; }

static void draw_frog_at(int x, int r)
{
    int y = row_y(r) + 3;
    rect(x, y, 8, 10, K_OUT);
    rect(x + 1, y + 1, 6, 8, K_FROG);
    rect(x + 1, y - 1, 2, 2, K_FROG);
    rect(x + 5, y - 1, 2, 2, K_FROG);
    rect(x + 2, y + 4, 1, 2, K_OUT);
    rect(x + 5, y + 4, 1, 2, K_OUT);
    if (baby_carried)
        rect(x + 2, y - 4, 4, 3, K_FROG);
}
static void draw_obj(int lane, int i)
{
    int x = obj_x[lane][i];
    int y = row_y(lane_row(lane)) + 3;
    int w = lane_w[lane];
    if (lane_kind[lane] == 1 && lane_state[lane] == 2)
        return;                     /* tartaruga no fundo */
    if (lane_kind[lane] == 1) {     /* tartarugas */
        int t;
        for (t = 0; t < 3; t++) {
            int tx = x + t * 11;
            int th = lane_state[lane] == 1 ? 4 : 8;
            rect(tx, y + 9 - th, 9, th, K_TURT);
            rect(tx + 3, y + 9 - th, 3, 2, K_FROG);
        }
    } else if (lane_kind[lane] == 0) {  /* tronco */
        rect(x, y + 1, w, 8, K_LOG);
        rect(x + 3, y + 4, w - 6, 2, K_BANK);
    } else {                        /* veiculo */
        rect(x, y + 1, w, 8,
             (i & 1) ? K_VEH2 : K_VEH);
        rect(x + 3, y - 1, w - 8, 3, K_OUT);
        rect(x + 2, y + 8, 3, 3, K_OUT);
        rect(x + w - 5, y + 8, 3, 3, K_OUT);
    }
}
static void erase_obj(int lane, int i)
{
    rect(obj_x[lane][i] - 1, row_y(lane_row(lane)),
         lane_w[lane] + 2, 16, lane_bg(lane));
}
static void draw_lane_bg(int lane)
{
    int r = lane_row(lane);
    rect(0, row_y(r), 128, 16, lane_bg(lane));
    if (lane >= 4)                  /* faixa da estrada */
        rect(0, row_y(r) + 15, 128, 1, K_LINE);
}
static void draw_homes(void)
{
    int i;
    rect(0, row_y(0), 128, 16, K_BANK);
    for (i = 0; i < 5; i++) {
        int x = home_x(i);
        rect(x, row_y(0) + 2, 16, 12, K_HOME);
        if (homes[i])
            draw_frog_at(x + 4, 0);
        else if (i == croc_home) {
            rect(x + 2, row_y(0) + 6, 12, 5, K_CROC);
            rect(x + 11, row_y(0) + 4, 3, 3, K_CROC);
            rect(x + 3, row_y(0) + 5, 2, 2, K_FROG);
        }
    }
}
static void draw_banks(void)
{
    rect(0, row_y(5), 128, 16, K_BANK);
    rect(0, row_y(9), 128, 16, K_BANK);
    rect(0, row_y(5) + 13, 128, 2, K_LINE);
    rect(0, row_y(9) + 1, 128, 2, K_LINE);
}
static void draw_snake(void)
{
    if (level < 3)
        return;
    rect(snake_x, row_y(5) + 6, 14, 4, K_SNAKE);
    rect(snake_x + 12, row_y(5) + 4, 4, 4, K_SNAKE);
}
static void draw_baby(void)
{
    if (!baby_active || baby_carried)
        return;
    rect(baby_x, row_y(1) + 1, 5, 4, K_FROG);
    rect(baby_x + 1, row_y(1) + 2, 1, 1, K_OUT);
}
static void draw_scene(void)
{
    int lane, i;
    draw_homes();
    for (lane = 0; lane < 7; lane++) {
        draw_lane_bg(lane);
        for (i = 0; i < 2; i++)
            draw_obj(lane, i);
    }
    draw_banks();
    draw_snake();
    draw_baby();
    draw_frog_at(frog_x, frog_row);
}
static void draw_hud(void)
{
    char buf[24];
    scopy(buf, "PTS");
    scat_num(buf, " ", score);
    scat(buf, " VID");
    scat_num(buf, " ", lives);
    text_left(0, buf);
    scopy(buf, "TELA");
    scat_num(buf, " ", level > 4 ? 4 : level);
    scat(buf, " TEMPO");
    scat_num(buf, " ", time_left / 30);
    text_left(1, buf);
}

static void setup_lanes(void)
{
    int lane, i, scr, base;
    scr = level > 4 ? 4 : level;
    /* rio: tronco, tartaruga, tronco, tartaruga */
    lane_kind[0] = 0; lane_kind[1] = 1;
    lane_kind[2] = 0; lane_kind[3] = 1;
    lane_kind[4] = 2; lane_kind[5] = 2; lane_kind[6] = 2;
    lane_dir[0] = 1; lane_dir[1] = -1;
    lane_dir[2] = 1; lane_dir[3] = -1;
    lane_dir[4] = -1; lane_dir[5] = 1; lane_dir[6] = -1;
    lane_w[0] = 40; lane_w[1] = 32;
    lane_w[2] = 36; lane_w[3] = 32;
    lane_w[4] = 20; lane_w[5] = 14; lane_w[6] = 18;
    base = difficulty + scr - 1;    /* 1..6 */
    lane_spd[0] = 1 + (base > 3 ? 1 : 0);
    lane_spd[1] = 1 + (base > 4 ? 1 : 0);
    lane_spd[2] = 1 + (base > 2 ? 1 : 0);
    lane_spd[3] = 1 + (base > 4 ? 1 : 0);
    lane_spd[4] = 1 + (base > 2 ? 1 : 0);
    lane_spd[5] = 2 + (base > 3 ? 1 : 0);
    lane_spd[6] = 1 + (base > 3 ? 1 : 0);
    for (lane = 0; lane < 7; lane++) {
        int off = (lane * 37 + level * 13) % 80;
        for (i = 0; i < 2; i++)
            obj_x[lane][i] = off - 40 + i * 80;
        lane_state[lane] = 0;
    }
    snake_x = 10;
    baby_active = 0;
    baby_carried = 0;
    lane_t = 0;
}
static void respawn(void)
{
    int scr = level > 4 ? 4 : level;
    frog_x = 60;
    frog_row = 9;
    best_row = 9;
    hop_cd = 0;
    time_left = (29 - scr * 2 - difficulty) * 30;
    if (time_left < 450)
        time_left = 450;
}
static void draw_title(void)
{
    char buf[24];
    int i;
    clear_screen();
    level = 1;
    for (i = 0; i < 5; i++)
        homes[i] = i == 2 ? 1 : 0;
    croc_home = -1;
    setup_lanes();
    frog_x = 60; frog_row = 9;
    baby_carried = 0;
    draw_scene();
    text_line(0, "FROGGY");
    text_line(1, "ATRAVESSE!");
    scopy(buf, "D:NIVEL ");
    scat_num(buf, "", difficulty);
    text_line(11, buf);
}
static void setup_title(void)
{
    game_state = 0;
    paused = 0;
    demo_t = 0;
    draw_title();
}
static void draw_help(void)
{
    clear_screen();
    text_line(0, "COMO JOGAR");
    text_line(1, "ATRAVESSE A");
    text_line(2, "ESTRADA SEM SER");
    text_line(3, "ATROPELADO");
    text_line(4, "CRUZE O RIO EM");
    text_line(5, "TRONCOS E");
    text_line(6, "TARTARUGAS");
    text_line(7, "ELAS AFUNDAM!");
    text_line(8, "ENCHA AS 5");
    text_line(9, "CASAS NO TOPO");
    text_line(10, "BEBE-SAPO:200");
    text_line(11, "M:VOLTA");
}
static void new_level(void)
{
    int i;
    for (i = 0; i < 5; i++)
        homes[i] = 0;
    homes_filled = 0;
    croc_home = level >= 2 ? (level * 2) % 5 : -1;
    setup_lanes();
    respawn();
    clear_screen();
    draw_hud();
    draw_scene();
    text_left(1, msg);
    draw_frog_at(frog_x, frog_row);
}
static void end_game(void)
{
    char buf[24];
    game_state = 3;
    mirror_score();
    clear_screen();
    text_line(0, "FIM DE JOGO");
    scopy(buf, "TELA:");
    scat_num(buf, "", level > 4 ? 4 : level);
    text_line(3, buf);
    scopy(buf, "PONTOS:");
    scat_num(buf, "", score);
    text_line(4, buf);
    scopy(buf, "CASAS:");
    scat_num(buf, "", homes_filled);
    text_line(5, buf);
    text_line(11, "FOGO:TITULO");
    sfx_doom();
}
static void die(const char *why)
{
    deaths++;
    lives--;
    baby_carried = 0;
    sfx_bad();
    if (lives <= 0) {
        end_game();
        return;
    }
    set_msg(why);
    mirror_score();
    respawn();
    clear_screen();
    draw_hud();
    draw_scene();
    text_left(1, msg);
    draw_frog_at(frog_x, frog_row);
}
static int overlap(int x1, int w1, int x2, int w2)
{
    if (x1 + w1 <= x2)
        return 0;
    if (x2 + w2 <= x1)
        return 0;
    return 1;
}
/* apoio no rio: centro do sapo sobre objeto */
static int supported(int lane)
{
    int i, cx = frog_x + 4;
    if (lane_kind[lane] == 1 && lane_state[lane] == 2)
        return 0;
    for (i = 0; i < 2; i++)
        if (cx >= obj_x[lane][i]
            && cx < obj_x[lane][i] + lane_w[lane])
            return 1;
    return 0;
}
static void arrive_home(void)
{
    int i, found = -1;
    for (i = 0; i < 5; i++)
        if (frog_x + 4 >= home_x(i)
            && frog_x + 4 < home_x(i) + 16)
            found = i;
    if (found < 0 || homes[found] || found == croc_home) {
        die(found == croc_home && found >= 0
            ? "JACARE NA CASA!" : "FORA DA CASA!");
        return;
    }
    homes[found] = 1;
    homes_filled++;
    score += 100 + (time_left / 30) * 2;
    if (baby_carried) {
        score += 200;
        set_msg("BEBE SALVO +200");
    } else {
        set_msg("CASA CHEIA!");
    }
    baby_carried = 0;
    mirror_score();
    sfx_ok();
    if (homes_filled >= 5) {
        level++;
        set_msg("TELA COMPLETA!");
        sfx_fanfare();
        new_level();
        return;
    }
    if (croc_home >= 0)
        croc_home = (croc_home + 2) % 5;
    respawn();
    clear_screen();
    draw_hud();
    draw_scene();
    text_left(1, msg);
    draw_frog_at(frog_x, frog_row);
}
static void hop(int dx, int dr)
{
    int ox = frog_x, orow = frog_row;
    frog_x = clampi(frog_x + dx, 0, 120);
    frog_row = clampi(frog_row + dr, 0, 9);
    if (frog_x == ox && frog_row == orow)
        return;
    hop_cd = 3;
    tone_short(320);
    /* apaga na fileira velha redesenhando o fundo */
    if (orow == 0)
        draw_homes();
    else if (orow >= 1 && orow <= 4) {
        int lane = orow - 1, i;
        draw_lane_bg(lane);
        for (i = 0; i < 2; i++)
            draw_obj(lane, i);
        draw_baby();
    } else if (orow >= 6 && orow <= 8) {
        int lane = orow - 2, i;
        draw_lane_bg(lane);
        for (i = 0; i < 2; i++)
            draw_obj(lane, i);
    } else {
        draw_banks();
        draw_snake();
    }
    draw_frog_at(frog_x, frog_row);
    if (frog_row < best_row) {
        score += (best_row - frog_row) * 10;
        best_row = frog_row;
        mirror_score();
        draw_hud();
    }
    if (frog_row == 0)
        arrive_home();
}
static void lanes_step(void)
{
    int lane, i;
    for (lane = 0; lane < 7; lane++) {
        int dx = lane_dir[lane] * lane_spd[lane];
        int frog_here = lane_row(lane) == frog_row;
        for (i = 0; i < 2; i++)
            erase_obj(lane, i);
        if (lane == 0 && baby_active && !baby_carried) {
            rect(baby_x, row_y(1), 6, 6, K_RIVER);
            baby_x += dx;
            if (baby_x > 124)
                baby_active = 0;
        }
        for (i = 0; i < 2; i++) {
            obj_x[lane][i] += dx;
            if (obj_x[lane][i] > 128)
                obj_x[lane][i] -= 160;
            if (obj_x[lane][i] + lane_w[lane] < 0)
                obj_x[lane][i] += 160;
            draw_obj(lane, i);
        }
        if (frog_here && lane < 4 && supported(lane)) {
            frog_x += dx;
            if (frog_x < -4 || frog_x > 124) {
                die("LEVADO PELA");
                return;
            }
            frog_x = clampi(frog_x, 0, 120);
        }
        if (frog_here)
            draw_frog_at(frog_x, frog_row);
    }
    draw_baby();
    if (level >= 3) {
        rect(snake_x, row_y(5), 18, 12, K_BANK);
        snake_x += 1;
        if (snake_x > 116)
            snake_x = -16;
        draw_snake();
        if (frog_row == 5)
            draw_frog_at(frog_x, frog_row);
    }
}
static void play_step(int input, int fire_edge)
{
    int lane, i;
    if (hop_cd > 0)
        hop_cd--;
    if (hop_cd == 0) {
        if (fire_edge || (input & MOVE_UP))
            hop(0, -1);
        else if (input & MOVE_DOWN)
            hop(0, 1);
        else if (input & MOVE_LEFT)
            hop(-8, 0);
        else if (input & MOVE_RIGHT)
            hop(8, 0);
        if (game_state != 2)
            return;
    }
    lane_t++;
    if (lane_t >= 3) {
        lane_t = 0;
        lanes_step();
        if (game_state != 2)
            return;
    }
    /* tartarugas afundam em ciclo */
    for (lane = 0; lane < 4; lane++) {
        if (lane_kind[lane] != 1)
            continue;
        int st = ((frame_no / 120) + lane) % 3;
        if (st != lane_state[lane]) {
            lane_state[lane] = st;
            draw_lane_bg(lane);
            for (i = 0; i < 2; i++)
                draw_obj(lane, i);
            if (frog_row == lane_row(lane))
                draw_frog_at(frog_x, frog_row);
        }
    }
    /* bebe-sapo surge num tronco da faixa 0 */
    if (!baby_active && !baby_carried
        && (frame_no % 900) == 450) {
        baby_active = 1;
        baby_x = obj_x[0][0] + 8;
    }
    if (baby_active && !baby_carried && frog_row == 1
        && overlap(frog_x, 8, baby_x, 5)) {
        baby_carried = 1;
        baby_active = 0;
        set_msg("PEGUEI O BEBE!");
        text_left(1, msg);
        draw_frog_at(frog_x, frog_row);
        sfx_ok();
    }
    /* perigos */
    if (frog_row >= 6 && frog_row <= 8) {
        lane = frog_row - 2;
        for (i = 0; i < 2; i++)
            if (overlap(frog_x + 1, 6, obj_x[lane][i] + 1,
                        lane_w[lane] - 2)) {
                die("ATROPELADO!");
                return;
            }
    }
    if (frog_row >= 1 && frog_row <= 4) {
        lane = frog_row - 1;
        if (!supported(lane)) {
            die("CAIU NO RIO!");
            return;
        }
    }
    if (level >= 3 && frog_row == 5
        && overlap(frog_x, 8, snake_x, 16)) {
        die("A COBRA PEGOU!");
        return;
    }
    time_left--;
    if ((time_left % 30) == 0)
        draw_hud();
    if (time_left <= 0)
        die("ACABOU O TEMPO!");
}
static void new_game(void)
{
    rng_state = (unsigned int)(frame_no * 977 + 54321);
    score = 0;
    lives = 5;
    level = 1;
    deaths = 0;
    paused = 0;
    set_msg("ATRAVESSE!");
    mirror_score();
    game_state = 2;
    new_level();
    sfx_ok();
}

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
    difficulty = 1;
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
        int input, fire_held, fire_edge, combo;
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
            if (sound_timer_g == 0) {
                ay_tone(0, 0, 0);
                ay_noise(16, 0);
            }
        }
        if (!paused)
            frame_no++;
        combo = 0;
        if (control_joystick_mode && fire_held
            && input_down_held)
            combo = 1;
        if (game_state == 0) {
            demo_t++;
            if ((demo_t % 30) == 0)
                text_line(7, (demo_t / 30) & 1
                          ? "FOGO:JOYSTICK" : "M:TECLADO");
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                difficulty++;
                if (difficulty > 3)
                    difficulty = 1;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev_g = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                setup_title();
            }
        } else if (game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == 'X') {
                setup_title();
            }
        } else {
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused) text_left(1, "PAUSA"); else draw_hud();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                if (paused) text_left(1, "PAUSA"); else draw_hud();
            } else if (!paused) {
                play_step(input, fire_edge);
            }
            combo_prev = combo;
        }
        prev_input = input;
        poll_input();
        pending_ev = ev_char;
        frame_wait();
    }
    return 0;
}
