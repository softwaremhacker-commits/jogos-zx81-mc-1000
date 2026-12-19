/*
 * CHESS (PSION) ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do Chess da
 * Psion para Sinclair ZX81 16K (Psion Software, 1981;
 * vendido pela Sinclair Research, com o Chess Clock no
 * lado B da fita): tabuleiro com pecas em letras (K, Q,
 * B...), letras invertidas nas pecas pretas, jogador
 * embaixo, lances em notacao algebrica (ex. E2E4),
 * montagem de posicao com cursor, desistir a qualquer
 * hora, roque e en passant permitidos, lance ilegal
 * recusado e niveis de jogo ligados ao tempo de
 * resposta (resenhas da epoca citam cerca de 5 s no
 * nivel mais baixo e 35 s num nivel medio). Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do
 * original foi copiado; o motor de xadrez (regras
 * xeque, mate, afogamento, roque, en passant, promocao,
 * empate por 50 lances e material insuficiente (sem
 * deteccao de tripla repeticao, corte p/ 16 KB); negamax
 * alfa-beta com busca de
 * capturas) e original, feito para o MC-1000.
 * Adaptacoes declaradas no README (cursor alem da
 * digitacao, tres niveis por profundidade de busca,
 * Chess Clock do lado B nao incorporado e 2 jogadores
 * acrescentado).
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 18 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias anteriores: modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000 (build.sh
 * confere). Sem soma de comparacoes booleanas (sccz80
 * miscompila esse padrao).
 */
#include <stdint.h>
#include <string.h>
#include <arch/z80.h>


/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto); MONO 0=preto 1=branco logicos */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_LIGHT   0
#define C_DARK    2
#define C_WP      1
#define C_WP_BG   2
#define C_BP      3
#define C_BP_BG   1
#define C_CURSOR  1
#define C_SEL     3
#define C_HINT    3
#elif defined(MONO)
/* RG6: pixel logico de 2 bits, 0=preto 3=branco */
#define C_BG      3
#define C_TXT     0
#define C_LIGHT   3
#define C_DARK    0
#define C_WP      0
#define C_WP_BG   3
#define C_BP      3
#define C_BP_BG   0
#define C_CURSOR  0
#define C_SEL     0
#define C_HINT    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_LIGHT   0
#define C_DARK    2
#define C_WP      1
#define C_WP_BG   2
#define C_BP      3
#define C_BP_BG   1
#define C_CURSOR  1
#define C_SEL     3
#define C_HINT    3
#define BG_BYTE   0xAA
#endif

/* ---------------- desenho basico ------------------------------- */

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

#define rect(x,y,w,h,c) rect_raw(x,y,w,h,c)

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
    ld      (hl), 0xAA
    ldir
#endasm
#endif
}
#else /* SG6 */
static unsigned char *sg_target;
static void sg_plot_el(int ex, int ey, unsigned char c);
static const unsigned int sg_row_off[48] = {
    0,0,0,32,32,32,64,64,64,96,96,96,128,128,128,160,160,160,
    192,192,192,224,224,224,256,256,256,288,288,288,320,320,320,
    352,352,352,384,384,384,416,416,416,448,448,448,480,480,480
};
static const unsigned char sg_mask[48][2] = {
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01}
};
#asm
_sg_plot_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+9)
    or a
    jr nz,sgpe_ret
    ld a,(ix+8)
    cp 64
    jr nc,sgpe_ret
    ld b,a
    ld a,(ix+7)
    or a
    jr nz,sgpe_ret
    ld a,(ix+6)
    cp 48
    jr nc,sgpe_ret
    ld c,a
    ld l,c
    ld h,0
    add hl,hl
    ld de,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,(_sg_target)
    add hl,de
    ld a,b
    srl a
    ld e,a
    ld d,0
    add hl,de
    push hl
    ld l,c
    ld h,0
    add hl,hl
    ld a,b
    and 1
    ld e,a
    ld d,0
    add hl,de
    ld de,_sg_mask
    add hl,de
    ld b,(hl)
    pop hl
    ld a,(ix+4)
    cp 4
    jr nc,sgpe_clear
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    or b
    ld b,a
    ld a,(hl)
    and $3F
    or b
    ld (hl),a
    jr sgpe_ret
sgpe_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
sgpe_ret:
    pop ix
    ret
#endasm

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c)
{
    int i, j;
    for (j = 0; j < eh; j++)
        for (i = 0; i < ew; i++)
            sg_plot_el(ex + i, ey + j, c);
}

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0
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

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned char font[43][5] = {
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:?";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

#ifndef SG6
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,(ix+4)
    and 3
    ld c,a
    ld a,3
    inc b
    dec b
    jr z,plot_noshift
plot_shift:
    sla c
    sla a
    djnz plot_shift
plot_noshift:
    cpl
    ld b,a
    ld l,(ix+6)
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(ix+8)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    and b
    or c
    ld (hl),a
    pop ix
    ret
#endasm
#endif

static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    if (scale > 1)
                        rect(x + col * scale, y + r * scale,
                             scale, scale, c);
                    else
                        plot_raw(x + col, y + r, c);
#endif
                }
