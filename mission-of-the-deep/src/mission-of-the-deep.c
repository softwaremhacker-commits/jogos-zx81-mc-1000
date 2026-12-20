/*
 * MISSION OF THE DEEP ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era X-COM: UFO
 * Defense, mas as descricoes publicas NAO
 * confirmam edicao ZX81 dele: X-COM (1994) saiu
 * para DOS, Amiga, CD32 e PlayStation - sem
 * ZX81. Substituto: Mission of the Deep
 * (Macronics, ZX81 16K, 1981, de Don Priestley;
 * fita hoje MIA nas listas publicas), confirmado
 * em descricoes publicas (lista de jogos ZX81,
 * pagina do autor e resenha da epoca, que fala
 * em chegar ao fundo). Slug mission-of-the-deep
 * livre no repositorio e na sequencia 60.
 * Regras recriadas desse nucleo: pilotar o
 * submersivel pela caverna, recolher todos os
 * tesouros, fugir dos tubaroes e das minas,
 * repor o ar nas bolhas, torpedo no fogo e
 * sair pela escotilha do fundo para descer
 * mais; 3 vidas, ar limitado.
 * Recriacao original em C (z88dk, +mc1000) a
 * partir dessas descricoes; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 60 do conjunto ZX 81 - MC 1000. Modo
 * de jogo (-subtype=gaming, TLOAD, pagina
 * reinicializada, placar espelhado, IRQ da ROM
 * nao encadeada, tick proprio), matriz pelo AY
 * com reg7 reescrito a cada varredura, desenho
 * incremental, quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1). CG6
 * 128x192 $80=$98, fiel RG6/HGR -DMONO $80=$9E,
 * SG6 -DSG6 64x48 $80=$60 (A/S global, sem
 * mistura texto+blocos; placar em letras de
 * bloco; EMU1000 nao renderiza SG6). BSS <
 * $4000. Sem soma de comparacoes booleanas.
 */


#define MOVE_UP    8
#define MOVE_FIRE  16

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
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     2
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     1
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#else
/* CG6: agua azul, rocha verde, submersivel
 * e tesouro amarelos, tubarao/mina vermelhos */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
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

static void rect(int x, int y, int w, int h,
                 unsigned char c)
{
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2},
    {4,2,1,2,4}, {0,2,7,2,0}, {1,1,2,4,4},
    {0,2,0,2,0}, {0,0,0,0,2}, {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '+') return font[40];
    if (ch == '/') return font[41];
    if (ch == ':') return font[42];
    if (ch == '.') return font[43];
    if (ch == '=') return font[44];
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
                if (g[r] & (4 >> col)) {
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
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 8; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 8; i++)
        if ((cur & (1 << i)) && !(ev_prev & (1 << i))) {
            ev_char = chars[i];
            break;
        }
    ev_prev = cur;
}

static void input_reset(void)
{
    ev_prev = 0;
    ev_char = 0;
}

int held_p, held_o, held_a, held_s, held_k, held_l;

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
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    if (!control_joystick_mode) {
        /* P O A S K L seguradas (cerco e ajuste) */
        static const unsigned char latch[6] =
            {0xFE, 0x7F, 0xFD, 0xF7, 0xF7, 0xEF};
        static const unsigned char mask[6] =
            {0x04, 0x02, 0x01, 0x04, 0x02, 0x02};
        int *held[6];
        int i;
        held[0] = &held_p;
        held[1] = &held_o;
        held[2] = &held_a;
        held[3] = &held_s;
        held[4] = &held_k;
        held[5] = &held_l;
        for (i = 0; i < 6; i++)
            if (scan_line(latch[i]) & mask[i])
                *held[i] = 1;
        if (scan_line(0xDF) & 0x02)
            input_fire_key = 1;           /* M */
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
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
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

static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    if (kind == 4)
        ay_noise(12, 8);
    beep(per[kind], 10, kind == 3 ? 6 : 3);
    if (kind == 4)
        ay_noise(16, 0);
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)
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

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}




/* ---------------- o jogo ----------------------------------------
 * Mission of the Deep (ZX81 16K, Macronics, 1981,
 * de Don Priestley; fita hoje MIA nas listas
 * publicas). Descricoes publicas confirmam o
 * titulo, a editora e a maquina; a resenha da
 * epoca fala em chegar ao fundo. Recriacao
 * propria desse nucleo: pilotar o submersivel
 * pela caverna, recolher todos os tesouros,
 * fugir dos tubaroes e das minas, repor o ar
 * nas bolhas e sair pela escotilha do fundo
 * para a profundidade seguinte. Valores no
 * README. */

