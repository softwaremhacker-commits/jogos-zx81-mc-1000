/*
 * BLITZ MC-1000 - conversao
 * --------------------------------------
 * TROCA DECLARADA: Portal 2 nao teve
 * edicao ZX81 confirmada (Valve, 2011,
 * PC/consoles); entrou BLITZ, da coletanea
 * Cassette Five (ZX81, 1983): sobrevoar a
 * cidade bombardeando os predios para abrir
 * caminho e pousar. Detalhe no comentario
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
 * BLITZ (ZX81, na coletanea Cassette Five,
 * 1983), confirmado nas descricoes publicas:
 * voce sobrevoa uma cidade e tem de
 * bombardear os predios para abrir caminho
 * para o pouso; pode subir e descer e soltar
 * bombas; os predios sao reconstruidos e
 * ficam mais altos com o tempo; nao bata
 * num deles. Recriacao: o aviao cruza a tela
 * sem parar, descendo um pouco a cada
 * passagem; bomba derruba ate dois andares;
 * de tempos em tempos um predio cresce um
 * andar; com a cidade limpa o aviao pousa e
 * vem outra cidade, mais alta e mais rapida;
 * bater num predio custa uma vida (tres).
 * TROCA DECLARADA: o jogo pedido era Portal
 * 2, mas nao se confirmou edicao ZX81 dele
 * nas descricoes publicas: e da Valve,
 * lancado em 2011 para PC e consoles
 * modernos, sem nenhuma edicao Sinclair. No
 * lugar entrou BLITZ, classico ZX81
 * confirmado e ainda nao convertido. Nao
 * havia pasta blitz entre os 272 jogos ja
 * convertidos (sequencias 01-68) nem outra
 * pasta na sequencia 69 no momento da
 * reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta
 * da sequencia 69 antes de codar - a pasta
 * foi reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo,
 * texto ou desenho original foi copiado.
 * Adaptacoes declaradas: esquerda/direita
 * ajustam a velocidade do aviao; nivel D
 * (1 a 3) muda altura inicial, velocidade e
 * ritmo de reconstrucao; pontos por andar.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 69 do conjunto ZX 81 - MC 1000.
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
int game_state; /*0 titulo 1 ajuda 2 jogo 3 fim*/
int paused, frame_no, demo_t;
int difficulty, score, lives, level;
int plane_x, plane_y, plane_speed, passes;
int bomb_active, bomb_x, bomb_y, bombs_dropped;
int bld[12];
int buildings_left, landing, grow_t, crashes;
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

#define NB 12
#define BASE_Y 168
#define SEG_H 10
static int bld_x(int i) { return 4 + i * 10; }
static int bld_top(int i) { return BASE_Y - bld[i] * SEG_H; }

