/*
 * PYRAMID ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era The
 * First Berserker: Khazan (Nexon/Neople,
 * 2025, PS5/Xbox Series/Windows), sem
 * edicao ZX81. O substituto e PYRAMID
 * (J.K. Greye Software, 1981), confirmado
 * para o ZX81 16K no Gamestape 2 com
 * Starfighter e Artist: mover a piramide
 * de nove camadas de A para B via C, uma
 * peca por vez, minimo de 511 movimentos.
 * Slug "pyramid" ausente dos 340 titulos
 * do repositorio e reservado na
 * sequencia 86. Recriacao original do
 * quebra-cabeca classico de dominio
 * publico, sem ROM, codigo ou arte
 * copiados; pecas de 3 a 9 (padrao 9),
 * cursor, desfazer o ultimo movimento,
 * reiniciar, cronometro, pontos, recorde
 * e dois jogadores alternando a cada
 * piramide concluida sao adaptacoes
 * declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 86, conjunto ZX 81 - MC 1000.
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
/* CG6: espaco azul, nave amarela,
 * cruzador vermelho, asteroides verdes */
#define C_BG      2
#define C_TXT     1
#define C_ACC     0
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
    ld      (hl), 0xAA  /* espaco azul CG6 */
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
    /* A B C H M T U R 2 9 espaco ENTER */
    static const unsigned char latch[12] =
        {0xFD, 0xFB, 0xF7, 0xFE, 0xDF, 0xEF,
         0xDF, 0xFB, 0xFB, 0xFD, 0xEF, 0xF7};
    static const unsigned char mask[12] =
        {0x01, 0x01, 0x01, 0x02, 0x02, 0x04,
         0x04, 0x04, 0x10, 0x20, 0x08, 0x08};
    static const char chars[12] =
        {'A', 'B', 'C', 'H', 'M', 'T',
         'U', 'R', '2', '9', '\\', '['};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 12; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 12; i++)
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

/* ---------------- o jogo: PYRAMID ----------------
 * PYRAMID (J.K. Greye Software, 1981),
 * ZX81 16K, Gamestape 2: mover a
 * piramide de nove camadas do pino A
 * para o B usando o C, uma peca por vez,
 * nunca maior sobre menor, minimo de
 * 511 movimentos. Adaptacoes declaradas:
 * pecas de 3 a 9 (padrao 9, tecla A no
 * titulo gira), cursor com O/P ou
 * joystick, M/fogo pega e solta, A/B/C
 * escolhem o pino direto, U desfaz o
 * ultimo movimento, R reinicia,
 * cronometro, pontos pelo minimo e pelo
 * tempo, recorde e dois jogadores
 * alternando a cada piramide concluida,
 * com uma peca a mais por rodada. */
#if defined(SG6)
#define COL_DISC0 0
#define COL_DISC1 1
#define COL_DISC2 3
#define COL_PEG   2
#elif defined(MONO)
#define COL_DISC0 0
#define COL_DISC1 0
#define COL_DISC2 0
#define COL_PEG   0
#else
#define COL_DISC0 0
#define COL_DISC1 1
#define COL_DISC2 3
#define COL_PEG   1
#endif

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
int discs_no, moves_no, par_no, cursor_peg;
int selected_peg, held_disc, wins_no, bad_no;
int undo_no, peg_height[3], peg_disc[3][9];
static int header_cache, header2_cache, msg_cache;
static int tone_timer, noise_on;
static int prev_held, last_from, last_to, last_disc;
static int p_score[2], p_wins[2];
static unsigned int timer_deadline;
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

static int peg_cx(int p) { return 21 + p * 43; }

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 8600 + discs_no;
    level_no = discs_no;
    lives = 3;
    time_left = timer_no;
    quota_no = par_no;
    kills_no = moves_no;
    cross_no = wins_no;
    hits_no = wins_no;
    shots_no = moves_no;
    cell_x = cursor_peg;
    cell_y = selected_peg;
    target_x = peg_height[0];
    target_y = peg_height[1];
    boss_hp = peg_height[2];
    enemy_no = held_disc;
    safe_up = selected_peg >= 0 ? 1 : 0;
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
    int code2 = discs_no * 100003 + moves_no * 101
        + timer_no * 7 + cur_player * 1000
        + par_no * 13;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " M", moves_no);
        pair(buf, "/", par_no);
        pair(buf, " T", timer_no);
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
        pair(buf, "PECAS ", discs_no);
        pair(buf, " MOV ", moves_no);
        pair(buf, "/", par_no);
        pair(buf, " TEMPO ", timer_no);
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
        scat(buf, "PECA PEGADA!");
    else if (msg_id == 2)
        scat(buf, "MOVIMENTO FEITO!");
    else if (msg_id == 3)
        scat(buf, "MAIOR SOBRE MENOR NAO!");
    else if (msg_id == 4)
        scat(buf, "PINO VAZIO!");
    else if (msg_id == 5)
        scat(buf, "DESFEITO!");
    else if (msg_id == 6)
        scat(buf, "REINICIADO!");
    else if (msg_id == 7)
        scat(buf, "PIRAMIDE COMPLETA!");
    else if (msg_id == 8)
        scat(buf, "NADA A DESFAZER!");
    else
        scat(buf, "MOVA A PIRAMIDE A P B!");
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

