/*
 * DOCKING THE SPACESHIP ZX81 -> MC-1000
 * Troca declarada: Four Square
 * (jogo de bola de rua) nao tem
 * edicao ZX81/TS1000 confirmada
 * nas buscas (NVG/WOS, Sinclair
 * Library, Timex/Sinclair
 * Computers, zx81stuff) - so a
 * brincadeira tradicional.
 * Substituto: Docking the Spaceship,
 * da ICL, na fita Super Programs 7
 * do ZX81 (1982, com Racetrack,
 * Chase, NIM, Tower of Hanoi e
 * Golf; registro no National Museum
 * of American History e na imprensa
 * da epoca): manobrar a nave com
 * momento ao redor da estacao e
 * entrar na baia de acoplagem.
 * Slug docking-the-spaceship livre
 * no catalogo, no repo e na
 * sequencia 135 (conferido antes
 * de fixar e antes de escrever).
 * Recriacao original das regras
 * publicas, sem ROM/codigo/arte
 * copiados; combustivel, tempo,
 * vidas, detritos e 3 acoplagens
 * sao adaptacoes declaradas.
 * Titulo: A nivel, Z combustivel,
 * 2 som, H ajuda, M/ENTER teclado,
 * fogo joystick 1 (Q = baixo do
 * joystick; nao misture teclado
 * e joystick).
 * Jogo: O/P/A/Z empurram com
 * momento, D desiste, : pausa;
 * joystick direcoes empurram.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 135, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto
 * sobre branco), SG6 -DSG6 $60
 * (A/S global, tudo em blocos).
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
#define C_ACC     0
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
/* CG6: mar azul, texto amarelo,
 * destaque verde, ameaca vermelha */
#define C_BG      2
#define C_TXT     1
#define C_ACC     0
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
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
    ld      (hl), 0xAA  /* mar azul CG6 */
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



/* -------- o jogo: docking -------- */
/* Manobre a nave com momento ao
 * redor da estacao e entre devagar
 * na baia de acoplagem (abertura
 * a esquerda da estacao). O/P/A/Z
 * ou joystick empurram; sem empurrao
 * a nave segue derivando. Combustivel
 * gasto no empurrao, tempo por rodada,
 * 3 vidas, 3 acoplagens vencem.
 * Detritos derivam do nivel 2.
 * D desiste, : pausa. */
