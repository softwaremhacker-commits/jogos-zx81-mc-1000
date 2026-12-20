/*
 * ZXAGON MC-1000 - conversao p/ CCE MC-1000
 * SUBSTITUTO DECLARADO: Knot in 3D (New Generation, 1983)
 * NAO teve edicao ZX81 - e jogo de ZX Spectrum 48K
 * (confirmado em descricoes publicas). No lugar, ZXagon
 * (Bob Smith / Bob's Stuff, ZX81 16K, 2014), demake de
 * Super Hexagon confirmado em descricoes publicas:
 * triangulo preso a um poligono central, girar com duas
 * teclas para fugir das paredes que fecham, arame
 * (wireframe), fase infinita unica, forma muda entre
 * hexagono/pentagono/quadrado, teto de 1000 segundos.
 * Recriacao original em C (z88dk +mc1000); nenhuma ROM
 * baixada, nenhum codigo/arte/som original copiado.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 29, conjunto ZX 81 - MC 1000. Modo de jogo,
 * IRQ propria, matriz AY reg7 reescrito, desenho
 * incremental, quem comeca escolhe teclado/joystick.
 * CG6 128x192 ($80=$98), RG6 mono ($80=$9E), SG6 64x48
 * ($80=$60, placar em letras de bloco; EMU1000 nao
 * renderiza SG6). BSS < $4000. Sem soma de booleanos.
 */
#include <stdint.h>
#include <string.h>
#include <arch/z80.h>
#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* CG6/SG6 CSS=0: 0=verde 1=amarelo 2=azul 3=vermelho (SG6 4=preto); MONO 0=preto 1=branco */
#if defined(SG6)
#define C_BG 4
#define C_TXT 1
#define C_WALL 3
#define C_PLAYER 1
#define C_CENTER 0
#elif defined(MONO)
#define C_BG 1
#define C_TXT 0
#define C_WALL 0
#define C_PLAYER 0
#define C_CENTER 0
#define BG_BYTE 0xFF
#else
#define C_BG 2
#define C_TXT 1
#define C_WALL 3
#define C_PLAYER 1
#define C_CENTER 0
#define BG_BYTE 0xAA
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

static void rect(int x, int y, int w, int h, unsigned char c)
{
    if (w <= 0 || h <= 0 || x < 0 || y < 0 || x >= 128 || y >= 192)
        return;
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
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
    /* byte a byte (corrida precisa de quadros na SG6) */
    int j, bx, x2 = ex + ew;
    if (ex < 0) ex = 0;
    if (x2 > 64) x2 = 64;
    if (ey < 0) { eh += ey; ey = 0; }
    if (ey + eh > 48) eh = 48 - ey;
    for (j = ey; j < ey + eh; j++) {
        unsigned char *row = sg_target + sg_row_off[j];
        for (bx = ex >> 1; bx <= (x2 - 1) >> 1; bx++) {
            unsigned char bits = 0;
            unsigned char *p = row + bx;
            if (bx * 2 >= ex) bits |= sg_mask[j][0];
            if (bx * 2 + 1 < x2) bits |= sg_mask[j][1];
            if (c < 4)
                *p = (unsigned char)((*p & 0x3F & ~bits)
                                     | (c << 6) | bits);
            else
                *p = (unsigned char)(*p & ~bits);
        }
    }
}

/* retangulo em coordenadas logicas 128x192 */
static void rect(int x, int y, int w, int h, unsigned char c)
{
    int ew = w >> 1, eh = h >> 2;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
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
    if (value < 0) {
        dst[j++] = '-';
        value = -value;
    }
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
    static const char punct[] = "-!:+?/";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

/* texto em coordenadas nativas: pixels (CG6/RG6, scale 1 ou 2)
 * ou elementos (SG6, glifo 3x5, avanco 4). Linhas de ate 15
 * caracteres cabem nas tres versoes. */
#ifndef SG6
/* pixel direto na VRAM em assembly (o rect por pixel, e
 * depois o plot em C com shifts variaveis, deixavam a
 * folha lenta demais: segundos por redesenho) */
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)         ; x
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a              ; shift = 6-2*(x&3)
    ld a,(ix+4)         ; c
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
    ld b,a              ; mascara invertida
    ld l,(ix+6)         ; y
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
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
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
    int x;
    if (row >= 8) row -= 3;
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 1);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 2);
#endif
}

