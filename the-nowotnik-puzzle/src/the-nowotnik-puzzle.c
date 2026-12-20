/*
 * THE NOWOTNIK PUZZLE ZX81 -> CCE MC-1000
 * --------------------------------------
 * TROCA DECLARADA: o titulo pedido foi
 * Cyberpunk 2077, mas nao se confirmou edicao
 * ZX81 nas descricoes publicas consultadas:
 * Cyberpunk 2077 e o RPG da CD Projekt Red
 * (2020, PS4/Windows/Xbox e sucessores), sem
 * edicao ZX81. Escolheu-se outro titulo ZX81
 * confirmado e ainda nao convertido: THE
 * NOWOTNIK PUZZLE (Phipps Associates, ZX81
 * 16K, 1982; resenhas em ZX Computing e
 * Personal Computer News): quatro grandes
 * quadrados coloridos sao embaralhados por
 * oito movimentos que deslizam uma metade do
 * tabuleiro na horizontal ou na vertical, com
 * a peca que sai por um lado reaparecendo no
 * oposto; as teclas 1 a 8 fazem os movimentos
 * e o objetivo e recompor os quatro quadrados
 * no arranjo original, em quatro niveis de
 * dificuldade (do tabuleiro 4x4 de 16 pecas
 * ao 24x24 de 576). Recriacao original,
 * escrita do zero em C (z88dk, +mc1000), a
 * partir dessas descricoes publicas. Nenhuma
 * ROM foi baixada e nenhum codigo, texto,
 * desenho ou som de edicao alguma foi copiado.
 * Adaptacoes declaradas no corpo da fonte e
 * no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 68 do conjunto ZX 81 - MC 1000. Modo
 * de jogo do MC-1000 (-subtype=gaming, TLOAD,
 * pagina de variaveis reinicializada, placar
 * espelhado, IRQ da ROM nao encadeada, tick
 * proprio de 368 Hz), matriz do teclado direto
 * pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so a metade
 * movida e o HUD sao redesenhados), quem
 * comeca escolhe teclado/joystick (Q e baixo
 * do joystick 1). Tres versoes: CG6 colorida
 * (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E, os
 * quatro quadrados viram quatro padroes) e
 * blocos SG6 (-DSG6, 64x48, $80=$60; A/S
 * global, sem misturar texto com blocos,
 * placar em letras de bloco; EMU1000 nao
 * renderiza SG6). BSS abaixo de $4000 (16 KB).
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
#define C_BG     4
#define C_TXT    1
#define C_STAR   1
#define C_PANEL  4
#define C_PTXT   1
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_STAR   0
#define C_PANEL  0
#define C_PTXT   1
#define BG_BYTE  0xFF
#else
#define C_BG     2
#define C_TXT    1
#define C_STAR   1
#define C_PANEL  3
#define C_PTXT   1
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

static const unsigned char font[45][5] = {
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,4,2,1,1}, {2,7,6,3,7},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/\\$";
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
static const unsigned char mini[39][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6},
    {2,7,2},{0,7,0},{4,2,4}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = 0;
        if (*s >= 'A' && *s <= 'Z') g = mini[*s - 'A'];
        if (*s >= '0' && *s <= '9') g = mini[26 + *s - '0'];
        if (*s == '+') g = mini[36];
        if (*s == '-') g = mini[37];
        if (*s == '>') g = mini[38];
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
 * THE NOWOTNIK PUZZLE (Phipps Associates, ZX81
 * 16K, 1982). Descricoes publicas (ZX Computing
 * fev/1984; Personal Computer News mai/1983;
 * Sinclair Library): puzzle de blocos
 * deslizantes, "um Rubik 2D"; comeco e fim sao
 * quatro grandes quadrados; o computador
 * embaralha com uma selecao aleatoria dos oito
 * movimentos possiveis e o jogador usa os
 * mesmos oito movimentos (teclas 1 a 8, com
 * numeros e setas na tela) para recompor os
 * quatro quadrados no arranjo original; cada
 * movimento desliza uma metade do tabuleiro ao
 * longo do seu lado maior, e a peca que cai
 * fora da borda reaparece no lado oposto;
 * quatro niveis de dificuldade, do mais simples
 * (cada quadrado dividido em 4, 16 pecas) ao
 * mais dificil (cada quadrado dividido em 144,
 * 576 pecas). Recriacao original.
 * Adaptacoes declaradas: tamanhos intermediarios
 * dos niveis (8x8 e 16x16 entre 4x4 e 24x24),
 * quantidade de movimentos do embaralhamento,
 * atribuicao exata das teclas 1-8 as metades e
 * sentidos, desfazer (U), reembaralhar (R),
 * cronometro, placar e controles de joystick
 * sao desta conversao. Sem soma de comparacoes
 * booleanas. */
