/*
 * SHUT THE BOX ZX81 -> MC-1000
 * Edicao ZX81 confirmada: "Close the
 * box" (nome britanico do mesmo jogo de
 * pub), Dunrobin Software, de John
 * Williamson, na fita Nim/Close the box
 * resenhada na Sinclair User 8 (nov.
 * 1982) e listada no indice MIA do
 * zx81stuff; tambem em Brainteasers
 * (Dunrobin, TS1000 16K) no catalogo
 * Timex/Sinclair Computers: "the old
 * English pub game close the box".
 * Slug shut-the-box ausente no
 * CATALOGO-ZX81.md (so Space Shuttle)
 * e no repo do conjunto.
 * Recriacao original das regras
 * publicas classicas, sem ROM, codigo
 * ou arte copiados: casas 1 a 9 (opcao
 * 12), dois dados, fecha combinacao de
 * casas abertas somando o total, sem
 * combinacao a vez acaba e os pontos
 * sao a soma das casas abertas; fechar
 * todas e 0 e vence a rodada na hora;
 * menor placar vence a rodada. Com
 * 7..9 (ou 7..12) fechadas pode rolar
 * um dado so. Voce contra 0 a 3 CPUs
 * (1 a 4 jogadores), 3 niveis.
 * Adaptacoes: fecha automatico ao
 * atingir a soma (marcar alem do total
 * e recusado); cada jogador tem a sua
 * caixa, refeita na sua vez.
 * Titulo: A jogadores, Z nivel,
 * 3 casas 9/12, 2 som, H ajuda,
 * M/ENTER teclado, fogo joystick 1
 * (Q = baixo; nao misture).
 * Jogo: M/fogo rola e marca a casa do
 * cursor, O/P ou A/Z move o cursor
 * (antes de rolar, alterna 1/2 dados
 * quando pode), digitos 1-9 marcam
 * direto (teclado), D desiste, : pausa
 * (teclado), esq+dir pausa (joystick).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 125, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito a cada varredura, desenho
 * incremental (so casas/dados que mudam).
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


/* -------- o jogo: shut the box -------- */
/* jogador 0 = voce, 1..3 = CPUs.
 * casas 1..tiles_opt abertas/fechadas
 * na caixa do jogador da vez. */
int game_state;   /* 0 titulo 1 ajuda 2 jogo
                     4 fim 6 pausa */
