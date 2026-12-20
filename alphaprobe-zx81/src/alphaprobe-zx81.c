/*
 * ALPHAPROBE ZX81 MC-1000 - conversao
 * -----------------------------------
 * TROCA DECLARADA: o jogo pedido era Battlezone, mas
 * nao se confirmou edicao ZX81 dele nas descricoes
 * publicas: as listas de plataformas de Battlezone
 * (Atari, 1980) trazem arcade, Atari 2600, Apple II,
 * VIC-20, Commodore 64, ZX Spectrum (Quicksilva,
 * 1984), IBM PC, Atari 8-bit e Atari ST, sem ZX81; e
 * o clone de tanques em 3D do conjunto ja foi
 * convertido (3D Combat Zone). No lugar entrou
 * ALPHAPROBE, da Artic Computing (ZX81, 1982): as
 * resenhas da epoca descrevem o comandante da sonda
 * NSS Alphaprobe, solto pela nave-mae nos ceus de
 * planetas estranhos, guiando a descida para pousar
 * com seguranca, alcancar depositos de combustivel
 * para reabastecer e plataformas de lancamento para
 * ir a novos planetas; o jogo acaba se o combustivel
 * acabar ou se bater, ha cinco niveis de dificuldade
 * (no mais dificil, esporos perigosos no ar) e uma
 * superficie nova a cada partida. Nao havia pasta
 * alphaprobe-zx81 entre os 176 jogos ja convertidos
 * (sequencias 01-44) nem entre os outros da
 * sequencia 45 (Asteroids Deluxe, Black Widow,
 * Gravitar), conferido em
 * jogos-zx81-mc1000-github/repo/.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 45 do conjunto ZX 81 - MC 1000. Modo de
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
 * ALPHAPROBE: a nave-mae solta a sonda nos ceus de um
 * planeta estranho; guie a descida com empuxo lateral
 * e principal, pouse devagar na plataforma de
 * combustivel para reabastecer e na de lancamento
 * para ser levado ao planeta seguinte. Bater no solo
 * ou pousar rapido demais destroi a sonda; sem
 * combustivel nao ha empuxo. Nos niveis altos ha
 * esporos perigosos no ar. A superficie muda a cada
 * planeta. */
#if defined(SG6)
#define C_SHIP   1
#define C_FLAME  3
#define C_GROUND 0
#define C_PADF   2
#define C_PADL   3
#define C_SPORE  3
#define C_STAR   1
#elif defined(MONO)
#define C_SHIP   0
#define C_FLAME  0
#define C_GROUND 0
#define C_PADF   0
#define C_PADL   0
#define C_SPORE  0
#define C_STAR   0
#else
#define C_SHIP   1
#define C_FLAME  3
#define C_GROUND 0
#define C_PADF   1
#define C_PADL   3
#define C_SPORE  3
#define C_STAR   1
#endif

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, level, start_level, paused, frame_no;
int ship_x, ship_y, vel_x, vel_y;
int fuel, fuel_max, lives, planet, landed;
int fuel_pad_x, fuel_pad_y, launch_pad_x, launch_pad_y;
int spore_count, thrusting, won;
int spore_x[4], spore_y[4];
static int spore_vx[4], spore_vy[4];
static int terrain_y[16];
static int acc_x, acc_y, freeze_t, spore_tick, fuel_tick;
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
    for (i = 416; i < 512; i++)  /* so ey>=39: nao apaga o solo */
        v[i] = 0;
#else
    rect(0, 160, 128, 32, C_BG);
