/*
 * TYRANT OF ATHENS ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era Match Day, mas as
 * descricoes publicas NAO confirmam edicao ZX81 dele
 * (Ocean, 1984, Jon Ritman: ZX Spectrum, Amstrad CPC e
 * PCW, BBC Micro, Commodore 64 e MSX - sem ZX81).
 * Substituto escolhido: Tyrant of Athens, classico de
 * estrategia da M.C. Lothlorien confirmado em descricoes
 * publicas para o ZX81 16K (e Spectrum), slug
 * tyrant-of-athens livre no repositorio e na sequencia
 * 52 (sem repetir Emlyn Hughes International Soccer,
 * Sensible Soccer e Kick Off, nem os substitutos de
 * futebol ja reservados na sequencia).
 * Regras nas descricoes publicas: governar Atenas no
 * seculo V a.C. contra cidades gregas hostis e o
 * Imperio Persa; a cada ano decidir tropas a treinar,
 * navios de guerra e mercantes a construir, aliados a
 * receber cidadania e comida a importar/exportar, com
 * o dinheiro saindo do tesouro na hora e os reforcos
 * chegando no ano seguinte; tropas no maximo cerca de
 * 1/3 da populacao; cada habitante consome 1 de comida
 * e produz 0,5 a 1,5 conforme a colheita (tropas nao
 * produzem); preco da comida varia; minas de prata
 * rendem 4000 talentos/ano; ataques por terra e mar,
 * podendo pagar o invasor; vitoria traz aliados e
 * tributo; 3 desastres derrubam o governante; vencer
 * e reinar 10 anos ou mais com 2,5 vezes mais vitorias
 * que derrotas (ou ficar virtualmente invulneravel).
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes; nenhuma ROM baixada, nenhum
 * codigo, desenho ou som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 52 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * proprio), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (linhas do menu,
 * cursor e painel), quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1). CG6 128x192
 * CSS=0 $80=$98, fiel RG6/HGR -DMONO $80=$9E, SG6
 * -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; placar em letras de bloco; EMU1000
 * nao renderiza SG6). BSS < $4000. Sem soma de
 * comparacoes booleanas em C/sccz80.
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
#define C_GHOST   1
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#else
/* CG6: mar azul, terra verde, templo amarelo */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_EYE     2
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
 * Tyrant of Athens (ZX81 16K, M.C. Lothlorien): governar
 * Atenas ano a ano. Planejamento: tropas, navios de
 * guerra, mercantes, cidadania para aliados e comida
 * importar/exportar; custo sai do tesouro na confirmacao
 * e reforcos chegam no fim do ano. Depois, ataques por
 * terra e mar: lutar ou pagar o invasor. Vitoria traz
 * aliados e tributo. Colheita, consumo, minas de prata
 * (4000/ano) e comercio fecham o ano. Fome (estoque
 * abaixo de 1/4 da populacao), tesouro saqueado abaixo
 * de zero e derrotas geram desastres; 3 desastres
 * derrubam o governante. Reinar 10 anos ou mais com
 * 2,5x mais vitorias que derrotas vence. Adaptacoes
 * numericas proprias declaradas no README. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int year_no, treasury, population, troops, warships;
int merchants, allies, food_stock, food_price;
int victories, defeats, disasters, battles_done;
int tributes, phase, cursor, enemy_strength, enemy_sea;
int end_reason, rounds_done, freeze_timer, freeze_kind;
int attacks_left, pay_cost, harvest_amt, commerce_amt;
int last_casualties, last_tribute, last_won, last_paid;
static int order_amt[6];
static int attack_total, attack_idx, enemy_first_sea;
static int prev_input, repeat_timer, msg_timer;
static unsigned int rng_state;
static int header_cache;

