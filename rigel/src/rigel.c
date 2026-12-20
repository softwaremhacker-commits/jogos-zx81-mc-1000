/*
 * RIGEL ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era The Legend of
 * Zelda: Breath of the Wild, mas nao ha edicao
 * ZX81: e um jogo de 2017 da Nintendo para
 * Wii U e Switch. Substituto: Rigel, de
 * Olivier Malinur, publicado pela Ere
 * Informatique em novembro de 1984 para o
 * ZX81 16K e ainda nao convertido neste
 * conjunto: com uma nave armada, patrulhar o
 * planeta, destruir bases piratas em combates
 * de reflexo, implantar bases pre-fabricadas
 * que reparam e chamam ataques aereos, e
 * recrutar tripulacao nas zonas habitadas;
 * vencer ao destruir 14 bases. Mapa e
 * desenhos proprios, recriacao original das
 * regras publicas, sem ROM, codigo ou arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 76, conjunto ZX 81 - MC 1000. Modo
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
/* CG6: fundo verde, Zac-Man/pontos amarelos,
 * paredes azuis, fantasmas vermelhos */
#define C_BG      0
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
    ld      (hl), 0x00  /* fundo verde CG6 */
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
    static const unsigned char latch[10] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE,
         0xFB, 0xFB};
    static const unsigned char mask[10] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x01, 0x04};
    static const char chars[10] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         'B', 'R'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 10; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 10; i++)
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
    if (!control_joystick_mode) {
        /* P O A S K L seguradas (cerco e ajuste) */
        static const unsigned char latch[6] =
            {0xFE, 0x7F, 0xFD, 0xF7, 0xF7, 0xEF};
        static const unsigned char mask[6] =
            {0x04, 0x02, 0x01, 0x04, 0x02, 0x02};
        int *held[6];
        int i;
        held[0] = &held_p;
        held[1] = &held_o;
        held[2] = &held_a;
        held[3] = &held_s;
        held[4] = &held_k;
        held[5] = &held_l;
        for (i = 0; i < 6; i++)
            if (scan_line(latch[i]) & mask[i])
                *held[i] = 1;
        if (scan_line(0xDF) & 0x02)
            input_fire_key = 1;           /* M */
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






/* ---------------- o jogo: Rigel ----------------
 * Nave armada patrulha o planeta: destruir
 * 14 bases piratas vence. Entrar numa base
 * (ou ser alcancado pela patrulha) abre o
 * combate de reflexo: atirar quando a linha
 * de mira passa pela linha do alvo, 3 acertos
 * com municao limitada; errar custa
 * tripulacao (a vida da nave) e pode avariar
 * o canhao (8 tiros por combate ate reparar).
 * Bases pre-fabricadas implantadas reparam de
 * graca e chamam ataque aereo para o sul;
 * zonas habitadas recrutam tripulacao.
 * Mapa proprio 16x14, 21 bases piratas. */
#if defined(SG6)
#define COL_PLAIN 4
#define COL_MOUNT 2
#define COL_LAKE  2
#define COL_CITY  1
#define COL_HQ    1
#define COL_PIR   3
#define COL_SHIP  1
#define COL_DARK  4
#define COL_MARK  1
#elif defined(MONO)
#define COL_PLAIN 1
#define COL_MOUNT 0
#define COL_LAKE  0
#define COL_CITY  0
#define COL_HQ    0
#define COL_PIR   0
#define COL_SHIP  0
#define COL_DARK  1
#define COL_MARK  1
#else
#define COL_PLAIN 0
#define COL_MOUNT 2
#define COL_LAKE  2
#define COL_CITY  1
#define COL_HQ    1
#define COL_PIR   3
#define COL_SHIP  1
#define COL_DARK  0
#define COL_MARK  1
#endif

static const char *const map0[14] = {
    "^^....~~....^^..",
    ".H..c....+....^.",
    "....+....~~..+..",
    "..^....+....c...",
    ".~~..+....^...+.",
    "....c....+......",
    "....+..^^....+..",
    ".+......~~..c...",
    "....^...+....+..",
    "..c....+....~~..",
    "....+......+....",
    ".+....^^....+...",
    "....+....c....+.",
    "..^....+....+..."
};

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int ghost_x[3], ghost_y[3];
static unsigned char cells[14][16];
static int prev_x, prev_y, patrol_tick, move_cd;
static int crew_max, ammo_max, pref_left, raids_left;
static int gun_ok, combat_kind, combat_hits, ammo;
static int sweep_row, sweep_tick, prev_fire, tgt_row;
static int header_cache, msg_cache, seed_no;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static void cell_box(int cx, int cy, int ox, int oy,
                     int w, int h, unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h / 5;
    if (eh < 1) eh = 1;
    rect_el(cx * 4 + (ox >> 1), 8 + cy * 2 + oy / 5,
            ew, eh, c);
#else
    rect(cx * 8 + ox, 20 + cy * 10 + oy, w, h, c);
#endif
}

static void draw_cell_base(int cx, int cy)
{
    unsigned char t = cells[cy][cx];
#ifdef SG6
    rect_el(cx * 4, 8 + cy * 2, 4, 2, COL_PLAIN);
    if (t == '^')
        rect_el(cx * 4 + 1, 8 + cy * 2, 2, 2, COL_MOUNT);
    else if (t == '~')
        rect_el(cx * 4, 9 + cy * 2, 4, 1, COL_LAKE);
    else if (t == 'c') {
        rect_el(cx * 4 + 1, 8 + cy * 2, 1, 2, COL_CITY);
        rect_el(cx * 4 + 3, 9 + cy * 2, 1, 1, COL_CITY);
    } else if (t == 'H' || t == 'B') {
        /* cor por byte (2 elementos): metades */
        rect_el(cx * 4, 8 + cy * 2, 2, 2, COL_HQ);
        rect_el(cx * 4 + 2, 8 + cy * 2, 2, 2, COL_MOUNT);
    } else if (t == '+') {
        rect_el(cx * 4, 8 + cy * 2, 2, 2, COL_PIR);
        rect_el(cx * 4 + 2, 8 + cy * 2, 2, 2, COL_MARK);
    }
    return;
#endif
    cell_box(cx, cy, 0, 0, 8, 10, COL_PLAIN);
    if (t == '^') {
        cell_box(cx, cy, 3, 1, 2, 2, COL_MOUNT);
        cell_box(cx, cy, 2, 3, 4, 2, COL_MOUNT);
        cell_box(cx, cy, 1, 5, 6, 3, COL_MOUNT);
    } else if (t == '~') {
        cell_box(cx, cy, 0, 2, 8, 2, COL_LAKE);
        cell_box(cx, cy, 0, 6, 8, 2, COL_LAKE);
    } else if (t == 'c') {
        cell_box(cx, cy, 1, 4, 2, 5, COL_CITY);
        cell_box(cx, cy, 4, 2, 2, 7, COL_CITY);
        cell_box(cx, cy, 6, 5, 1, 4, COL_CITY);
    } else if (t == 'H' || t == 'B') {
        cell_box(cx, cy, 1, 1, 6, 8, COL_HQ);
        cell_box(cx, cy, 2, 2, 1, 6, COL_DARK);
        cell_box(cx, cy, 5, 2, 1, 6, COL_DARK);
        cell_box(cx, cy, 2, 4, 4, 2, COL_DARK);
    } else if (t == '+') {
        cell_box(cx, cy, 1, 1, 6, 8, COL_PIR);
        cell_box(cx, cy, 3, 2, 2, 6, COL_MARK);
        cell_box(cx, cy, 2, 4, 4, 2, COL_MARK);
    }
}

static void draw_ship(int cx, int cy, unsigned char body)
{
#ifdef SG6
    rect_el(cx * 4, 8 + cy * 2, 4, 1, body);
    rect_el(cx * 4 + 2, 9 + cy * 2, 2, 1, body);
    return;
#endif
    cell_box(cx, cy, 3, 0, 2, 10, body);
    cell_box(cx, cy, 1, 6, 6, 2, body);
    cell_box(cx, cy, 3, 3, 2, 2, COL_DARK);
}

static void draw_sprites(void)
{
    draw_ship(ghost_x[0], ghost_y[0], COL_PIR);
    draw_ship(player_x, player_y, COL_SHIP);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = hits_no;
    target_x = tgt_row;
    time_left = ammo;
    ghost_x[1] = sweep_row;
    ghost_y[1] = tgt_row;
    ghost_x[2] = combat_hits;
    ghost_y[2] = pref_left;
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
    int code = (int)score * 3 + lives * 101 +
               hits_no * 7 + pref_left * 13 +
               raids_left * 17 + ammo * 19 +
               combat_hits * 23 + game_state * 29;
    if (code == header_cache)
        return;
    header_cache = code;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " BASE", hits_no);
    scat(buf, "/14");
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TRIP", lives);
    pair(buf, " PREF", pref_left);
    pair(buf, " R", raids_left);
    text_at(4, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " BASES ", hits_no);
    scat(buf, "/14");
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TRIP ", lives);
    pair(buf, " PREF ", pref_left);
    pair(buf, " RAIDE ", raids_left);
    if (!gun_ok)
        scat(buf, " KO");
    small_text_at(11, buf, C_ACC);
#endif
}

