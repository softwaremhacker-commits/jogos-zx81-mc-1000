/*
 * BOOSTER MC-1000 - conversao
 * -------------------------------------
 * TROCA DECLARADA: o jogo pedido era International
 * Karate, mas nao se confirmou edicao ZX81 dele
 * nas descricoes publicas: International Karate
 * (System 3, 1985) lista ZX Spectrum, Amstrad CPC,
 * Apple II, Atari 8-bit/ST, Commodore 64/16,
 * MS-DOS, MSX e portateis posteriores, sem ZX81.
 * No lugar entrou BOOSTER (ZX81 16K, Software
 * Farm, 1985), confirmado na lista publica de
 * jogos do ZX81 e no catalogo da Sinclair Library,
 * um dos quatro jogos hi-res da Software Farm
 * (Forty Niner, Booster, Rocket Man, Z-Xtricator);
 * as descricoes publicas nao detalham as regras,
 * entao a caverna com mochila propulsora e
 * implementacao original desta conversao (ver
 * adaptacoes no README).
 * Nao havia pasta booster entre os 208 jogos ja
 * convertidos (sequencias 01-52) nem entre os
 * outros pedidos da sequencia 53 (The Way of the
 * Exploding Fist, Barbarian, IK+), conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 53 antes de codar - a pasta booster
 * foi reservada de imediato.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 53 do conjunto ZX 81 - MC 1000. Modo de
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
#define C_PLAYER  2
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
#define C_PLAYER  0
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
#define C_PLAYER  2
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

static void sfx(int kind)
{
    if (kind == 0) {
        beep(192, 10, 2);
        beep(128, 10, 3);
    } else if (kind == 1) {
        beep(500, 10, 5);
    } else if (kind == 3) {
        beep(256, 10, 4);
        beep(192, 10, 4);
        beep(128, 10, 4);
        beep(96, 10, 10);
    } else {
        ay_noise(12, 8);
        beep(510, 9, 8);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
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
 * BOOSTER (ZX81 16K, Software Farm, 1985), um dos
 * jogos hi-res da Software Farm para o ZX81. As
 * descricoes publicas confirmam titulo, editora,
 * ano, plataforma e o carater hi-res, mas nao
 * detalham as regras; a caverna com mochila
 * propulsora abaixo (gravidade, impulso com
 * combustivel, plataformas, celulas de energia,
 * minas em patrulha e portao de saida) e
 * implementacao original desta conversao.
 * Quem comeca escolhe teclado ou joystick. */
#define NPLAT 7
#define NCELL 5
#define NMINE 3
#define NLEV  6
#define ARENA_Y0 30
#define ARENA_Y1 168

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int start_level, paused, frame_no, won;
int score, lives, level, fuel, cells_left, clock_sec;
int px, py, vx, vy, face, grounded, thrusting;
int cells_got, deaths, levels_done, last_clock, last_fuel;
int cell_on[NCELL], mine_x[NMINE], mine_dir[NMINE];
static int prev_input;
static char msg[36];
static unsigned int rng_state;