#define PH_PLAN   0
#define PH_BATTLE 1
#define PH_RESULT 2
#define PH_REPORT 3

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    int s;
    if (game_state == 2 || game_state == 5) {
        s = victories * 400 + (year_no - 1) * 250
            + treasury / 5 + population / 5
            - disasters * 500;
        if (s < 0) s = 0;
        score = (unsigned int)s;
        if (score > hi_score) hi_score = score;
    }
    round_no = year_no;
    lives = 3 - disasters;
    level_no = skill_mode;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    if (v < 0) {
        scat(buf, label);
        scat(buf, "-");
        num_to_str(num, -v);
        scat(buf, num);
        return;
    }
    scat(buf, label);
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

static void plot_log(int x, int y, unsigned char c)
{
    if (x < 0 || y < 0 || x >= 128 || y >= 192)
        return;
#ifdef SG6
    sg_plot_el(x / 2, y / 4, c);
#else
#ifdef MONO
    plot_raw(x, y, c ? 3 : 0);
#else
    plot_raw(x, y, c);
#endif
#endif
}

/* ---------------- desenho -------------------------------------- */

static void draw_header(void)
{
    char buf[36];
    int code = (int)score + year_no * 7 + disasters * 131;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "PTS ", (int)score);
    pair(buf, " ANO ", year_no);
    text_at(1, buf, C_TXT);
#else
    pair(buf, "PTS ", (int)score);
    pair(buf, " ANO ", year_no);
    pair(buf, " DESASTRES ", disasters);
    small_text_at(2, buf, C_TXT);
#endif
}

static int order_cost(void)
{
    int c = order_amt[0] * 3 + order_amt[1] * 120
        + order_amt[2] * 80;
    if (order_amt[4] > 0)
        c += (order_amt[4] / 100) * food_price;
    else if (order_amt[4] < 0)
        c -= ((-order_amt[4]) / 100) * food_price;
    return c;
}

