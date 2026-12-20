/*
 * QIX ZX81 -> CCE MC-1000 (confirmado, sem troca)
 * -----------------------------------------------
 * Confirmou-se edicao ZX81 de Qix em descricao publica:
 * Q1K (DrBeep/zx81coder), "Play QIX in just 1K. The
 * classic arcade game now in 1K on the ZX81" (itch.io).
 * Nao ha edicao comercial classica conhecida; o Q1K e a
 * edicao ZX81 confirmada. As regras recriadas vem das
 * descricoes publicas do classico: marcador na borda de
 * um retangulo vazio desenha linhas (Stix) para fechar
 * e reivindicar territorio ate a meta de 75% da area;
 * a entidade Qix vagueia pelo espaco livre e tocar nela
 * (ou ela tocar na linha inacabada) custa uma vida;
 * Sparx percorrem a borda e tambem matam; desenho lento
 * vale mais pontos que o rapido; parar no meio do
 * desenho acende um fusivel que corre pela linha.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000). Nenhuma ROM foi baixada e nenhum codigo,
 * texto, desenho ou som de edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 40 do conjunto ZX 81 - MC 1000. Modo de jogo
 * do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da ROM
 * nao encadeada, tick proprio de 368 Hz), matriz do
 * teclado direto pelo AY-3-8910 com reg7 reescrito a
 * cada varredura, desenho incremental (so marcador,
 * Qix, Sparx e celulas alteradas sao redesenhados),
 * quem comeca escolhe teclado/joystick (Q e baixo do
 * joystick 1). Tres versoes: CG6 colorida (128x192,
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48,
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

/* ---------------- o programa ------------------------------------
 * Qix: grade 30x40 celulas de 4x4. Borda reivindicada;
 * marcador anda pelo territorio e entra no vazio
 * desenhando (lento sem fogo, rapido com fogo segurado).
 * Ao alcancar territorio, flood-fill a partir do Qix:
 * vazio nao alcancado vira territorio. Meta 75%.
 * Qix ricocheteia no vazio; tocar na linha ou no
 * marcador desenhando mata. Sparx correm pela borda
 * externa. Parar desenhando acende o fusivel.
 * Implementacao original. */
#if defined(SG6)
#define C_CLAIM0 2
#define C_CLAIM1 0
#define C_SLOW   1
#define C_TRAIL  3
#define C_BORDER 1
#define C_MARK   1
#define C_QIX    3
#define C_SPARK  3
#elif defined(MONO)
#define C_CLAIM0 0
#define C_CLAIM1 0
#define C_SLOW   0
#define C_TRAIL  0
#define C_BORDER 0
#define C_MARK   0
#define C_QIX    0
#define C_SPARK  0
#else
#define C_CLAIM0 0
#define C_CLAIM1 3
#define C_SLOW   1
#define C_TRAIL  3
#define C_BORDER 1
#define C_MARK   1
#define C_QIX    3
#define C_SPARK  3
#endif

#define GW 30
#define GH 40
#define FX 4
#define FY 24
#define CELL 4
#define INTERIOR ((GW - 2) * (GH - 2))
#define TARGET_PCT 75
/* celulas: 0 vazio 1 reivindicado rapido 2 linha
 * 3 visitado (flood) 4 reivindicado lento 5 borda */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int lives, level, start_level, paused, frame_no;
int player_cx, player_cy, drawing, draw_slow, trail_len;
int claimed_pct, claimed_cells, claims_done;
int qix_x, qix_y;              /* dezesseis avos de celula */
int fuse_on, fuse_idx;
int qix_vx, qix_vy, qix_timer, move_cool, idle_frames;
int spark_pos[3], spark_count, spark_cool;
static int fire_prev_g, sfx_timer, extra_life_at;
static unsigned char grid[GW * GH];
static unsigned int work[INTERIOR]; /* linha (indices) e fila
                                       do flood-fill, reusada */
static int fh, ft, fe, fx, fy, fidx; /* flood: globais, sem
                                        custo de pilha */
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
    if ((int)score >= extra_life_at && extra_life_at > 0) {
        lives++;
        extra_life_at += 10000;
        scopy(msg, "VIDA EXTRA");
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
        return 5;
    return grid[cy * GW + cx];
}
static int is_territory(int v)
{
    if (v == 1 || v == 4 || v == 5)
        return 1;
    return 0;
}

