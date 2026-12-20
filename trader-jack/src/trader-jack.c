/*
 * TRADER JACK ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Starfield,
 * mas nao ha edicao ZX81 confirmada; o
 * substituto anterior, Sniper, ja estava
 * convertido na sequencia 69 e foi
 * descartado. Substituto: Trader Jack, da
 * Work Force (1982), confirmado para o
 * ZX81 16K e ainda nao convertido neste
 * conjunto (slug conferido na lista do
 * repositorio). Descricao publica da epoca:
 * aventura de comercio nas ilhas da
 * Polinesia; com 40.000 libras comprar e
 * aparelhar o navio, comprar provisoes e
 * carga e comerciar entre as ilhas, com
 * riscos e lucros, ate sair milionario ou
 * sem nada. Recriacao original dessas
 * regras publicas, sem ROM, codigo ou arte
 * copiados; ilhas, mercadorias, precos,
 * recifes, meta e limite de viagens sao
 * adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 77, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria sem encadear a da ROM,
 * matriz AY reg7 reescrito a cada varredura,
 * desenho incremental, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E, SG6 -DSG6 $60
 * (A/S global, placar em letras de bloco,
 * EMU1000 nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
 */
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#define C_WALL    2
#define C_FRIGHT  0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     1
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: fundo azul, nave/laser amarelos,
 * inimigos vermelhos, solo verde */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    2
#define C_FRIGHT  2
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

static void rect(int x, int y, int w, int h,
                 unsigned char c)
{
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01}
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
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2},
    {4,2,1,2,4}, {0,2,7,2,0}, {1,1,2,4,4},
    {0,2,0,2,0}, {0,0,0,0,2}, {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '+') return font[40];
    if (ch == '/') return font[41];
    if (ch == ':') return font[42];
    if (ch == '.') return font[43];
    if (ch == '=') return font[44];
    return font[0];
}

#ifndef SG6
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,(ix+4)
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
    ld b,a
    ld l,(ix+6)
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
                if (g[r] & (4 >> col)) {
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

#ifdef SG6
/* letras de bloco 3x3 (placar/painel SG6) */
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

/* linha de texto: apaga a faixa e escreve centrado.
 * row 0..11 nas telas de painel; no jogo, pos e o y
 * (pixels CG6/RG6, elementos SG6). */
static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(0, pos, 64, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row * 4, s, c);
#else
    text_at(row * 16, s, c);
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
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[14] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD,
         0xFB, 0xFD, 0xFD, 0xFD, 0xFD, 0x7F, 0xFE};
    static const unsigned char mask[14] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01,
         0x08, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04};
    static const char chars[14] =
        {'H', 'M', '9', 'T', '\\', '[', 'A',
         'Z', 'I', 'Q', 'Y', '1', 'O', 'P'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 14; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 14; i++)
        if ((cur & (1 << i)) && !(ev_prev & (1 << i))) {
            ev_char = chars[i];
            break;
        }
    ev_prev = cur;
}

static void input_reset(void)
{
    ev_prev = 0;
    ev_char = 0;
}

int held_p, held_o, held_a, held_s, held_k, held_l;
int held_z, held_m;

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
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (!control_joystick_mode) {
        /* A sobe, Z desce, M fogo (seguradas) */
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
            input_fire_key = 1;
        }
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
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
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

