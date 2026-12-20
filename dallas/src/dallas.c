/*
 * DALLAS ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 48 pedia The Lords
 * of Midnight, mas nenhuma edicao ZX81 dele se
 * confirmou em descricoes publicas: as plataformas
 * confirmadas sao ZX Spectrum 48K (1984, Beyond
 * Software, Mike Singleton), Amstrad CPC e
 * Commodore 64. No lugar entra DALLAS, classico
 * ZX81 confirmado (CCS - Cases Computer
 * Simulations, 1982; lista de jogos do ZX81) e
 * ainda nao convertido (conferido nos slugs do
 * repositorio e sem repetir os demais da sequencia
 * 48 - city-of-xon, micro-mouse-goes-debugging e
 * star-defence): a descricao publica diz que, num
 * mapa do Texas dividido em lotes, o jogador faz
 * levantamentos sismicos, compra concessoes, move
 * torres, perfura, monta producao e oleodutos ate
 * a refinaria de Dallas, enfrentando tornados,
 * sabotagem, acidentes e impostos, com precos do
 * petroleo oscilando, tres niveis de dificuldade e
 * a meta de 200 milhoes em ativos e 80 milhoes em
 * caixa para tomar a Euing Associates.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessa descricao publica; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - mapa, desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 48 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so os lotes que
 * mudam), quem comeca escolhe teclado/joystick (Q e o
 * baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas.
 *
 * Regras: sonde (S), compre a concessao (B), ponha
 * a torre (R), perfure (D), produza (E) e ligue o
 * oleoduto (L); F financia, N fecha o mes, M ou o
 * fogo faz o passo seguinte do lote (na cidade ou
 * em lote completo, fecha o mes). Colinas custam o
 * dobro. Meta 200 de ativo e 80 de caixa em 48
 * meses. Adaptacoes declaradas no README.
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
/* CG6: pergaminho amarelo, tinta azul, floresta verde */
#define C_BG      1
#define C_MIRA    3
#define C_ENEMY   3
#define C_LASER   3
#define C_PLANET  0
#define C_STAR    3
#define C_TXT     2
#define C_ACC     3
#define C_DANGER  3
#define C_BORDER  2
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
    ld      (hl), 0x55  /* fundo amarelo CG6 */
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
static unsigned int ev_prev;
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A S B R D E L F N na matriz */
    static const unsigned char latch[15] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD,
         0xF7, 0xFB, 0xFB, 0xEF, 0xDF, 0xEF, 0xBF, 0xBF};
    static const unsigned char mask[15] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01,
         0x04, 0x01, 0x04, 0x01, 0x01, 0x02, 0x01, 0x02};
    static const char chars[15] =
        {'H', 'M', '9', 'T', '\\', '[', 'A',
         'S', 'B', 'R', 'D', 'E', 'L', 'F', 'N'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 15; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 15; i++)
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
 * Camelot: Artur banido com 10 guerreiros, 50 de
 * ouro e 10 de comida busca os 7 itens no mapa e
 * volta ao castelo para ser coroado. Grade propria
 * 20x16 casas de 6x6 (2x2 no SG6). Mapa desenhado
 * para esta conversao: . planicie, F floresta,
 * M montanha e L lago (bloqueiam), V aldeia,
 * R item, C castelo de Camelot, S partida. */


/* ---------------- o jogo ----------------------------------------
 * Dallas: mapa do Texas em grade 20x16 lotes de 6x6
 * (2x2 no SG6). H = colina (custos dobrados),
 * D = cidade de Dallas/refinaria, . = planicie.
 * Estado do lote: 0 desconhecido, 1 sondado,
 * 2 concessao, 3 torre no lugar, 4 petroleo achado,
 * 5 produzindo, 6 com oleoduto, 7 poco seco.
 * Ordem classica: sismica, concessao, torre,
 * perfuracao, producao, oleoduto ate Dallas.
 * Meta: ativo 200 e caixa 80 para tomar a Euing
 * em ate 48 meses; falencia ou prazo estourado
 * encerram. Valores em milhoes, escala propria. */

#define AW 20
#define AH 16
#define NCELL 320

