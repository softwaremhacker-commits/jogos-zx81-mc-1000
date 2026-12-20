/*
 * FUN PARK ZX81 -> CCE MC-1000 (troca declarada)
 * -------------------------------------------------------
 * Titulo pedido: Theme Park. Nao se confirmou edicao
 * ZX81: Theme Park (Bullfrog, 1994) saiu para DOS,
 * Amiga, consoles etc., sem ZX81 (lista publica de
 * jogos de gestao de parques). Substituto confirmado
 * e ainda nao convertido: Fun Park ZX81, de Jonathan
 * Cauldwell, gestao de parque para ZX81 com interface
 * Chroma (descricao publica na pagina do autor:
 * conversao do Fun Park de Spectrum 16K, mais
 * brinquedos, visitantes e opcoes; resenhas publicas
 * do original descrevem comecar com 1500, equilibrar
 * pesquisa, publicidade, seguranca e atracoes de
 * toboga a montanha-russa, cafes, estatuas e arvores,
 * caminhos e filas, visitantes de palitinho e mau
 * comportamento contido por seguranca). Recriacao
 * original em C (z88dk, +mc1000) a partir dessas
 * descricoes; nenhuma ROM baixada, nenhum codigo,
 * desenho ou texto do original copiado. Sem duplicata
 * nos 236 slugs do repositorio nem nas pastas da
 * sequencia 60 ao reservar esta.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 60 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so casa do cursor,
 * do visitante ou construida; HUD so quando muda),
 * quem comeca escolhe teclado/joystick (Q e o baixo
 * do joystick 1). CG6 128x192 $80=$98, fiel RG6/HGR
 * -DMONO $80=$9E, SG6 -DSG6 64x48 $80=$60 (A/S global,
 * sem mistura texto+blocos; placar em letras de
 * bloco; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 *
 * Adaptacoes: grade 16x9, meta de caixa 6000 em 30
 * dias, rio e montanha destravados por pesquisa,
 * vandalismo sem seguranca. Detalhes no README.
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
                    rect_el(x + start, y + r,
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
    rect_el(0, pos, 64, 3, C_BG);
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
    /* I/Q/Y/1/9 = sobe/desce(Q joy)/esq/dir/fogo */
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
    input_fire_key = 0;
    if (!control_joystick_mode) {
        /* O P M A espaco */
        static const unsigned char latch[5] =
            {0x7F, 0xFE, 0xDF, 0xFD, 0xEF};
        static const unsigned char mask[5] =
            {0x02, 0x04, 0x02, 0x01, 0x08};
        static const unsigned char move[5] =
            {MOVE_LEFT, MOVE_RIGHT, MOVE_FIRE,
             MOVE_DOWN, MOVE_FIRE};
        int i;
        for (i = 0; i < 5; i++)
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
 * Fun Park: gestao de parque de diversoes. Grade 16x9,
 * cursor constroi caminhos, arvores, cafe e atracoes
 * (toboga, carrossel, rio e montanha-russa destravados
 * por pesquisa), preco de entrada ajustavel, pesquisa,
 * publicidade e seguranca por niveis. Visitantes entram
 * pela portaria, pagam entrada, procuram atracoes,
 * pagam o brinquedo e saem; no fim do dia entram
 * manutencao e custos dos niveis, e sem seguranca pode
 * haver vandalismo. Meta: caixa de 6000 em 30 dias;
 * caixa negativo encerra. Desenho incremental: so a
 * casa do cursor, do visitante ou construida e refeita;
 * HUD e mensagem so quando mudam. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 dia 4 fim */
int score, hi_score, games, frame_no;
int cash, day, entry_price;
int research_level, security_level, advertising_level;
int rides_built, built_total, visitors_total, visitors_now;
int happiness, cursor_x, cursor_y, selected;
int income_day, upkeep_day, end_reason; /* 1 meta 2 falencia 3 prazo */
int day_timer, vandalism, appeal_total;
static int hud_dirty, msg_dirty, prev_input, blink;
static int spawn_timer, move_timer, happy_sum, happy_n;
static unsigned int rng_state;
static char message[16];

#define PARK_W 16
#define PARK_H 9
#define MAX_VIS 12
#define N_ITEMS 13
/* casas: 0 grama 1 caminho 2 arvore 3 cafe 4 toboga
 * 5 carrossel 6 rio 7 montanha 8 portaria */
static unsigned char park[PARK_W * PARK_H];
static unsigned char vx[MAX_VIS], vy[MAX_VIS];
static unsigned char vstate[MAX_VIS]; /* 0 livre 1 busca 2 brinca 3 sai */
static unsigned char vtimer[MAX_VIS], vtarget[MAX_VIS];

static const char *const item_names[N_ITEMS] = {
    "CAMINHO", "ARVORE", "CAFE", "TOBOGA", "CARROSSEL",
    "RIO", "MONTANHA", "PESQUISA", "PUBLICID",
    "SEGURANCA", "SOBE PRECO", "DESCE PRECO", "DEMOLIR"
};
static const int item_cost[N_ITEMS] = {
    10, 20, 150, 200, 300, 450, 800, 100, 0, 0, 0, 0, 20
};
static const int item_tile[N_ITEMS] = {
    1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0
};
static const int tile_fee[9] = {0, 0, 0, 6, 8, 10, 14, 20, 0};
static const int tile_appeal[9] = {0, 0, 1, 2, 3, 4, 6, 9, 0};

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static void sync_score(void)
{
    score = cash + visitors_total * 10 + rides_built * 100;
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

/* caixa em grade logica 64x48, com recorte */
static void box(int x, int y, int w, int h, unsigned char c)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 64) w = 64 - x;
    if (y + h > 48) h = 48 - y;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    RECT(x * 2, y * 4, w * 2, h * 4, c);
#endif
}