#endif
}
static void draw_ship_at(int x, int y)
{
    rect(x + 3, y, 6, 4, C_SHIP);          /* cupula */
    rect(x, y + 4, 12, 4, C_SHIP);         /* casco */
    rect(x, y + 8, 4, 4, C_SHIP);          /* pes */
    rect(x + 8, y + 8, 4, 4, C_SHIP);
    if (thrusting)
        rect(x + 4, y + 8, 4, 8, C_FLAME); /* chama */
}
static void draw_terrain(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        rect(i * 8, terrain_y[i], 8, 156 - terrain_y[i],
             C_GROUND);
        rect(i * 8, terrain_y[i], 8, 2, C_TXT);
    }
    /* plataforma de combustivel: base e tanque */
    rect(fuel_pad_x, fuel_pad_y, 16, 3, C_PADF);
    rect(fuel_pad_x + 12, fuel_pad_y - 8, 4, 8, C_PADF);
    /* plataforma de lancamento: base e torre */
    rect(launch_pad_x, launch_pad_y, 16, 3, C_PADL);
    rect(launch_pad_x, launch_pad_y - 10, 3, 10, C_PADL);
    rect(launch_pad_x, launch_pad_y - 12, 6, 2, C_PADL);
}
static void draw_stars(void)
{
    rect(10, 36, 2, 2, C_STAR);
    rect(38, 44, 2, 2, C_STAR);
    rect(70, 34, 2, 2, C_STAR);
    rect(100, 48, 2, 2, C_STAR);
    rect(118, 36, 2, 2, C_STAR);
    rect(24, 62, 2, 2, C_STAR);
    rect(112, 70, 2, 2, C_STAR);
}
static void draw_spores(void)
{
    int i;
    for (i = 0; i < spore_count; i++) {
        rect(spore_x[i], spore_y[i], 4, 4, C_SPORE);
        rect(spore_x[i] + 1, spore_y[i] - 2, 2, 8, C_SPORE);
    }
}
static void draw_arena(void)
{
    rect(0, 28, 128, 128, C_BG);
    draw_stars();
    draw_terrain();
    draw_spores();
    draw_ship_at(ship_x, ship_y);
    rect(0, 156, 128, 4, C_GROUND);
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    scopy(buf, "PONTOS ");
    scat_num(buf, "", score);
    scat(buf, " NAVE ");
    scat_num(buf, "", lives);
    scopy(curto, "P");
    scat_num(curto, "", score);
    scat(curto, " N");
    scat_num(curto, "", lives);
    txt3(2, 1, buf, curto);
    scopy(buf, "COMB ");
    scat_num(buf, "", fuel);
    scat(buf, " PLANETA ");
    scat_num(buf, "", planet);
    scopy(curto, "C");
    scat_num(curto, "", fuel);
    scat(curto, " PL");
    scat_num(curto, "", planet);
    txt3(14, 5, buf, curto);
}
static void draw_msg(void)
{
    clear_bottom();
    if (msg[0])
        txt2(164, 41, msg);
    txt3(178, 45, "POUSE DEVAGAR NAS BASES", "POUSE DEVAGAR");
}
static void draw_all(void)
{
    draw_hud();
    draw_arena();
    draw_msg();
}

/* ---------------- telas ----------------------------------------- */
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("ALPHAPROBE");
    txt3(16, 4, "POUSO PLANETARIO", "POUSO");
    draw_arena();
    clear_bottom();
    num_buf(buf, "NIVEL ", start_level, "  D MUDA");
    txt3(162, 40, buf, "D NIVEL");
    txt3(174, 44, "M FOGO JOGA  H AJUDA", "M FOGO H");
    txt3(186, 44, "REABASTECA E DECOLE", "");
}
static const char *help_lines[8] = {
    "GUIE A DESCIDA", "5 8 LADOS 7 SOBE",
    "FOGO TAMBEM SOBE", "POUSE NA BASE F",
    "PARA REABASTECER", "POUSE NA BASE L",
    "PARA NOVO PLANETA", "CUIDADO ESPOROS"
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
    big_title("FIM DE JOGO");
    draw_arena();
    clear_bottom();
    num_buf(buf, "PONTOS ", score, "");
    txt2(162, 40, buf);
    num_buf(buf, "PLANETAS ", planet, "");
    txt2(174, 44, buf);
    txt3(186, 44, "M FOGO NOVO  X TITULO", "M NOVO X");
}

