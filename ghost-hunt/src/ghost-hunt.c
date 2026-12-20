/*
 * GHOST HUNT ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era RimWorld,
 * mas nao se confirmou edicao ZX81 nas
 * descricoes publicas consultadas (RimWorld
 * e o simulador de colonia da Ludeon
 * Studios, 2013/2018, para computadores e
 * consoles modernos). Substituto: Ghost
 * Hunt (Personal Software Services, ZX81
 * 16K, 1982), ainda nao convertido neste
 * conjunto: labirinto de pontos com quatro
 * fantasmas de comportamentos distintos.
 * Recriacao original a partir dessa
 * descricao, sem ROM/codigo/arte copiados:
 * labirinto, desenho, pontuacao (ponto 10,
 * pastilha 50, fantasmas 200-1600 em
 * cadeia, bonus 500), 3 vidas, vida extra
 * aos 2000, A gira velocidade 1-3, M/fogo
 * pausa. Preparado por Marcelo Coelho
 * Silva. Sequencia 74, conjunto ZX 81 -
 * MC 1000. Modo de jogo, IRQ propria,
 * matriz AY reg7 reescrito, desenho
 * incremental, Q=baixo do joystick 1, quem
 * comeca escolhe teclado/joystick. CG6
 * $98, RG6 -DMONO $9E, SG6 -DSG6 $60 (A/S
 * global, placar em letras de bloco,
 * EMU1000 nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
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

/* cores: CG6 fundo verde, paredes azuis, pontos
 * amarelos, jogador amarelo, fantasmas vermelho/
 * azul/amarelo/vermelho (olhos distintos),
 * assustados azuis. SG6 fundo preto, fantasmas
 * vermelho/azul/amarelo/vermelho. MONO logico. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_WALL1   2
#define C_WALL2   0
#define C_BALL     2
#define C_DARK     4
#define C_BAT     1
#define C_BAT2    3
#define C_BALL2    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_WALL1   0
#define C_WALL2   1
#define C_BALL     0
#define C_DARK     1
#define C_BAT     0
#define C_BAT2    0
#define C_BALL2    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#else
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_WALL1   2
#define C_WALL2   0
#define C_BALL     1
#define C_DARK     0
#define C_BAT     1
#define C_BAT2    3
#define C_BALL2    3
#define C_BEAM    3
#define C_TRAP    2
#define C_WIN     1
#define C_BORDER  3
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
    static const unsigned char latch[13] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD,
         0x7F, 0xBF, 0xF7, 0xFB, 0xBF, 0xFE};
    static const unsigned char mask[13] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01,
         0x01, 0x04, 0x01, 0x04, 0x02, 0x08};
    static const char chars[13] =
        {'H', 'M', '9', 'T', '\\', '[', 'A',
         'G', 'V', 'C', 'R', 'N', 'Z'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 13; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 13; i++)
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






/* ---------------- o jogo: Ghost Hunt -------------------
 * Labirinto 16x12 original: comer todos os pontos
 * fugindo de quatro fantasmas com comportamentos
 * distintos (vermelho persegue, rosa embosca a
 * frente, azul persegue devagar, laranja imprevisivel
 * e recua quando perto). Pastilha de poder nos quatro
 * cantos deixa os fantasmas assustados por um tempo:
 * come-los vale 200/400/800/1600 em cadeia. Ponto=10,
 * pastilha=50, limpar o labirinto=bonus 500 e proximo
 * nivel (fantasmas mais rapidos), 3 vidas, vida extra
 * aos 2000. A gira a velocidade 1-3, M/fogo pausa.
 * Desenho incremental: so as pecas que mudam. */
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
int fuel_no, vel_x, vel_y, brakes_no, thrusts_no;
int ship_px, ship_py, prev_cx, prev_cy;
int paused_no, extra_given;
static int header_cache, msg_cache, over_timer;
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static const char *const maze[12]={
 "################",
 "#o...#....#...o#",
 "#....#....#....#",
 "#.##....##...#.#",
 "#....##....##..#",
 "#..#....##.....#",
 "##.#.##....#.#.#",
 "#....##.##...#.#",
 "#..#....##.....#",
 "#.##..#....#.#.#",
 "#o...#....#...o#",
 "################"};
