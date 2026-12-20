/*
 * BOULDER LOGIC ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ---------------------------------------------------
 * TROCA DECLARADA: o jogo pedido, Boulder Dash, nao se
 * confirmou como edicao ZX81 em descricoes publicas: o
 * original (First Star, 1984) e do ZX Spectrum 48K
 * (Front Runner), e as bases que o listam como
 * "ZX81/Spectrum" descrevem a versao Spectrum. A edicao
 * ZX81 confirmada do mesmo genero e "Boulder Logic"
 * (Bob Smith, Cronosoft, 2011, ZX80/81 16K): 32 minas
 * com cota de diamantes, ar limitado, saida apos a cota,
 * rochas e diamantes que caem, e "roamers" perigosos a
 * partir da segunda mina, mortos por rocha/diamante que
 * cai sobre eles. Nao havia pasta boulder-logic nem
 * boulder-dash entre os 152 jogos ja convertidos
 * (sequencias 01-38), conferido em
 * jogos-zx81-mc1000-github/repo/.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes; nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou fase original foi copiado (as
 * minas sao proprias, geradas por padroes e semente).
 * Adaptacoes (8 minas de tela unica em ciclo, vidas,
 * pontuacao, borboletas/vagalumes) no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 39 do conjunto ZX 81 - MC 1000. Modo de
 * jogo, IRQ propria, matriz direta pelo AY com reg7
 * reescrito a cada varredura, desenho incremental,
 * quem comeca escolhe teclado/joystick (Q e o baixo
 * do joystick 1). Tres versoes: CG6 colorida
 * 128x192/4 cores ($80=$98), fiel RG6/HGR mono
 * 256x192 ($80=$9E) e blocos SG6 64x48 ($80=$60,
 * letras de bloco; A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80 miscompila).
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
#define C_WALL    2
#define C_PLAYER  1
#define C_ANT   3
#define C_DOT     1
#define C_LOOT    1
#define C_CAP    0
#define C_GREN     1
#define C_PAD     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_ANT   0
#define C_DOT     0
#define C_FRUIT   0
#define C_CAP    0
#define C_GREN     0
#define C_PAD     0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PLAYER  1
#define C_ANT   3
#define C_DOT     1
#define C_LOOT    1
#define C_CAP    1
#define C_GREN     1
#define C_PAD     3
#define BG_BYTE   0xAA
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
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe */
        if (y1 & 0x04) {                      /* Q = baixo joy1 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq */
        if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = pausa */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = pausa */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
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


/* ---------------- o programa ------------------------------------
 * Boulder Logic: cavar a mina, juntar a cota de
 * diamantes antes de o ar acabar e sair pela porta,
 * sem ser esmagado pelas rochas que caem nem tocado
 * pelos vagalumes e borboletas. Implementacao original. */
#define GW 24
#define GH 24
/* celulas: 0 vazio 1 terra 2 parede 3 rocha 4 diamante
 * 5 saida 6..9 vagalume (dir 0..3) 10..13 borboleta */
#define CELL_EMPTY 0
#define CELL_DIRT 1
#define CELL_WALL 2
#define CELL_ROCK 3
#define CELL_GEM 4
#define CELL_EXIT 5

#if defined(SG6)
#define C_DIRT 3
#define C_WALLC 2
#define C_ROCKC 1
#define C_GEMC 0
#define C_PLAYC 1
#define C_FIREC 0
#define C_BUTTC 1
#define C_EXITC 0
#elif defined(MONO)
#define C_DIRT 0
#define C_WALLC 0
#define C_ROCKC 0
#define C_GEMC 0
#define C_PLAYC 0
#define C_FIREC 0
#define C_BUTTC 0
#define C_EXITC 0
#else
#define C_DIRT 3
#define C_WALLC 0
#define C_ROCKC 1
#define C_GEMC 1
#define C_PLAYC 0
#define C_FIREC 3
#define C_BUTTC 1
#define C_EXITC 0
#endif

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, lives, level, cycle, start_level;
int diamonds, quota, time_left, exit_open;
int player_x, player_y, exit_x, exit_y;
int paused, frame_no, roamer_count, rocks_count;
unsigned char cave[GW * GH];
static unsigned char falling_bits[(GW * GH) / 8];
static unsigned char moved_bits[(GW * GH) / 8];
static int bit_get(unsigned char *a, int i)
{
    return (a[i >> 3] >> (i & 7)) & 1;
}
static void bit_set(unsigned char *a, int i)
{
    a[i >> 3] |= (unsigned char)(1 << (i & 7));
}
static void bit_clr(unsigned char *a, int i)
{
    a[i >> 3] &= (unsigned char)~(1 << (i & 7));
}
static char msg[28];
static int fire_prev, score_at_start, next_bonus;
static int move_counter, phys_counter, timer_counter;
static int sound_timer, phys_parity, last_fire_frame;
static unsigned int rng_state;

static const int dir_dx[4] = { 1, 0, -1, 0 };
static const int dir_dy[4] = { 0, 1, 0, -1 };

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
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
static void txt3(int y, int ysg, const char *s, const char *curto)
{
#ifdef SG6
    mini_centered(ysg, curto);
    (void)y; (void)s;
#else
    draw_small_centered(y, s);
    (void)ysg; (void)curto;
#endif
}
static void big_title(const char *s)
{
#ifdef SG6
    mini_centered(0, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 2, s, C_TXT, 2);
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
static void tone_short(int period)
{
    ay_tone(0, period, 9);
    sound_timer = 3;
}

/* ---------------- desenho da mina ------------------------------- */
/* padroes 4x4 proprios precalculados em bytes: celula
 * alinhada ao byte na CG6 (4 px = 1 byte) e ao nibble
 * na RG6; mina inteira por escrita direta na VRAM.
 * Indices: 0 terra 1 parede 2 rocha 3 diamante
 * 4 saida fechada 5 vagalume 6 borboleta 7 mineiro
 * 8 saida aberta */
#ifndef SG6
#if defined(MONO)
static const unsigned char pat_byte[9][4] = {
    {0x00,0x30,0x00,0x03},
    {0x30,0x30,0xFF,0xC0},
    {0xC3,0x30,0x00,0xCF},
    {0xC3,0x3C,0xC3,0xF3},
    {0x00,0x3C,0x3C,0x3C},
    {0xFF,0xC3,0xFF,0xFF},
    {0x0F,0x0F,0x0F,0x0F},
    {0xFF,0xC3,0x3C,0x33},
    {0x00,0x3C,0x3C,0x3C}
};
#else
static const unsigned char pat_byte[9][4] = {
    {0xFF,0xEF,0xFF,0xFE},
    {0x20,0x20,0xAA,0x80},
    {0x96,0x65,0x55,0x9A},
    {0x96,0x7D,0x96,0xA6},
    {0x00,0x28,0x28,0x28},
    {0x69,0xBE,0x96,0xAA},
    {0x5E,0x5E,0x5E,0x5E},
    {0x96,0x82,0x14,0x22},
    {0x55,0x7D,0x7D,0x7D}
};
#endif
static void draw_pat(int cx, int cy, int which)
{
    unsigned char *v = (unsigned char *)0x8000
        + (36 + cy * 4) * 32;
    int r;
    for (r = 0; r < 4; r++) {
        v[4 + cx] = pat_byte[which][r];
        v += 32;
    }
}
#endif
static void draw_cell(int cx, int cy)
{
    int kind = cave[cy * GW + cx];
#ifdef SG6
    int ex = 8 + cx * 2;
    int ey = 8 + cy;
    if (kind == CELL_EMPTY) {
        rect_el(ex, ey, 2, 1, 4);
    } else if (kind == CELL_DIRT) {
        rect_el(ex, ey, 2, 1, C_DIRT);
    } else if (kind == CELL_WALL) {
        rect_el(ex, ey, 2, 1, C_WALLC);
    } else if (kind == CELL_ROCK) {
        rect_el(ex, ey, 2, 1, 4);
        sg_plot_el(ex, ey, C_ROCKC);
    } else if (kind == CELL_GEM) {
        rect_el(ex, ey, 2, 1, 4);
        sg_plot_el(ex + 1, ey, C_GEMC);
    } else if (kind == CELL_EXIT) {
        rect_el(ex, ey, 2, 1, exit_open ? C_ROCKC : C_EXITC);
    } else if (kind < 10) {
        rect_el(ex, ey, 2, 1, C_FIREC);
    } else {
        rect_el(ex, ey, 2, 1, 4);
        sg_plot_el(ex, ey, C_BUTTC);
        sg_plot_el(ex + 1, ey, C_DIRT);
    }
#else
    if (kind == CELL_EMPTY) {
        int r;
        unsigned char *v = (unsigned char *)0x8000
            + (36 + cy * 4) * 32;
        for (r = 0; r < 4; r++) {
#ifdef MONO
            v[4 + cx] = 0xFF;
#else
            v[4 + cx] = 0xAA;
#endif
            v += 32;
        }
    } else if (kind == CELL_EXIT)
        draw_pat(cx, cy, exit_open ? 8 : 4);
    else if (kind < CELL_EXIT)
        draw_pat(cx, cy, kind - 1);
    else
        draw_pat(cx, cy, kind < 10 ? 5 : 6);
#endif
}
static void draw_player(void)
{
#ifdef SG6
    rect_el(8 + player_x * 2, 8 + player_y, 2, 1, C_PLAYC);
#else
    draw_pat(player_x, player_y, 7);
#endif
}
static void draw_cave(void)
{
    int x, y;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            draw_cell(x, y);
    draw_player();
}
static void clear_top(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 0; i < 64; i++)
        v[i] = 0;
#else
    rect(0, 0, 128, 24, C_BG);
#endif
}
static void clear_bottom(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 384; i < 512; i++)
        v[i] = 0;
#else
    rect(0, 136, 128, 56, C_BG);
#endif
}
static void draw_bottom(void)
{
    clear_bottom();
    if (msg[0])
        txt2(140, 36, msg);
    if (game_state == 2) {
        txt2(152, 39, "SETAS FOGO PEGA");
        txt3(164, 42, "P PAUSA X TITULO", "P PAUSA X");
    }
}
static void scat_num(char *buf, const char *pre, int v)
{
    char num[10];
    scat(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    scopy(buf, "PONTOS");
    scat_num(buf, " ", score);
    scat_num(buf, " VIDAS ", lives);
    scopy(curto, "PTS");
    scat_num(curto, " ", score);
    scat_num(curto, " V", lives);
    txt3(4, 0, buf, curto);
    scopy(buf, "MINA");
    scat_num(buf, " ", level);
    scat_num(buf, " DIAM ", diamonds);
    scat_num(buf, "/", quota);
    scat_num(buf, " AR ", time_left);
    scopy(curto, "M");
    scat_num(curto, "", level);
    scat_num(curto, " D", diamonds);
    scat_num(curto, "/", quota);
    scat_num(curto, " AR", time_left);
    txt3(14, 3, buf, curto);
}
static void draw_arena(void)
{
    clear_screen();
    draw_hud();
    draw_cave();
    draw_bottom();
}

/* ---------------- geracao das minas (proprias) ------------------ */
static int far_from_player(int x, int y, int d)
{
    int dx = x - player_x;
    int dy = y - player_y;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx + dy > d;
}
static void build_cave(void)
{
    int i, x, y, n, tries, pat;
    rng_state = (unsigned int)(0x2B7EU + level * 977
                               + cycle * 131);
    quota = 7 + level + cycle;
    if (quota > 18) quota = 18;
    time_left = 155 - level * 5 - cycle * 10;
    if (time_left < 70) time_left = 70;
    diamonds = 0;
    exit_open = 0;
    player_x = 1;
    player_y = 1;
    exit_x = GW - 2;
    exit_y = GH - 2;
    for (i = 0; i < GW * GH; i++)
        cave[i] = CELL_DIRT;
    for (i = 0; i < (GW * GH) / 8; i++) {
        falling_bits[i] = 0;
        moved_bits[i] = 0;
    }
    for (x = 0; x < GW; x++) {
        cave[x] = CELL_WALL;
        cave[(GH - 1) * GW + x] = CELL_WALL;
    }
    for (y = 0; y < GH; y++) {
        cave[y * GW] = CELL_WALL;
        cave[y * GW + GW - 1] = CELL_WALL;
    }
    pat = (level - 1) % 4;
    if (pat == 0) {              /* barras verticais com vao */
        for (y = 3; y < 21; y++) {
            if (y != 11) cave[y * GW + 8] = CELL_WALL;
            if (y != 16) cave[y * GW + 16] = CELL_WALL;
        }
    } else if (pat == 1) {       /* barras horizontais */
        for (x = 3; x < 21; x++) {
            if (x != 7) cave[8 * GW + x] = CELL_WALL;
            if (x != 15) cave[16 * GW + x] = CELL_WALL;
        }
    } else if (pat == 2) {       /* blocos nos cantos */
        for (y = 0; y < 3; y++)
            for (x = 0; x < 4; x++) {
                cave[(4 + y) * GW + 3 + x] = CELL_WALL;
                cave[(4 + y) * GW + 17 + x] = CELL_WALL;
                cave[(17 + y) * GW + 3 + x] = CELL_WALL;
                cave[(17 + y) * GW + 17 + x] = CELL_WALL;
            }
    } else {                     /* cruz com vao central */
        for (y = 4; y < 10; y++) cave[y * GW + 12] = CELL_WALL;
        for (y = 14; y < 20; y++) cave[y * GW + 12] = CELL_WALL;
        for (x = 4; x < 10; x++) cave[12 * GW + x] = CELL_WALL;
        for (x = 14; x < 20; x++) cave[12 * GW + x] = CELL_WALL;
    }
    /* bolsões vazios por passeios aleatorios */
    for (n = 0; n < 7; n++) {
        x = 2 + rnd() % (GW - 4);
        y = 2 + rnd() % (GH - 4);
        for (i = 0; i < 14; i++) {
            if (cave[y * GW + x] == CELL_DIRT)
                cave[y * GW + x] = CELL_EMPTY;
            x += dir_dx[rnd() % 4];
            y += dir_dy[rnd() % 4];
            if (x < 1) x = 1;
            if (x > GW - 2) x = GW - 2;
            if (y < 1) y = 1;
            if (y > GH - 2) y = GH - 2;
        }
    }
    cave[GW + 1] = CELL_EMPTY;
    cave[GW + 2] = CELL_EMPTY;
    cave[2 * GW + 1] = CELL_EMPTY;
    cave[exit_y * GW + exit_x] = CELL_EXIT;
    /* diamantes na terra: cota + folga */
    n = 0;
    tries = 0;
    while (n < quota + 8 && tries < 3000) {
        tries++;
        x = 1 + rnd() % (GW - 2);
        y = 1 + rnd() % (GH - 2);
        if (cave[y * GW + x] != CELL_DIRT)
            continue;
        if (!far_from_player(x, y, 3))
            continue;
        cave[y * GW + x] = CELL_GEM;
        n++;
    }
    /* rochas apoiadas na terra/parede, longe da largada */
    rocks_count = 0;
    tries = 0;
    while (rocks_count < 14 + level * 2 && tries < 3000) {
        int below;
        tries++;
        x = 2 + rnd() % (GW - 4);
        y = 1 + rnd() % (GH - 3);
        if (cave[y * GW + x] != CELL_DIRT)
            continue;
        if (!far_from_player(x, y, 3))
            continue;
        below = cave[(y + 1) * GW + x];
        if (below == CELL_EMPTY || below == CELL_EXIT)
            continue;
        cave[y * GW + x] = CELL_ROCK;
        rocks_count++;
    }
    /* vagalumes/borboletas em salinhas fechadas (mina 2+) */
    roamer_count = 0;
    if (level >= 2) {
        int want = 1 + level / 2;
        if (want > 4) want = 4;
        tries = 0;
        while (roamer_count < want && tries < 3000) {
            int ok = 1, dx, dy;
            tries++;
            x = 3 + rnd() % (GW - 6);
            y = 3 + rnd() % (GH - 6);
            if (!far_from_player(x, y, 8))
                continue;
            for (dy = -1; dy <= 1 && ok; dy++)
                for (dx = -1; dx <= 1; dx++)
                    if (cave[(y + dy) * GW + x + dx]
                        != CELL_DIRT)
                        ok = 0;
            if (!ok)
                continue;
            for (dy = -1; dy <= 1; dy++)
                for (dx = -1; dx <= 1; dx++)
                    cave[(y + dy) * GW + x + dx] = CELL_EMPTY;
            cave[y * GW + x] = (unsigned char)(
                (roamer_count % 2) ? 10 : 6);
            roamer_count++;
        }
    }
    score_at_start = score;
    move_counter = 0;
    phys_counter = 0;
    timer_counter = 0;
    phys_parity = 0;
}

/* ---------------- telas ----------------------------------------- */
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("BOULDER LOGIC");
    draw_cave();
    clear_bottom();
    num_buf(buf, "MINA INICIAL ", start_level, "  D MUDA");
    txt3(140, 36, buf, "D MINA");
    txt3(152, 39, "M FOGO JOGA  H AJUDA", "M FOGO H");
    txt3(164, 42, "COTE DIAMANTES E SAIA", "COTE E SAIA");
}
static const char *help_lines[8] = {
    "CAVE A TERRA", "COTE DIAMANTES", "SAIDA ABRE SAIA",
    "AR ACABA MATA", "ROCHA QUE CAI MATA",
    "EMPURRE ROCHA LADO", "FOGO+SETA PEGA",
    "ESMAGUE BORBOLETA"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    for (i = 0; i < 8; i++)
        txt2(40 + i * 14, 9 + i * 3, help_lines[i]);
    txt2(168, 42, "M FOGO VOLTA");
}
static void draw_over(void)
{
    char buf[40], num[10];
    clear_screen();
    big_title("FIM DE JOGO");
    num_buf(buf, "PONTOS ", score, "");
    txt2(60, 12, buf);
    scopy(buf, "MINA ");
    num_to_str(num, level);
    scat(buf, num);
    scat(buf, "  CICLO ");
    num_to_str(num, cycle + 1);
    scat(buf, num);
    txt3(76, 18, buf, buf);
    txt3(100, 27, "M FOGO JOGA DE NOVO", "M FOGO NOVO");
    txt3(114, 30, "X TITULO", "X TITULO");
}
static void setup_title(void)
{
    game_state = 0;
    level = start_level;
    cycle = 0;
    score = 0;
    lives = 3;
    paused = 0;
    scopy(msg, "");
    build_cave();
    draw_title();
}
static void new_game(void)
{
    game_state = 2;
    score = 0;
    lives = 3;
    level = start_level;
    cycle = 0;
    next_bonus = 500;
    paused = 0;
    scopy(msg, "");
    mirror_score();
    build_cave();
    draw_arena();
}

