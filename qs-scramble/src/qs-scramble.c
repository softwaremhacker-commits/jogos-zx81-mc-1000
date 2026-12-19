/*
 * QS SCRAMBLE MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras publicamente descritas do QS Scramble
 * (Quicksilva, Sinclair ZX81; clone do Scramble da Konami):
 * nave com rolagem horizontal sobre terreno, tiro para a
 * frente e bomba que cai, combustivel que esgota e tanques
 * no solo para reabastecer ao serem destruidos, foguetes que
 * decolam do solo, OVNIs, meteoros, cidade e caverna com
 * estreitamento, base no fim e fases seguintes mais rapidas.
 * Nenhuma ROM foi baixada e nenhum codigo, grafico ou som
 * original foi copiado; desenhos, terreno e sons sao
 * originais, feitos para o hardware do MC-1000 a partir de
 * descricoes publicas das regras.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor reaproveitado dos portes anteriores do conjunto
 * (Freeway/Galaxians MC-1000, provados no MAME4droid):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de
 *    variaveis 0x0100-0x01FF reinicializada na partida,
 *    placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da ROM
 *    NAO encadeada; tick proprio de 368 Hz.
 *  - Duas versoes do mesmo fonte (-DVIDEO_RG6=0/1), mesma
 *    logica e mesmas coordenadas logicas 128x192:
 *    COLORIDA em CG6 (128x192, 4 cores, porta 0x80 = 0x98,
 *    CSS=0 verde/amarelo/azul/vermelho; sem preto no CG6, o
 *    ceu e azul e o solo e verde macico) e FIEL
 *    MONOCROMATICA em RG6 (256x192, branco sobre preto,
 *    porta 0x80 = 0x9E, CSS=1), como no ZX81: cada pixel
 *    logico vira 2 pixels RG6 e o solo/teto sao contorno
 *    branco com hachura, para tanque e foguete nao sumirem
 *    num macico branco.
 *  - Rolagem incremental em passos de 4 px (1 byte de VRAM,
 *    como a rolagem por caractere do ZX81): a faixa de jogo
 *    desloca 1 byte para a esquerda em assembly e so a
 *    coluna nova da direita e desenhada. Entidades sao
 *    apagadas restaurando o terreno atras da caixa e
 *    redesenhadas nas suas caixas; nada de apagar a tela.
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura.
 *    Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esq=Y, dir=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick (o botao unico atira E solta bomba,
 *    com cadencias proprias); M/espaco = teclado (Q/A sobe/
 *    desce, O/P lados, M atira, espaco solta a bomba).
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16
#define MOVE_BOMB  32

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

#define HUD_H       20          /* placar + barra de combustivel */
#define BOT_Y       184         /* faixa inferior: secao */
#define SHIP_W      12
#define SHIP_H      7
#define MAX_OBJ     10
#define MAX_BULLET  3
#define MAX_BOMB    2
#define SECTION_COLS 100        /* colunas de 4 px por secao */
#define FASE_COLS   520         /* 5 secoes + trecho da base */

#if VIDEO_RG6
/* RG6: coordenadas logicas 128x192, cada pixel logico = 2 px
 * RG6 (256x192); cor COL_BLUE = preto, qualquer outra = branco */
static void plot(int x, int y, unsigned char c)
{
    unsigned char *p;
    unsigned char m;
    if (x < 0 || x >= 128 || y < 0 || y >= 192)
        return;
    p = (unsigned char *)(0x8000 + y * 32 + (x >> 2));
    m = (unsigned char)(3 << (6 - (x & 3) * 2));
    if (c == COL_BLUE)
        *p &= (unsigned char)~m;
    else
        *p |= m;
}

#else
static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);

/* plot/rect/rect_fast em assembly, reaproveitados do Freeway v2 */
#asm
_plot:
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

#endasm
#endif
static void rect_fast(int x, int y, int w, int h, unsigned char c);
/* rect_fast em assembly serve as duas versoes: as mascaras de
 * byte sao as mesmas; muda so o padrao (CG6: cor repetida;
 * RG6: branco $FF, preto $00 para COL_BLUE) */
#if VIDEO_RG6
#asm
rect_set_pat:
    cp 2
    jr z,rect_pat_black
    ld a,$FF
    jr rect_pat_done
rect_pat_black:
    xor a
rect_pat_done:
    ld (rect_pat),a
    ret
#endasm
#else
#asm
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
#endasm
#endif
#asm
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

_rect_fast:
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
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {                      /* espaco */
        input |= MOVE_BOMB;
        input_fire_key = 1;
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
static unsigned char sfx_kind; /*1 tiro 2 bomba 3 explosao 4 morte
    5 combustivel 6 fase/base 7 foguete 8 alerta combustivel
    9 vida extra*/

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

static const unsigned char sfx_len[10] =
    {0, 6, 14, 20, 44, 30, 40, 16, 8, 48};
static const int sfx_base[10] =
    {0, 150, 420, 500, 574, 320, 191, 300, 90, 255};
static const signed char sfx_step[10] =
    {0, -18, 22, 0, -11, -6, 4, -12, 0, 4};

static void sfx_start(int kind)
{
    /* explosao/morte nao sao cortadas pelo tiro */
    if (sfx_frames > 0 && (sfx_kind == 3 || sfx_kind == 4) &&
        kind == 1)
        return;
    sfx_kind = (unsigned char)kind;
    sfx_frames = sfx_len[kind];
}

static void sfx_tick(int dt)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames = (unsigned char)(sfx_frames - dt);
    if ((signed char)sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
        sfx_frames = 0;
    } else {
        ay_tone(0, sfx_base[sfx_kind] +
                   sfx_step[sfx_kind] * sfx_frames, 11);
        if (sfx_kind == 3 || sfx_kind == 4 || sfx_kind == 7)
            ay_noise(8, sfx_kind == 3 ? 13 : 8);
    }
}

