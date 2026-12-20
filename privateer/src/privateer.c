/*
 * PRIVATEER MC-1000 - conversao
 * --------------------------------------
 * TROCA DECLARADA: Elden Ring nao teve
 * edicao ZX81 confirmada (FromSoftware,
 * 2022, PC/consoles); entrou PRIVATEER
 * (MC Lothlorien, ZX81, 1983), canhoneira
 * britanica cacando corsarios em tres
 * fases. Detalhe no comentario do programa.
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
 * PRIVATEER (ZX81, MC Lothlorien, 1983),
 * confirmado nas descricoes publicas (lista
 * de jogos ZX81; catalogos da editora): voce
 * comanda uma canhoneira britanica cacando
 * corsarios franceses em tres fases. Fase 1:
 * silenciar a bateria costeira no penhasco,
 * escolhendo elevacao do tiro e atraso da
 * espoleta, com a trajetoria desenhada.
 * Fase 2: manobrar ate ficar no alcance de
 * cada corsario e manter a posicao por uns
 * segundos, com vento variando a cada
 * encontro; sao cinco corsarios. Fase 3: o
 * duelo final no horizonte - o corsario
 * atira sem parar e voce so responde quando
 * o imediato avisa que os canhoes estao
 * prontos, mirando nas posicoes 1 a 9.
 * TROCA DECLARADA: o jogo pedido era Elden
 * Ring, mas nao se confirmou edicao ZX81
 * dele nas descricoes publicas: e da
 * FromSoftware, lancado em 2022 para PC e
 * consoles modernos, sem nenhuma edicao
 * Sinclair (so demakes de fas para outras
 * maquinas). No lugar entrou PRIVATEER,
 * classico ZX81 confirmado e ainda nao
 * convertido. Nao havia pasta privateer
 * entre os 268 jogos ja convertidos
 * (sequencias 01-67) nem entre os outros da
 * sequencia 68 no momento da reserva,
 * conferido em jogos-zx81-mc1000-github/
 * repo/ e na pasta da sequencia 68 antes de
 * codar - a pasta foi reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo,
 * texto ou desenho original foi copiado.
 * Adaptacoes declaradas: a distancia da
 * bateria e mostrada em jardas para a
 * elevacao ser ajustavel sem chute cego (o
 * atraso da espoleta corrige o alcance);
 * manter alcance na fase 2 e uma barra que
 * enche; a mira 1-9 da fase 3 anda com
 * esquerda/direita (teclas 1-9 tambem
 * miram no teclado). Tres fases, elevacao e
 * atraso, cinco corsarios, vento, canhoes
 * que precisam recarregar e mira 1-9 sao do
 * original descrito.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 68 do conjunto ZX 81 - MC 1000.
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
int game_state; /*0 titulo 1 ajuda 2 bateria 3 caca 4 duelo 5 fim*/
int paused, frame_no, demo_t;
int difficulty, hull, score, win_flag;
int elevation, fuse_delay, dist_yards, battery_hp, shots;
int ship_x, ship_y, priv_x, priv_y, priv_dir;
int caught, hold_t, wind, priv_move_t;
int aim, priv_pos, guns_ready, reload_t, enemy_hp, enemy_t;
static int prev_input, move_repeat;
static unsigned int rng_state;
static char msg[20];

static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)caught;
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
static int absi(int v) { return v < 0 ? -v : v; }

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

/* navio proprio: casco, mastro e vela */
static void draw_ship(int x, int y, unsigned char c,
                      unsigned char sail)
{
    rect(x, y + 8, 16, 4, c);
    rect(x + 2, y + 12, 12, 3, c);
    rect(x + 7, y - 6, 2, 14, c);
    rect(x + 9, y - 5, 6, 8, sail);
    rect(x + 1, y - 4, 5, 6, sail);
}
static void erase_ship(int x, int y)
{
    rect(x, y - 6, 16, 21, C_BG);
}

static void draw_hud(void)
{
    char buf[24];
    scopy(buf, "CASCO");
    scat_num(buf, " ", hull);
    scat(buf, " PTS");
    scat_num(buf, " ", score);
    text_left(0, buf);
}

