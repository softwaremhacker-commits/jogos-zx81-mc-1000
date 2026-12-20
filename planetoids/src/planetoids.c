/*
 * PLANETOIDS ZX81 -> CCE MC-1000
 * ------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Planetoids (Macronics Systems, 1981, anunciado entre
 * os titulos ZX81 da casa) e tambem na coletanea
 * Cassette Five (ZX81 16K, 1983), descrito como clone
 * do classico Asteroids: nave no centro de um campo de
 * planetoides, girar, propulsao, tiro e hiperespaco,
 * destruir os planetoides (que se partem em fragmentos
 * menores e mais rapidos) e a nave alienigena ocasional
 * que atira, tela com volta pelas bordas. Recriacao
 * original, escrita do zero em C (z88dk, +mc1000), a
 * partir dessas descricoes. Nenhuma ROM foi baixada e
 * nenhum codigo, texto, desenho ou som do original foi
 * copiado. Pontuacao e vida extra sao adaptacao desta
 * conversao (100/200/300 por tamanho, 500 a alienigena,
 * vida extra a cada 10000).
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 37 do conjunto ZX 81 - MC 1000. Modo de jogo
 * do MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (apaga e redesenha so
 * as entidades), quem comeca escolhe teclado/joystick
 * (Q e baixo do joystick 1). Tres versoes: CG6 colorida
 * (128x192, CSS=0, porta $80=$98), fiel monocromatica
 * RG6/HGR (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48,
 * $80=$60; A/S global, sem misturar texto com blocos,
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS abaixo de $4000 (16 KB).
 * Sem soma de comparacoes booleanas.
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

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   1
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define C_LINE 3
#define C_UNEXP 4
#define C_BOUND 3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_MON   0
#define C_ACC    0
#define C_TREAS    0
#define C_DANGER   0
#define BG_BYTE   0xFF
#define C_LINE 0
#define C_UNEXP 0
#define C_BOUND 0
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   3
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define BG_BYTE   0xAA
#define C_LINE 1
#define C_UNEXP 2
#define C_BOUND 3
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
    if (scan_line(0xDF) & 0x02) {                      /* M = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xFE) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xDF) & 0x20) input |= MOVE_DOWN;  /* 6 */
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

static int cy(int y)
{
#ifdef SG6
    return y / 4;
#else
    return y;
#endif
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
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    static const unsigned char digits[10][3] = {
        {7,5,7},{2,2,2},{6,2,7},{6,2,6},{5,7,1},
        {7,6,3},{3,6,7},{7,1,2},{7,5,7},{7,3,6}
    };
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++) {
                unsigned char bits = (*s >= '0' && *s <= '9')
                    ? digits[*s - '0'][r] : g[r * 2];
                if (bits & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
            }
        x += 4;
    }
}
#endif

static void hud_pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}


/* ---------------- o jogo ----------------------------------------
 * PLANETOIDS: nave no centro, 16 rumos. Girar O/P,
 * propulsao I, tiro M/espaco, hiperespaco H (joystick:
 * esq/dir giram, cima propele, fogo atira, baixo =
 * hiperespaco). Planetoides grandes (100) partem em
 * dois medios (200), que partem em dois pequenos (300);
 * fragmentos mais rapidos. Nave alienigena ocasional
 * cruza atirando (500). Tela com volta pelas bordas,
 * 3 vidas, vida extra a cada 10000, ondas crescentes.
 * Coordenadas fixas x16; campo logico 128x180 sob o HUD. */
#define MAX_AST 14
#define MAX_BUL 6
#define MAX_ABUL 4
#define FIELD_TOP 12
#define FIELD_H 180

