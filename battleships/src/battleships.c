/*
 * BATTLESHIPS ZX81 -> CCE MC-1000
 * -------------------------------
 * TROCA DECLARADA: o titulo pedido para esta vaga da
 * sequencia 36 era Time Gate, mas descricoes publicas
 * mostram que Time-Gate (Quicksilva, John Hollis, 1982)
 * e jogo do ZX Spectrum 48K, sem edicao ZX81. O
 * substituto e Battleships, com edicao ZX81 16K
 * confirmada em descricoes publicas (Meow Micros,
 * 1983; tambem JRS Software, 1982): a batalha naval
 * classica de lapis e papel contra o computador --
 * frotas escondidas em grades, tiros alternados por
 * coordenada, acerto/agua, navio afunda quando todas
 * as casas dele sao atingidas, vence quem afundar a
 * frota inteira do adversario. Recriacao original,
 * escrita do zero em C (z88dk, +mc1000), a partir
 * dessas descricoes. Nenhuma ROM foi baixada e nenhum
 * codigo, texto, desenho ou som do original foi
 * copiado. Adaptacao: grade 8x8, frota 4-3-3-2-2,
 * colocacao manual com botoes GIRA/AUTO/LIMPA, IA que
 * caca em xadrez e persegue acertos.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 36 do conjunto ZX 81 - MC 1000. Modo de jogo
 * do MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so casas alteradas e
 * HUD), quem comeca escolhe teclado/joystick (Q e baixo
 * do joystick 1). Tres versoes: CG6 colorida (128x192,
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48, $80=$60;
 * A/S global, sem misturar texto com blocos, placar em
 * letras de bloco; EMU1000 nao renderiza SG6). BSS
 * abaixo de $4000 (16 KB).
 * Sem soma de comparacoes booleanas.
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
#define C_MON   1
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define C_LINE 3
#define C_UNEXP 4
#define C_BOUND 3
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
#define C_UNEXP 0
#define C_BOUND 0
#else
#define C_BG      0
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  1
#define C_MON   1
#define C_ACC    2
#define C_TREAS    1
#define C_DANGER   3
#define BG_BYTE   0x00
#define C_LINE 1
#define C_UNEXP 2
#define C_BOUND 3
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
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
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

/* ---------------- o jogo ----------------------------------------
 * BATTLESHIPS: grade 8x8, frota 4-3-3-2-2 (14 casas).
 * Fase 0: o jogador coloca a frota (cursor, GIRA troca
 * horizontal/vertical, AUTO coloca o resto, LIMPA
 * recomeca; encostar e permitido, sobrepor nao).
 * Fase 1: tiros alternados na frota escondida do
 * computador; acerto 100, afundar +200, vitoria +500.
 * A IA caca em padrao xadrez e, ao acertar, persegue
 * as casas vizinhas ate afundar. Casa ja atirada nao
 * gasta o turno. */
#define BW 8
#define N_SHIPS 5

#if defined(SG6)
#define C_WATER 2
#define C_SHIP  1
#define C_HIT   3
#define C_MISS  1
#define C_CUR   3
#define C_PANEL 1
#elif defined(MONO)
#define C_WATER 1
#define C_SHIP  0
#define C_HIT   0
#define C_MISS  0
#define C_CUR   0
#define C_PANEL 0
#else
#define C_WATER 2
#define C_SHIP  1
#define C_HIT   3
#define C_MISS  1
#define C_CUR   3
#define C_PANEL 1
#endif

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, pos_x, pos_y;
int phase;        /* 0 colocacao 1 batalha */
int orient;       /* 0 horizontal 1 vertical */
int ships_placed, shots, player_hits, cpu_shots, cpu_hits;
int fleet_left, own_left, own_cells_left, enemy_cells_left;
int won, deaths, completed, paused;
int frame_no, games, moves, last_cpu_x, last_cpu_y;
unsigned char own_board[BW * BW];    /* 0 agua 1 navio 2 acerto
                                        3 tiro na agua 4 afundado */
