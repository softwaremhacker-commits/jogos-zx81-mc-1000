/*
 * INCA CURSE MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir da descricao publica de Adventure B: Inca Curse
 * (Artic, Sinclair ZX81): um adventure textual de caca ao
 * tesouro em que voce esta numa clareira da selva sul-americana
 * junto a um templo inca intocado, entra, saqueia os tesouros
 * (cada um com valor em pontos) e volta a clareira vivo para
 * concluir - um so tesouro ja basta, todos dao o recorde; a
 * ganancia e o risco. Mapa (11 locais), textos em portugues,
 * enigmas, ilustracoes e sons sao originais, criados para esta
 * versao; nenhuma ROM foi baixada e nenhum codigo, texto ou
 * arte do original foi copiado. Sequencia 06 do conjunto
 * "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-05:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada, pontuacao espelhada em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada (tick proprio
 *    de 368 Hz). Matriz completa lida direto pelo AY-3-8910,
 *    reg7 reescrito a cada varredura (parser digitado: letras,
 *    espaco, ENTER e DEL).
 *  - Duas variantes do mesmo fonte (grade logica 128x192):
 *    fiel monocromatica (-DMONO): RG6/HGR 256x192, porta
 *    0x80 = 0x9E, texto e ilustracoes em branco sobre preto,
 *    como o adventure de texto do ZX81.
 *    paralela colorida (padrao): CG6 128x192, 4 cores CSS=0,
 *    porta 0x80 = 0x98: fundo verde selva, texto amarelo, ceu
 *    e pedra azuis, perigo vermelho, ouro amarelo. SG6 nao foi
 *    usado: com o A/S global da porta 0x80 nao ha mistura de
 *    texto com blocos e as letras de bloco caberiam so 8 linhas
 *    por tela, pouco para descricao, saidas, itens e o comando
 *    digitado; as ilustracoes em blocos vao em CG6/RG6.
 *  - Parser verbo+substantivo em portugues (PEGAR GALHO,
 *    CORTAR FIO, ACENDER TOCHA...), casando pelas 2 primeiras
 *    letras, direcoes N/S/L/O. Teclado obrigatorio.
 *  - Limite de carga de 6 itens: sair com os 6 tesouros exige
 *    largar as ferramentas - a ganancia tem preco, como no
 *    original.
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
#define C_BG     0
#define C_TXT    1
#define C_HI     1
#define C_BAD    3
#define C_PANEL  3
#define C_SKY    2
#define C_GND    0
#define C_ROCK   2
#define C_METAL  1
#define C_DARK   0
#define BG_BYTE  0x00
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
    ld      (hl), 0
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
#define NROOMS 11
#define R_CLEAR  0
#define R_STEPS  1
#define R_ANTE   2
#define R_FIRE   3
#define R_SERV   4
#define R_SACR   5
#define R_NICHE  6
#define R_POOL   7
#define R_GALL   8
#define R_SAND   9
#define R_CRYPT  10

struct room {
    const char *name;
    const char *d1;
    const char *d2;
    signed char exit_[4];
};
static const struct room rooms[NROOMS] = {
    { "CLAREIRA NA SELVA",
      "TEMPLO AO SUL.", "VOLTE COM TESOURO!",
      { -1, R_STEPS, -1, -1 } },
    { "DEGRAUS DO TEMPLO",
      "PORTA DE PEDRA AO SUL.", "SO PESO, SEM FECHADURA.",
      { R_CLEAR, R_ANTE, -1, -1 } },
    { "ANTECAMARA",
      "POEIRA DE SECULOS.", "PASSAGENS EM 3 LADOS.",
      { R_STEPS, R_SACR, R_FIRE, R_SERV } },
    { "SALA DO FOGO",
      "BRASA VIVA.", "ALGO DOURADO NA BRASA.",
      { -1, -1, -1, R_ANTE } },
    { "SALA DOS SERVOS",
      "BANCOS DE PEDRA.", "PLACA COM DESENHOS.",
      { -1, R_NICHE, R_ANTE, -1 } },
    { "SALA DO SACRIFICIO",
      "ALTAR E IDOLO DE OURO.", "FIOS LIGADOS AO ALTAR!",
      { R_ANTE, R_POOL, -1, -1 } },
    { "NICHO ESTREITO",
      "PEDRA REDONDA.", "MARCA DE ARRASTO.",
      { R_SERV, -1, -1, -1 } },
    { "PISCINA SAGRADA",
      "AGUA VERDE PARADA.", "NAO BEBA DESTA AGUA!",
      { R_SACR, -1, R_GALL, -1 } },
    { "GALERIA",
      "AREIA AO SUL.", "CRIPTA ESCURA A LESTE.",
      { -1, R_SAND, R_CRYPT, R_POOL } },
    { "MASMORRA DE AREIA",
      "AREIA SOBE SEM PARAR!", "SAIA PELA CORDA!",
      { -1, -1, -1, -1 } },
    { "CRIPTA",
      "SARCOFAGO DE PEDRA.", "ALGO BRILHA NA TAMPA.",
      { -1, -1, -1, R_GALL } }
};

/* itens: local -2 = com voce, -3 = fora de jogo.
 * 0-3 ferramentas, 4-9 tesouros (valor em pontos). */
