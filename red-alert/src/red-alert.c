/*
 * RED ALERT ZX81 -> CCE MC-1000
 * -----------------------------
 * TROCA DECLARADA: o titulo pedido foi GoldenEye
 * 007, mas nao se confirmou edicao ZX81 nas
 * descricoes publicas consultadas: GoldenEye 007
 * e o jogo da Rare para Nintendo 64 (1997), sem
 * edicao ZX81. Escolheu-se outro titulo ZX81
 * confirmado e ainda nao convertido, de acao
 * aerea: RED ALERT (Softsync, 1982, ZX81/Timex
 * 16K; na Inglaterra vendido pela Quicksilva
 * como Scramble). Descricoes publicas (resenha
 * contemporanea) o descrevem como jogo no estilo
 * Defender: paisagem aleatoria de montanhas e
 * vales rolando na base da tela, bandos de naves
 * alienigenas vindo de frente, que tentam
 * destruir voce com misseis, ataques kamikaze e
 * forcando desvio ate bater numa montanha ou no
 * topo da tela. Recriacao original, escrita do
 * zero em C (z88dk, +mc1000), a partir dessa
 * descricao. Nenhuma ROM foi baixada e nenhum
 * codigo, texto, desenho ou som de edicao alguma
 * foi copiado. Adaptacoes declaradas: cota de
 * abates por onda, pontos, vidas, habilidade
 * 1-5, ritmo dos alienigenas/misseis, mergulho
 * kamikaze ao aproximar e bonus de onda sao
 * desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 65 do conjunto ZX 81 - MC 1000. Modo
 * de jogo do MC-1000 (-subtype=gaming, TLOAD,
 * pagina de variaveis reinicializada, placar
 * espelhado, IRQ da ROM nao encadeada, tick
 * proprio de 368 Hz), matriz do teclado direto
 * pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (sprites so
 * redesenhados quando mudam de posicao, terreno
 * so nas colunas que mudam com a rolagem), quem
 * comeca escolhe teclado/joystick (Q e baixo do
 * joystick 1). Tres versoes: CG6 colorida
 * (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E) e
 * blocos SG6 (-DSG6, 64x48, $80=$60; A/S global,
 * sem misturar texto com blocos, placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS abaixo de $4000 (16 KB). Sem soma de
 * comparacoes booleanas.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG     4
#define C_TXT    1
#define C_STAR   1
#define C_DRONE   3
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   1
#define C_SHIP2    3
#define C_GOLD   1
#define C_GROUND  0
#define C_FLAME 3
#define C_EYE    4
#define C_PANEL  4
#define C_PTXT   1
#define C_DARK  4
#define C_LAND   0
#define C_DETAIL 1
#define C_HILL   1
#define C_WATER  2
#define C_ENEMY  1
#define C_WAVE   1
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_STAR   0
#define C_DRONE   0
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   0
#define C_SHIP2    0
#define C_GOLD   0
#define C_GROUND  0
#define C_FLAME 0
#define C_EYE    1
#define C_PANEL  0
#define C_PTXT   1
#define C_DARK  1
#define C_LAND   0
#define C_DETAIL 0
#define C_HILL   1
#define C_WATER  0
#define C_ENEMY  1
#define C_WAVE   1
#define BG_BYTE  0xFF
#else
#define C_BG     2
#define C_TXT    1
#define C_STAR   1
#define C_DRONE   3
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   1
#define C_SHIP2    3
#define C_GOLD   1
#define C_GROUND  0
#define C_FLAME 3
#define C_EYE    2
#define C_PANEL  3
#define C_PTXT   1
#define C_DARK  2
#define C_LAND   0
#define C_DETAIL 1
#define C_HILL   1
#define C_WATER  2
#define C_ENEMY  1
#define C_WAVE   1
#define BG_BYTE  0xAA
#endif

#define C_WALLC C_DRONE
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

static const unsigned char font[44][5] = {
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,4,2,1,1},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/\\";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

#ifndef SG6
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
 * Y5 (0xDF): M=02   Y4 (0xEF): espaco=08.
 * Matriz completa p/ teclas de evento: linha r pelo
 * latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco) /
 * 01234567 / 89:;,-./ */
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

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0xDF) & 0x02) {         /* M = atira */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = atira */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;  /* 6 */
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

static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* zumbi no poco */
    {128,5,96,5,64,5,48,12},            /* onda limpa */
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

#ifdef SG6
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = 0;
        if (*s >= 'A' && *s <= 'Z') g = mini[*s - 'A'];
        if (*s >= '0' && *s <= '9') g = mini[26 + *s - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif

static void draw_small_centered(int y, const char *s)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#else
    int x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#endif
}
static void txt2(int y, int ysg, const char *s)
{
#ifdef SG6
    char buf[16];
    int i;
    for (i = 0; i < 15 && s[i]; i++)
        buf[i] = s[i];
    buf[i] = 0;
    mini_centered(ysg, buf);
    (void)y;
#else
    draw_small_centered(y, s);
    (void)ysg;
#endif
}
static void big_title(const char *s)
{
#ifdef SG6
    mini_centered(1, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 4, s, C_TXT, 2);
#endif
}
static void num_buf(char *buf, const char *pre, int v,
                    const char *post)
{
    char num[10];
    scopy(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
    scat(buf, post);
}





/* ---------------- o jogo ----------------------------------------
 * RED ALERT (Softsync/Quicksilva, ZX81 16K): voo
 * lateral estilo Defender sobre montanhas que
 * rolam; alienigenas vem de frente, atiram
 * misseis, mergulham kamikaze e forcando desvio
 * podem fazer voce bater na montanha ou no topo.
 * Esquerda/direita viram e aceleram (a paisagem
 * rola), cima/baixo mudam a altitude, M/fogo
 * atira. Abater a cota fecha a onda com bonus e
 * abre outra mais rapida. Sem soma de
 * comparacoes booleanas. */
#define MAX_ALIEN 5
#define MAX_BULLET 4
#define MAX_MISSILE 4
#define SEG_W 4
#define NSEG 32
int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int level, lives, ship_x, ship_y, facing, kills, quota;
int cam, won, frame_no, invuln, spawn_timer, fire_cool;
int alien_x[MAX_ALIEN], alien_y[MAX_ALIEN];
int alien_vx[MAX_ALIEN], alien_vy[MAX_ALIEN];
int alien_on[MAX_ALIEN], alien_age[MAX_ALIEN];
int bullet_x[MAX_BULLET], bullet_y[MAX_BULLET];
int bullet_vx[MAX_BULLET], bullet_on[MAX_BULLET];
int missile_x[MAX_MISSILE], missile_y[MAX_MISSILE];
int missile_vx[MAX_MISSILE], missile_on[MAX_MISSILE];
unsigned char heights[64];      /* altura da montanha por segmento */
static int prev_ship_x, prev_ship_y, prev_facing;
static int prev_alien_x[MAX_ALIEN], prev_alien_y[MAX_ALIEN];
static int prev_alien_on[MAX_ALIEN];
static int prev_bullet_x[MAX_BULLET], prev_bullet_y[MAX_BULLET];
static int prev_bullet_on[MAX_BULLET];
static int prev_missile_x[MAX_MISSILE], prev_missile_y[MAX_MISSILE];
static int prev_missile_on[MAX_MISSILE];
static int prev_top[NSEG];
static int prev_input, hud_dirty, sfx_timer, seed_counter;
static unsigned int rng_state;
static char msg[28];
static int msg_timer;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void refresh_score(void)
{
    mirror_score();
    hud_dirty = 1;
}
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}
static void set_msg(const char *s)
{
    scopy(msg, s);
    msg_timer = 240;
    hud_dirty = 1;
}
#ifndef SG6
#define fast_text(x,y,s,c) draw_text_xy(x,y,s,c,1)
#endif

static int terrain_top_at(int sx)
{
    int seg = ((cam >> 2) + (sx >> 2)) & 63;
    return 188 - heights[seg];
}

/* redesenha so as colunas do terreno que mudaram */
static void draw_terrain(void)
{
    int i, top, x;
    for (i = 0; i < NSEG; i++) {
        x = i * SEG_W;
        top = terrain_top_at(x);
        if (top == prev_top[i])
            continue;
        if (top > prev_top[i])
            rect(x, prev_top[i], SEG_W, top - prev_top[i], C_BG);
        else
            rect(x, top, SEG_W, prev_top[i] - top, C_GROUND);
        rect(x, top, SEG_W, 2, C_DETAIL);
        prev_top[i] = top;
    }
}
static void repair_terrain(int x, int y, int w, int h)
{
    int i, top, sx, y0, y1;
    for (i = 0; i < NSEG; i++) {
        sx = i * SEG_W;
        if (sx + SEG_W <= x || sx >= x + w)
            continue;
        top = prev_top[i];
        y0 = y > top ? y : top;
        y1 = y + h;
        if (y1 > 192) y1 = 192;
        if (y1 > y0) {
            rect(sx, y0, SEG_W, y1 - y0, C_GROUND);
            if (y0 <= top + 1)
                rect(sx, top, SEG_W, 2, C_DETAIL);
        }
    }
}
static void erase_box(int x, int y, int w, int h)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    rect_el((x >> 1) - 2, y >> 2, (w >> 1) + 5, (h >> 2) + 2,
            C_BG);
#else
    rect(x, y, w, h, C_BG);
#endif
    repair_terrain(x, y, w, h);
}

