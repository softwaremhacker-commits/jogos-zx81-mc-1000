/*
 * FUNGALOIDS MC-1000 - conversao para o CCE MC-1000
 * ------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do Fungaloids
 * (1982, Cassette Four do Sinclair ZX81): a nave voa no
 * topo da tela soltando bombas anti-fungo sobre fungos que
 * crescem do solo em direcao ao ceu; fungo destruido lanca
 * esporos para o ar, que e preciso desviar; nao se deve
 * bombardear as instalacoes no solo; e e preciso
 * reabastecer combustivel e bombas destruindo os fungos.
 * Nenhuma ROM foi baixada e nenhum codigo, grafico ou som
 * original foi copiado; desenhos, valores e sons sao
 * originais, feitos para o hardware do MC-1000.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Conjunto ZX 81 - MC 1000, sequencia 03. Motor reaproveitado
 * dos portes anteriores do conjunto (Galaxians/QS Scramble
 * MC-1000): modo de jogo do MC-1000 (fita principal
 * -subtype=gaming/TLOAD, pagina 0x0100-0x01FF reinicializada,
 * placar espelhado em MC_SCOREA/MC_SCOREB, IRQ da ROM NAO
 * encadeada, tick proprio de 368 Hz), desenho incremental
 * (colunas de fungo/instalacao so redesenhadas quando mudam;
 * nave, bombas e esporos apagados nas suas caixas), leitura
 * direta da matriz pelo AY-3-8910 com reg7 reescrito a cada
 * varredura e temporizacao compensada por dt.
 *
 * Duas versoes do mesmo fonte (-DVIDEO_RG6=0/1), mesma
 * logica e mesmas coordenadas logicas 128x192: COLORIDA em
 * CG6 (128x192, 4 cores, porta 0x80 = 0x98, CSS=0
 * verde/amarelo/azul/vermelho; ceu azul, chapeus vermelhos,
 * caules verdes, instalacoes amarelas) e FIEL MONOCROMATICA
 * em RG6 (256x192, branco sobre preto, porta 0x80 = 0x9E,
 * CSS=1), como no ZX81: cada pixel logico vira 2 pixels RG6
 * e os elementos se distinguem so pelo desenho.
 * Semigrafico SG6/SG4 avaliado e nao usado: ver README
 * (A/S global da porta $80, sem mistura com texto no
 * MC-1000 de fabrica; EMU1000 so renderiza SG4).
 *
 * Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 * esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o
 * modo: fogo = joystick; M/espaco = teclado (O/P lados,
 * Q/A sobe/desce, M/espaco solta bomba).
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

#define HUD_H       22
#define SLOTS       10
#define SEG_H       7
#define MAX_SEG     16
#define GROUND_Y    176
#define MAX_BOMBS   3
#define MAX_SPORES  8

/* plot/rect_fast em assembly (Freeway v2), nas DUAS versoes:
 * o layout do byte e o mesmo (4 pixels logicos de 2 bits);
 * na RG6 cada pixel logico vira 2 px RG6 (256x192) e a cor
 * e traduzida no wrapper: COL_BLUE -> 0 (preto), qualquer
 * outra -> 3 (branco). Em C puro a RG6 levava segundos
 * desenhando as colunas dos fungos. */
static void plot_raw(int x, int y, unsigned char c);
static void rect_fast_raw(int x, int y, int w, int h,
                          unsigned char c);
#if VIDEO_RG6
static void plot(int x, int y, unsigned char c)
{
    plot_raw(x, y, (unsigned char)(c == COL_BLUE ? 0 : 3));
}
static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
    rect_fast_raw(x, y, w, h,
                  (unsigned char)(c == COL_BLUE ? 0 : 3));
}
#else
static void plot(int x, int y, unsigned char c)
{
    plot_raw(x, y, c);
}
static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
    rect_fast_raw(x, y, w, h, c);
}
#endif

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

_rect_fast_raw:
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
    {'P', {6,5,6,4,4}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'U', {5,5,5,5,7}},
    {'V', {5,5,5,5,2}}, {'Q', {2,5,5,6,3}}, {'W', {5,5,7,7,5}}, 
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
static unsigned char sfx_kind; /*1 bomba 2 alerta 3 explosao 4 morte
                        5 vida extra 6 fase 7 reabasteceu*/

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

