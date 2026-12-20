/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 45
 * era GRAVITAR, mas nao se confirmou edicao ZX81 dele
 * em descricoes publicas: Gravitar (Atari, 1982) consta
 * como arcade vetorial e conversao para Atari 2600, sem
 * ZX81 nas listas de plataformas. Por isso esta
 * conversao e de outro classico ZX81 confirmado e ainda
 * nao convertido no conjunto (conferido contra a lista
 * do repositorio, sem repetir os 176 anteriores nem os
 * outros da sequencia 45): GALACTIC ABDUCTOR.
 *
 * GALACTIC ABDUCTOR ZX81 -> CCE MC-1000
 * -------------------------------------
 * Edicao ZX81 16K confirmada em descricao publica da
 * epoca (anuncio em revista, 1984): jogo em codigo de
 * maquina em que se defendem os satelites dos ferozes
 * falcoes espaciais; nem o laser os mata de imediato;
 * os passaros gigantes tecem voo, poem ovos no planeta
 * e capturam humanoides, e o que sai dos ovos tambem
 * ameaca o jogador. Descricao publica detalhada da
 * edicao Anirog (1983) completa as regras: tanque com
 * canhao laser que atira para cima e para os lados,
 * satelite com humanoides, falcoes que atiram, largam
 * capsulas que viram sondas terrestres que perseguem o
 * tanque e tentam raptar os humanoides; perde-se uma
 * vida se o tanque for atingido ou se todos os
 * humanoides forem raptados; falcao cai com dois tiros,
 * sonda com um, e tiro certeiro no humanoide raptado o
 * liberta de volta ao satelite.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000). Nenhuma ROM foi baixada e nenhum codigo,
 * texto, desenho ou som de edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 45 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (so as posicoes
 * antigas das entidades sao apagadas), quem comeca
 * escolhe teclado/joystick (Q e baixo do joystick 1).
 * Tres versoes: CG6 colorida (128x192, CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * $80=$9E) e blocos SG6 (-DSG6, 64x48, $80=$60; A/S
 * global, sem misturar texto com blocos, placar em
 * letras de bloco; EMU1000 nao renderiza SG6). BSS
 * abaixo de $4000 (16 KB). Sem soma de comparacoes
 * booleanas.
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,4,2,1,1},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/\\";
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
 * Galactic Abductor: tanque no solo defende o satelite
 * (a direita) e seus 5 humanoides dos falcoes espaciais.
 * Falcao tece voo, atira, poe ovo (que choca sonda
 * terrestre perseguidora) e mergulha para raptar um
 * humanoide e fugir com ele. Falcao cai com 2 tiros,
 * sonda/ovo com 1; tiro no humanoide raptado o liberta.
 * Perde vida se o tanque for atingido ou se todos os
 * humanoides forem levados. Derrubar a cota de falcoes
 * sobe o nivel com bonus por humanoide salvo. */
#if defined(SG6)
#define C_TANK   1
#define C_HAWK   3
#define C_HUM    0
#define C_SAT    2
#define C_BOLT   1
#define C_EGG    0
#define C_GND    2
#elif defined(MONO)
#define C_TANK   0
#define C_HAWK   0
#define C_HUM    0
#define C_SAT    0
#define C_BOLT   0
#define C_EGG    0
#define C_GND    0
#else
#define C_TANK   1
#define C_HAWK   3
#define C_HUM    1
#define C_SAT    0
#define C_BOLT   1
#define C_EGG    0
#define C_GND    0
#endif

