/*
 * ORBIT ZX81 -> CCE MC-1000 (troca declarada)
 * Titulo pedido: World of Warcraft. Nao se confirmou
 * edicao ZX81 nas descricoes publicas consultadas:
 * e o MMORPG da Blizzard lancado para PC em 2004,
 * sem versao para o Sinclair ZX81 (1981).
 * Substituto confirmado e ainda nao convertido:
 * Orbit, da Cassette 1 - Games da Sinclair Research
 * para o ZX81 (1981), ao lado de Sniper, Meteors,
 * Life, Wolfpack e Golf.
 * Descricao publica (catalogo Sinclair ZX81 e
 * resumos da coletanea): a nave orbita uma estrela
 * e uma carga valiosa esta em outra orbita; mudar
 * para uma orbita externa diminui a rotacao e para
 * uma interna aumenta; ao alcancar a carga ela
 * entra no porao e o placar e dado pelos dias
 * gastos no encontro -- o bom capitao faz o
 * rendezvous mais rapido possivel, pois combustivel
 * e salarios da tripulacao sao caros.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM, codigo, desenho ou texto do original copiado.
 * Sem duplicata nos slugs do repositorio nem nas
 * pastas da sequencia 66 ao reservar esta.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 66 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (TLOAD, pagina reinicializada, placar
 * espelhado, IRQ propria 368 Hz sem encadear a da
 * ROM), matriz pelo AY reg7 reescrito, desenho
 * incremental, quem comeca escolhe teclado/joystick
 * (Q e o baixo do joystick 1).
 * CG6 128x192 $80=$98, RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 * Adaptacoes declaradas: missao de 5 cargas, 5
 * aneis discretos, limite de dias por carga,
 * pontos decrescentes com os dias e garra com o
 * botao de fogo. Detalhes no README.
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
 * Orbit resumido: a nave e a carga giram em torno da
 * estrela. Aneis internos giram mais rapido e os
 * externos mais devagar; no mesmo anel a velocidade
 * e igual, logo e preciso mudar de anel para acertar
 * a fase e voltar ao anel da carga no momento certo.
 * Captura automatica ao coincidir anel e posicao; o
 * fogo dispara a garra, que alcanca um pouco mais
 * longe mas custa um dia se errar. Cada volta da
 * nave e um dia; passar do limite perde a carga e
 * encerra a missao. Missao de 5 cargas (adaptacao
 * declarada no README). */

#define RINGS       5
#define CARGOS_TOTAL 5
#define CX          32
#define CY          27

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 captura 4 fim */
int score, hi_score, games, frame_no;
int difficulty, cargo_no, cargos_done;
int days, total_days, days_limit, last_days, last_points;
int ship_ring, cargo_ring, ship_angle, cargo_angle;
int captures, ring_changes, grapples, end_reason;
static int hud_dirty, msg_dirty, prev_input;
static int ship_phase, cargo_phase, move_tick, rev_acc;
static unsigned int rng_state;
static char message[18];
static int old_ship_x, old_ship_y, old_cargo_x, old_cargo_y;
static int drawn;

static const int ring_radius[RINGS] = {7, 10, 13, 16, 19};
/* velocidade angular em 1/16 de passo por movimento:
 * anel interno bem mais rapido que o externo */
static const int ring_speed[RINGS] = {48, 36, 28, 20, 14};
static const int limit_by_diff[3] = {60, 45, 30};
static const int sep_by_diff[3] = {16, 24, 32};

static const signed char cos_tab[64] = {
    16,16,16,15,15,14,13,12,11,10,9,8,6,5,3,2,
    0,-2,-3,-5,-6,-8,-9,-10,-11,-12,-13,-14,-15,-15,-16,-16,
    -16,-16,-16,-15,-15,-14,-13,-12,-11,-10,-9,-8,-6,-5,-3,-2,
    0,2,3,5,6,8,9,10,11,12,13,14,15,15,16,16
};
static const signed char sin_tab[64] = {
    0,2,3,5,6,8,9,10,11,12,13,14,15,15,16,16,
    16,16,16,15,15,14,13,12,11,10,9,8,6,5,3,2,
    0,-2,-3,-5,-6,-8,-9,-10,-11,-12,-13,-14,-15,-15,-16,-16,
    -16,-16,-16,-15,-15,-14,-13,-12,-11,-10,-9,-8,-6,-5,-3,-2
};

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static void sync_score(void)
{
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
}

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