/* plataformas por fase: x, y (topo), largura; a ultima e o chao */
static const unsigned char plats[NLEV][NPLAT][3] = {
    {{8,168,112},{8,132,34},{86,132,34},{47,104,34},
     {8,76,30},{90,76,30},{47,52,34}},
    {{8,168,112},{20,140,30},{78,140,30},{47,116,34},
     {8,92,28},{92,92,28},{47,64,34}},
    {{8,168,112},{8,128,26},{94,128,26},{34,104,26},
     {68,104,26},{47,80,34},{47,54,34}},
    {{8,168,112},{26,144,26},{76,144,26},{8,116,26},
     {94,116,26},{47,92,34},{47,60,34}},
    {{8,168,112},{8,136,24},{96,136,24},{40,112,20},
     {68,112,20},{24,84,26},{78,84,26}},
    {{8,168,112},{18,142,22},{88,142,22},{47,118,34},
     {8,94,24},{96,94,24},{47,66,34}}
};
/* celulas por fase (x, y); contagem em cells_per */
static const unsigned char cellpos[NLEV][NCELL][2] = {
    {{64,92},{24,120},{104,120},{24,64},{104,64}},
    {{64,104},{35,128},{93,128},{22,80},{106,80}},
    {{64,68},{21,116},{107,116},{47,92},{81,92}},
    {{64,80},{39,132},{89,132},{21,104},{107,104}},
    {{50,100},{20,124},{108,124},{37,72},{91,72}},
    {{64,106},{29,130},{99,130},{20,82},{108,82}}
};
static const unsigned char cells_per[NLEV] = {3,4,4,5,5,5};
/* minas: y, x minimo, x maximo (0 = sem mina) */
static const unsigned char minepos[NLEV][NMINE][3] = {
    {{118,40,88},{0,0,0},{0,0,0}},
    {{126,30,98},{88,30,98},{0,0,0}},
    {{116,24,104},{92,24,104},{0,0,0}},
    {{130,24,104},{104,24,104},{78,40,88}},
    {{124,20,108},{96,20,108},{70,30,98}},
    {{128,20,108},{104,20,108},{80,24,104}}
};

static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 100);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)lives;
}

