/*
 * MONOPOLY ZX81 -> CCE MC-1000 (troca declarada)
 * Titulo pedido: The Last of Us. Nao se confirmou
 * edicao ZX81 nas descricoes publicas consultadas:
 * e o jogo da Naughty Dog lancado em 2013 para
 * PlayStation 3, sem versao para o Sinclair ZX81
 * (1981). Substituto confirmado e ainda nao
 * convertido: Monopoly, da Work Force para o ZX81
 * (1982), citado na Sinclair User de abril/1982:
 * ate seis jogadores competem e o ZX81 faz de
 * tabuleiro, livro de regras, arbitro, lancador de
 * dados, contador e cobrador de alugueis.
 * Recriacao original em C (z88dk, +mc1000) das
 * regras classicas em versao curta: tabuleiro de
 * 24 casas com nomes inventados, voce contra o
 * computador, dois dados, compra, aluguel (dobro
 * com o par do grupo), sorte, imposto, prisao e
 * salario no inicio; 15 rodadas, maior patrimonio
 * vence, falencia encerra antes. Nenhuma ROM,
 * codigo, desenho ou texto do original copiado.
 * Sem duplicata nos slugs do repositorio nem nas
 * pastas da sequencia 68 ao reservar esta.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 68 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (TLOAD, pagina reinicializada, placar
 * espelhado, IRQ propria 368 Hz sem encadear a da
 * ROM), matriz pelo AY reg7 reescrito, desenho
 * incremental, quem comeca escolhe teclado/joystick
 * (Q e o baixo do joystick 1).
 * CG6 128x192 $80=$98, RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 * Adaptacoes declaradas no README.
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
#define C_STAR    1
#define C_SHIP    0
#define C_CARGO   3
#define C_RING    2
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#elif defined(MONO)
#define C_BG      1
#define C_STAR    0
#define C_SHIP    0
#define C_CARGO   0
#define C_RING    0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#else
/* CG6: espaco azul, estrela e nave amarelas,
 * aneis verdes, carga vermelha */
#define C_BG      2
#define C_STAR    1
#define C_SHIP    1
#define C_CARGO   3
#define C_RING    0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#endif

