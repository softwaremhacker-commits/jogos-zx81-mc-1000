/*
 * AVENGER ZX81 MC-1000 - conversao
 * ---------------------------------
 * TROCA DECLARADA: o jogo pedido era Lunar Jetman,
 * mas nao se confirmou edicao ZX81 dele nas
 * descricoes publicas: Lunar Jetman (Ultimate Play
 * The Game, 1983) saiu para ZX Spectrum 48K e depois
 * BBC Micro, sem ZX81 nas listas de plataformas. No
 * lugar entrou AVENGER, da Abacus Programs (ZX81
 * 16K, 1982; tambem Spectrum 16K): as resenhas da
 * epoca o descrevem como um Scramble sobre terreno
 * montanhoso, com bombas e lasers contra o solo,
 * misseis guiados que so caem com bombas, fabricas
 * e bases de misseis que caem com as duas armas,
 * reator atomico cuja explosao pode matar, inter-
 * ceptores que atacam de todas as direcoes e so
 * caem com laser, nave que aguenta cinco impactos
 * (missil conta dois), cinco niveis de dificuldade
 * (no mais alto, mais rapido, mais inimigos e laser
 * mais curto) e vitoria no planeta ao passar de
 * 5000 pontos. Nao havia pasta avenger entre os 180
 * jogos ja convertidos (sequencias 01-45) nem entre
 * os outros da sequencia 46 (Chuckie Egg, Atic Atac,
 * Bruce Lee), conferido em
 * jogos-zx81-mc1000-github/repo/.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 46 do conjunto ZX 81 - MC 1000. Modo de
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
            input |= MOVE_FIRE;   /* fogo: laser e bomba */
            bomb_held_g = 1;
        }
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = laser */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = laser */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFB) & 0x01)           /* B = bomba */
            bomb_held_g = 1;
        if (scan_line(0xBF) & 0x02)           /* N = bomba */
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
 * AVENGER: voo de ataque sobre planeta montanhoso.
 * Laser para a frente e bombas para baixo contra
 * fabricas, bases de misseis, reatores atomicos,
 * plataformas de interceptores e bases de suprimento
 * que passam pelo solo. Misseis guiados sobem das
 * bases e so caem com bomba; interceptores atacam
 * pelo ar e so caem com laser. Cinco escudos por
 * nave, cinco naves; passar de 5000 pontos num
 * planeta vence o planeta e sobe o nivel (1-5, mais
 * rapido e com laser mais curto no nivel 5). */
#if defined(SG6)
#define C_PLANE  1
#define C_GROUND 0
#define C_TGT    3
#define C_TGT2   1
#define C_BOLT   1
#define C_BOMB   3
#define C_MIS    3
#define C_INT    1
#define C_STAR   1
#elif defined(MONO)
#define C_PLANE  0
#define C_GROUND 0
#define C_TGT    0
#define C_TGT2   0
#define C_BOLT   0
#define C_BOMB   0
#define C_MIS    0
#define C_INT    0
#define C_STAR   0
#else
#define C_PLANE  1
#define C_GROUND 0
#define C_TGT    3
#define C_TGT2   1
#define C_BOLT   1
#define C_BOMB   3
#define C_MIS    3
#define C_INT    3
#define C_STAR   1
#endif

#define T_FACTORY 0
#define T_MISPAD  1
#define T_REACTOR 2
#define T_INTPAD  3
#define T_SUPPLY  4

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, planet_score, level, start_level, paused, frame_no;
int plane_x, plane_y, shields, planes, planet, won;
int hits, shots, bombs_dropped;
int targets_destroyed, missiles_destroyed, interceptors_destroyed;
int invuln, freeze_t, spawn_t, launch_t, laser_len;
int tgt_x[6], tgt_y[6], tgt_type[6], tgt_alive[6];
int foe_x[8], foe_y[8], foe_vy[8], foe_type[8], foe_alive[8];
int proj_x[6], proj_y[6], proj_vy[6], proj_type[6], proj_alive[6];
/* foe_type 0 missil guiado 1 interceptor;
 * proj_type 0 laser 1 bomba */
static int laser_cd, bomb_cd, tgt_tick, boom_x, boom_y, boom_t;
static const int ground_y[16] = {
    144,140,136,140,144,148,144,140,
    134,138,142,146,142,138,142,146
};
static char msg[28];
static unsigned int rng_state;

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

