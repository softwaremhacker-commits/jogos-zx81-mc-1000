/*
 * GLOOPS ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 53 pedia Barbarian,
 * mas nenhuma edicao ZX81 dele se confirmou em
 * descricoes publicas: Barbarian: The Ultimate
 * Warrior (Palace Software, 1987) saiu para ZX
 * Spectrum 48K, Commodore 64, Amstrad CPC, BBC
 * Micro, Electron, Amiga, Atari ST, Apple II e
 * MS-DOS, sem ZX81 (Wikipedia e listas de
 * plataformas; o outro Barbarian, da Melbourne
 * House, tambem e Spectrum). Entra GLOOPS, classico
 * com edicao ZX81 confirmada e ainda nao convertido
 * (conferido nos slugs do repositorio - ha
 * gobbleman, pac-man, puckman e super-glooper, mas
 * nao gloops - e nas pastas ja criadas da sequencia
 * 53: booster, roman-empire e treasure-quest, sem
 * repetir International Karate, The Way of the
 * Exploding Fist e IK+): Gloops (Quicksilva, 1983,
 * ZX81 16K, na fita dupla Galaxians & Gloops),
 * versao do jogo de labirinto de arcade descrita
 * publicamente com o "Gobbler" comendo pilulas de
 * comida de cerca de 10 pontos, fantasmas que comem
 * o jogador se o alcancam, pilulas de poder que
 * invertem a cacada por um tempo e valem 100 pontos
 * por fantasma alcancado, 10 labirintos a escolher
 * e velocidade selecionavel em 10 passos (0 a 9)
 * (resenhas ZX Computing e Sinclair User; Sinclair
 * Library). Recriacao original em C (z88dk,
 * +mc1000) a partir dessas descricoes publicas;
 * nenhuma ROM baixada, nenhum codigo, desenho ou
 * som do original copiado - desenhos e sons sao
 * proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 53 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so celula que
 * muda), quem comeca escolhe teclado/joystick (Q e
 * o baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS < $4000. Sem soma de comparacoes
 * booleanas.
 *
 * Regras: comer todas as pilulas do labirinto
 * (10 pontos) fugindo dos 4 fantasmas; pilula de
 * poder (50) deixa cacar os fantasmas por um tempo
 * (100 cada). No titulo, A escolhe o labirinto
 * (0 a 9) e S a velocidade dos fantasmas (0 rapido
 * a 9 lento); limpar o labirinto passa ao seguinte.
 * 3 vidas. Adaptacoes no README.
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
#define C_SHIP    1
#define C_ENEMY   3
#define C_LASER   1
#define C_PLANET  1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_SHIP    0
#define C_ENEMY   0
#define C_LASER   0
#define C_PLANET  0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#define C_BORDER  0
#else
/* CG6: fundo azul, paredes verdes, jogador amarelo */
#define C_BG      2
#define C_SHIP    1
#define C_ENEMY   3
#define C_LASER   1
#define C_PLANET  0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  1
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
static unsigned char ev_prev;
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A S na matriz */
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xF7};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x04};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'S'};
    unsigned char cur = 0;
    int i;
    for (i = 0; i < 8; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned char)(1 << i);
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
 * Gloops: labirinto 15x18 celulas de 8x8 na tela
 * logica 128x192 (SG6 amostra /2 em x e /4 em y,
 * celula de 4x2 elementos; placar em letras de
 * bloco). Desenho incremental: so a celula que muda
 * (jogador, fantasma, pilula) e redesenhada. */

#define COLS 15
#define ROWS 18
#define MAZE_Y 32

int game_state;   /* 0 titulo 1 ajuda 2 jogo 4 fim */
unsigned int score, hi_score;
int games, frame_no, level, maze_no, speed_no;
int lives, dots_left, dots_eaten, power_eaten;
int ghosts_eaten, deaths, end_reason;
int player_x, player_y, power_timer;
unsigned char maze_cells[COLS * ROWS];
int ghost_x[4], ghost_y[4];

