/*
 * MAZE DEATH RACE ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: Dig Dug nao teve edicao ZX81 confirmada
 * nas descricoes publicas (listas de plataformas nao incluem
 * ZX81; anuncio da epoca era para ZX Spectrum). Substituto:
 * Maze Death Race (PSS, ZX81 16K, 1982), variante de
 * Rally-X descrita publicamente: dirigir por um labirinto
 * gigante (9x a tela) recolhendo bandeiras para completar
 * a fase, com carros perseguidores (numero definido pelo
 * jogador na versao ZX81), armadilhas nas estradas
 * (pedras, oleo e gelo), sem cortina de fumaca, escolha da
 * velocidade dos carros da IA e, no ZX81, escolha de o
 * carro ter momentum (inercia) ou nao. Recriacao original
 * do zero em C (z88dk +mc1000); nenhuma ROM baixada, nenhum
 * codigo/desenho/labirinto/som copiado.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 24 do conjunto ZX 81 - MC 1000. Modo de jogo
 * (gaming/TLOAD, IRQ propria 368 Hz, matriz AY reg7 a cada
 * varredura, desenho incremental; camera redesenha a
 * janela ao trocar de celula). CG6 colorida, RG6 fiel e
 * SG6 blocos (A/S global; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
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
#define C_WALL    2
#define C_PLAYER  1
#define C_CHASER 3
#define C_FLAG    0
#define C_ROCK    0
#define C_OIL   2
#define C_ICE  3
#define C_FLAG2    1
#define C_TRAP   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_CHASER 0
#define C_FLAG    0
#define C_ROCK    0
#define C_OIL   0
#define C_ICE  0
#define C_FLAG2    0
#define C_TRAP   0
#define BG_BYTE   0xFF
#else
#define C_BG      0
#define C_TXT     1
#define C_WALL    2
#define C_PLAYER  1
#define C_CHASER 3
#define C_FLAG    1
#define C_ROCK    1
#define C_OIL   2
#define C_ICE  3
#define C_FLAG2    1
#define C_TRAP   3
#define BG_BYTE   0x00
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
    ld      (hl), 0x00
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
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {                      /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (input_fire_key) input |= MOVE_FIRE;
    if (!control_joystick_mode) {       /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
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

/* ---------------- o jogo ----------------------------------------
 * Labirinto gigante 47x45 celulas (9x a janela de 16x15),
 * gerado em uma passagem, sempre conexo.
 * Recolher 10 bandeiras completa a fase. Perseguidores:
 * numero (1-4, tecla C), velocidade da IA (tecla V) e
 * momentum (tecla B) escolhidos no titulo, como no ZX81.
 * Pedra: batida custa vida e a pedra sai. Oleo: derrapagem
 * com giro e sem controle por instantes. Gelo: desliza sem
 * virar e mais rapido. Sem cortina de fumaca; fogo = freio
 * (adaptacao declarada). 3 vidas. */
#define COLS 16
#define ROWS 15
#define W 47
#define H 45
#define FIELD_Y 12
#define CELL_H 12
#define MAX_CAR 4
#define NFLAGS 10
#define ROWIDX(cy,cx) (((cy) << 5) + ((cy) << 4) - (cy) + (cx))

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 fase */
int level, lives, score, hi_score;
int px, py, dir, moving, invuln, skid_timer, trap_cool;
int flags_left, flags_got, crashes, traps_hit, completed;
int opt_cars, opt_speed, opt_momentum;
int paused, games, state_timer, frame_no;
int cam_cx, cam_cy;
int cx_car[MAX_CAR], cy_car[MAX_CAR], cdir[MAX_CAR], calive[MAX_CAR];
int flag_x[NFLAGS], flag_y[NFLAGS];
int rock_x[8], rock_y[8], oil_x[6], oil_y[6], ice_x[6], ice_y[6];
static unsigned char grid[(W * H + 1) / 2];  /* nibbles */
static unsigned char grid_get(int idx)
{
    unsigned char b = grid[idx >> 1];
    return (idx & 1) ? (unsigned char)(b >> 4)
                     : (unsigned char)(b & 15);
}
static void grid_set(int idx, unsigned char v)
{
    if (idx & 1) grid[idx >> 1] = (grid[idx >> 1] & 15) | (v << 4);
    else grid[idx >> 1] = (grid[idx >> 1] & 0xF0) | v;
}
static unsigned char grid_at(int cx, int cy)
{ return grid_get(ROWIDX(cy, cx)); }
static void grid_put(int cx, int cy, unsigned char v)
{ grid_set(ROWIDX(cy, cx), v); }
static int hud_dirty, sound_timer, last_cell;
static unsigned int rng_state;
static const signed char ddx[5] = {0, 0, 1, 0, -1};
static const signed char ddy[5] = {0, -1, 0, 1, 0};

