/*
 * VALKIRIE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Final
 * Fantasy XVI, mas nao ha edicao ZX81: e
 * um jogo de 2023 da Square Enix para
 * PlayStation 5, Windows e Xbox Series.
 * Substituto: Valkirie, da Ciberne
 * (Divino C. R. Leitao, 1985), confirmado
 * para o ZX81 e ainda nao convertido
 * neste conjunto. Descricao publica da
 * epoca: pilotar a nave Valkirie em busca
 * de dez castelos perdidos. Recriacao
 * original dessas regras publicas, sem
 * ROM, codigo ou arte copiados; radar,
 * guardioes, meteoros, cristais, energia,
 * vidas e recorde sao adaptacoes
 * declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 78, conjunto ZX 81 - MC 1000. Modo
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
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 8; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 8; i++)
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
        /* A sobe, Z desce, O esq, P dir, M fogo */
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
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






/* ---------------- o jogo: Valkirie ----------------
 * Pilote a nave Valkirie em busca de dez
 * castelos perdidos, como na descricao
 * publica da edicao ZX81 (Ciberne, Divino
 * C. R. Leitao). Adaptacoes declaradas:
 * um castelo por vez com radar de direcao,
 * guardioes que perseguem e atiram,
 * meteoros, cristais de energia, energia
 * que drena, 3 vidas, recorde e vitoria
 * ao achar os dez castelos. */
#if defined(SG6)
#define COL_SHIP   1
#define COL_ENEMY  3
#define COL_LASER  1
#define COL_FUEL   2
#define COL_GROUND 2
#define COL_DARK   4
#define COL_STAR   1
#define COL_CASTLE 2
#elif defined(MONO)
#define COL_SHIP   0
#define COL_ENEMY  0
#define COL_LASER  0
#define COL_FUEL   0
#define COL_GROUND 0
#define COL_DARK   1
#define COL_STAR   0
#define COL_CASTLE 0
#else
#define COL_SHIP   1
#define COL_ENEMY  3
#define COL_LASER  1
#define COL_FUEL   1
#define COL_GROUND 0
#define COL_DARK   2
#define COL_STAR   1
#define COL_CASTLE 0
#endif

#define MAX_ENEMY 5
#define MAX_BULLET 4
#define MAX_EBULLET 3
#define ENERGY_START 60
#define CASTLES_GOAL 10

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int castles_no;
static int energy, ship_drawn_x, ship_drawn_y;
static int header_cache, msg_cache, header2_cache;
static int spawn_timer, fuel_timer, drain_timer;
static int fire_cool, death_timer, tone_timer, noise_on;
static int face_dx, face_dy, castle_first;
static unsigned int rng_state;
static int en_x[MAX_ENEMY], en_y[MAX_ENEMY];
static int en_dx[MAX_ENEMY], en_dy[MAX_ENEMY];
static int en_type[MAX_ENEMY], en_hp[MAX_ENEMY];
static int en_alive[MAX_ENEMY], en_shot[MAX_ENEMY];
static int bu_x[MAX_BULLET], bu_y[MAX_BULLET];
static int bu_dx[MAX_BULLET], bu_dy[MAX_BULLET];
static int bu_vx[MAX_BULLET], bu_vy[MAX_BULLET];
static int bu_alive[MAX_BULLET];
static int eb_x[MAX_EBULLET], eb_y[MAX_EBULLET];
static int eb_dx[MAX_EBULLET], eb_dy[MAX_EBULLET];
static int eb_vx[MAX_EBULLET], eb_vy[MAX_EBULLET];
static int eb_alive[MAX_EBULLET];
static int fuel_x, fuel_y, fuel_alive;
static int castle_x, castle_y, castle_alive;

static const unsigned char star_x[16] = {
    8, 34, 58, 86, 112, 22, 70, 100,
    44, 124, 16, 64, 94, 40, 78, 118
};
static const unsigned char star_y[16] = {
    30, 52, 36, 64, 42, 96, 88, 110,
    128, 84, 148, 140, 154, 74, 122, 138
};
static const unsigned char rock_x[6] = {24, 92, 48, 108, 16, 76};
static const unsigned char rock_y[6] = {36, 44, 128, 124, 132, 30};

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

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw < bx) return 0;
    if (bx + bw < ax) return 0;
    if (ay + ah < by) return 0;
    if (by + bh < ay) return 0;
    return 1;
}