#define NITEMS 10
#define IT_KNIFE 0
#define IT_BRANCH 1
#define IT_TORCH 2
#define IT_ROPE  3
#define IT_MEDAL 4
#define IT_COINS 5
#define IT_IDOL  6
#define IT_VASE  7
#define IT_EMER  8
#define IT_DIADEM 9
static const char *item_name[NITEMS] = {
    "FACA", "GALHO", "TOCHA", "CORDA", "MEDALHAO",
    "MOEDAS", "IDOLO", "VASO", "ESMERALDA", "DIADEMA"
};
static const char *item_desc[NITEMS] = {
    "FACA AFIADA.", "GALHO-ALAVANCA.",
    "TOCHA DE RESINA.", "CORDA LONGA.",
    "OURO. 200 PTS.", "OURO. 150 PTS.",
    "OURO. 500 PTS.", "OURO. 250 PTS.",
    "VERDE. 400 PTS.", "OURO. 600 PTS."
};
static const signed char item_start[NITEMS] = {
    R_STEPS, R_CLEAR, R_ANTE, R_SERV, R_FIRE,
    R_NICHE, R_SACR, R_POOL, R_SAND, R_CRYPT
};
static const int item_val[NITEMS] = {
    0, 0, 0, 0, 200, 150, 500, 250, 400, 600
};

int game_state;         /* 0 titulo 1 jogando 2 venceu 3 morreu */
int player_room;
int score;
int hi_score;
int moves;
int door_open;
int leaves_cut;
int fio_cut;
int torch_lit;
int rock_moved;
int entered;
int sand_turns;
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

static int carry_count(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < NITEMS; i++)
        if (carrying(i))
            n++;
    return n;
}

static int treasures_carried(void)
{
    int i, n;
    n = 0;
    for (i = 4; i < NITEMS; i++)
        if (carrying(i))
            n++;
    return n;
}

