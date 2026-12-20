/*
 * GHOSTBUSTERS ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Confirmado em descricoes publicas: existe edicao
 * ZX81 de Ghostbusters (YRS, 2019, 1K hires), so com
 * a parte de capturar o fantasma do jogo original da
 * Activision (1984, sem edicao ZX81 na epoca; as
 * plataformas originais eram C64, ZX Spectrum e
 * outras). A descricao publica da edicao ZX81 diz:
 * voce esta no local do fantasma com outro cacador;
 * o cacador da esquerda anda para a direita com P, o
 * da direita anda para a esquerda com O, o fogo (Z)
 * liga os feixes de energia, feche o cerco e aperte
 * fogo de novo para o feixe de captura; capturar
 * rende os pontos restantes, que caem ate zero -
 * zerados, sem pontos e o fantasma acelera; perde
 * vida se nao capturar ou se os feixes se tocarem
 * (mantenha ao menos meia casa entre eles); o
 * fantasma nao atravessa o feixe, mas mover o feixe
 * sobre ele da chance de fuga. Sem troca de jogo:
 * slug ghostbusters livre no repositorio e na
 * sequencia 49 (sem repetir Beach Head, Raid over
 * Moscow e Impossible Mission).
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessa descricao publica; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 49 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so cacadores,
 * fantasma, feixes e janelas atingidas), quem comeca
 * escolhe teclado/joystick (Q e o baixo do joystick
 * 1). CG6 128x192 CSS=0 $80=$98, fiel RG6/HGR -DMONO
 * $80=$9E, SG6 -DSG6 64x48 $80=$60 (A/S global, sem
 * mistura texto+blocos; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 *
 * Regras: P/O fecham o cerco (A/S/K/L ajustam), fogo
 * liga os feixes e fogo de novo arma a armadilha;
 * joystick: direita fecha, esquerda abre, cima/baixo
 * deslocam o par. Adaptacoes no README.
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
#define C_GHOST   0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     0
#define C_BORDER  0
#else
/* CG6: noite azul, fantasma verde, feixes vermelhos */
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
 * Ghostbusters (ZX81, YRS 2019, 1K hires): a parte de
 * capturar o fantasma do jogo original. Dois cacadores,
 * um de cada lado do fantasma; feche o cerco andando
 * para dentro (P move o da esquerda para a direita, O
 * move o da direita para a esquerda, como no ZX81),
 * ligue os feixes de energia (fogo), continue fechando
 * e aperte fogo de novo para a armadilha. Capturar
 * rende os pontos restantes, que caem com o tempo;
 * zerados, o fantasma acelera. Perde vida se nao
 * capturar ou se os feixes se cruzarem. Adaptacoes
 * declaradas no README (teclas de ajuste A/S/K/L,
 * joystick fecha/abre/desloca o par, 5 capturas vencem
 * a noite, 3 vidas, niveis). */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, captures, escapes, crossed;
int left_x, right_x, ghost_x, ghost_y;
int ghost_vx, ghost_vy, phase; /* 0 cerco 1 feixes ligados */
int beams_on, points_remain, pk_timer, boost_timer;
int shots, catches_tried, skill_mode, end_reason;
int rounds_done, actions;
int freeze_timer, freeze_kind;
static int msg_timer, prev_input, pending_after;
static unsigned int rng_state;
static int header_cache, footer_code;
static int old_lx, old_rx, old_gx, old_gy, old_beams;
static int drawn_once;

#define BUSTER_Y 148
#define GHOST_W 14
#define GHOST_H 12

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (game_state == 2 || game_state == 5) {
        if (score > hi_score) hi_score = score;
    }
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

/* desenho em coordenadas logicas 128x192 */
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

static void draw_window(int i, int j)
{
    rect_log(12 + i * 16, 36 + j * 18, 6, 8, C_WIN);
}

/* apaga um retangulo com o fundo e repoe as janelas
 * atingidas (desenho incremental) */
