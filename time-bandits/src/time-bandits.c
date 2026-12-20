/*
 * TIME BANDITS ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ---------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: o indice
 * ZX81 Missing in Action (zx81stuff) lista "Time Bandits",
 * da Newsoft, como fita ZX81; a resenha contemporanea
 * (reproduzida no Spectrum Computing) descreve seis jogos
 * separados no lado 1 combinados numa aventura no lado 2:
 * Minotaur's Labyrinth (coletar objetos num labirinto),
 * Napoleon's Army (idem, sem labirinto), Titanic (sorte
 * para nao ser afundado por um iceberg), Tower of London
 * (beefeaters aleatorios), Combination (lembrar um numero)
 * e Castle of Evil (cruzar uma teia com hostis convergindo).
 * Recriacao original em C (z88dk, +mc1000) a partir dessas
 * descricoes; nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 35 do conjunto ZX 81 - MC 1000. Modo de jogo,
 * IRQ propria, matriz direta pelo AY com reg7 reescrito a
 * cada varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). Tres
 * versoes: CG6 colorida 128x192/4 cores ($80=$98), fiel
 * RG6/HGR mono 256x192 ($80=$9E) e blocos SG6 64x48
 * ($80=$60, letras de bloco; A/S global, sem mistura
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

/* ---------------- o jogo ----------------------------------------
 * Time Bandits (Newsoft, ZX81): seis jogos/epocas em
 * sequencia, como descritos na resenha publica:
 * 0 Minotaur's Labyrinth - coletar tesouros no labirinto,
 *   minotauro persegue (passo sim, passo nao);
 * 1 Napoleon's Army - coletar sem labirinto, soldados;
 * 2 Titanic - atravessar ate a saida desviando icebergs
 *   que derivam;
 * 3 Tower of London - coletar joias, beefeaters aleatorios;
 * 4 Combination - memorizar o numero e repeti-lo;
 * 5 Castle of Evil - cruzar a teia ate a saida com hostis
 *   convergindo. Completar as seis sobe o ciclo (level). */
#if defined(SG6)
#define C_FLOOR 4
#define C_FLOOR2 2
#define C_WALLC 3
#define C_ENEMY 3
#define C_ENEMY2 1
#define C_HERO 1
#define C_HERO2 3
#define C_GEM 1
#define C_EXIT 0
#elif defined(MONO)
#define C_FLOOR 1
#define C_FLOOR2 1
#define C_WALLC 0
#define C_ENEMY 0
#define C_ENEMY2 1
#define C_HERO 0
#define C_HERO2 0
#define C_GEM 0
#define C_EXIT 0
#else
#define C_FLOOR 0
#define C_FLOOR2 2
#define C_WALLC 3
#define C_ENEMY 3
#define C_ENEMY2 1
#define C_HERO 1
#define C_HERO2 3
#define C_GEM 1
#define C_EXIT 0
#endif

#define GW 16
#define GH 11
#define GY 28
#define CW 8
#define CH 12
#define MAXE 6

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 epoca */
int difficulty;   /* 0 facil 1 normal 2 dificil */
int level, score, hi_score, lives, era, treasures_left;
int moves, ending, paused, frame_no, state_timer;
int player_x, player_y, games, enemies_left;
int combo_phase, combo_idx, combo_cur, combo_tries;
unsigned char grid[GW * GH]; /* 0 livre 1 parede 2 tesouro 3 saida */
int enemy_x[MAXE], enemy_y[MAXE];
unsigned char enemy_alive[MAXE];
unsigned char combo_code[4];
static int hud_dirty, msg_code, msg_timer, msg_drawn;
static int fire_prev, move_timer, sound_timer, combo_timer;
static unsigned int rng_state;
static const char *era_names[6] = {
    "MINOTAURO", "NAPOLEAO", "TITANIC",
    "TORRE LONDRES", "COMBINACAO", "CASTELO DO MAL"
};
static const char *era_short[6] = {
    "MINOT", "NAPOL", "TITAN", "TORRE", "NUMER", "CASTE"
};
static const unsigned char era_treasures[6] = {5, 5, 0, 4, 0, 0};
static const unsigned char era_enemies[6] = {1, 3, 6, 3, 0, 3};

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
    if (score > hi_score) hi_score = score;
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

