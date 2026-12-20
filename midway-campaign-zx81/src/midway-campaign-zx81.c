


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








/* ---------------- o jogo: Midway Campaign ------------------
 * TROCA DECLARADA: o pedido era
 * Factorio, mas nao ha edicao ZX81
 * confirmada (jogo moderno de PC).
 * Substituto: Midway Campaign,
 * confirmado para ZX81 (1983, Avalon
 * Hill) e ainda nao convertido.
 * Recriacao original das regras de
 * descricoes publicas: 4 a 7 jun 1942,
 * turnos de 1 hora, mapa 12x12, TF-16
 * (Enterprise+Hornet), TF-17
 * (Yorktown) e Midway contra a forca
 * japonesa (Akagi, Kaga, Soryu,
 * Hiryu); PBYs procuram o inimigo;
 * avioes abaixo do conves, armados no
 * conves, em CAP ou em ataque; fim
 * com porta-avioes afundados, forca
 * fora do mapa ou fim do prazo, com
 * pontos de vitoria. Sem ROM, codigo
 * ou arte copiados. Escala declarada:
 * partida de ate 72 horas de jogo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 74, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho so quando o
 * estado muda, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E, SG6 -DSG6
 * $60 (A/S global, placar em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de comparacoes
 * booleanas em C/sccz80. */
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
static int prev_dirs, prev_fire;
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
int hour_no, day_no, clock_h;
int tf16_x, tf16_y, tf17_x, tf17_y, jap_x, jap_y;
int jap_spotted, us_spotted, menu_sel, carrier_sel;
int course16, course17, strikes, jap_strikes;
int planes_lost, jap_sunk, us_sunk, won_game;
int cap_no, deck_no, below_no, jap_hp_total, us_hp_total;
int pending_planes, pending_from, jap_cooldown;
unsigned char us_hp[4], jap_hp[4];
unsigned char cap_p[4], deck_p[4], below_p[4];
static const signed char dirx[8]={0,1,1,1,0,-1,-1,-1};
static const signed char diry[8]={-1,-1,0,1,1,1,0,-1};
static const char *const cname[4]={"ENTERPRISE","HORNET","YORKTOWN","MIDWAY"};
static int iabs(int v){return v<0?-v:v;}
static int dist2(int ax,int ay,int bx,int by){
 int dx=iabs(ax-bx),dy=iabs(ay-by);
 return dx>dy?dx:dy;
}
static void totals(void){
 int i;us_hp_total=0;jap_hp_total=0;us_sunk=0;jap_sunk=0;
 for(i=0;i<4;i++){us_hp_total+=us_hp[i];jap_hp_total+=jap_hp[i];
  if(us_hp[i]==0&&i<3)us_sunk++;
  if(jap_hp[i]==0)jap_sunk++;}
 cap_no=cap_p[carrier_sel];deck_no=deck_p[carrier_sel];
 below_no=below_p[carrier_sel];
}
static void sync_score(void){
 totals();
 if(score>hi_score)hi_score=score;
 level_no=day_no;round_no=day_no;
 player_x=tf16_x;player_y=tf16_y;lives=3-us_sunk;
 dots_left=jap_hp_total;dots_eaten=jap_sunk;
 ghosts_eaten=strikes;deaths=us_sunk;
 boosts=cap_no;air_left=deck_no;dist_no=hour_no;
 enemy_pos=jap_y*12+jap_x;cross_pos=tf17_y*12+tf17_x;
 frightened=jap_spotted;chain=menu_sel;
 exposure=hour_no;exposure_max=72;
 *(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);
 *(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);
}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void rectL(int x,int y,int w,int h,unsigned char c){
#ifdef SG6
 int ew=w/2,eh=h/4;if(ew<1)ew=1;if(eh<1)eh=1;rect_el(x/2,y/4,ew,eh,c);
#else
 rect(x,y,w,h,c);
#endif
}
static const char *msg_text(void){
#ifdef SG6
 if(msg_id==1)return "PBY PROCURAM JAP";
 if(msg_id==2)return "JAP AVISTADOS!";
 if(msg_id==3)return "CAP NO AR";
 if(msg_id==4)return "CONVES ARMADO";
 if(msg_id==5)return "ATAQUE LANCADO!";
 if(msg_id==6)return "SEM ALVO/CONVES";
 if(msg_id==7)return "FORA DE ALCANCE";
 if(msg_id==8)return "HORA AVANCOU";
 if(msg_id==9)return "DANO NO JAPONES!";
 if(msg_id==10)return "ATAQUE JAPONES!";
 if(msg_id==11)return "CURSO AJUSTADO";
 if(msg_id==12)return "NAVIO AFUNDADO!";
 return "MIDWAY CAMPAIGN";
#else
 if(msg_id==1)return "PBY PROCURAM O INIMIGO";
 if(msg_id==2)return "FORCA JAPONESA AVISTADA!";
 if(msg_id==3)return "CAP DE CACA NO AR";
 if(msg_id==4)return "AVIOES ARMADOS NO CONVES";
 if(msg_id==5)return "GRUPO DE ATAQUE LANCADO!";
 if(msg_id==6)return "SEM ALVO OU CONVES VAZIO";
 if(msg_id==7)return "ALVO FORA DE ALCANCE MAX 4";
 if(msg_id==8)return "UMA HORA DE OPERACOES PASSOU";
 if(msg_id==9)return "ATAQUE AMERICANO ACERTOU!";
 if(msg_id==10)return "ATAQUE JAPONES ACERTOU!";
 if(msg_id==11)return "CURSO AJUSTADO";
 if(msg_id==12)return "PORTA-AVIOES AFUNDADO!";
 return "MIDWAY CAMPAIGN 1942";
#endif
}
static void draw_all(void){
 int x,y,i;char buf[48];
 clear_screen();sync_score();
 buf[0]=0;
#ifdef SG6
 pair(buf,"DIA",day_no);pair(buf," ",clock_h);scat(buf,"H PTS");pair(buf,"",(int)score);
 text_at(0,buf,C_TXT);
 for(y=0;y<12;y++)for(x=0;x<12;x++)
  rect_el(8+x*3,4+y*2,1,1,C_BORDER);
 rect_el(8+4*3,4+6*2,2,2,C_TXT);
 rect_el(8+tf16_x*3,4+tf16_y*2,2,2,C_WIN);
 rect_el(8+tf17_x*3,4+tf17_y*2,2,2,C_GHOST);
 if(jap_spotted)rect_el(8+jap_x*3,4+jap_y*2,2,2,C_ACC);
 buf[0]=0;scat(buf,cname[carrier_sel]);buf[4]=0;pair(buf," CAP",cap_no);
 pair(buf," CONV",deck_no);pair(buf," AB",below_no);
 buf[16]=0;text_at(29,buf,C_TXT);
 buf[0]=0;pair(buf,"EUA",us_hp_total);pair(buf," JAP",jap_hp_total);
 if(jap_spotted)scat(buf," VISTO");else scat(buf," OCULTO");
 buf[16]=0;text_at(33,buf,C_ACC);
#else
 pair(buf,"DIA ",day_no);scat(buf," JUN 1942  ");pair(buf,"",clock_h);
 scat(buf,":00  PONTOS ");pair(buf,"",(int)score);
 small_text_at(1,buf,C_TXT);
 for(y=0;y<12;y++)for(x=0;x<12;x++)
  rect(16+x*8,14+y*8,2,2,C_BORDER);
 rect(16+4*8-2,14+6*8-2,7,7,C_BORDER);
 draw_text_xy(16+4*8,14+6*8,"M",C_BG,1);
 rect(16+tf16_x*8-2,14+tf16_y*8-2,7,7,C_TXT);
 draw_text_xy(16+tf16_x*8,14+tf16_y*8,"6",C_BG,1);
 rect(16+tf17_x*8-2,14+tf17_y*8-2,7,7,C_TXT);
 draw_text_xy(16+tf17_x*8,14+tf17_y*8,"7",C_BG,1);
 if(jap_spotted){
  rect(16+jap_x*8-2,14+jap_y*8-2,7,7,C_ACC);
  draw_text_xy(16+jap_x*8,14+jap_y*8,"J",C_BG,1);
 }
 buf[0]=0;scat(buf,cname[carrier_sel]);pair(buf," HP",us_hp[carrier_sel]);
 pair(buf," CAP",cap_no);pair(buf," CONV",deck_no);pair(buf," AB",below_no);
 small_text_at(112,buf,C_TXT);
 buf[0]=0;pair(buf,"EUA HP ",us_hp_total);pair(buf," JAP HP ",jap_hp_total);
 if(jap_spotted)scat(buf," J VISTO");else scat(buf," J OCULTO");
 small_text_at(121,buf,C_ACC);
#endif
 {
  static const char *const items[6]={
   "CURSO TF-16","CURSO TF-17","CAP CACA","ARMAR CONVES",
   "LANCAR ATAQUE","AVANCAR 1 HORA"};
  for(i=0;i<6;i++){
   buf[0]=0;scat(buf,i==menu_sel?"> ":"  ");scat(buf,items[i]);
   if(i==0)pair(buf," ",course16*45);
   if(i==1)pair(buf," ",course17*45);
   if(i>=2&&i<=4){scat(buf," ");scat(buf,cname[carrier_sel]);}
#ifdef SG6
   if(i==menu_sel){buf[16]=0;text_at(37,buf,C_ACC);}
#else
   small_text_at(131+i*8,buf,i==menu_sel?C_ACC:C_TXT);
#endif
  }
 }
#ifdef SG6
 text_at(41,msg_text(),C_TXT);
 text_at(45,"I Q MENU M EXEC",C_ACC);
#else
 small_text_at(183,msg_text(),C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_all();}
static void draw_scene(void){
#ifdef SG6
 rect_el(20,1,24,8,C_BORDER);rect_el(24,3,16,4,C_BG);
 rect_el(30,4,4,2,C_ACC);rect_el(26,5,12,1,C_TXT);
#else
 rectL(34,4,60,34,C_BORDER);rectL(42,12,44,18,C_BG);
 rectL(56,16,16,8,C_ACC);rectL(44,26,40,4,C_TXT);
 rectL(60,8,8,8,C_WIN);
#endif
}
static void draw_title(void){static const char*const ls[6]={"MIDWAY","CAMPAIGN","ZX81 1942","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();panel_lines(ls,6,4);buf[0]=0;pair(buf,"NIVEL ",skill_mode);if(hi_score>0)pair(buf," REC ",(int)hi_score);panel_line(10,buf,C_ACC);}
static void draw_help(void){static const char*const ls[12]={"AJUDA","I Q MENU O P AJUST","M/FOGO EXECUTA","CURSO TF16 TF17","CAP PROTEGE NAVIO","ARMAR POE CONVES","LANCAR EXIGE ALVO","PBY AVISTA JAP","ATAQUE ALCANCE 4","AVANCAR 1 HORA","AFUNDE 4 JAPONESES","T TITULO"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[40];clear_screen();draw_scene();
 panel_line(4,won_game?"VITORIA!":"FIM DA BATALHA",C_ACC);
 buf[0]=0;pair(buf,"PONTOS ",(int)score);pair(buf," DIA ",day_no);panel_line(5,buf,C_TXT);
 buf[0]=0;pair(buf,"JAP AFUNDADOS ",jap_sunk);scat(buf,"/4");pair(buf," EUA ",us_sunk);scat(buf,"/3");panel_line(6,buf,C_TXT);
 buf[0]=0;pair(buf,"ATAQUES ",strikes);pair(buf," AVIOES PERD ",planes_lost);panel_line(7,buf,C_TXT);
 buf[0]=0;pair(buf,"HORAS ",hour_no);pair(buf," HP EUA ",us_hp_total);pair(buf," JAP ",jap_hp_total);panel_line(8,buf,C_ACC);
 panel_line(10,"M TITULO",C_TXT);
}
static void setup_game(void){
 int i;
 games++;rng_state+=(unsigned int)frame_no*97U+17U;
 score=0;end_reason=0;won_game=0;phase=1;
 hour_no=0;day_no=4;clock_h=6;
 tf16_x=7;tf16_y=4;tf17_x=7;tf17_y=7;jap_x=1;jap_y=4;
 jap_spotted=0;us_spotted=0;menu_sel=5;carrier_sel=0;
 course16=6;course17=6;strikes=0;jap_strikes=0;
 planes_lost=0;pending_planes=0;pending_from=0;jap_cooldown=0;
 for(i=0;i<3;i++){us_hp[i]=3;cap_p[i]=0;deck_p[i]=0;below_p[i]=30;}
 us_hp[3]=4;cap_p[3]=0;deck_p[3]=0;below_p[3]=24;
 for(i=0;i<4;i++)jap_hp[i]=(unsigned char)(skill_mode==3?4:3);
 msg_id=1;prev_dirs=0;prev_fire=1;
 game_state=2;sync_score();draw_all();sfx_flag();
}
static void game_over(int won){
 won_game=won;end_reason=won?2:1;game_state=5;phase=2;
 if(won)score+=1000;
 sync_score();draw_game_over();
 if(won)sfx_fanfare();else sfx_bad();
}
static int carrier_x(int c){return c==2?tf17_x:(c==3?4:tf16_x);}
static int carrier_y(int c){return c==2?tf17_y:(c==3?6:tf16_y);}
static void resolve_us_strike(void){
 int dmg,i,loss;
 if(pending_planes<=0)return;
 dmg=pending_planes/7+rnd(2);
 if(dmg<1)dmg=1;
 loss=pending_planes/6+rnd(3);
 planes_lost+=loss;
 if(score>=(unsigned int)(loss*5))score-=(unsigned int)(loss*5);
 for(i=0;i<4&&dmg>0;i++){
  if(jap_hp[i]>0){
   int hit=dmg>jap_hp[i]?jap_hp[i]:dmg;
   jap_hp[i]=(unsigned char)(jap_hp[i]-hit);dmg-=hit;
   score+=(unsigned int)(hit*200);
   if(jap_hp[i]==0){score+=1000;msg_id=12;}
  }
 }
 if(pending_planes-loss>0)
  below_p[pending_from]=(unsigned char)(below_p[pending_from]+pending_planes-loss);
 pending_planes=0;us_spotted=1;
 if(msg_id!=12)msg_id=9;
 sfx_boom();
}
static void jap_strike(void){
 int target,dmg,prot;
 if(jap_cooldown>0){jap_cooldown--;return;}
 if(!us_spotted)return;
 if(dist2(jap_x,jap_y,tf16_x,tf16_y)>4&&
    dist2(jap_x,jap_y,tf17_x,tf17_y)>4&&
    dist2(jap_x,jap_y,4,6)>4)return;
 jap_strikes++;jap_cooldown=skill_mode==1?5:3;
 target=rnd(4);
 if(us_hp[target]==0)target=3;
 if(us_hp[target]==0)return;
 prot=cap_p[target]/6;
 dmg=1+rnd(2)-prot;
 if(dmg<0)dmg=0;
 if(dmg>us_hp[target])dmg=us_hp[target];
 us_hp[target]=(unsigned char)(us_hp[target]-dmg);
 if(score>=(unsigned int)(dmg*150))score-=(unsigned int)(dmg*150);
 else score=0;
 if(us_hp[target]==0){cap_p[target]=0;deck_p[target]=0;below_p[target]=0;msg_id=12;}
 else msg_id=10;
 sfx_boom();
}
static void advance_hour(void){
 hour_no++;clock_h++;
 if(clock_h>=24){clock_h=0;day_no++;}
 msg_id=8;
 resolve_us_strike();
 if((hour_no&1)==0){
  tf16_x+=dirx[course16];tf16_y+=diry[course16];
  tf17_x+=dirx[course17];tf17_y+=diry[course17];
 }
 if(hour_no%3==0&&jap_x<3)jap_x++;
 else if(hour_no%4==0&&jap_y<6&&jap_x>=3)jap_y++;
 if(!jap_spotted){
  if(hour_no>=2&&dist2(jap_x,jap_y,4,6)<=6){jap_spotted=1;msg_id=2;sfx_flag();}
  else if(dist2(jap_x,jap_y,tf16_x,tf16_y)<=4){jap_spotted=1;msg_id=2;sfx_flag();}
 }
 if(dist2(jap_x,jap_y,tf16_x,tf16_y)<=4)us_spotted=1;
 jap_strike();
 sync_score();
 if(jap_hp_total==0){game_over(1);return;}
 if(us_sunk>=3){game_over(0);return;}
 if(tf16_x<0||tf16_x>11||tf16_y<0||tf16_y>11||
    tf17_x<0||tf17_x>11||tf17_y<0||tf17_y>11){game_over(jap_sunk>=2);return;}
 if(hour_no>=72||day_no>7){game_over(jap_sunk>=2);return;}
 draw_all();
}
static void execute(void){
 int c=carrier_sel,n;
 if(menu_sel==0||menu_sel==1){set_msg(11);sfx_ok();return;}
 if(menu_sel==5){advance_hour();return;}
 if(us_hp[c]==0){set_msg(6);sfx_bad();return;}
 if(menu_sel==2){
  n=below_p[c]>6?6:below_p[c];
  if(n==0){set_msg(6);sfx_bad();return;}
  below_p[c]=(unsigned char)(below_p[c]-n);
  cap_p[c]=(unsigned char)(cap_p[c]+n);
  set_msg(3);sfx_ok();return;
 }
 if(menu_sel==3){
  n=below_p[c]>14?14:below_p[c];
  if(n==0){set_msg(6);sfx_bad();return;}
  below_p[c]=(unsigned char)(below_p[c]-n);
  deck_p[c]=(unsigned char)(deck_p[c]+n);
  set_msg(4);sfx_ok();return;
 }
 if(!jap_spotted||deck_p[c]==0||pending_planes>0){set_msg(6);sfx_bad();return;}
 if(dist2(carrier_x(c),carrier_y(c),jap_x,jap_y)>4){set_msg(7);sfx_bad();return;}
 pending_planes=deck_p[c];pending_from=c;deck_p[c]=0;
 strikes++;set_msg(5);sfx_flag();
}
static void play_frame(int input){
 int dirs,edge,fire,fire_edge;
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
 if(edge&MOVE_UP){menu_sel=(menu_sel+5)%6;draw_all();sfx_ok();}
 else if(edge&MOVE_DOWN){menu_sel=(menu_sel+1)%6;draw_all();sfx_ok();}
 else if(edge&MOVE_LEFT||edge&MOVE_RIGHT){
  int d=(edge&MOVE_RIGHT)?1:7;
  if(menu_sel==0)course16=(course16+d)%8;
  else if(menu_sel==1)course17=(course17+d)%8;
  else if(menu_sel>=2&&menu_sel<=4)
   carrier_sel=(carrier_sel+(d==1?1:3))%4;
  draw_all();sfx_ok();
 }
 else if(fire_edge)execute();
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
    dots_left = 12;
    air_left = 0;
    day_no=4;clock_h=6;tf16_x=7;tf16_y=4;phase=0;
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