unsigned char enemy_board[BW * BW];
unsigned char own_ship_id[BW * BW];  /* 0 nenhum, 1..5 */
unsigned char enemy_ship_id[BW * BW];
static unsigned char own_hp[N_SHIPS], enemy_hp[N_SHIPS];
static const unsigned char ship_size[N_SHIPS] = {4, 3, 3, 2, 2};
static int hud_dirty, msg_id, cpu_msg_id, move_cool, sound_timer;
static unsigned int rng_state;

static const char *msg_text[16] = {
    "", "COLOQUE", "GIRADO", "NAO CABE",
    "NAVIO OK", "ATAQUE!", "ACERTOU!", "AGUA",
    "AFUNDOU!", "JA TIROU", "CPU ACERTOU", "CPU AGUA",
    "CPU AFUNDOU", "AUTO OK", "LIMPO", "FROTA PRONTA"
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void set_msg(int id)
{
    msg_id = id;
    hud_dirty = 1;
}

static int cy(int y)
{
#ifdef SG6
    return y / 4;
#else
    return y;
#endif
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
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    static const unsigned char digits[10][3] = {
        {7,5,7},{2,2,2},{6,2,7},{6,2,6},{5,7,1},
        {7,6,3},{3,6,7},{7,1,2},{7,5,7},{7,3,6}
    };
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++) {
                unsigned char bits = (*s >= '0' && *s <= '9')
                    ? digits[*s - '0'][r] : g[r * 2];
                if (bits & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
            }
        x += 4;
    }
}
#endif

static void hud_pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

/* geometria: casa logica 8x8, tabuleiro 64x64 em x=8;
 * inimigo y=16, jogador y=92, botoes y=160 */
#define BX 8
#define BY_E 16
#define BY_P 92
#define CELL 8

static int in_preview(int x, int y)
{
    int i, sz;
    if (phase != 0 || ships_placed >= N_SHIPS || pos_y >= BW)
        return 0;
    sz = ship_size[ships_placed];
    for (i = 0; i < sz; i++) {
        int px = orient ? pos_x : pos_x + i;
        int py = orient ? pos_y + i : pos_y;
        if (px == x && py == y)
            return 1;
    }
    return 0;
}

static void draw_cell(int board, int x, int y)
{
    /* board 0 = inimigo (cima), 1 = jogador (baixo) */
    unsigned char v = board ? own_board[y * BW + x]
                            : enemy_board[y * BW + x];
    int gx = BX + x * CELL;
    int gy = (board ? BY_P : BY_E) + y * CELL;
    unsigned char base;
    if (v == 1)
        base = board ? C_SHIP : C_WATER;   /* dele: escondido */
    else if (v == 2 || v == 4)
        base = C_HIT;
    else
        base = C_WATER;
    if (board && in_preview(x, y))
        base = C_CUR;
#ifdef SG6
    {
        int ex = 4 + x * 4;
        int ey = (board ? 23 : 4) + y * 2;
        rect_el(ex, ey, 3, 2, base);
        sg_plot_el(ex, ey + 1, C_BG);
        sg_plot_el(ex + 2, ey + 1, C_BG);
        if (v == 3)
            sg_plot_el(ex + 1, ey, C_MISS);
        if (v == 2 || v == 4) {
            sg_plot_el(ex + 1, ey, C_TXT);
            if (v == 4)
                sg_plot_el(ex + 1, ey + 1, C_TXT);
        }
        if (board && x == last_cpu_x && y == last_cpu_y
            && phase == 1)
            sg_plot_el(ex, ey, C_CUR);
        if (!board && phase == 1 && x == pos_x && y == pos_y) {
            sg_plot_el(ex, ey, C_CUR);
            sg_plot_el(ex + 2, ey, C_CUR);
            sg_plot_el(ex, ey + 1, C_CUR);
            sg_plot_el(ex + 2, ey + 1, C_CUR);
        }
        if (board && phase == 0 && x == pos_x && y == pos_y)
            sg_plot_el(ex + 1, ey + 1, C_TXT);
        return;
    }
#endif
    rect(gx, gy, CELL, CELL, C_BG);
#ifdef MONO
    rect(gx, gy, CELL, 1, C_TXT);
    rect(gx, gy, 1, CELL, C_TXT);
#endif
    rect(gx + 1, gy + 1, CELL - 2, CELL - 2, base);
    if (v == 3) {                          /* tiro na agua */
#ifdef SG6
        sg_plot_el((gx >> 1) + 1, (gy >> 2), C_MISS);
        sg_plot_el((gx >> 1) + 2, (gy >> 2) + 1, C_MISS);
#else
        rect(gx + 3, gy + 3, 2, 2, C_MISS);
#endif
    }
    if (v == 2 || v == 4) {                /* acerto/afundado */
#ifdef SG6
        sg_plot_el((gx >> 1) + 1, (gy >> 2), C_TXT);
        sg_plot_el((gx >> 1) + 2, (gy >> 2) + 1, C_TXT);
#else
        rect(gx + 3, gy + 3, 2, 2, C_BG);
        if (v == 4) {
            rect(gx + 1, gy + 1, 2, 2, C_TXT);
            rect(gx + 5, gy + 5, 2, 2, C_TXT);
        }
#endif
    }
    if (board && x == last_cpu_x && y == last_cpu_y
        && phase == 1) {
        rect(gx, gy, CELL, 1, C_CUR);
        rect(gx, gy + CELL - 1, CELL, 1, C_CUR);
    }
    if (!board && phase == 1 && x == pos_x && y == pos_y) {
        rect(gx, gy, CELL, 1, C_CUR);
        rect(gx, gy + CELL - 1, CELL, 1, C_CUR);
        rect(gx, gy, 1, CELL, C_CUR);
        rect(gx + CELL - 1, gy, 1, CELL, C_CUR);
    }
    if (board && phase == 0 && x == pos_x && y == pos_y) {
        rect(gx, gy, CELL, 1, C_TXT);
        rect(gx, gy + CELL - 1, CELL, 1, C_TXT);
    }
}

