/*
 * ENCOUNTER ZX81 -> CCE MC-1000
 * -----------------------------
 * TROCA DECLARADA: o titulo pedido foi StarCraft,
 * mas nao se confirmou edicao ZX81 nas descricoes
 * publicas consultadas: StarCraft e o jogo de
 * estrategia em tempo real da Blizzard (1998, PC),
 * e o "Star Craft" catalogado nas bases Sinclair e
 * um jogo de ZX Spectrum 48K de 2002 - nenhum dos
 * dois e ZX81. Escolheu-se outro classico ZX81
 * confirmado e ainda nao convertido, tambem de
 * contato alienigena: ENCOUNTER (Pixel Productions,
 * vendido pela Quicksilva, 1982, ZX81 16K, na fita
 * Starquest/Encounter), descrito na imprensa da
 * epoca como um "IQ Game": o terraqueo e raptado
 * por alienigenas que querem sondar a sua
 * inteligencia e o seu desenvolvimento cultural,
 * numa simulacao de primeiro contato; respondendo
 * as perguntas do alienigena, pode ser aceito na
 * uniao galactica. Recriacao original, escrita do
 * zero em C (z88dk, +mc1000), a partir dessa
 * descricao. Nenhuma ROM foi baixada e nenhum
 * codigo, texto, desenho ou som de edicao alguma
 * foi copiado. Adaptacoes declaradas: as 12 provas
 * (sequencias numericas, padroes de simbolos,
 * memoria de paineis e cultura geral), perguntas,
 * QI, tempo, pontos e limiares sao desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 62 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (so a opcao
 * que muda e redesenhada, mais HUD e barra de tempo
 * quando mudam), quem comeca escolhe teclado/
 * joystick (Q e baixo do joystick 1). Tres versoes:
 * CG6 colorida (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem
 * misturar texto com blocos, placar em letras de
 * bloco; EMU1000 nao renderiza SG6). BSS abaixo de
 * $4000 (16 KB). Sem soma de comparacoes booleanas.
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
 * ENCOUNTER (Pixel Productions/Quicksilva, 1982, ZX81
 * 16K, na fita Starquest/Encounter): descrito na
 * imprensa da epoca como um "IQ Game" - o terraqueo e
 * raptado por alienigenas que querem sondar a sua
 * inteligencia e o seu desenvolvimento cultural, numa
 * simulacao de primeiro contato; se responder as
 * perguntas do alienigena, pode ser aceito na uniao
 * galactica. Recriacao original a partir dessa
 * descricao: 12 provas (sequencias numericas, padroes
 * de simbolos, memoria de paineis e cultura geral),
 * QI subindo e descendo, tempo por prova, 4 erros
 * expulsam. Perguntas, sequencias, pontos e limiares
 * sao desta conversao. Sem soma de comparacoes
 * booleanas. */
#define ROUNDS 12
#define MAXERR 4

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int round_no, iq, correct_count, wrong_count, streak;
int sel, answer_idx, q_type, phase, won, frame_no;
int mem_len, mem_pos, show_pos, show_timer, timer_frames;
int seq_val[5];
int opt_val[4];
int mem_seq[8];
int q_bank;
static int prev_input, hud_dirty, msg_timer, sfx_timer;
static int seed_counter, last_bank;
static unsigned int rng_state;
static char msg[24];
static char prompt[24];

static const char *bank_q[8] = {
    "PLANETA VERMELHO", "FORMULA DA AGUA",
    "CAPITAL DA FRANCA", "CAPITAL DO JAPAO",
    "2+2X2 E", "ANIMAL QUE MIA",
    "ANO BISSEXTO TEM", "SIMBOLO DO OURO"
};
static const char *bank_opt[8][4] = {
    {"MARTE", "VENUS", "SATURNO", "NETUNO"},
    {"H2O", "CO2", "O2", "H2"},
    {"PARIS", "LONDRES", "MADRI", "ROMA"},
    {"TOQUIO", "PEQUIM", "SEUL", "BANGCOC"},
    {"6", "8", "4", "10"},
    {"GATO", "CAO", "PATO", "VACA"},
    {"366", "365", "364", "360"},
    {"AU", "AG", "FE", "PB"}
};
static const int bank_ans[8] = {0, 0, 0, 0, 0, 0, 0, 0};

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
    msg_timer = 240;
    hud_dirty = 1;
}
#ifndef SG6
#define fast_text(x,y,s,c) draw_text_xy(x,y,s,c,1)
#endif

