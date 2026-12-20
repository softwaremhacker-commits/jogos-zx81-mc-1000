/*
 * PAC-MAN ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * "Pacman" (2014, Paul Farrow, ZX81 16K) consta do
 * catalogo publico de software Sinclair; a pagina do
 * autor descreve a versao de ROM de 8K (originalmente
 * chamada "ZX81 Pacman", roda no ZX81) e as regras:
 * labirinto 24x31, comer todos os pontos (1 pt),
 * quatro fantasmas perseguindo, tres vidas, quatro
 * pilulas de poder nos cantos (10 pts) que invertem a
 * caca por um tempo (fantasma 100/200/400/800, olhos
 * voltam a jaula), bonus em dinheiro abaixo da jaula
 * por pouco tempo ($ 30, libra 50, ? aleatorio),
 * tuneis laterais, vida extra a cada 10000, vitoria
 * aos 100000 e, limpo o labirinto, novo labirinto
 * igual com pilula mais curta. Edicao distinta de
 * Byte-Man, Puckman, Gobbleman e Monster Muncher, ja
 * convertidos neste conjunto. Recriacao original em C
 * (z88dk, +mc1000); nenhuma ROM baixada, nenhum
 * codigo, desenho, som ou labirinto do original
 * copiado - o labirinto e proprio desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 40 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so as casas que
 * mudam), quem comeca escolhe teclado/joystick (Q e
 * baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas.
 *
 * Adaptacoes declaradas: labirinto proprio 19x17
 * (a tela do MC-1000 nao comporta 24x31 legivel nos
 * tres modos), movimento casa a casa com direcao
 * enfileirada, fantasmas com alvos proprios por
 * personalidade, bonus apos 60 pontos comidos,
 * libra desenhada como # e placar em long (100000).
 */
#include <stdint.h>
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
#define C_WALL    2
#define C_DOT     2
#define C_PAC     1
#define C_GHOST   3
#define C_FRIGHT  0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#elif defined(MONO)
#define C_BG      1
#define C_WALL    0
#define C_DOT     0
#define C_PAC     0
#define C_GHOST   0
#define C_FRIGHT  1
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#else
#define C_BG      2
#define C_WALL    0
#define C_DOT     1
#define C_PAC     1
#define C_GHOST   3
#define C_FRIGHT  0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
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

static void rect(int x, int y, int w, int h, unsigned char c)
{
    if (w <= 0 || h <= 0 || x < 0 || y < 0 || x >= 128 || y >= 192)
        return;
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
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
    ld      (hl), 0xAA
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
    if (value < 0) {
        dst[j++] = '-';
        value = -value;
    }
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
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {0,2,0,2,0},
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {3,6,2,3,6},
    {3,4,7,4,7},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/$#";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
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
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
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
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;

static void poll_input(void)
{
    int r, c;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (c = 0; c < 6 && !ev_char; c++)
        for (r = 0; r < 8; r++)
            if ((rows_now[r] & (1 << c))
                && !(rows_prev[r] & (1 << c))) {
                if (c < 4)
                    ev_char = '@' + c * 8 + r;
                else if (c == 4)
                    ev_char = '0' + r;
                else if (r < 2)
                    ev_char = '8' + r;
                break;
            }
    for (r = 0; r < 8; r++)
        rows_prev[r] = rows_now[r];
}

static void input_reset(void)
{
    int r;
    for (r = 0; r < 8; r++) {
        rows_now[r] = 0;
        rows_prev[r] = 0;
    }
    ev_char = 0;
}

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
    if (!control_joystick_mode) {
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;   /* O */
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;  /* P */
        if (scan_line(0xDF) & 0x02) {                     /* M */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFD) & 0x01) input |= MOVE_DOWN; /* A */
        if (scan_line(0xEF) & 0x08) {        /* espaco */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xFE) & 0x10) input |= MOVE_UP;
        if (scan_line(0xDF) & 0x20) input |= MOVE_DOWN;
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
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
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

static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* pilula */
    {128,5,96,5,64,5,48,12},            /* fanfarra */
    {64,3,96,3,192,6,255,4}             /* grave */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i] * 2, 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 4) {
        ay_noise(12, 8);
        beep(510, 9, 3);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)

