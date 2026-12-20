/*
 * RECTANGLES ZX81 -> MC-1000
 * Troca declarada: Stratego nao tem
 * edicao ZX81/TS1000 confirmada; a
 * Sinclair Library lista Stratego so
 * para ZX Spectrum 48K (Accolade, nao
 * lancado) e Stratego 2K (2010).
 * Substituto confirmado: Rectangles,
 * de Michael Orwin, na Cassette Two
 * (10 jogos BASIC para ZX81 16K),
 * Sinclair User nov/1982. A resenha
 * da Cassette Two diz que as regras
 * vinham em folha separada, confusas,
 * e o resenhista nao conseguiu jogar;
 * as regras originais nao sobrevivem
 * nas descricoes publicas. Recriacao
 * declarada: disputa de territorio
 * por retangulos em tela cheia (a
 * resenha confirma tela cheia e um
 * pouco de codigo de maquina).
 * Slug rectangles livre no catalogo,
 * no repo e na sequencia 127.
 * Sem ROM/codigo/arte copiados.
 * Titulo: A nivel, Z rodadas, 2 som,
 * H ajuda, M/ENTER teclado, fogo
 * joystick 1 (Q = baixo; nao misture).
 * Jogo: O/P/A/Z ou direcoes movem o
 * cursor, M/fogo marca um canto e
 * confirma o retangulo, X cancela o
 * canto, D desiste, : pausa.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 127, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * tudo em blocos). BSS<$4000.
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



/* -------- o jogo: rectangles -------- */
#define BW 12
#define BH 8
int game_state;
unsigned int score;
int games;
int level_opt, rounds_opt, sound_opt;
int board_no[BW*BH];
int cursor_x, cursor_y, anchor_x, anchor_y;
int player_score, cpu_score, placed_no, cpu_placed;
int wins_no, deaths, result_no, end_reason;
int last_area, last_cpu_area, phase_no, prev_state;
int sel_w, sel_h, sel_area, sel_ok;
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
    score = (unsigned int)player_score;
    *(volatile unsigned char *)0x0123=(unsigned char)(score&0xFF);
    *(volatile unsigned char *)0x0124=(unsigned char)((score>>8)&0xFF);
}
static int cell_at(int x,int y){ return board_no[y*BW+x]; }
static int in_sel(int x,int y){
    int x0,x1,y0,y1;
    if (anchor_x<0) return 0;
    x0=anchor_x; x1=cursor_x;
    if (x0>x1){ int t=x0; x0=x1; x1=t; }
    y0=anchor_y; y1=cursor_y;
    if (y0>y1){ int t=y0; y0=y1; y1=t; }
    if (x<x0) return 0;
    if (x>x1) return 0;
    if (y<y0) return 0;
    if (y>y1) return 0;
    return 1;
}
static void calc_sel(void){
    int x,y;
    sel_w=0; sel_h=0; sel_area=0; sel_ok=0;
    if (anchor_x<0) return;
    sel_w=cursor_x-anchor_x;
    if (sel_w<0) sel_w=-sel_w;
    sel_w++;
    sel_h=cursor_y-anchor_y;
    if (sel_h<0) sel_h=-sel_h;
    sel_h++;
    sel_area=sel_w*sel_h;
    if (sel_w>5) return;
    if (sel_h>4) return;
    for(y=0;y<BH;y++)
        for(x=0;x<BW;x++)
            if (in_sel(x,y) && cell_at(x,y)!=0)
                return;
    sel_ok=1;
}
static void draw_cell(int x,int y){
    int v, cur, sel;
    v=cell_at(x,y);
    cur=(x==cursor_x && y==cursor_y && game_state==2);
    sel=in_sel(x,y);
#ifdef SG6
    {
        int px,py;
        px=2+x*5; py=9+y*3;
        rect_el(px,py,5,3,C_BG);
        if (v==1) rect_el(px,py,5,3,2);
        else if (v==2) rect_el(px,py,5,3,3);
        else if (sel) rect_el(px,py,5,3,sel_ok?1:3);
        else rect_el(px+2,py+1,1,1,1);
        if (cur){
            rect_el(px,py,5,1,1);
            rect_el(px,py+2,5,1,1);
        }
    }
#else
    {
        int px,py;
        px=4+x*10; py=32+y*11;
        rect(px,py,10,11,C_BG);
#ifdef MONO
        if (v==1) rect(px+1,py+1,8,9,0);
        else if (v==2){
            rect(px+1,py+1,8,1,0);
            rect(px+1,py+9,8,1,0);
            rect(px+1,py+1,1,9,0);
            rect(px+8,py+1,1,9,0);
            rect(px+4,py+4,2,2,0);
        } else if (sel){
            if (sel_ok) rect(px+1,py+1,8,9,0);
            else {
                rect(px+1,py+1,8,1,0);
                rect(px+1,py+9,8,1,0);
                rect(px+1,py+1,1,9,0);
                rect(px+8,py+1,1,9,0);
            }
        } else rect(px+4,py+5,2,2,0);
        if (cur){
            rect(px,py,10,1,0);
            rect(px,py+10,10,1,0);
            rect(px,py,1,11,0);
            rect(px+9,py,1,11,0);
            /* anel branco interno */
            rect(px+1,py+1,8,1,1);
            rect(px+1,py+9,8,1,1);
        }
#else
        if (v==1) rect(px+1,py+1,8,9,2);
        else if (v==2) rect(px+1,py+1,8,9,3);
        else if (sel) rect(px+1,py+1,8,9,sel_ok?1:3);
        else rect(px+4,py+5,2,2,1);
        if (cur){
            rect(px,py,10,1,1);
            rect(px,py+10,10,1,1);
            rect(px,py,1,11,1);
            rect(px+9,py,1,11,1);
        }
#endif
    }
#endif
}
static void draw_board(void){
    int x,y;
    calc_sel();
    for(y=0;y<BH;y++)
        for(x=0;x<BW;x++) draw_cell(x,y);
}
static void draw_hud(void){
    char buf[24]; char num[8];
    scopy(buf,"VOCE ");
    num_to_str(num,player_score); scat(buf,num);
    scat(buf," CPU ");
    num_to_str(num,cpu_score); scat(buf,num);
    panel_line(0,buf,C_TXT);
    if (game_state==4){
        scopy(buf,msg_buf);
    } else if (anchor_x>=0){
        calc_sel();
        num_to_str(num,sel_w); scopy(buf,num);
        scat(buf,"X");
        num_to_str(num,sel_h); scat(buf,num);
        scat(buf," AREA ");
        num_to_str(num,sel_area); scat(buf,num);
        scat(buf,sel_ok?" OK":" NAO");
    } else {
        scopy(buf,"ROD ");
        num_to_str(num,placed_no+1); scat(buf,num);
        scat(buf,"/");
        num_to_str(num,rounds_opt); scat(buf,num);
        scat(buf," M CANTO");
    }
    panel_line(1,buf,C_ACC);
#ifdef SG6
    text_at(35,msg_buf,C_TXT);
#else
    panel_line(8,msg_buf,C_TXT);
#endif
    sync_score();
}
static void draw_table(void){
    clear_screen(); draw_board(); draw_hud();
#ifdef SG6
    text_at(39,"O/P/A/Z M MARCA",C_ACC);
    text_at(43,"X CANCELA D SAI",C_TXT);
#else
    panel_line(9,"O/P/A/Z M MARCA",C_ACC);
    panel_line(10,"X CANCELA D SAI",C_TXT);
    panel_line(11,"MAX 5X4 LIVRE",C_ACC);
#endif
}
static void draw_title_status(void){
    char buf[24]; char num[8];
    scopy(buf,"A NIVEL ");
    num_to_str(num,level_opt); scat(buf,num);
    panel_line(4,buf,C_TXT);
    scopy(buf,"Z RODADAS ");
    num_to_str(num,rounds_opt); scat(buf,num);
    panel_line(5,buf,C_ACC);
    panel_line(6, sound_opt?"2 SOM":"2 MUDO",C_TXT);
    sync_score();
}
static void draw_title(void){
    clear_screen();
    panel_line(0,"RECTANGLES",C_ACC);
    panel_line(1,"CERQUE A AREA",C_TXT);
    panel_line(2,"MAIOR AREA",C_ACC);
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
        "M MARCA UM CANTO","MOVA E M CONFIRMA",
        "RETANGULO ATE 5X4","SO EM CASAS LIVRES",
        "AREA VIRA PONTOS","CPU JOGA DEPOIS"};
    int i;
    clear_screen();
    panel_line(0,"AJUDA",C_ACC);
    for(i=0;i<6;i++)
        panel_line(2+i,ls[i],(i&1)?C_ACC:C_TXT);
    panel_line(9,"NAO MISTURE",C_TXT);
    panel_line(10,"E JOYSTICK",C_ACC);
    panel_line(11,"M VOLTA",C_TXT);
}
static int rect_free(int x0,int y0,int w,int h){
    int x,y;
    if (x0+w>BW) return 0;
    if (y0+h>BH) return 0;
    for(y=y0;y<y0+h;y++)
        for(x=x0;x<x0+w;x++)
            if (cell_at(x,y)!=0) return 0;
    return 1;
}
static void fill_rect(int x0,int y0,int w,int h,int v){
    int x,y;
    for(y=y0;y<y0+h;y++)
        for(x=x0;x<x0+w;x++)
            board_no[y*BW+x]=v;
}
static int any_free(void){
    int i;
    for(i=0;i<BW*BH;i++)
        if (board_no[i]==0) return 1;
    return 0;
}
static void finish_game(int reason){
    end_reason=reason; games++;
    if (reason==3){
        result_no=2; deaths++;
        set_msg("VOCE DESISTIU"); beep(4);
    } else if (player_score>cpu_score){
        result_no=1; wins_no++;
        set_msg("VOCE VENCEU!"); beep(3);
    } else if (cpu_score>player_score){
        result_no=2; deaths++;
        set_msg("CPU VENCEU"); beep(4);
    } else {
        result_no=3;
        set_msg("EMPATE"); beep(2);
    }
    game_state=4;
    anchor_x=-1; anchor_y=-1;
    draw_table();
#ifdef SG6
    text_at(43,"M NOVA T TITULO",C_ACC);
#else
    panel_line(11,"M NOVA T TITULO",C_TXT);
#endif
    sync_score();
}
static void cpu_move(void){
    int x,y,w,h,area,best,bx,by,bw,bh,count,pick;
    best=0; bx=0; by=0; bw=0; bh=0; count=0;
    last_cpu_area=0;
    if (level_opt==1){
        /* nivel 1: retangulo valido ao acaso,
         * com teto de area 8 */
        int tries;
        for(tries=0;tries<200;tries++){
            w=rng_next(5)+1; h=rng_next(4)+1;
            if (w*h>8) continue;
            x=rng_next(BW); y=rng_next(BH);
            if (rect_free(x,y,w,h)){
                bx=x; by=y; bw=w; bh=h; best=w*h;
                break;
            }
        }
        if (best==0){
            for(y=0;y<BH;y++)
                for(x=0;x<BW;x++)
                    if (cell_at(x,y)==0){
                        bx=x; by=y; bw=1; bh=1; best=1;
                        y=BH; break;
                    }
        }
    } else {
        /* soma prefixada: retangulo livre em O(1) */
        static int ps[13*9];
        int px,py;
        for(py=0;py<=BH;py++)
            for(px=0;px<=BW;px++){
                int v=0;
                if (px>0 && py>0)
                    v=(cell_at(px-1,py-1)!=0)?1:0;
                ps[py*13+px]=v
                    +((px>0)?ps[py*13+px-1]:0)
                    +((py>0)?ps[(py-1)*13+px]:0)
                    -((px>0&&py>0)?ps[(py-1)*13+px-1]:0);
            }
        for(y=0;y<BH;y++)
        for(x=0;x<BW;x++)
        for(h=1;h<=4;h++)
        for(w=1;w<=5;w++){
            if (x+w>BW || y+h>BH) continue;
            if (ps[(y+h)*13+x+w]-ps[y*13+x+w]
                -ps[(y+h)*13+x]+ps[y*13+x]!=0)
                continue;
            area=w*h;
            if (level_opt==2 && area>12) continue;
            if (area>best){
                best=area; count=1;
                bx=x; by=y; bw=w; bh=h;
            } else if (area==best && area>0){
                count++;
                pick=rng_next(count);
                if (pick==0){ bx=x; by=y; bw=w; bh=h; }
            }
        }
    }
    if (best>0){
        fill_rect(bx,by,bw,bh,2);
        cpu_score+=best;
        cpu_placed++;
        last_cpu_area=best;
    }
}
static void setup_game(void){
    int i;
    for(i=0;i<BW*BH;i++) board_no[i]=0;
    cursor_x=0; cursor_y=0;
    anchor_x=-1; anchor_y=-1;
    player_score=0; cpu_score=0;
    placed_no=0; cpu_placed=0;
    result_no=0; end_reason=0;
    last_area=0; last_cpu_area=0;
    sel_w=0; sel_h=0; sel_area=0; sel_ok=0;
    prev_input=-1;
    set_msg("MARQUE UM CANTO");
    game_state=2;
    draw_table();
}
static void confirm_rect(void){
    int x0,y0;
    calc_sel();
    if (!sel_ok){
        set_msg("NAO CABE AI");
        beep(1); draw_hud();
        return;
    }
    x0=anchor_x; if (cursor_x<x0) x0=cursor_x;
    y0=anchor_y; if (cursor_y<y0) y0=cursor_y;
    fill_rect(x0,y0,sel_w,sel_h,1);
    player_score+=sel_area;
    last_area=sel_area;
    placed_no++;
    anchor_x=-1; anchor_y=-1;
    beep(0);
    if (placed_no>=rounds_opt || !any_free()){
        set_msg("FIM DAS RODADAS");
        draw_board();
        finish_game(1);
        return;
    }
    cpu_move();
    if (last_cpu_area>0) set_msg("CPU CERCOU");
    else set_msg("CPU SEM ESPACO");
    draw_board(); draw_hud();
    if (!any_free()) finish_game(2);
}
static void move_cursor(int dx,int dy){
    int ox,oy;
    ox=cursor_x; oy=cursor_y;
    cursor_x+=dx; cursor_y+=dy;
    if (cursor_x<0) cursor_x=0;
    if (cursor_x>=BW) cursor_x=BW-1;
    if (cursor_y<0) cursor_y=0;
    if (cursor_y>=BH) cursor_y=BH-1;
    if (anchor_x>=0){
        draw_board();
    } else {
        draw_cell(ox,oy);
        draw_cell(cursor_x,cursor_y);
    }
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
        if (ev_char=='X'){
            anchor_x=-1; anchor_y=-1;
            set_msg("CANTO CANCELADO");
            draw_board(); draw_hud(); return;
        }
    }
    if (edge & MOVE_LEFT) move_cursor(-1,0);
    else if (edge & MOVE_RIGHT) move_cursor(1,0);
    else if (edge & MOVE_UP) move_cursor(0,-1);
    else if (edge & MOVE_DOWN) move_cursor(0,1);
    else if (edge & MOVE_FIRE){
        if (anchor_x<0){
            if (cell_at(cursor_x,cursor_y)!=0){
                set_msg("CASA OCUPADA");
                beep(1); draw_hud();
            } else {
                anchor_x=cursor_x; anchor_y=cursor_y;
                set_msg("MOVA E CONFIRME");
                beep(2); draw_board(); draw_hud();
            }
        } else confirm_rect();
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
    games=0; wins_no=0; deaths=0; score=0;
    level_opt=2; rounds_opt=10; sound_opt=1;
    for(i=0;i<BW*BH;i++) board_no[i]=0;
    cursor_x=0; cursor_y=0; anchor_x=-1; anchor_y=-1;
    player_score=0; cpu_score=0;
    placed_no=0; cpu_placed=0;
    result_no=0; end_reason=0;
    last_area=0; last_cpu_area=0;
    sel_w=0; sel_h=0; sel_area=0; sel_ok=0;
    prev_input=0; prev_state=2;
    scopy(msg_buf,"RECTANGLES");
    rng_state=24680;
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
                level_opt++;
                if (level_opt>3) level_opt=1;
                draw_title_status();
            } else if (ev_char == 'Z') {
                if (rounds_opt==6) rounds_opt=10;
                else if (rounds_opt==10) rounds_opt=14;
                else rounds_opt=6;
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
#ifdef SG6
            text_at(39, "PAUSA", C_ACC);
            text_at(43, "ESQ+DIR VOLTA", C_TXT);
#else
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, "ESQ+DIR VOLTA", C_TXT);
#endif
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