static void draw_msg(void)
{
    const char *s;
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
#ifdef SG6
    if (msg_id == 2) s = "BASE PIRATA!";
    else if (msg_id == 3) s = "PATRULHA!";
    else if (msg_id == 4) s = "BASE PRONTA!";
    else if (msg_id == 5) s = "ATAQUE AEREO!";
    else if (msg_id == 6) s = "REPARADO!";
    else if (msg_id == 7) s = "RECRUTAS!";
    else if (msg_id == 8) s = "ACERTOU!";
    else if (msg_id == 9) s = "ERROU!";
    else s = "DESTRUA 14!";
#else
    if (msg_id == 2) s = "BASE PIRATA! ATIRE NA LINHA!";
    else if (msg_id == 3) s = "PATRULHA PIRATA! ATIRE!";
    else if (msg_id == 4) s = "BASE PRE-FABRICADA IMPLANTADA!";
    else if (msg_id == 5) s = "ATAQUE AEREO PARA O SUL!";
    else if (msg_id == 6) s = "NAVE REPARADA!";
    else if (msg_id == 7) s = "RECRUTAS A BORDO!";
    else if (msg_id == 8) s = "ACERTOU O ALVO!";
    else if (msg_id == 9) s = "ERROU! TRIPULACAO FERIDA!";
    else s = "DESTRUA 14 BASES PIRATAS!";
#endif
#ifdef SG6
    text_at(44, s, C_ACC);
#else
    small_text_at(182, s, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_field(void)
{
    int x, y;
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    for (y = 0; y < 14; y++)
        for (x = 0; x < 16; x++)
            draw_cell_base(x, y);
    draw_sprites();
    sync_score();
    draw_header();
    draw_msg();
#ifndef SG6
    small_text_at(164, "B BASE  R RAIDE  M ACAO", C_TXT);
#endif
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 1, COL_MOUNT);
    for (i = 0; i < 4; i++) {
        rect_el(4 + i * 16, 3, 6, 3, COL_PIR);
        rect_el(6 + i * 16, 3, 2, 3, COL_MARK);
    }
    rect_el(28, 1, 8, 3, COL_SHIP);
    rect_el(24, 4, 16, 1, COL_SHIP);
#else
    rect(0, 0, 128, 10, COL_MOUNT);
    for (i = 0; i < 4; i++) {
        rect(8 + i * 32, 34, 16, 16, COL_PIR);
        rect(14 + i * 32, 36, 4, 12, COL_MARK);
        rect(10 + i * 32, 40, 12, 4, COL_MARK);
    }
    rect(58, 14, 12, 24, COL_SHIP);
    rect(48, 30, 32, 6, COL_SHIP);
    rect(62, 20, 4, 6, COL_DARK);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {"RIGEL",
        "ZX81 1984", "BASES PIRATAS +",
        "A KIT H AJUDA", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "KIT", skill_mode);
    if (skill_mode == 1) scat(buf, " EQUILIBRIO");
    else if (skill_mode == 2) scat(buf, " BLINDAGEM");
    else scat(buf, " ARTILHARIA");
#ifdef SG6
    text_at(40, buf, C_ACC);
    mini_text(4, 8, "MARCELO COELHO", C_TXT);
    mini_text(22, 12, "SILVA", C_TXT);
    text_at(44, "PREPARADO POR", C_TXT);
#else
    small_text_at(162, buf, C_ACC);
    small_text_at(172, "PREPARADO POR", C_TXT);
    small_text_at(182, "MARCELO COELHO SILVA", C_TXT);
#endif
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "BASES PIRATAS", "BASE + E PIRATA",
        "ATIRE NA LINHA", "3 ACERTOS VENCEM",
        "ERRAR FERE TRIP", "B IMPLANTA BASE",
        "R RAIDE AO SUL", "CIDADE RECRUTA",
        "QG REPARA NAVE", "A/L O/P K/S",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, end_reason == 2 ? "VITORIA!" : "FIM DE JOGO",
               C_ACC);
    panel_line(5, end_reason == 2 ? "RIGEL LIVRE" :
               "SEM TRIPULACAO", C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "BASES ", hits_no);
    pair(buf, " TIROS ", shots_no);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TRIP ", lives);
    panel_line(8, buf, C_ACC);
    panel_line(9, "M TITULO", C_TXT);
#ifdef SG6
    mini_text(4, 8, "MARCELO COELHO", C_TXT);
    mini_text(22, 12, "SILVA", C_TXT);
    text_at(44, "PREPARADO POR", C_TXT);
#else
    small_text_at(172, "PREPARADO POR", C_TXT);
    small_text_at(182, "MARCELO COELHO SILVA", C_TXT);
#endif
}