/* ---------------- o jogo ----------------------------------------
 * Pac-Man: comer todos os pontos do labirinto fugindo
 * de quatro fantasmas; pilula de poder nos cantos
 * inverte a caca por um tempo (100/200/400/800, olhos
 * voltam a jaula); bonus em dinheiro abaixo da jaula
 * por pouco tempo; tuneis laterais; tres vidas, vida
 * extra a cada 10000, vitoria aos 100000; limpo o
 * labirinto, novo igual com pilula mais curta. */

#define MW 19
#define MH 17
#define MCELLS 323

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
long score, hi_score;
int level, lives, games, frame_no, msg_id, banner_id;
int dots_left, dots_eaten, power_timer, ghost_chain;
int pac_x, pac_y, pac_dir, pac_want;
int pac_prev_x, pac_prev_y;
int bonus_active, bonus_kind, freeze_timer, freeze_kind;
int ghost_x[4], ghost_y[4], ghost_dir[4], ghost_mode[4];
/* ghost_mode: 0 jaula 1 saindo 2 caca 3 olhos */
unsigned char grid[MCELLS]; /* 0 vazio 1 parede 2 ponto 3 pilula 4 porta */
static int ghost_wait[4];
static int pac_timer, ghost_timer, banner_timer;
static int ignore_fire, extra_life_at;
static unsigned int rng_state;
static int bonus_timer, bonus_shown;
static int board_drawing;

static const char *maze_data =
    "###################"
    "#o.......#.......o#"
    "#.##.###.#.###.##.#"
    "#.................#"
    "#.##.#.#####.#.##.#"
    "#....#...#...#....#"
    "####.#.......#.####"
    "####.#.##-##.#.####"
    "       #GGG#       "
    "####.#.#####.#.####"
    "####.#.......#.####"
    "#........#........#"
    "#.##.###.#.###.##.#"
    "#o.#.....P.....#.o#"
    "##.#.#.#####.#.#.##"
    "#....#...#...#....#"
    "###################";

static const int dir_dx[4] = { 1, -1, 0, 0 };  /* 0 dir 1 esq 2 baixo 3 cima */
static const int dir_dy[4] = { 0, 0, 1, -1 };
static const int dir_rev[4] = { 1, 0, 3, 2 };

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void add_score(int pts)
{
    score += pts;
    if (score >= 10000L * extra_life_at) {
        extra_life_at++;
        lives++;
        msg_id = 40;
        sfx_fanfare();
    }
    sync_score();
}

