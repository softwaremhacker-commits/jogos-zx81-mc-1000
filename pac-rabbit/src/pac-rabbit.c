/*
 * PAC RABBIT ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era Golden Axe, mas as
 * descricoes publicas NAO confirmam edicao ZX81 dele
 * (Sega, 1989, arcade; conversao ZX Spectrum em 1990
 * e outras plataformas - sem ZX81). Substituto:
 * Pac Rabbit (1983, ZX81 16K), confirmado em
 * descricoes publicas, slug pac-rabbit livre no
 * repositorio e na sequencia 55.
 * Regras nas descricoes publicas: coelho come todas
 * as cenouras de um labirinto grande fugindo de
 * quatro cacadores/caes; cenouras magicas invertem
 * os cacadores, que podem ser comidos (10 pontos;
 * cenoura comum 1 ponto); buracos nas laterais
 * levam ao outro lado; dez vidas; seis labirintos
 * em dois conjuntos e escolha de velocidade.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes; nenhuma ROM baixada, nenhum
 * codigo, desenho ou som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 55 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * proprio), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). CG6
 * 128x192 $80=$98, fiel RG6/HGR -DMONO $80=$9E, SG6
 * -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; placar em letras de bloco; EMU1000
 * nao renderiza SG6). BSS < $4000. Sem soma de
 * comparacoes booleanas em C/sccz80.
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
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#else
/* CG6: floresta verde, ursa amarela, cacador azul */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   2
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
    ld      (hl), 0x00  /* fundo verde CG6 */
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
static int input_fire_key;
static unsigned int ev_prev;
static int ev_char;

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
 * Pac Rabbit (ZX81, 1983): coelho come as cenouras do
 * labirinto fugindo de 4 cacadores; cenoura magica
 * inverte os cacadores (comiveis, 10 pts; comum 1 pt);
 * buracos laterais levam ao outro lado; 10 vidas; 6
 * labirintos; velocidade escolhida no titulo (A).
 * Adaptacoes numericas proprias no README (labirintos
 * 16x11 desenhados p/ esta versao, 4 magicas, tempos
 * e velocidades, fogo = pausa). */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int rabbit_x, rabbit_y, face_x, face_y;
int carrots_left, carrots_eaten, magic_eaten;
int hunters_eaten, tunnels_used, captures;
int mazes_done, pauses, paused, frightened;
int invuln_timer, end_reason, maze_no;
int hunter_x[4], hunter_y[4], hunter_stun[4];
static int prev_input, step_timer, hunter_timer;
static int header_cache, msg_cache;
static unsigned int rng_state;
static char map_cells[11][17];

static const char *map_row(int maze, int y)
{
    int v = maze % 3;
    if (y == 0 || y == 10) return "################";
    if (y == 1 || y == 9) return "#..............#";
    if (y == 3 || y == 7) return "................";
    if (y == 5) {
        if (v == 2) return "......#..#......";
        return ".......##.......";
    }
    if (v == 0) {
        if (y == 2 || y == 8) return "#.##..##..##...#";
        return "#..##..##..##..#";
    }
    if (v == 1) {
        if (y == 2 || y == 8) return "#...##..##..##.#";
        return "#.##...##...##.#";
    }
    if (y == 2 || y == 8) return "#..#....#....#.#";
    return "#....##....##..#";
}

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    level_no = skill_mode;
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

/* ---------------- desenho -------------------------------------- */

static void draw_header(void)
{
    char buf[48];
    int code = (int)score + carrots_left * 131
        + lives * 1009 + round_no * 31
        + frightened / 30 * 17 + paused * 7;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "PTS", (int)score);
    pair(buf, " VID", lives);
    pair(buf, " LAB", maze_no + 1);
    text_at(1, buf, C_TXT);
