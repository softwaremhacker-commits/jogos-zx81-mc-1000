/*
 * RACETRACK ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Mario
 * Kart World (Nintendo, 2025, Switch 2),
 * sem edicao ZX81. O substituto e
 * RACETRACK (ICL/Sinclair, 1982), na fita
 * Super Programs 7, confirmado para o
 * ZX81: corrida de carros. Slug
 * "racetrack" ausente do repositorio
 * (337 entradas) e reservado na
 * sequencia 85. Recriacao original do
 * genero publico, sem ROM, codigo ou
 * arte copiados; pista que curva,
 * rivais, estrela, oleo, turbo, voltas,
 * tempo, vidas, habilidade e dois
 * jogadores sao adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 85, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, desenho incremental,
 * Q=baixo do joystick 1, quem comeca
 * escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E, SG6 -DSG6 $60
 * (A/S global, placar em letras de bloco,
 * EMU1000 nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
 */
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#define C_WALL    2
#define C_FRIGHT  0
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
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: grama verde, texto amarelo,
 * pista azul, rivais vermelhos */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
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
#define C_WALL    2
#define C_FRIGHT  2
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
    ld      (hl), 0x00  /* grama verde CG6 */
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

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c);
#asm
; rect_el em assembly: a versao em C deixava
; a faixa do rio lenta demais na SG6
_rect_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (re_c),a
    rrca
    rrca
    and $C0
    ld (re_col),a
    ld a,(ix+12)
    ld (re_ex),a
    cp 64
    jp nc,re_done
    ld a,(ix+10)
    ld (re_ey),a
    cp 48
    jp nc,re_done
    ld a,(ix+8)
    ld (re_ew),a
    ld a,(ix+6)
    ld (re_eh),a
re_row:
    ld a,(re_eh)
    or a
    jp z,re_done
    dec a
    ld (re_eh),a
    ld a,(re_ey)
    cp 48
    jp nc,re_nextrow
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,(_sg_target)
    add hl,de
    ld a,(re_ex)
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld (re_ptr),hl
    ld a,(re_ey)
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_mask
    add hl,de
    ld (re_mask),hl
    ld a,(re_ew)
    ld (re_i),a
    ld a,(re_ex)
    ld (re_x),a
re_elem:
    ld a,(re_i)
    or a
    jp z,re_nextrow
    dec a
    ld (re_i),a
    ld a,(re_x)
    cp 64
    jp nc,re_nextrow
    and 1
    ld e,a
    ld d,0
    ld hl,(re_mask)
    add hl,de
    ld b,(hl)
    ld hl,(re_ptr)
    ld a,(re_c)
    cp 4
    jp nc,re_clear
    ld a,(hl)
    ld c,a
    ld a,b
    cpl
    and c
    and $3F
    ld c,a
    ld a,(re_col)
    or c
    or b
    ld (hl),a
    jp re_adv
re_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
re_adv:
    ld a,(re_x)
    inc a
    ld (re_x),a
    and 1
    jp nz,re_elem
    ld hl,(re_ptr)
    inc hl
    ld (re_ptr),hl
    jp re_elem
re_nextrow:
    ld a,(re_ey)
    inc a
    ld (re_ey),a
    jp re_row
re_done:
    pop ix
    ret
