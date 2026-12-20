/*
 * ZUCKMAN ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 56 pedia Chase H.Q.,
 * mas nenhuma edicao ZX81 dele se confirmou em
 * descricoes publicas: Chase H.Q. (Taito, 1988;
 * Ocean, 1989) saiu para arcade, ZX Spectrum,
 * Commodore 64, Amiga, Atari ST, Amstrad CPC e
 * consoles, sem ZX81 (listas de plataformas e
 * resenhas da epoca). Entra ZUCKMAN, classico com
 * edicao ZX81 confirmada e ainda nao convertido
 * (conferido nos 220 slugs do repositorio e nas
 * pastas ja criadas da sequencia 56: brick-stop,
 * dragon-maze e the-gauntlet): Zuckman (DJL
 * Software, 1982, ZX81 16K), dito a primeira
 * versao do come-pontos de labirinto para o ZX81,
 * em codigo de maquina, labirinto 29x21, quatro
 * fantasmas independentes e recorde (Sinclair
 * User, jul/set 1982 e abr 1983). Recriacao
 * original em C (z88dk, +mc1000) a partir dessas
 * descricoes publicas; nenhuma ROM baixada, nenhum
 * codigo, desenho, texto ou labirinto do original
 * copiado - labirinto, desenhos, textos e sons sao
 * proprios. Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 56 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so as celulas que
 * mudam), quem comeca escolhe teclado/joystick (Q e
 * o baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS < $4000. Sem soma de comparacoes
 * booleanas.
 *
 * Regras: coma todos os pontos do labirinto
 * fugindo de 4 fantasmas; pastilha de poder inverte
 * a caca por alguns segundos (fantasma vale
 * 200/400/800/1600 em sequencia); fruta bonus no
 * meio da fase; tunel lateral; 3 vidas; cada fase
 * limpa acelera os fantasmas. Adaptacoes no README.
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
#define C_WALL    2
#define C_PLAYER  1
#define C_GHOST   3
#define C_DOT     2
#define C_TXT     1
#define C_ACC     1
#define C_DANGER  3
#define C_FRUIT   3
#elif defined(MONO)
#define C_BG      1
#define C_WALL    0
#define C_PLAYER  0
#define C_GHOST   0
#define C_DOT     0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#define C_FRUIT   0
#else
/* CG6: fundo azul, paredes verdes, jogador amarelo */
#define C_BG      2
#define C_WALL    0
#define C_PLAYER  1
#define C_GHOST   3
#define C_DOT     1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_FRUIT   3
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
    ld      (hl), 0xAA  /* ceu azul CG6 */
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
    ld      (hl), 0x00  /* SG6: preto */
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

static const unsigned char font[41][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {4,2,1,2,4},
    {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '/') return font[40];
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
        for (r = 0; r < 5; r++) {
#ifdef SG6
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
#else
            /* trechos horizontais do glifo */
            col = 0;
            while (col < 3) {
                if (g[r] & (4 >> col)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (4 >> col)))
                        col++;
                    rect(x + start * scale,
                         y + r * scale,
                         (col - start) * scale,
                         scale, c);
                } else
                    col++;
            }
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
static unsigned int ev_prev; /* 10 teclas: nao cabe em byte */
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A S Z X na matriz */
    static const unsigned char latch[10] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xF7,
         0xFB, 0xFE};  /* Z linha2, X linha0, col3 */
    static const unsigned char mask[10] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x04,
         0x08, 0x08};
    static const char chars[10] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'S',
         'Z', 'X'};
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
        /* O P M A espaco 5 8 7 6 (7/6 do original) */
        static const unsigned char latch[9] =
            {0x7F, 0xFE, 0xDF, 0xFD, 0xEF,
             0xDF, 0xFE, 0x7F, 0xBF};
        static const unsigned char mask[9] =
            {0x02, 0x04, 0x02, 0x01, 0x08,
             0x10, 0x20, 0x10, 0x10};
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
 * Zuckman: labirinto proprio 21x21 (o original era
 * 29x21), 4 fantasmas com alvos proprios, pastilhas
 * de poder, fruta bonus, tunel lateral, 3 vidas.
 * Desenho incremental: so as celulas dos atores e o
 * cabecalho quando muda sao redesenhados. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 4 fim */
