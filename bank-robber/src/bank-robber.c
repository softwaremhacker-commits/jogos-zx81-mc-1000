/*
 * BANK ROBBER ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Substituto declarado: Escape from Colditz nao teve
 * edicao ZX81 confirmada nas descricoes publicas (e jogo
 * de ZX Spectrum/Dragon da Scorpion Software, alem de
 * TRS-80 e Sharp MZ). Bank Robber teve edicao ZX81
 * confirmada (Romik Software, 1983, 16K): levar o
 * dinheiro do banco a esquerda para a casa a direita
 * sob chuva de meteoritos; tijolos reconstroem os tres
 * predios de protecao, pilulas dao vida extra, portas
 * abrem e fecham, 20 niveis, densidade 1 a 3 e
 * classificacao final pelo dinheiro. Recriacao original
 * em C (z88dk, +mc1000); nenhuma ROM baixada, nenhum
 * codigo/desenho/som original copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 35 do conjunto ZX 81 - MC 1000. Modo de jogo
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

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   3
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define C_LINE 3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_MON   0
#define C_ACC    0
#define C_TREAS    0
#define C_DANGER   0
#define BG_BYTE   0xFF
#define C_LINE 0
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   3
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define BG_BYTE   0xAA
#define C_LINE 1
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
        if (scan_line(0xDF) & 0x02) {                     /* M */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFD) & 0x01) input |= MOVE_DOWN; /* A */
        if (scan_line(0xEF) & 0x08) {        /* espaco */
            input |= MOVE_FIRE;
            input_fire_key = 1;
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

/* ---------------- o jogo ----------------------------------------
 * BANK ROBBER (Romik Software, ZX81 16K, 1983), substituto
 * declarado de Escape from Colditz, que nao teve edicao
 * ZX81 confirmada nas descricoes publicas (Spectrum/Dragon
 * da Scorpion Software, TRS-80, Sharp MZ). Regras publicas
 * do Bank Robber: levar o maximo de dinheiro do banco, a
 * esquerda, para a casa, a direita, correndo pela rua sob
 * chuva de meteoritos (acerto tira vida); tijolos que caem,
 * apanhados, reconstroem um dos tres predios de protecao
 * (escudos tipo Space Invaders); pilulas dao vida extra;
 * banco e casa so se entra com a porta aberta, e as portas
 * fecham de vez em quando; 20 niveis, densidade de
 * meteoritos selecionavel de 1 a 3 e classificacao final
 * conforme o dinheiro levado. */
#define PX_MIN 4
#define PX_MAX 27
#define STREET_Y 158
#define SKY_TOP 44
#define NOBJ 12

int game_state;   /* 0 titulo 1 ajuda 2 jogando 4 fim */
int score, hi_score, lives, level, cash, carrying;
int player_x, paused, frame_no, density, last_input;
int bank_open, house_open, deaths, bricks_caught;
int pills_caught, meteors_hit, games, hud_dirty, msg_id;
unsigned char shield_hp[3];
unsigned char obj_alive[NOBJ], obj_type[NOBJ];
unsigned char obj_x[NOBJ], obj_y[NOBJ];
static unsigned int rng_state;
int move_timer, spawn_timer, fall_timer, freeze_timer;
int bank_timer, house_timer;
static int msg_dirty;
static const char *msg_text;
static const unsigned char shield_x[3] = {9, 15, 21};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

#ifdef SG6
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

static void draw_row_text(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    rect_el(0, row * 4, 64, 4, C_BG);
    mini_text(x, row * 4 + 1, s, c);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    rect(0, line_y(row), 128, 16, C_BG);
    draw_text_xy(x, line_y(row), s, c, 2);
#endif
}

static void hud_pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void draw_hud(void)
{
    char buf[32];
    buf[0] = 0;
    hud_pair(buf, "SC", score);
    hud_pair(buf, " D", cash);
    hud_pair(buf, " NV", level);
    hud_pair(buf, " VD", lives);
    draw_row_text(0, buf, C_TXT);
    if (msg_dirty) {
        draw_row_text(1, msg_text, C_TREAS);
        msg_dirty = 0;
    }
    hud_dirty = 0;
}

static void set_msg(const char *s, int id)
{
    if (msg_text != s)
        msg_dirty = 1;
    msg_text = s;
    msg_id = id;
    hud_dirty = 1;
}

static void draw_building(int bx, int is_bank)
{
    int open = is_bank ? bank_open : house_open;
    rect(bx, 104, 16, 54, is_bank ? C_WALL : C_ACC);
    rect(bx, 96, 16, 8, C_TREAS);          /* telhado */
    rect(bx + 2, 112, 4, 6, C_BG);         /* janelas */
    rect(bx + 10, 112, 4, 6, C_BG);
    rect(bx + 2, 126, 4, 6, C_BG);
    rect(bx + 10, 126, 4, 6, C_BG);
    /* porta: aberta = escura, fechada = clara */
    rect(bx + 6, 140, 5, 18, open ? C_BG : C_TXT);
#ifdef SG6
    draw_text_xy(bx / 2 + 3, 20, is_bank ? "B" : "H",
                 C_TREAS, 1);
#else
    draw_text_xy(bx + 4, 84, is_bank ? "B" : "H",
                 C_TREAS, 2);
#endif
}

static void draw_shield(int i)
{
    int x = shield_x[i] * 4;
    rect(x, 122, 12, 36, C_BG);
    if (shield_hp[i] > 0) {
        rect(x, 158 - shield_hp[i] * 12, 12,
             shield_hp[i] * 12, C_ACC);
        rect(x + 2, 158 - shield_hp[i] * 12 + 3, 8, 3, C_BG);
    }
}

static void draw_scenery(void)
{
    int i;
    rect(0, STREET_Y, 128, 4, C_LINE);     /* rua */
    rect(0, STREET_Y + 12, 128, 22, C_BG);
    for (i = 0; i < 8; i++)
        rect(4 + i * 16, STREET_Y + 6, 8, 2, C_TXT);
    draw_building(0, 1);
    draw_building(112, 0);
    for (i = 0; i < 3; i++)
        draw_shield(i);
}

static void draw_player(void)
{
    int x = player_x * 4;
    rect(x, STREET_Y - 14, 4, 4, C_TREAS);       /* cabeca */
    rect(x, STREET_Y - 10, 4, 7, C_PLAYER);      /* corpo */
    rect(x, STREET_Y - 3, 2, 3, C_PLAYER);       /* pernas */
    rect(x + 2, STREET_Y - 3, 2, 3, C_PLAYER);
    if (carrying)
        rect(x + 3, STREET_Y - 9, 3, 5, C_TREAS); /* saco $ */
}

static void erase_player(int old_x)
{
    int i;
    rect(old_x * 4, STREET_Y - 15, 7, 15, C_BG);
    rect(0, STREET_Y, 128, 4, C_LINE);
    draw_building(0, 1);
    draw_building(112, 0);
    for (i = 0; i < 3; i++)
        draw_shield(i);
}

static void draw_obj(int i)
{
    int x = obj_x[i] * 4, y = obj_y[i];
    if (obj_type[i] == 0) {                /* meteorito */
        rect(x, y, 4, 4, C_DANGER);
        rect(x + 1, y - 4, 2, 4, C_TREAS);
    } else if (obj_type[i] == 1) {         /* tijolo */
        rect(x, y, 5, 3, C_WALL);
    } else {                               /* pilula */
        rect(x, y, 4, 3, C_TXT);
        rect(x + 1, y, 2, 3, C_DANGER);
    }
}

static void erase_obj(int i)
{
    int x = obj_x[i] * 4, y = obj_y[i];
    int s;
    rect(x, y - 5, 6, 10, C_BG);
    for (s = 0; s < 3; s++)
        if (obj_x[i] >= shield_x[s]
            && obj_x[i] < shield_x[s] + 3)
            draw_shield(s);
    if (obj_x[i] < PX_MIN + 1)
        draw_building(0, 1);
    if (obj_x[i] > PX_MAX - 1)
        draw_building(112, 0);
}

static void draw_play(void)
{
    int i;
    clear_screen();
    msg_dirty = 1;
    draw_hud();
    draw_scenery();
    for (i = 0; i < NOBJ; i++)
        if (obj_alive[i])
            draw_obj(i);
    draw_player();
}

static void draw_title(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, "BANK ROBBER", C_TXT);
    rect_el(2, 8, 10, 14, C_WALL);
    rect_el(52, 8, 10, 14, C_ACC);
    rect_el(28, 16, 4, 6, C_TREAS);
    rect_el(20, 9, 2, 2, C_DANGER);
    rect_el(38, 12, 2, 2, C_DANGER);
    draw_line(4, "LEVE O DINHEIRO", C_TREAS);
    buf[0] = 0; hud_pair(buf, "DENSIDADE ", density);
    draw_line(5, buf, C_TXT);
    draw_line(6, "M TECLADO H", C_TXT);
    draw_line(7, "FOGO JOYSTICK", C_TXT);
#else
    draw_line(0, "BANK ROBBER", C_TXT);
    draw_line(1, "ZX81 1983", C_TREAS);
    rect(4, 48, 28, 52, C_WALL);           /* banco */
    rect(4, 40, 28, 8, C_TREAS);
    rect(96, 48, 28, 52, C_ACC);           /* casa */
    rect(96, 40, 28, 8, C_TREAS);
    rect(14, 78, 8, 22, C_BG);
    rect(106, 78, 8, 22, C_BG);
    rect(58, 82, 8, 8, C_TREAS);           /* ladrao */
    rect(58, 90, 8, 10, C_PLAYER);
    rect(66, 88, 6, 8, C_TREAS);
    rect(44, 44, 5, 5, C_DANGER);          /* meteoritos */
    rect(76, 58, 5, 5, C_DANGER);
    rect(60, 34, 5, 5, C_DANGER);
    rect(0, 100, 128, 4, C_LINE);
    draw_line(7, "LEVE O DINHEIRO", C_TREAS);
    buf[0] = 0; hud_pair(buf, "DENSIDADE ", density);
    draw_line(8, buf, C_TXT);
    draw_line(9, "M TECLADO H", C_TXT);
    draw_line(10, "FOGO JOYSTICK", C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "O P CORRE", C_TXT);
    draw_line(2, "BANCO A ESQ", C_TXT);
    draw_line(3, "CASA A DIR", C_TXT);
    draw_line(4, "PORTA ABERTA", C_TXT);
    draw_line(5, "METEORO MATA", C_TXT);
    draw_line(6, "TIJOLO ESCUDO", C_TXT);
    draw_line(7, "PILULA VIDA", C_TXT);
    draw_line(8, "M VOLTA", C_TXT);
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "O P CORRE NA RUA", C_TXT);
    draw_line(3, "PEGUE NO BANCO", C_TXT);
    draw_line(4, "LEVE PARA CASA", C_TXT);
    draw_line(5, "SO PORTA ABERTA", C_TXT);
    draw_line(6, "METEORITO MATA", C_TXT);
    draw_line(7, "TIJOLO REPARA", C_TXT);
    draw_line(8, "PILULA VIDA EXTRA", C_TXT);
    draw_line(9, "1 2 3 DENSIDADE", C_TXT);
    draw_line(10, "M VOLTA", C_TXT);
