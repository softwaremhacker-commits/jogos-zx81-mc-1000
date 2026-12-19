/*
 * SHIP OF DOOM MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir da descricao publica de Adventure C: Ship of Doom
 * (Artic, Sinclair ZX81): em voo de reconhecimento, sua nave e
 * puxada por um feixe gravitacional para um cruzador alienigena
 * em missao de escravizar humanoides trocando cerebros por
 * microchips; Fred, seu androide, avisa do perigo, e o objetivo
 * e apertar o botao de controle na sala do computador para
 * libertar sua nave e fugir. Mapa (12 locais), textos em
 * portugues, enigmas, ilustracoes e sons sao originais, criados
 * para esta versao; nenhuma ROM foi baixada e nenhum codigo,
 * texto ou arte do original foi copiado. Sequencia 06 do
 * conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-05:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada,
 *    pontuacao espelhada em MC_SCOREA/MC_SCOREB e IRQ da ROM NAO
 *    encadeada (tick proprio de 368 Hz). Matriz completa lida
 *    direto pelo AY-3-8910, reg7 reescrito a cada varredura
 *    (parser digitado: letras, espaco, ENTER e DEL).
 *  - Duas variantes do mesmo fonte (grade logica 128x192):
 *    fiel monocromatica (-DMONO): RG6/HGR 256x192, porta
 *    0x80 = 0x9E, texto e ilustracoes em branco sobre preto,
 *    como o adventure de texto do ZX81.
 *    paralela colorida (padrao): CG6 128x192, 4 cores CSS=0,
 *    porta 0x80 = 0x98: fundo azul, texto amarelo e ilustracao
 *    colorida de cada local em blocos. SG6 nao foi usado: com o
 *    A/S global da porta 0x80 nao ha mistura de texto com blocos
 *    e as letras de bloco caberiam so 8 linhas por tela, pouco
 *    para descricao, saidas, itens e o comando digitado.
 *  - Parser verbo+substantivo em portugues (PEGAR OCULOS, GIRAR
 *    MANIVELA, APERTAR BOTAO...), casamento pelas 2 primeiras
 *    letras e direcoes N/S/L/O. Teclado obrigatorio.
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
#define R_SHIP  0
#define R_LOCK  1
#define R_HALL  2
#define R_OBS   3
#define R_DARK  4
#define R_ARM   5
#define R_BAR   6
#define R_BANK  7
#define R_COLD  8
#define R_FACT  9
#define R_CONV  10
#define R_COMP  11

struct room {
    const char *name;
    const char *d1;
    const char *d2;
    signed char exit_[4];
};
static const struct room rooms[NROOMS] = {
    { "SUA NAVE",
      "FRED, SEU ANDROIDE, APONTA",
      "O FEIXE QUE PRENDE A NAVE.",
      { -1, R_LOCK, -1, -1 } },
    { "ECLUSA ALIENIGENA",
      "UMA MANIVELA GIRA A PORTA",
      "INTERNA DO CRUZADOR.",
      { R_SHIP, R_HALL, -1, -1 } },
    { "CORREDOR CENTRAL",
      "LUZES PISCAM. HA UM ARMARIO",
      "ABERTO COM UM TRAJE.",
      { R_LOCK, R_BANK, R_ARM, R_OBS } },
    { "OBSERVATORIO",
      "JANELA PARA AS ESTRELAS.",
      "NAO QUEBRE O VIDRO!",
      { -1, R_DARK, R_HALL, -1 } },
    { "SALA ESCURA",
      "SO OS OCULOS DEIXAM VER",
      "PRATELEIRAS NO ESCURO.",
      { R_OBS, -1, -1, -1 } },
    { "ARSENAL",
      "ARMAS ATRAS DE UM ARMARIO",
      "DE VIDRO TRANCADO.",
      { R_BAR, -1, R_COLD, R_HALL } },
    { "BAR GALACTICO",
      "O BARMAN ANDROIDE LIMPA",
      "COPOS. ACEITA MOEDAS.",
      { R_FACT, R_ARM, -1, -1 } },
    { "BANCO DO CRUZADOR",
      "COFRES ALIENIGENAS ABERTOS.",
      "MOEDAS BRILHAM NO CHAO.",
      { R_HALL, -1, -1, -1 } },
    { "SALA FRIA",
      "GELO POR TODA PARTE.",
      "FRIO MORTAL SEM TRAJE.",
      { -1, -1, -1, R_ARM } },
    { "FABRICA DE ANDROIDES",
      "ANDROIDES EM LINHA. UM",
      "GUARDA BLOQUEIA O LESTE.",
      { -1, R_BAR, R_CONV, -1 } },
    { "SALA DE CONVERSAO",
      "CADEIRA COM CAPACETE DE",
      "MICROCHIPS. NAO SENTE!",
      { -1, -1, R_COMP, R_FACT } },
    { "SALA DO COMPUTADOR",
      "O COMPUTADOR CENTRAL RONCA.",
      "UM BOTAO VERMELHO BRILHA.",
      { -1, -1, -1, R_CONV } }
};

/* itens: local -2 = com voce, -3 = fora de jogo */
#define NITEMS 8
#define IT_GLAS 0
#define IT_BATT 1
#define IT_COIN 2
#define IT_GUN  3
#define IT_SUIT 4
#define IT_KEY  5
#define IT_CARD 6
#define IT_GEM  7
static const char *item_name[NITEMS] = {
    "OCULOS", "BATERIA", "MOEDA", "ARMA",
    "TRAJE", "CHAVE", "CARTAO", "CRISTAL"
};
static const char *item_desc[NITEMS] = {
    "OCULOS QUE VEEM NO ESCURO.",
    "BATERIA QUADRADA, CARREGADA.",
    "MOEDA ALIENIGENA PESADA.",
    "ARMA DE LASER. PRECISA CARGA.",
    "TRAJE CONTRA FRIO EXTREMO.",
    "CHAVE GELADA DO ARMARIO.",
    "CARTAO DE ACESSO DO BARMAN.",
    "CRISTAL RARO DO CRUZADOR."
};
static const signed char item_start[NITEMS] = {
    R_OBS, R_DARK, R_BANK, R_ARM,
    R_HALL, R_COLD, -3, R_FACT
};

