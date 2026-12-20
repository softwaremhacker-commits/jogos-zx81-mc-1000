/*
 * ZX CHESS II ZX81 -> CCE MC-1000
 * Troca declarada: Diplomacy nao se confirmou
 * como edicao ZX81 nas buscas publicas
 * (NVG/WOS, zx81stuff, Sinclair Library,
 * Timex/Sinclair Computers, Spectrum
 * Computing): as edicoes conhecidas sao
 * ZX Spectrum (Virgin/Leisure Genius),
 * PC/TRS-80/C64 (Avalon Hill, 1984) e o
 * Diplomacy Games Master do Sinclair QL.
 * Substituto confirmado: ZX Chess II, da
 * Artic Computing, 1981, ZX81 16K (Sinclair
 * Library/ZXDB; resenhas na ZX Computing
 * n. 3, out/1982, e Sinclair User). Slug
 * zx-chess-ii ausente no CATALOGO-ZX81.md,
 * no repo e nas pastas da sequencia 123
 * (risk, jeopardy, family-quiz).
 * Recriacao original das regras publicas do
 * xadrez, sem ROM, codigo ou arte copiados:
 * voce contra a CPU, brancas ou pretas,
 * 3 niveis, roque, en passant, promocao
 * automatica a dama (declarado), xeque,
 * xeque-mate, afogamento e empate por
 * 100 meios-lances sem captura nem peao.
 * Pecas P C B T D R (peao, cavalo, bispo,
 * torre, dama, rei); placa clara = brancas,
 * placa escura = pretas na RG6.
 * Titulo: A cor, Z nivel, 2 som, H ajuda,
 * M/ENTER teclado, fogo joystick 1
 * (Q = baixo do joystick; nao misture).
 * Jogo: O/P/A/Z ou joystick movem o cursor,
 * M/fogo seleciona e move, D desiste,
 * : pausa (teclado), esq+dir pausa (joy).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 123, conjunto ZX 81 - MC 1000.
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
    d = ey / 3;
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
        d = y / 3;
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


/* ---------------- o jogo: 3 card brag ---------------- */
#if defined(SG6)
#define C_SEL 3
#elif defined(MONO)
#define C_SEL 0
#else
#define C_SEL 3
#endif
/* ---------------- o jogo: zx chess ii ---------------- */

int game_state;   /* 0 titulo 1 ajuda 2 jogo
                     4 fim 6 pausa */
unsigned int score;
int games;
int level_no, start_opt, sound_opt;
int result_no, end_reason;
int phase_no, wins_no, deaths;
char board_no[64]; /* +1..6 brancas, -1..-6 pretas
                     1P 2C 3B 4T 5D 6R; casa
                     0=a8 ... 63=h1 */
int turn_no;      /* 1 brancas, -1 pretas */
int player_color; /* 1 ou -1 */
int cursor_sq, sel_sq, last_from, last_to;
int move_no, captures_no, cpu_moves;
int check_no, illegal_no, legal_no;
int castle_no;    /* bits 1 RK 2 RQ 4 rK 8 rQ */
int ep_sq;        /* casa en passant ou -1 */
int halfmove_no, material_no, promo_no;
int castle_moves, ep_moves, ai_timer;
int winner_no, prev_state, draw_no;

static int prev_input;
static unsigned int rng_state;
static char msg_buf[24];
static unsigned char mv_from[2][72];
static unsigned char mv_to[2][72];
static unsigned char mv_flag[2][72];
static char undo_cap[2];
static char undo_castle[2];
static char undo_ep[2];
static unsigned char undo_half[2];

static const char piece_ch[8] = " PCBTDR";
static const int piece_val[13] =
    {-20000, -900, -500, -330, -320, -100, 0,
     100, 320, 330, 500, 900, 20000};
static const char knight_d[8][2] = {
    {1,2},{2,1},{2,-1},{1,-2},
    {-1,-2},{-2,-1},{-2,1},{-1,2} };
