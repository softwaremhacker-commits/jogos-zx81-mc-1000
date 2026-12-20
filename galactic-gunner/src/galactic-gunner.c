/*
 * GALACTIC GUNNER ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o titulo pedido para esta vaga,
 * Time Pilot, nao tem edicao ZX81 confirmada em
 * descricoes publicas - as listas de plataformas
 * trazem arcade (Konami, 1982) e portes para Atari
 * 2600, MSX e ColecoVision, sem ZX81. Por isso esta
 * conversao e de outro classico ZX81 confirmado e
 * ainda nao convertido neste conjunto (conferido na
 * lista do repositorio, sem repetir nenhum dos 164
 * anteriores nem os demais da sequencia 42):
 * Galactic Gunner (1983, Timex Computer Corporation,
 * ZX81 16K). Regras das descricoes publicas: jogo de
 * tiro espacial em que o jogador varre a vista da
 * galaxia e dispara lasers contra naves inimigas em
 * movimento, dentro de um limite de tempo e com
 * 25 tiros; cinco niveis de habilidade; cada nave
 * destruida vale 10 vezes o nivel de habilidade.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM baixada, nenhum codigo, desenho ou som do
 * original copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 42 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so as casas que
 * mudam), quem comeca escolhe teclado/joystick (Q e
 * o baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas.
 *
 * Adaptacoes declaradas: arena propria 20x15 casas
 * com mira movel e campo de estrelas que deriva;
 * limite de tempo proprio de 999 contagens; naves
 * inimigas atravessam a tela em fileiras, 5 na
 * primeira frota e 6 nas seguintes, mais rapidas
 * conforme o nivel; laser acerta a nave na casa da
 * mira ou nas casas vizinhas da mesma fileira;
 * frota destruida traz outra, ate acabarem os
 * 25 tiros ou o tempo.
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
#define C_MIRA    1
#define C_ENEMY   3
#define C_LASER  0
#define C_PLANET  0
#define C_STAR    2
#define C_TXT     1
#define C_ACC     1
#define C_DANGER  1
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_MIRA    0
#define C_ENEMY   0
#define C_LASER  0
#define C_PLANET  0
#define C_STAR    0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#define C_BORDER  0
#else
#define C_BG      2
#define C_MIRA    1
#define C_ENEMY   3
#define C_LASER  0
#define C_PLANET  0
#define C_STAR    1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  0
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01}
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

static const unsigned char font[45][5] = {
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {3,6,2,3,6},
    {3,4,7,4,7},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/$#";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

#ifndef SG6
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,(ix+4)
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
    ld b,a
    ld l,(ix+6)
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

#ifdef SG6
/* letras de bloco 3x3 (placar/painel SG6) */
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

/* linha de texto: apaga a faixa e escreve centrado.
 * row 0..11 nas telas de painel; no jogo, pos e o y
 * (pixels CG6/RG6, elementos SG6). */
static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(0, pos, 64, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row * 4, s, c);
#else
    text_at(row * 16, s, c);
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
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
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
        if (scan_line(0xFD) & 0x01) input |= MOVE_DOWN; /* A */
        if (scan_line(0xEF) & 0x08) {        /* espaco */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xFE) & 0x10) input |= MOVE_UP;
        if (scan_line(0xDF) & 0x20) input |= MOVE_DOWN;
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

static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* pilula */
    {128,5,96,5,64,5,48,12},            /* fanfarra */
    {64,3,96,3,192,6,255,4}             /* grave */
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
        beep(510, 9, 3);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)

/* ---------------- o jogo ----------------------------------------
 * Galactic Gunner: varrer a galaxia com a mira e
 * disparar o laser contra as naves inimigas em
 * movimento; 25 tiros, limite de tempo, cinco niveis
 * de habilidade, 10 x nivel por nave destruida. */