#define COLS 16
#define ROWS 18
#define MAZE_Y 28
#define CELL_H 8
#define NSHARK 3

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, player_dir, want_dir;
int dots_left, dots_eaten, ghosts_eaten, deaths;
int boosts, frightened, chain, end_reason;
int air_left, torp_x, torp_y, torp_dir, torp_on;
int ghost_x[NSHARK], ghost_y[NSHARK], ghost_dir[NSHARK];
unsigned char maze[COLS * ROWS];
static int prev_input, move_timer, ghost_timer;
int prev_fire_key;
static int torp_timer, death_timer;
static int header_cache, msg_cache;
static unsigned int rng_state;

#if defined(SG6)
#define C_WALL 2
#define C_PELLET 1
#define C_POWER 0
#define C_PLAYER 1
#define C_GH 3
#define C_FRIGHT 0
#elif defined(MONO)
#define C_WALL 0
#define C_PELLET 0
#define C_POWER 0
#define C_PLAYER 0
#define C_GH 0
#define C_FRIGHT 0
#else
#define C_WALL 0
#define C_PELLET 1
#define C_POWER 0
#define C_PLAYER 1
#define C_GH 3
#define C_FRIGHT 0
#endif

/* # rocha . tesouro o bolha de ar X mina
 * P submersivel S tubarao E escotilha do fundo */
static const char *const maze_def[3][ROWS] = {
    {
    "################",
    "#. o  .  ##.   #",
    "#.P   X.    .S #",
    "#  . ## .  ##. #",
    "#  #.    .#   .#",
    "#  # .o   #  X #",
    "#.    .##  .   #",
    "# ##   .   ##  #",
    "#  . S  .  # . #",
    "#  ##    ##   .#",
    "#    . X  .    #",
    "#.o   .##  . # #",
    "# .  # .    .# #",
    "# S. #  ##   . #",
    "#   .  ##.  o .#",
    "#  ##.    .##  #",
    "#.    . E  .   #",
    "################"
    },
    {
    "################",
    "#.   ##    o   #",
    "#.P    . ## .S #",
    "#  ##   .    # #",
    "#   .  X . #  .#",
    "# o  ##   .##  #",
    "#.   #.    .   #",
    "# .#   .S  ##  #",
    "#  #  ##.    . #",
    "#   .  # .  X .#",
    "# ## . #  ##   #",
    "#.   o.   #.   #",
    "# .##  .  # .# #",
    "#  .   S.    . #",
    "# ##.   ##   o.#",
    "#    X    . ## #",
    "#.    . E  .   #",
    "################"
    },
    {
    "################",
    "#.o   .#   .   #",
    "#.P    #   X.S #",
    "#  . ###.  ##. #",
    "#  #.    .    .#",
    "#  # .o  ##    #",
    "#.    .#   .#  #",
    "# ##   #  S #  #",
    "#  . #  .   #. #",
    "#   .### ##   .#",
    "#  X .    .    #",
    "#.o   .##  . # #",
    "# .  # .    .# #",
    "# S. #  ##   . #",
    "#   .  ##.  o .#",
    "#  ##.    .##  #",
    "#.    . E  .   #",
    "################"
    }
};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    level_no = round_no;
    frightened = air_left;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) {
        scat(buf, "-");
        num_to_str(num, -v);
    } else
        num_to_str(num, v);
    scat(buf, num);
}

static void rect_log(int x, int y, int w, int h,
                     unsigned char c)
{
#ifdef SG6
    int ew = (w + 1) / 2;
    int eh = (h + 3) / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static int cell_at(int x, int y)
{
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS)
        return '#';
    return maze[y * COLS + x];
}

static int passable(int x, int y)
{
    int c = cell_at(x, y);
    if (c == '#')
        return 0;
    if (c == 'E' && dots_left > 0)
        return 0;
    return 1;
}

static void dir_delta(int dir, int *dx, int *dy)
{
    *dx = 0; *dy = 0;
    if (dir == MOVE_LEFT) *dx = -1;
    else if (dir == MOVE_RIGHT) *dx = 1;
    else if (dir == MOVE_UP) *dy = -1;
    else if (dir == MOVE_DOWN) *dy = 1;
}