static int enemy_at(int x, int y, int skip)
{
    int i;
    for (i = 0; i < MAXE; i++)
        if (i != skip && enemy_alive[i]
            && enemy_x[i] == x && enemy_y[i] == y)
            return i;
    return -1;
}
static int cell_free(int x, int y)
{
    if (x < 0 || y < 0 || x >= GW || y >= GH) return 0;
    if (grid[y * GW + x]) return 0;
    if (x == player_x && y == player_y) return 0;
    if (enemy_at(x, y, -1) >= 0) return 0;
    return 1;
}

static void draw_cell(int cx, int cy)
{
    int x = cx * CW, y = GY + cy * CH, ei;
    unsigned char fl = ((cx + cy) & 1) ? C_FLOOR2 : C_FLOOR;
    rect(x, y, CW, CH, fl);
    if (grid[cy * GW + cx] == 1) {          /* parede/teia */
        rect(x, y, CW, CH, C_WALLC);
        rect(x + 1, y + 1, 2, 2, fl);
        rect(x + 5, y + 5, 2, 2, fl);
        rect(x + 1, y + 9, 2, 2, fl);
        return;
    }
    if (grid[cy * GW + cx] == 3) {          /* saida/portal */
        rect(x + 1, y, 6, CH, C_EXIT);
        rect(x + 3, y + 2, 2, 8, C_GEM);
        return;
    }
    if (grid[cy * GW + cx] == 2) {          /* tesouro/joia */
        rect(x + 3, y + 2, 2, 2, C_GEM);
        rect(x + 1, y + 4, 6, 3, C_GEM);
        rect(x + 2, y + 7, 4, 2, C_GEM);
        rect(x + 3, y + 9, 2, 1, C_GEM);
        return;
    }
    ei = enemy_at(cx, cy, -1);
    if (ei >= 0) {
        if (era == 2) {                     /* iceberg */
            rect(x + 3, y + 1, 2, 3, C_ENEMY2);
            rect(x + 1, y + 4, 6, 4, C_ENEMY2);
            rect(x, y + 8, CW, 3, C_ENEMY);
        } else if (era == 0) {              /* minotauro: chifres */
            rect(x, y + 1, 2, 2, C_ENEMY2);
            rect(x + 6, y + 1, 2, 2, C_ENEMY2);
            rect(x + 1, y + 3, 6, 5, C_ENEMY);
            rect(x + 2, y + 5, 1, 1, C_ENEMY2);
            rect(x + 5, y + 5, 1, 1, C_ENEMY2);
            rect(x + 2, y + 8, 4, 3, C_ENEMY);
        } else {            /* soldado/beefeater/hostil */
            rect(x + 2, y + 1, 4, 2, C_ENEMY);   /* chapeu */
            rect(x + 2, y + 3, 4, 3, C_ENEMY2);  /* rosto */
            rect(x + 1, y + 6, 6, 3, C_ENEMY);   /* casaco */
            rect(x + 1, y + 9, 2, 3, C_ENEMY);
            rect(x + 5, y + 9, 2, 3, C_ENEMY);
        }
        return;
    }
    if (cx == player_x && cy == player_y) { /* bandido do tempo */
        rect(x + 1, y + 1, 6, 2, C_HERO2);  /* chapeu */
        rect(x + 2, y + 3, 4, 3, C_HERO);   /* rosto */
        rect(x + 2, y + 4, 4, 1, C_HERO2);  /* mascara */
        rect(x + 1, y + 6, 6, 3, C_HERO);   /* tronco */
        rect(x + 1, y + 9, 2, 3, C_HERO2);  /* pernas */
        rect(x + 5, y + 9, 2, 3, C_HERO2);
    }
}
static void draw_board(void)
{
    int cx, cy;
    for (cy = 0; cy < GH; cy++)
        for (cx = 0; cx < GW; cx++)
            draw_cell(cx, cy);
}
static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect_el(0, 0, 64, 6, C_BG);
    scopy(buf, "P"); num_to_str(num, score); scat(buf, num);
    mini_text(1, 1, buf, C_TXT);
    mini_text(18, 1, era_short[era], C_TXT);
    scopy(buf, "V"); num_to_str(num, lives); scat(buf, num);
    mini_text(42, 1, buf, C_TXT);
    scopy(buf, "T"); num_to_str(num, treasures_left);
    scat(buf, num);
    mini_text(52, 1, buf, C_TXT);