/* ---------------- desenho --------------------------------------- */
static void draw_cell(int cx, int cy)
{
    int x = FX + cx * CELL;
    int y = FY + cy * CELL;
    int v = cell_at(cx, cy);
    if (v == 0) {
        rect(x, y, CELL, CELL, C_BG);
    } else if (v == 5) {
        rect(x, y, CELL, CELL, C_BORDER);
    } else if (v == 2) {
        rect(x, y, CELL, CELL, C_TRAIL);
    } else if (v == 4) {
        rect(x, y, CELL, CELL, C_SLOW);
    } else {
        rect(x, y, CELL, CELL,
             ((cx + cy) & 1) ? C_CLAIM0 : C_CLAIM1);
    }
}
static void draw_marker(int erase)
{
    int x = FX + player_cx * CELL;
    int y = FY + player_cy * CELL;
    if (erase) {
        draw_cell(player_cx, player_cy);
        return;
    }
    rect(x, y, CELL, CELL, C_MARK);
#ifndef SG6
    rect(x + 1, y + 1, 2, 2, C_BG);
#endif
}
static void qix_cells(int *cx, int *cy)
{
    *cx = qix_x >> 4;
    *cy = qix_y >> 4;
}
static void draw_qix(int erase)
{
    int px = FX + (qix_x >> 2) - 4;
    int py = FY + (qix_y >> 2) - 4;
    int cx, cy;
    if (erase) {
        for (cy = (py - FY) / CELL; cy <= (py + 7 - FY) / CELL; cy++)
            for (cx = (px - FX) / CELL; cx <= (px + 7 - FX) / CELL; cx++)
                if (cx >= 0 && cy >= 0 && cx < GW && cy < GH)
                    draw_cell(cx, cy);
        return;
    }
    /* faisca em X, girando com o quadro */
    rect(px + 3, py, 2, 8, C_QIX);
    rect(px, py + 3, 8, 2, C_QIX);
    if (frame_no & 2) {
        rect(px + 1, py + 1, 2, 2, C_MARK);
        rect(px + 5, py + 5, 2, 2, C_MARK);
    } else {
        rect(px + 5, py + 1, 2, 2, C_MARK);
        rect(px + 1, py + 5, 2, 2, C_MARK);
    }
}
static void spark_xy(int pos, int *cx, int *cy)
{
    int per = 2 * (GW + GH) - 4;
    pos %= per;
    if (pos < 0)
        pos += per;
    if (pos < GW) {
        *cx = pos; *cy = 0;
    } else if (pos < GW + GH - 1) {
        *cx = GW - 1; *cy = pos - GW + 1;
    } else if (pos < 2 * GW + GH - 2) {
        *cx = 2 * GW + GH - 3 - pos; *cy = GH - 1;
    } else {
        *cx = 0; *cy = per - pos;
    }
}
static void draw_sparks(int erase)
{
    int i, cx, cy;
    for (i = 0; i < spark_count; i++) {
        spark_xy(spark_pos[i], &cx, &cy);
        if (erase) {
            draw_cell(cx, cy);
        } else {
            rect(FX + cx * CELL, FY + cy * CELL, CELL, CELL,
                 C_SPARK);
#ifndef SG6
            rect(FX + cx * CELL + 1, FY + cy * CELL + 1, 2, 2,
                 C_BG);
#endif
        }
    }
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
    num_to_str(num, claimed_pct);
    mini_text(40, 0, num, C_TXT);
    mini_text(52, 0, "V", C_TXT);
    num_to_str(num, lives);
    mini_text(56, 0, num, C_TXT);
#else
    rect(0, 0, 128, 18, C_BG);
    scopy(buf, "PTS ");
    score_to_str(num);
    scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "AREA ");
    num_to_str(num, claimed_pct);
    scat(buf, num);
    scat(buf, "/75");
    draw_text_xy(64, 2, buf, C_TXT, 1);
    scopy(buf, "FASE ");
    num_to_str(num, level);
    scat(buf, num);
    draw_text_xy(2, 10, buf, C_TXT, 1);
    scopy(buf, "VID ");
    num_to_str(num, lives);
    scat(buf, num);
    draw_text_xy(96, 10, buf, C_TXT, 1);
    if (msg[0])
        draw_text_xy(48, 10, msg, C_TXT, 1);
