/*
 * 3D WARRIOR ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Dragon
 * Age: The Veilguard (BioWare, 2024,
 * PlayStation 5, Windows e Xbox Series
 * X/S), sem edicao ZX81. O substituto e
 * 3D WARRIOR (New Generation Software,
 * 1982), titulo confirmado para o ZX81
 * pelo Centre for Computing History e
 * ainda nao convertido neste conjunto
 * (slug "3d-warrior" ausente dos 328
 * titulos do repositorio e reservado na
 * sequencia 83). Recriacao original do
 * genero publico (guerreiro em labirinto
 * pseudo-3D), sem ROM, codigo ou arte
 * copiados; as mecanicas exatas do
 * original sao pouco documentadas, logo
 * labirinto, 3 gemas, orcs, dragao na
 * saida, tempo, vidas e dois jogadores
 * sao adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 83, conjunto ZX 81 - MC 1000.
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

/* ---------------- o jogo: 3D WARRIOR ----------------
 * Labirinto pseudo-3D em primeira pessoa:
 * ache as 3 gemas, derrote os orcs e o
 * dragao que guarda a saida e escape
 * antes que o tempo acabe. A bussola
 * (seta no cabecalho) aponta o proximo
 * objetivo. Orc/dragao vizinho revida
 * com o tempo; gema devolve energia. */
#if defined(SG6)
#define COL_WALL   3
#define COL_WALL2  2
#define COL_FLOOR  0
#define COL_CEIL   2
#define COL_ORC    0
#define COL_DRAGON 3
#define COL_GEM    1
#define COL_DOOR   1
#define COL_SWORD  1
#define COL_DARK   4
#define COL_PANEL  4
#elif defined(MONO)
#define COL_WALL   0
#define COL_WALL2  1
#define COL_FLOOR  1
#define COL_CEIL   1
#define COL_ORC    0
#define COL_DRAGON 0
#define COL_GEM    0
#define COL_DOOR   0
#define COL_SWORD  0
#define COL_DARK   0
#define COL_PANEL  1
#else
#define COL_WALL   3
#define COL_WALL2  0
#define COL_FLOOR  0
#define COL_CEIL   2
#define COL_ORC    0
#define COL_DRAGON 3
#define COL_GEM    1
#define COL_DOOR   1
#define COL_SWORD  1
#define COL_DARK   2
#define COL_PANEL  2
#endif

#define MW 11
#define MH 11
#define NENEMY 4

static const char *const maze_rows[MH] = {
    "###########",
    "#....#....#",
    "#.##.#.##.#",
    "#.#.....#.#",
    "#.#.###.#.#",
    "#...#...#.#",
    "###.#.###.#",
    "#...#.....#",
    "#.###.###.#",
    "#....#....#",
    "###########"
};
/* direcoes 0=N 1=E 2=S 3=O */
static const int dir_x[4] = {0, 1, 0, -1};
static const int dir_y[4] = {-1, 0, 1, 0};

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, safe_up;
int dir_no, hp_no, gems_no, hint_dir, enemy_ahead;
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held, gem_mask;
static unsigned int timer_deadline, hit_deadline;
static int gem_x[3], gem_y[3], gem_got[3];
static int en_x[NENEMY], en_y[NENEMY];
static int en_hp[NENEMY], en_max[NENEMY];
static int p_score[2], p_lives[2];
static int p_level[2], p_mask[2];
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

static int is_wall(int x, int y)
{
    if (x < 0 || x >= MW || y < 0 || y >= MH)
        return 1;
    return maze_rows[y][x] == '#';
}

static int enemy_at(int x, int y)
{
    int i;
    for (i = 0; i < NENEMY; i++)
        if (en_hp[i] > 0 && en_x[i] == x
            && en_y[i] == y)
            return i;
    return -1;
}

static int is_exit(int x, int y)
{
    return x == 9 && y == 1;
}

static int exit_open(void)
{
    if (gems_no < 3) return 0;
    if (en_hp[3] > 0) return 0;
    return 1;
}

