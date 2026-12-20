/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 46
 * era ATIC ATAC, mas nao se confirmou edicao ZX81 dele
 * em descricoes publicas: Atic Atac (Ultimate Play The
 * Game, 1983) consta para ZX Spectrum 48K e BBC Micro,
 * sem ZX81 nas listas de plataformas. Por isso esta
 * conversao e de outro classico ZX81 confirmado e ainda
 * nao convertido no conjunto (conferido contra a lista
 * do repositorio, sem repetir os 180 anteriores nem os
 * outros da sequencia 46 -- Chuckie Egg, Lunar Jetman
 * e Bruce Lee): PIONEER TRAIL.
 *
 * PIONEER TRAIL ZX81 -> CCE MC-1000
 * ---------------------------------
 * Edicao ZX81 16K confirmada em descricoes publicas da
 * epoca (Quicksilva): com a familia numa carroca coberta
 * puxada por dois cavalos velhos e apenas 700 dolares
 * para suprimentos, atravessar 2000 milhas ate o Oregon
 * em 40 semanas; decidir quanto comprar de bois, comida,
 * balas, roupas e suprimentos; testar os rifles atirando
 * em insetos antes de partir; a cada etapa escolher
 * parar no forte, cacar ou seguir viagem, e quanta
 * comida comer (racao de 1 a 10); enfrentar viajantes,
 * indios, mau tempo, doencas, ferimentos e trocas;
 * 21 niveis de habilidade (0 a 20). Recriacao original,
 * escrita do zero em C (z88dk, +mc1000). Nenhuma ROM foi
 * baixada e nenhum codigo, texto, desenho ou som de
 * edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 46 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (so as posicoes
 * antigas das entidades sao apagadas), quem comeca
 * escolhe teclado/joystick (Q e baixo do joystick 1).
 * Tres versoes: CG6 colorida (128x192, CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * $80=$9E) e blocos SG6 (-DSG6, 64x48, $80=$60; A/S
 * global, sem misturar texto com blocos, placar em
 * letras de bloco; EMU1000 nao renderiza SG6). BSS
 * abaixo de $4000 (16 KB). Sem soma de comparacoes
 * booleanas.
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

/* ---------------- o programa ------------------------------------
 * Galactic Abductor: tanque no solo defende o satelite
 * (a direita) e seus 5 humanoides dos falcoes espaciais.
 * Falcao tece voo, atira, poe ovo (que choca sonda
 * terrestre perseguidora) e mergulha para raptar um
 * humanoide e fugir com ele. Falcao cai com 2 tiros,
 * sonda/ovo com 1; tiro no humanoide raptado o liberta.
 * Perde vida se o tanque for atingido ou se todos os
 * humanoides forem levados. Derrubar a cota de falcoes
 * sobe o nivel com bonus por humanoide salvo. */
/* ---------------- o programa ------------------------------------
 * Pioneer Trail: com 700 dolares comprar bois, comida,
 * balas, roupas e pecas; testar os rifles nos insetos;
 * atravessar 2000 milhas ate o Oregon em 40 semanas,
 * semana a semana, escolhendo seguir, cacar, a racao
 * (1 a 10) ou parar no forte. Doenca, tempestade,
 * indios, quebra, rio e comerciante pelo caminho.
 * Saude a zero, inverno (semana 40) ou ficar sem
 * animais encerra a viagem. Nivel de habilidade 0 a 20
 * (D no titulo, de 5 em 5) endurece os eventos. */
#if defined(SG6)
#define C_GND    0
#define C_WAG    3
#define C_CAN    1
#define C_OX     0
#define C_SUN    1
#define C_MTN    2
#define C_DARK   3
#define C_TGT    3
#define C_DASH   3
#elif defined(MONO)
#define C_GND    0
#define C_WAG    0
#define C_CAN    0
#define C_OX     0
#define C_SUN    0
#define C_MTN    0
#define C_DARK   0
#define C_TGT    0
#define C_DASH   1
#else
#define C_GND    0
#define C_WAG    3
#define C_CAN    1
#define C_OX     0
#define C_SUN    1
#define C_MTN    0
#define C_DARK   3
#define C_TGT    3
#define C_DASH   1
#endif

int game_state;                 /* 0 titulo 1 ajuda 2 loja
                                   3 viagem 4 escolha 5 caca
                                   6 fim */