static void draw_board(int board)
{
    int x, y;
    for (y = 0; y < BW; y++)
        for (x = 0; x < BW; x++)
            draw_cell(board, x, y);
}

static void draw_buttons(void)
{
    static const char *labels[3] = {"GIRA", "AUTO", "LIMPA"};
    int i;
    for (i = 0; i < 3; i++) {
        int gx = BX + i * 24, gy = 160;
        unsigned char c = C_WATER;
        if (phase == 0 && pos_y == BW && pos_x == i)
            c = C_CUR;
#ifdef SG6
        rect_el(4 + i * 12, 40, 11, 3,
                c == C_CUR ? C_CUR : C_BG);
        mini_text(4 + i * 12, 40,
                  i == 0 ? "GIR" : i == 1 ? "AUT" : "LIM",
                  C_TXT);
#else
        rect(gx, gy, 22, 12, c);
#ifdef MONO
        rect(gx, gy, 22, 1, C_TXT);
        rect(gx, gy + 11, 22, 1, C_TXT);
        rect(gx, gy, 1, 12, C_TXT);
        rect(gx + 21, gy, 1, 12, C_TXT);
        draw_text_xy(gx + 3, gy + 3, labels[i], C_TXT, 1);
#else
        draw_text_xy(gx + 3, gy + 3, labels[i],
                     phase == 0 ? C_TXT : C_BG, 1);
#endif
#endif
    }
}

