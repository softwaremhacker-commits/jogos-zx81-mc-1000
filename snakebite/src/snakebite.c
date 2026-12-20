/*
 * SNAKEBITE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 46 pedia Chuckie Egg,
 * mas nenhuma edicao ZX81 dele se confirmou em
 * descricoes publicas: as plataformas confirmadas
 * sao ZX Spectrum, BBC Micro, Dragon, Acorn
 * Electron, Commodore 64, MSX, Einstein, Amstrad
 * CPC, Atari 8-bit, Amiga, Atari ST e IBM PC
 * (Wikipedia/Spectrum Computing; o autor aprendeu
 * no ZX81, mas o jogo nasceu no Spectrum). No
 * lugar entra SNAKEBITE, classico ZX81 confirmado
 * e ainda nao convertido (conferido na lista do
 * repositorio e sem repetir os demais da sequencia
 * 46 - Lunar Jetman, Atic Atac e Bruce Lee):
 * jogo em codigo de maquina da Cassette Four de
 * Michael Orwin (1982, 16K), descrito nos anuncios
 * da Sinclair User como "Eat the snake before it
 * eats you. Variable speed (very fast at top
 * speed)" e na resenha como um jogo de perseguicao
 * original, ajustavel pelo jogador.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessa descricao publica; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - arena, desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 46 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so as casas que
 * mudam), quem comeca escolhe teclado/joystick (Q e o
 * baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas.
 *
 * Regras proprias a partir da descricao: a cabeca da
 * cobra persegue voce; pisar no corpo morde um
 * pedaco (a cobra encurta, +50, com pausa entre
 * mordidas); reduzir a cobra a 9 pedacos limpa a
 * rodada (+bonus). Ovos surgem na arena: voce
 * comendo vale +100, a cabeca comendo faz a cobra
 * crescer; ela tambem cresce devagar com o tempo.
 * Velocidade ajustavel no titulo (A, 1 a 3), como o
 * "variable speed" do anuncio. 3 vidas, vida extra
 * a cada 5000, pedras a partir da rodada 2.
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
    /* H M 9 T espaco ENTER A na matriz */
    static const unsigned char latch[7] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD};
    static const unsigned char mask[7] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01};
    static const char chars[7] =
        {'H', 'M', '9', 'T', '\\', '[', 'A'};
    unsigned char cur = 0;
    int i;
    for (i = 0; i < 7; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned char)(1 << i);
    ev_char = 0;
    for (i = 0; i < 7; i++)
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
 * Snakebite: a cabeca persegue o jogador; pisar no
 * corpo morde um pedaco e a cobra encurta. Grade
 * propria 20x16 casas de 6x6 (2x2 elementos no SG6). */

#define AW 20
#define AH 16
#define MAXSNAKE 40
#define MAXROCK 10
#define CLEAR_LEN 9

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int player_x, player_y;
int lives, deaths, bites, eggs_got, rounds_done;
int snake_len, snake_x[MAXSNAKE], snake_y[MAXSNAKE];
int egg_x, egg_y, egg_alive;
int rock_count, rock_x[MAXROCK], rock_y[MAXROCK];
int speed_mode, end_reason;
int freeze_timer, freeze_kind; /* 1 pronto 2 limpa 3 morte */
static int ptimer, stimer, bite_cd, grow_pending;
static int egg_timer, grow_timer, msg_timer;
static int prev_input;
int dashes;
static unsigned int next_extra;
static unsigned int rng_state;
static int lenbar_cache, footer_code;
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

static int iabs(int v) { return v < 0 ? -v : v; }

static int is_rock(int cx, int cy)
{
    int i;
    for (i = 0; i < rock_count; i++)
        if (rock_x[i] == cx && rock_y[i] == cy)
            return 1;
    return 0;
}

/* indice do segmento na casa, -1 se nenhum (0 = cabeca) */
static int snake_at(int cx, int cy)
{
    int i;
    for (i = 0; i < snake_len; i++)
        if (snake_x[i] == cx && snake_y[i] == cy)
            return i;
    return -1;
}

/* desenhos proprios 6x6 em tabela (1..4 = cores) */
static const char spr_player[] =
 ".111.." ".122.." ".111.." ".333.." ".3.3.." "33.33.";
static const unsigned char col_player[4] =
    {C_MIRA, C_BG, C_ENEMY, C_ENEMY};
static const char spr_head[] =
 ".1111." "121121" "111111" ".1111." "..22.." ".2..2.";
static const unsigned char col_head[4] =
    {C_ENEMY, C_TXT, C_TXT, C_TXT};
static const char spr_body[] =
 ".1111." "112211" "121121" "112211" ".1111." "......";
static const unsigned char col_body[4] =
    {C_PLANET, C_STAR, C_STAR, C_STAR};
