/*
 * TETRIS ZX81 -> CCE MC-1000 (troca declarada)
 * --------------------------------------------
 * O titulo pedido para esta sequencia era 2048, mas nao
 * se confirmou edicao ZX81 dele em descricoes publicas:
 * as buscas so acharam 2048 para ZX Spectrum/ATM e
 * Spectrum Next (o "2048" ligado ao ZX81 e o clone
 * Timex TC2048, outra maquina). Por isso entrou outro
 * classico com edicao ZX81 confirmada: Tetris, presente
 * no ZX81 em edicoes como Tetris1k (2002, Russell Marks,
 * ZX81 16K, catalogado na Sinclair Library/ZXDB), ZX81
 * Tetris e 81-tris. Regras publicas do genero: pecas de
 * quatro blocos (tetrominoes) caem num poco de 10x20;
 * mover, girar e acelerar a queda para completar linhas
 * horizontais, que somem e pontuam; o jogo acaba quando
 * a pilha alcanca o topo. Recriacao original, escrita
 * do zero em C (z88dk, +mc1000), a partir dessas
 * descricoes. Nenhuma ROM foi baixada e nenhum codigo,
 * texto, desenho ou som de edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 38 do conjunto ZX 81 - MC 1000. Modo de jogo
 * do MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (apaga e redesenha so
 * a peca que cai e as linhas que mudam), quem comeca
 * escolhe teclado/joystick (Q e baixo do joystick 1).
 * Tres versoes: CG6 colorida (128x192, CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO, $80=$9E)
 * e blocos SG6 (-DSG6, 64x48, $80=$60; A/S global, sem
 * misturar texto com blocos, placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS abaixo de $4000 (16 KB).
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

/* ---------------- geracao --------------------------------------- */


/* ---------------- o programa ------------------------------------
 * Tetris: tetrominoes caem num poco de 10x20. Mover,
 * girar, queda suave e queda dura; linha completa some
 * e pontua (100/300/500/800 x nivel); nivel sobe a cada
 * 10 linhas e acelera a queda; fim quando a pilha chega
 * ao topo e a peca nova nao nasce. Saco de 7 pecas
 * (cada tetromino uma vez por saco, embaralhado).
 * Implementacao original. */
#if defined(SG6)
#define C_PIECE0 0
#define C_PIECE1 1
#define C_PIECE2 3
#define C_FRAME  1
#elif defined(MONO)
#define C_PIECE0 0
#define C_PIECE1 0
#define C_PIECE2 0
#define C_FRAME  0
#else
#define C_PIECE0 0
#define C_PIECE1 1
#define C_PIECE2 3
#define C_FRAME  1
#endif

#define BX 6
#define BY 24

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int lines, level, start_level, paused, frame_no;
int piece_type, piece_x, piece_y, piece_rot, next_type;
int pieces_locked, last_clear, lock_timer, grav_count;
unsigned char board[200];   /* 0 vazio, 1..7 = tipo+1 */
static unsigned char bag[7];
static int bag_idx, das_dir, das_timer, fire_prev, prev_input;
static unsigned int rng_state;
static char msg[20];

/* mascaras 4x4 por peca/rotacao, bit (y*4+x); ordem
 * I O T S Z J L, desenho proprio a partir das formas
 * classicas dos tetrominoes */
static const unsigned int piece_mask[7][4] = {
    {0x00F0,0x4444,0x0F00,0x2222},   /* I */
    {0x0066,0x0066,0x0066,0x0066},   /* O */
    {0x0072,0x0262,0x0270,0x0232},   /* T */
    {0x0036,0x0462,0x0360,0x0231},   /* S */
    {0x0063,0x0264,0x0630,0x0132},   /* Z */
    {0x0071,0x0226,0x0470,0x0322},   /* J */
    {0x0074,0x0622,0x0170,0x0223}    /* L */
};
static const unsigned char piece_color[7] = {
    C_PIECE0, C_PIECE1, C_PIECE2, C_PIECE0,
    C_PIECE2, C_PIECE1, C_PIECE0
};
static const int clear_points[5] = {0, 100, 300, 500, 800};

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

