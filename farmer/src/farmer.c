/*
 * FARMER ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 58 pedia Prince of
 * Persia, mas nenhuma edicao ZX81 dele se confirmou
 * em descricoes publicas: o jogo de Jordan Mechner
 * (1989) saiu para Apple II, DOS, Amiga, consoles e
 * outros; nas maquinas Sinclair so ha versoes ZX
 * Spectrum 128K nao oficiais (1996 em diante) e SAM
 * Coupe - sem ZX81 (listas de plataformas e catalogo
 * Sinclair, onde Prince of Persia consta apenas como
 * Spectrum 128K/SAM Coupe/ATM). Entra FARMER,
 * classico com edicao ZX81 confirmada e ainda nao
 * convertido (conferido nos 228 slugs do repositorio
 * e nas pastas da sequencia 58, ainda vazia ao
 * reservar esta): Farmer (CCS - Cases Computer
 * Simulations, 1983, ZX81; no Spectrum saiu como
 * Corn Cropper): simulador de fazenda comercial de
 * trigo - comeca com 50 mil, 30 acres, um trator e
 * dois trabalhadores e deve acumular 250 mil em
 * ativos, decidindo a cada mes (no maximo 3
 * decisoes) plantar, irrigar, adubar, pulverizar,
 * colher, vender, comprar terra/maquinas e contratar,
 * contra clima, pragas, geada, ratos e precos
 * (descricoes publicas do catalogo Sinclair e das
 * instrucoes da versao Corn Cropper).
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes publicas; nenhuma ROM baixada,
 * nenhum codigo, desenho ou texto do original
 * copiado - desenhos, textos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 58 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (menu/campo/
 * cabecalho so quando mudam; cursor redesenha 2
 * linhas), quem comeca escolhe teclado/joystick
 * (Q e o baixo do joystick 1). CG6 128x192 CSS=0
 * $80=$98, fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6
 * 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; placar em letras de bloco; EMU1000
 * nao renderiza SG6). BSS < $4000. Sem soma de
 * comparacoes booleanas.
 *
 * Regras: valores em centenas (50 = 5 mil... caixa
 * inicial 500 = 50 mil). 3 decisoes por mes, 60
 * meses; ativos = caixa + terra + trigo + tratores.
 * Vence com 2500 (250 mil); perde falido ou no fim
 * do prazo. Adaptacoes no README.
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
#define C_FLOOR   2
#define C_PLAYER  1
#define C_LIFT    3
#define C_ITEM    0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#elif defined(MONO)
#define C_BG      1
#define C_FLOOR   0
#define C_PLAYER  0
#define C_LIFT    0
#define C_ITEM    0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#else
/* CG6: fundo azul, andares verdes, jogador amarelo,
 * elevadores vermelhos */
#define C_BG      2
#define C_FLOOR   0
#define C_PLAYER  1
#define C_LIFT    3
#define C_ITEM    1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#endif
#if defined(SG6)
#define C_SOIL 3
#define C_CROP 0
#define C_RIPE 1
#define C_SKY 2
#elif defined(MONO)
#define C_SOIL 0
#define C_CROP 0
#define C_RIPE 0
#define C_SKY 1
#else
#define C_SOIL 3
#define C_CROP 0
#define C_RIPE 1
#define C_SKY 2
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
/* letras de bloco 3x3 proprias (placar/painel SG6;
 * amostrar a fonte 3x5 em 3 linhas ilegibiliza) */
