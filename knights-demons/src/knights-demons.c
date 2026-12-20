/*
 * KNIGHTS + DEMONS ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -----------------------------------------------------
 * Knights & Demons (Kabuto Factory, edicao ZX81 16K
 * confirmada em descricoes publicas, 2013): variante de
 * Lights Out - tabuleiro de pecas cavaleiro/demonio,
 * tocar uma peca inverte ela e as vizinhas ortogonais
 * (cruz), objetivo deixar todas iguais, lancas (pikes)
 * limitadas invertem uma peca so e nao repoem entre
 * tabuleiros, relogio por tabuleiro, medidor com a
 * serpente de duas cabecas desloca conforme o tabuleiro
 * fecha em cavaleiros ou demonios e chegar a uma ponta
 * encerra pelo bem ou pelo mal; tres dificuldades.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes; nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som foi copiado. Adaptacoes
 * (tabuleiro 5x5, numeros de tempo/lancas/embaralhamento
 * e medidor -5..+5) no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 33 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo (-subtype=gaming,
 * TLOAD, pagina reinicializada, placar espelhado, IRQ
 * da ROM nao encadeada, tick proprio de 368 Hz), matriz
 * direto pelo AY com reg7 reescrito a cada varredura,
 * desenho incremental, quem comeca escolhe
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

/* ---------------- o jogo ----------------------------------------
 * Knights & Demons (Kabuto Factory, ZX81, 2013): variante
 * de Lights Out. Tocar inverte a peca e as vizinhas em
 * cruz; deixar todas iguais fecha o tabuleiro; lanca
 * inverte uma peca so, e limitada e nao repoe; relogio
 * por tabuleiro; medidor -5..+5 anda para o lado de quem
 * fechou e na ponta encerra pelo bem ou pelo mal. */
#if defined(SG6)
#define C_KBG 0
#define C_KFG 1
#define C_KDT 3
#define C_DBG 3
#define C_DFG 2
#define C_DDT 1
#define C_CUR 1
#define C_CUR2 4
#elif defined(MONO)
#define C_KBG 1
#define C_KFG 0
#define C_KDT 1
#define C_DBG 0
#define C_DFG 1
#define C_DDT 0
#define C_CUR 0
#define C_CUR2 1
#else
#define C_KBG 0
#define C_KFG 1
#define C_KDT 3
#define C_DBG 3
#define C_DFG 2
#define C_DDT 1
#define C_CUR 1
#define C_CUR2 2
#endif

#define BW 5
#define BH 5
#define BX 16
#define BY 38
#define CW 20
#define CH 24

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 rodada */
int difficulty;   /* 0 facil 1 normal 2 dificil */
int board_no, score, hi_score, pikes, time_left;
int moves, balance, completed, ending, paused, frame_no;
int cursor_x, cursor_y, last_result, pike_uses, scramble_n;
int state_timer, msg_code, msg_timer, games;
unsigned char tiles[BW * BH];
static int hud_dirty, meter_dirty, sound_timer, msg_drawn;
static int time_dirty;
static int fire_prev, move_timer;
static unsigned int rng_state;

static const unsigned char diff_scramble[3] = {4, 8, 14};
static const unsigned char diff_pikes[3] = {3, 5, 8};
static const int diff_time[3] = {120, 180, 240};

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
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif

/* ---------------- desenho das pecas ----------------------------- */
/* val 1 = cavaleiro (elmo, viseira, escudo com cruz)
 * val 0 = demonio (chifres, olhos, presas) - desenho proprio */