/* ---------------- desenho -------------------------------------- */
static void draw_arena(void)
{
#ifdef SG6
    rect_el(0, 7, 64, 35, C_BG);
#else
    rect(0, 28, 128, 144, C_SKY);
#endif
    rect(4, ARENA_Y0, 2, 140, C_MTN);
    rect(122, ARENA_Y0, 2, 140, C_MTN);
    rect(4, ARENA_Y0, 120, 2, C_MTN);
}
static void draw_plats(void)
{
    int i;
    for (i = 0; i < NPLAT; i++) {
        int x = plats[level - 1][i][0];
        int y = plats[level - 1][i][1];
        int w = plats[level - 1][i][2];
        rect(x, y, w, i == 0 ? 4 : 3, C_GND);
        rect(x, y, w, 1, C_TXT);
    }
    /* portao de saida sobre a plataforma mais alta */
    {
        int gx = 64, gy = plats[level - 1][6][1];
        unsigned char c = cells_left == 0 ? C_TXT : C_MTN;
        if (level == 5) { gx = 91; gy = 84; }
        rect(gx - 6, gy - 16, 2, 16, c);
        rect(gx + 4, gy - 16, 2, 16, c);
        rect(gx - 6, gy - 16, 12, 2, c);
        if (cells_left == 0)
            rect(gx - 2, gy - 12, 4, 8, C_TXT);
    }
}
static void draw_cells(void)
{
    int i;
    for (i = 0; i < cells_per[level - 1]; i++) {
        int x, y;
        if (!cell_on[i])
            continue;
        x = cellpos[level - 1][i][0];
        y = cellpos[level - 1][i][1];
        rect(x - 2, y - 4, 5, 9, C_TXT);
        rect(x - 1, y - 2, 3, 5, C_MTN);
    }
}
static void draw_mine_at(int i)
{
    int x = mine_x[i];
    int y = minepos[level - 1][i][0];
    if (y == 0)
        return;
    rect(x - 4, y - 1, 9, 3, C_MTN);
    rect(x - 1, y - 4, 3, 9, C_MTN);
    rect(x - 2, y - 2, 5, 5, C_SEL);
}
static void erase_mine_at(int i, int x)
{
    int y = minepos[level - 1][i][0];
    if (y == 0)
        return;
    rect(x - 5, y - 5, 11, 11, C_SKY);
}
static void draw_player(void)
{
    int x = px >> 2, y = py >> 2;
    if (thrusting) {
        rect(x - 2, y + 8, 5, 5, C_TXT);
        rect(x - 1, y + 12, 3, 4, C_MTN);
    }
    rect(x - 3, y - 8, 7, 6, C_CANVAS);      /* capacete */
    rect(x + (face > 0 ? 1 : -3), y - 6, 3, 2, C_SKY);
    rect(x - 4, y - 2, 9, 7, C_SEL);      /* traje */
    rect(x - 4, y + 1, 9, 1, C_TXT);
    rect(x - 6, y - 4, 2, 8, C_GND);         /* mochila */
    rect(x + 4, y - 4, 2, 8, C_GND);
    rect(x - 3, y + 5, 2, 4, C_SEL);      /* pernas */
    rect(x + 1, y + 5, 2, 4, C_SEL);
}
static void erase_player_at(int x, int y)
{
    rect(x - 7, y - 9, 15, 27, C_SKY);
}
static void draw_hud(void)
{
    char buf[40], curto[16];
#ifdef SG6
    memset((void *)0x8000, 0, 96);
#else
    rect(0, 0, 128, 28, C_PANEL);
#endif
    buf[0] = 0; curto[0] = 0;
    scat(buf, "PONTOS ");
    scat_num(buf, "", score);
    scat(buf, " VIDAS ");
    scat_num(buf, "", lives);
    scat_num(curto, "", score);
    scat(curto, " V");
    scat_num(curto, "", lives);
    txt3(2, 0, buf, curto);
    buf[0] = 0; curto[0] = 0;
    scat(buf, "FASE ");
    scat_num(buf, "", level);
    scat(buf, " CEL ");
    scat_num(buf, "", cells_left);
    scat(buf, " TEMPO ");
    scat_num(buf, "", clock_sec);
    scat(curto, "F");
    scat_num(curto, "", level);
    scat(curto, " C");
    scat_num(curto, "", cells_left);
    scat(curto, " T");
    scat_num(curto, "", clock_sec);
    txt3(14, 4, buf, curto);
    last_clock = clock_sec;
    last_fuel = fuel;
}
static void clear_bottom(void)
{
#ifdef SG6
    memset((void *)0x81C0, 0, 64);
    rect(0, 168, 128, 2, C_TXT);
#else
    rect(0, 172, 128, 20, C_PANEL);
    rect(0, 172, 128, 2, C_TXT);
#endif
}
static void draw_panel(void)
{
    char buf[40];
    clear_bottom();
    if (paused) {
        txt3(178, 44, "PAUSA", "PAUSA");
        return;
    }
    if (msg[0]) {
        txt3(178, 44, msg, msg);
        return;
    }
    buf[0] = 0;
    scat(buf, "COMB ");
    scat_num(buf, "", fuel);
    scat(buf, " FOGO SOBE");
    txt3(178, 44, buf, "FOGO SOBE");
    /* barra de combustivel */
    rect(8, 186, 112, 4, C_MTN);
    if (fuel > 0)
        rect(8, 186, fuel * 112 / 100, 4, C_TXT);
}
static void draw_all(void)
{
    int i;
    draw_hud();
    draw_arena();
    draw_plats();
    draw_cells();
    for (i = 0; i < NMINE; i++)
        draw_mine_at(i);
    draw_player();
    draw_panel();
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
#ifdef SG6
    memset((void *)0x8000, 0, 96);
    mini_centered(0, "BOOSTER");
    mini_centered(4, "ZX81");
#else
    rect(0, 0, 128, 28, C_PANEL);
    draw_text_xy(36, 2, "BOOSTER", C_TXT, 2);
    draw_text_xy(52, 14, "ZX81", C_TXT, 2);
#endif
    draw_arena();
    draw_plats();
    draw_cells();
    draw_player();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NIVEL ");
    scat_num(buf, "", start_level);
    scat(buf, " D MUDA M FOGO H");
    txt3(178, 44, buf, "D M FOGO H");
}
static const char *help_lines[6] = {
    "5 8 MOVE", "7 FOGO SOBE",
    "6 DESCE", "PEGUE CELULAS",
    "EVITE MINAS", "SAIA NO PORTAO"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    txt2(6, 0, "AJUDA");
    for (i = 0; i < 6; i++)
        txt2(48 + i * 16, 8 + i * 5, help_lines[i]);
    txt2(168, 41, "M FOGO VOLTA");
}
static void draw_over(void)
{
    char buf[40];
    clear_screen();
#ifdef SG6
    memset((void *)0x8000, 0, 96);
    mini_centered(0, won ? "VITORIA" : "FIM");
    mini_centered(4, "BOOSTER");
#else
    rect(0, 0, 128, 28, C_PANEL);
    draw_text_xy(36, 2, won ? "VITORIA" : "FIM",
                 C_TXT, 2);
    draw_text_xy(36, 14, "BOOSTER", C_TXT, 2);
#endif
    draw_arena();
    draw_plats();
    draw_cells();
    draw_player();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "PONTOS ");
    scat_num(buf, "", score);
    scat(buf, " M NOVO X");
    txt3(178, 44, buf, buf);
}

