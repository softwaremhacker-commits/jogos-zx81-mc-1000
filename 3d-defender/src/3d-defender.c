/*
 * 3D DEFENDER MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do classico do
 * Sinclair ZX81 3D Defender (Malcolm Evans / J.K. Greye):
 * defesa em primeira pessoa, OVNIs aproximando-se em
 * perspectiva rumo a cidades e a base, mira e tiro do
 * jogador, ondas crescentes. Nenhuma ROM foi baixada e
 * nenhum codigo, grafico ou som original foi copiado;
 * desenhos, regras de pontuacao e sons sao originais,
 * feitos para o hardware do MC-1000.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao da sequencia 01 do conjunto ZX 81 - MC 1000
 * (Galaxians/3D Monster Maze): modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, origem 0x0100, entrada 0x0200,
 * pagina de variaveis reinicializada, placar espelhado,
 * IRQ da ROM nao encadeada, tick proprio de 368 Hz),
 * desenho incremental, matriz do teclado direta pelo
 * AY-3-8910 com reg7 reescrito a cada varredura.
 * Duas versoes do mesmo fonte (-DVIDEO_RG6=1/0), mesmas
 * coordenadas logicas 128x192: FIEL monocromatica em RG6
 * (256x192, branco sobre preto, porta 0x80 = 0x9E, CSS=1;
 * cada pixel logico vira 2 px RG6), como no ZX81, e
 * PARALELA colorida em CG6 (128x192, 4 cores CSS=0
 * verde/amarelo/azul/vermelho, porta 0x80 = 0x98): ceu
 * azul, chao verde, cidades amarelas, OVNIs verdes e
 * amarelos de luzes vermelhas. Quem comeca escolhe o modo:
 * fogo = joystick 1; M/espaco = teclado (O/P/Q/A mira,
 * M/espaco atira).
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#ifndef VIDEO_RG6
#define VIDEO_RG6 0
#endif
#if VIDEO_RG6
#define VIDEO_PORT 0x9E         /* RG6, CSS=1 branco/preto */
#define BG_BYTE    0x00
#else
#define VIDEO_PORT 0x98         /* CG6, CSS=0 verde/amarelo/azul/vermelho */
#define BG_BYTE    0xAA
#endif

#define COL_GREEN   0
#define COL_YELLOW  1
#define COL_BLUE    2
#define COL_RED     3

#define HUD_H       14


/* plot/rect em assembly nas duas versoes. No RG6 cada pixel
 * logico ocupa 2 bits iguais (branco=3, preto=0), o mesmo
 * formato do CG6: o wrapper mapeia COL_BLUE->0 e o resto->3. */
static void plot_raw(int x, int y, unsigned char c);
static void rect_raw(int x, int y, int w, int h, unsigned char c);

/* plot/rect/rect_fast em assembly, reaproveitados do Freeway v2 */
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor
    and 3
    ld (plot_c),a
    ld l,(ix+6)         ; y
    ld h,(ix+7)
    ld (plot_y),hl
    ld l,(ix+8)         ; x
    ld h,(ix+9)
    ld (plot_x),hl
    pop ix
plot_core:
    ld hl,(plot_x)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 128
    ret nc
    ld hl,(plot_y)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 192
    ret nc
    ; p = $8000 + y*32 + x/4
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(plot_x)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ; shift = 6 - (x&3)*2 ; mascara = 3<<shift ; padrao = cor<<shift
    ld a,(plot_x)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,3
    ld c,a
    ld a,(plot_c)
    inc b
plot_shift:
    dec b
    jr z,plot_done
    sla c
    sla a
    jr plot_shift
plot_done:
    ld b,a              ; padrao
    ld a,c
    cpl
    and (hl)
    or b
    ld (hl),a
    ret
plot_x: dw 0
plot_y: dw 0
plot_c: db 0

rect_set_pat:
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
    ret

; span_small: retangulo pequeno com y/h ja validos; recorta so x.
; Entrada: span_x (dw, com sinal), span_y/w/h (db), rect_pat.
span_small:
    ld hl,(span_x)
    bit 7,h
    jr z,span_xok
    ld a,(span_w)
    ld e,a
    ld d,0
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld a,l
    ld (span_w),a
    ld hl,0
    ld (span_x),hl
span_xok:
    ld a,(span_x)
    cp 128
    ret nc
    ld b,a
    ld a,(span_w)
    or a
    ret z
    add a,b
    cp 129
    jr c,span_wok
    ld a,128
    sub b
    ld (span_w),a
