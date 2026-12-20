/*
 * I CHING ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ---------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: anuncios
 * contemporaneos (Sinclair User e Sinclair Programs,
 * set-nov/1982) das fitas de Michael Orwin listam
 * "I Ching" entre os programas BASIC de 1K da Cassette
 * One para ZX81. As regras sao as tradicionais do metodo
 * das tres moedas (descricoes publicas): seis lancamentos
 * de baixo para cima, cara=3 e coroa=2; soma 6=yin velho
 * (movel), 7=yang jovem, 8=yin jovem, 9=yang velho
 * (movel); linhas moveis invertem e formam o hexagrama
 * transformado, entre os 64 da ordem do Rei Wen.
 * Recriacao original em C (z88dk, +mc1000) a partir dessas
 * descricoes; nenhuma ROM foi baixada e nenhum codigo,
 * desenho, som ou texto de traducao foi copiado (nomes
 * tradicionais em pinyin; palavras-chave e conselhos
 * curtos escritos para esta conversao). Adaptacoes no
 * README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 36 do conjunto ZX 81 - MC 1000. Modo de jogo,
 * IRQ propria, matriz direta pelo AY com reg7 reescrito a
 * cada varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). Tres
 * versoes: CG6 colorida 128x192/4 cores ($80=$98), fiel
 * RG6/HGR mono 256x192 ($80=$9E) e blocos SG6 64x48
 * ($80=$60, letras de bloco; A/S global, sem mistura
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


/* ---------------- o programa ------------------------------------
 * I Ching: consulta pelo metodo das tres moedas. Seis
 * lancamentos, de baixo para cima; cara=3, coroa=2;
 * soma 6=yin velho (movel), 7=yang jovem, 8=yin jovem,
 * 9=yang velho (movel). Linhas moveis invertem e formam
 * o hexagrama transformado. Nomes tradicionais (pinyin),
 * palavras-chave e conselhos curtos escritos para esta
 * conversao. Tambem aceita somas digitadas (6-9) de
 * moedas reais e consulta livre aos 64 hexagramas. */
#if defined(SG6)
#define C_YANG 1
#define C_YIN  0
#define C_CHG  3
#define C_COIN 1
#define C_COIN2 3
#elif defined(MONO)
#define C_YANG 0
#define C_YIN  0
#define C_CHG  0
#define C_COIN 0
#define C_COIN2 0
#else
#define C_YANG 1
#define C_YIN  0
#define C_CHG  3
#define C_COIN 1
#define C_COIN2 3
#endif

int game_state;   /* 0 titulo 1 ajuda 2 lancamento 3 leitura */
int cast_count, primary_no, changed_no, changing_mask;
int browse_no, browse_active, casts_total, paused;
int frame_no;
unsigned char line_val[6];
unsigned char coin_val[3];
static int fire_prev, prev_input, toss_timer, toss_sum;
static unsigned int rng_state;

