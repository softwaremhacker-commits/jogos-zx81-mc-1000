/*
 * DRAGON MAZE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era Batman, mas as
 * descricoes publicas NAO confirmam edicao ZX81
 * dele: Batman (1986, Ocean) e jogo isometrico de
 * ZX Spectrum, Amstrad CPC/PCW e MSX - sem ZX81.
 * Substituto: Dragon Maze (Macronics, 1981, ZX81
 * 16K), confirmado em descricoes publicas (lista
 * de jogos ZX81 e resenha da epoca), slug
 * dragon-maze livre no repositorio e na
 * sequencia 56.
 * Regras nas descricoes publicas: o labirinto
 * inteiro e mostrado so no comeco; ao comecar a
 * andar, o caminho some e vai sendo revelado
 * conforme se explora; em vez de Minotauro, ha um
 * dragao que persegue o jogador se ele se
 * aproximar do canto dele.
 * Recriacao original em C (z88dk, +mc1000) a
 * partir dessas descricoes; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 56 do conjunto ZX 81 - MC 1000. Modo
 * de jogo (-subtype=gaming, TLOAD, pagina
 * reinicializada, placar espelhado, IRQ da ROM
 * nao encadeada, tick proprio), matriz pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental, quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1). CG6
 * 128x192 $80=$98, fiel RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, sem
 * mistura texto+blocos; placar em letras de
 * bloco; EMU1000 nao renderiza SG6). BSS <
 * $4000. Sem soma de comparacoes booleanas.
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
#else
/* CG6: caverna azul, paredes verdes, heroi
 * amarelo, dragao vermelho */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     0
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
 * Dragon Maze (ZX81, Macronics, 1981): o labirinto
 * inteiro aparece so no comeco; ao andar, o caminho
 * some e e revelado conforme se explora; o dragao
 * persegue quem se aproxima do canto dele.
 * Adaptacoes numericas proprias no README (labirinto
 * 16x11 em 3 orientacoes, raio de revelacao 1, saida
 * no canto oposto, 3 vidas, 3 olhadas com o fogo,
 * velocidades e pontos). */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int hero_x, hero_y, face_x, face_y;
int dragon_x, dragon_y, dragon_awake;
int preview_on, peek_timer, peeks_left, peeks_used;
int exits_done, captures, steps_taken, cells_seen;
int wakes, maze_no, end_reason;
static int prev_input, step_timer, dragon_timer;
static int header_cache, msg_cache;
static unsigned int rng_state;
static char map_cells[11][17];
static unsigned char seen_cells[11][16];

static const char *base_row(int y)
{
    if (y == 0 || y == 10) return "################";
    if (y == 1 || y == 9) return "#..............#";
    if (y == 2) return "#.##.#####.###.#";
    if (y == 3) return "#.#....#.....#.#";
    if (y == 4) return "#.#.##.#.#####.#";
    if (y == 5) return "#...##...#.....#";
    if (y == 6) return "#.#####.#####.##";
    if (y == 7) return "#.....#.....#..#";
    return "###.###.###.#.##";          /* y == 8 */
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
    int code = (int)score + lives * 1009 + round_no * 31
        + dragon_awake * 101 + peeks_left * 17
        + preview_on * 7 + cells_seen;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "PTS", (int)score);
    pair(buf, " VID", lives);
    pair(buf, " LAB", maze_no + 1);
    text_at(1, buf, C_TXT);
#else
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
    pair(buf, " LAB ", maze_no + 1);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    if (preview_on)
        scat(buf, "MEMORIZE O LABIRINTO!");
    else if (dragon_awake)
        scat(buf, "DRAGAO ACORDADO!");
    else
        scat(buf, "DRAGAO DORME");
    pair(buf, " OLHADAS ", peeks_left);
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
    if (msg_id == 1) s = "MEMORIZE!";
    else if (msg_id == 2) s = "DRAGAO ACORDOU!";
    else if (msg_id == 3) s = "PEGO! -1 VIDA";
    else if (msg_id == 4) s = "SAIDA! +100";
    else if (msg_id == 5) s = "OLHADA!";
    else if (msg_id == 6) s = "SEM OLHADAS";
    else s = "ACHE A SAIDA";