span_wok:
    ld a,(span_x)
    ld b,a
    ld a,(span_w)
    add a,b
    dec a
    ld (span_x2),a
    ld a,b
    srl a
    srl a
    ld (span_bx),a
    ld a,(span_x2)
    srl a
    srl a
    ld c,a
    ld a,(span_bx)
    ld b,a
    ld a,c
    sub b
    ld (span_n),a
    ld a,(span_x)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m1tab
    add hl,de
    ld a,(hl)
    ld (rect_m1v),a
    ld a,(span_x2)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m2tab
    add hl,de
    ld a,(hl)
    ld (rect_m2v),a
    ld a,(rect_m1v)
    ld b,a
    cpl
    ld (rect_nm1),a
    ld a,(rect_pat)
    and b
    ld (rect_pat1),a
    ld a,(rect_m2v)
    ld b,a
    cpl
    ld (rect_nm2),a
    ld a,(rect_pat)
    and b
    ld (rect_pat2),a
    ld a,(rect_m1v)
    ld b,a
    ld a,(rect_m2v)
    and b
    ld b,a
    cpl
    ld (rect_nm),a
    ld a,(rect_pat)
    and b
    ld (rect_patm),a
    ld a,(span_y)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(span_bx)
    ld e,a
    ld d,0
    add hl,de
    ld a,(span_h)
    ld (span_rows),a
span_row:
    push hl
    ld a,(span_n)
    or a
    jr z,span_single
    ld a,(rect_nm1)
    and (hl)
    ld b,a
    ld a,(rect_pat1)
    or b
    ld (hl),a
    inc hl
    ld a,(span_n)
    dec a
    jr z,span_last
    ld b,a
    ld a,(rect_pat)
span_mid:
    ld (hl),a
    inc hl
    djnz span_mid
span_last:
    ld a,(rect_nm2)
    and (hl)
    ld b,a
    ld a,(rect_pat2)
    or b
    ld (hl),a
    jr span_next
span_single:
    ld a,(rect_nm)
    and (hl)
    ld b,a
    ld a,(rect_patm)
    or b
    ld (hl),a
span_next:
    pop hl
    ld de,32
    add hl,de
    ld a,(span_rows)
    dec a
    ld (span_rows),a
    jr nz,span_row
    ret
rect_pat: db 0
rect_pat1: db 0
rect_pat2: db 0
rect_patm: db 0
rect_m1v: db 0
rect_m2v: db 0
rect_nm1: db 0
rect_nm2: db 0
rect_nm: db 0
span_m1tab: db $FF,$3F,$0F,$03
span_m2tab: db $C0,$F0,$FC,$FF
span_x: dw 0
span_y: db 0
span_w: db 0
span_h: db 0
span_bx: db 0
span_x2: db 0
span_n: db 0
span_rows: db 0

_rect_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    call rect_set_pat
    ld a,(ix+6)
    ld (span_h),a
    ld a,(ix+8)
    ld (span_w),a
    ld a,(ix+10)
    ld (span_y),a
    ld l,(ix+12)
    ld h,(ix+13)
    ld (span_x),hl
    pop ix
    jp span_small
#endasm


static void plot(int x, int y, unsigned char c)
{
#if VIDEO_RG6
    plot_raw(x, y, c == COL_BLUE ? 0 : 3);
#else
    plot_raw(x, y, c);
#endif
}

static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
#if VIDEO_RG6
    rect_raw(x, y, w, h, c == COL_BLUE ? 0 : 3);
#else
    rect_raw(x, y, w, h, c);
#endif
}

#define AY_MIXER 0x5C
/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08 */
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

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    {
        static const unsigned char keys[4][3] = {
            {0x7F, 0x02, MOVE_LEFT},   /* O */
            {0xFE, 0x04, MOVE_RIGHT},  /* P */
            {0xDF, 0x02, MOVE_FIRE},   /* M */
            {0xEF, 0x08, MOVE_FIRE}    /* espaco */
        };
        int i;
        input_fire_key = 0;
        for (i = 0; i < 4; i++)
            if (scan_line(keys[i][0]) & keys[i][1]) {
                input |= keys[i][2];
                if (keys[i][2] == MOVE_FIRE)
                    input_fire_key = 1;
            }
    }
    if (input_fire_key) input |= MOVE_FIRE;
    return input;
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
        if (++guard > 20000U) {
            next_frame = ticks;
            break;
        }
    }
}


