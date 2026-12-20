/*
 * GALACTIC TROOPER ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era Galactic Warriors, mas as
 * descricoes publicas mostram Galactic Warriors apenas no
 * ZX Spectrum 16K (Abacus, 1984, Michael Lee), sem edicao
 * ZX81. Substituto: Galactic Trooper (Romik, ZX81 16K),
 * confirmado em descricoes publicas (Sinclair Library e
 * resenha contemporanea reproduzida la): as naves de
 * desembarque da forca galactica ficam em formacao em
 * colunas no topo da tela e voce move sua nave pelo rodape
 * tentando destruir o maximo da forca antes de ser
 * obliterado; a nave-mae servindo a forca vale 500 pontos
 * e passeia acima das fileiras; drones valem 20 se
 * atingidos antes de descer e 40 se apanhados no ar; os
 * discos (naves de desembarque) tem pontuacao misteriosa;
 * nave extra aos 10000 pontos; tres niveis de habilidade e
 * a dificuldade aumenta conforme se joga; se uma nave de
 * desembarque tocar o solo, voce perde sua base de tiro.
 * Recriacao original, do zero em C (z88dk, +mc1000), a
 * partir dessas descricoes; nenhuma ROM baixada, nenhum
 * codigo/desenho/som copiado. Adaptacoes declaradas no
 * README (grade 6x3, valores do misterio, bombas, 3 bases,
 * drone que pousa volta a formacao, taxas).
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 30 do conjunto ZX 81 - MC 1000. Modo de jogo
 * do MC-1000 (IRQ da ROM nao encadeada, tick proprio de
 * 368 Hz, placar espelhado), matriz direto pelo AY com
 * reg7 reescrito a cada varredura, desenho incremental,
 * quem comeca escolhe teclado/joystick (Q e o baixo do
 * joystick 1). Tres versoes do mesmo fonte: CG6 colorida
 * 128x192/4 cores CSS=0 ($80=$98), fiel RG6/HGR mono
 * 256x192 (-DMONO, $80=$9E) e blocos SG6 64x48 (-DSG6,
 * $80=$60, letras de bloco; A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6). BSS < $4000.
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
#define C_LANDER  0
#define C_HAZARD  3
#define C_MOTHER  1
#define C_PAD     0
#define C_ASTRO   1
#define C_SAUCER  3
#define C_SHOT    1
#define C_BOMB    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_LANDER  0
#define C_HAZARD  0
#define C_MOTHER  0
#define C_PAD     0
#define C_ASTRO   0
#define C_SAUCER  0
#define C_SHOT    0
#define C_BOMB    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_LANDER  0
#define C_HAZARD  3
#define C_MOTHER  1
#define C_PAD     0
#define C_ASTRO   1
#define C_SAUCER  3
#define C_SHOT    1
#define C_BOMB    3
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
    if (w <= 0 || h <= 0 || x >= 128 || y >= 192)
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
static const unsigned char sfx_notes[4][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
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
    if (kind == 3) {
        ay_noise(12, 8);
        beep(510, 9, 6);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(0)
#define sfx_fanfare() sfx(2)
#define sfx_doom()    sfx(3)

/* ---------------- o jogo ----------------------------------------
 * Formacao de drones em colunas no topo (6 colunas x 3
 * fileiras, adaptacao). Drones descem um a um rumo ao solo:
 * 20 pontos na formacao, 40 no ar. A nave-mae passeia acima
 * das fileiras e vale 500. O disco de desembarque desce
 * devagar com pontuacao misteriosa; se tocar o solo, perde-se
 * uma base de tiro (3 bases; adaptacao). Bombas dos drones e
 * do disco tambem destroem a base. Nave extra aos 10000.
 * Tres niveis no titulo (O/P); cada onda limpa traz formacao
 * nova e descidas/bombas mais frequentes. Drone que pousa
 * sem acertar a base volta a formacao (adaptacao). */