#endif
}

static const char *rank_name(void)
{
    if (cash >= 20) return "LENDA DO CRIME";
    if (cash >= 12) return "MESTRE LADRAO";
    if (cash >= 6) return "LADRAO ESPERTO";
    if (cash >= 2) return "APRENDIZ";
    return "NOVATO";
}

static void draw_end(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "DINHEIRO ", cash);
    draw_line(2, buf, C_TREAS);
    buf[0] = 0; hud_pair(buf, "PONTOS ", score);
    draw_line(3, buf, C_TXT);
    draw_line(4, rank_name(), C_TREAS);
    buf[0] = 0; hud_pair(buf, "NIVEL ", level);
    draw_line(5, buf, C_TXT);
    draw_line(7, "M TITULO", C_TXT);
#else
    draw_line(2, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "DINHEIRO ", cash);
    draw_line(4, buf, C_TREAS);
    buf[0] = 0; hud_pair(buf, "PONTOS ", score);
    draw_line(5, buf, C_TXT);
    draw_line(6, rank_name(), C_TREAS);
    buf[0] = 0; hud_pair(buf, "NIVEL ", level);
    draw_line(7, buf, C_TXT);
    draw_line(9, "M TITULO", C_TXT);
#endif
}

static void reset_run(void)
{
    int i;
    player_x = PX_MAX;
    carrying = 0;
    move_timer = 0; spawn_timer = 0; fall_timer = 0;
    bank_open = 1; house_open = 1;
    bank_timer = 240; house_timer = 330;
    for (i = 0; i < NOBJ; i++)
        obj_alive[i] = 0;
}