#define AW 20
#define AH 15
#define MAXE 6

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
int score, hi_score;
int level, games, frame_no, msg_id, banner_id;
int cross_x, cross_y;
int shots_left, time_left, kills, enemies_left;
int skill_cfg;          /* 1..5, no titulo (teclas 1-5) */
int end_reason;         /* 1 sem tiros 2 sem tempo */
int freeze_timer, freeze_kind;  /* 1 pronto 2 frota nova */
int enemy_x[MAXE], enemy_y[MAXE], enemy_alive[MAXE];
int enemy_dir[MAXE];
int laser_x, laser_y, laser_timer;
static int enemy_count, enemy_timer;
static int move_timer, prev_input, scroll_off;
static int scroll_timer, time_timer;
static int ignore_fire;
static unsigned int rng_state;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static int star_at(int cx, int cy, int off)
{
    unsigned int h = (unsigned int)((cx + off) * 37
                                    + cy * 91 + 13);
    h = h * 25173U;
    return ((h >> 9) & 15) == 0;
}

static int enemy_at(int cx, int cy)
{
    int i;
    for (i = 0; i < MAXE; i++)
        if (enemy_alive[i] && enemy_x[i] == cx
            && enemy_y[i] == cy)
            return i;
    return -1;
}

/* desenho de uma casa (incremental: so ela muda) */
static void draw_cell(int cx, int cy)
{
    int ei;
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return;
    ei = enemy_at(cx, cy);
#ifdef SG6
    {
        int x = 12 + cx * 2;
        int y = 6 + cy * 2;
        rect_el(x, y, 2, 2, C_BG);
        if (star_at(cx, cy, scroll_off))
            sg_plot_el(x, y, C_STAR);
        if (ei >= 0) {
            rect_el(x, y, 2, 2, C_ENEMY);
            sg_plot_el(x, y, C_BG);
            sg_plot_el(x + 1, y, C_BG);
        }
        if (laser_timer > 0 && cx == laser_x
            && cy > laser_y)
            sg_plot_el(x, y, C_LASER);
        if (laser_timer > 0 && cx == laser_x
            && cy == laser_y) {
            rect_el(x, y, 2, 2, C_LASER);
            sg_plot_el(x + 1, y + 1, C_BG);
        }
        if (cx == cross_x && cy == cross_y) {
            sg_plot_el(x, y, C_MIRA);
            sg_plot_el(x + 1, y, C_MIRA);
            sg_plot_el(x, y + 1, C_MIRA);
            sg_plot_el(x + 1, y + 1, C_MIRA);
            sg_plot_el(x, y, C_BG);
        }
    }
#else
    {
        int x = 4 + cx * 6;
        int y = 26 + cy * 6;
        rect(x, y, 6, 6, C_BG);
        if (star_at(cx, cy, scroll_off))
            rect(x + 2, y + 2, 1, 1, C_STAR);
        if (ei >= 0) {
            /* nave inimiga: disco com cupula */
            rect(x, y + 3, 6, 2, C_ENEMY);
            rect(x + 1, y + 2, 4, 3, C_ENEMY);
            rect(x + 2, y + 1, 2, 2, C_ENEMY);
            rect(x + 1, y + 4, 1, 1, C_BG);
            rect(x + 4, y + 4, 1, 1, C_BG);
        }
        if (laser_timer > 0 && cx == laser_x
            && cy > laser_y)
            rect(x + 2, y, 2, 6, C_LASER);
        if (laser_timer > 0 && cx == laser_x
            && cy == laser_y) {
            rect(x, y, 2, 2, C_LASER);
            rect(x + 4, y, 2, 2, C_LASER);
            rect(x + 2, y + 2, 2, 2, C_LASER);
            rect(x, y + 4, 2, 2, C_LASER);
            rect(x + 4, y + 4, 2, 2, C_LASER);
        }
        if (cx == cross_x && cy == cross_y) {
            /* mira: quatro cantos e ponto central */
            rect(x, y, 2, 1, C_MIRA);
            rect(x, y, 1, 2, C_MIRA);
            rect(x + 4, y, 2, 1, C_MIRA);
            rect(x + 5, y, 1, 2, C_MIRA);
            rect(x, y + 5, 2, 1, C_MIRA);
            rect(x, y + 4, 1, 2, C_MIRA);
            rect(x + 4, y + 5, 2, 1, C_MIRA);
            rect(x + 5, y + 4, 1, 2, C_MIRA);
            rect(x + 2, y + 2, 2, 2, C_MIRA);
        }
    }
#endif
}

