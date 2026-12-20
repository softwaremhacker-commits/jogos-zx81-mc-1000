/*
 * GULP! ZX81 -> CCE MC-1000 (troca declarada)
 * -------------------------------------------------------
 * Titulo pedido: Quake. Nao se confirmou edicao ZX81:
 * Quake (id Software, 1996) e FPS de PC/console, sem
 * ZX81 nas descricoes publicas consultadas (so demo
 * homebrew posterior para ZX Spectrum).
 * Substituto confirmado e ainda nao convertido:
 * Gulp! (Campbell Systems, 1982, ZX81): labirinto
 * visto de cima, comer todos os pontos para limpar
 * o labirinto, um ogro persegue e o toque custa uma
 * de cinco vidas; opcoes de labirinto (cinco),
 * velocidade e grau antes de jogar, segundo a
 * descricao publica. Recriacao original em C (z88dk,
 * +mc1000) a partir dessa descricao; nenhuma ROM
 * baixada, nenhum codigo, desenho ou texto do
 * original copiado. Sem duplicata nos 244 slugs do
 * repositorio nem nas pastas da sequencia 62 ao
 * reservar esta.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 62 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so celulas que
 * mudam e o HUD), quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1).
 * CG6 128x192 $80=$98, fiel RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; placar em letras de bloco; EMU1000
 * nao renderiza SG6). BSS < $4000.
 * Sem soma de comparacoes booleanas.
 *
 * Adaptacoes: bonus nos cantos, impulso com fogo
 * gastando energia, velocidade/grau sobem por nivel.
 * Detalhes no README.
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
 * Gulp!: labirinto visto de cima; comer todos os
 * pontos para limpar o labirinto enquanto o ogro
 * persegue; toque do ogro custa uma das cinco vidas.
 * Cinco labirintos a escolher no titulo (Z/X), como
 * nas opcoes descritas do original; velocidade e
 * grau sobem a cada labirinto limpo. Adaptacoes
 * declaradas: bonus nos cantos, impulso com fogo
 * gastando energia e ogro com perseguição por
 * distancia. Desenho incremental: so as celulas do
 * jogador e do ogro, o HUD e a mensagem quando mudam. */

#define MW 27
#define MH 17
#define OX 5
#define OY 8

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 limpo 4 fim */
int score, hi_score, games, frame_no;
int maze_no, level_no, lives, dots_left, dots_eaten;
int player_x, player_y, ogre_x, ogre_y;
int player_dir, energy, dashes, deaths, end_reason;
static int hud_dirty, msg_dirty, prev_input;
static int want_dir, ogre_dir, step_timer, ogre_timer;
static int death_timer;
static unsigned int rng_state;
static char message[16];
static unsigned char dots[MH][MW];