static const char king_d[8][2] = {
    {1,0},{1,1},{0,1},{-1,1},
    {-1,0},{-1,-1},{0,-1},{1,-1} };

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
#define abs_i(v) ((v) < 0 ? -(v) : (v))
#define color_of(p) ((p) > 0 ? 1 : ((p) < 0 ? -1 : 0))
static int material_diff(void)
{
    int i, s;
    s = 0;
    for (i = 0; i < 64; i++)
        if (board_no[i] > 0)
            s += piece_val[board_no[i]];
        else if (board_no[i] < 0)
            s -= piece_val[-board_no[i]];
    return s;
}
static int evaluate(int side);
static void sync_score(void)
{
    phase_no = (game_state == 4) ? 2
             : (game_state >= 2) ? 1 : 0;
    score = (unsigned int)(1000
        + material_no * player_color / 10);
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

/* casa atacada pela cor by? */
static int attacked(int sq, int by)
{
    int x, y, i, nx, ny, p, d;
    x = sq & 7; y = sq >> 3;
    /* peoes: brancas atacam para y-1 */
    ny = (by > 0) ? y + 1 : y - 1;
    if (ny >= 0 && ny < 8) {
        if (x > 0 && board_no[ny * 8 + x - 1] == by)
            return 1;
        if (x < 7 && board_no[ny * 8 + x + 1] == by)
            return 1;
    }
    for (i = 0; i < 8; i++) {
        nx = x + knight_d[i][0];
        ny = y + knight_d[i][1];
        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8
            && board_no[ny * 8 + nx] == by * 2)
            return 1;
        nx = x + king_d[i][0];
        ny = y + king_d[i][1];
        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8
            && board_no[ny * 8 + nx] == by * 6)
            return 1;
    }
    for (d = 0; d < 8; d++) {
        nx = x; ny = y;
        for (;;) {
            nx += king_d[d][0]; ny += king_d[d][1];
            if (nx < 0 || nx > 7 || ny < 0 || ny > 7)
                break;
            p = board_no[ny * 8 + nx];
            if (p != 0) {
                if ((d % 2 == 0
                     && (p == by * 4 || p == by * 5))
                    || (d % 2 == 1
                        && (p == by * 3 || p == by * 5)))
                    return 1;
                break;
            }
        }
    }
    return 0;
}
static int in_check(int side)
{
    int i;
    for (i = 0; i < 64; i++)
        if (board_no[i] == side * 6)
            return attacked(i, -side);
    return 1;
}

static int gen_n;
static void add_move(int ply, int from, int to, int flag)
{
    if (gen_n >= 71) return;
    mv_from[ply][gen_n] = (unsigned char)from;
    mv_to[ply][gen_n] = (unsigned char)to;
    mv_flag[ply][gen_n] = (unsigned char)flag;
    gen_n++;
}
/* gera lances pseudo-legais de side em mv_*[ply].
 * flag: 0 normal 1 roque-rei 2 roque-dama
 *       3 en passant 4 promocao */
