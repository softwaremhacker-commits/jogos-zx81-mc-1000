/*
 * CITY OF XON ZX81 MC-1000 - conversao
 * ------------------------------------
 * TROCA DECLARADA: o jogo pedido era Zaxxon, mas
 * nao se confirmou edicao ZX81 classica dele nas
 * descricoes publicas: as conversoes de Zaxxon
 * (Sega, 1981/82) listam ZX Spectrum e outras
 * maquinas, sem ZX81; no ZX81/TS1000 o titulo
 * equivalente e CITY OF XON (PleasanTrees
 * Programming, 16K), descrito publicamente como
 * "Zaxxon for the ZX81/TS1000": tiro isometrico
 * sobre uma crista fortificada, nave subindo e
 * descendo, duas armas (disruptor mais potente e
 * phaser), armadura liga/desliga, combustivel
 * gasto ao mover, atirar e manter a armadura,
 * reposto com gancho ou convertendo pontos;
 * bater ou ficar sem combustivel encerra o jogo;
 * com 300000 pontos (ou duas horas) surge a
 * chance de agarrar Xon com o gancho. Obstaculos
 * descritos: baterias de fotons, silos, fabricas
 * de robos, castelo e campos de radiacao, com
 * janelas de combustivel, tempo, pontos e status.
 * Nao havia pasta city-of-xon entre os 188 jogos
 * ja convertidos (sequencias 01-47) nem entre os
 * outros pedidos da sequencia 48 (Congo Bongo,
 * Tapper, Spy Hunter), conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 48 antes de codar.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 48 do conjunto ZX 81 - MC 1000. Modo de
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
 * CITY OF XON: voo isometrico sobre a fortaleza da
 * crista. 5/8 mudam a profundidade (entrar/sair da
 * tela), 7/6 a altitude; a sombra no chao e o
 * altimetro mostram a altura. M = phaser (fraco,
 * barato), N = disruptor (forte, 3x o combustivel),
 * S liga/desliga a armadura (escudo), G lanca o
 * gancho (combustivel e, no fim, o proprio Xon),
 * C converte pontos em combustivel. Mover, atirar
 * e manter a armadura gastam combustivel; bater ou
 * ficar sem combustivel encerra o jogo. Aos 3000
 * pontos (escala declarada dos 300000 originais)
 * Xon aparece e deve ser agarrado com o gancho. */
#if defined(SG6)
#define C_SKY    4
#define C_GND    0
#define C_SHIP   1
#define C_SHIP2  3
#define C_TGT    3
#define C_TGT2   1
#define C_FUELT  1
#define C_RAD    3
#define C_SHOT   1
#define C_MISS   3
#define C_SHADOW 4
#elif defined(MONO)
#define C_SKY    1
#define C_GND    1
#define C_SHIP   0
#define C_SHIP2  0
#define C_TGT    0
#define C_TGT2   0
#define C_FUELT  0
#define C_RAD    0
#define C_SHOT   0
#define C_MISS   0
#define C_SHADOW 0
#else
#define C_SKY    2
#define C_GND    0
#define C_SHIP   1
#define C_SHIP2  3
#define C_TGT    3
#define C_TGT2   1
#define C_FUELT  1
#define C_RAD    3
#define C_SHOT   1
#define C_MISS   3
#define C_SHADOW 2
#endif

/* tipos de alvo: 0 combustivel 1 bateria 2 silo
 * 3 fabrica 4 castelo 5 radiacao 6 Xon */
static const unsigned char tgt_h[7] =
    {10, 14, 18, 22, 26, 34, 30};
static const unsigned char tgt_hp0[7] =
    {1, 1, 2, 3, 3, 99, 99};