static const char *const mazes[5][MH] = {
{ "###########################",
  "#o..........#.......#....o#",
  "###.#.#.#####.###.#.#.#.###",
  "#...#.#.......#.#.#.#.#...#",
  "#.###.#.###.###.#.#.#.###.#",
  "#.#.......#.....#.......#.#",
  "#.#.#.###.#####.#.#####.#.#",
  "#...#.......#...#.........#",
  "#.#####.###.##.########.#.#",
  "#.......#.#.........#.....#",
  "#.#.#####.#########...###.#",
  "#...#...#.......#...#.#...#",
  "###.#.#.#.###.###.###.#.###",
  "#.....#.#...#...#...#.#.#.#",
  "#.###.#.#.#.#.#.###.#.#.#.#",
  "#o..#.........#.......#..o#",
  "###########################" },
{ "###########################",
  "#o....#.#.........#......o#",
  "#####.#.#.###.#.###.###.#.#",
  "#.....#.#.#...#.#...#.#...#",
  "#.#####.#.#.#.#.#.#.#.#.###",
  "#.#...#.........#.#...#...#",
  "#.#.###.##..#.#.#.#.#.###.#",
  "#.#.....#...#.#.#.#.#...#.#",
  "#.###.###.#.#.###.#.#####.#",
  "#...#...#...#.....#.#.....#",
  "###.#.###.#.###.###.#.###.#",
  "#.#.#.#...#...#.....#...#.#",
  "#.#.###.#####.#########.#.#",
  "#...#...#...#...#.........#",
  "#.###.###.#.###.#.#######.#",
  "#o....#...#.......#......o#",
  "###########################" },
{ "###########################",
  "#o..#...#.....#..........o#",
  "###.###.#.#.#...###.####.##",
  "#.#...#...#...#.#...#.....#",
  "#.###.#.###.#.#.#.###.###.#",
  "#.....#.#...#.#.#.#.#...#.#",
  "#.#######.###.#.#.#.###.###",
  "#.....#...#...#.#.#.......#",
  "#####.#.###.#.###.#.#####.#",
  "#.#...#.#...#.....#.#.....#",
  "#.#.###.#.###.#####.#.###.#",
  "#.#.#...#...........#...#.#",
  "#.#.#.#.#.###.#########.#.#",
  "#.#.#.#.#...#.......#...#.#",
  "#...#.#.###.#########.###.#",
  "#o....#...............#..o#",
  "###########################" },
{ "###########################",
  "#o#...................#..o#",
  "#.#####.#########.###.#.#.#",
  "#.....#.#.......#...#.#.#.#",
  "#####...#.#####.###.###.#.#",
  "#.....#.#.......#...#...#.#",
  "###.#.#.###.#.###.###.###.#",
  "#...#.#.#...#...#.........#",
  "#.#.#.#...#####.#####.###.#",
  "#.#.#.#.#.#...#.....#.#...#",
  "#.###.#.#.###.#.###.#.#.#.#",
  "#...#.#.#.#...#...#.#.#.#.#",
  "#.#.#.#.#.#...#.#.#.###.#.#",
  "#.#...#.#...#...#.#...#.#.#",
  "#.#######.#.#######.#.#.#.#",
  "#o........#.............#o#",
  "###########################" },
{ "###########################",
  "#o#...#.#.........#......o#",
  "#.#.#.#.#.#.###.###.#.#####",
  "#.#.#.#.#.#.#...#...#.....#",
  "#.#.#.#...#.#####.#######.#",
  "#...#.#...#.....#.#.#.....#",
  "#####.#.###.#.#.#...#.###.#",
  "#.#...#.#.#...#.#.....#.#.#",
  "#...###.#.#.###.#######.#.#",
  "#.#...#.#.#...#.#.....#.#.#",
  "#.###.#.#.###.#.#.#.#.#.#.#",
  "#...#.#.#.#.#.#...#.#...#.#",
  "#.###.#.#.#...#####.#####.#",
  "#.....#.#.#...#...........#",
  "#.#######.#.###.#####.#####",
  "#o........#.....#........o#",
  "###########################" }
};
/* direcoes 0 dir 1 esq 2 cima 3 baixo */
static const int dir_x[4] = {1, -1, 0, 0};
static const int dir_y[4] = {0, 0, -1, 1};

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
                    ((row[bx] & ~m & 0x3F) | (c << 6)
                     | (row[bx] & 0xC0 & 0) | m);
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

