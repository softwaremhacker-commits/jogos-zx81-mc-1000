/*
 * METEORS ZX81 -> CCE MC-1000 (troca declarada)
 * Titulo pedido: Red Dead Redemption 2. Nao se
 * confirmou edicao ZX81 nas descricoes publicas
 * consultadas: e o jogo da Rockstar lancado para
 * PlayStation 4 e Xbox One em 2018 (PC em 2019),
 * sem versao para o Sinclair ZX81 (1981).
 * Substituto confirmado e ainda nao convertido:
 * Meteors, da Cassette 1 - Games da Sinclair
 * Research para o ZX81 (1981), ao lado de Orbit,
 * Sniper, Life, Wolfpack e Golf.
 * Descricao publica (catalogo Sinclair ZX81 e
 * resumos da coletanea): a nave cruza o espaco e
 * uma tempestade de meteoros irrompe sobre ela;
 * e preciso manobrar a nave entre os meteoros,
 * olhando adiante e tracando a rota. A nave fica
 * no topo, movendo-se para os lados, enquanto a
 * tempestade sobe pela tela. Batida reduz o fator
 * warp, inicialmente 5 e mostrado no casco, de um
 * em um ate zero, quando a nave esta avariada
 * demais para continuar; ao fim, o placar e
 * quantos anos-luz ela viajou.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM, codigo, desenho ou texto do original copiado.
 * Sem duplicata nos slugs do repositorio nem nas
 * pastas da sequencia 67 ao reservar esta.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 67 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (TLOAD, pagina reinicializada, placar
 * espelhado, IRQ propria 368 Hz sem encadear a da
 * ROM), matriz pelo AY reg7 reescrito, desenho
 * incremental, quem comeca escolhe teclado/joystick
 * (Q e o baixo do joystick 1).
 * CG6 128x192 $80=$98, RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 * Adaptacoes declaradas: faixa vertical curta de
 * manobra, escudo warp breve no fogo com recarga,
 * dificuldade Z/X e tempestade que aperta com a
 * distancia. Detalhes no README.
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
#define C_STAR    1
#define C_SHIP    0
#define C_CARGO   3
#define C_RING    2
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#elif defined(MONO)
#define C_BG      1
#define C_STAR    0
#define C_SHIP    0
#define C_CARGO   0
#define C_RING    0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#else
/* CG6: espaco azul, estrela e nave amarelas,
 * aneis verdes, carga vermelha */
#define C_BG      2
#define C_STAR    1
#define C_SHIP    1
#define C_CARGO   3
#define C_RING    0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#endif

/* ---- infraestrutura do conjunto: video CG6/RG6/SG6,
 * fonte 3x5 e de bloco, matriz pelo AY, IRQ propria
 * e som (padrao das sequencias recentes) ---- */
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

#ifdef MONO
#define RECT(x, y, w, h, c) rect_raw(x, y, w, h, (c) ? 3 : 0)
#else
#define RECT(x, y, w, h, c) rect_raw(x, y, w, h, c)
#endif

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
/* preenchimento por byte (2 elementos x 3 linhas);
 * quem chama ja recorta para a tela 64x48 */
static void rect_el(int x, int y, int w, int h,
                    unsigned char c)
{
    int yy, bx, bx0, bx1, r3;
    unsigned char *row;
    unsigned char m, ml;
    if (w <= 0 || h <= 0)
        return;
    bx0 = x >> 1;
    bx1 = (x + w - 1) >> 1;
    r3 = y % 3;
    ml = (unsigned char)(0x20 >> (r3 + r3));
    row = (unsigned char *)0x8000 + ((y / 3) << 5);
    for (yy = y; yy < y + h; yy++) {
        for (bx = bx0; bx <= bx1; bx++) {
            m = 0;
            if (bx * 2 >= x && bx * 2 < x + w)
                m |= ml;
            if (bx * 2 + 1 >= x && bx * 2 + 1 < x + w)
                m |= ml >> 1;
            if (c >= 4)
                row[bx] &= (unsigned char)~m;
            else
                row[bx] = (unsigned char)
                    ((row[bx] & 0x3F) | (c << 6) | m);
        }
        ml >>= 2;
        if (++r3 == 3) {
            r3 = 0;
            ml = 0x20;
            row += 32;
        }
    }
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
#ifndef SG6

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
    int k;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (k = 0; k < 4; k++)
        if (ch == "-!/> "[k] && ch != ' ')
            return font[37 + k];
    return font[0];
}