/* bloco de 8x8 logicos (SG6: 4x2 elementos) */
static void draw_block_px(int x, int y, int val)
{
    unsigned char c;
    int t;
    if (val == 0) {
#ifdef SG6
        rect_el(x >> 1, y >> 2, 4, 2, C_BG);
#else
        rect(x, y, 8, 8, C_BG);
#endif
        return;
    }
    t = val - 1;
    c = piece_color[t];
#ifdef SG6
    rect_el(x >> 1, y >> 2, 3, 2, c);
    sg_plot_el((x >> 1) + 1 + (t & 1), (y >> 2) + ((t >> 1) & 1),
               C_BG);
#else
    rect(x, y, 8, 8, C_BG);
    rect(x + 1, y + 1, 6, 6, c);
    rect(x + 2 + (t & 1) * 2, y + 2 + ((t >> 1) & 1) * 2,
         2, 2, C_BG);
#endif
}
static void draw_cell(int cx, int cy)
{
    draw_block_px(BX + cx * 8, BY + cy * 8, board[cy * 10 + cx]);
}
static void draw_piece_cells(int erase)
{
    unsigned int m = piece_mask[piece_type][piece_rot];
    int i, cx, cy;
    for (i = 0; i < 16; i++) {
        if (m & (1U << i)) {
            cx = piece_x + (i & 3);
            cy = piece_y + (i >> 2);
            if (cy >= 0 && cy < 20 && cx >= 0 && cx < 10)
                draw_block_px(BX + cx * 8, BY + cy * 8,
                              erase ? 0 : piece_type + 1);
        }
    }
}
static void draw_mini_piece(int type, int x, int y)
{
    unsigned int m = piece_mask[type][0];
    int i;
    for (i = 0; i < 16; i++)
        if (m & (1U << i))
            draw_block_px(x + (i & 3) * 8, y + (i >> 2) * 8,
                          type + 1);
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
    rect_el(0, 0, 64, 5, C_BG);
    mini_text(0, 1, "PTS", C_TXT);
    score_to_str(num);
    mini_text(16, 1, num, C_TXT);
    if (msg[0])
        mini_text(40, 1, msg, C_TXT);
    rect_el(46, 6, 18, 40, C_BG);
    mini_text(46, 6, "PROX", C_TXT);
    draw_mini_piece(next_type, 94, 44);
    mini_text(46, 22, "LIN", C_TXT);
    num_to_str(num, lines);
    mini_text(46, 26, num, C_TXT);
    mini_text(46, 32, "NIV", C_TXT);
    num_to_str(num, level);
    mini_text(46, 36, num, C_TXT);
#else
    rect(0, 0, 128, 20, C_BG);
    scopy(buf, "PTS ");
    score_to_str(num);
    scat(buf, num);
    draw_text_xy(4, 4, buf, C_TXT, 1);
    if (msg[0])
        draw_text_xy(84, 4, msg, C_TXT, 1);
    rect(92, 24, 36, 164, C_BG);
    draw_text_xy(94, 26, "PROX", C_TXT, 1);
    draw_mini_piece(next_type, 94, 36);
    scopy(buf, "LIN ");
    num_to_str(num, lines);
    scat(buf, num);
    draw_text_xy(94, 84, buf, C_TXT, 1);
    scopy(buf, "NIV ");
    num_to_str(num, level);
    scat(buf, num);
    draw_text_xy(94, 96, buf, C_TXT, 1);
    draw_text_xy(94, 116, "I GIRA", C_TXT, 1);
    draw_text_xy(94, 126, "Q DESCE", C_TXT, 1);
    draw_text_xy(94, 136, "M CAI", C_TXT, 1);
#endif
}
static void draw_frame(void)
{
#ifdef SG6
    rect_el(1, 5, 44, 1, C_FRAME);
    rect_el(1, 46, 44, 1, C_FRAME);
    rect_el(1, 5, 2, 42, C_FRAME);
    rect_el(43, 5, 2, 42, C_FRAME);
#else
    rect(BX - 2, BY - 2, 84, 2, C_FRAME);
    rect(BX - 2, BY + 160, 84, 2, C_FRAME);
    rect(BX - 2, BY - 2, 2, 164, C_FRAME);
    rect(BX + 80, BY - 2, 2, 164, C_FRAME);
#endif
}
static void draw_board_all(void)
{
    int cx, cy;
    for (cy = 0; cy < 20; cy++)
        for (cx = 0; cx < 10; cx++)
            draw_cell(cx, cy);
}

