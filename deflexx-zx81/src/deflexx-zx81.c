/*
 * DEFLEXX ZX81 -> CCE MC-1000 (TROCA DECLARADA)
 * ---------------------------------------------
 * O titulo pedido para esta vaga era Galaga, mas nao
 * se confirmou edicao ZX81 de Galaga em descricoes
 * publicas: as buscas so encontram o arcade de 1981,
 * edicoes de outras maquinas e, no ZX81, Galaxians
 * (Artic Computing, 1982), que ja foi convertido neste
 * conjunto. Sem edicao ZX81 distinta confirmada, a
 * vaga foi trocada por outro classico ZX81 confirmado
 * e ainda nao convertido: DEFLEXX (DK'Tronics, 1981;
 * consta da lista publica de jogos do ZX81). E a
 * versao ZX81 do Deflex de Jeff Minter (Llamasoft),
 * tambem lancado para PET/VIC-20/ZX Spectrum.
 * Regras recriadas das descricoes publicas: uma bola
 * ricocheteia pela tela so em direcoes cardinais,
 * rebatendo a 180 graus nas bordas; apertar um botao
 * faz surgir um defletor (/ ou \) na posicao atual da
 * bola, que desvia a bola de 90 graus; o defletor
 * fica na tela, forcando trajetorias cada vez mais
 * complexas, e toda vez que a bola bate num defletor
 * ele inverte (/ vira \ e vice-versa); o objetivo e
 * guiar a bola ate o alvo colocado ao acaso; ao tocar
 * o alvo, marcam-se pontos e surge um novo alvo, com
 * os defletores permanecendo; perde-se se um alvo nao
 * for tocado dentro do limite de tempo. A versao
 * original (PET/VIC-20/ZX81) tem um alvo de cada vez
 * e uma fase unica sem fim.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000). Nenhuma ROM foi baixada e nenhum codigo,
 * texto, desenho ou som de edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 41 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (so bola,
 * defletor alterado, alvo e barra de tempo sao
 * redesenhados), quem comeca escolhe teclado/joystick
 * (Q e baixo do joystick 1). Tres versoes: CG6
 * colorida (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos, placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS abaixo de $4000
 * (16 KB). Sem soma de comparacoes booleanas.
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
 * Deflexx: campo de 28x36 celulas. A bola anda so em
 * direcoes cardinais e rebate a 180 graus nas bordas.
 * Botao poe um defletor (/ ou \) na celula da bola e
 * desvia a bola de 90 graus; o defletor fica e inverte
 * a cada batida da bola (inclusive a da colocacao).
 * Tocar o alvo marca pontos e poe outro alvo ao acaso,
 * com os defletores permanecendo; estourar o tempo do
 * alvo encerra o jogo. A cada 5 alvos a bola acelera e
 * o tempo por alvo encolhe. Implementacao original. */
#if defined(SG6)
#define C_BORDER 1
#define C_SLASH  1
#define C_BACK   3
#define C_BALL   0
#define C_TARGET 3
#define C_BAR    0
#elif defined(MONO)
#define C_BORDER 0
#define C_SLASH  0
#define C_BACK   0
#define C_BALL   0
#define C_TARGET 0
#define C_BAR    0
#else
#define C_BORDER 1
#define C_SLASH  1
#define C_BACK   3
#define C_BALL   1
#define C_TARGET 3
#define C_BAR    0
#endif

#define GW 28
#define GH 36
#define FX 8
#define FY 20
#define CELL 4
/* celulas: 0 vazia 1 defletor / 2 defletor \ */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int level, start_level, paused, frame_no;
int ball_x, ball_y, ball_dx, ball_dy;
int target_x, target_y, targets_hit, deflectors;
int time_left;                 /* quadros restantes do alvo */
static int ball_cool, prev_input, sfx_timer, fire_prev_g;
static int time_total, bar_drawn;
static unsigned char grid[GW * GH];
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
static void blip(int period)
{
    ay_tone(0, period, 10);
    sfx_timer = 3;
}
static int cell_at(int cx, int cy)
{
    if (cx < 0 || cy < 0 || cx >= GW || cy >= GH)
        return -1;
    return grid[cy * GW + cx];
}