unsigned int score;
int games;
int level_no, players_opt, sound_opt;
int tiles_opt;    /* 9 ou 12 */
int result_no, end_reason;
int phase_no, wins_no, deaths;
int tile_open[12];
int sel_tile[12];
int scores_no[4];
int wins_arr[4];
int turn_no;      /* jogador da vez 0..3 */
int sub_state;    /* 0 rolar 1 escolher 2 cpu */
int die1_no, die2_no, dice_total;
int dice_no;      /* dados a rolar: 1 ou 2 */
int can_one;      /* pode rolar um dado */
int cursor_no;    /* casa 1..tiles_opt */
int open_mask, sel_mask;
int open_sum, sel_sum;
int rolls_no, shuts_no, stuck_no;
int shutbox_no, illegal_no, cpu_moves;
int round_no, winner_no, prev_state;
int last_player, last_score, last_mask;
int last_total, ai_timer, cpu_stage;
static int prev_input;
static unsigned int rng_state;
static char msg_buf[24];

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
static void recompute(void)
{
    int i;
    open_mask = 0;
    sel_mask = 0;
    open_sum = 0;
    sel_sum = 0;
    for (i = 0; i < tiles_opt; i++) {
        if (tile_open[i]) {
            open_mask |= 1 << i;
            open_sum += i + 1;
        }
        if (sel_tile[i]) {
            sel_mask |= 1 << i;
            sel_sum += i + 1;
        }
    }
    can_one = 1;
    for (i = 6; i < tiles_opt; i++)
        if (tile_open[i]) can_one = 0;
    if (!can_one) dice_no = 2;
}
static void sync_score(void)
{
    phase_no = (game_state == 4) ? 2
             : (game_state >= 2) ? 1 : 0;
    score = (unsigned int)(wins_no * 100
            + (45 - scores_no[0]));
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
/* existe subconjunto das abertas somando
 * o total? (busca exaustiva, 2^12) */
static int can_combo(int total)
{
    int m, i, s, lim;
    lim = 1 << tiles_opt;
    for (m = 1; m < lim; m++) {
        if (m & ~open_mask) continue;
        s = 0;
        for (i = 0; i < tiles_opt; i++)
            if (m & (1 << i)) s += i + 1;
        if (s == total) return 1;
    }
    return 0;
}

/* ---------------- desenho ---------------- */
static void draw_tile(int idx)
{
    char buf[4];
    int open_, sel, cur;
    open_ = tile_open[idx];
    sel = sel_tile[idx];
    cur = (cursor_no == idx + 1
           && turn_no == 0 && game_state == 2);
    num_to_str(buf, idx + 1);
#ifdef SG6
    {
        int px, py;
        unsigned char bgc, lc;
        px = 2 + idx * 5;
        py = 14;
        if (sel) bgc = 3;
        else if (open_) bgc = 1;
        else bgc = 2;
        rect_el(px, py, 5, 9, C_BG);
        rect_el(px, py, 4, 9, bgc);
        if (!open_)
            rect_el(px, py + 4, 4, 1, 4);
        lc = sel ? 1 : 4;
        if (idx + 1 < 10) {
            int r, col;
            unsigned int g;
            g = glyph_for(buf[0]);
            for (r = 0; r < 5; r++)
                for (col = 0; col < 3; col++)
                    if (((g >> (12 - r * 3)) & 7)
                        & (4 >> col))
                        sg_plot_el(px + col,
                                   py + 2 + r, lc);
        } else
            mini_text(px, py + 3, buf, lc);
        rect_el(px, py + 10, 5, 1,
                cur ? 3 : C_BG);
    }
#else
    {
        int px, py, tx;
        px = 4 + idx * 10;
        py = 48;
        rect(px, py, 10, 45, C_BG);
        if (sel) {
#ifdef MONO
            rect(px + 1, py, 8, 40, 0);
#else
            rect(px + 1, py, 8, 40, 3);
#endif
        } else if (open_) {
#ifdef MONO
            rect(px, py, 10, 1, 0);
            rect(px, py + 39, 10, 1, 0);
            rect(px, py, 1, 40, 0);
            rect(px + 9, py, 1, 40, 0);
#else
            rect(px + 1, py, 8, 40, 1);
#endif
        } else {
#ifdef MONO
            rect(px + 1, py + 34, 8, 4, 0);
#else
            rect(px + 1, py, 8, 40, 2);
            rect(px + 1, py + 34, 8, 4, 0);
#endif
        }
        tx = px + (idx + 1 < 10 ? 2 : 0);
        if (idx + 1 >= 10) tx = px - 2;
#ifdef MONO
        draw_text_xy(tx, py + 14, buf, sel ? 1 : 0);
#else
        /* aberta amarela: numero verde;
         * marcada vermelha/fechada azul:
         * numero amarelo */
        draw_text_xy(tx, py + 14, buf,
                     open_ && !sel ? 0 : 1);
#endif
        if (cur)
            rect(px, py + 42, 10, 3, C_ACC);
    }
#endif
}
static void draw_tiles(void)
{
    int i;
    for (i = 0; i < tiles_opt; i++)
        draw_tile(i);
}
/* dado com pontos; v=0 apaga */
static void draw_die(int slot, int v)
{
    static const char pip_x[7][6] = {
        {0,0,0,0,0,0}, {1,0,0,0,0,0},
        {0,2,0,0,0,0}, {0,1,2,0,0,0},
        {0,2,0,2,0,0}, {0,2,1,0,2,0},
        {0,2,0,2,0,2} };
    static const char pip_y[7][6] = {
        {0,0,0,0,0,0}, {1,0,0,0,0,0},
        {0,2,0,0,0,0}, {0,1,2,0,0,0},
        {0,0,2,2,0,0}, {0,0,1,2,2,0},
        {0,0,1,1,2,2} };
    int i;
#ifdef SG6
    {
        int px, py;
        px = 18 + slot * 16;
        py = 30;
        rect_el(px, py, 11, 9, v ? 1 : C_BG);
        for (i = 0; i < v; i++)
            rect_el(px + 1 + pip_x[v][i] * 4,
                    py + 1 + pip_y[v][i] * 3,
                    2, 2, 4);
    }
#else
    {
        int px, py;
        px = 34 + slot * 34;
        py = 100;
        rect(px, py, 28, 28, C_BG);
        if (v) {
#ifdef MONO
            rect(px, py, 28, 1, 0);
            rect(px, py + 27, 28, 1, 0);
            rect(px, py, 1, 28, 0);
            rect(px + 27, py, 1, 28, 0);
#else
            rect(px, py, 28, 28, 1);
#endif
            for (i = 0; i < v; i++)
                rect(px + 4 + pip_x[v][i] * 9,
                     py + 4 + pip_y[v][i] * 9,
                     5, 5, C_ACC);
        }
    }
#endif
}
static void draw_dice(void)
{
    draw_die(0, die1_no);
    draw_die(1, dice_no == 2 ? die2_no : 0);
}
static void draw_hud(void)
{
    char buf[24];
    char num[8];
    int i;
    scopy(buf, "SHUT BOX NIV");
    buf[12] = (char)('0' + level_no);
    buf[13] = 0;
    panel_line(0, buf, C_TXT);
    if (game_state == 4) {
        scopy(buf, msg_buf);
    } else if (turn_no == 0) {
        if (sub_state == 0) {
            scopy(buf, "ROLE ");
            buf[5] = (char)('0' + dice_no);
            buf[6] = 0;
            scat(buf, dice_no == 1 ? " DADO"
                                   : " DADOS");
        } else {
            scopy(buf, "TOTAL ");
            num_to_str(num, dice_total);
            scat(buf, num);
            scat(buf, " FALTA ");
            num_to_str(num, dice_total - sel_sum);
            scat(buf, num);
        }
    } else {
        scopy(buf, "CPU");
        buf[3] = (char)('0' + turn_no);
        buf[4] = 0;
        if (dice_total > 0) {
            scat(buf, " TOTAL ");
            num_to_str(num, dice_total);
            scat(buf, num);
        } else
            scat(buf, " PENSA");
    }
    panel_line(1, buf, C_ACC);
#ifdef SG6
    text_at(40, msg_buf, C_TXT);
#else
    panel_line(9, msg_buf, C_TXT);
#endif
    /* placar da rodada: V e CPUs */
    scopy(buf, "V:");
    if (scores_no[0] < 0) scat(buf, "--");
    else {
        num_to_str(num, scores_no[0]);
        scat(buf, num);
    }
    for (i = 1; i < players_opt; i++) {
        scat(buf, " C");
        num_to_str(num, i);
        scat(buf, num);
        scat(buf, ":");
        if (scores_no[i] < 0) scat(buf, "--");
        else {
            num_to_str(num, scores_no[i]);
            scat(buf, num);
        }
    }
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    panel_line(10, buf, C_ACC);
#endif
    sync_score();
}
static void draw_table(void)
{
    clear_screen();
    draw_tiles();
    draw_dice();
    draw_hud();
}
static void draw_title_status(void)
{
    char buf[24];
    scopy(buf, "A JOGADORES ");
    buf[12] = (char)('0' + players_opt);
    buf[13] = 0;
    panel_line(4, buf, C_TXT);
    scopy(buf, "Z NIV");
    buf[5] = (char)('0' + level_no);
    buf[6] = 0;
    scat(buf, " CASAS ");
    if (tiles_opt == 9) scat(buf, "9");
    else scat(buf, "12");
    panel_line(5, buf, C_ACC);
    panel_line(6, sound_opt ? "2 SOM 3 CASAS"
                            : "2 MUDO 3 CASAS",
               C_TXT);
    sync_score();
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "SHUT THE BOX", C_ACC);
    panel_line(1, "FECHE AS CASAS", C_TXT);
    panel_line(2, "SOME OS DADOS", C_ACC);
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
        "M ROLA OS DADOS",
        "FECHE A SOMA",
        "DIGITOS MARCAM",
        "SEM SOMA ACABA",
        "ABERTAS SAO PONTOS",
        "7 A 9: UM DADO" };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    { int i; for (i = 0; i < 6; i++)
        panel_line(2 + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT); }
    panel_line(9, "NAO MISTURE", C_TXT);
    panel_line(10, "E JOYSTICK", C_ACC);
    panel_line(11, "M VOLTA", C_TXT);
}