#else
    rect(0, 0, 128, 26, C_BG);
    scopy(buf, "PTS "); num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    draw_text_xy(48, 2, era_names[era], C_TXT, 1);
    scopy(buf, "VIDAS "); num_to_str(num, lives); scat(buf, num);
    draw_text_xy(92, 2, buf, C_TXT, 1);
    scopy(buf, "TESOUROS "); num_to_str(num, treasures_left);
    scat(buf, num);
    draw_text_xy(2, 11, buf, C_TXT, 1);
    scopy(buf, "CICLO "); num_to_str(num, level); scat(buf, num);
    draw_text_xy(64, 11, buf, C_TXT, 1);
    draw_text_xy(2, 20, "ROUBE E FUJA PELO TEMPO", C_TXT, 1);
#endif
    hud_dirty = 0;
}
static const char *msg_text(int code)
{
#ifdef SG6
    if (code == 1) return "PEGUE OS TESOUROS";
    if (code == 2) return "TESOURO PEGO";
    if (code == 3) return "BLOQUEADO";
    if (code == 4) return "PEGARAM VOCE";
    if (code == 5) return "FUJA P/ A SAIDA";
    if (code == 6) return "MEMORIZE O NUMERO";
    if (code == 7) return "REPITA O NUMERO";
    if (code == 8) return "NUMERO ERRADO";
#else
    if (code == 1) return "PEGUE OS TESOUROS E FUJA!";
    if (code == 2) return "TESOURO PEGO! +50";
    if (code == 3) return "BLOQUEADO! OUTRA DIRECAO";
    if (code == 4) return "PEGARAM VOCE!";
    if (code == 5) return "ATRAVESSE ATE A SAIDA!";
    if (code == 6) return "MEMORIZE O NUMERO!";
    if (code == 7) return "REPITA O NUMERO!";
    if (code == 8) return "NUMERO ERRADO!";
#endif
    return "";
}
static void set_msg(int code) { msg_code = code; msg_timer = 150; }
static void draw_msg(void)
{
    if (msg_code == msg_drawn) return;
    msg_drawn = msg_code;
#ifdef SG6
    rect_el(0, 44, 64, 4, C_BG);
    if (msg_code) mini_centered(44, msg_text(msg_code));
#else
    rect(0, 164, 128, 14, C_BG);
    if (msg_code) draw_small_centered(168, msg_text(msg_code));
#endif
}
static void draw_combo(void)
{
    char buf[12];
    int i;
    clear_screen();
    draw_hud();
    for (i = 0; i < 4; i++) {
        if (combo_phase == 0)
            buf[i] = (char)('0' + combo_code[i]);
        else if (i < combo_idx)
            buf[i] = (char)('0' + combo_code[i]);
        else if (i == combo_idx)
            buf[i] = (char)('0' + combo_cur);
        else
            buf[i] = '-';
    }
    buf[4] = 0;
#ifdef SG6
    draw_small_centered(16, era_names[4]);
    draw_small_centered(24, buf);
    mini_centered(34, combo_phase == 0 ? "MEMORIZE" : "REPITA");
#else
    draw_text_xy(28, 50, era_names[4], C_TXT, 2);
    draw_text_xy(48, 84, buf, C_TXT, 2);
    draw_small_centered(116,
        combo_phase == 0 ? "MEMORIZE O NUMERO" : "REPITA O NUMERO");
    draw_small_centered(132, "DIGITE OU SUBA DESCA E FOGO");
#endif
    msg_drawn = -1;
    draw_msg();
}
static void draw_scene(void)
{
    if (era == 4) { draw_combo(); return; }
    clear_screen();
    draw_hud();
    draw_board();
    msg_drawn = -1;
    draw_msg();
}

