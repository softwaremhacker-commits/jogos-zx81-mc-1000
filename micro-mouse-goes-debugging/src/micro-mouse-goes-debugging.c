/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 48
 * era SPY HUNTER, mas nao se confirmou edicao ZX81 dele
 * em descricoes publicas: Spy Hunter (Bally Midway,
 * 1983) consta para arcade, ZX Spectrum 48K (U.S. Gold,
 * 1985), C64, Amstrad CPC, Atari 2600/8-bit, BBC Micro,
 * Apple II, ColecoVision, IBM PC e NES, sem ZX81 nas
 * listas de plataformas. Por isso esta conversao e de
 * outro classico ZX81 confirmado e ainda nao convertido
 * no conjunto (conferido contra os slugs do repositorio
 * e as pastas da sequencia 48, sem repetir os 188
 * anteriores nem os outros pedidos da sequencia 48 --
 * Zaxxon, Congo Bongo e Tapper): MICRO MOUSE GOES
 * DE-BUGGING.
 *
 * MICRO MOUSE GOES DE-BUGGING ZX81 -> CCE MC-1000
 * -----------------------------------------------
 * Edicao ZX81 16K confirmada em descricoes publicas
 * (MC Lothlorien; resenha na Sinclair User de novembro
 * de 1984, na secao do ZX81, 16K): o rato vive dentro
 * do computador; linhas de BASIC tem letras faltando
 * piscando; e preciso ir a um dos quatro depositos nos
 * cantos da tela, pegar as letras e repor no programa;
 * os bugs carregam mais letras e perseguem o rato, cuja
 * defesa e uma lata de data-kill; se o programa ficar
 * corrompido demais, o sistema cai. Recriacao original,
 * escrita do zero em C (z88dk, +mc1000). Nenhuma ROM foi
 * baixada e nenhum codigo, texto, desenho ou som de
 * edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 48 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (celulas do
 * rato, dos bugs e das falhas piscando), quem comeca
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
 * Micro Mouse Goes De-bugging: o rato vive dentro do
 * computador; linhas de BASIC tem letras faltando
 * (piscando); buscar a letra num dos quatro depositos
 * dos cantos e leva-la ate a falha repara a linha; os
 * bugs roubam mais letras e perseguem o rato (a defesa
 * e a lata de data-kill, o spray); se o programa ficar
 * corrompido demais, o sistema cai (crash). Reparar
 * todas as falhas avanca de nivel; salvar os 5 niveis
 * vence. D no titulo escolhe a dificuldade de 0 a 20,
 * de 5 em 5 (adaptacao: mais bugs e mais rapidos). */
#if defined(SG6)
#define C_CODE 1
#define C_GAP  3
#define C_MOUSE 1
#define C_BUG  3
#define C_BIN  0
#define C_PANEL 4
#define C_PTXT 1
#define C_EYE  4
#elif defined(MONO)
#define C_CODE 0
#define C_GAP  0
#define C_MOUSE 0
#define C_BUG  0
#define C_BIN  0
#define C_PANEL 0
#define C_PTXT 1
#define C_EYE  1
#else
#define C_CODE 1
#define C_GAP  3
#define C_MOUSE 1
#define C_BUG  3
#define C_BIN  0
#define C_PANEL 3
#define C_PTXT 1
#define C_EYE  2
#endif

#define COLS 14
#define ROWS 11
#define CELL_W 8
#define CELL_H 12
#define ARENA_X 8
#define ARENA_Y 24
#define MAX_BUGS 6
#define MAX_GAPS_CRASH 18
#define LAST_LEVEL 5

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int level, lives, gaps, carrying, spray_charges;
int player_cx, player_cy, bug_count, repairs, stolen, kills;
int won, paused, frame_no, invuln_timer, crash_flag;
static int prev_input, fire_prev_g, sfx_timer;
static int move_timer, bug_timer, steal_timer, flash_phase;
static int msg_timer, spray_flash;
static unsigned int rng_state;
static char msg[32];
static char msg_short[16];
/* celulas de codigo: 0 intacta, 1 faltando (so linhas pares) */
unsigned char cell_gap[ROWS][COLS];
int bug_cx[MAX_BUGS], bug_cy[MAX_BUGS], bug_alive[MAX_BUGS];
int bug_respawn[MAX_BUGS];