#define TANK_Y   166
#define GND_Y    176
#define SAT_X    100
#define SAT_Y    58

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int level, start_level, paused, frame_no;
int player_x, lives, aim, facing, humanoids;
int kills, quota, ready_timer, spawn_timer, won;
int hawk_x[4], hawk_y[4], hawk_hp[4], hawk_state[4];
int hawk_vx[4], hawk_t[4];
int bolt_x[3], bolt_y[3], bolt_vx[3], bolt_active[3];
int egg_x[3], egg_y[3], egg_state[3];
int ebolt_x[3], ebolt_y[3], ebolt_active[3];
static int prev_input, sfx_timer, fire_prev_g, extra_given;
static int reset_flag, spawn_side;
static unsigned int rng_state;
static char msg[24];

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
    if (extra_given == 0) {
        if (score >= 5000U) {
            extra_given = 1;
            lives++;
            scopy(msg, "TANQUE EXTRA");
        }
    }
    mirror_score();
}
static void blip(int period)
{
    ay_tone(0, period, 10);
    sfx_timer = 3;
}

/* ---------------- desenho --------------------------------------- */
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
    rect_el(0, 0, 64, 8, C_BG);
    mini_text(0, 0, "PTS", C_TXT);
    score_to_str(num);
    mini_text(14, 0, num, C_TXT);
    mini_text(38, 0, "VID", C_TXT);
    num_to_str(num, lives);
    mini_text(52, 0, num, C_TXT);
    mini_text(0, 4, "H", C_TXT);
    num_to_str(num, humanoids);
    mini_text(4, 4, num, C_TXT);
    mini_text(12, 4, "N", C_TXT);
    num_to_str(num, level);
    mini_text(16, 4, num, C_TXT);
    if (msg[0]) {
        char curto[11];
        int i;
        for (i = 0; i < 10 && msg[i]; i++)
            curto[i] = msg[i];
        curto[i] = 0;
        mini_text(24, 4, curto, C_TXT);
    }
#else
    rect(0, 0, 128, 18, C_BG);
    scopy(buf, "PTS ");
    score_to_str(num);
    scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "NIV ");
    num_to_str(num, level);
    scat(buf, num);
    draw_text_xy(76, 2, buf, C_TXT, 1);
    scopy(buf, "VID ");
    num_to_str(num, lives);
    scat(buf, num);
    draw_text_xy(2, 10, buf, C_TXT, 1);
    scopy(buf, "HUM ");
    num_to_str(num, humanoids);
    scat(buf, num);
    draw_text_xy(44, 10, buf, C_TXT, 1);
    scopy(buf, "FAL ");
    num_to_str(num, kills);
    scat(buf, num);
    scat(buf, "/");
    num_to_str(num, quota);
    scat(buf, num);
    draw_text_xy(84, 10, buf, C_TXT, 1);
    rect(0, 184, 128, 8, C_BG);
    if (msg[0])
        draw_text_xy(2, 185, msg, C_TXT, 1);