/* ---------------- regras ---------------------------------------- */
static void place_player(void)
{
    px = 64 << 2;
    py = (ARENA_Y1 - 9) << 2;
    vx = 0;
    vy = 0;
    face = 1;
    grounded = 1;
    thrusting = 0;
}
static void setup_level(void)
{
    int i;
    for (i = 0; i < NCELL; i++)
        cell_on[i] = i < cells_per[level - 1] ? 1 : 0;
    cells_left = cells_per[level - 1];
    for (i = 0; i < NMINE; i++) {
        mine_x[i] = minepos[level - 1][i][1] + 10;
        mine_dir[i] = 1;
    }
    fuel = 100;
    clock_sec = 90;
    place_player();
}
static void game_over(const char *why)
{
    mirror_score();
    game_state = 3;
    set_msg(why);
    draw_over();
    if (won)
        sfx_fanfare();
    else
        sfx_doom();
}
static void lose_life(const char *why)
{
    deaths++;
    lives--;
    mirror_score();
    if (lives <= 0) {
        won = 0;
        game_over(why);
        return;
    }
    set_msg(why);
    fuel = 100;
    clock_sec = 90;
    place_player();
    draw_all();
    sfx_bad();
}
static void next_level(void)
{
    levels_done++;
    score += 500 + fuel * 2 + clock_sec * 5;
    mirror_score();
    if (level >= NLEV) {
        won = 1;
        game_over("CAVERNA LIMPA");
        return;
    }
    level++;
    setup_level();
    set_msg("FASE NOVA");
    draw_all();
    sfx_fanfare();
}
static int gate_x(void) { return level == 5 ? 91 : 64; }
static int gate_y(void)
{
    return level == 5 ? 84 : plats[level - 1][6][1];
}

