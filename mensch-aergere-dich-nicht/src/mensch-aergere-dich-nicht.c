/*
 * MENSCH AERGERE DICH NICHT ZX81 -> MC-1000
 * Troca declarada: Sorry nao se confirmou
 * como edicao ZX81 nas buscas publicas
 * (NVG/WOS, zx81stuff, Sinclair Library,
 * Timex/Sinclair Computers, Spectrum
 * Computing): Sorry e jogo de tabuleiro
 * fisico e as edicoes de computador
 * conhecidas sao DOS (1988) e Windows
 * (1998). Slug sorry ausente no catalogo
 * e no repo, mas sem edicao ZX81.
 * Substituto confirmado: Mensch Aergere
 * Dich Nicht, ZX81 16K, 1987, editora nao
 * registrada (Sinclair Library). Slug
 * ausente no CATALOGO-ZX81.md, no repo e
 * nas pastas da sequencia 124 (snap,
 * old-maid, parcheesi, penny-shoot).
 * Recriacao original das regras publicas
 * classicas, sem ROM, codigo, tabuleiro
 * ou arte copiados: pista de 40 casas,
 * 4 peoes por jogador, 1 no campo A e 3
 * na base, sair so com 6 (obrigatorio),
 * campo A liberado enquanto houver peao
 * na base, sem casas seguras, captura
 * manda de volta a base, peoes proprios
 * nunca dividem casa, 6 joga de novo,
 * 3 tentativas sem peao na pista e meta
 * de 4 casas com chegada exata. Voce
 * (embaixo) contra 1 a 3 CPUs, 3 niveis.
 * Distinto do Ludo ja convertido: sem
 * casas seguras e com as obrigacoes
 * acima. Adaptacao: na meta pode pular
 * peao proprio (so o destino bloqueia).
 * Titulo: A jogadores, Z nivel, 2 som,
 * H ajuda, M/ENTER teclado, fogo
 * joystick 1 (Q = baixo; nao misture).
 * Jogo: M/fogo rola e confirma, O/P ou
 * A/Z escolhe o peao, D desiste, : pausa
 * (teclado), esq+dir pausa (joystick).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 124, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito a cada varredura, desenho
 * incremental (so as casas que mudam).
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global, tudo
 * em blocos; EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de comparacoes
 * booleanas (padrao que o sccz80 miscompila).
 */
#include <arch/z80.h>
#include <string.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#define C_WALL    2
#define C_FRIGHT  0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     1
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: ceu azul, texto amarelo,
 * ameaca vermelha, gema verde */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    2
#define C_FRIGHT  2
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

static void rect(int x, int y, int w, int h,
                 unsigned char c)
{
#ifdef MONO
    rect_raw(x, y, w, h, c ? 3 : 0);
#else
    rect_raw(x, y, w, h, c);
#endif
}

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
    ld      (hl), 0x00  /* feltro verde CG6 */
    ldir
#endasm
#endif
}
#else /* SG6 */
static unsigned char *sg_target;
static const unsigned char sg_div3[48] = {0,0,0,1,1,1,2,2,2,3,3,3,4,4,4,5,5,5,6,6,6,7,7,7,8,8,8,9,9,9,10,10,10,11,11,11,12,12,12,13,13,13,14,14,14,15,15,15};
/* elemento SG6: byte em $8000+(ey/3)*32+ex/2,
 * bit 5-2*(ey%3)-(ex&1), cor nos bits 7-6;
 * c>=4 apaga (fundo preto) */
static void sg_plot_el(int ex, int ey, unsigned char c)
{
    unsigned char *b;
    unsigned char mask;
    int d;
    if (ex < 0 || ex > 63 || ey < 0 || ey > 47)
        return;
    d = sg_div3[ey];
    b = sg_target + d * 32 + (ex >> 1);
    mask = (unsigned char)(1 << (5 - 2 * (ey - d * 3)
                                 - (ex & 1)));
    if (c >= 4)
        *b = (unsigned char)(*b & ~mask);
    else
        *b = (unsigned char)((*b & 0x3F) | mask
                             | (c << 6));
}
static void rect_el(int ex, int ey, int ew, int eh,
                    unsigned char c)
{
    int i, j, d;
    unsigned char *row, *b, mask;
    for (j = 0; j < eh; j++) {
        int y;
        y = ey + j;
        if (y < 0 || y > 47) continue;
        d = sg_div3[y];
        row = sg_target + d * 32;
        mask = (unsigned char)(1 << (5 - 2 * (y - d * 3)));
        for (i = 0; i < ew; i++) {
            int x;
            x = ex + i;
            if (x < 0 || x > 63) continue;
            b = row + (x >> 1);
            if (c >= 4)
                *b = (unsigned char)(*b
                    & ~(mask >> (x & 1)));
            else
                *b = (unsigned char)((*b & 0x3F)
                    | (mask >> (x & 1)) | (c << 6));
        }
    }
}
static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0x00  /* fundo preto SG6 */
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