re_c: db 0
re_col: db 0
re_ex: db 0
re_ey: db 0
re_ew: db 0
re_eh: db 0
re_i: db 0
re_x: db 0
re_ptr: dw 0
re_mask: dw 0
#endasm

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
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de erajada:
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
    static const unsigned char latch[9] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE, 0xFB};
    static const unsigned char mask[9] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08, 0x10};
    static const char chars[9] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z', '2'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 9; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 9; i++)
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
int held_z, held_m;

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
    held_z = held_m = 0;
    if (!control_joystick_mode) {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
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

/* ---------------- o jogo: RACETRACK ----------------
 * RACETRACK (ICL/Sinclair, 1982), na
 * fita Super Programs 7 do ZX81: corrida
 * de carros em pista. Adaptacoes
 * declaradas: pista que rola e curva,
 * rivais para ultrapassar (50 pontos),
 * estrela que da tempo e carga de turbo,
 * oleo que faz girar, fora da pista
 * reduz e danifica, volta por distancia
 * com bonus e mais tempo, tempo por
 * vida, 3 vidas, recorde, tres
 * habilidades e dois jogadores
 * alternando a cada vida perdida.
 * Morto, a distancia da volta permanece. */
#if defined(SG6)
#define COL_PLAYER  1
#define COL_RIVAL   3
#define COL_ROAD    2
#define COL_EDGE    1
#define COL_STAR    1
#define COL_OIL     3
#define COL_WHEEL   3
#elif defined(MONO)
#define COL_PLAYER  1
#define COL_RIVAL   1
#define COL_ROAD    0
#define COL_EDGE    1
#define COL_STAR    1
#define COL_OIL     1
#define COL_WHEEL   1
#else
/* CG6: grama verde, pista azul,
 * jogador amarelo, rivais vermelhos */
#define COL_PLAYER  1
#define COL_RIVAL   3
#define COL_ROAD    2
#define COL_EDGE    3
#define COL_STAR    1
#define COL_OIL     0
#define COL_WHEEL   0
#endif

#define MAXMINI 3

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, safe_up;
int phase_no, kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no, boss_x, boss_y, boss_hp, facing_no, mini_no;
int speed_no, dist_no, scroll_no, center_no;
int charge_no, turbo_no, spin_no, offroad_no;
int oil_x, oil_y, oil_on;
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held, item_kind, item_timer;
static int water_x, water_y, water_no, sting_no;
static unsigned int timer_deadline, scroll_deadline;
static unsigned int steer_deadline, turbo_deadline;
static int mini_x[MAXMINI], mini_y[MAXMINI];
static int mini_state[MAXMINI];
static int p_score[2], p_lives[2];
static int p_level[2], p_boss_hp[2];
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

/* centro da pista por linha: curva suave
 * conforme a rolagem (scroll_no) */
static int road_center(int cy)
{
    static const int off[16] = {
        0, 0, 1, 1, 2, 2, 1, 1,
        0, 0, -1, -1, -2, -2, -1, -1
    };
    return 7 + off[(cy - scroll_no) & 15];
}

static int on_road(int cx, int cy)
{
    int c = road_center(cy);
    if (cx < c - 3) return 0;
    if (cx > c + 3) return 0;
    return 1;
}

static int cell_px(int cx) { return cx * 8; }
static int cell_py(int cy) { return 24 + cy * 12; }

static void sync_score(void)
{
    int i, near_y;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 8500 + level_no;
    time_left = timer_no;
    clues_no = water_no;
    treasure_got = water_no;
    center_no = road_center(9);
    target_x = center_no;
    target_y = 9;
    kills_no = dist_no;
    boss_hp = quota_no - dist_no;
    if (boss_hp < 0) boss_hp = 0;
    mini_no = 0;
    boss_x = -1;
    boss_y = -1;
    near_y = -1;
    for (i = 0; i < MAXMINI; i++)
        if (mini_state[i]) {
            mini_no++;
            if (mini_y[i] > near_y) {
                near_y = mini_y[i];
                boss_x = mini_x[i];
                boss_y = mini_y[i];
            }
        }
    enemy_no = mini_no;
    safe_up = on_road(cell_x, 9);
    if (safe_up)
        for (i = 0; i < MAXMINI; i++)
            if (mini_state[i] && mini_x[i] == cell_x
                && mini_y[i] >= 6 && mini_y[i] <= 9)
                safe_up = 0;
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

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + (int)hi_score * 11;
    int code2 = level_no * 101 + lives * 17
        + timer_no * 7 + cur_player * 1000
        + dist_no * 131 + quota_no * 13
        + speed_no * 7 + charge_no * 1009;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " VEL", speed_no);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PONTOS ", (int)score);
        pair(buf, " RECORDE ", (int)hi_score);
        small_text_at(2, buf, C_TXT);
#endif
    }
    if (code2 != header2_cache) {
        header2_cache = code2;
        buf[0] = 0;
#ifdef SG6
        header_cache = -30000;
        draw_header();
        return;
#else
        pair(buf, "V", level_no);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " D", dist_no);
        pair(buf, "/", quota_no);
        pair(buf, " VEL", speed_no);
        pair(buf, " J", cur_player + 1);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    char buf[40];
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
    buf[0] = 0;
    if (msg_id == 1)
        scat(buf, "BATIDA NO RIVAL!");
    else if (msg_id == 2)
        scat(buf, "OLEO! O KART GIROU");
    else if (msg_id == 3)
        scat(buf, "ULTRAPASSAGEM!");
    else if (msg_id == 4)
        scat(buf, "VOLTA COMPLETA!");
    else if (msg_id == 5)
        scat(buf, "TEMPO ESGOTADO!");
    else if (msg_id == 6)
        scat(buf, "ESTRELA! MAIS TEMPO");
    else if (msg_id == 7)
        scat(buf, "TURBO!");
    else if (msg_id == 8)
        scat(buf, "NOVA VOLTA!");
    else if (msg_id == 9)
        scat(buf, "FORA DA PISTA!");
    else
        scat(buf, "CORRA NA PISTA!");
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void erase_box(int x, int y, int w, int h)
{
    box_log(x, y, w, h, C_BG);
}