static void draw_hud(void)
{
    char buf[34];
#ifdef SG6
    box(0, 0, 64, 7, C_BG);
#else
    RECT(0, 0, 128, 28, C_BG);
#endif
#ifdef SG6
    buf[0] = 0;
    pair(buf, "L", level_no);
    pair(buf, " PTS", score);
    pair(buf, " V", lives);
    hud_line(1, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "P", dots_left);
    pair(buf, " E", energy);
    hud_line(4, 14, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "L", level_no);
    pair(buf, " PTS", score);
    pair(buf, " VIDAS", lives);
    hud_line(1, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", dots_left);
    pair(buf, " ENERGIA ", energy);
    hud_line(4, 14, buf, C_ACC);
#endif
    hud_dirty = 0;
}

static void draw_msg(void)
{
    hud_line(44, 180, message, C_TXT);
    msg_dirty = 0;
}

#if defined(SG6)
#define C_WALL 2
#define C_DOT 2
#elif defined(MONO)
#define C_WALL 0
#define C_DOT 0
#else
#define C_WALL 0
#define C_DOT 0
#endif

static int is_wall(int x, int y)
{
    if (x < 0 || y < 0 || x >= MW || y >= MH)
        return 1;
    return mazes[maze_no][y][x] == '#';
}

static void draw_cell(int x, int y)
{
    int px = OX + x * 2, py = OY + y * 2;
    if (is_wall(x, y)) {
        box(px, py, 2, 2, C_WALL);
        return;
    }
    box(px, py, 2, 2, C_BG);
    if (dots[y][x] == 1)
        box(px, py, 1, 1, C_DOT);
    else if (dots[y][x] == 2) {
        box(px, py, 2, 1, C_DANGER);
        box(px, py + 1, 2, 1, C_PLAYER);
    }
}

static void draw_player(void)
{
    int px = OX + player_x * 2, py = OY + player_y * 2;
    box(px, py, 2, 2, C_PLAYER);
    box(px + (player_dir == 0 ? 1 : 0), py, 1, 1, C_BG);
}

static void draw_ogre(void)
{
    int px = OX + ogre_x * 2, py = OY + ogre_y * 2;
    box(px, py, 2, 2, C_DANGER);
    box(px, py, 1, 1, C_DOT);
    box(px + 1, py, 1, 1, C_TXT);
}

static void draw_scene(void)
{
    int x, y;
    clear_screen();
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            if (is_wall(x, y) || dots[y][x])
                draw_cell(x, y);
    draw_hud();
    draw_msg();
    draw_ogre();
    draw_player();
}

static void draw_title(void)
{
    static const char *const ls[10] = {
        "GULP", "LABIRINTO ZX81",
        "COMA OS PONTOS", "FUJA DO OGRO",
        "Z X LABIRINTO", "H AJUDA M JOGA",
        "PREPARADO POR", "MARCELO COELHO",
        "SILVA", ""
    };
    char buf[20];
    clear_screen();
    panel_lines(ls, 9, 1);
    buf[0] = 0;
    pair(buf, "LABIRINTO ", maze_no + 1);
    panel_line(10, buf, C_ACC);
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P ESQ DIR",
        "I SOBE A DESCE", "M IMPULSO",
        "COMA TUDO", "OGRO TIRA VIDA",
        "CINCO VIDAS", "CANTOS BONUS",
        "LIMPE E SUBA", "M VOLTA"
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

static void draw_clear(void)
{
    clear_screen();
    panel_line(1, "LABIRINTO LIMPO", C_ACC);
    stat_line(3, "NIVEL ", level_no);
    stat_line(4, "PONTOS ", score);
    stat_line(5, "VIDAS ", lives);
    panel_line(7, "M PROXIMO", C_TXT);
    game_state = 3;
}

static void draw_game_over(void)
{
    clear_screen();
    panel_line(1, "OGRO VENCEU", C_DANGER);
    stat_line(3, "NIVEL ", level_no);
    stat_line(4, "COMIDOS ", dots_eaten);
    stat_line(5, "PONTOS ", score);
    stat_line(6, "RECORDE ", hi_score);
    panel_line(8, "M VOLTA", C_TXT);
    game_state = 4;
}

static void place_actors(void)
{
    int x;
    player_x = 13; player_y = 15;
    for (x = 13; x < MW; x++)
        if (!is_wall(x, 15)) { player_x = x; break; }
    ogre_x = 13; ogre_y = 1;
    for (x = 13; x < MW; x++)
        if (!is_wall(x, 1)) { ogre_x = x; break; }
    player_dir = 0;
    want_dir = 0;
    ogre_dir = 3;
    step_timer = 0;
    ogre_timer = 0;
    death_timer = 0;
    prev_input = 31;
}

static void setup_maze(void)
{
    int x, y;
    dots_left = 0;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++) {
            char ch = mazes[maze_no][y][x];
            dots[y][x] = ch == '.' ? 1 : ch == 'o' ? 2 : 0;
            if (dots[y][x])
                dots_left++;
        }
    place_actors();
    set_msg("COMA TUDO");
    sync_score();
    draw_scene();
    game_state = 2;
}

static void setup_game(void)
{
    level_no = 1;
    lives = 5;
    score = 0;
    dots_eaten = 0;
    dashes = 0;
    deaths = 0;
    energy = 60;
    end_reason = 0;
    games++;
    rng_state = (unsigned int)(frame_no * 131 + 42443);
    setup_maze();
}

static void eat_here(void)
{
    unsigned char d = dots[player_y][player_x];
    if (!d)
        return;
    dots[player_y][player_x] = 0;
    dots_left--;
    dots_eaten++;
    if (d == 2) {
        score += 100;
        energy += 30;
        set_msg("BONUS");
        sfx_flag();
    } else {
        score += 10;
        if (energy < 100)
            energy++;
    }
    if (energy > 100)
        energy = 100;
    sync_score();
}

static void die(void)
{
    deaths++;
    lives--;
    hud_dirty = 1;
    sfx_boom();
    if (lives <= 0) {
        end_reason = 1;
        draw_game_over();
        return;
    }
    set_msg("OGRO PEGOU");
    draw_cell(player_x, player_y);
    draw_cell(ogre_x, ogre_y);
    place_actors();
    draw_ogre();
    draw_player();
    death_timer = 20;
}

static void check_touch(void)
{
    if (game_state == 2 && death_timer == 0
        && player_x == ogre_x && player_y == ogre_y)
        die();
}

static void player_step(void)
{
    int nx, ny, old_x, old_y;
    if (!is_wall(player_x + dir_x[want_dir],
                 player_y + dir_y[want_dir]))
        player_dir = want_dir;
    nx = player_x + dir_x[player_dir];
    ny = player_y + dir_y[player_dir];
    if (is_wall(nx, ny))
        return;
    old_x = player_x; old_y = player_y;
    player_x = nx; player_y = ny;
    eat_here();
    draw_cell(old_x, old_y);
    if (ogre_x == old_x && ogre_y == old_y)
        draw_ogre();
    draw_player();
    check_touch();
}

static void do_dash(void)
{
    int i, old_x, old_y;
    if (energy < 20 || death_timer > 0)
        return;
    if (is_wall(player_x + dir_x[player_dir],
                player_y + dir_y[player_dir])) {
        set_msg("PAREDE");
        sfx_bad();
        return;
    }
    energy -= 20;
    dashes++;
    hud_dirty = 1;
    set_msg("IMPULSO");
    sfx_ok();
    for (i = 0; i < 2; i++) {
        int nx = player_x + dir_x[player_dir];
        int ny = player_y + dir_y[player_dir];
        if (is_wall(nx, ny))
            break;
        old_x = player_x; old_y = player_y;
        player_x = nx; player_y = ny;
        eat_here();
        draw_cell(old_x, old_y);
        draw_player();
        check_touch();
        if (game_state != 2 || death_timer > 0)
            return;
    }
}

static void ogre_step(void)
{
    int d, best, best_score, nx, ny, old_x, old_y;
    int rev = ogre_dir ^ 1;
    best = -1;
    best_score = 999;
    for (d = 0; d < 4; d++) {
        int dist, sc;
        nx = ogre_x + dir_x[d];
        ny = ogre_y + dir_y[d];
        if (is_wall(nx, ny))
            continue;
        dist = nx - player_x;
        if (dist < 0) dist = -dist;
        sc = dist;
        dist = ny - player_y;
        if (dist < 0) dist = -dist;
        sc += dist;
        if (d == rev)
            sc += 6;
        sc += rnd(3);
        if (sc < best_score) {
            best_score = sc;
            best = d;
        }
    }
    if (best < 0)
        return;
    ogre_dir = best;
    old_x = ogre_x; old_y = ogre_y;
    ogre_x += dir_x[best];
    ogre_y += dir_y[best];
    draw_cell(old_x, old_y);
    if (player_x == old_x && player_y == old_y)
        draw_player();
    draw_ogre();
    check_touch();
}

static void update_game(int input)
{
    int pressed, ogre_period;
    pressed = input & ~prev_input;
    prev_input = input;
    if (input & MOVE_RIGHT) want_dir = 0;
    else if (input & MOVE_LEFT) want_dir = 1;
    else if (input & MOVE_UP) want_dir = 2;
    else if (input & MOVE_DOWN) want_dir = 3;
    if (death_timer > 0) {
        death_timer--;
        if (hud_dirty) draw_hud();
        if (msg_dirty) draw_msg();
        return;
    }
    check_touch();
    if (game_state != 2)
        return;
    if (pressed & MOVE_FIRE)
        do_dash();
    if (game_state != 2)
        return;
    if (++step_timer >= 3) {
        step_timer = 0;
        player_step();
        if (game_state != 2)
            return;
    }
    ogre_period = 6 - level_no;
    if (ogre_period < 3)
        ogre_period = 3;
    if (++ogre_timer >= ogre_period) {
        ogre_timer = 0;
        ogre_step();
        if (game_state != 2)
            return;
    }
    if (dots_left <= 0) {
        score += 500 + lives * 50;
        sync_score();
        sfx_fanfare();
        draw_clear();
        return;
    }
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
    maze_no = 0;
    level_no = 1;
    lives = 5;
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
                maze_no = (maze_no + 4) % 5;
                draw_title();
            } else if (ev_char == 'X') {
                maze_no = (maze_no + 1) % 5;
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
                    level_no++;
                    maze_no = (maze_no + 1) % 5;
                    setup_maze();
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
