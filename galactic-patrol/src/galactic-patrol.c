/*
 * GALACTIC PATROL ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Substituto declarado: Star Trek (Romik) nao teve edicao
 * ZX81 confirmada nas descricoes publicas -- os titulos
 * ZX81 da Romik (Galaxy Jailbreak, Galactic Trooper,
 * Bubble Bugs, Bank Robber) ja foram convertidos, e o
 * Star Trek do ZX81 e de outras editoras, com edicao ja
 * convertida na sequencia 10. Galactic Patrol teve edicao
 * ZX81 confirmada (CRL Group PLC, 1983, 16K): programa
 * estilo Star Trek com phasers e torpedos limitados,
 * bases estelares, escudos, 4 tipos de alienigenas,
 * meteoros, controle de danos e reparo e voo vetorial.
 * Recriacao original em C (z88dk, +mc1000); nenhuma ROM
 * baixada, nenhum codigo/desenho/som original copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 36 do conjunto ZX 81 - MC 1000. Modo de jogo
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
 * GALACTIC PATROL (CRL Group PLC, ZX81 16K, 1983),
 * substituto declarado de Star Trek (Romik): nao se
 * confirmou edicao ZX81 da Romik com esse titulo -- os
 * quatro titulos ZX81 da Romik nas descricoes publicas
 * (Galaxy Jailbreak, Galactic Trooper, Bubble Bugs e
 * Bank Robber) ja foram convertidos neste conjunto, e
 * Star Trek no ZX81 e de outras editoras (Bug-Byte,
 * Silversoft, Artic, PSS, Macronics), com uma edicao ja
 * convertida na sequencia 10. Galactic Patrol teve
 * edicao ZX81 confirmada (CRL, 1983, 16K, fita com as
 * versoes ZX81 e Spectrum) e e descrito na publicidade
 * da epoca como programa estilo Star Trek em codigo de
 * maquina: phasers e torpedos limitados, bases estelares,
 * escudos, 4 tipos de alienigenas, meteoros, controle de
 * danos e reparo e voo vetorial. Recriacao original;
 * nenhuma ROM baixada, nenhum codigo/desenho/som copiado.
 *
 * Adaptacao: setor de 16x12 celulas, voo nas 4 direcoes
 * (vetor = ultima direcao), phaser no alienigena mais
 * proximo ao alcance, torpedo reto na direcao do voo,
 * escudo ligavel que absorve tiros, casco e 4 sistemas
 * (phaser, torpedo, motor, escudo) que sofrem dano e se
 * reparam com o tempo; encostar na base estelar atraca:
 * energia, torpedos e reparos. Limpar o setor sobe o
 * nivel, com mais alienigenas dos 4 tipos. */
#define GW 16
#define GH 12
#define CELL_W 8
#define CELL_H 12
#define GRID_Y 36
#define NALIEN 8
#define NMETEOR 10

int game_state;   /* 0 titulo 1 ajuda 2 jogando 4 fim */
int score, hi_score, lives, level, skill, kills;
int player_x, player_y, facing;  /* 0 dir 1 esq 2 baixo 3 cima */
int energy, torpedoes, shield_on, shield_hp, hull;
int aliens_left, paused, frame_no, last_input;
int deaths, docks, repairs, phas_fired, torp_fired;
int games, hud_dirty, msg_id, base_x, base_y;
int torp_alive, torp_x, torp_y, torp_dir;
unsigned char alien_alive[NALIEN], alien_type[NALIEN];
unsigned char alien_x[NALIEN], alien_y[NALIEN];
unsigned char alien_hp[NALIEN];
unsigned char meteor_x[NMETEOR], meteor_y[NMETEOR];
unsigned char damage_sys[4];  /* phaser torpedo motor escudo */
static unsigned int rng_state;
int move_timer, alien_timer, torp_timer, freeze_timer;
int repair_timer, dock_cooldown, shield_timer;
static int msg_dirty;
static const char *msg_text;
static const unsigned char alien_hp0[4] = {1, 2, 3, 5};
static const unsigned char alien_pts[4] = {50, 100, 150, 250};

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
    hud_pair(buf, "S", score);
    hud_pair(buf, " N", level);
    hud_pair(buf, " E", energy);
    hud_pair(buf, " T", torpedoes);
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

