/*
 * KINGDOM ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: Kingdom,
 * de Andrew Johnson, listagem para T/S1000 e ZX81 publicada
 * em outubro de 1983 (tambem em cassete). Governar uma
 * aldeia estacao a estacao por cinco anos, repartindo a
 * populacao entre consertar o dique, plantar milho e
 * defender a aldeia dos ladroes; comeca com $1000, 1000
 * pessoas e 2500 sacas de milho; na primavera escolhem-se
 * as sacas a plantar; dique ou defesa abaixo de
 * populacao/2.2 traz enchente ou ladroes; milho plantado
 * abaixo de 2x a populacao traz fome; estoque abaixo de
 * 2x a populacao obriga a comprar milho a $15-19 a saca e
 * o excedente pode ser vendido a $5-9; vence quem termina
 * mais rico. Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM baixada, nenhum codigo/desenho/som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 37 do conjunto ZX 81 - MC 1000. Modo de jogo
 * (-subtype=gaming, TLOAD, pagina reinicializada, placar
 * espelhado, IRQ da ROM nao encadeada, tick 368 Hz),
 * matriz pelo AY com reg7 reescrito a cada varredura,
 * desenho incremental, quem comeca escolhe teclado/
 * joystick (Q e baixo do joystick 1). CG6 128x192 CSS=0
 * $80=$98, fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos; EMU1000
 * nao renderiza SG6). BSS < $4000. Sem soma de booleanos.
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
#define C_BG      4
#define C_TXT     1
#define C_WATER   2
#define C_GROUND  0
#define C_CORN    1
#define C_HOUSE   3
#define C_DYKE    3
#define C_ACC     0
#define C_DANGER  3
#define S_GROUND  0
#define S_HOUSE   1
#define S_CORN    1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WATER   0
#define C_GROUND  0
#define C_CORN    0
#define C_HOUSE   0
#define C_DYKE    0
#define C_ACC     0
#define C_DANGER  0
#define BG_BYTE   0xFF
#define S_GROUND  1
#define S_HOUSE   1
#define S_CORN    0
#else
#define C_BG      2
#define C_TXT     1
#define C_WATER   2
#define C_GROUND  0
#define C_CORN    1
#define C_HOUSE   3
#define C_DYKE    3
#define C_ACC     0
#define C_DANGER  3
#define BG_BYTE   0xAA
#define S_GROUND  0
#define S_HOUSE   1
#define S_CORN    1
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


#ifdef SG6
/* letras de bloco 3x3 (placar/painel SG6) */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (g[r * 2] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static int line_y(int row)
{
#ifdef SG6
    return row * 4;
#else
    return 6 + row * 16;
#endif
}

static void draw_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, line_y(row) + 1, s, c);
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
int key_m_held;
int key_space_held;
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
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    input_down_held = 0;
    if (y1 & 0x04) {                     /* Q / joystick desce */
        input |= MOVE_DOWN;
        input_down_held = 1;
    }
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (!control_joystick_mode) {
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;   /* O */
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;  /* P */
        key_m_held = 0;
        if (scan_line(0xDF) & 0x02) {                     /* M */
            input |= MOVE_FIRE;
            input_fire_key = 1;
            key_m_held = 1;
        }
        if (scan_line(0xFD) & 0x01) input |= MOVE_DOWN; /* A */
        key_space_held = 0;
        if (scan_line(0xEF) & 0x08) {        /* espaco */
            input |= MOVE_FIRE;
            input_fire_key = 1;
            key_space_held = 1;
        }
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xFE) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xDF) & 0x20) input |= MOVE_DOWN;  /* 6 */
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
    {64,3,96,3,192,6,255,4}             /* morte */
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
        beep(510, 9, 3);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)


/* ---------------- o jogo ----------------------------------------
 * KINGDOM (Andrew Johnson, listagem para T/S1000 e ZX81,
 * outubro de 1983; tambem em cassete): governar uma aldeia
 * estacao a estacao por cinco anos, repartindo a populacao
 * entre consertar o dique, plantar milho e defender a aldeia
 * dos ladroes. Comeca com $1000, 1000 pessoas e 2500 sacas de
 * milho; na primavera escolhem-se as sacas a plantar; dique ou
 * defesa abaixo de populacao/2.2 traz enchente ou ladroes;
 * milho plantado abaixo de 2x a populacao traz fome; estoque
 * abaixo de 2x a populacao obriga a comprar milho ($15-19 a
 * saca) e o excedente pode ser vendido ($5-9). Vence quem
 * termina mais rico. Recriacao original; nenhuma ROM baixada,
 * nenhum codigo/desenho/som original copiado.
 *
 * Adaptacao declarada: um jogador (o original aceita varios),
 * nivel 1-3 = reinado de 3/5/7 anos (padrao 5), alocacao por
 * setas/joystick em passos de 10/100, colheita no outono de
 * 3x as sacas plantadas limitada a 20 sacas por plantador da
 * primavera, consumo de meia saca por pessoa a cada estacao,
 * crescimento de 20% e juros de 9% por estacao com tetos de
 * 20000 pessoas e 30000 de milho/dinheiro (inteiro de 16 bits). */

