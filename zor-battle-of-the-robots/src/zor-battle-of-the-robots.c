/*
 * ZOR BATTLE OF THE ROBOTS ZX81 MC-1000 - conversao
 * ---------------------------------------------------
 * TROCA DECLARADA: o jogo pedido era Robotron 2084,
 * mas nao se confirmou edicao ZX81 dele nas
 * descricoes publicas: as listas de plataformas do
 * Robotron 2084 (Williams, 1982) trazem arcade, Atari
 * 8-bit/5200/7800, VIC-20, Commodore 64, Apple II,
 * IBM PC, BBC Micro e outras, sem ZX81 (a conversao
 * ZX Spectrum da Atarisoft foi cancelada; no ZX81 ha
 * apenas um clone recente, Robotack 2024, que exige
 * 32K e hardware extra e nao e o classico). No lugar,
 * ZOR - Battle of the Robots (Pixel Productions,
 * ZX81 16K, 1982, vendido pela Quicksilva com o
 * Subspace Striker), o duelo de robos classico do
 * ZX81. Regras recriadas das descricoes publicas:
 * num planeta remoto e esteril, o robo da Terra
 * enfrenta o campeao de Zor, ambos com 2500 MJ de
 * energia que serve de arma e de escudo; ao ser
 * atacado, o jogador levanta o escudo (0 a 9); alem
 * do alcance visual so ha duas armas, entre elas
 * seis misseis de longo alcance; dentro do alcance
 * visual sao tres armas, incluindo os raios de
 * plasma; os robos se aproximam ate parar a 100 m.
 * Nao havia pasta zor-battle-of-the-robots entre os
 * 168 jogos ja convertidos (sequencias 01-42) nem
 * entre os outros da sequencia 43 (Sinistar, Star
 * Wars e Tron), conferido em
 * jogos-zx81-mc1000-github/repo/.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 43 do conjunto ZX 81 - MC 1000. Modo de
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
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe */
        if (y1 & 0x04) {                      /* Q = baixo joy1 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq */
        if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = pausa */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = pausa */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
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


/* ---------------- o programa ------------------------------------
 * ZOR: duelo de robos de combate. Ambos comecam com
 * 2500 MJ; a cada rodada o campeao de Zor ataca e o
 * jogador levanta o escudo (0-9, pago em energia),
 * depois escolhe a arma: alem do alcance visual so
 * missil (6) e laser; dentro do alcance, tambem o
 * plasma. A distancia fecha de 900 m ate 100 m. */
#if defined(SG6)
#define C_ROBOT 1
#define C_ENEMY 3
#define C_GROUND 0
#define C_HILL 2
#define C_SHIELD 2
#define C_SHOT 1
#define C_ESHOT 3
#define C_STAR 1
#elif defined(MONO)
#define C_ROBOT 0
#define C_ENEMY 0
#define C_GROUND 0
#define C_HILL 0
#define C_SHIELD 0
#define C_SHOT 0
#define C_ESHOT 0
#define C_STAR 0
#else
#define C_ROBOT 1
#define C_ENEMY 3
#define C_GROUND 0
#define C_HILL 0
#define C_SHIELD 0
#define C_SHOT 1
#define C_ESHOT 3
#define C_STAR 1
#endif

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, level, start_level, paused, frame_no;
int energy, enemy_energy, distance_m, round_no;
int shield_sel, weapon_sel, missiles, enemy_missiles;
int phase;        /* 0 escudo 1 arma 2 tiro inimigo 3 meu tiro */
int last_damage, last_hit, enemy_shield, won;
static char msg[28];
static int anim_t, anim_x, anim_y, prev_ax, prev_ay, anim_on;
static int flash_side;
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
    for (i = 352; i < 512; i++)
        v[i] = 0;
#else
    rect(0, 136, 128, 56, C_BG);
#endif
}
static void draw_robot(int x, int c, int flip)
{
    /* robo de combate grande, desenho proprio */
    rect(x + 8, 62, 14, 12, c);          /* cabeca */
    rect(x + 11, 66, 3, 3, C_BG);        /* olhos */
    rect(x + 17, 66, 3, 3, C_BG);
    rect(x + 13, 54, 3, 8, c);           /* antena */
    rect(x + 12, 52, 5, 3, C_ESHOT);
    rect(x + 4, 76, 22, 26, c);          /* tronco */
    rect(x + 10, 82, 10, 8, C_BG);       /* peito */
    rect(x + 13, 84, 4, 4, C_ESHOT);
    if (flip) {
        rect(x - 4, 78, 8, 22, c);       /* braco-canhao */
        rect(x - 9, 84, 6, 5, c);
        rect(x + 26, 78, 7, 20, c);
    } else {
        rect(x + 26, 78, 8, 22, c);
        rect(x + 33, 84, 6, 5, c);
        rect(x - 3, 78, 7, 20, c);
    }
    rect(x + 6, 104, 7, 22, c);          /* pernas */
    rect(x + 18, 104, 7, 22, c);
    rect(x + 3, 126, 12, 5, c);          /* pes */
    rect(x + 16, 126, 12, 5, c);
}
static void draw_shield_arc(void)
{
    if (shield_sel <= 0)
        return;
    rect(46, 58, 3, 74, C_SHIELD);
    rect(43, 64, 3, 62, C_SHIELD);
    rect(49, 70, 2, 50, C_SHIELD);
}
static void draw_arena_scene(void)
{
    static const unsigned char sx[10] = {
        6, 20, 36, 52, 68, 84, 100, 116, 28, 92
    };
    static const unsigned char sy[10] = {
        36, 46, 34, 44, 36, 46, 34, 42, 52, 52
    };
    int i;
    rect(0, 28, 128, 108, C_BG);
    for (i = 0; i < 10; i++)
        rect(sx[i], sy[i], 1, 1, C_STAR);
    rect(52, 116, 26, 16, C_HILL);       /* colina do planeta */
    rect(58, 108, 14, 10, C_HILL);
    rect(0, 131, 128, 5, C_GROUND);
    draw_robot(6, flash_side == 1 ? C_ESHOT : C_ROBOT, 0);
    draw_robot(92, flash_side == 2 ? C_SHOT : C_ENEMY, 1);
    draw_shield_arc();
    anim_on = 0;
}
static void bar(int x, int y, int v, int c)
{
    int w = v * 44 / 2500;
    if (w < 0) w = 0;
    if (w > 44) w = 44;
    rect(x, y, 46, 5, C_BG);
    rect(x, y, 46, 1, C_TXT);
    rect(x, y + 4, 46, 1, C_TXT);
    if (w > 0)
        rect(x + 1, y + 1, w, 3, c);
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    scopy(buf, "TERRA ");
    scat_num(buf, "", energy);
    scat(buf, "  ZOR ");
    scat_num(buf, "", enemy_energy);
    scopy(curto, "E");
    scat_num(curto, "", energy);
    scat(curto, " Z");
    scat_num(curto, "", enemy_energy);
    txt3(2, 0, buf, curto);
#ifndef SG6
    bar(4, 11, energy, C_ROBOT);
    bar(78, 11, enemy_energy, C_ENEMY);
#endif
    scopy(buf, "DIST ");
    scat_num(buf, "", distance_m);
    scat(buf, "M MISSEIS ");
    scat_num(buf, "", missiles);
    scat(buf, " ROD ");
    scat_num(buf, "", round_no);
    scopy(curto, "D");
    scat_num(curto, "", distance_m);
    scat(curto, " M");
    scat_num(curto, "", missiles);
    txt3(19, 4, buf, curto);
}
static const char *weapon_name(int w)
{
    if (w == 0) return "MISSEL";
    if (w == 1) return "LASER";
    return "PLASMA";
}
static int n_weapons(void)
{
    return distance_m > 300 ? 2 : 3;
}
static void draw_menu(void)
{
    char buf[40], curto[16];
    int i;
    clear_bottom();
    if (msg[0])
        txt2(138, 33, msg);
    if (game_state != 2)
        return;
    if (phase == 0) {
        scopy(buf, "ESCUDO ");
        scat_num(buf, "", shield_sel);
        scat(buf, "/9 CUSTO ");
        scat_num(buf, "", shield_sel * 12);
        scat(buf, "MJ");
        scopy(curto, "ESC ");
        scat_num(curto, "", shield_sel);
        scat(curto, "/9");
        txt3(150, 37, buf, curto);
#ifndef SG6
        rect(24, 160, 80, 6, C_BG);
        if (shield_sel > 0)
            rect(24, 160, shield_sel * 80 / 9, 6, C_SHIELD);
#endif
        txt3(172, 41, "CIMA BAIXO AJUSTA", "CIMA BAIXO");
        txt3(182, 45, "FOGO LEVANTA ESCUDO", "FOGO OK");
    } else if (phase == 1) {
        txt3(150, 36, distance_m > 300
             ? "FORA DE VISTA: 2 ARMAS"
             : "NA VISTA: 3 ARMAS",
             distance_m > 300 ? "2 ARMAS" : "3 ARMAS");
        for (i = 0; i < n_weapons(); i++) {
            scopy(buf, i == weapon_sel ? "> " : "  ");
            scat(buf, weapon_name(i));
            if (i == 0) {
                scat(buf, " x");
                scat_num(buf, "", missiles);
            }
            txt2(160 + i * 9, 39 + i * 3, buf);
        }
        txt3(188, 45, "FOGO ATIRA", "");
    } else {
        txt3(156, 37, phase == 2 ? "ZOR ATACA!" : "FOGO!",
             phase == 2 ? "ZOR ATACA" : "FOGO");
    }
}
static void draw_all(void)
{
    draw_hud();
    draw_arena_scene();
    draw_menu();
}

