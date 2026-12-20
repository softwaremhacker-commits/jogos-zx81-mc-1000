/*
 * GOBBLEMAN ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Substituto declarado: The Wizard's Warriors so teve
 * edicao ZX Spectrum 48K (Abersoft, 1983; Mastertronic),
 * sem edicao ZX81 nas descricoes publicas. Gobbleman
 * teve edicao ZX81 confirmada (Artic Computing, 1982):
 * versao do Pac-Man, percorrer o labirinto comendo os
 * pontos de comida fugindo dos fantasmas; a estrela
 * magica permite vingar-se deles por um tempo curto;
 * sem fruta de bonus e sem jaula central. Recriacao
 * original em C (z88dk, +mc1000); nenhuma ROM baixada,
 * nenhum codigo/desenho/som original copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 34 do conjunto ZX 81 - MC 1000. Modo de jogo
 * (-subtype=gaming, TLOAD, pagina reinicializada, placar
 * espelhado, IRQ da ROM nao encadeada, tick 368 Hz),
 * matriz pelo AY com reg7 reescrito a cada varredura,
 * desenho incremental, quem comeca escolhe teclado/
 * joystick (Q e baixo do joystick 1). CG6 128x192 CSS=0
 * $80=$98, fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos; EMU1000
 * nao renderiza SG6). BSS < $4000. Sem soma de booleanos.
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
#define C_MON   3
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define C_LINE 3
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
    if (!control_joystick_mode) {
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;   /* O */
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;  /* P */
        if (scan_line(0xDF) & 0x02) {                     /* M */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFD) & 0x01) input |= MOVE_DOWN; /* A */
        if (scan_line(0xEF) & 0x08) {        /* espaco */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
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

/* ---------------- o jogo ----------------------------------------
 * GOBBLEMAN (Artic Computing, ZX81, 1982), substituto
 * declarado de The Wizard's Warriors, que so teve edicao
 * ZX Spectrum 48K (Abersoft/Mastertronic), sem edicao
 * ZX81 nas descricoes publicas. Regras publicas do
 * Gobbleman: versao do Pac-Man para o ZX81; percorrer o
 * labirinto assombrado comendo os pontos de comida ate
 * ser comido por um fantasma; ao comer uma estrela
 * magica (power pill), pode vingar-se dos fantasmas por
 * um tempo curto; sem fruta de bonus e sem jaula central
 * dos fantasmas. */
#define MW 20
#define MH 14

int game_state;   /* 0 titulo 1 ajuda 2 jogando 4 fim */
int score, hi_score, lives, level, dots_left, dots_eaten;
int player_x, player_y, facing, want_dir, paused, frame_no;
int games, frightened, ghosts_eaten, deaths, hud_dirty;
int msg_id, chain;
unsigned char map_tiles[MW * MH];
unsigned char ghost_x[4], ghost_y[4], ghost_alive[4];
unsigned char ghost_dir[4];
static unsigned int rng_state;
int move_timer, ghost_timer, freeze_timer;
static int msg_dirty;
static const char *msg_text;
static const char *const map_init[MH] = {
    "####################",
    "#*...#........#...*#",
    "#.##.#.######.#.##.#",
    "#..................#",
    "#.##.##.####.##.##.#",
    "#....#........#....#",
    "####.#.##  ##.#.####",
    "     ....GG....     ",
    "####.#.######.#.####",
    "#........##........#",
    "#.##.###....###.##.#",
    "#*...#... ....#...*#",
    "#.##.#.######.#.##.#",
    "####################"
};
static const unsigned char ghost_home[4][2] = {
    {9,6},{10,6},{9,7},{10,7}
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

#ifdef SG6
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (g[r * 2] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void draw_row_text(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    rect_el(0, row * 4, 64, 4, C_BG);
    mini_text(x, row * 4 + 1, s, c);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    rect(0, line_y(row), 128, 16, C_BG);
    draw_text_xy(x, line_y(row), s, c, 2);
#endif
}

static void hud_pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void draw_hud(void)
{
    char buf[32];
    buf[0] = 0;
    hud_pair(buf, "SC", score);
    hud_pair(buf, " NV", level);
    hud_pair(buf, " VD", lives);
    draw_row_text(0, buf, C_TXT);
    if (msg_dirty) {
        draw_row_text(1, msg_text, C_TREAS);
        msg_dirty = 0;
    }
    hud_dirty = 0;
}

static void set_msg(const char *s, int id)
{
    if (msg_text != s)
        msg_dirty = 1;
    msg_text = s;
    msg_id = id;
    hud_dirty = 1;
}

static char tile_at(int x, int y)
{
    if (y == 7) {
        if (x < 0) x += MW;
        if (x >= MW) x -= MW;
    }
    if (x < 0 || y < 0 || x >= MW || y >= MH) return '#';
    return (char)map_tiles[y * MW + x];
}

static int ghost_at(int x, int y)
{
    int i;
    for (i = 0; i < 4; i++)
        if (ghost_alive[i] && ghost_x[i] == x && ghost_y[i] == y)
            return i;
    return -1;
}

static void cell_rect(int cx, int cy, int dx, int dy,
                      int w, int h, unsigned char c)
{
#ifdef SG6
    (void)dx; (void)dy;
    rect_el(2 + cx * 3, 10 + cy * 2, w > 2 ? 3 : w,
            h > 1 ? 2 : 1, c);
#else
    rect(4 + cx * 6 + dx, 34 + cy * 11 + dy, w, h, c);
#endif
}

static void draw_cell(int cx, int cy)
{
    char t = tile_at(cx, cy);
    int g = ghost_at(cx, cy);
#ifdef SG6
    if (t == '#')
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2, C_WALL);
    else
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2, C_BG);
    if (t == '.')
        sg_plot_el(3 + cx * 3, 10 + cy * 2, C_WALL);
    if (t == '*')
        rect_el(3 + cx * 3, 10 + cy * 2, 1, 2, C_TREAS);
    if (g >= 0)
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2,
                frightened > 0 ? C_ACC : C_MON);
    if (cx == player_x && cy == player_y) {
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2, C_TREAS);
        sg_plot_el(3 + cx * 3, 10 + cy * 2, C_BG);
    }
    return;