/* ---------------- fonte 3x5 original ---------------- */
struct glyph { char ch; unsigned char rows[5]; };
static const struct glyph font[] = {
    {' ', {0,0,0,0,0}},
    {'0', {7,5,5,5,7}}, {'1', {2,6,2,2,7}}, {'2', {7,1,7,4,7}},
    {'3', {7,1,3,1,7}}, {'4', {5,5,7,1,1}}, {'5', {7,4,7,1,7}},
    {'6', {7,4,7,5,7}}, {'7', {7,1,2,2,2}}, {'8', {7,5,7,5,7}},
    {'9', {7,5,7,1,7}},
    {'A', {2,5,7,5,5}}, {'B', {6,5,6,5,6}}, {'X', {5,5,2,5,5}}, {'Z', {7,1,2,4,7}}, {'C', {3,4,4,4,3}},
    {'D', {6,5,5,5,6}}, {'E', {7,4,6,4,7}}, {'F', {7,4,6,4,4}},
    {'G', {3,4,5,5,3}}, {'H', {5,5,7,5,5}}, {'I', {7,2,2,2,7}}, {'J', {3,1,1,5,2}},
    {'K', {5,5,6,5,5}}, {'L', {4,4,4,4,7}},
    {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}}, {'O', {2,5,5,5,2}},
    {'P', {6,5,6,4,4}}, {'Q', {2,5,5,6,3}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'U', {5,5,5,5,7}},
    {'V', {5,5,5,5,2}}, {'W', {5,5,7,7,5}}, 
    {'Y', {5,5,2,2,2}}, 
    {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}},
    {0, {0,0,0,0,0}}
};

static void draw_text(int x, int y, const char *s, unsigned char c,
                      int scale)
{
    int r, col;
    const struct glyph *g;
    for (; *s; s++) {
        g = font;
        while (g->ch && g->ch != *s) g++;
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g->rows[r] & (4 >> col)) {
                    if (scale == 1)
                        plot(x + col, y + r, c);
                    else
                        rect_fast(x + col * scale, y + r * scale,
                                  scale, scale, c);
                }
        x += 4 * scale;
    }
}

static int text_w(const char *s, int scale)
{
    return (int)strlen(s) * 4 * scale - scale;
}

static void draw_text_c(int y, const char *s, unsigned char c, int scale)
{
    draw_text((128 - text_w(s, scale)) / 2, y, s, c, scale);
}

static void draw_num(int x, int y, unsigned int value, int digits,
                     unsigned char c)
{
    char buf[7];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c, 1);
}

/* ---------------- som (AY-3-8910), efeitos originais ----------
 * Canal A: tons. Ruido no canal C: explosoes. Mixer 0x5C: IOA
 * saida (bit6=1), IOB entrada (bit7=0), tom A ligado, tons B/C
 * desligados, ruido so no C. A varredura da matriz reescreve
 * este mesmo valor no reg7. */
static unsigned char sfx_frames;
static unsigned char sfx_kind; /*1 tiro 2 mergulho 3 explosao 4 morte
                        5 vida extra 6 fase 7 capitania*/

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
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

static void sound_off(void)
{
    ay_tone(0, 0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

static const unsigned char sfx_len[8] = {0,7,12,20,44,48,36,16};
static const int sfx_base[8] = {0,180,108,500,574,255,191,284};
static const signed char sfx_step[8] = {0,-22,16,0,-11,4,4,-9};

static void sfx_start(int kind)
{
    /* explosao/morte nao sao cortadas pelo tiro */
    if (sfx_frames > 0 && (sfx_kind == 3 || sfx_kind == 4) &&
        kind == 1)
        return;
    sfx_kind = kind;
    sfx_frames = sfx_len[kind];
}

static void sfx_tick(int dt)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames -= dt;
    if (sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    } else {
        ay_tone(0, sfx_base[sfx_kind] +
                   sfx_step[sfx_kind] * sfx_frames, 11);
        if (sfx_kind == 3 || sfx_kind == 4 || sfx_kind == 7)
            ay_noise(8, sfx_kind == 3 ? 13 : 8);
        else if (sfx_kind == 2)
            ay_noise(10, 6);
    }
}


/* ---------------- estado exposto (smoke le pelo .map) -------- */

#if VIDEO_RG6
#define GROUND_COL COL_BLUE     /* chao preto na fiel */
#define DETAIL_COL COL_BLUE     /* detalhe preto no OVNI branco */
#else
#define GROUND_COL COL_GREEN    /* chao verde na colorida */
#define DETAIL_COL COL_RED
#endif

#define MAX_UFO 6
#define NCITY 4
#define HORIZON 118
#define ZMAX 1600

int game_state;                 /* 0 titulo 1 jogando 2 fim */
int cross_x, cross_y;           /* mira */
unsigned int score;
int lives;                      /* escudo da base */
int wave;                       /* onda */
int cities_alive;
int kills;
int shots_fired;
int ufos_spawned;
int spawn_left;                 /* OVNIs ainda por surgir na onda */
int spawn_timer;
int ufo_x[MAX_UFO], ufo_y[MAX_UFO];   /* centro na tela */
int ufo_z[MAX_UFO];             /* ZMAX longe .. 0 chegou */
int ufo_target[MAX_UFO];        /* 0..3 cidade, 4 base */
unsigned char ufo_state[MAX_UFO];     /* 0 fora 1 aproxima 2 explode */
int city_hp[NCITY];

static const int city_x[NCITY] = {16, 42, 86, 112};
static int ufo_sx[MAX_UFO], ufo_sy[MAX_UFO];  /* nascimento */
static int ufo_timer[MAX_UFO];
static int pu_x[MAX_UFO], pu_y[MAX_UFO], pu_w[MAX_UFO], pu_h[MAX_UFO];
static int pcross_x, pcross_y;
static int cooldown;
static int tracer_t, tracer_x, tracer_y;
static unsigned int hi_score;
static unsigned int rng_state;
static unsigned char frame_no;
static unsigned char banner_frames;
static int next_extra;
static int shake;
static unsigned char dirty_horizon, dirty_ground;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10 > 255 ? 255 : score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 10 > 255 ? 255 : hi_score / 10);
}