static void num_long(char *dst, long value)
{
    char tmp[12];
    int i = 0, j = 0;
    if (value == 0)
        tmp[i++] = '0';
    while (value > 0) {
        tmp[i++] = (char)('0' + (int)(value % 10));
        value /= 10;
    }
    while (i > 0)
        dst[j++] = tmp[--i];
    dst[j] = 0;
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static int cell_idx(int x, int y)
{
    return y * MW + x;
}

static int walkable(int x, int y, int ghost)
{
    unsigned char g;
    if (y == 8 && (x < 0 || x >= MW))
        return 1;                       /* tunel */
    if (x < 0 || y < 0 || x >= MW || y >= MH)
        return 0;
    g = grid[cell_idx(x, y)];
    if (g == 1)
        return 0;
    if (g == 4)
        return ghost;                   /* porta: so fantasma */
    return 1;
}

/* desenho de uma casa (incremental: so ela muda) */
static void draw_cell(int cx, int cy)
{
    int g, i, ghost_here;
    if (cx < 0 || cy < 0 || cx >= MW || cy >= MH)
        return;
    g = grid[cell_idx(cx, cy)];
    ghost_here = -1;
    for (i = 0; i < 4; i++)
        if (ghost_x[i] == cx && ghost_y[i] == cy)
            ghost_here = i;
    if (board_drawing && g == 0 && ghost_here < 0
        && !(cx == pac_x && cy == pac_y)
        && !(bonus_active && cx == 9 && cy == 10))
        return;                 /* clear_screen ja pintou */
#ifdef SG6
    {
        /* casa 2x2 elementos = 1 byte semigrafico:
         * uma cor por casa, sem vazar para a vizinha */
        int x = 12 + cx * 2;
        int y = 6 + cy * 2;
        rect_el(x, y, 2, 2, C_BG);
        if (g == 1) {
            rect_el(x, y, 2, 2, C_WALL);
            sg_plot_el(x + 1, y + 1, C_BG);
        } else if (g == 4) {
            rect_el(x, y, 2, 1, C_DANGER);
        } else if (g == 2) {
            sg_plot_el(x, y, C_DOT);
        } else if (g == 3) {
            if ((frame_no >> 3) & 1)
                rect_el(x, y, 2, 2, C_TXT);
        }
        if (bonus_active && cx == 9 && cy == 10)
            rect_el(x, y, 2, 2, C_DANGER);
        if (ghost_here >= 0) {
            unsigned char body = C_GHOST;
            if (ghost_mode[ghost_here] == 3)
                body = C_BG;
            else if (power_timer > 0)
                body = C_FRIGHT;
            rect_el(x, y, 2, 2, body);
            if (ghost_mode[ghost_here] == 3
                || power_timer > 0) {
                sg_plot_el(x, y, C_TXT);
                sg_plot_el(x + 1, y, C_TXT);
            } else {
                sg_plot_el(x, y, C_BG);
                sg_plot_el(x + 1, y, C_BG);
            }
        }
        if (cx == pac_x && cy == pac_y) {
            rect_el(x, y, 2, 2, C_PAC);
            if ((frame_no >> 2) & 1) {
                if (pac_dir == 0) sg_plot_el(x + 1, y, C_BG);
                else if (pac_dir == 1) sg_plot_el(x, y, C_BG);
                else if (pac_dir == 2) sg_plot_el(x, y + 1, C_BG);
                else sg_plot_el(x + 1, y + 1, C_BG);
            }
        }
    }
#else
    {
        int x = 7 + cx * 6;
        int y = 34 + cy * 6;
        rect(x, y, 6, 6, C_BG);
        if (g == 1) {
            rect(x, y, 6, 6, C_WALL);
            rect(x + 2, y + 2, 2, 2, C_BG);
        } else if (g == 4) {
            rect(x, y + 2, 6, 2, C_DANGER);
        } else if (g == 2) {
            rect(x + 2, y + 2, 2, 2, C_DOT);
        } else if (g == 3) {
            if ((frame_no >> 3) & 1)
                rect(x + 1, y + 1, 4, 4, C_DOT);
        }
        if (bonus_active && cx == 9 && cy == 10) {
            char b[2];
            b[0] = bonus_kind == 0 ? '$'
                 : bonus_kind == 1 ? '#' : '?';
            b[1] = 0;
            draw_text_xy(x + 1, y, b, C_DANGER, 1);
        }
        if (ghost_here >= 0) {
            unsigned char body = C_GHOST;
            unsigned char eye = C_BG;
            if (ghost_mode[ghost_here] == 3)
                body = C_BG;
            else if (power_timer > 0) {
                body = C_FRIGHT;
                eye = C_TXT;
            }
            if (ghost_mode[ghost_here] == 3)
                eye = C_TXT;
            rect(x + 1, y, 4, 1, body);
            rect(x, y + 1, 6, 5, body);
#ifdef MONO
            if (power_timer > 0
                && ghost_mode[ghost_here] == 2) {
                rect(x, y + 1, 6, 1, C_TXT);
                rect(x, y + 5, 6, 1, C_TXT);
                rect(x, y + 1, 1, 5, C_TXT);
                rect(x + 5, y + 1, 1, 5, C_TXT);
            }
#endif
            rect(x + 1, y + 2, 1, 2, eye);
            rect(x + 4, y + 2, 1, 2, eye);
        }
        if (cx == pac_x && cy == pac_y) {
            rect(x + 1, y, 4, 6, C_PAC);
            rect(x, y + 1, 6, 4, C_PAC);
            if ((frame_no >> 2) & 1) {
                if (pac_dir == 0)
                    rect(x + 4, y + 2, 2, 2, C_BG);
                else if (pac_dir == 1)
                    rect(x, y + 2, 2, 2, C_BG);
                else if (pac_dir == 2)
                    rect(x + 2, y + 4, 2, 2, C_BG);
                else
                    rect(x + 2, y, 2, 2, C_BG);
            }
            rect(x + 2, y + 1, 1, 1, C_BG);
        }
    }
#endif
}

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

static void redraw_around(int cx, int cy)
{
    draw_cell(cx, cy - 1);
    draw_cell(cx, cy + 1);
    draw_cell(cx, cy);
}

static void draw_header(void)
{
    char buf[24];
    char num[12];
    buf[0] = 0;
    scat(buf, "PTS ");
    num_long(num, score);
    scat(buf, num);
    pair(buf, " V", lives);
    pair(buf, " N", level);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "REC ");
    num_long(num, hi_score);
    scat(buf, num);
    pair(buf, " PONTOS ", dots_left);
    small_text_at(14, buf, C_ACC);
#endif
}