static const unsigned int font[45] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38
};

static unsigned int glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '+') return font[40];
    if (ch == '/') return font[41];
    if (ch == ':') return font[42];
    if (ch == '.') return font[43];
    if (ch == '=') return font[44];
    return font[0];
}


#ifndef SG6
static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c)
{
    int r, col;
    unsigned int g;
#ifdef MONO
    c = c ? 3 : 0;
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 3)) & 7)
                    & (4 >> col))
                    rect(x + col * 2, y + r * 2,
                         2, 2, c);
        x += 8;
    }
}
#endif

#ifdef SG6
/* letras de bloco 3x3 (placar/painel SG6) */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        unsigned int g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 6)) & 7) & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

/* linha de texto: apaga a faixa e escreve centrado.
 * row 0..11 nas telas de painel; no jogo, pos e o y
 * (pixels CG6/RG6, elementos SG6). */
static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(0, pos, 64, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c);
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
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de erajada:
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
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

/* matriz completa: 8 linhas (latch ~(1<<linha)),
 * 6 colunas; colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\\]^_ ([ = ENTER, \\ = espaco,
 * ] = apaga) / 01234567 / 89:;,-./
 * Borda de subida por tecla, ev_char = tecla nova. */
static unsigned char ev_prev_mat[8];

static void poll_input(void)
{
    static const char base[6] = "@HPX0";
    static const char col5[9] = "89:;,-./";
    int line, col;
    unsigned char cur, fresh;
    ev_char = 0;
    for (line = 0; line < 8; line++) {
        cur = scan_line((unsigned char)~(1 << line))
              & 0x3F;
        fresh = (unsigned char)(cur
                & (unsigned char)~ev_prev_mat[line]);
        if (fresh && !ev_char) {
            for (col = 0; col < 6; col++) {
                if (fresh & (1 << col)) {
                    ev_char = (col < 5)
                        ? base[col] + line
                        : col5[line];
                    break;
                }
            }
        }
        ev_prev_mat[line] = cur;
    }
}

static void input_reset(void)
{
    int i;
    for (i = 0; i < 8; i++)
        ev_prev_mat[i] = 0;
    ev_char = 0;
}


static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M corre (seguradas). Q nao e
         * usado no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;
        if (y1 & 0x01) input |= MOVE_UP;
        if (scan_line(0xFB) & 0x08) input |= MOVE_DOWN;
        if (scan_line(0xDF) & 0x02) {
            input_fire_key = 1;
            input |= MOVE_FIRE;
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

static void ay_tone(int chan, int period, int vol)
{
    ay_write((unsigned char)(chan * 2), (unsigned char)(period & 0xFF));
    ay_write((unsigned char)(chan * 2 + 1),
             (unsigned char)((period >> 8) & 0x0F));
    ay_write((unsigned char)(8 + chan), (unsigned char)vol);
}

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
}

/* som sem bloquear: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga
 */
static int sfx_left;
static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    ay_tone(0, per[kind], 10);
    sfx_left = kind == 3 ? 18 : 4;
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)


/* -------- o jogo: mensch aergere dich nicht -------- */
/* jogadores 0 esquerda, 1 cima, 2 direita,
 * 3 embaixo (voce). Progresso do peao:
 * -1 base, 0 campo A, 1..39 pista,
 * 40..43 meta a..d (chegada exata). */
int game_state;   /* 0 titulo 1 ajuda 2 jogo
                     4 fim 6 pausa */
unsigned int score;
int games;
int level_no, players_opt, sound_opt;
int result_no, end_reason;
int phase_no, wins_no, deaths;
int pawn_pos[16];
int active_no[4];
int turn_no;      /* jogador da vez 0..3 */
int sub_state;    /* 0 rolar 1 escolher 2 cpu */
int die_no, legal_no, legal_mask, sel_idx;
int sel_pawn, tries_no, ai_timer;
int rolls_no, moves_no, cpu_moves;
int captures_no, exits_no, sixes_no;
int home_no, illegal_no, passes_no;
int last_player, last_from, last_to;
int winner_no, prev_state, draw_no;
static int prev_input;
static unsigned int rng_state;
static char msg_buf[24];
static int legal_list[4];

/* pista de 40 casas, grade 11x11, sentido
 * horario a partir do A do jogador 0 */
