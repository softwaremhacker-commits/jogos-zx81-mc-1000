/*
 * BACKGAMMON (ZX81) MC-1000 - conversao para o CCE MC-1000
 * ------------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Backgammon
 * da Psion para o Sinclair ZX81 de 16K (1982, tambem
 * vendido pela Sinclair Research e, como Backgammon, pela
 * Timex para o TS1000; lado B com o programa Dice): gamao
 * completo contra a CPU em 4 niveis de habilidade, pontos
 * rotulados de A a X, casa interna do jogador em S-X e a
 * da CPU em A-F, dados animados, cubo de dobra (comeca em
 * 64, que vale 1), barra, bloqueio, acerto em peca sozinha,
 * retirada das pecas e pontuacao com gamao e backgammon.
 * Nenhuma ROM foi baixada e nenhum codigo, texto, desenho
 * ou som original foi copiado; textos em portugues,
 * desenhos, avaliacao da CPU e sons sao originais.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 11 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-10: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, origem 0x0100, entrada 0x0200,
 * pagina de variaveis reinicializada, placar espelhado,
 * IRQ da ROM nao encadeada, tick proprio de 368 Hz),
 * matriz completa do teclado direto pelo AY-3-8910 com
 * reg7 reescrito a cada varredura (entrada digitada).
 * Duas versoes do mesmo fonte, grade logica 128x192: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * 0x80 = 0x98) e fiel monocromatica RG6/HGR
 * (-DVIDEO_RG6=1, 256x192, branco sobre preto, porta
 * 0x80 = 0x9E, CSS=1), como no ZX81. SG6 nao usado: os
 * 24 pontos rotulados, as pilhas de pecas, os dados, o
 * cubo, o placar e as mensagens precisam coexistir, e os
 * blocos semigraficos de 64x48 nao comportam rotulos nem
 * texto legivel junto do tabuleiro. Limite duro 16 KB:
 * BSS abaixo de $4000 (ver README).
 */

#include <stdint.h>
#include <arch/z80.h>

#ifndef VIDEO_RG6
#define VIDEO_RG6 0
#endif
#if VIDEO_RG6
#define MONO 1
#endif

#if defined(MONO)
#define C_BG     0
#define C_TXT    1
#define C_HI     1
#define C_BAD    1
#define C_PANEL  1
#define C_DARK   0
#define C_SEL    0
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
#define C_PANEL  3
#define C_DARK   2
#define C_SEL    1
#define BG_BYTE  0xAA
#endif

/* ---------------- desenho basico (grade logica 128x192) -------- */

static void rect_raw(int x, int y, int w, int h, unsigned char c);
static void rect_raw(int x, int y, int w, int h, unsigned char c);
#asm
_rect_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor 0..3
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
    ld (rect_pat),a     ; padrao cor*0x55
    ld a,(ix+6)         ; h
    ld (rect_h),a
    ld a,(ix+8)         ; w
    or a
    jp z,rect_done
    ld b,a
    ld a,(ix+12)        ; x
    ld c,a
    add a,b
    dec a               ; x+w-1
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
    ld l,(ix+10)        ; y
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

static void rect(int x, int y, int w, int h, unsigned char c)
{
    if (w <= 0 || h <= 0)
        return;
#ifdef MONO
    rect_raw(x, y, w, h, c ? 3 : 0);
#else
    rect_raw(x, y, w, h, c);
#endif
}