static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++) {
            /* trechos horizontais do glifo */
            col = 0;
            while (col < 3) {
                if (g[r] & (4 >> col)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (4 >> col)))
                        col++;
                    RECT(x + start * scale,
                         y + r * scale,
                         (col - start) * scale,
                         scale, c);
                } else
                    col++;
            }
        }
        x += 4 * scale;
    }
}

#endif

#ifdef SG6
/* letras de bloco 3x3 proprias (placar/painel SG6;
 * amostrar a fonte 3x5 em 3 linhas ilegibiliza) */
static void rect_fast(int x, int y, int w, int h, unsigned char c);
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
    for (; *s && x <= 60; s++) {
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
        for (r = 0; r < 3; r++) {
            col = 0;
            while (col < 3) {
                if (g[r] & (4 >> col)) {
                    int start = col;
                    while (col < 3 && (g[r] & (4 >> col)))
                        col++;
                    rect_fast(x + start, y + r,
                            col - start, 1, c);
                } else
                    col++;
            }
        }
        x += 4;
    }
}
#endif

static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_fast(0, pos, 64, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    RECT(0, pos, 128, 16, C_BG);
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
    /* H M 9 T espaco ENTER Z X na matriz */
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFB, 0xFE};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x08, 0x08};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'Z', 'X'};
    unsigned int cur = 0;
    int i;
    ev_char = 0;
    for (i = 0; i < 8; i++)
        if (scan_line(latch[i]) & mask[i]) {
            cur |= (unsigned int)(1 << i);
            if (!ev_char && !(ev_prev & (1 << i)))
                ev_char = chars[i];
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
    input_fire_joy = 0;
    input_fire_key = 0;
    if (control_joystick_mode) {
        /* joystick 1 na matriz: I sobe Q desce Y esq 1 dir 9 fogo */
        static const unsigned char ybit[5] =
            {0x02, 0x04, 0x08, 0x10, 0x20};
        static const unsigned char ymove[5] =
            {MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT, MOVE_FIRE};
        unsigned char y1 = scan_line(0xFD);
        int j;
        for (j = 0; j < 5; j++)
            if (y1 & ybit[j])
                input |= ymove[j];
        input_fire_joy = (y1 & 0x20) != 0;
    } else {
        /* teclado: O P I A M espaco */
        static const unsigned char latch[6] =
            {0x7F, 0xFE, 0xFD, 0xFD, 0xDF, 0xEF};
        static const unsigned char mask[6] =
            {0x02, 0x04, 0x02, 0x01, 0x02, 0x08};
        static const unsigned char move[6] =
            {MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN,
             MOVE_FIRE, MOVE_FIRE};
        int i;
        for (i = 0; i < 6; i++)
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

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 11; i++)
        if (i != 7)
            ay_write((unsigned char)i, 0);
    ay_write(6, 16);
}

