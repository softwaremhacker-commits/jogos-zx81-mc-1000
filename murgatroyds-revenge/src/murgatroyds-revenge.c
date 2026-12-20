/*
 * MURGATROYDS REVENGE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Animal
 * Crossing: New Horizons, mas nao ha edicao
 * ZX81: e um jogo Nintendo de 2020 para
 * Switch (a serie comecou em 2001, tambem
 * sem ZX81). Substituto: Murgatroyds
 * Revenge, da Collins Computing (1982),
 * confirmado para o ZX81/TS1000 16K e ainda
 * nao convertido neste conjunto. Descricao
 * publica sobrevivente: os Murgatroyds
 * atacam e o jogador se defende com minas,
 * supercola, iscas e mais. As regras
 * detalhadas nao constam das descricoes
 * publicas consultadas; a mecanica abaixo
 * recria esse nucleo (defesa da base em
 * ondas, tres ferramentas) de forma
 * original, sem ROM, codigo ou arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 76, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear a
 * da ROM, matriz AY reg7 reescrito a cada
 * varredura, desenho incremental, Q=baixo
 * do joystick 1, quem comeca escolhe
 * teclado/joystick. CG6 $98, RG6 -DMONO
 * $9E, SG6 -DSG6 $60 (A/S global, placar
 * em letras de bloco, EMU1000 nao
 * renderiza SG6). BSS<$4000.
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
        for (r = 0; r < 3; r++) {
            unsigned char bits;
            bits = g[r * 2];
            if (r < 2)
                bits |= g[r * 2 + 1];
            for (col = 0; col < 3; col++)
                if (bits & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        }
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
int fire_held;
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB};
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
    fire_held = input_fire_joy;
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
        if (scan_line(0xDF) & 0x02) {
            input_fire_key = 1;           /* M */
            fire_held = 1;
        }
        if (scan_line(0xEF) & 0x08)
            fire_held = 1;                /* espaco */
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






/* ---------------- o jogo: Murgatroyds Revenge ----------
 * Os Murgatroyds descem em ondas rumo a base
 * (fileira de baixo, 5 de integridade). O
 * jogador move a mira pelo campo e poe a
 * ferramenta escolhida na casa da mira:
 * MINA explode quem pisa (e vizinhos), +100
 * por inimigo; SUPERCola prende quem pisa
 * por alguns segundos, +25; ISCA atrai os
 * Murgatroyds proximos e os atordoa ao ser
 * alcancada, +40. Estoque limitado por onda.
 * Z (ou cima+fogo) troca a ferramenta; o
 * fogo poe a ferramenta. Limpar a onda da
 * bonus, repoe estoque e repara 1 da base.
 * Ondas seguintes: mais inimigos, mais
 * rapidos, velozes (onda 2+) e brutos de
 * 2 HP (onda 3+; a mina tira 1 HP do bruto
 * e mata os demais). Placar limitado a 9999.
 * A mira e um cursor de defesa: nao colide. */
#if defined(SG6)
#define COL_FIELD 4
#define COL_ALT   2
#define COL_ENEMY 3
#define COL_FAST  1
#define COL_BRUTE 2
#define COL_EYE   1
#define COL_DARK  4
#define COL_CURSOR 1
#define COL_MINE  1
#define COL_GLUE  2
#define COL_DECOY 1
#define COL_BASE  2
#define COL_ROOF  3
#elif defined(MONO)
#define COL_FIELD 1
#define COL_ALT   1
#define COL_ENEMY 0
#define COL_FAST  0
#define COL_BRUTE 0
#define COL_EYE   1
#define COL_DARK  1
#define COL_CURSOR 0
#define COL_MINE  0
#define COL_GLUE  0
#define COL_DECOY 0
#define COL_BASE  0
#define COL_ROOF  0
#else
#define COL_FIELD 0
#define COL_ALT   0
#define COL_ENEMY 3
#define COL_FAST  1
#define COL_BRUTE 2
#define COL_EYE   1
#define COL_DARK  0
#define COL_CURSOR 1
#define COL_MINE  1
#define COL_GLUE  2
#define COL_DECOY 1
#define COL_BASE  2
#define COL_ROOF  3
#endif

