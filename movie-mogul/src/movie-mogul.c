/*
 * MOVIE MOGUL ZX81 -> CCE MC-1000 (troca declarada)
 * Titulo pedido: Chrono Trigger. Nao se confirmou
 * edicao ZX81: nas descricoes publicas consultadas e
 * jogo Square de 1995, lancado originalmente para
 * Super Nintendo (depois PlayStation, DS, celular e
 * PC), sem ZX81. Substituto confirmado e ainda nao
 * convertido: Movie Mogul (Carnell Software, ZX81,
 * no ZX Compendium de 1983; resenha da Sinclair User
 * de 1982 ja o descreve ao lado de Wumpus Adventure).
 * Descricao publica: gestao com orcamento limitado --
 * comprar um roteiro, decidir o tipo de filme,
 * contratar diretor, ator e atriz, decidir a cada dia
 * de filmagem quanto gastar nas opcoes vendo o
 * orcamento cair e, ao terminar, receber o placar
 * final como lucro ou prejuizo do filme. A resenha
 * cita ainda equilibrar filmagem em locacao e estudio,
 * a moda entre os cinefilos e imprevistos como a
 * briga entre o ator e a atriz principal.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM, codigo, desenho ou texto do original copiado.
 * Sem duplicata nos 256 slugs do repositorio nem nas
 * pastas da sequencia 65 ao reservar esta.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 65 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (TLOAD, pagina reinicializada, placar
 * espelhado, IRQ propria 368 Hz sem encadear a da
 * ROM), matriz pelo AY reg7 reescrito, desenho
 * incremental, quem comeca escolhe teclado/joystick
 * (Q e o baixo do joystick 1).
 * CG6 128x192 $80=$98, RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 * Adaptacoes declaradas: temporada de 5 filmes com
 * caixa comum, menus graficos, genero da moda visivel,
 * 5 dias de filmagem por filme, imprevistos sorteados
 * e bilheteria quadratica na qualidade. Detalhes no
 * README.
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
 * Movie Mogul resumido: com o caixa da temporada,
 * compre o roteiro, escolha o genero (o da moda rende
 * mais), contrate diretor, ator e atriz e decida o
 * gasto de cada um dos 5 dias de filmagem (economia,
 * estudio, locacao ou efeitos), com imprevistos. Na
 * estreia, a bilheteria depende da qualidade total e
 * do publico; lucro ou prejuizo volta ao caixa.
 * Temporada de 5 filmes; caixa abaixo do roteiro mais
 * barato e falencia. Adaptacao declarada no README. */

#define FILMS_TOTAL 5
#define DAYS_TOTAL  5

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 estreia 4 fim */
int score, hi_score, games, frame_no;
int difficulty, film_no, phase, cursor;
int cash, start_cash, spent, quality, day_no;
int trend_genre, chosen_genre, revenue, profit;
int films_done, hits, flops, choices, end_reason;
static int hud_dirty, msg_dirty, scene_dirty, prev_input;
static int repeat_timer;
static unsigned int rng_state;
static char message[18];

static const char *const script_name[3] =
    {"SIMPLES", "BOM", "PREMIADO"};
static const int script_cost[3] = {10, 30, 60};
static const int script_qual[3] = {15, 40, 70};
static const char *const genre_name[4] =
    {"ACAO", "COMEDIA", "TERROR", "ROMANCE"};
static const char *const director_name[3] =
    {"NOVATO", "SEGURO", "GENIO"};
static const int director_cost[3] = {10, 30, 60};
static const int director_qual[3] = {10, 30, 55};
static const char *const cast_name[3] =
    {"NOVO", "FAMOSO", "ESTRELA"};
static const int cast_cost[3] = {5, 25, 55};
static const int cast_qual[3] = {5, 25, 50};
static const char *const day_name[4] =
    {"ECONOMIA", "ESTUDIO", "LOCACAO", "EFEITOS"};