static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    int i, frames;
    if (kind == 4) {
        ay_write(6, 12);
        ay_write(10, 8);
    }
    ay_write(0, (unsigned char)(per[kind] & 0xFF));
    ay_write(1, (unsigned char)((per[kind] >> 8) & 0x0F));
    ay_write(8, 10);
    frames = kind == 3 ? 6 : 3;
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_write(8, 0);
    ay_write(10, 0);
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}
/* ---------------- o jogo ----------------------------------------
 * Meteors resumido (catalogo Sinclair ZX81, Cassette 1
 * - Games, 1981): a nave cruza o espaco e uma tempestade
 * de meteoros irrompe sobre ela; e preciso manobrar a
 * nave entre os meteoros, olhando adiante e tracando a
 * rota. A nave fica no topo e se move para os lados
 * enquanto a tempestade sobe pela tela. Batida reduz o
 * fator warp, inicialmente 5 e mostrado no casco, de um
 * em um ate zero, quando a nave nao aguenta mais; ao
 * fim, o placar e quantos anos-luz ela viajou.
 * Adaptacoes declaradas: faixa vertical curta de
 * manobra (cima/baixo), escudo warp breve no fogo com
 * recarga longa, dificuldade Z/X (densidade/velocidade)
 * e tempestade que aperta com a distancia. */

#define MAX_METEORS 20
#define SHIP_W 7
#define SHIP_H 4
#define SHIP_MIN_X 1
#define SHIP_MAX_X 56
#define SHIP_MIN_Y 7
#define SHIP_MAX_Y 14

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, games, frame_no;
int difficulty, warp_factor, hits, dodged, shields;
int light_years, end_reason, meteor_count;
int ship_x, ship_y, invuln, shield_timer, shield_cool;
int meteors_x[MAX_METEORS];
int meteors_y[MAX_METEORS];
int meteors_on[MAX_METEORS];
static int hud_dirty, msg_dirty, prev_input;
static int move_tick, spawn_tick, dist_tick, elapsed;
static unsigned int rng_state;
static char message[18];
static int old_ship_x, old_ship_y, drawn;
static int old_mx[MAX_METEORS], old_my[MAX_METEORS];
static int old_mon[MAX_METEORS];

static const int spawn_by_diff[3] = {30, 24, 18};
static const int speed_by_diff[3] = {4, 3, 3};

/* estrelas de fundo (desenho proprio) */
static const unsigned char star_x[36] = {
    3,11,19,27,35,43,51,59,7,15,23,31,39,47,55,62,
    5,13,21,29,37,45,53,60,9,17,25,33,41,49,57,2,
    14,30,46,58
};
static const unsigned char star_y[36] = {
    8,12,9,14,10,13,8,11,18,22,17,24,19,26,20,23,
    30,34,29,36,31,38,33,40,42,45,41,44,39,43,46,27,
    16,28,15,35
};

/* digitos 3x3 para o fator warp no casco */
static const unsigned char warp_digit[6][3] = {
    {7,5,7}, {2,2,2}, {6,2,7},
    {7,3,7}, {5,7,1}, {7,6,6}
};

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
    hud_dirty = 1;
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

static void set_msg(const char *s)
{
    scopy(message, s);
    msg_dirty = 1;
}

#ifdef SG6
static void rect_fast(int x, int y, int w, int h,
                      unsigned char c)
{
    int bx0, bx1, by0, by1, bx, by, r;
    unsigned char *row;
    bx0 = x >> 1;
    bx1 = (x + w - 1) >> 1;
    by0 = y / 3;
    by1 = (y + h - 1) / 3;
    for (by = by0; by <= by1; by++) {
        unsigned char rmask = 0;
        for (r = 0; r < 3; r++) {
            int yy = by * 3 + r;
            if (yy >= y && yy < y + h)
                rmask |= (unsigned char)(0x30 >> (r + r));
        }
        row = (unsigned char *)0x8000 + (by << 5);
        for (bx = bx0; bx <= bx1; bx++) {
            unsigned char m = 0;
            if (bx * 2 >= x && bx * 2 < x + w)
                m |= (unsigned char)(rmask & 0x2A);
            if (bx * 2 + 1 >= x && bx * 2 + 1 < x + w)
                m |= (unsigned char)(rmask & 0x15);
            if (c >= 4)
                row[bx] &= (unsigned char)~m;
            else if (m == 0x3F)
                row[bx] = (unsigned char)((c << 6) | 0x3F);
            else
                row[bx] = (unsigned char)
                    ((row[bx] & ~m & 0x3F) | (c << 6) | m);
            if (c < 4 && m != 0x3F && m != 0)
                row[bx] = (unsigned char)
                    ((row[bx] & 0x3F) | (c << 6));
        }
    }
}
#endif