static void draw_info(void)
{
    char buf[36];
#ifdef SG6
    buf[0] = 0;
    pair(buf, "TESOURO ", treasury);
    text_at(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "POPULACAO ", population);
    text_at(8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TRO ", troops);
    pair(buf, " NAV ", warships);
    text_at(12, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "MER ", merchants);
    pair(buf, " ALI ", allies);
    text_at(16, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "COMIDA ", food_stock);
    pair(buf, " P ", food_price);
    text_at(20, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "TESOURO ", treasury);
    pair(buf, " POPULACAO ", population);
    small_text_at(12, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TROPAS ", troops);
    pair(buf, " NAVIOS ", warships);
    pair(buf, " MERC ", merchants);
    small_text_at(21, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ALIADOS ", allies);
    pair(buf, " COMIDA ", food_stock);
    pair(buf, " P ", food_price);
    small_text_at(30, buf, C_TXT);
#endif
}

static void draw_temple(int base_y)
{
    int i;
    /* colina, templo de colunas, navio no mar */
    rect_log(34, base_y - 6, 60, 6, C_GHOST);
    rect_log(44, base_y - 12, 40, 6, C_GHOST);
    rect_log(48, base_y - 30, 32, 4, C_TXT);
    for (i = 0; i < 5; i++)
        rect_log(50 + i * 7, base_y - 26, 3, 14, C_TXT);
    rect_log(48, base_y - 12, 32, 3, C_ACC);
    rect_log(58, base_y - 36, 12, 6, C_ACC);
    rect_log(6, base_y - 4, 22, 4, C_ACC);
    rect_log(14, base_y - 14, 2, 10, C_TXT);
    rect_log(10, base_y - 13, 9, 6, C_TXT);
    rect_log(100, base_y - 4, 22, 4, C_ACC);
    rect_log(108, base_y - 14, 2, 10, C_TXT);
    rect_log(104, base_y - 13, 9, 6, C_TXT);
    for (i = 0; i < 8; i++)
        plot_log(4 + i * 16, base_y + 2, C_TXT);
}

static void draw_scene(void)
{
#ifdef SG6
    rect_el(0, 0, 64, 16, C_BG);
    rect_el(28, 0, 8, 2, C_TXT);          /* sol */
    rect_el(18, 10, 28, 3, C_GHOST);      /* colina */
    rect_el(24, 4, 16, 2, C_TXT);         /* templo */
    rect_el(25, 6, 2, 4, C_TXT);
    rect_el(31, 6, 2, 4, C_TXT);
    rect_el(37, 6, 2, 4, C_TXT);
    rect_el(4, 11, 10, 2, C_ACC);         /* navio */
    rect_el(50, 11, 10, 2, C_ACC);
#else
    rect(0, 0, 128, 64, C_BG);
    rect(56, 2, 16, 10, C_TXT);           /* sol */
    draw_temple(62);
#endif
}

static const char *menu_label(int i)
{
    if (i == 0) return "TROPAS";
    if (i == 1) return "NAVIO GUERRA";
    if (i == 2) return "MERCANTES";
    if (i == 3) return "CIDADANIA";
    if (i == 4) return "COMIDA";
    return "FIM DO ANO";
}

static void draw_menu_row(int i)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, cursor == i ? ">" : " ");
    scat(buf, menu_label(i));
    if (i < 5) {
        scat(buf, " ");
        if (order_amt[i] >= 0)
            scat(buf, "+");
        pair(buf, "", order_amt[i]);
    } else {
        scat(buf, " ");
        pair(buf, "", order_cost());
    }
#ifdef SG6
    panel_line(6 + i, buf, cursor == i ? C_ACC : C_TXT);
#else
    text_at(84 + i * 16, buf, cursor == i ? C_ACC : C_TXT);
#endif
}

static void draw_footer_plan(void)
{
    char buf[36];
    buf[0] = 0;
#ifdef SG6
    /* custo vai na linha FIM DO ANO */
#else
    pair(buf, "CUSTO ", order_cost());
    pair(buf, " TESOURO ", treasury);
    small_text_at(182, buf, C_ACC);
#endif
}

static void draw_board(void)
{
    int i;
    clear_screen();
    header_cache = -30000;
    draw_header();
    draw_info();
#ifndef SG6
    rect(0, 40, 128, 42, C_BG);
    draw_temple(80);
#endif
    for (i = 0; i < 6; i++)
        draw_menu_row(i);
    draw_footer_plan();
}

static int my_strength(void)
{
    if (enemy_sea)
        return warships * 50 + merchants * 5;
    return troops + allies / 2;
}

static void draw_battle_options(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, cursor == 0 ? ">LUTAR" : " LUTAR");
    panel_line(8, buf, cursor == 0 ? C_ACC : C_TXT);
    buf[0] = 0;
    scat(buf, cursor == 1 ? ">PAGAR " : " PAGAR ");
    pair(buf, "", pay_cost);
    panel_line(9, buf, cursor == 1 ? C_ACC : C_TXT);
}