/* bits do hexagrama (linha 1 = bit 0) na ordem do Rei Wen */
static const unsigned char hex_bits[64] = {
    63,0,17,34,23,58,2,16,55,59,7,56,61,47,4,8,
    25,38,3,48,41,37,32,1,57,39,33,30,18,45,28,14,
    60,15,40,5,53,43,20,10,35,49,31,62,24,6,26,22,
    29,46,9,36,52,11,13,44,54,27,50,19,51,12,21,42
};
static const char *hex_name[64] = {
    "QIAN","KUN","ZHUN","MENG","XU","SONG","SHI","BI",
    "XIAO XU","LU","TAI","PI","TONG REN","DA YOU","QIAN","YU",
    "SUI","GU","LIN","GUAN","SHI HE","BI","BO","FU",
    "WU WANG","DA XU","YI","DA GUO","KAN","LI","XIAN","HENG",
    "DUN","DA ZHUANG","JIN","MING YI","JIA REN","KUI","JIAN","XIE",
    "SUN","YI","GUAI","GOU","CUI","SHENG","KUN","JING",
    "GE","DING","ZHEN","GEN","JIAN","GUI MEI","FENG","LU",
    "XUN","DUI","HUAN","JIE","ZHONG FU","XIAO GUO","JI JI","WEI JI"
};
static const char *hex_key[64] = {
    "CRIATIVO","RECEPTIVO","COMECO DIFICIL","INEXPERIENCIA",
    "ESPERA","CONFLITO","EXERCITO","UNIAO",
    "CONTENCAO SUAVE","CONDUTA","PAZ","ESTAGNACAO",
    "COMUNIDADE","GRANDE POSSE","MODESTIA","ENTUSIASMO",
    "SEGUIR","REPARO","APROXIMACAO","CONTEMPLACAO",
    "MORDER","ORNAMENTO","DESGASTE","RETORNO",
    "INOCENCIA","GRANDE CONTENCAO","NUTRICAO","EXCESSO",
    "ABISMO","FOGO","INFLUENCIA","DURACAO",
    "RETIRADA","GRANDE FORCA","PROGRESSO","LUZ OCULTA",
    "FAMILIA","OPOSICAO","OBSTRUCAO","LIBERTACAO",
    "DIMINUICAO","AUMENTO","DECISAO","ENCONTRO",
    "REUNIAO","ASCENSAO","OPRESSAO","POCO",
    "REVOLUCAO","CALDEIRAO","TROVAO","QUIETUDE",
    "GRADUAL","CASAMENTO","ABUNDANCIA","VIAJANTE",
    "VENTO SUAVE","ALEGRIA","DISPERSAO","LIMITE",
    "CONFIANCA","PEQUENO EXCESSO","JA COMPLETO","INCOMPLETO"
};
static const char *hex_counsel[64] = {
    "AJA COM FIRMEZA E CLAREZA","RECEBA E SUSTENTE",
    "COMECE COM AJUDA E PACIENCIA","APRENDA ANTES DE AGIR",
    "ESPERE O MOMENTO CERTO","EVITE O CONFLITO ABERTO",
    "ORGANIZE E LIDERE COM JUSTICA","UNA-SE AOS OUTROS",
    "CONTENHA E PREPARE","PISE COM CUIDADO E RESPEITO",
    "HARMONIA FAVORECE O AVANCO","RECOLHA-SE NA ESTAGNACAO",
    "BUSQUE O BEM COMUM","USE BEM A ABUNDANCIA",
    "MODESTIA TRAZ EQUILIBRIO","CANALIZE O ENTUSIASMO",
    "SIGA O FLUXO COM ATENCAO","CORRIJA A RAIZ DO PROBLEMA",
    "APROXIME-SE COM GENEROSIDADE","OBSERVE ANTES DE JULGAR",
    "DECIDA E CORTE O OBSTACULO","CUIDE DA FORMA SEM EXCESSO",
    "CEDE E PRESERVE O ESSENCIAL","O RETORNO REABRE O CAMINHO",
    "AJA SEM ARTIFICIO","ACUMULE FORCA COM DISCIPLINA",
    "NUTRA CORPO E ESPIRITO","ALIVIE O EXCESSO DE PESO",
    "ATRAVESSE O PERIGO COM CALMA","MANTENHA A LUZ ACESA",
    "ABRA-SE A INFLUENCIA MUTUA","PERSEVERE NO RUMO CERTO",
    "RETIRE-SE A TEMPO","FORCA COM CONTENCAO",
    "AVANCE COMO O SOL NASCE","PROTEJA A LUZ INTERIOR",
    "ORDEM E AFETO EM CASA","ACEITE A DIFERENCA",
    "BUSQUE AJUDA NO OBSTACULO","LIBERTE E PERDOE",
    "DIMINUA PARA CRESCER","AUMENTE COM GENEROSIDADE",
    "DECIDA COM TRANSPARENCIA","CUIDADO COM O ENCONTRO",
    "REUNA PESSOAS E RECURSOS","SUBA PASSO A PASSO",
    "RESISTA COM DIGNIDADE","VOLTE A FONTE",
    "MUDE COM FUNDAMENTO","TRANSFORME E OFERECA",
    "O ABALO DESPERTA","PARE E SILENCIE",
    "AVANCE DEVAGAR E SEMPRE","CONHECA SEU LUGAR",
    "CELEBRE SEM ARROGANCIA","VIAJE LEVE E ATENTO",
    "INFLUENCIE COM SUAVIDADE","ALEGRIA QUE COMPARTILHA",
    "DISPERSE O QUE TRAVA","PONHA LIMITES JUSTOS",
    "CONFIANCA VENCE A DUVIDA","PEQUENOS PASSOS BASTAM",
    "CONCLUA COM CUIDADO","AINDA HA CAMINHO A FAZER"
};
/* trigrama por bits (linha de baixo = bit 0) */
static const char *tri_name[8] = {
    "KUN TERRA","ZHEN TROVAO","KAN AGUA","DUI LAGO",
    "GEN MONTANHA","LI FOGO","XUN VENTO","QIAN CEU"
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)casts_total;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((casts_total >> 8) & 0xFF);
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
/* texto centrado: y em pixels (CG6/RG6) ou elementos (SG6) */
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
/* texto com versao curta p/ as letras de bloco SG6 */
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
static void txt_at(int x, int y, int ysg, const char *s)
{
#ifdef SG6
    mini_text(x >> 1, ysg, s, C_TXT);
    (void)y;
#else
    draw_text_xy(x, y, s, C_TXT, 1);
    (void)ysg;
#endif
}
static void big_title(const char *s)
{
#ifdef SG6
    mini_centered(0, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 4, s, C_TXT, 2);
#endif
}