static const char *code_lines[5] = {
    "10LET A=0     ",
    "20FOR I=1TO9  ",
    "30PRINT A+I   ",
    "40NEXT I      ",
    "50GOTO 20     "
};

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

static void set_msg(const char *s, const char *curto)
{
    scopy(msg, s);
    scopy(msg_short, curto);
    msg_timer = 150;
}

static int is_code_row(int cy)
{
    if (cy == 1 || cy == 3 || cy == 5 || cy == 7 || cy == 9)
        return 1;
    return 0;
}

static char code_char(int cx, int cy)
{
    return code_lines[(cy - 1) / 2][cx];
}

static int is_bin(int cx, int cy)
{
    if (cy == 0 && cx == 0) return 1;
    if (cy == 0 && cx == COLS - 1) return 1;
    if (cy == ROWS - 1 && cx == 0) return 1;
    if (cy == ROWS - 1 && cx == COLS - 1) return 1;
    return 0;
}

static void draw_glyph_at(int cx, int cy, char ch,
                          unsigned char c)
{
    char buf[2];
    buf[0] = ch;
    buf[1] = 0;
#ifdef SG6
    mini_text(ARENA_X / 2 + cx * 4, ARENA_Y / 4 + cy * 3, buf, c);
#else
    draw_text_xy(ARENA_X + cx * CELL_W + 2,
                 ARENA_Y + cy * CELL_H + 3, buf, c, 1);
#endif
}

static void draw_cell(int cx, int cy)
{
    int x = ARENA_X + cx * CELL_W;
    int y = ARENA_Y + cy * CELL_H;
    rect(x, y, CELL_W, CELL_H, C_BG);
    if (is_bin(cx, cy)) {
        rect(x, y + 1, CELL_W, 2, C_BIN);
        rect(x, y + CELL_H - 3, CELL_W, 2, C_BIN);
        rect(x, y + 1, 2, CELL_H - 2, C_BIN);
        rect(x + CELL_W - 2, y + 1, 2, CELL_H - 2, C_BIN);
        draw_glyph_at(cx, cy, 'A', C_BIN);
        return;
    }
    if (is_code_row(cy)) {
        char ch = code_char(cx, cy);
        if (ch != ' ') {
            if (cell_gap[cy][cx]) {
                if (flash_phase)
                    rect(x + 1, y + 2, CELL_W - 2, CELL_H - 4,
                         C_GAP);
                else
                    draw_glyph_at(cx, cy, '?', C_GAP);
            } else {
                draw_glyph_at(cx, cy, ch, C_CODE);
            }
        }
    }
}

static void draw_mouse_at(int cx, int cy)
{
    int x = ARENA_X + cx * CELL_W;
    int y = ARENA_Y + cy * CELL_H;
    rect(x + 1, y + 4, 6, 5, C_MOUSE);        /* corpo */
    rect(x + 1, y + 1, 2, 3, C_MOUSE);        /* orelha */
    rect(x + 5, y + 1, 2, 3, C_MOUSE);        /* orelha */
    rect(x + 5, y + 5, 1, 1, C_EYE);          /* olho */
    rect(x, y + 8, 2, 1, C_GAP);              /* rabo */
    if (carrying)
        draw_glyph_at(cx, cy, 'A', C_GAP);
}

