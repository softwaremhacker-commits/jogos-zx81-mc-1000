/*
 * SPACE INTRUDERS ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o titulo pedido para esta vaga,
 * 3D Space Wars (Hewson Consultants, 1983, Steve Turner),
 * nao teve edicao ZX81: as descricoes publicas o registram
 * apenas no ZX Spectrum (e Dragon 32), primeiro jogo da
 * trilogia Seiddab, e o autor nem comprou um ZX81.
 * Substituto da mesma editora, ainda nao convertido no
 * conjunto e com edicao ZX81 confirmada: SPACE INTRUDERS
 * (Hewson Consultants, 1981, ZX81 16K; nao confundir com
 * o homonimo da Quicksilva para Spectrum, 1982). Regras
 * das descricoes publicas: clone de Space Invaders em
 * codigo de maquina, 40 alienigenas por esquadrao, tres
 * canhoes laser, tiro continuo, bombas dos alienigenas,
 * placar completo e modo em que o ZX81 joga sozinho; a
 * formacao varre de um lado ao outro sem descer.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000); nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado. Adaptacoes
 * no README. Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 32 do conjunto ZX 81 - MC 1000. Padrao das
 * sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). Tres
 * versoes: CG6 colorida (128x192, CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6). BSS abaixo
 * de $4000 (16 KB). Sem soma de comparacoes booleanas.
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
 * SPACE INTRUDERS (Hewson Consultants, ZX81 16K, 1981):
 * esquadrão de 40 alienígenas (5 fileiras de 8) varrendo a
 * tela de um lado para o outro sem descer, três canhões
 * laser, tiro contínuo segurando o fogo, bombas dos
 * alienígenas, placar completo e modo de demonstração em
 * que a máquina joga sozinha. Bunkers erodíveis, pontos por
 * fileira, bônus de esquadrão e aceleração são a
 * interpretação desta conversão onde as descrições
 * públicas são omissas (ver README). */
int game_state;   /* 0 titulo 1 ajuda 2 jogando 3 esquadrao
                     limpo 4 fim 5 demonstracao */
int wave, score, hi_score, lives;
int aliens_alive, aliens_killed, shots, bombs_dropped;
int paused, frame_no, games, cannon_x, form_x, form_dir;
int invuln, state_timer, hud_dirty, fire_cool, demo;
unsigned char alien_on[40];
unsigned char bullet_x[4], bullet_y[4], bullet_on[4];
unsigned char bomb_x[3], bomb_y[3], bomb_on[3];
unsigned char bunker_hp[4];
static unsigned int rng_state;
static int form_timer, bomb_timer, sound_timer, title_timer;
static int anim_frame, form_dirty, bunkers_dirty;
static const unsigned char row_score[5] = {30, 20, 20, 10, 10};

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
/* letras de bloco 3x3 derivadas da fonte 3x5: o placar
 * SG6 nao mistura texto com blocos (A/S global) */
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

/* linha de ate 15 caracteres nas tres versoes */
static void draw_row_text(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    rect_el(0, row * 4, 64, 4, C_BG);
    mini_text(x, row * 4, s, c);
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
    hud_pair(buf, "PT ", score);
    hud_pair(buf, " V", lives);
    hud_pair(buf, " E", wave);
    draw_row_text(0, buf, C_TXT);
    hud_dirty = 0;
}

/* desenhos proprios, em coordenadas logicas 128x192.
 * alienigena: 10x7 em (form_x + col*13, 28 + row*12) */
static int alien_px(int col) { return form_x + col * 13; }
static int alien_py(int row) { return 28 + row * 12; }

static unsigned char row_color(int row)
{
    if (row == 0) return C_MON;
    if (row == 1 || row == 4) return C_TREAS;
    return C_PLAYER;
}

