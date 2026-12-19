/*
 * SUPER INVASION MC-1000 - conversao para o CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do classico
 * Super Invasion (SoftSync, 1981, para ZX80/ZX81 de 1K,
 * anunciado na revista SYNC de nov/dez de 1981): jogo em
 * linguagem de maquina, sem cintilacao, com tres niveis
 * de jogo, em que o jogador desloca a nave para a
 * esquerda e para a direita e dispara lasers contra os
 * invasores que atacam, desviando dos lasers mortais
 * deles; quando surge o vencedor, o jogo se reinicia
 * sozinho e a batalha recomeca (a fita trazia tambem
 * uma versao de 2K mais elaborada). Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som original foi
 * copiado; formacao, valores, desenhos e sons sao
 * originais, feitos para o hardware do MC-1000.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 13 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-12: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental. Tres versoes do mesmo
 * fonte: CG6 colorida (principal, 128x192, 4 cores
 * CSS=0, porta $80=$98: espaco azul, fileiras verde,
 * amarela e vermelha, nave amarela), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E, como no ZX81) e blocos SG6 (-DSG6,
 * 64x48 elementos, $80=$60, letras de bloco; A/S
 * global, sem misturar texto com blocos; EMU1000 nao
 * renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
 * Sem soma de comparacoes booleanas (o sccz80
 * miscompila esse padrao).
 */


#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_STAR    1
#define C_BULLET   3
#define C_INV0      0
#define C_INV1      3
#define C_INV2      1
#define C_EBULLET   3
#define C_GROUND   0
#define C_PLAYER  1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_STAR    0
#define C_BULLET   0
#define C_INV0      0
#define C_INV1      0
#define C_INV2      0
#define C_EBULLET   0
#define C_GROUND   0
#define C_PLAYER  0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_STAR    1
#define C_BULLET   3
#define C_INV0      0
#define C_INV1      3
#define C_INV2      1
#define C_EBULLET   3
#define C_GROUND   0
#define C_PLAYER  1
#define BG_BYTE   0xAA
#endif

/* ---------------- desenho basico ------------------------------- */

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

static void plot(int x, int y, unsigned char c)
{
    rect(x, y, 1, 1, c);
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
    int i, j;
    for (j = 0; j < eh; j++)
        for (i = 0; i < ew; i++)
            sg_plot_el(ex + i, ey + j, c);
}

/* retangulo em coordenadas logicas 128x192 */
static void rect(int x, int y, int w, int h, unsigned char c)
{
    int ew = w >> 1, eh = h >> 2;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
}

