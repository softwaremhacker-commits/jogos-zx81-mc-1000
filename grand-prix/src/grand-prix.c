/*
 * GRAND PRIX ZX81 MC-1000 - conversao p/ CCE MC-1000
 * Grand Prix (Personal Software Services, ZX81/TS1000 16K)
 * confirmado em catalogos publicos: "Drive a race car
 * around a twisting road course. Speed, gearbox and
 * braking are under your control but the patches of oil
 * and other hazards are not." Recriacao original em C
 * (z88dk +mc1000) a partir dessa descricao; nenhuma ROM
 * baixada, nenhum codigo/arte/som original copiado.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 28, conjunto ZX 81 - MC 1000. Modo de jogo,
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

/* cores CG6/SG6 CSS=0: 0=verde 1=amarelo 2=azul 3=vermelho (SG6 4=preto); MONO 0=preto 1=branco */
#if defined(SG6)
#define C_BG 4
#define C_TXT 1
#define C_GRASS 0
#define C_ROAD 2
#define C_LINE 1
#define C_CAR 3
#define C_OPP 1
#define C_OIL 4
#define C_SKY 2
#elif defined(MONO)
#define C_BG 1
#define C_TXT 0
#define C_GRASS 1
#define C_ROAD 0
#define C_LINE 1
#define C_CAR 1
#define C_OPP 1
#define C_OIL 1
#define C_SKY 1
#define BG_BYTE 0xFF
#else
#define C_BG 2
#define C_TXT 1
#define C_GRASS 0
#define C_ROAD 2
#define C_LINE 1
#define C_CAR 3
#define C_OPP 1
#define C_OIL 0
#define C_SKY 2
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
 * Circuito sinuoso em perspectiva: acelere, freie, troque
 * de marcha (5 marchas, teto de velocidade por marcha),
 * desvie de manchas de oleo (rodam o carro), cones de
 * perigo e carros rivais. 3 voltas, largando em 18o;
 * ultrapassar melhora a posicao, bater piora. Sair da
 * pista freia; sair demais roda. */
int game_state, lap, speed_kmh, gear, pos_x, dist_m;
int position, score, hi_score, crashes, spins, oil_hits;
int overtaken, race_frames, frame_no, paused, spin_timer;
int opp_z, opp_x, opp_speed, oil_z, oil_x, haz_z, haz_x;
int curve_now, offroad, finished_pos;
static int state_timer, hud_timer, prev_fire, spin_dir;
static unsigned int rng_state;
static int prev_l[12], prev_r[12], prev_rum[12];
static int prev_ox, prev_oy, prev_ow, prev_oh;
static int prev_ix, prev_iy, prev_iw, prev_ih;
static int prev_hx, prev_hy, prev_hw, prev_hh;
static const signed char curve_tab[12] =
    {0,1,2,1,0,-1,-2,-2,-1,0,1,0};
