/*
 * SAMURAI WARRIOR ZX81 MC-1000 - conversao
 * -------------------------------------
 * TROCA DECLARADA: o jogo pedido era Combat School,
 * mas nao se confirmou edicao ZX81 dele nas
 * descricoes publicas: Combat School (Konami,
 * 1987) lista arcade e conversoes Ocean para ZX
 * Spectrum 48K/128K, Commodore 64, Amstrad CPC e
 * DOS, sem ZX81. No lugar entrou SAMURAI WARRIOR
 * (ZX81 e ZX Spectrum, M.C. Lothlorien, 1982/83),
 * descrito publicamente assim: um samurai do
 * periodo Kamakura (1185-1333) busca a meta de
 * pontos do menu de opcoes para o premio final,
 * vencendo outros samurais (150 pontos, bonus de
 * 800 por todos os cinco), cacando bandidos (12
 * por bandido), ajudando aldeias ou cometendo
 * seppuku (750), com atributos ST (status; zero
 * encerra), RE (reputacao/habilidade), PH
 * (condicao fisica) e HU (fome; -4 encerra), em
 * 7 niveis, com aldeias, bandidos e desafios
 * interrompendo as acoes.
 * Nao havia pasta samurai-warrior entre os 200
 * jogos ja convertidos (sequencias 01-50) nem
 * entre os outros pedidos da sequencia 51 (Daley
 * Thompson's Decathlon, Track & Field, Hyper
 * Sports), conferido em
 * jogos-zx81-mc1000-github/repo/ e na pasta da
 * sequencia 51 antes de codar - a pasta
 * samurai-warrior foi reservada de imediato (na
 * mesma sequencia ja havia airline e
 * olympiade-zx81, de outros pedidos).
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 51 do conjunto ZX 81 - MC 1000. Modo de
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
            input |= MOVE_FIRE;   /* fogo: phaser */
        }
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = phaser */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = phaser */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFB) & 0x01)           /* B = disruptor */
            bomb_held_g = 1;
        if (scan_line(0xBF) & 0x02)           /* N = disruptor */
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


/* ---------------- o programa ------------------------------------
 * SAMURAI WARRIOR: um samurai do periodo Kamakura
 * (1185-1333) busca a meta de pontos para virar
 * shogun. Menu de 6 opcoes: desafiar outro
 * samurai (150 pontos, bonus de 800 por vencer
 * todos os cinco), cacar bandidos (12 por bandido),
 * ajudar aldeia, descansar, seppuku (750 se der
 * certo) e relatorio de status. Atributos ST
 * (status/honra, zero encerra), RE (reputacao/
 * habilidade), PH (condicao fisica) e HU (fome/
 * mantimentos, -4 encerra). Recusar ajuda ou
 * desafio derruba o ST. Aldeias, bandidos e
 * desafios interrompem as acoes. 7 niveis. */
#define PH_MENU    0
#define PH_FIGHT   1
#define PH_EVENT   2
#define PH_CHOICE  3
#define PH_STATUS  4

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int phase, score, start_level, paused, frame_no, won;
int st, re, ph, hu, target, menu_sel;
int foe_idx, foe_hp, foe_alive[5], bandits;
int fight_kind;   /* 0 duelo 1 bandidos */
int village_flag, choice_kind, next_event;
int duel_pos, duel_dir, hits_fight, strikes;
int kills_bandits, kills_samurai, actions;
int cloud_x, wagon_bob;
static int prev_input;
static char msg[36];
static char msg2[36];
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
static void upd_score(void)
{
    mirror_score();
}
static int foe_skill(int i)
{
    return 3 + i * 2 + start_level;
}
static int alive_count(void)
{
    int i, n = 0;
    for (i = 0; i < 5; i++)
        if (foe_alive[i])
            n++;
    return n;
}

