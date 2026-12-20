/*
 * STRATEGY FOOTBALL ZX81 -> MC-1000
 * Troca declarada: Simon Says nao
 * tem edicao ZX81/TS1000 confirmada
 * (Sinclair Library lista so ZX
 * Spectrum 48K, Touchmaster 1984;
 * livro do TS2000/Spectrum traz
 * outro Simon Says) e o Simon
 * eletronico ja foi convertido
 * (simon-zx81). Substituto
 * confirmado: Strategy Football,
 * Timex Computer Corp., TS1000/
 * ZX81 (1983; Timex/Sinclair
 * Computers e lista de jogos ZX81).
 * Slug strategy-football livre no
 * catalogo, no repo e na sequencia
 * 133 (conferido antes de fixar e
 * antes de escrever).
 * Regras da descricao publica:
 * futebol americano de chamadas
 * de jogada, 1 jogador contra o
 * computador ou 2 frente a frente;
 * ataque: passe longo/curto,
 * corrida dentro/fora, punt e
 * chute; defesa escolhe formacao;
 * pontuacao completa com
 * touchdown, safety e field goal.
 * Adaptacoes declaradas: relogio
 * em jogadas por quarto, ponto
 * extra automatico (TD vale 7),
 * prorrogacao de morte subita se
 * empatar, campo horizontal.
 * Sem codigo, arte ou texto
 * copiados.
 * Titulo: A jogadores, Z duracao,
 * 2 som, H ajuda, M/ENTER teclado,
 * fogo joystick 1 (Q = baixo do
 * joystick; nao misture os dois).
 * Jogo: teclas 1-6 chamam a
 * jogada/defesa; no joystick,
 * esq/dir escolhe e fogo confirma;
 * D desiste, : pausa.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 133, conjunto ZX 81 - MC 1000.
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
/* CG6: margem verde, texto amarelo,
 * rio azul, pista e troncos vermelhos */
#define C_BG      0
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
    ld      (hl), 0x00  /* margem verde CG6 */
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

/* -------- o jogo: strategy football -------- */
/* Campo horizontal 64x48: faixa y8..31,
 * jarda 0..100 -> x 4..59. HUD linhas
 * 0-1, menu linhas 8-11. */
