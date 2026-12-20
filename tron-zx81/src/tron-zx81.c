/*
 * TRON ZX81 -> CCE MC-1000
 * ------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * TRON TRAILS, de Andy Rea, consta da pagina de
 * software ZX81 da RWAP como jogo baseado no filme
 * Tron: pilotar a moto de luz deixando um rastro de
 * luz atras; o primeiro jogador que bate no rastro
 * morre; encurralar o computador antes que ele
 * encurrale voce. Tambem consta GAME OF TRON
 * (2020, ZX81 1K) nas listas publicas do ZX81.
 * Regras recriadas dessas descricoes: arena fechada,
 * moto do jogador contra motos do computador, rastro
 * solido permanente, bater em parede/rastro/moto
 * mata, e o rastro da moto destruida desaparece.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000). Nenhuma ROM foi baixada e nenhum codigo,
 * texto, desenho ou som de edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 43 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (so as
 * cabecas novas, os rastros que somem e o placar sao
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
 * Tron: arena de 28x36 celulas. A moto do jogador e
 * as do computador avancam sem parar deixando rastro
 * solido; bater em parede, rastro ou outra moto
 * mata, e o rastro da moto destruida desaparece.
 * Vencer a rodada (todas as motos do computador
 * batem) sobe o nivel: mais rapido, computador mais
 * esperto e, nos niveis altos, mais motos. Bater
 * tira uma das 3 vidas. Fogo = turbo (adaptacao
 * declarada). */
#if defined(SG6)
#define C_BORDER 2
#define C_PLAYER 1
#define C_CPU0   3
#define C_CPU1   0
#define C_CPU2   3
#define C_HEAD   1
#elif defined(MONO)
#define C_BORDER 0
#define C_PLAYER 0
#define C_CPU0   0
#define C_CPU1   0
#define C_CPU2   0
#define C_HEAD   0
#else
#define C_BORDER 0
#define C_PLAYER 1
#define C_CPU0   3
#define C_CPU1   0
#define C_CPU2   3
#define C_HEAD   1
#endif

#define GW 28
#define GH 36
#define FX 8
#define FY 20
#define CELL 4
#define MAXCPU 3
/* celulas: 0 livre 1 parede 2 rastro jogador
 * 3/4/5 rastro das motos do computador */
/* direcoes: 0 direita 1 baixo 2 esquerda 3 cima */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int level, start_level, paused, frame_no;
int player_x, player_y, player_dir, pending_dir;
int lives, wins, cpus, cpus_alive, ready_timer;
int cpu_x[MAXCPU], cpu_y[MAXCPU], cpu_dir[MAXCPU];
int cpu_alive[MAXCPU];
int turbo_active;
static int step_cool, sfx_timer, fire_prev_g, extra_given;
static unsigned char grid[GW * GH];
static unsigned int rng_state;
static char msg[20];
static const int dxs[4] = {1, 0, -1, 0};
static const int dys[4] = {0, 1, 0, -1};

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
            scopy(msg, "VIDA EXTRA");
        }
    }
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
        return 1;
    return grid[cy * GW + cx];
}
static unsigned char trail_color(int v)
{
    if (v == 1) return C_BORDER;
    if (v == 2) return C_PLAYER;
    if (v == 3) return C_CPU0;
    if (v == 4) return C_CPU1;
    return C_CPU2;
}