int want_dir;
static int player_dir, player_timer;
static int ghost_dir[4], ghost_timer[4], ghost_wait[4];
static int prev_input, confirm_lock, pause_timer;
static int power_x[4], power_y[4], power_on[4];
static unsigned int rng_state;
static char msg_buf[24];
static unsigned char bfs_dist[COLS * ROWS];
static int bfs_queue[COLS * ROWS];

static const int dir_x[4] = {1, -1, 0, 0};
static const int dir_y[4] = {0, 0, 1, -1};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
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
        v = -v;
    }
    num_to_str(num, v);
    scat(buf, num);
}

static void rect_log(int x, int y, int w, int h,
                     unsigned char c)
{
    if (w <= 0 || h <= 0)
        return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    {
        int ew = (x + w - 1) / 2 - x / 2 + 1;
        int eh = (y + h - 1) / 4 - y / 4 + 1;
        rect_el(x / 2, y / 4, ew, eh, c);
    }
#else
    rect(x, y, w, h, c);
#endif
}

static int cell_at(int x, int y)
{
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS)
        return 1;
    return maze_cells[y * COLS + x];
}

static int free_cell(int x, int y)
{
    return cell_at(x, y) != 1;
}

static void draw_cell(int x, int y)
{
#ifdef SG6
    /* celula de 4x2 elementos; cor e por byte (2x3
     * elementos), por isso parede/pilula/jogador
     * dividem o amarelo e o preto e so bit zerado */
    int ex = 2 + x * 4, ey = MAZE_Y / 4 + y * 2;
    int c = cell_at(x, y);
    int i;
    rect_el(ex, ey, 4, 2, C_BG);
    if (c == 1) {
        rect_el(ex, ey, 4, 2, C_PLANET);
        rect_el(ex + 1, ey, 2, 2, C_BG);
    } else if (c == 2) {
        rect_el(ex + 1, ey, 1, 1, C_TXT);
    } else if (c == 3) {
        if ((frame_no >> 4) & 1)
            rect_el(ex + 1, ey, 2, 2, C_DANGER);
        else
            rect_el(ex + 1, ey, 1, 1, C_TXT);
    }
    for (i = 0; i < 4; i++)
        if (ghost_wait[i] <= 0
            && ghost_x[i] == x && ghost_y[i] == y)
            rect_el(ex + 1, ey, 2, 2,
                    power_timer > 0 ? C_ACC : C_ENEMY);
    if (player_x == x && player_y == y) {
        rect_el(ex + 1, ey, 2, 2, C_SHIP);
        if (player_dir == 0)
            rect_el(ex + 2, ey, 1, 1, C_BG);
        else if (player_dir == 1)
            rect_el(ex + 1, ey, 1, 1, C_BG);
        else if (player_dir == 2)
            rect_el(ex + 1, ey + 1, 1, 1, C_BG);
        else
            rect_el(ex + 1, ey, 1, 1, C_BG);
    }
    return;
#else
    int sx = 4 + x * 8, sy = MAZE_Y + y * 8;
    int c = cell_at(x, y);
    int i;
    rect_log(sx, sy, 8, 8, C_BG);
    if (c == 1) {
        rect_log(sx, sy, 8, 8, C_PLANET);
        rect_log(sx + 2, sy + 2, 4, 4, C_BG);
    } else if (c == 2) {
        rect_log(sx + 3, sy + 3, 2, 2, C_TXT);
    } else if (c == 3) {
        if ((frame_no >> 4) & 1)
            rect_log(sx + 2, sy + 2, 4, 4, C_DANGER);
        else
            rect_log(sx + 3, sy + 3, 2, 2, C_TXT);
    }
    for (i = 0; i < 4; i++) {
        if (ghost_wait[i] <= 0
            && ghost_x[i] == x && ghost_y[i] == y) {
            if (power_timer > 0) {
#ifdef MONO
                rect_log(sx + 1, sy + 1, 6, 1, C_TXT);
                rect_log(sx + 1, sy + 6, 6, 1, C_TXT);
                rect_log(sx + 1, sy + 1, 1, 6, C_TXT);
                rect_log(sx + 6, sy + 1, 1, 6, C_TXT);
#else
                rect_log(sx + 1, sy + 1, 6, 6, C_ACC);
                rect_log(sx + 2, sy + 3, 1, 2, C_BG);
                rect_log(sx + 5, sy + 3, 1, 2, C_BG);
#endif
            } else {
                rect_log(sx + 1, sy + 1, 6, 6, C_ENEMY);
                rect_log(sx + 2, sy + 3, 1, 2, C_TXT);
                rect_log(sx + 5, sy + 3, 1, 2, C_TXT);
            }
        }
    }
    if (player_x == x && player_y == y) {
        rect_log(sx + 1, sy + 1, 6, 6, C_SHIP);
        /* boca na direcao do movimento */
        if (player_dir == 0)
            rect_log(sx + 5, sy + 3, 2, 2, C_BG);
        else if (player_dir == 1)
            rect_log(sx + 1, sy + 3, 2, 2, C_BG);
        else if (player_dir == 2)
            rect_log(sx + 3, sy + 5, 2, 2, C_BG);
        else
            rect_log(sx + 3, sy + 1, 2, 2, C_BG);
    }
#endif
}