int game_state;   /* 0 titulo 1 ajuda 2 alocacao 3 relatorio
                     4 comercio 5 fim */
int score, hi_score, skill, games, frame_no, last_input;
int year, season, years_total;      /* season 0 prim..3 inverno */
int pop, corn, money;
int alloc_workers[3];               /* dique, plantio, defesa */
int plant_sacks, plant_workers, field_idx, step_big;
int newcomers, price, trade_mode, trade_amt, trade_max;
int deaths_total, floods, thief_hits, starved_total;
int harvest_total, sold_total, bought_total, last_deaths;
int msg_id, ended_reason;           /* 0 reinado 1 vila vazia */
static unsigned int rng_state;
static int repeat_timer;
static char report[4][20];
static int report_n;

static const char *season_name[4] = {
    "PRIMAVERA", "VERAO", "OUTONO", "INVERNO"
};
static const char *field_name[4] = {
    "A DIQUE", "B PLANTIO", "C DEFESA", "D SACAS"
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int clamp_cap(int v, int cap)
{
    if (v > cap) return cap;
    if (v < 0) return 0;
    return v;
}

static void sync_score(void)
{
    score = money;
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

/* linha do painel (linhas 4..11; cena nas linhas 0..3) */
static void panel_clear(int row)
{
#ifdef SG6
    rect_el(0, row * 4, 64, 4, C_BG);
#else
    rect(0, 2 + row * 16, 128, 16, C_BG);
#endif
}

static void panel_line(int row, const char *s, unsigned char c,
                       int centered)
{
    int x;
    panel_clear(row);
#ifdef SG6
    x = centered ? (64 - slen(s) * 4) / 2 : 2;
    if (x < 0) x = 0;
    mini_text(x, row * 4 + 1, s, c);
#else
    x = centered ? (128 - slen(s) * 8) / 2 : 4;
    if (x < 0) x = 0;
    draw_text_xy(x, 4 + row * 16, s, c, 2);
#endif
}

/* cena da aldeia: rio, dique, casas, milharal (desenho proprio) */
static void draw_scene(int flooded)
{
#ifdef SG6
    int i;
    rect_el(0, 0, 64, 16, C_BG);              /* ceu preto */
    rect_el(54, 1, 5, 3, C_CORN);             /* sol */
    rect_el(0, 10, 64, 6, S_GROUND);          /* chao */
    rect_el(0, flooded ? 5 : 8, 10, flooded ? 11 : 8,
            C_WATER);                          /* rio */
    rect_el(10, 6, 3, 10, C_DYKE);            /* dique */
    for (i = 0; i < 3; i++) {                 /* casas */
        rect_el(16 + i * 9, 11, 6, 4, S_HOUSE);
        rect_el(15 + i * 9, 9, 8, 2, C_HOUSE);
    }
    for (i = 0; i < 8; i++)                   /* milharal */
        rect_el(45 + i * 2, 10 + (i & 1), 1, 5, S_CORN);
    rect_el(30, 3, 4, 6, C_HOUSE);            /* torre */
    rect_el(29, 1, 6, 2, C_DYKE);
#else
    int i;
    rect(0, 0, 128, 64, C_BG);                /* ceu */
    rect(108, 4, 12, 10, C_CORN);             /* sol */
    rect(0, 42, 128, 22, S_GROUND);           /* chao */
    rect(0, flooded ? 20 : 34, 20, flooded ? 44 : 30,
         C_WATER);                             /* rio */
    for (i = 0; i < 3; i++)
        rect(2 + (i & 1) * 8, (flooded ? 26 : 40) + i * 8,
             6, 2, C_TXT);                     /* ondas */
    rect(20, 26, 6, 38, C_DYKE);              /* dique */
    for (i = 0; i < 3; i++) {                 /* casas */
        rect(32 + i * 18, 48, 12, 12, S_HOUSE);
        rect(30 + i * 18, 42, 16, 6, C_HOUSE);
        rect(36 + i * 18, 54, 4, 6, C_DYKE);
    }
    for (i = 0; i < 10; i++) {                /* milharal */
        rect(90 + i * 4, 46 + (i & 1) * 4, 2, 14, S_CORN);
        rect(89 + i * 4, 44 + (i & 1) * 4, 4, 4, C_ACC);
    }
    rect(58, 14, 10, 28, C_HOUSE);            /* torre */
    rect(55, 8, 16, 6, C_DYKE);
    rect(61, 22, 4, 6, C_TXT);
#endif
}

static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "ANO ", year);
    scat(buf, " ");
    scat(buf, season_name[season]);
    panel_line(4, buf, C_TXT, 1);
    buf[0] = 0;
    pair(buf, "POVO ", pop);
    if (newcomers > 0)
        pair(buf, " +", newcomers);
    panel_line(5, buf, C_TXT, 1);
    buf[0] = 0;
    pair(buf, "MILHO ", corn);
    panel_line(6, buf, C_TXT, 1);
    buf[0] = 0;
    pair(buf, "DINHEIRO $", money);
    panel_line(7, buf, C_CORN, 1);
}