static const unsigned char sfx_len[8] = {0,10,12,20,44,48,36,16};
static const int sfx_base[8] = {0,140,108,500,574,255,191,320};
static const signed char sfx_step[8] = {0,28,16,0,-11,4,4,-14};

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
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int player_x;
int player_y;
unsigned int score;
int lives;
int fase;
int fuel;                       /* 0..120 */
int bombs_stock;
int bombs_dropped;
int kills;                      /* fungos destruidos */
int quota_left;                 /* fungos p/ virar a fase */
int spores_spawned;
int installations_alive;
int installations_lost;
int hit_reason;  /*0 nenhum 1 esporo 2 combustivel 3 sem bombas
                   4 colisao fungo 5 instalacoes destruidas*/
int grow_timer;
int fungus_h[SLOTS];            /* altura em segmentos (0=morto) */
int bomb_x[MAX_BOMBS], bomb_y[MAX_BOMBS];
unsigned char bomb_on[MAX_BOMBS];
int spore_x[MAX_SPORES], spore_y[MAX_SPORES];
unsigned char spore_on[MAX_SPORES];

static unsigned int hi_score;
static unsigned int rng_state;
static unsigned char frame_no;
static unsigned char invuln;
static unsigned char banner_frames;
static unsigned char drawn_fase;
static int next_extra;
static int ship_vx;
static int fire_cooldown;
static int fuel_timer;
static int shed_timer;
static signed char bomb_vx[MAX_BOMBS], bomb_vy[MAX_BOMBS];
static signed char spore_vx[MAX_SPORES], spore_vy[MAX_SPORES];
unsigned char slot_dirty[SLOTS];
static unsigned char inst_on[SLOTS];
static int expl_x, expl_y;
static unsigned char expl_t;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int slot_cx(int i) { return 10 + i * 12; }
static int is_inst_slot(int i) { return i == 1 || i == 5 || i == 8; }
static int fungus_top(int i) { return GROUND_Y - fungus_h[i] * SEG_H; }

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10 > 255 ? 255 : score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 10 > 255 ? 255 : hi_score / 10);
}

static void add_score(int points)
{
    score += (unsigned int)points;
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {
        next_extra += 7000;
        if (lives < 6) {
            lives++;
            sfx_start(5);               /* vida extra */
        }
    }
}

/* ---------------- desenho das colunas ---------------- */
static void draw_fungus(int i)
{
    int cx = slot_cx(i);
    int top, hgt, r;
    rect_fast(cx - 6, HUD_H + 2, 12, GROUND_Y - HUD_H - 2, COL_BLUE);
    if (fungus_h[i] <= 0)
        return;
    top = fungus_top(i);
    hgt = GROUND_Y - top;
    /* caule segmentado */
    rect_fast(cx - 2, top + 6, 4, hgt - 6, COL_GREEN);
    for (r = top + 12; r < GROUND_Y - 2; r += SEG_H)
        rect_fast(cx - 3, r, 6, 1, COL_YELLOW);
    /* chapeu do cogumelo (desenho original) */
    rect_fast(cx - 3, top, 6, 2, COL_RED);
    rect_fast(cx - 5, top + 2, 10, 3, COL_RED);
    rect_fast(cx - 4, top + 5, 8, 1, COL_YELLOW);
    plot(cx - 3, top + 3, COL_YELLOW);
    plot(cx + 1, top + 3, COL_YELLOW);
    plot(cx - 1, top + 1, COL_YELLOW);
    /* fungo maduro: olho/esporeira piscando no chapeu */
    if (fungus_h[i] >= 11 && ((frame_no >> 3) & 1))
        rect_fast(cx - 1, top + 2, 2, 2, COL_GREEN);
}