static const char *const map_rows[AH] = {
    "HHH.................",
    "HHHH......HH........",
    "HHH..............D..",
    "HH.....HH...........",
    "H.......HH....HH....",
    "....HH..............",
    "...HHH......HH......",
    "HH..................",
    "HHH....HH...........",
    "HH......HH....HH....",
    "H...................",
    "....HHH.......HH....",
    "...HH...............",
    "HH.......HH.........",
    "HHH.................",
    "HH.....HH......HH..."
};

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int cursor_x, cursor_y;
int cash, debt, month_no, price, assets;
int owned, surveyed, strikes, dry_wells;
int fields, pipelines, loans, hazards;
int skill_mode, end_reason; /* 1 vitoria 2 falencia 3 prazo */
int rounds_done, actions, months_done;
unsigned char plot_state[NCELL];
unsigned char plot_rich[NCELL];
int freeze_timer, freeze_kind; /* 1 pronto 2 vitoria 3 derrota */
static int msg_timer, prev_input, move_timer;
static unsigned int rng_state;
static int header_cache, footer_code;
static int score_bonus;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    int s = assets * 10 + score_bonus;
    if (s < 0) s = 0;
    score = (unsigned int)s;
    if (game_state == 2 || game_state == 5) {
        if (score > hi_score) hi_score = score;
    }
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    if (v < 0) {
        scat(buf, label);
        scat(buf, "-");
        num_to_str(num, -v);
        scat(buf, num);
        return;
    }
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static int iabs(int v) { return v < 0 ? -v : v; }

static char terrain(int cx, int cy)
{
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return 'H';
    return map_rows[cy][cx];
}

static int cell_idx(int cx, int cy) { return cy * AW + cx; }

static int city_x(void) { return 17; }
static int city_y(void) { return 2; }

static void calc_assets(void)
{
    int i, v = cash - debt;
    unsigned char *p = plot_state;
    owned = 0; fields = 0; pipelines = 0;
    for (i = 0; i < NCELL; i++) {
        unsigned char st = *p++;
        if (st >= 2 && st <= 6) {
            owned++;
            if (st == 2) v += 5;
            else if (st == 3) v += 8;
            else if (st == 4) v += 15;
            else if (st == 5) { v += 25; fields++; }
            else { v += 35; fields++; pipelines++; }
        }
    }
    assets = v;
    sync_score();
}

/* desenhos 6x6 proprios: 1..4 cores logicas */
static const char spr_hill[] =
    "......" "..11.." ".1111." "111111" "......" "......";
static const unsigned char col_hill[4] = {2, 2, 2, 2};
static const char spr_city[] =
    ".11.11" ".11.11" ".11111" ".11111" ".11111" "111111";
static const unsigned char col_city[4] = {2, 2, 2, 2};
static const char spr_flag[] =
    ".111.." ".1111." ".11..." ".2...." ".2...." ".2....";
static const unsigned char col_flag[4] = {3, 2, 0, 0};
static const char spr_rig[] =
    "..11.." "..11.." ".1..1." ".1..1." "1....1" "111111";
static const unsigned char col_rig[4] = {2, 2, 2, 2};
static const char spr_drop[] =
    "..11.." "..11.." ".1111." ".1111." ".1111." "..11..";
static const unsigned char col_drop[4] = {3, 3, 3, 3};
static const char spr_pump[] =
    "....11" "..111." ".111.." "111..." ".1.1.." "111111";
static const unsigned char col_pump[4] = {0, 0, 0, 0};
static const char spr_pipe[] =
    "......" ".1111." "111111" "111111" ".1111." "......";
static const unsigned char col_pipe[4] = {0, 0, 0, 0};
static const char spr_dry[] =
    "1....1" ".1..1." "..11.." "..11.." ".1..1." "1....1";
static const unsigned char col_dry[4] = {3, 3, 3, 3};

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
                cc = cc == 1 ? 3 : 0;
#endif
                plot_raw(x + c, y + r, cc);
            }
        }
#endif
}

/* desenho de um lote (incremental: so ele muda) */
static void draw_cell(int cx, int cy)
{
    char t;
    unsigned char st;
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return;
#ifdef SG6
    rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_BG);
#else
    rect(4 + cx * 6, 26 + cy * 6, 6, 6, C_BG);
#endif
    t = terrain(cx, cy);
    st = plot_state[cell_idx(cx, cy)];