static const char *footer_cache;
static int footer_cache_mode;

static void draw_footer(void)
{
    const char *status;
    if (freeze_kind == 1)
        status = "PRONTO!";
    else if (freeze_kind == 2)
        status = "PEGARAM VOCE!";
    else if (freeze_kind == 3)
        status = "LABIRINTO LIMPO!";
    else if (power_timer > 0)
        status = "CACE FANTASMAS!";
    else if (bonus_active)
        status = "BONUS NA JAULA";
    else
        status = "COMA OS PONTOS";
    if (status == footer_cache
        && control_joystick_mode == footer_cache_mode
        && !board_drawing)
        return;
    footer_cache = status;
    footer_cache_mode = control_joystick_mode;
#ifdef SG6
    text_at(41, status, C_TXT);
    text_at(45, control_joystick_mode ? "JOYSTICK MOVE"
            : "I A O P MOVE", C_ACC);
#else
    text_at(142, status,
            freeze_kind == 2 ? C_DANGER : C_TXT);
    text_at(162, control_joystick_mode
            ? "JOYSTICK MOVE"
            : "I A O P MOVE", C_ACC);
#endif
}

static void draw_board(void)
{
    int x, y;
    clear_screen();
    draw_header();
    board_drawing = 1;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            draw_cell(x, y);
    board_drawing = 0;
    footer_cache = 0;
    draw_footer();
}

/* cena do titulo: comilao, pontos e fantasmas (proprio) */
static void draw_scene(void)
{
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    rect_el(4, 3, 10, 8, C_PAC);
    rect_el(11, 6, 4, 2, C_BG);
    sg_plot_el(20, 7, C_DOT);
    sg_plot_el(24, 7, C_DOT);
    sg_plot_el(28, 7, C_DOT);
    rect_el(34, 3, 8, 8, C_GHOST);
    rect_el(36, 5, 2, 3, C_BG);
    rect_el(40, 5, 2, 3, C_BG);
    rect_el(46, 3, 8, 8, C_FRIGHT);
    rect_el(48, 5, 2, 3, C_TXT);
    rect_el(52, 5, 2, 3, C_TXT);
    rect_el(0, 12, 64, 2, C_WALL);
#else
    rect(0, 0, 128, 64, C_BG);
    rect(8, 14, 34, 34, C_PAC);
    rect(28, 28, 16, 7, C_BG);
    rect(20, 22, 4, 4, C_BG);
    rect(52, 30, 4, 4, C_DOT);
    rect(62, 30, 4, 4, C_DOT);
    rect(72, 30, 4, 4, C_DOT);
    rect(84, 16, 16, 30, C_GHOST);
    rect(86, 24, 3, 6, C_BG);
    rect(93, 24, 3, 6, C_BG);
    rect(84, 46, 5, 4, C_GHOST);
    rect(95, 46, 5, 4, C_GHOST);
    rect(106, 16, 16, 30, C_FRIGHT);
    rect(108, 24, 3, 6, C_TXT);
    rect(115, 24, 3, 6, C_TXT);
    rect(106, 46, 5, 4, C_FRIGHT);
    rect(117, 46, 5, 4, C_FRIGHT);
#ifdef MONO
    rect(106, 16, 16, 2, C_TXT);
    rect(106, 44, 16, 2, C_TXT);
    rect(106, 16, 2, 30, C_TXT);
    rect(120, 16, 2, 30, C_TXT);
#endif
    rect(0, 56, 128, 8, C_WALL);
#endif
}