int score, hi_score, games, frame_no;
int lives, level, dots_left, dots_eaten;
int px, py, pdir, want_dir;
int gx[4], gy[4], gdir[4], gstate[4], gwait[4];
int fright_timer, chain, fruit_on, pause_timer;
int ghost_eaten_total, deaths, end_reason;
static int header_dirty;
static unsigned int rng_state;
static unsigned char dots[21 * 21];
static char msg_buf[28];

static const char *const maze[21] = {
    "#####################",
    "#o........#........o#",
    "#.##.####.#.####.##.#",
    "#...................#",
    "#.##.#.#######.#.##.#",
    "#....#....#....#....#",
    "####.####.#.####.####",
    "####.#.........#.####",
    "####.#.##---##.#.####",
    "......#       #......",
    "####.#.#######.#.####",
    "####.#.........#.####",
    "####.#.#######.#.####",
    "#.........#.........#",
    "#.##.####.#.####.##.#",
    "#o.#...... ......#.o#",
    "##.#.#.#######.#.#.##",
    "#....#....#....#....#",
    "#.######.#.#.######.#",
    "#...................#",
    "#####################"
};
static const int dir_x[4] = {0, -1, 0, 1};
static const int dir_y[4] = {-1, 0, 1, 0};

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    header_dirty = 1;
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

/* geometria das celulas */
#ifdef SG6
#define CELL_OX 0
#define CELL_OY 3
#define CELL_W 3
#define CELL_H 2
#else
#define CELL_OX 1
#define CELL_OY 16
#define CELL_W 6
#define CELL_H 8
#endif

static void cell_rect(int cx, int cy, int ix, int iy,
                      int w, int h, unsigned char c)
{
#ifdef SG6
    rect_el(CELL_OX + cx * CELL_W + ix,
            CELL_OY + cy * CELL_H + iy, w, h, c);
#else
    rect(CELL_OX + cx * CELL_W + ix,
         CELL_OY + cy * CELL_H + iy, w, h, c);
#endif
}

static void draw_cell(int cx, int cy)
{
    char t = maze[cy][cx];
    unsigned char d = dots[cy * 21 + cx];
#ifdef SG6
    cell_rect(cx, cy, 0, 0, 3, 2, C_BG);
    if (t == '#')
        cell_rect(cx, cy, 0, 0, 3, 2, C_WALL);
    else if (t == '-')
        cell_rect(cx, cy, 0, 0, 3, 1, C_TXT);
    else if (d == 1)
        cell_rect(cx, cy, 1, 0, 1, 1, C_DOT);
    else if (d == 2 && (frame_no & 16) == 0)
        cell_rect(cx, cy, 1, 0, 1, 2, C_DOT);
    if (fruit_on && cx == 10 && cy == 11)
        cell_rect(cx, cy, 0, 0, 3, 2, C_FRUIT);
#else
    cell_rect(cx, cy, 0, 0, 6, 8, C_BG);
    if (t == '#')
        cell_rect(cx, cy, 0, 1, 6, 6, C_WALL);
    else if (t == '-')
        cell_rect(cx, cy, 0, 3, 6, 2, C_TXT);
    else if (d == 1)
        cell_rect(cx, cy, 2, 3, 2, 2, C_DOT);
    else if (d == 2 && (frame_no & 16) == 0)
        cell_rect(cx, cy, 1, 2, 4, 4, C_DOT);
    if (fruit_on && cx == 10 && cy == 11) {
        cell_rect(cx, cy, 1, 3, 4, 4, C_FRUIT);
        cell_rect(cx, cy, 3, 1, 1, 2, C_ACC);
    }
#endif
}

static void draw_player(void)
{
#ifdef SG6
    cell_rect(px, py, 0, 0, 3, 2, C_PLAYER);
    if (pdir == 0) cell_rect(px, py, 1, 0, 1, 1, C_BG);
    if (pdir == 2) cell_rect(px, py, 1, 1, 1, 1, C_BG);
    if (pdir == 1) cell_rect(px, py, 0, 0, 1, 1, C_BG);
    if (pdir == 3) cell_rect(px, py, 2, 0, 1, 1, C_BG);
#else
    cell_rect(px, py, 1, 1, 4, 6, C_PLAYER);
    cell_rect(px, py, 0, 2, 6, 4, C_PLAYER);
    if (pdir == 0) cell_rect(px, py, 2, 0, 2, 4, C_BG);
    if (pdir == 2) cell_rect(px, py, 2, 4, 2, 4, C_BG);
    if (pdir == 1) cell_rect(px, py, 0, 3, 3, 2, C_BG);
    if (pdir == 3) cell_rect(px, py, 3, 3, 3, 2, C_BG);
#endif
}