static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " VID ", lives);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "LAB", maze_no);
    pair(buf, " VEL", speed_no);
    pair(buf, " NIV", level);
    panel_line(1, buf, C_ACC);
}

static void draw_scene(void)
{
    int x, y;
    clear_screen();
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            draw_cell(x, y);
    draw_header();
    panel_line(11, msg_buf, C_ACC);
}

static void set_msg(const char *s)
{
    msg_buf[0] = 0;
    scat(msg_buf, s);
    panel_line(11, msg_buf, C_ACC);
}

static void draw_title(void)
{
    char buf[24];
    int i;
    clear_screen();
    panel_line(1, "GLOOPS", C_TXT);
    /* fileira de pilulas, jogador e fantasmas */
    for (i = 0; i < 6; i++)
        rect_log(8 + i * 12, 52, 2, 2, C_TXT);
    rect_log(80, 49, 8, 8, C_SHIP);
    rect_log(85, 52, 3, 2, C_BG);
    rect_log(96, 49, 8, 8, C_ENEMY);
    rect_log(98, 52, 1, 2, C_TXT);
    rect_log(101, 52, 1, 2, C_TXT);
    rect_log(112, 49, 8, 8, C_ENEMY);
    rect_log(114, 52, 1, 2, C_TXT);
    rect_log(117, 52, 1, 2, C_TXT);
    buf[0] = 0;
    pair(buf, "A LABIRINTO ", maze_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "S VELOCIDADE ", speed_no);
    panel_line(6, buf, C_ACC);
    panel_line(7, "H AJUDA", C_TXT);
    panel_line(8, "M COMECA", C_ACC);
    panel_line(9, "FOGO JOYSTICK", C_TXT);
    if (hi_score > 0) {
        buf[0] = 0;
        pair(buf, "RECORDE ", (int)hi_score);
        panel_line(10, buf, C_ACC);
    }
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "COMA AS PILULAS",
        "10 PONTOS CADA", "FUJA DOS",
        "FANTASMAS", "PILULA DE PODER",
        "CACE FANTASMAS", "100 PONTOS CADA",
        "LIMPE LABIRINTO", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    char buf[24];
    clear_screen();
    panel_line(2, "FIM DE JOGO", C_TXT);
    panel_line(3, "OS FANTASMAS", C_DANGER);
    panel_line(4, "VENCERAM", C_DANGER);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level);
    pair(buf, " FANT ", ghosts_eaten);
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_ACC);
}