static void clear_screen(void)
{
#ifdef MONO
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
    ld      (hl), 0
    ldir
#endasm
#else
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
    ld      (hl), 0xAA
    ldir
#endasm
#endif
}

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

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned char font[46][5] = {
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
    {0,2,7,2,0}, {0,0,0,0,2}, {0,0,0,2,4}, {1,1,2,4,4},
    {4,2,2,2,4}, {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+.,/>=";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

static void draw_char_raw(int x, int y, const unsigned char *g,
                          unsigned char c);
#asm
_draw_char_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor mapeada 0..3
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
    ld (dc_pat),a
    ld l,(ix+6)         ; glifo
    ld h,(ix+7)
    ld (dc_glyph),hl
    ld a,(ix+10)        ; x
    ld c,a
    srl a
    srl a
    ld (dc_bx),a
    ld a,c
    and 3
    add a,a
    ld (dc_shift),a     ; 2*off
    ld l,(ix+8)         ; y
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(dc_bx)
    ld e,a
    ld d,0
    add hl,de
    ld (dc_ptr),hl
    ld a,5
    ld (dc_rows),a
dc_row:
    ld hl,(dc_glyph)
    ld a,(hl)
    inc hl
    ld (dc_glyph),hl
    or a
    jr z,dc_next
    ; expande 3 bits para 6 (cada pixel vira 2 bits)
    ld b,a
    ld c,0
    bit 2,b
    jr z,dc_e1
    ld a,c
    or $30
    ld c,a
dc_e1:
    bit 1,b
    jr z,dc_e2
    ld a,c
    or $0C
    ld c,a
dc_e2:
    bit 0,b
    jr z,dc_e3
    ld a,c
    or $03
    ld c,a
dc_e3:
    ; mascara de 16 bits = exp << (10 - 2*off)
    ld h,0
    ld l,c
    ld a,10
    ld b,a
    ld a,(dc_shift)
    ld e,a
    ld a,b
    sub e
    ld b,a
dc_shl:
    dec b
    jp m,dc_shlok
    add hl,hl
    jr dc_shl
dc_shlok:
    ld (dc_mask),hl
    ld hl,(dc_ptr)
    ld a,(dc_mask+1)
    or a
    jr z,dc_lo
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(dc_pat)
    and c
    or b
    ld (hl),a
dc_lo:
    ld a,(dc_mask)
    or a
    jr z,dc_next
    inc hl
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(dc_pat)
    and c
    or b
    ld (hl),a
dc_next:
    ld hl,(dc_ptr)
    ld de,32
    add hl,de
    ld (dc_ptr),hl
    ld a,(dc_rows)
    dec a
    ld (dc_rows),a
    jr nz,dc_row
    pop ix
    ret
dc_pat: db 0
dc_bx: db 0
dc_shift: db 0
dc_rows: db 0
dc_glyph: dw 0
dc_ptr: dw 0
dc_mask: dw 0
#endasm

static void draw_text(int x, int y, const char *s, unsigned char c)
{
#ifdef MONO
    unsigned char mc = c ? 3 : 0;
#else
    unsigned char mc = c;
#endif
    for (; *s; s++) {
        if (x >= 0 && x < 126)
            draw_char_raw(x, y, glyph_for(*s), mc);
        x += 4;
    }
}

static void draw_text_big_c(int y, const char *s, unsigned char c)
{
    int r, col, x = (128 - (slen(s) * 8 - 2)) / 2;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col))
                    rect(x + col * 2, y + r * 2, 2, 2, c);
        x += 8;
    }
}

static void draw_text_c(int y, const char *s, unsigned char c)
{
    draw_text((128 - (slen(s) * 4 - 1)) / 2, y, s, c);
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

static int draw_num(int x, int y, int value, unsigned char c)
{
    char buf[8];
    num_to_str(buf, value);
    draw_text(x, y, buf, c);
    return slen(buf) * 4;
}

/* ---------------- entrada: matriz completa pelo AY -------------
 * Linha r pelo latch ~(1<<r) no reg 14; leitura no reg 15, bit c
 * = coluna c (ativo em 0). Colunas (EMU1000): col0 @ABCDEFG,
 * col1 HIJKLMNO, col2 PQRSTUVW, col3 XYZ[\]^_ ([ = ENTER,
 * \ = espaco, ] = DEL), col4 01234567, col5 89:;,-./ */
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

int control_joystick_mode;      /* nao usado: jogo de teclado */
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;             /* tecla nova (ASCII) ou 0 */

static void poll_input(void)
{
    int r, c;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (c = 0; c < 6 && !ev_char; c++)
        for (r = 0; r < 8; r++)
            if ((rows_now[r] & (1 << c))
                && !(rows_prev[r] & (1 << c))) {
                if (c < 4)
                    ev_char = '@' + c * 8 + r;
                else if (c == 4)
                    ev_char = '0' + r;
                else if (r < 2)
                    ev_char = '8' + r;
                break;
            }
    for (r = 0; r < 8; r++)
        rows_prev[r] = rows_now[r];
}

static void input_reset(void)
{
    int r;
    for (r = 0; r < 8; r++) {
        rows_now[r] = 0;
        rows_prev[r] = 0;
    }
    ev_char = 0;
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

static void ay_noise(int period, int vol)
{
    ay_write(6, (unsigned char)(period & 0x1F));
    ay_write(10, (unsigned char)vol);
}

static void ay_init(void)
{
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
    ay_noise(16, 0);
}

static void sound_off(void)
{
    ay_tone(0, 0, 0);
    ay_noise(16, 0);
}

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(0, period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0, 0);
}

/* sequencias de notas: periodo, duracao (0 termina) */
static const int sfx_notes[6][8] = {
    {192,2,128,2,0,0,0,0},              /* ok */
    {500,4,0,0,0,0,0,0},                /* erro */
    {96,1,64,3,0,0,0,0},                /* caixa */
    {384,2,256,2,170,4,0,0},            /* viagem */
    {256,5,192,5,128,5,96,12},          /* fortuna */
    {128,6,192,6,384,14,764,8}          /* falencia */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i], 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 5) {
        ay_noise(12, 8);
        beep(764, 9, 6);
        sound_off();
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_coin()    sfx(2)
#define sfx_travel()  sfx(3)
#define sfx_fanfare() sfx(4)
#define sfx_doom()    sfx(5)


/* ---------------- o jogo ----------------------------------------
 * Tabuleiro de 24 pontos A-X como na descricao do original:
 * em cima, da esquerda para a direita, L..A; embaixo M..X.
 * Voce (pecas claras) anda com o alfabeto: sai de A (canto
 * superior direito), atravessa o topo ate L, desce para M e
 * vai ate X; sua casa interna e S-X e voce retira as pecas
 * alem de X (destino Y). A CPU (pecas escuras) anda ao
 * contrario e sua casa interna e A-F. Posicao inicial
 * classica: voce 2 em A, 5 em L, 3 em Q, 5 em S; CPU 2 em
 * X, 5 em M, 3 em H, 5 em F. Regras completas: dado a dado
 * (dupla = 4 jogadas), ponto com 2+ pecas adversarias e
 * bloqueado, peca sozinha atingida vai para a barra e tem
 * de reentrar antes de qualquer outra jogada, retirada so
 * com todas na casa interna (dado maior que a distancia so
 * do ponto ocupado mais distante), cubo de
 * dobra (comeca em 64=1 no centro; quem aceita fica dono e
 * so o dono pode redobrar), gamao (perdedor sem retirar
 * nenhuma) vale o dobro e backgammon (perdedor sem retirar
 * e com peca na barra ou na casa do vencedor) o triplo.
 * Entrada digitada: origem+destino, ex. SX; Z = barra,
 * Y = retirar. DEL cancela a selecao.
 */

int game_state; /* 0 titulo 1 pre-rolagem 2 jogando 3 dobra CPU
                   4 ajuda 6 fim */
signed char board[24];          /* + voce, - CPU */
unsigned char bar_men[2];         /* 0 voce, 1 CPU */
unsigned char off_men[2];
int skill;
int cube;               /* 1,2,4,8... (1 mostrado como 64) */
int cube_owner;         /* 0 centro 1 voce 2 CPU */
int score_p, score_c;
int winner;             /* 1 voce 2 CPU */
int win_kind;           /* 1 normal 2 gamao 3 backgammon 4 recusa */
int win_points;
unsigned char dice_rem[4];
int ndice;
unsigned char dice_show[2];
int sel_from;           /* -2 nenhuma, -1 barra, 0..23 ponto */
int moves_made;         /* jogadas do jogador na partida */

static int help_return;
static char msg1[28], msg2[28];
static char move_buf[24], move_mv[24];
static unsigned int rng_state;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int roll_die(void)
{
    return 1 + (int)(rng() % 6);
}

static void set_msg(const char *a, const char *b)
{
    scopy(msg1, a);
    scopy(msg2, b);
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)(score_p & 0xFF);
    *(volatile unsigned char *)0x0124 = (unsigned char)(score_p >> 8);
}