#if defined(SG6)
#define C_SHIP 0
#define C_AST  1
#define C_BUL  3
#define C_ALIEN 3
#elif defined(MONO)
#define C_SHIP 0
#define C_AST  0
#define C_BUL  0
#define C_ALIEN 0
#else
#define C_SHIP 0
#define C_AST  1
#define C_BUL  3
#define C_ALIEN 3
#endif

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, lives, wave;
int ship_x, ship_y, ship_angle;
int ast_count, shots, kills, deaths, completed, paused;
int frame_no, games, alien_active, alien_kills, hyper_count;
int invuln, explode_timer;
int ast_fx[MAX_AST], ast_fy[MAX_AST];
unsigned char ast_size[MAX_AST];   /* 0 livre 1 peq 2 med 3 grande */
int ast_vx[MAX_AST], ast_vy[MAX_AST];
static unsigned char ast_shape[MAX_AST];
static int ship_fx, ship_fy, ship_vx, ship_vy;
static int bul_fx[MAX_BUL], bul_fy[MAX_BUL];
static int bul_vx[MAX_BUL], bul_vy[MAX_BUL];
static unsigned char bul_life[MAX_BUL];
static int abul_fx[MAX_ABUL], abul_fy[MAX_ABUL];
static int abul_vx[MAX_ABUL], abul_vy[MAX_ABUL];
static unsigned char abul_life[MAX_ABUL];
int alien_fx, alien_fy, alien_vx, alien_timer;
static int alien_fire;
static int fire_cool, rot_cool, hyper_cool, next_extra;
static int hud_dirty, sound_timer, noise_timer, thrusting;
static unsigned int rng_state;

static const signed char dir_x[16] = {
    0, 6, 11, 15, 16, 15, 11, 6, 0, -6, -11, -15, -16, -15, -11, -6
};
static const signed char dir_y[16] = {
    -16, -15, -11, -6, 0, 6, 11, 15, 16, 15, 11, 6, 0, -6, -11, -15
};
static const signed char oct_x[8] = {0, 11, 16, 11, 0, -11, -16, -11};
static const signed char oct_y[8] = {-16, -11, 0, 11, 16, 11, 0, -11};
static const unsigned char ast_rad[4] = {0, 3, 5, 8};
static const unsigned char ast_pts[4] = {0, 30, 20, 10}; /* x10 */
static const unsigned char shape_fac[3][8] = {
    {16, 13, 15, 12, 16, 14, 13, 15},
    {13, 16, 12, 15, 13, 16, 14, 12},
    {15, 12, 16, 14, 12, 15, 16, 13}
};

