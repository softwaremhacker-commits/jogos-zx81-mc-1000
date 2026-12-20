/*
 * SUBSTRIKE ZX81 -> CCE MC-1000
 * -----------------------------
 * TROCA DECLARADA: o titulo pedido foi Fallout,
 * mas nao se confirmou edicao ZX81 nas descricoes
 * publicas consultadas: Fallout e o RPG da
 * Interplay (1997, PC) e "Fallout ZX" e um jogo
 * de ZX Spectrum de 2023 - nenhum dos dois e
 * ZX81. Escolheu-se outro classico ZX81
 * confirmado e ainda nao convertido: SUBSTRIKE
 * (Sinclair, Cassette 4 - Games, 1981, ZX81 com
 * 16K). O catalogo Sinclair da epoca descreve:
 * o jogador comanda uma fragata patrulhando uma
 * area do mar onde ate 10 submarinos inimigos
 * estao submersos; destruir um submarino e
 * marcado com um asterisco, senao um numero
 * mostra a distancia, em casas, ao submarino
 * mais proximo; os outros submarinos conhecem
 * a sua posicao e lancam torpedos, por isso e
 * preciso mover-se depressa; o objetivo e
 * eliminar todos os submarinos no minimo de
 * movimentos e lancamentos. Recriacao original,
 * escrita do zero em C (z88dk, +mc1000), a
 * partir dessa descricao. Nenhuma ROM foi baixada
 * e nenhum codigo, texto, desenho ou som de
 * edicao alguma foi copiado. Adaptacoes
 * declaradas: grade 12x10, distancia de
 * Manhattan, leitura de sonar em cada casa
 * visitada, torpedo mirado na casa do
 * lancamento que chega apos alguns movimentos,
 * casco, cargas limitadas, pontos e patrulhas
 * sucessivas sao desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 63 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (so as casas
 * que mudam sao redesenhadas, mais HUD quando muda),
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
#define C_ENEMY  1
#define C_WAVE   1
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
#define C_ENEMY  1
#define C_WAVE   1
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
#define C_ENEMY  1
#define C_WAVE   1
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
 * SUBSTRIKE (Sinclair, Cassette 4, 1981, ZX81 16K):
 * fragata numa grade do mar com 10 submarinos
 * submersos ocultos. Mover de casa em casa e lancar
 * cargas de profundidade com M/fogo: acertar marca
 * asterisco e afunda o submarino; errar mostra um
 * numero com a distancia em casas ao submarino mais
 * proximo e os submarinos lancam um torpedo mirado
 * na casa do lancamento, que chega apos alguns
 * movimentos - saia da casa ou o casco sofre.
 * Elimine os 10 para passar a patrulha seguinte, no
 * minimo de movimentos e lancamentos. Sem soma de
 * comparacoes booleanas. */
#define GW 12
#define GH 10
#define NSUB 10
#ifdef SG6
#define CELL_H 16
#define GRID_Y 16
#else
#define CELL_H 14
#define GRID_Y 28
#endif
#define GRID_X 4
#define CELL_W 10

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int patrol, hull, subs_left, sunk, charges;
int px, py, moves, drops, nearest, won, frame_no;
int torp_active, torp_x, torp_y, torp_timer;
unsigned char sub_grid[GW * GH];   /* 0 nada 1 vivo 2 afundado */
unsigned char visited[GW * GH];    /* 0 nao, senao distancia+1 */
static int prev_input, hud_dirty, msg_timer, sfx_timer;
static int seed_counter;
static unsigned int rng_state;
static char msg[28];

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
static void refresh_score(void)
{
    mirror_score();
    hud_dirty = 1;
}
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}
static void set_msg(const char *s)
{
    scopy(msg, s);
    msg_timer = 300;
    hud_dirty = 1;
}
#ifndef SG6
#define fast_text(x,y,s,c) draw_text_xy(x,y,s,c,1)
#endif

static int cell_x(int cx) { return GRID_X + cx * CELL_W; }
static int cell_y(int cy) { return GRID_Y + cy * CELL_H; }

static int dist_to_nearest(int cx, int cy)
{
    int i, best = 99;
    for (i = 0; i < GW * GH; i++) {
        if (sub_grid[i] == 1) {
            int sx = i % GW, sy = i / GW;
            int d = sx > cx ? sx - cx : cx - sx;
            d += sy > cy ? sy - cy : cy - sy;
            if (d < best) best = d;
        }
    }
    return best;
}

