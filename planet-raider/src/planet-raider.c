/*
 * PLANET RAIDER MC-1000 - conversao
 * --------------------------------------
 * TROCA DECLARADA: Terraria nao teve
 * edicao ZX81 confirmada nas descricoes
 * publicas (jogo de 2011, sem edicao
 * Sinclair); entrou PLANET RAIDER
 * (Novus Software, 1983), classico com
 * edicao ZX81 de 16K confirmada: recolher
 * combustivel de quatro depositos sob
 * gravidade, com impulso e rotacao,
 * fugindo de bunkers e de um OVNI.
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
 * PLANET RAIDER (Novus Software, 1983),
 * confirmado nas descricoes publicas com
 * edicao para o ZX81 de 16K e regras
 * publicas (resenha da epoca): a nave sai
 * da base para um sistema satelite, onde
 * deve recolher combustivel de quatro
 * depositos antes da etapa seguinte, em
 * que mais combustivel deve ser roubado;
 * durante a missao os bunkers inimigos
 * atiram nela e um OVNI guardiao deve ser
 * evitado; a gravidade puxa a nave de
 * volta a superficie o tempo todo, e o
 * controle e por impulso para a frente e
 * rotacao horaria/antihoraria - o segredo
 * e controlar bem a nave.
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo,
 * mapa ou desenho original foi copiado:
 * terreno, posicoes e desenhos sao novos,
 * seguindo as regras publicas acima.
 * Adaptacoes declaradas: tres etapas
 * (planetas), cada uma com 4 depositos de
 * combustivel para recolher tocando neles;
 * recolher vale 100 pontos e enche o
 * tanque; completar a etapa vale 500 e
 * avanca (mais bunkers, OVNI mais rapido);
 * vencer e completar a terceira etapa.
 * A inclinacao tem 5 posicoes (rotacao
 * para os lados) e o impulso acelera na
 * direcao do nariz, gastando combustivel;
 * para baixo e freio. Bater no terreno
 * fora da base, ser atingido por tiro de
 * bunker ou colidir com o OVNI custa uma
 * das 3 vidas; pousar devagar na base e
 * seguro. Sem combustivel nao ha impulso
 * e a gravidade decide.
 * TROCA DECLARADA: o jogo pedido era
 * Terraria, mas nao se confirmou edicao
 * ZX81 dele nas descricoes publicas (e um
 * jogo de 2011, sem edicao Sinclair).
 * No lugar entrou PLANET RAIDER, classico
 * ZX81 confirmado e ainda nao convertido:
 * nao havia pasta planet-raider entre os
 * jogos ja convertidos (conferido em
 * jogos-zx81-mc1000-github/repo/) nem
 * entre as pastas ja existentes da
 * sequencia 74 no momento da reserva
 * (ghost-hunt e midway-campaign-zx81), e
 * a pasta foi reservada de imediato.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 74 do conjunto ZX 81 - MC 1000.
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
int score, lives, stage, won;
int ship_x, ship_y;       /* pixels logicos 128x192 */
int ship_vx, ship_vy;     /* 1/16 de pixel por quadro */
int angle;                /* -2..2, 0 = nariz para cima */
int fuel, dumps_got, collected, crashes, shots_fired;
int crash_reason; /*1 solo 2 ovni 3 tiro*/
int ufo_x, ufo_y;
int dump_x[4], dump_y[4], dump_on[4];
static int ship_px, ship_py;   /* posicao em 1/16 */
static int prev_sx, prev_sy, prev_angle, prev_flame;
static int prev_ux, prev_uy;
static int ufo_px;
static int thrusting, rot_timer, fuel_timer;
static int bunker_x[4], bunker_t[4], bunker_n;
static int bul_x[4], bul_y[4], bul_vx[4], bul_vy[4];
static int bul_on[4], prev_bx[4], prev_by[4];
static unsigned int rng_state;
static int hud_cache;
static int prev_input;