static const int tgt_pts[7] =
    {50, 100, 150, 250, 300, 0, 0};

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, level, start_level, paused, frame_no, won;
int ship_depth, ship_alt, fuel, armour, xon_state;
int kills, shots, grapples, converts, armour_saves;
int freeze_t, spawn_t, scroll_off;
int target_x[8], target_depth[8], target_type[8];
int target_hp[8], target_alive[8];
int shot_x[4], shot_alt[4], shot_depth[4];
int shot_pow[4], shot_alive[4];
int miss_x[4], miss_alt[4], miss_depth[4], miss_alive[4];
int action_g;     /* 1 armadura 2 gancho 3 converter */
static int prev_sx, prev_sy, prev_depth, prev_scroll;
static int prev_tx[8], prev_tdepth[8], prev_ttype[8];
static int prev_talive[8];
static int prev_shx[4], prev_shalt[4], prev_shdepth[4];
static int prev_shalive[4];
static int prev_mx[4], prev_malt[4], prev_mdepth[4];
static int prev_malive[4];
static int shot_cd, fuel_t, scroll_t, move_t, miss_t;
static char msg[28];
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
static int ship_sx(void) { return 10 + ship_depth * 4; }
static int ground_y(int depth) { return 134 - depth * 3; }
static int alt_y(int depth, int alt)
{
    return ground_y(depth) - alt - (alt >> 1);
}
static int ship_sy(void)
{
    return alt_y(ship_depth, ship_alt) - 8;
}
static int iabs(int v) { return v < 0 ? -v : v; }

/* ---------------- desenho -------------------------------------- */
static void clear_top(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 0; i < 96; i++)
        v[i] = 0;
#else
    rect(0, 0, 128, 28, C_BG);
#endif
}
static void clear_bottom(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 416; i < 512; i++)
        v[i] = 0;
#else
    rect(0, 156, 128, 36, C_BG);