static void draw_battle(void)
{
    char buf[28];
    int i, n;
    clear_screen();
    header_cache = -30000;
    draw_header();
#ifdef SG6
    rect_el(0, 4, 64, 12, C_BG);
    if (enemy_sea) {
        rect_el(6, 12, 14, 3, C_ACC);
        rect_el(44, 12, 14, 3, C_TXT);
        rect_el(12, 8, 2, 4, C_TXT);
        rect_el(50, 8, 2, 4, C_ACC);
    } else {
        for (i = 0; i < 4; i++) {
            rect_el(8 + i * 6, 9, 3, 6, C_ACC);
            rect_el(38 + i * 6, 9, 3, 6, C_TXT);
        }
    }
#else
    rect(0, 12, 128, 50, C_BG);
    if (enemy_sea) {
        rect(10, 48, 34, 6, C_ACC);
        rect(24, 32, 3, 16, C_TXT);
        rect(18, 34, 14, 9, C_TXT);
        rect(84, 48, 34, 6, C_TXT);
        rect(98, 32, 3, 16, C_ACC);
        rect(92, 34, 14, 9, C_ACC);
        for (i = 0; i < 8; i++)
            plot_log(4 + i * 16, 58, C_TXT);
    } else {
        n = enemy_strength / 400;
        if (n > 6) n = 6;
        if (n < 2) n = 2;
        for (i = 0; i < n; i++) {
            rect(8 + i * 9, 34, 5, 20, C_ACC);
            rect(9 + i * 9, 28, 4, 5, C_SKIN);
        }
        n = troops / 600;
        if (n > 6) n = 6;
        if (n < 2) n = 2;
        for (i = 0; i < n; i++) {
            rect(76 + i * 9, 34, 5, 20, C_TXT);
            rect(77 + i * 9, 28, 4, 5, C_SKIN);
        }
        rect(0, 54, 128, 4, C_GHOST);
    }
#endif
    panel_line(4, enemy_sea ? "ATAQUE NAVAL"
                            : "ATAQUE TERRESTRE", C_ACC);
    buf[0] = 0;
    pair(buf, "INIMIGO ", enemy_strength);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "SUA FORCA ", my_strength());
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TESOURO ", treasury);
    panel_line(7, buf, C_TXT);
    draw_battle_options();
    panel_line(10, "ESCOLHA CONFIRME", C_ACC);
    buf[0] = 0;
    pair(buf, "VIT ", victories);
    pair(buf, " DER ", defeats);
    panel_line(11, buf, C_TXT);
}

static void draw_result(void)
{
    char buf[28];
    clear_screen();
    header_cache = -30000;
    draw_header();
    draw_scene();
    if (last_paid) {
        panel_line(4, "INVASOR PAGO", C_ACC);
        buf[0] = 0;
        pair(buf, "CUSTOU ", pay_cost);
        panel_line(5, buf, C_TXT);
        panel_line(6, "SEM BATALHA", C_TXT);
    } else if (last_won) {
        panel_line(4, "VITORIA!", C_ACC);
        buf[0] = 0;
        pair(buf, "TRIBUTO ", last_tribute);
        panel_line(5, buf, C_TXT);
        buf[0] = 0;
        pair(buf, "BAIXAS ", last_casualties);
        panel_line(6, buf, C_TXT);
        panel_line(7, "ALIADOS CHEGAM", C_TXT);
    } else {
        panel_line(4, "DERROTA", C_ACC);
        buf[0] = 0;
        pair(buf, "BAIXAS ", last_casualties);
        panel_line(5, buf, C_TXT);
        buf[0] = 0;
        pair(buf, "SAQUE ", last_tribute);
        panel_line(6, buf, C_TXT);
    }
    buf[0] = 0;
    pair(buf, "VIT ", victories);
    pair(buf, " DER ", defeats);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TESOURO ", treasury);
    panel_line(9, buf, C_ACC);
}

