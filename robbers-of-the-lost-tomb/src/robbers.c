/*
 * ROBBERS OF THE LOST TOMB ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Dark Souls,
 * mas nao ha edicao ZX81 confirmada nas
 * descricoes publicas: Dark Souls e o RPG da
 * FromSoftware (2011, PS3/Xbox 360/Windows),
 * sem edicao ZX81. Substituto: Robbers of
 * the Lost Tomb, confirmado para ZX81/TS1000
 * (Timeworks, 1982, 16K): recuperar quatro
 * tabuletas sagradas de um tumulo egipcio de
 * 100 salas, enfrentando cobras, fantasmas,
 * pocos sem fundo e mumias, em dez niveis de
 * habilidade. Ainda nao convertido neste
 * conjunto. Recriacao original das regras
 * publicas, sem ROM, codigo ou arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 70, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY reg7
 * reescrito, desenho incremental, Q=baixo
 * do joystick 1, quem comeca escolhe
 * teclado/joystick. CG6 $98, RG6 -DMONO
 * $9E, SG6 -DSG6 $60 (A/S global, placar em
 * letras de bloco, EMU1000 nao renderiza
 * SG6). BSS<$4000. Sem soma de comparacoes
 * booleanas em C/sccz80.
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
/* CG6: tumulo azul, paredes verdes,
 * explorador/tabuleta amarelos, perigo vermelho */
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






/* ---------------- o jogo: Robbers of the Lost Tomb ------------
 * Coordenadas logicas 64x48 (CG6/RG6: x*2,y*4; SG6: elementos).
 * Tumulo de 10x10 = 100 salas ligadas por portas nos quatro
 * lados. Quatro tabuletas sagradas escondidas em salas
 * sorteadas; recolhidas as quatro, voltar a sala de entrada
 * (canto superior esquerdo) e tocar a saida vence. Cada sala
 * pode ter cobra (patrulha horizontal), fantasma (persegue
 * devagar, imune ao chicote), mumia (patrulha vertical) ou
 * poco sem fundo; tocar perigo custa 1 de 3 vidas e volta a
 * entrada mantendo as tabuletas. Fogo/M e o chicote: mata
 * cobra/mumia a frente (+50). Sala nova +10, tabuleta +250.
 * Nivel A 1-10 (os dez niveis da descricao): perigos mais
 * rapidos e mais salas com perigo. Breve invulnerabilidade
 * ao entrar numa sala. */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, speed, want_dir;