static void draw_title(void)
{
    char buf[24];
    clear_screen();
    text_line(0, "PRIVATEER");
    text_line(1, "CACA AOS");
    text_line(2, "CORSARIOS");
#ifdef SG6
    rect_el(8, 34, 48, 2, C_TXT);
#else
    rect(8, 136, 112, 4, C_TXT);
#endif
    draw_ship(24, 104, C_WAG, C_CANVAS);
    draw_ship(84, 104, C_SEL, C_TXT);
    scopy(buf, "D:NIVEL ");
    scat_num(buf, "", difficulty);
    text_line(8, buf);
    text_line(9, "H:AJUDA");
    text_line(10, "M:TECLADO");
    text_line(11, "FOGO:JOYSTICK");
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
    text_line(1, "1:BATERIA NO");
    text_line(2, "PENHASCO");
    text_line(3, "CIMA:ELEVACAO");
    text_line(4, "ESQ:ATRASO");
    text_line(5, "2:CHEGE PERTO");
    text_line(6, "E SEGURE O");
    text_line(7, "ALCANCE X5");
    text_line(8, "3:DUELO:MIRA");
    text_line(9, "1-9, FOGO SO");
    text_line(10, "COM CANHAO OK");
    text_line(11, "M:VOLTA");
}

/* ---------- fase 1: bateria costeira ---------- */
static void draw_battery_scene(void)
{
    clear_screen();
    draw_hud();
    /* penhasco a esquerda, bateria no topo */
    rect(0, 64, 28, 80, C_GND);
    rect(0, 56, 20, 8, C_GND);
    rect(4, 44, 14, 10, C_SEL);
    rect(16, 47, 12, 3, C_TXT);
    /* mar e canhoneira a direita */
    rect(28, 140, 100, 4, C_TXT);
    draw_ship(96, 120, C_WAG, C_CANVAS);
    text_line(10, msg);
}

static void draw_battery_hud(void)
{
    char buf[24];
    draw_hud();
    scopy(buf, "DIST");
    scat_num(buf, " ", dist_yards);
    scat(buf, " BAT");
    scat_num(buf, " ", battery_hp);
    text_left(1, buf);
    scopy(buf, "ELEV");
    scat_num(buf, " ", elevation);
    scat(buf, " ATR");
    scat_num(buf, " ", fuse_delay);
    text_left(2, buf);
    text_line(10, msg);
    text_line(11, "FOGO:ATIRA");
}

static void draw_battery_elev(void)
{
    char buf[24];
    scopy(buf, "ELEV");
    scat_num(buf, " ", elevation);
    scat(buf, " ATR");
    scat_num(buf, " ", fuse_delay);
    text_left(2, buf);
}

static void start_battery(void)
{
    game_state = 2;
    dist_yards = 45 + (rnd() % 40);
    battery_hp = 2 + difficulty;
    elevation = 30;
    fuse_delay = 5;
    shots = 0;
    set_msg("SILENCIE A BAT");
    draw_battery_scene();
    draw_battery_hud();
}

static void end_game(int win)
{
    char buf[24];
    win_flag = win;
    if (win)
        score += hull * 50;
    mirror_score();
    game_state = 5;
    clear_screen();
    text_line(0, win ? "GLORIA!" : "AFUNDOU");
    draw_ship(56, 72, win ? C_WAG : C_SEL, C_CANVAS);
    scopy(buf, "CORSARIOS:");
    scat_num(buf, "", caught);
    text_line(8, buf);
    scopy(buf, "PONTOS:");
    scat_num(buf, "", score);
    text_line(9, buf);
    text_line(11, "FOGO:TITULO");
    if (win)
        sfx_fanfare();
    else
        sfx_doom();
}

