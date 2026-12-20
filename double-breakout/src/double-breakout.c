/*
 * DOUBLE BREAKOUT ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era NieR:
 * Automata, mas nao ha edicao ZX81
 * confirmada nas descricoes publicas
 * consultadas (jogo de 2017 para
 * PS4/Windows etc., sem ZX81).
 * Substituto: Double Breakout (Beam
 * Software, 1981, ZX80/ZX81 1K):
 * Breakout horizontal, raquete vertical
 * a esquerda, duas paredes de tijolos a
 * direita, nove bolas, sete niveis de
 * habilidade (1 rapido, 7 lento),
 * angulos variados e efeito (spin) ao
 * rebater com a raquete em movimento.
 * Ainda nao convertido neste conjunto.
 * Recriacao original das regras
 * publicas, sem ROM, codigo ou arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 71, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho incremental,
 * Q=baixo do joystick 1, quem comeca
 * escolhe teclado/joystick. CG6 $98,
 * RG6 -DMONO $9E, SG6 -DSG6 $60 (A/S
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

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_WALL1   0
#define C_WALL2     2
#define C_BALL     2
#define C_DARK     4
#define C_BAT    1
#define C_BAT2    3
#define C_BALL2    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_WALL1   0
#define C_WALL2     1
#define C_BALL     0
#define C_DARK     1
#define C_BAT    0
#define C_BAT2    0
#define C_BALL2    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#else
/* CG6: fundo azul, parede 1 verde,
 * parede 2 vermelha, raquete amarela */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_WALL1   0
#define C_WALL2     2
#define C_BALL     1
#define C_DARK     0
#define C_BAT    1
#define C_BAT2    3
#define C_BALL2    3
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