static const unsigned char mini_font[41][3] = {
    {0,0,0}, {7,5,7}, {2,2,2}, {6,2,7}, {7,3,7},
    {5,7,1}, {7,6,6}, {3,7,7}, {7,1,1}, {7,7,5},
    {7,7,1}, {2,7,5}, {6,7,6}, {3,4,3}, {6,5,6},
    {7,6,7}, {7,6,4}, {3,7,3}, {5,7,5}, {2,2,2},
    {7,1,6}, {5,6,5}, {4,4,7}, {7,7,5}, {7,5,5},
    {7,5,7}, {7,7,4}, {7,5,3}, {7,7,5}, {3,2,6},
    {7,2,2}, {5,5,7}, {5,5,2}, {5,7,7}, {5,2,5},
    {5,2,2}, {7,1,7}, {0,7,0}, {2,2,0}, {4,2,4},
    {1,2,4},
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g;
        if (*s >= '0' && *s <= '9')
            g = mini_font[1 + *s - '0'];
        else if (*s >= 'A' && *s <= 'Z')
            g = mini_font[11 + *s - 'A'];
        else if (*s == '-') g = mini_font[37];
        else if (*s == '!') g = mini_font[38];
        else if (*s == '>') g = mini_font[39];
        else if (*s == '/') g = mini_font[40];
        else g = mini_font[0];
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col))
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
 * Farmer: simulador de fazenda de trigo. Caixa 500
 * (=50 mil), 30 acres, 1 trator, 2 trabalhadores;
 * meta 2500 (=250 mil) em ativos em 60 meses, no
 * maximo 3 decisoes por mes: plantar, irrigar,
 * adubar, pulverizar, colher, vender, comprar
 * terra/trator, contratar e passar o mes. Clima,
 * pragas, geada, ratos, incendio e precos variam.
 * Desenho incremental: cabecalho, campo, mensagem e
 * menu so quando mudam; mover o cursor redesenha
 * apenas as duas linhas afetadas. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 4 fim */
int score, hi_score, games, frame_no;
int month, cash, land, wheat_stock, tractors, workers;
int crop_stage;   /* 0 nada 1 plantado 2 crescendo 3 maduro */
int crop_acres, actions_left, cursor;
int fertilised, sprayed, water, crop_damage;
int wheat_price, land_price, rain_forecast, assets;
int decisions_done, harvests_total, months_done;
int end_reason;   /* 1 meta 2 falido 3 prazo */
static int header_dirty, menu_dirty, field_dirty, msg_dirty;
static int prev_input;
static unsigned int rng_state;
static char message[20];

#define MENU_N 10
#define TARGET 2500
#define MAX_MONTH 60

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static int assets_calc(void)
{
    return cash + land * land_price
        + wheat_stock * wheat_price + tractors * 80;
}

static void sync_score(void)
{
    assets = assets_calc();
    score = assets;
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

static void set_msg(const char *s)
{
    scopy(message, s);
    msg_dirty = 1;
}

static void box(int x, int y, int w, int h, unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x * 2, y * 4, w * 2, h * 4, c);
#endif
}

static void draw_header(void)
{
    char buf[32];
    buf[0] = 0;
#ifdef SG6
    pair(buf, "M", month);
    pair(buf, " CX", cash);
    pair(buf, " AT", assets);
    text_at(0, buf, C_TXT);
#else
    pair(buf, "MES ", month);
    pair(buf, "/60 CAIXA ", cash);
    pair(buf, " ACOES ", actions_left);
    small_text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ATIVOS ", assets);
    pair(buf, " META ", TARGET);
    pair(buf, " TRIGO ", wheat_price);
    small_text_at(8, buf, C_ACC);
#endif
    header_dirty = 0;
}

static void draw_field(void)
{
    int x;
#ifdef SG6
    /* faixa do campo: cor pelo estagio da lavoura */
    if (crop_stage == 0)
        box(0, 7, 64, 1, C_SOIL);
    else if (crop_stage == 3)
        box(0, 7, 64, 1, C_RIPE);
    else
        box(0, 7, 64, 1, C_CROP);
#else
    box(0, 4, 64, 5, C_SKY);            /* ceu */
    box(55, 4, 4, 2, C_RIPE);           /* sol */
    box(48, 6, 10, 4, C_DANGER);        /* celeiro */
    box(47, 5, 12, 1, C_TXT);
    box(51, 8, 3, 2, C_TXT);
    box(4, 7, 6, 2, C_DANGER);          /* trator */
    box(6, 5, 3, 2, C_TXT);
    box(4, 9, 2, 1, C_TXT);
    box(8, 9, 2, 1, C_TXT);
    box(0, 10, 64, 4, C_SOIL);          /* terra */
    if (crop_stage == 0) {
        box(0, 11, 64, 1, C_BG);        /* sulcos */
        box(0, 13, 64, 1, C_BG);
    } else {
        for (x = 1; x < 62; x += 4) {
            if (crop_stage == 1)
                box(x, 9, 1, 1, C_CROP);
            else if (crop_stage == 2)
                box(x, 8, 2, 2, C_CROP);
            else {
                box(x, 7, 2, 3, C_RIPE);
                box(x, 10, 1, 1, C_CROP);
            }
        }
    }
#endif
    field_dirty = 0;
}