static void fire_battery(void)
{
    int reach, err, i, x, y;
    shots++;
    reach = elevation + (fuse_delay - 5) * 3;
    err = reach - dist_yards;
    /* trajetoria desenhada da canhoneira ao penhasco */
    for (i = 0; i <= 10; i++) {
        x = 100 - i * 8;
        y = 116 - i * 6 - (i * (10 - i)) / 2;
        if (y < 20) y = 20;
        rect(x, y, 3, 3, C_SUN);
    }
    sfx_bad();
    for (i = 0; i <= 10; i++) {
        x = 100 - i * 8;
        y = 116 - i * 6 - (i * (10 - i)) / 2;
        if (y < 20) y = 20;
        rect(x, y, 3, 3, C_BG);
    }
    if (absi(err) <= 3) {
        battery_hp--;
        score += 100;
        set_msg("ACERTOU!");
        tone_short(160);
        if (battery_hp <= 0) {
            score += 200;
            mirror_score();
            draw_battery_scene();
            draw_battery_hud();
            set_msg("BATERIA CALADA");
            /* segue para a caca */
            game_state = 3;
            caught = 0;
            hold_t = 0;
            wind = (rnd() % 3) - 1;
            ship_x = 16; ship_y = 40;
            priv_x = 88; priv_y = 120;
            priv_dir = 1;
            priv_move_t = 0;
            clear_screen();
            draw_hud();
            draw_ship(ship_x, ship_y, C_WAG, C_CANVAS);
            draw_ship(priv_x, priv_y, C_SEL, C_TXT);
            text_line(10, "CHEGE PERTO");
            text_line(11, "SEGURE ALCANCE");
            sfx_ok();
            return;
        }
    } else if (err < 0) {
        set_msg("CURTO!");
        hull--;
    } else {
        set_msg("LONGO!");
        hull--;
    }
    mirror_score();
    if (hull <= 0) {
        end_game(0);
        return;
    }
    draw_battery_scene();
    draw_battery_hud();
}

/* ---------- fase 2: caca aos cinco corsarios ---------- */
static void draw_hunt_hud(void)
{
    char buf[24];
    draw_hud();
    scopy(buf, "CORSARIO");
    scat_num(buf, " ", caught + 1);
    scat(buf, "/5 VENTO");
    scat_num(buf, " ", wind);
    text_left(1, buf);
    /* barra de alcance */
#ifdef SG6
    rect_el(4, 44, 56, 3, C_BG);
    if (hold_t > 0)
        rect_el(4, 44, hold_t * 56 / 30, 3, C_GND);
#else
    rect(8, 176, 112, 8, C_BG);
    if (hold_t > 0)
        rect(8, 176, hold_t * 112 / 30, 8, C_GND);
#endif
}

static void next_privateer(void)
{
    caught++;
    score += 150;
    hold_t = 0;
    mirror_score();
    if (caught >= 5) {
        /* fase 3: duelo no horizonte */
        game_state = 4;
        enemy_hp = 2 + difficulty;
        priv_pos = 1 + (rnd() % 9);
        aim = 5;
        guns_ready = 0;
        reload_t = 0;
        enemy_t = 0;
        set_msg("DUELO FINAL");
        clear_screen();
        draw_hud();
        rect(0, 96, 128, 4, C_TXT);
        draw_ship(8 + (priv_pos - 1) * 12, 76,
                  C_SEL, C_TXT);
        text_line(10, msg);
        text_line(11, "MIRA:ESQ/DIR");
        sfx_ok();
        return;
    }
    wind = (rnd() % 3) - 1;
    erase_ship(priv_x, priv_y);
    priv_x = 16 + (rnd() % 6) * 16;
    priv_y = 104 + (rnd() % 3) * 16;
    if (absi(priv_x - ship_x) < 32)
        priv_x = priv_x < 64 ? priv_x + 48 : priv_x - 48;
    priv_dir = (rnd() & 1) ? 1 : -1;
    draw_ship(priv_x, priv_y, C_SEL, C_TXT);
    draw_hunt_hud();
    text_line(10, "ALCANCE OK!");
    sfx_ok();
}

