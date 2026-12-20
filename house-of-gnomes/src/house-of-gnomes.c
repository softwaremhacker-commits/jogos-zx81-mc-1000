/*
 * HOUSE OF GNOMES ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Final
 * Fantasy VII Rebirth (2024, PlayStation 5,
 * PC e plataformas modernas), sem edicao
 * ZX81. O substituto e HOUSE OF GNOMES
 * (Bug-Byte, 1982), anunciado na Sinclair
 * User 1/2 como "another fantastic
 * adventure game for the 16K ZX81",
 * confirmado para o ZX81 com 16K e ainda
 * nao convertido neste conjunto (slug
 * "house-of-gnomes" ausente dos 320 titulos
 * do repositorio e das demais pastas da
 * sequencia 81; Adventure C foi descartado
 * por ser o Ship of Doom ja convertido, e
 * Spectral Invaders por ser so de Spectrum).
 * A descricao publica e so essa; a casa em
 * grade, gemas, porta, gnomos que perseguem,
 * cogumelo, pocao que congela, tempo, vidas,
 * recorde, tres niveis de habilidade e dois
 * jogadores sao adaptacoes declaradas.
 * Recriacao original, sem ROM, codigo ou
 * arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 81, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear a
 * da ROM, matriz AY reg7 reescrito a cada
 * varredura, desenho incremental, Q=baixo
 * do joystick 1, quem comeca escolhe
 * teclado/joystick.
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






/* ---------------- o jogo: HOUSE OF GNOMES ----
 * Descricao publica: HOUSE OF GNOMES
 * (Bug-Byte, 1982) foi anunciado como
 * "another fantastic adventure game for
 * the 16K ZX81" (Sinclair User 1 e 2).
 * Adaptacoes declaradas: explorar a casa
 * em grade 16x10, recolher as 6 gemas para
 * abrir a porta de saida, gnomos que
 * perseguem o jogador, cogumelo de bonus
 * (+50), pocao que congela os gnomos por
 * alguns segundos (M/fogo), tempo por
 * nivel, 3 vidas, recorde, tres niveis de
 * habilidade (A no titulo gira 1-3) e dois
 * jogadores alternando a cada vida (2 no
 * titulo), cada um com pontos, vidas e
 * nivel proprios. Niveis sobem sem fim,
 * com gnomos mais rapidos e em maior
 * numero; os mapas de paredes giram em
 * tres desenhos. */
#if defined(SG6)
#define COL_FLOOR 4
#define COL_WALLC 2
#define COL_HERO  1
#define COL_GNOME 3
#define COL_GEM   1
#define COL_DOOR  0
#define COL_ITEM  0
#elif defined(MONO)
#define COL_FLOOR 1
#define COL_WALLC 0
#define COL_HERO  0
#define COL_GNOME 0
#define COL_GEM   0
#define COL_DOOR  0
#define COL_ITEM  0
#else
#define COL_FLOOR 2
#define COL_WALLC 3
#define COL_HERO  1
#define COL_GNOME 0
#define COL_GEM   1
#define COL_DOOR  0
#define COL_ITEM  3
#endif

#define COLS 16
#define ROWS 10
#define GEMS 6
#define MAXGNOME 4

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int players_mode, cur_player;
int timer_no, cross_no, safe_up, room_row;
int player_col, gems_left, door_open;
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held, gnome_count, potion_held;
static int mush_col, mush_row, mush_on;
static int pot_col, pot_row, pot_on;
static unsigned int timer_deadline, gnome_deadline;
static unsigned int freeze_deadline;
static int gap_v[3], gap_h[4];
static int gem_col[GEMS], gem_row[GEMS], gem_on[GEMS];
static int gnome_col[MAXGNOME], gnome_row[MAXGNOME];
static int p_score[2], p_lives[2], p_level[2];
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

/* caixa em coordenadas logicas 128x192; na SG6
 * vira elementos 64x48 (x/2, y/4) */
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

static int wall_at(int col, int row)
{
    int i;
    if (col <= 0 || col >= COLS - 1)
        return 1;
    if (row <= 0 || row >= ROWS - 1)
        return 1;
    for (i = 0; i < 3; i++)
        if (col == 4 + i * 4 && row != gap_v[i]
            && row != 5)
            return 1;
    if (row == 5) {
        for (i = 0; i < 4; i++)
            if (col == gap_h[i])
                return 0;
        return 1;
    }
    return 0;
}

static int cell_x(int col) { return col * 8; }
static int cell_y(int row) { return 22 + row * 14; }