static void draw_message(void)
{
#ifdef SG6
    text_at(4, message, C_ACC);
#else
    small_text_at(56, message, C_ACC);
#endif
    msg_dirty = 0;
}

static void menu_label(int i, char *buf)
{
    buf[0] = 0;
    scat(buf, i == cursor ? "> " : "  ");
#ifdef SG6
    switch (i) {
    case 0: scat(buf, "PLANTAR"); break;
    case 1: scat(buf, "IRRIGAR"); break;
    case 2: scat(buf, "ADUBAR"); break;
    case 3: scat(buf, "PULVERIZAR"); break;
    case 4: scat(buf, "COLHER"); break;
    case 5: scat(buf, "VENDER"); break;
    case 6: scat(buf, "TERRA +5"); break;
    case 7: scat(buf, "TRATOR"); break;
    case 8: scat(buf, "CONTRATAR"); break;
    default: scat(buf, "PASSAR MES"); break;
    }
#else
    switch (i) {
    case 0: pair(buf, "PLANTAR ", land); break;
    case 1: scat(buf, "IRRIGAR"); break;
    case 2: scat(buf, "ADUBAR"); break;
    case 3: scat(buf, "PULVERIZAR"); break;
    case 4: scat(buf, "COLHER"); break;
    case 5: pair(buf, "VENDER TRIGO ", wheat_stock); break;
    case 6: pair(buf, "COMPRAR TERRA ", land_price); break;
    case 7: pair(buf, "COMPRAR TRATOR ", tractors); break;
    case 8: pair(buf, "CONTRATAR ", workers); break;
    default: scat(buf, "PASSAR O MES"); break;
    }
#endif
}

static void draw_menu_line(int i)
{
    char buf[32];
    menu_label(i, buf);
#ifdef SG6
    rect_el(0, 8 + i * 4, 64, 3, C_BG);
    mini_text(0, 8 + i * 4, buf,
              i == cursor ? C_TXT : C_ACC);
#else
    rect(0, 64 + i * 12, 128, 12, C_BG);
    draw_text_xy(4, 64 + i * 12 + 2, buf,
                 i == cursor ? C_TXT : C_ACC, 1);
#endif
}

static void draw_menu(void)
{
    int i;
    for (i = 0; i < MENU_N; i++)
        draw_menu_line(i);
    menu_dirty = 0;
}

static void draw_scene(void)
{
    clear_screen();
    sync_score();
    draw_header();
    draw_field();
    draw_message();
    draw_menu();
}