static void erase_rect(int x, int y, int w, int h)
{
    int i, j;
    rect_log(x, y, w, h, C_BG);
    for (j = 0; j < 5; j++) {
        int wy = 36 + j * 18;
        if (wy + 8 <= y || wy >= y + h)
            continue;
        for (i = 0; i < 7; i++) {
            int wx = 12 + i * 16, wy = 36 + j * 18;
            if (wx + 6 > x && wx < x + w)
                draw_window(i, j);
        }
    }
}

/* desenhos proprios */
static const char spr_ghost[] =
    "....111111...."
    "..1111111111.."
    ".111111111111."
    ".112111111211."
    ".111111111111."
    "11111133111111"
    "11111111111111"
    "11111111111111"
    "11111111111111"
    "11111111111111"
    "11.11.11.11.11"
    ".1..1..1..1..1";
static const unsigned char col_ghost[4] = {0, 0, 0, 0};

static const char spr_buster[] =
    "...333...."
    "..33333..."
    "...333...."
    ".211111..."
    "22111111.."
    "2211111100"
    ".211111..."
    "..11111..."
    "..11111..."
    "..11.11..."
    "..11.11..."
    "..11.11..."
    "..11.11..."
    "..11.11..."
    "..11.11..."
    ".222.222.."
    ".222.222.."
    "..........";
static const unsigned char col_buster[4] = {0, 0, 0, 0};

static unsigned char sprite_color(char ch, int kind)
{
    if (kind == 0) {                /* fantasma */
        if (ch == '1') return C_GHOST;
        if (ch == '2') return C_EYE;
        return C_ACC;
    }
    if (ch == '1') return C_SUIT;
    if (ch == '2') return C_PACK;
    if (ch == '3') return C_SKIN;
    return C_GHOST;                 /* arma */
}

static void draw_sprite(int x, int y, const char *pat,
                        int w, int h, int kind, int flip,
                        int scale)
{
    int r, c, run_start;
    char run_ch;
    for (r = 0; r < h; r++) {
        run_ch = '.';
        run_start = 0;
        for (c = 0; c <= w; c++) {
            char ch = c < w ? pat[r * w + c] : '.';
            if (ch != run_ch) {
                if (run_ch != '.') {
                    int sx = flip
                        ? (w - c) : run_start;
                    rect_log(x + sx * scale,
                             y + r * scale,
                             (c - run_start) * scale,
                             scale,
                             sprite_color(run_ch, kind));
                }
                run_ch = ch;
                run_start = c;
            }
        }
    }
}

static int beam_x_at(int side, int y)
{
    /* feixe do cano (y=152) a ponta (y=40) */
    int gun = side == 0 ? left_x + 10 : right_x;
    int tip = side == 0 ? left_x + 22 : right_x - 12;
    return gun + (tip - gun) * (152 - y) / 112;
}

static void draw_beam(int side, int erase)
{
    int y, x;
    for (y = 144; y >= 44; y -= 8) {
        x = beam_x_at(side, y);
        if (erase)
            rect_log(x, y, 2, 8, C_BG);
        else
            rect_log(x, y, 2, 8,
                     ((y >> 3) & 1) ? C_ACC : C_BEAM);
    }
    if (erase) {
        /* repoe janelas atingidas pela faixa do feixe */
        int gx = side == 0 ? left_x + 10 : right_x - 12;
        erase_rect(gx, 36, 14, 96);
    }
}

static void draw_trap(void)
{
    int cx = (left_x + right_x) / 2;
    rect_log(cx - 6, 160, 12, 7, C_TRAP);
    rect_log(cx - 6, 160, 12, 2, C_ACC);
    if (phase == 1)
        rect_log(cx - 2, 154, 4, 6, C_BEAM);
}