#define COLS 16
#define ROWS 12
#define MAXE 6
#define TOOL_MINE 0
#define TOOL_GLUE 1
#define TOOL_DECOY 2

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int enemy_x[MAXE], enemy_y[MAXE];
int stuck_no, decoy_no, base_hits;
static unsigned char field[ROWS][COLS];
static int enemy_hp[MAXE], enemy_type[MAXE];
static int enemy_stuck[MAXE];
int enemy_on[MAXE];
static int enemy_cnt[MAXE];
static int stock[3];
static int tool_sel, prev_fire, cursor_tick;
static int to_spawn, spawn_tick, wave_total;
static int header_cache, msg_cache, seed_no;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static void add_score(int v)
{
    score += (unsigned int)v;
    if (score > 9999U)
        score = 9999U;
}

/* caixa na casa (cx,cy): CG6/RG6 casa 8x13 a
 * partir de y=20; SG6 casa 4x3 elementos a
 * partir de ey=8 */
static void cell_box(int cx, int cy, int ox, int oy,
                     int w, int h, unsigned char c)
{
#ifdef SG6
    int ew, eh, eoy;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h * 3 / 13;
    if (eh < 1) eh = 1;
    eoy = oy * 3 / 13;
    rect_el(cx * 4 + (ox >> 1), 8 + cy * 3 + eoy,
            ew, eh, c);
#else
    rect(cx * 8 + ox, 20 + cy * 13 + oy, w, h, c);
#endif
}

static int enemy_at(int cx, int cy)
{
    int i;
    for (i = 0; i < MAXE; i++)
        if (enemy_on[i] && enemy_x[i] == cx &&
            enemy_y[i] == cy)
            return i;
    return -1;
}

static void draw_tool(int cx, int cy)
{
    unsigned char t;
    t = field[cy][cx];
    if (t == 1) {              /* mina */
        cell_box(cx, cy, 2, 5, 4, 4, COL_MINE);
        cell_box(cx, cy, 3, 3, 2, 2, COL_ENEMY);
        cell_box(cx, cy, 3, 9, 2, 2, COL_ENEMY);
    } else if (t == 2) {       /* supercola */
        cell_box(cx, cy, 1, 7, 6, 4, COL_GLUE);
        cell_box(cx, cy, 2, 5, 2, 2, COL_GLUE);
        cell_box(cx, cy, 5, 4, 2, 2, COL_EYE);
    } else if (t == 3) {       /* isca */
        cell_box(cx, cy, 3, 2, 2, 8, COL_DECOY);
        cell_box(cx, cy, 1, 2, 6, 3, COL_ENEMY);
        cell_box(cx, cy, 2, 10, 4, 2, COL_DECOY);
    }
}

static void draw_cell_base(int cx, int cy)
{
    if (cy == ROWS - 1) {      /* base */
        cell_box(cx, cy, 0, 4, 8, 9, COL_BASE);
        cell_box(cx, cy, 0, 2, 8, 3, COL_ROOF);
        if (cx < lives * 3)
            cell_box(cx, cy, 3, 7, 2, 3, COL_EYE);
        return;
    }
    cell_box(cx, cy, 0, 0, 8, 13, COL_FIELD);
    if (((cx + cy) & 1) == 0)
        cell_box(cx, cy, 3, 6, 2, 2, COL_ALT);
    draw_tool(cx, cy);
}

static void draw_enemy(int i)
{
    int cx, cy;
    unsigned char body;
    cx = enemy_x[i];
    cy = enemy_y[i];
    body = enemy_type[i] == 2 ? COL_BRUTE :
           enemy_type[i] == 1 ? COL_FAST : COL_ENEMY;
    if (enemy_type[i] == 2) {  /* bruto: grandao */
        cell_box(cx, cy, 0, 2, 8, 9, body);
        cell_box(cx, cy, 1, 0, 6, 3, body);
    } else if (enemy_type[i] == 1) {
        cell_box(cx, cy, 2, 1, 4, 9, body);
        cell_box(cx, cy, 1, 4, 6, 3, body);
    } else {
        cell_box(cx, cy, 1, 2, 6, 8, body);
        cell_box(cx, cy, 2, 0, 4, 3, body);
        cell_box(cx, cy, 0, 5, 2, 4, body);
        cell_box(cx, cy, 6, 5, 2, 4, body);
    }
    cell_box(cx, cy, 2, 4, 1, 2, COL_EYE);
    cell_box(cx, cy, 5, 4, 1, 2, COL_EYE);
    cell_box(cx, cy, 3, 8, 2, 1, COL_DARK);
    if (enemy_stuck[i] > 0)
        cell_box(cx, cy, 1, 10, 6, 3, COL_GLUE);
    if (enemy_hp[i] > 1)
        cell_box(cx, cy, 3, 1, 2, 2, COL_EYE);
}