static void draw_installation(int i)
{
    int cx = slot_cx(i);
    rect_fast(cx - 6, HUD_H + 2, 12, GROUND_Y - HUD_H - 2, COL_BLUE);
    if (!inst_on[i]) {
        /* escombros */
        rect_fast(cx - 5, GROUND_Y - 3, 10, 3, COL_RED);
        rect_fast(cx - 3, GROUND_Y - 5, 3, 2, COL_YELLOW);
        rect_fast(cx + 2, GROUND_Y - 4, 2, 1, COL_YELLOW);
        return;
    }
    /* predio com antena e janelas */
    rect_fast(cx - 5, GROUND_Y - 14, 10, 14, COL_YELLOW);
    rect_fast(cx - 5, GROUND_Y - 14, 10, 2, COL_RED);
    rect_fast(cx - 1, GROUND_Y - 20, 2, 6, COL_GREEN);
    plot(cx, GROUND_Y - 21, COL_RED);
    rect_fast(cx - 3, GROUND_Y - 10, 2, 3, COL_BLUE);
    rect_fast(cx + 1, GROUND_Y - 10, 2, 3, COL_BLUE);
    rect_fast(cx - 1, GROUND_Y - 5, 2, 5, COL_RED);
}

static void draw_slot(int i)
{
    if (is_inst_slot(i))
        draw_installation(i);
    else
        draw_fungus(i);
    slot_dirty[i] = 0;
}

static void draw_ground(void)
{
    int x;
#if VIDEO_RG6
    /* RG6: solo em contorno, nao macico branco */
    rect_fast(0, GROUND_Y, 128, 192 - GROUND_Y, COL_BLUE);
    rect_fast(0, GROUND_Y, 128, 2, COL_YELLOW);
#else
    rect_fast(0, GROUND_Y, 128, 192 - GROUND_Y, COL_GREEN);
    rect_fast(0, GROUND_Y, 128, 2, COL_YELLOW);
#endif
    for (x = 2; x < 128; x += 8)
        plot(x, GROUND_Y + 6 + ((x >> 3) & 3), COL_RED);
    /* bandeiras de fase no solo */
    for (x = 0; x < fase && x < 10; x++) {
        rect_fast(2 + x * 6, GROUND_Y + 9, 1, 5, COL_BLUE);
        rect_fast(3 + x * 6, GROUND_Y + 9, 3, 2,
                  (x & 1) ? COL_YELLOW : COL_RED);
    }
}

static void draw_scene(void)
{
    int i;
    memset((void *)(0x8000 + HUD_H * 32), BG_BYTE,
           (192 - HUD_H) * 32);
    for (i = 0; i < SLOTS; i++)
        draw_slot(i);
    draw_ground();
}

/* ---------------- HUD ---------------- */
static int hud_score, hud_fuel, hud_bombs, hud_quota;
static unsigned char hud_lives, hud_fase;

static void draw_hud(int force)
{
    int i, w;
    if (force) {
        rect_fast(0, 0, 128, HUD_H, COL_BLUE);
        rect_fast(0, HUD_H - 1, 128, 1, COL_GREEN);
        draw_text(2, 1, "PONTOS", COL_GREEN, 1);
        draw_text(56, 1, "FASE", COL_GREEN, 1);
        draw_text(86, 1, "VIDAS", COL_GREEN, 1);
        draw_text(2, 9, "COMB", COL_GREEN, 1);
        draw_text(58, 9, "BOMB", COL_GREEN, 1);
        draw_text(92, 9, "FALTAM", COL_GREEN, 1);
        hud_score = hud_fuel = hud_bombs = hud_quota = -1;
        hud_lives = hud_fase = 255;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(28, 1, 24, 5, COL_BLUE);
        draw_num(28, 1, score, 6, COL_YELLOW);
        mirror_score();
    }
    if ((unsigned char)fase != hud_fase) {
        hud_fase = (unsigned char)fase;
        rect_fast(74, 1, 8, 5, COL_BLUE);
        draw_num(74, 1, (unsigned int)fase, 2, COL_YELLOW);
    }
    if ((unsigned char)lives != hud_lives) {
        hud_lives = (unsigned char)lives;
        rect_fast(110, 1, 18, 5, COL_BLUE);
        for (i = 0; i < lives - 1 && i < 5; i++) {
            rect_fast(110 + i * 4, 2, 3, 2, COL_YELLOW);
            rect_fast(110 + i * 4, 4, 3, 1, COL_RED);
        }
    }
    if (fuel != hud_fuel) {
        hud_fuel = fuel;
        rect_fast(20, 9, 36, 5, COL_BLUE);
        rect_fast(20, 9, 36, 1, COL_GREEN);
        rect_fast(20, 13, 36, 1, COL_GREEN);
        w = fuel * 34 / 120;
        if (w > 34) w = 34;
        if (w > 0)
            rect_fast(21, 10, w, 3,
                      fuel < 25 ? COL_RED : COL_YELLOW);
    }
    if (bombs_stock != hud_bombs) {
        hud_bombs = bombs_stock;
        rect_fast(76, 9, 12, 5, COL_BLUE);
        draw_num(76, 9, (unsigned int)(bombs_stock < 0 ? 0 :
                 bombs_stock), 3,
                 bombs_stock < 5 ? COL_RED : COL_YELLOW);
    }
    if (quota_left != hud_quota) {
        hud_quota = quota_left;
        rect_fast(118, 9, 10, 5, COL_BLUE);
        draw_num(118, 9, (unsigned int)(quota_left < 0 ? 0 :
                 quota_left), 2, COL_YELLOW);
    }
}