/* ---------------- regras ---------------------------------------- */
static void add_score(int pts)
{
    score += pts;
    mirror_score();
    if (score >= next_bonus) {
        lives++;
        next_bonus += 500;
        scopy(msg, "VIDA EXTRA!");
        draw_bottom();
        sfx_enc();
    }
}
static void collect_gem(void)
{
    diamonds++;
    add_score(exit_open ? 25 : 10);
    tone_short(128);
    if (!exit_open && diamonds >= quota) {
        exit_open = 1;
        draw_cell(exit_x, exit_y);
        scopy(msg, "COTA! SAIDA ABERTA");
        draw_bottom();
        sfx_enc();
    }
    draw_hud();
}
static void explode_at(int cx, int cy, int fill)
{
    int dx, dy;
    for (dy = -1; dy <= 1; dy++)
        for (dx = -1; dx <= 1; dx++) {
            int x = cx + dx, y = cy + dy, k;
            if (x < 1 || x >= GW - 1 || y < 1 || y >= GH - 1)
                continue;
            k = cave[y * GW + x];
            if (k == CELL_WALL || k == CELL_EXIT)
                continue;
            cave[y * GW + x] = (unsigned char)fill;
            bit_clr(falling_bits, y * GW + x);
            draw_cell(x, y);
        }
}
static void die(const char *why)
{
    lives--;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3;
        draw_over();
        return;
    }
    score = score_at_start;
    mirror_score();
    scopy(msg, why);
    build_cave();
    draw_arena();
}
static void complete_cave(void)
{
    char buf[28];
    add_score(time_left * 2);
    sfx_fanfare();
    level++;
    if (level > 8) {
        level = 1;
        cycle++;
    }
    num_buf(buf, "MINA ", level, "");
    scopy(msg, buf);
    build_cave();
    draw_arena();
}
static int enemy_adjacent(void)
{
    int d;
    for (d = 0; d < 4; d++) {
        int x = player_x + dir_dx[d];
        int y = player_y + dir_dy[d];
        if (cave[y * GW + x] >= 6)
            return 1;
    }
    return 0;
}
static void player_act(int dir, int grab)
{
    int nx = player_x + dir_dx[dir];
    int ny = player_y + dir_dy[dir];
    int kind = cave[ny * GW + nx];
    if (grab) {
        if (kind == CELL_DIRT) {
            cave[ny * GW + nx] = CELL_EMPTY;
            draw_cell(nx, ny);
            tone_short(320);
        } else if (kind == CELL_GEM) {
            cave[ny * GW + nx] = CELL_EMPTY;
            draw_cell(nx, ny);
            collect_gem();
        }
        return;
    }
    if (kind == CELL_WALL)
        return;
    if (kind == CELL_EXIT) {
        if (exit_open)
            complete_cave();
        return;
    }
    if (kind >= 6) {
        die("TOCOU NO BICHO!");
        return;
    }
    if (kind == CELL_ROCK) {
        int bx, by;
        if (dir_dy[dir] != 0)
            return;
        bx = nx + dir_dx[dir];
        by = ny;
        if (cave[by * GW + bx] != CELL_EMPTY)
            return;
        cave[by * GW + bx] = CELL_ROCK;
        bit_clr(falling_bits, by * GW + bx);
        cave[ny * GW + nx] = CELL_EMPTY;
        draw_cell(bx, by);
        tone_short(420);
    } else if (kind == CELL_DIRT) {
        cave[ny * GW + nx] = CELL_EMPTY;
        tone_short(320);
    } else if (kind == CELL_GEM) {
        cave[ny * GW + nx] = CELL_EMPTY;
        collect_gem();
        if (game_state != 2)
            return;
    }
    draw_cell(player_x, player_y);
    player_x = nx;
    player_y = ny;
    draw_player();
    if (enemy_adjacent()) {
        explode_at(player_x, player_y, CELL_EMPTY);
        die("TOCOU NO BICHO!");
    }
}
static void physics(void)
{
    int x, y, xi;
    phys_parity = phys_parity ? 0 : 1;
    for (y = 0; y < (GW * GH) / 8; y++)
        moved_bits[y] = 0;
    for (y = GH - 2; y >= 1; y--) {
        for (xi = 0; xi < GW - 2; xi++) {
            int idx, kind, below;
            x = phys_parity ? (1 + xi) : (GW - 2 - xi);
            idx = y * GW + x;
            kind = cave[idx];
            if (kind == CELL_ROCK || kind == CELL_GEM) {
                int bx = x, by = y + 1;
                below = cave[by * GW + bx];
                if (bx == player_x && by == player_y) {
                    if (bit_get(falling_bits, idx)) {
                        cave[idx] = CELL_EMPTY;
                        bit_clr(falling_bits, idx);
                        draw_cell(x, y);
                        explode_at(player_x, player_y,
                                   CELL_EMPTY);
                        die("ESMAGADO!");
                        return;
                    }
                    bit_clr(falling_bits, idx);
                    continue;
                }
                if (below >= 6) {
                    if (bit_get(falling_bits, idx)) {
                        int butterfly = below >= 10;
                        cave[idx] = CELL_EMPTY;
                        bit_clr(falling_bits, idx);
                        draw_cell(x, y);
                        explode_at(bx, by, butterfly
                                   ? CELL_GEM : CELL_EMPTY);
                        tone_short(200);
                        if (enemy_adjacent()) {
                            die("TOCOU NO BICHO!");
                            return;
                        }
                    } else {
                        bit_clr(falling_bits, idx);
                    }
                    continue;
                }
                if (below == CELL_EMPTY) {
                    cave[by * GW + bx] = (unsigned char)kind;
                    bit_set(falling_bits, by * GW + bx);
                    cave[idx] = CELL_EMPTY;
                    bit_clr(falling_bits, idx);
                    draw_cell(x, y);
                    draw_cell(bx, by);
                    continue;
                }
                if (below == CELL_ROCK || below == CELL_GEM
                    || below == CELL_WALL) {
                    int s, done = 0;
                    for (s = 0; s < 2 && !done; s++) {
                        int sx = x + (s ? 1 : -1);
                        if (cave[y * GW + sx] == CELL_EMPTY
                            && cave[(y + 1) * GW + sx]
                               == CELL_EMPTY
                            && !(sx == player_x
                                 && y == player_y)) {
                            cave[y * GW + sx] =
                                (unsigned char)kind;
                            bit_set(falling_bits, y * GW + sx);
                            cave[idx] = CELL_EMPTY;
                            bit_clr(falling_bits, idx);
                            draw_cell(x, y);
                            draw_cell(sx, y);
                            done = 1;
                        }
                    }
                    if (done)
                        continue;
                }
                bit_clr(falling_bits, idx);
            } else if (kind >= 6 && !bit_get(moved_bits, idx)) {
                int dir = kind & 3;
                int butterfly = kind >= 10;
                int t, nd;
                if ((x == player_x + 1 || x == player_x - 1)
                    && y == player_y) {
                    explode_at(player_x, player_y, CELL_EMPTY);
                    die("TOCOU NO BICHO!");
                    return;
                }
                if ((y == player_y + 1 || y == player_y - 1)
                    && x == player_x) {
                    explode_at(player_x, player_y, CELL_EMPTY);
                    die("TOCOU NO BICHO!");
                    return;
                }
                for (t = 0; t < 4; t++) {
                    int nx, ny;
                    if (t == 0)
                        nd = butterfly ? ((dir + 1) & 3)
                                       : ((dir + 3) & 3);
                    else if (t == 1)
                        nd = dir;
                    else if (t == 2)
                        nd = butterfly ? ((dir + 3) & 3)
                                       : ((dir + 1) & 3);
                    else
                        nd = (dir + 2) & 3;
                    nx = x + dir_dx[nd];
                    ny = y + dir_dy[nd];
                    if (nx == player_x && ny == player_y) {
                        explode_at(player_x, player_y,
                                   CELL_EMPTY);
                        die("TOCOU NO BICHO!");
                        return;
                    }
                    if (cave[ny * GW + nx] == CELL_EMPTY) {
                        cave[ny * GW + nx] = (unsigned char)(
                            (butterfly ? 10 : 6) + nd);
                        bit_set(moved_bits, ny * GW + nx);
                        cave[idx] = CELL_EMPTY;
                        draw_cell(x, y);
                        draw_cell(nx, ny);
                        break;
                    }
                    if (t == 3) {
                        cave[idx] = (unsigned char)(
                            (butterfly ? 10 : 6)
                            + ((dir + 2) & 3));
                    }
                }
            }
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
    game_state = 0;
    score = 0;
    lives = 3;
    level = 1;
    cycle = 0;
    start_level = 1;
    diamonds = 0;
    quota = 8;
    time_left = 150;
    exit_open = 0;
    player_x = 1;
    player_y = 1;
    exit_x = GW - 2;
    exit_y = GH - 2;
    paused = 0;
    frame_no = 0;
    roamer_count = 0;
    rocks_count = 0;
    fire_prev = 0;
    score_at_start = 0;
    next_bonus = 500;
    move_counter = 0;
    phys_counter = 0;
    timer_counter = 0;
    sound_timer = 0;
    phys_parity = 0;
    last_fire_frame = -100;
    rng_state = 0xACE1U;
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
    setup_title();
    for (;;) {
        int input, fire_held, fire_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev)
            fire_edge = 1;
        fire_prev = fire_held;
        if (sound_timer > 0) {
            sound_timer--;
            if (sound_timer == 0)
                ay_tone(0, 0, 0);
        }
        if (!paused)
            frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_level++;
                if (start_level > 8)
                    start_level = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "");
                draw_bottom();
            } else if (control_joystick_mode && fire_edge
                       && input == MOVE_FIRE) {
                /* toque duplo do fogo (sem direcao) pausa */
                if (frame_no - last_fire_frame < 45) {
                    paused = paused ? 0 : 1;
                    scopy(msg, paused ? "PAUSA" : "");
                    draw_bottom();
                    last_fire_frame = -100;
                } else {
                    last_fire_frame = frame_no;
                }
            } else if (!paused) {
                int dir = -1;
                if (input & MOVE_RIGHT) dir = 0;
                else if (input & MOVE_DOWN) dir = 1;
                else if (input & MOVE_LEFT) dir = 2;
                else if (input & MOVE_UP) dir = 3;
                move_counter++;
                if (dir >= 0 && move_counter >= 4) {
                    move_counter = 0;
                    player_act(dir, fire_held);
                }
                if (game_state == 2) {
                    phys_counter++;
                    if (phys_counter >= 6) {
                        phys_counter = 0;
                        physics();
                    }
                }
                if (game_state == 2 && !paused) {
                    timer_counter++;
                    if (timer_counter >= 30) {
                        timer_counter = 0;
                        time_left--;
                        draw_hud();
                        if (time_left <= 0) {
                            explode_at(player_x, player_y,
                                       CELL_EMPTY);
                            die("AR ACABOU!");
                        }
                    }
                    if (exit_open && (frame_no % 15) == 0)
                        draw_cell(exit_x, exit_y);
                }
            }
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'
                               || ev_char == '['))) {
                new_game();
                fire_prev = 1;
            }
        }
        frame_wait();
    }
    return 0;
}
