/*
 * CONFLICT ZX81 -> CCE MC-1000
 * ----------------------------
 * TROCA DECLARADA: o titulo pedido foi Command &
 * Conquer, mas nao se confirmou edicao ZX81 nas
 * descricoes publicas consultadas: Command & Conquer
 * e jogo de estrategia em tempo real de PC de 1995
 * (Westwood), sem edicao ZX81 conhecida. Escolheu-se
 * outro classico ZX81 confirmado, de estrategia e
 * ainda nao convertido: CONFLICT (Martech, 1983,
 * ZX81 16K), anunciado com Galaxy Conflict e resenhado
 * na imprensa da epoca: guerra entre dois paises,
 * vence quem marchar com um exercito sobre a cidade
 * do adversario; o dinheiro para comprar e manter
 * unidades vem da bolsa de valores, da prospeccao e
 * perfuracao de petroleo e da pirataria contra navios
 * neutros com metais preciosos, decidindo a cada
 * turno quanto gastar em acoes, exercitos, navios de
 * guerra e petroleo. Recriacao original, escrita do
 * zero em C (z88dk, +mc1000), a partir dessa
 * descricao. Nenhuma ROM foi baixada e nenhum codigo,
 * texto, desenho ou som de edicao alguma foi copiado.
 * Adaptacoes declaradas: o original era para dois
 * jogadores com tabuleiro fisico, contadores e o
 * computador moderando; aqui o tabuleiro esta na tela
 * e o rival e o computador. Grade, istmo, cidades com
 * HP, missil, precos, rendimentos e IA sao desta
 * conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 61 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (so a celula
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
 * CONFLICT (Martech, 1983, ZX81 16K): guerra entre dois
 * paises; vence quem marchar com um exercito sobre a
 * cidade do adversario. Ganhar dinheiro para comprar e
 * manter unidades: bolsa de valores, prospeccao e
 * perfuracao de petroleo e pirataria contra navios
 * neutros com metais preciosos. A cada turno decide-se
 * quanto gastar em acoes, exercitos, navios de guerra e
 * petroleo. Original: dois jogadores, tabuleiro fisico
 * com contadores e computador moderando. Adaptacoes
 * declaradas: tabuleiro na tela, um jogador contra o
 * computador, grade 16x11 com istmo, cidades com HP,
 * missil (tecla T), precos/custos/rendimentos e IA. */
#define MW 16
#define MH 11
#define MAXU 16
#define CELLX(x) ((x) * 8)
#define CELLY(y) (26 + (y) * 12)

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int treasury, enemy_treasury, shares, share_price;
int oil_wells, enemy_oil, turn_no, territory, enemy_territory;
int cursor_x, cursor_y, selected, player_units, enemy_units;
int captures, battles, piracy, won, paused, frame_no;
int city_hp, enemy_city_hp, neutral_x, neutral_y;
signed char unit_x[MAXU], unit_y[MAXU], unit_type[MAXU];
signed char unit_owner[MAXU], unit_hp[MAXU], unit_moved[MAXU];
static unsigned char owner[MW * MH];     /* 0 neutro 1 voce 2 rival */
static unsigned char well_x[12], well_y[12], well_ok[12];
static int well_n;
static int prev_input, hud_dirty, msg_timer, sfx_timer;
static int seed_counter;
static unsigned int rng_state;
static char msg[24];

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
    int v = treasury + territory * 10 + captures * 25
          + piracy * 40 + shares * share_price;
    if (v < 0) v = 0;
    if (v > 65000) v = 65000;
    score = (unsigned int)v;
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
static int idx(int x, int y) { return y * MW + x; }
static int terr(int x, int y)
{
    /* mapa proprio: dois paises, mar, istmo na linha 5 */
    if (y == 5) return 1;
    if (x >= 5 && x <= 10) return 0;
    if ((x == 0 || x == 15)
        && (y == 3 || y == 4 || y == 6 || y == 7))
        return 0;
    if ((x == 4 || x == 11)
        && (y == 1 || y == 4 || y == 6 || y == 9))
        return 2;
    return 1;
}
static int is_well(int x, int y)
{
    int i;
    for (i = 0; i < well_n; i++)
        if (well_x[i] == x && well_y[i] == y)
            return well_ok[i] ? 1 : 2;
    return 0;
}
static int unit_at(int x, int y)
{
    int i;
    for (i = 0; i < MAXU; i++)
        if (unit_hp[i] > 0 && unit_x[i] == x && unit_y[i] == y)
            return i;
    return -1;
}
static void count_units(void)
{
    int i;
    player_units = 0;
    enemy_units = 0;
    territory = 0;
    enemy_territory = 0;
    for (i = 0; i < MAXU; i++) {
        if (unit_hp[i] <= 0) continue;
        if (unit_owner[i] == 1) player_units++;
        else enemy_units++;
    }
    for (i = 0; i < MW * MH; i++) {
        if (owner[i] == 1) territory++;
        else if (owner[i] == 2) enemy_territory++;
    }
    refresh_score();
}