int game_state;
unsigned int score;
int games;
int players_opt, length_opt, sound_opt;
int poss_no, yard_no, down_no, togo_no;
int quarter_no, clock_no, score_a, score_b;
int plays_no, td_no, fg_no, punt_no;
int turnover_no, last_gain, last_play, def_play;
int sel_no, phase_no, result_no, end_reason;
int wins_no, frame_no, anim_yard, anim_from;
int wait_no, cpu_play;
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
    score = (unsigned int)(score_a * 100 + score_b);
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
#define COL_FIELD 0
#define COL_LINE 1
#define COL_OFF 3
#define COL_DEF 2
#define COL_BALL 1
#define COL_FIRST 3
#elif defined(MONO)
#define COL_FIELD 1
#define COL_LINE 0
#define COL_OFF 0
#define COL_DEF 0
#define COL_BALL 0
#define COL_FIRST 0
#else
#define COL_FIELD 0
#define COL_LINE 1
#define COL_OFF 3
#define COL_DEF 2
#define COL_BALL 1
#define COL_FIRST 3
#endif
static int yard_x(int yard){
    return 4 + yard * 55 / 100;
}
static void draw_field_band(void){
    int x, y, i, bx, fx;
    px_rect(0,8,64,24,COL_FIELD);
    /* end zones */
    px_rect(0,8,4,24,COL_DEF);
    px_rect(60,8,4,24,COL_OFF);
#ifdef MONO
    px_rect(1,9,2,22,1);
    px_rect(61,9,2,22,1);
#endif
#ifndef SG6
    for (i = 0; i <= 10; i++){
        x = yard_x(i * 10);
        for (y = 9; y < 31; y += 2)
            px_rect(x,y,1,1,COL_LINE);
    }
#endif
    px_rect(0,8,64,1,COL_LINE);
    px_rect(0,31,64,1,COL_LINE);
    /* linha de scrimmage e primeira descida */
    bx = yard_x(anim_yard);
    px_rect(bx,9,1,22,COL_BALL);
    fx = yard_x(yard_no + togo_no > 100 ? 100
                : yard_no + togo_no);
    if (phase_no != 2)
        px_rect(fx,9,1,22,COL_FIRST);
    /* formacoes: ataque a esquerda da bola,
     * defesa a direita (posse ataca p/ direita) */
    for (i = 0; i < 5; i++){
        px_rect(bx-3,12+i*4,2,2,COL_OFF);
        px_rect(bx+2,12+i*4,2,2,COL_DEF);
    }
    px_rect(bx-6,19,2,2,COL_OFF);
    px_rect(bx+6,15,2,2,COL_DEF);
    px_rect(bx+6,24,2,2,COL_DEF);
#ifdef MONO
    for (i = 0; i < 5; i++){
        px_rect(bx-2,13+i*4,1,1,1);
        px_rect(bx+3,13+i*4,1,1,1);
    }
#endif
    px_rect(bx,20,2,2,COL_BALL);
}
static void draw_hud(void){
    char buf[24]; char num[8];
    scopy(buf,"A");
    num_to_str(num,score_a); scat(buf,num);
    scat(buf," B");
    num_to_str(num,score_b); scat(buf,num);
    scat(buf," Q");
    num_to_str(num,quarter_no); scat(buf,num);
    scat(buf," ");
    num_to_str(num,clock_no); scat(buf,num);
    panel_line(0,buf,C_TXT);
    scopy(buf,poss_no?"B ":"A ");
    num_to_str(num,down_no); scat(buf,num);
    scat(buf,"A E");
    num_to_str(num,togo_no); scat(buf,num);
    scat(buf," J");
    num_to_str(num,yard_no); scat(buf,num);
    panel_line(1,buf,C_ACC);
    sync_score();
}
static void draw_menu(void){
    if (phase_no == 2){
        panel_line(8,msg_buf,C_TXT);
        panel_line(9,"",C_TXT);
        panel_line(10,"",C_TXT);
        panel_line(11,"",C_TXT);
        return;
    }
    if (phase_no == 1){
        panel_line(8,"DEFESA ESCOLHA",C_TXT);
        panel_line(9,"1 BLITZ 2 COBRE",C_ACC);
        panel_line(10,"3 LINHA 4 ZONA",C_TXT);
        panel_line(11,msg_buf,C_ACC);
        return;
    }
    panel_line(8,"1 LONGO 2 CURTO",C_TXT);
    panel_line(9,"3 DENTRO 4 FORA",C_ACC);
    panel_line(10,"5 PUNT 6 CHUTE",C_TXT);
    panel_line(11,msg_buf,C_ACC);
}
static void draw_field(void){
    clear_screen();
    draw_hud();
    draw_field_band();
    draw_menu();
}
static void draw_title_status(void){
    char buf[24]; char num[8];
    scopy(buf,"A: JOGADORES ");
    num_to_str(num,players_opt); scat(buf,num);
    panel_line(5,buf,C_TXT);
    panel_line(6,length_opt==0?"Z: CURTO":
                 length_opt==1?"Z: NORMAL":"Z: LONGO",C_ACC);
    panel_line(7,sound_opt?"2 SOM":"2 MUDO",C_TXT);
    sync_score();
}
static void draw_title(void){
    clear_screen();
    panel_line(0,"STRATEGY",C_ACC);
    panel_line(1,"FOOTBALL",C_TXT);
    panel_line(2,"FUTEBOL",C_ACC);
    panel_line(3,"AMERICANO",C_TXT);
    panel_line(4,"CHAME A JOGADA",C_ACC);
    draw_title_status();
    panel_line(8,"H AJUDA M JOGA",C_TXT);
    panel_line(9,"PREPARADO POR",C_ACC);
    panel_line(10,"MARCELO COELHO",C_TXT);
    panel_line(11,"SILVA",C_ACC);
    sync_score();
}
static void draw_help(void){
    static const char *const ls[7]={
        "1 LONGO 2 CURTO","3 DENTRO 4 FORA",
        "5 PUNT 6 CHUTE","DEFESA 1 A 4",
        "4 DESCIDAS P/ 10","TD 7 CHUTE 3",
        "SAFETY VALE 2"};
    int i;
    clear_screen();
    panel_line(0,"AJUDA",C_ACC);
    for(i=0;i<7;i++)
        panel_line(2+i,ls[i],(i&1)?C_ACC:C_TXT);
    panel_line(9,"JOY ESCOLHE+FOGO",C_TXT);
    panel_line(10,"NAO MISTURE",C_ACC);
    panel_line(11,"M VOLTA",C_TXT);
}
static int plays_per_quarter(void){
    if (length_opt == 0) return 8;
    if (length_opt == 2) return 16;
    return 12;
}
static void kickoff_to(int team){
    poss_no = team;
    yard_no = 25;
    down_no = 1;
    togo_no = 10;
    anim_yard = 25;
    anim_from = 25;
}
static void setup_game(void){
    score_a=0; score_b=0; score=0;
    quarter_no=1; clock_no=plays_per_quarter();
    plays_no=0; td_no=0; fg_no=0; punt_no=0;
    turnover_no=0; last_gain=0; last_play=0;
    def_play=0; sel_no=1; phase_no=0;
    result_no=0; end_reason=0; frame_no=0;
    wait_no=0; cpu_play=0;
    prev_input=-1;
    kickoff_to(0);
    game_state=2;
    set_msg("BOLA DO TIME A");
    draw_field();
}
static void finish_game(int reason){
    end_reason=reason; games++;
    if (reason==3){
        result_no=2;
        set_msg("VOCE DESISTIU"); beep(4);
    } else if (score_a > score_b){
        result_no=1; wins_no++;
        set_msg("TIME A VENCEU!"); beep(3);
    } else if (score_b > score_a){
        result_no=2;
        set_msg("TIME B VENCEU!"); beep(4);
    } else {
        result_no=0;
        set_msg("EMPATE!"); beep(2);
    }
    game_state=4;
    phase_no=2;
    draw_field();
    panel_line(9,"M NOVA T TITULO",C_TXT);
    sync_score();
}
/* fim de quarto/relogio; devolve 1 se acabou */
static int advance_clock(void){
    clock_no--;
    if (clock_no > 0) return 0;
    if (quarter_no >= 4){
        if (score_a != score_b){
            finish_game(1);
            return 1;
        }
        quarter_no = 5;
        clock_no = 99;
        set_msg("PRORROGACAO!");
        return 0;
    }
    quarter_no++;
    clock_no = plays_per_quarter();
    if (quarter_no == 3){
        kickoff_to(1);
        set_msg("2O TEMPO BOLA B");
    } else {
        set_msg("NOVO QUARTO");
    }
    return 0;
}
static void add_score(int team, int pts){
    if (team == 0) score_a += pts;
    else score_b += pts;
    sync_score();
}
static void msg_gain(const char *what, int gain){
    char num[8];
    scopy(msg_buf,what);
    if (gain >= 0) scat(msg_buf," +");
    else scat(msg_buf," ");
    if (gain < 0){
        scat(msg_buf,"-");
        num_to_str(num,-gain);
    } else {
        num_to_str(num,gain);
    }
    scat(msg_buf,num);
}
/* resolve a jogada chamada (last_play 1..6)
 * contra a defesa def_play 1..4 */