/* vertices pre-calculados (sem divisao no desenho) */
static const signed char ship_off[16][5][2] = {
    {{0,-6},{4,4},{0,2},{-4,4},{0,8}},
    {{2,-5},{2,4},{0,1},{-4,2},{-3,7}},
    {{4,-4},{0,4},{-1,1},{-4,0},{-5,5}},
    {{5,-2},{-2,4},{-1,0},{-4,-2},{-7,3}},
    {{6,0},{-4,4},{-2,0},{-4,-4},{-8,0}},
    {{5,2},{-4,2},{-1,0},{-2,-4},{-7,-3}},
    {{4,4},{-4,0},{-1,-1},{0,-4},{-5,-5}},
    {{2,5},{-4,-2},{0,-1},{2,-4},{-3,-7}},
    {{0,6},{-4,-4},{0,-2},{4,-4},{0,-8}},
    {{-2,5},{-2,-4},{0,-1},{4,-2},{3,-7}},
    {{-4,4},{0,-4},{1,-1},{4,0},{5,-5}},
    {{-5,2},{2,-4},{1,0},{4,2},{7,-3}},
    {{-6,0},{4,-4},{2,0},{4,4},{8,0}},
    {{-5,-2},{4,-2},{1,0},{2,4},{7,3}},
    {{-4,-4},{4,0},{1,1},{0,4},{5,5}},
    {{-2,-5},{4,2},{0,1},{-2,4},{3,7}}
};
static const signed char ast_off[12][8][2] /* forma*4+tamanho */ = {
    {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}},
    {{0,-3},{1,-1},{2,0},{1,1},{0,3},{-1,1},{-2,0},{-1,-1}},
    {{0,-5},{2,-2},{4,0},{2,2},{0,5},{-3,3},{-4,0},{-3,-3}},
    {{0,-8},{4,-4},{7,0},{4,4},{0,8},{-4,4},{-6,0},{-5,-5}},
    {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}},
    {{0,-2},{2,-2},{2,0},{1,1},{0,2},{-2,2},{-2,0},{-1,-1}},
    {{0,-4},{3,-3},{3,0},{3,3},{0,4},{-3,3},{-4,0},{-2,-2}},
    {{0,-6},{5,-5},{6,0},{5,5},{0,6},{-5,5},{-7,0},{-4,-4}},
    {{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}},
    {{0,-2},{1,-1},{3,0},{1,1},{0,2},{-1,1},{-3,0},{-1,-1}},
    {{0,-4},{2,-2},{5,0},{3,3},{0,3},{-3,3},{-5,0},{-2,-2}},
    {{0,-7},{4,-4},{8,0},{4,4},{0,6},{-5,5},{-8,0},{-4,-4}}
};
static const unsigned char star_x[24] = {
    9, 31, 57, 83, 111, 20, 44, 70, 96, 120, 14, 38,
    64, 90, 116, 26, 52, 78, 104, 6, 34, 60, 86, 108
};
static const unsigned char star_y[24] = {
    22, 40, 18, 34, 26, 66, 82, 58, 74, 90, 110, 126,
    102, 118, 134, 150, 166, 142, 158, 174, 186, 178, 170, 188
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

/* diferenca com volta horizontal (campo 128) */
static int wrap_dx(int a, int b)
{
    int d = a - b;
    if (d > 64) d -= 128;
    if (d < -64) d += 128;
    return d;
}

static void plot_px(int x, int y, unsigned char c)
{
    if (x < 0 || x >= 128 || y < FIELD_TOP || y >= 192)
        return;
#ifdef SG6
    sg_plot_el(x >> 1, y >> 2, c);
#else
#ifdef MONO
    plot_raw(x, y, c ? 3 : 0);
#else
    plot_raw(x, y, c);
#endif
#endif
}

static void draw_line_px(int x0, int y0, int x1, int y1,
                         unsigned char c)
{
    int dx = iabs(x1 - x0), dy = -iabs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2, guard = 0;
#if defined(MONO)
    c = c ? 3 : 0;
#endif
    for (;;) {
        if (x0 >= 0 && x0 < 128 && y0 >= FIELD_TOP && y0 < 192) {
#ifdef SG6
            sg_plot_el(x0 >> 1, y0 >> 2, c);
#else
            plot_raw(x0, y0, c);
#endif
        }
        if (x0 == x1 && y0 == y1)
            break;
        if (++guard > 64)
            break;
        e2 = err * 2;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 24; i++)
        plot_px(star_x[i], star_y[i],
#if defined(SG6)
                1
#elif defined(MONO)
                0
#else
                1
#endif
                );
}

static void draw_ship_at(int cx, int cy, int angle,
                         unsigned char c, int flame)
{
    const signed char (*o)[2] = ship_off[angle];
    draw_line_px(cx + o[0][0], cy + o[0][1],
                 cx + o[1][0], cy + o[1][1], c);
    draw_line_px(cx + o[1][0], cy + o[1][1],
                 cx + o[2][0], cy + o[2][1], c);
    draw_line_px(cx + o[2][0], cy + o[2][1],
                 cx + o[3][0], cy + o[3][1], c);
    draw_line_px(cx + o[3][0], cy + o[3][1],
                 cx + o[0][0], cy + o[0][1], c);
    if (flame)
        draw_line_px(cx + o[2][0], cy + o[2][1],
                     cx + o[4][0], cy + o[4][1],
                     c == C_BG ? C_BG : C_BUL);
}

static void draw_ast_at(int i, unsigned char c)
{
    int cx = ast_fx[i] >> 4, cy = ast_fy[i] >> 4;
    const signed char (*o)[2] = ast_off[ast_shape[i] * 4 + ast_size[i]];
    int k;
    for (k = 0; k < 8; k++) {
        int k2 = (k + 1) & 7;
        draw_line_px(cx + o[k][0], cy + o[k][1],
                     cx + o[k2][0], cy + o[k2][1], c);
    }
}

static void draw_alien_at(unsigned char c)
{
    int cx = alien_fx >> 4, cy = alien_fy >> 4;
    draw_line_px(cx - 7, cy + 2, cx + 7, cy + 2, c);
    draw_line_px(cx - 7, cy + 2, cx - 4, cy - 1, c);
    draw_line_px(cx + 7, cy + 2, cx + 4, cy - 1, c);
    draw_line_px(cx - 4, cy - 1, cx + 4, cy - 1, c);
    draw_line_px(cx - 3, cy - 1, cx - 2, cy - 4, c);
    draw_line_px(cx + 3, cy - 1, cx + 2, cy - 4, c);
    draw_line_px(cx - 2, cy - 4, cx + 2, cy - 4, c);
    plot_px(cx - 3, cy + 1, c);
    plot_px(cx + 3, cy + 1, c);
}

static void draw_bul_at(int fx, int fy, unsigned char c)
{
    int x = fx >> 4, y = fy >> 4;
    plot_px(x, y, c);
    plot_px(x + 1, y, c);
    plot_px(x, y + 1, c);
    plot_px(x + 1, y + 1, c);
}

/* apaga a caixa da entidade (rect em assembly); o que
 * estiver embaixo e redesenhado no mesmo quadro */
static void erase_box(int cx, int cy, int hw, int hh)
{
#ifdef SG6
    int ex = (cx - hw) >> 1, ey = (cy - hh) >> 2;
    int ew = ((cx + hw) >> 1) - ex + 1;
    int eh = ((cy + hh) >> 2) - ey + 1;
    if (ex < 0) { ew += ex; ex = 0; }
    if (ey < 3) { eh += ey - 3; ey = 3; }
    if (ew > 0 && eh > 0)
        rect_el(ex, ey, ew, eh, C_BG);
#else
    int x = cx - hw, y = cy - hh;
    int w = hw * 2 + 1, h = hh * 2 + 1;
    if (x < 0) { w += x; x = 0; }
    if (y < FIELD_TOP) { h += y - FIELD_TOP; y = FIELD_TOP; }
    if (w > 0 && h > 0)
        rect(x, y, w, h, C_BG);
#endif
}

static void erase_entities(void)
{
    int i;
    erase_box(ship_x, ship_y, 8, 8);
    for (i = 0; i < MAX_AST; i++)
        if (ast_size[i])
            erase_box(ast_fx[i] >> 4, ast_fy[i] >> 4,
                      ast_rad[ast_size[i]] + 1,
                      ast_rad[ast_size[i]] + 1);
    for (i = 0; i < MAX_BUL; i++)
        if (bul_life[i])
            erase_box(bul_fx[i] >> 4, bul_fy[i] >> 4, 1, 1);
    for (i = 0; i < MAX_ABUL; i++)
        if (abul_life[i])
            erase_box(abul_fx[i] >> 4, abul_fy[i] >> 4, 1, 1);
    if (alien_active)
        erase_box(alien_fx >> 4, alien_fy >> 4, 8, 5);
}

static void draw_entities(void)
{
    int i;
    draw_stars();
    for (i = 0; i < MAX_AST; i++)
        if (ast_size[i])
            draw_ast_at(i, C_AST);
    for (i = 0; i < MAX_BUL; i++)
        if (bul_life[i])
            draw_bul_at(bul_fx[i], bul_fy[i], C_BUL);
    for (i = 0; i < MAX_ABUL; i++)
        if (abul_life[i])
            draw_bul_at(abul_fx[i], abul_fy[i], C_BUL);
    if (alien_active)
        draw_alien_at(C_ALIEN);
    if (explode_timer > 0) {
        int r = 10 - explode_timer / 5;
        if (r < 2) r = 2;
        for (i = 0; i < 8; i++)
            plot_px(ship_x + oct_x[i] * r / 16,
                    ship_y + oct_y[i] * r / 16, C_BUL);
    } else if (invuln <= 0 || ((frame_no >> 2) & 1) == 0) {
        draw_ship_at(ship_x, ship_y, ship_angle, C_SHIP,
                     thrusting && ((frame_no >> 1) & 1));
    }
}

static void draw_hud(void)
{
    char buf[40];
#ifdef SG6
    rect_el(0, 0, 64, 3, C_BG);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    mini_text(1, 0, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "V", lives);
    hud_pair(buf, " O", wave);
    mini_text(44, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "VIDAS ", lives);
    draw_text_xy(56, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "ONDA ", wave);
    draw_text_xy(96, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

static void recount(void)
{
    int i;
    ast_count = 0;
    for (i = 0; i < MAX_AST; i++)
        if (ast_size[i])
            ast_count++;
}

static int free_ast(void)
{
    int i;
    for (i = 0; i < MAX_AST; i++)
        if (!ast_size[i])
            return i;
    return -1;
}

static void spawn_ast(int slot, int size, int fx, int fy,
                      int speed)
{
    int ang = rnd() & 15;
    ast_size[slot] = (unsigned char)size;
    ast_shape[slot] = (unsigned char)(rnd() % 3);
    ast_fx[slot] = fx;
    ast_fy[slot] = fy;
    ast_vx[slot] = dir_x[ang] * speed / 16;
    ast_vy[slot] = dir_y[ang] * speed / 16;
    if (ast_vx[slot] == 0 && ast_vy[slot] == 0)
        ast_vx[slot] = speed;
}

static void start_wave(void)
{
    int i, n = 3 + wave;
    if (n > 7) n = 7;
    for (i = 0; i < MAX_AST; i++)
        ast_size[i] = 0;
    for (i = 0; i < MAX_BUL; i++)
        bul_life[i] = 0;
    for (i = 0; i < MAX_ABUL; i++)
        abul_life[i] = 0;
    alien_active = 0;
    alien_timer = 360;
    for (i = 0; i < n; i++) {
        int fx, fy, tries;
        fx = (rnd() & 127) << 4;
        fy = (FIELD_TOP + 16 + (rnd() % 140)) << 4;
        for (tries = 0; tries < 20; tries++) {
            if (iabs((fx >> 4) - ship_x) > 34
                || iabs((fy >> 4) - ship_y) > 34)
                break;
            fx = (rnd() & 127) << 4;
            fy = (FIELD_TOP + 16 + (rnd() % 140)) << 4;
        }
        spawn_ast(i, 3, fx, fy, 5 + wave + (rnd() & 3));
    }
    recount();
    hud_dirty = 1;
}

static void respawn_ship(void)
{
    ship_fx = 64 << 4;
    ship_fy = 102 << 4;
    ship_vx = 0;
    ship_vy = 0;
    ship_angle = 0;
    ship_x = 64;
    ship_y = 102;
    invuln = 90;
    explode_timer = 0;
}

static void setup_game(void)
{
    rng_state = 0xACE1U + (unsigned int)ticks
        + (unsigned int)games * 977U;
    score = 0;
    lives = 3;
    wave = 1;
    shots = 0;
    kills = 0;
    alien_kills = 0;
    hyper_count = 0;
    next_extra = 10000;
    paused = 0;
    frame_no = 0;
    fire_cool = 0;
    rot_cool = 0;
    hyper_cool = 0;
    games++;
    game_state = 2;
    respawn_ship();
    start_wave();
    mirror_score();
    clear_screen();
    draw_hud();
    draw_entities();
}

static void draw_title(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, "PLANETOIDS", C_TXT);
#ifdef SG6
    draw_line(2, "MACRONICS 1981", C_TXT);
    draw_line(3, "DESTRUA ROCHAS", C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(4, buf, C_TXT);
    draw_line(5, "H AJUDA", C_TXT);
    draw_line(6, "M/FOGO COMECA", C_TXT);
#else
    draw_small_centered(cy(44), "MACRONICS 1981");
    draw_small_centered(cy(60), "DESTRUA AS ROCHAS");
    draw_small_centered(cy(76), "E A NAVE ALIENIGENA");
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_small_centered(cy(120), buf);
    draw_small_centered(cy(148), "H AJUDA");
    draw_small_centered(cy(164), "M/FOGO COMECA");
#endif
#ifndef SG6
    /* enfeite: nave e tres rochas */
    ast_size[0] = 3; ast_shape[0] = 0;
    ast_fx[0] = 22 << 4; ast_fy[0] = 104 << 4;
    ast_size[1] = 2; ast_shape[1] = 1;
    ast_fx[1] = 104 << 4; ast_fy[1] = 96 << 4;
    ast_size[2] = 1; ast_shape[2] = 2;
    ast_fx[2] = 96 << 4; ast_fy[2] = 124 << 4;
    draw_ast_at(0, C_AST);
    draw_ast_at(1, C_AST);
    draw_ast_at(2, C_AST);
    ast_size[0] = ast_size[1] = ast_size[2] = 0;
    draw_ship_at(64, 108, 0, C_SHIP, 1);
#endif
}

static void draw_help(void)
{
    static const char *lines[6] = {
        "O P GIRA A NAVE", "I PROPULSAO",
        "M TIRO H HIPER", "ROCHA PARTE EM 2",
        "100 200 300 500", "3 VIDAS ONDAS+"
    };
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    for (i = 0; i < 6; i++)
        draw_line(1 + i, lines[i], C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    for (i = 0; i < 6; i++)
        draw_small_centered(cy(36 + i * 16), lines[i]);
    draw_small_centered(cy(172), "M VOLTA");
#endif
}

static void draw_end(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_line(1, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ONDA ", wave);
    draw_line(2, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ROCHAS ", kills);
    draw_line(3, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(5, buf, C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static void add_score(int pts)
{
    score += pts;
    if (score >= next_extra) {
        next_extra += 10000;
        lives++;
        ay_tone(0, 128, 10);
        sound_timer = 12;
    }
    mirror_score();
    hud_dirty = 1;
}

static void kill_ship(void)
{
    if (explode_timer > 0 || invuln > 0)
        return;
    deaths++;
    lives--;
    explode_timer = 45;
    hud_dirty = 1;
    ay_noise(10, 12);
    noise_timer = 25;
    ay_tone(0, 400, 10);
    sound_timer = 20;
}

static void split_ast(int i)
{
    int size = ast_size[i];
    int fx = ast_fx[i], fy = ast_fy[i];
    add_score(ast_pts[size] * 10);
    kills++;
    ay_noise(16, 9);
    noise_timer = 8;
    if (size > 1) {
        int j = free_ast();
        spawn_ast(i, size - 1, fx, fy, 8 + (3 - size) * 3
                  + (rnd() & 3));
        if (j >= 0)
            spawn_ast(j, size - 1, fx, fy, 8 + (3 - size) * 3
                      + (rnd() & 3));
    } else {
        ast_size[i] = 0;
    }
    recount();
}

static void fire_bullet(void)
{
    int i;
    for (i = 0; i < MAX_BUL; i++) {
        if (bul_life[i])
            continue;
        bul_life[i] = 30;
        bul_fx[i] = ship_fx + dir_x[ship_angle] * 7;
        bul_fy[i] = ship_fy + dir_y[ship_angle] * 7;
        bul_vx[i] = dir_x[ship_angle] * 3 + ship_vx / 2;
        bul_vy[i] = dir_y[ship_angle] * 3 + ship_vy / 2;
        shots++;
        ay_tone(1, 180, 7);
        sound_timer = 4;
        return;
    }
}

static void alien_shoot(void)
{
    int i;
    for (i = 0; i < MAX_ABUL; i++) {
        if (abul_life[i])
            continue;
        abul_life[i] = 90;
        abul_fx[i] = alien_fx;
        abul_fy[i] = alien_fy + (3 << 4);
        abul_vx[i] = clampi((ship_x - (alien_fx >> 4)) / 3,
                            -26, 26);
        abul_vy[i] = clampi((ship_y - (alien_fy >> 4)) / 3,
                            -26, 26);
        if (abul_vx[i] == 0 && abul_vy[i] == 0)
            abul_vy[i] = 20;
        ay_tone(2, 90, 6);
        return;
    }
}

static void wrap_fixed(int *fx, int *fy)
{
    if (*fx < 0) *fx += 128 << 4;
    if (*fx >= (128 << 4)) *fx -= 128 << 4;
    if (*fy < (FIELD_TOP << 4)) *fy += FIELD_H << 4;
    if (*fy >= (192 << 4)) *fy -= FIELD_H << 4;
}

static void step_game(int input, int ev)
{
    int i, j;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0) {
        ay_tone(0, 0, 0);
        ay_tone(1, 0, 0);
        ay_tone(2, 0, 0);
    }
    if (noise_timer > 0 && --noise_timer == 0)
        ay_noise(16, 0);
    if (fire_cool > 0) fire_cool--;
    if (rot_cool > 0) rot_cool--;
    if (hyper_cool > 0) hyper_cool--;
    if (invuln > 0) invuln--;

    erase_entities();

    /* nave */
    thrusting = 0;
    if (explode_timer > 0) {
        explode_timer--;
        if (explode_timer == 0) {
            if (lives > 0)
                respawn_ship();
            else {
                game_state = 3;
                draw_end();
                return;
            }
        }
    } else {
        if (rot_cool <= 0) {
            if (input & MOVE_LEFT) {
                ship_angle = (ship_angle + 15) & 15;
                rot_cool = 3;
            } else if (input & MOVE_RIGHT) {
                ship_angle = (ship_angle + 1) & 15;
                rot_cool = 3;
            }
        }
        if (input & MOVE_UP) {
            thrusting = 1;
            ship_vx += dir_x[ship_angle] / 8;
            ship_vy += dir_y[ship_angle] / 8;
            ship_vx = clampi(ship_vx, -40, 40);
            ship_vy = clampi(ship_vy, -40, 40);
        }
        if ((input & MOVE_DOWN || ev == 'H') && hyper_cool <= 0) {
            hyper_cool = 90;
            hyper_count++;
            ship_fx = (8 + (rnd() % 112)) << 4;
            ship_fy = (FIELD_TOP + 12 + (rnd() % 150)) << 4;
            ship_vx = 0;
            ship_vy = 0;
            invuln = 45;
            ay_tone(0, 60, 9);
            sound_timer = 8;
        }
        if ((input & MOVE_FIRE) && fire_cool <= 0) {
            fire_cool = 7;
            fire_bullet();
        }
        ship_vx -= ship_vx / 32;
        ship_vy -= ship_vy / 32;
        ship_fx += ship_vx;
        ship_fy += ship_vy;
        wrap_fixed(&ship_fx, &ship_fy);
        ship_x = ship_fx >> 4;
        ship_y = ship_fy >> 4;
    }

    /* planetoides */
    for (i = 0; i < MAX_AST; i++) {
        if (!ast_size[i])
            continue;
        ast_fx[i] += ast_vx[i];
        ast_fy[i] += ast_vy[i];
        wrap_fixed(&ast_fx[i], &ast_fy[i]);
    }

    /* tiros do jogador */
    for (i = 0; i < MAX_BUL; i++) {
        if (!bul_life[i])
            continue;
        bul_life[i]--;
        bul_fx[i] += bul_vx[i];
        bul_fy[i] += bul_vy[i];
        wrap_fixed(&bul_fx[i], &bul_fy[i]);
        if (!bul_life[i])
            continue;
        for (j = 0; j < MAX_AST; j++) {
            if (!ast_size[j])
                continue;
            if (iabs(wrap_dx(bul_fx[i] >> 4, ast_fx[j] >> 4))
                    <= ast_rad[ast_size[j]]
                && iabs((bul_fy[i] >> 4) - (ast_fy[j] >> 4))
                    <= ast_rad[ast_size[j]]) {
                bul_life[i] = 0;
                split_ast(j);
                break;
            }
        }
        if (bul_life[i] && alien_active
            && iabs(wrap_dx(bul_fx[i] >> 4, alien_fx >> 4)) <= 7
            && iabs((bul_fy[i] >> 4) - (alien_fy >> 4)) <= 4) {
            bul_life[i] = 0;
            alien_active = 0;
            alien_kills++;
            alien_timer = 600;
            add_score(500);
            ay_noise(12, 10);
            noise_timer = 12;
        }
    }

    /* nave alienigena */
    if (!alien_active) {
        if (alien_timer > 0)
            alien_timer--;
        else {
            alien_active = 1;
            alien_fire = 40;
            alien_fy = (FIELD_TOP + 20 + (rnd() % 120)) << 4;
            if (rnd() & 1) {
                alien_fx = 4 << 4;
                alien_vx = 10;
            } else {
                alien_fx = 124 << 4;
                alien_vx = -10;
            }
        }
    } else {
        alien_fx += alien_vx;
        if ((frame_no & 31) == 0)
            alien_fy += ((rnd() & 1) ? 8 : -8) << 4;
        if (alien_fy < (FIELD_TOP + 8) << 4)
            alien_fy = (FIELD_TOP + 8) << 4;
        if (alien_fy > 180 << 4)
            alien_fy = 180 << 4;
        if (alien_fx < 0 || alien_fx >= (128 << 4)) {
            alien_active = 0;
            alien_timer = 600;
        } else if (explode_timer <= 0) {
            if (alien_fire > 0)
                alien_fire--;
            else {
                alien_fire = 55;
                alien_shoot();
            }
        }
    }

    /* tiros da alienigena */
    for (i = 0; i < MAX_ABUL; i++) {
        if (!abul_life[i])
            continue;
        abul_life[i]--;
        abul_fx[i] += abul_vx[i];
        abul_fy[i] += abul_vy[i];
        wrap_fixed(&abul_fx[i], &abul_fy[i]);
        if (abul_life[i] && explode_timer <= 0
            && iabs(wrap_dx(abul_fx[i] >> 4, ship_x)) <= 4
            && iabs((abul_fy[i] >> 4) - ship_y) <= 4) {
            abul_life[i] = 0;
            kill_ship();
        }
    }

    /* colisoes da nave */
    if (explode_timer <= 0 && invuln <= 0) {
        for (i = 0; i < MAX_AST; i++) {
            if (!ast_size[i])
                continue;
            if (iabs(wrap_dx(ship_x, ast_fx[i] >> 4))
                    <= ast_rad[ast_size[i]] + 3
                && iabs(ship_y - (ast_fy[i] >> 4))
                    <= ast_rad[ast_size[i]] + 3) {
                kill_ship();
                break;
            }
        }
        if (explode_timer <= 0 && alien_active
            && iabs(wrap_dx(ship_x, alien_fx >> 4)) <= 9
            && iabs(ship_y - (alien_fy >> 4)) <= 6)
            kill_ship();
    }

    /* fim da onda */
    recount();
    if (ast_count == 0 && game_state == 2) {
        completed++;
        wave++;
        respawn_ship();
        start_wave();
        ay_tone(0, 96, 10);
        sound_timer = 10;
    }

    draw_entities();
    if (hud_dirty)
        draw_hud();
}

/* controles: quem comecou escolhe; nao misturar.
 * Teclado: O/P gira, I propulsao, Q/H hiperespaco,
 * M/espaco tiro. Joystick 1: esq/dir gira, cima
 * propulsao, baixo hiperespaco, fogo tiro. */
static int read_controls(void)
{
    int input = 0;
    unsigned char y1;
    if (control_joystick_mode) {
        y1 = scan_line(0xFD);
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x20) input |= MOVE_FIRE;
        input_fire_joy = (y1 & 0x20) != 0;
        input_fire_key = 0;
    } else {
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;   /* O */
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;  /* P */
        y1 = scan_line(0xFD);
        if (y1 & 0x02) input |= MOVE_UP;                  /* I */
        if (y1 & 0x04) input |= MOVE_DOWN;                /* Q */
        input_fire_key = 0;
        if (scan_line(0xDF) & 0x02) {                     /* M */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {                     /* espaco */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        input_fire_joy = 0;
    }
    return input;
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
    score = 0;
    hi_score = 0;
    lives = 3;
    wave = 1;
    ship_x = 64;
    ship_y = 102;
    ship_angle = 0;
    ast_count = 0;
    shots = 0;
    kills = 0;
    deaths = 0;
    completed = 0;
    paused = 0;
    frame_no = 0;
    games = 0;
    alien_active = 0;
    alien_kills = 0;
    hyper_count = 0;
    invuln = 0;
    explode_timer = 0;
    for (i = 0; i < MAX_AST; i++)
        ast_size[i] = 0;
    rng_state = 0xACE1U;
    game_state = 0;
    control_joystick_mode = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);               /* SG6, CSS=0 */
#elif defined(MONO)
    z80_outp(0x80, 0x9E);               /* RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);               /* CG6, CSS=0 */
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
        int input;
        poll_input();
        input = read_controls();
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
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
        } else if (game_state == 2) {
            if (ev_char == 'T') {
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
                } else {
                    clear_screen();
                    draw_hud();
                    draw_entities();
                }
            } else if (!paused) {
                step_game(input, ev_char);
            }
        }
        frame_wait();
    }
    return 0;
}
