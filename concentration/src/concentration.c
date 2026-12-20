/*
 * CONCENTRATION MC-1000 - conversao
 * ---------------------------------
 * TROCA DECLARADA: Super Mario 64 nao teve
 * edicao ZX81 (Nintendo, 1996, Nintendo 64);
 * entrou CONCENTRATION (International
 * Publishing & Software, ZX81, 1982), o jogo
 * da memoria de pares. Detalhe no comentario
 * do programa.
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
 * CONCENTRATION (ZX81, International Publishing
 * & Software, 1982), confirmado nas descricoes
 * publicas (lista de jogos ZX81; catalogo
 * World of Spectrum: "Concentration. Memory
 * game. ZX81"): o classico jogo da memoria -
 * cartas viradas para baixo, virar duas por
 * vez, par igual fica e joga de novo, par
 * diferente desvira e passa a vez; quem junta
 * mais pares vence.
 * TROCA DECLARADA: o jogo pedido era Super
 * Mario 64, mas nao se confirmou edicao ZX81
 * dele nas descricoes publicas: e da Nintendo,
 * lancado em 1996 para o Nintendo 64, sem
 * nenhuma edicao Sinclair. No lugar entrou
 * CONCENTRATION, classico ZX81 confirmado.
 * Nao havia pasta concentration entre os 256
 * jogos ja convertidos (sequencias 01-64) nem
 * entre os outros da sequencia 65 no momento
 * da reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 65 antes de codar - a pasta foi
 * reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo ou
 * desenho original foi copiado. Os desenhos
 * dos 18 simbolos sao proprios.
 * Adaptacoes declaradas: tabuleiros 4x3, 4x4,
 * 6x4 e 6x6 nas 4 dificuldades (D no titulo;
 * o tabuleiro cresce a cada nivel), adversario
 * do computador com memoria imperfeita (mais
 * forte nas dificuldades altas) ou 2 jogadores
 * no mesmo controle (T no titulo), par vale
 * 100, bonus de tempo do tabuleiro para quem
 * vence, espiada B (so teclado) mostra tudo
 * por instantes e custa 50. Virar duas, par
 * fica e joga de novo, diferente desvira e
 * passa a vez e mais pares vence sao do
 * original descrito.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 65 do conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz direta pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental (so a carta, o cursor e o placar
 * que mudam), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1).
 * Tres versoes: CG6 colorida 128x192/4 cores
 * ($80=$98), fiel RG6/HGR mono 256x192
 * ($80=$9E) e blocos SG6 64x48 ($80=$60, letras
 * de bloco; A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80
 * miscompila).
 */
#define MAXC 36
int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim do tabuleiro */
int start_level, paused, frame_no, demo_t;
int score, score2, lives, level, bonus;
int cols, rows, ncads, pairs_total;
int pairs1, pairs2, matched_pairs;
int moves, matches, mismatches, cpu_moves;
int cursor, turn, mode2p;
int flip1, flip2, resolve_timer, peek_timer;
int hints, levels_done, wins1, wins2;
unsigned char card_sym[MAXC];
unsigned char card_state[MAXC];  /* 0 baixo 1 cima 2 par */
unsigned char seen[MAXC];
static int prev_input, last_hud, cpu_timer;
static unsigned int rng_state;
static char msg[20];

/* desenhos proprios dos 18 simbolos, 5x5 */
static const unsigned char sym_pat[18][5] = {
    {4,31,14,10,17},  /* estrela */
    {10,31,31,14,4},  /* coracao */
    {4,14,31,14,4},   /* diamante */
    {4,4,31,4,4},     /* cruz */
    {14,17,17,17,14}, /* circulo */
    {31,17,17,17,31}, /* quadrado */
    {4,14,14,31,31},  /* triangulo */
    {7,14,28,14,7},   /* lua */
    {21,14,31,14,21}, /* sol */
    {14,17,14,4,7},   /* chave */
    {4,4,21,14,4},    /* ancora */
    {17,17,31,31,31}, /* coroa */
    {7,14,31,7,14},   /* raio */
    {4,14,31,31,14},  /* gota */
    {3,7,14,28,16},   /* folha */
    {14,31,31,31,14}, /* olho */
    {4,14,14,31,4},   /* sino */
    {9,26,31,26,9}    /* peixe */
};
static const unsigned char sym_col[6] = {3,2,0,3,2,0};