static void draw_tile_at(int x, int y, int val)
{
#ifdef SG6
    /* peca em elementos 10x6, alinhada aos bytes 2x3 */
    int ex = x >> 1, ey = y >> 2;
    if (val) {
        rect_el(ex, ey, 10, 6, C_KBG);
        rect_el(ex + 4, ey, 2, 1, C_KDT);       /* penacho */
        rect_el(ex + 2, ey + 1, 6, 2, C_KFG);   /* elmo */
        rect_el(ex + 3, ey + 2, 4, 1, C_BG);    /* viseira */
        rect_el(ex + 2, ey + 3, 6, 3, C_KFG);   /* escudo */
        rect_el(ex + 4, ey + 3, 2, 3, C_KDT);   /* cruz */
    } else {
        rect_el(ex, ey, 10, 6, C_DBG);
        rect_el(ex, ey, 2, 2, C_DDT);           /* chifres */
        rect_el(ex + 8, ey, 2, 2, C_DDT);
        rect_el(ex + 2, ey + 1, 6, 4, C_DFG);   /* cabeca */
        rect_el(ex + 3, ey + 2, 1, 1, C_BG);    /* olhos */
        rect_el(ex + 6, ey + 2, 1, 1, C_BG);
        rect_el(ex + 3, ey + 4, 4, 1, C_BG);    /* boca */
        rect_el(ex + 3, ey + 5, 4, 1, C_DFG);   /* corpo */
    }
    return;
#endif
    if (val) {
        rect(x, y, CW, CH, C_KBG);
        rect(x + 8, y + 1, 4, 5, C_KDT);      /* penacho */
        rect(x + 6, y + 5, 8, 8, C_KFG);      /* elmo */
        rect(x + 7, y + 9, 6, 2, C_BG);       /* viseira */
        rect(x + 5, y + 14, 10, 8, C_KFG);    /* escudo */
        rect(x + 9, y + 14, 2, 8, C_KDT);     /* cruz */
        rect(x + 6, y + 17, 8, 2, C_KDT);
    } else {
        rect(x, y, CW, CH, C_DBG);
        rect(x + 2, y + 1, 4, 6, C_DDT);      /* chifres */
        rect(x + 14, y + 1, 4, 6, C_DDT);
        rect(x + 5, y + 5, 10, 11, C_DFG);    /* cabeca */
        rect(x + 7, y + 9, 2, 2, C_DDT);      /* olhos */
        rect(x + 11, y + 9, 2, 2, C_DDT);
        rect(x + 7, y + 13, 6, 2, C_DDT);     /* boca/presas */
        rect(x + 6, y + 17, 8, 5, C_DFG);     /* corpo */
    }
}

static void draw_cell(int cx, int cy)
{
    int x = BX + cx * CW, y = BY + cy * CH;
    draw_tile_at(x, y, tiles[cy * BW + cx]);
    if (cx == cursor_x && cy == cursor_y) {
#ifdef SG6
        int ex = x >> 1, ey = y >> 2;
        rect_el(ex, ey, 10, 1, C_CUR);
        rect_el(ex, ey + 5, 10, 1, C_CUR);
        rect_el(ex, ey, 1, 6, C_CUR);
        rect_el(ex + 9, ey, 1, 6, C_CUR);
        return;
#endif
        /* moldura dupla: visivel sobre qualquer peca */
        rect(x, y, CW, 2, C_CUR);
        rect(x, y + CH - 2, CW, 2, C_CUR);
        rect(x, y, 2, CH, C_CUR);
        rect(x + CW - 2, y, 2, CH, C_CUR);
        rect(x + 2, y + 2, CW - 4, 2, C_CUR2);
        rect(x + 2, y + CH - 4, CW - 4, 2, C_CUR2);
        rect(x + 2, y + 2, 2, CH - 4, C_CUR2);
        rect(x + CW - 4, y + 2, 2, CH - 4, C_CUR2);
    }
}

static void draw_board(void)
{
    int cx, cy;
    rect(BX - 2, BY - 2, BW * CW + 4, 2, C_TXT);
    rect(BX - 2, BY + BH * CH, BW * CW + 4, 2, C_TXT);
    rect(BX - 2, BY - 2, 2, BH * CH + 4, C_TXT);
    rect(BX + BW * CW, BY - 2, 2, BH * CH + 4, C_TXT);
    for (cy = 0; cy < BH; cy++)
        for (cx = 0; cx < BW; cx++)
            draw_cell(cx, cy);
}

static void draw_meter(void)
{
    int mx = 24 + (balance + 5) * 8;
    rect(0, 16, 128, 18, C_BG);
    rect(16, 23, 8, 6, C_DBG);        /* ponta demonios */
    rect(104, 23, 8, 6, C_KBG);       /* ponta cavaleiros */
    rect(24, 25, 80, 2, C_TXT);
    rect(62, 21, 4, 10, C_TXT);       /* centro */
    rect(mx - 2, 19, 5, 13, C_CUR);   /* serpente */
    rect(mx - 2, 19, 5, 3, C_DBG);
    meter_dirty = 0;
}

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect_el(0, 0, 64, 4, C_BG);
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 1, buf, C_TXT);
    scopy(buf, "T");
    num_to_str(num, time_left); scat(buf, num);
    mini_text(24, 1, buf, C_TXT);
    scopy(buf, "L");
    num_to_str(num, pikes); scat(buf, num);
    mini_text(42, 1, buf, C_TXT);
    scopy(buf, "Q");
    num_to_str(num, board_no); scat(buf, num);
    mini_text(54, 1, buf, C_TXT);
