/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 53
 * era THE WAY OF THE EXPLODING FIST, mas nao se
 * confirmou edicao ZX81 dele em descricoes publicas:
 * The Way of the Exploding Fist (Beam Software /
 * Melbourne House, 1985) consta para Commodore 64,
 * ZX Spectrum, Amstrad CPC, BBC Micro, Acorn Electron
 * e Commodore 16, sem ZX81 nas listas de plataformas.
 * Por isso esta conversao e de outro classico ZX81
 * confirmado e ainda nao convertido no conjunto
 * (conferido contra os slugs do repositorio do
 * conjunto e as pastas ja criadas da sequencia 53,
 * sem repetir os 208 anteriores nem os outros pedidos
 * da sequencia 53 -- International Karate, Barbarian
 * e IK+): TREASURE QUEST.
 *
 * TREASURE QUEST ZX81 -> CCE MC-1000
 * ----------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Treasure Quest (originalmente "Em busca dos
 * tesouros"), de Tadeu Curinga da Silva, lancado no
 * Brasil em 1986 para o Sinclair ZX81 (e clones
 * brasileiros), aventura de selva inspirada em
 * Pitfall com 313 telas desenhadas a mao: pular
 * pedras rolantes, fogueiras e cobras, balancar em
 * cipos sobre abismos e rios e pular nas cabecas dos
 * crocodilos, em busca dos tesouros. Recriacao
 * original, escrita do zero em C (z88dk, +mc1000),
 * com 32 telas (adaptacao declarada). Nenhuma ROM foi
 * baixada e nenhum codigo, texto, desenho ou som de
 * edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 53 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (heroi,
 * perigo e HUD), quem comeca escolhe teclado/
 * joystick (Q e baixo do joystick 1). Tres versoes:
 * CG6 colorida (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos, placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS abaixo de $4000
 * (16 KB). Sem soma de comparacoes booleanas.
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
int key_thr_up, key_thr_dn;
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
    key_thr_up = 0; key_thr_dn = 0;
    if (!control_joystick_mode) {
        if (scan_line(0xFE) & 0x04) key_thr_up = 1;  /* P acelera */
        if (scan_line(0x7F) & 0x02) key_thr_dn = 1;  /* O reduz */
    }
    if (scan_line(0xDF) & 0x02) {                      /* M = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pausa */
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
 * TREASURE QUEST: selva de telas laterais no espirito
 * descrito publicamente (313 telas no original; aqui
 * 32 telas em anel, adaptacao declarada). Correr e
 * pular pedras rolantes, cobras, fogueiras e
 * escorpioes, atravessar rios pulando nas cabecas dos
 * crocodilos (boca aberta mata) e abismos agarrado ao
 * cipo que balanca. Coletar os 7 tesouros vence;
 * 3 vidas e tempo correndo. D no titulo escolhe o
 * nivel 0 a 2 (perigos mais rapidos, menos tempo). */
#if defined(SG6)
#define C_SKY    4
#define C_CANOPY 0
#define C_GROUND 0
#define C_DIRT   3
#define C_TRUNK  3
#define C_HERO   1
#define C_HAT    3
#define C_HAZ    3
#define C_WATER  2
#define C_PANEL  4
#define C_PTXT   1
#define C_LOOTC  1
#elif defined(MONO)
#define C_SKY    1
#define C_CANOPY 0
#define C_GROUND 0
#define C_DIRT   0
#define C_TRUNK  0
#define C_HERO   0
#define C_HAT    0
#define C_HAZ    0
#define C_WATER  1
#define C_PANEL  0
#define C_PTXT   1
#define C_LOOTC  0
#else
#define C_SKY    2
#define C_CANOPY 0
#define C_GROUND 0
#define C_DIRT   3
#define C_TRUNK  3
#define C_HERO   1
#define C_HAT    3
#define C_HAZ    3
#define C_WATER  2
#define C_PANEL  3
#define C_PTXT   1
#define C_LOOTC  1
#endif

#define GROUND_Y 152
#define N_SCREENS 32

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int lives, treasures, screen_no, time_left;
int hero_x, hero_y, hero_vy, on_ground, on_vine, facing;
int ducking, hazard_x, hazard_dir, vine_phase;
int won, paused, frame_no, deaths, jumps, collected;
static int sfx_timer, msg_timer, hud_timer, invuln, anim;
static int prev_hx, prev_hy, prev_haz_x, prev_vine_x, prev_vine_y;
static int prev_leg, prev_duck, prev_haz_anim;
static int fire_prev_u, time_acc;
static unsigned int rng_state;
static char msg[32];
static char msg_short[16];

/* tipo de perigo por tela: 0 pedra 1 cobra 2 fogo
 * 3 rio/crocodilos 4 abismo/cipo 5 escorpiao */
static const unsigned char screen_type[N_SCREENS] = {
    0,1,2,5, 3,0,4,1, 2,5,0,3, 4,2,1,0,
    5,3,2,4, 1,0,5,2, 3,4,0,1, 2,5,3,4
};
/* telas com tesouro (7 no total) */
static const unsigned char screen_loot[N_SCREENS] = {
    0,0,0,1, 0,0,0,1, 0,0,0,1, 0,0,0,1,
    0,0,0,1, 0,0,0,1, 0,0,0,1, 0,0,0,0
};
/* seno x16 p/ o balanco do cipo */
static const signed char swing[16] = {
    0,6,11,15,16,15,11,6,0,-6,-11,-15,-16,-15,-11,-6
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void add_score(int n)
{
    if (n > 0) {
        score += (unsigned int)n;
        if (score > 65000U) score = 65000U;
    }
    mirror_score();
}
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}
static void set_msg(const char *s, const char *curto)
{
    scopy(msg, s);
    scopy(msg_short, curto);
    msg_timer = 150;
}
static int cur_type(void) { return screen_type[screen_no]; }
static int loot_here(void)
{
    if (!screen_loot[screen_no]) return 0;
    if (collected & (1 << (screen_no / 4))) return 0;
    return 1;
}
static int gap_left(void) { return cur_type() == 3 ? 40 : 42; }
static int gap_right(void) { return cur_type() == 3 ? 90 : 88; }
static int has_gap(void)
{
    int t = cur_type();
    return t == 3 || t == 4;
}
static int croc_open(void)
{
    return ((frame_no / 45) % 2) == 1;
}
static int vine_bottom_x(void)
{
    return 64 + swing[vine_phase & 15] * 2;
}
static int vine_bottom_y(void)
{
    return 134 - iabs(swing[vine_phase & 15]) / 2;
}

#ifndef SG6
static void fast_text(int x, int y, const char *s,
                      unsigned char c)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++) {
            col = 0;
            while (col < 3) {
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (col == 0 ? 4
                                       : col == 1 ? 2 : 1)))
                        col++;
                    rect(x + start, y + r, col - start, 1, c);
                } else {
                    col++;
                }
            }
        }
        x += 4;
    }
}
#endif

