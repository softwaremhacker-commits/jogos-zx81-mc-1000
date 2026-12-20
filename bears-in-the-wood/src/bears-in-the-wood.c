/*
 * BEARS IN THE WOOD ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era Final Fight, mas as
 * descricoes publicas NAO confirmam edicao ZX81 dele
 * (Capcom, 1989, arcade; conversoes caseiras de 1991
 * para ZX Spectrum, Amiga, CPC, ST, C64 e consoles -
 * sem ZX81). Substituto escolhido: Bears in the Wood,
 * classico original da Unicorn Micro Systems
 * confirmado em descricoes publicas para o ZX81 16K,
 * slug bears-in-the-wood livre no repositorio e na
 * sequencia 54 (sem repetir Renegade, Target Renegade
 * e Double Dragon).
 * Regras nas descricoes publicas: a mae ursa guia os
 * filhotes pela floresta-maze de arvores ate a
 * caverna, recolhendo mel das colmeias; os filhotes
 * se perdem e viram presa dos cacadores que vagueiam
 * pela floresta, e a mae deve ataca-los; na caverna
 * enche os potes com o mel recolhido e, abrindo a
 * porta dos fundos depois de encher todos, ganha um
 * filhote extra; pontos pelo tempo de sobrevivencia,
 * niveis de habilidade e placar de recordes.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes; nenhuma ROM baixada, nenhum
 * codigo, desenho ou som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 54 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * proprio), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (celulas da mae,
 * filhotes, cacadores e painel), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). CG6
 * 128x192 CSS=0 $80=$98, fiel RG6/HGR -DMONO
 * $80=$9E, SG6 -DSG6 64x48 $80=$60 (A/S global, sem
 * mistura texto+blocos; placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas em C/sccz80.
 */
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
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#else
/* CG6: floresta verde, ursa amarela, cacador azul */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   2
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
static int input_fire_key;
static unsigned int ev_prev;
static int ev_char;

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


/* ---------------- o jogo ----------------------------------------
 * Bears in the Wood (ZX81 16K, Unicorn Micro Systems):
 * mae ursa guia os filhotes pela floresta-maze de
 * arvores recolhendo mel das colmeias ate a caverna;
 * cacadores vagueiam atras dos filhotes perdidos e a
 * mae os ataca carregando; na caverna enche os potes
 * de mel e, abrindo a porta dos fundos, ganha um
 * filhote extra; pontos pelo tempo de sobrevivencia.
 * Adaptacoes numericas proprias declaradas no README
 * (6 potes, 3 filhotes iniciais, 3 vidas, tempo por
 * rodada, valores de pontos e velocidades). */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int phase;        /* 0 floresta 1 potes 2 porta */
int bear_x, bear_y, face_x, face_y;
int cubs_alive, cubs_saved, honey, honey_need;
int pots_filled, mauled, time_left, hunters_active;
int charge_timer, invuln_timer, end_reason;
int rounds_done, doors_opened, hives_left, charges;
int cub_x[5], cub_y[5];
int hunter_x[4], hunter_y[4], hunter_stun[4];
static int prev_input, step_timer, hunter_timer;
static int sec_timer, header_cache, msg_cache;
static unsigned int rng_state;
static char map_cells[11][17];
static int hist_x[96], hist_y[96], hist_n;

static const char *map_row(int y)
{
    if (y == 0) return "################";
    if (y == 1) return "#....#.....H...#";
    if (y == 2) return "#.##.#.###.###.#";
    if (y == 3) return "#.#..H.#...#...#";
    if (y == 4) return "#.#.####.#.#H#.#";
    if (y == 5) return "#...H....#.....C";
    if (y == 6) return "#.####.#.#####.#";
    if (y == 7) return "#....#.#..H..#.#";
    if (y == 8) return "#.##.#.#####.#H#";
    if (y == 9) return "#H...#.......#.#";
    return "################";
}

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    level_no = skill_mode;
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