static void setup_game(void)
{
    int i;
    games++;
    score = 0; lives = 3; level = 1; cash = 0;
    deaths = 0; bricks_caught = 0; pills_caught = 0;
    meteors_hit = 0;
    paused = 0; frame_no = 0;
    for (i = 0; i < 3; i++)
        shield_hp[i] = 3;
    rng_state = 0xACE1U + (unsigned int)games * 977U;
    game_state = 2;
    reset_run();
    freeze_timer = 15;
    set_msg("PEGUE O DINHEIRO!", 1);
    draw_play();
    sync_score();
}

static void die(void)
{
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        lives = 0;
        sync_score();
        game_state = 4;
        draw_end();
        return;
    }
    set_msg("METEORITO PEGOU!", 90);
    reset_run();
    freeze_timer = 30;
    draw_play();
}

static void deposit(void)
{
    carrying = 0;
    cash++;
    score += 100;
    set_msg("DINHEIRO EM CASA!", 91);
    sfx_ok();
    if ((cash & 1) == 0 && level < 20) {
        level++;
        set_msg("NIVEL SUBIU!", 92);
        sfx_fanfare();
    }
    hud_dirty = 1;
    sync_score();
}

static void check_doors(void)
{
    if (player_x <= PX_MIN && !carrying) {
        if (bank_open) {
            carrying = 1;
            set_msg("LEVE PARA CASA!", 93);
            sfx_enc();
            draw_player();
        } else
            set_msg("PORTA FECHADA!", 94);
    }
    if (player_x >= PX_MAX && carrying) {
        if (house_open)
            deposit();
        else
            set_msg("PORTA FECHADA!", 94);
    }
}