/* ---------------- regras ---------------------------------------- */
static void draw_end(void);
static void game_over(void)
{
    game_state = 3;
    mirror_score();
    draw_end();
    sfx_doom();
}
static void place_random(int *ox, int *oy, int min_dist)
{
    int tries, x, y, dx, dy;
    for (tries = 0; tries < 300; tries++) {
        x = (int)(rnd() % GW);
        y = (int)(rnd() % GH);
        if (!cell_free(x, y)) continue;
        dx = x - player_x; if (dx < 0) dx = -dx;
        dy = y - player_y; if (dy < 0) dy = -dy;
        if (dx + dy < min_dist) continue;
        *ox = x; *oy = y;
        return;
    }
    *ox = 0; *oy = 0;
}
static void wall(int x, int y)
{
    if (x >= 0 && y >= 0 && x < GW && y < GH
        && !(x == player_x && y == player_y))
        grid[y * GW + x] = 1;
}
static void setup_era(void)
{
    int i, n, x, y;
    for (i = 0; i < GW * GH; i++) grid[i] = 0;
    for (i = 0; i < MAXE; i++) enemy_alive[i] = 0;
    player_x = 1; player_y = 5;
    if (era == 2) { player_x = 0; player_y = 5; }
    if (era == 0) {                 /* labirinto do minotauro */
        for (y = 0; y < 8; y++) wall(4, y);
        for (y = 3; y < GH; y++) wall(8, y);
        for (y = 0; y < 8; y++) wall(12, y);
        wall(6, 2); wall(10, 8); wall(2, 8); wall(14, 3);
    } else if (era == 1) {          /* campo de Napoleao */
        wall(5, 2); wall(10, 8); wall(8, 5);
    } else if (era == 3) {          /* torre: muros internos */
        for (x = 3; x < 13; x++) { wall(x, 2); wall(x, 8); }
        wall(7, 2); grid[2 * GW + 7] = 0;
        grid[8 * GW + 8] = 0;
    } else if (era == 5) {          /* teia do castelo */
        for (i = 0; i < 9; i++) {
            wall(3 + i, i);
            wall(3 + i, 10 - i);
        }
        grid[5 * GW + 7] = 0;
        grid[5 * GW + 8] = 0;
    }
    if (era == 2) grid[5 * GW + 15] = 3;
    if (era == 5) grid[5 * GW + 15] = 3;
    treasures_left = era_treasures[era];
    for (i = 0; i < treasures_left; i++) {
        place_random(&x, &y, 3);
        if (cell_free(x, y)) grid[y * GW + x] = 2;
    }
    n = era_enemies[era] + difficulty - 1;
    if (era == 0) n = 1;
    if (era == 4) n = 0;
    if (n < 1 && era != 4) n = 1;
    if (n > MAXE) n = MAXE;
    enemies_left = 0;
    for (i = 0; i < n; i++) {
        place_random(&x, &y, era == 2 ? 4 : 6);
        if (!cell_free(x, y)) continue;
        enemy_x[i] = x; enemy_y[i] = y; enemy_alive[i] = 1;
        enemies_left++;
    }
    if (era == 4) {
        for (i = 0; i < 4; i++)
            combo_code[i] = (unsigned char)(rnd() % 10);
        combo_phase = 0; combo_idx = 0; combo_cur = 0;
        combo_tries = 3; combo_timer = 110;
        set_msg(6);
    } else if (era == 2 || era == 5)
        set_msg(5);
    else
        set_msg(1);
    frame_no = 0; move_timer = 0; fire_prev = 0; paused = 0;
    hud_dirty = 1;
    game_state = 2;
    draw_scene();
}
static void setup_game(void)
{
    rng_state = 0xACE1U + (unsigned int)ticks
              + (unsigned int)games * 977U;
    games++;
    score = 0; level = 1; lives = 3; era = 0;
    moves = 0; ending = 0;
    mirror_score();
    setup_era();
    sfx_enc();
}
static int sgn(int v) { return v > 0 ? 1 : v < 0 ? -1 : 0; }
static void era_clear(void)
{
    score += 100;
    mirror_score();
    game_state = 4;
    state_timer = 70;
    clear_screen();
    draw_line(2, "EPOCA ROUBADA!", C_TXT);
    draw_line(3, era == 5 ? "NOVO CICLO" : "PROXIMA EPOCA", C_TXT);
    sfx_fanfare();
}
static void captured(void)
{
    lives--;
    set_msg(4);
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) { ending = 1; game_over(); return; }
    setup_era();
}
/* inimigos dao um passo; devolve 1 se pegaram o jogador */
static int enemies_step(void)
{
    int i, nx, ny, dx, dy;
    for (i = 0; i < MAXE; i++) {
        if (!enemy_alive[i]) continue;
        nx = enemy_x[i]; ny = enemy_y[i];
        if (era == 0) {             /* minotauro: passo alternado */
            if ((moves & 1) == 0) continue;
            nx += sgn(player_x - nx);
            ny += sgn(player_y - ny);
        } else if (era == 1) {      /* soldados */
            if (((moves + i) & 1) == 0) {
                nx += sgn(player_x - nx);
                ny += sgn(player_y - ny);
            } else {
                nx += (int)(rnd() % 3) - 1;
                ny += (int)(rnd() % 3) - 1;
            }
        } else if (era == 2) {      /* icebergs derivam */
            nx -= 1;
            if ((rnd() & 3) == 0) ny += (rnd() & 1) ? 1 : -1;
            if (nx < 0) { nx = GW - 2; ny = (int)(rnd() % GH); }
            if (ny < 0) ny = 0;
            if (ny >= GH) ny = GH - 1;
        } else if (era == 3) {      /* beefeaters aleatorios */
            nx += (int)(rnd() % 3) - 1;
            ny += (int)(rnd() % 3) - 1;
        } else if (era == 5) {      /* hostis convergem */
            dx = player_x - nx; dy = player_y - ny;
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;
            if (dx >= dy) nx += sgn(player_x - nx);
            else ny += sgn(player_y - ny);
        }
        if (nx == player_x && ny == player_y) return 1;
        if (nx < 0 || ny < 0 || nx >= GW || ny >= GH) continue;
        if (grid[ny * GW + nx] == 1) continue;
        if (grid[ny * GW + nx] == 3) continue;
        if (enemy_at(nx, ny, i) >= 0) continue;
        draw_cell(enemy_x[i], enemy_y[i]);
        enemy_x[i] = nx; enemy_y[i] = ny;
        draw_cell(nx, ny);
    }
    return 0;
}
static void after_turn(void)
{
    moves++;
    hud_dirty = 1;
    if (enemies_step()) { captured(); return; }
    if (treasures_left <= 0 && era != 2 && era != 5
        && era != 4) {
        era_clear();
        return;
    }
}
static void player_move(int dx, int dy)
{
    int nx = player_x + dx, ny = player_y + dy;
    if (dx == 0 && dy == 0) { after_turn(); return; }
    if (nx < 0 || ny < 0 || nx >= GW || ny >= GH
        || grid[ny * GW + nx] == 1) {
        set_msg(3); draw_msg(); sfx_bad();
        return;                     /* bloqueado nao gasta turno */
    }
    if (enemy_at(nx, ny, -1) >= 0) { captured(); return; }
    draw_cell(player_x, player_y);
    player_x = nx; player_y = ny;
    if (grid[ny * GW + nx] == 2) {
        grid[ny * GW + nx] = 0;
        treasures_left--;
        score += 50;
        mirror_score();
        set_msg(2);
        sfx_ok();
    }
    draw_cell(player_x, player_y);
    if (grid[ny * GW + nx] == 3) { era_clear(); return; }
    after_turn();
}
static void combo_digit(int d)
{
    if (d == combo_code[combo_idx]) {
        combo_idx++;
        combo_cur = 0;
        sfx_ok();
        if (combo_idx >= 4) { era_clear(); return; }
    } else {
        combo_tries--;
        combo_idx = 0;
        combo_cur = 0;
        set_msg(8);
        sfx_bad();
        if (combo_tries <= 0) { captured(); return; }
    }
    draw_combo();
}
static void step_game(int input, int fire_held, int ev)
{
    int dx = 0, dy = 0, fire_edge;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (msg_timer > 0 && --msg_timer == 0)
        msg_code = 0;
    fire_edge = 0;
    if (fire_held && !fire_prev) fire_edge = 1;
    fire_prev = fire_held;
    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    if (move_timer > 0) move_timer--;
    if (era == 4) {
        if (combo_phase == 0) {
            if (--combo_timer <= 0) {
                combo_phase = 1;
                set_msg(7);
                draw_combo();
            }
        } else if (ev >= '0' && ev <= '9'
                   && !control_joystick_mode) {
            combo_digit(ev - '0');
        } else if (fire_edge) {
            combo_digit(combo_cur);
        } else if (dy && move_timer <= 0) {
            combo_cur = (combo_cur + (dy < 0 ? 1 : 9)) % 10;
            move_timer = 10;
            draw_combo();
        }
        if (game_state != 2) return;
        draw_msg();
        if (hud_dirty) draw_hud();
        return;
    }
    if (fire_edge) {
        player_move(0, 0);          /* espera um turno */
        move_timer = 8;
    } else if ((dx || dy) && move_timer <= 0) {
        player_move(dx, dy);
        move_timer = 12;
    }
    if (game_state != 2) return;
    draw_msg();
    if (hud_dirty) draw_hud();
}