static void draw_hud(void)
{
    char buf[40];
    char num[10];
    rect(0, 0, 128, 16, C_PANEL);
#ifdef SG6
    num_buf(buf, "PTS", (int)score, " V");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " T");
    num_to_str(num, treasures); scat(buf, num);
    scat(buf, "/7 ");
    num_to_str(num, time_left); scat(buf, num);
    mini_text(0, 0, buf, C_PTXT);
#else
    num_buf(buf, "PTS ", (int)score, " VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " TES ");
    num_to_str(num, treasures); scat(buf, num);
    scat(buf, "/7 TEMPO ");
    num_to_str(num, time_left); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    if (msg_timer > 0)
        fast_text(2, 10, msg, C_PTXT);
    else {
        num_buf(buf, "TELA ", screen_no + 1, "/32");
        fast_text(2, 10, buf, C_PTXT);
    }
#endif
}

static void draw_ground_band(int x0, int x1)
{
    int x;
    if (x1 <= x0) return;
    rect(x0, GROUND_Y, x1 - x0, 6, C_GROUND);
    rect(x0, GROUND_Y + 6, x1 - x0, 34, C_DIRT);
    for (x = x0 + 2; x < x1; x += 9)
        rect(x, GROUND_Y + 12 + (x % 13), 3, 2, C_GROUND);
}