static void reset_box(void)
{
    int i;
    for (i = 0; i < 12; i++) {
        tile_open[i] = (i < tiles_opt) ? 1 : 0;
        sel_tile[i] = 0;
    }
    die1_no = 0;
    die2_no = 0;
    dice_total = 0;
    dice_no = 2;
    cursor_no = 1;
    recompute();
}
static void setup_game(void)
{
    int i;
    for (i = 0; i < 4; i++)
        scores_no[i] = -1;
    turn_no = 0;
    sub_state = 0;
    rolls_no = 0;
    shuts_no = 0;
    stuck_no = 0;
    illegal_no = 0;
    cpu_moves = 0;
    result_no = 0;
    end_reason = 0;
    winner_no = -1;
    last_player = -1;
    last_score = -1;
    last_mask = 0;
    last_total = 0;
    ai_timer = 12;
    cpu_stage = 0;
    prev_input = -1;
    reset_box();
    set_msg("ROLE OS DADOS");
    game_state = 2;
    draw_table();
}
static void finish_round(int winner, int reason)
{
    int i, best;
    winner_no = winner;
    end_reason = reason;
    games++;
    round_no++;
    if (winner >= 0) wins_arr[winner]++;
    if (winner == 0) {
        result_no = 1;
        wins_no++;
        set_msg(scores_no[0] == 0
                ? "CAIXA FECHADA!"
                : "VOCE VENCEU!");
        beep(3);
    } else if (reason == 4) {
        result_no = 2;
        deaths++;
        set_msg("VOCE DESISTIU");
        beep(4);
    } else {
        result_no = 2;
        deaths++;
        set_msg("CPU VENCEU");
        beep(4);
    }
    best = winner;
    (void)best;
    (void)i;
    game_state = 4;
    draw_table();
#ifdef SG6
    text_at(40, "M NOVA T TITULO", C_ACC);
#else
    panel_line(11, "M NOVA T TITULO", C_TXT);
#endif
    sync_score();
}
/* fim da vez do jogador atual: placar =
 * soma das abertas; caixa fechada (0)
 * vence na hora; senao passa a vez ou
 * fecha a rodada pelo menor placar */