static int field_count(void)
{
    return season == 0 ? 4 : 3;
}

static int field_value(int f)
{
    return f < 3 ? alloc_workers[f] : plant_sacks;
}

static void draw_field(int f)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, f == field_idx ? "> " : "  ");
    scat(buf, field_name[f]);
    pair(buf, " ", field_value(f));
    panel_line(8 + f, buf,
               f == field_idx ? C_TXT : C_ACC, 0);
}

static void draw_alloc(void)
{
    int f;
    draw_scene(0);
    draw_header();
    for (f = 0; f < 4; f++) {
        if (f < field_count())
            draw_field(f);
        else
            panel_clear(8 + f);
    }
    if (season != 0)
        panel_clear(11);
}

static void draw_title(void)
{
    char buf[24];
    clear_screen();
    draw_scene(0);
    panel_line(4, "KINGDOM", C_TXT, 1);
    panel_line(5, "ZX81 1983", C_CORN, 1);
    panel_line(6, "GOVERNE ALDEIA", C_TXT, 1);
    buf[0] = 0;
    pair(buf, "ANOS 3/5/7: ", skill * 2 + 1);
    panel_line(7, buf, C_TXT, 1);
    panel_line(8, "M OU FOGO H", C_TXT, 1);
    panel_line(9, "FOGO JOYSTICK", C_TXT, 1);
    if (hi_score > 0) {
        buf[0] = 0;
        pair(buf, "RECORDE $", hi_score);
        panel_line(10, buf, C_CORN, 1);
    } else
        panel_clear(10);
    panel_clear(11);
}

static void draw_help(void)
{
    clear_screen();
    panel_line(0, "AJUDA", C_TXT, 1);
    panel_line(1, "REPARTA O POVO", C_TXT, 1);
    panel_line(2, "A DIQUE B PLANTIO", C_TXT, 1);
    panel_line(3, "C DEFESA", C_TXT, 1);
    panel_line(4, "DIQUE E DEFESA", C_CORN, 1);
    panel_line(5, "46% OU ENCHENTE", C_CORN, 1);
    panel_line(6, "E LADROES MATAM", C_CORN, 1);
    panel_line(7, "PLANTE 2X O POVO", C_TXT, 1);
    panel_line(8, "COLHEITA OUTONO", C_TXT, 1);
    panel_line(9, "VENDA O EXCEDENTE", C_TXT, 1);
    panel_line(10, "SETAS +-10 B 100", C_TXT, 1);
    panel_line(11, "M CONFIRMA CAMPO", C_TXT, 1);
}

static const char *rank_name(void)
{
    if (ended_reason == 1) return "VILA VAZIA";
    if (money >= 20000) return "LENDA VIVA";
    if (money >= 10000) return "REI RICO";
    if (money >= 5000) return "BOM REI";
    if (money >= 1000) return "REI";
    if (money >= 100) return "REI POBRE";
    return "FALIDO";
}