/* ---------------- desenho -------------------------------------- */
static void clear_top(void)
{
#ifdef SG6
    memset((void *)0x8000, 0, 96);
#else
    rect(0, 0, 128, 28, C_PANEL);
#endif
}
static void clear_panel(void)
{
#ifdef SG6
    memset((void *)0x8160, 0, 160);
    rect(0, 128, 128, 2, C_TXT);
#else
    rect(0, 134, 128, 58, C_PANEL);
    rect(0, 134, 128, 2, C_TXT);
#endif
}
static void draw_sun(void)
{
    rect(104, 36, 14, 14, C_WAG);
    rect(107, 33, 8, 20, C_WAG);
    rect(101, 39, 20, 8, C_WAG);
#ifdef MONO
    rect(107, 39, 8, 8, C_SKY);
#endif
}
static void draw_cloud(int x, int y)
{
    rect(x, y, 18, 4, C_CLOUD);
    rect(x + 4, y - 3, 10, 3, C_CLOUD);
}
static void erase_cloud(int x, int y)
{
    rect(x, y - 3, 18, 7, C_SKY);
}
static void draw_mountains(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        int bx = i * 34 - 4;
        rect(bx, 66, 34, 14, C_MTN);
        rect(bx + 6, 56, 22, 10, C_MTN);
        rect(bx + 12, 48, 10, 8, C_CLOUD);
    }
}
static void draw_pagoda(void)
{
    /* pagode de tres telhados a esquerda */
    rect(8, 96, 22, 14, C_WAG);
    rect(4, 92, 30, 5, C_TXT);
    rect(11, 82, 16, 11, C_WAG);
    rect(7, 78, 24, 5, C_TXT);
    rect(14, 69, 10, 10, C_WAG);
    rect(10, 65, 18, 5, C_TXT);
    rect(18, 58, 2, 8, C_TXT);
    rect(16, 88, 6, 8, C_CANVAS);
}
static void draw_ground(void)
{
    int i;
    rect(0, 80, 128, 44, C_GND);
    rect(0, 108, 128, 6, C_TRAIL);
    for (i = 0; i < 8; i++)
        rect(i * 17 + 4, 110, 8, 2, C_GND);
    /* cerejeira a direita */
    rect(114, 92, 3, 18, C_WAG);
    rect(106, 82, 18, 8, C_DEER);
    rect(110, 76, 11, 7, C_DEER);
}
static void draw_samurai(int x, unsigned char c, int face)
{
    int y = 88 + wagon_bob;
    /* cabeca com coque, kimono, faixa, pernas, katana */
    rect(x + 5, y, 6, 6, C_CANVAS);
    rect(x + 7, y - 3, 3, 3, C_TXT);
    rect(x + 3, y + 6, 10, 12, c);
    rect(x + 3, y + 12, 10, 2, C_TXT);
    rect(x + 4, y + 18, 3, 7, c);
    rect(x + 9, y + 18, 3, 7, c);
    if (face > 0) {
        rect(x + 13, y + 4, 10, 2, C_TXT);
        rect(x + 21, y + 2, 3, 2, C_TXT);
    } else {
        rect(x - 7, y + 4, 10, 2, C_TXT);
        rect(x - 8, y + 2, 3, 2, C_TXT);
    }
}
static void draw_figures(void)
{
    if (game_state == 2 && phase == PH_FIGHT
        && fight_kind == 1) {
        int i;
        draw_samurai(44, C_PLAYER, 1);
        for (i = 0; i < bandits && i < 4; i++)
            draw_samurai(74 + i * 9, C_WAG, -1);
    } else {
        draw_samurai(48, C_PLAYER, 1);
        draw_samurai(76, C_WAG, -1);
    }
}
static void erase_figures(void)
{
    rect(36, 82, 80, 32, C_GND);
    rect(0, 108, 128, 6, C_TRAIL);
}
static void draw_bar(void)
{
    /* barra do golpe: zona central vermelha */
    int zw = 24 - start_level * 2;
    if (zw < 10) zw = 10;
    rect(14, 125, 100, 5, C_PANEL);
    rect(14 + 50 - zw / 2, 125, zw, 5, C_SEL);
    rect(14 + duel_pos, 124, 2, 7, C_TXT);
}
static void draw_scene(void)
{
    rect(0, 28, 128, 52, C_SKY);
    draw_sun();
    draw_cloud(cloud_x, 40);
#ifndef SG6
    draw_cloud(cloud_x + 62 > 110 ? cloud_x - 58
               : cloud_x + 62, 52);
#endif
    draw_mountains();
    draw_ground();
    draw_pagoda();
    draw_figures();
    if (game_state == 2 && phase == PH_FIGHT) {
        draw_bar();
    } else {
        /* progresso ate a meta */
        rect(4, 126, 120, 4, C_PANEL);
        rect(4, 126, 2, 4, C_TXT);
        rect(122, 126, 2, 4, C_TXT);
        if (score > 0 && target > 0) {
            int px = 4 + (int)((long)score * 116 / target);
            if (px > 120) px = 120;
            rect(px, 125, 4, 6, C_SEL);
        }
    }
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    buf[0] = 0; curto[0] = 0;
    scat(buf, "PONTOS ");
    scat_num(buf, "", score);
    scat(buf, "/");
    scat_num(buf, "", target);
    scat(curto, "P");
    scat_num(curto, "", score);
    txt3(2, 0, buf, curto);
    buf[0] = 0; curto[0] = 0;
    scat(buf, "ST");
    scat_num(buf, "", st);
    scat(buf, " RE");
    scat_num(buf, "", re);
    scat(buf, " PH");
    scat_num(buf, "", ph);
    scat(buf, " HU");
    scat_num(buf, "", hu);
    scat(curto, "ST");
    scat_num(curto, "", st);
    scat(curto, " PH");
    scat_num(curto, "", ph);
    txt3(14, 4, buf, curto);
}
static void panel_line(int i, const char *s,
                       const char *curto)
{
    txt3(140 + i * 11, 33 + i * 4, s, curto);
}
static const char *menu_names[6] = {
    "DESAFIAR", "BANDIDOS", "ALDEIA",
    "DESCANSAR", "SEPPUKU", "STATUS"
};
static void draw_panel(void)
{
    char buf[40];
    int i;
    clear_panel();
    if (phase == PH_MENU) {
        for (i = 0; i < 6; i++) {
#ifdef SG6
            static const char *short_names[6] = {
                "DESAFIO", "BANDIDO", "ALDEIA",
                "DESCANSO", "SEPPUKU", "STATUS"
            };
            scopy(buf, i == menu_sel ? "> " : "  ");
            scat(buf, short_names[i]);
            mini_text(i < 3 ? 0 : 33, 33 + (i % 3) * 4,
                      buf, C_TXT);
#else
            scopy(buf, i == menu_sel ? "> " : "  ");
            scat(buf, menu_names[i]);
            if (i == 0) {
                scat(buf, " ");
                scat_num(buf, "", foe_idx + 1);
                scat(buf, foe_alive[foe_idx] ? "" : " X");
            }
            draw_small_centered(137 + i * 8, buf);
#endif
        }
        if (msg[0])
#ifdef SG6
        {
            memset((void *)0x81E0, 0, 32);
            mini_centered(45, msg);
        }
#else
            draw_small_centered(186, msg);
#endif
    } else if (phase == PH_FIGHT) {
        if (fight_kind == 0) {
            scopy(buf, "DUELO SAMURAI ");
            scat_num(buf, "", foe_idx + 1);
            panel_line(0, buf, "DUELO");
            buf[0] = 0;
            scat(buf, "FOLEGO ");
            scat_num(buf, "", foe_hp);
            scat(buf, " PH ");
            scat_num(buf, "", ph);
            panel_line(1, buf, buf);
        } else {
            scopy(buf, "BANDIDOS ");
            scat_num(buf, "", bandits);
            panel_line(0, buf, buf);
            buf[0] = 0;
            scat(buf, "ABATIDOS ");
            scat_num(buf, "", kills_bandits);
            scat(buf, " PH ");
            scat_num(buf, "", ph);
            panel_line(1, buf, buf);
        }
        panel_line(2, "GOLPE NA ZONA", "ZONA!");
        panel_line(3, "FOGO/M GOLPEIA", "FOGO GOLPE");
    } else if (phase == PH_CHOICE) {
        panel_line(0, msg, msg);
        if (msg2[0])
            panel_line(1, msg2, msg2);
        scopy(buf, menu_sel == 0 ? "> ACEITAR" : "  ACEITAR");
        panel_line(2, buf, buf);
        scopy(buf, menu_sel == 1 ? "> RECUSAR" : "  RECUSAR");
        panel_line(3, buf, buf);
    } else if (phase == PH_STATUS) {
        buf[0] = 0;
        scat(buf, "ST");
        scat_num(buf, "", st);
        scat(buf, " RE");
        scat_num(buf, "", re);
        scat(buf, " PH");
        scat_num(buf, "", ph);
        scat(buf, " HU");
        scat_num(buf, "", hu);
        panel_line(0, buf, buf);
        for (i = 0; i < 5; i++) {
            scopy(buf, "SAMURAI ");
            scat_num(buf, "", i + 1);
            scat(buf, foe_alive[i] ? " VIVO" : " MORTO");
            if (foe_alive[i]) {
                scat(buf, " RE");
                scat_num(buf, "", foe_skill(i));
            }
#ifdef SG6
            if (i < 3)
                mini_text(0, 37 + i * 4, buf, C_TXT);
            else
                mini_text(33, 37 + (i - 3) * 4, buf, C_TXT);
#else
            draw_small_centered(148 + i * 8, buf);
#endif
        }
    } else {  /* evento */
        panel_line(0, msg, msg);
        if (msg2[0])
            panel_line(1, msg2, msg2);
        panel_line(3, "M CONTINUA", "M CONTINUA");
    }
    if (paused)
#ifdef SG6
    {
        memset((void *)0x81E0, 0, 32);
        mini_centered(45, "PAUSA");
    }
#else
        panel_line(4, "PAUSA", "PAUSA");
#endif
}
static void draw_all(void)
{
    draw_hud();
    draw_scene();
    draw_panel();
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    rect(0, 0, 128, 28, C_PANEL);
#ifdef SG6
    mini_centered(0, "SAMURAI");
    mini_centered(4, "WARRIOR");
#else
    draw_text_xy(32, 2, "SAMURAI", C_TXT, 2);
    draw_text_xy(32, 14, "WARRIOR", C_TXT, 2);
#endif
    draw_scene();
    clear_panel();
    num_buf(buf, "NIVEL ", start_level, "  D MUDA");
    panel_line(0, buf, "D NIVEL");
    panel_line(1, "M FOGO H", "M FOGO H");
    num_buf(buf, "META ", 700 + (start_level - 1) * 150, "");
    panel_line(2, buf, buf);
    panel_line(3, "JAPAO 1185", "1185");
}
static const char *help_lines[6] = {
    "DESAFIE SAMURAIS", "CACE BANDIDOS",
    "AJUDE ALDEIAS", "ST RE PH HU",
    "META DE PONTOS", "SEPPUKU 750"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    for (i = 0; i < 6; i++)
        txt2(48 + i * 16, 8 + i * 5, help_lines[i]);
    txt2(168, 41, "M FOGO VOLTA");
}
static void draw_over(void)
{
    char buf[40];
    clear_screen();
    rect(0, 0, 128, 28, C_PANEL);
#ifdef SG6
    mini_centered(0, won ? "SHOGUN!" : "FIM");
    mini_centered(4, "SAMURAI");
#else
    draw_text_xy(36, 2, won ? "SHOGUN!" : "FIM DO",
                 C_TXT, 2);
    draw_text_xy(32, 14, won ? "SAMURAI" : "SAMURAI",
                 C_TXT, 2);
#endif
    draw_scene();
    clear_panel();
    num_buf(buf, "PONTOS ", score, "");
    panel_line(0, buf, buf);
    num_buf(buf, "META ", target, "");
    panel_line(1, buf, buf);
    if (msg[0])
        panel_line(2, msg, msg);
    panel_line(3, "M NOVO X TITULO", "M NOVO X");
}