static void resolve_play(void){
    int gain, r, turnover, incomplete;
    int old_yard, old_poss;
    gain = 0; turnover = 0; incomplete = 0;
    old_yard = yard_no; old_poss = poss_no;
    plays_no++;
    anim_from = yard_no;
    if (last_play == 5){
        int dist, land;
        punt_no++;
        dist = 35 + rng_next(16);
        land = yard_no + dist;
        set_msg("PUNT!");
        beep(2);
        if (land >= 100){
            kickoff_to(poss_no ? 0 : 1);
            set_msg("PUNT TOUCHBACK");
        } else {
            poss_no = poss_no ? 0 : 1;
            yard_no = 100 - land;
            down_no = 1; togo_no = 10;
            anim_yard = yard_no;
        }
        phase_no = 2; wait_no = 70;
        if (advance_clock()) return;
        draw_field();
        return;
    }
    if (last_play == 6){
        int dist, chance;
        dist = 117 - yard_no;
        chance = 98 - dist;
        if (chance > 92) chance = 92;
        if (chance < 25) chance = 25;
        if (rng_next(100) < chance){
            fg_no++;
            add_score(poss_no,3);
            set_msg("CHUTE CERTO! +3");
            beep(3);
            if (quarter_no == 5){
                finish_game(1); return;
            }
            kickoff_to(poss_no ? 0 : 1);
        } else {
            set_msg("CHUTE FORA!");
            beep(4);
            poss_no = poss_no ? 0 : 1;
            yard_no = 100 - old_yard;
            if (yard_no < 20) yard_no = 20;
            down_no = 1; togo_no = 10;
            anim_yard = yard_no;
        }
        phase_no = 2; wait_no = 70;
        if (advance_clock()) return;
        draw_field();
        return;
    }
    r = rng_next(100);
    if (last_play == 1){
        if (r < 12) turnover = 1;
        else if (r < 45) incomplete = 1;
        else gain = 12 + rng_next(25);
    } else if (last_play == 2){
        if (r < 6) turnover = 1;
        else if (r < 30) incomplete = 1;
        else gain = 3 + rng_next(10);
    } else if (last_play == 3){
        if (r < 4) turnover = 1;
        else gain = rng_next(8) - 2;
    } else {
        if (r < 5) turnover = 1;
        else gain = rng_next(12) - 3;
    }
    /* defesa x jogada */
    if (!turnover && !incomplete){
        if (def_play == 1){
            if (last_play <= 2){
                if (rng_next(100) < 25) gain = -7;
                else gain -= 4;
            } else gain -= 2;
        } else if (def_play == 2){
            if (last_play == 1) gain -= 8;
            else if (last_play == 2) gain -= 2;
            else gain += 2;
        } else if (def_play == 3){
            if (last_play == 3) gain -= 3;
            else if (last_play == 4) gain -= 1;
            else gain += 3;
        } else {
            if (last_play == 2) gain -= 3;
            else if (last_play == 1) gain -= 3;
            else gain += 1;
        }
    }
    if (def_play == 2 && last_play == 1 && !turnover
        && rng_next(100) < 8)
        turnover = 1;
    last_gain = gain;
    phase_no = 2; wait_no = 70;
    if (turnover){
        turnover_no++;
        set_msg(last_play <= 2 ? "INTERCEPTADO!"
                               : "FUMBLE! PERDEU");
        beep(4);
        poss_no = poss_no ? 0 : 1;
        yard_no = 100 - old_yard;
        if (yard_no < 5) yard_no = 5;
        if (yard_no > 95) yard_no = 95;
        down_no = 1; togo_no = 10;
        anim_yard = yard_no;
        if (advance_clock()) return;
        draw_field();
        return;
    }
    if (incomplete){
        last_gain = 0;
        set_msg("INCOMPLETO");
        beep(1);
    } else if (last_play <= 2){
        msg_gain("PASSE",gain);
        beep(0);
    } else {
        msg_gain("CORRIDA",gain);
        beep(0);
    }
    yard_no += gain;
    anim_yard = yard_no;
    if (anim_yard < 0) anim_yard = 0;
    if (anim_yard > 100) anim_yard = 100;
    if (yard_no >= 100){
        td_no++;
        add_score(old_poss,7);
        set_msg("TOUCHDOWN! +7");
        beep(3);
        if (quarter_no == 5){
            finish_game(1); return;
        }
        kickoff_to(old_poss ? 0 : 1);
        anim_from = 100;
        if (advance_clock()) return;
        draw_field();
        return;
    }
    if (yard_no <= 0){
        add_score(old_poss ? 0 : 1,2);
        set_msg("SAFETY! +2 DEFESA");
        beep(4);
        if (quarter_no == 5){
            finish_game(1); return;
        }
        kickoff_to(old_poss ? 0 : 1);
        if (advance_clock()) return;
        draw_field();
        return;
    }
    if (gain >= togo_no){
        down_no = 1;
        togo_no = 100 - yard_no;
        if (togo_no > 10) togo_no = 10;
        if (!incomplete) set_msg("1A DESCIDA!");
    } else {
        togo_no -= gain;
        down_no++;
        if (down_no > 4){
            turnover_no++;
            set_msg("PERDEU A BOLA!");
            beep(4);
            poss_no = poss_no ? 0 : 1;
            yard_no = 100 - yard_no;
            down_no = 1; togo_no = 10;
            anim_yard = yard_no;
        }
    }
    if (advance_clock()) return;
    draw_field();
}
static int cpu_offense(void){
    if (down_no == 4){
        if (yard_no >= 65) return 6;
        if (togo_no > 3) return 5;
    }
    return 1 + rng_next(4);
}
static int cpu_defense(void){
    return 1 + rng_next(4);
}
/* jogador chamou play (1..6) na fase atual */
static void call_play(int play){
    if (phase_no == 0){
        /* fase de ataque: quem ataca chama */
        if (players_opt == 1 && poss_no == 1)
            return; /* nao deveria ocorrer */
        last_play = play;
        if (players_opt == 2){
            if (play >= 5){
                def_play = 4;
                resolve_play();
            } else {
                phase_no = 1;
                set_msg("DEFESA ESCOLHE");
                draw_field();
            }
        } else {
            def_play = cpu_defense();
            resolve_play();
        }
    } else if (phase_no == 1){
        /* fase de defesa */
        if (play < 1 || play > 4) return;
        def_play = play;
        resolve_play();
    }
}
/* prepara a proxima chamada apos o resultado */
static void next_call(void){
    if (game_state != 2) return;
    anim_yard = yard_no;
    anim_from = yard_no;
    sel_no = 1;
    if (players_opt == 1 && poss_no == 1){
        /* CPU ataca, jogador defende */
        last_play = cpu_offense();
        if (last_play >= 5){
            def_play = 4;
            resolve_play();
            return;
        }
        phase_no = 1;
        set_msg("DEFENDA! 1 A 4");
    } else {
        phase_no = 0;
        set_msg(poss_no ? "ATAQUE DO B" : "ATAQUE DO A");
    }
    draw_field();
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
    if (phase_no == 2){
        /* animacao da bola ate a nova jarda */
        if (frame_no % 3 == 0
            && anim_yard != yard_no){
            if (anim_yard < yard_no) anim_yard++;
            else anim_yard--;
            draw_field_band();
        }
        if (wait_no > 0) wait_no--;
        if (wait_no == 0) next_call();
        sync_score();
        return;
    }
    if (control_joystick_mode){
        int maxsel;
        maxsel = (phase_no == 1) ? 4 : 6;
        if (edge & MOVE_LEFT){
            sel_no--;
            if (sel_no < 1) sel_no = maxsel;
            msg_gain("ESCOLHA",sel_no);
            draw_menu();
        } else if (edge & MOVE_RIGHT){
            sel_no++;
            if (sel_no > maxsel) sel_no = 1;
            msg_gain("ESCOLHA",sel_no);
            draw_menu();
        } else if (edge & MOVE_FIRE){
            call_play(sel_no);
        }
    } else {
        if (ev_char >= '1' && ev_char <= '6')
            call_play(ev_char - '0');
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
    games=0; wins_no=0; score=0;
    players_opt=1; length_opt=1; sound_opt=1;
    poss_no=0; yard_no=25; down_no=1; togo_no=10;
    quarter_no=1; clock_no=12; score_a=0; score_b=0;
    plays_no=0; td_no=0; fg_no=0; punt_no=0;
    turnover_no=0; last_gain=0; last_play=0;
    def_play=0; sel_no=1; phase_no=0;
    result_no=0; end_reason=0; frame_no=0;
    wait_no=0; cpu_play=0;
    anim_yard=25; anim_from=25;
    prev_input=0; prev_state=2;
    scopy(msg_buf,"STRATEGY FOOTBALL");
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
            } else if (ev_char == 'A') {
                players_opt = players_opt==1?2:1;
                draw_title_status();
            } else if (ev_char == 'Z') {
                length_opt++;
                if (length_opt>2) length_opt=0;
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
