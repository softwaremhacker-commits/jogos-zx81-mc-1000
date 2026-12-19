/*
 * AVENTURAS NA SELVA MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * inspirada nas descricoes publicas do classico brasileiro
 * Aventuras na Selva (Renato Degiovani, 1983, Sinclair ZX81/TK):
 * adventure textual em portugues - apos a queda do aviao,
 * sobreviver na selva, explorar, recolher itens, enfrentar
 * perigos, achar o tesouro e sinalizar o resgate, com parser de
 * verbo+objeto digitado no teclado. Mapa, textos, itens,
 * ilustracoes em blocos e sons sao originais, criados para esta
 * versao; nenhuma ROM foi baixada e nenhum codigo, texto ou arte
 * do original foi copiado. Sequencia 05 do conjunto
 * "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-04:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada, pontuacao espelhada em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada (tick proprio
 *    de 368 Hz). Matriz lida direto pelo AY-3-8910, reg7 reescrito
 *    a cada varredura - aqui a matriz INTEIRA (Y0-Y7 x D0-D5),
 *    pois o parser e digitado letra a letra.
 *  - Duas variantes do mesmo fonte (grade logica 128x192):
 *    fiel monocromatica (-DMONO): RG6/HGR 256x192, porta
 *    0x80 = 0x9E, texto e ilustracoes em branco sobre preto,
 *    como a tela do ZX81/TK.
 *    paralela colorida (padrao): CG6 128x192, 4 cores CSS=0,
 *    porta 0x80 = 0x98: ceu azul, mata verde, texto amarelo e
 *    ilustracoes de blocos da selva por local. SG6 nao foi
 *    usado: com o A/S global da porta 0x80 nao ha mistura de
 *    texto com blocos e caberiam so ~8 linhas de texto.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16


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
    if ((x & 3) == 0 && (w & 3) == 0) {
        for (j = 0; j < h; j++)
            memset((unsigned char *)(0x8000 + (y + j) * 32 + bx0),
                   pat, w >> 2);
        return;
    }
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


static void clear_screen(void)
{
    memset((void *)0x8000, BG_BYTE, 6144);
}

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

/* fonte 3x5 propria, indice direto ASCII-32 */
static const unsigned char font[64][5] = {
    {0,0,0,0,0}, {2,2,2,0,2}, {0,0,0,0,0}, {0,0,0,0,0},
    {3,6,2,3,6}, {5,1,2,4,5}, {0,0,0,0,0}, {0,0,0,0,0},
    {1,2,2,2,1}, {4,2,2,2,4}, {5,2,7,2,5}, {0,2,7,2,0},
    {0,0,0,2,4}, {0,0,7,0,0}, {0,0,0,0,2}, {1,1,2,4,4},
    {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7}, {7,1,3,1,7},
    {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7}, {7,1,2,2,2},
    {7,5,7,5,7}, {7,5,7,1,7}, {0,2,0,2,0}, {0,0,0,0,0},
    {1,2,4,2,1}, {0,7,0,7,0}, {4,2,1,2,4}, {7,1,3,0,2},
    {0,0,0,0,0}, {2,5,7,5,5}, {6,5,6,5,6}, {3,4,4,4,3},
    {6,5,5,5,6}, {7,4,6,4,7}, {7,4,6,4,4}, {3,4,5,5,3},
    {5,5,7,5,5}, {7,2,2,2,7}, {7,1,1,5,2}, {5,5,6,5,5},
    {4,4,4,4,7}, {5,7,7,5,5}, {5,7,7,7,5}, {2,5,5,5,2},
    {6,5,6,4,4}, {2,5,5,6,3}, {6,5,6,5,5}, {3,4,2,1,6},
    {7,2,2,2,2}, {5,5,5,5,7}, {5,5,5,5,2}, {5,5,7,7,5},
    {5,5,2,5,5}, {5,5,2,2,2}, {7,1,2,4,7}, {0,0,0,0,0},
    {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0},
};

static const unsigned int mask_tab[4][8] = {
    {0x0000, 0x0C00, 0x3000, 0x3C00, 0xC000, 0xCC00, 0xF000, 0xFC00},
    {0x0000, 0x0300, 0x0C00, 0x0F00, 0x3000, 0x3300, 0x3C00, 0x3F00},
    {0x0000, 0x00C0, 0x0300, 0x03C0, 0x0C00, 0x0CC0, 0x0F00, 0x0FC0},
    {0x0000, 0x0030, 0x00C0, 0x00F0, 0x0300, 0x0330, 0x03C0, 0x03F0},
};
static void draw_text(int x, int y, const char *s, unsigned char c)
{
    unsigned int pat;
    unsigned char *base;
    int idx = 0;
    const unsigned int *mt;
#ifdef MONO
    pat = c ? 0xFFFFU : 0U;
#else
    pat = (unsigned int)(c & 3) * 0x5555U;
#endif
    if (y < 0 || y >= 188 || x < 0)
        return;
    base = (unsigned char *)(0x8000 + y * 32 + (x >> 2));
    mt = mask_tab[x & 3];
    for (; *s && x < 126; s++, idx++, x += 4) {
        const unsigned char *g = font[(*s - 32) & 63];
        unsigned char *p = base + idx;
        int r;
        for (r = 0; r < 5; r++, p += 32) {
            unsigned int mask = mt[g[r] & 7];
            if (!mask)
                continue;
            p[0] = (unsigned char)((p[0] & ~(mask >> 8)) |
                                   (pat & (mask >> 8)));
            if (mask & 0xFF)
                p[1] = (unsigned char)((p[1] & ~mask) |
                                       (pat & mask));
        }
    }
}