static int gen_moves(int side, int ply)
{
    int sq, x, y, p, t, nx, ny, i, d, dir;
    int start_row, promo_row, q;
    gen_n = 0;
    dir = (side > 0) ? -1 : 1;
    start_row = (side > 0) ? 6 : 1;
    promo_row = (side > 0) ? 0 : 7;
    for (sq = 0; sq < 64; sq++) {
        p = board_no[sq];
        if (color_of(p) != side) continue;
        t = abs_i(p); x = sq & 7; y = sq >> 3;
        if (t == 1) {
            ny = y + dir;
            if (board_no[ny * 8 + x] == 0) {
                add_move(ply, sq, ny * 8 + x,
                         ny == promo_row ? 4 : 0);
                if (y == start_row
                    && board_no[(y + 2 * dir) * 8 + x] == 0)
                    add_move(ply, sq,
                             (y + 2 * dir) * 8 + x, 0);
            }
            for (i = -1; i <= 1; i += 2) {
                nx = x + i; ny = y + dir;
                if (nx < 0 || nx > 7) continue;
                q = board_no[ny * 8 + nx];
                if (color_of(q) == -side)
                    add_move(ply, sq, ny * 8 + nx,
                             ny == promo_row ? 4 : 0);
                else if (ny * 8 + nx == ep_sq)
                    add_move(ply, sq, ny * 8 + nx, 3);
            }
        } else if (t == 2 || t == 6) {
            for (i = 0; i < 8; i++) {
                if (t == 2) {
                    nx = x + knight_d[i][0];
                    ny = y + knight_d[i][1];
                } else {
                    nx = x + king_d[i][0];
                    ny = y + king_d[i][1];
                }
                if (nx < 0 || nx > 7 || ny < 0 || ny > 7)
                    continue;
                if (color_of(board_no[ny * 8 + nx]) != side)
                    add_move(ply, sq, ny * 8 + nx, 0);
            }
            if (t == 6) {
                int home, kb, qb;
                home = (side > 0) ? 60 : 4;
                kb = (side > 0) ? 1 : 4;
                qb = (side > 0) ? 2 : 8;
                if (sq == home && !in_check(side)) {
                    if ((castle_no & kb)
                        && board_no[home + 1] == 0
                        && board_no[home + 2] == 0
                        && board_no[home + 3] == side * 4
                        && !attacked(home + 1, -side)
                        && !attacked(home + 2, -side))
                        add_move(ply, sq, home + 2, 1);
                    if ((castle_no & qb)
                        && board_no[home - 1] == 0
                        && board_no[home - 2] == 0
                        && board_no[home - 3] == 0
                        && board_no[home - 4] == side * 4
                        && !attacked(home - 1, -side)
                        && !attacked(home - 2, -side))
                        add_move(ply, sq, home - 2, 2);
                }
            }
        } else {
            for (d = 0; d < 8; d++) {
                int dx, dy;
                if (d % 2 == 1 && t == 4) continue;
                if (d % 2 == 0 && t == 3) continue;
                dx = king_d[d][0];
                dy = king_d[d][1];
                nx = x; ny = y;
                for (;;) {
                    nx += dx; ny += dy;
                    if (nx < 0 || nx > 7
                        || ny < 0 || ny > 7)
                        break;
                    q = board_no[ny * 8 + nx];
                    if (color_of(q) == side) break;
                    add_move(ply, sq, ny * 8 + nx, 0);
                    if (q != 0) break;
                }
            }
        }
    }
    return gen_n;
}