static void draw_cell(int x, int y)
{
    int px = CELLX(x), py = CELLY(y), i, u;
    unsigned char base;
    if (y >= MH) {              /* botao FIM DO TURNO */
        rect(px, py, 8, 12, C_PANEL);
        return;
    }
    i = idx(x, y);
    base = terr(x, y) == 0 ? C_WATER : C_LAND;
    if (terr(x, y) != 0 && owner[i] == 2)
        base = C_DRONE;
    rect(px, py, 8, 12, base);
    if (terr(x, y) == 0)
        rect(px + 1, py + 5, 4, 1, C_WAVE);
#ifndef SG6
    else if (owner[i] == 1)
        rect(px + 3, py + 5, 2, 2, C_GOLD);
    else if (owner[i] == 2)
        rect(px + 3, py + 5, 2, 2, C_WAVE);
#endif
    if (terr(x, y) == 2) {
        unsigned char c = is_well(x, y) == 1 ? C_GOLD : C_DARK;
        rect(px + 3, py + 2, 2, 7, c);
        rect(px + 1, py + 9, 6, 2, c);
    }
    if ((x == 1 && y == 5) || (x == 14 && y == 5)) {
        unsigned char c = x == 1 ? C_SHIP : C_ENEMY;
        rect(px + 1, py + 4, 6, 7, c);
        rect(px + 3, py + 1, 2, 3, c);
    }
    if (x == neutral_x && y == neutral_y) {
        rect(px + 1, py + 7, 6, 3, C_GOLD);
        rect(px + 3, py + 3, 2, 4, C_WAVE);
    }
    u = unit_at(x, y);
    if (u >= 0) {
        unsigned char c = unit_owner[u] == 1 ? C_SHIP : C_ENEMY;
        if (unit_type[u] == 0) {        /* exercito */
            rect(px + 1, py + 5, 6, 4, c);
            rect(px + 3, py + 2, 2, 3, c);
            rect(px, py + 9, 8, 2, C_DARK);
        } else {                        /* navio de guerra */
            rect(px, py + 7, 8, 3, c);
            rect(px + 3, py + 3, 2, 4, c);
            rect(px + 5, py + 4, 3, 1, C_DARK);
        }
        if (unit_moved[u])
            rect(px + 6, py, 2, 2, C_DARK);
        if (u == selected) {
            rect(px, py, 8, 1, C_FLAME);
            rect(px, py + 11, 8, 1, C_FLAME);
        }
    }
    if (x == cursor_x && y == cursor_y) {
        rect(px, py, 8, 1, C_FLAME);
        rect(px, py + 11, 8, 1, C_FLAME);
        rect(px, py, 1, 12, C_FLAME);
        rect(px + 7, py, 1, 12, C_FLAME);
    }
}
static void draw_map(void)
{
    int x, y;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            draw_cell(x, y);
    rect(0, CELLY(MH), 128, 12, C_PANEL);
#ifdef SG6
    mini_text(2, 41, "FIM TURNO", C_PTXT);
#else
    fast_text(2, CELLY(MH) + 3, "ENTER: FIM DO TURNO",
              C_PTXT);
#endif
    if (cursor_y >= MH)
        draw_cell(cursor_x, cursor_y);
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
    num_buf(buf, "$", treasury, " T");
    num_to_str(num, turn_no); scat(buf, num);
    mini_text(1, 1, buf, C_PTXT);
    num_buf(buf, "AC", shares, "x");
    num_to_str(num, share_price); scat(buf, num);
    scat(buf, " OL"); num_to_str(num, oil_wells); scat(buf, num);
    mini_text(1, 45, buf, C_PTXT);
#else
    num_buf(buf, "TESOURO ", treasury, " TURNO ");
    num_to_str(num, turn_no); scat(buf, num);
    scat(buf, " UNID "); num_to_str(num, player_units);
    scat(buf, num); scat(buf, "/");
    num_to_str(num, enemy_units); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    num_buf(buf, "ACOES ", shares, "x");
    num_to_str(num, share_price); scat(buf, num);
    scat(buf, " OLEO "); num_to_str(num, oil_wells); scat(buf, num);
    fast_text(2, 13, buf, C_PTXT);
    if (msg_timer > 0)
        fast_text(2, 178, msg, C_PTXT);
    else
        fast_text(2, 178, "A N I/V O T ACOES",
                  C_PTXT);
#endif
    hud_dirty = 0;
}
static void draw_field(void)
{
    clear_screen();
    draw_hud();
    draw_map();
}
static void draw_title(void)
{
    char buf[40];
    char buf2[20];
    clear_screen();
#ifdef SG6
    mini_centered(1, "CONFLICT");
#else
    big_title("CONFLICT");
#endif
    txt2(40, 9, "DOIS PAISES");
    txt2(52, 13, "TOME A CIDADE");
    txt2(64, 17, "BOLSA E OLEO");
    txt2(76, 21, "PAGAM TROPAS");
    num_buf(buf, "HABILIDADE ", start_skill, " - D MUDA");
    num_buf(buf2, "HAB ", start_skill, " D MUDA");
    txt2(92, 25, buf);
    txt2(104, 29, "M COMECA NO TECLADO");
#ifndef SG6
    txt2(114, 32, "FOGO COMECA NO JOYSTICK");
    txt2(124, 35, "H AJUDA");
#endif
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
    #ifdef SG6
    txt2(170, 44, "MARCELO C SILVA");
#else
    txt2(170, 44, "MARCELO COELHO SILVA");
#endif
    rect(103, 174, 2, 2, C_TXT);
#endif
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt2(36, 7, "CURSOR MOVE");
    txt2(48, 11, "M/FOGO MOVE UNIDADE");
    txt2(60, 15, "A EXERCITO 30");
    txt2(72, 19, "N NAVIO I/V");
    txt2(84, 23, "O OLEO T MISSIL");
    txt2(132, 39, "ENTER TURNO");
    txt2(148, 43, "TOME A CIDADE");
}
static void end_game(const char *why)
{
    char buf[48];
    char num[10];
    game_state = 3;
    clear_screen();
    draw_line(0, won ? "VITORIA" : "FIM DE JOGO", C_TXT);
    txt2(44, 10, why);
    num_buf(buf, "P ", (int)score, " TURNO ");
    num_to_str(num, turn_no); scat(buf, num);
    txt2(64, 16, buf);
    txt2(104, 27, "M JOGA DE NOVO");
    txt2(120, 32, "X VOLTA AO TITULO");
    if (won) sfx_fanfare(); else sfx_doom();
}
static void to_title(void)
{
    game_state = 0;
    paused = 0;
    draw_title();
}
static int add_unit(int x, int y, int type, int own)
{
    int i;
    for (i = 0; i < MAXU; i++) {
        if (unit_hp[i] <= 0) {
            unit_x[i] = x; unit_y[i] = y;
            unit_type[i] = type; unit_owner[i] = own;
            unit_hp[i] = type == 0 ? 3 : 4;
            unit_moved[i] = 1;
            return i;
        }
    }
    return -1;
}
static void start_game(void)
{
    int x, y, i;
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    skill = start_skill;
    treasury = 120;
    enemy_treasury = 100 + skill * 20;
    shares = 0;
    share_price = 10;
    oil_wells = 0;
    enemy_oil = 0;
    turn_no = 1;
    captures = 0;
    battles = 0;
    piracy = 0;
    won = 0;
    paused = 0;
    selected = -1;
    cursor_x = 2;
    cursor_y = 5;
    city_hp = 3;
    enemy_city_hp = 3;
    neutral_x = 7;
    neutral_y = 2;
    prev_input = 0;
    for (i = 0; i < MAXU; i++) unit_hp[i] = 0;
    well_n = 0;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++) {
            i = idx(x, y);
            owner[i] = 0;
            if (terr(x, y) != 0 && x < 5) owner[i] = 1;
            if (terr(x, y) != 0 && x > 10) owner[i] = 2;
        }
    add_unit(2, 5, 0, 1);
    add_unit(1, 4, 0, 1);
    add_unit(5, 2, 1, 1);
    add_unit(13, 5, 0, 2);
    add_unit(14, 4, 0, 2);
    add_unit(10, 8, 1, 2);
    for (i = 0; i < MAXU; i++) unit_moved[i] = 0;
    count_units();
    set_msg("TOME A CIDADE RIVAL");
    game_state = 2;
    draw_field();
}
/* move/ataca; devolve 1 se agiu */
static int try_move(int u, int nx, int ny)
{
    int i, v, dmg;
    if (nx < 0 || ny < 0 || nx >= MW || ny >= MH) return 0;
    if (unit_moved[u]) return 0;
    i = idx(nx, ny);
    if (unit_type[u] == 0 && terr(nx, ny) == 0) return 0;
    if (unit_type[u] == 1 && terr(nx, ny) != 0) return 0;
    /* cidade adversaria: exercito ataca a cidade */
    if (unit_type[u] == 0
        && ((unit_owner[u] == 1 && nx == 14 && ny == 5)
            || (unit_owner[u] == 2 && nx == 1 && ny == 5))) {
        battles++;
        unit_moved[u] = 1;
        if (unit_owner[u] == 1) {
            enemy_city_hp--;
            set_msg("CIDADE RIVAL DANO");
            if (enemy_city_hp <= 0) {
                won = 1;
                captures++;
                count_units();
                end_game("CIDADE TOMADA");
            }
        } else {
            city_hp--;
            set_msg("SUA CIDADE DANO");
            if (city_hp <= 0) {
                won = 0;
                end_game("SUA CIDADE CAIU");
            }
        }
        blip(64);
        return 1;
    }
    v = unit_at(nx, ny);
    if (v >= 0 && unit_owner[v] == unit_owner[u]) return 0;
    if (v >= 0) {               /* combate */
        battles++;
        unit_moved[u] = 1;
        dmg = 1 + (int)(rnd() & 1);
        unit_hp[v] -= dmg;
        if (unit_hp[v] <= 0) {
            if (unit_owner[u] == 1) captures++;
            set_msg(unit_owner[u] == 1 ? "RIVAL DESTRUIDO"
                                       : "UNIDADE PERDIDA");
        } else {
            set_msg("COMBATE");
            unit_hp[u] -= 1;
            if (unit_hp[u] <= 0 && unit_owner[u] == 2)
                captures++;
        }
        blip(80);
        count_units();
        return 1;
    }
    /* movimento livre */
    {
        int ox = unit_x[u], oy = unit_y[u];
        unit_x[u] = nx;
        unit_y[u] = ny;
        unit_moved[u] = 1;
        if (unit_type[u] == 0 && terr(nx, ny) != 0)
            owner[i] = (unsigned char)unit_owner[u];
        if (unit_type[u] == 1 && nx == neutral_x
            && ny == neutral_y) {
            piracy++;
            if (unit_owner[u] == 1) {
                treasury += 60;
                captures++;
                set_msg("PIRATARIA +60");
            } else {
                enemy_treasury += 60;
                set_msg("RIVAL PILHOU");
            }
            neutral_x = 6 + (int)(rnd() & 3);
            neutral_y = (rnd() & 1) ? 1 : 9;
            if (unit_at(neutral_x, neutral_y) >= 0)
                neutral_x = 8;
        }
        draw_cell(ox, oy);
        draw_cell(nx, ny);
        count_units();
        return 1;
    }
}
static int spawn_near(int cx, int cy, int type, int own)
{
    static const int dx[4] = {0, 1, 0, -1};
    static const int dy[4] = {-1, 0, 1, 0};
    int k, x, y, i;
    if (unit_at(cx, cy) < 0) {
        if ((type == 0 && terr(cx, cy) != 0)
            || (type == 1 && terr(cx, cy) == 0))
            return add_unit(cx, cy, type, own);
    }
    for (k = 0; k < 4; k++) {
        x = cx + dx[k];
        y = cy + dy[k];
        if (x < 0 || y < 0 || x >= MW || y >= MH) continue;
        if (unit_at(x, y) >= 0) continue;
        if (type == 0 && terr(x, y) == 0) continue;
        if (type == 1 && terr(x, y) != 0) continue;
        return add_unit(x, y, type, own);
    }
    return -1;
}
static void buy_unit(int type)
{
    int cost = type == 0 ? 30 : 45;
    int ok;
    if (treasury < cost) { set_msg("SEM TESOURO"); sfx_bad(); return; }
    if (type == 0)
        ok = spawn_near(1, 5, 0, 1) >= 0;
    else
        ok = spawn_near(5, 5, 1, 1) >= 0
             || spawn_near(5, 2, 1, 1) >= 0
             || spawn_near(5, 8, 1, 1) >= 0;
    if (!ok) { set_msg("SEM ESPACO"); sfx_bad(); return; }
    treasury -= cost;
    set_msg(type == 0 ? "EXERCITO PRONTO" : "NAVIO PRONTO");
    sfx_ok();
    count_units();
    draw_map();
}
static void trade_shares(int buy)
{
    if (buy) {
        if (treasury < share_price * 5) {
            set_msg("SEM TESOURO"); sfx_bad(); return;
        }
        treasury -= share_price * 5;
        shares += 5;
        set_msg("ACOES COMPRADAS");
    } else {
        if (shares < 5) {
            set_msg("SEM ACOES"); sfx_bad(); return;
        }
        shares -= 5;
        treasury += share_price * 5;
        set_msg("ACOES VENDIDAS");
    }
    sfx_ok();
    refresh_score();
}
static void prospect(void)
{
    int i;
    if (cursor_y >= MH) return;
    i = idx(cursor_x, cursor_y);
    if (terr(cursor_x, cursor_y) != 2
        || is_well(cursor_x, cursor_y)) {
        set_msg("SEM OLEO AQUI"); sfx_bad(); return;
    }
    if (owner[i] != 1) {
        set_msg("OLEO DO RIVAL"); sfx_bad(); return;
    }
    if (treasury < 20) { set_msg("SEM TESOURO"); sfx_bad(); return; }
    treasury -= 20;
    well_x[well_n] = (unsigned char)cursor_x;
    well_y[well_n] = (unsigned char)cursor_y;
    if ((int)(rnd() & 63) < 42) {
        well_ok[well_n] = 1;
        oil_wells++;
        set_msg("PETROLEO +15/TURNO");
        sfx_fanfare();
    } else {
        well_ok[well_n] = 0;    /* seco, nao tenta de novo */
        set_msg("POCO SECO");
        sfx_bad();
    }
    well_n++;
    refresh_score();
    draw_cell(cursor_x, cursor_y);
}
static void missile(void)
{
    int v;
    if (cursor_y >= MH) return;
    v = unit_at(cursor_x, cursor_y);
    if (v < 0 || unit_owner[v] != 2) {
        set_msg("MISSIL SEM ALVO"); sfx_bad(); return;
    }
    if (treasury < 50) { set_msg("SEM TESOURO"); sfx_bad(); return; }
    treasury -= 50;
    battles++;
    unit_hp[v] -= 2;
    if (unit_hp[v] <= 0) {
        captures++;
        set_msg("MISSIL DESTRUIU");
    } else
        set_msg("MISSIL ATINGIU");
    sfx_enc();
    count_units();
    draw_cell(cursor_x, cursor_y);
}
static int dist2(int x0, int y0, int x1, int y1)
{
    int a = x0 - x1, b = y0 - y1;
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    return a + b;
}
static void ai_turn(void)
{
    int u, k, best, bx, by, tx, ty;
    static const int dx[4] = {0, 1, 0, -1};
    static const int dy[4] = {-1, 0, 1, 0};
    /* compras do rival */
    if (enemy_treasury >= 80 && enemy_units < 4 + skill) {
        if (spawn_near(14, 5, 0, 2) >= 0)
            enemy_treasury -= 30;
    }
    if (enemy_treasury >= 120 && enemy_units < 5 + skill) {
        if (spawn_near(10, 5, 1, 2) >= 0
            || spawn_near(10, 8, 1, 2) >= 0)
            enemy_treasury -= 45;
    }
    count_units();
    for (u = 0; u < MAXU; u++) {
        if (game_state != 2) return;
        if (unit_hp[u] <= 0 || unit_owner[u] != 2) continue;
        if (unit_moved[u]) continue;
        if (unit_type[u] == 0) { tx = 1; ty = 5; }
        else { tx = neutral_x; ty = neutral_y; }
        best = 999; bx = -1; by = -1;
        for (k = 0; k < 4; k++) {
            int nx = unit_x[u] + dx[k];
            int ny = unit_y[u] + dy[k];
            int d, v;
            if (nx < 0 || ny < 0 || nx >= MW || ny >= MH)
                continue;
            v = unit_at(nx, ny);
            if (v >= 0 && unit_owner[v] == 2) continue;
            d = dist2(nx, ny, tx, ty);
            if (v >= 0 && unit_owner[v] == 1) d -= 3;
            if (d < best) { best = d; bx = nx; by = ny; }
        }
        if (bx >= 0)
            try_move(u, bx, by);
    }
}
static void end_turn(void)
{
    int i, income;
    if (game_state != 2) return;
    set_msg("TURNO DO RIVAL");
    draw_hud();
    ai_turn();
    if (game_state != 2) return;
    /* economia dos dois paises */
    count_units();
    income = 10 + (territory >> 2) + oil_wells * 15
           - player_units * 2;
    treasury += income;
    income = 6 + skill * 4 + (enemy_territory >> 2)
           + enemy_oil * 15 - enemy_units * 2;
    enemy_treasury += income;
    if (enemy_treasury > 90 && enemy_oil < 2
        && (int)(rnd() & 63) < 20) {
        enemy_oil++;
        enemy_treasury -= 20;
    }
    share_price += (int)(rnd() & 7) - 3;
    if (share_price < 4) share_price = 4;
    if (share_price > 30) share_price = 30;
    /* navio neutro navega */
    if ((rnd() & 1) && neutral_x < 9) neutral_x++;
    else if (neutral_x > 6) neutral_x--;
    for (i = 0; i < MAXU; i++) unit_moved[i] = 0;
    selected = -1;
    turn_no++;
    if (treasury < 0 && player_units == 0) {
        won = 0;
        count_units();
        end_game("SEM TESOURO");
        return;
    }
    count_units();
    set_msg("SEU TURNO");
    draw_field();
    blip(128);
}
static void cursor_action(void)
{
    int u, dx, dy;
    if (cursor_y >= MH) {       /* botao fim do turno */
        end_turn();
        return;
    }
    u = unit_at(cursor_x, cursor_y);
    if (selected >= 0 && unit_hp[selected] > 0
        && unit_owner[selected] == 1) {
        dx = cursor_x - unit_x[selected];
        dy = cursor_y - unit_y[selected];
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dx + dy == 1) {
            int s = selected;
            if (try_move(s, cursor_x, cursor_y)) {
                selected = -1;
                if (game_state == 2) {
                    draw_map();
                    hud_dirty = 1;
                }
                return;
            }
            set_msg("NAO PODE MOVER");
            sfx_bad();
            return;
        }
    }
    if (u >= 0 && unit_owner[u] == 1) {
        if (unit_moved[u]) {
            set_msg("UNIDADE JA MOVEU");
            sfx_bad();
            return;
        }
        selected = u;
        set_msg(unit_type[u] == 0 ? "EXERCITO PRONTO"
                                  : "NAVIO PRONTO");
        blip(96);
        draw_map();
        return;
    }
    if (cursor_x == 1 && cursor_y == 5) {
        buy_unit(0);             /* joystick recruta na cidade */
        return;
    }
    selected = -1;
    draw_map();
}
static void update_game(int input, int fire_edge)
{
    int edge = input & ~prev_input;
    int ox = cursor_x, oy = cursor_y;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) hud_dirty = 1;
    }
    if (edge & MOVE_LEFT) { if (cursor_x > 0) cursor_x--; }
    else if (edge & MOVE_RIGHT) { if (cursor_x < MW - 1) cursor_x++; }
    else if (edge & MOVE_UP) { if (cursor_y > 0) cursor_y--; }
    else if (edge & MOVE_DOWN) { if (cursor_y < MH) cursor_y++; }
    if (cursor_x != ox || cursor_y != oy) {
        if (oy < MH) draw_cell(ox, oy);
        else draw_map();
        if (cursor_y < MH) draw_cell(cursor_x, cursor_y);
        else draw_map();
        blip(220);
    }
    if (fire_edge && game_state == 2)
        cursor_action();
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
    treasury = 120;
    enemy_treasury = 120;
    shares = 0;
    share_price = 10;
    oil_wells = 0;
    enemy_oil = 0;
    turn_no = 1;
    territory = 0;
    enemy_territory = 0;
    cursor_x = 2;
    cursor_y = 5;
    selected = -1;
    player_units = 0;
    enemy_units = 0;
    captures = 0;
    battles = 0;
    piracy = 0;
    won = 0;
    paused = 0;
    frame_no = 0;
    city_hp = 3;
    enemy_city_hp = 3;
    neutral_x = 7;
    neutral_y = 2;
    prev_input = 0;
    hud_dirty = 0;
    msg_timer = 0;
    sfx_timer = 0;
    seed_counter = 0;
    rng_state = 0xACE1U;
    for (i = 0; i < MAXU; i++) {
        unit_hp[i] = 0;
        unit_x[i] = 0;
        unit_y[i] = 0;
        unit_type[i] = 0;
        unit_owner[i] = 0;
        unit_moved[i] = 0;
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
            } else if (!control_joystick_mode
                       && ev_char == '[') {
                end_turn();
            } else if (!control_joystick_mode
                       && ev_char == 'A') {
                buy_unit(0);
            } else if (!control_joystick_mode
                       && ev_char == 'N') {
                buy_unit(1);
            } else if (!control_joystick_mode
                       && ev_char == 'I') {
                trade_shares(1);
            } else if (!control_joystick_mode
                       && ev_char == 'V') {
                trade_shares(0);
            } else if (!control_joystick_mode
                       && ev_char == 'O') {
                prospect();
            } else if (!control_joystick_mode
                       && ev_char == 'T') {
                missile();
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
