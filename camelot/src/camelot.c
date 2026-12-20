/*
 * CAMELOT ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 47 pedia Knight Lore,
 * mas nenhuma edicao ZX81 dele se confirmou em
 * descricoes publicas: as plataformas confirmadas
 * sao ZX Spectrum (1984, Ultimate Play the Game),
 * BBC Micro, Amstrad CPC, MSX e Family Computer
 * Disk System (Wikipedia/Spectrum Computing). No
 * lugar entra CAMELOT, classico ZX81 confirmado
 * (CCS - Cases Computer Simulations, 1983; lista
 * de jogos do ZX81) e ainda nao convertido
 * (conferido nos slugs do repositorio e sem repetir
 * os demais da sequencia 47 - Sabre Wulf, Jet Set
 * Willy e Underwurlde): a descricao publica diz
 * que Artur, banido de Camelot com 10 guerreiros,
 * 50 sacos de ouro e 10 de comida, deve encontrar
 * os sete itens da lista do programa e reentrar em
 * Camelot para ser coroado rei, com tres niveis de
 * habilidade, mapa e telas graficas.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessa descricao publica; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - mapa, desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 47 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so as casas que
 * mudam), quem comeca escolhe teclado/joystick (Q e o
 * baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas.
 *
 * Regras: atravesse o mapa (florestas, montanhas e
 * lagos que bloqueiam, aldeias), ache os 7 itens e
 * volte ao castelo de Camelot. Comeca com 10
 * guerreiros, 50 de ouro e 10 de comida; andar
 * consome comida, batalhas contra cavaleiros e
 * dragoes custam guerreiros e rendem ouro, aldeias
 * vendem comida e recrutam guerreiros. Nivel de
 * habilidade no titulo (A, 1 a 3). Adaptacoes
 * declaradas no README (rodadas, pontos, vidas).
 */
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
#define C_LASER  1
#define C_PLANET  0
#define C_STAR    1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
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
/* CG6: pergaminho amarelo, tinta azul, floresta verde */
#define C_BG      1
#define C_MIRA    3
#define C_ENEMY   3
#define C_LASER   3
#define C_PLANET  0
#define C_STAR    3
#define C_TXT     2
#define C_ACC     3
#define C_DANGER  3
#define C_BORDER  2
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
    ld      (hl), 0x55  /* fundo amarelo CG6 */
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

static const unsigned char font[39][5] = {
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
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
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
static unsigned char ev_prev;
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A na matriz */
    static const unsigned char latch[7] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD};
    static const unsigned char mask[7] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01};
    static const char chars[7] =
        {'H', 'M', '9', 'T', '\\', '[', 'A'};
    unsigned char cur = 0;
    int i;
    for (i = 0; i < 7; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned char)(1 << i);
    ev_char = 0;
    for (i = 0; i < 7; i++)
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
        /* O P M A espaco 5 8 7 6 */
        static const unsigned char latch[9] =
            {0x7F, 0xFE, 0xDF, 0xFD, 0xEF,
             0xDF, 0xFE, 0xFE, 0xDF};
        static const unsigned char mask[9] =
            {0x02, 0x04, 0x02, 0x01, 0x08,
             0x10, 0x20, 0x10, 0x20};
        static const unsigned char move[9] =
            {MOVE_LEFT, MOVE_RIGHT, MOVE_FIRE,
             MOVE_DOWN, MOVE_FIRE, MOVE_LEFT,
             MOVE_RIGHT, MOVE_UP, MOVE_DOWN};
        int i;
        for (i = 0; i < 9; i++)
            if (scan_line(latch[i]) & mask[i]) {
                input |= move[i];
                if (move[i] == MOVE_FIRE)
                    input_fire_key = 1;
            }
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
 * Camelot: Artur banido com 10 guerreiros, 50 de
 * ouro e 10 de comida busca os 7 itens no mapa e
 * volta ao castelo para ser coroado. Grade propria
 * 20x16 casas de 6x6 (2x2 no SG6). Mapa desenhado
 * para esta conversao: . planicie, F floresta,
 * M montanha e L lago (bloqueiam), V aldeia,
 * R item, C castelo de Camelot, S partida. */

#define AW 20
#define AH 16
#define MAXENEMY 8
#define NRELIC 7