/* ---------------- o jogo: Double Breakout -------------------
 * Coordenadas logicas 64x48 (CG6/RG6: x*2,y*4; SG6: elementos).
 * Breakout horizontal: raquete vertical a esquerda (x=5),
 * duas paredes de tijolos a direita (x=42..49 e x=54..61),
 * cada uma 4 colunas x 16 fileiras = 128 tijolos. Nove bolas
 * por partida, sete niveis de habilidade (1 = mais rapido,
 * 7 = mais lento, 4 = medio, como nas descricoes). O angulo
 * de saida depende de onde a bola bate na raquete curva e
 * rebater com a raquete em movimento poe efeito (spin).
 * Saque automatico apos breve espera (fogo/M antecipa).
 * Adaptacoes declaradas: placar (10/20 por tijolo da parede
 * 1/2; o original nao tinha placar), parede limpa vale
 * +500 e recomeca mais rapido mantendo as bolas restantes.
 * Bola em ponto fixo de 1/8 de celula, subpassos p/ nao
 * atravessar tijolo. Desenho incremental: so raquete, bola
 * e o tijolo atingido sao redesenhados por quadro. */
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
int bat_y, bat_vel, ball_x, ball_y, ball_vx, ball_vy;
int bricks_left, bricks_broken, serve_timer, phase;
static unsigned char bricks[128];
static int bx8, by8, vx8, vy8;
static int prev_fire, header_cache, msg_cache;
static int timer_no, old_bat_y, old_ball_x, old_ball_y;
int prev_fire_key;
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static void sync_score(void){if(score>hi_score)hi_score=score;level_no=skill_mode;player_x=5;player_y=bat_y;ball_x=bx8>>3;ball_y=by8>>3;ball_vx=vx8;ball_vy=vy8;dots_left=bricks_left;air_left=9-lives;*(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void box(int lx,int ly,int w,int h,unsigned char c){
#ifdef SG6
 rect_el(lx,ly,w,h,c);
#else
 rect(lx*2,ly*4,w*2,h*4,c);
#endif
}
#define FIELD_TOP 7
#define FIELD_BOT 41
#define BAT_X 5
#define BAT_H 7
static void draw_header(void){char buf[48];int code=(int)score+lives*31+bricks_left*7+round_no*101+skill_mode*13;if(code==header_cache)return;header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"P",(int)score);pair(buf," B",lives);pair(buf," T",bricks_left);pair(buf," N",skill_mode);text_at(0,buf,C_TXT);
#else
 pair(buf,"PTS ",(int)score);pair(buf," BOLAS ",lives);pair(buf," TIJOLOS ",bricks_left);small_text_at(2,buf,C_TXT);buf[0]=0;pair(buf,"NV ",skill_mode);scat(buf,"/7");pair(buf," RODADA ",round_no);scat(buf," K/S RAQUETE");small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){const char*s;if(msg_id==msg_cache)return;msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="QUEBRE AS PAREDES";else if(msg_id==2)s="BOLA PERDIDA";else if(msg_id==3)s="PAREDE 1 +10";else if(msg_id==4)s="PAREDE 2 +20";else if(msg_id==5)s="EFEITO NA BOLA!";else if(msg_id==6)s="FIM DE JOGO";else if(msg_id==7)s="PAREDES LIMPAS!";else if(msg_id==8)s="SAQUE...";else s="REBATA A BOLA";
#else
 if(msg_id==1)s="QUEBRE AS DUAS PAREDES";else if(msg_id==2)s="BOLA PERDIDA!";else if(msg_id==3)s="TIJOLO DA PAREDE 1 +10";else if(msg_id==4)s="TIJOLO DA PAREDE 2 +20";else if(msg_id==5)s="EFEITO! RAQUETE EM MOVIMENTO";else if(msg_id==6)s="FIM DE JOGO";else if(msg_id==7)s="PAREDES LIMPAS! +500";else if(msg_id==8)s="SAQUE AUTOMATICO...";else s="REBATA A BOLA";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(182,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
static int brick_index(int cx,int cy,int *wall){
 int col,row;
 row=(cy-8)/2;
 if(row<0||row>15)return -1;
 if(cx>=42&&cx<=49){col=(cx-42)/2;*wall=1;}
 else if(cx>=54&&cx<=61){col=(cx-54)/2;*wall=2;}
 else return -1;
 if(*wall==2)return 64+row*4+col;
 return row*4+col;
}
static void draw_brick(int idx){
 int wall,col,row,x,y;
 wall=(idx>=64)?2:1;
 col=idx%4;row=(idx%64)/4;
 x=(wall==2)?54+col*2:42+col*2;
 y=8+row*2;
 if(bricks[idx])
  box(x,y,2,1,(wall==1)?C_WALL1:((row&1)?C_WALL2:C_ACC));
 else
  box(x,y,2,2,C_BG);
}
static void draw_borders(void){
 box(2,FIELD_TOP-1,60,1,C_BORDER);
 box(2,FIELD_BOT+1,60,1,C_BORDER);
 box(62,FIELD_TOP-1,1,FIELD_BOT-FIELD_TOP+3,C_BORDER);
 box(2,FIELD_TOP-1,1,2,C_BORDER);
 box(2,FIELD_BOT,1,2,C_BORDER);
}
static void draw_bat_at(int y){
 box(BAT_X,y,2,BAT_H,C_BAT);
 box(BAT_X,y,2,1,C_BAT2);
 box(BAT_X,y+BAT_H-1,2,1,C_BAT2);
 box(BAT_X+1,y+3,1,1,C_BAT2);
}
static void draw_ball_at(int x,int y){
 box(x,y,2,1,C_BALL);
}
static void draw_field(void){
 int i;
 clear_screen();header_cache=-30000;msg_cache=-1;
 sync_score();draw_header();
 draw_borders();
 for(i=0;i<128;i++)draw_brick(i);
 old_bat_y=bat_y;draw_bat_at(bat_y);
 old_ball_x=bx8>>3;old_ball_y=by8>>3;
 draw_ball_at(old_ball_x,old_ball_y);
 draw_msg();
}
static void draw_scene(void){
 int r,c;
 box(8,9,2,7,C_BAT);box(8,9,2,1,C_BAT2);box(8,15,2,1,C_BAT2);
 box(18,12,2,1,C_BALL);box(24,10,2,1,C_BALL);
 for(r=0;r<4;r++)for(c=0;c<2;c++){
  box(38+c*2,8+r*2,2,1,C_WALL1);
  box(48+c*2,8+r*2,2,1,(r&1)?C_WALL2:C_ACC);
 }
 box(6,17,52,1,C_BORDER);
}
static void draw_title(void){static const char*const ls[7]={"DOUBLE","BREAKOUT","ZX81","DUAS PAREDES","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();
 panel_lines(ls,7,4);
 buf[0]=0;pair(buf,"NIVEL ",skill_mode);scat(buf,"/7");if(hi_score>0)pair(buf," REC ",(int)hi_score);
 panel_line(11,buf,C_ACC);
}
static void draw_help(void){static const char*const ls[12]={"AJUDA","RAQUETE A ESQUERDA","QUEBRE 2 PAREDES","9 BOLAS POR JOGO","7 NIVEIS: 1 RAPIDO","7 LENTO 4 MEDIO","REBATA EM MOVIMENTO","P/ EFEITO NA BOLA","K SOBE S DESCE","M FOGO: SAQUE","T TITULO","BOA SORTE!"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[36];clear_screen();draw_scene();
 panel_line(5,"FIM DE JOGO",C_ACC);
 buf[0]=0;pair(buf,"TIJOLOS ",bricks_broken);pair(buf," REBAT ",boosts);panel_line(7,buf,C_TXT);
 buf[0]=0;pair(buf,"RODADA ",round_no);pair(buf," NIVEL ",skill_mode);panel_line(8,buf,C_TXT);
 buf[0]=0;pair(buf,"TOTAL ",(int)score);panel_line(9,buf,C_ACC);
 panel_line(11,"M TITULO",C_TXT);}
static int ball_speed(void){
 /* nivel 1: 10/8 cel/quadro ... nivel 7: 4/8; rodada acelera */
 int s=11-skill_mode+(round_no-1);
 if(s>12)s=12;
 if(s<4)s=4;
 return s;
}
static void serve(void){
 phase=1;serve_timer=36;
 bat_y=21;bat_vel=0;
 bx8=(BAT_X+3)<<3;by8=(bat_y+3)<<3;
 vx8=ball_speed();
 vy8=(rnd(3)-1)*2;
 prev_fire=1;prev_fire_key=1;
 sync_score();
}
static void setup_walls(void){
 int i;
 for(i=0;i<128;i++)bricks[i]=1;
 bricks_left=128;
}
static void setup_game(void){
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 score=0;lives=9;round_no=1;bricks_broken=0;deaths=0;
 boosts=0;frightened=0;dist_no=0;end_reason=0;msg_id=1;
 setup_walls();
 game_state=2;
 serve();
 draw_field();sfx_flag();
}
static void game_over(void){
 end_reason=1;game_state=5;sync_score();
 set_msg(6);draw_game_over();sfx_fanfare();
}
static void lose_ball(void){
 deaths++;lives--;sync_score();
 header_cache=-30000;draw_header();
 sfx_boom();
 if(lives<=0){set_msg(6);phase=3;timer_no=35;return;}
 set_msg(2);phase=2;timer_no=30;
}
static void round_clear(void){
 score+=500;round_no++;sync_score();
 set_msg(7);sfx_fanfare();
 setup_walls();
 serve();
 draw_field();
}
/* um subpasso da bola; devolve 0 se a bola se perdeu */
static int ball_substep(void){
 int cx,cy,wall,idx,off;
 bx8+=vx8>0?2:-2;
 by8+=vy8/2;
 cx=bx8>>3;cy=by8>>3;
 if(cy<FIELD_TOP){by8=FIELD_TOP<<3;if(vy8<0)vy8=-vy8;sfx_ok();}
 if(cy>FIELD_BOT){by8=FIELD_BOT<<3;if(vy8>0)vy8=-vy8;sfx_ok();}
 cy=by8>>3;
 if(vx8<0&&cx<=BAT_X+2&&cx>=BAT_X-1&&
    cy>=bat_y-1&&cy<=bat_y+BAT_H){
  /* raquete curva: o ponto de contato define o angulo */
  off=cy-(bat_y+3);
  bx8=(BAT_X+3)<<3;
  vx8=ball_speed();
  vy8=off*2;
  if(bat_vel!=0){          /* efeito: raquete em movimento */
   vy8+=bat_vel*2;
   set_msg(5);
  }
  if(vy8>6)vy8=6;
  if(vy8<-6)vy8=-6;
  boosts++;dist_no++;
  sfx_flag();
  return 1;
 }
 if(cx<3){lose_ball();return 0;}
 if(cx>=61&&vx8>0){bx8=60<<3;vx8=-ball_speed();sfx_ok();return 1;}
 idx=brick_index(cx,cy,&wall);
 if(idx<0)idx=brick_index(cx+1,cy,&wall);
 if(idx>=0&&bricks[idx]){
  bricks[idx]=0;bricks_left--;bricks_broken++;
  score+=(wall==2)?20:10;
  ghosts_eaten=bricks_broken;
  draw_brick(idx);
  set_msg(wall==2?4:3);
  header_cache=-30000;draw_header();
  vx8=(vx8>0)?-ball_speed():ball_speed();
  bx8+=vx8>0?4:-4;
  sfx_ok();
  sync_score();
  if(bricks_left<=0)round_clear();
 }
 return 1;
}
static void play_frame(int input){
 int dirs,fire=0,steps,i,new_y;
 if(phase==2||phase==3){
  if(timer_no>0){timer_no--;return;}
  if(phase==3){game_over();return;}
  serve();set_msg(8);draw_field();return;
 }
 if(!control_joystick_mode){
  dirs=0;
  if(held_k)dirs|=MOVE_UP;
  if(held_s)dirs|=MOVE_DOWN;
  fire=input_fire_key;
 }else{
  dirs=input&(MOVE_UP|MOVE_DOWN);
  fire=(input&MOVE_FIRE)!=0;
 }
 bat_vel=0;
 new_y=bat_y;
 if(dirs&MOVE_UP)new_y--;
 if(dirs&MOVE_DOWN)new_y++;
 if(new_y<FIELD_TOP)new_y=FIELD_TOP;
 if(new_y>FIELD_BOT-BAT_H+1)new_y=FIELD_BOT-BAT_H+1;
 if(new_y!=bat_y){bat_vel=(new_y>bat_y)?1:-1;bat_y=new_y;}
 want_dir=dirs;
 if(phase==1){
  /* saque: bola acompanha a raquete, sai sozinha ou no fogo */
  bx8=(BAT_X+3)<<3;by8=(bat_y+3)<<3;
  if(serve_timer>0)serve_timer--;
  if(serve_timer<=0||(fire&&!prev_fire)){
   phase=0;
   vy8=bat_vel*3;
   if(vy8==0)vy8=(rnd(2)?2:-2);
   set_msg(1);
  }
 }else{
  steps=ball_speed()/2+1;
  for(i=0;i<steps;i++){
   if(!ball_substep())break;
   if(phase!=0)break;
  }
 }
 prev_fire=fire;
 /* desenho incremental */
 if(old_bat_y!=bat_y)box(BAT_X,old_bat_y,2,BAT_H,C_BG);
 box(old_ball_x,old_ball_y,2,1,C_BG);
 draw_borders();
 old_bat_y=bat_y;draw_bat_at(bat_y);
 old_ball_x=bx8>>3;old_ball_y=by8>>3;
 draw_ball_at(old_ball_x,old_ball_y);
 if((frame_no&7)==0){header_cache=-30000;draw_header();}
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
    skill_mode = 4;
    rng_state = 24680;
    lives = 9;
    bricks_left = 128;
    bat_y = 21;
    bx8 = (BAT_X + 3) << 3;
    by8 = (bat_y + 3) << 3;
    setup_walls();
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
                if (skill_mode > 7) skill_mode = 1;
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
