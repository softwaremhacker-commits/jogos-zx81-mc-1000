/*
 * KRAKIT ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 55 pedia Strider, mas
 * nenhuma edicao ZX81 dele se confirmou em
 * descricoes publicas: Strider (U.S. Gold, 1989) e
 * ZX Spectrum 48K/128K (Spectrum Computing e
 * Sinclair Library), sem ZX81. Entra KRAKIT,
 * classico com edicao ZX81 confirmada e ainda nao
 * convertido (conferido nos slugs do repositorio e
 * nas pastas ja criadas da sequencia 55:
 * fortress-of-zorlac, pac-rabbit e raider): Krakit
 * (Artic Computing, 1982, ZX81 16K e Spectrum),
 * concurso de enigmas em que cada uma das 12 pistas
 * pede nome de pais, cidade e um numero, com menu,
 * exemplo resolvido e animacao de chave girando na
 * fechadura (Centre for Computing History e
 * resenhas da epoca). Recriacao original em C
 * (z88dk, +mc1000) a partir dessas descricoes
 * publicas; nenhuma ROM baixada, nenhum codigo,
 * desenho, texto ou enigma do original copiado -
 * os 12 enigmas, textos, desenhos e sons sao
 * proprios. Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 55 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so a linha que
 * muda), quem comeca escolhe teclado/joystick (Q e
 * o baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS < $4000. Sem soma de comparacoes
 * booleanas.
 *
 * Regras: 12 enigmas; cada um pede pais, cidade e
 * numero, com 4 alternativas por parte. Erro elimina
 * a alternativa e baixa os pontos da parte
 * (100/50/25). Resolver os 12 abre o cofre.
 * Adaptacoes no README.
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
 * Krakit: 12 enigmas; cada um pede pais, cidade e
 * numero (4 alternativas por parte). Erro elimina a
 * alternativa e reduz os pontos da parte (100/50/25).
 * Resolver os 12 abre o cofre. Enigmas, textos e
 * desenhos originais desta conversao. Desenho
 * incremental: so a linha que muda e redesenhada. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 4 fim 5 exemplo */
unsigned int score, hi_score;
int games, frame_no;
int clue_idx, part_idx, cursor_opt, correct_opt;
int solved, wrong, tries, eliminated_mask;
int want_dir, end_reason;
static int prev_input, confirm_lock, dir_hold, last_dir;
static char msg_buf[24];

static const char *const clues[12][3] = {
    {"TORRE DE FERRO","MARGEM DO SENA","ANO DA TORRE"},
    {"CRISTO BRACOS","ABERTOS NO ALTO","ANO INAUGURADO"},
    {"RELOGIO FAMOSO","SINO BIG BEN","ANO DO SINO"},
    {"ARENA DE PEDRA","GLADIADORES","ANO DA ARENA"},
    {"TEMPLO NO ALTO","COLUNAS GREGAS","ANTES DE CRISTO"},
    {"DAMA COM TOCHA","ILHA DA BAIA","ANO DA ESTATUA"},
    {"TRES PIRAMIDES","DESERTO ESFINGE","NUMERO DELAS"},
    {"TUMULO MARMORE","BRANCO CUPULA","ANO CONCLUIDO"},
    {"VELAS CONCRETO","BAIA E OPERA","ANO INAUGURADA"},
    {"BASILICA ABERTA","TORRES GAUDI","ANO DO INICIO"},
    {"PORTAO QUADRIGA","MURO CAIU","ANO DO PORTAO"},
    {"CIDADE NUVENS","PEDRAS INCAS","REDESCOBERTA"}
};
static const char *const opts[12][3][4] = {
    {{"BELGICA","FRANCA","HOLANDA","SUICA"},
     {"LYON","MARSELHA","PARIS","LILLE"},
     {"1789","1889","1989","1689"}},
    {{"BRASIL","ARGENTINA","CHILE","PERU"},
     {"SAO PAULO","SALVADOR","RIO","RECIFE"},
     {"1831","1931","1961","1901"}},
    {{"ESCOCIA","IRLANDA","INGLATERRA","GALES"},
     {"LONDRES","OXFORD","LEEDS","YORK"},
     {"1759","1859","1959","1659"}},
    {{"GRECIA","ESPANHA","ITALIA","FRANCA"},
     {"MILAO","ROMA","NAPOLES","TURIM"},
     {"80","800","1800","8"}},
    {{"TURQUIA","GRECIA","EGITO","CHIPRE"},
     {"ATENAS","ESPARTA","CORINTO","TEBAS"},
     {"432","1492","1066","753"}},
    {{"CANADA","MEXICO","EUA","CUBA"},
     {"BOSTON","MIAMI","NOVA YORK","CHICAGO"},
     {"1776","1886","1986","1686"}},
    {{"EGITO","MARROCOS","TUNISIA","LIBIA"},
     {"CAIRO","GIZE","LUXOR","ALEXANDRIA"},
     {"2","3","5","7"}},
    {{"PAQUISTAO","INDIA","NEPAL","BANGLADESH"},
     {"DELHI","AGRA","JAIPUR","MUMBAI"},
     {"1553","1653","1753","1853"}},
    {{"NOVA ZELANDIA","AUSTRALIA","FIJI","SAMOA"},
     {"MELBOURNE","PERTH","SIDNEI","BRISBANE"},
     {"1873","1973","2003","1943"}},
    {{"PORTUGAL","ESPANHA","ITALIA","ANDORRA"},
     {"MADRID","SEVILHA","BARCELONA","VALENCIA"},
     {"1582","1882","1982","1782"}},
    {{"AUSTRIA","ALEMANHA","POLONIA","HOLANDA"},
     {"MUNIQUE","HAMBURGO","BERLIM","COLONIA"},
     {"1691","1791","1891","1945"}},
    {{"BOLIVIA","PERU","EQUADOR","COLOMBIA"},
     {"LIMA","CUSCO","AREQUIPA","PUNO"},
     {"1511","1911","1711","2011"}}
};
static const unsigned char corrects[12][3] = {
    {1,2,1},{0,2,1},{2,0,1},{2,1,0},{1,0,0},{2,2,1},
    {0,1,1},{1,1,1},{1,2,1},{1,2,1},{1,2,1},{1,1,1}
};
static const char *const part_names[3] = {
    "PAIS?","CIDADE?","NUMERO?"
};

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