static void make_move(int ply, int from, int to, int flag)
{
    int p, side;
    p = board_no[from];
    side = color_of(p);
    undo_cap[ply] = board_no[to];
    undo_castle[ply] = castle_no;
    undo_ep[ply] = ep_sq;
    undo_half[ply] = halfmove_no;
    if (flag == 3) {
        undo_cap[ply] = board_no[to - ((side > 0) ? -8 : 8)];
        board_no[to - ((side > 0) ? -8 : 8)] = 0;
    }
    board_no[to] = p;
    board_no[from] = 0;
    if (flag == 4) board_no[to] = side * 5;
    if (flag == 1) {
        board_no[to - 1] = board_no[to + 1];
        board_no[to + 1] = 0;
    }
    if (flag == 2) {
        board_no[to + 1] = board_no[to - 2];
        board_no[to - 2] = 0;
    }
    if (abs_i(p) == 6) {
        if (side > 0) castle_no &= ~3;
        else castle_no &= ~12;
    }
    if (from == 63 || to == 63) castle_no &= ~1;
    if (from == 56 || to == 56) castle_no &= ~2;
    if (from == 7 || to == 7) castle_no &= ~4;
    if (from == 0 || to == 0) castle_no &= ~8;
    ep_sq = -1;
    if (abs_i(p) == 1 && abs_i(to - from) == 16)
        ep_sq = (from + to) / 2;
    if (abs_i(p) == 1 || undo_cap[ply] != 0)
        halfmove_no = 0;
    else
        halfmove_no++;
}
static void unmake_move(int ply, int from, int to, int flag)
{
    int p, side;
    p = board_no[to];
    side = color_of(p);
    if (flag == 4) p = side;
    board_no[from] = p;
    board_no[to] = (flag == 3) ? 0 : undo_cap[ply];
    if (flag == 3)
        board_no[to - ((side > 0) ? -8 : 8)]
            = undo_cap[ply];
    if (flag == 1) {
        board_no[to + 1] = board_no[to - 1];
        board_no[to - 1] = 0;
    }
    if (flag == 2) {
        board_no[to - 2] = board_no[to + 1];
        board_no[to + 1] = 0;
    }
    castle_no = undo_castle[ply];
    ep_sq = undo_ep[ply];
    halfmove_no = undo_half[ply];
}
/* lance legal? devolve flag ou -1 */
static int legal_flag(int side, int from, int to)
{
    int n, i, ok;
    n = gen_moves(side, 0);
    for (i = 0; i < n; i++) {
        if (mv_from[0][i] == from && mv_to[0][i] == to) {
            make_move(0, from, to, mv_flag[0][i]);
            ok = in_check(side) ? 0 : 1;
            unmake_move(0, from, to, mv_flag[0][i]);
            if (ok) return mv_flag[0][i];
            return -1;
        }
    }
    return -1;
}
static int count_legal(int side)
{
    int n, i, c;
    n = gen_moves(side, 0);
    c = 0;
    for (i = 0; i < n; i++) {
        make_move(0, mv_from[0][i], mv_to[0][i],
                  mv_flag[0][i]);
        if (!in_check(side)) c++;
        unmake_move(0, mv_from[0][i], mv_to[0][i],
                    mv_flag[0][i]);
    }
    return c;
}
static int evaluate(int side)
{
    int i, s, p, y;
    s = 0;
    for (i = 0; i < 64; i++) {
        p = board_no[i];
        if (p == 0) continue;
        y = i >> 3;
        s += piece_val[p + 6];
        if (abs_i(p) == 1)
            s += color_of(p)
               * ((p > 0) ? (6 - y) * 4 : (y - 1) * 4);
    }
    return s * side;
}