static void draw_loot(void)
{
    if (!loot_here()) return;
    rect(96, GROUND_Y - 6, 12, 6, C_TRUNK);
    rect(98, GROUND_Y - 16, 8, 10, C_LOOTC);
    rect(100, GROUND_Y - 19, 4, 3, C_LOOTC);
    rect(100, GROUND_Y - 12, 4, 2, C_HAT);
}

static void draw_scene(void)
{
    int i, x;
    clear_screen();
    rect(0, 16, 128, GROUND_Y - 16, C_SKY);
    for (i = 0; i < 5; i++) {
        x = i * 28 - 4 + (screen_no % 3) * 3;
        rect(x, 18, 30, 12, C_CANOPY);
        rect(x + 6, 28, 18, 8, C_CANOPY);
        rect(x + 13, 34, 4, 34, C_TRUNK);
    }
    for (i = 0; i < 4; i++) {
        x = 6 + i * 32 + (screen_no % 2) * 7;
        rect(x, GROUND_Y - 12, 16, 12, C_CANOPY);
    }
    if (has_gap()) {
        draw_ground_band(0, gap_left());
        draw_ground_band(gap_right(), 128);
        if (cur_type() == 3) {
            rect(gap_left(), GROUND_Y + 2,
                 gap_right() - gap_left(), 38, C_WATER);
            for (i = 0; i < 5; i++)
                rect(gap_left() + 4 + i * 10,
                     GROUND_Y + 12 + (i % 3) * 8, 6, 2,
                     C_LOOTC);
        } else {
            rect(gap_left(), GROUND_Y,
                 gap_right() - gap_left(), 40, C_PANEL);
        }
    } else {
        draw_ground_band(0, 128);
    }
    draw_loot();
    draw_hud();
    prev_hx = -40; prev_hy = -40;
    prev_haz_x = -40; prev_haz_anim = -1;
    prev_leg = -1; prev_duck = -1;
    prev_vine_x = -40; prev_vine_y = -40;
}

static void erase_box(int x, int y, int w, int h)
{
    rect(x, y, w, h, C_SKY);
    if (y + h > GROUND_Y) {
        if (has_gap()) {
            if (x < gap_left())
                draw_ground_band(x, gap_left() < x + w
                                 ? gap_left() : x + w);
            if (x + w > gap_right())
                draw_ground_band(gap_right() > x
                                 ? gap_right() : x, x + w);
            if (cur_type() == 3) {
                int rx0 = x > gap_left() ? x : gap_left();
                int rx1 = x + w < gap_right() ? x + w
                    : gap_right();
                if (rx1 > rx0)
                    rect(rx0, GROUND_Y + 2, rx1 - rx0, 38,
                         C_WATER);
            }
        } else {
            draw_ground_band(x, x + w);
        }
    }
}

static void draw_hero(void)
{
    int x = hero_x, feet = hero_y;
    int leg = (anim >> 2) & 1;
    if (x == prev_hx && feet == prev_hy && leg == prev_leg
        && ducking == prev_duck)
        return;
    if (prev_hx > -30)
        erase_box(prev_hx - 3, prev_hy - 27, 18, 28);
    rect(x, feet - 24, 11, 3, C_HAT);
    rect(x + 2, feet - 27, 7, 3, C_HAT);
    rect(x + 3, feet - 21, 5, 5, C_HERO);
    if (ducking && on_ground) {
        rect(x + 1, feet - 15, 9, 8, C_HERO);
        rect(x + 1, feet - 7, 4, 7, C_HAT);
        rect(x + 7, feet - 7, 4, 7, C_HAT);
    } else {
        rect(x + 2, feet - 16, 7, 9, C_HERO);
        if (!on_ground) {
            rect(x + 1, feet - 7, 4, 6, C_HAT);
            rect(x + 7, feet - 9, 4, 6, C_HAT);
        } else if (leg) {
            rect(x, feet - 7, 4, 7, C_HAT);
            rect(x + 7, feet - 7, 4, 7, C_HAT);
        } else {
            rect(x + 3, feet - 7, 4, 7, C_HAT);
            rect(x + 5, feet - 7, 3, 7, C_HAT);
        }
        if (facing > 0)
            rect(x + 9, feet - 15, 4, 3, C_HERO);
        else
            rect(x - 3, feet - 15, 4, 3, C_HERO);
    }
    prev_hx = x; prev_hy = feet;
    prev_leg = leg; prev_duck = ducking;
}

