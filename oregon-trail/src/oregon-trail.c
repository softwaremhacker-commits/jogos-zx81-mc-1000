/*
 * OREGON TRAIL ZX81 MC-1000 - conversao
 * -------------------------------------
 * TROCA DECLARADA: o jogo pedido era Summer Games,
 * mas nao se confirmou edicao ZX81 dele nas
 * descricoes publicas: Summer Games (Epyx, 1984)
 * lista Commodore 64, Amiga, Apple II, Atari 2600/
 * 7800/8-bit/ST, Master System e ZX Spectrum (48K,
 * 1988, em compilacao), sem ZX81. No lugar entrou
 * OREGON TRAIL (ZX81, Quicksilva, 1982), descrito
 * publicamente assim: pratica de tiro no alvo,
 * equipagem inicial com $700 em cinco itens (bois,
 * comida, balas, roupas e suprimentos), partida em
 * 29 de marco de 1847 e rodadas de duas semanas
 * escolhendo comprar no forte, cacar ou seguir,
 * com racoes de 1 a 10, encontros hostis e eventos
 * ao acaso (frio, doenca, boi manco) afetando
 * velocidade e inventario rumo a Oregon.
 * Nao havia pasta oregon-trail entre os 196 jogos
 * ja convertidos (sequencias 01-49) nem entre os
 * outros pedidos da sequencia 50 (Winter Games,
 * World Games, California Games), conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 50 antes de codar - a pasta
 * oregon-trail foi reservada de imediato (na mesma
 * sequencia ja havia castle-colditz,
 * man-eating-budgies e slalom, de outros pedidos).
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 50 do conjunto ZX 81 - MC 1000. Modo de
 * jogo, IRQ propria, matriz direta pelo AY com reg7
 * reescrito a cada varredura, desenho incremental,
 * quem comeca escolhe teclado/joystick (Q e o baixo
 * do joystick 1). Tres versoes: CG6 colorida
 * 128x192/4 cores ($80=$98), fiel RG6/HGR mono
 * 256x192 ($80=$9E) e blocos SG6 64x48 ($80=$60,
 * letras de bloco; A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80 miscompila).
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
#define C_PANEL   4
#define C_SKY     4
#define C_GND     0
#define C_MTN     2
#define C_SUN     1
#define C_CLOUD   1
#define C_TREE    0
#define C_TRAIL   1
#define C_WAG     3
#define C_CANVAS  1
#define C_OX      1
#define C_DEER    3
#define C_SEL     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_PANEL   1
#define C_SKY     1
#define C_GND     1
#define C_MTN     0
#define C_SUN     0
#define C_CLOUD   0
#define C_TREE    0
#define C_TRAIL   0
#define C_WAG     0
#define C_CANVAS  0
#define C_OX      0
#define C_DEER    0
#define C_SEL     0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_PANEL   2
#define C_SKY     2
#define C_GND     0
#define C_MTN     3
#define C_SUN     1
#define C_CLOUD   1
#define C_TREE    0
#define C_TRAIL   1
#define C_WAG     3
#define C_CANVAS  1
#define C_OX      1
#define C_DEER    3
#define C_SEL     3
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

static const unsigned char font[44][5] = {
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,2,1,2,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/>";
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
extern int bomb_held_g;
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
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    bomb_held_g = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe */
        if (y1 & 0x04) {                      /* Q = baixo joy1 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq */
        if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir */
        if (input_fire_joy) {
            input |= MOVE_FIRE;   /* fogo: phaser */
        }
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = phaser */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = phaser */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFB) & 0x01)           /* B = disruptor */
            bomb_held_g = 1;
        if (scan_line(0xBF) & 0x02)           /* N = disruptor */
            bomb_held_g = 1;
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
    mini_centered(0, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 2, s, C_TXT, 2);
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
static void scat_num(char *buf, const char *pre, int v)
{
    char num[10];
    scat(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
}
static void tone_short(int period)
{
    ay_tone(0, period, 9);
    extern int sound_timer_g;
    sound_timer_g = 3;
}
int sound_timer_g;
int fire_prev_g;
int bomb_held_g;


/* ---------------- o programa ------------------------------------
 * OREGON TRAIL: com $700 equipa-se a carroca (bois,
 * comida, balas, roupas, suprimentos) apos uma
 * pratica de tiro; cada rodada sao duas semanas de
 * viagem rumo as 2000 milhas, escolhendo seguir,
 * cacar, comprar no forte e o tamanho das racoes
 * (1-10). Eventos ao acaso: tempestade, boi manco,
 * doenca, frio, quebra da carroca, comida achada,
 * hostis (lutar/fugir/negociar) e rio (fordar/
 * balsa/esperar). Chegar antes do inverno vence;
 * saude zero ou ficar sem bois encerra. */
#define PH_PRACTICE 0
#define PH_OUTFIT   1
#define PH_TRAVEL   2
#define PH_HUNT     3
#define PH_SHOP     4
#define PH_EVENT    5
#define PH_CHOICE   6

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int phase, score, start_level, paused, frame_no, won;
int cash, oxen, food, bullets, clothes, supplies;
int miles, round_no, ration, health, menu_sel;
int shots, hits, hits_total, deer_x, deer_no, hunt_kind;
int hunted, events_seen, next_event, choice_kind;
int cloud_x, wagon_bob;
static int prev_input;
static char msg[36];
static char msg2[36];
static unsigned int rng_state;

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
static void upd_score(void)
{
    score = miles + hits_total * 25;
    if (won)
        score += cash + health * 5 + food / 10;
    mirror_score();
}

/* ---------------- desenho -------------------------------------- */
static void clear_top(void)
{
#ifdef SG6
    memset((void *)0x8000, 0, 96);
#else
    rect(0, 0, 128, 28, C_PANEL);
#endif
}
static void clear_panel(void)
{
#ifdef SG6
    memset((void *)0x8160, 0, 160);
    rect(0, 128, 128, 2, C_TXT);
#else
    rect(0, 134, 128, 58, C_PANEL);
    rect(0, 134, 128, 2, C_TXT);
#endif
}
static void draw_sun(void)
{
    rect(104, 36, 14, 14, C_SUN);
    rect(107, 33, 8, 20, C_SUN);
    rect(101, 39, 20, 8, C_SUN);
#ifdef MONO
    rect(107, 39, 8, 8, C_SKY);
#endif
}
static void draw_cloud(int x, int y)
{
    rect(x, y, 18, 4, C_CLOUD);
    rect(x + 4, y - 3, 10, 3, C_CLOUD);
}
static void erase_cloud(int x, int y)
{
    rect(x, y - 3, 18, 7, C_SKY);
}
static void draw_mountains(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        int bx = i * 34 - 4;
        rect(bx, 66, 34, 14, C_MTN);
        rect(bx + 6, 56, 22, 10, C_MTN);
        rect(bx + 12, 48, 10, 8, C_CLOUD);
    }
}
static void draw_ground(void)
{
    int i;
    rect(0, 80, 128, 44, C_GND);
    rect(0, 108, 128, 6, C_TRAIL);
    for (i = 0; i < 8; i++)
        rect(i * 17 + 4, 110, 8, 2, C_GND);
    for (i = 0; i < 6; i++)
        rect(i * 23 + 6, 86 + (i % 3) * 5, 6, 8, C_TREE);
}
static void draw_wagon(int bob)
{
    int y = 92 + bob;
    /* bois a frente (direita) */
    rect(82, y + 8, 16, 7, C_OX);
    rect(96, y + 6, 6, 6, C_OX);
    rect(84, y + 15, 3, 6, C_OX);
    rect(93, y + 15, 3, 6, C_OX);
    rect(74, y + 10, 9, 2, C_WAG);
    /* carroca com toldo */
    rect(34, y + 8, 38, 8, C_WAG);
    rect(38, y, 30, 9, C_CANVAS);
    rect(42, y - 3, 22, 4, C_CANVAS);
    /* rodas */
    rect(38, y + 15, 8, 8, C_TXT);
    rect(40, y + 17, 4, 4, C_TRAIL);
    rect(60, y + 15, 8, 8, C_TXT);
    rect(62, y + 17, 4, 4, C_TRAIL);
}
static void erase_wagon(void)
{
    rect(30, 86, 76, 34, C_GND);
    rect(0, 108, 128, 6, C_TRAIL);
}
static void draw_deer(int x)
{
    int y = 96;
    rect(x, y + 6, 16, 7, C_DEER);
    rect(x + 14, y, 5, 8, C_DEER);
    rect(x + 18, y - 5, 2, 6, C_TXT);
    rect(x + 2, y + 13, 3, 8, C_DEER);
    rect(x + 11, y + 13, 3, 8, C_DEER);
}
static void draw_crosshair(void)
{
    rect(63, 92, 2, 22, C_TXT);
    rect(56, 102, 16, 2, C_TXT);
}
static void draw_scene(void)
{
    rect(0, 28, 128, 52, C_SKY);
    draw_sun();
    draw_cloud(cloud_x, 40);
#ifndef SG6
    draw_cloud(cloud_x + 62 > 110 ? cloud_x - 58
               : cloud_x + 62, 52);
#endif
    draw_mountains();
    draw_ground();
    if (game_state == 2
        && (phase == PH_HUNT || phase == PH_PRACTICE)) {
        draw_deer(deer_x);
        draw_crosshair();
    } else {
        draw_wagon(wagon_bob);
    }
    /* barra de progresso ate Oregon */
    rect(4, 126, 120, 4, C_PANEL);
    rect(4, 126, 2, 4, C_TXT);
    rect(122, 126, 2, 4, C_TXT);
    if (miles > 0) {
        int px = 4 + (int)((long)miles * 116 / 2000);
        if (px > 120) px = 120;
        rect(px, 125, 4, 6, C_SEL);
    }
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    buf[0] = 0; curto[0] = 0;
    scat(buf, "M ");
    scat_num(buf, "", miles);
    scat(buf, "/2000 ");
    scat(curto, "M");
    scat_num(curto, "", miles);
    txt3(2, 0, buf, curto);
    buf[0] = 0; curto[0] = 0;
    scat(buf, "$");
    scat_num(buf, "", cash);
    scat(buf, " C ");
    scat_num(buf, "", food);
    scat(buf, " S ");
    scat_num(buf, "", health);
    scat(curto, "$");
    scat_num(curto, "", cash);
    scat(curto, " S");
    scat_num(curto, "", health);
    txt3(14, 4, buf, curto);
}
static void panel_line(int i, const char *s,
                       const char *curto)
{
    txt3(140 + i * 11, 33 + i * 4, s, curto);
}
static void draw_menu_items(const char **items, int n,
                            const char **curtos)
{
    int i;
    char buf[36];
    for (i = 0; i < n; i++) {
        scopy(buf, i == menu_sel ? "> " : "  ");
        scat(buf, items[i]);
        panel_line(i, buf, curtos[i]);
    }
}
static const char *outfit_names[6] = {
    "BOIS", "COMIDA", "BALAS", "ROUPAS", "SUPRIM", "PARTIR"
};
static const char *shop_names[6] = {
    "BOIS", "COMIDA", "BALAS", "ROUPAS", "SUPRIM", "VOLTAR"
};
static const char *travel_names[4] = {
    "SEGUIR", "CACAR", "FORTE", "RACAO"
};
static const char *hostile_names[3] = {
    "LUTAR", "FUGIR", "NEGOCIAR"
};
static const char *river_names[3] = {
    "FORDAR", "BALSA", "ESPERAR"
};
static int item_qty(int i)
{
    if (i == 0) return oxen;
    if (i == 1) return food;
    if (i == 2) return bullets;
    if (i == 3) return clothes;
    return supplies;
}
static void draw_panel(void)
{
    char buf[40];
    const char *items[6];
    const char *curtos[6];
    char linebuf[6][36];
    int i;
    clear_panel();
    if (phase == PH_OUTFIT || phase == PH_SHOP) {
        for (i = 0; i < 5; i++) {
            scopy(linebuf[i],
                  phase == PH_OUTFIT ? outfit_names[i]
                                     : shop_names[i]);
            scat_num(linebuf[i], " ", item_qty(i));
            items[i] = linebuf[i];
            curtos[i] = linebuf[i];
        }
        items[5] = phase == PH_OUTFIT ? "PARTIR" : "VOLTAR";
        curtos[5] = items[5];
        for (i = 0; i < 6; i++) {
#ifdef SG6
            static const char *short_names[6] = {
                "BOI", "COM", "BAL", "ROU", "SUP", "PARTIR"
            };
            scopy(buf, i == menu_sel ? "> " : "  ");
            if (i < 5) {
                scat(buf, short_names[i]);
                scat_num(buf, " ", item_qty(i));
            } else {
                scat(buf, phase == PH_OUTFIT ? "PARTIR"
                                             : "VOLTAR");
            }
            mini_text(i < 3 ? 0 : 33, 33 + (i % 3) * 4,
                      buf, C_TXT);
#else
            scopy(buf, i == menu_sel ? "> " : "  ");
            scat(buf, items[i]);
            draw_small_centered(137 + i * 8, buf);
#endif
        }
        if (msg[0])
#ifdef SG6
        {
            memset((void *)0x81E0, 0, 32);
            mini_centered(45, msg);
        }
#else
            draw_small_centered(185, msg);
#endif
    } else if (phase == PH_TRAVEL) {
        for (i = 0; i < 3; i++) {
            items[i] = travel_names[i];
            curtos[i] = travel_names[i];
        }
        scopy(linebuf[3], "RACAO ");
        scat_num(linebuf[3], "", ration);
        scat(linebuf[3], "/10");
        items[3] = linebuf[3];
        curtos[3] = linebuf[3];
        draw_menu_items(items, 4, curtos);
        if (msg[0])
#ifdef SG6
        {
            memset((void *)0x8020, 0, 64);
            mini_centered(4, msg);
        }
#else
            panel_line(4, msg, msg);
#endif
    } else if (phase == PH_CHOICE) {
        panel_line(0, msg, msg);
        for (i = 0; i < 3; i++) {
            items[i] = choice_kind == 1 ? hostile_names[i]
                                        : river_names[i];
            curtos[i] = items[i];
        }
        /* menu nas linhas 1..3 */
        for (i = 0; i < 3; i++) {
            scopy(buf, i == menu_sel ? "> " : "  ");
            scat(buf, items[i]);
            panel_line(i + 1, buf, curtos[i]);
        }
    } else if (phase == PH_EVENT) {
        panel_line(0, msg, msg);
        if (msg2[0])
            panel_line(1, msg2, msg2);
        panel_line(3, "M CONTINUA", "M CONTINUA");
    } else {  /* pratica / caca */
        scopy(buf, phase == PH_PRACTICE
              ? "PRATICA" : "CACA: ATIRE");
        panel_line(0, buf, "ATIRE");
        buf[0] = 0;
        scat(buf, "TIROS ");
        scat_num(buf, "", shots);
        scat(buf, " ACERTOS ");
        scat_num(buf, "", hits);
        panel_line(1, buf, buf);
        panel_line(3, "FOGO/M ATIRA", "FOGO ATIRA");
    }
    if (paused)
#ifdef SG6
    {
        memset((void *)0x81E0, 0, 32);
        mini_centered(45, "PAUSA");
    }
#else
        panel_line(4, "PAUSA", "PAUSA");
#endif
}
static void draw_all(void)
{
    draw_hud();
    draw_scene();
    draw_panel();
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    rect(0, 0, 128, 28, C_PANEL);
#ifdef SG6
    mini_centered(0, "OREGON");
    mini_centered(4, "TRAIL");
#else
    draw_text_xy(40, 2, "OREGON", C_TXT, 2);
    draw_text_xy(44, 14, "TRAIL", C_TXT, 2);
#endif
    draw_scene();
    clear_panel();
    num_buf(buf, "RITMO ", start_level, "  D MUDA");
    panel_line(0, buf, "D RITMO");
    panel_line(1, "M FOGO H", "M FOGO H");
    panel_line(2, "2000 MILHAS", "2000 MILHAS");
    panel_line(3, "ANO 1847", "1847");
}
static const char *help_lines[6] = {
    "PRATICA", "EQUIPA $700",
    "BOIS COMIDA", "2 SEMANAS",
    "SEGUIR CACAR", "RACAO 1 A 10"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    for (i = 0; i < 6; i++)
        txt2(48 + i * 16, 8 + i * 5, help_lines[i]);
    txt2(168, 41, "M FOGO VOLTA");
}
static void draw_over(void)
{
    char buf[40];
    clear_screen();
    rect(0, 0, 128, 28, C_PANEL);
#ifdef SG6
    mini_centered(0, won ? "CHEGOU!" : "FIM");
    mini_centered(4, "OREGON");
#else
    draw_text_xy(28, 2, won ? "CHEGOU A" : "FIM DE",
                 C_TXT, 2);
    draw_text_xy(36, 14, won ? "OREGON!" : "VIAGEM",
                 C_TXT, 2);
#endif
    draw_scene();
    clear_panel();
    num_buf(buf, "M ", miles, "");
    panel_line(0, buf, buf);
    num_buf(buf, "PONTOS ", score, "");
    panel_line(1, buf, buf);
    if (msg[0])
        panel_line(2, msg, msg);
    panel_line(3, "M NOVO X TITULO", "M NOVO X");
}

