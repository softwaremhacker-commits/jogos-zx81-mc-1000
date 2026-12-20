/*
 * COMBAT ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Assassin's Creed Shadows (Ubisoft,
 * 2025), sem edicao ZX81. O substituto
 * e COMBAT (Sinclair, 1981, Cassette 4 /
 * Games 4), confirmado para o ZX81 16K:
 * nave sozinha, 12 misseis manobraveis,
 * alienigenas cada vez mais rapidos que
 * perseguem a nave e matam a ate duas
 * casas; o melhor e destruir doze.
 * Slug "combat-zx81" ausente dos 332
 * titulos do repositorio e reservado
 * na sequencia 84. Recriacao original,
 * sem ROM, codigo ou arte copiados;
 * arena em casas, nave parada ao pilotar
 * o missil, pontos, recorde, habilidades
 * e dois jogadores sao adaptacoes
 * declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 84, conjunto ZX 81 - MC 1000.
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

/* ---------------- o jogo: COMBAT ----------------
 * COMBAT (Sinclair, 1981, Cassette 4 /
 * Games 4), ZX81 16K: nave sozinha no
 * espaco com 12 misseis manobraveis;
 * um alienigena aparece, persegue a
 * nave e usa armas letais a ate duas
 * casas de distancia. Destruido ele,
 * outro surge, mais mau e mais rapido;
 * nao da para vencer, o melhor e
 * destruir doze alienigenas.
 * Adaptacoes declaradas: arena em
 * casas, nave parada enquanto o missil
 * e pilotado, 100 pontos por alienigena
 * e bonus pelos misseis restantes ao
 * completar doze, fim da missao ao
 * ficar sem misseis, recorde, tres
 * habilidades (velocidade do alienigena)
 * e dois jogadores, um de cada vez. */
#if defined(SG6)
#define COL_SHIP    1
#define COL_ENEMY   3
#define COL_WALL    2
#define COL_MISS    1
#define COL_STAR    1
#elif defined(MONO)
#define COL_SHIP    1
#define COL_ENEMY   1
#define COL_WALL    1
#define COL_MISS    1
#define COL_STAR    1
#else
#define COL_SHIP    1
#define COL_ENEMY   3
#define COL_WALL    0
#define COL_MISS    1
#define COL_STAR    1
#endif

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
int enemy_no, alien_x, alien_y;
int missile_on, missile_x, missile_y, missiles_no;
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held, miss_dx, miss_dy;
static unsigned int alien_deadline, missile_deadline;
static int p_score[2], p_done[2];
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

static int iabs(int v) { return v < 0 ? -v : v; }

static void sync_score(void)
{
    int dx, dy, d;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    timer_no = missiles_no;
    time_left = missiles_no;
    clues_no = missile_on;
    treasure_got = missile_on;
    target_x = alien_x;
    dx = iabs(alien_x - cell_x);
    dy = iabs(alien_y - cell_y);
    d = dx + dy;
    safe_up = 0;
    if (enemy_no && d > 2)
        safe_up = 1;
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
    int code2 = level_no * 101 + missiles_no * 17
        + kills_no * 13 + cur_player * 1000
        + missile_on * 1009;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " M", missiles_no);
        pair(buf, " ", kills_no);
        pair(buf, "/", quota_no);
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
        pair(buf, "ALIEN ", level_no);
        pair(buf, " MIS ", missiles_no);
        pair(buf, " ABATES ", kills_no);
        pair(buf, "/", quota_no);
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
        scat(buf, "ALIEN DESTRUIDO!");
    else if (msg_id == 2)
        scat(buf, "SEM MISSEIS!");
    else if (msg_id == 3)
        scat(buf, "DOZE ALIENS! VITORIA!");
    else if (msg_id == 4)
        scat(buf, "ALIEN PERTO DEMAIS!");
    else if (msg_id == 5)
        scat(buf, "PILOTE O MISSIL!");
    else if (msg_id == 6)
        scat(buf, "LANCE UM MISSIL: M");
    else
        scat(buf, "ALIEN A CAMINHO!");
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

/* arena em casas 16x12 (paredes na borda) */
static int is_wall(int cx, int cy)
{
    if (cx <= 0 || cx >= 15 || cy <= 0 || cy >= 11)
        return 1;
    return 0;
}

static int cell_px(int cx) { return cx * 8; }
static int cell_py(int cy) { return 24 + cy * 12; }

static void draw_stars(void)
{
    int i;
    static const int sx[12] =
        {14, 30, 46, 70, 92, 110, 22, 54, 84, 102, 38, 66};
    static const int sy[12] =
        {42, 66, 90, 54, 78, 42, 126, 138, 126, 102, 114, 150};
    for (i = 0; i < 12; i++)
        box_log(sx[i], sy[i], 2, 2, COL_STAR);
}

static void erase_box(int x, int y, int w, int h)
{
    box_log(x, y, w, h, C_BG);
}