int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int moves, sel_move, won_flag, grid_n, solved_flag;
int shuffle_moves;
unsigned char board[576];       /* 24x24 maximo, cor 0..3 */
static unsigned char hist_move[256];
static int hist_len;
static int seed_counter, hud_dirty, sfx_timer;
static int prev_input;
static unsigned int rng_state;
static unsigned int start_ticks;
static int shown_secs;
static const int level_n[5] = {0, 4, 8, 16, 24};
static const int level_shuffle[5] = {0, 6, 10, 16, 24};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}
static int elapsed_secs(void)
{
    return (int)((ticks - start_ticks) / 368U);
}
static void sync_score(void)
{
    int v = skill * 1000 - moves * 10 - elapsed_secs();
    if (v < 0) v = 0;
    score = (unsigned int)v;
    mirror_score();
}

/* ---------------- tabuleiro ------------------------------------ */
static int cell_at(int x, int y)
{
    return board[y * grid_n + x];
}
static int is_solved(void)
{
    int x, y, half = grid_n / 2;
    for (y = 0; y < grid_n; y++)
        for (x = 0; x < grid_n; x++) {
            int want = (y >= half ? 2 : 0) + (x >= half ? 1 : 0);
            if (cell_at(x, y) != want)
                return 0;
        }
    return 1;
}
/* movimentos 1..8:
 * 1 metade esquerda sobe    2 metade direita sobe
 * 3 metade esquerda desce   4 metade direita desce
 * 5 metade de cima p/ esq   6 metade de baixo p/ esq
 * 7 metade de cima p/ dir   8 metade de baixo p/ dir
 * inversos: 1<->3 2<->4 5<->7 6<->8 */
static int inverse_move(int mv)
{
    static const unsigned char inv[9] =
        {0, 3, 4, 1, 2, 7, 8, 5, 6};
    return inv[mv];
}
static void apply_move(int mv)
{
    int half = grid_n / 2;
    int x, y;
    unsigned char tmp[24];
    if (mv <= 4) {                      /* coluna de metades */
        int x0 = (mv == 2 || mv == 4) ? half : 0;
        int up = (mv == 1 || mv == 2);
        for (x = x0; x < x0 + half; x++) {
            for (y = 0; y < grid_n; y++)
                tmp[y] = board[y * grid_n + x];
            for (y = 0; y < grid_n; y++) {
                int sy = up ? y + 1 : y - 1;
                if (sy >= grid_n) sy = 0;
                if (sy < 0) sy = grid_n - 1;
                board[y * grid_n + x] = tmp[sy];
            }
        }
    } else {                            /* linha de metades */
        int y0 = (mv == 6 || mv == 8) ? half : 0;
        int left = (mv == 5 || mv == 6);
        for (y = y0; y < y0 + half; y++) {
            for (x = 0; x < grid_n; x++)
                tmp[x] = board[y * grid_n + x];
            for (x = 0; x < grid_n; x++) {
                int sx = left ? x + 1 : x - 1;
                if (sx >= grid_n) sx = 0;
                if (sx < 0) sx = grid_n - 1;
                board[y * grid_n + x] = tmp[sx];
            }
        }
    }
}