#ifdef SG6
    if (t == 'H' && st == 0)
        rect_el(12 + cx * 2, 5 + cy * 2, 2, 1, C_BORDER);
#endif
    if (t == 'D')
        draw_pat(cx, cy, spr_city, col_city);
    else if (st == 2)
        draw_pat(cx, cy, spr_flag, col_flag);
    else if (st == 3)
        draw_pat(cx, cy, spr_rig, col_rig);
    else if (st == 4)
        draw_pat(cx, cy, spr_drop, col_drop);
    else if (st == 5)
        draw_pat(cx, cy, spr_pump, col_pump);
    else if (st == 6)
        draw_pat(cx, cy, spr_pipe, col_pipe);
    else if (st == 7)
        draw_pat(cx, cy, spr_dry, col_dry);
    else if (st == 1) {
        /* riqueza sondada: barrinhas 0..9 */
        int r = plot_rich[cell_idx(cx, cy)];
#ifdef SG6
        if (r >= 4)
            sg_plot_el(12 + cx * 2, 4 + cy * 2, C_PLANET);
        if (r >= 7)
            sg_plot_el(13 + cx * 2, 4 + cy * 2, C_PLANET);
        if (r < 4)
            sg_plot_el(12 + cx * 2, 5 + cy * 2, C_DANGER);
#else
        char buf[2];
        buf[0] = (char)('0' + r);
        buf[1] = 0;
        draw_text_xy(5 + cx * 6, 26 + cy * 6, buf,
                     r >= 4 ? C_PLANET : C_DANGER, 1);
#endif
    } else if (t == 'H')
        draw_pat(cx, cy, spr_hill, col_hill);
    if (cursor_x == cx && cursor_y == cy
        && game_state == 2) {
#ifdef SG6
        sg_plot_el(12 + cx * 2, 4 + cy * 2, C_MIRA);
        sg_plot_el(13 + cx * 2, 5 + cy * 2, C_MIRA);
#else
        int x = 4 + cx * 6, y = 26 + cy * 6;
        rect(x, y, 6, 1, C_MIRA);
        rect(x, y + 5, 6, 1, C_MIRA);
        rect(x, y, 1, 6, C_MIRA);
        rect(x + 5, y, 1, 6, C_MIRA);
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
    int code = cash * 131 + month_no * 17 + assets * 7
        + price * 1009 + debt * 3;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
    pair(buf, "MES ", month_no);
    pair(buf, " CAIXA ", cash);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ATIVO ", assets);
    pair(buf, " PRECO ", price);
    pair(buf, " DIV ", debt);
    small_text_at(14, buf, C_ACC);
#endif
}

static const char *msg_text(int id)
{
    if (id == 1) return "SONDADO!";
    if (id == 2) return "CONCESSAO SUA";
    if (id == 3) return "TORRE NO LUGAR";
    if (id == 4) return "PETROLEO!";
    if (id == 5) return "POCO SECO";
    if (id == 6) return "PRODUZINDO";
    if (id == 7) return "OLEODUTO PRONTO";
    if (id == 8) return "FINANCIADO +20";
    if (id == 9) return "SEM CAIXA: F";
    if (id == 10) return "ORDEM ERRADA";
    if (id == 11) return "TORNADO!";
    if (id == 12) return "SABOTAGEM!";
    if (id == 13) return "IMPOSTO EXTRA";
    if (id == 14) return "MES FECHADO";
    if (id == 15) return "CIDADE DALLAS";
    if (id == 16) return "JA COMPLETO";
    return "DALLAS";
}

static void draw_footer(void)
{
    char buf[32];
    int code;
    if (msg_timer > 0)
        code = 100 + msg_id;
    else if (freeze_kind != 0)
        code = freeze_kind * 10 + round_no;
    else
        code = 1;
    if (code == footer_code)
        return;
    footer_code = code;
    buf[0] = 0;
    if (code >= 100)
        scopy(buf, msg_text(msg_id));
    else if (freeze_kind == 1)
        pair(buf, "META 200/80 MES ", month_no);
    else if (freeze_kind == 2)
        scopy(buf, "EUING TOMADA!");
    else if (freeze_kind == 3)
        scopy(buf, end_reason == 2 ? "FALENCIA!"
                                   : "PRAZO ESTOUROU");
    else
        pair(buf, "ATIVO ", assets);
#ifdef SG6
    text_at(44, buf, C_TXT);
#else
    small_text_at(140, buf, C_TXT);
    small_text_at(154, control_joystick_mode
            ? "FOGO FAZ PASSO" : "S B R D E L F N",
            C_ACC);
#endif
}