static void draw_key(int ox, int oy, unsigned char c)
{
    /* chave grande: anel, haste e dentes (desenho proprio) */
    rect_log(ox, oy, 22, 4, c);
    rect_log(ox, oy + 18, 22, 4, c);
    rect_log(ox, oy, 4, 22, c);
    rect_log(ox + 18, oy, 4, 22, c);
    rect_log(ox + 7, oy + 7, 8, 8, C_BG);
    rect_log(ox + 22, oy + 9, 52, 5, c);
    rect_log(ox + 58, oy + 14, 6, 10, c);
    rect_log(ox + 70, oy + 14, 6, 14, c);
}

static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " EN ", clue_idx + 1);
    scat(buf, "/12");
    panel_line(0, buf, C_TXT);
}

static void draw_option(int i)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, i == cursor_opt ? "> " : "  ");
    scat(buf, opts[clue_idx][part_idx][i]);
    if (eliminated_mask & (1 << i))
        scat(buf, " X");
    panel_line(7 + i, buf,
               (eliminated_mask & (1 << i)) ? C_DANGER
               : i == cursor_opt ? C_TXT : C_ACC);
}

static void draw_question(void)
{
    int i;
    clear_screen();
    draw_header();
    panel_line(2, clues[clue_idx][0], C_TXT);
    panel_line(3, clues[clue_idx][1], C_ACC);
    panel_line(4, clues[clue_idx][2], C_TXT);
    panel_line(5, part_names[part_idx], C_DANGER);
    for (i = 0; i < 4; i++)
        draw_option(i);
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
    clear_screen();
    panel_line(1, "KRAKIT", C_TXT);
#ifdef SG6
    panel_line(3, "CHAVE E COFRE", C_SHIP);
    panel_line(4, "12 ENIGMAS", C_ENEMY);
#else
    draw_key(24, 38, C_SHIP);
    rect_log(14, 72, 100, 4, C_ACC);
#endif
    panel_line(6, "PAIS CID NUM", C_TXT);
    panel_line(7, "H AJUDA", C_ACC);
    panel_line(8, "S EXEMPLO", C_TXT);
    panel_line(9, "M COMECA", C_ACC);
    panel_line(10, "FOGO JOYSTICK", C_TXT);
    if (hi_score > 0) {
        buf[0] = 0;
        pair(buf, "RECORDE ", (int)hi_score);
        panel_line(11, buf, C_ACC);
    }
}

static void draw_help(void)
{
    static const char *const ls[11] = {
        "AJUDA", "12 ENIGMAS",
        "CADA UM PEDE", "PAIS E CIDADE",
        "E UM NUMERO", "4 ALTERNATIVAS",
        "ERRO ELIMINA", "E BAIXA PONTOS",
        "OP IA MOVE", "M CONFIRMA",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 11, 0);
}

