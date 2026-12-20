/*
 * SUDOKU ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ---------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * "Super Sudoku '81" (2006, Simon Holdsworth, ZX81 16K),
 * programa completo de Sudoku com variantes 9x9 (blocos
 * 3x3) e 6x6 (blocos 3x2), geracao de quebra-cabecas em
 * varios niveis, conferencia da solucao, dicas e
 * instrucoes. Regras: preencher a grade sem repetir
 * digito em linha, coluna ou bloco.
 * Recriacao original em C (z88dk, +mc1000) a partir dessas
 * descricoes; nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou texto original foi copiado. Adaptacoes no
 * README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 37 do conjunto ZX 81 - MC 1000. Modo de jogo,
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
 * Sudoku: preencher a grade (9x9 com blocos 3x3, ou 6x6
 * com blocos 3x2) com digitos sem repetir em linha,
 * coluna ou bloco. O programa gera o quebra-cabeca,
 * confere a solucao e da dicas, como a edicao ZX81
 * descrita. Implementacao original. */
#if defined(SG6)
#define C_GIVEN 1
#define C_PLR 0
#define C_BAD 3
#define C_GRID 0
#define C_THICK 1
#define C_CURSOR 3
#define C_ENTRY 0
#elif defined(MONO)
#define C_GIVEN 0
#define C_PLR 0
#define C_BAD 0
#define C_GRID 0
#define C_THICK 0
#define C_CURSOR 0
#define C_ENTRY 0
#else
#define C_GIVEN 1
#define C_PLR 0
#define C_BAD 3
#define C_GRID 0
#define C_THICK 1
#define C_CURSOR 3
#define C_ENTRY 0
#endif

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 vitoria */
int board_size;   /* 9 ou 6 */
int difficulty;   /* 0 facil 1 medio 2 dificil */
int cursor_x, cursor_y, entry_mode, paused, show_cursor;
int moves, errors, hints_used, wins, puzzle_no, frame_no;
int last_empty, last_conflicts;
unsigned char board[81];
unsigned char given[81];    /* 1 pista inicial, 2 dica */
unsigned char solution[81];
static unsigned char row_ord[9], col_ord[9], digit_perm[9];
static unsigned char shuffle_idx[81];
static char msg[28];
static int fire_prev, prev_input;
static unsigned int rng_state;

static const char *diff_name[3] = { "FACIL", "MEDIO", "DIFICIL" };

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)wins;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((wins >> 8) & 0xFF);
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

/* ---------------- geracao --------------------------------------- */
static int block_h(void) { return board_size == 9 ? 3 : 2; }