#endif
    cell_rect(cx, cy, 0, 0, 6, 11, C_BG);
    if (t == '#') {
        cell_rect(cx, cy, 0, 1, 6, 9, C_WALL);
        cell_rect(cx, cy, 1, 4, 4, 2, C_BG);
    } else if (t == '.') {
        cell_rect(cx, cy, 2, 4, 2, 3, C_TXT);
    } else if (t == '*') {
        if ((frame_no & 8) == 0)
            cell_rect(cx, cy, 1, 2, 4, 7, C_TREAS);
        else
            cell_rect(cx, cy, 2, 3, 2, 5, C_TREAS);
    }
    if (g >= 0) {
        unsigned char c = frightened > 0 ? C_ACC : C_MON;
        cell_rect(cx, cy, 1, 1, 4, 8, c);
        cell_rect(cx, cy, 1, 9, 1, 2, c);
        cell_rect(cx, cy, 4, 9, 1, 2, c);
        cell_rect(cx, cy, 1, 3, 1, 2, C_BG);
        cell_rect(cx, cy, 4, 3, 1, 2, C_BG);
    }
    if (cx == player_x && cy == player_y) {
        cell_rect(cx, cy, 1, 1, 4, 9, C_TREAS);
        /* boca aberta na direcao encarada */
        if (facing == MOVE_RIGHT)
            cell_rect(cx, cy, 4, 4, 2, 3, C_BG);
        else if (facing == MOVE_LEFT)
            cell_rect(cx, cy, 0, 4, 2, 3, C_BG);
        else if (facing == MOVE_UP)
            cell_rect(cx, cy, 2, 0, 2, 4, C_BG);
        else
            cell_rect(cx, cy, 2, 7, 2, 4, C_BG);
    }
}

static void draw_map(void)
{
    int x, y;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            draw_cell(x, y);
}