static int cell_px(int gx) { return gx * CELL_W; }
static int cell_py(int gy) { return GRID_Y + gy * CELL_H; }

static void draw_bars(void)
{
    /* casco (verde) e escudo (amarelo) embaixo do setor */
    rect(0, 182, 128, 10, C_BG);
    rect(4, 184, hull > 60 ? 60 : hull, 3, C_ACC);
    rect(68, 184, shield_hp > 50 ? 50 : shield_hp, 3,
         shield_on ? C_TREAS : C_WALL);
}

static void draw_cell(int gx, int gy)
{
    int x = cell_px(gx), y = cell_py(gy), i;
    rect(x, y, CELL_W, CELL_H, C_BG);
    for (i = 0; i < NMETEOR; i++)
        if (meteor_x[i] == gx && meteor_y[i] == gy) {
            rect(x + 1, y + 3, 6, 6, C_WALL);
            rect(x + 3, y + 5, 2, 2, C_BG);
            return;
        }
    if (gx == base_x && gy == base_y) {
        rect(x + 3, y + 1, 2, 10, C_TREAS);
        rect(x + 1, y + 4, 6, 3, C_TREAS);
        return;
    }
    if (torp_alive && torp_x == gx && torp_y == gy) {
        rect(x + 3, y + 4, 2, 4, C_TXT);
        return;
    }
    for (i = 0; i < NALIEN; i++)
        if (alien_alive[i] && alien_x[i] == gx
            && alien_y[i] == gy) {
            unsigned char c = alien_type[i] == 3 ? C_TREAS
                : alien_type[i] == 2 ? C_DANGER
                : alien_type[i] == 1 ? C_WALL : C_ACC;
            rect(x + 1, y + 2, 6, 3, c);
            rect(x + 2, y + 5, 4, 4, c);
            rect(x + 3, y + 3, 2, 2, C_BG);
            return;
        }
    if (gx == player_x && gy == player_y) {
        if (shield_on)
            rect(x, y + 1, 8, 1, C_TREAS);
        rect(x + 3, y + 2, 2, 6, C_TXT);       /* nave */
        rect(x + 1, y + 7, 6, 3, C_PLAYER);
        rect(x + 3, y + 10, 2, 2, C_DANGER);
    }
}

static void draw_play(void)
{
    int gx, gy;
    clear_screen();
    msg_dirty = 1;
    draw_hud();
    for (gy = 0; gy < GH; gy++)
        for (gx = 0; gx < GW; gx++)
            draw_cell(gx, gy);
    draw_bars();
}

static void draw_title(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, "GALACTIC", C_TXT);
    draw_line(1, "PATROL", C_TXT);
    rect_el(28, 14, 8, 6, C_TXT);
    rect_el(24, 20, 16, 4, C_ACC);
    rect_el(6, 12, 4, 4, C_DANGER);
    rect_el(52, 16, 4, 4, C_DANGER);
    rect_el(12, 26, 4, 4, C_WALL);
    draw_line(5, "DEFENDA A BASE", C_TREAS);
    buf[0] = 0; hud_pair(buf, "NIVEL ", skill);
    draw_line(6, buf, C_TXT);
    draw_line(7, "M OU FOGO H", C_TXT);