static void setup_game(void)
{
    int x, y;
    games++;
    seed_no = 12345 + frame_no * 97 + games * 7919;
    rng_state = (unsigned int)seed_no;
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    level_no = skill_mode;
    if (skill_mode == 2) {
        crew_max = 40; ammo_max = 12; pref_left = 2;
    } else if (skill_mode == 3) {
        crew_max = 24; ammo_max = 20; pref_left = 3;
    } else {
        crew_max = 30; ammo_max = 15; pref_left = 2;
    }
    lives = crew_max;
    raids_left = 3;
    gun_ok = 1;
    ammo = ammo_max;
    combat_hits = 0;
    combat_kind = 0;
    sweep_row = 0;
    tgt_row = 3;
    msg_id = 1;
    game_state = 2;
    player_x = 1;
    player_y = 1;
    prev_x = 1;
    prev_y = 1;
    ghost_x[0] = 14;
    ghost_y[0] = 12;
    patrol_tick = 0;
    move_cd = 0;
    prev_fire = 1;
    for (y = 0; y < 14; y++)
        for (x = 0; x < 16; x++)
            cells[y][x] = (unsigned char)map0[y][x];
    draw_field();
    sfx_flag();
}

static void game_over(int win)
{
    end_reason = win ? 2 : 1;
    if (win)
        score += (unsigned int)(lives * 10);
    game_state = 5;
    sync_score();
    draw_game_over();
    if (win)
        sfx_fanfare();
    else
        sfx_boom();
}

