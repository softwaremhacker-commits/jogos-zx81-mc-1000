/*
 * OCEAN TRADER ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o titulo pedido para esta vaga,
 * The Chess Player (Quicksilva, 1982), nao teve edicao
 * ZX81: descricoes publicas o registram apenas para
 * ZX Spectrum 48K (com fala sintetizada e seis niveis),
 * sem versao ZX81 distinta confirmada. Substituto:
 * OCEAN TRADER (Quicksilva, 1982), edicao ZX81 16K
 * confirmada em descricoes publicas, ainda nao
 * convertido no conjunto. Recriacao original, escrita
 * do zero em C (z88dk, +mc1000), das descricoes
 * publicas: capitao entre Liverpool, Newcastle, Londres
 * e Southampton, precos que mudam por porto e dia,
 * porao de 50 unidades (arms, coal, whisky, bullion;
 * arms e bullion ilegais, jogados ao mar em problema),
 * neblina, piratas, tempestades e o emprestimo do
 * navio, que sem pagamento custa o navio. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 30 do conjunto ZX 81 - MC 1000. Padrao das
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
 * OCEAN TRADER: capitao de navio mercante entre Liverpool,
 * Newcastle, Londres e Southampton. Precos das mercadorias
 * (arms, coal, whisky, bullion) mudam por porto e por dia;
 * porao de 50 unidades; arms e bullion sao ilegais e sao
 * jogados ao mar se houver problema; neblina, piratas e
 * tempestades nas travessias; o emprestimo do navio vence
 * a cada 15 dias e, sem dinheiro para pagar, o navio e
 * tomado. Meta desta conversao: patrimonio de 4000 em ate
 * 90 dias. */
int game_state;   /* 0 titulo 1 ajuda 2 porto 3 navegando
                     4 evento 5 fim */
int day, cash, loan, port, dest, cursor, qty;
int score, hi_score, voyages, trades, events_seen;
int last_event, force_event, next_due, pending_end;
int end_reason;   /* 1 meta 2 navio tomado 3 prazo */
int won, paused, frame_no, games;
unsigned char hold[4];
unsigned char price[4];
static int msg_id;
static int voyage_frames, voyage_total, voyage_days;
static int ship_x, ship_y, prev_ship_x, prev_ship_y;
static unsigned int rng_state;