/* ---------------- desenho -------------------------------------- */
static void clear_top(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 0; i < 96; i++)
        v[i] = 0;
#else
    rect(0, 0, 128, 28, C_BG);
#endif
}
static void clear_bottom(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 416; i < 512; i++)
        v[i] = 0;
#else
    rect(0, 160, 128, 32, C_BG);
#endif
}
static int ground_at(int x)
{
    int seg;
    if (x < 0) x = 0;
    if (x > 127) x = 127;
    seg = x >> 3;
    return ground_y[seg];
}
static void draw_terrain(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        rect(i * 8, ground_y[i], 8, 156 - ground_y[i],
             C_GROUND);
        rect(i * 8, ground_y[i], 8, 2, C_TXT);
    }
}
static void draw_stars(void)
{
    static const unsigned char st[9][2] = {
        {10,36},{38,44},{70,34},{100,48},{118,36},
        {24,62},{112,70},{104,86},{52,92}
    };
    int i;
    for (i = 0; i < 9; i++)
        rect(st[i][0], st[i][1], 2, 2, C_STAR);
}
static void draw_plane_at(int x, int y)
{
    if (invuln > 0 && (frame_no & 4) && game_state == 2)
        return;                     /* piscando apos dano */
    rect(x, y + 3, 14, 4, C_PLANE);         /* fuselagem */
    rect(x + 10, y + 1, 4, 3, C_PLANE);     /* cabine */
    rect(x, y, 3, 4, C_TGT);                /* cauda */
    rect(x + 5, y + 7, 6, 2, C_TGT);        /* asa */
    rect(x + 14, y + 4, 2, 2, C_TGT);       /* nariz */
}
static void draw_target_at(int i)
{
    /* 3 retangulos por tipo: dx dy w h cor(0/1) */
    static const unsigned char art[5][3][5] = {
        {{0,6,12,8,0},{2,0,3,7,1},{7,2,3,5,1}},
        {{0,10,12,4,0},{5,0,3,10,1},{4,2,5,2,0}},
        {{1,4,10,10,0},{3,0,6,5,1},{5,7,2,4,1}},
        {{0,10,12,4,0},{2,5,8,3,1},{5,2,3,4,0}},
        {{0,6,12,8,1},{5,0,2,12,0},{2,4,8,2,0}}
    };
    const unsigned char *a = art[tgt_type[i]][0];
    int k, x = tgt_x[i], y = tgt_y[i];
    for (k = 0; k < 3; k++, a += 5)
        rect(x + a[0], y + a[1], a[2], a[3],
             a[4] ? C_TGT2 : C_TGT);
}
static void draw_entities(void)
{
    int i, x, y;
    for (i = 0; i < 6; i++)
        if (tgt_alive[i])
            draw_target_at(i);
    for (i = 0; i < 8; i++) {
        if (!foe_alive[i])
            continue;
        x = foe_x[i];
        y = foe_y[i];
        if (foe_type[i] == 0) {
            rect(x, y, 3, 7, C_MIS);
            rect(x - 1, y + 5, 5, 2, C_TGT2);
        } else {
            rect(x, y + 2, 10, 3, C_INT);
            rect(x + 3, y, 4, 3, C_TGT2);
        }
    }
    for (i = 0; i < 6; i++) {
        if (!proj_alive[i])
            continue;
        x = proj_x[i];
        y = proj_y[i];
        if (proj_type[i] == 0)
            rect(x, y, laser_len, 2, C_BOLT);
        else {
            rect(x, y, 4, 5, C_BOMB);
            rect(x + 1, y - 2, 2, 2, C_TGT2);
        }
    }
}
static void draw_arena(void)
{
    rect(0, 28, 128, 128, C_BG);
    draw_stars();
    draw_terrain();
    draw_entities();
    draw_plane_at(plane_x, plane_y);
    rect(0, 156, 128, 4, C_GROUND);
}
static void hud_pair(char *buf, char *curto,
                     const char *label, int v,
                     const char *sh)
{
    scat(buf, label);
    scat_num(buf, "", v);
    scat(curto, sh);
    scat_num(curto, "", v);
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    buf[0] = 0;
    curto[0] = 0;
    hud_pair(buf, curto, "PONTOS ", score, "P");
    hud_pair(buf, curto, " ESCUDOS ", shields, " E");
    txt3(2, 0, buf, curto);
    buf[0] = 0;
    curto[0] = 0;
    hud_pair(buf, curto, "NAVES ", planes, "N");
    hud_pair(buf, curto, " PLANETA ", planet, " PL");
    hud_pair(buf, curto, " NIVEL ", level, " NV");
    txt3(14, 4, buf, curto);
}
static void draw_msg(void)
{
    clear_bottom();
    if (msg[0])
        txt2(164, 40, msg);
    txt3(178, 44, "M LASER  B BOMBA  5000 VENCE",
         "M LASER B BOMBA");
}
static void draw_all(void)
{
    draw_hud();
    draw_arena();
    draw_msg();
}