/* sprites de jogo em poucos retangulos (rapido) */
static void draw_ghost_shape(int x, int y)
{
    rect_log(x + 3, y, 8, 4, C_GHOST);
    rect_log(x + 1, y + 3, 12, 7, C_GHOST);
    rect_log(x + 3, y + 3, 2, 2, C_EYE);
    rect_log(x + 9, y + 3, 2, 2, C_EYE);
    rect_log(x + 6, y + 6, 2, 2, C_ACC);
    rect_log(x + 1, y + 10, 3, 2, C_GHOST);
    rect_log(x + 6, y + 10, 3, 2, C_GHOST);
    rect_log(x + 11, y + 10, 2, 2, C_GHOST);
}

static void buster_rect(int x, int dx, int dy, int w,
                        int h, unsigned char c, int flip)
{
    if (flip)
        dx = 10 - dx - w;
    rect_log(x + dx, BUSTER_Y + dy, w, h, c);
}

static void draw_buster_shape(int x, int flip)
{
    buster_rect(x, 3, 0, 4, 4, C_SKIN, flip);
    buster_rect(x, 2, 4, 6, 7, C_SUIT, flip);
    buster_rect(x, 0, 4, 2, 7, C_PACK, flip);
    buster_rect(x, 8, 6, 2, 2, C_GHOST, flip);
    buster_rect(x, 2, 11, 2, 5, C_SUIT, flip);
    buster_rect(x, 6, 11, 2, 5, C_SUIT, flip);
    buster_rect(x, 1, 16, 3, 2, C_PACK, flip);
    buster_rect(x, 6, 16, 3, 2, C_PACK, flip);
}

static void draw_dynamic(void)
{
    if (drawn_once) {
        if (old_beams) {
            /* apaga feixes antigos pelas posicoes velhas */
            int slx = left_x, srx = right_x;
            left_x = old_lx;
            right_x = old_rx;
            draw_beam(0, 1);
            draw_beam(1, 1);
            left_x = slx;
            right_x = srx;
            erase_rect((old_lx + old_rx) / 2 - 7, 153,
                       14, 15);
        }
        erase_rect(old_gx, old_gy, GHOST_W, GHOST_H);
        erase_rect(old_lx, BUSTER_Y, 10, 18);
        erase_rect(old_rx, BUSTER_Y, 10, 18);
    }
    if (beams_on) {
        draw_beam(0, 0);
        draw_beam(1, 0);
    }
    draw_trap();
    draw_buster_shape(left_x, 0);
    draw_buster_shape(right_x, 1);
    if (freeze_kind != 2)
        draw_ghost_shape(ghost_x, ghost_y);
    old_lx = left_x;
    old_rx = right_x;
    old_gx = ghost_x;
    old_gy = ghost_y;
    old_beams = beams_on;
    drawn_once = 1;
}

static void draw_header(void)
{
    char buf[36];
    int code = (int)score * 3 + lives * 1009
        + level_no * 131 + points_remain / 10;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " VIDAS ", lives);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FANTASMA ", level_no);
    pair(buf, " PTS ", points_remain);
    small_text_at(13, buf, C_ACC);
#endif
}

static const char *msg_text(int id)
{
    if (id == 1) return "FEIXES LIGADOS!";
    if (id == 2) return "CAPTUROU!";
    if (id == 3) return "ESCAPOU DO CERCO";
    if (id == 4) return "FEIXES CRUZADOS!";
    if (id == 5) return "FANTASMA FUGIU";
    if (id == 6) return "FECHE O CERCO";
    if (id == 7) return "PONTOS ZERADOS!";
    return "GHOSTBUSTERS";
}

