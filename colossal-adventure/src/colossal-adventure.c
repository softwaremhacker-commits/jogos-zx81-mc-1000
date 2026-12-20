/*
 * COLOSSAL ADVENTURE MC-1000 - conversao
 * --------------------------------------
 * TROCA DECLARADA: The Sims nao teve edicao
 * ZX81 (Maxis/EA, 2000, PC); entrou COLOSSAL
 * ADVENTURE (Level 9 Computing, ZX81, 1982),
 * explorar a caverna e trazer os tesouros.
 * Detalhe no comentario do programa.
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
 * COLOSSAL ADVENTURE (ZX81, Level 9 Computing,
 * 1982), confirmado nas descricoes publicas
 * (lista de jogos ZX81; manuais e resenhas da
 * edicao Level 9): a versao completa do classico
 * de mainframe - explorar a caverna, achar os
 * tesouros e traze-los de volta, com lamparina,
 * anoes que atiram machados, pocos, magia e
 * limite de itens carregados (a Level 9 cortou
 * o limite para quatro).
 * TROCA DECLARADA: o jogo pedido era The Sims,
 * mas nao se confirmou edicao ZX81 dele nas
 * descricoes publicas: e da Maxis/Electronic
 * Arts, lancado em 2000 para PC, sem nenhuma
 * edicao Sinclair. No lugar entrou COLOSSAL
 * ADVENTURE, classico ZX81 confirmado.
 * Nao havia pasta colossal-adventure entre os
 * 260 jogos ja convertidos (sequencias 01-65)
 * nem entre os outros da sequencia 66 no
 * momento da reserva, conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 66 antes de codar - a pasta foi
 * reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo,
 * texto ou desenho original foi copiado. O
 * mapa, os desenhos e os textos sao proprios.
 * Adaptacoes declaradas: o adventure de texto
 * vira exploracao grafica em grade numa
 * caverna-labirinto gerada a cada nivel;
 * tesouros sao pegos andando sobre eles (a
 * mochila leva 4, o limite da Level 9) e
 * depositados na cabana da entrada; a
 * lamparina gasta com o tempo e o deposito
 * recarrega parte dela; anoes perseguem e o
 * fogo gira o machado neles; pocos e anao
 * custam uma vida; a palavra magica XYZZY
 * (tecla B, so teclado) volta a cabana por 50
 * pontos; 4 dificuldades (D no titulo) mudam
 * tesouros, anoes e lamparina, e cada nivel
 * aprofunda a caverna. Explorar, tesouros,
 * trazer de volta, lamparina, anoes, pocos,
 * magia e limite de carga sao do original
 * descrito.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 66 do conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz direta pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental (so as celulas e o placar que
 * mudam), quem comeca escolhe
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
#define GW 15
#define GH 11
#define GCELLS (GW*GH)
#define MAXD 4
int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int start_level, paused, frame_no, demo_t;
int score, lives, level, lamp, win_flag;
int px, py, carried, deposited, treasures_total;
int moves, pickups, kills, magic, swings, levels_done;
int dwarf_count, hurt_timer, swing_cd, respawn_timer;
unsigned char map_cells[GCELLS];
int dwarf_x[MAXD], dwarf_y[MAXD], dwarf_alive[MAXD];
static int prev_input, last_hud, move_repeat;
static unsigned int rng_state;
static char msg[20];
static unsigned char stack_x[40], stack_y[40];
static unsigned char visited[35];
static unsigned char flood_seen[GCELLS];
static unsigned char flood_q[GCELLS];

static const unsigned char spr_player[5] =
    {14,14,4,31,10};
static const unsigned char spr_dwarf[5] =
    {14,31,31,14,10};
static const unsigned char spr_treasure[5] =
    {4,14,31,14,4};
static const unsigned char spr_hut[5] =
    {4,14,31,21,21};
static const unsigned char spr_pit[5] =
    {0,14,31,14,0};

static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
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
static int cell_at(int x, int y)
{
    if (x < 0 || y < 0 || x >= GW || y >= GH)
        return 0;
    return map_cells[y * GW + x];
}
static int dwarf_at(int x, int y)
{
    int i;
    for (i = 0; i < MAXD; i++)
        if (dwarf_alive[i] && dwarf_x[i] == x
            && dwarf_y[i] == y)
            return i;
    return -1;
}
static int iabs(int v) { return v < 0 ? -v : v; }

/* ---------------- desenho -------------------------------------- */
static void nrect(int x, int y, int w, int h, unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x, y, w, h, c);
#endif
}
static int cell_w(void)
{
#ifdef SG6
    return 4;
#else
    return 8;
#endif
}
static int cell_h(void)
{
#ifdef SG6
    return 3;
#else
    return 11;
#endif
}
static int board_x0(void)
{
#ifdef SG6
    return 2;
#else
    return 4;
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
static void draw_sprite(int x, int y,
                        const unsigned char *spr,
                        unsigned char c)
{
    int r, col;
#ifdef SG6
    for (r = 0; r < 2; r++)
        for (col = 0; col < 3; col++)
            if (spr[1 + r * 2] & (8 >> col))
                nrect(x + col, y + r, 1, 1, c);
    (void)spr;
#else
    for (r = 0; r < 5; r++)
        for (col = 0; col < 5; col++)
            if (spr[r] & (16 >> col))
                nrect(x + 1 + col, y + r * 2, 1, 2, c);
#endif
}
static void draw_cell(int cx, int cy)
{
    int x = board_x0() + cx * cell_w();
    int y = board_y0() + cy * cell_h();
    int w = cell_w(), h = cell_h();
    int c = cell_at(cx, cy);
    int d;
    if (c == 0) {
        nrect(x, y, w, h, C_WALL);
#ifdef SG6
        nrect(x + 1, y + 1, 1, 1, C_BOARD);
#else
        nrect(x + 1, y + 2, 2, 1, C_BOARD);
        nrect(x + 5, y + 7, 2, 1, C_BOARD);
#endif
        return;
    }
    nrect(x, y, w, h, C_BOARD);
    if (c == 4)
        draw_sprite(x, y, spr_hut, C_KNOWN);
    else if (c == 2)
        draw_sprite(x, y, spr_treasure, C_EXPL);
    else if (c == 3)
        draw_sprite(x, y, spr_pit,
#ifdef MONO
                    0
#else
                    C_BG
#endif
                    );
    d = dwarf_at(cx, cy);
    if (d >= 0)
        draw_sprite(x, y, spr_dwarf, C_KNOWN);
    if (cx == px && cy == py)
        draw_sprite(x, y, spr_player, C_TXT);
}
static void draw_board(void)
{
    int x, y;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            draw_cell(x, y);
}
static int hud_sig(void)
{
    return score + lives * 3 + deposited * 7 + carried * 11
        + lamp / 5 + paused * 13 + level * 17
        + treasures_total * 19;
}
static void draw_hud(void)
{
    char buf[32];
#ifdef SG6
    memset((void *)0x8000, 0, 128);
#else
    rect(0, 0, 128, 24, C_PANEL);
#endif
    buf[0] = 0;
    scat(buf, "PON ");
    scat_num(buf, "", score);
    scat(buf, " TES ");
    scat_num(buf, "", deposited);
    scat(buf, "/");
    scat_num(buf, "", treasures_total);
    txt2(2, 0, buf);
    buf[0] = 0;
    scat(buf, "VID");
    scat_num(buf, "", lives);
    scat(buf, " LAM");
    scat_num(buf, "", lamp);
    scat(buf, " M");
    scat_num(buf, "", carried);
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
        scat(buf, "NIVEL ");
        scat_num(buf, "", level);
        scat(buf, " CAVERNA");
    }
    txt2(160, 45, buf);
#ifndef SG6
    if (game_state == 3)
        txt2(176, 45, win_flag ? "M MAIS X TITULO"
                               : "M NOVO X TITULO");
    else if (game_state == 0)
        txt2(176, 45, "D NIVEL H AJUDA");
    else
        txt2(176, 45, "5 6 7 8 M MACHADO");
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
    draw_head("COLOSSAL", "ADVENTURE");
    draw_board();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NIV");
    scat_num(buf, "", start_level);
    scat(buf, " M FOGO");
    txt2(166, 45, buf);
}
static const char *help_lines[5] = {
    "PEGUE TESOUROS", "LEVE A CABANA",
    "MOCHILA LEVA 4", "MACHADO NO ANAO",
    "B MAGIA XYZZY"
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
static void place_random(int what, int min_dist)
{
    int tries, x, y;
    for (tries = 0; tries < 200; tries++) {
        x = 1 + rnd() % (GW - 2);
        y = 1 + rnd() % (GH - 2);
        if (cell_at(x, y) != 1)
            continue;
        if (iabs(x - 1) + iabs(y - 1) < min_dist)
            continue;
        if (dwarf_at(x, y) >= 0)
            continue;
        if (what >= 0)
            map_cells[y * GW + x] = (unsigned char)what;
        else {
            int i;
            for (i = 0; i < MAXD; i++)
                if (!dwarf_alive[i]) {
                    dwarf_alive[i] = 1;
                    dwarf_x[i] = x;
                    dwarf_y[i] = y;
                    break;
                }
        }
        return;
    }
}
/* todo tesouro alcancavel sem cruzar poco: se um
 * poco fecha o unico corredor, ele vira chao */
static int treasures_reachable(void)
{
    int i, head, tail, found, x, y, dir, nx, ny;
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    for (i = 0; i < GCELLS; i++)
        flood_seen[i] = 0;
    head = 0;
    tail = 0;
    flood_q[tail++] = (unsigned char)(1 * GW + 1);
    flood_seen[1 * GW + 1] = 1;
    found = 0;
    while (head < tail) {
        i = flood_q[head++];
        x = i % GW;
        y = i / GW;
        if (map_cells[i] == 2)
            found++;
        for (dir = 0; dir < 4; dir++) {
            nx = x + dx[dir];
            ny = y + dy[dir];
            if (nx < 0 || ny < 0 || nx >= GW || ny >= GH)
                continue;
            if (flood_seen[ny * GW + nx])
                continue;
            if (cell_at(nx, ny) == 0 || cell_at(nx, ny) == 3)
                continue;
            flood_seen[ny * GW + nx] = 1;
            flood_q[tail++] = (unsigned char)(ny * GW + nx);
        }
    }
    return found >= treasures_total;
}
static void setup_cave(void)
{
    int i, x, y, sp, nx, ny, dir, tries;
    static const unsigned char treas[4] = {3, 4, 6, 8};
    static const unsigned char dwarfs[4] = {1, 1, 2, 3};
    static const int lamps[4] = {320, 280, 240, 200};
    for (i = 0; i < GCELLS; i++)
        map_cells[i] = 0;
    for (i = 0; i < 35; i++)
        visited[i] = 0;
    /* labirinto por busca em profundidade nas
     * celulas impares (7x5 nos) */
    x = 1; y = 1; sp = 0;
    map_cells[y * GW + x] = 1;
    visited[0] = 1;
    for (;;) {
        int opts[4], nopts = 0;
        static const int dx[4] = {2, -2, 0, 0};
        static const int dy[4] = {0, 0, 2, -2};
        for (dir = 0; dir < 4; dir++) {
            nx = x + dx[dir];
            ny = y + dy[dir];
            if (nx < 1 || ny < 1 || nx >= GW - 1
                || ny >= GH - 1)
                continue;
            if (visited[((ny - 1) / 2) * 7 + (nx - 1) / 2])
                continue;
            opts[nopts++] = dir;
        }
        if (nopts == 0) {
            if (sp == 0)
                break;
            sp--;
            x = stack_x[sp];
            y = stack_y[sp];
            continue;
        }
        dir = opts[rnd() % nopts];
        nx = x + dx[dir];
        ny = y + dy[dir];
        map_cells[((y + ny) / 2) * GW + (x + nx) / 2] = 1;
        map_cells[ny * GW + nx] = 1;
        visited[((ny - 1) / 2) * 7 + (nx - 1) / 2] = 1;
        stack_x[sp] = (unsigned char)x;
        stack_y[sp] = (unsigned char)y;
        sp++;
        x = nx;
        y = ny;
    }
    /* alguns atalhos para nao ser corredor unico */
    for (tries = 0; tries < 6; tries++) {
        x = 1 + rnd() % (GW - 2);
        y = 1 + rnd() % (GH - 2);
        if (cell_at(x, y) == 0
            && cell_at(x - 1, y) != 0
            && cell_at(x + 1, y) != 0)
            map_cells[y * GW + x] = 1;
    }
    map_cells[1 * GW + 1] = 4;      /* cabana */
    px = 1;
    py = 1;
    treasures_total = treas[start_level - 1] + level - 1;
    if (treasures_total > 12)
        treasures_total = 12;
    dwarf_count = dwarfs[start_level - 1]
        + (level > 2 ? 1 : 0);
    if (dwarf_count > MAXD)
        dwarf_count = MAXD;
    lamp = lamps[start_level - 1];
    carried = 0;
    deposited = 0;
    hurt_timer = 0;
    swing_cd = 0;
    respawn_timer = 0;
    for (i = 0; i < MAXD; i++)
        dwarf_alive[i] = 0;
    for (i = 0; i < treasures_total; i++)
        place_random(2, 6);
    for (i = 0; i < 2 + level; i++)
        place_random(3, 5);
    while (!treasures_reachable()) {
        int removed = 0;
        for (i = 0; i < GCELLS; i++)
            if (map_cells[i] == 3) {
                map_cells[i] = 1;
                removed = 1;
                break;
            }
        if (!removed)
            break;
    }
    for (i = 0; i < dwarf_count; i++)
        place_random(-1, 8);
    mirror_score();
}
static void end_game(int won)
{
    win_flag = won;
    game_state = 3;
    if (won) {
        levels_done++;
        score += lamp;
        set_msg("TESOURO COMPLETO");
        sfx_fanfare();
    } else {
        set_msg("FIM DA AVENTURA");
        sfx_doom();
    }
    mirror_score();
    draw_hud();
    draw_panel_msg();
}
static void deposit(void);
static void hurt(const char *why)
{
    int ox = px, oy = py;
    if (hurt_timer > 0 || game_state != 2)
        return;
    lives--;
    sfx_bad();
    mirror_score();
    if (lives <= 0) {
        lives = 0;
        draw_cell(ox, oy);
        end_game(0);
        return;
    }
    set_msg(why);
    px = 1;
    py = 1;
    hurt_timer = 90;
    lamp += 60;
    draw_cell(ox, oy);
    draw_cell(px, py);
    draw_hud();
    draw_panel_msg();
    if (carried > 0)
        deposit();   /* renasceu na cabana: deposita */
}
static void deposit(void)
{
    if (carried <= 0)
        return;
    deposited += carried;
    score += carried * 200;
    carried = 0;
    lamp += 40;
    set_msg("TESOURO NA CABANA");
    sfx_ok();
    mirror_score();
    if (deposited >= treasures_total) {
        end_game(1);
        return;
    }
    draw_hud();
    draw_panel_msg();
}
static void try_move(int dx, int dy)
{
    int nx = px + dx, ny = py + dy;
    int c = cell_at(nx, ny);
    int ox = px, oy = py;
    if (c == 0) {
        tone_short(96);
        return;
    }
    px = nx;
    py = ny;
    moves++;
    draw_cell(ox, oy);
    draw_cell(px, py);
    tone_short(160);
    if (dwarf_at(px, py) >= 0) {
        hurt("ANAO TE PEGOU");
        return;
    }
    if (c == 3) {
        hurt("CAIU NO POCO");
        return;
    }
    if (c == 2) {
        if (carried < 4) {
            map_cells[py * GW + px] = 1;
            carried++;
            pickups++;
            score += 50;
            set_msg("TESOURO PEGO");
            sfx_ok();
            draw_cell(px, py);
            mirror_score();
            draw_hud();
            draw_panel_msg();
        } else {
            set_msg("MOCHILA CHEIA");
            draw_panel_msg();
        }
        return;
    }
    if (c == 4)
        deposit();
}
static void swing_axe(void)
{
    int i, dx, dy;
    static const int ax[4] = {1, -1, 0, 0};
    static const int ay[4] = {0, 0, 1, -1};
    if (swing_cd > 0 || game_state != 2)
        return;
    swing_cd = 12;
    swings++;
    tone_short(256);
    for (i = 0; i < 4; i++) {
        dx = px + ax[i];
        dy = py + ay[i];
        if (dwarf_at(dx, dy) >= 0) {
            int d = dwarf_at(dx, dy);
            dwarf_alive[d] = 0;
            kills++;
            score += 100;
            respawn_timer = 500;
            set_msg("ANAO DERROTADO");
            sfx_ok();
            draw_cell(dx, dy);
            mirror_score();
            draw_hud();
            draw_panel_msg();
            return;
        }
    }
}
static void use_magic(void)
{
    int ox, oy;
    if (game_state != 2)
        return;
    if (px == 1 && py == 1)
        return;
    ox = px;
    oy = py;
    magic++;
    score -= 50;
    if (score < 0)
        score = 0;
    px = 1;
    py = 1;
    set_msg("XYZZY");
    sfx_ok();
    draw_cell(ox, oy);
    draw_cell(px, py);
    mirror_score();
    deposit();
    draw_hud();
    draw_panel_msg();
}
static void dwarf_step(void)
{
    int i, dir, nx, ny, best, bd, d;
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    for (i = 0; i < MAXD; i++) {
        int ox, oy;
        if (!dwarf_alive[i])
            continue;
        ox = dwarf_x[i];
        oy = dwarf_y[i];
        best = -1;
        bd = 99;
        for (dir = 0; dir < 4; dir++) {
            nx = ox + dx[dir];
            ny = oy + dy[dir];
            if (cell_at(nx, ny) == 0)
                continue;
            if (cell_at(nx, ny) == 3)
                continue;
            if (dwarf_at(nx, ny) >= 0
                && dwarf_at(nx, ny) != i)
                continue;
            d = iabs(nx - px) + iabs(ny - py);
            if (rnd() % 4 == 0)
                d += 2;      /* anao nem sempre acerta */
            if (d < bd) {
                bd = d;
                best = dir;
            }
        }
        if (best < 0)
            continue;
        dwarf_x[i] = ox + dx[best];
        dwarf_y[i] = oy + dy[best];
        draw_cell(ox, oy);
        draw_cell(dwarf_x[i], dwarf_y[i]);
        if (game_state == 2 && dwarf_x[i] == px
            && dwarf_y[i] == py)
            hurt("ANAO TE PEGOU");
    }
}
static void update_demo(void)
{
    if ((frame_no % 28) != 0)
        return;
    demo_t++;
    dwarf_step();
}
static void reset_all(int state)
{
    game_state = state;
    paused = 0;
    score = 0;
    lives = 3;
    level = 1;
    win_flag = 0;
    moves = 0;
    pickups = 0;
    kills = 0;
    magic = 0;
    swings = 0;
    levels_done = 0;
    demo_t = 0;
    prev_input = 0;
    move_repeat = 0;
    rng_state = 22222U + (unsigned int)frame_no;
    setup_cave();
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
    if (!win_flag) {
        new_game();
        return;
    }
    level++;
    game_state = 2;
    paused = 0;
    setup_cave();
    set_msg("MAIS FUNDO");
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
                    && ev_char == 'B')
                    use_magic();
                if (game_state == 2) {
                    if (hurt_timer > 0)
                        hurt_timer--;
                    if (swing_cd > 0)
                        swing_cd--;
                    if ((frame_no % 15) == 0 && lamp > 0) {
                        lamp--;
                        if (lamp == 0)
                            hurt("LAMPIAO APAGOU");
                    }
                    if (game_state == 2
                        && (frame_no % 26) == 0)
                        dwarf_step();
                    if (respawn_timer > 0) {
                        respawn_timer--;
                        if (respawn_timer == 0) {
                            int alive = 0, i;
                            for (i = 0; i < MAXD; i++)
                                if (dwarf_alive[i])
                                    alive++;
                            if (alive < dwarf_count) {
                                place_random(-1, 8);
                                for (i = 0; i < MAXD; i++)
                                    if (dwarf_alive[i])
                                        draw_cell(dwarf_x[i],
                                                  dwarf_y[i]);
                            }
                        }
                    }
                }
                if (game_state == 2) {
                    if (fire_edge && !combo)
                        swing_axe();
                    else {
                        int dir_input = input
                            & (MOVE_LEFT | MOVE_RIGHT
                               | MOVE_UP | MOVE_DOWN);
                        if (pressed & MOVE_LEFT)
                            try_move(-1, 0);
                        else if (pressed & MOVE_RIGHT)
                            try_move(1, 0);
                        else if (pressed & MOVE_UP)
                            try_move(0, -1);
                        else if (pressed & MOVE_DOWN)
                            try_move(0, 1);
                        else if (dir_input) {
                            move_repeat++;
                            if (move_repeat >= 12) {
                                move_repeat = 0;
                                if (dir_input & MOVE_LEFT)
                                    try_move(-1, 0);
                                else if (dir_input
                                         & MOVE_RIGHT)
                                    try_move(1, 0);
                                else if (dir_input & MOVE_UP)
                                    try_move(0, -1);
                                else
                                    try_move(0, 1);
                            }
                        } else {
                            move_repeat = 0;
                        }
                    }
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