int dots_left, dots_eaten, ghosts_eaten, deaths;
int boosts, frightened, chain, end_reason;
int air_left, torp_x, torp_y, torp_dir, torp_on;
int bomb_x, bomb_y, bomb_on;
int dist_no, scroll_timer;
int room_x, room_y, px, py, facing;
int tab_room[4], tab_x[4], tab_y[4], tab_got[4];
int hazard_type, hazard_x, hazard_y, hazard_dir;
int pit_x, pit_y, pit_on, invuln, phase;
int rooms_visited;
static unsigned char room_flags[100];
static int prev_fire, header_cache, msg_cache;
static int timer_no, old_px, old_py, old_hx, old_hy;
int prev_fire_key;
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static int room_id(void){return room_y*10+room_x;}
static void sync_score(void){if(score>hi_score)hi_score=score;level_no=skill_mode;player_x=px;player_y=py;dots_left=4-ghosts_eaten;air_left=rooms_visited;*(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void box(int lx,int ly,int w,int h,unsigned char c){
#ifdef SG6
 rect_el(lx,ly,w,h,c);
#else
 rect(lx*2,ly*4,w*2,h*4,c);
#endif
}
static void draw_header(void){char buf[48];int code=(int)score+lives*31+ghosts_eaten*101+room_id()*13+skill_mode*7;if(code==header_cache)return;header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"P",(int)score);pair(buf," T",ghosts_eaten);pair(buf,"/4 V",lives);pair(buf," S",room_id()+1);text_at(0,buf,C_TXT);
#else
 pair(buf,"PTS ",(int)score);pair(buf," TAB ",ghosts_eaten);pair(buf,"/4 VIDAS ",lives);small_text_at(2,buf,C_TXT);buf[0]=0;pair(buf,"NV ",skill_mode);pair(buf," SALA ",room_id()+1);scat(buf,"/100");scat(buf,ghosts_eaten>=4?" VOLTE A ENTRADA!":" ACHE AS TABUAS");small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){const char*s;if(msg_id==msg_cache)return;msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="ACHE 4 TABUAS";else if(msg_id==2)s="VOLTE A ENTRADA!";else if(msg_id==3)s="TABUA! +250";else if(msg_id==4)s="PERIGO! VIDA PERDIDA";else if(msg_id==5)s="CHICOTE! +50";else if(msg_id==6)s="FIM DA EXPEDICAO";else if(msg_id==7)s="SAIDA! VOCE VENCEU";else if(msg_id==8)s="FALTAM TABUAS!";else s="EXPLORE O TUMULO";
#else
 if(msg_id==1)s="EXPLORE: ACHE AS 4 TABUAS";else if(msg_id==2)s="4 TABUAS! VOLTE A ENTRADA";else if(msg_id==3)s="TABUA SAGRADA! +250";else if(msg_id==4)s="PERIGO! VIDA PERDIDA";else if(msg_id==5)s="CHICOTE CERTEIRO! +50";else if(msg_id==6)s="FIM DA EXPEDICAO";else if(msg_id==7)s="SAIU COM AS TABUAS!";else if(msg_id==8)s="A SAIDA EXIGE 4 TABUAS";else s="EXPLORE O TUMULO";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(182,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
static unsigned int room_hash(int id){
 unsigned int h=(unsigned int)(id+1)*2654435761U;
 h^=(unsigned int)skill_mode*97U;
 return h>>8;
}
static int tablet_here(void){
 int i;
 for(i=0;i<4;i++)
  if(!tab_got[i]&&tab_room[i]==room_id())return i;
 return -1;
}
static void setup_room_contents(void){
 unsigned int h=room_hash(room_id());
 hazard_type=0;pit_on=0;
 if(room_id()!=0&&!(room_flags[room_id()]&2)){
  int roll=(int)(h%10U);
  int danger=4+skill_mode/2;      /* nivel 1:5/10, nivel 10:9/10 */
  if(roll<danger){
   hazard_type=1+(int)((h>>4)%4U); /* 1 cobra 2 fantasma 3 mumia 4 poco */
   hazard_x=10+(int)((h>>6)%40U);
   hazard_y=14+(int)((h>>11)%18U);
   hazard_dir=(h&0x20U)?1:-1;
   if(hazard_type==4){pit_on=1;pit_x=hazard_x;pit_y=hazard_y;}
  }
 }
}
static void draw_walls(void){
 box(2,7,60,2,C_GHOST);box(2,40,60,2,C_GHOST);
 box(2,7,2,35,C_GHOST);box(60,7,2,35,C_GHOST);
 /* portas (vaos) onde ha sala vizinha */
 if(room_y>0)box(30,7,4,2,C_BG);
 if(room_y<9)box(30,40,4,2,C_BG);
 if(room_x>0)box(2,23,2,4,C_BG);
 if(room_x<9)box(60,23,2,4,C_BG);
 /* tijolos decorativos */
 box(6,7,2,1,C_ACC);box(50,7,2,1,C_ACC);
 box(6,41,2,1,C_ACC);box(50,41,2,1,C_ACC);
}
static void draw_static(void){
 int t;
 if(room_id()==0){           /* escada de saida */
  box(29,9,6,1,C_ACC);box(30,10,4,1,C_TXT);box(31,11,2,1,C_ACC);
 }
 t=tablet_here();
 if(t>=0){
  box(tab_x[t],tab_y[t],3,3,C_TXT);
  box(tab_x[t]+1,tab_y[t]+1,1,1,C_ACC);
 }
 if(pit_on){
  box(pit_x,pit_y,5,3,C_EYE);
  box(pit_x,pit_y,5,1,C_ACC);
 }
}
static void draw_player_at(int x,int y){
 if(invuln>0&&(frame_no&2))return;  /* pisca ao entrar */
 box(x+1,y,1,1,C_SKIN);             /* cabeca */
 box(x,y,3,1,C_ACC);                /* chapeu (sobrepoe) */
 box(x+1,y+1,1,1,C_SUIT);           /* corpo */
 box(x,y+2,1,1,C_PACK);box(x+2,y+2,1,1,C_PACK); /* pernas */
}
static void draw_hazard_at(int x,int y){
 if(hazard_type==1){                /* cobra */
  box(x,y+1,4,1,C_ACC);box(x+3,y,1,1,C_ACC);box(x,y,1,1,C_GHOST);
 }else if(hazard_type==2){          /* fantasma */
  box(x,y,3,2,C_TXT);box(x,y+2,1,1,C_TXT);box(x+2,y+2,1,1,C_TXT);
  box(x+1,y+1,1,1,C_BG);
 }else if(hazard_type==3){          /* mumia */
  box(x+1,y,1,1,C_TXT);box(x,y+1,3,1,C_TXT);box(x+1,y+2,1,1,C_TXT);
 }
}
static void draw_room(void){
 int i;
 clear_screen();header_cache=-30000;msg_cache=-1;
 sync_score();draw_header();
 for(i=0;i<14;i++)   /* pedras do chao */
  box(6+((i*i*11+room_id()*7)%50),11+((i*13+room_id()*3)%27),1,1,C_GHOST);
 draw_walls();draw_static();
 old_hx=hazard_x;old_hy=hazard_y;
 if(hazard_type>=1&&hazard_type<=3)draw_hazard_at(hazard_x,hazard_y);
 old_px=px;old_py=py;draw_player_at(px,py);
 draw_msg();
}
static void enter_room(void){
 setup_room_contents();
 invuln=24;
 if(!(room_flags[room_id()]&1)){
  room_flags[room_id()]|=1;rooms_visited++;
  if(games>0&&phase==0)score+=10;
 }
 sync_score();
 draw_room();
}
static void draw_scene(void){
 /* piramide e entrada do tumulo */
 int i;
 for(i=0;i<7;i++)box(32-(i+1)*3,11+i,(i+1)*6,1,C_GHOST);
 box(30,15,4,3,C_BG);box(31,14,2,1,C_ACC);
 box(8,18,48,1,C_ACC);
 box(12,15,3,3,C_TXT);box(13,16,1,1,C_ACC);
 box(48,15,3,3,C_TXT);box(49,16,1,1,C_ACC);
}
static void draw_title(void){static const char*const ls[7]={"ROBBERS OF","THE LOST TOMB","ZX81","TABUAS SAGRADAS","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();
 panel_lines(ls,7,4);
 buf[0]=0;pair(buf,"NIVEL ",skill_mode);scat(buf,"/10");if(hi_score>0)pair(buf," REC ",(int)hi_score);
 panel_line(11,buf,C_ACC);
}
static void draw_help(void){static const char*const ls[12]={"AJUDA","100 SALAS NO TUMULO","ACHE 4 TABUAS","VOLTE A ENTRADA","COBRA FANTASMA","MUMIA E POCOS MATAM","CHICOTE MATA COBRA","E MUMIA NAO FANTASMA","K SOBE S DESCE","A ESQ L DIR","M FOGO CHICOTE","T TITULO"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[36];clear_screen();draw_scene();
 if(end_reason==2){
#ifdef SG6
  panel_line(6,"VOCE VENCEU!",C_ACC);
#else
  panel_line(5,"SAIU COM AS 4 TABUAS!",C_ACC);
#endif
 }else{
#ifdef SG6
  panel_line(6,"FIM DA EXPEDICAO",C_ACC);
#else
  panel_line(5,"FIM DA EXPEDICAO",C_ACC);
#endif
 }
 buf[0]=0;pair(buf,"TABUAS ",ghosts_eaten);pair(buf,"/4 SALAS ",rooms_visited);panel_line(7,buf,C_TXT);
 buf[0]=0;pair(buf,"CHICOTE ",boosts);pair(buf," MORTES ",deaths);panel_line(8,buf,C_TXT);
 buf[0]=0;pair(buf,"TOTAL ",(int)score);panel_line(9,buf,C_ACC);
 panel_line(11,"M TITULO",C_TXT);}
static void place_tablets(void){
 int i,j,id;
 for(i=0;i<4;i++){
  do{
   id=12+rnd(88);                 /* longe da entrada */
   for(j=0;j<i;j++)if(tab_room[j]==id)id=-1;
  }while(id<0);
  tab_room[i]=id;tab_got[i]=0;
  tab_x[i]=12+(int)(room_hash(id)%36U);
  tab_y[i]=14+(int)((room_hash(id)>>6)%16U);
 }
}
static void respawn(void){
 room_x=0;room_y=0;px=14;py=24;facing=MOVE_RIGHT;
 phase=0;prev_fire=1;prev_fire_key=1;
 enter_room();
}
static void setup_game(void){
 int i;
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 score=0;lives=3;round_no=1;ghosts_eaten=0;deaths=0;
 boosts=0;frightened=0;dist_no=0;end_reason=0;msg_id=1;
 rooms_visited=0;
 for(i=0;i<100;i++)room_flags[i]=0;
 place_tablets();
 game_state=2;
 respawn();sfx_flag();
}
static void game_over(int won){
 end_reason=won?2:1;game_state=5;sync_score();
 set_msg(won?7:6);draw_game_over();sfx_fanfare();
}
static void die(void){
 deaths++;frightened++;lives--;sync_score();
 header_cache=-30000;draw_header();
 sfx_boom();
 if(lives<=0){set_msg(6);phase=3;timer_no=35;return;}
 set_msg(4);phase=2;timer_no=35;
}
static int overlap(int ax,int ay,int aw,int ah,
                   int bx,int by,int bw,int bh){
 if(ax+aw<=bx)return 0;
 if(bx+bw<=ax)return 0;
 if(ay+ah<=by)return 0;
 if(by+bh<=ay)return 0;
 return 1;
}
static void whip(void){
 int wx=px,wy=py;
 if(facing==MOVE_RIGHT)wx=px+3;
 else if(facing==MOVE_LEFT)wx=px-4;
 else if(facing==MOVE_UP)wy=py-3;
 else if(facing==MOVE_DOWN)wy=py+3;
 box(wx,wy,4,2,C_ACC);
 sfx_ok();
 if(hazard_type==1||hazard_type==3){
  if(overlap(wx,wy,4,2,hazard_x,hazard_y,4,3)){
   room_flags[room_id()]|=2;
   hazard_type=0;boosts++;score+=50;sync_score();
   set_msg(5);header_cache=-30000;draw_header();
  }
 }
}
static void move_hazard(void){
 int period=8-skill_mode/2;
 if(period<3)period=3;
 if(hazard_type<1||hazard_type>3)return;
 if((frame_no%period)!=0)return;
 if(hazard_type==1){               /* cobra: horizontal */
  hazard_x+=hazard_dir;
  if(hazard_x>52){hazard_x=52;hazard_dir=-1;}
  if(hazard_x<6){hazard_x=6;hazard_dir=1;}
 }else if(hazard_type==3){         /* mumia: vertical */
  hazard_y+=hazard_dir;
  if(hazard_y>34){hazard_y=34;hazard_dir=-1;}
  if(hazard_y<11){hazard_y=11;hazard_dir=1;}
 }else{                            /* fantasma: persegue */
  if(hazard_x<px)hazard_x++;
  else if(hazard_x>px)hazard_x--;
  if((frame_no%(period*2))==0){
   if(hazard_y<py)hazard_y++;
   else if(hazard_y>py)hazard_y--;
  }
 }
}
static void play_frame(int input){
 int dirs,fire=0,t;
 if(phase==2||phase==3){
  if(timer_no>0){timer_no--;return;}
  if(phase==3){game_over(0);return;}
  respawn();set_msg(ghosts_eaten>=4?2:1);return;
 }
 if(!control_joystick_mode){
  dirs=0;
  if(held_a||held_o)dirs|=MOVE_LEFT;
  if(held_l||held_p)dirs|=MOVE_RIGHT;
  if(held_k)dirs|=MOVE_UP;
  if(held_s)dirs|=MOVE_DOWN;
  fire=input_fire_key;
 }else{
  dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);
  fire=(input&MOVE_FIRE)!=0;
 }
 if(invuln>0)invuln--;
 /* movimento (1 celula por quadro), portas nas bordas */
 if(dirs&MOVE_UP){
  facing=MOVE_UP;
  if(py>9)py--;
  else if(room_y>0&&px>=29&&px<=32){room_y--;py=36;enter_room();return;}
 }
 if(dirs&MOVE_DOWN){
  facing=MOVE_DOWN;
  if(py<36)py++;
  else if(room_y<9&&px>=29&&px<=32){room_y++;py=9;enter_room();return;}
 }
 if(dirs&MOVE_LEFT){
  facing=MOVE_LEFT;
  if(px>4)px--;
  else if(room_x>0&&py>=22&&py<=25){room_x--;px=56;enter_room();return;}
 }
 if(dirs&MOVE_RIGHT){
  facing=MOVE_RIGHT;
  if(px<56)px++;
  else if(room_x<9&&py>=22&&py<=25){room_x++;px=4;enter_room();return;}
 }
 want_dir=facing;
 if(fire&&!prev_fire)whip();
 prev_fire=fire;
 move_hazard();
 /* tabuleta */
 t=tablet_here();
 if(t>=0&&overlap(px,py,3,3,tab_x[t],tab_y[t],3,3)){
  tab_got[t]=1;ghosts_eaten++;dist_no++;
  score+=250;sync_score();sfx_flag();
  set_msg(ghosts_eaten>=4?2:3);
  header_cache=-30000;draw_header();
 }
 /* saida na entrada */
 if(room_id()==0&&overlap(px,py,3,3,29,9,6,3)){
  if(ghosts_eaten>=4){score+=500;game_over(1);return;}
  if(msg_id!=8)set_msg(8);
 }
 /* perigos */
 if(invuln<=0){
  if(pit_on&&overlap(px+1,py+1,1,1,pit_x,pit_y,5,3)){die();return;}
  if(hazard_type>=1&&hazard_type<=3&&
     overlap(px,py,3,3,hazard_x,hazard_y,3,3)){die();return;}
 }
 /* desenho incremental: apaga velhos, redesenha estatico
  * que possa ter sido apagado, desenha novos */
 box(old_px,old_py,3,3,C_BG);
 if(hazard_type>=1&&hazard_type<=3)box(old_hx,old_hy,4,3,C_BG);
 draw_walls();draw_static();
 old_hx=hazard_x;old_hy=hazard_y;
 if(hazard_type>=1&&hazard_type<=3)draw_hazard_at(hazard_x,hazard_y);
 old_px=px;old_py=py;draw_player_at(px,py);
 if((frame_no&7)==0){header_cache=-30000;draw_header();}
 sync_score();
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
    dots_left = 4;
    air_left = 0;
    ghosts_eaten = 0;
    room_x = 0; room_y = 0; px = 14; py = 24;
    place_tablets();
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
                if (skill_mode > 10) skill_mode = 1;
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