static void draw_panel(void)
{
    char buf[24];
    int i;
#ifdef SG6
    for (i = 0; i < 12; i++)
        rect_el(40, 4 + i * 3, 24, 3, C_BG);
    mini_text(40, 4, "DELE", C_PANEL);
    buf[0] = 0; hud_pair(buf, "NAV ", fleet_left);
    mini_text(40, 8, buf, C_PANEL);
    mini_text(40, 24, "SUA", C_PANEL);
    buf[0] = 0; hud_pair(buf, "NAV ", own_left);
    mini_text(40, 28, buf, C_PANEL);
    if (phase == 0) {
        buf[0] = 0; hud_pair(buf, "TAM ", ships_placed < N_SHIPS
                             ? ship_size[ships_placed] : 0);
        mini_text(40, 16, buf, C_PANEL);
        mini_text(40, 20, orient ? "VERT" : "HORZ", C_PANEL);
    }
#else
    rect(80, 14, 48, 146, C_BG);
    draw_text_xy(82, 18, "FROTA DELE", C_PANEL, 1);
    buf[0] = 0; hud_pair(buf, "NAVIOS ", fleet_left);
    draw_text_xy(82, 30, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "TIROS ", shots);
    draw_text_xy(82, 42, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "ACERTOS ", player_hits);
    draw_text_xy(82, 54, buf, C_TXT, 1);
    draw_text_xy(82, 94, "SUA FROTA", C_PANEL, 1);
    buf[0] = 0; hud_pair(buf, "NAVIOS ", own_left);
    draw_text_xy(82, 106, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "CPU ", cpu_hits);
    scat(buf, "/14");
    draw_text_xy(82, 118, buf, C_TXT, 1);
    if (phase == 0) {
        draw_text_xy(82, 66, "COLOQUE", C_TXT, 1);
        buf[0] = 0; hud_pair(buf, "TAM ", ships_placed < N_SHIPS
                             ? ship_size[ships_placed] : 0);
        draw_text_xy(82, 78, buf, C_TXT, 1);
        draw_text_xy(82, 130, orient ? "VERTICAL" : "HORIZONT",
                     C_TXT, 1);
    } else {
        draw_text_xy(82, 66, "ATAQUE!", C_TXT, 1);
    }
    (void)i;
#endif
}