static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    if (kind == 4)
        ay_noise(12, 8);
    beep(per[kind], 10, kind == 3 ? 6 : 3);
    if (kind == 4)
        ay_noise(16, 0);
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)
static void small_text_at(int pos, const char *s,
                          unsigned char c)
{
#ifdef SG6
    text_at(pos, s, c);
#else
    int x;
    rect(0, pos, 128, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}






/* ---------------- o jogo: Trader Jack ----------------
 * Aventura de comercio na Polinesia, como na
 * descricao publica da versao ZX81: com
 * 40.000 libras comprar e aparelhar o navio,
 * comprar provisoes e carga e comerciar entre
 * as ilhas, com riscos e lucros, ate sair
 * milionario ou sem nada. Adaptacoes
 * declaradas: 6 ilhas, 6 mercadorias com
 * preco por ilha, porao, provisoes, casco,
 * estaleiro, travessia desviando de recifes,
 * tempestades, piratas, meta de 100.000
 * libras em 20 viagens e tres riscos. */
#if defined(SG6)
#define COL_SHIP   1
#define COL_SEA    2
#define COL_SAND   1
#define COL_PALM   0
#define COL_ROCK   3
#define COL_DARK   4
#define COL_SUN    3
#define COL_WAVE   1
#elif defined(MONO)
#define COL_SHIP   0
#define COL_SEA    1
#define COL_SAND   0
#define COL_PALM   0
#define COL_ROCK   0
#define COL_DARK   1
#define COL_SUN    0
#define COL_WAVE   0
#else
#define COL_SHIP   3
#define COL_SEA    2
#define COL_SAND   1
#define COL_PALM   0
#define COL_ROCK   3
#define COL_DARK   2
#define COL_SUN    1
#define COL_WAVE   1
#endif

#define MODE_PORT   0
#define MODE_BUY    1
#define MODE_SELL   2
#define MODE_YARD   3
#define MODE_DEST   4
#define MODE_SAIL   5
#define MODE_REPORT 6
#define N_ISLAND 6
#define N_GOOD   6
#define MAX_REEF 4
#define GOAL_FORTUNE 1000
#define MAX_VOYAGE   20

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int mode_no, fortune, provisions, hull;
int island_no, dest_no, cargo_total, cursor_no;
static int cargo[N_GOOD], price[N_GOOD];
static int hold_cap, voyage_no, event_id;
static int header_cache, header2_cache, msg_cache;
static int ship_drawn_y, sail_timer, sail_len;
static int sail_days, spawn_timer, invuln_timer;
static int barrel_x, barrel_y, barrel_dx, barrel_dy;
static int barrel_alive, barrel_done, tone_timer, noise_on;
static int reef_x[MAX_REEF], reef_y[MAX_REEF];
static int reef_dx[MAX_REEF], reef_dy[MAX_REEF];
static int reef_alive[MAX_REEF];
static unsigned int rng_state;

static const char *const island_name[N_ISLAND] = {
    "TAITI", "SAMOA", "FIJI", "TONGA", "COOK", "HAVAI"
};
static const char *const good_name[N_GOOD] = {
    "COPRA", "PEROLA", "SANDALO",
    "BAUNILHA", "CONCHA", "OLEO"
};
static const int good_base[N_GOOD] = {6, 18, 14, 22, 9, 11};
static const unsigned char wave_x[14] = {
    6, 30, 54, 82, 108, 18, 66, 96, 42, 120, 12, 74, 88, 36
};
static const unsigned char wave_y[14] = {
    132, 146, 128, 152, 138, 162, 142, 160,
    118, 124, 104, 112, 98, 88
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

/* caixa em coordenadas logicas 128x192; na SG6
 * vira elementos 64x48 (x/2, y/4) */
static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static void draw_waves_in(int x, int y, int w, int h)
{
    int i;
    for (i = 0; i < 14; i++)
        if (wave_x[i] >= x && wave_x[i] < x + w &&
            wave_y[i] >= y && wave_y[i] < y + h)
            box_log(wave_x[i], wave_y[i], 6, 2, COL_WAVE);
}

static void erase_box(int x, int y, int w, int h)
{
    box_log(x, y, w, h, C_BG);
    draw_waves_in(x, y, w, h);
}

static void draw_ship_at(int x, int y)
{
    /* navio a vela, desenho proprio */
    box_log(x + 2, y + 10, 16, 4, COL_SHIP);   /* casco */
    box_log(x + 5, y + 14, 10, 2, COL_SHIP);
    box_log(x + 9, y, 2, 10, COL_ROCK);        /* mastro */
    box_log(x + 11, y + 1, 7, 7, COL_SAND);    /* vela */
    box_log(x + 3, y + 2, 6, 6, COL_SAND);
    box_log(x + 9, y - 2, 5, 2, COL_ROCK);     /* bandeira */
}

static void draw_island_at(int x, int y)
{
    box_log(x, y + 12, 44, 6, COL_SAND);       /* areia */
    box_log(x + 8, y + 9, 28, 3, COL_SAND);
    box_log(x + 20, y, 3, 10, COL_ROCK);       /* palmeira */
    box_log(x + 12, y - 3, 8, 3, COL_PALM);
    box_log(x + 23, y - 3, 8, 3, COL_PALM);
    box_log(x + 17, y - 5, 9, 3, COL_PALM);
}

static void draw_reef_at(int x, int y)
{
    box_log(x + 3, y, 8, 12, COL_ROCK);
    box_log(x, y + 4, 14, 6, COL_ROCK);
    box_log(x + 5, y + 4, 4, 4, COL_DARK);
}

static void draw_barrel_at(int x, int y)
{
    box_log(x + 2, y, 8, 12, COL_SAND);
    box_log(x + 2, y + 3, 8, 2, COL_ROCK);
    box_log(x + 2, y + 8, 8, 2, COL_ROCK);
}

static void sync_score(void)
{
    int i;
    cargo_total = 0;
    for (i = 0; i < N_GOOD; i++)
        cargo_total += cargo[i];
    score = (unsigned int)fortune;
    if (score > hi_score)
        hi_score = score;
    round_no = voyage_no;
    level_no = island_no + 1;
    lives = hull;
    time_left = provisions;
    if (mode_no == MODE_SAIL && sail_len > 0)
        target_x = sail_timer * 100 / sail_len;
    else
        target_x = dest_no;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) {
        scat(buf, "-");
        num_to_str(num, -v);
    } else
        num_to_str(num, v);
    scat(buf, num);
}

static void pair_money(char *buf, const char *label)
{
    /* fortuna em unidades de 100 libras */
    char tmp[12];
    long v = (long)fortune * 100L;
    int i = 0, j;
    scat(buf, label);
    if (v == 0)
        tmp[i++] = '0';
    while (v > 0) {
        tmp[i++] = (char)('0' + (int)(v % 10L));
        v /= 10L;
    }
    j = slen(buf);
    while (i > 0)
        buf[j++] = tmp[--i];
    buf[j] = 0;
}

static void draw_header(void)
{
    char buf[48];
    int code = fortune * 3 + voyage_no * 101 + island_no;
    int code2 = provisions * 17 + hull * 7 + cargo_total;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "F", fortune);
        pair(buf, " V", voyage_no);
        text_at(0, buf, C_TXT);
#else
        pair_money(buf, "FORTUNA ");
        pair(buf, " VIAGEM ", voyage_no);
        small_text_at(2, buf, C_TXT);
#endif
    }
    if (code2 != header2_cache) {
        header2_cache = code2;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "P", provisions);
        pair(buf, " C", hull);
        text_at(4, buf, C_ACC);
