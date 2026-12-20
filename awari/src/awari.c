/*
 * AWARI ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era The Witcher 3:
 * Wild Hunt, mas nao ha edicao ZX81 (2015,
 * CD Projekt Red, Windows/PS4/Xbox One e
 * depois Switch/PS5/Xbox Series). Substituto:
 * Awari, confirmado para ZX81 16K (Cassette
 * Two de Michael Orwin, 1981/82; tambem
 * Understanding Ltd): tigelas 1-6 do jogador,
 * casa 7 a direita, tigelas 8-13 do ZX81,
 * casa 14 a esquerda, semear anti-horario.
 * Regras publicas do Awari/mancala de casa:
 * 4 feijoes por tigela, incluir a propria
 * casa, pular a do adversario, ultimo na casa
 * joga de novo, ultimo em tigela propria vazia
 * captura a oposta, fileira vazia encerra e o
 * resto vai p/ a casa do dono; mais na casa
 * vence. Ainda nao convertido neste conjunto.
 * Recriacao original, sem ROM/codigo/arte.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 67, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz AY reg7
 * reescrito, desenho incremental, Q=baixo do
 * joystick 1, quem comeca escolhe teclado/
 * joystick. CG6 $98, RG6 -DMONO $9E, SG6
 * -DSG6 $60 (A/S global, placar em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de comparacoes booleanas.
 */

#define MOVE_UP    8
#define MOVE_FIRE  16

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
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     2
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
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
#else
/* CG6: agua azul, rocha verde, submersivel
 * e tesouro amarelos, tubarao/mina vermelhos */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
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






/* ---------------- o jogo: Awari ----------------
 * 14 tigelas: 1-6 do jogador (fileira de baixo),
 * casa 7 a direita; 8-13 do ZX81 (fileira de
 * cima, da direita p/ a esquerda) e casa 14 a
 * esquerda. 4 feijoes em cada tigela (48).
 * Escolha uma tigela sua nao vazia e semeie um
 * feijao por tigela, anti-horario, incluindo a
 * sua casa e pulando a casa do adversario.
 * Ultimo feijao na sua casa: joga de novo.
 * Ultimo feijao em tigela sua vazia: captura
 * esse feijao e os da tigela oposta p/ a casa.
 * Fileira vazia encerra: o resto vai p/ a casa
 * do dono da fileira. Mais feijoes na casa
 * vence (25 garante; 24x24 empata). Vencer a
 * partida avanca a rodada (CPU mais forte);
 * vencer a rodada 3 e o campeonato; perder
 * custa 1 vida (3 vidas). */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, speed, want_dir;