/* ---------------- regras ---------------------------------------- */
static void set_msg(const char *a, const char *b)
{
    scopy(msg, a);
    scopy(msg2, b);
}
static void game_over(const char *why)
{
    upd_score();
    game_state = 3;
    scopy(msg, why);
    draw_over();
    if (won)
        sfx_fanfare();
    else
        sfx_doom();
}
static void check_end(void)
{
    if (game_state != 2)
        return;
    if (score >= target) {
        won = 1;
        game_over("META BATIDA!");
    } else if (st <= 0) {
        st = 0;
        game_over("SEM HONRA");
    } else if (ph <= 0) {
        ph = 0;
        game_over("MORREU");
    } else if (hu <= -4) {
        game_over("FOME");
    }
}
static void to_event(const char *a, const char *b)
{
    set_msg(a, b);
    phase = PH_EVENT;
    menu_sel = 0;
    draw_all();
    check_end();
}
static void start_fight(int kind)
{
    fight_kind = kind;
    duel_pos = 0;
    duel_dir = 1;
    hits_fight = 0;
    strikes = 0;
    phase = PH_FIGHT;
    draw_all();
}
static void end_fight_win(void)
{
    if (fight_kind == 0) {
        foe_alive[foe_idx] = 0;
        kills_samurai++;
        score += 150;
        re += 2;
        st += 2;
        if (alive_count() == 0) {
            score += 800;
            upd_score();
            to_event("TODOS VENCIDOS", "+800 BONUS");
        } else {
            upd_score();
            to_event("DUELO VENCIDO", "+150");
        }
        sfx_fanfare();
    } else {
        re += 1;
        if (village_flag) {
            village_flag = 0;
            hu += 4;
            st += 2;
            score += 30;
            upd_score();
            to_event("ALDEIA SALVA", "+30 COMIDA");
        } else {
            upd_score();
            to_event("BANDIDOS FORA", "RE +1");
        }
        sfx_ok();
    }
}
static void strike(void)
{
    int zw = 24 - start_level * 2;
    int lo, hi;
    if (zw < 10) zw = 10;
    lo = 50 - zw / 2;
    hi = 50 + zw / 2;
    strikes++;
    if (duel_pos >= lo && duel_pos <= hi) {
        hits_fight++;
        tone_short(110);
        wagon_bob = wagon_bob ? 0 : 1;
        erase_figures();
        draw_figures();
        if (fight_kind == 0) {
            foe_hp--;
            if (foe_hp <= 0) {
                end_fight_win();
                return;
            }
        } else {
            bandits--;
            kills_bandits++;
            score += 12;
            upd_score();
            erase_figures();
            draw_figures();
            if (bandits <= 0) {
                end_fight_win();
                return;
            }
        }
    } else {
        tone_short(300);
        if (fight_kind == 0)
            ph -= 2 + start_level / 3;
        else
            ph -= 2;
        if (ph <= 0) {
            draw_all();
            check_end();
            return;
        }
    }
    draw_hud();
    draw_panel();
}
static void action_cost(void)
{
    actions++;
    hu--;
    if (hu < 0)
        ph -= 2;
}
static void start_village(void)
{
    choice_kind = 1;
    phase = PH_CHOICE;
    menu_sel = 0;
    set_msg("ALDEIA PEDE", "AJUDA!");
    draw_all();
    sfx_enc();
}
static void start_challenge(void)
{
    int i;
    for (i = 0; i < 5; i++)
        if (foe_alive[i]) {
            foe_idx = i;
            break;
        }
    choice_kind = 2;
    phase = PH_CHOICE;
    menu_sel = 0;
    set_msg("SAMURAI DESAFIA", "ACEITA?");
    draw_all();
    sfx_enc();
}
/* interrupcoes: aldeia, emboscada ou desafio podem
 * surgir no lugar da acao escolhida (como no
 * original). next_event: -2 nunca (teste), -1
 * sorteio, 1/2/3 forcado. */
