/*
 * CIVILIZATION ZX81 -> CCE MC-1000
 * -------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Civilization, versao de 1K do Civilization da
 * MicroProse, programa para digitar (type-in) do
 * TS 1000/ZX81 publicado na ZXir QLive Alive!
 * v7 n2 (verao de 1997, p. 15), tambem catalogada
 * como entrada ZX81 de 4K. A descricao publica e
 * curta (so o titulo e o tamanho); o nucleo
 * reproduzido e o do jogo de estrategia por turnos
 * conhecido: um colono funda a primeira cidade, a
 * cidade cresce com comida, produz colonos e
 * guerreiros, a ciencia faz avancar as eras e e
 * preciso expandir-se e defender-se de barbaros e
 * da cidade rival. Recriacao original, escrita do
 * zero em C (z88dk, +mc1000), a partir dessa
 * descricao. Nenhuma ROM foi baixada e nenhum
 * codigo, texto, desenho ou som de edicao alguma
 * foi copiado. Mapa 16x12, economia de comida/
 * producao/ciencia/ouro, sete eras, barbaro que
 * marcha sobre as cidades, capital rival
 * capturavel, vitoria por era espacial ou captura
 * e habilidade 1 a 5 sao adaptacoes declaradas
 * desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 59 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (so a casa
 * que muda e redesenhada, mais o HUD quando muda),
 * quem comeca escolhe teclado/joystick (Q e baixo do
 * joystick 1). Tres versoes: CG6 colorida (128x192,
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48,
 * $80=$60; A/S global, sem misturar texto com blocos,
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS abaixo de $4000 (16 KB). Sem soma de
 * comparacoes booleanas.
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
#define C_BG     4
#define C_TXT    1
#define C_STAR   1
#define C_DRONE   3
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   1
#define C_SHIP2    3
#define C_GOLD   1
#define C_GROUND  0
#define C_FLAME 3
#define C_EYE    4
#define C_PANEL  4
#define C_PTXT   1
#define C_DARK  4
#define C_LAND   0
#define C_DETAIL 1
#define C_HILL   1
#define C_WATER  2
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_STAR   0
#define C_DRONE   0
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   0
#define C_SHIP2    0
#define C_GOLD   0
#define C_GROUND  0
#define C_FLAME 0
#define C_EYE    1
#define C_PANEL  0
#define C_PTXT   1
#define C_DARK  1
#define C_LAND   1
#define C_DETAIL 0
#define C_HILL   1
#define C_WATER  0
#define BG_BYTE  0xFF
#else
#define C_BG     2
#define C_TXT    1
#define C_STAR   1
#define C_DRONE   3
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   1
#define C_SHIP2    3
#define C_GOLD   1
#define C_GROUND  0
#define C_FLAME 3
#define C_EYE    2
#define C_PANEL  3
#define C_PTXT   1
#define C_DARK  2
#define C_LAND   0
#define C_DETAIL 1
#define C_HILL   1
#define C_WATER  2
#define BG_BYTE  0xAA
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

#ifndef SG6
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
 * Y5 (0xDF): M=02   Y4 (0xEF): espaco=08.
 * Matriz completa p/ teclas de evento: linha r pelo
 * latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco) /
 * 01234567 / 89:;,-./ */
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
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0xDF) & 0x02) {         /* M = atira */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = atira */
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

static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* zumbi no poco */
    {128,5,96,5,64,5,48,12},            /* onda limpa */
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


/* ---------------- o jogo ----------------------------------------
 * CIVILIZATION (1K, ZX81/TS1000): estrategia por turnos.
 * O colono anda pelo mapa e funda a cidade (fogo/M); a
 * cidade colhe comida do terreno, cresce, produz
 * guerreiros e colonos e gera ciencia e ouro; a ciencia
 * avanca as eras (Pedra..Espacial). Barbaros marcham
 * sobre as cidades e ha uma capital rival capturavel.
 * Vence quem alcanca a era espacial ou captura a
 * capital rival; perde quem fica sem cidade e sem
 * colono. Cada unidade anda uma casa por turno; ao
 * agir, passa a vez a proxima; sem unidades por agir o
 * turno fecha sozinho (E fecha na mao; sem unidades,
 * fogo tambem fecha). B alterna a producao entre
 * guerreiro e colono. Adaptacoes declaradas no cabecalho. */
#define MW 16
#define MH 12
#define MAXU 8
#define MAXC 6

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int turn_no, cities, pop_total, science, era, gold;
int units_active, active_unit, prod_kind; /* 0 guerreiro 1 colono */
int founded, captured, battles_won, won;
int barb_x, barb_y, barb_on, rival_on, rival_hp, rival_pop;
int paused, frame_no;
int unit_x[MAXU], unit_y[MAXU], unit_type[MAXU];
int unit_on[MAXU], unit_moved[MAXU], unit_hp[MAXU];
int city_x[MAXC], city_y[MAXC], city_pop[MAXC], city_on[MAXC];
static int city_food[MAXC], city_prod[MAXC];
static int prev_input, anim, hud_dirty, msg_timer;
static int seed_counter;
static unsigned int rng_state;
static char msg[32];

static const char terrain[MH][MW + 1] = {
    "~~~~~~~~~~~~~~~~",
    "~....ff...hh...~",
    "~..ff....f...h.~",
    "~....hh......f.~",
    "~.f......ff....~",
    "~....f....hh.f.~",
    "~......ff......~",
    "~.hh......f..f.~",
    "~....ff........~",
    "~..f....hh..f..~",
    "~......ff......~",
    "~~~~~~~~~~~~~~~~"
};
static const char *era_names[7] = {
    "PEDRA", "BRONZE", "FERRO", "CLASSICA",
    "MEDIEVAL", "INDUSTRIAL", "ESPACIAL"
};
static const int era_need[6] = {8, 20, 40, 70, 110, 160};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static int iabs(int v) { return v < 0 ? -v : v; }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void add_score(int n)
{
    if (n > 0) {
        score += (unsigned int)n;
        if (score > 65000U) score = 65000U;
    }
    mirror_score();
    hud_dirty = 1;
}
static int sfx_timer;
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}
static void set_msg(const char *s)
{
    scopy(msg, s);
    msg_timer = 240;
    hud_dirty = 1;
}