/* ---------------- desenho -------------------------------------- */
static void draw_cell(int x, int y)
{
    unsigned char c = (unsigned char)cell_at(x, y);
#ifdef SG6
    /* A cor SG6 e por byte (2x3 elementos): nos
     * niveis 1-3 a celula alinha com o byte
     * (8x12, 4x6, 2x3) e a cor e exata; no nivel
     * 4 (24x24) nao cabe cor por celula, entao
     * cada celula 2x2 vira um padrao amarelo
     * distinto (cheio, topo, esquerda, ponto). */
    if (grid_n == 24) {
        int ex = x * 2, ey = y * 2;
        rect_el(ex, ey, 2, 2, C_BG);
        sg_plot_el(ex, ey, 1);
        if (c == 0 || c == 1)
            sg_plot_el(ex + 1, ey, 1);
        if (c == 0 || c == 2)
            sg_plot_el(ex, ey + 1, 1);
        if (c == 0)
            sg_plot_el(ex + 1, ey + 1, 1);
    } else {
        int cw = 32 / grid_n;
        int ch = 48 / grid_n;
        int ex = x * cw, ey = y * ch;
        int ew = cw >= 4 ? cw - 1 : cw;
        rect_el(ex, ey, cw, ch, C_BG);
        rect_el(ex, ey, ew, ch - 1, c);
    }
#else
    int cell = 96 / grid_n;
    int px = 16 + x * cell;
    int py = 36 + y * cell;
#ifdef MONO
    /* quatro padroes por faixas (retangulos, sem
     * laco pixel a pixel): 0 preto, 1 listras
     * verticais, 2 listras horizontais, 3 branco
     * com moldura */
    int i;
    rect(px, py, cell, cell, 1);
    if (c == 0) {
        rect(px, py, cell - 1, cell - 1, 0);
    } else if (c == 1) {
        for (i = 0; i < cell - 1; i += 4)
            rect(px + i, py, 2, cell - 1, 0);
    } else if (c == 2) {
        for (i = 0; i < cell - 1; i += 4)
            rect(px, py + i, cell - 1, 2, 0);
    } else {
        rect(px, py, cell - 1, 1, 0);
        rect(px, py + cell - 2, cell - 1, 1, 0);
        rect(px, py, 1, cell - 1, 0);
        rect(px + cell - 2, py, 1, cell - 1, 0);
    }
#else
    /* grade azul (fundo); a peca azul leva um
     * ponto amarelo no centro p/ nao sumir */
    rect(px, py, cell, cell, C_BG);
    rect(px, py, cell - 1, cell - 1, c);
    if (c == 2)
        rect(px + cell / 2 - 1, py + cell / 2 - 1, 2, 2, 1);
#endif
#endif
}
static void draw_board(void)
{
    int x, y;
#ifdef SG6
    rect_el(0, 0, grid_n == 24 ? 48 : 32, 48, C_BG);
#else
    rect(14, 34, 100, 100, C_TXT);
    rect(16, 36, 96, 96, C_BG);
#endif
    for (y = 0; y < grid_n; y++)
        for (x = 0; x < grid_n; x++)
            draw_cell(x, y);
}
static void draw_half(int mv)
{
    int half = grid_n / 2;
    int x, y, x0 = 0, y0 = 0, w = grid_n, h = grid_n;
    if (mv == 1 || mv == 3) { w = half; }
    else if (mv == 2 || mv == 4) { x0 = half; w = half; }
    else if (mv == 5 || mv == 7) { h = half; }
    else { y0 = half; h = half; }
    for (y = y0; y < y0 + h; y++)
        for (x = x0; x < x0 + w; x++)
            draw_cell(x, y);
}
static void draw_hud(void)
{
    char buf[40];
    char num[10];
#ifdef SG6
    int hx = grid_n == 24 ? 48 : 34;
    rect_el(hx, 0, 64 - hx, 17, C_BG);
    num_buf(buf, "N", skill, "");
    mini_text(hx, 1, buf, C_TXT);
    num_buf(buf, "M", moves, "");
    mini_text(hx, 5, buf, C_TXT);
    num_buf(buf, "T", elapsed_secs(), "");
    mini_text(hx, 9, buf, C_TXT);
    num_buf(buf, "MOV", sel_move, "");
    mini_text(hx, 13, buf, C_TXT);
#else
    rect(0, 0, 128, 24, C_PANEL);
    num_buf(buf, "NIVEL ", skill, " MOV ");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, " TEMPO ");
    num_to_str(num, elapsed_secs()); scat(buf, num);
    draw_text_xy(2, 3, buf, C_PTXT, 1);
    num_buf(buf, "MOVIMENTO ", sel_move, " DE 8");
    draw_text_xy(2, 13, buf, C_PTXT, 1);
