/*
 * PUCKMAN ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * SUBSTITUTO DECLARADO: Lady Bug (Universal, 1981) nao teve
 * edicao ZX81 - as descricoes publicas listam arcade,
 * ColecoVision, Intellivision e Casio PV-1000 (Fighting
 * Bug), sem ZX81/Timex Sinclair 1000. No lugar, um classico
 * de labirinto confirmado no ZX81 e ainda nao convertido:
 * Puckman (Hewson Consultants, ZX81), descrito publicamente
 * como o humano preso num labirinto comendo a comida, com
 * energia que cai ao andar, guardioes que o cacam, morangos
 * magicos que fazem os guardioes brilhar (e brilhantes podem
 * ser comidos), poucos labirintos (tres no ZX81) e becos sem
 * saida. Recriacao original, escrita do zero em C (z88dk,
 * alvo +mc1000), a partir dessas descricoes publicas.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou som do
 * original foi copiado; labirintos, desenhos e sons sao
 * originais, feitos para o MC-1000. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 27 do conjunto ZX 81 - MC 1000. Motor no padrao
 * da sequencia 26 (space-panic): modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so a casa que muda),
 * quem comeca escolhe teclado/joystick. Tres versoes do
 * mesmo fonte: CG6 colorida (principal, 128x192, 4 cores
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, 256x192, preto sobre branco, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48 elementos, $80=$60, letras de bloco;
 * A/S global, sem misturar texto com blocos; EMU1000 nao
 * renderiza SG6). Limite duro 16 KB: BSS abaixo de $4000.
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

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    2
#define C_PLAYER  1
#define C_FOOD    1
#define C_STRAW   3
#define C_GLOW    1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_FOOD    0
#define C_STRAW   0
#define C_GLOW    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PLAYER  0
#define C_FOOD    1
#define C_STRAW   3
#define C_GLOW    1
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
 * Puckman (Hewson, ZX81): humano preso num labirinto come
 * a comida espalhada; a energia cai ao andar e a comida a
 * repoe; guardioes cacam o humano; morangos magicos fazem
 * os guardioes brilhar e, brilhantes, podem ser comidos;
 * tres labirintos no ZX81, com becos sem saida. Aqui: coma
 * toda a comida (pontinhos) para passar de nivel; morango
 * e bonus opcional. Valores de pontos/energia/tempos sao
 * adaptacao declarada no README. */
#define COLS 15
#define ROWS 21
#define MAX_G 4

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 nivel */
int level, lives, score, hi_score;
int px, py, pdir, want_dir, pfacing;
int pprevx, pprevy;
int energy, food_left, fright_timer, chain;
int eaten_food, strawberries, eaten_guardians;
int deaths, completed, paused, last_death_cause;
int grace_timer, games, state_timer, frame_no;
int next_bonus_life, maze_no;
unsigned char gx[MAX_G], gy[MAX_G], gdir[MAX_G];
unsigned char gstate[MAX_G];   /* 0 ativo 1 renascendo */
unsigned char gprevx[MAX_G], gprevy[MAX_G];
int gtimer[MAX_G];
unsigned char cell[COLS * ROWS]; /* 0 vazio 1 parede 2 comida 3 morango */
static int hud_dirty, sound_timer, ptimer;
static unsigned int rng_state;
static unsigned char start_px, start_py;
static unsigned char start_gx[MAX_G], start_gy[MAX_G];

static const signed char dir_dx[4] = {1, -1, 0, 0};
static const signed char dir_dy[4] = {0, 0, 1, -1};
static const unsigned char dir_rev[4] = {1, 0, 3, 2};