static void draw_title(void)
{
    char buf[24];
    char num[12];
    clear_screen();
    draw_scene();
    panel_line(4, "PAC-MAN", C_TXT);
    panel_line(5, "LABIRINTO", C_ACC);
    panel_line(6, "COMA OS PONTOS", C_TXT);
    panel_line(7, "FUJA FANTASMAS", C_TXT);
    panel_line(8, "M OU FOGO H", C_TXT);
    panel_line(9, "FOGO JOYSTICK", C_TXT);
    if (hi_score > 0) {
        buf[0] = 0;
        scat(buf, "RECORDE ");
        num_long(num, hi_score);
        scat(buf, num);
        panel_line(10, buf, C_ACC);
    } else
        panel_line(10, "PILULA INVERTE", C_ACC);
    panel_line(11, "", C_TXT);
}

static void draw_help(void)
{
    clear_screen();
    panel_line(0, "AJUDA", C_TXT);
    panel_line(1, "COMA TODOS OS", C_TXT);
    panel_line(2, "PONTOS LABIRINTO", C_ACC);
    panel_line(3, "PILULA NOS CANTOS", C_TXT);
    panel_line(4, "CACE FANTASMAS", C_TXT);
    panel_line(5, "100 200 400 800", C_ACC);
    panel_line(6, "BONUS $ # ? JAULA", C_TXT);
    panel_line(7, "TUNEL LATERAL", C_TXT);
    panel_line(8, "3 VIDAS", C_DANGER);
    panel_line(9, "I A O P MOVE", C_TXT);
    panel_line(10, "VIDA EXTRA 10000", C_TXT);
    panel_line(11, "VITORIA 100000", C_ACC);
}

/* ---------------- regras --------------------------------------- */

static void reset_positions(void)
{
    int i;
    pac_x = 9; pac_y = 13;
    pac_prev_x = 9; pac_prev_y = 13;
    pac_dir = 1; pac_want = 1;
    ghost_x[0] = 9;  ghost_y[0] = 6;
    ghost_x[1] = 8;  ghost_y[1] = 8;
    ghost_x[2] = 9;  ghost_y[2] = 8;
    ghost_x[3] = 10; ghost_y[3] = 8;
    for (i = 0; i < 4; i++)
        ghost_dir[i] = 1;
    ghost_mode[0] = 2;
    ghost_mode[1] = 0;
    ghost_mode[2] = 0;
    ghost_mode[3] = 0;
    ghost_wait[1] = 90;
    ghost_wait[2] = 210;
    ghost_wait[3] = 330;
    power_timer = 0;
    ghost_chain = 0;
    bonus_active = 0;
    pac_timer = 0;
    ghost_timer = 0;
}

static void setup_level(void)
{
    int x, y;
    dots_left = 0;
    dots_eaten = 0;
    bonus_shown = 0;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++) {
            char ch = maze_data[y * MW + x];
            unsigned char g = 0;
            if (ch == '#')
                g = 1;
            else if (ch == '.') {
                g = 2;
                dots_left++;
            } else if (ch == 'o') {
                g = 3;
                dots_left++;
            } else if (ch == '-')
                g = 4;
            grid[cell_idx(x, y)] = g;
        }
    reset_positions();
    freeze_kind = 1;
    freeze_timer = 45;
    msg_id = 10;
}

static void setup_game(void)
{
    games++;
    score = 0;
    level = 1;
    lives = 3;
    extra_life_at = 1;
    banner_timer = 0;
    banner_id = 0;
    ignore_fire = 1;
    game_state = 2;
    rng_state = (unsigned int)(ticks + frame_no * 7 + 12345);
    setup_level();
    sync_score();
    draw_board();
}