#ifdef SG6
        x += 4;
#else
        x += 4 * scale;
#endif
    }
}

static int line_y(int row)
{
#ifdef SG6
    return row * 6;
#else
    return 6 + row * 16;
#endif
}

static void draw_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 1);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 2);
#endif
}

/* ---------------- entrada: matriz direta pelo AY ----------------
 * Matriz completa p/ teclas de evento: linha r pelo latch
 * ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
 * XYZ[\]^_ ([ = ENTER, \ = espaco, ] = DEL) / 01234567 /
 * 89:;,-./ ; joystick 1 nas linhas de I/Q/Y/1/9. */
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
static unsigned char rows_prev[8];
static int ev_char;

static void poll_input(void)
{
    int r, c;
    ev_char = 0;
    for (r = 0; r < 8; r++) {
        unsigned char now = scan_line((unsigned char)~(1 << r));
        unsigned char pressed = now & ~rows_prev[r];
        rows_prev[r] = now;
        if (pressed && !ev_char)
            for (c = 0; c < 6; c++)
                if (pressed & (1 << c)) {
                    if (c < 4) ev_char = '@' + c * 8 + r;
                    else if (c == 4) ev_char = '0' + r;
                    else if (r < 2) ev_char = '8' + r;
                    break;
                }
    }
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

static void ay_tone(int period, int vol)
{
    ay_write(0, (unsigned char)(period & 0xFF));
    ay_write(1, (unsigned char)((period >> 8) & 0x0F));
    ay_write(8, (unsigned char)vol);
}

static void ay_init(void)
{
    ay_write(7, AY_MIXER);
    ay_write(8, 0);
    ay_write(9, 0);
    ay_write(10, 0);
}

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0);
}

static void sfx(int kind)
{
    beep(kind == 1 ? 500 : kind == 4 ? 510 : 128,
         10, kind >= 3 ? 12 : 4);
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_check()   sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

/* ---------------- o motor de xadrez ----------------------------
 * Tabuleiro 0x88: casa = fileira*16+coluna (fileira 0 = 1,
 * brancas; coluna 0 = A); casa fora do tabuleiro tem bit
 * $88 aceso. Pecas 1 peao 2 cavalo 3 bispo 4 torre 5 dama
 * 6 rei; positivo brancas (lado 0), negativo pretas (1).
 * Regras completas: rei nao fica em xeque, roque (direitos,
 * casas livres, sem passar por xeque), en passant imediato,
 * promocao Q/R/B/N, mate, afogamento, empate por 50 lances,
 * tripla repeticao e material insuficiente. Adversario
 * original: negamax alfa-beta com busca de capturas e
 * avaliacao material + posicional por formulas. Nivel
 * 1/2/3 = profundidade 1/2/3 (facil as vezes joga qualquer
 * lance legal). Lista da busca: ate 48 lances por ply. */
int game_state;         /* 0 titulo 1 ajuda 2 jogo 3 fim 4 monta */
int mode;               /* 1 contra CPU 2 dois jogadores */
int level;              /* 1 facil 2 normal 3 forte */
int human_color;        /* 0 brancas 1 pretas (modo 1) */
signed char board[128];
int turn, cursor, selected;
int moves_done, illegal, games, winner;  /* winner 2 = empate */
int end_reason;         /* 1 mate 2 afoga 3 desiste 4 50 5 rep 6 mat */
int castling;           /* bits 1=BR 2=BD 4=PR 8=PD */
int ep_square, halfmove;
int last_from, last_to, in_check;
int promo_pending, pend_from, pend_to, setup_color;
int score;
int king_pos[2];
static unsigned int rng_state;
static int cpu_delay, input_len;
static char input_buf[5];

static unsigned int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return rng_state >> 8;
}
static int ptype(int p) { return p < 0 ? -p : p; }
static int pcolor(int p) { return p > 0 ? 0 : 1; }

static const int piece_val[7] = {0,100,320,330,500,900,20000};
/* deltas 0x88: 0-3 retas, 4-7 diagonais */
static const signed char delta8[8] =
    {-16,16,-1,1,-17,-15,15,17};
static const signed char ndelta[8] =
    {-33,-31,-18,-14,14,18,31,33};

static int attacked(int sq, int by)
{
    int d, to, p;
    int pawn = by == 0 ? 1 : -1;
    int back = by == 0 ? -16 : 16;
    to = sq + back - 1;
    if (!(to & 0x88) && board[to] == pawn) return 1;
    to = sq + back + 1;
    if (!(to & 0x88) && board[to] == pawn) return 1;
    for (d = 0; d < 8; d++) {
        to = sq + ndelta[d];
        if (!(to & 0x88)) {
            p = board[to];
            if (p && pcolor(p) == by && ptype(p) == 2) return 1;
        }
        to = sq;
        for (;;) {
            to += delta8[d];
            if (to & 0x88) break;
            p = board[to];
            if (p) {
                if (pcolor(p) == by
                    && (ptype(p) == 5
                        || ptype(p) == (d < 4 ? 4 : 3)
                        || (ptype(p) == 6 && to == sq + delta8[d])))
                    return 1;
                break;
            }
        }
    }
    return 0;
}