/* labirinto: salas nas coordenadas impares ligadas
 * por arvore geradora sorteada pela semente do
 * numero do labirinto (toda sala alcancavel), com
 * algumas paredes a mais removidas para criar
 * atalhos. Pilula em toda celula livre. */
static void build_maze(void)
{
    int x, y, i, top, cx, cy;
    rng_state = (unsigned int)(977 + maze_no * 131
                               + level * 17);
    for (i = 0; i < COLS * ROWS; i++) {
        maze_cells[i] = 1;
        bfs_dist[i] = 0;
    }
    for (y = 1; y < ROWS - 1; y += 2)
        for (x = 1; x < COLS - 1; x += 2)
            maze_cells[y * COLS + x] = 2;
    /* DFS iterativa pelas salas (7x8) */
    top = 0;
    bfs_queue[top++] = 1 * COLS + 1;
    bfs_dist[1 * COLS + 1] = 1;
    while (top > 0) {
        int opts[4], n = 0, d;
        cx = bfs_queue[top - 1] % COLS;
        cy = bfs_queue[top - 1] / COLS;
        for (d = 0; d < 4; d++) {
            int nx = cx + dir_x[d] * 2;
            int ny = cy + dir_y[d] * 2;
            if (nx < 1 || nx >= COLS - 1
                || ny < 1 || ny >= ROWS - 1)
                continue;
            if (bfs_dist[ny * COLS + nx])
                continue;
            opts[n++] = d;
        }
        if (n == 0) {
            top--;
            continue;
        }
        d = opts[rng() % n];
        maze_cells[(cy + dir_y[d]) * COLS
                   + cx + dir_x[d]] = 2;
        cx += dir_x[d] * 2;
        cy += dir_y[d] * 2;
        bfs_dist[cy * COLS + cx] = 1;
        bfs_queue[top++] = cy * COLS + cx;
    }
    /* atalhos: remove parede entre duas celulas livres */
    for (y = 1; y < ROWS - 1; y++) {
        for (x = 1; x < COLS - 1; x++) {
            if (maze_cells[y * COLS + x] != 1)
                continue;
            if ((maze_cells[y * COLS + x - 1] != 1
                 && maze_cells[y * COLS + x + 1] != 1)
                || (maze_cells[(y - 1) * COLS + x] != 1
                    && maze_cells[(y + 1) * COLS + x] != 1)) {
                if ((rng() % 100) < 28)
                    maze_cells[y * COLS + x] = 2;
            }
        }
    }
    /* largada e casa dos fantasmas sem pilula */
    maze_cells[15 * COLS + 1] = 0;
    maze_cells[7 * COLS + 7] = 0;
    maze_cells[7 * COLS + 9] = 0;
    maze_cells[9 * COLS + 7] = 0;
    maze_cells[9 * COLS + 9] = 0;
    dots_left = 0;
    for (i = 0; i < COLS * ROWS; i++)
        if (maze_cells[i] == 2)
            dots_left++;
    /* 4 pilulas de poder perto dos cantos */
    power_x[0] = 1;  power_y[0] = 1;
    power_x[1] = 13; power_y[1] = 1;
    power_x[2] = 1;  power_y[2] = 13;
    power_x[3] = 13; power_y[3] = 15;
    for (i = 0; i < 4; i++) {
        int px = power_x[i], py = power_y[i];
        if (maze_cells[py * COLS + px] == 2)
            dots_left--;
        maze_cells[py * COLS + px] = 3;
        power_on[i] = 1;
    }
}

static void reset_positions(void)
{
    int i;
    player_x = 1;
    player_y = 15;
    player_dir = 0;
    want_dir = 0;
    player_timer = 0;
    power_timer = 0;
    for (i = 0; i < 4; i++) {
        ghost_x[i] = 7 + (i & 1) * 2;
        ghost_y[i] = 7 + (i >> 1) * 2;
        ghost_dir[i] = i;
        ghost_timer[i] = i * 2;
        ghost_wait[i] = i * 45;
    }
}