static void draw_hud(void)
{
    char buf[40];
#ifdef SG6
    int i;
    for (i = 0; i < 32; i++) {
        ((volatile unsigned char *)0x8000)[i] = 0;
        ((volatile unsigned char *)0x8000)[480 + i] = 0;
    }
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    mini_text(1, 0, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    mini_text(35, 0, buf, C_TXT);
    {
        const char *m = cpu_msg_id ? msg_text[cpu_msg_id]
                                   : msg_text[msg_id];
        mini_text((64 - slen(m) * 4) / 2, 45, m, C_TXT);
    }
#else
    rect(0, 0, 128, 12, C_BG);
    rect(0, 176, 128, 16, C_BG);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    scat(buf, "  REC ");
    hud_pair(buf, "", hi_score);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    draw_text_xy(2, 178, msg_text[msg_id], C_TXT, 1);
    if (cpu_msg_id)
        draw_text_xy(64, 178, msg_text[cpu_msg_id], C_TXT, 1);
#endif
    draw_panel();
    hud_dirty = 0;
}

static void draw_scene(void)
{
    clear_screen();
    draw_board(0);
    draw_board(1);
    draw_buttons();
    draw_hud();
}

static int can_place(unsigned char *board, int x, int y,
                     int sz, int vert)
{
    int i;
    for (i = 0; i < sz; i++) {
        int px = vert ? x : x + i;
        int py = vert ? y + i : y;
        if (px >= BW || py >= BW)
            return 0;
        if (board[py * BW + px] != 0)
            return 0;
    }
    return 1;
}

static void put_ship(unsigned char *board, unsigned char *ids,
                     int idx, int x, int y, int vert)
{
    int i, sz = ship_size[idx];
    for (i = 0; i < sz; i++) {
        int px = vert ? x : x + i;
        int py = vert ? y + i : y;
        board[py * BW + px] = 1;
        ids[py * BW + px] = (unsigned char)(idx + 1);
    }
}

static void auto_place(unsigned char *board, unsigned char *ids,
                       unsigned char *hp, int from)
{
    int i, tries;
    for (i = from; i < N_SHIPS; i++) {
        hp[i] = ship_size[i];
        for (tries = 0; tries < 400; tries++) {
            int x = rnd() & 7, y = rnd() & 7, vert = rnd() & 1;
            if (can_place(board, x, y, ship_size[i], vert)) {
                put_ship(board, ids, i, x, y, vert);
                break;
            }
        }
    }
}

static void setup_game(void)
{
    int i;
    rng_state = 0xACE1U + (unsigned int)ticks
        + (unsigned int)games * 977U;
    for (i = 0; i < BW * BW; i++) {
        own_board[i] = 0;
        enemy_board[i] = 0;
        own_ship_id[i] = 0;
        enemy_ship_id[i] = 0;
    }
    for (i = 0; i < N_SHIPS; i++) {
        own_hp[i] = ship_size[i];
        enemy_hp[i] = ship_size[i];
    }
    auto_place(enemy_board, enemy_ship_id, enemy_hp, 0);
    pos_x = 0;
    pos_y = 0;
    phase = 0;
    orient = 0;
    ships_placed = 0;
    shots = 0;
    player_hits = 0;
    cpu_shots = 0;
    cpu_hits = 0;
    fleet_left = N_SHIPS;
    own_left = N_SHIPS;
    own_cells_left = 14;
    enemy_cells_left = 14;
    last_cpu_x = -1;
    last_cpu_y = -1;
    score = 0;
    won = 0;
    paused = 0;
    frame_no = 0;
    moves = 0;
    cpu_msg_id = 0;
    move_cool = 0;
    games++;
    game_state = 2;
    set_msg(1);
    mirror_score();
    draw_scene();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, "BATTLESHIPS", C_TXT);
#ifdef SG6
    draw_line(2, "BATALHA NAVAL", C_TXT);
    draw_line(3, "MEOW 1983", C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(4, buf, C_TXT);
    draw_line(5, "H AJUDA", C_TXT);
    draw_line(6, "M/FOGO COMECA", C_TXT);
#else
    draw_small_centered(cy(56), "BATALHA NAVAL");
    draw_small_centered(cy(72), "MEOW 1983");
    draw_small_centered(cy(96), "AFUNDE A FROTA");
    draw_small_centered(cy(112), "DELE 4-3-3-2-2");
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_small_centered(cy(132), buf);
    draw_small_centered(cy(156), "H AJUDA");
    draw_small_centered(cy(172), "M/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    static const char *lines[6] = {
        "OPIQ CURSOR", "COLOQUE 4-3-3",
        "2-2 GIRA AUTO", "LIMPA RECOMECA",
        "TIROS ALTERNAM", "AFUNDE TODOS"
    };
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    for (i = 0; i < 6; i++)
        draw_line(1 + i, lines[i], C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    for (i = 0; i < 6; i++)
        draw_small_centered(cy(36 + i * 16), lines[i]);
    draw_small_centered(cy(172), "M VOLTA");
#endif
}

static void draw_end(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, won ? "VITORIA!" : "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_line(1, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "TIROS ", shots);
    draw_line(2, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(5, buf, C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static void end_game(int victory)
{
    if (game_state != 2)
        return;
    won = victory;
    if (victory) {
        score += 500;
        completed++;
        sfx_fanfare();
    } else {
        deaths++;
        sfx_doom();
    }
    mirror_score();
    game_state = 3;
    draw_end();
}

static void mark_sunk(unsigned char *board, unsigned char *ids,
                      int id)
{
    int i;
    for (i = 0; i < BW * BW; i++)
        if (ids[i] == id && board[i] == 2)
            board[i] = 4;
}

static void start_battle(void)
{
    phase = 1;
    pos_x = 0;
    pos_y = 0;
    set_msg(5);
    draw_board(1);
    draw_board(0);
    draw_buttons();
    draw_hud();
    sfx_enc();
}

static void place_action(void)
{
    int i;
    if (pos_y == BW) {                 /* botoes */
        if (pos_x == 0) {
            orient = orient ? 0 : 1;
            set_msg(2);
            sfx_ok();
        } else if (pos_x == 1) {
            auto_place(own_board, own_ship_id, own_hp,
                       ships_placed);
            ships_placed = N_SHIPS;
            set_msg(13);
            start_battle();
            return;
        } else if (pos_x == 2) {
            for (i = 0; i < BW * BW; i++) {
                own_board[i] = 0;
                own_ship_id[i] = 0;
            }
            for (i = 0; i < N_SHIPS; i++)
                own_hp[i] = ship_size[i];
            ships_placed = 0;
            set_msg(14);
            sfx_bad();
        }
        draw_board(1);
        draw_buttons();
        draw_hud();
        return;
    }
    if (ships_placed >= N_SHIPS)
        return;
    if (!can_place(own_board, pos_x, pos_y,
                   ship_size[ships_placed], orient)) {
        set_msg(3);
        sfx_bad();
        draw_hud();
        return;
    }
    put_ship(own_board, own_ship_id, ships_placed,
             pos_x, pos_y, orient);
    own_hp[ships_placed] = ship_size[ships_placed];
    ships_placed++;
    set_msg(4);
    sfx_ok();
    if (ships_placed >= N_SHIPS) {
        set_msg(15);
        start_battle();
        return;
    }
    draw_board(1);
    draw_hud();
}

/* IA: persegue vizinho de acerto nao afundado; senao
 * caca em xadrez (paridade par), depois qualquer casa */
static void cpu_shoot(void)
{
    static const signed char dirs[4][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };
    int x = -1, y = -1, i, d, tries;
    for (i = 0; i < BW * BW && x < 0; i++) {
        if (own_board[i] != 2)
            continue;
        for (d = 0; d < 4; d++) {
            int nx = (i % BW) + dirs[d][0];
            int ny = (i / BW) + dirs[d][1];
            if (nx < 0 || nx >= BW || ny < 0 || ny >= BW)
                continue;
            if (own_board[ny * BW + nx] < 2) {
                x = nx;
                y = ny;
                break;
            }
        }
    }
    if (x < 0) {
        for (tries = 0; tries < 300 && x < 0; tries++) {
            int cx = rnd() & 7, cyy = rnd() & 7;
            if (((cx + cyy) & 1) != 0)
                continue;
            if (own_board[cyy * BW + cx] < 2) {
                x = cx;
                y = cyy;
            }
        }
    }
    if (x < 0) {
        for (i = 0; i < BW * BW; i++)
            if (own_board[i] < 2) {
                x = i % BW;
                y = i / BW;
                break;
            }
    }
    if (x < 0)
        return;
    if (last_cpu_x >= 0)
        draw_cell(1, last_cpu_x, last_cpu_y);
    last_cpu_x = x;
    last_cpu_y = y;
    cpu_shots++;
    i = y * BW + x;
    if (own_board[i] == 1) {
        int id = own_ship_id[i];
        own_board[i] = 2;
        cpu_hits++;
        own_cells_left--;
        if (id >= 1 && id <= N_SHIPS && own_hp[id - 1] > 0)
            own_hp[id - 1]--;
        if (id >= 1 && id <= N_SHIPS && own_hp[id - 1] == 0) {
            mark_sunk(own_board, own_ship_id, id);
            own_left--;
            cpu_msg_id = 12;
            draw_board(1);
        } else {
            cpu_msg_id = 10;
        }
        sfx_bad();
    } else {
        own_board[i] = 3;
        cpu_msg_id = 11;
    }
    draw_cell(1, x, y);
    hud_dirty = 1;
    if (own_cells_left <= 0)
        end_game(0);
}

static void shoot_action(void)
{
    int i = pos_y * BW + pos_x, id;
    if (enemy_board[i] >= 2) {
        set_msg(9);
        sfx_bad();
        draw_hud();
        return;
    }
    shots++;
    cpu_msg_id = 0;
    if (enemy_board[i] == 1) {
        id = enemy_ship_id[i];
        enemy_board[i] = 2;
        player_hits++;
        enemy_cells_left--;
        score += 100;
        if (id >= 1 && id <= N_SHIPS && enemy_hp[id - 1] > 0)
            enemy_hp[id - 1]--;
        if (id >= 1 && id <= N_SHIPS && enemy_hp[id - 1] == 0) {
            mark_sunk(enemy_board, enemy_ship_id, id);
            fleet_left--;
            score += 200;
            set_msg(8);
            draw_board(0);
            sfx_enc();
        } else {
            set_msg(6);
            sfx_ok();
        }
    } else {
        enemy_board[i] = 3;
        set_msg(7);
        ay_noise(20, 8);
        beep(300, 8, 3);
        ay_noise(16, 0);
    }
    mirror_score();
    draw_cell(0, pos_x, pos_y);
    if (enemy_cells_left <= 0) {
        draw_hud();
        end_game(1);
        return;
    }
    cpu_shoot();
    if (game_state == 2)
        draw_hud();
}

static void draw_preview_cells(int px, int py)
{
    int i, sz = ships_placed < N_SHIPS
        ? ship_size[ships_placed] : 1;
    if (py >= BW)
        return;
    for (i = 0; i < sz; i++) {
        int cx = orient ? px : px + i;
        int cyy = orient ? py + i : py;
        if (cx < BW && cyy < BW)
            draw_cell(1, cx, cyy);
    }
}

static void move_cursor(int dx, int dy)
{
    int nx = pos_x + dx, ny = pos_y + dy;
    int ox = pos_x, oy = pos_y;
    int ymax = phase == 0 ? BW : BW - 1;
    if (nx < 0 || nx >= BW || ny < 0 || ny > ymax) {
        sfx_bad();
        return;
    }
    if (phase == 0 && ny == BW && nx > 2)
        nx = 2;
    pos_x = nx;
    pos_y = ny;
    moves++;
    ay_tone(1, 200, 5);
    sound_timer = 2;
    if (phase == 0) {
        draw_preview_cells(ox, oy);
        draw_preview_cells(pos_x, pos_y);
        if (oy == BW || pos_y == BW)
            draw_buttons();
    } else {
        draw_cell(0, ox, oy);
        draw_cell(0, pos_x, pos_y);
    }
}

static void step_game(int input, int fire_edge, int ev)
{
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (move_cool > 0)
        move_cool--;
    if (control_joystick_mode) {
        if (move_cool > 0) {
        } else if (input & MOVE_LEFT) {
            move_cursor(-1, 0); move_cool = 20;
        } else if (input & MOVE_RIGHT) {
            move_cursor(1, 0); move_cool = 20;
        } else if (input & MOVE_UP) {
            move_cursor(0, -1); move_cool = 20;
        } else if (input & MOVE_DOWN) {
            move_cursor(0, 1); move_cool = 20;
        } else if (fire_edge) {
            if (phase == 0) place_action();
            else shoot_action();
        }
    } else if (ev == 'O' || ev == '5') {
        move_cursor(-1, 0);
    } else if (ev == 'P' || ev == '8') {
        move_cursor(1, 0);
    } else if (ev == 'I' || ev == '7') {
        move_cursor(0, -1);
    } else if (ev == 'Q' || ev == '6') {
        move_cursor(0, 1);
    } else if (ev == 'R' && phase == 0) {
        orient = orient ? 0 : 1;
        set_msg(2);
        sfx_ok();
        draw_board(1);
        draw_hud();
    } else if (ev == 'M' || ev == '\\') {
        if (phase == 0) place_action();
        else shoot_action();
    }
    if (hud_dirty && game_state == 2)
        draw_hud();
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
    int prev_fire = 0, i;
    score = 0;
    hi_score = 0;
    pos_x = 0;
    pos_y = 0;
    phase = 0;
    orient = 0;
    ships_placed = 0;
    shots = 0;
    player_hits = 0;
    cpu_shots = 0;
    cpu_hits = 0;
    fleet_left = N_SHIPS;
    own_left = N_SHIPS;
    own_cells_left = 14;
    enemy_cells_left = 14;
    last_cpu_x = -1;
    last_cpu_y = -1;
    won = 0;
    deaths = 0;
    completed = 0;
    paused = 0;
    frame_no = 0;
    games = 0;
    moves = 0;
    hud_dirty = 0;
    msg_id = 0;
    cpu_msg_id = 0;
    move_cool = 0;
    for (i = 0; i < BW * BW; i++) {
        own_board[i] = 0;
        enemy_board[i] = 0;
        own_ship_id[i] = 0;
        enemy_ship_id[i] = 0;
    }
    rng_state = 0xACE1U;
    game_state = 0;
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
        int input, fire_held, fire_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0;
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_edge, ev_char);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