static void plot(int x, int y, unsigned char c)
{
    sg_plot_el(x >> 1, y >> 2, c);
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

static const unsigned char font[53][5] = {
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
    {3,6,2,3,6}, {5,2,7,2,5}, {0,2,7,2,0}, {0,0,0,0,2},
    {0,0,0,2,4}, {7,1,3,0,2}, {1,1,2,4,4}, {5,1,2,4,5},
    {1,2,2,2,1}, {4,2,2,2,4}, {4,2,1,2,4}, {1,2,4,2,1},
    {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:$*+.,?/%()><=";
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
static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    rect(x + col * scale, y + r * scale,
                         scale, scale, c);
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
    int x = (64 - slen(s) * 4) / 2;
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

/* Entrada: teclado O/P ou 5/8 (setas do ZX81) deslocam a
 * nave, M/espaco/0 disparam. Joystick 1: esquerda/direita
 * e fogo. Quem comeca escolhe o modo: M/espaco/0 =
 * teclado, fogo = joystick (a tecla 9 divide a linha do
 * fogo, por isso nao comeca partida pelo teclado). No
 * titulo, 1/2/3 escolhem o nivel e H abre a ajuda. */
static int digit_down(int d)
{
    if (d <= 7)
        return (scan_line((unsigned char)~(1 << d)) & 0x10) != 0;
    return (scan_line((unsigned char)~(1 << (d - 8))) & 0x20) != 0;
}

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
        return input;
    }
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (digit_down(5)) input |= MOVE_LEFT;
    if (digit_down(8)) input |= MOVE_RIGHT;
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {                      /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (digit_down(0)) {
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    return input;
}

/* ---------------- som pelo AY-3-8910 (nao bloqueante) -------- */

static int sfx_timer, sfx_kind, sfx_period;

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
    sfx_timer = 0;
}

/* 1 laser 2 explosao 3 impacto na nave 4 onda 5 fim */
static void sfx_start(int kind)
{
    if (sfx_timer > 0 && sfx_kind == 2 && kind == 1)
        return;
    sfx_kind = kind;
    if (kind == 1) { sfx_timer = 6;  sfx_period = 140; }
    if (kind == 2) { sfx_timer = 18; sfx_period = 420; }
    if (kind == 3) { sfx_timer = 14; sfx_period = 300; }
    if (kind == 4) { sfx_timer = 30; sfx_period = 220; }
    if (kind == 5) { sfx_timer = 40; sfx_period = 180; }
}

static void sfx_tick(void)
{
    if (sfx_timer <= 0)
        return;
    sfx_timer--;
    if (sfx_timer <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
        return;
    }
    if (sfx_kind == 1)
        sfx_period += 45;
    else if (sfx_kind == 4)
        sfx_period -= 4;
    else
        sfx_period += 12;
    if (sfx_period < 60) sfx_period = 60;
    if (sfx_period > 900) sfx_period = 900;
    ay_tone(0, sfx_period, 11);
    if (sfx_kind == 2 || sfx_kind == 3)
        ay_noise(9, 12);
}

/* ---------------- o jogo ----------------------------------------
 * Formacao de 5 colunas x 4 fileiras (20 invasores) marcha
 * de um lado para o outro e desce a cada virada na borda,
 * acelerando conforme e dizimada. A nave do jogador desliza
 * na base e dispara um laser por vez; os invasores revidam
 * com lasers que e preciso evitar. Tres niveis de jogo
 * (teclas 1/2/3 no titulo) mudam velocidade da marcha,
 * cadencia do fogo inimigo e altura inicial. Valores desta
 * conversao por fileira, de cima para baixo: 30/20/10/10.
 * Tres vidas; invasor que alcanca a base ou vida zero
 * encerra a batalha e, como no original, o jogo se
 * reinicia sozinho para o titulo. Limpar a formacao traz
 * a onda seguinte, mais baixa e mais rapida. */
#define COLS 5
#define ROWS 4
#define NINV 20
#define MAX_EB 3
#define NSTARS 36
#define PLAYER_Y 172
#define GROUND_Y 186

/* estados: 0 titulo 1 jogo 2 ajuda 3 fim 4 pausa/mensagem */
int game_state;
int score, hi_score, lives, level, wave, msg_kind;
int shots, kills, player_x, inv_alive;
int inv_x, inv_y, inv_dir, inv_timer;
int inv_state[NINV];
int bullet_active, bullet_x, bullet_y;
int fire_timer;
int eb_state[MAX_EB], eb_x[MAX_EB], eb_y[MAX_EB];

static int star_x[NSTARS], star_y[NSTARS], star_on[NSTARS];
static int frame_no, prev_fire, pause_timer, over_timer;
static int pplayer_x, pbullet_x, pbullet_y;
static int peb_x[MAX_EB], peb_y[MAX_EB];
static int hud_dirty, anim;
static unsigned int rng_state;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    int v = score / 10;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    v = hi_score / 10;
    if (v > 255) v = 255;
    *(volatile unsigned char *)0x0124 = (unsigned char)v;
}

static int inv_cx(int idx) { return inv_x + (idx % COLS) * 16; }
static int inv_cy(int idx) { return inv_y + (idx / COLS) * 13; }

static unsigned char inv_color(int row)
{
    if (row == 0) return C_INV2;
    if (row == 1) return C_INV1;
    return C_INV0;
}

static int inv_value(int row)
{
    if (row == 0) return 30;
    if (row == 1) return 20;
    return 10;
}

/* ---------------- desenho -------------------------------------- */

static void draw_stars(void)
{
    int i;
    for (i = 0; i < NSTARS; i++)
        if (star_on[i])
            plot(star_x[i], star_y[i], C_STAR);
}

static void draw_ground(void)
{
    rect(0, GROUND_Y, 128, 2, C_GROUND);
    rect(0, GROUND_Y + 4, 128, 2, C_GROUND);
}

static void draw_score_line(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect(0, 0, 128, 20, C_BG);
    num_to_str(buf, score);
    scat(buf, " V"); num_to_str(num, lives); scat(buf, num);
    scat(buf, " N"); num_to_str(num, level); scat(buf, num);
    scat(buf, " O"); num_to_str(num, wave); scat(buf, num);
    draw_text_xy(0, 0, buf, C_TXT, 1);
#else
    rect(0, 0, 128, 8, C_BG);
    scopy(buf, "PT ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " VIDAS "); num_to_str(num, lives); scat(buf, num);
    scat(buf, " NIVEL "); num_to_str(num, level); scat(buf, num);
    scat(buf, " ONDA "); num_to_str(num, wave); scat(buf, num);
    draw_text_xy(2, 1, buf, C_TXT, 1);
#endif
}

static void draw_hud(void)
{
    rect(0, 0, 128, 16, C_BG);
    draw_score_line();
    hud_dirty = 0;
}

/* invasor original 12x8, tres desenhos por fileira, com
 * pernas que alternam a cada passo da marcha */
static void draw_invader_at(int idx, int x, int y, int erase)
{
    int row = idx / COLS;
    unsigned char c = erase ? C_BG : inv_color(row);
    if (row == 0) {
        rect(x + 3, y, 6, 2, c);
        rect(x + 1, y + 2, 10, 3, c);
        if (anim) {
            rect(x, y + 5, 3, 2, c);
            rect(x + 9, y + 5, 3, 2, c);
        } else {
            rect(x + 2, y + 5, 3, 2, c);
            rect(x + 7, y + 5, 3, 2, c);
        }
    } else if (row == 1) {
        rect(x + 2, y, 2, 2, c);
        rect(x + 8, y, 2, 2, c);
        rect(x, y + 2, 12, 3, c);
        if (anim) {
            rect(x + 1, y + 5, 2, 3, c);
            rect(x + 9, y + 5, 2, 3, c);
        } else {
            rect(x + 4, y + 5, 4, 2, c);
        }
    } else {
        rect(x + 4, y, 4, 2, c);
        rect(x + 1, y + 2, 10, 4, c);
        if (anim) {
            rect(x, y + 6, 3, 2, c);
            rect(x + 9, y + 6, 3, 2, c);
        } else {
            rect(x + 3, y + 6, 6, 2, c);
        }
    }
}

static void draw_invader(int idx, int erase)
{
    draw_invader_at(idx, inv_cx(idx), inv_cy(idx), erase);
}

static void draw_formation(int erase)
{
    int i;
    for (i = 0; i < NINV; i++)
        if (inv_state[i])
            draw_invader(i, erase);
}

static void draw_player(int x, int erase)
{
    unsigned char c = erase ? C_BG : C_PLAYER;
    rect(x + 6, PLAYER_Y, 2, 3, c);
    rect(x + 3, PLAYER_Y + 3, 8, 3, c);
    rect(x, PLAYER_Y + 6, 14, 3, c);
    rect(x, PLAYER_Y + 9, 3, 2, c);
    rect(x + 11, PLAYER_Y + 9, 3, 2, c);
    if (!erase)
        plot(x + 6, PLAYER_Y + 4, C_BG);
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    draw_stars();
    draw_hud();
    draw_formation(0);
    draw_ground();
    draw_player(player_x, 0);
    pplayer_x = player_x;
    if (bullet_active) {
        rect(bullet_x, bullet_y, 2, 6, C_BULLET);
        pbullet_x = bullet_x;
        pbullet_y = bullet_y;
    }
    for (i = 0; i < MAX_EB; i++)
        if (eb_state[i]) {
            rect(eb_x[i], eb_y[i], 2, 6, C_EBULLET);
            peb_x[i] = eb_x[i];
            peb_y[i] = eb_y[i];
        }
}

static void draw_title(void)
{
    char buf[24], num[10];
    clear_screen();
    draw_stars();
    draw_line(0, "SUPER INVASION", C_TXT);
    draw_line(1, "ZX81 1981 1K", C_TXT);
    draw_line(3, "3 NIVEIS", C_TXT);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " (1-3)");
    draw_line(4, buf, C_TXT);
    draw_line(5, "30 20 10 10 PTS", C_TXT);
    draw_line(7, "O P OU 5 8 MOVE", C_TXT);
    draw_line(8, "M ESPACO 0 ATIRA", C_TXT);
    draw_line(9, "DESVIE DO LASER", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
    draw_line(11, "M/FOGO COMECA", C_TXT);
}

static void draw_level_line(void)
{
    char buf[24], num[10];
#ifdef SG6
    rect(0, 96, 128, 20, C_BG);
#else
    rect(0, line_y(4) - 2, 128, 14, C_BG);
#endif
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " (1-3)");
    draw_line(4, buf, C_TXT);
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "FORMACAO MARCHA", C_TXT);
    draw_line(3, "E DESCE NA BORDA", C_TXT);
    draw_line(4, "ACELERA AO CAIR", C_TXT);
    draw_line(5, "LASER DELES MATA", C_TXT);
    draw_line(6, "3 VIDAS", C_TXT);
    draw_line(7, "SE POUSAREM FIM", C_TXT);
    draw_line(8, "LIMPAR TRAZ ONDA", C_TXT);
    draw_line(9, "ONDA MAIS BAIXA", C_TXT);
    draw_line(11, "M/FOGO VOLTA", C_TXT);
}