/* caixa de opcao i (0..3), grade 2x2 */
static int box_x(int i) { return (i & 1) ? 66 : 4; }
static int box_y(int i) { return (i & 2) ? 138 : 102; }
static unsigned char opt_color(int i)
{
#ifdef MONO
    (void)i;
    return 0;
#else
    static const unsigned char cols[4] = {0, 1, 2, 3};
    return cols[i & 3];
#endif
}

static void draw_shape(int kind, int x, int y, int s,
                       unsigned char c)
{
    int r;
    if (kind == 0) {            /* quadrado */
        rect(x, y, s, s, c);
    } else if (kind == 1) {     /* circulo aproximado */
        rect(x + 2, y, s - 4, s, c);
        rect(x, y + 2, s, s - 4, c);
    } else if (kind == 2) {     /* triangulo */
        for (r = 0; r < s; r += 2)
            rect(x + (s - r) / 2, y + r, r + 1, 2, c);
    } else if (kind == 3) {     /* cruz */
        rect(x + s / 3, y, s / 3 + 1, s, c);
        rect(x, y + s / 3, s, s / 3 + 1, c);
    } else {                    /* losango */
        for (r = 0; r < s; r += 2) {
            int w = r < s / 2 ? r + 2 : s - r;
            rect(x + (s - w) / 2, y + r, w, 2, c);
        }
    }
}

static void draw_alien(int cx, int cy)
{
    /* cabeca, olhos e antenas - desenho proprio */
    rect(cx - 14, cy, 28, 20, C_GROUND);
    rect(cx - 18, cy + 6, 4, 10, C_GROUND);
    rect(cx + 14, cy + 6, 4, 10, C_GROUND);
    rect(cx - 10, cy + 20, 20, 4, C_GROUND);
    rect(cx - 9, cy + 6, 6, 8, C_EYE);
    rect(cx + 3, cy + 6, 6, 8, C_EYE);
    rect(cx - 2, cy + 16, 4, 2, C_EYE);
    rect(cx - 12, cy - 8, 2, 8, C_TXT);
    rect(cx + 10, cy - 8, 2, 8, C_TXT);
    rect(cx - 13, cy - 11, 4, 4, C_FLAME);
    rect(cx + 9, cy - 11, 4, 4, C_FLAME);
}

static void opt_text(int i, char *buf)
{
    if (q_type == 3)
        scopy(buf, bank_opt[q_bank][opt_val[i]]);
    else if (q_type == 0)
        num_to_str(buf, opt_val[i]);
    else
        scopy(buf, "");
}

static void draw_option_fg(int i, int x, int y,
                           unsigned char tc, char *buf);
static void draw_option(int i)
{
    int x = box_x(i), y = box_y(i);
    unsigned char c = opt_color(i);
    char buf[12];
    int lit = 0;
    if (q_type == 2 && phase == 1 && show_pos < mem_len
        && mem_seq[show_pos] == i && (show_timer & 8))
        lit = 1;
    rect(x, y, 58, 30, lit ? C_FLAME : c);
    {
#ifdef MONO
        unsigned char tc = 1;
#else
        unsigned char tc = c == 1 ? C_WATER : C_TXT;
        if (lit) tc = C_TXT;
#endif
        if (i == sel && phase != 1) {
            rect(x, y, 58, 2, tc);
            rect(x, y + 28, 58, 2, tc);
            rect(x, y, 2, 30, tc);
            rect(x + 56, y, 2, 30, tc);
        }
        draw_option_fg(i, x, y, tc, buf);
    }
}
static void draw_option_fg(int i, int x, int y,
                           unsigned char tc, char *buf)
{
    if (q_type == 1) {
        draw_shape(opt_val[i], x + 22, y + 7, 16, tc);
    } else if (q_type == 2) {
        char num[4];
        num_to_str(num, i + 1);
#ifdef SG6
        mini_text(x / 2 + 13, y / 4 + 2, num, tc);
#else
        draw_text_xy(x + 26, y + 11, num, tc, 2);
#endif
    } else {
        opt_text(i, buf);
#ifdef SG6
        mini_text(x / 2 + (29 - slen(buf) * 4) / 2,
                  y / 4 + 2, buf, tc);
#else
        draw_text_xy(x + (58 - slen(buf) * 8) / 2, y + 11,
                     buf, tc, 2);
#endif
    }
}