#else
    rect(0, 0, 128, 15, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "TEMPO ");
    num_to_str(num, time_left); scat(buf, num);
    draw_text_xy(46, 2, buf, C_TXT, 1);
    scopy(buf, "QUADRO ");
    num_to_str(num, board_no); scat(buf, num);
    draw_text_xy(92, 2, buf, C_TXT, 1);
    scopy(buf, "LANCAS ");
    num_to_str(num, pikes); scat(buf, num);
    draw_text_xy(2, 9, buf, C_TXT, 1);
    scopy(buf, "JOGADAS ");
    num_to_str(num, moves); scat(buf, num);
    draw_text_xy(52, 9, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
    time_dirty = 0;
}

/* so o campo do relogio, a cada segundo */
static void draw_time(void)
{
    char buf[24], num[10];
#ifdef SG6
    rect_el(24, 1, 18, 3, C_BG);
    scopy(buf, "T");
    num_to_str(num, time_left); scat(buf, num);
    mini_text(24, 1, buf, C_TXT);
#else
    rect(46, 2, 42, 6, C_BG);
    scopy(buf, "TEMPO ");
    num_to_str(num, time_left); scat(buf, num);
    draw_text_xy(46, 2, buf, C_TXT, 1);
#endif
    time_dirty = 0;
}

static const char *msg_text(int code)
{
#ifdef SG6
    if (code == 1) return "IGUALE AS PECAS";
    if (code == 2) return "SEM LANCAS";
    if (code == 3) return "LANCA USADA";
#else
    if (code == 1) return "DEIXE TODAS AS PECAS IGUAIS!";
    if (code == 2) return "SEM LANCAS! RESOLVA NA CRUZ";
    if (code == 3) return "LANCA: INVERTE UMA PECA SO";
#endif
    return "";
}
static void set_msg(int code)
{
    msg_code = code;
    msg_timer = 120;
}
static void draw_msg(void)
{
    if (msg_code == msg_drawn)
        return;
    msg_drawn = msg_code;
#ifdef SG6
    rect_el(0, 44, 64, 4, C_BG);
    if (msg_code)
        mini_centered(44, msg_text(msg_code));
#else
    rect(0, 166, 128, 12, C_BG);
    if (msg_code)
        draw_small_centered(168, msg_text(msg_code));
#endif
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_meter();
    draw_board();
    msg_drawn = -1;
    draw_msg();
}

/* ---------------- regras ---------------------------------------- */
static void toggle_raw(int cx, int cy)
{
    if (cx < 0 || cy < 0 || cx >= BW || cy >= BH)
        return;
    tiles[cy * BW + cx] = tiles[cy * BW + cx] ? 0 : 1;
}
static void toggle_cross_raw(int cx, int cy)
{
    toggle_raw(cx, cy);
    toggle_raw(cx - 1, cy);
    toggle_raw(cx + 1, cy);
    toggle_raw(cx, cy - 1);
    toggle_raw(cx, cy + 1);
}

static int board_result(void)
{
    int i, knights = 0;
    for (i = 0; i < BW * BH; i++)
        if (tiles[i])
            knights++;
    if (knights == BW * BH)
        return 1;
    if (knights == 0)
        return -1;
    return 0;
}

static void draw_end(void);
static void game_over(void)
{
    game_state = 3;
    mirror_score();
    draw_end();
    if (ending == 1)
        sfx_fanfare();
    else
        sfx_doom();
}

static void draw_round_msg(void)
{
    clear_screen();
    draw_line(2, "QUADRO FECHADO!", C_TXT);
    draw_line(3, last_result > 0 ? "CAVALEIROS +1"
                                 : "DEMONIOS +1", C_TXT);
    draw_meter();
#ifdef SG6
    mini_centered(40, "PROXIMO QUADRO");
#else
    draw_small_centered(150, "PROXIMO QUADRO...");
#endif
}