#endif
    shown_secs = elapsed_secs();
    hud_dirty = 0;
}
static void draw_hints(void)
{
#ifdef SG6
    if (grid_n == 24) {
        mini_text(48, 20, "1-8", C_TXT);
        mini_text(48, 24, "U", C_TXT);
        mini_text(48, 28, "R", C_TXT);
        mini_text(48, 32, "X", C_TXT);
    } else {
        mini_text(34, 20, "1-8 MOVE", C_TXT);
        mini_text(34, 24, "U DESFAZ", C_TXT);
        mini_text(34, 28, "R NOVO", C_TXT);
        mini_text(34, 32, "X SAI", C_TXT);
    }
#else
    draw_small_centered(140, "1/3 ESQ SOBE DESCE");
    draw_small_centered(150, "2/4 DIR SOBE DESCE");
    draw_small_centered(160, "5/7 TOPO ESQ DIR");
    draw_small_centered(170, "6/8 BASE ESQ DIR");
    draw_small_centered(182, "U DESFAZ R NOVO X SAI");
#endif
}
static void draw_field(void)
{
    clear_screen();
    draw_hud();
    draw_board();
    draw_hints();
}
static void draw_squares_title(void)
{
#ifdef SG6
    rect_el(16, 9, 16, 15, 0);
    rect_el(32, 9, 16, 15, 1);
    rect_el(16, 24, 16, 15, 2);
    rect_el(32, 24, 16, 15, 3);
#else
    int save_n = grid_n;
    int x, y;
    unsigned char save_b[16];
    for (x = 0; x < 16; x++)
        save_b[x] = board[x];
    grid_n = 4;
    for (y = 0; y < 4; y++)
        for (x = 0; x < 4; x++)
            board[y * 4 + x] =
                (unsigned char)((y >= 2 ? 2 : 0)
                                + (x >= 2 ? 1 : 0));
    draw_board();
    grid_n = save_n;
    for (x = 0; x < 16; x++)
        board[x] = save_b[x];
#endif
}
static void draw_title(void)
{
    char buf[40];
    char num[10];
    clear_screen();
#ifdef SG6
    mini_centered(0, "NOWOTNIK PUZZLE");
    mini_centered(4, "MARCELO C SILVA");
#else
    big_title("NOWOTNIK");
    draw_small_centered(20, "PUZZLE");
#endif
    draw_squares_title();
#ifdef SG6
    num_buf(buf, "N", start_skill, " PECAS ");
    num_to_str(num, level_n[start_skill]
               * level_n[start_skill]);
    scat(buf, num);
    mini_centered(41, buf);
#else
    num_buf(buf, "NIVEL ", start_skill, " PECAS ");
    num_to_str(num, level_n[start_skill]
               * level_n[start_skill]);
    scat(buf, num);
    draw_small_centered(140, buf);
    draw_small_centered(150, "D MUDA M COMECA H AJUDA");
    draw_small_centered(164, "PREPARADO POR");
    draw_small_centered(174, "MARCELO COELHO SILVA");
    draw_small_centered(186, "JOYSTICK: FOGO COMECA");
#endif
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt2(36, 7, "QUATRO QUADRADOS");
    txt2(48, 11, "COLORIDOS EMBARALHADOS");
    txt2(60, 15, "TECLAS 1 A 8 DESLIZAM");
    txt2(72, 19, "UMA METADE DO QUADRO");
    txt2(84, 23, "O QUE SAI POR UM LADO");
    txt2(96, 27, "VOLTA PELO OUTRO");
    txt2(108, 31, "RECOMPONHA OS QUATRO");
    txt2(120, 35, "QUADRADOS ORIGINAIS");
    txt2(132, 39, "U DESFAZ R NOVO");
    txt2(144, 43, "M VOLTA");
}
static void draw_end(void)
{
    char buf[40];
    char num[10];
    clear_screen();
#ifdef SG6
    mini_centered(0, "RESOLVIDO");
#else
    big_title("RESOLVIDO");
#endif
    draw_squares_title();
#ifdef SG6
    num_buf(buf, "MOV ", moves, " T");
    num_to_str(num, elapsed_secs()); scat(buf, num);
    mini_centered(41, buf);
#else
    num_buf(buf, "MOVIMENTOS ", moves, " TEMPO ");
    num_to_str(num, elapsed_secs()); scat(buf, num);
    draw_small_centered(140, buf);
    num_buf(buf, "NIVEL ", skill, " PLACAR ");
    num_to_str(num, (int)score); scat(buf, num);
    draw_small_centered(152, buf);
    draw_small_centered(168, "M DE NOVO X TITULO");
#endif
}