#else
    pair(buf, "PTS ", (int)score);
    pair(buf, " CEN ", carrots_left);
    pair(buf, " VIDAS ", lives);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "LABIRINTO ", maze_no + 1);
    scat(buf, "/6");
    pair(buf, " VELOC ", skill_mode);
    if (frightened > 0)
        scat(buf, " MAGIA!");
    if (paused)
        scat(buf, " PAUSA");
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
    if (msg_id == 1) s = "CENOURA MAGICA!";
    else if (msg_id == 2) s = "COMA O CACADOR!";
    else if (msg_id == 3) s = "CACADOR COMIDO!";
    else if (msg_id == 4) s = "PEGO! -1 VIDA";
    else if (msg_id == 5) s = "LABIRINTO LIMPO!";
    else if (msg_id == 6) s = "TUNEL!";
    else if (msg_id == 7) s = "PAUSA";
    else s = "COMA CENOURAS";
#else
    if (msg_id == 1) s = "CENOURA MAGICA!";
    else if (msg_id == 2) s = "COMA OS CACADORES!";
    else if (msg_id == 3) s = "CACADOR COMIDO +10";
    else if (msg_id == 4) s = "PEGO PELO CACADOR!";
    else if (msg_id == 5) s = "LABIRINTO LIMPO!";
    else if (msg_id == 6) s = "PELO TUNEL!";
    else if (msg_id == 7) s = "PAUSA - FOGO VOLTA";
    else s = "COMA TODAS AS CENOURAS";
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

static void draw_rabbit_shape(int px, int py)
{
    /* orelhas longas, corpo, olho (desenho proprio) */
    rect_log(px + 2, py, 1, 5, C_TXT);
    rect_log(px + 5, py, 1, 5, C_TXT);
    rect_log(px + 2, py + 1, 1, 3, C_ACC);
    rect_log(px + 5, py + 1, 1, 3, C_ACC);
    rect_log(px + 1, py + 5, 6, 5, C_TXT);   /* cabeca */
    rect_log(px + 2, py + 10, 4, 3, C_TXT);  /* corpo */
    if (face_x < 0)
        rect_log(px + 2, py + 7, 1, 1, C_BG);
    else
        rect_log(px + 5, py + 7, 1, 1, C_BG);
    rect_log(px + 1, py + 13, 2, 1, C_ACC);  /* patas */
    rect_log(px + 5, py + 13, 2, 1, C_ACC);
}

static void draw_hunter_shape(int px, int py)
{
    unsigned char body = frightened > 0 ? C_GHOST : C_ACC;
    rect_log(px + 1, py + 2, 2, 3, body);    /* orelhas cao */
    rect_log(px + 5, py + 2, 2, 3, body);
    rect_log(px + 1, py + 4, 6, 4, body);    /* cabeca */
    rect_log(px + 2, py + 8, 4, 4, body);    /* corpo */
    rect_log(px + 2, py + 6, 1, 1, C_TXT);   /* olhos */
    rect_log(px + 5, py + 6, 1, 1, C_TXT);
    rect_log(px + 1, py + 12, 2, 2, body);   /* patas */
    rect_log(px + 5, py + 12, 2, 2, body);
}

static void draw_cell(int x, int y)
{
    int px = x * 8;
    int py = 24 + y * 14;
    int i;
    char c = map_cells[y][x];
    rect_log(px, py, 8, 14, C_BG);
    if (c == '#') {                          /* parede */
        rect_log(px, py + 1, 8, 12, C_GHOST);
        rect_log(px + 1, py + 3, 6, 2, C_BG);
        rect_log(px + 1, py + 9, 6, 2, C_BG);
    } else if (c == '.') {                   /* cenoura */
        rect_log(px + 3, py + 5, 2, 5, C_ACC);
        rect_log(px + 3, py + 3, 2, 2, C_TXT);
    } else if (c == '*') {                   /* magica */
        rect_log(px + 2, py + 1, 1, 4, C_TXT);
        rect_log(px + 5, py + 1, 1, 4, C_TXT);
        rect_log(px + 2, py + 5, 4, 4, C_ACC);
        rect_log(px + 3, py + 9, 2, 4, C_ACC);
    }
    for (i = 0; i < 4; i++)
        if (hunter_x[i] == x && hunter_y[i] == y)
            draw_hunter_shape(px, py);
    if (rabbit_x == x && rabbit_y == y)
        draw_rabbit_shape(px, py);
}

