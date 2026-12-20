/*
 * ROMAN EMPIRE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era IK+ (International
 * Karate +), mas as descricoes publicas NAO confirmam
 * edicao ZX81 dele (System 3, 1987, Archer Maclean:
 * Commodore 64, Amstrad CPC, ZX Spectrum, Atari ST,
 * Amiga e portateis posteriores - sem ZX81).
 * Substituto escolhido: Roman Empire, classico de
 * estrategia da M.C. Lothlorien confirmado em
 * descricoes publicas para o ZX81 (10 paises a
 * conquistar na versao ZX81), slug roman-empire livre
 * no repositorio e na sequencia 53 (sem repetir
 * International Karate, The Way of the Exploding Fist
 * e Barbarian).
 * Regras nas descricoes publicas: 16 legioes a alocar
 * em exercitos, escolha de general (abaixo de Decius
 * nao vale a pena; comandar pessoalmente arrisca ser
 * deposto), estatisticas L/R/M sorteadas com Roma
 * R=6, territorios estrangeiros crescendo a cada
 * turno, romano morto nao volta salvo captura das
 * defesas ao esmagar o inimigo, energia caindo a cada
 * turno de luta e exigindo descanso, e ao menos 1
 * legiao de reserva contra os barbaros.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes; nenhuma ROM baixada, nenhum
 * codigo, desenho ou som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 53 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * proprio), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (linhas das
 * provincias, cursor e painel), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). CG6
 * 128x192 CSS=0 $80=$98, fiel RG6/HGR -DMONO
 * $80=$9E, SG6 -DSG6 64x48 $80=$60 (A/S global, sem
 * mistura texto+blocos; placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas em C/sccz80.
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
 * Roman Empire (ZX81, M.C. Lothlorien): conquistar as 10
 * provincias do ZX81 alocando as 16 legioes em exercitos,
 * escolhendo um general (Decius, Albinus ou o proprio
 * jogador, com risco de ser deposto), com estatisticas
 * L (lider), R (eficiencia) e M (moral) sorteadas, Roma
 * R=6, territorios estrangeiros crescendo a cada turno,
 * romano morto nao volta (salvo captura das defesas ao
 * esmagar o inimigo), energia caindo a cada turno de luta
 * e exigindo descanso, e ao menos 1 legiao de reserva
 * contra os barbaros. Adaptacoes numericas proprias
 * declaradas no README (Marcus, limite de 25 turnos,
 * pontos de legiao, revolta barbaro sem reserva). */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int turn_no, legion_pts, conquered, phase, cursor;
int general, general_l, reserve, end_reason, rounds_done;
int freeze_timer, freeze_kind, barbarian_hits, captures;
int last_conquered, last_losses, last_captures;
int prov_str[10], prov_assign[10], prov_done[10];
int prov_energy[10], prov_r[10], prov_m[10], prov_l[10];
static int prev_input, repeat_timer, msg_timer;
static unsigned int rng_state;
static int header_cache;

#define PH_GENERAL 0
#define PH_ALLOC   1
#define PH_REPORT  2

static const char *prov_name(int i)
{
    if (i == 0) return "GALIA";
    if (i == 1) return "HISPANIA";
    if (i == 2) return "BRITANIA";
    if (i == 3) return "GERMANIA";
    if (i == 4) return "DACIA";
    if (i == 5) return "GRECIA";
    if (i == 6) return "ASIA";
    if (i == 7) return "EGITO";
    if (i == 8) return "NUMIDIA";
    return "PERSIA";
}

static const char *general_name(int i)
{
    if (i == 0) return "DECIUS";
    if (i == 1) return "ALBINUS";
    if (i == 2) return "MARCUS";
    return "VOCE";
}

static int general_skill(int i)
{
    if (i == 0) return 6;
    if (i == 1) return 8;
    if (i == 2) return 5;
    return 9;
}

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int legions_alive(void)
{
    return legion_pts / 10;
}

static int total_assigned(void)
{
    int i, n = 0;
    for (i = 0; i < 10; i++)
        n += prov_assign[i];
    return n;
}