static void draw_ship_at(int x, int y, int dir)
{
#ifdef SG6
    int ex = x >> 1, ey = y >> 2;
    rect_el(ex + 2, ey, 3, 1, C_SHIP2);
    rect_el(ex, ey + 1, 7, 1, C_SHIP);
    if (dir > 0) {
        rect_el(ex + 7, ey + 1, 2, 1, C_SHIP2);
        rect_el(ex - 2, ey + 1, 2, 1, C_FLAME);
    } else {
        rect_el(ex - 2, ey + 1, 2, 1, C_SHIP2);
        rect_el(ex + 7, ey + 1, 2, 1, C_FLAME);
    }
    return;
#endif
    /* nave de perfil - desenho proprio */
    if (dir > 0) {
        rect(x, y + 3, 14, 4, C_SHIP);
        rect(x + 10, y + 4, 5, 2, C_SHIP2);
        rect(x + 4, y, 6, 3, C_SHIP2);
        rect(x, y, 3, 3, C_SHIP);
        rect(x - 4, y + 4, 4, 2, C_FLAME);
    } else {
        rect(x, y + 3, 14, 4, C_SHIP);
        rect(x - 1, y + 4, 5, 2, C_SHIP2);
        rect(x + 4, y, 6, 3, C_SHIP2);
        rect(x + 11, y, 3, 3, C_SHIP);
        rect(x + 14, y + 4, 4, 2, C_FLAME);
    }
}
static void draw_alien_at(int x, int y)
{
#ifdef SG6
    int ex = x >> 1, ey = y >> 2;
    rect_el(ex + 2, ey, 3, 1, C_DRONE2);
    rect_el(ex, ey + 1, 7, 1, C_DRONE);
    rect_el(ex + 1, ey + 2, 1, 1, C_GOLD);
    rect_el(ex + 3, ey + 2, 1, 1, C_GOLD);
    rect_el(ex + 5, ey + 2, 1, 1, C_GOLD);
    return;
#endif
    /* disco voador - desenho proprio */
    rect(x + 3, y, 8, 3, C_DRONE2);
    rect(x, y + 3, 14, 3, C_DRONE);
    rect(x + 2, y + 6, 2, 2, C_GOLD);
    rect(x + 6, y + 6, 2, 2, C_GOLD);
    rect(x + 10, y + 6, 2, 2, C_GOLD);
}