static void draw_text_c(int y, const char *s, unsigned char c)
{
    draw_text((128 - (int)strlen(s) * 4 + 1) / 2, y, s, c);
}

/* linha de texto da grade 32x24 (8 px por linha) */
static void txt_line(int line, const char *s, unsigned char c)
{
    draw_text(2, line * 8 + 1, s, c);
}

static void txt_line_c(int line, const char *s, unsigned char c)
{
    draw_text_c(line * 8 + 1, s, c);
}

static void draw_num(int x, int y, int value, int digits,
                     unsigned char c)
{
    char buf[7];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c);
}

/* numero com sinal explicito, ex.: +08 / -12 */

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

static void ay_init(void)
{
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
}

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(0, period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0, 0);
}

static void sfx2(int a, int b) { beep(a, 10, 3); beep(b, 10, 5); }
#define sfx_confirm() sfx2(192, 128)
#define sfx_bad() beep(500, 10, 6)
#define sfx_tesouro() sfx2(96, 48)
#define sfx_fanfare() sfx2(128, 96)
#define sfx_doom() sfx2(192, 384)

/* ---------------- teclado completo pela matriz do AY ----------
 * Linhas Y0-Y7 (latch ativo baixo no reg14), colunas D0-D5 no
 * reg15, ativo baixo. Mapa derivado da rotina de varredura da
 * ROM (codigo = base[coluna] + linha): letras, espaco (Y4,D3),
 * ENTER (Y3,D3) e DEL (Y5,D3). reg7 reescrito a cada varredura
 * dentro de scan_line. */
static const char keymap[8][7] = {
    "@HPX08", "AIQY19", "BJRZ2:", "CKS\r3;",
    "DLT 4<", "EMU\x7f" "5=", "FNV^6>", "GOW_7?"
};
static unsigned char prev_mask[8];

static int poll_key(void)
{
    int row, col;
    for (row = 0; row < 8; row++) {
        unsigned char mask = (unsigned char)
            (scan_line((unsigned char)~(1 << row)) & 0x3F);
        unsigned char fresh = (unsigned char)(mask & ~prev_mask[row]);
        prev_mask[row] = mask;
        if (fresh)
            for (col = 0; col < 6; col++)
                if (fresh & (1 << col))
                    return (unsigned char)keymap[row][col];
    }
    return 0;
}

static int wait_key(void)
{
    int k;
    while ((k = poll_key()) == 0)
        ;
    return k;
}

/* ---------------- estado do jogo ------------------------------- */
#define NROOM 13
#define NITEM 14
enum { IT_FACAO, IT_CANTIL, IT_MAPA, IT_FRUTA, IT_FOSFORO,
       IT_REMEDIO, IT_LANTERNA, IT_CORDA, IT_ESPELHO, IT_ESTATUA,
       IT_MADEIRA, IT_CHAVE, IT_PEIXE, IT_PILHA };

int room, health, hunger, thirst, score, hi_score;
int game_state;        /* 0 titulo 1 jogo 2 ajuda 3 fim */
int ending_code;       /* 1 resgate+tesouro 2 resgate 3 morreu */
int moves, parser_code, has_treasure, inv_count;
static signed char item_loc[NITEM];   /* sala, -1 mochila, -2 sumiu */
static unsigned char visited[NROOM];
static unsigned char cantil_cheio, cabana_aberta, lanterna_acesa;
static unsigned char jacare_visto, subiu, pescou, cortou;
static char resp[128];
static char cmd_buf[32];
static int cmd_len;

#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)

static void add_score(int n)
{
    score += n;
    *MC_SCOREA = (unsigned char)score;
    *MC_SCOREB = (unsigned char)(score >> 8);
}

static void set_resp(const char *s) { strcpy(resp, s); }
static void fail(const char *s) { set_resp(s); sfx_bad(); }
static void ok(const char *s) { set_resp(s); sfx_confirm(); }

static int carrying(int it) { return item_loc[it] == -1; }

static int count_inv(void)
{
    int i, n = 0;
    for (i = 0; i < NITEM; i++)
        if (item_loc[i] == -1)
            n++;
    inv_count = n;
    has_treasure = carrying(IT_ESTATUA);
    return n;
}