static unsigned char disc_color(int size)
{
    int m = size % 3;
    if (m == 0) return COL_DISC0;
    if (m == 1) return COL_DISC1;
    return COL_DISC2;
}

static void draw_disc_at(int cx, int y, int size)
{
    int w = 8 + size * 3;
    box_log(cx - w / 2, y, w, 8, disc_color(size));
    box_log(cx - w / 2 + 1, y + 1, w - 2, 2, C_BG);
    box_log(cx - 1, y, 2, 8, C_BG);
}

static void draw_field(void)
{
    int p, i, cx;
    char lab[2];
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    /* base e pinos */
    box_log(2, 158, 124, 4, COL_PEG);
    for (p = 0; p < 3; p++) {
        cx = peg_cx(p);
        box_log(cx - 1, 52, 2, 106, COL_PEG);
        lab[0] = (char)('A' + p);
        lab[1] = 0;
#ifdef SG6
        mini_text((cx >> 1) - 1, 41, lab, C_TXT);
#else
        draw_text_xy(cx - 4, 166, lab, C_TXT, 2);
#endif
        for (i = 0; i < peg_height[p]; i++)
            draw_disc_at(cx, 150 - i * 10,
                         peg_disc[p][i]);
    }
    /* cursor sobre o pino escolhido */
    cx = peg_cx(cursor_peg);
    box_log(cx - 5, 30, 10, 3, C_ACC);
    box_log(cx - 3, 33, 6, 3, C_ACC);
    box_log(cx - 1, 36, 2, 4, C_ACC);
    if (held_disc > 0)
        draw_disc_at(peg_cx(selected_peg), 40, held_disc);
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    /* piramide na faixa livre abaixo do painel */
    box_log(36, 190, 56, 2, COL_PEG);
    box_log(42, 186, 44, 4, COL_DISC2);
    box_log(48, 182, 32, 4, COL_DISC1);
    box_log(54, 178, 20, 4, COL_DISC0);
}