#ifndef SG6
#define fast_text(x,y,s,c) draw_text_xy(x,y,s,c,1)
#endif

/* texto em coordenadas logicas 128x192 (SG6: blocos) */
static void text_at(int x, int y, const char *s, unsigned char c)
{
#ifdef SG6
    mini_text(x >> 1, y >> 2, s, c);
#else
    fast_text(x, y, s, c);
#endif
}

static char terr_at(int tx, int ty)
{
    if (tx < 0 || ty < 0 || tx >= MW || ty >= MH)
        return '~';
    return terrain[ty][tx];
}
static int city_at(int tx, int ty)
{
    int i;
    for (i = 0; i < MAXC; i++)
        if (city_on[i] && city_x[i] == tx && city_y[i] == ty)
            return i;
    return -1;
}
static int unit_at(int tx, int ty)
{
    int i;
    for (i = 0; i < MAXU; i++)
        if (unit_on[i] && unit_x[i] == tx && unit_y[i] == ty)
            return i;
    return -1;
}
static void recount(void)
{
    int i;
    cities = 0;
    pop_total = 0;
    units_active = 0;
    for (i = 0; i < MAXC; i++)
        if (city_on[i]) {
            cities++;
            pop_total += city_pop[i];
        }
    for (i = 0; i < MAXU; i++)
        if (unit_on[i])
            units_active++;
}