/* ---------------- telas ----------------------------------------- */
static void num_line(int y, int ysg, const char *pre, int v)
{
    char buf[24];
    num_buf(buf, pre, v, "");
    txt2(y, ysg, buf);
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("AVENGER");
    txt3(16, 4, "ATAQUE AO PLANETA", "ATAQUE");
    draw_arena();
    clear_bottom();
    num_buf(buf, "NIVEL ", start_level, "  D MUDA");
    txt3(162, 40, buf, "D NIVEL");
    txt3(174, 44, "M FOGO JOGA  H AJUDA", "M FOGO H");
    txt3(186, 44, "5000 PONTOS VENCE O PLANETA", "");
}
static const char *help_lines[8] = {
    "VOE MONTANHAS", "5 8 7 6 MOVE",
    "M LASER B BOMBA", "BOMBA X MISSIL",
    "LASER X INTERC", "REATOR EXPLODE",
    "SUPRE ESCUDO", "5000 VENCE"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    for (i = 0; i < 8; i++)
        txt2(40 + i * 14, 6 + i * 4, help_lines[i]);
    txt2(168, 41, "M FOGO VOLTA");
}
static void draw_over(void)
{
    clear_screen();
    big_title(won ? "VENCEU!" : "FIM DE JOGO");
    draw_arena();
    clear_bottom();
    num_line(162, 40, "PONTOS ", score);
    {
        char buf[24];
        num_buf(buf, "ACERTOS ", hits, "");
        txt3(174, 44, buf, "M NOVO X");
    }
    txt3(186, 44, "M FOGO NOVO  X TITULO", "");
}

