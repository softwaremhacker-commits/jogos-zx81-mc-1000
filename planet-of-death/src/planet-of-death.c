/*
 * PLANET OF DEATH MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir da descricao publica de Adventure A: Planet of Death
 * (Artic, Sinclair ZX81): um adventure textual de ficcao
 * cientifica em que voce acorda numa capsula de fuga num planeta
 * hostil, explora, coleta itens, resolve enigmas e tenta escapar
 * na nave de resgate. Mapa (12 locais), textos em portugues,
 * enigmas, ilustracoes e sons sao originais, criados para esta
 * versao; nenhuma ROM foi baixada e nenhum codigo ou texto do
 * original foi copiado. Sequencia 05 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-04:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada, pontuacao espelhada em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada (tick proprio
 *    de 368 Hz). Matriz completa lida direto pelo AY-3-8910,
 *    reg7 reescrito a cada varredura (parser digitado: letras,
 *    espaco, ENTER e DEL).
 *  - Duas variantes do mesmo fonte (grade logica 128x192):
 *    fiel monocromatica (-DMONO): RG6/HGR 256x192, porta
 *    0x80 = 0x9E, texto e ilustracoes de locais em branco sobre
 *    preto, como o adventure de texto do ZX81.
 *    paralela colorida (padrao): CG6 128x192, 4 cores CSS=0,
 *    porta 0x80 = 0x98: fundo azul, texto amarelo e ilustracao
 *    colorida de cada local em blocos. SG6 nao foi usado: com o
 *    A/S global da porta 0x80 nao ha mistura de texto com blocos
 *    e as letras de bloco caberiam so 8 linhas por tela, pouco
 *    para descricao, saidas, itens e o comando digitado; as
 *    ilustracoes em blocos vao em CG6/RG6.
 *  - Parser verbo+substantivo em portugues (PEGAR LANTERNA,
 *    ABRIR PORTA, DECOLAR...), abreviacoes de 4 letras e
 *    direcoes N/S/L/O. Teclado obrigatorio, como no original.
 */

#include <stdint.h>
#include <arch/z80.h>

#if defined(MONO)
#define C_BG     0
#define C_TXT    1
#define C_HI     1
#define C_BAD    1
#define C_PANEL  1
#define C_SKY    0
#define C_GND    1
#define C_ROCK   1
#define C_METAL  1
#define C_DARK   0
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
#define C_PANEL  3
#define C_SKY    2
#define C_GND    0
#define C_ROCK   3
#define C_METAL  1
#define C_DARK   2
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

static void rect(int x, int y, int w, int h, unsigned char c)
{
    /* sem clipping: todas as chamadas ficam dentro da tela */
    int bx0, bx1, j, bx;
    unsigned char pat, m0, m1;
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
#ifdef MONO
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
    ld      (hl), 0
    ldir
#endasm
#else
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
    ld      (hl), 0xAA
    ldir
#endasm
#endif
}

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

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned char font[53][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {0,2,0,2,0},
    {3,6,2,3,6}, {5,2,7,2,5}, {0,2,7,2,0}, {0,0,0,0,2},
    {0,0,0,2,4}, {7,1,3,0,2}, {1,1,2,4,4}, {5,1,2,4,5},
    {1,2,2,2,1}, {4,2,2,2,4}, {4,2,1,2,4}, {1,2,4,2,1},
    {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:$*+.,?/%()><=";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

static void draw_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    const unsigned char *g;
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
                    if (g[r] & (4 >> col))
                        mask |= 3U << (14 - (off + col) * 2);
                if (!mask)
                    continue;
                p = (unsigned char *)(0x8000 + (y + r) * 32 + bx);
                p[0] = (unsigned char)((p[0] & ~(mask >> 8))
                                       | (pat & (mask >> 8)));
                if (mask & 0xFF)
                    p[1] = (unsigned char)((p[1] & ~mask)
                                           | (pat & mask));
            }
        }
        x += 4;
    }
}

static void draw_text_c(int y, const char *s, unsigned char c)
{
    draw_text((128 - (slen(s) * 4 - 1)) / 2, y, s, c);
}

static void draw_num(int x, int y, int value, int digits,
                     unsigned char c)
{
    char buf[7];
    int i;
    if (value < 0)
        value = 0;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c);
}

/* ---------------- entrada: matriz completa pelo AY -------------
 * Linha r pelo latch ~(1<<r) no reg 14; leitura no reg 15, bit c
 * = coluna c (ativo em 0). Colunas (EMU1000): col0 @ABCDEFG,
 * col1 HIJKLMNO, col2 PQRSTUVW, col3 XYZ[\]^_ ([ = ENTER,
 * \ = espaco, ] = DEL), col4 01234567, col5 89:;,-./
 * Joystick 1 na linha 1: I/Q/Y/1/9. */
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
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;             /* tecla nova (ASCII) ou 0 */