/* tres labirintos originais desta conversao, com becos */
static const char *mazes[3][ROWS] = {
    {
    "###############",
    "#o#.........#o#",
    "#.##..#####...#",
    "#.#.........#.#",
    "#.#.###.#####.#",
    "#.#2.......3..#",
    "#.###.#.####..#",
    "#.....#.......#",
    "#.#...#.#.#####",
    "#.....#1..#...#",
    "#.#.#.#.#.#...#",
    "#...........#.#",
    "#.###.#.#.###.#",
    "#......4..#...#",
    "#..##.##.##.#.#",
    "#.........#.#.#",
    "##..#.#.###...#",
    "#...#...#.....#",
    "#.#.#.###.###.#",
    "#o.....P.....o#",
    "###############",
    },
    {
    "###############",
    "#o#..........o#",
    "#.###.#.#.#.#.#",
    "#...#...#...#.#",
    "###.###.###.#.#",
    "#..2#.#.#.#3..#",
    "#.....#.#.#.###",
    "#...#.#...#...#",
    "#.###.#.####..#",
    "#.#...#1#.....#",
    "#.#.......##..#",
    "#.#.#...#.....#",
    "#.#.#.#.#.###.#",
    "#...#.#4....#.#",
    "###...###.#.#.#",
    "#...#.......#.#",
    "#.#.##..#####.#",
    "#.#.......#...#",
    "#.####....#.#.#",
    "#o.....P.....o#",
    "###############",
    },
    {
    "###############",
    "#o...........o#",
    "#...###.####.##",
    "#.#...........#",
    "#.#.###.#.###.#",
    "#..2....#..3..#",
    "#...#.###.###.#",
    "#.........#.#.#",
    "#...#######...#",
    "#......1......#",
    "#####.....#####",
    "#.............#",
    "#.#.###.#...#.#",
    "#......4....#.#",
    "#.###.#.###.#.#",
    "#.#.#.#.#.....#",
    "#.#...#.##.##.#",
    "#...#.#.......#",
    "#.....#.#.##..#",
    "#o..#..P.....o#",
    "###############",
    }
};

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
    if (score > hi_score)
        hi_score = score;
}

static void add_score(int n)
{
    score += n;
    mirror_score();
    hud_dirty = 1;
    if (score >= next_bonus_life) {
        next_bonus_life += 10000;
        if (lives < 6) {
            lives++;
            sfx_fanfare();
        }
    }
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

static int cell_at(int x, int y)
{
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS)
        return 1;
    return cell[y * COLS + x];
}

static int can_go(int x, int y, int d)
{
    return cell_at(x + dir_dx[d], y + dir_dy[d]) != 1;
}

static unsigned char guardian_color(int i)
{
#ifdef MONO
    (void)i;
    if (fright_timer > 0)
        return ((frame_no >> 2) & 1) ? C_BG : C_TXT;
    return C_TXT;
#else
    if (fright_timer > 0)
        return ((frame_no >> 2) & 1) ? C_GLOW : C_STRAW;
    if (i == 0) return 3;                  /* vermelho */
    if (i == 1) return 0;                  /* verde */
    if (i == 2) return 1;                  /* amarelo */
    return 3;
#endif
}

/* desenho incremental: so a casa que muda e redesenhada */
static void draw_cell_base(int cx, int cy)
{
    int v = cell_at(cx, cy);
#ifdef SG6
    int ex = 2 + cx * 4, ey = 3 + cy * 2;
    rect_el(ex, ey, 4, 2, C_BG);
    if (v == 1)
        rect_el(ex, ey, 4, 2, C_WALL);
    else if (v == 2)
        sg_plot_el(ex + 1, ey, C_FOOD);
    else if (v == 3) {
        rect_el(ex + 1, ey, 2, 2, C_STRAW);
        sg_plot_el(ex + 1, ey, C_PLAYER);
    }
#else
    int x = 4 + cx * 8, y = 12 + cy * 8;
    rect(x, y, 8, 8, C_BG);
    if (v == 1) {
        rect(x, y, 8, 8, C_WALL);
        rect(x + 2, y + 2, 4, 4, C_BG);
    } else if (v == 2) {
        rect(x + 3, y + 3, 2, 2, C_FOOD);
    } else if (v == 3) {
        rect(x + 2, y + 3, 4, 4, C_STRAW);
        rect(x + 3, y + 1, 2, 2, C_PLAYER);
    }
#endif
}