#define COLS 6
#define ROWS 3
#define NDRONE 18
#define MAX_BOMB 3
#define BASE_Y 166
#define GROUND_Y 178
#define MOTH_Y 22

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 recado */
int level, score, hi_score;        /* level = onda */
int px;                            /* base */
int lives, difficulty;             /* 0/1/2 niveis */
int drones_alive, kills, moth_kills, saucer_kills;
int bases_lost, shots_fired, extra_given, msg_kind;
int paused, frame_no, grace_timer, state_timer;
int pending_level, last_mystery;
int drop_timer, moth_timer, saucer_timer, bomb_timer;
int moth_x, moth_dir, moth_alive;
int saucer_x, saucer_y, saucer_alive, saucer_value;
int missile_x, missile_y, missile_alive;
int dx_[NDRONE], dy_[NDRONE];
unsigned char dstate[NDRONE];      /* 0 morto 1 formacao 2 descendo */
int bx[MAX_BOMB], by[MAX_BOMB];
unsigned char balive[MAX_BOMB];
static int hud_dirty, sound_timer, step_counter;
static unsigned int rng_state;

static const char *diff_names[3] = { "NIVEL 1", "NIVEL 2", "NIVEL 3" };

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

static void shot_sfx_extra(void);

static void add_score(int n)
{
    score += n;
    if (score < 0)
        score = 0;
    if (score > 30000)
        score = 30000;
    if (!extra_given && score >= 10000) {
        extra_given = 1;
        lives++;
        shot_sfx_extra();
    }
    mirror_score();
    hud_dirty = 1;
}

static void center_line(int y, const char *s)
{
    int x;
#ifdef SG6
    x = (64 - slen(s) * 4) / 2;
    y = y >> 2;
#else
    x = (128 - slen(s) * 4) / 2;
#endif
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
}