static int roll_interrupt(void)
{
    int kind = 0;
    if (next_event == -2)
        return 0;
    if (next_event >= 1) {
        kind = next_event;
        next_event = -1;
    } else if (rnd() % 5 == 0) {
        kind = 1 + (int)(rnd() % 3);
    }
    if (kind == 1) {
        start_village();
        return 1;
    }
    if (kind == 2) {
        village_flag = 0;
        bandits = 2 + (int)(rnd() % 3);
        set_msg("EMBOSCADA!", "");
        start_fight(1);
        sfx_enc();
        return 1;
    }
    if (kind == 3 && alive_count() > 0) {
        start_challenge();
        return 1;
    }
    return 0;
}
static void confirm_choice(void)
{
    if (choice_kind == 1) {
        if (menu_sel == 0) {
            village_flag = 1;
            bandits = 3;
            start_fight(1);
        } else {
            st -= 3;
            to_event("RECUSOU AJUDA", "ST -3");
            sfx_bad();
        }
    } else {
        if (menu_sel == 0) {
            foe_hp = 2 + foe_skill(foe_idx) / 3;
            village_flag = 0;
            start_fight(0);
        } else {
            st -= 2;
            to_event("RECUSOU DUELO", "ST -2");
            sfx_bad();
        }
    }
}
static void confirm_menu(void)
{
    if (menu_sel == 5) {
        phase = PH_STATUS;
        draw_all();
        return;
    }
    action_cost();
    if (menu_sel == 0) {
        if (roll_interrupt())
            return;
        if (!foe_alive[foe_idx]) {
            set_msg("JA MORTO", "OUTRO COM 5/8");
            phase = PH_MENU;
            draw_all();
            sfx_bad();
            check_end();
            return;
        }
        foe_hp = 2 + foe_skill(foe_idx) / 3;
        village_flag = 0;
        start_fight(0);
    } else if (menu_sel == 1) {
        if (roll_interrupt())
            return;
        village_flag = 0;
        bandits = 2 + (int)(rnd() % 4) + start_level / 2;
        start_fight(1);
    } else if (menu_sel == 2) {
        if (roll_interrupt())
            return;
        start_village();
    } else if (menu_sel == 3) {
        ph += 5;
        if (ph > 24) ph = 24;
        to_event("DESCANSOU", "PH +5");
        sfx_ok();
    } else if (menu_sel == 4) {
        /* seppuku: 750 pontos se der certo; a chance
         * cresce com o status. Falhar e morrer sem
         * os pontos, como no original. */
        if ((int)(rnd() % 10) < 3 + st / 2) {
            score += 750;
            upd_score();
            to_event("SEPPUKU HONROSO", "+750");
            sfx_fanfare();
        } else {
            ph = 0;
            draw_all();
            check_end();
        }
    }
    check_end();
}
static void confirm(void)
{
    if (phase == PH_MENU) {
        confirm_menu();
    } else if (phase == PH_CHOICE) {
        confirm_choice();
    } else if (phase == PH_EVENT || phase == PH_STATUS) {
        phase = PH_MENU;
        menu_sel = 0;
        set_msg("", "");
        draw_all();
        check_end();
    }
}
static int menu_count(void)
{
    if (phase == PH_MENU)
        return 6;
    if (phase == PH_CHOICE)
        return 2;
    return 1;
}
static void cycle_foe(int dir)
{
    int i;
    for (i = 0; i < 5; i++) {
        foe_idx += dir;
        if (foe_idx > 4) foe_idx = 0;
        if (foe_idx < 0) foe_idx = 4;
        if (foe_alive[foe_idx])
            break;
    }
    tone_short(180);
    draw_panel();
}
static void handle_pressed(int pressed)
{
    if (phase == PH_FIGHT) {
        if (pressed & MOVE_FIRE)
            strike();
        return;
    }
    if (pressed & MOVE_UP) {
        menu_sel--;
        if (menu_sel < 0)
            menu_sel = menu_count() - 1;
        tone_short(200);
        draw_panel();
    } else if (pressed & MOVE_DOWN) {
        menu_sel++;
        if (menu_sel >= menu_count())
            menu_sel = 0;
        tone_short(200);
        draw_panel();
    } else if (pressed & MOVE_LEFT) {
        if (phase == PH_MENU && menu_sel == 0)
            cycle_foe(-1);
    } else if (pressed & MOVE_RIGHT) {
        if (phase == PH_MENU && menu_sel == 0)
            cycle_foe(1);
    } else if (pressed & MOVE_FIRE) {
        confirm();
    }
}
static void animate(void)
{
#ifdef SG6
    if ((frame_no & 15) == 0) {
#else
    if ((frame_no & 3) == 0) {
#endif
        erase_cloud(cloud_x, 40);
        cloud_x++;
        if (cloud_x > 112)
            cloud_x = -18;
        draw_cloud(cloud_x, 40);
#ifndef SG6
        draw_sun();
#endif
    }
    if (game_state == 2 && phase == PH_FIGHT) {
        duel_pos += duel_dir;
        if (duel_pos >= 98) {
            duel_pos = 98;
            duel_dir = -1;
        }
        if (duel_pos <= 0) {
            duel_pos = 0;
            duel_dir = 1;
        }
        draw_bar();
    } else if (game_state == 2 || game_state == 0
               || game_state == 3) {
#ifdef SG6
        if ((frame_no & 23) == 0) {
#else
        if ((frame_no & 7) == 0) {
#endif
            erase_figures();
            wagon_bob = wagon_bob ? 0 : 1;
            draw_figures();
        }
    }
}
static void reset_all(int state)
{
    int i;
    game_state = state;
    phase = PH_MENU;
    score = 0;
    won = 0;
    paused = 0;
    target = 700 + (start_level - 1) * 150;
    st = 10;
    re = 5 + start_level;
    ph = 20;
    hu = 8;
    menu_sel = 0;
    foe_idx = 0;
    foe_hp = 0;
    for (i = 0; i < 5; i++)
        foe_alive[i] = 1;
    bandits = 0;
    fight_kind = 0;
    village_flag = 0;
    choice_kind = 0;
    next_event = -1;
    duel_pos = 0;
    duel_dir = 1;
    hits_fight = 0;
    strikes = 0;
    kills_bandits = 0;
    kills_samurai = 0;
    actions = 0;
    cloud_x = 8;
    wagon_bob = 0;
    prev_input = 0;
    rng_state = (unsigned int)(0xACE1U + start_level * 7919
                               + frame_no * 131);
    set_msg("", "");
    upd_score();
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
    start_level = 1;
    frame_no = 0;
    sound_timer_g = 0;
    bomb_held_g = 0;
    rng_state = 0xACE1U;
    set_msg("", "");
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
                if (start_level > 7)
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
                if (pressed)
                    handle_pressed(pressed);
                if (game_state == 2)
                    animate();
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
