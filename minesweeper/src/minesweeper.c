/*
 * MINESWEEPER ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * "Minesweeper 1K" (2018, YRS, ZX81 1K) consta do
 * catalogo publico de software Sinclair, e ha ainda
 * "ZX81 Minesweeper" (2022, Crayon21, ZX81 16K). As
 * regras publicas do campo minado: grade de casas
 * fechadas com minas escondidas; abrir uma casa segura
 * mostra quantas minas ha nas oito casas ao redor
 * (0 abre a area vizinha em cascata); bandeira marca
 * a suspeita e protege do clique; abrir uma mina
 * encerra a partida; vence quem abre todas as casas
 * sem mina. Recriacao original em C (z88dk, +mc1000);
 * nenhuma ROM baixada, nenhum codigo/desenho/som
 * copiado. Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 38 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so a casa que muda,
 * o cursor e o cabecalho), quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). CG6
 * 128x192 CSS=0 $80=$98, fiel RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6). BSS <
 * $4000. Sem soma de comparacoes booleanas.
 *
 * Adaptacao declarada: tabuleiros 8x8/10 minas,
 * 10x10/18 e 12x12/28 (niveis 1-3), primeira casa
 * sempre segura com abertura, cronometro, pontos e
 * abertura dos vizinhos ao confirmar um numero cujas
 * bandeiras ao redor ja somam o numero (chording).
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
#define C_COVER   2
#define C_COVERHI 1
#define C_REVEAL  4
#define C_FLAG    3
#define C_MINE    3
#define C_ACC     0
#define C_DANGER  3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_COVER   0
#define C_COVERHI 1
#define C_REVEAL  1
#define C_FLAG    1
#define C_MINE    0
#define C_ACC     0
#define C_DANGER  0
#else
#define C_BG      2
#define C_TXT     1
#define C_COVER   0
#define C_COVERHI 1
#define C_REVEAL  2
#define C_FLAG    3
#define C_MINE    3
#define C_ACC     0
#define C_DANGER  3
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
    {192,2,128,2,85,4,0,0},             /* bandeira */
    {128,5,96,5,64,5,48,12},            /* vitoria */
    {64,3,96,3,192,6,255,4}             /* explosao */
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
 * Campo minado: abrir todas as casas sem mina. O numero
 * de uma casa aberta conta as minas nas oito vizinhas;
 * 0 abre a area em cascata; bandeira marca e protege;
 * mina aberta encerra. Primeira casa segura (minas so
 * sao sorteadas nela, fora dela e das vizinhas).
 * Niveis: 1 = 8x8/10, 2 = 10x10/18, 3 = 12x12/28.
 * Pontos: 10 por casa aberta, +500 ao vencer. */

#define MAXW 12
#define MAXCELLS 144

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
int score, hi_score, skill, games, frame_no, last_input;
int board_w, board_h, mines_total;
int flags_used, revealed_count, cursor_x, cursor_y;
int started, won, show_mines, elapsed_sec, msg_id;
unsigned char cell_mine[MAXCELLS];
unsigned char cell_state[MAXCELLS];  /* 0 fechada 1 aberta 2 bandeira */
unsigned char cell_num[MAXCELLS];
static unsigned char flood_stack[MAXCELLS];
static int cell_size, board_ox, board_oy;
static int elapsed_frames;
int cursor_blink;
static int ignore_fire;
static unsigned int rng_state;
static int repeat_timer;