/* ---------------- desenho incremental por casa ------------------ */
static void draw_tile(int tx, int ty)
{
    int x = tx * 8, y = 24 + ty * 12, ci, ui;
    char t = terr_at(tx, ty);
    char buf[4];
    if (t == '~') {
        rect(x, y, 8, 12, C_WATER);
#ifndef SG6
        rect(x + 1, y + 3, 4, 1, C_PTXT);
        rect(x + 3, y + 8, 4, 1, C_PTXT);
#endif
    } else if (t == 'f') {
        rect(x, y, 8, 12, C_LAND);
#ifndef SG6
        rect(x + 1, y + 2, 3, 4, C_DETAIL);
#endif
#ifndef SG6
        rect(x + 4, y + 5, 3, 4, C_DETAIL);
#endif
#ifndef SG6
        rect(x + 2, y + 6, 1, 3, C_DRONE);
#endif
    } else if (t == 'h') {
        rect(x, y, 8, 12, C_HILL);
        rect(x + 2, y + 5, 4, 3, C_DRONE);
        rect(x + 1, y + 8, 6, 3, C_DRONE);
    } else {
        rect(x, y, 8, 12, C_LAND);
#ifndef SG6
        rect(x + 2, y + 4, 2, 2, C_DETAIL);
#endif
    }
    if (rival_on && tx == 13 && ty == 3) {
        rect(x, y + 4, 8, 8, C_BG == 4 ? 2 : C_PANEL);
        rect(x + 1, y + 1, 2, 4, C_DRONE);
        rect(x + 5, y + 2, 2, 3, C_GOLD);
        num_to_str(buf, rival_pop);
        text_at(x + 2, y + 6, buf, C_PTXT);
    }
    ci = city_at(tx, ty);
    if (ci >= 0) {
        rect(x, y + 4, 8, 8, C_DRONE);
        rect(x + 1, y + 1, 2, 4, C_GOLD);
        rect(x + 5, y + 2, 2, 3, C_GOLD);
        num_to_str(buf, city_pop[ci]);
        text_at(x + 2, y + 6, buf, C_PTXT);
    }
    if (barb_on && barb_x == tx && barb_y == ty) {
        rect(x + 2, y + 1, 4, 4, C_DRONE);
        rect(x + 3, y + 2, 2, 2, C_DRONE);
        rect(x + 1, y + 5, 6, 6, C_DRONE);
        rect(x + 6, y + 3, 2, 6, C_GOLD);
    }
    ui = unit_at(tx, ty);
    if (ui >= 0) {
        if (unit_type[ui] == 0) {          /* colono */
            rect(x + 3, y + 1, 2, 3, C_GOLD);
            rect(x + 2, y + 4, 4, 5, C_GOLD);
            rect(x + 5, y + 0, 3, 2, C_DRONE);
            rect(x + 5, y + 0, 1, 6, C_DARK);
        } else {                            /* guerreiro */
            rect(x + 3, y + 1, 2, 3, C_GOLD);
            rect(x + 2, y + 4, 4, 5, C_DRONE);
            rect(x + 6, y + 2, 2, 7, C_GOLD);
            rect(x + 0, y + 5, 2, 4, C_GOLD);
        }
        if (ui == active_unit && (anim & 8) == 0) {
            rect(x, y, 8, 1, C_TXT);
            rect(x, y + 11, 8, 1, C_TXT);
            rect(x, y, 1, 12, C_TXT);
            rect(x + 7, y, 1, 12, C_TXT);
        }
    }
}

static void draw_hud(void)
{
    char buf[40];
    char num[10];
    rect(0, 0, 128, 24, C_PANEL);
    rect(0, 168, 128, 24, C_PANEL);
#ifdef SG6
    num_buf(buf, "P", (int)score, " T");
    num_to_str(num, turn_no); scat(buf, num);
    scat(buf, " E"); num_to_str(num, era); scat(buf, num);
    mini_text(0, 0, buf, C_PTXT);
    num_buf(buf, "POP", pop_total, " O");
    num_to_str(num, gold); scat(buf, num);
    scat(buf, " C"); num_to_str(num, cities); scat(buf, num);
    mini_text(0, 3, buf, C_PTXT);
    if (msg_timer > 0)
        mini_text(0, 42, msg, C_PTXT);
    else
        mini_text(0, 42, prod_kind ? "PROD COLONO B"
                                   : "PROD GUERR B", C_PTXT);
#else
    num_buf(buf, "P ", (int)score, " T ");
    num_to_str(num, turn_no); scat(buf, num);
    scat(buf, " "); scat(buf, era_names[era]);
    fast_text(2, 3, buf, C_PTXT);
    num_buf(buf, "CID ", cities, " POP ");
    num_to_str(num, pop_total); scat(buf, num);
    scat(buf, " O "); num_to_str(num, gold); scat(buf, num);
    scat(buf, " C "); num_to_str(num, science); scat(buf, num);
    fast_text(2, 13, buf, C_PTXT);
    if (msg_timer > 0) {
        fast_text(2, 174, msg, C_PTXT);
    } else {
        scopy(buf, prod_kind ? "PRODUZ COLONO B"
                             : "PRODUZ GUERREIRO B");
        fast_text(2, 174, buf, C_PTXT);
    }
#endif
    hud_dirty = 0;
}

static void draw_field(void)
{
    int tx, ty;
    clear_screen();
    for (ty = 0; ty < MH; ty++)
        for (tx = 0; tx < MW; tx++)
            draw_tile(tx, ty);
    draw_hud();
}