#endif
}
static void draw_stripes(void)
{
    int i;
    /* faixas diagonais da crista, rolando */
    for (i = 0; i < 9; i++) {
        int x = i * 16 - (scroll_off & 15);
        rect(x, 146, 6, 2, C_TGT2);
        rect(x + 6, 126, 6, 2, C_TGT2);
        rect(x + 12, 108, 6, 2, C_TGT2);
    }
}
static void draw_ground(void)
{
    rect(0, 92, 128, 64, C_GND);
    draw_stripes();
    rect(0, 92, 128, 2, C_TGT2);
}
static void draw_target_at(int i)
{
    int x = target_x[i];
    int base = ground_y(target_depth[i]);
    int h = tgt_h[target_type[i]];
    int top = base - h;
    switch (target_type[i]) {
    case 0:                     /* tanque de combustivel */
        rect(x, top + 2, 12, h - 2, C_FUELT);
        rect(x + 3, top, 6, 3, C_TGT);
        rect(x + 4, top + 5, 4, 4, C_SKY);
        break;
    case 1:                     /* bateria de fotons */
        rect(x, top + 6, 12, h - 6, C_TGT);
        rect(x + 4, top, 4, 7, C_TGT2);
        rect(x + 2, top + 8, 8, 3, C_TGT2);
        break;
    case 2:                     /* silo de misseis */
        rect(x + 1, top + 4, 10, h - 4, C_TGT);
        rect(x + 4, top, 4, 6, C_TGT2);
        rect(x + 5, top - 2, 2, 3, C_SHIP2);
        break;
    case 3:                     /* fabrica de robos */
        rect(x, top + 8, 14, h - 8, C_TGT);
        rect(x + 2, top, 3, 9, C_TGT2);
        rect(x + 9, top + 3, 3, 6, C_TGT2);
        rect(x + 4, top + 12, 6, 4, C_SKY);
        break;
    case 4:                     /* castelo */
        rect(x, top + 6, 14, h - 6, C_TGT);
        rect(x, top, 4, 8, C_TGT);
        rect(x + 10, top, 4, 8, C_TGT);
        rect(x + 5, top + 12, 4, 8, C_SKY);
        break;
    case 5:                     /* campo de radiacao */
        rect(x + 5, top, 3, h, C_RAD);
        rect(x + 1, top + 6, 11, 3, C_RAD);
        rect(x + 1, top + 16, 11, 3, C_RAD);
        rect(x + 1, top + 26, 11, 3, C_RAD);
        break;
    default:                    /* XON */
        rect(x + 2, top + 10, 12, h - 10, C_TGT);
        rect(x + 4, top, 8, 10, C_TGT2);
        rect(x + 5, top + 3, 2, 2, C_SKY);
        rect(x + 9, top + 3, 2, 2, C_SKY);
        rect(x - 2, top + 12, 4, 12, C_TGT);
        rect(x + 14, top + 12, 4, 12, C_TGT);
        break;
    }
}
static void draw_ship(void)
{
    int x = ship_sx(), y = ship_sy();
    /* sombra no chao: marca a posicao/altura */
    rect(x + 1, ground_y(ship_depth) - 2, 14, 2, C_SHADOW);
    if (armour)
        rect(x - 2, y - 2, 20, 12, C_TGT2);
    rect(x, y + 3, 14, 4, C_SHIP);          /* fuselagem */
    rect(x + 12, y + 2, 5, 3, C_SHIP);      /* nariz */
    rect(x + 5, y, 5, 3, C_SHIP2);          /* cabine */
    rect(x + 3, y + 6, 7, 3, C_SHIP2);      /* asa */
    rect(x - 2, y + 1, 3, 5, C_SHIP2);      /* cauda */
}
static void draw_entities(void)
{
    int i;
    for (i = 0; i < 8; i++)
        if (target_alive[i])
            draw_target_at(i);
    for (i = 0; i < 4; i++)
        if (miss_alive[i])
            rect(miss_x[i],
                 alt_y(miss_depth[i], miss_alt[i]) - 4,
                 6, 3, C_MISS);
    for (i = 0; i < 4; i++)
        if (shot_alive[i])
            rect(shot_x[i],
                 alt_y(shot_depth[i], shot_alt[i]) - 4,
                 shot_pow[i] > 1 ? 9 : 6, 2, C_SHOT);
    draw_ship();
}
static void save_prev(void)
{
    int i;
    prev_scroll = scroll_off;
    prev_sx = ship_sx();
    prev_sy = ship_sy();
    prev_depth = ship_depth;
    for (i = 0; i < 8; i++) {
        prev_tx[i] = target_x[i];
        prev_tdepth[i] = target_depth[i];
        prev_ttype[i] = target_type[i];
        prev_talive[i] = target_alive[i];
    }
    for (i = 0; i < 4; i++) {
        prev_shx[i] = shot_x[i];
        prev_shalt[i] = shot_alt[i];
        prev_shdepth[i] = shot_depth[i];
        prev_shalive[i] = shot_alive[i];
        prev_mx[i] = miss_x[i];
        prev_malt[i] = miss_alt[i];
        prev_mdepth[i] = miss_depth[i];
        prev_malive[i] = miss_alive[i];
    }
}
/* apaga uma caixa respeitando ceu (y<92) e chao */
static void erase_box(int x, int y, int w, int h)
{
    if (y < 92) {
        int hh = h;
        if (y + hh > 92)
            hh = 92 - y;
        rect(x, y, w, hh, C_SKY);
    }
    if (y + h > 92) {
        int yy = y < 92 ? 92 : y;
        rect(x, yy, w, y + h - yy, C_GND);
    }
}
static void erase_prev(void)
{
    int i;
    erase_box(prev_sx - 3, prev_sy - 3, 23, 15);
    erase_box(prev_sx, ground_y(prev_depth) - 3, 16, 4);
    for (i = 0; i < 8; i++) {
        if (prev_talive[i]) {
            int base = ground_y(prev_tdepth[i]);
            int top = base - tgt_h[prev_ttype[i]];
            erase_box(prev_tx[i] - 3, top - 3, 22,
                      base - top + 5);
        }
    }
    for (i = 0; i < 4; i++) {
        if (prev_shalive[i])
            erase_box(prev_shx[i] - 1,
                      alt_y(prev_shdepth[i], prev_shalt[i])
                      - 5, 11, 4);
        if (prev_malive[i])
            erase_box(prev_mx[i] - 1,
                      alt_y(prev_mdepth[i], prev_malt[i])
                      - 5, 8, 5);
    }
}
static void draw_arena(void)
{
    rect(0, 28, 128, 64, C_SKY);
    draw_ground();
    draw_entities();
    save_prev();
}
static void hud_pair(char *buf, char *curto,
                     const char *label, int v,
                     const char *sh)
{
    scat(buf, label);
    scat_num(buf, "", v);
    scat(curto, sh);
    scat_num(curto, "", v);
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    buf[0] = 0;
    curto[0] = 0;
    hud_pair(buf, curto, "PONTOS ", score, "P");
    hud_pair(buf, curto, " COMB ", fuel, " C");
    txt3(2, 0, buf, curto);
    buf[0] = 0;
    curto[0] = 0;
    hud_pair(buf, curto, "ALT ", ship_alt, "A");
    scat(buf, armour ? " ESCUDO ON" : " ESCUDO OFF");
    scat(curto, armour ? " E1" : " E0");
    hud_pair(buf, curto, " NV ", level, " N");
    txt3(14, 4, buf, curto);
}
static void draw_msg(void)
{
    clear_bottom();
    if (msg[0])
        txt2(162, 40, msg);
    txt3(176, 44, "M PHASER N DISRUPTOR G GANCHO",
         "M N G S");
}
static void draw_all(void)
{
    draw_hud();
    draw_arena();
    draw_msg();
}