/* posicoes mudam com o nivel (3 conjuntos) */
static void setup_positions(void)
{
    static const int gx[3][3] =
        {{1, 9, 4}, {9, 1, 6}, {4, 9, 1}};
    static const int gy[3][3] =
        {{1, 9, 1}, {9, 1, 2}, {1, 9, 7}};
    static const int ex[3][3] =
        {{5, 9, 7}, {3, 9, 5}, {7, 3, 9}};
    static const int ey[3][3] =
        {{3, 5, 5}, {7, 5, 3}, {3, 7, 7}};
    int s = (level_no - 1) % 3;
    int i;
    for (i = 0; i < 3; i++) {
        gem_x[i] = gx[s][i];
        gem_y[i] = gy[s][i];
        en_x[i] = ex[s][i];
        en_y[i] = ey[s][i];
        en_max[i] = 1 + skill_mode + level_no;
        en_hp[i] = en_max[i];
    }
    en_x[3] = 8; en_y[3] = 1;      /* dragao */
    en_max[3] = 3 + skill_mode + level_no;
    en_hp[3] = en_max[3];
}

static void apply_mask(int mask)
{
    int i;
    gem_mask = mask;
    gems_no = 0;
    for (i = 0; i < 3; i++) {
        gem_got[i] = (mask >> i) & 1;
        if (gem_got[i]) gems_no++;
    }
}

/* BFS no labirinto (paredes bloqueiam;
 * inimigos e saida sao atravessaveis
 * para a bussola guiar ate eles) */
static unsigned char bfs_dist[MW * MH];
static unsigned char bfs_first[MW * MH];
static unsigned char bfs_queue[MW * MH];
static unsigned char wall_grid[MW * MH];
static int wall_ready;

static void bfs_run(void)
{
    static const int off[4] = {-MW, 1, MW, -1};
    int i, qh, qt, cur, d, ni;
    if (!wall_ready) {
        int x, y;
        wall_ready = 1;
        for (y = 0; y < MH; y++)
            for (x = 0; x < MW; x++)
                wall_grid[y * MW + x] =
                    maze_rows[y][x] == '#' ? 1 : 0;
    }
    for (i = 0; i < MW * MH; i++) {
        bfs_dist[i] = 255;
        bfs_first[i] = 255;
    }
    qh = 0; qt = 0;
    cur = player_y * MW + player_x;
    bfs_dist[cur] = 0;
    bfs_queue[qt++] = (unsigned char)cur;
    while (qh < qt) {
        cur = bfs_queue[qh++];
        for (d = 0; d < 4; d++) {
            ni = cur + off[d];
            if (wall_grid[ni]) continue;
            /* saida fechada nao e atalho */
            if (ni == MW + 9 && !exit_open())
                continue;
            if (bfs_dist[ni] != 255) continue;
            bfs_dist[ni] = bfs_dist[cur] + 1;
            if (bfs_dist[cur] == 0)
                bfs_first[ni] = (unsigned char)d;
            else
                bfs_first[ni] = bfs_first[cur];
            bfs_queue[qt++] = (unsigned char)ni;
        }
    }
}