static void draw_hud(void)
{
    char buf[48];
    char num[10];
    rect(0, 0, 128, 24, C_PANEL);
#ifdef SG6
    num_buf(buf, "O", level, " V");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " P");
    num_to_str(num, (int)score); scat(buf, num);
    scat(buf, " A");
    num_to_str(num, kills); scat(buf, num);
    scat(buf, " ");
    num_to_str(num, quota); scat(buf, num);
    mini_text(1, 1, buf, C_PTXT);
#else
    num_buf(buf, "ONDA ", level, " VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " PONTOS ");
    num_to_str(num, (int)score); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    num_buf(buf, "ABATES ", kills, "/");
    num_to_str(num, quota); scat(buf, num);
    scat(buf, "  ");
    scat(buf, msg_timer > 0 ? msg : "CUIDADO COM A MONTANHA");
    fast_text(2, 13, buf, C_PTXT);
#endif
    hud_dirty = 0;
}

static void draw_field(void)
{
    int i;
    clear_screen();
    for (i = 0; i < NSEG; i++)
        prev_top[i] = 192;
    draw_terrain();
    draw_hud();
    draw_ship_at(ship_x, ship_y, facing);
    prev_ship_x = ship_x; prev_ship_y = ship_y;
    prev_facing = facing;
    for (i = 0; i < MAX_ALIEN; i++) {
        prev_alien_on[i] = 0;
        if (alien_on[i]) {
            draw_alien_at(alien_x[i], alien_y[i]);
            prev_alien_x[i] = alien_x[i];
            prev_alien_y[i] = alien_y[i];
            prev_alien_on[i] = 1;
        }
    }
    for (i = 0; i < MAX_BULLET; i++) {
        prev_bullet_on[i] = 0;
        prev_missile_on[i] = 0;
    }
}