static void draw_cell(int sq)
{
    int x, y, p, light;
    char buf[2];
    x = sq & 7; y = sq >> 3;
    p = board_no[sq];
    light = ((x + y) % 2 == 0) ? 1 : 0;
    buf[0] = piece_ch[abs_i(p)];
    buf[1] = 0;
#ifdef SG6
    /* SG6: cor por byte (2 elementos); peca e
     * placa amarela (brancas) ou vermelha
     * (pretas) com a letra em preto (apagada),
     * casas vazias verde/azul */
    rect_el(16 + x * 4, 12 + y * 3, 4, 3,
            p > 0 ? 1 : p < 0 ? 3 : light ? 0 : 2);
    if (p != 0)
        mini_text(16 + x * 4, 12 + y * 3, buf, 4);
    if (sq == sel_sq)
        rect_el(16 + x * 4, 12 + y * 3, 4, 1, 4);
    if (sq == cursor_sq) {
        rect_el(16 + x * 4, 12 + y * 3 + 2, 4, 1, 4);
        rect_el(16 + x * 4, 12 + y * 3, 1, 3, 4);
    }
#else
    {
        int px, py;
        px = 16 + x * 12; py = 32 + y * 12;
#ifdef MONO
        rect(px, py, 12, 12, light ? 1 : 0);
        if (p != 0) {
            rect(px + 1, py + 1, 10, 10,
                 (p > 0) ? 1 : 0);
            draw_text_xy(px + 3, py + 1, buf,
                         (p > 0) ? 0 : 1);
        }
        if (sq == sel_sq)
            rect(px, py, 12, 2, 0);
        if (sq == cursor_sq) {
            rect(px, py + 10, 12, 2, light ? 0 : 1);
            rect(px, py, 2, 12, light ? 0 : 1);
        }
#else
        rect(px, py, 12, 12, light ? 0 : 2);
        if (p != 0)
            draw_text_xy(px + 3, py + 1, buf,
                         (p > 0) ? 1 : 3);
        if (sq == sel_sq)
            rect(px, py, 12, 2, C_SEL);
        if (sq == cursor_sq) {
            rect(px, py + 10, 12, 2, C_SEL);
            rect(px, py, 2, 12, C_SEL);
        }
#endif
    }
#endif
}
static void draw_hud(void)
{
    char buf[24];
    material_no = evaluate(1);
    scopy(buf, "CHESS II NIVEL ");
    buf[15] = (char)('0' + level_no);
    buf[16] = 0;
    panel_line(0, buf, C_TXT);
    scopy(buf, (turn_no > 0) ? "BRANCAS LANCE "
                              : "PRETAS LANCE ");
    { char num[8];
      num_to_str(num, move_no / 2 + 1);
      scat(buf, num); }
    if (check_no) scat(buf, " XEQUE!");
    panel_line(1, buf, C_ACC);
#ifdef SG6
    panel_line(10, msg_buf, C_TXT);
#else
    panel_line(8, msg_buf, C_TXT);
#endif
    scopy(buf, (player_color > 0)
          ? "VOCE BRANCAS "
          : "VOCE PRETAS ");
    { char num[8];
      num_to_str(num, captures_no);
      scat(buf, num); }
#ifdef SG6
    panel_line(11, buf, C_ACC);
#else
    panel_line(9, buf, C_ACC);
#endif
    sync_score();
}
static void draw_table(void)
{
    int i;
    clear_screen();
    for (i = 0; i < 64; i++) draw_cell(i);
    draw_hud();
}
static void draw_title_status(void)
{
    char buf[24];
    scopy(buf, "A COR ");
    scat(buf, start_opt ? "BRANCAS" : "PRETAS");
    panel_line(5, buf, C_TXT);
    scopy(buf, "Z NIVEL");
    buf[7] = (char)('0' + level_no);
    buf[8] = 0;
    scat(buf, sound_opt ? " SOM SIM" : " SOM NAO");
    panel_line(6, buf, C_ACC);
    sync_score();
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "ZX CHESS II", C_ACC);
    panel_line(1, "XADREZ X CPU", C_TXT);
    panel_line(2, "ROQUE EN PASSANT", C_ACC);
    panel_line(4, "P C B T D R", C_ACC);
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
    static const char *const ls[5] = {
        "CURSOR NA PECA",
        "M SELECIONA MOVE",
        "P C B T D R",
        "PROMOVE A DAMA",
        "D DESISTE PAUSA" };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    { int i; for (i = 0; i < 5; i++)
        panel_line(2 + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT); }
    panel_line(9, "NAO MISTURE", C_TXT);
    panel_line(10, "E JOYSTICK", C_ACC);
    panel_line(11, "M VOLTA", C_TXT);
}