static void shuffle_bytes(unsigned char *a, int n)
{
    int i, j;
    unsigned char t;
    for (i = n - 1; i > 0; i--) {
        j = rnd() % (i + 1);
        t = a[i]; a[i] = a[j]; a[j] = t;
    }
}
/* ordem de linhas/colunas: embaralha faixas e dentro delas */
static void make_order(unsigned char *ord, int band)
{
    unsigned char bands[3], within[3];
    int nb = board_size / band, b, i, k = 0;
    for (b = 0; b < nb; b++)
        bands[b] = (unsigned char)b;
    shuffle_bytes(bands, nb);
    for (b = 0; b < nb; b++) {
        for (i = 0; i < band; i++)
            within[i] = (unsigned char)(bands[b] * band + i);
        shuffle_bytes(within, band);
        for (i = 0; i < band; i++)
            ord[k++] = within[i];
    }
}
static int base_digit(int r, int c)
{
    if (board_size == 9)
        return (r * 3 + r / 3 + c) % 9 + 1;
    return ((r % 2) * 3 + r / 2 + c) % 6 + 1;
}
static void generate(void)
{
    int r, c, i, keep, total = board_size * board_size;
    rng_state ^= (unsigned int)ticks * 257U
        + (unsigned int)frame_no * 31U
        + (unsigned int)puzzle_no * 977U
        + (unsigned int)(board_size * 7 + difficulty);
    for (i = 0; i < board_size; i++)
        digit_perm[i] = (unsigned char)(i + 1);
    shuffle_bytes(digit_perm, board_size);
    make_order(row_ord, block_h());
    make_order(col_ord, 3);
    for (r = 0; r < board_size; r++)
        for (c = 0; c < board_size; c++)
            solution[r * board_size + c] = digit_perm[
                base_digit(row_ord[r], col_ord[c]) - 1];
    if (board_size == 9)
        keep = difficulty == 0 ? 42 : difficulty == 1 ? 34 : 28;
    else
        keep = difficulty == 0 ? 20 : difficulty == 1 ? 16 : 13;
    for (i = 0; i < total; i++)
        shuffle_idx[i] = (unsigned char)i;
    shuffle_bytes(shuffle_idx, total);
    for (i = 0; i < 81; i++) {
        board[i] = 0;
        given[i] = 0;
        if (i >= total)
            solution[i] = 0;
    }
    for (i = 0; i < keep; i++) {
        int idx = shuffle_idx[i];
        board[idx] = solution[idx];
        given[idx] = 1;
    }
    cursor_x = 0;
    cursor_y = 0;
    for (i = 0; i < total; i++)
        if (!given[i]) {
            cursor_x = i % board_size;
            cursor_y = i / board_size;
            break;
        }
    moves = 0;
    errors = 0;
    hints_used = 0;
    entry_mode = 0;
    paused = 0;
    last_empty = total - keep;
    last_conflicts = 0;
    scopy(msg, "");
}

/* ---------------- regras ---------------------------------------- */
static int cell_conflict(int cx, int cy)
{
    int i, j, v = board[cy * board_size + cx];
    int bh = block_h();
    if (!v)
        return 0;
    for (i = 0; i < board_size; i++) {
        if (i != cx && board[cy * board_size + i] == v)
            return 1;
        if (i != cy && board[i * board_size + cx] == v)
            return 1;
    }
    for (j = (cy / bh) * bh; j < (cy / bh) * bh + bh; j++)
        for (i = (cx / 3) * 3; i < (cx / 3) * 3 + 3; i++)
            if ((i != cx || j != cy)
                && board[j * board_size + i] == v)
                return 1;
    return 0;
}
static void count_board(void)
{
    int x, y;
    last_empty = 0;
    last_conflicts = 0;
    for (y = 0; y < board_size; y++)
        for (x = 0; x < board_size; x++) {
            if (!board[y * board_size + x])
                last_empty++;
            else if (cell_conflict(x, y))
                last_conflicts++;
        }
}

/* ---------------- desenho --------------------------------------- */
static int cell_px(void) { return board_size == 9 ? 12 : 16; }
static int board_x(void) { return board_size == 9 ? 10 : 16; }

