/*
 * CAVERNAS DE MARTE MC-1000 - conversao homebrew p/ o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir da descricao publica do adventure brasileiro
 * "Cavernas de Marte" (Ciberne Software, 1985, Sinclair ZX81/TK):
 * adventure textual de ficcao cientifica em que o explorador
 * desce as cavernas marcianas com oxigenio limitado, recolhe
 * itens e tesouros, enfrenta criaturas e tenta escapar de volta
 * a nave com a tecnologia perdida. Mapa (12 salas), textos,
 * parser em portugues, desenhos em blocos e sons sao originais,
 * criados para esta versao; nenhuma ROM foi baixada e nenhum
 * codigo, texto, desenho ou som do original foi copiado.
 * Sequencia 05 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-04: modo de jogo do
 * MC-1000 (fita principal -subtype=gaming/TLOAD, pagina de
 * variaveis 0x0100 reinicializada, pontuacao espelhada, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz) e matriz do teclado
 * lida direto pelo AY-3-8910 com reg7 reescrito a cada varredura
 * (8 linhas x 6 colunas; o parser e digitado tecla a tecla,
 * ENTER confirma, DEL apaga - adventure textual e jogo de
 * teclado, sem joystick). Duas variantes do mesmo fonte:
 * fiel monocromatica (-DMONO) RG6/HGR 256x192, porta 0x80=0x9E,
 * caverna em blocos brancos sobre preto, como o ZX81; paralela
 * colorida CG6 128x192, porta 0x80=0x98, fundo azul, texto
 * amarelo, paredes em blocos vermelhos, cristais amarelos,
 * criaturas e rio verdes. SG6 nao foi usado: com o A/S global
 * da porta 0x80 nao ha mistura de texto com blocos e as letras
 * de bloco caberiam so 8 linhas, pouco para um adventure.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

typedef unsigned char uchar;

#if defined(MONO)
#define C_BG 0
#define C_TXT 1
#define C_HI 1
#define C_BAD 1
#define C_WALL 1
#define C_CRYST 1
#define C_CREAT 1
#define C_HDR 0
#define C_PANEL 1
#define BG_BYTE 0x00
#else
#define C_BG 2
#define C_TXT 1
#define C_HI 0
#define C_BAD 3
#define C_WALL 3
#define C_CRYST 1
#define C_CREAT 0
#define C_HDR 1
#define C_PANEL 3
#define BG_BYTE 0xAA
#endif

/* ---------------- desenho (grade logica 128x192) --------------- */

static void plot(uchar x, uchar y, uchar c)
{
    uchar *p;
    uchar shift;
    if (x >= 128 || y >= 192)
        return;
    p = (uchar *)(0x8000 + y * 32 + (x >> 2));
    shift = 6 - (x & 3) * 2;
#ifdef MONO
    if (c)
        *p |= (3 << shift);
    else
        *p &= ~(3 << shift);
#else
    *p = (*p & ~(3 << shift)) | ((c & 3) << shift);
#endif
}

/* retangulo byte a byte (plot pixel a pixel era lento demais
 * para redesenhar a tela a cada comando) */
static void rect(uchar x, uchar y, uchar w, uchar h, uchar c)
{
    uchar bx0, bx1, j, bx, pat, m0, m1;
    if (!w || !h)
        return;
#ifdef MONO
    pat = c ? 0xFF : 0x00;
#else
    pat = c * 0x55;
#endif
    bx0 = x >> 2;
    bx1 = (x + w - 1) >> 2;
    m0 = 0xFF >> ((x & 3) * 2);
    m1 = 0xFF << (6 - ((x + w - 1) & 3) * 2);
    for (j = 0; j < h; j++) {
        uchar *p = (uchar *)(0x8000 + (y + j) * 32);
        if (bx0 == bx1) {
            uchar m = m0 & m1;
            p[bx0] = (p[bx0] & ~m) | (pat & m);
        } else {
            p[bx0] = (p[bx0] & ~m0) | (pat & m0);
            for (bx = bx0 + 1; bx < bx1; bx++)
                p[bx] = pat;
            p[bx1] = (p[bx1] & ~m1) | (pat & m1);
        }
    }
}

static void frame_rect(uchar x, uchar y, uchar w, uchar h, uchar c)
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

/* fonte 3x5 propria do conjunto: espaco, 0-9, A-Z, pontuacao */
static const uchar font[][5] = {
    {0,0,0,0,0},
    {7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,3,1,7},{5,5,7,1,1},
    {7,4,7,1,7},{7,4,7,5,7},{7,1,2,2,2},{7,5,7,5,7},{7,5,7,1,7},
    {2,5,7,5,5},{6,5,6,5,6},{3,4,4,4,3},{6,5,5,5,6},{7,4,6,4,7},
    {7,4,6,4,4},{3,4,5,5,3},{5,5,7,5,5},{7,2,2,2,7},{7,1,1,5,2},
    {5,5,6,5,5},{4,4,4,4,7},{5,7,7,5,5},{5,7,7,7,5},{2,5,5,5,2},
    {6,5,6,4,4},{2,5,5,6,3},{6,5,6,5,5},{3,4,2,1,6},{7,2,2,2,2},
    {5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},{5,5,2,2,2},
    {7,1,2,4,7},
    {0,0,7,0,0},{2,2,2,0,2},{0,2,0,2,0},{3,6,2,3,6},{5,2,7,2,5},
    {0,2,7,2,0},{0,0,0,0,2},{0,0,0,2,4},{7,1,3,0,2},{1,1,2,4,4},
    {5,1,2,4,5},{1,2,2,2,1},{4,2,2,2,4},{4,2,1,2,4},{1,2,4,2,1},
    {0,7,0,7,0}
};

