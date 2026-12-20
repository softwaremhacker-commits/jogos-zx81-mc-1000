/*
 * METEOR STORM ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: a lista
 * de jogos do ZX81 traz "Meteor Storm" (1982, DK'Tronics)
 * e as descricoes do jogo (The End Wiki / Grouvee) dizem:
 * base no rodape movendo-se para esquerda/direita, laser
 * para destruir ou desviar dos meteoros que caem, cinco
 * ondas, botao de panico que limpa os meteoros da tela
 * reduzindo o bonus, a onda termina quando a base e
 * atingida e a seguinte cai mais rapido, com tres niveis
 * antes de comecar (Slow, Fast, Expert). Nao confundir
 * com o Meteor Storm do ZX Spectrum (Quicksilva, clone de
 * Asteroids): este e o do ZX81. Recriacao original, do
 * zero em C (z88dk, +mc1000), a partir dessas descricoes;
 * nenhuma ROM baixada, nenhum codigo/desenho/som copiado.
 * Adaptacoes declaradas no README (valores de pontos,
 * bonus que decai e e pago ao fim da onda, panico custa
 * 100 do bonus, meteoro que passa vale 5).
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 29 do conjunto ZX 81 - MC 1000. Modo de jogo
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
 * Base no rodape, meteoros caindo: desvie ou destrua com o
 * laser (feixe vertical instantaneo, um por vez com recarga
 * curta). Cinco ondas; a onda termina quando um meteoro
 * atinge a base, pagando o bonus que restou, e a seguinte
 * cai mais rapido e mais densa. O bonus da onda comeca em
 * 500 e decai com o tempo; o botao de panico limpa todos
 * os meteoros da tela custando 100 do bonus (sem pontos
 * por eles). Meteoro destruido vale 20; meteoro que bate
 * no chao sem acertar a base vale 5 (desviado). Tres
 * niveis escolhidos no titulo com O/P: LENTO, RAPIDO e
 * EXPERT (Slow/Fast/Expert do original). Valores e taxas
 * sao adaptacao declarada: as descricoes publicas nao
 * trazem a tabela de pontos. */
#define MAX_M 12
#define BASE_Y 166
#define GROUND_Y 178

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 recado */
int level, score, hi_score;        /* level = onda 1..5 */
int px;                            /* base */
int bonus, difficulty;             /* 0 lento 1 rapido 2 expert */
int meteors_alive, kills, panics, hits, dodged, shots_fired;
int paused, frame_no, grace_timer, state_timer;
int beam_timer, beam_x, cooldown, spawn_timer, decay_timer;
int pending_level, last_bonus;
int mx[MAX_M], my[MAX_M];
unsigned char malive[MAX_M];
signed char mdx[MAX_M];
static int hud_dirty, sound_timer, fall_counter;
static unsigned int rng_state;

static const char *diff_names[3] = { "LENTO", "RAPIDO", "EXPERT" };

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
    if (score < 0)
        score = 0;
    if (score > 30000)
        score = 30000;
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