int game_state;
unsigned int score;
int games;
int level_opt, time_opt, sound_opt;
int player_x, player_y, lives, time_left, frame_no;
int round_no, quota, stars_no, dashes_no;
int hits_no, wins_no, deaths, result_no, end_reason;
int phase_no, prev_state, invuln, cooldown, last_points;
int rounds_done, star_x, star_y, star_on;
int enemy_x[5], enemy_y[5], enemy_dx[5], enemy_dy[5];
int active_enemies, active_stars;
int cursor_x, cursor_y, dist_no[5], dist_count;
int secret_no[5], guess_no[5];
int exact_no, near_no, tries_left, shapes_no;
int ship_vx, ship_vy, fuel_no, debris_no, bay_y;
static int prev_input;
static unsigned int rng_state;
static char msg_buf[32];
static int phase_timer, move_timer, enemy_timer;
static int hud_sec, ship_fx, ship_fy, drawn_x, drawn_y;
static int thrust_timer, damp_timer;
static void set_msg(const char *s){ scopy(msg_buf,s); }
static int rng_next(int mod){
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static int iabs(int v){ return v < 0 ? -v : v; }
static void beep(int kind){ if (sound_opt) sfx(kind); }
static void sync_score(void){
    active_enemies = debris_no;
    active_stars = stars_no;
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
static const unsigned char star_xy[24][2]={
 {2,9},{9,12},{15,9},{22,14},{30,10},{38,13},
 {44,9},{6,18},{13,30},{20,38},{28,34},{36,40},
 {43,36},{3,40},{11,42},{25,20},{33,27},{41,22},
 {17,24},{47,41},{55,10},{60,40},{8,34},{39,31}
};
static void draw_stars_rect(int x,int y,int w,int h){
    int i;
    for(i=0;i<24;i++){
        int sx=star_xy[i][0], sy=star_xy[i][1];
        if (sx>=x && sx<x+w && sy>=y && sy<y+h)
            px_rect(sx,sy,1,1,C_TXT);
    }
}
static void draw_stars(void){ draw_stars_rect(0,8,64,36); }
/* estacao: blocos solidos x48..63,
 * baia aberta y bay_y..bay_y+5,
 * fundo solido x60..63 na baia */
static void draw_station(void){
    int i;
    px_rect(48,bay_y-6,16,6,C_WALL);
    px_rect(48,bay_y+6,16,6,C_WALL);
    px_rect(60,bay_y,4,6,C_WALL);
    px_rect(50,bay_y-4,12,2,C_ACC);
    px_rect(50,bay_y+8,12,2,C_ACC);
    px_rect(52,bay_y-6,2,6,C_TXT);
    px_rect(52,bay_y+6,2,6,C_TXT);
    for(i=0;i<3;i++){
        px_rect(56+i*3,bay_y-3,1,1,C_TXT);
        px_rect(56+i*3,bay_y+9,1,1,C_TXT);
    }
    /* luzes da baia */
    px_rect(48,bay_y,1,1,C_TRAP);
    px_rect(48,bay_y+5,1,1,C_TRAP);
    px_rect(59,bay_y+2,1,2,C_ACC);
    /* antena e painel solar */
    px_rect(55,bay_y-9,1,3,C_TXT);
    px_rect(54,bay_y-10,3,1,C_TRAP);
    px_rect(50,bay_y+12,10,1,C_TXT);
    px_rect(51,bay_y+13,8,2,C_TXT);
}
static void draw_ship_at(int x,int y){
    px_rect(x+1,y,1,1,C_SUIT);
    px_rect(x+3,y,1,1,C_SUIT);
    px_rect(x,y+1,6,1,C_SUIT);
    px_rect(x+1,y+2,1,1,C_SUIT);
    px_rect(x+3,y+2,1,1,C_SUIT);
    px_rect(x+4,y+1,1,1,C_TRAP);
    px_rect(x,y+1,1,1,C_ACC);
}
static void erase_ship_at(int x,int y){
    px_rect(x,y,6,3,C_BG);
    draw_stars_rect(x,y,6,3);
    if (x+6>47) draw_station();
}
static void draw_debris_at(int i){
    px_rect(enemy_x[i],enemy_y[i],2,2,C_GHOST);
    px_rect(enemy_x[i],enemy_y[i],1,1,C_TRAP);
}
static void erase_debris_at(int x,int y){
    px_rect(x,y,2,2,C_BG);
    draw_stars_rect(x,y,2,2);
}
static void text_left_row(int row,const char *s,unsigned char c){
#ifdef SG6
    rect_el(0,row*4,slen(s)*4,3,C_BG);
    mini_text(0,row*4,s,c);
#else
    rect(0,row*16,slen(s)*8,16,C_BG);
    draw_text_xy(0,row*16+2,s,c);
#endif
}
static void draw_hud(void){
    char buf[32]; char num[8];
    scopy(buf,"PTS ");
    num_to_str(num,(int)score); scat(buf,num);
    scat(buf," V");
    num_to_str(num,lives); scat(buf,num);
    scat(buf," R");
    num_to_str(num,round_no); scat(buf,num);
    panel_line(0,buf,C_TXT);
    scopy(buf,"FUEL ");
    num_to_str(num,fuel_no); scat(buf,num);
    scat(buf," T");
    num_to_str(num,time_left); scat(buf,num);
    panel_line(1,buf,C_ACC);
    if (game_state==2)
        panel_line(11,msg_buf,C_TXT);
    sync_score();
}
static void draw_board(void){
    int i;
    clear_screen();
    draw_stars();
    draw_station();
    for(i=0;i<debris_no;i++) draw_debris_at(i);
    draw_ship_at(player_x,player_y);
    drawn_x=player_x; drawn_y=player_y;
    draw_hud();
}
static void draw_title_status(void){
    char buf[32]; char num[8];
    scopy(buf,"A NIVEL ");
    num_to_str(num,level_opt); scat(buf,num);
    scat(buf,sound_opt?" 2 SOM":" 2 MUDO");
    panel_line(2,buf,C_TXT);
    scopy(buf,"Z FUEL ");
    num_to_str(num,time_opt); scat(buf,num);
    panel_line(3,buf,C_ACC);
    sync_score();
}
static void draw_title(void){
    clear_screen();
    bay_y=23;
    draw_stars();
    draw_station();
    panel_line(0,"DOCKING",C_ACC);
    panel_line(1,"THE SPACESHIP",C_TXT);
    draw_title_status();
    text_left_row(4,"M JOGA",C_TXT);
    text_left_row(5,"H AJUDA",C_ACC);
    text_left_row(6,"FOGO JOY 1",C_TXT);
    text_left_row(7,"O/P A/Z",C_ACC);
    draw_ship_at(30,24);
    panel_line(9,"PREPARADO POR",C_ACC);
    panel_line(10,"MARCELO COELHO",C_TXT);
    panel_line(11,"SILVA",C_ACC);
    sync_score();
}
static void draw_help(void){
    static const char *const ls[7]={
        "ENTRE NA BAIA","DEVAGAR E NO MEIO",
        "O/P A/Z EMPURRAM","SEM EMPURRAO DERIVA",
        "FUEL GASTA NO JATO","RAPIDO BATE E PERDE",
        "3 ACOPLAGENS VENCE"
        };
    int i;
    clear_screen();
    panel_line(0,"AJUDA",C_ACC);
    for(i=0;i<7;i++)
        panel_line(2+i,ls[i],(i&1)?C_ACC:C_TXT);
    panel_line(9,"NAO MISTURE",C_TXT);
    panel_line(10,"TECLADO E JOY",C_ACC);
    panel_line(11,"M VOLTA",C_TXT);
}
static void finish_game(int reason){
    end_reason=reason;
    games++;
    if (reason==3){
        result_no=2; deaths++;
        set_msg("DESISTIU"); beep(4);
    } else if (reason==4){
        result_no=1; wins_no++;
        set_msg("ACOPLOU 3X!"); beep(3);
    } else {
        result_no=2; deaths++;
        set_msg("SEM NAVES"); beep(1);
    }
    game_state=4;
    draw_board();
    panel_line(11,"M NOVA T TITULO",C_TXT);
    sync_score();
}
static void setup_round(void){
    int i;
    bay_y=21+((round_no-1)%3)*2;
    if (bay_y>25) bay_y=25;
    player_x=3; player_y=bay_y+1;
    ship_fx=player_x*8; ship_fy=player_y*8;
    ship_vx=0; ship_vy=0;
    fuel_no=time_opt;
    time_left=90;
    frame_no=0; hud_sec=-1;
    thrust_timer=0; damp_timer=0;
    invuln=30; cooldown=0;
    debris_no=level_opt-1+round_no-1;
    if (debris_no>4) debris_no=4;
    if (debris_no<0) debris_no=0;
    for(i=0;i<5;i++){
        enemy_x[i]=18+i*6;
        enemy_y[i]=10+((i*7+round_no*3)%28);
        if (enemy_y[i]>bay_y-3 && enemy_y[i]<bay_y+7)
            enemy_y[i]=bay_y-6;
        enemy_dx[i]=0;
        enemy_dy[i]=(i&1)?1:-1;
        dist_no[i]=0; secret_no[i]=0; guess_no[i]=0;
    }
    cursor_x=player_x; cursor_y=player_y;
    star_x=48; star_y=bay_y; star_on=1;
    exact_no=0; near_no=0;
    tries_left=lives;
    shapes_no=debris_no;
    set_msg("ACOPLE DEVAGAR");
    draw_board();
}
static void setup_game(void){
    score=0; lives=3; round_no=1;
    quota=3; stars_no=0; dashes_no=0;
    hits_no=0; last_points=0;
    result_no=0; end_reason=0;
    rounds_done=0; dist_count=3;
    phase_no=0; phase_timer=0;
    move_timer=0; enemy_timer=0;
    prev_input=-1;
    game_state=2;
    setup_round();
    beep(2);
}
static int ship_hits_station(int x,int y){
    /* nave 5x3 contra blocos solidos */
    if (x+5>=48 && x<64){
        if (y+2>=bay_y-6 && y<bay_y) return 1;
        if (y+2>=bay_y+6 && y<bay_y+12) return 1;
        if (x+5>=60 && y+2>=bay_y && y<bay_y+6) return 1;
    }
    return 0;
}
static void crash_ship(int why){
    deaths++;
    lives--;
    tries_left=lives;
    beep(4);
    if (lives<=0){
        finish_game(why);
        return;
    }
    set_msg(why==1?"BATEU!":"SEM FUEL");
    setup_round();
    set_msg(why==1?"BATEU! DE NOVO":"SEM FUEL");
    draw_hud();
}
static void dock_ship(void){
    rounds_done++;
    hits_no=rounds_done;
    stars_no=rounds_done;
    last_points=500+fuel_no*5+time_left*2;
    score+=(unsigned int)last_points;
    beep(3);
    if (rounds_done>=3){
        finish_game(4);
        return;
    }
    round_no++;
    setup_round();
    set_msg("ACOPLOU!");
    draw_hud();
}
static void play_frame(int input){
    int i,nx,ny,thrusting;
    if (prev_input<0){ prev_input=input; return; }
    prev_input=input;
    if (game_state!=2) return;
    frame_no++;
    if (!control_joystick_mode && ev_char=='D'){
        finish_game(3); return;
    }
    /* empurrao: acelera a cada 6 quadros */
    thrusting=0;
    if (input & (MOVE_LEFT|MOVE_RIGHT|MOVE_UP|MOVE_DOWN))
        thrusting=1;
    if (thrusting && fuel_no>0){
        thrust_timer++;
        if (thrust_timer>=6){
            thrust_timer=0;
            fuel_no--;
            if (input & MOVE_LEFT) ship_vx--;
            if (input & MOVE_RIGHT) ship_vx++;
            if (input & MOVE_UP) ship_vy--;
            if (input & MOVE_DOWN) ship_vy++;
            if (ship_vx>4) ship_vx=4;
            if (ship_vx<-4) ship_vx=-4;
            if (ship_vy>3) ship_vy=3;
            if (ship_vy<-3) ship_vy=-3;
            beep(2);
            draw_hud();
        }
    } else {
        thrust_timer=0;
    }
    /* atrito leve: momento decai devagar */
    damp_timer++;
    if (damp_timer>=90){
        damp_timer=0;
        if (ship_vx>0) ship_vx--;
        else if (ship_vx<0) ship_vx++;
        if (ship_vy>0) ship_vy--;
        else if (ship_vy<0) ship_vy++;
    }
    ship_fx+=ship_vx;
    ship_fy+=ship_vy;
    nx=ship_fx/8; ny=ship_fy/8;
    if (ship_fx<0){ ship_fx=0; ship_vx=0; nx=0; }
    if (ship_fy<8*8){ ship_fy=8*8; ship_vy=0; ny=8; }
    if (ship_fy>41*8){ ship_fy=41*8; ship_vy=0; ny=41; }
    if (nx!=player_x || ny!=player_y){
        if (ship_hits_station(nx,ny)){
            crash_ship(1);
            return;
        }
        erase_ship_at(drawn_x,drawn_y);
        player_x=nx; player_y=ny;
        cursor_x=nx; cursor_y=ny;
        draw_ship_at(player_x,player_y);
        drawn_x=player_x; drawn_y=player_y;
        /* entrou fundo na baia? */
        if (player_x>=52 && player_y>=bay_y
            && player_y+2<bay_y+6){
            if (iabs(ship_vx)<=3 && iabs(ship_vy)<=2){
                dock_ship();
                return;
            }
        }
        if (player_x>=44 && exact_no==0){
            exact_no=1;
            set_msg("QUASE LA");
            draw_hud();
        }
    }
    /* detritos derivam na vertical */
    enemy_timer++;
    if (enemy_timer>=12){
        enemy_timer=0;
        for(i=0;i<debris_no;i++){
            int oy=enemy_y[i];
            enemy_y[i]+=enemy_dy[i];
            if (enemy_y[i]<9 || enemy_y[i]>40){
                enemy_dy[i]=-enemy_dy[i];
                enemy_y[i]=oy;
            }
            if (enemy_y[i]!=oy){
                erase_debris_at(enemy_x[i],oy);
                draw_debris_at(i);
                if (drawn_x<enemy_x[i]+2
                    && enemy_x[i]<drawn_x+6
                    && drawn_y<enemy_y[i]+2
                    && enemy_y[i]<drawn_y+3)
                    draw_ship_at(drawn_x,drawn_y);
            }
        }
    }
    if (invuln>0) invuln--;
    else {
        for(i=0;i<debris_no;i++){
            if (player_x<enemy_x[i]+2
                && enemy_x[i]<player_x+6
                && player_y<enemy_y[i]+2
                && enemy_y[i]<player_y+3){
                crash_ship(1);
                return;
            }
        }
    }
    /* relogio da rodada */
    if (frame_no%30==0){
        time_left--;
        draw_hud();
        if (time_left<=0){
            crash_ship(2);
            return;
        }
        if (fuel_no<=0 && ship_vx==0 && ship_vy==0
            && player_x<44){
            crash_ship(2);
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
    int i;
    games=0; wins_no=0; deaths=0; score=0;
    level_opt=1; time_opt=110; sound_opt=1;
    player_x=32; player_y=24; lives=3; time_left=0;
    frame_no=0; round_no=0; quota=3; stars_no=0;
    dashes_no=0; hits_no=0; last_points=0;
    rounds_done=0; star_x=0; star_y=0; star_on=0;
    result_no=0; end_reason=0; invuln=0; cooldown=0;
    cursor_x=0; cursor_y=0; dist_count=0;
    for(i=0;i<5;i++){
        enemy_x[i]=-1; enemy_y[i]=-1;
        enemy_dx[i]=0; enemy_dy[i]=0; dist_no[i]=0;
    }
    prev_input=0; prev_state=2;
    scopy(msg_buf,"ACOPLE DEVAGAR");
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
                if (time_opt==110) time_opt=140;
                else if (time_opt==140) time_opt=80;
                else time_opt=110;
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
                draw_board();
            } else if (ev_char == 'T'
                       && !control_joystick_mode) {
                draw_title();
                game_state = 0;
            } else if (control_joystick_mode
                       && (input & (MOVE_LEFT | MOVE_RIGHT))
                          == (MOVE_LEFT | MOVE_RIGHT)
                       && (prev_input
                           & (MOVE_LEFT | MOVE_RIGHT))
                          != (MOVE_LEFT | MOVE_RIGHT)) {
                game_state = prev_state;
                draw_board();
            }
            prev_input = input;
        } else if (ev_char == ':'
                   && !control_joystick_mode
                   && game_state == 2) {
            prev_state = game_state;
            game_state = 6;
#ifdef SG6
            text_at(39, "PAUSA", C_ACC);
            text_at(43, ": VOLTA T TITULO", C_TXT);
#else
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, ": VOLTA T TITULO", C_TXT);
#endif
            prev_input = input;
        } else if (control_joystick_mode
                   && game_state == 2
                   && (input & (MOVE_LEFT | MOVE_RIGHT))
                      == (MOVE_LEFT | MOVE_RIGHT)
                   && (prev_input
                       & (MOVE_LEFT | MOVE_RIGHT))
                      != (MOVE_LEFT | MOVE_RIGHT)) {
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