#endif
}
static void draw_stars(void)
{
    rect(10, 30, 2, 2, C_BOLT);
    rect(38, 24, 2, 2, C_BOLT);
    rect(64, 36, 2, 2, C_BOLT);
    rect(24, 74, 2, 2, C_BOLT);
    rect(56, 96, 2, 2, C_BOLT);
    rect(14, 124, 2, 2, C_BOLT);
    rect(76, 132, 2, 2, C_BOLT);
    rect(44, 148, 2, 2, C_BOLT);
}
static void draw_humanoid(int x, int y)
{
    rect(x + 1, y, 2, 2, C_HUM);          /* cabeca */
    rect(x, y + 2, 4, 3, C_HUM);          /* corpo */
    rect(x, y + 5, 2, 3, C_HUM);          /* pernas */
    rect(x + 2, y + 5, 2, 3, C_HUM);
}
static void draw_sat(void)
{
    int i;
    rect(SAT_X - 2, SAT_Y - 12, 30, 18, C_BG);
    for (i = 0; i < humanoids && i < 5; i++)
        draw_humanoid(SAT_X + 1 + i * 5, SAT_Y - 9);
    rect(SAT_X - 2, SAT_Y, 30, 3, C_SAT); /* plataforma */
    rect(SAT_X + 12, SAT_Y + 3, 3, 10, C_SAT);
    rect(SAT_X + 6, SAT_Y + 13, 15, 3, C_SAT);
}
static void draw_ground(void)
{
    rect(0, GND_Y, 128, 8, C_GND);
#ifndef SG6
    rect(6, GND_Y + 2, 6, 2, C_BG);
    rect(40, GND_Y + 3, 8, 2, C_BG);
    rect(82, GND_Y + 2, 6, 2, C_BG);
    rect(112, GND_Y + 3, 8, 2, C_BG);
#endif
}
static void draw_tank_at(int x)
{
    rect(x + 4, TANK_Y, 7, 4, C_TANK);    /* torre */
    if (aim < 0)
        rect(x, TANK_Y - 4, 5, 3, C_TANK);
    else if (aim > 0)
        rect(x + 10, TANK_Y - 4, 5, 3, C_TANK);
    else
        rect(x + 6, TANK_Y - 6, 3, 7, C_TANK);
    rect(x, TANK_Y + 4, 15, 4, C_TANK);   /* casco */
    rect(x - 1, TANK_Y + 8, 17, 3, C_TANK); /* esteira */
#ifndef SG6
    rect(x + 2, TANK_Y + 9, 2, 1, C_BG);
    rect(x + 7, TANK_Y + 9, 2, 1, C_BG);
    rect(x + 12, TANK_Y + 9, 2, 1, C_BG);
#endif
}
static void draw_hawk_at(int i)
{
    int x = hawk_x[i];
    int y = hawk_y[i];
    int flap = (frame_no >> 2) & 1;
    if (flap) {
        rect(x, y, 5, 3, C_HAWK);         /* asas erguidas */
        rect(x + 9, y, 5, 3, C_HAWK);
    } else {
        rect(x, y + 3, 5, 3, C_HAWK);     /* asas baixas */
        rect(x + 9, y + 3, 5, 3, C_HAWK);
    }
    rect(x + 5, y + 2, 4, 4, C_HAWK);     /* corpo */
    rect(x + 6, y + 6, 2, 3, C_HAWK);     /* garras */
    if (hawk_hp[i] < 2)
        rect(x + 6, y + 3, 2, 2, C_BG);   /* ferido */
    if (hawk_state[i] == 3)
        draw_humanoid(x + 5, y + 9);
}
static void erase_entities(void)
{
    int i;
    rect(player_x - 1, TANK_Y - 7, 17, 18, C_BG);
    for (i = 0; i < 4; i++)
        if (hawk_state[i] != 0)
            rect(hawk_x[i], hawk_y[i], 14, 18, C_BG);
    for (i = 0; i < 3; i++) {
        if (bolt_active[i])
            rect(bolt_x[i] - 1, bolt_y[i] - 1, 4, 6, C_BG);
        if (ebolt_active[i])
            rect(ebolt_x[i] - 1, ebolt_y[i] - 1, 4, 6, C_BG);
        if (egg_state[i] != 0)
            rect(egg_x[i] - 1, egg_y[i] - 1, 9, 9, C_BG);
    }
}
static void draw_entities(void)
{
    int i;
    draw_stars();
    for (i = 0; i < 3; i++) {
        if (egg_state[i] == 1) {
            rect(egg_x[i] + 1, egg_y[i], 4, 6, C_EGG);
        } else if (egg_state[i] == 2) {
            rect(egg_x[i], egg_y[i] + 2, 7, 4, C_HAWK);
            rect(egg_x[i] + 2, egg_y[i], 3, 3, C_HAWK);
            rect(egg_x[i], egg_y[i] + 6, 2, 2, C_HAWK);
            rect(egg_x[i] + 5, egg_y[i] + 6, 2, 2, C_HAWK);
        }
        if (bolt_active[i])
            rect(bolt_x[i], bolt_y[i], 2, 4, C_BOLT);
        if (ebolt_active[i])
            rect(ebolt_x[i], ebolt_y[i], 2, 4, C_HAWK);
    }
    for (i = 0; i < 4; i++)
        if (hawk_state[i] != 0)
            draw_hawk_at(i);
    draw_sat();
    draw_ground();
    draw_tank_at(player_x);
}
static void draw_scene(void)
{
    clear_screen();
    draw_entities();
    draw_hud();
}
static void draw_title(void)
{
    char buf[24];
    clear_screen();
#ifdef SG6
    mini_centered(1, "GALACTIC");
    mini_centered(5, "ABDUCTOR");
#else
    draw_text_xy(32, 4, "GALACTIC", C_TXT, 2);
    draw_text_xy(32, 18, "ABDUCTOR", C_TXT, 2);
#endif
    /* demonstracao: falcao, satelite, tanque */
    hawk_x[0] = 24; hawk_y[0] = 44; hawk_hp[0] = 2;
    hawk_state[0] = 1;
    draw_hawk_at(0);
    hawk_state[0] = 0;
    humanoids = 5;
    draw_sat();
#ifndef SG6
    draw_ground();
    player_x = 40;
    aim = 0;
    draw_tank_at(player_x);
#endif
    txt3(92, 24, "DEFENDA OS HUMANOIDES", "DEFENDA HUMANOS");
    txt3(104, 28, "FALCAO CAI COM 2 TIROS", "FALCAO 2 TIROS");
    num_buf(buf, "NIVEL ", start_level, " D MUDA");
    txt2(116, 32, buf);
    txt2(128, 36, "H AJUDA");
    txt3(140, 40, "M OU ESPACO TECLADO", "M TECLADO");
    txt2(152, 44, "FOGO JOYSTICK");
}
static void draw_help(void)
{
    clear_screen();
    big_title("AJUDA");
    txt3(28, 8, "5 8 OU O P MOVE O TANQUE", "5 8 MOVE TANQUE");
    txt3(40, 12, "7 MIRA RETO 6 DIAGONAL", "7 RETO 6 DIAG");
    txt3(52, 16, "M OU ESPACO ATIRA", "M ATIRA");
    txt3(64, 20, "FALCAO RAPTA HUMANOIDE", "FALCAO RAPTA");
    txt3(76, 24, "ATIRE NO RAPTO P LIBERTAR", "ATIRE P LIBERTAR");
    txt3(88, 28, "OVO VIRA SONDA TERRESTRE", "OVO VIRA SONDA");
    txt3(100, 32, "TODOS RAPTADOS PERDE VIDA", "RAPTO PERDE VIDA");
    txt3(112, 36, "JOYSTICK MOVE MIRA ATIRA", "JOY MOVE ATIRA");
    txt3(128, 40, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

/* ---------------- logica ---------------------------------------- */
static void clear_entities(void)
{
    int i;
    for (i = 0; i < 4; i++)
        hawk_state[i] = 0;
    for (i = 0; i < 3; i++) {
        bolt_active[i] = 0;
        ebolt_active[i] = 0;
        egg_state[i] = 0;
    }
}
static int active_hawks(void)
{
    int i, n = 0;
    for (i = 0; i < 4; i++)
        if (hawk_state[i] != 0)
            n++;
    return n;
}
static void spawn_hawk(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (hawk_state[i] == 0) {
            spawn_side = spawn_side ? 0 : 1;
            hawk_x[i] = spawn_side ? 108 : 2;
            hawk_y[i] = 36 + (int)(rnd() % 20);
            hawk_hp[i] = 2;
            hawk_state[i] = 1;
            hawk_vx[i] = spawn_side ? -1 : 1;
            hawk_t[i] = 40 + (int)(rnd() % 80);
            return;
        }
    }
}
static void setup_wave(void)
{
    quota = 6 + level * 2;
    if (quota > 20) quota = 20;
    kills = 0;
    humanoids = 5;
    player_x = 48;
    aim = 0;
    facing = 1;
    ready_timer = 30;
    spawn_timer = 40;
    clear_entities();
    spawn_hawk();
    spawn_hawk();
    draw_scene();
}
static void end_screen(const char *line1)
{
    game_state = 3;
#ifdef SG6
    rect_el(4, 16, 56, 16, C_BG);
    mini_centered(18, line1);
    mini_centered(23, "M DE NOVO");
    mini_centered(27, "X TITULO");
#else
    rect(8, 76, 112, 56, C_BG);
    rect(8, 76, 112, 2, C_SAT);
    rect(8, 130, 112, 2, C_SAT);
    draw_small_centered(84, line1);
    draw_small_centered(100, "M OU FOGO DE NOVO");
    draw_small_centered(114, "X TITULO");
#endif
}
static void lose_life(const char *why)
{
    lives--;
    scopy(msg, why);
    reset_flag = 1;
    if (lives <= 0) {
        draw_hud();
        sfx_doom();
        end_screen("FIM DE JOGO");
        return;
    }
    sfx_doom();
    /* satelite reposto com 5 humanoides, adaptacao
     * declarada; nivel e pontos ficam */
    humanoids = 5;
    player_x = 48;
    aim = 0;
    ready_timer = 30;
    spawn_timer = 40;
    clear_entities();
    spawn_hawk();
    draw_scene();
}
static void next_level(void)
{
    int bonus = humanoids * 100;
    add_score(bonus);
    level++;
    if (level > 9) level = 9;
    scopy(msg, "NIVEL COMPLETO");
    reset_flag = 1;
    sfx_fanfare();
    setup_wave();
    draw_hud();
}
static void fire_bolt(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (bolt_active[i] == 0) {
            bolt_active[i] = 1;
            bolt_x[i] = player_x + 6 + aim * 6;
            bolt_y[i] = TANK_Y - 8;
            bolt_vx[i] = aim * 2;
            blip(128);
            return;
        }
    }
}
static void drop_egg(int hx, int hy)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (egg_state[i] == 0) {
            egg_state[i] = 1;
            egg_x[i] = hx + 4;
            egg_y[i] = hy + 8;
            return;
        }
    }
}
static void hawk_shoot(int hx, int hy)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (ebolt_active[i] == 0) {
            ebolt_active[i] = 1;
            ebolt_x[i] = hx + 6;
            ebolt_y[i] = hy + 8;
            return;
        }
    }
}
static int hit_box(int px, int py, int x, int y, int w, int h)
{
    if (px < x) return 0;
    if (px > x + w) return 0;
    if (py < y) return 0;
    if (py > y + h) return 0;
    return 1;
}
static void kill_hawk(int i)
{
    int was_carrying = hawk_state[i] == 3;
    hawk_state[i] = 0;
    kills++;
    add_score(100);
    if (was_carrying) {
        if (humanoids < 5) humanoids++;
        scopy(msg, "HUMANOIDE SALVO");
    } else {
        scopy(msg, "FALCAO DERRUBADO");
    }
    sfx_enc();
    draw_hud();
    if (kills >= quota)
        next_level();
}
static void update_hawks(void)
{
    int i, tx, ty, speed;
    speed = 1;
    if (level >= 4) speed = 2;
    for (i = 0; i < 4; i++) {
        int st = hawk_state[i];
        if (st == 0)
            continue;
        if (st == 1) {                    /* tecendo voo */
            hawk_x[i] += hawk_vx[i] * speed;
            if ((frame_no >> 3) & 1)
                hawk_y[i]++;
            else
                hawk_y[i]--;
            if (hawk_y[i] < 36) hawk_y[i] = 36;
            if (hawk_y[i] > 96) hawk_y[i] = 96;
            if (hawk_x[i] < 2) {
                hawk_x[i] = 2;
                hawk_vx[i] = 1;
            }
            if (hawk_x[i] > 112) {
                hawk_x[i] = 112;
                hawk_vx[i] = -1;
            }
            hawk_t[i]--;
            if (hawk_t[i] <= 0) {
                int act = (int)(rnd() % 10);
                hawk_t[i] = 70 + (int)(rnd() % 90)
                    - level * 4;
                if (hawk_t[i] < 30) hawk_t[i] = 30;
                if (act < 3 && humanoids > 0) {
                    hawk_state[i] = 2;    /* mergulha */
                } else if (act < 5) {
                    drop_egg(hawk_x[i], hawk_y[i]);
                } else if (act < 8) {
                    hawk_shoot(hawk_x[i], hawk_y[i]);
                }
            }
        } else if (st == 2) {             /* rumo ao satelite */
            tx = SAT_X + 1 + (humanoids - 1) * 5;
            ty = SAT_Y - 18;
            if (humanoids <= 0) {
                hawk_state[i] = 1;
                continue;
            }
            if (hawk_x[i] < tx) hawk_x[i] += 2;
            if (hawk_x[i] > tx) hawk_x[i] -= 2;
            if (hawk_y[i] < ty) hawk_y[i]++;
            if (hawk_y[i] > ty) hawk_y[i]--;
            if (hawk_x[i] >= tx - 2 && hawk_x[i] <= tx + 2
                && hawk_y[i] >= ty - 2
                && hawk_y[i] <= ty + 2) {
                humanoids--;              /* raptou */
                hawk_state[i] = 3;
                scopy(msg, "HUMANOIDE RAPTADO");
                draw_hud();
                blip(250);
            }
        } else if (st == 3) {             /* fugindo com rapto */
            hawk_y[i] -= 2;
            hawk_x[i] -= 1;
            if (hawk_y[i] < 30 || hawk_x[i] < 0) {
                hawk_state[i] = 0;
                if (humanoids <= 0) {
                    lose_life("TODOS RAPTADOS");
                    return;
                }
                scopy(msg, "HUMANOIDE LEVADO");
                draw_hud();
            }
        } else {                          /* fugindo (st 4) */
            hawk_y[i] -= 2;
            hawk_x[i] += hawk_vx[i] * 2;
            if (hawk_y[i] < 30 || hawk_x[i] < 0
                || hawk_x[i] > 114)
                hawk_state[i] = 0;
        }
    }
}
static void update_bolts(void)
{
    int i, j;
    for (i = 0; i < 3; i++) {
        if (bolt_active[i]) {
            bolt_x[i] += bolt_vx[i];
            bolt_y[i] -= 4;
            if (bolt_y[i] < 20 || bolt_x[i] < 0
                || bolt_x[i] > 126)
                bolt_active[i] = 0;
        }
        if (ebolt_active[i]) {
            ebolt_y[i] += 3;
            if (ebolt_y[i] > GND_Y - 4)
                ebolt_active[i] = 0;
            else if (hit_box(ebolt_x[i], ebolt_y[i],
                             player_x - 1, TANK_Y - 4,
                             17, 14)) {
                ebolt_active[i] = 0;
                lose_life("TANQUE ATINGIDO");
                return;
            }
        }
        if (egg_state[i] == 1) {
            egg_y[i] += 2;
            if (egg_y[i] >= GND_Y - 8) {
                egg_y[i] = GND_Y - 8;
                egg_state[i] = 2;         /* chocou: sonda */
                scopy(msg, "SONDA NO SOLO");
                draw_hud();
                blip(192);
            }
        } else if (egg_state[i] == 2) {
            if ((frame_no & 1) == 0) {
                if (egg_x[i] < player_x) egg_x[i]++;
                if (egg_x[i] > player_x) egg_x[i]--;
            }
            if (hit_box(egg_x[i] + 3, egg_y[i] + 4,
                        player_x - 1, TANK_Y, 17, 12)) {
                egg_state[i] = 0;
                lose_life("SONDA ATINGIU");
                return;
            }
        }
    }
    /* tiros do tanque contra falcoes, ovos e sondas */
    for (i = 0; i < 3; i++) {
        if (bolt_active[i] == 0)
            continue;
        for (j = 0; j < 4; j++) {
            if (hawk_state[j] == 0)
                continue;
            if (hawk_state[j] == 3
                && hit_box(bolt_x[i], bolt_y[i],
                           hawk_x[j] + 4, hawk_y[j] + 9,
                           6, 9)) {
                /* tiro no humanoide: libertado */
                bolt_active[i] = 0;
                if (humanoids < 5) humanoids++;
                hawk_state[j] = 4;
                add_score(50);
                scopy(msg, "HUMANOIDE LIVRE");
                sfx_ok();
                draw_hud();
                break;
            }
            if (hit_box(bolt_x[i], bolt_y[i],
                        hawk_x[j], hawk_y[j], 14, 9)) {
                bolt_active[i] = 0;
                hawk_hp[j]--;
                if (hawk_hp[j] <= 0) {
                    kill_hawk(j);
                    if (reset_flag)
                        return;
                } else {
                    scopy(msg, "FALCAO FERIDO");
                    blip(96);
                    draw_hud();
                }
                break;
            }
        }
        if (bolt_active[i] == 0)
            continue;
        for (j = 0; j < 3; j++) {
            if (egg_state[j] != 0
                && hit_box(bolt_x[i], bolt_y[i],
                           egg_x[j] - 1, egg_y[j] - 1,
                           9, 9)) {
                int was_probe = egg_state[j] == 2;
                bolt_active[i] = 0;
                egg_state[j] = 0;
                add_score(was_probe ? 75 : 50);
                scopy(msg, was_probe ? "SONDA DESTRUIDA"
                                     : "OVO DESTRUIDO");
                sfx_ok();
                draw_hud();
                break;
            }
        }
    }
}
static void update_play(int input, int fire_edge)
{
    reset_flag = 0;
    if (ready_timer > 0) {
        ready_timer--;
        if (ready_timer == 29) {
            scopy(msg, "PREPARE");
            draw_hud();
        }
        if (ready_timer == 0) {
            scopy(msg, "DEFENDA O SATELITE");
            draw_hud();
        }
        prev_input = input;
        return;
    }
    erase_entities();
    if (input & MOVE_LEFT) {
        player_x -= 2;
        facing = -1;
        if (player_x < 2) player_x = 2;
    }
    if (input & MOVE_RIGHT) {
        player_x += 2;
        facing = 1;
        if (player_x > 110) player_x = 110;
    }
    if ((input & MOVE_UP) && !(prev_input & MOVE_UP))
        aim = 0;
    if ((input & MOVE_DOWN) && !(prev_input & MOVE_DOWN))
        aim = facing;
    prev_input = input;
    if (fire_edge)
        fire_bolt();
    spawn_timer--;
    if (spawn_timer <= 0) {
        int cap = 2 + level / 2;
        if (cap > 4) cap = 4;
        if (active_hawks() < cap)
            spawn_hawk();
        spawn_timer = 110 - level * 8;
        if (spawn_timer < 45) spawn_timer = 45;
    }
    update_hawks();
    if (reset_flag)
        return;
    update_bolts();
    if (reset_flag)
        return;
    draw_entities();
}
static void start_game(void)
{
    score = 0;
    lives = 3;
    won = 0;
    extra_given = 0;
    level = start_level;
    paused = 0;
    scopy(msg, "");
    rng_state ^= (unsigned int)(ticks + frame_no * 37 + 1);
    (void)rnd();
    mirror_score();
    game_state = 2;
    setup_wave();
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
    game_state = 0;
    score = 0;
    level = 1;
    start_level = 1;
    paused = 0;
    frame_no = 0;
    player_x = 40;
    lives = 3;
    aim = 0;
    facing = 1;
    humanoids = 5;
    kills = 0;
    quota = 8;
    ready_timer = 0;
    spawn_timer = 0;
    won = 0;
    prev_input = 0;
    sfx_timer = 0;
    extra_given = 0;
    reset_flag = 0;
    spawn_side = 0;
    rng_state = 0xACE1U;
    scopy(msg, "");
    control_joystick_mode = 0;
    clear_entities();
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
            if (sfx_timer == 0) {
                ay_tone(0, 0, 0);
                ay_noise(16, 0);
            }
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