static void setup_game(void)
{
    static const char back[8] = {4,2,3,5,6,3,2,4};
    int i;
    for (i = 0; i < 64; i++) board_no[i] = 0;
    for (i = 0; i < 8; i++) {
        board_no[i] = -back[i];
        board_no[8 + i] = -1;
        board_no[48 + i] = 1;
        board_no[56 + i] = back[i];
    }
    player_color = start_opt ? 1 : -1;
    turn_no = 1;
    cursor_sq = (player_color > 0) ? 52 : 12;
    sel_sq = -1; last_from = -1; last_to = -1;
    move_no = 0; captures_no = 0; cpu_moves = 0;
    check_no = 0; illegal_no = 0;
    castle_no = 15; ep_sq = -1; halfmove_no = 0;
    promo_no = 0; castle_moves = 0; ep_moves = 0;
    result_no = 0; end_reason = 0; winner_no = -1;
    legal_no = count_legal(turn_no);
    ai_timer = 18;
    prev_input = -1; /* tecla de inicio nao seleciona */
    set_msg(player_color > 0
            ? "SUA VEZ: BRANCAS"
            : "CPU COMECA");
    game_state = 2;
    draw_table();
}
static void finish_game(int result, int reason)
{
    result_no = result;
    end_reason = reason;
    games++;
    if (result == 1) {
        wins_no++; winner_no = 0;
        set_msg("VOCE VENCEU!");
        beep(3);
    } else if (result == 2) {
        deaths++; winner_no = 1;
        set_msg("CPU VENCEU");
        beep(4);
    } else {
        draw_no++; winner_no = -1;
        set_msg("EMPATE");
        beep(2);
    }
    game_state = 4;
    draw_table();
    panel_line(10, msg_buf, C_ACC);
    panel_line(11, "M NOVA T TITULO", C_TXT);
    sync_score();
}
/* aplica lance ja validado e redesenha
 * so as casas afetadas */