static void draw_cell_bg(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    erase_box(x, y, 8, 12);
    if (is_wall(cx, cy)) {
        box_log(x, y + 1, 8, 10, COL_WALL);
        box_log(x + 2, y + 4, 4, 3, C_BG);
    }
}

static void draw_ship_at(int x, int y)
{
    box_log(x + 3, y + 1, 2, 3, COL_SHIP);
    box_log(x + 1, y + 4, 6, 3, COL_SHIP);
    box_log(x, y + 7, 8, 3, COL_SHIP);
    box_log(x + 3, y + 5, 2, 2, COL_ENEMY);
}

static void draw_alien_at(int x, int y)
{
    box_log(x, y + 1, 8, 3, COL_ENEMY);
    box_log(x + 2, y + 4, 4, 3, COL_ENEMY);
    box_log(x + 1, y + 7, 2, 3, COL_ENEMY);
    box_log(x + 5, y + 7, 2, 3, COL_ENEMY);
    box_log(x + 3, y + 5, 2, 2, COL_SHIP);
}

static void draw_missile_at(int cx, int cy)
{
    box_log(cell_px(cx) + 3, cell_py(cy) + 3, 2, 6,
            COL_MISS);
    box_log(cell_px(cx) + 2, cell_py(cy) + 5, 4, 2,
            COL_ENEMY);
}

static void draw_field(void)
{
    int cx, cy;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    for (cy = 0; cy < 12; cy++)
        for (cx = 0; cx < 16; cx++)
            if (is_wall(cx, cy))
                draw_cell_bg(cx, cy);
    draw_stars();
    if (enemy_no)
        draw_alien_at(cell_px(alien_x), cell_py(alien_y));
    if (missile_on)
        draw_missile_at(missile_x, missile_y);
    draw_ship_at(player_x, player_y);
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    draw_stars();
    draw_alien_at(16, 48);
    draw_alien_at(104, 60);
    draw_missile_at(8, 7);
    draw_ship_at(56, 132);
}

