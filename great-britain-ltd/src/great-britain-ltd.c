/*
 * GREAT BRITAIN LTD MC-1000 - conversao
 * --------------------------------------
 * TROCA DECLARADA: Minecraft nao teve edicao
 * ZX81 confirmada (Mojang, 2011, PC); entrou
 * GREAT BRITAIN LTD (Simon W. Hessel, ZX81,
 * 1982), simulacao de governo: impostos,
 * beneficios, reformas e eleicao a cada
 * 5 anos. Detalhe no comentario do programa.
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
 * GREAT BRITAIN LTD (ZX81, Simon W. Hessel,
 * 1982), confirmado nas descricoes publicas
 * (lista de jogos ZX81; manual e resenhas da
 * edicao): voce e o primeiro-ministro e
 * chanceler, escolhe o partido e, a cada ano,
 * fixa impostos (renda, IVA, petroleo,
 * tabaco), beneficios e gastos/reformas
 * (saude, escolas, habitacao); inflacao,
 * desemprego, cambio, saldo e popularidade
 * reagem; a cada 5 anos ha eleicao e, com
 * maioria, voce segue por outro mandato.
 * TROCA DECLARADA: o jogo pedido era
 * Minecraft, mas nao se confirmou edicao
 * ZX81 dele nas descricoes publicas: e da
 * Mojang, lancado em 2011 para PC, sem
 * nenhuma edicao Sinclair. No lugar entrou
 * GREAT BRITAIN LTD, classico ZX81
 * confirmado e ainda nao convertido.
 * Nao havia pasta great-britain-ltd entre os
 * 264 jogos ja convertidos (sequencias
 * 01-66) nem entre os outros da sequencia 67
 * no momento da reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta
 * da sequencia 67 antes de codar - a pasta
 * foi reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo,
 * texto ou desenho original foi copiado.
 * Adaptacoes declaradas: o orcamento anual
 * vira 8 alavancas com cursor (4 impostos e
 * 4 gastos, beneficios incluidos); a reforma
 * especialmente importante de cada ano e um
 * dos setores de gasto, destacado com *,
 * e gastar bem nele rende popularidade; a
 * eleicao conta as cadeiras na tela; cada
 * mandato seguinte aperta a economia.
 * Partido, impostos, beneficios, reformas,
 * indicadores, eleicao quinquenal e ficar
 * no poder sao do original descrito.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 67 do conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz direta
 * pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so a
 * linha que muda), quem comeca escolhe
 * teclado/joystick (Q e o baixo do
 * joystick 1). Tres versoes: CG6 colorida
 * 128x192/4 cores ($80=$98), fiel RG6/HGR
 * mono 256x192 ($80=$9E) e blocos SG6 64x48
 * ($80=$60, letras de bloco; A/S global, sem
 * mistura texto+blocos; EMU1000 nao
 * renderiza SG6). Limite duro 16 KB: BSS
 * abaixo de $4000. Sem soma de comparacoes
 * booleanas (sccz80 miscompila).
 */
int game_state;   /* 0 titulo 1 ajuda 2 orcamento 3 eleicao 4 fim */
int paused, frame_no, demo_t;
int party, year, term, years_total;
int popularity, inflation, unemployment, balance, exchange;
int seats, seats_shown, reforms_done, elections_won;
int cursor, reform_sector, score, win_flag;
int lever[8];
static int prev_input, move_repeat;
static unsigned int rng_state;
static char msg[20];

static const char *party_name[4] = {
    "TRABALHISTA", "CONSERVADOR", "LIBERAL", "SOCIAL-DEM"
};
static const char *lever_name[8] = {
    "RENDA", "IVA", "PETROL", "TABACO",
    "SAUDE", "ESCOLA", "HABIT", "BENEF"
};
static const int lever_min[8] = {10,5,0,0,0,0,0,0};
static const int lever_max[8] = {50,30,40,40,100,100,100,100};

static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)term;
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

/* linhas de texto: 12 linhas nas tres versoes.
 * CG6/RG6: escala 2 (glifo 6x10, avanco 8);
 * SG6: mini 3x3 em elementos (avanco 4). */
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