/* caixa em coordenadas logicas 64x48 */
static void box(int x, int y, int w, int h, unsigned char c)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 64) w = 64 - x;
    if (y + h > 48) h = 48 - y;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    rect_fast(x, y, w, h, c);
#else
    RECT(x * 2, y * 4, w * 2, h * 4, c);
#endif
}

static void hud_line(int sg_pos, int pos, const char *s,
                     unsigned char c)
{
#ifdef SG6
    (void)pos;
    text_at(sg_pos, s, c);
#else
    int x;
    (void)sg_pos;
    RECT(0, pos, 128, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 36; i++)
        box(star_x[i], star_y[i], 1, 1, C_RING);
}

/* repoe so as estrelas apagadas por uma caixa */
static void draw_stars_clip(int x, int y, int w, int h)
{
    int i;
    for (i = 0; i < 36; i++) {
        if (star_x[i] >= x && star_x[i] < x + w
            && star_y[i] >= y && star_y[i] < y + h)
            box(star_x[i], star_y[i], 1, 1, C_RING);
    }
}

static void draw_ship(void)
{
    int r, col;
    /* casco com o fator warp desenhado nele */
    box(ship_x + 2, ship_y, 3, 1, C_SHIP);
    box(ship_x, ship_y + 1, SHIP_W, 3, C_SHIP);
    box(ship_x, ship_y + 3, 2, 1, C_DANGER);
    box(ship_x + 5, ship_y + 3, 2, 1, C_DANGER);
    if (shield_timer > 0) {
        box(ship_x - 1, ship_y - 1, SHIP_W + 2, 1, C_ACC);
        box(ship_x - 1, ship_y + SHIP_H, SHIP_W + 2, 1, C_ACC);
    }
    for (r = 0; r < 3; r++)
        for (col = 0; col < 3; col++)
            if (warp_digit[warp_factor][r] & (4 >> col))
                box(ship_x + 2 + col, ship_y + 1 + r,
                    1, 1, C_BG);
}

static void draw_meteor(int i)
{
    int x = meteors_x[i];
    int y = meteors_y[i];
    box(x, y, 3, 2, C_CARGO);
    box(x + 1, y - 1, 1, 1, C_CARGO);
    box(x + 1, y, 1, 1, C_TXT);
}

static void draw_actors(void)
{
    int i;
    if (drawn) {
        /* desenho incremental: apaga so as posicoes
         * anteriores e repoe as estrelas de fundo */
        box(old_ship_x - 1, old_ship_y - 1,
            SHIP_W + 2, SHIP_H + 2, C_BG);
        draw_stars_clip(old_ship_x - 1, old_ship_y - 1,
                        SHIP_W + 2, SHIP_H + 2);
        for (i = 0; i < MAX_METEORS; i++) {
            if (old_mon[i]) {
                box(old_mx[i], old_my[i] - 1, 3, 3, C_BG);
                draw_stars_clip(old_mx[i], old_my[i] - 1,
                                3, 3);
            }
        }
    }
    for (i = 0; i < MAX_METEORS; i++)
        if (meteors_on[i])
            draw_meteor(i);
    /* nave piscando na invulnerabilidade pos-batida */
    if (invuln == 0 || shield_timer > 0
        || (frame_no & 4) == 0)
        draw_ship();
    old_ship_x = ship_x;
    old_ship_y = ship_y;
    for (i = 0; i < MAX_METEORS; i++) {
        old_mx[i] = meteors_x[i];
        old_my[i] = meteors_y[i];
        old_mon[i] = meteors_on[i];
    }
    drawn = 1;
}