static void draw_title_scene(void)
{
#ifdef SG6
    rect(0, 148, 128, 4, C_GROUND);
#else
    int tx;
    for (tx = 0; tx < MW; tx++) {
        draw_tile(tx, 10);
        draw_tile(tx, 11);
    }
#endif
    rect(52, 128, 24, 24, C_DRONE);
    rect(56, 118, 4, 12, C_GOLD);
    rect(68, 122, 4, 8, C_GOLD);
}

static void draw_title(void)
{
    char buf[40];
    char buf2[20];
    clear_screen();
#ifdef SG6
    mini_centered(1, "CIVILIZATION");
#else
    big_title("CIVILIZATION");
#endif
    txt3(40, 9, "FUNDE E CRESCE", "FUNDE CIDADES");
    txt3(52, 13, "AVANCE AS ERAS", "AVANCE ERAS");
    txt3(64, 17, "CAPTURE A CAPITAL", "CAPTURE RIVAL");
    num_buf(buf, "HABILIDADE ", start_skill, " - D MUDA");
    num_buf(buf2, "HAB ", start_skill, " D MUDA");
    txt3(76, 21, buf, buf2);
    txt3(88, 25, "M COMECA NO TECLADO", "M TECLADO");
#ifndef SG6
    txt2(98, 28, "FOGO COMECA NO JOYSTICK");
    txt2(108, 32, "H AJUDA");
#endif
    draw_title_scene();
#ifdef SG6
    mini_centered(38, "PREPARADO POR");
    mini_centered(42, "MARCELO C SILVA");
    sg_plot_el(62, 44, C_TXT);
#elif defined(MONO)
    rect(0, 192 - 38, 128, 38, C_BG);
    draw_text_xy(38, 160, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 170, "MARCELO COELHO SILVA", 0, 1);
    rect(103, 174, 2, 2, 0);
#else
    rect(0, 192 - 38, 128, 38, 3);
    txt2(160, 40, "PREPARADO POR");
    txt3(170, 44, "MARCELO COELHO SILVA", "MARCELO C SILVA");
    rect(103, 174, 2, 2, C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt3(40, 8, "5 8 7 6 MOVEM", "5 8 7 6 MOVEM");
    txt3(56, 12, "M FUNDA/ESPERA", "FOGO FUNDA");
    txt3(72, 16, "E FECHA O TURNO", "E FECHA TURNO");
    txt3(88, 20, "B ALTERA A PRODUCAO", "B PRODUCAO");
    txt3(104, 24, "CRESCE C COMIDA", "CRESCE COMIDA");
    txt3(120, 28, "CIENCIA AVANCA A ERA", "CIENCIA ERA");
    txt3(136, 32, "BARBARO ATACA", "BARBARO ATACA");
    txt3(156, 38, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

static void end_game(const char *why, int victory)
{
    char buf[40];
    char num[10];
    won = victory;
    game_state = 3;
    clear_screen();
    draw_line(0, victory ? "VITORIA" : "FIM DE JOGO", C_TXT);
    txt2(44, 10, why);
    num_buf(buf, "P ", (int)score, " T ");
    num_to_str(num, turn_no); scat(buf, num);
    txt2(64, 16, buf);
    num_buf(buf, "CID ", cities, " POP ");
    num_to_str(num, pop_total); scat(buf, num);
    scat(buf, " "); scat(buf, era_names[era]);
    txt2(80, 21, buf);
    txt3(104, 27, "M OU FOGO JOGA DE NOVO", "M JOGA DE NOVO");
    txt3(120, 32, "X VOLTA AO TITULO", "X TITULO");
    if (victory)
        sfx_fanfare();
    else
        sfx_doom();
}

static void to_title(void)
{
    game_state = 0;
    paused = 0;
    draw_title();
}

static int spawn_unit(int type, int tx, int ty)
{
    int i;
    static const int dx[8] = {0,1,-1,0,0,1,-1,1};
    static const int dy[8] = {0,0,0,1,-1,1,1,-1};
    int k, nx, ny;
    for (k = 0; k < 8; k++) {
        nx = tx + dx[k];
        ny = ty + dy[k];
        if (terr_at(nx, ny) == '~')
            continue;
        if (unit_at(nx, ny) >= 0)
            continue;
        if (barb_on && barb_x == nx && barb_y == ny)
            continue;
        if (rival_on && nx == 13 && ny == 3)
            continue;
        for (i = 0; i < MAXU; i++)
            if (!unit_on[i]) {
                unit_on[i] = 1;
                unit_type[i] = type;
                unit_x[i] = nx;
                unit_y[i] = ny;
                unit_moved[i] = 1;
                unit_hp[i] = 3;
                recount();
                draw_tile(nx, ny);
                return i;
            }
        return -1;
    }
    return -1;
}

static void select_active(void)
{
    int i;
    active_unit = -1;
    for (i = 0; i < MAXU; i++)
        if (unit_on[i] && !unit_moved[i]) {
            active_unit = i;
            break;
        }
}

static void check_end(void)
{
    int i, has_settler = 0;
    recount();
    if (game_state != 2)
        return;
    if (era >= 6) {
        add_score(500 * skill);
        end_game("ERA ESPACIAL", 1);
        return;
    }
    if (!rival_on && captured > 0) {
        add_score(500 * skill);
        end_game("CAPITAL CAPTURADA", 1);
        return;
    }
    for (i = 0; i < MAXU; i++)
        if (unit_on[i] && unit_type[i] == 0)
            has_settler = 1;
    if (cities == 0 && !has_settler)
        end_game("EXTINCAO", 0);
}

/* fecha o turno: economia, ciencia, barbaro, rival */
static void end_turn(void)
{
    int i, cost, old_bx, old_by;
    if (game_state != 2)
        return;
    turn_no++;
    recount();
    science += pop_total;
    gold += cities + pop_total / 2;
    while (era < 6 && science >= era_need[era]) {
        era++;
        add_score(200 * skill);
        set_msg("NOVA ERA");
        sfx_enc();
    }
    for (i = 0; i < MAXC; i++) {
        char t;
        if (!city_on[i])
            continue;
        t = terr_at(city_x[i], city_y[i]);
        city_food[i] += (t == '.' ? 3 : 2) + city_pop[i];
        if (city_food[i] >= 6 + city_pop[i] * 4) {
            city_food[i] = 0;
            city_pop[i]++;
            add_score(25 * skill);
            set_msg("CIDADE CRESCEU");
        }
        city_prod[i] += 1 + city_pop[i]
            + (t == '.' ? 0 : 1);
        cost = prod_kind ? 10 : 6;
        if (city_prod[i] >= cost) {
            int cx = city_x[i];
            int cy = city_y[i];
            int kind = prod_kind ? 0 : 1; /* tipo: 0 colono 1 guerreiro */
            int u = spawn_unit(kind, cx, cy);
            if (u >= 0) {
                city_prod[i] = 0;
                set_msg(prod_kind ? "NOVO COLONO"
                                  : "NOVO GUERREIRO");
                prod_kind = prod_kind ? 0 : 1;
                sfx_ok();
            }
        }
        draw_tile(city_x[i], city_y[i]);
    }
    /* barbaro marcha sobre a cidade mais proxima */
    if (barb_on) {
        int tx = 2, ty = 6, best = 99, d;
        old_bx = barb_x;
        old_by = barb_y;
        for (i = 0; i < MAXC; i++)
            if (city_on[i]) {
                d = iabs(city_x[i] - barb_x)
                    + iabs(city_y[i] - barb_y);
                if (d < best) {
                    best = d;
                    tx = city_x[i];
                    ty = city_y[i];
                }
            }
        if (cities == 0)
            for (i = 0; i < MAXU; i++)
                if (unit_on[i] && unit_type[i] == 0) {
                    tx = unit_x[i];
                    ty = unit_y[i];
                }
        if (barb_x < tx) barb_x++;
        else if (barb_x > tx) barb_x--;
        else if (barb_y < ty) barb_y++;
        else if (barb_y > ty) barb_y--;
        draw_tile(old_bx, old_by);
        i = city_at(barb_x, barb_y);
        if (i >= 0) {
            city_pop[i]--;
            barb_on = 0;
            set_msg("BARBARO ATACOU");
            sfx_bad();
            if (city_pop[i] <= 0) {
                city_on[i] = 0;
                set_msg("CIDADE DESTRUIDA");
            }
            draw_tile(barb_x, barb_y);
        } else {
            int ui = unit_at(barb_x, barb_y);
            if (ui >= 0) {
                unit_on[ui] = 0;
                set_msg("UNIDADE MORTA");
                sfx_bad();
            }
            draw_tile(barb_x, barb_y);
        }
    } else if (turn_no % (10 - skill) == 0 && cities > 0) {
        barb_x = 14;
        barb_y = 9;
        barb_on = 1;
        set_msg("BARBAROS!");
        draw_tile(barb_x, barb_y);
    }
    if (rival_on && turn_no % 5 == 0 && rival_pop < 9) {
        rival_pop++;
        draw_tile(13, 3);
    }
    for (i = 0; i < MAXU; i++) {
        unit_moved[i] = 0;
        if (unit_on[i] && city_at(unit_x[i], unit_y[i]) >= 0
            && unit_hp[i] < 3)
            unit_hp[i]++;
    }
    select_active();
    recount();
    hud_dirty = 1;
    check_end();
    if (game_state == 2 && hud_dirty)
        draw_hud();
}

/* depois de agir: proxima unidade ou fecha o turno */
static void after_action(void)
{
    select_active();
    recount();
    hud_dirty = 1;
    check_end();
    if (game_state != 2)
        return;
    if (active_unit < 0)
        end_turn();
    else if (hud_dirty)
        draw_hud();
}

static void found_city(int ui)
{
    int i;
    for (i = 0; i < MAXC; i++)
        if (!city_on[i])
            break;
    if (i >= MAXC) {
        set_msg("SEM ESPACO");
        return;
    }
    city_on[i] = 1;
    city_x[i] = unit_x[ui];
    city_y[i] = unit_y[ui];
    city_pop[i] = 1;
    city_food[i] = 0;
    city_prod[i] = 0;
    unit_on[ui] = 0;
    founded++;
    add_score(100 * skill);
    set_msg("CIDADE FUNDADA");
    sfx_fanfare();
    draw_tile(city_x[i], city_y[i]);
    recount();
    after_action();
}

static void try_move(int dx, int dy)
{
    int ui = active_unit, nx, ny;
    if (ui < 0)
        return;
    nx = unit_x[ui] + dx;
    ny = unit_y[ui] + dy;
    if (terr_at(nx, ny) == '~') {
        set_msg("AGUA IMPEDE");
        blip(250);
        draw_hud();
        return;
    }
    if (unit_at(nx, ny) >= 0) {
        set_msg("OCUPADA");
        draw_hud();
        return;
    }
    if (barb_on && barb_x == nx && barb_y == ny) {
        if (unit_type[ui] == 0) {
            set_msg("COLONO NAO LUTA");
            draw_hud();
            return;
        }
        barb_on = 0;
        battles_won++;
        add_score(50 * skill);
        unit_hp[ui]--;
        set_msg("BARBARO MORTO");
        sfx_enc();
        draw_tile(nx, ny);
        if (unit_hp[ui] <= 0) {
            unit_on[ui] = 0;
            draw_tile(unit_x[ui], unit_y[ui]);
            after_action();
            return;
        }
    }
    if (rival_on && nx == 13 && ny == 3) {
        if (unit_type[ui] == 0) {
            set_msg("COLONO NAO LUTA");
            draw_hud();
            return;
        }
        rival_hp--;
        unit_hp[ui]--;
        battles_won++;
        add_score(50 * skill);
        if (rival_hp <= 0) {
            rival_on = 0;
            captured++;
            set_msg("CAPITAL CAPTURADA");
            sfx_fanfare();
            /* a capital vira cidade do jogador */
            {
                int i;
                for (i = 0; i < MAXC; i++)
                    if (!city_on[i])
                        break;
                if (i < MAXC) {
                    city_on[i] = 1;
                    city_x[i] = 13;
                    city_y[i] = 3;
                    city_pop[i] = rival_pop;
                    city_food[i] = 0;
                    city_prod[i] = 0;
                }
            }
            draw_tile(13, 3);
            recount();
            after_action();
            return;
        }
        set_msg("CAPITAL RESISTE");
        sfx_bad();
        draw_tile(13, 3);
        if (unit_hp[ui] <= 0) {
            unit_on[ui] = 0;
            draw_tile(unit_x[ui], unit_y[ui]);
        } else {
            unit_moved[ui] = 1;
        }
        after_action();
        return;
    }
    {
        int ox = unit_x[ui], oy = unit_y[ui];
        unit_x[ui] = nx;
        unit_y[ui] = ny;
        unit_moved[ui] = 1;
        blip(160);
        draw_tile(ox, oy);
        draw_tile(nx, ny);
    }
    after_action();
}

static void do_action(void)
{
    int ui = active_unit;
    if (ui < 0) {           /* sem unidades: fogo fecha o turno */
        end_turn();
        return;
    }
    if (unit_type[ui] == 0) {
        if (city_at(unit_x[ui], unit_y[ui]) >= 0) {
            set_msg("JA HA CIDADE");
            draw_hud();
            return;
        }
        found_city(ui);
    } else {
        unit_moved[ui] = 1;
        set_msg("DE GUARDA");
        draw_tile(unit_x[ui], unit_y[ui]);
        after_action();
    }
}

static void start_game(void)
{
    int i;
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    score = 0;
    mirror_score();
    skill = start_skill;
    turn_no = 1;
    science = 0;
    era = 0;
    gold = 10;
    prod_kind = 0;
    founded = 0;
    captured = 0;
    battles_won = 0;
    won = 0;
    barb_x = 12;
    barb_y = 8;
    barb_on = 1;
    rival_on = 1;
    rival_hp = 2;
    rival_pop = 2;
    paused = 0;
    anim = 0;
    prev_input = 0;
    for (i = 0; i < MAXU; i++) {
        unit_on[i] = 0;
        unit_moved[i] = 0;
        unit_hp[i] = 3;
    }
    for (i = 0; i < MAXC; i++) {
        city_on[i] = 0;
        city_pop[i] = 0;
        city_food[i] = 0;
        city_prod[i] = 0;
    }
    unit_on[0] = 1;
    unit_type[0] = 0;
    unit_x[0] = 2;
    unit_y[0] = 6;
    active_unit = 0;
    recount();
    set_msg("FUNDE A CIDADE");
    game_state = 2;
    draw_field();
}

static void update_game(int input, int fire_edge)
{
    int pressed = input & ~prev_input;
    prev_input = input;
    anim++;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            hud_dirty = 1;
    }
    if ((anim & 15) == 0 && active_unit >= 0
        && unit_on[active_unit])
        draw_tile(unit_x[active_unit], unit_y[active_unit]);
    if (pressed & MOVE_LEFT) try_move(-1, 0);
    else if (pressed & MOVE_RIGHT) try_move(1, 0);
    else if (pressed & MOVE_UP) try_move(0, -1);
    else if (pressed & MOVE_DOWN) try_move(0, 1);
    else if (fire_edge) do_action();
    if (game_state == 2 && hud_dirty)
        draw_hud();
}

static void gaming_mode_init(void);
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
    skill = 1;
    start_skill = 1;
    turn_no = 1;
    cities = 0;
    pop_total = 0;
    science = 0;
    era = 0;
    gold = 10;
    units_active = 0;
    active_unit = -1;
    prod_kind = 0;
    founded = 0;
    captured = 0;
    battles_won = 0;
    won = 0;
    barb_x = 12;
    barb_y = 8;
    barb_on = 0;
    rival_on = 0;
    rival_hp = 2;
    rival_pop = 2;
    paused = 0;
    frame_no = 0;
    anim = 0;
    prev_input = 0;
    hud_dirty = 0;
    msg_timer = 0;
    sfx_timer = 0;
    seed_counter = 0;
    rng_state = 0xACE1U;
    for (i = 0; i < MAXU; i++) {
        unit_on[i] = 0;
        unit_moved[i] = 0;
        unit_hp[i] = 3;
        unit_x[i] = 0;
        unit_y[i] = 0;
        unit_type[i] = 0;
    }
    for (i = 0; i < MAXC; i++) {
        city_on[i] = 0;
        city_pop[i] = 0;
        city_x[i] = 0;
        city_y[i] = 0;
    }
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
        static int fire_prev_g;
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
                start_skill++;
                if (start_skill > 5)
                    start_skill = 1;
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
                if (paused)
                    txt2(60, 14, "PAUSA");
                else
                    draw_field();
            } else if (!paused
                       && ev_char == 'E'
                       && !control_joystick_mode) {
                end_turn();
            } else if (!paused
                       && ev_char == 'B'
                       && !control_joystick_mode) {
                prod_kind = prod_kind ? 0 : 1;
                set_msg(prod_kind ? "PRODUZ COLONO"
                                  : "PRODUZ GUERREIRO");
                draw_hud();
            } else if (!paused) {
                update_game(input, fire_edge);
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