static void draw_cell(int cx, int cy)
{
    int x = cell_x(cx), y = cell_y(cy);
    int idx = cy * GW + cx;
    char buf[4];
#ifdef SG6
    /* uma so cor acesa por byte: fundo preto, grade amarela */
    rect(x, y, CELL_W, CELL_H, 4);
    rect(x, y, CELL_W, 1, C_TXT);
    rect(x, y, 1, CELL_H, C_TXT);
#elif defined(MONO)
    rect(x, y, CELL_W, CELL_H, 1);
    rect(x, y, CELL_W, 1, 0);
    rect(x, y, 1, CELL_H, 0);
#else
    rect(x, y, CELL_W, CELL_H, 2);
    rect(x, y, CELL_W, 1, 0);
    rect(x, y, 1, CELL_H, 0);
#endif
    if (sub_grid[idx] == 2) {
        /* asterisco do submarino afundado */
        rect(x + 4, y + 2, 2, CELL_H - 4, C_FLAME);
        rect(x + 2, y + CELL_H / 2 - 1, 6, 2, C_FLAME);
        rect(x + 2, y + 3, 2, 2, C_FLAME);
        rect(x + 6, y + 3, 2, 2, C_FLAME);
        rect(x + 2, y + CELL_H - 5, 2, 2, C_FLAME);
        rect(x + 6, y + CELL_H - 5, 2, 2, C_FLAME);
    } else if (visited[idx]) {
        num_to_str(buf, visited[idx] - 1);
#ifdef SG6
        mini_text(x / 2 + 1, y / 4 + 1, buf, C_TXT);
#else
        draw_text_xy(x + (CELL_W - slen(buf) * 4) / 2,
                     y + (CELL_H - 5) / 2, buf, C_TXT, 1);
#endif
    }
    if (torp_active && torp_x == cx && torp_y == cy) {
        rect(x + 1, y + 1, 2, 2, C_FLAME);
        rect(x + CELL_W - 3, y + 1, 2, 2, C_FLAME);
        rect(x + 1, y + CELL_H - 3, 2, 2, C_FLAME);
        rect(x + CELL_W - 3, y + CELL_H - 3, 2, 2, C_FLAME);
    }
    if (px == cx && py == cy) {
        /* fragata: casco, ponte e mastro - desenho proprio */
        rect(x + 1, y + CELL_H - 5, 8, 3, C_SHIP);
        rect(x + 3, y + CELL_H - 8, 4, 3, C_SHIP2);
        rect(x + 4, y + 2, 2, CELL_H - 9, C_TXT);
        rect(x + 6, y + 2, 2, 2, C_FLAME);
    }
}

static void draw_grid(void)
{
    int cx, cy;
    for (cy = 0; cy < GH; cy++)
        for (cx = 0; cx < GW; cx++)
            draw_cell(cx, cy);
}

static void draw_hud(void)
{
    char buf[48];
    char num[10];
    rect(0, 0, 128, 24, C_PANEL);
#ifndef SG6
    rect(0, 172, 128, 20, C_PANEL);
#endif
#ifdef SG6
    num_buf(buf, "PAT", patrol, " SUB");
    num_to_str(num, subs_left); scat(buf, num);
    scat(buf, " P");
    num_to_str(num, (int)score); scat(buf, num);
    mini_text(1, 1, buf, C_PTXT);
    num_buf(buf, "CAS", hull, " CAR");
    num_to_str(num, charges); scat(buf, num);
    scat(buf, " SON");
    num_to_str(num, nearest); scat(buf, num);
    mini_text(1, 45, buf, C_PTXT);
#else
    num_buf(buf, "PATRULHA ", patrol, " SUBS ");
    num_to_str(num, subs_left); scat(buf, num);
    scat(buf, " PONTOS ");
    num_to_str(num, (int)score); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    num_buf(buf, "CASCO ", hull, " CARGAS ");
    num_to_str(num, charges); scat(buf, num);
    scat(buf, " SONAR ");
    num_to_str(num, nearest); scat(buf, num);
    fast_text(2, 13, buf, C_PTXT);
    if (msg_timer > 0)
        fast_text(2, 178, msg, C_PTXT);
    else
        fast_text(2, 178, "MOVA E M/FOGO LANCA",
                  C_PTXT);
#endif
    hud_dirty = 0;
}