/* ---------------- entidades moveis ---------------- */
static void draw_ship(void)
{
    int x = player_x, y = player_y;
    if (invuln > 0 && ((frame_no >> 2) & 1))
        return;
    rect_fast(x + 4, y, 6, 3, COL_YELLOW);       /* cabine */
    rect_fast(x, y + 3, 14, 3, COL_YELLOW);      /* fuselagem */
    rect_fast(x, y + 3, 3, 2, COL_RED);
    rect_fast(x + 11, y + 3, 3, 2, COL_RED);
    rect_fast(x + 5, y + 6, 4, 1, COL_RED);      /* porao de bombas */
    plot(x + 6, y + 1, COL_BLUE);
    plot(x + 8, y + 1, COL_BLUE);
    if ((frame_no >> 2) & 1) {                   /* chama */
        plot(x + 1, y + 7, COL_RED);
        plot(x + 12, y + 7, COL_RED);
    }
}

static void erase_movers(void)
{
    int i;
    rect_fast(player_x - 2, player_y - 1, 18, 10, COL_BLUE);
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i])
            rect_fast((bomb_x[i] >> 4) - 1, (bomb_y[i] >> 4) - 1,
                      5, 9, COL_BLUE);
    for (i = 0; i < MAX_SPORES; i++)
        if (spore_on[i])
            rect_fast((spore_x[i] >> 4) - 2, (spore_y[i] >> 4) - 2,
                      6, 6, COL_BLUE);
    if (expl_t > 0)
        rect_fast(expl_x - 9, expl_y - 7, 19, 15, COL_BLUE);
    /* apagar pode ter comido o topo de um fungo/instalacao */
    for (i = 0; i < SLOTS; i++) {
        int cx = slot_cx(i);
        if (player_x - 2 < cx + 6 && player_x + 16 > cx - 6 &&
            player_y + 9 > (is_inst_slot(i) ? GROUND_Y - 21 :
                            fungus_top(i)))
            slot_dirty[i] = 1;
    }
}

static void draw_movers(void)
{
    int i;
    if (expl_t > 0) {
        int r = 9 - expl_t;
        if (r < 2) r = 2;
        rect_fast(expl_x - r, expl_y - 1, r * 2, 2, COL_YELLOW);
        rect_fast(expl_x - 1, expl_y - r / 2, 2, r, COL_RED);
    }
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i]) {
            int x = bomb_x[i] >> 4, y = bomb_y[i] >> 4;
            rect_fast(x, y, 3, 5, COL_RED);
            rect_fast(x, y + 5, 3, 2, COL_YELLOW);
            plot(x + 1, y - 1, COL_GREEN);
        }
    for (i = 0; i < MAX_SPORES; i++)
        if (spore_on[i]) {
            int x = spore_x[i] >> 4, y = spore_y[i] >> 4;
            rect_fast(x, y, 2, 2, COL_GREEN);
            plot(x - 1, y, COL_YELLOW);
            plot(x + 2, y + 1, COL_YELLOW);
            plot(x, y - 1, COL_RED);
        }
    draw_ship();
}