/* ---------------- regras ---------------------------------------- */
static void clear_entities(void)
{
    int i;
    for (i = 0; i < 6; i++) {
        tgt_alive[i] = 0;
        proj_alive[i] = 0;
    }
    for (i = 0; i < 8; i++)
        foe_alive[i] = 0;
    boom_t = 0;
}
static void place_target(int i, int x, int type)
{
    tgt_x[i] = x;
    tgt_type[i] = type;
    tgt_y[i] = ground_at(x + 6) - 14;
    tgt_alive[i] = 1;
}
static void setup_pass(void)
{
    clear_entities();
    place_target(0, 66, T_FACTORY);
    place_target(1, 92, T_MISPAD);
    place_target(2, 114, T_REACTOR);
    /* fabrica, base de misseis e reator a vista */
    plane_x = 16;
    plane_y = 62;
    laser_len = 14 - level * 2;
    if (laser_len < 5)
        laser_len = 5;
    spawn_t = 140;
    launch_t = 200;
    laser_cd = 0;
    bomb_cd = 0;
    tgt_tick = 0;
}
static void reset_all(int state, const char *m)
{
    game_state = state;
    level = start_level;
    score = 0;
    planet_score = 0;
    shields = 5;
    planes = 5;
    planet = 1;
    hits = shots = bombs_dropped = 0;
    targets_destroyed = missiles_destroyed = 0;
    interceptors_destroyed = paused = won = 0;
    invuln = freeze_t = 0;
    rng_state = (unsigned int)(0x5EEDU + level * 7919 + state);
    setup_pass();
    scopy(msg, m);
    mirror_score();
    if (state == 0)
        draw_title();
    else
        draw_all();
}
static void setup_title(void)
{
    reset_all(0, "");
}
static void new_game(void)
{
    reset_all(2, "DESTRUA AS BASES!");
}
static void game_over(int win)
{
    won = win;
    game_state = 3;
    mirror_score();
    draw_over();
    if (win)
        sfx_fanfare();
    else
        sfx_doom();
}
static void add_score(int pts)
{
    score += pts;
    planet_score += pts;
    mirror_score();
    draw_hud();
    if (planet_score >= 5000 && game_state == 2) {
        if (level >= 5) {
            scopy(msg, "PLANETA VENCIDO!");
            game_over(1);
            return;
        }
        planet++;
        level++;
        planet_score = 0;
        shields = 5;
        invuln = 0;
        setup_pass();
        freeze_t = 50;
        scopy(msg, "PLANETA VENCIDO!");
        sfx_fanfare();
        draw_all();
    }
}
static void damage(int dmg, const char *why)
{
    if (invuln > 0 || game_state != 2)
        return;
    shields -= dmg;
    invuln = 70;
    scopy(msg, why);
    draw_hud();
    draw_msg();
    if (shields <= 0) {
        planes--;
        if (planes <= 0) {
            shields = 0;
            game_over(0);
            return;
        }
        shields = 5;
        invuln = 0;
        setup_pass();
        freeze_t = 50;
        scopy(msg, "NAVE PERDIDA!");
        sfx_doom();
        draw_all();
    } else {
        sfx_bad();
    }
}
static void boom_at(int x, int y)
{
    boom_x = x;
    boom_y = y;
    boom_t = 10;
    rect(x - 6, y - 6, 16, 4, C_TGT);
    rect(x - 2, y - 10, 6, 14, C_TGT2);
    tone_short(300);
}
static void destroy_target(int i)
{
    static const unsigned char tpts[5] =
        {2, 3, 6, 4, 1};
    int type = tgt_type[i];
    int pts = tpts[type] * 50;
    tgt_alive[i] = 0;
    rect(tgt_x[i], tgt_y[i], 12, 14, C_BG);
    draw_terrain();
    boom_at(tgt_x[i] + 6, tgt_y[i] + 7);
    /* coordenadas relidas: add_score pode trocar o
     * planeta e redesenhar tudo */
    targets_destroyed++;
    hits++;
    if (type == T_SUPPLY) {
        if (shields < 5) {
            shields++;
            scopy(msg, "ESCUDO RESTAURADO!");
            draw_msg();
        }
    }
    if (type == T_REACTOR) {
        int dx = plane_x + 8 - (tgt_x[i] + 6);
        int dy = plane_y + 4 - (tgt_y[i] + 7);
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        add_score(pts);
        if (game_state == 2 && dx < 30 && dy < 26)
            damage(2, "EXPLOSAO ATOMICA!");
        return;
    }
    add_score(pts);
}
static void explode_bomb(int b)
{
    int i, dx, dy, bx = proj_x[b] + 2, by = proj_y[b] + 2;
    proj_alive[b] = 0;
    rect(proj_x[b], proj_y[b] - 2, 4, 7, C_BG);
    boom_at(bx, by);
    for (i = 0; i < 6; i++) {
        if (!tgt_alive[i])
            continue;
        dx = bx - tgt_x[i] - 6;
        dy = by - tgt_y[i] - 7;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dx < 15 && dy < 17)
            destroy_target(i);
        if (game_state != 2)
            return;
    }
    for (i = 0; i < 8; i++) {
        if (!foe_alive[i] || foe_type[i] != 0)
            continue;
        dx = bx - foe_x[i] - 1;
        dy = by - foe_y[i] - 3;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dx < 16 && dy < 18) {
            foe_alive[i] = 0;
            rect(foe_x[i] - 1, foe_y[i], 5, 7, C_BG);
            missiles_destroyed++;
            hits++;
            scopy(msg, "MISSIL DESTRUIDO!");
            draw_msg();
            add_score(150);
            if (game_state != 2)
                return;
        }
    }
}
static void spawn_target(void)
{
    int i, type;
    for (i = 0; i < 6; i++) {
        if (!tgt_alive[i]) {
            type = (int)(rnd() % 5);
            place_target(i, 122, type);
            draw_target_at(i);
            return;
        }
    }
}
static void add_foe(int type, int x, int y, int vy)
{
    int j;
    for (j = 0; j < 8; j++) {
        if (!foe_alive[j]) {
            foe_x[j] = x;
            foe_y[j] = y;
            foe_vy[j] = vy;
            foe_type[j] = type;
            foe_alive[j] = 1;
            return;
        }
    }
}
static void launch_enemies(void)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (!tgt_alive[i])
            continue;
        if (tgt_type[i] == T_MISPAD)
            add_foe(0, tgt_x[i] + 5, tgt_y[i] - 8, -2);
        else if (tgt_type[i] == T_INTPAD)
            add_foe(1, tgt_x[i] + 1, tgt_y[i] - 6, -1);
    }
    if ((rnd() & 1) == 0)
        add_foe(1, 120, 36 + (int)(rnd() % 70), 0);
}
static void add_proj(int type)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (!proj_alive[i]) {
            proj_type[i] = type;
            proj_alive[i] = 1;
            if (type == 0) {
                proj_x[i] = plane_x + 16;
                proj_y[i] = plane_y + 4;
                laser_cd = 9;
                shots++;
                tone_short(70);
            } else {
                proj_x[i] = plane_x + 8;
                proj_y[i] = plane_y + 10;
                proj_vy[i] = 1;
                bomb_cd = 16;
                bombs_dropped++;
                tone_short(180);
            }
            return;
        }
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
static void update_game(int input, int fire_edge)
{
    int ox, oy, i, j;
    (void)fire_edge;
    if (freeze_t > 0) {
        freeze_t--;
        if (freeze_t == 0) {
            scopy(msg, "DESTRUA AS BASES!");
            draw_msg();
        }
        return;
    }
    if (invuln > 0)
        invuln--;
    if (laser_cd > 0)
        laser_cd--;
    if (bomb_cd > 0)
        bomb_cd--;
    if (boom_t > 0) {
        boom_t--;
        if (boom_t == 0) {
            rect(boom_x - 6, boom_y - 10, 16, 14, C_BG);
            draw_terrain();
            draw_entities();
        }
    }
    /* nave */
    ox = plane_x;
    oy = plane_y;
    if (input & MOVE_LEFT) plane_x -= 2;
    if (input & MOVE_RIGHT) plane_x += 2;
    if (input & MOVE_UP) plane_y -= 2;
    if (input & MOVE_DOWN) plane_y += 2;
    if (plane_x < 2) plane_x = 2;
    if (plane_x > 84) plane_x = 84;
    if (plane_y < 32) plane_y = 32;
    if (plane_y > 116) plane_y = 116;
    if (ox != plane_x || oy != plane_y || invuln > 0) {
        rect(ox, oy, 16, 10, C_BG);
        if (oy + 10 > 118)
            draw_terrain();
        draw_plane_at(plane_x, plane_y);
    }
    if ((input & MOVE_FIRE) && laser_cd <= 0)
        add_proj(0);
    if (bomb_held_g && bomb_cd <= 0)
        add_proj(1);
    /* alvos do solo passam para a esquerda */
    tgt_tick++;
    if (tgt_tick >= 4 - (level > 3 ? 1 : 0)) {
        tgt_tick = 0;
        for (i = 0; i < 6; i++) {
            if (!tgt_alive[i])
                continue;
            rect(tgt_x[i], tgt_y[i], 12, 14, C_BG);
            tgt_x[i] -= 2;
            if (tgt_x[i] < -12) {
                tgt_alive[i] = 0;
                draw_terrain();
                continue;
            }
            tgt_y[i] = ground_at(tgt_x[i] + 6) - 14;
            draw_terrain();
            draw_target_at(i);
        }
    }
    spawn_t--;
    if (spawn_t <= 0) {
        spawn_t = 170 - level * 18;
        spawn_target();
    }
    launch_t--;
    if (launch_t <= 0) {
        launch_t = 230 - level * 24;
        launch_enemies();
    }
    /* projeteis: laser mata alvo/interceptor (nao
     * missil); bomba cai e explode no solo/missil */
    for (i = 0; i < 6; i++) {
        if (!proj_alive[i])
            continue;
        if (proj_type[i] == 0) {
            rect(proj_x[i], proj_y[i], laser_len, 2, C_BG);
            proj_x[i] += 6;
            if (proj_x[i] > 124) {
                proj_alive[i] = 0;
                continue;
            }
            for (j = 0; j < 8; j++) {
                if (foe_alive[j] && foe_type[j] == 1
                    && overlap(proj_x[i], proj_y[i],
                               laser_len, 2,
                               foe_x[j], foe_y[j], 10, 6)) {
                    foe_alive[j] = 0;
                    rect(foe_x[j], foe_y[j], 10, 6, C_BG);
                    proj_alive[i] = 0;
                    interceptors_destroyed++;
                    hits++;
                    boom_at(foe_x[j] + 5, foe_y[j] + 3);
                    scopy(msg, "INTERCEPTOR CAIU!");
                    draw_msg();
                    add_score(200);
                    break;
                }
            }
            if (!proj_alive[i] || game_state != 2)
                continue;
            for (j = 0; j < 6; j++) {
                if (tgt_alive[j]
                    && overlap(proj_x[i], proj_y[i],
                               laser_len, 2,
                               tgt_x[j], tgt_y[j] - 2, 12, 16)) {
                    proj_alive[i] = 0;
                    destroy_target(j);
                    break;
                }
            }
            if (proj_alive[i])
                rect(proj_x[i], proj_y[i], laser_len, 2,
                     C_BOLT);
        } else {
            rect(proj_x[i], proj_y[i] - 2, 4, 7, C_BG);
            proj_x[i] += 1;
            proj_y[i] += proj_vy[i];
            if (proj_vy[i] < 6)
                proj_vy[i]++;
            if (proj_y[i] + 5 >= ground_at(proj_x[i] + 2)
                || proj_x[i] > 124) {
                explode_bomb(i);
                if (game_state != 2)
                    return;
                continue;
            }
            for (j = 0; j < 8; j++) {
                if (foe_alive[j] && foe_type[j] == 0
                    && overlap(proj_x[i], proj_y[i], 4, 5,
                               foe_x[j] - 4, foe_y[j] - 4,
                               11, 15)) {
                    explode_bomb(i);
                    break;
                }
            }
            if (game_state != 2)
                return;
            if (proj_alive[i]) {
                rect(proj_x[i], proj_y[i], 4, 5, C_BOMB);
                rect(proj_x[i] + 1, proj_y[i] - 2, 2, 2,
                     C_TGT2);
            }
        }
        if (game_state != 2)
            return;
    }
    /* inimigos pelo ar: missil guiado e interceptor */
    for (i = 0; i < 8; i++) {
        int cap, dmg;
        if (!foe_alive[i])
            continue;
        cap = foe_type[i] == 0 ? 2 : 1;
        dmg = foe_type[i] == 0 ? 2 : 1;
        rect(foe_x[i] - 1, foe_y[i], 11, 7, C_BG);
        foe_x[i] -= 2;
        if (foe_type[i] == 1 && level > 3)
            foe_x[i] -= 1;
        if (foe_y[i] < plane_y && foe_vy[i] < cap)
            foe_vy[i]++;
        if (foe_y[i] > plane_y + 4 && foe_vy[i] > -cap)
            foe_vy[i]--;
        foe_y[i] += foe_vy[i];
        if (foe_x[i] < -12 || foe_y[i] < 28
            || foe_y[i] > 152) {
            foe_alive[i] = 0;
            continue;
        }
        if (overlap(plane_x, plane_y, 16, 10,
                    foe_x[i], foe_y[i],
                    foe_type[i] == 0 ? 3 : 10,
                    foe_type[i] == 0 ? 7 : 6)) {
            foe_alive[i] = 0;
            damage(dmg, foe_type[i] == 0
                   ? "MISSIL ATINGIU!"
                   : "INTERCEPTOR BATEU!");
            if (game_state != 2)
                return;
            continue;
        }
        if (foe_type[i] == 0) {
            rect(foe_x[i], foe_y[i], 3, 7, C_MIS);
            rect(foe_x[i] - 1, foe_y[i] + 5, 5, 2, C_TGT2);
        } else {
            rect(foe_x[i], foe_y[i] + 2, 10, 3, C_INT);
            rect(foe_x[i] + 3, foe_y[i], 4, 3, C_TGT2);
        }
    }
    /* bater em instalacao do solo tambem fere */
    for (i = 0; i < 6; i++) {
        if (tgt_alive[i]
            && overlap(plane_x, plane_y, 16, 10,
                       tgt_x[i], tgt_y[i], 12, 14)) {
            destroy_target(i);
            if (game_state != 2)
                return;
            damage(1, "BATEU NA BASE!");
            return;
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
    start_level = 1;
    level = 1;
    frame_no = 0;
    sound_timer_g = 0;
    bomb_held_g = 0;
    rng_state = 0xACE1U;
    setup_pass();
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
        int input, fire_held, fire_edge, combo;
        static int combo_prev;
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
                if (start_level > 5)
                    start_level = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev_g = 1;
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
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'A'
                       && !control_joystick_mode
                       && !paused) {
                game_over(0);
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "ATAQUE!");
                draw_msg();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "ATAQUE!");
                draw_msg();
            }
            combo_prev = combo;
            if (game_state == 2 && !paused)
                update_game(input, fire_edge);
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
            }
        }
        frame_wait();
    }
    return 0;
}