static void draw_hud(void)
{
    char buf[36];
#ifdef SG6
    box(0, 0, 64, 6, C_BG);
#else
    RECT(0, 0, 128, 28, C_BG);
#endif
    buf[0] = 0;
#ifdef SG6
    pair(buf, "WARP", warp_factor);
    pair(buf, " ANOS", light_years);
#else
    pair(buf, "WARP ", warp_factor);
    pair(buf, " ANOS-LUZ ", light_years);
#endif
    hud_line(0, 0, buf, C_TXT);
    buf[0] = 0;
#ifdef SG6
    pair(buf, "DESVIO", dodged);
    pair(buf, " REC", hi_score);
#else
    pair(buf, "DESVIOS ", dodged);
    pair(buf, " RECORDE ", hi_score);
#endif
    hud_line(3, 14, buf, C_ACC);
    hud_dirty = 0;
}

static void draw_msg(void)
{
    hud_line(45, 180, message, C_TXT);
    msg_dirty = 0;
}

static void draw_scene(void)
{
    clear_screen();
    drawn = 0;
    draw_stars();
    draw_actors();
    draw_hud();
    draw_msg();
}

static void draw_title(void)
{
    static const char *const ls[10] = {
        "METEORS", "ZX81 1981",
        "DESVIE DA", "TEMPESTADE",
        "WARP 5 NO CASCO", "Z X DIFICULDADE",
        "H AJUDA M JOGA", "PREPARADO POR",
        "MARCELO COELHO", "SILVA"
    };
    char buf[22];
    clear_screen();
    panel_lines(ls, 10, 0);
    buf[0] = 0;
    pair(buf, "NIVEL ", difficulty + 1);
    panel_line(10, buf, C_ACC);
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P LADOS",
        "I A SOBE DESCE", "M ESCUDO WARP",
        "BATIDA TIRA 1", "DO FATOR WARP",
        "WARP ZERO FIM", "ANOS-LUZ E O",
        "PLACAR FINAL", "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 10, 1);
    game_state = 1;
}

static void stat_line(int row, const char *label, int v)
{
    char buf[28];
    buf[0] = 0;
    pair(buf, label, v);
    panel_line(row, buf, C_TXT);
}

static void draw_game_over(void)
{
    clear_screen();
    panel_line(1, "WARP ZERO!", C_DANGER);
    panel_line(2, "NAVE AVARIADA", C_TXT);
    stat_line(4, "ANOS-LUZ ", light_years);
    stat_line(5, "DESVIOS ", dodged);
    stat_line(6, "BATIDAS ", hits);
    stat_line(7, "RECORDE ", hi_score);
    panel_line(9, "M VOLTA", C_TXT);
    game_state = 3;
}

static void spawn_meteor(int y)
{
    int i;
    for (i = 0; i < MAX_METEORS; i++) {
        if (!meteors_on[i]) {
            meteors_on[i] = 1;
            meteors_x[i] = rnd(61);
            meteors_y[i] = y;
            meteor_count++;
            return;
        }
    }
}

static void setup_game(void)
{
    int i;
    score = 0;
    light_years = 0;
    warp_factor = 5;
    hits = 0;
    dodged = 0;
    shields = 0;
    end_reason = 0;
    meteor_count = 0;
    ship_x = 28;
    ship_y = 9;
    invuln = 0;
    shield_timer = 0;
    shield_cool = 0;
    move_tick = 0;
    spawn_tick = 0;
    dist_tick = 0;
    elapsed = 0;
    prev_input = 31;
    games++;
    rng_state = (unsigned int)(frame_no * 131 + 19811);
    for (i = 0; i < MAX_METEORS; i++)
        meteors_on[i] = 0;
    /* tempestade ja em curso, longe da nave */
    for (i = 0; i < 8; i++)
        spawn_meteor(20 + i * 3 + rnd(3));
    set_msg("DESVIE!");
    sync_score();
    draw_scene();
    game_state = 2;
}