/* ---------------- desenho -------------------------------------- */

static void draw_header(void)
{
    char buf[48];
    int code = (int)score + dots_left * 1009 + lives * 31
        + round_no * 101 + ghosts_eaten * 17 + deaths
        + (air_left / 30) * 7919;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "P", (int)score);
    pair(buf, " V", lives);
    pair(buf, " D", round_no);
    pair(buf, " A", air_left / 30);
    text_at(1, buf, C_TXT);
#else
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
    pair(buf, " PROF ", round_no);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TESOUROS ", dots_left);
    pair(buf, " AR ", air_left / 30);
    small_text_at(11, buf, C_ACC);
#endif
}

static void draw_msg(void)
{
    const char *s;
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
#ifdef SG6
    if (msg_id == 1) s = "RECOLHA TESOURO";
    else if (msg_id == 2) s = "AR REPOSTO!";
    else if (msg_id == 3) s = "ALVO DESTRUIDO";
    else if (msg_id == 4) s = "PERDEU O SUB!";
    else if (msg_id == 5) s = "MAIS FUNDO!";
    else if (msg_id == 6) s = "FIM DE JOGO";
    else if (msg_id == 7) s = "TORPEDO!";
    else if (msg_id == 8) s = "ESCOTILHA ABERTA";
    else if (msg_id == 9) s = "SEM AR!";
    else s = "FUJA TUBAROES";
#else
    if (msg_id == 1) s = "RECOLHA OS TESOUROS!";
    else if (msg_id == 2) s = "BOLHA DE AR! +AR";
    else if (msg_id == 3) s = "ALVO DESTRUIDO!";
    else if (msg_id == 4) s = "PERDEU O SUBMERSIVEL!";
    else if (msg_id == 5) s = "DESCEU! +500";
    else if (msg_id == 6) s = "FIM DE JOGO";
    else if (msg_id == 7) s = "TORPEDO LANCADO!";
    else if (msg_id == 8) s = "ESCOTILHA ABERTA! DESCA!";
    else if (msg_id == 9) s = "ACABOU O AR!";
    else s = "FUJA DOS TUBAROES E MINAS";
#endif
#ifdef SG6
    text_at(45, s, C_ACC);
#else
    small_text_at(182, s, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_cell(int x, int y)
{
    int px = x * 8;
    int py = MAZE_Y + y * CELL_H;
    int c = cell_at(x, y);
    rect_log(px, py, 8, CELL_H, C_BG);
    if (c == '#') {
        rect_log(px, py, 8, CELL_H, C_WALL);
#ifndef SG6
        rect_log(px + 1, py + 1, 6, CELL_H - 2, C_BG);
        rect_log(px + 2, py + 3, 4, 2, C_WALL);
#endif
    } else if (c == '.') {
        rect_log(px + 2, py + 3, 4, 3, C_PELLET);
        rect_log(px + 3, py + 2, 2, 1, C_PELLET);
    } else if (c == 'o') {
        rect_log(px + 2, py + 1, 4, 5, C_POWER);
        rect_log(px + 3, py + 2, 2, 3, C_BG);
    } else if (c == 'X') {
        rect_log(px + 3, py + 1, 2, 6, C_GH);
        rect_log(px + 1, py + 3, 6, 2, C_GH);
        rect_log(px + 2, py + 2, 4, 4, C_GH);
    } else if (c == 'E') {
        rect_log(px, py + 1, 8, 6,
                 dots_left > 0 ? C_GH : C_PELLET);
        rect_log(px + 2, py + 3, 4, 2, C_BG);
    }
}

static void draw_player(void)
{
    int px = player_x * 8;
    int py = MAZE_Y + player_y * CELL_H;
    rect_log(px, py + 2, 8, 4, C_PLAYER);
    rect_log(px + 3, py, 3, 2, C_PLAYER);
    rect_log(px + 4, py + 3, 2, 2, C_BG);
    if (player_dir == MOVE_LEFT)
        rect_log(px + 7, py + 1, 1, 6, C_ACC);
    else
        rect_log(px, py + 1, 1, 6, C_ACC);
}

static void draw_ghost(int i)
{
    int px = ghost_x[i] * 8;
    int py = MAZE_Y + ghost_y[i] * CELL_H;
    rect_log(px, py + 2, 8, 3, C_GH);
    rect_log(px + 3, py, 2, 2, C_GH);
    if (ghost_dir[i] == MOVE_LEFT) {
        rect_log(px + 7, py + 1, 1, 5, C_GH);
        rect_log(px + 1, py + 3, 1, 1, C_BG);
    } else {
        rect_log(px, py + 1, 1, 5, C_GH);
        rect_log(px + 6, py + 3, 1, 1, C_BG);
    }
}

static void draw_torp(void)
{
    int px = torp_x * 8;
    int py = MAZE_Y + torp_y * CELL_H;
    rect_log(px + 1, py + 3, 6, 2, C_ACC);
}

static void draw_actors(void)
{
    int i;
    draw_player();
    for (i = 0; i < NSHARK; i++)
        draw_ghost(i);
    if (torp_on)
        draw_torp();
}

static void draw_field(void)
{
    int x, y;
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    sync_score();
    draw_header();
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            draw_cell(x, y);
    draw_actors();
    draw_msg();
}

static void draw_scene(void)
{
    int col, row;
#ifdef SG6
    rect_el(0, 0, 64, 15, C_BG);
    for (row = 0; row < 3; row++)
        for (col = 0; col < 8; col++)
            if ((col + row) % 3 != 0)
                rect_el(col * 8, 2 + row * 4, 6, 3, C_WALL);
    rect_el(24, 6, 10, 4, C_PLAYER);
    rect_el(28, 4, 4, 2, C_PLAYER);
    rect_el(44, 6, 10, 4, C_GH);
    rect_el(44, 4, 2, 2, C_GH);
    for (col = 0; col < 6; col++)
        rect_el(6 + col * 9, 13, 2, 2, C_PELLET);
#else
    rect(0, 0, 128, 64, C_BG);
    for (row = 0; row < 3; row++)
        for (col = 0; col < 8; col++)
            if ((col + row) % 3 != 0) {
                rect(col * 16, 4 + row * 14, 14, 10, C_WALL);
                rect(col * 16 + 2, 6 + row * 14, 10, 6, C_BG);
            }
    rect(40, 24, 26, 10, C_PLAYER);
    rect(50, 18, 8, 6, C_PLAYER);
    rect(52, 27, 4, 4, C_BG);
    rect(84, 24, 26, 8, C_GH);
    rect(94, 18, 5, 6, C_GH);
    rect(84, 21, 3, 14, C_GH);
    for (col = 0; col < 6; col++)
        rect(8 + col * 20, 52, 5, 4, C_PELLET);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "MISSION OF", "THE DEEP",
        "RECOLHA TESOURO", "A NIVEL H AJUDA",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {
        "AJUDA", "DESCA A CAVERNA",
        "RECOLHA TESOURO", "50 CADA TESOURO",
        "BOLHA REPOE O AR", "FUJA TUBAROES",
        "MINAS MATAM", "FOGO E TORPEDO",
        "ESCOTILHA NO FUNDO", "SO ABRE SEM TESOURO",
        "A L K S MOVE", "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DE JOGO", C_ACC);
    if (round_no >= 4)
        panel_line(5, "MERGULHADOR!", C_TXT);
    else if (dots_eaten >= 20)
        panel_line(5, "BOM TESOURO", C_TXT);
    else
        panel_line(5, "O FUNDO VENCEU", C_TXT);
    buf[0] = 0;
    pair(buf, "TESOUROS ", dots_eaten);
    pair(buf, " ALVOS ", ghosts_eaten);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PROFUNDIDADE ", round_no);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TOTAL ", (int)score);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- fluxo ---------------------------------------- */

static const char *const *cur_map(void)
{
    return maze_def[(round_no - 1) % 3];
}

static void reset_positions(void)
{
    int x, y, gi = 0;
    const char *const *map = cur_map();
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++) {
            char c = map[y][x];
            if (c == 'P') {
                player_x = x; player_y = y;
            } else if (c == 'S' && gi < NSHARK) {
                ghost_x[gi] = x; ghost_y[gi] = y;
                ghost_dir[gi] = MOVE_LEFT;
                gi++;
            }
        }
    player_dir = MOVE_RIGHT;
    want_dir = MOVE_RIGHT;
    torp_on = 0;
    chain = 0;
}

static void refill_air(void)
{
    air_left = 1500 - skill_mode * 150
        - (round_no - 1) * 60;
    if (air_left < 750)
        air_left = 750;
}

static void setup_round(void)
{
    int x, y;
    const char *const *map = cur_map();
    dots_left = 0;
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++) {
            char c = map[y][x];
            if (c == 'P' || c == 'S')
                c = ' ';
            maze[y * COLS + x] = (unsigned char)c;
            if (c == '.')
                dots_left++;
        }
    reset_positions();
    refill_air();
    move_timer = 0;
    ghost_timer = 0;
    torp_timer = 0;
    death_timer = 0;
    prev_input = MOVE_FIRE;
    prev_fire_key = 1;
    msg_id = 0;
    sync_score();
}