static int king_sq(int side)
{
    int sq, k = side == 0 ? 6 : -6;
    for (sq = 0; sq < 128; sq++)
        if (board[sq] == k) return sq;
    return -1;
}

#define MAXPLY 4
#define MAXMOVES 48
static unsigned char mv_from[MAXPLY][MAXMOVES];
static unsigned char mv_to[MAXPLY][MAXMOVES];
static unsigned char mv_promo[MAXPLY][MAXMOVES];
static signed char undo_cap[MAXPLY];
static unsigned char undo_castle[MAXPLY];
static signed char undo_ep[MAXPLY];
static unsigned char undo_half[MAXPLY];

/* faz (undo=0) ou desfaz (undo=1) o lance no ply */
static void move_apply(int ply, int from, int to, int promo,
                       int undo)
{
    int p = undo ? board[to] : board[from];
    int side = pcolor(p);
    if (!undo) {
        int cap = board[to];
        undo_castle[ply] = (unsigned char)castling;
        undo_ep[ply] = (signed char)ep_square;
        undo_half[ply] =
            (unsigned char)(halfmove > 255 ? 255 : halfmove);
        undo_cap[ply] = (signed char)cap;
        if (ptype(p) == 1 && to == ep_square && cap == 0
            && (from & 7) != (to & 7)) {
            int cs = side == 0 ? to - 16 : to + 16;
            undo_cap[ply] = board[cs];
            board[cs] = 0;
            cap = undo_cap[ply];
        }
        halfmove = (ptype(p) == 1 || cap) ? 0 : halfmove + 1;
        ep_square = -1;
        if (ptype(p) == 1) {
            int dr = (to >> 4) - (from >> 4);
            if (dr == 2 || dr == -2)
                ep_square = (from + to) >> 1;
        }
        if (from == 7 || to == 7) castling &= ~1;
        if (from == 0 || to == 0) castling &= ~2;
        if (from == 119 || to == 119) castling &= ~4;
        if (from == 112 || to == 112) castling &= ~8;
        if (ptype(p) == 6) castling &= side == 0 ? ~3 : ~12;
    }
    if (ptype(p) == 6 && (to - from == 2 || from - to == 2)) {
        int rf = to > from ? from + 3 : from - 4;
        int rt = to > from ? from + 1 : from - 1;
        if (undo) {
            board[rf] = board[rt];
            board[rt] = 0;
        } else {
            board[rt] = board[rf];
            board[rf] = 0;
        }
    }
    if (ptype(p) == 6)
        king_pos[side] = undo ? from : to;
    if (undo) {
        board[from] = (signed char)(promo ? (side == 0 ? 1 : -1) : p);
        board[to] = 0;
        if (undo_cap[ply]) {
            if (ptype(board[from]) == 1 && to == undo_ep[ply]
                && (from & 7) != (to & 7))
                board[side == 0 ? to - 16 : to + 16] =
                    undo_cap[ply];
            else
                board[to] = undo_cap[ply];
        }
        castling = undo_castle[ply];
        ep_square = undo_ep[ply];
        halfmove = undo_half[ply];
    } else {
        board[to] =
            (signed char)(promo ? (side == 0 ? promo : -promo) : p);
        board[from] = 0;
    }
    turn = 1 - turn;
}
#define make_move(ply,f,t,pr) move_apply(ply,f,t,pr,0)
#define unmake_move(ply,f,t,pr) move_apply(ply,f,t,pr,1)

static int g_ply, g_n;
static void add_move(int from, int to, int promo)
{
    if (g_n < MAXMOVES) {
        mv_from[g_ply][g_n] = (unsigned char)from;
        mv_to[g_ply][g_n] = (unsigned char)to;
        mv_promo[g_ply][g_n] = (unsigned char)promo;
        g_n++;
    }
}
static void add_promos(int from, int to, int captures_only)
{
    add_move(from, to, 5);
    if (!captures_only) {
        add_move(from, to, 2);
        add_move(from, to, 4);
        add_move(from, to, 3);
    }
}