static void draw_report(void)
{
    char buf[28];
    clear_screen();
    header_cache = -30000;
    draw_header();
    draw_scene();
    buf[0] = 0;
    pair(buf, "FIM DO ANO ", year_no);
    panel_line(4, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "COLHEITA ", harvest_amt);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "COMIDA ", food_stock);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MINAS+COM ", 4000 + commerce_amt);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TESOURO ", treasury);
    panel_line(8, buf, C_TXT);
    if (msg_id == 1)
        panel_line(9, "FOME! DESASTRE", C_ACC);
    else if (msg_id == 2)
        panel_line(9, "TESOURO VAZIO!", C_ACC);
    else if (msg_id == 3)
        panel_line(9, "REFORCOS CHEGAM", C_TXT);
    else
        panel_line(9, "ANO TRANQUILO", C_TXT);
    buf[0] = 0;
    pair(buf, "DESASTRES ", disasters);
    pair(buf, " DE 3", 0);
    buf[slen(buf) - 1] = 0;         /* tira o zero */
    panel_line(10, buf, C_ACC);
    panel_line(11, "M/FOGO CONTINUA", C_TXT);
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "TYRANT OF ATHENS", "ATENAS SECULO V",
        "GOVERNE 10 ANOS", "A NIVEL H AJUDA",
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
        "AJUDA", "PLANEJE CADA ANO",
        "TROPAS E NAVIOS", "MERC ALIADOS",
        "COMIDA IMP/EXP", "DEPOIS ATAQUES",
        "LUTE OU PAGUE", "VITORIA TRIBUTO",
        "3 DESASTRES CAI", "10 ANOS E VENCER",
        "O K A L E M", "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    draw_scene();
    if (end_reason == 1 || end_reason == 2) {
        panel_line(4, "ATENAS TEMIDA!", C_ACC);
        panel_line(5, end_reason == 1
                   ? "INVULNERAVEL" : "REINADO GLORIOSO",
                   C_TXT);
    } else if (end_reason == 3) {
        panel_line(4, "DEPOSTO!", C_ACC);
        panel_line(5, "3 DESASTRES", C_TXT);
    } else if (end_reason == 4) {
        panel_line(4, "ATENAS CAIU", C_ACC);
        panel_line(5, "FRAQUEZA TOTAL", C_TXT);
    } else {
        panel_line(4, "REINADO FRACO", C_ACC);
        panel_line(5, "DERROTAS DEMAIS", C_TXT);
    }
    buf[0] = 0;
    pair(buf, "ANOS ", year_no);
    pair(buf, " VIT ", victories);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "DER ", defeats);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TRIBUTOS ", tributes);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(9, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- fluxo ---------------------------------------- */

static void reset_orders(void)
{
    int i;
    for (i = 0; i < 6; i++)
        order_amt[i] = 0;
    cursor = 0;
}

static void setup_round(void)
{
    score = 0;
    year_no = 1;
    treasury = 5000;
    population = 10000;
    troops = 1200;
    warships = 25;
    merchants = 10;
    allies = 600;
    food_stock = 10000;
    food_price = 20 + (int)(rng() % 21);
    victories = 0;
    defeats = 0;
    disasters = 0;
    battles_done = 0;
    tributes = 0;
    phase = PH_PLAN;
    enemy_strength = 0;
    enemy_sea = 0;
    end_reason = 0;
    attacks_left = 0;
    pay_cost = 0;
    harvest_amt = 0;
    commerce_amt = 0;
    last_casualties = 0;
    last_tribute = 0;
    last_won = 0;
    last_paid = 0;
    msg_id = 0;
    msg_timer = 0;
    prev_input = 0;
    repeat_timer = 0;
    reset_orders();
    sync_score();
}

static void setup_game(void)
{
    games++;
    setup_round();
    game_state = 2;
    freeze_timer = 0;
    freeze_kind = 0;
    draw_board();
    sfx_flag();
}