static const char track_x[40] = {
    0,1,2,3,4,4,4,4,4,5,6,6,6,6,6,7,8,9,10,10,
    10,9,8,7,6,6,6,6,6,5,4,4,4,4,4,3,2,1,0,0 };
static const char track_y[40] = {
    4,4,4,4,4,3,2,1,0,0,0,1,2,3,4,4,4,4,4,5,
    6,6,6,6,6,7,8,9,10,10,10,9,8,7,6,6,6,6,6,5 };
/* meta a..d por jogador */
static const char goal_x[4][4] = {
    {1,2,3,4}, {5,5,5,5}, {9,8,7,6}, {5,5,5,5} };
static const char goal_y[4][4] = {
    {5,5,5,5}, {1,2,3,4}, {5,5,5,5}, {9,8,7,6} };
/* base (cantos) por jogador */
static const char base_x[4][4] = {
    {0,1,0,1}, {9,10,9,10}, {9,10,9,10}, {0,1,0,1} };
static const char base_y[4][4] = {
    {0,0,1,1}, {0,0,1,1}, {9,9,10,10}, {9,9,10,10} };
static const char player_ch[5] = "123V";
#if defined(SG6)
static const unsigned char player_col[4] = {3,2,0,1};
#elif defined(MONO)
static const unsigned char player_col[4] = {0,1,0,0};
#else
static const unsigned char player_col[4] = {3,2,0,1};
#endif