static void game_over(int won_game)
{
    game_state = 5;
    banner_id = won_game ? 9 : 8;
    msg_id = won_game ? 91 : 90;
    freeze_kind = 0;
    freeze_timer = 0;
    clear_screen();
    draw_scene();
    panel_line(4, won_game ? "100000!" : "FIM DE JOGO",
               won_game ? C_ACC : C_DANGER);
    panel_line(5, won_game ? "VOCE VENCEU" : "FANTASMAS VENCEM",
               C_TXT);
    {
        char buf[24];
        char num[12];
        buf[0] = 0;
        scat(buf, "PONTOS ");
        num_long(num, score);
        scat(buf, num);
        panel_line(6, buf, C_TXT);
        buf[0] = 0;
        scat(buf, "RECORDE ");
        num_long(num, hi_score);
        scat(buf, num);
        panel_line(7, buf, C_ACC);
    }
    panel_line(8, "M TITULO", C_TXT);
    if (won_game)
        sfx_fanfare();
    else
        sfx_boom();
}

static void die(void)
{
    lives--;
    msg_id = 50;
    sfx_boom();
    draw_header();
    if (lives <= 0) {
        game_over(0);
        return;
    }
    freeze_kind = 2;
    freeze_timer = 60;
    draw_footer();
}

static void level_clear(void)
{
    msg_id = 20;
    banner_id = 1;
    sfx_fanfare();
    freeze_kind = 3;
    freeze_timer = 75;
    draw_footer();
}

static void eat_at_pac(void)
{
    int idx = cell_idx(pac_x, pac_y);
    unsigned char g = grid[idx];
    if (g == 2) {
        grid[idx] = 0;
        dots_left--;
        dots_eaten++;
        add_score(1);
    } else if (g == 3) {
        int i;
        grid[idx] = 0;
        dots_left--;
        dots_eaten++;
        add_score(10);
        /* pilula mais curta a cada labirinto */
        power_timer = 330 - level * 30;
        if (power_timer < 90)
            power_timer = 90;
        ghost_chain = 0;
        for (i = 0; i < 4; i++)
            if (ghost_mode[i] == 2)
                ghost_dir[i] = dir_rev[ghost_dir[i]];
        msg_id = 12;
        banner_id = 2;
        sfx_flag();
        draw_footer();
    }
    if (bonus_active && pac_x == 9 && pac_y == 10) {
        int pts = bonus_kind == 0 ? 30
                : bonus_kind == 1 ? 50
                : 10 + (int)(rng() % 90);
        bonus_active = 0;
        add_score(pts);
        msg_id = 13;
        sfx_ok();
        draw_footer();
    }
    if (!bonus_shown && dots_eaten >= 60) {
        bonus_shown = 1;
        bonus_active = 1;
        bonus_kind = (level + (int)(rng() % 3)) % 3;
        bonus_timer = 450;              /* ~15 s */
        msg_id = 14;
        draw_cell(9, 10);
        draw_footer();
    }
    draw_header();
    if (score >= 100000L) {
        game_over(1);
        return;
    }
    if (dots_left <= 0)
        level_clear();
}

static void check_collisions(void)
{
    int i;
    if (game_state != 2 || freeze_timer > 0)
        return;
    for (i = 0; i < 4; i++) {
        if (ghost_mode[i] != 2)
            continue;
        if (ghost_x[i] == pac_x && ghost_y[i] == pac_y) {
            if (power_timer > 0) {
                int pts = 100 << ghost_chain;
                ghost_chain++;
                if (ghost_chain > 3)
                    ghost_chain = 3;
                add_score(pts);
                ghost_mode[i] = 3;      /* olhos p/ a jaula */
                msg_id = 15;
                sfx_ok();
                draw_cell(pac_x, pac_y);
                draw_header();
                if (score >= 100000L)
                    game_over(1);
            } else {
                die();
                return;
            }
        }
    }
}

static void move_pac(void)
{
    int ox = pac_x, oy = pac_y;
    int nx, ny;
    /* direcao enfileirada tem prioridade */
    nx = pac_x + dir_dx[pac_want];
    ny = pac_y + dir_dy[pac_want];
    if (walkable(nx, ny, 0))
        pac_dir = pac_want;
    nx = pac_x + dir_dx[pac_dir];
    ny = pac_y + dir_dy[pac_dir];
    if (!walkable(nx, ny, 0))
        return;
    pac_prev_x = ox; pac_prev_y = oy;
    pac_x = nx;
    pac_y = ny;
    if (pac_x < 0)
        pac_x = MW - 1;
    if (pac_x >= MW)
        pac_x = 0;
    redraw_around(ox, oy);
    eat_at_pac();
    if (game_state == 2)
        redraw_around(pac_x, pac_y);
    check_collisions();
}

