/*
 * CROZXY ROAD ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Kerbal Space
 * Program, mas nao ha edicao ZX81 confirmada:
 * e um simulador espacial de 2011/2015 (Squad)
 * para Windows/Linux/macOS e consoles.
 * Substituto: CroZXy Road, de Bob Smith (2015),
 * confirmado para o ZX81 16K e ainda nao
 * convertido neste conjunto: a galinha
 * atravessa faixas infinitas de estrada, rio e
 * trilho, sem moedas, como na edicao ZX81.
 * Recriacao original grafica dessas regras
 * publicas, sem ROM, codigo ou arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 74, conjunto ZX 81 - MC 1000. Modo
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






/* ---------------- o jogo: CroZXy Road ----------------
 * Galinha atravessa faixas infinitas: grama
 * com arvores que bloqueiam, estrada com carros
 * e caminhoes, rio onde so o tronco salva (e
 * carrega a galinha) e trilho com trem rapido.
 * Ponto e a maior distancia alcancada. Um
 * atropelamento, afogamento, trem ou a aguia
 * (se ficar parado demais) encerra a partida.
 * Sem moedas, como na edicao ZX81. Vista de
 * cima em faixas (a edicao ZX81 e isometrica;
 * as regras sao as mesmas). */
#if defined(SG6)
#define COL_GRASS 0
#define COL_ROAD  4
#define COL_RIVER 2
#define COL_RAIL  1
#define COL_LINE  1
#define COL_WAVE  1
#define COL_CAR   3
#define COL_CAR2  1
#define COL_LOG   3
#define COL_TREE  2
#define COL_TRUNK 3
#define COL_CHICK 1
#define COL_OUT   3
#define COL_TRAIN 3
#elif defined(MONO)
#define COL_GRASS 1
#define COL_ROAD  1
#define COL_RIVER 0
#define COL_RAIL  1
#define COL_LINE  0
#define COL_WAVE  1
#define COL_CAR   0
#define COL_CAR2  0
#define COL_LOG   1
#define COL_TREE  0
#define COL_TRUNK 0
#define COL_CHICK 0
#define COL_OUT   1
#define COL_TRAIN 0
#else
#define COL_GRASS 0
#define COL_ROAD  2
#define COL_RIVER 2
#define COL_RAIL  1
#define COL_LINE  1
#define COL_WAVE  1
#define COL_CAR   3
#define COL_CAR2  1
#define COL_LOG   3
#define COL_TREE  2
#define COL_TRUNK 3
#define COL_CHICK 1
#define COL_OUT   3
#define COL_TRAIN 3
#endif
#define ROW_GRASS 0
#define ROW_ROAD  1
#define ROW_RIVER 2
#define ROW_RAIL  3

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int max_dist, hops_no, base_d, chicken_px;
int vis_type[11], vis_dir[11], vis_spd[11];
int vis_len[11], vis_cycle[11], vis_veh[11];
int vis_phase[11];
unsigned int vis_trees[11];
static int prev_dirs, header_cache, msg_cache;
static int timer_no, cooldown, idle_timer;
static int carry_acc, prev_fire, seed_no;
static int pending_dx, pending_dy, pending_on;
static int drawn_veh[11], vis_dirty, row_full;
static int ri_type, ri_dir, ri_spd, ri_len;
static int ri_cycle, ri_phase;
static unsigned int ri_trees;

static unsigned int hash_d(int d)
{
    unsigned int h;
    h = (unsigned int)seed_no;
    h += (unsigned int)(d + 40) * 25173U;
    h ^= h >> 5;
    h *= 13849U;
    h ^= h >> 7;
    return h;
}

static int raw_type(int d)
{
    unsigned int r;
    if (d < 2)
        return ROW_GRASS;
    r = (hash_d(d) >> 8) & 63U;
    if (r < 18U) return ROW_GRASS;
    if (r < 44U) return ROW_ROAD;
    if (r < 56U) return ROW_RIVER;
    return ROW_RAIL;
}