#ifdef SG6
static const char mini_chars[] = "BOPV0123456789";
static const unsigned char mini[14][3] = {
    {6,7,6},{2,5,2},{6,7,4},{5,2,2},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col, i;
    const unsigned char *g;
    for (; *s; s++) {
        g = 0;
        for (i = 0; mini_chars[i]; i++)
            if (mini_chars[i] == *s)
                g = mini[i];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void count_drones(void)
{
    int i;
    drones_alive = 0;
    for (i = 0; i < NDRONE; i++)
        if (dstate[i])
            drones_alive++;
}

static void hud_item(int x, const char *label, int v)
{
    char buf[16], num[10];
    scopy(buf, label);
    num_to_str(num, v); scat(buf, num);
#ifdef SG6
    mini_text(x, 0, buf, C_TXT);
#else
    draw_text_xy(x, 2, buf, C_TXT, 1);
#endif
}

static void draw_hud(void)
{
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
    hud_item(1, "P", score);
    hud_item(33, "O", level);
    hud_item(49, "V", lives);
#else
    rect(0, 0, 128, 12, C_BG);
    hud_item(2, "PTS ", score);
    hud_item(62, "OND ", level);
    hud_item(98, "VID ", lives);
#endif
    hud_dirty = 0;
}

static void draw_shape(int x, int y, const signed char *t)
{
    while (t[2]) {
        rect(x + t[0], y + t[1], t[2], t[3],
             (unsigned char)t[4]);
        t += 5;
    }
}
static const signed char base_shape[] = {
    -9,4,19,6,C_LANDER, -6,0,13,4,C_TXT,
    -2,-6,5,6,C_HAZARD, -9,10,5,2,C_HAZARD,
    5,10,5,2,C_HAZARD, 0,0,0,0,0
};
static const signed char drone_shape[] = {
    -6,-4,4,3,C_HAZARD, 3,-4,4,3,C_HAZARD,
    -4,-1,9,4,C_TXT, -2,3,5,3,C_HAZARD,
    -1,-1,3,2,C_BG, 0,0,0,0,0
};
static const signed char moth_shape[] = {
    -12,-3,25,4,C_MOTHER, -8,1,17,4,C_HAZARD,
    -3,-6,7,3,C_TXT, -10,5,4,2,C_TXT,
    7,5,4,2,C_TXT, 0,0,0,0,0
};
static const signed char saucer_shape[] = {
    -4,-5,9,3,C_TXT, -8,-2,17,4,C_SAUCER,
    -5,2,11,3,C_MOTHER, -1,5,3,2,C_HAZARD,
    0,0,0,0,0
};

static int col_x(int i) { return 18 + (i % COLS) * 18; }
static int row_y(int i) { return 34 + (i / COLS) * 15; }

static void draw_base(void)
{
    draw_shape(px, BASE_Y, base_shape);
}

static void draw_ground(void)
{
    int i;
    rect(0, GROUND_Y, 128, 14, C_PAD);
    for (i = 0; i < 8; i++)
        rect(6 + i * 16, GROUND_Y + 4, 5, 2, C_BG);
}

static void draw_drone_at(int x, int y)
{
    draw_shape(x, y, drone_shape);
}

static void erase_area(int x, int y, int w, int h)
{
    rect(x, y, w, h, C_BG);
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    draw_hud();
    draw_ground();
    for (i = 0; i < NDRONE; i++) {
        if (dstate[i] == 1)
            draw_drone_at(col_x(i), row_y(i));
        else if (dstate[i] == 2)
            draw_drone_at(dx_[i], dy_[i]);
    }
    if (moth_alive)
        draw_shape(moth_x, MOTH_Y, moth_shape);
    if (saucer_alive)
        draw_shape(saucer_x, saucer_y, saucer_shape);
    for (i = 0; i < MAX_BOMB; i++)
        if (balive[i])
            rect(bx[i] - 1, by[i], 3, 6, C_BOMB);
    if (missile_alive)
        rect(missile_x - 1, missile_y, 3, 8, C_SHOT);
    draw_base();
}

static int drop_interval(void)
{
    int n = 170 - difficulty * 40 - level * 9;
    if (n < 42)
        n = 42;
    return n + (int)(rnd() & 31);
}

static int bomb_interval(void)
{
    int n = 125 - difficulty * 24 - level * 6;
    if (n < 38)
        n = 38;
    return n + (int)(rnd() & 31);
}

static void clear_field(void)
{
    int i;
    for (i = 0; i < NDRONE; i++)
        if (dstate[i] == 2)
            dstate[i] = 1;
    for (i = 0; i < MAX_BOMB; i++)
        balive[i] = 0;
    saucer_alive = 0;
    missile_alive = 0;
    count_drones();
}

static void load_wave(void)
{
    int i;
    px = 64;
    for (i = 0; i < NDRONE; i++)
        dstate[i] = 1;
    moth_alive = 0;
    grace_timer = 25;
    drop_timer = drop_interval();
    bomb_timer = bomb_interval();
    moth_timer = 420;
    saucer_timer = 650;
    step_counter = 0;
    clear_field();
    hud_dirty = 1;
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    score = 0;
    lives = 3;
    kills = 0;
    moth_kills = 0;
    saucer_kills = 0;
    bases_lost = 0;
    shots_fired = 0;
    extra_given = 0;
    paused = 0;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_wave();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "GALACTIC", C_TXT);
    draw_line(1, "TROOPER", C_TXT);
    px = 64;
    level = 1;
    lives = 3;
    for (i = 0; i < NDRONE; i++)
        dstate[i] = 1;
    moth_alive = 1;
    moth_x = 64;
    saucer_alive = 0;
    missile_alive = 0;
    for (i = 0; i < MAX_BOMB; i++)
        balive[i] = 0;
    count_drones();
#ifdef SG6
    draw_shape(moth_x, 52, moth_shape);
    for (i = 0; i < NDRONE; i++)
        draw_drone_at(col_x(i), 64 + (i / COLS) * 15);
#else
    draw_shape(moth_x, 46, moth_shape);
    for (i = 0; i < NDRONE; i++)
        draw_drone_at(col_x(i), 64 + (i / COLS) * 15);
#endif
    draw_ground();
#ifndef SG6
    draw_base();
#endif
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
#ifdef SG6
    center_line(108, buf);
    scopy(buf, "O P ");
    scat(buf, diff_names[difficulty]);
    center_line(132, buf);
    center_line(156, "H AJUDA M VAI");
#else
    center_line(112, buf);
    scopy(buf, "O P ");
    scat(buf, diff_names[difficulty]);
    center_line(128, buf);
    center_line(144, "H AJUDA");
    center_line(158, "M/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    center_line(40, "O P MOVE");
    center_line(60, "M ATIRA");
    center_line(80, "DRONE 20/40");
    center_line(100, "MAE 500");
    center_line(120, "DISCO ? PTS");
    center_line(140, "EXTRA 10000");
#else
    center_line(40, "O P OU 5 8 MOVE A BASE");
    center_line(60, "M/ESPACO ATIRA");
    center_line(80, "DRONE 20 - NO AR 40");
    center_line(100, "NAVE-MAE VALE 500");
    center_line(120, "DISCO PONTOS MISTERIO");
    center_line(140, "NAVE EXTRA AOS 10000");
#endif
    center_line(168, "M OU FOGO VOLTA");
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
    draw_line(0, "FIM DE JOGO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    draw_num_line(3, "DRONES ", kills);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_stage_msg(void)
{
    clear_screen();
    if (msg_kind == 1) {
        draw_line(1, "BASE PERDIDA!", C_TXT);
        draw_num_line(3, "BASES ", lives);
    } else {
        draw_line(1, "ONDA LIMPA!", C_TXT);
        draw_num_line(3, "ONDA ", pending_level);
    }
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void shot_sfx_extra(void)
{
    shot_sfx(45);
}

static void game_over(void)
{
    if (game_state != 2)
        return;
    game_state = 3;
    ay_tone(2, 0, 0);
    mirror_score();
    draw_end();
    sfx_doom();
}

static void lose_base(void)
{
    bases_lost++;
    lives--;
    msg_kind = 1;
    pending_level = level;
    game_state = 4;
    state_timer = 55;
    ay_tone(2, 0, 0);
    draw_stage_msg();
    sfx_doom();
}

static void wave_clear(void)
{
    msg_kind = 2;
    pending_level = level + 1;
    game_state = 4;
    state_timer = 55;
    ay_tone(2, 0, 0);
    draw_stage_msg();
    sfx_fanfare();
}

static void fire_missile(void)
{
    if (missile_alive)
        return;
    missile_alive = 1;
    missile_x = px;
    missile_y = BASE_Y - 14;
    shots_fired++;
    rect(missile_x - 1, missile_y, 3, 8, C_SHOT);
    shot_sfx(90);
}

static void move_base(int nx)
{
    int ox = px;
    if (nx < 10) nx = 10;
    if (nx > 118) nx = 118;
    if (nx == ox)
        return;
    px = nx;
    draw_base();
    if (nx > ox)
        erase_area(ox - 9, BASE_Y - 6, nx - ox, 18);
    else
        erase_area(nx + 10, BASE_Y - 6, ox - nx, 18);
    draw_ground();
    draw_base();
}

static int absdiff(int a, int b)
{
    int d = a - b;
    return d < 0 ? -d : d;
}

/* devolve 1 se o missil acertou algo */
static int missile_hits(void)
{
    int i;
    if (moth_alive && absdiff(missile_x, moth_x) <= 12
        && absdiff(missile_y, MOTH_Y) <= 7) {
        moth_alive = 0;
        moth_kills++;
        erase_area(moth_x - 13, MOTH_Y - 6, 27, 14);
        add_score(500);
        shot_sfx(50);
        return 1;
    }
    if (saucer_alive && absdiff(missile_x, saucer_x) <= 8
        && absdiff(missile_y, saucer_y) <= 7) {
        saucer_alive = 0;
        saucer_kills++;
        last_mystery = saucer_value;
        erase_area(saucer_x - 9, saucer_y - 6, 19, 14);
        add_score(saucer_value);
        shot_sfx(60);
        return 1;
    }
    for (i = 0; i < NDRONE; i++) {
        if (dstate[i] == 2
            && absdiff(missile_x, dx_[i]) <= 7
            && absdiff(missile_y, dy_[i]) <= 7) {
            dstate[i] = 0;
            kills++;
            erase_area(dx_[i] - 7, dy_[i] - 5, 15, 12);
            count_drones();
            add_score(40);
            shot_sfx(70);
            return 1;
        }
    }
    for (i = 0; i < NDRONE; i++) {
        if (dstate[i] == 1
            && absdiff(missile_x, col_x(i)) <= 7
            && absdiff(missile_y, row_y(i)) <= 7) {
            dstate[i] = 0;
            kills++;
            erase_area(col_x(i) - 7, row_y(i) - 5, 15, 12);
            count_drones();
            add_score(20);
            shot_sfx(80);
            return 1;
        }
    }
    return 0;
}

static void step_missile(void)
{
    if (!missile_alive)
        return;
    erase_area(missile_x - 1, missile_y, 3, 8);
    missile_y -= 6;
    if (missile_y < 13) {
        missile_alive = 0;
        hud_dirty = 1;
        return;
    }
    if (missile_hits()) {
        missile_alive = 0;
        return;
    }
    rect(missile_x - 1, missile_y, 3, 8, C_SHOT);
}

static void start_drop(void)
{
    int i, n, pick;
    n = 0;
    for (i = 0; i < NDRONE; i++)
        if (dstate[i] == 1)
            n++;
    if (!n)
        return;
    pick = (int)(rnd() % (unsigned int)n);
    for (i = 0; i < NDRONE; i++)
        if (dstate[i] == 1) {
            if (pick == 0) {
                dstate[i] = 2;
                dx_[i] = col_x(i);
                dy_[i] = row_y(i);
                return;
            }
            pick--;
        }
}

static void drop_bomb(void)
{
    int i, slot = -1, src = -1, n, pick;
    for (i = 0; i < MAX_BOMB; i++)
        if (!balive[i])
            slot = i;
    if (slot < 0)
        return;
    n = 0;
    for (i = 0; i < NDRONE; i++)
        if (dstate[i] == 2)
            n++;
    if (n) {
        pick = (int)(rnd() % (unsigned int)n);
        for (i = 0; i < NDRONE; i++)
            if (dstate[i] == 2) {
                if (pick == 0) {
                    src = i;
                    break;
                }
                pick--;
            }
        bx[slot] = dx_[src];
        by[slot] = dy_[src] + 7;
    } else if (saucer_alive) {
        bx[slot] = saucer_x;
        by[slot] = saucer_y + 8;
    } else {
        return;
    }
    balive[slot] = 1;
    rect(bx[slot] - 1, by[slot], 3, 6, C_BOMB);
}

/* passos lentos: drones descendo, disco, bombas, nave-mae.
 * Devolve 1 se a base foi perdida (estado ja mudou). */
static int step_slow(void)
{
    int i, ox, oy;
    step_counter++;
    /* nave-mae passeia acima das fileiras */
    if (moth_alive) {
        erase_area(moth_x - 13, MOTH_Y - 6, 27, 14);
        moth_x += moth_dir;
        if (moth_x >= 112)
            moth_dir = -1;
        if (moth_x <= 16)
            moth_dir = 1;
        draw_shape(moth_x, MOTH_Y, moth_shape);
    }
    if (step_counter & 1)
        return 0;
    /* drones descendo */
    for (i = 0; i < NDRONE; i++) {
        if (dstate[i] != 2)
            continue;
        ox = dx_[i];
        oy = dy_[i];
        dy_[i] += 2;
        if (grace_timer <= 0 && dy_[i] + 5 >= BASE_Y - 4
            && absdiff(dx_[i], px) < 11) {
            lose_base();
            return 1;
        }
        if (dy_[i] >= GROUND_Y - 5) {
            /* pousou sem acertar: volta a formacao */
            dstate[i] = 1;
            erase_area(ox - 7, oy - 5, 15, 13);
            draw_ground();
            draw_base();
            draw_drone_at(col_x(i), row_y(i));
            continue;
        }
        erase_area(ox - 7, oy - 5, 15, 12);
        draw_drone_at(dx_[i], dy_[i]);
    }
    /* disco de desembarque desce devagar */
    if (saucer_alive && (step_counter & 3) == 0) {
        erase_area(saucer_x - 9, saucer_y - 6, 19, 14);
        saucer_y += 2;
        if (saucer_y + 6 >= GROUND_Y) {
            saucer_alive = 0;
            lose_base();
            return 1;
        }
        draw_shape(saucer_x, saucer_y, saucer_shape);
    }
    /* bombas */
    for (i = 0; i < MAX_BOMB; i++) {
        if (!balive[i])
            continue;
        erase_area(bx[i] - 1, by[i], 3, 6);
        by[i] += 3;
        if (grace_timer <= 0 && by[i] + 6 >= BASE_Y - 4
            && by[i] < GROUND_Y
            && absdiff(bx[i], px) < 10) {
            balive[i] = 0;
            lose_base();
            return 1;
        }
        if (by[i] >= GROUND_Y - 2) {
            balive[i] = 0;
            draw_ground();
            draw_base();
            continue;
        }
        rect(bx[i] - 1, by[i], 3, 6, C_BOMB);
    }
    return 0;
}

static void step_game(int input, int fire_edge)
{
    int dx = 0;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (input & MOVE_LEFT) dx = -3;
    if (input & MOVE_RIGHT) dx = 3;
    move_base(px + dx);
    if (fire_edge)
        fire_missile();
    step_missile();
    if (game_state != 2)
        return;
    count_drones();
    if (drones_alive == 0) {
        wave_clear();
        return;
    }
    if (--drop_timer <= 0) {
        start_drop();
        drop_timer = drop_interval();
    }
    if (--bomb_timer <= 0) {
        drop_bomb();
        bomb_timer = bomb_interval();
    }
    if (!moth_alive && --moth_timer <= 0) {
        moth_alive = 1;
        moth_x = 16;
        moth_dir = 1;
        moth_timer = 520;
        draw_shape(moth_x, MOTH_Y, moth_shape);
    }
    if (!saucer_alive && --saucer_timer <= 0) {
        saucer_alive = 1;
        saucer_x = 18 + (int)(rnd() % 6) * 18;
        saucer_y = 96;
        saucer_value = 100 + (int)(rnd() % 5) * 50;
        saucer_timer = 700;
        draw_shape(saucer_x, saucer_y, saucer_shape);
    }
    if (step_slow())
        return;
    if (game_state == 2 && hud_dirty)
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
    int prev_fire = 0;
    level = 1;
    difficulty = 0;
    rng_state = 0xACE1U;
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
    input_reset();
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input, fire_held, fire_edge;
        int started = 0;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'O') {
                difficulty = difficulty == 0 ? 2 : difficulty - 1;
                draw_title();
            } else if (ev_char == 'P') {
                difficulty = difficulty == 2 ? 0 : difficulty + 1;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
                started = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
                started = 1;
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                if (msg_kind == 1 && lives <= 0) {
                    game_state = 2;
                    game_over();
                } else if (msg_kind == 2) {
                    level = pending_level;
                    game_state = 2;
                    load_wave();
                } else {
                    game_state = 2;
                    px = 64;
                    grace_timer = 40;
                    drop_timer = drop_interval();
                    bomb_timer = bomb_interval();
                    clear_field();
                    hud_dirty = 1;
                    draw_scene();
                }
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0;
                ay_tone(2, 0, 0);
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused)
                    center_line(96, "PAUSA");
                else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_edge);
            }
        }
        prev_fire = started ? 1 : fire_held;
        frame_wait();
    }
    return 0;
}