static void draw_msg(void)
{
    char buf[24], num[10];
    rect(0, 84, 128, 24, C_BG);
    if (msg_kind == 1) {
        scopy(buf, "ONDA ");
        num_to_str(num, wave); scat(buf, num);
        draw_line(5, buf, C_TXT);
        draw_line(6, "DESCEM MAIS", C_TXT);
    } else if (msg_kind == 2) {
        draw_line(5, "NAVE ATINGIDA", C_TXT);
        scopy(buf, "VIDAS ");
        num_to_str(num, lives); scat(buf, num);
        draw_line(6, buf, C_TXT);
    }
}

static void draw_over(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_stars();
    if (msg_kind == 3)
        draw_line(2, "ELES POUSARAM", C_TXT);
    else
        draw_line(2, "SEM VIDAS", C_TXT);
    draw_line(3, "FIM DE JOGO", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(6, buf, C_TXT);
    scopy(buf, "ABATES ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(7, buf, C_TXT);
    draw_line(9, "REINICIA SO", C_TXT);
    draw_line(10, "M/FOGO VOLTA", C_TXT);
}

/* ---------------- partida --------------------------------------- */

static void init_stars(void)
{
    int i;
    for (i = 0; i < NSTARS; i++) {
        star_x[i] = rng() % 128;
        star_y[i] = 18 + (rng() % 160);
        star_on[i] = 1;
    }
}

static void clear_bullets(void)
{
    int i;
    bullet_active = 0;
    for (i = 0; i < MAX_EB; i++)
        eb_state[i] = 0;
}

static int step_interval(void)
{
    int base = 30 - level * 5 - wave * 2;
    int v = base - (NINV - inv_alive) / 2;
    if (v < 5) v = 5;
    return v;
}

static void start_wave(void)
{
    int i;
    for (i = 0; i < NINV; i++)
        inv_state[i] = 1;
    inv_alive = NINV;
    inv_x = 18;
    inv_y = 24 + level * 4 + (wave - 1) * 8;
    if (inv_y > 64) inv_y = 64;
    inv_dir = 1;
    inv_timer = step_interval();
    anim = 0;
    player_x = 57;
    clear_bullets();
    fire_timer = 50;
    game_state = 1;
    draw_scene();
}

static void new_game(void)
{
    score = 0;
    lives = 3;
    wave = 1;
    shots = 0;
    kills = 0;
    prev_fire = 1;
    mirror_score();
    start_wave();
}

static void game_over(int landed)
{
    if (score > hi_score)
        hi_score = score;
    mirror_score();
    msg_kind = landed ? 3 : 4;
    over_timer = 240;
    sfx_start(5);
    game_state = 3;
    draw_over();
}

static void player_hit(void)
{
    lives--;
    sfx_start(3);
    hud_dirty = 1;
    if (lives <= 0) {
        lives = 0;
        game_over(0);
        return;
    }
    clear_bullets();
    player_x = 57;
    msg_kind = 2;
    pause_timer = 70;
    game_state = 4;
    draw_scene();
    draw_msg();
}

static void wave_cleared(void)
{
    wave++;
    sfx_start(4);
    msg_kind = 1;
    pause_timer = 80;
    game_state = 4;
    draw_scene();
    draw_msg();
}

static void enemy_fire(void)
{
    int i, col, idx, slot;
    slot = -1;
    for (i = 0; i < MAX_EB; i++)
        if (!eb_state[i]) {
            slot = i;
            break;
        }
    if (slot < 0)
        return;
    for (i = 0; i < 6; i++) {
        col = rng() % COLS;
        idx = -1;
        {
            int r;
            for (r = ROWS - 1; r >= 0; r--)
                if (inv_state[r * COLS + col]) {
                    idx = r * COLS + col;
                    break;
                }
        }
        if (idx >= 0) {
            eb_state[slot] = 1;
            eb_x[slot] = inv_cx(idx) + 5;
            eb_y[slot] = inv_cy(idx) + 9;
            peb_x[slot] = eb_x[slot];
            peb_y[slot] = eb_y[slot];
            return;
        }
    }
}

static void step_formation(void)
{
    int i, minx, maxx, ox, oy, oanim;
    minx = 128;
    maxx = 0;
    for (i = 0; i < NINV; i++)
        if (inv_state[i]) {
            if (inv_cx(i) < minx) minx = inv_cx(i);
            if (inv_cx(i) + 12 > maxx) maxx = inv_cx(i) + 12;
        }
    ox = inv_x;
    oy = inv_y;
    oanim = anim;
    if (minx + inv_dir * 3 < 4 || maxx + inv_dir * 3 > 124) {
        inv_dir = -inv_dir;
        inv_y += 7;
    } else
        inv_x += inv_dir * 3;
    for (i = 0; i < NINV; i++)
        if (inv_state[i]) {
            anim = oanim;
            draw_invader_at(i, ox + (i % COLS) * 16,
                            oy + (i / COLS) * 13, 1);
            anim = !oanim;
            draw_invader(i, 0);
        }
    anim = !oanim;
}

static int formation_landed(void)
{
    int i;
    for (i = 0; i < NINV; i++)
        if (inv_state[i])
            if (inv_cy(i) + 8 >= PLAYER_Y - 2)
                return 1;
    return 0;
}

static void update_game(int input)
{
    int i;
    frame_no++;
    sfx_tick();
    /* nave */
    if (input & MOVE_LEFT) player_x -= 3;
    if (input & MOVE_RIGHT) player_x += 3;
    if (player_x < 2) player_x = 2;
    if (player_x > 112) player_x = 112;
    if ((input & MOVE_FIRE) && !prev_fire && !bullet_active) {
        bullet_active = 1;
        bullet_x = player_x + 6;
        bullet_y = PLAYER_Y - 7;
        pbullet_x = bullet_x;
        pbullet_y = bullet_y;
        shots++;
        sfx_start(1);
    }
    prev_fire = (input & MOVE_FIRE) != 0;
    /* marcha da formacao */
    inv_timer--;
    if (inv_timer <= 0) {
        step_formation();
        inv_timer = step_interval();
        if (formation_landed()) {
            game_over(1);
            return;
        }
    }
    /* fogo inimigo */
    fire_timer--;
    if (fire_timer <= 0) {
        enemy_fire();
        fire_timer = 64 - level * 12 - wave * 3 - (rng() % 24);
        if (fire_timer < 16) fire_timer = 16;
    }
    /* laser do jogador */
    if (bullet_active) {
        rect(pbullet_x, pbullet_y, 2, 6, C_BG);
        bullet_y -= 6;
        if (bullet_y < 14) {
            bullet_active = 0;
        } else {
            for (i = 0; i < NINV; i++) {
                if (!inv_state[i])
                    continue;
                if (bullet_x + 1 >= inv_cx(i))
                    if (bullet_x <= inv_cx(i) + 11)
                        if (bullet_y <= inv_cy(i) + 7)
                            if (bullet_y + 5 >= inv_cy(i)) {
                                inv_state[i] = 0;
                                inv_alive--;
                                kills++;
                                score += inv_value(i / COLS);
                                bullet_active = 0;
                                draw_invader(i, 1);
                                hud_dirty = 1;
                                mirror_score();
                                sfx_start(2);
                                break;
                            }
            }
            if (bullet_active) {
                rect(bullet_x, bullet_y, 2, 6, C_BULLET);
                pbullet_x = bullet_x;
                pbullet_y = bullet_y;
            }
        }
    }
    /* lasers inimigos */
    for (i = 0; i < MAX_EB; i++) {
        if (!eb_state[i])
            continue;
        rect(peb_x[i], peb_y[i], 2, 6, C_BG);
        eb_y[i] += 3 + level / 2;
        if (eb_y[i] > GROUND_Y - 6) {
            eb_state[i] = 0;
            draw_ground();
            continue;
        }
        if (eb_y[i] + 5 >= PLAYER_Y)
            if (eb_y[i] <= PLAYER_Y + 10)
                if (eb_x[i] + 1 >= player_x)
                    if (eb_x[i] <= player_x + 13) {
                        eb_state[i] = 0;
                        player_hit();
                        return;
                    }
        rect(eb_x[i], eb_y[i], 2, 6, C_EBULLET);
        peb_x[i] = eb_x[i];
        peb_y[i] = eb_y[i];
    }
    /* nave redesenhada so se moveu */
    if (player_x != pplayer_x) {
        draw_player(pplayer_x, 1);
        draw_player(player_x, 0);
        pplayer_x = player_x;
    }
    if ((frame_no & 15) == 0) {
        i = rng() % NSTARS;
        star_on[i] = !star_on[i];
        plot(star_x[i], star_y[i],
             star_on[i] ? C_STAR : C_BG);
    }
    if (hud_dirty)
        draw_hud();
    if (inv_alive <= 0)
        wave_cleared();
}

static void update_pause(void)
{
    sfx_tick();
    pause_timer--;
    if (pause_timer <= 0) {
        if (msg_kind == 1)
            start_wave();
        else {
            game_state = 1;
            prev_fire = 1;
            draw_scene();
        }
    }
}

/* ---------------- modo de jogo e partida ------------------------ */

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
    hi_score = 0;
    score = 0;
    lives = 3;
    level = 1;
    wave = 1;
    player_x = 57;
    inv_alive = 0;
    game_state = 0;
    control_joystick_mode = 0;
    prev_fire = 0;
    rng_state = 0x5EED;
    init_stars();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);               /* SG6, CSS=0 */
#elif defined(MONO)
    z80_outp(0x80, 0x9E);               /* RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);               /* CG6, CSS=0 */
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
        int input, fire_any, fire_edge;
        static int prev_any;
        if (game_state != 1 && game_state != 4)
            poll_input();
        input = read_input();
        fire_any = input_fire_key || input_fire_joy;
        fire_edge = fire_any && !prev_any;
        prev_any = fire_any;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 2;
                draw_help();
            } else if (ev_char >= '1' && ev_char <= '3') {
                level = ev_char - '0';
                draw_level_line();
            } else if (ev_char == 'M' || ev_char == '\\' ||
                       ev_char == '0') {
                control_joystick_mode = 0;
                prev_fire = 1;
                new_game();
            } else if (fire_edge && input_fire_joy) {
                control_joystick_mode = 1;
                prev_fire = 1;
                new_game();
            }
        } else if (game_state == 2) {
            if (fire_edge || ev_char == '0') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 1) {
            update_game(input);
        } else if (game_state == 4) {
            update_pause();
        } else if (game_state == 3) {
            /* como no original, reinicia sozinho */
            over_timer--;
            if (fire_edge || ev_char == '0' || over_timer <= 0) {
                game_state = 0;
                draw_title();
            }
        }
        frame_wait();
    }
    return 0;
}
