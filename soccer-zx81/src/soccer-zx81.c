/*
 * SOCCER ZX81 MC-1000 - conversao
 * -------------------------------------
 * TROCA DECLARADA: o jogo pedido era Kick Off,
 * mas nao se confirmou edicao ZX81 dele nas
 * descricoes publicas: Kick Off (Anco, Dino Dini,
 * 1989) lista Amiga, Atari ST, ZX Spectrum,
 * Commodore 64, Amstrad CPC, MS-DOS, NES e
 * PlayStation, sem ZX81. No lugar entrou SOCCER
 * (ZX81 16K, Meow Micros, 1983), confirmado no
 * catalogo publico da Sinclair Library como jogo
 * de futebol do ZX81; as descricoes publicas nao
 * detalham as regras, entao a partida cinco
 * contra cinco vista de cima, com bola solta,
 * passe, chute, desarme, goleiros e relogio, e
 * implementacao original desta conversao (ver
 * adaptacoes no README).
 * Nao havia pasta soccer nem soccer-zx81 entre os
 * 204 jogos ja convertidos (sequencias 01-51) nem
 * entre os outros pedidos da sequencia 52 (Match
 * Day, Emlyn Hughes International Soccer,
 * Sensible Soccer), conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 52 antes de codar - a pasta
 * soccer-zx81 foi reservada de imediato (na mesma
 * sequencia ja havia star-soccer, de outro
 * pedido).
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 52 do conjunto ZX 81 - MC 1000. Modo de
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
 * SOCCER (ZX81, Meow Micros, 1983): partida de
 * futebol vista de cima, cinco contra cinco com
 * goleiros, bola solta com fisica propria, passe,
 * chute, desarme e relogio de partida. Quem
 * comeca escolhe teclado ou joystick. */
#define PH_PLAY    0
#define PH_CELEB   1
#define NPL        5
#define PITCH_X0   10
#define PITCH_X1   118
#define PITCH_Y0   34
#define PITCH_Y1   166
#define GOAL_X0    50
#define GOAL_X1    78

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int phase, start_level, paused, frame_no, won;
int score_us, score_cpu, clock_sec;
int shots, passes, tackles, cpu_shots;
int px[NPL], py[NPL], ox[NPL], oy[NPL];
int ball_x, ball_y, ball_vx, ball_vy;
int poss;         /* 0 solta 1 nos 2 cpu */
int carrier, ctrl, face_x, face_y;
int kick_cd, cpu_tackle_cd, pass_timer, celeb_timer;
int gk_timer, last_clock, bob;
int last_scorer, pass_team;
static int prev_input;
static char msg[36];
static unsigned int rng_state;

static const int home_x[NPL] = {64, 36, 92, 64, 64};
static const int home_y[NPL] = {158, 132, 132, 108, 80};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)score_us;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)score_cpu;
}