/* ---------------- mundo (textos originais) --------------------- */
/* saidas N,S,L,O (-1 = sem saida); desc em linhas com '|' */
struct room_def {
    const char *name;
    const char *desc;
    signed char ex[4];
    unsigned char scene;
};
static const struct room_def rooms[NROOM] = {
    { "CLAREIRA DO AVIAO",
      "AVIAO CAIDO. SOBREVIVA!",
      { 1, 5, 2, -1 }, 0 },
    { "MATA FECHADA",
      "CIPOS, FRUTAS E RUGIDO LONGE.",
      { 11, 0, 3, -1 }, 1 },
    { "RIO CLARO",
      "RIO LIMPO. PEIXES PULAM.",
      { 3, 10, 8, 0 }, 2 },
    { "MARGEM DE LAMA",
      "PEGADAS. ALGO BRILHA NA RAIZ.",
      { 12, 2, 4, 1 }, 3 },
    { "CABANA ABANDONADA",
      "CABANA EMPOEIRADA.",
      { -1, -1, -1, 3 }, 4 },
    { "TRILHA DE PEDRAS",
      "TRILHA ANTIGA DE PEDRAS.",
      { 0, 6, 10, -1 }, 5 },
    { "BOCA DA CAVERNA",
      "BOCA ESCURA E FRIA.|SEM LUZ, NAO ENTRE.",
      { 5, -1, 7, -1 }, 6 },
    { "FUNDO DA CAVERNA",
      "ALTAR COM ALGO DOURADO.",
      { -1, -1, -1, 6 }, 7 },
    { "CACHOEIRA",
      "POCO GELADO. PEDRAS SOBEM.",
      { 9, -1, -1, 2 }, 8 },
    { "MIRANTE",
      "CEU ABERTO P/ SINALIZAR.",
      { -1, 8, -1, 11 }, 9 },
    { "PANTANO",
      "JACARE GUARDA A PASSAGEM.",
      { 2, -1, -1, 5 }, 10 },
    { "ARVORE GIGANTE",
      "TRONCO ENORME, COPA ALTA.",
      { -1, 1, 9, -1 }, 11 },
    { "POSTO DE PESQUISA",
      "POSTO VAZIO, RADIO MORTO.",
      { -1, 3, -1, -1 }, 12 }
};

struct item_def {
    const char *name;
    const char *desc;
    signed char start;
};
static const struct item_def items[NITEM] = {
    { "FACAO", "CORTA GALHOS E CIPOS.", 0 },
    { "CANTIL", "ENCHA NO RIO.", 0 },
    { "MAPA", "USE MAPA P/ DICAS.", 0 },
    { "FRUTA", "BOA DE COMER.", 1 },
    { "FOSFORO", "ACENDE FOGUEIRA.", 4 },
    { "REMEDIO", "RECUPERA A SAUDE.", 4 },
    { "LANTERNA", "PRECISA DE PILHA.", 12 },
    { "CORDA", "CORDA FORTE.", 5 },
    { "ESPELHO", "P/ SINALIZAR.", 11 },
    { "ESTATUA", "ESTATUA DE OURO MACICO!", 7 },
    { "MADEIRA", "P/ FOGUEIRA.", -2 },
    { "CHAVE", "ABRE ALGO.", 3 },
    { "PEIXE", "COMA LOGO.", -2 },
    { "PILHA", "COM CARGA.", 4 }
};

/* ---------------- ilustracoes em blocos ------------------------ */
/* cores logicas: 0 fundo/agua 1 mata 2 sol/texto 3 tronco/pedra */
static const unsigned char scene_col[4] = {
    C_BG, C_HI, C_TXT, C_BAD
};
/* retangulos x,y,larg,alt,cor relativos ao topo da faixa;
 * entrada toda zerada encerra a cena */
static const unsigned char scene_tab[] = {
    /* 0 aviao */ 34,24,52,9,2, 78,18,10,8,3, 48,32,22,4,3,
        40,26,5,4,0, 50,26,5,4,0, 60,26,5,4,0, 0,0,0,0,0,
    /* 1 mata */ 46,24,3,3,3, 90,20,3,3,3, 0,0,0,0,0,
    /* 2 rio */ 0,34,128,10,0, 10,37,18,2,2, 70,40,24,2,2, 0,0,0,0,0,
    /* 3 lama */ 0,34,128,10,3, 30,37,6,3,0, 48,40,6,3,0,
        66,37,6,3,0, 84,40,6,3,0, 0,0,0,0,0,
    /* 4 cabana */ 40,14,48,22,3, 34,8,60,7,3, 58,22,12,14,0,
        45,18,8,7,2, 76,18,8,7,2, 0,0,0,0,0,
    /* 5 trilha */ 24,33,16,5,2, 48,30,16,5,2, 72,27,16,5,2, 0,0,0,0,0,
    /* 6 caverna */ 28,6,72,38,3, 46,16,36,28,0, 46,16,36,5,3, 0,0,0,0,0,
    /* 7 fundo */ 28,6,72,38,3, 46,16,36,28,0, 58,24,12,12,2,
        61,18,6,6,2, 54,33,20,3,3, 0,0,0,0,0,
    /* 8 cachoeira */ 0,34,128,10,0, 52,8,24,30,2, 58,8,3,30,0,
        68,8,3,30,0, 44,4,40,6,3, 0,0,0,0,0,
    /* 9 mirante */ 38,18,52,18,1, 48,10,32,9,1, 58,2,12,9,1,
        60,0,3,4,2, 63,0,9,4,3, 0,0,0,0,0,
    /* 10 pantano */ 0,34,128,10,0, 44,32,34,5,1, 74,30,4,4,2,
        80,30,4,4,2, 36,33,9,3,1, 0,0,0,0,0,
    /* 11 arvore */ 56,6,16,30,3, 30,0,68,12,1, 40,10,48,8,1,
        48,14,4,4,2, 76,18,4,4,2, 0,0,0,0,0,
    /* 12 posto */ 40,14,48,22,3, 34,8,60,7,3, 58,22,12,14,0,
        45,18,8,7,2, 76,18,8,7,2, 96,2,2,14,2, 88,2,18,2,2, 0,0,0,0,0
};
static const unsigned int scene_off[13] = {
    0, 35, 50, 70, 100, 130, 150, 170, 200, 230, 260, 290, 320
};