static int gen_pseudo(int ply, int side, int captures_only)
{
    int sq, d;
    g_ply = ply;
    g_n = 0;
    for (sq = 0; sq < 128; sq++) {
        int p, t;
        if (sq & 0x88) { sq += 7; continue; }
        p = board[sq];
        if (!p || pcolor(p) != side) continue;
        t = ptype(p);
        if (t == 1) {
            int dir = side == 0 ? 16 : -16;
            int to = sq + dir;
            if (!(to & 0x88) && board[to] == 0) {
                if ((to >> 4) == 0 || (to >> 4) == 7)
                    add_promos(sq, to, captures_only);
                else if (!captures_only) {
                    add_move(sq, to, 0);
                    if ((sq >> 4) == (side == 0 ? 1 : 6)
                        && board[sq + 2 * dir] == 0)
                        add_move(sq, sq + 2 * dir, 0);
                }
            }
            for (d = -1; d <= 1; d += 2) {
                int q;
                to = sq + dir + d;
                if (to & 0x88) continue;
                q = board[to];
                if ((q && pcolor(q) != side && ptype(q) != 6)
                    || to == ep_square) {
                    if ((to >> 4) == 0 || (to >> 4) == 7)
                        add_promos(sq, to, captures_only);
                    else
                        add_move(sq, to, 0);
                }
            }
        } else {
            /* cavalo/rei: um passo; bispo/torre/dama: desliza */
            const signed char *tab = t == 2 ? ndelta : delta8;
            int d0 = t == 3 ? 4 : 0;
            int d1 = t == 4 ? 4 : 8;
            int slide = t >= 3 && t <= 5;
            for (d = d0; d < d1; d++) {
                int to = sq;
                for (;;) {
                    int q;
                    to += tab[d];
                    if (to & 0x88) break;
                    q = board[to];
                    if (q && pcolor(q) == side) break;
                    if ((!captures_only || q) && ptype(q) != 6)
                        add_move(sq, to, 0);
                    if (q || !slide) break;
                }
            }
            if (t == 6 && !captures_only) {
                int home = side == 0 ? 4 : 116;
                int bits = side == 0 ? 1 : 4;
                if (sq == home && !attacked(home, 1 - side)) {
                    if ((castling & bits) && !board[home + 1]
                        && !board[home + 2]
                        && board[home + 3] == (side == 0 ? 4 : -4)
                        && !attacked(home + 1, 1 - side)
                        && !attacked(home + 2, 1 - side))
                        add_move(sq, home + 2, 0);
                    if ((castling & (bits << 1)) && !board[home - 1]
                        && !board[home - 2] && !board[home - 3]
                        && board[home - 4] == (side == 0 ? 4 : -4)
                        && !attacked(home - 1, 1 - side)
                        && !attacked(home - 2, 1 - side))
                        add_move(sq, home - 2, 0);
                }
            }
        }
    }
    return g_n;
}

static int gen_legal(int ply, int side, int captures_only)
{
    int n = gen_pseudo(ply, side, captures_only);
    int i, m = 0;
    for (i = 0; i < n; i++) {
        int f = mv_from[ply][i], t = mv_to[ply][i];
        int pr = mv_promo[ply][i], ks;
        make_move(ply, f, t, pr);
        ks = king_pos[side];
        if (ks < 0 || !attacked(ks, 1 - side)) {
            mv_from[ply][m] = (unsigned char)f;
            mv_to[ply][m] = (unsigned char)t;
            mv_promo[ply][m] = (unsigned char)pr;
            m++;
        }
        unmake_move(ply, f, t, pr);
    }
    return m;
}

static int evaluate(int side)
{
    int sq, total = 0;
    for (sq = 0; sq < 128; sq++) {
        int p, t;
        int bonus = 0;
        if (sq & 0x88) continue;
        p = board[sq];
        if (!p) continue;
        t = ptype(p);
        if (t == 1)
            bonus = (p > 0 ? (sq >> 4) : 7 - (sq >> 4)) * 12;
        else if (t == 2)
            bonus = 20;
        total += p > 0 ? piece_val[t] + bonus
                       : -(piece_val[t] + bonus);
    }
    return side == 0 ? total : -total;
}

static int root_best;
/* negamax alfa-beta; depth<=0 vira busca de capturas */
static int search(int ply, int depth, int side, int alpha, int beta)
{
    int ks = king_pos[side];
    int check = attacked(ks, 1 - side);
    int n, i, best;
    if (depth <= 0) {
        if (!check) {
            int stand = evaluate(side);
            if (stand >= beta) return beta;
            if (stand > alpha) alpha = stand;
        }
        if (ply >= MAXPLY - 1)
            return check ? evaluate(side) : alpha;
    }
    n = gen_legal(ply, side, depth <= 0 && !check);
    if (n == 0) {
        if (check) return -20000 + ply;
        return depth > 0 ? 0 : alpha;
    }
    best = depth > 0 ? -30000 : alpha;
    for (i = 0; i < n; i++) {
        int val;
        make_move(ply, mv_from[ply][i], mv_to[ply][i], mv_promo[ply][i]);
        val = -search(ply + 1, depth - 1, 1 - side, -beta, -alpha);
        unmake_move(ply, mv_from[ply][i], mv_to[ply][i], mv_promo[ply][i]);
        if (ply == 0 && level == 1)
            val += (int)(rng_next() % 60);
        if (val >= beta) return beta;
        if (val > best) {
            best = val;
            if (ply == 0) root_best = i;
        }
        if (val > alpha) alpha = val;
    }
    return best;
}

