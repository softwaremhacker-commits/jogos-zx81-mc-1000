/*
 * DICTATOR MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do Dictator (Don Priestley,
 * Sinclair ZX81): apos um golpe, voce governa o pais ficticio de
 * Costa Verde mes a mes. Cada mes traz receita e despesa do
 * tesouro e uma decisao de governo (seca, greve, generais,
 * guerrilha, policia secreta, fazendeiros...), com efeitos sobre
 * a popularidade do exercito, do povo, dos fazendeiros e da
 * policia secreta e sobre a forca da guerrilha. Entre um mes e
 * outro da para desviar dinheiro do tesouro para uma conta na
 * Suica - e fugir com ele. Se algum grupo zerar a paciencia (ou
 * a guerrilha tomar o pais, ou o tesouro quebrar), voce e deposto.
 * Sobreviver 60 meses aposenta o ditador. Todos os textos, o pais,
 * os desenhos e os sons sao originais, escritos para esta versao;
 * nenhuma ROM foi baixada e nenhum codigo, texto ou arte do
 * original foi copiado. Sequencia 04 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-03:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada, pontuacao espelhada em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada (tick proprio
 *    de 368 Hz). Matriz lida direto pelo AY-3-8910, reg7 reescrito
 *    a cada varredura.
 *  - Duas variantes do mesmo fonte (grade logica 128x192):
 *    fiel monocromatica (-DMONO): RG6/HGR 256x192, porta
 *    0x80 = 0x9E (CSS=1 branco/preto), como o texto do ZX81:
 *    relatorios, barras de popularidade e retrato em branco
 *    sobre preto.
 *    paralela colorida (padrao): CG6 128x192, 4 cores CSS=0,
 *    porta 0x80 = 0x98: fundo azul, texto amarelo, barras
 *    verdes (vermelhas em perigo), retrato do ditador em cores
 *    e icones coloridos por grupo. SG6 nao foi usado: com o A/S
 *    global da porta 0x80 nao ha mistura de texto com blocos e
 *    as letras de bloco caberiam so 8 linhas por tela, pouco
 *    para relatorios e decisoes; as barras em blocos vao em CG6.
 *  - Quem comeca escolhe o controle: M/espaco = teclado (Q/A ou
 *    O/P movem o cursor, M/espaco confirma), fogo = joystick 1
 *    (cima/baixo movem, fogo confirma). Nao misturar no meio do
 *    jogo: o Q e o "baixo" do joystick 1.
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

/* numero com sinal explicito, ex.: +08 / -12 */
static void draw_signed(int x, int y, int value, unsigned char c)
{
    draw_text(x, y, value < 0 ? "-" : "+", c, 1);
    draw_num(x + 4, y, value < 0 ? -value : value, 2, c);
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
/* grupos: 0 exercito, 1 povo, 2 fazendeiros, 3 policia secreta,
 * 4 guerrilha (forca, nao popularidade: alto e ruim) */
#define G_ARMY   0
#define G_PEOPLE 1
#define G_FARM   2
#define G_POLICE 3
#define G_GUER   4
#define NGROUPS  5

int month_no;
int treasury;              /* milhoes, pode ficar negativo */
int suisse;                /* milhoes desviados */
int pop[NGROUPS];          /* 0..100 */
int score;
int hi_score;
int game_state;            /* 0 titulo 1 relatorio 2 decisao
                              3 resultado 4 menu desvio 5 fim */
int decisions_made;
int steals_made;
int ending_code;           /* 0 nenhum; ver end_game */
int current_decision;
int last_income;
int last_expense;
int oil_income;
static int rng_state;
static unsigned char deck[18];
static int deck_pos;

static const char *group_name[NGROUPS] = {
    "EXERCITO", "POVO", "FAZENDEIROS", "POL.SECRETA", "GUERRILHA"
};

static int rnd(int n)
{
    rng_state = rng_state * 1103515245 + 12345;
    return (int)(((unsigned int)rng_state >> 16) % (unsigned int)n);
}

static int clamp_pop(int v)
{
    if (v < 0) return 0;
    if (v > 100) return 100;
    return v;
}

#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)

static void mirror_score(void)
{
    *MC_SCOREA = (unsigned char)(score & 0xFF);
    *MC_SCOREB = (unsigned char)((score >> 8) & 0xFF);
}

/* ---------------- decisoes mensais (textos originais) ---------- */
/* custo em milhoes do tesouro (negativo = entra dinheiro);
 * d[] = efeito em exercito/povo/fazendeiros/policia/guerrilha */

struct option {
    const char *label;
    signed char cost;
    signed char d[NGROUPS];
};
struct decision {
    const char *t1;
    const char *t2;
    unsigned char nopt;
    struct option o[3];
};

#define NDEC 18
static const struct decision decisions[NDEC] = {
    { "A SECA ATINGE O INTERIOR.", "FAZENDEIROS PEDEM AJUDA.", 3, {
        { "SUBSIDIAR AS LAVOURAS", 8, { -2, 4, 12, 0, 0 } },
        { "IGNORAR O PROBLEMA", 0, { 0, -6, -12, 0, 4 } },
        { "REQUISITAR ALIMENTOS", 2, { 6, -4, -8, 0, 0 } } } },
    { "GENERAIS PEDEM AUMENTO", "DE SOLDO PARA A TROPA.", 3, {
        { "AUMENTAR OS SOLDOS", 10, { 12, -3, 0, 0, 0 } },
        { "PROMETER UM ESTUDO", 0, { -6, 0, 0, 0, 0 } },
        { "DEMITIR OS GENERAIS", 0, { -14, 4, 0, 6, 0 } } } },
    { "GREVE GERAL NA CAPITAL.", "OPERARIOS NA RUA.", 3, {
        { "ATENDER AS PAUTAS", 7, { 0, 12, -3, 0, -2 } },
        { "PROIBIR AS GREVES", 0, { 0, -10, 0, 5, 5 } },
        { "NEGOCIAR A METADE", 4, { 0, 5, 0, 0, 0 } } } },
    { "COLHEITA DE CAFE RECORDE.", "EXPORTADORES FATURAM.", 3, {
        { "TAXAR A EXPORTACAO", -12, { 0, 2, -6, 0, 0 } },
        { "DIVIDIR COM PRODUTORES", 0, { 0, 3, 10, 0, 0 } },
        { "ESTATIZAR FAZENDAS", 5, { 0, 6, -14, 0, 3 } } } },
    { "JORNAL CRITICA O REGIME", "TODOS OS DIAS.", 3, {
        { "CENSURAR O JORNAL", 0, { 0, -8, 0, 6, 0 } },
        { "IGNORAR AS CRITICAS", 0, { 0, 5, 0, -5, 0 } },
        { "COMPRAR O JORNAL", 9, { 0, -2, 0, 4, 0 } } } },
    { "GUERRILHA ATACA UM", "QUARTEL NA FRONTEIRA.", 3, {
        { "OFENSIVA TOTAL", 12, { 4, -4, 0, 0, -14 } },
        { "NEGOCIAR ANISTIA", 3, { -8, 6, 0, -6, -8 } },
        { "IGNORAR O ATAQUE", 0, { -6, 0, 0, 0, 10 } } } },
    { "BANCO ESTRANGEIRO OFERECE", "EMPRESTIMO GENEROSO.", 2, {
        { "ACEITAR O EMPRESTIMO", -25, { 2, -3, 0, 0, 0 } },
        { "RECUSAR COM ORGULHO", 0, { 0, 4, 2, 0, 0 } },
        { "", 0, { 0, 0, 0, 0, 0 } } } },
    { "ESTUDANTES PROTESTAM NA", "UNIVERSIDADE.", 3, {
        { "REPRIMIR O PROTESTO", 2, { 0, -9, 0, 7, 4 } },
        { "OUVIR OS ESTUDANTES", 3, { 0, 8, 0, -4, 0 } },
        { "FECHAR A UNIVERSIDADE", 0, { 0, -12, 0, 4, 0 } } } },
    { "PETROLEO DESCOBERTO", "NA COSTA DO PAIS.", 3, {
        { "VENDER A CONCESSAO", -20, { 0, -2, -4, 0, 0 } },
        { "EXPLORACAO ESTATAL", 15, { 3, 8, 0, 0, 0 } },
        { "PROTEGER A COSTA", 0, { 0, 3, 6, 0, 0 } } } },
    { "POLICIA SECRETA PEDE", "MAIS PODERES.", 3, {
        { "AMPLIAR OS PODERES", 6, { 0, -7, 0, 12, -5 } },
        { "MANTER OS LIMITES", 0, { 0, 4, 0, -6, 0 } },
        { "DISSOLVER A POLICIA", 0, { 0, 10, 0, -20, 8 } } } },
    { "ANIVERSARIO DO GOLPE", "SE APROXIMA.", 3, {
        { "FESTA GIGANTE", 10, { 4, 8, 0, 0, 0 } },
        { "DESFILE MILITAR", 6, { 8, -2, 0, 0, 0 } },
        { "SEM COMEMORACAO", 0, { -3, -4, 0, 0, 0 } } } },
    { "FEBRE SE ESPALHA", "PELO PORTO.", 3, {
        { "CAMPANHA DE SAUDE", 9, { 0, 10, 3, 0, 0 } },
        { "FECHAR O PORTO", 6, { 0, 2, -8, 0, 0 } },
        { "ESCONDER O CASO", 0, { 0, -12, 0, 3, 0 } } } },
    { "FAZENDEIROS AMEACAM", "NAO PLANTAR ESTE ANO.", 3, {
        { "CREDITO RURAL BARATO", 8, { 0, 0, 12, 0, 0 } },
        { "PRECO MINIMO GARANTIDO", 6, { 0, 3, 8, 0, 0 } },
        { "AMEACAR COM EXERCITO", 0, { -4, -3, -10, 0, 0 } } } },
    { "BANQUEIROS TIRAM O", "DINHEIRO DO PAIS.", 3, {
        { "CONTROLAR O CAMBIO", 4, { 0, 2, -4, 3, 0 } },
        { "LIBERAR TUDO", 10, { 0, -4, 0, 0, 0 } },
        { "PRENDER BANQUEIROS", 0, { 0, 7, -6, 5, 0 } } } },
    { "A IGREJA PEDE ELEICOES", "LIVRES E DIRETAS.", 3, {
        { "PROMETER ELEICOES", 0, { -6, 9, 0, -5, 0 } },
        { "PRENDER O BISPO", 0, { 0, -11, 0, 6, 5 } },
        { "DOAR PARA A IGREJA", 7, { 0, 6, 0, 0, 0 } } } },
    { "TERREMOTO DESTRUIU UMA", "CIDADE DO INTERIOR.", 3, {
        { "RECONSTRUIR A CIDADE", 14, { 0, 11, 4, 0, 0 } },
        { "AJUDA MINIMA", 5, { 0, 2, 0, 0, 0 } },
        { "CULPAR A GUERRILHA", 0, { 0, -8, 0, 4, 4 } } } },
    { "CONTRABANDO CRESCE", "NA FRONTEIRA NORTE.", 3, {
        { "REFORCAR A FRONTEIRA", 7, { 5, 0, 0, 4, -6 } },
        { "COBRAR PROPINA", -8, { 0, -3, 0, -6, 0 } },
        { "IGNORAR A FRONTEIRA", 0, { 0, 0, -4, 0, 7 } } } },
    { "O VICE CONSPIRA COM", "CORONEIS AMBICIOSOS.", 3, {
        { "AFASTAR O VICE", 0, { -7, 0, 0, 6, 0 } },
        { "PROMOVER O VICE", 4, { 7, -2, 0, 0, 0 } },
        { "VIGIAR EM SEGREDO", 5, { -2, 0, 0, 5, 0 } } } }
};

/* ---------------- icones dos grupos e retrato ------------------ */
/* desenhos originais 7x7: estrela, pessoa, trigo, olho, bandeira */
static const unsigned char group_icon[NGROUPS][7] = {
    { 0x08, 0x08, 0x3E, 0x1C, 0x1C, 0x36, 0x22 },
    { 0x1C, 0x1C, 0x08, 0x3E, 0x08, 0x14, 0x22 },
    { 0x22, 0x14, 0x08, 0x14, 0x22, 0x08, 0x08 },
    { 0x1C, 0x22, 0x41, 0x49, 0x41, 0x22, 0x1C },
    { 0x40, 0x7C, 0x7C, 0x70, 0x40, 0x40, 0x40 }
};
static const unsigned char group_icon_col[NGROUPS] = {
#ifndef MONO
    C_YELLOW, C_GREEN, C_YELLOW, C_RED, C_RED
#else
    1, 1, 1, 1, 1
#endif
};

static void draw_icon(int x, int y, int g)
{
    int r, col;
    for (r = 0; r < 7; r++)
        for (col = 0; col < 7; col++)
            if (group_icon[g][r] & (0x40 >> col))
                plot(x + col, y + r, group_icon_col[g]);
}

/* retrato original do ditador: quepe, oculos escuros, farda,
 * medalhas. Painel de 44x52 no canto (x,y). */
static void draw_portrait(int x, int y)
{
    rect(x, y, 44, 52, C_PANEL);
    frame_rect(x, y, 44, 52, C_TXT);
    /* farda */
    rect(x + 6, y + 36, 32, 15, C_UNIF);
    rect(x + 20, y + 36, 4, 15, C_SKIN);      /* camisa */
    plot(x + 10, y + 40, C_TXT);              /* medalhas */
    plot(x + 13, y + 40, C_TXT);
    plot(x + 16, y + 40, C_TXT);
    plot(x + 28, y + 40, C_TXT);
    plot(x + 31, y + 40, C_TXT);
    rect(x + 6, y + 36, 8, 3, C_TXT);         /* ombreiras */
    rect(x + 30, y + 36, 8, 3, C_TXT);
    /* rosto */
    rect(x + 13, y + 14, 18, 22, C_SKIN);
    rect(x + 13, y + 14, 3, 22, C_DARK);      /* costeletas */
    rect(x + 28, y + 14, 3, 22, C_DARK);
    rect(x + 19, y + 28, 6, 2, C_DARK);       /* bigode */
    plot(x + 21, y + 32, C_DARK);             /* boca */
    plot(x + 22, y + 32, C_DARK);
    /* oculos escuros */
    rect(x + 15, y + 19, 6, 4, C_DARK);
    rect(x + 23, y + 19, 6, 4, C_DARK);
    rect(x + 21, y + 20, 2, 1, C_DARK);
    /* quepe */
    rect(x + 11, y + 4, 22, 9, C_UNIF);
    rect(x + 9, y + 12, 26, 3, C_DARK);
    plot(x + 22, y + 7, C_TXT);               /* estrela do quepe */
    plot(x + 21, y + 8, C_TXT);
    plot(x + 23, y + 8, C_TXT);
    plot(x + 22, y + 9, C_TXT);
}

/* barra de popularidade: rotulo + icone + barra + valor */
static void draw_group_bar(int g, int line)
{
    int y = line * 8 + 1;
    int danger, fill, col;
    danger = 0;
    if (g == G_GUER) {
        if (pop[g] >= 70) danger = 1;
    } else if (pop[g] <= 25) {
        danger = 1;
    }
    col = danger ? C_BAD : C_BAR;
    draw_icon(2, y, g);
    draw_text(11, y, group_name[g],
              danger ? C_BAD : C_TXT, 1);
    frame_rect(58, y, 50, 7, C_TXT);
    fill = pop[g] * 48 / 100;
    if (fill > 0)
        rect(59, y + 1, fill, 5, col);
    draw_num(112, y + 1, pop[g], 3, danger ? C_BAD : C_TXT);
}

static void draw_header(void)
{
    rect(0, 0, 128, 9, C_PANEL);
    draw_text(2, 2, "COSTA VERDE", C_HDR, 1);
    draw_text(66, 2, "MES", C_HDR, 1);
    draw_num(82, 2, month_no, 2, C_HDR);
    draw_text(94, 2, "TES $", C_HDR, 1);
    draw_num(114, 2, treasury, 3, C_HDR);
}

/* ---------------- interacao: cursor de menu -------------------- */

#define ACT_NONE 0
#define ACT_UP   1
#define ACT_DOWN 2
#define ACT_FIRE 3

/* espera soltar tudo, depois um toque (cima/baixo/confirma) */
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
        rng_state += 1;                 /* entropia do jogador */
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

/* menu vertical de rotulos; devolve o indice escolhido */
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

static void footer_hint(void)
{
    txt_line_c(22, "Q/A MOVE - M ESCOLHE", C_HI);
}

/* ---------------- logica do governo ---------------------------- */

static void shuffle_deck(void)
{
    int i, j, tmp;
    for (i = 0; i < NDEC; i++)
        deck[i] = (unsigned char)i;
    for (i = NDEC - 1; i > 0; i--) {
        j = rnd(i + 1);
        tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = (unsigned char)tmp;
    }
    deck_pos = 0;
}

static void new_game(void)
{
    month_no = 1;
    treasury = 60;
    suisse = 0;
    pop[G_ARMY] = 60;
    pop[G_PEOPLE] = 55;
    pop[G_FARM] = 55;
    pop[G_POLICE] = 60;
    pop[G_GUER] = 30;
    score = 0;
    decisions_made = 0;
    steals_made = 0;
    ending_code = 0;
    oil_income = 0;
    last_income = 0;
    last_expense = 0;
    shuffle_deck();
}

/* receita e despesa do mes; devolve 1 se o tesouro quebrou */
static int monthly_economy(void)
{
    last_income = 5 + pop[G_FARM] / 12 + pop[G_PEOPLE] / 25
                + (oil_income ? 4 : 0);
    last_expense = 7 + pop[G_ARMY] / 20 + pop[G_POLICE] / 30;
    treasury += last_income - last_expense;
    if (treasury < 0) {                 /* salarios atrasados */
        pop[G_ARMY] = clamp_pop(pop[G_ARMY] - 2);
        pop[G_PEOPLE] = clamp_pop(pop[G_PEOPLE] - 2);
    }
    return treasury < -10 ? 1 : 0;
}

/* deriva mensal: popularidade volta rumo a 50; guerrilha reage
 * ao humor do povo e da policia */
static void monthly_drift(void)
{
    int g;
    for (g = 0; g < 4; g++) {
        if (pop[g] > 50) pop[g]--;
        else if (pop[g] < 50) pop[g]++;
    }
    if (pop[G_PEOPLE] < 35)
        pop[G_GUER] += 3;
    else if (pop[G_POLICE] > 60)
        pop[G_GUER] -= 2;
    else
        pop[G_GUER] -= 1;
    pop[G_GUER] = clamp_pop(pop[G_GUER]);
}

/* 0 = segue governando; senao codigo do fim */
static int check_ending(void)
{
    if (pop[G_ARMY] <= 0) return 1;
    if (pop[G_PEOPLE] <= 0) return 2;
    if (pop[G_FARM] <= 0) return 3;
    if (pop[G_POLICE] <= 0) return 4;
    if (pop[G_GUER] >= 100) return 5;
    if (treasury < -10) return 6;
    return 0;
}

static void update_score(void)
{
    score = suisse * 10 + (month_no - 1) * 5;
    if (ending_code == 9)
        score += 200;
    mirror_score();
}

/* ---------------- telas ---------------------------------------- */

static void draw_title(void)
{
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    draw_text_c(8, "DICTATOR", C_BAD, 3);
    draw_text_c(28, "GOVERNE COSTA VERDE", C_TXT, 1);
    draw_portrait(8, 44);
    draw_text(56, 48, "APOS O GOLPE,", C_TXT, 1);
    draw_text(56, 57, "O PAIS E SEU.", C_TXT, 1);
    draw_text(56, 70, "AGRADE EXERCITO", C_TXT, 1);
    draw_text(56, 79, "POVO FAZENDEIROS", C_TXT, 1);
    draw_text(56, 88, "E POLICIA SECRETA", C_TXT, 1);
    draw_text(56, 101, "DESVIE P/ A SUICA", C_HI, 1);
    draw_text(56, 110, "E FUJA A TEMPO!", C_HI, 1);
    txt_line_c(15, "60 MESES NO PODER = LENDA", C_TXT);
    if (hi_score > 0) {
        draw_text(34, 132, "RECORDE", C_TXT, 1);
        draw_num(66, 132, hi_score, 4, C_TXT);
    }
    txt_line_c(18, "M TECLADO - FOGO JOYSTICK", C_HI);
    txt_line_c(20, "DR MARCELO COELHO SILVA", C_TXT);
    txt_line_c(21, "ADVOGADO OAB-ES 28266", C_TXT);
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
            rect(8, 18 * 8, 112, 8, C_BG);
            if (blink & 32)
                txt_line_c(18, "M TECLADO - FOGO JOYSTICK",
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

static void report_screen(void)
{
    int g;
    game_state = 1;
    clear_screen();
    draw_header();
    txt_line(2, "RELATORIO DO MES", C_HI);
    draw_text(2, 3 * 8 + 1, "RECEITA $", C_TXT, 1);
    draw_signed(46, 3 * 8 + 1, last_income, C_HI);
    draw_text(66, 3 * 8 + 1, "DESPESA $", C_TXT, 1);
    draw_signed(110, 3 * 8 + 1, -last_expense, C_BAD);
    draw_text(2, 4 * 8 + 1, "CONTA NA SUICA $", C_TXT, 1);
    draw_num(74, 4 * 8 + 1, suisse, 3, C_HI);
    draw_text(90, 4 * 8 + 1, "MILHOES", C_TXT, 1);
    txt_line(6, "POPULARIDADE:", C_TXT);
    for (g = 0; g < NGROUPS; g++)
        draw_group_bar(g, 7 + g * 2);
    if (treasury < 0)
        txt_line_c(17, "TESOURO NO VERMELHO!", C_BAD);
    else if (pop[G_GUER] >= 70)
        txt_line_c(17, "GUERRILHA MUITO FORTE!", C_BAD);
    else if (pop[G_ARMY] <= 25 || pop[G_PEOPLE] <= 25
             || pop[G_FARM] <= 25 || pop[G_POLICE] <= 25)
        txt_line_c(17, "ALGUEM QUER SUA CABECA!", C_BAD);
    txt_line_c(19, "M/FOGO: DECISAO DO MES", C_HI);
    wait_confirm();
}

/* decisao do mes: mostra o caso, colhe a escolha, aplica e
 * mostra o resultado com os efeitos grupo a grupo */
static void decision_screen(void)
{
    const struct decision *dec;
    const char *labels[3];
    int i, choice, line;
    if (deck_pos >= NDEC)
        shuffle_deck();
    current_decision = deck[deck_pos++];
    dec = &decisions[current_decision];
    game_state = 2;
    clear_screen();
    draw_header();
    txt_line(2, "DECISAO DE GOVERNO", C_HI);
    txt_line(4, dec->t1, C_TXT);
    txt_line(5, dec->t2, C_TXT);
    for (i = 0; i < dec->nopt; i++) {
        int cost = dec->o[i].cost;
        labels[i] = dec->o[i].label;
        if (cost > 0) {
            draw_text(20, (11 + i * 2) * 8 + 1, "CUSTO $",
                      C_BAD, 1);
            draw_num(48, (11 + i * 2) * 8 + 1, cost, 2, C_BAD);
            draw_text(60, (11 + i * 2) * 8 + 1, "M", C_BAD, 1);
        } else if (cost < 0) {
            draw_text(20, (11 + i * 2) * 8 + 1, "GANHA $",
                      C_HI, 1);
            draw_num(48, (11 + i * 2) * 8 + 1, -cost, 2, C_HI);
            draw_text(60, (11 + i * 2) * 8 + 1, "M", C_HI, 1);
        } else {
            draw_text(20, (11 + i * 2) * 8 + 1, "SEM CUSTO",
                      C_TXT, 1);
        }
    }
    footer_hint();
    choice = choose_menu(labels, dec->nopt, 4, 10);
    treasury -= dec->o[choice].cost;
    for (i = 0; i < NGROUPS; i++)
        pop[i] = clamp_pop(pop[i] + dec->o[choice].d[i]);
    if (current_decision == 8 && choice == 1)
        oil_income = 1;                 /* exploracao estatal */
    decisions_made++;
    /* resultado */
    game_state = 3;
    clear_screen();
    draw_header();
    txt_line(2, "SUA DECISAO:", C_HI);
    txt_line(3, dec->o[choice].label, C_TXT);
    line = 5;
    if (dec->o[choice].cost != 0) {
        draw_text(2, line * 8 + 1, "TESOURO $", C_TXT, 1);
        draw_signed(46, line * 8 + 1, -dec->o[choice].cost,
                    dec->o[choice].cost > 0 ? C_BAD : C_HI);
        draw_text(66, line * 8 + 1, "MILHOES", C_TXT, 1);
        line += 2;
    }
    for (i = 0; i < NGROUPS; i++) {
        int d = dec->o[choice].d[i];
        int good;
        if (d == 0)
            continue;
        good = (i == G_GUER) ? (d < 0) : (d > 0);
        draw_icon(2, line * 8 + 1, i);
        draw_text(11, line * 8 + 1, group_name[i], C_TXT, 1);
        draw_signed(66, line * 8 + 1, d, good ? C_HI : C_BAD);
        line += 2;
    }
    if (line == 5)
        txt_line(5, "NADA MUDA... POR ENQUANTO.", C_TXT);
    txt_line_c(19, "M/FOGO: CONTINUAR", C_HI);
    if (check_ending())
        sfx_doom();
    wait_confirm();
}

/* menu entre meses: governar, desviar ou fugir.
 * Devolve 1 se fugiu (fim de jogo), 0 se segue. */
static int steal_menu_screen(void)
{
    static const char *labels[3] = {
        "CONTINUAR GOVERNANDO",
        "DESVIAR $5M P/ SUICA",
        "FUGIR DO PAIS"
    };
    int choice;
    game_state = 4;
    clear_screen();
    draw_header();
    txt_line(2, "FIM DO MES", C_HI);
    draw_text(2, 4 * 8 + 1, "TESOURO $", C_TXT, 1);
    draw_num(46, 4 * 8 + 1, treasury, 3, C_TXT);
    draw_text(62, 4 * 8 + 1, "SUICA $", C_TXT, 1);
    draw_num(94, 4 * 8 + 1, suisse, 3, C_HI);
    txt_line(6, "DESVIAR IRRITA O POVO E", C_TXT);
    txt_line(7, "A POLICIA SECRETA. FUGIR", C_TXT);
    txt_line(8, "COM A POLICIA FRACA E", C_TXT);
    txt_line(9, "ARRISCADO.", C_TXT);
    for (;;) {
        choice = choose_menu(labels, 3, 4, 11);
        if (choice == 0)
            return 0;
        if (choice == 1) {
            if (treasury < 5) {
                txt_line_c(18, "TESOURO SEM $5M!", C_BAD);
                sfx_bad();
                continue;
            }
            treasury -= 5;
            suisse += 5;
            steals_made++;
            pop[G_PEOPLE] = clamp_pop(pop[G_PEOPLE] - 2);
            pop[G_POLICE] = clamp_pop(pop[G_POLICE] - 2);
            sfx_cash();
            rect(0, 4 * 8, 128, 8, C_BG);
            draw_text(2, 4 * 8 + 1, "TESOURO $", C_TXT, 1);
            draw_num(46, 4 * 8 + 1, treasury, 3, C_TXT);
            draw_text(62, 4 * 8 + 1, "SUICA $", C_TXT, 1);
            draw_num(94, 4 * 8 + 1, suisse, 3, C_HI);
            txt_line_c(18, "DESVIADO! NINGUEM VIU...", C_HI);
            update_score();
            if (check_ending())
                return 0;   /* deposto pelo desvio: fim no loop */
            continue;
        }
        /* fugir */
        if (pop[G_POLICE] < 35 && rnd(100) < 35 - pop[G_POLICE])
            ending_code = 8;            /* capturado na fronteira */
        else
            ending_code = 7;            /* fugiu com o dinheiro */
        return 1;
    }
}

static const char *ending_title_tab[10] = {
    "", "GOLPE MILITAR!", "REVOLTA POPULAR!", "FOME NO CAMPO!",
    "ATENTADO FATAL!", "GUERRILHA VENCEU!", "TESOURO QUEBRADO!",
    "FUGA BEM-SUCEDIDA!", "CAPTURADO NA FRONTEIRA!",
    "APOSENTADORIA DE LENDA!"
};
static const char *ending_line_tab[10] = {
    "", "OS GENERAIS TOMARAM O PODER.",
    "O POVO INVADIU O PALACIO.", "SEM COMIDA, O PAIS PAROU.",
    "A POLICIA SECRETA SUMIU...",
    "A GUERRILHA ENTROU NA CAPITAL.",
    "SEM DINHEIRO, SEM GOVERNO.",
    "AVIAO PARTICULAR, DESTINO SUICA.",
    "A POLICIA ESPERAVA NO AEROPORTO.",
    "60 MESES! ESTATUA NA PRACA."
};

static void game_over_screen(void)
{
    game_state = 5;
    update_score();
    if (score > hi_score)
        hi_score = score;
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    draw_text_c(10, ending_title_tab[ending_code], C_BAD, 1);
    txt_line_c(4, ending_line_tab[ending_code], C_TXT);
    draw_portrait(42, 48);
    draw_text(24, 112, "MESES NO PODER", C_TXT, 1);
    draw_num(92, 112, month_no, 2, C_TXT);
    draw_text(24, 124, "NA SUICA $", C_TXT, 1);
    draw_num(76, 124, suisse, 3, C_HI);
    draw_text(24, 136, "PONTUACAO", C_TXT, 1);
    draw_num(76, 136, score, 4, C_TXT);
    draw_text(24, 148, "RECORDE", C_TXT, 1);
    draw_num(76, 148, hi_score, 4, C_TXT);
    if (ending_code == 7) {
        if (suisse >= 50)
            txt_line_c(20, "VIDA DE REI NO EXILIO!", C_HI);
        else if (suisse >= 20)
            txt_line_c(20, "EXILIO CONFORTAVEL.", C_HI);
        else
            txt_line_c(20, "FUGIU QUASE SEM NADA.", C_TXT);
    }
    txt_line_c(22, "M/FOGO: NOVO GOLPE", C_HI);
    if (ending_code == 7 || ending_code == 9)
        sfx_fanfare();
    else
        sfx_doom();
    wait_confirm();
}

static void play_game(void)
{
    new_game();
    for (;;) {
        if (monthly_economy()) {
            ending_code = 6;
            break;
        }
        report_screen();
        decision_screen();
        ending_code = check_ending();
        if (ending_code)
            break;
        monthly_drift();
        ending_code = check_ending();
        if (ending_code)
            break;
        if (steal_menu_screen())
            break;                      /* fugiu ou capturado */
        ending_code = check_ending();
        if (ending_code)
            break;
        if (month_no >= 60) {
            ending_code = 9;
            break;
        }
        month_no++;
        update_score();
    }
    game_over_screen();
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
        page[i] = 0xFF;             /* musica/shape/etc. desligados */
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
    for (i = 0; i < 4; i++)
        MC_KEY0[i] = 0xFF;
    *MC_JOB = 0xC9;                 /* RET */
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
    *MC_SHAPE0 = 0xFF;
    *MC_JOBM = 0xC9;                /* RET */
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
    }
    return 0;
}