/* ---------------- desenho --------------------------------------- */
static void draw_cell(int cx, int cy)
{
    int x = FX + cx * CELL;
    int y = FY + cy * CELL;
    int v = cell_at(cx, cy);
    int i;
    if (cx == target_x) {
        if (cy == target_y) {
            rect(x, y, CELL, CELL, C_TARGET);
#ifndef SG6
            rect(x + 1, y + 1, 2, 2, C_BG);
            rect(x + 1, y + 1, 1, 1, C_BALL);
#endif
            return;
        }
    }
    if (v == 0) {
        rect(x, y, CELL, CELL, C_BG);
        return;
    }
    rect(x, y, CELL, CELL, v == 1 ? C_SLASH : C_BACK);
#ifndef SG6
    for (i = 0; i < CELL; i++) {
        if (v == 1)
            rect(x + i, y + CELL - 1 - i, 1, 1, C_BG);
        else
            rect(x + i, y + i, 1, 1, C_BG);
    }
#endif
}
static void draw_ball(int erase)
{
    int x = FX + ball_x * CELL;
    int y = FY + ball_y * CELL;
    if (erase) {
        draw_cell(ball_x, ball_y);
        return;
    }
    rect(x, y, CELL, CELL, C_BALL);
#ifndef SG6
    rect(x + 1, y + 1, 2, 2, C_BG);
    rect(x + 2, y + 2, 1, 1, C_TARGET);
#endif
}
static void draw_border(void)
{
    rect(FX - 2, FY - 2, GW * CELL + 4, 2, C_BORDER);
    rect(FX - 2, FY + GH * CELL, GW * CELL + 4, 2, C_BORDER);
    rect(FX - 2, FY - 2, 2, GH * CELL + 4, C_BORDER);
    rect(FX + GW * CELL, FY - 2, 2, GH * CELL + 4, C_BORDER);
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
static void draw_bar(void)
{
    int w = 0;
    if (time_total > 0)
        w = (time_left / 30) * (GW * CELL) / (time_total / 30);
    if (w < 0) w = 0;
    if (w > GW * CELL) w = GW * CELL;
    if (w == bar_drawn)
        return;
    bar_drawn = w;
#ifdef SG6
    rect_el(4, 42, 56, 1, C_BG);
    if (w > 0)
        rect_el(4, 42, w >> 1, 1, C_BAR);
#else
    rect(FX, 168, GW * CELL, 4, C_BG);
    if (w > 0)
        rect(FX, 168, w, 4, C_BAR);
#endif
}
static void draw_hud(void)
{
    char buf[24], num[10];
#ifdef SG6
    rect_el(0, 0, 64, 4, C_BG);
    mini_text(0, 0, "PTS", C_TXT);
    score_to_str(num);
    mini_text(16, 0, num, C_TXT);
    mini_text(40, 0, "ALV", C_TXT);
    num_to_str(num, targets_hit);
    mini_text(52, 0, num, C_TXT);
    if (msg[0])
        mini_centered(44, msg);
#else
    rect(0, 0, 128, 18, C_BG);
    scopy(buf, "PTS ");
    score_to_str(num);
    scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "TEMPO ");
    num_to_str(num, time_left / 30);
    scat(buf, num);
    draw_text_xy(76, 2, buf, C_TXT, 1);
    scopy(buf, "NIVEL ");
    num_to_str(num, level);
    scat(buf, num);
    draw_text_xy(2, 10, buf, C_TXT, 1);
    scopy(buf, "ALVOS ");
    num_to_str(num, targets_hit);
    scat(buf, num);
    draw_text_xy(48, 10, buf, C_TXT, 1);
    if (msg[0])
        draw_text_xy(96, 10, msg, C_TXT, 1);
#endif
    bar_drawn = -1;
    draw_bar();
}
static void draw_title(void)
{
    char buf[24];
    clear_screen();
    big_title("DEFLEXX");
    /* demonstracao: campo, defletores, bola e alvo */
    rect(14, 28, 100, 3, C_BORDER);
    rect(14, 89, 100, 3, C_BORDER);
    rect(14, 28, 3, 64, C_BORDER);
    rect(111, 28, 3, 64, C_BORDER);
    rect(30, 70, 8, 8, C_SLASH);
    rect(70, 40, 8, 8, C_BACK);
    rect(88, 70, 8, 8, C_TARGET);
#ifndef SG6
    rect(90, 72, 4, 4, C_BG);
#endif
    rect(50, 58, 6, 6, C_BALL);
#ifndef SG6
    rect(52, 60, 2, 2, C_BG);
#endif
    txt3(100, 24, "DESVIE A BOLA AO ALVO", "DESVIE A BOLA");
    txt3(112, 28, "DEFLETORES FICAM NA TELA", "FICAM NA TELA");
    num_buf(buf, "NIVEL ", start_level, " D MUDA");
    txt2(124, 32, buf);
    txt2(136, 36, "H AJUDA");
    txt3(148, 40, "M OU ESPACO TECLADO", "M TECLADO");
    txt2(160, 44, "FOGO JOYSTICK");
}
static void draw_help(void)
{
    clear_screen();
    big_title("AJUDA");
    txt3(28, 8, "BOTAO POE DEFLETOR", "POE DEFLETOR");
    txt3(40, 12, "NA BOLA E DESVIA 90", "DESVIA A BOLA");
    txt2(52, 16, "O OU 7 POE /");
    txt2(64, 20, "P OU 6 POE \\");
    txt3(76, 24, "DEFLETOR INVERTE NA BATIDA", "INVERTE NA BATIDA");
    txt3(88, 28, "TOQUE O ALVO A TEMPO", "ALVO A TEMPO");
    txt3(100, 32, "SEM TEMPO FIM DE JOGO", "TEMPO ESGOTA FIM");
    txt3(116, 36, "JOYSTICK ESQ / DIR \\", "JOY ESQ DIR");
    txt3(128, 40, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

/* ---------------- logica ---------------------------------------- */
static int ball_period(void)
{
    int p = 6 - level;
    if (p < 2) p = 2;
    return p;
}
static int target_time(void)
{
    int sec = 34 - level * 2;
    if (sec < 18) sec = 18;
    return sec * 30;
}
static void place_target(void)
{
    int tries, cx, cy;
    for (tries = 0; tries < 200; tries++) {
        cx = (int)(rnd() % GW);
        cy = (int)(rnd() % GH);
        if (cell_at(cx, cy) != 0)
            continue;
        if (cx == ball_x) {
            if (cy == ball_y)
                continue;
        }
        target_x = cx;
        target_y = cy;
        draw_cell(cx, cy);
        return;
    }
    target_x = GW / 2;
    target_y = GH / 2;
    draw_cell(target_x, target_y);
}
/* desvia a bola conforme o defletor da celula atual e
 * inverte o defletor (regra: inverte a cada batida) */
static void deflect_here(void)
{
    int v = cell_at(ball_x, ball_y);
    int ndx = ball_dx, ndy = ball_dy;
    if (v == 1) {               /* / : cima->dir dir->cima
                                   baixo->esq esq->baixo */
        ndx = -ball_dy;
        ndy = -ball_dx;
    } else if (v == 2) {        /* \ : cima->esq esq->cima
                                   baixo->dir dir->baixo */
        ndx = ball_dy;
        ndy = ball_dx;
    } else {
        return;
    }
    ball_dx = ndx;
    ball_dy = ndy;
    grid[ball_y * GW + ball_x] =
        (unsigned char)(v == 1 ? 2 : 1);
    blip(v == 1 ? 300 : 200);
}
static void place_deflector(int kind)
{
    if (cell_at(ball_x, ball_y) != 0)
        return;                 /* ja ha defletor aqui */
    if (ball_x == target_x) {
        if (ball_y == target_y)
            return;
    }
    grid[ball_y * GW + ball_x] = (unsigned char)kind;
    deflectors++;
    deflect_here();             /* desvia e ja inverte */
    draw_ball(1);               /* mostra o defletor invertido */
    draw_ball(0);
}
static void hit_target(void)
{
    int bonus = time_left / 30 * 5;
    targets_hit++;
    add_score(100 + bonus);
    scopy(msg, "ALVO");
    blip(128);
    level = start_level + targets_hit / 5;
    if (level > 12) level = 12;
    time_total = target_time();
    time_left = time_total;
    place_target();
    draw_hud();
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
    rect(14, 84, 100, 2, C_BORDER);
    rect(14, 134, 100, 2, C_BORDER);
    draw_small_centered(92, "FIM DE JOGO");
    draw_small_centered(108, "M OU FOGO DE NOVO");
    draw_small_centered(120, "X TITULO");
#endif
}
static void step_ball(void)
{
    int nx, ny;
    if (++ball_cool < ball_period())
        return;
    ball_cool = 0;
    nx = ball_x + ball_dx;
    ny = ball_y + ball_dy;
    if (nx < 0 || ny < 0 || nx >= GW || ny >= GH) {
        ball_dx = -ball_dx;     /* borda: rebate a 180 graus */
        ball_dy = -ball_dy;
        nx = ball_x + ball_dx;
        ny = ball_y + ball_dy;
        blip(420);
    }
    draw_ball(1);
    ball_x = nx;
    ball_y = ny;
    if (cell_at(ball_x, ball_y) != 0)
        deflect_here();
    draw_ball(0);
    if (ball_x == target_x) {
        if (ball_y == target_y)
            hit_target();
    }
}
static void update_play(int input, int fire_edge)
{
    int edge = input & ~prev_input;
    prev_input = input;
    if (edge & MOVE_LEFT)
        place_deflector(1);
    else if (edge & MOVE_UP)
        place_deflector(1);
    else if (edge & MOVE_RIGHT)
        place_deflector(2);
    else if (edge & MOVE_DOWN)
        place_deflector(2);
    else if (fire_edge) {
        if (control_joystick_mode)
            place_deflector(1); /* fogo do joystick = / */
    }
    step_ball();
    if (game_state != 2)
        return;
    if (time_left > 0)
        time_left--;
    if ((frame_no % 30) == 0)
        draw_hud();
    else
        draw_bar();
    if (time_left <= 0) {
        scopy(msg, "SEM TEMPO");
        draw_hud();
        game_over();
    }
}
static void setup_game(void)
{
    int i;
    for (i = 0; i < GW * GH; i++)
        grid[i] = 0;
    ball_x = GW / 2;
    ball_y = GH / 2;
    ball_dx = 1;
    ball_dy = 0;
    ball_cool = 0;
    prev_input = 0;
    deflectors = 0;
    targets_hit = 0;
    level = start_level;
    time_total = target_time();
    time_left = time_total;
    target_x = -1;
    target_y = -1;
    clear_screen();
    draw_border();
    place_target();
    draw_ball(0);
    draw_hud();
}
static void start_game(void)
{
    score = 0;
    paused = 0;
    scopy(msg, "");
    rng_state ^= (unsigned int)(ticks + frame_no * 37 + 1);
    (void)rnd();
    mirror_score();
    game_state = 2;
    setup_game();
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
    ball_x = GW / 2;
    ball_y = GH / 2;
    ball_dx = 1;
    ball_dy = 0;
    target_x = 4;
    target_y = 4;
    targets_hit = 0;
    deflectors = 0;
    time_left = 0;
    time_total = 1;
    bar_drawn = -1;
    ball_cool = 0;
    prev_input = 0;
    sfx_timer = 0;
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
            } else {
                prev_input = input;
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
