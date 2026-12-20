/*
 * THE TOMB OF DRACULA ZX81 -> MC-1000
 * TROCA DECLARADA: o pedido era Dead
 * Cells, mas nao ha edicao ZX81
 * confirmada: e jogo de 2018 (Motion
 * Twin/Evil Empire) para PC, consoles
 * e celular modernos. Substituto:
 * The Tomb of Dracula, confirmado para
 * ZX81 e ZX Spectrum (1982, Felix
 * Software; depois K-Tel) e ainda nao
 * convertido neste conjunto. Recriacao
 * original das regras de descricoes
 * publicas (300 criptas por nivel,
 * mapa para memorizar, estacas contra
 * zumbis/carnicas/limo, escada, mapa
 * pago em estacas, Dracula que acorda
 * e segue, tesouro), sem ROM, codigo
 * ou arte copiados. Escala declarada:
 * Dracula acorda apos 180 movimentos
 * (nao 30 min) e tesouro vale 5000 pts.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 73, conjunto ZX 81 - MC 1000.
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








/* ---------------- o jogo: The Tomb of Dracula ----------------
 * Tres niveis de 300 criptas (20x15).
 * O mapa do nivel aparece por tempo
 * limitado para memorizar monstros,
 * limo, estacas e a escada/tesouro.
 * Depois explora-se em primeira pessoa,
 * movendo N/S/L/O. Zumbi custa 1
 * estaca, carnica 2, poco de limo 1;
 * pilha de estacas da +5. Ver o mapa
 * de novo custa 2 estacas. Escada
 * desce (+5 estacas); no 3o nivel o
 * tesouro vence. Apos 180 movimentos
 * Dracula acorda, segue o jogador e
 * limpa estacas; enfrenta-lo custa 3
 * estacas e ele renasce ao lado.
 * Sem estacas diante do perigo: fim. */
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
/* phase 0 mapa 1 explorando 2 pausa/fim */
unsigned char vault[300];
unsigned char seen[300];
int px, py, stakes, level_idx, moves, kills;
int map_views, treasure_found, drac_awake;
int drac_x, drac_y, current_cell, explored;
int slimes, piles, stairs_found, map_paid;
int map_armed;
static int idx(int x,int y){return y*20+x;}
static void sync_score(void){
 if(score>hi_score)hi_score=score;
 level_no=level_idx;round_no=level_idx;
 player_x=px;player_y=py;lives=stakes;
 dots_left=300-explored;dots_eaten=explored;
 ghosts_eaten=kills;deaths=end_reason;
 boosts=piles;air_left=stakes;dist_no=moves;
 enemy_pos=drac_y*20+drac_x;cross_pos=current_cell;
 frightened=drac_awake;chain=map_views;
 exposure=moves;exposure_max=180;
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
static void draw_header(void){char buf[48];int code=(int)score*7+level_idx*1000+stakes*10+moves;if(code==header_cache)return;header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"N",level_idx);pair(buf," E",stakes);pair(buf," ",(int)score);text_at(1,buf,C_TXT);
#else
 pair(buf,"NIVEL ",level_idx);pair(buf,"/3 ESTACAS ",stakes);pair(buf," MOV ",moves);small_text_at(1,buf,C_TXT);
 buf[0]=0;pair(buf,"PONTOS ",(int)score);pair(buf," POS ",px+1);pair(buf," ",py+1);if(drac_awake)scat(buf," DRACULA!");small_text_at(10,buf,C_ACC);
#endif
}
static void draw_msg(void){const char*s;if(msg_id==msg_cache)return;msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="MEMORIZE O MAPA";else if(msg_id==2)s="CRIPTA VAZIA";else if(msg_id==3)s="ZUMBI MORTO";else if(msg_id==4)s="CARNICA MORTA";else if(msg_id==5)s="LIMO VENCIDO";else if(msg_id==6)s="ESTACAS +5";else if(msg_id==7)s="ESCADA! DESCE";else if(msg_id==8)s="TESOURO!";else if(msg_id==9)s="BLOQUEADO";else if(msg_id==10)s="SEM ESTACAS!";else if(msg_id==11)s="DRACULA ACORDOU";else if(msg_id==12)s="DRACULA FERIDO";else if(msg_id==13)s="MAPA -2 ESTACAS";else s="TOMB OF DRACULA";
#else
 if(msg_id==1)s="MEMORIZE: M/FOGO EXPLORA";else if(msg_id==2)s="CRIPTA VAZIA. M MAPA -2";else if(msg_id==3)s="ZUMBI MORTO -1 ESTACA";else if(msg_id==4)s="CARNICA MORTA -2 ESTACAS";else if(msg_id==5)s="POCO DE LIMO -1 ESTACA";else if(msg_id==6)s="PILHA DE ESTACAS +5";else if(msg_id==7)s="ESCADA! DESCE +5 ESTACAS";else if(msg_id==8)s="TESOURO DO VAMPIRO!";else if(msg_id==9)s="OBSTACULO BLOQUEIA";else if(msg_id==10)s="SEM ESTACAS: FIM";else if(msg_id==11)s="DRACULA ACORDOU E SEGUE!";else if(msg_id==12)s="DRACULA FERIDO -3 RENASCE";else if(msg_id==13)s="MAPA VISTO -2 ESTACAS";else s="THE TOMB OF DRACULA";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(183,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
static unsigned char cell_color(int v){
 if(v==1||v==2)return C_ACC;
 if(v==3)return C_GHOST;
 if(v==4)return C_TXT;
 if(v==5||v==6)return C_WIN;
 if(v==7)return C_BORDER;
 return C_BG;
}
static void draw_map(void){
 int x,y,v;
 clear_screen();header_cache=-30000;msg_cache=-1;sync_score();draw_header();
#ifdef SG6
 for(y=0;y<15;y++)for(x=0;x<20;x++){
  v=vault[idx(x,y)];
  rect_el(2+x*3,5+y*2,3,2,C_BG);
  if(v==7)rect_el(2+x*3,6+y*2,3,1,cell_color(v));
  else if(v)rect_el(3+x*3,5+y*2,1,2,cell_color(v));
  if(x==px&&y==py)rect_el(2+x*3,5+y*2,3,1,C_TXT);
 }
 text_at(36,"VERM MONSTRO AMA ESTACA",C_TXT);
 text_at(40,"VERDE LIMO BRANCO SAIDA",C_ACC);
#else
 for(y=0;y<15;y++)for(x=0;x<20;x++){
  v=vault[idx(x,y)];
  rect(4+x*6,22+y*9,6,9,C_BG);
  if(v==7)rect(4+x*6,26+y*9,6,3,cell_color(v));
  else if(v)rect(5+x*6,23+y*9,4,7,cell_color(v));
  if(x==px&&y==py)rect(4+x*6,22+y*9,6,2,C_TXT);
 }
 small_text_at(160,"VERMELHO MONSTRO AMARELO ESTACAS",C_TXT);
 small_text_at(169,"VERDE LIMO BRANCO ESCADA/TESOURO",C_ACC);
#endif
 draw_msg();
}
static void draw_vault(void){
 int v=current_cell;
 clear_screen();header_cache=-30000;msg_cache=-1;sync_score();draw_header();
 /* corredor em perspectiva (desenho proprio) */
 rectL(8,24,112,132,C_BORDER);
 rectL(20,36,88,108,C_GHOST);
 rectL(34,50,60,80,C_BG);
 rectL(46,62,36,56,C_BORDER);
 rectL(54,72,20,36,C_BG);
 /* bussola: N topo, S base, O/L lados */
 rectL(60,26,8,4,C_TXT);rectL(60,150,8,4,C_ACC);
 rectL(10,86,4,8,C_TXT);rectL(114,86,4,8,C_ACC);
 if(v==1||v==2){ /* monstro */
  rectL(56,76,16,24,C_ACC);rectL(58,68,12,10,C_SKIN);
  rectL(60,72,3,3,C_EYE);rectL(66,72,3,3,C_EYE);
  rectL(52,82,5,16,C_ACC);rectL(72,82,5,16,C_ACC);
 }else if(v==3){ /* limo */
  rectL(48,108,32,10,C_GHOST);rectL(54,100,20,9,C_GHOST);
  rectL(58,94,4,7,C_GHOST);rectL(68,92,4,9,C_GHOST);
 }else if(v==4){ /* estacas */
  rectL(58,78,4,34,C_TXT);rectL(66,78,4,34,C_TXT);
  rectL(58,78,4,6,C_ACC);rectL(66,78,4,6,C_ACC);
 }else if(v==5){ /* escada */
  rectL(50,112,28,6,C_TXT);rectL(54,100,24,6,C_TXT);
  rectL(58,88,20,6,C_TXT);rectL(62,76,16,6,C_WIN);
 }else if(v==6){ /* tesouro */
  rectL(48,92,32,24,C_TXT);rectL(48,86,32,8,C_ACC);
  rectL(60,98,8,10,C_WIN);
 }else if(v==7){
  rectL(50,70,28,48,C_BORDER);rectL(50,86,28,4,C_BG);
 }else{ /* cripta vazia: caixao */
  rectL(54,80,20,34,C_BORDER);rectL(58,74,12,10,C_BORDER);
  rectL(62,84,4,18,C_TXT);rectL(58,90,12,4,C_TXT);
 }
 if(drac_awake){rectL(92,30,10,18,C_ACC);rectL(94,24,6,7,C_SKIN);}
 draw_msg();
}
static void draw_scene(void){
#ifdef SG6
 rect_el(24,1,16,10,C_BORDER);rect_el(28,3,8,7,C_BG);
 rect_el(30,4,4,5,C_ACC);rect_el(31,2,2,2,C_TXT);
#else
 rectL(40,2,48,46,C_BORDER);rectL(48,10,32,38,C_BG);
 rectL(56,18,16,28,C_ACC);rectL(60,10,8,10,C_SKIN);
 rectL(62,22,4,16,C_TXT);rectL(58,27,12,4,C_TXT);
 rectL(16,8,8,8,C_WIN);rectL(104,8,8,8,C_WIN);
#endif
}
static void draw_title(void){static const char*const ls[6]={"TOMB OF","DRACULA","ZX81 3 NIVEIS","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();panel_lines(ls,6,4);buf[0]=0;pair(buf,"NIVEL ",skill_mode);if(hi_score>0)pair(buf," REC ",(int)hi_score);panel_line(10,buf,C_ACC);}
static void draw_help(void){static const char*const ls[12]={"AJUDA","MAPA SOME: MEMO","300 CRIPTAS NIVEL","O P OESTE LESTE","I Q NORTE SUL","M MAPA -2 ESTAC","ZUMBI1 CARNICA2","LIMO 1 ESTACA","PILHA +5 ESTACAS","ESCADA DESCE +5","DRACULA TE SEGUE","T TITULO"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[36];clear_screen();draw_scene();
 panel_line(4,treasure_found?"TESOURO!":"FIM DE JOGO",C_ACC);
 panel_line(5,treasure_found?"500 MIL LIBRAS":"SEM ESTACAS",C_TXT);
 buf[0]=0;pair(buf,"PONTOS ",(int)score);pair(buf," NIVEL ",level_idx);panel_line(6,buf,C_TXT);
 buf[0]=0;pair(buf,"MORTOS ",kills);pair(buf," MOV ",moves);panel_line(7,buf,C_TXT);
 buf[0]=0;pair(buf,"MAPAS ",map_views);pair(buf," ESTACAS ",stakes);panel_line(8,buf,C_ACC);
 panel_line(10,"M TITULO",C_TXT);
}
static void place(int v,int count){
 int i,x,y,tries;
 for(i=0;i<count;i++){
  for(tries=0;tries<80;tries++){
   x=rnd(20);y=rnd(15);
   if(x<3&&y<3)continue;
   if(vault[idx(x,y)]==0){vault[idx(x,y)]=(unsigned char)v;break;}
  }
 }
}
static void setup_level(void){
 int i;
 for(i=0;i<300;i++){vault[i]=0;seen[i]=0;}
 px=0;py=0;explored=1;seen[0]=1;current_cell=0;
 drac_awake=0;drac_x=19;drac_y=0;
 /* primeiras criptas legiveis no mapa */
 vault[idx(1,0)]=4;              /* estacas a leste */
 vault[idx(0,1)]=1;              /* zumbi ao sul */
 if(level_idx<3)vault[idx(19,14)]=5;
 else vault[idx(19,14)]=6;
 place(7,18+level_idx*4+skill_mode*3);   /* obstaculos */
 place(1,16+level_idx*4);                /* zumbis */
 place(2,6+level_idx*3);                 /* carnicas */
 place(3,10+level_idx*3);                /* limo */
 place(4,14);                            /* estacas */
 phase=0;map_paid=0;map_armed=0;timer_no=300;msg_id=1;
 prev_dirs=0;prev_fire=1;prev_fire_key=1;
 sync_score();draw_map();sfx_flag();
}
static void setup_game(void){
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 score=0;end_reason=0;level_idx=1;moves=0;kills=0;
 slimes=0;piles=0;stairs_found=0;map_views=0;
 treasure_found=0;
 stakes=skill_mode==1?12:(skill_mode==2?9:6);
 game_state=2;setup_level();
}
static void game_over(int won){
 treasure_found=won;end_reason=won?2:1;game_state=5;phase=2;
 sync_score();draw_game_over();
 if(won)sfx_fanfare();else sfx_bad();
}
static void wake_drac(void){
 drac_awake=1;
 drac_x=px<19?px+1:px-1;drac_y=py;
 set_msg(11);sfx_boom();
}
static void enter_cell(void){
 int v=vault[idx(px,py)];
 current_cell=v;
 if(!seen[idx(px,py)]){seen[idx(px,py)]=1;explored++;}
 if(v==1||v==2||v==3){
  int cost=v==2?2:1;
  if(stakes<cost){sync_score();draw_vault();set_msg(10);timer_no=40;phase=2;return;}
  stakes-=cost;vault[idx(px,py)]=0;
  if(v==3){slimes++;score+=50;set_msg(5);}
  else{kills++;score+=(unsigned int)(v==2?200:100);set_msg(v==2?4:3);}
  sfx_ok();
 }else if(v==4){
  stakes+=5;piles++;score+=25;vault[idx(px,py)]=0;set_msg(6);sfx_flag();
 }else if(v==5){
  stairs_found++;score+=500;stakes+=5;set_msg(7);sfx_fanfare();
  level_idx++;sync_score();setup_level();return;
 }else if(v==6){
  score+=5000;set_msg(8);sync_score();draw_vault();
  timer_no=40;phase=2;treasure_found=1;return;
 }else set_msg(2);
 sync_score();draw_vault();
}
static void try_move(int dx,int dy){
 int nx=px+dx,ny=py+dy,ox=px,oy=py;
 if(nx<0||nx>19||ny<0||ny>14){set_msg(9);sfx_bad();return;}
 if(vault[idx(nx,ny)]==7){set_msg(9);sfx_bad();return;}
 moves++;
 if(drac_awake&&nx==drac_x&&ny==drac_y){
  if(stakes<3){px=nx;py=ny;current_cell=0;sync_score();draw_vault();set_msg(10);timer_no=40;phase=2;return;}
  stakes-=3;score+=300;px=nx;py=ny;
  drac_x=ox;drac_y=oy;   /* renasce onde o jogador estava */
  if(vault[idx(drac_x,drac_y)]==4)vault[idx(drac_x,drac_y)]=0;
  sync_score();draw_vault();set_msg(12);sfx_boom();return;
 }
 px=nx;py=ny;
 enter_cell();
 if(phase!=1)return;
 if(!drac_awake&&moves>=180)wake_drac();
 else if(drac_awake){
  drac_x=ox;drac_y=oy;   /* segue para a cripta anterior */
  if(vault[idx(drac_x,drac_y)]==4)vault[idx(drac_x,drac_y)]=0;
  header_cache=-30000;draw_header();
 }
 sync_score();
}
static void play_frame(int input){
 int dirs,edge,fire,fire_edge;
 fire=control_joystick_mode?(input&MOVE_FIRE)!=0:input_fire_key;
 fire_edge=fire&&!prev_fire;prev_fire=fire;
 if(phase==2){
  if(timer_no>0){timer_no--;return;}
  game_over(treasure_found);return;
 }
 if(phase==0){
  if(timer_no>0)timer_no--;
  if(!fire)map_armed=1;
  if((fire_edge&&map_armed)||timer_no==0){
   phase=1;prev_dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);
   if(current_cell==0&&msg_id==1)msg_id=2;
   draw_vault();
  }
  return;
 }
 if(fire_edge){
  if(stakes>=2){
   stakes-=2;map_views++;map_paid=1;map_armed=0;phase=0;timer_no=180;
   msg_id=13;sync_score();draw_map();sfx_flag();
  }else{set_msg(9);sfx_bad();}
  return;
 }
 dirs=input&(MOVE_UP|MOVE_DOWN);
 if(control_joystick_mode){
  if(input&MOVE_LEFT)dirs|=MOVE_LEFT;
  if(input&MOVE_RIGHT)dirs|=MOVE_RIGHT;
 }else{
  if(held_o)dirs|=MOVE_LEFT;
  if(held_p)dirs|=MOVE_RIGHT;
 }
 edge=dirs&~prev_dirs;prev_dirs=dirs;
 if(edge&MOVE_LEFT)try_move(-1,0);
 else if(edge&MOVE_RIGHT)try_move(1,0);
 else if(edge&MOVE_UP)try_move(0,-1);
 else if(edge&MOVE_DOWN)try_move(0,1);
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
    lives = 12;
    dots_left = 300;
    air_left = 12;
    px=0;py=0;stakes=12;level_idx=1;phase=0;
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