static void tree(int x, int ground, int h)
{
    rect(x + 3, ground - h, 3, h, C_BAD);
    rect(x - 2, ground - h - 8, 13, 6, C_HI);
    rect(x + 1, ground - h - 14, 7, 7, C_HI);
}

static void draw_scene(int scene, int top, int height)
{
    const unsigned char *p = scene_tab + scene_off[scene];
    int ground = top + height - 8;
    rect(0, top, 128, height, C_BG);
    rect(104, top + 3, 10, 10, C_TXT);          /* sol */
    rect(8, top + 4, 22, 4, C_TXT);             /* nuvens */
    rect(48, top + 7, 18, 3, C_TXT);
    rect(0, ground - 6, 128, 14, C_HI);         /* mata e chao */
    tree(6, ground, 18);
    tree(112, ground, 20);
    if (scene == 1) {
        tree(34, ground, 22);
        tree(58, ground, 16);
        tree(82, ground, 24);
    }
    while (p[2]) {
        rect(p[0], top + p[1] * height / 44, p[2],
             p[3] * height / 44 + 1, scene_col[p[4]]);
        p += 5;
    }
}

/* ---------------- tela do jogo --------------------------------- */
static void draw_split(int line, const char *s, int maxlines,
                       unsigned char c)
{
    char buf[34];
    int i, n;
    while (*s && maxlines-- > 0) {
        n = 0;
        while (s[n] && s[n] != '|' && n < 31)
            n++;
        for (i = 0; i < n; i++)
            buf[i] = s[i];
        buf[n] = 0;
        if (n)
            txt_line(line, buf, c);
        line++;
        s += n;
        if (*s == '|')
            s++;
    }
}

static void draw_prompt(void)
{
    rect(0, 22 * 8, 128, 8, C_BG);
    draw_text(2, 22 * 8 + 1, ">", C_HI);
    draw_text(10, 22 * 8 + 1, cmd_buf, C_TXT);
    draw_text(10 + cmd_len * 4, 22 * 8 + 1, "_", C_HI);
}

static void stat(int x, const char *label, int value)
{
    draw_text(x, 19 * 8 + 1, label, C_TXT);
    draw_num(x + 24, 19 * 8 + 1, value, 3,
             value <= 25 ? C_BAD : C_TXT);
}

static void render(void)
{
    int i, x, line;
    char buf[40];
    clear_screen();
    rect(0, 0, 128, 9, C_PANEL);
    draw_text(2, 2, "AVENTURAS NA SELVA", C_HDR);
    draw_text(92, 2, "PTS", C_HDR);
    draw_num(110, 2, score, 4, C_HDR);
    draw_scene(rooms[room].scene, 9, 44);
    txt_line(7, rooms[room].name, C_HI);
    draw_split(8, rooms[room].desc, 3, C_TXT);
    strcpy(buf, "SAIDAS:");
    if (rooms[room].ex[0] >= 0) strcat(buf, " NORTE");
    if (rooms[room].ex[1] >= 0) strcat(buf, " SUL");
    if (rooms[room].ex[2] >= 0) strcat(buf, " LESTE");
    if (rooms[room].ex[3] >= 0) strcat(buf, " OESTE");
    txt_line(11, buf, C_HI);
    x = 26; line = 12;
    draw_text(2, line * 8 + 1, "AQUI:", C_TXT);
    for (i = 0; i < NITEM; i++) {
        int w;
        if (item_loc[i] != room)
            continue;
        w = (int)strlen(items[i].name) * 4 + 4;
        if (x + w > 126 && line < 13) {
            line++;
            x = 2;
        }
        draw_text(x, line * 8 + 1, items[i].name, C_TXT);
        x += w;
    }
    if (x == 26)
        draw_text(x, 12 * 8 + 1, "NADA", C_TXT);
    draw_split(14, resp, 3, C_TXT);
    rect(0, 17 * 8 + 4, 128, 1, C_HI);
    stat(2, "SAUDE", health);
    stat(46, "FOME ", hunger);
    stat(86, "SEDE ", thirst);
    draw_text(2, 20 * 8 + 1, "MOCHILA", C_TXT);
    draw_num(34, 20 * 8 + 1, count_inv(), 1, C_TXT);
    draw_text(42, 20 * 8 + 1, "/7 AJUDA=COMANDOS", C_HI);
    cmd_buf[0] = 0;
    cmd_len = 0;
    draw_prompt();
    txt_line(23, "VERBO+OBJETO + ENTER", C_HI);
}