static void draw_cell(int col, int row)
{
    int x = cell_x(col), y = cell_y(row), i;
    if (wall_at(col, row)) {
        box_log(x, y, 8, 14, COL_WALLC);
        box_log(x + 1, y + 3, 6, 2, COL_FLOOR);
        box_log(x + 1, y + 9, 6, 2, COL_FLOOR);
        return;
    }
    box_log(x, y, 8, 14, COL_FLOOR);
    if (col == 14 && row == 1) {        /* porta */
        box_log(x + 1, y + 1, 6, 12, COL_DOOR);
        box_log(x + 3, y + 3, 2, 4,
                door_open ? COL_HERO : COL_FLOOR);
        box_log(x + 5, y + 7, 2, 2, COL_HERO);
        return;
    }
    for (i = 0; i < GEMS; i++)
        if (gem_on[i] && gem_col[i] == col
            && gem_row[i] == row) {
            box_log(x + 3, y + 2, 2, 3, COL_GEM);
            box_log(x + 1, y + 5, 6, 3, COL_GEM);
            box_log(x + 3, y + 8, 2, 4, COL_GEM);
            return;
        }
    if (mush_on && mush_col == col
        && mush_row == row) {           /* cogumelo */
        box_log(x + 1, y + 3, 6, 4, COL_ITEM);
        box_log(x + 3, y + 7, 2, 5, COL_HERO);
        return;
    }
    if (pot_on && pot_col == col
        && pot_row == row) {            /* pocao */
        box_log(x + 3, y + 2, 2, 3, COL_HERO);
        box_log(x + 1, y + 5, 6, 7, COL_DOOR);
        return;
    }
}

static void draw_hero(void)
{
    int x = cell_x(player_col), y = cell_y(room_row);
    box_log(x + 2, y + 1, 4, 4, COL_HERO);  /* cabeca */
    box_log(x + 3, y + 2, 1, 1, COL_FLOOR);
    box_log(x + 5, y + 2, 1, 1, COL_FLOOR);
    box_log(x + 1, y + 5, 6, 5, COL_GNOME); /* capa */
    box_log(x + 1, y + 10, 2, 3, COL_HERO); /* pernas */
    box_log(x + 5, y + 10, 2, 3, COL_HERO);
}

static void draw_gnome(int i)
{
    int x = cell_x(gnome_col[i]);
    int y = cell_y(gnome_row[i]);
    box_log(x + 3, y, 2, 3, COL_ITEM);      /* chapeu */
    box_log(x + 1, y + 3, 6, 2, COL_ITEM);
    box_log(x + 2, y + 5, 4, 3, COL_HERO);  /* barba */
    box_log(x + 1, y + 8, 6, 4, COL_GNOME); /* corpo */
    box_log(x + 1, y + 12, 2, 2, COL_HERO);
    box_log(x + 5, y + 12, 2, 2, COL_HERO);
}

static void draw_all_gnomes(void)
{
    int i;
    for (i = 0; i < gnome_count; i++)
        draw_gnome(i);
}

static void sync_score(void)
{
    int i, best, d;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    time_left = timer_no;
    safe_up = door_open;
    player_x = cell_x(player_col);
    player_y = cell_y(room_row);
    /* gema mais proxima (alvo p/ jogador/smoke) */
    target_x = cell_x(14);
    best = 999;
    for (i = 0; i < GEMS; i++)
        if (gem_on[i]) {
            d = gem_col[i] - player_col;
            if (d < 0) d = -d;
            d += (gem_row[i] > room_row)
                ? gem_row[i] - room_row
                : room_row - gem_row[i];
            if (d < best) {
                best = d;
                target_x = cell_x(gem_col[i]);
            }
        }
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
        + gems_left * 13 + potion_held * 100;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "P", (int)score);
        pair(buf, " N", level_no);
        pair(buf, " V", lives);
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
        pair(buf, "NIV ", level_no);
        pair(buf, " VID ", lives);
        pair(buf, " TEMPO ", timer_no);
        pair(buf, " J", cur_player + 1);
        pair(buf, " GEM ", gems_left);
        if (potion_held)
            scat(buf, " POC");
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
        scat(buf, "GEMA +100!");
    else if (msg_id == 2)
        scat(buf, "PORTA ABERTA!");
    else if (msg_id == 3)
        scat(buf, "GNOMO PEGOU!");
    else if (msg_id == 4)
        scat(buf, "TEMPO ESGOTADO!");
    else if (msg_id == 5)
        scat(buf, "COGUMELO +50!");
    else if (msg_id == 6)
        scat(buf, "CONGELADOS!");
    else if (msg_id == 7)
        scat(buf, "POCAO: M USA");
    else if (msg_id == 8)
        scat(buf, "ESCAPOU DA CASA!");
    else
        scat(buf, "RECOLHA GEMAS!");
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