static const char spr_egg[] =
 "..11.." ".1221." "122221" "122221" ".1111." "......";
static const unsigned char col_egg[4] =
    {C_TXT, C_STAR, C_STAR, C_STAR};
static const char spr_rock[] =
 ".1111." "111111" "121111" "111121" "111111" "......";
static const unsigned char col_rock[4] =
    {C_BORDER, C_BG, C_BG, C_BG};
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

/* desenho de uma casa (incremental: so ela muda) */
static void draw_cell(int cx, int cy)
{
    int seg;
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return;
#ifdef SG6
    rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_BG);
#else
    rect(4 + cx * 6, 26 + cy * 6, 6, 6, C_BG);
    if (((cx + cy) & 1) == 0)
        plot_raw(4 + cx * 6 + 2, 26 + cy * 6 + 2,
#ifdef MONO
                 0);
#else
                 C_BORDER);
#endif
#endif
    if (is_rock(cx, cy))
        draw_pat(cx, cy, spr_rock, col_rock);
    if (egg_alive && egg_x == cx && egg_y == cy)
        draw_pat(cx, cy, spr_egg, col_egg);
    seg = snake_at(cx, cy);
    if (seg == 0)
        draw_pat(cx, cy, spr_head, col_head);
    else if (seg > 0)
        draw_pat(cx, cy, spr_body, col_body);
    if (player_x == cx && player_y == cy) {
        if (freeze_kind == 3)
            draw_pat(cx, cy, spr_dead, col_dead);
        else
            draw_pat(cx, cy, spr_player, col_player);
#ifdef SG6
        rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_MIRA);
        sg_plot_el(12 + cx * 2, 4 + cy * 2, C_BG);
#endif
    }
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
    pair(buf, " ROD ", round_no);
    pair(buf, " COBRA ", snake_len);
    small_text_at(14, buf, C_ACC);
#endif
}

static void draw_lenbar(void)
{
    int w = snake_len * 2;
    if (w > 80) w = 80;
    if (w == lenbar_cache)
        return;
    lenbar_cache = w;
#ifdef SG6
    rect_el(12, 38, 40, 2, C_BG);
    if (w > 0)
        rect_el(12, 38, w / 2, 2,
                snake_len <= CLEAR_LEN + 2 ? C_STAR
                                           : C_DANGER);
#else
    rect(0, 126, 128, 12, C_BG);
    draw_text_xy(4, 129, "COBRA", C_TXT, 1);
    rect(28, 128, 84, 6, C_BORDER);
    rect(30, 130, 80, 2, C_BG);
    if (w > 0)
        rect(30, 130, w, 2,
             snake_len <= CLEAR_LEN + 2 ? C_STAR
                                        : C_DANGER);
#endif
}

static void draw_footer(void)
{
    char buf[28];
    int code;
    if (msg_timer > 0)
        code = 100;
    else if (freeze_kind != 0)
        code = freeze_kind * 10 + round_no;
    else if (snake_len <= CLEAR_LEN + 2)
        code = 2;
    else
        code = 1;
    if (code == footer_code)
        return;
    footer_code = code;
    buf[0] = 0;
    if (code == 100)
        scopy(buf, "VIDA EXTRA!");
    else if (freeze_kind == 1)
        pair(buf, "PRONTA ROD ", round_no);
    else if (freeze_kind == 2)
        scopy(buf, "COBRA COMIDA!");
    else if (freeze_kind == 3)
        scopy(buf, "ELA COMEU VOCE!");
    else if (code == 2)
        scopy(buf, "QUASE LA!");
    else
        scopy(buf, "MORDA O CORPO");
#ifdef SG6
    text_at(44, buf, C_TXT);
#else
    text_at(144, buf, C_TXT);
    text_at(166, control_joystick_mode
            ? "JOYSTICK E FOGO" : "O P I A M CORRE",
            C_ACC);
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
    lenbar_cache = -1;
    draw_lenbar();
    footer_code = -1;
    draw_footer();
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    for (i = 0; i < 7; i++)
        rect_el(8 + i * 6, 8, 5, 4,
                i == 6 ? C_ENEMY : C_PLANET);
    rect_el(52, 8, 5, 4, C_MIRA);
    rect_el(14, 2, 3, 3, C_TXT);
    rect_el(40, 2, 3, 3, C_STAR);
#else
    rect(0, 0, 128, 64, C_BG);
    for (i = 0; i < 7; i++)
        rect(8 + i * 13, 34, 11, 12,
             i == 6 ? C_ENEMY : C_PLANET);
    rect(104, 34, 10, 12, C_MIRA);
    rect(28, 12, 8, 10, C_TXT);
    rect(76, 12, 8, 10, C_STAR);
    rect(4, 54, 120, 4, C_BORDER);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "SNAKEBITE", "COMA A COBRA",
        "ANTES DELA", "A VELOCIDADE",
        "M OU FOGO H", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "VELOCIDADE ", speed_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P I A ANDA",
        "M OU FOGO CORRE", "PISE NO CORPO",
        "MORDA E ENCURTA", "CABECA MATA",
        "OVO VALE 100", "ELA CRESCE",
        "A VELOCIDADE", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    static const char *const ls[3] = {
        "FIM DE JOGO", "A COBRA COMEU",
        "M TITULO"};
    char buf[24];
    clear_screen();
    panel_lines(ls, 3, 2);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RODADAS ", rounds_done);
    pair(buf, " MORDIDAS ", bites);
    panel_line(7, buf, C_TXT);
}