static void draw_end(void)
{
    char buf[24];
    clear_screen();
    draw_scene(ended_reason == 1);
    panel_line(4, "FIM DO REINADO", C_TXT, 1);
    panel_line(5, rank_name(), C_CORN, 1);
    buf[0] = 0;
    pair(buf, "DINHEIRO $", money);
    panel_line(6, buf, C_TXT, 1);
    buf[0] = 0;
    pair(buf, "POVO ", pop);
    pair(buf, " MILHO ", corn);
    panel_line(7, buf, C_TXT, 1);
    buf[0] = 0;
    pair(buf, "MORTOS ", deaths_total);
    panel_line(8, buf, C_DANGER, 1);
    buf[0] = 0;
    pair(buf, "RECORDE $", hi_score);
    panel_line(9, buf, C_CORN, 1);
    panel_line(10, "M TITULO", C_TXT, 1);
    panel_clear(11);
}

static void add_report(const char *s)
{
    if (report_n < 4) {
        scopy(report[report_n], s);
        report_n++;
    }
}

static void report_pair(const char *label, int v,
                        const char *tail)
{
    char buf[20];
    buf[0] = 0;
    scat(buf, label);
    pair(buf, "", v);
    scat(buf, tail);
    add_report(buf);
}

static void start_season(void)
{
    newcomers = (int)(rnd() % 10);
    pop = clamp_cap(pop + newcomers, 20000);
    alloc_workers[0] = (int)((long)pop * 46 / 100);
    alloc_workers[2] = (int)((long)pop * 46 / 100);
    alloc_workers[1] = pop - alloc_workers[0] - alloc_workers[2];
    if (season == 0) {
        plant_sacks = pop > 15000 ? 30000 : pop * 2;
        if (plant_sacks > corn) plant_sacks = corn;
    }
    field_idx = 0;
    step_big = 0;
    game_state = 2;
    msg_id = 10 + season;
    draw_alloc();
}

static void setup_game(void)
{
    games++;
    years_total = skill * 2 + 1;
    year = 1;
    season = 0;
    pop = 1000;
    corn = 2500;
    money = 1000;
    plant_sacks = 0;
    plant_workers = 0;
    deaths_total = 0;
    floods = 0;
    thief_hits = 0;
    starved_total = 0;
    harvest_total = 0;
    sold_total = 0;
    bought_total = 0;
    last_deaths = 0;
    ended_reason = 0;
    frame_no = 0;
    rng_state = 0xACE1U + (unsigned int)games * 977U;
    sync_score();
    start_season();
}

static void end_game(int reason)
{
    ended_reason = reason;
    game_state = 5;
    msg_id = 90;
    sync_score();
    sfx_fanfare();
    draw_end();
}

/* desastre: enchente (kind 0) ou ladroes (kind 1) */
static void disaster(int kind)
{
    int deaths = 6 * (5 + (int)(rnd() % 10));
    int corn_loss, money_loss;
    if (deaths > pop) deaths = pop;
    pop -= deaths;
    deaths_total += deaths;
    last_deaths += deaths;
    if (kind == 0) {
        floods++;
        corn_loss = deaths * 2;
        money_loss = deaths;
        report_pair("ENCHENTE -", deaths, " MORTOS");
    } else {
        thief_hits++;
        corn_loss = deaths * 3;
        money_loss = deaths * 2;
        report_pair("LADROES! -", deaths, " MORTOS");
    }
    corn = clamp_cap(corn - corn_loss, 30000);
    money = clamp_cap(money - money_loss, 30000);
}