static unsigned char dots[192];
static int px, py, pdir, pwant, ptimer;
static int gx[4], gy[4], gdir[4], gtimer[4], gdelay[4];
static const unsigned char gstart[8]={6,5, 9,5, 7,7, 10,7};
static const int ddx[4]={1,-1,0,0};
static const int ddy[4]={0,0,-1,1};
static int is_wall(int x,int y){
 if(x<0||x>15||y<0||y>11)return 1;
 return maze[y][x]=='#';
}
static void sync_score(void){
 if(score>hi_score)hi_score=score;
 level_no=round_no;player_x=px;player_y=py;
 speed=pdir;want_dir=pwant;
 *(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);
 *(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);
}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void box(int lx,int ly,int w,int h,unsigned char c){
#ifdef SG6
 rect_el(lx,ly,w,h,c);
#else
 rect(lx*2,ly*4,w*2,h*4,c);
#endif
}
static unsigned char ghost_color(int i){
 if(frightened>0){
#ifdef MONO
  return C_WALL2;
#else
  return 2;
#endif
 }
 if(i==0)return C_ACC;
 if(i==1)return C_WALL1;
 if(i==2)return C_TXT;
 return C_ACC;
}
static void draw_tile(int tx,int ty){
 int x=tx*4,y=6+ty*3;
 unsigned char d=dots[ty*16+tx];
 if(is_wall(tx,ty)){
  box(x,y,4,3,C_WALL1);
  box(x+1,y+1,2,1,C_BG);
  return;
 }
 box(x,y,4,3,C_BG);
 if(d==1)box(x+1,y+1,2,1,C_TXT);
 else if(d==2){
  box(x+1,y,2,3,C_ACC);
  box(x+1,y+1,2,1,C_TXT);
 }
}
static void draw_player(void){
 int x=px*4,y=6+py*3;
 box(x,y,4,3,C_BAT);
 box(x+1,y,1,1,C_BG);
 if(pdir==0)box(x+3,y+1,1,1,C_BG);
 else if(pdir==1)box(x,y+1,1,1,C_BG);
 else if(pdir==2)box(x+2,y,2,1,C_BG);
 else if(pdir==3)box(x+2,y+2,2,1,C_BG);
}
static void draw_ghost(int i){
 int x=gx[i]*4,y=6+gy[i]*3;
 unsigned char eye;
 if(gdelay[i]>0){draw_tile(gx[i],gy[i]);return;}
 box(x,y,4,3,ghost_color(i));
#ifdef MONO
 if(frightened>0){
  box(x,y,4,1,C_TXT);box(x,y+2,4,1,C_TXT);
  eye=C_TXT;
 }else eye=C_BG;
#else
 eye=(i==2&&frightened==0)?C_ACC:C_TXT;
#endif
 box(x,y+1,1,1,eye);
 box(x+2,y+1,1,1,eye);
 box(x+1,y+2,1,1,C_BG);
 box(x+3,y+2,1,1,C_BG);
}
static void draw_header(void){
 char buf[48];
 int code=(int)score*3+lives*101+round_no*17+dots_left;
 if(code==header_cache)return;
 header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"P",(int)score);pair(buf," V",lives);
 pair(buf," N",round_no);pair(buf," R",dots_left);
 text_at(1,buf,C_TXT);