static int ufo_w(int i)
{
    /* t/16 (0..100) evita overflow do int de 16 bits */
    return 6 + ((ZMAX - ufo_z[i]) >> 4) * 28 / 100;
}

static void recount_cities(void)
{
    int i, n = 0;
    for (i = 0; i < NCITY; i++)
        if (city_hp[i] > 0)
            n++;
    cities_alive = n;
}

static int target_x(int t)
{
    return t < NCITY ? city_x[t] : 64;
}

/* posicao na tela a partir de z: nasce pequeno perto do
 * horizonte e cresce descendo rumo ao alvo (perspectiva) */
static void ufo_place(int i)
{
    int t = (ZMAX - ufo_z[i]) >> 4;   /* 0..100, sem overflow */
    static const signed char wob[8] = {0,1,2,1,0,-1,-2,-1};
    int amp = ufo_w(i) / 6;
    ufo_x[i] = ufo_sx[i] + (target_x(ufo_target[i]) - ufo_sx[i]) * t / 100
             + wob[((frame_no >> 2) + i * 3) & 7] * amp;
    ufo_y[i] = ufo_sy[i] + (152 - ufo_sy[i]) * t / 100;
}

/* ---------------- cenario ---------------- */
static void draw_horizon(void)
{
    int i, k;
    /* montanhas no horizonte */
    for (i = 0; i < 5; i++) {
        int bx = i * 28 - 6;
        for (k = 0; k < 7; k++)
            rect_fast(bx + k, HORIZON - 2 - k, 16 - k * 2, 1,
                      COL_RED);
    }
    rect_fast(0, HORIZON, 128, 1, COL_YELLOW);
}

static void draw_ground_static(void)
{
    int i, k;
    /* raios de perspectiva pontilhados do ponto de fuga */
    for (i = -4; i <= 4; i++) {
        for (k = 1; k <= 8; k++) {
            int x = 64 + i * k * 2;
            int y = HORIZON + k * k;
            if (y < 190 && x >= 0 && x < 126)
                rect_fast(x, y, 2, 1, COL_YELLOW);
        }
    }
    /* cidades: predios; hp 2 inteiro, 1 avariado, 0 ruina */
    for (i = 0; i < NCITY; i++) {
        int cx = city_x[i];
        if (city_hp[i] <= 0) {
            rect_fast(cx - 9, 180, 18, 4, COL_RED);
            rect_fast(cx - 5, 176, 4, 4, COL_RED);
            rect_fast(cx + 3, 177, 3, 3, COL_RED);
        } else {
            int top = city_hp[i] >= 2 ? 158 : 166;
            rect_fast(cx - 9, top + 6, 6, 184 - top - 6, COL_YELLOW);
            rect_fast(cx - 2, top, 6, 184 - top, COL_YELLOW);
            rect_fast(cx + 5, top + 9, 5, 184 - top - 9, COL_YELLOW);
            /* janelas */
            rect_fast(cx - 7, top + 9, 2, 2, COL_BLUE);
            rect_fast(cx, top + 4, 2, 2, COL_BLUE);
            rect_fast(cx, top + 10, 2, 2, COL_BLUE);
            rect_fast(cx + 6, top + 13, 2, 2, COL_BLUE);
            if (city_hp[i] == 1)
                rect_fast(cx - 2, top, 6, 3, COL_RED);
        }
    }
    /* base e canhao no centro */
    rect_fast(52, 180, 24, 5, COL_YELLOW);
    rect_fast(58, 174, 12, 6, COL_YELLOW);
    rect_fast(62, 166, 4, 9, COL_RED);
    rect_fast(60, 164, 8, 3, COL_RED);
}