/* uma linha do hexagrama; yang inteira, yin partida */
static void draw_hex_line(int x, int y, int w, int h,
                          int yang, int changing)
{
    unsigned char c = changing ? C_CHG
        : (yang ? C_YANG : C_YIN);
    rect(x - 2, y - 1, w + 4, h + 2, C_BG);
    if (yang) {
        rect(x, y, w, h, c);
    } else {
        rect(x, y, w / 2 - 4, h, c);
        rect(x + w / 2 + 4, y, w / 2 - 4, h, c);
    }
    if (changing)
        rect(x + w / 2 - 2, y + h / 2 - 2, 4, 4, C_BG);
}
/* hexagrama completo: ybase = topo da linha 1 (de baixo) */
static void draw_hex(int x, int ybase, int w, int h, int gap,
                     int bits, int chg_mask)
{
    int i;
    for (i = 0; i < 6; i++)
        draw_hex_line(x, ybase - i * (h + gap), w, h,
                      (bits >> i) & 1, (chg_mask >> i) & 1);
}
static void draw_coin(int cx, int cy, int val)
{
    char buf[2];
    rect(cx - 11, cy - 11, 22, 22, C_BG);
    rect(cx - 9, cy - 7, 18, 14, val == 3 ? C_COIN : C_COIN2);
    rect(cx - 7, cy - 9, 14, 18, val == 3 ? C_COIN : C_COIN2);
    rect(cx - 3, cy - 3, 6, 6, C_BG);
    buf[0] = (char)('0' + val);
    buf[1] = 0;
#ifdef SG6
    mini_text((cx >> 1) - 1, (cy >> 2) - 1, buf, 4);
#else
    draw_text_xy(cx - 1, cy - 2, buf, C_BG, 1);
#endif
}
static void draw_coins(void)
{
    int i;
    for (i = 0; i < 3; i++)
        draw_coin(34 + i * 30, 146, coin_val[i]);
}
static int hex_number(int bits)
{
    int i;
    for (i = 0; i < 64; i++)
        if (hex_bits[i] == (unsigned char)bits)
            return i + 1;
    return 0;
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

/* ---------------- telas ----------------------------------------- */
static void draw_title(void)
{
    clear_screen();
    big_title("I CHING");
    draw_hex(34, 92, 60, 8, 6, 21, 0);
    coin_val[0] = 3; coin_val[1] = 2; coin_val[2] = 3;
    draw_coins();
    txt3(112, 27, "O LIVRO DAS MUDANCAS", "DAS MUDANCAS");
    txt2(168, 40, "H AJUDA");
    txt2(180, 44, "M FOGO CONSULTA");
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "TRES MOEDAS");
    draw_small_centered(19, "CARA 3 COROA 2");
    draw_small_centered(26, "SEIS LINHAS");
    draw_small_centered(33, "DE BAIXO P CIMA");
    draw_small_centered(40, "M FOGO VOLTA");
#else
    draw_small_centered(36, "PENSE NUMA PERGUNTA");
    draw_small_centered(50, "M OU FOGO LANCAM 3 MOEDAS");
    draw_small_centered(64, "CARA VALE 3  COROA VALE 2");
    draw_small_centered(78, "SOMA 6 YIN MOVEL  7 YANG");
    draw_small_centered(92, "SOMA 8 YIN  9 YANG MOVEL");
    draw_small_centered(106, "SEIS LINHAS DE BAIXO P CIMA");
    draw_small_centered(120, "OU DIGITE 6 7 8 9 DE MOEDAS REAIS");
    draw_small_centered(134, "LINHA MOVEL VIRA E TRANSFORMA");
    draw_small_centered(148, "NA LEITURA SETAS CONSULTAM OS 64");
    draw_small_centered(168, "M OU FOGO VOLTA");
#endif
}
static void draw_cast_prompt(void)
{
    char buf[40];
    rect(0, 162, 128, 28, C_BG);
    if (cast_count < 6) {
        num_buf(buf, "LINHA ", cast_count + 1, " DE 6");
        txt2(164, 40, buf);
        txt3(178, 44, "M FOGO LANCA  6-9 DIGITA", "LANCA OU DIGITA");
    }
}
static void draw_cast(void)
{
    int i;
    clear_screen();
    big_title("I CHING");
    for (i = 0; i < cast_count; i++) {
        int v = line_val[i];
        draw_hex_line(34, 118 - i * 14, 60, 8,
                      v & 1, v == 6 || v == 9);
    }
    for (i = cast_count; i < 6; i++)
        rect(34, 118 - i * 14 + 3, 60, 2, C_YIN);
    draw_coins();
    draw_cast_prompt();
}
static void draw_hex_caption(int cx, int no)
{
    char buf[40];
    int x;
    num_buf(buf, "", no, " ");
    scat(buf, hex_name[no - 1]);
    x = cx - slen(buf) * 2;
    if (x < 0) x = 0;
#ifdef SG6
    mini_text((cx >> 1) - slen(buf) * 2, 24, buf, C_TXT);
    (void)x;
#else
    txt_at(x, 96, 23, buf);
#endif
}
static void draw_result(void)
{
    char buf[48];
    int bits = hex_bits[primary_no - 1];
    int i, first;
    clear_screen();
    if (browse_active) {
        int b = hex_bits[browse_no - 1];
        big_title("CONSULTA");
        draw_hex(34, 92, 60, 8, 6, b, 0);
        num_buf(buf, "", browse_no, " ");
        scat(buf, hex_name[browse_no - 1]);
        scat(buf, " - ");
        scat(buf, hex_key[browse_no - 1]);
        txt2(112, 28, buf);
        txt2(126, 32, hex_counsel[browse_no - 1]);
        scopy(buf, tri_name[b & 7]);
        scat(buf, " / ");
        scat(buf, tri_name[(b >> 3) & 7]);
        txt2(140, 36, buf);
        txt3(164, 40, "SETAS NAVEGAM  ENTER LEITURA", "SETAS NAVEGAM");
        txt3(178, 44, "M FOGO NOVA  X TITULO", "M NOVA X TITULO");
        return;
    }
    big_title("LEITURA");
    if (changed_no) {
        draw_hex(8, 84, 48, 7, 5, bits, changing_mask);
        draw_hex(72, 84, 48, 7, 5,
                 hex_bits[changed_no - 1], 0);
        rect(60, 50, 8, 3, C_CHG); rect(64, 47, 3, 9, C_CHG);
        draw_hex_caption(32, primary_no);
        draw_hex_caption(96, changed_no);
    } else {
        draw_hex(34, 84, 60, 7, 5, bits, 0);
        draw_hex_caption(64, primary_no);
    }
    txt2(110, 28, hex_key[primary_no - 1]);
    txt2(122, 32, hex_counsel[primary_no - 1]);
    if (changing_mask) {
        scopy(buf, "LINHAS MOVEIS");
        first = 1;
        for (i = 0; i < 6; i++)
            if ((changing_mask >> i) & 1) {
                char num[4];
                scat(buf, first ? " " : ",");
                num_to_str(num, i + 1);
                scat(buf, num);
                first = 0;
            }
        txt2(136, 36, buf);
        scopy(buf, "TENDE A ");
        scat(buf, hex_key[changed_no - 1]);
        txt2(148, 40, buf);
    } else {
        txt2(136, 36, "SEM LINHAS MOVEIS");
        scopy(buf, tri_name[bits & 7]);
        scat(buf, " / ");
        scat(buf, tri_name[(bits >> 3) & 7]);
        txt2(148, 40, buf);
    }
    txt3(164, 40, "SETAS CONSULTAM OS 64", "");
    txt3(178, 44, "M FOGO NOVA  X TITULO", "M NOVA X TITULO");
}

