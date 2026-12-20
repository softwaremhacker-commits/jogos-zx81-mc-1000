/*
 * FROGS ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Granblue
 * Fantasy: Relink (2024, PlayStation 4/5 e
 * Windows), sem edicao ZX81. O substituto e
 * FROGS, jogo do lado B da fita SUPER
 * GLOOPER (Psion/Sinclair Research, 1982),
 * confirmado para o ZX81 com 16K e ainda nao
 * convertido neste conjunto (slug "frogs"
 * ausente dos 316 do repositorio e das
 * demais pastas da sequencia 80). Descricao
 * publica: baseado na segunda fase do
 * Frogger, levar o sapo pela travessia do
 * rio pulando de tronco em tronco, entre as
 * duas margens, com nove niveis de jogo.
 * Recriacao original dessas regras
 * publicas, sem ROM, codigo ou arte
 * copiados; cinco tocas, tartarugas, tempo
 * por sapo, mosca de bonus, vidas e dois
 * jogadores sao adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 80, conjunto ZX 81 - MC 1000.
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






/* ---------------- o jogo: FROGS ----------------
 * Descricao publica: FROGS e o jogo do lado
 * B da fita SUPER GLOOPER (Psion/Sinclair
 * Research, 1982), para o ZX81 com 16K,
 * baseado na segunda fase do Frogger: levar
 * o sapo pela travessia do rio, pulando de
 * tronco em tronco, entre as duas margens,
 * com nove niveis de jogo.
 * Adaptacoes declaradas: cinco tocas na
 * margem de cima para encher por nivel,
 * troncos e tartarugas em seis faixas com
 * sentidos alternados que carregam o sapo,
 * tempo por sapo, mosca de bonus sobre um
 * tronco, 3 vidas, recorde, tres niveis de
 * habilidade e dois jogadores alternando a
 * cada vida perdida. Passar do nivel 9
 * recomeca o rio mais rapido. */
#if defined(SG6)
#define COL_BANK   0
#define COL_LOG    3
#define COL_FROG   1
#define COL_WATER  2
#define COL_HOME   4
#define COL_TURTLE 0
#define COL_FLY    1
#define COL_ERASE  4
#elif defined(MONO)
#define COL_BANK   0
#define COL_LOG    0
#define COL_FROG   1
#define COL_WATER  1
#define COL_HOME   1
#define COL_TURTLE 0
#define COL_FLY    0
#define COL_ERASE  1
#else
#define COL_BANK   0
#define COL_LOG    3
#define COL_FROG   1
#define COL_WATER  2
#define COL_HOME   2
#define COL_TURTLE 0
#define COL_FLY    1
#define COL_ERASE  2
#endif

#define LANES 6
#define HOMES 5

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int players_mode, cur_player;
int timer_no, cross_no, safe_up, frog_row;
static int frog_drawn_x, frog_drawn_y, header_cache;
static int header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int homes_filled, sink_on, prev_held;
static int lane_steps, step_acc;
static unsigned int last_tick, timer_deadline, sink_deadline;
static int lane_off[LANES], lane_drawn[LANES];
static int fly_lane, fly_on;
static int p_score[2], p_lives[2];
static unsigned int rng_state;
static int home_done[HOMES];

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

static int row_y(int row)
{
    if (row == 0) return 24;
    if (row == 7) return 156;
    return 36 + (row - 1) * 20;
}

static int lane_dir(int lane)
{
    if (lane & 1) return -1;
    return 1;
}

static int lane_len(int lane)
{
    int len = 46 - lane * 2 - level_no;
    if (len < 32) len = 32;
    return len;
}

static int lane_offset(int lane)
{
    int off = lane * 23 + lane_dir(lane) * lane_steps;
    off %= 64;
    if (off < 0) off += 64;
    return off;
}

/* o centro cx esta sobre um tronco da faixa? */
static int supported(int lane, int cx)
{
    int v = cx - lane_offset(lane);
    v %= 64;
    if (v < 0) v += 64;
    if (v < lane_len(lane)) return 1;
    return 0;
}

static int home_center(int i)
{
    return 16 + i * 24;
}