static void set_msg(const char *s)
{ scopy(msg_buf, s); }
static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static void beep(int kind)
{
    if (sound_opt) sfx(kind);
}
static void sync_score(void)
{
    int i, s;
    s = 0;
    for (i = 0; i < 4; i++)
        if (pawn_pos[12 + i] > 0)
            s += pawn_pos[12 + i];
    home_no = 0;
    for (i = 0; i < 4; i++)
        if (pawn_pos[12 + i] >= 40) home_no++;
    phase_no = (game_state == 4) ? 2
             : (game_state >= 2) ? 1 : 0;
    score = (unsigned int)(s * 10 + home_no * 100);
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
static int track_of(int player, int prog)
{
    int t;
    t = player * 10 + prog;
    if (t >= 40) t -= 40;
    return t;
}
/* peao (indice global) na casa da pista, ou -1 */
static int pawn_at_track(int track)
{
    int p, i, prog;
    for (p = 0; p < 4; p++) {
        if (!active_no[p]) continue;
        for (i = 0; i < 4; i++) {
            prog = pawn_pos[p * 4 + i];
            if (prog >= 0 && prog < 40
                && track_of(p, prog) == track)
                return p * 4 + i;
        }
    }
    return -1;
}
static int own_at(int player, int prog)
{
    int i;
    for (i = 0; i < 4; i++)
        if (pawn_pos[player * 4 + i] == prog)
            return 1;
    return 0;
}
static int base_count(int player)
{
    int i, n;
    n = 0;
    for (i = 0; i < 4; i++)
        if (pawn_pos[player * 4 + i] < 0) n++;
    return n;
}
static int track_count(int player)
{
    int i, n, prog;
    n = 0;
    for (i = 0; i < 4; i++) {
        prog = pawn_pos[player * 4 + i];
        if (prog >= 0 && prog < 40) n++;
    }
    return n;
}
/* destino de um peao com o dado, ou -2 ilegal.
 * Sair da base so com 6, para o campo A. */
static int dest_of(int player, int idx, int die)
{
    int prog, dest;
    prog = pawn_pos[player * 4 + idx];
    if (prog < 0) {
        if (die != 6) return -2;
        dest = 0;
    } else {
        dest = prog + die;
        if (dest > 43) return -2; /* exata */
    }
    if (own_at(player, dest)) return -2;
    return dest;
}
/* lances legais com as obrigacoes classicas:
 * 6 com peao na base e A livre = sair;
 * peao no A com base esperando = liberar.
 * Se a obrigacao nao tiver lance, vale o resto. */
static int gen_legal(int player, int die)
{
    int i, n, only, a_pawn;
    n = 0;
    for (i = 0; i < 4; i++) {
        if (dest_of(player, i, die) >= 0) {
            legal_list[n] = i;
            n++;
        }
    }
    only = -1;
    a_pawn = -1;
    for (i = 0; i < 4; i++)
        if (pawn_pos[player * 4 + i] == 0)
            a_pawn = i;
    if (die == 6 && base_count(player) > 0
        && a_pawn < 0) {
        /* so sair da base */
        only = -3;
    } else if (a_pawn >= 0
               && base_count(player) > 0) {
        only = a_pawn;
    }
    if (only == -3) {
        int m;
        m = 0;
        for (i = 0; i < n; i++)
            if (pawn_pos[player * 4
                         + legal_list[i]] < 0) {
                legal_list[m] = legal_list[i];
                m++;
            }
        if (m > 0) n = m;
    } else if (only >= 0) {
        for (i = 0; i < n; i++)
            if (legal_list[i] == only) {
                legal_list[0] = only;
                n = 1;
                break;
            }
    }
    legal_no = n;
    legal_mask = 0;
    for (i = 0; i < n; i++)
        legal_mask |= 1 << legal_list[i];
    return n;
}

/* coordenadas de grade 11x11 de um peao */
static void pawn_xy(int player, int idx,
                    int *gx, int *gy)
{
    int prog, t;
    prog = pawn_pos[player * 4 + idx];
    if (prog < 0) {
        *gx = base_x[player][idx];
        *gy = base_y[player][idx];
    } else if (prog < 40) {
        t = track_of(player, prog);
        *gx = track_x[t];
        *gy = track_y[t];
    } else {
        *gx = goal_x[player][prog - 40];
        *gy = goal_y[player][prog - 40];
    }
}
/* dono da casa: -1 pista comum, -2 vazia,
 * 0..3 campo A/meta/base do jogador */
static int cell_owner(int gx, int gy)
{
    int p, i, t;
    for (p = 0; p < 4; p++) {
        if (!active_no[p]) continue;
        for (i = 0; i < 4; i++) {
            if (base_x[p][i] == gx
                && base_y[p][i] == gy)
                return p;
            if (goal_x[p][i] == gx
                && goal_y[p][i] == gy)
                return p;
        }
        t = p * 10;
        if (track_x[t] == gx && track_y[t] == gy)
            return p;
    }
    for (t = 0; t < 40; t++)
        if (track_x[t] == gx && track_y[t] == gy)
            return -1;
    return -2;
}
static int pawn_at_xy(int gx, int gy)
{
    int p, i, x, y;
    for (p = 0; p < 4; p++) {
        if (!active_no[p]) continue;
        for (i = 0; i < 4; i++) {
            pawn_xy(p, i, &x, &y);
            if (x == gx && y == gy)
                return p * 4 + i;
        }
    }
    return -1;
}
static char cache_owner[121];
static char cache_pawn[121];
static int cache_valid;
static void build_cache(void)
{
    int i, p, x, y;
    for (i = 0; i < 121; i++) {
        cache_owner[i] = -2;
        cache_pawn[i] = -1;
    }
    for (i = 0; i < 40; i++)
        cache_owner[track_y[i] * 11 + track_x[i]] = -1;
    for (p = 0; p < 4; p++) {
        if (!active_no[p]) continue;
        cache_owner[track_y[p * 10] * 11
                    + track_x[p * 10]] = (char)p;
        for (i = 0; i < 4; i++) {
            cache_owner[base_y[p][i] * 11
                        + base_x[p][i]] = (char)p;
            cache_owner[goal_y[p][i] * 11
                        + goal_x[p][i]] = (char)p;
            pawn_xy(p, i, &x, &y);
            cache_pawn[y * 11 + x] = (char)(p * 4 + i);
        }
    }
    cache_valid = 1;
}
static void draw_cell(int gx, int gy)
{
    int owner, pawn, sel;
    char buf[2];
    if (cache_valid) {
        owner = cache_owner[gy * 11 + gx];
        pawn = cache_pawn[gy * 11 + gx];
    } else {
        owner = cell_owner(gx, gy);
        pawn = pawn_at_xy(gx, gy);
    }
    sel = 0;
    if (sub_state == 1 && sel_pawn >= 0) {
        int x, y;
        pawn_xy(turn_no, sel_pawn, &x, &y);
        if (x == gx && y == gy) sel = 1;
    }
    buf[0] = pawn >= 0 ? player_ch[pawn / 4] : ' ';
    buf[1] = 0;
#ifdef SG6
    {
        int px, py;
        unsigned char bgc, lc;
        px = 10 + gx * 4;
        py = 8 + gy * 3;
        if (owner >= 0) bgc = player_col[owner];
        else if (owner == -1) bgc = 2;
        else bgc = C_BG;
        rect_el(px, py, 4, 3, bgc);
        if (pawn >= 0) {
            rect_el(px, py, 4, 3,
                    player_col[pawn / 4]);
            lc = player_col[pawn / 4] == 0 ? 1 : 4;
            mini_text(px, py, buf, lc);
        }
        if (sel)
            rect_el(px, py, 4, 1, 4);
    }
#else
    {
        int px, py;
        px = 9 + gx * 10;
        py = 32 + gy * 10;
        rect(px, py, 10, 10, C_BG);
        if (owner == -1 || owner >= 0) {
#ifdef MONO
            rect(px, py, 10, 1, 0);
            rect(px, py + 9, 10, 1, 0);
            rect(px, py, 1, 10, 0);
            rect(px + 9, py, 1, 10, 0);
            if (owner >= 0)
                rect(px + 4, py + 4, 2, 2, 0);
#else
            if (owner >= 0) {
                rect(px + 1, py + 1, 8, 8,
                     player_col[owner]);
                if (player_col[owner] == 0) {
                    rect(px, py, 10, 1, 1);
                    rect(px, py + 9, 10, 1, 1);
                }
            } else {
                rect(px, py, 10, 1, 2);
                rect(px, py + 9, 10, 1, 2);
                rect(px, py, 1, 10, 2);
                rect(px + 9, py, 1, 10, 2);
            }
#endif
        }
        if (pawn >= 0) {
#ifdef MONO
            rect(px + 1, py + 1, 8, 8,
                 player_col[pawn / 4]);
            if (player_col[pawn / 4] == 1) {
                rect(px + 1, py + 1, 8, 1, 0);
                rect(px + 1, py + 8, 8, 1, 0);
            }
            draw_text_xy(px + 2, py, buf,
                         player_col[pawn / 4] ? 0 : 1);
#else
            rect(px + 1, py + 1, 8, 8,
                 player_col[pawn / 4]);
            if (player_col[pawn / 4] == 0) {
                rect(px, py, 10, 1, 1);
                rect(px, py + 9, 10, 1, 1);
                rect(px, py, 1, 10, 1);
                rect(px + 9, py, 1, 10, 1);
            }
            draw_text_xy(px + 2, py, buf,
                         player_col[pawn / 4] == 1
                         ? 0 : 1);
#endif
        }
        if (sel) {
#ifdef MONO
            rect(px, py, 10, 2, 0);
            rect(px, py, 2, 10, 0);
#else
            rect(px, py, 10, 2, 3);
            rect(px, py, 2, 10, 3);
#endif
        }
    }
#endif
}
static void draw_pawn_cell(int player, int idx)
{
    int x, y;
    pawn_xy(player, idx, &x, &y);
    draw_cell(x, y);
}
static void draw_hud(void)
{
    char buf[24];
    char num[8];
    scopy(buf, "MENSCH NIV");
    buf[10] = (char)('0' + level_no);
    buf[11] = 0;
    scat(buf, " JOG");
    buf[15] = (char)('0' + players_opt);
    buf[16] = 0;
    panel_line(0, buf, C_TXT);
    if (game_state == 4) {
        scopy(buf, msg_buf);
    } else if (turn_no == 3) {
        if (sub_state == 0)
            scopy(buf, "SUA VEZ: ROLE");
        else {
            scopy(buf, "DADO ");
            buf[5] = (char)('0' + die_no);
            buf[6] = 0;
            scat(buf, " ESCOLHA");
        }
    } else {
        scopy(buf, "CPU");
        buf[3] = player_ch[turn_no];
        buf[4] = 0;
        if (die_no > 0) {
            scat(buf, " DADO ");
            buf[10] = (char)('0' + die_no);
            buf[11] = 0;
        } else
            scat(buf, " PENSA");
    }
    panel_line(1, buf, C_ACC);
#ifdef SG6
    text_at(42, msg_buf, C_TXT);
#else
    panel_line(9, msg_buf, C_TXT);
#endif
    scopy(buf, "META ");
    num_to_str(num, home_no);
    scat(buf, num);
    scat(buf, "/4 CAPT ");
    num_to_str(num, captures_no);
    scat(buf, num);
#ifdef SG6
    text_at(45, buf, C_ACC);
#else
    panel_line(10, buf, C_ACC);
#endif
    sync_score();
}
static void draw_table(void)
{
    int x, y;
    clear_screen();
    build_cache();
    for (y = 0; y < 11; y++)
        for (x = 0; x < 11; x++)
            draw_cell(x, y);
    draw_hud();
}
static void draw_title_status(void)
{
    char buf[24];
    scopy(buf, "A JOGADORES ");
    buf[12] = (char)('0' + players_opt);
    buf[13] = 0;
    panel_line(5, buf, C_TXT);
    scopy(buf, "Z NIV");
    buf[5] = (char)('0' + level_no);
    buf[6] = 0;
    scat(buf, sound_opt ? " SOM SIM" : " SOM NAO");
    panel_line(6, buf, C_ACC);
    sync_score();
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "MENSCH AERGERE", C_ACC);
    panel_line(1, "DICH NICHT", C_TXT);
    panel_line(2, "NAO SE IRRITE", C_ACC);
    panel_line(4, "SAIA COM 6", C_ACC);
    draw_title_status();
    panel_line(7, "FOGO JOYSTICK 1", C_TXT);
    panel_line(8, "H AJUDA M JOGA", C_TXT);
    panel_line(9, "PREPARADO POR", C_ACC);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_ACC);
    sync_score();
}
static void draw_help(void)
{
    static const char *const ls[6] = {
        "M ROLA O DADO",
        "O P ESCOLHE PEAO",
        "SAIR SO COM 6",
        "CAPTURA VOLTA",
        "SEM CASA SEGURA",
        "META EXATA D SAI" };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    { int i; for (i = 0; i < 6; i++)
        panel_line(2 + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT); }
    panel_line(9, "NAO MISTURE", C_TXT);
    panel_line(10, "E JOYSTICK", C_ACC);
    panel_line(11, "M VOLTA", C_TXT);
}