static void draw_options(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_option(i);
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
    num_buf(buf, "QI", iq, " P");
    num_to_str(num, (int)score); scat(buf, num);
    mini_text(1, 1, buf, C_PTXT);
    num_buf(buf, "R", round_no, "/12 E");
    num_to_str(num, wrong_count); scat(buf, num);
    mini_text(1, 45, buf, C_PTXT);
#else
    num_buf(buf, "QI ", iq, " PONTOS ");
    num_to_str(num, (int)score); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    num_buf(buf, "PROVA ", round_no, "/12 ERROS ");
    num_to_str(num, wrong_count); scat(buf, num);
    scat(buf, "/4");
    fast_text(2, 13, buf, C_PTXT);
    if (msg_timer > 0)
        fast_text(2, 178, msg, C_PTXT);
    else
        fast_text(2, 178, "CURSOR E M/FOGO",
                  C_PTXT);
#endif
    hud_dirty = 0;
}

static void draw_timer(void)
{
    int w = timer_frames / 16;
    if (w > 58) w = 58;
    if (w < 0) w = 0;
    rect(4, 92, 58, 4, C_DARK);
    if (w > 0)
        rect(4, 92, w, 4, C_FLAME);
}

static void draw_field(void)
{
    int i;
    char buf[12];
    clear_screen();
    draw_hud();
    draw_alien(64, 36);
    txt2(66, 15, prompt);
    if (q_type == 0 || q_type == 1) {
        for (i = 0; i < 5; i++) {
            int x = 6 + i * 24;
#ifdef SG6
            rect(x, 72, 20, 16, C_DRONE);
#else
            rect(x, 76, 20, 14, C_PANEL);
#endif
            if (i == 4) {
#ifdef SG6
                mini_text(x / 2 + 4, 19, "?", C_PTXT);
#else
                draw_text_xy(x + 7, 80, "?", C_PTXT, 1);
#endif
            } else if (q_type == 0) {
                num_to_str(buf, seq_val[i]);
#ifdef SG6
                mini_text(x / 2 + (10 - slen(buf) * 4) / 2,
                          19, buf, C_PTXT);
#else
                draw_text_xy(x + (20 - slen(buf) * 4) / 2,
                             80, buf, C_PTXT, 1);
#endif
            } else {
                draw_shape(seq_val[i], x + 5, 78, 10, C_TXT);
            }
        }
    } else if (q_type == 2) {
        num_buf(buf, phase == 1 ? "OBSERVE " : "REPITA ",
                phase == 1 ? show_pos + 1 : mem_pos,
                "/");
        {
            char num[6];
            num_to_str(num, mem_len);
            scat(buf, num);
        }
        txt2(80, 20, buf);
    }
    draw_timer();
    draw_options();
}

static void draw_title(void)
{
    char buf[40];
    int i;
    clear_screen();
#ifdef SG6
    mini_centered(1, "ENCOUNTER");
#else
    big_title("ENCOUNTER");
#endif
    for (i = 0; i < 24; i++)
        rect((i * 37) % 124, 24 + (i * 53) % 60, 2, 2,
             C_STAR);
    #ifdef SG6
    draw_alien(64, 44);
#else
    draw_alien(64, 52);
#endif
    txt2(88, 19, "O ALIENIGENA");
    txt2(98, 23, "TESTA SEU QI");
    txt2(108, 27, "12 PROVAS");
    num_buf(buf, "HABILIDADE ", start_skill, " - D MUDA");
    txt2(120, 31, buf);
    txt2(132, 35, "M COMECA");
#ifndef SG6
    txt2(142, 36, "FOGO COMECA NO JOYSTICK");
    txt2(152, 38, "H AJUDA");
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
    txt2(36, 7, "12 PROVAS DE QI");
    txt2(48, 11, "SEQUENCIA E PADRAO");
    txt2(60, 15, "MEMORIA E CULTURA");
    txt2(72, 19, "CURSOR NAS OPCOES");
    txt2(84, 23, "M/FOGO CONFIRMA");
    txt2(96, 27, "TEMPO POR PROVA");
    txt2(108, 31, "4 ERROS EXPULSAM");
    txt2(132, 39, "QI 100 ENTRA");
    txt2(148, 43, "NA UNIAO GALACTICA");
}