static void draw_player(void)
{
#ifdef SG6
    int ex = 2 + px * 4, ey = 3 + py * 2;
    rect_el(ex + 1, ey, 2, 2, C_PLAYER);
    sg_plot_el(ex + 1, ey, C_BG);
#else
    int x = 4 + px * 8, y = 12 + py * 8;
    int step = (frame_no >> 2) & 1;
    rect(x + 2, y + 1, 4, 3, C_TXT);       /* cabeca */
    rect(x + 2, y + 4, 4, 2, C_PLAYER);    /* tronco */
    if (step) {
        rect(x + 1, y + 6, 2, 2, C_PLAYER);
        rect(x + 5, y + 6, 2, 2, C_PLAYER);
    } else {
        rect(x + 3, y + 6, 2, 2, C_PLAYER);
    }
    if (pfacing == 0) rect(x + 5, y + 2, 1, 1, C_BG);
    if (pfacing == 1) rect(x + 2, y + 2, 1, 1, C_BG);
#endif
}

static void draw_guardian(int i)
{
    unsigned char c;
    if (gstate[i] != 0)
        return;
    c = guardian_color(i);
#ifdef SG6
    {
        int ex = 2 + gx[i] * 4, ey = 3 + gy[i] * 2;
        rect_el(ex + 1, ey, 2, 2, c);
        sg_plot_el(ex + 1, ey, C_BG);
        sg_plot_el(ex + 2, ey, C_BG);
    }
#else
    {
        int x = 4 + gx[i] * 8, y = 12 + gy[i] * 8;
        rect(x + 1, y + 1, 6, 6, c);
        rect(x + 2, y + 3, 1, 2, C_BG);    /* olhos */
        rect(x + 5, y + 3, 1, 2, C_BG);
        rect(x + 2, y + 6, 1, 1, C_BG);    /* pes */
        rect(x + 5, y + 6, 1, 1, C_BG);
    }
#endif
}

/* repoe a casa e quem estiver nela */
static void redraw_cell(int cx, int cy)
{
    int i;
    draw_cell_base(cx, cy);
    for (i = 0; i < MAX_G; i++)
        if (gx[i] == cx && gy[i] == cy)
            draw_guardian(i);
    if (px == cx && py == cy)
        draw_player();
}

static void draw_energy_bar(void)
{
    int w = energy / 10;                   /* 500 -> 50 */
    if (w > 50) w = 50;
    if (w < 0) w = 0;
#ifdef SG6
    rect_el(20, 46, 26, 1, C_BG);
    rect_el(20, 46, w / 2, 1,
            energy > 80 ? C_TXT : C_STRAW);
#else
    rect(40, 184, 52, 4, C_BG);
    rect(40, 184, w, 4, energy > 80 ? C_TXT : C_STRAW);
#endif
}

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
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "N");
    num_to_str(num, level); scat(buf, num);
    mini_text(36, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(52, 0, buf, C_TXT);
    mini_text(1, 46, "EN", C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "NIV ");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(64, 2, buf, C_TXT, 1);
    scopy(buf, "VD ");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(104, 2, buf, C_TXT, 1);
    draw_text_xy(8, 184, "ENERGIA", C_TXT, 1);
#endif
    draw_energy_bar();
    hud_dirty = 0;
}