static int own_on(const signed char *b, int side, int pt)
{
    if (side == 0)
        return b[pt] > 0 ? b[pt] : 0;
    return b[pt] < 0 ? -b[pt] : 0;
}

/* from: -1 barra, 0..23 ponto. to: 0..23 ponto, 24 fora. */
static int legal_move(const signed char *b,
                      const unsigned char *bar, int side,
                      int from, int die, int *to)
{
    int dest, i;
    if (bar[side] > 0 && from != -1)
        return 0;
    if (from == -1) {
        if (bar[side] == 0)
            return 0;
        dest = side == 0 ? die - 1 : 24 - die;
    } else {
        if (own_on(b, side, from) == 0)
            return 0;
        dest = side == 0 ? from + die : from - die;
    }
    if (dest >= 0 && dest < 24) {
        if (own_on(b, 1 - side, dest) >= 2)
            return 0;
        *to = dest;
        return 1;
    }
    /* retirada: todas na casa; dado maior so do ponto
       ocupado mais distante da saida */
    if (bar[side] > 0)
        return 0;
    for (i = 0; i < 18; i++) {
        int pt = side == 0 ? i : i + 6;
        if (own_on(b, side, pt) > 0)
            return 0;
    }
    if (side == 0) {
        for (i = 18; i < from; i++)
            if (b[i] > 0)
                return 0;
    } else {
        for (i = from + 1; i < 6; i++)
            if (b[i] < 0)
                return 0;
    }
    *to = 24;
    return 1;
}

static void apply_on(signed char *b, unsigned char *bar,
                     unsigned char *off, int side,
                     int from, int to)
{
    int sign = side == 0 ? 1 : -1;
    if (from == -1)
        bar[side]--;
    else
        b[from] -= sign;
    if (to == 24) {
        off[side]++;
        return;
    }
    if (own_on(b, 1 - side, to) == 1) {
        b[to] = 0;
        bar[1 - side]++;
    }
    b[to] += sign;
}

static void copy_state(signed char *db, unsigned char *dbar,
                       unsigned char *doff,
                       const signed char *sb,
                       const unsigned char *sbar,
                       const unsigned char *soff)
{
    int i;
    for (i = 0; i < 24; i++)
        db[i] = sb[i];
    dbar[0] = sbar[0];
    dbar[1] = sbar[1];
    doff[0] = soff[0];
    doff[1] = soff[1];
}

static int any_legal_on(const signed char *b,
                        const unsigned char *bar, int side,
                        const unsigned char *dice, int n)
{
    int i, from, to;
    for (i = 0; i < n; i++)
        for (from = -1; from < 24; from++)
            if (legal_move(b, bar, side, from, dice[i], &to))
                return 1;
    return 0;
}