/* ---------------- regras ---------------------------------------- */
static void set_msg(const char *a, const char *b)
{
    scopy(msg, a);
    scopy(msg2, b);
}
static void to_event(const char *a, const char *b)
{
    set_msg(a, b);
    phase = PH_EVENT;
    menu_sel = 0;
    draw_all();
}
static void game_over(const char *why)
{
    upd_score();
    game_state = 3;
    scopy(msg, why);
    draw_over();
    if (won)
        sfx_fanfare();
    else
        sfx_doom();
}
static void check_end(void)
{
    if (game_state != 2)
        return;
    if (miles >= 2000) {
        miles = 2000;
        won = 1;
        game_over("CHEGOU!");
    } else if (health <= 0) {
        health = 0;
        game_over("SAUDE ZERO");
    } else if (oxen <= 0 && phase != PH_OUTFIT
               && phase != PH_PRACTICE) {
        game_over("SEM BOIS");
    } else if (round_no > 17) {
        game_over("INVERNO!");
    }
}
static void start_hunt(int kind)
{
    /* kind 0 pratica 1 caca 2 luta */
    hunt_kind = kind;
    shots = 0;
    hits = 0;
    deer_no = 0;
    deer_x = -18;
    phase = kind == 0 ? PH_PRACTICE : PH_HUNT;
    draw_all();
}
static void end_hunt(void)
{
    if (hunt_kind == 0) {
        phase = PH_OUTFIT;
        menu_sel = 0;
        set_msg("EQUIPA CARROCA", "");
        draw_all();
        sfx_ok();
    } else if (hunt_kind == 1) {
        int gain = hits * 70;
        food += gain;
        hunted = 1;
        phase = PH_TRAVEL;
        menu_sel = 0;
        set_msg("CACA FIM", "");
        draw_all();
        if (hits > 0)
            sfx_ok();
        else
            sfx_bad();
    } else {
        phase = PH_TRAVEL;
        menu_sel = 0;
        if (hits >= 2) {
            supplies += 3;
            food += 40;
            set_msg("FUGIRAM", "");
            sfx_fanfare();
        } else {
            health -= 18;
            supplies -= 3;
            if (supplies < 0) supplies = 0;
            set_msg("HOSTIS VENCERAM", "");
            sfx_enc();
        }
        draw_all();
        check_end();
    }
}
static void shoot(void)
{
    if (hunt_kind == 1) {
        if (bullets < 10) {
            end_hunt();
            return;
        }
        bullets -= 10;
    }
    shots++;
    if (deer_x >= 44 && deer_x <= 76) {
        hits++;
        hits_total++;
        tone_short(110);
        deer_no++;
        deer_x = -18;
    } else {
        tone_short(300);
    }
    upd_score();
    draw_hud();
    draw_panel();
    if (shots >= 3 || deer_no >= 3)
        end_hunt();
}
static int price_of(int i, int shop)
{
    static const int base[5] = {40, 25, 10, 10, 15};
    if (shop)
        return base[i] + base[i] / 2;
    return base[i];
}
static void adjust_item(int dir)
{
    int i = menu_sel;
    int shop = phase == PH_SHOP;
    int price;
    if (i > 4)
        return;
    price = price_of(i, shop);
    if (dir > 0) {
        if (cash < price) {
            set_msg("SEM $", "");
            sfx_bad();
            draw_panel();
            return;
        }
        cash -= price;
        if (i == 0) oxen++;
        else if (i == 1) food += 50;
        else if (i == 2) bullets += 20;
        else if (i == 3) clothes++;
        else supplies++;
    } else {
        if (item_qty(i) <= 0)
            return;
        if (i == 0) oxen--;
        else if (i == 1) { food -= 50; if (food < 0) food = 0; }
        else if (i == 2) { bullets -= 20; if (bullets < 0) bullets = 0; }
        else if (i == 3) clothes--;
        else supplies--;
        cash += price;
    }
    set_msg("", "");
    tone_short(dir > 0 ? 150 : 220);
    draw_hud();
    draw_panel();
}
static void apply_event(int ev)
{
    events_seen++;
    if (ev == 0) {
        to_event("LIVRE", "BOM TEMPO");
    } else if (ev == 1) {
        supplies -= 2;
        if (supplies < 0) supplies = 0;
        miles -= 30;
        if (miles < 0) miles = 0;
        to_event("TEMPESTADE!", "PERDAS");
        sfx_enc();
    } else if (ev == 2) {
        oxen--;
        to_event("BOI MANCO", "-1 BOI");
        sfx_bad();
    } else if (ev == 3) {
        if (supplies >= 2) {
            supplies -= 2;
            health -= 5;
            to_event("DOENCA", "SUPRIM OK");
        } else {
            health -= 20;
            to_event("DOENCA", "SEM SUPRIM");
        }
        sfx_bad();
    } else if (ev == 4) {
        if (clothes >= 3) {
            to_event("FRIO FORTE", "ROUPAS OK");
        } else {
            health -= 15;
            to_event("FRIO FORTE", "FRIO!");
        }
        sfx_bad();
    } else if (ev == 5) {
        if (supplies >= 3) {
            supplies -= 3;
            to_event("QUEBROU", "CONSERTADA");
        } else {
            miles -= 60;
            if (miles < 0) miles = 0;
            to_event("QUEBROU", "ATRASO");
        }
        sfx_bad();
    } else if (ev == 6) {
        food += 80;
        to_event("ACHOU COMIDA", "+80");
        sfx_ok();
    } else if (ev == 7) {
        choice_kind = 1;
        phase = PH_CHOICE;
        menu_sel = 0;
        set_msg("HOSTIS!", "");
        draw_all();
        sfx_enc();
    } else {
        choice_kind = 2;
        phase = PH_CHOICE;
        menu_sel = 0;
        set_msg("RIO!", "");
        draw_all();
        sfx_enc();
    }
    upd_score();
    check_end();
}
static void travel(void)
{
    int gain, eat;
    int ox_eff = oxen > 6 ? 6 : oxen;
    gain = 65 + ox_eff * 7 + start_level * 18
        + ration * 2 + (int)(rnd() % 20);
    miles += gain;
    eat = ration * 22 + start_level * 8;
    if (food >= eat) {
        food -= eat;
    } else {
        food = 0;
        health -= 20;
    }
    if (ration < 3)
        health -= 8;
    else if (ration < 6)
        health -= 2;
    else if (ration < 9)
        health += 4;
    else
        health += 6;
    health -= start_level * 2;
    if (health > 100)
        health = 100;
    round_no++;
    hunted = 0;
    upd_score();
    if (miles >= 2000 || health <= 0 || round_no > 17) {
        draw_all();
        check_end();
        return;
    }
    if (next_event >= 0) {
        int ev = next_event;
        next_event = -1;
        apply_event(ev);
    } else {
        apply_event((int)(rnd() % 9));
    }
}
static void confirm_travel(void)
{
    if (menu_sel == 0) {
        travel();
    } else if (menu_sel == 1) {
        if (hunted) {
            set_msg("JA CACOU", "");
            draw_panel();
            sfx_bad();
        } else if (bullets < 10) {
            set_msg("SEM BALAS", "");
            draw_panel();
            sfx_bad();
        } else {
            start_hunt(1);
        }
    } else if (menu_sel == 2) {
        phase = PH_SHOP;
        menu_sel = 0;
        set_msg("FORTE CARO", "");
        draw_all();
    } else {
        ration++;
        if (ration > 10)
            ration = 1;
        tone_short(160);
        draw_panel();
    }
}
static void confirm_choice(void)
{
    if (choice_kind == 1) {
        if (menu_sel == 0) {
            if (bullets < 10) {
                health -= 15;
                phase = PH_TRAVEL;
                menu_sel = 0;
                set_msg("FERIDO", "");
                draw_all();
                check_end();
            } else {
                start_hunt(2);
            }
        } else if (menu_sel == 1) {
            food -= 60;
            if (food < 0) food = 0;
            supplies -= 2;
            if (supplies < 0) supplies = 0;
            miles -= 20;
            if (miles < 0) miles = 0;
            phase = PH_TRAVEL;
            menu_sel = 0;
            set_msg("FUGIU", "");
            draw_all();
            sfx_bad();
        } else {
            if (cash >= 30)
                cash -= 30;
            else {
                supplies -= 3;
                if (supplies < 0) supplies = 0;
            }
            phase = PH_TRAVEL;
            menu_sel = 0;
            set_msg("NEGOCIO OK", "");
            draw_all();
            sfx_ok();
        }
    } else {
        if (menu_sel == 0) {
            if ((rnd() & 1) == 0) {
                phase = PH_TRAVEL;
                menu_sel = 0;
                set_msg("FORDOU O RIO", "");
                draw_all();
                sfx_ok();
            } else {
                food -= 70;
                if (food < 0) food = 0;
                health -= 10;
                phase = PH_TRAVEL;
                menu_sel = 0;
                set_msg("RIO BRAVO", "");
                draw_all();
                sfx_bad();
                check_end();
            }
        } else if (menu_sel == 1) {
            if (cash >= 25) {
                cash -= 25;
                phase = PH_TRAVEL;
                menu_sel = 0;
                set_msg("BALSA OK", "");
                draw_all();
                sfx_ok();
            } else {
                set_msg("SEM $25", "");
                draw_panel();
                sfx_bad();
            }
        } else {
            food -= ration * 15;
            if (food < 0) food = 0;
            round_no++;
            phase = PH_TRAVEL;
            menu_sel = 0;
            set_msg("RIO BAIXOU", "");
            draw_all();
            check_end();
        }
    }
    upd_score();
}
static void confirm(void)
{
    if (phase == PH_OUTFIT) {
        if (menu_sel == 5) {
            if (oxen <= 0 || food <= 0) {
                set_msg("FALTA BOIS", "");
                draw_panel();
                sfx_bad();
                return;
            }
            phase = PH_TRAVEL;
            menu_sel = 0;
            set_msg("RUMO OREGON", "");
            draw_all();
            sfx_fanfare();
        } else {
            adjust_item(1);
        }
    } else if (phase == PH_SHOP) {
        if (menu_sel == 5) {
            phase = PH_TRAVEL;
            menu_sel = 0;
            set_msg("", "");
            draw_all();
        } else {
            adjust_item(1);
        }
    } else if (phase == PH_TRAVEL) {
        confirm_travel();
    } else if (phase == PH_CHOICE) {
        confirm_choice();
    } else if (phase == PH_EVENT) {
        phase = PH_TRAVEL;
        menu_sel = 0;
        set_msg("", "");
        draw_all();
        check_end();
    }
}
static int menu_count(void)
{
    if (phase == PH_OUTFIT || phase == PH_SHOP)
        return 6;
    if (phase == PH_TRAVEL)
        return 4;
    if (phase == PH_CHOICE)
        return 3;
    return 1;
}
static void handle_pressed(int pressed)
{
    if (phase == PH_PRACTICE || phase == PH_HUNT) {
        if (pressed & MOVE_FIRE)
            shoot();
        return;
    }
    if (pressed & MOVE_UP) {
        menu_sel--;
        if (menu_sel < 0)
            menu_sel = menu_count() - 1;
        tone_short(200);
        draw_panel();
    } else if (pressed & MOVE_DOWN) {
        menu_sel++;
        if (menu_sel >= menu_count())
            menu_sel = 0;
        tone_short(200);
        draw_panel();
    } else if (pressed & MOVE_LEFT) {
        if (phase == PH_OUTFIT || phase == PH_SHOP)
            adjust_item(-1);
        else if (phase == PH_TRAVEL && menu_sel == 3) {
            ration--;
            if (ration < 1)
                ration = 10;
            draw_panel();
        }
    } else if (pressed & MOVE_RIGHT) {
        if (phase == PH_OUTFIT || phase == PH_SHOP)
            adjust_item(1);
        else if (phase == PH_TRAVEL && menu_sel == 3) {
            ration++;
            if (ration > 10)
                ration = 1;
            draw_panel();
        }
    } else if (pressed & MOVE_FIRE) {
        confirm();
    }
}
static void animate(void)
{
#ifdef SG6
    if ((frame_no & 15) == 0) {
#else
    if ((frame_no & 3) == 0) {
#endif
        erase_cloud(cloud_x, 40);
        cloud_x++;
        if (cloud_x > 112)
            cloud_x = -18;
        draw_cloud(cloud_x, 40);
#ifndef SG6
        draw_sun();
#endif
    }
    if (game_state == 2
        && (phase == PH_PRACTICE || phase == PH_HUNT)) {
        int old_x = deer_x;
        deer_x += 2 + deer_no;
        rect(old_x - 4, 88, 28, 30, C_GND);
        rect(0, 108, 128, 6, C_TRAIL);
        if (deer_x > 132) {
            deer_no++;
            deer_x = -18;
            if (deer_no >= 3) {
                end_hunt();
                return;
            }
        }
        draw_deer(deer_x);
        draw_crosshair();
    } else if (game_state == 2 || game_state == 0
               || game_state == 3) {
#ifdef SG6
        if ((frame_no & 23) == 0) {
#else
        if ((frame_no & 7) == 0) {
#endif
            erase_wagon();
            wagon_bob = wagon_bob ? 0 : 1;
            draw_wagon(wagon_bob);
        }
    }
}
static void reset_all(int state)
{
    game_state = state;
    phase = PH_PRACTICE;
    score = 0;
    won = 0;
    paused = 0;
    cash = 700;
    oxen = 0;
    food = 0;
    bullets = 0;
    clothes = 0;
    supplies = 0;
    miles = 0;
    round_no = 1;
    ration = 5;
    health = 100;
    menu_sel = 0;
    shots = 0;
    hits = 0;
    hits_total = 0;
    deer_x = -18;
    deer_no = 0;
    hunt_kind = 0;
    hunted = 0;
    events_seen = 0;
    next_event = -1;
    choice_kind = 0;
    cloud_x = 8;
    wagon_bob = 0;
    prev_input = 0;
    rng_state = (unsigned int)(0xACE1U + start_level * 7919
                               + frame_no * 131);
    set_msg("", "");
    upd_score();
    if (state == 0)
        draw_title();
    else
        draw_all();
}
static void setup_title(void) { reset_all(0); }
static void new_game(void) { reset_all(2); }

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
    start_level = 1;
    frame_no = 0;
    sound_timer_g = 0;
    bomb_held_g = 0;
    rng_state = 0xACE1U;
    set_msg("", "");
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
    setup_title();
    for (;;) {
        int input, fire_held, fire_edge, combo, pressed;
        static int combo_prev;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (sound_timer_g > 0) {
            sound_timer_g--;
            if (sound_timer_g == 0)
                ay_tone(0, 0, 0);
        }
        if (!paused)
            frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_level++;
                if (start_level > 3)
                    start_level = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            } else if (!paused) {
                animate();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            combo = 0;
            if (control_joystick_mode && fire_held
                && input_down_held)
                combo = 1;
            pressed = input & ~prev_input;
            prev_input = input;
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'A'
                       && !control_joystick_mode
                       && !paused) {
                won = 0;
                game_over("ABANDONOU");
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                draw_panel();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                draw_panel();
            } else if (!paused) {
                if (pressed)
                    handle_pressed(pressed);
                if (game_state == 2)
                    animate();
            }
            combo_prev = combo;
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'
                               || ev_char == '['))) {
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            } else if (!paused) {
                animate();
            }
        }
        frame_wait();
    }
    return 0;
}
