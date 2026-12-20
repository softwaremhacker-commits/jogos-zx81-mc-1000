/*
 * TRAIN RACE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Mario Kart 8
 * Deluxe, mas nao ha edicao ZX81: e um jogo
 * de 2017 da Nintendo para o Switch (a serie
 * comecou no SNES, tambem sem ZX81).
 * Substituto: Train Race, da ICL na fita
 * Super Programs 3 (1981/82), confirmado para
 * o ZX81 (1K): tres trens largam da esquerda
 * e o jogador aposta em qual chega primeiro
 * ao outro lado; o combustivel/ritmo de cada
 * trem e aleatorio. Ainda nao convertido
 * neste conjunto. Recriacao original dessas
 * regras publicas, sem ROM, codigo ou arte
 * copiados; partida de 5 corridas, pontos e
 * velocidade sao adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 76, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria sem encadear a da ROM,
 * matriz AY reg7 reescrito a cada varredura,
 * desenho incremental, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E, SG6 -DSG6 $60
 * (A/S global, placar em letras de bloco,
 * EMU1000 nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
 */
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#define C_WALL    2
#define C_FRIGHT  0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     1
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: fundo verde, Zac-Man/pontos amarelos,
 * paredes azuis, fantasmas vermelhos */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    2
#define C_FRIGHT  2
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

static void rect(int x, int y, int w, int h,
                 unsigned char c)
{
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
    ld      (hl), 0x00  /* fundo verde CG6 */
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01}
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

static const unsigned char font[45][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2},
    {4,2,1,2,4}, {0,2,7,2,0}, {1,1,2,4,4},
    {0,2,0,2,0}, {0,0,0,0,2}, {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '+') return font[40];
    if (ch == '/') return font[41];
    if (ch == ':') return font[42];
    if (ch == '.') return font[43];
    if (ch == '=') return font[44];
    return font[0];
}

#ifndef SG6
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,(ix+4)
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
    ld b,a
    ld l,(ix+6)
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
                if (g[r] & (4 >> col)) {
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

#ifdef SG6
/* letras de bloco 3x3 (placar/painel SG6) */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (g[r * 2] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

/* linha de texto: apaga a faixa e escreve centrado.
 * row 0..11 nas telas de painel; no jogo, pos e o y
 * (pixels CG6/RG6, elementos SG6). */
static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(0, pos, 64, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row * 4, s, c);
#else
    text_at(row * 16, s, c);
#endif
}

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
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 8; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 8; i++)
        if ((cur & (1 << i)) && !(ev_prev & (1 << i))) {
            ev_char = chars[i];
            break;
        }
    ev_prev = cur;
}

static void input_reset(void)
{
    ev_prev = 0;
    ev_char = 0;
}