/* ---------------- telas ----------------------------------------- */
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("ZOR");
    txt3(16, 3, "BATALHA DOS ROBOS", "BATALHA ROBOS");
    draw_arena_scene();
    clear_bottom();
    num_buf(buf, "NIVEL ", start_level, "  D MUDA");
    txt3(142, 33, buf, "D NIVEL");
    txt3(154, 37, "M FOGO JOGA  H AJUDA", "M FOGO H");
    txt3(166, 41, "2500 MJ PARA CADA ROBO", "2500 MJ CADA");
    txt3(178, 45, "ESCUDO 0 A 9 E ARMAS", "ESCUDO ARMAS");
}
static const char *help_lines[8] = {
    "DOIS ROBOS 2500 MJ", "ZOR ATACA PRIMEIRO",
    "ESCUDO 0 A 9 PROTEGE", "ESCUDO CUSTA ENERGIA",
    "LONGE MISSEL E LASER", "PERTO TAMBEM PLASMA",
    "SEIS MISSEIS NO TOTAL", "DISTANCIA FECHA A 100M"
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
    char buf[40];
    clear_screen();
    big_title(won ? "VITORIA" : "DERROTA");
    draw_arena_scene();
    clear_bottom();
    num_buf(buf, "PONTOS ", score, "");
    txt2(142, 33, buf);
    scopy(buf, "ENERGIA ");
    scat_num(buf, "", energy > 0 ? energy : 0);
    scat(buf, " ROD ");
    scat_num(buf, "", round_no);
    txt3(154, 37, buf, "ENERGIA FIM");
    txt3(168, 41, "M FOGO JOGA DE NOVO", "M FOGO NOVO");
    txt3(180, 45, "X TITULO", "X TITULO");
}