static void draw_parliament(void)
{
    /* desenho proprio: torre do relogio e fachada */
#ifdef SG6
    rect_el(6, 18, 52, 9, 1);
    rect_el(10, 13, 8, 14, 1);
    rect_el(9, 11, 10, 2, 3);
    rect_el(13, 8, 1, 3, 3);
    rect_el(14, 8, 5, 2, 3);
    rect_el(12, 15, 4, 3, 4);
    rect_el(24, 21, 4, 6, 4);
    rect_el(34, 21, 4, 6, 4);
    rect_el(44, 21, 4, 6, 4);
    rect_el(4, 27, 56, 2, 0);
#else
    rect(12, 72, 104, 40, C_TXT);
    rect(20, 52, 16, 60, C_TXT);
    rect(18, 44, 20, 8, C_SEL);
    rect(26, 34, 3, 10, C_SEL);
    rect(29, 34, 12, 6, C_SEL);
    rect(24, 60, 8, 8, C_BG);
    rect(48, 84, 8, 28, C_BG);
    rect(68, 84, 8, 28, C_BG);
    rect(88, 84, 8, 28, C_BG);
    rect(8, 112, 112, 6, C_GND);
#endif
}

static void draw_title(void)
{
    char buf[20];
    clear_screen();
    text_line(0, "GREAT BRITAIN");
    text_line(1, "LTD");
    draw_parliament();
    scopy(buf, "D:");
    scat(buf, party_name[party]);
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
    text_line(1, "VOCE GOVERNA");
    text_line(2, "5 ANOS POR");
    text_line(3, "MANDATO");
    text_line(4, "CIMA/BAIXO:");
    text_line(5, "ALAVANCA");
    text_line(6, "ESQ/DIR:AJUSTA");
    text_line(7, "FOGO:FECHA ANO");
    text_line(8, "* REFORMA DO");
    text_line(9, "ANO: GASTE 60+");
    text_line(10, "VENCA A ELEICAO");
    text_line(11, "M:VOLTA");
}

static void draw_indicators(void)
{
    char buf[20];
    scopy(buf, "ANO");
    scat_num(buf, " ", year);
    scat(buf, "/5 POP");
    scat_num(buf, " ", popularity);
    text_left(0, buf);
    scopy(buf, "INFL");
    scat_num(buf, " ", inflation);
    scat(buf, " DESE");
    scat_num(buf, " ", unemployment);
    text_left(1, buf);
    scopy(buf, "SALDO");
    scat_num(buf, " ", balance);
    text_left(2, buf);
}

static void draw_row(int i)
{
    char buf[20];
    int line = 3 + i;
    int v = lever[i];
    int frac;
    clear_line(line);
    scopy(buf, i == cursor ? ">" : " ");
    scat(buf, lever_name[i]);
    if (i >= 4 && i - 4 == reform_sector)
        scat(buf, "*");
    scat_num(buf, " ", v);
#ifdef SG6
    mini_text(1, line * 4, buf, i == cursor ? C_SEL : C_TXT);
    frac = (v - lever_min[i]) * 18
        / (lever_max[i] - lever_min[i]);
    if (frac > 0)
        rect_el(44, line * 4, frac, 3,
                i < 4 ? C_SEL : C_GND);
#else
    draw_text_xy(2, line * 16 + 3, buf,
                 i == cursor ? C_SEL : C_TXT, 2);
    frac = (v - lever_min[i]) * 36
        / (lever_max[i] - lever_min[i]);
    if (frac > 0)
        rect(88, line * 16 + 4, frac, 8,
             i < 4 ? C_SEL : C_GND);
#endif
}

static void draw_budget(void)
{
    int i;
    clear_screen();
    draw_indicators();
    for (i = 0; i < 8; i++)
        draw_row(i);
    text_line(11, msg);
}

static void new_term(void)
{
    year = 1;
    cursor = 0;
    reform_sector = rnd() & 3;
    lever[0] = 30; lever[1] = 15;
    lever[2] = 20; lever[3] = 20;
    lever[4] = 50; lever[5] = 40;
    lever[6] = 30; lever[7] = 40;
}