/* ---------- combate de reflexo ---------- */
static int lane_y(int row)
{
#ifdef SG6
    return 12 + row * 4;
#else
    return 36 + row * 16;
#endif
}

static void draw_lane(int row, int sweep)
{
#ifdef SG6
    rect_el(0, lane_y(row), 64, 3, C_BG);
    if (row == tgt_row) {
        rect_el(48, lane_y(row), 10, 3, COL_PIR);
        rect_el(52, lane_y(row), 2, 3, COL_MARK);
    }
    rect_el(2, lane_y(row) + 1, 8, 1,
            sweep ? COL_SHIP : C_BG);
    if (sweep)
        rect_el(10, lane_y(row) + 1, 38, 1, COL_SHIP);
#else
    rect(0, lane_y(row), 128, 14, C_BG);
    if (row == tgt_row) {
        rect(96, lane_y(row) + 2, 24, 10, COL_PIR);
        rect(106, lane_y(row) + 3, 4, 8, COL_MARK);
        rect(100, lane_y(row) + 5, 16, 4, COL_MARK);
    }
    rect(2, lane_y(row) + 5, 14, 4,
         sweep ? COL_SHIP : C_BG);
    if (sweep)
        rect(16, lane_y(row) + 6, 80, 2, COL_SHIP);
#endif
}