/* altura do solo (y do topo) por segmento de 8 px */
static const unsigned char profile[3][16] = {
    {168,168,152,160,142,154,164,168,
     148,158,140,152,162,168,158,168},
    {168,168,146,158,136,150,162,170,
     142,154,134,148,160,168,152,166},
    {168,168,150,140,156,138,152,164,
     144,136,152,142,158,168,148,162}
};
static const unsigned char dump_home[3][4] = {
    {36, 68, 92, 116}, {36, 68, 92, 116}, {28, 60, 92, 116}
};
static const unsigned char bunker_home[3][4] = {
    {52, 104, 0, 0}, {52, 84, 108, 0}, {44, 68, 84, 108}
};
static const signed char bob[8] = {0,3,5,3,0,-3,-5,-3};

static int ground_y(int x)
{
    if (x < 0) x = 0;
    if (x > 127) x = 127;
    return profile[stage - 1][x >> 3];
}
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
        (unsigned char)stage;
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
static void draw_stars(void)
{
    static const unsigned char sx[14] = {
        8,24,41,57,73,90,106,120,16,48,80,112,33,65
    };
    static const unsigned char sy[14] = {
        26,44,30,52,24,46,32,54,66,74,68,78,88,96
    };
    int i;
    for (i = 0; i < 14; i++)
        rect(sx[i], sy[i], 2, 2, C_TXT);
}
static void draw_dump(int i)
{
    if (!dump_on[i]) return;
    rect(dump_x[i] - 4, dump_y[i] - 8, 9, 8, C_DUMP);
    rect(dump_x[i] - 2, dump_y[i] - 11, 5, 3, C_TXT);
}
static void draw_bunker(int i)
{
    int gy = ground_y(bunker_x[i]);
    rect(bunker_x[i] - 4, gy - 6, 9, 6, C_BUNKER);
    rect(bunker_x[i] - 1, gy - 9, 3, 4, C_BUNKER);
}
static void draw_ground_strip(int x0, int x1)
{
    int seg, i;
    if (x0 < 0) x0 = 0;
    if (x1 > 127) x1 = 127;
    for (seg = x0 >> 3; seg <= (x1 >> 3); seg++) {
        int gy = profile[stage - 1][seg];
        rect(seg * 8, gy, 8, 192 - gy, C_GND);
        rect(seg * 8, gy, 8, 2, C_TXT);
    }
    if (x0 < 24)
        rect(2, 166, 20, 3, C_PAD);
    for (i = 0; i < 4; i++)
        if (dump_x[i] >= x0 - 6 && dump_x[i] <= x1 + 6)
            draw_dump(i);
    for (i = 0; i < bunker_n; i++)
        if (bunker_x[i] >= x0 - 6 && bunker_x[i] <= x1 + 6)
            draw_bunker(i);
}
static void draw_terrain(void)
{
    draw_ground_strip(0, 127);
    /* torre da base */
    rect(2, 148, 4, 18, C_BUNKER);
    rect(2, 144, 6, 4, C_TXT);
}
static void draw_ship_at(int x, int y, int ang, int flame)
{
    rect(x - 4, y, 9, 4, C_SHIP);
    rect(x - 1 + ang * 2, y - 3, 3, 3, C_SHIP);
    rect(x - 5, y + 3, 3, 3, C_DUMP);
    rect(x + 3, y + 3, 3, 3, C_DUMP);
    if (flame)
        rect(x - 1 - ang, y + 5, 3, 5, C_DUMP);
}
static void erase_ship(void)
{
    rect(prev_sx - 6, prev_sy - 5, 13, 16, C_BG);
    if (prev_sy + 11 > ground_y(prev_sx))
        draw_ground_strip(prev_sx - 6, prev_sx + 6);
}
static void draw_ufo_at(int x, int y)
{
    rect(x - 6, y, 13, 3, C_UFO);
    rect(x - 3, y - 3, 7, 3, C_TXT);
    rect(x - 4, y + 3, 2, 2, C_DUMP);
    rect(x + 3, y + 3, 2, 2, C_DUMP);
}
static void draw_hud(void)
{
    char buf[20];
    int key = score * 1000 + lives * 100 + stage * 10
        + dumps_got;
    if (key != hud_cache) {
        hud_cache = key;
        scopy(buf, "P");
        scat_num(buf, "", score);
        scat(buf, " V");
        scat_num(buf, "", lives);
        scat(buf, " E");
        scat_num(buf, "", stage);
        scat(buf, " D");
        scat_num(buf, "", dumps_got);
        scat(buf, "/4");
        text_line(0, buf);
    }
    /* barra de combustivel */
    rect(0, 14, 128, 2, C_BG);
    if (fuel > 0)
        rect(0, 14, fuel * 128 / 100, 2, C_DUMP);
}
static void draw_play(void)
{
    int i;
    clear_screen();
    hud_cache = -1;
    draw_stars();
    draw_terrain();
    draw_ufo_at(ufo_x, ufo_y);
    prev_ux = ufo_x; prev_uy = ufo_y;
    for (i = 0; i < 4; i++) {
        prev_bx[i] = -10; prev_by[i] = -10;
    }
    draw_ship_at(ship_x, ship_y, angle, 0);
    prev_sx = ship_x; prev_sy = ship_y;
    prev_angle = angle; prev_flame = 0;
    draw_hud();
}
static void draw_scene(void)
{
    draw_stars();
    draw_terrain();
    draw_ufo_at(96, 44);
    draw_ship_at(40, 84, 1, 1);
    draw_ship_at(84, 100, -1, 0);
}
static void setup_stage(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        dump_x[i] = dump_home[stage - 1][i];
        dump_y[i] = ground_y(dump_x[i]);
        dump_on[i] = 1;
        bul_on[i] = 0;
        bunker_x[i] = bunker_home[stage - 1][i];
        bunker_t[i] = 90 + i * 60;
    }
    bunker_n = stage + 1;
    dumps_got = 0;
    fuel = 100;
    ufo_px = 100 * 16;
    ufo_x = 100;
    ufo_y = 38;
}
static void respawn(void)
{
    ship_px = 12 * 16;
    ship_py = 160 * 16;
    ship_x = 12; ship_y = 160;
    ship_vx = 0; ship_vy = 0;
    angle = 0;
    thrusting = 0;
    if (fuel < 50) fuel = 50;
}
static void draw_title(void)
{
    clear_screen();
    text_line(0, "PLANET RAIDER");
    text_line(1, "ROUBE FUEL!");
    draw_scene();
    text_line(7, "4 DEPOSITOS");
    text_line(8, "POR PLANETA");
    text_line(9, "CUIDADO: OVNI");
    text_line(10, "E BUNKERS!");
    text_line(11, "H:AJUDA");
}
static void setup_title(void)
{
    game_state = 0;
    paused = 0;
    demo_t = 0;
    stage = 1;
    setup_stage();
    respawn();
    draw_title();
}
static void draw_help(void)
{
    clear_screen();
    text_line(0, "COMO JOGAR");
    text_line(1, "GRAVIDADE PUXA");
    text_line(2, "A NAVE P/BAIXO");
    text_line(3, "ESQ/DIR:GIRA");
    text_line(4, "CIMA/FOGO:");
    text_line(5, "IMPULSO");
    text_line(6, "BAIXO:FREIO");
    text_line(7, "TOQUE 4 TANQUES");
    text_line(8, "FUJA DO OVNI");
    text_line(9, "E DOS TIROS");
    text_line(10, "POUSE NA BASE");
    text_line(11, "M:VOLTA");
}
static void end_game(int victory)
{
    char buf[20];
    game_state = 3;
    won = victory;
    mirror_score();
    clear_screen();
    text_line(0, victory ? "VITORIA!" : "FIM DE JOGO");
    text_line(1, victory ? "FUEL ROUBADO!" : "NAVE PERDIDA");
    draw_scene();
    scopy(buf, "PONTOS:");
    scat_num(buf, "", score);
    text_line(8, buf);
    scopy(buf, "TANQUES:");
    scat_num(buf, "", collected);
    text_line(9, buf);
    text_line(11, "FOGO:TITULO");
    if (victory) sfx_fanfare();
    else sfx_doom();
}
static void crash(int reason)
{
    crash_reason = reason;
    crashes++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        end_game(0);
        return;
    }
    respawn();
    draw_play();
}
static void collect_dump(int i)
{
    dump_on[i] = 0;
    dumps_got++;
    collected++;
    score += 100;
    fuel += 40;
    if (fuel > 100) fuel = 100;
    mirror_score();
    /* apaga o tanque e redesenha o solo */
    rect(dump_x[i] - 6, dump_y[i] - 13, 13, 13, C_BG);
    draw_ground_strip(dump_x[i] - 6, dump_x[i] + 6);
    ship_vy = -10;
    sfx_ok();
    if (dumps_got >= 4) {
        score += 500;
        mirror_score();
        if (stage >= 3) {
            end_game(1);
            return;
        }
        stage++;
        setup_stage();
        respawn();
        draw_play();
        sfx_fanfare();
    }
}
static void fire_bunker(int i)
{
    int j, dx, dy, steps, gy;
    for (j = 0; j < 4; j++)
        if (!bul_on[j])
            break;
    if (j >= 4) return;
    gy = ground_y(bunker_x[i]);
    dx = ship_x + rnd(85) - 42 - bunker_x[i];
    dy = ship_y + rnd(65) - 32 - (gy - 10);
    steps = dx < 0 ? -dx : dx;
    if ((dy < 0 ? -dy : dy) > steps)
        steps = dy < 0 ? -dy : dy;
    if (steps < 1) steps = 1;
    bul_on[j] = 1;
    bul_x[j] = bunker_x[i] * 16;
    bul_y[j] = (gy - 10) * 16;
    bul_vx[j] = dx * 12 / steps;
    bul_vy[j] = dy * 12 / steps;
    prev_bx[j] = bunker_x[i];
    prev_by[j] = gy - 10;
    shots_fired++;
    tone_short(700);
}
static int iabs(int v) { return v < 0 ? -v : v; }