static void next_attack(void)
{
    int base;
    if (attacks_left <= 0) {
        /* relatorio do ano */
        long h;
        int factor = 70 + (int)(rng() % 61);
        h = (long)(population - troops) * factor / 100;
        harvest_amt = (int)h;
        food_stock += harvest_amt - population;
        commerce_amt = merchants * 40;
        treasury += 4000 + commerce_amt;
        /* reforcos e cidadania chegam */
        troops += order_amt[0];
        warships += order_amt[1];
        merchants += order_amt[2];
        if (order_amt[3] > allies)
            order_amt[3] = allies;
        allies -= order_amt[3];
        population += order_amt[3];
        msg_id = 3;
        if (food_stock < population / 4) {
            disasters++;
            msg_id = 1;
            population -= population / 6;
            troops -= troops / 6;
            food_stock = population / 4;
            sfx_boom();
        } else
            population += population / 100;
        if (treasury < 0) {
            disasters++;
            if (msg_id != 1)
                msg_id = 2;
            treasury = 0;
        }
        if (disasters >= 3)
            end_reason = 3;
        else if (troops >= 4500 && warships >= 100)
            end_reason = 1;
        else if (population < 1500
                 || (troops < 100 && warships < 3))
            end_reason = 4;
        else if (year_no >= 10 && victories > 0
                 && victories * 2 >= defeats * 5)
            end_reason = 2;
        else if (year_no >= 10 && defeats > 0
                 && defeats * 2 >= victories * 5)
            end_reason = 5;
        else if (year_no >= 14)
            end_reason = victories > defeats ? 2 : 5;
        phase = PH_REPORT;
        sync_score();
        draw_report();
        if (end_reason == 1 || end_reason == 2)
            sfx_fanfare();
        return;
    }
    attacks_left--;
    attack_idx++;
    enemy_sea = (attack_idx + enemy_first_sea) & 1;
    if (enemy_sea)
        base = (10 + year_no * 2 + (int)(rng() % 8)) * 50;
    else
        base = 600 + year_no * 80 + (int)(rng() % 200);
    /* sem multiplicar por 100: int de 16 bits estoura */
    enemy_strength = base + base * (skill_mode - 1) / 4;
    pay_cost = enemy_sea ? enemy_strength / 50 * 20
                         : enemy_strength / 2;
    cursor = 0;
    phase = PH_BATTLE;
    draw_battle();
    sfx_bad();
}

static void confirm_year(void)
{
    int cost = order_cost();
    if (cost > treasury) {
        msg_id = 9;
        sfx_bad();
#ifndef SG6
        small_text_at(182, "SEM TESOURO PARA ISSO",
                      C_ACC);
#endif
        return;
    }
    treasury -= cost;
    food_stock += order_amt[4];
    if (food_stock < 0)
        food_stock = 0;
    attack_total = 2 + ((year_no + skill_mode) & 1);
    attacks_left = attack_total;
    attack_idx = 0;
    enemy_first_sea = (int)(rng() & 1);
    sync_score();
    sfx_ok();
    next_attack();
}

static void resolve_battle(int pay)
{
    int mine = my_strength();
    last_paid = 0;
    last_won = 0;
    last_tribute = 0;
    last_casualties = 0;
    if (pay) {
        if (treasury < pay_cost) {
            sfx_bad();
            return;
        }
        treasury -= pay_cost;
        if (allies > 50)
            allies -= 50;
        last_paid = 1;
        sfx_ok();
    } else {
        int won;
        battles_done++;
        if (mine >= enemy_strength + enemy_strength / 10)
            won = 1;
        else if (mine >= enemy_strength / 10 * 7)
            won = (int)(rng() % 100)
                < 35 + (mine - enemy_strength) / 20;
        else
            won = 0;
        if (won) {
            victories++;
            last_won = 1;
            last_tribute = 300 + enemy_strength / 4;
            treasury += last_tribute;
            tributes += last_tribute;
            allies += 80 + (int)(rng() % 120);
            if (enemy_sea) {
                last_casualties = enemy_strength / 900;
                warships -= last_casualties;
                if (warships < 0) warships = 0;
            } else {
                last_casualties = enemy_strength / 12;
                troops -= last_casualties;
                if (troops < 0) troops = 0;
            }
            sfx_fanfare();
        } else {
            defeats++;
            last_tribute = enemy_sea ? 600 : 800;
            treasury -= last_tribute;
            if (enemy_sea) {
                last_casualties = warships / 6 + 1;
                warships -= last_casualties;
                if (warships < 0) warships = 0;
                merchants -= 2;
                if (merchants < 0) merchants = 0;
            } else {
                last_casualties = troops / 6 + 50;
                troops -= last_casualties;
                if (troops < 0) troops = 0;
                food_stock -= 1000;
                if (food_stock < 0) food_stock = 0;
            }
            sfx_boom();
        }
    }
    phase = PH_RESULT;
    freeze_kind = 2;
    freeze_timer = 50;
    sync_score();
    draw_result();
}