static unsigned int rnd(void)
{
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 9;
    rng_state ^= rng_state << 8;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score) hi_score = score;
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
#endif
static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
#asm
    push bc
    push de
    push hl
    ld hl, 0x8000
    ld de, 0x8001
    ld bc, 31
    ld (hl), 0
    ldir
    pop hl
    pop de
    pop bc
#endasm
    scopy(buf, "P"); num_to_str(num, score); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "N"); num_to_str(num, level); scat(buf, num);
    mini_text(28, 0, buf, C_TXT);
    scopy(buf, "B"); num_to_str(num, flags_left); scat(buf, num);
    mini_text(40, 0, buf, C_TXT);
    scopy(buf, "V"); num_to_str(num, lives); scat(buf, num);
    mini_text(54, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS "); num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "NV"); num_to_str(num, level); scat(buf, num);
    draw_text_xy(52, 2, buf, C_TXT, 1);
    scopy(buf, "BAND "); num_to_str(num, flags_left); scat(buf, num);
    draw_text_xy(76, 2, buf, C_TXT, 1);
    scopy(buf, "VD"); num_to_str(num, lives); scat(buf, num);
    draw_text_xy(112, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}
/* coordenadas de tela a partir do mundo */
static int scr_x(int wx) { return wx - cam_cx * 8; }
static int scr_y(int wy) { return FIELD_Y + wy - cam_cy * CELL_H; }

static void draw_cell(int cx, int cy)
{
    unsigned char c;
    int sx, sy;
    if (cx < cam_cx || cx >= cam_cx + COLS
        || cy < cam_cy || cy >= cam_cy + ROWS) return;
    c = grid_at(cx, cy);
    if (c == 1) return;
#ifdef SG6
    sx = (cx - cam_cx) * 4; sy = 3 + (cy - cam_cy) * 3;
    if (c == 0) {               /* parede: 2 bytes cheios */
        unsigned char *v = (unsigned char *)0x8000
            + (1 + cy - cam_cy) * 32 + (cx - cam_cx) * 2;
        v[0] = (C_WALL << 6) | 0x3F;
        v[1] = (C_WALL << 6) | 0x3F;
        return;
    }
    rect_el(sx, sy, 4, 3, C_BG);
    if (c == 2) {               /* bandeira */
        rect_el(sx + 1, sy, 1, 3, C_TXT);
        rect_el(sx + 2, sy, 2, 1, C_CHASER);
    } else if (c == 3) {        /* pedra */
        rect_el(sx, sy + 1, 4, 2, C_WALL);
        rect_el(sx + 1, sy, 2, 1, C_WALL);
    } else if (c == 4) rect_el(sx, sy + 1, 4, 1, C_CHASER);
    else if (c == 5) rect_el(sx, sy, 4, 3, C_OIL);
#else
    sx = (cx - cam_cx) * 8; sy = FIELD_Y + (cy - cam_cy) * CELL_H;
    if (c == 0) {               /* parede direto na VRAM */
        unsigned char *v = (unsigned char *)0x8000
            + sy * 32 + (sx >> 2);
        unsigned char pat, bg;
        int r;
#ifdef MONO
        pat = 0; bg = 0xFF;
#else
        pat = C_WALL * 85; bg = C_BG * 85;
#endif
        for (r = 0; r < CELL_H; r++, v += 32) {
            v[0] = (r == 3 || r == 8) ? bg : pat;
            v[1] = v[0];
        }
        return;
    }
    rect(sx, sy, 8, CELL_H, C_BG);
    if (c == 2) {
        rect(sx + 3, sy + 1, 1, 10, C_TXT);
        rect(sx + 4, sy + 1, 4, 3, C_CHASER);
        rect(sx + 4, sy + 2, 2, 1, C_TXT);
    } else if (c == 3) {
        rect(sx + 1, sy + 4, 6, 6, C_WALL);
        rect(sx + 2, sy + 2, 4, 2, C_WALL);
        rect(sx + 2, sy + 5, 2, 1, C_TXT);
    } else if (c == 4) {
        rect(sx + 1, sy + 4, 6, 4, C_CHASER);
        rect(sx + 2, sy + 5, 2, 1, C_TXT);
    } else if (c == 5) {
        rect(sx, sy, 8, CELL_H, C_OIL);
        rect(sx + 1, sy + 3, 5, 1, C_TXT);
        rect(sx + 2, sy + 8, 5, 1, C_TXT);
    }
#endif
}
static void draw_car_at(int wx, int wy, int d, unsigned char c)
{
    int x = scr_x(wx), y = scr_y(wy);
#ifdef SG6
    rect_el((x >> 1) - 1, (y >> 2) - 1, 3, 2, c);
    sg_plot_el(x >> 1, (y >> 2) - 1, C_TXT);
#else
    if (d == 2 || d == 4) {     /* horizontal */
        rect(x - 4, y - 2, 9, 5, c);
        rect(x - 2, y - 1, 4, 3, C_BG);
        rect(x - 4, y - 3, 2, 1, C_BG); rect(x + 2, y - 3, 2, 1, C_BG);
        rect(x - 4, y + 3, 2, 1, C_BG); rect(x + 2, y + 3, 2, 1, C_BG);
    } else {
        rect(x - 2, y - 5, 5, 11, c);
        rect(x - 1, y - 2, 3, 4, C_BG);
        rect(x - 3, y - 5, 1, 2, C_BG); rect(x + 3, y - 5, 1, 2, C_BG);
        rect(x - 3, y + 3, 1, 2, C_BG); rect(x + 3, y + 3, 1, 2, C_BG);
    }
#endif
}
static void erase_area(int wx, int wy)
{
    int x = scr_x(wx), y = scr_y(wy), cx, cy;
    rect(x - 6, y - 7, 13, 15, C_BG);
    for (cy = cam_cy + (y - 7 - FIELD_Y) / CELL_H;
         cy <= cam_cy + (y + 7 - FIELD_Y) / CELL_H; cy++)
        for (cx = cam_cx + ((x - 6) >> 3);
             cx <= cam_cx + ((x + 6) >> 3); cx++)
            if (cx >= 0 && cx < W && cy >= 0 && cy < H)
                draw_cell(cx, cy);
}
static void draw_entities(void)
{
    int i;
    for (i = 0; i < opt_cars; i++)
        if (calive[i]) draw_car_at(cx_car[i], cy_car[i], cdir[i], C_CHASER);
    if (!(invuln > 0 && (frame_no & 4)))
        draw_car_at(px, py, dir, C_PLAYER);
}
static void draw_entities_near(int wx, int wy)
{
    int i;
    for (i = 0; i < opt_cars; i++)
        if (calive[i] && cx_car[i] - wx > -14 && cx_car[i] - wx < 14
            && cy_car[i] - wy > -16 && cy_car[i] - wy < 16)
            draw_car_at(cx_car[i], cy_car[i], cdir[i], C_CHASER);
    if (px - wx > -14 && px - wx < 14 && py - wy > -16 && py - wy < 16
        && !(invuln > 0 && (frame_no & 4)))
        draw_car_at(px, py, dir, C_PLAYER);
}
static void update_camera(void)
{
    int ncx = (px >> 3) - 8, ncy = (py / CELL_H) - 7;
    if (ncx < 0) ncx = 0;
    if (ncx > W - COLS) ncx = W - COLS;
    if (ncy < 0) ncy = 0;
    if (ncy > H - ROWS) ncy = H - ROWS;
    cam_cx = ncx; cam_cy = ncy;
}
static void draw_scene(void)
{
    int cx, cy;
    update_camera();
    clear_screen();
    for (cy = cam_cy; cy < cam_cy + ROWS; cy++)
        for (cx = cam_cx; cx < cam_cx + COLS; cx++)
            draw_cell(cx, cy);
    draw_hud();
    draw_entities();
}
static unsigned char cell_at_px(int wx, int wy)
{
    int cx = wx >> 3, cy = wy / CELL_H;
    if (wx < 0 || wy < 0 || cx >= W || cy >= H) return 0;
    return grid_at(cx, cy);
}
static int can_stand(int wx, int wy)
{
    if (cell_at_px(wx - 2, wy - 3) == 0) return 0;
    if (cell_at_px(wx + 2, wy - 3) == 0) return 0;
    if (cell_at_px(wx - 2, wy + 3) == 0) return 0;
    if (cell_at_px(wx + 2, wy + 3) == 0) return 0;
    return 1;
}
/* labirinto gerado em uma passagem (binary tree): cada
 * celula de corredor abre passagem para norte ou oeste;
 * alguns atalhos aleatorios quebram o vies. Rapido no Z80
 * e sempre conexo. */
static void gen_maze(void)
{
    int cx, cy, i;
    memset(grid, 0, sizeof(grid));
    for (cy = 1; cy < H - 1; cy += 2)
        for (cx = 1; cx < W - 1; cx += 2) {
            grid_put(cx, cy, 1);
            if (cx == 1 && cy == 1) continue;
            if (cy == 1) grid_put(cx - 1, cy, 1);
            else if (cx == 1) grid_put(cx, cy - 1, 1);
            else if (rnd() & 1) grid_put(cx, cy - 1, 1);
            else grid_put(cx - 1, cy, 1);
        }
    for (i = 0; i < 120; i++) {
        cx = 1 + (rnd() % (W - 2)); cy = 1 + (rnd() % (H - 2));
        if (grid_at(cx, cy) == 0
            && ((grid_at(cx - 1, cy) && grid_at(cx + 1, cy))
                || (grid_at(cx, cy - 1) && grid_at(cx, cy + 1))))
            grid_put(cx, cy, 1);
    }
}
static void place(int *xs, int *ys, int idx, int cx, int cy,
                  unsigned char code)
{
    grid_put(cx, cy, (unsigned char)(code));
    xs[idx] = cx * 8 + 4; ys[idx] = cy * CELL_H + 6;
}
static void place_random(int *xs, int *ys, int idx, unsigned char code,
                         int min_dist)
{
    int tries, cx, cy;
    for (tries = 0; tries < 300; tries++) {
        cx = 1 + (rnd() % (W - 2)); cy = 1 + (rnd() % (H - 2));
        if (grid_at(cx, cy) == 1 && cx + cy >= min_dist) {
            place(xs, ys, idx, cx, cy, code);
            return;
        }
    }
    xs[idx] = -100; ys[idx] = -100;
}
static void spawn_cars(void)
{
    static const int sx[4] = {13, 45, 1, 45};
    static const int sy[4] = {11, 1, 43, 43};
    int i;
    for (i = 0; i < MAX_CAR; i++) {
        cx_car[i] = sx[i] * 8 + 4; cy_car[i] = sy[i] * CELL_H + 6;
        cdir[i] = 4; calive[i] = i < opt_cars;
    }
}
static void load_level(void)
{
    int i;
    gen_maze();
    /* itens garantidos perto da largada (visiveis/testaveis) */
    place(flag_x, flag_y, 0, 9, 1, 2);
    place(rock_x, rock_y, 0, 11, 5, 3);
    place(oil_x, oil_y, 0, 3, 9, 4);
    place(ice_x, ice_y, 0, 13, 9, 5);
    for (i = 1; i < NFLAGS; i++) place_random(flag_x, flag_y, i, 2, 18);
    for (i = 1; i < 8; i++) place_random(rock_x, rock_y, i, 3, 12);
    for (i = 1; i < 6; i++) place_random(oil_x, oil_y, i, 4, 12);
    for (i = 1; i < 6; i++) place_random(ice_x, ice_y, i, 5, 12);
    flags_left = NFLAGS; flags_got = 0;
    px = 12; py = CELL_H + 6; dir = 2; moving = 0;
    invuln = 60; skid_timer = 0; trap_cool = 0; last_cell = -1;
    frame_no = 0; paused = 0; hud_dirty = 1;
    spawn_cars();
    draw_scene();
}
static void setup_game(void)
{
    level = 1; lives = 3; score = 0;
    crashes = 0; traps_hit = 0; completed = 0;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks + (unsigned int)games * 977U;
    game_state = 2;
    mirror_score();
    load_level();
    sfx_enc();
}
static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "MAZE DEATH RACE", C_TXT);
    draw_line(1, "ZX81 PSS 1982", C_TXT);