static void draw_frog_at(int x, int y)
{
    box_log(x + 2, y + 3, 8, 7, COL_FROG);   /* corpo */
    box_log(x, y + 8, 3, 3, COL_FROG);       /* patas */
    box_log(x + 9, y + 8, 3, 3, COL_FROG);
    box_log(x + 2, y + 1, 3, 3, COL_FROG);   /* olhos */
    box_log(x + 7, y + 1, 3, 3, COL_FROG);
    box_log(x + 3, y + 2, 1, 1, COL_WATER);
    box_log(x + 8, y + 2, 1, 1, COL_WATER);
    box_log(x + 4, y + 6, 4, 1, COL_WATER);  /* boca */
}

static void draw_lane_segments(int lane, int off, int erase)
{
    int y = 36 + lane * 20;
    int len = lane_len(lane);
    int s, x0, x1;
    for (s = off - 64; s < 128; s += 64) {
        x0 = s;
        x1 = s + len;
        if (x1 <= 0) continue;
        if (x0 < 0) x0 = 0;
        if (x1 > 128) x1 = 128;
        if (erase) {
            box_log(x0, y, x1 - x0, 18, COL_ERASE);
            continue;
        }
        if (lane & 1) {                      /* tartarugas */
            int tx;
            for (tx = x0; tx + 8 <= x1; tx += 12) {
                box_log(tx, y + 4, 10, 9, COL_TURTLE);
                box_log(tx + 3, y + 6, 4, 5, COL_FROG);
            }
        } else {                             /* tronco */
            box_log(x0, y + 4, x1 - x0, 10, COL_LOG);
            box_log(x0, y + 7, x1 - x0, 2, COL_FROG);
            if (x0 + 3 < x1)
                box_log(x0 + 2, y + 5, 2, 8, COL_WATER);
        }
        if (fly_on && lane == fly_lane && s == off) {
            int fx = s + 18;
            if (fx >= 2 && fx < 124) {
                box_log(fx, y + 1, 3, 3, COL_FLY);
                box_log(fx + 1, y, 1, 1, COL_LOG);
            }
        }
    }
}

static void draw_lane(int lane)
{
    int off = lane_offset(lane);
    /* apaga os segmentos antigos e desenha os
     * novos, sem repintar a agua toda */
    if (lane_drawn[lane] >= 0 && lane_drawn[lane] != off)
        draw_lane_segments(lane, lane_drawn[lane], 1);
    draw_lane_segments(lane, off, 0);
    lane_off[lane] = off;
    lane_drawn[lane] = off;
}

static void draw_banks(void)
{
    int i;
    box_log(0, 20, 128, 16, COL_BANK);
    box_log(0, 154, 128, 22, COL_BANK);
    box_log(0, 168, 128, 3, COL_FROG);
    for (i = 0; i < HOMES; i++) {
        int cx = home_center(i);
        box_log(cx - 8, 21, 16, 13, COL_HOME);
        if (home_done[i])
            draw_frog_at(cx - 6, 22);
    }
}