static const int gear_max[6] = {0,45,75,110,145,185};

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
static void draw_car(int x, int y, int w, unsigned char c,
                     unsigned char c2)
{
    int h = w / 2;
    if (h < 3) h = 3;
    rect(x, y + h / 2, w, h / 2 + 1, c);          /* corpo */
    rect(x + w / 4, y, w / 2, h / 2 + 1, c2);     /* cabine */
    rect(x, y + h - 2, w / 5 + 1, 2, C_TXT);      /* rodas */
    rect(x + w - w / 5 - 1, y + h - 2, w / 5 + 1, 2, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
#ifndef SG6
    rect(0, 0, 128, 52, C_SKY);
    rect(0, 52, 128, 140, C_GRASS);
    rect(34, 52, 60, 96, C_ROAD);
    rect(62, 56, 4, 10, C_LINE);
    rect(62, 76, 4, 12, C_LINE);
    rect(62, 100, 4, 14, C_LINE);
    draw_car(48, 118, 32, C_CAR, C_TXT);
#endif
    draw_line(0, "GRAND PRIX", C_TXT);
    draw_line(2, "ZX81 MC-1000", C_TXT);
    draw_line(8, "M OU ESPACO", C_TXT);
    draw_line(9, "FOGO JOYSTICK", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
    if (hi_score > 0) {
        char buf[20], num[8];
        scopy(buf, "RECORDE ");
        num_to_str(num, hi_score);
        scat(buf, num);
        draw_line(11, buf, C_TXT);
    }
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "GRAND PRIX", C_TXT);
    draw_line(1, "3 VOLTAS SINUOSA", C_TXT);
    draw_line(2, "LARGADA 18", C_TXT);
    draw_line(3, "5 8 O P DIRECAO", C_TXT);
    draw_line(4, "7 I ACELERA", C_TXT);
    draw_line(5, "6 Q FREIA", C_TXT);
    draw_line(6, "FOGO SOBE MARCHA", C_TXT);
    draw_line(7, "OLEO RODA CARRO", C_TXT);
}
static int road_center(int band)
{
    int bottom = 64 - pos_x / 2;
    int top = 64 - pos_x / 6 + curve_now * 16;
    return top + (bottom - top) * band / 11;
}
static void draw_road(int force)
{
    int i;
    for (i = 0; i < 12; i++) {
        int y = 58 + i * 8;
        int half = 6 + i * 3;
        int c = road_center(i);
        int l = c - half, r = c + half;
        int rum = ((dist_m >> 4) + i) & 1;
        if (l < 0) l = 0;
        if (r > 128) r = 128;
        if (force || l != prev_l[i] || r != prev_r[i]
            || rum != prev_rum[i]) {
            if (!force && prev_l[i] >= 0) {
                if (l > prev_l[i])
                    rect(prev_l[i], y, l - prev_l[i], 8, C_GRASS);
                if (r < prev_r[i])
                    rect(r, y, prev_r[i] - r, 8, C_GRASS);
            } else {
                rect(0, y, l, 8, C_GRASS);
                rect(r, y, 128 - r, 8, C_GRASS);
            }
            rect(l, y, r - l, 8, C_ROAD);
            rect(l, y, 2, 8, rum ? C_LINE : C_CAR);
            rect(r - 2, y, 2, 8, rum ? C_CAR : C_LINE);
            if (rum)
                rect(c - 1, y, 2, 8, C_LINE);
            prev_l[i] = l; prev_r[i] = r; prev_rum[i] = rum;
        }
    }
}
static void project(int z, int wx, int *sx, int *sy, int *sw)
{
    int t = 100 - z;                    /* 0 longe, 100 perto */
    if (t < 0) t = 0;
    if (t > 100) t = 100;
    *sy = 58 + t * 82 / 100;
    *sw = 4 + t / 4;
    *sx = 64 + (wx - pos_x) * (4 + t / 3) / 40
          + curve_now * (100 - t) / 6;
}
static void erase_prev(int *px, int *py, int *pw, int *ph)
{
    if (*pw > 0)
        rect(*px, *py, *pw, *ph, C_ROAD);
    *pw = 0;
}
static void draw_objects(void)
{
    int x, y, w;
    erase_prev(&prev_ox, &prev_oy, &prev_ow, &prev_oh);
    erase_prev(&prev_ix, &prev_iy, &prev_iw, &prev_ih);
    erase_prev(&prev_hx, &prev_hy, &prev_hw, &prev_hh);
    if (oil_z >= 0) {
        project(oil_z, oil_x, &x, &y, &w);
        rect(x - w / 2, y, w, 3, C_OIL);
        prev_ix = x - w / 2; prev_iy = y; prev_iw = w; prev_ih = 3;
    }
    if (haz_z >= 0) {
        project(haz_z, haz_x, &x, &y, &w);
        rect(x - 2, y - w / 2, 4, w / 2, C_CAR);
        rect(x - 2, y - w / 4, 4, 2, C_LINE);
        prev_hx = x - 2; prev_hy = y - w / 2;
        prev_hw = 4; prev_hh = w / 2;
    }
    if (opp_z >= 0) {
        project(opp_z, opp_x, &x, &y, &w);
        draw_car(x - w / 2, y - w / 2, w, C_OPP, C_CAR);
        prev_ox = x - w / 2; prev_oy = y - w / 2;
        prev_ow = w; prev_oh = w / 2 + 1;
    }
    /* carro do jogador, fixo no centro-baixo */
    {
        int wig = spin_timer > 0 ? ((frame_no & 2) ? 4 : -4) : 0;
        draw_car(48 + wig, 130, 32,
                 spin_timer > 0 && (frame_no & 4) ? C_LINE : C_CAR,
                 C_TXT);
    }
}
static void draw_hud(void)
{
    char buf[24], num[8];
    rect(0, 154, 128, 38, C_BG);
#ifdef SG6
    scopy(buf, "V"); num_to_str(num, speed_kmh); scat(buf, num);
    scat(buf, " M"); num_to_str(num, gear); scat(buf, num);
    scat(buf, " P"); num_to_str(num, position); scat(buf, num);
    text_at(4, 148, buf, C_TXT);
    scopy(buf, "VOLTA "); num_to_str(num, lap > 3 ? 3 : lap);
    scat(buf, num); scat(buf, " "); num_to_str(num, score);
    scat(buf, num);
    text_at(4, 168, buf, C_TXT);
    return;
#endif
    scopy(buf, "VEL "); num_to_str(num, speed_kmh); scat(buf, num);
    scat(buf, " MARCHA "); num_to_str(num, gear); scat(buf, num);
    text_at(4, 158, buf, C_TXT);
    scopy(buf, "VOLTA "); num_to_str(num, lap > 3 ? 3 : lap);
    scat(buf, num); scat(buf, "/3 POS ");
    num_to_str(num, position); scat(buf, num);
    text_at(4, 168, buf, C_TXT);
    scopy(buf, "PONTOS "); num_to_str(num, score); scat(buf, num);
    scat(buf, " T "); num_to_str(num, race_frames / 30); scat(buf, num);
    text_at(4, 178, buf, C_TXT);
    if (offroad)
        text_at(84, 158, "FORA!", C_CAR);
    if (spin_timer > 0)
        text_at(84, 168, "RODOU!", C_CAR);
}
static void draw_scene(void)
{
    int i;
    clear_screen();
#ifndef SG6
    rect(0, 0, 128, 58, C_SKY);
#endif
    draw_line(0, "GRAND PRIX", C_TXT);
    for (i = 0; i < 12; i++) { prev_l[i] = -1; prev_r[i] = -1; }
    prev_ow = prev_iw = prev_hw = 0;
    draw_road(1);
    draw_objects();
    draw_hud();
}
static void spawn_opp(void)
{
    opp_z = 100;
    opp_x = (rnd(3) - 1) * 20;
    opp_speed = 65 + rnd(45) + lap * 5;
}
static void spawn_oil(void)
{
    oil_z = 100;
    oil_x = (rnd(5) - 2) * 12;
}
static void spawn_haz(void)
{
    haz_z = 100;
    haz_x = (rnd(5) - 2) * 14;
}
static void setup_game(void)
{
    lap = 1; speed_kmh = 0; gear = 1; pos_x = 0; dist_m = 0;
    position = 18; score = 0; crashes = 0; spins = 0;
    oil_hits = 0; overtaken = 0; race_frames = 0;
    spin_timer = 0; offroad = 0; paused = 0; prev_fire = 0;
    curve_now = 0; finished_pos = 0;
    spawn_opp(); oil_z = -1; haz_z = -1;
    game_state = 4;
    state_timer = 90;
    draw_scene();
    draw_line(4, "PREPARE", C_TXT);
}
static void finish_race(void)
{
    finished_pos = position;
    score += (19 - position) * 200;
    if (score > hi_score) hi_score = score;
    *MC_SCOREA = (unsigned char)(score & 0xFF);
    *MC_SCOREB = (unsigned char)((score >> 8) & 0xFF);
    ay_tone(1, 0, 0);
    game_state = 3;
    clear_screen();
    draw_line(1, "FIM DE CORRIDA", C_TXT);
    {
        char buf[24], num[8];
        scopy(buf, "POSICAO "); num_to_str(num, position);
        scat(buf, num); draw_line(3, buf, C_TXT);
        scopy(buf, "PONTOS "); num_to_str(num, score);
        scat(buf, num); draw_line(4, buf, C_TXT);
        scopy(buf, "BATIDAS "); num_to_str(num, crashes);
        scat(buf, num); draw_line(5, buf, C_TXT);
        scopy(buf, "TEMPO "); num_to_str(num, race_frames / 30);
        scat(buf, num); scat(buf, "S");
        draw_line(6, buf, C_TXT);
    }
    draw_line(7, "M TITULO", C_TXT);
    sfx_fanfare();
}
static void crash(int kind)   /* 0 rival/cone, 1 saiu demais */
{
    crashes++;
    if (position < 18) position++;
    speed_kmh = speed_kmh / 4;
    if (kind == 1) pos_x = pos_x > 0 ? 30 : -30;
    spin_timer = 45;
    spin_dir = pos_x >= 0 ? -1 : 1;
    spins++;
    sfx_doom();
}
static void step_game(int input)
{
    int fire_edge;
    frame_no++;
    race_frames++;
    curve_now = curve_tab[(dist_m / 75) % 12];
    fire_edge = (input & MOVE_FIRE) && !prev_fire;
    prev_fire = (input & MOVE_FIRE) != 0;
    if (fire_edge) {
        if (input & MOVE_DOWN) {
            if (gear > 1) { gear--; sfx_ok(); }
        } else if (gear < 5) { gear++; sfx_ok(); }
    }
    if (ev_char == 'G' && gear > 1) { gear--; sfx_ok(); }
    if (spin_timer > 0) {
        spin_timer--;
        pos_x += spin_dir * 2;
        if (speed_kmh > 0) speed_kmh -= 2;
        if (speed_kmh < 0) speed_kmh = 0;
    } else {
        int steer = 1 + speed_kmh / 45;
        if (input & MOVE_LEFT) pos_x -= steer;
        if (input & MOVE_RIGHT) pos_x += steer;
        if (speed_kmh > 40)
            pos_x -= curve_now * (speed_kmh / 60);
        if (input & MOVE_UP) {
            if (speed_kmh < gear_max[gear])
                speed_kmh += (frame_no & 1) ? 2 : 1;
        } else if ((frame_no & 3) == 0 && speed_kmh > 0) {
            speed_kmh--;
        }
        if (input & MOVE_DOWN) {
            speed_kmh -= 3;
            if (speed_kmh < 0) speed_kmh = 0;
        }
    }
    if (speed_kmh > gear_max[gear] && (frame_no & 1))
        speed_kmh--;
    if (speed_kmh < 15 && gear > 1 && !(input & MOVE_UP))
        gear = 1;
    offroad = pos_x > 34 || pos_x < -34;
    if (offroad) {
        if (speed_kmh > 30) speed_kmh -= 2;
        if (pos_x > 58 || pos_x < -58)
            crash(1);
    }
    dist_m += speed_kmh >> 6;
    if (dist_m >= 900) {
        dist_m -= 900;
        lap++;
        score += 500;
        if (lap > 3) { finish_race(); return; }
        sfx_enc();
    }
    /* rival */
    if (opp_z >= 0) {
        opp_z -= (speed_kmh - opp_speed) / 8;
        if (opp_z > 105) opp_z = 105;
        if (opp_z < 10 && opp_z > -6) {
            int d = pos_x - opp_x;
            if (d < 0) d = -d;
            if (d < 13 && speed_kmh > 20) {
                crash(0);
                spawn_opp();
            }
        }
        if (opp_z <= -6) {
            overtaken++;
            if (position > 1) position--;
            score += 100;
            sfx_enc();
            spawn_opp();
        }
    }
    /* oleo */
    if (oil_z >= 0) {
        oil_z -= speed_kmh / 10 + 1;
        if (oil_z < 8 && oil_z > -4) {
            int d = pos_x - oil_x;
            if (d < 0) d = -d;
            if (d < 12 && speed_kmh > 25 && spin_timer == 0) {
                oil_hits++;
                spins++;
                spin_timer = 60;
                spin_dir = rnd(2) ? 1 : -1;
                speed_kmh = speed_kmh / 2;
                sfx_bad();
                oil_z = -1;
            }
        }
        if (oil_z <= -4) oil_z = -1;
    } else if (speed_kmh > 30 && rnd(220) == 0) {
        spawn_oil();
    }
    /* cone de perigo */
    if (haz_z >= 0) {
        haz_z -= speed_kmh / 10 + 1;
        if (haz_z < 8 && haz_z > -4) {
            int d = pos_x - haz_x;
            if (d < 0) d = -d;
            if (d < 9 && speed_kmh > 20) {
                crash(0);
                haz_z = -1;
            }
        }
        if (haz_z <= -4) { score += 10; haz_z = -1; }
    } else if (speed_kmh > 30 && rnd(260) == 0) {
        spawn_haz();
    }
    draw_road(0);
    draw_objects();
    if (++hud_timer >= 10) { hud_timer = 0; draw_hud(); }
    if ((frame_no & 3) == 0)
        ay_tone(1, 320 - speed_kmh, speed_kmh > 0 ? 5 : 0);
    *MC_SCOREA = (unsigned char)(score & 0xFF);
    *MC_SCOREB = (unsigned char)((score >> 8) & 0xFF);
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
    game_state = 0; lap = 1; speed_kmh = 0; gear = 1;
    pos_x = 0; dist_m = 0; position = 18; score = 0;
    hi_score = 0; crashes = 0; spins = 0; oil_hits = 0;
    overtaken = 0; race_frames = 0; frame_no = 0;
    paused = 0; spin_timer = 0; opp_z = -1; opp_x = 0;
    opp_speed = 80; oil_z = -1; oil_x = 0; haz_z = -1;
    haz_x = 0; curve_now = 0; offroad = 0; finished_pos = 0;
    state_timer = 0; hud_timer = 0; prev_fire = 0; spin_dir = 1;
    rng_state = 0xACE1U;
    control_joystick_mode = 0;
    for (i = 0; i < 12; i++) { prev_l[i] = -1; prev_r[i] = -1; prev_rum[i] = -1; }
    prev_ow = prev_iw = prev_hw = 0;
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
                game_state = 2; draw_scene(); sfx_ok();
            } else if (state_timer == 60 || state_timer == 30) {
                draw_scene();
                draw_line(4, state_timer == 60 ? "2" : "1", C_TXT);
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0; ay_tone(1, 0, 0); draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) { draw_line(5, "PAUSA", C_TXT); ay_tone(1,0,0); }
                else draw_scene();
            } else if (!paused) {
                step_game(input);
            }
        }
        frame_wait();
    }
    return 0;
}