static void draw_maze(void)
{
    int x, y;
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    sync_score();
    draw_header();
    for (y = 0; y < 11; y++)
        for (x = 0; x < 16; x++)
            draw_cell(x, y);
    draw_msg();
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 16, C_BG);
    for (i = 0; i < 8; i++) {
        rect_el(2 + i * 8, 3, 2, 6, C_ACC);
        rect_el(2 + i * 8, 1, 2, 2, C_TXT);
    }
    rect_el(0, 12, 64, 2, C_GHOST);
#else
    rect(0, 0, 128, 64, C_BG);
    for (i = 0; i < 8; i++) {                /* cenouras */
        rect(4 + i * 16, 8, 2, 8, C_TXT);
        rect(8 + i * 16, 8, 2, 8, C_TXT);
        rect(4 + i * 16, 16, 6, 14, C_ACC);
        rect(6 + i * 16, 30, 2, 10, C_ACC);
    }
    rect(0, 52, 128, 12, C_GHOST);
    /* coelho grande (forma propria) */
    rect(30, 6, 5, 22, C_TXT);
    rect(42, 6, 5, 22, C_TXT);
    rect(31, 10, 3, 14, C_ACC);
    rect(43, 10, 3, 14, C_ACC);
    rect(26, 28, 26, 18, C_TXT);
    rect(32, 34, 4, 4, C_BG);
    rect(44, 34, 4, 4, C_BG);
    rect(30, 46, 18, 8, C_TXT);
    /* cao cacador */
    rect(86, 24, 8, 14, C_ACC);
    rect(102, 24, 8, 14, C_ACC);
    rect(84, 34, 28, 14, C_ACC);
    rect(90, 40, 4, 4, C_TXT);
    rect(102, 40, 4, 4, C_TXT);
    rect(88, 48, 20, 6, C_ACC);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "PAC RABBIT", "COMA CENOURAS",
        "FUJA DOS CAES", "A VELOC H AJUDA",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "VELOC ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {
        "AJUDA", "COELHO NO MAZE",
        "COMA CENOURAS", "1 PONTO CADA",
        "MAGICA INVERTE", "CACADOR VALE 10",
        "TUNEIS LATERAIS", "10 VIDAS",
        "6 LABIRINTOS", "FOGO E PAUSA",
        "O K A L MOVE", "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    draw_scene();
    panel_line(4, "SEM VIDAS!", C_ACC);
    panel_line(5, "OS CAES VENCEM", C_TXT);
    buf[0] = 0;
    pair(buf, "LABIRINTOS ", mazes_done);
    pair(buf, " CEN ", carrots_eaten);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CACADORES ", hunters_eaten);
    pair(buf, " MAGIAS ", magic_eaten);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- fluxo ---------------------------------------- */

static void reset_positions(void)
{
    static const int sx[4] = {7, 8, 7, 8};
    static const int sy[4] = {3, 3, 7, 7};
    int i;
    rabbit_x = 8;
    rabbit_y = 9;
    face_x = 1;
    face_y = 0;
    for (i = 0; i < 4; i++) {
        hunter_x[i] = sx[i];
        hunter_y[i] = sy[i];
        hunter_stun[i] = 30 + i * 30;
    }
    step_timer = 0;
    hunter_timer = 0;
}

static void setup_round(void)
{
    int x, y;
    maze_no = (round_no - 1) % 6;
    frightened = 0;
    paused = 0;
    invuln_timer = 60;
    end_reason = 0;
    prev_input = 0;
    for (y = 0; y < 11; y++) {
        const char *r = map_row(maze_no, y);
        for (x = 0; x < 16; x++)
            map_cells[y][x] = r[x];
        map_cells[y][16] = 0;
    }
    /* cenouras magicas nos cantos */
    map_cells[1][1] = '*';
    map_cells[1][14] = '*';
    map_cells[9][1] = '*';
    map_cells[9][14] = '*';
    reset_positions();
    map_cells[rabbit_y][rabbit_x] = ' ';
    for (x = 0; x < 4; x++)
        map_cells[hunter_y[x]][hunter_x[x]] = ' ';
    carrots_left = 0;
    for (y = 0; y < 11; y++)
        for (x = 0; x < 16; x++) {
            if (map_cells[y][x] == '.')
                carrots_left++;
            if (map_cells[y][x] == '*')
                carrots_left++;
        }
    msg_id = 0;
    sync_score();
}