static const char *const map_rows[AH] = {
    "..FF....MM....FF.C..",
    ".FFFF..MMMM..FF.R...",
    "R.FF....MM...V..FF..",
    "....LL......FF......",
    ".V..LLLL..MM....R...",
    ".....LL...MM..FF....",
    "..FF..R...MM........",
    "....FF..V.....LL....",
    ".R....FF......LLL...",
    "....MM....FF...L....",
    "..MMMM..FF......V...",
    "....MM......FF..R...",
    ".FF.....LL......FF..",
    "...V....LLLL........",
    ".....FF....MM...V...",
    ".S......FF..MM...R.."
};

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int player_x, player_y, facing;
int lives, deaths, rounds_done;
int warriors, gold, food, items, items_total;
int relics_got, battles, buys, steps, sword_swings;
int skill_mode, end_reason;  /* 1 batalha 2 fome */
int enemy_count, enemy_x[MAXENEMY], enemy_y[MAXENEMY];
int enemy_type[MAXENEMY], enemy_alive[MAXENEMY];
int enemy_timer[MAXENEMY];
int relic_x[NRELIC], relic_y[NRELIC], relic_alive[NRELIC];
int freeze_timer, freeze_kind; /* 1 pronto 2 coroa 3 morte */
static int ptimer, etimer, step_food;
static int msg_timer, prev_input, tone_timer;
static unsigned int next_extra;
static unsigned int rng_state;
static int foodbar_cache, footer_code;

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

static int iabs(int v) { return v < 0 ? -v : v; }

static char terrain(int cx, int cy)
{
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return 'M';
    return map_rows[cy][cx];
}

static int is_blocked(int cx, int cy)
{
    char t = terrain(cx, cy);
    if (t == 'M' || t == 'L')
        return 1;
    return 0;
}

static int enemy_at(int cx, int cy)
{
    int i;
    for (i = 0; i < enemy_count; i++)
        if (enemy_alive[i] && enemy_x[i] == cx
            && enemy_y[i] == cy)
            return i;
    return -1;
}

static int relic_at(int cx, int cy)
{
    int i;
    for (i = 0; i < NRELIC; i++)
        if (relic_alive[i] && relic_x[i] == cx
            && relic_y[i] == cy)
            return i;
    return -1;
}

/* desenhos proprios 6x6 em tabela (1..4 = cores) */
static const char spr_arthur[] =
 ".111.." ".1221." "..11.." ".333.." ".3.3.." "33.33.";
static const unsigned char col_arthur[4] =
    {C_MIRA, C_BG, C_ENEMY, C_ENEMY};
static const char spr_knight[] =
 "..11.." ".1221." ".1111." "133331" "..11.." ".1..1.";
static const unsigned char col_knight[4] =
    {C_TXT, C_DANGER, C_BORDER, C_BORDER};
static const char spr_dragon[] =
 ".1..1." "111111" "121121" ".1111." "1.11.1" "..11..";
static const unsigned char col_dragon[4] =
    {C_PLANET, C_DANGER, C_DANGER, C_DANGER};
static const char spr_relic[] =
 "..11.." ".1221." "123321" ".1221." "..11.." ".1111.";
static const unsigned char col_relic[4] =
    {C_MIRA, C_TXT, C_ENEMY, C_ENEMY};
static const char spr_castle[] =
 "1.11.1" "111111" "112211" "112211" "111111" "111111";
static const unsigned char col_castle[4] =
    {C_TXT, C_BORDER, C_BORDER, C_BORDER};
static const char spr_village[] =
 "..11.." ".1111." "111111" ".1221." ".1221." ".1111.";
static const unsigned char col_village[4] =
    {C_ENEMY, C_MIRA, C_MIRA, C_MIRA};
static const char spr_forest[] =
 "..11.." ".1111." "111111" "..11.." "..11.." ".1111.";
static const unsigned char col_forest[4] =
    {C_PLANET, C_PLANET, C_PLANET, C_PLANET};
static const char spr_mountain[] =
 "..11.." ".1221." ".1221." "122221" "122221" "111111";
static const unsigned char col_mountain[4] =
    {C_TXT, C_BORDER, C_BORDER, C_BORDER};
static const char spr_lake[] =
 "......" "11..11" "..11.." "11..11" "..11.." "......";
static const unsigned char col_lake[4] =
    {C_BORDER, C_BORDER, C_BORDER, C_BORDER};
static const char spr_dead[] =
 "1....1" ".1..1." "..11.." "..11.." ".1..1." "1....1";
static const unsigned char col_dead[4] =
    {C_DANGER, C_DANGER, C_DANGER, C_DANGER};