static void draw_footer(void)
{
    char buf[32];
    int code;
    if (msg_timer > 0)
        code = 100 + msg_id;
    else if (freeze_kind != 0)
        code = freeze_kind * 10 + level_no;
    else
        code = 1;
    if (code == footer_code)
        return;
    footer_code = code;
    buf[0] = 0;
    if (code >= 100)
        scopy(buf, msg_text(msg_id));
    else if (freeze_kind == 1)
        pair(buf, "FANTASMA ", level_no);
    else if (freeze_kind == 2)
        scopy(buf, "CAPTUROU!");
    else if (freeze_kind == 3)
        scopy(buf, "PERDEU UMA VIDA");
    else if (freeze_kind == 4)
        scopy(buf, "ZUUL VENCIDO!");
    else if (freeze_kind == 5)
        scopy(buf, "A CIDADE CAIU");
    else
        scopy(buf, phase == 1 ? "FOGO: ARMADILHA"
                              : "FOGO: FEIXES");
#ifdef SG6
    text_at(44, buf, C_TXT);
#else
    small_text_at(172, buf, C_TXT);
    small_text_at(183, control_joystick_mode
            ? "DIR FECHA ESQ ABRE"
            : "P O FECHA M FOGO", C_ACC);
#endif
}

static void draw_board(void)
{
    int i, j;
    clear_screen();
    header_cache = -30000;
    draw_header();
#ifdef SG6
    rect_el(1, 3, 62, 1, C_BORDER);
    rect_el(1, 40, 62, 1, C_BORDER);
#else
    rect(2, 24, 124, 2, C_BORDER);
    rect(2, 168, 124, 2, C_BORDER);
    rect(2, 24, 2, 146, C_BORDER);
    rect(124, 24, 2, 146, C_BORDER);
#endif
    for (j = 0; j < 5; j++)
        for (i = 0; i < 7; i++)
            draw_window(i, j);
    drawn_once = 0;
    draw_dynamic();
    footer_code = -1;
    draw_footer();
}