#else
        pair(buf, "PROVISOES ", provisions);
        pair(buf, " CASCO ", hull);
        pair(buf, " CARGA ", cargo_total);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    char buf[40];
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
    buf[0] = 0;
    if (msg_id == 1)
        scat(buf, "SEM DINHEIRO!");
    else if (msg_id == 2)
        scat(buf, "PORAO CHEIO!");
    else if (msg_id == 3)
        scat(buf, "SEM CARGA!");
    else if (msg_id == 4)
#ifdef SG6
        scat(buf, "RECIFE -12");
#else
        scat(buf, "RECIFE! CASCO -12");
#endif
    else if (msg_id == 5)
#ifdef SG6
        scat(buf, "BARRIL +3");
#else
        scat(buf, "BARRIL: PROV +3");
#endif
    else if (msg_id == 6)
        scat(buf, "JA ESTA AQUI!");
    else
        #ifdef SG6
        scat(buf, "COMERCIE!");
#else
        scat(buf, "COMERCIE E ZARPE!");
#endif
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void fresh_header(void)
{
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    box_log(104, 24, 12, 12, COL_SUN);         /* sol */
    draw_island_at(66, 48);
    draw_ship_at(16, 52);
    draw_waves_in(0, 80, 128, 40);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"TRADER JACK",
        "ZX81 1982", "POLINESIA",
        "A RISCO H AJUDA", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
#ifdef SG6
    panel_lines(ls, 6, 5);
#else
    panel_lines(ls, 6, 4);
#endif
    buf[0] = 0;
    pair(buf, "RISCO ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
#ifdef SG6
    panel_line(11, buf, C_ACC);
#else
    panel_line(10, buf, C_ACC);
#endif
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "40000 LIBRAS", "COMPRE BARATO",
        "VENDA CARO", "6 ILHAS 6 CARGAS",
        "PROVISOES E CASCO", "DESVIE RECIFES",
        "META 100000", "EM 20 VIAGENS",
        "A Z M TECLADO", "JOYSTICK E FOGO",
        "T VOLTA"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void compute_prices(void)
{
    int g, factor;
    for (g = 0; g < N_GOOD; g++) {
        if (island_no == g)
            factor = 55 + (int)(rnd() % 16U);
        else if (island_no == (g + 1) % N_ISLAND)
            factor = 150 + (int)(rnd() % 26U);
        else
            factor = 90 + (int)(rnd() % 31U);
        price[g] = good_base[g] * factor / 100;
        if (price[g] < 1)
            price[g] = 1;
    }
}

static void cursor_line(int row, const char *s, int sel)
{
    char buf[40];
    buf[0] = 0;
    scat(buf, sel ? ">" : " ");
    scat(buf, s);
    panel_line(row, buf, sel ? C_ACC : C_TXT);
}

static void draw_port_line(int i)
{
    static const char *const ls[4] = {
        "COMPRAR", "VENDER", "ESTALEIRO", "ZARPAR"
    };
    cursor_line(7 + i, ls[i], cursor_no == i);
}

static void draw_port_menu(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_port_line(i);
}

static void draw_port(void)
{
    char buf[40];
    clear_screen();
    draw_scene();
    buf[0] = 0;
    scat(buf, "PORTO: ");
    scat(buf, island_name[island_no]);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PORAO ", cargo_total);
    pair(buf, "/", hold_cap);
    panel_line(6, buf, C_ACC);
    draw_port_menu();
    fresh_header();
}

static void draw_market_line(int i)
{
    char buf[40];
    if (i == N_GOOD) {
        cursor_line(10, "VOLTAR", cursor_no == N_GOOD);
        return;
    }
    buf[0] = 0;
    scat(buf, good_name[i]);
    pair(buf, " ", price[i] * 100);
    pair(buf, " X", cargo[i]);
    cursor_line(4 + i, buf, cursor_no == i);
}

static void draw_market_lines(void)
{
    int i;
    for (i = 0; i <= N_GOOD; i++)
        draw_market_line(i);
}

static void draw_market(void)
{
    clear_screen();
    panel_line(2, mode_no == MODE_BUY ?
               "COMPRAR" : "VENDER", C_TXT);
    panel_line(3, island_name[island_no], C_ACC);
    draw_market_lines();
    fresh_header();
}

static void draw_yard_line(int i)
{
    static const char *const ls[4] = {
        "PROV +10 2000", "CASCO +25 3000",
        "PORAO +12 15000", "VOLTAR"
    };
    cursor_line(5 + i, ls[i], cursor_no == i);
}

static void draw_yard_lines(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_yard_line(i);
}

static void draw_yard(void)
{
    clear_screen();
    panel_line(3, "ESTALEIRO", C_TXT);
    draw_yard_lines();
    fresh_header();
}

static int island_dist(int a, int b)
{
    int d = a - b;
    if (d < 0)
        d = -d;
    if (d > 3)
        d = 6 - d;
    return d;
}

static void draw_dest_line(int i)
{
    char buf[40];
    if (i == N_ISLAND) {
        cursor_line(9, "VOLTAR", cursor_no == N_ISLAND);
        return;
    }
    buf[0] = 0;
    scat(buf, island_name[i]);
    if (i == island_no)
        scat(buf, " AQUI");
    else
        pair(buf, " DIAS ",
             4 + 3 * island_dist(island_no, i));
    cursor_line(3 + i, buf, cursor_no == i);
}

static void draw_dest_lines(void)
{
    int i;
    for (i = 0; i <= N_ISLAND; i++)
        draw_dest_line(i);
}

static void draw_dest(void)
{
    clear_screen();
    panel_line(2, "DESTINO?", C_TXT);
    draw_dest_lines();
    fresh_header();
}

static void draw_sail_field(void)
{
    clear_screen();
    draw_waves_in(0, 70, 128, 100);
    draw_ship_at(player_x, player_y);
    ship_drawn_y = player_y;
    fresh_header();
}

static void draw_report(void)
{
    char buf[40];
#ifdef SG6
    int r0 = 5;
#else
    int r0 = 4;
#endif
    clear_screen();
    draw_scene();
    buf[0] = 0;
    scat(buf, "CHEGOU: ");
    scat(buf, island_name[island_no]);
    panel_line(r0, buf, C_TXT);
    if (event_id == 1)
        panel_line(r0 + 1, "TEMPESTADE!", C_ACC);
    else if (event_id == 2)
        panel_line(r0 + 1, "PIRATAS!", C_ACC);
    else if (event_id == 3)
        panel_line(r0 + 1, "SEM PROVISOES!", C_ACC);
    else
        panel_line(r0 + 1, "MAR CALMO", C_ACC);
    buf[0] = 0;
    pair_money(buf, "FORTUNA ");
    panel_line(r0 + 2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VIAGEM ", voyage_no);
    pair(buf, " DE ", MAX_VOYAGE);
    panel_line(r0 + 3, buf, C_TXT);
    panel_line(r0 + 6, "M CONTINUA", C_ACC);
    fresh_header();
}

static void draw_game_over(void)
{
    char buf[40];
#ifdef SG6
    int r0 = 5;
#else
    int r0 = 4;
#endif
    clear_screen();
    draw_scene();
    if (end_reason == 1)
        panel_line(r0, "MILIONARIO!", C_ACC);
    else if (fortune >= 700)
        panel_line(r0, "CAPITAO RICO", C_ACC);
    else if (end_reason == 4)
        panel_line(r0, "NAVIO PERDIDO", C_ACC);
    else
        panel_line(r0, "SEM FORTUNA", C_ACC);
    buf[0] = 0;
    pair_money(buf, "FORTUNA ");
    panel_line(r0 + 1, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VIAGENS ", voyage_no);
    pair(buf, " VENDAS ", hits_no);
    panel_line(r0 + 2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(r0 + 3, buf, C_ACC);
    panel_line(r0 + 6, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAX_REEF; i++)
        reef_alive[i] = 0;
    barrel_alive = 0;
}

static void setup_game(void)
{
    int i;
    games++;
    rng_state = (unsigned int)(13579 + frame_no * 97 +
                               games * 7919);
    fortune = 400;
    provisions = 30;
    hull = 100;
    hold_cap = 24;
    island_no = 0;
    dest_no = 1;
    voyage_no = 1;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    event_id = 0;
    msg_id = 0;
    player_x = 14;
    player_y = 88;
    for (i = 0; i < N_GOOD; i++)
        cargo[i] = 0;
    clear_entities();
    compute_prices();
    mode_no = MODE_PORT;
    cursor_no = 0;
    game_state = 2;
    draw_port();
    sfx_flag();
}

static void game_over(int reason)
{
    end_reason = reason;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void arrival(void)
{
    int i, lost;
    island_no = dest_no;
    voyage_no++;
    event_id = 0;
    if (provisions < sail_days) {
        provisions = 0;
        hull -= 10;
        event_id = 3;
    } else
        provisions -= sail_days;
    if (voyage_no >= 3) {
        if ((int)(rnd() % 100U) < skill_mode * 8) {
            hull -= 15;
            deaths++;
            event_id = 1;
        } else if ((int)(rnd() % 100U) < 8) {
            lost = 3;
            for (i = 0; i < N_GOOD && lost > 0; i++)
                while (cargo[i] > 0 && lost > 0) {
                    cargo[i]--;
                    lost--;
                }
            event_id = 2;
        }
    }
    if (hull < 0)
        hull = 0;
    compute_prices();
    sync_score();
    if (fortune >= GOAL_FORTUNE) {
        game_over(1);
        return;
    }
    if (hull <= 0) {
        game_over(4);
        return;
    }
    if (voyage_no > MAX_VOYAGE) {
        game_over(3);
        return;
    }
    if (fortune < 10 && cargo_total == 0) {
        game_over(2);
        return;
    }
    mode_no = MODE_REPORT;
    cursor_no = 0;
    msg_id = 0;
    draw_report();
    sfx_flag();
}

static void start_sailing(void)
{
    int dist = island_dist(island_no, dest_no);
    sail_days = 4 + 3 * dist;
    sail_len = 130 + 40 * dist;
    sail_timer = 0;
    spawn_timer = 45;
    invuln_timer = 0;
    barrel_done = 0;
    player_x = 14;
    player_y = 88;
    clear_entities();
    mode_no = MODE_SAIL;
    msg_id = 0;
    draw_sail_field();
    sfx_flag();
}

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw < bx) return 0;
    if (bx + bw < ax) return 0;
    if (ay + ah < by) return 0;
    if (by + bh < ay) return 0;
    return 1;
}

static void spawn_reef(int first)
{
    int i;
    for (i = 0; i < MAX_REEF; i++)
        if (!reef_alive[i]) {
            reef_alive[i] = 1;
            reef_x[i] = 112;
            if (first)
                reef_y[i] = 36;
            else
                reef_y[i] = 30 + (int)(rnd() % 118U);
            reef_dx[i] = reef_x[i];
            reef_dy[i] = reef_y[i];
            draw_reef_at(reef_x[i], reef_y[i]);
            return;
        }
}

static void play_frame(int input)
{
    int i, fire, boost;
    if (control_joystick_mode) {
        if (input & MOVE_UP) player_y -= 2;
        if (input & MOVE_DOWN) player_y += 2;
        fire = input_fire_joy;
    } else {
        if (held_a) player_y -= 2;
        if (held_z) player_y += 2;
        fire = held_m;
    }
    if (player_y < 26) player_y = 26;
    if (player_y > 148) player_y = 148;
    if (player_y != ship_drawn_y) {
        erase_box(player_x, ship_drawn_y - 2, 22, 19);
        draw_ship_at(player_x, player_y);
        ship_drawn_y = player_y;
    }
    boost = fire ? 1 : 0;
    sail_timer += 1 + boost;
    if (invuln_timer > 0)
        invuln_timer--;
    if (spawn_timer > 0)
        spawn_timer--;
    else {
        spawn_reef(sail_timer < 60);
        spawn_timer = 58 - skill_mode * 6;
    }
    if (!barrel_done && sail_timer > sail_len / 3) {
        barrel_done = 1;
        barrel_alive = 1;
        barrel_x = 112;
        barrel_y = 88;
        barrel_dx = barrel_x;
        barrel_dy = barrel_y;
        draw_barrel_at(barrel_x, barrel_y);
    }
    for (i = 0; i < MAX_REEF; i++)
        if (reef_alive[i]) {
            erase_box(reef_dx[i], reef_dy[i], 15, 13);
            reef_x[i] -= 2 + boost;
            if (reef_x[i] < 2) {
                reef_alive[i] = 0;
            } else {
                draw_reef_at(reef_x[i], reef_y[i]);
                reef_dx[i] = reef_x[i];
                reef_dy[i] = reef_y[i];
            }
        }
    if (barrel_alive) {
        erase_box(barrel_dx, barrel_dy, 11, 13);
        barrel_x -= 2 + boost;
        if (barrel_x < 2) {
            barrel_alive = 0;
        } else {
            draw_barrel_at(barrel_x, barrel_y);
            barrel_dx = barrel_x;
            barrel_dy = barrel_y;
        }
    }
    for (i = 0; i < MAX_REEF; i++)
        if (reef_alive[i] && invuln_timer == 0 &&
            overlap(player_x, player_y, 20, 16,
                    reef_x[i], reef_y[i], 14, 12)) {
            erase_box(reef_dx[i], reef_dy[i], 15, 13);
            reef_alive[i] = 0;
            hull -= 12;
            deaths++;
            invuln_timer = 50;
            set_msg(4);
            ay_noise(10, 10);
            noise_on = 1;
            tone_set(500, 10, 14);
            sync_score();
            draw_header();
            if (hull <= 0) {
                hull = 0;
                game_over(4);
                return;
            }
        }
    if (barrel_alive &&
        overlap(player_x, player_y, 20, 16,
                barrel_x, barrel_y, 10, 12)) {
        erase_box(barrel_dx, barrel_dy, 11, 13);
        barrel_alive = 0;
        provisions += 3;
        set_msg(5);
        tone_set(128, 9, 6);
        sync_score();
        draw_header();
    }
    /* barra de progresso incremental */
    if ((sail_timer & 7) == 0) {
        int w = sail_timer * 110 / sail_len;
        if (w > 110) w = 110;
        box_log(9, 172, w, 4, COL_SAND);
    }
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            if (noise_on) {
                ay_noise(16, 0);
                noise_on = 0;
            }
        }
    }
    sync_score();
    if (sail_timer >= sail_len)
        arrival();
}

static void go_port(void)
{
    mode_no = MODE_PORT;
    cursor_no = 0;
    msg_id = 0;
    draw_port();
}

static void menu_select(void)
{
    int i;
    if (mode_no == MODE_PORT) {
        if (cursor_no == 0 || cursor_no == 1) {
            mode_no = cursor_no == 0 ? MODE_BUY : MODE_SELL;
            cursor_no = 0;
            draw_market();
        } else if (cursor_no == 2) {
            mode_no = MODE_YARD;
            cursor_no = 0;
            draw_yard();
        } else {
            mode_no = MODE_DEST;
            cursor_no = (island_no + 1) % N_ISLAND;
            draw_dest();
        }
        sfx_ok();
        return;
    }
    if (mode_no == MODE_BUY || mode_no == MODE_SELL) {
        if (cursor_no == N_GOOD) {
            go_port();
            return;
        }
        i = cursor_no;
        if (mode_no == MODE_BUY) {
            sync_score();
            if (cargo_total >= hold_cap) {
                set_msg(2);
                sfx_bad();
            } else if (fortune < price[i]) {
                set_msg(1);
                sfx_bad();
            } else {
                fortune -= price[i];
                cargo[i]++;
                shots_no++;
                tone_set(170, 8, 4);
            }
        } else {
            if (cargo[i] == 0) {
                set_msg(3);
                sfx_bad();
            } else {
                fortune += price[i];
                cargo[i]--;
                hits_no++;
                tone_set(128, 8, 4);
            }
        }
        sync_score();
        draw_market_line(i);
        draw_header();
        return;
    }
    if (mode_no == MODE_YARD) {
        if (cursor_no == 3) {
            go_port();
            return;
        }
        if (cursor_no == 0 && fortune >= 20) {
            fortune -= 20;
            provisions += 10;
            tone_set(170, 8, 4);
        } else if (cursor_no == 1 && fortune >= 30 &&
                   hull < 100) {
            fortune -= 30;
            hull += 25;
            if (hull > 100) hull = 100;
            tone_set(170, 8, 4);
        } else if (cursor_no == 2 && fortune >= 150 &&
                   hold_cap < 60) {
            fortune -= 150;
            hold_cap += 12;
            tone_set(128, 8, 5);
        } else {
            set_msg(1);
            sfx_bad();
        }
        sync_score();
        draw_header();
        return;
    }
    if (mode_no == MODE_DEST) {
        if (cursor_no == N_ISLAND) {
            go_port();
            return;
        }
        if (cursor_no == island_no) {
            set_msg(6);
            sfx_bad();
            return;
        }
        dest_no = cursor_no;
        start_sailing();
        return;
    }
    if (mode_no == MODE_REPORT)
        go_port();
}

static int menu_max(void)
{
    if (mode_no == MODE_PORT) return 3;
    if (mode_no == MODE_BUY || mode_no == MODE_SELL)
        return N_GOOD;
    if (mode_no == MODE_YARD) return 3;
    if (mode_no == MODE_DEST) return N_ISLAND;
    return 0;
}

static void menu_redraw_line(int idx)
{
    /* redesenho incremental: so a linha pedida */
    if (mode_no == MODE_PORT)
        draw_port_line(idx);
    else if (mode_no == MODE_BUY || mode_no == MODE_SELL)
        draw_market_line(idx);
    else if (mode_no == MODE_YARD)
        draw_yard_line(idx);
    else if (mode_no == MODE_DEST)
        draw_dest_line(idx);
}

/* evento de menu conforme quem comecou:
 * teclado A/Z/M/O/P/T, joystick I/Q/fogo/Y/1 */
static void menu_event(int ev)
{
    int up = 0, down = 0, sel = 0, back = 0;
    if (mode_no == MODE_SAIL)
        return;
    if (control_joystick_mode) {
        if (ev == 'I') up = 1;
        if (ev == 'Q') down = 1;
        if (ev == '9') sel = 1;
        if (ev == 'Y') back = 1;
    } else {
        if (ev == 'A') up = 1;
        if (ev == 'Z') down = 1;
        if (ev == 'M' || ev == '\\' || ev == '[') sel = 1;
        if (ev == 'T') back = 1;
    }
    if (up) {
        int prev = cursor_no;
        cursor_no--;
        if (cursor_no < 0)
            cursor_no = menu_max();
        menu_redraw_line(prev);
        menu_redraw_line(cursor_no);
        tone_set(220, 6, 3);
    } else if (down) {
        int prev = cursor_no;
        cursor_no++;
        if (cursor_no > menu_max())
            cursor_no = 0;
        menu_redraw_line(prev);
        menu_redraw_line(cursor_no);
        tone_set(220, 6, 3);
    } else if (sel) {
        menu_select();
    } else if (back) {
        if (mode_no == MODE_PORT) {
            draw_title();
            game_state = 0;
        } else
            go_port();
    }
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0)
            ay_tone(0, 0, 0);
    }
}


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
    volatile unsigned char *page =
        (volatile unsigned char *)0x0100;
    memset((void *)page, 0xFF, 256);
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    memset((void *)MC_RECORD, 0, 16);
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
    round_no = 7707;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    lives = 100;
    level_no = 1;
    player_x = 14;
    player_y = 88;
    fortune = 400;
    provisions = 30;
    hull = 100;
    voyage_no = 1;
    mode_no = MODE_PORT;
    clear_entities();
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
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T' && mode_no == MODE_SAIL) {
                draw_title();
                game_state = 0;
            } else if (mode_no == MODE_SAIL) {
                play_frame(input);
            } else {
                menu_event(ev_char);
            }
        }
        frame_wait();
    }
    return 0;
}
