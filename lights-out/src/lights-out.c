/*
 * LIGHTS OUT ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ----------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: os
 * catalogos registram Lights Out, Andrew Rea, 2007,
 * ZX81 16K (e Lights-Out 1K, Dancresp, 2014); a pagina
 * de downloads ZX81 da RWAP descreve Lightsout, de Andy
 * Rea, como puzzle de grade de luzes: apagar todas, com
 * o problema de que apagar algumas acende outras,
 * achando o melhor caminho no tempo dado. Regra classica
 * do puzzle 5x5: apertar uma luz inverte ela e as
 * vizinhas ortogonais; vence quem apaga o quadro, de
 * preferencia com poucos apertos. Recriacao original,
 * escrita do zero em C (z88dk, alvo +mc1000). Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do original
 * foi copiado (o som e adaptacao: o ZX81 nao tinha).
 * Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 38 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so as luzes afetadas e
 * o cursor sao redesenhados), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). Tres
 * versoes do mesmo fonte: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, letras de bloco; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6). Limite
 * duro 16 KB: BSS abaixo de $4000. Sem soma de
 * comparacoes booleanas (sccz80 miscompila).
 */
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
#define C_FIELD   0
#define C_PLAYER  1
#define C_ALIEN   3
#define C_WEAPON  1
#define C_EYE     4
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_FIELD   0
#define C_PLAYER  0
#define C_ALIEN   0
#define C_WEAPON  0
#define C_EYE     1
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_FIELD   0
#define C_PLAYER  1
#define C_ALIEN   3
#define C_WEAPON  1
#define C_EYE     2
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
    if (ex == 0 && ew >= 64) {   /* fileira inteira: direto no byte */
        for (j = 0; j < eh; j++) {
            int yy = ey + j;
            unsigned char *p;
            unsigned char mask;
            if (yy < 0 || yy >= 48)
                continue;
            p = sg_target + sg_row_off[yy];
            mask = (yy % 3 == 0) ? 0x30 : (yy % 3 == 1) ? 0x0C : 0x03;
            for (i = 0; i < 32; i++) {
                if (c >= 4)
                    p[i] &= (unsigned char)~mask;
                else
                    p[i] = (unsigned char)((c << 6) | (p[i] & 0x3F) | mask);
            }
        }
        return;
    }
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
    {5,7,5,5,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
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
    /* usa a foto da matriz que poll_input acabou de varrer
     * (reg7 reescrito a cada linha da varredura) */
    int input = 0;
    unsigned char y1 = rows_now[1];
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) {
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir (cursor) */
        if (rows_now[5] & 0x10) input |= MOVE_LEFT;   /* 5 */
        if (rows_now[6] & 0x10) {                     /* 6 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (rows_now[7] & 0x10) input |= MOVE_UP;     /* 7 */
        if (rows_now[0] & 0x20) input |= MOVE_RIGHT;  /* 8 */
    }
    if (rows_now[5] & 0x02) {                         /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (rows_now[4] & 0x08) {         /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (rows_now[6] & 0x01) {         /* F, como no original */
        input |= MOVE_FIRE;
        input_fire_key = 1;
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
 * Lights Out (ZX81 16K): catalogos publicos registram
 * Lights Out, Andrew Rea, 2007, ZX81 16K (e Lights-Out 1K,
 * Dancresp, 2014); a pagina de downloads ZX81 da RWAP
 * descreve Lightsout, de Andy Rea, como puzzle de grade
 * de luzes em que e preciso apagar todas, com o problema
 * de que apagar algumas acende outras, achando o melhor
 * caminho no tempo dado. Regra classica do puzzle 5x5:
 * apertar uma luz inverte ela e as vizinhas ortogonais
 * (cima, baixo, esquerda, direita; nunca as diagonais);
 * vence quem apaga o quadro inteiro, de preferencia com
 * poucos apertos. Recriacao: quadros embaralhados a
 * partir do quadro apagado (sempre soluveis), meta de
 * apertos, relogio, 3 vidas, niveis, desfazer/refazer. */
#define BW 5
#define BH 5
int game_state;         /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, level, lives, moves, par;
int time_left, sec_frames, cursor_x, cursor_y;
int board[25], initial_board[25], solved, lit;
int paused, frame_no, games, hist_len;
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int hist[64];
static int prev_fire, fire_latch, blink_phase;
static int dir_held, prev_dir;
static unsigned int rng_state;
static void mirror_score(void){*(volatile unsigned char*)0x0123=(unsigned char)score;*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);if(score>hi_score)hi_score=score;}
static void add_score(int n){score+=n;if(score>32000)score=32000;mirror_score();hud_dirty=1;}
static void draw_small_centered(int y,const char*s){
#ifdef SG6
 int x=(64-slen(s)*4)/2; if(x<0)x=0; draw_text_xy(x,y,s,C_TXT,1);
#else
 int x=(128-slen(s)*4)/2; if(x<0)x=0; draw_text_xy(x,y,s,C_TXT,1);
#endif
}
static unsigned int rnd(void){rng_state^=rng_state<<7;rng_state^=rng_state>>9;rng_state^=rng_state<<8;return rng_state;}
static void blip(int period){ay_tone(1,period,7);sound_timer=2;}
static int count_lit(void){int i,n=0;
 for(i=0;i<25;i++)if(board[i])n++;
 lit=n;return n;}
static void toggle_raw(int idx){int x,y;
 x=idx%BW;y=idx/BW;
 board[idx]=board[idx]?0:1;
 if(x>0)board[idx-1]=board[idx-1]?0:1;
 if(x<BW-1)board[idx+1]=board[idx+1]?0:1;
 if(y>0)board[idx-BW]=board[idx-BW]?0:1;
 if(y<BH-1)board[idx+BW]=board[idx+BW]?0:1;
 count_lit();}
static unsigned char lamp_on_color(void){
#ifdef MONO
 return 0;
#else
 return 1;
#endif
}
static unsigned char lamp_off_color(void){
#if defined(SG6)
 return 2;
#elif defined(MONO)
 return 1;
#else
 return 2;
#endif
}
static unsigned char core_color(int on){
#if defined(MONO)
 return on?1:0;
#else
 return on?3:0;
#endif
}
static unsigned char cursor_color(void){
#ifdef MONO
 return 0;
#else
 return 3;
#endif
}
static void draw_cell(int cx,int cy){int on,cur;
 if(cx<0||cx>=BW||cy<0||cy>=BH)return;
 on=board[cy*BW+cx];
 cur=(cx==cursor_x&&cy==cursor_y)?1:0;
#ifdef SG6
 {int ex=12+cx*8,ey=7+cy*6;
  rect_el(ex,ey,8,6,4);
  rect_el(ex+1,ey+1,6,4,on?lamp_on_color():lamp_off_color());
  rect_el(ex+3,ey+2,2,2,core_color(on));
  if(cur&&blink_phase==0){
   rect_el(ex,ey,8,1,cursor_color());
   rect_el(ex,ey+5,8,1,cursor_color());
   rect_el(ex,ey,1,6,cursor_color());
   rect_el(ex+7,ey,1,6,cursor_color());}}
#else
 {int x=14+cx*20,y=30+cy*20;
  rect(x,y,20,20,C_BG);
  if(on){
   rect(x+2,y+2,16,16,lamp_on_color());
   rect(x+7,y+7,6,6,core_color(1));
  }else{
   rect(x+2,y+2,16,2,C_FIELD);
   rect(x+2,y+16,16,2,C_FIELD);
   rect(x+2,y+2,2,16,C_FIELD);
   rect(x+16,y+2,2,16,C_FIELD);
   rect(x+9,y+9,2,2,core_color(0));}
  if(cur&&blink_phase==0){
   rect(x,y,20,2,cursor_color());
   rect(x,y+18,20,2,cursor_color());
   rect(x,y,2,20,cursor_color());
   rect(x+18,y,2,20,cursor_color());}}
#endif
}
static void draw_board(void){int cx,cy;
 for(cy=0;cy<BH;cy++)for(cx=0;cx<BW;cx++)draw_cell(cx,cy);}
static void draw_affected(int idx){int x,y;
 x=idx%BW;y=idx/BW;
 draw_cell(x,y);
 if(x>0)draw_cell(x-1,y);
 if(x<BW-1)draw_cell(x+1,y);
 if(y>0)draw_cell(x,y-1);
 if(y<BH-1)draw_cell(x,y+1);
 draw_cell(cursor_x,cursor_y);}
static void draw_hud(void){char buf[40],num[10];
#ifdef SG6
 rect_el(0,0,64,6,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);
 draw_text_xy(1,0,buf,C_TXT,1);
 scopy(buf,"N");num_to_str(num,level);scat(buf,num);
 draw_text_xy(25,0,buf,C_TXT,1);
 scopy(buf,"V");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(37,0,buf,C_TXT,1);
 scopy(buf,"T");num_to_str(num,time_left);scat(buf,num);
 draw_text_xy(49,0,buf,C_TXT,1);
 rect_el(0,43,64,5,4);
 scopy(buf,"J");num_to_str(num,moves);scat(buf,num);
 scat(buf," M");num_to_str(num,par);scat(buf,num);
 draw_text_xy(1,43,buf,C_TXT,1);
 scopy(buf,"A");num_to_str(num,lit);scat(buf,num);
 draw_text_xy(53,43,buf,C_TXT,1);
#else
 rect(0,0,128,28,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);
 draw_text_xy(2,2,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);
 draw_text_xy(74,2,buf,C_TXT,1);
 scopy(buf,"VIDAS ");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(2,12,buf,C_TXT,1);
 scopy(buf,"TEMPO ");num_to_str(num,time_left);scat(buf,num);
 draw_text_xy(46,12,buf,C_TXT,1);
 scopy(buf,"JOG ");num_to_str(num,moves);scat(buf,num);
 scat(buf,"/");num_to_str(num,par);scat(buf,num);
 draw_text_xy(92,12,buf,C_TXT,1);
 scopy(buf,"ACESAS ");num_to_str(num,lit);scat(buf,num);
 draw_text_xy(2,21,buf,C_TXT,1);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
 if(code==1)return "APAGOU TUDO";
 if(code==2)return "TEMPO ESGOTADO";
 if(code==3)return "QUADRO REFEITO";
 if(code==4)return "NOVO QUADRO";
 if(code==5)return "DESFEITO";
 if(code==6)return "NADA A DESFAZER";
 if(code==7)return "POUCAS LUZES";
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;
 msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,38,64,5,4);
 if(msg_code)draw_small_centered(38,msg_text(msg_code));
#else
 rect(0,132,128,10,C_BG);
 if(msg_code)draw_small_centered(134,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){
 msg_code=code;msg_timer=frames;}
static void draw_hints(void){
#ifdef SG6
 /* SG6: sem linha de dicas (placar ocupa o rodape) */
#else
 draw_small_centered(148,"5 6 7 8 MOVE  M APERTA");
 draw_small_centered(160,"R REFAZ  U DESFAZ  N NOVO");
 draw_small_centered(172,"ENTER PAUSA  T TITULO");
#endif
}
static void draw_scene(void){clear_screen();draw_hud();
 draw_board();draw_hints();msg_drawn=-1;draw_msg();}
static void new_puzzle(void){int i,k,idx,chosen[12],dup,j;
 for(i=0;i<25;i++)board[i]=0;
 k=2+level;if(k>12)k=12;
 par=k;
 for(i=0;i<k;i++){
  do{
   idx=(int)(rnd()%25);dup=0;
   for(j=0;j<i;j++)if(chosen[j]==idx)dup=1;
  }while(dup);
  chosen[i]=idx;toggle_raw(idx);}
 if(count_lit()==0){toggle_raw(12);par++;}
 for(i=0;i<25;i++)initial_board[i]=board[i];
 moves=0;hist_len=0;cursor_x=2;cursor_y=2;
 time_left=105-level*5;if(time_left<45)time_left=45;
 sec_frames=0;blink_phase=0;fire_latch=1;prev_fire=0;
 dir_held=0;prev_dir=0;count_lit();hud_dirty=1;}
static void restore_initial(void){int i;
 for(i=0;i<25;i++)board[i]=initial_board[i];
 moves=0;hist_len=0;count_lit();hud_dirty=1;}
static void setup_game(void){
 score=0;level=1;lives=3;solved=0;games++;
 rng_state=(unsigned int)(ticks+frame_no+games*7919+0xACE1);
 frame_no=0;paused=0;msg_code=0;msg_timer=0;
 new_puzzle();mirror_score();game_state=2;
 draw_scene();sfx_enc();}
static void draw_title(void){int i;char buf[40],num[10];
 for(i=0;i<25;i++)board[i]=0;
 toggle_raw(12);toggle_raw(0);toggle_raw(4);
 toggle_raw(20);toggle_raw(24);
 cursor_x=2;cursor_y=2;blink_phase=0;frame_no=0;
 clear_screen();draw_board();
 draw_line(0,"LIGHTS OUT",C_TXT);
#ifdef SG6
 draw_small_centered(38,"APAGUE TUDO");
 draw_small_centered(43,"M FOGO COMECA");
#else
 draw_small_centered(146,"APAGUE TODAS AS LUZES");
 draw_small_centered(160,"M OU FOGO COMECA  H AJUDA");
 scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
 draw_small_centered(176,buf);
#endif
}
static void draw_help(void){clear_screen();
 draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(10,"APERTE UMA LUZ");
 draw_small_centered(17,"VIZINHAS INVERTEM");
 draw_small_centered(24,"APAGUE O QUADRO");
 draw_small_centered(31,"ANTES DO TEMPO");
 draw_small_centered(38,"R REFAZ U DESFAZ");
 draw_small_centered(43,"M FOGO VOLTA");
#else
 draw_small_centered(36,"QUADRO DE 5X5 LUZES");
 draw_small_centered(50,"APERTAR UMA LUZ INVERTE ELA");
 draw_small_centered(62,"E AS VIZINHAS DE CIMA BAIXO");
 draw_small_centered(74,"ESQUERDA E DIREITA");
 draw_small_centered(88,"APAGUE TODAS ANTES DO TEMPO");
 draw_small_centered(100,"JOGADAS E META NO PLACAR");
 draw_small_centered(112,"5 6 7 8 MOVE  M APERTA");
 draw_small_centered(124,"R REFAZ  U DESFAZ  N NOVO");
 draw_small_centered(136,"ENTER PAUSA  T TITULO");
 draw_small_centered(152,"M OU FOGO VOLTA");
#endif
}
static void draw_num_line(int row,const char*label,int v){
 char buf[40],num[10];scopy(buf,label);
 num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();
 draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);
 draw_num_line(3,"QUADROS ",solved);
 draw_num_line(4,"NIVEL ",level);
 draw_num_line(5,"RECORD ",hi_score);
#ifdef SG6
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(150,"M OU FOGO VOLTA");
#endif
}
static void game_over(void){game_state=3;mirror_score();
 draw_end();sfx_doom();}
static void puzzle_solved(void){int bonus;
 solved++;
 bonus=200+par*50+time_left*2;
 if(moves<=par)bonus+=200;
 else if(moves<=par+3)bonus+=100;
 add_score(bonus);level++;
 new_puzzle();set_msg(1,150);draw_scene();sfx_fanfare();}
static void press_lamp(void){int idx,i;
 idx=cursor_y*BW+cursor_x;
 if(hist_len>=64){
  for(i=1;i<64;i++)hist[i-1]=hist[i];
  hist_len=63;}
 hist[hist_len++]=idx;moves++;
 toggle_raw(idx);draw_affected(idx);hud_dirty=1;
 if(lit==0){puzzle_solved();return;}
 if(lit<=3){set_msg(7,60);blip(64);}
 else blip(96+lit*4);}
static void undo_move(void){int idx;
 if(hist_len<=0){set_msg(6,60);sfx_bad();return;}
 idx=hist[--hist_len];
 if(moves>0)moves--;
 toggle_raw(idx);draw_affected(idx);hud_dirty=1;
 set_msg(5,45);blip(192);}
static void timeout(void){
 lives--;hud_dirty=1;
 if(lives<=0){game_over();return;}
 restore_initial();
 time_left=105-level*5;if(time_left<45)time_left=45;
 sec_frames=0;set_msg(2,150);draw_scene();sfx_doom();}
static void move_cursor(int dx,int dy){int ox,oy;
 ox=cursor_x;oy=cursor_y;
 cursor_x+=dx;cursor_y+=dy;
 if(cursor_x<0)cursor_x=0;
 if(cursor_x>=BW)cursor_x=BW-1;
 if(cursor_y<0)cursor_y=0;
 if(cursor_y>=BH)cursor_y=BH-1;
 if(cursor_x!=ox||cursor_y!=oy){
  draw_cell(ox,oy);draw_cell(cursor_x,cursor_y);
  blip(160);}}
static void step_game(int input){int dir,phase;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 phase=(frame_no/15)%2;
 if(phase!=blink_phase){blink_phase=phase;
  draw_cell(cursor_x,cursor_y);}
 dir=input&(MOVE_UP|MOVE_LEFT|MOVE_DOWN|MOVE_RIGHT);
 if(dir!=prev_dir){dir_held=0;prev_dir=dir;
  if(dir&MOVE_UP)move_cursor(0,-1);
  else if(dir&MOVE_DOWN)move_cursor(0,1);
  else if(dir&MOVE_LEFT)move_cursor(-1,0);
  else if(dir&MOVE_RIGHT)move_cursor(1,0);
 }else if(dir!=0){dir_held++;
  if(dir_held>14&&(dir_held%6)==0){
   if(dir&MOVE_UP)move_cursor(0,-1);
   else if(dir&MOVE_DOWN)move_cursor(0,1);
   else if(dir&MOVE_LEFT)move_cursor(-1,0);
   else if(dir&MOVE_RIGHT)move_cursor(1,0);}}
 if(fire_latch){
  if(!(input&MOVE_FIRE))fire_latch=0;
  prev_fire=1;
 }else{
  if((input&MOVE_FIRE)&&!prev_fire)press_lamp();
  prev_fire=(input&MOVE_FIRE)?1:0;}
 if(game_state!=2)return;
 sec_frames++;
 if(sec_frames>=30){sec_frames=0;time_left--;hud_dirty=1;
  if(time_left<=10&&time_left>0)blip(256);
  if(time_left<=0){timeout();return;}}
 draw_msg();
 if(hud_dirty)draw_hud();}
#define MC_PLAY ((volatile unsigned char*)0x0104)
#define MC_PLAYMX ((volatile unsigned char*)0x0105)
#define MC_HEAD ((volatile unsigned char*)0x0106)
#define MC_RCRDPT ((volatile unsigned int*)0x0109)
#define MC_RECORD ((volatile unsigned char*)0x010B)
#define MC_JOB ((volatile unsigned char*)0x0120)
#define MC_SCOREA ((volatile unsigned char*)0x0123)
#define MC_SCOREB ((volatile unsigned char*)0x0124)
#define MC_JOBM ((volatile unsigned char*)0x0130)
#define MC_DSNAM ((volatile unsigned int*)0x0163)
#define MC_DENAM ((volatile unsigned int*)0x0165)
static void gaming_mode_init(void){int i;
 volatile unsigned char*page=(volatile unsigned char*)0x0100;
 for(i=0;i<256;i++)page[i]=0xFF;
 *MC_PLAY=0x01;*MC_PLAYMX=0x01;*MC_HEAD=0x00;*MC_RCRDPT=0x010B;
 for(i=0;i<16;i++)MC_RECORD[i]=0;
 *MC_JOB=0xC9;*MC_SCOREA=0;*MC_SCOREB=0;*MC_JOBM=0xC9;
 page[0x39]=0;page[0x42]=0;page[0x4B]=0;page[0x5E]=0;
 *MC_DSNAM=0x8000;*MC_DENAM=0x8200;}
int main(void){
 score=0;hi_score=0;level=1;lives=3;moves=0;par=3;
 time_left=100;sec_frames=0;cursor_x=2;cursor_y=2;
 solved=0;lit=0;games=0;paused=0;frame_no=0;hud_dirty=0;
 sound_timer=0;msg_code=0;msg_drawn=-1;msg_timer=0;
 rng_state=0xACE1;hist_len=0;prev_fire=0;fire_latch=0;
 blink_phase=0;dir_held=0;prev_dir=0;
 game_state=0;control_joystick_mode=0;
#ifdef SG6
 sg_target=(unsigned char*)0x8000;
#endif
 __asm__("\tdi\n");gaming_mode_init();
#if defined(SG6)
 z80_outp(0x80,0x60);
#elif defined(MONO)
 z80_outp(0x80,0x9E);
#else
 z80_outp(0x80,0x98);
#endif
 ay_init();
 *(unsigned char*)0x0038=0xC3;
 *(unsigned int*)0x0039=(unsigned int)tick_isr;
 ticks=0;next_frame=0;input_reset();
 __asm__("\tei\n");draw_title();
 for(;;){int input,back;
  poll_input();input=read_input();
  back=control_joystick_mode?ev_char=='9':ev_char=='M'||ev_char=='\\';
  if(game_state==0){
   if(ev_char=='H'){game_state=1;draw_help();}
   else if(ev_char=='M'||ev_char=='\\'||ev_char=='['){
    control_joystick_mode=0;setup_game();}
   else if(ev_char=='9'){control_joystick_mode=1;setup_game();}
  }else if(game_state==1){
   if(ev_char=='M'||ev_char=='\\'||ev_char=='9'){
    game_state=0;draw_title();}
  }else if(game_state==3){
   if(back){game_state=0;draw_title();}
  }else if(game_state==2){
   if(ev_char=='T'){game_state=0;draw_title();}
   else if(ev_char=='['){paused=paused?0:1;
    if(paused){
#ifndef SG6
     draw_small_centered(88,"PAUSA");
#else
     draw_text_xy(22,22,"PAUSA",C_TXT,1);
#endif
    }else draw_scene();
   }else if(!paused){
    if(ev_char=='R'){restore_initial();
     set_msg(3,90);draw_board();hud_dirty=1;blip(128);}
    else if(ev_char=='U')undo_move();
    else if(ev_char=='N'){new_puzzle();
     set_msg(4,90);draw_scene();blip(96);}
    step_game(input);}
  }
  frame_wait();}
 return 0;}