/* ---------------- montagem da rodada ---------------------------- */

static void setup_round(void)
{
    int i, x, y, len;
    rng_state = (unsigned int)(4321 + round_no * 977
                               + games * 131);
    rock_count = 0;
    if (round_no > 1) {
        int want = 3 + round_no;
        if (want > MAXROCK) want = MAXROCK;
        for (i = 0; i < want * 4 && rock_count < want;
             i++) {
            x = 1 + (int)(rng() % (AW - 2));
            y = 1 + (int)(rng() % (AH - 2));
            if (iabs(x - 2) + iabs(y - 13) < 4)
                continue;
            if (y < 4 && x > 8)
                continue;
            if (is_rock(x, y))
                continue;
            rock_x[rock_count] = x;
            rock_y[rock_count] = y;
            rock_count++;
        }
    }
    len = 14 + round_no * 2;
    if (len > 28) len = 28;
    snake_len = len;
    /* cabeca em (17,2), corpo serpenteando para a
     * esquerda e descendo nas bordas */
    x = 17; y = 2;
    for (i = 0; i < len; i++) {
        snake_x[i] = x;
        snake_y[i] = y;
        if (y == 2 && x > 2)
            x--;
        else if (x == 2 && y < 5)
            y++;
        else if (y == 5 && x < 17)
            x++;
        else if (x == 17 && y < 8)
            y++;
        else
            x--;
    }
    player_x = 2;
    player_y = 13;
    egg_alive = 0;
    egg_x = 10; egg_y = 8;
    egg_timer = 300;
    grow_timer = 0;
    grow_pending = 0;
    bite_cd = 0;
    ptimer = 0;
    stimer = 0;
    freeze_timer = 40;
    freeze_kind = 1;
    msg_timer = 0;
    footer_code = -1;
    lenbar_cache = -1;
}

static void add_score(unsigned int v)
{
    score += v;
    if (score > 60000U) score = 60000U;
    if (score >= next_extra) {
        lives++;
        next_extra += 5000U;
        msg_id = 40;
        msg_timer = 60;
        footer_code = -1;
        draw_footer();
    }
    sync_score();
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    round_no = 1;
    bites = 0;
    eggs_got = 0;
    rounds_done = 0;
    deaths = 0;
    dashes = 0;
    end_reason = 0;
    next_extra = 5000U;
    games++;
    sync_score();
    setup_round();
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
    draw_cell(player_x, player_y);
    sfx_boom();
}

static void round_clear(void)
{
    rounds_done++;
    add_score((unsigned int)(200 + round_no * 50));
    freeze_timer = 60;
    freeze_kind = 2;
    draw_header();
    footer_code = -1;
    draw_footer();
    sfx_fanfare();
}

/* mordida: pisar no corpo encurta a cobra */
static void check_bite(void)
{
    int seg, tx, ty;
    if (freeze_kind != 0 || bite_cd > 0)
        return;
    seg = snake_at(player_x, player_y);
    if (seg <= 0)
        return;
    tx = snake_x[snake_len - 1];
    ty = snake_y[snake_len - 1];
    snake_len--;
    bites++;
    bite_cd = 12;
    add_score(50);
    draw_cell(tx, ty);
    draw_cell(player_x, player_y);
    draw_header();
    draw_lenbar();
    footer_code = -1;
    draw_footer();
    ay_tone(0, 90, 10);
    tone_timer = 3;
    if (snake_len <= CLEAR_LEN)
        round_clear();
}

static void spawn_egg(void)
{
    int i, x, y;
    for (i = 0; i < 40; i++) {
        x = (int)(rng() % AW);
        y = (int)(rng() % AH);
        if (is_rock(x, y))
            continue;
        if (snake_at(x, y) >= 0)
            continue;
        if (x == player_x && y == player_y)
            continue;
        egg_x = x; egg_y = y;
        egg_alive = 1;
        draw_cell(x, y);
        return;
    }
    egg_timer = 60;
}