static void draw_bug_at(int cx, int cy)
{
    int x = ARENA_X + cx * CELL_W;
    int y = ARENA_Y + cy * CELL_H;
    rect(x + 2, y + 3, 4, 6, C_BUG);          /* corpo */
    rect(x + 3, y + 1, 2, 2, C_BUG);          /* cabeca */
    rect(x, y + 4, 2, 1, C_BUG);              /* pernas */
    rect(x + 6, y + 4, 2, 1, C_BUG);
    rect(x, y + 7, 2, 1, C_BUG);
    rect(x + 6, y + 7, 2, 1, C_BUG);
    rect(x + 3, y + 4, 1, 1, C_EYE);
    rect(x + 5, y + 4, 1, 1, C_EYE);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < bug_count; i++)
        if (bug_alive[i])
            draw_bug_at(bug_cx[i], bug_cy[i]);
    if (invuln_timer == 0 || (frame_no & 4) == 0)
        draw_mouse_at(player_cx, player_cy);
}

static void draw_hud(void)
{
    char buf[32];
    char num[10];
    rect(0, 160, 128, 32, C_PANEL);
#ifdef SG6
    num_buf(buf, "PTS", (int)score, " VID");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " NV"); num_to_str(num, level); scat(buf, num);
    mini_centered(40, buf);
    num_buf(buf, "FALTAM", gaps, " SPRAY");
    num_to_str(num, spray_charges); scat(buf, num);
    if (carrying) scat(buf, " LETRA");
    mini_centered(44, buf);
#else
    num_buf(buf, "PONTOS ", (int)score, "  VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " NIVEL "); num_to_str(num, level); scat(buf, num);
    draw_text_xy((128 - slen(buf) * 4) / 2, 164, buf, C_PTXT, 1);
    num_buf(buf, "FALTAM ", gaps, "  SPRAY ");
    num_to_str(num, spray_charges); scat(buf, num);
    if (carrying)
        scat(buf, "  COM LETRA");
    draw_text_xy((128 - slen(buf) * 4) / 2, 176, buf, C_PTXT, 1);
#endif
}

static void draw_msg(void)
{
    rect(0, 0, 128, 16, C_BG);
    if (msg_timer > 0)
        txt3(4, 0, msg, msg_short);
    else if (carrying)
        txt3(4, 0, "LEVE A LETRA A FALHA", "LEVE A LETRA");
    else
        txt3(4, 0, "PEGUE LETRA NO DEPOSITO", "PEGUE LETRA");
}

static void draw_scene(void)
{
    int cx, cy;
    clear_screen();
    rect(ARENA_X - 4, ARENA_Y - 4, COLS * CELL_W + 8,
         ROWS * CELL_H + 8, C_BG);
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    draw_entities();
    draw_hud();
    draw_msg();
}

/* ---------------- telas de texto -------------------------------- */

static void draw_footer(const char *s, const char *curto)
{
#ifdef SG6
    rect(0, 178, 128, 14, C_BG);
    mini_centered(44, curto);
    (void)s;
#else
    draw_small_centered(182, s);
    (void)curto;
#endif
}

static void draw_title_scene(void)
{
    int cx;
    rect(8, 118, 112, 30, C_BG);
    for (cx = 0; cx < COLS; cx++) {
        int cy = 8;
        char ch = code_lines[1][cx];
        if (ch != ' ')
            draw_glyph_at(cx, cy, ch, C_CODE);
    }
    draw_mouse_at(3, 9);
    draw_bug_at(10, 9);
    rect(8, 144, 112, 3, C_BIN);
}

static void draw_title(void)
{
    char buf[32];
    clear_screen();
    big_title("MICRO");
#ifdef SG6
    mini_centered(5, "MOUSE");
#else
    draw_line(1, "MOUSE", C_TXT);
#endif
    txt3(38, 9, "GOES DE-BUGGING", "DE-BUGGING");
    txt3(50, 13, "REPARE O PROGRAMA", "REPARE");
    num_buf(buf, "NIVEL ", start_skill, " - D MUDA");
    txt2(62, 17, buf);
    txt3(74, 21, "M COMECA NO TECLADO", "M TECLADO");
    txt3(84, 25, "FOGO COMECA NO JOYSTICK", "FOGO JOYSTICK");
#ifndef SG6
    txt2(96, 30, "H AJUDA");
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
    txt3(40, 8, "LETRA FALTANDO PISCA", "FALHA PISCA");
    txt3(56, 12, "PEGUE LETRA NO CANTO", "LETRA NO CANTO");
    txt3(72, 16, "LEVE A LETRA A FALHA", "LEVE A FALHA");
    txt3(88, 20, "BUGS ROUBAM LETRAS", "BUGS ROUBAM");
    txt3(104, 24, "FOGO USA O SPRAY", "FOGO SPRAY");
    txt3(120, 28, "MUITA FALHA - CRASH", "CRASH");
    txt3(136, 32, "SALVE OS 5 NIVEIS", "5 NIVEIS");
    txt3(156, 38, "ENTER PAUSA X TITULO", "ENTER PAUSA X SAI");
}

