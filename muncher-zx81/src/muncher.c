/*
 * MUNCHER! ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Super Smash
 * Bros. Ultimate, mas nao ha edicao ZX81: e
 * um jogo de luta de 2018 (Bandai Namco/Sora,
 * Nintendo) so para Nintendo Switch.
 * Substituto: Muncher!, da Silversoft (1982),
 * confirmado para o ZX81 e ainda nao
 * convertido neste conjunto (Munchees e outro
 * jogo, ja convertido): clone de Pac-Man em
 * que o comedor limpa o labirinto de pontos
 * fugindo de quatro fantasmas; pilulas de
 * poder invertem a caca por instantes e uma
 * fruta-bonus aparece no meio da limpeza.
 * Labirinto e desenhos proprios. Recriacao
 * original dessas regras publicas, sem ROM,
 * codigo ou arte copiados.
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






/* ---------------- o jogo: Muncher! ----------------
 * O comedor limpa os pontos do labirinto (10
 * cada) fugindo de quatro fantasmas. As
 * quatro pilulas de poder (50) deixam os
 * fantasmas azuis e comiveis em cadeia
 * (200/400/800/1600) por alguns segundos.
 * Com 60 pontos restando surge uma fruta
 * (300) sob a casa dos fantasmas. Comer tudo
 * passa de nivel; cinco niveis de velocidade
 * e depois ritmo maximo. Tres vidas, vida
 * extra aos 10000; o tunel lateral atravessa.
 * Labirinto proprio, diferente do original. */
#if defined(SG6)
#define COL_WALL  2
#define COL_DOT   1
#define COL_CAR   1
#define COL_GHOST 3
#define COL_FRIGHT 2
#define COL_EYE   1
#define COL_DARK  4
#elif defined(MONO)
#define COL_WALL  0
#define COL_DOT   0
#define COL_CAR   0
#define COL_GHOST 0
#define COL_FRIGHT 0
#define COL_EYE   1
#define COL_DARK  1
#else
#define COL_WALL  2
#define COL_DOT   1
#define COL_CAR   1
#define COL_GHOST 3
#define COL_FRIGHT 2
#define COL_EYE   0
#define COL_DARK  0
#endif

static const char *const maze[16] = {
    "################",
    "#o..#......#..o#",
    "#.#.#.####.#.#.#",
    "#.#..........#.#",
    "#.###.#..#.###.#",
    "#.....#..#.....#",
    "###.#.#..#.#.###",
    "......#  #......",
    "###.#.####.#.###",
    "#.....#..#.....#",
    "#.###.#..#.###.#",
    "#.#..........#.#",
    "#.#.#.####.#.#.#",
    "#o..#......#..o#",
    "#......##......#",
    "################"
};

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int ghost_x[4], ghost_y[4];
static unsigned char dots[16][16]; /* 0 nada 1 ponto 2 pilula */
static int dots_left, fright_timer;
static int pdir_x, pdir_y, want_x, want_y;
static int gdir_x[4], gdir_y[4];
static int fright_chain, extra_life_done;
static int move_tick, ghost_tick, blink_on;
static int header_cache, msg_cache, seed_no;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static int is_wall(int x, int y)
{
    if (y < 0 || y > 15)
        return 1;
    x = (x + 16) & 15;
    return maze[y][x] == '#';
}

/* caixa dentro da casa (cx,cy): deslocamentos em
 * pixels CG6 (casa 8x10); SG6 casa 4x2 elementos */
static void cell_box(int cx, int cy, int ox, int oy,
                     int w, int h, unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h / 5;
    if (eh < 1) eh = 1;
    rect_el(cx * 4 + (ox >> 1), 8 + cy * 2 + oy / 5,
            ew, eh, c);
#else
    rect(cx * 8 + ox, 20 + cy * 10 + oy, w, h, c);
#endif
}

static void draw_cell_base(int cx, int cy)
{
    if (maze[cy][cx] == '#') {
        cell_box(cx, cy, 0, 0, 8, 10, COL_WALL);
        cell_box(cx, cy, 1, 1, 6, 2, C_BG);
    } else {
        cell_box(cx, cy, 0, 0, 8, 10, C_BG);
        if (dots[cy][cx] == 1)
            cell_box(cx, cy, 3, 4, 2, 2, COL_DOT);
        else if (dots[cy][cx] == 2 && blink_on)
            cell_box(cx, cy, 1, 2, 6, 6, COL_DOT);
        else if (dots[cy][cx] == 3) {
            cell_box(cx, cy, 2, 4, 4, 4, COL_GHOST);
            cell_box(cx, cy, 4, 1, 1, 3, COL_DOT);
        }
    }
}

