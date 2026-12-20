/*
 * SOKOBAN ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * "Sokoban RK" (2025, RobertK, ZX81 16K) consta do
 * catalogo publico de software Sinclair, e ha ainda
 * "Sokob-One" (2013, YRS, ZX81 1K). As regras publicas
 * do Sokoban (o "zelador do armazem", 1981): empurrar
 * todas as caixas para os pontos marcados no chao,
 * uma de cada vez, so empurrando e nunca puxando;
 * parede ou outra caixa atras bloqueia o empurrao;
 * caixa em canto sem marca fica presa e a fase precisa
 * ser desfeita ou recomecada. Recriacao original em C
 * (z88dk, +mc1000); nenhuma ROM baixada, nenhum codigo,
 * desenho, som ou fase do original copiado - as 10
 * fases sao proprias desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 39 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so as casas que
 * mudam e o cabecalho), quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). CG6
 * 128x192 CSS=0 $80=$98, fiel RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6). BSS <
 * $4000. Sem soma de comparacoes booleanas.
 *
 * Adaptacoes declaradas: 10 fases proprias de ate
 * 12x10 com 1-4 caixas, desfazer de ate 240
 * movimentos, recomecar e pular fase, aviso de caixa
 * presa em canto e pontos por fase conforme
 * movimentos e empurroes.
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
    {192,2,128,2,85,4,0,0},             /* empurrar */
    {128,5,96,5,64,5,48,12},            /* vitoria */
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
 * Sokoban: o zelador do armazem empurra caixas, uma de
 * cada vez e so empurrando (nunca puxando), ate todas
 * ficarem sobre os pontos marcados. Caixa encostada em
 * canto sem marca fica presa: desfazer (U/fogo) ou
 * recomecar a fase (R). 10 fases proprias desenhadas
 * para esta conversao, verificadas soluveis. Pontos por
 * fase: 1000 - movimentos - 2*empurroes (minimo 100). */

#define MAXW 12
#define MAXH 10
#define MAXCELLS 120
#define NLEVELS 10
#define HIST_MAX 240

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
int score, hi_score, level, games, frame_no, last_input;
int board_w, board_h, moves, pushes;
int player_x, player_y, crates_total, crates_on;
int won, msg_id, banner_id;
unsigned char grid[MAXCELLS];  /* 0 chao 1 parede 2 caixa */
unsigned char goal[MAXCELLS];
static unsigned char hist[HIST_MAX]; /* dir 0-3 + 4 se empurrou */
static int hist_len;
static int cell_size, board_ox, board_oy;
static int banner_timer;
static int ignore_fire;
static int repeat_timer;
static int facing;             /* 0 dir 1 esq 2 baixo 3 cima */

static const char *level_data[NLEVELS] = {
    "########"
    "#      #"
    "# @$ . #"
    "#      #"
    "########",
    "#########"
    "#       #"
    "# $   . #"
    "# @ $ . #"
    "#       #"
    "#########",
    "##########"
    "#        #"
    "#  ##    #"
    "# $  . # #"
    "# @  $ . #"
    "#        #"
    "##########",
    "##########"
    "# .    . #"
    "#  $  $  #"
    "#   ##   #"
    "#    @   #"
    "#        #"
    "##########",
    "###########"
    "#         #"
    "#  $   .  #"
    "#  ### #  #"
    "#  $ @ .  #"
    "#     #   #"
    "#  $   .  #"
    "###########",
    "############"
    "#          #"
    "#  $    .  #"
    "#    ##    #"
    "#  $    .  #"
    "#    @     #"
    "#  $    .  #"
    "#          #"
    "############",
    "############"
    "#    #     #"
    "# $  #  .  #"
    "#    #     #"
    "# @        #"
    "#    #     #"
    "# $  #  .  #"
    "#    #     #"
    "############",
    "############"
    "#          #"
    "#  $  ## . #"
    "#     #    #"
    "#  $  #  . #"
    "#  @       #"
    "#  $  ## . #"
    "#          #"
    "############",
    "############"
    "#.        .#"
    "#  $ ## $  #"
    "#    ##    #"
    "#  $ ## $  #"
    "#.  @     .#"
    "#          #"
    "############",
    "###########"
    "#    #  . #"
    "# $  #    #"
    "#    #  . #"
    "# $  #    #"
    "#    #  . #"
    "# $  #    #"
    "# $@    . #"
    "#    #    #"
    "###########"
};
static const unsigned char level_w[NLEVELS] =
    { 8, 9, 10, 10, 11, 12, 12, 12, 12, 11 };