static unsigned char ghost_color(int i)
{
#if defined(SG6) || defined(MONO)
    (void)i;
    return C_GHOST;
#else
    static const unsigned char gc[4] = {3, 0, 3, 0};
    return gc[i];
#endif
}

static void draw_ghost(int i)
{
    unsigned char c = ghost_color(i);
    if (fright_timer > 0) {
#ifdef SG6
        c = 0;
#else
        c = C_TXT;
#endif
        if (fright_timer < 60 && (frame_no & 8))
            c = C_DANGER;
    }
#ifdef SG6
    cell_rect(gx[i], gy[i], 0, 0, 3, 2, c);
    cell_rect(gx[i], gy[i], 0, 0, 1, 1, C_BG);
    cell_rect(gx[i], gy[i], 2, 0, 1, 1, C_BG);
#else
    cell_rect(gx[i], gy[i], 1, 0, 4, 7, c);
    cell_rect(gx[i], gy[i], 0, 2, 6, 5, c);
    cell_rect(gx[i], gy[i], 1, 2, 1, 2, C_BG);
    cell_rect(gx[i], gy[i], 4, 2, 1, 2, C_BG);
    cell_rect(gx[i], gy[i], 0, 7, 1, 1, C_BG);
    cell_rect(gx[i], gy[i], 3, 7, 1, 1, C_BG);
    cell_rect(gx[i], gy[i], 5, 7, 1, 1, C_BG);
#endif
}

static void draw_actors(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_ghost(i);
    draw_player();
}

static void restore_one(int cx, int cy)
{
    draw_cell(cx, cy);
#ifdef SG6
    /* a cor do SG6 e por byte 2x3: redesenha as
     * vizinhas p/ apagar o rastro de cor do ator */
    if (cx > 0) draw_cell(cx - 1, cy);
    if (cx < 20) draw_cell(cx + 1, cy);
    if (cy > 0) draw_cell(cx, cy - 1);
    if (cy < 20) draw_cell(cx, cy + 1);
#endif
}

static void restore_actors(void)
{
    int i;
    restore_one(px, py);
    for (i = 0; i < 4; i++)
        restore_one(gx[i], gy[i]);
}

static void draw_header(void)
{
    char buf[28];
    buf[0] = 0;
    pair(buf, "PTS ", score);
    pair(buf, " VID ", lives);
    pair(buf, " F", level);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", hi_score);
    pair(buf, " RESTAM ", dots_left);
    small_text_at(8, buf, C_ACC);
#endif
    header_dirty = 0;
}

static void draw_maze(void)
{
    int x, y;
    clear_screen();
    for (y = 0; y < 21; y++)
        for (x = 0; x < 21; x++)
            draw_cell(x, y);
    draw_header();
    draw_actors();
}

static int passable(int x, int y, int ghost)
{
    char t;
    if (y < 0 || y > 20)
        return 0;
    x = (x + 21) % 21;
    t = maze[y][x];
    if (t == '#')
        return 0;
    if (t == '-' && !ghost)
        return 0;
    return 1;
}

static void reset_positions(void)
{
    px = 10; py = 15; pdir = 1; want_dir = 1;
    gx[0] = 10; gy[0] = 7; gdir[0] = 1; gstate[0] = 2;
    gx[1] = 9;  gy[1] = 9; gdir[1] = 0; gstate[1] = 0;
    gx[2] = 10; gy[2] = 9; gdir[2] = 0; gstate[2] = 0;
    gx[3] = 11; gy[3] = 9; gdir[3] = 0; gstate[3] = 0;
    gwait[0] = 0; gwait[1] = 60;
    gwait[2] = 150; gwait[3] = 240;
    fright_timer = 0;
    chain = 0;
}