static void rect_log(int x, int y, int w, int h,
                     unsigned char c)
{
#ifdef SG6
    int ew = (w + 1) / 2;
    int eh = (h + 3) / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

/* ---------------- desenho -------------------------------------- */

static void draw_header(void)
{
    char buf[48];
    int code = (int)score + honey * 131 + cubs_alive * 17
        + time_left * 7 + lives * 1009 + round_no * 31
        + pots_filled * 101;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "MEL", honey);
    scat(buf, "/");
    pair(buf, "", honey_need);
    pair(buf, " FIL", cubs_alive);
    pair(buf, " T", time_left);
    text_at(1, buf, C_TXT);
#else
    pair(buf, "PTS ", (int)score);
    pair(buf, " MEL ", honey);
    scat(buf, "/");
    pair(buf, "", honey_need);
    pair(buf, " FIL ", cubs_alive);
    pair(buf, " T ", time_left);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VIDAS ", lives);
    pair(buf, " RODADA ", round_no);
    pair(buf, " NIVEL ", skill_mode);
    pair(buf, " CAC ", hunters_active);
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
    if (msg_id == 1) s = "MEL RECOLHIDO!";
    else if (msg_id == 2) s = "FALTA MEL";
    else if (msg_id == 3) s = "CACADOR ATACADO!";
    else if (msg_id == 4) s = "FILHOTE PERDIDO!";
    else if (msg_id == 5) s = "MAE FERIDA!";
    else if (msg_id == 6) s = "ENCHA O POTE";
    else if (msg_id == 7) s = "ABRA A PORTA";
    else if (msg_id == 8) s = "CAVERNA DIREITA";
    else s = "PEGUE MEL E FUJA";
#else
    if (msg_id == 1) s = "MEL RECOLHIDO!";
    else if (msg_id == 2) s = "FALTA MEL P/ CAVERNA";
    else if (msg_id == 3) s = "CACADOR ATACADO!";
    else if (msg_id == 4) s = "FILHOTE PERDIDO!";
    else if (msg_id == 5) s = "A MAE FOI FERIDA!";
    else if (msg_id == 6) s = "M FOGO ENCHE O POTE";
    else if (msg_id == 7) s = "M FOGO ABRE A PORTA";
    else if (msg_id == 8) s = "CAVERNA A DIREITA";
    else s = "RECOLHA MEL E FUJA";
#endif
#ifdef SG6
    text_at(45, s, C_ACC);
#else
    small_text_at(182, s, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_bear_shape(int px, int py, int big)
{
    if (big) {
        rect_log(px + 1, py + 4, 6, 7, C_TXT);   /* corpo */
        rect_log(px + 2, py + 1, 4, 4, C_TXT);   /* cabeca */
        rect_log(px + 1, py, 2, 2, C_ACC);       /* orelhas */
        rect_log(px + 5, py, 2, 2, C_ACC);
        rect_log(px + 3, py + 3, 2, 2, C_ACC);   /* focinho */
        rect_log(px + 1, py + 11, 2, 3, C_ACC);  /* patas */
        rect_log(px + 5, py + 11, 2, 3, C_ACC);
    } else {
        rect_log(px + 2, py + 6, 4, 5, C_TXT);
        rect_log(px + 2, py + 3, 4, 3, C_TXT);
        rect_log(px + 2, py + 2, 1, 1, C_ACC);
        rect_log(px + 5, py + 2, 1, 1, C_ACC);
        rect_log(px + 2, py + 11, 1, 2, C_ACC);
        rect_log(px + 5, py + 11, 1, 2, C_ACC);
    }
}

static void draw_hunter_shape(int px, int py)
{
    rect_log(px + 1, py, 6, 2, C_ACC);           /* chapeu */
    rect_log(px + 2, py + 2, 4, 3, C_SKIN);      /* rosto */
    rect_log(px + 2, py + 5, 4, 6, C_GHOST);     /* casaco */
    rect_log(px + 6, py + 5, 2, 2, C_ACC);       /* espingarda */
    rect_log(px + 2, py + 11, 1, 3, C_GHOST);
    rect_log(px + 5, py + 11, 1, 3, C_GHOST);
}

static void draw_cell(int x, int y)
{
    int px = x * 8;
    int py = 24 + y * 14;
    int i;
    char c = map_cells[y][x];
    rect_log(px, py, 8, 14, C_BG);
    if (c == '#') {                              /* arvore */
        rect_log(px + 1, py, 6, 8, C_GHOST);
        rect_log(px, py + 3, 8, 4, C_GHOST);
        rect_log(px + 3, py + 8, 2, 6, C_ACC);
    } else if (c == 'H') {                       /* colmeia */
        rect_log(px + 3, py, 2, 3, C_ACC);
        rect_log(px + 1, py + 3, 6, 8, C_TXT);
        rect_log(px + 1, py + 5, 6, 1, C_ACC);
        rect_log(px + 1, py + 8, 6, 1, C_ACC);
        rect_log(px + 3, py + 11, 2, 3, C_ACC);
    } else if (c == 'C') {                       /* caverna */
        rect_log(px, py, 8, 14, C_GHOST);
        rect_log(px + 1, py + 3, 6, 11, C_BG);
        rect_log(px + 2, py + 5, 4, 9, C_ACC);
    }
    for (i = 0; i < cubs_alive; i++)
        if (cub_x[i] == x && cub_y[i] == y)
            draw_bear_shape(px, py, 0);
    for (i = 0; i < hunters_active; i++)
        if (hunter_x[i] == x && hunter_y[i] == y)
            draw_hunter_shape(px, py);
    if (bear_x == x && bear_y == y)
        draw_bear_shape(px, py, 1);
}

static void draw_forest(void)
{
    int x, y;
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    sync_score();
    draw_header();
    for (y = 0; y < 11; y++)
        for (x = 0; x < 16; x++)
            draw_cell(x, y);
    draw_msg();
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 16, C_BG);
    for (i = 0; i < 6; i++) {
        rect_el(2 + i * 11, 2, 5, 6, C_GHOST);
        rect_el(4 + i * 11, 8, 1, 4, C_ACC);
    }
    rect_el(0, 13, 64, 3, C_GHOST);
    draw_bear_shape(40, 36, 1);
    draw_bear_shape(56, 40, 0);
    draw_hunter_shape(88, 36);
#else
    rect(0, 0, 128, 64, C_BG);
    for (i = 0; i < 6; i++) {
        rect(4 + i * 21, 6, 12, 26, C_GHOST);
        rect(8 + i * 21, 32, 4, 16, C_ACC);
    }
    rect(0, 52, 128, 12, C_GHOST);
    rect(52, 14, 24, 38, C_BG);                  /* boca */
    rect(58, 22, 12, 30, C_ACC);
    /* ursa e filhote grandes (formas proprias) */
    rect(16, 34, 18, 14, C_TXT);
    rect(28, 26, 10, 10, C_TXT);
    rect(28, 23, 4, 4, C_ACC);
    rect(35, 23, 4, 4, C_ACC);
    rect(18, 48, 4, 6, C_ACC);
    rect(28, 48, 4, 6, C_ACC);
    rect(40, 40, 10, 8, C_TXT);
    rect(46, 34, 6, 6, C_TXT);
    rect(96, 30, 8, 18, C_GHOST);                /* cacador */
    rect(94, 24, 12, 4, C_ACC);
    rect(97, 48, 3, 7, C_GHOST);
    rect(102, 48, 3, 7, C_GHOST);
#endif
}

static void draw_cave(void)
{
    char buf[28];
    int i;
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    draw_scene();
    panel_line(4, "DENTRO DA CAVERNA", C_ACC);
    for (i = 0; i < honey_need; i++) {
        int px = 16 + i * 16;
        unsigned char c = i < pots_filled ? C_TXT : C_GHOST;
#ifdef SG6
        rect_el(px / 2, 22, 5, 4, c);
        rect_el(px / 2 + 1, 21, 3, 1, C_ACC);
#else
#ifdef MONO
        rect(px, 88, 12, 16, 0);
        if (i >= pots_filled)
            rect(px + 2, 90, 8, 12, 1);
#else
        rect(px, 88, 12, 16, c);
#endif
        rect(px + 2, 84, 8, 4, C_ACC);
        if (i < pots_filled)
            rect(px + 2, 92, 8, 3, C_ACC);
#endif
    }
    buf[0] = 0;
    pair(buf, "POTES ", pots_filled);
    scat(buf, "/");
    pair(buf, "", honey_need);
    pair(buf, " MEL ", honey);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FILHOTES SALVOS ", cubs_saved);
    panel_line(9, buf, C_TXT);
    if (phase == 1)
        panel_line(10, "M ENCHE CADA POTE", C_ACC);
    else
        panel_line(10, "PORTA DOS FUNDOS!", C_ACC);
    panel_line(11, "FILHOTE EXTRA LA", C_TXT);
    draw_header();
    draw_msg();
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "BEARS IN WOOD", "SALVE FILHOTES",
        "PEGUE 6 DE MEL", "A NIVEL H AJUDA",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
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
    static const char *const ls[12] = {
        "AJUDA", "GUIE A MAE URSO",
        "FILHOTES SEGUEM", "PEGUE MEL NAS",
        "COLMEIAS: 6", "LEVE A CAVERNA",
        "CACADOR PERSEGUE", "FOGO CARREGA NELE",
        "ENCHA OS POTES", "ABRA A PORTA",
        "O K A L E M", "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    draw_scene();
    if (end_reason == 1) {
        panel_line(4, "SEM FILHOTES!", C_ACC);
        panel_line(5, "CACADORES VENCEM", C_TXT);
    } else if (end_reason == 2) {
        panel_line(4, "A MAE CAIU!", C_ACC);
        panel_line(5, "FLORESTA SEM ELA", C_TXT);
    } else {
        panel_line(4, "TEMPO ESGOTADO", C_ACC);
        panel_line(5, "A NOITE CHEGOU", C_TXT);
    }
    buf[0] = 0;
    pair(buf, "RODADAS ", rounds_done);
    pair(buf, " SALVOS ", cubs_saved);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CACADORES ", mauled);
    pair(buf, " PORTAS ", doors_opened);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- fluxo ---------------------------------------- */

static void update_cubs(void)
{
    int i, idx;
    for (i = 0; i < 5; i++) {
        idx = hist_n - 1 - 3 * (i + 1);
        if (idx < 0) idx = 0;
        cub_x[i] = hist_x[idx % 96];
        cub_y[i] = hist_y[idx % 96];
    }
}

static void setup_round(void)
{
    int x, y, i;
    static const int sx[4] = {14, 14, 1, 1};
    static const int sy[4] = {1, 9, 1, 9};
    honey = 0;
    honey_need = 6;
    pots_filled = 0;
    phase = 0;
    end_reason = 0;
    charge_timer = 0;
    invuln_timer = 0;
    step_timer = 0;
    hunter_timer = 0;
    sec_timer = 0;
    prev_input = 0;
    bear_x = 2;
    bear_y = 5;
    face_x = 1;
    face_y = 0;
    hives_left = 0;
    for (y = 0; y < 11; y++) {
        const char *r = map_row(y);
        for (x = 0; x < 16; x++) {
            map_cells[y][x] = r[x];
            if (r[x] == 'H') hives_left++;
        }
        map_cells[y][16] = 0;
    }
    hunters_active = 1 + skill_mode + round_no - 1;
    if (hunters_active > 4) hunters_active = 4;
    for (i = 0; i < 4; i++) {
        hunter_x[i] = sx[i];
        hunter_y[i] = sy[i];
        hunter_stun[i] = 0;
    }
    time_left = 95 - skill_mode * 10 - (round_no - 1) * 5;
    if (time_left < 45) time_left = 45;
    hist_n = 0;
    for (i = 0; i < 24; i++) {
        hist_x[hist_n % 96] = bear_x;
        hist_y[hist_n % 96] = bear_y;
        hist_n++;
    }
    update_cubs();
    msg_id = 8;
    sync_score();
}

static void setup_game(void)
{
    games++;
    score = 0;
    round_no = 1;
    rounds_done = 0;
    lives = 3;
    cubs_alive = 3;
    cubs_saved = 0;
    mauled = 0;
    doors_opened = 0;
    charges = 0;
    game_state = 2;
    setup_round();
    draw_forest();
    sfx_flag();
}

static void game_over(int reason)
{
    end_reason = reason;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_boom();
}

static void maul_hunter(int i)
{
    static const int sx[4] = {14, 14, 1, 1};
    static const int sy[4] = {1, 9, 1, 9};
    int ox = hunter_x[i], oy = hunter_y[i];
    mauled++;
    score += 200;
    hunter_x[i] = sx[i];
    hunter_y[i] = sy[i];
    hunter_stun[i] = 150;
    draw_cell(ox, oy);
    draw_cell(hunter_x[i], hunter_y[i]);
    set_msg(3);
    sync_score();
    draw_header();
    sfx_ok();
}

static void mother_hit(int i)
{
    if (invuln_timer > 0)
        return;
    lives--;
    invuln_timer = 120;
    hunter_stun[i] = 120;
    time_left -= 5;
    if (time_left < 0) time_left = 0;
    set_msg(5);
    sync_score();
    draw_header();
    sfx_bad();
    if (lives <= 0)
        game_over(2);
}

static void cub_caught(int i)
{
    int ox = cub_x[cubs_alive - 1];
    int oy = cub_y[cubs_alive - 1];
    cubs_alive--;
    hunter_stun[i] = 150;
    set_msg(4);
    update_cubs();
    draw_cell(ox, oy);
    sync_score();
    draw_header();
    sfx_boom();
    if (cubs_alive <= 0)
        game_over(1);
}

static void enter_cave(void)
{
    phase = 1;
    cubs_saved = cubs_alive;
    score += cubs_alive * 300 + time_left * 5;
    msg_id = 6;
    sync_score();
    draw_cave();
    sfx_fanfare();
}

static void bear_step(int dx, int dy)
{
    int nx = bear_x + dx;
    int ny = bear_y + dy;
    int ox = bear_x, oy = bear_y;
    int i;
    char c;
    face_x = dx;
    face_y = dy;
    if (nx < 0 || ny < 0 || nx >= 16 || ny >= 11)
        return;
    c = map_cells[ny][nx];
    if (c == '#')
        return;
    if (c == 'C' && honey < honey_need) {
        set_msg(2);
        return;
    }
    for (i = 0; i < hunters_active; i++) {
        if (hunter_x[i] == nx && hunter_y[i] == ny) {
            if (charge_timer > 0)
                maul_hunter(i);
            else {
                mother_hit(i);
                return;
            }
        }
    }
    bear_x = nx;
    bear_y = ny;
    hist_x[hist_n % 96] = bear_x;
    hist_y[hist_n % 96] = bear_y;
    hist_n++;
    {
        int px[6], py[6];
        for (i = 0; i < cubs_alive; i++) {
            px[i] = cub_x[i];
            py[i] = cub_y[i];
        }
        update_cubs();
        draw_cell(ox, oy);
        for (i = 0; i < cubs_alive; i++) {
            draw_cell(px[i], py[i]);
            draw_cell(cub_x[i], cub_y[i]);
        }
        draw_cell(bear_x, bear_y);
    }
    if (c == 'H') {
        map_cells[ny][nx] = '.';
        hives_left--;
        honey++;
        score += 50;
        set_msg(1);
        draw_cell(nx, ny);
        sync_score();
        draw_header();
        sfx_ok();
    }
    if (c == 'C')
        enter_cave();
}

static int hunter_can(int x, int y)
{
    char c;
    if (x < 0 || y < 0 || x >= 16 || y >= 11)
        return 0;
    c = map_cells[y][x];
    if (c == '#' || c == 'C')
        return 0;
    return 1;
}

static void hunter_step_one(int i)
{
    int tx, ty, dx, dy, ox, oy, j;
    if (hunter_stun[i] > 0) {
        hunter_stun[i] -= 30;
        return;
    }
    if (cubs_alive > 0) {
        tx = cub_x[cubs_alive - 1];
        ty = cub_y[cubs_alive - 1];
    } else {
        tx = bear_x;
        ty = bear_y;
    }
    dx = 0;
    dy = 0;
    if (tx > hunter_x[i]) dx = 1;
    else if (tx < hunter_x[i]) dx = -1;
    if (ty > hunter_y[i]) dy = 1;
    else if (ty < hunter_y[i]) dy = -1;
    /* eixo maior primeiro, depois o outro */
    ox = hunter_x[i];
    oy = hunter_y[i];
    if ((tx - ox) * (tx - ox) >= (ty - oy) * (ty - oy)) {
        if (dx != 0 && hunter_can(ox + dx, oy))
            hunter_x[i] = ox + dx;
        else if (dy != 0 && hunter_can(ox, oy + dy))
            hunter_y[i] = oy + dy;
    } else {
        if (dy != 0 && hunter_can(ox, oy + dy))
            hunter_y[i] = oy + dy;
        else if (dx != 0 && hunter_can(ox + dx, oy))
            hunter_x[i] = ox + dx;
    }
    draw_cell(ox, oy);
    draw_cell(hunter_x[i], hunter_y[i]);
    for (j = 0; j < cubs_alive; j++) {
        if (hunter_x[i] == cub_x[j]
            && hunter_y[i] == cub_y[j]) {
            cub_caught(i);
            return;
        }
    }
    if (hunter_x[i] == bear_x && hunter_y[i] == bear_y) {
        if (charge_timer > 0)
            maul_hunter(i);
        else
            mother_hit(i);
        return;
    }
}

static void play_frame(int input)
{
    int dirs = input & (MOVE_UP | MOVE_DOWN
                        | MOVE_LEFT | MOVE_RIGHT);
    int fire_edge = 0;
    int i;
    if (!control_joystick_mode) {
        if (held_o) dirs |= MOVE_UP;
        if (held_k || held_s) dirs |= MOVE_DOWN;
        if (held_a) dirs |= MOVE_LEFT;
        if (held_l || held_p) dirs |= MOVE_RIGHT;
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == '[')
            fire_edge = 1;
    }
    if ((input & MOVE_FIRE) && !(prev_input & MOVE_FIRE))
        fire_edge = 1;

    if (phase == 1) {
        if (fire_edge && honey > 0) {
            honey--;
            pots_filled++;
            score += 100;
            if (pots_filled >= honey_need) {
                phase = 2;
                msg_id = 7;
            }
            sync_score();
            draw_cave();
            sfx_ok();
        }
        prev_input = dirs | (input & MOVE_FIRE);
        return;
    }
    if (phase == 2) {
        if (fire_edge) {
            doors_opened++;
            rounds_done++;
            if (cubs_alive < 5)
                cubs_alive++;
            score += 250;
            round_no++;
            setup_round();
            draw_forest();
            sfx_fanfare();
        }
        prev_input = dirs | (input & MOVE_FIRE);
        return;
    }

    if (fire_edge) {
        charge_timer = 24;
        charges++;
        sfx_flag();
        for (i = 0; i < hunters_active; i++) {
            int d = hunter_x[i] - bear_x;
            int e = hunter_y[i] - bear_y;
            if (d < 0) d = -d;
            if (e < 0) e = -e;
            if (d + e <= 1)
                maul_hunter(i);
        }
    }
    if (charge_timer > 0) charge_timer--;
    if (invuln_timer > 0) invuln_timer--;

    step_timer++;
    if (step_timer >= (charge_timer > 0 ? 3 : 6)) {
        step_timer = 0;
        if (dirs & MOVE_UP) bear_step(0, -1);
        else if (dirs & MOVE_DOWN) bear_step(0, 1);
        else if (dirs & MOVE_LEFT) bear_step(-1, 0);
        else if (dirs & MOVE_RIGHT) bear_step(1, 0);
        if (game_state != 2 || phase != 0) {
            prev_input = dirs | (input & MOVE_FIRE);
            return;
        }
    }

    hunter_timer++;
    if (hunter_timer >= 46 - skill_mode * 4
            - (round_no - 1) * 2) {
        hunter_timer = 0;
        for (i = 0; i < hunters_active; i++) {
            hunter_step_one(i);
            if (game_state != 2)
                break;
        }
        if (game_state != 2) {
            prev_input = dirs | (input & MOVE_FIRE);
            return;
        }
    }

    sec_timer++;
    if (sec_timer >= 30) {
        sec_timer = 0;
        time_left--;
        score++;                 /* pontos de sobrevivencia */
        sync_score();
        draw_header();
        if (time_left <= 0) {
            game_over(3);
            prev_input = dirs | (input & MOVE_FIRE);
            return;
        }
    }
    prev_input = dirs | (input & MOVE_FIRE);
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
    rounds_done = 0;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    lives = 3;
    cubs_alive = 3;
    cubs_saved = 0;
    mauled = 0;
    doors_opened = 0;
    charges = 0;
    setup_round();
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
                setup_round();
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