/* ---------------- parser --------------------------------------- */
enum { V_NONE, V_IR, V_PEGAR, V_SOTAR, V_USAR, V_EXAMINAR, V_INV,
       V_COMER, V_BEBER, V_ENCHER, V_ACENDER, V_CORTAR, V_SUBIR,
       V_ABRIR, V_AJUDA, V_ESPERAR, V_PESCAR, V_SINAL, V_PONTOS };
struct verb_def { const char *word; unsigned char id; };
static const struct verb_def verbs[] = {
    { "IR", V_IR }, { "PEGAR", V_PEGAR }, { "SOLTAR", V_SOTAR },
{ "USAR", V_USAR },
    { "EXAMINAR", V_EXAMINAR }, { "OLHAR", V_EXAMINAR },
    { "INVENTARIO", V_INV }, { "COMER", V_COMER },
    { "BEBER", V_BEBER }, { "ENCHER", V_ENCHER },
    { "ACENDER", V_ACENDER }, { "CORTAR", V_CORTAR },
    { "SUBIR", V_SUBIR },
    { "ABRIR", V_ABRIR }, { "AJUDA", V_AJUDA },
    { "ESPERAR", V_ESPERAR }, { "PESCAR", V_PESCAR },
    { "SINALIZAR", V_SINAL }, { "PONTOS", V_PONTOS },
    { 0, 0 }
};

static int word_match(const char *word, const char *typed)
{
    int n = (int)strlen(typed);
    return strncmp(word, typed, n < 3 ? n + 1 : n) == 0;
}

static int find_item(const char *noun)
{
    int i;
    if (!noun[0])
        return -1;
    if (word_match("GALHOS", noun))
        return IT_MADEIRA;
    if (word_match("TESOURO", noun))
        return IT_ESTATUA;
    for (i = 0; i < NITEM; i++)
        if (word_match(items[i].name, noun))
            return i;
    return -1;
}

static int parse_dir(const char *w)
{
    if (!strcmp(w, "N") || word_match("NORTE", w)) return 0;
    if (!strcmp(w, "S") || word_match("SUL", w)) return 1;
    if (!strcmp(w, "L") || word_match("LESTE", w)) return 2;
    if (!strcmp(w, "O") || word_match("OESTE", w)) return 3;
    return -1;
}

static int clamp100(int v)
{
    return v < 0 ? 0 : v > 100 ? 100 : v;
}

static void tick_stats(int extra)
{
    thirst = clamp100(thirst - 2 - extra);
    hunger = clamp100(hunger - 1 - extra);
    if (!thirst || !hunger)
        health = clamp100(health - 6);
    if (health <= 0)
        ending_code = 3;
}

static void resp_item(const char *pre, int it, const char *post)
{
    strcpy(resp, pre);
    strcat(resp, items[it].name);
    strcat(resp, post);
}

static void do_move(int dir)
{
    int dest = rooms[room].ex[dir];
    if (dest < 0) {
        fail("SEM CAMINHO PARA ESSE LADO.");
        return;
    }
    if (dest == 4 && !cabana_aberta) {
        fail("CABANA TRANCADA. ACHE A CHAVE.");
        return;
    }
    if (dest == 7 && !lanterna_acesa) {
        health = clamp100(health - 5);
        fail("ESCURO! TROPECA E VOLTA.|LANTERNA COM PILHA!");
        tick_stats(0);
        return;
    }
    room = dest;
    moves++;
    tick_stats(2);
    if (!visited[room]) {
        visited[room] = 1;
        add_score(10);
    }
    if (room == 10 && !jacare_visto) {
        jacare_visto = 1;
        if (carrying(IT_FACAO)) {
            set_resp("JACARE RECUA DO FACAO. UFA!");
            add_score(25);
        } else {
            health = clamp100(health - 15);
            fail("JACARE MORDE SUA PERNA!");
        }
    } else if (moves == 18) {
        health = clamp100(health - 5);
        set_resp("MOSQUITOS! SAUDE -5.");
    } else if (thirst <= 20)
        set_resp("SEDE! BEBA AGUA.");
    else if (hunger <= 20)
        set_resp("FOME! COMA ALGO.");
    else
        set_resp("SEGUE PELA SELVA.");
}

static void do_win(void)
{
    if (carrying(IT_ESTATUA)) {
        ending_code = 1;
        add_score(300 + health);
    } else {
        ending_code = 2;
        add_score(200 + health / 2);
    }
}