static void draw_ship_big(int cx, int cy)
{
    /* fragata grande do titulo/fim - desenho proprio */
    rect(cx - 26, cy + 10, 52, 6, C_SHIP);
    rect(cx - 20, cy + 16, 40, 4, C_SHIP2);
    rect(cx - 8, cy, 16, 10, C_SHIP);
    rect(cx - 1, cy - 16, 2, 16, C_TXT);
    rect(cx + 1, cy - 16, 8, 4, C_FLAME);
    rect(cx - 22, cy + 22, 10, 2, C_WAVE);
    rect(cx - 4, cy + 24, 12, 2, C_WAVE);
    rect(cx + 14, cy + 22, 10, 2, C_WAVE);
    /* periscopio inimigo */
    rect(cx + 34, cy + 14, 3, 10, C_DRONE);
    rect(cx + 34, cy + 14, 7, 3, C_DRONE);
}

static void draw_field(void)
{
    clear_screen();
    draw_hud();
    draw_grid();
}

static void draw_title(void)
{
    char buf[40];
    int i;
    clear_screen();
#ifdef SG6
    mini_centered(1, "SUBSTRIKE");
#else
    big_title("SUBSTRIKE");
#endif
    for (i = 0; i < 24; i++)
        rect((i * 37) % 124, 24 + (i * 53) % 44, 2, 2,
             C_STAR);
#ifdef SG6
    draw_ship_big(64, 44);
#else
    draw_ship_big(64, 56);
#endif
    txt2(92, 19, "10 SUBS OCULTOS");
    txt2(102, 23, "SONAR NUMERADO");
    txt2(112, 27, "CUIDADO TORPEDO");
    num_buf(buf, "HABILIDADE ", start_skill, " - D MUDA");
    txt2(124, 31, buf);
    txt2(134, 35, "M COMECA");
#ifndef SG6
    txt2(144, 36, "FOGO COMECA NO JOYSTICK");
    txt2(154, 38, "H AJUDA");
#endif
#ifdef SG6
    mini_centered(40, "PREPARADO POR");
    mini_centered(44, "MARCELO C SILVA");
    sg_plot_el(62, 46, C_TXT);
#elif defined(MONO)
    rect(0, 192 - 20, 128, 20, C_BG);
    draw_text_xy(38, 174, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 182, "MARCELO COELHO SILVA", 0, 1);
    rect(103, 186, 2, 2, 0);
#else
    rect(0, 192 - 20, 128, 20, 3);
    txt2(174, 40, "PREPARADO POR");
    txt2(182, 44, "MARCELO COELHO SILVA");
    rect(103, 186, 2, 2, C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt2(36, 7, "MOVA A FRAGATA");
    txt2(48, 11, "M/FOGO LANCA CARGA");
    txt2(60, 15, "NUMERO E A DISTANCIA");
    txt2(72, 19, "AO SUB MAIS PROXIMO");
    txt2(84, 23, "* E SUB AFUNDADO");
    txt2(96, 27, "ERRO ATRAI TORPEDO");
    txt2(108, 31, "SAIA DA CASA MIRADA");
    txt2(120, 35, "AFUNDE OS 10 SUBS");
    txt2(140, 40, "SEM CARGAS OU CASCO");
    txt2(152, 43, "A PATRULHA ACABA");
}

static void end_game(const char *why)
{
    char buf[48];
    char num[10];
    game_state = 3;
    clear_screen();
    draw_line(0, won ? "PATRULHA LIMPA" : "FRAGATA PERDIDA",
              C_TXT);
    draw_ship_big(64, 44);
    txt2(80, 19, why);
    num_buf(buf, "AFUNDADOS ", sunk, " PONTOS ");
    num_to_str(num, (int)score); scat(buf, num);
    txt2(94, 23, buf);
    num_buf(buf, "PATRULHA ", patrol, " MOV ");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, " LANC ");
    num_to_str(num, drops); scat(buf, num);
    txt2(106, 27, buf);
    txt2(126, 32, "M JOGA DE NOVO");
    txt2(138, 36, "X VOLTA AO TITULO");
    if (won) sfx_fanfare(); else sfx_doom();
}

static void to_title(void)
{
    game_state = 0;
    draw_title();
}

static void new_patrol(void)
{
    int i, placed;
    for (i = 0; i < GW * GH; i++) {
        sub_grid[i] = 0;
        visited[i] = 0;
    }
    px = GW / 2 - 1;
    py = GH - 1;
    placed = 0;
    while (placed < NSUB) {
        int idx = (int)(rnd() % (GW * GH));
        if (sub_grid[idx] == 0
            && idx != py * GW + px) {
            sub_grid[idx] = 1;
            placed++;
        }
    }
    subs_left = NSUB;
    charges = 34 - skill * 2;
    torp_active = 0;
    torp_timer = 0;
    nearest = dist_to_nearest(px, py);
    visited[py * GW + px] =
        (unsigned char)(nearest + 1);
    draw_field();
}