static void draw_hazard(void)
{
    int t = cur_type();
    int x = hazard_x;
    if (t != 3 && t != 4 && x == prev_haz_x
        && ((anim >> 2) & 3) == prev_haz_anim)
        return;
    prev_haz_anim = (anim >> 2) & 3;
    if (t == 4) {
        int bx = vine_bottom_x();
        int by = vine_bottom_y();
        int i;
        if (prev_vine_x > -30)
            erase_box(prev_vine_x - 34, 30, 72, 106);
        for (i = 0; i < 12; i++) {
            int vx = 64 + (bx - 64) * i / 12;
            int vy = 32 + (by - 32) * i / 12;
            rect(vx, vy, 3, 8, C_CANOPY);
        }
        rect(bx - 2, by, 7, 4, C_TRUNK);
        prev_vine_x = bx; prev_vine_y = by;
    } else if (t == 3) {
        int open = croc_open();
        if (open == prev_haz_anim && prev_haz_x == x)
            return;
        prev_haz_anim = open;
        int i;
        erase_box(40, GROUND_Y - 14, 52, 15);
        for (i = 0; i < 2; i++) {
            int cx = 50 + i * 24;
            rect(cx, GROUND_Y - 4, 16, 5, C_CANOPY);
            rect(cx + 12, GROUND_Y - 7, 4, 4, C_CANOPY);
            if (open) {
                rect(cx + 2, GROUND_Y - 10, 12, 3, C_HAZ);
                rect(cx + 4, GROUND_Y - 7, 2, 3, C_LOOTC);
                rect(cx + 9, GROUND_Y - 7, 2, 3, C_LOOTC);
            }
        }
    } else {
        if (prev_haz_x > -30)
            erase_box(prev_haz_x - 3, GROUND_Y - 20, 30, 21);
        if (t == 0) {
            rect(x + 2, GROUND_Y - 14, 12, 14, C_HAZ);
            rect(x, GROUND_Y - 10, 16, 8, C_HAZ);
            rect(x + 4 + ((anim >> 2) & 3) * 2,
                 GROUND_Y - 11, 3, 3, C_SKY);
        } else if (t == 1) {
            rect(x, GROUND_Y - 5, 20, 5, C_HAZ);
            rect(x + 16, GROUND_Y - 11, 5, 7, C_HAZ);
            rect(x + 21, GROUND_Y - 9, 3, 2, C_LOOTC);
            rect(x + 3, GROUND_Y - 8, 4, 3, C_HAZ);
            rect(x + 10, GROUND_Y - 8, 4, 3, C_HAZ);
        } else if (t == 2) {
            int f = (anim >> 2) & 1;
            rect(x, GROUND_Y - 4, 24, 4, C_TRUNK);
            rect(x + 3, GROUND_Y - 12 - f * 3, 5, 9 + f * 3,
                 C_HAZ);
            rect(x + 10, GROUND_Y - 16 + f * 3, 5,
                 13 - f * 3, C_HAZ);
            rect(x + 17, GROUND_Y - 11 - f * 2, 5,
                 8 + f * 2, C_HAZ);
            rect(x + 10, GROUND_Y - 9, 5, 5, C_LOOTC);
        } else {
            int leg = (anim >> 2) & 1;
            rect(x + 2, GROUND_Y - 8, 14, 6, C_HAZ);
            rect(x + 15, GROUND_Y - 14, 4, 8, C_HAZ);
            rect(x + 17, GROUND_Y - 17, 4, 4, C_HAZ);
            rect(x - 2, GROUND_Y - 10, 5, 4, C_HAZ);
            rect(x + 3 + leg * 3, GROUND_Y - 2, 3, 2, C_HAZ);
            rect(x + 10 - leg * 3, GROUND_Y - 2, 3, 2, C_HAZ);
        }
    }
    prev_haz_x = x;
    draw_loot();
}

