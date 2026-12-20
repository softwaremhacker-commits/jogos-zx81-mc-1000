/*
 * GLADIATORS ZX81 -> CCE MC-1000 (troca declarada)
 * -------------------------------------------------------
 * Titulo pedido: Half-Life. Nao se confirmou edicao
 * ZX81: Half-Life (Valve, 1998) e jogo de PC, sem
 * ZX81 nas descricoes publicas consultadas.
 * Substituto confirmado e ainda nao convertido:
 * Gladiators, listagem para ZX81 da revista Computer
 * & Video Games: a descricao publica do sumario diz
 * que duas figuras armadas entram na luz do sol, a
 * multidao ruge e comeca a batalha, acao sangrenta
 * para o ZX81. Recriacao original em C (z88dk,
 * +mc1000) a partir dessa descricao; nenhuma ROM
 * baixada, nenhum codigo, desenho ou texto do
 * original copiado. Sem duplicata nos 240 slugs do
 * repositorio nem nas pastas da sequencia 61 ao
 * reservar esta.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 61 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so a faixa dos
 * lutadores e o HUD quando muda), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1).
 * CG6 128x192 $80=$98, fiel RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; placar em letras de bloco; EMU1000
 * nao renderiza SG6). BSS < $4000.
 * Sem soma de comparacoes booleanas.
 *
 * Adaptacoes: duelo de arena contra o computador,
 * escolha de arma, golpes alto/medio/baixo, bloqueio
 * recuando, folego, cronometro e adversarios cada
 * vez mais fortes. Detalhes no README.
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
 * Gladiators: duelo de arena. Dois lutadores armados
 * diante da multidao; o jogador escolhe a arma
 * (espada equilibrada, tridente longo, machado forte),
 * avanca, recua bloqueando, pula, agacha e golpeia
 * alto, medio ou baixo conforme a direcao segurada.
 * Agachar evita golpe alto, pular evita o baixo e
 * recuar bloqueia reduzindo o dano. Folego limita os
 * golpes seguidos. Vencer o round traz adversario
 * mais forte; o cronometro decide pelo vigor restante.
 * Desenho incremental: so a faixa dos lutadores e o
 * HUD quando muda. */

int game_state;   /* 0 titulo 1 ajuda 2 luta 3 round 4 fim */
int score, hi_score, games, frame_no;
int round_no, wins, weapon, enemy_weapon;
int player_hp, enemy_hp, player_x, enemy_x;
int player_y, enemy_y;          /* altura do pulo */
int stamina, round_timer, hits_landed, hits_taken;
int end_reason;                 /* 1 caiu 2 tempo */
static int hud_dirty, msg_dirty, prev_input;
static int player_vy, enemy_vy, player_crouch, enemy_crouch;
static int player_atk, enemy_atk;       /* animacao */
static int player_atk_kind, enemy_atk_kind; /* 0 medio 1 alto 2 baixo */
static int player_hurt, enemy_hurt, walk_phase;
static int enemy_cooldown, enemy_plan, enemy_plan_timer;
static int move_timer, end_timer;
static unsigned int rng_state;
static char message[16];

static const char *const weapon_names[3] = {
    "ESPADA", "TRIDENTE", "MACHADO"
};
static const int weapon_reach[3] = {11, 14, 10};
static const int weapon_dmg[3] = {9, 7, 13};
static const int weapon_cost[3] = {18, 22, 30};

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
    num_to_str(num, v);
    scat(buf, num);
}

static void set_msg(const char *s)
{
    scopy(message, s);
    msg_dirty = 1;
}

#ifdef SG6
/* preenchimento SG6 rapido por byte (2x3 elementos) */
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
                    ((row[bx] & ~m & 0x3F) | (c << 6)
                     | (row[bx] & 0xC0 & 0) | m);
            if (c < 4 && m != 0x3F && m != 0)
                row[bx] = (unsigned char)
                    ((row[bx] & 0x3F) | (c << 6));
        }
    }
}
#endif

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