static void resolve_season(void)
{
    int need, shortfall, deaths, eff, gained;
    report_n = 0;
    last_deaths = 0;
    if (season == 0) {
        /* primavera: sacas saem do estoque para a terra */
        if (plant_sacks > corn) plant_sacks = corn;
        corn -= plant_sacks;
        plant_workers = alloc_workers[1];
        report_pair("PLANTADAS ", plant_sacks, "");
    }
    /* dique/defesa abaixo de populacao/2.2: desastre */
    if ((long)alloc_workers[0] * 22 < (long)pop * 10)
        disaster(0);
    if (pop > 0 && (long)alloc_workers[2] * 22 < (long)pop * 10)
        disaster(1);
    if (season == 2 && plant_sacks > 0) {
        eff = plant_workers > 1500 ? 30000 : plant_workers * 20;
        if (eff > plant_sacks) eff = plant_sacks;
        gained = eff > 10000 ? 30000 : eff * 3;
        corn = clamp_cap(corn + gained, 30000);
        harvest_total += gained;
        report_pair("COLHEITA +", gained, "");
        plant_sacks = 0;
    }
    /* consumo da estacao: meia saca por pessoa */
    need = pop / 2;
    if (corn >= need) {
        corn -= need;
    } else {
        shortfall = need - corn;
        corn = 0;
        deaths = shortfall;
        if (deaths > pop) deaths = pop;
        pop -= deaths;
        deaths_total += deaths;
        starved_total += deaths;
        last_deaths += deaths;
        report_pair("FOME! -", deaths, " MORTOS");
    }
    if (report_n == 0)
        add_report("TUDO TRANQUILO");
    if (pop > 0) {
        /* crescimento de 20% e juros de 9% por estacao */
        pop = clamp_cap(pop + pop / 5, 20000);
        money = clamp_cap(money + (int)((long)money * 9 / 100),
                          30000);
    }
    sync_score();
    game_state = 3;
    msg_id = 20 + season;
    draw_scene(floods > 0 && last_deaths > 0
               && (long)alloc_workers[0] * 22
               < (long)(pop + last_deaths) * 10);
    draw_header();
    {
        int i;
        for (i = 0; i < 4; i++) {
            if (i < report_n)
                panel_line(8 + i, report[i],
                           report[i][0] == 'F'
                           || report[i][0] == 'L'
                           ? C_DANGER : C_TXT, 1);
            else
                panel_clear(8 + i);
        }
    }
    if (report_n < 4)
        panel_line(11, "M CONTINUA", C_CORN, 1);
    if (last_deaths > 0)
        sfx_doom();
    else
        sfx_ok();
}

static void draw_trade(void)
{
    char buf[24];
    draw_scene(0);
    draw_header();
    panel_line(8, trade_mode == 1 ? "COMPRAR MILHO"
                                  : "VENDER MILHO",
               C_TXT, 1);
    buf[0] = 0;
    pair(buf, "PRECO $", price);
    scat(buf, " A SACA");
    panel_line(9, buf, C_CORN, 1);
    buf[0] = 0;
    scat(buf, "> SACAS ");
    pair(buf, "", trade_amt);
    panel_line(10, buf, C_TXT, 0);
    panel_line(11, "SETAS M CONFIRMA", C_CORN, 1);
}

static void draw_trade_amt(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "> SACAS ");
    pair(buf, "", trade_amt);
    panel_line(10, buf, C_TXT, 0);
}

/* depois do relatorio: comercio e avanco da estacao */
static void advance_season(void);

static void after_report(void)
{
    if (pop <= 0) {
        end_game(1);
        return;
    }
    if ((long)corn < (long)pop * 2 && money > 0) {
        trade_mode = 1;                 /* compra forcada */
        price = 15 + (int)(rnd() % 5);
        trade_max = pop > 15000 ? 30000 - corn : pop * 2 - corn;
        if (trade_max > money / price)
            trade_max = money / price;
        trade_amt = trade_max;
        step_big = 0;
        game_state = 4;
        msg_id = 30;
        draw_trade();
        return;
    }
    if ((long)corn > (long)pop * 2) {
        trade_mode = 2;                 /* venda do excedente */
        price = 5 + (int)(rnd() % 5);
        trade_max = pop > 15000 ? 0 : corn - pop * 2;
        trade_amt = trade_max;
        step_big = 0;
        game_state = 4;
        msg_id = 31;
        draw_trade();
        return;
    }
    trade_mode = 0;
    advance_season();
}

static void advance_season(void)
{
    season++;
    if (season > 3) {
        season = 0;
        year++;
    }
    if (year > years_total) {
        end_game(0);
        return;
    }
    start_season();
}

static void confirm_trade(void)
{
    long total = (long)trade_amt * price;
    if (trade_mode == 1) {
        if (total > money) {
            trade_amt = money / price;
            total = (long)trade_amt * price;
        }
        money -= (int)total;
        corn = clamp_cap(corn + trade_amt, 30000);
        bought_total += trade_amt;
    } else if (trade_mode == 2) {
        corn -= trade_amt;
        money = clamp_cap(money + (int)total, 30000);
        sold_total += trade_amt;
    }
    trade_mode = 0;
    sync_score();
    sfx_enc();
    advance_season();
}

static int step_size(void)
{
    return step_big ? 100 : 10;
}