static void draw_pat(int cx, int cy, const char *pat,
                     const unsigned char *cols)
{
    int r, c;
    char ch;
#ifdef SG6
    int x = 12 + cx * 2, y = 4 + cy * 2;
    for (r = 0; r < 2; r++)
        for (c = 0; c < 2; c++) {
            ch = pat[(r * 3 + 1) * 6 + c * 3 + 1];
            if (ch != '.')
                sg_plot_el(x + c, y + r, cols[ch - '1']);
        }
#else
    int x = 4 + cx * 6, y = 26 + cy * 6;
    for (r = 0; r < 6; r++)
        for (c = 0; c < 6; c++) {
            ch = pat[r * 6 + c];
            if (ch != '.') {
                unsigned char cc = cols[ch - '1'];
#ifdef MONO
                cc = cc ? 3 : 0;
#endif
                plot_raw(x + c, y + r, cc);
            }
        }
#endif
}

/* desenho de uma casa (incremental: so ela muda) */
static void draw_cell(int cx, int cy)
{
    int en;
    char t;
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return;
#ifdef SG6
    rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_BG);
#else
    rect(4 + cx * 6, 26 + cy * 6, 6, 6, C_BG);
#endif
    t = terrain(cx, cy);
    if (t == 'F')
        draw_pat(cx, cy, spr_forest, col_forest);
    else if (t == 'M')
        draw_pat(cx, cy, spr_mountain, col_mountain);
    else if (t == 'L')
        draw_pat(cx, cy, spr_lake, col_lake);
    else if (t == 'V')
        draw_pat(cx, cy, spr_village, col_village);
    else if (t == 'C')
        draw_pat(cx, cy, spr_castle, col_castle);
    if (relic_at(cx, cy) >= 0)
        draw_pat(cx, cy, spr_relic, col_relic);
    en = enemy_at(cx, cy);
    if (en >= 0) {
        if (enemy_type[en])
            draw_pat(cx, cy, spr_dragon, col_dragon);
        else
            draw_pat(cx, cy, spr_knight, col_knight);
    }
    if (player_x == cx && player_y == cy) {
        if (freeze_kind == 3)
            draw_pat(cx, cy, spr_dead, col_dead);
        else
            draw_pat(cx, cy, spr_arthur, col_arthur);
#ifdef SG6
        rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_MIRA);
        sg_plot_el(12 + cx * 2, 4 + cy * 2, C_BG);
#endif
    }
}

static void draw_all_cells(void)
{
    int x, y;
    for (y = 0; y < AH; y++)
        for (x = 0; x < AW; x++)
            draw_cell(x, y);
}

static void draw_header(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "GUER ", warriors);
    pair(buf, " OURO ", gold);
    pair(buf, " ITEM ", items);
    small_text_at(14, buf, C_ACC);
#endif
}

static void draw_foodbar(void)
{
    int w = food * 4;
    if (w > 80) w = 80;
    if (w < 0) w = 0;
    if (w == foodbar_cache)
        return;
    foodbar_cache = w;
#ifdef SG6
    rect_el(12, 38, 40, 2, C_BG);
    if (w > 0)
        rect_el(12, 38, w / 2, 2,
                food <= 2 ? C_DANGER : C_PLANET);
#else
    rect(0, 126, 128, 12, C_BG);
    draw_text_xy(4, 129, "COMIDA", C_TXT, 1);
    rect(32, 128, 68, 6, C_BORDER);
    rect(34, 130, 64, 2, C_BG);
    if (w > 64) w = 64;
    if (w > 0)
        rect(34, 130, w, 2,
             food <= 2 ? C_DANGER : C_PLANET);
    {
        char buf[12];
        buf[0] = 0;
        num_to_str(buf, food);
        draw_text_xy(104, 129, buf, C_TXT, 1);
    }
#endif
}