static void draw_cell(int cx, int cy)
{
    int idx = cy * board_size + cx;
    int v = board[idx];
    int is_cursor = show_cursor && cx == cursor_x && cy == cursor_y;
    char buf[2];
    buf[0] = (char)('0' + v);
    buf[1] = 0;
#ifdef SG6
    {
        /* SG6: cor por bloco 2x3, por isso digitos todos
         * amarelos em glifo 3x4 (celula 6x4); jogador tem
         * ponto verde, conflito ponto vermelho, cursor e
         * barra lateral azul (vermelha digitando) e blocos
         * de colunas separados por barra azul. */
        static const unsigned char sg_digit[10][4] = {
            {7,5,5,7},{2,6,2,7},{7,1,2,7},{7,3,1,7},
            {5,5,7,1},{7,6,1,7},{7,6,5,7},{7,1,2,2},
            {7,7,5,7},{7,5,7,1}
        };
        int cw = board_size == 9 ? 6 : 8;
        int ex = board_size == 9 ? 4 + cx * cw : 8 + cx * cw;
        int ey = 4 + cy * 4;
        int r, col;
        rect_el(ex, ey, cw, 4, 4);
        if (cx % 3 == 2 && cx != board_size - 1)
            rect_el(ex + cw - 1, ey, 1, 4, 2);
        if (v) {
            for (r = 0; r < 4; r++)
                for (col = 0; col < 3; col++)
                    if (sg_digit[v][r] & (4 >> col))
                        sg_plot_el(ex + cw / 2 - 1 + col,
                                   ey + r, 1);
            if (!given[idx])
                sg_plot_el(ex + cw - 2, ey + 3,
                           cell_conflict(cx, cy) ? 3 : 0);
        }
        if (is_cursor)
            rect_el(ex + cw - 1, ey, 1, 4,
                    entry_mode ? 3 : 2);
    }
#else
    {
        int cp = cell_px();
        int x = board_x() + cx * cp;
        int y = 30 + cy * cp;
        unsigned char dc;
        rect(x, y, cp, cp, is_cursor
             ? (entry_mode ? C_ENTRY : C_CURSOR) : C_BG);
        if (cx == 0)
            rect(x, y, 1, cp, C_THICK);
        if (cy == 0)
            rect(x, y, cp, 1, C_THICK);
        rect(x + cp - 1, y, 1, cp,
             (cx % 3 == 2) ? C_THICK : C_GRID);
        rect(x, y + cp - 1, cp, 1,
             (cy % block_h() == block_h() - 1) ? C_THICK : C_GRID);
        if (v) {
#ifdef MONO
            dc = is_cursor ? 1 : 0;
            (void)dc;
            draw_text_xy(x + cp / 2 - 3, y + cp / 2 - 5, buf,
                         is_cursor ? 1 : 0, 2);
            if (given[idx])
                rect(x + cp / 2 - 3, y + cp - 3, 6, 1,
                     is_cursor ? 1 : 0);
#else
            if (is_cursor)
                dc = given[idx] ? C_GIVEN : C_BG;
            else if (given[idx])
                dc = C_GIVEN;
            else if (cell_conflict(cx, cy))
                dc = C_BAD;
            else
                dc = C_PLR;
            draw_text_xy(x + cp / 2 - 3, y + cp / 2 - 5, buf, dc, 2);
#endif
        }
    }
#endif
}
static void draw_board(void)
{
    int x, y;
    for (y = 0; y < board_size; y++)
        for (x = 0; x < board_size; x++)
            draw_cell(x, y);
}
static void settings_line(char *buf)
{
    num_buf(buf, "SUDOKU ", board_size, "X");
    {
        char num[4];
        num_to_str(num, board_size);
        scat(buf, num);
    }
    scat(buf, " ");
    scat(buf, diff_name[difficulty]);
}
static void clear_hud_top(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 0; i < 32; i++)
        v[i] = 0;
#else
    rect(0, 0, 128, 28, C_BG);
#endif
}
static void clear_hud_bottom(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 416; i < 448; i++)
        v[i] &= 0xF0;
    for (i = 448; i < 512; i++)
        v[i] = 0;
#else
    rect(0, 140, 128, 52, C_BG);
#endif
}
static void draw_hud(void)
{
    char buf[40];
    clear_hud_top();
    settings_line(buf);
    txt2(4, 0, buf);
    scopy(buf, "MOV ");
    {
        char num[10];
        num_to_str(num, moves);
        scat(buf, num);
        scat(buf, " ERR ");
        num_to_str(num, errors);
        scat(buf, num);
        scat(buf, " DICA ");
        num_to_str(num, hints_used);
        scat(buf, num);
    }
    txt3(16, 0, buf, "");
    clear_hud_bottom();
    if (msg[0])
        txt2(144, 40, msg);
    txt3(158, 44, "SETAS MOVE  ENTER DIGITA", "SETAS M C H");
    txt3(172, 44, "M GIRA  C CONFERE  H DICA", "");
}
static void draw_play(void)
{
    clear_screen();
    draw_hud();
    draw_board();
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("SUDOKU");
    show_cursor = 0;
    draw_board();
    show_cursor = 1;
    settings_line(buf);
    txt2(142, 40, buf);
    txt3(154, 44, "S TAMANHO  D NIVEL  H AJUDA", "S D H M FOGO");
    txt3(168, 44, "M FOGO JOGA", "");
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "SEM REPETIR");
    draw_small_centered(19, "LINHA COLUNA");
    draw_small_centered(26, "E BLOCO");
    draw_small_centered(33, "M FOGO VOLTA");