static void draw_title(void)
{
    static const char *const ls[8] = {"PYRAMID",
        "ZX81 1981", "JK GREYE",
        "MOVA A", "PIRAMIDE",
        "DE A PARA B", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 8, 2);
    buf[0] = 0;
    pair(buf, "PECAS ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "PECAS ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "O P CURSOR", "M PEGA E SOLTA",
        "A B C PINO DIRETO",
        "UMA PECA POR VEZ",
        "MAIOR SOBRE", "MENOR NAO PODE",
        "U DESFAZ R REINICIA",
        "MINIMO 2 ELEV N-1",
        "JOY ESQ DIR FOGO",
        "SOBE DESFAZ", "DESCE REINICIA"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_win(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "PIRAMIDE COMPLETA!", C_ACC);
    buf[0] = 0;
    pair(buf, "PECAS ", discs_no);
    pair(buf, " MOV ", moves_no);
    pair(buf, "/", par_no);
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
    if (moves_no <= par_no)
        scat(buf, "MINIMO PERFEITO!");
    else if (moves_no <= par_no + discs_no)
        scat(buf, "QUASE PERFEITO!");
    else
        scat(buf, "PIRAMIDE MOVIDA!");
    panel_line(7, buf, C_ACC);
    panel_line(9, "M CONTINUA", C_TXT);
    panel_line(10, "T TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void setup_round(void)
{
    int i, p;
    discs_no = skill_mode;
    par_no = (1 << discs_no) - 1;
    moves_no = 0;
    timer_no = 0;
    cursor_peg = 0;
    selected_peg = -1;
    held_disc = 0;
    last_from = -1;
    last_to = -1;
    last_disc = 0;
    prev_held = 31; /* ignora a tecla que comecou */
    for (p = 0; p < 3; p++)
        peg_height[p] = 0;
    for (i = 0; i < discs_no; i++)
        peg_disc[0][i] = discs_no - i;
    peg_height[0] = discs_no;
    timer_deadline = ticks + 368U;
    msg_id = 0;
    game_state = 2;
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(19810 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    wins_no = 0;
    bad_no = 0;
    undo_no = 0;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_wins[0] = 0; p_wins[1] = 0;
    setup_round();
    sfx_flag();
}

static void win_round(void)
{
    int gain, extra;
    wins_no++;
    p_wins[cur_player]++;
    gain = discs_no * 100;
    extra = moves_no - par_no;
    if (extra > 0)
        gain -= extra * 10;
    gain -= timer_no;
    if (gain < 100) gain = 100;
    score += (unsigned int)gain;
    p_score[cur_player] = (int)score;
    end_reason = 1;
    game_state = 5;
    msg_id = 7;
    sync_score();
    draw_win();
    sfx_fanfare();
}

static void choose_peg(int p)
{
    int top;
    cursor_peg = p;
    if (selected_peg < 0) {
        if (peg_height[p] <= 0) {
            bad_no++;
            draw_field();
            set_msg(4);
            tone_set(500, 8, 4);
            sync_score();
            return;
        }
        selected_peg = p;
        held_disc = peg_disc[p][peg_height[p] - 1];
        peg_height[p]--;
        shots_no++;
        draw_field();
        set_msg(1);
        tone_set(170, 8, 3);
        sync_score();
        return;
    }
    if (p == selected_peg) {
        /* devolve ao mesmo pino */
        peg_disc[p][peg_height[p]] = held_disc;
        peg_height[p]++;
        selected_peg = -1;
        held_disc = 0;
        draw_field();
        set_msg(2);
        tone_set(260, 8, 3);
        sync_score();
        return;
    }
    top = peg_height[p] > 0
        ? peg_disc[p][peg_height[p] - 1] : 99;
    if (held_disc > top) {
        bad_no++;
        draw_field();
        set_msg(3);
        tone_set(500, 9, 5);
        sync_score();
        return;
    }
    last_from = selected_peg;
    last_to = p;
    last_disc = held_disc;
    peg_disc[p][peg_height[p]] = held_disc;
    peg_height[p]++;
    selected_peg = -1;
    held_disc = 0;
    moves_no++;
    shots_no++;
    draw_field();
    set_msg(2);
    tone_set(128, 8, 3);
    sync_score();
    if (peg_height[1] == discs_no
        || peg_height[2] == discs_no) {
        /* original: destino e o pino B;
         * C completo tambem conclui */
        win_round();
    }
}

static void undo_move(void)
{
    int d;
    if (selected_peg >= 0 || last_from < 0) {
        bad_no++;
        set_msg(8);
        tone_set(500, 8, 4);
        return;
    }
    d = peg_disc[last_to][peg_height[last_to] - 1];
    if (d != last_disc) {
        set_msg(8);
        return;
    }
    peg_height[last_to]--;
    peg_disc[last_from][peg_height[last_from]] = d;
    peg_height[last_from]++;
    if (moves_no > 0) moves_no--;
    undo_no++;
    cursor_peg = last_from;
    last_from = -1;
    last_to = -1;
    draw_field();
    set_msg(5);
    tone_set(340, 8, 3);
    sync_score();
}

static void restart_round(void)
{
    setup_round();
    set_msg(6);
    tone_set(260, 8, 4);
}

static void continue_next(void)
{
    if (players_mode == 2) {
        p_score[cur_player] = (int)score;
        cur_player = 1 - cur_player;
        score = (unsigned int)p_score[cur_player];
    }
    if (skill_mode < 9)
        skill_mode++;
    setup_round();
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
        if (held_m) held |= 16;
    }
    edge = held & ~prev_held;
    prev_held = held;
    if (edge & 1) {
        if (cursor_peg > 0) cursor_peg--;
        draw_field();
        tone_set(220, 6, 2);
    } else if (edge & 2) {
        if (cursor_peg < 2) cursor_peg++;
        draw_field();
        tone_set(220, 6, 2);
    } else if (edge & 4) {
        if (control_joystick_mode)
            undo_move();
    } else if (edge & 8) {
        if (control_joystick_mode)
            restart_round();
    } else if (edge & 16) {
        choose_peg(cursor_peg);
    }
    if (game_state != 2)
        return;
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no++;
        timer_deadline += 368U;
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
    round_no = 8609;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 9;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    discs_no = 9;
    level_no = 9;
    par_no = 511;
    timer_no = 0;
    cursor_peg = 0;
    selected_peg = -1;
    peg_height[0] = 9;
    peg_height[1] = 0;
    peg_height[2] = 0;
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
                if (skill_mode > 9) skill_mode = 3;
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
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 5) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                continue_next();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (!control_joystick_mode
                       && ev_char == 'A')
                choose_peg(0);
            else if (!control_joystick_mode
                       && ev_char == 'B')
                choose_peg(1);
            else if (!control_joystick_mode
                       && ev_char == 'C')
                choose_peg(2);
            else if (!control_joystick_mode
                       && ev_char == 'U')
                undo_move();
            else if (!control_joystick_mode
                       && ev_char == 'R')
                restart_round();
            else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
