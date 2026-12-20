/*
 * INHERITANCE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Civilization VII (Firaxis/2K, 2025),
 * sem edicao ZX81 (plataformas modernas;
 * o Civilization de 1K type-in do ZX81
 * ja foi convertido na sequencia 59).
 * O substituto e INHERITANCE (Simon W.
 * Hessel, Hessel Software, 1981/82),
 * confirmado para o ZX81 16K (anuncio na
 * Sinclair User e lista de jogos ZX81) e
 * ainda nao convertido: slug
 * "inheritance" ausente dos 332 titulos
 * do repositorio e reservado na
 * sequencia 84. Descricao publica: em
 * duas partes, transformar 10000 em
 * 100000 em 26 semanas na bolsa e na
 * bolsa de metais, com cassino e
 * corridas, para herdar a mansao e a
 * fabrica de refrigerantes e achar a
 * formula secreta entre incendios,
 * greves e fraudes. Recriacao original,
 * sem ROM, codigo ou arte copiados;
 * ativos, precos, lotes, pistas, mapa
 * da mansao e metas por habilidade sao
 * adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 84, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, desenho incremental,
 * Q=baixo do joystick 1, quem comeca
 * escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E, SG6 -DSG6 $60
 * (A/S global, placar em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de comparacoes
 * booleanas.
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
/* CG6: fundo azul, nave/laser amarelos,
 * inimigos vermelhos, solo verde */
#define C_BG      2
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

/* ---------------- o jogo: INHERITANCE ----------------
 * INHERITANCE (Hessel, 1981/82), ZX81:
 * parte 1, transformar 10000 em 100000
 * em 26 semanas (bolsa, metais, cassino,
 * corridas); parte 2, mansao e fabrica
 * de refrigerantes: achar a formula
 * secreta entre incendios, greves e
 * fraudes. Adaptacoes declaradas:
 * 4 ativos (ACOES, OURO, PRATA, COBRE),
 * compra/venda de metade da posicao,
 * precos com ciclo de mercado, meta por
 * habilidade (60000/100000/150000),
 * 3 pistas na mansao antes da formula,
 * eventos a cada 40 passos e limite de
 * 300 passos na parte 2. */
#if defined(SG6)
#define COL_HOUSE   1
#define COL_COIN    3
#define COL_WALL    2
#define COL_CLUE    1
#define COL_FORM    3
#define COL_OFFICE  0
#define COL_BAR     3
#elif defined(MONO)
#define COL_HOUSE   1
#define COL_COIN    1
#define COL_WALL    1
#define COL_CLUE    1
#define COL_FORM    1
#define COL_OFFICE  1
#define COL_BAR     1
#else
#define COL_HOUSE   1
#define COL_COIN    3
#define COL_WALL    0
#define COL_CLUE    1
#define COL_FORM    3
#define COL_OFFICE  0
#define COL_BAR     3
#endif

#define NASSET 4
#define NROW   7

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int players_mode, cur_player;
int timer_no, cross_no, safe_up;
int phase_no, kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no;
int cursor_no, week_no, cash_k, worth_k;
int units_total, moves_no, trades_no;
static int header_cache, header2_cache, msg_cache;
static int prev_held, tone_timer, noise_on;
static int price[NASSET];
static int units[NASSET];
static long cash_l, worth_l, target_l;
static unsigned int rng_state;
static const char *const asset_name[NASSET] =
    {"ACOES", "OURO", "PRATA", "COBRE"};
static const int asset_start[NASSET] = {40, 120, 25, 8};
static const int pct_cycle[5] = {60, -25, 90, 20, -10};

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

static void erase_box(int x, int y, int w, int h)
{
    box_log(x, y, w, h, C_BG);
}

static long calc_worth(void)
{
    long w = cash_l;
    int i;
    for (i = 0; i < NASSET; i++)
        w += (long)units[i] * (long)price[i];
    return w;
}