static void execute(const char *verb, const char *noun)
{
    int i, it, dir;
    parser_code = V_NONE;
    dir = parse_dir(verb);
    if (dir >= 0) {
        parser_code = V_IR;
        do_move(dir);
        return;
    }
    for (i = 0; verbs[i].word; i++)
        if (word_match(verbs[i].word, verb)) {
            parser_code = verbs[i].id;
            break;
        }
    if (!parser_code) {
        fail("NAO ENTENDI. AJUDA?");
        return;
    }
    it = find_item(noun);
    switch (parser_code) {
    case V_IR:
        dir = parse_dir(noun);
        if (dir < 0)
            set_resp("IR PARA ONDE?");
        else
            do_move(dir);
        return;
    case V_INV: {
        int n = 0;
        strcpy(resp, "MOCHILA:");
        for (i = 0; i < NITEM; i++)
            if (carrying(i)) {
                strcat(resp, n && n % 2 == 0 ? "|" :
                       n ? ", " : " ");
                strcat(resp, items[i].name);
                n++;
            }
        if (!n)
            strcat(resp, " VAZIA.");
        break;
    }
    case V_PONTOS:
        set_resp("ESTATUA DE OURO + MIRANTE.");
        break;
    case V_PEGAR:
        if (it < 0)
            set_resp("PEGAR O QUE?");
        else if (carrying(it))
            resp_item("VOCE JA TEM ", it, ".");
        else if (item_loc[it] != room)
            resp_item("NAO VEJO ", it, " AQUI.");
        else if (count_inv() >= 7)
            fail("MOCHILA CHEIA!");
        else {
            item_loc[it] = -1;
            resp_item("VOCE PEGOU ", it, ".");
            if (it == IT_ESTATUA) {
                add_score(150);
                strcat(resp, "|TESOURO SEU! AO MIRANTE!");
                sfx_tesouro();
            } else if (it == IT_CHAVE || it == IT_LANTERNA ||
                       it == IT_FOSFORO || it == IT_ESPELHO) {
                add_score(25);
                sfx_confirm();
            }
        }
        break;
    case V_SOTAR:
        if (it < 0 || !carrying(it))
            set_resp("NAO TEM ISSO.");
        else {
            item_loc[it] = (signed char)room;
            if (it == IT_LANTERNA)
                lanterna_acesa = 0;
            resp_item("VOCE SOLTOU ", it, ".");
        }
        break;
    case V_EXAMINAR:
        if (it >= 0 && (carrying(it) || item_loc[it] == room))
            set_resp(items[it].desc);
        else if (word_match("PEGADAS", noun) && room == 3)
            set_resp("PEGADAS P/ CABANA. CHAVE NA RAIZ.");
        else if (word_match("PORTA", noun))
            set_resp(cabana_aberta ? "A PORTA ESTA ABERTA." :
                     "TRANCADA. FALTA CHAVE.");
        else if (word_match("RADIO", noun) && room == 12)
            set_resp("RADIO MORTO. SINAL VISUAL!");
        else
            set_resp("NADA ESPECIAL.");
        break;
    case V_ABRIR:
        if (room == 3 || room == 4) {
            if (cabana_aberta)
                set_resp("JA ESTA ABERTA.");
            else if (carrying(IT_CHAVE)) {
                cabana_aberta = 1;
                add_score(50);
                ok("CABANA ABERTA: LESTE.");
            } else
                set_resp("TRANCADA. ACHE A CHAVE.");
        } else
            set_resp("SEM PORTA AQUI.");
        break;
    case V_COMER:
        if ((it == IT_FRUTA || it == IT_PEIXE) && carrying(it)) {
            item_loc[it] = -2;
            hunger = clamp100(hunger + 45);
            health = clamp100(health + 5);
            resp_item("VOCE COMEU ", it, ".|FOME ALIVIADA!");
            sfx_confirm();
        } else
            set_resp("COMER FRUTA/PEIXE DA MOCHILA.");
        break;
    case V_BEBER:
        if (room == 2 || room == 8) {
            thirst = 100;
            set_resp("SEDE MORTA!");
        } else if (carrying(IT_CANTIL) && cantil_cheio) {
            cantil_cheio = 0;
            thirst = clamp100(thirst + 55);
            set_resp("BEBE DO CANTIL. ESVAZIOU.");
        } else
            set_resp("SEM AGUA. ENCHA O CANTIL.");
        break;
    case V_ENCHER:
        if ((room == 2 || room == 8) && carrying(IT_CANTIL)) {
            cantil_cheio = 1;
            ok("CANTIL CHEIO.");
        } else
            set_resp("ENCHER SO NO RIO/CACHOEIRA.");
        break;
    case V_CORTAR:
        if ((room == 1 || room == 11) && carrying(IT_FACAO)) {
            if (carrying(IT_MADEIRA))
                set_resp("JA TEM MADEIRA.");
            else if (count_inv() >= 7)
                set_resp("MOCHILA CHEIA.");
            else {
                item_loc[IT_MADEIRA] = -1;
                if (!cortou) { cortou = 1; add_score(25); }
                ok("MADEIRA NA MOCHILA.");
            }
        } else
            set_resp("PEDE FACAO E MATA/ARVORE.");
        break;
    case V_PESCAR:
        if (room == 2 || room == 8) {
            if (carrying(IT_PEIXE) || count_inv() >= 7)
                set_resp("SEM ESPACO P/ PEIXE.");
            else {
                item_loc[IT_PEIXE] = -1;
                if (!pescou) { pescou = 1; add_score(25); }
                ok("UM PEIXE!");
            }
        } else
            set_resp("PESCAR NO RIO/CACHOEIRA.");
        break;
    case V_SUBIR:
        if (room == 11) {
            if (!subiu) { subiu = 1; add_score(25); }
            set_resp("MIRANTE A LESTE. ESPELHO NO NINHO.");
        } else if (room == 8) {
            do_move(0);
            return;
        } else
            set_resp("NADA P/ SUBIR AQUI.");
        break;
    case V_ESPERAR:
        set_resp("O TEMPO PASSA.");
        break;
    case V_ACENDER:
        if (it == IT_LANTERNA) {
            if (carrying(IT_LANTERNA) && carrying(IT_PILHA)) {
                if (!lanterna_acesa)
                    add_score(25);
                lanterna_acesa = 1;
                ok("LANTERNA ACESA! A CAVERNA!");
            } else
                set_resp("FALTA LANTERNA OU PILHA.");
        } else if (word_match("FOGUEIRA", noun) || it == IT_MADEIRA) {
            if (room != 9)
                set_resp("FOGUEIRA SO NO MIRANTE.");
            else if (carrying(IT_FOSFORO) && carrying(IT_MADEIRA)) {
                set_resp("FOGUEIRA ALTA! AVIAO RESPONDE!");
                do_win();
                return;
            } else
                set_resp("FALTA FOSFORO OU MADEIRA.");
        } else
            set_resp("ACENDER O QUE?");
        break;
    case V_SINAL:
        if (room == 9 && carrying(IT_ESPELHO)) {
            set_resp("FLASHES AO CEU! RESGATE!");
            do_win();
            return;
        }
        set_resp("PEDE ESPELHO E MIRANTE.");
        break;
    case V_USAR:
        if (it == IT_MAPA && carrying(it))
            set_resp("MAPA: CABANA LESTE DA LAMA,|MIRANTE NA CACHOEIRA.");
        else if (it == IT_REMEDIO && carrying(it)) {
            item_loc[it] = -2;
            health = clamp100(health + 30);
            ok("SAUDE +30.");
        } else if (it == IT_ESPELHO && carrying(it)) {
            if (room == 9) {
                set_resp("FLASHES AO CEU! RESGATE!");
                do_win();
                return;
            }
            set_resp("USE O ESPELHO NO MIRANTE.");
        } else if (it == IT_LANTERNA && carrying(it)) {
            if (carrying(IT_PILHA)) {
                lanterna_acesa = 1;
                ok("LANTERNA ACESA.");
            } else
                set_resp("LANTERNA SEM PILHA.");
        } else if (it == IT_CORDA && carrying(it) && room == 10)
            set_resp("CRUZA O PANTANO SEGURO.");
        else if (it >= 0 && carrying(it))
            resp_item("USAR ", it, " AQUI NAO|RESOLVE. OUTRO LUGAR?");
        else
            set_resp("USAR O QUE?");
        break;
    default:
        set_resp("NAO FUNCIONA AQUI.");
        break;
    }
    tick_stats(0);
    count_inv();
}