static void draw_board(void)
{
    clear_screen();
    header_cache = -30000;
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
    footer_code = -1;
    draw_footer();
}

static void draw_scene(void)
{
    int i;
    /* torre de perfuracao propria */
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    for (i = 0; i < 9; i++) {
        sg_plot_el(28 + i / 3, 2 + i, C_TXT);
        sg_plot_el(35 - i / 3, 2 + i, C_TXT);
    }
    rect_el(26, 11, 12, 1, C_BORDER);
    rect_el(4, 9, 6, 3, C_PLANET);
    rect_el(54, 9, 6, 3, C_PLANET);
#else
    rect(0, 0, 128, 64, C_BG);
    for (i = 0; i < 40; i++) {
        plot_raw(60 - i / 2, 8 + i, C_TXT);
        plot_raw(67 + i / 2, 8 + i, C_TXT);
        if ((i % 8) == 0)
            rect(60 - i / 2, 8 + i, 8 + i, 1, C_BORDER);
    }
    rect(40, 50, 48, 4, C_BORDER);
    rect(8, 38, 14, 14, C_PLANET);
    rect(106, 38, 14, 14, C_PLANET);
    rect(60, 20, 8, 8, C_DANGER);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "DALLAS", "PETROLEO TEXAS",
        "META 200 E 80", "A NIVEL H AJUDA",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P I A CURSOR",
        "S SONDA B COMPRA", "R TORRE D PERFURA",
        "E PRODUZ L DUTO", "F FINANCIA",
        "N FECHA MES", "M OU FOGO PASSO",
        "META 200 E 80", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    static const char *const ls[3] = {
        "FIM DE JOGO", "EUING SEGUE",
        "M TITULO"};
    char buf[28];
    clear_screen();
    if (end_reason == 1) {
        panel_line(2, "EUING TOMADA!", C_ACC);
        panel_line(3, "VOCE VENCEU", C_TXT);
        panel_line(4, "M TITULO", C_TXT);
    } else
        panel_lines(ls, 3, 2);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ATIVO ", assets);
    pair(buf, " CAMPOS ", fields);
    panel_line(7, buf, C_TXT);
}

/* ---------------- montagem ---------------------------- */

static void setup_round(void)
{
    int i, x, y;
    for (i = 0; i < NCELL; i++) {
        unsigned int r = rng();
        while (r >= 10)
            r -= 10;
        plot_state[i] = 0;
        plot_rich[i] = (unsigned char)r;
    }
    /* leste e colinas um pouco mais ricos */
    for (y = 0; y < AH; y++)
        for (x = 0; x < AW; x++) {
            int r = plot_rich[cell_idx(x, y)];
            if (terrain(x, y) == 'H') r++;
            if (r > 9) r = 9;
            plot_rich[cell_idx(x, y)] =
                (unsigned char)r;
        }
    cursor_x = 10;
    cursor_y = 8;
    cash = skill_mode == 1 ? 50
        : skill_mode == 2 ? 40 : 30;
    debt = 0;
    month_no = 1;
    price = 2;
    surveyed = 0; strikes = 0; dry_wells = 0;
    loans = 0; hazards = 0; actions = 0;
    months_done = 0; score_bonus = 0;
    msg_timer = 0; msg_id = 0;
    prev_input = 0; move_timer = 0;
    calc_assets();
}

static void setup_game(void)
{
    games++;
    setup_round();
    game_state = 2;
    freeze_kind = 1;
    freeze_timer = 60;
    draw_board();
    sfx_flag();
}

static void show_msg(int id)
{
    msg_id = id;
    msg_timer = 90;
    footer_code = -1;
    draw_footer();
}

static void game_over(int reason)
{
    end_reason = reason;
    if (reason == 1) {
        rounds_done++;
        score_bonus += 1000;
        calc_assets();
        freeze_kind = 2;
        sfx_fanfare();
    } else {
        freeze_kind = 3;
        sfx_boom();
    }
    freeze_timer = 100;
    footer_code = -1;
    draw_footer();
}