static void sync_score(void)
{
    int i;
    worth_l = calc_worth();
    cash_k = (int)(cash_l / 1000L);
    worth_k = (int)(worth_l / 1000L);
    score = (unsigned int)(worth_l / 100L);
    if (score > 9999) score = 9999;
    if (score > hi_score)
        hi_score = score;
    round_no = week_no;
    level_no = phase_no;
    lives = 1;
    player_x = cursor_no;
    player_y = week_no;
    if (phase_no == 1)
        time_left = 27 - week_no;
    else
        time_left = 300 - moves_no;
    timer_no = time_left;
    quota_no = (int)(target_l / 1000L);
    kills_no = trades_no;
    enemy_no = 0;
    units_total = 0;
    for (i = 0; i < NASSET; i++) {
        units_total += units[i];
        if (units[i] > 0) enemy_no++;
    }
    target_x = (cursor_no < NASSET)
        ? price[cursor_no] : 0;
    safe_up = (worth_l >= target_l) ? 1 : 0;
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
    int code = worth_k * 3 + cash_k * 11 + week_no;
    int code2 = phase_no * 1000
        + clues_no * 17 + treasure_got * 1009
        + time_left * 7 + quota_no;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "V", worth_k);
        pair(buf, "K C", cash_k);
        pair(buf, "K S", week_no);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "VALOR ", worth_k);
        pair(buf, "K CAIXA ", cash_k);
        pair(buf, "K META ", quota_no);
        scat(buf, "K");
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
        if (phase_no == 1) {
            pair(buf, "SEMANA ", week_no);
            pair(buf, "/26 RESTAM ", time_left - 1);
        } else {
            pair(buf, "MANSAO PISTAS ", clues_no);
            pair(buf, "/3 FORMULA ", treasure_got);
            pair(buf, " PASSOS ", time_left);
        }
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
        scat(buf, "COMPRA FEITA!");
    else if (msg_id == 2)
        scat(buf, "VENDA FEITA!");
    else if (msg_id == 3)
        scat(buf, "CASSINO: GANHOU!");
    else if (msg_id == 4)
        scat(buf, "CASSINO: PERDEU");
    else if (msg_id == 5)
        scat(buf, "CORRIDA: GANHOU!");
    else if (msg_id == 6)
        scat(buf, "CORRIDA: PERDEU");
    else if (msg_id == 7)
        scat(buf, "SEMANA NOVA NO MERCADO");
    else if (msg_id == 8)
        scat(buf, "META! HERDOU A MANSAO!");
    else if (msg_id == 9)
        scat(buf, "PISTA DA FORMULA!");
    else if (msg_id == 10)
        scat(buf, "FORMULA SECRETA!");
    else if (msg_id == 11)
        scat(buf, "FALTAM PISTAS");
    else if (msg_id == 12)
        scat(buf, "INCENDIO NA FABRICA!");
    else if (msg_id == 13)
        scat(buf, "GREVE NA FABRICA!");
    else if (msg_id == 14)
        scat(buf, "FRAUDE NO CAIXA!");
    else if (msg_id == 15)
        scat(buf, "SEM CAIXA PARA APOSTA");
    else if (msg_id == 16)
        scat(buf, "VOLTE AO ESCRITORIO");
    else if (phase_no == 1)
        scat(buf, "P COMPRA O VENDE M ACAO");
    else
        scat(buf, "ACHE PISTAS E A FORMULA");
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

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

/* ---------- parte 1: mercado ---------- */

static int row_y(int row)
{
#ifdef SG6
    return 6 + row * 5;
#else
    return 28 + row * 20;
#endif
}

static void draw_row(int row)
{
    char buf[48];
    int y = row_y(row);
    int barw;
    buf[0] = 0;
    if (row == cursor_no)
        scat(buf, ">");
    else
        scat(buf, " ");
    if (row < NASSET) {
        scat(buf, asset_name[row]);
        pair(buf, " ", price[row]);
        pair(buf, " U", units[row]);
    } else if (row == 4)
        scat(buf, "CASSINO 500");
    else if (row == 5)
        scat(buf, "CORRIDAS 500");
    else
        scat(buf, "AVANCAR SEMANA");
#ifdef SG6
    rect_el(0, y, 64, 3, C_BG);
    mini_text(2, y, buf,
              row == cursor_no ? C_ACC : C_TXT);
    if (row < NASSET) {
        barw = price[row] / 12;
        if (barw > 24) barw = 24;
        if (barw > 0)
            rect_el(38, y + 3, barw, 1, COL_BAR);
    }
#else
    rect(0, y, 128, 18, C_BG);
    draw_text_xy(4, y + 2, buf,
                 row == cursor_no ? C_ACC : C_TXT, 1);
    if (row < NASSET) {
        barw = price[row] / 3;
        if (barw > 110) barw = 110;
        if (barw > 0)
            rect(6, y + 11, barw, 4, COL_BAR);
    }
#endif
}

static void draw_market(void)
{
    int i;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    for (i = 0; i < NROW; i++)
        draw_row(i);
    sync_score();
    draw_header();
    draw_msg();
}