#endif
}
static void draw_title(void)
{
    char buf[24];
    clear_screen();
    big_title("QIX");
    /* campo de demonstracao: retangulo, cantos fechados,
     * Qix no meio, marcador na borda de baixo */
    rect(14, 28, 100, 3, C_BORDER);
    rect(14, 89, 100, 3, C_BORDER);
    rect(14, 28, 3, 64, C_BORDER);
    rect(111, 28, 3, 64, C_BORDER);
    rect(17, 64, 28, 25, C_SLOW);
    rect(83, 31, 28, 25, C_CLAIM1);
    rect(45, 64, 3, 25, C_TRAIL);
    rect(45, 64, 20, 3, C_TRAIL);
    qix_x = 15 << 4;
    qix_y = 10 << 4;
    draw_qix(0);
    rect(62, 88, 5, 5, C_MARK);
    txt3(100, 25, "FECHE 75 DA AREA", "FECHE 75");
    txt3(112, 29, "DESENHE SEM O QIX TOCAR", "FUJA DO QIX");
    num_buf(buf, "FASE ", start_level, " D MUDA");
    txt2(124, 33, buf);
    txt2(136, 37, "H AJUDA");
    txt3(148, 41, "M OU ESPACO TECLADO", "M TECLADO");
    txt2(160, 45, "FOGO JOYSTICK");
}
static void draw_help(void)
{
    clear_screen();
    big_title("AJUDA");
    txt2(28, 8, "DESENHE E FECHE");
    txt2(40, 12, "META 75 DA AREA");
    txt3(52, 16, "SEM FOGO LENTO VALE 2X", "LENTO VALE 2X");
    txt3(64, 20, "COM FOGO RAPIDO", "FOGO RAPIDO");
    txt2(76, 24, "QIX TOCAR MATA");
    txt2(88, 28, "SPARX NA BORDA MATA");
    txt3(100, 32, "PARAR ACENDE FUSIVEL", "FUSIVEL");
    txt3(116, 36, "O P 7 6 OU 5 8 MOVE", "O P 7 6 MOVE");
    txt3(128, 40, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

/* ---------------- fases e reivindicacao ------------------------- */
static void reset_actors(void)
{
    int i;
    drawing = 0;
    trail_len = 0;
    fuse_on = 0;
    idle_frames = 0;
    move_cool = 0;
    player_cx = GW / 2;
    player_cy = GH - 1;
    qix_x = (GW / 2) << 4;
    qix_y = (GH / 2) << 4;
    qix_vx = 3 + level;
    if (qix_vx > 7) qix_vx = 7;
    qix_vy = 2 + (level & 3);
    qix_timer = 50;
    spark_count = 1 + level / 2;
    if (spark_count > 3) spark_count = 3;
    for (i = 0; i < 3; i++)
        spark_pos[i] = i * 47;
    spark_cool = 0;
}
static void setup_level(void)
{
    int cx, cy;
    for (cy = 0; cy < GH; cy++)
        for (cx = 0; cx < GW; cx++) {
            unsigned char v = 0;
            if (cx == 0 || cy == 0 || cx == GW - 1 || cy == GH - 1)
                v = 5;
            grid[cy * GW + cx] = v;
        }
    claimed_cells = 0;
    claimed_pct = 0;
    reset_actors();
    clear_screen();
    /* interior vazio ja e o fundo da tela limpa: so a
     * borda precisa ser desenhada (redesenhar as 1260
     * celulas travava a abertura da fase por segundos) */
    for (cx = 0; cx < GW; cx++) {
        draw_cell(cx, 0);
        draw_cell(cx, GH - 1);
    }
    for (cy = 1; cy < GH - 1; cy++) {
        draw_cell(0, cy);
        draw_cell(GW - 1, cy);
    }
    draw_sparks(0);
    draw_qix(0);
    draw_marker(0);
    draw_hud();
}
static void next_level(void)
{
    int bonus = (claimed_pct - TARGET_PCT) * 100;
    if (bonus > 0)
        add_score(bonus);
    level++;
    if (level > 99)
        level = 99;
    scopy(msg, "AREA FECHADA");
    setup_level();
    sfx_fanfare();
}
/* fecha a linha: flood a partir do Qix pelo vazio;
 * vazio nao visitado + linha viram territorio */
static void close_claim(void)
{
    /* fila empacotada (y<<5)|x e vizinhos por deslocamento:
     * divisao/modulo por celula travava o fechamento por
     * segundos no sccz80 */
    int tail = 0, cx, cy, gained = 0;
    int qcx, qcy;
    unsigned char *p;
    qix_cells(&qcx, &qcy);
    if (cell_at(qcx, qcy) == 0) {
        grid[qcy * GW + qcx] = 3;
        work[tail++] = (unsigned int)((qcy << 5) | qcx);
    }
    fh = 0;
    ft = tail;
    while (fh < ft) {
        fe = (int)work[fh++];
        fx = fe & 31;
        fy = fe >> 5;
        fidx = fy * GW + fx;
        if (fx < GW - 2 && grid[fidx + 1] == 0) {
            grid[fidx + 1] = 3;
            work[ft++] = (unsigned int)((fy << 5) | (fx + 1));
        }
        if (fx > 1 && grid[fidx - 1] == 0) {
            grid[fidx - 1] = 3;
            work[ft++] = (unsigned int)((fy << 5) | (fx - 1));
        }
        if (fy < GH - 2 && grid[fidx + GW] == 0) {
            grid[fidx + GW] = 3;
            work[ft++] = (unsigned int)(((fy + 1) << 5) | fx);
        }
        if (fy > 1 && grid[fidx - GW] == 0) {
            grid[fidx - GW] = 3;
            work[ft++] = (unsigned int)(((fy - 1) << 5) | fx);
        }
    }
    p = grid;
    for (cy = 0; cy < GH; cy++)
        for (cx = 0; cx < GW; cx++, p++) {
            if (*p == 3) {
                *p = 0;
            } else if (*p == 0 || *p == 2) {
                if (cx > 0 && cy > 0 && cx < GW - 1
                    && cy < GH - 1) {
                    *p = (unsigned char)(draw_slow ? 4 : 1);
                    gained++;
                    draw_cell(cx, cy);
                }
            }
        }
    drawing = 0;
    trail_len = 0;
    fuse_on = 0;
    claims_done++;
    claimed_cells += gained;
    claimed_pct = claimed_cells * 100 / INTERIOR;
    add_score(gained * (draw_slow ? 20 : 10));
    blip(160);
    draw_marker(0);
    draw_qix(0);
    draw_hud();
    if (claimed_pct >= TARGET_PCT)
        next_level();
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
static void lose_life(void)
{
    int i;
    /* apaga a linha inacabada */
    for (i = 0; i < trail_len; i++) {
        int cx = (int)work[i] & 31;
        int cy = (int)work[i] >> 5;
        if (grid[cy * GW + cx] == 2) {
            grid[cy * GW + cx] = 0;
            draw_cell(cx, cy);
        }
    }
    lives--;
    draw_hud();
    sfx_doom();
    if (lives <= 0) {
        game_over();
        return;
    }
    draw_qix(1);
    draw_sparks(1);
    draw_marker(1);
    reset_actors();
    draw_sparks(0);
    draw_qix(0);
    draw_marker(0);
    scopy(msg, "");
    draw_hud();
}

/* ---------------- logica ---------------------------------------- */
static void try_move(int dx, int dy, int fire_held)
{
    int nx = player_cx + dx;
    int ny = player_cy + dy;
    int v;
    if (nx < 0 || ny < 0 || nx >= GW || ny >= GH)
        return;
    v = cell_at(nx, ny);
    if (v == 2)
        return;                 /* nao cruza a propria linha */
    draw_marker(1);
    if (!drawing && v == 0) {
        drawing = 1;
        draw_slow = fire_held ? 0 : 1;
        trail_len = 0;
        fuse_on = 0;
        idle_frames = 0;
    }
    player_cx = nx;
    player_cy = ny;
    idle_frames = 0;
    if (drawing && v == 0) {
        grid[ny * GW + nx] = 2;
        if (trail_len < INTERIOR)
            work[trail_len++] = (unsigned int)((ny << 5) | nx);
        draw_cell(nx, ny);
        if (!fire_held)
            draw_slow = 1;
        blip(draw_slow ? 420 : 300);
    }
    draw_marker(0);
    if (drawing) {
        if (is_territory(v))
            close_claim();
    }
}
static void step_qix(void)
{
    int nx, ny, v, cx, cy;
    draw_qix(1);
    /* eixo X */
    nx = qix_x + qix_vx;
    cx = nx >> 4;
    cy = qix_y >> 4;
    v = cell_at(cx, cy);
    if (v == 2) {
        lose_life();
        return;
    }
    if (is_territory(v)) {
        qix_vx = -qix_vx;
    } else {
        qix_x = nx;
    }
    /* eixo Y */
    ny = qix_y + qix_vy;
    cx = qix_x >> 4;
    cy = ny >> 4;
    v = cell_at(cx, cy);
    if (v == 2) {
        lose_life();
        return;
    }
    if (is_territory(v)) {
        qix_vy = -qix_vy;
    } else {
        qix_y = ny;
    }
    if (--qix_timer <= 0) {
        int sp = 2 + level;
        if (sp > 7) sp = 7;
        qix_timer = 40 + (int)(rnd() & 31);
        qix_vx = (int)(rnd() % (unsigned int)(2 * sp + 1)) - sp;
        qix_vy = (int)(rnd() % (unsigned int)(2 * sp + 1)) - sp;
        if (qix_vx == 0) qix_vx = 2;
        if (qix_vy == 0) qix_vy = -2;
    }
    /* tocar no marcador desenhando mata */
    qix_cells(&cx, &cy);
    if (drawing) {
        if (cx == player_cx) {
            if (cy == player_cy) {
                lose_life();
                return;
            }
        }
    }
    draw_qix(0);
}
static void step_sparks(void)
{
    int i, cx, cy, period;
    period = 6 - level / 2;
    if (period < 2) period = 2;
    if (++spark_cool < period)
        return;
    spark_cool = 0;
    draw_sparks(1);
    for (i = 0; i < spark_count; i++) {
        spark_pos[i]++;
        spark_xy(spark_pos[i], &cx, &cy);
        if (!drawing) {
            if (cx == player_cx) {
                if (cy == player_cy) {
                    draw_sparks(0);
                    lose_life();
                    return;
                }
            }
        }
    }
    draw_sparks(0);
}
static void step_fuse(void)
{
    int idx;
    if (!drawing) {
        fuse_on = 0;
        return;
    }
    idle_frames++;
    if (!fuse_on && idle_frames > 90 && trail_len > 0) {
        fuse_on = 1;
        fuse_idx = 0;
        scopy(msg, "FUSIVEL");
        draw_hud();
    }
    if (fuse_on && (frame_no & 3) == 0) {
        if (fuse_idx >= trail_len) {
            lose_life();
            return;
        }
        idx = (int)work[fuse_idx++];
        rect(FX + (idx & 31) * CELL, FY + (idx >> 5) * CELL,
             CELL, CELL, C_MARK);
        blip(500);
    }
}
static void update_play(int input, int fire_held)
{
    int dx = 0, dy = 0, period;
    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    else if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    if (move_cool > 0)
        move_cool--;
    if ((dx || dy) && move_cool == 0) {
        period = 2;
        if (drawing && draw_slow && !fire_held)
            period = 4;
        move_cool = period;
        try_move(dx, dy, fire_held);
        if (game_state != 2)
            return;
    }
    step_qix();
    if (game_state != 2)
        return;
    step_sparks();
    if (game_state != 2)
        return;
    step_fuse();
}
static void start_game(void)
{
    score = 0;
    lives = 3;
    level = start_level;
    claims_done = 0;
    extra_life_at = 10000;
    paused = 0;
    scopy(msg, "");
    rng_state ^= (unsigned int)(ticks + frame_no * 37 + 1);
    (void)rnd();
    mirror_score();
    game_state = 2;
    setup_level();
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
    lives = 3;
    level = 1;
    start_level = 1;
    paused = 0;
    frame_no = 0;
    player_cx = GW / 2;
    player_cy = GH - 1;
    drawing = 0;
    draw_slow = 1;
    trail_len = 0;
    claimed_pct = 0;
    claimed_cells = 0;
    claims_done = 0;
    qix_x = (GW / 2) << 4;
    qix_y = (GH / 2) << 4;
    qix_vx = 3;
    qix_vy = 2;
    qix_timer = 50;
    fuse_on = 0;
    fuse_idx = 0;
    move_cool = 0;
    idle_frames = 0;
    spark_count = 1;
    spark_pos[0] = 0;
    spark_pos[1] = 47;
    spark_pos[2] = 94;
    spark_cool = 0;
    fire_prev_g = 0;
    sfx_timer = 0;
    extra_life_at = 10000;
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
        (void)fire_edge;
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