int dots_left, dots_eaten, ghosts_eaten, deaths;
int boosts, frightened, chain, end_reason;
int air_left, torp_x, torp_y, torp_dir, torp_on;
int bomb_x, bomb_y, bomb_on;
int dist_no, scroll_timer;
int bowls[14];
int cursor_pit, turn_cpu, captures_no, extra_no;
int cpu_last, base_score, match_no;
static int prev_dirs, prev_fire, header_cache, msg_cache;
int prev_fire_key;
static unsigned int rng_state;
#if defined(SG6)
#define C_PEG 1
#define C_BG2 4
#define C_BASE 2
#define C_CURSOR 3
#define C_PIT 0
#define C_STONE 1
#elif defined(MONO)
#define C_PEG 0
#define C_BG2 1
#define C_BASE 0
#define C_CURSOR 0
#define C_PIT 1
#define C_STONE 0
#else
#define C_PEG 1
#define C_BG2 2
#define C_BASE 0
#define C_CURSOR 3
#define C_PIT 1
#define C_STONE 3
#endif
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static void sync_score(void){score=(unsigned int)(base_score+bowls[6]*10);if(score>hi_score)hi_score=score;level_no=round_no;player_x=cursor_pit;dots_left=bowls[13];air_left=48-bowls[6]-bowls[13];*(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void rect_log(int x,int y,int w,int h,unsigned char c){
#ifdef SG6
 int ew=(w+1)/2,eh=(h+3)/4;if(ew<1)ew=1;if(eh<1)eh=1;rect_el(x/2,y/4,ew,eh,c);
#else
 rect(x,y,w,h,c);
#endif
}
static void draw_header(void){char buf[48];int code=(int)score+lives*31+round_no*101+bowls[6]*13+bowls[13]*17+turn_cpu*7;if(code==header_cache)return;header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"P",(int)score);pair(buf," V",lives);pair(buf," C",bowls[6]);pair(buf,"/",bowls[13]);text_at(1,buf,C_TXT);
#else
 pair(buf,"PTS ",(int)score);pair(buf," ROD ",round_no);pair(buf,"/3 VIDAS ",lives);small_text_at(2,buf,C_TXT);buf[0]=0;pair(buf,"SUA CASA ",bowls[6]);pair(buf," ZX81 ",bowls[13]);pair(buf," RESTAM ",air_left);small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){const char*s;if(msg_id==msg_cache)return;msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="SUA VEZ";else if(msg_id==2)s="JOGA DE NOVO!";else if(msg_id==3)s="CAPTURA!";else if(msg_id==4)s="TIGELA VAZIA";else if(msg_id==5)s="VOCE VENCEU!";else if(msg_id==6)s="ZX81 VENCEU";else if(msg_id==7)s="EMPATE 24X24";else if(msg_id==8)s="ZX81 JOGOU";else if(msg_id==9)s="CAMPEAO AWARI!";else s="ESCOLHA A TIGELA";
#else
 if(msg_id==1)s="SUA VEZ: ESCOLHA A TIGELA";else if(msg_id==2)s="CASA! JOGA DE NOVO";else if(msg_id==3)s="CAPTURA P/ A SUA CASA!";else if(msg_id==4)s="TIGELA VAZIA: OUTRA";else if(msg_id==5)s="PARTIDA VENCIDA!";else if(msg_id==6)s="ZX81 VENCEU A PARTIDA";else if(msg_id==7)s="EMPATE: JOGA DE NOVO";else if(msg_id==8)s="ZX81 SEMEOU";else if(msg_id==9)s="CAMPEAO DO AWARI!";else s="ESCOLHA A TIGELA";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(182,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
/* posicao de desenho da tigela idx 0..13 */
static void bowl_xy(int idx,int*x,int*y,int*w,int*h){
 if(idx==6){*x=112;*y=52;*w=14;*h=74;return;}
 if(idx==13){*x=2;*y=52;*w=14;*h=74;return;}
 if(idx<6){*x=20+idx*15;*y=96;*w=13;*h=32;return;}
 *x=20+(12-idx)*15;*y=36;*w=13;*h=32;
}
static void draw_bowl(int idx){
 int x,y,w,h,i,n;char buf[6];
#ifdef SG6
 {
  int ex,ey,col;
  if(idx==6||idx==13){
   ex=(idx==6)?59:1;ey=12;
   rect_el(ex,ey,4,20,0);rect_el(ex+1,ey+1,2,18,1);
   buf[0]=0;num_to_str(buf,bowls[idx]);
   mini_text(ex,ey+2,buf,4);
   n=bowls[idx];if(n>8)n=8;
   for(i=0;i<n;i++)sg_plot_el(ex+1+(i%2),ey+7+i,4);
   return;
  }
  col=(idx<6)?idx:(12-idx);
  ex=7+col*8;ey=(idx<6)?24:9;
  rect_el(ex,ey,7,8,0);rect_el(ex+1,ey+1,5,6,1);
  if(idx==cpu_last)rect_el(ex,ey,7,1,3);
  buf[0]=0;num_to_str(buf,bowls[idx]);
  mini_text(ex+1,ey+1,buf,4);
  n=bowls[idx];if(n>6)n=6;
  for(i=0;i<n;i++)sg_plot_el(ex+1+(i%3)*2,ey+5+(i/3),4);
  return;
 }
#endif
 bowl_xy(idx,&x,&y,&w,&h);
 rect_log(x,y,w,h,C_BASE);
 rect_log(x+1,y+1,w-2,h-2,C_PIT);
 if(idx==cpu_last&&(idx>=7&&idx<=12))
  rect_log(x,y,w,3,C_CURSOR);
 n=bowls[idx];if(n>12)n=12;
 for(i=0;i<n;i++)
  rect_log(x+2+(i%3)*4,y+12+(i/3)*5,3,3,C_STONE);
 buf[0]=0;num_to_str(buf,bowls[idx]);
#ifdef SG6
 mini_text(x/2+1,y/4+1,buf,C_BG2);
#else
 draw_text_xy(x+2,y+2,buf,C_BG2,1);
#endif
}
static void draw_board(void){
 int i;
 /* faixa do tabuleiro (desenho incremental) */
#ifdef SG6
 memset((void *)(sg_target + 64), 0, 416);
#else
 rect_log(0,24,128,150,C_BG2);
#endif
 for(i=0;i<14;i++)draw_bowl(i);
 /* rotulos: cima 13..8 (da esquerda p/ direita),
  * baixo 1..6, alinhados ao centro de cada tigela */
#ifdef SG6
 mini_text(1,34,"ZX",C_TXT);mini_text(56,34,"VC",C_TXT);
 rect_el(9+cursor_pit*8,33,3,2,C_CURSOR);
#else
 {
  static const char*const top[6]={"13","12","11","10","9","8"};
  static const char*const bot[6]={"1","2","3","4","5","6"};
  int c;
  draw_text_xy(3,132,"ZX",C_TXT,1);
  draw_text_xy(114,132,"VC",C_TXT,1);
  for(c=0;c<6;c++){
   draw_text_xy(23+c*15,82,top[c],C_TXT,1);
   draw_text_xy(25+c*15,132,bot[c],C_TXT,1);
  }
 }
 rect_log(24+cursor_pit*15,144,6,4,C_CURSOR);
 rect_log(26+cursor_pit*15,140,2,4,C_CURSOR);
#endif
}
static void draw_field(void){clear_screen();header_cache=-30000;msg_cache=-1;sync_score();draw_header();draw_board();draw_msg();}
static void draw_scene(void){
 int i;
#ifdef SG6
 for(i=0;i<6;i++){rect_el(8+i*8,3,6,2,0);rect_el(8+i*8,8,6,2,1);}
 rect_el(2,5,4,5,3);rect_el(58,5,4,5,3);
#else
 for(i=0;i<6;i++){rect(20+i*15,36,13,14,C_GHOST);rect(20+i*15,56,13,14,C_TXT);}
 rect(2,42,14,34,C_ACC);rect(112,42,14,34,C_ACC);
#endif
}
static void draw_title(void){static const char*const ls[6]={"AWARI","ZX81","SEMEIE CAPTURE","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();panel_lines(ls,6,4);buf[0]=0;pair(buf,"NIVEL ",skill_mode);if(hi_score>0)pair(buf," REC ",(int)hi_score);panel_line(10,buf,C_ACC);}
static void draw_help(void){static const char*const ls[12]={"AJUDA","TIGELAS 1 A 6 SUAS","CASA 7 A DIREITA","SEMEIE ANTI-HORARIO","INCLUA A SUA CASA","PULE A CASA DELE","ULTIMO NA CASA","JOGA DE NOVO","VAZIA SUA CAPTURA","A OPOSTA P/ CASA","MAIS NA CASA VENCE","A L CURSOR FOGO SEMEIA"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[36];clear_screen();draw_scene();panel_line(4,end_reason==2?"CAMPEAO AWARI!":"FIM DO AWARI",C_ACC);panel_line(5,end_reason==2?"3 RODADAS VENCIDAS":"O ZX81 LEVOU",C_TXT);buf[0]=0;pair(buf,"VENCEU ",ghosts_eaten);pair(buf," PERDEU ",deaths);panel_line(6,buf,C_TXT);buf[0]=0;pair(buf,"CAPTURAS ",captures_no);pair(buf," EXTRAS ",extra_no);panel_line(7,buf,C_TXT);buf[0]=0;pair(buf,"TOTAL ",(int)score);panel_line(8,buf,C_ACC);panel_line(10,"M TITULO",C_TXT);}
static void reset_actors(void){
 int i;
 for(i=0;i<14;i++)bowls[i]=4;
 bowls[6]=0;bowls[13]=0;
 cursor_pit=2;turn_cpu=0;cpu_last=-1;
 prev_dirs=0;prev_fire=1;prev_fire_key=1;}
static void setup_round(void){reset_actors();msg_id=0;sync_score();}
static void setup_game(void){games++;base_score=0;score=0;round_no=skill_mode;lives=3;ghosts_eaten=0;deaths=0;boosts=0;frightened=0;captures_no=0;extra_no=0;dist_no=0;end_reason=0;match_no=1;game_state=2;setup_round();draw_field();set_msg(1);sfx_flag();}
static void game_over(int won){end_reason=won?2:1;game_state=5;sync_score();set_msg(won?9:6);draw_game_over();sfx_fanfare();}
/* semeia a partir de pit (jogador 0-5, cpu 7-12)
 * sobre o tabuleiro b; devolve 1 se joga de novo,
 * 2 se capturou, 0 senao. Sem soma de booleanos. */
static int sow_on(int*b,int pit,int is_cpu){
 int stones,idx,last,opp,store,skip;
 store=is_cpu?13:6;
 skip=is_cpu?6:13;
 stones=b[pit];b[pit]=0;idx=pit;last=pit;
 while(stones>0){
  idx++;if(idx>13)idx=0;
  if(idx==skip)continue;
  b[idx]++;stones--;last=idx;
 }
 if(last==store)return 1;
 if(!is_cpu&&last>=0&&last<=5&&b[last]==1){
  opp=12-last;
  if(b[opp]>0){b[store]+=b[opp]+1;b[opp]=0;b[last]=0;return 2;}
 }
 if(is_cpu&&last>=7&&last<=12&&b[last]==1){
  opp=12-last;
  if(b[opp]>0){b[store]+=b[opp]+1;b[opp]=0;b[last]=0;return 2;}
 }
 return 0;
}
static int side_empty(int*b,int is_cpu){
 int i,lo=is_cpu?7:0;
 for(i=lo;i<lo+6;i++)if(b[i]>0)return 0;
 return 1;
}
static int match_ended(void){
 int i;
 if(!side_empty(bowls,0)&&!side_empty(bowls,1))return 0;
 for(i=0;i<6;i++){bowls[6]+=bowls[i];bowls[i]=0;}
 for(i=7;i<13;i++){bowls[13]+=bowls[i];bowls[i]=0;}
 return 1;
}
static void end_match(void){
 sync_score();header_cache=-30000;draw_header();draw_board();
 if(bowls[6]>bowls[13]){
  ghosts_eaten++;base_score+=500+bowls[6]*10;
  set_msg(5);sfx_fanfare();
  if(round_no>=3){game_over(1);return;}
  round_no++;match_no++;setup_round();draw_field();set_msg(1);return;
 }
 if(bowls[6]==bowls[13]){
  base_score+=200;set_msg(7);sfx_flag();
  match_no++;setup_round();draw_field();set_msg(1);return;
 }
 deaths++;lives--;set_msg(6);sfx_boom();
 if(lives<=0){game_over(0);return;}
 match_no++;setup_round();draw_field();set_msg(1);
}
/* CPU: nivel 1 primeira tigela; 2 gulosa;
 * 3 gulosa com peso maior p/ extra/captura. */
static int cpu_choose(void){
 int pit,best=-1,best_val=-9999,i,val,sim[14],res;
 if(round_no<=1){
  for(pit=7;pit<=12;pit++)if(bowls[pit]>0)return pit;
  return 7;
 }
 for(pit=7;pit<=12;pit++){
  if(bowls[pit]<=0)continue;
  for(i=0;i<14;i++)sim[i]=bowls[i];
  res=sow_on(sim,pit,1);
  val=(sim[13]-sim[6])*10;
  if(res==1)val+=6;
  if(res==2)val+=8;
  if(round_no>=3&&res==1)val+=8;
  if(round_no>=3&&res==2)val+=8;
  val+=rnd(3);
  if(val>best_val){best_val=val;best=pit;}
 }
 if(best<0)best=7;
 return best;
}
static void animate_sow(void){
 int i;
 draw_board();
 for(i=0;i<3;i++)frame_wait();
}
static void cpu_turns(void){
 int guard=0;
 while(turn_cpu&&game_state==2&&guard<20){
  int pit,res;
  guard++;
  pit=cpu_choose();
  cpu_last=pit;
  res=sow_on(bowls,pit,1);
  sync_score();header_cache=-30000;draw_header();
  animate_sow();
  if(match_ended()){end_match();return;}
  if(res==1){set_msg(8);continue;}
  turn_cpu=0;
  set_msg(res==2?8:1);
 }
}
static void player_sow(void){
 int res;
 if(turn_cpu)return;
 if(bowls[cursor_pit]<=0){
  frightened++;set_msg(4);sfx_bad();draw_board();return;
 }
 boosts++;
 res=sow_on(bowls,cursor_pit,0);
 if(res==2)captures_no++;
 if(res==1)extra_no++;
 sync_score();header_cache=-30000;draw_header();
 animate_sow();sfx_ok();
 if(match_ended()){end_match();return;}
 if(res==1){set_msg(2);return;}
 if(res==2)set_msg(3);
 turn_cpu=1;
 cpu_turns();
}
static void play_frame(int input){
 int dirs,edge,fire_edge=0;
 if(!control_joystick_mode){
  dirs=0;
  if(held_a||held_o)dirs|=MOVE_LEFT;
  if(held_l||held_p)dirs|=MOVE_RIGHT;
  if(held_k)dirs|=MOVE_UP;
  if(held_s)dirs|=MOVE_DOWN;
  if(input_fire_key&&!prev_fire_key)fire_edge=1;
  prev_fire_key=input_fire_key;
 }else{
  dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);
  if((input&MOVE_FIRE)&&!(prev_fire))fire_edge=1;
  prev_fire=(input&MOVE_FIRE)!=0;
 }
 edge=dirs&~prev_dirs;
 prev_dirs=dirs;
 if(edge&MOVE_LEFT){
  if(cursor_pit>0){cursor_pit--;dist_no++;}
  sync_score();draw_board();
 }else if(edge&MOVE_RIGHT){
  if(cursor_pit<5){cursor_pit++;dist_no++;}
  sync_score();draw_board();
 }
 if(game_state!=2)return;
 if(fire_edge||(edge&MOVE_UP)||(edge&MOVE_DOWN))
  player_sow();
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
    round_no = 1;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    lives = 3;
    dots_left = 0;
    air_left = 0;
    setup_round();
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
                round_no = skill_mode;
                setup_round();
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
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
