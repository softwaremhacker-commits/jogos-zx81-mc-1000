/*
 * SPACE RAIDERS MC-1000 - conversao para o CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do Space Raiders
 * (Psion/Sinclair, 1981, clone de Space Invaders para o
 * Sinclair ZX81): formacao de invasores que marcha de um
 * lado para o outro descendo e ACELERANDO conforme e
 * abatida, escudos que se desgastam tiro a tiro, nave-mae
 * de bonus cruzando o topo, UM tiro por vez para a nave do
 * jogador, vidas, placar e fases. Nenhuma ROM foi baixada e
 * nenhum codigo, grafico ou som original foi copiado;
 * desenhos e sons sao originais, feitos para o hardware do
 * MC-1000 a partir de descricoes publicas das regras.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Tres versoes do mesmo fonte (-DVIDEO_MODE=0/1/2), mesma
 * logica e mesmas coordenadas logicas 128x192:
 *  - FIEL MONOCROMATICA RG6 (256x192, branco sobre preto,
 *    porta 0x80 = 0x9E, CSS=1), como no ZX81: cada pixel
 *    logico vira 2 pixels RG6.
 *  - PARALELA COLORIDA CG6 (128x192, 4 cores, porta
 *    0x80 = 0x98, CSS=0 verde/amarelo/azul/vermelho;
 *    sem preto no CG6, o ceu e azul e as fileiras vao por
 *    cor: vermelho/amarelo/verde/amarelo/verde).
 *  - FIEL-COLORIDA SG6 (semigrafico 6, grade de 64x48
 *    blocos - a grade de blocos do ZX81 com cor -, porta
 *    0x80 = 0x60, A/G=0 A/S=1 INT/EXT=1 CSS=0): cada bloco
 *    cobre 2x4 pixels logicos. No MC-1000 de fabrica o A/S
 *    e GLOBAL na porta $80: a tela inteira e SG6, sem
 *    misturar texto com blocos (a mistura e fiacao
 *    CoCo/Dragon), entao placar e mensagens vao em LETRAS
 *    DE BLOCO. O EMU1000 so renderiza SG4: esta versao e
 *    testada em harness proprio que decodifica o SG6 e no
 *    EMU1000 aparece como SG4 (limitacao declarada).
 *
 * Motor reaproveitado dos portes anteriores do conjunto
 * (Galaxians/Mazogs MC-1000, sequencia 01):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF
 *    reinicializada na partida, placar espelhado em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada; tick
 *    proprio de 368 Hz, movimento compensado por dt.
 *  - Desenho incremental em CG6/RG6: a formacao so e
 *    redesenhada quando da um passo ou alguem morre nela;
 *    nave, tiro, bombas, nave-mae e explosoes so nas suas
 *    caixas; escudos redesenhados por fileiras de pixels.
 *    No SG6 a VRAM tem 512 bytes e a cena inteira e
 *    redesenhada a cada quadro (barato e sem residuo de
 *    bloco vizinho).
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura.
 *    Joystick 1 em paralelo a linha Y1 (esquerda=Y,
 *    direita=1, fogo=9; Q e o baixo do joystick). Quem
 *    comeca escolhe o modo: fogo = joystick; M/espaco =
 *    teclado (O/P lados, M/espaco atira).
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#ifndef VIDEO_MODE
#define VIDEO_MODE 0            /* 0=CG6 1=RG6 2=SG6 */
#endif
#define VIDEO_CG6 (VIDEO_MODE == 0)
#define VIDEO_RG6 (VIDEO_MODE == 1)
#define VIDEO_SG6 (VIDEO_MODE == 2)
#if VIDEO_RG6
#define VIDEO_PORT 0x9E         /* RG6, CSS=1 branco/preto */
#define BG_BYTE    0x00
#elif VIDEO_SG6
#define VIDEO_PORT 0x60         /* SG6: A/G=0 A/S=1 INT/EXT=1 CSS=0 */
#define BG_BYTE    0x00
#else
#define VIDEO_PORT 0x98         /* CG6, CSS=0 */
#define BG_BYTE    0xAA         /* quatro pixels azuis */
#endif

#define COL_GREEN   0
#define COL_YELLOW  1
#define COL_BLUE    2           /* fundo: azul CG6, preto RG6/SG6 */
#define COL_RED     3

#define HUD_H       14
#define COLS        10
#define ROWS        5
#define MAX_ALIENS  (COLS * ROWS)
#define MAX_BOMBS   5
#define ALIEN_W     8
#define ALIEN_H     7
#define PLAYER_W    12
#define PLAYER_H    8
#define PLAYER_Y    164
#define FORM_X0     14          /* base da coluna 0 (x par) */
#define FORM_DX     10
#define FORM_Y0     28
#define FORM_DY     12
#define FORM_OFF_MAX 12
#define SHIELD_Y    132
#define SHIELD_W    14
#define SHIELD_H    11
#define N_SHIELDS   4
#define MOTHER_W    16
#define MOTHER_Y    20

#include "sprites.h"

#if VIDEO_RG6
/* RG6: coordenadas logicas 128x192, cada pixel logico = 2 px
 * RG6; cor COL_BLUE = preto, qualquer outra = branco */
static void plot(int x, int y, unsigned char c)
{
    unsigned char *p;
    unsigned char m;
    if (x < 0 || x >= 128 || y < 0 || y >= 192)
        return;
    p = (unsigned char *)(0x8000 + (y << 5) + (x >> 2));
    m = (unsigned char)(3 << (6 - (x & 3) * 2));
    if (c == COL_BLUE)
        *p &= (unsigned char)~m;
    else
        *p |= m;
}