/* ---------------- desenho -------------------------------------- */
static const unsigned char pitch_lines[][4] = {
    {10,34,108,2},{10,164,108,2},{10,34,2,132},{116,34,2,132},
    {10,99,108,2},{52,88,24,2},{52,110,24,2},{50,92,2,16},
    {76,92,2,16},{63,98,2,4},{38,34,52,2},{38,34,2,18},
    {88,34,2,18},{38,52,52,2},{38,146,52,2},{38,146,2,20},
    {88,146,2,20},{48,30,3,6},{78,30,3,6},{48,30,33,2},
    {48,164,3,6},{78,164,3,6},{48,168,33,2}
};
static void draw_lines(void)
{
    int i;
#ifdef SG6
    /* linhas finas em elementos 64x48 */
    static const unsigned char sg_lines[][4] = {
        {5,8,54,1},{5,41,54,1},{5,8,1,34},{58,8,1,34},
        {5,24,54,1},{26,21,12,1},{26,28,12,1},{25,22,1,6},
        {38,22,1,6},{19,12,26,1},{19,8,1,5},{44,8,1,5},
        {19,37,26,1},{19,37,1,5},{44,37,1,5},{25,7,14,1}
    };
    for (i = 0; i < 16; i++)
        rect_el(sg_lines[i][0], sg_lines[i][1],
                sg_lines[i][2], sg_lines[i][3], C_TXT);
    return;
#endif
    for (i = 0; i < 23; i++)
        rect(pitch_lines[i][0], pitch_lines[i][1],
             pitch_lines[i][2], pitch_lines[i][3], C_TXT);
}
static void draw_pitch(void)
{
#ifdef SG6
    rect_el(0, 7, 64, 35, C_BG);
#else
    rect(0, 28, 128, 144, C_GND);
#endif
    draw_lines();
}
static void draw_entity(int x, int y, unsigned char c,
                        int hollow, int ring)
{
#ifdef SG6
    int ex = x >> 1, ey = y >> 2;
    (void)hollow;
    if (ring)
        sg_plot_el(ex, ey - 3, C_TXT);
    sg_plot_el(ex, ey - 2, C_CANVAS);
    rect_el(ex - 1, ey - 1, 3, 1, c);
    rect_el(ex - 1, ey, 3, 1, c);
    sg_plot_el(ex - 1, ey + 1 + bob, c);
    sg_plot_el(ex + 1, ey + 2 - bob, c);
    return;
#endif
    if (ring)
        rect(x - 1, y - 8, 3, 2, C_TXT);
    rect(x - 2, y - 6, 5, 4, C_CANVAS);      /* cabeca */
    if (hollow) {
        rect(x - 4, y - 2, 9, 6, C_GND);
        rect(x - 4, y - 2, 9, 1, c);
        rect(x - 4, y + 3, 9, 1, c);
        rect(x - 4, y - 2, 1, 6, c);
        rect(x + 4, y - 2, 1, 6, c);
    } else {
        rect(x - 4, y - 2, 9, 6, c);         /* camisa */
        rect(x - 4, y + 1, 9, 1, C_TXT);     /* faixa */
    }
    rect(x - 3, y + 4, 2, 4 + bob, c);       /* pernas */
    rect(x + 1, y + 4, 2, 5 - bob, c);
}
static void erase_entity(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 2, (y >> 2) - 3, 5, 6, C_BG);
#else
    rect(x - 5, y - 9, 11, 18, C_GND);
#endif
}
static void draw_ball(void)
{
#ifdef SG6
    sg_plot_el(ball_x >> 1, ball_y >> 2, C_TXT);
    return;
#endif
    rect(ball_x - 2, ball_y - 2, 5, 5, C_TXT);
    rect(ball_x - 1, ball_y - 1, 3, 3, C_GND);
    rect(ball_x, ball_y, 1, 1, C_TXT);
}
static void erase_ball_at(int x, int y)
{
#ifdef SG6
    rect_el(x >> 1, y >> 2, 1, 1, C_BG);
#else
    rect(x - 3, y - 3, 7, 7, C_GND);
#endif
}
static void draw_players(void)
{
    int i;
    for (i = 0; i < NPL; i++) {
#ifdef MONO
        draw_entity(ox[i], oy[i], C_WAG, 1, 0);
#else
        draw_entity(ox[i], oy[i], C_WAG, 0, 0);
#endif
    }
    for (i = 0; i < NPL; i++)
        draw_entity(px[i], py[i], C_PLAYER, 0,
                    i == ctrl && game_state == 2);
    draw_ball();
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
    scat(buf, "NOS ");
    scat_num(buf, "", score_us);
    scat(buf, " X ");
    scat_num(buf, "", score_cpu);
    scat(buf, " CPU");
    scat_num(curto, "", score_us);
    scat(curto, "X");
    scat_num(curto, "", score_cpu);
    txt3(2, 0, buf, curto);
    buf[0] = 0; curto[0] = 0;
    scat(buf, "TEMPO ");
    scat_num(buf, "", clock_sec / 60);
    scat(buf, ":");
    if (clock_sec % 60 < 10)
        scat(buf, "0");
    scat_num(buf, "", clock_sec % 60);
    scat(buf, " NIVEL ");
    scat_num(buf, "", start_level);
    scat(curto, "T");
    scat_num(curto, "", clock_sec);
    txt3(14, 4, buf, curto);
    last_clock = clock_sec;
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
    scat(buf, "CHUTES ");
    scat_num(buf, "", shots);
    scat(buf, " PASSES ");
    scat_num(buf, "", passes);
    txt3(178, 44, buf, "FOGO CHUTA");
}
static void draw_all(void)
{
    draw_hud();
    draw_pitch();
    draw_players();
    draw_panel();
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
#ifdef SG6
    memset((void *)0x8000, 0, 96);
    mini_centered(0, "SOCCER");
    mini_centered(4, "ZX81");
#else
    rect(0, 0, 128, 28, C_PANEL);
    draw_text_xy(40, 2, "SOCCER", C_TXT, 2);
    draw_text_xy(52, 14, "ZX81", C_TXT, 2);
#endif
    draw_pitch();
    draw_players();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NIVEL ");
    scat_num(buf, "", start_level);
    scat(buf, " D MUDA M FOGO H");
    txt3(178, 44, buf, "D M FOGO H");
}
static const char *help_lines[6] = {
    "5 6 7 8 MOVE", "FOGO CHUTA",
    "B PASSA", "FOGO DESARMA",
    "GOL NA TRAVE", "RELOGIO MANDA"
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
    mini_centered(0, won == 1 ? "VITORIA" :
                  won == 2 ? "EMPATE" : "DERROTA");
    mini_centered(4, "SOCCER");
#else
    rect(0, 0, 128, 28, C_PANEL);
    draw_text_xy(32, 2, won == 1 ? "VITORIA" :
                 won == 2 ? "EMPATE" : "DERROTA", C_TXT, 2);
    draw_text_xy(40, 14, "SOCCER", C_TXT, 2);
#endif
    draw_pitch();
    draw_players();
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NOS ");
    scat_num(buf, "", score_us);
    scat(buf, " X ");
    scat_num(buf, "", score_cpu);
    scat(buf, " M NOVO X");
    txt3(178, 44, buf, buf);
}