static void setup_level(void)
{
    int x, y;
    dots_left = 0;
    dots_eaten = 0;
    fruit_on = 0;
    for (y = 0; y < 21; y++)
        for (x = 0; x < 21; x++) {
            char t = maze[y][x];
            dots[y * 21 + x] = 0;
            if (t == '.') {
                dots[y * 21 + x] = 1;
                dots_left++;
            } else if (t == 'o') {
                dots[y * 21 + x] = 2;
                dots_left++;
            }
        }
    reset_positions();
    pause_timer = 45;
    draw_maze();
    game_state = 2;
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    level = 1;
    games++;
    ghost_eaten_total = 0;
    deaths = 0;
    end_reason = 0;
    rng_state = (unsigned int)(frame_no * 97 + 12345);
    sync_score();
    setup_level();
}

static void banner(const char *s)
{
#ifdef SG6
    text_at(22, s, C_TXT);
#else
    text_at(88, s, C_TXT);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "ZUCKMAN", "COMA OS PONTOS", "FUJA DOS 4",
        "FANTASMAS", "H AJUDA", "M TECLADO 9 JOY"
    };
    clear_screen();
    panel_lines(ls, 6, 1);
#ifdef SG6
    text_at(32, "PREPARADO POR", C_ACC);
    text_at(36, "MARCELO COELHO", C_ACC);
    text_at(40, "SILVA", C_ACC);
    text_at(44, "ZX81 1982", C_TXT);
#else
    small_text_at(120, "PREPARADO POR", C_ACC);
    small_text_at(130, "MARCELO COELHO SILVA", C_ACC);
    small_text_at(144, "ORIGINAL ZX81 1982", C_TXT);
    small_text_at(160, "PONTO 10 PODER 50", C_TXT);
    small_text_at(172, "FRUTA 100", C_TXT);
#endif
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "AJUDA", "O P ESQ DIR", "A BAIXO I CIMA",
        "5 8 7 6 TAMBEM", "PODER INVERTE", "A CACA",
        "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 7, 1);
    game_state = 1;
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    panel_line(2, "FIM DE JOGO", C_DANGER);
    buf[0] = 0;
    pair(buf, "PTS ", score);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RECORDE ", hi_score);
    panel_line(5, buf, C_ACC);
    panel_line(7, "M VOLTA", C_TXT);
    game_state = 4;
}

static void add_score(int v)
{
    score += v;
    sync_score();
}

static void player_eat(void)
{
    unsigned char d = dots[py * 21 + px];
    if (d == 1) {
        dots[py * 21 + px] = 0;
        dots_left--;
        dots_eaten++;
        add_score(10);
        sfx_ok();
    } else if (d == 2) {
        int i;
        dots[py * 21 + px] = 0;
        dots_left--;
        dots_eaten++;
        add_score(50);
        fright_timer = 210;
        chain = 0;
        for (i = 0; i < 4; i++)
            if (gstate[i] == 2)
                gdir[i] = (gdir[i] + 2) & 3;
        sfx_flag();
    }
    if (dots_eaten == 70 && !fruit_on)
        fruit_on = 1;
    if (fruit_on && px == 10 && py == 11) {
        fruit_on = 0;
        add_score(100 * level);
        sfx_fanfare();
    }
}

static void move_player(void)
{
    int nx, ny;
    nx = px + dir_x[want_dir];
    ny = py + dir_y[want_dir];
    if (passable(nx, ny, 0))
        pdir = want_dir;
    nx = px + dir_x[pdir];
    ny = py + dir_y[pdir];
    if (passable(nx, ny, 0)) {
        px = (nx + 21) % 21;
        py = ny;
        player_eat();
    }
}

static void ghost_target(int i, int *tx, int *ty)
{
    if (i == 0) {
        *tx = px; *ty = py;
    } else if (i == 1) {
        *tx = px + dir_x[pdir] * 4;
        *ty = py + dir_y[pdir] * 4;
    } else if (i == 2) {
        *tx = px + (px - gx[0]);
        *ty = py + (py - gy[0]);
    } else {
        int d = px - gx[i];
        if (d < 0) d = -d;
        if (d > 8) {
            *tx = px; *ty = py;
        } else {
            *tx = 1; *ty = 19;
        }
    }
}