static void draw_alien_at(int x, int y, int row)
{
    unsigned char c = row_color(row);
#ifdef SG6
    rect_el(x >> 1, y >> 2, 5, 1, c);
    rect_el(x >> 1, (y >> 2) + 1, 5, 1, c);
    sg_plot_el((x >> 1) + 1, (y >> 2) + 1, C_BG);
    sg_plot_el((x >> 1) + 3, (y >> 2) + 1, C_BG);
    if (anim_frame) {
        sg_plot_el(x >> 1, (y >> 2) + 1, C_TXT);
        sg_plot_el((x >> 1) + 4, (y >> 2) + 1, C_TXT);
    }
#else
    if (row == 0) {                        /* nave-mae menor */
        rect(x + 3, y, 4, 2, c);
        rect(x + 1, y + 2, 8, 3, c);
        rect(x, y + 5, 10, 2, c);
    } else if (row < 3) {                  /* caranguejo */
        rect(x + 1, y, 2, 2, c);
        rect(x + 7, y, 2, 2, c);
        rect(x + 2, y + 2, 6, 3, c);
        rect(x, y + 5, 3, 2, c);
        rect(x + 7, y + 5, 3, 2, c);
    } else {                               /* polvo */
        rect(x + 2, y, 6, 3, c);
        rect(x + 1, y + 3, 8, 2, c);
        if (anim_frame) {
            rect(x, y + 5, 2, 2, c);
            rect(x + 4, y + 5, 2, 2, c);
            rect(x + 8, y + 5, 2, 2, c);
        } else {
            rect(x + 2, y + 5, 2, 2, c);
            rect(x + 6, y + 5, 2, 2, c);
        }
    }
    rect(x + 3, y + 3, 1, 1, C_BG);        /* olhos */
    rect(x + 6, y + 3, 1, 1, C_BG);
#endif
}

static void draw_formation(void)
{
    int r, c;
#ifdef SG6
    /* faixa do esquadrao: elementos 6..21 = bytes 64..255 */
    memset((void *)0x8040, 0, 192);
#else
    rect(0, 24, 128, 64, C_BG);            /* faixa do esquadrao */
#endif
    for (r = 0; r < 5; r++)
        for (c = 0; c < 8; c++)
            if (alien_on[r * 8 + c])
                draw_alien_at(alien_px(c), alien_py(r), r);
    form_dirty = 0;
}

static int bunker_px(int i) { return 8 + i * 32; }

static void draw_bunkers(void)
{
    int i, h;
    for (i = 0; i < 4; i++) {
        rect(bunker_px(i), 150, 14, 10, C_BG);
        if (bunker_hp[i] == 0)
            continue;
        h = 3 + bunker_hp[i];              /* erode com o dano */
        if (h > 9) h = 9;
#ifdef SG6
        rect_el(bunker_px(i) >> 1, 38, 7, 2,
                bunker_hp[i] > 2 ? C_PLAYER : C_TREAS);
#else
        rect(bunker_px(i) + 2, 159 - h, 10, h,
             bunker_hp[i] > 2 ? C_PLAYER : C_TREAS);
        rect(bunker_px(i), 157, 14, 3,
             bunker_hp[i] > 2 ? C_PLAYER : C_TREAS);
        rect(bunker_px(i) + 5, 157, 4, 3, C_BG);  /* arco */
#endif
    }
    bunkers_dirty = 0;
}

static void draw_cannon_at(int x)
{
#ifdef SG6
    rect_el(x >> 1, 44, 5, 1, C_TREAS);
    rect_el(x >> 1, 45, 5, 1, C_PLAYER);
#else
    rect(x + 4, 172, 2, 4, C_TREAS);       /* cano */
    rect(x + 2, 176, 6, 3, C_PLAYER);      /* torre */
    rect(x, 179, 10, 4, C_PLAYER);         /* base */
#endif
}
static void erase_cannon_at(int x)
{
#ifdef SG6
    rect_el(x >> 1, 44, 5, 2, C_BG);
#else
    rect(x, 172, 10, 11, C_BG);
#endif
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (bullet_on[i])
            rect(bullet_x[i], bullet_y[i], 2, 5, C_TREAS);
        if (bomb_on[i])
            rect(bomb_x[i], bomb_y[i], 2, 5, C_DANGER);
    }
    if (invuln == 0 || (frame_no & 4) == 0)
        draw_cannon_at(cannon_x);
}

static void erase_entities(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (bullet_on[i])
            rect(bullet_x[i], bullet_y[i], 2, 5, C_BG);
        if (bomb_on[i])
            rect(bomb_x[i], bomb_y[i], 2, 5, C_BG);
    }
    erase_cannon_at(cannon_x);
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 16; i++)
        rect(4 + (i * 41) % 120, 96 + (i * 29) % 48,
             2, 2, C_TXT);
}

