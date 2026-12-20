/*
 * CONSTELLATION ZX81 -> MC-1000
 * Troca declarada: Capture the
 * Flag (brincadeira de rua) nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas (NVG/WOS,
 * Sinclair Library, Timex/Sinclair
 * Computers, zx81stuff): o jogo
 * de computador desse nome consta
 * para Atari 8-bit/VIC-20 (1983)
 * e DOS (1993), nao ZX81.
 * Substituto confirmado:
 * Constellation, Bug-Byte, ZX81,
 * 1981 (Centre for Computing
 * History: "a qualquer hora, em
 * qualquer lugar, trace as
 * estrelas acima de voce").
 * Slug constellation livre no
 * catalogo, no repo e na
 * sequencia 135 (conferido antes
 * de fixar e antes de escrever).
 * Adaptacao declarada: o programa
 * de astronomia vira jogo de
 * identificar a constelacao
 * desenhada no ceu entre 3 nomes,
 * contra o relogio, 10 rodadas,
 * 3 erros encerram. Formas
 * simplificadas desenhadas de
 * memoria (coordenadas proprias),
 * sem codigo, arte ou texto
 * copiados.
 * Titulo: V nivel, 2 som, H
 * ajuda, M/ENTER teclado, fogo
 * joystick 1 (Q = baixo do
 * joystick; nao misture os dois).
 * Jogo: O/P ou joystick esq/dir
 * escolhem, M ou fogo confirma;
 * D desiste, : pausa.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 135, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global).
 * BSS<$4000. Sem soma de comparacoes
 * booleanas.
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
#define C_BANK    0
#define C_RIVER   4
#define C_ROAD    4
#define C_CAR     1
#define C_LOG     0
#define C_FROG    1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_BANK    1
#define C_RIVER   1
#define C_ROAD    1
#define C_CAR     0
#define C_LOG     0
#define C_FROG    0
#else
/* CG6: ceu azul, estrelas amarelas */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_BANK    0
#define C_RIVER   2
#define C_ROAD    3
#define C_CAR     1
#define C_LOG     3
#define C_FROG    1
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
    ld      (hl), 0xAA  /* ceu azul CG6 (2,2,2,2) */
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
    int j, bx, bx0, bx1, x0, x1, d;
    unsigned char *row, mask, m;
    x0 = ex; x1 = ex + ew - 1;
    if (x0 < 0) x0 = 0;
    if (x1 > 63) x1 = 63;
    if (x1 < x0) return;
    bx0 = x0 >> 1; bx1 = x1 >> 1;
    for (j = 0; j < eh; j++) {
        int y;
        y = ey + j;
        if (y < 0 || y > 47) continue;
        d = sg_div3[y];
        row = sg_target + d * 32;
        m = (unsigned char)(1 << (5 - 2 * (y - d * 3)));
        for (bx = bx0; bx <= bx1; bx++) {
            mask = 0;
            if (bx == bx0 && (x0 & 1))
                mask = (unsigned char)(m >> 1);
            else if (bx == bx1 && !(x1 & 1))
                mask = m;
            else
                mask = (unsigned char)(m | (m >> 1));
            if (c >= 4)
                row[bx] = (unsigned char)(row[bx] & ~mask);
            else
                row[bx] = (unsigned char)((row[bx] & 0x3F)
                    | mask | (c << 6));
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


/* -------- o jogo: constellation -------- */
/* Grade 64x48. HUD linhas 0-1,
 * ceu y8..33, opcoes linhas 9-11.
 * Identifique a constelacao
 * desenhada entre 3 nomes. */
int game_state;
unsigned int score;
int games;
int level_opt, sound_opt;
int round_no, correct_no, wrong_no;
int const_no, choice_no, answer_no;
int opt_no[3];
int time_no, frame_no, wait_no;
int end_reason, result_no, hi_no;
int stars_no, shown_no;
static int prev_input, prev_state;
static unsigned int rng_state;
static char msg_buf[24];
static void set_msg(const char *s){ scopy(msg_buf,s); }
static int rng_next(int mod){
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static void beep(int kind){ if (sound_opt) sfx(kind); }
static void sync_score(void){
    *(volatile unsigned char *)0x0123=(unsigned char)(score&0xFF);
    *(volatile unsigned char *)0x0124=(unsigned char)((score>>8)&0xFF);
}
static void px_rect(int x,int y,int w,int h,unsigned char c){
    if (x<0){ w+=x; x=0; }
    if (y<0){ h+=y; y=0; }
    if (x+w>64) w=64-x;
    if (y+h>48) h=48-y;
    if (w<=0 || h<=0) return;
#ifdef SG6
    rect_el(x,y,w,h,c);
#else
    rect(x*2,y*4,w*2,h*4,c);
#endif
}
#if defined(SG6)
#define COL_STAR 1
#define COL_LINE 0
#define COL_SEL  3
#elif defined(MONO)
#define COL_STAR 0
#define COL_LINE 0
#define COL_SEL  0
#else
#define COL_STAR 1
#define COL_LINE 3
#define COL_SEL  3
#endif

#define NCONST 8
static const char *const cname[NCONST]={
    "ORION","CRUZ DO SUL","URSA MAIOR","ESCORPIAO",
    "LEAO","TOURO","CISNE","CASSIOPEIA"};
/* pontos (x 6..57, y 0..24 no ceu),
 * -1 encerra; segmentos pares de
 * indices, -1 encerra. Formas
 * simplificadas, coordenadas
 * proprias. */
static const signed char cpts[NCONST][20]={
 /* ORION: ombros, cinto, joelhos */
 {22,2,42,4,29,12,32,13,35,14,24,23,42,22,-1,-1,-1,-1,-1,-1},
 /* CRUZ DO SUL */
 {32,2,32,12,32,22,24,13,40,11,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},
 /* URSA MAIOR: concha e cabo */
 {12,14,22,12,24,20,14,22,32,10,42,6,52,8,-1,-1,-1,-1,-1,-1},
 /* ESCORPIAO: garra, corpo, cauda */
 {10,4,16,8,20,12,27,14,34,15,41,14,47,10,50,5,46,2,-1,-1},
 /* LEAO: foice e triangulo */
 {16,4,12,10,14,16,20,19,30,16,44,18,38,8,-1,-1,-1,-1,-1,-1},
 /* TOURO: V e chifres */
 {14,4,24,12,32,16,40,12,50,4,32,8,-1,-1,-1,-1,-1,-1,-1,-1},
 /* CISNE: cruz longa */
 {32,1,32,9,32,17,32,24,18,10,46,10,-1,-1,-1,-1,-1,-1,-1,-1},
 /* CASSIOPEIA: W */
 {10,6,21,16,32,8,43,16,54,6,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}
};
static const signed char cseg[NCONST][20]={
 {0,2,1,4,2,3,3,4,2,5,4,6,0,1,-1,-1,-1,-1,-1,-1},
 {0,1,1,2,3,1,1,4,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},
 {0,1,1,2,2,3,3,0,1,4,4,5,5,6,-1,-1,-1,-1,-1,-1},
 {0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,-1,-1,-1,-1},
 {0,1,1,2,2,3,3,4,4,5,5,6,6,4,-1,-1,-1,-1,-1,-1},
 {0,1,1,2,2,3,3,4,5,2,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},
 {0,1,1,2,2,3,4,1,1,5,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},
 {0,1,1,2,2,3,3,4,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}
};
static int const_stars(int c){
    int i;
    for (i=0;i<9;i++)
        if (cpts[c][i*2]<0) return i;
    return 9;
}

static void draw_line_pts(int x0,int y0,int x1,int y1){
    int i, steps, dx, dy;
    dx=x1-x0; if (dx<0) dx=-dx;
    dy=y1-y0; if (dy<0) dy=-dy;
    steps=dx>dy?dx:dy;
    if (steps==0) steps=1;
    for (i=0;i<=steps;i+=2)
        px_rect(x0+(x1-x0)*i/steps,
                y0+(y1-y0)*i/steps,1,1,COL_LINE);
}
static void draw_sky(void){
    int i, n, x, y;
    /* estrelas de fundo fixas */
    for (i=0;i<40;i++){
        x=(i*37+11)%62+1;
        y=8+(i*17+5)%26;
        px_rect(x,y,1,1,COL_STAR);
    }
    if (level_opt<2){
        for (i=0;i<10;i++){
            int a=cseg[const_no][i*2];
            int b=cseg[const_no][i*2+1];
            if (a<0) break;
            draw_line_pts(cpts[const_no][a*2],
                9+cpts[const_no][a*2+1],
                cpts[const_no][b*2],
                9+cpts[const_no][b*2+1]);
        }
    }
    n=const_stars(const_no);
    stars_no=n;
    for (i=0;i<n;i++){
        x=cpts[const_no][i*2];
        y=9+cpts[const_no][i*2+1];
        px_rect(x-1,y,3,1,COL_STAR);
        px_rect(x,y-1,1,3,COL_STAR);
    }
    shown_no++;
}
static void draw_hud(void){
    char buf[24]; char num[8];
    scopy(buf,"PTS ");
    num_to_str(num,(int)score); scat(buf,num);
    scat(buf," ROD ");
    num_to_str(num,round_no); scat(buf,num);
    scat(buf,"/10");
    panel_line(0,buf,C_TXT);
    scopy(buf,"CERTA ");
    num_to_str(num,correct_no); scat(buf,num);
    scat(buf," ERROS ");
    num_to_str(num,wrong_no); scat(buf,num);
    panel_line(1,buf,C_ACC);
    sync_score();
}
static void draw_timebar(void){
    int w;
    w=time_no/10;
    if (w>60) w=60;
    if (w<0) w=0;
#ifdef SG6
    px_rect(2,7,60,1,C_BG);
    if (w>0) px_rect(2,7,w,1,COL_SEL);
#else
    px_rect(2,35,60,1,C_BG);
    if (w>0) px_rect(2,35,w,1,COL_SEL);
#endif
}
static void draw_options(void){
    int i;
    char buf[24];
    for (i=0;i<3;i++){
        scopy(buf, i==choice_no?"> ":"  ");
        scat(buf,cname[opt_no[i]]);
        panel_line(9+i,buf,
            i==choice_no?C_ACC:C_TXT);
    }
}
static void draw_field(void){
    clear_screen();
    draw_hud();
    draw_sky();
    draw_timebar();
    panel_line(8,msg_buf,C_ACC);
    draw_options();
}
static void draw_title_status(void){
    char buf[24]; char num[8];
    scopy(buf,"V: NIVEL ");
    num_to_str(num,level_opt+1); scat(buf,num);
    panel_line(5,buf,C_TXT);
    panel_line(6,level_opt==0?"COM LINHAS":
                 level_opt==1?"RAPIDO":
                 "SEM LINHAS",C_ACC);
    panel_line(7,sound_opt?"2 SOM":"2 MUDO",C_TXT);
    sync_score();
}
static void draw_title(void){
    clear_screen();
    panel_line(0,"CONSTELLATION",C_ACC);
    panel_line(1,"QUE CONSTELACAO",C_TXT);
    panel_line(2,"E ESTA?",C_ACC);
    panel_line(3,"OLHE O CEU E",C_TXT);
    panel_line(4,"ESCOLHA O NOME",C_ACC);
    draw_title_status();
    panel_line(8,"H AJUDA M JOGA",C_TXT);
    panel_line(9,"PREPARADO POR",C_ACC);
    panel_line(10,"MARCELO COELHO",C_TXT);
    panel_line(11,"SILVA",C_ACC);
    sync_score();
}
static void draw_help(void){
    static const char *const ls[7]={
        "A FORMA APARECE","NO CEU ESTRELADO",
        "O/P ESCOLHE O NOME","M CONFIRMA",
        "10 RODADAS","3 ERROS ENCERRAM",
        "ACERTO VALE 100"};
    int i;
    clear_screen();
    panel_line(0,"AJUDA",C_ACC);
    for(i=0;i<7;i++)
        panel_line(2+i,ls[i],(i&1)?C_ACC:C_TXT);
    panel_line(9,"JOY ESQ/DIR+FOGO",C_TXT);
    panel_line(10,"NAO MISTURE",C_ACC);
    panel_line(11,"M VOLTA",C_TXT);
}

static void new_round(void){
    int i, c;
    round_no++;
    const_no=rng_next(NCONST);
    answer_no=rng_next(3);
    for (i=0;i<3;i++){
        if (i==answer_no){
            opt_no[i]=const_no;
        } else {
            do {
                c=rng_next(NCONST);
            } while (c==const_no
                     || (i>0 && c==opt_no[0])
                     || (i>1 && c==opt_no[1]));
            opt_no[i]=c;
        }
    }
    choice_no=0;
    time_no=level_opt==0?900:
            level_opt==1?450:600;
    wait_no=0;
    set_msg("QUE CONSTELACAO");
    draw_field();
}
static void setup_game(void){
    score=0; round_no=0;
    correct_no=0; wrong_no=0;
    frame_no=0; wait_no=0;
    end_reason=0; result_no=0;
    shown_no=0; prev_input=-1;
    game_state=2;
    new_round();
}
static void finish_game(int reason){
    end_reason=reason; games++;
    if ((int)score>hi_no) hi_no=(int)score;
    if (reason==3){
        result_no=2;
        set_msg("VOCE DESISTIU");
    } else if (reason==2){
        result_no=1;
        set_msg("FIM: 3 ERROS");
    } else {
        result_no=1;
        set_msg("FIM: 10 RODADAS");
    }
    beep(3);
    game_state=4;
    draw_field();
    panel_line(11,"M NOVA T TITULO",C_TXT);
    sync_score();
}
static void answer_now(int ok){
    if (ok){
        correct_no++;
        score+=100+time_no/10;
        set_msg("CERTO! MUITO BEM");
        beep(3);
    } else {
        wrong_no++;
        set_msg("ERRADO...");
        beep(4);
    }
    wait_no=60;
    draw_hud();
    panel_line(8,msg_buf,C_ACC);
    /* revela o nome certo */
    choice_no=answer_no;
    draw_options();
}
static void play_frame(int input){
    int edge;
    if (prev_input<0){ prev_input=input; return; }
    edge=input & ~prev_input;
    prev_input=input;
    if (game_state!=2) return;
    if (!control_joystick_mode && ev_char=='D'){
        finish_game(3); return;
    }
    frame_no++;
    if (wait_no>0){
        wait_no--;
        if (wait_no==0){
            if (wrong_no>=3){
                finish_game(2); return;
            }
            if (round_no>=10){
                finish_game(1); return;
            }
            new_round();
        }
        sync_score();
        return;
    }
    if (edge & MOVE_LEFT){
        choice_no--;
        if (choice_no<0) choice_no=2;
        draw_options();
        beep(2);
    }
    if (edge & MOVE_RIGHT){
        choice_no++;
        if (choice_no>2) choice_no=0;
        draw_options();
        beep(2);
    }
    if (edge & MOVE_FIRE){
        answer_now(choice_no==answer_no);
        return;
    }
    if (time_no>0){
        time_no--;
        if ((time_no%10)==0) draw_timebar();
        if (time_no==0){
            answer_now(0);
            set_msg("TEMPO ESGOTADO");
            panel_line(8,msg_buf,C_ACC);
            return;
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
    games=0; score=0; hi_no=0;
    level_opt=0; sound_opt=1;
    round_no=0; correct_no=0; wrong_no=0;
    const_no=0; choice_no=0; answer_no=0;
    opt_no[0]=0; opt_no[1]=1; opt_no[2]=2;
    time_no=0; frame_no=0; wait_no=0;
    end_reason=0; result_no=0;
    stars_no=0; shown_no=0;
    prev_input=0; prev_state=2;
    scopy(msg_buf,"CONSTELLATION");
    rng_state=13579;
    game_state=0;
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
            } else if (ev_char == 'V') {
                level_opt++;
                if (level_opt>2) level_opt=0;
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
                draw_field();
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
                draw_field();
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