static void hunt_step(int input)
{
    int ox = ship_x, oy = ship_y;
    int dx, dy, in_range;
    if (input & MOVE_LEFT) ship_x -= 4;
    if (input & MOVE_RIGHT) ship_x += 4;
    if (input & MOVE_UP) ship_y -= 4;
    if (input & MOVE_DOWN) ship_y += 4;
    ship_x = clampi(ship_x, 4, 108);
    ship_y = clampi(ship_y, 36, 152);
    if (ship_x != ox || ship_y != oy) {
        erase_ship(ox, oy);
        draw_ship(ship_x, ship_y, C_WAG, C_CANVAS);
    }
    /* corsario navega de um lado a outro */
    priv_move_t++;
    if (priv_move_t >= 40 - difficulty * 5) {
        int px = priv_x;
        priv_move_t = 0;
        priv_x += priv_dir * 4;
        if (priv_x < 8 || priv_x > 104)
            priv_dir = -priv_dir;
        priv_x = clampi(priv_x, 8, 104);
        erase_ship(px, priv_y);
        draw_ship(priv_x, priv_y, C_SEL, C_TXT);
        /* vento empurra a canhoneira */
        if (wind != 0) {
            ox = ship_x; oy = ship_y;
            ship_x = clampi(ship_x + wind * 2, 4, 108);
            if (ship_x != ox) {
                erase_ship(ox, oy);
                draw_ship(ship_x, ship_y, C_WAG, C_CANVAS);
            }
        }
    }
    dx = absi(ship_x - priv_x);
    dy = absi(ship_y - priv_y);
    in_range = 0;
    if (dx <= 24 && dy <= 24)
        in_range = 1;
    if (dx <= 8 && dy <= 8) {
        /* colisao: casco sofre e afasta */
        hull--;
        hold_t = 0;
        erase_ship(ship_x, ship_y);
        ship_y = clampi(ship_y - 24, 36, 152);
        draw_ship(ship_x, ship_y, C_WAG, C_CANVAS);
        draw_hunt_hud();
        text_line(10, "COLISAO!");
        sfx_bad();
        if (hull <= 0)
            end_game(0);
        return;
    }
    if (in_range) {
        hold_t++;
        if ((hold_t % 10) == 0)
            draw_hunt_hud();
        if (hold_t >= 30) {
            next_privateer();
            return;
        }
    } else if (hold_t > 0) {
        hold_t -= 2;
        if (hold_t < 0) hold_t = 0;
        if ((frame_no % 10) == 0)
            draw_hunt_hud();
    }
}

/* ---------- fase 3: duelo no horizonte ---------- */
static void draw_duel(void)
{
    char buf[24];
    int i;
    draw_hud();
    scopy(buf, "INIMIGO");
    scat_num(buf, " ", enemy_hp);
    scat(buf, " MIRA");
    scat_num(buf, " ", aim);
    text_left(1, buf);
    /* regua de mira 1-9 */
    for (i = 1; i <= 9; i++) {
        int x = 8 + (i - 1) * 12;
        rect(x, 104, 10, 4, i == aim ? C_SEL : C_TXT);
    }
    text_line(10, msg);
    text_line(11, guns_ready ? "CANHAO OK:FOGO"
                             : "RECARREGANDO");
}

static void draw_duel_aim(void)
{
    char buf[24];
    int i;
    scopy(buf, "INIMIGO");
    scat_num(buf, " ", enemy_hp);
    scat(buf, " MIRA");
    scat_num(buf, " ", aim);
    text_left(1, buf);
    for (i = 1; i <= 9; i++) {
        int x = 8 + (i - 1) * 12;
        rect(x, 104, 10, 4, i == aim ? C_SEL : C_TXT);
    }
}

static void duel_step(void)
{
    if (!guns_ready) {
        reload_t++;
        if (reload_t >= 45) {
            guns_ready = 1;
            set_msg("CANHOES PRONTOS");
            draw_duel();
            tone_short(192);
        }
    }
    enemy_t++;
    if (enemy_t >= 430 - difficulty * 40) {
        enemy_t = 0;
        hull--;
        set_msg("MR BUSH: DANO!");
        draw_duel();
        sfx_bad();
        if (hull <= 0)
            end_game(0);
    }
}