#ifdef SG6
    cam_cx = 0; cam_cy = 0;
    draw_car_at(36, 60, 2, C_PLAYER);
    draw_car_at(84, 60, 4, C_CHASER);
    scopy(buf, "C CARROS "); num_to_str(num, opt_cars); scat(buf, num);
    draw_small_centered(22, buf);
    scopy(buf, "V VELOC "); num_to_str(num, opt_speed); scat(buf, num);
    draw_small_centered(28, buf);
    draw_small_centered(34, opt_momentum ? "B MOMENTUM SIM"
                                         : "B MOMENTUM NAO");
    draw_small_centered(40, "H AJUDA M/FOGO");
#else
    cam_cx = 0; cam_cy = 0;
    draw_car_at(40, 72, 2, C_PLAYER);
    draw_car_at(88, 72, 4, C_CHASER);
    scopy(buf, "C CARROS: "); num_to_str(num, opt_cars); scat(buf, num);
    draw_small_centered(108, buf);
    scopy(buf, "V VELOCIDADE IA: "); num_to_str(num, opt_speed);
    scat(buf, num);
    draw_small_centered(120, buf);
    draw_small_centered(132, opt_momentum ? "B MOMENTUM: SIM"
                                          : "B MOMENTUM: NAO");
    scopy(buf, "RECORD "); num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(148, buf);
    draw_small_centered(164, "H AJUDA");
    draw_small_centered(180, "M/ESPACO/FOGO COMECA");