static void draw_field(void)
{
    int col, row;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    for (row = 0; row < ROWS; row++)
        for (col = 0; col < COLS; col++)
            draw_cell(col, row);
    draw_all_gnomes();
    draw_hero();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int col, row;
    for (row = 0; row < 3; row++)
        for (col = 0; col < COLS; col++)
            draw_cell(col, row);
    draw_gnome(0);
    draw_hero();
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "HOUSE OF GNOMES", "ZX81 1982",
        "RECOLHA GEMAS",
        "A NIVEL 2 JOGAD", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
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
        "EXPLORE A CASA", "DOS GNOMOS",
        "6 GEMAS ABREM", "A PORTA DE SAIDA",
        "O P A Z ANDA", "JOYSTICK E FOGO",
        "M USA A POCAO", "E CONGELA TODOS",
        "COGUMELO VALE 50", "NAO DEIXE O",
        "GNOMO PEGAR VOCE"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM NA CASA", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " FUGAS ", cross_no);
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
        scat(buf, "LADRAO DE GEMAS!");
    else if (score >= 500)
        scat(buf, "VISITANTE VALENTE");
    else
        scat(buf, "OS GNOMOS VENCERAM");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static const int map_gap_v[3][3] = {
    {2, 7, 3}, {7, 3, 8}, {4, 8, 2}};
static const int map_gap_h[3][4] = {
    {2, 6, 10, 13}, {3, 7, 11, 14},
    {1, 5, 9, 14}};
static const int gem_pos[GEMS][2] = {
    {1, 1}, {6, 1}, {14, 2},
    {1, 6}, {10, 7}, {14, 8}};
static const int gnome_pos[MAXGNOME][2] = {
    {1, 4}, {14, 4}, {7, 8}, {11, 1}};

static void place_actors(void)
{
    int i;
    player_col = 2;
    room_row = 8;
    for (i = 0; i < MAXGNOME; i++) {
        gnome_col[i] = gnome_pos[i][0];
        gnome_row[i] = gnome_pos[i][1];
    }
    prev_held = 0;
    freeze_deadline = ticks;
    gnome_deadline = ticks + 736U;
}

static void setup_level(void)
{
    int i, m = (level_no - 1) % 3;
    for (i = 0; i < 3; i++)
        gap_v[i] = map_gap_v[m][i];
    for (i = 0; i < 4; i++)
        gap_h[i] = map_gap_h[m][i];
    for (i = 0; i < GEMS; i++) {
        gem_col[i] = gem_pos[i][0];
        gem_row[i] = gem_pos[i][1];
        gem_on[i] = 1;
    }
    gems_left = GEMS;
    door_open = 0;
    potion_held = 0;
    mush_col = 6; mush_row = 7; mush_on = 1;
    pot_col = 11; pot_row = 6; pot_on = 1;
    gnome_count = skill_mode + 1;
    if (level_no >= 3)
        gnome_count++;
    if (gnome_count > MAXGNOME)
        gnome_count = MAXGNOME;
    timer_no = 75 - skill_mode * 5;
    timer_deadline = ticks + 368U;
    msg_id = 0;
    place_actors();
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
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0;
    p_score[1] = 0;
    p_lives[0] = 3;
    p_lives[1] = 3;
    p_level[0] = 1;
    p_level[1] = 1;
    setup_level();
    sfx_flag();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    p_score[cur_player] = (int)score;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(int reason)
{
    lives--;
    deaths++;
    p_lives[cur_player] = lives;
    p_score[cur_player] = (int)score;
    p_level[cur_player] = level_no;
    game_state = 4;
    death_timer = 24;
    draw_cell(player_col, room_row);
    box_log(cell_x(player_col) + 1,
            cell_y(room_row) + 6, 6, 2, COL_HERO);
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
    if (players_mode == 2 && p_lives[other] > 0) {
        cur_player = other;
        score = (unsigned int)p_score[cur_player];
        lives = p_lives[cur_player];
        level_no = p_level[cur_player];
        setup_level();
    } else if (lives > 0) {
        /* mesmo jogador: volta a entrada,
         * gemas ja recolhidas continuam fora */
        timer_no = 75 - skill_mode * 5;
        timer_deadline = ticks + 368U;
        msg_id = 0;
        place_actors();
        game_state = 2;
        draw_field();
        sync_score();
    } else
        game_over();
}

static void escape_house(void)
{
    cross_no++;
    score += 200 + timer_no;
    level_no++;
    p_level[cur_player] = level_no;
    setup_level();
    set_msg(8);
    tone_set(90, 9, 8);
    sync_score();
    draw_header();
}

static int gnome_here(int col, int row)
{
    int i;
    for (i = 0; i < gnome_count; i++)
        if (gnome_col[i] == col
            && gnome_row[i] == row)
            return 1;
    return 0;
}

static void step_player(int dc, int dr)
{
    int nc = player_col + dc;
    int nr = room_row + dr, i;
    shots_no++;
    if (wall_at(nc, nr)) {
        tone_set(300, 5, 2);
        return;
    }
    draw_cell(player_col, room_row);
    player_col = nc;
    room_row = nr;
    tone_set(170, 6, 2);
    for (i = 0; i < GEMS; i++)
        if (gem_on[i] && gem_col[i] == nc
            && gem_row[i] == nr) {
            gem_on[i] = 0;
            gems_left--;
            hits_no++;
            score += 100;
            if (gems_left <= 0) {
                door_open = 1;
                set_msg(2);
                draw_cell(14, 1);
                tone_set(90, 9, 6);
            } else {
                set_msg(1);
                tone_set(128, 9, 4);
            }
            header2_cache = -30000;
            draw_header();
        }
    if (mush_on && mush_col == nc
        && mush_row == nr) {
        mush_on = 0;
        score += 50;
        set_msg(5);
        tone_set(110, 8, 4);
        header_cache = -30000;
        draw_header();
    }
    if (pot_on && pot_col == nc
        && pot_row == nr) {
        pot_on = 0;
        potion_held = 1;
        set_msg(7);
        tone_set(140, 8, 4);
        header2_cache = -30000;
        draw_header();
    }
    draw_hero();
    sync_score();
    if (nc == 14 && nr == 1 && door_open) {
        escape_house();
        return;
    }
    if (gnome_here(nc, nr))
        die(3);
}

static void use_potion(void)
{
    if (!potion_held) {
        tone_set(300, 5, 2);
        return;
    }
    potion_held = 0;
    freeze_deadline = ticks + 1840U;  /* 5 s */
    set_msg(6);
    tone_set(90, 9, 6);
    header2_cache = -30000;
    draw_header();
}

static int dist_to_hero(int col, int row)
{
    int d = col - player_col;
    if (d < 0) d = -d;
    if (row > room_row)
        d += row - room_row;
    else
        d += room_row - row;
    return d;
}

static void move_gnomes(void)
{
    static const int dc[4] = {1, -1, 0, 0};
    static const int dr[4] = {0, 0, 1, -1};
    int i, k, best_k, best_d, nc, nr, d;
    int interval;
    if ((int)(ticks - freeze_deadline) < 0) {
        gnome_deadline = ticks + 92U;
        return;
    }
    interval = 340 - skill_mode * 55
        - level_no * 12;
    if (interval < 85) interval = 85;
    gnome_deadline = ticks + (unsigned int)interval;
    for (i = 0; i < gnome_count; i++) {
        best_k = -1;
        best_d = 999;
        /* ordem gira com o relogio p/ nao
         * travar sempre no mesmo canto */
        for (k = 0; k < 4; k++) {
            int kk = (k + (int)(ticks >> 4) + i) & 3;
            nc = gnome_col[i] + dc[kk];
            nr = gnome_row[i] + dr[kk];
            if (wall_at(nc, nr))
                continue;
            if (nc == 14 && nr == 1)
                continue;
            d = dist_to_hero(nc, nr);
            if (d < best_d) {
                best_d = d;
                best_k = kk;
            }
        }
        if (best_k < 0)
            continue;
        /* as vezes o gnomo hesita (nivel 1) */
        if (skill_mode == 1
            && (rnd() & 3U) == 0U)
            continue;
        draw_cell(gnome_col[i], gnome_row[i]);
        gnome_col[i] += dc[best_k];
        gnome_row[i] += dr[best_k];
        draw_gnome(i);
        if (gnome_col[i] == player_col
            && gnome_row[i] == room_row) {
            die(3);
            return;
        }
    }
    draw_hero();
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
    if (edge & 1) step_player(-1, 0);
    else if (edge & 2) step_player(1, 0);
    else if (edge & 4) step_player(0, -1);
    else if (edge & 8) step_player(0, 1);
    else if (edge & 16) use_potion();
    if (game_state != 2)
        return;
    if ((int)(ticks - gnome_deadline) >= 0)
        move_gnomes();
    if (game_state != 2)
        return;
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no--;
        timer_deadline += 368U;
        if (timer_no <= 0) {
            timer_no = 0;
            die(4);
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
    int i;
    round_no = 8101;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 65;
    player_col = 2;
    room_row = 8;
    gems_left = GEMS;
    door_open = 0;
    gnome_count = 3;
    for (i = 0; i < 3; i++)
        gap_v[i] = map_gap_v[0][i];
    for (i = 0; i < 4; i++)
        gap_h[i] = map_gap_h[0][i];
    for (i = 0; i < GEMS; i++) {
        gem_col[i] = gem_pos[i][0];
        gem_row[i] = gem_pos[i][1];
        gem_on[i] = 1;
    }
    mush_col = 6; mush_row = 7; mush_on = 1;
    pot_col = 11; pot_row = 6; pot_on = 1;
    for (i = 0; i < MAXGNOME; i++) {
        gnome_col[i] = gnome_pos[i][0];
        gnome_row[i] = gnome_pos[i][1];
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