/* ---------------- estado exposto (smoke le pelo .map) -------- */
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int player_x, player_y;
unsigned int score;
int lives;
int fase;
int fuel;                       /* 0..100 */
int scroll_col;                 /* coluna do mundo na borda esq. */
int section;                    /* 0..4 */
int kills;
int shots_fired;
int bombs_dropped;
int tanks_hit;
int rockets_launched;
int fuel_deaths;
int bases_hit;
/* objetos: tipo 1 foguete 2 tanque 3 OVNI 4 meteoro 5 base;
 * estado 0 fora 1 ativo 2 explodindo 3 foguete decolado */
int obj_x[MAX_OBJ], obj_y[MAX_OBJ];
unsigned char obj_type[MAX_OBJ];
unsigned char obj_state[MAX_OBJ];
int bullet_x[MAX_BULLET], bullet_y[MAX_BULLET];
unsigned char bullet_on[MAX_BULLET];
int bomb_x[MAX_BOMB], bomb_y[MAX_BOMB];
unsigned char bomb_on[MAX_BOMB];

static unsigned int hi_score;
static unsigned int rng_state;
static unsigned char frame_no;
unsigned char invuln;   /* exposto p/ smoke */
static unsigned char banner_frames;
static int next_extra;
static signed char obj_vy[MAX_OBJ];
static unsigned char obj_timer[MAX_OBJ];
static signed char bomb_vx[MAX_BOMB], bomb_vy[MAX_BOMB];
static unsigned char fire_cd, bomb_cd;
static unsigned char fuel_tick;
static unsigned char scroll_tick;
static int drawn_section;
static unsigned char base_spawned;
static unsigned char low_fuel_beep;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static const unsigned char obj_w_tab[6] = {0, 5, 9, 11, 5, 18};
static const unsigned char obj_h_tab[6] = {0, 11, 7, 6, 5, 12};

/* ---------------- terreno: perfil por coluna do mundo --------
 * Coluna = 4 px. Cinco secoes de SECTION_COLS colunas:
 * 0 montanhas (foguetes), 1 OVNIs, 2 meteoros, 3 cidade
 * (predios em degraus, muitos tanques), 4 caverna (teto que
 * desce e solo que sobe: o estreitamento), com a base no
 * trecho final. Perfil deterministico: a mesma coluna tem
 * sempre o mesmo solo/teto, entao apagar restaurando o
 * terreno e exato. */
static const unsigned char hill_pat[32] = {
    0, 4, 8, 12, 16, 20, 24, 28, 32, 34, 36, 34, 32, 28, 24, 20,
    16, 12, 9, 12, 16, 20, 24, 28, 31, 32, 28, 22, 16, 10, 5, 2
};
static const unsigned char cave_pat[32] = {
    0, 3, 6, 9, 12, 15, 18, 20, 22, 20, 18, 15, 12, 9, 6, 3,
    5, 8, 11, 14, 17, 20, 22, 24, 21, 18, 14, 10, 7, 4, 2, 0
};

static int section_of(int wcol)
{
    if (wcol < SECTION_COLS) return 0;
    if (wcol < SECTION_COLS * 2) return 1;
    if (wcol < SECTION_COLS * 3) return 2;
    if (wcol < SECTION_COLS * 4) return 3;
    return 4;
}

static int hash_col(int n)
{
    unsigned int h = (unsigned int)n * 25173U + 13849U;
    h = h * 25173U + 13849U;
    return (int)((h >> 8) & 0xFF);
}

/* y da superficie do solo na coluna (solo ocupa y..BOT_Y-1) */
static int ground_top(int wcol)
{
    int s = section_of(wcol);
    if (s == 0)
        return 154 - hill_pat[wcol & 31];
    if (s == 1)
        return 164 - (hill_pat[wcol & 31] >> 2);
    if (s == 2)
        return 150 - hill_pat[(wcol + 11) & 31];
    if (s == 3) {               /* cidade: predio a cada 4 col */
        int hh = hash_col(wcol >> 2);
        int h = 24 + ((hh >> 2) & 3) * 8 + (hh & 1) * 4;
        return BOT_Y - h;
    }
    return 162 - (cave_pat[wcol & 31] >> 1);    /* caverna */
}

/* y da face inferior do teto (teto ocupa HUD_H..y-1);
 * fora da caverna nao ha teto: devolve HUD_H */
static int ceil_bot(int wcol)
{
    if (section_of(wcol) != 4)
        return HUD_H;
    return 54 + cave_pat[(wcol + 16) & 31];
}