/* ---- infraestrutura do conjunto: video CG6/RG6/SG6,
 * fonte 3x5 e de bloco, matriz pelo AY, IRQ propria
 * e som (padrao das sequencias recentes) ---- */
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
    for (; *s && x <= 60; s++) {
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
 * Monopoly do ZX81 (Work Force, 1982): descricao publica
 * da Sinclair User (abril/1982) diz que ate seis jogadores
 * competem e o ZX81 faz de tabuleiro, livro de regras,
 * arbitro, lancador de dados, contador e cobrador de
 * alugueis. Recriacao das regras classicas do jogo de
 * tabuleiro em versao curta e original: tabuleiro de 24
 * casas com nomes inventados, voce contra o computador,
 * dois dados, compra de imoveis livres, aluguel (dobro
 * com o par do grupo), estacoes, companhia, sorte,
 * imposto, prisao e salario ao passar pelo inicio.
 * Adaptacoes declaradas: 2 jogadores (voce e o CPU),
 * partida de 15 rodadas vencendo o maior patrimonio
 * (caixa + imoveis), falencia encerra antes, sem casas/
 * hoteis, hipoteca, leiloes nem negociacao; dados iguais
 * jogam de novo; na prisao, fogo paga 50 e rola, baixo
 * espera (sai gratis apos duas esperas). */

#define SQUARES 24
#define MAX_ROUNDS 15

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, games, frame_no;
int difficulty, winner, end_reason;
int money[2], pos[2], in_jail[2], jail_waits[2];
int owner[SQUARES];
int turn_player, phase, round_no;
int dice1, dice2, rolls, buys, rent_events, chances;
int taxes_paid, jail_visits, laps, doubles_count;
static int hud_dirty, msg_dirty, center_dirty;
static int prev_input, move_steps, move_timer;
static int pause_timer, cpu_timer, roll_doubles;
static int passed_start;
static unsigned int rng_state;
static char message[20];

static const char *const sq_name[SQUARES] = {
    "INICIO", "RUA SOL", "SORTE", "RUA LUA",
    "IMPOSTO", "ESTACAO", "AV MAR", "AV RIO",
    "RUA FLOR", "SORTE", "RUA OURO", "COMPANHIA",
    "PRISAO", "AV NORTE", "AV SUL", "ESTACAO",
    "RUA PINHO", "SORTE", "RUA CEDRO", "VA PRISAO",
    "AV REAL", "AV REI", "IMPOSTO", "PALACIO"
};
static const int sq_price[SQUARES] = {
    0, 60, 0, 60, 0, 200, 100, 100,
    140, 0, 140, 150, 0, 180, 180, 200,
    220, 0, 220, 0, 260, 260, 0, 300
};
/* par do grupo (aluguel em dobro), -1 sem par */
static const int sq_pair[SQUARES] = {
    -1, 3, -1, 1, -1, 15, 7, 6,
    10, -1, 8, -1, -1, 14, 13, 5,
    18, -1, 16, -1, 21, 20, -1, -1
};
/* tipo: 0 especial 1 imovel 2 sorte 3 imposto
 *       4 prisao(visita) 5 va para a prisao */
static const int sq_kind[SQUARES] = {
    0, 1, 2, 1, 3, 1, 1, 1,
    1, 2, 1, 1, 4, 1, 1, 1,
    1, 2, 1, 5, 1, 1, 3, 1
};

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static int net_worth(int p)
{
    int i, total;
    total = money[p];
    for (i = 0; i < SQUARES; i++)
        if (owner[i] == p)
            total += sq_price[i];
    return total;
}

static void sync_score(void)
{
    score = net_worth(0);
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    hud_dirty = 1;
    center_dirty = 1;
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
    center_dirty = 1;
}

/* caixa em coordenadas logicas 64x48 */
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

static void hud_line(int sg_pos, int pos_px, const char *s,
                     unsigned char c)
{
#ifdef SG6
    (void)pos_px;
    text_at(sg_pos, s, c);
#else
    int x;
    (void)sg_pos;
    RECT(0, pos_px, 128, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos_px + 1, s, c, 1);
#endif
}

/* casa i na grade 8x6 (sentido horario do canto sup. esq.) */
static void cell_xy(int i, int *gx, int *gy)
{
    if (i < 8) {
        *gx = i; *gy = 0;
    } else if (i < 12) {
        *gx = 7; *gy = i - 7;
    } else if (i < 20) {
        *gx = 19 - i; *gy = 5;
    } else {
        *gx = 0; *gy = 24 - i;
    }
}

static unsigned char group_color(int i)
{
    static const unsigned char cols[8] = {
        C_ACC, C_CARGO, C_SHIP, C_RING,
        C_DANGER, C_TXT, C_ACC, C_CARGO
    };
    if (sq_kind[i] != 1)
        return C_TXT;
    return cols[(i / 3) & 7];
}

static void draw_cell(int i)
{
    int gx, gy, x, y, p;
    cell_xy(i, &gx, &gy);
    x = gx * 8;
    y = 6 + gy * 6;
    box(x, y, 8, 6, group_color(i));
    box(x + 1, y + 1, 6, 4, C_BG);
    if (sq_kind[i] == 1 && owner[i] >= 0)
        box(x + 1, y + 4, 6, 1,
            owner[i] == 0 ? C_DANGER : C_ACC);
    if (sq_kind[i] == 2)
        box(x + 3, y + 2, 2, 2, C_TXT);
    if (i == 0)
        box(x + 3, y + 2, 2, 2, C_ACC);
    if (i == 12 || i == 19)
        box(x + 2, y + 2, 4, 2, C_DANGER);
    /* peoes: voce a esquerda, CPU a direita */
    for (p = 0; p < 2; p++)
        if (pos[p] == i)
            box(x + 1 + p * 4, y + 1, 2, 2,
                p == 0 ? C_DANGER : C_ACC);
}

static void center_line(int row, const char *s,
                        unsigned char c)
{
#ifdef SG6
    int x;
    rect_fast(8, row, 48, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 8) x = 8;
    mini_text(x, row, s, c);
#else
    int x;
    RECT(16, row * 4, 96, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 16) x = 16;
    draw_text_xy(x, row * 4 + 1, s, c, 1);
#endif
}

static void draw_center(void)
{
    char buf[28];
    int cur;
    cur = pos[turn_player];
    buf[0] = 0;
#ifdef SG6
    pair(buf, "V", money[0]);
    pair(buf, " CPU", money[1]);
#else
    pair(buf, "VOCE ", money[0]);
    pair(buf, " CPU ", money[1]);
#endif
    center_line(13, buf, C_TXT);
    buf[0] = 0;
#ifdef SG6
    pair(buf, "DADOS ", dice1);
    pair(buf, " E ", dice2);
#else
    pair(buf, "DADOS ", dice1);
    pair(buf, " E ", dice2);
    pair(buf, " ROD ", round_no);
#endif
    center_line(17, buf, C_ACC);
    center_line(21, sq_name[cur], C_TXT);
    buf[0] = 0;
    if (sq_kind[cur] == 1) {
        pair(buf, "PRECO ", sq_price[cur]);
        if (owner[cur] == 0)
            scat(buf, " SEU");
        else if (owner[cur] == 1)
            scat(buf, " DO CPU");
        else
            scat(buf, " LIVRE");
    } else if (cur == 12) {
        scat(buf, "SO VISITA");
    } else {
        scat(buf, message);
    }
    center_line(25, buf, C_ACC);
    center_dirty = 0;
}

static void draw_hud(void)
{
    char buf[36];
    buf[0] = 0;
#ifdef SG6
    pair(buf, "RODADA ", round_no);
    pair(buf, " DE ", MAX_ROUNDS);
#else
    pair(buf, "MONOPOLY RODADA ", round_no);
    pair(buf, " DE ", MAX_ROUNDS);
#endif
    hud_line(0, 0, buf, C_TXT);
    buf[0] = 0;
#ifdef SG6
    pair(buf, "PATRIM ", net_worth(0));
#else
    pair(buf, "PATRIMONIO ", net_worth(0));
    pair(buf, " REC ", hi_score);
#endif
    hud_line(3, 12, buf, C_ACC);
    hud_dirty = 0;
}

static void draw_msg(void)
{
    const char *prompt;
    hud_line(42, 168, message, C_TXT);
#ifdef SG6
    if (phase == 0 && in_jail[0])
        prompt = "FOGO 50 BAIXO ESPERA";
    else if (phase == 0)
        prompt = "FOGO ROLA DADOS";
    else if (phase == 2)
        prompt = "FOGO COMPRA BAIXO PASSA";
#else
    if (phase == 0 && in_jail[0])
        prompt = "FOGO PAGA 50 BAIXO ESPERA";
    else if (phase == 0)
        prompt = "FOGO ROLA OS DADOS";
    else if (phase == 2)
        prompt = "FOGO COMPRA BAIXO PASSA";
#endif
    else if (phase == 3)
        prompt = "VEZ DO CPU";
    else
        prompt = "";
    hud_line(45, 180, prompt, C_ACC);
    msg_dirty = 0;
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    for (i = 0; i < SQUARES; i++)
        draw_cell(i);
    draw_hud();
    draw_center();
    draw_msg();
}

static void draw_title(void)
{
    static const char *const ls[10] = {
        "MONOPOLY", "ZX81 1982",
        "VOCE CONTRA", "O COMPUTADOR",
        "COMPRE E COBRE", "ALUGUEL",
        "Z X DIFICULDADE", "H AJUDA M JOGA",
        "PREPARADO POR", "MARCELO COELHO"
    };
    char buf[22];
    clear_screen();
    panel_lines(ls, 10, 0);
    buf[0] = 0;
    pair(buf, "NIVEL ", difficulty + 1);
    scat(buf, " SILVA");
    panel_line(10, buf, C_ACC);
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[11] = {
        "AJUDA", "FOGO ROLA DADOS",
        "FOGO COMPRA", "BAIXO PASSA",
        "PAR DO GRUPO", "ALUGUEL DOBRO",
        "INICIO PAGA 200", "PRISAO FOGO 50",
        "15 RODADAS", "MAIOR PATRIMONIO",
        "VENCE M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 11, 0);
    game_state = 1;
}

static void stat_line(int row, const char *label, int v)
{
    char buf[28];
    buf[0] = 0;
    pair(buf, label, v);
    panel_line(row, buf, C_TXT);
}

static void draw_game_over(void)
{
    clear_screen();
    if (winner == 0)
        panel_line(1, "VOCE VENCEU!", C_ACC);
    else if (winner == 1)
        panel_line(1, "CPU VENCEU", C_DANGER);
    else
        panel_line(1, "EMPATE", C_TXT);
    if (end_reason == 1)
        panel_line(2, "FALENCIA", C_TXT);
    else
        panel_line(2, "FIM DAS RODADAS", C_TXT);
#ifdef SG6
    stat_line(4, "SEU PATRIM ", net_worth(0));
    stat_line(5, "CPU PATRIM ", net_worth(1));
#else
    stat_line(4, "SEU PATRIMONIO ", net_worth(0));
    stat_line(5, "CPU PATRIMONIO ", net_worth(1));
#endif
    stat_line(6, "COMPRAS ", buys);
    stat_line(7, "ALUGUEIS ", rent_events);
    stat_line(8, "RECORDE ", hi_score);
    panel_line(10, "M VOLTA", C_TXT);
    game_state = 3;
}

static void setup_game(void)
{
    int i;
    static const int cpu_money[3] = {1200, 1500, 1800};
    for (i = 0; i < SQUARES; i++)
        owner[i] = -1;
    money[0] = 1500;
    money[1] = cpu_money[difficulty];
    pos[0] = 0;
    pos[1] = 0;
    in_jail[0] = 0;
    in_jail[1] = 0;
    jail_waits[0] = 0;
    jail_waits[1] = 0;
    turn_player = 0;
    phase = 0;
    round_no = 1;
    dice1 = 0;
    dice2 = 0;
    rolls = 0;
    buys = 0;
    rent_events = 0;
    chances = 0;
    taxes_paid = 0;
    jail_visits = 0;
    laps = 0;
    doubles_count = 0;
    winner = 2;
    end_reason = 0;
    roll_doubles = 0;
    passed_start = 0;
    prev_input = 31;
    games++;
    rng_state = (unsigned int)(frame_no * 131 + 19821);
    set_msg("SUA VEZ");
    sync_score();
    draw_scene();
    game_state = 2;
}

static void finish_game(int reason)
{
    end_reason = reason;
    if (money[0] < 0)
        winner = 1;
    else if (money[1] < 0)
        winner = 0;
    else if (net_worth(0) > net_worth(1))
        winner = 0;
    else if (net_worth(1) > net_worth(0))
        winner = 1;
    else
        winner = 2;
    sync_score();
    if (winner == 0)
        sfx_fanfare();
    else
        sfx_bad();
    draw_game_over();
}

static void end_turn(void)
{
    if (money[0] < 0 || money[1] < 0) {
        finish_game(1);
        return;
    }
    if (roll_doubles && !in_jail[turn_player]) {
        roll_doubles = 0;
        if (turn_player == 0) {
            phase = 0;
            set_msg("DADOS IGUAIS DE NOVO");
        } else {
            phase = 3;
            cpu_timer = 25;
            set_msg("CPU DE NOVO");
        }
        msg_dirty = 1;
        center_dirty = 1;
        return;
    }
    roll_doubles = 0;
    turn_player = 1 - turn_player;
    if (turn_player == 0) {
        round_no++;
        if (round_no > MAX_ROUNDS) {
            round_no = MAX_ROUNDS;
            finish_game(2);
            return;
        }
        phase = 0;
        set_msg(in_jail[0] ? "VOCE NA PRISAO" : "SUA VEZ");
    } else {
        phase = 3;
        cpu_timer = 25;
        set_msg("VEZ DO CPU");
    }
    hud_dirty = 1;
    msg_dirty = 1;
    center_dirty = 1;
}

static void go_to_jail(int p)
{
    int old;
    old = pos[p];
    pos[p] = 12;
    in_jail[p] = 1;
    jail_waits[p] = 0;
    jail_visits++;
    draw_cell(old);
    draw_cell(12);
    set_msg(p == 0 ? "VOCE PRESO!" : "CPU PRESO!");
    sfx_bad();
}

static void resolve_landing(void)
{
    int p, i, rent, other;
    p = turn_player;
    i = pos[p];
    if (passed_start) {
        passed_start = 0;
        set_msg(p == 0 ? "INICIO +200" : "CPU INICIO +200");
    }
    if (sq_kind[i] == 1) {
        if (owner[i] < 0) {
            if (p == 0) {
                phase = 2;
                set_msg("COMPRAR?");
                sfx_flag();
            } else if (money[1] > sq_price[i] + 100) {
                money[1] -= sq_price[i];
                owner[i] = 1;
                buys++;
                draw_cell(i);
                set_msg("CPU COMPROU");
                sfx_ok();
                phase = 4;
                pause_timer = 25;
            } else {
                set_msg("CPU PASSOU");
                phase = 4;
                pause_timer = 20;
            }
        } else if (owner[i] != p) {
            other = owner[i];
            if (i == 11)
                rent = (dice1 + dice2) * 4;
            else
                rent = sq_price[i] / 5;
            if (sq_pair[i] >= 0 && owner[sq_pair[i]] == other)
                rent += rent;
            money[p] -= rent;
            money[other] += rent;
            rent_events++;
            if (p == 0)
                set_msg("PAGOU ALUGUEL");
            else
                set_msg("CPU PAGOU ALUGUEL");
            sfx_bad();
            phase = 4;
            pause_timer = 25;
        } else {
            set_msg(p == 0 ? "SEU IMOVEL" : "IMOVEL DO CPU");
            phase = 4;
            pause_timer = 20;
        }
    } else if (sq_kind[i] == 2) {
        int card;
        card = rnd(8);
        chances++;
        if (card == 0) {
            money[p] += 100;
            set_msg("SORTE +100");
        } else if (card == 1) {
            money[p] -= 50;
            set_msg("SORTE -50");
        } else if (card == 2) {
            money[p] += 50;
            set_msg("SORTE +50");
        } else if (card == 3) {
            int old;
            old = pos[p];
            pos[p] = 0;
            money[p] += 200;
            draw_cell(old);
            draw_cell(0);
            set_msg("SORTE AO INICIO");
        } else if (card == 4) {
            go_to_jail(p);
        } else if (card == 5) {
            money[p] -= 100;
            set_msg("SORTE -100");
        } else if (card == 6) {
            money[p] += 150;
            set_msg("SORTE +150");
        } else {
            money[p] -= 25;
            set_msg("SORTE -25");
        }
        sfx_flag();
        phase = 4;
        pause_timer = 25;
    } else if (sq_kind[i] == 3) {
        money[p] -= 100;
        taxes_paid++;
        set_msg(p == 0 ? "IMPOSTO -100" : "CPU IMPOSTO");
        sfx_bad();
        phase = 4;
        pause_timer = 25;
    } else if (sq_kind[i] == 5) {
        go_to_jail(p);
        phase = 4;
        pause_timer = 25;
    } else {
        if (i == 12)
            set_msg("SO VISITA");
        phase = 4;
        pause_timer = 18;
    }
    sync_score();
    msg_dirty = 1;
    center_dirty = 1;
}

static void roll_dice(void)
{
    dice1 = rnd(6) + 1;
    dice2 = rnd(6) + 1;
    rolls++;
    roll_doubles = 0;
    if (dice1 == dice2) {
        roll_doubles = 1;
        doubles_count++;
    }
    move_steps = dice1 + dice2;
    move_timer = 0;
    passed_start = 0;
    phase = 1;
    set_msg(turn_player == 0 ? "VOCE ANDA" : "CPU ANDA");
    sfx_ok();
    msg_dirty = 1;
    center_dirty = 1;
}

static void update_game(int input)
{
    int pressed;
    pressed = input & ~prev_input;
    prev_input = input;

    if (phase == 0) {
        /* sua vez (ou escolha na prisao) */
        if (in_jail[0]) {
            if (pressed & MOVE_FIRE) {
                money[0] -= 50;
                in_jail[0] = 0;
                jail_waits[0] = 0;
                set_msg("PAGOU E SAIU");
                sync_score();
                roll_dice();
            } else if (pressed & MOVE_DOWN) {
                jail_waits[0]++;
                set_msg("ESPEROU NA PRISAO");
                if (jail_waits[0] >= 2) {
                    in_jail[0] = 0;
                    jail_waits[0] = 0;
                }
                roll_doubles = 0;
                phase = 4;
                pause_timer = 20;
                msg_dirty = 1;
            }
        } else if (pressed & MOVE_FIRE) {
            roll_dice();
        }
    } else if (phase == 1) {
        if (++move_timer >= 3) {
            int old;
            move_timer = 0;
            old = pos[turn_player];
            pos[turn_player]++;
            if (pos[turn_player] >= SQUARES) {
                pos[turn_player] = 0;
                money[turn_player] += 200;
                laps++;
                passed_start = 1;
                sync_score();
            }
            draw_cell(old);
            draw_cell(pos[turn_player]);
            center_dirty = 1;
            move_steps--;
            if (move_steps <= 0)
                resolve_landing();
        }
    } else if (phase == 2) {
        int i;
        i = pos[0];
        if (pressed & MOVE_FIRE) {
            if (money[0] >= sq_price[i]) {
                money[0] -= sq_price[i];
                owner[i] = 0;
                buys++;
                draw_cell(i);
                set_msg("COMPROU!");
                sfx_fanfare();
            } else {
                set_msg("SEM DINHEIRO");
                sfx_bad();
            }
            sync_score();
            phase = 4;
            pause_timer = 20;
            msg_dirty = 1;
        } else if (pressed & MOVE_DOWN) {
            set_msg("PASSOU");
            phase = 4;
            pause_timer = 15;
            msg_dirty = 1;
        }
    } else if (phase == 3) {
        if (--cpu_timer <= 0) {
            if (in_jail[1]) {
                money[1] -= 50;
                in_jail[1] = 0;
                jail_waits[1] = 0;
                set_msg("CPU PAGOU E SAIU");
                sync_score();
            }
            roll_dice();
        }
    } else if (phase == 4) {
        if (--pause_timer <= 0)
            end_turn();
    }

    if (game_state != 2)
        return;
    if (hud_dirty)
        draw_hud();
    if (center_dirty)
        draw_center();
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
    difficulty = 1;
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
                || ev_char == '\\' || ev_char == '[')
                draw_title();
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