#else
    if (msg_id == 1) s = "MEMORIZE! ANDE E SOME";
    else if (msg_id == 2) s = "O DRAGAO ACORDOU!";
    else if (msg_id == 3) s = "PEGO PELO DRAGAO!";
    else if (msg_id == 4) s = "SAIDA ACHADA! +100";
    else if (msg_id == 5) s = "OLHADA RAPIDA!";
    else if (msg_id == 6) s = "SEM OLHADAS RESTANTES";
    else s = "ACHE A SAIDA NO CANTO";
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

static int cell_revealed(int x, int y)
{
    if (preview_on || peek_timer > 0)
        return 1;
    if (seen_cells[y][x])
        return 1;
    /* dragao acordado nunca se esconde na nevoa */
    if (dragon_awake && dragon_x == x && dragon_y == y)
        return 1;
    return 0;
}

static void draw_hero_shape(int px, int py)
{
    /* explorador com chapeu (desenho proprio) */
    rect_log(px + 1, py + 2, 6, 2, C_ACC);   /* aba */
    rect_log(px + 2, py, 4, 2, C_ACC);       /* copa */
    rect_log(px + 2, py + 4, 4, 3, C_TXT);   /* rosto */
    if (face_x < 0)
        rect_log(px + 2, py + 5, 1, 1, C_BG);
    else
        rect_log(px + 5, py + 5, 1, 1, C_BG);
    rect_log(px + 2, py + 7, 4, 4, C_TXT);   /* corpo */
    rect_log(px + 1, py + 11, 2, 3, C_ACC);  /* pernas */
    rect_log(px + 5, py + 11, 2, 3, C_ACC);
}

static void draw_dragon_shape(int px, int py)
{
    /* dragao de asas e chifres (desenho proprio) */
    rect_log(px, py + 1, 2, 4, C_ACC);       /* asa esq */
    rect_log(px + 6, py + 1, 2, 4, C_ACC);   /* asa dir */
    rect_log(px + 2, py, 1, 2, C_TXT);       /* chifres */
    rect_log(px + 5, py, 1, 2, C_TXT);
    rect_log(px + 2, py + 2, 4, 4, C_ACC);   /* cabeca */
    rect_log(px + 2, py + 3, 1, 1, C_TXT);   /* olhos */
    rect_log(px + 5, py + 3, 1, 1, C_TXT);
    rect_log(px + 3, py + 5, 2, 1, C_TXT);   /* focinho */
    rect_log(px + 2, py + 6, 4, 5, C_ACC);   /* corpo */
    rect_log(px + 3, py + 7, 2, 3, C_TXT);   /* barriga */
    rect_log(px + 1, py + 11, 2, 3, C_ACC);  /* patas */
    rect_log(px + 5, py + 11, 2, 3, C_ACC);
}

static void fill_cell_bg(int x, int y, unsigned char c)
{
#ifdef SG6
    rect_el(x * 4, (24 + y * 14) / 4, 4, 4,
            c == C_FOG ? C_BG : c);
#else
    /* escrita direta: celula = 2 bytes x 14 linhas */
    unsigned char pat;
    unsigned char *addr;
    int r;
#ifdef MONO
    pat = c ? 0xFF : 0x00;
#else
    pat = (unsigned char)(c | (c << 2) | (c << 4) | (c << 6));
#endif
    addr = (unsigned char *)(0x8000 + (24 + y * 14) * 32
                             + x * 2);
    for (r = 0; r < 14; r++) {
        addr[0] = pat;
        addr[1] = pat;
        addr += 32;
    }
#endif
}