static void end_game(const char *why)
{
    char buf[48];
    char num[10];
    game_state = 3;
    clear_screen();
    draw_line(0, won ? "ACEITO" : "EXPULSO", C_TXT);
    draw_alien(64, 40);
    txt2(76, 18, why);
    num_buf(buf, "QI ", iq, " PONTOS ");
    num_to_str(num, (int)score); scat(buf, num);
    txt2(92, 22, buf);
    num_buf(buf, "ACERTOS ", correct_count, "/12");
    txt2(104, 26, buf);
    txt2(124, 31, "M JOGA DE NOVO");
    txt2(136, 35, "X VOLTA AO TITULO");
    if (won) sfx_fanfare(); else sfx_doom();
}

static void to_title(void)
{
    game_state = 0;
    draw_title();
}

static void shuffle_options(int answer, int *others)
{
    int i, k = 0;
    answer_idx = (int)(rnd() & 3);
    for (i = 0; i < 4; i++) {
        if (i == answer_idx)
            opt_val[i] = answer;
        else
            opt_val[i] = others[k++];
    }
}

static void new_round(void)
{
    int i, a, d, ans;
    int others[3];
    q_type = (round_no - 1) % 4;
    sel = 0;
    phase = 0;
    mem_pos = 0;
    show_pos = 0;
    show_timer = 0;
    timer_frames = (38 - skill * 4) * 30;
    if (q_type == 0) {
        scopy(prompt, "QUE NUMERO VEM");
        if (round_no >= 9) {
            a = 1 + (int)(rnd() % 3);
            for (i = 0; i < 4; i++)
                seq_val[i] = a << i;
            ans = a << 4;
            others[0] = ans - a * 4;
            others[1] = ans + a * 4;
            others[2] = ans + a * 8;
        } else {
            a = 2 + (int)(rnd() % 9);
            d = 1 + (int)(rnd() % (unsigned)(2 + skill));
            for (i = 0; i < 4; i++)
                seq_val[i] = a + d * i;
            ans = a + d * 4;
            others[0] = ans - d;
            others[1] = ans + d;
            others[2] = ans + d + 1;
        }
        shuffle_options(ans, others);
    } else if (q_type == 1) {
        int s0, s1, s2, kind;
        scopy(prompt, "QUE SIMBOLO VEM");
        s0 = (int)(rnd() % 5);
        s1 = (s0 + 1 + (int)(rnd() % 4)) % 5;
        s2 = (s1 + 1 + (int)(rnd() % 4)) % 5;
        if (s2 == s0)
            s2 = (s2 + 1) % 5;
        kind = (int)(rnd() % 3);
        if (kind == 0) {        /* A B A B ? = A */
            seq_val[0] = s0; seq_val[1] = s1;
            seq_val[2] = s0; seq_val[3] = s1;
            ans = s0;
        } else if (kind == 1) { /* A B C A ? = B */
            seq_val[0] = s0; seq_val[1] = s1;
            seq_val[2] = s2; seq_val[3] = s0;
            ans = s1;
        } else {                /* A A B A ? = A (AABAA) */
            seq_val[0] = s0; seq_val[1] = s0;
            seq_val[2] = s1; seq_val[3] = s0;
            ans = s0;
        }
        {
            int k = 0, v;
            for (v = 0; v < 5 && k < 3; v++) {
                if (v != ans)
                    others[k++] = v;
            }
        }
        shuffle_options(ans, others);
    } else if (q_type == 2) {
        scopy(prompt, "MEMORIZE OS PAINEIS");
        mem_len = 3 + skill;
        if (mem_len > 8) mem_len = 8;
        for (i = 0; i < mem_len; i++)
            mem_seq[i] = (int)(rnd() & 3);
        phase = 1;
        show_timer = 24;
        answer_idx = -1;
        for (i = 0; i < 4; i++)
            opt_val[i] = i;
    } else {
        q_bank = (int)(rnd() & 7);
        if (q_bank == last_bank)
            q_bank = (q_bank + 1) & 7;
        last_bank = q_bank;
        scopy(prompt, bank_q[q_bank]);
        ans = bank_ans[q_bank];
        others[0] = 1; others[1] = 2; others[2] = 3;
        shuffle_options(ans, others);
    }
    draw_field();
}