static void draw_title(void)
{
    char buf[40];
    int i;
    clear_screen();
#ifdef SG6
    mini_centered(1, "RED ALERT");
#else
    big_title("RED ALERT");
#endif
    for (i = 0; i < 24; i++)
        rect((i * 37) % 124, 30 + (i * 29) % 34, 2, 2, C_STAR);
    /* montanhas do titulo */
#ifndef SG6
    for (i = 0; i < NSEG; i++) {
        int top = 166 + ((i * 13) % 12);
        rect(i * SEG_W, top, SEG_W, 192 - top, C_GROUND);
        rect(i * SEG_W, top, SEG_W, 2, C_DETAIL);
    }
#endif
#ifdef SG6
    draw_ship_at(24, 52, 1);
    draw_alien_at(84, 44);
    draw_alien_at(96, 64);
#else
    draw_ship_at(24, 76, 1);
    draw_alien_at(84, 66);
    draw_alien_at(96, 92);
#endif
    txt2(112, 25, "DEFENDA O VALE");
    txt2(122, 29, "DOS ALIENIGENAS");
    num_buf(buf, "HABILIDADE ", start_skill, " - D MUDA");
    txt2(134, 33, buf);
    txt2(144, 37, "M COMECA");
#ifndef SG6
    txt2(154, 40, "FOGO COMECA NO JOYSTICK");
    txt2(164, 42, "H AJUDA");
#endif
#ifdef SG6
    mini_centered(41, "PREPARADO POR");
    mini_centered(45, "MARCELO C SILVA");
#elif defined(MONO)
    rect(0, 192 - 16, 128, 16, C_BG);
    draw_text_xy(38, 178, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 186, "MARCELO COELHO SILVA", 0, 1);
#else
    rect(0, 192 - 16, 128, 16, 3);
    txt2(178, 44, "PREPARADO POR");
    txt2(186, 46, "MARCELO COELHO SILVA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt2(36, 7, "5 E 8 VIRAM E VOAM");
    txt2(48, 11, "7 SOBE 6 DESCE");
    txt2(60, 15, "M ATIRA");
    txt2(72, 19, "A PAISAGEM ROLA");
    txt2(84, 23, "ALIENIGENAS ATIRAM");
    txt2(96, 27, "E MERGULHAM EM VOCE");
    txt2(108, 31, "NAO BATA NA MONTANHA");
    txt2(120, 35, "NEM NO TOPO DA TELA");
    txt2(132, 39, "ABATA A COTA DA ONDA");
    txt2(144, 42, "PARA AVANCAR");
}

static void end_game(const char *why)
{
    char buf[48];
    char num[10];
    game_state = 3;
    clear_screen();
    draw_line(0, "NAVE PERDIDA", C_TXT);
    draw_alien_at(57, 56);
    draw_alien_at(40, 76);
    draw_alien_at(74, 76);
    txt2(104, 25, why);
    num_buf(buf, "ONDA ", level, " PONTOS ");
    num_to_str(num, (int)score); scat(buf, num);
    txt2(116, 29, buf);
    num_buf(buf, "ABATES ", kills, "");
    txt2(128, 33, buf);
    txt2(144, 37, "M JOGA DE NOVO");
    txt2(156, 41, "X VOLTA AO TITULO");
    sfx_doom();
}

static void to_title(void)
{
    game_state = 0;
    draw_title();
}

static void gen_heights(void)
{
    int i, h;
    h = 14;
    for (i = 0; i < 64; i++) {
        h += (int)(rnd() % 9) - 4;
        if (h < 6) h = 6;
        if (h > 34) h = 34;
        heights[i] = (unsigned char)h;
    }
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAX_ALIEN; i++) alien_on[i] = 0;
    for (i = 0; i < MAX_BULLET; i++) bullet_on[i] = 0;
    for (i = 0; i < MAX_MISSILE; i++) missile_on[i] = 0;
}