static void poll_input(void)
{
    int r, c;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (c = 0; c < 6 && !ev_char; c++)
        for (r = 0; r < 8; r++)
            if ((rows_now[r] & (1 << c))
                && !(rows_prev[r] & (1 << c))) {
                /* colunas 0-3: @ABCDEFG HIJKLMNO PQRSTUVW
                 * XYZ[\]^_ (contiguas); col4: 0-7; col5: 8,9 */
                if (c < 4)
                    ev_char = '@' + c * 8 + r;
                else if (c == 4)
                    ev_char = '0' + r;
                else if (r < 2)
                    ev_char = '8' + r;
                break;
            }
    for (r = 0; r < 8; r++)
        rows_prev[r] = rows_now[r];
}

static void input_reset(void)
{
    int r;
    for (r = 0; r < 8; r++) {
        rows_now[r] = 0;
        rows_prev[r] = 0;
    }
    ev_char = 0;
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

static void sfx_ok(void)
{
    beep(192, 10, 3);
    beep(128, 10, 4);
}
static void sfx_bad(void) { beep(500, 10, 6); }
static void sfx_fanfare(void)
{
    beep(256, 10, 5);
    beep(192, 10, 5);
    beep(128, 10, 5);
    beep(96, 10, 12);
}
static void sfx_doom(void)
{
    beep(128, 10, 6);
    beep(192, 10, 6);
    beep(384, 10, 14);
    ay_noise(12, 8);
    beep(764, 9, 8);
    sound_off();
}

/* ---------------- o mundo (textos originais) ------------------- */
/* direcoes: 0 norte, 1 sul, 2 leste, 3 oeste */
#define NROOMS 12
#define R_POD    0
#define R_PLAIN  1
#define R_CRATER 2
#define R_FOREST 3
#define R_RUINS  4
#define R_NEST   5
#define R_LAKE   6
#define R_CAVE   7
#define R_LAB    8
#define R_TOWER  9
#define R_TOXIC  10
#define R_SHIP   11

struct room {
    const char *name;
    const char *d1;
    const char *d2;
    signed char exit_[4];
};
static const struct room rooms[NROOMS] = {
    { "CAPSULA DE FUGA",
      "ACORDA NA CAPSULA QUE",
      "CAIU NESTE PLANETA.",
      { -1, -1, R_PLAIN, -1 } },
    { "PLANICIE DE CINZAS",
      "CINZA ATE O HORIZONTE.",
      "CEU VIOLETA E FRIO.",
      { R_CRATER, R_SHIP, R_FOREST, R_POD } },
    { "CAMPO DE CRATERAS",
      "CRATERAS FUMEGANTES.",
      "AO NORTE, GAS TOXICO.",
      { R_TOXIC, R_PLAIN, R_RUINS, -1 } },
    { "FLORESTA DE CRISTAL",
      "ARVORES DE CRISTAL CANTAM.",
      "HA FRUTAS.",
      { R_NEST, R_LAKE, -1, R_PLAIN } },
    { "RUINAS ANTIGAS",
      "COLUNAS DE CIVILIZACAO",
      "MORTA. PORTA AO SUL.",
      { R_TOWER, R_LAB, -1, R_CRATER } },
    { "NINHO DA FERA",
      "UMA FERA GUARDA O NINHO.",
      "ELA OLHA PARA VOCE.",
      { -1, R_FOREST, -1, -1 } },
    { "LAGO ACIDO",
      "O LAGO BORBULHA E FERVE.",
      "NAO BEBA DESTA AGUA!",
      { R_FOREST, -1, R_CAVE, -1 } },
    { "CAVERNA ESCURA",
      "ESCURIDAO TOTAL. UMA PEDRA",
      "GRANDE BLOQUEIA O FUNDO.",
      { -1, -1, -1, R_LAKE } },
    { "LABORATORIO",
      "MAQUINAS ALIENIGENAS",
      "PISCAM LUZES FRACAS.",
      { R_RUINS, -1, -1, -1 } },
    { "TORRE DE SINAL",
      "ANTENA PARA AS ESTRELAS.",
      "RADIO QUEBRADO.",
      { -1, R_RUINS, -1, -1 } },
    { "CRATERA TOXICA",
      "GAS VERDE SOBE DA CRATERA.",
      "ALGO BRILHA NO FUNDO.",
      { -1, R_CRATER, -1, -1 } },
    { "NAVE DE RESGATE",
      "NAVE SEM ENERGIA E",
      "SEM COMBUSTIVEL.",
      { R_PLAIN, -1, -1, -1 } }
};

/* itens: local -2 = com voce, -3 = fora de jogo */
#define NITEMS 8
#define IT_LAMP  0
#define IT_BAR   1
#define IT_FRUIT 2
#define IT_KEY   3
#define IT_MASK  4
#define IT_TANK  5
#define IT_CELL  6
#define IT_GEM   7
static const char *item_name[NITEMS] = {
    "LANTERNA", "BARRA", "FRUTA", "CHAVE",
    "MASCARA", "TANQUE", "CELULA", "CRISTAL"
};
static const char *item_desc[NITEMS] = {
    "LANTERNA FORTE.",
    "BARRA DE METAL.",
    "FRUTA DOCE. FERA ADORA.",
    "CHAVE MAGNETICA.",
    "MASCARA ANTI-GAS.",
    "TANQUE CHEIO.",
    "CELULA DE ENERGIA.",
    "CRISTAL RARO."
};
static const signed char item_start[NITEMS] = {
    R_POD, R_CRATER, R_FOREST, R_NEST,
    R_LAKE, R_CAVE, R_LAB, R_TOXIC
};

int game_state;         /* 0 titulo 1 jogando 2 venceu 3 morreu */
int player_room;
int score;
int hi_score;
int moves;
int door_open;
int rock_moved;
int beast_fed;
int cell_in;
int tank_in;
int item_loc[NITEMS];
static int scored_mask;
static char msg1[32];
static char msg2[32];
static char input_buf[24];
static int input_len;

#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)

static void mirror_score(void)
{
    *MC_SCOREA = (unsigned char)(score & 0xFF);
    *MC_SCOREB = (unsigned char)((score >> 8) & 0xFF);
}

static void add_score(int pts, int bit)
{
    if (bit >= 0) {
        if (scored_mask & (1 << bit))
            return;
        scored_mask |= (1 << bit);
    }
    score += pts;
    mirror_score();
}

static void set_msg(const char *a, const char *b)
{
    scopy(msg1, a);
    scopy(msg2, b);
}

static int carrying(int it)
{
    return item_loc[it] == -2;
}

/* item com voce ou largado neste local (evita travar o jogo) */
static int have_or_here(int it, int room)
{
    return item_loc[it] == -2 || item_loc[it] == room;
}

static void new_game(void)
{
    int i;
    player_room = R_POD;
    score = 0;
    moves = 0;
    door_open = 0;
    rock_moved = 0;
    beast_fed = 0;
    cell_in = 0;
    tank_in = 0;
    scored_mask = 0;
    for (i = 0; i < NITEMS; i++)
        item_loc[i] = item_start[i];
    input_len = 0;
    input_buf[0] = 0;
    mirror_score();
    set_msg("SOBREVIVEU A QUEDA!",
            "ACHE COMO ESCAPAR!");
}

/* ---------------- ilustracoes dos locais ----------------------- */

static void spike(int x, int base, int h, unsigned char c)
{
    int i;
    for (i = 0; i < h; i++) {
        int w = (h - i) / 3;
        rect(x - w, base - i, w * 2 + 1, 1, c);
    }
}

/* ilustracoes em tabela: registros de 6 bytes
 * (op, x, y, w, h, cor); op 1=rect 2=moldura 3=espinho
 * (x, base, altura) 4=ponto; 0=fim. Cores: 0 ceu 1 texto
 * 2 destaque 3 perigo 4 solo 5 pedra 6 metal 7 escuro. */
static const unsigned char scene_pal[8] = {
    C_SKY, C_TXT, C_HI, C_BAD, C_GND, C_ROCK, C_METAL, C_DARK
};
#define SC_END 0,0,0,0,0,0
static const unsigned char scene_pod[] = {
    1,34,34,52,28,6, 1,44,24,32,12,6, 1,54,40,14,12,7,
    1,57,43,8,6,2, 3,34,62,20,0,3, 3,88,62,20,0,3,
    1,20,58,18,4,5, SC_END };
static const unsigned char scene_plain[] = {
    3,18,62,30,0,5, 3,46,62,20,0,5, 3,96,62,34,0,5,
    1,62,52,4,10,2, 1,58,48,12,4,2, SC_END };
static const unsigned char scene_crater[] = {
    2,12,50,44,12,7, 2,66,44,52,16,7, 1,30,34,4,12,1,
    1,88,26,4,14,1, 1,26,28,12,6,1, 1,84,20,12,6,1,
    SC_END };
static const unsigned char scene_forest[] = {
    1,16,30,4,32,2, 3,18,34,22,0,2, 4,12,40,0,0,3,
    4,24,46,0,0,3, 4,18,52,0,0,3,
    1,46,30,4,32,2, 3,48,34,22,0,2, 4,42,40,0,0,3,
    4,54,46,0,0,3, 4,48,52,0,0,3,
    1,76,30,4,32,2, 3,78,34,22,0,2, 4,72,40,0,0,3,
    4,84,46,0,0,3, 4,78,52,0,0,3,
    1,106,30,4,32,2, 3,108,34,22,0,2, 4,102,40,0,0,3,
    4,114,46,0,0,3, 4,108,52,0,0,3, SC_END };
static const unsigned char scene_ruins[] = {
    1,14,22,8,40,6, 1,12,18,12,4,6, 1,42,22,8,40,6,
    1,40,18,12,4,6, 1,70,40,8,22,6, 1,68,38,12,4,6,
    1,98,22,8,40,6, 1,96,18,12,4,6, 1,10,12,72,6,6,
    1,92,52,24,10,5, SC_END };
static const unsigned char scene_nest[] = {
    1,34,38,52,20,3, 1,80,28,22,18,3, 4,92,34,0,0,1,
    4,93,34,0,0,1, 1,96,40,8,3,1, 3,44,40,12,0,3,
    3,58,40,14,0,3, 1,40,58,6,6,3, 1,72,58,6,6,3,
    1,14,54,10,8,6, 1,26,56,8,6,6, SC_END };
static const unsigned char scene_lake[] = {
    1,8,48,112,14,3, 1,24,34,4,12,1, 1,84,30,4,14,1,
    3,118,62,26,0,5, SC_END };
static const unsigned char scene_cave[] = {
    1,0,0,128,80,7, 3,10,26,24,0,5, 3,30,26,24,0,5,
    3,50,26,24,0,5, 3,70,26,24,0,5, 3,90,26,24,0,5,
    3,110,26,24,0,5, 1,0,62,128,18,5, 4,30,40,0,0,1,
    4,44,48,0,0,1, SC_END };
static const unsigned char scene_lab[] = {
    1,0,0,128,80,7, 2,4,4,120,72,6, 1,14,34,34,28,6,
    1,84,22,26,40,5, 2,84,22,26,40,6, SC_END };
static const unsigned char scene_tower[] = {
    1,60,10,4,52,6, 3,38,34,16,0,6, 4,62,6,0,0,3,
    4,63,6,0,0,3, 1,88,48,26,14,5, 1,48,52,30,2,6,
    1,51,43,24,2,6, 1,54,34,18,2,6, 1,57,25,12,2,6,
    1,60,16,6,2,6, SC_END };
static const unsigned char scene_toxic[] = {
    2,24,46,80,16,7, 1,40,26,14,18,2, 1,66,18,18,24,2,
    1,88,30,12,14,2, SC_END };
static const unsigned char scene_ship[] = {
    3,64,16,14,0,3, 1,56,16,16,40,6, 1,60,24,8,10,7,
    1,62,27,4,4,2, 3,50,62,24,0,3, 3,78,62,24,0,3,
    1,60,56,8,8,5, SC_END };
static const unsigned char *scene_tab[NROOMS] = {
    scene_pod, scene_plain, scene_crater, scene_forest,
    scene_ruins, scene_nest, scene_lake, scene_cave,
    scene_lab, scene_tower, scene_toxic, scene_ship
};

static void draw_scene(int room)
{
    int i;
    const unsigned char *d = scene_tab[room];
    /* o ceu e a cor de fundo ja limpa por clear_screen */
    if (room != R_CAVE && room != R_LAB) {
        for (i = 0; i < 22; i++)          /* estrelas */
            plot((i * 37 + 11) % 126, (i * 13 + 3) % 34, C_TXT);
        rect(104, 6, 12, 12, C_METAL);    /* lua */
        plot(108, 10, C_SKY);
        plot(112, 14, C_SKY);
    }
    rect(0, 62, 128, 18, C_GND);
    for (i = 0; i < 16; i++)
        plot((i * 29 + 5) % 126, 66 + (i * 7) % 12, C_DARK);
    while (d[0]) {
        unsigned char c = scene_pal[d[5]];
        if (d[0] == 1)
            rect(d[1], d[2], d[3], d[4], c);
        else if (d[0] == 2)
            frame_rect(d[1], d[2], d[3], d[4], c);
        else if (d[0] == 3)
            spike(d[1], d[2], d[3], c);
        else
            plot(d[1], d[2], c);
        d += 6;
    }
    /* elementos que mudam com o jogo */
    if (room == R_LAKE)
        for (i = 0; i < 10; i++)
            plot(14 + i * 11, 52 + (i % 3) * 3, C_TXT);
    if (room == R_CAVE) {
        if (!rock_moved)
            rect(72, 38, 40, 24, C_ROCK);
        else if (item_loc[IT_TANK] == R_CAVE)
            rect(84, 44, 16, 18, C_METAL);
    }
    if (room == R_LAB) {
        for (i = 0; i < 6; i++)
            plot(18 + i * 5, 40 + (i % 2) * 8,
                 i & 1 ? C_BAD : C_HI);
        if (item_loc[IT_CELL] == R_LAB)
            rect(92, 38, 10, 12, C_HI);
    }
    if (room == R_TOXIC && item_loc[IT_GEM] == R_TOXIC)
        spike(62, 58, 12, C_BAD);
    if (room == R_SHIP) {
        if (cell_in)
            plot(56, 44, C_HI);
        if (tank_in)
            plot(70, 44, C_HI);
    }
    frame_rect(0, 0, 128, 80, C_TXT);
}

/* ---------------- tela de jogo --------------------------------- */

static void draw_input_line(void)
{
    rect(0, 166, 128, 9, C_BG);
    draw_text(2, 168, ">", C_HI);
    draw_text(10, 168, input_buf, C_TXT);
    draw_text(10 + input_len * 4, 168, "-", C_HI);
}

static const char *dir_name[4] = {
    "NORTE", "SUL", "LESTE", "OESTE"
};

static void draw_game(void)
{
    int i, n, x;
    clear_screen();
    draw_scene(player_room);
    draw_text(2, 84, rooms[player_room].name, C_HI);
    draw_text(86, 84, "PTS", C_TXT);
    draw_num(102, 84, score, 3, C_TXT);
    draw_text(2, 95, rooms[player_room].d1, C_TXT);
    draw_text(2, 104, rooms[player_room].d2, C_TXT);
    draw_text(2, 115, "SAIDAS:", C_TXT);
    x = 34;
    for (i = 0; i < 4; i++)
        if (rooms[player_room].exit_[i] >= 0) {
            draw_text(x, 115, dir_name[i], C_TXT);
            x += slen(dir_name[i]) * 4 + 4;
        }
    draw_text(2, 124, "AQUI:", C_TXT);
    x = 26;
    n = 0;
    for (i = 0; i < NITEMS; i++) {
        if (item_loc[i] != player_room)
            continue;
        if (i == IT_TANK && !rock_moved)
            continue;
        if (x + slen(item_name[i]) * 4 < 126) {
            draw_text(x, 124, item_name[i], C_TXT);
            x += slen(item_name[i]) * 4 + 4;
        }
        n++;
    }
    if (!n)
        draw_text(x, 124, "NADA", C_TXT);
    draw_text(2, 137, msg1, C_HI);
    draw_text(2, 146, msg2, C_HI);
    draw_text(2, 157, "COMANDO + ENTER:", C_TXT);
    draw_input_line();
    draw_text_c(181, "N S L O - AJUDA - I", C_TXT);
}

/* ---------------- parser verbo + substantivo ------------------- */

/* verbos e substantivos casam pelas 2 primeiras letras
 * (abreviacao classica dos adventures): NO=NORTE, PE=PEGAR... */
#define W2(a, b) ((a) * 256 + (b))
static int word2(const char *w)
{
    return W2(w[0], w[1]);
}

static int find_item(const char *w)
{
    int i, code = word2(w);
    if (!w[0])
        return -1;
    for (i = 0; i < NITEMS; i++)
        if (code == word2(item_name[i]))
            return i;
    return -1;
}

static void go_dir(int dir)
{
    int dest = rooms[player_room].exit_[dir];
    if (dest < 0) {
        set_msg("SEM SAIDA NESTA DIRECAO.", "");
        sfx_bad();
        return;
    }
    if (player_room == R_RUINS && dir == 1 && !door_open) {
        set_msg("PORTA TRANCADA AO SUL.",
                "PRECISA DE CHAVE.");
        sfx_bad();
        return;
    }
    if (dest == R_CAVE && !have_or_here(IT_LAMP, R_CAVE)) {
        set_msg("ESCURO DEMAIS! PRECISA",
                "DE LANTERNA.");
        sfx_bad();
        return;
    }
    if (dest == R_TOXIC && !have_or_here(IT_MASK, R_TOXIC)) {
        set_msg("GAS TOXICO! USE",
                "UMA MASCARA.");
        sfx_bad();
        return;
    }
    if (dest == R_NEST && !beast_fed
        && !have_or_here(IT_FRUIT, R_NEST)) {
        set_msg("A FERA BLOQUEIA O CAMINHO.",
                "ELA TEM FOME...");
        sfx_bad();
        return;
    }
    player_room = dest;
    set_msg("", "");
    beep(255, 8, 2);
}

static void do_examine(const char *noun)
{
    int it = find_item(noun);
    if (it >= 0 && (carrying(it) || item_loc[it] == player_room)) {
        set_msg(item_desc[it], "");
        return;
    }
    if (word2(noun) == W2('P','O')
        && (player_room == R_RUINS || player_room == R_LAB)) {
        set_msg(door_open ? "A PORTA ESTA ABERTA."
                          : "PORTA DE METAL TRANCADA.",
                door_open ? "" : "FECHADURA MAGNETICA.");
        return;
    }
    if (word2(noun) == W2('P','E') && player_room == R_CAVE) {
        set_msg(rock_moved ? "A PEDRA FOI MOVIDA."
                           : "PEDRA PESADA. ALGO ATRAS?",
                rock_moved ? "" : "PRECISA DE ALAVANCA.");
        return;
    }
    if (word2(noun) == W2('N','A') && player_room == R_SHIP) {
        set_msg(cell_in ? "CELULA INSTALADA. OK."
                        : "FALTA A CELULA DE ENERGIA.",
                tank_in ? "TANQUE INSTALADO. OK."
                        : "FALTA O TANQUE CHEIO.");
        return;
    }
    if (word2(noun) == W2('R','A') && player_room == R_TOWER) {
        set_msg("RADIO QUEBRADO. SO RUIDO.",
                "A NAVE E SUA UNICA SAIDA.");
        return;
    }
    if (word2(noun) == W2('L','A') && player_room == R_LAKE) {
        set_msg("ACIDO! BORBULHA E FERVE.",
                "NAO BEBA.");
        return;
    }
    if (word2(noun) == W2('F','E') && player_room == R_NEST) {
        set_msg(beast_fed ? "A FERA DORME FELIZ."
                          : "FERA GRANDE E FAMINHA.",
                beast_fed ? "" : "ADORA FRUTA DOCE.");
        return;
    }
    if (word2(noun) == W2('C','A') && player_room == R_POD) {
        set_msg("CAPSULA DESTRUIDA NA QUEDA.",
                "NAO VOA MAIS. ACHE A NAVE.");
        return;
    }
    set_msg("NADA DE ESPECIAL.", "");
}

static void do_inventory(void)
{
    int i, n;
    scopy(msg1, "CARREGA:");
    msg2[0] = 0;
    n = 0;
    for (i = 0; i < NITEMS; i++) {
        if (!carrying(i))
            continue;
        n++;
        if (slen(msg1) + slen(item_name[i]) < 30) {
            scat(msg1, " ");
            scat(msg1, item_name[i]);
        } else if (slen(msg2)
                   + slen(item_name[i]) < 30) {
            if (msg2[0])
                scat(msg2, " ");
            scat(msg2, item_name[i]);
        }
    }
    if (!n)
        scopy(msg2, "NADA.");
}

static void execute(const char *verb, const char *noun)
{
    int it, vc;
    moves++;
    vc = word2(verb);
    /* direcoes: N/S/L/O, NORTE..., IR NORTE */
    if (vc == W2('I','R') || vc == W2('A','N')) {
        verb = noun;
        noun = "";
        vc = word2(verb);
    }
    if (vc == W2('N','O') || (verb[0] == 'N' && !verb[1])) {
        go_dir(0);
        return;
    }
    if (vc == W2('S','U') || (verb[0] == 'S' && !verb[1])) {
        go_dir(1);
        return;
    }
    if (vc == W2('L','E') || (verb[0] == 'L' && !verb[1])) {
        go_dir(2);
        return;
    }
    if (vc == W2('O','E') || (verb[0] == 'O' && !verb[1])) {
        go_dir(3);
        return;
    }
    if (vc == W2('A','J')) {
        set_msg("PEGAR LARGAR EXAMINAR",
                "ABRIR MOVER DAR DECOLAR");
        return;
    }
    if ((vc == W2('I','N') && verb[2] != 'S')
        || (verb[0] == 'I' && !verb[1])) {
        do_inventory();
        return;
    }
    if (vc == W2('O','L')) {
        set_msg("OLHA AO REDOR.", "");
        return;
    }
    if (vc == W2('E','X') || vc == W2('V','E')) {
        do_examine(noun);
        return;
    }
    if (vc == W2('P','E') || vc == W2('A','P')) {
        it = find_item(noun);
        if (it < 0 || item_loc[it] != player_room) {
            set_msg("NAO VEJO ISSO AQUI.", "");
            sfx_bad();
            return;
        }
        if (it == IT_TANK && !rock_moved) {
            set_msg("O TANQUE ESTA PRESO SOB",
                    "A PEDRA GRANDE.");
            sfx_bad();
            return;
        }
        if (it == IT_KEY && !beast_fed) {
            set_msg("A FERA GUARDA A CHAVE!",
                    "DISTRAIA A FERA PRIMEIRO.");
            sfx_bad();
            return;
        }
        item_loc[it] = -2;
        set_msg("VOCE PEGOU:", item_name[it]);
        if (it == IT_KEY || it == IT_CELL || it == IT_TANK)
            add_score(20, it);
        else
            add_score(5, it);
        sfx_ok();
        return;
    }
    if (vc == W2('L','A') || vc == W2('S','O')) {
        it = find_item(noun);
        if (it < 0 || !carrying(it)) {
            set_msg("VOCE NAO CARREGA ISSO.", "");
            sfx_bad();
            return;
        }
        item_loc[it] = player_room;
        set_msg("VOCE LARGOU:", item_name[it]);
        return;
    }
    if (vc == W2('A','B')) {
        if (word2(noun) == W2('P','O') && player_room == R_RUINS) {
            if (door_open) {
                set_msg("A PORTA JA ESTA ABERTA.", "");
            } else if (carrying(IT_KEY)) {
                door_open = 1;
                add_score(20, 8);
                set_msg("A CHAVE GIRA. A PORTA",
                        "SE ABRE PARA O SUL!");
                sfx_ok();
            } else {
                set_msg("TRANCADA. PRECISA DA",
                        "CHAVE MAGNETICA.");
                sfx_bad();
            }
            return;
        }
        set_msg("NAO DA PARA ABRIR ISSO.", "");
        return;
    }
    if (vc == W2('M','O') || vc == W2('E','M')
        || (vc == W2('U','S') && find_item(noun) == IT_BAR)) {
        if (player_room == R_CAVE && !rock_moved) {
            if (carrying(IT_BAR)) {
                rock_moved = 1;
                add_score(20, 9);
                set_msg("COM A BARRA, A PEDRA ROLA!",
                        "HA UM TANQUE ATRAS DELA.");
                sfx_ok();
            } else {
                set_msg("PEDRA PESADA DEMAIS.",
                        "PRECISA DE UMA ALAVANCA.");
                sfx_bad();
            }
            return;
        }
        set_msg("NADA ACONTECE.", "");
        return;
    }
    if (vc == W2('D','A') || vc == W2('J','O')) {
        if (find_item(noun) == IT_FRUIT && carrying(IT_FRUIT)
            && player_room == R_NEST && !beast_fed) {
            beast_fed = 1;
            item_loc[IT_FRUIT] = -3;
            add_score(20, 10);
            set_msg("A FERA COME A FRUTA E",
                    "ADORMECE. PEGUE A CHAVE!");
            sfx_ok();
            return;
        }
        set_msg("NADA ACONTECE.", "");
        return;
    }
    if (vc == W2('U','S')) {
        it = find_item(noun);
        if (it == IT_KEY && player_room == R_RUINS) {
            execute("ABRIR", "PORTA");
            moves--;
            return;
        }
        if (it == IT_MASK && carrying(IT_MASK)) {
            set_msg("MASCARA NO ROSTO. PODE",
                    "ENTRAR NO GAS TOXICO.");
            return;
        }
        if (it == IT_LAMP && carrying(IT_LAMP)) {
            set_msg("A LANTERNA ILUMINA BEM.",
                    "A CAVERNA FICA ACESSIVEL.");
            return;
        }
        set_msg("NAO SABE COMO USAR ISSO.", "");
        return;
    }
    if (vc == W2('I','N')
        || (vc == W2('C','O') && verb[2] != 'M')) {
        it = find_item(noun);
        if (player_room != R_SHIP) {
            set_msg("INSTALE NA NAVE,", "AO SUL DA PLANICIE.");
            return;
        }
        if (it == IT_CELL && carrying(IT_CELL) && !cell_in) {
            cell_in = 1;
            item_loc[IT_CELL] = -3;
            add_score(30, 11);
            set_msg("CELULA INSTALADA! LUZES",
                    "DA NAVE ACENDEM.");
            sfx_ok();
            return;
        }
        if (it == IT_TANK && carrying(IT_TANK) && !tank_in) {
            tank_in = 1;
            item_loc[IT_TANK] = -3;
            add_score(30, 12);
            set_msg("TANQUE INSTALADO! NAVE",
                    "PRONTA PARA DECOLAR?");
            sfx_ok();
            return;
        }
        set_msg("NAO DA PARA INSTALAR ISSO.", "");
        sfx_bad();
        return;
    }
    if (vc == W2('D','E') || vc == W2('L','I')
        || vc == W2('E','N')) {
        if (player_room != R_SHIP) {
            set_msg("VOCE NAO ESTA NA NAVE.", "");
            return;
        }
        if (cell_in && tank_in) {
            if (carrying(IT_GEM))
                add_score(50, 13);
            add_score(100, -1);
            game_state = 2;
            set_msg("A NAVE DECOLA!", "");
            return;
        }
        set_msg("A NAVE NAO LIGA. FALTA",
                cell_in ? "O TANQUE DE COMBUSTIVEL."
                        : "A CELULA DE ENERGIA.");
        sfx_bad();
        return;
    }
    if (vc == W2('B','E')) {
        if (player_room == R_LAKE) {
            game_state = 3;
            set_msg("ACIDO! VOCE NAO SOBREVIVE.", "");
            return;
        }
        set_msg("NAO HA NADA PARA BEBER.", "");
        return;
    }
    if (vc == W2('C','O')) {
        set_msg("GUARDE A FRUTA. ALGUEM",
                "PODE QUERER MAIS QUE VOCE.");
        return;
    }
    if (vc == W2('E','S')) {
        set_msg("O TEMPO PASSA. O VENTO",
                "CANTA NOS CRISTAIS.");
        return;
    }
    set_msg("NAO ENTENDI. AJUDA?", "");
    sfx_bad();
}

static void execute_input(void)
{
    char verb[16];
    char noun[16];
    int i, j;
    i = 0;
    while (input_buf[i] == ' ')
        i++;
    j = 0;
    while (input_buf[i] && input_buf[i] != ' ' && j < 15)
        verb[j++] = input_buf[i++];
    verb[j] = 0;
    while (input_buf[i] == ' ')
        i++;
    j = 0;
    while (input_buf[i] && input_buf[i] != ' ' && j < 15)
        noun[j++] = input_buf[i++];
    noun[j] = 0;
    input_len = 0;
    input_buf[0] = 0;
    if (verb[0])
        execute(verb, noun);
}

/* ---------------- telas ---------------------------------------- */

static void draw_title(void)
{
    clear_screen();
    draw_scene(R_SHIP);
    draw_text_c(86, "PLANET OF DEATH", C_BAD);
    draw_text_c(99, "ACORDA NUM PLANETA", C_TXT);
    draw_text_c(108, "HOSTIL. EXPLORE, COLETE", C_TXT);
    draw_text_c(117, "E ESCAPE NA NAVE!", C_HI);
    draw_text_c(130, "VERBO + SUBSTANTIVO", C_TXT);
    draw_text_c(139, "EX: PEGAR LANTERNA", C_TXT);
    if (hi_score > 0) {
        draw_text(38, 150, "RECORDE", C_TXT);
        draw_num(70, 150, hi_score, 3, C_TXT);
    }
    draw_text_c(161, "ENTER COMECA", C_HI);
    draw_text_c(174, "DR MARCELO COELHO SILVA", C_TXT);
    draw_text_c(183, "ADVOGADO OAB-ES 28266", C_TXT);
}

static void title_screen(void)
{
    game_state = 0;
    draw_title();
    input_reset();
    for (;;) {
        frame_wait();
        poll_input();
        if (ev_char == '[' || ev_char == 'M' || ev_char == '\\'
            || ev_char == '9') {
            control_joystick_mode = (ev_char == '9');
            sfx_ok();
            input_reset();
            return;
        }
    }
}

static void end_screen(void)
{
    if (score > hi_score)
        hi_score = score;
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    if (game_state == 2) {
        draw_scene(R_SHIP);
        draw_text_c(86, "VOCE ESCAPOU!", C_HI);
        draw_text_c(106, "A NAVE SOBE E O PLANETA", C_TXT);
        draw_text_c(115, "DA MORTE FICA PARA TRAS.", C_TXT);
        if (scored_mask & (1 << 13))
            draw_text_c(124, "E COM O CRISTAL RARO!", C_HI);
    } else {
        draw_text_c(14, "VOCE MORREU", C_BAD);
        draw_text_c(38, msg1, C_TXT);
        draw_text_c(47, "O PLANETA VENCEU DESTA VEZ.", C_TXT);
        spike(64, 110, 34, C_ROCK);
        rect(44, 104, 40, 8, C_ROCK);
    }
    draw_text(30, 130, "PONTOS", C_TXT);
    draw_num(62, 130, score, 3, C_TXT);
    draw_text(30, 141, "COMANDOS", C_TXT);
    draw_num(70, 141, moves, 3, C_TXT);
    draw_text(30, 152, "RECORDE", C_TXT);
    draw_num(66, 152, hi_score, 3, C_TXT);
    draw_text_c(170, "ENTER: JOGAR DE NOVO", C_HI);
    if (game_state == 2)
        sfx_fanfare();
    else
        sfx_doom();
    input_reset();
    for (;;) {
        frame_wait();
        poll_input();
        if (ev_char == '[' || ev_char == 'M' || ev_char == '\\'
            || ev_char == '9') {
            input_reset();
            return;
        }
    }
}

static void play_game(void)
{
    new_game();
    game_state = 1;
    draw_game();
    input_reset();
    while (game_state == 1) {
        frame_wait();
        poll_input();
        if (!ev_char)
            continue;
        if (ev_char == '[') {           /* ENTER */
            execute_input();
            if (game_state == 1)
                draw_game();
        } else if (ev_char == ']') {    /* DEL */
            if (input_len > 0) {
                input_buf[--input_len] = 0;
                draw_input_line();
            }
        } else if (ev_char == '\\') {   /* espaco */
            if (input_len > 0 && input_len < 22
                && input_buf[input_len - 1] != ' ') {
                input_buf[input_len++] = ' ';
                input_buf[input_len] = 0;
                draw_input_line();
            }
        } else if (ev_char >= 'A' && ev_char <= 'Z') {
            if (input_len < 22) {
                input_buf[input_len++] = (char)ev_char;
                input_buf[input_len] = 0;
                draw_input_line();
            }
        }
    }
    end_screen();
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
#define MC_SHAPE0B ((volatile unsigned char *)0x0125)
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
    control_joystick_mode = 0;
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
    }
    return 0;
}
