/*
 * BATTLE OF BRITAIN ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 52 pedia Emlyn
 * Hughes International Soccer, mas nenhuma edicao
 * ZX81 dele se confirmou em descricoes publicas: o
 * jogo da Audiogenic (1988) saiu para Commodore 64,
 * Amstrad CPC, ZX Spectrum, Atari ST e Amiga, sem
 * ZX81 (Wikipedia e demais listas de plataformas).
 * O primeiro substituto cogitado, Star Soccer
 * (Watson, ZX81), ja estava sendo convertido por
 * outro agente da mesma sequencia (pasta
 * star-soccer), por isso entra BATTLE OF BRITAIN,
 * classico com edicao ZX81 confirmada e ainda nao
 * convertido (conferido nos slugs do repositorio -
 * so ha battleships - e nas pastas da sequencia 52:
 * soccer-zx81, star-soccer e tyrant-of-athens, sem
 * repetir Match Day, Sensible Soccer e Kick Off):
 * Battle of Britain (Microgame Simulations, 1981,
 * Robert Erskine), estrategia solo descrita
 * publicamente com mapa em alta resolucao da tela,
 * niveis variaveis de dificuldade, 9 esquadrões de
 * defesa, alvos e rotas de bombardeiros escolhidos
 * aleatoriamente e instrucoes no programa (lista de
 * jogos do ZX81; Centre for Computing History,
 * catalogo da edicao; resenhas de 1982).
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes publicas; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 52 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so marcador e
 * cursor que mudam), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1).
 * CG6 128x192 CSS=0 $80=$98, fiel RG6/HGR -DMONO
 * $80=$9E, SG6 -DSG6 64x48 $80=$60 (A/S global, sem
 * mistura texto+blocos; placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas.
 *
 * Regras: comandar 9 esquadrões de caca no mapa do
 * sul da Inglaterra por 10 dias de incursões.
 * Esquerda/direita escolhe o esquadrão, fogo
 * intercepta o grupo de bombardeiros mais proximo
 * (gasta combustivel, pode sofrer perdas), cima
 * espera e reabastece, baixo repara o alvo mais
 * danificado; a cada acao os bombardeiros avancam
 * rumo ao alvo sorteado e bombardeiam se chegarem.
 * Londres a zero ou sem cacas perde; resistir aos
 * 10 dias vence. Dificuldade no titulo (A, 1 a 3).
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
#define C_BG      2
#define C_SHIP    1
#define C_ENEMY   3
#define C_LASER   1
#define C_PLANET  0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_SHIP    0
#define C_ENEMY   0
#define C_LASER   0
#define C_PLANET  1
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#define C_BORDER  0
#else
/* CG6: mar azul, terra verde, cacas amarelos */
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
    ld      (hl), 0x80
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
 * Battle of Britain: defender o sul da Inglaterra
 * com 9 esquadrões contra incursões de bombardeiros
 * com alvos e rotas aleatórios. Coordenadas do mapa
 * x 0..120, y 0..110; tela lógica 128x192 nas três
 * versões, SG6 amostra /2 em x e /4 em y, placar em
 * letras de bloco. Desenho incremental: só marcador,
 * cursor e linha que mudam são redesenhados. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 4 fim */
unsigned int score, hi_score;
int games, frame_no, wins, skill_mode;
int day, bombers_down, damage, london_hp;
int squadron_cursor, active_bombers, intercepts;
int targets_hit, end_reason, repairs;
    /* fim: 1 resistiu 2 Londres caiu 3 sem cacas */
static int sq_x[9], sq_y[9], sq_str[9], sq_fuel[9];
static int bo_x[6], bo_y[6], bo_tgt[6], bo_str[6];
static int bo_on[6];
static int prev_input, confirm_lock, msg_timer;
static int cursor_on, cur_sx, cur_sy;
static unsigned int rng_state;
static char msg_buf[24];

/* alvos: Londres, radar, porto, fabrica, aerodromo, cidade */
static const unsigned char tgt_x[6] =
    {62, 92, 78, 40, 24, 52};
static const unsigned char tgt_y[6] =
    {38, 78, 96, 58, 84, 24};
static const char *const tgt_name[6] = {
    "LONDRES", "RADAR", "PORTO",
    "FABRICA", "AERODROMO", "CIDADE"};
static int tgt_hp[6];
/* 9 aerodromos dos esquadrões */
static const unsigned char base_x[9] =
    {18, 38, 58, 78, 98, 28, 48, 68, 88};
static const unsigned char base_y[9] =
    {30, 44, 30, 44, 30, 66, 58, 66, 58};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    score = (unsigned int)(bombers_down * 10
                           + day * 5);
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