/* perfil das 32 colunas de tela, atualizado na rolagem:
 * apagar/colidir le daqui, sem recalcular o perfil */
static unsigned char prof_gt[32];
static unsigned char prof_cb[32];
static unsigned char prof_sec[32];

static void prof_compute(int cx)
{
    prof_gt[cx] = (unsigned char)ground_top(scroll_col + cx);
    prof_cb[cx] = (unsigned char)ceil_bot(scroll_col + cx);
    prof_sec[cx] = (unsigned char)section_of(scroll_col + cx);
}

/* desenha o trecho y0..y1 (inclusivo) da coluna de tela cx
 * (0..31): teto, ceu e solo */
static void draw_terrain_col(int cx, int y0, int y1, int sky_done)
{
    int x, gt, cb, a, b;
    int wcol = scroll_col + cx;
    if (cx < 0 || cx > 31)
        return;
    if (y0 < HUD_H) y0 = HUD_H;
    if (y1 >= BOT_Y) y1 = BOT_Y - 1;
    if (y1 < y0)
        return;
    x = cx * 4;
    gt = prof_gt[cx];
    cb = prof_cb[cx];
    /* teto */
    a = y0;
    b = y1 < cb - 1 ? y1 : cb - 1;
    if (b >= a) {
#if VIDEO_RG6
        rect_fast(x, a, 4, b - a + 1, COL_BLUE);
        if (b >= cb - 2)
            rect_fast(x, cb - 2 > a ? cb - 2 : a, 4,
                      b - (cb - 2 > a ? cb - 2 : a) + 1, COL_YELLOW);
        /* hachura do teto */
        {
            int y, ph = (a + wcol) % 6;
            for (y = ph == 0 ? a : a + 6 - ph; y <= b - 2; y += 6)
                rect_fast(x + ((y + wcol) & 1) * 2,
                          y, 2, 1, COL_YELLOW);
        }
#else
        rect_fast(x, a, 4, b - a + 1, COL_GREEN);
        if (b >= cb - 2)
            rect_fast(x, cb - 2 > a ? cb - 2 : a, 4,
                      b - (cb - 2 > a ? cb - 2 : a) + 1, COL_RED);
#endif
    }
    /* ceu */
    if (!sky_done) {
        a = y0 > cb ? y0 : cb;
        b = y1 < gt - 1 ? y1 : gt - 1;
        if (b >= a)
            rect_fast(x, a, 4, b - a + 1, COL_BLUE);
    }
    /* solo */
    a = y0 > gt ? y0 : gt;
    b = y1;
    if (b >= a) {
#if VIDEO_RG6
        rect_fast(x, a, 4, b - a + 1, COL_BLUE);
        if (a <= gt + 1)
            rect_fast(x, a, 4, (gt + 1 < b ? gt + 1 : b) - a + 1,
                      COL_YELLOW);
        {
            int y, ph = (a + wcol) % 6;
            for (y = ph == 0 ? a : a + 6 - ph; y <= b; y += 6)
                if (y > gt + 1)
                    rect_fast(x + ((y + wcol) & 1) * 2,
                              y, 2, 1, COL_YELLOW);
        }
#else
        rect_fast(x, a, 4, b - a + 1, COL_GREEN);
        if (a <= gt + 1)
            rect_fast(x, a, 4, (gt + 1 < b ? gt + 1 : b) - a + 1,
                      COL_YELLOW);
        if (prof_sec[cx] == 3) {
            /* janelas dos predios da cidade */
            int y;
            for (y = a + ((8 - ((a + wcol) & 7)) & 7); y <= b; y += 8)
                if (y > gt + 3)
                    rect_fast(x + 1, y, 2, 2, COL_YELLOW);
        }
#endif
    }
}

/* restaura o terreno atras de uma caixa (apagar entidade) */
static void restore_terrain(int x, int y, int w, int h)
{
    int cx0 = x >> 2, cx1 = (x + w - 1) >> 2, cx;
    int sky = 1;
    if (x < 0) cx0 = 0;
    if (cx1 > 31) cx1 = 31;
    for (cx = cx0; cx <= cx1; cx++)
        if (y + h > prof_gt[cx] || y < prof_cb[cx])
            sky = 0;
    rect_fast(x, y, w, h, COL_BLUE);
    if (sky)
        return;
    for (cx = cx0; cx <= cx1; cx++)
        draw_terrain_col(cx, y, y + h - 1, 1);
}

static void draw_scene(void)
{
    int cx;
    for (cx = 0; cx < 32; cx++) {
        prof_compute(cx);
        draw_terrain_col(cx, HUD_H, BOT_Y - 1, 0);
    }
    drawn_section = -1;         /* faixa inferior redesenha */
}

/* desloca a faixa de jogo 1 byte (4 px) para a esquerda e
 * desenha a coluna nova da direita */
#asm
_scroll_left:
    ld hl,$8000+20*32+1
    ld de,$8000+20*32
    ld bc,164*32-1      ; faixa HUD_H..BOT_Y-1 inteira
    ldir
    ret
#endasm
extern void scroll_left(void);


/* ---------------- HUD e faixa inferior ---------------- */
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10 > 255 ? 255 : score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 10 > 255 ? 255 : hi_score / 10);
}