/* caixa em coordenadas logicas 64x48 */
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

static int pos_x(int ring, int angle)
{
    return CX + (ring_radius[ring] * (int)cos_tab[angle]) / 16;
}

static int pos_y(int ring, int angle)
{
    /* metade na vertical: a caixa logica e 2x4 no CG6/RG6 */
    return CY + (ring_radius[ring] * (int)sin_tab[angle]) / 32;
}

/* pontos dos aneis pre-calculados (desenho rapido) */
static const unsigned char ring_dot_x[80] = {
    39,38,36,34,32,30,28,26,25,26,28,30,32,34,36,38,
    42,41,38,35,32,29,26,23,22,23,26,29,32,35,38,41,
    45,44,40,36,32,28,24,20,19,20,24,28,32,36,40,44,
    48,47,43,38,32,26,21,17,16,17,21,26,32,38,43,47,
    51,49,45,39,32,25,19,15,13,15,19,25,32,39,45,49,
};
static const unsigned char ring_dot_y[80] = {
    27,28,29,30,30,30,29,28,27,26,25,24,24,24,25,26,
    27,28,30,31,32,31,30,28,27,26,24,23,22,23,24,26,
    27,29,31,33,33,33,31,29,27,25,23,21,21,21,23,25,
    27,30,32,34,35,34,32,30,27,24,22,20,19,20,22,24,
    27,30,33,35,36,35,33,30,27,24,21,19,18,19,21,24,
};

static void draw_rings(void)
{
    int i;
    for (i = 0; i < 80; i++)
        box(ring_dot_x[i], ring_dot_y[i], 1, 1, C_RING);
}

/* repoe so os pontos apagados pelas caixas 3x3
 * anteriores da nave e da carga (incremental) */
static void draw_rings_clip(int x1, int y1, int x2, int y2)
{
    int i, dx, dy;
    for (i = 0; i < 80; i++) {
        dx = ring_dot_x[i];
        dy = ring_dot_y[i];
        if (dx >= x1 - 1 && dx <= x1 + 1
            && dy >= y1 - 1 && dy <= y1 + 1)
            box(dx, dy, 1, 1, C_RING);
        else if (dx >= x2 - 1 && dx <= x2 + 1
                 && dy >= y2 - 1 && dy <= y2 + 1)
            box(dx, dy, 1, 1, C_RING);
    }
}

static void draw_star(void)
{
    box(CX - 2, CY - 1, 5, 3, C_STAR);
    box(CX, CY - 2, 1, 5, C_STAR);
    box(CX - 3, CY, 7, 1, C_STAR);
}

static void draw_ship_cargo(void)
{
    int sx = pos_x(ship_ring, ship_angle);
    int sy = pos_y(ship_ring, ship_angle);
    int gx = pos_x(cargo_ring, cargo_angle);
    int gy = pos_y(cargo_ring, cargo_angle);
    if (drawn) {
        /* desenho incremental: apaga so as posicoes
         * anteriores e repoe os pontos dos aneis */
        box(old_ship_x - 1, old_ship_y - 1, 3, 3, C_BG);
        box(old_cargo_x - 1, old_cargo_y - 1, 3, 3, C_BG);
        draw_rings_clip(old_ship_x, old_ship_y,
                        old_cargo_x, old_cargo_y);
        if (old_ship_x >= 28 && old_ship_x <= 36
            && old_ship_y >= 24 && old_ship_y <= 30)
            draw_star();
        else if (old_cargo_x >= 28 && old_cargo_x <= 36
                 && old_cargo_y >= 24 && old_cargo_y <= 30)
            draw_star();
    }
    /* carga: bloco com miolo */
    box(gx - 1, gy - 1, 3, 3, C_CARGO);
    box(gx, gy, 1, 1, C_TXT);
    /* nave: cruz com miolo */
    box(sx - 1, sy, 3, 1, C_SHIP);
    box(sx, sy - 1, 1, 3, C_SHIP);
    box(sx, sy, 1, 1, C_DANGER);
    old_ship_x = sx;
    old_ship_y = sy;
    old_cargo_x = gx;
    old_cargo_y = gy;
    drawn = 1;
}