static void finish_round(int ok)
{
    if (ok) {
        correct_count++;
        streak++;
        iq += 4 + skill;
        score += (unsigned int)(100 + timer_frames / 10
                                + streak * 20);
        set_msg("CERTO - QI SOBE");
        sfx_ok();
    } else {
        wrong_count++;
        streak = 0;
        iq -= 6;
        if (iq < 40) iq = 40;
        set_msg("ERRADO - QI DESCE");
        sfx_bad();
    }
    refresh_score();
    if (wrong_count >= MAXERR) {
        won = 0;
        end_game("4 ERROS - EXPULSO");
        return;
    }
    if (round_no >= ROUNDS) {
        won = iq >= 100 ? 1 : 0;
        end_game(won ? "MEMBRO DA UNIAO"
                     : "QI BAIXO DEMAIS");
        return;
    }
    round_no++;
    new_round();
}

static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    skill = start_skill;
    score = 0;
    iq = 80;
    round_no = 1;
    correct_count = 0;
    wrong_count = 0;
    streak = 0;
    won = 0;
    last_bank = -1;
    prev_input = 0;
    set_msg("RESPONDA AO ALIENIGENA");
    game_state = 2;
    refresh_score();
    new_round();
}

static void update_game(int input, int fire_edge)
{
    int edge = input & ~prev_input;
    int osel = sel;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) hud_dirty = 1;
    }
    if (q_type == 2 && phase == 1) {
        /* mostra a sequencia de paineis */
        show_timer--;
        if ((show_timer & 7) == 0)
            draw_options();
        if (show_timer <= 0) {
            show_pos++;
            show_timer = 24;
            if (show_pos >= mem_len) {
                phase = 2;
                mem_pos = 0;
                sel = 0;
                draw_field();
            } else {
                draw_field();
            }
        }
        if (hud_dirty)
            draw_hud();
        return;
    }
    /* tempo da prova */
    if (timer_frames > 0) {
        timer_frames--;
        if ((timer_frames % 16) == 0)
            draw_timer();
        if (timer_frames == 0) {
            set_msg("TEMPO ESGOTADO");
            finish_round(0);
            return;
        }
    }
    if (edge & MOVE_LEFT) { if (sel & 1) sel--; }
    else if (edge & MOVE_RIGHT) { if (!(sel & 1)) sel++; }
    else if (edge & MOVE_UP) { if (sel & 2) sel -= 2; }
    else if (edge & MOVE_DOWN) { if (!(sel & 2)) sel += 2; }
    if (sel != osel) {
        draw_option(osel);
        draw_option(sel);
        blip(220);
    }
    if (fire_edge && game_state == 2) {
        if (q_type == 2) {
            if (sel == mem_seq[mem_pos]) {
                mem_pos++;
                blip(320 - sel * 60);
                if (mem_pos >= mem_len) {
                    finish_round(1);
                    return;
                }
                draw_field();
            } else {
                finish_round(0);
                return;
            }
        } else {
            finish_round(sel == answer_idx ? 1 : 0);
            return;
        }
    }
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
    round_no = 1;
    iq = 80;
    correct_count = 0;
    wrong_count = 0;
    streak = 0;
    sel = 0;
    answer_idx = 0;
    q_type = 0;
    phase = 0;
    won = 0;
    frame_no = 0;
    mem_len = 0;
    mem_pos = 0;
    show_pos = 0;
    show_timer = 0;
    timer_frames = 0;
    q_bank = 0;
    prev_input = 0;
    hud_dirty = 0;
    msg_timer = 0;
    sfx_timer = 0;
    seed_counter = 0;
    last_bank = -1;
    rng_state = 0xACE1U;
    for (i = 0; i < 5; i++)
        seq_val[i] = 0;
    for (i = 0; i < 4; i++)
        opt_val[i] = 0;
    for (i = 0; i < 8; i++)
        mem_seq[i] = 0;
    scopy(msg, "");
    scopy(prompt, "");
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