static void draw_castle_at(int x, int y)
{
    /* castelo perdido, desenho proprio */
    box_log(x, y + 6, 16, 10, COL_CASTLE);     /* muralha */
    box_log(x, y, 4, 8, COL_CASTLE);           /* torre esq */
    box_log(x + 12, y, 4, 8, COL_CASTLE);      /* torre dir */
    box_log(x + 6, y + 2, 4, 6, COL_CASTLE);   /* torre meio */
    box_log(x + 7, y - 2, 2, 4, COL_ENEMY);    /* bandeira */
    box_log(x + 6, y + 10, 4, 6, COL_DARK);    /* porta */
    box_log(x + 1, y + 8, 2, 2, COL_LASER);    /* janela */
    box_log(x + 13, y + 8, 2, 2, COL_LASER);
}

static void draw_rock_at(int x, int y)
{
    box_log(x + 2, y, 8, 10, COL_GROUND);
    box_log(x, y + 3, 12, 5, COL_GROUND);
    box_log(x + 4, y + 3, 3, 3, COL_DARK);
}

static void draw_stars_in(int x, int y, int w, int h)
{
    int i;
    for (i = 0; i < 16; i++)
        if (star_x[i] >= x && star_x[i] < x + w &&
            star_y[i] >= y && star_y[i] < y + h)
            box_log(star_x[i], star_y[i], 2, 2, COL_STAR);
}

static void erase_box(int x, int y, int w, int h)
{
    int i;
    box_log(x, y, w, h, C_BG);
    draw_stars_in(x, y, w, h);
    for (i = 0; i < 6; i++)
        if (overlap(x, y, w, h, rock_x[i], rock_y[i], 12, 10))
            draw_rock_at(rock_x[i], rock_y[i]);
    if (castle_alive &&
        overlap(x, y, w, h, castle_x, castle_y - 2, 16, 18))
        draw_castle_at(castle_x, castle_y);
}

static void draw_ship_at(int x, int y)
{
    /* nave Valkirie vista de lado, desenho proprio */
    if (face_dx < 0) {
        box_log(x + 5, y + 4, 14, 5, COL_SHIP);
        box_log(x, y + 5, 5, 3, COL_SHIP);
        box_log(x + 9, y, 6, 4, COL_SHIP);
        box_log(x + 11, y + 1, 3, 2, COL_DARK);
        box_log(x + 11, y + 9, 8, 3, COL_ENEMY);
        box_log(x + 13, y + 5, 4, 3, COL_ENEMY);
    } else {
        box_log(x, y + 4, 14, 5, COL_SHIP);
        box_log(x + 14, y + 5, 5, 3, COL_SHIP);
        box_log(x + 4, y, 6, 4, COL_SHIP);
        box_log(x + 6, y + 1, 3, 2, COL_DARK);
        box_log(x, y + 9, 8, 3, COL_ENEMY);
        box_log(x + 2, y + 5, 4, 3, COL_ENEMY);
    }
}

static void draw_enemy_at(int type, int x, int y)
{
    if (type == 0) {                          /* meteoro */
        box_log(x + 3, y, 8, 12, COL_ENEMY);
        box_log(x, y + 3, 14, 6, COL_ENEMY);
        box_log(x + 5, y + 4, 4, 4, COL_DARK);
    } else {                                  /* guardiao */
        box_log(x + 2, y + 4, 12, 5, COL_ENEMY);
        box_log(x + 5, y, 6, 4, COL_ENEMY);
        box_log(x + 7, y + 1, 2, 2, COL_LASER);
        box_log(x, y + 5, 3, 3, COL_LASER);
        box_log(x + 5, y + 9, 6, 3, COL_ENEMY);
    }
}

static void draw_fuel_at(int x, int y)
{
    /* cristal de energia */
    box_log(x + 4, y, 4, 12, COL_FUEL);
    box_log(x + 1, y + 3, 10, 6, COL_FUEL);
    box_log(x + 4, y + 4, 4, 4, COL_LASER);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    level_no = castles_no;
    round_no = level_no;
    time_left = energy;
    target_x = castle_alive ? castle_x : -1;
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

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + (int)hi_score * 11;
    int code2 = castles_no * 101 + lives * 17 + energy * 7;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PONTOS ", (int)score);
        pair(buf, " RECORDE ", (int)hi_score);
        small_text_at(2, buf, C_TXT);
#endif
    }
    if (code2 != header2_cache) {
        header2_cache = code2;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "C", castles_no);
        scat(buf, "/10");
        pair(buf, " V", lives);
        pair(buf, " E", energy);
        text_at(4, buf, C_ACC);