static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    skill = start_skill;
    score = 0;
    patrol = 1;
    hull = 3;
    sunk = 0;
    moves = 0;
    drops = 0;
    won = 0;
    prev_input = 0;
    set_msg("CACE OS 10 SUBMARINOS");
    game_state = 2;
    refresh_score();
    new_patrol();
}

static void torp_tick(void)
{
    /* um movimento/lancamento com torpedo a caminho */
    if (!torp_active)
        return;
    torp_timer--;
    if (torp_timer > 0) {
        set_msg("TORPEDO A CAMINHO");
        return;
    }
    torp_active = 0;
    draw_cell(torp_x, torp_y);
    if (px == torp_x && py == torp_y) {
        hull--;
        set_msg("TORPEDO ACERTOU O CASCO");
        sfx_doom();
        draw_cell(px, py);
        hud_dirty = 1;
        if (hull <= 0) {
            won = 0;
            end_game("CASCO DESTRUIDO");
        }
    } else {
        set_msg("TORPEDO ERROU");
        blip(140);
    }
}

static void launch_torp(void)
{
    torp_active = 1;
    torp_x = px;
    torp_y = py;
    torp_timer = 8 - skill - patrol / 2;
    if (torp_timer < 2) torp_timer = 2;
    draw_cell(px, py);
}

static void drop_charge(void)
{
    int idx = py * GW + px;
    if (charges <= 0)
        return;
    drops++;
    charges--;
    torp_tick();
    if (game_state != 2)
        return;
    if (sub_grid[idx] == 1) {
        sub_grid[idx] = 2;
        subs_left--;
        sunk++;
        score += 200;
        nearest = subs_left > 0
            ? dist_to_nearest(px, py) : 0;
        visited[idx] = (unsigned char)(nearest + 1);
        set_msg("SUBMARINO AFUNDADO");
        sfx_enc();
        draw_cell(px, py);
        refresh_score();
        if (subs_left <= 0) {
            int bonus = hull * 100 + charges * 10;
            score += (unsigned int)bonus;
            patrol++;
            if (hull < 5) hull++;
            set_msg("PATRULHA LIMPA - OUTRA");
            sfx_fanfare();
            refresh_score();
            new_patrol();
        }
        return;
    }
    nearest = dist_to_nearest(px, py);
    visited[idx] = (unsigned char)(nearest + 1);
    set_msg("ERROU - SONAR NA CASA");
    sfx_bad();
    draw_cell(px, py);
    hud_dirty = 1;
    if (!torp_active)
        launch_torp();
    if (charges <= 0 && subs_left > 0) {
        won = 0;
        end_game("SEM CARGAS");
    }
}

static void update_game(int input, int fire_edge)
{
    int edge = input & ~prev_input;
    int ox = px, oy = py;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) hud_dirty = 1;
    }
    if (edge & MOVE_LEFT) { if (px > 0) px--; }
    else if (edge & MOVE_RIGHT) { if (px < GW - 1) px++; }
    else if (edge & MOVE_UP) { if (py > 0) py--; }
    else if (edge & MOVE_DOWN) { if (py < GH - 1) py++; }
    if (px != ox || py != oy) {
        moves++;
        nearest = dist_to_nearest(px, py);
        visited[py * GW + px] =
            (unsigned char)(nearest + 1);
        draw_cell(ox, oy);
        draw_cell(px, py);
        blip(220);
        hud_dirty = 1;
        torp_tick();
        if (game_state != 2)
            return;
    }
    if (fire_edge && game_state == 2)
        drop_charge();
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
    patrol = 1;
    hull = 3;
    subs_left = NSUB;
    sunk = 0;
    charges = 0;
    px = GW / 2 - 1;
    py = GH - 1;
    moves = 0;
    drops = 0;
    nearest = 0;
    won = 0;
    frame_no = 0;
    torp_active = 0;
    torp_x = 0;
    torp_y = 0;
    torp_timer = 0;
    prev_input = 0;
    hud_dirty = 0;
    msg_timer = 0;
    sfx_timer = 0;
    seed_counter = 0;
    rng_state = 0xACE1U;
    for (i = 0; i < GW * GH; i++) {
        sub_grid[i] = 0;
        visited[i] = 0;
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
            }
            if (game_state == 2)
                update_game(input, fire_edge);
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