static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
    int bx0, bx1, b, r;
    unsigned char m0, m1;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
    if ((x & 3) == 0 && (w & 3) == 0) {
        unsigned char v = c == COL_BLUE ? 0x00 : 0xFF;
        for (r = 0; r < h; r++)
            memset((void *)(0x8000 + ((y + r) << 5) + (x >> 2)),
                   v, w >> 2);
        return;
    }
    bx0 = x >> 2;
    bx1 = (x + w - 1) >> 2;
    m0 = (unsigned char)(0xFF >> ((x & 3) * 2));
    m1 = (unsigned char)(0xFF << (6 - ((x + w - 1) & 3) * 2));
    for (r = 0; r < h; r++) {
        unsigned char *p = (unsigned char *)
            (0x8000 + ((y + r) << 5) + bx0);
        for (b = bx0; b <= bx1; b++, p++) {
            unsigned char m = 0xFF;
            if (b == bx0) m &= m0;
            if (b == bx1) m &= m1;
            if (c == COL_BLUE)
                *p &= (unsigned char)~m;
            else
                *p |= m;
        }
    }
}
#elif VIDEO_SG6
/* SG6: blocos 64x48, VRAM de 512 bytes em 0x8000. Byte da
 * celula de caractere (2x3 blocos): bits 7-6 = cor do
 * conjunto CSS=0, bits 5-0 = blocos acesos (bit0 = superior
 * esquerdo, em ordem de leitura). Fundo sempre preto; uma
 * celula tem UMA cor so (a do ultimo bloco desenhado nela).
 * Coordenadas logicas 128x192 mapeiam para blocos por
 * bx=x/2, by=y/4; texto usa coordenadas de bloco direto. */
static void plot_block(int bx, int by, unsigned char c);
#asm
_plot_block:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor (2 = apaga)
    ld (pb_color),a
    ld a,(ix+6)         ; by
    ld (pb_by),a
    ld a,(ix+8)         ; bx
    ld (pb_bx),a
    pop ix
    cp 64
    ret nc
    ld a,(pb_by)
    cp 48
    ret nc
    ld e,a
    ld d,0
    ld hl,pb_rows
    add hl,de
    ld a,(hl)
    ld (pb_row),a
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(pb_bx)
    srl a
    ld e,a
    ld d,0
    add hl,de
    push hl
    ld a,(pb_row)
    ld b,a
    sla a
    add a,b
    ld b,a
    ld a,(pb_by)
    sub b
    sla a
    ld b,a
    ld a,(pb_bx)
    and 1
    add a,b
    ld b,a
    ld a,1
    inc b
pb_shift:
    dec b
    jr z,pb_mask
    sla a
    jr pb_shift
pb_mask:
    ld b,a              ; bit do bloco
    pop hl
    ld a,(pb_color)
    cp 2
    jr z,pb_erase
    rrca
    rrca
    or b
    ld c,a
    ld a,(hl)
    and $3F
    or c
    ld (hl),a
    ret
pb_erase:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
    and $3F
    ret nz
    ld (hl),0
    ret
pb_rows: db 0,0,0,1,1,1,2,2,2,3,3,3,4,4,4,5,5,5,6,6,6,7,7,7
         db 8,8,8,9,9,9,10,10,10,11,11,11,12,12,12,13,13,13,14,14,14,15,15,15
pb_bx: db 0
pb_by: db 0
pb_color: db 0
pb_row: db 0
#endasm

static void plot(int x, int y, unsigned char c)
{
    if (x < 0 || y < 0)
        return;
    plot_block(x >> 1, y >> 2, c);
}

static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
    int bx0, by0, bx1, by1, bx, by;
    if (w <= 0 || h <= 0)
        return;
    bx0 = x >> 1;
    by0 = y >> 2;
    bx1 = (x + w - 1) >> 1;
    by1 = (y + h - 1) >> 2;
    if (x < 0) bx0 = -((-x + 1) >> 1);
    if (y < 0) by0 = -((-y + 3) >> 2);
    for (by = by0; by <= by1; by++)
        for (bx = bx0; bx <= bx1; bx++)
            plot_block(bx, by, c);
}
#else
static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);

/* plot/rect_fast em assembly, reaproveitados do Freeway v2 */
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
#endif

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

/* ---------------- fonte 3x5 original ----------------
 * Em CG6/RG6 as coordenadas sao pixels logicos; no SG6 sao
 * BLOCOS (letras de bloco, ja que o A/S global nao mistura
 * texto com semigrafico). */
struct glyph { char ch; unsigned char rows[5]; };
static const struct glyph font[] = {
    {' ', {0,0,0,0,0}},
    {'0', {7,5,5,5,7}}, {'1', {2,6,2,2,7}}, {'2', {7,1,7,4,7}},
    {'3', {7,1,3,1,7}}, {'4', {5,5,7,1,1}}, {'5', {7,4,7,1,7}},
    {'6', {7,4,7,5,7}}, {'7', {7,1,2,2,2}}, {'8', {7,5,7,5,7}},
    {'9', {7,5,7,1,7}},
    {'A', {2,5,7,5,5}}, {'B', {6,5,6,5,6}}, {'C', {3,4,4,4,3}},
    {'D', {6,5,5,5,6}}, {'E', {7,4,6,4,7}}, {'F', {7,4,6,4,4}},
    {'G', {3,4,5,5,3}}, {'H', {5,5,7,5,5}}, {'I', {7,2,2,2,7}},
    {'J', {3,1,1,5,2}}, {'K', {5,5,6,5,5}}, {'L', {4,4,4,4,7}},
    {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}}, {'O', {2,5,5,5,2}},
    {'P', {6,5,6,4,4}}, {'R', {6,5,6,5,5}}, {'S', {3,4,2,1,6}},
    {'T', {7,2,2,2,2}}, {'U', {5,5,5,5,7}}, {'V', {5,5,5,5,2}},
    {'X', {5,5,2,5,5}}, {'Y', {5,5,2,2,2}}, {'Z', {7,1,2,4,7}},
    {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}},
    {0, {0,0,0,0,0}}
};

