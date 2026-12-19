/*
 * ESPIONAGE ISLAND MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir da descricao publica de Adventure D: Espionage Island
 * (Artic, Sinclair ZX81): adventure textual de espionagem em que
 * o aviao de reconhecimento e atingido, o piloto salta de
 * paraquedas sobre a ilha inimiga, infiltra-se no acampamento,
 * rouba o segredo e foge disfarcado para o porta-avioes. Mapa
 * (12 locais), textos em portugues, enigmas, ilustracoes e sons
 * sao originais, criados para esta versao; nenhuma ROM foi
 * baixada e nenhum codigo, texto ou arte do original foi
 * copiado. Sequencia 06 do conjunto "ZX 81 - MC 1000".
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
 *    porta 0x80 = 0x98: fundo azul, texto amarelo e ilustracao
 *    colorida de cada local em blocos. SG6 nao foi usado: com o
 *    A/S global da porta 0x80 nao ha mistura de texto com blocos
 *    e as letras de bloco caberiam so 8 linhas por tela, pouco
 *    para descricao, saidas, itens e o comando digitado; as
 *    ilustracoes em blocos vao em CG6/RG6.
 *  - Parser verbo+substantivo em portugues (PEGAR PARAQUEDAS,
 *    VESTIR UNIFORME, FUGIR...), casamento pelas 2 primeiras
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
#define R_PLANE  0
#define R_FALL   1
#define R_BEACH  2
#define R_WRECK  3
#define R_JUNGLE 4
#define R_VILLAGE 5
#define R_DEPOT  6
#define R_POST   7
#define R_CAMP   8
#define R_OFFICE 9
#define R_TOWER  10
#define R_PIER   11

struct room {
    const char *name;
    const char *d1;
    const char *d2;
    signed char exit_[4];
};
static const struct room rooms[NROOMS] = {
    { "AVIAO ATINGIDO",
      "O AVIAO CAI EM CHAMAS!",
      "PEGUE O PARAQUEDAS!",
      { -1, -1, -1, -1 } },
    { "QUEDA LIVRE",
      "VENTO NA CARA!",
      "PUXE A ALCA!",
      { -1, -1, -1, -1 } },
    { "PRAIA NORTE",
      "AREIA E MAR CALMO.",
      "CAMPO INIMIGO A LESTE.",
      { R_WRECK, R_PIER, R_JUNGLE, -1 } },
    { "DESTROCOS",
      "RESTOS DO AVIAO.",
      "ALGO PODE TER SOBRADO.",
      { -1, R_BEACH, -1, -1 } },
    { "SELVA",
      "MATO ALTO E CALOR.",
      "DEPOSITO AO NORTE.",
      { R_DEPOT, -1, R_VILLAGE, R_BEACH } },
    { "ALDEIA",
      "CABANAS. UMA NATIVA",
      "OBSERVA VOCE.",
      { -1, -1, R_POST, R_JUNGLE } },
    { "DEPOSITO",
      "ESCURO, CAIXAS E MOFO.",
      "",
      { -1, R_JUNGLE, -1, -1 } },
    { "POSTO DE GUARDA",
      "GUARDA ARMADO VIGIA",
      "A ENTRADA DO CAMPO.",
      { R_CAMP, -1, -1, R_VILLAGE } },
    { "ACAMPAMENTO",
      "BARRACAS E ANTENAS.",
      "ESCRITORIO A LESTE.",
      { R_TOWER, R_POST, R_OFFICE, -1 } },
    { "ESCRITORIO",
      "MESA E UM COFRE DE ACO.",
      "",
      { -1, -1, -1, R_CAMP } },
    { "TORRE DE VIGIA",
      "VISTA DA ILHA TODA.",
      "",
      { -1, R_CAMP, -1, -1 } },
    { "CAIS ESCONDIDO",
      "BARCO ENTRE AS PEDRAS.",
      "",
      { R_BEACH, -1, -1, -1 } }
};

/* itens: local -2 = com voce, -3 = fora de jogo */
#define NITEMS 8
#define IT_CHUTE 0
#define IT_LAMP  1
#define IT_COLAR 2
#define IT_CHAVE 3
#define IT_UNIF  4
#define IT_MAPA  5
#define IT_DOCS  6
#define IT_BINOC 7
static const char *item_name[NITEMS] = {
    "PARAQUEDAS", "LANTERNA", "COLAR", "CHAVE",
    "UNIFORME", "MAPA", "DOCUMENTOS", "BINOCULO"
};
static const char *item_desc[NITEMS] = {
    "COM ALCA.",
    "LANTERNA FORTE.",
    "CONTAS COLORIDAS.",
    "CHAVE DE FERRO.",
    "DO INIMIGO.",
    "CODIGO: 7-3-9.",
    "O SEGREDO DA ILHA!",
    "BINOCULO."
};
static const signed char item_start[NITEMS] = {
    R_PLANE, R_WRECK, R_WRECK, R_VILLAGE,
    R_DEPOT, R_DEPOT, R_OFFICE, R_TOWER
};