/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de evento:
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
static int input_fire_key;
int input_down_held;
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;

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

static int read_input(void)
{
    /* reusa rows_now da varredura de poll_input (corrida
     * precisa de quadros; nao varrer de novo) */
    int input = 0;
    unsigned char y1 = rows_now[1];
    if (y1 & 0x02) input |= MOVE_UP;
    input_down_held = 0;
    if (y1 & 0x04) { input |= MOVE_DOWN; input_down_held = 1; }
    if (y1 & 0x08) input |= MOVE_LEFT;
    if (y1 & 0x10) input |= MOVE_RIGHT;
    input_fire_joy = (y1 & 0x20) != 0;
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (rows_now[7] & 0x02) input |= MOVE_LEFT;    /* O */
    if (rows_now[0] & 0x04) input |= MOVE_RIGHT;   /* P */
    if (rows_now[5] & 0x02) { input |= MOVE_FIRE; input_fire_key = 1; }
    if (rows_now[4] & 0x08) { input |= MOVE_FIRE; input_fire_key = 1; }
    if (!control_joystick_mode) {
        if (rows_now[5] & 0x10) input |= MOVE_LEFT;   /* 5 */
        if (rows_now[0] & 0x20) input |= MOVE_RIGHT;  /* 8 */
        if (rows_now[0] & 0x10) input |= MOVE_UP;     /* 7 */
        if (rows_now[5] & 0x20) input |= MOVE_DOWN;   /* 6 */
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

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(0, period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0, 0);
}

/* periodos guardados pela metade (x2 no beep) */
static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* encontro */
    {128,5,96,5,64,5,48,12},            /* vitoria */
    {64,6,96,6,192,14,255,8}            /* morte */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i] * 2, 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 4) {
        ay_noise(12, 8);
        beep(510, 9, 6);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)
/* ---------------- o jogo ----------------
 * Triangulo em orbita ao redor do poligono central.
 * Aneis poligonais fecham de fora para dentro, cada um
 * com um lado aberto (a brecha); gire para estar na
 * brecha quando o anel alcancar a orbita. Um toque
 * encerra a partida. Sobreviva: o placar e o tempo.
 * A forma cicla hexagono -> pentagono -> quadrado, o
 * mundo gira (e inverte o giro), a velocidade sobe e
 * o teto e 1000 segundos. */
#define CX 64
#define CY 80
#define ORBIT_R 19
#define CENTER_R 13
#define WALL_MAX 8
int game_state, score_ds, hi_score, sides, player_angle;
int world_rot, wall_count, deaths, survived_frames;
int speed_level, paused, rings_passed, shape_changes;
int finished, frame_no, last_gap;
int wall_r[WALL_MAX], wall_gap[WALL_MAX];
int wall_sides[WALL_MAX], wall_active[WALL_MAX];
static int state_timer, hud_timer, spawn_timer, shape_timer;
static int rot_dir, prev_angle, prev_rot, prev_sides;
static int prev_wall_r[WALL_MAX], prev_wall_gap[WALL_MAX];
static int prev_wall_sides[WALL_MAX], prev_wall_on[WALL_MAX];
static unsigned int rng_state;
static const signed char sin_tab[64] = {
    0,12,25,37,49,60,71,81,90,98,106,112,117,122,125,126,
    127,126,125,122,117,112,106,98,90,81,71,60,49,37,25,12,
    0,-12,-25,-37,-49,-60,-71,-81,-90,-98,-106,-112,-117,
    -122,-125,-126,-127,-126,-125,-122,-117,-112,-106,-98,
    -90,-81,-71,-60,-49,-37,-25,-12
};
static const unsigned char shape_cycle[3] = {6, 5, 4};

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}
static void text_at(int x, int y, const char *s, unsigned char c)
{
#ifdef SG6
    draw_text_xy(x >> 1, y >> 2, s, c, 1);
#else
    draw_text_xy(x, y, s, c, 1);
#endif
}
/* ponto polar: angulo 0..255, 0 = direita, cresce p/ baixo
 * (sentido horario na tela) */