static void update_game(int input, int pressed)
{
    int i, ox, oy, omine[NMINE];
    (void)pressed;
    ox = px >> 2;
    oy = py >> 2;
    for (i = 0; i < NMINE; i++)
        omine[i] = mine_x[i];

    /* relogio */
    if ((frame_no % 30) == 0 && frame_no > 0) {
        if (clock_sec > 0)
            clock_sec--;
        if (clock_sec == 0) {
            lose_life("SEM TEMPO");
            return;
        }
    }

    /* horizontal */
    if (input & MOVE_LEFT) {
        vx -= 1;
        face = -1;
    }
    if (input & MOVE_RIGHT) {
        vx += 1;
        face = 1;
    }
    if (!(input & (MOVE_LEFT | MOVE_RIGHT))) {
        if (vx > 0) vx--;
        if (vx < 0) vx++;
    }
    vx = clampi(vx, -7, 7);

    /* impulso / gravidade */
    thrusting = 0;
    if ((input & (MOVE_UP | MOVE_FIRE)) && fuel > 0) {
        vy -= 3;
        thrusting = 1;
        fuel -= start_level;
        if (fuel < 0)
            fuel = 0;
        if ((frame_no & 7) == 0)
            tone_short(320);
    }
    vy += 1;
    if (input & MOVE_DOWN)
        vy += 2;
    vy = clampi(vy, -9, 11);

    px += vx;
    py += vy;
    if (px < (14 << 2)) { px = 14 << 2; vx = 0; }
    if (px > (114 << 2)) { px = 114 << 2; vx = 0; }
    if (py < (ARENA_Y0 + 11) << 2) {
        py = (ARENA_Y0 + 11) << 2;
        if (vy < 0) vy = 0;
    }

    /* plataformas: pouso por cima */
    grounded = 0;
    {
        int fx = px >> 2, fy = (py >> 2) + 9;
        int pfy = oy + 9;
        for (i = 0; i < NPLAT; i++) {
            int tx = plats[level - 1][i][0];
            int ty = plats[level - 1][i][1];
            int tw = plats[level - 1][i][2];
            if (vy >= 0 && fx >= tx - 2 && fx <= tx + tw + 2
                && pfy <= ty + 2 && fy >= ty) {
                py = (ty - 9) << 2;
                vy = 0;
                grounded = 1;
            }
        }
    }
    if (grounded && fuel < 100) {
        fuel += 2;
        if (fuel > 100)
            fuel = 100;
    }

    /* minas em patrulha */
    for (i = 0; i < NMINE; i++) {
        int y = minepos[level - 1][i][0];
        int lo, hi, sp;
        if (y == 0)
            continue;
        lo = minepos[level - 1][i][1];
        hi = minepos[level - 1][i][2];
        sp = start_level;
        if ((frame_no & 1) == 0)
            mine_x[i] += mine_dir[i] * sp;
        if (mine_x[i] >= hi) {
            mine_x[i] = hi;
            mine_dir[i] = -1;
        }
        if (mine_x[i] <= lo) {
            mine_x[i] = lo;
            mine_dir[i] = 1;
        }
        if (iabs((px >> 2) - mine_x[i]) < 7
            && iabs((py >> 2) - y) < 9) {
            lose_life("MINA");
            return;
        }
    }

    /* celulas */
    for (i = 0; i < cells_per[level - 1]; i++) {
        int cx, cy;
        if (!cell_on[i])
            continue;
        cx = cellpos[level - 1][i][0];
        cy = cellpos[level - 1][i][1];
        if (iabs((px >> 2) - cx) < 8
            && iabs((py >> 2) - cy) < 11) {
            cell_on[i] = 0;
            cells_left--;
            cells_got++;
            score += 100;
            fuel += 30;
            if (fuel > 100)
                fuel = 100;
            mirror_score();
            set_msg(cells_left == 0 ? "PORTAO ABERTO"
                                    : "CELULA");
            draw_panel();
            tone_short(140);
        }
    }

    /* portao */
    if (cells_left == 0
        && iabs((px >> 2) - gate_x()) < 7
        && iabs((py >> 2) - (gate_y() - 8)) < 10) {
        next_level();
        return;
    }

    /* desenho incremental */
    erase_player_at(ox, oy);
    for (i = 0; i < NMINE; i++)
        if (minepos[level - 1][i][0] != 0)
            erase_mine_at(i, omine[i]);
    draw_plats();
    draw_cells();
    for (i = 0; i < NMINE; i++)
        draw_mine_at(i);
    draw_player();
    if (clock_sec != last_clock || fuel != last_fuel)
        draw_hud();
    if ((frame_no % 15) == 0)
        draw_panel();
}
static void animate(void)
{
    if ((frame_no & 15) == 0) {
        erase_player_at(px >> 2, py >> 2);
        thrusting = thrusting ? 0 : 1;
        draw_plats();
        draw_player();
    }
}
static void reset_all(int state)
{
    game_state = state;
    score = 0;
    lives = 3;
    level = 1;
    cells_got = 0;
    deaths = 0;
    levels_done = 0;
    won = 0;
    paused = 0;
    prev_input = 0;
    rng_state = (unsigned int)(0xACE1U + start_level * 7919
                               + frame_no * 131);
    (void)rng_state;
    set_msg("");
    setup_level();
    mirror_score();
    last_clock = -1;
    last_fuel = -1;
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
    int combo_prev = 0;
    start_level = 1;
    frame_no = 0;
    sound_timer_g = 0;
    bomb_held_g = 0;
    rng_state = 0xACE1U;
    set_msg("");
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
                update_game(input, pressed);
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