static void draw_cell(int x, int y)
{
    int px = x * 8;
    int py = 24 + y * 14;
    char c = map_cells[y][x];
    if (!cell_revealed(x, y)) {
        /* nevoa: fundo com pontos esparsos */
        fill_cell_bg(x, y, C_FOG);
        rect_log(px + 1, py + 3, 2, 2, C_DOT);
        rect_log(px + 5, py + 8, 2, 2, C_DOT);
        rect_log(px + 2, py + 11, 1, 1, C_DOT);
        return;
    }
    fill_cell_bg(x, y, C_BG);
    if (c == '#') {                          /* parede */
        rect_log(px, py + 1, 8, 12, C_GHOST);
        rect_log(px + 1, py + 3, 6, 2, C_BG);
        rect_log(px + 1, py + 9, 6, 2, C_BG);
    }
    if (x == 14 && y == 1) {                 /* saida */
        rect_log(px + 1, py + 1, 6, 12, C_TXT);
        rect_log(px + 3, py + 3, 2, 8, C_BG);
        rect_log(px + 5, py + 6, 1, 2, C_ACC);
    }
    if (x == 1 && y == 1 && !dragon_awake) {
        /* covil do dragao dormindo: brasas */
        rect_log(px + 2, py + 10, 4, 2, C_ACC);
        rect_log(px + 3, py + 8, 2, 2, C_TXT);
    }
    if (dragon_x == x && dragon_y == y)
        draw_dragon_shape(px, py);
    if (hero_x == x && hero_y == y)
        draw_hero_shape(px, py);
}

static void draw_maze(void)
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

/* transicao nevoa<->revelado: so as celulas nao
 * vistas mudam; as vistas ja estao desenhadas */
static void redraw_unseen(void)
{
    int x, y;
    for (y = 0; y < 11; y++)
        for (x = 0; x < 16; x++)
            if (!seen_cells[y][x])
                draw_cell(x, y);
    header_cache = -30000;
    draw_header();
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 16, C_BG);
    for (i = 0; i < 8; i++)
        rect_el(2 + i * 8, 12, 4, 2, C_GHOST);
    rect_el(8, 2, 4, 8, C_ACC);              /* dragao */
    rect_el(4, 2, 4, 4, C_ACC);
    rect_el(12, 2, 4, 4, C_ACC);
    rect_el(48, 4, 4, 8, C_TXT);             /* heroi */
    rect_el(46, 2, 8, 2, C_ACC);
#else
    rect(0, 0, 128, 64, C_BG);
    for (i = 0; i < 8; i++)                  /* muros */
        rect(2 + i * 16, 52, 12, 12, C_GHOST);
    /* dragao grande (forma propria) */
    rect(14, 8, 10, 20, C_ACC);
    rect(50, 8, 10, 20, C_ACC);
    rect(28, 4, 4, 8, C_TXT);
    rect(42, 4, 4, 8, C_TXT);
    rect(26, 10, 22, 18, C_ACC);
    rect(30, 16, 4, 4, C_TXT);
    rect(40, 16, 4, 4, C_TXT);
    rect(33, 24, 8, 3, C_TXT);
    rect(28, 28, 18, 20, C_ACC);
    rect(33, 32, 8, 12, C_TXT);
    /* explorador */
    rect(88, 14, 20, 5, C_ACC);
    rect(93, 6, 10, 8, C_ACC);
    rect(92, 19, 12, 10, C_TXT);
    rect(94, 23, 3, 3, C_BG);
    rect(100, 23, 3, 3, C_BG);
    rect(92, 29, 12, 14, C_TXT);
    rect(90, 43, 5, 9, C_ACC);
    rect(101, 43, 5, 9, C_ACC);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "DRAGON MAZE", "MEMORIZE O MAZE",
        "FUJA DO DRAGAO", "A NIVEL H AJUDA",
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
        "AJUDA", "MAZE SO NO INICIO",
        "ANDE E ELE SOME", "EXPLORE E REVELE",
        "SAIDA CANTO ALTO", "DRAGAO NO CANTO",
        "PERTO ELE ACORDA", "E PERSEGUE VOCE",
        "FOGO E OLHADA", "3 OLHADAS 3 VIDAS",
        "O K A L MOVE", "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    draw_scene();
    if (end_reason == 2) {
        panel_line(4, "LABIRINTOS VENCIDOS", C_ACC);
        panel_line(5, "O DRAGAO DORME", C_TXT);
    } else {
        panel_line(4, "SEM VIDAS!", C_ACC);
        panel_line(5, "O DRAGAO VENCE", C_TXT);
    }
    buf[0] = 0;
    pair(buf, "SAIDAS ", exits_done);
    pair(buf, " PASSOS ", steps_taken);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CAPTURAS ", captures);
    pair(buf, " OLHADAS ", peeks_used);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- fluxo ---------------------------------------- */