#else
    draw_line(0, "GALACTIC PATROL", C_TXT);
    draw_line(1, "ZX81 1983 CRL", C_TREAS);
    rect(56, 48, 16, 10, C_TXT);           /* nave */
    rect(48, 58, 32, 12, C_PLAYER);
    rect(60, 70, 8, 10, C_DANGER);
    rect(16, 44, 10, 8, C_DANGER);         /* alienigenas */
    rect(102, 52, 10, 8, C_DANGER);
    rect(24, 84, 10, 8, C_WALL);           /* meteoro */
    rect(96, 88, 4, 16, C_TREAS);          /* base */
    rect(90, 92, 16, 6, C_TREAS);
    draw_line(7, "DEFENDA A BASE", C_TREAS);
    buf[0] = 0; hud_pair(buf, "NIVEL 1-3 ", skill);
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
    draw_line(1, "O P I A VOA", C_TXT);
    draw_line(2, "M PHASER", C_TXT);
    draw_line(3, "ESPACO TORPEDO", C_TXT);
    draw_line(4, "B ESCUDO", C_TXT);
    draw_line(5, "BASE REPARA", C_TXT);
    draw_line(6, "4 ALIENIGENAS", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "O P I A VOA", C_TXT);
    draw_line(3, "M PHASER ESP TORP", C_TXT);
    draw_line(4, "B LIGA ESCUDO", C_TXT);
    draw_line(5, "ENCOSTE NA BASE", C_TXT);
    draw_line(6, "REPARA E RECARREGA", C_TXT);
    draw_line(7, "4 TIPOS ALIENIGENA", C_TXT);
    draw_line(8, "DANOS SE REPARAM", C_TXT);
    draw_line(9, "1 2 3 NIVEL", C_TXT);
    draw_line(10, "M VOLTA", C_TXT);
#endif
}

static const char *rank_name(void)
{
    if (kills >= 30) return "ALMIRANTE";
    if (kills >= 18) return "CAPITAO";
    if (kills >= 10) return "COMANDANTE";
    if (kills >= 4) return "TENENTE";
    return "CADETE";
}

static void draw_end(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "ABATES ", kills);
    draw_line(2, buf, C_TREAS);
    buf[0] = 0; hud_pair(buf, "PONTOS ", score);
    draw_line(3, buf, C_TXT);
    draw_line(4, rank_name(), C_TREAS);
    buf[0] = 0; hud_pair(buf, "SETOR ", level);
    draw_line(5, buf, C_TXT);
    draw_line(7, "M TITULO", C_TXT);
#else
    draw_line(2, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "ABATES ", kills);
    draw_line(4, buf, C_TREAS);
    buf[0] = 0; hud_pair(buf, "PONTOS ", score);
    draw_line(5, buf, C_TXT);
    draw_line(6, rank_name(), C_TREAS);
    buf[0] = 0; hud_pair(buf, "SETOR ", level);
    draw_line(7, buf, C_TXT);
    draw_line(9, "M TITULO", C_TXT);
#endif
}

static int occupied(int gx, int gy)
{
    int i;
    if (gx < 0 || gy < 0 || gx >= GW || gy >= GH)
        return 1;
    if (gx == base_x && gy == base_y)
        return 1;
    if (gx == player_x && gy == player_y)
        return 1;
    for (i = 0; i < NMETEOR; i++)
        if (meteor_x[i] == gx && meteor_y[i] == gy)
            return 1;
    for (i = 0; i < NALIEN; i++)
        if (alien_alive[i] && alien_x[i] == gx
            && alien_y[i] == gy)
            return 1;
    return 0;
}

static void spawn_sector(void)
{
    int i, n, gx, gy, tries;
    base_x = 0; base_y = GH - 1;
    player_x = 2; player_y = GH - 1; facing = 0;
    torp_alive = 0;
    for (i = 0; i < NALIEN; i++)
        alien_alive[i] = 0;
    for (i = 0; i < NMETEOR; i++) {
        meteor_x[i] = 255; meteor_y[i] = 255;
    }
    for (i = 0; i < NMETEOR; i++) {
        for (tries = 0; tries < 40; tries++) {
            gx = 3 + (rnd() % (GW - 3));
            gy = rnd() % GH;
            if (!occupied(gx, gy))
                break;
        }
        if (tries < 40) {
            meteor_x[i] = (unsigned char)gx;
            meteor_y[i] = (unsigned char)gy;
        }
    }
    n = 3 + skill + level;
    if (n > NALIEN) n = NALIEN;
    aliens_left = 0;
    for (i = 0; i < n; i++) {
        for (tries = 0; tries < 60; tries++) {
            gx = 8 + (rnd() % (GW - 8));
            gy = rnd() % GH;
            if (!occupied(gx, gy))
                break;
        }
        if (tries >= 60)
            continue;
        alien_alive[i] = 1;
        alien_x[i] = (unsigned char)gx;
        alien_y[i] = (unsigned char)gy;
        alien_type[i] = (unsigned char)((i + level) & 3);
        if (level == 1 && i == 0)
            alien_type[i] = 0;
        alien_hp[i] = alien_hp0[alien_type[i]];
        aliens_left++;
    }
    move_timer = 0; alien_timer = 0; torp_timer = 0;
    repair_timer = 0; shield_timer = 0;
}