static void draw_sample(void)
{
    static const char *const ls[11] = {
        "EXEMPLO", "TERREMOTO E RIO",
        "TEJO E COLINAS", "ANO DO TERREMOTO",
        "PAIS PORTUGAL", "CIDADE LISBOA",
        "NUMERO 1755", "ASSIM RESOLVE",
        "UM ENIGMA", "M VOLTA",
        "BOA SORTE"};
    clear_screen();
    panel_lines(ls, 11, 0);
}

static void setup_question(void)
{
    correct_opt = corrects[clue_idx][part_idx];
    cursor_opt = 0;
    tries = 0;
    eliminated_mask = 0;
    dir_hold = 0;
    last_dir = -1;
    want_dir = 0;
    msg_buf[0] = 0;
    scat(msg_buf, "ESCOLHA");
    draw_question();
}

static void setup_game(void)
{
    games++;
    score = 0;
    clue_idx = 0;
    part_idx = 0;
    solved = 0;
    wrong = 0;
    end_reason = 0;
    confirm_lock = 1;
    game_state = 2;
    sync_score();
    setup_question();
}

static void finish(void)
{
    end_reason = 1;
    game_state = 4;
    clear_screen();
    panel_line(1, "COFRE ABERTO!", C_TXT);
#ifdef SG6
    panel_line(3, "12 ENIGMAS", C_SHIP);
#else
    draw_key(24, 44, C_SHIP);
#endif
    {
        char buf[24];
        buf[0] = 0;
        pair(buf, "PTS ", (int)score);
        panel_line(6, buf, C_ACC);
        buf[0] = 0;
        pair(buf, "ERROS ", wrong);
        panel_line(7, buf, C_TXT);
    }
    panel_line(9, "VOCE KRAKOU!", C_DANGER);
    panel_line(11, "M TITULO", C_ACC);
    sfx_fanfare();
}

static void confirm_option(void)
{
    if (eliminated_mask & (1 << cursor_opt)) {
        set_msg("JA ELIMINADA");
        sfx_bad();
        return;
    }
    if (cursor_opt != correct_opt) {
        eliminated_mask |= (1 << cursor_opt);
        wrong++;
        tries++;
        draw_option(cursor_opt);
        set_msg("NAO E ESSA");
        sfx_bad();
        return;
    }
    /* acerto: 100 / 50 / 25 conforme erros na parte */
    score += (unsigned int)(tries == 0 ? 100
                            : tries == 1 ? 50 : 25);
    sync_score();
    sfx_ok();
    part_idx++;
    if (part_idx >= 3) {
        solved++;
        clue_idx++;
        part_idx = 0;
        if (clue_idx >= 12) {
            clue_idx = 11;
            finish();
            return;
        }
        set_msg("ENIGMA RESOLVIDO");
    }
    setup_question();
    if (part_idx == 0 && solved > 0)
        set_msg("ENIGMA RESOLVIDO");
}

static void move_cursor(int delta)
{
    int old = cursor_opt;
    cursor_opt = (cursor_opt + delta) & 3;
    draw_option(old);
    draw_option(cursor_opt);
}

static void update_game(int input)
{
    int dir = -1;
    if (input & MOVE_DOWN)
        dir = 0;
    else if (input & MOVE_UP)
        dir = 1;
    else if (input & MOVE_RIGHT)
        dir = 2;
    else if (input & MOVE_LEFT)
        dir = 3;
    if (dir < 0) {
        dir_hold = 0;
        last_dir = -1;
        return;
    }
    want_dir = dir;
    if (dir != last_dir) {
        last_dir = dir;
        dir_hold = 0;
        move_cursor(dir == 0 || dir == 2 ? 1 : -1);
        return;
    }
    dir_hold++;
    if (dir_hold >= 12 && (dir_hold & 3) == 0)
        move_cursor(dir == 0 || dir == 2 ? 1 : -1);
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
    score = 0;
    hi_score = 0;
    games = 0;
    clue_idx = 0;
    part_idx = 0;
    cursor_opt = 0;
    correct_opt = 0;
    solved = 0;
    wrong = 0;
    tries = 0;
    eliminated_mask = 0;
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
    prev_input = 0;
    confirm_lock = 0;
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
            } else if (ev_char == 'S') {
                draw_sample();
                game_state = 5;
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 4
                   || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (!control_joystick_mode
                       && (ev_char == 'M'
                           || ev_char == '\\'
                           || ev_char == '[')) {
                confirm_option();
            } else if (control_joystick_mode
                       && (input & MOVE_FIRE)
                       && !(prev_input & MOVE_FIRE)
                       && !confirm_lock) {
                confirm_option();
            } else {
                update_game(input);
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
