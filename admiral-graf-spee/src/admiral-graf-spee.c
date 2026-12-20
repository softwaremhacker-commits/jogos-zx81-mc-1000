/*
 * ADMIRAL GRAF SPEE MC-1000 - conversao
 * -------------------------------------
 * TROCA DECLARADA: o jogo pedido era Green
 * Beret, mas nao se confirmou edicao ZX81 dele
 * nas descricoes publicas: Green Beret (Imagine,
 * 1986, do arcade da Konami) lista ZX Spectrum
 * 48K, Amstrad CPC, Atari 8-bit, BBC Micro,
 * Commodore 64/Plus4, MSX, NES e Thomson, sem
 * ZX81. No lugar entrou ADMIRAL GRAF SPEE,
 * classico com edicao ZX81 confirmada (Temptation
 * Software; depois portado ao ZX Spectrum):
 * comandar o Graf Spee no Atlantico Sul, mapa
 * com contatos piscando, vista do horizonte,
 * canhoes e torpedos, reabastecimento no
 * Altmark. Nao havia pasta admiral-graf-spee
 * entre os 212 jogos ja convertidos (sequencias
 * 01-53) nem entre os outros da sequencia 54
 * (3d-tic-tac-toe, bears-in-the-wood, zombies),
 * conferido em jogos-zx81-mc1000-github/repo/ e
 * na pasta da sequencia 54 antes de codar - a
 * pasta admiral-graf-spee foi reservada de
 * imediato (a reserva inicial green-beret foi
 * removida ao confirmar a troca).
 * Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM foi baixada e nenhum codigo ou
 * desenho original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 54 do conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz direta pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental, quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1). Tres
 * versoes: CG6 colorida 128x192/4 cores
 * ($80=$98), fiel RG6/HGR mono 256x192 ($80=$9E)
 * e blocos SG6 64x48 ($80=$60, letras de bloco;
 * A/S global, sem mistura texto+blocos; EMU1000
 * nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80
 * miscompila).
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
#define C_PANEL   4
#define C_SKY     4
#define C_GND     0
#define C_MTN     2
#define C_SUN     1
#define C_CLOUD   1
#define C_TREE    0
#define C_TRAIL   1
#define C_WAG     3
#define C_CANVAS  1
#define C_OX      1
#define C_DEER    3
#define C_SEL     3
#define C_PLAYER  2
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_PANEL   1
#define C_SKY     1
#define C_GND     1
#define C_MTN     0
#define C_SUN     0
#define C_CLOUD   0
#define C_TREE    0
#define C_TRAIL   0
#define C_WAG     0
#define C_CANVAS  0
#define C_OX      0
#define C_DEER    0
#define C_SEL     0
#define C_PLAYER  0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_PANEL   2
#define C_SKY     2
#define C_GND     0
#define C_MTN     3
#define C_SUN     1
#define C_CLOUD   1
#define C_TREE    0
#define C_TRAIL   1
#define C_WAG     3
#define C_CANVAS  1
#define C_OX      1
#define C_DEER    3
#define C_SEL     3
#define C_PLAYER  2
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,2,1,2,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/>";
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
extern int bomb_held_g;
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
    bomb_held_g = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe */
        if (y1 & 0x04) {                      /* Q = baixo joy1 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq */
        if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir */
        if (input_fire_joy) {
            input |= MOVE_FIRE;   /* fogo: busca/canhoes */
        }
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = busca/canhoes */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = fogo */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFB) & 0x01)           /* B = torpedo */
            bomb_held_g = 1;
        if (scan_line(0xBF) & 0x02)           /* N = torpedo */
            bomb_held_g = 1;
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