static void setup_game(void)
{
    int i;
    games++;
    score = 0; lives = 1; level = 1; kills = 0;
    energy = 100; torpedoes = 6;
    shield_on = 0; shield_hp = 50; hull = 100;
    deaths = 0; docks = 0; repairs = 0;
    phas_fired = 0; torp_fired = 0;
    paused = 0; frame_no = 0; dock_cooldown = 0;
    for (i = 0; i < 4; i++)
        damage_sys[i] = 0;
    rng_state = 0xACE1U + (unsigned int)games * 977U;
    game_state = 2;
    spawn_sector();
    freeze_timer = 15;
    set_msg("LIMPE O SETOR!", 1);
    draw_play();
    sync_score();
}

static void kill_alien(int i)
{
    alien_alive[i] = 0;
    aliens_left--;
    kills++;
    score += alien_pts[alien_type[i]];
    draw_cell(alien_x[i], alien_y[i]);
    set_msg("ALIENIGENA ABATIDO!", 90);
    sfx_enc();
    hud_dirty = 1;
    sync_score();
    if (aliens_left <= 0) {
        level++;
        score += 200;
        torpedoes += 2;
        if (energy < 80) energy = 80;
        spawn_sector();
        freeze_timer = 20;
        set_msg("SETOR LIMPO! +200", 91);
        sfx_fanfare();
        draw_play();
        sync_score();
    }
}

static void hit_alien(int i, int dmg)
{
    if (alien_hp[i] > dmg) {
        alien_hp[i] = (unsigned char)(alien_hp[i] - dmg);
        set_msg("ATINGIDO!", 92);
        sfx_ok();
    } else
        kill_alien(i);
}

static void fire_phaser(void)
{
    int i, best = -1, bestd = 99, d;
    if (damage_sys[0] >= 3) {
        set_msg("PHASER DANIFICADO!", 93);
        sfx_bad();
        return;
    }
    if (energy < 5) {
        set_msg("SEM ENERGIA!", 94);
        sfx_bad();
        return;
    }
    for (i = 0; i < NALIEN; i++) {
        if (!alien_alive[i])
            continue;
        d = alien_x[i] - player_x;
        if (d < 0) d = -d;
        {
            int dy = alien_y[i] - player_y;
            if (dy < 0) dy = -dy;
            d += dy;
        }
        if (d < bestd) {
            bestd = d;
            best = i;
        }
    }
    phas_fired++;
    energy -= 5;
    hud_dirty = 1;
    if (best < 0 || bestd > 5) {
        set_msg("PHASER SEM ALVO!", 95);
        beep(160, 8, 2);
        return;
    }
    set_msg("PHASER!", 96);
    beep(96, 10, 2);
    hit_alien(best, bestd <= 2 ? 2 : 1);
}

static void fire_torpedo(void)
{
    if (damage_sys[1] >= 3) {
        set_msg("TUBO DANIFICADO!", 97);
        sfx_bad();
        return;
    }
    if (torp_alive)
        return;
    if (torpedoes <= 0) {
        set_msg("SEM TORPEDOS!", 98);
        sfx_bad();
        return;
    }
    torpedoes--;
    torp_fired++;
    torp_alive = 1;
    torp_x = player_x;
    torp_y = player_y;
    torp_dir = facing;
    hud_dirty = 1;
    set_msg("TORPEDO!", 99);
    beep(64, 10, 2);
}

static void toggle_shield(void)
{
    if (damage_sys[3] >= 3 && !shield_on) {
        set_msg("ESCUDO DANIFICADO!", 100);
        sfx_bad();
        return;
    }
    shield_on = shield_on ? 0 : 1;
    set_msg(shield_on ? "ESCUDO LIGADO" : "ESCUDO DESLIGADO",
            101);
    sfx_ok();
    draw_cell(player_x, player_y);
    draw_bars();
}