static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    lives = pairs_total - matched_pairs;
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
static int eff_size(void)
{
    int e = start_level + level - 1;
    if (e > 4)
        e = 4;
    return e;
}
static int cpu_skill(void)
{
    static const unsigned char sk[4] = {30, 55, 75, 95};
    int s = sk[start_level - 1] + (level - 1) * 5;
    if (s > 98)
        s = 98;
    return s;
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
static int card_w(void)
{
#ifdef SG6
    return cols > 4 ? 10 : 14;
#else
    return cols > 4 ? 19 : 28;
#endif
}
static int card_h(void)
{
#ifdef SG6
    return rows > 4 ? 5 : rows > 3 ? 8 : 11;
#else
    return rows > 4 ? 20 : rows > 3 ? 30 : 40;
#endif
}
static int board_x0(void)
{
#ifdef SG6
    return (64 - cols * card_w()) / 2;
#else
    return (128 - cols * card_w()) / 2;
#endif
}
static int board_y0(void)
{
#ifdef SG6
    return 7;
#else
    return 27;
#endif
}
static void draw_card(int i)
{
    int x = board_x0() + (i % cols) * card_w();
    int y = board_y0() + (i / cols) * card_h();
    int w = card_w(), h = card_h();
    int st = card_state[i];
    int face = st;
    unsigned char bg, fg, bd;
    int r, col, sc, sx, sy;
    if (peek_timer > 0 && st == 0)
        face = 1;
    if (st == 2) {
        bg = C_KNOWN;
#ifdef MONO
        fg = 1;
#else
        fg = C_TXT;
#endif
    } else if (face == 1) {
        bg = C_TILE;
#ifdef MONO
        fg = 0;
#elif defined(SG6)
        fg = C_BOARD;
#else
        fg = sym_col[card_sym[i] % 6];
#endif
    } else {
        bg = C_BOARD;
        fg = C_TXT;
#ifdef MONO
        fg = 0;
#endif
    }
    nrect(x, y, w - 1, h - 1, bg);
#ifdef MONO
    if (face == 1 && st != 2) {
        nrect(x, y, w - 1, 1, fg);
        nrect(x, y + h - 2, w - 1, 1, fg);
        nrect(x, y, 1, h - 1, fg);
        nrect(x + w - 2, y, 1, h - 1, fg);
    }
#endif
    if (face == 1 || st == 2) {
#ifdef SG6
        sc = 1;
        sx = x + (w - 6) / 2;
        sy = y + (h - 6) / 2;
        if (sy < y)
            sy = y;
#else
        sc = w > 20 ? 4 : 3;
        if (h < 24)
            sc = 3;
        sx = x + (w - 1 - 5 * sc) / 2;
        sy = y + (h - 1 - 5 * sc) / 2;
#endif
        for (r = 0; r < 5; r++)
            for (col = 0; col < 5; col++)
                if (sym_pat[card_sym[i]][r] & (16 >> col))
                    nrect(sx + col * sc, sy + r * sc, sc, sc,
                          fg);
    } else {
        /* verso: moldura interna e interrogação */
#ifdef SG6
        nrect(x + w / 2 - 2, y + h / 2 - 1, 1, 1, fg);
        nrect(x + w / 2, y + h / 2 - 1, 1, 1, fg);
        nrect(x + w / 2 - 1, y + h / 2, 1, 1, fg);
        nrect(x + w / 2 - 2, y + h / 2 + 1, 1, 1, fg);
        nrect(x + w / 2, y + h / 2 + 1, 1, 1, fg);
#else
        nrect(x + 2, y + 2, w - 5, 1, fg);
        nrect(x + 2, y + h - 4, w - 5, 1, fg);
        nrect(x + 2, y + 2, 1, h - 5, fg);
        nrect(x + w - 4, y + 2, 1, h - 5, fg);
        draw_text_xy(x + (w - 4) / 2, y + (h - 6) / 2,
                     "?", fg, 1);
#endif
    }
    if (i == cursor && game_state != 1) {
#ifdef MONO
        bd = bg ? 0 : 1;
#else
        bd = C_SEL;
#endif
        nrect(x, y, w - 1, 1, bd);
        nrect(x, y + h - 2, w - 1, 1, bd);
        nrect(x, y, 1, h - 1, bd);
        nrect(x + w - 2, y, 1, h - 1, bd);
    }
}
static void draw_board(void)
{
    int i;
    for (i = 0; i < ncads; i++)
        draw_card(i);
}
static int hud_sig(void)
{
    return score + score2 * 3 + pairs1 * 7 + pairs2 * 11
        + moves * 13 + turn * 17 + bonus / 10
        + paused * 19 + level * 23 + matched_pairs * 29;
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
    scat(buf, " PAR ");
    scat_num(buf, "", pairs1);
    scat(buf, "-");
    scat_num(buf, "", pairs2);
    txt2(2, 0, buf);
    buf[0] = 0;
    scat(buf, "VEZ ");
    scat(buf, turn == 0 ? "P1" : mode2p ? "P2" : "CPU");
    scat(buf, " MOV ");
    scat_num(buf, "", moves);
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
        scat(buf, "PARES ");
        scat_num(buf, "", matched_pairs);
        scat(buf, "/");
        scat_num(buf, "", pairs_total);
    }
    txt2(160, 45, buf);
#ifndef SG6
    if (game_state == 3)
        txt2(176, 45, "M NIVEL X TITULO");
    else if (game_state == 0)
        txt2(176, 45, "D TAB T MODO H");
    else
        txt2(176, 45, "5 6 7 8 M VIRA");
#endif
}
static void draw_all(void)
{
    clear_screen();
    draw_hud();
    draw_board();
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
    draw_head("CONCENTRATION", "ZX81");
    draw_board();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NIV");
    scat_num(buf, "", start_level);
    scat(buf, mode2p ? " 2JOG" : " CPU");
    scat(buf, " M FOGO");
    txt2(166, 45, buf);
}
static const char *help_lines[5] = {
    "VIRE DUAS CARTAS", "PAR FICA E REPETE",
    "ERRO PASSA A VEZ", "MAIS PARES VENCE",
    "B ESPIA POR 50"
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
static void setup_board(void)
{
    int i, j, tmp, e = eff_size();
    if (e == 1) { cols = 4; rows = 3; }
    else if (e == 2) { cols = 4; rows = 4; }
    else if (e == 3) { cols = 6; rows = 4; }
    else { cols = 6; rows = 6; }
    ncads = cols * rows;
    pairs_total = ncads / 2;
    for (i = 0; i < ncads; i++)
        card_sym[i] = (unsigned char)(i / 2);
    for (i = ncads - 1; i > 0; i--) {
        j = rnd() % (i + 1);
        tmp = card_sym[i];
        card_sym[i] = card_sym[j];
        card_sym[j] = (unsigned char)tmp;
    }
    for (i = 0; i < MAXC; i++) {
        card_state[i] = 0;
        seen[i] = 0;
    }
    pairs1 = 0;
    pairs2 = 0;
    matched_pairs = 0;
    moves = 0;
    flip1 = -1;
    flip2 = -1;
    resolve_timer = 0;
    peek_timer = 0;
    cursor = 0;
    turn = (level % 2 == 0) ? 1 : 0;
    bonus = pairs_total * 50;
    cpu_timer = 30;
    mirror_score();
}
static void win_board(void)
{
    levels_done++;
    if (pairs1 > pairs2) {
        wins1++;
        score += bonus;
        set_msg("P1 VENCEU");
    } else if (pairs2 > pairs1) {
        wins2++;
        score2 += bonus;
        set_msg(mode2p ? "P2 VENCEU" : "CPU VENCEU");
    } else {
        set_msg("EMPATE");
    }
    bonus = 0;
    game_state = 3;
    sfx_fanfare();
    mirror_score();
    draw_hud();
    draw_panel_msg();
}
static void flip_card(int i)
{
    if (game_state != 2 || resolve_timer > 0
        || peek_timer > 0)
        return;
    if (i < 0 || i >= ncads || card_state[i] != 0)
        return;
    if (i == flip1)
        return;
    card_state[i] = 1;
    seen[i] = 1;
    draw_card(i);
    tone_short(192);
    if (flip1 < 0) {
        flip1 = i;
        set_msg("ESCOLHA OUTRA");
        draw_panel_msg();
        return;
    }
    flip2 = i;
    moves++;
    if (card_sym[flip1] == card_sym[flip2]) {
        card_state[flip1] = 2;
        card_state[flip2] = 2;
        matched_pairs++;
        matches++;
        if (turn == 0) {
            pairs1++;
            score += 100;
        } else {
            pairs2++;
            score2 += 100;
        }
        set_msg("PAR! JOGA DE NOVO");
        sfx_ok();
        draw_card(flip1);
        draw_card(flip2);
        flip1 = -1;
        flip2 = -1;
        mirror_score();
        if (matched_pairs >= pairs_total) {
            win_board();
            return;
        }
        draw_hud();
        draw_panel_msg();
    } else {
        mismatches++;
        set_msg("NAO E PAR");
        sfx_bad();
        resolve_timer = 35;
        draw_hud();
        draw_panel_msg();
    }
}
static void resolve_mismatch(void)
{
    int a = flip1, b = flip2;
    /* a CPU esquece parte do que viu (memoria imperfeita) */
    if (turn == 1 && !mode2p) {
        if (rnd() % 100 >= cpu_skill())
            seen[a] = 0;
        if (rnd() % 100 >= cpu_skill())
            seen[b] = 0;
    }
    card_state[a] = 0;
    card_state[b] = 0;
    flip1 = -1;
    flip2 = -1;
    turn = turn ? 0 : 1;
    cpu_timer = 25;
    set_msg(turn == 0 ? "VEZ DO P1"
            : mode2p ? "VEZ DO P2" : "VEZ DA CPU");
    draw_card(a);
    draw_card(b);
    if (cursor == a || cursor == b)
        draw_card(cursor);
    mirror_score();
    draw_hud();
    draw_panel_msg();
}
static int cpu_pick_first(void)
{
    int i, j, k, tries;
    if (rnd() % 100 < cpu_skill()) {
        for (i = 0; i < ncads; i++) {
            if (card_state[i] != 0 || !seen[i])
                continue;
            for (j = i + 1; j < ncads; j++)
                if (card_state[j] == 0 && seen[j]
                    && card_sym[j] == card_sym[i])
                    return i;
        }
    }
    for (tries = 0; tries < 24; tries++) {
        k = rnd() % ncads;
        if (card_state[k] == 0 && !seen[k])
            return k;
    }
    for (i = 0; i < ncads; i++)
        if (card_state[i] == 0)
            return i;
    return -1;
}
static int cpu_pick_second(void)
{
    int i, k, tries;
    if (rnd() % 100 < cpu_skill()) {
        for (i = 0; i < ncads; i++)
            if (i != flip1 && card_state[i] == 0 && seen[i]
                && card_sym[i] == card_sym[flip1])
                return i;
    }
    for (tries = 0; tries < 24; tries++) {
        k = rnd() % ncads;
        if (k != flip1 && card_state[k] == 0)
            return k;
    }
    for (i = 0; i < ncads; i++)
        if (i != flip1 && card_state[i] == 0)
            return i;
    return -1;
}
static void cpu_step(void)
{
    int pick, old;
    if (cpu_timer > 0) {
        cpu_timer--;
        return;
    }
    pick = flip1 < 0 ? cpu_pick_first() : cpu_pick_second();
    if (pick < 0)
        return;
    old = cursor;
    cursor = pick;
    draw_card(old);
    cpu_moves++;
    cpu_timer = 25;
    flip_card(pick);
}
static void use_peek(void)
{
    if (game_state != 2 || turn != 0 || flip1 >= 0
        || resolve_timer > 0 || peek_timer > 0)
        return;
    hints++;
    score -= 50;
    if (score < 0)
        score = 0;
    peek_timer = 45;
    set_msg("ESPIADA");
    sfx_ok();
    draw_board();
    draw_hud();
    draw_panel_msg();
}
static void move_cursor(int dx, int dy)
{
    int old = cursor, x, y, tries;
    for (tries = 0; tries < ncads; tries++) {
        x = cursor % cols;
        y = cursor / cols;
        x += dx;
        y += dy;
        if (x >= cols) x = 0;
        if (x < 0) x = cols - 1;
        if (y >= rows) y = 0;
        if (y < 0) y = rows - 1;
        cursor = y * cols + x;
        if (card_state[cursor] != 2)
            break;
    }
    if (cursor != old) {
        draw_card(old);
        draw_card(cursor);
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
    if (cursor >= ncads)
        cursor = 0;
    draw_card(old);
    draw_card(cursor);
}
static void update_game(int input, int pressed, int fire_edge)
{
    if (turn == 1 && !mode2p)
        return;
    if (resolve_timer > 0 || peek_timer > 0)
        return;
    if (fire_edge)
        flip_card(cursor);
    else if (pressed & MOVE_LEFT)
        move_cursor(-1, 0);
    else if (pressed & MOVE_RIGHT)
        move_cursor(1, 0);
    else if (pressed & MOVE_UP)
        move_cursor(0, -1);
    else if (pressed & MOVE_DOWN)
        move_cursor(0, 1);
    prev_input = input;
}
static void reset_all(int state)
{
    int i, mate;
    game_state = state;
    paused = 0;
    score = 0;
    score2 = 0;
    level = 1;
    matches = 0;
    mismatches = 0;
    cpu_moves = 0;
    hints = 0;
    levels_done = 0;
    wins1 = 0;
    wins2 = 0;
    demo_t = 0;
    prev_input = 0;
    rng_state = 12345U + (unsigned int)frame_no;
    setup_board();
    turn = 0;
    if (state == 0) {
        /* titulo: um par de amostra virado */
        mate = -1;
        for (i = 1; i < ncads; i++)
            if (card_sym[i] == card_sym[0])
                mate = i;
        card_state[0] = 1;
        if (mate > 0)
            card_state[mate] = 1;
    }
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
static void next_level(void)
{
    level++;
    game_state = 2;
    paused = 0;
    setup_board();
    set_msg(turn == 0 ? "VEZ DO P1"
            : mode2p ? "VEZ DO P2" : "VEZ DA CPU");
    mirror_score();
    draw_all();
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
    start_level = 1;
    mode2p = 0;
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
            if ((frame_no % 14) == 0)
                demo_t++;
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_level++;
                if (start_level > 4)
                    start_level = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'T') {
                mode2p = mode2p ? 0 : 1;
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
            if (ev_char == 'X') {
                setup_title();
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\') {
                next_level();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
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
                if (!control_joystick_mode
                    && ev_char == 'B' && turn == 0)
                    use_peek();
                if (game_state == 2) {
                    if ((frame_no % 15) == 0 && bonus > 0)
                        bonus--;
                    if (resolve_timer > 0) {
                        resolve_timer--;
                        if (resolve_timer == 0)
                            resolve_mismatch();
                    } else if (peek_timer > 0) {
                        peek_timer--;
                        if (peek_timer == 0)
                            draw_board();
                    } else if (turn == 1 && !mode2p) {
                        cpu_step();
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