static void count_meteors(void)
{
    int i;
    meteors_alive = 0;
    for (i = 0; i < MAX_M; i++)
        if (malive[i])
            meteors_alive++;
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
    count_meteors();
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
    hud_item(45, "B", bonus);
#else
    rect(0, 0, 128, 12, C_BG);
    hud_item(2, "PTS ", score);
    hud_item(56, "OND ", level);
    hud_item(86, "BON ", bonus);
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
static const signed char meteor_shape[] = {
    -3,-6,7,3,C_TXT, -6,-3,13,4,C_HAZARD,
    -5,1,11,4,C_HAZARD, -2,5,6,2,C_HAZARD,
    -1,-1,3,3,C_BG, 0,0,0,0,0
};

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

static void draw_meteor(int i)
{
    draw_shape(mx[i], my[i], meteor_shape);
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
    for (i = 0; i < MAX_M; i++)
        if (malive[i])
            draw_meteor(i);
    draw_base();
}

static int fall_period(void)
{
    int p = 4 - difficulty - (level - 1) / 2;
    if (p < 1)
        p = 1;
    return p;
}

static int max_meteors(void)
{
    int n = 3 + level + difficulty;
    if (n > MAX_M)
        n = MAX_M;
    return n;
}

static void spawn_meteor(void)
{
    int i;
    count_meteors();
    if (meteors_alive >= max_meteors())
        return;
    for (i = 0; i < MAX_M; i++)
        if (!malive[i]) {
            malive[i] = 1;
            mx[i] = 8 + (int)(rnd() % 112);
            my[i] = 18;
            mdx[i] = (signed char)((int)(rnd() % 3) - 1);
            draw_meteor(i);
            count_meteors();
            return;
        }
}

static void load_wave(void)
{
    int i;
    bonus = 500;
    px = 64;
    beam_timer = 0;
    cooldown = 0;
    decay_timer = 0;
    fall_counter = 0;
    grace_timer = 20;
    spawn_timer = 25;
    for (i = 0; i < MAX_M; i++)
        malive[i] = 0;
    hud_dirty = 1;
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    score = 0;
    kills = 0;
    panics = 0;
    hits = 0;
    dodged = 0;
    shots_fired = 0;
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
    draw_line(0, "METEOR STORM", C_TXT);
    px = 64;
    bonus = 500;
    level = 1;
    for (i = 0; i < MAX_M; i++) {
        malive[i] = i < 6 ? 1 : 0;
        mx[i] = 14 + i * 20;
        my[i] = 52 + (i & 1) * 22;
        if (malive[i])
            draw_meteor(i);
    }
    draw_ground();
    draw_base();
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
#ifdef SG6
    center_line(84, buf);
    scopy(buf, "O P ");
    scat(buf, diff_names[difficulty]);
    center_line(108, buf);
    center_line(132, "H AJUDA M VAI");
#else
    center_line(104, buf);
    scopy(buf, "O P NIVEL ");
    scat(buf, diff_names[difficulty]);
    center_line(120, buf);
    center_line(136, "H AJUDA");
    center_line(152, "M/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    center_line(40, "O P MOVE");
    center_line(64, "M LASER");
    center_line(88, "B PANICO -100");
    center_line(112, "5 ONDAS");
#else
    center_line(40, "O P OU 5 8 MOVE A BASE");
    center_line(64, "M/ESPACO LASER - 20 PTS");
    center_line(88, "B PANICO LIMPA -100 BONUS");
    center_line(112, "DESVIO VALE 5 - 5 ONDAS");
    center_line(136, "ACERTO FECHA A ONDA");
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
    draw_num_line(3, "DESTRUIDOS ", kills);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_stage_msg(void)
{
    clear_screen();
    draw_line(1, "BASE ATINGIDA!", C_TXT);
    draw_num_line(3, "BONUS ", last_bonus);
    if (pending_level <= 5)
        draw_num_line(4, "ONDA ", pending_level);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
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

/* acerto na base: paga o bonus e fecha a onda */
static void base_hit(void)
{
    hits++;
    last_bonus = bonus;
    add_score(bonus);
    bonus = 0;
    pending_level = level + 1;
    game_state = 4;
    state_timer = 55;
    ay_tone(2, 0, 0);
    draw_stage_msg();
    sfx_doom();
}

static void panic(void)
{
    int i, any = 0;
    for (i = 0; i < MAX_M; i++)
        if (malive[i]) {
            malive[i] = 0;
            any = 1;
        }
    if (!any)
        return;
    panics++;
    bonus -= 100;
    if (bonus < 0)
        bonus = 0;
    beam_timer = 0;
    count_meteors();
    hud_dirty = 1;
    draw_scene();
    shot_sfx(60);
}

static void fire_laser(void)
{
    int i, best = -1, best_y = -1, d;
    if (cooldown > 0)
        return;
    cooldown = 10;
    shots_fired++;
    beam_x = px;
    beam_timer = 4;
    rect(px - 1, 14, 3, BASE_Y - 20, C_SHOT);
    for (i = 0; i < MAX_M; i++) {
        if (!malive[i])
            continue;
        d = mx[i] - px;
        if (d < 0)
            d = -d;
        if (d <= 7 && my[i] > best_y) {
            best_y = my[i];
            best = i;
        }
    }
    shot_sfx(90);
    if (best >= 0) {
        malive[best] = 0;
        kills++;
        erase_area(mx[best] - 6, my[best] - 7, 13, 14);
        rect(px - 1, 14, 3, BASE_Y - 20, C_SHOT);
        count_meteors();
        add_score(20);
    }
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

static void step_meteors(void)
{
    int i, ox, oy, d;
    if (++fall_counter < fall_period())
        return;
    fall_counter = 0;
    for (i = 0; i < MAX_M; i++) {
        if (!malive[i])
            continue;
        ox = mx[i];
        oy = my[i];
        my[i] += 2;
        if (frame_no & 2)
            mx[i] += mdx[i];
        if (mx[i] < 6) {
            mx[i] = 6;
            mdx[i] = 1;
        }
        if (mx[i] > 122) {
            mx[i] = 122;
            mdx[i] = -1;
        }
        d = mx[i] - px;
        if (d < 0)
            d = -d;
        if (grace_timer <= 0 && my[i] + 4 >= BASE_Y - 4
            && d < 11) {
            base_hit();
            return;
        }
        if (my[i] >= GROUND_Y - 4) {
            malive[i] = 0;
            dodged++;
            erase_area(ox - 6, oy - 7, 13, 15);
            draw_ground();
            draw_base();
            count_meteors();
            add_score(5);
            continue;
        }
        erase_area(ox - 7, oy - 7, 15, 15);
        draw_meteor(i);
    }
}

static void step_game(int input, int fire_edge, int panic_edge)
{
    int dx = 0;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (cooldown > 0)
        cooldown--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (beam_timer > 0 && --beam_timer == 0) {
        int i;
        erase_area(beam_x - 1, 14, 3, BASE_Y - 20);
        for (i = 0; i < MAX_M; i++)
            if (malive[i])
                draw_meteor(i);
        draw_base();
        hud_dirty = 1;
    }
    if (input & MOVE_LEFT) dx = -3;
    if (input & MOVE_RIGHT) dx = 3;
    move_base(px + dx);
    if (panic_edge)
        panic();
    else if (fire_edge)
        fire_laser();
    if (--spawn_timer <= 0) {
        spawn_meteor();
        spawn_timer = 75 - difficulty * 16 - level * 6;
        if (spawn_timer < 18)
            spawn_timer = 18;
        spawn_timer += (int)(rnd() & 15);
    }
    if (++decay_timer >= 6) {
        decay_timer = 0;
        if (bonus > 0) {
            bonus--;
            hud_dirty = 1;
        }
    }
    step_meteors();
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
    int prev_fire = 0, prev_up = 0;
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
        int input, fire_held, fire_edge, up_now, panic_edge;
        int started = 0;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        up_now = (input & MOVE_UP) != 0;
        panic_edge = control_joystick_mode
            ? (up_now && !prev_up) : ev_char == 'B';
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
                if (pending_level > 5) {
                    game_state = 2;
                    game_over();
                } else {
                    level = pending_level;
                    game_state = 2;
                    load_wave();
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
                step_game(input, fire_edge, panic_edge);
            }
        }
        prev_fire = started ? 1 : fire_held;
        prev_up = up_now;
        frame_wait();
    }
    return 0;
}