static void adjust_field(int dir)
{
    int f = field_idx, v, maxv, others;
    if (f < 3) {
        others = alloc_workers[0] + alloc_workers[1]
               + alloc_workers[2] - alloc_workers[f];
        maxv = pop - others;
        v = alloc_workers[f] + dir * step_size();
        if (v < 0) v = 0;
        if (v > maxv) v = maxv;
        if (v != alloc_workers[f]) {
            alloc_workers[f] = v;
            draw_field(f);
            beep(160, 8, 1);
        }
    } else {
        v = plant_sacks + dir * step_size();
        if (v < 0) v = 0;
        if (v > corn) v = corn;
        if (v != plant_sacks) {
            plant_sacks = v;
            draw_field(f);
            beep(160, 8, 1);
        }
    }
}

static void adjust_trade(int dir)
{
    int v = trade_amt + dir * step_size();
    if (v < 0) v = 0;
    if (v > trade_max) v = trade_max;
    if (v != trade_amt) {
        trade_amt = v;
        draw_trade_amt();
        beep(160, 8, 1);
    }
}

static void select_field(int f)
{
    int old = field_idx;
    if (f < 0) f = field_count() - 1;
    if (f >= field_count()) f = 0;
    if (f == old)
        return;
    field_idx = f;
    draw_field(old);
    draw_field(f);
    beep(120, 8, 1);
}

static void confirm_field(void)
{
    sfx_ok();
    if (field_idx + 1 < field_count())
        select_field(field_idx + 1);
    else
        resolve_season();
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
    int prev_fire = 0, prev_input = 0, i;
    game_state = 0;
    score = 0; hi_score = 0; skill = 2; games = 0;
    frame_no = 0; last_input = 0;
    year = 1; season = 0; years_total = 5;
    pop = 1000; corn = 2500; money = 1000;
    for (i = 0; i < 3; i++)
        alloc_workers[i] = 0;
    plant_sacks = 0; plant_workers = 0;
    field_idx = 0; step_big = 0;
    newcomers = 0; price = 0; trade_mode = 0;
    trade_amt = 0; trade_max = 0;
    deaths_total = 0; floods = 0; thief_hits = 0;
    starved_total = 0; harvest_total = 0;
    sold_total = 0; bought_total = 0; last_deaths = 0;
    msg_id = 0; ended_reason = 0;
    report_n = 0; repeat_timer = 0;
    rng_state = 0xACE1U;
    control_joystick_mode = 0;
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
        int input, edge, fire_held, fire_edge, confirm;
        poll_input();
        input = read_input();
        edge = input & ~prev_input;
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        confirm = fire_edge || ev_char == '[';
        frame_no++;
        last_input = input;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char >= '1' && ev_char <= '3') {
                skill = ev_char - '0';
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'B'
                       || (control_joystick_mode && fire_edge
                           && (input & MOVE_UP))) {
                step_big = step_big ? 0 : 1;
                beep(step_big ? 80 : 160, 9, 2);
            } else {
                if (edge & MOVE_DOWN)
                    select_field(field_idx + 1);
                else if (edge & MOVE_UP)
                    select_field(field_idx - 1);
                if (!control_joystick_mode
                    && ev_char >= '1' && ev_char <= '4'
                    && ev_char - '1' < field_count())
                    select_field(ev_char - '1');
                if (edge & MOVE_LEFT) {
                    adjust_field(-1);
                    repeat_timer = 12;
                } else if (edge & MOVE_RIGHT) {
                    adjust_field(1);
                    repeat_timer = 12;
                } else if (input & (MOVE_LEFT | MOVE_RIGHT)) {
                    if (--repeat_timer <= 0) {
                        repeat_timer = 4;
                        adjust_field(input & MOVE_LEFT ? -1 : 1);
                    }
                }
                if (confirm
                    && !(control_joystick_mode
                         && (input & MOVE_UP)))
                    confirm_field();
            }
        } else if (game_state == 3) {
            if (confirm)
                after_report();
        } else if (game_state == 4) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'B'
                       || (control_joystick_mode && fire_edge
                           && (input & MOVE_UP))) {
                step_big = step_big ? 0 : 1;
                beep(step_big ? 80 : 160, 9, 2);
            } else {
                if (edge & MOVE_LEFT) {
                    adjust_trade(-1);
                    repeat_timer = 12;
                } else if (edge & MOVE_RIGHT) {
                    adjust_trade(1);
                    repeat_timer = 12;
                } else if (input & (MOVE_LEFT | MOVE_RIGHT)) {
                    if (--repeat_timer <= 0) {
                        repeat_timer = 4;
                        adjust_trade(input & MOVE_LEFT ? -1 : 1);
                    }
                }
                if (confirm
                    && !(control_joystick_mode
                         && (input & MOVE_UP)))
                    confirm_trade();
            }
        }
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