static void draw_title_scene(void)
{
    int i;
    rect(0, 108, 128, 44, C_SKY);
    for (i = 0; i < 4; i++) {
        rect(i * 34 - 4, 108, 32, 12, C_CANOPY);
        rect(i * 34 + 10, 118, 4, 26, C_TRUNK);
    }
    rect(0, 148, 128, 4, C_GROUND);
    hero_x = 34; hero_y = 148; facing = 1;
    on_ground = 1; ducking = 0; anim = 0;
    prev_hx = -40;
    draw_hero();
    rect(88, 142, 12, 6, C_TRUNK);
    rect(90, 132, 8, 10, C_LOOTC);
    rect(92, 129, 4, 3, C_LOOTC);
    rect(58, 143, 20, 5, C_HAZ);
    rect(74, 137, 5, 7, C_HAZ);
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("TREASURE");
    txt3(30, 7, "QUEST - SELVA DO ZX81", "QUEST");
    txt3(44, 11, "7 TESOUROS NA SELVA", "7 TESOUROS");
    num_buf(buf, "NIVEL ", start_skill, " - D MUDA");
    txt2(58, 15, buf);
    txt3(72, 19, "M COMECA NO TECLADO", "M TECLADO");
    txt3(82, 23, "FOGO COMECA NO JOYSTICK", "FOGO JOYSTICK");
#ifndef SG6
    txt2(94, 30, "H AJUDA");
#endif
    draw_title_scene();
#ifdef SG6
    rect(0, 158, 128, 34, C_BG);
    mini_centered(40, "PREPARADO POR");
    mini_centered(44, "MARCELO C SILVA");
#elif defined(MONO)
    rect(0, 152, 128, 40, C_BG);
    draw_text_xy(38, 162, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 172, "MARCELO COELHO SILVA", 0, 1);
#else
    rect(0, 152, 128, 40, C_BG);
    txt2(162, 40, "PREPARADO POR");
    txt3(172, 44, "MARCELO COELHO SILVA", "MARCELO C SILVA");
#endif
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt3(40, 8, "5 8 CORREM 7 OU M PULA", "5 8 CORRE 7 PULA");
    txt3(56, 12, "6 ABAIXA ENTER PAUSA", "6 ABAIXA");
    txt3(72, 16, "PULA PEDRA COBRA FOGO", "PULA OS PERIGOS");
    txt3(88, 20, "RIO: CABECA DO CROCODILO", "RIO CROCODILO");
    txt3(104, 24, "BOCA ABERTA MATA", "BOCA ABERTA MATA");
    txt3(120, 28, "CIPO: PULA E AGARRA", "CIPO AGARRA");
    txt3(136, 32, "SOLTA COM PULO", "SOLTA COM PULO");
    txt3(156, 38, "7 TESOUROS VENCEM", "7 TESOUROS");
}

static void place_hazard(int from_left)
{
    int t = cur_type();
    if (t == 0) hazard_x = from_left ? 104 : 16;
    else if (t == 1) hazard_x = 62;
    else if (t == 2) hazard_x = 54;
    else if (t == 5) hazard_x = from_left ? 92 : 24;
    else hazard_x = -20;
    hazard_dir = -1;
    vine_phase = 0;
}
static void enter_screen(int from_left)
{
    hero_x = from_left ? 8 : 108;
    hero_y = GROUND_Y;
    hero_vy = 0;
    on_ground = 1;
    on_vine = 0;
    place_hazard(from_left);
    draw_scene();
    draw_hazard();
    draw_hero();
}
static void start_game(void)
{
    score = 0;
    mirror_score();
    skill = start_skill;
    lives = 3;
    treasures = 0;
    collected = 0;
    deaths = 0;
    jumps = 0;
    screen_no = 0;
    time_left = 240 - skill * 40;
    time_acc = 0;
    facing = 1;
    ducking = 0;
    paused = 0;
    won = 0;
    invuln = 0;
    anim = 0;
    fire_prev_u = 1;
    set_msg("ACHE OS 7 TESOUROS", "7 TESOUROS");
    game_state = 2;
    enter_screen(1);
}
static void end_game(int venceu, const char *why,
                     const char *curto)
{
    char buf[40];
    char num[10];
    won = venceu;
    game_state = 3;
    clear_screen();
    draw_line(0, venceu ? "VENCEU" : "FIM DE JOGO", C_TXT);
    txt3(44, 10, why, curto);
    num_buf(buf, "PTS ", (int)score, " TES ");
    num_to_str(num, treasures); scat(buf, num);
    scat(buf, "/7");
    txt2(64, 16, buf);
    num_buf(buf, "TELAS ", screen_no + 1, " MORTES ");
    num_to_str(num, deaths); scat(buf, num);
    txt2(80, 21, buf);
    txt3(104, 27, "M OU FOGO JOGA DE NOVO", "M JOGA DE NOVO");
    txt3(120, 32, "X VOLTA AO TITULO", "X TITULO");
    if (venceu)
        sfx_fanfare();
    else
        sfx_doom();
}
static void to_title(void)
{
    game_state = 0;
    paused = 0;
    draw_title();
}
static void die(const char *why, const char *curto)
{
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        end_game(0, why, curto);
        return;
    }
    set_msg(why, curto);
    invuln = 60;
    enter_screen(1);
    draw_hud();
}