static int hud_score;
static unsigned char hud_lives, hud_fase;
static int hud_fuel;

static void draw_hud(int force)
{
    int i;
    if (force) {
        rect_fast(0, 0, 128, HUD_H, COL_BLUE);
        rect_fast(0, HUD_H - 1, 128, 1, COL_GREEN);
        draw_text(2, 2, "PONTOS", COL_GREEN, 1);
        draw_text(66, 2, "FASE", COL_GREEN, 1);
        draw_text(98, 2, "VIDAS", COL_GREEN, 1);
        draw_text(2, 11, "COMB", COL_GREEN, 1);
        rect_fast(20, 11, 44, 5, COL_GREEN);
        hud_score = -1;
        hud_lives = hud_fase = 255;
        hud_fuel = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(28, 2, 24, 5, COL_BLUE);
        draw_num(28, 2, score, 6, COL_YELLOW);
        mirror_score();
    }
    if ((unsigned char)fase != hud_fase) {
        hud_fase = (unsigned char)fase;
        rect_fast(84, 2, 8, 5, COL_BLUE);
        draw_num(84, 2, (unsigned int)fase, 2, COL_YELLOW);
    }
    if ((unsigned char)lives != hud_lives) {
        hud_lives = (unsigned char)lives;
        rect_fast(98, 8, 28, 5, COL_BLUE);
        for (i = 0; i < lives - 1 && i < 5; i++) {
            rect_fast(98 + i * 6, 8, 4, 2, COL_YELLOW);
            rect_fast(98 + i * 6, 10, 4, 2, COL_RED);
        }
    }
    if (fuel != hud_fuel) {
        int w;
        hud_fuel = fuel;
        w = fuel * 42 / 100;
        rect_fast(21, 12, 42, 3, COL_BLUE);
        if (w > 0)
            rect_fast(21, 12, w, 3,
                      fuel <= 25 ? COL_RED : COL_YELLOW);
        rect_fast(66, 11, 24, 5, COL_BLUE);
        if (fuel <= 25 && ((frame_no >> 3) & 1))
            draw_text(66, 11, "COMB!", COL_RED, 1);
    }
}

static const char *section_names[5] = {
    "MONTANHAS", "OVNIS", "METEOROS", "CIDADE", "CAVERNA"
};

static void draw_bottom(void)
{
    int i, prog;
    if (section == drawn_section)
        return;
    drawn_section = section;
    rect_fast(0, BOT_Y, 128, 192 - BOT_Y, COL_BLUE);
    draw_text(2, BOT_Y + 1, section_names[section], COL_GREEN, 1);
    /* progresso da fase: 5 marcas de secao */
    for (i = 0; i < 5; i++)
        rect_fast(88 + i * 8, BOT_Y + 1, 6, 3,
                  i <= section ? COL_YELLOW : COL_GREEN);
    prog = scroll_col % SECTION_COLS;
    (void)prog;
}

/* ---------------- desenho das entidades ---------------- */
static void draw_ship(int x, int y)
{
    /* chama do motor, tremulando */
    rect_fast(x - 3, y + 3, 3, 1,
              (frame_no & 2) ? COL_RED : COL_YELLOW);
    rect_fast(x, y, 3, 7, COL_RED);             /* leme */
    rect_fast(x + 1, y + 2, 9, 3, COL_YELLOW);  /* fuselagem */
    rect_fast(x + 4, y + 1, 4, 1, COL_GREEN);   /* cabine */
    rect_fast(x + 10, y + 3, 2, 1, COL_RED);    /* nariz */
}

static void draw_obj(int x, int y, int t, int state, int timer)
{
    if (state == 2) {                           /* explosao */
        int r = 8 - timer / 2;
        if (r < 1) r = 1;
        rect_fast(x + obj_w_tab[t] / 2 - r, y + obj_h_tab[t] / 2 - 1,
                  r * 2, 2, COL_YELLOW);
        rect_fast(x + obj_w_tab[t] / 2 - 1, y + obj_h_tab[t] / 2 - r / 2,
                  2, r, COL_RED);
        return;
    }
    if (t == 1) {                               /* foguete */
        rect_fast(x + 2, y, 1, 3, COL_YELLOW);
        rect_fast(x + 1, y + 3, 3, 6, COL_RED);
        rect_fast(x, y + 8, 5, 3, COL_YELLOW);  /* aletas */
        if (state == 3)                         /* decolado: chama */
            rect_fast(x + 2, y + 11, 1, 3,
                      (frame_no & 2) ? COL_RED : COL_YELLOW);
    } else if (t == 2) {                        /* tanque */
        rect_fast(x, y + 2, 9, 5, COL_RED);
        rect_fast(x + 1, y, 7, 2, COL_YELLOW);
        rect_fast(x + 3, y + 3, 3, 3, COL_YELLOW);
    } else if (t == 3) {                        /* OVNI */
        rect_fast(x + 3, y, 5, 2, COL_GREEN);
        rect_fast(x, y + 2, 11, 2, COL_YELLOW);
        rect_fast(x + 2, y + 4, 7, 2, COL_RED);
    } else if (t == 4) {                        /* meteoro */
        rect_fast(x + 3, y, 2, 2, COL_RED);
        rect_fast(x, y + 2, 4, 3, COL_YELLOW);
    } else {                                    /* base */
        rect_fast(x + 8, y, 1, 4, COL_YELLOW);  /* antena */
        rect_fast(x + 4, y + 4, 10, 3, COL_GREEN);
        rect_fast(x, y + 7, 18, 5, COL_RED);
        rect_fast(x + 7, y + 8, 4, 4, COL_BLUE);
    }
}