static int any_legal(int side)
{
    return any_legal_on(board, bar_men, side, dice_rem, ndice);
}

/* avaliacao da posicao do ponto de vista da CPU */
static int evaluate(const signed char *b,
                    const unsigned char *bar,
                    const unsigned char *off)
{
    int i, score, own, opp;
    score = (bar[0] - bar[1]) * 320;
    score += (off[1] - off[0]) * 90;
    for (i = 0; i < 24; i++) {
        own = b[i] < 0 ? -b[i] : 0;
        opp = b[i] > 0 ? b[i] : 0;
        score += opp * (24 - i) * 10 - own * (i + 1) * 10;
        if (own >= 2)
            score += i < 6 ? 20 : 11;
        else if (own == 1)
            score -= i >= 18 ? 6 : 17;
        if (opp == 1 && i < 18)
            score += 4;
        if (opp >= 2 && i < 6)
            score -= 14;
    }
    return score;
}

/* busca da CPU: melhor sequencia para os dados rolados */
static int ai_from[4], ai_to[4], ai_n;
static unsigned char ai_die[4];
static int ai_best_used, ai_best_score;
static int cur_from[4], cur_to[4];
static const unsigned char noise_max[5] = {0, 240, 100, 36, 0};
static unsigned char cur_die[4];

static void ai_search(const signed char *b,
                      const unsigned char *bar,
                      const unsigned char *off,
                      const unsigned char *dice, int n,
                      int depth)
{
    int i, from, to, j, m, moved, score, noise;
    signed char nb[24];
    unsigned char nbar[2], noff[2], nd[4];
    moved = 0;
    if (n > 0) {
        for (i = 0; i < n; i++) {
            if (i > 0 && dice[i] == dice[i - 1])
                continue;
            for (from = -1; from < 24; from++) {
                if (!legal_move(b, bar, 1, from, dice[i], &to))
                    continue;
                moved = 1;
                copy_state(nb, nbar, noff, b, bar, off);
                apply_on(nb, nbar, noff, 1, from, to);
                m = 0;
                for (j = 0; j < n; j++)
                    if (j != i)
                        nd[m++] = dice[j];
                cur_from[depth] = from;
                cur_to[depth] = to;
                cur_die[depth] = dice[i];
                ai_search(nb, nbar, noff, nd, m, depth + 1);
            }
        }
    }
    if (moved)
        return;
    score = evaluate(b, bar, off);
    noise = noise_max[skill]
        ? (int)(rng() % noise_max[skill]) : 0;
    score += noise;
    if (depth > ai_best_used
        || (depth == ai_best_used && score > ai_best_score)) {
        ai_best_used = depth;
        ai_best_score = score;
        ai_n = depth;
        for (i = 0; i < depth; i++) {
            ai_from[i] = cur_from[i];
            ai_to[i] = cur_to[i];
            ai_die[i] = cur_die[i];
        }
    }
}

/* ---------------- desenho -------------------------------------- */

#ifdef MONO
#define P_OUT 0
#define P_FILL 1
#define P_CEN 0
#define CPU_OUT 1
#define CPU_FILL 0
#define CPU_CEN 1
#else
#define P_OUT C_BAD
#define P_FILL C_TXT
#define P_CEN C_BG
#define CPU_OUT C_TXT
#define CPU_FILL C_BAD
#define CPU_CEN C_TXT
#endif

static void draw_disc(int x, int y, int side)
{
    unsigned char out_c = side == 0 ? P_OUT : CPU_OUT;
    unsigned char fill_c = side == 0 ? P_FILL : CPU_FILL;
    unsigned char cen_c = side == 0 ? P_CEN : CPU_CEN;
    rect(x + 1, y, 5, 7, out_c);
    rect(x, y + 1, 7, 5, out_c);
    rect(x + 1, y + 1, 5, 5, fill_c);
    rect(x + 3, y + 3, 1, 1, cen_c);
}

static void draw_triangle(int x, int y, int top, int alt)
{
    int i, w, yy;
    for (i = 0; i < 9; i++) {
        w = 9 - i;
        yy = top ? y + i * 5 : y + 40 - i * 5;
#ifdef MONO
        if (alt)
            rect(x + (9 - w) / 2, yy, w, 5, 1);
        else {
            rect(x + (9 - w) / 2, yy, 1, 5, 1);
            rect(x + (9 - w) / 2 + w - 1, yy, 1, 5, 1);
        }
#else
        rect(x + (9 - w) / 2, yy, w, 5, alt ? C_HI : C_BAD);
#endif
    }
}

static const int die_mask[7] =
    {0, 0x10, 0x101, 0x111, 0x145, 0x155, 0x16D};

static void draw_die(int x, int y, int value)
{
    int i;
#ifdef MONO
    rect(x, y, 11, 11, 1);
    rect(x + 1, y + 1, 9, 9, 0);
#else
    rect(x, y, 11, 11, C_TXT);
    rect(x + 1, y + 1, 9, 9, C_BG);
#endif
    for (i = 0; i < 9; i++)
        if (die_mask[value] & (1 << i))
            rect(x + 2 + (i % 3) * 3, y + 2 + (i / 3) * 3,
                 2, 2, C_TXT);
}

