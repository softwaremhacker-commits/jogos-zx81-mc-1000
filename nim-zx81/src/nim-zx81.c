/*
 * NIM ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Yakuza 0,
 * mas nao ha edicao ZX81 confirmada: e jogo
 * de 2015 (Sega) para PlayStation 3/4 e
 * outras plataformas modernas. Substituto:
 * Nim, confirmado para o ZX81 (Cassette 4
 * da Sinclair/ICL, 1982, com Racetrack
 * Chase, Tower of Hanoi, Docking the
 * Spaceship e Golf) e ainda nao convertido
 * neste conjunto. Recriacao original das
 * regras publicas, sem ROM, codigo ou arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 71, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY reg7
 * reescrito, desenho incremental, Q=baixo
 * do joystick 1, quem comeca escolhe
 * teclado/joystick. CG6 $98, RG6 -DMONO $9E,
 * SG6 -DSG6 $60 (A/S global, placar em
 * letras de bloco, EMU1000 nao renderiza
 * SG6). BSS<$4000. Sem soma de comparacoes
 * booleanas.
 */


#define MOVE_UP    8
#define MOVE_FIRE  16

#include <string.h>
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
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     2
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   1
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
#else
/* CG6: fundo azul, palitos amarelos,
 * cabecas e selecao vermelhas, mesa verde */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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







/* ---------------- o jogo: Nim ----------------
 * Quatro pilhas de palitos. Na sua vez,
 * escolha uma pilha e tire 1 ou mais
 * palitos dela (so dela). Quem tira o
 * ultimo palito vence a rodada. Melhor
 * de 5 rodadas contra o computador, que
 * usa a soma nim (xor das pilhas) com
 * frequencia conforme o nivel. */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, speed, want_dir;