static void end_turn(void)
{
    int i, best, bw;
    recompute();
    scores_no[turn_no] = open_sum;
    last_player = turn_no;
    last_score = open_sum;
    last_mask = open_mask;
    last_total = dice_total;
    if (open_sum == 0) {
        shutbox_no++;
        finish_round(turn_no, 1);
        return;
    }
    if (turn_no + 1 >= players_opt) {
        best = 999;
        bw = 0;
        for (i = 0; i < players_opt; i++)
            if (scores_no[i] < best) {
                best = scores_no[i];
                bw = i;
            }
        finish_round(bw, 2);
        return;
    }
    turn_no++;
    reset_box();
    sub_state = 2;
    cpu_stage = 0;
    ai_timer = 14;
    set_msg("VEZ DA CPU");
    draw_table();
}
/* fecha as casas marcadas (soma confere) */
static void apply_shut(void)
{
    int i;
    for (i = 0; i < tiles_opt; i++)
        if (sel_tile[i]) {
            tile_open[i] = 0;
            sel_tile[i] = 0;
            draw_tile(i);
        }
    shuts_no++;
    if (turn_no != 0) cpu_moves++;
    die1_no = 0;
    die2_no = 0;
    dice_total = 0;
    recompute();
    if (open_sum == 0) {
        set_msg("CAIXA FECHADA!");
        draw_dice();
        end_turn();
        return;
    }
    set_msg(turn_no == 0 ? "ROLE DE NOVO"
                         : "CPU FECHOU");
    beep(2);
    sub_state = (turn_no == 0) ? 0 : 2;
    cpu_stage = 0;
    ai_timer = 14;
    draw_dice();
    draw_hud();
}
/* rola os dados do jogador da vez */
static void do_roll(void)
{
    int i;
    for (i = 0; i < 12; i++) sel_tile[i] = 0;
    recompute();
    if (!can_one) dice_no = 2;
    die1_no = rng_next(6) + 1;
    die2_no = (dice_no == 2) ? rng_next(6) + 1 : 0;
    dice_total = die1_no + die2_no;
    rolls_no++;
    draw_dice();
    if (!can_combo(dice_total)) {
        stuck_no++;
        set_msg(turn_no == 0 ? "SEM COMBINACAO"
                             : "CPU TRAVOU");
        beep(1);
        draw_hud();
        end_turn();
        return;
    }
    sub_state = (turn_no == 0) ? 1 : 2;
    cpu_stage = 1;
    ai_timer = 14;
    set_msg(turn_no == 0 ? "FECHE A SOMA"
                         : "CPU ESCOLHE");
    draw_hud();
}
/* marca/desmarca casa (so aberta, sem
 * passar do total); ao atingir a soma,
 * fecha automatico */
