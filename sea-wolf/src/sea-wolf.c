/*
 * SEA WOLF ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Dragon Quest
 * XI, mas nao ha edicao ZX81 confirmada: e
 * jogo de 2017 (Nintendo 3DS, PlayStation 4 e
 * depois Windows/Switch/Xbox One/Stadia).
 * Substituto: Sea Wolf, de Stephen Hartley
 * Computing (1983), confirmado para o ZX81
 * 16K e ainda nao convertido: do periscopio
 * de um submarino, lance torpedos nos navios
 * que cruzam a superficie em faixas, valendo
 * mais pontos os mais distantes e rapidos,
 * antes que o relogio acabe; minas soltas
 * pelos contratorpedeiros afundam rumo ao
 * submarino. Recriacao original das regras
 * publicas, sem ROM, codigo ou arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 71, conjunto ZX 81 - MC 1000. Modo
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
#else
/* CG6: terra verde, texto/castelo amarelos,
 * telhados vermelhos, mar azul */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   2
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






/* ---------------- o jogo: Sea Wolf ----------------
 * Do periscopio, mire e lance torpedos nos
 * navios que cruzam em quatro faixas; quanto
 * mais longe e rapido o navio, mais pontos.
 * Contratorpedeiros soltam minas que afundam:
 * mergulhe fundo para escapar da explosao.
 * 3 vidas, relogio de 40s (+15s a cada nivel,
 * 8 acertos sobem o nivel e a velocidade). */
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
int ship_x[4], ship_dir[4], ship_on[4];
int torp2_x, torp2_y, torp2_on;
int mine_x[3], mine_y[3], mine_on[3];
static int prev_dirs, header_cache, msg_cache;
static int timer_no, scene_cache, spawn_timer;
static int ship_acc[4], mine_timer, invuln;
static unsigned int rng_state;
int prev_fire_key;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static const int lane_y[4]={26,48,70,92};
static const int lane_pts[4]={300,200,150,100};
static const int lane_w[4]={16,24,20,28};
#define SEA_C C_FOG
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
 round_no=level_no;dots_left=hits_no;
 dots_eaten=hits_no;ghosts_eaten=shots_no;
 air_left=time_left/30;dist_no=hits_no;
 phase=level_no;seq_len=shots_no;seq_pos=hits_no;
 torp_dir=target_x;
 *(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);
 *(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);
}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void draw_header(void){
 char buf[48];
 int code=(int)score*3+lives*7+level_no*11+(time_left/30)*13+hits_no*17;
 if(code==header_cache)return;
 header_cache=code;
#ifdef SG6
 buf[0]=0;pair(buf,"PTS ",(int)score);pair(buf," V",lives);
 text_at(0,buf,C_TXT);
 buf[0]=0;pair(buf,"NIV",level_no);pair(buf," TEM",time_left/30);
 pair(buf," AC",hits_no);
 text_at(4,buf,C_ACC);
#else
 buf[0]=0;pair(buf,"PONTOS ",(int)score);
 pair(buf," VIDAS ",lives);pair(buf," NIVEL ",level_no);
 small_text_at(2,buf,C_TXT);
 buf[0]=0;pair(buf,"TEMPO ",time_left/30);
 pair(buf," ACERTOS ",hits_no);pair(buf," TIROS ",shots_no);
 small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){
 const char*s;
 if(msg_id==msg_cache)return;
 msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="AFUNDE OS NAVIOS!";else if(msg_id==2)s="ACERTOU!";
 else if(msg_id==3)s="MINA! MERGULHE!";else if(msg_id==4)s="VIDA PERDIDA!";
 else if(msg_id==5)s="NIVEL NOVO! +TEMPO";else if(msg_id==6)s="TEMPO ESGOTADO";
 else s="M MIRA E ATIRA";
#else
 if(msg_id==1)s="AFUNDE OS NAVIOS INIMIGOS!";else if(msg_id==2)s="ACERTOU: NAVIO AFUNDANDO!";
 else if(msg_id==3)s="MINA SOLTA: MERGULHE FUNDO!";else if(msg_id==4)s="EXPLOSAO: VIDA PERDIDA!";
 else if(msg_id==5)s="NIVEL NOVO: +15S, MAIS RAPIDO";else if(msg_id==6)s="TEMPO ESGOTADO";
 else s="MIRA COM A/L, M ATIRA, S MERGULHA";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(182,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
/* navio numa faixa: casco, ponte, chamine */
static void draw_ship(int i,unsigned char hull,unsigned char acc){
 int x=ship_x[i],y=lane_y[i],w=lane_w[i];
 box(x,y+6,w,5,hull);
 box(x+2,y+11,w-6,2,hull);
 box(x+w/3,y+1,w/4,5,acc);
 box(x+w/3+2,y-3,3,4,hull);
 if(i==1)box(x+w-6,y,4,6,acc);      /* canhao do contratorpedeiro */
 if(i==0)box(x+1,y+3,5,3,acc);      /* lancha rapida */
}
static void erase_ship(int i){
 box(ship_x[i]-1,lane_y[i]-4,lane_w[i]+2,17,SEA_C);
}
static void draw_player(unsigned char c,unsigned char acc){
 /* periscopio + torre do submarino */
 box(player_x-1,player_y,3,14,c);
 box(player_x-1,player_y,7,3,c);
 box(player_x-9,player_y+14,20,6,acc);
 box(player_x-13,player_y+18,28,4,c);
}
static void erase_player(void){
 box(player_x-14,player_y-1,30,24,SEA_C);
}
static void draw_scene(void){
 int i;
#ifdef SG6
 rect_el(0,0,64,12,C_FOG);
 for(i=0;i<8;i++)rect_el(2+i*8,11,5,1,C_TXT);
 rect_el(8,3,14,2,C_TXT);rect_el(11,1,5,2,C_ACC);
 rect_el(40,6,18,2,C_ACC);rect_el(45,4,6,2,C_TXT);
 rect_el(30,9,2,3,C_TXT);rect_el(30,9,4,1,C_TXT);
#else
 rect(0,0,128,62,C_FOG);
 for(i=0;i<10;i++)rect(2+i*13,58,8,2,C_TXT);
 rect(14,34,30,8,C_TXT);rect(18,42,22,4,C_TXT);
 rect(24,24,10,10,C_ACC);rect(27,16,4,8,C_TXT);
 rect(78,40,36,8,C_ACC);rect(84,48,24,4,C_ACC);
 rect(90,30,12,10,C_TXT);rect(94,22,4,8,C_ACC);
 rect(60,44,3,14,C_TXT);rect(60,44,9,4,C_TXT);
 rect(52,56,20,5,C_ACC);
#endif
}
static void draw_field(void){
 int i;
 clear_screen();
 header_cache=-30000;msg_cache=-1;scene_cache=-1;
#ifdef SG6
 rect_el(0,8,64,36,C_FOG);
#else
 rect(0,20,128,160,C_FOG);
 for(i=0;i<10;i++)rect(2+i*13,22,8,2,C_TXT);
#endif
 sync_score();draw_header();
 for(i=0;i<4;i++)if(ship_on[i])draw_ship(i,C_TXT,C_ACC);
 draw_player(C_TXT,C_ACC);
 draw_msg();
}
static void draw_title(void){
 static const char*const ls[6]={"SEA WOLF","ZX81 1983",
  "PERISCOPIO","A NIVEL H AJUDA","M COMECA",
  "FOGO JOYSTICK"};
 char buf[36];
 clear_screen();draw_scene();panel_lines(ls,6,4);
 buf[0]=0;pair(buf,"NIVEL ",skill_mode);
 if(hi_score>0)pair(buf," REC ",(int)hi_score);
 panel_line(10,buf,C_ACC);
}
static void draw_help(void){
 static const char*const ls[12]={"AJUDA","AFUNDE OS NAVIOS",
  "4 FAIXAS DE TRAVESSIA","LONGE VALE MAIS","A/L OU O/P MIRA",
  "K SOBE S MERGULHA","M LANCA TORPEDO","2 TORPEDOS POR VEZ",
  "MINA AFUNDA: MERGULHE","40S, 3 VIDAS","8 ACERTOS SOBE NIVEL",
  "T TITULO"};
 clear_screen();panel_lines(ls,12,0);
}
static void draw_game_over(void){
 char buf[36];
 clear_screen();draw_scene();
 panel_line(4,end_reason==2?"TEMPO ESGOTADO":"SUBMARINO PERDIDO",C_ACC);
 panel_line(5,"FIM DA PATRULHA",C_TXT);
 buf[0]=0;pair(buf,"ACERTOS ",hits_no);pair(buf," TIROS ",shots_no);
 panel_line(6,buf,C_TXT);
 buf[0]=0;pair(buf,"NIVEL ",level_no);pair(buf," VIDAS ",lives);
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
static void spawn_ship(int i){
 ship_on[i]=1;
 ship_dir[i]=(i&1)?-1:1;
 if(rnd(3)==0)ship_dir[i]=-ship_dir[i];
 ship_x[i]=ship_dir[i]>0?-lane_w[i]:128;
 ship_acc[i]=0;
}
static void setup_game(void){
 int i;
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 score=0;lives=3;level_no=skill_mode;
 hits_no=0;shots_no=0;deaths=0;end_reason=0;
 time_left=40*30;player_x=64;player_y=150;
 torp_on=0;torp2_on=0;bomb_on=0;invuln=0;
 spawn_timer=0;mine_timer=90;msg_id=1;
 for(i=0;i<3;i++)mine_on[i]=0;
 for(i=0;i<4;i++){spawn_ship(i);ship_x[i]=10+i*26;}
 game_state=2;prev_dirs=MOVE_FIRE;prev_fire_key=1;
 draw_field();sfx_flag();
}
static void lose_life(void){
 lives--;deaths++;invuln=90;
 set_msg(4);tone(500,6);ay_noise(12,8);
 header_cache=-30000;draw_header();
 if(lives<=0)game_over(1);
}
static void fire_torp(void){
 if(!torp_on){
  torp_on=1;torp_x=player_x+4;torp_y=player_y-4;
 }else if(!torp2_on){
  torp2_on=1;torp2_x=player_x+4;torp2_y=player_y-4;
 }else return;
 shots_no++;tone(90,3);
}
static int torp_hit(int tx,int ty){
 int i;
 for(i=0;i<4;i++){
  if(!ship_on[i])continue;
  if(ty>=lane_y[i]-2&&ty<=lane_y[i]+13
     &&tx>=ship_x[i]&&tx<=ship_x[i]+lane_w[i]){
   erase_ship(i);ship_on[i]=0;
   score+=(unsigned int)lane_pts[i];
   hits_no++;set_msg(2);tone(128,4);
   header_cache=-30000;draw_header();
   if(hits_no%8==0){
    level_no++;time_left+=15*30;set_msg(5);
   }
   return 1;
  }
 }
 return 0;
}
static void play_frame(int input){
 int dirs,fire_edge=0,i,old_x,old_y;
 if(!control_joystick_mode){
  dirs=0;
  if(held_a||held_o)dirs|=MOVE_LEFT;
  if(held_l||held_p)dirs|=MOVE_RIGHT;
  if(held_k)dirs|=MOVE_UP;
  if(held_s)dirs|=MOVE_DOWN;
  if(input_fire_key&&!prev_fire_key)fire_edge=1;
  prev_fire_key=input_fire_key;
 }else{
  dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);
  if((input&MOVE_FIRE)&&!(prev_dirs&MOVE_FIRE))fire_edge=1;
  if(input&MOVE_FIRE)dirs|=MOVE_FIRE;
 }
 if(timer_no>0){timer_no--;if(timer_no==0){ay_tone(0,0,0);ay_noise(16,0);}}
 if(invuln>0)invuln--;
 /* relogio */
 time_left--;
 if(time_left<=0){time_left=0;set_msg(6);game_over(2);prev_dirs=dirs;return;}
 if((time_left%30)==0){header_cache=-30000;draw_header();}
 /* periscopio */
 old_x=player_x;old_y=player_y;
 if(dirs&MOVE_LEFT)player_x-=2;
 if(dirs&MOVE_RIGHT)player_x+=2;
 if(dirs&MOVE_UP)player_y-=2;
 if(dirs&MOVE_DOWN)player_y+=2;
 if(player_x<16)player_x=16;
 if(player_x>110)player_x=110;
 if(player_y<138)player_y=138;
 if(player_y>158)player_y=158;
 if(player_x!=old_x||player_y!=old_y){
  int px=player_x,py=player_y;
  player_x=old_x;player_y=old_y;erase_player();
  player_x=px;player_y=py;
  draw_player(invuln>0&&((frame_no>>2)&1)?C_ACC:C_TXT,C_ACC);
 }
 if(fire_edge)fire_torp();
 /* torpedos */
 if(torp_on){
  box(torp_x,torp_y,2,6,SEA_C);
  torp_y-=4;
  if(torp_y<22||torp_hit(torp_x,torp_y))torp_on=0;
  else box(torp_x,torp_y,2,6,C_ACC);
 }
 if(torp2_on){
  box(torp2_x,torp2_y,2,6,SEA_C);
  torp2_y-=4;
  if(torp2_y<22||torp_hit(torp2_x,torp2_y))torp2_on=0;
  else box(torp2_x,torp2_y,2,6,C_ACC);
 }
 torp_dir=torp_on?1:0;
 /* navios: faixas de cima mais rapidas */
 target_x=-1;
 for(i=0;i<4;i++){
  int sp;
  if(!ship_on[i])continue;
  sp=(4-i)+level_no;             /* 1/8 px por quadro x8 */
  ship_acc[i]+=sp;
  if(ship_acc[i]>=8){
   int step=ship_acc[i]/8;
   ship_acc[i]%=8;
   erase_ship(i);
   ship_x[i]+=ship_dir[i]*step;
   if(ship_x[i]>130||ship_x[i]<-lane_w[i]-2){
    ship_on[i]=0;continue;
   }
   draw_ship(i,C_TXT,C_ACC);
  }
  if(target_x<0||ship_x[i]+lane_w[i]/2>target_x)
   target_x=ship_x[i]+lane_w[i]/2;
 }
 /* reposicao escalonada */
 spawn_timer--;
 if(spawn_timer<=0){
  spawn_timer=45;
  for(i=0;i<4;i++)if(!ship_on[i]){spawn_ship(i);break;}
 }
 /* minas do contratorpedeiro (faixa 1) */
 mine_timer--;
 if(mine_timer<=0){
  mine_timer=150+rnd(90);
  if(ship_on[1]){
   for(i=0;i<3;i++)if(!mine_on[i]){
    mine_on[i]=1;
    mine_x[i]=ship_x[1]+lane_w[1]/2;
    mine_y[i]=lane_y[1]+14;
    set_msg(3);
    break;
   }
  }
 }
 bomb_on=0;
 for(i=0;i<3;i++){
  if(!mine_on[i])continue;
  bomb_on=1;bomb_x=mine_x[i];bomb_y=mine_y[i];
  box(mine_x[i]-2,mine_y[i]-2,5,5,SEA_C);
  if((frame_no&1)==0)mine_y[i]+=1;
  if(mine_y[i]>=166){
   mine_on[i]=0;
   /* explosao na profundidade do periscopio raso */
   if(invuln<=0&&player_y<150
      &&mine_x[i]>player_x-12&&mine_x[i]<player_x+16)
    lose_life();
   if(game_state!=2){prev_dirs=dirs;return;}
   continue;
  }
  box(mine_x[i]-2,mine_y[i]-2,5,5,C_ACC);
  box(mine_x[i],mine_y[i]-4,1,3,C_ACC);
 }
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