static void reveal_around(int x, int y)
{
    static const int dx[5] = {0, 1, -1, 0, 0};
    static const int dy[5] = {0, 0, 0, 1, -1};
    int i, nx, ny;
    for (i = 0; i < 5; i++) {
        nx = x + dx[i];
        ny = y + dy[i];
        if (nx < 0 || ny < 0 || nx >= 16 || ny >= 11)
            continue;
        if (!seen_cells[ny][nx]) {
            seen_cells[ny][nx] = 1;
            cells_seen++;
            if (!preview_on && peek_timer <= 0)
                draw_cell(nx, ny);
        }
    }
}

static void reset_positions(void)
{
    int x, y;
    hero_x = 1;
    hero_y = 9;
    face_x = 1;
    face_y = 0;
    dragon_x = 1;
    dragon_y = 1;
    dragon_awake = 0;
    preview_on = 1;
    peek_timer = 0;
    step_timer = 0;
    dragon_timer = 0;
    cells_seen = 0;
    for (y = 0; y < 11; y++)
        for (x = 0; x < 16; x++)
            seen_cells[y][x] = 0;
    reveal_around(hero_x, hero_y);
}

static void setup_round(void)
{
    int x, y, sx, sy;
    maze_no = (round_no - 1) % 3;
    peeks_left = 3;
    end_reason = 0;
    prev_input = 0;
    for (y = 0; y < 11; y++) {
        for (x = 0; x < 16; x++) {
            sx = x;
            sy = y;
            if (maze_no == 1) sx = 15 - x;   /* espelho X */
            if (maze_no == 2) sy = 10 - y;   /* espelho Y */
            map_cells[y][x] = base_row(sy)[sx];
        }
        map_cells[y][16] = 0;
    }
    reset_positions();
    msg_id = 1;
    sync_score();
}