static void sfx(int kind)
{
    if (kind == 0) {
        beep(192, 10, 2);
        beep(128, 10, 3);
    } else if (kind == 1) {
        beep(500, 10, 5);
    } else if (kind == 3) {
        beep(256, 10, 4);
        beep(192, 10, 4);
        beep(128, 10, 4);
        beep(96, 10, 10);
    } else {
        ay_noise(12, 8);
        beep(510, 9, 8);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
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
static void scat_num(char *buf, const char *pre, int v)
{
    char num[10];
    scat(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
}
static void tone_short(int period)
{
    ay_tone(0, period, 9);
    extern int sound_timer_g;
    sound_timer_g = 3;
}
int sound_timer_g;
int fire_prev_g;
int bomb_held_g;


/* ---------------- o programa ------------------------------------
 * ADMIRAL GRAF SPEE (ZX81, Temptation Software;
 * depois portado ao ZX Spectrum). Descricoes
 * publicas: em 1940, no comando do Graf Spee no
 * Atlantico Sul, afundar o maior numero de navios
 * aliados; seis canhoes de 11 polegadas e tubos
 * de torpedo; o navio de apoio Altmark reabastece
 * combustivel e municao. Duas telas: o mapa do
 * Atlantico Sul, com o Graf Spee e os contatos
 * aliados piscando e o painel de instrumentos
 * (velocidade, rumo, combustivel, distancia), e
 * a vista do horizonte ao aproximar, onde o navio
 * aparece e se atira com canhoes ou torpedos;
 * navio armado revida, causando dano. Quem
 * comeca escolhe teclado ou joystick. Valores
 * numericos e a meta de 8 afundamentos sao
 * adaptacoes declaradas desta conversao. */
#define NCONTACT 5
#define ARENA_Y0 30
#define ARENA_Y1 168

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int start_level, paused, frame_no, won;
int score, lives, level, fuel, shells, torps;
int damage, sunk, phase;      /* phase 0 mapa 1 tatico */
int px, py, heading, speed;
int bearing, distance, enemy_hp, enemy_type, enemy_dir;
int shots, hits, torps_fired, resupplies, deaths;
int contact_x[NCONTACT], contact_y[NCONTACT];
int contact_type[NCONTACT], contact_alive[NCONTACT];
static int prev_input, prev_bomb, blink_on;
static int splash_x, splash_t, torp_t, torp_bearing;
static int enemy_fire_t, turn_t, last_hud;
static char msg[36];
static unsigned int rng_state;
static const char *head_names[8] = {
    "N", "NE", "L", "SE", "S", "SO", "O", "NO"
};
static const int head_dx[8] = {0, 1, 1, 1, 0, -1, -1, -1};
static const int head_dy[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
static const char *type_names[4] = {
    "CARGUEIRO", "CRUZADOR", "COURACADO", "ALTMARK"
};

static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}
static void set_msg(const char *a) { scopy(msg, a); }
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 100);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)sunk;
}