static void spawn_alien(void)
{
    int i, speed;
    for (i = 0; i < MAX_ALIEN; i++) {
        if (alien_on[i])
            continue;
        speed = 1 + skill / 2 + level / 3;
        if (speed > 3) speed = 3;
        alien_on[i] = 1;
        alien_age[i] = 0;
        alien_y[i] = 34 + (int)(rnd() % 84);
        if (facing > 0) {
            alien_x[i] = 116;
            alien_vx[i] = -speed;
        } else {
            alien_x[i] = 0;
            alien_vx[i] = speed;
        }
        alien_vy[i] = 0;
        return;
    }
}

static void new_wave(void)
{
    gen_heights();
    cam = 0;
    ship_x = 28; ship_y = 70; facing = 1;
    quota = 6 + level * 2;
    kills = 0;
    invuln = 90;
    spawn_timer = 20;
    fire_cool = 0;
    clear_entities();
    spawn_alien();
    spawn_alien();
    set_msg("ALERTA VERMELHO");
    draw_field();
}

static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    skill = start_skill;
    score = 0;
    level = 1;
    lives = 3;
    won = 0;
    prev_input = 0;
    game_state = 2;
    refresh_score();
    new_wave();
}

static void crash(const char *why)
{
    lives--;
    sfx_doom();
    if (lives <= 0) {
        won = 0;
        end_game(why);
        return;
    }
    set_msg(why);
    ship_x = 28; ship_y = 70; facing = 1;
    invuln = 120;
    clear_entities();
    spawn_timer = 40;
    draw_field();
    hud_dirty = 1;
}

static void fire_bullet(void)
{
    int i;
    if (fire_cool > 0)
        return;
    for (i = 0; i < MAX_BULLET; i++) {
        if (bullet_on[i])
            continue;
        bullet_on[i] = 1;
        bullet_y[i] = ship_y + 4;
        if (facing > 0) {
            bullet_x[i] = ship_x + 16;
            bullet_vx[i] = 6;
        } else {
            bullet_x[i] = ship_x - 6;
            bullet_vx[i] = -6;
        }
        fire_cool = 9;
        blip(90);
        return;
    }
}

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw <= bx) return 0;
    if (bx + bw <= ax) return 0;
    if (ay + ah <= by) return 0;
    if (by + bh <= ay) return 0;
    return 1;
}

static void wave_done(void)
{
    int bonus = 300 + level * 100 + lives * 50;
    score += (unsigned int)bonus;
    level++;
    won = 1;
    sfx_fanfare();
    refresh_score();
    new_wave();
    set_msg("ONDA LIMPA - BONUS");
    hud_dirty = 1;
}