/* ---------------- consulta -------------------------------------- */
static void start_cast(void)
{
    int i;
    cast_count = 0;
    primary_no = 0;
    changed_no = 0;
    changing_mask = 0;
    browse_active = 0;
    toss_timer = 0;
    paused = 0;
    for (i = 0; i < 6; i++)
        line_val[i] = 0;
    coin_val[0] = 3; coin_val[1] = 2; coin_val[2] = 3;
    rng_state ^= (unsigned int)ticks + (unsigned int)frame_no;
    game_state = 2;
    draw_cast();
}
static void finish_cast(void)
{
    int i, bits = 0, chg_bits;
    changing_mask = 0;
    for (i = 0; i < 6; i++) {
        int v = line_val[i];
        if (v & 1)
            bits |= 1 << i;
        if (v == 6 || v == 9)
            changing_mask |= 1 << i;
    }
    primary_no = hex_number(bits);
    chg_bits = bits ^ changing_mask;
    changed_no = changing_mask ? hex_number(chg_bits) : 0;
    browse_no = primary_no;
    browse_active = 0;
    casts_total++;
    mirror_score();
    game_state = 3;
    sfx_fanfare();
    draw_result();
}
static void add_line(int v)
{
    line_val[cast_count] = (unsigned char)v;
    draw_hex_line(34, 118 - cast_count * 14, 60, 8,
                  v & 1, v == 6 || v == 9);
    cast_count++;
    draw_coins();
    if (v == 6 || v == 9)
        sfx_enc();
    else
        sfx_ok();
    if (cast_count >= 6)
        finish_cast();
    else
        draw_cast_prompt();
}
static void toss_coins(void)
{
    int i;
    toss_sum = 0;
    for (i = 0; i < 3; i++) {
        coin_val[i] = (rnd() & 1) ? 3 : 2;
        toss_sum += coin_val[i];
    }
    toss_timer = 18;
}
static void manual_line(int v)
{
    coin_val[0] = v >= 7 ? 3 : 2;
    coin_val[1] = v >= 8 ? 3 : 2;
    coin_val[2] = v >= 9 ? 3 : 2;
    add_line(v);
}
static void browse_step(int delta)
{
    browse_no += delta;
    while (browse_no < 1)
        browse_no += 64;
    while (browse_no > 64)
        browse_no -= 64;
    browse_active = 1;
    sfx_ok();
    draw_result();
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
    int i;
    game_state = 0;
    cast_count = 0;
    primary_no = 0;
    changed_no = 0;
    changing_mask = 0;
    browse_no = 1;
    browse_active = 0;
    casts_total = 0;
    paused = 0;
    frame_no = 0;
    fire_prev = 0;
    prev_input = 0;
    toss_timer = 0;
    toss_sum = 0;
    for (i = 0; i < 6; i++)
        line_val[i] = 0;
    coin_val[0] = 3; coin_val[1] = 2; coin_val[2] = 3;
    rng_state = 0xACE1U;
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
        int input, fire_held, fire_edge, dir_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev)
            fire_edge = 1;
        fire_prev = fire_held;
        dir_edge = input & ~prev_input;
        prev_input = input;
        if (!paused)
            frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_cast();
                fire_prev = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_cast();
                fire_prev = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X') {
                game_state = 0;
                paused = 0;
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused)
                    txt2(88, 22, "PAUSA");
                else
                    draw_cast();
            } else if (!paused) {
                if (toss_timer > 0) {
                    toss_timer--;
                    if (toss_timer > 0) {
                        int k;
                        for (k = 0; k < 3; k++)
                            draw_coin(34 + k * 30, 146,
                                      ((frame_no >> k) & 1)
                                      ? 3 : 2);
                        if ((frame_no & 3) == 0)
                            beep(180, 6, 1);
                    } else {
                        add_line(toss_sum);
                    }
                } else if (fire_edge) {
                    toss_coins();
                } else if (!control_joystick_mode
                           && ev_char >= '6' && ev_char <= '9') {
                    manual_line(ev_char - '0');
                }
            }
        } else if (game_state == 3) {
            if (ev_char == 'X') {
                game_state = 0;
                draw_title();
            } else if (ev_char == '[' && browse_active) {
                browse_active = 0;
                browse_no = primary_no;
                draw_result();
            } else if (fire_edge) {
                start_cast();
                fire_prev = 1;
            } else if (dir_edge & MOVE_LEFT) {
                browse_step(-1);
            } else if (dir_edge & MOVE_RIGHT) {
                browse_step(1);
            } else if (dir_edge & MOVE_UP) {
                browse_step(8);
            } else if (dir_edge & MOVE_DOWN) {
                browse_step(-8);
            }
        }
        frame_wait();
    }
    return 0;
}