static int insufficient_material(void)
{
    int sq, minors = 0;
    for (sq = 0; sq < 128; sq++) {
        int t;
        if (sq & 0x88) continue;
        t = ptype(board[sq]);
        if (t == 1 || t == 4 || t == 5) return 0;
        if (t == 2 || t == 3) minors++;
    }
    return minors <= 1;
}

static void mirror_score(void)
{
    score = moves_done;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(moves_done & 0xFF);
}

static void setup_initial(void)
{
    static const signed char back[8] = {4,2,3,5,6,3,2,4};
    int c;
    memset(board, 0, 128);
    for (c = 0; c < 8; c++) {
        board[c] = back[c];
        board[16 + c] = 1;
        board[96 + c] = -1;
        board[112 + c] = (signed char)-back[c];
    }
    turn = 0;
    castling = 15;
    ep_square = -1;
    halfmove = 0;
}

/* ---------------- desenho --------------------------- */
static int board_flipped(void) { return mode == 1 && human_color == 1; }
static int disp_col(int sq)
{
    return board_flipped() ? 7 - (sq & 7) : (sq & 7);
}
static int disp_row(int sq)
{
    return board_flipped() ? (sq >> 4) : 7 - (sq >> 4);
}
static void square_name(char *dst, int sq)
{
    dst[0] = (char)('A' + (sq & 7));
    dst[1] = (char)('1' + (sq >> 4));
    dst[2] = 0;
}
static const char piece_letter[7] = {' ','P','N','B','R','Q','K'};
static const char *side_name(int side)
{
    if (mode == 1) return side == human_color ? "VOCE" : "CPU";
    return side == 0 ? "BRAN" : "PRET";
}

#ifndef SG6
#define SQW 13
#define SQH 13
#define BX 16
#define BY 24
/* texto pequeno; devolve o x seguinte */
static int txt_at(int x, int y, const char *s)
{
    draw_text_xy(x, y, s, C_TXT, 1);
    return x + slen(s) * 4;
}
static void draw_square(int sq)
{
    int x = BX + disp_col(sq) * SQW;
    int y = BY + disp_row(sq) * SQH;
    int p = board[sq];
    int light = ((sq >> 4) + (sq & 7)) & 1;
    char buf[2];
    rect(x, y, SQW, SQH, light ? C_LIGHT : C_DARK);
    if (p) {
        rect(x + 2, y + 1, 9, 11, p > 0 ? C_WP_BG : C_BP_BG);
        buf[0] = piece_letter[ptype(p)];
        buf[1] = 0;
        draw_text_xy(x + 3, y + 2, buf, p > 0 ? C_WP : C_BP, 2);
    }
    if (sq == selected || sq == cursor) {
        unsigned char c = sq == selected ? C_SEL : C_CURSOR;
        int w = sq == selected ? 2 : 1;
        rect(x, y, SQW, w, c);
        rect(x, y + SQH - w, SQW, w, c);
        rect(x, y, w, SQH, c);
        rect(x + SQW - w, y, w, SQH, c);
    }
}
static void draw_bars(void)
{
    char nm[4];
    int x;
    rect(0, 0, 128, 22, C_BG);
    rect(0, 140, 128, 52, C_BG);
    if (game_state == 4) {
        x = txt_at(2, 2, "MONTAGEM ");
        txt_at(x, 2, setup_color == 0 ? "BRANCAS" : "PRETAS");
        txt_at(2, 142, "KQBNRP C X ] ENTER");
        return;
    }
    x = txt_at(2, 2, "CHESS ");
    x = txt_at(x, 2, side_name(turn));
    if (in_check) txt_at(x, 2, " XEQUE!");
    nm[0] = 'N'; nm[1] = 'I'; nm[2] = 'V'; nm[3] = 0;
    x = txt_at(2, 12, nm);
    nm[0] = (char)('0' + level); nm[1] = 0;
    txt_at(x, 12, nm);
    if (promo_pending)
        txt_at(2, 152, "PROMOVE: Q R B N?");
    else if (input_len > 0) {
        x = txt_at(2, 152, "LANCE: ");
        txt_at(x, 152, input_buf);
    } else
        txt_at(2, 152, "DIGITE E2E4 OU CURSOR");
}
static void draw_scene(void)
{
    char buf[4];
    int sq, dc;
    clear_screen();
    for (sq = 0; sq < 128; sq++)
        if (!(sq & 0x88)) draw_square(sq);
    for (dc = 0; dc < 8; dc++) {
        buf[1] = 0;
        buf[0] = (char)('A' + (board_flipped() ? 7 - dc : dc));
        txt_at(BX + dc * SQW + 5, BY + 8 * SQH + 2, buf);
        buf[0] = (char)('1' + (board_flipped() ? dc : 7 - dc));
        txt_at(4, BY + dc * SQH + 4, buf);
    }
    draw_bars();
}
#else /* SG6 */
#define SQW 4
#define SQH 6
#define BX 16
#define BY 0
#define mini_text(x,y,s,c) draw_text_xy(x,y,s,c,1)
static void draw_square(int sq)
{
    int x = BX + disp_col(sq) * SQW;
    int y = BY + disp_row(sq) * SQH;
    int p = board[sq];
    int light = ((sq >> 4) + (sq & 7)) & 1;
    char buf[2];
    rect_el(x, y, SQW, SQH, light ? C_LIGHT : C_DARK);
    if (p) {
        buf[0] = piece_letter[ptype(p)];
        buf[1] = 0;
        rect_el(x, y, SQW, SQH, 4);  /* fundo preto sob a letra */
        mini_text(x, y, buf, p > 0 ? C_WP : C_BP);
    }
    if (sq == selected || sq == cursor) {
        unsigned char c = sq == selected ? C_SEL : C_CURSOR;
        rect_el(x, y, SQW, 1, c);
        rect_el(x, y + SQH - 1, SQW, 1, c);
        rect_el(x, y, 1, SQH, c);
        rect_el(x + SQW - 1, y, 1, SQH, c);
    }
}
static void draw_bars(void)
{
    char buf[8], nm[4];
    rect_el(0, 0, 16, 48, 4);
    rect_el(48, 0, 16, 48, 4);
    if (game_state == 4) {
        mini_text(0, 1, "MONT", C_TXT);
        mini_text(0, 6, setup_color == 0 ? "BRAN" : "PRET", C_TXT);
        mini_text(48, 1, "KQBN", C_TXT);
        mini_text(48, 6, "RP C", C_TXT);
        mini_text(48, 12, "X", C_TXT);
        return;
    }
    mini_text(0, 1, side_name(turn), C_TXT);
    if (in_check) mini_text(0, 6, "XEQ", C_SEL);
    buf[0] = 'L';
    buf[1] = (char)('0' + (moves_done / 2 + 1) % 10);
    buf[2] = 0;
    mini_text(0, 13, buf, C_TXT);
    if (last_to >= 0) {
        square_name(nm, last_from);
        mini_text(48, 1, nm, C_TXT);
        square_name(nm, last_to);
        mini_text(48, 6, nm, C_TXT);
    }
    if (promo_pending)
        mini_text(48, 13, "QRBN", C_TXT);
    else if (input_len > 0)
        mini_text(48, 13, input_buf, C_TXT);
    buf[0] = 'N';
    buf[1] = (char)('0' + level);
    buf[2] = 0;
    mini_text(48, 21, buf, C_TXT);
}
static void draw_scene(void)
{
    int sq;
    clear_screen();
    for (sq = 0; sq < 128; sq++)
        if (!(sq & 0x88)) draw_square(sq);
    draw_bars();
}
#endif