/* ---------------- jogo ------------------------------------------ */

static void place_gaps(int n)
{
    int placed = 0;
    int guard = 0;
    while (placed < n && guard < 500) {
        int cy = 1 + (int)(rnd() % 5) * 2;
        int cx = (int)(rnd() % COLS);
        guard++;
        if (code_char(cx, cy) == ' ')
            continue;
        if (cell_gap[cy][cx])
            continue;
        cell_gap[cy][cx] = 1;
        placed++;
    }
    gaps = placed;
}

static void setup_level(void)
{
    int cx, cy, i;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            cell_gap[cy][cx] = 0;
    place_gaps(5 + level + skill / 5);
    carrying = 0;
    spray_charges = 5;
    player_cx = COLS / 2;
    player_cy = ROWS - 1;
    invuln_timer = 60;
    bug_count = 2 + level + skill / 10;
    if (bug_count > MAX_BUGS)
        bug_count = MAX_BUGS;
    for (i = 0; i < MAX_BUGS; i++) {
        bug_alive[i] = 0;
        bug_respawn[i] = 0;
        bug_cx[i] = (i & 1) ? COLS - 2 : 1;
        bug_cy[i] = 0;
    }
    for (i = 0; i < bug_count; i++) {
        bug_alive[i] = 1;
        bug_cx[i] = 1 + (int)(rnd() % (COLS - 2));
        bug_cy[i] = (i & 1) ? 0 : 2;
    }
    move_timer = 0;
    bug_timer = 0;
    steal_timer = 0;
    flash_phase = 1;
    draw_scene();
}

static void start_game(void)
{
    game_state = 2;
    score = 0;
    mirror_score();
    skill = start_skill;
    level = 1;
    lives = 3;
    repairs = 0;
    stolen = 0;
    kills = 0;
    won = 0;
    crash_flag = 0;
    paused = 0;
    spray_flash = 0;
    rng_state = (unsigned int)(0xACE1U + frame_no * 257U);
    set_msg("REPARE O PROGRAMA", "REPARE");
    setup_level();
}