static void parse_and_execute(void)
{
    char verb[16], noun[20];
    int i = 0, j = 0;
    while (cmd_buf[i] == ' ')
        i++;
    while (cmd_buf[i] && cmd_buf[i] != ' ' && j < 15)
        verb[j++] = cmd_buf[i++];
    verb[j] = 0;
    while (cmd_buf[i] == ' ')
        i++;
    j = 0;
    while (cmd_buf[i] && cmd_buf[i] != ' ' && j < 19)
        noun[j++] = cmd_buf[i++];
    noun[j] = 0;
    if (!verb[0])
        set_resp("PEGAR FACAO, IR NORTE, AJUDA.");
    else
        execute(verb, noun);
}

/* ---------------- telas ---------------------------------------- */
static void title_screen(void)
{
    game_state = 0;
    clear_screen();
    draw_scene(1, 0, 62);
    rect(0, 62, 128, 3, C_HI);
    rect(14, 68, 100, 22, C_PANEL);
    draw_text_c(72, "AVENTURAS NA SELVA", C_HDR);
    draw_split(13,
        "ACHE O TESOURO E SINALIZE|O RESGATE!|"
        "VERBO+OBJETO: PEGAR FACAO",
        8, C_TXT);
    txt_line_c(21, "ENTER: COMECAR", C_HI);
    if (hi_score) {
        draw_text(40, 22 * 8 + 1, "RECORDE", C_TXT);
        draw_num(72, 22 * 8 + 1, hi_score, 4, C_TXT);
    }
    txt_line_c(23, "DR. MARCELO COELHO SILVA", C_TXT);
    for (;;) {
        int k = wait_key();
        if (k == '\r' || k == 'M' || k == ' ' || k == '9')
            break;
    }
    sfx_confirm();
}