unsigned int score;
int skill, start_skill;
int money, oxen, horses, food, bullets, clothes, supplies;
int miles, week, health, ration;
int sel, fort_flag, fort_mode;
int hunt_mode, hits, rifle;     /* hunt_mode 0 treino 1 caca */
int cross_x, cross_y, target_x, target_y, target_active;
int travel_timer, won, paused, frame_no, event_id;
static int prev_input, fire_prev_g, sfx_timer;
static int hunt_timer, target_vx, bob, dash_x, bird_x;
static unsigned int rng_state;
static char msg[28];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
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
        if (score > 65000U)
            score = 65000U;
    }
    mirror_score();
}

static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}

/* ---------------- desenho da cena ------------------------------- */

static void draw_mountains(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        rect(2 + i * 3, 146 - i * 6, 26 - i * 6, 4, C_MTN);
        rect(96 + i * 3, 146 - i * 5, 30 - i * 6, 4, C_MTN);
    }
    rect(0, 150, 128, 42, C_GND);
}

static void draw_wagon(int x, int y)
{
    /* bois a frente (direita) */
    rect(x + 62, y + 10, 24, 11, C_OX);
    rect(x + 84, y + 6, 8, 9, C_OX);
    rect(x + 88, y + 2, 3, 5, C_DARK);
    rect(x + 64, y + 21, 4, 12, C_OX);
    rect(x + 78, y + 21, 4, 12, C_OX);
    rect(x + 50, y + 16, 14, 3, C_DARK);   /* timão */
    /* carroca: toldo, corpo, rodas */
    rect(x + 12, y, 36, 6, C_CAN);
    rect(x + 8, y + 6, 44, 8, C_CAN);
    rect(x + 8, y + 14, 44, 10, C_WAG);
    rect(x + 12, y + 24, 11, 11, C_DARK);
    rect(x + 15, y + 27, 5, 5, C_CAN);
    rect(x + 38, y + 24, 11, 11, C_DARK);
    rect(x + 41, y + 27, 5, 5, C_CAN);
}

static void erase_wagon(int x, int y)
{
    rect(x, y - 2, 96, 38, C_BG);
    rect(x, 150, 96, 6, C_GND);
}

static void draw_buffalo(int x, int y)
{
    rect(x, y + 6, 28, 12, C_TGT);
    rect(x + 2, y, 12, 9, C_DARK);        /* cupim/cabeca */
    rect(x - 3, y + 8, 5, 7, C_DARK);
    rect(x + 4, y + 18, 4, 8, C_TGT);
    rect(x + 20, y + 18, 4, 8, C_TGT);
    rect(x + 28, y + 4, 3, 12, C_DARK);   /* rabo */
}

static void draw_bug(int x, int y)
{
    rect(x + 2, y + 2, 9, 6, C_TGT);
    rect(x, y, 4, 3, C_CAN);
    rect(x + 9, y, 4, 3, C_CAN);
    rect(x + 5, y + 8, 3, 3, C_DARK);
}

static void erase_target(void)
{
    if (hunt_mode == 0)
        rect(target_x - 1, target_y - 1, 16, 14, C_BG);
    else {
        rect(target_x - 4, target_y - 1, 36, 28, C_BG);
        rect(target_x - 4, 150, 36, 4, C_GND);
    }
}

static void draw_target(void)
{
    if (!target_active)
        return;
    if (hunt_mode == 0)
        draw_bug(target_x, target_y);
    else
        draw_buffalo(target_x, target_y);
}

static void draw_cross(int x, int y, unsigned char c)
{
    rect(x - 7, y, 5, 2, c);
    rect(x + 3, y, 5, 2, c);
    rect(x, y - 7, 2, 5, c);
    rect(x, y + 3, 2, 5, c);
    rect(x, y, 2, 2, c);
}

static void erase_cross(int x, int y)
{
    rect(x - 8, y - 8, 18, 18, C_BG);
    if (y + 10 > 150)
        rect(x - 8, 150, 18, y + 10 - 150, C_GND);
}

/* ---------------- telas de texto -------------------------------- */


static void draw_footer(const char *s, const char *curto)
{
#ifdef SG6
    rect(0, 178, 128, 14, C_BG);
    mini_centered(44, curto);
    (void)s;
#elif defined(MONO)
    int x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 182, s, 1, 1);
    (void)curto;
#else
    draw_small_centered(182, s);
    (void)curto;
#endif
}

