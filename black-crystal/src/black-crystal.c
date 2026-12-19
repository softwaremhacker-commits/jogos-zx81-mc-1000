/*
 * BLACK CRYSTAL MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir das descricoes publicas do Black Crystal (Carnell,
 * Sinclair ZX81): aventura de fantasia em capitulos, explorando
 * terras em mapa, combatendo monstros, coletando tesouros e
 * recuperando o cristal negro. Nenhuma ROM foi baixada e nenhum
 * codigo, texto, mapa, desenho ou som do original foi copiado:
 * os 4 mapas, os textos em portugues, os monstros, os desenhos
 * em blocos e os sons foram criados para esta versao.
 * Sequencia 05 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-04: modo de jogo do
 * MC-1000 (fita principal -subtype=gaming/TLOAD, pagina de
 * variaveis 0x0100 reinicializada, pontuacao espelhada, IRQ da
 * ROM NAO encadeada, tick proprio de 368 Hz), matriz lida direto
 * pelo AY-3-8910 com reg7 reescrito a cada varredura. Quem
 * comeca escolhe: M/espaco = teclado (Q/A/O/P movem no mapa,
 * Q/A cursor nos menus, M confirma), fogo = joystick 1
 * (direcoes movem, fogo confirma/inventario). Nao misturar: o
 * Q e o "baixo" do joystick 1.
 * Variantes: fiel monocromatica (-DMONO) RG6/HGR 256x192
 * branco/preto, porta 0x80=0x9E; paralela colorida CG6
 * 128x192 4 cores CSS=0, porta 0x80=0x98, mapa e cenas em
 * blocos coloridos. SG6 nao foi usado: o A/S e global na porta
 * 0x80, sem misturar texto com blocos, e as letras de bloco
 * caberiam so 8 linhas por tela, pouco para mapa+HUD+menus;
 * os blocos vao em CG6.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(MONO)
#define C_BG     0
#define C_TXT    1
#define C_HI     1
#define C_BAD    1
#define C_BAR    1
#define C_PANEL  1
#define C_SKIN   0
#define C_UNIF   0
#define C_DARK   1
#define C_HDR    0
#define BG_BYTE  0x00
#else
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     2
#define C_TXT    1
#define C_HI     0
#define C_BAD    3
#define C_BAR    0
#define C_PANEL  3
#define C_SKIN   1
#define C_UNIF   0
#define C_DARK   2
#define C_HDR    1
#define BG_BYTE  0xAA
#endif

/* ---------------- desenho basico (grade logica 128x192) -------- */

static void plot(int x, int y, unsigned char c)
{
    unsigned char *p;
    int shift;
    if (x < 0 || x >= 128 || y < 0 || y >= 192)
        return;
    p = (unsigned char *)(0x8000 + y * 32 + (x >> 2));
    shift = 6 - (x & 3) * 2;
#ifdef MONO
    if (c)
        *p = (unsigned char)(*p | (3 << shift));
    else
        *p = (unsigned char)(*p & ~(3 << shift));
#else
    *p = (unsigned char)((*p & ~(3 << shift)) | ((c & 3) << shift));
#endif
}

/* retangulo preenchido byte a byte (o plot pixel a pixel do
 * sccz80 deixava as telas de texto lentas demais) */
static void rect(int x, int y, int w, int h, unsigned char c)
{
    int bx0, bx1, j, bx;
    unsigned char pat, m0, m1;
    if (w <= 0 || h <= 0)
        return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
#ifdef MONO
    pat = c ? 0xFF : 0x00;
#else
    pat = (unsigned char)((c & 3) * 0x55);
#endif
    bx0 = x >> 2;
    bx1 = (x + w - 1) >> 2;
    m0 = (unsigned char)(0xFF >> ((x & 3) * 2));
    m1 = (unsigned char)(0xFF << (6 - ((x + w - 1) & 3) * 2));
    for (j = 0; j < h; j++) {
        unsigned char *p = (unsigned char *)(0x8000 + (y + j) * 32);
        if (bx0 == bx1) {
            unsigned char m = (unsigned char)(m0 & m1);
            p[bx0] = (unsigned char)((p[bx0] & ~m) | (pat & m));
        } else {
            p[bx0] = (unsigned char)((p[bx0] & ~m0) | (pat & m0));
            for (bx = bx0 + 1; bx < bx1; bx++)
                p[bx] = pat;
            p[bx1] = (unsigned char)((p[bx1] & ~m1) | (pat & m1));
        }
    }
}

static void frame_rect(int x, int y, int w, int h, unsigned char c)
{
    rect(x, y, w, 1, c);
    rect(x, y + h - 1, w, 1, c);
    rect(x, y, 1, h, c);
    rect(x + w - 1, y, 1, h, c);
}

static void clear_screen(void)
{
    memset((void *)0x8000, BG_BYTE, 6144);
}

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

