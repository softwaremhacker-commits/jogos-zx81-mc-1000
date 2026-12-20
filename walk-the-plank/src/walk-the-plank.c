/*
 * WALK THE PLANK MC-1000 - conversao
 * --------------------------------------
 * TROCA DECLARADA: Cities: Skylines nao
 * teve edicao ZX81 confirmada nas
 * descricoes publicas (jogo de 2015, para
 * PC e consoles, sem edicao Sinclair);
 * entrou WALK THE PLANK (Novus Software,
 * ZX81 16K), classico confirmado do ZX81:
 * adivinhar um numero ou ser empurrado
 * para fora do navio pirata, andando pela
 * prancha a cada erro. Detalhe no
 * comentario do programa.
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
#define C_BG 4
#define C_TXT 1
#define C_GND 0
#define C_SHIP 1
#define C_DUMP 3
#define C_BUNKER 2
#define C_UFO 0
#define C_BULLET 1
#define C_PAD 1
#elif defined(MONO)
#define C_BG 1
#define C_TXT 0
#define C_GND 0
#define C_SHIP 0
#define C_DUMP 0
#define C_BUNKER 0
#define C_UFO 0
#define C_BULLET 0
#define C_PAD 1
#define BG_BYTE 0xFF
#else
#define C_BG 2
#define C_TXT 1
#define C_GND 0
#define C_SHIP 1
#define C_DUMP 3
#define C_BUNKER 3
#define C_UFO 0
#define C_BULLET 1
#define C_PAD 1
#define BG_BYTE 0xAA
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
 * WALK THE PLANK (Novus Software), com
 * edicao confirmada para o ZX81 de 16K nas
 * descricoes publicas (lista de jogos do
 * ZX81 e resenha da epoca): o jogador tem
 * de adivinhar um numero ou e empurrado
 * para fora do navio pirata - anda pela
 * prancha a cada palpite errado, ate cair
 * no mar.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo
 * ou desenho original foi copiado: navio,
 * prancha, pirata e desenhos sao novos,
 * seguindo a regra publica acima.
 * Adaptacoes declaradas: o numero secreto
 * vai de 1 a 99; o palpite e montado digito
 * a digito (esq/dir escolhe dezena/unidade,
 * cima/baixo muda o digito, fogo confirma);
 * cada erro da a dica MAIOR/MENOR, mostra o
 * intervalo possivel e faz o pirata andar
 * um dos 8 passos da prancha; o oitavo
 * erro derruba o pirata no mar (tubarao
 * esperando) e custa uma das 3 vidas.
 * Acertar salva o pirata e vale 100 pontos
 * mais 20 por passo que sobrou da prancha;
 * salvar 5 piratas vence o jogo.
 * TROCA DECLARADA: o jogo pedido era
 * Cities: Skylines, mas nao se confirmou
 * edicao ZX81 dele nas descricoes publicas
 * (e um jogo de 2015, para PC e consoles,
 * sem edicao Sinclair). No lugar entrou
 * WALK THE PLANK, classico ZX81 confirmado
 * e ainda nao convertido: nao havia pasta
 * walk-the-plank entre os jogos ja
 * convertidos (conferido em
 * jogos-zx81-mc1000-github/repo/) nem entre
 * as pastas ja existentes da sequencia 75
 * no momento da reserva (baron, glooper e
 * racehorse-trainer-zx81), e a pasta foi
 * reservada de imediato.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 75 do conjunto ZX 81 - MC 1000.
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
int score, lives, won;
int phase; /*0 palpite 1 andando 2 salvo 3 caindo*/
int hint;  /*1 secreto maior -1 menor 0 nenhum*/
int guess_value, tries, step_pos;
int rounds_won, falls, guesses_total;
int lo_bound, hi_bound;
static int secret_g;
static int digit[2], cursor_pos;
static int pirate_x, pirate_y, prev_px, prev_py;
static int target_x, phase_timer, shark_x, prev_shark;
static unsigned int rng_state;
static int prev_input;