static void setup_level(void)
{
    build_maze();
    reset_positions();
    msg_buf[0] = 0;
    scat(msg_buf, "COMA PILULAS!");
    draw_scene();
    pause_timer = 20;
}

static void setup_game(void)
{
    games++;
    level = 1;
    lives = 3;
    score = 0;
    dots_eaten = 0;
    power_eaten = 0;
    ghosts_eaten = 0;
    deaths = 0;
    end_reason = 0;
    rng_state = (unsigned int)(4241 + games * 733
                               + maze_no * 97);
    sync_score();
    confirm_lock = 1;
    game_state = 2;
    setup_level();
}

static void finish(void)
{
    end_reason = 1;
    sync_score();
    game_state = 4;
    draw_game_over();
    sfx_bad();
}

static void compute_bfs(void)
{
    int i, head, tail;
    for (i = 0; i < COLS * ROWS; i++)
        bfs_dist[i] = 255;
    head = 0;
    tail = 0;
    bfs_queue[tail++] = player_y * COLS + player_x;
    bfs_dist[player_y * COLS + player_x] = 0;
    while (head < tail) {
        int cur = bfs_queue[head++];
        int cx = cur % COLS, cy = cur / COLS;
        for (i = 0; i < 4; i++) {
            int nx = cx + dir_x[i];
            int ny = cy + dir_y[i];
            int ni = ny * COLS + nx;
            if (nx < 0 || nx >= COLS
                || ny < 0 || ny >= ROWS)
                continue;
            if (maze_cells[ni] == 1
                || bfs_dist[ni] != 255)
                continue;
            bfs_dist[ni] =
                (unsigned char)(bfs_dist[cur] + 1);
            bfs_queue[tail++] = ni;
        }
    }
}

static void check_collision(void)
{
    int i;
    if (game_state != 2 || pause_timer > 0)
        return;
    for (i = 0; i < 4; i++) {
        if (ghost_wait[i] > 0)
            continue;
        if (ghost_x[i] != player_x
            || ghost_y[i] != player_y)
            continue;
        if (power_timer > 0) {
            score += 100;
            ghosts_eaten++;
            sync_score();
            draw_header();
            set_msg("FANTASMA COMIDO");
            sfx_flag();
            ghost_x[i] = 7 + (i & 1) * 2;
            ghost_y[i] = 7 + (i >> 1) * 2;
            ghost_wait[i] = 60;
            draw_cell(player_x, player_y);
            draw_cell(ghost_x[i], ghost_y[i]);
        } else {
            deaths++;
            lives--;
            draw_header();
            sfx_boom();
            if (lives <= 0) {
                finish();
                return;
            }
            set_msg("PEGO!");
            reset_positions();
            draw_scene();
            pause_timer = 30;
            return;
        }
    }
}

static void move_player(void)
{
    int nx, ny, c;
    if (free_cell(player_x + dir_x[want_dir],
                  player_y + dir_y[want_dir]))
        player_dir = want_dir;
    nx = player_x + dir_x[player_dir];
    ny = player_y + dir_y[player_dir];
    if (!free_cell(nx, ny))
        return;
    {
        int ox = player_x, oy = player_y;
        player_x = nx;
        player_y = ny;
        draw_cell(ox, oy);
    }
    c = cell_at(nx, ny);
    if (c == 2) {
        maze_cells[ny * COLS + nx] = 0;
        dots_left--;
        dots_eaten++;
        score += 10;
        sync_score();
        if ((dots_eaten & 15) == 0)
            draw_header();
    } else if (c == 3) {
        int i;
        maze_cells[ny * COLS + nx] = 0;
        power_eaten++;
        score += 50;
        power_timer = 180;
        sync_score();
        draw_header();
        set_msg("CACE FANTASMAS!");
        sfx_flag();
        for (i = 0; i < 4; i++)
            if (power_x[i] == nx && power_y[i] == ny)
                power_on[i] = 0;
    }
    draw_cell(player_x, player_y);
    if (dots_left <= 0) {
        level++;
        maze_no = (maze_no + 1) % 10;
        set_msg("LIMPO!");
        sfx_fanfare();
        setup_level();
        draw_header();
        return;
    }
    check_collision();
}