#endif
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "10 BANDEIRAS/FASE");
    draw_small_centered(18, "PEDRA MATA");
    draw_small_centered(24, "OLEO DERRAPA");
    draw_small_centered(30, "GELO DESLIZA");
    draw_small_centered(36, "FOGO FREIA");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(3, "RECOLHA 10 BANDEIRAS", C_TXT);
    draw_line(4, "Q A O P OU 5 6 7 8", C_TXT);
    draw_line(5, "M OU ESPACO FREIA", C_TXT);
    draw_line(7, "PEDRA: BATIDA MATA", C_TXT);
    draw_line(8, "OLEO: DERRAPA E GIRA", C_TXT);
    draw_line(9, "GELO: DESLIZA SEM VIRAR", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}
static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    scopy(buf, "PONTOS "); num_to_str(num, score); scat(buf, num);
    draw_line(2, buf, C_TXT);
    scopy(buf, "FASE "); num_to_str(num, level); scat(buf, num);
    scat(buf, " BAND "); num_to_str(num, flags_got); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "RECORD "); num_to_str(num, hi_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}
static void draw_level_msg(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(1, "FASE COMPLETA!", C_TXT);
    scopy(buf, "FASE "); num_to_str(num, level); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "VIDAS "); num_to_str(num, lives); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "PONTOS "); num_to_str(num, score); scat(buf, num);
    draw_line(5, buf, C_TXT);
}
static void crash(void)
{
    if (invuln > 0 || game_state != 2) return;
    crashes++; lives--; hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3; mirror_score(); draw_end(); return;
    }
    px = 12; py = CELL_H + 6; dir = 2; moving = 0;
    invuln = 90; skid_timer = 0;
    spawn_cars();
    draw_scene();
}
static void complete_level(void)
{
    score += 500 + 100 * level + lives * 50;
    completed++; level++;
    mirror_score();
    game_state = 4; state_timer = 60;
    draw_level_msg();
    sfx_fanfare();
}
static void step_cars(void)
{
    int i, period;
    period = opt_speed == 1 ? 4 : opt_speed == 2 ? 3 : 2;
    if (level >= 3 && period > 2) period--;
    for (i = 0; i < opt_cars; i++) {
        int nx, ny, ox, oy, d, best, bestd, dist;
        if (!calive[i]) continue;
        if (((frame_no + i * 2) % period) != 0) continue;
        /* decisao no centro da celula: rumo que aproxima */
        if ((cx_car[i] & 7) == 4 && (cy_car[i] % CELL_H) == 6) {
            best = cdir[i]; bestd = 30000;
            for (d = 1; d <= 4; d++) {
                int tx = cx_car[i] + ddx[d] * 8;
                int ty = cy_car[i] + ddy[d] * CELL_H;
                if (cell_at_px(tx, ty) == 0) continue;
                dist = tx - px; if (dist < 0) dist = -dist;
                dist += (ty - py >= 0 ? ty - py : py - ty);
                if ((rnd() & 15) == 0) dist += 40;  /* erro ocasional */
                if (dist < bestd) { bestd = dist; best = d; }
            }
            cdir[i] = best;
        }
        nx = cx_car[i] + ddx[cdir[i]];
        ny = cy_car[i] + ddy[cdir[i]];
        if (!can_stand(nx, ny)) {
            /* tenta virar para qualquer saida */
            for (d = 1; d <= 4; d++) {
                nx = cx_car[i] + ddx[d]; ny = cy_car[i] + ddy[d];
                if (can_stand(nx, ny)) { cdir[i] = d; break; }
            }
            if (d > 4) continue;
        }
        ox = cx_car[i]; oy = cy_car[i];
        cx_car[i] = nx; cy_car[i] = ny;
        if (ox - px > -70 && ox - px < 70
            && oy - py > -100 && oy - py < 100) {
            erase_area(ox, oy);
            draw_car_at(nx, ny, cdir[i], C_CHASER);
            draw_entities_near(nx, ny);
        }
    }
}
static void step_game(int input, int fire_held)
{
    int want = 0, steps, s, i, cx, cy, code, ocx, ocy;
    frame_no++;
    if (invuln > 0) {
        invuln--;
        if ((invuln & 3) == 0) { erase_area(px, py); draw_entities_near(px, py); }
    }
    if (trap_cool > 0) trap_cool--;
    if (sound_timer > 0 && --sound_timer == 0) ay_tone(1, 0, 0);
    if (input & MOVE_UP) want = 1;
    else if (input & MOVE_DOWN) want = 3;
    else if (input & MOVE_LEFT) want = 4;
    else if (input & MOVE_RIGHT) want = 2;
    code = cell_at_px(px, py);
    if (skid_timer > 0) {
        skid_timer--;
    } else if (code == 5 && moving) {
        /* gelo: nao vira */
    } else if (want != 0) {
        if (can_stand(px + ddx[want], py + ddy[want])
            || want == ((dir + 1) & 3) + 1) {
            dir = want; moving = 1;
        }
    } else if (!opt_momentum) {
        moving = 0;
    }
    if (fire_held) moving = 0;          /* freio, sem fumaca */
    steps = 1;
    if (code == 5 && moving && (frame_no & 1)) steps = 2;
    for (s = 0; s < steps && moving; s++) {
        int nx = px + ddx[dir], ny = py + ddy[dir];
        int ox = px, oy = py;
        if (!can_stand(nx, ny)) { moving = 0; break; }
        px = nx; py = ny;
        ocx = cam_cx; ocy = cam_cy;
        update_camera();
        if (cam_cx != ocx || cam_cy != ocy) {
            draw_scene();
        } else {
            erase_area(ox, oy);
            draw_entities_near(px, py);
        }
        /* pontos pelo caminho, celula nova */
        cx = px >> 3; cy = py / CELL_H;
        if (ROWIDX(cy, cx) != last_cell) {
            last_cell = ROWIDX(cy, cx);
            score += 1; hud_dirty = 1; mirror_score();
        }
    }
    step_cars();
    /* batida em perseguidor */
    for (i = 0; i < opt_cars; i++)
        if (calive[i] && px - cx_car[i] > -6 && px - cx_car[i] < 6
            && py - cy_car[i] > -7 && py - cy_car[i] < 7) {
            crash(); return;
        }
    /* celula do centro: bandeira e armadilhas */
    cx = px >> 3; cy = py / CELL_H;
    code = grid_at(cx, cy);
    if (code == 2) {
        grid_put(cx, cy, (unsigned char)(1));
        for (i = 0; i < NFLAGS; i++)
            if (flag_x[i] == cx * 8 + 4 && flag_y[i] == cy * CELL_H + 6)
                flag_x[i] = -100;
        flags_left--; flags_got++;
        score += 100; hud_dirty = 1; mirror_score();
        erase_area(px, py); draw_entities();
        sfx_ok();
        if (flags_left <= 0) { complete_level(); return; }
    } else if (code == 3 && trap_cool == 0) {
        grid_put(cx, cy, (unsigned char)(1));          /* pedra sai na batida */
        traps_hit++; trap_cool = 90;
        crash(); return;
    } else if (code == 4 && trap_cool == 0 && moving) {
        traps_hit++; trap_cool = 120; skid_timer = 45;
        dir = (dir & 3) + 1;            /* gira 90 graus */
        if (!can_stand(px + ddx[dir], py + ddy[dir]))
            dir = ((dir + 1) & 3) + 1;
        ay_tone(1, 300, 8); sound_timer = 6;
    } else if (code == 5 && trap_cool == 0 && moving) {
        traps_hit++; trap_cool = 120;
        ay_tone(1, 140, 8); sound_timer = 6;
    }
    if (hud_dirty) draw_hud();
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
    for (i = 0; i < 256; i++) page[i] = 0xFF;
    *MC_PLAY = 0x01; *MC_PLAYMX = 0x01; *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++) MC_RECORD[i] = 0;
    *MC_JOB = 0xC9; *MC_SCOREA = 0; *MC_SCOREB = 0;
    *MC_JOBM = 0xC9;
    page[0x39] = 0; page[0x42] = 0; page[0x4B] = 0; page[0x5E] = 0;
    *MC_DSNAM = 0x8000; *MC_DENAM = 0x8200;
}
int main(void)
{
    level = 1; lives = 3; score = 0; hi_score = 0;
    px = 12; py = CELL_H + 6; dir = 2; moving = 0;
    invuln = 0; skid_timer = 0; trap_cool = 0;
    flags_left = NFLAGS; flags_got = 0;
    crashes = 0; traps_hit = 0; completed = 0;
    opt_cars = 3; opt_speed = 2; opt_momentum = 1;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    cam_cx = 0; cam_cy = 0;
    hud_dirty = 0; sound_timer = 0; last_cell = -1;
    rng_state = 0xACE1U;
    game_state = 0; control_joystick_mode = 0;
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
    ticks = 0; next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input, fire_held;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        if (game_state == 0) {
            if (ev_char == 'H') { game_state = 1; draw_help(); }
            else if (ev_char == 'C') {
                opt_cars = opt_cars >= 4 ? 1 : opt_cars + 1;
                draw_title();
            } else if (ev_char == 'V') {
                opt_speed = opt_speed >= 3 ? 1 : opt_speed + 1;
                draw_title();
            } else if (ev_char == 'B') {
                opt_momentum = opt_momentum ? 0 : 1;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0; setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1; setup_game();
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9' || ev_char == '\\') {
                game_state = 0; draw_title();
            }
        } else if (game_state == 4) {
            if (--state_timer <= 0) { game_state = 2; load_level(); }
        } else if (game_state == 2) {
            if (ev_char == 'T') { game_state = 0; draw_title(); }
            else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else draw_scene();
            } else if (!paused) {
                step_game(input, fire_held);
            }
        }
        frame_wait();
    }
    return 0;
}