static void row_info(int d)
{
    unsigned int h;
    int cell;
    h = hash_d(d);
    ri_type = raw_type(d);
    if (ri_type == ROW_RAIL && raw_type(d - 1) == ROW_RAIL)
        ri_type = ROW_ROAD;
    ri_dir = (h & 8U) ? 1 : -1;
    ri_trees = 0;
    ri_len = 0;
    ri_cycle = 80;
    ri_spd = 0;
    if (ri_type == ROW_GRASS) {
        if (d >= 2) {
            {
                unsigned int t;
                t = h;
                for (cell = 0; cell < 16; cell++) {
                    if ((t & 7U) == 0U)
                        ri_trees |=
                            (unsigned int)(1U << cell);
                    t = (t >> 1) | (t << 15);
                }
            }
        }
    } else if (ri_type == ROW_ROAD) {
        ri_len = (h & 16U) ? 24 : 16;
        ri_cycle = (h & 32U) ? 144 : 128;
        ri_spd = 6 + (int)((h >> 5) & 3U) +
            (int)((h >> 7) & 1U);
        ri_spd += (skill_mode - 1) * 2;
    } else if (ri_type == ROW_RIVER) {
        ri_len = (h & 16U) ? 32 : 24;
        ri_cycle = 96;
        ri_spd = 4 + (int)((h >> 5) & 3U);
        ri_spd += skill_mode - 1;
    } else {
        ri_len = 72;
        ri_cycle = 320;
        ri_spd = 30;
    }
    ri_phase = (int)(h % (unsigned int)ri_cycle) & ~1;
}

/* inicio (x em unidades de 1/8 de casa = pixel
 * CG6) do veiculo principal da faixa visivel */
static int veh_start_idx(int idx)
{
    int raw, pos;
    if (vis_type[idx] == ROW_GRASS)
        return -200;
    raw = vis_phase[idx] +
          vis_dir[idx] * (((frame_no * vis_spd[idx]) / 16) * 2);
    pos = raw % vis_cycle[idx];
    if (pos < 0)
        pos += vis_cycle[idx];
    return pos - vis_len[idx];
}

static int center_on_veh_idx(int idx, int center)
{
    int start, k, sx;
    if (vis_type[idx] == ROW_GRASS)
        return 0;
    start = vis_veh[idx];
    for (k = -1; k <= 2; k++) {
        sx = start + k * (vis_cycle[idx] / 2);
        if (vis_type[idx] == ROW_RAIL && k != 0)
            continue;
        if (center >= sx && center < sx + vis_len[idx])
            return 1;
    }
    return 0;
}

#ifdef SG6
static void sg_fill_row(int ptr, int n, int mf, int mfirst,
                        int mlast, int mode);
#asm
_sg_fill_row:
    push ix
    ld ix,0
    add ix,sp
    ld hl,(ix+14)
    ld b,(ix+12)
    ld a,b
    or a
    jr z,sgfr_ret
    ld a,(ix+8)
    call sgfr_apply
    inc hl
    dec b
    jr z,sgfr_ret
sgfr_mid:
    ld a,b
    cp 2
    jr c,sgfr_last
    ld a,(ix+10)
    call sgfr_apply
    inc hl
    dec b
    jr sgfr_mid
sgfr_last:
    ld a,(ix+6)
    call sgfr_apply
sgfr_ret:
    pop ix
    ret
sgfr_apply:
    push bc
    ld b,a
    ld a,(ix+4)
    cp 4
    jr nc,sgfr_clear
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    or b
    ld c,a
    ld a,b
    cpl
    and (hl)
    and $3F
    or c
    ld (hl),a
    pop bc
    ret
sgfr_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
    pop bc
    ret
#endasm
/* caixa SG6 por bytes (2x3 elementos por byte) */
static void sg_box_fast(int ex, int ey, int ew, int eh,
                        unsigned char c)
{
    int row, bx0, bx1, yy, mf, mfirst, mlast;
    if (ew <= 0 || eh <= 0)
        return;
    if (ex < 0) {
        ew += ex;
        ex = 0;
    }
    if (ex + ew > 64)
        ew = 64 - ex;
    if (ey < 0) {
        eh += ey;
        ey = 0;
    }
    if (ey + eh > 48)
        eh = 48 - ey;
    if (ew <= 0 || eh <= 0)
        return;
    bx0 = ex >> 1;
    bx1 = (ex + ew - 1) >> 1;
    for (row = 0; row < eh; row++) {
        yy = ey + row;
        mf = sg_mask[yy][0] | sg_mask[yy][1];
        mfirst = (ex & 1) ? sg_mask[yy][1] : mf;
        mlast = ((ex + ew) & 1) ? sg_mask[yy][0] : mf;
        if (bx0 == bx1)
            mfirst &= mlast;
        sg_fill_row(0x8000 + sg_row_off[yy] + bx0,
                    bx1 - bx0 + 1, mf, mfirst, mlast, c);
    }
}
static void box(int x, int y, int w, int h, unsigned char c)
{
    int ew = w / 2, eh = h * 36 / 160;
    int ey = 8 + (y - 20) * 36 / 160;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    if (ey < 8) ey = 8;
    sg_box_fast(x / 2, ey, ew, eh, c);
}
#else
#define box(x, y, w, h, c) rect(x, y, w, h, c)
#endif