static void draw_scene(void)
{
    int i;
    unsigned int s = 13579U;
    memset((void *)(0x8000 + HUD_H * 32), BG_BYTE, (HORIZON - HUD_H) * 32);
#if VIDEO_RG6
    memset((void *)(0x8000 + HORIZON * 32), 0x00, (192 - HORIZON) * 32);
#else
    /* chao verde: padrao 0x00 = quatro pixels da cor 0 */
    memset((void *)(0x8000 + HORIZON * 32), 0x00, (192 - HORIZON) * 32);
#endif
    for (i = 0; i < 40; i++) {
        int x, y;
        s = s * 25173U + 13849U;
        x = (s >> 8) & 127;
        s = s * 25173U + 13849U;
        y = HUD_H + 2 + ((s >> 8) % (HORIZON - HUD_H - 12));
        plot(x, y, (i % 3 == 0) ? COL_YELLOW : COL_GREEN);
    }
    draw_horizon();
    draw_ground_static();
    dirty_horizon = dirty_ground = 0;
}

static int hud_score, hud_wave, hud_lives;
static void draw_hud(int force)
{
    if (force) {
        rect_fast(0, 0, 128, HUD_H, COL_BLUE);
        rect_fast(0, HUD_H - 1, 128, 1, COL_GREEN);
        draw_text(2, 2, "PONTOS", COL_GREEN, 1);
        draw_text(58, 2, "ONDA", COL_GREEN, 1);
        draw_text(92, 2, "BASE", COL_GREEN, 1);
        hud_score = hud_wave = hud_lives = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(28, 2, 24, 5, COL_BLUE);
        draw_num(28, 2, score, 6, COL_YELLOW);
        mirror_score();
    }
    if (wave != hud_wave) {
        hud_wave = wave;
        rect_fast(76, 2, 8, 5, COL_BLUE);
        draw_num(76, 2, (unsigned int)wave, 2, COL_YELLOW);
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(112, 2, 8, 5, COL_BLUE);
        draw_num(112, 2, (unsigned int)(lives < 0 ? 0 : lives), 2,
                 COL_YELLOW);
    }
}

static void add_score(int points)
{
    score += (unsigned int)points;
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {
        next_extra += 5000;
        if (lives < 6) {
            lives++;
            sfx_start(5);               /* escudo extra */
        }
    }
}

/* ---------------- desenho incremental ---------------- */
static void erase_box(int x, int y, int w, int h)
{
    if (y < HORIZON + 1 && y + h > HORIZON - 10)
        dirty_horizon = 1;
    if (y + h > HORIZON)
        dirty_ground = 1;
    /* ceu acima do horizonte, chao abaixo */
    if (y < HORIZON) {
        int hh = y + h > HORIZON ? HORIZON - y : h;
        rect_fast(x, y, w, hh, COL_BLUE);
        y += hh;
        h -= hh;
    }
    if (h > 0)
        rect_fast(x, y, w, h, GROUND_COL);
}

static void draw_line_bg(int x0, int y0, int x1, int y1, int tracer)
{
    int dx = x1 > x0 ? x1 - x0 : x0 - x1;
    int dy = y1 > y0 ? y1 - y0 : y0 - y1;
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy, guard = 0;
    for (;;) {
        unsigned char c;
        if (tracer)
            c = COL_YELLOW;
        else
            c = y0 < HORIZON ? COL_BLUE : GROUND_COL;
        plot(x0, y0, c);
        if (x0 == x1 && y0 == y1)
            break;
        if (++guard > 300)
            break;
        {
            int e2 = err * 2;
            if (e2 > -dy) { err -= dy; x0 += sx; }
            if (e2 < dx)  { err += dx; y0 += sy; }
        }
    }
}

static void draw_ufo(int i)
{
    int w = ufo_w(i);
    int h = w / 3 + 3;
    int x = ufo_x[i] - w / 2;
    int y = ufo_y[i] - h / 2;
    pu_x[i] = x - 2; pu_y[i] = y - 2;
    pu_w[i] = w + 4; pu_h[i] = h + 4;
    if (ufo_state[i] == 2) {            /* explosao */
        int r = 12 - ufo_timer[i];
        if (r < 2) r = 2;
        if (r > w / 2 + 4) r = w / 2 + 4;
        rect_fast(ufo_x[i] - r, ufo_y[i] - 1, r * 2, 3, COL_YELLOW);
        rect_fast(ufo_x[i] - 1, ufo_y[i] - r / 2, 3, r, COL_RED);
        rect_fast(ufo_x[i] - r / 2, ufo_y[i] - r / 2, 3, 3, COL_RED);
        rect_fast(ufo_x[i] + r / 2 - 2, ufo_y[i] + r / 2 - 2, 3, 3,
                  COL_YELLOW);
        return;
    }
    /* cupula, disco e luzes (desenho original) */
    rect_fast(ufo_x[i] - w / 6, y, w / 3 + 1, h / 2, COL_RED);
    rect_fast(x, y + h / 2, w, h / 2, COL_YELLOW);
    rect_fast(x + 2, y + h - 1, w - 4, 1, DETAIL_COL);
    if (w >= 14) {
        int k;
        for (k = 0; k < 3; k++)
            rect_fast(x + 3 + k * (w - 8) / 2, y + h / 2 + 1, 2, 2,
                      DETAIL_COL);
    }
}