static void draw_hud(void)
{
    char buf[36];
#ifdef SG6
    box(0, 0, 64, 6, C_BG);
#else
    RECT(0, 0, 128, 28, C_BG);
#endif
    buf[0] = 0;
#ifdef SG6
    pair(buf, "CARGA", cargo_no);
    pair(buf, "-", CARGOS_TOTAL);
    pair(buf, " DIAS", days);
#else
    pair(buf, "CARGA ", cargo_no);
    pair(buf, "-", CARGOS_TOTAL);
    pair(buf, " DIAS ", days);
#endif
    hud_line(0, 0, buf, C_TXT);
    buf[0] = 0;
#ifdef SG6
    pair(buf, "ANEL", ship_ring + 1);
    pair(buf, "-", cargo_ring + 1);
    pair(buf, " PTS", score);
#else
    pair(buf, "ANEL ", ship_ring + 1);
    pair(buf, " CARGA ", cargo_ring + 1);
    pair(buf, " PTS ", score);
#endif
    hud_line(3, 14, buf, C_ACC);
    hud_dirty = 0;
}

static void draw_msg(void)
{
    hud_line(45, 180, message, C_TXT);
    msg_dirty = 0;
}

static void draw_scene(void)
{
    clear_screen();
    drawn = 0;
    draw_rings();
    draw_star();
    draw_ship_cargo();
    draw_hud();
    draw_msg();
}

static void draw_title(void)
{
    static const char *const ls[10] = {
        "ORBIT", "ZX81 1981",
        "CAPTURE A CARGA", "ANEL INTERNO",
        "GIRA RAPIDO", "Z X DIFICULDADE",
        "H AJUDA M JOGA", "PREPARADO POR",
        "MARCELO COELHO", "SILVA"
    };
    char buf[22];
    clear_screen();
    panel_lines(ls, 10, 0);
    buf[0] = 0;
    pair(buf, "LIMITE ",
         limit_by_diff[difficulty]);
    scat(buf, " DIAS");
    panel_line(10, buf, C_ACC);
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "I ANEL INTERNO",
        "A ANEL EXTERNO", "O P TAMBEM",
        "MESMO ANEL E", "POSICAO CAPTURA",
        "M GARRA", "5 CARGAS",
        "RAPIDO PONTUA", "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 10, 1);
    game_state = 1;
}

static void stat_line(int row, const char *label, int v)
{
    char buf[28];
    buf[0] = 0;
    pair(buf, label, v);
    panel_line(row, buf, C_TXT);
}

static void draw_capture(void)
{
    clear_screen();
    panel_line(1, "CARGA NO PORAO!", C_ACC);
    stat_line(3, "CARGA ", cargo_no);
    stat_line(4, "DIAS ", last_days);
    stat_line(5, "PONTOS ", last_points);
    stat_line(6, "TOTAL ", score);
    panel_line(9, cargos_done >= CARGOS_TOTAL ?
               "M FINAL" : "M PROXIMA", C_TXT);
    game_state = 3;
}

static void draw_game_over(void)
{
    clear_screen();
    if (end_reason == 1)
        panel_line(1, "PRAZO ESGOTADO", C_DANGER);
    else if (end_reason == 2)
        panel_line(1, "MISSAO CUMPRIDA", C_ACC);
    else
        panel_line(1, "FIM DA MISSAO", C_TXT);
    stat_line(3, "CARGAS ", cargos_done);
    stat_line(4, "DIAS TOTAL ", total_days);
    stat_line(5, "PONTOS ", score);
    stat_line(6, "RECORDE ", hi_score);
    panel_line(9, "M VOLTA", C_TXT);
    game_state = 4;
}

static int angle_diff(void)
{
    int d = ship_angle - cargo_angle;
    if (d < 0)
        d = -d;
    if (d > 32)
        d = 64 - d;
    return d;
}