#define TILE(x, y) park[(y) * PARK_W + (x)]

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
    buf[0] = 0;
    pair(buf, "D", day);
    pair(buf, " CX", cash);
    pair(buf, " V", visitors_now);
    hud_line(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, item_names[selected]);
    pair(buf, " ", item_cost[selected]);
    hud_line(40, 160, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "DIA", day);
    pair(buf, " CX", cash);
    pair(buf, " VIS", visitors_now);
    pair(buf, " FEL", happiness);
    hud_line(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, item_names[selected]);
    pair(buf, " ", item_cost[selected]);
    pair(buf, " ENT", entry_price);
    pair(buf, " P", research_level);
    pair(buf, " S", security_level);
    pair(buf, " A", advertising_level);
    hud_line(40, 160, buf, C_ACC);
#endif
    hud_dirty = 0;
}

static void draw_msg(void)
{
    hud_line(44, 172, message, C_TXT);
    msg_dirty = 0;
}

static unsigned char tile_color(int t)
{
#ifdef MONO
    (void)t;
    return C_BG;
#else
    if (t == 1) return 1;               /* caminho amarelo */
    if (t == 6) return 2;               /* rio azul */
    if (t == 3 || t == 7) return 3;     /* cafe/montanha */
    return 0;                           /* grama verde */
#endif
}

static void draw_tile(int x, int y)
{
    int bx, by, t, i;
    unsigned char ink;
    bx = x * 4;
    by = 4 + y * 4;
    t = TILE(x, y);
    box(bx, by, 4, 4, tile_color(t));
#ifdef MONO
    ink = C_TXT;
#else
    ink = t == 1 ? 3 : 1;
    if (t == 2) ink = 1;
#endif
#ifdef MONO
    if (t == 1) {                       /* caminho */
        box(bx + 1, by + 1, 1, 1, ink);
        box(bx + 2, by + 2, 1, 1, ink);
    } else
#endif
    if (t == 2) {                       /* arvore */
        box(bx + 1, by, 2, 2, ink);
        box(bx + 1, by + 2, 1, 2, C_DANGER);
    } else if (t == 3) {                /* cafe */
        box(bx, by + 1, 4, 2, ink);
        box(bx + 1, by, 2, 1, ink);
    } else if (t == 4) {                /* toboga */
        box(bx + 2, by, 1, 4, ink);
        box(bx, by + 1, 3, 1, ink);
        box(bx, by + 3, 3, 1, ink);
    } else if (t == 5) {                /* carrossel */
        box(bx, by, 4, 1, ink);
        box(bx + 1, by + 1, 1, 3, ink);
        box(bx, by + 3, 1, 1, C_DANGER);
        box(bx + 3, by + 3, 1, 1, C_DANGER);
    } else if (t == 6) {                /* rio */
        box(bx, by + 1, 4, 1, ink);
        box(bx + 1, by + 3, 2, 1, ink);
    } else if (t == 7) {                /* montanha */
        box(bx, by + 3, 4, 1, ink);
        box(bx, by + 2, 1, 1, ink);
        box(bx + 2, by, 1, 3, ink);
        box(bx + 3, by + 1, 1, 1, ink);
    } else if (t == 8) {                /* portaria */
        box(bx, by, 1, 4, C_DANGER);
        box(bx + 3, by, 1, 4, C_DANGER);
        box(bx, by, 4, 1, ink);
    }
    for (i = 0; i < MAX_VIS; i++)
        if (vstate[i] && vx[i] == x && vy[i] == y)
            box(bx + 1, by + 1, 2, 2, C_DANGER);
    if (x == cursor_x && y == cursor_y && blink) {
        box(bx, by, 4, 1, C_DANGER);
        box(bx, by + 3, 4, 1, C_DANGER);
        box(bx, by, 1, 4, C_DANGER);
        box(bx + 3, by, 1, 4, C_DANGER);
    }
}

