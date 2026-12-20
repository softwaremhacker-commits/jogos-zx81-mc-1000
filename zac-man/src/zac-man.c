/*
 * ZAC-MAN ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Slay the
 * Spire, mas nao ha edicao ZX81 confirmada:
 * e um deckbuilder roguelike de 2019
 * (Mega Crit), lancado para Windows e depois
 * consoles e celular. Substituto: Zac-Man,
 * da Macronics (1981), confirmado para o
 * ZX81 e ainda nao convertido neste conjunto:
 * clone de Pac-Man em que voce guia o Zac-Man
 * pelo labirinto comendo todos os pontos para
 * completar o labirinto, com fantasmas atras.
 * Recriacao original grafica dessas regras
 * publicas (pilulas, susto, cadeia, cereja e
 * vidas no molde classico do genero), sem ROM,
 * codigo ou arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 73, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz AY reg7
 * reescrito, desenho incremental, Q=baixo do
 * joystick 1, quem comeca escolhe teclado/
 * joystick. CG6 $98, RG6 -DMONO $9E, SG6
 * -DSG6 $60 (A/S global, placar em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de comparacoes booleanas.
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






/* ---------------- o jogo: Zac-Man ----------------
 * Labirinto 16x10 cheio de pontos. Coma todos
 * os pontos para passar de nivel; as 4 pilulas
 * dos cantos deixam os 4 fantasmas assustados
 * por alguns segundos e ai voce pode come-los
 * (200, 400, 800, 1600 em cadeia). Encostar num
 * fantasma normal custa 1 das 3 vidas. Cereja
 * bonus apos 25 pontos comidos. Niveis seguintes:
 * fantasmas mais rapidos e susto mais curto. */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, speed, want_dir;