static void draw_hud(void)
{
    char buf[34];
    int pw, ew;
#ifdef SG6
    box(0, 0, 64, 7, C_BG);
#else
    RECT(0, 0, 128, 28, C_BG);
#endif
    buf[0] = 0;
    pair(buf, "R", round_no);
    pair(buf, " PTS", score);
    pair(buf, " T", round_timer / 30);
    hud_line(1, 0, buf, C_TXT);
    pw = player_hp * 26 / 100;
    ew = enemy_hp * 26 / 100;
    if (pw < 0) pw = 0;
    if (ew < 0) ew = 0;
    box(2, 4, 26, 2, C_DANGER);
    box(2, 4, pw, 2, C_ACC);
    box(36, 4, 26, 2, C_DANGER);
    box(36, 4, ew, 2, C_PLAYER);
    box(2, 6, stamina * 26 / 100, 1, C_TXT);
    hud_dirty = 0;
}

static void draw_msg(void)
{
    hud_line(44, 180, message, C_TXT);
    msg_dirty = 0;
}

/* fundo da arena por faixas (p/ apagar lutador) */
static void bg_region(int x0, int x1)
{
    int x, y;
    if (x0 < 0) x0 = 0;
    if (x1 > 63) x1 = 63;
    if (x1 < x0)
        return;
    box(x0, 7, x1 - x0 + 1, 4, C_SKY);
    box(x0, 11, x1 - x0 + 1, 9, C_SOIL);
    for (y = 12; y < 20; y += 2)
        for (x = x0; x <= x1; x++)
            if (((x + y) & 3) == 0)
                box(x, y, 1, 1,
#ifdef MONO
                    C_BG
#else
                    (unsigned char)((x + y) & 3)
#endif
                    );
    box(x0, 20, x1 - x0 + 1, 2, C_TXT);
    box(x0, 22, x1 - x0 + 1, 18, C_SKY);
    for (x = x0; x <= x1; x++)
        if ((x & 15) == 0)
            box(x, 22, 1, 18, C_TXT);   /* coluna */
    box(x0, 40, x1 - x0 + 1, 5, C_SOIL); /* areia */
    for (x = x0; x <= x1; x++)
        if ((x % 5) == 0)
            box(x, 42, 1, 1, C_TXT);
}

static void draw_arena(void)
{
    bg_region(0, 63);
}

static void draw_fighter(int x, int jump, int crouch,
                         int atk, int atk_kind, int hurt,
                         int facing, unsigned char tunic,
                         int wpn)
{
    int base, top, dir, wx, wy, i;
    base = 40 - jump;
    top = crouch ? base - 9 : base - 14;
    dir = facing;
    if (hurt)
        tunic = C_DANGER;
    /* pernas */
    if (jump > 0) {
        box(x - 2, base - 4, 2, 4, C_TXT);
        box(x + 1, base - 3, 2, 3, C_TXT);
    } else if (crouch) {
        box(x - 3, base - 3, 3, 3, C_TXT);
        box(x + 1, base - 3, 3, 3, C_TXT);
    } else if (walk_phase & 1) {
        box(x - 3, base - 5, 2, 5, C_TXT);
        box(x + 2, base - 5, 2, 5, C_TXT);
    } else {
        box(x - 2, base - 5, 2, 5, C_TXT);
        box(x + 1, base - 5, 2, 5, C_TXT);
    }
    /* torso e cabeca */
    box(x - 2, top + 3, 5, base - 5 - (top + 3), tunic);
    box(x - 1, top, 3, 3, C_PLAYER);
    box(x - 1, top, 3, 1, C_DANGER);    /* elmo */
    /* escudo do lado contrario */
    box(x - dir * 4 - 1, top + 4, 2, 6, C_SOIL);
    box(x - dir * 4 - 1, top + 4, 2, 1, C_TXT);
    /* arma */
    wy = top + 5;
    if (atk > 0) {
        if (atk_kind == 1)
            wy = top + 2;
        else if (atk_kind == 2)
            wy = base - 4;
        wx = dir > 0 ? x + 3
                     : x - 3 - (weapon_reach[wpn] - 5);
        box(wx, wy, weapon_reach[wpn] - 4, 1, C_TXT);
        if (wpn == 1) {                 /* tridente */
            box(wx + dir * (weapon_reach[wpn] - 4),
                wy - 1, 1, 3, C_TXT);
        } else if (wpn == 2) {          /* machado */
            box(wx + dir * (weapon_reach[wpn] - 5),
                wy - 2, 2, 3, C_DANGER);
        }
    } else {
        wx = x + dir * 3;
        for (i = 0; i < 4; i++)
            box(wx + dir * i, wy + i, 1, 1, C_TXT);
        if (wpn == 1)
            box(wx + dir * 4, wy + 3, 1, 2, C_TXT);
        else if (wpn == 2)
            box(wx + dir * 3, wy + 2, 2, 2, C_DANGER);
    }
}

