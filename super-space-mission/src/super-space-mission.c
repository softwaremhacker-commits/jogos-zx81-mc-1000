/*
 * SUPER SPACE MISSION ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o titulo pedido para esta vaga,
 * Ship of the Line (Richard Shepherd Software, 1982),
 * nao teve edicao ZX81: o anuncio de 1982 (ZX Computing,
 * dez/1982) o oferece so para Spectrum 16K/48K, e as
 * descricoes publicas o registram apenas no Spectrum
 * (depois C64). Substituto do mesmo anuncio e editora:
 * SUPER SPACE MISSION (Richard Shepherd Software, 1982),
 * edicao ZX81 16K confirmada no mesmo anuncio e em
 * resenha da ZX Computing n.4 (plataforma ZX81), ainda
 * nao convertido no conjunto. Regras das descricoes
 * publicas: nave em movimento, desviar de alienigenas
 * em voo rasante (swooping) e de meteoros, batalhas de
 * laser multidirecionais e sete niveis de habilidade.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000); nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado. Adaptacoes
 * no README. Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 31 do conjunto ZX 81 - MC 1000. Padrao das
 * sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). Tres
 * versoes: CG6 colorida (128x192, CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6). BSS abaixo
 * de $4000 (16 KB). Sem soma de comparacoes booleanas.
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
#define C_MON   3
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define C_LINE 3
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
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   3
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define BG_BYTE   0xAA
#define C_LINE 1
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
    if (!control_joystick_mode) {
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;   /* O */
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;  /* P */
        if (scan_line(0xDF) & 0x02) {                     /* M */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {        /* espaco */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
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

/* ---------------- o jogo ----------------------------------------
 * SUPER SPACE MISSION: a nave voa livre pela tela, desvia
 * de alienigenas em voo rasante e de meteoros, e atira o
 * laser na direcao para onde esta virada (batalha
 * multidirecional). Sete niveis de habilidade escolhidos
 * no titulo; cada onda tem uma cota de alienigenas, os
 * meteoros dao menos pontos e, do nivel 3 em diante, os
 * alienigenas tambem atiram. Tres naves; onda limpa da
 * bonus e a proxima vem mais rapida. */
int game_state;   /* 0 titulo 1 ajuda 2 jogando 3 onda limpa
                     4 fim */
int skill, wave, score, hi_score, lives;
int aliens_left, aliens_killed, meteors_hit, shots;
int paused, frame_no, games, ship_x, ship_y, facing;
int invuln, state_timer, hud_dirty, fire_cool;
unsigned char alien_x[6], alien_y[6], alien_on[6];
unsigned char alien_dir[6], alien_base[6], alien_phase[6];
unsigned char meteor_x[4], meteor_y[4], meteor_on[4];
unsigned char meteor_dx[4];
unsigned char bullet_x[3], bullet_y[3], bullet_on[3];
unsigned char bullet_dir[3];
unsigned char ebullet_x[3], ebullet_y[3], ebullet_on[3];
static unsigned int rng_state;
static int respawn_timer, shooter_idx, sound_timer;
static const unsigned char swoop[16] = {
    0, 2, 4, 6, 7, 6, 4, 2, 0, 2, 4, 6, 7, 6, 4, 2
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

#ifdef SG6
/* letras de bloco 3x3 derivadas da fonte 3x5: o placar
 * SG6 nao mistura texto com blocos (A/S global) */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (g[r * 2] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

/* linha de ate 15 caracteres nas tres versoes */
static void draw_row_text(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    rect_el(0, row * 4, 64, 4, C_BG);
    mini_text(x, row * 4, s, c);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    rect(0, line_y(row), 128, 16, C_BG);
    draw_text_xy(x, line_y(row), s, c, 2);
#endif
}

static void hud_pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void draw_hud(void)
{
    char buf[32];
    buf[0] = 0;
    hud_pair(buf, "PT ", score);
    hud_pair(buf, " V", lives);
    hud_pair(buf, " O", wave);
    draw_row_text(0, buf, C_TXT);
    hud_dirty = 0;
}

/* desenhos proprios, em coordenadas logicas 128x192 */
static void draw_ship_at(int x, int y)
{
#ifdef SG6
    rect_el(x >> 1, y >> 2, 5, 1, C_PLAYER);
    rect_el(x >> 1, (y >> 2) + 1, 5, 1, C_TREAS);
#else
    rect(x + 4, y, 2, 3, C_PLAYER);        /* bico */
    rect(x + 2, y + 3, 6, 3, C_PLAYER);    /* corpo */
    rect(x, y + 6, 10, 2, C_TREAS);        /* asas */
#endif
}
static void erase_ship_at(int x, int y)
{
#ifdef SG6
    rect_el(x >> 1, y >> 2, 5, 2, C_BG);
#else
    rect(x, y, 10, 8, C_BG);
#endif
}
static void draw_alien_at(int x, int y)
{
#ifdef SG6
    rect_el(x >> 1, y >> 2, 5, 1, C_MON);
    rect_el(x >> 1, (y >> 2) + 1, 5, 1, C_MON);
    sg_plot_el(x >> 1, (y >> 2) + 1, C_TREAS);
    sg_plot_el((x >> 1) + 4, (y >> 2) + 1, C_TREAS);
#else
    rect(x + 2, y, 6, 3, C_MON);           /* cabeca */
    rect(x, y + 3, 10, 2, C_MON);          /* disco */
    rect(x + 1, y + 5, 2, 2, C_TREAS);
    rect(x + 7, y + 5, 2, 2, C_TREAS);
#endif
}
static void erase_alien_at(int x, int y)
{
#ifdef SG6
    rect_el(x >> 1, y >> 2, 5, 2, C_BG);
#else
    rect(x, y, 10, 7, C_BG);
#endif
}
static void draw_meteor_at(int x, int y)
{
#ifdef SG6
    sg_plot_el((x >> 1) + 1, y >> 2, C_TREAS);
    rect_el(x >> 1, (y >> 2) + 1, 3, 1, C_TREAS);
#else
    rect(x + 2, y, 2, 6, C_TREAS);
    rect(x, y + 2, 6, 2, C_TREAS);
#endif
}
static void erase_meteor_at(int x, int y)
{
#ifdef SG6
    rect_el(x >> 1, y >> 2, 3, 2, C_BG);
#else
    rect(x, y, 6, 6, C_BG);
#endif
}
static void draw_bullet_at(int x, int y, int dir)
{
#ifdef SG6
    (void)dir;
    sg_plot_el(x >> 1, y >> 2, C_TREAS);
#else
    if (dir < 2)
        rect(x, y, 2, 4, C_TREAS);
    else
        rect(x, y, 4, 2, C_TREAS);
#endif
}
static void erase_bullet_at(int x, int y)
{
#ifdef SG6
    rect_el(x >> 1, y >> 2, 2, 2, C_BG);
#else
    rect(x, y, 4, 4, C_BG);
#endif
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 24; i++)
        rect(4 + (i * 37) % 120, 30 + (i * 53) % 150,
             2, 2, C_TXT);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < 6; i++)
        if (alien_on[i])
            draw_alien_at(alien_x[i], alien_y[i]);
    for (i = 0; i < 4; i++)
        if (meteor_on[i])
            draw_meteor_at(meteor_x[i], meteor_y[i]);
    for (i = 0; i < 3; i++) {
        if (bullet_on[i])
            draw_bullet_at(bullet_x[i], bullet_y[i],
                           bullet_dir[i]);
        if (ebullet_on[i])
            rect(ebullet_x[i], ebullet_y[i], 2, 4, C_DANGER);
    }
    if (invuln == 0 || (frame_no & 4) == 0)
        draw_ship_at(ship_x, ship_y);
}

static void erase_entities(void)
{
    int i;
    for (i = 0; i < 6; i++)
        if (alien_on[i])
            erase_alien_at(alien_x[i], alien_y[i]);
    for (i = 0; i < 4; i++)
        if (meteor_on[i])
            erase_meteor_at(meteor_x[i], meteor_y[i]);
    for (i = 0; i < 3; i++) {
        if (bullet_on[i])
            erase_bullet_at(bullet_x[i], bullet_y[i]);
        if (ebullet_on[i])
            erase_bullet_at(ebullet_x[i], ebullet_y[i]);
    }
    erase_ship_at(ship_x, ship_y);
}

static void draw_play(void)
{
    clear_screen();
    draw_stars();
    draw_hud();
    draw_entities();
}

static void spawn_alien(int i)
{
    alien_on[i] = 1;
    alien_x[i] = (unsigned char)(6 + rnd() % 104);
    alien_base[i] = (unsigned char)(34 + (i % 3) * 18
                                    + rnd() % 8);
    alien_phase[i] = (unsigned char)(rnd() & 15);
    alien_dir[i] = (unsigned char)(rnd() & 1);
    alien_y[i] = (unsigned char)(alien_base[i]
                                 + swoop[alien_phase[i]]);
}

static void spawn_meteor(int i)
{
    meteor_on[i] = 1;
    meteor_x[i] = (unsigned char)(6 + rnd() % 112);
    meteor_y[i] = 28;
    meteor_dx[i] = (unsigned char)(rnd() % 3); /* 0 esq 1 reto
                                                   2 dir */
}

static int aliens_active(void)
{
    int i, n = 0;
    for (i = 0; i < 6; i++)
        if (alien_on[i])
            n++;
    return n;
}

static void setup_wave(void)
{
    int i, n;
    aliens_left = 6 + wave * 2 + skill;
    ship_x = 59; ship_y = 164; facing = 0;
    invuln = 60; fire_cool = 0; respawn_timer = 0;
    shooter_idx = 0;
    for (i = 0; i < 6; i++)
        alien_on[i] = 0;
    n = 3 + skill / 2;
    if (n > 6) n = 6;
    for (i = 0; i < n; i++)
        spawn_alien(i);
    for (i = 0; i < 4; i++) {
        meteor_on[i] = 0;
        bullet_on[i < 3 ? i : 2] = 0;
        ebullet_on[i < 3 ? i : 2] = 0;
    }
    spawn_meteor(0);
    if (skill >= 4)
        spawn_meteor(1);
    hud_dirty = 1;
}

static void draw_title(void)
{
    char buf[32];
    clear_screen();
    buf[0] = 0;
    hud_pair(buf, "NIVEL ", skill);
    hud_pair(buf, " DE 7", 0);
    buf[slen(buf) - 1] = 0;            /* tira o 0 */
#ifdef SG6
    draw_line(0, "SUPER SPACE", C_TXT);
    draw_line(1, "MISSION", C_TXT);
    draw_line(2, buf, C_TREAS);
    draw_line(3, "O P NIVEL", C_TXT);
    draw_line(4, "M TECLADO", C_TXT);
    draw_line(5, "FOGO JOYSTICK", C_TXT);
    draw_line(6, "H AJUDA", C_TXT);
#else
    draw_line(0, "SUPER SPACE", C_TXT);
    draw_line(1, "MISSION", C_TXT);
    draw_ship_at(59, 40);
    draw_alien_at(30, 42);
    draw_alien_at(88, 42);
    draw_meteor_at(61, 62);
    draw_line(5, buf, C_TREAS);
    draw_line(6, "O P NIVEL", C_TXT);
    draw_line(7, "M TECLADO", C_TXT);
    draw_line(8, "FOGO JOYSTICK", C_TXT);
    draw_line(9, "H AJUDA", C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "VOE E DESVIE", C_TXT);
    draw_line(2, "ALIEN E METEORO", C_TXT);
    draw_line(3, "TIRO NA DIRECAO", C_TXT);
    draw_line(4, "DA NAVE", C_TXT);
    draw_line(5, "7 NIVEIS", C_TXT);
    draw_line(6, "M VOLTA", C_TXT);
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "VOE E DESVIE", C_TXT);
    draw_line(3, "DOS ALIENIGENAS", C_TXT);
    draw_line(4, "E DOS METEOROS", C_TXT);
    draw_line(5, "O LASER SAI NA", C_TXT);
    draw_line(6, "DIRECAO DA NAVE", C_TXT);
    draw_line(7, "I Q O P MOVE", C_TXT);
    draw_line(8, "M OU ESPACO TIRA", C_TXT);
    draw_line(9, "DO NIVEL 3 ELES", C_TXT);
    draw_line(10, "TAMBEM ATIRAM", C_TXT);
    draw_line(11, "M VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PT ", score);
    draw_line(1, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(2, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ONDA ", wave);
    hud_pair(buf, " NIVEL ", skill);
    draw_line(3, buf, C_TXT);
    draw_line(5, "M TITULO", C_TXT);
#else
    draw_ship_at(59, 30);
    draw_line(4, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PT ", score);
    draw_line(5, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(6, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ONDA ", wave);
    hud_pair(buf, " NIVEL ", skill);
    draw_line(7, buf, C_TXT);
    draw_line(9, "M TITULO", C_TXT);
#endif
}

static void setup_game(void)
{
    games++;
    wave = 1; score = 0; lives = 3;
    aliens_killed = 0; meteors_hit = 0; shots = 0;
    paused = 0; frame_no = 0; state_timer = 0;
    rng_state = 0xACE1U + (unsigned int)games * 977U
        + (unsigned int)skill * 131U;
    setup_wave();
    sync_score();
    draw_play();
    game_state = 2;
}

static void lose_ship(void)
{
    int i;
    lives--;
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) {
        sync_score();
        draw_end();
        game_state = 4;
        return;
    }
    ship_x = 59; ship_y = 164; facing = 0;
    invuln = 90;
    for (i = 0; i < 4; i++)
        meteor_on[i] = 0;
    for (i = 0; i < 3; i++)
        ebullet_on[i] = 0;
    spawn_meteor(0);
    draw_play();
}

static int overlap(int x1, int y1, int w1, int h1,
                   int x2, int y2, int w2, int h2)
{
    if (x1 + w1 <= x2) return 0;
    if (x2 + w2 <= x1) return 0;
    if (y1 + h1 <= y2) return 0;
    if (y2 + h2 <= y1) return 0;
    return 1;
}

static void step_play(int input, int fire_held)
{
    int i, j, period;
    frame_no++;
    if (invuln > 0) invuln--;
    if (fire_cool > 0) fire_cool--;
    if (sound_timer > 0) {
        sound_timer--;
        if (sound_timer == 0)
            ay_tone(0, 0, 0);
    }
    erase_entities();
    /* nave: voo livre, virada segue a ultima direcao */
    if (input & MOVE_UP) {
        ship_y -= 2; facing = 0;
    }
    if (input & MOVE_DOWN) {
        ship_y += 2; facing = 1;
    }
    if (input & MOVE_LEFT) {
        ship_x -= 2; facing = 2;
    }
    if (input & MOVE_RIGHT) {
        ship_x += 2; facing = 3;
    }
    if (ship_x < 2) ship_x = 2;
    if (ship_x > 116) ship_x = 116;
    if (ship_y < 28) ship_y = 28;
    if (ship_y > 182) ship_y = 182;
    /* laser multidirecional */
    if (fire_held && fire_cool == 0) {
        for (i = 0; i < 3; i++)
            if (!bullet_on[i])
                break;
        if (i < 3) {
            bullet_on[i] = 1;
            bullet_dir[i] = (unsigned char)facing;
            bullet_x[i] = (unsigned char)(ship_x + 4);
            bullet_y[i] = (unsigned char)(ship_y + 2);
            if (facing == 2)
                bullet_x[i] = (unsigned char)(ship_x - 4);
            if (facing == 3)
                bullet_x[i] = (unsigned char)(ship_x + 10);
            fire_cool = 8;
            shots++;
            ay_tone(0, 220, 8);
            sound_timer = 3;
        }
    }
    for (i = 0; i < 3; i++) {
        if (!bullet_on[i])
            continue;
        if (bullet_dir[i] == 0)
            bullet_y[i] = (unsigned char)(bullet_y[i] - 3);
        else if (bullet_dir[i] == 1)
            bullet_y[i] = (unsigned char)(bullet_y[i] + 3);
        else if (bullet_dir[i] == 2)
            bullet_x[i] = (unsigned char)(bullet_x[i] - 3);
        else
            bullet_x[i] = (unsigned char)(bullet_x[i] + 3);
        if (bullet_y[i] < 26 || bullet_y[i] > 188
            || bullet_x[i] < 2 || bullet_x[i] > 124)
            bullet_on[i] = 0;
    }
    /* alienigenas em voo rasante */
    period = 5 - skill / 2;
    if (wave > 2) period--;
    if (period < 1) period = 1;
    if (frame_no % period == 0) {
        for (i = 0; i < 6; i++) {
            if (!alien_on[i])
                continue;
            alien_phase[i] =
                (unsigned char)((alien_phase[i] + 1) & 15);
            if (alien_dir[i]) {
                if (alien_x[i] < 114)
                    alien_x[i]++;
                else
                    alien_dir[i] = 0;
            } else {
                if (alien_x[i] > 4)
                    alien_x[i]--;
                else
                    alien_dir[i] = 1;
            }
            alien_y[i] = (unsigned char)(alien_base[i]
                + swoop[alien_phase[i]]);
            /* do nivel 3 em diante, eles atiram */
            if (skill >= 3 && (rnd() % 90) == 0) {
                for (j = 0; j < 3; j++)
                    if (!ebullet_on[j])
                        break;
                if (j < 3) {
                    ebullet_on[j] = 1;
                    ebullet_x[j] =
                        (unsigned char)(alien_x[i] + 4);
                    ebullet_y[j] =
                        (unsigned char)(alien_y[i] + 8);
                }
            }
        }
    }
    /* reposicao ate cumprir a cota da onda */
    if (aliens_active() < aliens_left) {
        respawn_timer++;
        if (respawn_timer >= 45) {
            respawn_timer = 0;
            for (i = 0; i < 6; i++)
                if (!alien_on[i]) {
                    spawn_alien(i);
                    break;
                }
        }
    }
    /* meteoros caem na diagonal */
    if (frame_no % 3 == 0) {
        for (i = 0; i < 4; i++) {
            if (!meteor_on[i]) {
                if ((rnd() % 160) == 0
                    && (i == 0 || skill >= 4 || wave >= 2))
                    spawn_meteor(i);
                continue;
            }
            meteor_y[i]++;
            if (meteor_dx[i] == 0 && meteor_x[i] > 2)
                meteor_x[i]--;
            if (meteor_dx[i] == 2 && meteor_x[i] < 120)
                meteor_x[i]++;
            if (meteor_y[i] > 186)
                meteor_on[i] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        if (!ebullet_on[i])
            continue;
        ebullet_y[i] = (unsigned char)(ebullet_y[i] + 2);
        if (ebullet_y[i] > 188)
            ebullet_on[i] = 0;
    }
    /* acertos do laser */
    for (i = 0; i < 3; i++) {
        if (!bullet_on[i])
            continue;
        for (j = 0; j < 6; j++) {
            if (!alien_on[j])
                continue;
            if (overlap(bullet_x[i], bullet_y[i], 4, 4,
                        alien_x[j], alien_y[j], 10, 7)) {
                alien_on[j] = 0;
                bullet_on[i] = 0;
                aliens_left--;
                aliens_killed++;
                score += 100;
                hud_dirty = 1;
                sync_score();
                sfx_ok();
                break;
            }
        }
        if (!bullet_on[i])
            continue;
        for (j = 0; j < 4; j++) {
            if (!meteor_on[j])
                continue;
            if (overlap(bullet_x[i], bullet_y[i], 4, 4,
                        meteor_x[j], meteor_y[j], 6, 6)) {
                meteor_on[j] = 0;
                bullet_on[i] = 0;
                meteors_hit++;
                score += 50;
                hud_dirty = 1;
                sync_score();
                sfx_enc();
                break;
            }
        }
    }
    /* onda limpa */
    if (aliens_left <= 0) {
        score += 250 + 50 * skill;
        sync_score();
        draw_entities();
        sfx_fanfare();
        clear_screen();
#ifdef SG6
        draw_line(1, "ONDA LIMPA!", C_TREAS);
        draw_line(2, "BONUS", C_TXT);
#else
        draw_line(4, "ONDA LIMPA!", C_TREAS);
        draw_line(5, "BONUS", C_TXT);
#endif
        state_timer = 75;
        game_state = 3;
        return;
    }
    /* colisoes com a nave */
    if (invuln == 0) {
        for (i = 0; i < 6; i++)
            if (alien_on[i]
                && overlap(ship_x, ship_y, 10, 8,
                           alien_x[i], alien_y[i], 10, 7)) {
                alien_on[i] = 0;
                aliens_left--;
                lose_ship();
                return;
            }
        for (i = 0; i < 4; i++)
            if (meteor_on[i]
                && overlap(ship_x, ship_y, 10, 8,
                           meteor_x[i], meteor_y[i], 6, 6)) {
                lose_ship();
                return;
            }
        for (i = 0; i < 3; i++)
            if (ebullet_on[i]
                && overlap(ship_x, ship_y, 10, 8,
                           ebullet_x[i], ebullet_y[i], 2, 4)) {
                lose_ship();
                return;
            }
    }
    draw_entities();
    if (hud_dirty)
        draw_hud();
}

static void step_wave_clear(void)
{
    frame_no++;
    state_timer--;
    if (state_timer <= 0) {
        wave++;
        setup_wave();
        draw_play();
        game_state = 2;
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
    int prev_fire = 0, prev_input = 0, i;
    game_state = 0;
    skill = 1; wave = 1; score = 0; hi_score = 0; lives = 3;
    aliens_left = 0; aliens_killed = 0; meteors_hit = 0;
    shots = 0; paused = 0; frame_no = 0; games = 0;
    ship_x = 59; ship_y = 164; facing = 0;
    invuln = 0; state_timer = 0; hud_dirty = 0; fire_cool = 0;
    respawn_timer = 0; shooter_idx = 0; sound_timer = 0;
    for (i = 0; i < 6; i++) {
        alien_on[i] = 0; alien_x[i] = 0; alien_y[i] = 0;
        alien_dir[i] = 0; alien_base[i] = 0; alien_phase[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        meteor_on[i] = 0; meteor_x[i] = 0;
        meteor_y[i] = 0; meteor_dx[i] = 1;
    }
    for (i = 0; i < 3; i++) {
        bullet_on[i] = 0; bullet_x[i] = 0;
        bullet_y[i] = 0; bullet_dir[i] = 0;
        ebullet_on[i] = 0; ebullet_x[i] = 0; ebullet_y[i] = 0;
    }
    rng_state = 0xACE1U;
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
        int input, edge, fire_held, fire_edge;
        poll_input();
        input = read_input();
        edge = input & ~prev_input;
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char >= '2' && ev_char <= '7') {
                skill = ev_char - '0';
                draw_title();
            } else if (edge & MOVE_RIGHT) {
                skill = skill < 7 ? skill + 1 : 1;
                draw_title();
            } else if (edge & MOVE_LEFT) {
                skill = skill > 1 ? skill - 1 : 7;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2 || game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '[' && game_state == 2) {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_play();
            } else if (!paused) {
                if (game_state == 2)
                    step_play(input, fire_held);
                else
                    step_wave_clear();
            }
        }
        (void)fire_edge;
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