static void draw_play(void)
{
    clear_screen();
    msg_dirty = 1;
    draw_hud();
    draw_map();
}

static void draw_title(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "GOBBLEMAN", C_TXT);
    rect_el(8, 13, 12, 10, C_TREAS);
    rect_el(16, 17, 4, 3, C_BG);
    rect_el(34, 13, 12, 10, C_MON);
    rect_el(37, 16, 2, 3, C_BG);
    rect_el(42, 16, 2, 3, C_BG);
    draw_line(4, "COMA OS PONTOS", C_TREAS);
    draw_line(5, "M TECLADO", C_TXT);
    draw_line(6, "FOGO JOYSTICK", C_TXT);
    draw_line(7, "H AJUDA", C_TXT);
#else
    draw_line(0, "GOBBLEMAN", C_TXT);
    draw_line(1, "ZX81 1982", C_TREAS);
    rect(18, 52, 34, 40, C_TREAS);      /* gobbleman */
    rect(40, 66, 14, 12, C_BG);
    rect(76, 52, 34, 40, C_MON);        /* fantasma */
    rect(76, 92, 8, 8, C_MON);
    rect(92, 92, 8, 8, C_MON);
    rect(84, 62, 6, 10, C_BG);
    rect(98, 62, 6, 10, C_BG);
    rect(58, 70, 4, 5, C_TXT);
    rect(66, 70, 4, 5, C_TXT);
    draw_line(7, "COMA OS PONTOS", C_TREAS);
    draw_line(8, "M TECLADO", C_TXT);
    draw_line(9, "FOGO JOYSTICK", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "O P I A MOVE", C_TXT);
    draw_line(2, "PONTO 10", C_TXT);
    draw_line(3, "ESTRELA 50", C_TXT);
    draw_line(4, "FANTASMA 200", C_TXT);
    draw_line(5, "SEM FRUTA", C_TXT);
    draw_line(6, "TUNEL ATRAVESSA", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "O P ESQ DIR", C_TXT);
    draw_line(3, "I SOBE A DESCE", C_TXT);
    draw_line(4, "PONTO VALE 10", C_TXT);
    draw_line(5, "ESTRELA 50 E", C_TXT);
    draw_line(6, "ASSUSTA FANTASMA", C_TXT);
    draw_line(7, "FANTASMA 200", C_TXT);
    draw_line(8, "SEM FRUTA", C_TXT);
    draw_line(9, "TUNEL ATRAVESSA", C_TXT);
    draw_line(10, "M VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PONTOS ", score);
    draw_line(2, buf, C_TREAS);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(3, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "NIVEL ", level);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M TITULO", C_TXT);
#else
    draw_line(2, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PONTOS ", score);
    draw_line(4, buf, C_TREAS);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(5, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "NIVEL ", level);
    draw_line(6, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "FANTASMAS ", ghosts_eaten);
    draw_line(7, buf, C_TXT);
    draw_line(9, "M TITULO", C_TXT);
#endif
}

static void reset_positions(void)
{
    int i;
    player_x = 9; player_y = 11;
    facing = MOVE_LEFT; want_dir = MOVE_LEFT;
    frightened = 0; chain = 0;
    move_timer = 0; ghost_timer = 0;
    for (i = 0; i < 4; i++) {
        ghost_x[i] = ghost_home[i][0];
        ghost_y[i] = ghost_home[i][1];
        ghost_alive[i] = 1;
        ghost_dir[i] = (unsigned char)(i & 1 ? MOVE_RIGHT
                                             : MOVE_LEFT);
    }
}

static void setup_level(void)
{
    int x, y;
    dots_left = 0;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++) {
            char t = map_init[y][x];
            if (t == 'G') t = ' ';
            map_tiles[y * MW + x] = (unsigned char)t;
            if (t == '.' || t == '*') dots_left++;
        }
    reset_positions();
    freeze_timer = 20;
    set_msg("COMA OS PONTOS!", 1);
    draw_play();
}