static void setup_game(void)
{
    int p, i;
    for (p = 0; p < 4; p++) {
        active_no[p] = 0;
        for (i = 0; i < 4; i++)
            pawn_pos[p * 4 + i] = -1;
    }
    active_no[3] = 1;
    if (players_opt == 2) {
        active_no[1] = 1;
    } else if (players_opt == 3) {
        active_no[0] = 1;
        active_no[1] = 1;
    } else {
        active_no[0] = 1;
        active_no[1] = 1;
        active_no[2] = 1;
    }
    for (p = 0; p < 4; p++)
        if (active_no[p])
            pawn_pos[p * 4] = 0; /* um no A */
    turn_no = 3;
    sub_state = 0;
    die_no = 0;
    legal_no = 0;
    legal_mask = 0;
    sel_idx = 0;
    sel_pawn = -1;
    tries_no = 0;
    rolls_no = 0;
    moves_no = 0;
    cpu_moves = 0;
    captures_no = 0;
    exits_no = 0;
    sixes_no = 0;
    illegal_no = 0;
    passes_no = 0;
    last_player = -1;
    last_from = -1;
    last_to = -1;
    result_no = 0;
    end_reason = 0;
    winner_no = -1;
    ai_timer = 12;
    prev_input = -1;
    set_msg("ROLE O DADO");
    game_state = 2;
    draw_table();
}
static void finish_game(int result, int reason,
                        int winner)
{
    result_no = result;
    end_reason = reason;
    winner_no = winner;
    games++;
    if (result == 1) {
        wins_no++;
        set_msg("VOCE VENCEU!");
        beep(3);
    } else {
        deaths++;
        if (reason == 4)
            set_msg("VOCE DESISTIU");
        else
            set_msg("CPU VENCEU");
        beep(4);
    }
    game_state = 4;
    draw_table();
#ifdef SG6
    text_at(42, "M NOVA T TITULO", C_ACC);
#else
    panel_line(11, "M NOVA T TITULO", C_TXT);
#endif
    sync_score();
}
static int all_home(int player)
{
    int i;
    for (i = 0; i < 4; i++)
        if (pawn_pos[player * 4 + i] < 40)
            return 0;
    return 1;
}
static void next_turn(void)
{
    int guard;
    guard = 0;
    do {
        turn_no = (turn_no + 1) & 3;
        guard++;
    } while (!active_no[turn_no] && guard < 8);
    die_no = 0;
    legal_no = 0;
    legal_mask = 0;
    sel_pawn = -1;
    tries_no = 0;
    sub_state = (turn_no == 3) ? 0 : 2;
    ai_timer = 12;
    if (turn_no == 3)
        set_msg("SUA VEZ: ROLE");
    else
        set_msg("VEZ DA CPU");
}
/* aplica lance legal; redesenha casas afetadas */
static void apply_move(int player, int idx, int die)
{
    int from, dest, victim, ox, oy;
    from = pawn_pos[player * 4 + idx];
    dest = dest_of(player, idx, die);
    pawn_xy(player, idx, &ox, &oy);
    victim = -1;
    if (dest >= 0 && dest < 40)
        victim = pawn_at_track(track_of(player, dest));
    if (victim >= 0 && victim / 4 == player)
        victim = -1;
    pawn_pos[player * 4 + idx] = dest;
    cache_valid = 0;
    if (from < 0) exits_no++;
    if (victim >= 0) {
        pawn_pos[victim] = -1;
        captures_no++;
        draw_pawn_cell(victim / 4, victim % 4);
    }
    moves_no++;
    if (player != 3) cpu_moves++;
    last_player = player;
    last_from = from;
    last_to = dest;
    sel_pawn = -1;
    build_cache();
    draw_cell(ox, oy);
    draw_pawn_cell(player, idx);
    if (all_home(player)) {
        finish_game(player == 3 ? 1 : 2, 1, player);
        return;
    }
    if (victim >= 0)
        set_msg(player == 3 ? "CAPTUROU!"
                            : "CAPTURARAM VOCE");
    else if (from < 0)
        set_msg("SAIU DA BASE");
    else if (dest >= 40)
        set_msg("NA META!");
    else
        set_msg("MOVEU");
    beep(victim >= 0 ? 2 : 0);
    if (die == 6) {
        /* joga de novo */
        die_no = 0;
        legal_no = 0;
        legal_mask = 0;
        tries_no = 0;
        sub_state = (turn_no == 3) ? 0 : 2;
        ai_timer = 12;
        set_msg("SEIS: DE NOVO");
    } else {
        next_turn();
    }
    draw_hud();
}
/* rola o dado do jogador da vez; devolve
 * 1 se ha lance para escolher/aplicar */