int game_state;         /* 0 titulo 1 jogando 2 venceu 3 morreu */
int player_room;
int score;
int hi_score;
int moves;
int airlock_open;
int cabinet_open;
int gun_loaded;
int android_off;
int door_open;
int beam_off;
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

static void fail(const char *a, const char *b)
{
    set_msg(a, b);
    sfx_bad();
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
    player_room = R_SHIP;
    score = 0;
    moves = 0;
    airlock_open = 0;
    cabinet_open = 0;
    gun_loaded = 0;
    android_off = 0;
    door_open = 0;
    beam_off = 0;
    scored_mask = 0;
    for (i = 0; i < NITEMS; i++)
        item_loc[i] = item_start[i];
    input_len = 0;
    input_buf[0] = 0;
    mirror_score();
    set_msg("FRED: ELES TROCAM CEREBROS",
            "POR CHIPS! ACHE O BOTAO!");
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
static const unsigned char scene_ship[] = {
    1,0,0,128,80,7, 2,4,4,120,72,6, 2,14,14,44,34,2,
    4,24,24,0,0,1, 4,40,34,0,0,1, 1,78,34,16,28,6,
    1,82,22,8,10,6, 4,84,26,0,0,3, 4,88,26,0,0,3,
    1,76,44,20,4,3, SC_END };
static const unsigned char scene_lock[] = {
    1,0,0,128,80,7, 2,44,8,40,66,6, 2,52,16,24,50,2,
    1,60,34,8,8,3, 1,18,40,18,6,6, 1,24,34,6,18,6,
    SC_END };
static const unsigned char scene_hall[] = {
    1,0,0,128,80,7, 1,10,20,8,54,6, 1,110,20,8,54,6,
    1,10,12,108,6,6, 2,52,26,24,48,2, 1,92,36,22,38,5,
    SC_END };
static const unsigned char scene_obs[] = {
    1,0,0,128,80,7, 2,14,8,100,54,6, 4,30,20,0,0,1,
    4,52,34,0,0,1, 4,78,18,0,0,1, 4,96,40,0,0,1,
    3,88,56,16,0,3, 1,20,66,88,6,6, SC_END };
static const unsigned char scene_dark[] = {
    1,0,0,128,80,7, 1,14,30,100,4,6, 1,14,50,100,4,6,
    4,34,24,0,0,2, 4,74,44,0,0,2, SC_END };
static const unsigned char scene_arm[] = {
    1,0,0,128,80,7, 2,34,12,60,58,6, 1,44,26,40,6,3,
    1,44,42,40,6,3, 1,58,32,12,10,6, SC_END };
static const unsigned char scene_bar[] = {
    1,0,0,128,80,7, 1,12,48,104,10,5, 1,20,58,10,16,6,
    1,98,58,10,16,6, 1,56,26,16,22,6, 1,59,16,10,10,6,
    4,61,20,0,0,3, 4,66,20,0,0,3, 1,30,38,6,10,2,
    1,90,38,6,10,2, SC_END };
static const unsigned char scene_bank[] = {
    1,0,0,128,80,7, 2,36,10,56,60,6, 2,48,22,32,36,2,
    1,60,34,8,12,6, 4,24,66,0,0,2, 4,100,66,0,0,2,
    SC_END };
static const unsigned char scene_cold[] = {
    3,20,74,44,0,1, 3,52,74,34,0,2, 3,86,74,48,0,1,
    3,112,74,28,0,2, 1,0,70,128,10,1, SC_END };
static const unsigned char scene_fact[] = {
    1,0,0,128,80,7, 1,16,34,14,40,6, 1,19,22,8,12,6,
    1,44,34,14,40,6, 1,47,22,8,12,6, 1,84,30,18,44,3,
    1,88,16,10,14,3, 4,90,21,0,0,1, 4,95,21,0,0,1,
    SC_END };
static const unsigned char scene_conv[] = {
    1,0,0,128,80,7, 1,48,44,34,8,5, 1,48,22,8,30,5,
    1,42,12,22,12,3, 1,50,52,8,20,6, 1,72,52,8,20,6,
    2,92,16,28,44,6, SC_END };
static const unsigned char scene_comp[] = {
    1,0,0,128,80,7, 1,24,18,80,44,6, 2,24,18,80,44,2,
    1,34,28,60,20,7, 1,54,66,20,8,5, SC_END };
static const unsigned char *scene_tab[NROOMS] = {
    scene_ship, scene_lock, scene_hall, scene_obs,
    scene_dark, scene_arm, scene_bar, scene_bank,
    scene_cold, scene_fact, scene_conv, scene_comp
};

static void draw_scene(int room)
{
    int i;
    const unsigned char *d = scene_tab[room];
    if (room == R_COLD) {
        for (i = 0; i < 18; i++)
            plot((i * 31 + 7) % 126, (i * 11 + 3) % 30, C_TXT);
    }
    rect(0, 62, 128, 18, C_GND);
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
    if (room == R_LOCK && airlock_open)
        rect(53, 17, 22, 48, C_HI);
    if (room == R_ARM && cabinet_open)
        rect(45, 13, 38, 56, C_DARK);
    if (room == R_FACT && android_off) {
        rect(84, 30, 18, 44, C_DARK);
        rect(78, 64, 34, 8, C_ROCK);
    }
    if (room == R_COMP) {
        for (i = 0; i < 8; i++)
            plot(38 + i * 7, 34 + (i % 3) * 5,
                 beam_off ? C_HI : C_BAD);
        rect(60, 68, 8, 5, beam_off ? C_HI : C_BAD);
    }
    if (room == R_SHIP && beam_off)
        rect(16, 16, 40, 30, C_HI);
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
        if (i == IT_GUN && !cabinet_open)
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
        fail("SEM SAIDA NESTA DIRECAO.", "");
        return;
    }
    if (player_room == R_LOCK && dir == 1 && !airlock_open) {
        fail("PORTA INTERNA FECHADA.",
             "GIRE A MANIVELA.");
        return;
    }
    if (dest == R_DARK && !have_or_here(IT_GLAS, R_DARK)) {
        fail("ESCURO TOTAL! PRECISA",
             "DOS OCULOS ESPECIAIS.");
        return;
    }
    if (dest == R_COLD && !have_or_here(IT_SUIT, R_COLD)) {
        fail("FRIO MORTAL! VISTA",
             "UM TRAJE PRIMEIRO.");
        return;
    }
    if (player_room == R_FACT && dir == 2 && !android_off) {
        fail("O ANDROIDE GUARDA BARRA",
             "O LESTE. ELE APONTA A ARMA.");
        return;
    }
    if (player_room == R_CONV && dir == 2 && !door_open) {
        fail("PORTA COM LEITOR DE CARTAO.",
             "PRECISA DE UM CARTAO.");
        return;
    }
    player_room = dest;
    set_msg("", "");
    beep(255, 8, 2);
}