static void draw_park(void)
{
    int x, y;
    for (y = 0; y < PARK_H; y++)
        for (x = 0; x < PARK_W; x++)
            draw_tile(x, y);
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_msg();
    draw_park();
}

static void draw_title(void)
{
    static const char *const ls[10] = {
        "FUN PARK", "PARQUE DE", "DIVERSOES ZX81",
        "CONSTRUA E", "COBRE ENTRADA", "META CX 6000",
        "H AJUDA M JOGA", "PREPARADO POR",
        "MARCELO COELHO", "SILVA"
    };
    clear_screen();
    panel_lines(ls, 10, 1);
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[9] = {
        "AJUDA", "O P I A CURSOR", "M CONSTROI",
        "Z X ESCOLHE", "PESQUISA ABRE",
        "RIO MONTANHA", "SEGURANCA EVITA",
        "VANDALISMO", "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 9, 1);
    game_state = 1;
}

static void stat_line(int row, const char *label, int v)
{
    char buf[28];
    buf[0] = 0;
    pair(buf, label, v);
    panel_line(row, buf, C_TXT);
}

static void draw_day_report(void)
{
    clear_screen();
    panel_line(1, "FIM DO DIA", C_ACC);
    stat_line(2, "DIA ", day);
    stat_line(3, "RECEITA ", income_day);
    stat_line(4, "CUSTOS ", upkeep_day);
    stat_line(5, "CAIXA ", cash);
    stat_line(6, "VISITAS ", visitors_total);
    panel_line(7, "M CONTINUA", C_TXT);
    game_state = 3;
}

static void draw_game_over(void)
{
    clear_screen();
    panel_line(1, end_reason == 1 ? "PARQUE RICO" :
               end_reason == 2 ? "FALENCIA" : "FIM DO PRAZO",
               end_reason == 1 ? C_ACC : C_DANGER);
    stat_line(3, "CAIXA ", cash);
    stat_line(4, "VISITAS ", visitors_total);
    stat_line(5, "PONTOS ", score);
    stat_line(6, "RECORDE ", hi_score);
    panel_line(7, "M VOLTA", C_TXT);
    game_state = 4;
}

static void recount(void)
{
    int i, t;
    rides_built = 0;
    appeal_total = research_level;
    for (i = 0; i < PARK_W * PARK_H; i++) {
        t = park[i];
        if (t >= 3 && t <= 7)
            rides_built++;
        appeal_total += tile_appeal[t];
    }
}

static void setup_game(void)
{
    int i, x;
    for (i = 0; i < PARK_W * PARK_H; i++)
        park[i] = 0;
    for (x = 2; x < 14; x++)
        TILE(x, 7) = 1;
    for (i = 2; i < 8; i++)
        TILE(7, i) = 1;
    TILE(1, 1) = 2; TILE(14, 1) = 2;
    TILE(2, 4) = 2; TILE(13, 5) = 2;
    TILE(7, 8) = 8; TILE(8, 8) = 8;
    for (i = 0; i < MAX_VIS; i++)
        vstate[i] = 0;
    cash = 1500;
    day = 1;
    entry_price = 5;
    research_level = security_level = 0;
    advertising_level = 0;
    built_total = visitors_total = visitors_now = 0;
    happiness = 50;
    happy_sum = happy_n = 0;
    cursor_x = 4;
    cursor_y = 4;
    selected = 3;
    income_day = upkeep_day = end_reason = 0;
    day_timer = vandalism = 0;
    spawn_timer = 20;
    move_timer = 0;
    blink = 1;
    prev_input = 31;
    games++;
    rng_state = (unsigned int)(frame_no * 97 + 24681);
    recount();
    set_msg("CONSTRUA");
    sync_score();
    draw_scene();
    game_state = 2;
}

static void add_cash(int v)
{
    cash += v;
    if (v > 0)
        income_day += v;
    sync_score();
}

static void refuse(const char *s)
{
    set_msg(s);
    sfx_bad();
}

static void build_action(void)
{
    int t, cost;
    t = TILE(cursor_x, cursor_y);
    cost = item_cost[selected];
    if (selected == 7) {                /* pesquisa */
        if (research_level >= 3) { refuse("PESQ MAX"); return; }
        if (cash < cost) { refuse("SEM CAIXA"); return; }
        add_cash(-cost);
        research_level++;
        recount();
        set_msg("PESQUISA +");
        sfx_fanfare();
        hud_dirty = 1;
        return;
    }
    if (selected == 8 || selected == 9) {
        if (selected == 8)
            advertising_level = (advertising_level + 1) & 3;
        else
            security_level = (security_level + 1) & 3;
        set_msg(selected == 8 ? "PUBLICID" : "SEGURANCA");
        sfx_ok();
        hud_dirty = 1;
        return;
    }
    if (selected == 10 || selected == 11) {
        entry_price += selected == 10 ? 1 : -1;
        if (entry_price < 1) entry_price = 1;
        if (entry_price > 20) entry_price = 20;
        set_msg("ENTRADA");
        sfx_ok();
        hud_dirty = 1;
        return;
    }
    if (selected == 12) {               /* demolir */
        if (t == 0 || t == 8) { refuse("NADA AI"); return; }
        if (cash < cost) { refuse("SEM CAIXA"); return; }
        add_cash(-cost);
        TILE(cursor_x, cursor_y) = 0;
        recount();
        draw_tile(cursor_x, cursor_y);
        set_msg("DEMOLIU");
        sfx_boom();
        return;
    }
    if (selected == 5 && research_level < 1) {
        refuse("PESQ 1 RIO"); return;
    }
    if (selected == 6 && research_level < 2) {
        refuse("PESQ 2 MONT"); return;
    }
    if (t != 0) { refuse("OCUPADO"); return; }
    if (cash < cost) { refuse("SEM CAIXA"); return; }
    add_cash(-cost);
    TILE(cursor_x, cursor_y) = (unsigned char)item_tile[selected];
    built_total++;
    recount();
    draw_tile(cursor_x, cursor_y);
    set_msg(item_names[selected]);
    sfx_flag();
}

static int walkable(int x, int y)
{
    int t;
    if (x < 0 || x >= PARK_W || y < 0 || y >= PARK_H)
        return 0;
    t = TILE(x, y);
    if (t == 0 || t == 1 || t == 8)
        return 1;
    return 0;
}

static int ride_adjacent(int x, int y)
{
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    int i, nx, ny, t;
    for (i = 0; i < 4; i++) {
        nx = x + dx[i];
        ny = y + dy[i];
        if (nx < 0 || nx >= PARK_W || ny < 0 || ny >= PARK_H)
            continue;
        t = TILE(nx, ny);
        if (t >= 3 && t <= 7)
            return t;
    }
    return 0;
}

static void spawn_visitor(void)
{
    int i, chance;
    if (visitors_now >= MAX_VIS)
        return;
    chance = 20 + appeal_total * 4 + advertising_level * 18
             - entry_price * 3;
    if (chance < 5) chance = 5;
    if (chance > 95) chance = 95;
    if (rnd(100) >= chance)
        return;
    for (i = 0; i < MAX_VIS; i++) {
        if (vstate[i])
            continue;
        vx[i] = 7;
        vy[i] = 8;
        vstate[i] = 1;
        vtimer[i] = (unsigned char)(40 + rnd(40));
        visitors_now++;
        add_cash(entry_price);
        draw_tile(7, 8);
        hud_dirty = 1;
        return;
    }
}

static void visitor_step(int i)
{
    int ox, oy, t, tries, dir, nx, ny, best, score_dir;
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    ox = vx[i];
    oy = vy[i];
    if (vstate[i] == 2) {               /* no brinquedo */
        if (vtimer[i] > 0)
            vtimer[i]--;
        if (vtimer[i] == 0)
            vstate[i] = 3;
        return;
    }
    if (vstate[i] == 1) {
        t = ride_adjacent(ox, oy);
        if (t && rnd(100) < 70) {
            add_cash(tile_fee[t]);
            happy_sum += 60 + tile_appeal[t] * 4
                         - entry_price;
            happy_n++;
            happiness = happy_sum / happy_n;
            if (happiness > 99) happiness = 99;
            if (happiness < 0) happiness = 0;
            vstate[i] = 2;
            vtimer[i] = 6;
            hud_dirty = 1;
            return;
        }
        if (vtimer[i] > 0)
            vtimer[i]--;
        if (vtimer[i] == 0)
            vstate[i] = 3;
    }
    if (vstate[i] == 3 && ox == 7 && oy == 8) {
        vstate[i] = 0;
        visitors_now--;
        visitors_total++;
        sync_score();
        draw_tile(ox, oy);
        hud_dirty = 1;
        return;
    }
    best = -1;
    score_dir = -999;
    for (tries = 0; tries < 4; tries++) {
        int s;
        dir = (tries + rnd(4)) & 3;
        nx = ox + dx[dir];
        ny = oy + dy[dir];
        if (!walkable(nx, ny))
            continue;
        s = rnd(10);
        if (TILE(nx, ny) == 1)
            s += 6;                     /* prefere caminho */
        if (vstate[i] == 3) {
            int d0, d1;
            d0 = (ox > 7 ? ox - 7 : 7 - ox)
               + (oy > 8 ? oy - 8 : 8 - oy);
            d1 = (nx > 7 ? nx - 7 : 7 - nx)
               + (ny > 8 ? ny - 8 : 8 - ny);
            if (d1 < d0) s += 20;
        } else if (ride_adjacent(nx, ny)) {
            s += 15;
        }
        if (s > score_dir) {
            score_dir = s;
            best = dir;
        }
    }
    if (best < 0)
        return;
    vx[i] = (unsigned char)(ox + dx[best]);
    vy[i] = (unsigned char)(oy + dy[best]);
    draw_tile(ox, oy);
    draw_tile(vx[i], vy[i]);
}

static void end_day(void)
{
    int i, t;
    upkeep_day = rides_built * 8 + security_level * 25
               + advertising_level * 25
               + research_level * 10 + 20;
    cash -= upkeep_day;
    /* vandalismo sem seguranca suficiente */
    if (rides_built > 0 && visitors_total > 0
        && security_level * 4 < visitors_now + 2
        && rnd(100) < 35) {
        for (i = 0; i < 40; i++) {
            int idx;
            idx = rnd(PARK_W * PARK_H);
            t = park[idx];
            if (t >= 3 && t <= 7) {
                park[idx] = 0;
                vandalism++;
                cash -= 50;
                set_msg("VANDALISMO");
                break;
            }
        }
        recount();
    }
    sync_score();
    if (cash >= 6000) {
        end_reason = 1;
        sfx_fanfare();
        draw_game_over();
    } else if (cash < 0) {
        end_reason = 2;
        sfx_boom();
        draw_game_over();
    } else if (day >= 30) {
        end_reason = 3;
        draw_game_over();
    } else {
        sfx_ok();
        draw_day_report();
    }
}

static void continue_day(void)
{
    day++;
    income_day = 0;
    upkeep_day = 0;
    day_timer = 0;
    set_msg("NOVO DIA");
    draw_scene();
    game_state = 2;
}

static void move_cursor(int dx, int dy)
{
    int ox, oy;
    ox = cursor_x;
    oy = cursor_y;
    cursor_x += dx;
    cursor_y += dy;
    if (cursor_x < 0) cursor_x = 0;
    if (cursor_x >= PARK_W) cursor_x = PARK_W - 1;
    if (cursor_y < 0) cursor_y = 0;
    if (cursor_y >= PARK_H) cursor_y = PARK_H - 1;
    draw_tile(ox, oy);
    draw_tile(cursor_x, cursor_y);
}

static void update_game(int input)
{
    int pressed, i;
    pressed = input & ~prev_input;
    prev_input = input;
    if (ev_char == 'Z') {
        selected = (selected + N_ITEMS - 1) % N_ITEMS;
        set_msg(item_names[selected]);
        hud_dirty = 1;
        sfx_ok();
    } else if (ev_char == 'X') {
        selected = (selected + 1) % N_ITEMS;
        set_msg(item_names[selected]);
        hud_dirty = 1;
        sfx_ok();
    } else if (pressed & MOVE_LEFT) {
        move_cursor(-1, 0);
    } else if (pressed & MOVE_RIGHT) {
        move_cursor(1, 0);
    } else if (pressed & MOVE_UP) {
        move_cursor(0, -1);
    } else if (pressed & MOVE_DOWN) {
        move_cursor(0, 1);
    }
    if (pressed & MOVE_FIRE)
        build_action();
    if ((frame_no & 15) == 0) {
        blink = blink ? 0 : 1;
        draw_tile(cursor_x, cursor_y);
    }
    if (++spawn_timer >= 45) {
        spawn_timer = 0;
        spawn_visitor();
    }
    if (++move_timer >= 10) {
        move_timer = 0;
        for (i = 0; i < MAX_VIS; i++)
            if (vstate[i])
                visitor_step(i);
    }
    day_timer++;
    if (day_timer >= 1800) {
        end_day();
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
    cash = 1500;
    day = 1;
    entry_price = 5;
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
                if (game_state == 3)
                    continue_day();
                else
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