#else
 pair(buf,"P ",(int)score);pair(buf," V ",lives);
 pair(buf," N ",round_no);pair(buf," RESTAM ",dots_left);
 small_text_at(2,buf,C_TXT);
 buf[0]=0;scat(buf,"COMA TODOS OS PONTOS");
 small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){
 const char*s;
 if(msg_id==msg_cache)return;
 msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="FUJA FANTASMAS";else if(msg_id==2)s="ASSUSTADOS!";else if(msg_id==3)s="LABIRINTO LIMPO";else if(msg_id==4)s="PEGARAM VOCE";else if(msg_id==5)s="PAUSA";else if(msg_id==6)s="FIM DE JOGO";else if(msg_id==7)s="VIDA EXTRA";else s="COMA OS PONTOS";
#else
 if(msg_id==1)s="FUJA DOS QUATRO FANTASMAS";else if(msg_id==2)s="ASSUSTADOS: COMA OS FANTASMAS!";else if(msg_id==3)s="LABIRINTO LIMPO: BONUS 500";else if(msg_id==4)s="UM FANTASMA PEGOU VOCE";else if(msg_id==5)s="PAUSA: M OU FOGO CONTINUA";else if(msg_id==6)s="FIM DE JOGO";else if(msg_id==7)s="VIDA EXTRA AOS 2000 PONTOS";else s="COMA TODOS OS PONTOS";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(182,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
static void draw_field(void){
 int x,y,i;
 clear_screen();header_cache=-30000;msg_cache=-1;
 box(0,5,64,1,C_BORDER);box(0,42,64,1,C_BORDER);
 for(y=0;y<12;y++)
  for(x=0;x<16;x++)
   draw_tile(x,y);
 draw_player();
 for(i=0;i<4;i++)draw_ghost(i);
 sync_score();draw_header();draw_msg();
}
static void reset_positions(void){
 int i;
 px=7;py=10;pdir=-1;pwant=-1;ptimer=0;
 frightened=0;chain=0;paused_no=0;
 for(i=0;i<4;i++){
  gx[i]=gstart[i*2];gy[i]=gstart[i*2+1];
  gdir[i]=2;gtimer[i]=i*3;gdelay[i]=0;
 }
}
static void reset_dots(void){
 int x,y;
 dots_left=0;
 for(y=0;y<12;y++)
  for(x=0;x<16;x++){
   char ch=maze[y][x];
   unsigned char d=0;
   if(ch=='.')d=1;
   else if(ch=='o')d=2;
   if(x==7&&y==10)d=0;
   dots[y*16+x]=d;
   if(d)dots_left++;
  }
}
static void draw_scene(void){
 int i;
 /* fileira de pontos, jogador e fantasmas */
 for(i=0;i<8;i++)box(6+i*3,12,2,1,C_TXT);
 box(8,7,4,3,C_BAT);box(11,8,1,1,C_BG);
 frightened=0;
 gx[0]=20;gy[0]=0;gx[1]=28;gy[1]=0;
 gx[2]=36;gy[2]=0;gx[3]=44;gy[3]=0;
 for(i=0;i<4;i++){
  int sx=gx[i],sy=gy[i];
  box(sx,7,4,3,ghost_color(i));
  box(sx,8,1,1,C_TXT);box(sx+2,8,1,1,C_TXT);
  box(sx+1,9,1,1,C_BG);box(sx+3,9,1,1,C_BG);
  gx[i]=sx;gy[i]=sy;
 }
}
static void draw_title(void){
 static const char*const ls[7]={"GHOST HUNT","ZX81","COMA OS PONTOS","FUJA FANTASMAS","H AJUDA","M COMECA","FOGO JOYSTICK"};
 char buf[36];
 clear_screen();draw_scene();
 panel_lines(ls,7,4);
 buf[0]=0;pair(buf,"VELOCIDADE ",skill_mode);scat(buf,"/3");
 panel_line(11,buf,C_ACC);
}
static void draw_help(void){
 static const char*const ls[12]={"AJUDA","COMA TODOS OS","PONTOS DO LABIRINTO","QUATRO FANTASMAS","PERSEGUEM VOCE","PASTILHA NOS CANTOS","ASSUSTA FANTASMAS","COMA-LOS P BONUS","CADEIA 200 A 1600","3 VIDAS EXTRA 2000","M OU FOGO PAUSA","T TITULO"};
 clear_screen();panel_lines(ls,12,0);
}
static void setup_game(void){
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 score=0;lives=3;round_no=1;deaths=0;
 dots_eaten=0;ghosts_eaten=0;end_reason=0;
 over_timer=0;extra_given=0;msg_id=1;
 reset_dots();reset_positions();
 game_state=2;
 draw_field();sfx_flag();
}
static int iabs(int v){return v<0?-v:v;}
static void check_extra(void){
 if(!extra_given&&score>=2000){
  extra_given=1;lives++;
  set_msg(7);sfx_fanfare();
 }
}
static void die(void){
 deaths++;lives--;end_reason=1;
 sfx_boom();
 if(lives<=0){
  game_state=3;over_timer=0;set_msg(6);
  sync_score();draw_header();
 }else{
  reset_positions();msg_id=4;
  draw_field();
 }
}
static int ghost_period(int i){
 int p=8-skill_mode;
 if(i==0)p--;
 if(i==2)p++;
 if(round_no>1)p-=round_no-1>2?2:round_no-1;
 if(frightened>0)p+=3;
 if(p<4)p=4;
 return p;
}
static void eat_ghost(int i){
 int pts=200<<chain;
 if(chain<3)chain++;
 ghosts_eaten++;
 score+=(unsigned int)pts;
 sfx_fanfare();
 draw_tile(gx[i],gy[i]);
 gx[i]=gstart[i*2];gy[i]=gstart[i*2+1];
 gdir[i]=2;gdelay[i]=45;gtimer[i]=0;
 draw_ghost(i);
 check_extra();
}
/* colisao jogador x fantasma i (mesma peca ou troca) */
static int collide(int i,int opx,int opy,int ogx,int ogy){
 if(gdelay[i]>0)return 0;
 if(gx[i]==px&&gy[i]==py)return 1;
 if(gx[i]==opx&&gy[i]==opy&&ogx==px&&ogy==py)return 1;
 return 0;
}
static void move_player(void){
 int opx=px,opy=py,i,nx,ny;
 unsigned char d;
 if(pwant>=0&&!is_wall(px+ddx[pwant],py+ddy[pwant]))
  pdir=pwant;
 if(pdir<0)return;
 nx=px+ddx[pdir];ny=py+ddy[pdir];
 if(is_wall(nx,ny))return;
 draw_tile(px,py);
 px=nx;py=ny;
 d=dots[py*16+px];
 if(d){
  dots[py*16+px]=0;
  dots_left--;dots_eaten++;
  if(d==2){
   score+=50;frightened=300;chain=0;
   set_msg(2);sfx_flag();
   for(i=0;i<4;i++)draw_ghost(i);
  }else{
   score+=10;
   if((dots_eaten&3)==0)sfx_ok();
  }
  check_extra();
 }
 draw_player();
 for(i=0;i<4;i++){
  if(collide(i,opx,opy,gx[i],gy[i])){
   if(frightened>0)eat_ghost(i);
   else{die();return;}
  }
 }
 if(dots_left<=0){
  score+=500;round_no++;
  sfx_fanfare();check_extra();
  reset_dots();reset_positions();msg_id=3;
  draw_field();
  return;
 }
 sync_score();draw_header();
}
static void move_ghost(int i){
 int tx=px,ty=py,best=-1,bestv=0,d,cand[4],nc=0;
 int ogx=gx[i],ogy=gy[i],opx=px,opy=py;
 if(gdelay[i]>0){
  gdelay[i]--;
  if(gdelay[i]==0)draw_ghost(i);
  return;
 }
 if(i==1&&pdir>=0){tx=px+ddx[pdir]*3;ty=py+ddy[pdir]*3;}
 if(i==3){
  int dist=iabs(gx[i]-px)+iabs(gy[i]-py);
  if(dist<5){tx=1;ty=1;}
 }
 for(d=0;d<4;d++){
  int nx=gx[i]+ddx[d],ny=gy[i]+ddy[d];
  if(is_wall(nx,ny))continue;
  if(d==(gdir[i]^1))continue;
  cand[nc++]=d;
 }
 if(nc==0){
  d=gdir[i]^1;
  if(is_wall(gx[i]+ddx[d],gy[i]+ddy[d]))return;
  cand[nc++]=d;
 }
 if(i==3&&rnd(3)==0){
  best=cand[rnd(nc)];
 }else{
  for(d=0;d<nc;d++){
   int cd=cand[d];
   int v=iabs(gx[i]+ddx[cd]-tx)+iabs(gy[i]+ddy[cd]-ty);
   if(frightened>0)v=-v;
   v+=rnd(2);
   if(best<0||v<bestv){best=cd;bestv=v;}
  }
 }
 draw_tile(gx[i],gy[i]);
 /* redesenha quem estava na peca antiga */
 if(px==ogx&&py==ogy)draw_player();
 gdir[i]=best;
 gx[i]+=ddx[best];gy[i]+=ddy[best];
 draw_ghost(i);
 if(collide(i,opx,opy,ogx,ogy)){
  if(frightened>0)eat_ghost(i);
  else die();
 }
}
static void play_frame(int input){
 int dirs,i;
 if(paused_no)return;
 if(!control_joystick_mode){
  dirs=0;
  if(held_k)dirs|=MOVE_UP;
  if(held_s)dirs|=MOVE_DOWN;
  if(held_o)dirs|=MOVE_LEFT;
  if(held_p)dirs|=MOVE_RIGHT;
 }else
  dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);
 if(dirs&MOVE_RIGHT)pwant=0;
 else if(dirs&MOVE_LEFT)pwant=1;
 else if(dirs&MOVE_UP)pwant=2;
 else if(dirs&MOVE_DOWN)pwant=3;
 want_dir=pwant;
 if(frightened>0){
  frightened--;
  if(frightened==0){
   set_msg(1);
   for(i=0;i<4;i++)draw_ghost(i);
  }
 }
 ptimer++;
 if(ptimer>=4){
  ptimer=0;
  move_player();
  if(game_state!=2)return;
 }
 for(i=0;i<4;i++){
  gtimer[i]++;
  if(gtimer[i]>=ghost_period(i)){
   gtimer[i]=0;
   move_ghost(i);
   if(game_state!=2)return;
  }
 }
 if((frame_no&7)==0){sync_score();draw_header();}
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
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    round_no = 1; lives = 3; score = 0;
    reset_dots();
    reset_positions();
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
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9') {
                paused_no = !paused_no;
                set_msg(paused_no ? 5 : 1);
            } else
                play_frame(input);
        } else if (game_state == 3) {
            over_timer++;
            if (over_timer > 90 || ev_char == 'M'
                || ev_char == '9') {
                draw_title();
                game_state = 0;
            }
        }
        frame_wait();
    }
    return 0;
}