static void draw_combat(void)
{
    int r;
    char buf[40];
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    draw_header();
    for (r = 0; r < 8; r++)
        draw_lane(r, r == sweep_row);
    buf[0] = 0;
#ifdef SG6
    pair(buf, "MUN", ammo);
    pair(buf, " ACERT", combat_hits);
#else
    pair(buf, "MUNICAO ", ammo);
    pair(buf, " ACERTOS ", combat_hits);
#endif
    scat(buf, "/3");
#ifdef SG6
    text_at(40, buf, C_TXT);
#else
    small_text_at(166, buf, C_TXT);
#endif
    draw_msg();
}

static void start_combat(int kind)
{
    combat_kind = kind;
    combat_hits = 0;
    ammo = gun_ok ? ammo_max : 8;
    sweep_row = 0;
    sweep_tick = 0;
    tgt_row = 1 + (int)(rnd() & 7U);
    if (tgt_row > 7) tgt_row = 7;
    game_state = 3;
    prev_fire = 1;
    set_msg(kind == 1 ? 2 : 3);
    draw_combat();
    sfx_bad();
}

static void end_combat(int win)
{
    if (win) {
        score += 100;
        if (combat_kind == 1) {
            cells[player_y][player_x] = '.';
            hits_no++;
        } else {
            ghost_x[0] = 14;
            ghost_y[0] = 12;
            score += 50;
        }
        sfx_fanfare();
    } else {
        deaths++;
        lives -= 4;
        player_x = prev_x;
        player_y = prev_y;
        sfx_boom();
    }
    combat_kind = 0;
    if (lives <= 0) {
        lives = 0;
        game_over(0);
        return;
    }
    if (hits_no >= 14) {
        game_over(1);
        return;
    }
    game_state = 2;
    msg_id = 1;
    prev_fire = 1;
    draw_field();
}

static void combat_fire(void)
{
    int d;
    if (ammo <= 0)
        return;
    ammo--;
    shots_no++;
    d = sweep_row - tgt_row;
    if (d < 0) d = -d;
    if (d <= 1) {
        combat_hits++;
        score += 10;
        set_msg(8);
        sfx_ok();
        if (combat_hits >= 3) {
            end_combat(1);
            return;
        }
        draw_lane(tgt_row, tgt_row == sweep_row);
        tgt_row = (int)(rnd() & 7U);
        draw_lane(tgt_row, tgt_row == sweep_row);
    } else {
        lives--;
        set_msg(9);
        sfx_bad();
        if (gun_ok && (rnd() & 3U) == 0)
            gun_ok = 0;
        if (lives <= 0) {
            lives = 0;
            game_over(0);
            return;
        }
    }
    header_cache = -30000;
    draw_combat();
    if (ammo <= 0)
        end_combat(0);
}

static void combat_frame(int fire)
{
    sweep_tick++;
    if (sweep_tick >= 5) {
        sweep_tick = 0;
        draw_lane(sweep_row, 0);
        sweep_row++;
        if (sweep_row > 7) sweep_row = 0;
        draw_lane(sweep_row, 1);
    }
    if (fire && !prev_fire)
        combat_fire();
    prev_fire = fire;
    sync_score();
}

/* ---------- mapa ---------- */
static void erase_sprites(void)
{
    draw_cell_base(player_x, player_y);
    draw_cell_base(ghost_x[0], ghost_y[0]);
}

static void enter_cell(void)
{
    unsigned char t = cells[player_y][player_x];
    if (t == '+') {
        start_combat(1);
        return;
    }
    if (t == 'c') {
        cells[player_y][player_x] = '.';
        lives += 4;
        if (lives > crew_max) lives = crew_max;
        score += 20;
        set_msg(7);
        sfx_flag();
        draw_cell_base(player_x, player_y);
        draw_sprites();
    } else if (t == 'H' || t == 'B') {
        if (!gun_ok) {
            gun_ok = 1;
            set_msg(6);
            sfx_flag();
        }
        ammo = ammo_max;
    }
    header_cache = -30000;
    draw_header();
}