static void draw_play(void)
{
    clear_screen();
    draw_stars();
    draw_hud();
    draw_formation();
    draw_bunkers();
    draw_entities();
    if (demo) {
#ifdef SG6
        draw_row_text(1, "DEMO", C_TREAS);
#else
        draw_small_centered(92, "DEMO");
#endif
    }
}

static void setup_wave(void)
{
    int i;
    for (i = 0; i < 40; i++)
        alien_on[i] = 1;
    aliens_alive = 40;
    form_x = 4; form_dir = 1; form_timer = 0; anim_frame = 0;
    cannon_x = 59; invuln = 60; fire_cool = 0;
    bomb_timer = 40;
    for (i = 0; i < 4; i++)
        bullet_on[i] = 0;
    for (i = 0; i < 3; i++)
        bomb_on[i] = 0;
    for (i = 0; i < 4; i++)
        bunker_hp[i] = 6;
    hud_dirty = 1; form_dirty = 1; bunkers_dirty = 1;
}

static void draw_title(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "SPACE", C_TXT);
    draw_line(1, "INTRUDERS", C_TXT);
    draw_alien_at(24, 168, 0);
    draw_alien_at(59, 168, 1);
    draw_alien_at(94, 168, 3);
    draw_line(3, "40 ALIENIGENAS", C_TREAS);
    draw_line(4, "M TECLADO", C_TXT);
    draw_line(5, "FOGO JOYSTICK", C_TXT);
    draw_line(6, "D DEMO H AJUDA", C_TXT);
#else
    draw_line(0, "SPACE", C_TXT);
    draw_line(1, "INTRUDERS", C_TXT);
    draw_alien_at(24, 40, 0);
    draw_alien_at(59, 40, 1);
    draw_alien_at(94, 40, 3);
    draw_cannon_at(59);
    draw_line(5, "40 ALIENIGENAS", C_TREAS);
    draw_line(6, "3 CANHOES LASER", C_TXT);
    draw_line(7, "M TECLADO", C_TXT);
    draw_line(8, "FOGO JOYSTICK", C_TXT);
    draw_line(9, "D DEMO H AJUDA", C_TXT);