static int scr_x(int mx) { return 4 + mx; }
static int scr_y(int my) { return 34 + my; }

static void draw_map_base(void)
{
    /* mar ao sul e a leste, terra verde */
    rect_log(0, 30, 128, 132, C_BG);
    rect_log(2, 32, 104, 92, C_PLANET);
    rect_log(2, 32, 70, 112, C_PLANET);
    rect_log(2, 124, 50, 20, C_PLANET);
    /* Tamisa e costa (detalhes proprios) */
    rect_log(60, 66, 46, 3, C_BG);
    rect_log(86, 96, 40, 3, C_BG);
    /* contorno da costa */
    rect_log(2, 32, 104, 2, C_TXT);
    rect_log(104, 32, 2, 92, C_TXT);
    rect_log(70, 124, 36, 2, C_TXT);
    rect_log(50, 142, 22, 2, C_TXT);
}

static void draw_target(int i)
{
    int x = scr_x(tgt_x[i]) - 4;
    int y = scr_y(tgt_y[i]) - 4;
    rect_log(x, y, 9, 9,
             tgt_hp[i] > 0 ? C_TXT : C_DANGER);
    rect_log(x + 3, y + 3, 3, 3, C_DANGER);
}

static void draw_squadron(int i)
{
    int x = scr_x(sq_x[i]) - 4;
    int y = scr_y(sq_y[i]) - 3;
    char num[4];
    if (sq_str[i] <= 0) {
        rect_log(x, y, 9, 7, C_PLANET);
        return;
    }
    rect_log(x, y, 9, 7, C_SHIP);
#ifndef SG6
    num[0] = 0;
    pair(num, "", i + 1);
    draw_text_xy(x + 3, y + 1, num, C_DANGER, 1);
#else
    rect_log(x + 3, y + 2, 3, 3, C_DANGER);
#endif
}

static void draw_bomber(int i)
{
    int x, y;
    if (!bo_on[i])
        return;
    x = scr_x(bo_x[i]) - 5;
    y = scr_y(bo_y[i]) - 3;
    rect_log(x, y + 2, 11, 3, C_ENEMY);
    rect_log(x + 4, y, 3, 7, C_ENEMY);
}

static void erase_bomber(int i)
{
    int x = scr_x(bo_x[i]) - 5;
    int y = scr_y(bo_y[i]) - 3;
    /* remendo: terra ou mar conforme a posicao */
    rect_log(x, y, 11, 7,
             (bo_x[i] < 100 && bo_y[i] < 92)
             ? C_PLANET : C_BG);
}

static void draw_cursor(int on)
{
    int x = scr_x(sq_x[squadron_cursor]) - 6;
    int y = scr_y(sq_y[squadron_cursor]) + 5;
    cur_sx = x;
    cur_sy = y;
    rect_log(x, y, 13, 2, on ? C_LASER : C_PLANET);
    cursor_on = on;
}

static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "DIA ", day);
    scat(buf, "/10 ");
    pair(buf, "ABAT ", bombers_down);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "LON ", london_hp);
    pair(buf, " ESQ ", squadron_cursor + 1);
    pair(buf, " F", sq_fuel[squadron_cursor]);
    panel_line(1, buf, C_ACC);
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    draw_map_base();
    for (i = 0; i < 6; i++)
        draw_target(i);
    for (i = 0; i < 9; i++)
        draw_squadron(i);
    for (i = 0; i < 6; i++)
        draw_bomber(i);
    draw_cursor(1);
    draw_header();
    panel_line(11, msg_buf, C_ACC);
}

static void set_msg(const char *s)
{
    msg_buf[0] = 0;
    scat(msg_buf, s);
    msg_timer = 45;
    panel_line(11, msg_buf, C_ACC);
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "BATTLE OF", "BRITAIN",
        "9 ESQUADROES", "A DIFICULDADE H",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    int i;
    clear_screen();
    rect_log(2, 6, 90, 44, C_PLANET);
    rect_log(92, 6, 34, 44, C_BG);
    for (i = 0; i < 3; i++) {
        rect_log(14 + i * 24, 22, 11, 3, C_SHIP);
        rect_log(18 + i * 24, 20, 3, 7, C_SHIP);
        rect_log(96 + i * 10, 12 + i * 12, 11, 3,
                 C_ENEMY);
    }
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "DIFICULDADE ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "ESQ DIR ESCOLHE",
        "O ESQUADRAO", "FOGO INTERCEPTA",
        "CIMA ESPERA E", "REABASTECE",
        "BAIXO REPARA", "RESISTA 10 DIAS",
        "LONDRES DE PE", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    char buf[24];
    clear_screen();
    panel_line(2, "FIM DE JOGO", C_TXT);
    if (end_reason == 1) {
        panel_line(3, "INGLATERRA", C_ACC);
        panel_line(4, "RESISTIU!", C_ACC);
    } else if (end_reason == 2)
        panel_line(3, "LONDRES CAIU", C_DANGER);
    else
        panel_line(3, "SEM CACA", C_DANGER);
    buf[0] = 0;
    pair(buf, "ABATIDOS ", bombers_down);
    pair(buf, " DIA ", day);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "DANO ", damage);
    pair(buf, " REC ", (int)hi_score);
    panel_line(7, buf, C_ACC);
    panel_line(9, "M TITULO", C_TXT);
}