static void update_game(int input, int fire_held)
{
    int i, j, dx;
    prev_input = input;
    frame_no++;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) hud_dirty = 1;
    }
    if (fire_cool > 0) fire_cool--;
    if (invuln > 0) invuln--;

    /* voo: esquerda/direita viram e rolam a paisagem */
    if (input & MOVE_RIGHT) {
        facing = 1;
        if (ship_x < 84) ship_x += 2;
        else cam += 3;
    }
    if (input & MOVE_LEFT) {
        facing = -1;
        if (ship_x > 30) ship_x -= 2;
        else cam -= 3;
    }
    if (cam < 0) cam += 256;
    if (cam >= 256) cam -= 256;
    if (input & MOVE_UP) ship_y -= 2;
    if (input & MOVE_DOWN) ship_y += 2;
    if (fire_held)
        fire_bullet();

    /* topo e montanha sao mortais (descricao) */
    if (invuln == 0) {
        if (ship_y <= 26) {
            crash("BATEU NO TOPO");
            return;
        }
        if (ship_y + 8 >= terrain_top_at(ship_x + 7)) {
            crash("BATEU NA MONTANHA");
            return;
        }
    }
    if (ship_y < 26) ship_y = 26;
    if (ship_y > 176) ship_y = 176;

    /* surgimento dos alienigenas */
    if (spawn_timer > 0)
        spawn_timer--;
    else {
        spawn_alien();
        spawn_timer = 150 - skill * 14 - level * 6;
        if (spawn_timer < 45) spawn_timer = 45;
    }

    /* alienigenas: vem de frente, ondulam, mergulham
     * kamikaze ao aproximar e atiram misseis */
    for (i = 0; i < MAX_ALIEN; i++) {
        if (!alien_on[i])
            continue;
        alien_age[i]++;
        alien_x[i] += alien_vx[i];
        dx = ship_x - alien_x[i];
        if (dx < 0) dx = -dx;
        if (dx < 42) {
            /* kamikaze: mergulha na direcao da nave */
            if (alien_y[i] < ship_y) alien_vy[i] = 2;
            else if (alien_y[i] > ship_y) alien_vy[i] = -2;
            else alien_vy[i] = 0;
        } else {
            alien_vy[i] = ((alien_age[i] >> 3) & 1) ? 1 : -1;
        }
        alien_y[i] += alien_vy[i];
        if (alien_y[i] < 28) alien_y[i] = 28;
        if (alien_y[i] > 140) alien_y[i] = 140;
        if (alien_x[i] < -16 || alien_x[i] > 130) {
            alien_on[i] = 0;
            continue;
        }
        if ((alien_age[i] % (90 - skill * 8)) == 40) {
            for (j = 0; j < MAX_MISSILE; j++) {
                if (missile_on[j])
                    continue;
                missile_on[j] = 1;
                missile_y[j] = alien_y[i] + 4;
                if (ship_x < alien_x[i]) {
                    missile_x[j] = alien_x[i] - 6;
                    missile_vx[j] = -4;
                } else {
                    missile_x[j] = alien_x[i] + 15;
                    missile_vx[j] = 4;
                }
                blip(300);
                break;
            }
        }
        if (invuln == 0
            && overlap(ship_x, ship_y, 15, 8,
                       alien_x[i], alien_y[i], 14, 8)) {
            crash("KAMIKAZE ALIENIGENA");
            return;
        }
    }

    /* tiros da nave */
    for (i = 0; i < MAX_BULLET; i++) {
        if (!bullet_on[i])
            continue;
        bullet_x[i] += bullet_vx[i];
        if (bullet_x[i] < -6 || bullet_x[i] > 130) {
            bullet_on[i] = 0;
            continue;
        }
        for (j = 0; j < MAX_ALIEN; j++) {
            if (!alien_on[j])
                continue;
            if (overlap(bullet_x[i], bullet_y[i], 5, 2,
                        alien_x[j], alien_y[j], 14, 8)) {
                bullet_on[i] = 0;
                alien_on[j] = 0;
                kills++;
                score += 100;
                sfx_enc();
                refresh_score();
                set_msg("ALIENIGENA ABATIDO");
                if (kills >= quota) {
                    wave_done();
                    return;
                }
                break;
            }
        }
    }

    /* misseis alienigenas */
    for (i = 0; i < MAX_MISSILE; i++) {
        if (!missile_on[i])
            continue;
        missile_x[i] += missile_vx[i];
        if (missile_x[i] < -6 || missile_x[i] > 130) {
            missile_on[i] = 0;
            continue;
        }
        if (invuln == 0
            && overlap(ship_x, ship_y, 15, 8,
                       missile_x[i], missile_y[i], 5, 2)) {
            crash("MISSIL ALIENIGENA");
            return;
        }
    }

    /* desenho incremental */
    draw_terrain();
    if (1) {
        erase_box(prev_ship_x - 4, prev_ship_y, 23, 8);
        if (invuln == 0 || ((frame_no >> 2) & 1))
            draw_ship_at(ship_x, ship_y, facing);
        prev_ship_x = ship_x; prev_ship_y = ship_y;
        prev_facing = facing;
    }
    for (i = 0; i < MAX_ALIEN; i++) {
        if (prev_alien_on[i]
            && (!alien_on[i]
                || prev_alien_x[i] != alien_x[i]
                || prev_alien_y[i] != alien_y[i]))
            erase_box(prev_alien_x[i], prev_alien_y[i], 14, 8);
        if (alien_on[i]
            && (!prev_alien_on[i]
                || prev_alien_x[i] != alien_x[i]
                || prev_alien_y[i] != alien_y[i]))
            draw_alien_at(alien_x[i], alien_y[i]);
        prev_alien_on[i] = alien_on[i];
        prev_alien_x[i] = alien_x[i];
        prev_alien_y[i] = alien_y[i];
    }
    for (i = 0; i < MAX_BULLET; i++) {
        if (prev_bullet_on[i])
            erase_box(prev_bullet_x[i], prev_bullet_y[i], 5, 2);
        if (bullet_on[i])
            rect(bullet_x[i], bullet_y[i], 5, 2, C_GOLD);
        prev_bullet_on[i] = bullet_on[i];
        prev_bullet_x[i] = bullet_x[i];
        prev_bullet_y[i] = bullet_y[i];
    }
    for (i = 0; i < MAX_MISSILE; i++) {
        if (prev_missile_on[i])
            erase_box(prev_missile_x[i], prev_missile_y[i], 5, 2);
        if (missile_on[i])
            rect(missile_x[i], missile_y[i], 5, 2, C_DRONE);
        prev_missile_on[i] = missile_on[i];
        prev_missile_x[i] = missile_x[i];
        prev_missile_y[i] = missile_y[i];
    }
    if (hud_dirty)
        draw_hud();
}