/* ---------------- regras --------------------------------------- */
static void setup_board(void)
{
    int x, y, half = grid_n / 2, i;
    for (y = 0; y < grid_n; y++)
        for (x = 0; x < grid_n; x++)
            board[y * grid_n + x] =
                (unsigned char)((y >= half ? 2 : 0)
                                + (x >= half ? 1 : 0));
    shuffle_moves = level_shuffle[skill];
    for (i = 0; i < shuffle_moves; i++)
        apply_move(1 + (int)(rnd() % 8));
    while (is_solved()) {               /* nunca nasce pronto */
        apply_move(1 + (int)(rnd() % 8));
        shuffle_moves++;
    }
}
static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    skill = start_skill;
    grid_n = level_n[skill];
    moves = 0;
    sel_move = 1;
    won_flag = 0;
    solved_flag = 0;
    hist_len = 0;
    prev_input = 0;
    setup_board();
    start_ticks = ticks;
    shown_secs = 0;
    game_state = 2;
    sync_score();
    draw_field();
}
static void do_move(int mv)
{
    if (game_state != 2)
        return;
    sel_move = mv;
    apply_move(mv);
    moves++;
    if (hist_len < 256)
        hist_move[hist_len++] = (unsigned char)mv;
    draw_half(mv);
    draw_hud();
    sync_score();
    blip(160 + mv * 24);
    if (is_solved()) {
        solved_flag = 1;
        won_flag = 1;
        game_state = 3;
        sync_score();
        draw_end();
        sfx_fanfare();
    }
}
static void undo_move(void)
{
    int mv;
    if (game_state != 2 || hist_len <= 0 || moves <= 0) {
        blip(320);
        return;
    }
    mv = hist_move[--hist_len];
    apply_move(inverse_move(mv));
    moves--;
    sel_move = inverse_move(mv);
    draw_half(mv);
    draw_hud();
    sync_score();
    blip(96);
}
static void cycle_sel(int d)
{
    sel_move += d;
    if (sel_move < 1) sel_move = 8;
    if (sel_move > 8) sel_move = 1;
    draw_hud();
    blip(300);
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
    game_state = 0;
    score = 0;
    skill = 1;
    start_skill = 1;
    moves = 0;
    sel_move = 1;
    won_flag = 0;
    grid_n = 4;
    solved_flag = 0;
    shuffle_moves = 0;
    hist_len = 0;
    seed_counter = 0;
    hud_dirty = 0;
    sfx_timer = 0;
    prev_input = 0;
    rng_state = 0xACE1U;
    start_ticks = 0;
    shown_secs = 0;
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
        int input, fire_held, fire_edge, edge;
        static int fire_prev_g;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        edge = input & ~prev_input;
        prev_input = input;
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
                if (start_skill > 4)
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
            if (control_joystick_mode) {
                if (edge & MOVE_RIGHT) cycle_sel(1);
                if (edge & MOVE_LEFT) cycle_sel(-1);
                if (edge & MOVE_DOWN) cycle_sel(2);
                if (edge & MOVE_UP) cycle_sel(-2);
                if (fire_edge)
                    do_move(sel_move);
            } else if (ev_char >= '1' && ev_char <= '8') {
                do_move(ev_char - '0');
            } else if (ev_char == 'U') {
                undo_move();
            } else if (ev_char == 'R') {
                start_game();
                fire_prev_g = 1;
            } else if (ev_char == 'X') {
                game_state = 0;
                draw_title();
            }
            if (game_state == 2
                && elapsed_secs() != shown_secs)
                draw_hud();
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                game_state = 0;
                draw_title();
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