static void draw_title(void)
{
    char buf[32];
    clear_screen();
    big_title("PIONEER");
#ifdef SG6
    mini_centered(5, "TRAIL");
#else
    draw_line(1, "TRAIL", C_TXT);
#endif
    draw_mountains();
    draw_wagon(14, 114);
    txt3(52, 9, "2000 MILHAS ATE O OREGON", "2000 MILHAS");
    txt3(62, 13, "EM 40 SEMANAS - 700 DOLARES", "40 SEMANAS");
    num_buf(buf, "NIVEL ", start_skill, " - D MUDA");
    txt2(74, 17, buf);
    txt3(86, 21, "M COMECA NO TECLADO", "M TECLADO");
    txt3(96, 25, "FOGO COMECA NO JOYSTICK", "FOGO JOYSTICK");
#ifndef SG6
    txt2(106, 30, "H AJUDA");
#endif
#ifdef SG6
    rect(0, 158, 128, 34, C_BG);
    mini_centered(40, "PREPARADO POR");
    mini_centered(44, "MARCELO C SILVA");
#elif defined(MONO)
    draw_text_xy(38, 162, "PREPARADO POR", 1, 1);
    draw_text_xy(22, 172, "MARCELO COELHO SILVA", 1, 1);
#else
    txt2(162, 40, "PREPARADO POR");
    txt3(172, 44, "MARCELO COELHO SILVA", "MARCELO C SILVA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt3(40, 8, "COMPRE BOIS COMIDA BALAS", "COMPRE SUPRIMENTOS");
    txt3(56, 12, "ROUPAS E PECAS: 700 DOLARES", "COM 700 DOLARES");
    txt3(72, 16, "7/6 ESCOLHE 5 VENDE 8 COMPRA", "7/6 5/8 COMPRA");
    txt3(88, 20, "TREINE NOS INSETOS E PARTA", "TREINE E PARTA");
    txt3(104, 24, "SIGA CACE PARE NO FORTE", "SIGA CACE FORTE");
    txt3(120, 28, "REGULE A RACAO DE 1 A 10", "RACAO 1 A 10");
    txt3(136, 32, "2000 MILHAS EM 40 SEMANAS", "2000 MI 40 SEM");
    txt3(156, 38, "ENTER PAUSA X TITULO", "ENTER PAUSA X SAI");
}

/* itens da loja: nome, preco, quantidade por compra */
static const char *item_name[5] = {
    "BOIS", "COMIDA", "BALAS", "ROUPAS", "PECAS"
};
static const unsigned char item_price[5] = {40, 10, 10, 10, 10};
static const unsigned char item_qty[5] = {1, 50, 50, 1, 1};
static const int item_max[5] = {8, 2000, 1000, 10, 10};

static int item_have(int i)
{
    if (i == 0) return oxen;
    if (i == 1) return food;
    if (i == 2) return bullets;
    if (i == 3) return clothes;
    return supplies;
}

static void item_set(int i, int v)
{
    if (i == 0) oxen = v;
    else if (i == 1) food = v;
    else if (i == 2) bullets = v;
    else if (i == 3) clothes = v;
    else supplies = v;
}

static void draw_shop_list(void)
{
    int i;
    char buf[32], num[10];
    rect(0, 40, 128, 92, C_BG);
    for (i = 0; i < 5; i++) {
        scopy(buf, i == sel ? "> " : "  ");
        scat(buf, item_name[i]);
        scat(buf, " ");
        num_to_str(num, item_have(i));
        scat(buf, num);
        scat(buf, " D");
        num_to_str(num, item_price[i]);
        scat(buf, num);
#ifdef SG6
        mini_text(4, 10 + i * 6, buf, i == sel ? C_PAD : C_TXT);
#else
        draw_text_xy(10, 44 + i * 16, buf,
                     i == sel ? C_PAD : C_TXT, 1);
#endif
    }
}

static void draw_shop_money(void)
{
    char buf[32];
    rect(0, 22, 128, 14, C_BG);
    num_buf(buf, "DINHEIRO D", money, "");
    txt2(26, 6, buf);
}

static void draw_shop(void)
{
    clear_screen();
    draw_line(0, fort_mode ? "FORTE" : "LOJA", C_TXT);
    draw_shop_money();
    draw_shop_list();
    if (msg[0])
        txt2(140, 38, msg);
    txt3(156, 42, "7/6 ESCOLHE 5 VENDE 8 COMPRA",
         "7/6 5/8 COMPRA");
    txt3(168, 45, fort_mode ? "M/FOGO VOLTA A VIAGEM"
                             : "M/FOGO PARTE P O TREINO",
         fort_mode ? "M/FOGO VOLTA" : "M/FOGO PARTE");
}

static void stats_lines(int y0, int ysg0)
{
    char buf[32], num[10];
    scopy(buf, "MILHAS ");
    num_to_str(num, miles);
    scat(buf, num);
    scat(buf, "/2000 SEM ");
    num_to_str(num, week);
    scat(buf, num);
    txt3(y0, ysg0, buf, "MILHAS E SEMANA");
    scopy(buf, "COMIDA ");
    num_to_str(num, food);
    scat(buf, num);
    scat(buf, " SAUDE ");
    num_to_str(num, health);
    scat(buf, num);
    txt2(y0 + 12, ysg0 + 4, buf);
    scopy(buf, "BOIS ");
    num_to_str(num, oxen);
    scat(buf, num);
    scat(buf, " BALAS ");
    num_to_str(num, bullets);
    scat(buf, num);
    scat(buf, " D");
    num_to_str(num, money);
    scat(buf, num);
    txt2(y0 + 24, ysg0 + 8, buf);
}

static void draw_choice_list(void)
{
    int i;
    char buf[32], num[10];
    rect(0, 84, 128, 68, C_BG);
    for (i = 0; i < 4; i++) {
        scopy(buf, i == sel ? "> " : "  ");
        if (i == 0) scat(buf, "SEGUIR VIAGEM");
        else if (i == 1) scat(buf, "CACAR");
        else if (i == 2) {
            scat(buf, "RACAO ");
            num_to_str(num, ration);
            scat(buf, num);
            scat(buf, " (5/8)");
        } else
            scat(buf, fort_flag ? "FORTE - COMPRAR"
                                : "FORTE - LONGE");
#ifdef SG6
        mini_text(2, 22 + i * 6, buf, i == sel ? C_PAD : C_TXT);
#else
        draw_text_xy(8, 88 + i * 16, buf,
                     i == sel ? C_PAD : C_TXT, 1);
#endif
    }
}

static void draw_choice(void)
{
    clear_screen();
    draw_line(0, "E AGORA?", C_TXT);
    stats_lines(30, 7);
    draw_choice_list();
    if (msg[0])
        txt2(158, 42, msg);
    txt3(172, 45, "7/6 ESCOLHE M/FOGO CONFIRMA",
         "7/6 M CONFIRMA");
}

static void draw_hud(void)
{
    rect(0, 0, 128, 34, C_BG);
    stats_lines(3, 1);
}

static void draw_travel_scene(void)
{
    clear_screen();
    draw_hud();
    draw_mountains();
    draw_wagon(14, 114 + bob);
    draw_footer("A CARROCA SEGUE P O OESTE",
                "RUMO AO OESTE");
}

static void draw_hunt_scene(void)
{
    char buf[32];
    clear_screen();
    if (hunt_mode == 0) {
        num_buf(buf, "TREINO: ACERTE ", 3 - hits, " INSETOS");
        txt3(4, 1, buf, "TREINO DE TIRO");
    } else {
        num_buf(buf, "CACA: BALAS ", bullets, "");
        txt2(4, 1, buf);
    }
    draw_mountains();
    draw_target();
    draw_cross(cross_x, cross_y, C_PAD);
    draw_footer("MIRA COM DIRECOES M ATIRA",
                "DIRECOES M ATIRA");
}

static void draw_end(void)
{
    char buf[32];
    clear_screen();
    draw_line(0, won ? "OREGON!" : "FIM", C_TXT);
    draw_mountains();
    if (won)
        draw_wagon(14, 114);
    else {
        rect(52, 118, 24, 32, C_DARK);    /* lapide */
        rect(60, 108, 8, 12, C_DARK);
    }
    txt2(40, 8, msg);
    stats_lines(54, 13);
    num_buf(buf, "PONTOS ", (int)score, "");
    txt2(96, 26, buf);
    txt3(170, 43, "M/FOGO JOGA DE NOVO X TITULO",
         "M DE NOVO X SAI");
}

/* ---------------- fluxo do jogo --------------------------------- */

static void to_title(void)
{
    game_state = 0;
    paused = 0;
    scopy(msg, "");
    draw_title();
}

static void start_game(void)
{
    score = 0;
    skill = start_skill;
    money = 700;
    oxen = 0;
    horses = 1;                 /* os dois cavalos velhos */
    food = 0;
    bullets = 0;
    clothes = 0;
    supplies = 0;
    miles = 0;
    week = 0;
    health = 90;
    ration = 5;
    sel = 0;
    fort_flag = 0;
    fort_mode = 0;
    hits = 0;
    rifle = 0;
    won = 0;
    paused = 0;
    event_id = -1;
    scopy(msg, "COMPRE P A VIAGEM");
    rng_state ^= (unsigned int)(ticks + frame_no * 37 + 1);
    (void)rnd();
    mirror_score();
    game_state = 2;
    draw_shop();
}

static void end_game(int venceu, const char *why)
{
    won = venceu;
    scopy(msg, why);
    if (venceu) {
        add_score(money + food / 5 + health * 10
                  + (40 - week) * 50 + skill * 20);
        sfx_fanfare();
    } else
        sfx_doom();
    game_state = 6;
    draw_end();
}

static void start_travel(void)
{
    travel_timer = 0;
    bob = 0;
    dash_x = 10;
    bird_x = 110;
    game_state = 3;
    draw_travel_scene();
}

static void start_hunt(int mode)
{
    hunt_mode = mode;
    if (mode == 0)
        hits = 0;
    hunt_timer = 450;
    cross_x = 64;
    cross_y = 80;
    target_active = 1;
    target_x = 20 + (rnd() % 70);
    target_y = mode == 0 ? 50 + (rnd() % 50) : 124;
    target_vx = 1 + (rnd() % 2);
    if (rnd() & 1)
        target_vx = -target_vx;
    game_state = 5;
    draw_hunt_scene();
}

static void apply_week(void)
{
    int speed, before, r, ev;
    before = miles;
    week++;
    speed = 25 + oxen * 12 + (horses ? 10 : 0);
    if (health < 40)
        speed = speed / 2;
    miles += speed;
    fort_flag = (miles / 500 != before / 500 && miles < 2000)
        ? 1 : 0;
    food -= ration * 6;
    scopy(msg, "SEMANA TRANQUILA");
    event_id = -1;
    if (food < 0) {
        food = 0;
        health -= 15;
        scopy(msg, "FOME! SEM COMIDA");
        event_id = 7;
    }
    health += ration - 5;
    if (clothes >= 4)
        health += 1;
    r = rnd() % 100;
    if (r < 32 + skill && event_id < 0) {
        ev = rnd() % 7;
        event_id = ev;
        if (ev == 0) {
            int dmg = 12 + skill / 2 - clothes * 2;
            if (dmg < 2) dmg = 2;
            health -= dmg;
            scopy(msg, "DOENCA NA FAMILIA");
        } else if (ev == 1) {
            miles -= 20;
            food -= 20;
            scopy(msg, "TEMPESTADE! ATRASO");
        } else if (ev == 2) {
            if (bullets >= 20) {
                bullets -= 20;
                scopy(msg, "INDIOS ESPANTADOS");
            } else {
                food -= 40;
                health -= 8;
                scopy(msg, "INDIOS LEVAM COMIDA");
            }
        } else if (ev == 3) {
            if (supplies > 0) {
                supplies--;
                scopy(msg, "QUEBRA CONSERTADA");
            } else {
                miles -= 30;
                scopy(msg, "EIXO QUEBRADO");
            }
        } else if (ev == 4) {
            miles -= 25;
            health -= 5;
            scopy(msg, "RIO CHEIO! ESPERA");
        } else if (ev == 5) {
            if (money >= 20) {
                money -= 20;
                food += 60;
                scopy(msg, "TROCA COM VIAJANTE");
            } else {
                food += 20;
                scopy(msg, "VIAJANTE AJUDA");
            }
        } else {
            if (oxen > 0) {
                oxen--;
                scopy(msg, "UM BOI MORREU");
            } else if (horses) {
                horses = 0;
                scopy(msg, "CAVALOS MORRERAM");
            } else
                scopy(msg, "SEMANA TRANQUILA");
        }
    }
    if (miles < 0) miles = 0;
    if (miles > 2000) miles = 2000;
    if (food < 0) food = 0;
    if (food > 3000) food = 3000;
    if (health > 100) health = 100;
    add_score(speed / 2);
    if (miles >= 2000)
        end_game(1, "CHEGOU AO OREGON!");
    else if (health <= 0)
        end_game(0, "A FAMILIA NAO RESISTIU");
    else if (oxen == 0 && !horses)
        end_game(0, "SEM ANIMAIS P PUXAR");
    else if (week >= 40)
        end_game(0, "O INVERNO CHEGOU");
    else {
        sel = 0;
        game_state = 4;
        if (event_id >= 0)
            sfx_enc();
        else
            sfx_ok();
        draw_choice();
    }
}

/* ---------------- atualizacoes por estado ----------------------- */

static void update_shop(int input, int fire_edge)
{
    int edge = input & ~prev_input;
    if (edge & MOVE_UP) {
        sel = sel > 0 ? sel - 1 : 4;
        draw_shop_list();
        blip(256);
    } else if (edge & MOVE_DOWN) {
        sel = sel < 4 ? sel + 1 : 0;
        draw_shop_list();
        blip(256);
    } else if (edge & MOVE_RIGHT) {
        if (money >= item_price[sel]
            && item_have(sel) + item_qty[sel] <= item_max[sel]) {
            money -= item_price[sel];
            item_set(sel, item_have(sel) + item_qty[sel]);
            scopy(msg, "");
            draw_shop_money();
            draw_shop_list();
            blip(160);
        } else {
            scopy(msg, "SEM DINHEIRO OU CHEIO");
            draw_shop();
            sfx_bad();
        }
    } else if (edge & MOVE_LEFT) {
        if (item_have(sel) >= item_qty[sel]) {
            item_set(sel, item_have(sel) - item_qty[sel]);
            money += item_price[sel];
            scopy(msg, "");
            draw_shop_money();
            draw_shop_list();
            blip(320);
        }
    } else if (fire_edge) {
        if (fort_mode) {
            fort_mode = 0;
            fort_flag = 0;
            sel = 0;
            scopy(msg, "DE VOLTA A TRILHA");
            game_state = 4;
            draw_choice();
        } else if (food <= 0) {
            scopy(msg, "COMPRE COMIDA ANTES");
            draw_shop();
            sfx_bad();
        } else
            start_hunt(0);
    }
}

static void update_travel(void)
{
    travel_timer++;
    /* marcas no chao e passaro: desenho incremental */
    rect(dash_x, 160, 10, 3, C_GND);
    rect(dash_x + 50, 170, 10, 3, C_GND);
    dash_x -= 2;
    if (dash_x < 2)
        dash_x = 60;
    rect(dash_x, 160, 10, 3, C_DASH);
    rect(dash_x + 50, 170, 10, 3, C_DASH);
    rect(bird_x, 60, 8, 3, C_BG);
    bird_x -= 1;
    if (bird_x < 2)
        bird_x = 118;
    rect(bird_x, 60, 3, 3, C_DARK);
    rect(bird_x + 5, 60, 3, 3, C_DARK);
    if (travel_timer % 10 == 0) {
        erase_wagon(14, 114 + bob);
        bob = bob ? 0 : 2;
        draw_mountains();
        draw_wagon(14, 114 + bob);
        draw_footer("A CARROCA SEGUE P O OESTE",
                    "RUMO AO OESTE");
    }
    if (travel_timer >= 90)
        apply_week();
}

static void update_choice(int input, int fire_edge)
{
    int edge = input & ~prev_input;
    if (edge & MOVE_UP) {
        sel = sel > 0 ? sel - 1 : 3;
        draw_choice_list();
        blip(256);
    } else if (edge & MOVE_DOWN) {
        sel = sel < 3 ? sel + 1 : 0;
        draw_choice_list();
        blip(256);
    } else if (sel == 2 && (edge & MOVE_RIGHT)) {
        ration = ration < 10 ? ration + 1 : 1;
        draw_choice_list();
        blip(192);
    } else if (sel == 2 && (edge & MOVE_LEFT)) {
        ration = ration > 1 ? ration - 1 : 10;
        draw_choice_list();
        blip(192);
    } else if (fire_edge) {
        if (sel == 0)
            start_travel();
        else if (sel == 1) {
            if (bullets > 0)
                start_hunt(1);
            else {
                scopy(msg, "SEM BALAS P CACAR");
                draw_choice();
                sfx_bad();
            }
        } else if (sel == 2) {
            ration = ration < 10 ? ration + 1 : 1;
            draw_choice_list();
            blip(192);
        } else if (fort_flag) {
            fort_mode = 1;
            sel = 0;
            scopy(msg, "COMPRE NO FORTE");
            game_state = 2;
            draw_shop();
        } else {
            scopy(msg, "NENHUM FORTE PERTO");
            draw_choice();
            sfx_bad();
        }
    }
}

static void hunt_done(const char *why)
{
    if (hunt_mode == 0) {
        rifle = hits;
        scopy(msg, why);
        start_travel();
    } else {
        scopy(msg, why);
        sel = 0;
        game_state = 4;
        draw_choice();
    }
}

static void update_hunt(int input, int fire_edge)
{
    int tw = hunt_mode == 0 ? 13 : 31;
    int th = hunt_mode == 0 ? 11 : 26;
    erase_cross(cross_x, cross_y);
    erase_target();
    if (input & MOVE_LEFT) cross_x -= 2;
    if (input & MOVE_RIGHT) cross_x += 2;
    if (input & MOVE_UP) cross_y -= 2;
    if (input & MOVE_DOWN) cross_y += 2;
    if (cross_x < 8) cross_x = 8;
    if (cross_x > 119) cross_x = 119;
    if (cross_y < 20) cross_y = 20;
    if (cross_y > 146) cross_y = 146;
    target_x += target_vx;
    if (target_x < 6) {
        target_x = 6;
        target_vx = -target_vx;
    }
    if (target_x > 128 - tw - 4) {
        target_x = 128 - tw - 4;
        target_vx = -target_vx;
    }
    if (hunt_mode == 1) {
        draw_mountains();
        draw_footer("MIRA COM DIRECOES M ATIRA",
                    "DIRECOES M ATIRA");
    }
    draw_target();
    draw_cross(cross_x, cross_y, C_PAD);
    hunt_timer--;
    if (fire_edge) {
        if (hunt_mode == 1) {
            if (bullets <= 0) {
                hunt_done("ACABARAM AS BALAS");
                return;
            }
            bullets--;
        }
        ay_noise(8, 10);
        blip(96);
        if (cross_x >= target_x && cross_x < target_x + tw
            && cross_y >= target_y && cross_y < target_y + th) {
            hits++;
            sfx_ok();
            if (hunt_mode == 0) {
                if (hits >= 3) {
                    hunt_done("RIFLES TESTADOS");
                    return;
                }
                target_x = 20 + (rnd() % 70);
                target_y = 50 + (rnd() % 50);
                draw_hunt_scene();
            } else {
                food += 70 + rifle * 10;
                if (food > 3000) food = 3000;
                add_score(50);
                hunt_done("BUFALO! COMIDA +");
                return;
            }
        }
    }
    if (hunt_timer <= 0)
        hunt_done(hunt_mode == 0 ? "TREINO ENCERRADO"
                                 : "O BUFALO FUGIU");
}

static void redraw_state(void)
{
    if (game_state == 2) draw_shop();
    else if (game_state == 3) draw_travel_scene();
    else if (game_state == 4) draw_choice();
    else if (game_state == 5) draw_hunt_scene();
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
    money = 700;
    oxen = 0;
    horses = 1;
    food = 0;
    bullets = 0;
    clothes = 0;
    supplies = 0;
    miles = 0;
    week = 0;
    health = 90;
    ration = 5;
    sel = 0;
    fort_flag = 0;
    fort_mode = 0;
    hunt_mode = 0;
    hits = 0;
    rifle = 0;
    cross_x = 64;
    cross_y = 80;
    target_x = 40;
    target_y = 60;
    target_active = 0;
    travel_timer = 0;
    won = 0;
    paused = 0;
    frame_no = 0;
    event_id = -1;
    prev_input = 0;
    fire_prev_g = 0;
    sfx_timer = 0;
    hunt_timer = 0;
    target_vx = 1;
    bob = 0;
    dash_x = 10;
    bird_x = 110;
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
    draw_title();
    for (;;) {
        int input, fire_held, fire_edge;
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
                start_skill += 5;
                if (start_skill > 20)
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
        } else if (game_state >= 2 && game_state <= 5) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused)
                    txt2(90, 22, "PAUSA");
                else
                    redraw_state();
            } else if (!paused) {
                if (game_state == 2)
                    update_shop(input, fire_edge);
                else if (game_state == 3)
                    update_travel();
                else if (game_state == 4)
                    update_choice(input, fire_edge);
                else
                    update_hunt(input, fire_edge);
            }
        } else if (game_state == 6) {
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
        prev_input = input;
        frame_wait();
    }
    return 0;
}