static void draw_board(void)
{
    int col, top, pt, x, y, i, n, side, shown;
    char letter[2];
    clear_screen();
    draw_text(2, 2, "BACKGAMMON NIVEL", C_TXT);
    draw_num(70, 2, skill, C_TXT);
    draw_text(82, 2, "CUBO", C_HI);
    draw_num(102, 2, cube == 1 ? 64 : cube, C_TXT);
    draw_text(114, 2, cube_owner == 1 ? "SEU" :
              cube_owner == 2 ? "CPU" : "", C_HI);
    draw_text(2, 10, "PLACAR VOCE", C_TXT);
    draw_num(50, 10, score_p, C_TXT);
    draw_text(62, 10, "X CPU", C_TXT);
    draw_num(86, 10, score_c, C_TXT);
    draw_text(2, 18, "FORA V", C_HI);
    draw_num(28, 18, off_men[0], C_TXT);
    draw_text(36, 18, "C", C_HI);
    draw_num(42, 18, off_men[1], C_TXT);
    draw_text(54, 18, "BARRA V", C_HI);
    draw_num(84, 18, bar_men[0], C_TXT);
    draw_text(92, 18, "C", C_HI);
    draw_num(98, 18, bar_men[1], C_TXT);
    rect(58, 26, 8, 126, C_PANEL);      /* barra central */
    letter[1] = 0;
    for (top = 1; top >= 0; top--) {
        for (col = 0; col < 12; col++) {
            pt = top ? 11 - col : 12 + col;
            x = 4 + col * 9 + (col >= 6 ? 8 : 0);
            letter[0] = (char)('A' + pt);
            draw_text(x + 3, top ? 26 : 145, letter,
                      sel_from == pt ? C_HI : C_TXT);
            draw_triangle(x, top ? 33 : 98, top, (col + top) & 1);
            if (sel_from == pt)
                rect(x, top ? 32 : 143, 9, 2, C_HI);
            n = board[pt];
            side = n < 0 ? 1 : 0;
            if (n < 0)
                n = -n;
            shown = n > 5 ? 5 : n;
            for (i = 0; i < shown; i++) {
                y = top ? 33 + i * 8 : 136 - i * 8;
                draw_disc(x + 1, y, side);
                if (i == 4 && n > 5)
                    draw_num(x + 3, y + 1, n,
                             side == 0 ? C_BG : C_TXT);
            }
        }
    }
    for (i = 0; i < bar_men[1] && i < 3; i++)
        draw_disc(59, 40 + i * 8, 1);
    if (bar_men[1] > 3)
        draw_num(61, 66, bar_men[1], C_TXT);
    for (i = 0; i < bar_men[0] && i < 3; i++)
        draw_disc(59, 124 - i * 8, 0);
    if (bar_men[0] > 3)
        draw_num(61, 98, bar_men[0], C_BG);
    if (sel_from == -1)
        rect(58, 96, 8, 1, C_HI);
    if (ndice > 0) {
        for (i = 0; i < ndice; i++)
            draw_die(28 + i * 14, 80, dice_rem[i]);
    } else {
        draw_die(28, 80, dice_show[0]);
        draw_die(42, 80, dice_show[1]);
    }
    rect(57, 79, 10, 13, C_TXT);        /* cubo na barra */
    rect(58, 80, 8, 11, C_BG);
    draw_num(cube == 1 || cube >= 10 ? 59 : 61, 83,
             cube == 1 ? 64 : cube, C_HI);
    draw_text(2, 154, msg1, C_TXT);
    draw_text(2, 162, msg2, C_TXT);
    {
        const char *prompt = "";
        if (game_state == 1)
            prompt = "ENTER ROLA D DOBRA H AJUDA";
        else if (game_state == 2 && sel_from == -2)
            prompt = "ORIGEM A-X OU Z BARRA";
        else if (game_state == 2)
            prompt = "DESTINO A-X/Y DEL CANCELA";
        else if (game_state == 3)
            prompt = "A ACEITA  R RECUSA";
        draw_text(2, 174, prompt, C_HI);
    }
}

static void draw_title(void)
{
    static const char *lines[] = {
        "GAMAO CONTRA A CPU", "PONTOS A-X, CASA S-X",
        "BARRA E CUBO", "GAMAO 2X, BACK 3X",
        "ORIGEM+DESTINO: EX SX", "Z BARRA - Y RETIRA",
        "NIVEL DA CPU: 1 A 4", "ENTER=NIVEL2 H=AJUDA",
        "MARCELO COELHO SILVA", "OAB-ES 28266"
    };
    int i;
    clear_screen();
    draw_text_big_c(8, "BACKGAMMON", C_TXT);
    draw_die(38, 26, 5);
    draw_die(54, 26, 3);
    draw_disc(76, 28, 0);
    draw_disc(86, 28, 1);
    for (i = 0; i < 10; i++)
        draw_text_c(48 + i * 10, lines[i], i == 6 ? C_HI : C_TXT);
    if (score_p + score_c > 0) {
        draw_text(34, 156, "PLACAR", C_HI);
        draw_num(62, 156, score_p, C_TXT);
        draw_text(74, 156, "X", C_TXT);
        draw_num(82, 156, score_c, C_TXT);
    }
    draw_text_c(174, "1-4 COMECA", C_HI);
}

