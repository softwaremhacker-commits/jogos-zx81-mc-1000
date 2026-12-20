/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 51
 * era HYPER SPORTS, mas nao se confirmou edicao ZX81
 * dele em descricoes publicas: Hyper Sports (Konami,
 * 1984) consta para arcade, Amstrad CPC, BBC Micro,
 * Commodore 64, MSX, ZX Spectrum e SG-1000, sem ZX81
 * nas listas de plataformas. Por isso esta conversao
 * e de outro classico ZX81 confirmado e ainda nao
 * convertido no conjunto (conferido contra os slugs
 * do repositorio e as pastas da sequencia 51, sem
 * repetir os 200 anteriores nem os outros pedidos da
 * sequencia 51 -- Daley Thompson's Decathlon, Track
 * & Field e Combat School): ASTRAL CONVOY.
 *
 * ASTRAL CONVOY ZX81 -> CCE MC-1000
 * ---------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Astral Convoy (Vortex Software, 1982), de Costa
 * Panayi, para o ZX81 de 16K; a versao atualizada
 * para o ZX Spectrum chamou-se Cosmos. O comboio
 * fica no setor central de uma area de 3x3 setores,
 * a tela mostra um setor por vez e e preciso rolar
 * a mira entre os setores e disparar os lasers para
 * proteger os cargueiros de alienigenas, asteroides
 * e minas. Recriacao original, escrita do zero em C
 * (z88dk, +mc1000). Nenhuma ROM foi baixada e nenhum
 * codigo, texto, desenho ou som de edicao alguma foi
 * copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 51 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (celulas da
 * mira, dos alienigenas, asteroides e minas), quem
 * comeca escolhe teclado/joystick (Q e baixo do
 * joystick 1). Tres versoes: CG6 colorida (128x192,
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48,
 * $80=$60; A/S global, sem misturar texto com blocos,
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS abaixo de $4000 (16 KB). Sem soma de
 * comparacoes booleanas.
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


/* ---------------- o jogo ----------------------------------------
 * ASTRAL CONVOY: o comboio fica no setor central de uma
 * area de espaco de 3x3 setores e a tela de visao mostra
 * um setor por vez; voce rola a mira entre os setores e
 * dispara os lasers para proteger os cargueiros de naves
 * alienigenas, chuvas de asteroides e minas espaciais
 * (descricoes publicas do original ZX81 e da sua versao
 * atualizada Cosmos). Nesta conversao: 4 cargueiros,
 * 5 ondas, cota de alienigenas por onda; perder todos os
 * cargueiros encerra o jogo. D no titulo escolhe a
 * dificuldade de 0 a 20, de 5 em 5 (adaptacao declarada). */
#if defined(SG6)
#define C_FRAME  2
#define C_SKY    4
#define C_CARGO  1
#define C_ALIEN  3
#define C_AST    0
#define C_MINE   3
#define C_SIGHT  1
#define C_STAR   1
#define C_PANEL  4
#define C_PTXT   1
#define C_EYE    4
#elif defined(MONO)
#define C_FRAME  0
#define C_SKY    1
#define C_CARGO  0
#define C_ALIEN  0
#define C_AST    0
#define C_MINE   0
#define C_SIGHT  0
#define C_STAR   0
#define C_PANEL  0
#define C_PTXT   1
#define C_EYE    1
#else
#define C_FRAME  0
#define C_SKY    2
#define C_CARGO  0
#define C_ALIEN  3
#define C_AST    1
#define C_MINE   3
#define C_SIGHT  1
#define C_STAR   1
#define C_PANEL  3
#define C_PTXT   1
#define C_EYE    2
#endif

#define COLS 14
#define ROWS 11
#define CELL_W 8
#define CELL_H 12
#define ARENA_X 8
#define ARENA_Y 24
#define IW 12                   /* interior do setor */
#define IH 9
#define N_ALIEN 8
#define N_AST 4
#define N_MINE 4
#define N_CARGO 4
#define LAST_LEVEL 5

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int level, lives, kills, quota, resolved, spawned;
int player_cx, player_cy;       /* mira, celula local do setor */
int sector_x, sector_y;
int shots, hits, cargo_alive, aliens_active;
int won, paused, frame_no, invuln_timer;
static int prev_input, fire_prev_g, sfx_timer;
static int move_timer, alien_timer, ast_timer, spawn_timer;
static int flash_phase, laser_timer, laser_cx, laser_cy;
static int laser_sx, laser_sy, cool_timer;
static int msg_timer;
static unsigned int rng_state;
static char msg[32];
static char msg_short[16];
int alien_cx[N_ALIEN], alien_cy[N_ALIEN], alien_on[N_ALIEN];
int ast_cx[N_AST], ast_cy[N_AST], ast_on[N_AST];
static int ast_vx[N_AST], ast_vy[N_AST];
int mine_cx[N_MINE], mine_cy[N_MINE], mine_on[N_MINE];
int cargo_on[N_CARGO];

static const unsigned char cargo_local[N_CARGO][2] = {
    {5,4},{8,4},{5,6},{8,6}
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

static int sight_wx(void) { return sector_x * IW + player_cx - 1; }
static int sight_wy(void) { return sector_y * IH + player_cy - 1; }
static int cargo_wx(int i) { return IW + cargo_local[i][0] - 1; }
static int cargo_wy(int i) { return IH + cargo_local[i][1] - 1; }

static int in_sector(int wx, int wy)
{
    if (wx < sector_x * IW || wx >= sector_x * IW + IW)
        return 0;
    if (wy < sector_y * IH || wy >= sector_y * IH + IH)
        return 0;
    return 1;
}

static void draw_cargo_at(int cx, int cy)
{
    int x = ARENA_X + cx * CELL_W;
    int y = ARENA_Y + cy * CELL_H;
    rect(x + 1, y + 5, 6, 4, C_CARGO);        /* casco */
    rect(x + 2, y + 2, 4, 3, C_SIGHT);        /* conteiner */
    rect(x + 3, y + 9, 2, 2, C_ALIEN);        /* motor */
    rect(x, y + 4, 1, 3, C_CARGO);
    rect(x + 7, y + 4, 1, 3, C_CARGO);
}

static void draw_alien_at(int cx, int cy)
{
    int x = ARENA_X + cx * CELL_W;
    int y = ARENA_Y + cy * CELL_H;
    rect(x + 2, y + 2, 4, 3, C_ALIEN);        /* cupula */
    rect(x, y + 5, 8, 3, C_ALIEN);            /* disco */
    rect(x + 1, y + 8, 2, 2, C_SIGHT);        /* luzes */
    rect(x + 5, y + 8, 2, 2, C_SIGHT);
    rect(x + 3, y + 3, 2, 1, C_EYE);
}

static void draw_ast_at(int cx, int cy)
{
    int x = ARENA_X + cx * CELL_W;
    int y = ARENA_Y + cy * CELL_H;
    rect(x + 2, y + 2, 4, 3, C_AST);
    rect(x + 1, y + 5, 6, 4, C_AST);
    rect(x + 3, y + 6, 2, 2, C_EYE);
}

static void draw_mine_at(int cx, int cy)
{
    int x = ARENA_X + cx * CELL_W;
    int y = ARENA_Y + cy * CELL_H;
    rect(x + 3, y + 1, 2, 10, C_MINE);
    rect(x + 1, y + 5, 6, 2, C_MINE);
    rect(x + 2, y + 4, 4, 4, C_MINE);
    if (flash_phase)
        rect(x + 3, y + 5, 2, 2, C_SIGHT);
}

static void draw_crosshair(void)
{
    int x = ARENA_X + player_cx * CELL_W;
    int y = ARENA_Y + player_cy * CELL_H;
    rect(x, y, 3, 1, C_SIGHT);
    rect(x, y, 1, 3, C_SIGHT);
    rect(x + 5, y, 3, 1, C_SIGHT);
    rect(x + 7, y, 1, 3, C_SIGHT);
    rect(x, y + 11, 3, 1, C_SIGHT);
    rect(x, y + 9, 1, 3, C_SIGHT);
    rect(x + 5, y + 11, 3, 1, C_SIGHT);
    rect(x + 7, y + 9, 1, 3, C_SIGHT);
    rect(x + 3, y + 5, 2, 2, C_SIGHT);
}

static void draw_cell(int cx, int cy)
{
    int x = ARENA_X + cx * CELL_W;
    int y = ARENA_Y + cy * CELL_H;
    int i, wx, wy;
    rect(x, y, CELL_W, CELL_H, C_SKY);
    if (cx == 0 || cy == 0 || cx == COLS - 1 || cy == ROWS - 1) {
        rect(x, y, CELL_W, CELL_H, C_FRAME);
        rect(x + 3, y + 5, 2, 2, C_SKY);
        return;
    }
    wx = sector_x * IW + cx - 1;
    wy = sector_y * IH + cy - 1;
    if (((wx * 7 + wy * 13) % 11) == 0)
        rect(x + 3, y + 5, 1, 1, C_STAR);     /* estrela */
    for (i = 0; i < N_MINE; i++)
        if (mine_on[i] && mine_cx[i] == wx && mine_cy[i] == wy)
            draw_mine_at(cx, cy);
    for (i = 0; i < N_AST; i++)
        if (ast_on[i] && ast_cx[i] == wx && ast_cy[i] == wy)
            draw_ast_at(cx, cy);
    for (i = 0; i < N_ALIEN; i++)
        if (alien_on[i] && alien_cx[i] == wx && alien_cy[i] == wy)
            draw_alien_at(cx, cy);
    for (i = 0; i < N_CARGO; i++)
        if (cargo_on[i] && cargo_wx(i) == wx && cargo_wy(i) == wy)
            draw_cargo_at(cx, cy);
}

static void draw_world_cell(int wx, int wy)
{
    if (!in_sector(wx, wy))
        return;
    draw_cell(wx - sector_x * IW + 1, wy - sector_y * IH + 1);
    if (wx == sight_wx() && wy == sight_wy())
        draw_crosshair();
}

static void draw_hud(void)
{
    char buf[32];
    char num[10];
    rect(0, 160, 128, 32, C_PANEL);
#ifdef SG6
    num_buf(buf, "PTS", (int)score, " C");
    num_to_str(num, cargo_alive); scat(buf, num);
    scat(buf, " N"); num_to_str(num, level); scat(buf, num);
    mini_centered(40, buf);
    num_buf(buf, "ALI", kills, "/");
    num_to_str(num, quota); scat(buf, num);
    scat(buf, " S");
    num_to_str(num, sector_x + 1); scat(buf, num);
    scat(buf, "-");
    num_to_str(num, sector_y + 1); scat(buf, num);
    mini_centered(44, buf);
#else
    num_buf(buf, "PTS ", (int)score, " CARGA ");
    num_to_str(num, cargo_alive); scat(buf, num);
    draw_text_xy((128 - slen(buf) * 4) / 2, 164, buf, C_PTXT, 1);
    num_buf(buf, "ALIENS ", kills, "/");
    num_to_str(num, quota); scat(buf, num);
    scat(buf, " SETOR ");
    num_to_str(num, sector_x + 1); scat(buf, num);
    scat(buf, "-");
    num_to_str(num, sector_y + 1); scat(buf, num);
    draw_text_xy((128 - slen(buf) * 4) / 2, 176, buf, C_PTXT, 1);
#endif
}

static void draw_msg(void)
{
    rect(0, 0, 128, 16, C_SKY);
    if (msg_timer > 0)
        txt3(4, 0, msg, msg_short);
    else
        txt3(4, 0, "PROTEJA O COMBOIO", "PROTEJA ELE");
}

static void draw_scene(void)
{
    int cx, cy;
    clear_screen();
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    draw_crosshair();
    draw_hud();
    draw_msg();
}

/* dois feixes verticais da base ate a mira */
static void draw_laser(int apagar)
{
    int x, y, cy;
    if (laser_sx != sector_x || laser_sy != sector_y)
        return;
    x = ARENA_X + laser_cx * CELL_W;
    y = ARENA_Y + laser_cy * CELL_H + 12;
    if (apagar) {
        for (cy = laser_cy; cy < ROWS - 1; cy++)
            draw_cell(laser_cx, cy);
        draw_crosshair();
    } else {
        rect(x + 1, y, 2, 158 - y, C_SIGHT);
        rect(x + 5, y, 2, 158 - y, C_SIGHT);
    }
}

/* ---------------- telas de texto -------------------------------- */

static void draw_title_scene(void)
{
    rect(8, 118, 112, 30, C_SKY);
    rect(8, 118, 112, 3, C_FRAME);
    rect(8, 145, 112, 3, C_FRAME);
    rect(8, 118, 3, 30, C_FRAME);
    rect(117, 118, 3, 30, C_FRAME);
    draw_cargo_at(4, 9);
    draw_cargo_at(7, 9);
    draw_alien_at(11, 9);
    draw_ast_at(2, 9);
}

static void draw_title(void)
{
    char buf[32];
    clear_screen();
    big_title("ASTRAL");
#ifdef SG6
    mini_centered(5, "CONVOY");
#else
    draw_line(1, "CONVOY", C_TXT);
#endif
    txt3(38, 9, "PROTEJA O COMBOIO", "PROTEJA ELE");
    txt3(50, 13, "ALIENIGENAS E MINAS", "ALIEN E MINAS");
    num_buf(buf, "NIVEL ", start_skill, " - D MUDA");
    txt2(62, 17, buf);
    txt3(74, 21, "M COMECA NO TECLADO", "M TECLADO");
    txt3(84, 25, "FOGO COMECA NO JOYSTICK", "FOGO JOYSTICK");
#ifndef SG6
    txt2(96, 30, "H AJUDA");
#endif
    draw_title_scene();
#ifdef SG6
    rect(0, 158, 128, 34, C_SKY);
    mini_centered(40, "PREPARADO POR");
    mini_centered(44, "MARCELO C SILVA");
#elif defined(MONO)
    rect(0, 152, 128, 40, C_SKY);
    draw_text_xy(38, 162, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 172, "MARCELO COELHO SILVA", 0, 1);
#else
    rect(0, 152, 128, 40, C_SKY);
    txt2(162, 40, "PREPARADO POR");
    txt3(172, 44, "MARCELO COELHO SILVA", "MARCELO C SILVA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt3(40, 8, "COMBOIO NO CENTRO", "COMBOIO CENTRO");
    txt3(56, 12, "3X3 SETORES", "3X3 SETORES");
    txt3(72, 16, "MIRA ROLA SETORES", "MIRA ROLA");
    txt3(88, 20, "FOGO DISPARA LASER", "FOGO LASER");
    txt3(104, 24, "ALIEN VALE 100", "ALIEN 100");
    txt3(120, 28, "ASTEROIDE 50 MINA 25", "AST 50 MINA 25");
    txt3(136, 32, "VENCA AS 5 ONDAS", "5 ONDAS");
    txt3(156, 38, "ENTER PAUSA X TITULO", "ENTER PAUSA X SAI");
}

/* ---------------- jogo ------------------------------------------ */

static int count_aliens(void)
{
    int i, n = 0;
    for (i = 0; i < N_ALIEN; i++)
        if (alien_on[i])
            n++;
    aliens_active = n;
    return n;
}

static void spawn_alien_at(int wx, int wy)
{
    int i;
    for (i = 0; i < N_ALIEN; i++)
        if (!alien_on[i]) {
            alien_on[i] = 1;
            alien_cx[i] = wx;
            alien_cy[i] = wy;
            spawned++;
            count_aliens();
            draw_world_cell(wx, wy);
            return;
        }
}

static void edge_pos(int side, int *wx, int *wy)
{
    *wx = (int)(rnd() % (IW * 3));
    *wy = (int)(rnd() % (IH * 3));
    if (side == 0) *wx = 0;
    else if (side == 1) *wx = IW * 3 - 1;
    else if (side == 2) *wy = 0;
    else *wy = IH * 3 - 1;
}
static void spawn_alien_edge(void)
{
    int wx, wy;
    edge_pos((int)(rnd() % 4), &wx, &wy);
    spawn_alien_at(wx, wy);
}
static void spawn_asteroid(void)
{
    static const signed char dir[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    int i, side;
    for (i = 0; i < N_AST; i++)
        if (!ast_on[i]) {
            side = (int)(rnd() % 4);
            ast_on[i] = 1;
            edge_pos(side, &ast_cx[i], &ast_cy[i]);
            ast_vx[i] = dir[side][0];
            ast_vy[i] = dir[side][1];
            draw_world_cell(ast_cx[i], ast_cy[i]);
            return;
        }
}

static void setup_level(void)
{
    int i;
    kills = 0;
    resolved = 0;
    spawned = 0;
    quota = 6 + level * 2;
    sector_x = 1;
    sector_y = 1;
    player_cx = 6;
    player_cy = 5;
    for (i = 0; i < N_ALIEN; i++)
        alien_on[i] = 0;
    for (i = 0; i < N_AST; i++)
        ast_on[i] = 0;
    for (i = 0; i < N_MINE; i++) {
        mine_on[i] = 1;
        /* minas fora do setor central */
        mine_cx[i] = (int)(rnd() % (IW * 3));
        mine_cy[i] = (i & 1) ? (int)(rnd() % IH)
                             : IH * 2 + (int)(rnd() % IH);
    }
    move_timer = 0;
    alien_timer = 0;
    ast_timer = 0;
    spawn_timer = 120;
    cool_timer = 0;
    laser_timer = 0;
    invuln_timer = 150;
    count_aliens();
    /* primeiros alienigenas ja na borda do setor central */
    spawn_alien_at(IW, IH + 4);
    spawn_alien_at(IW * 2 - 1, IH + 4);
    spawn_alien_at(IW + 5, IH);
    ast_on[0] = 1;
    ast_cx[0] = IW + 1;
    ast_cy[0] = IH + 1;
    ast_vx[0] = 1;
    ast_vy[0] = 1;
}

static void start_game(void)
{
    int i;
    score = 0;
    mirror_score();
    skill = start_skill;
    level = 1;
    lives = N_CARGO;
    cargo_alive = N_CARGO;
    shots = 0;
    hits = 0;
    won = 0;
    paused = 0;
    for (i = 0; i < N_CARGO; i++)
        cargo_on[i] = 1;
    setup_level();
    game_state = 2;
    set_msg("PROTEJA O COMBOIO", "PROTEJA ELE");
    draw_scene();
}

static void end_game(int venceu, const char *why,
                     const char *curto)
{
    char buf[32];
    won = venceu;
    game_state = 3;
    clear_screen();
    draw_line(0, venceu ? "VENCEU" : "FIM DE JOGO", C_TXT);
    txt3(44, 10, why, curto);
    num_buf(buf, "PTS ", (int)score, "");
    txt2(64, 16, buf);
    num_buf(buf, "ALIENS ", kills, " ONDA ");
    {
        char num[10];
        num_to_str(num, level);
        scat(buf, num);
    }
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

static void level_done(void)
{
    add_score(200);
    if (level >= LAST_LEVEL) {
        add_score(cargo_alive * 50);
        end_game(1, "COMBOIO A SALVO", "COMBOIO SALVO");
        return;
    }
    level++;
    if (cargo_alive < N_CARGO) {
        int i;
        for (i = 0; i < N_CARGO; i++)
            if (!cargo_on[i]) {
                cargo_on[i] = 1;
                cargo_alive++;
                lives = cargo_alive;
                break;
            }
    }
    setup_level();
    set_msg("ONDA COMPLETA", "ONDA OK");
    sfx_ok();
    draw_scene();
}

static void cargo_hit(int ci)
{
    if (!cargo_on[ci] || invuln_timer > 0)
        return;
    cargo_on[ci] = 0;
    cargo_alive--;
    lives = cargo_alive;
    invuln_timer = 120;
    draw_world_cell(cargo_wx(ci), cargo_wy(ci));
    draw_hud();
    if (cargo_alive <= 0) {
        end_game(0, "COMBOIO CAIU", "COMBOIO CAIU");
        return;
    }
    set_msg("CARGA PERDIDA", "CARGA CAIU");
    draw_msg();
    sfx_bad();
}

static int cargo_at(int wx, int wy)
{
    int j;
    for (j = 0; j < N_CARGO; j++)
        if (cargo_on[j] && cargo_wx(j) == wx && cargo_wy(j) == wy)
            return j;
    return -1;
}

static void fire_lasers(void)
{
    int i, wx, wy, acertou;
    if (cool_timer > 0)
        return;
    cool_timer = 6;
    shots++;
    wx = sight_wx();
    wy = sight_wy();
    laser_cx = player_cx;
    laser_cy = player_cy;
    laser_sx = sector_x;
    laser_sy = sector_y;
    laser_timer = 5;
    draw_laser(0);
    acertou = 0;
    for (i = 0; i < N_ALIEN; i++)
        if (alien_on[i] && alien_cx[i] == wx && alien_cy[i] == wy) {
            alien_on[i] = 0;
            kills++;
            resolved++;
            hits++;
            acertou = 1;
            add_score(100);
            count_aliens();
            set_msg("ALIEN DESTRUIDO", "ALIEN CAIU");
            break;
        }
    if (!acertou)
        for (i = 0; i < N_AST; i++)
            if (ast_on[i] && ast_cx[i] == wx && ast_cy[i] == wy) {
                ast_on[i] = 0;
                hits++;
                acertou = 1;
                add_score(50);
                set_msg("ASTEROIDE CAIU", "AST CAIU");
                break;
            }
    if (!acertou)
        for (i = 0; i < N_MINE; i++)
            if (mine_on[i] && mine_cx[i] == wx && mine_cy[i] == wy) {
                mine_on[i] = 0;
                hits++;
                acertou = 1;
                add_score(25);
                set_msg("MINA DESTRUIDA", "MINA CAIU");
                break;
            }
    if (acertou) {
        ay_noise(10, 8);
        blip(96);
        draw_cell(player_cx, player_cy);
        draw_crosshair();
        draw_hud();
        draw_msg();
        if (resolved >= quota)
            level_done();
    } else {
        blip(320);
    }
}

static void aliens_step(void)
{
    int i, j;
    for (i = 0; i < N_ALIEN; i++) {
        int ox, oy, tx, ty, dx, dy, bestd;
        if (!alien_on[i])
            continue;
        ox = alien_cx[i];
        oy = alien_cy[i];
        tx = IW + 5;
        ty = IH + 4;
        bestd = 999;
        for (j = 0; j < N_CARGO; j++)
            if (cargo_on[j]) {
                dx = cargo_wx(j) - ox;
                dy = cargo_wy(j) - oy;
                if (dx < 0) dx = -dx;
                if (dy < 0) dy = -dy;
                if (dx + dy < bestd) {
                    bestd = dx + dy;
                    tx = cargo_wx(j);
                    ty = cargo_wy(j);
                }
            }
        dx = tx - ox;
        dy = ty - oy;
        if (dx != 0 && dy != 0) {
            if ((rnd() & 1) == 0)
                dy = 0;
            else
                dx = 0;
        }
        if (dx > 0) alien_cx[i]++;
        else if (dx < 0) alien_cx[i]--;
        else if (dy > 0) alien_cy[i]++;
        else if (dy < 0) alien_cy[i]--;
        draw_world_cell(ox, oy);
        draw_world_cell(alien_cx[i], alien_cy[i]);
        j = cargo_at(alien_cx[i], alien_cy[i]);
        if (j >= 0 && invuln_timer == 0) {
            alien_on[i] = 0;
            resolved++;
            count_aliens();
            cargo_hit(j);
            draw_world_cell(alien_cx[i], alien_cy[i]);
            if (game_state != 2)
                return;
            if (resolved >= quota) {
                level_done();
                return;
            }
        }
    }
}

static void asteroids_step(void)
{
    int i;
    for (i = 0; i < N_AST; i++) {
        int ox, oy;
        if (!ast_on[i])
            continue;
        ox = ast_cx[i];
        oy = ast_cy[i];
        ast_cx[i] += ast_vx[i];
        ast_cy[i] += ast_vy[i];
        if (ast_cx[i] < 0 || ast_cx[i] >= IW * 3
            || ast_cy[i] < 0 || ast_cy[i] >= IH * 3) {
            ast_on[i] = 0;
            draw_world_cell(ox, oy);
            continue;
        }
        draw_world_cell(ox, oy);
        draw_world_cell(ast_cx[i], ast_cy[i]);
        {
            int j = cargo_at(ast_cx[i], ast_cy[i]);
            if (j >= 0 && invuln_timer == 0) {
                ast_on[i] = 0;
                cargo_hit(j);
                draw_world_cell(ast_cx[i], ast_cy[i]);
                if (game_state != 2)
                    return;
            }
        }
    }
}

static void update_game(int input, int fire_held)
{
    int interval, cap;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            draw_msg();
    }
    if (invuln_timer > 0)
        invuln_timer--;
    if (cool_timer > 0)
        cool_timer--;
    if (laser_timer > 0) {
        laser_timer--;
        if (laser_timer == 0)
            draw_laser(1);
    }
    if ((frame_no % 15) == 0) {
        int i;
        flash_phase = flash_phase ? 0 : 1;
        for (i = 0; i < N_MINE; i++)
            if (mine_on[i])
                draw_world_cell(mine_cx[i], mine_cy[i]);
    }
    if (fire_held)
        fire_lasers();
    if (game_state != 2)
        return;
    if (move_timer > 0)
        move_timer--;
    if (move_timer == 0 && input != 0) {
        int nx = player_cx, ny = player_cy;
        int rolou = 0;
        if (input & MOVE_LEFT) nx--;
        else if (input & MOVE_RIGHT) nx++;
        else if (input & MOVE_UP) ny--;
        else if (input & MOVE_DOWN) ny++;
        if (nx < 1 && sector_x > 0) {
            sector_x--;
            nx = COLS - 2;
            rolou = 1;
        } else if (nx > COLS - 2 && sector_x < 2) {
            sector_x++;
            nx = 1;
            rolou = 1;
        } else if (ny < 1 && sector_y > 0) {
            sector_y--;
            ny = ROWS - 2;
            rolou = 1;
        } else if (ny > ROWS - 2 && sector_y < 2) {
            sector_y++;
            ny = 1;
            rolou = 1;
        }
        if (nx >= 1 && nx <= COLS - 2 && ny >= 1 && ny <= ROWS - 2
            && (nx != player_cx || ny != player_cy || rolou)) {
            int ox = player_cx, oy = player_cy;
            player_cx = nx;
            player_cy = ny;
            move_timer = 3;
            if (rolou) {
                laser_timer = 0;
                set_msg("NOVO SETOR", "SETOR");
                draw_scene();
            } else {
                draw_cell(ox, oy);
                draw_cell(player_cx, player_cy);
                draw_crosshair();
            }
        }
    }
    /* novos alienigenas ate completar a cota da onda */
    cap = 2 + level + skill / 10;
    if (cap > N_ALIEN)
        cap = N_ALIEN;
    if (spawned < quota && count_aliens() < cap) {
        spawn_timer--;
        if (spawn_timer <= 0) {
            spawn_timer = 100 - level * 8;
            if (spawn_timer < 40)
                spawn_timer = 40;
            spawn_alien_edge();
        }
    }
    if ((frame_no % 240) == 0 && frame_no > 0)
        spawn_asteroid();
    interval = 26 - level * 3 - skill / 4;
    if (interval < 10)
        interval = 10;
    alien_timer++;
    if (alien_timer >= interval) {
        alien_timer = 0;
        aliens_step();
        if (game_state != 2)
            return;
    }
    ast_timer++;
    if (ast_timer >= 14) {
        ast_timer = 0;
        asteroids_step();
    }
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
    int i;
    game_state = 0;
    score = 0;
    skill = 0;
    start_skill = 0;
    level = 1;
    lives = N_CARGO;
    kills = 0;
    quota = 8;
    resolved = 0;
    spawned = 0;
    player_cx = 6;
    player_cy = 5;
    sector_x = 1;
    sector_y = 1;
    shots = 0;
    hits = 0;
    cargo_alive = N_CARGO;
    aliens_active = 0;
    for (i = 0; i < N_ALIEN; i++) {
        alien_cx[i] = 0;
        alien_cy[i] = 0;
        alien_on[i] = 0;
    }
    for (i = 0; i < N_AST; i++) {
        ast_cx[i] = 0;
        ast_cy[i] = 0;
        ast_on[i] = 0;
        ast_vx[i] = 0;
        ast_vy[i] = 0;
    }
    for (i = 0; i < N_MINE; i++) {
        mine_cx[i] = 0;
        mine_cy[i] = 0;
        mine_on[i] = 0;
    }
    for (i = 0; i < N_CARGO; i++)
        cargo_on[i] = 1;
    won = 0;
    paused = 0;
    frame_no = 0;
    invuln_timer = 0;
    prev_input = 0;
    fire_prev_g = 0;
    sfx_timer = 0;
    move_timer = 0;
    alien_timer = 0;
    ast_timer = 0;
    spawn_timer = 0;
    flash_phase = 0;
    laser_timer = 0;
    laser_cx = 6;
    laser_cy = 5;
    laser_sx = 1;
    laser_sy = 1;
    cool_timer = 0;
    msg_timer = 0;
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
                    draw_scene();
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
        prev_input = input;
        frame_wait();
    }
    return 0;
}