static void do_examine(const char *noun)
{
    int it = find_item(noun);
    int nc = word2(noun);
    /* CADEIRA x CARTAO e BARMAN x BATERIA: 3a letra decide */
    if (nc == W2('C','A') && noun[2] == 'D'
        && player_room == R_CONV) {
        set_msg("CADEIRA DE CONVERSAO.",
                "SENTAR TROCA SEU CEREBRO!");
        return;
    }
    if (nc == W2('B','A') && noun[2] == 'R'
        && player_room == R_BAR) {
        set_msg("BARMAN: UMA MOEDA E EU",
                "DOU MEU CARTAO DE ACESSO.");
        return;
    }
    if (it >= 0 && (carrying(it) || item_loc[it] == player_room)) {
        if (it == IT_GUN && gun_loaded)
            set_msg("ARMA CARREGADA E PRONTA.", "");
        else
            set_msg(item_desc[it], "");
        return;
    }
    if (nc == W2('F','R') && player_room == R_SHIP) {
        set_msg("FRED: APERTE O BOTAO NA",
                "SALA DO COMPUTADOR E VOLTE!");
        return;
    }
    if (nc == W2('M','A') && player_room == R_LOCK) {
        set_msg(airlock_open ? "A ECLUSA ESTA ABERTA."
                             : "MANIVELA PESADA. GIRE-A.",
                "");
        return;
    }
    if (nc == W2('J','A') && player_room == R_OBS) {
        set_msg("VIDRO FINO PARA O VACUO.",
                "QUEBRAR SERIA FATAL.");
        return;
    }
    if (nc == W2('A','N') && player_room == R_FACT) {
        set_msg(android_off ? "GUARDA DESLIGADO NO CHAO."
                            : "GUARDA ARMADO. ATIRE NELE",
                android_off ? "" : "ANTES QUE ELE ATIRE.");
        return;
    }
    if (nc == W2('B','O') && player_room == R_COMP) {
        set_msg(beam_off ? "FEIXE DESLIGADO. FUJA!"
                         : "BOTAO DO FEIXE GRAVITACIONAL.",
                beam_off ? "" : "APERTE E VOLTE A NAVE.");
        return;
    }
    if (nc == W2('P','O')
        && (player_room == R_LOCK || player_room == R_CONV)) {
        set_msg("PORTA DE METAL DO CRUZADOR.", "");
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

static void open_airlock(void)
{
    if (airlock_open) {
        set_msg("A ECLUSA JA ESTA ABERTA.", "");
        return;
    }
    airlock_open = 1;
    add_score(20, 8);
    set_msg("A MANIVELA GIRA E A PORTA",
            "INTERNA SE ABRE AO SUL!");
    sfx_ok();
}

static void execute(const char *verb, const char *noun)
{
    int it, vc, nc;
    moves++;
    vc = word2(verb);
    nc = word2(noun);
    /* direcoes: N/S/L/O, NORTE..., IR NORTE */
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
        set_msg("PEGAR ABRIR GIRAR PAGAR",
                "ATIRAR APERTAR DECOLAR");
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
    if (vc == W2('V','E') && find_item(noun) >= 0
        && carrying(find_item(noun))) {
        set_msg("VOCE VESTE:", item_name[find_item(noun)]);
        return;
    }
    if (vc == W2('E','X') || vc == W2('V','E')) {
        do_examine(noun);
        return;
    }
    if (vc == W2('F','A')) {
        do_examine(noun);
        return;
    }
    if (vc == W2('P','E')
        || (vc == W2('A','P') && nc != W2('B','O'))) {
        it = find_item(noun);
        if (it < 0 || item_loc[it] != player_room) {
            fail("NAO VEJO ISSO AQUI.", "");
            return;
        }
        if (it == IT_GUN && !cabinet_open) {
            fail("A ARMA ESTA TRANCADA NO",
                 "ARMARIO DE VIDRO.");
            return;
        }
        item_loc[it] = -2;
        set_msg("VOCE PEGOU:", item_name[it]);
        add_score(5, it);
        sfx_ok();
        return;
    }
    if (vc == W2('L','A') || vc == W2('S','O')) {
        it = find_item(noun);
        if (it < 0 || !carrying(it)) {
            fail("VOCE NAO CARREGA ISSO.", "");
            return;
        }
        item_loc[it] = player_room;
        set_msg("VOCE LARGOU:", item_name[it]);
        return;
    }
    if (vc == W2('G','I')) {
        if (player_room == R_LOCK)
            open_airlock();
        else
            set_msg("NADA PARA GIRAR AQUI.", "");
        return;
    }
    if (vc == W2('A','B')) {
        if (player_room == R_LOCK) {
            open_airlock();
            return;
        }
        if (player_room == R_ARM && !cabinet_open) {
            if (carrying(IT_KEY)) {
                cabinet_open = 1;
                add_score(20, 9);
                set_msg("A CHAVE ABRE O ARMARIO!",
                        "PEGUE A ARMA DE LASER.");
                sfx_ok();
            } else {
                fail("ARMARIO TRANCADO. PRECISA",
                     "DA CHAVE GELADA.");
            }
            return;
        }
        if (player_room == R_CONV && !door_open) {
            if (carrying(IT_CARD)) {
                door_open = 1;
                add_score(20, 13);
                set_msg("O CARTAO ABRE A PORTA",
                        "DA SALA DO COMPUTADOR!");
                sfx_ok();
            } else {
                fail("LEITOR DE CARTAO. SEM",
                     "CARTAO, SEM PASSAGEM.");
            }
            return;
        }
        set_msg("NAO DA PARA ABRIR ISSO.", "");
        return;
    }
    if (vc == W2('P','A')) {
        if (player_room == R_BAR && carrying(IT_COIN)
            && item_loc[IT_CARD] == -3) {
            item_loc[IT_COIN] = -3;
            item_loc[IT_CARD] = -2;
            add_score(20, 10);
            set_msg("O BARMAN PEGA A MOEDA E",
                    "ENTREGA O CARTAO!");
            sfx_ok();
            return;
        }
        fail("PAGAR A QUEM? COM O QUE?", "");
        return;
    }
    if (vc == W2('I','N') || vc == W2('C','O')) {
        if (find_item(noun) == IT_BATT && carrying(IT_BATT)
            && carrying(IT_GUN) && !gun_loaded) {
            gun_loaded = 1;
            item_loc[IT_BATT] = -3;
            add_score(20, 11);
            set_msg("BATERIA NA ARMA. LASER",
                    "CARREGADO E PRONTO!");
            sfx_ok();
            return;
        }
        fail("INSTALAR O QUE, ONDE?", "");
        return;
    }
    if (vc == W2('A','T')) {
        if (player_room == R_FACT && !android_off) {
            if (carrying(IT_GUN) && gun_loaded) {
                android_off = 1;
                add_score(20, 12);
                set_msg("LASER! O GUARDA CAI",
                        "DESLIGADO. LESTE LIVRE!");
                sfx_ok();
            } else {
                fail("SEM ARMA CARREGADA, O",
                     "GUARDA NAO RECUA.");
            }
            return;
        }
        set_msg("NADA PARA ATIRAR AQUI.", "");
        return;
    }
    if (vc == W2('A','P')) {
        if (player_room == R_COMP && !beam_off) {
            beam_off = 1;
            add_score(50, 14);
            set_msg("O FEIXE DESLIGA! VOLTE",
                    "A SUA NAVE E DECOLE!");
            sfx_fanfare();
            return;
        }
        set_msg(beam_off ? "FEIXE JA DESLIGADO."
                        : "NENHUM BOTAO AQUI.", "");
        return;
    }
    if (vc == W2('U','S')) {
        it = find_item(noun);
        if (it == IT_CARD && player_room == R_CONV) {
            execute("ABRIR", "PORTA");
            moves--;
            return;
        }
        if (it == IT_KEY && player_room == R_ARM) {
            execute("ABRIR", "ARMARIO");
            moves--;
            return;
        }
        if (it == IT_BATT) {
            execute("INSTALAR", "BATERIA");
            moves--;
            return;
        }
        if (it == IT_GUN) {
            execute("ATIRAR", "ANDROIDE");
            moves--;
            return;
        }
        set_msg("NAO SABE COMO USAR ISSO.", "");
        return;
    }
    if (vc == W2('D','E') || vc == W2('F','U')) {
        if (player_room != R_SHIP) {
            set_msg("VOLTE A SUA NAVE PRIMEIRO.", "");
            return;
        }
        if (beam_off) {
            if (carrying(IT_GEM))
                add_score(50, -1);
            add_score(100, -1);
            game_state = 2;
            set_msg("A NAVE SE SOLTA E FOGE!", "");
            return;
        }
        fail("O FEIXE SEGURA A NAVE!",
             "APERTE O BOTAO CENTRAL.");
        return;
    }
    if (vc == W2('S','E') && player_room == R_CONV) {
        game_state = 3;
        set_msg("O CAPACETE TROCA SEU",
                "CEREBRO POR UM CHIP.");
        return;
    }
    if (vc == W2('Q','U') && player_room == R_OBS) {
        game_state = 3;
        set_msg("O VIDRO QUEBRA E O VACUO",
                "LEVA VOCE. FIM.");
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
    draw_text_c(86, "SHIP OF DOOM", C_BAD);
    draw_text_c(99, "O FEIXE PUXOU SUA NAVE", C_TXT);
    draw_text_c(108, "PARA O CRUZADOR. FRED AVISA:", C_TXT);
    draw_text_c(117, "ELES TROCAM CEREBROS!", C_HI);
    draw_text_c(130, "APERTE O BOTAO CENTRAL", C_TXT);
    draw_text_c(139, "E FUJA NA SUA NAVE", C_TXT);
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
        draw_text_c(86, "VOCE FUGIU!", C_HI);
        draw_text_c(106, "FRED COMEMORA. O CRUZADOR", C_TXT);
        draw_text_c(115, "DA PERDICAO FICA PARA TRAS.", C_TXT);
        if (carrying(IT_GEM))
            draw_text_c(124, "E COM O CRISTAL RARO!", C_HI);
    } else {
        draw_text_c(14, "VOCE MORREU", C_BAD);
        draw_text_c(38, msg1, C_TXT);
        draw_text_c(47, msg2, C_TXT);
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