static void draw_text(int x, int y, const char *s, unsigned char c,
                      int scale)
{
    int r, col, dx, dy;
    const struct glyph *g;
    for (; *s; s++) {
        g = font;
        while (g->ch && g->ch != *s) g++;
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g->rows[r] & (4 >> col)) {
#if VIDEO_SG6
                    for (dy = 0; dy < scale; dy++)
                        for (dx = 0; dx < scale; dx++)
                            plot_block(x + col * scale + dx,
                                       y + r * scale + dy, c);
#else
                    if (scale == 1)
                        plot(x + col, y + r, c);
                    else
                        rect_fast(x + col * scale, y + r * scale,
                                  scale, scale, c);
#endif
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
#if VIDEO_SG6
    draw_text((64 - text_w(s, scale)) / 2, y, s, c, scale);
#else
    draw_text((128 - text_w(s, scale)) / 2, y, s, c, scale);
#endif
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
static unsigned char sfx_kind; /*1 tiro 2 passo 3 explosao
                        4 morte 5 vida extra 6 fase 7 nave-mae*/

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

static const unsigned char sfx_len[8] = {0,7,5,16,44,48,36,14};
static const int sfx_base[8] = {0,180,900,500,574,255,191,340};
static const signed char sfx_step[8] = {0,-22,0,0,-11,4,4,-14};
/* baixo de 4 notas do passo da formacao (periodos AY) */
static const int step_notes[4] = {1012, 955, 902, 851};
static unsigned char step_note_idx;

static void sfx_start(int kind)
{
    /* explosao/morte nao sao cortadas pelo tiro nem pelo passo */
    if (sfx_frames > 0) {
        if (sfx_kind == 3 || sfx_kind == 4) {
            if (kind == 1 || kind == 2)
                return;
        }
        if (kind == 2 && sfx_kind != 2)
            return;                     /* passo nao corta nada */
    }
    sfx_kind = (unsigned char)kind;
    sfx_frames = sfx_len[kind];
}

static void sfx_tick(int dt)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames = (unsigned char)(sfx_frames - dt);
    if (sfx_frames <= 0 || sfx_frames > 60) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
        sfx_frames = 0;
    } else if (sfx_kind == 2) {
        ay_tone(0, step_notes[step_note_idx & 3], 12);
    } else {
        ay_tone(0, sfx_base[sfx_kind] +
                   sfx_step[sfx_kind] * sfx_frames, 11);
        if (sfx_kind == 3 || sfx_kind == 4 || sfx_kind == 7)
            ay_noise(8, sfx_kind == 3 ? 13 : 8);
    }
}

/* ---------------- estado exposto (smoke le pelo .map) -------- */
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int player_x;
unsigned int score;
int lives;
int fase;
int aliens_alive;
int kills;
int shots_fired;
int form_off;                   /* deslocamento x da formacao */
int form_y;                     /* descida acumulada da formacao */
int form_dir;                   /* +1 direita, -1 esquerda */
int step_count;                 /* passos dados pela formacao */
int step_timer;                 /* quadros ate o proximo passo */
int shield_pixels;              /* pixels restantes nos escudos */
int mothership_on;
int mothership_x;
int mothership_timer;
int mothership_kills;
int shot_x, shot_y;
unsigned char shot_on;
int bomb_x[MAX_BOMBS], bomb_y[MAX_BOMBS];
unsigned char bomb_on[MAX_BOMBS];
unsigned char alien_state[MAX_ALIENS]; /* 0 morto 1 vivo */

static unsigned int hi_score;
static unsigned int rng_state;
static unsigned char frame_no;
static unsigned char invuln;
static unsigned char drawn_fase;
static unsigned char banner_frames;
static int next_extra;
static unsigned char form_frame;        /* quadro da animacao */
static unsigned char form_dirty;
static int form_drawn_off, form_drawn_y;
static int mothership_dir;
static int mothership_bonus;
static int bonus_timer;                 /* mostra o bonus ganho */
static int bonus_value;
static int bomb_timer;
static int exp_x, exp_y;                /* explosao de alienigena */
static unsigned char exp_timer;
static unsigned int shield_mask[N_SHIELDS][SHIELD_H];
static unsigned char shield_dirty;
static unsigned char shield_blocks[N_SHIELDS][3];
static const unsigned char shield_x0[N_SHIELDS] = {13, 41, 69, 97};
/* forma do escudo, 14x11, arco com entalhe embaixo */
static const char *shield_shape[SHIELD_H] = {
    "...XXXXXXXX...",
    "..XXXXXXXXXX..",
    ".XXXXXXXXXXXX.",
    "XXXXXXXXXXXXXX",
    "XXXXXXXXXXXXXX",
    "XXXXXXXXXXXXXX",
    "XXXXXXXXXXXXXX",
    "XXXXXXXXXXXXXX",
    "XXXXX....XXXXX",
    "XXXX......XXXX",
    "XXX........XXX"
};
/* fileira -> tipo de desenho e cor (CG6/SG6) */
static const unsigned char row_type[ROWS] = {0, 1, 1, 2, 2};
static const unsigned char row_color[ROWS] = {
    COL_RED, COL_YELLOW, COL_GREEN, COL_YELLOW, COL_GREEN
};
static const unsigned char row_points[ROWS] = {30, 20, 20, 10, 10};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static unsigned char alien_bx[MAX_ALIENS];
static unsigned char alien_by[MAX_ALIENS];
static unsigned char alien_row[MAX_ALIENS];

#define alien_px(idx) (alien_bx[idx] + form_off)
#define alien_py(idx) (alien_by[idx] + form_y)

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10 > 255 ? 255 : score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 10 > 255 ? 255 : hi_score / 10);
}

static int hud_score;
static unsigned char hud_lives, hud_fase;

static void draw_hud(int force)
{
    int i;
#if VIDEO_SG6
    /* HUD em letras de bloco: placar, fase e vidas na
     * primeira faixa de 5 linhas de bloco */
    if (force) {
        rect_fast(0, 0, 128, 20, COL_BLUE);
        hud_score = -1;
        hud_lives = hud_fase = 255;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(0, 0, 48, 20, COL_BLUE);
        draw_num(0, 0, score, 6, COL_YELLOW);
        mirror_score();
    }
    if ((unsigned char)fase != hud_fase) {
        hud_fase = (unsigned char)fase;
        rect_fast(52, 0, 44, 20, COL_BLUE);
        draw_text(26, 0, "FASE", COL_GREEN, 1);
        draw_num(42, 0, (unsigned int)fase, 2, COL_YELLOW);
    }
    if ((unsigned char)lives != hud_lives) {
        hud_lives = (unsigned char)lives;
        rect_fast(104, 0, 24, 20, COL_BLUE);
        for (i = 0; i < lives - 1 && i < 4; i++)
            rect_fast(106 + i * 6, 4, 4, 8, COL_GREEN);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, COL_BLUE);
        rect_fast(0, HUD_H - 1, 128, 1, COL_GREEN);
        draw_text(2, 2, "PONTOS", COL_GREEN, 1);
        draw_text(66, 2, "FASE", COL_GREEN, 1);
        draw_text(98, 2, "VIDAS", COL_GREEN, 1);
        hud_score = -1;
        hud_lives = hud_fase = 255;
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
#endif
}