#else
    draw_small_centered(36, "PREENCHA A GRADE SEM REPETIR");
    draw_small_centered(50, "DIGITO EM LINHA COLUNA OU BLOCO");
    draw_small_centered(64, "9X9 BLOCOS 3X3  6X6 BLOCOS 3X2");
    draw_small_centered(78, "SETAS 5 6 7 8 MOVEM O CURSOR");
    draw_small_centered(92, "ENTER ABRE DIGITAR 1 A 9 0 APAGA");
    draw_small_centered(106, "M OU FOGO GIRA O DIGITO");
    draw_small_centered(120, "C CONFERE  H DICA  N NOVO");
    draw_small_centered(134, "ESPACO PAUSA  X TITULO");
    draw_small_centered(148, "NO TITULO S TAMANHO D NIVEL");
    draw_small_centered(168, "M OU FOGO VOLTA");
#endif
}
static void draw_win(void)
{
    char buf[40];
    clear_screen();
    big_title("PARABENS");
    show_cursor = 0;
    draw_board();
    show_cursor = 1;
    scopy(buf, "MOV ");
    {
        char num[10];
        num_to_str(num, moves);
        scat(buf, num);
        scat(buf, " ERR ");
        num_to_str(num, errors);
        scat(buf, num);
        scat(buf, " DICA ");
        num_to_str(num, hints_used);
        scat(buf, num);
    }
    txt2(144, 40, buf);
    txt3(160, 44, "GRADE COMPLETA SEM CONFLITO", "");
    txt3(176, 44, "M FOGO NOVO  X TITULO", "M NOVO X TITULO");
}