static void draw_scene(void)
{
    int x, y, i;
    clear_screen();
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            draw_cell_base(x, y);
    draw_hud();
    for (i = 0; i < MAX_G; i++)
        draw_guardian(i);
    draw_player();
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void reset_positions(void)
{
    int i;
    px = start_px; py = start_py;
    pprevx = px; pprevy = py;
    pdir = -1; want_dir = -1; pfacing = 0;
    ptimer = 4;
    for (i = 0; i < MAX_G; i++) {
        gx[i] = start_gx[i]; gy[i] = start_gy[i];
        gprevx[i] = gx[i]; gprevy[i] = gy[i];
        gdir[i] = 255;                     /* sem rumo ainda */
        gstate[i] = 0;
        gtimer[i] = 6 + i * 3;
    }
    energy = 350;
    fright_timer = 0;
    chain = 0;
    grace_timer = 45;
    paused = 0;
    hud_dirty = 1;
}

static void load_level(void)
{
    int x, y, i;
    maze_no = (level - 1) % 3;
    food_left = 0;
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++) {
            char ch = mazes[maze_no][y][x];
            unsigned char v = 0;
            if (ch == '#') v = 1;
            else if (ch == '.') { v = 2; food_left++; }
            else if (ch == 'o') v = 3;
            else if (ch == 'P') {
                start_px = (unsigned char)x;
                start_py = (unsigned char)y;
            } else if (ch >= '1' && ch <= '4') {
                i = ch - '1';
                start_gx[i] = (unsigned char)x;
                start_gy[i] = (unsigned char)y;
            }
            cell[y * COLS + x] = v;
        }
    frame_no = 0;
    reset_positions();
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    eaten_food = 0;
    strawberries = 0;
    eaten_guardians = 0;
    deaths = 0;
    completed = 0;
    last_death_cause = 0;
    next_bonus_life = 10000;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_level();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "PUCKMAN", C_TXT);
    /* guardiao, humano e morango de enfeite */
    rect(16, 44, 24, 24, C_STRAW);
    rect(21, 52, 4, 8, C_BG);
    rect(31, 52, 4, 8, C_BG);
    rect(56, 44, 12, 10, C_TXT);
    rect(54, 54, 16, 10, C_PLAYER);
    rect(54, 64, 6, 6, C_PLAYER);
    rect(64, 64, 6, 6, C_PLAYER);
    rect(92, 50, 18, 18, C_STRAW);
    rect(98, 44, 6, 6, C_PLAYER);
#ifdef SG6
    draw_small_centered(20, "COMA A COMIDA");
    draw_small_centered(26, "ENERGIA CAI");
    draw_small_centered(32, "MORANGO BRILHA");
    draw_small_centered(38, "3 LABIRINTOS");
    draw_small_centered(44, "H AJUDA M/FOGO");
#else
    draw_line(5, "COMA A COMIDA", C_TXT);
    draw_line(6, "ENERGIA CAI", C_TXT);
    draw_line(7, "MORANGO BRILHA", C_TXT);
    draw_line(8, "3 LABIRINTOS", C_TXT);
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(168, buf);
    draw_small_centered(180, "H AJUDA M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P I Q MOVE");
    draw_small_centered(18, "COMA A COMIDA");
    draw_small_centered(24, "MORANGO BRILHA");
    draw_small_centered(30, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "O P I Q OU 5 8 7 6 MOVE");
    draw_small_centered(54, "COMA TODA A COMIDA");
    draw_small_centered(68, "ANDAR GASTA ENERGIA");
    draw_small_centered(82, "COMIDA REPOE ENERGIA");
    draw_small_centered(96, "MORANGO: GUARDIOES BRILHAM");
    draw_small_centered(110, "BRILHANTE PODE SER COMIDO");
    draw_small_centered(124, "200 400 800 1600 EM CADEIA");
    draw_small_centered(138, "SEM ENERGIA PERDE VIDA");
    draw_small_centered(152, "3 LABIRINTOS COM BECOS");
    draw_small_centered(172, "M OU FOGO VOLTA");
#endif
}