static void setup_game(void)
{
    games++;
    score = 0;
    round_no = skill_mode;
    lives = 3;
    dots_eaten = 0;
    ghosts_eaten = 0;
    deaths = 0;
    boosts = 0;
    end_reason = 0;
    game_state = 2;
    setup_round();
    draw_field();
    set_msg(1);
    sfx_flag();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    sync_score();
    set_msg(6);
    draw_game_over();
    sfx_fanfare();
}

static void lose_life(int msg)
{
    lives--;
    deaths++;
    sync_score();
    header_cache = -30000;
    draw_header();
    set_msg(msg);
    sfx_boom();
    if (lives <= 0) {
        game_over();
        return;
    }
    death_timer = 45;
}

static void check_collision(void)
{
    int i;
    if (game_state != 2 || death_timer > 0)
        return;
    if (cell_at(player_x, player_y) == 'X') {
        lose_life(4);
        return;
    }
    for (i = 0; i < NSHARK; i++)
        if (ghost_x[i] == player_x
            && ghost_y[i] == player_y) {
            lose_life(4);
            return;
        }
}

static void collect_at_player(void)
{
    int c = cell_at(player_x, player_y);
    if (c == '.' || c == 'o') {
        maze[player_y * COLS + player_x] = ' ';
        if (c == '.') {
            dots_left--;
            dots_eaten++;
            score += 50;
            if (dots_left <= 0) {
                set_msg(8);
                draw_cell(8, 16);
                sfx_fanfare();
            }
        } else {
            score += 25;
            air_left += 600;
            set_msg(2);
            sfx_flag();
        }
        sync_score();
        header_cache = -30000;
        draw_header();
    }
    if (c == 'E' && dots_left <= 0) {
        score += 500;
        round_no++;
        sync_score();
        setup_round();
        draw_field();
        set_msg(5);
        sfx_fanfare();
    }
}