static void draw_column(int i)
{
    int s, x;
#ifdef SG6
    x = 2 + i * 5;
    rect_el(x, 38 - bld[i] * 2, 4, bld[i] * 2 + 4, C_BG);
    for (s = 0; s < bld[i]; s++) {
        int ey = 40 - s * 2;
        rect_el(x, ey, 4, 2, (s & 1) ? C_GND : C_SEL);
        sg_plot_el(x + 1, ey, C_SUN);
        sg_plot_el(x + 2, ey, C_SUN);
    }
    return;
#endif
    x = bld_x(i);
    rect(x, 64, 9, BASE_Y - 64, C_BG);
    for (s = 0; s < bld[i]; s++) {
        int y = BASE_Y - (s + 1) * SEG_H;
        rect(x, y, 9, SEG_H - 1,
             (s & 1) ? C_MTN : C_SEL);
        rect(x + 2, y + 3, 2, 3, C_SUN);
        rect(x + 5, y + 3, 2, 3, C_SUN);
    }
}
static void draw_city(void)
{
    int i;
    for (i = 0; i < NB; i++)
        draw_column(i);
    rect(0, BASE_Y, 128, 6, C_GND);
}
static void draw_plane(void)
{
#ifdef SG6
    rect_el(plane_x >> 1, plane_y >> 2, 7, 1, C_TXT);
    rect_el((plane_x >> 1) + 2, (plane_y >> 2) - 1, 2, 1,
            C_SEL);
    return;
#endif
    rect(plane_x, plane_y + 3, 14, 3, C_TXT);
    rect(plane_x + 12, plane_y + 4, 3, 2, C_TXT);
    rect(plane_x + 5, plane_y, 3, 4, C_SEL);
    rect(plane_x, plane_y, 3, 4, C_SEL);
    rect(plane_x + 5, plane_y + 6, 4, 2, C_SEL);
}
static void erase_plane_at(int x, int y)
{
    int i;
#ifdef SG6
    rect_el(x >> 1, (y >> 2) - 1, 8, 3, C_BG);
    for (i = 0; i < NB; i++)
        if (bld[i] > 0 && bld_x(i) + 9 > x
            && bld_x(i) < x + 16
            && bld_top(i) < y + 9)
            draw_column(i);
    return;
#endif
    rect(x, y, 16, 9, C_BG);
    for (i = 0; i < NB; i++)
        if (bld[i] > 0 && bld_x(i) + 9 > x
            && bld_x(i) < x + 16
            && bld_top(i) < y + 9)
            draw_column(i);
    if (y + 9 > BASE_Y)
        rect(0, BASE_Y, 128, 6, C_GND);
}
static void draw_hud(void)
{
    char buf[24];
    scopy(buf, "PTS");
    scat_num(buf, " ", score);
    scat(buf, " VID");
    scat_num(buf, " ", lives);
    text_left(0, buf);
    scopy(buf, "CIDADE");
    scat_num(buf, " ", level);
    scat(buf, " AND");
    scat_num(buf, " ", buildings_left);
    text_left(1, buf);
}

static void draw_title(void)
{
    char buf[24];
    int i;
    clear_screen();
    text_line(0, "BLITZ");
    text_line(1, "LIMPE A CIDADE");
    text_line(2, "E POUSE");
    for (i = 0; i < NB; i++) {
        bld[i] = 1 + ((i * 7) % 4);
        draw_column(i);
    }
    rect(0, BASE_Y, 128, 6, C_GND);
    plane_x = 20; plane_y = 50;
    draw_plane();
    scopy(buf, "D:NIVEL ");
    scat_num(buf, "", difficulty);
    text_line(4, buf);
    text_line(5, "H:AJUDA");
    text_line(6, "M:TECLADO");
    text_line(7, "FOGO:JOYSTICK");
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
    text_line(1, "SOBREVOE A");
    text_line(2, "CIDADE E SOLTE");
    text_line(3, "BOMBAS NOS");
    text_line(4, "PREDIOS");
    text_line(5, "CIMA/BAIXO:ALT");
    text_line(6, "ESQ/DIR:VELOC");
    text_line(7, "FOGO:BOMBA");
    text_line(8, "PREDIO CRESCE");
    text_line(9, "COM O TEMPO");
    text_line(10, "LIMPOU:POUSA");
    text_line(11, "M:VOLTA");
}