static void spawn_obj(void)
{
    int i, roll;
    for (i = 0; i < NOBJ; i++)
        if (!obj_alive[i])
            break;
    if (i >= NOBJ)
        return;
    obj_alive[i] = 1;
    obj_x[i] = (unsigned char)(PX_MIN
                 + (rnd() % (PX_MAX - PX_MIN + 1)));
    obj_y[i] = SKY_TOP;
    roll = rnd() % 100;
    if (roll < 72)
        obj_type[i] = 0;
    else if (roll < 88)
        obj_type[i] = 1;
    else
        obj_type[i] = 2;
    draw_obj(i);
}

static void catch_obj(int i)
{
    int s, weakest;
    if (obj_type[i] == 0) {
        meteors_hit++;
        die();
        return;
    }
    if (obj_type[i] == 1) {
        bricks_caught++;
        weakest = 0;
        for (s = 1; s < 3; s++)
            if (shield_hp[s] < shield_hp[weakest])
                weakest = s;
        if (shield_hp[weakest] < 3)
            shield_hp[weakest]++;
        draw_shield(weakest);
        set_msg("ESCUDO REPARADO!", 95);
        sfx_ok();
    } else {
        pills_caught++;
        if (lives < 5)
            lives++;
        set_msg("VIDA EXTRA!", 96);
        sfx_fanfare();
    }
    hud_dirty = 1;
}