static const unsigned char num_color[9] = {
#ifdef MONO
    0, 0, 0, 0, 0, 0, 0, 0, 0
#else
    1, 1, 0, 3, 1, 3, 0, 1, 3
#endif
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    score = revealed_count * 10;
    if (won) score += 500;
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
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

static int cell_idx(int x, int y)
{
    return y * board_w + x;
}

/* desenho de uma casa (incremental: so ela muda) */
static void draw_cell(int cx, int cy)
{
    int idx = cell_idx(cx, cy);
    int st = cell_state[idx];
    int mine_shown = 0;
    if (cell_mine[idx]) {
        if (st == 1) mine_shown = 1;
        if (show_mines && st == 0) mine_shown = 1;
    }
#ifdef SG6
    /* casa 4x3 elementos = 2 bytes; cada byte (2x3) tem
     * uma cor so, entao nada de duas cores no mesmo byte:
     * cursor pisca trocando a cor da casa inteira */
    int x = board_ox + cx * 4;
    int y = board_oy + cy * 3;
    int blink = cursor_blink && cx == cursor_x
        && cy == cursor_y;
    if (mine_shown) {
        rect_el(x, y, 4, 3, C_MINE);
        sg_plot_el(x + 1, y + 1, C_BG);
        sg_plot_el(x + 2, y + 1, C_BG);
    } else if (st == 1) {
        rect_el(x, y, 4, 3, C_REVEAL);
        if (cell_num[idx] > 0) {
            char buf[2];
            buf[0] = (char)('0' + cell_num[idx]);
            buf[1] = 0;
            mini_text(x, y, buf, blink ? C_DANGER
                      : num_color[cell_num[idx]]);
        } else if (blink)
            sg_plot_el(x + 1, y + 1, C_COVERHI);
    } else {
        rect_el(x, y, 4, 3, blink ? C_COVERHI : C_COVER);
        if (st == 2) {
            rect_el(x + 2, y, 2, 2, C_FLAG);
            sg_plot_el(x + 2, y + 2, C_FLAG);
        }
    }
#else
    int x = board_ox + cx * cell_size;
    int y = board_oy + cy * cell_size;
    int cs = cell_size;
    rect(x, y, cs, cs, C_REVEAL);
    if (mine_shown) {
        int m = cs / 4;
        rect(x + 1, y + 1, cs - 2, cs - 2, C_MINE);
        rect(x + m, y + cs / 2 - 1, cs - 2 * m, 2, C_COVERHI);
        rect(x + cs / 2 - 1, y + m, 2, cs - 2 * m, C_COVERHI);
        rect(x + cs / 2 - 2, y + cs / 2 - 2, 4, 4, C_COVERHI);
    } else if (st == 1) {
        if (cell_num[idx] > 0) {
            char buf[2];
            int scale = cs >= 12 ? 2 : 1;
            buf[0] = (char)('0' + cell_num[idx]);
            buf[1] = 0;
            draw_text_xy(x + (cs - 3 * scale) / 2,
                         y + (cs - 5 * scale) / 2, buf,
                         num_color[cell_num[idx]], scale);
        }
    } else {
        rect(x + 1, y + 1, cs - 2, cs - 2, C_COVER);
        rect(x + 1, y + 1, cs - 2, 2, C_COVERHI);
        rect(x + 1, y + 1, 2, cs - 2, C_COVERHI);
        if (st == 2) {
            int px = x + cs / 2;
            rect(px, y + 3, 2, cs - 6, C_COVERHI);
            rect(px + 2, y + 3, cs / 3, 3, C_FLAG);
            rect(px + 2, y + 6, cs / 4, 3, C_FLAG);
        }
    }
    if (cx == cursor_x && cy == cursor_y) {
        unsigned char cc = st == 1 ? C_TXT : C_COVERHI;
#ifdef MONO
        if (st != 1) cc = C_COVERHI;
        else cc = C_TXT;
#endif
        rect(x, y, cs, 2, cc);
        rect(x, y + cs - 2, cs, 2, cc);
        rect(x, y, 2, cs, cc);
        rect(x + cs - 2, y, 2, cs, cc);
    }
#endif
}

static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "MINAS ", mines_total - flags_used);
    pair(buf, " T ", elapsed_sec);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    text_at(0, buf, C_TXT);
#endif
}

static void draw_footer(void)
{
    const char *status;
    if (game_state == 5)
        status = won ? "VOCE VENCEU!" : "BOOM! FIM";
    else if (!started)
        status = "ABRA A 1 CASA";
    else
        status = "EVITE AS MINAS";
#ifdef SG6
    {
        int fy = board_oy + board_h * 3 + 1;
        if (fy > 42) fy = 42;
        text_at(fy, status, game_state == 5 && !won
                ? C_DANGER : C_TXT);
        text_at(fy + (fy > 41 ? 3 : 4), game_state == 5 ? "M TITULO"
            : control_joystick_mode ? "FOGO ABRE C+F"
                : "M ABRE F MARCA", C_ACC);
    }
#else
    text_at(150, status, game_state == 5 && !won
            ? C_DANGER : C_TXT);
    text_at(170, game_state == 5 ? "M TITULO"
            : control_joystick_mode ? "FOGO ABRE C+F"
            : "M ABRE F MARCA", C_ACC);
#endif
}

static void draw_board(void)
{
    int x, y;
    clear_screen();
    draw_header();
    for (y = 0; y < board_h; y++)
        for (x = 0; x < board_w; x++)
            draw_cell(x, y);
    draw_footer();
}