static void draw_footer(void)
{
    char buf[28];
    int code;
    if (msg_timer > 0)
        code = 100 + msg_id;
    else if (freeze_kind != 0)
        code = freeze_kind * 10 + round_no;
    else if (food <= 2)
        code = 3;
    else if (items >= items_total)
        code = 2;
    else
        code = 1;
    if (code == footer_code)
        return;
    footer_code = code;
    buf[0] = 0;
    if (code == 140)
        scopy(buf, "VIDA EXTRA!");
    else if (code == 141)
        scopy(buf, "ITEM ACHADO!");
    else if (code == 142)
        scopy(buf, "ALDEIA AJUDOU");
    else if (code == 143)
        scopy(buf, "VENCEU BATALHA");
    else if (code == 144)
        scopy(buf, "FALTAM ITENS");
    else if (freeze_kind == 1)
        pair(buf, "BUSCA ROD ", round_no);
    else if (freeze_kind == 2)
        scopy(buf, "REI ARTUR!");
    else if (freeze_kind == 3)
        scopy(buf, end_reason == 2 ? "MORREU DE FOME"
                                   : "SEM GUERREIROS");
    else if (code == 3)
        scopy(buf, "COMIDA ACABANDO");
    else if (code == 2)
        scopy(buf, "VOLTE A CAMELOT");
    else
        pair(buf, "ACHE ITENS ", items_total - items);
#ifdef SG6
    text_at(44, buf, C_TXT);
#else
    text_at(144, buf, C_TXT);
    text_at(166, control_joystick_mode
            ? "JOYSTICK E FOGO" : "OP IA M ESPADA",
            C_ACC);
#endif
}

static void draw_board(void)
{
    clear_screen();
    draw_header();
#ifdef SG6
    rect_el(11, 3, 1, 34, C_BORDER);
    rect_el(52, 3, 1, 34, C_BORDER);
    rect_el(11, 36, 42, 1, C_BORDER);
#else
    rect(2, 24, 124, 2, C_BORDER);
    rect(2, 122, 124, 2, C_BORDER);
    rect(2, 24, 2, 100, C_BORDER);
    rect(124, 24, 2, 100, C_BORDER);
#endif
    draw_all_cells();
    foodbar_cache = -1;
    draw_foodbar();
    footer_code = -1;
    draw_footer();
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    rect_el(24, 2, 16, 10, C_TXT);
    rect_el(24, 2, 3, 4, C_BG);
    rect_el(37, 2, 3, 4, C_BG);
    rect_el(30, 7, 4, 5, C_BG);
    for (i = 0; i < 4; i++)
        rect_el(4 + i * 5, 8, 3, 4, C_PLANET);
    for (i = 0; i < 3; i++)
        rect_el(46 + i * 5, 8, 3, 4, C_PLANET);
#else
    rect(0, 0, 128, 64, C_BG);
    rect(44, 10, 40, 42, C_TXT);
    rect(44, 10, 8, 10, C_BG);
    rect(76, 10, 8, 10, C_BG);
    rect(58, 32, 12, 20, C_BG);
    for (i = 0; i < 4; i++)
        rect(6 + i * 9, 38, 6, 14, C_PLANET);
    for (i = 0; i < 3; i++)
        rect(94 + i * 10, 38, 6, 14, C_PLANET);
    rect(4, 54, 120, 4, C_BORDER);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "CAMELOT", "ACHE OS 7 ITENS",
        "VOLTE CAMELOT", "A HABILIDADE H",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "HABILIDADE ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P I A ANDA",
        "M OU FOGO", "ESPADA AO LADO",
        "ACHE 7 ITENS", "VOLTE CAMELOT",
        "COMIDA CAI", "ALDEIA VENDE",
        "BATALHA CUSTA", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    static const char *const ls[3] = {
        "FIM DE JOGO", "SEM COROA",
        "M TITULO"};
    char buf[24];
    clear_screen();
    panel_lines(ls, 3, 2);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ITENS ", relics_got);
    pair(buf, " COROAS ", rounds_done);
    panel_line(7, buf, C_TXT);
}

/* ---------------- montagem da rodada ---------------------------- */

static void place_enemies(void)
{
    static const int ex[8] = {10, 5, 15, 3, 12, 18, 7, 14};
    static const int ey[8] = {3, 10, 7, 6, 13, 12, 1, 9};
    int i;
    enemy_count = 2 + skill_mode + round_no;
    if (enemy_count > MAXENEMY) enemy_count = MAXENEMY;
    for (i = 0; i < enemy_count; i++) {
        enemy_x[i] = ex[i];
        enemy_y[i] = ey[i];
        enemy_type[i] = i & 1;    /* 0 cavaleiro 1 dragao */
        enemy_alive[i] = 1;
        enemy_timer[i] = 0;
    }
}