static void polar(int r, int ang, int *x, int *y)
{
    int a = ((ang & 255) >> 2) & 63;
    int co = sin_tab[(a + 16) & 63];
    int si = sin_tab[a];
#ifdef SG6
    /* elemento SG6: 2 px logicos em x, 4 em y; metade
     * do raio em x p/ o anel sair redondo nos blocos */
    *x = CX + ((co * r) >> 8);
#else
    *x = CX + ((co * r) >> 7);
#endif
    *y = CY + ((si * r) >> 7);
}
static void plot2(int x, int y, unsigned char c)
{
#ifdef SG6
    sg_plot_el(x >> 1, y >> 2, c);
#else
#ifdef MONO
    c = c ? 3 : 0;
#endif
    if (x >= 0 && x < 127 && y >= 0 && y < 191) {
        plot_raw(x, y, c);
        plot_raw(x + 1, y, c);
    }
#endif
}

#ifndef SG6
/* DDA em assembly: globais preenchidos pelo C (uma
 * divisao por segmento); laco so nos pontos desenhados.
 * O Bresenham em C e depois em assembly por pixel
 * derrubavam o ritmo no emulador. */
static int seg_xf, seg_yf, seg_xi, seg_yi, seg_steps;
static unsigned char seg_cc;
static void draw_seg_asm(void);
#asm
_draw_seg_asm:
    ld hl,(_seg_xf)
    ld bc,(_seg_yf)
seg_loop:
    ld (_seg_yf),bc
    push hl
    push bc
    ld a,h
    call seg_plot
    pop bc
    pop hl
    ld de,(_seg_xi)
    add hl,de
    ld de,(_seg_yi)
    ld a,c
    add a,e
    ld c,a
    ld a,b
    adc a,d
    ld b,a
    ld de,(_seg_steps)
    dec de
    ld (_seg_steps),de
    ld a,d
    or e
    jr nz,seg_loop
    ret
; plota (A=x, B=y do BC salvo na pilha nao: usa seg_ycur)
seg_plot:
    cp 128
    ret nc
    ld (seg_xcur),a
    ld a,(_seg_yf+1)
    cp 192
    ret nc
    ld (seg_ycur),a
    ld a,(seg_xcur)
    ld b,a
    and 3
    add a,a
    ld c,a
    ld a,6
    sub c
    ld c,a
    ld a,(_seg_cc)
    and 3
    ld d,a
    ld a,3
    inc c
    dec c
    jr z,seg_noshift
seg_shift:
    sla d
    sla a
    dec c
    jr nz,seg_shift
seg_noshift:
    cpl
    ld c,a
    push de
    ld a,(seg_ycur)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,b
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    pop de
    ld a,(hl)
    and c
    or d
    ld (hl),a
    ret
seg_xcur: db 0
seg_ycur: db 0
#endasm
#endif
static void draw_seg(int x0, int y0, int x1, int y1,
                     unsigned char c)
{
    /* DDA de 2 em 2 px, passos em potencia de dois:
     * sem divisao (a divisao do sccz80 derrubava o ritmo) */
    int dx = x1 - x0, dy = y1 - y0;
    int adx = dx < 0 ? -dx : dx;
    int ady = dy < 0 ? -dy : dy;
    int mx = adx > ady ? adx : ady;
    int k = 2, steps;
    if (mx >= 64) k = 5;
    else if (mx >= 32) k = 4;
    else if (mx >= 16) k = 3;
    steps = 1 << k;
#ifdef SG6
    {
        int xf = x0 << 8, yf = y0 << 8;
        int xi = dx << (8 - k);
        int yi = dy << (8 - k);
        int i;
        for (i = 0; i <= steps; i++) {
            plot2(xf >> 8, yf >> 8, c);
            xf += xi; yf += yi;
        }
    }
#else
#ifdef MONO
    c = c ? 3 : 0;
#endif
    seg_xf = x0 << 8;
    seg_yf = y0 << 8;
    seg_xi = dx << (8 - k);
    seg_yi = dy << (8 - k);
    seg_steps = steps + 1;
    seg_cc = c;
    draw_seg_asm();
#endif
}
/* anel poligonal de raio r; gap<0 desenha todos os lados.
 * Vertice i no angulo rot + i*256/ns; o lado i liga o
 * vertice i ao i+1 e seu meio fica em rot+(2i+1)*128/ns. */