/* ---------- parte 2: mansao ---------- */

static int is_wall(int cx, int cy)
{
    if (cx <= 0 || cx >= 15 || cy <= 0 || cy >= 11)
        return 1;
    if (cx == 4 && cy >= 2 && cy <= 8 && cy != 5)
        return 1;
    if (cx == 11 && cy >= 3 && cy <= 9 && cy != 6)
        return 1;
    if (cy == 6 && cx >= 6 && cx <= 9 && cx != 8)
        return 1;
    if (cy == 3 && cx >= 6 && cx <= 8)
        return 1;
    if (cy == 9 && cx >= 6 && cx <= 7)
        return 1;
    return 0;
}

static int cell_px(int cx) { return cx * 8; }
static int cell_py(int cy) { return 24 + cy * 12; }

static int clue_at(int cx, int cy)
{
    if (cx == 1 && cy == 1) return 1;
    if (cx == 8 && cy == 5) return 2;
    if (cx == 14 && cy == 10) return 3;
    return 0;
}
static int clue_got[4];

static void draw_cell(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    int cl = clue_at(cx, cy);
    erase_box(x, y, 8, 12);
    if (is_wall(cx, cy)) {
        box_log(x, y + 1, 8, 10, COL_WALL);
        box_log(x + 2, y + 4, 4, 3, C_BG);
    } else if (cx == 14 && cy == 1 && !treasure_got) {
        box_log(x + 3, y + 1, 2, 3, COL_FORM);
        box_log(x + 2, y + 4, 4, 6, COL_FORM);
        box_log(x + 3, y + 6, 2, 2, COL_CLUE);
    } else if (cl && !clue_got[cl]) {
        box_log(x + 2, y + 3, 4, 5, COL_CLUE);
        box_log(x + 3, y + 5, 2, 1, COL_FORM);
    } else if (cx == 1 && cy == 10) {
        box_log(x, y + 7, 8, 3, COL_OFFICE);
        box_log(x + 2, y + 3, 4, 4, COL_COIN);
    }
}

static void draw_player_at(int x, int y)
{
    box_log(x + 3, y + 1, 3, 3, COL_CLUE);
    box_log(x + 2, y + 4, 5, 4, COL_HOUSE);
    box_log(x + 1, y + 8, 3, 3, COL_HOUSE);
    box_log(x + 5, y + 8, 3, 3, COL_HOUSE);
    box_log(x + 6, y + 4, 2, 5, COL_COIN);
}

static void draw_manor(void)
{
    int cx, cy;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    for (cy = 0; cy < 12; cy++)
        for (cx = 0; cx < 16; cx++)
            draw_cell(cx, cy);
    draw_player_at(cell_px(cell_x), cell_py(cell_y));
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    /* mansao com telhado e moedas */
    box_log(34, 128, 60, 8, COL_COIN);
    box_log(42, 120, 44, 8, COL_COIN);
    box_log(40, 136, 48, 34, COL_HOUSE);
    box_log(46, 144, 8, 10, C_BG);
    box_log(74, 144, 8, 10, C_BG);
    box_log(60, 150, 8, 20, COL_OFFICE);
    box_log(14, 158, 8, 8, COL_COIN);
    box_log(106, 158, 8, 8, COL_COIN);
    box_log(20, 146, 6, 6, COL_COIN);
    box_log(102, 146, 6, 6, COL_COIN);
}