static void draw_cursor(void)
{
    int cx, cy;
    cx = player_x;
    cy = player_y;
    cell_box(cx, cy, 0, 0, 3, 2, COL_CURSOR);
    cell_box(cx, cy, 5, 0, 3, 2, COL_CURSOR);
    cell_box(cx, cy, 0, 11, 3, 2, COL_CURSOR);
    cell_box(cx, cy, 5, 11, 3, 2, COL_CURSOR);
}

static void redraw_cell(int cx, int cy)
{
    int i;
    draw_cell_base(cx, cy);
    i = enemy_at(cx, cy);
    if (i >= 0)
        draw_enemy(i);
    if (cx == player_x && cy == player_y)
        draw_cursor();
}

static void sync_score(void)
{
    int i, alive;
    if (score > hi_score)
        hi_score = score;
    round_no = level_no;
    alive = 0;
    for (i = 0; i < MAXE; i++)
        if (enemy_on[i])
            alive++;
    time_left = to_spawn + alive;
    target_x = tool_sel;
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

static const char *tool_name(int t)
{
    if (t == TOOL_MINE) return "MINA";
    if (t == TOOL_GLUE) return "COLA";
    return "ISCA";
}

static void draw_header(void)
{
    char buf[48];
    int code;
    code = (int)score * 3 + lives * 101 + level_no * 7 +
           tool_sel * 1009 + stock[0] * 13 +
           stock[1] * 17 + stock[2] * 19 +
           (int)hi_score * 11 + time_left * 23;
    if (code == header_cache)
        return;
    header_cache = code;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " ONDA ", level_no);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "BASE", lives);
    scat(buf, " ");
    scat(buf, tool_name(tool_sel));
    pair(buf, " ", stock[tool_sel]);
    text_at(4, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "BASE ", lives);
    pair(buf, " ONDA ", level_no);
    scat(buf, " ");
    scat(buf, tool_name(tool_sel));
    pair(buf, " ", stock[tool_sel]);
    pair(buf, " RESTAM ", time_left);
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
    if (msg_id == 2) s = "BOOM! +100";
    else if (msg_id == 3) s = "COLOU! +25";
    else if (msg_id == 4) s = "ISCA FUNCIONOU!";
    else if (msg_id == 5) s = "BASE ATINGIDA!";
    else if (msg_id == 6) s = "ONDA LIMPA!";
    else if (msg_id == 7) s = "SEM ESTOQUE!";
    else s = "DEFENDA A BASE!";
#else
    if (msg_id == 2) s = "BOOM! MINA PEGOU +100";
    else if (msg_id == 3) s = "SUPERCOLA PRENDEU +25";
    else if (msg_id == 4) s = "ISCA ATRAIU O BICHO +40";
    else if (msg_id == 5) s = "UM MURGATROYD BATEU NA BASE!";
    else if (msg_id == 6) s = "ONDA LIMPA! BONUS E REPARO!";
    else if (msg_id == 7) s = "SEM ESTOQUE DESSA ARMA!";
    else s = "DEFENDA A BASE!";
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
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            redraw_cell(x, y);
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 2, COL_BASE);
    rect_el(8, 4, 12, 6, COL_ENEMY);
    rect_el(11, 6, 2, 2, COL_EYE);
    rect_el(15, 6, 2, 2, COL_EYE);
    rect_el(28, 7, 8, 3, COL_MINE);
    rect_el(31, 5, 2, 2, COL_ENEMY);
    rect_el(44, 8, 12, 2, COL_GLUE);
    rect_el(0, 10, 64, 1, COL_ROOF);
    for (i = 0; i < 8; i++)
        rect_el(4 + i * 8, 11, 3, 1, COL_EYE);