int held_p, held_o, held_a, held_s, held_k, held_l;

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    if (!control_joystick_mode) {
        /* P O A S K L seguradas (cerco e ajuste) */
        static const unsigned char latch[6] =
            {0xFE, 0x7F, 0xFD, 0xF7, 0xF7, 0xEF};
        static const unsigned char mask[6] =
            {0x04, 0x02, 0x01, 0x04, 0x02, 0x02};
        int *held[6];
        int i;
        held[0] = &held_p;
        held[1] = &held_o;
        held[2] = &held_a;
        held[3] = &held_s;
        held[4] = &held_k;
        held[5] = &held_l;
        for (i = 0; i < 6; i++)
            if (scan_line(latch[i]) & mask[i])
                *held[i] = 1;
        if (scan_line(0xDF) & 0x02)
            input_fire_key = 1;           /* M */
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
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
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
    static const int per[5] = {128, 500, 170, 90, 510};
    if (kind == 4)
        ay_noise(12, 8);
    beep(per[kind], 10, kind == 3 ? 6 : 3);
    if (kind == 4)
        ay_noise(16, 0);
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)
static void small_text_at(int pos, const char *s,
                          unsigned char c)
{
#ifdef SG6
    text_at(pos, s, c);
#else
    int x;
    rect(0, pos, 128, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}






/* ---------------- o jogo: Train Race ----------------
 * Tres trens largam da esquerda; o jogador
 * aposta em qual chega primeiro ao outro
 * lado. O ritmo (combustivel) de cada trem
 * e sorteado a cada corrida e varia no
 * caminho, entao a lideranca troca. Acerto
 * vale 100 pontos; partida de 5 corridas
 * (adaptacao declarada). A no titulo gira a
 * velocidade da corrida (1-3). */
#if defined(SG6)
#define COL_TRAIN0 3
#define COL_TRAIN1 1
#define COL_TRAIN2 2
#define COL_RAIL   1
#define COL_DARK   4
#define COL_FLAG   1
#elif defined(MONO)
#define COL_TRAIN0 0
#define COL_TRAIN1 0
#define COL_TRAIN2 0
#define COL_RAIL   0
#define COL_DARK   1
#define COL_FLAG   0
#else
#define COL_TRAIN0 3
#define COL_TRAIN1 1
#define COL_TRAIN2 2
#define COL_RAIL   1
#define COL_DARK   0
#define COL_FLAG   1
#endif

#define ROUNDS_TOTAL 5
#define FINISH_POS   100

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
static int train_pos[3];
static int train_drawn[3];
static int train_speed[3];
static int race_tick, sel_prev_dir, header_cache;
static int msg_cache;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static unsigned char train_color(int i)
{
    if (i == 0) return COL_TRAIN0;
    if (i == 1) return COL_TRAIN1;
    return COL_TRAIN2;
}

/* caixa em coordenadas logicas 128x192; na SG6
 * vira elementos 64x48 (x/2, y/4) */
static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static int track_y(int i)
{
    return 44 + i * 48;
}

static int train_x(int pos)
{
    return 2 + (pos * 96) / FINISH_POS;
}

static void draw_track(int i)
{
    int y, x;
    y = track_y(i);
    box_log(0, y, 128, 32, C_BG);
#ifdef SG6
    box_log(0, y + 24, 128, 4, COL_RAIL);
#else
    for (x = 2; x < 126; x += 8)
        box_log(x, y + 26, 4, 3, COL_RAIL);
    box_log(0, y + 24, 128, 2, COL_RAIL);
    box_log(0, y + 29, 128, 2, COL_RAIL);
#endif
    /* bandeira de chegada */
    box_log(122, y, 2, 24, COL_FLAG);
    box_log(124, y, 4, 4, COL_FLAG);
    box_log(122, y + 4, 4, 4, COL_DARK);
    box_log(124, y + 8, 4, 4, COL_FLAG);
}

static void draw_train_at(int i, int pos)
{
    int x, y;
    unsigned char c;
    x = train_x(pos);
    y = track_y(i);
    c = train_color(i);
    /* locomotiva vista de lado, desenho proprio */
    box_log(x + 2, y + 12, 22, 10, c);        /* corpo */
    box_log(x + 2, y + 4, 9, 9, c);           /* cabine */
    box_log(x + 4, y + 6, 5, 4, COL_DARK);    /* janela */
    box_log(x + 19, y + 6, 4, 6, COL_DARK);   /* chamine */
    box_log(x + 24, y + 16, 3, 6, c);         /* frente */
    box_log(x + 12, y + 15, 8, 3, COL_FLAG);  /* faixa */
    box_log(x + 4, y + 22, 5, 5, COL_DARK);   /* rodas */
    box_log(x + 12, y + 22, 5, 5, COL_DARK);
    box_log(x + 20, y + 22, 5, 5, COL_DARK);
    if (game_state == 2 && player_x == i)
        box_log(x + 8, y, 10, 3, COL_FLAG);   /* marca */
}

static void erase_train(int i)
{
    int x, y;
    x = train_x(train_drawn[i]);
    y = track_y(i);
    box_log(x, y, 28, 24, C_BG);
    box_log(122, y, 6, 12, C_BG);
    box_log(122, y, 2, 24, COL_FLAG);
    box_log(124, y, 4, 4, COL_FLAG);
    box_log(122, y + 4, 4, 4, COL_DARK);
    box_log(124, y + 8, 4, 4, COL_FLAG);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = level_no;
    lives = ROUNDS_TOTAL - shots_no;
    if (lives < 0) lives = 0;
    time_left = lives;
    target_x = train_pos[player_x];
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) {
        scat(buf, "-");
        num_to_str(num, -v);
    } else
        num_to_str(num, v);
    scat(buf, num);
}

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + level_no * 101 +
               hits_no * 7 + (int)hi_score * 11 +
               player_x * 1009;
    if (code == header_cache)
        return;
    header_cache = code;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CORR ", level_no);
    pair(buf, "/", ROUNDS_TOTAL);
    pair(buf, " AC ", hits_no);
    text_at(4, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CORRIDA ", level_no);
    pair(buf, "/", ROUNDS_TOTAL);
    pair(buf, " ACERTOS ", hits_no);
    pair(buf, " APOSTA ", player_x + 1);
    small_text_at(11, buf, C_ACC);
#endif
}