static void draw_help(void)
{
    static const char *lines[] = {
        "VOCE ANDA A->X, CASA S-X",
        "CPU ANDA X->A, CASA A-F",
        "RETIRE AS 15 P/ VENCER",
        "DADO A DADO; DUPLA = 4X",
        "2+ PECAS BLOQUEIAM",
        "PECA SOZINHA ATINGIDA VAI",
        "P/ BARRA E REENTRA ANTES",
        "RETIRADA: TODAS NA CASA",
        "DADO SEM JOGADA SE PERDE",
        "D DOBRA O CUBO NA VEZ",
        "QUEM ACEITA FICA DONO",
        "ORIGEM+DESTINO, Z/Y, DEL"
    };
    int i;
    clear_screen();
    draw_text_big_c(6, "AJUDA", C_TXT);
    for (i = 0; i < 12; i++)
        draw_text(6, 28 + i * 11, lines[i], C_TXT);
    draw_text_c(172, "ENTER VOLTA", C_HI);
}

static void draw_end(void)
{
    clear_screen();
    draw_die(44, 18, dice_show[0]);
    draw_die(62, 18, dice_show[1]);
    if (winner == 1)
        draw_text_big_c(42, "VITORIA!", C_HI);
    else
        draw_text_big_c(42, "DERROTA", C_BAD);
    if (win_kind == 4)
        draw_text_c(62, "DOBRA RECUSADA", C_TXT);
    else if (win_kind == 3)
        draw_text_c(62, "BACKGAMMON! TRIPLO", C_TXT);
    else if (win_kind == 2)
        draw_text_c(62, "GAMAO! DOBRO", C_TXT);
    else
        draw_text_c(62, "TODAS AS PECAS FORA", C_TXT);
    draw_text(28, 80, "PONTOS", C_HI);
    draw_num(56, 80, win_points, C_TXT);
    draw_text(28, 94, "PLACAR VOCE", C_TXT);
    draw_num(76, 94, score_p, C_TXT);
    draw_text(88, 94, "X", C_TXT);
    draw_num(96, 94, score_c, C_TXT);
    draw_text_c(122, "ENTER VOLTA AO TITULO", C_HI);
}

/* ---------------- fluxo da partida ----------------------------- */

static void delay_frames(int n)
{
    int i;
    for (i = 0; i < n; i++)
        frame_wait();
}

static void end_game(int win_side, int kind)
{
    winner = win_side;
    win_kind = kind;
    if (kind == 4)
        win_points = cube;
    else
        win_points = cube * kind;
    if (win_side == 1)
        score_p += win_points;
    else
        score_c += win_points;
    mirror_score();
    game_state = 6;
    sel_from = -2;
    draw_end();
    if (win_side == 1)
        sfx_fanfare();
    else
        sfx_doom();
}

static int check_win(int side)
{
    int loser, i, kind;
    if (off_men[side] < 15)
        return 0;
    loser = 1 - side;
    kind = off_men[loser] > 0 ? 1 : 2;
    if (kind == 2) {
        if (bar_men[loser] > 0)
            kind = 3;
        for (i = 0; i < 6; i++) {
            int pt = side == 0 ? 18 + i : i;
            if (own_on(board, loser, pt) > 0)
                kind = 3;
        }
    }
    end_game(side + 1, kind);
    return 1;
}

static void consume_die(int die)
{
    int j, k;
    for (j = 0; j < ndice; j++)
        if (dice_rem[j] == die) {
            for (k = j; k < ndice - 1; k++)
                dice_rem[k] = dice_rem[k + 1];
            ndice--;
            return;
        }
}

static void cpu_move_with_dice(void)
{
    int i, hit;
    char *buf = move_buf, *mv = move_mv;
    ai_best_used = -1;
    ai_best_score = -30000;
    ai_n = 0;
    ai_search(board, bar_men, off_men, dice_rem, ndice, 0);
    if (ai_n == 0) {
        ndice = 0;
        set_msg("CPU SEM JOGADA.", "SUA VEZ.");
        draw_board();
        sfx_bad();
        delay_frames(18);
        game_state = 1;
        draw_board();
        return;
    }
    for (i = 0; i < ai_n; i++) {
        hit = 0;
        if (ai_to[i] < 24
            && own_on(board, 0, ai_to[i]) == 1)
            hit = 1;
        apply_on(board, bar_men, off_men, 1,
                 ai_from[i], ai_to[i]);
        consume_die(ai_die[i]);
        buf[0] = (ai_from[i] == -1 ? 'Z' : 'A' + ai_from[i]);
        buf[1] = '-';
        buf[2] = (ai_to[i] == 24 ? 'Y' : 'A' + ai_to[i]);
        buf[3] = 0;
        scopy(mv, "CPU: ");
        scat(mv, buf);
        if (hit)
            scat(mv, " ATINGIU VOCE!");
        scopy(buf, mv);
        set_msg(buf, "");
        draw_board();
        if (hit)
            sfx_bad();
        else
            sfx_coin();
        delay_frames(10);
        if (check_win(1))
            return;
    }
    ndice = 0;
    set_msg("SUA VEZ.", "ENTER ROLA.");
    game_state = 1;
    draw_board();
}