static void clip_box(int x, int y, int w, int h, unsigned char c)
{
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (x + w > 128)
        w = 128 - x;
    if (w <= 0 || h <= 0)
        return;
    box(x, y, w, h, c);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = level_no;
    target_x = max_dist;
    time_left = idle_timer;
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

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + skill_mode * 7 +
               (int)hi_score * 11;
    if (code == header_cache)
        return;
    header_cache = code;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "DIST ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    text_at(4, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "DISTANCIA ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    pair(buf, " NIVEL ", skill_mode);
    small_text_at(2, buf, C_TXT);
    small_text_at(11, "CROZXY ROAD - ATRAVESSE!", C_ACC);
#endif
}

static void draw_msg(void)
{
    const char *s;
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
#ifdef SG6
    if (msg_id == 2) s = "ESTRADA!";
    else if (msg_id == 3) s = "RIO: TRONCO!";
    else if (msg_id == 4) s = "TRILHO: TREM!";
    else if (msg_id == 5) s = "GRAMA";
    else s = "ATRAVESSE!";
#else
    if (msg_id == 2) s = "ESTRADA: CUIDADO COM OS CARROS!";
    else if (msg_id == 3) s = "RIO: SO O TRONCO SALVA!";
    else if (msg_id == 4) s = "TRILHO: CUIDADO COM O TREM!";
    else if (msg_id == 5) s = "GRAMA: ARVORES BLOQUEIAM";
    else s = "ATRAVESSE AS FAIXAS!";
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

static void msg_for_row(void)
{
    int t;
    t = vis_type[10 - (player_y - base_d)];
    if (t == ROW_ROAD) set_msg(2);
    else if (t == ROW_RIVER) set_msg(3);
    else if (t == ROW_RAIL) set_msg(4);
    else if (player_y >= 2) set_msg(5);
    else set_msg(1);
}


/* caixa dentro da faixa cur_idx: oy 0..13 */
static int cur_idx;
static void box2(int x, int oy, int w, int h, unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    sg_box_fast(x >> 1, 8 + cur_idx * 3 + (oy >> 2), ew, eh, c);
#else
    rect(x, 20 + cur_idx * 14 + oy, w, h, c);
#endif
}
static void clip_box2(int x, int oy, int w, int h,
                      unsigned char c)
{
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (x + w > 128)
        w = 128 - x;
    if (w <= 0 || h <= 0)
        return;
    box2(x, oy, w, h, c);
}

static void draw_chicken(void)
{
    int cx = chicken_px;
    clip_box2(cx, 3, 8, 9, COL_OUT);
    clip_box2(cx + 1, 4, 6, 7, COL_CHICK);
    clip_box2(cx + 2, 1, 4, 4, COL_CHICK);
    clip_box2(cx + 3, 0, 2, 2, COL_OUT);
    clip_box2(cx + 3, 2, 2, 1, COL_OUT);
}

/* desenha uma faixa visivel (incremental) */
static void draw_row(int idx)
{
    int d, cell, k, start, sx;
    unsigned char bg;
    d = base_d + (10 - idx);
    cur_idx = idx;
    ri_type = vis_type[idx];
    ri_dir = vis_dir[idx];
    ri_len = vis_len[idx];
    ri_cycle = vis_cycle[idx];
    ri_trees = vis_trees[idx];
    if (ri_type == ROW_GRASS) bg = COL_GRASS;
    else if (ri_type == ROW_ROAD) bg = COL_ROAD;
    else if (ri_type == ROW_RIVER) bg = COL_RIVER;
    else bg = COL_RAIL;
    if (row_full || ri_type == ROW_GRASS)
        box2(0, 0, 128, 14, bg);
    else
        box2(0, 1, 128, 12, bg);
    if (ri_type == ROW_GRASS) {
        for (cell = 0; cell < 16; cell++) {
            int x = cell * 8;
            unsigned int bit;
            bit = (unsigned int)(1U << cell);
            if (ri_trees & bit) {
                box2(x + 3, 8, 2, 5, COL_TRUNK);
                box2(x + 1, 2, 6, 7, COL_TREE);
                box2(x + 2, 1, 4, 2, COL_TREE);
            } else if (((cell + d) % 5) == 0) {
                box2(x + 3, 6, 2, 2, COL_LINE);
            }
        }
    } else if (ri_type == ROW_ROAD) {
        if (row_full) {
            box2(0, 0, 128, 1, COL_LINE);
            box2(0, 13, 128, 1, COL_LINE);
        }
        start = vis_veh[idx];
        for (k = -1; k <= 2; k++) {
            unsigned char cc;
            sx = start + k * (ri_cycle >> 1);
            cc = (k == 0) ? COL_CAR : COL_CAR2;
            clip_box2(sx, 3, ri_len, 8, cc);
            clip_box2(sx + (ri_len >> 2), 1,
                     ri_len >> 1, 4, COL_LINE);
            clip_box2(sx + 2, 10, ri_len - 4, 2,
                     COL_OUT);
        }
    } else if (ri_type == ROW_RIVER) {
        start = vis_veh[idx];
        for (k = -1; k <= 2; k++) {
            sx = start + k * (ri_cycle >> 1);
            clip_box2(sx, 3, ri_len, 8, COL_LOG);
            clip_box2(sx + 2, 6, ri_len - 4, 2,
                     COL_LINE);
        }
    } else {
        int x;
        for (x = 2; x < 128; x += 16)
            box2(x, 2, 3, 10, COL_OUT);
        box2(0, 4, 128, 2, COL_LINE);
        box2(0, 9, 128, 2, COL_LINE);
        start = vis_veh[idx];
        sx = start;
        clip_box2(sx, 2, ri_len, 10, COL_TRAIN);
        for (x = 6; x < ri_len - 6; x += 18)
            clip_box2(sx + x, 4, 7, 4, COL_LINE);
        clip_box2(sx, 2, 3, 10, COL_LINE);
        clip_box2(sx + ri_len - 3, 2, 3, 10,
                 COL_LINE);
    }
    if (d == player_y)
        draw_chicken();
    drawn_veh[idx] = vis_veh[idx];
}

static void update_vis(void)
{
    int idx, d;
    if (vis_dirty) {
        for (idx = 0; idx < 11; idx++) {
            d = base_d + (10 - idx);
            row_info(d);
            vis_type[idx] = ri_type;
            vis_dir[idx] = ri_dir;
            vis_spd[idx] = ri_spd;
            vis_len[idx] = ri_len;
            vis_cycle[idx] = ri_cycle;
            vis_phase[idx] = ri_phase;
            vis_trees[idx] = ri_trees;
        }
        vis_dirty = 0;
    }
    for (idx = 0; idx < 11; idx++)
        vis_veh[idx] = veh_start_idx(idx);
    player_x = chicken_px / 8;
}

static void draw_field(void)
{
    int idx;
    vis_dirty = 1;
    update_vis();
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    row_full = 1;
    for (idx = 0; idx < 11; idx++)
        draw_row(idx);
    row_full = 0;
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 3, COL_GRASS);
    rect_el(0, 3, 64, 3, COL_RIVER);
    rect_el(8, 4, 20, 1, COL_LOG);
    rect_el(0, 6, 64, 3, COL_ROAD);
    for (i = 0; i < 4; i++)
        rect_el(4 + i * 16, 7, 6, 1, COL_LINE);
    rect_el(40, 6, 14, 2, COL_CAR);
    rect_el(0, 9, 64, 3, COL_RAIL);
    for (i = 0; i < 8; i++)
        rect_el(2 + i * 8, 10, 3, 1, COL_OUT);
    rect_el(28, 2, 8, 7, COL_OUT);
    rect_el(29, 3, 6, 5, COL_CHICK);
    rect_el(31, 1, 2, 1, COL_OUT);
    rect_el(31, 4, 1, 1, COL_OUT);
#else
    rect(0, 0, 128, 16, COL_GRASS);
    rect(0, 16, 128, 16, COL_RIVER);
    rect(14, 21, 34, 7, COL_LOG);
    rect(84, 21, 30, 7, COL_LOG);
    rect(0, 32, 128, 16, COL_ROAD);
    for (i = 0; i < 4; i++)
        rect(6 + i * 32, 39, 14, 2, COL_LINE);
    rect(88, 34, 26, 10, COL_CAR);
    rect(94, 32, 13, 5, COL_CAR);
    rect(0, 48, 128, 14, COL_RAIL);
    for (i = 0; i < 8; i++)
        rect(4 + i * 16, 50, 5, 10, COL_OUT);
    rect(0, 52, 128, 2, COL_LINE);
    rect(0, 57, 128, 2, COL_LINE);
    rect(52, 14, 24, 34, COL_OUT);
    rect(55, 17, 18, 28, COL_CHICK);
    rect(58, 6, 12, 12, COL_CHICK);
    rect(62, 2, 5, 5, COL_OUT);
    rect(61, 10, 3, 3, COL_OUT);
    rect(66, 10, 3, 3, COL_OUT);
    rect(70, 12, 5, 3, COL_OUT);
    rect(58, 48, 3, 8, COL_OUT);
    rect(67, 48, 3, 8, COL_OUT);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {"CROZXY ROAD",
        "ZX81 2015", "CRUZE AS FAIXAS",
        "A NIVEL H AJUDA", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "GALINHA ATRAVESSA", "CARRO ATROPELA",
        "RIO: PULE NO TRONCO", "TRONCO CARREGA",
        "TREM E RAPIDO", "ARVORE BLOQUEIA",
        "PARADO: A AGUIA PEGA", "PONTO E DISTANCIA",
        "A/L O/P K/S PULA", "FOGO PULA FRENTE",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    const char *cause;
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DE JOGO", C_ACC);
    if (end_reason == 1) cause = "ATROPELADA!";
    else if (end_reason == 2) cause = "AFOGOU NO RIO!";
    else if (end_reason == 3) cause = "O TREM PEGOU!";
    else if (end_reason == 4) cause = "A AGUIA PEGOU!";
    else if (end_reason == 5) cause = "LEVADA PELO RIO!";
    else cause = "A GALINHA CAIU!";
    panel_line(5, cause, C_TXT);
    buf[0] = 0;
    pair(buf, "DISTANCIA ", max_dist);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PULOS ", hops_no);
    pair(buf, " RECORDE ", (int)hi_score);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TOTAL ", (int)score);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone(int period, int frames)
{
    ay_tone(0, period, 10);
    timer_no = frames;
}

static void game_over(int reason)
{
    end_reason = reason;
    deaths++;
    lives = 0;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_boom();
}

static void setup_game(void)
{
    games++;
    seed_no = 12345 + frame_no * 97 + games * 7919;
    score = 0;
    max_dist = 0;
    hops_no = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    lives = 1;
    level_no = skill_mode;
    player_y = 0;
    chicken_px = 64;
    player_x = 8;
    base_d = -4;
    cooldown = 0;
    pending_on = 0;
    idle_timer = 0;
    carry_acc = 0;
    msg_id = 1;
    game_state = 2;
    prev_dirs = MOVE_FIRE;
    prev_fire = 1;
    draw_field();
    sfx_flag();
}

static int chicken_row_idx(void)
{
    return 10 - (player_y - base_d);
}

static void die(int reason)
{
    hits_no++;
    game_over(reason);
}

static void check_hazards(void)
{
    int center;
    if (game_state != 2)
        return;
    center = chicken_px + 4;
    {
        int idx, t;
        idx = chicken_row_idx();
        t = vis_type[idx];
        if (t == ROW_ROAD) {
            if (center_on_veh_idx(idx, center))
                die(1);
        } else if (t == ROW_RAIL) {
            if (center_on_veh_idx(idx, center))
                die(3);
        } else if (t == ROW_RIVER) {
            if (!center_on_veh_idx(idx, center))
                die(2);
        }
    }
}

static void try_hop(int dx, int dy)
{
    int nx, ny, old_idx;
    nx = chicken_px + dx * 8;
    ny = player_y + dy;
    if (nx < 0 || nx > 120 || ny < base_d) {
        cooldown = 3;
        return;
    }
    {
        int tidx;
        tidx = chicken_row_idx() - dy;
        if (vis_type[tidx] == ROW_GRASS &&
            vis_trees[tidx]) {
            unsigned int bit;
            bit = (unsigned int)(1U << (nx / 8));
            if (vis_trees[tidx] & bit) {
                cooldown = 3;
                tone(500, 2);
                return;
            }
        }
    }
    old_idx = chicken_row_idx();
    chicken_px = nx;
    player_y = ny;
    player_x = chicken_px / 8;
    hops_no++;
    shots_no++;
    cooldown = 3;
    idle_timer = 0;
    carry_acc = 0;
    tone(300, 2);
    if (player_y > max_dist) {
        max_dist = player_y;
        score = (unsigned int)max_dist;
        if (max_dist % 10 == 0 && max_dist > 0)
            tone(90, 5);
    }
    if (player_y - base_d > 4) {
        base_d = player_y - 4;
        draw_field();
    } else {
        draw_row(old_idx);
        draw_row(chicken_row_idx());
    }
    msg_for_row();
    header_cache = -30000;
    draw_header();
    sync_score();
    check_hazards();
}

static void play_frame(int input)
{
    int dirs, idx, fire_now;
    if (!control_joystick_mode) {
        dirs = 0;
        if (held_a || held_o) dirs |= MOVE_LEFT;
        if (held_l || held_p) dirs |= MOVE_RIGHT;
        if (held_k) dirs |= MOVE_UP;
        if (held_s) dirs |= MOVE_DOWN;
        fire_now = input_fire_key;
    } else {
        dirs = input & (MOVE_UP | MOVE_DOWN |
                        MOVE_LEFT | MOVE_RIGHT);
        fire_now = (input & MOVE_FIRE) ? 1 : 0;
    }
    if (timer_no > 0) {
        timer_no--;
        if (timer_no == 0) {
            ay_tone(0, 0, 0);
            ay_noise(16, 0);
        }
    }
    if (cooldown > 0)
        cooldown--;
    idle_timer++;
    update_vis();
    /* veiculos: redesenha so a faixa que mudou */
    for (idx = 0; idx < 11; idx++) {
        if (vis_type[idx] == ROW_GRASS)
            continue;
        if (vis_veh[idx] != drawn_veh[idx])
            draw_row(idx);
    }
    /* tronco carrega a galinha */
    if (vis_type[chicken_row_idx()] == ROW_RIVER) {
        int cidx;
        cidx = chicken_row_idx();
        carry_acc += vis_dir[cidx] * vis_spd[cidx];
        while (carry_acc >= 8) {
            chicken_px++;
            carry_acc -= 8;
        }
        while (carry_acc <= -8) {
            chicken_px--;
            carry_acc += 8;
        }
        player_x = chicken_px / 8;
        if (chicken_px < 0 || chicken_px > 120) {
            die(5);
            prev_dirs = dirs;
            prev_fire = fire_now;
            return;
        }
        draw_row(chicken_row_idx());
    }
    check_hazards();
    if (game_state != 2) {
        prev_dirs = dirs;
        prev_fire = fire_now;
        return;
    }
    /* pulo so no toque (borda), segurar nao repete;
     * toque durante o cooldown fica no buffer */
    {
        int nd, hx, hy, want;
        nd = dirs & ~prev_dirs;
        hx = 0; hy = 0; want = 0;
        if (nd & MOVE_UP) { hy = 1; want = 1; }
        else if (nd & MOVE_DOWN) { hy = -1; want = 1; }
        else if (nd & MOVE_LEFT) { hx = -1; want = 1; }
        else if (nd & MOVE_RIGHT) { hx = 1; want = 1; }
        else if (fire_now && !prev_fire) { hy = 1; want = 1; }
        if (want && cooldown > 0) {
            pending_dx = hx;
            pending_dy = hy;
            pending_on = 1;
        } else if (cooldown <= 0 && want) {
            pending_on = 0;
            try_hop(hx, hy);
        } else if (cooldown <= 0 && pending_on) {
            pending_on = 0;
            try_hop(pending_dx, pending_dy);
        }
    }
    if (game_state != 2) {
        prev_dirs = dirs;
        prev_fire = fire_now;
        return;
    }
    /* aguia: parado tempo demais */
    {
        int limit;
        limit = 700 - skill_mode * 80;
        if (idle_timer > limit) {
            die(4);
            prev_dirs = dirs;
            prev_fire = fire_now;
            return;
        }
    }
    update_vis();
    prev_dirs = dirs;
    prev_fire = fire_now;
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
    round_no = 7401;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    seed_no = 24680;
    lives = 1;
    max_dist = 0;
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