static void setup_game(void)
{
    games++;
    score = 0;
    round_no = 1;
    lives = 10;
    carrots_eaten = 0;
    magic_eaten = 0;
    hunters_eaten = 0;
    tunnels_used = 0;
    captures = 0;
    mazes_done = 0;
    pauses = 0;
    game_state = 2;
    setup_round();
    draw_maze();
    sfx_flag();
}

static void game_over(int reason)
{
    end_reason = reason;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_boom();
}

static void maze_cleared(void)
{
    mazes_done++;
    score += 100;
    round_no++;
    setup_round();
    draw_maze();
    set_msg(5);
    sfx_fanfare();
}

static void eat_hunter(int i)
{
    int ox = hunter_x[i], oy = hunter_y[i];
    hunters_eaten++;
    score += 10;
    hunter_x[i] = 8;
    hunter_y[i] = 3;
    hunter_stun[i] = 180;
    draw_cell(ox, oy);
    draw_cell(hunter_x[i], hunter_y[i]);
    set_msg(3);
    sync_score();
    draw_header();
    sfx_ok();
}

static void rabbit_caught(void)
{
    captures++;
    lives--;
    frightened = 0;
    set_msg(4);
    sync_score();
    draw_header();
    sfx_bad();
    if (lives <= 0) {
        game_over(1);
        return;
    }
    reset_positions();
    invuln_timer = 90;
    draw_maze();
    set_msg(4);
}

static void check_contact(void)
{
    int i;
    if (game_state != 2)
        return;
    for (i = 0; i < 4; i++) {
        if (hunter_x[i] == rabbit_x
            && hunter_y[i] == rabbit_y) {
            if (frightened > 0)
                eat_hunter(i);
            else if (invuln_timer <= 0) {
                rabbit_caught();
                return;
            }
        }
    }
}

static void rabbit_step(int dx, int dy)
{
    int nx = rabbit_x + dx;
    int ny = rabbit_y + dy;
    int ox = rabbit_x, oy = rabbit_y;
    char c;
    face_x = dx;
    face_y = dy;
    if (ny < 0 || ny >= 11)
        return;
    if (nx < 0 || nx >= 16) {
        /* buraco lateral: sai do outro lado */
        if (rabbit_y != 3 && rabbit_y != 5
            && rabbit_y != 7)
            return;
        nx = nx < 0 ? 15 : 0;
        tunnels_used++;
        set_msg(6);
    }
    c = map_cells[ny][nx];
    if (c == '#')
        return;
    rabbit_x = nx;
    rabbit_y = ny;
    draw_cell(ox, oy);
    if (c == '.' || c == '*') {
        map_cells[ny][nx] = ' ';
        carrots_left--;
        carrots_eaten++;
        if (c == '*') {
            magic_eaten++;
            score += 5;
            frightened = 300;
            set_msg(1);
            sfx_flag();
        } else {
            score += 1;
            if ((carrots_eaten & 15) == 0)
                sfx_ok();
        }
        sync_score();
        draw_header();
    }
    draw_cell(rabbit_x, rabbit_y);
    check_contact();
    if (game_state == 2 && carrots_left <= 0)
        maze_cleared();
}

static int hunter_can(int x, int y)
{
    if (x < 0 || y < 0 || x >= 16 || y >= 11)
        return 0;
    if (map_cells[y][x] == '#')
        return 0;
    return 1;
}