static void draw_title(void)
{
    static const char *const ls[7] = {
        "FARMER", "FAZENDA DE TRIGO", "COMECE 50 MIL",
        "META 250 MIL", "3 DECISOES MES", "H AJUDA",
        "M TECLADO 9 JOY"
    };
    clear_screen();
    panel_lines(ls, 7, 1);
#ifdef SG6
    text_at(36, "PREPARADO POR", C_ACC);
    text_at(40, "MARCELO COELHO", C_ACC);
    text_at(44, "SILVA ZX81 1983", C_TXT);
#else
    small_text_at(132, "PREPARADO POR", C_ACC);
    small_text_at(142, "MARCELO COELHO SILVA", C_ACC);
    small_text_at(156, "ORIGINAL ZX81 1983", C_TXT);
    small_text_at(170, "30 ACRES 1 TRATOR", C_TXT);
#endif
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "AJUDA", "O P CURSOR", "M CONFIRMA",
        "PLANTE E COLHA", "VENDA O TRIGO",
        "COMPRE TERRA", "CUIDE DO CLIMA", "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 8, 1);
    game_state = 1;
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    panel_line(1, end_reason == 1 ? "VITORIA" : "FIM DE JOGO",
               end_reason == 1 ? C_ACC : C_DANGER);
    buf[0] = 0;
    pair(buf, "ATIVOS ", assets);
    panel_line(3, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RECORDE ", hi_score);
    panel_line(4, buf, C_ACC);
    panel_line(5, end_reason == 1 ? "META BATIDA" :
               end_reason == 2 ? "FALIU" : "PRAZO FIM",
               C_TXT);
    panel_line(7, "M VOLTA", C_TXT);
    game_state = 4;
}

static void check_end(void)
{
    sync_score();
    if (assets >= TARGET) {
        end_reason = 1;
        sfx_fanfare();
        draw_game_over();
    } else if (cash < -50) {
        end_reason = 2;
        sfx_boom();
        draw_game_over();
    } else if (month > MAX_MONTH) {
        end_reason = 3;
        sfx_bad();
        draw_game_over();
    }
}

static int op_cost(void)
{
    return crop_acres / 2 + 5;
}

static void fail(const char *s)
{
    set_msg(s);
    sfx_bad();
}

static void end_month(void)
{
    int rain, ev;
    months_done++;
    cash -= workers * 3 + tractors * 2;   /* salarios e upkeep */
    rain = rain_forecast + rnd(3) - 1;
    if (rain < 0) rain = 0;
    if (rain > 3) rain = 3;
    set_msg(rain >= 2 ? "CHUVA BOA" : "MES NOVO");
    if (crop_stage > 0) {
        water += rain;
        if (crop_stage >= 3) {
            crop_stage = 0;               /* colheita perdida */
            crop_acres = 0;
            set_msg("PERDEU COLHEITA");
        } else
            crop_stage++;
    }
    ev = rnd(100);
    if (ev < 8) {
        water = 0;
        set_msg("SECA");
    } else if (ev < 16) {
        if (crop_stage > 0 && !sprayed) {
            crop_damage += 2;
            set_msg("PRAGAS");
        }
    } else if (ev < 22) {
        if (crop_stage > 0) {
            crop_damage += 2;
            set_msg("GEADA");
        }
    } else if (ev < 27) {
        if (wheat_stock > 0) {
            wheat_stock -= wheat_stock / 4 + 1;
            set_msg("RATOS");
        }
    } else if (ev < 31) {
        cash -= 30;
        set_msg("INCENDIO");
    }
    wheat_price = rnd(100) < 25 ? 2 : 1;
    land_price = 8 + rnd(7);
    rain_forecast = rnd(4);
    month++;
    actions_left = 3;
    field_dirty = 1;
    menu_dirty = 1;
    sync_score();
    check_end();
}

static void do_action(int i)
{
    int cost, acres, yield_per, total;
    char buf[20];
    if (i == 9) {
        sfx_ok();
        end_month();
        return;
    }
    if (actions_left <= 0) {
        fail("SEM ACOES");
        return;
    }
    switch (i) {
    case 0:                               /* plantar */
        if (crop_stage != 0) { fail("JA PLANTADO"); return; }
        acres = workers * 10 + tractors * 15;
        if (acres > land) acres = land;
        cost = acres;
        if (cash < cost) { fail("SEM CAIXA"); return; }
        cash -= cost;
        crop_acres = acres;
        crop_stage = 1;
        fertilised = 0;
        sprayed = 0;
        water = 0;
        crop_damage = 0;
        set_msg("PLANTADO");
        break;
    case 1:                               /* irrigar */
        if (crop_stage == 0) { fail("NADA PLANTADO"); return; }
        if (water >= 5) { fail("AGUA CHEIA"); return; }
        cost = op_cost();
        if (cash < cost) { fail("SEM CAIXA"); return; }
        cash -= cost;
        water += 2;
        set_msg("IRRIGADO");
        break;
    case 2:                               /* adubar */
        if (crop_stage == 0) { fail("NADA PLANTADO"); return; }
        if (fertilised) { fail("JA ADUBADO"); return; }
        cost = op_cost();
        if (cash < cost) { fail("SEM CAIXA"); return; }
        cash -= cost;
        fertilised = 1;
        set_msg("ADUBADO");
        break;
    case 3:                               /* pulverizar */
        if (crop_stage == 0) { fail("NADA PLANTADO"); return; }
        if (sprayed) { fail("JA PULVERIZADO"); return; }
        cost = op_cost();
        if (cash < cost) { fail("SEM CAIXA"); return; }
        cash -= cost;
        sprayed = 1;
        set_msg("PULVERIZADO");
        break;
    case 4:                               /* colher */
        if (crop_stage == 0) { fail("NADA PLANTADO"); return; }
        if (crop_stage < 3) { fail("NAO MADURO"); return; }
        yield_per = 4 - crop_damage;
        if (fertilised) yield_per += 2;
        if (sprayed) yield_per += 1;
        if (water >= 3) yield_per += 2;
        else if (water >= 1) yield_per += 1;
        if (water > 5) yield_per -= 1;
        if (yield_per < 1) yield_per = 1;
        if (yield_per > 10) yield_per = 10;
        total = crop_acres * yield_per;
        wheat_stock += total;
        crop_stage = 0;
        crop_acres = 0;
        harvests_total++;
        buf[0] = 0;
        pair(buf, "COLHEITA ", total);
        set_msg(buf);
        break;
    case 5:                               /* vender trigo */
        if (wheat_stock <= 0) { fail("SEM TRIGO"); return; }
        total = wheat_stock * wheat_price;
        cash += total;
        wheat_stock = 0;
        buf[0] = 0;
        pair(buf, "VENDA ", total);
        set_msg(buf);
        break;
    case 6:                               /* comprar terra */
        cost = 5 * land_price;
        if (cash < cost) { fail("SEM CAIXA"); return; }
        cash -= cost;
        land += 5;
        set_msg("TERRA +5");
        break;
    case 7:                               /* comprar trator */
        if (cash < 80) { fail("SEM CAIXA"); return; }
        cash -= 80;
        tractors++;
        set_msg("TRATOR NOVO");
        break;
    default:                              /* contratar */
        if (cash < 10) { fail("SEM CAIXA"); return; }
        cash -= 10;
        workers++;
        set_msg("CONTRATADO");
        break;
    }
    actions_left--;
    decisions_done++;
    field_dirty = 1;
    menu_dirty = 1;
    sync_score();
    sfx_ok();
    check_end();
}

static void setup_game(void)
{
    month = 1;
    cash = 500;
    land = 30;
    wheat_stock = 0;
    tractors = 1;
    workers = 2;
    crop_stage = 0;
    crop_acres = 0;
    actions_left = 3;
    cursor = 0;
    fertilised = 0;
    sprayed = 0;
    water = 0;
    crop_damage = 0;
    wheat_price = 1;
    land_price = 10;
    rain_forecast = 1;
    decisions_done = 0;
    harvests_total = 0;
    months_done = 0;
    end_reason = 0;
    prev_input = 31;
    games++;
    rng_state = (unsigned int)(frame_no * 97 + 24680);
    set_msg("PRONTO");
    draw_scene();
    game_state = 2;
}

static void update_game(int input)
{
    int pressed = input & ~prev_input;
    prev_input = input;
    if (pressed & (MOVE_DOWN | MOVE_RIGHT)) {
        int old = cursor;
        cursor++;
        if (cursor >= MENU_N) cursor = 0;
        draw_menu_line(old);
        draw_menu_line(cursor);
        beep(300, 6, 1);
    } else if (pressed & (MOVE_UP | MOVE_LEFT)) {
        int old = cursor;
        cursor--;
        if (cursor < 0) cursor = MENU_N - 1;
        draw_menu_line(old);
        draw_menu_line(cursor);
        beep(360, 6, 1);
    } else if (pressed & MOVE_FIRE) {
        do_action(cursor);
        if (game_state != 2)
            return;
    }
    if (header_dirty)
        draw_header();
    if (field_dirty)
        draw_field();
    if (msg_dirty)
        draw_message();
    if (menu_dirty)
        draw_menu();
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
    month = 1;
    cash = 500;
    land = 30;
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