static void new_city(void)
{
    int i, maxh;
    buildings_left = 0;
    maxh = 2 + difficulty + level;
    if (maxh > 8) maxh = 8;
    for (i = 0; i < NB; i++) {
        bld[i] = 1 + (rnd() % maxh);
        buildings_left += bld[i];
    }
    plane_x = 0;
    plane_y = 40;
    plane_speed = 1 + difficulty;
    passes = 0;
    bomb_active = 0;
    landing = 0;
    grow_t = 0;
    clear_screen();
    draw_hud();
    draw_city();
    draw_plane();
    text_line(11, msg);
}
static void end_game(void)
{
    char buf[24];
    game_state = 3;
    mirror_score();
    clear_screen();
    text_line(0, "FIM DE JOGO");
    scopy(buf, "CIDADE:");
    scat_num(buf, "", level);
    text_line(3, buf);
    scopy(buf, "PONTOS:");
    scat_num(buf, "", score);
    text_line(4, buf);
    scopy(buf, "BOMBAS:");
    scat_num(buf, "", bombs_dropped);
    text_line(5, buf);
    text_line(11, "FOGO:TITULO");
    sfx_doom();
}
static void crash(void)
{
    crashes++;
    lives--;
    bomb_active = 0;
    sfx_bad();
    if (lives <= 0) {
        end_game();
        return;
    }
    set_msg("BATEU! DE NOVO");
    mirror_score();
    clear_screen();
    draw_hud();
    draw_city();
    plane_x = 0;
    plane_y = 40;
    draw_plane();
    text_line(11, msg);
}
static void drop_bomb(void)
{
    if (bomb_active || landing)
        return;
    bomb_active = 1;
    bomb_x = plane_x + 7;
    bomb_y = plane_y + 8;
    bombs_dropped++;
    rect(bomb_x, bomb_y, 3, 5, C_SUN);
    tone_short(384);
}
static void bomb_step(void)
{
    int col, removed;
    if (!bomb_active)
        return;
    rect(bomb_x, bomb_y, 3, 5, C_BG);
    bomb_y += 4;
    col = (bomb_x - 4) / 10;
    if (col >= 0 && col < NB && bld[col] > 0
        && bomb_y + 5 >= bld_top(col)) {
        removed = bld[col] > 2 ? 2 : bld[col];
        bld[col] -= removed;
        buildings_left -= removed;
        score += removed * 10;
        bomb_active = 0;
        draw_column(col);
        draw_hud();
        mirror_score();
        ay_noise(10, 8);
        tone_short(160);
        if (buildings_left <= 0) {
            landing = 1;
            set_msg("POUSANDO!");
            text_line(11, msg);
            sfx_ok();
        }
        return;
    }
    if (bomb_y + 5 >= BASE_Y) {
        bomb_active = 0;
        rect(0, BASE_Y, 128, 6, C_GND);
        return;
    }
    rect(bomb_x, bomb_y, 3, 5, C_SUN);
}
static void play_step(int input, int fire_edge)
{
    int ox = plane_x, oy = plane_y;
    int i, grow_limit;
    if (fire_edge)
        drop_bomb();
    if (!landing) {
        if (input & MOVE_UP) plane_y -= 1;
        if (input & MOVE_DOWN) plane_y += 1;
        if (input & MOVE_LEFT) plane_speed = 1;
        if (input & MOVE_RIGHT)
            plane_speed = 2 + difficulty;
        plane_y = clampi(plane_y, 36, 156);
    } else {
        if (plane_y < 158) plane_y += 1;
    }
    plane_x += plane_speed;
    if (plane_x > 126) {
        plane_x = -14;
        passes++;
        if (!landing) {
            plane_y = clampi(plane_y + 8, 36, 156);
            if ((passes % 3) == 0 && plane_speed < 4)
                plane_speed++;
        }
    }
    erase_plane_at(ox, oy);
    if (plane_x >= 0)
        draw_plane();
    bomb_step();
    if (game_state != 2)
        return;
    if (landing) {
        if (plane_y >= 158 && plane_x > 60) {
            score += 100 + lives * 20;
            level++;
            set_msg("POUSOU! OUTRA");
            mirror_score();
            sfx_fanfare();
            new_city();
        }
        return;
    }
    /* colisao com predio */
    for (i = 0; i < NB; i++) {
        if (bld[i] > 0 && plane_x + 14 > bld_x(i)
            && plane_x < bld_x(i) + 9
            && plane_y + 7 >= bld_top(i)) {
            crash();
            return;
        }
    }
    /* reconstrucao: um predio cresce */
    grow_t++;
    grow_limit = 950 - difficulty * 120 - level * 40;
    if (grow_limit < 220) grow_limit = 220;
    if (grow_t >= grow_limit) {
        int col;
        grow_t = 0;
        col = rnd() % NB;
        if (bld[col] > 0 && bld[col] < 9) {
            bld[col]++;
            buildings_left++;
            draw_column(col);
            draw_hud();
            if (plane_x >= 0)
                draw_plane();
        }
    }
}
static void new_game(void)
{
    rng_state = (unsigned int)(frame_no * 977 + 54321);
    score = 0;
    lives = 3;
    level = 1;
    bombs_dropped = 0;
    crashes = 0;
    paused = 0;
    set_msg("BOMBARDEIE!");
    mirror_score();
    game_state = 2;
    new_city();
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
                text_line(11, paused ? "PAUSA" : msg);
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                text_line(11, paused ? "PAUSA" : msg);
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