static void setup_board(void);
static void complete_board(int result)
{
    completed++;
    last_result = result;
    balance += result;
    score += 100 + time_left;
    mirror_score();
    hud_dirty = 1;
    meter_dirty = 1;
    if (balance >= 5) {
        ending = 1;
        game_over();
        return;
    }
    if (balance <= -5) {
        ending = 2;
        game_over();
        return;
    }
    game_state = 4;
    state_timer = 60;
    draw_round_msg();
    sfx_enc();
}

static void check_complete(void)
{
    int r = board_result();
    if (r != 0)
        complete_board(r);
}

static void press_cross(void)
{
    int cx = cursor_x, cy = cursor_y;
    toggle_cross_raw(cx, cy);
    moves++;
    hud_dirty = 1;
    draw_cell(cx, cy);
    if (cx > 0) draw_cell(cx - 1, cy);
    if (cx < BW - 1) draw_cell(cx + 1, cy);
    if (cy > 0) draw_cell(cx, cy - 1);
    if (cy < BH - 1) draw_cell(cx, cy + 1);
    sfx_ok();
    check_complete();
}

static void use_pike(void)
{
    if (game_state != 2 || paused)
        return;
    if (pikes <= 0) {
        set_msg(2);
        sfx_bad();
        draw_msg();
        return;
    }
    pikes--;
    pike_uses++;
    moves++;
    hud_dirty = 1;
    toggle_raw(cursor_x, cursor_y);
    draw_cell(cursor_x, cursor_y);
    set_msg(3);
    sfx_enc();
    check_complete();
}

/* embaralha aplicando toques em cruz a partir do quadro
 * todo cavaleiro: sempre tem solucao (desfazer os toques) */
static void setup_board(void)
{
    int i, n;
    for (i = 0; i < BW * BH; i++)
        tiles[i] = 1;
    n = diff_scramble[difficulty] + (board_no - 1) * 2;
    if (n > diff_scramble[difficulty] + 10)
        n = diff_scramble[difficulty] + 10;
    scramble_n = n;
    for (i = 0; i < n; i++)
        toggle_cross_raw((int)(rnd() % BW), (int)(rnd() % BH));
    if (board_result() != 0)
        toggle_cross_raw(2, 2);
    cursor_x = 2;
    cursor_y = 2;
    time_left = diff_time[difficulty];
    frame_no = 0;
    move_timer = 0;
    fire_prev = 0;
    paused = 0;
    set_msg(1);
    hud_dirty = 1;
    meter_dirty = 1;
    game_state = 2;
    draw_scene();
}

static void setup_game(void)
{
    rng_state = 0xACE1U + (unsigned int)ticks
              + (unsigned int)games * 977U;
    games++;
    score = 0;
    board_no = 1;
    balance = 0;
    moves = 0;
    completed = 0;
    ending = 0;
    pike_uses = 0;
    last_result = 0;
    pikes = diff_pikes[difficulty];
    mirror_score();
    setup_board();
    sfx_enc();
}

static void step_game(int input, int fire_held)
{
    int dx = 0, dy = 0, ox, oy, fire_edge;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (frame_no % 30 == 0) {
        time_left--;
        time_dirty = 1;
        if (time_left <= 0) {
            time_left = 0;
            ending = 0;
            game_over();
            return;
        }
    }
    if (msg_timer > 0 && --msg_timer == 0)
        msg_code = 0;

    fire_edge = 0;
    if (fire_held && !fire_prev)
        fire_edge = 1;
    fire_prev = fire_held;

    /* joystick: baixo+fogo = lanca (sem mover o cursor) */
    if (fire_edge && control_joystick_mode && input_down_held) {
        use_pike();
        if (game_state != 2)
            return;
        draw_msg();
        if (hud_dirty)
            draw_hud();
        return;
    }

    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    else if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    if (move_timer > 0)
        move_timer--;
    if ((dx != 0 || dy != 0) && move_timer <= 0) {
        ox = cursor_x; oy = cursor_y;
        cursor_x += dx;
        cursor_y += dy;
        if (cursor_x < 0) cursor_x = 0;
        if (cursor_x >= BW) cursor_x = BW - 1;
        if (cursor_y < 0) cursor_y = 0;
        if (cursor_y >= BH) cursor_y = BH - 1;
        if (cursor_x != ox || cursor_y != oy) {
            draw_cell(ox, oy);
            draw_cell(cursor_x, cursor_y);
        }
        move_timer = 4;
    }

    if (fire_edge) {
        press_cross();
        if (game_state != 2)
            return;
    }
    draw_msg();
    if (hud_dirty)
        draw_hud();
    else if (time_dirty)
        draw_time();
    if (meter_dirty)
        draw_meter();
}