static void move_patrol(void)
{
    int dx, dy;
    dx = player_x - ghost_x[0];
    dy = player_y - ghost_y[0];
    if (dx == 0 && dy == 0)
        return;
    erase_sprites();
    if (dx != 0 && (dy == 0 || (rnd() & 1U))) {
        ghost_x[0] += dx > 0 ? 1 : -1;
    } else {
        ghost_y[0] += dy > 0 ? 1 : -1;
    }
    draw_sprites();
    if (ghost_x[0] == player_x && ghost_y[0] == player_y)
        start_combat(2);
}

static void try_move(int dx, int dy)
{
    int nx, ny;
    nx = player_x + dx;
    ny = player_y + dy;
    if (nx < 0 || nx > 15 || ny < 0 || ny > 13)
        return;
    prev_x = player_x;
    prev_y = player_y;
    erase_sprites();
    player_x = nx;
    player_y = ny;
    draw_sprites();
    if (ghost_x[0] == player_x && ghost_y[0] == player_y) {
        start_combat(2);
        return;
    }
    enter_cell();
}

static void deploy_base(void)
{
    unsigned char t = cells[player_y][player_x];
    if (pref_left <= 0 || t == 'H' || t == 'B' || t == '+') {
        sfx_bad();
        return;
    }
    pref_left--;
    cells[player_y][player_x] = 'B';
    gun_ok = 1;
    ammo = ammo_max;
    score += 30;
    set_msg(4);
    sfx_flag();
    draw_cell_base(player_x, player_y);
    draw_sprites();
    header_cache = -30000;
    draw_header();
    sync_score();
}

static void air_raid(void)
{
    unsigned char t = cells[player_y][player_x];
    int x, y, killed;
    if (raids_left <= 0 || (t != 'H' && t != 'B')) {
        sfx_bad();
        return;
    }
    raids_left--;
    killed = 0;
    for (y = player_y + 1; y < 14 && killed < 3; y++)
        for (x = player_x - 1; x <= player_x + 1; x++) {
            if (x < 0 || x > 15 || killed >= 3)
                continue;
            if (cells[y][x] == '+') {
                cells[y][x] = '.';
                killed++;
                hits_no++;
                score += 100;
                draw_cell_base(x, y);
            }
        }
    set_msg(5);
    sfx_boom();
    draw_sprites();
    header_cache = -30000;
    draw_header();
    sync_score();
    if (hits_no >= 14)
        game_over(1);
}

static void play_frame(int input, int fire)
{
    int dx, dy;
    dx = 0;
    dy = 0;
    if (!control_joystick_mode) {
        if (held_a || held_o) dx = -1;
        if (held_l || held_p) dx = 1;
        if (held_k) dy = -1;
        if (held_s) dy = 1;
    } else {
        if (input & MOVE_LEFT) dx = -1;
        if (input & MOVE_RIGHT) dx = 1;
        if (input & MOVE_UP) dy = -1;
        if (input & MOVE_DOWN) dy = 1;
    }
    if (move_cd > 0)
        move_cd--;
    if ((dx != 0 || dy != 0) && move_cd == 0) {
        move_cd = 7;
        if (dx != 0)
            try_move(dx, 0);
        else
            try_move(0, dy);
        if (game_state != 2)
            return;
    }
    patrol_tick++;
    if (patrol_tick >= 90) {
        patrol_tick = 0;
        move_patrol();
        if (game_state != 2)
            return;
    }
    if (fire && !prev_fire) {
        unsigned char t = cells[player_y][player_x];
        if (t == 'H' || t == 'B')
            air_raid();
        else
            deploy_base();
    }
    prev_fire = fire;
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
    round_no = 7601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    seed_no = 24680;
    lives = 30;
    level_no = 1;
    game_state = 0;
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
        int input, fire;
        poll_input();
        input = read_input();
        frame_no++;
        fire = control_joystick_mode ? input_fire_joy
                                     : input_fire_key;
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
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'B') {
                deploy_base();
                prev_fire = fire;
            } else if (ev_char == 'R') {
                air_raid();
                prev_fire = fire;
            } else
                play_frame(input, fire);
        } else if (game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else
                combat_frame(fire);
        }
        frame_wait();
    }
    return 0;
}