#else
    rect(0, 0, 128, 10, COL_BASE);
    rect(16, 28, 28, 24, COL_ENEMY);
    rect(22, 20, 16, 10, COL_ENEMY);
    rect(22, 36, 5, 7, COL_EYE);
    rect(34, 36, 5, 7, COL_EYE);
    rect(58, 44, 16, 10, COL_MINE);
    rect(63, 38, 6, 6, COL_ENEMY);
    rect(88, 50, 26, 8, COL_GLUE);
    rect(94, 42, 8, 8, COL_GLUE);
    rect(0, 62, 128, 6, COL_ROOF);
    for (i = 0; i < 8; i++)
        rect(8 + i * 16, 66, 6, 4, COL_EYE);
#endif
}

static void draw_title(void)
{
    static const char *const ls[7] = {"MURGATROYDS",
        "REVENGE", "ZX81 1982",
        "MINA COLA ISCA", "A ONDA H AJUDA",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 7, 4);
    buf[0] = 0;
    pair(buf, "ONDA ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "DEFENDA A BASE", "MIRA A/L O/P K/S",
        "FOGO POE A ARMA", "Z TROCA A ARMA",
        "CIMA+FOGO TROCA", "MINA MATA +100",
        "COLA PRENDE +25", "ISCA ATRAI +40",
        "BASE TEM 5 VIDAS", "ONDA VALE BONUS",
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
    panel_line(5, "A BASE CAIU", C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ABATIDOS ", hits_no);
    pair(buf, " ARMAS ", shots_no);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ONDA ", level_no);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void restock(void)
{
    stock[TOOL_MINE] += 6;
    stock[TOOL_GLUE] += 5;
    stock[TOOL_DECOY] += 3;
    if (stock[TOOL_MINE] > 9) stock[TOOL_MINE] = 9;
    if (stock[TOOL_GLUE] > 9) stock[TOOL_GLUE] = 9;
    if (stock[TOOL_DECOY] > 9) stock[TOOL_DECOY] = 9;
}

static void setup_wave(void)
{
    int i;
    wave_total = 6 + level_no * 2;
    if (wave_total > 24) wave_total = 24;
    to_spawn = wave_total;
    spawn_tick = 20;
    for (i = 0; i < MAXE; i++)
        enemy_on[i] = 0;
}

static void setup_game(void)
{
    int x, y, i;
    games++;
    seed_no = 12345 + frame_no * 97 + games * 7919;
    rng_state = (unsigned int)seed_no;
    score = 0;
    deaths = 0;
    base_hits = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    stuck_no = 0;
    decoy_no = 0;
    lives = 5;
    level_no = skill_mode;
    msg_id = 1;
    game_state = 2;
    player_x = 8;
    player_y = 9;
    tool_sel = TOOL_MINE;
    prev_fire = 1;
    cursor_tick = 0;
    stock[0] = stock[1] = stock[2] = 0;
    restock();
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            field[y][x] = 0;
    for (i = 0; i < MAXE; i++) {
        enemy_on[i] = 0;
        enemy_x[i] = -1;
        enemy_y[i] = -1;
        enemy_stuck[i] = 0;
    }
    setup_wave();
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

static void cycle_tool(void)
{
    tool_sel++;
    if (tool_sel > TOOL_DECOY)
        tool_sel = TOOL_MINE;
    header_cache = -30000;
    draw_header();
    sync_score();
    beep(300, 8, 2);
}

static void place_tool(void)
{
    int tries;
    tries = 0;
    while (stock[tool_sel] <= 0 && tries < 3) {
        tool_sel++;
        if (tool_sel > TOOL_DECOY)
            tool_sel = TOOL_MINE;
        tries++;
    }
    if (stock[tool_sel] <= 0) {
        set_msg(7);
        sfx_bad();
        return;
    }
    if (field[player_y][player_x] != 0) {
        sfx_bad();
        return;
    }
    if (enemy_at(player_x, player_y) >= 0) {
        sfx_bad();
        return;
    }
    field[player_y][player_x] =
        (unsigned char)(tool_sel + 1);
    stock[tool_sel]--;
    shots_no++;
    redraw_cell(player_x, player_y);
    header_cache = -30000;
    draw_header();
    sync_score();
    beep(tool_sel == TOOL_MINE ? 200 :
         tool_sel == TOOL_GLUE ? 420 : 260, 9, 2);
}

static void kill_enemy(int i, int pts)
{
    int cx, cy;
    cx = enemy_x[i];
    cy = enemy_y[i];
    enemy_on[i] = 0;
    hits_no++;
    add_score(pts);
    redraw_cell(cx, cy);
}

static void explode_mine(int cx, int cy)
{
    int i, dx, dy;
    field[cy][cx] = 0;
    set_msg(2);
    sfx_boom();
    for (i = 0; i < MAXE; i++) {
        if (!enemy_on[i])
            continue;
        dx = enemy_x[i] - cx;
        if (dx < 0) dx = -dx;
        dy = enemy_y[i] - cy;
        if (dy < 0) dy = -dy;
        if (dx <= 1 && dy <= 1) {
            enemy_hp[i]--;
            if (enemy_hp[i] <= 0)
                kill_enemy(i, enemy_type[i] == 1 ? 150 : 100);
            else
                redraw_cell(enemy_x[i], enemy_y[i]);
        }
    }
    redraw_cell(cx, cy);
    header_cache = -30000;
    draw_header();
    sync_score();
}

static void trigger_cell(int i)
{
    int cx, cy;
    unsigned char t;
    cx = enemy_x[i];
    cy = enemy_y[i];
    t = field[cy][cx];
    if (t == 1) {
        explode_mine(cx, cy);
    } else if (t == 2) {
        field[cy][cx] = 0;
        enemy_stuck[i] = 220;
        stuck_no++;
        add_score(25);
        set_msg(3);
        sfx_flag();
        redraw_cell(cx, cy);
        header_cache = -30000;
        draw_header();
        sync_score();
    } else if (t == 3) {
        field[cy][cx] = 0;
        enemy_stuck[i] = 110;
        stuck_no++;
        decoy_no++;
        add_score(40);
        set_msg(4);
        sfx_ok();
        redraw_cell(cx, cy);
        header_cache = -30000;
        draw_header();
        sync_score();
    }
}

static void spawn_enemy(void)
{
    int i, lane, tries, type;
    for (i = 0; i < MAXE; i++)
        if (!enemy_on[i])
            break;
    if (i >= MAXE)
        return;
    lane = 8;
    if (to_spawn < wave_total) {
        lane = (int)(rnd() & 15U);
        tries = 0;
        while (tries < 8 &&
               (enemy_at(lane, 0) >= 0 ||
                field[0][lane] != 0)) {
            lane = (lane + 5) & 15;
            tries++;
        }
    }
    type = 0;
    if (level_no >= 3 && (rnd() % 5U) == 0U)
        type = 2;
    else if (level_no >= 2 && (rnd() % 4U) == 0U)
        type = 1;
    enemy_on[i] = 1;
    enemy_x[i] = lane;
    enemy_y[i] = 0;
    enemy_type[i] = type;
    enemy_hp[i] = type == 2 ? 2 : 1;
    enemy_stuck[i] = 0;
    enemy_cnt[i] = 0;
    to_spawn--;
    redraw_cell(lane, 0);
    sync_score();
    header_cache = -30000;
    draw_header();
}

static int enemy_period(int i)
{
    int p;
    p = 30 - level_no * 2;
    if (p < 12) p = 12;
    if (enemy_type[i] == 1)
        p = p * 2 / 3;
    if (enemy_type[i] == 2)
        p += 8;
    if (p < 7) p = 7;
    return p;
}

static void move_enemy(int i)
{
    int nx, ny, ox, oy, x, y, dx, dy, dist, best;
    int bx, by;
    ox = enemy_x[i];
    oy = enemy_y[i];
    nx = ox;
    ny = oy + 1;
    /* isca proxima atrai */
    best = 100;
    bx = -1;
    by = -1;
    for (y = 1; y < ROWS - 1; y++)
        for (x = 0; x < COLS; x++)
            if (field[y][x] == 3) {
                dx = x - ox;
                if (dx < 0) dx = -dx;
                dy = y - oy;
                if (dy < 0) dy = -dy;
                dist = dx + dy;
                if (dist < best) {
                    best = dist;
                    bx = x;
                    by = y;
                }
            }
    if (bx >= 0 && best <= 5 && best > 0) {
        dx = bx - ox;
        dy = by - oy;
        if (dx != 0) {
            int adx, ady;
            adx = dx < 0 ? -dx : dx;
            ady = dy < 0 ? -dy : dy;
            if (adx >= ady) {
                nx = ox + (dx > 0 ? 1 : -1);
                ny = oy;
            } else {
                nx = ox;
                ny = oy + (dy > 0 ? 1 : -1);
            }
        } else {
            nx = ox;
            ny = oy + (dy > 0 ? 1 : -1);
        }
    }
    if (nx < 0) nx = 0;
    if (nx >= COLS) nx = COLS - 1;
    if (ny < 0) ny = 0;
    enemy_x[i] = nx;
    enemy_y[i] = ny;
    redraw_cell(ox, oy);
    if (ny >= ROWS - 1) {
        enemy_on[i] = 0;
        lives--;
        deaths++;
        base_hits++;
        set_msg(5);
        sfx_boom();
        redraw_cell(nx, ROWS - 1);
        header_cache = -30000;
        draw_header();
        sync_score();
        if (lives <= 0)
            game_over();
        return;
    }
    redraw_cell(nx, ny);
    trigger_cell(i);
}

static void check_wave_clear(void)
{
    int i, alive;
    if (game_state != 2 || to_spawn > 0)
        return;
    alive = 0;
    for (i = 0; i < MAXE; i++)
        if (enemy_on[i])
            alive++;
    if (alive > 0)
        return;
    add_score(200 + level_no * 50);
    level_no++;
    if (lives < 5)
        lives++;
    restock();
    set_msg(6);
    sfx_fanfare();
    setup_wave();
    draw_field();
    set_msg(1);
}

static void play_frame(int input)
{
    int i, dx, dy, fire_edge, want_cycle;
    dx = 0;
    dy = 0;
    if (!control_joystick_mode) {
        if (held_a || held_o) dx = -1;
        if (held_l || held_p) dx = 1;
        if (held_k) dy = -1;
        if (held_s) dy = 1;
    } else {
        if (input & MOVE_LEFT) dx = -1;
        if (input & MOVE_RIGHT) dx = 1;
        if (input & MOVE_UP) dy = -1;
        if (input & MOVE_DOWN) dy = 1;
    }
    fire_edge = 0;
    if (fire_held && !prev_fire)
        fire_edge = 1;
    prev_fire = fire_held;
    want_cycle = 0;
    if (ev_char == 'Z')
        want_cycle = 1;
    if (fire_edge && dy < 0)
        want_cycle = 1;
    if (want_cycle) {
        cycle_tool();
        dy = 0;
    } else if (fire_edge) {
        place_tool();
    }
    cursor_tick++;
    if ((dx != 0 || dy != 0) && cursor_tick >= 4) {
        int ox, oy, nx, ny;
        cursor_tick = 0;
        ox = player_x;
        oy = player_y;
        nx = ox + dx;
        ny = oy + dy;
        if (nx < 0) nx = 0;
        if (nx >= COLS) nx = COLS - 1;
        if (ny < 1) ny = 1;
        if (ny > ROWS - 2) ny = ROWS - 2;
        if (nx != ox || ny != oy) {
            player_x = nx;
            player_y = ny;
            redraw_cell(ox, oy);
            redraw_cell(nx, ny);
        }
    }
    if (to_spawn > 0) {
        spawn_tick--;
        if (spawn_tick <= 0) {
            spawn_enemy();
            spawn_tick = 55 - level_no * 3;
            if (spawn_tick < 26) spawn_tick = 26;
        }
    }
    for (i = 0; i < MAXE; i++) {
        if (!enemy_on[i])
            continue;
        if (enemy_stuck[i] > 0) {
            enemy_stuck[i]--;
            if (enemy_stuck[i] == 0)
                redraw_cell(enemy_x[i], enemy_y[i]);
            continue;
        }
        enemy_cnt[i]++;
        if (enemy_cnt[i] >= enemy_period(i)) {
            enemy_cnt[i] = 0;
            move_enemy(i);
            if (game_state != 2)
                return;
        }
    }
    check_wave_clear();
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
    round_no = 7604;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    seed_no = 24680;
    lives = 5;
    level_no = 1;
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