static int ghost_interval(void)
{
    int v = 2 + speed_no / 2 - (level - 1) / 2;
    if (v < 2)
        v = 2;
    return v;
}

static void move_ghost(int i)
{
    int d, best_dir, best_val, rev;
    rev = ghost_dir[i] ^ 1;
    best_dir = -1;
    best_val = power_timer > 0 ? -1 : 999;
    for (d = 0; d < 4; d++) {
        int nx, ny, v;
        if (d == rev)
            continue;
        nx = ghost_x[i] + dir_x[d];
        ny = ghost_y[i] + dir_y[d];
        if (!free_cell(nx, ny))
            continue;
        v = bfs_dist[ny * COLS + nx];
        if (power_timer > 0) {
            if (v > best_val) {
                best_val = v;
                best_dir = d;
            }
        } else if (v < best_val) {
            best_val = v;
            best_dir = d;
        }
    }
    if (best_dir < 0)
        best_dir = rev;
    /* um desvio ocasional, para nao serem perfeitos */
    if (power_timer <= 0 && (rng() % 8) == 0) {
        d = (int)(rng() % 4);
        if (d != rev
            && free_cell(ghost_x[i] + dir_x[d],
                         ghost_y[i] + dir_y[d]))
            best_dir = d;
    }
    {
        int ox = ghost_x[i], oy = ghost_y[i];
        ghost_dir[i] = best_dir;
        ghost_x[i] += dir_x[best_dir];
        ghost_y[i] += dir_y[best_dir];
        draw_cell(ox, oy);
        draw_cell(ghost_x[i], ghost_y[i]);
    }
}

static void update_game(void)
{
    int i;
    if (pause_timer > 0) {
        pause_timer--;
        return;
    }
    if (power_timer > 0) {
        power_timer--;
        if (power_timer == 0) {
            for (i = 0; i < 4; i++)
                if (ghost_wait[i] <= 0)
                    draw_cell(ghost_x[i], ghost_y[i]);
            set_msg("PODER ACABOU");
        }
    }
    player_timer++;
    if (player_timer >= 2) {
        player_timer = 0;
        move_player();
        if (game_state != 2)
            return;
    }
    for (i = 0; i < 4; i++) {
        if (ghost_wait[i] > 0) {
            ghost_wait[i]--;
            if (ghost_wait[i] == 0)
                draw_cell(ghost_x[i], ghost_y[i]);
            continue;
        }
        ghost_timer[i]++;
        if (ghost_timer[i] >= ghost_interval()) {
            ghost_timer[i] = 0;
            compute_bfs();
            move_ghost(i);
            check_collision();
            if (game_state != 2)
                return;
        }
    }
    /* pilulas de poder piscando */
    if ((frame_no & 15) == 0) {
        for (i = 0; i < 4; i++)
            if (power_on[i])
                draw_cell(power_x[i], power_y[i]);
    }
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
    maze_no = 0;
    speed_no = 4;
    level = 1;
    lives = 3;
    rng_state = 4241;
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
    prev_input = 0;
    confirm_lock = 0;
    pause_timer = 0;
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (!(input & MOVE_FIRE))
            confirm_lock = 0;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                maze_no = (maze_no + 1) % 10;
                draw_title();
            } else if (ev_char == 'S') {
                speed_no = (speed_no + 1) % 10;
                draw_title();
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
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else {
                if (input & MOVE_RIGHT)
                    want_dir = 0;
                else if (input & MOVE_LEFT)
                    want_dir = 1;
                else if (input & MOVE_DOWN)
                    want_dir = 2;
                else if (input & MOVE_UP)
                    want_dir = 3;
                update_game();
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