int game_state;         /* 0 titulo 1 jogando 2 venceu 3 morreu */
int player_room;
int score;
int hi_score;
int moves;
int plane_door;
int chute_worn;
int landed;
int colar_found;
int traded;
int depot_open;
int uniform_worn;
int code_known;
int safe_open;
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

static void bad(const char *a, const char *b)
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
    player_room = R_PLANE;
    score = 0;
    moves = 0;
    plane_door = 0;
    chute_worn = 0;
    landed = 0;
    colar_found = 0;
    traded = 0;
    depot_open = 0;
    uniform_worn = 0;
    code_known = 0;
    safe_open = 0;
    scored_mask = 0;
    for (i = 0; i < NITEMS; i++)
        item_loc[i] = item_start[i];
    input_len = 0;
    input_buf[0] = 0;
    mirror_score();
    set_msg("ROUBE O SEGREDO E VOLTE",
            "AO PORTA-AVIOES!");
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
static const unsigned char scene_plane[] = {
    1,18,36,72,16,6, 1,84,30,20,22,6, 4,96,38,0,0,7,
    1,40,24,34,12,6, 3,30,52,18,0,3, 3,58,52,22,0,3,
    1,10,44,16,6,3, SC_END };
static const unsigned char scene_fall[] = {
    1,52,18,24,8,6, 1,58,26,12,6,2, 1,60,36,8,14,3,
    3,20,62,16,0,2, 3,104,62,20,0,2, SC_END };
static const unsigned char scene_beach[] = {
    1,0,50,128,12,0, 3,112,62,24,0,2, 3,104,62,18,0,2,
    1,16,56,30,3,1, 1,66,58,26,3,1, SC_END };
static const unsigned char scene_wreck[] = {
    1,20,44,60,14,5, 1,72,32,18,26,5, 3,36,44,18,0,3,
    3,58,44,14,0,3, 1,10,56,22,6,6, 1,92,54,26,8,6,
    SC_END };
static const unsigned char scene_jungle[] = {
    1,16,30,4,32,2, 3,18,34,22,0,2, 1,46,26,4,36,2,
    3,48,30,24,0,2, 1,76,30,4,32,2, 3,78,34,22,0,2,
    SC_END };
static const unsigned char scene_village[] = {
    3,26,44,20,0,6, 1,14,44,24,18,6, 1,22,50,8,12,7,
    3,68,44,20,0,6, 1,56,44,24,18,6, 1,64,50,8,12,7,
    SC_END };
static const unsigned char scene_depot[] = {
    1,0,0,128,80,7, 2,4,4,120,72,6, 1,14,36,26,26,5,
    1,44,46,22,16,5, 1,86,28,28,34,6, 2,86,28,28,34,5,
    SC_END };
static const unsigned char scene_post[] = {
    1,88,18,30,44,6, 3,103,20,14,0,3, 1,98,34,10,12,7,
    1,14,50,52,4,5, 1,18,42,4,20,5, 1,58,42,4,20,5,
    SC_END };
static const unsigned char scene_camp[] = {
    3,28,62,30,0,2, 1,24,52,8,10,7, 3,66,62,30,0,2,
    1,62,52,8,10,7, 1,102,12,3,50,6, 4,103,8,0,0,3,
    1,94,30,20,3,6, SC_END };
static const unsigned char scene_office[] = {
    1,0,0,128,80,7, 2,4,4,120,72,6, 1,12,46,48,16,5,
    1,84,24,32,38,6, 2,84,24,32,38,5, 4,100,42,0,0,1,
    SC_END };