#endif
    title_timer = 0;
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "O P MOVE", C_TXT);
    draw_line(2, "M SEGURA ATIRA", C_TXT);
    draw_line(3, "DESVIE DAS", C_TXT);
    draw_line(4, "BOMBAS", C_TXT);
    draw_line(5, "BUNKER PROTEGE", C_TXT);
    draw_line(6, "M VOLTA", C_TXT);
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "O ESQUERDA", C_TXT);
    draw_line(3, "P DIREITA", C_TXT);
    draw_line(4, "SEGURE M PARA", C_TXT);
    draw_line(5, "TIRO CONTINUO", C_TXT);
    draw_line(6, "DESVIE DAS BOMBAS", C_TXT);
    draw_line(7, "O ESQUADRAO NAO", C_TXT);
    draw_line(8, "DESCE MAS ACELERA", C_TXT);
    draw_line(9, "BUNKER PROTEGE", C_TXT);
    draw_line(10, "M VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PT ", score);
    draw_line(1, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(2, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ESQUADRAO ", wave);
    draw_line(3, buf, C_TXT);
    draw_line(5, "M TITULO", C_TXT);
#else
    draw_alien_at(59, 30, 0);
    draw_line(4, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PT ", score);
    draw_line(5, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(6, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ESQUADRAO ", wave);
    draw_line(7, buf, C_TXT);
    draw_line(9, "M TITULO", C_TXT);
#endif
}

static void setup_game(int is_demo)
{
    games++;
    wave = 1; score = 0; lives = 3; demo = is_demo;
    aliens_killed = 0; shots = 0; bombs_dropped = 0;
    paused = 0; frame_no = 0; state_timer = 0;
    rng_state = 0xACE1U + (unsigned int)games * 977U;
    setup_wave();
    sync_score();
    draw_play();
    game_state = demo ? 5 : 2;
}

static void lose_cannon(void)
{
    int i;
    if (!demo)
        lives--;
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0 && !demo) {
        sync_score();
        draw_end();
        game_state = 4;
        return;
    }
    cannon_x = 59;
    invuln = 90;
    for (i = 0; i < 3; i++)
        bomb_on[i] = 0;
    draw_play();
}

static int overlap(int x1, int y1, int w1, int h1,
                   int x2, int y2, int w2, int h2)
{
    if (x1 + w1 <= x2) return 0;
    if (x2 + w2 <= x1) return 0;
    if (y1 + h1 <= y2) return 0;
    if (y2 + h2 <= y1) return 0;
    return 1;
}

/* projétil (2x5) contra bunkers: erode e some */
static int hits_bunker(int x, int y)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (bunker_hp[i] == 0)
            continue;
        if (overlap(x, y, 2, 5, bunker_px(i), 150, 14, 10)) {
            bunker_hp[i]--;
            bunkers_dirty = 1;
            return 1;
        }
    }
    return 0;
}

static void step_play(int input, int fire_held)
{
    int i, j, period, target;
    frame_no++;
    if (invuln > 0) invuln--;
    if (fire_cool > 0) fire_cool--;
    if (sound_timer > 0) {
        sound_timer--;
        if (sound_timer == 0)
            ay_tone(0, 0, 0);
    }
    erase_entities();
    /* demonstracao: a maquina joga sozinha, mirando na
     * coluna viva mais baixa e atirando sem parar */
    if (demo) {
        target = -1;
        for (i = 39; i >= 0; i--)
            if (alien_on[i]) {
                target = alien_px(i % 8);
                break;
            }
        input = 0;
        fire_held = 1;
        if (target >= 0) {
            if (cannon_x < target - 1)
                input |= MOVE_RIGHT;
            else if (cannon_x > target + 1)
                input |= MOVE_LEFT;
        }
    }
    if (input & MOVE_LEFT)
        cannon_x -= 2;
    if (input & MOVE_RIGHT)
        cannon_x += 2;
    if (cannon_x < 2) cannon_x = 2;
    if (cannon_x > 116) cannon_x = 116;
    /* tiro continuo: segurar o fogo dispara sem parar */
    if (fire_held && fire_cool == 0) {
        for (i = 0; i < 4; i++)
            if (!bullet_on[i])
                break;
        if (i < 4) {
            bullet_on[i] = 1;
            bullet_x[i] = (unsigned char)(cannon_x + 4);
            bullet_y[i] = 168;
            fire_cool = 5;
            shots++;
            ay_tone(0, 220, 8);
            sound_timer = 3;
        }
    }
    for (i = 0; i < 4; i++) {
        if (!bullet_on[i])
            continue;
        bullet_y[i] = (unsigned char)(bullet_y[i] - 5);
        if (bullet_y[i] < 24) {
            bullet_on[i] = 0;
            continue;
        }
        if (hits_bunker(bullet_x[i], bullet_y[i])) {
            bullet_on[i] = 0;
            continue;
        }
        for (j = 0; j < 40; j++) {
            if (!alien_on[j])
                continue;
            if (overlap(bullet_x[i], bullet_y[i], 2, 5,
                        alien_px(j % 8), alien_py(j / 8),
                        10, 7)) {
                alien_on[j] = 0;
                bullet_on[i] = 0;
                aliens_alive--;
                aliens_killed++;
                if (!demo)
                    score += row_score[j / 8];
                hud_dirty = 1;
                sync_score();
                rect(alien_px(j % 8), alien_py(j / 8),
                     10, 7, C_BG);
                sfx_ok();
                break;
            }
        }
    }
    /* esquadrão varre de um lado ao outro, sem descer;
     * acelera conforme perde alienigenas e de esquadrão
     * para esquadrão */
    period = 8 - wave - (40 - aliens_alive) / 8;
    if (period < 2) period = 2;
    form_timer++;
    if (form_timer >= period) {
        form_timer = 0;
        anim_frame = anim_frame ? 0 : 1;
        form_x += form_dir;
        if (form_x > 23) {
            form_x = 23;
            form_dir = -1;
        }
        if (form_x < 2) {
            form_x = 2;
            form_dir = 1;
        }
        form_dirty = 1;
    }
    /* bombas: caem do alienigena mais baixo de uma coluna */
    bomb_timer--;
    if (bomb_timer <= 0 && aliens_alive > 0) {
        int col = rnd() % 8, row = -1;
        bomb_timer = 44 - wave * 4 - (40 - aliens_alive) / 3;
        if (bomb_timer < 14) bomb_timer = 14;
        bomb_timer += rnd() % 16;
        for (i = 4; i >= 0; i--)
            if (alien_on[i * 8 + col]) {
                row = i;
                break;
            }
        if (row >= 0) {
            for (i = 0; i < 3; i++)
                if (!bomb_on[i])
                    break;
            if (i < 3) {
                bomb_on[i] = 1;
                bomb_x[i] =
                    (unsigned char)(alien_px(col) + 4);
                bomb_y[i] =
                    (unsigned char)(alien_py(row) + 8);
                bombs_dropped++;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (!bomb_on[i])
            continue;
        bomb_y[i] = (unsigned char)(bomb_y[i] + 2
                                    + (wave > 2 ? 1 : 0));
        if (bomb_y[i] > 186) {
            bomb_on[i] = 0;
            continue;
        }
        if (hits_bunker(bomb_x[i], bomb_y[i])) {
            bomb_on[i] = 0;
            sfx_bad();
            continue;
        }
        /* tiro e bomba se anulam */
        for (j = 0; j < 4; j++)
            if (bullet_on[j]
                && overlap(bomb_x[i], bomb_y[i], 2, 5,
                           bullet_x[j], bullet_y[j], 2, 5)) {
                bomb_on[i] = 0;
                bullet_on[j] = 0;
                break;
            }
        if (!bomb_on[i])
            continue;
        if (invuln == 0
            && overlap(bomb_x[i], bomb_y[i], 2, 5,
                       cannon_x, 172, 10, 11)) {
            bomb_on[i] = 0;
            lose_cannon();
            return;
        }
    }
    /* esquadrão limpo: bonus e o proximo mais rapido */
    if (aliens_alive <= 0) {
        if (!demo)
            score += 100 * wave;
        sync_score();
        draw_entities();
        sfx_fanfare();
        clear_screen();
#ifdef SG6
        draw_line(1, "ESQUADRAO", C_TREAS);
        draw_line(2, "DESTRUIDO!", C_TREAS);
#else
        draw_line(4, "ESQUADRAO", C_TREAS);
        draw_line(5, "DESTRUIDO!", C_TREAS);
#endif
        state_timer = 75;
        game_state = 3;
        return;
    }
    if (form_dirty)
        draw_formation();
    if (bunkers_dirty)
        draw_bunkers();
    draw_entities();
    if (hud_dirty)
        draw_hud();
}

static void step_wave_clear(void)
{
    frame_no++;
    state_timer--;
    if (state_timer <= 0) {
        wave++;
        setup_wave();
        draw_play();
        game_state = demo ? 5 : 2;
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
    int prev_fire = 0, prev_input = 0, i;
    game_state = 0;
    wave = 1; score = 0; hi_score = 0; lives = 3;
    aliens_alive = 0; aliens_killed = 0; shots = 0;
    bombs_dropped = 0; paused = 0; frame_no = 0; games = 0;
    cannon_x = 59; form_x = 4; form_dir = 1; demo = 0;
    invuln = 0; state_timer = 0; hud_dirty = 0; fire_cool = 0;
    form_timer = 0; bomb_timer = 0; sound_timer = 0;
    title_timer = 0; anim_frame = 0; form_dirty = 0;
    bunkers_dirty = 0;
    for (i = 0; i < 40; i++)
        alien_on[i] = 0;
    for (i = 0; i < 4; i++) {
        bullet_on[i] = 0; bullet_x[i] = 0; bullet_y[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        bomb_on[i] = 0; bomb_x[i] = 0; bomb_y[i] = 0;
    }
    for (i = 0; i < 4; i++)
        bunker_hp[i] = 6;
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
            title_timer++;
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'D') {
                control_joystick_mode = 0;
                setup_game(1);
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game(0);
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game(0);
            } else if (title_timer > 1800) {
                /* parado no titulo, a maquina joga sozinha */
                control_joystick_mode = 0;
                setup_game(1);
            }
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == 'T') {
                demo = 0;
                draw_title();
                game_state = 0;
            } else
                step_play(input, fire_held);
        } else if (game_state == 2 || game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '[' && game_state == 2) {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_play();
            } else if (!paused) {
                if (game_state == 2)
                    step_play(input, fire_held);
                else
                    step_wave_clear();
            }
        }
        (void)edge;
        (void)fire_edge;
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
