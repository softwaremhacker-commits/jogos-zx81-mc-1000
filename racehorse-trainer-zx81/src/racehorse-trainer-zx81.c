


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
#define C_BG      0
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
#define C_BORDER  2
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








/* ---------------- o jogo: Racehorse Trainer --------------
 * TROCA DECLARADA: o pedido era
 * Europa Universalis IV, mas nao ha
 * edicao ZX81 confirmada: e um jogo
 * de PC de 2013 (Paradox, Windows/
 * Mac/Linux). Substituto: Racehorse
 * Trainer, confirmado para o ZX81 em
 * descricoes publicas (simulacao de
 * temporada de corridas: treinar
 * puro-sangues e inscreve-los em
 * corridas por 20 semanas buscando
 * lucro, contra 15 treinadores com
 * 35 cavalos; atributos de linhagem,
 * distancia ideal, stamina e forma
 * atualizados apos cada corrida;
 * comeca com 25.000 libras e paga
 * despesas semanais de cocheira,
 * comida e veterinario, taxas de
 * inscricao e joquei; menu e corrida
 * desenhada da esquerda p/ direita)
 * e ainda nao convertido neste
 * conjunto. Recriacao original, sem
 * ROM, codigo ou arte copiados.
 * Escala declarada: cocheira de 4
 * cavalos seus e 7 rivais por corrida.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 75, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho incremental
 * na corrida, Q=baixo do joystick 1,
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
int week_no, cash_no, menu_sel, horse_sel;
int race_dist, prize_no, fee_no, wins_no, races_no;
int rank_no, acted_no, fit_no, cls_no, player_pos;
int rival_pos, expenses_no, prize_total, won_game;
unsigned char h_cls[4], h_fit[4], h_sta[4], h_dist[4];
unsigned char r_cls[7], r_fit[7];
int pos_no[8], prev_px[8];
static const char *const hname[4]={"AURORA","TROVAO","VELOZ","BRISA"};
static int iabs(int v){return v<0?-v:v;}
static void sync_score(void){
 fit_no=h_fit[horse_sel];cls_no=h_cls[horse_sel];
 player_pos=pos_no[0];rival_pos=0;
 {int i;for(i=1;i<8;i++)if(pos_no[i]>rival_pos)rival_pos=pos_no[i];}
 score=(unsigned int)((cash_no>0?cash_no*10:0)+wins_no*500+races_no*20);
 if(score>hi_score)hi_score=score;
 level_no=week_no;round_no=week_no;lives=20-week_no;
 player_x=player_pos;player_y=horse_sel;
 dots_left=20-week_no;dots_eaten=wins_no;
 ghosts_eaten=races_no;deaths=rank_no;
 boosts=fit_no;air_left=cash_no;dist_no=race_dist;
 enemy_pos=rival_pos;cross_pos=menu_sel;
 frightened=acted_no;chain=menu_sel;
 exposure=week_no;exposure_max=20;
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
 if(msg_id==1)return "TREINE E CORRA";
 if(msg_id==2)return "TREINO FEITO";
 if(msg_id==3)return "DESCANSO FEITO";
 if(msg_id==4)return "CAVALO TROCADO";
 if(msg_id==5)return "SEM DINHEIRO!";
 if(msg_id==6)return "JA AGIU NA SEMANA";
 if(msg_id==7)return "VENCEU A CORRIDA!";
 if(msg_id==8)return "PREMIO NA COLOCACAO";
 if(msg_id==9)return "FORA DO PREMIO";
 if(msg_id==10)return "SEMANA PASSOU";
 if(msg_id==11)return "LARGADA!";
 return "RACEHORSE TRAINER";
#else
 if(msg_id==1)return "TREINE, INSCREVA E LUCRE";
 if(msg_id==2)return "TREINO: FORMA E STAMINA SOBEM";
 if(msg_id==3)return "DESCANSO: FORMA RECUPERADA";
 if(msg_id==4)return "CAVALO VENDIDO E OUTRO COMPRADO";
 if(msg_id==5)return "SEM DINHEIRO PARA ISSO!";
 if(msg_id==6)return "JA TREINOU/DESCANSOU NA SEMANA";
 if(msg_id==7)return "VENCEU! PREMIO INTEIRO";
 if(msg_id==8)return "COLOCADO: PREMIO PARCIAL";
 if(msg_id==9)return "FORA DO PREMIO DESTA VEZ";
 if(msg_id==10)return "SEMANA PASSOU, DESPESAS PAGAS";
 if(msg_id==11)return "LARGADA! FOGO ACELERA A CENA";
 return "RACEHORSE TRAINER ZX81";
#endif
}
static void draw_horse(int x,int y,unsigned char c){
#ifdef SG6
 rect_el(x,y,4,2,c);rect_el(x+4,y-1,2,1,C_TXT);
 rect_el(x,y+2,1,1,c);rect_el(x+3,y+2,1,1,c);
#else
 rect(x+2,y+3,10,4,c);
 rect(x+11,y,3,4,c);
 rect(x+1,y+2,2,2,C_TXT);
 rect(x+3,y+7,2,4,c);rect(x+9,y+7,2,4,c);
 rect(x+6,y,3,3,C_TXT);
#endif
}
static void draw_all(void){
 int i;char buf[48];
 clear_screen();sync_score();
 buf[0]=0;
#ifdef SG6
 pair(buf,"SEM",week_no);scat(buf,"/20 ");pair(buf,"L",cash_no);scat(buf,"00");
 text_at(0,buf,C_TXT);
 buf[0]=0;pair(buf,"CORR ",race_dist);scat(buf,"F ");pair(buf,"PR",prize_no);scat(buf,"00");
 text_at(4,buf,C_ACC);
 for(i=0;i<4;i++){
  buf[0]=0;scat(buf,i==horse_sel?">":" ");scat(buf,hname[i]);
  pair(buf," C",h_cls[i]);pair(buf," F",h_fit[i]);
  buf[16]=0;text_at(9+i*4,buf,i==horse_sel?C_ACC:C_TXT);
 }
 {
  static const char *const items[5]={
   "TREINAR","CORRER","DESCANSAR","TROCAR CAVALO","PASSAR SEMANA"};
  buf[0]=0;scat(buf,"> ");scat(buf,items[menu_sel]);
  buf[16]=0;text_at(33,buf,C_ACC);
 }
 text_at(37,msg_text(),C_TXT);
 text_at(41,"I Q MENU O P CAVALO",C_ACC);
 text_at(45,"M/FOGO EXECUTA",C_TXT);
#else
 pair(buf,"SEMANA ",week_no);scat(buf,"/20  DINHEIRO ");
 pair(buf,"",cash_no);scat(buf,"00");
 small_text_at(1,buf,C_TXT);
 buf[0]=0;pair(buf,"CORRIDA ",race_dist);scat(buf,"F PREMIO ");
 pair(buf,"",prize_no);scat(buf,"00 TAXA ");pair(buf,"",fee_no);scat(buf,"00");
 small_text_at(10,buf,C_ACC);
 small_text_at(19,"  CAVALO  CLASSE FORMA STAM DIST",C_TXT);
 for(i=0;i<4;i++){
  buf[0]=0;scat(buf,i==horse_sel?"> ":"  ");scat(buf,hname[i]);
  while(slen(buf)<11)scat(buf," ");
  pair(buf,"",h_cls[i]);scat(buf,"      ");
  pair(buf,"",h_fit[i]);scat(buf,"   ");
  pair(buf,"",h_sta[i]);scat(buf,"  ");
  pair(buf,"",h_dist[i]);scat(buf,"F");
  small_text_at(28+i*9,buf,i==horse_sel?C_ACC:C_TXT);
 }
 {
  static const char *const items[5]={
   "TREINAR (400)","INSCREVER E CORRER","DESCANSAR",
   "TROCAR CAVALO (3000)","PASSAR SEMANA"};
  for(i=0;i<5;i++){
   buf[0]=0;scat(buf,i==menu_sel?"> ":"  ");scat(buf,items[i]);
   small_text_at(68+i*9,buf,i==menu_sel?C_ACC:C_TXT);
  }
 }
 draw_horse(8,118,C_ACC);
 draw_horse(52,118,C_TXT);
 draw_horse(96,118,C_BORDER);
 rect(0,132,128,2,C_BORDER);
 small_text_at(140,"RIVAIS 15 TREINADORES 35 CAVALOS",C_TXT);
 buf[0]=0;pair(buf,"VITORIAS ",wins_no);pair(buf," CORRIDAS ",races_no);
 pair(buf," ULTIMA COLOC ",rank_no);
 small_text_at(149,buf,C_TXT);
 buf[0]=0;pair(buf,"DESPESAS SEMANA ",4+skill_mode);scat(buf,"00");
 pair(buf," PREMIOS ",prize_total);scat(buf,"00");
 small_text_at(158,buf,C_ACC);
 small_text_at(183,msg_text(),C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_all();}
static void draw_race(void){
 int i;char buf[48];
 clear_screen();sync_score();
 buf[0]=0;
#ifdef SG6
 pair(buf,"CORRIDA ",race_dist);scat(buf,"F SEM");pair(buf,"",week_no);
 text_at(0,buf,C_TXT);
 for(i=0;i<8;i++){
  rect_el(0,9+i*5,64,1,C_BORDER);
  rect_el(61,5+i*5,1,5,C_ACC);
 }
 text_at(45,msg_text(),C_ACC);
#else
 pair(buf,"CORRIDA ",race_dist);scat(buf,"F SEMANA ");
 pair(buf,"",week_no);scat(buf," ");scat(buf,hname[horse_sel]);
 small_text_at(1,buf,C_TXT);
 for(i=0;i<8;i++){
  rect(0,20+i*19,128,1,C_BORDER);
  rect(120,12+i*19,2,18,C_ACC);
  buf[0]=0;pair(buf,"",i+1);
  draw_text_xy(1,10+i*19,buf,i==0?C_ACC:C_TXT,1);
 }
 small_text_at(183,msg_text(),C_ACC);
#endif
 for(i=0;i<8;i++)prev_px[i]=-1;
}
static void draw_race_horses(void){
 int i,px;
 for(i=0;i<8;i++){
#ifdef SG6
  px=1+pos_no[i]*50/100;if(px>52)px=52;
  if(px!=prev_px[i]){
   if(prev_px[i]>=0)rect_el(prev_px[i],5+i*5,6,4,C_BG);
   rect_el(0,9+i*5,64,1,C_BORDER);
   rect_el(61,5+i*5,1,5,C_ACC);
   draw_horse(px,6+i*5,i==0?C_ACC:(i&1)?C_TXT:C_GHOST);
   prev_px[i]=px;
  }
#else
  px=8+pos_no[i]*92/100;if(px>104)px=104;
  if(px!=prev_px[i]){
   if(prev_px[i]>=0)rect(prev_px[i],8+i*19,16,12,C_BG);
   rect(0,20+i*19,128,1,C_BORDER);
   rect(120,12+i*19,2,18,C_ACC);
   draw_horse(px,8+i*19,i==0?C_ACC:(i&1)?C_TXT:C_BORDER);
   prev_px[i]=px;
  }
#endif
 }
}
static void draw_scene(void){
#ifdef SG6
 rect_el(4,2,56,1,C_BORDER);rect_el(4,9,56,1,C_BORDER);
 draw_horse(10,4,C_ACC);draw_horse(30,4,C_TXT);draw_horse(48,4,C_GHOST);
#else
 rectL(6,6,116,2,C_BORDER);rectL(6,30,116,2,C_BORDER);
 draw_horse(14,14,C_ACC);draw_horse(54,14,C_TXT);draw_horse(94,14,C_BORDER);
#endif
}
static void draw_title(void){static const char*const ls[6]={"RACEHORSE","TRAINER","ZX81 20 SEMANAS","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();panel_lines(ls,6,4);buf[0]=0;pair(buf,"NIVEL ",skill_mode);if(hi_score>0)pair(buf," REC ",(int)hi_score);panel_line(10,buf,C_ACC);}
static void draw_help(void){static const char*const ls[12]={"AJUDA","20 SEMANAS LUCRO","COMECA 25000","MENU I Q CAV O P","M/FOGO EXECUTA","TREINO: FORMA +","DISTANCIA IDEAL","CONTA NA CORRIDA","PREMIO 1 2 3","DESPESA SEMANAL","FIM SEMANA 20","T TITULO"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[40];clear_screen();draw_scene();
 panel_line(4,won_game?"LUCRATIVA!":"FIM TEMPORADA",C_ACC);
 buf[0]=0;pair(buf,"DINHEIRO ",cash_no);scat(buf,"00");panel_line(5,buf,C_TXT);
 buf[0]=0;pair(buf,"VITORIAS ",wins_no);pair(buf," CORRIDAS ",races_no);panel_line(6,buf,C_TXT);
 buf[0]=0;pair(buf,"PREMIOS ",prize_total);scat(buf,"00");pair(buf," DESP ",expenses_no);scat(buf,"00");panel_line(7,buf,C_TXT);
 buf[0]=0;pair(buf,"PONTOS ",(int)score);pair(buf," SEMANA ",week_no);panel_line(8,buf,C_ACC);
 panel_line(10,"M TITULO",C_TXT);
}
static void new_race(void){
 race_dist=5+rnd(10);
 prize_no=38+race_dist*3+rnd(25);
 fee_no=3+race_dist/3;
}
static void setup_game(void){
 int i;
 games++;rng_state+=(unsigned int)frame_no*97U+31U;
 end_reason=0;won_game=0;phase=1;
 week_no=1;cash_no=250;menu_sel=1;horse_sel=0;
 wins_no=0;races_no=0;rank_no=0;acted_no=0;
 expenses_no=0;prize_total=0;
 for(i=0;i<4;i++){
  h_cls[i]=(unsigned char)(4+rnd(5));
  h_fit[i]=(unsigned char)(55+rnd(35));
  h_sta[i]=(unsigned char)(45+rnd(45));
  h_dist[i]=(unsigned char)(5+rnd(10));
 }
 for(i=0;i<8;i++)pos_no[i]=0;
 new_race();
 msg_id=1;prev_dirs=0;prev_fire=1;
 game_state=2;sync_score();draw_all();sfx_flag();
}
static void game_over(void){
 won_game=cash_no>250?1:0;
 end_reason=won_game?2:1;game_state=5;phase=2;
 sync_score();draw_game_over();
 if(won_game)sfx_fanfare();else sfx_bad();
}
static void advance_week(void){
 int exp=4+skill_mode;
 cash_no-=exp;expenses_no+=exp;
 week_no++;acted_no=0;
 if(week_no>20||cash_no<0){game_over();return;}
 new_race();draw_all();
}
static void start_race(void){
 int i;
 if(cash_no<fee_no){set_msg(5);sfx_bad();return;}
 cash_no-=fee_no;races_no++;
 for(i=0;i<7;i++){
  r_cls[i]=(unsigned char)(3+skill_mode+rnd(5));
  r_fit[i]=(unsigned char)(45+rnd(40));
 }
 for(i=0;i<8;i++)pos_no[i]=0;
 msg_id=11;game_state=3;phase=3;
 draw_race();draw_race_horses();sfx_flag();
}
static void finish_race(void){
 int i,prize=0;
 rank_no=1;
 for(i=1;i<8;i++)if(pos_no[i]>pos_no[0])rank_no++;
 if(rank_no==1){prize=prize_no;wins_no++;msg_id=7;}
 else if(rank_no==2){prize=prize_no/3;msg_id=8;}
 else if(rank_no==3){prize=prize_no/6;msg_id=8;}
 else msg_id=9;
 cash_no+=prize;prize_total+=prize;
 h_fit[horse_sel]=(unsigned char)(h_fit[horse_sel]>14+race_dist?
  h_fit[horse_sel]-(6+race_dist/2):25);
 if(rank_no<=3&&h_cls[horse_sel]<10)h_cls[horse_sel]++;
 if(rank_no>6&&h_cls[horse_sel]>1)h_cls[horse_sel]--;
 game_state=2;phase=1;
 if(prize>0)sfx_fanfare();else sfx_bad();
 advance_week();
}
static void race_tick(int input){
 int i,steps,sp,mismatch;
 if((frame_no%3)!=0)return;
 steps=(input&MOVE_FIRE)?2:1;
 while(steps>0){
  steps--;
  for(i=0;i<8;i++){
   if(i==0){
    mismatch=iabs(race_dist-h_dist[horse_sel]);
    sp=h_cls[horse_sel]+h_fit[horse_sel]/18-mismatch/2;
    if(pos_no[i]>60&&h_sta[horse_sel]<50)sp-=2;
   }else{
    sp=r_cls[i-1]+r_fit[i-1]/18-rnd(3);
    if(pos_no[i]>60&&r_fit[i-1]<55)sp-=2;
   }
   sp+=rnd(4);
   if(sp<2)sp=2;
   pos_no[i]+=sp;
   if(pos_no[i]>110)pos_no[i]=110;
  }
 }
 draw_race_horses();sync_score();
 for(i=0;i<8;i++)if(pos_no[i]>=100){finish_race();return;}
}
static void execute(void){
 if(menu_sel==0){
  if(acted_no){set_msg(6);sfx_bad();return;}
  if(cash_no<4){set_msg(5);sfx_bad();return;}
  cash_no-=4;acted_no=1;
  h_fit[horse_sel]=(unsigned char)(h_fit[horse_sel]>92?100:h_fit[horse_sel]+8);
  h_sta[horse_sel]=(unsigned char)(h_sta[horse_sel]>96?100:h_sta[horse_sel]+4);
  set_msg(2);sfx_ok();return;
 }
 if(menu_sel==1){start_race();return;}
 if(menu_sel==2){
  if(acted_no){set_msg(6);sfx_bad();return;}
  acted_no=1;
  h_fit[horse_sel]=(unsigned char)(h_fit[horse_sel]>85?100:h_fit[horse_sel]+15);
  set_msg(3);sfx_ok();return;
 }
 if(menu_sel==3){
  if(cash_no<30){set_msg(5);sfx_bad();return;}
  cash_no-=30;
  h_cls[horse_sel]=(unsigned char)(4+rnd(6));
  h_fit[horse_sel]=(unsigned char)(60+rnd(35));
  h_sta[horse_sel]=(unsigned char)(50+rnd(45));
  h_dist[horse_sel]=(unsigned char)(5+rnd(10));
  set_msg(4);sfx_ok();return;
 }
 msg_id=10;advance_week();sfx_ok();
}
static void play_frame(int input){
 int dirs,edge,fire,fire_edge;
 if(game_state==3){race_tick(input);return;}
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
 if(edge&MOVE_UP){menu_sel=(menu_sel+4)%5;draw_all();sfx_ok();}
 else if(edge&MOVE_DOWN){menu_sel=(menu_sel+1)%5;draw_all();sfx_ok();}
 else if(edge&MOVE_LEFT){horse_sel=(horse_sel+3)%4;draw_all();sfx_ok();}
 else if(edge&MOVE_RIGHT){horse_sel=(horse_sel+1)%4;draw_all();sfx_ok();}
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
    week_no=1;cash_no=250;phase=0;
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
        } else if (game_state == 2 || game_state == 3) {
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