static void erase_fighter(int x, int dir, int wide)
{
    int x0, x1, cx, ext;
    ext = wide ? 16 : 8;
    x0 = dir > 0 ? x - 6 : x - ext;
    x1 = dir > 0 ? x + ext : x + 6;
    if (x0 < 0) x0 = 0;
    if (x1 > 63) x1 = 63;
    box(x0, 19, x1 - x0 + 1, 1, C_SOIL);
    box(x0, 20, x1 - x0 + 1, 2, C_TXT);
    box(x0, 22, x1 - x0 + 1, 18, C_SKY);
    for (cx = x0; cx <= x1; cx++)
        if ((cx & 15) == 0)
            box(cx, 22, 1, 18, C_TXT);
    box(x0, 40, x1 - x0 + 1, 5, C_SOIL);
    for (cx = x0; cx <= x1; cx++)
        if ((cx % 5) == 0)
            box(cx, 42, 1, 1, C_TXT);
}

static void draw_fighters(void)
{
    int pf, ef;
    pf = enemy_x >= player_x ? 1 : -1;
    ef = -pf;
    draw_fighter(player_x, player_y, player_crouch,
                 player_atk, player_atk_kind, player_hurt,
                 pf, C_ACC, weapon);
    draw_fighter(enemy_x, enemy_y, enemy_crouch,
                 enemy_atk, enemy_atk_kind, enemy_hurt,
                 ef, C_DANGER, enemy_weapon);
}

static void redraw_fighters(int old_px, int old_ex)
{
    static int prev_atk;
    int pf, ef, wide;
    pf = enemy_x >= player_x ? 1 : -1;
    ef = -pf;
    wide = (player_atk > 0 || enemy_atk > 0 || prev_atk);
    erase_fighter(old_px, pf, wide);
    if (old_ex != old_px)
        erase_fighter(old_ex, ef, wide);
    if (player_x != old_px && player_x != old_ex)
        erase_fighter(player_x, pf, wide);
    if (enemy_x != old_px && enemy_x != old_ex
        && enemy_x != player_x)
        erase_fighter(enemy_x, ef, wide);
    prev_atk = (player_atk > 0 || enemy_atk > 0);
    draw_fighters();
}

static void draw_scene(void)
{
    clear_screen();
    draw_arena();
    draw_hud();
    draw_msg();
    draw_fighters();
}