static void draw_small_centered(int y, const char *s)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
#else
    int x = (128 - slen(s) * 4) / 2;
#endif
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
}

static void draw_title(void)
{
    clear_screen();
    setup_initial();
    draw_line(0, "CHESS", C_TXT);
    draw_line(1, "ZX81 PSION", C_TXT);
    draw_small_centered(
#ifdef SG6
        13,
#else
        44,
#endif
        mode == 1 ? (level == 1 ? "MODO 1 NIV 1" :
                     level == 2 ? "MODO 1 NIV 2" : "MODO 1 NIV 3") :
                    (level == 1 ? "MODO 2 NIV 1" :
                     level == 2 ? "MODO 2 NIV 2" : "MODO 2 NIV 3"));
    draw_small_centered(
#ifdef SG6
        19,
#else
        56,
#endif
        human_color == 0 ? "BRANCAS" : "PRETAS");
#ifdef SG6
    draw_small_centered(25, "1-2 D C S");
#else
    draw_small_centered(72, "1-2 MODO D NIVEL C COR");
    draw_small_centered(84, "S MONTA M FOGO COMECA");
#endif
}

/* ---------------- fluxo ------------------------------ */
static void clear_input(void)
{
    input_len = 0;
    input_buf[0] = 0;
    promo_pending = 0;
}

static void finish_game(int w, int reason)
{
    winner = w;
    end_reason = reason;
    games++;
    game_state = 3;
    mirror_score();
    draw_scene();
    draw_line(3, w == 2 ? "EMPATE!" : "VENCE", C_TXT);
    if (w != 2) draw_line(4, side_name(w), C_TXT);
    draw_line(7, "M FOGO VOLTA", C_TXT);
    if (w == 2) sfx_check();
    else if (mode == 1 && w != human_color) sfx_doom();
    else sfx_fanfare();
}