static void add_score(int points)
{
    score += (unsigned int)points;
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {
        next_extra += 1500;
        if (lives < 6) {
            lives++;
            sfx_start(5);               /* vida extra */
        }
    }
}

static int count_alive(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_ALIENS; i++)
        if (alien_state[i])
            n++;
    aliens_alive = n;
    return n;
}

static void recompute_shield_blocks(int s)
{
    int br, bx, rr;
    for (br = 0; br < 3; br++) {
        unsigned char bits = 0;
        for (bx = 0; bx < 7; bx++)
            for (rr = 0; rr < 4; rr++) {
                int r = br * 4 + rr;
                if (r < SHIELD_H) {
                    if (shield_mask[s][r] & (3U << (bx * 2)))
                        bits |= (unsigned char)(0x80 >> bx);
                }
            }
        shield_blocks[s][br] = bits;
    }
}

static void setup_shields(void)
{
    int s, r, c, n = 0;
    for (s = 0; s < N_SHIELDS; s++)
        for (r = 0; r < SHIELD_H; r++) {
            unsigned int m = 0;
            for (c = 0; c < SHIELD_W; c++)
                if (shield_shape[r][c] == 'X') {
                    m |= 1U << c;
                    n++;
                }
            shield_mask[s][r] = m;
        }
    shield_pixels = n;
    shield_dirty = 1;
    for (s = 0; s < N_SHIELDS; s++)
        recompute_shield_blocks(s);
}

static void setup_phase(void)
{
    int i;
    drawn_fase = (unsigned char)fase;
    for (i = 0; i < MAX_ALIENS; i++) {
        alien_state[i] = 1;
        alien_bx[i] = (unsigned char)
            (FORM_X0 + (i % COLS) * FORM_DX);
        alien_by[i] = (unsigned char)
            (FORM_Y0 + (i / COLS) * FORM_DY);
        alien_row[i] = (unsigned char)(i / COLS);
    }
    for (i = 0; i < MAX_BOMBS; i++)
        bomb_on[i] = 0;
    shot_on = 0;
    form_off = 0;
    form_dir = 1;
    form_frame = 0;
    /* cada fase comeca mais baixa (teto de 20 px) */
    form_y = (fase - 1) * 5;
    if (form_y > 20)
        form_y = 20;
    step_count = 0;
    step_timer = 20;
    bomb_timer = 50;
    mothership_on = 0;
    mothership_timer = 700;
    bonus_timer = 0;
    exp_timer = 0;
    form_dirty = 1;
    form_drawn_off = 999;
    form_drawn_y = 999;
    setup_shields();
    count_alive();
}

/* intervalo do passo: acelera conforme a formacao e abatida
 * (regra classica) e a cada fase, com piso jogavel */
static int step_interval(void)
{
    int v = 3 + aliens_alive / 4 - (fase - 1);
    if (v < 2)
        v = 2;
    return v;
}

/* ---------- desenho ---------- */
static void draw_scene(void)
{
#if VIDEO_SG6
    memset((void *)0x8000, 0, 512);
#else
    memset((void *)(0x8000 + HUD_H * 32), BG_BYTE,
           (192 - HUD_H) * 32);
#endif
    rect_fast(0, 178, 128, 1, COL_GREEN);   /* linha do solo */
    form_dirty = 1;
    form_drawn_off = 999;
    form_drawn_y = 999;
}

#if !VIDEO_SG6
/* blit de sprite pre-composto, x par (variante v0/v2) */
static void blit(int x, int y, int w, int h,
                 const unsigned char *p)
{
    int r, stride = (w >> 2) + ((x & 2) ? 1 : 0);
    unsigned char *dst = (unsigned char *)(0x8000 + (y << 5) + (x >> 2));
    for (r = 0; r < h; r++) {
        dst[0] = p[0];
        dst[1] = p[1];
        if (stride > 2)
            dst[2] = p[2];
        if (stride > 3)
            dst[3] = p[3];
        if (stride > 4)
            dst[4] = p[4];
        dst += 32;
        p += stride;
    }
}
#else
static void blit_blocks(int bx, int by, int bw, int bh,
                        const unsigned char *p, unsigned char c)
{
    int r, col;
    for (r = 0; r < bh; r++)
        for (col = 0; col < bw; col++)
            if (p[r] & (0x80 >> col))
                plot_block(bx + col, by + r, c);
}
#endif

static void draw_alien(int idx)
{
    int row = alien_row[idx];
#if VIDEO_SG6
    blit_blocks(alien_px(idx) >> 1, alien_py(idx) >> 2, 4, 3,
                spr_sg6_alien[row_type[row]][form_frame],
                row_color[row]);
#elif VIDEO_RG6
    blit(alien_px(idx), alien_py(idx), ALIEN_W, ALIEN_H,
         spr_rg6_alien[row][form_frame][(alien_px(idx) & 2) ? 1 : 0]);
#else
    blit(alien_px(idx), alien_py(idx), ALIEN_W, ALIEN_H,
         spr_cg6_alien[row][form_frame][(alien_px(idx) & 2) ? 1 : 0]);
#endif
}

static void draw_formation(void)
{
    int i;
    for (i = 0; i < MAX_ALIENS; i++)
        if (alien_state[i])
            draw_alien(i);
    form_drawn_off = form_off;
    form_drawn_y = form_y;
    form_dirty = 0;
}