static void set_dice(int d1, int d2)
{
    dice_show[0] = d1;
    dice_show[1] = d2;
    dice_rem[0] = d1;
    dice_rem[1] = d2;
    ndice = 2;
    if (d1 == d2) {
        dice_rem[2] = d1;
        dice_rem[3] = d1;
        ndice = 4;
    }
}

static void cpu_turn(void)
{
    set_dice(roll_die(), roll_die());
    set_msg("CPU ROLOU.", "");
    draw_board();
    sfx_travel();
    delay_frames(12);
    cpu_move_with_dice();
}

static void cpu_phase(void)
{
    int adv;
    /* a CPU oferece dobra se estiver bem na frente */
    if (cube_owner == 0 || cube_owner == 2) {
        adv = evaluate(board, bar_men, off_men);
        if (adv > 320 && off_men[0] == 0) {
            game_state = 3;
            set_msg("CPU DOBRA!", "A ACEITA, R RECUSA.");
            draw_board();
            sfx_travel();
            return;
        }
    }
    cpu_turn();
}

static void player_no_moves_pass(void)
{
    set_msg("SEM JOGADA.", "VEZ DA CPU.");
    sel_from = -2;
    draw_board();
    sfx_bad();
    delay_frames(20);
    ndice = 0;
    cpu_phase();
}

static void player_roll(void)
{
    set_dice(roll_die(), roll_die());
    if (ndice == 4)
        set_msg("DUPLA! 4 JOGADAS.", "ORIGEM+DESTINO.");
    else
        set_msg("SUA JOGADA.", "ORIGEM+DESTINO.");
    sel_from = -2;
    game_state = 2;
    draw_board();
    sfx_coin();
    if (!any_legal(0))
        player_no_moves_pass();
}

static void new_game(int level)
{
    int i, rp, rc;
    skill = level;
    {
        static const signed char initial[24] = {
            2,0,0,0,0,-5,0,-3,0,0,0,5,
            -5,0,0,0,3,0,5,0,0,0,0,-2
        };
        for (i = 0; i < 24; i++)
            board[i] = initial[i];
    }
    bar_men[0] = 0;
    bar_men[1] = 0;
    off_men[0] = 0;
    off_men[1] = 0;
    cube = 1;
    cube_owner = 0;
    winner = 0;
    win_kind = 0;
    win_points = 0;
    sel_from = -2;
    moves_made = 0;
    rng_state = (unsigned int)(ticks * 977U + 31337U);
    /* rolagem de abertura: maior comeca com os dois dados */
    do {
        rp = roll_die();
        rc = roll_die();
    } while (rp == rc);
    set_dice(rp, rc);
    if (rp > rc) {
        game_state = 2;
        set_msg("VOCE COMECA.",
                "ORIGEM+DESTINO.");
        draw_board();
        sfx_coin();
        if (!any_legal(0))
            player_no_moves_pass();
    } else {
        game_state = 2;
        set_msg("CPU COMECA.", "");
        draw_board();
        sfx_travel();
        delay_frames(16);
        cpu_move_with_dice();
    }
}

static void move_fail(const char *a, const char *b)
{
    set_msg(a, b);
    sfx_bad();
    sel_from = -2;
    draw_board();
}

static void player_try_move(int dest_pt)
{
    int i, die_needed, die_idx, to, hit;
    int j;
    char *buf = move_buf, *mv = move_mv;
    if (sel_from == -1) {
        if (dest_pt == 24) {
            move_fail("DA BARRA NAO RETIRA.", "");
            return;
        }
        die_needed = dest_pt + 1;
    } else if (dest_pt == 24) {
        die_needed = 24 - sel_from;
    } else {
        die_needed = dest_pt - sel_from;
    }
    die_idx = -1;
    for (i = 0; i < ndice; i++)
        if (dice_rem[i] == die_needed)
            die_idx = i;
    /* retirada com dado maior que a distancia */
    if (die_idx < 0 && dest_pt == 24 && sel_from >= 0) {
        for (i = 0; i < ndice; i++)
            if (dice_rem[i] > die_needed)
                die_idx = i;
    }
    if (die_idx < 0
        || !legal_move(board, bar_men, 0, sel_from,
                       dice_rem[die_idx], &to)
        || to != dest_pt) {
        move_fail("JOGADA ILEGAL.", "VEJA DADOS E PONTO.");
        return;
    }
    hit = 0;
    if (to < 24 && own_on(board, 1, to) == 1)
        hit = 1;
    apply_on(board, bar_men, off_men, 0, sel_from, to);
    consume_die(dice_rem[die_idx]);
    (void)j;
    moves_made++;
    buf[0] = (sel_from == -1 ? 'Z' : 'A' + sel_from);
    buf[1] = '-';
    buf[2] = (to == 24 ? 'Y' : 'A' + to);
    buf[3] = 0;
    scopy(mv, "VOCE: ");
    scat(mv, buf);
    if (hit)
        scat(mv, " ATINGIU!");
    scopy(buf, mv);
    sel_from = -2;
    if (check_win(0))
        return;
    if (ndice == 0) {
        set_msg(buf, "VEZ DA CPU.");
        draw_board();
        if (hit)
            sfx_coin();
        else
            sfx_ok();
        delay_frames(12);
        cpu_phase();
        return;
    }
    set_msg(buf, "CONTINUE.");
    draw_board();
    if (hit)
        sfx_coin();
    else
        sfx_ok();
    if (!any_legal(0))
        player_no_moves_pass();
}

