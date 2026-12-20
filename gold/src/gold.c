/*
 * GOLD ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Stardew
 * Valley, mas nao ha edicao ZX81 confirmada:
 * e jogo de fazenda de 2016 (ConcernedApe),
 * lancado para Windows e depois consoles e
 * celular. Substituto: Gold, da Hilderbay
 * (1981), confirmado para o ZX81 e ainda nao
 * convertido: aventura de caverna sem parser,
 * so direcoes, PEGAR, LARGAR e ABRIR; pegue
 * o enorme tesouro de ouro e escape. A caixa
 * forte guarda safiras e a chave esta perto;
 * uma aranha devoradora ronda a caverna e um
 * espectro pode roubar o ouro e esconde-lo.
 * Recriacao original grafica dessas regras
 * publicas, sem ROM, codigo ou arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 72, conjunto ZX 81 - MC 1000. Modo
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






/* ---------------- o jogo: Gold ----------------
 * Caverna em grade 16x10. Ande nas quatro
 * direcoes; M/fogo = PEGAR ou ABRIR conforme
 * a casa (chave, ouro, safiras, caixa forte).
 * Pegue a chave, abra a caixa forte (safiras),
 * pegue o ouro e volte a entrada para escapar.
 * A aranha devoradora tira vida; o espectro
 * surge quando voce pega o ouro e, se alcancar
 * voce, rouba o ouro e o esconde no canto
 * sudoeste. 3 vidas. */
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
int has_key, has_gold, has_sapph, box_open;
int spider_x, spider_y, wraith_x, wraith_y, wraith_on;
int gold_x, gold_y, gold_taken, key_taken, stolen;
static int prev_dirs, header_cache, msg_cache;
static int timer_no, move_timer, spider_timer, wraith_timer;
static int invuln, prev_fire_key;
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static const char *const cave[10]={
"################",
"#E....#....K...#",
"#.##..#..##....#",
"#..#.....#..B..#",
"#..#.###.#.###.#",
"#....#...#...#.#",
"#.####.#.###.#.#",
"#......#.....#.#",
"#..S...#####.G.#",
"################"};
#define BOX_X 12
#define BOX_Y 3
#define KEY_X 11
#define KEY_Y 1
static char cell_at(int x,int y){
 if(x<0||x>15||y<0||y>9)return '#';
 return cave[y][x];
}
static int walkable(int x,int y){
 char c=cell_at(x,y);
 return c!='#'&&c!='B';
}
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
 round_no=level_no;dots_left=has_gold;
 dots_eaten=hits_no;ghosts_eaten=stolen;
 air_left=lives;dist_no=hits_no;
 phase=has_key;seq_len=shots_no;seq_pos=hits_no;
 torp_dir=has_sapph;target_x=gold_x;
 *(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);
 *(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);
}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void draw_header(void){
 char buf[48];
 int code=(int)score*3+lives*7+level_no*11+has_key*13+has_gold*17+has_sapph*19;
 if(code==header_cache)return;
 header_cache=code;
#ifdef SG6
 buf[0]=0;pair(buf,"PTS ",(int)score);pair(buf," V",lives);
 text_at(0,buf,C_TXT);
 buf[0]=0;scat(buf,has_key?"CHAVE ":"----- ");
 scat(buf,has_gold?"OURO":"----");
 text_at(4,buf,C_ACC);
#else
 buf[0]=0;pair(buf,"PONTOS ",(int)score);
 pair(buf," VIDAS ",lives);pair(buf," NIVEL ",level_no);
 small_text_at(2,buf,C_TXT);
 buf[0]=0;scat(buf,has_key?"CHAVE SIM":"CHAVE NAO");
 scat(buf,has_sapph?" SAFIRAS SIM":" SAFIRAS NAO");
 scat(buf,has_gold?" OURO SIM":" OURO NAO");
 small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){
 const char*s;
 if(msg_id==msg_cache)return;
 msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="PEGUE O OURO!";else if(msg_id==2)s="CHAVE PEGADA!";
 else if(msg_id==3)s="SAFIRAS! +50";else if(msg_id==4)s="OURO! FUJA!";
 else if(msg_id==5)s="ESPECTRO ROUBOU!";else if(msg_id==6)s="ARANHA! VIDA-1";
 else if(msg_id==7)s="CAIXA TRANCADA";else if(msg_id==8)s="SEM OURO NAO SAI";
 else s="M PEGA/ABRE";
#else
 if(msg_id==1)s="ACHE A CHAVE E PEGUE O OURO!";else if(msg_id==2)s="CHAVE PEGADA: ABRA A CAIXA!";
 else if(msg_id==3)s="CAIXA ABERTA: SAFIRAS +50!";else if(msg_id==4)s="OURO PEGADO: FUJA PELA ENTRADA!";
 else if(msg_id==5)s="O ESPECTRO ROUBOU O OURO!";else if(msg_id==6)s="ARANHA DEVORADORA: VIDA PERDIDA!";
 else if(msg_id==7)s="CAIXA FORTE TRANCADA: FALTA CHAVE";else if(msg_id==8)s="SEM O OURO VOCE NAO ESCAPA";
 else s="M PEGA OU ABRE NA CASA CERTA";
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
 int x=gx*8,y=20+gy*16;
 char c=cell_at(gx,gy);
 if(c=='#'){
  box(x,y,8,16,C_ACC);
  box(x+1,y+2,6,3,C_BG);
  box(x+1,y+9,6,3,C_BG);
  return;
 }
 box(x,y,8,16,C_FOG);
 if(c=='E'){
  box(x+1,y+2,6,13,C_TXT);
  box(x+2,y+4,4,9,C_BG);
 }else if(c=='B'){
  box(x,y+3,8,10,C_TXT);
  box(x,y+6,8,2,C_ACC);
  box(x+3,y+7,2,3,C_BG);
 }else if(c=='K'&&!key_taken){
  box(x+1,y+7,6,2,C_TXT);
  box(x+1,y+5,2,6,C_TXT);
  box(x+5,y+9,2,3,C_TXT);
 }
 if(gx==gold_x&&gy==gold_y&&!gold_taken){
  box(x+1,y+8,6,5,C_TXT);
  box(x+2,y+5,4,3,C_TXT);
  box(x+3,y+3,2,2,C_ACC);
 }
 if(box_open&&!has_sapph&&gx==BOX_X&&gy==BOX_Y+1){
  box(x+2,y+6,4,4,C_ACC);
 }
 if(gx==spider_x&&gy==spider_y){
  box(x+2,y+6,4,5,C_ACC);
  box(x,y+4,2,2,C_ACC);box(x+6,y+4,2,2,C_ACC);
  box(x,y+11,2,2,C_ACC);box(x+6,y+11,2,2,C_ACC);
  box(x+3,y+7,1,1,C_TXT);box(x+5,y+7,1,1,C_TXT);
 }
 if(wraith_on&&gx==wraith_x&&gy==wraith_y){
  box(x+2,y+2,4,9,C_TXT);
  box(x+1,y+11,2,3,C_TXT);box(x+5,y+11,2,3,C_TXT);
  box(x+3,y+5,1,2,C_BG);box(x+5,y+5,1,2,C_BG);
 }
 if(gx==player_x&&gy==player_y){
  unsigned char pc=(invuln>0&&((frame_no>>2)&1))?C_ACC:C_TXT;
  box(x+3,y+2,3,3,C_SKIN);
  box(x+2,y+5,5,6,pc);
  box(x+2,y+11,2,4,C_BG);box(x+5,y+11,2,4,C_BG);
  if(has_gold)box(x+6,y+7,2,3,C_TXT);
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
 rect_el(0,0,64,12,C_FOG);
 for(i=0;i<8;i++)rect_el(i*8,10,6,2,C_ACC);
 rect_el(26,2,12,8,C_TXT);rect_el(29,4,6,6,C_BG);
 rect_el(6,6,8,4,C_TXT);rect_el(7,4,6,2,C_ACC);
 rect_el(48,5,6,4,C_BG);rect_el(46,3,2,2,C_BG);
 rect_el(54,3,2,2,C_BG);
#else
 rect(0,0,128,62,C_FOG);
 for(i=0;i<10;i++)rect(2+i*13,54,9,6,C_ACC);
 rect(52,10,24,44,C_TXT);rect(58,18,12,36,C_BG);
 rect(14,38,20,12,C_TXT);rect(14,43,20,3,C_ACC);
 rect(20,30,8,8,C_TXT);
 rect(94,34,12,9,C_BG);
 rect(90,28,4,4,C_BG);rect(108,28,4,4,C_BG);
 rect(90,45,4,4,C_BG);rect(108,45,4,4,C_BG);
 rect(98,37,2,2,C_ACC);rect(103,37,2,2,C_ACC);
#endif
}
static void draw_title(void){
 static const char*const ls[6]={"GOLD","ZX81 1981",
  "CAVERNA TESOURO","A NIVEL H AJUDA","M COMECA",
  "FOGO JOYSTICK"};
 char buf[36];
 clear_screen();draw_scene();panel_lines(ls,6,4);
 buf[0]=0;pair(buf,"NIVEL ",skill_mode);
 if(hi_score>0)pair(buf," REC ",(int)hi_score);
 panel_line(10,buf,C_ACC);
}
static void draw_help(void){
 static const char*const ls[12]={"AJUDA","PEGUE O OURO E FUJA",
  "CHAVE ABRE A CAIXA","SAFIRAS VALEM 50","OURO VALE 100",
  "A/L O/P K/S ANDAM","M PEGA OU ABRE","ARANHA TIRA VIDA",
  "ESPECTRO ROUBA OURO","OURO ESCONDIDO SO","3 VIDAS",
  "T TITULO"};
 clear_screen();panel_lines(ls,12,0);
}
static void draw_game_over(void){
 char buf[36];
 clear_screen();draw_scene();
 panel_line(4,end_reason==3?"VOCE ESCAPOU COM O OURO":
  end_reason==2?"SEM TEMPO":"A CAVERNA VENCEU",C_ACC);
 panel_line(5,"FIM DA AVENTURA",C_TXT);
 buf[0]=0;pair(buf,"ITENS ",hits_no);pair(buf," ACOES ",shots_no);
 panel_line(6,buf,C_TXT);
 buf[0]=0;pair(buf,"ROUBOS ",stolen);pair(buf," VIDAS ",lives);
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
static void setup_game(void){
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 score=0;lives=3;level_no=skill_mode;
 hits_no=0;shots_no=0;deaths=0;end_reason=0;stolen=0;
 time_left=3600;player_x=1;player_y=1;
 has_key=0;has_gold=0;has_sapph=0;box_open=0;
 key_taken=0;gold_taken=0;gold_x=13;gold_y=8;
 spider_x=3;spider_y=8;wraith_on=0;wraith_x=14;wraith_y=1;
 invuln=0;move_timer=0;spider_timer=0;wraith_timer=0;
 msg_id=1;game_state=2;prev_dirs=MOVE_FIRE;prev_fire_key=1;
 draw_field();sfx_flag();
}
static void lose_life(void){
 int ox=player_x,oy=player_y;
 lives--;deaths++;invuln=120;
 set_msg(6);tone(500,6);ay_noise(12,8);
 header_cache=-30000;draw_header();
 if(lives<=0){game_over(1);return;}
 player_x=2;player_y=1;
 draw_cell(ox,oy);draw_cell(player_x,player_y);
}
static void do_action(void){
 int dx,dy,near_box=0;
 shots_no++;
 dx=player_x-BOX_X;if(dx<0)dx=-dx;
 dy=player_y-BOX_Y;if(dy<0)dy=-dy;
 if(dx+dy<=1)near_box=1;
 if(player_x==KEY_X&&player_y==KEY_Y&&!key_taken){
  key_taken=1;has_key=1;hits_no++;score+=10;
  set_msg(2);tone(170,3);
 }else if(near_box&&!box_open){
  if(has_key){
   box_open=1;has_sapph=1;hits_no++;score+=50;
   set_msg(3);tone(128,4);
   draw_cell(BOX_X,BOX_Y);
  }else{
   set_msg(7);tone(500,3);
  }
 }else if(player_x==gold_x&&player_y==gold_y&&!gold_taken){
  gold_taken=1;has_gold=1;hits_no++;score+=100;
  set_msg(4);tone(90,4);
  if(!stolen&&!wraith_on){
   wraith_on=1;wraith_x=14;wraith_y=1;wraith_timer=0;
   draw_cell(wraith_x,wraith_y);
  }
 }else{
  set_msg(0);tone(300,2);
 }
 header_cache=-30000;draw_header();
 draw_cell(player_x,player_y);
 sync_score();
}
static void step_toward(int *mx,int *my,int tx,int ty){
 int dx=tx-*mx,dy=ty-*my,ox=*mx,oy=*my;
 if(dx!=0&&dy!=0){
  if(rnd(2)==0)dy=0;else dx=0;
 }
 if(dx>0)dx=1;else if(dx<0)dx=-1;
 if(dy>0)dy=1;else if(dy<0)dy=-1;
 if(walkable(*mx+dx,*my+dy)){
  *mx+=dx;*my+=dy;
 }else if(dx!=0&&walkable(*mx,*my+1)){
  *my+=1;
 }else if(dx!=0&&walkable(*mx,*my-1)){
  *my-=1;
 }else if(dy!=0&&walkable(*mx+1,*my)){
  *mx+=1;
 }else if(dy!=0&&walkable(*mx-1,*my)){
  *mx-=1;
 }
 if(*mx!=ox||*my!=oy){
  draw_cell(ox,oy);draw_cell(*mx,*my);
 }
}
static void play_frame(int input){
 int dirs,fire_edge=0,dx=0,dy=0;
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
 time_left--;
 if(time_left<=0){time_left=0;game_over(2);prev_dirs=dirs;return;}
 if(dirs&MOVE_LEFT)dx=-1;
 else if(dirs&MOVE_RIGHT)dx=1;
 else if(dirs&MOVE_UP)dy=-1;
 else if(dirs&MOVE_DOWN)dy=1;
 if(move_timer>0)move_timer--;
 if((dx!=0||dy!=0)&&move_timer<=0){
  move_timer=6;
  if(walkable(player_x+dx,player_y+dy)){
   int ox=player_x,oy=player_y;
   player_x+=dx;player_y+=dy;
   draw_cell(ox,oy);draw_cell(player_x,player_y);
   tone(400,1);
   if(player_x==1&&player_y==1){
    if(has_gold){
     score+=50;game_over(3);prev_dirs=dirs;return;
    }
    set_msg(8);
   }
  }
 }
 if(fire_edge)do_action();
 /* aranha: ronda e persegue devagar */
 spider_timer++;
 if(spider_timer>=26-level_no*4){
  spider_timer=0;
  if(rnd(3)==0){
   int rx=rnd(3)-1,ry=0,ox=spider_x,oy=spider_y;
   if(rx==0)ry=rnd(3)-1;
   if(walkable(spider_x+rx,spider_y+ry)){
    spider_x+=rx;spider_y+=ry;
    draw_cell(ox,oy);draw_cell(spider_x,spider_y);
   }
  }else{
   step_toward(&spider_x,&spider_y,player_x,player_y);
  }
 }
 if(invuln<=0&&spider_x==player_x&&spider_y==player_y){
  lose_life();
  if(game_state!=2){prev_dirs=dirs;return;}
 }
 /* espectro: persegue quem tem o ouro */
 if(wraith_on){
  wraith_timer++;
  if(wraith_timer>=16-level_no*2){
   wraith_timer=0;
   step_toward(&wraith_x,&wraith_y,player_x,player_y);
  }
  if(wraith_x==player_x&&wraith_y==player_y&&has_gold){
   int ox=wraith_x,oy=wraith_y;
   has_gold=0;gold_taken=0;stolen++;
   gold_x=1;gold_y=8;      /* escondido no sudoeste */
   wraith_on=0;
   set_msg(5);tone(500,6);
   header_cache=-30000;draw_header();
   draw_cell(ox,oy);draw_cell(gold_x,gold_y);
   draw_cell(player_x,player_y);
  }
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