static void erase_entities(int all)
{
    int i;
    int *xp = obj_x, *yp = obj_y;
    unsigned char *tp = obj_type, *sp = obj_state;
    for (i = 0; i < MAX_OBJ; i++, xp++, yp++, tp++, sp++)
        if (*sp != 0 && (all || *sp != 1 ||
                         (*tp != 1 && *tp != 2 && *tp != 5)))
            restore_terrain(*xp - 2, *yp - 2,
                            obj_w_tab[*tp] + 4,
                            obj_h_tab[*tp] + 6);
    for (i = 0; i < MAX_BULLET; i++)
        if (bullet_on[i])
            restore_terrain(bullet_x[i], bullet_y[i], 5, 2);
    for (i = 0; i < MAX_BOMB; i++)
        if (bomb_on[i])
            restore_terrain(bomb_x[i] - 1, bomb_y[i] - 1, 5, 6);
    restore_terrain(player_x - 4, player_y - 1, SHIP_W + 6,
                    SHIP_H + 2);
}

static void draw_entities(int all)
{
    int i;
    int *xp = obj_x, *yp = obj_y;
    unsigned char *tp = obj_type, *sp = obj_state, *tmp = obj_timer;
    for (i = 0; i < MAX_OBJ; i++, xp++, yp++, tp++, sp++, tmp++)
        if (*sp != 0 && (all || *sp != 1 ||
                         (*tp != 1 && *tp != 2 && *tp != 5)))
            draw_obj(*xp, *yp, *tp, *sp, *tmp);
    for (i = 0; i < MAX_BULLET; i++)
        if (bullet_on[i])
            rect_fast(bullet_x[i], bullet_y[i], 4, 1, COL_YELLOW);
    for (i = 0; i < MAX_BOMB; i++)
        if (bomb_on[i])
            rect_fast(bomb_x[i], bomb_y[i], 3, 3, COL_YELLOW);
    if (!(invuln > 0 && ((frame_no >> 2) & 1)))
        draw_ship(player_x, player_y);
}

/* ---------------- regras ---------------- */
static void add_score(int points)
{
    score += (unsigned int)points;
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {
        next_extra += 10000;
        if (lives < 6) {
            lives++;
            sfx_start(9);               /* vida extra */
        }
    }
}

static int free_obj(void)
{
    int i;
    for (i = 0; i < MAX_OBJ; i++)
        if (obj_state[i] == 0)
            return i;
    return -1;
}

static void spawn_obj(int t, int x, int y)
{
    int i = free_obj();
    if (i < 0)
        return;
    obj_type[i] = (unsigned char)t;
    obj_state[i] = 1;
    obj_x[i] = x;
    obj_y[i] = y;
    obj_vy[i] = 0;
    obj_timer[i] = 0;
}

/* chamado a cada coluna nova que entra pela direita */
static void spawn_for_column(int wcol)
{
    int s = section_of(wcol);
    int gt = ground_top(wcol);
    int r = (int)rng();
    /* base no trecho final da caverna */
    if (s == 4 && !base_spawned && wcol >= FASE_COLS - 24) {
        base_spawned = 1;
        spawn_obj(5, 124, gt - 12);
        return;
    }
    /* tanque de combustivel em ritmo regular (mais na cidade) */
    if ((wcol % 26) == 13 || (s == 3 && (wcol % 13) == 6)) {
        spawn_obj(2, 124, gt - 7);
        return;
    }
    if (s == 0 || s == 3) {             /* foguetes no solo */
        if (r < 34 + fase * 5)
            spawn_obj(1, 125, gt - 11);
    } else if (s == 1) {                /* OVNIs */
        if (r < 42 + fase * 5)
            spawn_obj(3, 124, HUD_H + 12 + (int)(rng() % 60));
    } else if (s == 2) {                /* meteoros + foguete */
        if (r < 44 + fase * 5)
            spawn_obj(4, 124, HUD_H + 4 + (int)(rng() % 40));
        else if (r > 235)
            spawn_obj(1, 125, gt - 11);
    } else {                            /* caverna: foguetes */
        if (r < 32 + fase * 5 && gt - 11 > ceil_bot(wcol) + 18)
            spawn_obj(1, 125, gt - 11);
    }
}

static void kill_obj(int i, int by_player)
{
    int t = obj_type[i];
    obj_state[i] = 2;                   /* explode */
    obj_timer[i] = 12;
    if (by_player)
        kills++;
    if (by_player) {
        if (t == 1) add_score(50);
        else if (t == 2) {
            add_score(150);
            tanks_hit++;
            fuel += 24;
            if (fuel > 100) fuel = 100;
            sfx_start(5);               /* reabasteceu */
            return;
        } else if (t == 3) add_score(100);
        else if (t == 4) add_score(100);
        else {
            add_score(800);
            bases_hit++;
            sfx_start(6);
            return;
        }
    }
    sfx_start(3);
}