static void ghost_target(int i, int *tx, int *ty)
{
    if (ghost_mode[i] == 3) {
        *tx = 9; *ty = 6;               /* porta da jaula */
        return;
    }
    if (i == 0) {                       /* direto no comilao */
        *tx = pac_x; *ty = pac_y;
    } else if (i == 1) {                /* a frente dele */
        *tx = pac_x + dir_dx[pac_dir] * 3;
        *ty = pac_y + dir_dy[pac_dir] * 3;
    } else if (i == 2) {                /* alterna canto e caca */
        if ((frame_no >> 8) & 1) {
            *tx = 1; *ty = 1;
        } else {
            *tx = pac_x; *ty = pac_y;
        }
    } else {                            /* timido: foge de perto */
        int d = ghost_x[i] - pac_x;
        if (d < 0) d = -d;
        if (d < 4) {
            *tx = 17; *ty = 15;
        } else {
            *tx = pac_x; *ty = pac_y;
        }
    }
}

static void move_ghost(int i)
{
    int ox = ghost_x[i], oy = ghost_y[i];
    int tx, ty, d, best_dir, best_score, fleeing;
    if (ghost_mode[i] == 0) {           /* esperando na jaula */
        if (ghost_wait[i] > 0) {
            ghost_wait[i] -= 7;
            return;
        }
        ghost_mode[i] = 1;
    }
    if (ghost_mode[i] == 1) {           /* saindo pela porta */
        if (ghost_x[i] < 9)
            ghost_x[i]++;
        else if (ghost_x[i] > 9)
            ghost_x[i]--;
        else if (ghost_y[i] > 6)
            ghost_y[i]--;
        if (ghost_x[i] == 9 && ghost_y[i] == 6) {
            ghost_mode[i] = 2;
            ghost_dir[i] = (i & 1) ? 0 : 1;
        }
        redraw_around(ox, oy);
        redraw_around(ghost_x[i], ghost_y[i]);
        return;
    }
    if (ghost_mode[i] == 3
        && ghost_x[i] == 9 && ghost_y[i] == 6) {
        /* olhos chegaram: entra e renasce na jaula */
        ghost_x[i] = 9;
        ghost_y[i] = 8;
        ghost_mode[i] = 0;
        ghost_wait[i] = 30;
        redraw_around(ox, oy);
        redraw_around(9, 8);
        return;
    }
    ghost_target(i, &tx, &ty);
    fleeing = 0;
    if (power_timer > 0 && ghost_mode[i] == 2)
        fleeing = 1;
    best_dir = -1;
    best_score = fleeing ? -9999 : 9999;
    for (d = 0; d < 4; d++) {
        int nx, ny, dist, jitter;
        if (d == dir_rev[ghost_dir[i]])
            continue;
        nx = ghost_x[i] + dir_dx[d];
        ny = ghost_y[i] + dir_dy[d];
        if (!walkable(nx, ny, ghost_mode[i] == 3))
            continue;
        if (grid[cell_idx(nx < 0 ? 0 : nx >= MW ? MW - 1 : nx,
                          ny)] == 4
            && ghost_mode[i] != 3)
            continue;
        dist = nx - tx;
        if (dist < 0) dist = -dist;
        jitter = ny - ty;
        if (jitter < 0) jitter = -jitter;
        dist += jitter;
        if (fleeing) {
            dist += (int)(rng() % 6);
            if (dist > best_score) {
                best_score = dist;
                best_dir = d;
            }
        } else {
            if (ghost_mode[i] == 2)
                dist += (int)(rng() % 3);
            if (dist < best_score) {
                best_score = dist;
                best_dir = d;
            }
        }
    }
    if (best_dir < 0)                   /* beco: volta */
        best_dir = dir_rev[ghost_dir[i]];
    ghost_dir[i] = best_dir;
    ghost_x[i] += dir_dx[best_dir];
    ghost_y[i] += dir_dy[best_dir];
    if (ghost_x[i] < 0)
        ghost_x[i] = MW - 1;
    if (ghost_x[i] >= MW)
        ghost_x[i] = 0;
    redraw_around(ox, oy);
    redraw_around(ghost_x[i], ghost_y[i]);
    /* cruzamento (troca de casas) conta como encontro */
    if (ghost_mode[i] == 2 && ox == pac_x && oy == pac_y
        && ghost_x[i] == pac_prev_x && ghost_y[i] == pac_prev_y
        && power_timer <= 0)
        die();
    else
        check_collisions();
}