static int step_cost(int kind, int cx, int cy)
{
    int base;
    if (kind == 1) base = 1;        /* sismica */
    else if (kind == 2) base = 8;   /* concessao */
    else if (kind == 3) base = 2;   /* torre */
    else if (kind == 4) base = 3;   /* perfuracao */
    else if (kind == 5) base = 6;   /* producao */
    else if (kind == 6) {           /* oleoduto */
        base = iabs(cx - city_x()) + iabs(cy - city_y());
        if (base < 2) base = 2;
        return base;
    } else
        return 0;
    if (terrain(cx, cy) == 'H' && kind > 1)
        base *= 2;
    return base;
}

static void end_month(void)
{
    int i, revenue = 0, upkeep = 0;
    months_done++;
    actions++;
    {
        unsigned char *p = plot_state;
        unsigned char *q = plot_rich;
        for (i = 0; i < NCELL; i++) {
            unsigned char st = *p++;
            unsigned char r = *q++;
            if (st == 6)
                revenue += r * price / 2;
            else if (st == 5)
                revenue += r * price / 4;
            if (st == 5 || st == 6)
                upkeep++;
        }
    }
    cash += revenue - upkeep - debt / 10;
    /* preco do barril passeia 1..3 */
    {
        int d = (int)(rng() & 3) - 1;
        if (d > 1) d = 1;
        price += d;
        if (price < 1) price = 1;
        if (price > 3) price = 3;
    }
    show_msg(14);
    sfx_ok();
    /* perigos: tornado, sabotagem, imposto */
    if (owned > 0
        && (int)(rng() & 127) < 4 + skill_mode * 4) {
        int kind = (int)(rng() & 3);
        if (kind > 2) kind = 2;
        hazards++;
        if (kind == 2) {
            cash -= 5;
            show_msg(13);
        } else {
            int tries = 0;
            while (tries < 40) {
                int idx = (int)((rng() << 1) & 511);
                if (idx >= NCELL) idx -= NCELL;
                tries++;
                if (plot_state[idx] >= 3
                    && plot_state[idx] <= 6) {
                    plot_state[idx]--;
                    draw_cell(idx % AW, idx / AW);
                    break;
                }
            }
            show_msg(kind == 0 ? 11 : 12);
        }
        sfx_boom();
    }
    month_no++;
    if (cash < 0) {
        if (debt >= 72) {
            calc_assets();
            header_cache = -30000;
            draw_header();
            game_over(2);
            return;
        }
        cash += 20;
        debt += 24;
        loans++;
        show_msg(8);
    }
    calc_assets();
    draw_header();
    if (assets >= 200 && cash >= 80) {
        game_over(1);
        return;
    }
    if (month_no > 48)
        game_over(3);
}