struct glyph { char ch; unsigned char rows[5]; };
static const struct glyph font[] = {
    {' ', {0,0,0,0,0}},
    {'0', {7,5,5,5,7}}, {'1', {2,6,2,2,7}}, {'2', {7,1,7,4,7}},
    {'3', {7,1,3,1,7}}, {'4', {5,5,7,1,1}}, {'5', {7,4,7,1,7}},
    {'6', {7,4,7,5,7}}, {'7', {7,1,2,2,2}}, {'8', {7,5,7,5,7}},
    {'9', {7,5,7,1,7}}, {'A', {2,5,7,5,5}}, {'B', {6,5,6,5,6}},
    {'C', {3,4,4,4,3}}, {'D', {6,5,5,5,6}}, {'E', {7,4,6,4,7}},
    {'F', {7,4,6,4,4}}, {'G', {3,4,5,5,3}}, {'H', {5,5,7,5,5}},
    {'I', {7,2,2,2,7}}, {'J', {7,1,1,5,2}}, {'K', {5,5,6,5,5}},
    {'L', {4,4,4,4,7}}, {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}},
    {'O', {2,5,5,5,2}}, {'P', {6,5,6,4,4}}, {'Q', {2,5,5,6,3}},
    {'R', {6,5,6,5,5}}, {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}},
    {'U', {5,5,5,5,7}}, {'V', {5,5,5,5,2}}, {'W', {5,5,7,7,5}},
    {'X', {5,5,2,5,5}}, {'Y', {5,5,2,2,2}}, {'Z', {7,1,2,4,7}},
    {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}}, {':', {0,2,0,2,0}},
    {'$', {3,6,2,3,6}}, {'*', {5,2,7,2,5}}, {'+', {0,2,7,2,0}},
    {'.', {0,0,0,0,2}}, {',', {0,0,0,2,4}}, {'?', {7,1,3,0,2}},
    {'/', {1,1,2,4,4}}, {'%', {5,1,2,4,5}}, {'(', {1,2,2,2,1}},
    {')', {4,2,2,2,4}}, {'>', {4,2,1,2,4}}, {'<', {1,2,4,2,1}},
    {'=', {0,7,0,7,0}},
    {0, {0,0,0,0,0}}
};

/* indice direto na fonte ordenada (sem busca linear por letra) */
static const struct glyph *glyph_for(char ch)
{
    static const char punct[] = "-!:$*+.,?/%()><=";
    int i;
    if (ch == ' ') return &font[0];
    if (ch >= '0' && ch <= '9') return &font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return &font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return &font[37 + i];
    return &font[0];
}

static void draw_text(int x, int y, const char *s, unsigned char c,
                      int scale)
{
    int r, col;
    const struct glyph *g;
    if (scale == 1) {
        /* caminho rapido: mascara de 16 bits por linha do glifo,
         * escrita direta na VRAM (texto e a tela inteira aqui) */
        unsigned int pat;
#ifdef MONO
        pat = c ? 0xFFFFU : 0U;
#else
        pat = (unsigned int)(c & 3) * 0x5555U;
#endif
        for (; *s; s++) {
            int bx, off;
            g = glyph_for(*s);
            if (x >= 0 && x < 126 && y >= 0 && y < 188) {
                bx = x >> 2;
                off = x & 3;
                for (r = 0; r < 5; r++) {
                    unsigned int mask = 0;
                    unsigned char *p;
                    for (col = 0; col < 3; col++)
                        if (g->rows[r] & (4 >> col))
                            mask |= 3U << (14 - (off + col) * 2);
                    if (!mask)
                        continue;
                    p = (unsigned char *)(0x8000 + (y + r) * 32
                                          + bx);
                    p[0] = (unsigned char)((p[0] & ~(mask >> 8))
                                           | (pat & (mask >> 8)));
                    if (mask & 0xFF)
                        p[1] = (unsigned char)((p[1] & ~mask)
                                               | (pat & mask));
                }
            }
            x += 4;
        }
        return;
    }
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g->rows[r] & (4 >> col))
                    rect(x + col * scale, y + r * scale,
                         scale, scale, c);
        x += 4 * scale;
    }
}

static int text_w(const char *s, int scale)
{
    return (int)strlen(s) * 4 * scale - scale;
}

static void draw_text_c(int y, const char *s, unsigned char c, int scale)
{
    draw_text((128 - text_w(s, scale)) / 2, y, s, c, scale);
}

/* linha de texto da grade 32x24 (8 px por linha) */
static void txt_line(int line, const char *s, unsigned char c)
{
    draw_text(2, line * 8 + 1, s, c, 1);
}

static void txt_line_c(int line, const char *s, unsigned char c)
{
    draw_text_c(line * 8 + 1, s, c, 1);
}

static void draw_num(int x, int y, int value, int digits,
                     unsigned char c)
{
    char buf[7];
    int i, neg;
    neg = 0;
    if (value < 0) {
        neg = 1;
        value = -value;
    }
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    if (neg)
        draw_text(x - 4, y, "-", c, 1);
    draw_text(x, y, buf, c, 1);
}


/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08 */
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

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    {
        static const unsigned char keys[4][3] = {
            {0x7F, 0x02, MOVE_LEFT},   /* O */
            {0xFE, 0x04, MOVE_RIGHT},  /* P */
            {0xDF, 0x02, MOVE_FIRE},   /* M */
            {0xEF, 0x08, MOVE_FIRE}    /* espaco */
        };
        int i;
        input_fire_key = 0;
        for (i = 0; i < 4; i++)
            if (scan_line(keys[i][0]) & keys[i][1]) {
                input |= keys[i][2];
                if (keys[i][2] == MOVE_FIRE)
                    input_fire_key = 1;
            }
    }
    if (input_fire_key) input |= MOVE_FIRE;
    return input;
}