#define PLANK_Y 108
#define SEA_Y 140
#define STEP_X(s) (48 + (s) * 7)

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)rounds_won;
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
static void draw_waves(void)
{
    int i, off;
    rect(0, SEA_Y, 128, 16, C_GND);
    off = (frame_no >> 3) & 7;
    for (i = 0; i < 8; i++) {
        rect(i * 16 + off, SEA_Y + 3, 8, 2, C_PAD);
        rect(i * 16 + 8 - off, SEA_Y + 9, 8, 2, C_PAD);
    }
    /* barbatana do tubarao */
    rect(shark_x, SEA_Y - 6, 3, 6, C_UFO);
    rect(shark_x + 3, SEA_Y - 3, 3, 3, C_UFO);
    prev_shark = shark_x;
}
static void draw_ship(void)
{
    int i;
    /* vela e mastro */
    rect(17, 36, 3, 72, C_BUNKER);
    for (i = 0; i < 6; i++) {
        rect(20, 40 + i * 6, 14 - i * 2, 5, C_PAD);
        rect(32 - i * 2, 40 + i * 6, 2, 5, C_TXT);
    }
    rect(20, 40, 14, 2, C_TXT);
    rect(20, 40, 2, 34, C_TXT);
    /* bandeira */
    rect(20, 32, 9, 5, C_DUMP);
    /* casco */
    rect(0, PLANK_Y, 40, 6, C_BUNKER);
    rect(2, PLANK_Y + 6, 36, 10, C_BUNKER);
    rect(6, PLANK_Y + 16, 28, 10, C_BUNKER);
    rect(12, PLANK_Y + 26, 16, 8, C_BUNKER);
    rect(4, PLANK_Y + 8, 5, 5, C_TXT);
    rect(14, PLANK_Y + 8, 5, 5, C_TXT);
    rect(24, PLANK_Y + 8, 5, 5, C_TXT);
    /* capitao de espada no conves */
    rect(28, PLANK_Y - 22, 6, 6, C_TXT);
    rect(27, PLANK_Y - 25, 8, 3, C_SHIP);
    rect(28, PLANK_Y - 16, 6, 10, C_DUMP);
    rect(29, PLANK_Y - 6, 2, 6, C_SHIP);
    rect(32, PLANK_Y - 6, 2, 6, C_SHIP);
    rect(34, PLANK_Y - 18, 8, 2, C_TXT);
    /* prancha */
    rect(36, PLANK_Y, 78, 3, C_DUMP);
    for (i = 0; i < 8; i++)
        rect(STEP_X(i) + 2, PLANK_Y, 2, 3, C_BUNKER);
}
static void draw_pirate_at(int x, int y, int arms_up)
{
    /* y = pes; chapeu, cabeca, corpo, pernas */
    rect(x - 4, y - 25, 9, 3, C_BUNKER);
    rect(x - 2, y - 28, 5, 3, C_BUNKER);
    rect(x - 2, y - 22, 5, 5, C_TXT);
    rect(x - 3, y - 17, 7, 9, C_DUMP);
    rect(x - 3, y - 8, 3, 8, C_UFO);
    rect(x + 1, y - 8, 3, 8, C_UFO);
    if (arms_up) {
        rect(x - 6, y - 24, 3, 8, C_TXT);
        rect(x + 4, y - 24, 3, 8, C_TXT);
    } else {
        rect(x - 6, y - 16, 3, 7, C_TXT);
        rect(x + 4, y - 16, 3, 7, C_TXT);
    }
}
static void erase_pirate(void)
{
    rect(prev_px - 7, prev_py - 29, 15, 30, C_BG);
    if (prev_py <= PLANK_Y + 2)
        rect(36, PLANK_Y, 78, 3, C_DUMP);
    if (prev_px < 48)
        draw_ship();
    if (prev_py > SEA_Y - 8)
        draw_waves();
}
static void draw_hud(void)
{
    char buf[20];
    scopy(buf, "P");
    scat_num(buf, "", score);
    scat(buf, " V");
    scat_num(buf, "", lives);
    scat(buf, " S");
    scat_num(buf, "", rounds_won);
    scat(buf, "/5");
    text_line(0, buf);
}
static void draw_bounds(void)
{
    char buf[20];
    scopy(buf, "ENTRE ");
    scat_num(buf, "", lo_bound);
    scat(buf, " E ");
    scat_num(buf, "", hi_bound);
    text_line(1, buf);
}
static void draw_guess(void)
{
    char buf[20];
    int ux;
    scopy(buf, "PALPITE: ");
    buf[9] = (char)('0' + digit[0]);
    buf[10] = (char)('0' + digit[1]);
    buf[11] = 0;
    text_line(10, buf);
    /* sublinhado do digito escolhido */
#ifdef SG6
    ux = ((64 - 11 * 4) / 2 + (9 + cursor_pos) * 4) * 2;
#else
    ux = (128 - 11 * 8) / 2 + (9 + cursor_pos) * 8;
#endif
    rect(ux, 174, 7, 3, C_DUMP);
}
static void draw_hint(void)
{
    if (phase == 2)
        text_line(11, "ACERTOU! SALVO!");
    else if (phase == 3)
        text_line(11, "AO MAR! SPLASH!");
    else if (hint > 0)
        text_line(11, "MAIOR!");
    else if (hint < 0)
        text_line(11, "MENOR!");
    else
        text_line(11, "ADIVINHE!");
}
static void draw_play(void)
{
    clear_screen();
    draw_ship();
    draw_waves();
    draw_pirate_at(pirate_x, pirate_y, phase == 2);
    prev_px = pirate_x; prev_py = pirate_y;
    draw_hud();
    draw_bounds();
    draw_guess();
    draw_hint();
}
static void setup_round(void)
{
    secret_g = 1 + rnd(99);
    lo_bound = 1;
    hi_bound = 99;
    digit[0] = 5;
    digit[1] = 0;
    cursor_pos = 0;
    guess_value = 50;
    hint = 0;
    tries = 0;
    step_pos = 0;
    phase = 0;
    pirate_x = STEP_X(0);
    pirate_y = PLANK_Y;
    target_x = pirate_x;
    shark_x = 96;
}
static void draw_title(void)
{
    clear_screen();
    text_line(0, "WALK THE PLANK");
    text_line(1, "ADIVINHE OU...");
    draw_ship();
    draw_waves();
    draw_pirate_at(STEP_X(3), PLANK_Y, 0);
    text_line(10, "NUMERO SECRETO");
    text_line(11, "H:AJUDA");
}
static void setup_title(void)
{
    game_state = 0;
    paused = 0;
    demo_t = 0;
    shark_x = 96;
    setup_round();
    draw_title();
}
static void draw_help(void)
{
    clear_screen();
    text_line(0, "COMO JOGAR");
    text_line(1, "NUMERO DE 1 A 99");
    text_line(2, "ESQ/DIR:DIGITO");
    text_line(3, "CIMA/BAIXO:MEXE");
    text_line(4, "FOGO:PALPITE");
    text_line(5, "ERROU:ANDA 1");
    text_line(6, "NA PRANCHA");
    text_line(7, "8 ERROS:AO MAR!");
    text_line(8, "DICA:MAIOR/MENOR");
    text_line(9, "SALVE 5 PIRATAS");
    text_line(10, "P:PAUSA X:SAI");
    text_line(11, "M:VOLTA");
}
static void end_game(int victory)
{
    char buf[20];
    game_state = 3;
    won = victory;
    mirror_score();
    clear_screen();
    text_line(0, victory ? "TODOS SALVOS!" : "FIM DE JOGO");
    text_line(1, victory ? "TESOURO SEU!" : "TUBARAO FESTEJOU");
    draw_ship();
    draw_waves();
    if (victory)
        draw_pirate_at(STEP_X(0), PLANK_Y, 1);
    scopy(buf, "PONTOS:");
    scat_num(buf, "", score);
    text_line(10, buf);
    scopy(buf, "SALVOS:");
    scat_num(buf, "", rounds_won);
    scat(buf, "/5");
    text_line(11, buf);
    if (victory) sfx_fanfare();
    else sfx_doom();
}
static void next_round_or_end(void)
{
    if (rounds_won >= 5) {
        end_game(1);
        return;
    }
    if (lives <= 0) {
        end_game(0);
        return;
    }
    setup_round();
    draw_play();
}
static void confirm_guess(void)
{
    guess_value = digit[0] * 10 + digit[1];
    tries++;
    guesses_total++;
    if (guess_value == secret_g) {
        hint = 0;
        rounds_won++;
        score += 100 + (8 - step_pos) * 20;
        mirror_score();
        phase = 2;
        phase_timer = 70;
        draw_hud();
        draw_hint();
        erase_pirate();
        draw_pirate_at(pirate_x, pirate_y, 1);
        prev_px = pirate_x; prev_py = pirate_y;
        sfx_fanfare();
        return;
    }
    if (guess_value < secret_g) {
        hint = 1;
        if (guess_value + 1 > lo_bound)
            lo_bound = guess_value + 1;
    } else {
        hint = -1;
        if (guess_value - 1 < hi_bound)
            hi_bound = guess_value - 1;
    }
    step_pos++;
    target_x = STEP_X(step_pos);
    phase = 1;
    draw_bounds();
    draw_hint();
    tone_short(300);
}
static void play_step(int input, int fire_edge)
{
    int edge = input & ~prev_input;
    /* tubarao e ondas (desenho incremental) */
    if ((frame_no & 7) == 0) {
        shark_x += 2;
        if (shark_x > 120) shark_x = 44;
        draw_waves();
        if (phase == 3) {
            draw_pirate_at(pirate_x, pirate_y, 0);
            prev_px = pirate_x; prev_py = pirate_y;
        }
    }
    if (phase == 0) {
        if (edge & MOVE_LEFT) {
            cursor_pos = 0;
            draw_guess();
            tone_short(500);
        }
        if (edge & MOVE_RIGHT) {
            cursor_pos = 1;
            draw_guess();
            tone_short(500);
        }
        if (edge & MOVE_UP) {
            digit[cursor_pos]++;
            if (digit[cursor_pos] > 9) digit[cursor_pos] = 0;
            guess_value = digit[0] * 10 + digit[1];
            draw_guess();
            tone_short(700);
        }
        if (edge & MOVE_DOWN) {
            digit[cursor_pos]--;
            if (digit[cursor_pos] < 0) digit[cursor_pos] = 9;
            guess_value = digit[0] * 10 + digit[1];
            draw_guess();
            tone_short(400);
        }
        if (fire_edge)
            confirm_guess();
    } else if (phase == 1) {
        if (pirate_x < target_x) {
            pirate_x++;
            erase_pirate();
            draw_pirate_at(pirate_x, pirate_y, 0);
            prev_px = pirate_x; prev_py = pirate_y;
            if ((pirate_x & 3) == 0)
                tone_short(200);
        } else if (step_pos >= 8) {
            phase = 3;
            phase_timer = 55;
            falls++;
            lives--;
            mirror_score();
            draw_hud();
            draw_hint();
            ay_noise(10, 9);
            sound_timer_g = 12;
        } else {
            phase = 0;
        }
    } else if (phase == 2) {
        if ((frame_no & 7) == 0) {
            erase_pirate();
            pirate_y = PLANK_Y - ((frame_no >> 3) & 1) * 4;
            draw_pirate_at(pirate_x, pirate_y, 1);
            prev_px = pirate_x; prev_py = pirate_y;
        }
        phase_timer--;
        if (phase_timer <= 0)
            next_round_or_end();
    } else if (phase == 3) {
        if (pirate_y < SEA_Y + 14) {
            pirate_y += 2;
            pirate_x++;
            erase_pirate();
            draw_pirate_at(pirate_x, pirate_y, 0);
            prev_px = pirate_x; prev_py = pirate_y;
        }
        phase_timer--;
        if (phase_timer <= 0)
            next_round_or_end();
    }
}
static void new_game(void)
{
    score = 0;
    lives = 3;
    won = 0;
    rounds_won = 0;
    falls = 0;
    guesses_total = 0;
    paused = 0;
    rng_state = 0xACE1U + (unsigned int)frame_no * 97U;
    setup_round();
    mirror_score();
    game_state = 2;
    draw_play();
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
    frame_no = 0;
    sound_timer_g = 0;
    bomb_held_g = 0;
    score = 0;
    lives = 3;
    shark_x = 96;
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
                text_line(11, (demo_t / 30) & 1
                          ? "FOGO:JOYSTICK" : "M:TECLADO");
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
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
                if (paused) text_line(11, "PAUSA");
                else draw_play();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                if (paused) text_line(11, "PAUSA");
                else draw_play();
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