/* ---------------- desenho -------------------------------------- */
static void draw_hud(void)
{
    char buf[44], curto[16];
#ifdef SG6
    memset((void *)0x8000, 0, 96);
#else
    rect(0, 0, 128, 28, C_PANEL);
#endif
    buf[0] = 0; curto[0] = 0;
    scat(buf, "PONTOS ");
    scat_num(buf, "", score);
    scat(buf, " DANO ");
    scat_num(buf, "", damage);
    scat_num(curto, "", score);
    scat(curto, " D");
    scat_num(curto, "", damage);
    txt3(2, 0, buf, curto);
    buf[0] = 0; curto[0] = 0;
    scat(buf, "COMB ");
    scat_num(buf, "", fuel);
    scat(buf, " BAL ");
    scat_num(buf, "", shells);
    scat(buf, " TORP ");
    scat_num(buf, "", torps);
    scat(buf, " AF ");
    scat_num(buf, "", sunk);
    scat(curto, "C");
    scat_num(curto, "", fuel);
    scat(curto, " B");
    scat_num(curto, "", shells);
    scat(curto, " T");
    scat_num(curto, "", torps);
    txt3(14, 4, buf, curto);
    last_hud = score + damage * 3 + fuel * 5 + shells * 7
        + torps * 11 + sunk * 13;
}
static void clear_bottom(void)
{
#ifdef SG6
    memset((void *)0x81C0, 0, 64);
    rect(0, 168, 128, 2, C_TXT);
#else
    rect(0, 172, 128, 20, C_PANEL);
    rect(0, 172, 128, 2, C_TXT);
#endif
}
static void draw_panel(void)
{
    char buf[44], curto[16];
    clear_bottom();
    if (paused) {
        txt3(178, 44, "PAUSA", "PAUSA");
        return;
    }
    if (msg[0]) {
        txt3(178, 44, msg, msg);
        return;
    }
    buf[0] = 0; curto[0] = 0;
    if (phase == 0) {
        scat(buf, "VEL ");
        scat_num(buf, "", speed);
        scat(buf, " RUMO ");
        scat(buf, head_names[heading]);
        scat(buf, " FOGO BUSCA");
        scat(curto, "VEL ");
        scat_num(curto, "", speed);
        scat(curto, " ");
        scat(curto, head_names[heading]);
    } else {
        scat(buf, type_names[enemy_type]);
        scat(buf, " DIST ");
        scat_num(buf, "", distance);
        scat(curto, "DIST ");
        scat_num(curto, "", distance);
    }
    txt3(178, 44, buf, curto);
    /* barra de dano */
    rect(8, 186, 112, 4, C_MTN);
    if (damage > 0)
        rect(8, 186, damage * 112 / 100, 4, C_SEL);
}
static void draw_map_base(void)
{
#ifdef SG6
    rect_el(0, 7, 64, 35, C_BG);
#else
    rect(0, 28, 128, 144, C_SKY);
#endif
    /* America do Sul a esquerda, Africa a direita */
    rect(0, 28, 20, 60, C_GND);
    rect(0, 88, 26, 40, C_GND);
    rect(0, 128, 16, 44, C_GND);
    rect(108, 28, 20, 52, C_GND);
    rect(102, 80, 26, 44, C_GND);
    rect(112, 124, 16, 48, C_GND);
    rect(20, 28, 2, 60, C_MTN);
    rect(26, 88, 2, 40, C_MTN);
    rect(16, 128, 2, 44, C_MTN);
    rect(106, 28, 2, 52, C_MTN);
    rect(100, 80, 2, 44, C_MTN);
    rect(110, 124, 2, 48, C_MTN);
}
static void draw_contact(int i, int erase)
{
    int x, y, t;
    x = contact_x[i];
    y = contact_y[i];
    t = contact_type[i];
    if (erase) {
        rect(x - 3, y - 3, 7, 7, C_SKY);
        return;
    }
    if (t == 3) {
        rect(x - 3, y - 1, 7, 3, C_CANVAS);
        rect(x - 1, y - 3, 3, 7, C_CANVAS);
    } else {
        rect(x - 2, y - 2, 5, 5, C_TXT);
        if (t > 0)
            rect(x - 1, y - 1, 3, 3, C_SEL);
    }
}
static void draw_player_map(int erase, int x, int y)
{
    if (erase) {
        rect(x - 4, y - 4, 9, 9, C_SKY);
        return;
    }
    rect(x - 4, y - 1, 9, 3, C_SEL);
    rect(x - 1, y - 4, 3, 9, C_SEL);
    rect(x - 1, y - 1, 3, 3, C_TXT);
}
static void draw_big_ship(int cx, int cy, int w)
{
    int h = w / 3;
    if (h < 5) h = 5;
    /* casco com proa e popa afuniladas */
    rect(cx - w / 2, cy, w, h / 3 + 2, C_SEL);
    rect(cx - w / 2 + 3, cy + h / 3 + 2, w - 6, 2, C_SEL);
    rect(cx - w / 2 + 2, cy - 2, w - 4, 2, C_TXT);
    /* torres de canhao na proa e na popa */
    rect(cx - w / 3, cy - 5, w / 7 + 2, 3, C_SEL);
    rect(cx + w / 6, cy - 5, w / 7 + 2, 3, C_SEL);
    rect(cx - w / 3 - 4, cy - 4, 4, 1, C_TXT);
    rect(cx + w / 6 + w / 7 + 2, cy - 4, 4, 1, C_TXT);
    /* ponte, chamine e mastro */
    rect(cx - w / 10, cy - h / 2 - 2, w / 6 + 2, h / 2, C_SEL);
    rect(cx + w / 12, cy - h / 2 - 5, w / 12 + 2,
         h / 2 + 3, C_SEL);
    rect(cx - 1, cy - h - 4, 2, h + 2, C_TXT);
    rect(cx + w / 12 - 2, cy - h / 2 - 9, 6, 3, C_CANVAS);
    rect(cx + w / 12 + 3, cy - h / 2 - 12, 7, 3, C_CANVAS);
}
static int ship_w(void)
{
    int w = 90000 / distance;
    return clampi(w, 14, 52);
}
static void draw_tactical_base(void)
{
#ifdef SG6
    rect_el(0, 7, 64, 35, C_BG);
#else
    rect(0, 28, 128, 72, C_PANEL);
    rect(0, 100, 128, 72, C_SKY);
#endif
    rect(104, 34, 12, 12, C_SUN);
    rect(8, 42, 18, 4, C_CLOUD);
    rect(14, 38, 10, 4, C_CLOUD);
    rect(0, 99, 128, 2, C_TXT);
    rect(0, 150, 128, 2, C_MTN);
    rect(0, 164, 128, 2, C_MTN);
    /* mira no centro */
    rect(62, 84, 5, 2, C_SEL);
    rect(63, 80, 2, 10, C_SEL);
}
static void draw_enemy(int erase, int cx, int w)
{
    if (erase) {
        rect(cx - w / 2 - 4, 62, w + 9, 40, C_PANEL);
        rect(0, 99, 128, 2, C_TXT);
        rect(62, 84, 5, 2, C_SEL);
        rect(63, 80, 2, 10, C_SEL);
        return;
    }
    draw_big_ship(cx, 96, w);
}
static void draw_splash(int erase)
{
    if (splash_x <= 0)
        return;
    if (erase) {
        rect(splash_x - 4, 88, 9, 16, C_SKY);
        rect(0, 99, 128, 2, C_TXT);
        return;
    }
    rect(splash_x - 1, 88, 3, 12, C_TXT);
    rect(splash_x - 4, 94, 9, 3, C_TXT);
}
static void draw_all(void)
{
    int i;
    draw_hud();
    if (phase == 0) {
        draw_map_base();
        for (i = 0; i < NCONTACT; i++)
            if (contact_alive[i])
                draw_contact(i, 0);
        draw_player_map(0, px, py);
    } else {
        draw_tactical_base();
        draw_enemy(0, 64 + bearing, ship_w());
        draw_splash(0);
    }
    draw_panel();
}
static void draw_title(void)
{
    char buf[44];
    clear_screen();
#ifdef SG6
    memset((void *)0x8000, 0, 96);
    mini_centered(0, "ADMIRAL");
    mini_centered(4, "GRAF SPEE");
#else
    rect(0, 0, 128, 28, C_PANEL);
    draw_text_xy(28, 2, "ADMIRAL", C_TXT, 2);
    draw_text_xy(28, 14, "GRAF SPEE", C_TXT, 2);
#endif
    draw_map_base();
    draw_big_ship(64, 108, 72);
    draw_player_map(0, px, py);
    clear_bottom();
    buf[0] = 0;
    scat(buf, "NIVEL ");
    scat_num(buf, "", start_level);
    scat(buf, " D MUDA M FOGO H");
    txt3(178, 44, buf, "D M FOGO H");
}
static const char *help_lines[6] = {
    "5 8 VIRA", "7 6 VELOCIDADE",
    "FOGO BUSCA", "FOGO CANHOES",
    "B TORPEDO", "AFUNDE 8 NAVIOS"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    txt2(6, 0, "AJUDA");
    for (i = 0; i < 6; i++)
        txt2(48 + i * 16, 8 + i * 5, help_lines[i]);
    txt2(168, 41, "M FOGO VOLTA");
}
static void draw_over(void)
{
    char buf[44];
    clear_screen();
#ifdef SG6
    memset((void *)0x8000, 0, 96);
    mini_centered(0, won ? "VITORIA" : "FIM");
    mini_centered(4, "GRAF SPEE");
#else
    rect(0, 0, 128, 28, C_PANEL);
    draw_text_xy(28, 2, won ? "VITORIA" : "FIM",
                 C_TXT, 2);
    draw_text_xy(28, 14, "GRAF SPEE", C_TXT, 2);
#endif
    draw_map_base();
    draw_big_ship(64, 108, 72);
    clear_bottom();
    buf[0] = 0;
    scat(buf, "PONTOS ");
    scat_num(buf, "", score);
    scat(buf, " M NOVO X");
    txt3(178, 44, buf, buf);
}

