/*
 * 3D COMBAT ZONE MC-1000 - conversao para o CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir da descricao publica do classico do
 * Sinclair ZX81 3D Combat Zone: batalha de tanque em
 * primeira pessoa, tanques inimigos avancando em
 * perspectiva, mira e tiro do jogador, dano ao casco e
 * ondas crescentes. Nenhuma ROM foi baixada e nenhum
 * codigo, grafico ou som original foi copiado; desenhos,
 * regras de pontuacao e sons sao originais, feitos para
 * o hardware do MC-1000.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 07 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-06 (3D Defender/3D Monster
 * Maze como referencia 3D): modo de jogo do MC-1000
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
 * azul, campo verde, tanques verdes/amarelos de detalhe
 * vermelho. Quem comeca escolhe o modo: fogo = joystick
 * 1; M/espaco = teclado (O/P/Q/A mira, M/espaco atira).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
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
#define GROUND_COL COL_BLUE     /* campo preto na fiel */
#define DETAIL_COL COL_BLUE     /* detalhe preto no tanque branco */
#else
#define GROUND_COL COL_GREEN    /* campo verde na colorida */
#define DETAIL_COL COL_RED
#endif

#define MAX_TANK 4
#define MAX_SHELL 4
#define HORIZON 92
#define ZMAX 1600

int game_state;                 /* 0 titulo 1 jogando 2 fim */
int cross_x, cross_y;           /* mira */
unsigned int score;
int lives;                      /* casco do tanque do jogador */
int wave;                       /* onda */
int kills;
int shots_fired;
int tanks_spawned;
int spawn_left;                 /* tanques ainda por surgir */
int spawn_timer;
int tank_x[MAX_TANK], tank_y[MAX_TANK];   /* centro na tela */
int tank_z[MAX_TANK];           /* ZMAX longe .. 0 chegou */
unsigned char tank_state[MAX_TANK];       /* 0 fora 1 avanca 2 explode */
int shell_x[MAX_SHELL], shell_y[MAX_SHELL];
int shell_z[MAX_SHELL];         /* 600 saiu do cano .. 0 acerta */
unsigned char shell_state[MAX_SHELL];     /* 0 fora 1 voando */
int hits_taken;                 /* impactos sofridos no casco */

static int tank_sx[MAX_TANK];   /* x de nascimento */
static int tank_drift[MAX_TANK];
static int tank_timer[MAX_TANK];      /* explosao */
static int tank_fire[MAX_TANK];       /* contagem p/ atirar */
int shell_sx[MAX_SHELL], shell_sy[MAX_SHELL];
static int pt_x[MAX_TANK], pt_y[MAX_TANK], pt_w[MAX_TANK], pt_h[MAX_TANK];
static int ps_x[MAX_SHELL], ps_y[MAX_SHELL], ps_w[MAX_SHELL];
static int pcross_x, pcross_y;
static int cooldown;
static int tracer_t, tracer_x, tracer_y;
static unsigned int hi_score;
static unsigned int rng_state;
static unsigned char frame_no;
static int banner_frames;
static int next_extra;
static int flash;               /* clarão de impacto no casco */
static int flash_drawn;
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

/* largura do tanque pela distancia: 8 longe .. 44 perto.
 * t/16 (0..100) evita overflow do int de 16 bits. */
static int tank_w(int i)
{
    return 8 + ((ZMAX - tank_z[i]) >> 4) * 36 / 100;
}

static int tank_h(int i)
{
    return tank_w(i) / 2 + 4;
}

/* posicao na tela a partir de z: nasce pequeno no horizonte
 * e cresce descendo rumo ao jogador, derivando de lado */
static void tank_place(int i)
{
    int t = (ZMAX - tank_z[i]) >> 4;   /* 0..100, sem overflow */
    tank_x[i] = tank_sx[i] + tank_drift[i] * t / 100;
    if (tank_x[i] < 24) tank_x[i] = 24;
    if (tank_x[i] > 104) tank_x[i] = 104;
    tank_y[i] = HORIZON + 4 + t * 56 / 100;   /* 96 .. 152 */
}