static void player_double(void)
{
    int adv;
    if (cube_owner == 2) {
        set_msg("CUBO E DA CPU.", "SO O DONO REDOBRA.");
        sfx_bad();
        draw_board();
        return;
    }
    adv = -evaluate(board, bar_men, off_men);
    if (adv > 580 && off_men[1] == 0) {
        set_msg("CPU RECUSA!", "");
        draw_board();
        delay_frames(16);
        end_game(1, 4);
        return;
    }
    cube *= 2;
    cube_owner = 2;
    set_msg("CPU ACEITA.", "ENTER ROLA OS DADOS.");
    draw_board();
    sfx_coin();
}

static void handle_key(int ch)
{
    if (game_state == 0) {
        if (ch >= '1' && ch <= '4')
            new_game(ch - '0');
        else if (ch == '[' || ch == '\\')
            new_game(2);
        else if (ch == 'H') {
            help_return = 0;
            game_state = 4;
            draw_help();
        }
        return;
    }
    if (game_state == 6) {
        if (ch == '[' || ch == '\\') {
            game_state = 0;
            draw_title();
        }
        return;
    }
    if (game_state == 4) {
        if (ch == '[' || ch == '\\' || ch == 'H') {
            game_state = help_return;
            if (game_state == 0)
                draw_title();
            else
                draw_board();
        }
        return;
    }
    if (game_state == 3) {
        if (ch == 'A') {
            cube *= 2;
            cube_owner = 1;
            set_msg("ACEITO. CUBO SEU.", "");
            draw_board();
            sfx_ok();
            delay_frames(10);
            cpu_turn();
        } else if (ch == 'R') {
            end_game(2, 4);
        }
        return;
    }
    if (game_state == 1) {
        if (ch == '[' || ch == '\\')
            player_roll();
        else if (ch == 'D')
            player_double();
        else if (ch == 'H') {
            help_return = 1;
            game_state = 4;
            draw_help();
        }
        return;
    }
    if (game_state == 2) {
        if (ch == ']' && sel_from != -2) {
            sel_from = -2;
            set_msg("CANCELADO.", "ORIGEM+DESTINO.");
            draw_board();
            return;
        }
        if (sel_from == -2) {
            if (ch == 'Z') {
                if (bar_men[0] > 0) {
                    sel_from = -1;
                    set_msg("ORIGEM: BARRA.", "DESTINO A-X.");
                    draw_board();
                } else {
                    set_msg("BARRA VAZIA.", "ORIGEM A-X.");
                    sfx_bad();
                    draw_board();
                }
            } else if (ch >= 'A' && ch <= 'X') {
                if (bar_men[0] > 0) {
                    set_msg("REENTRE COM Z.",
                            "ANTES DE OUTRA.");
                    sfx_bad();
                    draw_board();
                } else if (board[ch - 'A'] > 0) {
                    sel_from = ch - 'A';
                    set_msg("ORIGEM OK.",
                            "DESTINO A-X OU Y.");
                    draw_board();
                } else {
                    set_msg("SEM PECA SUA.", "ORIGEM A-X OU Z.");
                    sfx_bad();
                    draw_board();
                }
            }
            return;
        }
        /* destino */
        if (ch >= 'A' && ch <= 'X')
            player_try_move(ch - 'A');
        else if (ch == 'Y')
            player_try_move(24);
        return;
    }
}

/* ---------------- modo de jogo e partida ---------------- */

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
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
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
    game_state = 0;
    skill = 2;
    score_p = 0;
    score_c = 0;
    cube = 1;
    cube_owner = 0;
    sel_from = -2;
    ndice = 0;
    dice_show[0] = 5;
    dice_show[1] = 3;
    for (i = 0; i < 24; i++)
        board[i] = 0;
    bar_men[0] = 0;
    bar_men[1] = 0;
    off_men[0] = 0;
    off_men[1] = 0;
    __asm__("\tdi\n");
    gaming_mode_init();
#if VIDEO_RG6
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
        poll_input();
        if (ev_char)
            handle_key(ev_char);
        frame_wait();
    }
    return 0;
}