/* ---------------- acoes ----------------------------------------- */
static void set_msg(const char *s)
{
    scopy(msg, s);
    draw_hud();
}
static void win_game(void)
{
    wins++;
    mirror_score();
    game_state = 3;
    entry_mode = 0;
    sfx_fanfare();
    draw_win();
}
static void after_place(void)
{
    count_board();
    if (last_empty == 0 && last_conflicts == 0)
        win_game();
}
static void place_digit(int d)
{
    int idx = cursor_y * board_size + cursor_x;
    if (given[idx]) {
        set_msg("PISTA FIXA");
        sfx_bad();
        return;
    }
    if (d > board_size) {
        set_msg("DIGITO FORA DA GRADE");
        sfx_bad();
        return;
    }
    board[idx] = (unsigned char)d;
    if (d)
        moves++;
    scopy(msg, "");
    draw_cell(cursor_x, cursor_y);
    draw_hud();
    if (d && cell_conflict(cursor_x, cursor_y))
        sfx_bad();
    else
        sfx_ok();
    after_place();
}
static void cycle_digit(void)
{
    int idx = cursor_y * board_size + cursor_x;
    place_digit((board[idx] + 1) % (board_size + 1));
}
static void check_board(void)
{
    char buf[40];
    count_board();
    draw_board();
    if (last_empty == 0 && last_conflicts == 0) {
        win_game();
        return;
    }
    errors++;
    if (last_conflicts)
        num_buf(buf, "CONFLITOS ", last_conflicts, "");
    else
        num_buf(buf, "FALTAM ", last_empty, " CASAS");
    set_msg(buf);
    sfx_bad();
}
static void give_hint(void)
{
    int idx = cursor_y * board_size + cursor_x;
    if (given[idx] || board[idx] == solution[idx]) {
        set_msg("ESSA CASA JA ESTA CERTA");
        sfx_bad();
        return;
    }
    board[idx] = solution[idx];
    given[idx] = 2;
    hints_used++;
    moves++;
    scopy(msg, "DICA USADA");
    draw_cell(cursor_x, cursor_y);
    draw_hud();
    sfx_enc();
    after_place();
}
static void move_cursor(int dx, int dy)
{
    int ox = cursor_x, oy = cursor_y;
    cursor_x += dx;
    cursor_y += dy;
    if (cursor_x < 0) cursor_x = board_size - 1;
    if (cursor_x >= board_size) cursor_x = 0;
    if (cursor_y < 0) cursor_y = board_size - 1;
    if (cursor_y >= board_size) cursor_y = 0;
    draw_cell(ox, oy);
    draw_cell(cursor_x, cursor_y);
}
static void start_play(void)
{
    game_state = 2;
    show_cursor = 1;
    draw_play();
}
static void new_puzzle(void)
{
    puzzle_no++;
    generate();
    start_play();
}
static void to_title(void)
{
    puzzle_no++;
    generate();
    game_state = 0;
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
    board_size = 9;
    difficulty = 1;
    cursor_x = 0;
    cursor_y = 0;
    entry_mode = 0;
    paused = 0;
    show_cursor = 1;
    moves = 0;
    errors = 0;
    hints_used = 0;
    wins = 0;
    puzzle_no = 1;
    frame_no = 0;
    last_empty = 0;
    last_conflicts = 0;
    fire_prev = 0;
    prev_input = 0;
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
    generate();
    draw_title();
    for (;;) {
        int input, fire_held, fire_edge, dir_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev)
            fire_edge = 1;
        fire_prev = fire_held;
        dir_edge = input & ~prev_input;
        prev_input = input;
        if (!paused)
            frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'S') {
                board_size = board_size == 9 ? 6 : 9;
                puzzle_no++;
                generate();
                draw_title();
                sfx_ok();
            } else if (ev_char == 'D') {
                difficulty = (difficulty + 1) % 3;
                puzzle_no++;
                generate();
                draw_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_play();
                fire_prev = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_play();
                fire_prev = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X') {
                to_title();
            } else if (ev_char == '\\') {
                paused = paused ? 0 : 1;
                if (paused)
                    set_msg("PAUSA");
                else
                    set_msg("");
            } else if (!paused) {
                if (entry_mode) {
                    if (ev_char >= '0' && ev_char <= '9')
                        place_digit(ev_char - '0');
                    else if (ev_char == '[' || ev_char == 'M') {
                        entry_mode = 0;
                        scopy(msg, "");
                        draw_cell(cursor_x, cursor_y);
                        draw_hud();
                    }
                } else if (ev_char == '['
                           && !control_joystick_mode) {
                    entry_mode = 1;
                    scopy(msg, "DIGITE 0 APAGA");
                    draw_cell(cursor_x, cursor_y);
                    draw_hud();
                } else if (ev_char == 'C'
                           && !control_joystick_mode) {
                    check_board();
                } else if (ev_char == 'H'
                           && !control_joystick_mode) {
                    give_hint();
                } else if (ev_char == 'N'
                           && !control_joystick_mode) {
                    new_puzzle();
                } else if ((control_joystick_mode && fire_edge)
                           || (!control_joystick_mode
                               && ev_char == 'M')) {
                    cycle_digit();
                } else if (dir_edge) {
                    if (control_joystick_mode
                        || !(ev_char >= '0' && ev_char <= '9')) {
                        if (dir_edge & MOVE_LEFT)
                            move_cursor(-1, 0);
                        else if (dir_edge & MOVE_RIGHT)
                            move_cursor(1, 0);
                        else if (dir_edge & MOVE_UP)
                            move_cursor(0, -1);
                        else if (dir_edge & MOVE_DOWN)
                            move_cursor(0, 1);
                    }
                }
            }
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && ev_char == 'M')) {
                new_puzzle();
                fire_prev = 1;
            }
        }
        frame_wait();
    }
    return 0;
}