static int count_active(void)
{
    int i, n = 0;
    for (i = 0; i < 6; i++)
        if (bo_on[i])
            n++;
    active_bombers = n;
    return n;
}

static void spawn_raid(void)
{
    int i, groups;
    groups = 1 + day / 2 + skill_mode;
    if (groups > 6)
        groups = 6;
    for (i = 0; i < 6; i++) {
        bo_on[i] = i < groups;
        if (!bo_on[i])
            continue;
        /* rota aleatoria: entra pelo leste/sul */
        if (rng() & 1) {
            bo_x[i] = 116;
            bo_y[i] = 10 + (int)(rng() % 90);
        } else {
            bo_x[i] = 30 + (int)(rng() % 86);
            bo_y[i] = 112;
        }
        bo_tgt[i] = (int)(rng() % 6);
        if (day > 6 && (rng() & 1))
            bo_tgt[i] = 0;      /* Londres */
        bo_str[i] = 2 + day / 3 + skill_mode
            + (int)(rng() % 3);
    }
    count_active();
}

static void setup_game(void)
{
    int i;
    games++;
    day = 1;
    bombers_down = 0;
    damage = 0;
    london_hp = 100;
    intercepts = 0;
    targets_hit = 0;
    repairs = 0;
    end_reason = 0;
    squadron_cursor = 0;
    rng_state = (unsigned int)(13579 + games * 2011
                               + skill_mode * 617);
    for (i = 0; i < 9; i++) {
        sq_x[i] = base_x[i];
        sq_y[i] = base_y[i];
        sq_str[i] = 10;
        sq_fuel[i] = 6;
    }
    for (i = 0; i < 6; i++)
        tgt_hp[i] = i == 0 ? 100 : 40;
    spawn_raid();
    msg_buf[0] = 0;
    scat(msg_buf, "INCURSAO DIA 1");
    sync_score();
    confirm_lock = 1;
    game_state = 2;
    draw_scene();
    msg_timer = 40;
}

static int dist2(int x1, int y1, int x2, int y2)
{
    int dx = x1 - x2, dy = y1 - y2;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx + dy;
}

static void finish(int reason)
{
    end_reason = reason;
    if (reason == 1)
        wins++;
    sync_score();
    game_state = 4;
    draw_game_over();
    if (reason == 1)
        sfx_fanfare();
    else
        sfx_bad();
}

static int any_squadron(void)
{
    int i;
    for (i = 0; i < 9; i++)
        if (sq_str[i] > 0)
            return 1;
    return 0;
}

/* bombardeiros avancam um passo rumo ao alvo */
static void advance_bombers(void)
{
    int i;
    if (game_state != 2)
        return;
    for (i = 0; i < 6; i++) {
        int tx, ty, d;
        if (!bo_on[i])
            continue;
        tx = tgt_x[bo_tgt[i]];
        ty = tgt_y[bo_tgt[i]];
        d = dist2(bo_x[i], bo_y[i], tx, ty);
        erase_bomber(i);
        if (d <= 9) {
            /* bombardeia e volta para casa */
            int dmg = bo_str[i] * 3;
            bo_on[i] = 0;
            damage += dmg;
            targets_hit++;
            tgt_hp[bo_tgt[i]] -= dmg;
            if (bo_tgt[i] == 0)
                london_hp = tgt_hp[0];
            draw_target(bo_tgt[i]);
            set_msg(tgt_name[bo_tgt[i]]);
            scat(msg_buf, " ATINGIDO!");
            panel_line(11, msg_buf, C_DANGER);
            sfx_boom();
            continue;
        }
        if (bo_x[i] < tx)
            bo_x[i] += 5;
        else if (bo_x[i] > tx)
            bo_x[i] -= 5;
        if (bo_y[i] < ty)
            bo_y[i] += 4;
        else if (bo_y[i] > ty)
            bo_y[i] -= 4;
        draw_bomber(i);
    }
    /* redesenha o que o remendo possa ter apagado */
    for (i = 0; i < 6; i++)
        draw_target(i);
    for (i = 0; i < 9; i++)
        draw_squadron(i);
    draw_cursor(1);
    count_active();
    sync_score();
    draw_header();
    if (london_hp <= 0) {
        london_hp = 0;
        finish(2);
        return;
    }
    if (!any_squadron()) {
        finish(3);
        return;
    }
    if (active_bombers == 0) {
        if (day >= 10) {
            finish(1);
            return;
        }
        day++;
        for (i = 0; i < 9; i++) {
            sq_fuel[i] = 6;
            if (sq_str[i] > 0 && sq_str[i] < 10)
                sq_str[i] += 2;
            if (sq_str[i] > 10)
                sq_str[i] = 10;
        }
        spawn_raid();
        draw_scene();
        set_msg("NOVA INCURSAO");
        sfx_flag();
    }
}