static void gaming_mode_init(void);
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
    int i;
    game_state = 0;
    score = 0;
    skill = 1;
    start_skill = 1;
    level = 1;
    lives = 3;
    ship_x = 28; ship_y = 70; facing = 1;
    kills = 0; quota = 8; cam = 0; won = 0; frame_no = 0;
    invuln = 0; spawn_timer = 0; fire_cool = 0;
    prev_input = 0; hud_dirty = 0; sfx_timer = 0;
    msg_timer = 0; seed_counter = 0;
    rng_state = 0xACE1U;
    clear_entities();
    for (i = 0; i < 64; i++)
        heights[i] = 14;
    scopy(msg, "");
    control_joystick_mode = 0;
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
        int input, fire_held, fire_edge;
        static int fire_prev_g;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (sfx_timer > 0) {
            sfx_timer--;
            if (sfx_timer == 0) {
                ay_tone(0, 0, 0);
                ay_noise(16, 0);
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_skill++;
                if (start_skill > 5)
                    start_skill = 1;
                draw_title();
                blip(192);
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_game();
                fire_prev_g = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            }
            if (game_state == 2)
                update_game(input, fire_held);
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'))) {
                start_game();
                fire_prev_g = 1;
            }
        }
        frame_wait();
    }
    return 0;
}