static void adjust_order(int dir)
{
    static const int step[6] = {100, 5, 5, 100, 1000, 0};
    int v = order_amt[cursor] + dir * step[cursor];
    int cap;
    if (cursor == 0) {
        cap = population / 3 - troops;
        if (cap < 0) cap = 0;
        if (v > cap) v = cap;
        if (v < 0) v = 0;
    } else if (cursor == 1) {
        if (v > 40) v = 40;
        if (v < 0) v = 0;
    } else if (cursor == 2) {
        if (v > 30) v = 30;
        if (v < 0) v = 0;
    } else if (cursor == 3) {
        cap = allies / 2;
        if (v > cap) v = cap;
        if (v < 0) v = 0;
    } else if (cursor == 4) {
        if (v > 20000) v = 20000;
        if (v < -food_stock) v = -food_stock;
    } else
        return;
    if (v != order_amt[cursor]) {
        order_amt[cursor] = v;
        draw_menu_row(cursor);
        draw_menu_row(5);
        draw_footer_plan();
    }
}

static void play_frame(int input)
{
    int dirs = input & (MOVE_UP | MOVE_DOWN
                        | MOVE_LEFT | MOVE_RIGHT);
    int fire_edge = 0;
    int edge;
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
    edge = dirs & ~prev_input;
    if (dirs != 0 && dirs == (prev_input
            & (MOVE_UP | MOVE_DOWN | MOVE_LEFT
               | MOVE_RIGHT))) {
        repeat_timer++;
        if (repeat_timer >= 24 && (repeat_timer % 6) == 0)
            edge = dirs;
    } else
        repeat_timer = 0;

    if (phase == PH_RESULT) {
        if (freeze_timer > 0) {
            freeze_timer--;
            if (freeze_timer == 0) {
                freeze_kind = 0;
                next_attack();
            }
        }
        prev_input = dirs | (input & MOVE_FIRE);
        return;
    }
    if (phase == PH_PLAN) {
        if (edge & MOVE_UP) {
            int old = cursor;
            cursor = cursor == 0 ? 5 : cursor - 1;
            draw_menu_row(old);
            draw_menu_row(cursor);
        } else if (edge & MOVE_DOWN) {
            int old = cursor;
            cursor = cursor == 5 ? 0 : cursor + 1;
            draw_menu_row(old);
            draw_menu_row(cursor);
        } else if (edge & MOVE_LEFT)
            adjust_order(-1);
        else if (edge & MOVE_RIGHT)
            adjust_order(1);
        if (fire_edge) {
            if (cursor == 5)
                confirm_year();
            else {
                int old = cursor;
                cursor++;
                draw_menu_row(old);
                draw_menu_row(cursor);
                sfx_ok();
            }
        }
    } else if (phase == PH_BATTLE) {
        if (edge & (MOVE_UP | MOVE_DOWN
                    | MOVE_LEFT | MOVE_RIGHT)) {
            cursor = cursor == 0 ? 1 : 0;
            draw_battle_options();
        }
        if (fire_edge)
            resolve_battle(cursor);
    } else if (phase == PH_REPORT) {
        if (fire_edge) {
            if (end_reason != 0) {
                if (end_reason == 1 || end_reason == 2)
                    rounds_done++;
                game_state = 5;
                sync_score();
                draw_game_over();
            } else {
                year_no++;
                food_price = 20 + (int)(rng() % 21);
                reset_orders();
                phase = PH_PLAN;
                sync_score();
                draw_board();
                sfx_flag();
            }
        }
    }
    prev_input = dirs | (input & MOVE_FIRE);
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
    rounds_done = 0;
    games = 0;
    hi_score = 0;
    frame_no = 0;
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