static void do_intercept(void)
{
    int s = squadron_cursor;
    int i, best = -1, bd = 999;
    if (sq_str[s] <= 0 || sq_fuel[s] <= 0) {
        set_msg("ESQ SEM CONDICAO");
        sfx_bad();
        return;
    }
    for (i = 0; i < 6; i++) {
        int d;
        if (!bo_on[i])
            continue;
        d = dist2(sq_x[s], sq_y[s], bo_x[i], bo_y[i]);
        if (d < bd) {
            bd = d;
            best = i;
        }
    }
    if (best < 0)
        return;
    intercepts++;
    sq_fuel[s] -= 2;
    if (sq_fuel[s] < 0)
        sq_fuel[s] = 0;
    {
        int chance = 62 + sq_str[s] * 2 - bd / 3
            - (skill_mode - 1) * 8;
        if (chance < 20)
            chance = 20;
        if (chance > 92)
            chance = 92;
        if ((int)(rng() % 100) < chance) {
            int kills = 2 + (int)(rng() % 4);
            if (kills > bo_str[best])
                kills = bo_str[best];
            bo_str[best] -= kills;
            bombers_down += kills;
            if (bo_str[best] <= 0) {
                erase_bomber(best);
                bo_on[best] = 0;
                set_msg("GRUPO ABATIDO!");
            } else
                set_msg("BOMBARDEIROS CAEM");
            sfx_flag();
        } else {
            set_msg("ESCAPARAM");
            sfx_bad();
        }
    }
    if ((int)(rng() % 100) < 26) {
        sq_str[s] -= 1 + (int)(rng() % 3);
        if (sq_str[s] < 0)
            sq_str[s] = 0;
        draw_squadron(s);
    }
    sync_score();
    advance_bombers();
}

static void do_wait(void)
{
    int i;
    for (i = 0; i < 9; i++) {
        sq_fuel[i] += 2;
        if (sq_fuel[i] > 6)
            sq_fuel[i] = 6;
    }
    set_msg("REABASTECENDO");
    advance_bombers();
}

static void do_repair(void)
{
    int i, worst = 0;
    for (i = 1; i < 6; i++)
        if (tgt_hp[i] < tgt_hp[worst])
            worst = i;
    tgt_hp[worst] += 12;
    if (worst == 0) {
        if (tgt_hp[0] > 100)
            tgt_hp[0] = 100;
        london_hp = tgt_hp[0];
    } else if (tgt_hp[worst] > 40)
        tgt_hp[worst] = 40;
    repairs++;
    draw_target(worst);
    set_msg("REPAROS NO ALVO");
    sfx_ok();
    advance_bombers();
}

static void cycle_squadron(int delta)
{
    draw_cursor(0);
    squadron_cursor += delta;
    if (squadron_cursor > 8)
        squadron_cursor = 0;
    if (squadron_cursor < 0)
        squadron_cursor = 8;
    draw_cursor(1);
    draw_header();
    sfx_ok();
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
    skill_mode = 1;
    day = 1;
    london_hp = 100;
    rng_state = 13579;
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
        int input, pressed;
        poll_input();
        input = read_input();
        pressed = input & ~prev_input;
        frame_no++;
        if (!(input & MOVE_FIRE))
            confirm_lock = 0;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 3)
                    skill_mode = 1;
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
            } else if (msg_timer > 0) {
                msg_timer--;
                if ((frame_no & 15) == 0)
                    draw_cursor(cursor_on ? 0 : 1);
            } else {
                if ((frame_no & 15) == 0)
                    draw_cursor(cursor_on ? 0 : 1);
                if (pressed & MOVE_LEFT)
                    cycle_squadron(-1);
                else if (pressed & MOVE_RIGHT)
                    cycle_squadron(1);
                else if (pressed & MOVE_UP)
                    do_wait();
                else if (pressed & MOVE_DOWN)
                    do_repair();
                else if ((pressed & MOVE_FIRE)
                         && !confirm_lock)
                    do_intercept();
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