static void help_screen(void)
{
    game_state = 2;
    clear_screen();
    rect(0, 0, 128, 9, C_PANEL);
    draw_text_c(2, "COMANDOS", C_HDR);
    draw_split(2,
        "N S L O / IR NORTE||"
        "PEGAR SOLTAR EXAMINAR USAR|INVENTARIO COMER BEBER|"
        "ENCHER PESCAR CORTAR GALHOS|ABRIR PORTA SUBIR ARVORE|"
        "ESPERAR ACENDER LANTERNA|ACENDER FOGUEIRA|"
        "SINALIZAR PONTOS||SAUDE, FOME E SEDE IMPORTAM.|"
        "MOCHILA: 7 OBJETOS.",
        20, C_TXT);
    txt_line_c(22, "ENTER: VOLTAR", C_HI);
    for (;;) {
        int k = wait_key();
        if (k == '\r' || k == 'M' || k == ' ')
            break;
    }
    game_state = 1;
}

static void end_screen(void)
{
    game_state = 3;
    if (score > hi_score)
        hi_score = score;
    clear_screen();
    draw_scene(ending_code == 3 ? 10 : 9, 0, 56);
    rect(0, 56, 128, 3, C_HI);
    rect(14, 62, 100, 14, C_PANEL);
    draw_text_c(66, ending_code == 3 ? "FIM DA LINHA" : "RESGATADO!", C_HDR);
    draw_split(10,
        ending_code == 1 ? "COM A ESTATUA DE OURO!" :
        ending_code == 2 ? "SAIU VIVO, SEM O TESOURO." :
                           "A SELVA VENCEU.",
        2, C_TXT);
    draw_text(28, 13 * 8 + 1, "PONTUACAO", C_TXT);
    draw_num(68, 13 * 8 + 1, score, 4, C_TXT);
    draw_text(28, 14 * 8 + 1, "MOVIMENTOS", C_TXT);
    draw_num(72, 14 * 8 + 1, moves, 3, C_TXT);
    draw_text(28, 15 * 8 + 1, "RECORDE", C_TXT);
    draw_num(60, 15 * 8 + 1, hi_score, 4, C_TXT);
    draw_split(18, "PREPARADO PELO DR. MARCELO|COELHO SILVA, ADVOGADO|OAB-ES 28266",
               3, C_TXT);
    txt_line_c(22, "ENTER: DE NOVO", C_HI);
    if (ending_code == 3)
        sfx_doom();
    else
        sfx_fanfare();
    for (;;) {
        int k = wait_key();
        if (k == '\r' || k == 'M' || k == ' ' || k == '9')
            break;
    }
}

static void new_game(void)
{
    int i;
    room = 0;
    health = 100; hunger = 90; thirst = 85;
    score = 0; moves = 0; ending_code = 0; parser_code = 0;
    cantil_cheio = cabana_aberta = lanterna_acesa = 0;
    jacare_visto = subiu = pescou = cortou = 0;
    for (i = 0; i < NITEM; i++)
        item_loc[i] = items[i].start;
    for (i = 0; i < NROOM; i++)
        visited[i] = 0;
    visited[0] = 1;
    set_resp("PEGUE E EXPLORE. AJUDA?");
    add_score(0);
    count_inv();
}

static void play_game(void)
{
    new_game();
    game_state = 1;
    render();
    while (!ending_code) {
        int k = poll_key();
        if (!k)
            continue;
        if (k == '\r') {
            if (!strcmp(cmd_buf, "AJUDA")) {
                help_screen();
                set_resp("DE VOLTA A SELVA.");
            } else
                parse_and_execute();
            if (!ending_code)
                render();
        } else if (k == 0x7f) {
            if (cmd_len > 0) {
                cmd_buf[--cmd_len] = 0;
                draw_prompt();
            }
        } else if ((k >= 'A' && k <= 'Z') || k == ' ') {
            if (cmd_len < 28) {
                cmd_buf[cmd_len++] = (char)k;
                cmd_buf[cmd_len] = 0;
                draw_prompt();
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
    memset((void *)page, 0xFF, 256);
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    memset((void *)MC_RECORD, 0, 16);
    memset((void *)MC_KEY0, 0xFF, 4);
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
    int i;
    hi_score = 0;
    for (i = 0; i < 8; i++)
        prev_mask[i] = 0;
    __asm__("\tdi\n");
    gaming_mode_init();
#ifdef MONO
    z80_outp(0x80, 0x9E);           /* RG6/HGR 256x192, CSS=1 */
#else
    z80_outp(0x80, 0x98);           /* CG6 128x192, CSS=0 */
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