static void play_step(int input, int fire_edge)
{
    int i, flame;
    (void)fire_edge;
    /* rotacao: toque ou repeticao segurando */
    if (input & (MOVE_LEFT | MOVE_RIGHT)) {
        if (rot_timer <= 0) {
            if (input & MOVE_LEFT) {
                if (angle > -2) angle--;
            } else {
                if (angle < 2) angle++;
            }
            rot_timer = 7;
            tone_short(320);
        } else {
            rot_timer--;
        }
    } else {
        rot_timer = 0;
    }
    /* impulso na direcao do nariz */
    thrusting = 0;
    if ((input & (MOVE_FIRE | MOVE_UP)) && fuel > 0) {
        thrusting = 1;
        ship_vx += angle;
        ship_vy -= 5 - iabs(angle);
        fuel_timer++;
        if (fuel_timer >= 10) {
            fuel_timer = 0;
            if (fuel > 0) fuel--;
        }
        ay_tone(0, 220, 7);
        sound_timer_g = 2;
    }
    /* freio */
    if (input & MOVE_DOWN) {
        ship_vx = ship_vx * 3 / 4;
        ship_vy = ship_vy * 3 / 4;
    }
    /* gravidade e limites de velocidade */
    ship_vy += 1;
    if (ship_vy > 26) ship_vy = 26;
    if (ship_vy < -30) ship_vy = -30;
    if (ship_vx > 30) ship_vx = 30;
    if (ship_vx < -30) ship_vx = -30;
    if ((frame_no & 15) == 0 && !thrusting) {
        if (ship_vx > 0) ship_vx--;
        if (ship_vx < 0) ship_vx++;
    }
    ship_px += ship_vx;
    ship_py += ship_vy;
    if (ship_px < 6 * 16) { ship_px = 6 * 16; ship_vx = 0; }
    if (ship_px > 122 * 16) {
        ship_px = 122 * 16; ship_vx = 0;
    }
    if (ship_py < 20 * 16) {
        ship_py = 20 * 16;
        if (ship_vy < 0) ship_vy = 0;
    }
    ship_x = ship_px >> 4;
    ship_y = ship_py >> 4;

    /* recolher deposito (antes do choque com o solo) */
    for (i = 0; i < 4; i++) {
        if (dump_on[i]
            && iabs(ship_x - dump_x[i]) <= 9
            && ship_y + 6 >= dump_y[i] - 14
            && ship_y <= dump_y[i]) {
            collect_dump(i);
            if (game_state != 2) return;
            break;
        }
    }
    /* solo: pouso na base ou choque */
    if (ship_y + 6 >= ground_y(ship_x)) {
        if (ship_x <= 20 && ship_vy <= 14
            && iabs(ship_vx) <= 14) {
            ship_py = 160 * 16;
            ship_y = 160;
            ship_vy = 0;
            ship_vx = ship_vx * 3 / 4;
        } else {
            crash(1);
            return;
        }
    }
    /* OVNI guardiao persegue na horizontal */
    if (ufo_px < ship_px) ufo_px += 3 + stage * 2;
    if (ufo_px > ship_px) ufo_px -= 3 + stage * 2;
    ufo_x = ufo_px >> 4;
    ufo_y = 38 + bob[(frame_no >> 3) & 7];
    if (iabs(ship_x - ufo_x) <= 8
        && iabs(ship_y - ufo_y) <= 7) {
        crash(2);
        return;
    }
    /* bunkers atiram */
    for (i = 0; i < bunker_n; i++) {
        bunker_t[i]--;
        if (bunker_t[i] <= 0) {
            bunker_t[i] = 430 + rnd(140) - stage * 25;
            if (iabs(ship_x - bunker_x[i]) < 55
                && ship_y < ground_y(bunker_x[i]) - 34)
                fire_bunker(i);
        }
    }
    /* tiros */
    for (i = 0; i < 4; i++) {
        if (!bul_on[i]) continue;
        bul_x[i] += bul_vx[i];
        bul_y[i] += bul_vy[i];
        if (bul_x[i] < 0 || bul_x[i] > 127 * 16
            || bul_y[i] < 16 * 16
            || (bul_y[i] >> 4) >= ground_y(bul_x[i] >> 4)) {
            bul_on[i] = 0;
            rect(prev_bx[i] - 1, prev_by[i] - 1, 3, 3, C_BG);
            continue;
        }
        if (iabs((bul_x[i] >> 4) - ship_x) <= 3
            && iabs((bul_y[i] >> 4) - ship_y) <= 3) {
            bul_on[i] = 0;
            crash(3);
            return;
        }
    }
    /* desenho incremental: OVNI, tiros, nave, HUD */
    if (ufo_x != prev_ux || ufo_y != prev_uy) {
        rect(prev_ux - 7, prev_uy - 4, 15, 10, C_BG);
        draw_ufo_at(ufo_x, ufo_y);
        prev_ux = ufo_x; prev_uy = ufo_y;
    }
    for (i = 0; i < 4; i++) {
        int bx, by;
        if (!bul_on[i]) continue;
        bx = bul_x[i] >> 4;
        by = bul_y[i] >> 4;
        if (bx != prev_bx[i] || by != prev_by[i]) {
            rect(prev_bx[i] - 1, prev_by[i] - 1, 3, 3, C_BG);
            rect(bx - 1, by - 1, 3, 3, C_BULLET);
            prev_bx[i] = bx; prev_by[i] = by;
        }
    }
    flame = thrusting ? (1 + (frame_no & 1)) : 0;
    if (ship_x != prev_sx || ship_y != prev_sy
        || angle != prev_angle || flame != prev_flame) {
        erase_ship();
        draw_ship_at(ship_x, ship_y, angle, flame);
        prev_sx = ship_x; prev_sy = ship_y;
        prev_angle = angle; prev_flame = flame;
    }
    draw_hud();
}
static void new_game(void)
{
    score = 0;
    lives = 3;
    stage = 1;
    won = 0;
    collected = 0;
    crashes = 0;
    shots_fired = 0;
    paused = 0;
    rng_state = 0xACE1U + (unsigned int)frame_no;
    setup_stage();
    respawn();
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
    stage = 1;
    ship_x = 12;
    ship_y = 160;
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