static void draw_title(void)
{
    static const char *const ls[8] = {"COMBAT",
        "ZX81 1981", "SINCLAIR",
        "12 MISSEIS", "12 ALIENS",
        "PILOTE O MISSIL", "M COMECA",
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
        "O P A Z MOVE NAVE", "M LANCA MISSIL",
        "DEPOIS PILOTE", "O MISSIL COM",
        "O P A Z", "ALIEN PERSEGUE",
        "A 2 CASAS MATA", "12 MISSEIS PARA",
        "12 ALIENS", "JOYSTICK E FOGO",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA MISSAO", C_ACC);
    buf[0] = 0;
    pair(buf, "ALIENS ", kills_no);
    pair(buf, "/", quota_no);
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
    if (kills_no >= 12)
        scat(buf, "DOZE! LENDA DO ESPACO");
    else if (kills_no >= 6)
        scat(buf, "PILOTO VALENTE");
    else
        scat(buf, "OS ALIENS VENCERAM");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static int alien_interval(void)
{
    int iv = 340 - skill_mode * 30 - kills_no * 10;
    if (iv < 160) iv = 160;
    return iv;
}

static void spawn_alien(void)
{
    static const int corner_x[4] = {1, 14, 1, 14};
    static const int corner_y[4] = {1, 1, 10, 10};
    int i, best, d, pick;
    pick = (int)(rnd() & 3U);
    best = -1;
    for (i = 0; i < 4; i++) {
        d = iabs(corner_x[i] - cell_x)
            + iabs(corner_y[i] - cell_y);
        if (d > best) {
            best = d;
            pick = i;
        }
    }
    alien_x = corner_x[pick];
    alien_y = corner_y[pick];
    enemy_no = 1;
    level_no = kills_no + 1;
    alien_deadline = ticks + (unsigned int)alien_interval();
}

static void start_turn(void)
{
    score = 0;
    lives = 1;
    kills_no = 0;
    missiles_no = 12;
    quota_no = 12;
    missile_on = 0;
    cell_x = 7;
    cell_y = 5;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    phase_no = 1;
    prev_held = 0;
    msg_id = 0;
    spawn_alien();
    game_state = 2;
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(19810 + frame_no * 97 +
                               games * 7919);
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_done[0] = 0; p_done[1] = 0;
    start_turn();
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

static void end_turn(int reason, int won)
{
    lives = 0;
    if (!won)
        deaths++;
    else
        cross_no = 1;
    end_reason = won ? 2 : 1;
    p_score[cur_player] = (int)score;
    p_done[cur_player] = 1;
    game_state = 4;
    death_timer = 24;
    set_msg(reason);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(won ? 90 : 500, 10, 20);
}

static void die(int reason)
{
    erase_box(player_x, player_y, 8, 12);
    box_log(player_x, player_y + 2, 8, 2, COL_ENEMY);
    box_log(player_x, player_y + 7, 8, 2, COL_ENEMY);
    end_turn(reason, 0);
}

static void after_death(void)
{
    int other = 1 - cur_player;
    if (players_mode == 2 && !p_done[other]) {
        cur_player = other;
        start_turn();
    } else
        game_over();
}

static void launch_missile(void)
{
    if (missile_on || missiles_no <= 0)
        return;
    missiles_no--;
    missile_on = 1;
    missile_x = cell_x;
    missile_y = cell_y;
    miss_dx = 0;
    miss_dy = -1;
    missile_deadline = ticks + 60U;
    shots_no++;
    set_msg(5);
    tone_set(128, 8, 3);
    header2_cache = -30000;
    draw_header();
    sync_score();
}

static void alien_killed(void)
{
    draw_cell_bg(alien_x, alien_y);
    enemy_no = 0;
    missile_on = 0;
    kills_no++;
    hits_no++;
    score += 100;
    tone_set(90, 9, 6);
    if (kills_no >= 12) {
        score += missiles_no * 50;
        draw_ship_at(player_x, player_y);
        end_turn(3, 1);
        return;
    }
    if (missiles_no <= 0) {
        end_turn(2, 0);
        return;
    }
    spawn_alien();
    draw_alien_at(cell_px(alien_x), cell_py(alien_y));
    draw_ship_at(player_x, player_y);
    set_msg(1);
    header2_cache = -30000;
    draw_header();
    sync_score();
}

static void update_missile(void)
{
    int nx, ny;
    if (!missile_on)
        return;
    if ((int)(ticks - missile_deadline) < 0)
        return;
    missile_deadline = ticks + 60U;
    draw_cell_bg(missile_x, missile_y);
    draw_stars();
    if (missile_x == cell_x && missile_y == cell_y)
        draw_ship_at(player_x, player_y);
    nx = missile_x + miss_dx;
    ny = missile_y + miss_dy;
    if (is_wall(nx, ny)) {
        missile_on = 0;
        sync_score();
        if (missiles_no <= 0)
            end_turn(2, 0);
        else
            set_msg(6);
        return;
    }
    missile_x = nx;
    missile_y = ny;
    if (enemy_no && missile_x == alien_x
        && missile_y == alien_y) {
        alien_killed();
        return;
    }
    draw_missile_at(missile_x, missile_y);
    sync_score();
}

static void update_alien(void)
{
    int dx, dy;
    if (!enemy_no)
        return;
    if ((int)(ticks - alien_deadline) < 0)
        return;
    alien_deadline = ticks
        + (unsigned int)alien_interval();
    draw_cell_bg(alien_x, alien_y);
    draw_stars();
    dx = cell_x - alien_x;
    dy = cell_y - alien_y;
    if (iabs(dx) > iabs(dy))
        alien_x += dx > 0 ? 1 : -1;
    else if (dy != 0)
        alien_y += dy > 0 ? 1 : -1;
    else if (dx != 0)
        alien_x += dx > 0 ? 1 : -1;
    draw_alien_at(cell_px(alien_x), cell_py(alien_y));
    if (missile_on && missile_x == alien_x
        && missile_y == alien_y) {
        alien_killed();
        return;
    }
    dx = iabs(alien_x - cell_x);
    dy = iabs(alien_y - cell_y);
    if (dx + dy <= 2) {
        die(4);
        return;
    }
    sync_score();
}

static void move_ship(int dcx, int dcy)
{
    int nx = cell_x + dcx, ny = cell_y + dcy;
    int dx, dy;
    if (is_wall(nx, ny)) {
        tone_set(500, 7, 3);
        return;
    }
    draw_cell_bg(cell_x, cell_y);
    draw_stars();
    cell_x = nx;
    cell_y = ny;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    shots_no++;
    tone_set(170, 7, 3);
    draw_ship_at(player_x, player_y);
    dx = iabs(alien_x - cell_x);
    dy = iabs(alien_y - cell_y);
    if (enemy_no && dx + dy <= 2) {
        die(4);
        return;
    }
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
    if (missile_on) {
        if (edge & 1) { miss_dx = -1; miss_dy = 0; }
        else if (edge & 2) { miss_dx = 1; miss_dy = 0; }
        else if (edge & 4) { miss_dx = 0; miss_dy = -1; }
        else if (edge & 8) { miss_dx = 0; miss_dy = 1; }
    } else {
        if (edge & 1) move_ship(-1, 0);
        else if (edge & 2) move_ship(1, 0);
        else if (edge & 4) move_ship(0, -1);
        else if (edge & 8) move_ship(0, 1);
        else if (edge & 16) launch_missile();
        if (game_state != 2)
            return;
    }
    update_missile();
    if (game_state != 2)
        return;
    update_alien();
    if (game_state != 2)
        return;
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
    round_no = 8404;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 1;
    level_no = 1;
    timer_no = 12;
    phase_no = 1;
    kills_no = 0;
    quota_no = 12;
    treasure_got = 0;
    cell_x = 7;
    cell_y = 5;
    player_x = 56;
    player_y = 84;
    clues_no = 0;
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