static void sync_score(void)
{
    int lane, cx, best, d, s;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    time_left = timer_no;
    /* seguro pular para cima agora? e onde
     * fica o tronco mais proximo da faixa
     * de cima (alvo para o jogador/smoke) */
    cx = player_x + 6;
    safe_up = 0;
    target_x = player_x;
    if (frog_row == 1) {
        safe_up = 1;
    } else if (frog_row >= 2 && frog_row <= 7) {
        lane = frog_row - 2;
        if (supported(lane, cx))
            safe_up = 1;
        best = 999;
        for (s = lane_offset(lane) - 64; s < 128; s += 64) {
            int mid = s + lane_len(lane) / 2;
            d = mid - cx;
            if (d < 0) d = -d;
            if (d < best) {
                best = d;
                target_x = mid - 6;
            }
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
        + homes_filled * 13;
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
        /* placar SG6 numa linha so (acima):
         * a segunda invadia a margem */
        header_cache = -30000;
        draw_header();
        return;
#else
        pair(buf, "NIVEL ", level_no);
        pair(buf, " VIDAS ", lives);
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
        scat(buf, "TOCA CHEIA!");
    else if (msg_id == 2)
        scat(buf, "NOVO NIVEL!");
    else if (msg_id == 3)
        scat(buf, "NA AGUA!");
    else if (msg_id == 4)
        scat(buf, "TEMPO ESGOTADO!");
    else if (msg_id == 5)
        scat(buf, "MOSCA +50!");
    else if (msg_id == 6)
        scat(buf, "LEVADO PELA CORRENTE!");
    else
        scat(buf, "ATRAVESSE O RIO!");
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
    int i;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_banks();
#ifndef SG6
    box_log(0, 36, 128, 118, COL_WATER);
#endif
    for (i = 0; i < LANES; i++) {
        lane_off[i] = -1;
        lane_drawn[i] = -1;
        draw_lane(i);
    }
    draw_frog_at(player_x, player_y);
    frog_drawn_x = player_x;
    frog_drawn_y = player_y;
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
    for (i = 0; i < HOMES; i++) home_done[i] = 0;
    home_done[1] = 1;
    home_done[3] = 1;
    draw_banks();
    for (i = 0; i < 2; i++)
        draw_lane(i);
    draw_frog_at(58, 44);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"FROGS",
        "ZX81 1982", "ATRAVESSE O RIO",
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
        "PUL E DE TRONCO", "EM TRONCO",
        "ENCHA AS 5 TOCAS", "O P A Z PULA",
        "M PULA P CIMA", "JOYSTICK E FOGO",
        "A CORRENTE LEVA", "NA AGUA MORRE",
        "MOSCA VALE 50", "9 NIVEIS",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA TRAVESSIA", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " TOCAS ", cross_no);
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
    if (score >= 800)
        scat(buf, "REI DO RIO!");
    else if (score >= 300)
        scat(buf, "SAPO VALENTE");
    else
        scat(buf, "O RIO VENCEU");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void respawn_frog(void)
{
    frog_row = 7;
    player_x = 58;
    player_y = row_y(7);
    timer_no = 54 - skill_mode * 4;
    timer_deadline = ticks + 368U;
    sink_on = 0;
    fly_on = 1;
    fly_lane = (int)(rnd() % 6U);
    prev_held = 0;
    msg_id = 0;
    game_state = 2;
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    int i;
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
    homes_filled = 0;
    for (i = 0; i < HOMES; i++) home_done[i] = 0;
    fly_lane = 2;
    fly_on = 1;
    lane_steps = 0;
    step_acc = 0;
    last_tick = ticks;
    cur_player = 0;
    p_score[0] = 0;
    p_score[1] = 0;
    p_lives[0] = 3;
    p_lives[1] = 3;
    respawn_frog();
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
    game_state = 4;
    death_timer = 24;
    box_log(player_x, player_y, 12, 12, COL_WATER);
    box_log(player_x + 2, player_y + 2, 8, 2, COL_FROG);
    box_log(player_x + 2, player_y + 7, 8, 2, COL_FROG);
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
        respawn_frog();
    } else if (lives > 0) {
        respawn_frog();
    } else if (players_mode == 2 && p_lives[other] > 0) {
        cur_player = other;
        score = (unsigned int)p_score[cur_player];
        lives = p_lives[cur_player];
        respawn_frog();
    } else
        game_over();
}

static void next_level(void)
{
    int i;
    level_no++;
    if (level_no > 9) level_no = 9;
    homes_filled = 0;
    for (i = 0; i < HOMES; i++) home_done[i] = 0;
    score += 200;
    set_msg(2);
    tone_set(90, 9, 8);
}

static void reach_home(void)
{
    int i, cx = player_x + 6;
    for (i = 0; i < HOMES; i++)
        if (!home_done[i] &&
            cx >= home_center(i) - 9 &&
            cx <= home_center(i) + 9) {
            home_done[i] = 1;
            homes_filled++;
            hits_no++;
            cross_no++;
            score += 100 + timer_no;
            set_msg(1);
            tone_set(128, 9, 6);
            if (homes_filled >= HOMES)
                next_level();
            respawn_frog();
            set_msg(homes_filled == 0 ? 2 : 1);
            sync_score();
            draw_header();
            return;
        }
    die(3);                     /* bateu na margem */
}

static void hop(int dx, int drow)
{
    int old_row = frog_row;
    shots_no++;
    player_x += dx;
    if (player_x < 2) player_x = 2;
    if (player_x > 114) player_x = 114;
    frog_row += drow;
    if (frog_row > 7) frog_row = 7;
    if (drow < 0 && frog_row >= 0)
        score += 10;
    player_y = row_y(frog_row);
    sink_on = 0;
    tone_set(170, 7, 3);
    if (frog_row == 0) {
        reach_home();
        return;
    }
    if (old_row == 0 || old_row == 7 ||
        frog_row == 0 || frog_row == 7)
        draw_banks();
    if (old_row >= 1 && old_row <= 6)
        draw_lane(old_row - 1);
    if (frog_row >= 1 && frog_row <= 6 &&
        frog_row != old_row)
        draw_lane(frog_row - 1);
    draw_frog_at(player_x, player_y);
    frog_drawn_x = player_x;
    frog_drawn_y = player_y;
    sync_score();
}

static void play_frame(int input)
{
    int i, held, edge, lane, cx;
    /* pulos discretos: O/P/A/Z ou joystick
     * (Q e o baixo da matriz); M/fogo pula
     * para cima */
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
    if (edge & 1) hop(-8, 0);
    else if (edge & 2) hop(8, 0);
    else if (edge & 4) hop(0, -1);
    else if (edge & 8) hop(0, 1);
    else if (edge & 16) hop(0, -1);
    if (game_state != 2)
        return;
    /* rio correndo pelo relogio (ticks), nao
     * pelo numero de quadros: o ritmo e o
     * mesmo nas tres versoes */
    {
        int delta = (int)(ticks - last_tick);
        int div = 72 - skill_mode * 8 - level_no * 2;
        if (div < 34) div = 34;
        last_tick = ticks;
        if (delta > 0 && delta < 368) {
            step_acc += delta;
            while (step_acc >= div) {
                step_acc -= div;
                lane_steps++;
            }
        }
    }
    for (i = 0; i < LANES; i++)
        if (lane_offset(i) != lane_off[i]) {
            int diff = lane_offset(i) - lane_off[i];
            if (diff > 32) diff -= 64;
            if (diff < -32) diff += 64;
#ifdef SG6
            /* 1 pixel logico = meio elemento:
             * so redesenha quando o desenho muda */
            if ((lane_offset(i) >> 1) != (lane_drawn[i] >> 1))
                draw_lane(i);
            else
                lane_off[i] = lane_offset(i);
#else
            draw_lane(i);
#endif
            if (frog_row == i + 1) {
                player_x += diff;
                if (player_x < -4 || player_x > 120) {
                    die(6);
                    return;
                }
            }
        }
    if (player_x != frog_drawn_x ||
        player_y != frog_drawn_y) {
        draw_frog_at(player_x, player_y);
        frog_drawn_x = player_x;
        frog_drawn_y = player_y;
    }
    /* sobre o rio sem tronco: afunda */
    cx = player_x + 6;
    if (frog_row >= 1 && frog_row <= 6) {
        lane = frog_row - 1;
        if (!supported(lane, cx)) {
            if (!sink_on) {
                sink_on = 1;
                sink_deadline = ticks + 220U;
            } else if ((int)(ticks - sink_deadline) >= 0) {
                die(3);
                return;
            }
        } else {
            sink_on = 0;
            if (fly_on && lane == fly_lane &&
                cx >= lane_offset(lane) + 14 &&
                cx <= lane_offset(lane) + 26) {
                fly_on = 0;
                score += 50;
                set_msg(5);
                tone_set(90, 9, 5);
                draw_lane(lane);
                draw_frog_at(player_x, player_y);
            }
        }
    }
    /* tempo por sapo, pelo relogio */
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
    round_no = 8001;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 34;
    frog_row = 7;
    player_x = 58;
    player_y = 156;
    fly_lane = 2;
    fly_on = 1;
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