static const uchar *glyph_for(char ch)
{
    static const char punct[] = "-!:$*+.,?/%()><=";
    uchar i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

static void draw_text(uchar x, uchar y, const char *s, uchar c,
                      uchar scale)
{
    uchar r, col;
    const uchar *g;
    if (scale == 1) {
        /* caminho rapido: mascara de 16 bits por linha do glifo,
         * escrita direta na VRAM (texto e a tela inteira aqui) */
        unsigned int pat;
#ifdef MONO
        pat = c ? 0xFFFFU : 0U;
#else
        pat = c * 0x5555U;
#endif
        for (; *s; s++) {
            uchar bx, off;
            g = glyph_for(*s);
            if (x < 126 && y < 188) {
                bx = x >> 2;
                off = x & 3;
                for (r = 0; r < 5; r++) {
                    unsigned int mask = 0;
                    uchar *p;
                    for (col = 0; col < 3; col++)
                        if (g[r] & (4 >> col))
                            mask |= 3U << (14 - (off + col) * 2);
                    if (!mask)
                        continue;
                    p = (uchar *)(0x8000 + (y + r) * 32 + bx);
                    p[0] = (p[0] & ~(mask >> 8))
                           | (pat & (mask >> 8));
                    if (mask & 0xFF)
                        p[1] = (p[1] & ~mask) | (pat & mask);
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
                if (g[r] & (4 >> col))
                    rect(x + col * scale, y + r * scale,
                         scale, scale, c);
        x += 4 * scale;
    }
}

static void draw_text_c(uchar y, const char *s, uchar c, uchar scale)
{
    draw_text((128 - (uchar)strlen(s) * 4 * scale + scale) / 2,
              y, s, c, scale);
}

static void txt_c(uchar line, const char *s, uchar c)
{
    draw_text_c(line * 8 + 1, s, c, 1);
}

static void draw_num(uchar x, uchar y, int value, uchar digits,
                     uchar c)
{
    char buf[7];
    uchar i;
    if (value < 0)
        value = 0;
    for (i = digits; i-- > 0; ) {
        buf[i] = '0' + value % 10;
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c, 1);
}

/* ---------------- teclado: matriz completa pelo AY -------------
 * Linha Y0-Y7 no reg14 (ativo baixo), colunas bits 0-5 do reg15.
 * Colunas: 0=@ABCDEFG 1=HIJKLMNO 2=PQRSTUVW
 * 3=XYZ[ENTER][ESPACO][DEL]^_ 4=01234567 5=89:;,-./ */
#define AY_MIXER 0x5C

static uchar scan_line(uchar latch)
{
    z80_outp(0x20, 7);
    z80_outp(0x60, AY_MIXER);
    z80_outp(0x20, 14);
    z80_outp(0x60, latch);
    z80_outp(0x20, 15);
    return ~z80_inp(0x40);
}

static const char col_chars[] =
    "@ABCDEFG" "HIJKLMNO" "PQRSTUVW"
    "XYZ[\\]^_" "01234567" "89:;,-./";
static uchar prev_rows[8];
int keys_seen;                     /* linhas varridas (mascara) */

/* tecla nova deste quadro, ou 0 (ENTER='\r', DEL=0x7F) */
static int scan_key(void)
{
    uchar row, col;
    for (row = 0; row < 8; row++) {
        uchar bits = scan_line(~(1 << row)) & 0x3F;
        uchar fresh = bits & ~prev_rows[row];
        keys_seen |= 1 << row;
        prev_rows[row] = bits;
        if (fresh)
            for (col = 0; col < 6; col++)
                if (fresh & (1 << col)) {
                    char ch = col_chars[col * 8 + row];
                    if (ch == '[') return '\r';
                    if (ch == '\\') return ' ';
                    if (ch == ']') return 0x7F;
                    return ch;
                }
    }
    return 0;
}

static int any_key(void)
{
    uchar row;
    for (row = 0; row < 8; row++)
        if (scan_line(~(1 << row)) & 0x3F)
            return 1;
    return 0;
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

static void ay_write(uchar reg, uchar val)
{
    z80_outp(0x20, reg);
    z80_outp(0x60, val);
}

static void beep(int period, uchar vol, uchar frames)
{
    uchar i;
    ay_write(0, period & 0xFF);
    ay_write(1, (period >> 8) & 0x0F);
    ay_write(8, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_write(8, 0);
}

static void beep_seq(const uchar *seq, uchar n)
{
    uchar i;
    for (i = 0; i < n; i += 2) {
        if (seq[i] == 0) {              /* ruido */
            ay_write(6, 12);
            ay_write(10, 8);
            beep(764, 9, seq[i + 1]);
            ay_write(10, 0);
        } else
            beep(seq[i] * 4, 10, seq[i + 1]);
    }
}
static const uchar seq_ok[] = { 48, 3, 32, 4 };
static const uchar seq_pick[] = { 32, 2, 24, 2, 16, 4 };
static const uchar seq_fanfare[] = { 64, 5, 48, 5, 32, 5, 24, 12 };
static const uchar seq_doom[] = { 32, 6, 48, 6, 96, 14, 0, 8 };
static const uchar seq_zap[] = { 0, 4, 12, 3, 0, 4 };

/* ---------------- o mundo (original) --------------------------- */
/* direcoes: 0 N, 1 S, 2 L, 3 O, 4 C(cima), 5 B(baixo) */
#define NROOMS 12
#define NITEMS 10

static const char *room_name[NROOMS] = {
    "SUPERFICIE", "ENTRADA", "TUNEL", "CRISTAIS",
    "RIO SUBTERRANEO", "ABISMO", "LABORATORIO", "DEPOSITO",
    "NINHO", "TEMPLO", "REATOR", "COFRE"
};
static const char *room_desc[NROOMS] = {
    "NAVE NO PO. BURACO DESCE (B).",
    "BASALTO E ENXOFRE. TUNEIS L O S.",
    "PEGADAS ANTIGAS NO PO.",
    "CRISTAIS CANTAM NO VENTO.",
    "AGUA GELADA CORRE AO LESTE.",
    "POCAO SEM FUNDO. CORDAS DESCEM (B).",
    "MAQUINAS ANTIGAS PISCAM.",
    "CAIXAS COM SIMBOLOS ESTRANHOS.",
    "OSSOS E OVOS GIGANTES.",
    "COLUNAS E ALTAR NEGRO.",
    "REATOR MORTO. PORTA A OESTE.",
    "TESOUROS. ELEVADOR SOBE (C)."
};
static const signed char room_exit[NROOMS][6] = {
    { -1,-1,-1,-1,-1, 1 }, { -1, 4, 2, 3, 0,-1 },
    { -1, 5,-1, 1,-1,-1 }, { -1,-1, 1,-1,-1,-1 },
    {  1,-1, 5,-1,-1,-1 }, {  2,-1,-1, 4,-1, 6 },
    { -1,-1, 7,-1, 5,-1 }, { -1, 8,-1, 6,-1,-1 },
    {  7,-1, 9,-1,-1,-1 }, { -1,-1,-1, 8,-1,10 },
    { -1,-1,-1,11, 9,-1 }, { -1,-1,10,-1, 0,-1 }
};
#define DARK_MASK 0x0CE0    /* salas 5,6,9,10,11 escuras */

/* itens: 0 lanterna 1 cristal 2 laser 3 chave 4 nucleo
 * 5 cilindro 6 idolo 7 bateria 8 tesouro 9 fruta */
static const char *item_name[NITEMS] = {
    "LANTERNA", "CRISTAL", "LASER", "CHAVE", "NUCLEO",
    "CILINDRO", "IDOLO", "BATERIA", "TESOURO", "FRUTA"
};
static const char *item_desc[NITEMS] = {
    "LANTERNA FORTE.",
    "VALE UMA FORTUNA.",
    "LASER QUE FUNCIONA.",
    "CHAVE VERDE PESADA.",
    "ENERGIA ALIENIGENA!",
    "OXIGENIO +60.",
    "IDOLO DE OURO.",
    "BATERIA ETERNA.",
    "JOIAS ALIENIGENAS!",
    "FRUTA DOCE, +40 VIDA."
};
static const signed char item_home[NITEMS] = {
    1, 3, 2, 4, 6, 7, 9, 10, 11, 8
};

/* estado exposto (smoke test le pelos simbolos do .map) */
uchar game_state;          /* 0 titulo 1 jogando 2 vitoria 3 morte */
uchar room;
int oxygen;
int health;
int score;
int hi_score;
int turns;
int commands_done;
int inv_mask;
uchar treasures;
uchar last_result;         /* 1 moveu 2 pegou 3 erro 4 atacou
                              5 abriu 6 usou 7 vitoria 8 morte
                              9 examinou 10 info */
uchar guard_alive;
uchar bat_alive;
uchar door_open;
uchar kills;
static signed char item_room[NITEMS];   /* -1 mochila, -2 usado */
static int rng_state;

#define MC_SCOREA  ((volatile uchar *)0x0123)
#define MC_SCOREB  ((volatile uchar *)0x0124)

static int has_item(uchar it)
{
    return (inv_mask >> it) & 1;
}

static void update_score(void)
{
    score = treasures * 100 + kills * 50
          + (has_item(4) ? 200 : 0) + (has_item(7) ? 50 : 0);
    if (game_state == 2)
        score += oxygen;
    *MC_SCOREA = score & 0xFF;
    *MC_SCOREB = (score >> 8) & 0xFF;
}

static void count_treasures(void)
{
    treasures = has_item(1) + has_item(6) + has_item(8);
}

static int is_dark(void)
{
    return ((DARK_MASK >> room) & 1) && !has_item(0);
}

/* ---------------- registro de texto (log) ---------------------- */

#define LOG_LINES 8
static char logbuf[LOG_LINES][32];
static uchar log_col[LOG_LINES];

static void log_push(const char *s, uchar c)
{
    uchar i;
    for (i = 0; i < LOG_LINES - 1; i++) {
        strcpy(logbuf[i], logbuf[i + 1]);
        log_col[i] = log_col[i + 1];
    }
    strncpy(logbuf[LOG_LINES - 1], s, 31);
    logbuf[LOG_LINES - 1][31] = 0;
    log_col[LOG_LINES - 1] = c;
}

/* imprime com quebra por palavra (31 colunas) */
static void print_wrap(const char *s, uchar c)
{
    char line[32];
    uchar len = 0;
    line[0] = 0;
    while (*s) {
        const char *w = s;
        uchar wl = 0;
        while (w[wl] && w[wl] != ' ')
            wl++;
        if (len && len + 1 + wl > 31) {
            log_push(line, c);
            len = 0;
            line[0] = 0;
        }
        if (len) {
            line[len++] = ' ';
            line[len] = 0;
        }
        while (wl-- && len < 31) {
            line[len++] = *s++;
            line[len] = 0;
        }
        while (*s == ' ')
            s++;
    }
    if (len)
        log_push(line, c);
}

/* ---------------- caverna em blocos (painel 128x46) ------------ */
/* retangulos das criaturas: dx,dy,w,h,cor (0 criatura 1 ruim
 * 2 cristal); w=0 termina */
static const uchar cmap[3] = { C_CREAT, C_BAD, C_CRYST };
static const signed char guard_rects[] = {
    4,0,12,8,0, 6,3,3,3,1, 11,3,3,3,1, 2,9,16,12,0,
    8,12,4,4,2, -3,9,4,14,0, 19,9,4,14,0, 3,21,5,7,0,
    12,21,5,7,0, 0,0,0,0,0
};
static const signed char bat_rects[] = {
    -14,4,4,3,0, -11,3,4,4,0, -8,2,4,5,0, -5,1,4,6,0,
    12,4,4,3,0, 9,3,4,4,0, 6,2,4,5,0, 3,1,4,6,0,
    -2,0,6,12,0, -1,2,1,1,1, 2,2,1,1,1, 0,-2,2,2,0,
    0,0,0,0,0
};

static void draw_creature(uchar x, uchar y, const signed char *t)
{
    while (t[2]) {
        rect(x + t[0], y + t[1], t[2], t[3], cmap[t[4]]);
        t += 5;
    }
}

static void draw_cave(void)
{
    uchar i, h;
    static const char *dl[6] = { "N", "S", "L", "O", "C", "B" };
    static const uchar ex[6] = { 62, 62, 120, 2, 104, 16 };
    static const uchar ey[6] = { 12, 46, 30, 30, 12, 46 };
    rect(0, 10, 128, 46, C_BG);
    frame_rect(0, 10, 128, 46, C_TXT);
    if (room == 0) {                    /* superficie e nave */
        rect(0, 44, 128, 12, C_WALL);
        rect(88, 16, 6, 20, C_TXT);
        rect(84, 24, 14, 12, C_TXT);
        rect(82, 34, 4, 8, C_BAD);
        rect(96, 34, 4, 8, C_BAD);
        rect(30, 40, 18, 5, C_BG);      /* boca da caverna */
        draw_text(37, 32, "B", C_HI, 1);
        return;
    }
    for (i = 0; i < 16; i++) {          /* estalactites/chao */
        h = 4 + ((room * 7 + i * 13) % 9);
        rect(i * 8, 11, 8, h, C_WALL);
        rect(i * 8 + 3, 11 + h, 2, 3, C_WALL);
        h = 4 + ((room * 11 + i * 7) % 8);
        rect(i * 8, 55 - h, 8, h, C_WALL);
    }
    rect(1, 11, 5, 44, C_WALL);
    rect(122, 11, 5, 44, C_WALL);
    if (is_dark()) {
        draw_text_c(30, "ESCURO TOTAL", C_BAD, 1);
        return;
    }
    if (room == 3)
        for (i = 0; i < 6; i++) {
            rect(16 + i * 18, 38 - (i % 3) * 4, 3,
                 12 + (i % 3) * 4, C_CRYST);
        }
    if (room == 4)                      /* rio */
        rect(8, 42, 112, 7, C_CREAT);
    if (room == 10) {                   /* porta de metal */
        rect(14, 20, 16, 28, door_open ? C_BG : C_CREAT);
        frame_rect(14, 20, 16, 28, C_TXT);
        plot(26, 34, C_CRYST);
    }
    if (room == 6 && guard_alive)
        draw_creature(54, 18, guard_rects);
    if (room == 8 && bat_alive)
        draw_creature(62, 22, bat_rects);
    for (i = 0; i < NITEMS; i++)        /* brilho de item */
        if (item_room[i] == room) {
            uchar ix = 24 + (i * 9) % 80;
            plot(ix + 1, 39, C_CRYST);
            plot(ix, 40, C_CRYST);
            plot(ix + 2, 40, C_CRYST);
        }
    for (i = 0; i < 6; i++)
        if (room_exit[room][i] >= 0)
            draw_text(ex[i], ey[i], dl[i], C_HI, 1);
}

/* ---------------- tela do jogo --------------------------------- */

static char cmd_buf[26];
static uchar cmd_len;

static void draw_prompt(void)
{
    rect(0, 160, 128, 10, C_BG);
    frame_rect(0, 160, 128, 10, C_TXT);
    draw_text(3, 162, ">", C_HI, 1);
    draw_text(9, 162, cmd_buf, C_TXT, 1);
    draw_text(9 + cmd_len * 4, 162, "-", C_HI, 1);
}

static uchar screen_fresh;
static int cave_key;

static void draw_screen(void)
{
    uchar i;
    int key;
    if (!screen_fresh) {
        clear_screen();
        draw_text_c(176, "AJUDA = VERBOS", C_HI, 1);
        screen_fresh = 1;
        cave_key = -1;
    }
    /* caverna so redesenha quando sala/criatura/porta/itens
     * mudam; o resto e log, cabecalho, status e prompt */
    key = room + (door_open << 4) + (guard_alive << 5)
        + (bat_alive << 6);
    for (i = 0; i < NITEMS; i++)
        if (item_room[i] == room)
            key += 128 << i;
    if (key != cave_key) {
        cave_key = key;
        draw_cave();
    }
    rect(0, 0, 128, 9, C_PANEL);
    draw_text(2, 2, "CAVERNAS DE MARTE", C_HDR, 1);
    draw_text(78, 2, "O2", C_HDR, 1);
    frame_rect(90, 2, 36, 6, C_HDR);
    if (oxygen > 0)
        rect(91, 3, oxygen * 34 / 120, 4,
             oxygen <= 25 ? C_BAD : C_HI);
    rect(0, 57, 128, 91, C_BG);
    for (i = 0; i < LOG_LINES; i++)
        if (logbuf[i][0])
            draw_text(2, 58 + i * 11, logbuf[i], log_col[i], 1);
    rect(0, 148, 128, 9, C_BG);
    draw_text(2, 149, "O2     VIDA     TES  /3 PTS", C_TXT, 1);
    draw_num(14, 149, oxygen, 3, oxygen <= 25 ? C_BAD : C_TXT);
    draw_num(50, 149, health, 3, health <= 25 ? C_BAD : C_TXT);
    draw_num(82, 149, treasures, 1, C_HI);
    draw_num(114, 149, score, 3, C_TXT);
    draw_prompt();
}

/* ---------------- descricao da sala ---------------------------- */

static void describe_room(void)
{
    uchar i;
    char buf[32];
    if (is_dark()) {
        print_wrap("ESCURO SEM LANTERNA.",
                   C_BAD);
        return;
    }
    log_push(room_name[room], C_HI);
    print_wrap(room_desc[room], C_TXT);
    for (i = 0; i < NITEMS; i++)
        if (item_room[i] == room) {
            strcpy(buf, "VOCE VE: ");
            strcat(buf, item_name[i]);
            log_push(buf, C_CRYST);
        }
    if (room == 6 && guard_alive)
        print_wrap("GUARDIAO DE METAL NO CAMINHO!",
                   C_BAD);
    if (room == 8 && bat_alive)
        print_wrap("MORCEGO GIGANTE VOA AQUI!",
                   C_BAD);
    strcpy(buf, "SAIDAS:");
    {
        static const char *dl[6] = { " N", " S", " L", " O",
                                     " C", " B" };
        for (i = 0; i < 6; i++)
            if (room_exit[room][i] >= 0)
                strcat(buf, dl[i]);
    }
    log_push(buf, C_TXT);
}

/* ---------------- parser em portugues -------------------------- */

static char *word1;
static char *word2;
static char empty_word[] = "";

static int is_article(const char *w)
{
    static const char *art[] = {
        "O", "A", "UM", "DE", 0
    };
    uchar i;
    for (i = 0; art[i]; i++)
        if (!strcmp(w, art[i]))
            return 1;
    return 0;
}

static void parse_cmd(void)
{
    uchar i = 0, w = 0, start;
    word1 = word2 = empty_word;
    while (cmd_buf[i] && w < 2) {
        while (cmd_buf[i] == ' ')
            i++;
        if (!cmd_buf[i])
            break;
        start = i;
        while (cmd_buf[i] && cmd_buf[i] != ' ')
            i++;
        if (cmd_buf[i])
            cmd_buf[i++] = 0;
        /* artigo so e pulado se houver outra palavra depois:
         * "O" sozinho e a direcao oeste */
        if (is_article(cmd_buf + start)) {
            uchar j = i;
            while (cmd_buf[j] == ' ')
                j++;
            if (cmd_buf[j])
                continue;
        }
        if (w)
            word2 = cmd_buf + start;
        else
            word1 = cmd_buf + start;
        w++;
    }
}

/* verbos por prefixo de ate 4 letras (PEGAR/PEGA/PEGUE) */
static const char *verb_tab[] = {
    "PEGAR", "LARGAR", "EXAMINAR", "OLHAR",
    "INVENTARIO", "USAR", "COMER", "ATACAR",
    "ABRIR", "AJUDA", "ESCAPAR", "FUGIR", "IR", "ESPERAR", 0
};
static const uchar verb_code[] = {
    0, 1, 2, 2, 3, 4, 4, 5, 6, 7, 8, 8, 9, 10
};

static int find_verb(void)
{
    uchar i, n = strlen(word1);
    if (n < 2)
        return -1;
    if (n > 4)
        n = 4;
    for (i = 0; verb_tab[i]; i++)
        if (!strncmp(word1, verb_tab[i], n)
            && !strncmp(verb_tab[i], word1, n))
            return verb_code[i];
    return -1;
}

static int find_item(const char *w)
{
    uchar i, n = strlen(w);
    if (n < 3)
        return -1;
    for (i = 0; i < NITEMS; i++)
        if (!strncmp(w, item_name[i], n))
            return i;
    return -1;
}

static int dir_of(const char *w)
{
    static const char *dn[] = {
        "N", "NORTE", "S", "SUL", "L", "LESTE", "O", "OESTE",
        "C", "CIMA", "B", "BAIXO", 0
    };
    static const uchar dc[] = { 0,0, 1,1, 2,2, 3,3, 4,4, 5,5 };
    uchar i;
    for (i = 0; dn[i]; i++)
        if (!strcmp(w, dn[i]))
            return dc[i];
    return -1;
}

static void fail(const char *msg)
{
    print_wrap(msg, C_BAD);
    last_result = 3;
    beep(500, 10, 5);
}

static void move_dir(int d)
{
    signed char dest;
    if ((room == 5 && d == 5 && !has_item(0))
        || (room == 6 && d == 2 && guard_alive)
        || (room == 8 && d == 2 && bat_alive)) {
        fail(room == 5 ? "ESCURO DEMAIS SEM LANTERNA."
             : "CRIATURA BLOQUEIA!");
        return;
    }
    dest = room_exit[room][d];
    if (dest < 0) {
        fail("SEM SAIDA AI.");
        return;
    }
    if (room == 10 && d == 3 && !door_open) {
        fail("PORTA TRANCADA. ABRIR PORTA?");
        return;
    }
    room = dest;
    oxygen--;
    last_result = 1;
    beep_seq(seq_ok, 4);
    if (room == 0) {
        oxygen = 120;
        print_wrap("AR DA NAVE: OXIGENIO RECARREGADO.", C_HI);
    }
    describe_room();
}

static void do_escape(void)
{
    if (room != 0)
        fail("ESCAPAR SO NA SUPERFICIE.");
    else if (!has_item(4))
        fail("SEM O NUCLEO A MISSAO FALHA!");
    else if (treasures < 2)
        fail("EXIGE NUCLEO E 2 TESOUROS.");
    else {
        game_state = 2;
        last_result = 7;
        print_wrap("DECOLAGEM COM NUCLEO E TESOUROS!",
                   C_HI);
    }
}

static void execute_cmd(void)
{
    int d, it, verb;
    parse_cmd();
    turns++;
    commands_done++;
    oxygen--;
    last_result = 0;
    verb = find_verb();
    if (word1[0] == 0) {
        print_wrap("DIGITE UM COMANDO (AJUDA).",
                   C_TXT);
        last_result = 10;
    } else if ((d = dir_of(word1)) >= 0) {
        move_dir(d);
    } else if (!strcmp(word1, "I")) {
        verb = 3;
        goto do_verb;
    } else if (verb < 0) {
        print_wrap("NAO ENTENDI. DIGITE AJUDA.", C_BAD);
        last_result = 3;
        beep(500, 10, 5);
    } else {
do_verb:
        it = find_item(word2);
        switch (verb) {
        case 9:                         /* ir */
            if (word2[0] && (d = dir_of(word2)) >= 0)
                move_dir(d);
            else if (!strncmp(word2, "NAVE", 4))
                do_escape();
            else
                fail("IR PARA ONDE? N S L O C OU B.");
            break;
        case 0:                         /* pegar */
            if (it < 0)
                fail("PEGAR O QUE?");
            else if (has_item(it))
                fail("VOCE JA TEM ISSO.");
            else if (item_room[it] != room)
                fail("ISSO NAO ESTA AQUI.");
            else if (is_dark())
                fail("ESCURO DEMAIS PARA ACHAR ALGO.");
            else if (it == 4 && guard_alive) {
                fail("O GUARDIAO PROTEGE O NUCLEO!");
                health -= 5;
            } else {
                char buf[32];
                item_room[it] = -1;
                inv_mask |= 1 << it;
                count_treasures();
                strcpy(buf, "PEGOU: ");
                strcat(buf, item_name[it]);
                log_push(buf, C_HI);
                last_result = 2;
                beep_seq(seq_pick, 6);
            }
            break;
        case 1:                         /* largar */
            if (it < 0 || !has_item(it))
                fail("VOCE NAO TEM ISSO.");
            else {
                item_room[it] = room;
                inv_mask &= ~(1 << it);
                count_treasures();
                print_wrap("LARGOU O ITEM AQUI.", C_TXT);
                last_result = 6;
            }
            break;
        case 2:                         /* examinar */
            if (word2[0] == 0) {
                describe_room();
                last_result = 9;
            } else if (it >= 0
                       && (has_item(it) || item_room[it] == room)) {
                print_wrap(item_desc[it], C_TXT);
                last_result = 9;
            } else
                fail("NAO VEJO ISSO AQUI.");
            break;
        case 3: {                       /* inventario */
            uchar i, any = 0;
            log_push("NA MOCHILA:", C_HI);
            for (i = 0; i < NITEMS; i++)
                if (has_item(i)) {
                    char buf[32];
                    strcpy(buf, "  ");
                    strcat(buf, item_name[i]);
                    log_push(buf, C_CRYST);
                    any = 1;
                }
            if (!any)
                log_push("  (VAZIA)", C_TXT);
            last_result = 10;
            break;
        }
        case 4:                         /* usar/comer */
            if ((it == 5 || it == 9) && has_item(it)) {
                inv_mask &= ~(1 << it);
                item_room[it] = -2;
                if (it == 5) {
                    oxygen += 60;
                    if (oxygen > 120) oxygen = 120;
                    print_wrap("CILINDRO USADO: +60 O2.", C_HI);
                } else {
                    health += 40;
                    if (health > 100) health = 100;
                    print_wrap("FRUTA DOCE! +40 VIDA.", C_HI);
                }
                last_result = 6;
                beep_seq(seq_pick, 6);
            } else if (it >= 0 && has_item(it)) {
                print_wrap("FUNCIONA NA MOCHILA.", C_TXT);
                last_result = 10;
            } else
                fail("VOCE NAO TEM ISSO.");
            break;
        case 5:                         /* atacar */
            if (room == 6 && guard_alive) {
                if (!has_item(2)) {
                    health -= 20;
                    oxygen -= 5;
                    print_wrap("GUARDIAO REVIDA! -20 VIDA "
                               "SEM ARMA.", C_BAD);
                    last_result = 4;
                    beep_seq(seq_zap, 6);
                    break;
                }
                guard_alive = 0;
            } else if (room == 8 && bat_alive) {
                bat_alive = 0;
                if (!has_item(2)) {
                    health -= 10;
                    print_wrap("VENCE NA MAO, FERIDO (-10).",
                               C_BAD);
                }
            } else {
                fail("NAO HA CRIATURA AQUI.");
                break;
            }
            kills++;
            print_wrap(has_item(2) ? "ZAP! O LASER DERRUBA A "
                       "CRIATURA!" : "CRIATURA DERROTADA!", C_HI);
            last_result = 4;
            beep_seq(seq_zap, 6);
            break;
        case 6:                         /* abrir */
            if (room == 10 && !strncmp(word2, "PORTA", 5)) {
                if (door_open)
                    fail("A PORTA JA ESTA ABERTA.");
                else if (!has_item(3))
                    fail("TRANCADA. FALTA UMA CHAVE.");
                else {
                    door_open = 1;
                    print_wrap("CLANC! A CHAVE ABRE O COFRE.",
                               C_HI);
                    last_result = 5;
                    beep_seq(seq_pick, 6);
                }
            } else
                fail("ABRIR O QUE?");
            break;
        case 7:                         /* ajuda */
            log_push("VERBOS:", C_HI);
            print_wrap("N S L O C B = MOVER", C_TXT);
            print_wrap("PEGAR LARGAR EXAMINAR", C_TXT);
            print_wrap("INVENTARIO USAR ATACAR ABRIR", C_TXT);
            print_wrap("ESCAPAR C/ NUCLEO E 2 TESOUROS", C_TXT);
            last_result = 10;
            break;
        case 8:                         /* escapar */
            do_escape();
            break;
        case 10:                        /* esperar */
            print_wrap("VOCE ESPERA. O AR ESCAPA DEVAGAR...",
                       C_TXT);
            last_result = 10;
            break;
        default:
            break;
        }
    }
    if (game_state == 1 && room == 8 && bat_alive
        && last_result != 4) {
        oxygen -= 2;
        print_wrap("MORCEGO ROUBA AR (-2 O2).", C_BAD);
    }
    if (game_state == 1 && oxygen <= 0) {
        oxygen = 0;
        game_state = 3;
        last_result = 8;
        print_wrap("O OXIGENIO ACABOU NAS CAVERNAS...", C_BAD);
    } else if (game_state == 1 && health <= 0) {
        health = 0;
        game_state = 3;
        last_result = 8;
        print_wrap("VOCE CAIU NAS CAVERNAS DE MARTE...", C_BAD);
    }
    update_score();
}

/* ---------------- titulo, fim e partida ------------------------ */

static void new_game(void)
{
    uchar i;
    room = 0;
    oxygen = 120;
    health = 100;
    score = turns = commands_done = inv_mask = 0;
    treasures = last_result = kills = door_open = 0;
    guard_alive = bat_alive = 1;
    for (i = 0; i < NITEMS; i++)
        item_room[i] = item_home[i];
    for (i = 0; i < LOG_LINES; i++) {
        logbuf[i][0] = 0;
        log_col[i] = C_TXT;
    }
    cmd_len = 0;
    cmd_buf[0] = 0;
    screen_fresh = 0;
    print_wrap("ANO 2185. O NUCLEO ESTA NAS "
               "CAVERNAS DE MARTE.", C_TXT);
    print_wrap("DESCA (B): NUCLEO + 2 TESOUROS, "
               "ESCAPE. AJUDA = VERBOS.", C_HI);
    describe_room();
    update_score();
}

static void wait_enter(void)
{
    while (any_key())
        frame_wait();
    memset(prev_rows, 0, sizeof(prev_rows));
    for (;;) {
        int k;
        frame_wait();
        rng_state += 3;
        k = scan_key();
        if (k == '\r' || k == 'M' || k == ' ')
            return;
    }
}

static void title_screen(void)
{
    static const char *lines[] = {
        "ADVENTURE NO PLANETA", "VERMELHO",
        "NUCLEO + 2 TESOUROS: FUGA",
        "ANTES DO OXIGENIO ACABAR",
        "AJUDA = VERBOS",
        "ENTER COMECA",
        "DR MARCELO COELHO SILVA", "ADVOGADO OAB-ES 28266"
    };
    static const uchar at[] = { 10, 11, 13, 14, 16, 19, 21, 22 };
    uchar i;
    game_state = 0;
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    draw_text_c(8, "CAVERNAS", C_BAD, 3);
    draw_text_c(28, "DE MARTE", C_BAD, 3);
    rect(0, 62, 128, 10, C_WALL);       /* solo e cristais */
    for (i = 0; i < 6; i++)
        rect(16 + i * 18, 50 - (i % 3) * 4, 3,
             12 + (i % 3) * 4, C_CRYST);
    for (i = 0; i < 8; i++)
        txt_c(at[i], lines[i], i == 5 ? C_HI : C_TXT);
    if (hi_score > 0) {
        draw_text(34, 150, "RECORDE", C_TXT, 1);
        draw_num(66, 150, hi_score, 4, C_TXT);
    }
    wait_enter();
    beep_seq(seq_fanfare, 8);
}

static void end_screen(void)
{
    update_score();
    if (score > hi_score)
        hi_score = score;
    clear_screen();
    frame_rect(0, 0, 128, 192, C_TXT);
    if (game_state == 2) {
        draw_text_c(14, "VITORIA!", C_HI, 3);
        txt_c(5, "DECOLAGEM RUMO A TERRA COM", C_TXT);
        txt_c(6, "NUCLEO E TESOUROS DE MARTE!", C_TXT);
    } else {
        draw_text_c(14, "FIM DE JOGO", C_BAD, 2);
        txt_c(5, "AS CAVERNAS GUARDAM O SEGREDO", C_TXT);
        txt_c(6, "POR MAIS UM SECULO...", C_TXT);
    }
    {
        static const char *lab[5] = {
            "TESOUROS /3", "CRIATURAS", "TURNOS", "PONTUACAO",
            "RECORDE"
        };
        int val[5];
        uchar i;
        val[0] = treasures; val[1] = kills; val[2] = turns;
        val[3] = score; val[4] = hi_score;
        for (i = 0; i < 5; i++) {
            draw_text(24, 84 + i * 12, lab[i], C_TXT, 1);
            draw_num(88, 84 + i * 12, val[i], i < 2 ? 1 : 4,
                     C_HI);
        }
    }
    txt_c(19, "ENTER: NOVA EXPEDICAO", C_HI);
    txt_c(21, "DR MARCELO COELHO SILVA", C_TXT);
    txt_c(22, "ADVOGADO OAB-ES 28266", C_TXT);
    beep_seq(game_state == 2 ? seq_fanfare : seq_doom, 8);
    wait_enter();
}

static void play_game(void)
{
    game_state = 1;
    new_game();
    draw_screen();
    while (any_key())
        frame_wait();
    memset(prev_rows, 0, sizeof(prev_rows));
    while (game_state == 1) {
        int k;
        frame_wait();
        rng_state++;
        k = scan_key();
        if (!k)
            continue;
        if (k == '\r') {
            char echo[32];
            strcpy(echo, "> ");
            strcat(echo, cmd_buf);
            log_push(echo, C_HI);
            execute_cmd();
            cmd_len = 0;
            cmd_buf[0] = 0;
            draw_screen();
        } else if (k == 0x7F) {
            if (cmd_len) {
                cmd_buf[--cmd_len] = 0;
                draw_prompt();
                beep(180, 6, 1);
            }
        } else if (k >= ' ' && k <= 'Z' && cmd_len < 24) {
            cmd_buf[cmd_len++] = k;
            cmd_buf[cmd_len] = 0;
            draw_prompt();
            beep(180, 6, 1);
        }
    }
    end_screen();
}

/* ---------------- modo de jogo e partida ----------------------- */

#define MC_PLAY    ((volatile uchar *)0x0104)
#define MC_HEAD    ((volatile uchar *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile uchar *)0x010B)
#define MC_KEY0    ((volatile uchar *)0x011B)
#define MC_JOB     ((volatile uchar *)0x0120)
#define MC_SHAPE0  ((volatile uchar *)0x0125)
#define MC_JOBM    ((volatile uchar *)0x0130)
#define MC_DSNAM   ((volatile unsigned int *)0x0163)
#define MC_DENAM   ((volatile unsigned int *)0x0165)

static void gaming_mode_init(void)
{
    int i;
    volatile uchar *page = (volatile uchar *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;             /* musica/shape/etc. desligados */
    *MC_PLAY = 0x01;
    page[0x05] = 0x01;              /* PLAYMX */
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
    page[0x39] = page[0x42] = page[0x4B] = page[0x5E] = 0;
    *MC_DSNAM = 0x8000;
    *MC_DENAM = 0x8200;
}

int main(void)
{
    hi_score = 0;
    rng_state = 2185;
    __asm__("\tdi\n");
    gaming_mode_init();
#ifdef MONO
    z80_outp(0x80, 0x9E);           /* MC6847 RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);           /* MC6847 CG6, CSS=0 */
#endif
    ay_write(7, AY_MIXER);
    ay_write(8, 0);
    ay_write(9, 0);
    ay_write(10, 0);
    *(uchar *)0x0038 = 0xC3;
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