static void new_game(void)
{
    int i;
    player_room = R_CLEAR;
    score = 0;
    moves = 0;
    door_open = 0;
    leaves_cut = 0;
    fio_cut = 0;
    torch_lit = 0;
    rock_moved = 0;
    entered = 0;
    sand_turns = 0;
    scored_mask = 0;
    for (i = 0; i < NITEMS; i++)
        item_loc[i] = item_start[i];
    input_len = 0;
    input_buf[0] = 0;
    mirror_score();
    set_msg("SAQUEIE O TEMPLO E", "VOLTE VIVO A CLAREIRA!");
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
 * 2 destaque 3 perigo 4 solo 5 pedra 6 metal/ouro 7 escuro. */
static const unsigned char scene_pal[8] = {
    C_SKY, C_TXT, C_HI, C_BAD, C_GND, C_ROCK, C_METAL, C_DARK
};
#define SC_END 0,0,0,0,0,0
static const unsigned char scene_clear[] = {
    1,44,52,40,10,6, 1,50,42,28,10,6, 1,56,32,16,10,6,
    1,60,44,8,18,7, 1,0,14,26,22,4, 1,11,36,4,26,3,
    1,102,14,26,22,4, 1,113,36,4,26,3, SC_END };
static const unsigned char scene_steps[] = {
    1,34,50,60,12,6, 1,42,38,44,12,6, 1,50,26,28,12,6,
    1,58,38,12,24,7, 1,16,30,6,32,6, 1,106,30,6,32,6,
    SC_END };
static const unsigned char scene_ante[] = {
    1,12,14,8,48,5, 1,108,14,8,48,5, 1,8,10,112,5,5,
    1,56,34,16,28,7, 1,62,24,4,8,3, SC_END };
static const unsigned char scene_fire[] = {
    2,34,48,60,14,5, 3,48,52,22,0,3, 3,64,54,28,0,3,
    3,80,52,22,0,3, 3,64,50,16,0,6, SC_END };
static const unsigned char scene_serv[] = {
    1,10,46,34,6,5, 1,84,46,34,6,5, 1,48,16,32,22,6,
    4,56,24,0,0,7, 4,68,24,0,0,7, SC_END };
static const unsigned char scene_sacr[] = {
    1,40,46,48,16,5, 1,34,42,60,5,5, 1,14,18,7,44,5,
    1,107,18,7,44,5, SC_END };
static const unsigned char scene_niche[] = {
    1,0,0,20,62,5, 1,108,0,20,62,5, 1,20,0,88,10,5,
    SC_END };
static const unsigned char scene_pool[] = {
    1,8,46,112,16,0, 1,14,24,7,22,6, 1,107,24,7,22,6,
    1,10,18,108,6,6, SC_END };
static const unsigned char scene_gall[] = {
    2,6,6,116,56,5, 2,24,16,80,40,5, 2,42,26,44,28,7,
    1,96,12,24,14,6, SC_END };
static const unsigned char scene_sand[] = {
    1,0,0,18,80,5, 1,110,0,18,80,5, 1,18,0,92,12,5,
    3,40,62,18,0,6, SC_END };
static const unsigned char scene_crypt[] = {
    1,30,40,68,22,5, 1,26,34,76,7,5, 4,20,20,0,0,3,
    4,108,20,0,0,3, SC_END };
static const unsigned char *scene_tab[NROOMS] = {
    scene_clear, scene_steps, scene_ante, scene_fire,
    scene_serv, scene_sacr, scene_niche, scene_pool,
    scene_gall, scene_sand, scene_crypt
};

static void draw_scene(int room)
{
    int i;
    const unsigned char *d = scene_tab[room];
    if (room == R_CLEAR || room == R_STEPS || room == R_POOL) {
        rect(0, 0, 128, 62, C_SKY);       /* exterior: ceu */
        rect(58, 4, 12, 12, C_METAL);     /* sol */
        rect(0, 62, 128, 18, C_GND);
    } else {
        rect(0, 0, 128, 62, C_DARK);      /* interior */
        rect(0, 62, 128, 18,
             room == R_SAND ? C_METAL : C_ROCK);
    }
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
    if (room == R_STEPS && door_open)
        rect(58, 38, 12, 24, C_METAL);
    if (room == R_FIRE && item_loc[IT_MEDAL] == R_FIRE)
        rect(60, 44, 8, 8, C_METAL);
    if (room == R_SACR) {
        if (!fio_cut)
            rect(30, 30, 68, 1, C_TXT);   /* fio da armadilha */
        if (item_loc[IT_IDOL] == R_SACR) {
            rect(58, 26, 12, 16, C_METAL);
            plot(61, 30, C_BAD);
            plot(66, 30, C_BAD);
        }
    }
    if (room == R_NICHE) {
        if (!rock_moved)
            rect(74, 36, 34, 26, C_ROCK); /* pedra redonda */
        else if (item_loc[IT_COINS] == R_NICHE)
            for (i = 0; i < 8; i++)
                plot(78 + (i % 4) * 6, 52 + (i / 4) * 5,
                     C_METAL);
    }
    if (room == R_POOL && item_loc[IT_VASE] == R_POOL)
        rect(60, 50, 9, 10, C_METAL);
    if (room == R_SAND && item_loc[IT_EMER] == R_SAND)
        spike(64, 62, 14, C_GND);
    if (room == R_CRYPT && item_loc[IT_DIADEM] == R_CRYPT) {
        rect(56, 26, 16, 7, C_METAL);
        plot(60, 29, C_BAD);
        plot(64, 29, C_BAD);
        plot(68, 29, C_BAD);
    }
    frame_rect(0, 0, 128, 80, C_TXT);
}

/* ---------------- tela de jogo --------------------------------- */

static void draw_input_line(void)
{
    rect(0, 166, 128, 9, C_BG);
    draw_text(2, 168, ">", C_BAD);
    draw_text(10, 168, input_buf, C_TXT);
    draw_text(10 + input_len * 4, 168, "-", C_BAD);
}

static const char *dir_name[4] = {
    "NORTE", "SUL", "LESTE", "OESTE"
};

static void draw_game(void)
{
    int i, n, x;
    clear_screen();
    draw_scene(player_room);
    draw_text(2, 84, rooms[player_room].name, C_BAD);
    draw_text(82, 84, "PTS", C_TXT);
    draw_num(98, 84, score, 4, C_TXT);
    draw_text(2, 95, rooms[player_room].d1, C_TXT);
    draw_text(2, 104, rooms[player_room].d2, C_TXT);
    draw_text(2, 115, "SAIDAS:", C_TXT);
    x = 34;
    n = 0;
    for (i = 0; i < 4; i++)
        if (rooms[player_room].exit_[i] >= 0) {
            draw_text(x, 115, dir_name[i], C_TXT);
            x += slen(dir_name[i]) * 4 + 4;
            n++;
        }
    if (!n)
        draw_text(x, 115, "NENHUMA", C_BAD);
    draw_text(2, 124, "AQUI:", C_TXT);
    x = 26;
    n = 0;
    for (i = 0; i < NITEMS; i++) {
        if (item_loc[i] != player_room)
            continue;
        if (i == IT_COINS && !rock_moved)
            continue;
        if (x + slen(item_name[i]) * 4 < 126) {
            draw_text(x, 124, item_name[i], C_TXT);
            x += slen(item_name[i]) * 4 + 4;
        }
        n++;
    }
    if (!n)
        draw_text(x, 124, "NADA", C_TXT);
    draw_text(2, 137, msg1, C_TXT);
    draw_text(2, 146, msg2, C_TXT);
    draw_text(2, 157, "COMANDO:", C_TXT);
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
    int i, code;
    if (!w[0])
        return -1;
    code = word2(w);
    for (i = 0; i < NITEMS; i++)
        if (code == word2(item_name[i]))
            return i;
    return -1;
}

static void go_dir(int dir)
{
    int dest = rooms[player_room].exit_[dir];
    if (dest < 0) {
        if (player_room == R_SAND)
            set_msg("SEM SAIDA! USE A CORDA.", "");
        else
            set_msg("SEM SAIDA NESTA DIRECAO.", "");
        sfx_bad();
        return;
    }
    if (player_room == R_STEPS && dir == 1 && !door_open) {
        set_msg("PORTA FECHADA E PESADA.", "PRECISA ALAVANCA.");
        sfx_bad();
        return;
    }
    if (dest == R_CRYPT && (!torch_lit
        || (item_loc[IT_TORCH] != -2
            && item_loc[IT_TORCH] != R_CRYPT))) {
        set_msg("ESCURO! PRECISA DA TOCHA",
                "ACESA COM VOCE.");
        sfx_bad();
        return;
    }
    player_room = dest;
    if (dest == R_ANTE)
        entered = 1;
    if (dest == R_SAND) {
        sand_turns = 9;
        set_msg("CAIU NA AREIA! ELA SOBE.", "SAIA RAPIDO!");
        sfx_bad();
        return;
    }
    if (dest == R_CLEAR && entered
        && treasures_carried() > 0) {
        add_score(100, -1);
        game_state = 2;
        set_msg("VOCE ESCAPOU COM TESOURO!", "");
        return;
    }
    set_msg("", "");
    beep(255, 8, 2);
}

static void do_examine(const char *noun)
{
    int it = find_item(noun);
    int nc = word2(noun);
    if (it >= 0 && (carrying(it) || item_loc[it] == player_room)) {
        set_msg(item_desc[it], "");
        return;
    }
    if (nc == W2('P','O') && player_room == R_STEPS) {
        set_msg(door_open ? "A PORTA ESTA ABERTA."
                          : "PORTA MACICA.",
                door_open ? "" : "GALHO = ALAVANCA.");
        return;
    }
    if (nc == W2('A','L') && player_room == R_SACR) {
        set_msg(fio_cut ? "FIO CORTADO. SEGURO."
                        : "FIO LIGA IDOLO A DARDOS!",
                fio_cut ? "" : "CORTE COM A FACA.");
        return;
    }
    if (nc == W2('P','L') && player_room == R_SERV) {
        set_msg("DESENHOS: FOGO, AREIA,", "CORDA, CRIPTA ESCURA.");
        return;
    }
    if (nc == W2('P','L') && player_room == R_GALL) {
        set_msg("QUEM DESCE A AREIA", "SO SOBE PELA CORDA.");
        return;
    }
    if (nc == W2('P','E') && player_room == R_NICHE) {
        set_msg(rock_moved ? "A PEDRA FOI MOVIDA."
                           : "PEDRA REDONDA, MOVIVEL.",
                rock_moved ? "" : "USE UM GALHO.");
        return;
    }
    if (nc == W2('F','O') && player_room == R_FIRE) {
        set_msg("ACENDE TOCHA, QUEIMA", "MAO DESPROTEGIDA.");
        return;
    }
    if (nc == W2('P','I') && player_room == R_POOL) {
        set_msg("OURO NO FUNDO.", "MERGULHE: PEGAR VASO.");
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

static void open_door(void)
{
    if (door_open) {
        set_msg("A PORTA JA ESTA ABERTA.", "");
    } else if (carrying(IT_BRANCH)) {
        door_open = 1;
        add_score(10, 1);
        set_msg("O GALHO FORCA A PEDRA!", "PORTA ABERTA AO SUL.");
        sfx_ok();
    } else {
        set_msg("PESADA PARA AS MAOS.", "PRECISA ALAVANCA.");
        sfx_bad();
    }
}

static void execute(const char *verb, const char *noun)
{
    int it, vc, nc;
    moves++;
    if (player_room == R_SAND) {
        sand_turns--;
        if (sand_turns <= 0) {
            game_state = 3;
            set_msg("A AREIA COBRIU VOCE!", "");
            return;
        }
    }
    vc = word2(verb);
    nc = word2(noun);
    if (vc == W2('I','R') || vc == W2('A','N')) {
        verb = noun;
        noun = "";
        vc = word2(verb);
        nc = 0;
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
        set_msg("PEGAR LARGAR CORTAR ABRIR",
                "MOVER ACENDER USAR EXAMINAR");
        return;
    }
    if (vc == W2('I','N')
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
        if (carry_count() >= 6) {
            set_msg("MAOS CHEIAS! MAXIMO 6.", "LARGUE ALGO.");
            sfx_bad();
            return;
        }
        if (it == IT_BRANCH && !leaves_cut) {
            set_msg("PESADO DE FOLHAS.", "CORTE COM A FACA.");
            sfx_bad();
            return;
        }
        if (it == IT_COINS && !rock_moved) {
            set_msg("MOEDAS SOB A PEDRA.", "");
            sfx_bad();
            return;
        }
        if (it == IT_MEDAL && player_room == R_FIRE
            && !carrying(IT_BRANCH)) {
            set_msg("QUENTE! PUXE COM", "O GALHO.");
            sfx_bad();
            return;
        }
        if (it == IT_IDOL && !fio_cut) {
            game_state = 3;
            set_msg("DARDOS! O FIO DISPAROU", "A ARMADILHA.");
            return;
        }
        item_loc[it] = -2;
        if (it >= 4)
            add_score(item_val[it], -1);
        if (it == IT_VASE && torch_lit && carrying(IT_TORCH)) {
            torch_lit = 0;
            set_msg("PEGUEI O VASO MERGULHANDO!", "A TOCHA APAGOU.");
        } else if (it == IT_VASE) {
            set_msg("PEGUEI O VASO MERGULHANDO!", "");
        } else {
            set_msg("VOCE PEGOU:", item_name[it]);
        }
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
        if (it >= 4)
            add_score(-item_val[it], -1);
        set_msg("VOCE LARGOU:", item_name[it]);
        return;
    }
    if (vc == W2('C','O')) {
        if (!carrying(IT_KNIFE)) {
            set_msg("PRECISA DA FACA NA MAO.", "");
            sfx_bad();
            return;
        }
        if (nc == W2('F','O') && player_room == R_CLEAR
            && !leaves_cut) {
            leaves_cut = 1;
            add_score(10, 0);
            set_msg("FOLHAS CORTADAS!", "GALHO LEVE AGORA.");
            sfx_ok();
            return;
        }
        if (nc == W2('F','I') && player_room == R_SACR
            && !fio_cut) {
            fio_cut = 1;
            add_score(10, 3);
            set_msg("FIO CORTADO!", "PEGUE O IDOLO.");
            sfx_ok();
            return;
        }
        set_msg("NAO DA PARA CORTAR ISSO.", "");
        return;
    }
    if (vc == W2('A','B')) {
        if (nc == W2('P','O') && player_room == R_STEPS) {
            open_door();
            return;
        }
        set_msg("NAO DA PARA ABRIR ISSO.", "");
        return;
    }
    if (vc == W2('M','O') || vc == W2('E','M')) {
        if (player_room == R_NICHE && !rock_moved) {
            if (carrying(IT_BRANCH)) {
                rock_moved = 1;
                add_score(10, 4);
                set_msg("A PEDRA ROLOU!", "MOEDAS ATRAS DELA.");
                sfx_ok();
            } else {
                set_msg("PESADA DEMAIS.", "PRECISA ALAVANCA.");
                sfx_bad();
            }
            return;
        }
        if (player_room == R_STEPS) {
            open_door();
            return;
        }
        set_msg("NADA ACONTECE.", "");
        return;
    }
    if (vc == W2('A','C')
        || (vc == W2('U','S') && find_item(noun) == IT_TORCH)) {
        if (player_room != R_FIRE) {
            set_msg("ACENDA NA SALA DO FOGO.", "");
            return;
        }
        if (!carrying(IT_TORCH)) {
            set_msg("SEM TOCHA NA MAO.", "");
            sfx_bad();
            return;
        }
        if (torch_lit) {
            set_msg("A TOCHA JA ESTA ACESA.", "");
            return;
        }
        torch_lit = 1;
        add_score(10, 2);
        set_msg("TOCHA ACESA!", "CRIPTA ACESSIVEL.");
        sfx_ok();
        return;
    }
    if (vc == W2('U','S') || vc == W2('T','R')) {
        it = find_item(noun);
        if (player_room == R_SAND
            && (it == IT_ROPE || vc == W2('T','R'))) {
            if (carrying(IT_ROPE)) {
                player_room = R_GALL;
                sand_turns = 0;
                set_msg("ESCALOU PELA CORDA!", "");
                sfx_ok();
            } else {
                set_msg("SEM CORDA NAO SOBE!", "");
                sfx_bad();
            }
            return;
        }
        if (it == IT_BRANCH && player_room == R_STEPS) {
            open_door();
            return;
        }
        if (it == IT_BRANCH && player_room == R_NICHE) {
            execute("MOVER", "PEDRA");
            moves--;
            return;
        }
        set_msg("NAO SABE COMO USAR ISSO.", "");
        return;
    }
    if (vc == W2('B','E')) {
        if (player_room == R_POOL) {
            game_state = 3;
            set_msg("VENENO NA AGUA SAGRADA!", "");
            return;
        }
        set_msg("NAO HA NADA PARA BEBER.", "");
        return;
    }
    if (vc == W2('E','S')) {
        set_msg("O TEMPO PASSA.", "");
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
    draw_scene(R_CLEAR);
    draw_text_c(86, "INCA CURSE", C_BAD);
    draw_text_c(99, "TEMPLO INCA NA SELVA.", C_TXT);
    draw_text_c(108, "SAQUEIE O TESOURO E", C_TXT);
    draw_text_c(117, "VOLTE A CLAREIRA VIVO!", C_TXT);
    draw_text_c(130, "VERBO + SUBSTANTIVO", C_TXT);
    draw_text_c(139, "EX: PEGAR GALHO", C_TXT);
    if (hi_score > 0) {
        draw_text(34, 150, "RECORDE", C_TXT);
        draw_num(66, 150, hi_score, 4, C_TXT);
    }
    draw_text_c(161, "ENTER COMECA", C_BAD);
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
        draw_scene(R_CLEAR);
        draw_text_c(86, "VOCE ESCAPOU!", C_BAD);
        draw_text_c(106, "TESOURO NA CLAREIRA.", C_TXT);
        draw_text_c(115, "A MALDICAO FICOU NO TEMPLO.", C_TXT);
        if (treasures_carried() >= 6)
            draw_text_c(124, "TODOS OS 6 TESOUROS!", C_BAD);
    } else {
        draw_text_c(14, "VOCE MORREU", C_BAD);
        draw_text_c(38, msg1, C_TXT);
        draw_text_c(47, "A MALDICAO INCA VENCEU.", C_TXT);
        spike(64, 110, 34, C_ROCK);
        rect(44, 104, 40, 8, C_ROCK);
    }
    draw_text(30, 130, "PONTOS", C_TXT);
    draw_num(62, 130, score, 4, C_TXT);
    draw_text(30, 141, "COMANDOS", C_TXT);
    draw_num(70, 141, moves, 3, C_TXT);
    draw_text(30, 152, "RECORDE", C_TXT);
    draw_num(66, 152, hi_score, 4, C_TXT);
    draw_text_c(170, "ENTER: JOGAR DE NOVO", C_BAD);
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