static const unsigned char scene_tower[] = {
    1,52,10,24,14,6, 3,64,12,10,0,3, 1,56,24,4,38,5,
    1,68,24,4,38,5, 1,52,34,24,3,5, 1,52,48,24,3,5,
    SC_END };
static const unsigned char scene_pier[] = {
    1,0,50,128,12,0, 1,34,42,58,12,3, 3,96,54,12,0,3,
    1,52,30,20,12,6, 1,58,34,8,6,7, 1,16,56,30,3,1,
    1,84,58,26,3,1, SC_END };
static const unsigned char *scene_tab[NROOMS] = {
    scene_plane, scene_fall, scene_beach, scene_wreck,
    scene_jungle, scene_village, scene_depot, scene_post,
    scene_camp, scene_office, scene_tower, scene_pier
};

static void draw_scene(int room)
{
    int i;
    const unsigned char *d = scene_tab[room];
    /* o ceu e a cor de fundo ja limpa por clear_screen */
    if (room != R_DEPOT && room != R_OFFICE) {
        for (i = 0; i < 14; i++)          /* nuvens/passaros */
            plot((i * 37 + 11) % 126, (i * 13 + 3) % 30, C_TXT);
        rect(104, 6, 12, 12, C_METAL);    /* sol */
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
    if (room == R_PLANE && item_loc[IT_CHUTE] == R_PLANE)
        rect(30, 40, 14, 12, C_HI);
    if (room == R_WRECK && colar_found
        && item_loc[IT_COLAR] == R_WRECK)
        spike(48, 58, 10, C_HI);
    if (room == R_VILLAGE) {              /* a nativa */
        rect(100, 40, 6, 16, C_BAD);
        plot(102, 38, C_TXT);
        plot(103, 38, C_TXT);
    }
    if (room == R_POST) {                 /* o guarda */
        rect(40, 36, 7, 22, C_BAD);
        plot(42, 34, C_TXT);
        plot(43, 34, C_TXT);
        rect(47, 40, 14, 3, C_DARK);
    }
    if (room == R_DEPOT) {
        if (item_loc[IT_UNIF] == R_DEPOT)
            rect(92, 36, 14, 18, C_HI);
        if (item_loc[IT_MAPA] == R_DEPOT)
            rect(20, 42, 12, 8, C_TXT);
    }
    if (room == R_OFFICE && safe_open
        && item_loc[IT_DOCS] == R_OFFICE)
        rect(94, 38, 12, 10, C_TXT);
    if (room == R_BEACH || room == R_PIER)
        for (i = 0; i < 8; i++)
            plot(10 + i * 15, 53 + (i % 2) * 4, C_TXT);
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
        if (i == IT_COLAR && !colar_found)
            continue;
        if (i == IT_CHAVE && !traded)
            continue;
        if (i == IT_DOCS && !safe_open)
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
        if (player_room == R_PLANE)
            set_msg("VISTA O PARAQUEDAS",
                    "E SALTE!");
        else if (player_room == R_FALL)
            set_msg("PUXE A ALCA, RAPIDO!", "");
        else
            set_msg("SEM SAIDA NESTA DIRECAO.", "");
        sfx_bad();
        return;
    }
    if (player_room == R_JUNGLE && dir == 0 && !depot_open) {
        bad("DEPOSITO TRANCADO.",
                "PRECISA DE CHAVE.");
        return;
    }
    if (dest == R_DEPOT && !have_or_here(IT_LAMP, R_DEPOT)) {
        bad("ESCURO DEMAIS!",
                "PRECISA DE LANTERNA.");
        return;
    }
    if (player_room == R_POST && dir == 0 && !uniform_worn) {
        bad("O GUARDA BARRA VOCE!",
                "SO DE UNIFORME.");
        return;
    }
    player_room = dest;
    set_msg("", "");
    beep(255, 8, 2);
}