/* ---------------- telas ----------------------------------------- */
static const char *diff_name(int d)
{
    if (d == 0) return "FACIL";
    if (d == 2) return "DIFICIL";
    return "NORMAL";
}
static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    for (i = 0; i < GW * GH; i++) grid[i] = 0;
    for (i = 0; i < MAXE; i++) enemy_alive[i] = 0;
    era = 0;
    player_x = 7; player_y = 3;
    enemy_x[0] = 3; enemy_y[0] = 3; enemy_alive[0] = 1;
    grid[3 * GW + 5] = 2;
    grid[3 * GW + 10] = 2;
    grid[3 * GW + 12] = 3;
#ifdef SG6
    draw_small_centered(1, "TIME BANDITS");
#else
    draw_text_xy(20, 4, "TIME BANDITS", C_TXT, 2);
#endif
    draw_cell(3, 3); draw_cell(5, 3); draw_cell(7, 3);
    draw_cell(10, 3); draw_cell(12, 3);
#ifdef SG6
    mini_centered(25, diff_name(difficulty));
    mini_centered(30, "F N D NIVEL");
    mini_centered(35, "H AJUDA");
    mini_centered(40, "M FOGO COMECA");
#else
    scopy(buf, "NIVEL "); scat(buf, diff_name(difficulty));
    scat(buf, "   RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(104, buf);
    draw_small_centered(120, "F FACIL  N NORMAL  D DIFICIL");
    draw_small_centered(136, "SEIS EPOCAS PARA ROUBAR");
    draw_small_centered(152, "M COMECA  FOGO  H AJUDA");
#endif
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "MINOTAURO NAPOLEAO");
    draw_small_centered(19, "TITANIC TORRE NUMERO");
    draw_small_centered(26, "CASTELO TEIA SAIDA");
    draw_small_centered(33, "M FOGO VOLTA");