/* ---------------- telas ----------------------------------------- */
static const char *diff_name(int d)
{
    if (d == 0) return "FACIL";
    if (d == 2) return "DIFICIL";
    return "NORMAL";
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
#ifdef SG6
    draw_small_centered(0, "KNIGHTS+DEMONS");
#else
    draw_text_xy(8, 4, "KNIGHTS+DEMONS", C_TXT, 2);
#endif
    draw_tile_at(24, 48, 1);
    draw_tile_at(84, 48, 0);
#ifdef SG6
    mini_centered(24, diff_name(difficulty));
    mini_centered(32, "F N D NIVEL");
    mini_centered(38, "H AJUDA");
    mini_centered(44, "M FOGO COMECA");
#else
    scopy(buf, "NIVEL ");
    scat(buf, diff_name(difficulty));
    scat(buf, "   RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(92, buf);
    draw_small_centered(108, "F FACIL  N NORMAL  D DIFICIL");
    draw_small_centered(124, "IGUALE TODAS AS PECAS");
    draw_small_centered(140, "M COMECA  FOGO  H AJUDA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "TOQUE INVERTE CRUZ");
    draw_small_centered(19, "IGUALE AS PECAS");
    draw_small_centered(26, "L LANCA UMA PECA");
    draw_small_centered(33, "M FOGO VOLTA");
#else
    draw_small_centered(40, "TOCAR INVERTE A PECA E A CRUZ");
    draw_small_centered(54, "DEIXE TODAS CAVALEIROS");
    draw_small_centered(68, "OU TODAS DEMONIOS");
    draw_small_centered(82, "FECHAR MOVE A SERPENTE");
    draw_small_centered(96, "NA PONTA O BEM OU O MAL VENCE");
    draw_small_centered(118, "7 6 5 8 CURSOR  M TOCA  L LANCA");
    draw_small_centered(132, "ENTER PAUSA  T TITULO  M VOLTA");
    draw_small_centered(150, "LANCA NAO REPETE ENTRE QUADROS");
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
    clear_screen();
    draw_meter();
    if (ending == 1)
        draw_line(0, "O BEM VENCEU!", C_TXT);
    else if (ending == 2)
        draw_line(0, "O MAL VENCEU!", C_TXT);
    else
        draw_line(0, "TEMPO ESGOTADO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    draw_num_line(3, "QUADROS ", completed);
    draw_num_line(4, "JOGADAS ", moves);
    draw_num_line(5, "RECORD ", hi_score);
#ifdef SG6
    mini_centered(44, "M FOGO VOLTA");
#else
    draw_small_centered(168, "M OU FOGO VOLTA");
#endif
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
    difficulty = 1;
    board_no = 1;
    score = 0;
    hi_score = 0;
    pikes = diff_pikes[1];
    time_left = diff_time[1];
    moves = 0;
    balance = 0;
    completed = 0;
    ending = 0;
    paused = 0;
    frame_no = 0;
    cursor_x = 2;
    cursor_y = 2;
    last_result = 0;
    pike_uses = 0;
    scramble_n = 0;
    state_timer = 0;
    msg_code = 0;
    msg_timer = 0;
    games = 0;
    for (i = 0; i < BW * BH; i++)
        tiles[i] = 1;
    hud_dirty = 0;
    time_dirty = 0;
    meter_dirty = 0;
    sound_timer = 0;
    msg_drawn = -1;
    fire_prev = 0;
    move_timer = 0;
    rng_state = 0xACE1U;
    game_state = 0;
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
        int input, fire_held;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        if (game_state == 0) {
            if (ev_char == 'F') {
                difficulty = 0;
                draw_title();
            } else if (ev_char == 'N') {
                difficulty = 1;
                draw_title();
            } else if (ev_char == 'D') {
                difficulty = 2;
                draw_title();
            } else if (ev_char == 'H') {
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
                board_no++;
                setup_board();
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
                if (ev_char == 'L') {
                    use_pike();
                    if (game_state == 2) {
                        draw_msg();
                        if (hud_dirty)
                            draw_hud();
                    }
                } else
                    step_game(input, fire_held);
            }
        }
        frame_wait();
    }
    return 0;
}