static void draw_cross(void)
{
    int x = cross_x, y = cross_y;
    pcross_x = x; pcross_y = y;
    rect_fast(x - 7, y, 5, 1, COL_RED);
    rect_fast(x + 3, y, 5, 1, COL_RED);
    rect_fast(x, y - 7, 1, 5, COL_RED);
    rect_fast(x, y + 3, 1, 5, COL_RED);
    plot(x, y, COL_BLUE);
}

static void erase_movers(void)
{
    int i;
    for (i = 0; i < MAX_UFO; i++)
        if (pu_w[i] > 0) {
            erase_box(pu_x[i], pu_y[i], pu_w[i], pu_h[i]);
            pu_w[i] = 0;
        }
    erase_box(pcross_x - 8, pcross_y - 8, 17, 17);
    if (tracer_t > 0) {
        draw_line_bg(64, 164, tracer_x, tracer_y, 0);
        dirty_horizon = dirty_ground = 1;
    }
}

static void draw_movers(void)
{
    int i;
    /* cenario estatico so redesenha onde algo apagou */
    if (dirty_horizon) {
        draw_horizon();
        dirty_horizon = 0;
    }
    if (dirty_ground) {
        draw_ground_static();
        dirty_ground = 0;
    }
    for (i = 0; i < MAX_UFO; i++)
        if (ufo_state[i] != 0)
            draw_ufo(i);
    if (tracer_t > 0)
        draw_line_bg(64, 164, tracer_x, tracer_y, 1);
    draw_cross();
}

/* ---------------- regras ---------------- */
static void setup_wave(void)
{
    int i;
    for (i = 0; i < MAX_UFO; i++) {
        ufo_state[i] = 0;
        pu_w[i] = 0;
    }
    spawn_left = 6 + wave * 2;
    ufos_spawned = 0;
    spawn_timer = 30;
    cooldown = 0;
    tracer_t = 0;
    banner_frames = 24;
}

static void spawn_ufo(void)
{
    int i, alive_cities[NCITY], na = 0, t;
    for (i = 0; i < MAX_UFO; i++)
        if (ufo_state[i] == 0)
            break;
    if (i >= MAX_UFO)
        return;
    for (t = 0; t < NCITY; t++)
        if (city_hp[t] > 0)
            alive_cities[na++] = t;
    /* 1 em cada 4 mira a base; o resto, uma cidade viva */
    if (na == 0 || (rng() & 3) == 0)
        t = 4;
    else
        t = alive_cities[rng() % na];
    ufo_target[i] = t;
    ufo_sx[i] = 14 + (int)(rng() % 100);
    ufo_sy[i] = 34 + (int)(rng() % 36);
    ufo_z[i] = ZMAX;
    ufo_state[i] = 1;
    ufo_timer[i] = 0;
    ufo_place(i);
    spawn_left--;
    ufos_spawned++;
    sfx_start(2);                       /* aviso de aproximacao */
}

static void ufo_arrives(int i)
{
    int t = ufo_target[i];
    ufo_state[i] = 2;
    ufo_timer[i] = 12;
    ufo_y[i] = 160;
    if (t < NCITY) {
        if (city_hp[t] > 0)
            city_hp[t]--;
        recount_cities();
        shake = 6;
        sfx_start(7);                   /* cidade atingida */
    } else {
        lives--;
        shake = 10;
        sfx_start(4);                   /* base atingida */
    }
}

static void fire(void)
{
    int i, best = -1;
    shots_fired++;
    cooldown = 9;
    tracer_t = 4;
    tracer_x = cross_x;
    tracer_y = cross_y;
    sfx_start(1);
    for (i = 0; i < MAX_UFO; i++) {
        int w, h, dx, dy;
        if (ufo_state[i] != 1)
            continue;
        w = ufo_w(i);
        h = w / 3 + 3;
        dx = cross_x - ufo_x[i];
        if (dx < 0) dx = -dx;
        dy = cross_y - ufo_y[i];
        if (dy < 0) dy = -dy;
        if (dx <= w / 2 + 3 && dy <= h / 2 + 4)
            if (best < 0 || ufo_z[i] < ufo_z[best])
                best = i;               /* o mais perto da tela */
    }
    if (best >= 0) {
        kills++;
        /* longe vale mais: 50..150 */
        add_score(50 + ufo_z[best] / 16);
        ufo_state[best] = 2;
        ufo_timer[best] = 12;
        sfx_start(3);
    }
}