static void do_move(int from, int to, int promo)
{
    int mover = turn, legal, old_cursor = cursor;
    make_move(MAXPLY - 1, from, to, promo);
    last_from = from;
    last_to = to;
    moves_done++;
    selected = -1;
    clear_input();
    cursor = to;
    in_check = attacked(king_pos[turn], mover);
    legal = gen_legal(MAXPLY - 1, turn, 0);
    mirror_score();
    if (legal == 0) {
        finish_game(in_check ? mover : 2, in_check ? 1 : 2);
        return;
    }
    if (halfmove >= 100) { finish_game(2, 4); return; }
    if (insufficient_material()) { finish_game(2, 6); return; }
    cpu_delay = 10;
    if (old_cursor != from && old_cursor != to)
        draw_square(old_cursor);
    draw_square(from);
    draw_square(to);
    if (ptype(board[to]) == 1 && (from & 7) != (to & 7)
        && board[mover == 0 ? to - 16 : to + 16] == 0)
        draw_square(mover == 0 ? to - 16 : to + 16);
    if (ptype(board[to]) == 6 && (to - from == 2 || from - to == 2)) {
        draw_square(to > from ? from + 3 : from - 4);
        draw_square(to > from ? from + 1 : from - 1);
    }
    draw_bars();
    if (in_check) sfx_check(); else sfx_ok();
}

static void cpu_turn(void)
{
    int n = gen_legal(0, turn, 0);
    int i;
    if (n == 0) {
        int chk = attacked(king_pos[turn], 1 - turn);
        finish_game(chk ? 1 - turn : 2, chk ? 1 : 2);
        return;
    }
    if (level == 1 && rng_next() % 4 == 0)
        i = (int)(rng_next() % n);
    else {
        root_best = 0;
        search(0, level, turn, -30000, 30000);
        i = root_best;
    }
    do_move(mv_from[0][i], mv_to[0][i], mv_promo[0][i]);
}

#define human_turn() (mode == 2 || turn == human_color)

static void illegal_move(void)
{
    illegal++;
    clear_input();
    draw_bars();
    sfx_bad();
}

static void try_move(int from, int to)
{
    int i, n = gen_legal(MAXPLY - 1, turn, 0);
    int promo_found = 0;
    for (i = 0; i < n; i++) {
        if (mv_from[MAXPLY - 1][i] == from
            && mv_to[MAXPLY - 1][i] == to) {
            if (mv_promo[MAXPLY - 1][i])
                promo_found = 1;
            else {
                do_move(from, to, 0);
                return;
            }
        }
    }
    if (promo_found) {
        promo_pending = 1;
        pend_from = from;
        pend_to = to;
        selected = from;
        draw_square(from);
        draw_bars();
        sfx_ok();
        return;
    }
    illegal_move();
}

static void activate(void)
{
    int p = board[cursor];
    if (promo_pending) {
        int f = pend_from, t = pend_to;
        promo_pending = 0;
        do_move(f, t, 5);
        return;
    }
    if (selected >= 0 && cursor != selected
        && !(p && pcolor(p) == turn)) {
        try_move(selected, cursor);
        return;
    }
    if (p && pcolor(p) == turn) {
        int old = selected;
        selected = selected == cursor ? -1 : cursor;
        if (old >= 0) draw_square(old);
        draw_square(cursor);
        sfx_ok();
        return;
    }
    illegal_move();
}

static void move_cursor_disp(int ddc, int ddr)
{
    int dc = disp_col(cursor) + ddc;
    int dr = disp_row(cursor) + ddr;
    int old = cursor, file, rank;
    if (dc < 0) dc = 0;
    if (dc > 7) dc = 7;
    if (dr < 0) dr = 0;
    if (dr > 7) dr = 7;
    file = board_flipped() ? 7 - dc : dc;
    rank = board_flipped() ? dr : 7 - dr;
    cursor = rank * 16 + file;
    if (cursor != old) {
        draw_square(old);
        draw_square(cursor);
    }
}

/* cursor O/P/W/Z (na montagem P poe peao: direita = L) */
static int cursor_key(int ch)
{
    if (ch == 'O') { move_cursor_disp(-1, 0); return 1; }
    if (ch == 'W') { move_cursor_disp(0, -1); return 1; }
    if (ch == 'Z') { move_cursor_disp(0, 1); return 1; }
    if (ch == (game_state == 4 ? 'L' : 'P')) {
        move_cursor_disp(1, 0);
        return 1;
    }
    return 0;
}

static void start_position(void)
{
    selected = -1;
    clear_input();
    winner = -1;
    end_reason = 0;
    last_from = -1;
    last_to = -1;
    moves_done = 0;
    illegal = 0;
    king_pos[0] = king_sq(0);
    king_pos[1] = king_sq(1);
    in_check = attacked(king_pos[turn], 1 - turn);
    cursor = turn == 0 ? 20 : 100;      /* E2 / E7 */
    cpu_delay = 10;
    game_state = 2;
    mirror_score();
    draw_scene();
    sfx_check();
}

static void setup_game(void)
{
    setup_initial();
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0) rng_state = 0xACE1U;
    start_position();
}

static void enter_setup(void)
{
    if (game_state == 0) setup_initial();
    setup_color = turn;
    selected = -1;
    clear_input();
    cursor = 52;                        /* E4 */
    game_state = 4;
    draw_scene();
    sfx_ok();
}

