/*
 * LIFE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Celeste,
 * mas nao se confirmou edicao ZX81 nas
 * descricoes publicas consultadas (Celeste
 * e o platformer da serie iniciada no
 * Pico-8, 2018; no Spectrum ha Marie
 * Celeste, outro jogo). Substituto:
 * Life (Conway, 1970), edicao ZX81
 * confirmada na Cassette 4 de Michael
 * Orwin (16K, codigo de maquina, "versao
 * ZX81 do jogo bem conhecido"), ainda nao
 * convertido neste conjunto (so fastlife).
 * Regras publicas B3/S23: celula morta
 * com exatamente 3 vizinhos nasce; viva
 * com 2 ou 3 sobrevive; nos outros casos
 * morre. Grade toroidal 56x32, editor com
 * cursor, toque curto liga/desliga celula,
 * segurar fogo/M roda/pausa, G roda, V
 * passo, C limpa, R sopa aleatoria, N
 * padrao, A velocidade. Recriacao
 * original, sem ROM/codigo/arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 72, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho incremental
 * (so celulas que mudam e o cursor),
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






/* ---------------- o jogo: Life (B3/S23) -------------------
 * Grade toroidal 56x32 em coordenadas logicas 64x48
 * (CG6/RG6: x*2,y*4; SG6: elementos). Celula: 0 morta,
 * 1 viva antiga, 2 recem-nascida (cor de destaque).
 * Editor com cursor: toque curto de fogo/M liga/desliga
 * a celula; segurar fogo/M (ou G) roda/pausa; V avanca
 * uma geracao na pausa; C limpa; R sopa aleatoria;
 * N gira 4 padroes (glider+blinker+bloco, R-pentomino,
 * acorn, canhao de gliders); A gira a velocidade 1-4.
 * Desenho incremental: numa geracao so as celulas que
 * mudaram sao redesenhadas, mais o cursor piscante. */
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
int gen_no, pop_no, births_no, deaths_no, running;
int bricks_left, bricks_broken;
int cursor_x, cursor_y, preset_no;
static unsigned char cur_g[56 * 32];
static unsigned char nxt_g[56 * 32];
static int header_cache, msg_cache;
static int prev_dirs, repeat_no, fire_hold, fire_long;
static int fire_armed, blink_on, blink_no;
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static void sync_score(void){score=(unsigned int)pop_no;if(score>hi_score)hi_score=score;level_no=skill_mode;round_no=preset_no+1;player_x=cursor_x;player_y=cursor_y;dots_left=pop_no;dots_eaten=gen_no;bricks_left=pop_no;bricks_broken=births_no;deaths=deaths_no;boosts=births_no;lives=running;*(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void box(int lx,int ly,int w,int h,unsigned char c){
#ifdef SG6
 rect_el(lx,ly,w,h,c);
#else
 rect(lx*2,ly*4,w*2,h*4,c);
#endif
}
#define GW 56
#define GH 32
#define FX 4
#define FY 8
static int cell_at(int x,int y){return cur_g[y*GW+x];}
static unsigned char cell_color(int v){
 if(v==2)return C_TXT;
 if(v==1)return C_ACC;
 return C_BG;
}
static void draw_cell(int x,int y){
 box(FX+x,FY+y,1,1,cell_color(cell_at(x,y)));
}
static void draw_cursor(void){
 unsigned char c;
#ifdef MONO
 c=cell_at(cursor_x,cursor_y)?1:0;
#else
 c=C_TXT;
#endif
 if(blink_on)box(FX+cursor_x,FY+cursor_y,1,1,c);
 else draw_cell(cursor_x,cursor_y);
}
static void draw_header(void){char buf[48];int code=gen_no*131+pop_no*17+skill_mode*7+running*3+preset_no;if(code==header_cache)return;header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"G",gen_no);pair(buf," P",pop_no);pair(buf," V",skill_mode);scat(buf,running?" RODA":" PAUSA");text_at(1,buf,C_TXT);
#else
 pair(buf,"GER ",gen_no);pair(buf," POP ",pop_no);pair(buf," VEL ",skill_mode);scat(buf,running?" RODANDO":" PAUSA");small_text_at(2,buf,C_TXT);buf[0]=0;pair(buf,"PADRAO ",preset_no+1);scat(buf,"/4 G RODA V PASSO");small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){const char*s;if(msg_id==msg_cache)return;msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="G RODA M CELULA";else if(msg_id==2)s="RODANDO B3/S23";else if(msg_id==3)s="CELULA LIGADA";else if(msg_id==4)s="CELULA APAGADA";else if(msg_id==5)s="GRADE LIMPA";else if(msg_id==6)s="SOPA ALEATORIA";else if(msg_id==7)s="NOVO PADRAO";else if(msg_id==8)s="VELOCIDADE";else s="PAUSA: EDITE";
#else
 if(msg_id==1)s="PAUSA: EDITE E G P/ RODAR";else if(msg_id==2)s="RODANDO: B3/S23";else if(msg_id==3)s="CELULA LIGADA";else if(msg_id==4)s="CELULA APAGADA";else if(msg_id==5)s="GRADE LIMPA: DESENHE!";else if(msg_id==6)s="SOPA ALEATORIA";else if(msg_id==7)s="NOVO PADRAO (N GIRA)";else if(msg_id==8)s="VELOCIDADE (A GIRA)";else s="PAUSA: EDITE";
#endif
#ifdef SG6
 text_at(43,s,C_ACC);
#else
 small_text_at(182,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
static void draw_borders(void){
 box(FX-1,FY-1,GW+2,1,C_BORDER);
 box(FX-1,FY+GH,GW+2,1,C_BORDER);
 box(FX-1,FY-1,1,GH+2,C_BORDER);
 box(FX+GW,FY-1,1,GH+2,C_BORDER);
}
static void draw_field(void){
 int x,y;
 clear_screen();header_cache=-30000;msg_cache=-1;
 sync_score();draw_header();
 draw_borders();
 {unsigned char *p=cur_g;
  for(y=0;y<GH;y++)for(x=0;x<GW;x++,p++)
   if(*p)box(FX+x,FY+y,1,1,cell_color(*p));}
 blink_on=1;draw_cursor();
 draw_msg();
}
static void put_cell(int x,int y){
 if(x<0||x>=GW||y<0||y>=GH)return;
 if(!cur_g[y*GW+x])pop_no++;
 cur_g[y*GW+x]=1;
}
static void load_preset(int p){
 int i;
 static const signed char glider[10]={1,0,2,1,0,2,1,2,2,2};
 static const signed char rpent[10]={1,0,2,0,0,1,1,1,1,2};
 static const signed char acorn[14]={1,0,3,1,0,2,1,2,4,2,5,2,6,2};
 static const signed char gun[72]={
  24,0, 22,1,24,1, 12,2,13,2,20,2,21,2,34,2,35,2,
  11,3,15,3,20,3,21,3,34,3,35,3,
  0,4,1,4,10,4,16,4,20,4,21,4,
  0,5,1,5,10,5,14,5,16,5,17,5,22,5,24,5,
  10,6,16,6,24,6, 11,7,15,7, 12,8,13,8};
 memset(cur_g,0,sizeof(cur_g));
 pop_no=0;gen_no=0;births_no=0;deaths_no=0;running=0;
 preset_no=p;
 if(p==0){
  for(i=0;i<5;i++)put_cell(8+glider[i*2],5+glider[i*2+1]);
  put_cell(25,10);put_cell(26,10);put_cell(27,10);
  put_cell(42,22);put_cell(43,22);put_cell(42,23);put_cell(43,23);
  /* nave leve (LWSS) */
  put_cell(39,14);put_cell(42,14);put_cell(38,15);
  put_cell(38,16);put_cell(42,16);put_cell(38,17);
  put_cell(39,17);put_cell(40,17);put_cell(41,17);
 }else if(p==1){
  for(i=0;i<5;i++)put_cell(27+rpent[i*2],14+rpent[i*2+1]);
 }else if(p==2){
  for(i=0;i<7;i++)put_cell(24+acorn[i*2],14+acorn[i*2+1]);
 }else{
  for(i=0;i<36;i++)put_cell(8+gun[i*2],10+gun[i*2+1]);
 }
 sync_score();
}
static void draw_scene(void){
#ifdef SG6
 box(28,1,3,1,C_TXT);box(32,2,3,1,C_ACC);
 box(24,3,3,1,C_ACC);box(28,3,3,1,C_TXT);box(32,3,3,1,C_ACC);
 box(10,2,3,1,C_ACC);box(14,2,3,1,C_ACC);box(18,2,3,1,C_ACC);
 box(46,2,2,1,C_TXT);box(49,2,2,1,C_TXT);
 box(46,3,2,1,C_TXT);box(49,3,2,1,C_TXT);
#else
 /* glider grande no titulo */
 box(28,8,3,2,C_TXT);box(32,10,3,2,C_ACC);
 box(24,12,3,2,C_ACC);box(28,12,3,2,C_TXT);box(32,12,3,2,C_ACC);
 box(10,10,3,2,C_ACC);box(14,10,3,2,C_ACC);box(18,10,3,2,C_ACC);
 box(46,10,2,2,C_TXT);box(49,10,2,2,C_TXT);
 box(46,13,2,2,C_TXT);box(49,13,2,2,C_TXT);
#endif
}
static void draw_title(void){static const char*const ls[7]={"LIFE","ZX81","B3 S23","A VELOCIDADE","H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();
 panel_lines(ls,7,4);
 buf[0]=0;pair(buf,"VEL ",skill_mode);scat(buf,"/4");
 panel_line(11,buf,C_ACC);
}
static void draw_help(void){static const char*const ls[12]={"AJUDA","MORTA C 3 VIZINHOS","NASCE","VIVA C 2 OU 3","SOBREVIVE","OUTROS CASOS MORRE","TOQUE M: CELULA","SEGURE: RODA PAUSA","G RODA V PASSO","C LIMPA R SOPA","N PADRAO A VEL","T TITULO"};clear_screen();panel_lines(ls,12,0);}
static void setup_game(void){
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 cursor_x=28;cursor_y=18;msg_id=1;end_reason=0;
 load_preset(0);
 game_state=2;prev_dirs=0;repeat_no=0;
 fire_hold=0;fire_long=0;fire_armed=0;blink_no=0;
 draw_field();sfx_flag();
}
static unsigned char sg_x, sg_y;
static signed char sg_dx, sg_dy;
static unsigned char *sg_p, *sg_q;
static void step_gen(void){
 int pop2=0;
 /* conta vizinhos por contribuicao das celulas vivas;
  * ponteiros e variaveis estaticas/uchar: locais int na
  * pilha do sccz80 custam caro por celula */
 memset(nxt_g,0,sizeof(nxt_g));
 sg_p=cur_g;
 for(sg_y=0;sg_y<GH;sg_y++){
  for(sg_x=0;sg_x<GW;sg_x++,sg_p++){
   if(!*sg_p)continue;
   for(sg_dy=-1;sg_dy<=1;sg_dy++){
    int yy=sg_y+sg_dy;
    if(yy<0)yy+=GH;
    if(yy>=GH)yy-=GH;
    for(sg_dx=-1;sg_dx<=1;sg_dx++){
     int xx=sg_x+sg_dx;
     if(sg_dx==0&&sg_dy==0)continue;
     if(xx<0)xx+=GW;
     if(xx>=GW)xx-=GW;
     nxt_g[yy*GW+xx]++;
    }
   }
  }
 }
 sg_p=cur_g;sg_q=nxt_g;
 for(sg_y=0;sg_y<GH;sg_y++){
  for(sg_x=0;sg_x<GW;sg_x++,sg_p++,sg_q++){
   unsigned char n=*sg_q;
   unsigned char v=*sg_p;
   unsigned char nv=0;
   if(v){
    if(n==2||n==3)nv=1;
   }else{
    if(n==3)nv=2;
   }
   *sg_q=nv;
   if(nv)pop2++;
   if(nv&&!v)births_no++;
   if(v&&!nv)deaths_no++;
   if(v!=nv){
    if(sg_x==cursor_x&&sg_y==cursor_y&&blink_on)continue;
    box(FX+sg_x,FY+sg_y,1,1,cell_color(nv));
   }
  }
 }
 gen_no++;pop_no=pop2;
 memcpy(cur_g,nxt_g,sizeof(cur_g));
 sync_score();
 if((gen_no&3)==0)draw_header();
}
static void toggle_cell(void){
 int idx=cursor_y*GW+cursor_x;
 if(cur_g[idx]){cur_g[idx]=0;pop_no--;set_msg(4);sfx_bad();}
 else{cur_g[idx]=2;pop_no++;set_msg(3);sfx_ok();}
 blink_on=1;draw_cursor();
 sync_score();draw_header();
}
static void toggle_running(void){
 running=running?0:1;
 set_msg(running?2:1);
 if(running)sfx_flag();else sfx_ok();
 sync_score();draw_header();
}
static void play_frame(int input){
 int dirs,fire=0,period;
 static const int periods[4]={12,6,3,1};
 if(ev_char=='G'){toggle_running();}
 else if(ev_char=='V'){if(!running){step_gen();sfx_ok();}}
 else if(ev_char=='C'){
  memset(cur_g,0,sizeof(cur_g));
  pop_no=0;gen_no=0;running=0;set_msg(5);
  draw_field();sfx_bad();
 }
 else if(ev_char=='R'){
  int x,y;
  memset(cur_g,0,sizeof(cur_g));pop_no=0;gen_no=0;
  for(y=5;y<27;y++)for(x=7;x<49;x++)
   if(rnd(4)==0)put_cell(x,y);
  set_msg(6);draw_field();sfx_flag();
 }
 else if(ev_char=='N'){
  load_preset((preset_no+1)&3);
  set_msg(7);draw_field();sfx_flag();
 }
 else if(ev_char=='A'){
  skill_mode++;
  if(skill_mode>4)skill_mode=1;
  set_msg(8);sync_score();draw_header();sfx_ok();
 }
 if(!control_joystick_mode){
  dirs=0;
  if(held_k)dirs|=MOVE_UP;
  if(held_s)dirs|=MOVE_DOWN;
  if(held_o)dirs|=MOVE_LEFT;
  if(held_p)dirs|=MOVE_RIGHT;
  fire=input_fire_key;
 }else{
  dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);
  fire=(input&MOVE_FIRE)!=0;
 }
 want_dir=dirs;
 if(dirs&&(dirs!=prev_dirs||repeat_no<=0)){
  draw_cell(cursor_x,cursor_y);
  if(dirs&MOVE_UP)cursor_y--;
  if(dirs&MOVE_DOWN)cursor_y++;
  if(dirs&MOVE_LEFT)cursor_x--;
  if(dirs&MOVE_RIGHT)cursor_x++;
  if(cursor_x<0)cursor_x=GW-1;
  if(cursor_x>=GW)cursor_x=0;
  if(cursor_y<0)cursor_y=GH-1;
  if(cursor_y>=GH)cursor_y=0;
  blink_on=1;blink_no=0;draw_cursor();
  repeat_no=4;
 }else if(dirs){
  repeat_no--;
 }
 prev_dirs=dirs;
 /* toque curto: celula; segurar: roda/pausa */
 if(!fire){
  if(fire_armed&&fire_hold>0&&!fire_long)toggle_cell();
  fire_hold=0;fire_long=0;fire_armed=1;
 }else if(fire_armed){
  fire_hold++;
  if(fire_hold>=14&&!fire_long){
   fire_long=1;toggle_running();
  }
 }
 period=periods[skill_mode-1];
 if(running&&(frame_no%period)==0)step_gen();
 blink_no++;
 if(blink_no>=10){blink_no=0;blink_on=blink_on?0:1;draw_cursor();}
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
    skill_mode = 2;
    rng_state = 24680;
    cursor_x = 28;
    cursor_y = 18;
    load_preset(0);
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
                if (skill_mode > 4) skill_mode = 1;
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
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