static void draw_title(void)
{
    static const char *const ls[10] = {
        "GLADIATORS", "ARENA ZX81",
        "DOIS ARMADOS", "MULTIDAO RUGE",
        "Z X ARMA", "H AJUDA M LUTA",
        "PREPARADO POR", "MARCELO COELHO",
        "SILVA", ""
    };
    char buf[20];
    clear_screen();
    panel_lines(ls, 9, 1);
    buf[0] = 0;
    scat(buf, "ARMA ");
    scat(buf, weapon_names[weapon]);
    panel_line(10, buf, C_ACC);
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P AVANCA", "I PULA A AGACHA",
        "M GOLPEIA", "I+M ALTO", "A+M BAIXO",
        "RECUAR BLOQUEIA", "AGACHAR EVITA",
        "ALTO PULAR BAIXO", "M VOLTA"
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

static void draw_round_end(void)
{
    clear_screen();
    panel_line(1, "VITORIA", C_ACC);
    panel_line(2, "MULTIDAO RUGE", C_TXT);
    stat_line(4, "ROUND ", round_no);
    stat_line(5, "VIGOR ", player_hp);
    stat_line(6, "PONTOS ", score);
    panel_line(8, "M PROXIMO", C_TXT);
    game_state = 3;
}

static void draw_game_over(void)
{
    clear_screen();
    panel_line(1, end_reason == 2 ? "TEMPO ESGOTADO"
               : "CAIU NA ARENA", C_DANGER);
    stat_line(3, "ROUNDS ", wins);
    stat_line(4, "GOLPES ", hits_landed);
    stat_line(5, "PONTOS ", score);
    stat_line(6, "RECORDE ", hi_score);
    panel_line(8, "M VOLTA", C_TXT);
    game_state = 4;
}

static void setup_round(void)
{
    player_hp = 100;
    enemy_hp = 80 + round_no * 10;
    if (enemy_hp > 140)
        enemy_hp = 140;
    player_x = 16;
    enemy_x = 46;
    player_y = enemy_y = 0;
    player_vy = enemy_vy = 0;
    player_crouch = enemy_crouch = 0;
    player_atk = enemy_atk = 0;
    player_hurt = enemy_hurt = 0;
    stamina = 100;
    round_timer = 99 * 30;
    enemy_weapon = (round_no - 1) % 3;
    enemy_cooldown = 40;
    enemy_plan = 0;
    enemy_plan_timer = 0;
    move_timer = 0;
    prev_input = 31;
    set_msg(weapon_names[weapon]);
    sync_score();
    draw_scene();
    game_state = 2;
}

static void setup_game(void)
{
    round_no = 1;
    wins = 0;
    score = 0;
    hits_landed = 0;
    hits_taken = 0;
    end_reason = 0;
    games++;
    rng_state = (unsigned int)(frame_no * 131 + 42443);
    setup_round();
}

static int dist(void)
{
    int d = enemy_x - player_x;
    return d < 0 ? -d : d;
}

static void player_attack(int input)
{
    int kind, dmg;
    if (player_atk > 0)
        return;
    kind = 0;
    if (input & MOVE_UP)
        kind = 1;
    else if (input & MOVE_DOWN)
        kind = 2;
    player_atk_kind = kind;
    player_atk = 9;
    if (stamina < weapon_cost[weapon]) {
        set_msg("SEM FOLEGO");
        sfx_bad();
        return;
    }
    stamina -= weapon_cost[weapon];
    hud_dirty = 1;
    if (dist() > weapon_reach[weapon]) {
        set_msg("NO AR");
        sfx_ok();
        return;
    }
    if (kind == 1 && enemy_crouch) {
        set_msg("AGACHOU");
        sfx_ok();
        return;
    }
    if (kind == 2 && enemy_y > 2) {
        set_msg("PULOU");
        sfx_ok();
        return;
    }
    dmg = weapon_dmg[weapon] + rnd(5);
    if (enemy_crouch)
        dmg = dmg / 3;                  /* escudo baixo */
    enemy_hp -= dmg;
    enemy_hurt = 6;
    hits_landed++;
    score += dmg * 10;
    if (enemy_x > player_x && enemy_x < 56)
        enemy_x += 2;
    else if (enemy_x < player_x && enemy_x > 8)
        enemy_x -= 2;
    set_msg("ACERTOU");
    sfx_flag();
    sync_score();
}

static void enemy_attack(void)
{
    int kind, dmg, blocking;
    kind = rnd(3);
    enemy_atk_kind = kind;
    enemy_atk = 9;
    enemy_cooldown = 55 - round_no * 4;
    if (enemy_cooldown < 22)
        enemy_cooldown = 22;
    enemy_cooldown += rnd(25);
    if (dist() > weapon_reach[enemy_weapon])
        return;
    if (kind == 1 && player_crouch) {
        set_msg("DESVIOU");
        return;
    }
    if (kind == 2 && player_y > 2) {
        set_msg("PULOU");
        return;
    }
    /* recuar (segurar para longe) bloqueia */
    blocking = 0;
    if (enemy_x > player_x && (prev_input & MOVE_LEFT))
        blocking = 1;
    if (enemy_x < player_x && (prev_input & MOVE_RIGHT))
        blocking = 1;
    dmg = weapon_dmg[enemy_weapon] + round_no + rnd(4);
    if (blocking) {
        dmg = 1;
        set_msg("BLOQUEOU");
        sfx_ok();
    } else {
        set_msg("FERIDO");
        sfx_boom();
    }
    player_hp -= dmg;
    player_hurt = 6;
    hits_taken++;
    hud_dirty = 1;
}

static void enemy_step(void)
{
    int want;
    if (enemy_cooldown > 0)
        enemy_cooldown--;
    if (--enemy_plan_timer <= 0) {
        enemy_plan_timer = 18 + rnd(20);
        enemy_plan = rnd(10);
        enemy_crouch = 0;
        if (enemy_plan == 8)
            enemy_crouch = 1;
        else if (enemy_plan == 9 && enemy_y == 0)
            enemy_vy = 3;
    }
    want = weapon_reach[enemy_weapon] - 2;
    if (enemy_crouch || enemy_atk > 0)
        return;
    if (dist() > want) {
        if (enemy_x > player_x)
            enemy_x--;
        else
            enemy_x++;
    } else if (enemy_plan < 3) {
        if (enemy_x > player_x && enemy_x < 56)
            enemy_x++;
        else if (enemy_x < player_x && enemy_x > 8)
            enemy_x--;
    }
    if (dist() <= weapon_reach[enemy_weapon]
        && enemy_cooldown == 0 && enemy_plan < 8)
        enemy_attack();
}

static void finish_round(int won, int reason)
{
    if (won) {
        wins++;
        score += 500 + player_hp * 5;
        sync_score();
        sfx_fanfare();
        draw_round_end();
    } else {
        end_reason = reason;
        sfx_boom();
        draw_game_over();
    }
}

static void update_game(int input)
{
    int pressed, old_px, old_ex;
    pressed = input & ~prev_input;
    old_px = player_x;
    old_ex = enemy_x;
    player_crouch = (input & MOVE_DOWN) ? 1 : 0;
    if ((pressed & MOVE_UP) && player_y == 0
        && !player_crouch)
        player_vy = 4;
    move_timer++;
    if (!player_crouch) {
        if (input & MOVE_LEFT) {
            if (player_x > 6)
                player_x--;
            walk_phase++;
        } else if (input & MOVE_RIGHT) {
            if (player_x < 57)
                player_x++;
            walk_phase++;
        }
    }
    /* nao atravessa o adversario */
    if (dist() < 5) {
        if (player_x < enemy_x)
            player_x = enemy_x - 5;
        else
            player_x = enemy_x + 5;
    }
    if (pressed & MOVE_FIRE)
        player_attack(input);
    prev_input = input;
    /* fisica dos pulos */
    if (player_vy != 0 || player_y > 0) {
        player_y += player_vy;
        player_vy--;
        if (player_y <= 0) {
            player_y = 0;
            player_vy = 0;
        }
    }
    if (enemy_vy != 0 || enemy_y > 0) {
        enemy_y += enemy_vy;
        enemy_vy--;
        if (enemy_y <= 0) {
            enemy_y = 0;
            enemy_vy = 0;
        }
    }
    if ((frame_no % 3) == 0)
        enemy_step();
    if (player_atk > 0)
        player_atk--;
    if (enemy_atk > 0)
        enemy_atk--;
    if (player_hurt > 0)
        player_hurt--;
    if (enemy_hurt > 0)
        enemy_hurt--;
    if (stamina < 100 && (frame_no & 3) == 0)
        stamina++;
    if (--round_timer <= 0) {
        if (player_hp > enemy_hp)
            finish_round(1, 2);
        else
            finish_round(0, 2);
        return;
    }
    if ((round_timer % 30) == 0)
        hud_dirty = 1;
    if (enemy_hp <= 0) {
        finish_round(1, 1);
        return;
    }
    if (player_hp <= 0) {
        finish_round(0, 1);
        return;
    }
    {
        static int sig[10];
        int cur[10];
        cur[0] = player_x; cur[1] = enemy_x;
        cur[2] = player_y; cur[3] = enemy_y;
        cur[4] = player_crouch; cur[5] = enemy_crouch;
        cur[6] = player_atk > 0; cur[7] = enemy_atk > 0;
        cur[8] = player_hurt > 0; cur[9] = enemy_hurt > 0;
        if (cur[0] != sig[0] || cur[1] != sig[1]
            || cur[2] != sig[2] || cur[3] != sig[3]
            || cur[4] != sig[4] || cur[5] != sig[5]
            || cur[6] != sig[6] || cur[7] != sig[7]
            || cur[8] != sig[8] || cur[9] != sig[9]) {
            int i;
            for (i = 0; i < 10; i++)
                sig[i] = cur[i];
            redraw_fighters(old_px, old_ex);
        }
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
    weapon = 0;
    round_no = 1;
    player_hp = 100;
    enemy_hp = 90;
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
                weapon = (weapon + 2) % 3;
                draw_title();
            } else if (ev_char == 'X') {
                weapon = (weapon + 1) % 3;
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
                    round_no++;
                    setup_round();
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