#else
        pair(buf, "CAST ", castles_no);
        scat(buf, "/10");
        pair(buf, " VIDAS ", lives);
        pair(buf, " ENERGIA ", energy);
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
        scat(buf, "BUSQUE O CASTELO");
    else if (msg_id == 2)
        scat(buf, "CASTELO ACHADO!");
    else if (msg_id == 3)
        scat(buf, "NAVE PERDIDA!");
    else if (msg_id == 4)
        scat(buf, "CRISTAL +25");
    else
        scat(buf, "GUARDIOES!");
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

static void draw_radar(void)
{
    /* seta de radar na faixa inferior: aponta
     * para o castelo atual (adaptacao declarada) */
    int cx = 64, cy = 176;
#ifndef SG6
    box_log(52, 170, 24, 10, C_BG);
    if (!castle_alive)
        return;
    box_log(cx - 1, cy - 1, 3, 3, COL_LASER);
    if (castle_x + 8 > player_x + 24)
        box_log(cx + 5, cy - 1, 6, 3, COL_ENEMY);
    else if (castle_x + 8 < player_x - 8)
        box_log(cx - 11, cy - 1, 6, 3, COL_ENEMY);
    if (castle_y + 8 > player_y + 24)
        box_log(cx - 1, cy + 3, 3, 3, COL_ENEMY);
    else if (castle_y + 8 < player_y - 8)
        box_log(cx - 1, cy - 5, 3, 3, COL_ENEMY);
#endif
}

static void draw_field(void)
{
    int i;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_stars_in(0, 20, 128, 148);
    for (i = 0; i < 6; i++)
        draw_rock_at(rock_x[i], rock_y[i]);
    if (castle_alive)
        draw_castle_at(castle_x, castle_y);
    draw_ship_at(player_x, player_y);
    ship_drawn_x = player_x;
    ship_drawn_y = player_y;
    for (i = 0; i < MAX_ENEMY; i++)
        if (en_alive[i]) {
            draw_enemy_at(en_type[i], en_x[i], en_y[i]);
            en_dx[i] = en_x[i];
            en_dy[i] = en_y[i];
        }
    if (fuel_alive)
        draw_fuel_at(fuel_x, fuel_y);
    sync_score();
    draw_header();
    draw_msg();
    draw_radar();
}

static void draw_scene(void)
{
    draw_stars_in(0, 0, 128, 64);
    draw_ship_at(14, 26);
    draw_castle_at(88, 22);
    draw_enemy_at(1, 52, 34);
    draw_fuel_at(70, 44);
    draw_rock_at(24, 48);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"VALKIRIE",
        "ZX81 CIBERNE", "DEZ CASTELOS",
        "A VEL H AJUDA", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    face_dx = 1;
    face_dy = 0;
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "VELOCIDADE ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "A SOBE Z DESCE", "O ESQ P DIR",
        "M DISPARA", "JOYSTICK MOVE",
        "FOGO DISPARA", "ACHE 10 CASTELOS",
        "GUARDIAO 25 PTS", "METEORO 10 PTS",
        "ENERGIA DRENA", "PEGUE CRISTAIS",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    face_dx = 1;
    face_dy = 0;
    clear_screen();
    draw_scene();
    if (end_reason == 2)
        panel_line(4, "DEZ CASTELOS!", C_ACC);
    else
        panel_line(4, "BUSCA ENCERRADA", C_ACC);
    buf[0] = 0;
    pair(buf, "CAST ", castles_no);
    scat(buf, "/10");
    pair(buf, " ACERTOS ", hits_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (end_reason == 2)
        scat(buf, "LENDA DA VALKIRIE!");
    else if (castles_no >= 5)
        scat(buf, "QUASE LA, PILOTO");
    else
        scat(buf, "OS CASTELOS ESPERAM");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAX_ENEMY; i++) en_alive[i] = 0;
    for (i = 0; i < MAX_BULLET; i++) bu_alive[i] = 0;
    for (i = 0; i < MAX_EBULLET; i++) eb_alive[i] = 0;
    fuel_alive = 0;
}

static void place_castle(void)
{
    int i, x, y;
    if (castle_first) {
        castle_first = 0;
        castle_x = 60;
        castle_y = 84;
        castle_alive = 1;
        return;
    }
    x = 56;
    y = 84;
    for (i = 0; i < 10; i++) {
        x = 6 + (int)(rnd() % 102U);
        y = 28 + (int)(rnd() % 112U);
        if (x > player_x + 36 || x + 16 < player_x - 20)
            break;
        if (y > player_y + 36 || y + 16 < player_y - 24)
            break;
    }
    castle_x = x;
    castle_y = y;
    castle_alive = 1;
}