static void draw_num_line(int row, const char *label, int v)
{
    char buf[40], num[10];
    scopy(buf, label);
    num_to_str(num, v); scat(buf, num);
    draw_line(row, buf, C_TXT);
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " COMIDOS ");
    num_to_str(num, eaten_guardians); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_level_msg(void)
{
    clear_screen();
    draw_line(1, "LABIRINTO LIMPO", C_TXT);
    draw_num_line(3, "NIVEL ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static void level_cleared(void)
{
    completed++;
    level++;
    game_state = 4;
    state_timer = 50;
    draw_level_msg();
    sfx_fanfare();
}

static void die_player(int cause)
{
    if (game_state != 2)
        return;
    last_death_cause = cause;
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3;
        mirror_score();
        draw_end();
        return;
    }
    reset_positions();          /* comida ja comida fica comida */
    draw_scene();
}

static void eat_guardian(int i)
{
    int pts = 200 << chain;
    if (chain < 3)
        chain++;
    eaten_guardians++;
    gstate[i] = 1;              /* renasce no centro */
    gtimer[i] = 120;
    add_score(pts);
    sfx_enc();
    redraw_cell(gx[i], gy[i]);
}

static void check_collisions(void)
{
    int i;
    for (i = 0; i < MAX_G; i++) {
        int same, swapped;
        if (gstate[i] != 0 || game_state != 2)
            continue;
        same = (gx[i] == px && gy[i] == py) ? 1 : 0;
        swapped = (gx[i] == pprevx && gy[i] == pprevy
                   && gprevx[i] == px && gprevy[i] == py)
                  ? 1 : 0;
        if (same || swapped) {
            if (fright_timer > 0)
                eat_guardian(i);
            else {
                die_player(1);
                return;
            }
        }
    }
}

static void step_player(void)
{
    int ox = px, oy = py;
    int v;
    if (want_dir >= 0 && can_go(px, py, want_dir))
        pdir = want_dir;
    if (pdir < 0)
        return;
    if (!can_go(px, py, pdir)) {
        pdir = -1;
        return;
    }
    pfacing = pdir;
    pprevx = px; pprevy = py;
    px += dir_dx[pdir];
    py += dir_dy[pdir];
    energy--;                   /* andar gasta energia */
    v = cell_at(px, py);
    if (v == 2) {               /* comida */
        cell[py * COLS + px] = 0;
        food_left--;
        eaten_food++;
        energy += 4;
        if (energy > 500) energy = 500;
        add_score(10);
        if ((eaten_food & 3) == 0)
            shot_sfx(180);
    } else if (v == 3) {        /* morango magico */
        int i;
        cell[py * COLS + px] = 0;
        strawberries++;
        energy += 60;
        if (energy > 500) energy = 500;
        add_score(50);
        fright_timer = 210 - level * 15;
        if (fright_timer < 90) fright_timer = 90;
        chain = 0;
        for (i = 0; i < MAX_G; i++)
            if (gstate[i] == 0 && gdir[i] < 4)
                gdir[i] = dir_rev[gdir[i]];
        sfx_enc();
        for (i = 0; i < MAX_G; i++)
            redraw_cell(gx[i], gy[i]);
    }
    redraw_cell(ox, oy);
    redraw_cell(px, py);
    draw_energy_bar();
    if (food_left <= 0) {
        level_cleared();
        return;
    }
    check_collisions();
    if (game_state == 2 && energy <= 0) {
        energy = 0;
        die_player(2);
    }
}

static int guardian_period(void)
{
    int p = 7 - level;          /* nivel 1: 6 quadros/casa */
    if (p < 4) p = 4;
    if (fright_timer > 0) p += 2;
    return p;
}

static void step_guardian(int i)
{
    int tx, ty, d, k, best, bestd, options;
    int ox, oy;
    if (gstate[i] == 1) {       /* renascendo no centro */
        if (--gtimer[i] <= 0) {
            ox = gx[i]; oy = gy[i];
            gx[i] = start_gx[0]; gy[i] = start_gy[0];
            gprevx[i] = gx[i]; gprevy[i] = gy[i];
            gdir[i] = 255;
            gstate[i] = 0;
            gtimer[i] = guardian_period();
            redraw_cell(ox, oy);
            redraw_cell(gx[i], gy[i]);
            check_collisions();
        }
        return;
    }
    if (grace_timer > 0)
        return;
    if (--gtimer[i] > 0)
        return;
    gtimer[i] = guardian_period();
    /* alvo por guardiao */
    tx = px; ty = py;
    if (i == 1 && pdir >= 0) {
        tx = px + dir_dx[pdir] * 3;
        ty = py + dir_dy[pdir] * 3;
    } else if (i == 2) {
        tx = px + (px - gx[0]);
        ty = py + (py - gy[0]);
    } else if (i == 3) {
        int dist = px - gx[i];
        if (dist < 0) dist = -dist;
        if (py - gy[i] > dist || gy[i] - py > dist) {
            dist = py - gy[i];
            if (dist < 0) dist = -dist;
        }
        if (dist < 6) { tx = 1; ty = 19; }  /* foge p/ o canto */
    }
    options = 0;
    for (d = 0; d < 4; d++) {
        if (gdir[i] < 4 && d == dir_rev[gdir[i]])
            continue;
        if (can_go(gx[i], gy[i], d))
            options++;
    }
    best = -1;
    bestd = fright_timer > 0 ? -1 : 999;
    for (k = 0; k < 4; k++) {
        int nx, ny, dist;
        d = (k + i + (frame_no >> 3)) & 3;
        if (options > 0 && gdir[i] < 4 && d == dir_rev[gdir[i]])
            continue;
        if (!can_go(gx[i], gy[i], d))
            continue;
        nx = gx[i] + dir_dx[d];
        ny = gy[i] + dir_dy[d];
        dist = nx - tx;
        if (dist < 0) dist = -dist;
        if (ny - ty > 0) dist += ny - ty;
        else dist += ty - ny;
        if (fright_timer > 0) {         /* brilhante foge */
            if (dist > bestd) { bestd = dist; best = d; }
        } else {
            if (dist < bestd) { bestd = dist; best = d; }
        }
    }
    if (best < 0)
        return;
    ox = gx[i]; oy = gy[i];
    gprevx[i] = ox; gprevy[i] = oy;
    gdir[i] = (unsigned char)best;
    gx[i] = (unsigned char)(ox + dir_dx[best]);
    gy[i] = (unsigned char)(oy + dir_dy[best]);
    redraw_cell(ox, oy);
    redraw_cell(gx[i], gy[i]);
    check_collisions();
}

static void step_game(int input)
{
    int i;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (input & MOVE_RIGHT) want_dir = 0;
    if (input & MOVE_LEFT) want_dir = 1;
    if (input & MOVE_DOWN) want_dir = 2;
    if (input & MOVE_UP) want_dir = 3;
    if (--ptimer <= 0) {
        ptimer = level >= 4 ? 3 : 4;
        step_player();
        if (game_state != 2)
            return;
    }
    for (i = 0; i < MAX_G; i++) {
        step_guardian(i);
        if (game_state != 2)
            return;
    }
    if (fright_timer > 0) {
        fright_timer--;
        if ((frame_no & 7) == 0 || fright_timer == 0)
            for (i = 0; i < MAX_G; i++)
                redraw_cell(gx[i], gy[i]);
        if (fright_timer == 0)
            chain = 0;
    }
    if (hud_dirty)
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
    int i;
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    px = 7; py = 19; pdir = -1; want_dir = -1; pfacing = 0;
    pprevx = px; pprevy = py;
    energy = 350; food_left = 0; fright_timer = 0; chain = 0;
    eaten_food = 0; strawberries = 0; eaten_guardians = 0;
    deaths = 0; completed = 0; last_death_cause = 0;
    grace_timer = 0; games = 0; state_timer = 0; frame_no = 0;
    next_bonus_life = 10000; maze_no = 0; paused = 0;
    hud_dirty = 0; sound_timer = 0; ptimer = 4;
    for (i = 0; i < MAX_G; i++) {
        gx[i] = 7; gy[i] = 9; gdir[i] = 255; gstate[i] = 0;
        gprevx[i] = 7; gprevy[i] = 9; gtimer[i] = 6;
        start_gx[i] = 7; start_gy[i] = 9;
    }
    start_px = 7; start_py = 19;
    for (i = 0; i < COLS * ROWS; i++)
        cell[i] = 0;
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
        int input;
        poll_input();
        input = read_input();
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
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                game_state = 2;
                load_level();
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
                step_game(input);
            }
        }
        frame_wait();
    }
    return 0;
}