static void draw_scene(void)
{
    /* fantasma grande entre os dois feixes */
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    rect_el(26, 1, 12, 2, C_GHOST);
    rect_el(24, 3, 16, 6, C_GHOST);
    rect_el(28, 4, 2, 2, C_EYE);
    rect_el(35, 4, 2, 2, C_EYE);
    rect_el(31, 7, 3, 1, C_ACC);
    rect_el(24, 9, 3, 2, C_GHOST);
    rect_el(30, 9, 4, 2, C_GHOST);
    rect_el(37, 9, 3, 2, C_GHOST);
    rect_el(4, 10, 3, 4, C_SUIT);
    rect_el(57, 10, 3, 4, C_SUIT);
#else
    rect(0, 0, 128, 64, C_BG);
    draw_sprite(43, 6, spr_ghost, GHOST_W, GHOST_H,
                0, 0, 3);
    draw_sprite(8, 42, spr_buster, 10, 18, 1, 0, 1);
    draw_sprite(110, 42, spr_buster, 10, 18, 1, 1, 1);
    {
        int t;
        for (t = 0; t <= 30; t++) {
            plot_log(18 + t, 46 - t, C_BEAM);
            plot_log(109 - t, 46 - t, C_BEAM);
        }
    }
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "GHOSTBUSTERS", "CACE O FANTASMA",
        "NAO CRUZE FEIXES", "A NIVEL H AJUDA",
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
    static const char *const ls[10] = {
        "AJUDA", "P ESQ ANDA P DIR",
        "O DIR ANDA P ESQ", "A S K L AJUSTA",
        "M FEIXE E TRAPA", "FECHE O CERCO",
        "NAO CRUZE FEIXES", "PTS CAEM C TEMPO",
        "5 CAPTURAS VENCE", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    if (end_reason == 1) {
        panel_line(2, "ZUUL VENCIDO!", C_ACC);
        panel_line(3, "CIDADE SALVA", C_TXT);
    } else {
        panel_line(2, "FIM DE JOGO", C_ACC);
        panel_line(3, "A CIDADE CAIU", C_TXT);
    }
    panel_line(4, "M TITULO", C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "CAPTURAS ", captures);
    pair(buf, " FUGAS ", escapes);
    panel_line(7, buf, C_TXT);
}

/* ---------------- montagem ---------------------------- */

static void setup_ghost(void)
{
    left_x = 10;
    right_x = 108;
    ghost_x = 57;
    ghost_y = 52;
    ghost_vx = (level_no & 1) ? 1 : -1;
    ghost_vy = 1;
    phase = 0;
    beams_on = 0;
    points_remain = 500 - (skill_mode - 1) * 100
        - (level_no - 1) * 30;
    if (points_remain < 200) points_remain = 200;
    pk_timer = 0;
    boost_timer = 0;
    msg_timer = 0;
    msg_id = 0;
    prev_input = 0;
    pending_after = 0;
}

static void setup_round(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    captures = 0;
    escapes = 0;
    crossed = 0;
    shots = 0;
    catches_tried = 0;
    actions = 0;
    end_reason = 0;
    setup_ghost();
    sync_score();
}

static void setup_game(void)
{
    games++;
    round_no = 1;
    setup_round();
    game_state = 2;
    freeze_kind = 1;
    freeze_timer = 30;
    draw_board();
    sfx_flag();
}

static void show_msg(int id)
{
    msg_id = id;
    msg_timer = 90;
    footer_code = -1;
    draw_footer();
}

static void lose_life(int reason)
{
    /* reason: 4 cruzou, 5 fugiu */
    lives--;
    if (reason == 4) crossed++;
    beams_on = 0;
    phase = 0;
    freeze_kind = 3;
    freeze_timer = 55;
    pending_after = lives <= 0 ? 5 : 3;
    show_msg(reason);
    sfx_boom();
    draw_dynamic();
}

static void capture_ghost(void)
{
    captures++;
    score += (unsigned int)(100 + points_remain);
    sync_score();
    beams_on = 0;
    phase = 0;
    freeze_kind = 2;
    freeze_timer = 50;
    pending_after = captures >= 5 ? 4 : 2;
    if (pending_after == 4) {
        end_reason = 1;
        rounds_done++;
    }
    show_msg(2);
    sfx_fanfare();
    draw_dynamic();
    header_cache = -30000;
    draw_header();
}

static void escape_ghost(void)
{
    escapes++;
    beams_on = 0;
    phase = 0;
    boost_timer = 240;
    points_remain /= 2;
    show_msg(3);
    sfx_bad();
    draw_dynamic();
}

static void fire_action(void)
{
    actions++;
    if (phase == 0) {
        phase = 1;
        beams_on = 1;
        shots++;
        show_msg(1);
        sfx_ok();
        draw_dynamic();
        footer_code = -1;
        draw_footer();
        return;
    }
    catches_tried++;
    {
        int lb = beam_x_at(0, ghost_y);
        int rb = beam_x_at(1, ghost_y);
        int center = ghost_x + GHOST_W / 2;
        if (center > lb && center < rb
            && right_x - left_x <= 78
            && right_x - left_x >= 38)
            capture_ghost();
        else
            escape_ghost();
    }
}

static void move_ghost(void)
{
    int speed = 1;
    if (level_no >= 3) speed = 2;
    if (points_remain == 0) speed++;
    if (boost_timer > 0) speed++;
    if (speed > 3) speed = 3;
    ghost_x += ghost_vx * speed;
    if (frame_no % 3 == 0)
        ghost_y += ghost_vy;
    if (ghost_x < 14) {
        ghost_x = 14;
        ghost_vx = 1;
    }
    if (ghost_x > 100) {
        ghost_x = 100;
        ghost_vx = -1;
    }
    if (ghost_y < 34) {
        ghost_y = 34;
        ghost_vy = 1;
    }
    if (ghost_y > 104) {
        ghost_y = 104;
        ghost_vy = -1;
    }
    if (phase == 1) {
        int lb = beam_x_at(0, ghost_y);
        int rb = beam_x_at(1, ghost_y);
        int center = ghost_x + GHOST_W / 2;
        if (center <= lb) {
            /* feixe passou do centro: pode escapar */
            if (rng() < 110) {
                escape_ghost();
                return;
            }
            ghost_x = lb - GHOST_W / 2 + 1;
            ghost_vx = 1;
        } else if (center >= rb) {
            if (rng() < 110) {
                escape_ghost();
                return;
            }
            ghost_x = rb - GHOST_W / 2 - 1;
            ghost_vx = -1;
        } else if (ghost_x < lb + 1) {
            ghost_x = lb + 1;
            ghost_vx = 1;
        } else if (ghost_x + GHOST_W > rb - 1) {
            ghost_x = rb - GHOST_W - 1;
            ghost_vx = -1;
        }
    }
}

static void play_frame(int input)
{
    int moved = 0;
    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (pending_after == 4
                || pending_after == 5) {
                if (pending_after == 5)
                    end_reason = 2;
                freeze_kind = 0;
                pending_after = 0;
                game_state = 5;
                draw_game_over();
                prev_input = input;
                return;
            }
            if (pending_after == 2) {
                level_no++;
                round_no = level_no;
                setup_ghost();
                freeze_kind = 1;
                freeze_timer = 25;
                draw_board();
            } else if (pending_after == 3) {
                setup_ghost();
                freeze_kind = 1;
                freeze_timer = 25;
                draw_board();
            } else {
                freeze_kind = 0;
                footer_code = -1;
                draw_footer();
            }
            pending_after = 0;
        }
        if (freeze_kind == 2 || freeze_kind == 3) {
            prev_input = input;
            return;
        }
    }
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) {
            footer_code = -1;
            draw_footer();
        }
    }
    if (boost_timer > 0) boost_timer--;
    /* fogo: M, espaco, Z ou fogo do joystick */
    if (ev_char == 'M' || ev_char == '\\'
        || ev_char == 'Z')
        fire_action();
    else if (control_joystick_mode
             && (input & MOVE_FIRE)
             && !(prev_input & MOVE_FIRE))
        fire_action();
    if (freeze_kind == 2 || freeze_kind == 3) {
        prev_input = input;
        return;
    }
    /* movimento dos cacadores */
    if (control_joystick_mode) {
        if (input & MOVE_RIGHT) {
            left_x++;
            right_x--;
            moved = 1;
        } else if (input & MOVE_LEFT) {
            left_x--;
            right_x++;
            moved = 1;
        } else if (input & MOVE_UP) {
            left_x--;
            right_x--;
            moved = 1;
        } else if (input & MOVE_DOWN) {
            left_x++;
            right_x++;
            moved = 1;
        }
    } else {
        if (held_p || held_s) {
            left_x++;
            moved = 1;
        }
        if (held_a) {
            left_x--;
            moved = 1;
        }
        if (held_o || held_k) {
            right_x--;
            moved = 1;
        }
        if (held_l) {
            right_x++;
            moved = 1;
        }
    }
    if (left_x < 4) left_x = 4;
    if (left_x > 72) left_x = 72;
    if (right_x < 46) right_x = 46;
    if (right_x > 114) right_x = 114;
    if (right_x - left_x < 20)
        right_x = left_x + 20;
    /* feixes cruzados custam uma vida */
    if (phase == 1 && right_x - left_x < 38) {
        lose_life(4);
        prev_input = input;
        return;
    }
    move_ghost();
    if (freeze_kind == 2 || freeze_kind == 3) {
        prev_input = input;
        return;
    }
    /* pontos restantes caem; zerados, o fantasma
     * acelera e o relogio da fuga corre */
    if (points_remain > 0) {
        points_remain--;
        if (points_remain == 0)
            show_msg(7);
        draw_header();
    }
    if (points_remain == 0) {
        pk_timer++;
        if (pk_timer > 450) {
            lose_life(5);
            prev_input = input;
            return;
        }
    }
    if (moved || ghost_x != old_gx
        || ghost_y != old_gy || left_x != old_lx
        || right_x != old_rx
        || beams_on != old_beams)
        draw_dynamic();
    prev_input = input;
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