static void erase_formation_band(void)
{
    /* faixa da formacao na posicao desenhada (e na nova) */
    int top = FORM_Y0 + form_drawn_y - 2;
    int bot = FORM_Y0 + (ROWS - 1) * FORM_DY + form_drawn_y
              + ALIEN_H + 2;
    int top2 = FORM_Y0 + form_y - 2;
    int bot2 = FORM_Y0 + (ROWS - 1) * FORM_DY + form_y
               + ALIEN_H + 2;
    if (top2 < top) top = top2;
    if (bot2 > bot) bot = bot2;
    if (top < HUD_H + 6) top = HUD_H + 6;
    if (bot > 190) bot = 190;
    if (bot > top) {
#if VIDEO_SG6
        {
            int by0 = top >> 2, by1 = (bot - 1) >> 2, by, cr;
            for (by = by0; by <= by1; by++) {
                cr = by / 3;
                if (cr * 3 >= by0 && cr * 3 + 2 <= by1) {
                    if (by == cr * 3)
                        memset((void *)(0x8000 + (cr << 5)), 0, 32);
                } else {
                    rect_fast(0, by << 2, 128, 4, COL_BLUE);
                }
            }
        }
#else
        memset((void *)(0x8000 + (top << 5)), BG_BYTE,
               (bot - top) << 5);
#endif
        if (bot > SHIELD_Y)
            shield_dirty = 1;
    }
}

static void draw_shields(void)
{
    int s, r, c;
    for (s = 0; s < N_SHIELDS; s++)
        for (r = 0; r < SHIELD_H; r++) {
            unsigned int m = shield_mask[s][r];
            if (m == 0)
                continue;
#if VIDEO_SG6
            if (r == 0) {
                int br, bx;
                for (br = 0; br < 3; br++)
                    for (bx = 0; bx < 7; bx++)
                        if (shield_blocks[s][br] & (0x80 >> bx))
                            plot_block((shield_x0[s] >> 1) + bx,
                                       (SHIELD_Y >> 2) + br,
                                       COL_GREEN);
            }
#else
            c = 0;
            while (c < SHIELD_W) {
                if (m & (1U << c)) {
                    int run = 1;
                    while (c + run < SHIELD_W &&
                           (m & (1U << (c + run))))
                        run++;
                    rect_fast(shield_x0[s] + c, SHIELD_Y + r,
                              run, 1, COL_GREEN);
                    c += run;
                } else {
                    c++;
                }
            }
#endif
        }
}

static void draw_player(void)
{
    if (invuln > 0) {
        if ((frame_no >> 2) & 1)
            return;                     /* pisca ao renascer */
    }
#if VIDEO_SG6
    blit_blocks(player_x >> 1, PLAYER_Y >> 2, 6, 2,
                spr_sg6_player, COL_GREEN);
#elif VIDEO_RG6
    blit(player_x, PLAYER_Y, PLAYER_W, PLAYER_H,
         spr_rg6_player[(player_x & 2) ? 1 : 0]);
#else
    blit(player_x, PLAYER_Y, PLAYER_W, PLAYER_H,
         spr_cg6_player[(player_x & 2) ? 1 : 0]);
#endif
}

static void draw_mothership(void)
{
    if (!mothership_on)
        return;
#if VIDEO_SG6
    blit_blocks(mothership_x >> 1, MOTHER_Y >> 2, 8, 2,
                spr_sg6_mother, COL_RED);
#else
    {
        /* entra/sai pelas bordas: blit recortado por byte */
        const unsigned char *p;
        int stride = (MOTHER_W >> 2) + ((mothership_x & 2) ? 1 : 0);
        int bx0 = mothership_x >> 2;
        int r, b;
#if VIDEO_RG6
        p = spr_rg6_mother[(mothership_x & 2) ? 1 : 0];
#else
        p = spr_cg6_mother[(mothership_x & 2) ? 1 : 0];
#endif
        if (mothership_x < 0)
            bx0 = -((-mothership_x + 3) >> 2);
        for (r = 0; r < 7; r++) {
            unsigned char *dst = (unsigned char *)
                (0x8000 + ((MOTHER_Y + r) << 5));
            for (b = 0; b < stride; b++) {
                int bx = bx0 + b;
                if (bx >= 0 && bx < 32)
                    dst[bx] = p[b];
            }
            p += stride;
        }
    }
#endif
}

static void draw_explosion_at(int x, int y, int timer)
{
    int r = 8 - timer / 2;
    if (r < 1) r = 1;
    if (r > 7) r = 7;
    rect_fast(x + 4 - r, y + 3, r * 2, 2, COL_YELLOW);
    rect_fast(x + 3, y + 3 - r / 2, 2, r, COL_RED);
}

/* apaga as entidades moveis nas suas caixas (CG6/RG6) */
static void erase_movers(void)
{
    int i;
    if (shot_on) {
        if ((shot_y >> 4) + 7 > SHIELD_Y &&
            (shot_y >> 4) < SHIELD_Y + SHIELD_H)
            shield_dirty = 1;
    }
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i]) {
            if ((bomb_y[i] >> 4) + 7 > SHIELD_Y &&
                (bomb_y[i] >> 4) < SHIELD_Y + SHIELD_H)
                shield_dirty = 1;
        }
    rect_fast(player_x - 2, PLAYER_Y, PLAYER_W + 4, PLAYER_H,
              COL_BLUE);
    if (shot_on)
        rect_fast(shot_x >> 4, shot_y >> 4, 2, 7, COL_BLUE);
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i])
            rect_fast((bomb_x[i] >> 4) - 1, bomb_y[i] >> 4, 4, 7,
                      COL_BLUE);
    if (mothership_on)
        rect_fast(mothership_x - 2, MOTHER_Y, MOTHER_W + 4, 7,
                  COL_BLUE);
    if (exp_timer > 0)
        rect_fast(exp_x - 4, exp_y - 2, 16, 12, COL_BLUE);
    if (bonus_timer > 0)
        rect_fast(48, MOTHER_Y, 32, 7, COL_BLUE);