static const unsigned char level_h[NLEVELS] =
    { 5, 6, 7, 7, 8, 9, 9, 9, 8, 10 };

static void sync_score(void)
{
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

static int is_wall(int x, int y)
{
    if (x < 0 || y < 0 || x >= board_w || y >= board_h)
        return 1;
    return grid[cell_idx(x, y)] == 1;
}

/* desenho de uma casa (incremental: so ela muda) */
static void draw_cell(int cx, int cy)
{
    int idx = cell_idx(cx, cy);
    int g = grid[idx];
    int is_player = 0;
    if (cx == player_x && cy == player_y)
        is_player = 1;
#ifdef SG6
    /* casa 4x3 elementos = 2 bytes; cada byte (2x3) tem
     * uma cor so: detalhe e furo preto, nao outra cor */
    int x = board_ox + cx * 4;
    int y = board_oy + cy * 3;
    rect_el(x, y, 4, 3, C_BG);
    if (g == 1) {
        rect_el(x, y, 4, 3, C_MINE);
        sg_plot_el(x + 1, y + 1, C_BG);
        sg_plot_el(x + 3, y + 1, C_BG);
    } else if (g == 2) {
        rect_el(x, y, 4, 3, goal[idx] ? C_ACC : C_TXT);
        sg_plot_el(x, y, C_BG);
        sg_plot_el(x + 3, y, C_BG);
        sg_plot_el(x + 1, y + 1, C_BG);
        sg_plot_el(x + 2, y + 1, C_BG);
        sg_plot_el(x, y + 2, C_BG);
        sg_plot_el(x + 3, y + 2, C_BG);
    } else if (goal[idx]) {
        sg_plot_el(x + 1, y + 1, C_ACC);
        sg_plot_el(x + 2, y + 1, C_ACC);
        sg_plot_el(x + 1, y, C_ACC);
        sg_plot_el(x + 2, y + 2, C_ACC);
    }
    if (is_player) {
        rect_el(x, y, 4, 3, C_BG);
        rect_el(x + 1, y, 2, 1, C_TXT);
        rect_el(x, y + 1, 4, 2, C_COVER);
        sg_plot_el(x + 1, y + 1, C_BG);
        sg_plot_el(x + 2, y + 1, C_BG);
    }
#else
    int x = board_ox + cx * cell_size;
    int y = board_oy + cy * cell_size;
    int cs = cell_size;
    rect(x, y, cs, cs, C_BG);
    if (g == 1) {
        rect(x, y, cs, cs, C_MINE);
        rect(x, y + cs / 2 - 1, cs, 2, C_BG);
        rect(x + cs / 2 - 1, y, 2, cs / 2 - 1, C_BG);
        rect(x + cs / 4, y + cs / 2 + 1, 2, cs - cs / 2 - 1,
             C_BG);
        rect(x + 3 * cs / 4, y + cs / 2 + 1, 2,
             cs - cs / 2 - 1, C_BG);
    } else if (g == 2) {
#ifdef MONO
        unsigned char body = C_COVERHI;
#else
        unsigned char body = goal[idx] ? C_ACC : C_TXT;
#endif
        rect(x + 1, y + 1, cs - 2, cs - 2, body);
        rect(x + 1, y + 1, cs - 2, 2, C_MINE);
        rect(x + 1, y + cs - 3, cs - 2, 2, C_MINE);
        rect(x + 1, y + 1, 2, cs - 2, C_MINE);
        rect(x + cs - 3, y + 1, 2, cs - 2, C_MINE);
        rect(x + cs / 2 - 1, y + 3, 2, cs - 6, C_MINE);
        rect(x + 3, y + cs / 2 - 1, cs - 6, 2, C_MINE);
        if (goal[idx])
#ifdef MONO
            rect(x + cs / 2 - 2, y + cs / 2 - 2, 4, 4,
                 C_MINE);
#else
            rect(x + cs / 2 - 2, y + cs / 2 - 2, 4, 4,
                 C_COVERHI);
#endif
    } else if (goal[idx]) {
        rect(x + cs / 2 - 2, y + cs / 2 - 2, 4, 4, C_ACC);
        rect(x + cs / 2 - 1, y + 2, 2, 3, C_ACC);
        rect(x + cs / 2 - 1, y + cs - 5, 2, 3, C_ACC);
        rect(x + 2, y + cs / 2 - 1, 3, 2, C_ACC);
        rect(x + cs - 5, y + cs / 2 - 1, 3, 2, C_ACC);
    }
    if (is_player) {
        int hx = x + cs / 2 - 3;
        rect(hx, y + 1, 6, 5, C_COVERHI);
        rect(hx, y + 1, 6, 2, C_MINE);
        rect(x + 3, y + 6, cs - 6, cs - 9, C_COVER);
        rect(x + 1, y + 6, 2, cs / 3, C_COVER);
        rect(x + cs - 3, y + 6, 2, cs / 3, C_COVER);
        rect(x + 3, y + cs - 3, 3, 3, C_MINE);
        rect(x + cs - 6, y + cs - 3, 3, 3, C_MINE);
        if (facing == 0)
            rect(x + cs - 3, y + cs / 2, 2, 2, C_COVERHI);
        else if (facing == 1)
            rect(x + 1, y + cs / 2, 2, 2, C_COVERHI);
    }
#endif
}

static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "F", level);
    pair(buf, " MOV", moves);
    pair(buf, " EMP", pushes);
    text_at(0, buf, C_TXT);
}