static void draw_car(int cx, int cy, unsigned char body,
                     int dx, int dy, int is_ghost)
{
    if (is_ghost) {
        /* fantasma: cupula, saia dentada, olhos */
        cell_box(cx, cy, 1, 1, 6, 7, body);
        cell_box(cx, cy, 2, 0, 4, 2, body);
        cell_box(cx, cy, 1, 8, 1, 2, body);
        cell_box(cx, cy, 3, 8, 2, 2, body);
        cell_box(cx, cy, 6, 8, 1, 2, body);
        cell_box(cx, cy, 2, 3, 1, 2, COL_EYE);
        cell_box(cx, cy, 5, 3, 1, 2, COL_EYE);
    } else {
        /* comedor redondo com boca na direcao */
        cell_box(cx, cy, 1, 1, 6, 8, body);
        cell_box(cx, cy, 2, 0, 4, 10, body);
        cell_box(cx, cy, 0, 3, 8, 4, body);
        if (dx > 0)
            cell_box(cx, cy, 5, 4, 3, 2, C_BG);
        else if (dx < 0)
            cell_box(cx, cy, 0, 4, 3, 2, C_BG);
        else if (dy > 0)
            cell_box(cx, cy, 3, 7, 2, 3, C_BG);
        else
            cell_box(cx, cy, 3, 0, 2, 3, C_BG);
        cell_box(cx, cy, 3, 2, 1, 1, COL_DARK);
    }
}