#if VIDEO_SG6
    if (shot_on && (shot_y >> 4) < FORM_Y0 + ROWS * FORM_DY + form_y)
        form_dirty = 1;
    if (exp_timer > 0 &&
        exp_y < FORM_Y0 + ROWS * FORM_DY + form_y)
        form_dirty = 1;
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i] &&
            (bomb_y[i] >> 4) < FORM_Y0 + ROWS * FORM_DY + form_y)
            form_dirty = 1;
#endif
}

static void draw_movers(void)
{
    int i;
    if (shield_dirty) {
        draw_shields();
        shield_dirty = 0;
    }
    draw_mothership();
    if (bonus_timer > 0) {
#if VIDEO_SG6
        draw_num(28, MOTHER_Y >> 2, (unsigned int)bonus_value, 3,
                 COL_YELLOW);
#else
        draw_num(56, MOTHER_Y + 1, (unsigned int)bonus_value, 3,
                 COL_YELLOW);
#endif
    }
    if (exp_timer > 0)
        draw_explosion_at(exp_x, exp_y, exp_timer);
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i]) {
            int bx = bomb_x[i] >> 4, by = bomb_y[i] >> 4;
            /* bomba em zigue-zague */
            rect_fast(bx, by, 2, 2, COL_RED);
            rect_fast(bx + ((frame_no >> 1) & 1 ? 1 : -1),
                      by + 2, 2, 2, COL_YELLOW);
            rect_fast(bx, by + 4, 2, 2, COL_RED);
        }
    if (shot_on) {
        rect_fast(shot_x >> 4, shot_y >> 4, 2, 6, COL_YELLOW);
        rect_fast(shot_x >> 4, shot_y >> 4, 2, 2, COL_RED);
    }
    draw_player();
    rect_fast(0, 178, 128, 1, COL_GREEN);   /* linha do solo */
}

/* quadro incremental nas tres versoes: formacao so quando
 * da passo ou alguem morre nela; moveis nas suas caixas;
 * escudos e HUD so quando mudam */
static void render(void)
{
    erase_movers();
    if (form_dirty || form_off != form_drawn_off ||
        form_y != form_drawn_y) {
        erase_formation_band();
        draw_formation();
    }
    draw_movers();
    draw_hud(0);
}