/* devolve 1 se a partida acabou neste passo */
static int update_step(int input)
{
    int i, active = 0;
    int speed = 5 + wave;
    if (speed > 16) speed = 16;

    if (input & MOVE_LEFT)  cross_x -= 2;
    if (input & MOVE_RIGHT) cross_x += 2;
    if (input & MOVE_UP)    cross_y -= 2;
    if (input & MOVE_DOWN)  cross_y += 2;
    if (cross_x < 6) cross_x = 6;
    if (cross_x > 121) cross_x = 121;
    if (cross_y < HUD_H + 4) cross_y = HUD_H + 4;
    if (cross_y > 162) cross_y = 162;

    if (cooldown > 0) cooldown--;
    if ((input & MOVE_FIRE) && cooldown <= 0)
        fire();
    if (tracer_t > 0) tracer_t--;
    if (shake > 0) shake--;

    /* surgimento, com teto de simultaneos por onda */
    if (spawn_left > 0 && --spawn_timer <= 0) {
        int conc = 0, maxc = 2 + wave;
        if (maxc > MAX_UFO) maxc = MAX_UFO;
        for (i = 0; i < MAX_UFO; i++)
            if (ufo_state[i] == 1)
                conc++;
        if (conc < maxc) {
            int interval = 105 - wave * 8;
            if (interval < 42) interval = 42;
            spawn_timer = interval;
            spawn_ufo();
        } else {
            spawn_timer = 20;
        }
    }

    for (i = 0; i < MAX_UFO; i++) {
        if (ufo_state[i] == 1) {
            active++;
            ufo_z[i] -= speed;
            if (ufo_z[i] <= 0) {
                ufo_z[i] = 0;
                ufo_place(i);
                ufo_arrives(i);
            } else {
                ufo_place(i);
            }
        } else if (ufo_state[i] == 2) {
            active++;
            if (--ufo_timer[i] <= 0)
                ufo_state[i] = 0;
        }
    }
    recount_cities();
    if (lives <= 0 || cities_alive <= 0)
        return 1;
    if (spawn_left <= 0 && active == 0) {
        /* onda limpa: bonus pelas cidades de pe */
        add_score(100 * cities_alive);
        wave++;
        sfx_start(6);
        setup_wave();
        draw_scene();
        draw_hud(1);
    }
    return 0;
}