int dots_left, dots_eaten, ghosts_eaten, deaths;
int boosts, frightened, chain, end_reason;
int air_left, dist_no, scroll_timer;
int enemy_pos, cross_pos, phase;
int exposure, exposure_max, spawn_timer;
static int prev_dirs, prev_fire, header_cache, msg_cache;
static int timer_cache, timer_no, prev_digit;
int prev_fire_key;
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
/* phase 0 vez do jogador 1 CPU 2 fim da rodada 3 fim da partida */
int piles[4], cursor, take_no, round_idx, wins_p, wins_c;
int last_pile, last_take, last_who, taken_p, moves_no;
static const int cfg[5][4]={{1,3,5,7},{2,4,5,6},{3,3,5,7},{1,4,6,7},{2,3,7,7}};
static int total_left(void){int i,n=0;for(i=0;i<4;i++)n+=piles[i];return n;}
static void sync_score(void){score=(unsigned int)(wins_p*100+taken_p*5);if(score>hi_score)hi_score=score;level_no=skill_mode;round_no=round_idx+1;player_x=cursor;player_y=take_no;dots_left=total_left();ghosts_eaten=wins_p;deaths=wins_c;boosts=moves_no;air_left=take_no;enemy_pos=last_pile;cross_pos=last_take;*(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
/* retangulo logico 128x192 -> SG6 64x48 */
static void rectL(int x,int y,int w,int h,unsigned char c){
#ifdef SG6
 int ew=w/2,eh=h/4;if(ew<1)ew=1;if(eh<1)eh=1;rect_el(x/2,y/4,ew,eh,c);
#else
 rect(x,y,w,h,c);
#endif
}
static void draw_header(void){char buf[48];int code=(int)score*131+wins_p*1000+wins_c*100+round_idx*10+skill_mode;if(code==header_cache)return;header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"R",round_idx+1);pair(buf," VOCE",wins_p);pair(buf," CPU",wins_c);text_at(1,buf,C_TXT);
#else
 pair(buf,"RODADA ",round_idx+1);pair(buf,"/5 VOCE ",wins_p);pair(buf," X ",wins_c);scat(buf," CPU");small_text_at(1,buf,C_TXT);
 buf[0]=0;pair(buf,"PONTOS ",(int)score);pair(buf," NIVEL ",skill_mode);scat(buf," ULTIMO VENCE");small_text_at(10,buf,C_ACC);
#endif
}
static void draw_msg(void){const char*s;if(msg_id==msg_cache)return;msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="SUA VEZ FOGO";else if(msg_id==2)s="CPU PENSA";else if(msg_id==3)s="VOCE VENCEU";else if(msg_id==4)s="CPU VENCEU";else if(msg_id==5)s="FIM";else if(msg_id==6)s="CPU TIROU";else s="NIM";
#else
 if(msg_id==1)s="O/P PILHA I/Q QUANTOS M TIRA";else if(msg_id==2)s="O COMPUTADOR PENSA...";else if(msg_id==3)s="VOCE TIROU O ULTIMO: RODADA SUA!";else if(msg_id==4)s="CPU TIROU O ULTIMO: RODADA DELA";else if(msg_id==5)s="FIM DA PARTIDA";else if(msg_id==6)s="CPU TIROU DA PILHA MARCADA";else s="NIM";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(183,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
static int row_y(int i){return 30+i*34;}
static void label_at(int x,int y,char ch,unsigned char c){
 char s[2];s[0]=ch;s[1]=0;
#ifdef SG6
 mini_text(x/2,y/4,s,c);
#else
 draw_text_xy(x,y,s,c,2);
#endif
}
static void draw_pile(int i){
 int y=row_y(i),j,x;
 rectL(0,y-7,128,34,C_BG);
 label_at(4,y+4,(char)('A'+i),i==cursor?C_ACC:C_TXT);
 /* mesa da pilha */
 rectL(22,y+20,96,3,C_GHOST);
 for(j=0;j<piles[i];j++){
  x=28+j*13;
  /* palitos que serao tirados: os ultimos take_no da pilha do cursor */
  if(phase==0&&i==cursor&&j>=piles[i]-take_no){
#ifdef MONO
   rectL(x,y,6,20,C_BG);
   rectL(x,y,1,20,C_TXT);rectL(x+5,y,1,20,C_TXT);
   rectL(x,y+19,6,1,C_TXT);
   rectL(x-1,y-3,8,5,C_TXT);
#else
   rectL(x,y,6,20,C_ACC);
   rectL(x-1,y-3,8,5,C_TXT);
#endif
  }else if(last_who==2&&i==last_pile&&phase!=0){
   rectL(x,y,6,20,C_TXT);
   rectL(x-1,y-3,8,5,C_ACC);
  }else{
   rectL(x,y,6,20,C_TXT);
   rectL(x-1,y-3,8,5,C_ACC);
  }
 }
 if(i==cursor){
#ifdef SG6
  rect_el(7,y/4+3,2,2,C_ACC);
#else
  rectL(20,y-6,102,2,C_ACC);
  rectL(20,y+24,102,2,C_ACC);
#endif
 }
}
static void draw_piles(void){int i;for(i=0;i<4;i++)draw_pile(i);}
static void draw_field(void){clear_screen();header_cache=-30000;msg_cache=-1;sync_score();draw_header();draw_piles();draw_msg();}
static void draw_scene(void){
 int i,j;
 rectL(14,6,100,52,C_GHOST);
 for(i=0;i<4;i++)for(j=0;j<cfg[0][i];j++){
  rectL(24+j*13,12+i*11,5,8,C_TXT);
  rectL(23+j*13,10+i*11,7,3,C_ACC);
 }
}
static void draw_title(void){static const char*const ls[6]={"NIM","ZX81","1 3 5 7 PALITOS","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();panel_lines(ls,6,4);buf[0]=0;pair(buf,"NIVEL ",skill_mode);if(hi_score>0)pair(buf," REC ",(int)hi_score);panel_line(10,buf,C_ACC);}
static void draw_help(void){static const char*const ls[12]={"AJUDA","4 PILHAS DE PALITOS","TIRE DE UMA PILHA","1 OU MAIS PALITOS","ULTIMO VENCE","MELHOR DE 5","O P ESCOLHE PILHA","I Q QUANTOS TIRAR","M OU FOGO CONFIRMA","CPU USA SOMA NIM","NIVEL 3 NAO ERRA","T TITULO"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[36];clear_screen();draw_scene();panel_line(4,wins_p>wins_c?"VOCE VENCEU!":"CPU VENCEU",C_ACC);panel_line(5,"MELHOR DE 5",C_TXT);buf[0]=0;pair(buf,"VOCE ",wins_p);pair(buf," X ",wins_c);scat(buf," CPU");panel_line(6,buf,C_TXT);buf[0]=0;pair(buf,"PONTOS ",(int)score);pair(buf," PALITOS ",taken_p);panel_line(7,buf,C_TXT);buf[0]=0;pair(buf,"JOGADAS ",moves_no);pair(buf," NIVEL ",skill_mode);panel_line(8,buf,C_ACC);panel_line(10,"M TITULO",C_TXT);}
static void clamp_take(void){
 if(piles[cursor]<=0){take_no=1;return;}
 if(take_no<1)take_no=1;
 if(take_no>piles[cursor])take_no=piles[cursor];
}
static void first_nonempty(void){
 int i;
 if(piles[cursor]>0)return;
 for(i=0;i<4;i++)if(piles[i]>0){cursor=i;return;}
}
static void setup_round(void){
 int i;
 for(i=0;i<4;i++)piles[i]=cfg[round_idx][i];
 cursor=0;take_no=1;last_pile=-1;last_take=0;last_who=0;
 prev_dirs=0;prev_fire=1;prev_fire_key=1;
 if(round_idx&1){phase=1;timer_no=22;msg_id=2;}
 else{phase=0;msg_id=1;}
}
static void setup_game(void){games++;rng_state+=(unsigned int)frame_no*97U+13U;score=0;lives=3;frightened=0;chain=0;dist_no=0;end_reason=0;round_idx=0;wins_p=0;wins_c=0;taken_p=0;moves_no=0;game_state=2;setup_round();draw_field();sfx_flag();}
static void game_over(int won){end_reason=won?2:1;game_state=5;sync_score();set_msg(5);draw_game_over();sfx_fanfare();}
static void end_round(int player_won){
 if(player_won){wins_p++;set_msg(3);sfx_fanfare();}
 else{wins_c++;set_msg(4);sfx_bad();}
 phase=2;timer_no=42;
 sync_score();header_cache=-30000;draw_header();draw_piles();
}
static void after_move(int who){
 moves_no++;
 sync_score();
 if(total_left()==0){draw_piles();end_round(who==1);return;}
 if(who==1){phase=1;timer_no=20;draw_header();draw_piles();set_msg(2);}
 else{phase=0;first_nonempty();take_no=1;draw_header();draw_piles();set_msg(1);}
}
static void cpu_move(void){
 int i,x=0,pick=-1,take=1,smart=0,r;
 for(i=0;i<4;i++)x^=piles[i];
 r=rnd(10);
 if(skill_mode>=3)smart=1;
 else if(skill_mode==2&&r<6)smart=1;
 else if(skill_mode==1&&r<2)smart=1;
 if(smart&&x!=0){
  for(i=0;i<4;i++){
   int target=piles[i]^x;
   if(target<piles[i]){pick=i;take=piles[i]-target;break;}
  }
 }
 if(pick<0){
  int tries=0;
  do{pick=rnd(4);tries++;}while(piles[pick]<=0&&tries<20);
  if(piles[pick]<=0){for(i=0;i<4;i++)if(piles[i]>0)pick=i;}
  take=1+rnd(piles[pick]);
 }
 piles[pick]-=take;
 last_pile=pick;last_take=take;last_who=2;
 cursor=pick;
 sfx_flag();
 after_move(2);
}
static void player_move(void){
 clamp_take();
 if(piles[cursor]<=0){sfx_bad();return;}
 piles[cursor]-=take_no;
 taken_p+=take_no;
 last_pile=cursor;last_take=take_no;last_who=1;
 sfx_ok();
 after_move(1);
}
static void play_frame(int input){
 int dirs,edge,fire,fire_edge,old_cursor,old_take;
 if(phase==3){
  if(timer_no>0){timer_no--;return;}
  game_over(wins_p>wins_c);return;
 }
 if(phase==2){
  if(timer_no>0){timer_no--;return;}
  if(wins_p>=3||wins_c>=3||round_idx>=4){phase=3;timer_no=10;set_msg(5);return;}
  round_idx++;
  setup_round();
  header_cache=-30000;msg_cache=-1;
  sync_score();draw_header();draw_piles();draw_msg();
  return;
 }
 if(phase==1){
  prev_fire=control_joystick_mode?(input&MOVE_FIRE)!=0:input_fire_key;
  if(timer_no>0){timer_no--;return;}
  cpu_move();
  return;
 }
 /* vez do jogador */
 fire=control_joystick_mode?(input&MOVE_FIRE)!=0:input_fire_key;
 fire_edge=fire&&!prev_fire;prev_fire=fire;
 dirs=input&(MOVE_UP|MOVE_DOWN);
 if(control_joystick_mode){
  if(input&MOVE_LEFT)dirs|=MOVE_LEFT;
  if(input&MOVE_RIGHT)dirs|=MOVE_RIGHT;
 }else{
  if(held_o)dirs|=MOVE_LEFT;
  if(held_p)dirs|=MOVE_RIGHT;
 }
 edge=dirs&~prev_dirs;prev_dirs=dirs;
 old_cursor=cursor;old_take=take_no;
 if(edge&MOVE_LEFT){cursor=(cursor+3)&3;first_nonempty();take_no=1;}
 if(edge&MOVE_RIGHT){cursor=(cursor+1)&3;first_nonempty();take_no=1;}
 if(edge&MOVE_UP)take_no++;
 if(edge&MOVE_DOWN)take_no--;
 clamp_take();
 if(cursor!=old_cursor||take_no!=old_take){
  draw_pile(old_cursor);
  if(cursor!=old_cursor)draw_pile(cursor);
  sfx_flag();
  sync_score();
 }
 if(fire_edge)player_move();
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
    round_no = 1;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    lives = 3;
    dots_left = 16;
    air_left = 3;
    setup_round();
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
                round_no = skill_mode;
                setup_round();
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