static void dock(void)
{
    int i;
    if (dock_cooldown > 0)
        return;
    dock_cooldown = 150;
    docks++;
    energy = 100;
    torpedoes += 3;
    if (torpedoes > 12) torpedoes = 12;
    shield_hp = 50;
    if (hull < 100) hull += 25;
    if (hull > 100) hull = 100;
    for (i = 0; i < 4; i++)
        damage_sys[i] = 0;
    set_msg("ATRACADO: REPARADO!", 102);
    sfx_fanfare();
    hud_dirty = 1;
    draw_bars();
}

static void damage_player(int dmg)
{
    int sys;
    if (shield_on && shield_hp > 0) {
        shield_hp -= dmg;
        if (shield_hp < 0) {
            hull += shield_hp;
            shield_hp = 0;
            shield_on = 0;
        }
        set_msg("ESCUDO ABSORVEU!", 103);
    } else {
        hull -= dmg;
        sys = rnd() & 3;
        if (damage_sys[sys] < 3)
            damage_sys[sys]++;
        set_msg("CASCO ATINGIDO!", 104);
    }
    beep(300, 9, 3);
    hud_dirty = 1;
    draw_bars();
    draw_cell(player_x, player_y);
    if (hull <= 0) {
        sfx_doom();
        hull = 0;
        deaths++;
        lives = 0;
        sync_score();
        game_state = 4;
        draw_end();
    }
}

static void step_torpedo(void)
{
    int i, nx = torp_x, ny = torp_y;
    if (!torp_alive)
        return;
    if (torp_dir == 0) nx++;
    else if (torp_dir == 1) nx--;
    else if (torp_dir == 2) ny++;
    else ny--;
    draw_cell(torp_x, torp_y);
    if (nx < 0 || ny < 0 || nx >= GW || ny >= GH) {
        torp_alive = 0;
        return;
    }
    torp_x = nx; torp_y = ny;
    for (i = 0; i < NMETEOR; i++)
        if (meteor_x[i] == nx && meteor_y[i] == ny) {
            meteor_x[i] = 255; meteor_y[i] = 255;
            torp_alive = 0;
            score += 10;
            set_msg("METEORO DESTRUIDO!", 105);
            draw_cell(nx, ny);
            hud_dirty = 1;
            sync_score();
            return;
        }
    for (i = 0; i < NALIEN; i++)
        if (alien_alive[i] && alien_x[i] == nx
            && alien_y[i] == ny) {
            torp_alive = 0;
            hit_alien(i, 3);
            return;
        }
    draw_cell(nx, ny);
}

