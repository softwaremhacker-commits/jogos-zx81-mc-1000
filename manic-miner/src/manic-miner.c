/*
 * MANIC MINER ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 45 pedia Asteroids
 * Deluxe, mas nenhuma edicao ZX81 dele se confirmou
 * em descricoes publicas (as edicoes confirmadas sao
 * arcade 1981, Atari ST, Atari 7800 e BBC Micro), e
 * Asteroids (Silversoft), QS Asteroids e Planetoids
 * ja foram convertidos neste conjunto. No lugar entra
 * MANIC MINER, classico com edicao ZX81 confirmada e
 * ainda nao convertido (conferido na lista do
 * repositorio, 176 jogos): a conversao de Ales
 * Martinik para o ZX81 de 16K, em pseudo-hi-res
 * monocromatico e sem som, com 11 das 20 cavernas
 * originais (9 telas ficaram de fora), conforme
 * descricoes publicas (Spectrum Computing/ZXDB e
 * estudo sobre homebrew tchecoslovaco).
 * Regras confirmadas nas descricoes publicas: em cada
 * caverna de tela unica, coletar todos os itens
 * piscantes antes que o ar acabe; so entao o portal
 * pisca e pode ser atravessado para a proxima
 * caverna, com bonus pelo ar restante. O mineiro anda
 * para esquerda/direita e pula, sem atacar; guardioes
 * patrulham caminhos fixos horizontais/verticais;
 * plantas venenosas/espinhos, chao que desaba,
 * esteiras e queda de altura demais tiram uma vida e
 * reiniciam a caverna com os itens de volta. Item
 * vale 100, 3 vidas, vida extra a cada 10000 pontos;
 * ao fim das cavernas o jogo recomeca da primeira.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM baixada, nenhum codigo, desenho, layout de
 * caverna ou som do original copiado - layouts,
 * desenhos e sons sao proprios desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 45 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so as casas que
 * mudam), quem comeca escolhe teclado/joystick (Q e o
 * baixo do joystick 1, sem uso aqui). CG6 128x192
 * CSS=0 $80=$98, fiel RG6/HGR -DMONO $80=$9E, SG6
 * -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6). BSS <
 * $4000. Sem soma de comparacoes booleanas.
 *
 * Adaptacoes declaradas: grade propria 20x16 casas;
 * 11 cavernas como a edicao ZX81, layouts proprios
 * (a 1a desenhada a mao, as demais geradas com
 * semente por caverna a partir de segmentos ligados
 * em escada); 5 itens por caverna; plataformas de
 * sentido unico (pousa por cima, atravessa por
 * baixo); 1 guardiao na 1a caverna e 2 nas demais;
 * ar inicial de 1470 a 1170 quadros conforme a
 * caverna, bonus de ar/5 ao sair; queda fatal acima
 * de 36 pixels; placar com teto de 60000.
 */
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
#define C_MIRA    1
#define C_ENEMY   3
#define C_LASER  1
#define C_PLANET  0
#define C_STAR    1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_MIRA    0
#define C_ENEMY   0
#define C_LASER  0
#define C_PLANET  0
#define C_STAR    0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#define C_BORDER  0
#else
#define C_BG      2
#define C_MIRA    1
#define C_ENEMY   3
#define C_LASER  1
#define C_PLANET  0
#define C_STAR    1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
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