static void hit_ship(void)
{
    warp_factor--;
    hits++;
    sfx_boom();
    if (warp_factor <= 0) {
        warp_factor = 0;
        end_reason = 1;
        sync_score();
        draw_game_over();
        return;
    }
    invuln = 45;
    set_msg("BATIDA! WARP -1");
    hud_dirty = 1;
}

static void update_game(int input)
{
    int pressed, i, interval, step;
    pressed = input & ~prev_input;
    prev_input = input;
    elapsed++;

    /* manobra continua, um passo a cada 2 quadros */
    if ((frame_no & 1) == 0) {
        if (input & MOVE_LEFT) {
            if (ship_x > SHIP_MIN_X)
                ship_x--;
        } else if (input & MOVE_RIGHT) {
            if (ship_x < SHIP_MAX_X)
                ship_x++;
        }
        if (input & MOVE_UP) {
            if (ship_y > SHIP_MIN_Y)
                ship_y--;
        } else if (input & MOVE_DOWN) {
            if (ship_y < SHIP_MAX_Y)
                ship_y++;
        }
    }

    if (pressed & MOVE_FIRE) {
        if (shield_cool == 0 && shield_timer == 0) {
            shield_timer = 45;
            shield_cool = 300;
            shields++;
            set_msg("ESCUDO WARP");
            sfx_flag();
        } else {
            sfx_bad();
        }
    }
    if (shield_timer > 0)
        shield_timer--;
    if (shield_cool > 0)
        shield_cool--;
    if (invuln > 0)
        invuln--;

    /* distancia: anos-luz ao ritmo do fator warp */
    if (++dist_tick >= 30) {
        dist_tick = 0;
        light_years += warp_factor;
        score = light_years;
        sync_score();
    }

    /* novos meteoros entram por baixo; a tempestade
     * aperta com a distancia percorrida */
    interval = spawn_by_diff[difficulty]
        - light_years / 120;
    if (interval < 9)
        interval = 9;
    if (++spawn_tick >= interval) {
        spawn_tick = 0;
        spawn_meteor(46);
    }

    /* meteoros sobem; passo acelera com a distancia */
    step = speed_by_diff[difficulty];
    if (light_years > 400 && step > 2)
        step--;
    if (++move_tick >= step) {
        move_tick = 0;
        for (i = 0; i < MAX_METEORS; i++) {
            if (!meteors_on[i])
                continue;
            meteors_y[i]--;
            if (meteors_y[i] < 6) {
                meteors_on[i] = 0;
                meteor_count--;
                dodged++;
                hud_dirty = 1;
            }
        }
    }

    /* colisao nave x meteoro */
    if (invuln == 0 && shield_timer == 0) {
        for (i = 0; i < MAX_METEORS; i++) {
            if (!meteors_on[i])
                continue;
            if (meteors_x[i] + 2 >= ship_x
                && meteors_x[i] <= ship_x + SHIP_W - 1
                && meteors_y[i] + 1 >= ship_y
                && meteors_y[i] - 1 <= ship_y + SHIP_H - 1) {
                meteors_on[i] = 0;
                meteor_count--;
                hit_ship();
                if (game_state != 2)
                    return;
                break;
            }
        }
    }

    draw_actors();
    if (hud_dirty)
        draw_hud();
    if (msg_dirty)
        draw_msg();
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
    difficulty = 1;
    warp_factor = 5;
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
            } else if (ev_char == 'Z') {
                difficulty = (difficulty + 2) % 3;
                draw_title();
            } else if (ev_char == 'X') {
                difficulty = (difficulty + 1) % 3;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state != 2) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[')
                draw_title();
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