static void sync_score(void)
{
    int s;
    reserve = legions_alive() - total_assigned();
    if (game_state == 2 || game_state == 5) {
        s = conquered * 1000 + legion_pts * 5
            - turn_no * 20 + captures * 100;
        if (s < 0) s = 0;
        score = (unsigned int)s;
        if (score > hi_score) hi_score = score;
    }
    round_no = turn_no;
    lives = legions_alive();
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
    int code = (int)score + turn_no * 7 + conquered * 131
        + reserve * 17 + legion_pts;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "LEG", legions_alive());
    pair(buf, " RES", reserve);
    pair(buf, " T", turn_no);
    text_at(1, buf, C_TXT);
#else
    pair(buf, "PTS ", (int)score);
    pair(buf, " TURNO ", turn_no);
    pair(buf, " CONQ ", conquered);
    scat(buf, "/10");
    small_text_at(2, buf, C_TXT);
#endif
}

static void draw_info(void)
{
    char buf[36];
    buf[0] = 0;
#ifdef SG6
    /* legioes/reserva ja vao no cabecalho SG6 */
#else
    pair(buf, "LEGIOES ", legions_alive());
    pair(buf, " RESERVA ", reserve);
    scat(buf, " GEN ");
    scat(buf, general_name(general));
    small_text_at(11, buf, C_ACC);
#endif
}

static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 16, C_BG);
    rect_el(28, 0, 8, 2, C_TXT);          /* sol */
    rect_el(18, 10, 28, 3, C_GHOST);      /* colina */
    rect_el(24, 4, 16, 2, C_TXT);         /* templo */
    rect_el(25, 6, 2, 4, C_TXT);
    rect_el(31, 6, 2, 4, C_TXT);
    rect_el(37, 6, 2, 4, C_TXT);
    rect_el(27, 1, 10, 2, C_ACC);         /* aguia */
    rect_el(4, 11, 6, 3, C_ACC);          /* escudos */
    rect_el(54, 11, 6, 3, C_ACC);
#else
    rect(0, 0, 128, 64, C_BG);
    rect(56, 2, 16, 10, C_TXT);           /* sol */
    rect(34, 56, 60, 6, C_GHOST);         /* colina */
    rect(44, 50, 40, 6, C_GHOST);
    rect(48, 32, 32, 4, C_TXT);           /* templo */
    for (i = 0; i < 5; i++)
        rect(50 + i * 7, 36, 3, 14, C_TXT);
    rect(48, 50, 32, 3, C_ACC);
    rect(44, 18, 40, 4, C_ACC);           /* aguia: asas */
    rect(60, 14, 8, 10, C_ACC);
    rect(62, 24, 4, 8, C_TXT);            /* estandarte */
    for (i = 0; i < 3; i++) {             /* legionarios */
        rect(6 + i * 12, 44, 8, 14, C_ACC);
        rect(8 + i * 12, 38, 4, 5, C_SKIN);
        rect(96 + i * 12, 44, 8, 14, C_ACC);
        rect(98 + i * 12, 38, 4, 5, C_SKIN);
    }
#endif
}

static void draw_detail(void);

static void draw_prov_row(int i)
{
    char buf[36];
    int j;
    buf[0] = 0;
    scat(buf, cursor == i ? ">" : " ");
    if (i == 10) {
        scat(buf, "FIM DO TURNO");
#ifdef SG6
        draw_detail();
        return;
#else
        text_at(152, buf, cursor == i ? C_ACC : C_TXT);
#endif
        return;
    }
#ifdef SG6
    if (!prov_done[i]) {
        const char *nm = prov_name(i);
        int k;
        for (k = 0; k < 5 && nm[k]; k++) {
            buf[slen(buf) + 1] = 0;
            buf[slen(buf)] = nm[k];
        }
        pair(buf, "", prov_str[i]);
        pair(buf, " R", prov_r[i]);
        pair(buf, "X", prov_assign[i]);
        text_at(5 + i * 4, buf,
                cursor == i ? C_ACC : C_TXT);
        return;
    }
#endif
    scat(buf, prov_name(i));
    for (j = slen(prov_name(i)); j < 9; j++)
        scat(buf, " ");
    if (prov_done[i]) {
        scat(buf, "ROMA");
#ifdef SG6
        text_at(5 + i * 4, buf, cursor == i ? C_ACC : C_GHOST);
#else
        small_text_at(22 + i * 13, buf,
                      cursor == i ? C_ACC : C_GHOST);
#endif
        return;
    }
    pair(buf, "", prov_str[i]);
#ifdef SG6
    pair(buf, " R", prov_r[i]);
    pair(buf, "X", prov_assign[i]);
    text_at(5 + i * 4, buf, cursor == i ? C_ACC : C_TXT);
#else
    pair(buf, " R", prov_r[i]);
    pair(buf, " M", prov_m[i]);
    pair(buf, " L", prov_l[i]);
    pair(buf, " E", prov_energy[i]);
    pair(buf, " X", prov_assign[i]);
    small_text_at(22 + i * 13, buf,
                  cursor == i ? C_ACC : C_TXT);
#endif
}