static void redraw_around(int cx, int cy)
{
    draw_cell(cx, cy - 1);
    draw_cell(cx, cy + 1);
    draw_cell(cx, cy);
}

static void redraw_laser_column(void)
{
    int y;
    for (y = laser_y; y < AH; y++)
        redraw_around(laser_x, y);
}

static void small_text_at(int pos, const char *s,
                          unsigned char c)
{
#ifdef SG6
    text_at(pos, s, c);
#else
    int x;
    rect(0, pos, 128, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void draw_header(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "PTS ", score);
    pair(buf, " T", shots_left);
    pair(buf, " ", time_left);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", hi_score);
    pair(buf, " NIVEL ", skill_cfg);
    pair(buf, " FROTA ", level);
    pair(buf, " NAVES ", enemies_left);
    small_text_at(14, buf, C_ACC);
#endif
}

static const char *footer_cache;
static int footer_cache_mode;

static void draw_footer(void)
{
    const char *status;
    if (freeze_kind == 1)
        status = "PRONTO!";
    else if (freeze_kind == 2)
        status = "FROTA NOVA!";
    else if (msg_id == 15)
        status = "ACERTOU!";
    else if (msg_id == 17)
        status = "ERROU";
    else
        status = "ABATA AS NAVES";
    if (status == footer_cache
        && control_joystick_mode == footer_cache_mode)
        return;
    footer_cache = status;
    footer_cache_mode = control_joystick_mode;
#ifdef SG6
    text_at(39, status, C_TXT);
    text_at(43, control_joystick_mode ? "JOYSTICK MIRA"
            : "O P I A M LASER", C_ACC);
#else
    text_at(120, status, C_TXT);
    text_at(142, control_joystick_mode
            ? "JOYSTICK MIRA" : "O P I A MIRA", C_ACC);
    text_at(164, control_joystick_mode
            ? "FOGO LASER" : "M LASER T SAI", C_ACC);
#endif
}

static void draw_board(void)
{
    int x, y;
    clear_screen();
    draw_header();
#ifdef SG6
    rect_el(11, 3, 42, 1, C_BORDER);
    rect_el(11, 36, 42, 1, C_BORDER);
    rect_el(11, 3, 1, 34, C_BORDER);
    rect_el(52, 3, 1, 34, C_BORDER);
#else
    rect(2, 24, 124, 2, C_BORDER);
    rect(2, 116, 124, 2, C_BORDER);
    rect(2, 24, 2, 94, C_BORDER);
    rect(124, 24, 2, 94, C_BORDER);
#endif
    for (y = 0; y < AH; y++)
        for (x = 0; x < AW; x++)
            draw_cell(x, y);
    footer_cache = 0;
    draw_footer();
}

/* cena do titulo: mira, nave inimiga e planeta */
static void draw_scene(void)
{
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    sg_plot_el(6, 2, C_STAR);
    sg_plot_el(30, 1, C_STAR);
    sg_plot_el(56, 3, C_STAR);
    rect_el(4, 4, 12, 8, C_PLANET);
    rect_el(6, 6, 8, 4, C_BG);
    rect_el(24, 5, 14, 4, C_ENEMY);
    rect_el(27, 3, 8, 3, C_ENEMY);
    rect_el(30, 4, 2, 2, C_BG);
    rect_el(46, 2, 12, 10, C_MIRA);
    rect_el(48, 4, 8, 6, C_BG);
    rect_el(51, 6, 2, 2, C_MIRA);
    rect_el(0, 12, 64, 2, C_BORDER);
#else
    rect(0, 0, 128, 64, C_BG);
    rect(10, 8, 2, 2, C_STAR);
    rect(58, 6, 2, 2, C_STAR);
    rect(112, 10, 2, 2, C_STAR);
    rect(8, 18, 30, 30, C_PLANET);
    rect(13, 23, 20, 20, C_BG);
    rect(18, 28, 10, 10, C_PLANET);
    rect(48, 28, 34, 10, C_ENEMY);
    rect(54, 20, 22, 10, C_ENEMY);
    rect(60, 14, 10, 8, C_ENEMY);
    rect(63, 17, 4, 4, C_BG);
    rect(52, 33, 4, 3, C_BG);
    rect(74, 33, 4, 3, C_BG);
    rect(94, 12, 28, 4, C_MIRA);
    rect(94, 12, 4, 28, C_MIRA);
    rect(118, 12, 4, 28, C_MIRA);
    rect(94, 36, 28, 4, C_MIRA);
    rect(105, 23, 6, 6, C_MIRA);
    rect(0, 56, 128, 8, C_BORDER);
#endif
}

static void draw_title(void)
{
    char buf[24];
    clear_screen();
    draw_scene();
    panel_line(4, "GALACTIC GUNNER", C_TXT);
    panel_line(5, "ABATA AS NAVES", C_ACC);
    panel_line(6, "25 TIROS TEMPO", C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_cfg);
    pair(buf, " VALE ", skill_cfg * 10);
    panel_line(7, buf, C_TXT);
    panel_line(8, "TECLAS 1-5 NIVEL", C_ACC);
    panel_line(9, "M OU FOGO H", C_TXT);
    panel_line(10, "FOGO JOYSTICK", C_TXT);
    if (hi_score > 0) {
        buf[0] = 0;
        pair(buf, "RECORDE ", hi_score);
        panel_line(11, buf, C_ACC);
    } else
        panel_line(11, "LASER NA MIRA", C_ACC);
}

static void draw_help(void)
{
    clear_screen();
    panel_line(0, "AJUDA", C_TXT);
    panel_line(1, "MIRA O P I A", C_TXT);
    panel_line(2, "M OU ESPACO LASER", C_ACC);
    panel_line(3, "25 TIROS NO TOTAL", C_TXT);
    panel_line(4, "TEMPO LIMITADO", C_DANGER);
    panel_line(5, "NAVE VALE 10 X", C_TXT);
    panel_line(6, "O NIVEL 1 A 5", C_ACC);
    panel_line(7, "NIVEL ALTO NAVES", C_TXT);
    panel_line(8, "MAIS RAPIDAS", C_DANGER);
    panel_line(9, "FROTA MORTA VEM", C_TXT);
    panel_line(10, "OUTRA FROTA", C_ACC);
    panel_line(11, "T TITULO", C_TXT);
}

/* ---------------- regras --------------------------------------- */

static void place_enemies(void)
{
    /* posicoes proprias: a primeira nave nasce na
     * fileira da mira; as demais atravessam fileiras
     * espalhadas; frotas seguintes giram o padrao */
    static const int base_x[MAXE] =
        { 10, 3, 16, 7, 13, 5 };
    static const int base_y[MAXE] =
        { 7, 2, 4, 10, 12, 5 };
    static const int base_d[MAXE] =
        { 1, 1, -1, 1, -1, 1 };
    int i, shift = (level - 1) % 3;
    enemy_count = 4 + level;
    if (enemy_count > MAXE) enemy_count = MAXE;
    enemies_left = enemy_count;
    for (i = 0; i < MAXE; i++) {
        if (i < enemy_count) {
            enemy_alive[i] = 1;
            enemy_x[i] = base_x[i];
            enemy_y[i] = base_y[i];
            enemy_dir[i] = base_d[i];
            if (shift) {
                enemy_x[i] = (enemy_x[i] + shift * 5) % AW;
                enemy_y[i] = (enemy_y[i] + shift * 2) % AH;
            }
        } else
            enemy_alive[i] = 0;
    }
}

static void reset_cross(void)
{
    cross_x = 10; cross_y = 7;
    laser_timer = 0;
    move_timer = 0;
    prev_input = 0;
}

static void setup_fleet(void)
{
    reset_cross();
    place_enemies();
    enemy_timer = 0;
    scroll_timer = 0;
    time_timer = 0;
    freeze_kind = 1;
    freeze_timer = 45;
    msg_id = 10;
}

static void setup_game(void)
{
    games++;
    score = 0;
    level = 1;
    shots_left = 25;
    time_left = 999;
    kills = 0;
    end_reason = 0;
    scroll_off = 0;
    ignore_fire = 1;
    game_state = 2;
    rng_state = (unsigned int)(ticks + frame_no * 7 + 13579);
    setup_fleet();
    sync_score();
    draw_board();
}

static void game_over(void)
{
    char buf[24];
    game_state = 5;
    banner_id = 8;
    msg_id = 90;
    freeze_kind = 0;
    freeze_timer = 0;
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DE JOGO", C_DANGER);
    panel_line(5, end_reason == 2 ? "SEM TEMPO"
               : "SEM TIROS", C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RECORDE ", hi_score);
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ABATES ", kills);
    pair(buf, " NIVEL ", skill_cfg);
    panel_line(8, buf, C_TXT);
    panel_line(9, "M TITULO", C_TXT);
    panel_line(10, "", C_TXT);
    panel_line(11, "", C_TXT);
    sfx_boom();
}

static void kill_enemy(int i)
{
    int ex = enemy_x[i], ey = enemy_y[i];
    enemy_alive[i] = 0;
    enemies_left--;
    kills++;
    score += skill_cfg * 10;
    msg_id = 15;
    sync_score();
    redraw_around(ex, ey);
    footer_cache = 0;
    draw_footer();
    draw_header();
    sfx_flag();
    if (enemies_left <= 0) {
        banner_id = 1;
        freeze_kind = 2;
        freeze_timer = 60;
        footer_cache = 0;
        draw_footer();
    }
}

static void fire_laser(void)
{
    int i, hit;
    if (shots_left <= 0 || laser_timer > 0)
        return;
    shots_left--;
    msg_id = 16;
    laser_x = cross_x;
    laser_y = cross_y;
    laser_timer = 8;
    redraw_laser_column();
    draw_header();
    /* acerta a nave na casa da mira ou vizinha
     * da mesma fileira (a nave e larga) */
    hit = enemy_at(cross_x, cross_y);
    if (hit < 0)
        hit = enemy_at(cross_x - 1, cross_y);
    if (hit < 0)
        hit = enemy_at(cross_x + 1, cross_y);
    if (hit >= 0) {
        kill_enemy(hit);
        return;
    }
    msg_id = 17;
    footer_cache = 0;
    draw_footer();
    sfx_bad();
}

static void move_enemies(void)
{
    int i, ox, oy;
    for (i = 0; i < MAXE; i++) {
        if (!enemy_alive[i])
            continue;
        ox = enemy_x[i]; oy = enemy_y[i];
        enemy_x[i] = ox + enemy_dir[i];
        if (enemy_x[i] < 0) {
            enemy_x[i] = AW - 1;
            enemy_y[i] = (int)(rng() % AH);
        } else if (enemy_x[i] >= AW) {
            enemy_x[i] = 0;
            enemy_y[i] = (int)(rng() % AH);
        }
        redraw_around(ox, oy);
        redraw_around(enemy_x[i], enemy_y[i]);
    }
}

static void drift_stars(void)
{
    int x, y, old_off = scroll_off;
    scroll_off++;
    for (y = 0; y < AH; y++)
        for (x = 0; x < AW; x++)
            if (star_at(x, y, old_off)
                != star_at(x, y, scroll_off))
                redraw_around(x, y);
}

static void move_cross(int dx, int dy)
{
    int ox = cross_x, oy = cross_y;
    int nx = ox + dx, ny = oy + dy;
    if (nx < 0) nx = 0;
    if (nx >= AW) nx = AW - 1;
    if (ny < 0) ny = 0;
    if (ny >= AH) ny = AH - 1;
    if (nx == ox && ny == oy)
        return;
    cross_x = nx;
    cross_y = ny;
    redraw_around(ox, oy);
    redraw_around(nx, ny);
}

static void play_frame(int input)
{
    int edge = input & ~prev_input;
    int enemy_period, dx, dy;
    prev_input = input;

    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (freeze_kind == 2) {
                if (shots_left <= 0) {
                    end_reason = 1;
                    game_over();
                    return;
                }
                level++;
                setup_fleet();
                draw_board();
            } else {
                freeze_kind = 0;
                footer_cache = 0;
                draw_footer();
            }
        }
        return;
    }

    if (laser_timer > 0) {
        laser_timer--;
        if (laser_timer == 0) {
            redraw_laser_column();
            if (shots_left <= 0) {
                end_reason = 1;
                game_over();
                return;
            }
        }
    }

    /* mira: toque anda uma casa, segurar continua */
    dx = 0; dy = 0;
    if (input & MOVE_RIGHT) dx = 1;
    if (input & MOVE_LEFT) dx = -1;
    if (input & MOVE_DOWN) dy = 1;
    if (input & MOVE_UP) dy = -1;
    if (edge & (MOVE_LEFT | MOVE_RIGHT
                | MOVE_UP | MOVE_DOWN)) {
        move_cross(dx, dy);
        move_timer = 5;
    } else if (dx != 0 || dy != 0) {
        if (--move_timer <= 0) {
            move_cross(dx, dy);
            move_timer = 4;
        }
    }

    if (edge & MOVE_FIRE) {
        fire_laser();
        if (game_state != 2 || freeze_timer > 0)
            return;
    }

    enemy_period = 34 - skill_cfg * 5;
    if (++enemy_timer >= enemy_period) {
        enemy_timer = 0;
        move_enemies();
    }

    /* a vista da galaxia deriva devagar */
    if (++scroll_timer >= 24) {
        scroll_timer = 0;
        drift_stars();
    }

    if (++time_timer >= 4) {
        time_timer = 0;
        time_left--;
        if (time_left <= 0) {
            time_left = 0;
            end_reason = 2;
            game_over();
            return;
        }
        if (time_left % 5 == 0)
            draw_header();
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
    int prev_fire = 0;
    game_state = 0;
    score = 0; hi_score = 0; level = 1; games = 0;
    shots_left = 25; time_left = 999; kills = 0;
    frame_no = 0; msg_id = 0; banner_id = 0;
    skill_cfg = 2;
    end_reason = 0;
    scroll_off = 0;
    freeze_timer = 0; freeze_kind = 0;
    ignore_fire = 0;
    control_joystick_mode = 0;
    rng_state = 24680;
    setup_fleet();
    freeze_timer = 0;
    freeze_kind = 0;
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
        if (ignore_fire) {
            if (fire_held)
                fire_edge = 0;
            else
                ignore_fire = 0;
        }
        (void)fire_edge;
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char >= '1' && ev_char <= '5') {
                skill_cfg = ev_char - '0';
                msg_id = 30;
                draw_title();
            } else if (ev_char == 'S') {
                skill_cfg++;
                if (skill_cfg > 5)
                    skill_cfg = 1;
                msg_id = 30;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                freeze_timer = 0;
                freeze_kind = 0;
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