static void play_frame(int input)
{
    int i, period;
    if (input & MOVE_RIGHT) pac_want = 0;
    else if (input & MOVE_LEFT) pac_want = 1;
    else if (input & MOVE_DOWN) pac_want = 2;
    else if (input & MOVE_UP) pac_want = 3;

    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (freeze_kind == 2) {
                reset_positions();
                draw_board();
                freeze_kind = 1;
                freeze_timer = 45;
                draw_footer();
            } else if (freeze_kind == 3) {
                level++;
                setup_level();
                draw_board();
            } else {
                freeze_kind = 0;
                draw_footer();
            }
        }
        return;
    }
    if (power_timer > 0) {
        power_timer--;
        if (power_timer == 0) {
            ghost_chain = 0;
            for (i = 0; i < 4; i++)
                if (ghost_mode[i] == 2)
                    draw_cell(ghost_x[i], ghost_y[i]);
            draw_footer();
        }
    }
    if (bonus_active) {
        if (--bonus_timer <= 0) {
            bonus_active = 0;
            draw_cell(9, 10);
            draw_footer();
        }
    }
    /* boca e pilulas piscam: redesenha so essas casas */
    if ((frame_no & 7) == 0) {
        redraw_around(pac_x, pac_y);
        redraw_around(1, 1);
        redraw_around(17, 1);
        redraw_around(1, 13);
        redraw_around(17, 13);
        if (bonus_active)
            redraw_around(9, 10);
    }
    period = power_timer > 0 ? 5 : 6;
    if (++pac_timer >= period) {
        pac_timer = 0;
        move_pac();
        if (game_state != 2 || freeze_timer > 0)
            return;
    }
    period = 7;
    if (power_timer > 0)
        period = 9;
    if (++ghost_timer >= period) {
        ghost_timer = 0;
        for (i = 0; i < 4; i++) {
            move_ghost(i);
            if (game_state != 2 || freeze_timer > 0)
                return;
        }
    } else {
        /* olhos andam mais depressa */
        if ((frame_no & 3) == 0)
            for (i = 0; i < 4; i++)
                if (ghost_mode[i] == 3) {
                    move_ghost(i);
                    if (game_state != 2 || freeze_timer > 0)
                        return;
                }
    }
}

/* ---------------- modo de jogo e partida ------------------------ */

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
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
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
    int prev_fire = 0;
    game_state = 0;
    score = 0; hi_score = 0; level = 1; lives = 3; games = 0;
    frame_no = 0; msg_id = 0; banner_id = 0; banner_timer = 0;
    dots_left = 0; dots_eaten = 0; power_timer = 0;
    ghost_chain = 0; bonus_active = 0; bonus_kind = 0;
    freeze_timer = 0; freeze_kind = 0;
    pac_x = 9; pac_y = 13; pac_dir = 1; pac_want = 1;
    ignore_fire = 0;
    control_joystick_mode = 0;
    rng_state = 12345;
    setup_level();
    freeze_timer = 0;
    freeze_kind = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);               /* SG6, CSS=0 */
#elif defined(MONO)
    z80_outp(0x80, 0x9E);               /* RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);               /* CG6, CSS=0 */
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
        int input, fire_held, fire_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (ignore_fire) {
            if (fire_held)
                fire_edge = 0;
            else
                ignore_fire = 0;
        }
        (void)fire_edge;
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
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
                freeze_timer = 0;
                freeze_kind = 0;
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