static void move_player(int dirs)
{
    int dx, dy, nx, ny;
    if (!dirs)
        return;
    dir_delta(want_dir, &dx, &dy);
    nx = player_x + dx;
    ny = player_y + dy;
    if (!passable(nx, ny)) {
        if (cell_at(nx, ny) == 'E')
            set_msg(1);
        return;
    }
    draw_cell(player_x, player_y);
    player_x = nx;
    player_y = ny;
    collect_at_player();
    if (game_state != 2)
        return;
    draw_player();
    check_collision();
}

static void move_shark(int i)
{
    int dx, dy;
    dir_delta(ghost_dir[i], &dx, &dy);
    if (!passable(ghost_x[i] + dx, ghost_y[i])
        || cell_at(ghost_x[i] + dx, ghost_y[i]) == 'X'
        || cell_at(ghost_x[i] + dx, ghost_y[i]) == 'E') {
        ghost_dir[i] = ghost_dir[i] == MOVE_LEFT
            ? MOVE_RIGHT : MOVE_LEFT;
        dir_delta(ghost_dir[i], &dx, &dy);
        if (!passable(ghost_x[i] + dx, ghost_y[i]))
            return;
    }
    draw_cell(ghost_x[i], ghost_y[i]);
    ghost_x[i] += dx;
    draw_ghost(i);
    draw_player();
}