static void draw_detail(void)
{
    char buf[36];
#ifdef SG6
    buf[0] = 0;
    if (cursor < 10 && !prov_done[cursor]) {
        pair(buf, "R", prov_r[cursor]);
        pair(buf, " M", prov_m[cursor]);
        pair(buf, " L", prov_l[cursor]);
        pair(buf, " E", prov_energy[cursor]);
    } else if (cursor < 10)
        scat(buf, "PROVINCIA DE ROMA");
    else
        scat(buf, ">FIM DO TURNO");
    text_at(45, buf, cursor == 10 ? C_ACC : C_TXT);
#else
    buf[0] = 0;
    if (reserve == 0)
        scat(buf, "SEM RESERVA: BARBAROS!");
    else
        scat(buf, "O K ESCOLHE A L LEGIOES M OK");
    small_text_at(182, buf, C_ACC);
#endif
}

static void draw_board(void)
{
    int i;
    clear_screen();
    header_cache = -30000;
    sync_score();
    draw_header();
    draw_info();
    for (i = 0; i <= 10; i++)
        draw_prov_row(i);
    draw_detail();
}

static void draw_general_row(int i)
{
    char buf[28];
    buf[0] = 0;
    scat(buf, cursor == i ? ">" : " ");
    scat(buf, general_name(i));
    pair(buf, " L", general_skill(i));
    panel_line(5 + i, buf, cursor == i ? C_ACC : C_TXT);
}

static void draw_general(void)
{
    int i;
    clear_screen();
    header_cache = -30000;
    draw_scene();
    panel_line(4, "ESCOLHA GENERAL", C_ACC);
    for (i = 0; i < 4; i++)
        draw_general_row(i);
    panel_line(9, "VOCE PODE CAIR", C_TXT);
    panel_line(10, "16 LEG 10 TERRAS", C_TXT);
    panel_line(11, "M/FOGO CONFIRMA", C_ACC);
}