static void setup_game(void)
{
    games++;
    score = 0; lives = 3; level = 1;
    dots_eaten = 0; ghosts_eaten = 0; deaths = 0;
    paused = 0; frame_no = 0;
    rng_state = 0xACE1U + (unsigned int)games * 977U;
    game_state = 2;
    setup_level();
    sync_score();
}

static int dir_dx(int dir)
{
    if (dir == MOVE_LEFT) return -1;
    if (dir == MOVE_RIGHT) return 1;
    return 0;
}

static int dir_dy(int dir)
{
    if (dir == MOVE_UP) return -1;
    if (dir == MOVE_DOWN) return 1;
    return 0;
}

static int can_go(int x, int y, int dir)
{
    int nx = x + dir_dx(dir), ny = y + dir_dy(dir);
    if (ny == 7 && nx < 0) nx = MW - 1;
    if (ny == 7 && nx >= MW) nx = 0;
    return tile_at(nx, ny) != '#';
}

static void wrap_pos(int *x, int y)
{
    if (y == 7 && *x < 0) *x = MW - 1;
    if (y == 7 && *x >= MW) *x = 0;
}

static void die(void)
{
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        lives = 0;
        sync_score();
        game_state = 4;
        draw_end();
        return;
    }
    set_msg("FANTASMA PEGOU!", 90);
    reset_positions();
    freeze_timer = 30;
    draw_play();
}

static void eat_ghost(int g)
{
    int pts = 200 << chain;
    if (chain < 3) chain++;
    score += pts;
    ghosts_eaten++;
    ghost_x[g] = ghost_home[g][0];
    ghost_y[g] = ghost_home[g][1];
    set_msg("FANTASMA COMIDO!", 91);
    sfx_enc();
    hud_dirty = 1;
    sync_score();
}

static void check_contact(void)
{
    int g = ghost_at(player_x, player_y);
    if (g < 0 || freeze_timer > 0)
        return;
    if (frightened > 0)
        eat_ghost(g);
    else
        die();
}

static void step_player(void)
{
    int ox = player_x, oy = player_y, nx, ny;
    char t;
    if (can_go(player_x, player_y, want_dir))
        facing = want_dir;
    if (!can_go(player_x, player_y, facing))
        return;
    nx = player_x + dir_dx(facing);
    ny = player_y + dir_dy(facing);
    wrap_pos(&nx, ny);
    player_x = nx; player_y = ny;
    t = tile_at(nx, ny);
    if (t == '.' || t == '*') {
        map_tiles[ny * MW + nx] = ' ';
        dots_left--;
        dots_eaten++;
        if (t == '*') {
            score += 50;
            frightened = 240;   /* ~8 s a 30 fps */
            chain = 0;
            set_msg("ESTRELA MAGICA!", 92);
            sfx_ok();
            draw_map();
        } else {
            score += 10;
        }
        hud_dirty = 1;
        sync_score();
    }
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    check_contact();
    if (game_state == 2 && dots_left <= 0) {
        level++;
        if (level % 3 == 0 && lives < 5) lives++;
        set_msg("NIVEL COMPLETO!", 93);
        sfx_fanfare();
        setup_level();
    }
}

static int opposite(int dir)
{
    if (dir == MOVE_LEFT) return MOVE_RIGHT;
    if (dir == MOVE_RIGHT) return MOVE_LEFT;
    if (dir == MOVE_UP) return MOVE_DOWN;
    return MOVE_UP;
}