/* ---------------- cenario ---------------- */
static void draw_horizon(void)
{
    int i, k;
    /* colinas no horizonte */
    for (i = 0; i < 5; i++) {
        int bx = i * 28 - 8;
        for (k = 0; k < 6; k++)
            rect_fast(bx + k, HORIZON - 2 - k, 18 - k * 3, 1,
                      COL_RED);
    }
    rect_fast(0, HORIZON, 128, 1, COL_YELLOW);
}

static void draw_ground_static(void)
{
    int i, k;
    /* faixas e raios escritos direto na VRAM (padrao amarelo
     * 0x55 na CG6, branco 0xFF na RG6): este redesenho roda
     * quase todo quadro e rect_fast em cada ponto pesava */
#if VIDEO_RG6
    unsigned char pat = 0xFF;
#else
    unsigned char pat = 0x55;
#endif
    memset((void *)(0x8000 + (HORIZON + 6) * 32), pat, 32);
    memset((void *)(0x8000 + (HORIZON + 18) * 32), pat, 32);
    memset((void *)(0x8000 + (HORIZON + 38) * 32), pat, 32);
    /* linhas de perspectiva do ponto de fuga ate as bordas */
    for (i = -4; i <= 4; i++) {
        for (k = 1; k <= 8; k++) {
            int x = 64 + i * k * 2;
            int y = HORIZON + k * k;
            if (y < 172 && x >= 0 && x < 128) {
                unsigned char *p =
                    (unsigned char *)(0x8000 + y * 32 + (x >> 2));
                unsigned char mask =
                    (unsigned char)(3 << (6 - (x & 3) * 2));
                *p = (unsigned char)((*p & ~mask) | (pat & mask));
            }
        }
    }
    /* torre e cano do jogador, embaixo no centro */
    rect_fast(38, 184, 52, 8, COL_YELLOW);
    rect_fast(46, 176, 36, 9, COL_YELLOW);
    rect_fast(52, 176, 4, 4, COL_BLUE);
    rect_fast(72, 176, 4, 4, COL_BLUE);
    rect_fast(61, 158, 6, 20, COL_RED);
    rect_fast(59, 156, 10, 4, COL_RED);
}

static void draw_scene(void)
{
    memset((void *)(0x8000 + HUD_H * 32), BG_BYTE,
           (HORIZON - HUD_H) * 32);
    /* campo: padrao 0x00 = quatro pixels da cor 0 (verde na
     * CG6, preto na RG6) */
    memset((void *)(0x8000 + HORIZON * 32), 0x00,
           (192 - HORIZON) * 32);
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
        draw_text(92, 2, "CASCO", COL_GREEN, 1);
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
        if (lives < 8) {
            lives++;
            sfx_start(5);               /* reparo extra */
        }
    }
}