static void draw_cell(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    int c = road_center(cy);
    erase_box(x, y, 8, 12);
    if (on_road(cx, cy)) {
        box_log(x, y, 8, 12, COL_ROAD);
        if (cx == c - 3 || cx == c + 3) {
            if (((cy - scroll_no) & 1) == 0)
                box_log(x + (cx == c - 3 ? 0 : 6), y,
                        2, 12, COL_EDGE);
            else
                box_log(x + (cx == c - 3 ? 0 : 6), y,
                        2, 12, COL_STAR);
        }
        if (cx == c && ((cy - scroll_no) & 1) == 0)
            box_log(x + 3, y + 2, 2, 6, COL_STAR);
    } else if (((cx * 7 + cy * 3 + scroll_no) & 7) == 0) {
        /* arvore na grama */
        box_log(x + 3, y + 1, 2, 4, COL_EDGE);
        box_log(x + 1, y + 5, 6, 5, COL_EDGE);
    }
    if (cx == water_x && cy == water_y) {
        /* estrela */
        box_log(x + 3, y + 1, 2, 9, COL_STAR);
        box_log(x + 1, y + 4, 6, 3, COL_STAR);
        box_log(x + 2, y + 8, 4, 2, COL_STAR);
    } else if (oil_on && cx == oil_x && cy == oil_y) {
        box_log(x + 1, y + 4, 6, 5, COL_OIL);
        box_log(x + 2, y + 3, 3, 2, COL_OIL);
    }
}

/* faixa da pista por linha: poucos rects,
 * para a rolagem nao bloquear a entrada */
static void draw_row(int cy)
{
    int y = cell_py(cy);
    int c = road_center(cy);
    box_log(0, y, 128, 12, C_BG);
    box_log((c - 3) * 8, y, 56, 12, COL_ROAD);
    box_log((c - 3) * 8, y, 2, 12,
            ((cy - scroll_no) & 1) ? COL_STAR : COL_EDGE);
    box_log((c + 3) * 8 + 6, y, 2, 12,
            ((cy - scroll_no) & 1) ? COL_STAR : COL_EDGE);
    if (((cy - scroll_no) & 1) == 0)
        box_log(c * 8 + 3, y + 2, 2, 6, COL_STAR);
    if (((cy * 3 + scroll_no) & 7) == 0)
        box_log(8, y + 2, 6, 7, COL_EDGE);
    if (((cy * 5 + scroll_no) & 7) == 3)
        box_log(114, y + 2, 6, 7, COL_EDGE);
}

static void draw_arena(void)
{
    int cy;
    for (cy = 0; cy < 11; cy++)
        draw_row(cy);
    if (water_y >= 0 && water_y < 11)
        draw_cell(water_x, water_y);
    if (oil_on && oil_y >= 0 && oil_y < 11)
        draw_cell(oil_x, oil_y);
}

static void draw_kart_at(int x, int y, unsigned char body)
{
    box_log(x, y + 1, 2, 3, COL_WHEEL);      /* rodas */
    box_log(x + 6, y + 1, 2, 3, COL_WHEEL);
    box_log(x, y + 8, 2, 3, COL_WHEEL);
    box_log(x + 6, y + 8, 2, 3, COL_WHEEL);
    box_log(x + 2, y, 4, 3, body);           /* bico */
    box_log(x + 1, y + 3, 6, 5, body);       /* corpo */
    box_log(x + 3, y + 4, 2, 3, COL_WHEEL);  /* piloto */
    box_log(x + 1, y + 8, 6, 3, body);
    box_log(x + 2, y + 10, 4, 2, COL_EDGE);  /* asa */
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXMINI; i++)
        if (mini_state[i])
            draw_kart_at(cell_px(mini_x[i]),
                         cell_py(mini_y[i]), COL_RIVAL);
    draw_kart_at(player_x, player_y, COL_PLAYER);
    if (turbo_no)
        box_log(player_x + 3, player_y + 12, 2, 3,
                COL_EDGE);
}