static void step_objects(void)
{
    int i, s;
    for (i = 0; i < NOBJ; i++) {
        if (!obj_alive[i])
            continue;
        erase_obj(i);
        obj_y[i] = (unsigned char)(obj_y[i] + 4);
        /* escudo segura meteorito */
        if (obj_type[i] == 0) {
            int blocked = 0;
            for (s = 0; s < 3; s++) {
                if (obj_x[i] >= shield_x[s]
                    && obj_x[i] < shield_x[s] + 3
                    && shield_hp[s] > 0
                    && obj_y[i] >= 158 - shield_hp[s] * 12 - 4) {
                    shield_hp[s]--;
                    draw_shield(s);
                    set_msg("ESCUDO ATINGIDO!", 97);
                    blocked = 1;
                }
            }
            if (blocked) {
                obj_alive[i] = 0;
                continue;
            }
        }
        if (obj_y[i] >= STREET_Y - 16) {
            obj_alive[i] = 0;
            if (obj_x[i] == player_x) {
                catch_obj(i);
                if (game_state != 2)
                    return;
            }
            continue;
        }
        draw_obj(i);
    }
}

static void step_play(int input, int fire_edge)
{
    int period, fperiod;
    (void)fire_edge;
    frame_no++;
    last_input = input;
    if (freeze_timer > 0) {
        freeze_timer--;
        if (hud_dirty) draw_hud();
        return;
    }
    /* portas abrem e fecham */
    if (--bank_timer <= 0) {
        bank_open = bank_open ? 0 : 1;
        bank_timer = bank_open ? 240 : 90;
        draw_building(0, 1);
    }
    if (--house_timer <= 0) {
        house_open = house_open ? 0 : 1;
        house_timer = house_open ? 300 : 90;
        draw_building(112, 0);
    }
    /* corrida pela rua */
    move_timer++;
    if (move_timer >= 3) {
        int old_x = player_x;
        move_timer = 0;
        if ((input & MOVE_LEFT) && player_x > PX_MIN)
            player_x--;
        else if ((input & MOVE_RIGHT) && player_x < PX_MAX)
            player_x++;
        if (player_x != old_x) {
            erase_player(old_x);
            draw_player();
        }
        check_doors();
    }
    /* chuva: densidade 1..3 e nivel apertam o cerco */
    period = 48 - density * 10 - level;
    if (period < 10) period = 10;
    spawn_timer++;
    if (spawn_timer >= period) {
        spawn_timer = 0;
        spawn_obj();
    }
    fperiod = 5 - (level >> 2);
    if (fperiod < 2) fperiod = 2;
    fall_timer++;
    if (fall_timer >= fperiod) {
        fall_timer = 0;
        step_objects();
    }
    if (game_state == 2 && hud_dirty)
        draw_hud();
    sync_score();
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
    score = 0; hi_score = 0; lives = 3; level = 1;
    cash = 0; carrying = 0; density = 2;
    deaths = 0; bricks_caught = 0; pills_caught = 0;
    meteors_hit = 0; msg_id = 0; last_input = 0;
    player_x = PX_MAX;
    bank_open = 1; house_open = 1;
    bank_timer = 240; house_timer = 300;
    paused = 0; frame_no = 0; games = 0;
    hud_dirty = 0; msg_text = "";
    move_timer = 0; spawn_timer = 0; fall_timer = 0;
    freeze_timer = 0;
    for (i = 0; i < 3; i++)
        shield_hp[i] = 3;
    for (i = 0; i < NOBJ; i++) {
        obj_alive[i] = 0; obj_type[i] = 0;
        obj_x[i] = 0; obj_y[i] = 0;
    }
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
        int input, edge, fire_held, fire_edge;
        poll_input();
        input = read_input();
        edge = input & ~prev_input;
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char >= '1' && ev_char <= '3') {
                density = ev_char - '0';
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_play();
            } else if (!paused)
                step_play(input, fire_edge);
            else
                last_input = input;
        }
        (void)edge;
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