static void move_ghost(int i)
{
    int d, best_dir, best_val, tx, ty, rev;
    if (gstate[i] == 0) {
        if (gwait[i] > 0) {
            gwait[i] -= 5;
            return;
        }
        gstate[i] = 1;
    }
    if (gstate[i] == 1) {
        if (gx[i] < 10) gx[i]++;
        else if (gx[i] > 10) gx[i]--;
        else if (gy[i] > 7) gy[i]--;
        if (gx[i] == 10 && gy[i] == 7) {
            gstate[i] = 2;
            gdir[i] = 1;
        }
        return;
    }
    ghost_target(i, &tx, &ty);
    rev = (gdir[i] + 2) & 3;
    best_dir = -1;
    best_val = fright_timer > 0 ? -1 : 10000;
    for (d = 0; d < 4; d++) {
        int nx, ny, vx, vy, val;
        if (d == rev)
            continue;
        nx = gx[i] + dir_x[d];
        ny = gy[i] + dir_y[d];
        if (!passable(nx, ny, 0))
            continue;
        vx = (nx + 21) % 21 - tx;
        vy = ny - ty;
        val = vx * vx + vy * vy + rnd(6);
        if (fright_timer > 0) {
            if (val > best_val) {
                best_val = val;
                best_dir = d;
            }
        } else if (val < best_val) {
            best_val = val;
            best_dir = d;
        }
    }
    if (best_dir < 0)
        best_dir = rev;
    gdir[i] = best_dir;
    gx[i] = (gx[i] + dir_x[best_dir] + 21) % 21;
    gy[i] += dir_y[best_dir];
}

static int check_collision(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (gstate[i] != 2)
            continue;
        if (gx[i] != px || gy[i] != py)
            continue;
        if (fright_timer > 0) {
            static const int pts[4] = {200, 400, 800, 1600};
            add_score(pts[chain & 3]);
            chain++;
            ghost_eaten_total++;
            gx[i] = 9 + (i & 1) * 2;
            gy[i] = 9;
            gstate[i] = 0;
            gwait[i] = 90;
            sfx_fanfare();
            draw_cell(px, py);
            draw_player();
        } else {
            return 1;
        }
    }
    return 0;
}

static void player_dies(void)
{
    deaths++;
    lives--;
    sync_score();
    sfx_boom();
    if (lives <= 0) {
        end_reason = 1;
        draw_game_over();
        return;
    }
    banner("PEGARAM VOCE");
    pause_timer = 60;
    reset_positions();
    draw_maze();
    banner("PRONTO");
}

static void update_game(int input)
{
    int pstep, gstep, gperiod;
    if (input & MOVE_UP) want_dir = 0;
    if (input & MOVE_LEFT) want_dir = 1;
    if (input & MOVE_DOWN) want_dir = 2;
    if (input & MOVE_RIGHT) want_dir = 3;
    if (pause_timer > 0) {
        if (header_dirty)
            draw_header();
        pause_timer--;
        if (pause_timer == 0)
            draw_maze();
        return;
    }
    if (fright_timer > 0)
        fright_timer--;
    if ((frame_no & 15) == 0) {
        /* pisca as pastilhas (celulas livres) */
        static const int pcx[4] = {1, 19, 1, 19};
        static const int pcy[4] = {1, 1, 15, 15};
        int i;
        for (i = 0; i < 4; i++)
            if (dots[pcy[i] * 21 + pcx[i]] == 2
                && !(px == pcx[i] && py == pcy[i]))
                draw_cell(pcx[i], pcy[i]);
    }
    gperiod = 5 - level / 2;
    if (gperiod < 3) gperiod = 3;
    if (fright_timer > 0) gperiod += 2;
    pstep = (frame_no % 4) == 0;
    gstep = (frame_no % gperiod) == 0;
    if (!pstep && !gstep) {
        if (header_dirty && (frame_no % 30) == 0)
            draw_header();
        return;
    }
    if (check_collision()) {
        player_dies();
        return;
    }
    restore_actors();
    if (pstep) {
        move_player();
        if (dots_left <= 0) {
            level++;
            add_score(500);
            sfx_fanfare();
            setup_level();
            banner("FASE NOVA");
            return;
        }
        if (check_collision()) {
            player_dies();
            return;
        }
    }
    if (gstep) {
        int i;
        for (i = 0; i < 4; i++)
            move_ghost(i);
        if (check_collision()) {
            player_dies();
            return;
        }
    }
    draw_actors();
    if (header_dirty && (frame_no % 30) == 0)
        draw_header();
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
    score = 0;
    hi_score = 0;
    games = 0;
    lives = 3;
    level = 1;
    frame_no = 0;
    end_reason = 0;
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
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
            } else {
                update_game(input);
            }
        }
        frame_wait();
    }
    return 0;
}