/* ---------------- desenho incremental ---------------- */
static void erase_box(int x, int y, int w, int h)
{
    if (y < HORIZON + 1 && y + h > HORIZON - 9)
        dirty_horizon = 1;
    if (y + h > HORIZON)
        dirty_ground = 1;
    /* ceu acima do horizonte, campo abaixo */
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

/* tanque inimigo de frente (desenho original): lagartas,
 * casco, torre e cano apontado para o jogador */
static void draw_tank(int i)
{
    int w = tank_w(i);
    int h = tank_h(i);
    int x = tank_x[i] - w / 2;
    int y = tank_y[i] - h / 2;
    int tw = w / 5 + 2;                 /* largura da lagarta */
    pt_x[i] = x - 2; pt_y[i] = y - 2;
    pt_w[i] = w + 4; pt_h[i] = h + 4;
    if (tank_state[i] == 2) {           /* explosao */
        int r = 14 - tank_timer[i];
        if (r < 2) r = 2;
        if (r > w / 2 + 4) r = w / 2 + 4;
        rect_fast(tank_x[i] - r, tank_y[i] - 2, r * 2, 4, COL_YELLOW);
        rect_fast(tank_x[i] - 2, tank_y[i] - r / 2, 4, r, COL_RED);
        rect_fast(tank_x[i] - r / 2, tank_y[i] - r / 2, 4, 4, COL_RED);
        rect_fast(tank_x[i] + r / 2 - 3, tank_y[i] + r / 2 - 3, 4, 4,
                  COL_YELLOW);
        return;
    }
    /* lagartas */
    rect_fast(x, y + h / 3, tw, h - h / 3, DETAIL_COL);
    rect_fast(x + w - tw, y + h / 3, tw, h - h / 3, DETAIL_COL);
    /* casco */
    rect_fast(x + tw - 1, y + h / 2, w - tw * 2 + 2, h / 2, COL_YELLOW);
    /* torre */
    rect_fast(tank_x[i] - w / 5, y, w / 5 * 2 + 1, h / 2, COL_BLUE);
    rect_fast(tank_x[i] - w / 5, y, w / 5 * 2 + 1, 2, DETAIL_COL);
    /* cano apontado para ca: retangulo central + boca */
    rect_fast(tank_x[i] - 1, y + h / 4, 3, h / 2, COL_RED);
    rect_fast(tank_x[i] - 2, y + h / 2, 5, 3, DETAIL_COL);
    /* farois */
    if (w >= 18) {
        rect_fast(x + tw + 1, y + h / 2 + 2, 2, 2, COL_RED);
        rect_fast(x + w - tw - 3, y + h / 2 + 2, 2, 2, COL_RED);
    }
}

/* projetil inimigo vindo em direcao a tela: cresce e desce
 * rumo a torre do jogador */
static void draw_shell(int i)
{
    int r = 2 + (600 - shell_z[i]) / 90;        /* 2..8 */
    ps_x[i] = shell_x[i] - r - 1;
    ps_y[i] = shell_y[i] - r - 1;
    ps_w[i] = r * 2 + 2;
    rect_fast(shell_x[i] - r, shell_y[i] - 1, r * 2, 3, COL_YELLOW);
    rect_fast(shell_x[i] - 1, shell_y[i] - r, 3, r * 2, COL_RED);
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
    for (i = 0; i < MAX_TANK; i++)
        if (pt_w[i] > 0) {
            erase_box(pt_x[i], pt_y[i], pt_w[i], pt_h[i]);
            pt_w[i] = 0;
        }
    for (i = 0; i < MAX_SHELL; i++)
        if (ps_w[i] > 0) {
            erase_box(ps_x[i], ps_y[i], ps_w[i], ps_w[i]);
            ps_w[i] = 0;
        }
    erase_box(pcross_x - 8, pcross_y - 8, 17, 17);
    if (tracer_t > 0) {
        draw_line_bg(64, 156, tracer_x, tracer_y, 0);
        dirty_horizon = dirty_ground = 1;
    }
}

static void draw_movers(void)
{
    int i;
    if (dirty_horizon) {
        draw_horizon();
        dirty_horizon = 0;
    }
    if (dirty_ground) {
        draw_ground_static();
        dirty_ground = 0;
    }
    for (i = 0; i < MAX_TANK; i++)
        if (tank_state[i] != 0)
            draw_tank(i);
    for (i = 0; i < MAX_SHELL; i++)
        if (shell_state[i] != 0)
            draw_shell(i);
    if (flash > 0) {
        /* clarão nas bordas: impacto no casco */
        rect_fast(0, HUD_H, 3, 192 - HUD_H, COL_RED);
        rect_fast(125, HUD_H, 3, 192 - HUD_H, COL_RED);
        flash_drawn = 1;
    } else if (flash_drawn) {
        rect_fast(0, HUD_H, 3, HORIZON - HUD_H, COL_BLUE);
        rect_fast(125, HUD_H, 3, HORIZON - HUD_H, COL_BLUE);
        rect_fast(0, HORIZON, 3, 192 - HORIZON, GROUND_COL);
        rect_fast(125, HORIZON, 3, 192 - HORIZON, GROUND_COL);
        flash_drawn = 0;
        dirty_horizon = dirty_ground = 1;
    }
    if (tracer_t > 0)
        draw_line_bg(64, 156, tracer_x, tracer_y, 1);
    draw_cross();
}

/* ---------------- regras ---------------- */
static void setup_wave(void)
{
    int i;
    for (i = 0; i < MAX_TANK; i++) {
        tank_state[i] = 0;
        pt_w[i] = 0;
    }
    for (i = 0; i < MAX_SHELL; i++) {
        shell_state[i] = 0;
        ps_w[i] = 0;
    }
    spawn_left = 6 + wave * 2;
    tanks_spawned = 0;
    spawn_timer = 30;
    cooldown = 0;
    tracer_t = 0;
    flash = 0;
    flash_drawn = 0;
    banner_frames = 24;
}

static void spawn_tank(void)
{
    int i;
    for (i = 0; i < MAX_TANK; i++)
        if (tank_state[i] == 0)
            break;
    if (i >= MAX_TANK)
        return;
    tank_sx[i] = 24 + (int)(rng() % 80);
    tank_drift[i] = (int)(rng() % 61) - 30;
    tank_z[i] = ZMAX;
    tank_state[i] = 1;
    tank_timer[i] = 0;
    tank_fire[i] = 90 + (int)(rng() % 90);
    tank_place(i);
    spawn_left--;
    tanks_spawned++;
    sfx_start(2);                       /* motor se aproximando */
}

static void enemy_shoots(int i)
{
    int j;
    for (j = 0; j < MAX_SHELL; j++)
        if (shell_state[j] == 0)
            break;
    if (j >= MAX_SHELL)
        return;
    shell_sx[j] = tank_x[i];
    shell_sy[j] = tank_y[i];
    shell_x[j] = tank_x[i];
    shell_y[j] = tank_y[i];
    shell_z[j] = 600;
    shell_state[j] = 1;
    sfx_start(7);                       /* disparo inimigo */
}

static void damage_hull(int amount)
{
    lives -= amount;
    hits_taken++;
    flash = 6;
    sfx_start(4);                       /* impacto no casco */
}

static void tank_arrives(int i)
{
    tank_state[i] = 2;
    tank_timer[i] = 14;
    damage_hull(2);                     /* tiro a queima-roupa */
}

static void fire(void)
{
    int i, best = -1, best_shell = -1;
    shots_fired++;
    cooldown = 10;
    tracer_t = 4;
    tracer_x = cross_x;
    tracer_y = cross_y;
    sfx_start(1);
    /* projetil inimigo na mira pode ser interceptado */
    for (i = 0; i < MAX_SHELL; i++) {
        int dx, dy, r;
        if (shell_state[i] == 0)
            continue;
        dx = cross_x - shell_x[i];
        if (dx < 0) dx = -dx;
        dy = cross_y - shell_y[i];
        if (dy < 0) dy = -dy;
        r = 4 + (600 - shell_z[i]) / 90;
        if (dx <= r && dy <= r)
            best_shell = i;
    }
    if (best_shell >= 0) {
        shell_state[best_shell] = 0;
        add_score(25);
        sfx_start(3);
        return;
    }
    for (i = 0; i < MAX_TANK; i++) {
        int w, h, dx, dy;
        if (tank_state[i] != 1)
            continue;
        w = tank_w(i);
        h = tank_h(i);
        dx = cross_x - tank_x[i];
        if (dx < 0) dx = -dx;
        dy = cross_y - tank_y[i];
        if (dy < 0) dy = -dy;
        if (dx <= w / 2 + 2 && dy <= h / 2 + 3)
            if (best < 0 || tank_z[i] < tank_z[best])
                best = i;               /* o mais perto da tela */
    }
    if (best >= 0) {
        kills++;
        /* longe vale mais: 50..150 */
        add_score(50 + tank_z[best] / 16);
        tank_state[best] = 2;
        tank_timer[best] = 14;
        sfx_start(3);
    }
}

/* devolve 1 se a partida acabou neste passo */
static int update_step(int input)
{
    int i, active = 0;
    int speed = 4 + wave;
    int fire_gap = 150 - wave * 10;
    if (speed > 13) speed = 13;
    if (fire_gap < 70) fire_gap = 70;

    if (input & MOVE_LEFT)  cross_x -= 2;
    if (input & MOVE_RIGHT) cross_x += 2;
    if (input & MOVE_UP)    cross_y -= 2;
    if (input & MOVE_DOWN)  cross_y += 2;
    if (cross_x < 6) cross_x = 6;
    if (cross_x > 121) cross_x = 121;
    if (cross_y < HUD_H + 4) cross_y = HUD_H + 4;
    if (cross_y > 164) cross_y = 164;

    if (cooldown > 0) cooldown--;
    if ((input & MOVE_FIRE) && cooldown <= 0)
        fire();
    if (tracer_t > 0) tracer_t--;
    if (flash > 0) flash--;

    /* surgimento, com teto de simultaneos por onda */
    if (spawn_left > 0 && --spawn_timer <= 0) {
        int conc = 0, maxc = 1 + wave;
        if (maxc > MAX_TANK) maxc = MAX_TANK;
        for (i = 0; i < MAX_TANK; i++)
            if (tank_state[i] == 1)
                conc++;
        if (conc < maxc) {
            int interval = 115 - wave * 9;
            if (interval < 48) interval = 48;
            spawn_timer = interval;
            spawn_tank();
        } else {
            spawn_timer = 20;
        }
    }

    for (i = 0; i < MAX_TANK; i++) {
        if (tank_state[i] == 1) {
            active++;
            tank_z[i] -= speed;
            if (tank_z[i] <= 0) {
                tank_z[i] = 0;
                tank_place(i);
                tank_arrives(i);
            } else {
                tank_place(i);
                if (--tank_fire[i] <= 0) {
                    tank_fire[i] = fire_gap + (int)(rng() % 60);
                    /* so atira se ja esta a meia distancia */
                    if (tank_z[i] < 1100)
                        enemy_shoots(i);
                }
            }
        } else if (tank_state[i] == 2) {
            active++;
            if (--tank_timer[i] <= 0)
                tank_state[i] = 0;
        }
    }
    for (i = 0; i < MAX_SHELL; i++) {
        if (shell_state[i] == 1) {
            int t;
            active++;
            shell_z[i] -= 14;
            if (shell_z[i] <= 0) {
                shell_state[i] = 0;
                damage_hull(1);
            } else {
                /* voa da boca do cano inimigo rumo a torre */
                t = (600 - shell_z[i]) / 6;     /* 0..100 */
                shell_x[i] = shell_sx[i] +
                    (64 - shell_sx[i]) * t / 100;
                shell_y[i] = shell_sy[i] +
                    (172 - shell_sy[i]) * t / 100;
            }
        }
    }
    if (lives <= 0)
        return 1;
    if (spawn_left <= 0 && active == 0) {
        /* onda limpa: bonus e reparo parcial */
        add_score(100 * wave);
        if (lives < 6)
            lives++;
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
    score = 0;
    lives = 5;
    wave = 1;
    kills = 0;
    shots_fired = 0;
    hits_taken = 0;
    next_extra = 5000;
    cross_x = 64;
    cross_y = 110;
    pcross_x = cross_x;
    pcross_y = cross_y;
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
            int first = banner_frames >= 24;
            banner_frames -= dt;
            draw_movers();
            if (first) {
                draw_text(38, 40, "ONDA", COL_YELLOW, 2);
                draw_num(74, 43, (unsigned int)wave, 2, COL_YELLOW);
                draw_text_c(60, "DESTRUA OS TANQUES", COL_YELLOW, 1);
            }
            if (banner_frames <= 0)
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
            int k;
            for (k = 0; k < 20; k++) {
                int j;
                erase_movers();
                for (j = 0; j < MAX_TANK; j++)
                    if (tank_state[j] == 2 && --tank_timer[j] <= 0)
                        tank_state[j] = 0;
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
    lives = 5;
    cross_x = 64;
    cross_y = 110;
    pcross_x = cross_x;
    pcross_y = cross_y;
    for (i = 0; i < MAX_TANK; i++) {
        tank_state[i] = 0;
        pt_w[i] = 0;
    }
    for (i = 0; i < MAX_SHELL; i++) {
        shell_state[i] = 0;
        ps_w[i] = 0;
    }
    tracer_t = 0;
    flash = 0;
    flash_drawn = 0;
    draw_scene();
    rect_fast(0, 0, 128, HUD_H, COL_BLUE);
    draw_text_c(20, "3D COMBAT", COL_RED, 2);
    draw_text_c(18, "3D COMBAT", COL_YELLOW, 2);
    draw_text_c(32, "ZONE", COL_GREEN, 2);
    draw_text_c(46, "MC-1000", COL_GREEN, 1);
    /* vitrine: um tanque perto e um longe, mira no perto */
    tank_state[0] = 1;
    tank_z[0] = 350;
    tank_x[0] = 42; tank_y[0] = 120;
    draw_tank(0);
    tank_state[1] = 1;
    tank_z[1] = 1300;
    tank_x[1] = 98; tank_y[1] = 102;
    draw_tank(1);
    tank_state[0] = tank_state[1] = 0;
    pt_w[0] = pt_w[1] = 0;
    cross_x = 42; cross_y = 120;
    draw_cross();
    cross_x = 64; cross_y = 110;
    draw_text_c(58, "O P Q A MIRA - M ATIRA", COL_GREEN, 1);
    draw_text_c(68, "PROTEJA O CASCO", COL_GREEN, 1);
    draw_text_c(140, "MARCELO COELHO SILVA", COL_YELLOW, 1);
    draw_text_c(148, "OAB-ES 28266", COL_YELLOW, 1);
    if (hi_score > 0) {
        draw_text(30, 166, "RECORDE", COL_GREEN, 1);
        draw_num(62, 166, hi_score, 6, COL_YELLOW);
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
            rect_fast(8, 76, 112, 7, COL_BLUE);
            if ((frame_no >> 4) & 1)
                draw_text_c(77, "M TECLADO - FOGO JOYSTICK",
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
    rect_fast(14, 36, 100, 100, COL_GREEN);
    rect_fast(16, 38, 96, 96, COL_BLUE);
    draw_text_c(48, "FIM DE JOGO", COL_RED, 2);
    draw_text_c(46, "FIM DE JOGO", COL_YELLOW, 2);
    draw_text(30, 72, "PONTOS", COL_GREEN, 1);
    draw_num(58, 72, score, 6, COL_YELLOW);
    draw_text(30, 82, "ABATES", COL_GREEN, 1);
    draw_num(58, 82, (unsigned int)kills, 3, COL_YELLOW);
    draw_text(30, 92, "ONDA", COL_GREEN, 1);
    draw_num(58, 92, (unsigned int)wave, 2, COL_YELLOW);
    draw_text_c(112, "CASCO DESTRUIDO", COL_RED, 1);
    draw_text_c(124, "FOGO VOLTA", COL_GREEN, 1);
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