static int ship_terrain_hit(void)
{
    int c0 = player_x >> 2;
    int c1 = (player_x + SHIP_W - 1) >> 2;
    int c;
    for (c = c0; c <= c1; c++) {
        if (player_y + SHIP_H > prof_gt[c])
            return 1;
        if (player_y < prof_cb[c])
            return 1;
    }
    return 0;
}

static void clear_entities(void)
{
    memset(obj_state, 0, MAX_OBJ);
    memset(bullet_on, 0, MAX_BULLET);
    memset(bomb_on, 0, MAX_BOMB);
}

static void respawn_ship(void)
{
    int c = scroll_col + 6;
    int top = ceil_bot(c), bot = ground_top(c);
    player_x = 24;
    player_y = (top + bot) / 2 - 3;
    if (player_y < HUD_H + 2) player_y = HUD_H + 2;
    fuel = 100;
    invuln = 90;
    clear_entities();
    draw_scene();
    draw_hud(1);
    drawn_section = -1;
    draw_bottom();
}

/* devolve 1 se a nave morreu neste passo */
static int update_step(int input)
{
    static unsigned int step_no;
    int i, j;
    step_no++;
    section = section_of(scroll_col + 16);

    /* nave */
    if (input & MOVE_LEFT) player_x -= 2;
    if (input & MOVE_RIGHT) player_x += 2;
    if (input & MOVE_UP) player_y -= 2;
    if (input & MOVE_DOWN) player_y += 2;
    if (player_x < 4) player_x = 4;
    if (player_x > 72) player_x = 72;
    if (player_y < HUD_H + 1) player_y = HUD_H + 1;
    if (player_y > BOT_Y - SHIP_H) player_y = BOT_Y - SHIP_H;

    if (fire_cd > 0) fire_cd--;
    if (bomb_cd > 0) bomb_cd--;
    if ((input & MOVE_FIRE) && fire_cd == 0) {
        for (i = 0; i < MAX_BULLET; i++)
            if (!bullet_on[i]) {
                bullet_on[i] = 1;
                bullet_x[i] = player_x + SHIP_W;
                bullet_y[i] = player_y + 3;
                shots_fired++;
                fire_cd = 7;
                sfx_start(1);
                break;
            }
    }
    /* teclado: espaco solta a bomba; joystick: o botao unico
     * atira e solta bomba, cada um na sua cadencia */
    if (((input & MOVE_BOMB) ||
         (control_joystick_mode && (input & MOVE_FIRE))) &&
        bomb_cd == 0) {
        for (i = 0; i < MAX_BOMB; i++)
            if (!bomb_on[i]) {
                bomb_on[i] = 1;
                bomb_x[i] = player_x + 5;
                bomb_y[i] = player_y + SHIP_H;
                bomb_vx[i] = 3;
                bomb_vy[i] = 1;
                bombs_dropped++;
                bomb_cd = 16;
                sfx_start(2);
                break;
            }
    }

    /* rolagem: 4 px a cada poucos passos, mais rapida nas
     * fases seguintes */
    scroll_tick++;
    if (scroll_tick >= (fase >= 3 ? 3 : 4)) {
        scroll_tick = 0;
        scroll_col++;
        scroll_left();
        memmove(prof_gt, prof_gt + 1, 31);
        memmove(prof_cb, prof_cb + 1, 31);
        memmove(prof_sec, prof_sec + 1, 31);
        prof_compute(31);
        draw_terrain_col(31, HUD_H, BOT_Y - 1, 0);
        {
            int *xp = obj_x;
            unsigned char *sp = obj_state;
            for (i = 0; i < MAX_OBJ; i++, xp++, sp++)
                if (*sp != 0)
                    *xp -= 4;
        }
        spawn_for_column(scroll_col + 31);
        section = section_of(scroll_col + 16);
    }

    /* combustivel esgota; tanque destruido reabastece */
    fuel_tick++;
    if (fuel_tick >= (fase >= 6 ? 9 : 15 - fase)) {
        fuel_tick = 0;
        if (fuel > 0)
            fuel--;
        if (fuel <= 25 && fuel > 0) {
            low_fuel_beep++;
            if (low_fuel_beep >= 3) {
                low_fuel_beep = 0;
                sfx_start(8);
            }
        }
    }
    if (fuel <= 0) {
        fuel_deaths++;
        return 1;
    }

    /* objetos (ponteiros: indexar array em C sai caro) */
    {
        int *xp = obj_x, *yp = obj_y;
        unsigned char *tp = obj_type, *sp = obj_state;
        unsigned char *tmp = obj_timer;
        for (i = 0; i < MAX_OBJ; i++, xp++, yp++, tp++, sp++, tmp++) {
            int t, dx;
            if (*sp == 0)
                continue;
            t = *tp;
            if (*sp == 2) {             /* explodindo */
                if (--*tmp == 0)
                    *sp = 0;
                continue;
            }
            if (t == 3) {               /* OVNI: avanca e ondula */
                *xp -= 1;
                (*tmp)++;
                if ((*tmp & 7) == 0)
                    *yp += ((*tmp >> 3) & 1) ? 2 : -2;
            } else if (t == 4) {        /* meteoro: diagonal */
                *xp -= 2;
                *yp += 1;
            } else if (t == 1 && *sp == 3) {
                *yp -= 3;               /* foguete decolado */
                if (*yp < prof_cb[(*xp >> 2) & 31])
                    kill_obj(i, 0);
            } else if (t == 1) {        /* foguete no solo */
                dx = *xp - player_x;
                if (dx > 0 && dx < 52 && player_y < *yp) {
                    (*tmp)++;
                    if (*tmp > 16) {
                        *sp = 3;
                        rockets_launched++;
                        sfx_start(7);
                    }
                }
            }
            if (*xp + obj_w_tab[t] < 0 || *yp > BOT_Y ||
                *yp + obj_h_tab[t] < HUD_H)
                *sp = 0;
        }
    }

    /* tiros */
    for (i = 0; i < MAX_BULLET; i++)
        if (bullet_on[i]) {
            int c;
            bullet_x[i] += 6;
            c = (bullet_x[i] >> 2) & 31;
            if (bullet_x[i] > 124 ||
                bullet_y[i] >= prof_gt[c] ||
                bullet_y[i] < prof_cb[c])
                bullet_on[i] = 0;
        }

    /* bombas: caem para a frente, com gravidade */
    for (i = 0; i < MAX_BOMB; i++)
        if (bomb_on[i]) {
            int c, boom = 0;
            int bx, by;
            int *xp = obj_x, *yp = obj_y;
            unsigned char *tp = obj_type, *sp = obj_state;
            if ((step_no & 7) == 0 && bomb_vy[i] < 5)
                bomb_vy[i]++;
            bomb_x[i] += bomb_vx[i];
            bomb_y[i] += bomb_vy[i];
            bx = bomb_x[i];
            by = bomb_y[i];
            c = ((bx + 1) >> 2) & 31;
            if (bx > 126 || by + 4 >= prof_gt[c] || by < prof_cb[c])
                boom = 1;
            for (j = 0; j < MAX_OBJ; j++, xp++, yp++, tp++, sp++)
                if (*sp == 1 || *sp == 3) {
                    /* acerto direto, ou respingo ao explodir
                     * no solo perto do alvo */
                    if (bx + 3 > *xp &&
                        bx < *xp + obj_w_tab[*tp] &&
                        by + 4 > *yp &&
                        by < *yp + obj_h_tab[*tp]) {
                        kill_obj(j, 1);
                        boom = 1;
                    } else if (boom &&
                        bx + 3 > *xp - 4 &&
                        bx < *xp + obj_w_tab[*tp] + 4 &&
                        by + 4 > *yp - 3 &&
                        by < *yp + obj_h_tab[*tp] + 3)
                        kill_obj(j, 1);
                }
            if (boom) {
                bomb_on[i] = 0;
                sfx_start(3);
            }
        }

    /* tiro x objetos */
    for (i = 0; i < MAX_BULLET; i++)
        if (bullet_on[i]) {
            int bx = bullet_x[i], by = bullet_y[i];
            int *xp = obj_x, *yp = obj_y;
            unsigned char *tp = obj_type, *sp = obj_state;
            for (j = 0; j < MAX_OBJ; j++, xp++, yp++, tp++, sp++)
                if (*sp == 1 || *sp == 3) {
                    if (bx + 4 > *xp &&
                        bx < *xp + obj_w_tab[*tp] &&
                        by >= *yp &&
                        by < *yp + obj_h_tab[*tp]) {
                        bullet_on[i] = 0;
                        kill_obj(j, 1);
                        break;
                    }
                }
        }

    if (invuln > 0)
        return 0;
    /* nave x objetos e x terreno */
    {
        int *xp = obj_x, *yp = obj_y;
        unsigned char *tp = obj_type, *sp = obj_state;
        for (i = 0; i < MAX_OBJ; i++, xp++, yp++, tp++, sp++)
            if (*sp == 1 || *sp == 3) {
                if (player_x + SHIP_W - 2 > *xp &&
                    player_x + 2 < *xp + obj_w_tab[*tp] &&
                    player_y + SHIP_H - 1 > *yp &&
                    player_y + 1 < *yp + obj_h_tab[*tp])
                    return 1;
            }
    }
    if (ship_terrain_hit())
        return 1;
    return 0;
}