static void spawn_enemy(int first)
{
    int i;
    for (i = 0; i < MAX_ENEMY; i++)
        if (!en_alive[i]) {
            en_alive[i] = 1;
            if (first) {
                en_type[i] = 1;
                en_x[i] = 96;
                en_y[i] = player_y;
            } else if ((rnd() & 3U) == 0) {
                en_type[i] = 0;
                en_x[i] = 110;
                en_y[i] = 26 + (int)(rnd() % 118U);
            } else {
                en_type[i] = 1;
                en_x[i] = (rnd() & 1U) ? 108 : 4;
                en_y[i] = 26 + (int)(rnd() % 118U);
            }
            en_hp[i] = 1;
            if (en_type[i] == 1 && castles_no >= 3)
                en_hp[i] = 2;
            en_shot[i] = 70 + (int)(rnd() % 70U);
            en_dx[i] = en_x[i];
            en_dy[i] = en_y[i];
            draw_enemy_at(en_type[i], en_x[i], en_y[i]);
            return;
        }
}

static void respawn(void)
{
    clear_entities();
    player_x = 10;
    player_y = 88;
    face_dx = 1;
    face_dy = 0;
    energy = ENERGY_START;
    spawn_timer = 160;
    fuel_timer = 300;
    drain_timer = 0;
    fire_cool = 0;
    if (!castle_alive)
        place_castle();
    msg_id = 1;
    game_state = 2;
    draw_field();
    spawn_enemy(1);
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(13579 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    lives = 3;
    castles_no = 0;
    castle_alive = 0;
    castle_first = 1;
    respawn();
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

static void die(void)
{
    int i;
    lives--;
    deaths++;
    game_state = 4;
    death_timer = 45;
    erase_box(ship_drawn_x, ship_drawn_y, 20, 13);
    box_log(player_x + 2, player_y + 1, 14, 10, COL_ENEMY);
    box_log(player_x + 6, player_y + 4, 6, 4, COL_LASER);
    for (i = 0; i < MAX_BULLET; i++)
        if (bu_alive[i]) {
            erase_box(bu_dx[i], bu_dy[i], 8, 8);
            bu_alive[i] = 0;
        }
    set_msg(3);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static void kill_enemy(int i, int award)
{
    erase_box(en_dx[i], en_dy[i], 15, 13);
    en_alive[i] = 0;
    if (award) {
        hits_no++;
        if (en_type[i] == 0) score += 10;
        else score += 25;
        ay_noise(14, 7);
        noise_on = 1;
        tone_set(90, 9, 6);
    }
    sync_score();
    draw_header();
}

static int ship_blocked(int x, int y)
{
    int i;
    for (i = 0; i < 6; i++)
        if (overlap(x, y, 19, 12,
                    rock_x[i], rock_y[i], 12, 10))
            return 1;
    return 0;
}

static void collect_castle(void)
{
    erase_box(castle_x, castle_y - 2, 16, 18);
    castle_alive = 0;
    castles_no++;
    score += 100;
    energy += 20;
    if (energy > 99) energy = 99;
    tone_set(128, 10, 8);
    if (castles_no >= CASTLES_GOAL) {
        sync_score();
        game_over(2);
        return;
    }
    place_castle();
    draw_castle_at(castle_x, castle_y);
    set_msg(2);
    sync_score();
    header2_cache = -30000;
    draw_header();
    draw_radar();
}

static void play_frame(int input)
{
    int i, j, fire, move_enemy, nx, ny, radar_tick;
    /* nave: quatro direcoes */
    nx = player_x;
    ny = player_y;
    if (control_joystick_mode) {
        if (input & MOVE_UP) { ny -= 2; face_dx = 0; face_dy = -1; }
        if (input & MOVE_DOWN) { ny += 2; face_dx = 0; face_dy = 1; }
        if (input & MOVE_LEFT) { nx -= 2; face_dx = -1; face_dy = 0; }
        if (input & MOVE_RIGHT) { nx += 2; face_dx = 1; face_dy = 0; }
        fire = input_fire_joy;
    } else {
        if (held_a) { ny -= 2; face_dx = 0; face_dy = -1; }
        if (held_z) { ny += 2; face_dx = 0; face_dy = 1; }
        if (held_o) { nx -= 2; face_dx = -1; face_dy = 0; }
        if (held_p) { nx += 2; face_dx = 1; face_dy = 0; }
        fire = held_m;
    }
    if (nx < 2) nx = 2;
    if (nx > 108) nx = 108;
    if (ny < 24) ny = 24;
    if (ny > 152) ny = 152;
    if (!ship_blocked(nx, ny)) {
        player_x = nx;
        player_y = ny;
    } else if (!ship_blocked(nx, player_y)) {
        player_x = nx;
    } else if (!ship_blocked(player_x, ny)) {
        player_y = ny;
    }
    if (player_x != ship_drawn_x || player_y != ship_drawn_y) {
        erase_box(ship_drawn_x, ship_drawn_y, 20, 13);
        draw_ship_at(player_x, player_y);
        ship_drawn_x = player_x;
        ship_drawn_y = player_y;
    }
    /* castelo alcancado */
    if (castle_alive &&
        overlap(player_x, player_y, 19, 12,
                castle_x, castle_y, 16, 16)) {
        collect_castle();
        if (game_state != 2)
            return;
        draw_ship_at(player_x, player_y);
    }
    /* laser na direcao encarada */
    if (fire_cool > 0) fire_cool--;
    if (fire && fire_cool == 0) {
        for (i = 0; i < MAX_BULLET; i++)
            if (!bu_alive[i]) {
                bu_alive[i] = 1;
                bu_vx[i] = face_dx * 4;
                bu_vy[i] = face_dy * 4;
                bu_x[i] = player_x + 8 + face_dx * 10;
                bu_y[i] = player_y + 5 + face_dy * 8;
                bu_dx[i] = bu_x[i];
                bu_dy[i] = bu_y[i];
                if (face_dx != 0)
                    box_log(bu_x[i], bu_y[i], 7, 2, COL_LASER);
                else
                    box_log(bu_x[i], bu_y[i], 2, 7, COL_LASER);
                shots_no++;
                fire_cool = 9;
                tone_set(160, 7, 4);
                break;
            }
    }
    for (i = 0; i < MAX_BULLET; i++)
        if (bu_alive[i]) {
            erase_box(bu_dx[i], bu_dy[i], 8, 8);
            bu_x[i] += bu_vx[i];
            bu_y[i] += bu_vy[i];
            if (bu_x[i] < 1 || bu_x[i] > 122 ||
                bu_y[i] < 21 || bu_y[i] > 164) {
                bu_alive[i] = 0;
            } else {
                if (bu_vx[i] != 0)
                    box_log(bu_x[i], bu_y[i], 7, 2, COL_LASER);
                else
                    box_log(bu_x[i], bu_y[i], 2, 7, COL_LASER);
                bu_dx[i] = bu_x[i];
                bu_dy[i] = bu_y[i];
            }
        }
    /* surgimento */
    if (spawn_timer > 0) spawn_timer--;
    else {
        spawn_enemy(0);
        spawn_timer = 150 - skill_mode * 25 - castles_no * 6;
        if (spawn_timer < 55) spawn_timer = 55;
    }
    if (fuel_timer > 0) fuel_timer--;
    else if (!fuel_alive) {
        fuel_alive = 1;
        fuel_x = 10 + (int)(rnd() % 100U);
        fuel_y = 30 + (int)(rnd() % 110U);
        draw_fuel_at(fuel_x, fuel_y);
        fuel_timer = 500;
    }
    /* inimigos: guardioes perseguem, meteoros derivam */
    move_enemy = 1;
    if (skill_mode == 1 && (frame_no & 1)) move_enemy = 0;
    for (i = 0; i < MAX_ENEMY; i++)
        if (en_alive[i] && move_enemy &&
            ((frame_no + i) & 1) == 0) {
            erase_box(en_dx[i], en_dy[i], 15, 13);
            if (en_type[i] == 0) {
                en_x[i] -= 1;
                if (skill_mode == 3) en_x[i] -= 1;
                if (en_x[i] < 2) {
                    en_alive[i] = 0;
                    continue;
                }
            } else {
                if (en_x[i] < player_x) en_x[i] += 1;
                else if (en_x[i] > player_x) en_x[i] -= 1;
                if (en_y[i] < player_y) en_y[i] += 1;
                else if (en_y[i] > player_y) en_y[i] -= 1;
            }
            draw_enemy_at(en_type[i], en_x[i], en_y[i]);
            en_dx[i] = en_x[i];
            en_dy[i] = en_y[i];
        }
    /* tiro dos guardioes, na direcao da nave */
    for (i = 0; i < MAX_ENEMY; i++)
        if (en_alive[i] && en_type[i] == 1) {
            if (en_shot[i] > 0) en_shot[i]--;
            else {
                en_shot[i] = 110 + (int)(rnd() % 70U);
                for (j = 0; j < MAX_EBULLET; j++)
                    if (!eb_alive[j]) {
                        eb_alive[j] = 1;
                        eb_x[j] = en_x[i] + 5;
                        eb_y[j] = en_y[i] + 5;
                        eb_vx[j] = 0;
                        eb_vy[j] = 0;
                        if (player_x + 8 > en_x[i] + 14)
                            eb_vx[j] = 3;
                        else if (player_x + 19 < en_x[i])
                            eb_vx[j] = -3;
                        if (player_y > en_y[i] + 16)
                            eb_vy[j] = 3;
                        else if (player_y + 12 < en_y[i] - 4)
                            eb_vy[j] = -3;
                        if (eb_vx[j] == 0 && eb_vy[j] == 0)
                            eb_vx[j] = -3;
                        eb_dx[j] = eb_x[j];
                        eb_dy[j] = eb_y[j];
                        box_log(eb_x[j], eb_y[j], 4, 3,
                                COL_ENEMY);
                        break;
                    }
            }
        }
    for (i = 0; i < MAX_EBULLET; i++)
        if (eb_alive[i]) {
            erase_box(eb_dx[i], eb_dy[i], 6, 6);
            eb_x[i] += eb_vx[i];
            eb_y[i] += eb_vy[i];
            if (eb_x[i] < 1 || eb_x[i] > 124 ||
                eb_y[i] < 21 || eb_y[i] > 164) {
                eb_alive[i] = 0;
            } else {
                box_log(eb_x[i], eb_y[i], 4, 3, COL_ENEMY);
                eb_dx[i] = eb_x[i];
                eb_dy[i] = eb_y[i];
            }
        }
    /* laser x inimigo */
    for (i = 0; i < MAX_BULLET; i++)
        if (bu_alive[i])
            for (j = 0; j < MAX_ENEMY; j++)
                if (en_alive[j] &&
                    overlap(bu_x[i], bu_y[i], 7, 7,
                            en_x[j], en_y[j], 14, 12)) {
                    erase_box(bu_dx[i], bu_dy[i], 8, 8);
                    bu_alive[i] = 0;
                    en_hp[j]--;
                    if (en_hp[j] <= 0)
                        kill_enemy(j, 1);
                    else
                        tone_set(220, 8, 4);
                    break;
                }
    /* colisoes com a nave */
    for (i = 0; i < MAX_ENEMY; i++)
        if (en_alive[i] &&
            overlap(player_x, player_y, 19, 12,
                    en_x[i], en_y[i], 14, 12)) {
            kill_enemy(i, 0);
            die();
            return;
        }
    for (i = 0; i < MAX_EBULLET; i++)
        if (eb_alive[i] &&
            overlap(player_x, player_y, 19, 12,
                    eb_x[i], eb_y[i], 4, 3)) {
            erase_box(eb_dx[i], eb_dy[i], 6, 6);
            eb_alive[i] = 0;
            die();
            return;
        }
    if (fuel_alive &&
        overlap(player_x, player_y, 19, 12,
                fuel_x, fuel_y, 12, 12)) {
        erase_box(fuel_x, fuel_y, 13, 13);
        fuel_alive = 0;
        energy += 25;
        if (energy > 99) energy = 99;
        score += 15;
        set_msg(4);
        tone_set(128, 9, 6);
        sync_score();
        draw_header();
    }
    /* energia drena */
    drain_timer++;
    if (drain_timer >= 12) {
        drain_timer = 0;
        energy--;
        sync_score();
        draw_header();
        if (energy <= 0) {
            energy = 0;
            die();
            return;
        }
    }
    radar_tick = frame_no % 20;
    if (radar_tick == 0)
        draw_radar();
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
    round_no = 7801;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    lives = 3;
    level_no = 0;
    castles_no = 0;
    player_x = 10;
    player_y = 88;
    face_dx = 1;
    face_dy = 0;
    energy = ENERGY_START;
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
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                play_frame(input);
        } else if (game_state == 4) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                death_timer--;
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
                if (death_timer <= 0) {
                    if (lives > 0)
                        respawn();
                    else
                        game_over(1);
                }
            }
        }
        frame_wait();
    }
    return 0;
}