static int do_roll(void)
{
    die_no = rng_next(6) + 1;
    rolls_no++;
    if (die_no == 6) sixes_no++;
    gen_legal(turn_no, die_no);
    if (legal_no > 0) {
        sel_idx = 0;
        sel_pawn = legal_list[0];
        sub_state = (turn_no == 3) ? 1 : 2;
        ai_timer = 10;
        if (turn_no == 3) {
            set_msg("ESCOLHA O PEAO");
            draw_pawn_cell(turn_no, sel_pawn);
        }
        draw_hud();
        return 1;
    }
    /* sem lance: 3 tentativas sem peao na pista */
    passes_no++;
    if (track_count(turn_no) == 0
        && die_no != 6 && tries_no < 2) {
        tries_no++;
        set_msg("TENTE DE NOVO");
        die_no = 0;
        sub_state = (turn_no == 3) ? 0 : 2;
        ai_timer = 12;
        draw_hud();
        return 0;
    }
    set_msg("SEM LANCE");
    beep(1);
    if (die_no == 6) {
        die_no = 0;
        tries_no = 0;
        sub_state = (turn_no == 3) ? 0 : 2;
        ai_timer = 12;
        draw_hud();
    } else {
        next_turn();
        draw_hud();
    }
    return 0;
}
static int cpu_score_move(int player, int idx, int die)
{
    int from, dest, s, victim, p, i, prog, dist;
    from = pawn_pos[player * 4 + idx];
    dest = dest_of(player, idx, die);
    s = dest * 2 + rng_next(8);
    if (from < 0) s += 45;
    if (from == 0 && base_count(player) > 0)
        s += 20;
    if (dest >= 40 && from < 40) s += 35;
    if (dest < 40) {
        victim = pawn_at_track(track_of(player, dest));
        if (victim >= 0 && victim / 4 != player)
            s += 60 + pawn_pos[victim];
        if (level_no >= 3) {
            /* perigo: inimigo 1..6 atras */
            for (p = 0; p < 4; p++) {
                if (p == player || !active_no[p])
                    continue;
                for (i = 0; i < 4; i++) {
                    prog = pawn_pos[p * 4 + i];
                    if (prog < 0 || prog >= 40)
                        continue;
                    dist = (track_of(player, dest)
                            - track_of(p, prog)
                            + 40) % 40;
                    if (dist >= 1 && dist <= 6)
                        s -= 18;
                }
            }
            /* sair do perigo tambem vale */
            if (from >= 0 && from < 40) {
                for (p = 0; p < 4; p++) {
                    if (p == player || !active_no[p])
                        continue;
                    for (i = 0; i < 4; i++) {
                        prog = pawn_pos[p * 4 + i];
                        if (prog < 0 || prog >= 40)
                            continue;
                        dist = (track_of(player, from)
                                - track_of(p, prog)
                                + 40) % 40;
                        if (dist >= 1 && dist <= 6)
                            s += 12;
                    }
                }
            }
        }
    }
    return s;
}
static void cpu_step(void)
{
    int i, best, best_i, s;
    if (die_no == 0) {
        do_roll();
        return;
    }
    if (legal_no <= 0) {
        die_no = 0;
        return;
    }
    if (level_no == 1) {
        best_i = legal_list[rng_next(legal_no)];
    } else {
        best = -10000;
        best_i = legal_list[0];
        for (i = 0; i < legal_no; i++) {
            s = cpu_score_move(turn_no,
                               legal_list[i], die_no);
            if (s > best) {
                best = s;
                best_i = legal_list[i];
            }
        }
    }
    apply_move(turn_no, best_i, die_no);
}
static void cycle_sel(int dir)
{
    int old;
    if (legal_no <= 0) return;
    old = sel_pawn;
    sel_idx += dir;
    if (sel_idx < 0) sel_idx = legal_no - 1;
    if (sel_idx >= legal_no) sel_idx = 0;
    sel_pawn = legal_list[sel_idx];
    if (old >= 0) draw_pawn_cell(turn_no, old);
    draw_pawn_cell(turn_no, sel_pawn);
    beep(2);
    sync_score();
}
static void play_frame(int input)
{
    int edge;
    if (prev_input < 0) {
        prev_input = input;
        return;
    }
    edge = input & ~prev_input;
    prev_input = input;
    if (game_state != 2) return;
    if (turn_no != 3) {
        ai_timer--;
        if (ai_timer <= 0) {
            ai_timer = 12;
            cpu_step();
        }
        sync_score();
        return;
    }
    if (!control_joystick_mode && ev_char == 'D') {
        finish_game(2, 4, -1);
        return;
    }
    if (sub_state == 0) {
        if (edge & MOVE_FIRE)
            do_roll();
    } else if (sub_state == 1) {
        if (edge & MOVE_LEFT) cycle_sel(-1);
        else if (edge & MOVE_RIGHT) cycle_sel(1);
        else if (edge & MOVE_UP) cycle_sel(-1);
        else if (edge & MOVE_DOWN) cycle_sel(1);
        else if (edge & MOVE_FIRE) {
            if (sel_pawn >= 0
                && dest_of(3, sel_pawn, die_no) >= 0)
                apply_move(3, sel_pawn, die_no);
            else {
                illegal_no++;
                set_msg("LANCE ILEGAL");
                beep(1);
                draw_hud();
            }
        }
    }
    sync_score();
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
    int p, i;
    games = 0;
    wins_no = 0;
    deaths = 0;
    draw_no = 0;
    score = 0;
    players_opt = 4;
    sound_opt = 1;
    level_no = 2;
    prev_input = 0;
    turn_no = 3;
    sub_state = 0;
    die_no = 0;
    legal_no = 0;
    legal_mask = 0;
    sel_pawn = -1;
    winner_no = -1;
    prev_state = 2;
    for (p = 0; p < 4; p++) {
        active_no[p] = 1;
        for (i = 0; i < 4; i++)
            pawn_pos[p * 4 + i] = -1;
        pawn_pos[p * 4] = 0;
    }
    scopy(msg_buf, "MENSCH");
    rng_state = 12307;
    game_state = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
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
        if (game_state == 0) {
            rng_state++;
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                players_opt++;
                if (players_opt > 4)
                    players_opt = 2;
                draw_title_status();
            } else if (ev_char == 'Z') {
                level_no++;
                if (level_no > 3) level_no = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                sound_opt = sound_opt ? 0 : 1;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9' || ev_char == 'Y'
                       || ev_char == '1' || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 4) {
            if (ev_char == 'T'
                && !control_joystick_mode) {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\'
                       || ev_char == '[') {
                setup_game();
            }
        } else if (game_state == 6) {
            if (ev_char == ':' && !control_joystick_mode) {
                game_state = prev_state;
                draw_table();
            } else if (ev_char == 'T'
                       && !control_joystick_mode) {
                draw_title();
                game_state = 0;
            } else if (control_joystick_mode
                       && (input & (MOVE_LEFT | MOVE_RIGHT))
                          == (MOVE_LEFT | MOVE_RIGHT)
                       && !(prev_input
                            & (MOVE_LEFT | MOVE_RIGHT))) {
                game_state = prev_state;
                draw_table();
            }
            prev_input = input;
        } else if (ev_char == ':'
                   && !control_joystick_mode
                   && game_state == 2) {
            prev_state = game_state;
            game_state = 6;
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, ": VOLTA T TITULO", C_TXT);
            prev_input = input;
        } else if (control_joystick_mode
                   && game_state == 2
                   && (input & (MOVE_LEFT | MOVE_RIGHT))
                      == (MOVE_LEFT | MOVE_RIGHT)
                   && !(prev_input
                        & (MOVE_LEFT | MOVE_RIGHT))) {
            prev_state = game_state;
            game_state = 6;
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, "ESQ+DIR VOLTA", C_TXT);
            prev_input = input;
        } else {
            play_frame(input);
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