static void toggle_tile(int idx)
{
    if (idx < 0 || idx >= tiles_opt) return;
    if (!tile_open[idx]) {
        illegal_no++;
        set_msg("CASA FECHADA");
        beep(1);
        draw_hud();
        return;
    }
    if (sel_tile[idx]) {
        sel_tile[idx] = 0;
        recompute();
        draw_tile(idx);
        beep(2);
        draw_hud();
        return;
    }
    if (sel_sum + idx + 1 > dice_total) {
        illegal_no++;
        set_msg("PASSA DA SOMA");
        beep(1);
        draw_hud();
        return;
    }
    sel_tile[idx] = 1;
    recompute();
    draw_tile(idx);
    beep(0);
    if (sel_sum == dice_total)
        apply_shut();
    else
        draw_hud();
}
/* CPU: escolhe subconjunto somando o
 * total. Nivel 1 ao acaso; 2 fecha as
 * casas altas; 3 tambem evita deixar
 * caixa sem saida provavel (avalia os
 * totais possiveis apos o fechamento) */
static int cpu_choose(void)
{
    int m, i, s, lim, best, best_m, cnt;
    int saved_open, saved_mask;
    lim = 1 << tiles_opt;
    best = -30000;
    best_m = 0;
    cnt = 0;
    saved_open = open_sum;
    saved_mask = open_mask;
    for (m = 1; m < lim; m++) {
        int sc, t, feas;
        if (m & ~saved_mask) continue;
        s = 0;
        for (i = 0; i < tiles_opt; i++)
            if (m & (1 << i)) s += i + 1;
        if (s != dice_total) continue;
        cnt++;
        if (level_no == 1) {
            if (rng_next(cnt) == 0) best_m = m;
            continue;
        }
        sc = 0;
        for (i = 0; i < tiles_opt; i++)
            if (m & (1 << i)) sc += (i + 1) * (i + 1);
        if (level_no >= 3) {
            /* simula fechar e conta totais
             * de 2 dados ainda alcancaveis */
            open_mask = saved_mask & ~m;
            feas = 0;
            for (t = 2; t <= 12; t++)
                if (can_combo(t)) feas += 6;
            if (can_one || saved_open - s <= 6) {
                for (t = 1; t <= 6; t++)
                    if (can_combo(t)) feas += 3;
            }
            open_mask = saved_mask;
            sc += feas;
            if (saved_open - s == 0) sc += 5000;
        }
        sc += rng_next(4);
        if (sc > best) {
            best = sc;
            best_m = m;
        }
    }
    open_mask = saved_mask;
    recompute();
    return best_m;
}
static void cpu_step(void)
{
    int m, i;
    if (cpu_stage == 0) {
        /* decide 1 ou 2 dados: com um dado
         * quando a soma aberta e baixa */
        recompute();
        if (can_one && level_no >= 2
            && open_sum <= 12)
            dice_no = 1;
        else if (can_one && level_no == 1
                 && rng_next(2) == 0)
            dice_no = 1;
        else
            dice_no = 2;
        do_roll();
        return;
    }
    m = cpu_choose();
    if (m == 0) {   /* nao deve ocorrer */
        end_turn();
        return;
    }
    for (i = 0; i < tiles_opt; i++)
        if (m & (1 << i)) {
            sel_tile[i] = 1;
            draw_tile(i);
        }
    recompute();
    draw_hud();
    cpu_stage = 2;
    ai_timer = 10;
}
static void move_cursor(int dir)
{
    int old;
    old = cursor_no;
    cursor_no += dir;
    if (cursor_no < 1) cursor_no = tiles_opt;
    if (cursor_no > tiles_opt) cursor_no = 1;
    draw_tile(old - 1);
    draw_tile(cursor_no - 1);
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
    if (turn_no != 0) {
        ai_timer--;
        if (ai_timer <= 0) {
            ai_timer = 12;
            if (cpu_stage == 2) {
                cpu_stage = 0;
                apply_shut();
            } else
                cpu_step();
        }
        sync_score();
        return;
    }
    if (!control_joystick_mode) {
        if (ev_char == 'D') {
            finish_round(-1, 4);
            return;
        }
        if (sub_state == 1
            && ev_char >= '1' && ev_char <= '9') {
            cursor_no = ev_char - '0';
            if (cursor_no <= tiles_opt) {
                draw_tiles();
                toggle_tile(cursor_no - 1);
            }
            sync_score();
            return;
        }
    }
    if (sub_state == 0) {
        if (edge & MOVE_LEFT) {
            if (can_one) {
                dice_no = (dice_no == 1) ? 2 : 1;
                set_msg(dice_no == 1
                        ? "UM DADO" : "DOIS DADOS");
                beep(2);
                draw_hud();
            } else
                move_cursor(-1);
        } else if (edge & MOVE_RIGHT) {
            if (can_one) {
                dice_no = (dice_no == 1) ? 2 : 1;
                set_msg(dice_no == 1
                        ? "UM DADO" : "DOIS DADOS");
                beep(2);
                draw_hud();
            } else
                move_cursor(1);
        } else if (edge & MOVE_UP)
            move_cursor(-1);
        else if (edge & MOVE_DOWN)
            move_cursor(1);
        else if (edge & MOVE_FIRE)
            do_roll();
    } else if (sub_state == 1) {
        if (edge & MOVE_LEFT) move_cursor(-1);
        else if (edge & MOVE_RIGHT) move_cursor(1);
        else if (edge & MOVE_UP) move_cursor(-1);
        else if (edge & MOVE_DOWN) move_cursor(1);
        else if (edge & MOVE_FIRE)
            toggle_tile(cursor_no - 1);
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
    int i;
    games = 0;
    wins_no = 0;
    deaths = 0;
    round_no = 0;
    shutbox_no = 0;
    score = 0;
    players_opt = 2;
    sound_opt = 1;
    level_no = 2;
    tiles_opt = 9;
    prev_input = 0;
    turn_no = 0;
    sub_state = 0;
    winner_no = -1;
    prev_state = 2;
    for (i = 0; i < 4; i++) {
        scores_no[i] = -1;
        wins_arr[i] = 0;
    }
    reset_box();
    scopy(msg_buf, "SHUT THE BOX");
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
                    players_opt = 1;
                draw_title_status();
            } else if (ev_char == 'Z') {
                level_no++;
                if (level_no > 3) level_no = 1;
                draw_title_status();
            } else if (ev_char == '3') {
                tiles_opt = (tiles_opt == 9)
                          ? 12 : 9;
                reset_box();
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