static void hunter_step_one(int i)
{
    int tx, ty, dx, dy, ox, oy;
    int adx, ady;
    if (hunter_stun[i] > 0) {
        hunter_stun[i] -= 16;
        return;
    }
    tx = rabbit_x;
    ty = rabbit_y;
    if (frightened > 0) {
        /* foge: alvo espelhado */
        tx = 15 - rabbit_x;
        ty = 10 - rabbit_y;
    }
    dx = 0;
    dy = 0;
    if (tx > hunter_x[i]) dx = 1;
    else if (tx < hunter_x[i]) dx = -1;
    if (ty > hunter_y[i]) dy = 1;
    else if (ty < hunter_y[i]) dy = -1;
    ox = hunter_x[i];
    oy = hunter_y[i];
    adx = tx - ox;
    if (adx < 0) adx = -adx;
    ady = ty - oy;
    if (ady < 0) ady = -ady;
    /* um cacador em quatro desvia ao acaso (variedade) */
    if ((rng() & 3) == 0 && i == (frame_no & 3)) {
        int d = (int)(rng() & 3);
        int rx = 0, ry = 0;
        if (d == 0) rx = 1;
        else if (d == 1) rx = -1;
        else if (d == 2) ry = 1;
        else ry = -1;
        if (hunter_can(ox + rx, oy + ry)) {
            hunter_x[i] = ox + rx;
            hunter_y[i] = oy + ry;
            draw_cell(ox, oy);
            draw_cell(hunter_x[i], hunter_y[i]);
            check_contact();
            return;
        }
    }
    if (adx >= ady) {
        if (dx != 0 && hunter_can(ox + dx, oy))
            hunter_x[i] = ox + dx;
        else if (dy != 0 && hunter_can(ox, oy + dy))
            hunter_y[i] = oy + dy;
        else if (hunter_can(ox, oy + 1))
            hunter_y[i] = oy + 1;
        else if (hunter_can(ox, oy - 1))
            hunter_y[i] = oy - 1;
    } else {
        if (dy != 0 && hunter_can(ox, oy + dy))
            hunter_y[i] = oy + dy;
        else if (dx != 0 && hunter_can(ox + dx, oy))
            hunter_x[i] = ox + dx;
        else if (hunter_can(ox + 1, oy))
            hunter_x[i] = ox + 1;
        else if (hunter_can(ox - 1, oy))
            hunter_x[i] = ox - 1;
    }
    draw_cell(ox, oy);
    draw_cell(hunter_x[i], hunter_y[i]);
    check_contact();
}

static void play_frame(int input)
{
    int dirs = input & (MOVE_UP | MOVE_DOWN
                        | MOVE_LEFT | MOVE_RIGHT);
    int fire_edge = 0;
    int i, interval;
    if (!control_joystick_mode) {
        if (held_o) dirs |= MOVE_UP;
        if (held_k || held_s) dirs |= MOVE_DOWN;
        if (held_a) dirs |= MOVE_LEFT;
        if (held_l || held_p) dirs |= MOVE_RIGHT;
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == '[')
            fire_edge = 1;
    }
    if ((input & MOVE_FIRE) && !(prev_input & MOVE_FIRE))
        fire_edge = 1;

    if (fire_edge) {
        paused = paused ? 0 : 1;
        if (paused) {
            pauses++;
            set_msg(7);
        } else
            set_msg(0);
        header_cache = -30000;
        draw_header();
        sfx_flag();
    }
    prev_input = dirs | (input & MOVE_FIRE);
    if (paused)
        return;

    if (frightened > 0) {
        frightened--;
        if (frightened == 0) {
            set_msg(0);
            for (i = 0; i < 4; i++)
                draw_cell(hunter_x[i], hunter_y[i]);
            header_cache = -30000;
            draw_header();
        }
    }
    if (invuln_timer > 0)
        invuln_timer--;

    step_timer++;
    interval = 7 - skill_mode;      /* 6/5/4 quadros */
    if (step_timer >= interval) {
        step_timer = 0;
        if (dirs & MOVE_UP) rabbit_step(0, -1);
        else if (dirs & MOVE_DOWN) rabbit_step(0, 1);
        else if (dirs & MOVE_LEFT) rabbit_step(-1, 0);
        else if (dirs & MOVE_RIGHT) rabbit_step(1, 0);
        if (game_state != 2)
            return;
    }

    hunter_timer++;
    interval = 22 - skill_mode * 3 - (round_no - 1);
    if (frightened > 0)
        interval += 8;
    if (interval < 8)
        interval = 8;
    if (hunter_timer >= interval) {
        hunter_timer = 0;
        for (i = 0; i < 4; i++) {
            hunter_step_one(i);
            if (game_state != 2)
                break;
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
    lives = 10;
    mazes_done = 0;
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