static int play_game(void)
{
    unsigned int last_ticks = ticks;
    int i;
    score = 0;
    lives = 3;
    wave = 1;
    kills = 0;
    shots_fired = 0;
    next_extra = 5000;
    cross_x = 64;
    cross_y = 84;
    pcross_x = cross_x;
    pcross_y = cross_y;
    shake = 0;
    for (i = 0; i < NCITY; i++)
        city_hp[i] = 2;
    recount_cities();
    rng_state = (unsigned int)(ticks * 977U + 54321U);
    setup_wave();
    draw_scene();
    draw_hud(1);

    for (;;) {
        int input, dt, step, over = 0;
        unsigned int now = ticks;
        dt = (int)((now - last_ticks) / 12U);
        if (dt < 1) dt = 1;
        if (dt > 5) {
            dt = 5;
            last_ticks = now;
        } else {
            last_ticks += (unsigned int)dt * 12U;
        }
        frame_no++;
        input = read_input();
        erase_movers();

        if (banner_frames > 0) {
            banner_frames--;
            draw_movers();
            if (banner_frames == 23) {
                draw_text(38, 62, "ONDA", COL_YELLOW, 2);
                draw_num(74, 65, (unsigned int)wave, 2, COL_YELLOW);
                draw_text_c(82, "PROTEJA AS CIDADES", COL_YELLOW, 1);
            }
            if (banner_frames == 0)
                draw_scene();
            sfx_tick(dt);
            frame_wait();
            continue;
        }

        for (step = 0; step < dt && !over; step++)
            over = update_step(input);
        draw_movers();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
        if (over) {
            /* deixa a explosao final aparecer */
            int k;
            for (k = 0; k < 20; k++) {
                int j;
                erase_movers();
                for (j = 0; j < MAX_UFO; j++)
                    if (ufo_state[j] == 2 && --ufo_timer[j] <= 0)
                        ufo_state[j] = 0;
                draw_movers();
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            return 0;
        }
    }
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_title(void)
{
    int i;
    wave = 1;
    score = 0;
    lives = 3;
    cross_x = 64;
    cross_y = 84;
    pcross_x = cross_x;
    pcross_y = cross_y;
    for (i = 0; i < NCITY; i++)
        city_hp[i] = 2;
    recount_cities();
    for (i = 0; i < MAX_UFO; i++) {
        ufo_state[i] = 0;
        pu_w[i] = 0;
    }
    tracer_t = 0;
    draw_scene();
    rect_fast(0, 0, 128, HUD_H, COL_BLUE);
    draw_text_c(24, "3D DEFENDER", COL_RED, 2);
    draw_text_c(22, "3D DEFENDER", COL_YELLOW, 2);
    draw_text_c(38, "MC-1000", COL_GREEN, 2);
    /* vitrine: um OVNI grande e um longe, mira no grande */
    ufo_state[0] = 1;
    ufo_z[0] = 500;
    ufo_x[0] = 44; ufo_y[0] = 76;
    draw_ufo(0);
    ufo_state[1] = 1;
    ufo_z[1] = 1400;
    ufo_x[1] = 96; ufo_y[1] = 58;
    draw_ufo(1);
    ufo_state[0] = ufo_state[1] = 0;
    pu_w[0] = pu_w[1] = 0;
    cross_x = 44; cross_y = 76;
    draw_cross();
    cross_x = 64; cross_y = 84;
    draw_text_c(90, "O P Q A MIRA - M ATIRA", COL_GREEN, 1);
    draw_text_c(100, "PROTEJA AS CIDADES", COL_GREEN, 1);
    rect_fast(0, 120, 128, 22, COL_BLUE);
    draw_text_c(124, "MARCELO COELHO SILVA", COL_YELLOW, 1);
    draw_text_c(132, "OAB-ES 28266", COL_YELLOW, 1);
    if (hi_score > 0) {
        draw_text(30, 142, "RECORDE", COL_GREEN, 1);
        draw_num(62, 142, hi_score, 6, COL_YELLOW);
    }
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 0;
    draw_title();
    for (;;) {
        input = read_input();
        if ((input & MOVE_FIRE) && !(prev & MOVE_FIRE)) {
            control_joystick_mode = input_fire_joy && !input_fire_key;
            return;
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
            rect_fast(8, 148, 112, 7, GROUND_COL);
            if ((frame_no >> 4) & 1)
                draw_text_c(149, "M TECLADO - FOGO JOYSTICK",
                            COL_YELLOW, 1);
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 2;
    erase_movers();
    draw_horizon();
    draw_ground_static();
    rect_fast(14, 44, 100, 92, COL_GREEN);
    rect_fast(16, 46, 96, 88, COL_BLUE);
    draw_text_c(56, "FIM DE JOGO", COL_RED, 2);
    draw_text_c(54, "FIM DE JOGO", COL_YELLOW, 2);
    draw_text(30, 80, "PONTOS", COL_GREEN, 1);
    draw_num(58, 80, score, 6, COL_YELLOW);
    draw_text(30, 90, "ABATES", COL_GREEN, 1);
    draw_num(58, 90, (unsigned int)kills, 3, COL_YELLOW);
    draw_text(30, 100, "ONDA", COL_GREEN, 1);
    draw_num(58, 100, (unsigned int)wave, 2, COL_YELLOW);
    draw_text_c(118, "FOGO VOLTA", COL_GREEN, 1);
    for (;;) {
        input = read_input();
        if ((input & MOVE_FIRE) && !(prev & MOVE_FIRE))
            return;
        prev = input;
        frame_wait();
        frame_no++;
    }
}

/* ---------------- modo de jogo e partida ---------------- */

#define MC_PLAY    ((volatile unsigned char *)0x0104)
#define MC_PLAYMX  ((volatile unsigned char *)0x0105)
#define MC_HEAD    ((volatile unsigned char *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile unsigned char *)0x010B)
#define MC_KEY0    ((volatile unsigned char *)0x011B)
#define MC_JOB     ((volatile unsigned char *)0x0120)
#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)
#define MC_SHAPE0  ((volatile unsigned char *)0x0125)
#define MC_JOBM    ((volatile unsigned char *)0x0130)
#define MC_DSNAM   ((volatile unsigned int *)0x0163)
#define MC_DENAM   ((volatile unsigned int *)0x0165)

static void gaming_mode_init(void)
{
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;             /* musica/shape/etc. desligados */
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
    for (i = 0; i < 4; i++)
        MC_KEY0[i] = 0xFF;
    *MC_JOB = 0xC9;                 /* RET */
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
    *MC_SHAPE0 = 0xFF;
    *MC_JOBM = 0xC9;                /* RET */
    page[0x39] = 0;
    page[0x42] = 0;
    page[0x4B] = 0;
    page[0x5E] = 0;
    *MC_DSNAM = 0x8000;
    *MC_DENAM = 0x8200;
}

int main(void)
{
    hi_score = 0;
    __asm__("\tdi\n");
    gaming_mode_init();
    z80_outp(0x80, VIDEO_PORT);     /* MC6847 CG6 ou RG6 */
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    __asm__("\tei\n");
    for (;;) {
        title_screen();
        game_state = 1;
        play_game();
        if (score > hi_score)
            hi_score = score;
        mirror_score();
        game_over_screen();
    }
    return 0;
}
