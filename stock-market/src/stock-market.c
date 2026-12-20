/*
 * STOCK MARKET ZX81 -> CCE MC-1000
 * --------------------------------
 * TROCA DECLARADA: o titulo pedido foi Fortnite,
 * mas nao se confirmou edicao ZX81 nas descricoes
 * publicas consultadas: Fortnite e o jogo da
 * Epic Games (2017), sem edicao ZX81. Escolheu-se
 * outro titulo ZX81 confirmado e ainda nao
 * convertido: STOCK MARKET (ZX81 1K, anunciado
 * em Sinclair Programs, maio/1983), simulacao
 * financeira de comprar e vender acoes de oito
 * empresas ficticias, administrar emprestimo
 * bancario e acumular $50000 sem divida, com
 * precos semanais por tendencia/momento e
 * historico de seis semanas. Recriacao original,
 * escrita do zero em C (z88dk, +mc1000), a partir
 * dessas descricoes publicas. Nenhuma ROM foi
 * baixada e nenhum codigo, texto, desenho ou som
 * de edicao alguma foi copiado. Adaptacoes
 * declaradas no corpo da fonte e no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 67 do conjunto ZX 81 - MC 1000. Modo
 * de jogo do MC-1000 (-subtype=gaming, TLOAD,
 * pagina de variaveis reinicializada, placar
 * espelhado, IRQ da ROM nao encadeada, tick
 * proprio de 368 Hz), matriz do teclado direto
 * pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so a linha,
 * o HUD ou a acao que mudam sao redesenhados),
 * quem comeca escolhe teclado/joystick (Q e
 * baixo do joystick 1). Tres versoes: CG6
 * colorida (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E) e
 * blocos SG6 (-DSG6, 64x48, $80=$60; A/S global,
 * sem misturar texto com blocos, placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS abaixo de $4000 (16 KB). Sem soma de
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
 * STOCK MARKET (ZX81 1K, anunciado em Sinclair
 * Programs, maio/1983: "Buy and sell your way to
 * millions!"; a descricao publica da edicao
 * Timex/Sinclair detalha o nucleo: comprar e
 * vender acoes de oito empresas ficticias,
 * administrar um emprestimo bancario e acumular
 * $50000 sem divida; precos semanais com
 * tendencia de mercado e momento da semana
 * anterior, historico de seis semanas com
 * grafico e falencia bancaria se a divida
 * sair do controle). Recriacao original.
 * Adaptacoes declaradas: caixa inicial $10000,
 * divida inicial $5000, juros de 2% por semana,
 * limite de emprestimo $20000, falencia com
 * divida acima de $25000, niveis de prazo/meta,
 * lotes, nomes das empresas e controles sao
 * desta conversao. Sem soma de comparacoes
 * booleanas. */
int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int week, selected, action, lot_idx, won_flag, ended_flag;
int cash_k, debt_k, net_k, goal_k;
int price[8];
int shares[8];
static int hist[8][6];
static int last_change[8];
static long cash_amt, debt_amt;
static int seed_counter, hud_dirty, sfx_timer;
static int prev_input;
static unsigned int rng_state;
static const char *comp_name[8] = {
    "ALFA", "BETA", "GAMA", "DELT",
    "ECHO", "FOXT", "GOLF", "HOTE"
};
static const char *action_name[5] = {
    "COMPRA", "VENDE", "PAGA DIVIDA", "EMPRESTA", "AVANCA SEMANA"
};
static const int lot_size[5] = {1, 10, 25, 50, 100};
static const int skill_weeks[5] = {0, 52, 52, 36, 24};
static const int skill_goal[5] = {0, 25, 50, 50, 50}; /* mil $ */
static const int start_price[8] =
    {40, 55, 70, 85, 100, 120, 140, 160};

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
static void lnum_to_str(char *dst, long value)
{
    char tmp[12];
    int i = 0, j = 0;
    if (value < 0) {
        dst[j++] = '-';
        value = -value;
    }
    if (value == 0)
        tmp[i++] = '0';
    while (value > 0) {
        tmp[i++] = (char)('0' + (int)(value % 10));
        value /= 10;
    }
    while (i > 0)
        dst[j++] = tmp[--i];
    dst[j] = 0;
}
static long net_worth(void)
{
    long total = cash_amt - debt_amt;
    int i;
    for (i = 0; i < 8; i++)
        total += (long)shares[i] * (long)price[i];
    return total;
}
static void sync_k(void)
{
    long net = net_worth();
    cash_k = (int)(cash_amt / 100);
    debt_k = (int)(debt_amt / 100);
    net_k = (int)(net / 100);
    if (net <= 0)
        score = 0;
    else if (net / 10 > 65535L)
        score = 65535U;
    else
        score = (unsigned int)(net / 10);
    mirror_score();
}