static void draw_msg(void)
{
    char buf[40];
    int code = msg_id * 100 + player_x * 10 + player_y;
    if (code == msg_cache)
        return;
    msg_cache = code;
    buf[0] = 0;
    if (msg_id == 1) {
#ifdef SG6
        pair(buf, "APOSTE: TREM ", player_x + 1);
#else
        pair(buf, "ESCOLHA O TREM ", player_x + 1);
        scat(buf, " E CONFIRME");
#endif
    } else if (msg_id == 2) {
#ifdef SG6
        scat(buf, "CORRENDO!");
#else
        scat(buf, "LARGARAM! QUEM CHEGA?");
#endif
    } else if (msg_id == 3) {
#ifdef SG6
        pair(buf, "TREM ", player_y + 1);
        scat(buf, " VENCEU!");
#else
        pair(buf, "O TREM ", player_y + 1);
        scat(buf, " CHEGOU PRIMEIRO!");
#endif
    } else if (msg_id == 4) {
#ifdef SG6
        pair(buf, "TREM ", player_y + 1);
        scat(buf, ": ACERTOU!");
#else
        pair(buf, "TREM ", player_y + 1);
        scat(buf, " VENCEU! ACERTOU +100");
#endif
    } else {
#ifdef SG6
        pair(buf, "TREM ", player_y + 1);
        scat(buf, ": ERROU");
#else
        pair(buf, "TREM ", player_y + 1);
        scat(buf, " VENCEU. NAO FOI DESSA");
#endif
    }
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_field(void)
{
    int i;
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    for (i = 0; i < 3; i++) {
        draw_track(i);
        draw_train_at(i, train_pos[i]);
        train_drawn[i] = train_pos[i];
    }
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i, save_state;
    save_state = game_state;
    game_state = 3;             /* sem marca de aposta */
    /* tres trens em miniatura nas faixas do titulo */
    {
        int saved_pos[3];
        for (i = 0; i < 3; i++) {
            saved_pos[i] = train_pos[i];
            train_pos[i] = 12 + i * 26;
        }
        for (i = 0; i < 3; i++) {
            int y;
            y = 8 + i * 16;
            box_log(0, y + 12, 128, 2, COL_RAIL);
            box_log(train_x(train_pos[i]) + 2, y, 22, 10,
                    train_color(i));
            box_log(train_x(train_pos[i]) + 4, y - 4, 8, 5,
                    train_color(i));
            box_log(train_x(train_pos[i]) + 19, y - 3, 4, 4,
                    COL_DARK);
        }
        for (i = 0; i < 3; i++)
            train_pos[i] = saved_pos[i];
    }
    game_state = save_state;
}

static void draw_title(void)
{
    static const char *const ls[6] = {"TRAIN RACE",
        "ZX81 1981", "APOSTE NO TREM",
        "A VEL H AJUDA", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "VELOCIDADE ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "TRES TRENS LARGAM", "APOSTE EM UM",
        "RITMO E SORTEADO", "ACERTO VALE 100",
        "CINCO CORRIDAS", "A/L OU O/P ESCOLHE",
        "M CONFIRMA APOSTA", "JOYSTICK ESCOLHE",
        "FOGO CONFIRMA", "A VELOCIDADE",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA PARTIDA", C_ACC);
    buf[0] = 0;
    pair(buf, "ACERTOS ", hits_no);
    pair(buf, "/", ROUNDS_TOTAL);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (hits_no >= 4)
        scat(buf, "OLHO DE FERROVIARIO!");
    else if (hits_no >= 2)
        scat(buf, "BOM APOSTADOR");
    else
        scat(buf, "A SORTE NAO AJUDOU");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_race(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        train_pos[i] = 0;
        train_drawn[i] = 0;
        train_speed[i] = 1 + (int)(rnd() % 3U);
    }
    player_y = 0;
    race_tick = 0;
    sel_prev_dir = 0;
    msg_id = 1;
    game_state = 2;
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(12345 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    level_no = 1;
    player_x = 0;
    setup_race();
    sfx_flag();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void start_race(void)
{
    int i;
    for (i = 0; i < 3; i++)
        train_speed[i] = 1 + (int)(rnd() % 3U);
    game_state = 3;
    race_tick = 0;
    draw_field();
    set_msg(2);
    sfx_flag();
}

static void finish_race(void)
{
    int i, best;
    best = -1;
    player_y = 0;
    for (i = 0; i < 3; i++)
        if (train_pos[i] > best) {
            best = train_pos[i];
            player_y = i;
        }
    shots_no++;
    game_state = 4;
    set_msg(3);
    sync_score();
    draw_header();
    if (player_y == player_x) {
        hits_no++;
        score += 100;
        sync_score();
        header_cache = -30000;
        draw_header();
        sfx_fanfare();
        set_msg(4);
    } else {
        deaths++;
        sfx_bad();
        set_msg(5);
    }
}

static void race_frame(void)
{
    int i, period;
    period = 7 - skill_mode * 2;    /* vel 1:5 2:3 3:1 */
    if (period < 1) period = 1;
    race_tick++;
    if (race_tick < period)
        return;
    race_tick = 0;
    for (i = 0; i < 3; i++) {
        train_pos[i] += train_speed[i] +
                        (int)(rnd() % 4U);
        if (train_pos[i] > FINISH_POS)
            train_pos[i] = FINISH_POS;
    }
    for (i = 0; i < 3; i++)
        if (train_pos[i] != train_drawn[i]) {
            erase_train(i);
            draw_train_at(i, train_pos[i]);
            train_drawn[i] = train_pos[i];
        }
    if ((frame_no & 7) == 0)
        ay_tone(0, 300, 5);
    else if ((frame_no & 7) == 4)
        ay_tone(0, 0, 0);
    sync_score();
    for (i = 0; i < 3; i++)
        if (train_pos[i] >= FINISH_POS) {
            finish_race();
            return;
        }
}

static void choose_frame(int input)
{
    int dir;
    dir = 0;
    if (!control_joystick_mode) {
        if (held_a || held_o) dir = -1;
        if (held_l || held_p) dir = 1;
    } else {
        if (input & MOVE_LEFT) dir = -1;
        if (input & MOVE_RIGHT) dir = 1;
    }
    if (dir != 0 && dir != sel_prev_dir) {
        player_x += dir;
        if (player_x < 0) player_x = 2;
        if (player_x > 2) player_x = 0;
        draw_field();
        ay_tone(0, 170, 7);
    }
    sel_prev_dir = dir;
    if ((frame_no & 7) == 0)
        ay_tone(0, 0, 0);
}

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
    volatile unsigned char *page =
        (volatile unsigned char *)0x0100;
    memset((void *)page, 0xFF, 256);
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    memset((void *)MC_RECORD, 0, 16);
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
    int i;
    round_no = 7601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    lives = ROUNDS_TOTAL;
    level_no = 1;
    player_x = 0;
    player_y = 0;
    for (i = 0; i < 3; i++) {
        train_pos[i] = 0;
        train_drawn[i] = 0;
        train_speed[i] = 2;
    }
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
    draw_title();
    for (;;) {
        int input, confirm;
        poll_input();
        input = read_input();
        frame_no++;
        confirm = 0;
        if (control_joystick_mode) {
            if (ev_char == '9') confirm = 1;
        } else {
            if (ev_char == 'M' || ev_char == '\\' ||
                ev_char == '[')
                confirm = 1;
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (confirm) {
                start_race();
            } else
                choose_frame(input);
        } else if (game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else
                race_frame();
        } else if (game_state == 4) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (confirm) {
                if (level_no >= ROUNDS_TOTAL) {
                    game_over();
                } else {
                    level_no++;
                    setup_race();
                }
            }
        }
        frame_wait();
    }
    return 0;
}
