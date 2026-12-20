/*
 * DICE GAME ZX81 -> MC-1000
 * Troca declarada: Farkle nao tem
 * edicao ZX81/TS1000 confirmada nas
 * buscas (NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers, zx81stuff);
 * so aparece em versoes modernas. O
 * primeiro substituto cogitado,
 * Another Dice Game, colidiu com outro
 * conversor da sequencia 126 e foi
 * abandonado para nao duplicar.
 * Substituto confirmado: "Dice Game",
 * programa ZX81/TS1000 (198x) do
 * Timex/Sinclair Computers: banca de
 * 30, aposta ate a banca num numero de
 * 1 a 6, tres dados rolados e cada
 * dado igual ao numero paga a aposta.
 * Slug dice-game livre no catalogo, no
 * repo e na sequencia 126.
 * Recriacao original das regras
 * publicas, sem ROM/codigo/arte
 * copiados. Adaptacoes: aposta de 1 a
 * 10 (limitada a banca), banca inicial
 * 30/60/100 e meta 60/100/200 no
 * titulo (meta ou banca zerada encerra;
 * padrao fiel banca 30), D encerra com
 * a banca atual.
 * Titulo: A banca, Z meta, 2 som,
 * H ajuda, M/ENTER teclado, fogo
 * joystick 1 (Q = baixo; nao misture).
 * Jogo: O/P ou esq/dir numero alvo,
 * A/Z ou cima/baixo aposta, digitos
 * 1-6 alvo direto (teclado), M/fogo
 * rola os 3 dados, D desiste, : pausa
 * (teclado), esq+dir pausa (joystick).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 126, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito a cada varredura,
 * desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * tudo em blocos; EMU1000 nao
 * renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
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



/* -------- o jogo: dice game -------- */
int game_state;
unsigned int score;
int games;
int bank_opt, goal_opt, sound_opt;
int bank_no, goal_no, bet_no, target_no;
int die_no[3], hits_no;
int rolls_no, bet_wins, bet_losses, triples;
int wins_no, deaths, result_no, end_reason;
int last_hits, last_delta, last_target, peak_no;
int phase_no, prev_state;
static int prev_input;
static unsigned int rng_state;
static char msg_buf[24];
static void set_msg(const char *s){ scopy(msg_buf,s); }
static int rng_next(int mod){
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static void beep(int kind){ if (sound_opt) sfx(kind); }
static void sync_score(void){
    phase_no = (game_state==4)?2:(game_state>=2)?1:0;
    score = (unsigned int)bank_no;
    *(volatile unsigned char *)0x0123=(unsigned char)(score&0xFF);
    *(volatile unsigned char *)0x0124=(unsigned char)((score>>8)&0xFF);
}
/* alvo 1..6 em caixas numeradas */
static void draw_target(int idx){
    int sel; char buf[2];
    sel = (target_no==idx+1 && game_state==2);
    buf[0]=(char)('1'+idx); buf[1]=0;
#ifdef SG6
    {
        int px; px=2+idx*10;
        rect_el(px,10,9,9, sel?3:1);
        { int r,col; unsigned int g;
          g=glyph_for(buf[0]);
          for(r=0;r<5;r++) for(col=0;col<3;col++)
            if(((g>>(12-r*3))&7)&(4>>col))
              sg_plot_el(px+3+col,12+r, sel?1:4); }
        rect_el(px,20,9,1, sel?3:C_BG);
    }
#else
    {
        int px; px=4+idx*20;
        rect(px,32,20,34,C_BG);
        if (sel){
#ifdef MONO
            rect(px+1,32,18,30,0);
#else
            rect(px+1,32,18,30,3);
#endif
        } else {
#ifdef MONO
            rect(px+1,32,18,1,0); rect(px+1,61,18,1,0);
            rect(px+1,32,1,30,0); rect(px+18,32,1,30,0);
#else
            rect(px+1,32,18,30,1);
#endif
        }
        draw_text_xy(px+6,42,buf, sel?1:0);
        if (sel) rect(px+1,64,18,3,C_ACC);
    }
#endif
}
static void draw_targets(void){int i;for(i=0;i<6;i++)draw_target(i);}
static void draw_die(int slot,int v){
    static const char pip_x[7][6]={
        {0,0,0,0,0,0},{1,0,0,0,0,0},{0,2,0,0,0,0},
        {0,1,2,0,0,0},{0,2,0,2,0,0},{0,2,1,0,2,0},
        {0,2,0,2,0,2}};
    static const char pip_y[7][6]={
        {0,0,0,0,0,0},{1,0,0,0,0,0},{0,2,0,0,0,0},
        {0,1,2,0,0,0},{0,0,2,2,0,0},{0,0,1,2,2,0},
        {0,0,1,1,2,2}};
    int i, hit;
    hit = (v!=0 && v==last_target && rolls_no>0);
#ifdef SG6
    {
        int px; px=10+slot*16;
        rect_el(px,24,11,9, v?(hit?3:1):C_BG);
        for(i=0;i<v;i++)
            rect_el(px+1+pip_x[v][i]*4,25+pip_y[v][i]*3,2,2,4);
    }
#else
    {
        int px; px=16+slot*34;
        rect(px,76,28,28,C_BG);
        if(v){
            if (hit){
#ifdef MONO
                rect(px,76,28,28,0);
#else
                rect(px,76,28,28,3);
#endif
            } else {
#ifdef MONO
                rect(px,76,28,1,0); rect(px,103,28,1,0);
                rect(px,76,1,28,0); rect(px+27,76,1,28,0);
#else
                rect(px,76,28,28,1);
#endif
            }
            for(i=0;i<v;i++)
#ifdef MONO
                rect(px+4+pip_x[v][i]*9,80+pip_y[v][i]*9,5,5,
                     hit?1:0);
#else
                rect(px+4+pip_x[v][i]*9,80+pip_y[v][i]*9,5,5,
                     hit?C_TXT:C_ACC);
#endif
        }
    }
#endif
}
static void draw_dice(void){int i;for(i=0;i<3;i++)draw_die(i,die_no[i]);}
static void draw_hud(void){
    char buf[24]; char num[8];
    scopy(buf,"BANCA ");
    num_to_str(num,bank_no); scat(buf,num);
    scat(buf,"/");
    num_to_str(num,goal_no); scat(buf,num);
    panel_line(0,buf,C_TXT);
    if (game_state==4){
        scopy(buf,msg_buf);
    } else {
        scopy(buf,"NUM ");
        num_to_str(num,target_no); scat(buf,num);
        scat(buf," APOSTA ");
        num_to_str(num,bet_no); scat(buf,num);
    }
    panel_line(1,buf,C_ACC);
#ifdef SG6
    text_at(35,msg_buf,C_TXT);
    scopy(buf,"ROL ");
    num_to_str(num,rolls_no); scat(buf,num);
    scat(buf," AC");
    num_to_str(num,hits_no); scat(buf,num);
    text_at(39,buf,C_ACC);
    text_at(43,"O/P A/Z M ROLA",C_TXT);
#else
    panel_line(8,msg_buf,C_TXT);
    scopy(buf,"ROL ");
    num_to_str(num,rolls_no); scat(buf,num);
    scat(buf," AC");
    num_to_str(num,hits_no); scat(buf,num);
    scat(buf," TRI");
    num_to_str(num,triples); scat(buf,num);
    panel_line(9,buf,C_ACC);
    panel_line(10,"O/P A/Z M ROLA",C_TXT);
    panel_line(11,"D DESISTE",C_ACC);
#endif
    sync_score();
}
static void draw_table(void){
    clear_screen(); draw_targets(); draw_dice(); draw_hud();
}
static void draw_title_status(void){
    char buf[24]; char num[8];
    scopy(buf,"A BANCA ");
    num_to_str(num,bank_opt); scat(buf,num);
    panel_line(4,buf,C_TXT);
    scopy(buf,"Z META ");
    num_to_str(num,goal_opt); scat(buf,num);
    panel_line(5,buf,C_ACC);
    panel_line(6, sound_opt?"2 SOM":"2 MUDO",C_TXT);
    sync_score();
}
static void draw_title(void){
    clear_screen();
    panel_line(0,"DICE GAME",C_ACC);
    panel_line(1,"APOSTE NUMERO",C_TXT);
    panel_line(2,"TRES DADOS",C_ACC);
    draw_title_status();
    panel_line(7,"FOGO JOYSTICK 1",C_TXT);
    panel_line(8,"H AJUDA M JOGA",C_TXT);
    panel_line(9,"PREPARADO POR",C_ACC);
    panel_line(10,"MARCELO COELHO",C_TXT);
    panel_line(11,"SILVA",C_ACC);
    sync_score();
}
static void draw_help(void){
    static const char *const ls[6]={
        "ESCOLHA 1 A 6","APOSTE 1 A 10",
        "TRES DADOS ROLAM","CADA ACERTO PAGA",
        "PAGA A APOSTA","SEM ACERTO PERDE"};
    int i;
    clear_screen();
    panel_line(0,"AJUDA",C_ACC);
    for(i=0;i<6;i++)
        panel_line(2+i,ls[i],(i&1)?C_ACC:C_TXT);
    panel_line(9,"NAO MISTURE",C_TXT);
    panel_line(10,"E JOYSTICK",C_ACC);
    panel_line(11,"M VOLTA",C_TXT);
}

static void setup_game(void){
    int i;
    bank_no=bank_opt; goal_no=goal_opt;
    if (goal_no<=bank_no) goal_no=bank_no+30;
    bet_no=1; target_no=1;
    for(i=0;i<3;i++) die_no[i]=0;
    hits_no=0; rolls_no=0; bet_wins=0;
    bet_losses=0; triples=0;
    result_no=0; end_reason=0;
    last_hits=0; last_delta=0; last_target=0;
    peak_no=bank_no; prev_input=-1;
    set_msg("ESCOLHA E ROLE");
    game_state=2;
    draw_table();
}
static void finish_game(int reason){
    end_reason=reason; games++;
    if (reason==1){
        result_no=1; wins_no++;
        set_msg("META ATINGIDA!"); beep(3);
    } else if (reason==3){
        result_no=2; deaths++;
        set_msg("VOCE DESISTIU"); beep(4);
    } else {
        result_no=2; deaths++;
        set_msg("BANCA ZEROU"); beep(4);
    }
    game_state=4;
    draw_table();
#ifdef SG6
    text_at(43,"M NOVA T TITULO",C_ACC);
#else
    panel_line(11,"M NOVA T TITULO",C_TXT);
#endif
    sync_score();
}
static void do_roll(void){
    int i, hits, delta;
    if (bet_no>bank_no) bet_no=bank_no;
    if (bet_no<1) bet_no=1;
    hits=0;
    for(i=0;i<3;i++){
        die_no[i]=rng_next(6)+1;
        if (die_no[i]==target_no) hits++;
    }
    rolls_no++;
    last_hits=hits; last_target=target_no;
    hits_no+=hits;
    /* original: desconta a aposta e cada
     * acerto paga a aposta; liquido =
     * (acertos-1)*aposta */
    delta=(hits-1)*bet_no;
    bank_no+=delta;
    last_delta=delta;
    if (hits==3){
        triples++; bet_wins++;
        set_msg("TRIPLO!"); beep(3);
    } else if (hits==2){
        bet_wins++;
        set_msg("DOIS ACERTOS"); beep(0);
    } else if (hits==1){
        set_msg("UM ACERTO EMPATA"); beep(2);
    } else {
        bet_losses++;
        set_msg("NENHUM ACERTO"); beep(1);
    }
    if (bank_no>peak_no) peak_no=bank_no;
    if (bet_no>bank_no && bank_no>0) bet_no=bank_no;
    draw_dice(); draw_hud();
    if (bank_no>=goal_no) finish_game(1);
    else if (bank_no<=0){ bank_no=0; finish_game(2); }
}
static void move_target(int dir){
    int old; old=target_no;
    target_no+=dir;
    if (target_no<1) target_no=6;
    if (target_no>6) target_no=1;
    draw_target(old-1); draw_target(target_no-1);
    beep(2); draw_hud();
}
static void change_bet(int dir){
    bet_no+=dir;
    if (bet_no<1) bet_no=1;
    if (bet_no>10) bet_no=10;
    if (bet_no>bank_no) bet_no=bank_no;
    beep(2); draw_hud();
}
static void play_frame(int input){
    int edge;
    if (prev_input<0){ prev_input=input; return; }
    edge=input & ~prev_input;
    prev_input=input;
    if (game_state!=2) return;
    if (!control_joystick_mode){
        if (ev_char=='D'){ finish_game(3); return; }
        if (ev_char>='1' && ev_char<='6'){
            int old; old=target_no;
            target_no=ev_char-'0';
            draw_target(old-1);
            draw_target(target_no-1);
            beep(2); draw_hud(); return;
        }
    }
    if (edge & MOVE_LEFT) move_target(-1);
    else if (edge & MOVE_RIGHT) move_target(1);
    else if (edge & MOVE_UP) change_bet(1);
    else if (edge & MOVE_DOWN) change_bet(-1);
    else if (edge & MOVE_FIRE) do_roll();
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
    games=0; wins_no=0; deaths=0; score=0;
    bank_opt=30; goal_opt=60; sound_opt=1;
    bank_no=30; goal_no=60; bet_no=1; target_no=1;
    for(i=0;i<3;i++) die_no[i]=0;
    hits_no=0; rolls_no=0; bet_wins=0;
    bet_losses=0; triples=0;
    result_no=0; end_reason=0; last_hits=0;
    last_delta=0; last_target=0; peak_no=30;
    prev_input=0; prev_state=2;
    scopy(msg_buf,"DICE GAME");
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
                if (bank_opt==30) bank_opt=60;
                else if (bank_opt==60) bank_opt=100;
                else bank_opt=30;
                draw_title_status();
            } else if (ev_char == 'Z') {
                if (goal_opt==60) goal_opt=100;
                else if (goal_opt==100) goal_opt=200;
                else goal_opt=60;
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