/* ---------------- telas ----------------------------------------- */
static void num_line(int y, int ysg, const char *pre, int v)
{
    char buf[24];
    num_buf(buf, pre, v, "");
    txt2(y, ysg, buf);
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("CITY OF XON");
    txt3(16, 4, "ZAXXON DO ZX81", "ZAXXON ZX81");
    draw_arena();
    clear_bottom();
    num_buf(buf, "NIVEL ", start_level, "  D MUDA");
    txt3(160, 40, buf, "D NIVEL");
    txt3(172, 44, "M FOGO JOGA  H AJUDA", "M FOGO H");
    txt3(184, 44, "3000 PTS: GANCHO EM XON", "");
}
static const char *help_lines[8] = {
    "5 8 PROFUND", "7 6 ALTITUDE",
    "M PHASER", "N DISRUPTOR",
    "G GANCHO", "S ESCUDO",
    "C PTS-COMB", "3000 XON G"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    for (i = 0; i < 8; i++)
        txt2(40 + i * 14, 6 + i * 4, help_lines[i]);
    txt2(168, 41, "M FOGO VOLTA");
}
static void draw_over(void)
{
    clear_screen();
    big_title(won ? "VENCEU!" : "FIM DE JOGO");
    draw_arena();
    clear_bottom();
    num_line(160, 40, "PONTOS ", score);
    {
        char buf[24];
        num_buf(buf, "ALVOS ", kills, "");
        txt3(172, 44, buf, "M NOVO X");
    }
    txt3(184, 44, "M FOGO NOVO  X TITULO", "");
}