static void death_animation(void)
{
    int i;
    sfx_start(4);
    for (i = 0; i < 24; i++) {
        int r = i < 8 ? i + 1 : 16 - i / 2;
        int cx = player_x + 6, cy = player_y + 3;
        erase_entities(1);
        draw_entities(1);
        restore_terrain(player_x - 4, player_y - 1,
                        SHIP_W + 6, SHIP_H + 2);
        rect_fast(cx - r, cy - 1, r * 2, 2, COL_YELLOW);
        rect_fast(cx - 1, cy - r / 2, 2, r, COL_RED);
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static void start_fase(void)
{
    scroll_col = 0;
    section = 0;
    base_spawned = 0;
    scroll_tick = 0;
    fuel = 100;
    clear_entities();
    respawn_ship();
    banner_frames = 24;
}

static int play_game(void)
{
    unsigned int last_ticks = ticks;

    score = 0;
    lives = 3;
    fase = 1;
    kills = 0;
    shots_fired = 0;
    bombs_dropped = 0;
    tanks_hit = 0;
    rockets_launched = 0;
    fuel_deaths = 0;
    bases_hit = 0;
    next_extra = 10000;
    fire_cd = bomb_cd = 0;
    fuel_tick = 0;
    low_fuel_beep = 0;
    rng_state = (unsigned int)(ticks * 977U + 12345U);
    start_fase();

    while (lives > 0) {
        int input, dt, step, dead = 0;
        unsigned int now = ticks;
        dt = (int)((now - last_ticks) / 12U);
        if (dt < 1) dt = 1;
        if (dt > 3) {
            dt = 3;
            last_ticks = now;
        } else {
            last_ticks += (unsigned int)dt * 12U;
        }
        frame_no++;

        input = read_input();
        {
            int will_scroll =
                scroll_tick + dt >= (fase >= 3 ? 3 : 4);
            erase_entities(will_scroll);

            if (banner_frames > 0) {
                banner_frames--;
                draw_entities(0);
                if (banner_frames == 23) {
                    draw_text(38, 60, "FASE", COL_YELLOW, 2);
                    draw_num(74, 63, (unsigned int)fase, 2,
                             COL_YELLOW);
                }
                if (banner_frames == 0)
                    draw_scene();
                sfx_tick(dt);
                frame_wait();
                continue;
            }

            for (step = 0; step < dt && !dead; step++) {
                dead = update_step(input);
                if (invuln > 0)
                    invuln--;
            }

            if (dead) {
                lives--;
                draw_entities(1);
                draw_hud(0);
                death_animation();
                if (lives <= 0)
                    return 0;
                respawn_ship();
                last_ticks = ticks;
                continue;
            }

            if (scroll_col >= FASE_COLS) {  /* passou a base */
                fase++;
                sfx_start(6);
                start_fase();
                last_ticks = ticks;
                continue;
            }

            draw_entities(will_scroll);
        }
        draw_bottom();
        if (fuel <= 25)
            hud_fuel = -1;              /* pisca o alerta */
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
    return 0;
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_title(void)
{
    fase = 1;
    score = 0;
    lives = 3;
    fuel = 100;
    scroll_col = 0;
    section = 0;
    clear_entities();
    player_x = 24;
    player_y = 96;
    invuln = 0;
    draw_scene();
    rect_fast(0, 0, 128, HUD_H, COL_BLUE);
    rect_fast(0, BOT_Y, 128, 192 - BOT_Y, COL_BLUE);
    draw_text_c(26, "QS SCRAMBLE", COL_RED, 2);
    draw_text_c(24, "QS SCRAMBLE", COL_YELLOW, 2);
    draw_text_c(38, "MC-1000", COL_GREEN, 2);
    spawn_obj(2, 88, ground_top(22) - 7);
    spawn_obj(1, 104, ground_top(26) - 11);
    draw_entities(1);
    draw_text_c(58, "Q A SOBE DESCE  O P LADOS", COL_GREEN, 1);
    draw_text_c(66, "M ATIRA  ESPACO BOMBA", COL_GREEN, 1);
    draw_text_c(74, "DESTRUA TANQUES P COMB", COL_GREEN, 1);
    draw_text_c(80, "MARCELO COELHO SILVA", COL_YELLOW, 1);
    draw_text_c(88, "OAB-ES 28266", COL_YELLOW, 1);
    if (hi_score > 0) {
        draw_text(30, 6, "RECORDE", COL_GREEN, 1);
        draw_num(62, 6, hi_score, 6, COL_YELLOW);
    }
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 0;
    draw_title();
    for (;;) {
        input = read_input();
        if ((input & (MOVE_FIRE | MOVE_BOMB)) &&
            !(prev & (MOVE_FIRE | MOVE_BOMB))) {
            control_joystick_mode = input_fire_joy && !input_fire_key;
            return;
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
            restore_terrain(8, 107, 112, 8);
            if ((frame_no >> 4) & 1)
                draw_text_c(108, "M TECLADO - FOGO JOYSTICK",
                            COL_YELLOW, 1);
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 2;
    erase_entities(1);
    rect_fast(14, 52, 100, 84, COL_GREEN);
    rect_fast(16, 54, 96, 80, COL_BLUE);
    draw_text_c(64, "FIM DE JOGO", COL_RED, 2);
    draw_text_c(62, "FIM DE JOGO", COL_YELLOW, 2);
    draw_text(30, 86, "PONTOS", COL_GREEN, 1);
    draw_num(58, 86, score, 6, COL_YELLOW);
    draw_text(30, 96, "ABATES", COL_GREEN, 1);
    draw_num(58, 96, (unsigned int)kills, 3, COL_YELLOW);
    draw_text(30, 106, "RECORDE", COL_GREEN, 1);
    draw_num(62, 106, hi_score, 6, COL_YELLOW);
    draw_text_c(120, "FOGO VOLTA", COL_GREEN, 1);
    for (;;) {
        input = read_input();
        if ((input & (MOVE_FIRE | MOVE_BOMB)) &&
            !(prev & (MOVE_FIRE | MOVE_BOMB)))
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