static void step_ghosts(void)
{
    static const int dirs[4] = {
        MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN
    };
    int i, k, best, bestd, tx, ty;
    for (i = 0; i < 4; i++) {
        int ox, oy, nx, ny, cand[4], nc = 0;
        if (!ghost_alive[i])
            continue;
        for (k = 0; k < 4; k++) {
            if (dirs[k] == opposite(ghost_dir[i]))
                continue;
            if (can_go(ghost_x[i], ghost_y[i], dirs[k]))
                cand[nc++] = dirs[k];
        }
        if (nc == 0) {
            ghost_dir[i] = (unsigned char)opposite(ghost_dir[i]);
            if (!can_go(ghost_x[i], ghost_y[i], ghost_dir[i]))
                continue;
            cand[nc++] = ghost_dir[i];
        }
        /* alvos diferentes: persegue, embosca, flanqueia,
         * patrulha; assustado foge (inverte a escolha) */
        tx = player_x; ty = player_y;
        if (i == 1) {
            tx += dir_dx(facing) * 3;
            ty += dir_dy(facing) * 3;
        } else if (i == 2) {
            tx = MW - 1 - player_x;
            ty = player_y;
        } else if (i == 3 && (frame_no & 256)) {
            tx = 1; ty = 1;
        }
        best = cand[0]; bestd = 999;
        for (k = 0; k < nc; k++) {
            int d;
            nx = ghost_x[i] + dir_dx(cand[k]);
            ny = ghost_y[i] + dir_dy(cand[k]);
            d = nx - tx; if (d < 0) d = -d;
            d += ny - ty < 0 ? ty - ny : ny - ty;
            if (frightened > 0) d = -d;
            d += (int)(rnd() & 1);
            if (d < bestd) {
                bestd = d;
                best = cand[k];
            }
        }
        ghost_dir[i] = (unsigned char)best;
        ox = ghost_x[i]; oy = ghost_y[i];
        nx = ox + dir_dx(best);
        ny = oy + dir_dy(best);
        wrap_pos(&nx, ny);
        ghost_x[i] = (unsigned char)nx;
        ghost_y[i] = (unsigned char)ny;
        draw_cell(ox, oy);
        draw_cell(nx, ny);
        /* troca de casa com o jogador tambem pega */
        if (nx == player_x && ny == player_y)
            check_contact();
        if (game_state != 2)
            return;
    }
}

static void step_play(int input, int fire_edge)
{
    int gperiod;
    (void)fire_edge;
    frame_no++;
    if (input & MOVE_LEFT) want_dir = MOVE_LEFT;
    else if (input & MOVE_RIGHT) want_dir = MOVE_RIGHT;
    else if (input & MOVE_UP) want_dir = MOVE_UP;
    else if (input & MOVE_DOWN) want_dir = MOVE_DOWN;
    if (freeze_timer > 0) {
        freeze_timer--;
        if (hud_dirty) draw_hud();
        return;
    }
    if (frightened > 0) {
        frightened--;
        if (frightened == 0) {
            chain = 0;
            draw_map();
            set_msg("COMA OS PONTOS!", 1);
        }
    }
    move_timer++;
    if (move_timer >= 4) {
        move_timer = 0;
        step_player();
    }
    if (game_state != 2)
        return;
    gperiod = 8 - (level - 1);
    if (gperiod < 4) gperiod = 4;
    if (frightened > 0) gperiod += 2;
    ghost_timer++;
    if (ghost_timer >= gperiod) {
        ghost_timer = 0;
        step_ghosts();
    }
    if (game_state == 2 && hud_dirty)
        draw_hud();
    sync_score();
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
    int prev_fire = 0, prev_input = 0, i;
    game_state = 0;
    score = 0; hi_score = 0; lives = 3; level = 1;
    dots_left = 0; dots_eaten = 0; ghosts_eaten = 0;
    deaths = 0; frightened = 0; chain = 0; msg_id = 0;
    player_x = 9; player_y = 11;
    facing = MOVE_LEFT; want_dir = MOVE_LEFT;
    paused = 0; frame_no = 0; games = 0;
    hud_dirty = 0; msg_text = "";
    move_timer = 0; ghost_timer = 0; freeze_timer = 0;
    for (i = 0; i < MW * MH; i++)
        map_tiles[i] = ' ';
    for (i = 0; i < 4; i++) {
        ghost_alive[i] = 0; ghost_x[i] = 0; ghost_y[i] = 0;
        ghost_dir[i] = MOVE_LEFT;
    }
    rng_state = 0xACE1U;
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
        int input, edge, fire_held, fire_edge;
        poll_input();
        input = read_input();
        edge = input & ~prev_input;
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_play();
            } else if (!paused)
                step_play(input, fire_edge);
        }
        (void)edge;
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