static const int day_cost[4] = {0, 15, 35, 60};
static const int day_qual[4] = {2, 10, 20, 32};
static const char *const phase_name[6] =
    {"1 ROTEIRO", "2 GENERO", "3 DIRETOR",
     "4 ATOR", "5 ATRIZ", "FILMAGEM"};

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static void sync_score(void)
{
    score = cash - start_cash;
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(cash & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((cash >> 8) & 0xFF);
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

static int options_no(void)
{
    if (phase == 1 || phase == 5)
        return 4;
    return 3;
}

static const char *option_name(int i)
{
    if (phase == 0) return script_name[i];
    if (phase == 1) return genre_name[i];
    if (phase == 2) return director_name[i];
    if (phase == 5) return day_name[i];
    return cast_name[i];
}

static int option_cost(int i)
{
    if (phase == 0) return script_cost[i];
    if (phase == 1) return 0;
    if (phase == 2) return director_cost[i];
    if (phase == 5) return day_cost[i];
    return cast_cost[i];
}

static int option_qual(int i)
{
    if (phase == 0) return script_qual[i];
    if (phase == 1) return i == trend_genre ? 25 : 0;
    if (phase == 2) return director_qual[i];
    if (phase == 5) return day_qual[i];
    return cast_qual[i];
}

static void draw_hud(void)
{
    char buf[36];
#ifdef SG6
    box(0, 0, 64, 7, C_BG);
#else
    RECT(0, 0, 128, 28, C_BG);
#endif
    buf[0] = 0;
#ifdef SG6
    pair(buf, "F", film_no);
    pair(buf, " CAIXA", cash);
#else
    pair(buf, "FILME ", film_no);
    pair(buf, " CAIXA ", cash);
#endif
    hud_line(1, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "QUAL ", quality);
    pair(buf, " GASTO ", spent);
    hud_line(4, 14, buf, C_ACC);
    hud_dirty = 0;
}

static void draw_msg(void)
{
    hud_line(44, 180, message, C_TXT);
    msg_dirty = 0;
}

static void draw_options(void)
{
    int i, n = options_no();
    char buf[24];
    for (i = 0; i < 4; i++) {
        if (i >= n) {
            panel_line(3 + i, "", C_TXT);
            continue;
        }
        buf[0] = 0;
        scat(buf, i == cursor ? ">" : " ");
        scat(buf, option_name(i));
        pair(buf, " ", option_cost(i));
        panel_line(3 + i, buf,
                   i == cursor ? C_ACC : C_TXT);
    }
}

static void draw_info(void)
{
    char buf[28];
    buf[0] = 0;
    scat(buf, "MODA ");
    scat(buf, genre_name[trend_genre]);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    if (phase == 5)
        pair(buf, "DIA ", day_no + 1);
    else
        scat(buf, "M CONFIRMA");
    if (phase == 5)
        scat(buf, " DE 5");
    panel_line(8, buf, C_TXT);
}

static void draw_strip(void)
{
    int x;
    /* tira de filme com furos e quadros no rodape */
    box(2, 40, 60, 3, C_DANGER);
    for (x = 4; x < 60; x += 6) {
        box(x, 40, 2, 1, C_BG);
        box(x, 41, 3, 1, C_TXT);
        box(x, 42, 2, 1, C_BG);
    }
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    panel_line(2, phase_name[phase], C_ACC);
    draw_options();
    draw_info();
    draw_strip();
    draw_msg();
    scene_dirty = 0;
}

/* troca de fase: so o painel muda (desenho incremental;
 * a tira de filme e o fundo ficam) */
static void draw_phase(void)
{
    panel_line(2, phase_name[phase], C_ACC);
    draw_options();
    draw_info();
    if (hud_dirty)
        draw_hud();
    if (msg_dirty)
        draw_msg();
    scene_dirty = 0;
}

static void draw_title(void)
{
    static const char *const ls[10] = {
        "MOVIE", "MOGUL ZX81",
        "COMPRE ROTEIRO", "CONTRATE ELENCO",
        "FILME 5 DIAS", "Z X DIFICULDADE",
        "H AJUDA M JOGA", "PREPARADO POR",
        "MARCELO COELHO", "SILVA"
    };
    char buf[22];
    clear_screen();
    panel_lines(ls, 10, 0);
    buf[0] = 0;
    pair(buf, "CAIXA ",
         difficulty == 0 ? 300 :
         difficulty == 1 ? 200 : 150);
    panel_line(10, buf, C_ACC);
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "I A ESCOLHE",
        "O P TAMBEM", "M CONFIRMA",
        "GENERO DA MODA", "RENDE MAIS",
        "5 FILMES", "NAO FALIR",
        "LUCRO NO FIM", "M VOLTA"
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

static void draw_result(void)
{
    clear_screen();
    panel_line(1, profit >= 0 ? "SUCESSO!" : "FRACASSO",
               profit >= 0 ? C_ACC : C_DANGER);
    stat_line(3, "FILME ", film_no);
    stat_line(4, "QUALIDADE ", quality);
    stat_line(5, "BILHETERIA ", revenue);
    stat_line(6, "LUCRO ", profit);
    stat_line(7, "CAIXA ", cash);
    panel_line(9, film_no >= FILMS_TOTAL ?
               "M FINAL" : "M PROXIMO", C_TXT);
    game_state = 3;
}

static void draw_game_over(void)
{
    clear_screen();
    if (end_reason == 1)
        panel_line(1, "FALIU!", C_DANGER);
    else if (score > 0)
        panel_line(1, "MOGUL VENCEU", C_ACC);
    else
        panel_line(1, "FIM TEMPORADA", C_TXT);
    stat_line(3, "FILMES ", films_done);
    stat_line(4, "SUCESSOS ", hits);
    stat_line(5, "CAIXA ", cash);
    stat_line(6, "LUCRO ", score);
    stat_line(7, "RECORDE ", hi_score);
    panel_line(9, "M VOLTA", C_TXT);
    game_state = 4;
}

static void setup_film(void)
{
    phase = 0;
    cursor = 0;
    spent = 0;
    quality = 0;
    day_no = 0;
    chosen_genre = -1;
    revenue = 0;
    profit = 0;
    trend_genre = rnd(4);
    prev_input = 31;
    repeat_timer = 0;
    if (cash < script_cost[0]) {
        end_reason = 1;
        sync_score();
        draw_game_over();
        return;
    }
    set_msg("ESCOLHA ROTEIRO");
    sync_score();
    draw_scene();
    game_state = 2;
}

static void setup_game(void)
{
    start_cash = difficulty == 0 ? 300 :
                 difficulty == 1 ? 200 : 150;
    cash = start_cash;
    film_no = 1;
    films_done = 0;
    hits = 0;
    flops = 0;
    choices = 0;
    end_reason = 0;
    score = 0;
    games++;
    rng_state = (unsigned int)(frame_no * 131 + 42443);
    setup_film();
}

static void release_film(void)
{
    long rev;
    int audience;
    audience = 70 + rnd(61);      /* publico 70 a 130% */
    rev = (long)quality * (long)quality / 160L;
    rev = rev * (long)audience / 100L;
    revenue = (int)rev;
    profit = revenue - spent;
    cash += revenue;
    films_done++;
    if (profit >= 0) {
        hits++;
        sfx_fanfare();
    } else {
        flops++;
        sfx_bad();
    }
    sync_score();
    draw_result();
}

static void confirm_choice(void)
{
    int cost = option_cost(cursor);
    int roll;
    if (cost > cash) {
        set_msg("SEM DINHEIRO");
        sfx_bad();
        return;
    }
    cash -= cost;
    spent += cost;
    quality += option_qual(cursor);
    choices++;
    if (quality < 0)
        quality = 0;
    sync_score();
    if (phase == 1) {
        chosen_genre = cursor;
        if (cursor == trend_genre) {
            set_msg("GENERO NA MODA");
            sfx_flag();
        } else {
            set_msg("FORA DA MODA");
            sfx_ok();
        }
    } else if (phase < 5) {
        set_msg("CONTRATADO");
        sfx_ok();
    }
    if (phase < 5) {
        phase++;
        cursor = 0;
        scene_dirty = 1;
        return;
    }
    /* dia de filmagem: imprevisto sorteado */
    day_no++;
    roll = rnd(10);
    if (roll == 0) {
        /* briga entre os protagonistas */
        quality -= 8;
        if (quality < 0)
            quality = 0;
        if (cash >= 10) {
            cash -= 10;
            spent += 10;
        }
        set_msg("BRIGA NO SET!");
        sfx_boom();
    } else if (roll == 1 && cursor == 2) {
        quality -= 5;
        if (quality < 0)
            quality = 0;
        set_msg("CHUVA LOCACAO");
        sfx_bad();
    } else if (roll == 2) {
        quality += 10;
        set_msg("CENA PERFEITA");
        sfx_flag();
    } else {
        set_msg("DIA GRAVADO");
        sfx_ok();
    }
    sync_score();
    if (day_no >= DAYS_TOTAL) {
        release_film();
        return;
    }
    cursor = 0;
    scene_dirty = 1;
}

static void update_game(int input)
{
    int pressed, n;
    /* menu: so a borda da tecla, sem auto-repeat */
    pressed = input & ~prev_input;
    prev_input = input;
    n = options_no();
    if (pressed & MOVE_FIRE) {
        confirm_choice();
    } else if (pressed & MOVE_DOWN) {
        cursor++;
        if (cursor >= n)
            cursor = 0;
        draw_options();
        sfx_ok();
    } else if (pressed & MOVE_UP) {
        cursor--;
        if (cursor < 0)
            cursor = n - 1;
        draw_options();
        sfx_ok();
    } else if (pressed & MOVE_RIGHT) {
        cursor++;
        if (cursor >= n)
            cursor = 0;
        draw_options();
        sfx_ok();
    } else if (pressed & MOVE_LEFT) {
        cursor--;
        if (cursor < 0)
            cursor = n - 1;
        draw_options();
        sfx_ok();
    }
    if (game_state != 2)
        return;
    if (scene_dirty)
        draw_phase();
    else {
        if (hud_dirty)
            draw_hud();
        if (msg_dirty)
            draw_msg();
    }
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
    film_no = 1;
    cash = 200;
    start_cash = 200;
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
                || ev_char == '\\' || ev_char == '[') {
                if (game_state == 3) {
                    if (film_no >= FILMS_TOTAL) {
                        end_reason = 2;
                        sync_score();
                        draw_game_over();
                    } else {
                        film_no++;
                        setup_film();
                    }
                } else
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