static void draw_footer(void)
{
    const char *status;
    if (game_state == 5)
        status = "ARMAZEM PRONTO!";
    else if (banner_timer > 0 && banner_id == 1)
        status = "FASE COMPLETA!";
    else if (banner_timer > 0 && banner_id == 2)
        status = "CAIXA PRESA!";
    else if (crates_on > 0)
        status = "CAIXAS NO PONTO";
    else
        status = "EMPURRE CAIXAS";
#ifdef SG6
    text_at(38, status,
            banner_timer > 0 && banner_id == 2
            ? C_DANGER : C_TXT);
    text_at(42, game_state == 5 ? "M TITULO"
            : control_joystick_mode ? "FOGO DESFAZ"
            : "U DESFAZ R REFAZ", C_ACC);
#else
    text_at(150, status,
            banner_timer > 0 && banner_id == 2
            ? C_DANGER : C_TXT);
    text_at(170, game_state == 5 ? "M TITULO"
            : control_joystick_mode ? "FOGO DESFAZ U R"
            : "U DESFAZ R REFAZ", C_ACC);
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

/* cena do titulo: pilha de caixas e o zelador (desenho proprio) */
static void draw_scene(void)
{
#ifdef SG6
    rect_el(0, 0, 64, 16, C_BG);
    rect_el(0, 12, 64, 2, C_MINE);
    rect_el(8, 4, 12, 8, C_TXT);
    rect_el(22, 4, 12, 8, C_TXT);
    rect_el(15, 0, 12, 4, C_ACC);
    rect_el(46, 2, 4, 3, C_TXT);
    rect_el(44, 5, 8, 7, C_COVER);
    rect_el(52, 7, 6, 3, C_COVER);
    rect_el(58, 5, 5, 7, C_TXT);
#else
    rect(0, 0, 128, 64, C_BG);
    rect(0, 56, 128, 8, C_MINE);
#ifdef MONO
    rect(10, 26, 30, 30, C_COVERHI);
#else
    rect(10, 26, 30, 30, C_TXT);
#endif
    rect(10, 26, 30, 3, C_MINE);
    rect(10, 53, 30, 3, C_MINE);
    rect(23, 29, 4, 24, C_MINE);
#ifdef MONO
    rect(10, 26, 3, 30, C_MINE);
    rect(37, 26, 3, 30, C_MINE);
    rect(44, 26, 3, 30, C_MINE);
    rect(71, 26, 3, 30, C_MINE);
    rect(27, 4, 3, 22, C_MINE);
    rect(54, 4, 3, 22, C_MINE);
    rect(110, 18, 3, 26, C_MINE);
    rect(123, 18, 3, 26, C_MINE);
#endif
#ifdef MONO
    rect(44, 26, 30, 30, C_COVERHI);
#else
    rect(44, 26, 30, 30, C_TXT);
#endif
    rect(44, 26, 30, 3, C_MINE);
    rect(44, 53, 30, 3, C_MINE);
    rect(57, 29, 4, 24, C_MINE);
#ifdef MONO
    rect(27, 4, 30, 22, C_COVERHI);
#else
    rect(27, 4, 30, 22, C_ACC);
#endif
    rect(27, 4, 30, 3, C_MINE);
    rect(40, 7, 4, 19, C_MINE);
    rect(88, 10, 8, 8, C_COVERHI);
    rect(88, 10, 8, 3, C_MINE);
    rect(84, 18, 16, 26, C_COVER);
    rect(100, 24, 10, 5, C_COVER);
#ifdef MONO
    rect(110, 18, 16, 26, C_COVERHI);
#else
    rect(110, 18, 16, 26, C_TXT);
#endif
    rect(110, 18, 16, 3, C_MINE);
    rect(116, 21, 4, 23, C_MINE);
#endif
}

static void draw_title(void)
{
    char buf[24];
    clear_screen();
    draw_scene();
    panel_line(4, "SOKOBAN", C_TXT);
    panel_line(5, "ARMAZEM", C_ACC);
    buf[0] = 0;
    pair(buf, "FASE O/P: ", level);
    panel_line(6, buf, C_TXT);
    panel_line(7, "10 FASES", C_TXT);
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
    panel_line(1, "EMPURRE CAIXAS", C_TXT);
    panel_line(2, "PARA OS PONTOS", C_ACC);
    panel_line(3, "SO EMPURRA", C_TXT);
    panel_line(4, "NUNCA PUXA", C_TXT);
    panel_line(5, "UMA DE CADA VEZ", C_ACC);
    panel_line(6, "CANTO PRENDE", C_DANGER);
    panel_line(7, "U DESFAZ R REFAZ", C_TXT);
    panel_line(8, "N PULA A FASE", C_TXT);
    panel_line(9, "I A O P MOVE", C_TXT);
    panel_line(10, "FOGO DESFAZ", C_TXT);
    panel_line(11, "TODAS NO PONTO", C_ACC);
}

/* ---------------- regras --------------------------------------- */

static void setup_level(void)
{
    const char *data = level_data[level - 1];
    int x, y, idx;
    board_w = level_w[level - 1];
    board_h = level_h[level - 1];
#ifdef SG6
    cell_size = 4;
    board_ox = (64 - board_w * 4) / 2;
    board_oy = 5 + (33 - board_h * 3) / 2;
#else
    cell_size = 128 / board_w;
    if (cell_size > 124 / board_h)
        cell_size = 124 / board_h;
    if (cell_size > 16)
        cell_size = 16;
    board_ox = (128 - board_w * cell_size) / 2;
    board_oy = 20 + (124 - board_h * cell_size) / 2;
#endif
    crates_total = 0;
    crates_on = 0;
    for (y = 0; y < board_h; y++)
        for (x = 0; x < board_w; x++) {
            char ch = data[y * board_w + x];
            idx = cell_idx(x, y);
            grid[idx] = 0;
            goal[idx] = 0;
            if (ch == '#')
                grid[idx] = 1;
            else if (ch == '.')
                goal[idx] = 1;
            else if (ch == '$') {
                grid[idx] = 2;
                crates_total++;
            } else if (ch == '*') {
                grid[idx] = 2;
                goal[idx] = 1;
                crates_total++;
                crates_on++;
            } else if (ch == '@') {
                player_x = x;
                player_y = y;
            } else if (ch == '+') {
                player_x = x;
                player_y = y;
                goal[idx] = 1;
            }
        }
    moves = 0;
    pushes = 0;
    hist_len = 0;
    facing = 0;
    frame_no = 0;
}

static void setup_game(void)
{
    games++;
    score = 0;
    won = 0;
    banner_timer = 0;
    banner_id = 0;
    ignore_fire = 1;
    game_state = 2;
    msg_id = 10;
    setup_level();
    sync_score();
    draw_board();
}

static void restart_level(void)
{
    banner_timer = 0;
    banner_id = 0;
    msg_id = 13;
    setup_level();
    draw_board();
    sfx_flag();
}

static int corner_dead(int x, int y)
{
    int idx = cell_idx(x, y);
    if (grid[idx] != 2 || goal[idx])
        return 0;
    if (is_wall(x, y - 1) && is_wall(x - 1, y))
        return 1;
    if (is_wall(x, y - 1) && is_wall(x + 1, y))
        return 1;
    if (is_wall(x, y + 1) && is_wall(x - 1, y))
        return 1;
    if (is_wall(x, y + 1) && is_wall(x + 1, y))
        return 1;
    return 0;
}

static void level_complete(void)
{
    int points = 1000 - moves - pushes * 2;
    if (points < 100)
        points = 100;
    score += points;
    sync_score();
    sfx_fanfare();
    if (level >= NLEVELS) {
        won = 1;
        game_state = 5;
        msg_id = 91;
        banner_timer = 0;
        draw_header();
        draw_footer();
        return;
    }
    level++;
    banner_id = 1;
    banner_timer = 90;
    msg_id = 20;
    setup_level();
    draw_board();
}

static const int dir_dx[4] = { 1, -1, 0, 0 };
static const int dir_dy[4] = { 0, 0, 1, -1 };

static void try_move(int dir)
{
    int dx = dir_dx[dir], dy = dir_dy[dir];
    int nx = player_x + dx, ny = player_y + dy;
    int pushed = 0;
    facing = dir;
    if (is_wall(nx, ny)) {
        draw_cell(player_x, player_y);
        sfx_bad();
        msg_id = 30;
        return;
    }
    if (grid[cell_idx(nx, ny)] == 2) {
        int bx = nx + dx, by = ny + dy;
        if (is_wall(bx, by) || grid[cell_idx(bx, by)] == 2) {
            draw_cell(player_x, player_y);
            sfx_bad();
            msg_id = 31;
            return;
        }
        if (goal[cell_idx(nx, ny)])
            crates_on--;
        grid[cell_idx(nx, ny)] = 0;
        grid[cell_idx(bx, by)] = 2;
        if (goal[cell_idx(bx, by)])
            crates_on++;
        pushed = 1;
        pushes++;
    }
    if (hist_len >= HIST_MAX) {
        int i;
        for (i = 1; i < HIST_MAX; i++)
            hist[i - 1] = hist[i];
        hist_len = HIST_MAX - 1;
    }
    hist[hist_len++] = (unsigned char)(dir + (pushed ? 4 : 0));
    {
        int ox = player_x, oy = player_y;
        player_x = nx;
        player_y = ny;
        moves++;
        draw_cell(ox, oy);
        if (pushed)
            draw_cell(nx + dx, ny + dy);
        draw_cell(nx, ny);
    }
    draw_header();
    if (pushed) {
        sfx_flag();
        msg_id = 11;
        if (crates_on >= crates_total) {
            level_complete();
            return;
        }
        if (corner_dead(nx + dx, ny + dy)) {
            banner_id = 2;
            banner_timer = 90;
            msg_id = 32;
            draw_footer();
            sfx_bad();
            return;
        }
    } else {
        beep(220, 6, 1);
        msg_id = 12;
    }
}

static void undo_move(void)
{
    int entry, dir, pushed, dx, dy;
    if (hist_len <= 0) {
        sfx_bad();
        msg_id = 33;
        return;
    }
    entry = hist[--hist_len];
    dir = entry & 3;
    pushed = entry & 4;
    dx = dir_dx[dir];
    dy = dir_dy[dir];
    if (pushed) {
        int cx = player_x + dx, cy = player_y + dy;
        if (goal[cell_idx(cx, cy)])
            crates_on--;
        grid[cell_idx(cx, cy)] = 0;
        grid[cell_idx(player_x, player_y)] = 2;
        if (goal[cell_idx(player_x, player_y)])
            crates_on++;
        pushes--;
        draw_cell(cx, cy);
    }
    {
        int ox = player_x, oy = player_y;
        player_x -= dx;
        player_y -= dy;
        moves--;
        facing = dir;
        draw_cell(ox, oy);
        draw_cell(player_x, player_y);
    }
    banner_timer = 0;
    msg_id = 14;
    draw_header();
    draw_footer();
    sfx_ok();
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
    score = 0; hi_score = 0; level = 1; games = 0;
    frame_no = 0; last_input = 0;
    board_w = 8; board_h = 5; moves = 0; pushes = 0;
    player_x = 0; player_y = 0;
    crates_total = 0; crates_on = 0;
    won = 0; msg_id = 0; banner_id = 0; banner_timer = 0;
    ignore_fire = 0; repeat_timer = 0; hist_len = 0;
    facing = 0;
    control_joystick_mode = 0;
    setup_level();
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
        if (ignore_fire) {
            if (fire_held)
                fire_edge = 0;
            else
                ignore_fire = 0;
        }
        frame_no++;
        last_input = input;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'P') {
                level = level >= NLEVELS ? 1 : level + 1;
                draw_title();
            } else if (ev_char == 'O') {
                level = level <= 1 ? NLEVELS : level - 1;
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
            if (banner_timer > 0) {
                banner_timer--;
                if (banner_timer == 0)
                    draw_footer();
            }
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'R') {
                restart_level();
            } else if (ev_char == 'U') {
                undo_move();
            } else if (ev_char == 'N') {
                if (level < NLEVELS) {
                    level++;
                    banner_timer = 0;
                    msg_id = 21;
                    setup_level();
                    draw_board();
                }
            } else if (control_joystick_mode && fire_edge
                       && (input & MOVE_UP)) {
                restart_level();  /* cima+fogo recomeca */
            } else {
                int dir = -1;
                if (input & MOVE_RIGHT) dir = 0;
                else if (input & MOVE_LEFT) dir = 1;
                else if (input & MOVE_DOWN) dir = 2;
                else if (input & MOVE_UP) dir = 3;
                if (dir >= 0
                    && (edge & (MOVE_LEFT | MOVE_RIGHT
                                | MOVE_UP | MOVE_DOWN))) {
                    try_move(dir);
                    repeat_timer = 16;
                } else if (dir >= 0) {
                    if (--repeat_timer <= 0) {
                        repeat_timer = 7;
                        try_move(dir);
                    }
                }
                if (fire_edge && game_state == 2)
                    undo_move();  /* fogo/M desfaz */
            }
        }
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