/* IRQ propria de 368 Hz, sem encadear a da ROM */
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
    ay_write((unsigned char)(chan * 2),
             (unsigned char)(period & 0xFF));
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
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
    ay_noise(16, 0);
}

static void sound_off(void)
{
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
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

/* sequencias de notas (periodo, quadros); periodo 0 = ruido */
static void beep_seq(const unsigned char *seq, int n)
{
    int i;
    for (i = 0; i < n; i += 2) {
        if (seq[i] == 0) {
            ay_noise(12, 8);
            beep(764, 9, seq[i + 1]);
            sound_off();
        } else {
            beep(seq[i] * 4, 10, seq[i + 1]);
        }
    }
}
static const unsigned char seq_confirm[] = { 48, 3, 32, 4 };
static const unsigned char seq_cash[] = { 24, 2, 18, 2, 12, 4 };
static const unsigned char seq_fanfare[] = {
    64, 5, 48, 5, 32, 5, 24, 10 };
static const unsigned char seq_doom[] = {
    32, 6, 48, 6, 96, 14, 0, 8 };
static void sfx_confirm(void) { beep_seq(seq_confirm, 4); }
static void sfx_bad(void)     { beep(500, 10, 6); }
static void sfx_cash(void)    { beep_seq(seq_cash, 6); }
static void sfx_fanfare(void) { beep_seq(seq_fanfare, 8); }
static void sfx_doom(void)    { beep_seq(seq_doom, 8); }

/* ---------------- estado do jogo ------------------------------- */
#define MW 16
#define MH 10
#define NCHAP 4

int chapter;               /* 1..4 */
int player_x, player_y;
int hp, max_hp, mp, max_mp;
int gold, potions, level, xp;
int sword, armor;          /* 0..3 */
int shards, treasures, slain, moves;
int score, hi_score;
int game_state;            /* 0 titulo 1 mapa 2 combate 3 vila
                              4 mensagem 5 fim 6 inventario */
int ending_code;           /* 0 nenhum 1 cristal 2 morte */
int has_crystal;
int enemy_hp, enemy_max, enemy_atk, enemy_kind;
int guardian_flag;         /* 0 comum 1 guardiao 2 final */
static int rng_state;
static char cur_map[MH][MW + 1];
static const char *last_msg;
static int map_full, prev_x, prev_y, map_prev_input;
static const char *msg_l1;
static const char *msg_l2;

static const char *chap_name[NCHAP] = {
    "VALE VERDE", "DESERTO DO SOL",
    "MONTANHAS GELADAS", "TERRA DO CRISTAL"
};
static const char *chap_goal(void)
{
    return chapter < 4 ? "PEGUE O FRAGMENTO NA CAVERNA C"
                       : "ENTRE NA TORRE K: O CRISTAL!";
}
/* mapas originais 16x10: # muro ~ agua F floresta ^ montanha
 * V vila T tesouro C caverna G portao R santuario K torre */
static const char *maps[NCHAP][MH] = {
    { "################",
      "#S...F....T....#",
      "#..F....~~.....#",
      "#....V..~~..F..#",
      "#..F......^....#",
      "#.....T..^^..C.#",
      "#..~~......^...#",
      "#..~~..F.......#",
      "#....F.....T.G.#",
      "################" },
    { "################",
      "#S..^....T..F..#",
      "#....~~........#",
      "#.F..~~..V..^..#",
      "#......^....^..#",
      "#..T...^^....C.#",
      "#....F.........#",
      "#..~~....T..F..#",
      "#..~~..F.....G.#",
      "################" },
    { "################",
      "#S.F...^...T...#",
      "#....^^....~~..#",
      "#..V...^...~~..#",
      "#...F....^.....#",
      "#.T....^^....C.#",
      "#....R.....^...#",
      "#..~~..F.......#",
      "#..~~....T...G.#",
      "################" },
    { "################",
      "#S...F....T....#",
      "#..^....~~..F..#",
      "#....V..~~.....#",
      "#..F....^...^..#",
      "#.....T.^^...K.#",
      "#..~~......^...#",
      "#..~~..F..R....#",
      "#....F.....T...#",
      "################" }
};
static const unsigned char start_x[NCHAP] = { 1, 1, 1, 1 };
static const unsigned char start_y[NCHAP] = { 1, 1, 1, 1 };

static const char *enemy_name[6] = {
    "LOBO SELVAGEM", "GOBLIN", "ORC BRUTAL",
    "ESPECTRO", "TROLL", "GUARDIAO"
};

static int rnd(int n)
{
    rng_state = rng_state * 1103515245 + 12345;
    return (int)(((unsigned int)rng_state >> 16) % (unsigned int)n);
}

#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)

static void update_score(void)
{
    score = treasures * 50 + slain * 25 + shards * 200
          + gold + level * 10 + (has_crystal ? 1000 : 0);
    *MC_SCOREA = (unsigned char)(score & 0xFF);
    *MC_SCOREB = (unsigned char)((score >> 8) & 0xFF);
}

/* ---------------- interacao ------------------------------------ */
#define ACT_NONE 0
#define ACT_UP   1
#define ACT_DOWN 2
#define ACT_FIRE 3

static int wait_action(void)
{
    int input;
    for (;;) {
        frame_wait();
        input = read_input();
        if (!input)
            break;
    }
    for (;;) {
        frame_wait();
        rng_state += 1;
        input = read_input();
        if (input & MOVE_FIRE) return ACT_FIRE;
        if (input & MOVE_UP) return ACT_UP;
        if (input & MOVE_LEFT) return ACT_UP;
        if (input & MOVE_DOWN) return ACT_DOWN;
        if (input & MOVE_RIGHT) return ACT_DOWN;
    }
}

static void wait_confirm(void)
{
    int act;
    do {
        act = wait_action();
    } while (act != ACT_FIRE);
}

/* um toque de direcao/fogo no mapa, por borda: tecla ja
 * segurada ao voltar de outra tela nao dispara de novo */
static int wait_map_action(void)
{
    int input, fresh;
    for (;;) {
        frame_wait();
        rng_state += 1;
        input = read_input();
        fresh = input & ~map_prev_input;
        map_prev_input = input;
        if (fresh)
            return fresh;
    }
}

static int choose_menu(const char **labels, int n, int x, int line0)
{
    int cursor, i, act;
    cursor = 0;
    for (i = 0; i < n; i++)
        draw_text(x + 8, (line0 + i * 2) * 8 + 1, labels[i],
                  C_TXT, 1);
    for (;;) {
        for (i = 0; i < n; i++) {
            rect(x, (line0 + i * 2) * 8 + 1, 7, 7, C_BG);
            if (i == cursor)
                draw_text(x, (line0 + i * 2) * 8 + 1, ">",
                          C_HI, 1);
        }
        act = wait_action();
        if (act == ACT_UP) {
            cursor--;
            if (cursor < 0) cursor = n - 1;
            beep(255, 8, 2);
        } else if (act == ACT_DOWN) {
            cursor++;
            if (cursor >= n) cursor = 0;
            beep(255, 8, 2);
        } else {
            sfx_confirm();
            return cursor;
        }
    }
}

/* ---------------- desenho: cristal, heroi, monstros ------------ */
/* cristal negro em blocos (losango com brilho) */
static void draw_crystal(int x, int y, int s)
{
    int i;
    for (i = 0; i < 8; i++) {
        int w = (i < 4 ? i + 1 : 8 - i) * s;
        rect(x + 4 * s - w / 2, y + i * s, w, s,
             i % 2 ? C_BAD : C_TXT);
    }
    rect(x + 3 * s, y + s, s, s, C_HI);       /* brilho */
    rect(x + 4 * s, y + 2 * s, s, 2 * s, C_HI);
}

/* castelo em blocos */
static void draw_castle(int x, int y)
{
    rect(x, y + 14, 34, 22, C_PANEL);
    rect(x, y, 8, 36, C_PANEL);
    rect(x + 26, y, 8, 36, C_PANEL);
    rect(x + 13, y + 6, 8, 30, C_PANEL);
    rect(x + 1, y - 6, 6, 6, C_BAD);          /* bandeiras */
    rect(x + 27, y - 6, 6, 6, C_BAD);
    rect(x + 14, y, 6, 6, C_BAD);
    rect(x + 15, y + 24, 5, 12, C_DARK);       /* porta */
    plot(x + 3, y + 8, C_TXT);
    plot(x + 29, y + 8, C_TXT);
    plot(x + 16, y + 12, C_TXT);
}

/* monstros originais 12x10 em bitmap, 3 silhuetas */
static const unsigned int monster_art[3][10] = {
    { 0x30C,0x39C,0x1F8,0x2F4,0x3FC,0x168,0x0F0,0x198,0x30C,0x204 },
    { 0x0F0,0x3FC,0x6F6,0x7FE,0x36C,0x1F8,0x3FC,0x6F6,0x462,0x060 },
    { 0x402,0x606,0x3FC,0x5FA,0x7FE,0x294,0x1F8,0x090,0x198,0x30C }
};

static void draw_monster(int x, int y, int kind, int s)
{
    int r, col;
    unsigned char body, eye;
    body = (kind == 3 || kind == 5) ? C_BAD : C_HI;
    eye = C_TXT;
#ifdef MONO
    body = 1;
    eye = 0;
#endif
    for (r = 0; r < 10; r++)
        for (col = 0; col < 12; col++)
            if (monster_art[kind % 3][r] & (0x800 >> col))
                rect(x + col * s, y + r * s, s, s, body);
    rect(x + 3 * s, y + 3 * s, s, s, eye);
    rect(x + 8 * s, y + 3 * s, s, s, eye);
}

/* ---------------- mapa ----------------------------------------- */
static void tile_colors(char t, unsigned char *bg,
                        unsigned char *fg)
{
#ifdef MONO
    *bg = 0;
    *fg = 1;
    if (t == '#') { *bg = 1; *fg = 0; }
#else
    switch (t) {
    case '#': *bg = C_RED;    *fg = C_YELLOW; break;
    case '~': *bg = C_BLUE;   *fg = C_YELLOW; break;
    case '^': *bg = C_YELLOW; *fg = C_BLUE;   break;
    case 'V': case 'T': case 'R': case 'S':
              *bg = C_YELLOW; *fg = C_RED;    break;
    case 'C': case 'G': case 'K':
              *bg = C_RED;    *fg = C_YELLOW; break;
    default:  *bg = C_GREEN;  *fg = C_YELLOW; break;
    }
#endif
}

static void draw_tile(int tx, int ty)
{
    char t = cur_map[ty][tx];
    unsigned char bg, fg;
    char buf[2];
    int x = tx * 8, y = 20 + ty * 8;
    tile_colors(t, &bg, &fg);
    rect(x, y, 8, 8, bg);
    if (t != '.') {
        buf[0] = (t == 'F') ? '*' : t;
        buf[1] = 0;
        draw_text(x + 2, y + 2, buf, fg, 1);
    } else {
        plot(x + 3, y + 4, fg);
    }
    if (tx == player_x && ty == player_y) {
        /* heroi em blocos sobre a casa */
        rect(x + 3, y + 1, 2, 2, C_TXT);      /* cabeca */
        rect(x + 2, y + 3, 4, 3, C_BAD);      /* capa */
        rect(x + 2, y + 6, 1, 2, C_DARK);
        rect(x + 5, y + 6, 1, 2, C_DARK);
        plot(x + 6, y + 2, C_TXT);            /* espada */
        plot(x + 7, y + 1, C_TXT);
    }
}

static void draw_hud(void)
{
    rect(0, 0, 128, 19, C_PANEL);
    draw_text(2, 2, "CAP", C_HDR, 1);
    draw_num(18, 2, chapter, 1, C_HDR);
    draw_text(26, 2, chap_name[chapter - 1], C_HDR, 1);
    draw_text(2, 11, "HP", C_HDR, 1);
    draw_num(14, 11, hp, 3, C_HDR);
    draw_text(28, 11, "MP", C_HDR, 1);
    draw_num(40, 11, mp, 2, C_HDR);
    draw_text(52, 11, "NV", C_HDR, 1);
    draw_num(64, 11, level, 2, C_HDR);
    draw_text(76, 11, "$", C_HDR, 1);
    draw_num(84, 11, gold, 3, C_HDR);
    draw_text(100, 11, "FRAG", C_HDR, 1);
    draw_num(120, 11, shards, 1, C_HDR);
}

static void draw_map_screen(void)
{
    int tx, ty;
    game_state = 1;
    if (map_full) {
        clear_screen();
        /* fundo das casas de planicie/floresta de uma vez
         * (verde CG6 / preto mono = byte 0), so as casas
         * especiais sao desenhadas uma a uma */
        memset((void *)(0x8000 + 20 * 32), 0, 80 * 32);
        for (ty = 0; ty < MH; ty++)
            for (tx = 0; tx < MW; tx++)
                if (cur_map[ty][tx] != '.')
                    draw_tile(tx, ty);
        draw_tile(player_x, player_y);
        map_full = 0;
    } else {
        draw_tile(prev_x, prev_y);
        draw_tile(player_x, player_y);
        rect(0, 104, 128, 88, C_BG);
    }
    draw_hud();
    txt_line(13, chap_goal(), C_HI);
    txt_line(15, last_msg, C_TXT);
    txt_line(17, "V VILA T TESOURO R SANTUARIO", C_TXT);
    txt_line(19, "Q/A/O/P MOVE - M INVENTARIO", C_HI);
    txt_line(21, "POCAO", C_TXT);
    draw_num(30, 21 * 8 + 1, potions, 2, C_TXT);
    draw_text(44, 21 * 8 + 1, "ESPADA", C_TXT, 1);
    draw_num(72, 21 * 8 + 1, sword, 1, C_TXT);
    draw_text(80, 21 * 8 + 1, "ARMAD", C_TXT, 1);
    draw_num(104, 21 * 8 + 1, armor, 1, C_TXT);
    prev_x = player_x;
    prev_y = player_y;
    map_prev_input = read_input() & MOVE_FIRE;
}

static void message_screen(const char *l1, const char *l2)
{
    map_full = 1;
    game_state = 4;
    msg_l1 = l1;
    msg_l2 = l2;
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    draw_crystal(52, 30, 4);
    txt_line_c(9, l1, C_TXT);
    txt_line_c(11, l2, C_TXT);
    txt_line_c(15, "M/FOGO: CONTINUAR", C_HI);
    wait_confirm();
}

/* ---------------- combate -------------------------------------- */
static void draw_combat(const char *note)
{
    int fill;
    game_state = 2;
    clear_screen();
    draw_hud();
    rect(0, 20, 128, 62, C_BG);
    rect(0, 74, 128, 8, C_HI);                /* chao em blocos */
    draw_monster(guardian_flag ? 34 : 40, 24, enemy_kind,
                 guardian_flag ? 5 : 4);
    txt_line_c(11, enemy_name[enemy_kind], C_BAD);
    draw_text(14, 12 * 8 + 1, "HP MONSTRO", C_TXT, 1);
    frame_rect(58, 12 * 8 + 1, 52, 7, C_TXT);
    fill = enemy_max > 0 ? enemy_hp * 50 / enemy_max : 0;
    if (fill > 0)
        rect(59, 12 * 8 + 2, fill, 5, C_BAD);
    txt_line(14, note, C_TXT);
}

/* devolve 1 venceu, 0 fugiu, -1 morreu */
static int combat(int guardian)
{
    static const char *labels[4] = {
        "ATACAR", "MAGIA (3 MP)", "POCAO", "FUGIR"
    };
    int choice, dmg, note_kind;
    map_full = 1;
    guardian_flag = guardian;
    if (guardian == 2) {
        enemy_kind = 5;
        enemy_max = 60;
        enemy_atk = 12;
    } else if (guardian == 1) {
        enemy_kind = 5;
        enemy_max = 20 + chapter * 8;
        enemy_atk = 5 + chapter * 2;
    } else {
        enemy_kind = rnd(5);
        enemy_max = 10 + chapter * 5 + rnd(8);
        enemy_atk = 3 + chapter + rnd(3);
    }
    enemy_hp = enemy_max;
    note_kind = 0;
    sfx_bad();
    for (;;) {
        draw_combat(note_kind == 1 ? "VOCE ACERTOU!" :
                    note_kind == 2 ? "MONSTRO FERIU VOCE!" :
                    note_kind == 3 ? "SEM MP OU SEM POCAO!" :
                    guardian ? "GUARDIAO NO CAMINHO!"
                             : "UM MONSTRO APARECEU!");
        note_kind = 0;
        choice = choose_menu(labels, 4, 14, 16);
        if (choice == 3) {                    /* fugir */
            if (guardian) {
                last_msg = "SEM FUGA DO GUARDIAO!";
                note_kind = 3;
            } else if (rnd(100) < 65) {
                last_msg = "VOCE FUGIU DO MONSTRO.";
                guardian_flag = 0;
                return 0;
            } else {
                note_kind = 2;
            }
        } else if (choice == 2) {             /* pocao */
            if (potions <= 0) {
                note_kind = 3;
                continue;
            }
            potions--;
            hp += 15;
            if (hp > max_hp) hp = max_hp;
            sfx_cash();
            note_kind = 1;
        } else if (choice == 1) {            /* magia */
            if (mp < 3) {
                note_kind = 3;
                continue;
            }
            mp -= 3;
            dmg = 8 + level * 3 + rnd(6);
            enemy_hp -= dmg;
            beep(180, 10, 4);
            note_kind = 1;
        } else {                              /* atacar */
            dmg = 4 + level * 2 + sword * 3 + rnd(5);
            enemy_hp -= dmg;
            beep(120, 10, 3);
            note_kind = 1;
        }
        if (enemy_hp <= 0) {
            int gain_gold, gain_xp;
            slain++;
            gain_gold = guardian ? 40 + chapter * 15
                                 : 5 + rnd(12) + chapter * 2;
            gain_xp = guardian ? 25 : 6 + chapter * 2;
            gold += gain_gold;
            xp += gain_xp;
            last_msg = "MONSTRO VENCIDO! OURO/XP GANHOS.";
            sfx_fanfare();
            if (xp >= level * 20) {
                xp -= level * 20;
                level++;
                max_hp += 6;
                max_mp += 2;
                hp = max_hp;
                mp = max_mp;
                last_msg = "SUBIU DE NIVEL! HP/MP CHEIOS.";
            }
            update_score();
            guardian_flag = 0;
            return 1;
        }
        /* contra-ataque do monstro (nao apos falha de recurso) */
        if (note_kind != 3) {
            dmg = enemy_atk + rnd(4) - armor * 2;
            if (dmg < 1) dmg = 1;
            hp -= dmg;
            beep(420, 10, 4);
            if (hp <= 0) {
                hp = 0;
                guardian_flag = 0;
                return -1;
            }
            if (note_kind == 1)
                note_kind = 2;
        }
    }
}

/* ---------------- vila e inventario ---------------------------- */
static void town_screen(void)
{
    static const char *labels[5] = {
        "CURAR TUDO $10", "POCAO $8", "ESPADA $40",
        "ARMADURA $40", "SAIR DA VILA"
    };
    int choice, i;
    map_full = 1;
    game_state = 3;
    for (;;) {
        clear_screen();
        draw_hud();
        /* casas da vila em blocos */
        for (i = 0; i < 3; i++) {
            int x = 8 + i * 42;
            rect(x, 44, 30, 24, C_PANEL);
            rect(x - 2, 36, 34, 8, C_BAD);    /* telhado */
            rect(x + 11, 54, 8, 14, C_DARK);  /* porta */
            plot(x + 5, 50, C_TXT);
            plot(x + 24, 50, C_TXT);
        }
        txt_line_c(10, "VILA - LOJA E POUSADA", C_HI);
        draw_text(14, 11 * 8 + 1, "OURO $", C_TXT, 1);
        draw_num(42, 11 * 8 + 1, gold, 3, C_TXT);
        draw_text(62, 11 * 8 + 1, "HP", C_TXT, 1);
        draw_num(74, 11 * 8 + 1, hp, 3, C_TXT);
        draw_text(90, 11 * 8 + 1, "POC", C_TXT, 1);
        draw_num(106, 11 * 8 + 1, potions, 2, C_TXT);
        choice = choose_menu(labels, 5, 14, 13);
        if (choice == 4) {
            last_msg = "VOCE SAIU DA VILA.";
            return;
        }
        if (choice == 0 && gold >= 10) {
            gold -= 10; hp = max_hp; mp = max_mp; sfx_cash();
        } else if (choice == 1 && gold >= 8) {
            gold -= 8; potions++; sfx_cash();
        } else if (choice == 2 && gold >= 40 && sword < 3) {
            gold -= 40; sword++; sfx_cash();
        } else if (choice == 3 && gold >= 40 && armor < 3) {
            gold -= 40; armor++; sfx_cash();
        } else {
            sfx_bad();
        }
        update_score();
    }
}

static void inventory_screen(void)
{
    map_full = 1;
    game_state = 6;
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    txt_line_c(2, "INVENTARIO DO HEROI", C_HI);
    draw_crystal(8, 34, 2);
    draw_text(36, 36, "FRAGMENTOS", C_TXT, 1);
    draw_num(84, 36, shards, 1, C_TXT);
    draw_text(36, 46, "TESOUROS", C_TXT, 1);
    draw_num(84, 46, treasures, 2, C_TXT);
    draw_text(36, 56, "MONSTROS", C_TXT, 1);
    draw_num(84, 56, slain, 2, C_TXT);
    txt_line(9, "NIVEL", C_TXT);
    draw_num(36, 9 * 8 + 1, level, 2, C_TXT);
    draw_text(52, 9 * 8 + 1, "XP", C_TXT, 1);
    draw_num(64, 9 * 8 + 1, xp, 3, C_TXT);
    txt_line(11, "HP", C_TXT);
    draw_num(20, 11 * 8 + 1, hp, 3, C_TXT);
    draw_text(36, 11 * 8 + 1, "MP", C_TXT, 1);
    draw_num(48, 11 * 8 + 1, mp, 2, C_TXT);
    draw_text(64, 11 * 8 + 1, "OURO $", C_TXT, 1);
    draw_num(96, 11 * 8 + 1, gold, 3, C_TXT);
    txt_line(13, "POCOES", C_TXT);
    draw_num(36, 13 * 8 + 1, potions, 2, C_TXT);
    draw_text(52, 13 * 8 + 1, "ESPADA", C_TXT, 1);
    draw_num(84, 13 * 8 + 1, sword, 1, C_TXT);
    txt_line(15, "ARMADURA", C_TXT);
    draw_num(44, 15 * 8 + 1, armor, 1, C_TXT);
    txt_line(17, "META: CRISTAL NA TORRE K", C_TXT);
    txt_line_c(21, "M/FOGO: VOLTAR AO MAPA", C_HI);
    wait_confirm();
}

/* ---------------- fluxo do jogo -------------------------------- */
static void load_chapter(int ch)
{
    int y;
    chapter = ch;
    for (y = 0; y < MH; y++)
        memcpy(cur_map[y], maps[ch - 1][y], MW + 1);
    player_x = start_x[ch - 1];
    player_y = start_y[ch - 1];
}

static void new_game(void)
{
    hp = max_hp = 30;
    mp = max_mp = 10;
    gold = 20;
    potions = 2;
    level = 1;
    xp = 0;
    sword = 0;
    armor = 0;
    shards = 0;
    treasures = 0;
    slain = 0;
    moves = 0;
    ending_code = 0;
    has_crystal = 0;
    guardian_flag = 0;
    last_msg = "EXPLORE A TERRA, HEROI!";
    map_full = 1;
    map_prev_input = 0;
    load_chapter(1);
    update_score();
}

/* devolve 1 se o jogo acabou */
static int step_onto(char t, int px, int py)
{
    int result;
    if (t == 'T') {
        int gain = 15 + rnd(20) + chapter * 5;
        treasures++;
        gold += gain;
        if (treasures % 3 == 0)
            potions++;
        cur_map[player_y][player_x] = '.';
        last_msg = "TESOURO! OURO NO BOLSO.";
        sfx_cash();
        update_score();
        return 0;
    }
    if (t == 'V') {
        town_screen();
        return 0;
    }
    if (t == 'R') {
        hp += 12;
        if (hp > max_hp) hp = max_hp;
        mp = max_mp;
        last_msg = "SANTUARIO: HP/MP CHEIOS.";
        sfx_fanfare();
        return 0;
    }
    if (t == 'C' || t == 'K') {
        result = combat(t == 'K' ? 2 : 1);
        if (result < 0) {
            ending_code = 2;
            return 1;
        }
        if (t == 'K') {
            has_crystal = 1;
            ending_code = 1;
            update_score();
            return 1;
        }
        shards++;
        cur_map[player_y][player_x] = '.';
        last_msg = "FRAGMENTO OBTIDO!";
        update_score();
        message_screen("FRAGMENTO OBTIDO!",
                       "O PORTAO G ESTA ABERTO.");
        return 0;
    }
    if (t == 'G') {
        load_chapter(chapter + 1);
        last_msg = "NOVA TERRA, NOVOS PERIGOS.";
        message_screen(chap_name[chapter - 1],
                       chap_goal());
        return 0;
    }
    /* encontro aleatorio no mato e na montanha */
    if ((t == 'F' && rnd(100) < 18)
        || (t == '^' && rnd(100) < 25)
        || (t == '.' && rnd(100) < 6)) {
        result = combat(0);
        if (result < 0) {
            ending_code = 2;
            return 1;
        }
    }
    (void)px; (void)py;
    return 0;
}

static void play_game(void)
{
    int input, nx, ny;
    char t;
    new_game();
    message_screen("CAPITULO 1: VALE VERDE",
                   "PEGUE O FRAGMENTO NA CAVERNA C");
    for (;;) {
        draw_map_screen();
        input = wait_map_action();
        if (input & MOVE_FIRE) {
            inventory_screen();
            continue;
        }
        nx = player_x;
        ny = player_y;
        if (input & MOVE_UP) ny--;
        else if (input & MOVE_DOWN) ny++;
        else if (input & MOVE_LEFT) nx--;
        else if (input & MOVE_RIGHT) nx++;
        else
            continue;
        if (nx < 0 || nx >= MW || ny < 0 || ny >= MH)
            continue;
        t = cur_map[ny][nx];
        if (t == '#' || t == '~') {
            last_msg = t == '~' ? "AGUA FUNDA. NAO PASSA."
                                : "MURO DE PEDRA NO CAMINHO.";
            sfx_bad();
            continue;
        }
        if (t == 'G' && shards < chapter) {
            last_msg = "PORTAO SELADO: SEM FRAGMENTO!";
            sfx_bad();
            continue;
        }
        player_x = nx;
        player_y = ny;
        moves++;
        if (step_onto(t, nx, ny))
            break;
    }
}

/* ---------------- titulo e fim --------------------------------- */
static void draw_title(void)
{
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    draw_text_c(8, "BLACK", C_BAD, 3);
    draw_text_c(26, "CRYSTAL", C_BAD, 3);
    draw_castle(8, 52);
    draw_crystal(88, 52, 4);
    txt_line_c(12, "AVENTURA EM 4 CAPITULOS", C_TXT);
    txt_line_c(14, "EXPLORE, VENCA MONSTROS,", C_TXT);
    txt_line_c(15, "COLETE TESOUROS/FRAGMENTOS", C_TXT);
    txt_line_c(16, "E RECUPERE O CRISTAL NEGRO!", C_HI);
    if (hi_score > 0) {
        draw_text(34, 138, "RECORDE", C_TXT, 1);
        draw_num(66, 138, hi_score, 4, C_TXT);
    }
    txt_line_c(19, "M TECLADO - FOGO JOYSTICK", C_HI);
    txt_line_c(21, "DR MARCELO COELHO SILVA", C_TXT);
    txt_line_c(22, "ADVOGADO OAB-ES 28266", C_TXT);
}

static void title_screen(void)
{
    int input, blink;
    game_state = 0;
    draw_title();
    blink = 0;
    for (;;) {
        frame_wait();
        rng_state += 7;
        blink++;
        if ((blink & 31) == 0) {
            rect(8, 19 * 8, 112, 8, C_BG);
            if (blink & 32)
                txt_line_c(19, "M TECLADO - FOGO JOYSTICK",
                           C_HI);
        }
        input = read_input();
        if (input_fire_joy) {
            control_joystick_mode = 1;
            sfx_fanfare();
            return;
        }
        if (input_fire_key) {
            control_joystick_mode = 0;
            sfx_fanfare();
            return;
        }
    }
}

static void game_over_screen(void)
{
    game_state = 5;
    update_score();
    if (score > hi_score)
        hi_score = score;
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    if (ending_code == 1) {
        draw_text_c(10, "CRISTAL RECUPERADO!", C_HI, 1);
        txt_line_c(4, "O CRISTAL VOLTA AO REINO.", C_TXT);
        txt_line_c(5, "A SOMBRA SE DISSIPA. LENDA!", C_TXT);
        draw_crystal(46, 52, 6);
        draw_castle(8, 104);
    } else {
        draw_text_c(10, "O HEROI CAIU...", C_BAD, 1);
        txt_line_c(4, "OS MONSTROS VENCERAM.", C_TXT);
        txt_line_c(5, "O CRISTAL SEGUE PERDIDO.", C_TXT);
        draw_monster(40, 52, 4, 4);
    }
    draw_text(24, 148, "CAPITULO", C_TXT, 1);
    draw_num(64, 148, chapter, 1, C_TXT);
    draw_text(76, 148, "FRAG", C_TXT, 1);
    draw_num(96, 148, shards, 1, C_TXT);
    draw_text(24, 158, "PONTUACAO", C_TXT, 1);
    draw_num(76, 158, score, 4, C_TXT);
    draw_text(24, 168, "RECORDE", C_TXT, 1);
    draw_num(76, 168, hi_score, 4, C_TXT);
    txt_line_c(22, "M/FOGO: NOVA AVENTURA", C_HI);
    if (ending_code == 1)
        sfx_fanfare();
    else
        sfx_doom();
    wait_confirm();
}

/* ---------------- modo de jogo e partida ----------------------- */
#define MC_PLAY    ((volatile unsigned char *)0x0104)
#define MC_PLAYMX  ((volatile unsigned char *)0x0105)
#define MC_HEAD    ((volatile unsigned char *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile unsigned char *)0x010B)
#define MC_KEY0    ((volatile unsigned char *)0x011B)
#define MC_JOB     ((volatile unsigned char *)0x0120)
#define MC_SHAPE0  ((volatile unsigned char *)0x0125)
#define MC_JOBM    ((volatile unsigned char *)0x0130)
#define MC_DSNAM   ((volatile unsigned int *)0x0163)
#define MC_DENAM   ((volatile unsigned int *)0x0165)

static void gaming_mode_init(void)
{
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
    for (i = 0; i < 4; i++)
        MC_KEY0[i] = 0xFF;
    *MC_JOB = 0xC9;
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
    *MC_SHAPE0 = 0xFF;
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
    hi_score = 0;
    rng_state = 12345;
    __asm__("\tdi\n");
    gaming_mode_init();
#ifdef MONO
    z80_outp(0x80, 0x9E);           /* MC6847 RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);           /* MC6847 CG6, CSS=0 */
#endif
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    __asm__("\tei\n");
    for (;;) {
        title_screen();
        play_game();
        game_over_screen();
    }
    return 0;
}