/* ---------------- regras ---------------------------------------- */
static void set_msg(const char *a)
{
    scopy(msg, a);
}
static void kickoff(int team)
{
    int i;
    for (i = 0; i < NPL; i++) {
        px[i] = home_x[i];
        py[i] = home_y[i];
        ox[i] = home_x[i];
        oy[i] = 200 - home_y[i];
    }
    ball_x = 64;
    ball_y = 100;
    ball_vx = 0;
    ball_vy = 0;
    poss = team;
    carrier = 4;
    if (team == 1) {
        py[4] = 106;
        ctrl = 4;
    } else {
        oy[4] = 94;
        ctrl = 3;
    }
    face_x = 0;
    face_y = -1;
    kick_cd = 0;
    cpu_tackle_cd = 90;
    pass_timer = 0;
    gk_timer = 0;
    phase = PH_PLAY;
}
static void game_over(const char *why)
{
    mirror_score();
    if (score_us > score_cpu)
        won = 1;
    else if (score_us == score_cpu)
        won = 2;
    else
        won = 0;
    game_state = 3;
    set_msg(why);
    draw_over();
    if (won == 1)
        sfx_fanfare();
    else if (won == 0)
        sfx_doom();
    else
        sfx_ok();
}
static void goal_scored(int team)
{
    if (team == 1)
        score_us++;
    else
        score_cpu++;
    mirror_score();
    last_scorer = team;
    phase = PH_CELEB;
    celeb_timer = 70;
    set_msg(team == 1 ? "GOOOL NOSSO!" : "GOL DA CPU");
    draw_hud();
    draw_panel();
    if (team == 1)
        sfx_fanfare();
    else
        sfx_bad();
}
static void nearest_ctrl(void)
{
    int i, best, d;
    if (poss == 1) {
        ctrl = carrier;
        return;
    }
    best = 9999;
    for (i = 1; i < NPL; i++) {
        d = iabs(px[i] - ball_x) + iabs(py[i] - ball_y);
        if (d < best) {
            best = d;
            ctrl = i;
        }
    }
}
static void move_toward(int *x, int *y, int tx, int ty)
{
    if (*x < tx) (*x)++;
    else if (*x > tx) (*x)--;
    if (*y < ty) (*y)++;
    else if (*y > ty) (*y)--;
    *x = clampi(*x, PITCH_X0 + 5, PITCH_X1 - 5);
    *y = clampi(*y, PITCH_Y0 + 6, PITCH_Y1 - 6);
}
static void do_pass(int team)
{
    int i, best, d, tx, ty;
    int *xs = team == 1 ? px : ox;
    int *ys = team == 1 ? py : oy;
    best = 9999;
    tx = 64;
    ty = team == 1 ? 80 : 120;
    for (i = 1; i < NPL; i++) {
        if (i == carrier)
            continue;
        d = iabs(xs[i] - xs[carrier])
          + iabs(ys[i] - ys[carrier]);
        if (team == 1 && ys[i] < ys[carrier])
            d -= 20;
        if (team == 2 && ys[i] > ys[carrier])
            d -= 20;
        if (d < best) {
            best = d;
            tx = xs[i];
            ty = ys[i];
        }
    }
    if (team == 1)
        passes++;
    ball_vx = clampi((tx - ball_x) / 5, -4, 4);
    ball_vy = clampi((ty - ball_y) / 5, -4, 4);
    if (ball_vx == 0 && tx != ball_x)
        ball_vx = tx > ball_x ? 2 : -2;
    if (ball_vy == 0 && ty != ball_y)
        ball_vy = ty > ball_y ? 2 : -2;
    if (ball_vx == 0 && ball_vy == 0)
        ball_vy = team == 1 ? -3 : 3;
    poss = 0;
    pass_team = team;
    kick_cd = 6;
    pass_timer = 34;
    tone_short(160);
    draw_panel();
}
static void do_shoot(void)
{
    int aim;
    shots++;
    aim = 64 + face_x * 13;
    ball_vx = clampi((aim - ball_x) / 9, -3, 3);
    if (face_y > 0)
        ball_vy = 5;
    else
        ball_vy = -5;
    if (face_x != 0 && face_y == 0)
        ball_vx = face_x * 4;
    poss = 0;
    kick_cd = 16;
    pass_timer = 0;
    tone_short(90);
    draw_panel();
}
static void cpu_shoot(void)
{
    int aim;
    cpu_shots++;
    aim = 64 + (int)(rnd() % 25) - 12;
    ball_vx = clampi((aim - ball_x) / 9, -3, 3);
    ball_vy = 5;
    poss = 0;
    kick_cd = 16;
    pass_timer = 0;
    tone_short(120);
}
static void fire_action(int input)
{
    if (poss == 1 && carrier == ctrl) {
        if (input & (MOVE_UP | MOVE_DOWN |
                     MOVE_LEFT | MOVE_RIGHT))
            do_shoot();
        else
            do_pass(1);
    } else if (poss == 2) {
        int d = iabs(px[ctrl] - ox[carrier])
              + iabs(py[ctrl] - oy[carrier]);
        if (d < 13) {
            poss = 1;
            carrier = ctrl;
            tackles++;
            cpu_tackle_cd = 70;
            set_msg("DESARME!");
            tone_short(110);
            draw_panel();
        } else {
            move_toward(&px[ctrl], &py[ctrl],
                        ox[carrier], oy[carrier]);
            move_toward(&px[ctrl], &py[ctrl],
                        ox[carrier], oy[carrier]);
        }
    } else if (poss == 0) {
        move_toward(&px[ctrl], &py[ctrl], ball_x, ball_y);
    }
}
static void ai_step(void)
{
    int i, shift, tx, ty, near_i, near_d, d, near_us;
    shift = (ball_y - 100) / 5;
    near_us = 4;
    near_d = 9999;
    for (i = 1; i < NPL; i++) {
        if (i == ctrl)
            continue;
        d = iabs(px[i] - ball_x) + iabs(py[i] - ball_y);
        if (d < near_d) {
            near_d = d;
            near_us = i;
        }
    }
    /* companheiros fora do controle */
    for (i = 0; i < NPL; i++) {
        if (i == ctrl)
            continue;
        if (i == 0) {
            tx = clampi(ball_x, GOAL_X0, GOAL_X1);
            ty = 158;
        } else if (poss == 0 && pass_timer > 0
                   && pass_team == 1 && i == near_us) {
            tx = ball_x; ty = ball_y;
        } else {
            tx = home_x[i];
            ty = home_y[i] + shift;
        }
        if ((frame_no & 1) == 0 || i == 0
            || (poss == 0 && pass_timer > 0
                && pass_team == 1 && i == near_us))
            move_toward(&px[i], &py[i], tx, ty);
    }
    /* adversarios */
    near_i = 4;
    near_d = 9999;
    for (i = 1; i < NPL; i++) {
        d = iabs(ox[i] - ball_x) + iabs(oy[i] - ball_y);
        if (d < near_d) {
            near_d = d;
            near_i = i;
        }
    }
    for (i = 0; i < NPL; i++) {
        if (i == 0) {
            tx = clampi(ball_x, GOAL_X0, GOAL_X1);
            ty = 42;
            if ((frame_no & 1) == 0)
                move_toward(&ox[i], &oy[i], tx, ty);
            continue;
        }
        if (poss == 2 && i == carrier) {
            /* conduz rumo ao nosso gol */
            tx = 64 + ((frame_no >> 4) & 1 ? 14 : -14);
            ty = 158;
            if (oy[i] > 136) {
                cpu_shoot();
                continue;
            }
            if (iabs(px[ctrl] - ox[i])
                + iabs(py[ctrl] - oy[i]) < 12
                 && (rnd() % 30) == 0) {
                do_pass(2);
                continue;
            }
            move_toward(&ox[i], &oy[i], tx, ty);
            continue;
        }
        if (poss == 1 && i == near_i) {
            /* o mais perto pressiona o portador */
            if (start_level >= 2 || (frame_no & 1) == 0)
                move_toward(&ox[i], &oy[i],
                            px[carrier], py[carrier]);
            d = iabs(ox[i] - px[carrier])
              + iabs(oy[i] - py[carrier]);
            if (d < 9 && cpu_tackle_cd == 0
                && carrier != 0) {
                poss = 2;
                carrier = i;
                cpu_tackle_cd = 80;
                set_msg("PERDEMOS A BOLA");
                tone_short(240);
                draw_panel();
                nearest_ctrl();
            }
            continue;
        }
        if (poss == 0 && i == near_i
            && (pass_timer == 0 || pass_team == 2)) {
            if ((frame_no & 1) == 0)
                move_toward(&ox[i], &oy[i], ball_x, ball_y);
            continue;
        }
        tx = home_x[i];
        ty = 200 - home_y[i] + shift;
        if ((frame_no & 1) == 0)
            move_toward(&ox[i], &oy[i], tx, ty);
    }
    /* goleiro com a bola devolve o jogo */
    if (poss != 0 && carrier == 0) {
        gk_timer++;
        if (gk_timer > 45) {
            gk_timer = 0;
            do_pass(poss);
        }
    } else {
        gk_timer = 0;
    }
}
static void ball_step(void)
{
    int i;
    if (poss == 1) {
        ball_x = px[carrier] + face_x * 5;
        ball_y = py[carrier] + face_y * 6;
        if (carrier == 0) {
            ball_x = px[0];
            ball_y = py[0] - 7;
        }
        ball_vx = 0;
        ball_vy = 0;
        return;
    }
    if (poss == 2) {
        ball_x = ox[carrier];
        ball_y = oy[carrier] + 7;
        if (carrier == 0)
            ball_y = oy[0] + 7;
        ball_vx = 0;
        ball_vy = 0;
        return;
    }
    ball_x += ball_vx;
    ball_y += ball_vy;
    if ((frame_no % 7) == 0) {
        if (ball_vx > 0) ball_vx--;
        else if (ball_vx < 0) ball_vx++;
        if (ball_vy > 1) ball_vy--;
        else if (ball_vy < -1) ball_vy++;
    }
    if (ball_x < PITCH_X0 + 3) {
        ball_x = PITCH_X0 + 3;
        ball_vx = iabs(ball_vx);
        if (ball_vx == 0) ball_vx = 1;
    }
    if (ball_x > PITCH_X1 - 3) {
        ball_x = PITCH_X1 - 3;
        ball_vx = -iabs(ball_vx);
        if (ball_vx == 0) ball_vx = -1;
    }
    if (ball_y <= PITCH_Y0 + 1) {
        if (ball_x >= GOAL_X0 && ball_x <= GOAL_X1) {
            goal_scored(1);
            return;
        }
        /* tiro de meta da CPU */
        poss = 2;
        carrier = 0;
        set_msg("TIRO DE META CPU");
        draw_panel();
        return;
    }
    if (ball_y >= PITCH_Y1 - 1) {
        if (ball_x >= GOAL_X0 && ball_x <= GOAL_X1) {
            goal_scored(2);
            return;
        }
        poss = 1;
        carrier = 0;
        ctrl = 0;
        set_msg("TIRO DE META");
        draw_panel();
        return;
    }
    if (kick_cd > 0)
        return;
    /* recepcao / interceptacao / defesa do goleiro */
    {
        int team;
        for (team = 1; team <= 2; team++) {
            int *xs = team == 1 ? px : ox;
            int *ys = team == 1 ? py : oy;
            for (i = 0; i < NPL; i++) {
                int rad = 6;
                if (i == 0 && iabs(ball_vy) >= 4)
                    rad = 3;
                if (pass_timer > 0 && pass_team == team
                    && i != 0)
                    rad = 9;
                if (pass_timer > 0 && pass_team == team
                    && i == carrier)
                    continue;
                if (iabs(xs[i] - ball_x) < rad
                    && iabs(ys[i] - ball_y) < 7) {
                    poss = team;
                    carrier = i;
                    pass_timer = 0;
                    if (team == 1)
                        ctrl = i;
                    if (i == 0)
                        set_msg(team == 1
                                ? "DEFESA DO GOLEIRO"
                                : "GOLEIRO DEFENDEU");
                    draw_panel();
                    if (team == 2)
                        nearest_ctrl();
                    return;
                }
            }
        }
    }
}
static void update_game(int input, int pressed, int bomb_edge)
{
    int i, obx, oby;
    int opx[NPL], opy[NPL], oox[NPL], ooy[NPL];
    if (phase == PH_CELEB) {
        if (celeb_timer > 0)
            celeb_timer--;
        if (celeb_timer == 0) {
            set_msg("");
            kickoff(last_scorer == 1 ? 2 : 1);
            if (msg[0] == 0)
                set_msg("SAIDA DE BOLA");
            draw_all();
        }
        return;
    }
    for (i = 0; i < NPL; i++) {
        opx[i] = px[i]; opy[i] = py[i];
        oox[i] = ox[i]; ooy[i] = oy[i];
    }
    obx = ball_x; oby = ball_y;
    if (kick_cd > 0) kick_cd--;
    if (cpu_tackle_cd > 0) cpu_tackle_cd--;
    if (pass_timer > 0) pass_timer--;
    /* relogio */
    if ((frame_no % 30) == 0 && frame_no > 0) {
        if (clock_sec > 0)
            clock_sec--;
        if (clock_sec == 0) {
            game_over("FIM DE JOGO");
            return;
        }
    }
    /* jogador controlado */
    if (input & MOVE_LEFT) {
        px[ctrl]--;
        face_x = -1; face_y = 0;
    }
    if (input & MOVE_RIGHT) {
        px[ctrl]++;
        face_x = 1; face_y = 0;
    }
    if (input & MOVE_UP) {
        py[ctrl]--;
        face_y = -1;
        if (!(input & (MOVE_LEFT | MOVE_RIGHT)))
            face_x = 0;
    }
    if (input & MOVE_DOWN) {
        py[ctrl]++;
        face_y = 1;
        if (!(input & (MOVE_LEFT | MOVE_RIGHT)))
            face_x = 0;
    }
    px[ctrl] = clampi(px[ctrl], PITCH_X0 + 5, PITCH_X1 - 5);
    py[ctrl] = clampi(py[ctrl], PITCH_Y0 + 6, PITCH_Y1 - 6);
    if (pressed & MOVE_FIRE)
        fire_action(input);
    if (bomb_edge && poss == 1 && carrier == ctrl)
        do_pass(1);
    if (game_state != 2)
        return;
    ai_step();
    if ((frame_no % 20) == 0)
        nearest_ctrl();
    ball_step();
    if (game_state != 2)
        return;
    bob = (frame_no >> 2) & 1;
    /* desenho incremental: apaga so quem se mexeu */
    for (i = 0; i < NPL; i++) {
        if (opx[i] != px[i] || opy[i] != py[i])
            erase_entity(opx[i], opy[i]);
        if (oox[i] != ox[i] || ooy[i] != oy[i])
            erase_entity(oox[i], ooy[i]);
    }
    if (obx != ball_x || oby != ball_y)
        erase_ball_at(obx, oby);
    draw_lines();
    draw_players();
    if (clock_sec != last_clock)
        draw_hud();
}
static void animate(void)
{
    if ((frame_no & 7) == 0) {
        int i;
        for (i = 0; i < NPL; i++) {
            erase_entity(px[i], py[i]);
            erase_entity(ox[i], oy[i]);
        }
        erase_ball_at(ball_x, ball_y);
        bob = bob ? 0 : 1;
        draw_lines();
        draw_players();
    }
}
static void reset_all(int state)
{
    game_state = state;
    score_us = 0;
    score_cpu = 0;
    clock_sec = 60 + start_level * 60;
    shots = 0;
    passes = 0;
    tackles = 0;
    cpu_shots = 0;
    won = 0;
    paused = 0;
    bob = 0;
    prev_input = 0;
    rng_state = (unsigned int)(0xACE1U + start_level * 7919
                               + frame_no * 131);
    set_msg("");
    kickoff(1);
    mirror_score();
    last_clock = -1;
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
    int bomb_prev = 0;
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
        int bomb_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        bomb_edge = 0;
        if (bomb_held_g && !bomb_prev)
            bomb_edge = 1;
        bomb_prev = bomb_held_g;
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
                game_over("ABANDONOU");
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                draw_panel();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                draw_panel();
            } else if (!paused) {
                update_game(input, pressed, bomb_edge);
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