/* cena do titulo: mina grande e bandeiras (desenho proprio) */
static void draw_scene(void)
{
#ifdef SG6
    rect_el(0, 0, 64, 16, C_BG);
    rect_el(0, 14, 64, 2, C_COVER);
    rect_el(26, 4, 12, 9, C_MINE);
    rect_el(30, 1, 4, 3, C_MINE);
    rect_el(30, 13, 4, 2, C_MINE);
    rect_el(21, 7, 5, 3, C_MINE);
    rect_el(38, 7, 5, 3, C_MINE);
    rect_el(29, 6, 6, 5, C_COVERHI);
    rect_el(10, 6, 2, 8, C_COVERHI);
    rect_el(12, 6, 6, 3, C_FLAG);
    rect_el(52, 6, 2, 8, C_COVERHI);
    rect_el(46, 6, 6, 3, C_FLAG);
#else
    rect(0, 0, 128, 64, C_BG);
    rect(0, 56, 128, 8, C_COVER);
    rect(46, 14, 36, 36, C_MINE);
    rect(60, 4, 8, 10, C_MINE);
    rect(60, 50, 8, 8, C_MINE);
    rect(34, 28, 12, 8, C_MINE);
    rect(82, 28, 12, 8, C_MINE);
    rect(56, 24, 16, 16, C_COVERHI);
    rect(20, 24, 3, 32, C_COVERHI);
    rect(23, 24, 14, 8, C_FLAG);
    rect(105, 24, 3, 32, C_COVERHI);
    rect(91, 24, 14, 8, C_FLAG);
#endif
}