/* ---------------- regras ---------------- */
static void spawn_spore(int cx, int cy)
{
    int i;
    for (i = 0; i < MAX_SPORES; i++)
        if (!spore_on[i]) {
            spore_on[i] = 1;
            spore_x[i] = cx << 4;
            spore_y[i] = cy << 4;
            spore_vx[i] = (signed char)((int)(rng() % 37) - 18);
            spore_vy[i] = (signed char)(-(34 + (int)(rng() % 18) +
                                         fase * 2));
            if (spore_vy[i] > -30) spore_vy[i] = -30;
            spores_spawned++;
            return;
        }
}

static void kill_fungus(int i, int height_before)
{
    int n, k;
    fungus_h[i] = 0;
    slot_dirty[i] = 1;
    kills++;
    quota_left--;
    add_score(80 + height_before * 10);
    /* reabastecimento: a biomassa do fungo vira combustivel
       e bombas anti-fungo (gestao de recursos do original) */
    fuel += 7;
    if (fuel > 120) fuel = 120;
    bombs_stock += 2;
    if (bombs_stock > 60) bombs_stock = 60;
    /* o fungo destruido lanca esporos para o ar: desvie */
    n = 1 + (int)(rng() % (fase >= 3 ? 3 : 2));
    for (k = 0; k < n; k++)
        spawn_spore(slot_cx(i), GROUND_Y - height_before * SEG_H);
    sfx_start(7);                       /* reabasteceu */
}

static void explode_bomb(int bx, int by)
{
    int i, direct = -1;
    expl_x = bx;
    expl_y = by;
    expl_t = 8;
    sfx_start(3);
    for (i = 0; i < SLOTS; i++)
        if (bx >= slot_cx(i) - 6 && bx < slot_cx(i) + 6)
            direct = i;
    if (direct >= 0 && is_inst_slot(direct) && inst_on[direct] &&
        by > GROUND_Y - 24) {
        /* bombardeou instalacao propria: penalidade pesada */
        inst_on[direct] = 0;
        slot_dirty[direct] = 1;
        installations_alive--;
        installations_lost++;
        if (score >= 300U) score -= 300U; else score = 0;
        fuel -= 15;
        bombs_stock -= 4;
        if (bombs_stock < 0) bombs_stock = 0;
        sfx_start(4);
        if (installations_alive <= 0)
            hit_reason = 5;
        return;
    }
    for (i = 0; i < SLOTS; i++) {
        int dmg, before;
        if (is_inst_slot(i) || fungus_h[i] <= 0)
            continue;
        if (i == direct)
            dmg = 3;
        else if (i == direct - 1 || i == direct + 1)
            dmg = 1;                    /* respingo */
        else
            continue;
        if (by < fungus_top(i) - 4)
            continue;                   /* explodiu acima dele */
        before = fungus_h[i];
        add_score(20 * dmg);
        fungus_h[i] -= dmg;
        slot_dirty[i] = 1;
        if (fungus_h[i] <= 0)
            kill_fungus(i, before);
    }
}

static void setup_phase(void)
{
    int i;
    drawn_fase = (unsigned char)fase;
    quota_left = 10 + fase * 2;
    installations_alive = 0;
    for (i = 0; i < SLOTS; i++) {
        slot_dirty[i] = 1;
        if (is_inst_slot(i)) {
            inst_on[i] = 1;
            installations_alive++;
            fungus_h[i] = 0;
        } else {
            fungus_h[i] = 2 + (int)(rng() % 5);
        }
    }
    for (i = 0; i < MAX_BOMBS; i++) bomb_on[i] = 0;
    for (i = 0; i < MAX_SPORES; i++) spore_on[i] = 0;
    expl_t = 0;
    grow_timer = 30;
    shed_timer = 200;
    fuel_timer = 0;
    fire_cooldown = 0;
    hit_reason = 0;
}

static int grow_interval(void)
{
    int v = 46 - fase * 4;
    return v < 16 ? 16 : v;
}