static void setup_cargo(void)
{
    days = 0;
    days_limit = limit_by_diff[difficulty];
    ship_ring = RINGS - 1;
    ship_angle = 0;
    ship_phase = 0;
    cargo_phase = 0;
    rev_acc = 0;
    move_tick = 0;
    if (cargo_no == 1) {
        cargo_ring = 2;
        cargo_angle = sep_by_diff[difficulty];
    } else {
        cargo_ring = rnd(RINGS);
        cargo_angle = 12 + rnd(40);
    }
    cargo_phase = cargo_angle * 16;
    prev_input = 31;
    set_msg("ACERTE A FASE");
    sync_score();
    draw_scene();
    game_state = 2;
}

static void setup_game(void)
{
    score = 0;
    cargo_no = 1;
    cargos_done = 0;
    captures = 0;
    ring_changes = 0;
    grapples = 0;
    total_days = 0;
    last_days = 0;
    last_points = 0;
    end_reason = 0;
    games++;
    rng_state = (unsigned int)(frame_no * 131 + 19811);
    setup_cargo();
}

static void capture_cargo(void)
{
    last_days = days;
    last_points = 500 - days * 10;
    if (last_points < 50)
        last_points = 50;
    score += last_points;
    total_days += days;
    cargos_done++;
    captures++;
    sfx_fanfare();
    sync_score();
    draw_capture();
}

static void change_ring(int delta)
{
    int nr = ship_ring + delta;
    if (nr < 0 || nr >= RINGS) {
        sfx_bad();
        return;
    }
    ship_ring = nr;
    ring_changes++;
    if (delta < 0)
        set_msg("ANEL INTERNO");
    else
        set_msg("ANEL EXTERNO");
    sfx_ok();
    draw_ship_cargo();
    hud_dirty = 1;
}

static void grapple(void)
{
    grapples++;
    if (ship_ring == cargo_ring && angle_diff() <= 4) {
        set_msg("GARRA ACERTOU");
        capture_cargo();
        return;
    }
    days++;
    set_msg("GARRA ERROU -1");
    sfx_boom();
    hud_dirty = 1;
}

static void advance_orbits(void)
{
    int old_angle = ship_angle;
    ship_phase += ring_speed[ship_ring];
    if (ship_phase >= 64 * 16)
        ship_phase -= 64 * 16;
    ship_angle = ship_phase / 16;
    cargo_phase += ring_speed[cargo_ring];
    if (cargo_phase >= 64 * 16)
        cargo_phase -= 64 * 16;
    cargo_angle = cargo_phase / 16;
    /* uma volta completa da nave = um dia */
    rev_acc += ring_speed[ship_ring];
    if (rev_acc >= 64 * 16) {
        rev_acc -= 64 * 16;
        days++;
        hud_dirty = 1;
    }
    (void)old_angle;
    draw_ship_cargo();
    if (ship_ring == cargo_ring && angle_diff() <= 1) {
        capture_cargo();
        return;
    }
    if (days > days_limit) {
        total_days += days;
        end_reason = 1;
        sfx_boom();
        sync_score();
        draw_game_over();
    }
}

static void update_game(int input)
{
    int pressed;
    /* anel e garra so na borda da tecla */
    pressed = input & ~prev_input;
    prev_input = input;
    if (pressed & MOVE_FIRE) {
        grapple();
    } else if (pressed & MOVE_UP) {
        change_ring(-1);
    } else if (pressed & MOVE_DOWN) {
        change_ring(1);
    } else if (pressed & MOVE_LEFT) {
        change_ring(-1);
    } else if (pressed & MOVE_RIGHT) {
        change_ring(1);
    }
    if (game_state != 2)
        return;
    /* orbitas a cada 3 quadros (~10 movimentos/s) */
    if (++move_tick >= 3) {
        move_tick = 0;
        advance_orbits();
    }
    if (game_state != 2)
        return;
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
    difficulty = 1;
    cargo_no = 1;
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
                || ev_char == '\\' || ev_char == '[') {
                if (game_state == 3) {
                    if (cargos_done >= CARGOS_TOTAL) {
                        end_reason = 2;
                        sync_score();
                        draw_game_over();
                    } else {
                        cargo_no++;
                        setup_cargo();
                    }
                } else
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