static void step_aliens(void)
{
    int i, nx, ny, dx, dy, dist;
    for (i = 0; i < NALIEN; i++) {
        if (!alien_alive[i] || game_state != 2)
            continue;
        dx = player_x - alien_x[i];
        dy = player_y - alien_y[i];
        dist = (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
        /* destruidores e nave-mae atiram de longe */
        if (alien_type[i] >= 2 && dist <= 5
            && dist > 1 && (rnd() & 1)) {
            damage_player(alien_type[i] == 3 ? 12 : 8);
            continue;
        }
        if (dist <= 1) {
            damage_player(6 + alien_type[i] * 3);
            continue;
        }
        nx = alien_x[i];
        ny = alien_y[i];
        if ((dx < 0 ? -dx : dx) >= (dy < 0 ? -dy : dy))
            nx += dx > 0 ? 1 : -1;
        else
            ny += dy > 0 ? 1 : -1;
        if (occupied(nx, ny)) {
            nx = alien_x[i];
            ny = alien_y[i] + (dy > 0 ? 1 : dy < 0 ? -1 : 1);
            if (occupied(nx, ny))
                continue;
        }
        {
            int ox = alien_x[i], oy = alien_y[i];
            alien_x[i] = (unsigned char)nx;
            alien_y[i] = (unsigned char)ny;
            draw_cell(ox, oy);
            draw_cell(nx, ny);
        }
    }
}

static void step_play(int input, int fire_edge)
{
    int period;
    frame_no++;
    last_input = input;
    if (freeze_timer > 0) {
        freeze_timer--;
        if (hud_dirty) draw_hud();
        return;
    }
    if (dock_cooldown > 0)
        dock_cooldown--;
    /* armas: M/fogo = phaser, ESPACO ou baixo+fogo =
     * torpedo, B ou cima+fogo = escudo */
    if (ev_char == 'B')
        toggle_shield();
    if (fire_edge) {
        if (control_joystick_mode
            && (input & MOVE_DOWN))
            fire_torpedo();
        else if (control_joystick_mode
                 && (input & MOVE_UP))
            toggle_shield();
        else if (!control_joystick_mode && key_space_held)
            fire_torpedo();
        else
            fire_phaser();
        if (game_state != 2)
            return;
    }
    /* voo vetorial: ultima direcao e o rumo do torpedo */
    move_timer++;
    period = damage_sys[2] >= 2 ? 8 : 4;
    if (move_timer >= period) {
        int nx = player_x, ny = player_y, dir = -1;
        move_timer = 0;
        if (input & MOVE_LEFT) { nx--; dir = 1; }
        else if (input & MOVE_RIGHT) { nx++; dir = 0; }
        else if (input & MOVE_DOWN) { ny++; dir = 2; }
        else if (input & MOVE_UP) { ny--; dir = 3; }
        if (dir >= 0) {
            facing = dir;
            if (nx == base_x && ny == base_y)
                dock();
            else if (!occupied(nx, ny)) {
                int ox = player_x, oy = player_y;
                player_x = nx;
                player_y = ny;
                draw_cell(ox, oy);
                draw_cell(nx, ny);
            }
        }
    }
    torp_timer++;
    if (torp_timer >= 3) {
        torp_timer = 0;
        step_torpedo();
        if (game_state != 2)
            return;
    }
    alien_timer++;
    period = 34 - skill * 5 - level * 2;
    if (period < 12) period = 12;
    if (alien_timer >= period) {
        alien_timer = 0;
        step_aliens();
        if (game_state != 2)
            return;
    }
    /* escudo ligado consome e recarrega devagar */
    shield_timer++;
    if (shield_timer >= 30) {
        shield_timer = 0;
        if (shield_on && shield_hp > 0) {
            shield_hp--;
            if (shield_hp <= 0) {
                shield_hp = 0;
                shield_on = 0;
                set_msg("ESCUDO ESGOTADO!", 106);
                draw_cell(player_x, player_y);
            }
            draw_bars();
        } else if (!shield_on && shield_hp < 50
                   && damage_sys[3] < 3) {
            shield_hp++;
            draw_bars();
        }
        if (energy < 100)
            energy++;
        hud_dirty = 1;
    }
    /* controle de danos: reparo automatico lento */
    repair_timer++;
    if (repair_timer >= 240) {
        int i;
        repair_timer = 0;
        for (i = 0; i < 4; i++)
            if (damage_sys[i] > 0) {
                damage_sys[i]--;
                repairs++;
                set_msg("SISTEMA REPARADO!", 107);
                break;
            }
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
    score = 0; hi_score = 0; lives = 1; level = 1;
    skill = 2; kills = 0; energy = 100; torpedoes = 6;
    shield_on = 0; shield_hp = 50; hull = 100;
    aliens_left = 0; facing = 0;
    deaths = 0; docks = 0; repairs = 0;
    phas_fired = 0; torp_fired = 0;
    msg_id = 0; last_input = 0;
    player_x = 2; player_y = GH - 1;
    base_x = 0; base_y = GH - 1;
    torp_alive = 0; torp_x = 0; torp_y = 0; torp_dir = 0;
    paused = 0; frame_no = 0; games = 0;
    hud_dirty = 0; msg_text = "";
    move_timer = 0; alien_timer = 0; torp_timer = 0;
    freeze_timer = 0; repair_timer = 0;
    dock_cooldown = 0; shield_timer = 0;
    for (i = 0; i < 4; i++)
        damage_sys[i] = 0;
    for (i = 0; i < NALIEN; i++) {
        alien_alive[i] = 0; alien_type[i] = 0;
        alien_x[i] = 0; alien_y[i] = 0; alien_hp[i] = 0;
    }
    for (i = 0; i < NMETEOR; i++) {
        meteor_x[i] = 255; meteor_y[i] = 255;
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