static void sync_score(void)
{
    int i, best, bd, d;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    time_left = timer_no;
    /* objetivo: gema mais perto, depois
     * o dragao, depois a saida */
    bfs_run();
    target_x = 9; target_y = 1;
    best = -1; bd = 999;
    for (i = 0; i < 3; i++) {
        if (gem_got[i]) continue;
        d = bfs_dist[gem_y[i] * MW + gem_x[i]];
        if (d != 255 && d < bd) {
            bd = d; best = i;
        }
    }
    if (best >= 0) {
        target_x = gem_x[best];
        target_y = gem_y[best];
    } else if (en_hp[3] > 0) {
        target_x = en_x[3];
        target_y = en_y[3];
    }
    d = bfs_first[target_y * MW + target_x];
    hint_dir = d != 255 ? d : dir_no;
    /* frente livre? inimigo a frente? */
    {
        int fx = player_x + dir_x[dir_no];
        int fy = player_y + dir_y[dir_no];
        int e = enemy_at(fx, fy);
        enemy_ahead = e >= 0 ? en_hp[e] : 0;
        safe_up = 0;
        if (!is_wall(fx, fy) && e < 0) {
            if (!is_exit(fx, fy) || exit_open())
                safe_up = 1;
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

static const char dir_letters[5] = "NESO";

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + (int)hi_score * 11;
    int code2 = level_no * 101 + lives * 17
        + timer_no * 7 + cur_player * 1000
        + gems_no * 13 + hp_no * 31 + dir_no * 7
        + hint_dir * 3;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, "E", hp_no);
        pair(buf, "T", timer_no);
        pair(buf, "G", gems_no);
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
        pair(buf, "N", level_no);
        pair(buf, " V", lives);
        pair(buf, " E", hp_no);
        pair(buf, " T", timer_no);
        pair(buf, " G", gems_no);
        scat(buf, "/3 ");
        buf[slen(buf) + 1] = 0;
        buf[slen(buf)] = dir_letters[dir_no];
        scat(buf, ">");
        buf[slen(buf) + 1] = 0;
        buf[slen(buf)] = dir_letters[hint_dir];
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
        scat(buf, "GEMA! +ENERGIA");
    else if (msg_id == 2)
        scat(buf, "SAIDA! NIVEL+");
    else if (msg_id == 3)
        scat(buf, "SEM ENERGIA!");
    else if (msg_id == 4)
        scat(buf, "TEMPO ESGOTADO!");
    else if (msg_id == 5)
        scat(buf, "SAIDA FECHADA!");
    else if (msg_id == 6)
        scat(buf, "PAREDE!");
    else if (msg_id == 7)
        scat(buf, "AU! BATEU!");
    else if (msg_id == 8)
        scat(buf, "ACERTOU!");
    else if (msg_id == 9)
        scat(buf, "INIMIGO MORTO!");
    else if (msg_id == 10)
        scat(buf, "DRAGAO MORTO!");
    else if (msg_id == 11)
        scat(buf, "ATAQUE COM M!");
    else
        scat(buf, "ACHE 3 GEMAS!");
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

/* sprite centrado na celula a profundidade d */
static void draw_sprite(int kind, int d)
{
    static const int sw[5] = {40, 30, 22, 16, 12};
    static const int sbot[5] =
        {172, 154, 140, 130, 122};
    int w = sw[d];
    int h = w + w / 2;
    int x = 64 - w / 2;
    int y = sbot[d] - h;
    if (kind != 0)
        box_log(x - 6, y - 4, w + 12, h + 6,
                COL_PANEL);
    if (kind == 0) {            /* gema */
        int gw = w / 2;
        box_log(64 - gw / 2, sbot[d] - gw - 4,
                gw, gw, COL_GEM);
        box_log(64 - 2, sbot[d] - gw,
                4, 4, COL_CEIL);
    } else if (kind == 1) {     /* porta da saida */
        box_log(x, y, w, h, COL_DOOR);
        box_log(x + 4, y + 4, w - 8, h - 4,
                COL_PANEL);
        box_log(64 - 2, y + h / 2, 4, 4,
                COL_GEM);
    } else if (kind == 2) {     /* orc */
        box_log(x + w / 4, y, w / 2, w / 3,
                COL_ORC);              /* cabeca */
        box_log(x + w / 4 + 2, y + 3, 3, 3,
                COL_PANEL);            /* olhos */
        box_log(x + w - w / 4 - 5, y + 3, 3, 3,
                COL_PANEL);
        box_log(x, y + w / 3, w, h - w / 3,
                COL_ORC);              /* corpo */
        box_log(x + w / 4, y + h - 6, w / 2, 4,
                COL_WALL);             /* cinto */
    } else {                    /* dragao */
        box_log(x - w / 2, y + 4, w / 2, w / 3,
                COL_DRAGON);           /* asa esq */
        box_log(x + w, y + 4, w / 2, w / 3,
                COL_DRAGON);           /* asa dir */
        box_log(x + w / 4, y, w / 2, w / 3,
                COL_DRAGON);           /* cabeca */
        box_log(x + w / 4 + 2, y + 3, 3, 3,
                COL_PANEL);
        box_log(x + w - w / 4 - 5, y + 3, 3, 3,
                COL_PANEL);
        box_log(x, y + w / 3, w, h - w / 3,
                COL_DRAGON);
        box_log(x + w / 4, y + h - 8, w / 2, 5,
                COL_GEM);              /* barriga */
    }
}

/* vista pseudo-3D do corredor */
static void draw_view(void)
{
    static const int ix[6] = {2, 20, 34, 44, 52, 58};
    static const int top[6] =
        {24, 42, 56, 66, 74, 80};
    static const int bot[6] =
        {174, 156, 142, 132, 124, 118};
    int d, maxd, fx, fy, lx, ly, rx, ry;
    int ld, rd;
    box_log(0, 22, 128, 76, COL_CEIL);
    box_log(0, 98, 128, 78, COL_FLOOR);
    /* ate onde a vista alcanca */
    maxd = 4;
    for (d = 0; d < 5; d++) {
        fx = player_x + dir_x[dir_no] * (d + 1);
        fy = player_y + dir_y[dir_no] * (d + 1);
        if (is_wall(fx, fy)) {
            maxd = d;
            break;
        }
    }
    ld = (dir_no + 3) & 3;
    rd = (dir_no + 1) & 3;
    for (d = maxd; d >= 0; d--) {
        fx = player_x + dir_x[dir_no] * (d + 1);
        fy = player_y + dir_y[dir_no] * (d + 1);
        lx = fx + dir_x[ld];
        ly = fy + dir_y[ld];
        rx = fx + dir_x[rd];
        ry = fy + dir_y[rd];
        /* paredes laterais */
        if (is_wall(lx, ly))
            box_log(ix[d], top[d],
                    ix[d + 1] - ix[d],
                    bot[d] - top[d],
                    (d & 1) ? COL_WALL2 : COL_WALL);
        else
            box_log(ix[d], top[d],
                    ix[d + 1] - ix[d],
                    bot[d] - top[d], COL_DARK);
        if (is_wall(rx, ry))
            box_log(128 - ix[d + 1], top[d],
                    ix[d + 1] - ix[d],
                    bot[d] - top[d],
                    (d & 1) ? COL_WALL2 : COL_WALL);
        else
            box_log(128 - ix[d + 1], top[d],
                    ix[d + 1] - ix[d],
                    bot[d] - top[d], COL_DARK);
        if (is_wall(fx, fy)) {
            /* parede do fundo com tijolos */
            int yy;
            box_log(ix[d + 1], top[d + 1],
                    128 - 2 * ix[d + 1],
                    bot[d + 1] - top[d + 1],
                    COL_WALL);
            for (yy = top[d + 1] + 8;
                 yy < bot[d + 1] - 4; yy += 10)
                box_log(ix[d + 1] + 2, yy,
                        128 - 2 * ix[d + 1] - 4, 2,
                        COL_WALL2);
        } else {
            int e = enemy_at(fx, fy);
            int i, kind = -1;
            if (is_exit(fx, fy))
                kind = 1;
            for (i = 0; i < 3; i++)
                if (!gem_got[i] && gem_x[i] == fx
                    && gem_y[i] == fy)
                    kind = 0;
            if (e >= 0)
                kind = e == 3 ? 3 : 2;
            if (kind >= 0)
                draw_sprite(kind, d);
        }
    }
    /* espada e escudo em primeiro plano */
    box_log(96, 128, 6, 34, COL_SWORD);
    box_log(90, 158, 18, 5, COL_WALL);
    box_log(98, 163, 4, 10, COL_DARK);
    box_log(8, 136, 22, 30, COL_WALL);
    box_log(12, 140, 14, 22, COL_GEM);
    box_log(17, 146, 4, 10, COL_WALL);
}

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    sync_score();
    draw_view();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    setup_positions();
    apply_mask(0);
    player_x = 1; player_y = 9; dir_no = 0;
    hp_no = 12; timer_no = 60;
    sync_score();
    draw_view();
    draw_sprite(3, 1);
}

static void draw_title(void)
{
    static const char *const ls[8] = {"3D WARRIOR",
        "ZX81 1982", "NEW GENERATION",
        "ACHE 3 GEMAS", "MATE O DRAGAO",
        "A NIVEL 2 JOGAD", "M COMECA",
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
        "LABIRINTO 3D", "ACHE 3 GEMAS",
        "MATE O DRAGAO", "E ESCAPE",
        "O P VIRA", "A ANDA Z VOLTA",
        "M ATACA", "JOYSTICK E FOGO",
        "BUSSOLA NO TOPO",
        "GEMA DA ENERGIA", "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA BUSCA", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " SAIDAS ", cross_no);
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
        scat(buf, "MESTRE GUERREIRO");
    else if (score >= 300)
        scat(buf, "GUERREIRO");
    else
        scat(buf, "O DRAGAO VENCEU");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void respawn(void)
{
    player_x = 1;
    player_y = 9;
    dir_no = 0;
    hp_no = 12;
    timer_no = 80 - skill_mode * 10;
    timer_deadline = ticks + 368U;
    hit_deadline = ticks + 368U * 3U;
    prev_held = 0;
    setup_positions();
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
    lives = 3;
    level_no = 1;
    apply_mask(0);
    cur_player = 0;
    p_score[0] = 0;
    p_score[1] = 0;
    p_lives[0] = 3;
    p_lives[1] = 3;
    p_level[0] = 1;
    p_level[1] = 1;
    p_mask[0] = 0;
    p_mask[1] = 0;
    respawn();
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_mask[cur_player] = gem_mask;
}

static void load_player(int p)
{
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    apply_mask(p_mask[p]);
    respawn();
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
    box_log(44, 70, 40, 8, COL_DRAGON);
    box_log(44, 92, 40, 8, COL_DRAGON);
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
        respawn();
    else
        game_over();
}

static void escape_level(void)
{
    cross_no++;
    score += 100 + timer_no;
    level_no++;
    apply_mask(0);
    respawn();
    set_msg(2);
    tone_set(90, 9, 8);
    sync_score();
    draw_header();
}

static void check_gem(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (gem_got[i]) continue;
        if (gem_x[i] != player_x
            || gem_y[i] != player_y)
            continue;
        gem_got[i] = 1;
        gem_mask |= 1 << i;
        gems_no++;
        score += 50;
        hp_no += 4;
        if (hp_no > 16) hp_no = 16;
        set_msg(1);
        tone_set(128, 9, 6);
    }
}

static void try_move(int step)
{
    int nx, ny, e;
    nx = player_x + dir_x[dir_no] * step;
    ny = player_y + dir_y[dir_no] * step;
    if (is_wall(nx, ny)) {
        set_msg(6);
        tone_set(500, 7, 3);
        return;
    }
    e = enemy_at(nx, ny);
    if (e >= 0) {
        set_msg(11);
        tone_set(500, 7, 3);
        return;
    }
    if (is_exit(nx, ny) && !exit_open()) {
        set_msg(5);
        tone_set(500, 7, 3);
        return;
    }
    player_x = nx;
    player_y = ny;
    shots_no++;
    score += 1;
    tone_set(170, 7, 3);
    check_gem();
    sync_score();
    if (is_exit(nx, ny)) {
        escape_level();
        return;
    }
    draw_view();
    header2_cache = -30000;
    draw_header();
    draw_msg();
}

static void try_strike(void)
{
    int fx, fy, e;
    shots_no++;
    fx = player_x + dir_x[dir_no];
    fy = player_y + dir_y[dir_no];
    e = enemy_at(fx, fy);
    /* golpe da espada na tela */
    box_log(70, 96, 34, 6, COL_SWORD);
    if (e < 0) {
        set_msg(11);
        tone_set(300, 7, 3);
        draw_view();
        draw_msg();
        return;
    }
    en_hp[e]--;
    if (en_hp[e] <= 0) {
        hits_no++;
        if (e == 3) {
            score += 100;
            set_msg(10);
        } else {
            score += 30;
            set_msg(9);
        }
        tone_set(90, 9, 8);
    } else {
        score += 5;
        set_msg(8);
        tone_set(128, 9, 5);
    }
    sync_score();
    draw_view();
    header_cache = -30000;
    header2_cache = -30000;
    draw_header();
    draw_msg();
}

static void play_frame(int input)
{
    int held, edge, i, e;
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
        dir_no = (dir_no + 3) & 3;
        shots_no++;
        tone_set(220, 7, 3);
        sync_score();
        draw_view();
        header2_cache = -30000;
        draw_header();
        draw_msg();
    } else if (edge & 2) {
        dir_no = (dir_no + 1) & 3;
        shots_no++;
        tone_set(220, 7, 3);
        sync_score();
        draw_view();
        header2_cache = -30000;
        draw_header();
        draw_msg();
    } else if (edge & 4)
        try_move(1);
    else if (edge & 8)
        try_move(-1);
    else if (edge & 16)
        try_strike();
    if (game_state != 2)
        return;
    /* inimigo vizinho revida com o tempo */
    e = -1;
    for (i = 0; i < 4; i++) {
        int n = enemy_at(player_x + dir_x[i],
                         player_y + dir_y[i]);
        if (n >= 0) e = n;
    }
    if (e >= 0) {
        if ((int)(ticks - hit_deadline) >= 0) {
            hit_deadline = ticks
                + (unsigned int)(368 * (5 - skill_mode));
            hp_no -= e == 3 ? 2 : 1;
            set_msg(7);
            ay_noise(12, 8);
            noise_on = 1;
            tone_set(500, 9, 6);
            if (hp_no <= 0) {
                hp_no = 0;
                sync_score();
                die(3);
                return;
            }
            sync_score();
            header2_cache = -30000;
            draw_header();
            draw_msg();
        }
    } else
        hit_deadline = ticks
            + (unsigned int)(368 * (5 - skill_mode));
    /* tempo por vida, pelo relogio */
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
    /* sem sync_score aqui: o BFS da bussola
     * so roda quando algo muda, senao o
     * quadro fica longo e engole teclas */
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
    round_no = 8303;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 60;
    player_x = 1;
    player_y = 9;
    dir_no = 0;
    hp_no = 12;
    gems_no = 0;
    target_x = 1;
    target_y = 1;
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