static void draw_report(void)
{
    char buf[28];
    clear_screen();
    header_cache = -30000;
    draw_header();
    draw_scene();
    buf[0] = 0;
    pair(buf, "FIM DO TURNO ", turn_no);
    panel_line(4, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "CONQUISTAS ", last_conquered);
    pair(buf, " TOTAL ", conquered);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "BAIXAS PTS ", last_losses);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "LEGIOES ", legions_alive());
    pair(buf, " RES ", reserve);
    panel_line(7, buf, C_TXT);
    if (msg_id == 1)
        panel_line(8, "BARBAROS ATACAM!", C_ACC);
    else if (msg_id == 2)
        panel_line(8, "DEFESAS TOMADAS", C_TXT);
    else if (msg_id == 3)
        panel_line(8, "TROPAS CANSADAS", C_TXT);
    else
        panel_line(8, "ROMA AVANCA", C_TXT);
    panel_line(9, "INIMIGO CRESCE", C_TXT);
    panel_line(10, "DESCANSE P/ ENERGIA", C_TXT);
    panel_line(11, "M/FOGO CONTINUA", C_ACC);
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "ROMAN EMPIRE", "CONQUISTE 10",
        "16 LEGIOES", "A NIVEL H AJUDA",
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
        "AJUDA", "ESCOLHA GENERAL",
        "ALOQUE LEGIOES", "L R M DO INIMIGO",
        "ROMA TEM R6", "LUTA CANSA: E CAI",
        "DESCANSO RECUPERA", "INIMIGO CRESCE",
        "RESERVA 1 LEGIAO", "SEM ELA BARBAROS",
        "O K A L E M", "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    draw_scene();
    if (end_reason == 1) {
        panel_line(4, "IMPERIO COMPLETO!", C_ACC);
        panel_line(5, "TERRAS DE ROMA", C_TXT);
    } else if (end_reason == 2) {
        panel_line(4, "LEGIOES DESTRUIDAS", C_ACC);
        panel_line(5, "ROMA SEM EXERCITO", C_TXT);
    } else if (end_reason == 3) {
        panel_line(4, "DEPOSTO!", C_ACC);
        panel_line(5, "BARBAROS TOMAM ROMA", C_TXT);
    } else {
        panel_line(4, "TEMPO ESGOTADO", C_ACC);
        panel_line(5, "25 TURNOS PASSARAM", C_TXT);
    }
    buf[0] = 0;
    pair(buf, "TURNOS ", turn_no);
    pair(buf, " CONQ ", conquered);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "LEGIOES ", legions_alive());
    pair(buf, " CAPT ", captures);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- fluxo ---------------------------------------- */

static void setup_round(void)
{
    int i;
    score = 0;
    turn_no = 1;
    legion_pts = 160;
    conquered = 0;
    general = 0;
    general_l = 6;
    phase = PH_GENERAL;
    cursor = 0;
    end_reason = 0;
    barbarian_hits = 0;
    captures = 0;
    last_conquered = 0;
    last_losses = 0;
    last_captures = 0;
    msg_id = 0;
    msg_timer = 0;
    prev_input = 0;
    repeat_timer = 0;
    for (i = 0; i < 10; i++) {
        prov_str[i] = 350 + (int)(rng() % 350);
        prov_r[i] = 3 + (int)(rng() % 5);
        prov_m[i] = 3 + (int)(rng() % 5);
        prov_l[i] = 3 + (int)(rng() % 5);
        prov_assign[i] = 0;
        prov_done[i] = 0;
        prov_energy[i] = 100;
    }
    sync_score();
}

static void setup_game(void)
{
    games++;
    setup_round();
    game_state = 2;
    freeze_timer = 0;
    freeze_kind = 0;
    draw_general();
    sfx_flag();
}

static void trim_assignments(void)
{
    int i;
    for (i = 9; i >= 0; i--) {
        while (total_assigned() > legions_alive()
               && prov_assign[i] > 0)
            prov_assign[i]--;
    }
}