static void draw_title(void)
{
    static const char *const ls[8] = {"INHERITANCE",
        "ZX81 1982", "HESSEL",
        "VIRE 100000", "EM 26 SEMANAS",
        "HERDE A MANSAO", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
#ifndef SG6
    draw_scene();
#endif
    panel_lines(ls, 8, 2);
    buf[0] = 0;
    pair(buf, "N", skill_mode);
    pair(buf, " META ", (int)(target_l / 1000L));
    scat(buf, "K");
    panel_line(10, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "N", skill_mode);
    pair(buf, " META ", (int)(target_l / 1000L));
    scat(buf, "K");
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "A Z ESCOLHE LINHA", "P COMPRA METADE",
        "O VENDE METADE", "M CASSINO/CORRIDA",
        "E AVANCA SEMANA", "META EM 26 SEM",
        "HERDA MANSAO E", "FABRICA: ACHE 3",
        "PISTAS E FORMULA", "VOLTE AO OFICIO",
        "M PRODUZ E VENCE"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
#ifndef SG6
    draw_scene();
#endif
    if (end_reason == 2)
        panel_line(4, "HERANCA COMPLETA!", C_ACC);
    else if (phase_no == 2)
        panel_line(4, "FABRICA PERDIDA", C_ACC);
    else
        panel_line(4, "SEM HERANCA", C_ACC);
    buf[0] = 0;
    pair(buf, "VALOR ", worth_k);
    pair(buf, "K META ", quota_no);
    scat(buf, "K");
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (end_reason == 2)
        scat(buf, "FORMULA NO MERCADO!");
    else if (worth_k >= quota_no / 2)
        scat(buf, "QUASE LA, HERDEIRO");
    else
        scat(buf, "O TIO AVISOU");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void game_over(int reason)
{
    end_reason = reason;
    game_state = 5;
    sync_score();
    draw_game_over();
    if (reason == 2)
        sfx_fanfare();
    else
        sfx_bad();
}

static void start_manor(void)
{
    int i;
    /* liquida as posicoes pelo preco do dia */
    cash_l = calc_worth();
    for (i = 0; i < NASSET; i++)
        units[i] = 0;
    phase_no = 2;
    cross_no = 1;
    cell_x = 1;
    cell_y = 10;
    clues_no = 0;
    treasure_got = 0;
    moves_no = 0;
    for (i = 0; i < 4; i++)
        clue_got[i] = 0;
    msg_id = 8;
    game_state = 2;
    draw_manor();
    sync_score();
    tone_set(90, 9, 8);
}

static void setup_game(void)
{
    int i;
    games++;
    rng_state = (unsigned int)(19820 + frame_no * 97 +
                               games * 7919);
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    trades_no = 0;
    treasure_got = 0;
    clues_no = 0;
    phase_no = 1;
    week_no = 1;
    cursor_no = 0;
    moves_no = 0;
    cash_l = 10000L;
    if (skill_mode == 1)
        target_l = 60000L;
    else if (skill_mode == 3)
        target_l = 150000L;
    else
        target_l = 100000L;
    for (i = 0; i < NASSET; i++) {
        price[i] = asset_start[i];
        units[i] = 0;
    }
    cell_x = 1;
    cell_y = 10;
    msg_id = 0;
    prev_held = 0;
    game_state = 2;
    draw_market();
    sync_score();
    sfx_flag();
}

static void refresh_market(void)
{
    /* incremental: so a linha do cursor e o
     * cabecalho (por cache) sao redesenhados */
    draw_row(cursor_no);
    sync_score();
    draw_header();
    draw_msg();
}

static void refresh_prices(void)
{
    int i;
    for (i = 0; i < NASSET; i++)
        draw_row(i);
    sync_score();
    draw_header();
    draw_msg();
}

static void buy_asset(void)
{
    long spend, got;
    if (cursor_no >= NASSET)
        return;
    spend = cash_l / 2L;
    got = spend / (long)price[cursor_no];
    if (got <= 0) {
        set_msg(15);
        tone_set(500, 7, 3);
        return;
    }
    units[cursor_no] += (int)got;
    cash_l -= got * (long)price[cursor_no];
    trades_no++;
    shots_no++;
    set_msg(1);
    tone_set(128, 8, 3);
    refresh_market();
}

static void sell_asset(void)
{
    int sell;
    if (cursor_no >= NASSET)
        return;
    sell = units[cursor_no] / 2;
    if (sell <= 0 && units[cursor_no] > 0)
        sell = 1;
    if (sell <= 0) {
        set_msg(15);
        tone_set(500, 7, 3);
        return;
    }
    units[cursor_no] -= sell;
    cash_l += (long)sell * (long)price[cursor_no];
    trades_no++;
    shots_no++;
    set_msg(2);
    tone_set(170, 8, 3);
    refresh_market();
}

static void gamble(int races)
{
    if (cash_l < 500L) {
        set_msg(15);
        tone_set(500, 7, 3);
        return;
    }
    cash_l -= 500L;
    shots_no++;
    if (races) {
        if ((int)(rnd() % 100U) < 30) {
            cash_l += 2000L;
            hits_no++;
            set_msg(5);
            tone_set(90, 9, 6);
        } else {
            set_msg(6);
            tone_set(500, 8, 4);
        }
    } else {
        if ((int)(rnd() % 100U) < 45) {
            cash_l += 1000L;
            hits_no++;
            set_msg(3);
            tone_set(90, 9, 6);
        } else {
            set_msg(4);
            tone_set(500, 8, 4);
        }
    }
    refresh_market();
}

static void advance_week(void)
{
    int i, pct, jitter;
    shots_no++;
    sync_score();
    if (worth_l >= target_l) {
        start_manor();
        return;
    }
    if (week_no >= 26) {
        game_over(1);
        return;
    }
    week_no++;
    for (i = 0; i < NASSET; i++) {
        pct = pct_cycle[(week_no + i) % 5];
        jitter = (int)(rnd() % 11U) - 5;
        price[i] = (int)(((long)price[i]
            * (long)(100 + pct + jitter)) / 100L);
        if (price[i] < 2) price[i] = 2;
        if (price[i] > 999) price[i] = 999;
    }
    set_msg(7);
    tone_set(170, 8, 3);
    refresh_prices();
    sync_score();
    if (worth_l >= target_l)
        start_manor();
}

static void move_cursor(int delta)
{
    int old = cursor_no;
    cursor_no += delta;
    if (cursor_no < 0) cursor_no = 0;
    if (cursor_no >= NROW) cursor_no = NROW - 1;
    if (cursor_no != old) {
        draw_row(old);
        draw_row(cursor_no);
        tone_set(220, 6, 2);
    }
    sync_score();
}

static void move_manor(int dcx, int dcy)
{
    int nx = cell_x + dcx, ny = cell_y + dcy;
    int cl;
    if (is_wall(nx, ny)) {
        tone_set(500, 7, 3);
        return;
    }
    draw_cell(cell_x, cell_y);
    cell_x = nx;
    cell_y = ny;
    moves_no++;
    shots_no++;
    tone_set(170, 6, 2);
    cl = clue_at(cell_x, cell_y);
    if (cl && !clue_got[cl]) {
        clue_got[cl] = 1;
        clues_no++;
        hits_no++;
        set_msg(9);
        tone_set(128, 9, 5);
    }
    if (cell_x == 14 && cell_y == 1 && !treasure_got) {
        if (clues_no >= 3) {
            treasure_got = 1;
            hits_no++;
            set_msg(10);
            tone_set(90, 9, 6);
        } else
            set_msg(11);
    }
    draw_cell(cell_x, cell_y);
    draw_player_at(cell_px(cell_x), cell_py(cell_y));
    if (moves_no % 40 == 0) {
        cash_l -= 3000L;
        deaths++;
        if ((moves_no / 40) % 3 == 1)
            set_msg(12);
        else if ((moves_no / 40) % 3 == 2)
            set_msg(13);
        else
            set_msg(14);
        ay_noise(10, 8);
        noise_on = 1;
        tone_set(500, 9, 8);
    }
    sync_score();
    draw_header();
    if (cash_l < 0L || moves_no >= 300)
        game_over(1);
}

static void manor_action(void)
{
    shots_no++;
    if (cell_x == 1 && cell_y == 10 && treasure_got) {
        cash_l += 50000L;
        hits_no++;
        sync_score();
        game_over(2);
        return;
    }
    if (treasure_got)
        set_msg(16);
    else if (clues_no >= 3)
        set_msg(0);
    else
        set_msg(11);
    tone_set(220, 7, 3);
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
    if (phase_no == 1) {
        if (edge & 4)
            move_cursor(-1);
        else if (edge & 8)
            move_cursor(1);
        else if (edge & 1)
            sell_asset();
        else if (edge & 2)
            buy_asset();
        else if (edge & 16) {
            if (cursor_no == 4)
                gamble(0);
            else if (cursor_no == 5)
                gamble(1);
            else if (cursor_no == 6)
                advance_week();
            else
                buy_asset();
        }
    } else {
        if (edge & 1) move_manor(-1, 0);
        else if (edge & 2) move_manor(1, 0);
        else if (edge & 4) move_manor(0, -1);
        else if (edge & 8) move_manor(0, 1);
        else if (edge & 16) manor_action();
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
    int i;
    round_no = 8402;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 1;
    phase_no = 1;
    level_no = 1;
    week_no = 1;
    cursor_no = 0;
    cash_l = 10000L;
    target_l = 100000L;
    clues_no = 0;
    treasure_got = 0;
    cell_x = 1;
    cell_y = 10;
    for (i = 0; i < NASSET; i++) {
        price[i] = asset_start[i];
        units[i] = 0;
    }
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
    sync_score();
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
                if (skill_mode == 1)
                    target_l = 60000L;
                else if (skill_mode == 3)
                    target_l = 150000L;
                else
                    target_l = 100000L;
                sync_score();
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
        }
        frame_wait();
    }
    return 0;
}
