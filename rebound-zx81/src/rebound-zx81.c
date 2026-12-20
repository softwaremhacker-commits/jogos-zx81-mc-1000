/*
 * REBOUND ZX81 -> CCE MC-1000 (troca declarada)
 * --------------------------------------------
 * O titulo pedido para esta sequencia era Arkanoid, mas
 * nao se confirmou edicao ZX81 dele em descricoes
 * publicas: Arkanoid (Imagine, 1987) e do ZX Spectrum
 * 48K, e as listas do ZX81 nao o trazem. Por isso entrou
 * o equivalente confirmado do ZX81: Rebound (Bob's
 * Stuff, 16K ZX81, 2014), descrito pelo autor como sua
 * interpretacao de Breakout/Arkanoid para o ZX81, com
 * 32 fases, 16 direcoes de bola, bolas multiplas e
 * power-ups. Regras recriadas a partir dessa descricao
 * publica e do genero: raquete rebate a bola contra
 * tijolos, capsulas de bonus caem para serem pegas,
 * perder a bola pelo fundo custa uma vida e limpar os
 * tijolos avanca a fase. Recriacao original, escrita do
 * zero em C (z88dk, +mc1000). Nenhuma ROM foi baixada e
 * nenhum codigo, fase, texto, desenho ou som de edicao
 * alguma foi copiado; as 16 fases sao padroes proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 39 do conjunto ZX 81 - MC 1000. Modo de jogo
 * do MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so bola, raquete,
 * capsula, tiros e o tijolo atingido sao redesenhados),
 * quem comeca escolhe teclado/joystick (Q e baixo do
 * joystick 1). Tres versoes: CG6 colorida (128x192,
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48,
 * $80=$60; A/S global, sem misturar texto com blocos,
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS abaixo de $4000 (16 KB).
 * Sem soma de comparacoes booleanas.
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
#define C_TXT     1
#define C_WALL    2
#define C_PLAYER  1
#define C_ANT   3
#define C_DOT     1
#define C_LOOT    1
#define C_CAP    0
#define C_GREN     1
#define C_PAD     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_ANT   0
#define C_DOT     0
#define C_FRUIT   0
#define C_CAP    0
#define C_GREN     0
#define C_PAD     0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PLAYER  1
#define C_ANT   3
#define C_DOT     1
#define C_LOOT    1
#define C_CAP    1
#define C_GREN     1
#define C_PAD     3
#define BG_BYTE   0xAA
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01}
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

/* retangulo em coordenadas logicas 128x192 */
static void rect(int x, int y, int w, int h, unsigned char c)
{
    int ew = w >> 1, eh = h >> 2;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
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

static const unsigned char font[43][5] = {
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

/* texto em coordenadas nativas: pixels (CG6/RG6, scale 1 ou 2)
 * ou elementos (SG6, glifo 3x5, avanco 4). Linhas de ate 15
 * caracteres cabem nas tres versoes. */
#ifndef SG6
/* pixel direto na VRAM em assembly (o rect por pixel, e
 * depois o plot em C com shifts variaveis, deixavam a
 * folha lenta demais: segundos por redesenho) */
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)         ; x
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a              ; shift = 6-2*(x&3)
    ld a,(ix+4)         ; c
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
    ld b,a              ; mascara invertida
    ld l,(ix+6)         ; y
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

static int line_y(int row)
{
#ifdef SG6
    return row * 6;
#else
    return 6 + row * 16;
#endif
}

static void draw_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 1);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 2);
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
int input_down_held;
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
    input_down_held = 0;
    if (y1 & 0x04) {                     /* Q / joystick desce */
        input |= MOVE_DOWN;
        input_down_held = 1;
    }
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;  /* 6 */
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

/* periodos guardados pela metade (x2 no beep) */
static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* encontro */
    {128,5,96,5,64,5,48,12},            /* vitoria */
    {64,6,96,6,192,14,255,8}            /* morte */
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
        beep(510, 9, 6);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