static int hero_over_gap(void)
{
    int cx = hero_x + 5;
    if (!has_gap()) return 0;
    return cx > gap_left() && cx < gap_right();
}
static int on_croc(void)
{
    int cx = hero_x + 5;
    if (cur_type() != 3) return 0;
    if (cx >= 48 && cx <= 68) return 1;
    if (cx >= 72 && cx <= 92) return 1;
    return 0;
}

static void update_game(int input, int fire_held)
{
    int jump_pressed, want_jump;
    int t = cur_type();
    anim++;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) draw_hud();
    }
    if (invuln > 0) invuln--;
    time_acc++;
    if (time_acc >= 30) {
        time_acc = 0;
        time_left--;
        draw_hud();
        if (time_left <= 0) {
            die("TEMPO ESGOTADO", "SEM TEMPO");
            if (game_state == 2)
                time_left = 60;
            return;
        }
    }
    jump_pressed = 0;
    if ((input & MOVE_UP) || fire_held)
        jump_pressed = 1;
    want_jump = 0;
    if (jump_pressed && !fire_prev_u)
        want_jump = 1;
    fire_prev_u = jump_pressed;

    ducking = 0;
    if ((input & MOVE_DOWN) && on_ground && !on_vine)
        ducking = 1;

    if (on_vine) {
        if ((frame_no % 3) == 0)
            vine_phase = (vine_phase + 1) & 15;
        hero_x = vine_bottom_x() - 5;
        hero_y = vine_bottom_y() + 22;
        facing = swing[vine_phase & 15] >= 0 ? 1 : -1;
        if (want_jump) {
            on_vine = 0;
            hero_vy = -8;
            on_ground = 0;
            jumps++;
            blip(128);
            hero_x += swing[vine_phase & 15] > 0 ? 4 : -4;
        }
    } else {
        if (!ducking) {
            if (input & MOVE_LEFT) {
                hero_x -= 2;
                facing = -1;
            }
            if (input & MOVE_RIGHT) {
                hero_x += 2;
                facing = 1;
            }
        }
        if (want_jump && on_ground) {
            hero_vy = -9;
            on_ground = 0;
            jumps++;
            blip(160);
        }
        if (!on_ground) {
            hero_y += hero_vy;
            hero_vy++;
            if (hero_vy > 10) hero_vy = 10;
            if (t == 4
                && iabs(hero_x + 5 - vine_bottom_x()) < 10
                && iabs(hero_y - 24 - vine_bottom_y()) < 24
                && hero_vy > -7) {
                on_vine = 1;
                hero_vy = 0;
                add_score(25);
                set_msg("AGARROU O CIPO", "NO CIPO");
                draw_hud();
                blip(96);
            }
            if (!on_vine && hero_y >= GROUND_Y) {
                if (hero_over_gap() && !on_croc()) {
                    die(cur_type() == 3
                        ? "CAIU NO RIO" : "CAIU NO ABISMO",
                        cur_type() == 3 ? "NO RIO" : "ABISMO");
                    return;
                }
                if (on_croc() && croc_open()) {
                    die("BOCA DO CROCODILO", "CROCODILO");
                    return;
                }
                hero_y = GROUND_Y;
                hero_vy = 0;
                on_ground = 1;
            }
        } else {
            if (hero_over_gap() && !on_croc()) {
                on_ground = 0;
                hero_vy = 2;
            }
            if (on_croc() && croc_open() && invuln == 0) {
                die("BOCA DO CROCODILO", "CROCODILO");
                return;
            }
        }
    }

    if (hero_x > 116) {
        screen_no = (screen_no + 1) % N_SCREENS;
        add_score(10);
        enter_screen(1);
        return;
    }
    if (hero_x < 2) {
        if (screen_no == 0) {
            hero_x = 2;
        } else {
            screen_no--;
            enter_screen(0);
            return;
        }
    }

    if (t == 0) {
        if ((frame_no % (3 - skill)) == 0)
            hazard_x -= 1 + skill;
        if (hazard_x < -18)
            hazard_x = 118;
    } else if (t == 1) {
        if ((frame_no % 4) == 0) {
            hazard_x += hazard_dir;
            if (hazard_x < 52 || hazard_x > 82)
                hazard_dir = -hazard_dir;
        }
    } else if (t == 5) {
        if ((frame_no % 5) == 0) {
            if (hero_x > hazard_x + 6 && hazard_x < 104)
                hazard_x++;
            else if (hazard_x > 30)
                hazard_x--;
        }
    } else if (t == 4) {
        if (!on_vine && (frame_no % 3) == 0)
            vine_phase = (vine_phase + 1) & 15;
    }

    if (invuln == 0 && hero_y > GROUND_Y - 16) {
        int hit = 0;
        int hx0 = hazard_x, hx1 = hazard_x + 16;
        if (t == 1) hx1 = hazard_x + 24;
        if (t == 2) hx1 = hazard_x + 24;
        if (t == 0 || t == 1 || t == 2 || t == 5) {
            if (hero_x + 9 > hx0 && hero_x < hx1)
                hit = 1;
        }
        if (hit) {
            die(t == 0 ? "PEDRA ROLANTE"
                : t == 1 ? "MORDIDA DA COBRA"
                : t == 2 ? "QUEIMOU NO FOGO"
                : "FERROADA DO ESCORPIAO",
                t == 0 ? "PEDRA" : t == 1 ? "COBRA"
                : t == 2 ? "FOGO" : "ESCORPIAO");
            return;
        }
    }

    if (loot_here() && hero_x + 10 > 96 && hero_x < 110
        && hero_y > GROUND_Y - 30) {
        collected |= (1 << (screen_no / 4));
        treasures++;
        add_score(500);
        sfx_enc();
        if (treasures >= 7) {
            add_score(time_left * 2 + lives * 100);
            end_game(1, "7 TESOUROS ACHADOS", "7 TESOUROS");
            return;
        }
        set_msg("TESOURO ACHADO", "TESOURO");
        draw_scene();
        draw_hazard();
        draw_hero();
        return;
    }

    draw_hazard();
    draw_hero();
}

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
    skill = 0;
    start_skill = 0;
    lives = 3; treasures = 0; screen_no = 0;
    time_left = 240;
    hero_x = 8; hero_y = GROUND_Y; hero_vy = 0;
    on_ground = 1; on_vine = 0; facing = 1;
    ducking = 0; hazard_x = 104; hazard_dir = -1;
    vine_phase = 0;
    won = 0; paused = 0; frame_no = 0;
    deaths = 0; jumps = 0; collected = 0;
    sfx_timer = 0; msg_timer = 0; hud_timer = 0;
    invuln = 0; anim = 0; fire_prev_u = 0; time_acc = 0;
    prev_hx = -40; prev_hy = -40; prev_haz_x = -40;
    prev_leg = -1; prev_duck = -1; prev_haz_anim = -1;
    prev_vine_x = -40; prev_vine_y = -40;
    rng_state = 0xACE1U;
    scopy(msg, "");
    scopy(msg_short, "");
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
        if (!paused)
            frame_no++;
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
                if (start_skill > 2)
                    start_skill = 0;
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
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused)
                    txt2(60, 14, "PAUSA");
                else {
                    draw_scene();
                    draw_hazard();
                    draw_hero();
                }
            } else if (!paused) {
                update_game(input, fire_held);
            }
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