static const char *port_name[4] = {
    "LIVERPOOL", "NEWCASTLE", "LONDON", "SOUTHAMPTON"
};
static const char *good_name[4] = {
    "ARMS!", "COAL", "WHISKY", "BULLION!"
};
static const unsigned char good_base[4] = {70, 18, 40, 140};
/* fator de preco por porto x mercadoria (arbitragem) */
static const unsigned char price_factor[4][4] = {
    {90, 60, 110, 100},     /* Liverpool */
    {110, 55, 90, 95},      /* Newcastle: carvao barato */
    {130, 120, 140, 160},   /* London: tudo caro */
    {100, 90, 70, 110}      /* Southampton: whisky barato */
};
static const unsigned char port_dist[4][4] = {
    {0, 3, 4, 5}, {3, 0, 3, 5}, {4, 3, 0, 2}, {5, 5, 2, 0}
};
static const unsigned char port_xy[4][2] = {
    {24, 64}, {88, 48}, {92, 124}, {52, 150}
};
static const char *msg_text[10] = {
    "BOA VIAGEM", "COMPRA OK", "VENDA OK", "SEM CR",
    "CARGA CHEIA", "SEM CARGA", "EMPRESTIMO +100",
    "DIVIDA PAGA", "NADA A PAGAR", "DESTINO NOVO"
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int cargo_total(void)
{
    return hold[0] + hold[1] + hold[2] + hold[3];
}

static int net_worth(void)
{
    int v = cash - loan, i;
    for (i = 0; i < 4; i++)
        v += hold[i] * price[i];
    return v;
}

static void sync_score(void)
{
    score = net_worth();
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void new_prices(void)
{
    int i, p;
    for (i = 0; i < 4; i++) {
        p = good_base[i] * price_factor[port][i] / 100;
        p = p * (75 + (int)(rnd() % 51)) / 100;
        if (p < 5) p = 5;
        if (p > 250) p = 250;
        price[i] = (unsigned char)p;
    }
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

/* linha de ate 15 caracteres nas tres versoes: CG6/RG6 em
 * fonte dobrada, SG6 em letras de bloco 3x3 (12 linhas) */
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

/* linhas do porto: 0 porto, 1 dia/CR, 2-5 mercadorias,
 * 6 navegar, 7 divida, 8 quantidade/carga, 9 mensagem,
 * 10-11 ajuda de teclas. Cursor 0-6 mapeia nas linhas
 * 2,3,4,5,6,7,8. Desenho incremental: so a linha que
 * muda e redesenhada. */
static void draw_port_row(int row)
{
    char buf[32];
    int cur = 0;
    buf[0] = 0;
    if (row == 0) {
        draw_row_text(0, port_name[port], C_TXT);
        return;
    }
    if (row == 1) {
        hud_pair(buf, "DIA ", day);
        hud_pair(buf, " CR ", cash);
        draw_row_text(1, buf, C_TXT);
        return;
    }
    if (row >= 2 && row <= 5) {
        int g = row - 2;
        cur = cursor == g;
        scat(buf, cur ? "> " : "  ");
        scat(buf, good_name[g]);
        hud_pair(buf, " ", price[g]);
        hud_pair(buf, " X", hold[g]);
    } else if (row == 6) {
        cur = cursor == 4;
        scat(buf, cur ? "> IR " : "  IR ");
        scat(buf, port_name[dest]);
    } else if (row == 7) {
        cur = cursor == 5;
        scat(buf, cur ? "> DIVIDA " : "  DIVIDA ");
        hud_pair(buf, "", loan);
    } else if (row == 8) {
        cur = cursor == 6;
        scat(buf, cur ? "> QTD " : "  QTD ");
        hud_pair(buf, "", qty);
        hud_pair(buf, " CARGA ", cargo_total());
    } else if (row == 9) {
        draw_row_text(9, msg_text[msg_id], C_ACC);
        return;
    } else if (row == 10) {
        draw_row_text(10, "O VENDE P COMP", C_TXT);
        return;
    } else {
        draw_row_text(11, "I/Q M CONFIRMA", C_TXT);
        return;
    }
    draw_row_text(row, buf, cur ? C_TREAS : C_TXT);
}

static void draw_port(void)
{
    int r;
    clear_screen();
    for (r = 0; r < 12; r++)
        draw_port_row(r);
}

static void set_msg(int id)
{
    msg_id = id;
    if (game_state == 2)
        draw_port_row(9);
}

/* desenho proprio do navio mercante */
static void draw_ship(int x, int y, unsigned char c)
{
    rect(x, y + 8, 18, 4, c);          /* casco */
    rect(x + 3, y + 12, 12, 2, c);
    rect(x + 8, y, 2, 8, c);           /* mastro */
    if (c != C_BG) {
        rect(x + 10, y + 1, 6, 6, C_TREAS);   /* vela */
        rect(x + 2, y + 2, 5, 5, C_TXT);
    }
}

static void draw_coast(void)
{
    /* costa estilizada da Inglaterra, desenho proprio */
    rect(14, 40, 4, 84, C_WALL);
    rect(14, 40, 56, 4, C_WALL);
    rect(70, 40, 4, 72, C_WALL);
    rect(38, 138, 44, 4, C_WALL);
    rect(14, 120, 28, 4, C_WALL);
}


static void draw_map_labels(void)
{
    /* rotulos ao lado dos portos, sem sair da tela */
#ifdef SG6
    mini_text(16, 16, "LIV", C_TXT);
    mini_text(34, 12, "NEW", C_TXT);
    mini_text(36, 31, "LON", C_TXT);
    mini_text(14, 37, "SOU", C_TXT);
#else
    draw_text_xy(32, 64, "LIV", C_TXT, 1);
    draw_text_xy(76, 48, "NEW", C_TXT, 1);
    draw_text_xy(76, 124, "LON", C_TXT, 1);
    draw_text_xy(36, 150, "SOU", C_TXT, 1);
#endif
}

static void draw_map(void)
{
    int i;
    char buf[32];
    clear_screen();
    buf[0] = 0;
    scat(buf, "IR ");
    scat(buf, port_name[dest]);
    draw_row_text(0, buf, C_TXT);
    buf[0] = 0;
    hud_pair(buf, "DIA ", day);
    hud_pair(buf, " CR ", cash);
    draw_row_text(1, buf, C_TXT);
    draw_coast();
    for (i = 0; i < 4; i++)
        rect(port_xy[i][0], port_xy[i][1], 6, 6, C_DANGER);
    draw_map_labels();
    /* ondas */
    for (i = 0; i < 6; i++)
        rect(8 + i * 20, 168 + (i & 1) * 8, 8, 2, C_ACC);
    draw_ship(ship_x, ship_y, C_PLAYER);
}

static void draw_title(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "OCEAN TRADER", C_TXT);
    draw_line(1, "COMPRE E VENDA", C_TXT);
    draw_line(2, "NAVEGUE LUCRE", C_TXT);
    draw_line(3, "META 4000", C_TXT);
    draw_line(4, "90 DIAS", C_TXT);
    draw_line(5, "M TECLADO", C_TXT);
    draw_line(6, "FOGO JOYSTICK", C_TXT);
    draw_line(7, "H AJUDA", C_TXT);
#else
    draw_line(0, "OCEAN TRADER", C_TXT);
    draw_ship(55, 36, C_PLAYER);
    draw_line(4, "COMPRE E VENDA", C_TXT);
    draw_line(5, "NAVEGUE LUCRE", C_TXT);
    draw_line(6, "META 4000", C_TXT);
    draw_line(7, "90 DIAS", C_TXT);
    draw_line(8, "M TECLADO", C_TXT);
    draw_line(9, "FOGO JOYSTICK", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "4 PORTOS", C_TXT);
    draw_line(2, "CARGA MAX 50", C_TXT);
    draw_line(3, "ARMS BULLION", C_TXT);
    draw_line(4, "SAO ILEGAIS", C_TXT);
    draw_line(5, "NEBLINA PIRATAS", C_TXT);
    draw_line(6, "PAGUE A DIVIDA", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "4 PORTOS", C_TXT);
    draw_line(3, "CARGA MAX 50", C_TXT);
    draw_line(4, "ARMS E BULLION", C_TXT);
    draw_line(5, "SAO ILEGAIS", C_TXT);
    draw_line(6, "NEBLINA PIRATAS", C_TXT);
    draw_line(7, "E TEMPESTADE", C_TXT);
    draw_line(8, "PAGUE A DIVIDA", C_TXT);
    draw_line(9, "15 DIAS 250", C_TXT);
    draw_line(10, "META 4000", C_TXT);
    draw_line(11, "M VOLTA", C_TXT);
#endif
}

static void draw_event(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, port_name[port], C_TXT);
    if (last_event == 1) {
        draw_line(1, "NEBLINA!", C_DANGER);
        draw_line(2, "MAIS 2 DIAS", C_TXT);
    } else if (last_event == 2) {
        draw_line(1, "TEMPESTADE!", C_DANGER);
        draw_line(2, "PERDEU CARGA", C_TXT);
    } else if (last_event == 3) {
        draw_line(1, "PIRATAS!", C_DANGER);
        draw_line(2, "ILEGAL AO MAR", C_TXT);
    } else if (last_event == 4) {
        draw_line(1, "VENTO BOM!", C_ACC);
        draw_line(2, "MENOS 1 DIA", C_TXT);
    } else {
        draw_line(1, "CHEGOU BEM", C_ACC);
    }
    buf[0] = 0; hud_pair(buf, "DIA ", day);
    hud_pair(buf, " CR ", cash);
    draw_line(3, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "VALOR ", net_worth());
    draw_line(4, buf, C_TXT);
    draw_line(6, "M CONTINUA", C_TXT);
#else
    draw_line(0, port_name[port], C_TXT);
    draw_ship(55, 36, C_PLAYER);
    if (last_event == 1) {
        draw_line(4, "NEBLINA!", C_DANGER);
        draw_line(5, "MAIS 2 DIAS", C_TXT);
    } else if (last_event == 2) {
        draw_line(4, "TEMPESTADE!", C_DANGER);
        draw_line(5, "PERDEU CARGA", C_TXT);
    } else if (last_event == 3) {
        draw_line(4, "PIRATAS!", C_DANGER);
        draw_line(5, "ILEGAL AO MAR", C_TXT);
    } else if (last_event == 4) {
        draw_line(4, "VENTO BOM!", C_ACC);
        draw_line(5, "MENOS 1 DIA", C_TXT);
    } else {
        draw_line(4, "CHEGOU BEM", C_ACC);
    }
    buf[0] = 0; hud_pair(buf, "DIA ", day);
    hud_pair(buf, " CR ", cash);
    draw_line(7, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "VALOR ", net_worth());
    draw_line(8, buf, C_TXT);
    draw_line(10, "M CONTINUA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, won ? "META BATIDA!" : "FIM DE JOGO", C_TXT);
    if (end_reason == 2)
        draw_line(1, "NAVIO TOMADO", C_DANGER);
    else if (end_reason == 3)
        draw_line(1, "PRAZO ESGOTADO", C_TXT);
    buf[0] = 0; hud_pair(buf, "VALOR ", score);
    draw_line(2, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(3, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "DIAS ", day);
    draw_line(4, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "VIAGENS ", voyages);
    draw_line(5, buf, C_TXT);
    draw_line(7, "M TITULO", C_TXT);
#else
    draw_ship(55, 30, C_PLAYER);
    draw_line(4, won ? "META BATIDA!" : "FIM DE JOGO", C_TXT);
    if (end_reason == 2)
        draw_line(5, "NAVIO TOMADO", C_DANGER);
    else if (end_reason == 3)
        draw_line(5, "PRAZO ESGOTADO", C_TXT);
    buf[0] = 0; hud_pair(buf, "VALOR ", score);
    draw_line(6, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(7, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "DIAS ", day);
    hud_pair(buf, " VIAG ", voyages);
    draw_line(8, buf, C_TXT);
    draw_line(10, "M TITULO", C_TXT);
#endif
}

static void setup_game(void)
{
    int i;
    games++;
    day = 1; cash = 1000; loan = 1000;
    port = 0; dest = 2; cursor = 0; qty = 1;
    voyages = 0; trades = 0; events_seen = 0;
    last_event = 0; force_event = -1; next_due = 16;
    pending_end = 0; end_reason = 0; won = 0;
    paused = 0; frame_no = 0; msg_id = 0;
    for (i = 0; i < 4; i++)
        hold[i] = 0;
    rng_state = 0xACE1U + (unsigned int)games * 977U;
    new_prices();
    sync_score();
    draw_port();
    game_state = 2;
}

static void end_game(int reason)
{
    end_reason = reason;
    won = reason == 1 ? 1 : 0;
    sync_score();
    if (won)
        sfx_fanfare();
    else
        sfx_doom();
    draw_end();
    game_state = 5;
}

static void buy_sell(int g, int dir)
{
    int cost = price[g] * qty;
    if (dir > 0) {
        if (cargo_total() + qty > 50) {
            set_msg(4); sfx_bad(); return;
        }
        if (cash < cost) {
            set_msg(3); sfx_bad(); return;
        }
        cash -= cost;
        hold[g] = (unsigned char)(hold[g] + qty);
        set_msg(1);
    } else {
        if (hold[g] < qty) {
            set_msg(5); sfx_bad(); return;
        }
        cash += cost;
        if (cash > 30000) cash = 30000;
        hold[g] = (unsigned char)(hold[g] - qty);
        set_msg(2);
    }
    trades++;
    sync_score();
    draw_port_row(1);
    draw_port_row(2 + g);
    draw_port_row(8);
    sfx_ok();
}

static void start_voyage(void)
{
    int roll;
    voyage_days = port_dist[port][dest];
    voyage_total = voyage_days * 45;
    voyage_frames = 0;
    if (force_event >= 0) {
        last_event = force_event;
        force_event = -1;
    } else {
        roll = (int)(rnd() % 100);
        if (roll < 45) last_event = 0;
        else if (roll < 60) last_event = 1;
        else if (roll < 75) last_event = 2;
        else if (roll < 90) last_event = 3;
        else last_event = 4;
    }
    ship_x = port_xy[port][0];
    ship_y = port_xy[port][1];
    prev_ship_x = ship_x;
    prev_ship_y = ship_y;
    game_state = 3;
    draw_map();
    sfx_enc();
}

static void arrive(void)
{
    int i, lose;
    port = dest;
    voyages++;
    if (last_event != 0)
        events_seen++;
    if (last_event == 1) {
        day += 2;                       /* neblina */
    } else if (last_event == 2) {       /* tempestade */
        lose = 5;
        for (i = 0; i < 4 && lose > 0; i++) {
            int take = hold[i] < lose ? hold[i] : lose;
            hold[i] = (unsigned char)(hold[i] - take);
            lose -= take;
        }
        if (lose == 5) {
            cash -= cash < 100 ? cash : 100;
        }
    } else if (last_event == 3) {       /* piratas */
        if (hold[0] + hold[3] > 0) {
            hold[0] = 0;                /* ilegal ao mar */
            hold[3] = 0;
        } else {
            cash -= cash / 7;
        }
    } else if (last_event == 4) {       /* vento bom */
        if (day > 1) day--;
    }
    new_prices();
    dest = (port + 1) & 3;
    /* vencimento do emprestimo a cada 15 dias */
    pending_end = 0;
    while (next_due <= day) {
        if (loan > 0) {
            int due;
            loan += loan / 10;          /* juros */
            due = loan < 250 ? loan : 250;
            if (cash < due) {
                pending_end = 2;        /* navio tomado */
                break;
            }
            cash -= due;
            loan -= due;
        }
        next_due += 15;
    }
    if (!pending_end && net_worth() >= 4000)
        pending_end = 1;
    if (!pending_end && day > 90)
        pending_end = 3;
    sync_score();
    if (last_event == 0 || last_event == 4)
        sfx_ok();
    else
        sfx_bad();
    draw_event();
    game_state = 4;
}

static void step_sailing(void)
{
    int x0 = port_xy[port][0], y0 = port_xy[port][1];
    int x1 = port_xy[dest][0], y1 = port_xy[dest][1];
    frame_no++;
    voyage_frames++;
    if (voyage_frames % 45 == 0) {
        day++;
        draw_row_text(1, "", C_TXT);
        {
            char buf[32];
            buf[0] = 0;
            hud_pair(buf, "DIA ", day);
            hud_pair(buf, " CR ", cash);
#ifdef SG6
            mini_text((64 - slen(buf) * 4) / 2, 4, buf, C_TXT);
#else
            draw_text_xy((128 - slen(buf) * 8) / 2,
                         line_y(1), buf, C_TXT, 2);
#endif
        }
    }
    ship_x = x0 + (x1 - x0) * voyage_frames / voyage_total;
    ship_y = y0 + (y1 - y0) * voyage_frames / voyage_total;
    if (ship_x != prev_ship_x || ship_y != prev_ship_y) {
        rect(prev_ship_x, prev_ship_y, 18, 14, C_BG);
        draw_coast();
        {
            int i;
            for (i = 0; i < 4; i++)
                rect(port_xy[i][0], port_xy[i][1], 6, 6,
                     C_DANGER);
        }
        draw_ship(ship_x, ship_y, C_PLAYER);
        if (frame_no % 15 == 0)
            draw_map_labels();
        prev_ship_x = ship_x;
        prev_ship_y = ship_y;
    }
    if (voyage_frames >= voyage_total)
        arrive();
}

static void step_port(int edge, int fire_edge)
{
    int old_cursor = cursor;
    frame_no++;
    if (edge & MOVE_UP)
        cursor = cursor > 0 ? cursor - 1 : 6;
    if (edge & MOVE_DOWN)
        cursor = cursor < 6 ? cursor + 1 : 0;
    if (cursor != old_cursor) {
        draw_port_row(2 + old_cursor);
        draw_port_row(2 + cursor);
        return;
    }
    if (cursor < 4) {
        if (edge & MOVE_RIGHT)
            buy_sell(cursor, 1);
        else if (edge & MOVE_LEFT)
            buy_sell(cursor, -1);
        else if (fire_edge)
            buy_sell(cursor, 1);
    } else if (cursor == 4) {
        if (edge & MOVE_RIGHT) {
            do { dest = (dest + 1) & 3; } while (dest == port);
            set_msg(9);
            draw_port_row(6);
        } else if (edge & MOVE_LEFT) {
            do { dest = (dest + 3) & 3; } while (dest == port);
            set_msg(9);
            draw_port_row(6);
        } else if (fire_edge) {
            start_voyage();
        }
    } else if (cursor == 5) {
        if (edge & MOVE_LEFT) {
            if (loan <= 2900) {
                loan += 100;
                cash += 100;
                set_msg(6);
                sync_score();
                draw_port_row(1);
                draw_port_row(7);
                sfx_ok();
            } else {
                sfx_bad();
            }
        } else if ((edge & MOVE_RIGHT) || fire_edge) {
            int amt = loan < 100 ? loan : 100;
            if (amt > cash) amt = cash;
            if (amt > 0) {
                cash -= amt;
                loan -= amt;
                set_msg(7);
                sync_score();
                draw_port_row(1);
                draw_port_row(7);
                sfx_ok();
            } else {
                set_msg(8);
                sfx_bad();
            }
        }
    } else {                            /* quantidade */
        if ((edge & MOVE_RIGHT) || (edge & MOVE_LEFT)
            || fire_edge) {
            qty = qty == 1 ? 5 : qty == 5 ? 10 : 1;
            draw_port_row(8);
            sfx_ok();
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
    int prev_fire = 0, prev_input = 0, i;
    game_state = 0;
    day = 1; cash = 1000; loan = 1000;
    port = 0; dest = 2; cursor = 0; qty = 1;
    score = 0; hi_score = 0; voyages = 0; trades = 0;
    events_seen = 0; last_event = 0; force_event = -1;
    next_due = 16; pending_end = 0; end_reason = 0;
    won = 0; paused = 0; frame_no = 0; games = 0;
    msg_id = 0; voyage_frames = 0; voyage_total = 1;
    voyage_days = 0; ship_x = 0; ship_y = 0;
    prev_ship_x = 0; prev_ship_y = 0;
    for (i = 0; i < 4; i++) {
        hold[i] = 0;
        price[i] = 0;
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
                || ev_char == '\\') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || fire_edge) {
                if (pending_end)
                    end_game(pending_end);
                else {
                    msg_id = 0;
                    draw_port();
                    game_state = 2;
                }
            }
        } else if (game_state == 2 || game_state == 3) {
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
                } else if (game_state == 2)
                    draw_port();
                else
                    draw_map();
            } else if (!paused) {
                if (game_state == 2)
                    step_port(edge, fire_edge);
                else
                    step_sailing();
            }
        }
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