static void new_game(void)
{
    rng_state = (unsigned int)(frame_no * 977 + 12345);
    term = 1;
    years_total = 0;
    elections_won = 0;
    reforms_done = 0;
    seats = 0;
    score = 0;
    win_flag = 0;
    if (party == 0) {
        popularity = 48; inflation = 11;
        unemployment = 32; balance = -2000;
    } else if (party == 1) {
        popularity = 55; inflation = 9;
        unemployment = 28; balance = -1000;
    } else if (party == 2) {
        popularity = 52; inflation = 10;
        unemployment = 30; balance = -1500;
    } else {
        popularity = 50; inflation = 10;
        unemployment = 31; balance = -1800;
    }
    exchange = 240 - inflation * 3;
    new_term();
    game_state = 2;
    paused = 0;
    set_msg("FOGO:FECHA ANO");
    mirror_score();
    draw_budget();
    sfx_ok();
}

static void draw_election(void)
{
    char buf[20];
    int frac;
    clear_screen();
    text_line(0, "NOITE DA");
    text_line(1, "ELEICAO");
    draw_parliament();
    scopy(buf, "CADEIRAS ");
    scat_num(buf, "", seats_shown);
    text_line(8, buf);
    text_line(9, "MAIORIA:326");
#ifdef SG6
    frac = seats_shown * 56 / 650;
    if (frac > 0)
        rect_el(4, 40, frac, 3, C_SEL);
    rect_el(4 + 56 * 326 / 650, 39, 1, 5, C_TXT);
#else
    frac = seats_shown * 112 / 650;
    if (frac > 0)
        rect(8, 160, frac, 10, C_SEL);
    rect(8 + 112 * 326 / 650, 158, 2, 14, C_TXT);
#endif
    if (seats_shown >= seats)
        text_line(11, win_flag ? "RE-ELEITO!"
                               : "DERROTA");
}

static void draw_election_count(void)
{
    char buf[20];
    int frac;
    scopy(buf, "CADEIRAS ");
    scat_num(buf, "", seats_shown);
    text_line(8, buf);
#ifdef SG6
    rect_el(4, 40, 56, 3, C_BG);
    frac = seats_shown * 56 / 650;
    if (frac > 0)
        rect_el(4, 40, frac, 3, C_SEL);
    rect_el(4 + 56 * 326 / 650, 39, 1, 5, C_TXT);
#else
    rect(8, 160, 112, 10, C_BG);
    frac = seats_shown * 112 / 650;
    if (frac > 0)
        rect(8, 160, frac, 10, C_SEL);
    rect(8 + 112 * 326 / 650, 158, 2, 14, C_TXT);
#endif
    if (seats_shown >= seats)
        text_line(11, win_flag ? "RE-ELEITO!"
                               : "DERROTA");
}

static void end_year(void)
{
    int revenue, expend, surplus, spend_total;
    int pop_delta;
    revenue = lever[0] * 90 + lever[1] * 70
        + lever[2] * 25 + lever[3] * 15;
    expend = lever[4] * 22 + lever[5] * 16
        + lever[6] * 14 + lever[7] * 28 + 900
        + (term - 1) * 150;
    surplus = revenue - expend;
    balance += surplus;
    spend_total = lever[4] + lever[5]
        + lever[6] + lever[7];
    inflation += (-surplus) / 600
        - (lever[0] - 30) / 5
        + (lever[2] - 20) / 4
        + (rnd() % 3) - 1;
    inflation = clampi(inflation, 0, 30);
    unemployment += (lever[0] + lever[1] - 45) / 6
        - (spend_total - 160) / 20
        + (rnd() % 3) - 1;
    if (inflation > 15)
        unemployment += 2;
    unemployment = clampi(unemployment, 8, 60);
    pop_delta = 1
        + (lever[7] - 40) / 5
        + (lever[4] - 50) / 6
        + (lever[5] - 40) / 6
        + (lever[6] - 30) / 6
        - (lever[0] - 30) / 3
        - (lever[1] - 15) / 2
        - inflation / 4
        - unemployment / 10
        + surplus / 400;
    if (lever[4 + reform_sector] >= 60) {
        pop_delta += 3;
        reforms_done++;
        set_msg("REFORMA APROVADA");
    } else {
        set_msg("ANO FECHADO");
    }
    popularity = clampi(popularity + pop_delta, 5, 95);
    exchange = clampi(240 - inflation * 3
                      + balance / 100, 80, 300);
    years_total++;
    score = years_total * 100 + popularity;
    mirror_score();
    if (year >= 5) {
        int bal_bonus = clampi(balance / 200, -30, 30);
        seats = popularity * 6 - inflation + bal_bonus;
        seats = clampi(seats, 0, 650);
        win_flag = seats >= 326 ? 1 : 0;
        if (win_flag)
            elections_won++;
        score += seats;
        mirror_score();
        seats_shown = 0;
        game_state = 3;
        draw_election();
        if (win_flag)
            sfx_fanfare();
        else
            sfx_doom();
        return;
    }
    year++;
    reform_sector = rnd() & 3;
    draw_budget();
    sfx_ok();
}