#else
    draw_small_centered(36, "1 MINOTAURO: TESOUROS NO LABIRINTO");
    draw_small_centered(50, "2 NAPOLEAO: TESOUROS SEM LABIRINTO");
    draw_small_centered(64, "3 TITANIC: DESVIE DOS ICEBERGS");
    draw_small_centered(78, "4 TORRE: JOIAS E BEEFEATERS");
    draw_small_centered(92, "5 COMBINACAO: REPITA O NUMERO");
    draw_small_centered(106, "6 CASTELO: CRUZE A TEIA ATE A SAIDA");
    draw_small_centered(126, "7 6 5 8 MOVE  M ESPERA  ENTER PAUSA");
    draw_small_centered(142, "FOGO ESPERA  X ABANDONA");
#endif
}
static void draw_num_line(int row, const char *label, int v)
{
    char buf[40], num[10];
    scopy(buf, label);
    num_to_str(num, v); scat(buf, num);
    draw_line(row, buf, C_TXT);
}
static void draw_end(void)
{
    clear_screen();
    draw_line(0, "O TEMPO ACABOU", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    draw_num_line(3, "CICLO ", level);
    draw_line(4, era_names[era], C_TXT);
    draw_num_line(5, "RECORD ", hi_score);
#ifdef SG6
    mini_centered(44, "M FOGO VOLTA");
#else
    draw_small_centered(168, "M OU FOGO VOLTA");
#endif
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
    difficulty = 1; level = 1; score = 0; hi_score = 0;
    lives = 3; era = 0; treasures_left = 0; enemies_left = 0;
    moves = 0; ending = 0; paused = 0;
    frame_no = 0; state_timer = 0;
    combo_phase = 0; combo_idx = 0; combo_cur = 0;
    combo_tries = 3;
    player_x = 1; player_y = 5; games = 0;
    for (i = 0; i < GW * GH; i++) grid[i] = 0;
    for (i = 0; i < MAXE; i++) enemy_alive[i] = 0;
    for (i = 0; i < 4; i++) combo_code[i] = 0;
    hud_dirty = 0; msg_code = 0; msg_timer = 0; msg_drawn = -1;
    fire_prev = 0; move_timer = 0; sound_timer = 0;
    combo_timer = 0;
    rng_state = 0xACE1U;
    game_state = 0;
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
        int input, fire_held;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        if (game_state == 0) {
            if (ev_char == 'F') { difficulty = 0; draw_title(); }
            else if (ev_char == 'N') { difficulty = 1; draw_title(); }
            else if (ev_char == 'D') { difficulty = 2; draw_title(); }
            else if (ev_char == 'H') {
                game_state = 1; draw_help();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                era++;
                if (era > 5) { era = 0; level++; }
                setup_era();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X') {
                game_state = 0;
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_held, ev_char);
            }
        }
        frame_wait();
    }
    return 0;
}