/* devolve 1 se a nave foi perdida neste passo */
static int update_step(int input)
{
    int i, falling;
    ship_vx = 0;
    if (input & MOVE_LEFT)  { player_x -= 2; ship_vx = -2; }
    if (input & MOVE_RIGHT) { player_x += 2; ship_vx = 2; }
    if (input & MOVE_UP)    player_y -= 2;
    if (input & MOVE_DOWN)  player_y += 2;
    if (player_x < 2) player_x = 2;
    if (player_x > 112) player_x = 112;
    if (player_y < HUD_H + 2) player_y = HUD_H + 2;
    if (player_y > 58) player_y = 58;

    if (fire_cooldown > 0) fire_cooldown--;
    if ((input & MOVE_FIRE) && fire_cooldown == 0 &&
        bombs_stock > 0) {
        for (i = 0; i < MAX_BOMBS; i++)
            if (!bomb_on[i]) {
                bomb_on[i] = 1;
                bomb_x[i] = (player_x + 6) << 4;
                bomb_y[i] = (player_y + 8) << 4;
                bomb_vx[i] = (signed char)(ship_vx * 8);
                bomb_vy[i] = 24;
                bombs_stock--;
                bombs_dropped++;
                fire_cooldown = 10;
                sfx_start(1);
                break;
            }
    }

    /* combustivel esgota sem parar */
    fuel_timer++;
    if (fuel_timer >= (fase >= 4 ? 12 : 18)) {
        fuel_timer = 0;
        fuel--;
        if (fuel == 24)
            sfx_start(2);               /* alerta */
    }
    if (fuel <= 0) {
        fuel = 0;
        hit_reason = 2;
        return 1;
    }

    /* crescimento dos fungos */
    if (--grow_timer <= 0) {
        int tries;
        grow_timer = grow_interval();
        for (tries = 0; tries < 8; tries++) {
            i = (int)(rng() % SLOTS);
            if (!is_inst_slot(i)) {
                if (fungus_h[i] < MAX_SEG) {
                    fungus_h[i]++;
                    slot_dirty[i] = 1;
                } else {
                    spawn_spore(slot_cx(i), fungus_top(i));
                }
                break;
            }
        }
    }
    /* fungo maduro solta esporo de tempos em tempos */
    if (--shed_timer <= 0) {
        int best = -1;
        shed_timer = 220 - fase * 20;
        if (shed_timer < 90) shed_timer = 90;
        for (i = 0; i < SLOTS; i++)
            if (!is_inst_slot(i) && fungus_h[i] >= 11 &&
                (best < 0 || fungus_h[i] > fungus_h[best]))
                best = i;
        if (best >= 0)
            spawn_spore(slot_cx(best), fungus_top(best));
    }

    /* bombas caindo */
    falling = 0;
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i]) {
            int bx, by, hit_ground;
            falling++;
            bomb_vy[i] += 3;
            if (bomb_vy[i] > 72) bomb_vy[i] = 72;
            bomb_x[i] += bomb_vx[i];
            bomb_y[i] += bomb_vy[i];
            bx = bomb_x[i] >> 4;
            by = bomb_y[i] >> 4;
            hit_ground = by + 7 >= GROUND_Y;
            if (!hit_ground) {
                int s;
                for (s = 0; s < SLOTS; s++) {
                    int top = is_inst_slot(s) ?
                        (inst_on[s] ? GROUND_Y - 21 : GROUND_Y) :
                        (fungus_h[s] > 0 ? fungus_top(s) : GROUND_Y);
                    if (bx + 1 >= slot_cx(s) - 6 &&
                        bx + 1 < slot_cx(s) + 6 && by + 7 >= top) {
                        hit_ground = 1;
                        by = top - 4;
                        break;
                    }
                }
            }
            if (hit_ground || bx < 0 || bx > 125) {
                bomb_on[i] = 0;
                if (bx >= 0 && bx <= 125)
                    explode_bomb(bx + 1, by + 4);
                if (hit_reason == 5)
                    return 1;
            }
        }

    /* esporos subindo */
    for (i = 0; i < MAX_SPORES; i++)
        if (spore_on[i]) {
            int sx, sy;
            spore_vy[i] += 1;           /* gravidade leve */
            if (spore_vy[i] > 20) spore_vy[i] = 20;
            spore_x[i] += spore_vx[i];
            spore_y[i] += spore_vy[i];
            sx = spore_x[i] >> 4;
            sy = spore_y[i] >> 4;
            if (sx < 0 || sx > 126 || sy < HUD_H + 1 ||
                sy > GROUND_Y - 2) {
                spore_on[i] = 0;
                continue;
            }
            if (invuln <= 0 && sx + 1 > player_x &&
                sx < player_x + 14 && sy + 1 > player_y &&
                sy < player_y + 7) {
                spore_on[i] = 0;
                hit_reason = 1;
                return 1;
            }
        }

    /* colisao com chapeu de fungo alto */
    if (invuln <= 0)
        for (i = 0; i < SLOTS; i++)
            if (!is_inst_slot(i) && fungus_h[i] > 0 &&
                player_x + 12 > slot_cx(i) - 5 &&
                player_x + 2 < slot_cx(i) + 5 &&
                player_y + 7 > fungus_top(i) &&
                player_y < fungus_top(i) + 8) {
                hit_reason = 4;
                return 1;
            }

    /* sem bombas e sem nada caindo: nao ha como reabastecer */
    if (bombs_stock <= 0 && falling == 0 && quota_left > 0) {
        hit_reason = 3;
        return 1;
    }
    if (expl_t > 0) expl_t--;
    return 0;
}