static void draw_title(void)
{
    char buf[24];
    clear_screen();
    big_title("TETRIS");
    draw_mini_piece(0, 8, 32);
    draw_mini_piece(2, 48, 32);
    draw_mini_piece(5, 88, 32);
    draw_mini_piece(1, 28, 56);
    draw_mini_piece(3, 68, 56);
    txt2(84, 24, "COMPLETE LINHAS");
    txt3(94, 28, "SEM DEIXAR ENCHER", "NAO ENCHA");
    num_buf(buf, "NIVEL ", start_level, " D MUDA");
    txt2(110, 32, buf);
    txt2(126, 36, "H AJUDA");
    txt3(142, 40, "M OU ESPACO TECLADO", "M TECLADO");
    txt2(154, 44, "FOGO JOYSTICK");
}
static void draw_help(void)
{
    clear_screen();
    big_title("AJUDA");
    txt2(28, 8, "PECAS DE 4 BLOCOS");
    txt2(40, 12, "CAEM NO POCO 10X20");
    txt2(56, 16, "LINHA CHEIA SOME");
    txt2(68, 20, "1 100 2 300");
    txt3(80, 24, "3 500 4 800 X NIVEL", "4 800 X NIVEL");
    txt2(96, 28, "O P OU 5 8 MOVE");
    txt2(108, 32, "I OU 7 GIRA");
    txt2(120, 36, "Q OU 6 DESCE");
    txt3(132, 40, "M ESPACO CAI DURO", "M CAI DURO");
    txt3(148, 44, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

/* ---------------- logica ---------------------------------------- */
static int collides(int type, int rot, int px, int py)
{
    unsigned int m = piece_mask[type][rot];
    int i, cx, cy;
    for (i = 0; i < 16; i++) {
        if (m & (1U << i)) {
            cx = px + (i & 3);
            cy = py + (i >> 2);
            if (cx < 0 || cx >= 10 || cy >= 20)
                return 1;
            if (cy >= 0 && board[cy * 10 + cx])
                return 1;
        }
    }
    return 0;
}
static void refill_bag(void)
{
    int i, j, t;
    for (i = 0; i < 7; i++)
        bag[i] = (unsigned char)i;
    for (i = 6; i > 0; i--) {
        j = (int)(rnd() % (unsigned int)(i + 1));
        t = bag[i];
        bag[i] = bag[j];
        bag[j] = (unsigned char)t;
    }
    bag_idx = 0;
}
static int bag_next(void)
{
    int t;
    if (bag_idx >= 7)
        refill_bag();
    t = bag[bag_idx];
    bag_idx++;
    return t;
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
    rect(14, 70, 100, 52, C_BG);
    rect(14, 70, 100, 2, C_FRAME);
    rect(14, 120, 100, 2, C_FRAME);
    draw_small_centered(78, "FIM DE JOGO");
    draw_small_centered(94, "M OU FOGO DE NOVO");
    draw_small_centered(106, "X TITULO");
#endif
}
static void spawn(void)
{
    piece_type = next_type;
    next_type = bag_next();
    piece_rot = 0;
    piece_x = 3;
    piece_y = 0;
    lock_timer = 0;
    grav_count = 0;
    draw_hud();
    if (collides(piece_type, piece_rot, piece_x, piece_y)) {
        draw_piece_cells(0);
        game_over();
        return;
    }
    draw_piece_cells(0);
}
static void lock_piece(void)
{
    unsigned int m = piece_mask[piece_type][piece_rot];
    int i, cx, cy, row, col, full, cleared, old_level;
    for (i = 0; i < 16; i++) {
        if (m & (1U << i)) {
            cx = piece_x + (i & 3);
            cy = piece_y + (i >> 2);
            if (cy >= 0 && cy < 20 && cx >= 0 && cx < 10)
                board[cy * 10 + cx] =
                    (unsigned char)(piece_type + 1);
        }
    }
    pieces_locked++;
    cleared = 0;
    row = 19;
    while (row >= 0) {
        full = 1;
        for (col = 0; col < 10; col++)
            if (!board[row * 10 + col])
                full = 0;
        if (full) {
            cleared++;
            for (cy = row; cy > 0; cy--)
                for (col = 0; col < 10; col++)
                    board[cy * 10 + col] =
                        board[(cy - 1) * 10 + col];
            for (col = 0; col < 10; col++)
                board[col] = 0;
        } else {
            row--;
        }
    }
    last_clear = cleared;
    if (cleared > 0) {
        add_score(clear_points[cleared] * level);
        old_level = level;
        lines += cleared;
        level = start_level + lines / 10;
        if (level > 15)
            level = 15;
        draw_board_all();
        if (level > old_level)
            sfx_fanfare();
        else if (cleared == 4)
            sfx_enc();
        else
            sfx_ok();
    } else {
        sfx_bad();
    }
    spawn();
}
static int try_shift(int dx)
{
    if (collides(piece_type, piece_rot, piece_x + dx, piece_y))
        return 0;
    draw_piece_cells(1);
    piece_x += dx;
    draw_piece_cells(0);
    lock_timer = 0;
    return 1;
}
static void try_rotate(void)
{
    static const int kick[5] = {0, -1, 1, -2, 2};
    int nr = (piece_rot + 1) & 3;
    int i;
    for (i = 0; i < 5; i++) {
        if (!collides(piece_type, nr, piece_x + kick[i],
                      piece_y)) {
            draw_piece_cells(1);
            piece_x += kick[i];
            piece_rot = nr;
            draw_piece_cells(0);
            lock_timer = 0;
            sfx_ok();
            return;
        }
    }
}
static void hard_drop(void)
{
    int dist = 0;
    draw_piece_cells(1);
    while (!collides(piece_type, piece_rot, piece_x,
                     piece_y + 1)) {
        piece_y++;
        dist++;
    }
    draw_piece_cells(0);
    add_score(dist * 2);
    lock_piece();
}
static void update_play(int input, int dir_edge, int fire_edge)
{
    int interval;
    if (fire_edge) {
        hard_drop();
        return;
    }
    if (dir_edge & MOVE_UP)
        try_rotate();
    if (dir_edge & MOVE_LEFT) {
        try_shift(-1);
        das_dir = -1;
        das_timer = 0;
    } else if (dir_edge & MOVE_RIGHT) {
        try_shift(1);
        das_dir = 1;
        das_timer = 0;
    } else if (das_dir < 0 && (input & MOVE_LEFT)) {
        das_timer++;
        if (das_timer > 8 && (das_timer % 3) == 0)
            try_shift(-1);
    } else if (das_dir > 0 && (input & MOVE_RIGHT)) {
        das_timer++;
        if (das_timer > 8 && (das_timer % 3) == 0)
            try_shift(1);
    } else {
        das_dir = 0;
        das_timer = 0;
    }
    if (collides(piece_type, piece_rot, piece_x, piece_y + 1)) {
        lock_timer++;
        if (lock_timer >= 20)
            lock_piece();
        return;
    }
    lock_timer = 0;
    interval = 26 - level * 2;
    if (interval < 4)
        interval = 4;
    if (input & MOVE_DOWN)
        interval = 2;
    grav_count++;
    if (grav_count >= interval) {
        grav_count = 0;
        draw_piece_cells(1);
        piece_y++;
        draw_piece_cells(0);
        if (input & MOVE_DOWN)
            add_score(1);
    }
}
static void start_game(void)
{
    int i;
    for (i = 0; i < 200; i++)
        board[i] = 0;
    score = 0;
    lines = 0;
    level = start_level;
    pieces_locked = 0;
    last_clear = 0;
    paused = 0;
    das_dir = 0;
    das_timer = 0;
    scopy(msg, "");
    rng_state ^= (unsigned int)(ticks + frame_no * 37 + 1);
    mirror_score();
    refill_bag();
    next_type = bag_next();
    game_state = 2;
    clear_screen();
    draw_frame();
    draw_board_all();
    spawn();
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
    lines = 0;
    level = 1;
    start_level = 1;
    paused = 0;
    frame_no = 0;
    piece_type = 0;
    piece_x = 3;
    piece_y = 0;
    piece_rot = 0;
    next_type = 2;
    pieces_locked = 0;
    last_clear = 0;
    lock_timer = 0;
    grav_count = 0;
    bag_idx = 7;
    das_dir = 0;
    das_timer = 0;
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
            } else if (ev_char == 'D') {
                start_level++;
                if (start_level > 9)
                    start_level = 1;
                level = start_level;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_game();
                fire_prev = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_game();
                fire_prev = 1;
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
                update_play(input, dir_edge, fire_edge);
            }
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'))) {
                start_game();
                fire_prev = 1;
            }
        }
        frame_wait();
    }
    return 0;
}