static void setup_round(void)
{
    int x, y, n;
    rng_state = (unsigned int)(31337 + round_no * 7717
                               + games * 131
                               + skill_mode * 17);
    n = 0;
    for (y = 0; y < AH; y++)
        for (x = 0; x < AW; x++)
            if (map_rows[y][x] == 'R' && n < NRELIC) {
                relic_x[n] = x;
                relic_y[n] = y;
                relic_alive[n] = 1;
                n++;
            }
    items_total = NRELIC;
    items = 0;
    warriors = 10;
    gold = 50;
    food = 12 - skill_mode * 2;   /* 10, 8 ou 6 */
    if (food < 6) food = 6;
    player_x = 1;
    player_y = 15;
    facing = 1;
    place_enemies();
    ptimer = 0;
    etimer = 0;
    step_food = 0;
    freeze_timer = 40;
    freeze_kind = 1;
    msg_timer = 0;
    footer_code = -1;
    foodbar_cache = -1;
}

/* depois de morrer: volta a partida com metade da
 * comitiva; itens ja achados ficam com Artur */
static void respawn(void)
{
    warriors = 6;
    if (food < 5) food = 5;
    player_x = 1;
    player_y = 15;
    facing = 1;
    place_enemies();
    ptimer = 0;
    etimer = 0;
    step_food = 0;
    freeze_timer = 30;
    freeze_kind = 1;
    footer_code = -1;
    foodbar_cache = -1;
}

static void add_score(unsigned int v)
{
    score += v;
    if (score > 60000U) score = 60000U;
    if (score >= next_extra) {
        lives++;
        next_extra += 5000U;
        msg_id = 40;
        msg_timer = 60;
        footer_code = -1;
        draw_footer();
    }
    sync_score();
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    round_no = 1;
    relics_got = 0;
    battles = 0;
    buys = 0;
    steps = 0;
    sword_swings = 0;
    deaths = 0;
    rounds_done = 0;
    end_reason = 0;
    next_extra = 5000U;
    games++;
    sync_score();
    setup_round();
    game_state = 2;
    draw_board();
}

static void game_over(void)
{
    game_state = 5;
    freeze_timer = 0;
    freeze_kind = 0;
    draw_game_over();
}

static void player_dies(int reason)
{
    deaths++;
    lives--;
    end_reason = reason;
    freeze_timer = 45;
    freeze_kind = 3;
    draw_header();
    footer_code = -1;
    draw_footer();
    draw_cell(player_x, player_y);
    sfx_boom();
}

static void round_clear(void)
{
    rounds_done++;
    add_score((unsigned int)(500 + warriors * 25
                             + gold));
    freeze_timer = 60;
    freeze_kind = 2;
    draw_header();
    footer_code = -1;
    draw_footer();
    sfx_fanfare();
}

static void show_msg(int id)
{
    msg_id = id;
    msg_timer = 60;
    footer_code = -1;
    draw_footer();
}

/* batalha: custa guerreiros conforme o inimigo,
 * rende ouro e pontos; sem guerreiros, morte */
static void battle(int i)
{
    int cx = enemy_x[i], cy = enemy_y[i];
    int cost = enemy_type[i] ? 2 : 1;
    if ((rng() & 3) == 0)
        cost++;
    enemy_alive[i] = 0;
    enemy_timer[i] = 300;
    battles++;
    warriors -= cost;
    gold += enemy_type[i] ? 20 : 10;
    add_score(enemy_type[i] ? 150 : 100);
    draw_cell(cx, cy);
    draw_header();
    if (warriors <= 0) {
        warriors = 0;
        player_dies(1);
        return;
    }
    show_msg(43);
    ay_tone(0, 90, 10);
    tone_timer = 3;
}

/* chegar numa casa especial: item, aldeia, castelo */
static void check_special(void)
{
    int r = relic_at(player_x, player_y);
    char t = terrain(player_x, player_y);
    if (r >= 0) {
        relic_alive[r] = 0;
        items++;
        relics_got++;
        add_score(250);
        draw_cell(player_x, player_y);
        draw_header();
        show_msg(41);
        sfx_flag();
        return;
    }
    if (t == 'V') {
        if (food <= 4 && gold >= 10) {
            gold -= 10;
            food += 5;
            buys++;
            draw_header();
            foodbar_cache = -1;
            draw_foodbar();
            show_msg(42);
            sfx_ok();
        } else if (warriors < 10 && gold >= 20) {
            gold -= 20;
            warriors += 2;
            if (warriors > 12) warriors = 12;
            buys++;
            draw_header();
            show_msg(42);
            sfx_ok();
        }
        return;
    }
    if (t == 'C') {
        if (items >= items_total)
            round_clear();
        else
            show_msg(44);
    }
}