int dots_left, dots_eaten, ghosts_eaten, deaths;
int boosts, frightened, chain, end_reason;
int air_left, torp_x, torp_y, torp_dir, torp_on;
int bomb_x, bomb_y, bomb_on;
int dist_no, scroll_timer;
int seq[16];
int seq_len, seq_pos, phase, show_pos;
int lit_pad, pending, base_score;
int jump_timer, climb_timer, screens_done;
int hits_no, shots_no, time_left, target_x;
int ghost_x[4], ghost_y[4], ghost_dir[4];
int pills_eaten, fruit_on, fruit_eaten;
static int prev_dirs, header_cache, msg_cache;
static int timer_no, move_timer, ghost_timer[4];
static int invuln, prev_fire_key, cur_dir, want_dx, want_dy;
static int cur_dx, cur_dy, scatter_timer, release_timer;
static unsigned char dots[10][16];
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static const char *const maze[10]={
"################",
"#o....#....#..o#",
"#.##..#....#.#.#",
"#..#.....##..#.#",
"#..#.###....#..#",
"#....#..##..##.#",
"#.####..#......#",
"#......##.####.#",
"#o....#....#..o#",
"################"};
static char cell_at(int x,int y){
 if(x<0||x>15||y<0||y>9)return '#';
 return maze[y][x];
}
static int walkable(int x,int y){return cell_at(x,y)!='#';}
static void box(int x,int y,int w,int h,unsigned char c){
#ifdef SG6
 int ew=w/2,eh=h*36/160,ey=8+(y-20)*36/160;
 if(ew<1)ew=1;
 if(eh<1)eh=1;
 if(ey<8)ey=8;
 rect_el(x/2,ey,ew,eh,c);
#else
 rect(x,y,w,h,c);
#endif
}
static void sync_score(void){
 if(score>hi_score)hi_score=score;
 round_no=level_no;air_left=lives;dist_no=dots_eaten;
 phase=frightened>0?1:0;seq_len=pills_eaten;
 seq_pos=ghosts_eaten;target_x=dots_left;
 *(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);
 *(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);
}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void draw_header(void){
 char buf[48];
 int code=(int)score*3+lives*7+level_no*11+dots_left*13;
 if(code==header_cache)return;
 header_cache=code;
#ifdef SG6
 buf[0]=0;pair(buf,"PTS ",(int)score);pair(buf," V",lives);
 text_at(0,buf,C_TXT);
 buf[0]=0;pair(buf,"RESTAM ",dots_left);
 text_at(4,buf,C_ACC);
#else
 buf[0]=0;pair(buf,"PONTOS ",(int)score);
 pair(buf," VIDAS ",lives);pair(buf," NIVEL ",level_no);
 small_text_at(2,buf,C_TXT);
 buf[0]=0;pair(buf,"RESTAM ",dots_left);
 pair(buf," FANTASMAS ",ghosts_eaten);
 small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){
 const char*s;
 if(msg_id==msg_cache)return;
 msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="COMA PONTOS!";else if(msg_id==2)s="PILULA! SUSTO!";
 else if(msg_id==3)s="COMEU UM!";else if(msg_id==4)s="CEREJA +300!";
 else if(msg_id==5)s="VIDA PERDIDA!";else if(msg_id==6)s="NIVEL LIMPO!";
 else s="ZAC-MAN";
#else
 if(msg_id==1)s="COMA TODOS OS PONTOS!";
 else if(msg_id==2)s="PILULA: FANTASMAS ASSUSTADOS!";
 else if(msg_id==3)s="FANTASMA COMIDO: BONUS!";
 else if(msg_id==4)s="CEREJA BONUS: +300 PONTOS!";
 else if(msg_id==5)s="FANTASMA PEGOU VOCE!";
 else if(msg_id==6)s="LABIRINTO LIMPO: +500!";
 else s="ZAC-MAN";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(182,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
/* desenha uma casa da grade (incremental) */
static void draw_cell(int gx,int gy){
 int x=gx*8,y=20+gy*16,i;
 char c=cell_at(gx,gy);
 if(c=='#'){
  box(x,y,8,16,C_WALL);
  box(x+1,y+2,6,3,C_BG);
  box(x+1,y+9,6,3,C_BG);
  return;
 }
 box(x,y,8,16,C_BG);
 if(dots[gy][gx]==1){
  box(x+3,y+7,2,2,C_DOT);
 }else if(dots[gy][gx]==2){
  box(x+2,y+5,4,6,C_TXT);
  box(x+3,y+4,2,8,C_TXT);
 }
 if(fruit_on&&gx==7&&gy==5){
  box(x+1,y+9,3,4,C_ACC);box(x+4,y+10,3,4,C_ACC);
  box(x+4,y+4,1,6,C_TXT);box(x+5,y+3,2,2,C_TXT);
 }
 for(i=0;i<4;i++){
  if(gx==ghost_x[i]&&gy==ghost_y[i]){
   unsigned char gc=frightened>0?C_FRIGHT:C_GHOST;
   box(x+2,y+3,4,8,gc);
   box(x+1,y+5,6,6,gc);
   box(x+1,y+11,2,3,gc);box(x+3,y+11,2,2,gc);
   box(x+5,y+11,2,3,gc);
   box(x+2,y+6,1,2,C_BG);box(x+5,y+6,1,2,C_BG);
  }
 }
 if(gx==player_x&&gy==player_y){
  unsigned char pc=(invuln>0&&((frame_no>>2)&1))?C_ACC:C_TXT;
  box(x+2,y+3,4,10,pc);
  box(x+1,y+5,6,6,pc);
  /* boca aberta na direcao do movimento */
  if(cur_dx>0)box(x+5,y+7,3,2,C_BG);
  else if(cur_dx<0)box(x,y+7,3,2,C_BG);
  else if(cur_dy>0)box(x+3,y+11,2,3,C_BG);
  else if(cur_dy<0)box(x+3,y+2,2,3,C_BG);
  box(x+3,y+5,1,1,C_BG);
 }
}
static void draw_field(void){
 int gx,gy;
 clear_screen();
 header_cache=-30000;msg_cache=-1;
 for(gy=0;gy<10;gy++)
  for(gx=0;gx<16;gx++)draw_cell(gx,gy);
 sync_score();draw_header();draw_msg();
}
static void draw_scene(void){
 int i;
#ifdef SG6
 rect_el(0,0,64,12,C_WALL);
 for(i=0;i<8;i++)rect_el(i*8,10,6,2,C_TXT);
 rect_el(26,1,12,9,C_TXT);rect_el(34,4,5,3,C_WALL);
 rect_el(6,3,8,7,C_GHOST);rect_el(8,5,1,2,C_BG);
 rect_el(11,5,1,2,C_BG);
 rect_el(50,3,8,7,C_FRIGHT);rect_el(52,5,1,2,C_BG);
 rect_el(55,5,1,2,C_BG);
#else
{
 unsigned char hero,gh,fr,eye;
#ifdef MONO
 hero=C_BG;gh=C_BG;fr=C_BG;eye=C_TXT;
#else
 hero=C_TXT;gh=C_GHOST;fr=C_BG;eye=C_WALL;
#endif
 rect(0,0,128,62,C_WALL);
 for(i=0;i<10;i++)rect(2+i*13,54,9,6,hero);
 rect(52,10,24,40,hero);rect(68,26,10,8,C_WALL);
 rect(58,20,3,3,eye);
 rect(14,22,18,28,gh);
 rect(18,30,3,6,eye);rect(25,30,3,6,eye);
 rect(14,50,5,6,gh);rect(21,50,5,4,gh);
 rect(27,50,5,6,gh);
 rect(96,22,18,28,fr);
 rect(100,30,3,6,eye);rect(107,30,3,6,eye);
 rect(96,50,5,6,fr);rect(103,50,5,4,fr);
 rect(109,50,5,6,fr);
 }
#endif
}
static void draw_title(void){
 static const char*const ls[6]={"ZAC-MAN","ZX81 1981",
  "COMA OS PONTOS","A NIVEL H AJUDA","M COMECA",
  "FOGO JOYSTICK"};
 char buf[36];
 clear_screen();draw_scene();panel_lines(ls,6,4);
 buf[0]=0;pair(buf,"NIVEL ",skill_mode);
 if(hi_score>0)pair(buf," REC ",(int)hi_score);
 panel_line(10,buf,C_ACC);
}
static void draw_help(void){
 static const char*const ls[12]={"AJUDA","COMA OS PONTOS",
  "PONTO VALE 10","PILULA VALE 50","SUSTO: COMA ELES",
  "CADEIA 200-1600","CEREJA VALE 300",
  "A/L O/P K/S ANDA","FANTASMA MATA","3 VIDAS",
  "BONUS NIVEL 500","T TITULO"};
 clear_screen();panel_lines(ls,12,0);
}
static void draw_game_over(void){
 char buf[36];
 clear_screen();draw_scene();
 panel_line(4,"FIM DE JOGO",C_ACC);
 panel_line(5,"FANTASMAS VENCEM",C_TXT);
 buf[0]=0;pair(buf,"COMIDOS ",dots_eaten);
 panel_line(6,buf,C_TXT);
 buf[0]=0;pair(buf,"FANTASMAS ",ghosts_eaten);
 pair(buf," NIVEL ",level_no);
 panel_line(7,buf,C_TXT);
 buf[0]=0;pair(buf,"TOTAL ",(int)score);
 panel_line(8,buf,C_ACC);
 panel_line(10,"M TITULO",C_TXT);
}
static void tone(int period,int frames){ay_tone(0,period,10);timer_no=frames;}
static void game_over(int reason){
 end_reason=reason;game_state=5;sync_score();
 draw_game_over();sfx_fanfare();
}
static void place_actors(void){
 static const int gx0[4]={7,8,7,8};
 static const int gy0[4]={3,3,1,1};
 int i;
 player_x=7;player_y=8;
 cur_dx=0;cur_dy=0;want_dx=0;want_dy=0;
 for(i=0;i<4;i++){
  ghost_x[i]=gx0[i];ghost_y[i]=gy0[i];
  ghost_dir[i]=i;ghost_timer[i]=i*4;
 }
 frightened=0;chain=0;invuln=90;move_timer=0;
 release_timer=0;scatter_timer=0;
}
static void fill_dots(void){
 int gx,gy;
 dots_left=0;
 for(gy=0;gy<10;gy++)
  for(gx=0;gx<16;gx++){
   char c=maze[gy][gx];
   if(c=='.'){dots[gy][gx]=1;dots_left++;}
   else if(c=='o'){dots[gy][gx]=2;dots_left++;}
   else dots[gy][gx]=0;
  }
 fruit_on=0;fruit_eaten=0;
}
static void setup_game(void){
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 score=0;lives=3;level_no=skill_mode;
 dots_eaten=0;ghosts_eaten=0;deaths=0;end_reason=0;
 pills_eaten=0;hits_no=0;shots_no=0;time_left=0;
 fill_dots();place_actors();
 msg_id=1;game_state=2;prev_dirs=MOVE_FIRE;prev_fire_key=1;
 draw_field();sfx_flag();
}
static void next_level(void){
 score+=500;level_no++;
 set_msg(6);tone(90,6);
 fill_dots();place_actors();
 draw_field();
}
static void lose_life(void){
 int i;
 lives--;deaths++;
 set_msg(5);tone(500,6);ay_noise(12,8);
 header_cache=-30000;draw_header();
 if(lives<=0){game_over(1);return;}
 for(i=0;i<4;i++)draw_cell(ghost_x[i],ghost_y[i]);
 draw_cell(player_x,player_y);
 place_actors();
 for(i=0;i<4;i++)draw_cell(ghost_x[i],ghost_y[i]);
 draw_cell(player_x,player_y);
}
static void eat_at_player(void){
 unsigned char d=dots[player_y][player_x];
 if(d==1){
  dots[player_y][player_x]=0;dots_left--;dots_eaten++;
  score+=10;tone(400,1);
 }else if(d==2){
  dots[player_y][player_x]=0;dots_left--;dots_eaten++;
  pills_eaten++;score+=50;chain=0;
  frightened=330-level_no*40;
  if(frightened<120)frightened=120;
  set_msg(2);tone(128,4);
 }
 if(dots_eaten==25&&!fruit_eaten&&!fruit_on){
  fruit_on=1;draw_cell(7,5);
 }
 if(fruit_on&&player_x==7&&player_y==5){
  fruit_on=0;fruit_eaten=1;score+=300;
  set_msg(4);tone(90,4);
 }
 header_cache=-30000;draw_header();
 sync_score();
 if(dots_left<=0)next_level();
}
static const int dir_dx[4]={1,-1,0,0};
static const int dir_dy[4]={0,0,1,-1};
static int rev_dir(int d){
 if(d==0)return 1;
 if(d==1)return 0;
 if(d==2)return 3;
 return 2;
}
static void ghost_step(int i){
 int tx,ty,best=-1,best_score=0,d;
 int ox=ghost_x[i],oy=ghost_y[i];
 static const int corner_x[4]={1,14,1,14};
 static const int corner_y[4]={1,1,8,8};
 if(frightened>0){
  tx=corner_x[i];ty=corner_y[i];
 }else if((scatter_timer/420)%2==0&&i>0){
  tx=corner_x[i];ty=corner_y[i];
 }else if(i==1){
  tx=player_x+cur_dx*3;ty=player_y+cur_dy*3;
 }else{
  tx=player_x;ty=player_y;
 }
 for(d=0;d<4;d++){
  int nx=ox+dir_dx[d],ny=oy+dir_dy[d],dist;
  if(!walkable(nx,ny))continue;
  if(d==rev_dir(ghost_dir[i]))continue;
  dist=tx-nx;if(dist<0)dist=-dist;
  dist+= (ty-ny<0)?(ny-ty):(ty-ny);
  if(frightened>0)dist=-dist;
  dist+=rnd(3);
  if(best<0||dist<best_score){
   best=d;best_score=dist;
  }
 }
 if(best<0)best=rev_dir(ghost_dir[i]);
 ghost_dir[i]=best;
 ghost_x[i]+=dir_dx[best];
 ghost_y[i]+=dir_dy[best];
 if(!walkable(ghost_x[i],ghost_y[i])){
  ghost_x[i]=ox;ghost_y[i]=oy;
 }
 draw_cell(ox,oy);draw_cell(ghost_x[i],ghost_y[i]);
}
static void check_ghost_touch(void){
 int i;
 for(i=0;i<4;i++){
  if(ghost_x[i]==player_x&&ghost_y[i]==player_y){
   if(ghost_timer[i]<0){
    /* fantasma recem-comido ainda voltando */
   }else if(frightened>0){
    static const int chain_pts[4]={200,400,800,1600};
    int ci=chain;if(ci>3)ci=3;
    score+=chain_pts[ci];chain++;ghosts_eaten++;
    set_msg(3);tone(170,4);
    ghost_x[i]=7+(i&1);ghost_y[i]=3;
    ghost_timer[i]=-240;  /* volta devagar, sem re-comer */
    draw_cell(player_x,player_y);
    header_cache=-30000;draw_header();sync_score();
   }else if(invuln<=0){
    lose_life();
    return;
   }
  }
 }
}
static void play_frame(int input){
 int dirs,i;
 if(!control_joystick_mode){
  dirs=0;
  if(held_a||held_o)dirs|=MOVE_LEFT;
  if(held_l||held_p)dirs|=MOVE_RIGHT;
  if(held_k)dirs|=MOVE_UP;
  if(held_s)dirs|=MOVE_DOWN;
  prev_fire_key=input_fire_key;
 }else{
  dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);
  if(input&MOVE_FIRE)dirs|=MOVE_FIRE;
 }
 if(timer_no>0){timer_no--;if(timer_no==0){ay_tone(0,0,0);ay_noise(16,0);}}
 if(invuln>0)invuln--;
 if(frightened>0){
  frightened--;
  if(frightened==0){
   chain=0;
   for(i=0;i<4;i++)draw_cell(ghost_x[i],ghost_y[i]);
  }
 }
 scatter_timer++;time_left++;
 if(dirs&MOVE_LEFT){want_dx=-1;want_dy=0;}
 else if(dirs&MOVE_RIGHT){want_dx=1;want_dy=0;}
 else if(dirs&MOVE_UP){want_dx=0;want_dy=-1;}
 else if(dirs&MOVE_DOWN){want_dx=0;want_dy=1;}
 if(move_timer>0)move_timer--;
 if(move_timer<=0&&(want_dx!=0||want_dy!=0||cur_dx!=0||cur_dy!=0)){
  move_timer=6;
  if((want_dx!=0||want_dy!=0)&&
     walkable(player_x+want_dx,player_y+want_dy)){
   cur_dx=want_dx;cur_dy=want_dy;
  }
  if((cur_dx!=0||cur_dy!=0)&&
     walkable(player_x+cur_dx,player_y+cur_dy)){
   int ox=player_x,oy=player_y;
   player_x+=cur_dx;player_y+=cur_dy;
   shots_no++;
   draw_cell(ox,oy);
   eat_at_player();
   if(game_state!=2){prev_dirs=dirs;return;}
   draw_cell(player_x,player_y);
  }
 }
 check_ghost_touch();
 if(game_state!=2){prev_dirs=dirs;return;}
 release_timer++;
 for(i=0;i<4;i++){
  int period;
  if(release_timer<i*90)continue;
  ghost_timer[i]++;
  period=13-level_no;
  if(frightened>0)period+=5;
  if(period<7)period=7;
  if(ghost_timer[i]>=period){
   ghost_timer[i]=0;
   ghost_step(i);
  }
 }
 check_ghost_touch();
 prev_dirs=dirs;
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
    round_no = 1201;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    lives = 3;
    dots_left = 0;
    air_left = 0;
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
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