/* ---------------- regras ---------------------------------------- */
static void place_target(int i, int x, int depth, int type)
{
    target_x[i] = x;
    target_depth[i] = depth;
    target_type[i] = type;
    target_hp[i] = tgt_hp0[type];
    target_alive[i] = 1;
}
static void setup_field(void)
{
    int i;
    ship_depth = 6;
    ship_alt = 24;
    fuel = 100;
    armour = 0;
    xon_state = 0;
    shot_cd = 0;
    fuel_t = 0;
    scroll_t = 0;
    move_t = 0;
    miss_t = 90;
    spawn_t = 70;
    scroll_off = 0;
    for (i = 0; i < 4; i++) {
        shot_alive[i] = 0;
        miss_alive[i] = 0;
    }
    for (i = 0; i < 8; i++)
        target_alive[i] = 0;
    place_target(0, 78, 4, 0);
    place_target(1, 100, 8, 1);
    place_target(2, 118, 2, 4);
}
static void reset_all(int state, const char *m)
{
    game_state = state;
    level = start_level;
    score = 0;
    kills = 0;
    shots = 0;
    grapples = 0;
    converts = 0;
    armour_saves = 0;
    paused = 0;
    won = 0;
    freeze_t = 0;
    action_g = 0;
    rng_state = (unsigned int)(0xACE1U + level * 7919 + state);
    setup_field();
    scopy(msg, m);
    mirror_score();
    if (state == 0)
        draw_title();
    else
        draw_all();
}
static void setup_title(void) { reset_all(0, ""); }
static void new_game(void) { reset_all(2, "DESTRUA E VOE!"); }
static void game_over(int win, const char *why)
{
    won = win;
    game_state = 3;
    scopy(msg, why);
    mirror_score();
    draw_over();
    if (win)
        sfx_fanfare();
    else
        sfx_doom();
}
static void add_score(int pts)
{
    score += pts;
    mirror_score();
    draw_hud();
    if (score >= 3000 && xon_state == 0
        && game_state == 2) {
        int i;
        xon_state = 1;
        for (i = 0; i < 8; i++) {
            if (!target_alive[i]) {
                place_target(i, 122, 6, 6);
                break;
            }
        }
        scopy(msg, "XON! GANCHO G!");
        draw_msg();
        sfx_enc();
    }
}
static void spend_fuel(int n)
{
    fuel -= n;
    if (fuel < 0)
        fuel = 0;
}
static void fire_weapon(int pow)
{
    int i, cost;
    cost = pow > 1 ? 3 : 1;
    if (fuel < cost)
        return;
    for (i = 0; i < 4; i++) {
        if (!shot_alive[i]) {
            shot_alive[i] = 1;
            shot_pow[i] = pow;
            shot_x[i] = ship_sx() + 16;
            shot_alt[i] = ship_alt;
            shot_depth[i] = ship_depth;
            shot_cd = pow > 1 ? 16 : 10;
            shots++;
            spend_fuel(cost);
            tone_short(pow > 1 ? 70 : 110);
            draw_hud();
            return;
        }
    }
}
static void do_grapple(void)
{
    int i, sx = ship_sx();
    for (i = 0; i < 8; i++) {
        if (!target_alive[i])
            continue;
        if (iabs(target_x[i] - sx) > 20)
            continue;
        if (iabs(target_depth[i] - ship_depth) > 2)
            continue;
        if (target_type[i] == 6) {
            if (ship_alt > 38)
                continue;
            target_alive[i] = 0;
            grapples++;
            xon_state = 2;
            add_score(1000);
            game_over(1, "XON CAPTURADO!");
            return;
        }
        if (target_type[i] == 0 && ship_alt <= 30) {
            target_alive[i] = 0;
            grapples++;
            fuel += 35;
            if (fuel > 100)
                fuel = 100;
            scopy(msg, "COMBUSTIVEL!");
            draw_msg();
            sfx_ok();
            add_score(100);
            return;
        }
    }
    scopy(msg, "GANCHO VAZIO");
    draw_msg();
    sfx_bad();
}
static void do_action(int act)
{
    if (act == 1) {
        armour = armour ? 0 : 1;
        scopy(msg, armour ? "ESCUDO ON" : "ESCUDO OFF");
        draw_msg();
        draw_hud();
        sfx_ok();
    } else if (act == 2) {
        do_grapple();
    } else if (act == 3) {
        if (score >= 500 && fuel < 100) {
            score -= 500;
            fuel += 20;
            if (fuel > 100)
                fuel = 100;
            converts++;
            mirror_score();
            scopy(msg, "PTS VIRAM COMB");
            draw_msg();
            draw_hud();
            sfx_ok();
        } else {
            scopy(msg, "SEM 500 PTS");
            draw_msg();
            sfx_bad();
        }
    }
}
static void spawn_target(void)
{
    int i, r, type;
    for (i = 0; i < 8; i++) {
        if (!target_alive[i]) {
            r = rnd() % 100;
            if (r < 22) type = 0;
            else if (r < 45) type = 1;
            else if (r < 65) type = 2;
            else if (r < 82) type = 3;
            else if (r < 93) type = 4;
            else type = 5;
            place_target(i, 124, rnd() % 13, type);
            return;
        }
    }
}
static void update_game(int input, int fire_edge)
{
    int i, j, sx, moved;
    (void)fire_edge;
    if (freeze_t > 0) {
        freeze_t--;
        return;
    }
    if (shot_cd > 0)
        shot_cd--;
    if (action_g) {
        int act = action_g;
        action_g = 0;
        do_action(act);
        if (game_state != 2)
            return;
    }
    /* combustivel: tempo, movimento, armadura */
    fuel_t++;
    if (fuel_t >= 32 - level * 3) {
        fuel_t = 0;
        spend_fuel(1);
        if (armour)
            spend_fuel(1);
        draw_hud();
        if (fuel <= 0) {
            game_over(0, "SEM COMBUSTIVEL!");
            return;
        }
        if (fuel == 20) {
            scopy(msg, "COMBUSTIVEL BAIXO!");
            draw_msg();
            sfx_bad();
        }
    }
    /* nave: profundidade e altitude */
    moved = 0;
    if (input & MOVE_LEFT) {
        if (ship_depth > 0) ship_depth--;
        moved = 1;
    }
    if (input & MOVE_RIGHT) {
        if (ship_depth < 12) ship_depth++;
        moved = 1;
    }
    if (input & MOVE_UP) {
        if (ship_alt < 44) ship_alt += 2;
        moved = 1;
    }
    if (input & MOVE_DOWN) {
        if (ship_alt > 0) ship_alt -= 2;
        moved = 1;
    }
    if (moved) {
        move_t++;
        if (move_t >= 24) {
            move_t = 0;
            spend_fuel(1);
            draw_hud();
        }
    }
    sx = ship_sx();
    /* armas: N disruptor tem prioridade sobre M */
    if (shot_cd <= 0) {
        if (bomb_held_g && !control_joystick_mode)
            fire_weapon(3);
        else if (input & MOVE_FIRE)
            fire_weapon(1);
    }
    /* rolagem da crista */
    scroll_t++;
    if (scroll_t >= 4 - (level > 2 ? 1 : 0)
                     - (level > 4 ? 1 : 0)) {
        scroll_t = 0;
        scroll_off++;
        for (i = 0; i < 8; i++) {
            if (!target_alive[i])
                continue;
            target_x[i] -= 2;
            if (target_x[i] < -18) {
                if (target_type[i] == 6)
                    target_x[i] = 124;  /* Xon volta */
                else
                    target_alive[i] = 0;
            }
        }
    }
    spawn_t--;
    if (spawn_t <= 0) {
        spawn_t = 95 - level * 9;
        spawn_target();
    }
    /* baterias e silos atiram de volta */
    miss_t--;
    if (miss_t <= 0) {
        miss_t = 110 - level * 10;
        for (i = 0; i < 8; i++) {
            if (target_alive[i]
                && (target_type[i] == 1
                    || target_type[i] == 2)
                && target_x[i] > sx + 20
                && target_x[i] < 120) {
                for (j = 0; j < 4; j++) {
                    if (!miss_alive[j]) {
                        miss_alive[j] = 1;
                        miss_x[j] = target_x[i];
                        miss_depth[j] = target_depth[i];
                        miss_alt[j] =
                            tgt_h[target_type[i]];
                        break;
                    }
                }
                break;
            }
        }
    }
    /* tiros */
    for (i = 0; i < 4; i++) {
        if (!shot_alive[i])
            continue;
        shot_x[i] += 4;
        if (shot_x[i] > 126) {
            shot_alive[i] = 0;
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (!target_alive[j])
                continue;
            if (shot_x[i] < target_x[j])
                continue;
            if (shot_x[i] > target_x[j] + 14)
                continue;
            if (iabs(shot_depth[i] - target_depth[j]) > 1)
                continue;
            if (shot_alt[i] > tgt_h[target_type[j]] + 6)
                continue;
            shot_alive[i] = 0;
            if (target_type[j] >= 5) {
                tone_short(300);   /* radiacao/Xon resistem */
                break;
            }
            target_hp[j] -= shot_pow[i];
            if (target_hp[j] <= 0) {
                int pts = tgt_pts[target_type[j]];
                target_alive[j] = 0;
                kills++;
                scopy(msg, "ALVO DESTRUIDO!");
                draw_msg();
                tone_short(240);
                add_score(pts);
            } else {
                tone_short(200);
            }
            break;
        }
    }
    /* misseis inimigos */
    for (i = 0; i < 4; i++) {
        if (!miss_alive[i])
            continue;
        miss_x[i] -= 3;
        if (miss_alt[i] < ship_alt)
            miss_alt[i]++;
        else if (miss_alt[i] > ship_alt)
            miss_alt[i]--;
        if (miss_x[i] < 0) {
            miss_alive[i] = 0;
            continue;
        }
        if (iabs(miss_x[i] - sx) <= 8
            && iabs(miss_depth[i] - ship_depth) <= 1
            && iabs(miss_alt[i] - ship_alt) <= 6) {
            miss_alive[i] = 0;
            if (armour) {
                armour_saves++;
                spend_fuel(5);
                scopy(msg, "ESCUDO SEGUROU!");
                draw_msg();
                draw_hud();
                sfx_enc();
            } else {
                game_over(0, "MISSIL PEGOU!");
                return;
            }
        }
    }
    /* colisao com a fortaleza */
    for (i = 0; i < 8; i++) {
        if (!target_alive[i])
            continue;
        if (target_type[i] == 6)
            continue;
        if (iabs(target_x[i] - sx) > 10)
            continue;
        if (iabs(target_depth[i] - ship_depth) > 1)
            continue;
        if (ship_alt >= tgt_h[target_type[i]] - 2)
            continue;
        if (armour && target_type[i] < 5) {
            target_alive[i] = 0;
            kills++;
            armour_saves++;
            spend_fuel(10);
            scopy(msg, "ESCUDO ABRIU CAMINHO!");
            draw_msg();
            draw_hud();
            sfx_enc();
        } else {
            game_over(0, target_type[i] == 5
                      ? "RADIACAO!" : "BATEU!");
            return;
        }
    }
    /* desenho incremental: apaga so o que se moveu,
     * repoe as faixas da crista e redesenha */
    erase_prev();
    if (scroll_off != prev_scroll) {
        rect(0, 108, 128, 2, C_GND);
        rect(0, 126, 128, 2, C_GND);
        rect(0, 146, 128, 2, C_GND);
        draw_stripes();
        rect(0, 92, 128, 2, C_TGT2);
    }
    draw_entities();
    save_prev();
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
    start_level = 1;
    level = 1;
    frame_no = 0;
    sound_timer_g = 0;
    bomb_held_g = 0;
    rng_state = 0xACE1U;
    setup_field();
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
    setup_title();
    for (;;) {
        int input, fire_held, fire_edge, combo, act;
        static int combo_prev;
        static int act_prev;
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
                if (start_level > 5)
                    start_level = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev_g = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            combo = 0;
            act = 0;
            if (control_joystick_mode && fire_held) {
                if (input_down_held)
                    combo = 1;
                else if (input & MOVE_UP)
                    act = 1;    /* fogo+cima: escudo */
                else if (input & MOVE_LEFT)
                    act = 2;    /* fogo+esq: gancho */
                else if (input & MOVE_RIGHT)
                    act = 3;    /* fogo+dir: converter */
            }
            if (act && !act_prev)
                action_g = act;
            act_prev = act;
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'A'
                       && !control_joystick_mode
                       && !paused) {
                game_over(0, "ENCERRADO");
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "VOE!");
                draw_msg();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "VOE!");
                draw_msg();
            } else if (!control_joystick_mode && !paused) {
                if (ev_char == 'S')
                    action_g = 1;
                else if (ev_char == 'G')
                    action_g = 2;
                else if (ev_char == 'C')
                    action_g = 3;
            }
            combo_prev = combo;
            if (game_state == 2 && !paused)
                update_game(input, fire_edge);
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
            }
        }
        frame_wait();
    }
    return 0;
}