/* ---------------- regras ---------------------------------------- */
static void setup_planet(void)
{
    int i, y, fseg, lseg;
    y = 132;
    for (i = 0; i < 16; i++) {
        y += (int)(rnd() % 13) - 6;
        if (y < 118) y = 118;
        if (y > 148) y = 148;
        terrain_y[i] = y;
    }
    fseg = 1 + (int)(rnd() % 6);           /* seg 1..6 */
    lseg = 9 + (int)(rnd() % 6);           /* seg 9..14 */
    fuel_pad_x = fseg * 8;
    fuel_pad_y = terrain_y[fseg];
    terrain_y[fseg] = fuel_pad_y;
    terrain_y[fseg + 1] = fuel_pad_y;
    launch_pad_x = lseg * 8;
    launch_pad_y = terrain_y[lseg];
    terrain_y[lseg] = launch_pad_y;
    terrain_y[lseg + 1] = launch_pad_y;
    if (level >= 3)
        spore_count = level - 1;
    else
        spore_count = 0;
    if (spore_count > 4)
        spore_count = 4;
    for (i = 0; i < 4; i++) {
        spore_x[i] = 12 + (int)(rnd() % 100);
        spore_y[i] = 44 + (int)(rnd() % 50);
        spore_vx[i] = (rnd() & 1) ? 1 : -1;
        spore_vy[i] = (rnd() & 1) ? 1 : -1;
    }
    ship_x = 58;
    ship_y = 34;
    vel_x = 0;
    vel_y = 0;
    acc_x = 0;
    acc_y = 0;
    landed = 0;
    thrusting = 0;
}
static void setup_title(void)
{
    game_state = 0;
    level = start_level;
    score = 0;
    lives = 3;
    planet = 1;
    fuel_max = 220 - level * 20;
    fuel = fuel_max;
    paused = 0;
    won = 0;
    freeze_t = 0;
    rng_state = (unsigned int)(0xACE1U + level * 131);
    setup_planet();
    scopy(msg, "");
    draw_title();
}
static void new_game(void)
{
    game_state = 2;
    level = start_level;
    score = 0;
    lives = 3;
    planet = 1;
    fuel_max = 220 - level * 20;
    fuel = fuel_max;
    paused = 0;
    won = 0;
    freeze_t = 0;
    rng_state = (unsigned int)(0x5EEDU + level * 7919);
    setup_planet();
    scopy(msg, "DESCA COM CUIDADO!");
    mirror_score();
    draw_all();
}
static void game_over(int win)
{
    won = win;
    game_state = 3;
    mirror_score();
    draw_over();
    if (win)
        sfx_fanfare();
    else
        sfx_doom();
}
static void crash(void)
{
    lives--;
    thrusting = 0;
    if (lives <= 0) {
        scopy(msg, "SONDA DESTRUIDA!");
        game_over(0);
        return;
    }
    scopy(msg, "BATEU! OUTRA SONDA");
    sfx_doom();
    fuel = fuel_max;
    setup_planet();
    freeze_t = 40;
    draw_all();
}
static int ground_at(int x)
{
    int seg;
    if (x < 0) x = 0;
    if (x > 127) x = 127;
    seg = x >> 3;
    return terrain_y[seg];
}
static void land_on(int which)
{
    landed = which;
    vel_x = 0;
    vel_y = 0;
    acc_x = 0;
    acc_y = 0;
    if (which == 1) {
        score += 100;
        scopy(msg, "REABASTECENDO...");
        sfx_ok();
        mirror_score();
        draw_hud();
        draw_msg();
    } else {
        score += 500 + fuel * 2;
        planet++;
        scopy(msg, "NOVO PLANETA!");
        sfx_fanfare();
        mirror_score();
        setup_planet();
        freeze_t = 40;
        draw_all();
    }
}
static void update_game(int input, int fire_edge)
{
    int ox, oy, i, grav, safe_vy, feet, cx;
    (void)fire_edge;
    if (freeze_t > 0) {
        freeze_t--;
        if (freeze_t == 0) {
            scopy(msg, "DESCA COM CUIDADO!");
            draw_msg();
        }
        return;
    }
    /* esporos derivam e ricocheteiam */
    spore_tick++;
    if (spore_tick >= 2) {
        spore_tick = 0;
        for (i = 0; i < spore_count; i++) {
            rect(spore_x[i], spore_y[i] - 2, 4, 8, C_BG);
            spore_x[i] += spore_vx[i];
            spore_y[i] += spore_vy[i];
            if (spore_x[i] < 2) {
                spore_x[i] = 2;
                spore_vx[i] = 1;
            }
            if (spore_x[i] > 122) {
                spore_x[i] = 122;
                spore_vx[i] = -1;
            }
            if (spore_y[i] < 34) {
                spore_y[i] = 34;
                spore_vy[i] = 1;
            }
            if (spore_y[i] > 104) {
                spore_y[i] = 104;
                spore_vy[i] = -1;
            }
        }
        if (spore_count > 0)
            draw_spores();
    }
    for (i = 0; i < spore_count; i++) {
        if (ship_x + 10 > spore_x[i]
            && spore_x[i] + 4 > ship_x + 2
            && ship_y + 9 > spore_y[i] - 2
            && spore_y[i] + 6 > ship_y) {
            scopy(msg, "ESPORO ATINGIU!");
            crash();
            return;
        }
    }
    ox = ship_x;
    oy = ship_y;
    thrusting = 0;
    if (landed) {
        if (landed == 1 && fuel < fuel_max) {
            fuel_tick++;
            if (fuel_tick >= 1) {
                fuel_tick = 0;
                fuel += 3;
                if (fuel > fuel_max)
                    fuel = fuel_max;
                if ((frame_no & 3) == 0
                    || fuel >= fuel_max)
                    draw_hud();
                if (fuel >= fuel_max) {
                    scopy(msg, "CHEIO! DECOLE");
                    draw_msg();
                    tone_short(90);
                }
            }
        }
        if ((input & MOVE_UP) || (input & MOVE_FIRE)) {
            if (fuel > 0) {
                landed = 0;
                vel_y = -5;
                thrusting = 1;
                scopy(msg, "DECOLOU!");
                draw_msg();
            } else {
                tone_short(220);
            }
        }
        if (landed) {
            if (thrusting)
                draw_ship_at(ship_x, ship_y);
            return;
        }
    }
    grav = level >= 4 ? 2 : 1;
    vel_y += grav;
    if (fuel > 0) {
        if ((input & MOVE_UP) || (input & MOVE_FIRE)) {
            vel_y -= 3;
            thrusting = 1;
            fuel--;
        }
        if (input & MOVE_LEFT) {
            vel_x -= 1;
            if (fuel > 0)
                fuel--;
        }
        if (input & MOVE_RIGHT) {
            vel_x += 1;
            if (fuel > 0)
                fuel--;
        }
        if (input & MOVE_DOWN) {
            vel_y += 2;
            if (fuel > 0)
                fuel--;
        }
        if (fuel < 0)
            fuel = 0;
        if ((thrusting || (input & 0x0F)) && (frame_no & 3) == 0)
            draw_hud();
    }
    if (vel_y > 14) vel_y = 14;
    if (vel_y < -10) vel_y = -10;
    if (vel_x > 8) vel_x = 8;
    if (vel_x < -8) vel_x = -8;
    acc_x += vel_x;
    acc_y += vel_y;
    while (acc_x >= 4) {
        ship_x++;
        acc_x -= 4;
    }
    while (acc_x <= -4) {
        ship_x--;
        acc_x += 4;
    }
    while (acc_y >= 4) {
        ship_y++;
        acc_y -= 4;
    }
    while (acc_y <= -4) {
        ship_y--;
        acc_y += 4;
    }
    if (ship_x < 1) {
        ship_x = 1;
        vel_x = 0;
    }
    if (ship_x > 115) {
        ship_x = 115;
        vel_x = 0;
    }
    if (ship_y < 30) {
        ship_y = 30;
        if (vel_y < 0)
            vel_y = 0;
    }
    /* contato com o solo: so as bases aceitam pouso,
     * e devagar (vel_y em quartos de pixel/quadro) */
    feet = ship_y + 11;
    cx = ship_x + 6;
    safe_vy = level >= 4 ? 5 : 7;
    if (feet >= fuel_pad_y && cx >= fuel_pad_x
        && cx < fuel_pad_x + 16
        && ship_y < fuel_pad_y) {
        if (vel_y <= safe_vy && vel_x >= -4 && vel_x <= 4) {
            ship_y = fuel_pad_y - 11;
            rect(ox, oy, 12, 15, C_BG);
            draw_terrain();
            draw_ship_at(ship_x, ship_y);
            land_on(1);
        } else {
            crash();
        }
        return;
    }
    if (feet >= launch_pad_y && cx >= launch_pad_x
        && cx < launch_pad_x + 16
        && ship_y < launch_pad_y) {
        if (vel_y <= safe_vy && vel_x >= -4 && vel_x <= 4) {
            ship_y = launch_pad_y - 11;
            land_on(2);
        } else {
            crash();
        }
        return;
    }
    if (feet >= ground_at(cx)
        || feet >= ground_at(ship_x + 1)
        || feet >= ground_at(ship_x + 11)) {
        crash();
        return;
    }
    if (ox != ship_x || oy != ship_y || thrusting) {
        rect(ox, oy, 12, 15, C_BG);
        if (oy + 15 > 112)
            draw_terrain();
        draw_ship_at(ship_x, ship_y);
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
    lives = 3;
    planet = 1;
    fuel = 130;
    fuel_max = 130;
    won = 0;
    freeze_t = 0;
    spore_tick = 0;
    fuel_tick = 0;
    sound_timer_g = 0;
    rng_state = 0xACE1U;
    setup_planet();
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
                scopy(msg, paused ? "PAUSA" : "DESCA!");
                draw_msg();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "DESCA!");
                draw_msg();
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