static void draw_sprites(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_car(ghost_x[i], ghost_y[i],
                 fright_timer > 0 ? COL_FRIGHT : COL_GHOST,
                 gdir_x[i], gdir_y[i], 1);
    draw_car(player_x, player_y, COL_CAR,
             pdir_x, pdir_y, 0);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = level_no;
    target_x = dots_left;
    time_left = fright_timer;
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
    int code = (int)score * 3 + lives * 101 +
               level_no * 7 + (int)hi_score * 11;
    if (code == header_cache)
        return;
    header_cache = code;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VIDAS ", lives);
    pair(buf, " NIVEL ", level_no);
    text_at(4, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VIDAS ", lives);
    pair(buf, " NIVEL ", level_no);
    pair(buf, " RESTAM ", dots_left);
    small_text_at(11, buf, C_ACC);
#endif
}

static void draw_msg(void)
{
    const char *s;
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
#ifdef SG6
    if (msg_id == 2) s = "CACE-OS!";
    else if (msg_id == 3) s = "PEGARAM!";
    else if (msg_id == 4) s = "NIVEL NOVO!";
    else s = "COMA OS PONTOS!";
#else
    if (msg_id == 2) s = "PILULA! CACE OS FANTASMAS!";
    else if (msg_id == 3) s = "PEGARAM O COMEDOR!";
    else if (msg_id == 4) s = "LABIRINTO LIMPO! NIVEL NOVO!";
    else s = "LIMPE O LABIRINTO E FUJA!";
#endif
#ifdef SG6
    text_at(44, s, C_ACC);
#else
    small_text_at(182, s, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_field(void)
{
    int x, y;
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
            draw_cell_base(x, y);
    draw_sprites();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 2, COL_WALL);
    for (i = 0; i < 8; i++)
        rect_el(4 + i * 8, 4, 2, 1, COL_DOT);
    rect_el(10, 5, 16, 5, COL_CAR);
    rect_el(22, 7, 4, 1, C_BG);
    rect_el(42, 5, 16, 5, COL_GHOST);
    rect_el(46, 7, 2, 2, COL_EYE);
    rect_el(52, 7, 2, 2, COL_EYE);
#else
    rect(0, 0, 128, 10, COL_WALL);
    for (i = 0; i < 8; i++)
        rect(8 + i * 16, 18, 4, 4, COL_DOT);
    rect(16, 28, 34, 22, COL_CAR);
    rect(22, 24, 22, 30, COL_CAR);
    rect(38, 36, 14, 6, C_BG);
    rect(76, 28, 34, 22, COL_GHOST);
    rect(82, 24, 22, 6, COL_GHOST);
    rect(84, 36, 5, 7, COL_EYE);
    rect(98, 36, 5, 7, COL_EYE);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {"MUNCHER!",
        "ZX81 1982", "COMA OS PONTOS",
        "A NIVEL H AJUDA", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "COMA OS PONTOS", "PONTO VALE 10",
        "PILULA VALE 50", "AZUL 200 A 1600",
        "FRUTA VALE 300", "QUATRO FANTASMAS",
        "CINCO NIVEIS", "TUNEL ATRAVESSA",
        "A/L O/P K/S", "JOYSTICK DIRIGE",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DE JOGO", C_ACC);
    panel_line(5, "PEGARAM TODOS", C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "COMIDOS ", shots_no);
    pair(buf, " FANTASMAS ", hits_no);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void reset_positions(void)
{
    player_x = 7;
    player_y = 14;
    pdir_x = -1;
    pdir_y = 0;
    want_x = -1;
    want_y = 0;
    ghost_x[0] = 7;  ghost_y[0] = 6;
    ghost_x[1] = 8;  ghost_y[1] = 6;
    ghost_x[2] = 7;  ghost_y[2] = 7;
    ghost_x[3] = 8;  ghost_y[3] = 7;
    gdir_x[0] = 0;   gdir_y[0] = -1;
    gdir_x[1] = 0;   gdir_y[1] = -1;
    gdir_x[2] = -1;  gdir_y[2] = 0;
    gdir_x[3] = 1;   gdir_y[3] = 0;
    fright_timer = 0;
    move_tick = 0;
    ghost_tick = 0;
}

static void reset_dots(void)
{
    int x, y;
    dots_left = 0;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++) {
            if (maze[y][x] == '.') {
                dots[y][x] = 1;
                dots_left++;
            } else if (maze[y][x] == 'o') {
                dots[y][x] = 2;
                dots_left++;
            } else
                dots[y][x] = 0;
        }
    dots[14][7] = 0;
    dots_left--;
}

static void setup_game(void)
{
    games++;
    seed_no = 12345 + frame_no * 97 + games * 7919;
    rng_state = (unsigned int)seed_no;
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    lives = 3;
    level_no = skill_mode;
    blink_on = 1;
    fright_chain = 0;
    extra_life_done = 0;
    msg_id = 1;
    game_state = 2;
    reset_dots();
    reset_positions();
    draw_field();
    sfx_flag();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_boom();
}

static void erase_sprites(void)
{
    int i;
    draw_cell_base(player_x, player_y);
    for (i = 0; i < 4; i++)
        draw_cell_base(ghost_x[i], ghost_y[i]);
}

static int ghost_period(void)
{
    int p;
    p = 8 - level_no;          /* nivel 5: 3 (rapido) */
    if (p < 3) p = 3;
    if (fright_timer > 0)
        p += 2;
    return p;
}

static void check_collisions(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (ghost_x[i] == player_x &&
            ghost_y[i] == player_y) {
            if (fright_timer > 0) {
                score += 200 << fright_chain;
                if (fright_chain < 3)
                    fright_chain++;
                hits_no++;
                ghost_x[i] = 7 + (i & 1);
                ghost_y[i] = 7;
                gdir_x[i] = (i & 1) ? 1 : -1;
                gdir_y[i] = 0;
                sfx_fanfare();
                sync_score();
                header_cache = -30000;
                draw_header();
            } else {
                deaths++;
                lives--;
                set_msg(3);
                sfx_boom();
                if (lives <= 0) {
                    game_over();
                } else {
                    reset_positions();
                    draw_field();
                    set_msg(1);
                }
                return;
            }
        }
    }
}

static void eat_here(void)
{
    unsigned char d;
    d = dots[player_y][player_x];
    if (d == 0)
        return;
    dots[player_y][player_x] = 0;
    if (d != 3)
        dots_left--;
    shots_no++;
    if (d == 3) {
        score += 300;
        set_msg(2);
        sfx_fanfare();
    } else if (d == 2) {
        score += 50;
        fright_chain = 0;
        fright_timer = 260 - level_no * 20;
        if (fright_timer < 90)
            fright_timer = 90;
        set_msg(2);
        sfx_flag();
    } else {
        score += 10;
        ay_tone(0, 140, 6);
    }
    if (dots_left == 60 && dots[9][7] == 0) {
        dots[9][7] = 3;       /* fruta-bonus */
        draw_cell_base(7, 9);
        draw_sprites();
    }
    if (!extra_life_done && score >= 10000) {
        extra_life_done = 1;
        lives++;
        sfx_fanfare();
    }
    sync_score();
    header_cache = -30000;
    draw_header();
    if (dots_left <= 0) {
        score += 500;
        if (level_no < 5)
            level_no++;
        set_msg(4);
        sfx_fanfare();
        reset_dots();
        reset_positions();
        draw_field();
        set_msg(1);
    }
}

static void move_player(void)
{
    int nx, ny;
    if (!is_wall(player_x + want_x, player_y + want_y)) {
        pdir_x = want_x;
        pdir_y = want_y;
    }
    nx = player_x + pdir_x;
    ny = player_y + pdir_y;
    if (is_wall(nx, ny))
        return;
    player_x = (nx + 16) & 15;
    player_y = ny;
    eat_here();
}

static void move_ghost(int i)
{
    static const int dxs[4] = {1, -1, 0, 0};
    static const int dys[4] = {0, 0, 1, -1};
    int k, best, best_k, nx, ny, dist, tx, ty;
    /* alvo: jogador, com desvio por fantasma;
     * assustado: foge para o canto oposto */
    if (fright_timer > 0) {
        tx = player_x < 8 ? 14 : 1;
        ty = player_y < 8 ? 14 : 1;
    } else {
        tx = player_x + (i - 1) * 2;
        ty = player_y + (i == 2 ? -2 : (i == 3 ? 2 : 0));
    }
    best = 1000;
    best_k = -1;
    for (k = 0; k < 4; k++) {
        if (dxs[k] == -gdir_x[i] && dys[k] == -gdir_y[i])
            continue;
        nx = ghost_x[i] + dxs[k];
        ny = ghost_y[i] + dys[k];
        if (is_wall(nx, ny))
            continue;
        nx = (nx + 16) & 15;
        dist = nx - tx;
        if (dist < 0) dist = -dist;
        if (dist > 8) dist = 16 - dist;
        {
            int dy2;
            dy2 = ny - ty;
            if (dy2 < 0) dy2 = -dy2;
            dist += dy2;
        }
        dist = dist * 4 + (int)(rnd() & 3U);
        if (dist < best) {
            best = dist;
            best_k = k;
        }
    }
    if (best_k < 0) {          /* beco: volta */
        gdir_x[i] = -gdir_x[i];
        gdir_y[i] = -gdir_y[i];
        best_k = 0;
        for (k = 0; k < 4; k++)
            if (dxs[k] == gdir_x[i] && dys[k] == gdir_y[i])
                best_k = k;
    }
    gdir_x[i] = dxs[best_k];
    gdir_y[i] = dys[best_k];
    ghost_x[i] = (ghost_x[i] + gdir_x[i] + 16) & 15;
    ghost_y[i] = ghost_y[i] + gdir_y[i];
}

static void play_frame(int input)
{
    int i;
    if (!control_joystick_mode) {
        if (held_a || held_o) { want_x = -1; want_y = 0; }
        if (held_l || held_p) { want_x = 1;  want_y = 0; }
        if (held_k)           { want_x = 0;  want_y = -1; }
        if (held_s)           { want_x = 0;  want_y = 1; }
    } else {
        if (input & MOVE_LEFT)  { want_x = -1; want_y = 0; }
        if (input & MOVE_RIGHT) { want_x = 1;  want_y = 0; }
        if (input & MOVE_UP)    { want_x = 0;  want_y = -1; }
        if (input & MOVE_DOWN)  { want_x = 0;  want_y = 1; }
    }
    if (fright_timer > 0) {
        fright_timer--;
        if (fright_timer == 0) {
            set_msg(1);
            erase_sprites();
            draw_sprites();
        }
    }
    if ((frame_no & 15) == 0) {
        blink_on = !blink_on;
        draw_cell_base(1, 1);
        draw_cell_base(14, 1);
        draw_cell_base(1, 13);
        draw_cell_base(14, 13);
        draw_sprites();
    }
    move_tick++;
    ghost_tick++;
    if (move_tick >= 4) {
        move_tick = 0;
        erase_sprites();
        move_player();
        if (game_state != 2)
            return;
        check_collisions();
        if (game_state != 2)
            return;
        draw_sprites();
    }
    if (ghost_tick >= ghost_period()) {
        ghost_tick = 0;
        erase_sprites();
        for (i = 0; i < 4; i++)
            move_ghost(i);
        check_collisions();
        if (game_state != 2)
            return;
        draw_sprites();
    }
    if ((frame_no & 7) == 0)
        ay_tone(0, 0, 0);
    sync_score();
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
    round_no = 7601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    seed_no = 24680;
    lives = 3;
    level_no = 1;
    blink_on = 1;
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
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 5) skill_mode = 1;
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
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