static void draw_title(void)
{
    char buf[24];
    clear_screen();
    draw_scene();
    panel_line(4, "MINESWEEPER", C_TXT);
    panel_line(5, "CAMPO MINADO", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL 1/2/3: ", skill);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "", board_w);
    scat(buf, "X");
    pair(buf, "", board_h);
    pair(buf, " ", mines_total);
    scat(buf, " MINAS");
    panel_line(7, buf, C_TXT);
    panel_line(8, "M OU FOGO H", C_TXT);
    panel_line(9, "FOGO JOYSTICK", C_TXT);
    if (hi_score > 0) {
        buf[0] = 0;
        pair(buf, "RECORDE ", hi_score);
        panel_line(10, buf, C_ACC);
    } else
        panel_line(10, "", C_TXT);
    panel_line(11, "", C_TXT);
}

static void draw_help(void)
{
    clear_screen();
    panel_line(0, "AJUDA", C_TXT);
    panel_line(1, "ABRA AS CASAS", C_TXT);
    panel_line(2, "NUMERO DIZ MINAS", C_ACC);
    panel_line(3, "AO REDOR DELE", C_ACC);
    panel_line(4, "0 ABRE A AREA", C_TXT);
    panel_line(5, "F MARCA BANDEIRA", C_TXT);
    panel_line(6, "CIMA+FOGO JOYST", C_TXT);
    panel_line(7, "1A CASA SEGURA", C_ACC);
    panel_line(8, "ABRA TODAS SEM", C_TXT);
    panel_line(9, "PISAR EM MINA", C_DANGER);
    panel_line(10, "M NO NUMERO ABRE", C_TXT);
    panel_line(11, "VIZINHOS LIVRES", C_TXT);
}

/* ---------------- regras --------------------------------------- */

static void set_level_geometry(void)
{
    if (skill == 1) {
        board_w = 8; board_h = 8; mines_total = 10;
    } else if (skill == 2) {
        board_w = 10; board_h = 10; mines_total = 18;
    } else {
        board_w = 12; board_h = 12; mines_total = 28;
    }
#ifdef SG6
    cell_size = 4;
    board_ox = (64 - board_w * 4) / 2;
    board_oy = 6;
#else
    cell_size = board_w == 8 ? 16 : board_w == 10 ? 12 : 10;
    board_ox = (128 - board_w * cell_size) / 2;
    board_oy = 20;
#endif
}

static void place_mines(int safe_x, int safe_y)
{
    int placed = 0, x, y, dx, dy, idx;
    for (idx = 0; idx < MAXCELLS; idx++) {
        cell_mine[idx] = 0;
        cell_num[idx] = 0;
    }
    while (placed < mines_total) {
        unsigned int v = rnd();
        v = v * 256U + rnd();
        idx = (int)(v % (unsigned int)(board_w * board_h));
        x = idx % board_w;
        y = idx / board_w;
        if (cell_mine[idx])
            continue;
        dx = x - safe_x;
        if (dx < 0) dx = -dx;
        dy = y - safe_y;
        if (dy < 0) dy = -dy;
        if (dx <= 1 && dy <= 1)
            continue;
        cell_mine[idx] = 1;
        placed++;
    }
    for (y = 0; y < board_h; y++)
        for (x = 0; x < board_w; x++) {
            int n = 0;
            for (dy = -1; dy <= 1; dy++)
                for (dx = -1; dx <= 1; dx++) {
                    int nx = x + dx, ny = y + dy;
                    if (nx < 0 || ny < 0)
                        continue;
                    if (nx >= board_w || ny >= board_h)
                        continue;
                    if (dx == 0 && dy == 0)
                        continue;
                    n += cell_mine[cell_idx(nx, ny)] ? 1 : 0;
                }
            cell_num[cell_idx(x, y)] = (unsigned char)n;
        }
}

static void setup_game(void)
{
    int idx;
    games++;
    set_level_geometry();
    for (idx = 0; idx < MAXCELLS; idx++) {
        cell_mine[idx] = 0;
        cell_state[idx] = 0;
        cell_num[idx] = 0;
    }
    flags_used = 0;
    revealed_count = 0;
    cursor_x = board_w / 2;
    cursor_y = board_h / 2;
    started = 0;
    won = 0;
    show_mines = 0;
    elapsed_sec = 0;
    elapsed_frames = 0;
    frame_no = 0;
    rng_state = 0xACE1U + (unsigned int)games * 977U;
    ignore_fire = 1;
    game_state = 2;
    msg_id = 10;
    sync_score();
    draw_board();
}

static void end_game(int victory)
{
    int x, y;
    won = victory;
    show_mines = 1;
    game_state = 5;
    msg_id = victory ? 91 : 90;
    if (victory) {
        /* bandeiras automaticas nas minas restantes */
        for (y = 0; y < board_h; y++)
            for (x = 0; x < board_w; x++) {
                int idx = cell_idx(x, y);
                if (cell_mine[idx] && cell_state[idx] == 0) {
                    cell_state[idx] = 2;
                    flags_used++;
                }
            }
    }
    for (y = 0; y < board_h; y++)
        for (x = 0; x < board_w; x++)
            if (cell_mine[cell_idx(x, y)])
                draw_cell(x, y);
    sync_score();
    draw_header();
    draw_footer();
    if (victory)
        sfx_fanfare();
    else
        sfx_boom();
}

static void check_win(void)
{
    if (game_state == 2
        && revealed_count >= board_w * board_h - mines_total)
        end_game(1);
}

/* abre uma casa; devolve 1 se era mina. 0 abre em cascata. */
static int reveal_cell(int x, int y)
{
    int sp = 0, idx = cell_idx(x, y);
    if (cell_state[idx] != 0)
        return 0;
    if (cell_mine[idx]) {
        cell_state[idx] = 1;
        draw_cell(x, y);
        return 1;
    }
    flood_stack[sp++] = (unsigned char)idx;
    while (sp > 0) {
        int cx, cy, dx, dy;
        idx = flood_stack[--sp];
        if (cell_state[idx] != 0)
            continue;
        cell_state[idx] = 1;
        revealed_count++;
        cx = idx % board_w;
        cy = idx / board_w;
        draw_cell(cx, cy);
        if (cell_num[idx] != 0)
            continue;
        for (dy = -1; dy <= 1; dy++)
            for (dx = -1; dx <= 1; dx++) {
                int nx = cx + dx, ny = cy + dy;
                if (nx < 0 || ny < 0)
                    continue;
                if (nx >= board_w || ny >= board_h)
                    continue;
                if (cell_state[cell_idx(nx, ny)] == 0
                    && sp < MAXCELLS)
                    flood_stack[sp++] =
                        (unsigned char)cell_idx(nx, ny);
            }
    }
    return 0;
}

static void reveal_action(void)
{
    int idx = cell_idx(cursor_x, cursor_y);
    int dx, dy;
    if (!started) {
        place_mines(cursor_x, cursor_y);
        started = 1;
        elapsed_frames = 0;
        elapsed_sec = 0;
    }
    if (cell_state[idx] == 2) {
        sfx_bad();                      /* bandeira protege */
        return;
    }
    if (cell_state[idx] == 1) {
        /* numero confirmado: se as bandeiras ao redor ja
         * somam o numero, abre os vizinhos fechados */
        int flags = 0;
        if (cell_num[idx] == 0) {
            sfx_bad();
            return;
        }
        for (dy = -1; dy <= 1; dy++)
            for (dx = -1; dx <= 1; dx++) {
                int nx = cursor_x + dx, ny = cursor_y + dy;
                if (nx < 0 || ny < 0)
                    continue;
                if (nx >= board_w || ny >= board_h)
                    continue;
                if (cell_state[cell_idx(nx, ny)] == 2)
                    flags++;
            }
        if (flags != cell_num[idx]) {
            sfx_bad();
            return;
        }
        msg_id = 14;
        for (dy = -1; dy <= 1; dy++)
            for (dx = -1; dx <= 1; dx++) {
                int nx = cursor_x + dx, ny = cursor_y + dy;
                if (nx < 0 || ny < 0)
                    continue;
                if (nx >= board_w || ny >= board_h)
                    continue;
                if (reveal_cell(nx, ny)) {
                    sync_score();
                    end_game(0);
                    return;
                }
            }
        sync_score();
        draw_header();
        draw_footer();
        sfx_ok();
        check_win();
        return;
    }
    msg_id = 11;
    if (reveal_cell(cursor_x, cursor_y)) {
        sync_score();
        end_game(0);
        return;
    }
    sync_score();
    draw_header();
    draw_footer();
    sfx_ok();
    check_win();
}

static void flag_action(void)
{
    int idx = cell_idx(cursor_x, cursor_y);
    if (cell_state[idx] == 1) {
        sfx_bad();
        return;
    }
    if (cell_state[idx] == 2) {
        cell_state[idx] = 0;
        flags_used--;
        msg_id = 13;
    } else {
        cell_state[idx] = 2;
        flags_used++;
        msg_id = 12;
    }
    draw_cell(cursor_x, cursor_y);
    draw_header();
    sfx_flag();
}

static void move_cursor(int dx, int dy)
{
    int nx = cursor_x + dx, ny = cursor_y + dy;
    if (nx < 0) nx = 0;
    if (ny < 0) ny = 0;
    if (nx >= board_w) nx = board_w - 1;
    if (ny >= board_h) ny = board_h - 1;
    if (nx == cursor_x && ny == cursor_y)
        return;
    {
        int ox = cursor_x, oy = cursor_y;
        cursor_x = nx;
        cursor_y = ny;
        draw_cell(ox, oy);
        draw_cell(nx, ny);
    }
    beep(220, 6, 1);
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
    int prev_fire = 0, prev_input = 0;
    game_state = 0;
    score = 0; hi_score = 0; skill = 1; games = 0;
    frame_no = 0; last_input = 0;
    flags_used = 0; revealed_count = 0;
    cursor_x = 0; cursor_y = 0;
    started = 0; won = 0; show_mines = 0;
    elapsed_sec = 0; elapsed_frames = 0;
    msg_id = 0; ignore_fire = 0; repeat_timer = 0;
    cursor_blink = 0;
    rng_state = 0xACE1U;
    control_joystick_mode = 0;
    set_level_geometry();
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
        int input, edge, fire_held, fire_edge, confirm;
        poll_input();
        input = read_input();
        edge = input & ~prev_input;
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (ignore_fire) {
            if (fire_held)
                fire_edge = 0;
            else
                ignore_fire = 0;
        }
        confirm = fire_edge || ev_char == '[';
        frame_no++;
        last_input = input;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char >= '1' && ev_char <= '3') {
                skill = ev_char - '0';
                set_level_geometry();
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
                set_level_geometry();
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
#ifdef SG6
            if (frame_no % 15 == 0) {
                cursor_blink = cursor_blink ? 0 : 1;
                draw_cell(cursor_x, cursor_y);
            }
#endif
            if (started && elapsed_sec < 999) {
                elapsed_frames++;
                if (elapsed_frames >= 30) {
                    elapsed_frames = 0;
                    elapsed_sec++;
                    draw_header();
                }
            }
            if (ev_char == 'T') {
                set_level_geometry();
                draw_title();
                game_state = 0;
            } else if (control_joystick_mode && fire_edge
                       && (input & MOVE_UP)) {
                flag_action();   /* cima+fogo marca bandeira */
            } else {
                int dx = 0, dy = 0;
                if (input & MOVE_LEFT) dx = -1;
                if (input & MOVE_RIGHT) dx = 1;
                if (input & MOVE_UP) dy = -1;
                if (input & MOVE_DOWN) dy = 1;
                if (edge & (MOVE_LEFT | MOVE_RIGHT
                            | MOVE_UP | MOVE_DOWN)) {
                    move_cursor(dx, dy);
                    repeat_timer = 14;
                } else if (dx != 0 || dy != 0) {
                    if (--repeat_timer <= 0) {
                        repeat_timer = 5;
                        move_cursor(dx, dy);
                    }
                }
                if (!control_joystick_mode && ev_char == 'F')
                    flag_action();
                else if (confirm)
                    reveal_action();
            }
        }
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