static void setup_game(void)
{
    games++;
    score = 0;
    round_no = 1;
    lives = 3;
    exits_done = 0;
    captures = 0;
    steps_taken = 0;
    peeks_used = 0;
    wakes = 0;
    game_state = 2;
    setup_round();
    draw_maze();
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

static void exit_reached(void)
{
    exits_done++;
    score += 100 + peeks_left * 10;
    round_no++;
    setup_round();
    draw_maze();
    set_msg(4);
    sfx_fanfare();
    /* msg do novo labirinto volta a ser memorize */
    msg_id = 1;
}

static void hero_caught(void)
{
    captures++;
    lives--;
    sync_score();
    sfx_bad();
    if (lives <= 0) {
        game_over(1);
        return;
    }
    reset_positions();
    draw_maze();
    set_msg(3);
    msg_id = 1;
}

static void check_contact(void)
{
    if (game_state != 2)
        return;
    if (dragon_awake && dragon_x == hero_x
        && dragon_y == hero_y)
        hero_caught();
}

static void maybe_wake(void)
{
    int dx = hero_x - dragon_x;
    int dy = hero_y - dragon_y;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    if (!dragon_awake && dx + dy <= 4) {
        dragon_awake = 1;
        wakes++;
        set_msg(2);
        header_cache = -30000;
        draw_header();
        draw_cell(dragon_x, dragon_y);
        sfx_boom();
    }
}

static void hero_step(int dx, int dy)
{
    int nx = hero_x + dx;
    int ny = hero_y + dy;
    int ox = hero_x, oy = hero_y;
    int before;
    face_x = dx;
    face_y = dy;
    if (nx < 0 || ny < 0 || nx >= 16 || ny >= 11)
        return;
    if (map_cells[ny][nx] == '#') {
        draw_cell(hero_x, hero_y);
        return;
    }
    if (preview_on) {
        /* primeiro passo: o labirinto some na nevoa */
        preview_on = 0;
        hero_x = nx;
        hero_y = ny;
        steps_taken++;
        reveal_around(hero_x, hero_y);
        redraw_unseen();
        draw_cell(ox, oy);
        draw_cell(hero_x, hero_y);
        set_msg(0);
    } else {
        hero_x = nx;
        hero_y = ny;
        steps_taken++;
        before = cells_seen;
        reveal_around(hero_x, hero_y);
        score += cells_seen - before;
        draw_cell(ox, oy);
        draw_cell(hero_x, hero_y);
        if (cells_seen > before) {
            sync_score();
            draw_header();
        }
    }
    if (hero_x == 14 && hero_y == 1) {
        exit_reached();
        return;
    }
    maybe_wake();
    check_contact();
}

static int dragon_can(int x, int y)
{
    if (x < 0 || y < 0 || x >= 16 || y >= 11)
        return 0;
    if (map_cells[y][x] == '#')
        return 0;
    return 1;
}

static void dragon_step(void)
{
    int dx = 0, dy = 0, ox, oy, adx, ady;
    if (!dragon_awake)
        return;
    if (hero_x > dragon_x) dx = 1;
    else if (hero_x < dragon_x) dx = -1;
    if (hero_y > dragon_y) dy = 1;
    else if (hero_y < dragon_y) dy = -1;
    ox = dragon_x;
    oy = dragon_y;
    adx = hero_x - ox;
    if (adx < 0) adx = -adx;
    ady = hero_y - oy;
    if (ady < 0) ady = -ady;
    /* um passo em quatro e' desvio ao acaso */
    if ((rng() & 3) == 0) {
        int d = (int)(rng() & 3);
        int rx = 0, ry = 0;
        if (d == 0) rx = 1;
        else if (d == 1) rx = -1;
        else if (d == 2) ry = 1;
        else ry = -1;
        if (dragon_can(ox + rx, oy + ry)) {
            dragon_x = ox + rx;
            dragon_y = oy + ry;
            draw_cell(ox, oy);
            draw_cell(dragon_x, dragon_y);
            check_contact();
            return;
        }
    }
    if (adx >= ady) {
        if (dx != 0 && dragon_can(ox + dx, oy))
            dragon_x = ox + dx;
        else if (dy != 0 && dragon_can(ox, oy + dy))
            dragon_y = oy + dy;
        else if (dragon_can(ox, oy + 1))
            dragon_y = oy + 1;
        else if (dragon_can(ox, oy - 1))
            dragon_y = oy - 1;
    } else {
        if (dy != 0 && dragon_can(ox, oy + dy))
            dragon_y = oy + dy;
        else if (dx != 0 && dragon_can(ox + dx, oy))
            dragon_x = ox + dx;
        else if (dragon_can(ox + 1, oy))
            dragon_x = ox + 1;
        else if (dragon_can(ox - 1, oy))
            dragon_x = ox - 1;
    }
    draw_cell(ox, oy);
    draw_cell(dragon_x, dragon_y);
    check_contact();
}

static void play_frame(int input)
{
    int dirs = input & (MOVE_UP | MOVE_DOWN
                        | MOVE_LEFT | MOVE_RIGHT);
    int fire_edge = 0;
    int interval;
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
    prev_input = dirs | (input & MOVE_FIRE);

    if (fire_edge) {
        /* fogo = olhada: labirinto inteiro por ~3 s */
        if (peek_timer <= 0 && peeks_left > 0) {
            peeks_left--;
            peeks_used++;
            peek_timer = 90;
            if (score >= 10) score -= 10;
            else score = 0;
            redraw_unseen();
            set_msg(5);
            sync_score();
            sfx_flag();
        } else if (peek_timer <= 0) {
            set_msg(6);
            sfx_bad();
        }
    }
    if (peek_timer > 0) {
        peek_timer--;
        if (peek_timer == 0) {
            redraw_unseen();
            set_msg(dragon_awake ? 2 : 0);
        }
    }

    step_timer++;
    if (step_timer >= 5) {
        step_timer = 0;
        if (dirs & MOVE_UP) hero_step(0, -1);
        else if (dirs & MOVE_DOWN) hero_step(0, 1);
        else if (dirs & MOVE_LEFT) hero_step(-1, 0);
        else if (dirs & MOVE_RIGHT) hero_step(1, 0);
        if (game_state != 2)
            return;
    }

    dragon_timer++;
    interval = 26 - skill_mode * 4 - (round_no - 1) * 2;
    if (interval < 10)
        interval = 10;
    if (dragon_timer >= interval) {
        dragon_timer = 0;
        dragon_step();
    }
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
    rng_state = 13579;
    lives = 3;
    exits_done = 0;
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