static void end_turn(void)
{
    int i, fought[10];
    int pts_before = legion_pts;
    int reserve_before = legions_alive()
        - total_assigned();
    last_conquered = 0;
    last_captures = 0;
    msg_id = 0;
    for (i = 0; i < 10; i++)
        fought[i] = 0;
    for (i = 0; i < 10; i++) {
        int a = prov_assign[i];
        long dmg, rdmg;
        int eff;
        if (a <= 0 || prov_done[i])
            continue;
        fought[i] = 1;
        eff = a * prov_energy[i] / 10;
        dmg = (long)eff * (5 + general_l) / 2;
        rdmg = (long)prov_str[i] * prov_r[i] * prov_m[i]
            * (5 + prov_l[i]) / 40000L;
        legion_pts -= (int)rdmg;
        prov_str[i] -= (int)dmg;
        prov_energy[i] -= 20;
        if (prov_energy[i] < 40)
            prov_energy[i] = 40;
        if (prov_str[i] <= 0) {
            prov_str[i] = 0;
            prov_done[i] = 1;
            prov_assign[i] = 0;
            prov_energy[i] = 100;
            conquered++;
            last_conquered++;
            if (dmg >= 300) {
                /* defesas capturadas ao esmagar */
                legion_pts += 5;
                if (legion_pts > 170)
                    legion_pts = 170;
                captures++;
                last_captures++;
            }
        }
    }
    if (last_captures > 0)
        msg_id = 2;
    /* crescimento estrangeiro e descanso */
    for (i = 0; i < 10; i++) {
        if (prov_done[i])
            continue;
        if (fought[i]) {
            prov_str[i] += 10 + skill_mode * 5;
        } else {
            prov_str[i] += 20 + skill_mode * 15;
            prov_energy[i] += 25;
            if (prov_energy[i] > 100)
                prov_energy[i] = 100;
        }
        if (prov_str[i] > 1200)
            prov_str[i] = 1200;
    }
    trim_assignments();
    sync_score();
    /* barbaros sem reserva */
    if (reserve_before <= 0 && conquered < 10) {
        barbarian_hits++;
        msg_id = 1;
        if (general == 3) {
            end_reason = 3;         /* deposto */
        } else if (conquered > 0) {
            for (i = 0; i < 10; i++) {
                if (prov_done[i]) {
                    prov_done[i] = 0;
                    prov_str[i] = 300;
                    prov_energy[i] = 100;
                    conquered--;
                    break;
                }
            }
        } else {
            legion_pts -= 20;
        }
        trim_assignments();
    }
    last_losses = pts_before - legion_pts;
    if (last_losses < 0)
        last_losses = 0;
    if (end_reason == 0) {
        if (conquered >= 10)
            end_reason = 1;
        else if (legion_pts <= 0)
            end_reason = 2;
        else if (turn_no >= 25)
            end_reason = 4;
    }
    if (legion_pts < 0)
        legion_pts = 0;
    phase = PH_REPORT;
    sync_score();
    draw_report();
    if (end_reason == 1)
        sfx_fanfare();
    else if (msg_id == 1)
        sfx_boom();
    else
        sfx_ok();
}

static void adjust_assign(int dir)
{
    if (cursor >= 10 || prov_done[cursor])
        return;
    if (dir > 0) {
        if (total_assigned() >= legions_alive()) {
            sfx_bad();
            return;
        }
        prov_assign[cursor]++;
    } else {
        if (prov_assign[cursor] <= 0)
            return;
        prov_assign[cursor]--;
    }
    sync_score();
    draw_prov_row(cursor);
    draw_info();
    draw_header();
    draw_detail();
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

    if (phase == PH_GENERAL) {
        if (edge & MOVE_UP) {
            int old = cursor;
            cursor = cursor == 0 ? 3 : cursor - 1;
            draw_general_row(old);
            draw_general_row(cursor);
        } else if (edge & MOVE_DOWN) {
            int old = cursor;
            cursor = cursor == 3 ? 0 : cursor + 1;
            draw_general_row(old);
            draw_general_row(cursor);
        }
        if (fire_edge) {
            general = cursor;
            general_l = general_skill(cursor);
            cursor = 0;
            phase = PH_ALLOC;
            sync_score();
            draw_board();
            sfx_ok();
        }
    } else if (phase == PH_ALLOC) {
        if (edge & MOVE_UP) {
            int old = cursor;
            cursor = cursor == 0 ? 10 : cursor - 1;
            draw_prov_row(old);
            draw_prov_row(cursor);
            draw_detail();
        } else if (edge & MOVE_DOWN) {
            int old = cursor;
            cursor = cursor == 10 ? 0 : cursor + 1;
            draw_prov_row(old);
            draw_prov_row(cursor);
            draw_detail();
        } else if (edge & MOVE_LEFT)
            adjust_assign(-1);
        else if (edge & MOVE_RIGHT)
            adjust_assign(1);
        if (fire_edge) {
            if (cursor == 10)
                end_turn();
            else {
                int old = cursor;
                cursor++;
                draw_prov_row(old);
                draw_prov_row(cursor);
                draw_detail();
                sfx_ok();
            }
        }
    } else if (phase == PH_REPORT) {
        if (fire_edge) {
            if (end_reason != 0) {
                if (end_reason == 1)
                    rounds_done++;
                game_state = 5;
                sync_score();
                draw_game_over();
            } else {
                turn_no++;
                cursor = 10;
                phase = PH_ALLOC;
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