static void end_game(int venceu, const char *why,
                     const char *curto)
{
    char buf[32];
    game_state = 3;
    won = venceu;
    if (venceu)
        add_score(lives * 200);
    clear_screen();
    big_title(venceu ? "SALVO" : "CRASH");
    txt3(56, 12, why, curto);
    num_buf(buf, "NIVEL ", level, " DE 5");
    txt3(76, 18, buf, buf);
    num_buf(buf, "REPAROS ", repairs, "");
    txt3(92, 22, buf, buf);
    num_buf(buf, "PONTOS ", (int)score, "");
    txt3(108, 26, buf, buf);
    draw_title_scene();
    draw_footer("M/FOGO DE NOVO - X TITULO", "M DE NOVO X SAI");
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

static void lose_life(void)
{
    lives--;
    sfx_bad();
    if (lives <= 0) {
        lives = 0;
        crash_flag = 1;
        end_game(0, "OS BUGS VENCERAM", "BUGS VENCERAM");
        return;
    }
    set_msg("BUG PEGOU O RATO", "PEGARAM VOCE");
    player_cx = COLS / 2;
    player_cy = ROWS - 1;
    carrying = 0;
    invuln_timer = 90;
    draw_scene();
}

static void use_spray(void)
{
    int i, best = -1, best_d = 99;
    if (spray_charges <= 0) {
        set_msg("SPRAY VAZIO", "SEM SPRAY");
        draw_msg();
        blip(300);
        return;
    }
    spray_charges--;
    spray_flash = 6;
    for (i = 0; i < bug_count; i++) {
        int dx, dy, d;
        if (!bug_alive[i])
            continue;
        dx = bug_cx[i] - player_cx;
        if (dx < 0) dx = -dx;
        dy = bug_cy[i] - player_cy;
        if (dy < 0) dy = -dy;
        d = dx + dy;
        if (d < best_d) {
            best_d = d;
            best = i;
        }
    }
    ay_noise(8, 9);
    sfx_timer = 4;
    if (best >= 0 && best_d <= 3) {
        draw_cell(bug_cx[best], bug_cy[best]);
        bug_alive[best] = 0;
        bug_respawn[best] = 240;
        kills++;
        add_score(100);
        set_msg("BUG ELIMINADO", "BUG FORA");
    } else {
        set_msg("SPRAY NO AR", "SPRAY");
    }
    draw_hud();
    draw_msg();
    draw_entities();
}

static void check_cell_events(void)
{
    if (!carrying && is_bin(player_cx, player_cy)) {
        carrying = 1;
        add_score(5);
        set_msg("LETRA NA MAO", "LETRA OK");
        blip(128);
        draw_hud();
        draw_msg();
    }
    if (carrying && is_code_row(player_cy)
        && cell_gap[player_cy][player_cx]) {
        cell_gap[player_cy][player_cx] = 0;
        gaps--;
        repairs++;
        carrying = 0;
        add_score(50);
        set_msg("LETRA REPOSTA", "REPARADO");
        sfx_ok();
        draw_cell(player_cx, player_cy);
        draw_entities();
        draw_hud();
        draw_msg();
        if (gaps <= 0) {
            add_score(250);
            if (level >= LAST_LEVEL) {
                end_game(1, "PROGRAMA SALVO", "SALVO");
                return;
            }
            level++;
            set_msg("NIVEL SALVO", "NIVEL SALVO");
            sfx_fanfare();
            setup_level();
            draw_msg();
        }
    }
}

static void bug_step(int i)
{
    int dx = player_cx - bug_cx[i];
    int dy = player_cy - bug_cy[i];
    int nx = bug_cx[i], ny = bug_cy[i];
    int chase = (int)(rnd() % 100) < 55 + skill;
    if (chase) {
        if (dx != 0 && (dy == 0 || (rnd() & 1)))
            nx += dx > 0 ? 1 : -1;
        else if (dy != 0)
            ny += dy > 0 ? 1 : -1;
    } else {
        int dir = (int)(rnd() % 4);
        if (dir == 0) nx++;
        else if (dir == 1) nx--;
        else if (dir == 2) ny++;
        else ny--;
    }
    if (nx < 0) nx = 0;
    if (nx >= COLS) nx = COLS - 1;
    if (ny < 0) ny = 0;
    if (ny >= ROWS) ny = ROWS - 1;
    if (nx == bug_cx[i] && ny == bug_cy[i])
        return;
    draw_cell(bug_cx[i], bug_cy[i]);
    if (bug_cx[i] == player_cx && bug_cy[i] == player_cy)
        draw_mouse_at(player_cx, player_cy);
    bug_cx[i] = nx;
    bug_cy[i] = ny;
    draw_bug_at(nx, ny);
}

static void update_game(int input, int fire_edge)
{
    int i, old_msg_timer;
    old_msg_timer = msg_timer;
    if (msg_timer > 0)
        msg_timer--;
    if (invuln_timer > 0)
        invuln_timer--;
    if (spray_flash > 0) {
        spray_flash--;
        if (spray_flash == 0)
            draw_scene();
    }

    if (fire_edge)
        use_spray();
    if (game_state != 2)
        return;

    /* rato: uma celula a cada 5 quadros */
    move_timer++;
    if (move_timer >= 5) {
        int nx = player_cx, ny = player_cy;
        move_timer = 0;
        if (input & MOVE_LEFT) nx--;
        else if (input & MOVE_RIGHT) nx++;
        else if (input & MOVE_UP) ny--;
        else if (input & MOVE_DOWN) ny++;
        if (nx < 0) nx = 0;
        if (nx >= COLS) nx = COLS - 1;
        if (ny < 0) ny = 0;
        if (ny >= ROWS) ny = ROWS - 1;
        if (nx != player_cx || ny != player_cy) {
            draw_cell(player_cx, player_cy);
            player_cx = nx;
            player_cy = ny;
            draw_mouse_at(player_cx, player_cy);
            check_cell_events();
            if (game_state != 2)
                return;
        }
    }

    /* bugs andam mais devagar que o rato */
    bug_timer++;
    if (bug_timer >= 11 - level - skill / 10) {
        bug_timer = 0;
        for (i = 0; i < bug_count; i++) {
            if (bug_alive[i]) {
                bug_step(i);
            } else if (bug_respawn[i] > 0) {
                bug_respawn[i] -= 10;
                if (bug_respawn[i] <= 0) {
                    bug_alive[i] = 1;
                    bug_cx[i] = (rnd() & 1) ? 0 : COLS - 1;
                    bug_cy[i] = 0;
                    draw_bug_at(bug_cx[i], bug_cy[i]);
                }
            }
        }
        draw_mouse_at(player_cx, player_cy);
    }

    /* bug rouba letra de onde esta */
    steal_timer++;
    if (steal_timer >= 150 - skill * 2) {
        steal_timer = 0;
        for (i = 0; i < bug_count; i++) {
            if (bug_alive[i] && is_code_row(bug_cy[i])
                && code_char(bug_cx[i], bug_cy[i]) != ' '
                && !cell_gap[bug_cy[i]][bug_cx[i]]) {
                cell_gap[bug_cy[i]][bug_cx[i]] = 1;
                gaps++;
                stolen++;
                set_msg("BUG ROUBOU LETRA", "ROUBARAM");
                blip(240);
                draw_msg();
                draw_hud();
                break;
            }
        }
        if (gaps >= MAX_GAPS_CRASH) {
            crash_flag = 1;
            end_game(0, "SISTEMA CORROMPIDO", "CRASH");
            return;
        }
    }

    /* falhas piscam */
    if ((frame_no % 15) == 0) {
        int cx, cy;
        flash_phase = flash_phase ? 0 : 1;
        for (cy = 1; cy < ROWS; cy += 2)
            for (cx = 0; cx < COLS; cx++)
                if (cell_gap[cy][cx]
                    && !(cx == player_cx && cy == player_cy))
                    draw_cell(cx, cy);
        draw_entities();
    }

    /* contato com bug */
    if (invuln_timer == 0) {
        for (i = 0; i < bug_count; i++) {
            if (bug_alive[i] && bug_cx[i] == player_cx
                && bug_cy[i] == player_cy) {
                lose_life();
                return;
            }
        }
    }

    if (old_msg_timer > 0 && msg_timer == 0)
        draw_msg();
    if ((frame_no % 30) == 0)
        draw_hud();
}

static void redraw_state(void)
{
    if (game_state == 2)
        draw_scene();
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
    level = 1;
    lives = 3;
    gaps = 0;
    carrying = 0;
    spray_charges = 5;
    player_cx = COLS / 2;
    player_cy = ROWS - 1;
    bug_count = 0;
    repairs = 0;
    stolen = 0;
    kills = 0;
    won = 0;
    paused = 0;
    frame_no = 0;
    invuln_timer = 0;
    crash_flag = 0;
    prev_input = 0;
    fire_prev_g = 0;
    sfx_timer = 0;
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
        } else if (game_state == 2) {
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
                update_game(input, fire_edge);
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
        prev_input = input;
        frame_wait();
    }
    return 0;
}