static void redraw_around(int cx, int cy)
{
    int dx, dy;
    for (dy = -1; dy <= 1; dy++)
        for (dx = -2; dx <= 2; dx++) {
            int x = cx + dx, y = cy + dy;
            if (x >= 0 && x < 16 && y >= 0 && y < 11)
                draw_cell(x, y);
        }
    draw_entities();
}

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_arena();
    draw_entities();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
    scroll_no = 0;
    /* faixa da pista no rodape da tela */
    box_log(0, 176, 128, 16, C_BG);
    box_log(32, 176, 64, 16, COL_ROAD);
    box_log(32, 176, 2, 16, COL_EDGE);
    box_log(94, 176, 2, 16, COL_EDGE);
    for (i = 0; i < 8; i++)
        box_log(40 + i * 6, 176, 6, 3,
                (i & 1) ? COL_WHEEL : COL_STAR);
    draw_kart_at(cell_px(6), 178, COL_PLAYER);
    draw_kart_at(cell_px(9), 178, COL_RIVAL);
}

static void draw_title(void)
{
    static const char *const ls[8] = {"RACETRACK",
        "ZX81 1982", "SINCLAIR",
        "CORRIDA DE", "KARTS NA",
        "PISTA QUE CURVA", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 8, 2);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "O P DIRECAO", "A ACELERA Z FREIA",
        "M USA TURBO", "ULTRAPASSE OS",
        "RIVAIS SEM BATER", "ESTRELA DA TEMPO",
        "E CARGA DE TURBO", "OLEO FAZ GIRAR",
        "FORA DA PISTA", "DANIFICA O KART",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA CORRIDA", C_ACC);
    buf[0] = 0;
    pair(buf, "V", level_no);
    pair(buf, " VOLTAS ", cross_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "PONTOS ", (int)score);
        pair(buf, " RECORDE ", (int)hi_score);
    }
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (score >= 1200)
        scat(buf, "CAMPEAO DA PISTA!");
    else if (score >= 500)
        scat(buf, "PILOTO VALENTE");
    else
        scat(buf, "A PISTA VENCEU");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void start_race(int fresh_lap)
{
    int i;
    phase_no = 1;
    quota_no = 28 + level_no * 4 + skill_mode * 2;
    if (fresh_lap)
        dist_no = 0;
    if (dist_no > quota_no) dist_no = quota_no;
    if (dist_no < 0) dist_no = 0;
    timer_no = 60 - skill_mode * 5;
    timer_deadline = ticks + 368U;
    scroll_deadline = ticks + 500U;
    steer_deadline = ticks;
    turbo_deadline = ticks;
    speed_no = 2;
    turbo_no = 0;
    spin_no = 0;
    offroad_no = 0;
    sting_no = 0;
    prev_held = 0;
    cell_y = 9;
    cell_x = road_center(9);
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    facing_no = 0;
    for (i = 0; i < MAXMINI; i++)
        mini_state[i] = 0;
    water_x = -1;
    water_y = -1;
    oil_on = 0;
    oil_x = -1;
    oil_y = -1;
    item_kind = 0;
    item_timer = 8;
    msg_id = 0;
    game_state = 2;
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(19820 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    water_no = 0;
    charge_no = 1;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_level[0] = 1; p_level[1] = 1;
    p_boss_hp[0] = 0; p_boss_hp[1] = 0;
    scroll_no = 0;
    start_race(1);
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_boss_hp[cur_player] = dist_no;
}

static void load_player(int p)
{
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    dist_no = p_boss_hp[p];
    start_race(p_boss_hp[p] == 0);
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    save_player();
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(int reason)
{
    lives--;
    deaths++;
    save_player();
    game_state = 4;
    death_timer = 24;
    erase_box(player_x, player_y, 8, 12);
    box_log(player_x, player_y + 2, 8, 2, COL_RIVAL);
    box_log(player_x, player_y + 7, 8, 2, COL_RIVAL);
    set_msg(reason);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static void after_death(void)
{
    int other = 1 - cur_player;
    if (players_mode == 2 && p_lives[other] > 0)
        load_player(other);
    else if (lives > 0)
        start_race(0);
    else
        game_over();
}

static void lap_done(void)
{
    cross_no++;
    score += 200 + timer_no;
    level_no++;
    dist_no = 0;
    quota_no = 28 + level_no * 4 + skill_mode * 2;
    timer_no += 25;
    set_msg(4);
    tone_set(90, 9, 8);
    sync_score();
    header_cache = -30000;
    header2_cache = -30000;
    draw_header();
}

static void spawn_rival(void)
{
    int i, active = 0, limit, cx;
    limit = skill_mode;
    if (level_no > 2) limit++;
    if (limit > MAXMINI) limit = MAXMINI;
    for (i = 0; i < MAXMINI; i++)
        if (mini_state[i]) active++;
    if (active >= limit) return;
    cx = road_center(0) - 2 + (int)(rnd() % 5U);
    for (i = 0; i < MAXMINI; i++)
        if (mini_state[i] && mini_y[i] < 3
            && mini_x[i] == cx)
            return;
    for (i = 0; i < MAXMINI; i++) {
        if (mini_state[i]) continue;
        mini_x[i] = cx;
        mini_y[i] = 0;
        mini_state[i] = 1;
        return;
    }
}

static void spawn_item(void)
{
    int cx = road_center(0) - 2 + (int)(rnd() % 5U);
    if (item_kind == 0) {
        water_x = cx;
        water_y = 0;
    } else {
        oil_x = cx;
        oil_y = 0;
        oil_on = 1;
    }
    item_kind = 1 - item_kind;
}

static int check_hits(void)
{
    int i;
    for (i = 0; i < MAXMINI; i++)
        if (mini_state[i] && mini_x[i] == cell_x
            && mini_y[i] == cell_y) {
            die(1);
            return 1;
        }
    if (cell_x == water_x && cell_y == water_y) {
        water_no++;
        score += 20;
        timer_no += 8;
        charge_no++;
        water_x = -1;
        water_y = -1;
        set_msg(6);
        tone_set(128, 9, 5);
        header_cache = -30000;
        header2_cache = -30000;
        draw_header();
    }
    if (oil_on && cell_x == oil_x && cell_y == oil_y) {
        oil_on = 0;
        oil_x = -1;
        oil_y = -1;
        spin_no = 3;
        speed_no = 1;
        turbo_no = 0;
        set_msg(2);
        tone_set(340, 9, 6);
        header2_cache = -30000;
        draw_header();
    }
    return 0;
}

static void scroll_step(void)
{
    int i, interval;
    scroll_no++;
    dist_no++;
    /* rola a arena na VRAM (ldir reverso):
     * redesenhar tudo bloquearia a entrada */
#ifdef SG6
#asm
    ld hl,0x8000+64+351
    ld de,0x8000+96+351
    ld bc,352
    lddr
#endasm
#else
#asm
    ld hl,0x8000+768+4223
    ld de,0x8000+1152+4223
    ld bc,4224
    lddr
#endasm
#endif
    if (spin_no > 0) spin_no--;
    /* rivais e itens descem em relacao ao jogador */
    for (i = 0; i < MAXMINI; i++) {
        if (!mini_state[i]) continue;
        mini_y[i]++;
        if (mini_y[i] > 10) {
            mini_state[i] = 0;
            hits_no++;
            score += 50;
            set_msg(3);
            tone_set(170, 8, 3);
        } else if ((rnd() & 7U) == 0) {
            int nx = mini_x[i]
                + ((rnd() & 1U) ? 1 : -1);
            if (on_road(nx, mini_y[i]))
                mini_x[i] = nx;
        }
    }
    if (water_y >= 0) {
        water_y++;
        if (water_y > 10) {
            water_x = -1;
            water_y = -1;
        }
    }
    if (oil_on) {
        oil_y++;
        if (oil_y > 10) {
            oil_on = 0;
            oil_x = -1;
            oil_y = -1;
        }
    }
    if ((scroll_no % 4) == 0)
        spawn_rival();
    item_timer--;
    if (item_timer <= 0) {
        spawn_item();
        item_timer = 11;
    }
    draw_row(0);
    draw_row(10);
    draw_row(11);
    if (water_y >= 0 && water_y < 11)
        draw_cell(water_x, water_y);
    if (oil_on && oil_y >= 0 && oil_y < 11)
        draw_cell(oil_x, oil_y);
    draw_entities();
    if (check_hits())
        return;
    if (!on_road(cell_x, 9)) {
        offroad_no++;
        sting_no = offroad_no;
        if (speed_no > 1) speed_no = 1;
        turbo_no = 0;
        set_msg(9);
        tone_set(500, 7, 3);
        if (offroad_no >= 6) {
            die(9);
            return;
        }
    } else
        offroad_no = 0;
    if (dist_no >= quota_no)
        lap_done();
    interval = 460 - speed_no * 42 - skill_mode * 12;
    if (interval < 190) interval = 190;
    scroll_deadline = ticks + (unsigned int)interval;
    sync_score();
    header2_cache = -30000;
    draw_header();
}

static void steer(int dcx)
{
    int nx;
    if (spin_no > 0) dcx = -dcx;
    facing_no = dcx > 0 ? 0 : 1;
    nx = cell_x + dcx;
    if (nx < 0 || nx > 15) {
        tone_set(500, 7, 2);
        return;
    }
    cell_x = nx;
    player_x = cell_px(cell_x);
    shots_no++;
    tone_set(170, 5, 1);
    redraw_around(cell_x, cell_y);
    if (check_hits())
        return;
    sync_score();
}

static void play_frame(int input)
{
    int held, edge;
    held = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) held |= 1;
        if (input & MOVE_RIGHT) held |= 2;
        if (input & MOVE_UP) held |= 4;
        if (input & MOVE_DOWN) held |= 8;
        if (input_fire_joy) held |= 16;
    } else {
        if (held_o) held |= 1;
        if (held_p) held |= 2;
        if (held_a) held |= 4;
        if (held_z) held |= 8;
        if (held_m) held |= 16;
    }
    edge = held & ~prev_held;
    prev_held = held;
    if (edge & 1) {
        steer(-1);
        steer_deadline = ticks + 190U;
    } else if (edge & 2) {
        steer(1);
        steer_deadline = ticks + 190U;
    } else if ((held & 3) != 0
               && (int)(ticks - steer_deadline) >= 0) {
        steer((held & 1) ? -1 : 1);
        steer_deadline = ticks + 190U;
    }
    if (game_state != 2)
        return;
    if (edge & 4) {
        if (speed_no < 5) speed_no++;
        shots_no++;
        tone_set(128, 6, 2);
        header2_cache = -30000;
        draw_header();
    } else if (edge & 8) {
        if (speed_no > 0) speed_no--;
        shots_no++;
        tone_set(500, 6, 2);
        header2_cache = -30000;
        draw_header();
    } else if (edge & 16) {
        shots_no++;
        if (charge_no > 0 && !turbo_no) {
            charge_no--;
            turbo_no = 1;
            speed_no = 6;
            turbo_deadline = ticks + 1100U;
            set_msg(7);
            tone_set(90, 9, 6);
            redraw_around(cell_x, cell_y);
            header2_cache = -30000;
            draw_header();
        }
    }
    if (turbo_no && (int)(ticks - turbo_deadline) >= 0) {
        turbo_no = 0;
        speed_no = 3;
        redraw_around(cell_x, cell_y);
        header2_cache = -30000;
        draw_header();
    }
    if (speed_no > 0
        && (int)(ticks - scroll_deadline) >= 0) {
        scroll_step();
        if (game_state != 2)
            return;
    }
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no--;
        timer_deadline += 368U;
        if (timer_no <= 0) {
            timer_no = 0;
            die(5);
            return;
        }
        header2_cache = -30000;
        draw_header();
    }
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            if (noise_on) {
                ay_noise(16, 0);
                noise_on = 0;
            }
        }
    }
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
    round_no = 8501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 50;
    phase_no = 1;
    kills_no = 0;
    quota_no = 36;
    boss_hp = 36;
    boss_x = -1;
    boss_y = -1;
    cell_x = 7;
    cell_y = 9;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    water_x = -1;
    water_y = -1;
    speed_no = 2;
    charge_no = 1;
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
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
                draw_title_status();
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
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                play_frame(input);
        } else if (game_state == 4) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                death_timer--;
                if (tone_timer > 0) {
                    tone_timer--;
                    if (tone_timer == 0) {
                        ay_tone(0, 0, 0);
                        if (noise_on) {
                            ay_noise(16, 0);
                            noise_on = 0;
                        }
                    }
                }
                if (death_timer <= 0)
                    after_death();
            }
        }
        frame_wait();
    }
    return 0;
}