/* ---------------- regras ---------------------------------------- */
static void setup_title(void)
{
    game_state = 0;
    level = start_level;
    score = 0;
    energy = 2500;
    enemy_energy = 2500;
    distance_m = 900;
    round_no = 1;
    shield_sel = 5;
    weapon_sel = 0;
    missiles = 6;
    enemy_missiles = 6;
    phase = 0;
    paused = 0;
    won = 0;
    flash_side = 0;
    scopy(msg, "");
    draw_title();
}
static void new_game(void)
{
    game_state = 2;
    level = start_level;
    score = 0;
    energy = 2500;
    enemy_energy = 2500;
    distance_m = 900;
    round_no = 1;
    shield_sel = 5;
    weapon_sel = 0;
    missiles = 6;
    enemy_missiles = 6;
    phase = 0;
    paused = 0;
    won = 0;
    last_damage = 0;
    last_hit = 0;
    flash_side = 0;
    rng_state = (unsigned int)(0x2B7EU + level * 7919);
    scopy(msg, "ZOR SE APROXIMA!");
    mirror_score();
    draw_all();
}
static void game_over(int win)
{
    won = win;
    game_state = 3;
    if (win) {
        score = energy + missiles * 100;
        if (score < 0) score = 0;
    } else {
        score = round_no * 50;
    }
    mirror_score();
    draw_over();
    if (win)
        sfx_fanfare();
    else
        sfx_doom();
}
static void start_anim(int from_enemy)
{
    anim_t = 16;
    anim_on = 1;
    anim_y = 86;
    if (from_enemy) {
        anim_x = 84;
        phase = 2;
    } else {
        anim_x = 42;
        phase = 3;
    }
    prev_ax = anim_x;
    prev_ay = anim_y;
    draw_menu();
}
static void enemy_attack(void)
{
    int dmg, hit_chance, weapon;
    energy -= shield_sel * 12;
    weapon = 1;
    if (enemy_missiles > 0 && (rnd() % 100) < 55) {
        weapon = 0;
        enemy_missiles--;
    } else if (distance_m <= 300 && (rnd() % 100) < 50) {
        weapon = 2;
    }
    hit_chance = weapon == 0 ? 72 : weapon == 2 ? 88 : 82;
    hit_chance += (level - 1) * 5;
    if (distance_m <= 300)
        hit_chance += 6;
    last_hit = (int)(rnd() % 100) < hit_chance ? 1 : 0;
    dmg = 0;
    if (last_hit) {
        dmg = weapon == 0 ? 300 : weapon == 2 ? 250 : 170;
        dmg += (level - 1) * 30;
        dmg -= shield_sel * 30;
        if (dmg < 0) dmg = 0;
        energy -= dmg;
    }
    last_damage = dmg;
    flash_side = last_hit && dmg > 0 ? 1 : 0;
    if (!last_hit)
        scopy(msg, "ZOR ERROU!");
    else if (dmg == 0)
        scopy(msg, "ESCUDO SEGUROU!");
    else {
        scopy(msg, "DANO ");
        scat_num(msg, "", dmg);
        scat(msg, "MJ!");
    }
    tone_short(weapon == 0 ? 200 : 120);
    draw_hud();
    draw_arena_scene();
    start_anim(1);
}
static void player_attack(void)
{
    int dmg, hit_chance, cost;
    if (weapon_sel == 0 && missiles <= 0) {
        scopy(msg, "SEM MISSEIS!");
        sfx_bad();
        draw_menu();
        return;
    }
    cost = weapon_sel == 0 ? 80 : weapon_sel == 2 ? 100 : 50;
    energy -= cost;
    if (weapon_sel == 0)
        missiles--;
    hit_chance = weapon_sel == 0 ? 70
        : weapon_sel == 2 ? 90 : 85;
    if (distance_m <= 300)
        hit_chance += 5;
    enemy_shield = (int)(rnd() % 10);
    last_hit = (int)(rnd() % 100) < hit_chance ? 1 : 0;
    dmg = 0;
    if (last_hit) {
        dmg = weapon_sel == 0 ? 340
            : weapon_sel == 2 ? 290 : 190;
        dmg -= enemy_shield * 18;
        if (dmg < 0) dmg = 0;
        enemy_energy -= dmg;
    }
    last_damage = dmg;
    flash_side = last_hit && dmg > 0 ? 2 : 0;
    if (!last_hit)
        scopy(msg, "ERROU O ALVO!");
    else {
        scopy(msg, "ACERTOU ");
        scat_num(msg, "", dmg);
        scat(msg, "MJ!");
    }
    tone_short(weapon_sel == 0 ? 160 : 80);
    draw_hud();
    draw_arena_scene();
    start_anim(0);
}
static void finish_anim(void)
{
    flash_side = 0;
    if (phase == 2) {
        if (energy <= 0) {
            energy = 0;
            game_over(0);
            return;
        }
        phase = 1;
        if (weapon_sel >= n_weapons())
            weapon_sel = 0;
        draw_arena_scene();
        draw_menu();
    } else {
        if (enemy_energy <= 0) {
            enemy_energy = 0;
            game_over(1);
            return;
        }
        if (energy <= 0) {
            energy = 0;
            game_over(0);
            return;
        }
        round_no++;
        distance_m -= 100;
        if (distance_m < 100)
            distance_m = 100;
        phase = 0;
        draw_hud();
        draw_arena_scene();
        draw_menu();
    }
}
static void update_anim(void)
{
    if (anim_on) {
        rect(prev_ax, prev_ay, 5, 3, C_BG);
        if (phase == 2)
            anim_x -= 3;
        else
            anim_x += 3;
        prev_ax = anim_x;
        prev_ay = anim_y;
        rect(anim_x, anim_y, 5, 3,
             phase == 2 ? C_ESHOT : C_SHOT);
    }
    anim_t--;
    if (anim_t <= 0) {
        anim_on = 0;
        finish_anim();
    }
}
static void handle_input(int input, int fire_edge)
{
    static int prev_input;
    int edge = input & ~prev_input;
    prev_input = input;
    if (phase == 0) {
        if (edge & MOVE_UP) {
            if (shield_sel < 9) shield_sel++;
            tone_short(90);
            draw_arena_scene();
            draw_menu();
        } else if (edge & MOVE_DOWN) {
            if (shield_sel > 0) shield_sel--;
            tone_short(140);
            draw_arena_scene();
            draw_menu();
        } else if (edge & MOVE_RIGHT) {
            if (shield_sel < 9) shield_sel++;
            draw_arena_scene();
            draw_menu();
        } else if (edge & MOVE_LEFT) {
            if (shield_sel > 0) shield_sel--;
            draw_arena_scene();
            draw_menu();
        }
        if (fire_edge)
            enemy_attack();
    } else if (phase == 1) {
        if (edge & MOVE_DOWN) {
            weapon_sel++;
            if (weapon_sel >= n_weapons())
                weapon_sel = 0;
            tone_short(120);
            draw_menu();
        } else if (edge & MOVE_UP) {
            weapon_sel--;
            if (weapon_sel < 0)
                weapon_sel = n_weapons() - 1;
            tone_short(90);
            draw_menu();
        }
        if (fire_edge)
            player_attack();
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
    game_state = 0;
    score = 0;
    level = 1;
    start_level = 1;
    paused = 0;
    frame_no = 0;
    energy = 2500;
    enemy_energy = 2500;
    distance_m = 900;
    round_no = 1;
    shield_sel = 5;
    weapon_sel = 0;
    missiles = 6;
    enemy_missiles = 6;
    phase = 0;
    last_damage = 0;
    last_hit = 0;
    enemy_shield = 0;
    won = 0;
    flash_side = 0;
    anim_on = 0;
    sound_timer_g = 0;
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
    setup_title();
    for (;;) {
        int input, fire_held, fire_edge, combo;
        static int combo_prev;
        static int update_counter;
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
            if (control_joystick_mode && fire_held
                && input_down_held)
                combo = 1;
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'A'
                       && !control_joystick_mode
                       && !paused) {
                game_over(0);
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "");
                draw_menu();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "");
                draw_menu();
            }
            combo_prev = combo;
            if (game_state == 2 && !paused) {
                if (phase == 2 || phase == 3) {
                    update_counter++;
                    if (update_counter >= 2) {
                        update_counter = 0;
                        update_anim();
                    }
                } else {
                    handle_input(input, fire_edge);
                }
            }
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