/* ---------------- desenho --------------------------------------- */
static void draw_cell(int cx, int cy)
{
    int x = FX + cx * CELL;
    int y = FY + cy * CELL;
    int v = cell_at(cx, cy);
    if (v == 0) {
        rect(x, y, CELL, CELL, C_BG);
        return;
    }
    rect(x, y, CELL, CELL, trail_color(v));
#ifndef SG6
    if (v >= 5) {
        /* terceira moto: xadrez p/ distinguir da primeira */
        rect(x, y, 2, 2, C_BG);
        rect(x + 2, y + 2, 2, 2, C_BG);
    }
#endif
}
static void draw_head(int cx, int cy, int v)
{
    int x = FX + cx * CELL;
    int y = FY + cy * CELL;
    draw_cell(cx, cy);
#ifndef SG6
    rect(x + 1, y + 1, 2, 2, v == 2 ? C_BORDER : C_HEAD);
#ifdef MONO
    rect(x + 1, y + 1, 2, 2, 1);
#endif
#else
    (void)v;
#endif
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
    mini_text(52, 0, num, C_TXT);
    rect_el(0, 44, 64, 4, C_BG);
    if (msg[0])
        mini_centered(44, msg);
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
    scopy(buf, "VIT ");
    num_to_str(num, wins);
    scat(buf, num);
    draw_text_xy(40, 10, buf, C_TXT, 1);
    scopy(buf, "CPU ");
    num_to_str(num, cpus_alive);
    scat(buf, num);
    draw_text_xy(76, 10, buf, C_TXT, 1);
    rect(0, 166, 128, 10, C_BG);
    if (msg[0])
        draw_text_xy(2, 168, msg, C_TXT, 1);
#endif
}
static void draw_title(void)
{
    char buf[24];
    clear_screen();
    big_title("TRON");
    /* demonstracao: dois rastros se encurralando */
    rect(14, 28, 100, 3, C_BORDER);
    rect(14, 89, 100, 3, C_BORDER);
    rect(14, 28, 3, 64, C_BORDER);
    rect(111, 28, 3, 64, C_BORDER);
    rect(22, 76, 64, 4, C_PLAYER);       /* rastro jogador */
    rect(82, 44, 4, 36, C_PLAYER);
    rect(82, 44, 24, 4, C_PLAYER);
    rect(102, 40, 8, 8, C_PLAYER);       /* cabeca */
    rect(22, 36, 4, 32, C_CPU0);         /* rastro computador */
    rect(22, 36, 44, 4, C_CPU0);
    rect(62, 32, 8, 8, C_CPU0);
#ifndef SG6
    rect(104, 42, 4, 4, C_BORDER);
    rect(64, 34, 4, 4, C_HEAD);
#endif
    txt3(100, 24, "MOTO DE LUZ CONTRA O CPU", "MOTO DE LUZ");
    txt3(112, 28, "QUEM BATE NO RASTRO MORRE", "QUEM BATE MORRE");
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
    txt3(28, 8, "SUA MOTO DEIXA RASTRO", "DEIXA RASTRO");
    txt3(40, 12, "BATER NO RASTRO MATA", "BATER MATA");
    txt3(52, 16, "ENCURRALE O COMPUTADOR", "ENCURRALE O CPU");
    txt3(64, 20, "RASTRO DO MORTO SOME", "RASTRO SOME");
    txt3(76, 24, "VENCER SOBE O NIVEL", "VENCER SOBE NIVEL");
    txt3(88, 28, "FOGO TURBO ARRISCADO", "FOGO TURBO");
    txt3(100, 32, "5 8 6 7 OU O P VIRA", "5 8 6 7 VIRA");
    txt3(112, 36, "JOYSTICK VIRA E TURBO", "JOY VIRA TURBO");
    txt3(128, 40, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

/* ---------------- logica ---------------------------------------- */
static int step_period(void)
{
    int p = 5 - (level + 1) / 2;
    if (p < 2) p = 2;
    if (p > 4) p = 4;
    if (turbo_active) {
        p--;
        if (p < 1) p = 1;
    }
    return p;
}
static void setup_round(void)
{
    int x, y, i;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            grid[y * GW + x] = 0;
    for (x = 0; x < GW; x++) {
        grid[x] = 1;
        grid[(GH - 1) * GW + x] = 1;
    }
    for (y = 0; y < GH; y++) {
        grid[y * GW] = 1;
        grid[y * GW + GW - 1] = 1;
    }
    cpus = 1;
    if (level >= 3) cpus = 2;
    if (level >= 5) cpus = 3;
    player_x = 3;
    player_y = GH / 2;
    player_dir = 0;
    pending_dir = 0;
    grid[player_y * GW + player_x] = 2;
    for (i = 0; i < MAXCPU; i++) {
        cpu_alive[i] = 0;
        cpu_x[i] = GW - 4;
        cpu_y[i] = GH / 2;
        cpu_dir[i] = 2;
    }
    cpu_alive[0] = 1;
    cpu_x[0] = GW - 4;
    cpu_y[0] = GH / 2 - 6;
    cpu_dir[0] = 2;
    grid[cpu_y[0] * GW + cpu_x[0]] = 3;
    if (cpus >= 2) {
        cpu_alive[1] = 1;
        cpu_x[1] = GW - 4;
        cpu_y[1] = GH / 2 + 6;
        cpu_dir[1] = 2;
        grid[cpu_y[1] * GW + cpu_x[1]] = 4;
    }
    if (cpus >= 3) {
        cpu_alive[2] = 1;
        cpu_x[2] = GW / 2;
        cpu_y[2] = 3;
        cpu_dir[2] = 1;
        grid[cpu_y[2] * GW + cpu_x[2]] = 5;
    }
    cpus_alive = cpus;
    ready_timer = 45;
    step_cool = 0;
    clear_screen();
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            if (grid[y * GW + x] != 0)
                draw_cell(x, y);
    draw_head(player_x, player_y, 2);
    for (i = 0; i < MAXCPU; i++)
        if (cpu_alive[i])
            draw_head(cpu_x[i], cpu_y[i], 3 + i);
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
/* limpa o rastro de uma moto destruida (valor v) */
static void clear_trail(int v)
{
    int x, y;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            if (grid[y * GW + x] == v) {
                grid[y * GW + x] = 0;
                draw_cell(x, y);
            }
}
/* quantas celulas livres em linha reta a partir de
 * (cx,cy) na direcao d, ate 10 */
static int ray_free(int cx, int cy, int d)
{
    int n = 0, x = cx, y = cy;
    while (n < 10) {
        x += dxs[d];
        y += dys[d];
        if (cell_at(x, y) != 0)
            break;
        n++;
    }
    return n;
}
static int cpu_choose(int i)
{
    int d, best, bestscore, score_d, nx, ny, mistake;
    /* erro ocasional nos niveis baixos */
    mistake = 28 - level * 4;
    if (mistake < 0) mistake = 0;
    if ((int)(rnd() % 100) < mistake) {
        d = (int)(rnd() & 3);
        if (d != ((cpu_dir[i] + 2) & 3)) {
            nx = cpu_x[i] + dxs[d];
            ny = cpu_y[i] + dys[d];
            if (cell_at(nx, ny) == 0)
                return d;
        }
    }
    best = cpu_dir[i];
    bestscore = -999;
    for (d = 0; d < 4; d++) {
        if (d == ((cpu_dir[i] + 2) & 3))
            continue;
        nx = cpu_x[i] + dxs[d];
        ny = cpu_y[i] + dys[d];
        if (cell_at(nx, ny) != 0)
            continue;
        /* espaco a frente e dos lados, longe da cabeca
         * do jogador, um pouco de acaso */
        score_d = ray_free(nx, ny, d) * 4
            + ray_free(nx, ny, (d + 1) & 3)
            + ray_free(nx, ny, (d + 3) & 3)
            + (int)(rnd() & 3);
        if (d == cpu_dir[i])
            score_d += 3;
        {
            int adx = nx - player_x;
            int ady = ny - player_y;
            if (adx < 0) adx = -adx;
            if (ady < 0) ady = -ady;
            if (adx + ady <= 1)
                score_d -= 40;
        }
        if (score_d > bestscore) {
            bestscore = score_d;
            best = d;
        }
    }
    return best;
}
static void round_won(void)
{
    wins++;
    add_score(500);
    scopy(msg, "VENCEU A RODADA");
    sfx_fanfare();
    level++;
    if (level > 9) level = 9;
    setup_round();
}
static void player_crashed(void)
{
    lives--;
    scopy(msg, "BATEU");
    draw_hud();
    if (lives <= 0) {
        game_over();
        return;
    }
    sfx_doom();
    setup_round();
}
static void step_all(void)
{
    int i, j, nx, ny, pnx, pny, pcrash;
    int cnx[MAXCPU], cny[MAXCPU], ccrash[MAXCPU];
    if (pending_dir != ((player_dir + 2) & 3))
        player_dir = pending_dir;
    pnx = player_x + dxs[player_dir];
    pny = player_y + dys[player_dir];
    pcrash = cell_at(pnx, pny) != 0;
    for (i = 0; i < MAXCPU; i++) {
        ccrash[i] = 0;
        cnx[i] = cpu_x[i];
        cny[i] = cpu_y[i];
        if (cpu_alive[i] == 0)
            continue;
        cpu_dir[i] = cpu_choose(i);
        cnx[i] = cpu_x[i] + dxs[cpu_dir[i]];
        cny[i] = cpu_y[i] + dys[cpu_dir[i]];
        if (cell_at(cnx[i], cny[i]) != 0)
            ccrash[i] = 1;
        if (cnx[i] == pnx) {
            if (cny[i] == pny) {
                ccrash[i] = 1;
                pcrash = 1;
            }
        }
    }
    for (i = 0; i < MAXCPU; i++)
        for (j = i + 1; j < MAXCPU; j++) {
            if (cpu_alive[i] == 0 || cpu_alive[j] == 0)
                continue;
            if (cnx[i] == cnx[j]) {
                if (cny[i] == cny[j]) {
                    ccrash[i] = 1;
                    ccrash[j] = 1;
                }
            }
        }
    /* sobreviventes avancam e deixam rastro */
    if (pcrash == 0) {
        draw_cell(player_x, player_y);
        player_x = pnx;
        player_y = pny;
        grid[player_y * GW + player_x] = 2;
        draw_head(player_x, player_y, 2);
        add_score(2);
    }
    for (i = 0; i < MAXCPU; i++) {
        if (cpu_alive[i] == 0 || ccrash[i])
            continue;
        draw_cell(cpu_x[i], cpu_y[i]);
        cpu_x[i] = cnx[i];
        cpu_y[i] = cny[i];
        grid[cpu_y[i] * GW + cpu_x[i]] = (unsigned char)(3 + i);
        draw_head(cpu_x[i], cpu_y[i], 3 + i);
    }
    /* motos do computador destruidas: rastro some */
    for (i = 0; i < MAXCPU; i++) {
        if (cpu_alive[i] && ccrash[i]) {
            cpu_alive[i] = 0;
            cpus_alive--;
            clear_trail(3 + i);
            add_score(200);
            scopy(msg, "CPU BATEU");
            blip(90);
            draw_hud();
        }
    }
    if (pcrash) {
        player_crashed();
        return;
    }
    if (cpus_alive <= 0) {
        round_won();
        return;
    }
    if ((frame_no % 15) == 0)
        draw_hud();
}
static void update_play(int input, int fire_held)
{
    turbo_active = fire_held ? 1 : 0;
    if (input & MOVE_RIGHT) pending_dir = 0;
    else if (input & MOVE_DOWN) pending_dir = 1;
    else if (input & MOVE_LEFT) pending_dir = 2;
    else if (input & MOVE_UP) pending_dir = 3;
    if (ready_timer > 0) {
        ready_timer--;
        if (ready_timer == 44) {
            scopy(msg, "PREPARE");
            draw_hud();
        }
        if (ready_timer == 0) {
            scopy(msg, "VAI");
            draw_hud();
        }
        return;
    }
    if (++step_cool < step_period())
        return;
    step_cool = 0;
    step_all();
}
static void start_game(void)
{
    score = 0;
    lives = 3;
    wins = 0;
    extra_given = 0;
    level = start_level;
    paused = 0;
    turbo_active = 0;
    scopy(msg, "");
    rng_state ^= (unsigned int)(ticks + frame_no * 37 + 1);
    (void)rnd();
    mirror_score();
    game_state = 2;
    setup_round();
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
    level = 1;
    start_level = 1;
    paused = 0;
    frame_no = 0;
    player_x = 3;
    player_y = GH / 2;
    player_dir = 0;
    pending_dir = 0;
    lives = 3;
    wins = 0;
    cpus = 1;
    cpus_alive = 1;
    ready_timer = 0;
    turbo_active = 0;
    for (i = 0; i < MAXCPU; i++) {
        cpu_x[i] = GW - 4;
        cpu_y[i] = GH / 2;
        cpu_dir[i] = 2;
        cpu_alive[i] = 0;
    }
    step_cool = 0;
    sfx_timer = 0;
    extra_given = 0;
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
                update_play(input, fire_held);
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