static void do_step(int kind)
{
    int cx = cursor_x, cy = cursor_y;
    int idx = cell_idx(cx, cy);
    unsigned char st = plot_state[idx];
    int cost;
    if (freeze_kind == 2 || freeze_kind == 3)
        return;
    if (kind == 0) {                /* passo de contexto */
        if (terrain(cx, cy) == 'D') {
            end_month();
            return;
        }
        if (st == 0) kind = 1;
        else if (st == 1) kind = 2;
        else if (st == 2) kind = 3;
        else if (st == 3) kind = 4;
        else if (st == 4) kind = 5;
        else if (st == 5) kind = 6;
        else if (st == 6) {
            end_month();
            return;
        } else {
            show_msg(10);
            sfx_bad();
            return;
        }
    }
    if (kind == 8) {
        end_month();
        return;
    }
    if (kind == 7) {                /* financiamento */
        cash += 20;
        debt += 24;
        loans++;
        actions++;
        calc_assets();
        draw_header();
        show_msg(8);
        sfx_ok();
        return;
    }
    if (terrain(cx, cy) == 'D') {
        show_msg(15);
        sfx_bad();
        return;
    }
    /* ordem obrigatoria de cada passo */
    if (kind == 1 && st != 0) { show_msg(10); sfx_bad(); return; }
    if (kind == 2 && st > 1) { show_msg(10); sfx_bad(); return; }
    if (kind == 3 && st != 2) { show_msg(10); sfx_bad(); return; }
    if (kind == 4 && st != 3) { show_msg(10); sfx_bad(); return; }
    if (kind == 5 && st != 4) { show_msg(10); sfx_bad(); return; }
    if (kind == 6 && st != 5) { show_msg(10); sfx_bad(); return; }
    cost = step_cost(kind, cx, cy);
    if (cash < cost) {
        show_msg(9);
        sfx_bad();
        return;
    }
    cash -= cost;
    actions++;
    if (kind == 1) {
        plot_state[idx] = 1;
        surveyed++;
        show_msg(1);
        sfx_flag();
    } else if (kind == 2) {
        plot_state[idx] = 2;
        show_msg(2);
        sfx_ok();
    } else if (kind == 3) {
        plot_state[idx] = 3;
        show_msg(3);
        sfx_ok();
    } else if (kind == 4) {
        if (plot_rich[idx] >= 4) {
            plot_state[idx] = 4;
            strikes++;
            score_bonus += 50;
            show_msg(4);
            sfx_fanfare();
        } else {
            plot_state[idx] = 7;
            dry_wells++;
            show_msg(5);
            sfx_boom();
        }
    } else if (kind == 5) {
        plot_state[idx] = 5;
        show_msg(6);
        sfx_ok();
    } else if (kind == 6) {
        plot_state[idx] = 6;
        show_msg(7);
        sfx_fanfare();
    }
    calc_assets();
    draw_cell(cx, cy);
    draw_header();
    if (assets >= 200 && cash >= 80)
        game_over(1);
}

static void play_frame(int input)
{
    int dx = 0, dy = 0;
    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (freeze_kind == 2 || freeze_kind == 3) {
                freeze_kind = 0;
                game_state = 5;
                draw_game_over();
                prev_input = input;
                return;
            }
            freeze_kind = 0;
            footer_code = -1;
            draw_footer();
        }
        if (freeze_kind == 2 || freeze_kind == 3) {
            prev_input = input;
            return;
        }
    }
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) {
            footer_code = -1;
            draw_footer();
        }
    }
    /* teclas de acao (evento) */
    if (ev_char == 'S') do_step(1);
    else if (ev_char == 'B') do_step(2);
    else if (ev_char == 'R') do_step(3);
    else if (ev_char == 'D') do_step(4);
    else if (ev_char == 'E') do_step(5);
    else if (ev_char == 'L') do_step(6);
    else if (ev_char == 'F') do_step(7);
    else if (ev_char == 'N') do_step(8);
    else if (ev_char == 'M' || ev_char == '\\')
        do_step(0);
    /* fogo do joystick: passo de contexto */
    if (control_joystick_mode
        && (input & MOVE_FIRE)
        && !(prev_input & MOVE_FIRE))
        do_step(0);
    /* cursor: borda + repeticao lenta */
    if (move_timer > 0)
        move_timer--;
    if ((input & MOVE_LEFT) && !(prev_input & MOVE_LEFT))
        dx = -1;
    else if ((input & MOVE_RIGHT)
             && !(prev_input & MOVE_RIGHT))
        dx = 1;
    else if ((input & MOVE_UP) && !(prev_input & MOVE_UP))
        dy = -1;
    else if ((input & MOVE_DOWN)
             && !(prev_input & MOVE_DOWN))
        dy = 1;
    else if (move_timer == 0) {
        if (input & MOVE_LEFT) dx = -1;
        else if (input & MOVE_RIGHT) dx = 1;
        else if (input & MOVE_UP) dy = -1;
        else if (input & MOVE_DOWN) dy = 1;
    }
    if (dx != 0 || dy != 0) {
        int ox = cursor_x, oy = cursor_y;
        cursor_x += dx;
        cursor_y += dy;
        if (cursor_x < 0) cursor_x = 0;
        if (cursor_x >= AW) cursor_x = AW - 1;
        if (cursor_y < 0) cursor_y = 0;
        if (cursor_y >= AH) cursor_y = AH - 1;
        move_timer = 14;
        if (cursor_x != ox || cursor_y != oy) {
            draw_cell(ox, oy);
            draw_cell(cursor_x, cursor_y);
        }
    }
    prev_input = input;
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
    rounds_done = 0;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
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
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
                setup_round();
                freeze_timer = 0;
                freeze_kind = 0;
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