#ifdef SG6
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = 0;
        if (*s >= 'A' && *s <= 'Z') g = mini[*s - 'A'];
        if (*s >= '0' && *s <= '9') g = mini[26 + *s - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif

static void draw_small_centered(int y, const char *s)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#else
    int x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#endif
}
static void txt2(int y, int ysg, const char *s)
{
#ifdef SG6
    char buf[16];
    int i;
    for (i = 0; i < 15 && s[i]; i++)
        buf[i] = s[i];
    buf[i] = 0;
    mini_centered(ysg, buf);
    (void)y;
#else
    draw_small_centered(y, s);
    (void)ysg;
#endif
}
static void txt3(int y, int ysg, const char *s, const char *curto)
{
#ifdef SG6
    mini_centered(ysg, curto);
    (void)y; (void)s;
#else
    draw_small_centered(y, s);
    (void)ysg; (void)curto;
#endif
}
static void big_title(const char *s)
{
#ifdef SG6
    mini_centered(1, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 4, s, C_TXT, 2);
#endif
}
static void num_buf(char *buf, const char *pre, int v,
                    const char *post)
{
    char num[10];
    scopy(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
    scat(buf, post);
}

/* ---------------- o programa ------------------------------------
 * Rebound: raquete na base rebate a bola contra a parede
 * de tijolos; tijolo atingido some e pontua, tijolo duro
 * aguenta dois golpes, tijolo dourado nao quebra e nao
 * conta para limpar a fase. Tijolos bonus soltam capsulas
 * que caem: E alarga a raquete, S deixa a bola lenta,
 * M multiplica as bolas (ate 3), L arma canhoes laser
 * nas pontas da raquete, V da vida extra. Bola perdida
 * pelo fundo custa uma vida (so quando era a ultima em
 * jogo); limpar os tijolos quebraveis avanca a fase.
 * Implementacao original. */
#if defined(SG6)
#define C_BRICK0 3
#define C_BRICK1 1
#define C_BRICK2 0
#define C_GOLD   1
#define C_HARD   3
#define C_BONUS  0
#define C_PADDLE 1
#define C_BALL   1
#define C_FRAME  2
#define C_CAPCOL 3
#elif defined(MONO)
#define C_BRICK0 0
#define C_BRICK1 0
#define C_BRICK2 0
#define C_GOLD   0
#define C_HARD   0
#define C_BONUS  0
#define C_PADDLE 0
#define C_BALL   0
#define C_FRAME  0
#define C_CAPCOL 0
#else
#define C_BRICK0 3
#define C_BRICK1 1
#define C_BRICK2 0
#define C_GOLD   1
#define C_HARD   3
#define C_BONUS  0
#define C_PADDLE 0
#define C_BALL   1
#define C_FRAME  1
#define C_CAPCOL 3
#endif

#define COLS 10
#define ROWS 8
#define BRICK_X 4
#define BRICK_Y 24
#define BRICK_W 12
#define BRICK_H 6
#define PADDLE_Y 178
#define MAXBALLS 3
#define MAXBOLTS 4

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int lives, level, start_level, paused, frame_no;
int paddle_x, paddle_w, ball_stuck, balls_active;
int bricks_left, bricks_broken, powerups_caught;
int laser_on, slow_timer, cap_on, cap_type;
int ball_x[MAXBALLS], ball_y[MAXBALLS];   /* quartos de pixel */
int ball_vx[MAXBALLS], ball_vy[MAXBALLS];
int ball_on[MAXBALLS];
unsigned char bricks[COLS * ROWS];  /* 0 vazio 1 normal 2 duro
                                       3 dourado 4 bonus */
static int cap_x, cap_y, cap_next, fire_prev_g, sfx_timer;
/* blip nao bloqueante: a bola nao pode congelar no quique */
static void blip(int period)
{
    ay_tone(0, period, 10);
    sfx_timer = 3;
}
static int bolt_x[MAXBOLTS], bolt_y[MAXBOLTS], bolt_on[MAXBOLTS];
static unsigned int rng_state;
static char msg[20];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
static void add_score(int n)
{
    if (score > 65000U)
        score = 65535U;
    else
        score += (unsigned int)n;
    mirror_score();
}
static int iabs(int v) { return v < 0 ? -v : v; }

/* ---------------- desenho --------------------------------------- */
static unsigned char brick_color(int type, int row)
{
    if (type == 3) return C_GOLD;
    if (type == 2) return C_HARD;
    if (type == 4) return C_BONUS;
    if (row % 3 == 0) return C_BRICK0;
    if (row % 3 == 1) return C_BRICK1;
    return C_BRICK2;
}
static void draw_brick(int c, int r)
{
    int x = BRICK_X + c * BRICK_W;
    int y = BRICK_Y + r * BRICK_H;
    int type = bricks[r * COLS + c];
    rect(x, y, BRICK_W, BRICK_H, C_BG);
    if (!type)
        return;
    rect(x + 1, y + 1, BRICK_W - 2, BRICK_H - 2,
         brick_color(type, r));
    if (type == 3)          /* dourado: miolo vazado */
        rect(x + 4, y + 2, 4, 2, C_BG);
    else if (type == 2)     /* duro: faixa central */
        rect(x + 1, y + 2, BRICK_W - 2, 2, C_BG);
    else if (type == 4)     /* bonus: ponto central */
        rect(x + 5, y + 2, 2, 2, C_BG);
}
static void draw_bricks_all(void)
{
    int c, r;
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            draw_brick(c, r);
}
static void draw_frame(void)
{
    rect(2, 16, 124, 2, C_FRAME);
    rect(2, 16, 2, 176, C_FRAME);
    rect(124, 16, 2, 176, C_FRAME);
}
static void draw_paddle(int erase)
{
    rect(paddle_x, PADDLE_Y, paddle_w, 4,
         erase ? C_BG : C_PADDLE);
    if (!erase) {
#ifndef SG6
        rect(paddle_x + 2, PADDLE_Y + 1, paddle_w - 4, 2, C_BG);
#endif
        if (laser_on) {
            rect(paddle_x, PADDLE_Y - 3, 3, 3, C_CAPCOL);
            rect(paddle_x + paddle_w - 3, PADDLE_Y - 3, 3, 3,
                 C_CAPCOL);
        }
    } else if (laser_on) {
        rect(paddle_x, PADDLE_Y - 3, 3, 3, C_BG);
        rect(paddle_x + paddle_w - 3, PADDLE_Y - 3, 3, 3, C_BG);
    }
}
static void draw_ball_i(int i, int erase)
{
    if (!ball_on[i])
        return;
    rect(ball_x[i] >> 2, ball_y[i] >> 2, 4, 4,
         erase ? C_BG : C_BALL);
}
/* apos apagar a bola, repinta tijolos que ela cobria */
static void repair_bricks_at(int px, int py)
{
    int c, r, c0, c1, r0, r1;
    if (py + 4 <= BRICK_Y || py >= BRICK_Y + ROWS * BRICK_H)
        return;
    c0 = (px - BRICK_X) / BRICK_W;
    c1 = (px + 3 - BRICK_X) / BRICK_W;
    r0 = (py - BRICK_Y) / BRICK_H;
    r1 = (py + 3 - BRICK_Y) / BRICK_H;
    if (c0 < 0) c0 = 0;
    if (r0 < 0) r0 = 0;
    if (c1 >= COLS) c1 = COLS - 1;
    if (r1 >= ROWS) r1 = ROWS - 1;
    for (r = r0; r <= r1; r++)
        for (c = c0; c <= c1; c++)
            draw_brick(c, r);
}
static const char cap_letters[6] = "ESMLV";
static void draw_capsule(int erase)
{
    char s[2];
    if (!cap_on)
        return;
    rect(cap_x, cap_y, 10, 6, erase ? C_BG : C_CAPCOL);
    if (!erase) {
        s[0] = cap_letters[cap_type];
        s[1] = 0;
#ifndef SG6
        draw_text_xy(cap_x + 3, cap_y + 1, s, C_BG, 1);
#endif
    }
}
static void score_to_str(char *dst)
{
    char tmp[8];
    unsigned int v = score;
    int i = 0, j = 0;
    if (v == 0)
        tmp[i++] = '0';
    while (v > 0) {
        tmp[i++] = (char)('0' + (int)(v % 10U));
        v /= 10U;
    }
    while (i > 0)
        dst[j++] = tmp[--i];
    dst[j] = 0;
}
static void draw_hud(void)
{
    char buf[24], num[10];
#ifdef SG6
    rect_el(0, 0, 64, 4, C_BG);
    mini_text(0, 0, "PTS", C_TXT);
    score_to_str(num);
    mini_text(16, 0, num, C_TXT);
    mini_text(40, 0, "VID", C_TXT);
    num_to_str(num, lives);
    mini_text(56, 0, num, C_TXT);
#else
    rect(0, 0, 128, 15, C_BG);
    scopy(buf, "PTS ");
    score_to_str(num);
    scat(buf, num);
    draw_text_xy(4, 4, buf, C_TXT, 1);
    scopy(buf, "FASE ");
    num_to_str(num, level);
    scat(buf, num);
    draw_text_xy(56, 4, buf, C_TXT, 1);
    scopy(buf, "VID ");
    num_to_str(num, lives);
    scat(buf, num);
    draw_text_xy(100, 4, buf, C_TXT, 1);
    if (msg[0])
        draw_text_xy(4, 11, msg, C_TXT, 1);
#endif
}
static void draw_title(void)
{
    char buf[24];
    int c, r;
    clear_screen();
    big_title("REBOUND");
    for (r = 0; r < 3; r++)
        for (c = 0; c < COLS; c++) {
            bricks[r * COLS + c] = (unsigned char)(r == 0 ? 2 : 1);
            draw_brick(c, r);
        }
    paddle_x = 52;
    paddle_w = 24;
    laser_on = 0;
    draw_paddle(0);
    rect(62, 164, 4, 4, C_BALL);
    txt3(92, 24, "QUEBRE OS TIJOLOS", "QUEBRE TIJOLOS");
    txt3(102, 28, "PEGUE AS CAPSULAS", "CAPSULAS");
    num_buf(buf, "FASE ", start_level, " D MUDA");
    txt2(114, 32, buf);
    txt2(126, 36, "H AJUDA");
    txt3(138, 40, "M OU ESPACO TECLADO", "M TECLADO");
    txt2(150, 44, "FOGO JOYSTICK");
}
static void draw_help(void)
{
    clear_screen();
    big_title("AJUDA");
    txt2(28, 8, "REBATA A BOLA");
    txt2(40, 12, "TIJOLO DURO 2 GOLPES");
    txt3(52, 16, "DOURADO NAO QUEBRA", "DOURADO FICA");
    txt2(64, 20, "E ALARGA S LENTO");
    txt2(76, 24, "M MULTIBOLA");
    txt2(88, 28, "L LASER V VIDA");
    txt2(104, 32, "O P OU 5 8 MOVE");
    txt3(116, 36, "M ESPACO LANCAR TIRAR", "M LANCAR TIRAR");
    txt3(132, 40, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

/* ---------------- fases (padroes proprios) ---------------------- */
static int layout_type(int lv, int c, int r)
{
    int pat = (lv - 1) % 8;
    int cc = c;
    int t = 0;
    if (lv > 8)
        cc = COLS - 1 - c;      /* espelha na segunda volta */
    switch (pat) {
    case 0:                     /* parede cheia */
        if (r < 6) t = 1;
        if (r == 0) t = 2;
        break;
    case 1:                     /* piramide */
        if (r < 6 && cc >= r / 2 && cc < COLS - r / 2) t = 1;
        if (r == 5 && cc >= 4 && cc <= 5) t = 2;
        break;
    case 2:                     /* colunas */
        if (r < 8 && (cc % 2) == 0) t = 1;
        if (r < 2 && (cc % 2) == 0) t = 2;
        break;
    case 3:                     /* xadrez */
        if (r < 7 && ((cc + r) % 2) == 0) t = 1;
        break;
    case 4:                     /* losango */
        if (iabs(cc - 4) + iabs(r - 3) <= 4) t = 1;
        if (cc == 4 && r == 3) t = 2;
        break;
    case 5:                     /* pilares dourados */
        if (r < 7) t = 1;
        if (cc == 0 || cc == 9) t = 3;
        if (r == 0 && cc > 0 && cc < 9) t = 2;
        break;
    case 6:                     /* fileiras com vao */
        if (r < 8 && (cc + r) % 3 != 0) t = 1;
        if (r == 7 && (cc % 3) != 1) t = 2;
        break;
    default:                    /* fortaleza */
        if (r < 6 && (r == 0 || r == 5 || cc == 0 || cc == 9))
            t = 2;
        else if (r > 0 && r < 5 && cc > 0 && cc < 9)
            t = 1;
        if (r == 2 && (cc == 4 || cc == 5)) t = 3;
        break;
    }
    if (t == 1 && ((c * 3 + r * 5 + lv) % 11) == 0)
        t = 4;                  /* bonus espalhados */
    return t;
}
static void setup_level(void)
{
    int c, r, i;
    bricks_left = 0;
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++) {
            int t = layout_type(level, c, r);
            bricks[r * COLS + c] = (unsigned char)t;
            if (t != 0 && t != 3)
                bricks_left++;
        }
    paddle_w = 24;
    paddle_x = 52;
    laser_on = 0;
    slow_timer = 0;
    cap_on = 0;
    for (i = 0; i < MAXBOLTS; i++)
        bolt_on[i] = 0;
    for (i = 0; i < MAXBALLS; i++)
        ball_on[i] = 0;
    ball_on[0] = 1;
    balls_active = 1;
    ball_stuck = 1;
    ball_vx[0] = 2;
    ball_vy[0] = -8;
    ball_x[0] = (paddle_x + paddle_w / 2 - 2) << 2;
    ball_y[0] = (PADDLE_Y - 4) << 2;
    clear_screen();
    draw_frame();
    draw_bricks_all();
    draw_paddle(0);
    draw_ball_i(0, 0);
    draw_hud();
}

/* ---------------- logica ---------------------------------------- */
static void drop_capsule(int c, int r)
{
    if (cap_on)
        return;
    cap_on = 1;
    cap_type = cap_next % 5;
    cap_next++;
    cap_x = BRICK_X + c * BRICK_W + 1;
    cap_y = BRICK_Y + r * BRICK_H + BRICK_H;
    draw_capsule(0);
}
static void next_level(void)
{
    level++;
    if (level > 16)
        level = 1;              /* volta ao inicio, mais rapido
                                   pelo placar acumulado */
    add_score(500);
    scopy(msg, "FASE LIMPA");
    setup_level();
    draw_hud();
    sfx_fanfare();
}
/* retorna 1 se a fase acabou */
static int hit_brick(int c, int r)
{
    int type = bricks[r * COLS + c];
    if (!type)
        return 0;
    if (type == 3) {
        blip(500);
        return 0;
    }
    if (type == 2) {
        bricks[r * COLS + c] = 1;
        draw_brick(c, r);
        add_score(20);
        blip(256);
        draw_hud();
        return 0;
    }
    bricks[r * COLS + c] = 0;
    draw_brick(c, r);
    bricks_left--;
    bricks_broken++;
    add_score((ROWS - r) * 10);
    blip(192);
    if (type == 4)
        drop_capsule(c, r);
    draw_hud();
    if (bricks_left <= 0) {
        next_level();
        return 1;
    }
    return 0;
}
static void game_over(void)
{
    game_state = 3;
    sfx_doom();
#ifdef SG6
    rect_el(8, 18, 48, 14, C_BG);
    mini_centered(20, "FIM DE JOGO");
    mini_centered(25, "M DE NOVO");
    mini_centered(29, "X TITULO");
#else
    rect(14, 84, 100, 52, C_BG);
    rect(14, 84, 100, 2, C_FRAME);
    rect(14, 134, 100, 2, C_FRAME);
    draw_small_centered(92, "FIM DE JOGO");
    draw_small_centered(108, "M OU FOGO DE NOVO");
    draw_small_centered(120, "X TITULO");
#endif
}
static void lose_ball(int i)
{
    draw_ball_i(i, 1);
    ball_on[i] = 0;
    balls_active--;
    if (balls_active > 0)
        return;
    lives--;
    laser_on = 0;
    paddle_w = 24;
    slow_timer = 0;
    cap_on = 0;
    draw_hud();
    if (lives <= 0) {
        game_over();
        return;
    }
    ball_on[0] = 1;
    balls_active = 1;
    ball_stuck = 1;
    ball_vx[0] = 2;
    ball_vy[0] = -8;
    ball_x[0] = (paddle_x + paddle_w / 2 - 2) << 2;
    ball_y[0] = (PADDLE_Y - 4) << 2;
    draw_paddle(0);
    draw_ball_i(0, 0);
    sfx_doom();
}
static void apply_capsule(void)
{
    powerups_caught++;
    add_score(100);
    blip(256);
    switch (cap_type) {
    case 0:                     /* E alarga */
        draw_paddle(1);
        paddle_w = 36;
        if (paddle_x + paddle_w > 124)
            paddle_x = 124 - paddle_w;
        draw_paddle(0);
        scopy(msg, "RAQUETE LARGA");
        break;
    case 1:                     /* S lento */
        slow_timer = 600;
        scopy(msg, "BOLA LENTA");
        break;
    case 2: {                   /* M multibola */
        int i, src = -1;
        for (i = 0; i < MAXBALLS; i++)
            if (ball_on[i])
                src = i;
        if (src >= 0 && !ball_stuck) {
            for (i = 0; i < MAXBALLS; i++) {
                if (!ball_on[i]) {
                    ball_on[i] = 1;
                    balls_active++;
                    ball_x[i] = ball_x[src];
                    ball_y[i] = ball_y[src];
                    ball_vx[i] = -ball_vx[src];
                    if (ball_vx[i] == 0)
                        ball_vx[i] = 4;
                    ball_vy[i] = ball_vy[src];
                    draw_ball_i(i, 0);
                    break;
                }
            }
        }
        scopy(msg, "MULTIBOLA");
        break;
    }
    case 3:                     /* L laser */
        laser_on = 1;
        draw_paddle(0);
        scopy(msg, "LASER");
        break;
    default:                    /* V vida */
        lives++;
        scopy(msg, "VIDA EXTRA");
        break;
    }
    draw_hud();
}
static void fire_lasers(void)
{
    int i, placed = 0;
    for (i = 0; i < MAXBOLTS && placed < 2; i++) {
        if (!bolt_on[i]) {
            bolt_on[i] = 1;
            bolt_x[i] = placed == 0 ? paddle_x + 1
                                    : paddle_x + paddle_w - 3;
            bolt_y[i] = PADDLE_Y - 6;
            rect(bolt_x[i], bolt_y[i], 2, 4, C_CAPCOL);
            placed++;
        }
    }
    if (placed)
        blip(192);
}
/* move uma bola um subpasso; retorna 1 se a fase trocou */
static int step_ball(int i)
{
    int px, py, prevx, prevy, c, r, rel;
    prevx = ball_x[i] >> 2;
    prevy = ball_y[i] >> 2;
    draw_ball_i(i, 1);
    repair_bricks_at(prevx, prevy);
    ball_x[i] += ball_vx[i] / 2;
    ball_y[i] += ball_vy[i] / 2;
    px = ball_x[i] >> 2;
    py = ball_y[i] >> 2;
    if (px < 4) {
        ball_x[i] = 4 << 2;
        ball_vx[i] = iabs(ball_vx[i]);
        px = 4;
        blip(500);
    }
    if (px > 120) {
        ball_x[i] = 120 << 2;
        ball_vx[i] = -iabs(ball_vx[i]);
        px = 120;
        blip(500);
    }
    if (py < 18) {
        ball_y[i] = 18 << 2;
        ball_vy[i] = iabs(ball_vy[i]);
        py = 18;
        blip(500);
    }
    /* raquete */
    if (ball_vy[i] > 0 && py + 4 >= PADDLE_Y && py < PADDLE_Y + 4
        && px + 4 > paddle_x && px < paddle_x + paddle_w) {
        ball_y[i] = (PADDLE_Y - 4) << 2;
        py = PADDLE_Y - 4;
        rel = ((px + 2 - paddle_x) * 7) / paddle_w - 3;
        if (rel < -3) rel = -3;
        if (rel > 3) rel = 3;
        ball_vx[i] = rel * 2;
        ball_vy[i] = iabs(rel) >= 2 ? -6 : -8;
        blip(256);
    }
    /* tijolos: amostra o centro da bola */
    if (py + 4 > BRICK_Y && py < BRICK_Y + ROWS * BRICK_H
        && px + 4 > BRICK_X && px < BRICK_X + COLS * BRICK_W) {
        c = (px + 2 - BRICK_X) / BRICK_W;
        r = (py + 2 - BRICK_Y) / BRICK_H;
        if (c >= 0 && c < COLS && r >= 0 && r < ROWS
            && bricks[r * COLS + c]) {
            int top = BRICK_Y + r * BRICK_H;
            int left = BRICK_X + c * BRICK_W;
            if (prevy + 4 <= top + 1 || prevy >= top + BRICK_H - 1)
                ball_vy[i] = -ball_vy[i];
            else if (prevx + 4 <= left + 1
                     || prevx >= left + BRICK_W - 1)
                ball_vx[i] = -ball_vx[i];
            else
                ball_vy[i] = -ball_vy[i];
            if (hit_brick(c, r))
                return 1;
        }
    }
    if (py > 188) {
        lose_ball(i);
        return 0;
    }
    if (ball_on[i])
        draw_ball_i(i, 0);
    return 0;
}
static void update_play(int input, int fire_edge)
{
    int i, s, moved = 0;
    if ((input & MOVE_LEFT) && paddle_x > 4) {
        draw_paddle(1);
        paddle_x -= 3;
        if (paddle_x < 4) paddle_x = 4;
        moved = 1;
    }
    if ((input & MOVE_RIGHT) && paddle_x + paddle_w < 124) {
        draw_paddle(1);
        paddle_x += 3;
        if (paddle_x + paddle_w > 124)
            paddle_x = 124 - paddle_w;
        moved = 1;
    }
    if (moved) {
        draw_paddle(0);
        if (ball_stuck) {
            draw_ball_i(0, 1);
            ball_x[0] = (paddle_x + paddle_w / 2 - 2) << 2;
            draw_ball_i(0, 0);
        }
    }
    if (fire_edge) {
        if (ball_stuck) {
            ball_stuck = 0;
            ball_vx[0] = (frame_no & 1) ? -2 : 2;
            ball_vy[0] = -8;
            blip(192);
        } else if (laser_on) {
            fire_lasers();
        }
    }
    if (slow_timer > 0)
        slow_timer--;
    if (!ball_stuck) {
        int steps = 2;
        if (slow_timer > 0 && (frame_no & 1))
            steps = 1;
        for (s = 0; s < steps; s++)
            for (i = 0; i < MAXBALLS; i++)
                if (ball_on[i] && !ball_stuck && game_state == 2)
                    if (step_ball(i))
                        return;   /* fase trocou */
    }
    /* capsula caindo */
    if (cap_on) {
        draw_capsule(1);
        cap_y += 1;
        if (cap_y + 6 >= PADDLE_Y && cap_y < PADDLE_Y + 4
            && cap_x + 10 > paddle_x && cap_x < paddle_x + paddle_w) {
            cap_on = 0;
            apply_capsule();
        } else if (cap_y > 190) {
            cap_on = 0;
        } else {
            draw_capsule(0);
        }
    }
    /* tiros laser */
    for (i = 0; i < MAXBOLTS; i++) {
        int c, r;
        if (!bolt_on[i])
            continue;
        rect(bolt_x[i], bolt_y[i], 2, 4, C_BG);
        repair_bricks_at(bolt_x[i], bolt_y[i]);
        bolt_y[i] -= 4;
        if (bolt_y[i] < 18) {
            bolt_on[i] = 0;
            continue;
        }
        c = (bolt_x[i] + 1 - BRICK_X) / BRICK_W;
        r = (bolt_y[i] - BRICK_Y) / BRICK_H;
        if (bolt_y[i] >= BRICK_Y && bolt_y[i] < BRICK_Y + ROWS * BRICK_H
            && c >= 0 && c < COLS && r >= 0 && r < ROWS
            && bricks[r * COLS + c]) {
            bolt_on[i] = 0;
            if (hit_brick(c, r))
                return;
            continue;
        }
        rect(bolt_x[i], bolt_y[i], 2, 4, C_CAPCOL);
    }
}
static void start_game(void)
{
    score = 0;
    lives = 3;
    level = start_level;
    bricks_broken = 0;
    powerups_caught = 0;
    cap_next = 0;
    paused = 0;
    scopy(msg, "");
    rng_state ^= (unsigned int)(ticks + frame_no * 37 + 1);
    (void)rnd();
    mirror_score();
    game_state = 2;
    setup_level();
}
static void to_title(void)
{
    game_state = 0;
    paused = 0;
    scopy(msg, "");
    draw_title();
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
    int i;
    game_state = 0;
    score = 0;
    lives = 3;
    level = 1;
    start_level = 1;
    paused = 0;
    frame_no = 0;
    paddle_x = 52;
    paddle_w = 24;
    ball_stuck = 1;
    balls_active = 1;
    bricks_left = 0;
    bricks_broken = 0;
    powerups_caught = 0;
    laser_on = 0;
    slow_timer = 0;
    cap_on = 0;
    cap_type = 0;
    cap_x = 0;
    cap_y = 0;
    cap_next = 0;
    fire_prev_g = 0;
    sfx_timer = 0;
    for (i = 0; i < MAXBALLS; i++) {
        ball_on[i] = 0;
        ball_x[i] = 0;
        ball_y[i] = 0;
        ball_vx[i] = 0;
        ball_vy[i] = 0;
    }
    ball_on[0] = 1;
    for (i = 0; i < MAXBOLTS; i++)
        bolt_on[i] = 0;
    rng_state = 0xACE1U;
    scopy(msg, "");
    control_joystick_mode = 0;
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
        int input, fire_held, fire_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (!paused)
            frame_no++;
        if (sfx_timer > 0) {
            sfx_timer--;
            if (sfx_timer == 0)
                ay_tone(0, 0, 0);
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_level++;
                if (start_level > 8)
                    start_level = 1;
                level = start_level;
                draw_title();
                blip(192);
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_game();
                fire_prev_g = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "");
                draw_hud();
            } else if (!paused) {
                update_play(input, fire_edge);
            }
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'))) {
                start_game();
                fire_prev_g = 1;
            }
        }
        frame_wait();
    }
    return 0;
}