static void move_player(int input)
{
    int dx = 0, dy = 0, nx, ny, interval;
    interval = 6 - speed_mode;      /* 5, 4 ou 3 */
    if (input & MOVE_FIRE) {
        interval -= 2;
        if (interval < 2) interval = 2;
        if (!(prev_input & MOVE_FIRE))
            dashes++;
    }
    ptimer++;
    if (ptimer < interval)
        return;
    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    else if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    if (dx == 0 && dy == 0)
        return;
    ptimer = 0;
    nx = player_x + dx;
    ny = player_y + dy;
    if (nx < 0 || ny < 0 || nx >= AW || ny >= AH)
        return;
    if (is_rock(nx, ny))
        return;
    {
        int ox = player_x, oy = player_y;
        player_x = nx;
        player_y = ny;
        draw_cell(ox, oy);
        draw_cell(nx, ny);
    }
    if (nx == snake_x[0] && ny == snake_y[0]) {
        player_dies(1);
        return;
    }
    if (egg_alive && nx == egg_x && ny == egg_y) {
        egg_alive = 0;
        egg_timer = 600;
        eggs_got++;
        add_score(100);
        draw_cell(nx, ny);
        draw_header();
        sfx_ok();
    }
    check_bite();
}

static void move_snake(void)
{
    static const int dxs[4] = {1, -1, 0, 0};
    static const int dys[4] = {0, 0, 1, -1};
    int interval, i, best, best_score, tx, ty;
    int hx, hy, tail_x, tail_y, grew;
    interval = 13 - speed_mode * 2; /* 11, 9 ou 7 */
    interval -= (round_no - 1) / 2;
    if (interval < 3) interval = 3;
    stimer++;
    if (stimer < interval)
        return;
    stimer = 0;
    hx = snake_x[0]; hy = snake_y[0];
    /* alvo: o ovo se estiver mais perto, senao voce */
    tx = player_x; ty = player_y;
    if (egg_alive) {
        int de = iabs(egg_x - hx) + iabs(egg_y - hy);
        int dp = iabs(player_x - hx)
               + iabs(player_y - hy);
        if (de < dp) {
            tx = egg_x; ty = egg_y;
        }
    }
    best = -1;
    best_score = 999;
    for (i = 0; i < 4; i++) {
        int nx = hx + dxs[i], ny = hy + dys[i];
        int seg, sc;
        if (nx < 0 || ny < 0 || nx >= AW || ny >= AH)
            continue;
        if (is_rock(nx, ny))
            continue;
        seg = snake_at(nx, ny);
        if (seg > 0) {
            if (seg != snake_len - 1)
                continue;
            if (grow_pending > 0)
                continue;
        }
        sc = iabs(tx - nx) + iabs(ty - ny)
           + (int)(rng() % 2);
        if (nx == player_x && ny == player_y)
            sc = -10;
        if (sc < best_score) {
            best_score = sc;
            best = i;
        }
    }
    if (best < 0)
        return;
    tail_x = snake_x[snake_len - 1];
    tail_y = snake_y[snake_len - 1];
    grew = 0;
    if (grow_pending > 0 && snake_len < MAXSNAKE) {
        snake_len++;
        grow_pending--;
        grew = 1;
    }
    for (i = snake_len - 1; i > 0; i--) {
        snake_x[i] = snake_x[i - 1];
        snake_y[i] = snake_y[i - 1];
    }
    snake_x[0] = hx + dxs[best];
    snake_y[0] = hy + dys[best];
    if (!grew)
        draw_cell(tail_x, tail_y);
    draw_cell(hx, hy);
    draw_cell(snake_x[0], snake_y[0]);
    if (grew) {
        draw_header();
        draw_lenbar();
        footer_code = -1;
        draw_footer();
    }
    if (snake_x[0] == player_x
        && snake_y[0] == player_y) {
        player_dies(1);
        return;
    }
    if (egg_alive && snake_x[0] == egg_x
        && snake_y[0] == egg_y) {
        egg_alive = 0;
        egg_timer = 600;
        grow_pending += 1;
        draw_cell(egg_x, egg_y);
        sfx_bad();
    }
    check_bite();
}

static void play_frame(int input)
{
    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (freeze_kind == 3) {
                if (lives <= 0) {
                    game_over();
                    return;
                }
                setup_round();
                draw_board();
            } else if (freeze_kind == 2) {
                round_no++;
                setup_round();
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
    if (bite_cd > 0)
        bite_cd--;
    if (!egg_alive) {
        egg_timer--;
        if (egg_timer <= 0)
            spawn_egg();
    }
    grow_timer++;
    if (grow_timer >= 450) {
        grow_timer = 0;
        if (snake_len + grow_pending < MAXSNAKE)
            grow_pending++;
    }
    move_player(input);
    if (freeze_kind == 0)
        move_snake();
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
    round_no = 1;
    lives = 3;
    speed_mode = 2;
    rng_state = 24680;
    setup_round();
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
            } else if (ev_char == 'A') {
                speed_mode++;
                if (speed_mode > 3) speed_mode = 1;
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