static const unsigned char font[39][5] = {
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
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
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
static int input_fire_key;
static unsigned char ev_prev;
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER na matriz */
    static const unsigned char latch[6] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7};
    static const unsigned char mask[6] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08};
    static const char chars[6] =
        {'H', 'M', '9', 'T', '\\', '['};
    unsigned char cur = 0;
    int i;
    for (i = 0; i < 6; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned char)(1 << i);
    ev_char = 0;
    for (i = 0; i < 6; i++)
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
    if (!control_joystick_mode) {
        /* O P M A espaco 5 8 7 6 */
        static const unsigned char latch[9] =
            {0x7F, 0xFE, 0xDF, 0xFD, 0xEF,
             0xDF, 0xFE, 0xFE, 0xDF};
        static const unsigned char mask[9] =
            {0x02, 0x04, 0x02, 0x01, 0x08,
             0x10, 0x20, 0x10, 0x20};
        static const unsigned char move[9] =
            {MOVE_LEFT, MOVE_RIGHT, MOVE_FIRE,
             MOVE_DOWN, MOVE_FIRE, MOVE_LEFT,
             MOVE_RIGHT, MOVE_UP, MOVE_DOWN};
        int i;
        for (i = 0; i < 9; i++)
            if (scan_line(latch[i]) & mask[i]) {
                input |= move[i];
                if (move[i] == MOVE_FIRE)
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


/* ---------------- o jogo ----------------------------------------
 * Manic Miner: cavernas de tela unica, itens piscantes,
 * portal que abre, ar que acaba, guardioes em patrulha,
 * perigos fixos, chao que desaba, esteiras e queda fatal.
 * Grade propria 20x16 casas de 6x6 (2x2 elementos no SG6). */

#define AW 20
#define AH 16
#define MAXITEM 5
#define MAXGUARD 2
/* casas: 0 vazio 1 plataforma 2 desaba 3 esteira esq
 * 4 esteira dir 5 perigo 6 chao 7 parede */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int cavern, games, frame_no, msg_id;
int player_x, player_y;
int player_px, player_py;
int player_grounded, lives, deaths, jumps;
int items_left, items_got, portal_open, caverns_done;
int air, air_max, end_reason;
int freeze_timer, freeze_kind; /* 1 pronto 2 limpa 3 morte */
int guard_x[MAXGUARD], guard_y[MAXGUARD];
int guard_active[MAXGUARD];
static int px, py2, vy2, facing, prev_input;
static int stand_x, stand_y, stand_type, crumble_timer;
static int fall_start2, msg_timer, flash_timer, flash_on;
static int portal_x, portal_y;
static int item_x[MAXITEM], item_y[MAXITEM];
static int item_alive[MAXITEM];
static int gdir[MAXGUARD], gaxis[MAXGUARD];
static int gmin[MAXGUARD], gmax[MAXGUARD], gtimer;
static unsigned char grid[AH][AW];
static int seg_x0[4], seg_len[4];
static const int seg_row[4] = {12, 9, 6, 3};
static unsigned int next_extra;
static unsigned int rng_state;
static int airbar_cache, footer_code;
static int tone_timer;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void sync_pos(void)
{
    player_px = px;
    player_py = py2 / 2;
    player_x = px / 6;
    player_y = player_py / 6;
}

/* desenhos proprios 6x6 em tabela (1..4 = cores) */
static const char spr_miner[] =
 ".111.." ".122.." ".111.." ".333.." ".3.3.." "33.33.";
static const unsigned char col_miner[4] =
    {C_MIRA, C_BG, C_ENEMY, C_ENEMY};
static const char spr_guard[] =
 ".1111." "121121" "111111" ".1221." ".1..1." "11..11";
static const unsigned char col_guard[4] =
    {C_ENEMY, C_TXT, C_TXT, C_TXT};
static const char spr_item[] =
 "..11.." ".1221." "122221" ".1221." "..11.." "......";
static const unsigned char col_item[4] =
    {C_STAR, C_TXT, C_TXT, C_TXT};
static const char spr_portal[] =
 "111111" "1....1" "1.22.1" "1.22.1" "1....1" "111111";
static const unsigned char col_portal[4] =
    {C_BORDER, C_PLANET, C_PLANET, C_PLANET};
static const char spr_dead[] =
 "1....1" ".1..1." "..11.." "..11.." ".1..1." "1....1";
static const unsigned char col_dead[4] =
    {C_DANGER, C_DANGER, C_DANGER, C_DANGER};

static void draw_pat(int cx, int cy, const char *pat,
                     const unsigned char *cols)
{
    int r, c;
    char ch;
#ifdef SG6
    int x = 12 + cx * 2, y = 4 + cy * 2;
    for (r = 0; r < 2; r++)
        for (c = 0; c < 2; c++) {
            ch = pat[(r * 3 + 1) * 6 + c * 3 + 1];
            if (ch != '.')
                sg_plot_el(x + c, y + r, cols[ch - '1']);
        }
#else
    int x = 4 + cx * 6, y = 26 + cy * 6;
    for (r = 0; r < 6; r++)
        for (c = 0; c < 6; c++) {
            ch = pat[r * 6 + c];
            if (ch != '.') {
                unsigned char cc = cols[ch - '1'];
#ifdef MONO
                cc = cc ? 3 : 0;
#endif
                plot_raw(x + c, y + r, cc);
            }
        }
#endif
}

static int tile_at(int cx, int cy)
{
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return 7;
    return grid[cy][cx];
}

static int solid_tile(int t)
{
    if (t == 1 || t == 2 || t == 6 || t == 7)
        return 1;
    if (t == 3 || t == 4)
        return 1;
    return 0;
}

/* desenho de uma casa (incremental: so ela muda) */
static void draw_cell(int cx, int cy)
{
    int t, i, x, y;
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return;
    t = grid[cy][cx];
#ifdef SG6
    x = 12 + cx * 2; y = 4 + cy * 2;
    rect_el(x, y, 2, 2, C_BG);
    if (t == 1 || t == 6)
        rect_el(x, y + 1, 2, 1, C_BORDER);
    else if (t == 2) {
        sg_plot_el(x, y + 1, C_STAR);
        sg_plot_el(x + 1, y + 1, C_BG);
    } else if (t == 3 || t == 4)
        rect_el(x, y + 1, 2, 1, C_PLANET);
    else if (t == 5) {
        sg_plot_el(x, y, C_DANGER);
        sg_plot_el(x + 1, y, C_DANGER);
        rect_el(x, y + 1, 2, 1, C_DANGER);
    } else if (t == 7)
        rect_el(x, y, 2, 2, C_BORDER);
#else
    x = 4 + cx * 6; y = 26 + cy * 6;
    rect(x, y, 6, 6, C_BG);
    if (t == 1) {
        rect(x, y, 6, 2, C_BORDER);
        rect(x + 2, y + 2, 2, 2, C_BORDER);
    } else if (t == 6) {
        rect(x, y, 6, 3, C_BORDER);
        rect(x, y + 4, 6, 1, C_PLANET);
    } else if (t == 2) {
        rect(x, y, 2, 2, C_STAR);
        rect(x + 4, y, 2, 2, C_STAR);
        rect(x + 2, y + 3, 2, 1, C_STAR);
    } else if (t == 3 || t == 4) {
        rect(x, y, 6, 2, C_PLANET);
        if (t == 3)
            rect(x + 1, y + 3, 2, 2, C_PLANET);
        else
            rect(x + 3, y + 3, 2, 2, C_PLANET);
    } else if (t == 5) {
        rect(x, y + 4, 6, 2, C_DANGER);
        rect(x + 1, y + 1, 1, 3, C_DANGER);
        rect(x + 4, y + 1, 1, 3, C_DANGER);
    } else if (t == 7) {
        rect(x, y, 6, 6, C_BORDER);
        rect(x + 1, y + 1, 4, 4, C_BG);
    }
#endif
    if (cx == portal_x && cy == portal_y - 1) {
        static const unsigned char col_open[4] =
            {C_PLANET, C_STAR, C_STAR, C_STAR};
        if (portal_open && flash_on)
            draw_pat(cx, cy, spr_portal, col_open);
        else
            draw_pat(cx, cy, spr_portal, col_portal);
    }
    if (cx == portal_x && cy == portal_y) {
        static const unsigned char col_open2[4] =
            {C_PLANET, C_STAR, C_STAR, C_STAR};
        if (portal_open && flash_on)
            draw_pat(cx, cy, spr_portal, col_open2);
        else
            draw_pat(cx, cy, spr_portal, col_portal);
    }
    for (i = 0; i < MAXITEM; i++)
        if (item_alive[i] && item_x[i] == cx
            && item_y[i] == cy) {
            static const unsigned char col_flash[4] =
                {C_TXT, C_DANGER, C_DANGER, C_DANGER};
            if (flash_on)
                draw_pat(cx, cy, spr_item, col_flash);
            else
                draw_pat(cx, cy, spr_item, col_item);
        }
    for (i = 0; i < MAXGUARD; i++)
        if (guard_active[i]
            && cx >= guard_x[i] / 6
            && cx <= (guard_x[i] + 5) / 6
            && cy >= guard_y[i] / 6
            && cy <= (guard_y[i] + 5) / 6)
            draw_pat(cx, cy, spr_guard, col_guard);
    if (cx >= px / 6 && cx <= (px + 4) / 6
        && cy >= (py2 / 2) / 6
        && cy <= (py2 / 2 + 5) / 6) {
        if (freeze_kind == 3)
            draw_pat(cx, cy, spr_dead, col_dead);
        else
            draw_pat(cx, cy, spr_miner, col_miner);
#ifdef SG6
        rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_MIRA);
        sg_plot_el(12 + cx * 2, 4 + cy * 2, C_BG);
#endif
    }
}

static void redraw_bbox(int bx, int by)
{
    int cx, cy;
    for (cy = by / 6; cy <= (by + 5) / 6; cy++)
        for (cx = bx / 6; cx <= (bx + 5) / 6; cx++)
            draw_cell(cx, cy);
}

static void draw_all_cells(void)
{
    int x, y;
    for (y = 0; y < AH; y++)
        for (x = 0; x < AW; x++)
            draw_cell(x, y);
}

static void draw_header(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", (int)hi_score);
    pair(buf, " CAV ", cavern);
    pair(buf, " ITENS ", items_left);
    small_text_at(14, buf, C_ACC);
#endif
}

static void draw_airbar(void)
{
    int w;
#ifdef SG6
    w = air_max ? air / (air_max / 40) : 0;
    if (w > 40) w = 40;
    if (w == airbar_cache)
        return;
    airbar_cache = w;
    rect_el(12, 38, 40, 2, C_BG);
    if (w > 0)
        rect_el(12, 38, w, 2, air < 300 ? C_DANGER : C_STAR);
#else
    w = air_max ? air / (air_max / 80) : 0;
    if (w > 80) w = 80;
    if (w == airbar_cache)
        return;
    airbar_cache = w;
    rect(0, 126, 128, 12, C_BG);
    draw_text_xy(4, 129, "AR", C_TXT, 1);
    rect(20, 128, 84, 6, C_BORDER);
    rect(22, 130, 80, 2, C_BG);
    if (w > 0)
        rect(22, 130, w, 2, air < 300 ? C_DANGER : C_STAR);
#endif
}

static void draw_footer(void)
{
    char buf[28];
    int code;
    if (msg_timer > 0)
        code = 100;
    else if (freeze_kind != 0)
        code = freeze_kind * 10 + cavern;
    else if (portal_open)
        code = 2;
    else
        code = 1;
    if (code == footer_code)
        return;
    footer_code = code;
    buf[0] = 0;
    if (code == 100)
        scopy(buf, "VIDA EXTRA!");
    else if (freeze_kind == 1) {
        pair(buf, "PRONTA CAV ", cavern);
    } else if (freeze_kind == 2)
        scopy(buf, "CAVERNA LIMPA!");
    else if (freeze_kind == 3)
        scopy(buf, "MORREU! -1");
    else if (portal_open)
        scopy(buf, "PORTAL ABERTO!");
    else
        scopy(buf, "PEGUE OS ITENS");
#ifdef SG6
    text_at(44, buf, C_TXT);
#else
    text_at(144, buf, C_TXT);
    text_at(166, control_joystick_mode
            ? "JOYSTICK E FOGO" : "O P M PULA", C_ACC);
#endif
}

static void draw_board(void)
{
    clear_screen();
    draw_header();
#ifdef SG6
    rect_el(11, 3, 1, 34, C_BORDER);
    rect_el(52, 3, 1, 34, C_BORDER);
    rect_el(11, 36, 42, 1, C_BORDER);
#else
    rect(2, 24, 124, 2, C_BORDER);
    rect(2, 122, 124, 2, C_BORDER);
    rect(2, 24, 2, 100, C_BORDER);
    rect(124, 24, 2, 100, C_BORDER);
#endif
    draw_all_cells();
    airbar_cache = -1;
    draw_airbar();
    footer_code = -1;
    draw_footer();
}

static void draw_scene(void)
{
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    rect_el(2, 12, 60, 2, C_BORDER);
    rect_el(6, 8, 16, 1, C_BORDER);
    rect_el(30, 5, 16, 1, C_BORDER);
    rect_el(8, 4, 5, 4, C_MIRA);
    rect_el(34, 1, 5, 4, C_ENEMY);
    rect_el(52, 6, 7, 6, C_PLANET);
    rect_el(54, 8, 3, 3, C_BG);
    rect_el(20, 10, 3, 2, C_STAR);
    rect_el(44, 10, 3, 2, C_STAR);
#else
    rect(0, 0, 128, 64, C_BG);
    rect(4, 54, 120, 4, C_BORDER);
    rect(10, 38, 34, 3, C_BORDER);
    rect(58, 24, 34, 3, C_BORDER);
    rect(16, 26, 10, 12, C_MIRA);
    rect(66, 12, 11, 12, C_ENEMY);
    rect(68, 15, 3, 3, C_BG);
    rect(104, 34, 16, 20, C_PLANET);
    rect(108, 38, 8, 12, C_BG);
    rect(40, 48, 6, 6, C_STAR);
    rect(88, 48, 6, 6, C_STAR);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "MANIC MINER", "CAVERNAS ITENS",
        "PORTAL E AR", "GUARDIOES NAO",
        "M OU FOGO H", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    if (hi_score > 0) {
        buf[0] = 0;
        pair(buf, "RECORDE ", (int)hi_score);
        panel_line(10, buf, C_ACC);
    } else
        panel_line(10, "ITEM VALE 100", C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P ANDA M PULA",
        "PEGUE OS ITENS", "PORTAL ABRE",
        "AR ACABA MORRE", "QUEDA ALTA MATA",
        "CHAO DESABA", "ESTEIRA EMPURRA",
        "11 CAVERNAS", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    static const char *const ls[4] = {
        "FIM DE JOGO", "SEM VIDAS",
        "O AR ACABOU", "M TITULO"};
    char buf[24];
    clear_screen();
    panel_lines(ls, 4, 2);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "CAVERNAS ", caverns_done);
    panel_line(8, buf, C_TXT);
}

/* ---------------- montagem das cavernas ------------------------ */

static void plat(int x, int y, int len, int t)
{
    int i;
    for (i = 0; i < len; i++)
        if (x + i >= 0 && x + i < AW)
            grid[y][x + i] = (unsigned char)t;
}

static void set_item(int i, int x, int y)
{
    item_x[i] = x;
    item_y[i] = y;
    item_alive[i] = 1;
}

static void set_guard(int i, int gx, int gy, int axis,
                      int lo, int hi)
{
    guard_active[i] = 1;
    guard_x[i] = gx;
    guard_y[i] = gy;
    gaxis[i] = axis;
    gmin[i] = lo;
    gmax[i] = hi;
    gdir[i] = 1;
}

static void setup_cavern(void)
{
    int x, y, i, r, len, x0, center;
    for (y = 0; y < AH; y++)
        for (x = 0; x < AW; x++)
            grid[y][x] = 0;
    plat(0, 15, AW, 6);
    for (i = 0; i < MAXITEM; i++)
        item_alive[i] = 0;
    guard_active[0] = 0;
    guard_active[1] = 0;
    if (cavern == 1) {
        plat(2, 12, 5, 1); grid[12][2] = 2;
        plat(8, 12, 5, 4);
        plat(14, 12, 5, 1);
        plat(4, 9, 6, 1); grid[8][6] = 5;
        plat(11, 9, 6, 1); grid[9][16] = 2;
        plat(6, 6, 8, 1);
        plat(8, 3, 5, 1);
        set_item(0, 4, 14);
        set_item(1, 7, 14);
        set_item(2, 10, 14);
        set_item(3, 13, 14);
        set_item(4, 16, 14);
        portal_x = 18; portal_y = 14;
        set_guard(0, 9 * 6, 5 * 6, 0, 7 * 6, 12 * 6);
    } else {
        /* cavernas 2..11: segmentos ligados, semente da
         * caverna (layout proprio, igual a cada reinicio) */
        rng_state = (unsigned int)(999 + cavern * 131);
        center = 4;
        for (r = 0; r < 4; r++) {
            len = 5 + (int)(rng() % 4);
            x0 = center - len / 2 + (int)(rng() % 5) - 2;
            if (x0 < 0) x0 = 0;
            if (x0 + len > AW) x0 = AW - len;
            seg_x0[r] = x0;
            seg_len[r] = len;
            plat(x0, seg_row[r], len, 1);
            center = x0 + len / 2;
        }
        grid[12][seg_x0[0]] = 2;
        grid[9][seg_x0[1] + seg_len[1] - 1] = 2;
        plat(seg_x0[2], 6, seg_len[2],
             (cavern & 1) ? 3 : 4);
        grid[8][seg_x0[1] + seg_len[1] / 2] = 5;
        grid[11][seg_x0[0] + seg_len[0] - 1] = 5;
        set_item(0, seg_x0[0] + 1, 11);
        set_item(1, seg_x0[1] + seg_len[1] - 2, 8);
        set_item(2, seg_x0[2] + seg_len[2] / 2, 5);
        set_item(3, seg_x0[3] + 1, 2);
        set_item(4, seg_x0[0] + seg_len[0] - 2, 11);
        if ((cavern & 1) == 0) {
            portal_x = seg_x0[3] + seg_len[3] - 1;
            portal_y = 2;
        } else {
            portal_x = 18;
            portal_y = 14;
        }
        set_guard(0, 12 * 6, 14 * 6, 0, 8 * 6, 16 * 6);
        if ((cavern & 1) == 0)
            set_guard(1, (seg_x0[2] + 1) * 6, 5 * 6, 0,
                      seg_x0[2] * 6,
                      (seg_x0[2] + seg_len[2] - 1) * 6);
        else
            set_guard(1, (seg_x0[3] + seg_len[3] / 2) * 6,
                      5 * 6, 1, 2 * 6, 8 * 6);
    }
    px = 6;
    py2 = 14 * 12;
    vy2 = 0;
    facing = 1;
    player_grounded = 1;
    stand_x = 1; stand_y = 15; stand_type = 6;
    crumble_timer = 0;
    fall_start2 = py2;
    items_left = MAXITEM;
    portal_open = 0;
    air_max = 1500 - cavern * 30;
    if (air_max < 1100) air_max = 1100;
    air = air_max;
    freeze_timer = 45;
    freeze_kind = 1;
    msg_timer = 0;
    flash_timer = 0;
    flash_on = 0;
    gtimer = 0;
    sync_pos();
}

static void add_score(unsigned int v)
{
    score += v;
    if (score > 60000U) score = 60000U;
    if (score >= next_extra) {
        lives++;
        next_extra += 10000U;
        msg_id = 40;
        msg_timer = 60;
    }
    sync_score();
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    cavern = 1;
    items_got = 0;
    caverns_done = 0;
    deaths = 0;
    jumps = 0;
    end_reason = 0;
    next_extra = 10000U;
    games++;
    sync_score();
    setup_cavern();
    game_state = 2;
    draw_board();
}

static void game_over(void)
{
    game_state = 5;
    freeze_timer = 0;
    freeze_kind = 0;
    draw_game_over();
}

static void player_dies(int reason)
{
    deaths++;
    lives--;
    end_reason = reason;
    freeze_timer = 45;
    freeze_kind = 3;
    draw_header();
    footer_code = -1;
    draw_footer();
    redraw_bbox(px, py2 / 2);
    sfx_boom();
}

static void cavern_clear(void)
{
    caverns_done++;
    add_score((unsigned int)(air / 5));
    freeze_timer = 60;
    freeze_kind = 2;
    draw_header();
    footer_code = -1;
    draw_footer();
    sfx_fanfare();
}

static int overlap_cell(int cx, int cy)
{
    int top = py2 / 2;
    if (px + 4 < cx * 6) return 0;
    if (px > cx * 6 + 5) return 0;
    if (top + 5 < cy * 6) return 0;
    if (top > cy * 6 + 5) return 0;
    return 1;
}

static void check_contacts(void)
{
    int i, cx, cy, top;
    if (freeze_kind != 0)
        return;
    top = py2 / 2;
    for (i = 0; i < MAXITEM; i++)
        if (item_alive[i]
            && overlap_cell(item_x[i], item_y[i])) {
            item_alive[i] = 0;
            items_left--;
            items_got++;
            add_score(100);
            draw_cell(item_x[i], item_y[i]);
            draw_header();
            if (items_left <= 0 && !portal_open) {
                portal_open = 1;
                footer_code = -1;
                draw_footer();
                draw_cell(portal_x, portal_y - 1);
                draw_cell(portal_x, portal_y);
                sfx_flag();
            } else
                sfx_ok();
            return;
        }
    for (cy = top / 6; cy <= (top + 5) / 6; cy++)
        for (cx = px / 6; cx <= (px + 4) / 6; cx++)
            if (tile_at(cx, cy) == 5) {
                player_dies(2);
                return;
            }
    for (i = 0; i < MAXGUARD; i++)
        if (guard_active[i]
            && px + 4 >= guard_x[i]
            && px <= guard_x[i] + 5
            && top + 5 >= guard_y[i]
            && top <= guard_y[i] + 5) {
            player_dies(1);
            return;
        }
    if (portal_open
        && overlap_cell(portal_x, portal_y)) {
        cavern_clear();
        return;
    }
}

static void move_guards(void)
{
    int i, ox, oy;
    gtimer++;
    if ((gtimer & 1) != 0)
        return;
    for (i = 0; i < MAXGUARD; i++) {
        if (!guard_active[i])
            continue;
        ox = guard_x[i];
        oy = guard_y[i];
        if (gaxis[i] == 0) {
            guard_x[i] += gdir[i];
            if (guard_x[i] >= gmax[i]) {
                guard_x[i] = gmax[i];
                gdir[i] = -1;
            }
            if (guard_x[i] <= gmin[i]) {
                guard_x[i] = gmin[i];
                gdir[i] = 1;
            }
        } else {
            guard_y[i] += gdir[i];
            if (guard_y[i] >= gmax[i]) {
                guard_y[i] = gmax[i];
                gdir[i] = -1;
            }
            if (guard_y[i] <= gmin[i]) {
                guard_y[i] = gmin[i];
                gdir[i] = 1;
            }
        }
        redraw_bbox(ox, oy);
        redraw_bbox(guard_x[i], guard_y[i]);
    }
}

static void support_check(void)
{
    int row, t1, t2;
    if ((py2 + 12) % 12 != 0) {
        player_grounded = 0;
        return;
    }
    row = (py2 + 12) / 12;
    t1 = tile_at((px + 1) / 6, row);
    t2 = tile_at((px + 4) / 6, row);
    if (solid_tile(t1)) {
        player_grounded = 1;
        stand_x = (px + 1) / 6;
        stand_y = row;
        stand_type = t1;
    } else if (solid_tile(t2)) {
        player_grounded = 1;
        stand_x = (px + 4) / 6;
        stand_y = row;
        stand_type = t2;
    } else
        player_grounded = 0;
}

static void play_frame(int input)
{
    int ox, oy, dx, jump_edge, row, t;
    int prev_feet2, new_feet2;
    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (freeze_kind == 3) {
                if (lives <= 0) {
                    game_over();
                    return;
                }
                setup_cavern();
                draw_board();
            } else if (freeze_kind == 2) {
                cavern++;
                if (cavern > 11)
                    cavern = 1;
                setup_cavern();
                draw_board();
            } else {
                freeze_kind = 0;
                footer_code = -1;
                draw_footer();
            }
        }
        prev_input = input;
        return;
    }
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) {
            footer_code = -1;
            draw_footer();
        }
    }
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0)
            ay_tone(0, 0, 0);
    }
    air--;
    draw_airbar();
    if (air <= 0) {
        air = 0;
        player_dies(4);
        prev_input = input;
        return;
    }
    ox = px;
    oy = py2 / 2;
    dx = 0;
    if (input & MOVE_LEFT) dx -= 1;
    if (input & MOVE_RIGHT) dx += 1;
    if (dx != 0)
        facing = dx;
    jump_edge = 0;
    if (input & MOVE_FIRE) jump_edge = 1;
    if (input & MOVE_UP) jump_edge = 1;
    if (prev_input & MOVE_FIRE) jump_edge = 0;
    if (prev_input & MOVE_UP) jump_edge = 0;
    support_check();
    if (player_grounded && jump_edge) {
        player_grounded = 0;
        vy2 = -9;
        jumps++;
        fall_start2 = py2;
        ay_tone(0, 220, 8);
        tone_timer = 4;
    }
    if (player_grounded) {
        crumble_timer++;
        if (stand_type == 2 && crumble_timer > 25) {
            grid[stand_y][stand_x] = 0;
            draw_cell(stand_x, stand_y);
            player_grounded = 0;
            vy2 = 0;
            fall_start2 = py2;
            crumble_timer = 0;
        } else if (stand_type != 2)
            crumble_timer = 0;
        if (player_grounded && (frame_no & 1) == 0) {
            if (stand_type == 3) dx -= 1;
            if (stand_type == 4) dx += 1;
        }
    }
    if (dx != 0) {
        px += dx;
        if (px < 0) px = 0;
        if (px > AW * 6 - 5) px = AW * 6 - 5;
        row = (py2 / 2 + 3) / 6;
        if (dx > 0 && tile_at((px + 4) / 6, row) == 7)
            px = ((px + 4) / 6) * 6 - 5;
        if (dx < 0 && tile_at(px / 6, row) == 7)
            px = (px / 6 + 1) * 6;
    }
    if (!player_grounded) {
        prev_feet2 = py2 + 12;
        vy2 += 1;
        if (vy2 > 12) vy2 = 12;
        py2 += vy2;
        if (py2 < 0) {
            py2 = 0;
            vy2 = 0;
        }
        new_feet2 = py2 + 12;
        if (vy2 > 0) {
            row = new_feet2 / 12;
            if (prev_feet2 <= row * 12
                && new_feet2 >= row * 12) {
                t = tile_at((px + 1) / 6, row);
                if (!solid_tile(t))
                    t = tile_at((px + 4) / 6, row);
                if (solid_tile(t)) {
                    if ((py2 - fall_start2) / 2 > 36
                        && vy2 > 8) {
                        py2 = (row - 1) * 12;
                        sync_pos();
                        redraw_bbox(ox, oy);
                        redraw_bbox(px, py2 / 2);
                        player_dies(3);
                        prev_input = input;
                        return;
                    }
                    py2 = (row - 1) * 12;
                    vy2 = 0;
                    player_grounded = 1;
                    crumble_timer = 0;
                }
            }
        }
        if (py2 > 14 * 12) {
            py2 = 14 * 12;
            vy2 = 0;
            player_grounded = 1;
        }
    } else
        fall_start2 = py2;
    sync_pos();
    redraw_bbox(ox, oy);
    redraw_bbox(px, py2 / 2);
    move_guards();
    flash_timer++;
    if (flash_timer >= 12) {
        int i;
        flash_timer = 0;
        flash_on = flash_on ? 0 : 1;
        for (i = 0; i < MAXITEM; i++)
            if (item_alive[i])
                draw_cell(item_x[i], item_y[i]);
        draw_cell(portal_x, portal_y - 1);
        draw_cell(portal_x, portal_y);
    }
    check_contacts();
    prev_input = input;
}

/* ---------------- modo de jogo e partida ------------------------ */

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
    cavern = 1;
    lives = 3;
    rng_state = 24680;
    setup_cavern();
    freeze_timer = 0;
    freeze_kind = 0;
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
                freeze_timer = 0;
                freeze_kind = 0;
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