static void next_term(void)
{
    if (!win_flag) {
        game_state = 4;
        clear_screen();
        text_line(0, "FIM DE GOVERNO");
        draw_parliament();
        {
            char buf[20];
            scopy(buf, "ANOS:");
            scat_num(buf, "", years_total);
            text_line(8, buf);
            scopy(buf, "PONTOS:");
            scat_num(buf, "", score);
            text_line(9, buf);
        }
        text_line(11, "FOGO:TITULO");
        return;
    }
    term++;
    popularity = clampi(popularity - 3, 5, 95);
    new_term();
    game_state = 2;
    set_msg("NOVO MANDATO");
    mirror_score();
    draw_budget();
    sfx_ok();
}

static void move_cursor(int d)
{
    int old = cursor;
    cursor += d;
    if (cursor < 0) cursor = 7;
    if (cursor > 7) cursor = 0;
    draw_row(old);
    draw_row(cursor);
    tone_short(320);
}

static void adjust_lever(int d)
{
    int v;
    if (cursor >= 4)
        d *= 5;               /* gastos andam de 5 em 5 */
    v = lever[cursor] + d;
    v = clampi(v, lever_min[cursor], lever_max[cursor]);
    if (v != lever[cursor]) {
        lever[cursor] = v;
        draw_row(cursor);
        tone_short(d > 0 ? 256 : 384);
    }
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
    party = 1;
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
                          ? "FOGO:JOYSTICK" : "");
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                party++;
                if (party > 3)
                    party = 0;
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
        } else if (game_state == 3) {
            if (seats_shown < seats) {
                seats_shown += 25;
                if (seats_shown > seats)
                    seats_shown = seats;
                draw_election_count();
            }
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                if (seats_shown < seats) {
                    seats_shown = seats;
                    draw_election_count();
                } else {
                    next_term();
                    fire_prev_g = 1;
                    prev_input = MOVE_FIRE;
                }
            }
        } else if (game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == 'X') {
                setup_title();
            }
        } else if (game_state == 2) {
            prev_input = input;
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                text_line(11, paused ? "PAUSA"
                                     : "FOGO:FECHA ANO");
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                text_line(11, paused ? "PAUSA"
                                     : "FOGO:FECHA ANO");
            } else if (!paused) {
                if (fire_edge && !combo) {
                    end_year();
                } else {
                    int dir_input = input
                        & (MOVE_LEFT | MOVE_RIGHT
                           | MOVE_UP | MOVE_DOWN);
                    if (pressed & MOVE_UP)
                        move_cursor(-1);
                    else if (pressed & MOVE_DOWN)
                        move_cursor(1);
                    else if (pressed & MOVE_LEFT)
                        adjust_lever(-1);
                    else if (pressed & MOVE_RIGHT)
                        adjust_lever(1);
                    else if (dir_input) {
                        move_repeat++;
                        if (move_repeat >= 18
                            && ((move_repeat - 18) % 5) == 0) {
                            if (dir_input & MOVE_UP)
                                move_cursor(-1);
                            else if (dir_input
                                     & MOVE_DOWN)
                                move_cursor(1);
                            else if (dir_input
                                     & MOVE_LEFT)
                                adjust_lever(-1);
                            else
                                adjust_lever(1);
                        }
                    } else {
                        move_repeat = 0;
                    }
                }
            }
            combo_prev = combo;
        }
        if (game_state != 2)
            prev_input = input;
        poll_input();
        pending_ev = ev_char;
        frame_wait();
    }
    return 0;
}