/* ---------------- regras ---------------------------------------- */
static void spawn_contact(int i, int type)
{
    contact_type[i] = type;
    contact_alive[i] = 1;
    contact_x[i] = 34 + rnd(60);
    contact_y[i] = 40 + rnd(70);
    if (type == 3) {
        contact_x[i] = 44;
        contact_y[i] = 138;
    }
}
static void setup_campaign(void)
{
    int i;
    px = 64;
    py = 152;
    heading = 0;
    speed = 0;
    phase = 0;
    bearing = 0;
    distance = 6000;
    enemy_hp = 0;
    enemy_type = 0;
    enemy_dir = 1;
    splash_x = 0;
    splash_t = 0;
    torp_t = 0;
    blink_on = 1;
    for (i = 0; i < NCONTACT; i++)
        spawn_contact(i, i == 4 ? 3 : (i == 3 ? 1 : 0));
    contact_x[0] = 64;
    contact_y[0] = 96;
    contact_x[1] = 44;
    contact_y[1] = 64;
    contact_x[2] = 86;
    contact_y[2] = 72;
    contact_x[3] = 58;
    contact_y[3] = 44;
}
static void game_over(const char *why)
{
    mirror_score();
    game_state = 3;
    set_msg(why);
    draw_over();
    if (won)
        sfx_fanfare();
    else
        sfx_doom();
}
static int nearest_contact(void)
{
    int i, best, bestd, d, cx, cy;
    best = -1;
    bestd = 999;
    for (i = 0; i < NCONTACT; i++) {
        if (!contact_alive[i])
            continue;
        cx = contact_x[i];
        cy = contact_y[i];
        d = iabs(cx - px) + iabs(cy - py);
        if (d < bestd) {
            bestd = d;
            best = i;
        }
    }
    if (bestd > 14)
        return -1;
    return best;
}
static void engage(int i)
{
    int t, cx, cy, d;
    t = contact_type[i];
    cx = contact_x[i];
    cy = contact_y[i];
    if (t == 3) {
        fuel = 100;
        shells = 120;
        torps = 6;
        damage -= 20;
        if (damage < 0)
            damage = 0;
        resupplies++;
        set_msg("ALTMARK ABASTECEU");
        spawn_contact(i, 3);
        contact_x[i] = 34 + rnd(60);
        contact_y[i] = 120 + rnd(36);
        draw_all();
        sfx_ok();
        return;
    }
    d = iabs(cx - px) + iabs(cy - py);
    enemy_type = t;
    enemy_hp = t == 0 ? 30 : t == 1 ? 60 : 90;
    distance = clampi(4600 - d * 200, 2200, 4600);
    bearing = clampi((cx - px) * 3, -40, 40);
    enemy_dir = rnd(2) ? 1 : -1;
    enemy_fire_t = 70;
    splash_t = 0;
    torp_t = 0;
    phase = 1;
    set_msg(type_names[t]);
    draw_all();
    tone_short(180);
}
static void back_to_map(const char *why)
{
    phase = 0;
    splash_t = 0;
    torp_t = 0;
    set_msg(why);
    draw_all();
}
static void sink_enemy(void)
{
    int i, gain, t;
    t = enemy_type;
    gain = t == 0 ? 500 : t == 1 ? 1000 : 2000;
    score += gain;
    sunk++;
    level = 1 + sunk / 3;
    mirror_score();
    /* repovoa um contato do mesmo tipo ou mais forte */
    for (i = 0; i < NCONTACT; i++) {
        int ct;
        ct = contact_type[i];
        if (contact_alive[i] && ct == t) {
            int nt;
            nt = t;
            if (sunk >= 3 && nt < 2)
                nt++;
            spawn_contact(i, nt);
            break;
        }
    }
    if (sunk >= 8) {
        won = 1;
        game_over("CAMPANHA VENCIDA");
        return;
    }
    back_to_map("AFUNDOU");
    sfx_fanfare();
}
static void fire_guns(void)
{
    int dmg;
    if (shells < 6) {
        set_msg("SEM BALAS");
        draw_panel();
        sfx_bad();
        return;
    }
    shells -= 6;
    shots++;
    splash_x = 64 + rnd(9) - 4;
    splash_t = 18;
    if (iabs(bearing) <= ship_w() / 2 + 4) {
        dmg = 16 - distance / 700 + rnd(5);
        if (dmg < 6)
            dmg = 6;
        enemy_hp -= dmg;
        hits++;
        splash_x = 64 + bearing;
        tone_short(120);
        if (enemy_hp <= 0) {
            sink_enemy();
            return;
        }
    } else {
        tone_short(300);
    }
    draw_hud();
    draw_panel();
}
static void fire_torpedo(void)
{
    if (torps <= 0) {
        set_msg("SEM TORPEDOS");
        draw_panel();
        sfx_bad();
        return;
    }
    if (torp_t > 0)
        return;
    torps--;
    torps_fired++;
    torp_t = 40;
    torp_bearing = bearing;
    set_msg("TORPEDO NA AGUA");
    draw_hud();
    draw_panel();
    tone_short(240);
}
static void enemy_shoots(void)
{
    int dmg, armed;
    armed = 0;
    if (enemy_type > 0)
        armed = 1;
    if (start_level >= 3 && enemy_type == 0)
        armed = 1;
    if (!armed || distance > 7000)
        return;
    splash_x = 58 + rnd(13);
    splash_t = 18;
    dmg = enemy_type * 2 + (7000 - distance) / 1500 + rnd(3);
    if (start_level >= 2)
        dmg += 1;
    damage += dmg;
    set_msg("DANO A BORDO");
    tone_short(420);
    if (damage >= 100) {
        damage = 100;
        deaths++;
        won = 0;
        game_over("GRAF SPEE AFUNDOU");
    }
}
static void update_map(int input, int pressed)
{
    int i, ox, oy;
    ox = px;
    oy = py;
    if (turn_t > 0)
        turn_t--;
    if ((pressed & MOVE_LEFT)
        || ((input & MOVE_LEFT) && turn_t == 0)) {
        heading = (heading + 7) % 8;
        turn_t = 20;
        draw_panel();
    }
    if ((pressed & MOVE_RIGHT)
        || ((input & MOVE_RIGHT) && turn_t == 0)) {
        heading = (heading + 1) % 8;
        turn_t = 20;
        draw_panel();
    }
    if (pressed & MOVE_UP) {
        if (speed < 3)
            speed++;
        draw_panel();
    }
    if (pressed & MOVE_DOWN) {
        if (speed > 0)
            speed--;
        draw_panel();
    }
    if (speed > 0 && (frame_no % (10 - speed * 2)) == 0) {
        int dx, dy;
        dx = head_dx[heading];
        dy = head_dy[heading];
        px = clampi(px + dx, 30, 98);
        py = clampi(py + dy, 36, 164);
    }
    if (speed > 0 && (frame_no % 24) == 0) {
        fuel -= speed;
        if (fuel <= 0) {
            fuel = 0;
            deaths++;
            won = 0;
            game_over("SEM COMBUSTIVEL");
            return;
        }
    }
    /* contatos derivam e piscam */
    if ((frame_no % 90) == 0) {
        for (i = 0; i < NCONTACT; i++) {
            int ct;
            ct = contact_type[i];
            if (contact_alive[i] && ct != 3) {
                draw_contact(i, 1);
                contact_x[i] = clampi(contact_x[i]
                    + rnd(3) - 1, 30, 98);
                contact_y[i] = clampi(contact_y[i]
                    + rnd(3) - 1, 36, 164);
                draw_contact(i, 0);
            }
        }
    }
    if ((frame_no % 16) == 0) {
        blink_on = blink_on ? 0 : 1;
        for (i = 0; i < NCONTACT; i++)
            if (contact_alive[i])
                draw_contact(i, blink_on ? 0 : 1);
    }
    if (pressed & MOVE_FIRE) {
        i = nearest_contact();
        if (i >= 0) {
            engage(i);
            return;
        }
        set_msg("SEM CONTATO");
        draw_panel();
        tone_short(380);
    }
    if (px != ox || py != oy) {
        draw_player_map(1, ox, oy);
        for (i = 0; i < NCONTACT; i++)
            if (contact_alive[i] && blink_on)
                draw_contact(i, 0);
        draw_player_map(0, px, py);
    }
    if ((frame_no % 30) == 0)
        draw_panel();
}
static void update_tactical(int input, int pressed)
{
    int ob, ow, torp_edge;
    ob = bearing;
    ow = ship_w();
    torp_edge = 0;
    if (bomb_held_g && !prev_bomb)
        torp_edge = 1;
    if (control_joystick_mode && (input & MOVE_UP)
        && (pressed & MOVE_FIRE))
        torp_edge = 1;
    if (!control_joystick_mode && bomb_held_g
        && (pressed & MOVE_FIRE))
        torp_edge = 1;

    if (pressed & MOVE_UP) {
        if (speed < 3)
            speed++;
    }
    if (pressed & MOVE_DOWN) {
        if (speed > 0)
            speed--;
    }
    if ((frame_no & 1) == 0) {
        if (input & MOVE_RIGHT)
            bearing -= 2;
        if (input & MOVE_LEFT)
            bearing += 2;
    }
    if ((frame_no % 5) == 0)
        bearing += enemy_dir;
    distance -= (speed - 1) * 7;
    distance = clampi(distance, 800, 9200);
    if (speed > 0 && (frame_no % 48) == 0 && fuel > 0)
        fuel--;
    if (fuel <= 0) {
        fuel = 0;
        deaths++;
        won = 0;
        game_over("SEM COMBUSTIVEL");
        return;
    }
    if (iabs(bearing) > 72 || distance >= 9200) {
        back_to_map("NAVIO ESCAPOU");
        return;
    }
    if (torp_edge) {
        fire_torpedo();
        if (game_state != 2)
            return;
    } else if (pressed & MOVE_FIRE) {
        fire_guns();
        if (game_state != 2 || phase != 1)
            return;
    }
    if (torp_t > 0) {
        torp_t--;
        if (torp_t == 0) {
            splash_x = 64 + torp_bearing;
            splash_t = 18;
            if (iabs(torp_bearing) < 20) {
                enemy_hp -= 45;
                hits++;
                set_msg("TORPEDO ACERTOU");
                if (enemy_hp <= 0) {
                    sink_enemy();
                    return;
                }
            } else {
                set_msg("TORPEDO ERROU");
            }
            draw_panel();
        }
    }
    if (enemy_fire_t > 0)
        enemy_fire_t--;
    if (enemy_fire_t == 0) {
        enemy_fire_t = 85 - start_level * 10;
        enemy_shoots();
        if (game_state != 2)
            return;
        draw_hud();
        draw_panel();
    }
    /* desenho incremental */
    if (bearing != ob || ship_w() != ow) {
        draw_enemy(1, 64 + ob, ow);
        draw_enemy(0, 64 + bearing, ship_w());
    }
    if (splash_t > 0) {
        splash_t--;
        draw_splash(0);
        if (splash_t == 0)
            draw_splash(1);
    }
    if ((frame_no % 30) == 0) {
        draw_hud();
        draw_panel();
    }
}
static void update_game(int input, int pressed)
{
    int hud_now;
    if (phase == 0)
        update_map(input, pressed);
    else
        update_tactical(input, pressed);
    prev_bomb = bomb_held_g;
    hud_now = score + damage * 3 + fuel * 5 + shells * 7
        + torps * 11 + sunk * 13;
    if (game_state == 2 && hud_now != last_hud)
        draw_hud();
}
static void animate(void)
{
    int i;
    if ((frame_no & 15) == 0) {
        blink_on = blink_on ? 0 : 1;
        for (i = 0; i < NCONTACT; i++)
            if (contact_alive[i])
                draw_contact(i, blink_on ? 0 : 1);
        draw_player_map(0, px, py);
    }
}
static void reset_all(int state)
{
    game_state = state;
    score = 0;
    lives = 1;
    level = 1;
    fuel = 100;
    shells = 90;
    torps = 4;
    damage = 0;
    sunk = 0;
    shots = 0;
    hits = 0;
    torps_fired = 0;
    resupplies = 0;
    deaths = 0;
    won = 0;
    paused = 0;
    prev_input = 0;
    prev_bomb = 0;
    rng_state = (unsigned int)(0xACE1U + start_level * 7919
                               + frame_no * 131);
    set_msg("");
    setup_campaign();
    mirror_score();
    last_hud = -1;
    if (state == 0)
        draw_title();
    else
        draw_all();
}
static void setup_title(void) { reset_all(0); }
static void new_game(void) { reset_all(2); }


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
    int combo_prev = 0;
    start_level = 1;
    frame_no = 0;
    sound_timer_g = 0;
    bomb_held_g = 0;
    rng_state = 0xACE1U;
    set_msg("");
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
        int input, fire_held, fire_edge, combo, pressed;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (sound_timer_g > 0) {
            sound_timer_g--;
            if (sound_timer_g == 0)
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
                if (start_level > 3)
                    start_level = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            } else if (!paused) {
                animate();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            combo = 0;
            if (control_joystick_mode && fire_held
                && input_down_held)
                combo = 1;
            pressed = input & ~prev_input;
            prev_input = input;
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'A'
                       && !control_joystick_mode
                       && !paused) {
                won = 0;
                game_over("ABANDONOU");
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                draw_panel();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                draw_panel();
            } else if (!paused) {
                update_game(input, pressed);
            }
            combo_prev = combo;
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'
                               || ev_char == '['))) {
                new_game();
                fire_prev_g = 1;
                prev_input = MOVE_FIRE;
            } else if (!paused) {
                animate();
            }
        }
        frame_wait();
    }
    return 0;
}