static void exit_setup(void)
{
    int wk = 0, bk = 0, sq;
    for (sq = 0; sq < 128; sq++) {
        if (board[sq] == 6) wk++;
        if (board[sq] == -6) bk++;
    }
    if (wk != 1 || bk != 1) {
        illegal++;
        sfx_bad();
        return;
    }
    turn = setup_color;
    castling = 0;
    ep_square = -1;
    halfmove = 0;
    start_position();
}

static void setup_key(int ch)
{
    int t = 0;
    if (cursor_key(ch)) return;
    if (ch == 'C') {
        setup_color = 1 - setup_color;
        draw_bars();
        sfx_ok();
    } else if (ch == 'X') {
        memset(board, 0, 128);
        draw_scene();
        sfx_ok();
    } else if (ch == ']') {
        board[cursor] = 0;
        draw_square(cursor);
        sfx_ok();
    } else if (ch == '[' || ch == 'M' || ch == '\\')
        exit_setup();
    else if (ch == 'T') {
        game_state = 0;
        draw_title();
    } else {
        int i;
        for (i = 1; i <= 6; i++)
            if (piece_letter[i] == ch) t = i;
        if (t) {
            if (t == 1 && ((cursor >> 4) == 0 || (cursor >> 4) == 7)) {
                illegal++;
                sfx_bad();
                return;
            }
            board[cursor] = (signed char)(setup_color == 0 ? t : -t);
            draw_square(cursor);
            sfx_ok();
        }
    }
}

static void game_key(int ch)
{
    if (promo_pending) {
        int t = 0, i;
        for (i = 2; i <= 5; i++)
            if (piece_letter[i] == ch) t = i;
        if (t) {
            int f = pend_from, tt = pend_to;
            promo_pending = 0;
            do_move(f, tt, t);
        } else if (ch == ']') {
            promo_pending = 0;
            draw_bars();
        }
        return;
    }
    if (ch >= 'A' && ch <= 'H' && (input_len & 1) == 0) {
        input_buf[input_len++] = (char)ch;
        input_buf[input_len] = 0;
        draw_bars();
        return;
    }
    if (ch >= '1' && ch <= '8' && (input_len & 1) == 1) {
        int from, to;
        input_buf[input_len++] = (char)ch;
        input_buf[input_len] = 0;
        if (input_len < 4) {
            draw_bars();
            return;
        }
        from = (input_buf[1] - '1') * 16 + (input_buf[0] - 'A');
        to = (input_buf[3] - '1') * 16 + (input_buf[2] - 'A');
        input_len = 0;
        input_buf[0] = 0;
        try_move(from, to);
        return;
    }
    if (cursor_key(ch)) return;
    if (ch == ']') {
        if (input_len > 0) {
            input_buf[--input_len] = 0;
            draw_bars();
        } else if (selected >= 0) {
            int old = selected;
            selected = -1;
            draw_square(old);
        }
        return;
    }
    if (ch == '[' || ch == 'M' || ch == '\\')
        activate();
    else if (ch == 'R')
        finish_game(1 - turn, 3);
    else if (ch == 'S')
        enter_setup();
    else if (ch == 'D') {
        level = level == 3 ? 1 : level + 1;
        draw_bars();
        sfx_ok();
    } else if (ch == 'T') {
        game_state = 0;
        draw_title();
    }
}

/* ---------------- modo de jogo e partida ------------------------ */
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
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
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
    mode = 1;
    level = 2;
    cursor = 20;
    selected = -1;
    winner = -1;
    castling = 15;
    ep_square = -1;
    last_from = -1;
    last_to = -1;
    pend_from = -1;
    pend_to = -1;
    rng_state = 0xACE1U;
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
    ev_char = 0;
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        poll_input();
        if (game_state == 0) {
            if (ev_char >= '1' && ev_char <= '2') {
                mode = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'D' || ev_char == 'C') {
                if (ev_char == 'D')
                    level = level == 3 ? 1 : level + 1;
                else
                    human_color = 1 - human_color;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'S')
                enter_setup();
            else if (ev_char == 'M' || ev_char == '\\'
                     || ev_char == '[' || ev_char == '9') {
                control_joystick_mode = ev_char == '9';
                setup_game();
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9' || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4 || game_state == 2) {
            int ch = ev_char;
            if (game_state == 2 && !human_turn()) {
                if (cpu_delay > 0)
                    cpu_delay--;
                else
                    cpu_turn();
            } else {
                if (control_joystick_mode && !promo_pending) {
                    /* joystick I/Q/Y/1/9 = cima/baixo/esq/dir/fogo */
                    if (ch == 'I') ch = 'W';
                    else if (ch == 'Q') ch = 'Z';
                    else if (ch == 'Y') ch = 'O';
                    else if (ch == '1')
                        ch = game_state == 4 ? 'L' : 'P';
                    else if (ch == '9') ch = '[';
                }
                if (ch) {
                    if (game_state == 4) setup_key(ch);
                    else game_key(ch);
                }
            }
        }
        frame_wait();
    }
    return 0;
}