/* ---------------- desenho -------------------------------------- */
static void draw_bars_title(void)
{
    static const unsigned char heights[8] =
        {30, 48, 38, 62, 52, 76, 66, 88};
    int i;
#ifdef SG6
    for (i = 0; i < 8; i++) {
        int h = heights[i] / 6;
        rect_el(4 + i * 7, 26 - h, 5, h,
                (unsigned char)(i & 3));
    }
    rect_el(2, 26, 60, 1, C_TXT);
#else
    for (i = 0; i < 8; i++) {
        int h = heights[i];
#ifdef MONO
        rect(8 + i * 14, 108 - h, 10, h, (i & 1) ? 1 : 0);
        if (i & 1) {
            rect(8 + i * 14, 108 - h, 10, 1, 0);
            rect(8 + i * 14, 107, 10, 1, 0);
            rect(8 + i * 14, 108 - h, 1, h, 0);
            rect(17 + i * 14, 108 - h, 1, h, 0);
        }
#else
        {
            static const unsigned char pal[8] =
                {0, 1, 3, 0, 1, 3, 0, 1};
            rect(8 + i * 14, 108 - h, 10, h, pal[i]);
        }
#endif
    }
    rect(4, 108, 120, 2, C_TXT);
#endif
}

static void draw_hud(void)
{
    char buf[48];
    char num[14];
#ifdef SG6
    rect(0, 0, 128, 32, C_PANEL);
    num_buf(buf, "S", week, " C");
    lnum_to_str(num, cash_amt); scat(buf, num);
    mini_text(1, 0, buf, C_PTXT);
    scopy(buf, "D");
    lnum_to_str(num, debt_amt); scat(buf, num);
    scat(buf, " L");
    lnum_to_str(num, net_worth()); scat(buf, num);
    mini_text(1, 4, buf, C_PTXT);
#else
    rect(0, 0, 128, 24, C_PANEL);
    num_buf(buf, "SEM ", week, "/");
    num_to_str(num, skill_weeks[skill]); scat(buf, num);
    scat(buf, " CAIXA $");
    lnum_to_str(num, cash_amt); scat(buf, num);
    draw_text_xy(2, 3, buf, C_PTXT, 1);
    scopy(buf, "DIVIDA $");
    lnum_to_str(num, debt_amt); scat(buf, num);
    scat(buf, " LIQ $");
    lnum_to_str(num, net_worth()); scat(buf, num);
    draw_text_xy(2, 13, buf, C_PTXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_row(int i)
{
    char buf[32];
    char num[12];
    int sel = (selected == i);
#ifdef SG6
    int ey = 9 + i * 4;
    rect_el(0, ey, 64, 4, C_BG);
    scopy(buf, comp_name[i]);
    scat(buf, " ");
    num_to_str(num, price[i]); scat(buf, num);
    scat(buf, last_change[i] >= 0 ? " +" : " ");
    num_to_str(num, last_change[i]); scat(buf, num);
    scat(buf, " ");
    num_to_str(num, shares[i]); scat(buf, num);
    mini_text(0, ey, buf, sel ? 1 : 0);
    {
        int h;
        for (h = 0; h < 6; h++) {
            int v = hist[i][h] / 40;
            if (v > 3) v = 3;
            sg_plot_el(54 + h, ey + 3 - v, sel ? 1 : 2);
        }
    }
#else
    int y = 36 + i * 13;
    unsigned char ink = sel ? C_PTXT : C_TXT;
    rect(0, y - 2, 128, 12, sel ? C_PANEL : C_BG);
    draw_text_xy(2, y, sel ? ">" : " ", ink, 1);
    draw_text_xy(10, y, comp_name[i], ink, 1);
    num_to_str(buf, price[i]);
    draw_text_xy(34, y, buf, ink, 1);
    scopy(buf, last_change[i] >= 0 ? "+" : "");
    num_to_str(num, last_change[i]); scat(buf, num);
#ifdef MONO
    draw_text_xy(56, y, buf, ink, 1);
#else
    draw_text_xy(56, y, buf,
                 sel ? ink
                     : (last_change[i] >= 0 ? 0 : 3), 1);
#endif
    num_to_str(buf, shares[i]);
    draw_text_xy(80, y, buf, ink, 1);
    {
        int h;
        for (h = 0; h < 6; h++) {
            int bh = hist[i][h] / 16;
            if (bh < 1) bh = 1;
            if (bh > 10) bh = 10;
            {
                static const unsigned char pal[8] =
                    {0, 1, 3, 0, 1, 3, 0, 1};
                rect(104 + h * 4, y + 9 - bh, 3, bh,
                     sel ? ink : pal[i]);
            }
#ifdef MONO
            if (!sel && (i & 1) == 0)
                rect(104 + h * 4, y + 9 - bh, 3, bh, 0);
#endif
        }
    }
#endif
}

static void draw_action(void)
{
    char buf[48];
    char num[12];
    int sel = (selected == 8);
#ifdef SG6
    rect_el(0, 41, 64, 3, C_BG);
    {
        static const char *short_name[5] = {
            "COMPRA", "VENDE", "PAGA", "EMPRESTA", "SEMANA"
        };
        scopy(buf, sel ? ">" : " ");
        scat(buf, short_name[action]);
    }
    scat(buf, " L");
    num_to_str(num, lot_size[lot_idx]); scat(buf, num);
    mini_text(0, 41, buf, sel ? 1 : 3);
#else
    rect(0, 142, 128, 12, sel ? C_PANEL : C_BG);
    scopy(buf, sel ? "> " : "  ");
    scat(buf, action_name[action]);
    scat(buf, "  LOTE ");
    num_to_str(num, lot_size[lot_idx]); scat(buf, num);
    draw_text_xy(2, 145, buf, sel ? C_PTXT : C_TXT, 1);
#endif
}

static void draw_field(void)
{
    int i;
    clear_screen();
    draw_hud();
#ifndef SG6
    draw_text_xy(10, 26, "EMPR PRECO VAR TENHO 6SEM",
                 C_TXT, 1);
#endif
    for (i = 0; i < 8; i++)
        draw_row(i);
    draw_action();
#ifdef SG6
    mini_centered(45, "M FAZ X SAI");
#else
    draw_small_centered(160, "7/6 EMPRESA 5/8 LOTE/ACAO");
    draw_small_centered(170, "C COMPRA V VENDE B PAGA");
    draw_small_centered(180, "E EMPRESTA A SEMANA X SAI");
#endif
}

static void draw_title(void)
{
    char buf[48];
    char num[12];
    clear_screen();
#ifdef SG6
    mini_centered(0, "STOCK MARKET");
    mini_centered(4, "MARCELO C SILVA");
#else
    big_title("STOCK MARKET");
#endif
    draw_bars_title();
#ifdef SG6
    num_buf(buf, "N", start_skill, " META ");
    num_to_str(num, skill_goal[start_skill] * 1000);
    scat(buf, num);
    mini_centered(28, buf);
    num_buf(buf, "EM ", skill_weeks[start_skill],
            " SEMANAS");
    mini_centered(32, buf);
    mini_centered(36, "D MUDA M COMECA");
    mini_centered(40, "H AJUDA");
#else
    num_buf(buf, "NIVEL ", start_skill, " META $");
    num_to_str(num, skill_goal[start_skill] * 1000);
    scat(buf, num);
    txt2(116, 28, buf);
    num_buf(buf, "EM ", skill_weeks[start_skill],
            " SEMANAS SEM DIVIDA");
    txt2(126, 32, buf);
    txt2(138, 36, "D MUDA M COMECA H AJUDA");
#endif
#ifndef SG6
    draw_small_centered(156, "PREPARADO POR");
    draw_small_centered(166, "MARCELO COELHO SILVA");
    draw_small_centered(180, "JOYSTICK: FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt2(36, 7, "COMPRE E VENDA ACOES");
    txt2(48, 11, "DE 8 EMPRESAS FICTICIAS");
    txt2(60, 15, "PRECOS MUDAM POR SEMANA");
    txt2(72, 19, "COM TENDENCIA E MOMENTO");
    txt2(84, 23, "DIVIDA PAGA 2 POR CENTO");
    txt2(96, 27, "DE JUROS POR SEMANA");
    txt2(108, 31, "META: LIQUIDO NA META");
    txt2(120, 35, "E DIVIDA ZERO");
    txt2(132, 39, "7/6 5/8 ESCOLHEM M FAZ");
    txt2(144, 43, "M VOLTA");
}

static void draw_end(void)
{
    char buf[48];
    char num[14];
    clear_screen();
#ifdef SG6
    mini_centered(0, won_flag ? "META BATIDA"
                    : (debt_amt > 25000L ? "FALENCIA"
                                         : "FIM DO PRAZO"));
#else
    big_title(won_flag ? "META BATIDA"
              : (debt_amt > 25000L ? "FALENCIA"
                                   : "FIM DO PRAZO"));
#endif
    draw_bars_title();
#ifdef SG6
    scopy(buf, "LIQ ");
    lnum_to_str(num, net_worth()); scat(buf, num);
    mini_centered(28, buf);
    scopy(buf, "CAIXA ");
    lnum_to_str(num, cash_amt); scat(buf, num);
    mini_centered(32, buf);
#else
    scopy(buf, "LIQUIDO $");
    lnum_to_str(num, net_worth()); scat(buf, num);
    txt2(118, 28, buf);
    scopy(buf, "CAIXA $");
    lnum_to_str(num, cash_amt); scat(buf, num);
    scat(buf, " DIV $");
    lnum_to_str(num, debt_amt); scat(buf, num);
    txt2(130, 32, buf);
#endif
    num_buf(buf, "SEMANA ", week, " NIVEL ");
    num_to_str(num, skill); scat(buf, num);
    txt2(142, 36, buf);
    txt2(158, 41, "M DE NOVO X TITULO");
}

/* ---------------- regras --------------------------------------- */
static void check_end(void)
{
    if (game_state != 2)
        return;
    sync_k();
    /* comparacao em centenas de $ (net_k/goal_k):
     * evita comparacao long do sccz80 aqui */
    if (net_k >= goal_k && debt_k == 0) {
        won_flag = 1;
        ended_flag = 1;
        game_state = 3;
        draw_end();
        sfx_fanfare();
    } else if (debt_k > 250
               || week > skill_weeks[skill]) {
        won_flag = 0;
        ended_flag = 1;
        game_state = 3;
        draw_end();
        sfx_doom();
    }
}

static void advance_week(void)
{
    int i, trend;
    week++;
    debt_amt += debt_amt * 2L / 100L;
    trend = (int)(rnd() % 5) - 2;
    for (i = 0; i < 8; i++) {
        int momentum = price[i] - hist[i][4];
        int change = price[i] * ((int)(rnd() % 31) - 15) / 100
                     + momentum / 4 + trend * 2;
        int cap = price[i] / 3 + 2;
        int h, np;
        if (change > cap) change = cap;
        if (change < -cap) change = -cap;
        np = price[i] + change;
        if (np < 5) np = 5;
        if (np > 400) np = 400;
        last_change[i] = np - price[i];
        price[i] = np;
        for (h = 0; h < 5; h++)
            hist[i][h] = hist[i][h + 1];
        hist[i][5] = np;
    }
    sync_k();
    draw_field();
    blip(160);
    check_end();
}

static void execute_action(void)
{
    int i = selected < 8 ? selected : 0;
    long amt;
    if (action == 0) {                  /* compra */
        amt = (long)price[i] * (long)lot_size[lot_idx];
        if (selected < 8 && cash_amt >= amt) {
            cash_amt -= amt;
            shares[i] += lot_size[lot_idx];
            blip(96);
        } else {
            blip(320);
            return;
        }
    } else if (action == 1) {           /* vende */
        if (selected < 8 && shares[i] >= lot_size[lot_idx]) {
            shares[i] -= lot_size[lot_idx];
            cash_amt += (long)price[i]
                        * (long)lot_size[lot_idx];
            blip(128);
        } else {
            blip(320);
            return;
        }
    } else if (action == 2) {           /* paga divida */
        amt = cash_amt < debt_amt ? cash_amt : debt_amt;
        if (amt > 0) {
            cash_amt -= amt;
            debt_amt -= amt;
            blip(80);
        } else {
            blip(320);
            return;
        }
    } else if (action == 3) {           /* empresta */
        if (debt_amt + 1000L <= 20000L) {
            cash_amt += 1000L;
            debt_amt += 1000L;
            blip(192);
        } else {
            blip(320);
            return;
        }
    } else {                            /* avanca semana */
        advance_week();
        return;
    }
    sync_k();
    draw_hud();
    if (selected < 8)
        draw_row(selected);
    draw_action();
    check_end();
}

static void start_game(void)
{
    int i, h;
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    skill = start_skill;
    goal_k = skill_goal[skill] * 10;
    week = 1;
    selected = 0;
    action = 0;
    lot_idx = 1;
    won_flag = 0;
    ended_flag = 0;
    cash_amt = 10000L;
    debt_amt = 5000L;
    prev_input = 0;
    for (i = 0; i < 8; i++) {
        int p = start_price[i];
        shares[i] = 0;
        last_change[i] = 0;
        for (h = 0; h < 6; h++) {
            hist[i][h] = p;
            p += (int)(rnd() % 11) - 5;
            if (p < 5) p = 5;
        }
        price[i] = hist[i][5];
        last_change[i] = price[i] - hist[i][4];
    }
    game_state = 2;
    sync_k();
    draw_field();
}

static void move_cursor(int dy)
{
    int old = selected;
    selected += dy;
    if (selected < 0) selected = 8;
    if (selected > 8) selected = 0;
    if (old < 8)
        draw_row(old);
    else
        draw_action();
    if (selected < 8)
        draw_row(selected);
    else
        draw_action();
    blip(400);
}
static void move_side(int dx)
{
    if (selected < 8) {
        lot_idx += dx;
        if (lot_idx < 0) lot_idx = 4;
        if (lot_idx > 4) lot_idx = 0;
    } else {
        action += dx;
        if (action < 0) action = 4;
        if (action > 4) action = 0;
    }
    draw_action();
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
    int i;
    game_state = 0;
    score = 0;
    skill = 1;
    start_skill = 1;
    week = 1;
    selected = 0;
    action = 0;
    lot_idx = 1;
    won_flag = 0;
    ended_flag = 0;
    cash_k = 100;
    debt_k = 50;
    net_k = 50;
    goal_k = 250;
    cash_amt = 10000L;
    debt_amt = 5000L;
    seed_counter = 0;
    hud_dirty = 0;
    sfx_timer = 0;
    prev_input = 0;
    rng_state = 0xACE1U;
    for (i = 0; i < 8; i++) {
        price[i] = start_price[i];
        shares[i] = 0;
        last_change[i] = 0;
    }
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
                if (edge & MOVE_UP) move_cursor(-1);
                if (edge & MOVE_DOWN) move_cursor(1);
                if (edge & MOVE_LEFT) move_side(-1);
                if (edge & MOVE_RIGHT) move_side(1);
                if (fire_edge)
                    execute_action();
            } else if (ev_char == '7') {
                move_cursor(-1);
            } else if (ev_char == '6') {
                move_cursor(1);
            } else if (ev_char == '5') {
                move_side(-1);
            } else if (ev_char == '8') {
                move_side(1);
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                execute_action();
            } else if (ev_char == 'C') {
                action = 0; execute_action();
            } else if (ev_char == 'V') {
                action = 1; execute_action();
            } else if (ev_char == 'B') {
                action = 2; execute_action();
            } else if (ev_char == 'E') {
                action = 3; execute_action();
            } else if (ev_char == 'A') {
                action = 4; execute_action();
            } else if (ev_char == 'X') {
                game_state = 0;
                draw_title();
            }
            if (game_state == 2 && hud_dirty)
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