static void do_examine(const char *noun)
{
    int it = find_item(noun);
    if (word2(noun) == W2('C','O') && player_room == R_OFFICE) {
        set_msg(safe_open ? "COFRE ABERTO."
                          : "COFRE COM SEGREDO.", "");
        return;
    }
    if (it >= 0 && (carrying(it) || item_loc[it] == player_room)) {
        if (it == IT_COLAR && !colar_found
            && !carrying(it)) {
            set_msg("NADA DE ESPECIAL.", "");
            return;
        }
        if (it == IT_CHAVE && !traded && !carrying(it)) {
            set_msg("A NATIVA GUARDA A CHAVE.", "");
            return;
        }
        if (it == IT_DOCS && !safe_open && !carrying(it)) {
            set_msg("ESTAO DENTRO DO COFRE.", "");
            return;
        }
        if (it == IT_MAPA) {
            code_known = 1;
            set_msg("MAPA. CODIGO: 7-3-9.", "");
            return;
        }
        set_msg(item_desc[it], "");
        return;
    }
    if (word2(noun) == W2('P','O')
        && (player_room == R_PLANE || player_room == R_JUNGLE)) {
        if (player_room == R_PLANE)
            set_msg(plane_door ? "PORTA ABERTA. SALTE!"
                               : "PORTA DA FUSELAGEM.", "");
        else
            set_msg(depot_open ? "PORTA ABERTA."
                               : "PORTA TRANCADA.", "");
        return;
    }
    if (word2(noun) == W2('D','E') && player_room == R_WRECK) {
        if (!colar_found) {
            colar_found = 1;
            add_score(10, 9);
            set_msg("UM COLAR DE CONTAS!", "");
            sfx_ok();
        } else
            set_msg("SO FERRO RETORCIDO.", "");
        return;
    }
    if (word2(noun) == W2('N','A') && player_room == R_VILLAGE) {
        set_msg(traded ? "A NATIVA SORRI."
                       : "ADORA CONTAS COLORIDAS.", "");
        return;
    }
    if (word2(noun) == W2('G','U') && player_room == R_POST) {
        set_msg(uniform_worn ? "BATE CONTINENCIA."
                             : "SO PASSA DE UNIFORME.", "");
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

static void do_escape(void)
{
    if (player_room != R_PIER) {
        set_msg("BARCO NO CAIS, SUL DA PRAIA.", "");
        return;
    }
    if (!carrying(IT_DOCS)) {
        bad("ACHE OS DOCUMENTOS!", "");
        return;
    }
    if (!uniform_worn) {
        bad("VISTA O UNIFORME!", "");
        return;
    }
    if (carrying(IT_BINOC))
        add_score(50, 14);
    add_score(100, -1);
    game_state = 2;
    set_msg("O BARCO PARTE!", "");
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
        set_msg("PEGAR VESTIR ABRIR SALTAR",
                "PUXAR DAR FUGIR");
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
    if (vc == W2('E','X')) {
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
        if (it == IT_COLAR && !colar_found) {
            bad("EXAMINE OS DESTROCOS.", "");
            return;
        }
        if (it == IT_CHAVE && !traded) {
            bad("A NATIVA NAO DEIXA!", "");
            return;
        }
        if (it == IT_DOCS && !safe_open) {
            bad("ESTAO NO COFRE.", "");
            return;
        }
        item_loc[it] = -2;
        set_msg("VOCE PEGOU:", item_name[it]);
        if (it == IT_DOCS)
            add_score(20, it);
        else if (it == IT_UNIF)
            add_score(10, it);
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
        if (it == IT_CHUTE)
            chute_worn = 0;
        if (it == IT_UNIF)
            uniform_worn = 0;
        set_msg("VOCE LARGOU:", item_name[it]);
        return;
    }
    if (vc == W2('V','E') || vc == W2('U','S')) {
        it = find_item(noun);
        if (it == IT_CHUTE && carrying(IT_CHUTE)) {
            chute_worn = 1;
            set_msg("PARAQUEDAS VESTIDO.", "");
            sfx_ok();
            return;
        }
        if (it == IT_UNIF && carrying(IT_UNIF)) {
            uniform_worn = 1;
            add_score(20, 12);
            set_msg("PARECE UM DELES!", "");
            sfx_ok();
            return;
        }
        if (vc == W2('U','S') && it == IT_CHAVE
            && player_room == R_JUNGLE) {
            execute("ABRIR", "PORTA");
            moves--;
            return;
        }
        set_msg("NAO DA PARA VESTIR ISSO.", "");
        return;
    }
    if (vc == W2('A','B')) {
        if (word2(noun) == W2('C','O')
            && player_room == R_OFFICE) {
            if (safe_open) {
                set_msg("JA ESTA ABERTO.", "");
            } else if (code_known) {
                safe_open = 1;
                add_score(20, 13);
                set_msg("O COFRE ABRE!", "");
                sfx_ok();
            } else {
                bad("PRECISA DO CODIGO.", "");
            }
            return;
        }
        if (word2(noun) == W2('P','O')
            && player_room == R_PLANE) {
            plane_door = 1;
            set_msg("PORTA ABERTA. SALTE!", "");
            sfx_ok();
            return;
        }
        if (word2(noun) == W2('P','O')
            && player_room == R_JUNGLE) {
            if (depot_open) {
                set_msg("JA ESTA ABERTA.", "");
            } else if (carrying(IT_CHAVE)) {
                depot_open = 1;
                add_score(20, 11);
                set_msg("DEPOSITO ABERTO!", "");
                sfx_ok();
            } else {
                bad("PRECISA DA CHAVE.", "");
            }
            return;
        }
        set_msg("NAO DA PARA ABRIR ISSO.", "");
        return;
    }
    if (vc == W2('S','A')) {            /* SALTAR */
        if (player_room == R_PLANE) {
            if (!plane_door) {
                bad("ABRA A PORTA PRIMEIRO.", "");
                return;
            }
            if (!chute_worn) {
                game_state = 3;
                set_msg("SEM PARAQUEDAS...", "");
                return;
            }
            player_room = R_FALL;
            set_msg("PUXE A ALCA!", "");
            beep(384, 9, 6);
            return;
        }
        if (player_room == R_PIER || player_room == R_BEACH) {
            game_state = 3;
            set_msg("TUBAROES!", "");
            return;
        }
        set_msg("MELHOR NAO SALTAR AQUI.", "");
        return;
    }
    if (vc == W2('P','U')) {            /* PUXAR ALCA */
        if (player_room == R_FALL) {
            player_room = R_BEACH;
            landed = 1;
            add_score(20, 8);
            set_msg("POUSOU NA PRAIA!", "");
            sfx_ok();
            return;
        }
        set_msg("NADA ACONTECE.", "");
        return;
    }
    if (vc == W2('D','A') || vc == W2('O','F')) {
        if (find_item(noun) == IT_COLAR && carrying(IT_COLAR)
            && player_room == R_VILLAGE && !traded) {
            traded = 1;
            item_loc[IT_COLAR] = -3;
            item_loc[IT_CHAVE] = -2;
            add_score(20, 10);
            set_msg("ELA DA A CHAVE!", "");
            sfx_ok();
            return;
        }
        set_msg("NADA ACONTECE.", "");
        return;
    }
    if (vc == W2('F','U') || vc == W2('E','M')) {
        do_escape();
        return;
    }
    if (vc == W2('N','A')) {            /* NADAR / NAVEGAR */
        if (word2(noun) == W2('B','A')) {
            do_escape();
            return;
        }
        if (player_room == R_PIER || player_room == R_BEACH) {
            game_state = 3;
            set_msg("TUBAROES! A AGUA NAO",
                    "PERDOA ESPIOES.");
            return;
        }
        set_msg("NAO HA ONDE NADAR.", "");
        return;
    }
    if (vc == W2('E','S')) {
        if (player_room == R_FALL) {
            game_state = 3;
            set_msg("TARDE DEMAIS...", "");
            return;
        }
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
    draw_scene(R_PIER);
    draw_text_c(86, "ESPIONAGE ISLAND", C_BAD);
    draw_text_c(99, "AVIAO ATINGIDO!", C_TXT);
    draw_text_c(108, "SALTE E INFILTRE-SE!", C_TXT);
    draw_text_c(117, "O SEGREDO DA ILHA!", C_HI);
    draw_text_c(130, "VERBO + SUBSTANTIVO", C_TXT);
    draw_text_c(139, "EX: PEGAR PARAQUEDAS", C_TXT);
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
        draw_scene(R_PIER);
        draw_text_c(86, "MISSAO CUMPRIDA!", C_HI);
        draw_text_c(106, "COM O SEGREDO, DE VOLTA", C_TXT);
        draw_text_c(115, "RUMO AO PORTA-AVIOES!", C_TXT);
        if (scored_mask & (1 << 14))
            draw_text_c(124, "E COM O BINOCULO!", C_HI);
    } else {
        draw_text_c(14, "VOCE MORREU", C_BAD);
        draw_text_c(38, msg1, C_TXT);
        draw_text_c(47, msg2, C_TXT);
        rect(24, 96, 80, 10, C_ROCK);
        rect(44, 86, 40, 10, C_ROCK);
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