static void fire_duel(void)
{
    if (!guns_ready) {
        set_msg("ESPERE O IMEDIATO");
        draw_duel();
        return;
    }
    guns_ready = 0;
    reload_t = 0;
    sfx_bad();
    if (aim == priv_pos) {
        enemy_hp--;
        score += 200;
        set_msg("ACERTOU O CORSARIO");
        if (enemy_hp <= 0) {
            score += 300;
            mirror_score();
            end_game(1);
            return;
        }
        erase_ship(8 + (priv_pos - 1) * 12, 76);
        priv_pos = 1 + (rnd() % 9);
        draw_ship(8 + (priv_pos - 1) * 12, 76,
                  C_SEL, C_TXT);
    } else {
        set_msg("ERROU A MIRA");
        erase_ship(8 + (priv_pos - 1) * 12, 76);
        priv_pos = clampi(priv_pos + ((rnd() & 1) ? 1 : -1),
                          1, 9);
        draw_ship(8 + (priv_pos - 1) * 12, 76,
                  C_SEL, C_TXT);
    }
    mirror_score();
    draw_duel();
}

static void new_game(void)
{
    rng_state = (unsigned int)(frame_no * 977 + 54321);
    hull = 12 - difficulty * 2;
    score = 0;
    caught = 0;
    win_flag = 0;
    paused = 0;
    mirror_score();
    start_battery();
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
        combo = 0;
        if (control_joystick_mode && fire_held
            && input_down_held)
            combo = 1;
        pressed = input & ~prev_input;
        if (game_state == 0) {
            demo_t++;
            if ((demo_t % 30) == 0)
                text_line(11, (demo_t / 30) & 1
                          ? "FOGO:JOYSTICK" : "OU FOGO DO JOY");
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
                setup_title();
            }
        } else if (game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == 'X') {
                setup_title();
            }
        } else {
            /* fases 2, 3 e 4 */
            prev_input = input;
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                text_line(10, paused ? "PAUSA" : msg);
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                text_line(10, paused ? "PAUSA" : msg);
            } else if (!paused) {
                int dir_input = input
                    & (MOVE_LEFT | MOVE_RIGHT
                       | MOVE_UP | MOVE_DOWN);
                int act = pressed & (MOVE_LEFT | MOVE_RIGHT
                                     | MOVE_UP | MOVE_DOWN);
                int act_repeat = 0;
                if (!act && dir_input) {
                    move_repeat++;
                    if (move_repeat >= 10
                        && ((move_repeat - 10) % 3) == 0) {
                        act = dir_input;
                        act_repeat = 1;
                    }
                } else if (!dir_input) {
                    move_repeat = 0;
                }
                if (game_state == 2) {
                    if (fire_edge && !combo) {
                        fire_battery();
                    } else if (act) {
                        if (act & MOVE_UP)
                            elevation = clampi(elevation + 1,
                                               5, 95);
                        else if (act & MOVE_DOWN)
                            elevation = clampi(elevation - 1,
                                               5, 95);
                        else if ((act & MOVE_LEFT)
                                 && !act_repeat)
                            fuse_delay = clampi(fuse_delay - 1,
                                                1, 9);
                        else if ((act & MOVE_RIGHT)
                                 && !act_repeat)
                            fuse_delay = clampi(fuse_delay + 1,
                                                1, 9);
                        draw_battery_elev();
                        tone_short(320);
                    }
                } else if (game_state == 3) {
                    if ((frame_no % 2) == 0)
                        hunt_step(dir_input);
                } else if (game_state == 4) {
                    if (!control_joystick_mode
                        && ev_char >= '1' && ev_char <= '9') {
                        aim = ev_char - '0';
                        draw_duel_aim();
                    } else if (fire_edge && !combo) {
                        fire_duel();
                    } else if ((act & MOVE_LEFT)
                               && !act_repeat) {
                        aim = clampi(aim - 1, 1, 9);
                        draw_duel_aim();
                        tone_short(320);
                    } else if ((act & MOVE_RIGHT)
                               && !act_repeat) {
                        aim = clampi(aim + 1, 1, 9);
                        draw_duel_aim();
                        tone_short(256);
                    }
                    if (game_state == 4)
                        duel_step();
                }
            }
            combo_prev = combo;
        }
        if (game_state < 2 || game_state > 4)
            prev_input = input;
        poll_input();
        pending_ev = ev_char;
        frame_wait();
    }
    return 0;
}