static void draw_ring(int r, int ns, int gap, int rot,
                      unsigned char c)
{
    int i, vx[6], vy[6];
    for (i = 0; i < ns; i++)
        polar(r, rot + i * 256 / ns, &vx[i], &vy[i]);
    for (i = 0; i < ns; i++) {
        int j = i + 1;
        if (j >= ns) j = 0;
        if (i == gap)
            continue;
        draw_seg(vx[i], vy[i], vx[j], vy[j], c);
    }
}
static void draw_player(int ang, unsigned char c)
{
    int x, y, xl, yl, xr, yr;
    polar(ORBIT_R + 5, ang, &x, &y);            /* ponta */
    polar(ORBIT_R - 3, ang - 14, &xl, &yl);
    polar(ORBIT_R - 3, ang + 14, &xr, &yr);
    draw_seg(xl, yl, x, y, c);
    draw_seg(xr, yr, x, y, c);
    draw_seg(xl, yl, xr, yr, c);
}
static void erase_prev_frame(void)
{
    int i;
    for (i = 0; i < WALL_MAX; i++)
        if (prev_wall_on[i])
            draw_ring(prev_wall_r[i], prev_wall_sides[i],
                      prev_wall_gap[i], prev_rot, C_BG);
    draw_ring(CENTER_R, prev_sides, -1, prev_rot, C_BG);
    draw_player(prev_angle, C_BG);
}
static void draw_frame(void)
{
    int i;
    for (i = 0; i < WALL_MAX; i++) {
        prev_wall_on[i] = wall_active[i];
        if (wall_active[i]) {
            draw_ring(wall_r[i], wall_sides[i], wall_gap[i],
                      world_rot, C_WALL);
            prev_wall_r[i] = wall_r[i];
            prev_wall_gap[i] = wall_gap[i];
            prev_wall_sides[i] = wall_sides[i];
        }
    }
    draw_ring(CENTER_R, sides, -1, world_rot, C_CENTER);
    draw_player(player_angle, C_PLAYER);
    prev_angle = player_angle;
    prev_rot = world_rot;
    prev_sides = sides;
}
static void fmt_time(char *buf, int ds)
{
    char num[8];
    num_to_str(num, ds / 10);
    scopy(buf, num);
    scat(buf, ":");
    num[0] = (char)('0' + ds % 10);
    num[1] = 0;
    scat(buf, num);
}
static void draw_hud(void)
{
    char buf[24], t[10];
#ifdef SG6
    rect(0, 140, 128, 52, C_BG);
#else
    rect(0, 158, 128, 34, C_BG);
#endif
    fmt_time(t, score_ds);
    scopy(buf, "TEMPO ");
    scat(buf, t);
#ifdef SG6
    text_at(4, 140, buf, C_TXT);
#else
    text_at(4, 164, buf, C_TXT);
#endif
    scopy(buf, "ANEIS ");
    num_to_str(t, rings_passed);
    scat(buf, t);
    scat(buf, " VEL ");
    num_to_str(t, speed_level);
    scat(buf, t);
#ifdef SG6
    text_at(4, 164, buf, C_TXT);
#else
    text_at(4, 176, buf, C_TXT);
#endif
}
static void draw_title(void)
{
    clear_screen();
    draw_ring(52, 6, 1, 20, C_WALL);
    draw_ring(38, 6, 4, 20, C_WALL);
    draw_ring(CENTER_R, 6, -1, 20, C_CENTER);
    draw_player(210, C_PLAYER);
    draw_line(0, "ZXAGON", C_TXT);
    draw_line(1, "ZX81 MC-1000", C_TXT);
    draw_line(8, "M OU ESPACO", C_TXT);
    draw_line(9, "FOGO JOYSTICK", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
    if (hi_score > 0) {
        char buf[20], t[10];
        fmt_time(t, hi_score);
        scopy(buf, "RECORDE ");
        scat(buf, t);
        draw_line(11, buf, C_TXT);
    }
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "ZXAGON", C_TXT);
    draw_line(1, "GIRE O TRIANGULO", C_TXT);
    draw_line(2, "FUJA DAS PAREDES", C_TXT);
    draw_line(3, "ACHE A BRECHA", C_TXT);
    draw_line(4, "UM TOQUE ACABA", C_TXT);
    draw_line(5, "FORMA MUDA 6 5 4", C_TXT);
    draw_line(6, "5 8 O P GIRA", C_TXT);
    draw_line(7, "SOBREVIVA!", C_TXT);
}
static void spawn_wall(int r)
{
    int i;
    for (i = 0; i < WALL_MAX; i++) {
        if (!wall_active[i]) {
            int g = last_gap + rnd(3) - 1;
            if (g < 0) g += sides;
            if (g >= sides) g -= sides;
            wall_active[i] = 1;
            wall_r[i] = r;
            wall_sides[i] = sides;
            wall_gap[i] = g;
            last_gap = g;
            wall_count++;
            return;
        }
    }
}
static void setup_game(void)
{
    int i;
    score_ds = 0; sides = 6; player_angle = 192;
    world_rot = 0; wall_count = 0; survived_frames = 0;
    speed_level = 1; paused = 0; rings_passed = 0;
    shape_changes = 0; finished = 0; frame_no = 0;
    last_gap = 2; spawn_timer = 40; shape_timer = 150;
    rot_dir = 1; hud_timer = 0;
    for (i = 0; i < WALL_MAX; i++) {
        wall_active[i] = 0;
        prev_wall_on[i] = 0;
    }
    spawn_wall(70);
    spawn_wall(54);
    game_state = 4;
    state_timer = 45;
    clear_screen();
    draw_line(0, "ZXAGON", C_TXT);
    draw_frame();
    draw_hud();
    draw_line(4, "PREPARE", C_TXT);
}
static void end_game(int won)
{
    finished = won;
    deaths += won ? 0 : 1;
    if (score_ds > hi_score) hi_score = score_ds;
    *MC_SCOREA = (unsigned char)(score_ds & 0xFF);
    *MC_SCOREB = (unsigned char)((score_ds >> 8) & 0xFF);
    ay_tone(1, 0, 0);
    game_state = 3;
    clear_screen();
    draw_ring(46, sides, -1, world_rot, C_WALL);
    draw_ring(CENTER_R, sides, -1, world_rot, C_CENTER);
    draw_line(1, won ? "1000 SEGUNDOS!" : "FIM DE JOGO", C_TXT);
    {
        char buf[24], t[10];
        fmt_time(t, score_ds);
        scopy(buf, "TEMPO ");
        scat(buf, t);
        draw_line(3, buf, C_TXT);
        scopy(buf, "ANEIS ");
        num_to_str(t, rings_passed);
        scat(buf, t);
        draw_line(4, buf, C_TXT);
        fmt_time(t, hi_score);
        scopy(buf, "RECORDE ");
        scat(buf, t);
        draw_line(5, buf, C_TXT);
    }
    draw_line(7, "M TITULO", C_TXT);
    if (won) sfx_fanfare(); else sfx_doom();
}
/* lado do anel onde o jogador esta (relativo ao mundo) */
static int player_side(int ns)
{
    int rel = (player_angle - world_rot) & 255;
    /* lado i cobre rel em [i*256/ns, (i+1)*256/ns) */
    int s = (rel * ns) / 256;
    if (s >= ns) s = ns - 1;
    return s;
}
static void step_game(int input)
{
    int i, shrink;
    frame_no++;
    survived_frames++;
    score_ds = survived_frames + survived_frames / 2;
    if (survived_frames >= 6667) {      /* teto 1000 s */
        score_ds = 10000;
        end_game(1);
        return;
    }
    speed_level = 1 + survived_frames / 300;
    if (speed_level > 9) speed_level = 9;
    if (input & MOVE_LEFT) player_angle -= 4;
    if (input & MOVE_RIGHT) player_angle += 4;
    player_angle &= 255;
    if ((frame_no & 3) == 0)
        world_rot = (world_rot + rot_dir) & 255;
    if (--shape_timer <= 0) {
        shape_timer = 150;
        shape_changes++;
        sides = shape_cycle[shape_changes % 3];
        if (last_gap >= sides) last_gap = sides - 1;
        if (shape_changes & 1) rot_dir = -rot_dir;
        sfx_enc();
    }
    if (--spawn_timer <= 0) {
        spawn_timer = 30 - speed_level * 2;
        if (spawn_timer < 14) spawn_timer = 14;
        spawn_wall(74);
    }
    shrink = 1;
    if (speed_level >= 4 && (frame_no & 1)) shrink = 2;
    if (speed_level >= 7) shrink = 2;
    /* desenho a cada 3 quadros de logica (o ZXagon de
     * ZX81 roda a ~10 fps): redesenhar os aneis todo
     * quadro derrubava o ritmo p/ ~3 fps no emulador */
    if (frame_no % 3 == 0)
        erase_prev_frame();
    for (i = 0; i < WALL_MAX; i++) {
        if (!wall_active[i])
            continue;
        wall_r[i] -= shrink;
        if (wall_r[i] <= ORBIT_R + 2) {
            if (player_side(wall_sides[i]) == wall_gap[i]) {
                rings_passed++;
                score_ds += 0;          /* tempo e o placar */
                sfx_ok();
                wall_active[i] = 0;
                wall_count--;
            } else {
                erase_prev_frame();
                draw_frame();
                end_game(0);
                return;
            }
        }
    }
    if (frame_no % 3 == 0)
        draw_frame();
    if (++hud_timer >= 15) { hud_timer = 0; draw_hud(); }
    if ((frame_no & 7) == 0)
        ay_tone(1, 300 - speed_level * 18, 3);
    *MC_SCOREA = (unsigned char)(score_ds & 0xFF);
    *MC_SCOREB = (unsigned char)((score_ds >> 8) & 0xFF);
}
#define MC_PLAY    ((volatile unsigned char *)0x0104)
#define MC_PLAYMX  ((volatile unsigned char *)0x0105)
#define MC_HEAD    ((volatile unsigned char *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile unsigned char *)0x010B)
#define MC_JOB     ((volatile unsigned char *)0x0120)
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
    game_state = 0; score_ds = 0; hi_score = 0; sides = 6;
    player_angle = 192; world_rot = 0; wall_count = 0;
    deaths = 0; survived_frames = 0; speed_level = 1;
    paused = 0; rings_passed = 0; shape_changes = 0;
    finished = 0; frame_no = 0; last_gap = 2;
    state_timer = 0; hud_timer = 0; spawn_timer = 40;
    shape_timer = 150; rot_dir = 1;
    prev_angle = 192; prev_rot = 0; prev_sides = 6;
    rng_state = 0xACE1U;
    control_joystick_mode = 0;
    for (i = 0; i < WALL_MAX; i++) {
        wall_active[i] = 0; wall_r[i] = 0;
        wall_gap[i] = 0; wall_sides[i] = 6;
        prev_wall_on[i] = 0;
    }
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
            if (ev_char == 'H') { game_state = 1; draw_help(); }
            else if (ev_char == 'M' || ev_char == '\\' || ev_char == '[') {
                control_joystick_mode = 0; setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1; setup_game();
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9' || ev_char == '\\') {
                game_state = 0; ay_tone(1, 0, 0); draw_title();
            }
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                game_state = 2;
                clear_screen();
                draw_line(0, "ZXAGON", C_TXT);
                draw_frame();
                draw_hud();
                sfx_ok();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0; ay_tone(1, 0, 0); draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) { draw_line(5, "PAUSA", C_TXT); ay_tone(1,0,0); }
                else {
                    clear_screen();
                    draw_line(0, "ZXAGON", C_TXT);
                    draw_frame();
                    draw_hud();
                }
            } else if (!paused) {
                step_game(input);
            }
        }
        frame_wait();
    }
    return 0;
}