static void apply_move(int from, int to, int flag)
{
    int cap, side;
    cap = board_no[to];
    if (flag == 3) cap = 1;
    side = turn_no;
    make_move(0, from, to, flag);
    if (cap != 0) captures_no++;
    if (flag == 1 || flag == 2) castle_moves++;
    if (flag == 3) ep_moves++;
    if (flag == 4) promo_no++;
    last_from = from; last_to = to;
    sel_sq = -1;
    move_no++;
    turn_no = -turn_no;
    check_no = in_check(turn_no);
    legal_no = count_legal(turn_no);
    cursor_sq = to;
    draw_cell(from);
    draw_cell(to);
    if (flag == 1) { draw_cell(to + 1); draw_cell(to - 1); }
    if (flag == 2) { draw_cell(to - 2); draw_cell(to + 1); }
    if (flag == 3)
        draw_cell(to - ((side > 0) ? -8 : 8));
    if (legal_no == 0) {
        if (check_no)
            finish_game(side == player_color ? 1 : 2, 1);
        else
            finish_game(3, 2);
        return;
    }
    if (halfmove_no >= 100) {
        finish_game(3, 3);
        return;
    }
    if (check_no) set_msg("XEQUE!");
    else if (flag) set_msg(flag == 3 ? "EN PASSANT"
        : flag == 4 ? "PROMOVEU DAMA" : "ROQUE");
    else if (cap) set_msg("CAPTURA");
    else set_msg(turn_no == player_color
                 ? "SUA VEZ" : "CPU PENSA");
    beep(cap != 0 ? 2 : 0);
    ai_timer = 18;
    draw_hud();
}
static int cpu_choose(void)
{
    int n, i, j, m, best, best_i, val, reply;
    int side, noise;
    side = turn_no;
    n = gen_moves(side, 0);
    best = -30000; best_i = -1;
    noise = (level_no == 1) ? 60 : 4;
    for (i = 0; i < n; i++) {
        make_move(0, mv_from[0][i], mv_to[0][i],
                  mv_flag[0][i]);
        if (in_check(side)) {
            unmake_move(0, mv_from[0][i], mv_to[0][i],
                        mv_flag[0][i]);
            continue;
        }
        val = evaluate(side);
        if (level_no >= 2) {
            m = gen_moves(-side, 1);
            reply = 30000;
            for (j = 0; j < m; j++) {
                make_move(1, mv_from[1][j],
                          mv_to[1][j], mv_flag[1][j]);
                if (!in_check(-side)) {
                    int v2;
                    v2 = evaluate(side);
                    if (v2 < reply) reply = v2;
                }
                unmake_move(1, mv_from[1][j],
                            mv_to[1][j],
                            mv_flag[1][j]);
            }
            if (reply != 30000) val = reply;
            else if (in_check(-side)) val += 5000;
        }
        unmake_move(0, mv_from[0][i], mv_to[0][i],
                    mv_flag[0][i]);
        val += rng_next(noise);
        if (val > best) { best = val; best_i = i; }
    }
    return best_i;
}
static void cpu_move(void)
{
    int i, from, to, flag;
    i = cpu_choose();
    if (i < 0) return;
    from = mv_from[0][i];
    to = mv_to[0][i];
    flag = mv_flag[0][i];
    cpu_moves++;
    apply_move(from, to, flag);
}
static void human_confirm(void)
{
    int flag;
    if (sel_sq < 0) {
        if (color_of(board_no[cursor_sq])
            == player_color) {
            sel_sq = cursor_sq;
            beep(2);
            draw_cell(sel_sq);
            set_msg("DESTINO E M");
            draw_hud();
        } else {
            illegal_no++;
            set_msg("ESCOLHA SUA PECA");
            beep(1);
            draw_hud();
        }
        return;
    }
    if (cursor_sq == sel_sq) {
        int old;
        old = sel_sq; sel_sq = -1;
        draw_cell(old);
        set_msg("SUA VEZ");
        draw_hud();
        return;
    }
    if (color_of(board_no[cursor_sq]) == player_color) {
        int old;
        old = sel_sq; sel_sq = cursor_sq;
        draw_cell(old); draw_cell(sel_sq);
        beep(2);
        return;
    }
    flag = legal_flag(player_color, sel_sq, cursor_sq);
    if (flag < 0) {
        illegal_no++;
        set_msg("LANCE ILEGAL");
        beep(1);
        draw_hud();
        return;
    }
    apply_move(sel_sq, cursor_sq, flag);
}
static void move_cursor(int dx, int dy)
{
    int old, x, y;
    old = cursor_sq;
    x = (cursor_sq & 7) + dx;
    y = (cursor_sq >> 3) + dy;
    if (x < 0) x = 0;
    if (x > 7) x = 7;
    if (y < 0) y = 0;
    if (y > 7) y = 7;
    cursor_sq = y * 8 + x;
    if (cursor_sq != old) {
        draw_cell(old);
        draw_cell(cursor_sq);
        beep(2);
    }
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
    if (turn_no != player_color) {
        ai_timer--;
        if (ai_timer <= 0) cpu_move();
        sync_score();
        return;
    }
    if (!control_joystick_mode && ev_char == 'D') {
        finish_game(2, 4);
        return;
    }
    if (edge & MOVE_LEFT) move_cursor(-1, 0);
    else if (edge & MOVE_RIGHT) move_cursor(1, 0);
    else if (edge & MOVE_UP) move_cursor(0, -1);
    else if (edge & MOVE_DOWN) move_cursor(0, 1);
    else if (edge & MOVE_FIRE) human_confirm();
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
    int i;
    games = 0; wins_no = 0;
    score = 1000;
    start_opt = 1; sound_opt = 1;
    level_no = 2; prev_input = 0;
    turn_no = 1; player_color = 1;
    cursor_sq = 52; sel_sq = -1;
    last_from = -1; last_to = -1;
    legal_no = 20; castle_no = 15; ep_sq = -1;
    winner_no = -1; prev_state = 2;
    for (i = 0; i < 64; i++) board_no[i] = 0;
    scopy(msg_buf, "ZX CHESS II");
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
    ticks = 0; next_frame = 0; input_reset();
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input;
        poll_input(); input = read_input();
        if (game_state == 0) {
            rng_state++;
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                start_opt = start_opt ? 0 : 1;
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
                draw_title(); game_state = 0;
            }
        } else if (game_state == 4) {
            if (ev_char == 'T'
                && !control_joystick_mode) {
                draw_title(); game_state = 0;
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
                draw_title(); game_state = 0;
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
                   && (game_state == 2)) {
            prev_state = game_state;
            game_state = 6;
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, ": VOLTA T TITULO", C_TXT);
            prev_input = input;
        } else if (control_joystick_mode
                   && (game_state == 2)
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