static void move_player(int input)
{
    int dx = 0, dy = 0, nx, ny, en;
    if ((input & MOVE_FIRE) && !(prev_input & MOVE_FIRE)) {
        sword_swings++;
        en = enemy_at(player_x + facing, player_y);
        ay_tone(0, 220, 8);
        tone_timer = 2;
        if (en >= 0) {
            battle(en);
            if (freeze_kind != 0)
                return;
        }
    }
    ptimer++;
    if (ptimer < 4)
        return;
    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    else if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    if (dx == 0 && dy == 0)
        return;
    ptimer = 0;
    if (dx != 0)
        facing = dx;
    nx = player_x + dx;
    ny = player_y + dy;
    if (is_blocked(nx, ny))
        return;
    {
        int ox = player_x, oy = player_y;
        player_x = nx;
        player_y = ny;
        draw_cell(ox, oy);
        draw_cell(nx, ny);
    }
    steps++;
    step_food++;
    if (step_food >= 20) {
        step_food = 0;
        if (food > 0)
            food--;
        foodbar_cache = -1;
        draw_foodbar();
        if (food == 2) {
            footer_code = -1;
            draw_footer();
            sfx_bad();
        }
        if (food <= 0) {
            player_dies(2);
            return;
        }
    }
    en = enemy_at(nx, ny);
    if (en >= 0) {
        battle(en);
        if (freeze_kind != 0)
            return;
        draw_cell(nx, ny);
    }
    check_special();
}

static void move_enemies(void)
{
    static const int dxs[4] = {1, -1, 0, 0};
    static const int dys[4] = {0, 0, 1, -1};
    int i, interval, d, nx, ny, ox, oy;
    interval = 16 - skill_mode * 2 - round_no;
    if (interval < 6) interval = 6;
    etimer++;
    if (etimer < interval)
        return;
    etimer = 0;
    for (i = 0; i < enemy_count; i++) {
        if (!enemy_alive[i]) {
            if (enemy_timer[i] > 0) {
                enemy_timer[i] -= interval;
                continue;
            }
            /* novo inimigo surge longe de Artur */
            enemy_x[i] = (int)(rng() % AW);
            enemy_y[i] = (int)(rng() % 8);
            if (is_blocked(enemy_x[i], enemy_y[i])
                || iabs(enemy_x[i] - player_x)
                   + iabs(enemy_y[i] - player_y) < 6) {
                enemy_timer[i] = 60;
                continue;
            }
            enemy_alive[i] = 1;
            draw_cell(enemy_x[i], enemy_y[i]);
            continue;
        }
        /* metade das vezes persegue, metade vagueia */
        d = (int)(rng() & 3);
        if ((rng() & 1) == 0) {
            if (player_x > enemy_x[i]) d = 0;
            else if (player_x < enemy_x[i]) d = 1;
            else if (player_y > enemy_y[i]) d = 2;
            else if (player_y < enemy_y[i]) d = 3;
        }
        nx = enemy_x[i] + dxs[d];
        ny = enemy_y[i] + dys[d];
        if (is_blocked(nx, ny))
            continue;
        if (terrain(nx, ny) == 'C'
            || terrain(nx, ny) == 'V')
            continue;
        if (enemy_at(nx, ny) >= 0)
            continue;
        ox = enemy_x[i];
        oy = enemy_y[i];
        enemy_x[i] = nx;
        enemy_y[i] = ny;
        draw_cell(ox, oy);
        draw_cell(nx, ny);
        if (nx == player_x && ny == player_y
            && freeze_kind == 0) {
            battle(i);
            if (freeze_kind != 0)
                return;
            draw_cell(nx, ny);
        }
    }
}

static void play_frame(int input)
{
    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (freeze_kind == 3) {
                if (lives <= 0) {
                    game_over();
                    return;
                }
                respawn();
                draw_board();
            } else if (freeze_kind == 2) {
                round_no++;
                setup_round();
                draw_board();
            } else {
                freeze_kind = 0;
                footer_code = -1;
                draw_footer();
            }
        }
        prev_input = input;
        return;
    }
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) {
            footer_code = -1;
            draw_footer();
        }
    }
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0)
            ay_tone(0, 0, 0);
    }
    move_player(input);
    if (freeze_kind == 0)
        move_enemies();
    prev_input = input;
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
    lives = 3;
    skill_mode = 1;
    rng_state = 24680;
    setup_round();
    freeze_timer = 0;
    freeze_kind = 0;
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
                freeze_timer = 0;
                freeze_kind = 0;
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
        frame_wait();
    }
    return 0;
}