/* ---------- regras ---------- */
/* pixel de escudo em (x,y)? devolve 1 e o escudo em *sp */
static int shield_pixel(int x, int y, int *sp)
{
    int s, r, c;
    if (y < SHIELD_Y || y >= SHIELD_Y + SHIELD_H)
        return 0;
    r = y - SHIELD_Y;
    for (s = 0; s < N_SHIELDS; s++) {
        c = x - shield_x0[s];
        if (c >= 0 && c < SHIELD_W) {
            if (shield_mask[s][r] & (1U << c)) {
                *sp = s;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

/* explosao no escudo: apaga uma elipse de pixels em volta
 * do impacto (o desgaste classico, tiro a tiro) */
static void erode_shield(int s, int x, int y)
{
    int dx, dy;
    for (dy = -3; dy <= 3; dy++)
        for (dx = -4; dx <= 4; dx++) {
            int px = x + dx, py = y + dy;
            int c = px - shield_x0[s];
            int r = py - SHIELD_Y;
            if (dx * dx + dy * dy * 2 > 17)
                continue;
            if (c < 0 || c >= SHIELD_W)
                continue;
            if (r < 0 || r >= SHIELD_H)
                continue;
            if (shield_mask[s][r] & (1U << c)) {
                shield_mask[s][r] &= ~(1U << c);
                shield_pixels--;
            }
        }
    /* apaga a caixa na tela; draw_shields redesenha o resto */
    rect_fast(x - 5, y - 4, 11, 9, COL_BLUE);
    shield_dirty = 1;
    recompute_shield_blocks(s);
}

/* formacao alcancando os escudos raspa os pixels sob ela */
static void aliens_erode_shields(void)
{
    int i, x, y, s;
    for (i = 0; i < MAX_ALIENS; i++) {
        if (!alien_state[i])
            continue;
        y = alien_py(i) + ALIEN_H - 1;
        if (y < SHIELD_Y)
            continue;
        for (x = alien_px(i); x < alien_px(i) + ALIEN_W; x++)
            if (shield_pixel(x, y, &s))
                erode_shield(s, x, y);
    }
}

static void formation_step(void)
{
    step_count++;
    form_frame ^= 1;
    step_note_idx++;
    sfx_start(2);                       /* baixo de 4 notas */
    if (form_off + form_dir * 2 > FORM_OFF_MAX ||
        form_off + form_dir * 2 < -FORM_OFF_MAX) {
        form_dir = -form_dir;           /* bate na borda: desce */
        form_y += 4;
        aliens_erode_shields();
    } else {
        form_off += form_dir * 2;
    }
    form_dirty = 1;
}

static void alien_shoot(void)
{
    int b, col, row, active = 0, max_bombs;
    max_bombs = 2 + fase;
    if (max_bombs > MAX_BOMBS)
        max_bombs = MAX_BOMBS;
    for (b = 0; b < MAX_BOMBS; b++)
        if (bomb_on[b])
            active++;
    if (active >= max_bombs)
        return;
    col = (int)(rng() % COLS);
    /* atira o invasor mais baixo da coluna sorteada */
    for (row = ROWS - 1; row >= 0; row--) {
        int idx = row * COLS + col;
        if (alien_state[idx]) {
            for (b = 0; b < MAX_BOMBS; b++)
                if (!bomb_on[b]) {
                    bomb_on[b] = 1;
                    bomb_x[b] = (alien_px(idx) + 3) << 4;
                    bomb_y[b] = (alien_py(idx) + ALIEN_H) << 4;
                    return;
                }
            return;
        }
    }
}

static void kill_alien(int idx)
{
    alien_state[idx] = 0;
    kills++;
    add_score(row_points[alien_row[idx]]);
    exp_x = alien_px(idx);
    exp_y = alien_py(idx);
    exp_timer = 12;
    form_dirty = 1;
    count_alive();
    sfx_start(3);
}

/* devolve 1 se a nave foi atingida; 2 se houve invasao */
static int update_step(int input)
{
    int i, b, hit = 0;

    /* nave do jogador */
    if (input & MOVE_LEFT)
        player_x -= 2;
    if (input & MOVE_RIGHT)
        player_x += 2;
    if (player_x < 2) player_x = 2;     /* x par */
    if (player_x > 114) player_x = 114;
    if (input & MOVE_FIRE) {
        if (!shot_on) {
            /* UM tiro por vez, regra classica */
            shot_on = 1;
            shot_x = (player_x + 5) << 4;
            shot_y = (PLAYER_Y - 6) << 4;
            shots_fired++;
            sfx_start(1);
        }
    }

    /* passo da formacao (acelera ao ser abatida) */
    if (--step_timer <= 0) {
        step_timer = step_interval();
        formation_step();
        /* invasao: formacao alcancou a nave */
        for (i = 0; i < MAX_ALIENS; i++)
            if (alien_state[i]) {
                if (alien_py(i) + ALIEN_H >= PLAYER_Y)
                    return 2;
            }
    }

    /* bombas dos invasores */
    if (--bomb_timer <= 0) {
        int interval = 46 - fase * 5;
        if (interval < 18)
            interval = 18;
        bomb_timer = interval + (int)(rng() & 31);
        alien_shoot();
    }
    for (b = 0; b < MAX_BOMBS; b++)
        if (bomb_on[b]) {
            int bx, by, s;
            bomb_y[b] += 36 + fase * 2;     /* ~2,4 px/passo */
            if (bomb_y[b] > (178 << 4)) {
                bomb_on[b] = 0;
                continue;
            }
            bx = bomb_x[b] >> 4;
            by = (bomb_y[b] >> 4) + 5;     /* ponta da bomba */
            if (shield_pixel(bx, by, &s) ||
                shield_pixel(bx + 1, by, &s)) {
                erode_shield(s, bx, by);
                bomb_on[b] = 0;
                sfx_start(3);
                continue;
            }
            if (invuln <= 0) {
                if (bx + 1 > player_x &&
                    bx < player_x + PLAYER_W &&
                    by > PLAYER_Y &&
                    (bomb_y[b] >> 4) < PLAYER_Y + PLAYER_H) {
                    bomb_on[b] = 0;
                    hit = 1;
                }
            }
        }

    /* nave-mae de bonus cruzando o topo */
    if (mothership_on) {
        mothership_x += mothership_dir * 2;
        if (mothership_x < -MOTHER_W || mothership_x > 128) {
            mothership_on = 0;
            mothership_timer = 800 + (int)(rng() & 255);
        }
    } else if (--mothership_timer <= 0) {
        mothership_on = 1;
        mothership_dir = (rng() & 1) ? 1 : -1;
        mothership_x = mothership_dir > 0 ? -MOTHER_W : 128;
        mothership_bonus = 50 + (int)(rng() % 6) * 50;
        sfx_start(7);
    }
    if (bonus_timer > 0)
        bonus_timer--;
    if (exp_timer > 0)
        exp_timer--;

    /* tiro do jogador, varrendo pixel a pixel (sem tunel) */
    if (shot_on) {
        int sx = shot_x >> 4;
        int sy = shot_y >> 4;
        int steps;
        for (steps = 0; steps < 5 && shot_on; steps++) {
            int s;
            sy--;
            if (sy <= HUD_H + 2) {
                shot_on = 0;
                break;
            }
            if (shield_pixel(sx, sy, &s) ||
                shield_pixel(sx + 1, sy, &s)) {
                erode_shield(s, sx, sy);
                shot_on = 0;
                break;
            }
            if (mothership_on) {
                if (sx + 1 > mothership_x &&
                    sx < mothership_x + MOTHER_W &&
                    sy < MOTHER_Y + 7 && sy + 6 > MOTHER_Y) {
                    shot_on = 0;
                    mothership_on = 0;
                    mothership_kills++;
                    bonus_value = mothership_bonus;
                    bonus_timer = 60;
                    mothership_timer = 800 + (int)(rng() & 255);
                    add_score(mothership_bonus);
                    sfx_start(7);
                    break;
                }
            }
            for (i = 0; i < MAX_ALIENS; i++) {
                int ax, ay;
                if (!alien_state[i])
                    continue;
                ax = alien_px(i);
                ay = alien_py(i);
                if (sx + 1 > ax && sx < ax + ALIEN_W &&
                    sy < ay + ALIEN_H && sy + 6 > ay) {
                    shot_on = 0;
                    kill_alien(i);
                    break;
                }
            }
        }
        shot_y = sy << 4;
    }
    return hit;
}

static void death_animation(void)
{
    int i;
    sfx_start(4);
    for (i = 0; i < 24; i++) {
        int r = i < 8 ? i + 1 : 16 - i / 2;
        int cx = player_x + 6, cy = PLAYER_Y + 4;
        render();
        rect_fast(player_x, PLAYER_Y, PLAYER_W, PLAYER_H,
                  COL_BLUE);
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

    score = 0;
    lives = 3;
    fase = 1;
    kills = 0;
    shots_fired = 0;
    mothership_kills = 0;
    next_extra = 1500;
    player_x = 58;
    invuln = 0;
    rng_state = (unsigned int)(ticks * 977U + 12345U);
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
            dt = 5;             /* quadro lento: compensa ate 5 */
            last_ticks = now;   /* atraso grande: nao acumula */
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

        if (banner_frames > 0) {
            banner_frames--;
            render();
            if (banner_frames == 23) {
#if VIDEO_SG6
                draw_text(14, 21, "FASE", COL_YELLOW, 2);
                draw_num(46, 24, (unsigned int)fase, 2,
                         COL_YELLOW);
#else
                draw_text(38, 84, "FASE", COL_YELLOW, 2);
                draw_num(74, 87, (unsigned int)fase, 2,
                         COL_YELLOW);
#endif
            }
            if (banner_frames == 0) {
#if VIDEO_SG6
                rect_fast(24, 80, 80, 48, COL_BLUE);
#else
                rect_fast(24, 80, 80, 16, COL_BLUE);
#endif
                form_dirty = 1;
                shield_dirty = 1;
            }
            sfx_tick(dt);
            frame_wait();
            continue;
        }

        erase_movers();
        for (step = 0; step < dt && hit == 0; step++) {
            hit = update_step(input);
            if (invuln > 0)
                invuln--;
        }

        if (hit == 2) {                 /* invasao: fim direto */
            lives = 0;
            render();
            death_animation();
            return 0;
        }
        if (hit == 1) {
            int i;
            lives--;
            render();
            death_animation();
            if (lives <= 0)
                return 0;
            /* renasce: bombas e tiro somem, formacao fica,
             * invencibilidade breve */
            for (i = 0; i < MAX_BOMBS; i++)
                bomb_on[i] = 0;
            shot_on = 0;
            player_x = 58;
            invuln = 90;
            draw_scene();
            draw_hud(1);
            last_ticks = ticks;
            continue;
        }

        /* fim da fase: formacao toda abatida */
        if (aliens_alive == 0 && exp_timer == 0) {
            fase++;
            sfx_start(6);
            setup_phase();
            draw_scene();
            draw_hud(1);
            banner_frames = 24;
            continue;
        }

        render();
        sfx_tick(dt);
        frame_wait();
    }
    return 0;
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_showcase_alien(int row, int x, int y)
{
#if VIDEO_SG6
    blit_blocks(x, y, 4, 3, spr_sg6_alien[row_type[row]][0],
                row_color[row]);
#elif VIDEO_RG6
    blit(x, y, ALIEN_W, ALIEN_H,
         spr_rg6_alien[row][0][(x & 2) ? 1 : 0]);
#else
    blit(x, y, ALIEN_W, ALIEN_H,
         spr_cg6_alien[row][0][(x & 2) ? 1 : 0]);
#endif
}

static void draw_title(void)
{
    int i;
    fase = 1;
    score = 0;
    lives = 3;
    player_x = 58;
    invuln = 0;
    setup_phase();
    for (i = 0; i < MAX_ALIENS; i++)
        alien_state[i] = 0;
    aliens_alive = 0;
    draw_scene();
#if VIDEO_SG6
    draw_text_c(1, "SPACE", COL_YELLOW, 2);
    draw_text_c(12, "RAIDERS", COL_YELLOW, 2);
    rect_fast(0, 178, 128, 1, COL_BLUE);  /* sem solo no titulo */
    draw_showcase_alien(0, 10, 24);
    draw_showcase_alien(1, 22, 24);
    draw_showcase_alien(3, 34, 24);
    draw_showcase_alien(4, 46, 24);
    draw_text_c(28, "O P MOVE  M ATIRA", COL_GREEN, 1);
    draw_text_c(33, "MARCELO COELHO", COL_YELLOW, 1);
    draw_text_c(39, "SILVA OAB-ES", COL_YELLOW, 1);
    if (hi_score > 0) {
        draw_text(8, 35, "RECORDE", COL_GREEN, 1);
        draw_num(38, 35, hi_score, 6, COL_YELLOW);
    }
#else
    rect_fast(0, 0, 128, HUD_H, COL_BLUE);
    draw_text_c(20, "SPACE RAIDERS", COL_RED, 2);
    draw_text_c(18, "SPACE RAIDERS", COL_YELLOW, 2);
    draw_text_c(32, "MC-1000", COL_GREEN, 2);
    draw_showcase_alien(0, 24, 50);
    draw_showcase_alien(1, 48, 50);
    draw_showcase_alien(3, 72, 50);
    draw_showcase_alien(4, 96, 50);
    draw_text(36, 64, "30 PONTOS", COL_GREEN, 1);
    draw_text(36, 72, "20 PONTOS", COL_GREEN, 1);
    draw_text(36, 80, "10 PONTOS", COL_GREEN, 1);
    draw_showcase_alien(0, 24, 62);
    draw_showcase_alien(1, 24, 70);
    draw_showcase_alien(4, 24, 78);
    draw_shields();
    shield_dirty = 0;
    draw_player();
    draw_text_c(96, "O P MOVE  M ATIRA", COL_GREEN, 1);
    draw_text_c(106, "UM TIRO POR VEZ", COL_GREEN, 1);
    draw_text_c(120, "MARCELO COELHO SILVA", COL_YELLOW, 1);
    draw_text_c(128, "OAB-ES 28266", COL_YELLOW, 1);
    if (hi_score > 0) {
        draw_text(30, 140, "RECORDE", COL_GREEN, 1);
        draw_num(62, 140, hi_score, 6, COL_YELLOW);
    }
#endif
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 0;
    draw_title();
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE)) {
                control_joystick_mode =
                    input_fire_joy && !input_fire_key;
                return;
            }
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
#if VIDEO_SG6
            rect_fast(0, 180, 128, 12, COL_BLUE);
            if ((frame_no >> 4) & 1)
                draw_text_c(45, "M OU FOGO COMECA", COL_YELLOW, 1);
#else
            rect_fast(8, 152, 112, 7, COL_BLUE);
            if ((frame_no >> 4) & 1)
                draw_text_c(153, "M TECLADO - FOGO JOYSTICK",
                            COL_YELLOW, 1);
#endif
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 2;
#if VIDEO_SG6
    rect_fast(16, 48, 96, 96, COL_GREEN);
    rect_fast(20, 52, 88, 88, COL_BLUE);
    draw_text_c(15, "FIM DE JOGO", COL_YELLOW, 1);
    draw_text(16, 22, "PONTOS", COL_GREEN, 1);
    draw_num(42, 22, score, 6, COL_YELLOW);
    draw_text(16, 28, "ABATES", COL_GREEN, 1);
    draw_num(42, 28, (unsigned int)kills, 3, COL_YELLOW);
    draw_text_c(34, "FOGO VOLTA", COL_GREEN, 1);
#else
    erase_movers();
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
#endif
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE))
                return;
        }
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
    z80_outp(0x80, VIDEO_PORT);     /* MC6847 CG6/RG6/SG6 */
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