static void death_animation(void)
{
    int i, j;
    sfx_start(4);
    for (i = 0; i < 24; i++) {
        int r = i < 8 ? i + 1 : 16 - i / 2;
        int cx = player_x + 7, cy = player_y + 4;
        erase_movers();
        for (j = 0; j < SLOTS; j++)
            if (slot_dirty[j])
                draw_slot(j);
        draw_movers();
        rect_fast(player_x, player_y, 14, 8, COL_BLUE);
        rect_fast(cx - r, cy - 1, r * 2, 2, COL_YELLOW);
        rect_fast(cx - 1, cy - r / 2, 2, r, COL_RED);
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static int play_game(void)
{
    unsigned int last_ticks = ticks;
    int i;

    score = 0;
    lives = 3;
    fase = 1;
    fuel = 100;
    bombs_stock = 24;
    bombs_dropped = 0;
    kills = 0;
    spores_spawned = 0;
    installations_lost = 0;
    next_extra = 7000;
    player_x = 57;
    player_y = 30;
    invuln = 0;
    rng_state = (unsigned int)(ticks * 977U + 54321U);
    setup_phase();
    draw_scene();
    draw_hud(1);
    banner_frames = 24;

    while (lives > 0) {
        int input, dt, step, hit = 0;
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

        if (fase != drawn_fase) {       /* transicao/poke externo */
            setup_phase();
            draw_scene();
            draw_hud(1);
            banner_frames = 24;
        }
        input = read_input();
        erase_movers();

        if (banner_frames > 0) {
            banner_frames--;
            for (i = 0; i < SLOTS; i++)
                if (slot_dirty[i])
                    draw_slot(i);
            draw_movers();
            if (banner_frames == 23) {
                draw_text(38, 84, "FASE", COL_YELLOW, 2);
                draw_num(74, 87, (unsigned int)fase, 2, COL_YELLOW);
            }
            if (banner_frames == 0) {
                for (i = 0; i < SLOTS; i++)
                    slot_dirty[i] = 1;
                draw_scene();
                draw_hud(1);
            }
            sfx_tick(dt);
            frame_wait();
            continue;
        }

        for (step = 0; step < dt && !hit; step++) {
            hit = update_step(input);
            if (invuln > 0)
                invuln--;
            if (quota_left <= 0)
                break;
        }

        if (hit) {
            if (hit_reason == 5)
                lives = 0;              /* defesa caiu */
            else
                lives--;
            draw_movers();
            draw_hud(0);
            death_animation();
            if (lives <= 0)
                return 0;
            /* renasce reabastecido o minimo para continuar */
            for (i = 0; i < MAX_BOMBS; i++) bomb_on[i] = 0;
            for (i = 0; i < MAX_SPORES; i++) spore_on[i] = 0;
            expl_t = 0;
            if (fuel < 70) fuel = 70;
            if (bombs_stock < 12) bombs_stock = 12;
            hit_reason = 0;
            player_x = 57;
            player_y = 30;
            invuln = 90;
            draw_scene();
            draw_hud(1);
            last_ticks = ticks;
            continue;
        }

        if (quota_left <= 0) {
            fase++;
            sfx_start(6);
            fuel += 30;
            if (fuel > 120) fuel = 120;
            bombs_stock += 10;
            if (bombs_stock > 60) bombs_stock = 60;
            setup_phase();
            draw_scene();
            draw_hud(1);
            banner_frames = 24;
            continue;
        }

        for (i = 0; i < SLOTS; i++)
            if (slot_dirty[i])
                draw_slot(i);
        if (expl_t > 0)
            draw_ground();
        draw_movers();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
    return 0;
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_title(void)
{
    int i;
    fase = 1;
    score = 0;
    lives = 3;
    fuel = 100;
    bombs_stock = 24;
    quota_left = 12;
    player_x = 57;
    player_y = 52;
    invuln = 0;
    rng_state = 12345U;
    setup_phase();
    /* vitrine: so fungos nas bordas, sem cobrir os textos */
    for (i = 0; i < SLOTS; i++)
        fungus_h[i] = 0;
    fungus_h[0] = 5;
    fungus_h[2] = 3;
    fungus_h[7] = 3;
    fungus_h[9] = 5;
    draw_scene();
    rect_fast(0, 0, 128, HUD_H, COL_BLUE);
    draw_text_c(26, "FUNGALOIDS", COL_RED, 2);
    draw_text_c(24, "FUNGALOIDS", COL_YELLOW, 2);
    draw_text_c(38, "MC-1000", COL_GREEN, 2);
    draw_ship();
    draw_text_c(88, "O P MOVE  Q A SOBE DESCE", COL_GREEN, 1);
    draw_text_c(97, "M SOLTA BOMBA ANTI-FUNGO", COL_GREEN, 1);
    draw_text_c(106, "DESTRUA FUNGOS P REABASTECER", COL_YELLOW, 1);
    draw_text_c(115, "COMBUSTIVEL E BOMBAS", COL_YELLOW, 1);
    draw_text_c(124, "DESVIE DOS ESPOROS", COL_RED, 1);
    draw_text_c(133, "NAO BOMBARDEIE INSTALACOES", COL_RED, 1);
    draw_text_c(146, "MARCELO COELHO SILVA", COL_YELLOW, 1);
    draw_text_c(154, "OAB-ES 28266", COL_YELLOW, 1);
    if (hi_score > 0) {
        draw_text(30, 163, "RECORDE", COL_GREEN, 1);
        draw_num(62, 163, hi_score, 6, COL_YELLOW);
    }
    (void)i;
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
            rect_fast(8, 70, 112, 7, COL_BLUE);
            if ((frame_no >> 4) & 1)
                draw_text_c(71, "M TECLADO - FOGO JOYSTICK",
                            COL_YELLOW, 1);
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 2;
    erase_movers();
    rect_fast(14, 44, 100, 96, COL_GREEN);
    rect_fast(16, 46, 96, 92, COL_BLUE);
    draw_text_c(56, "FIM DE JOGO", COL_RED, 2);
    draw_text_c(54, "FIM DE JOGO", COL_YELLOW, 2);
    draw_text(30, 76, "PONTOS", COL_GREEN, 1);
    draw_num(58, 76, score, 6, COL_YELLOW);
    draw_text(30, 86, "FUNGOS", COL_GREEN, 1);
    draw_num(58, 86, (unsigned int)kills, 3, COL_YELLOW);
    draw_text(30, 96, "FASE", COL_GREEN, 1);
    draw_num(58, 96, (unsigned int)fase, 2, COL_YELLOW);
    draw_text(30, 106, "INST PERDIDAS", COL_GREEN, 1);
    draw_num(86, 106, (unsigned int)installations_lost, 2,
             COL_YELLOW);
    draw_text(30, 116, "RECORDE", COL_GREEN, 1);
    draw_num(62, 116, hi_score, 6, COL_YELLOW);
    draw_text_c(128, "FOGO VOLTA", COL_GREEN, 1);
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