static void torp_hit_check(void)
{
    int i;
    if (!torp_on)
        return;
    if (cell_at(torp_x, torp_y) == '#') {
        torp_on = 0;
        draw_cell(torp_x, torp_y);
        return;
    }
    if (cell_at(torp_x, torp_y) == 'X') {
        maze[torp_y * COLS + torp_x] = ' ';
        torp_on = 0;
        score += 100;
        ghosts_eaten++;
        draw_cell(torp_x, torp_y);
        sync_score();
        header_cache = -30000;
        draw_header();
        set_msg(3);
        sfx_boom();
        return;
    }
    for (i = 0; i < NSHARK; i++)
        if (ghost_x[i] == torp_x && ghost_y[i] == torp_y) {
            torp_on = 0;
            score += 200;
            ghosts_eaten++;
            draw_cell(torp_x, torp_y);
            /* tubarao volta ao spawn da direita */
            ghost_x[i] = 13;
            ghost_y[i] = 2 + i * 5;
            if (!passable(ghost_x[i], ghost_y[i])) {
                ghost_x[i] = 8;
                ghost_y[i] = 8;
            }
            ghost_dir[i] = MOVE_LEFT;
            draw_ghost(i);
            sync_score();
            header_cache = -30000;
            draw_header();
            set_msg(3);
            sfx_boom();
            return;
        }
}

static void move_torp(void)
{
    int dx, dy;
    if (!torp_on)
        return;
    dir_delta(torp_dir, &dx, &dy);
    draw_cell(torp_x, torp_y);
    torp_x += dx;
    torp_y += dy;
    if (torp_x < 0 || torp_x >= COLS) {
        torp_on = 0;
        return;
    }
    torp_hit_check();
    if (torp_on)
        draw_torp();
}

static void play_frame(int input)
{
    int dirs = input & (MOVE_UP | MOVE_DOWN
                        | MOVE_LEFT | MOVE_RIGHT);
    int fire_edge = 0;
    int ginterval, i;
    if (!control_joystick_mode) {
        /* teclado puro: ignora as linhas do joystick */
        dirs = 0;
        if (held_a || held_o) dirs |= MOVE_LEFT;
        if (held_l || held_p) dirs |= MOVE_RIGHT;
        if (held_k) dirs |= MOVE_UP;
        if (held_s) dirs |= MOVE_DOWN;
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == '[')
            fire_edge = 1;
        if (input_fire_key && !prev_fire_key)
            fire_edge = 1;
        prev_fire_key = input_fire_key;
    } else {
        if ((input & MOVE_FIRE) && !(prev_input & MOVE_FIRE))
            fire_edge = 1;
    }
    prev_input = dirs | (input & MOVE_FIRE);

    if (dirs & MOVE_LEFT) {
        want_dir = MOVE_LEFT;
        player_dir = MOVE_LEFT;
    } else if (dirs & MOVE_RIGHT) {
        want_dir = MOVE_RIGHT;
        player_dir = MOVE_RIGHT;
    } else if (dirs & MOVE_UP) want_dir = MOVE_UP;
    else if (dirs & MOVE_DOWN) want_dir = MOVE_DOWN;

    if (death_timer > 0) {
        death_timer--;
        if (death_timer == 0) {
            reset_positions();
            refill_air();
            draw_field();
            set_msg(1);
        }
        return;
    }

    /* ar: o relogio da missao */
    air_left--;
    frightened = air_left;
    if ((air_left % 30) == 0) {
        header_cache = -30000;
        draw_header();
    }
    if (air_left <= 0) {
        lose_life(9);
        return;
    }

    /* fogo: torpedo na direcao do submersivel */
    if (fire_edge && !torp_on) {
        torp_on = 1;
        torp_dir = player_dir;
        torp_x = player_x;
        torp_y = player_y;
        torp_timer = 0;
        boosts++;
        set_msg(7);
        sfx_flag();
        move_torp();
    }
    if (torp_on) {
        torp_timer++;
        if (torp_timer >= 2) {
            torp_timer = 0;
            move_torp();
        }
    }

    move_timer++;
    if (move_timer >= 4) {
        move_timer = 0;
        move_player(dirs);
        if (game_state != 2)
            return;
    }

    ginterval = 7 - skill_mode;
    if (round_no > 3)
        ginterval--;
    if (ginterval < 3)
        ginterval = 3;
    ghost_timer++;
    if (ghost_timer >= ginterval) {
        ghost_timer = 0;
        for (i = 0; i < NSHARK; i++) {
            move_shark(i);
            check_collision();
            if (game_state != 2)
                return;
        }
    }
}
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
    volatile unsigned char *page =
        (volatile unsigned char *)0x0100;
    memset((void *)page, 0xFF, 256);
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    memset((void *)MC_RECORD, 0, 16);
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
    round_no = 1;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    lives = 3;
    dots_left = 0;
    air_left = 1350;
    setup_round();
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
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
                round_no = skill_mode;
                setup_round();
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
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
