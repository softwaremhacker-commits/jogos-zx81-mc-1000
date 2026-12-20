/*
 * TROJAN DRAGON ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Metaphor:
 * ReFantazio (Atlus, 2024, PS4/PS5/Xbox
 * Series/PC), sem edicao ZX81. O substituto
 * e TROJAN DRAGON (Fawkes Computing, 1983,
 * na fita Gamestape 1), confirmado para o
 * ZX81 com 16K e ainda nao convertido neste
 * conjunto (slug "trojan-dragon" ausente dos
 * 328 titulos do repositorio e reservado na
 * sequencia 83). Recriacao original do
 * genero publico (defesa de castelo), sem
 * ROM, codigo ou arte copiados: o bruxo
 * manda homens pela ponte levadica e pelo
 * dorso do dragao de madeira ate as ameias;
 * baixe a ponte para os reforcos aliados
 * (bandeira) entrarem, levante para os
 * inimigos (elmo) cairem no fosso e derrube
 * flechas nos escaladores. Cota de aliados
 * por cerco, tempo, 3 vidas, recorde, tres
 * niveis de habilidade e dois jogadores
 * alternando a cada vida perdida sao
 * adaptacoes declaradas.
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

/* ---------------- o jogo: TROJAN DRAGON ---------------
 * TROJAN DRAGON (Fawkes Computing, 1983,
 * Gamestape 1), ZX81 com 16K: defender o
 * castelo do bruxo, que manda homens em
 * duas direcoes -- pela ponte levadica e
 * pelo dorso do dragao de madeira ate as
 * ameias. Baixar a ponte para os reforcos
 * aliados entrarem, levantar para os
 * inimigos cairem no fosso e atirar nos
 * escaladores. Adaptacoes declaradas:
 * aliado com bandeira, inimigo de elmo,
 * flecha derrubada das ameias, cota de
 * aliados por cerco, tempo por vida,
 * 3 vidas, recorde, tres niveis de
 * habilidade e dois jogadores alternando
 * a cada vida perdida. */
#if defined(SG6)
#define COL_FACE    2
#define COL_LEDGE   0
#define COL_CLIMBER 1
#define COL_CLUE    1
#define COL_ROCK    3
#define COL_SNOW    1
#define COL_BASE    2
#elif defined(MONO)
#define COL_FACE    0
#define COL_LEDGE   0
#define COL_CLIMBER 0
#define COL_CLUE    0
#define COL_ROCK    0
#define COL_SNOW    1
#define COL_BASE    1
#else
#define COL_FACE    1
#define COL_LEDGE   0
#define COL_CLIMBER 1
#define COL_CLUE    1
#define COL_ROCK    3
#define COL_SNOW    1
#define COL_BASE    2
#endif

#define MAXMEN 6

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int players_mode, cur_player;
int timer_no, cross_no, safe_up, climb_row;
int clues_no, clue_row, clue_x;
int bridge_down, allies_no, quota_no;
int next_kind, next_x, climber_x, climber_on;
int arrow_on;
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held, spawn_no;
static int arrow_x, arrow_y, prev_arrow_y;
static int prev_player_x;
static unsigned int timer_deadline, next_spawn_tick;
static int man_x[MAXMEN], man_y[MAXMEN];
static int man_state[MAXMEN], man_kind[MAXMEN];
static int man_px[MAXMEN], man_py[MAXMEN];
static int man_fy[MAXMEN];
static unsigned int man_tick[MAXMEN];
static int p_score[2], p_lives[2];
static int p_level[2], p_mask[2];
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

static void draw_castle(void)
{
    int x;
    box_log(100, 34, 28, 146, COL_FACE);
    for (x = 100; x < 128; x += 8)
        box_log(x, 26, 6, 8, COL_FACE);
    box_log(106, 138, 16, 42, COL_BASE);
    box_log(109, 132, 10, 6, COL_BASE);
    box_log(110, 58, 8, 14, COL_BASE);
    box_log(110, 92, 8, 14, COL_BASE);
    box_log(102, 44, 24, 3, COL_ROCK);
    box_log(102, 118, 24, 3, COL_ROCK);
}

static void draw_dragon(void)
{
    int i, x, y;
    for (i = 0; i < 11; i++) {
        x = 4 + i * 8;
        y = 128 - i * 8;
        box_log(x, y, 13, 8, COL_ROCK);
        box_log(x + 2, y + 6, 9, 2, COL_SNOW);
    }
    box_log(86, 36, 16, 11, COL_ROCK);
    box_log(98, 42, 6, 4, COL_ROCK);
    box_log(90, 39, 3, 3, COL_SNOW);
    box_log(86, 30, 4, 7, COL_SNOW);
    box_log(38, 78, 18, 5, COL_ROCK);
    box_log(44, 70, 10, 8, COL_ROCK);
    box_log(14, 136, 6, 16, COL_ROCK);
    box_log(58, 104, 6, 16, COL_ROCK);
    box_log(0, 132, 8, 5, COL_ROCK);
}

static void draw_ground(void)
{
    box_log(0, 160, 64, 20, COL_LEDGE);
    box_log(64, 160, 36, 20, COL_BASE);
    box_log(70, 166, 8, 2, COL_SNOW);
    box_log(84, 172, 8, 2, COL_SNOW);
    box_log(0, 156, 18, 4, COL_LEDGE);
}

static void draw_bridge(void)
{
    int x;
    if (bridge_down) {
        box_log(94, 118, 6, 40, C_BG);
        box_log(62, 154, 40, 6, COL_FACE);
        for (x = 66; x < 100; x += 8)
            box_log(x, 154, 2, 6, COL_ROCK);
    } else {
        box_log(62, 154, 38, 6, C_BG);
        box_log(64, 160, 36, 4, COL_BASE);
        box_log(94, 118, 6, 40, COL_FACE);
        box_log(94, 126, 6, 2, COL_ROCK);
        box_log(94, 140, 6, 2, COL_ROCK);
    }
}

static void draw_wizard(void)
{
    box_log(2, 128, 8, 18, COL_ROCK);
    box_log(3, 122, 6, 6, COL_SNOW);
    box_log(2, 116, 8, 5, COL_ROCK);
    box_log(5, 110, 3, 7, COL_ROCK);
    box_log(11, 118, 2, 28, COL_SNOW);
    box_log(10, 114, 4, 4, COL_SNOW);
}

static void draw_archer_at(int x)
{
    box_log(x + 4, 20, 5, 6, COL_SNOW);
    box_log(x + 3, 26, 6, 10, COL_CLIMBER);
    box_log(x, 24, 2, 10, COL_ROCK);
}

static void draw_man_at(int x, int y, int kind)
{
    unsigned char body;
    body = kind ? COL_CLUE : COL_ROCK;
    box_log(x + 4, y, 4, 4, COL_SNOW);
    box_log(x + 3, y + 4, 6, 10, body);
    if (kind) {
        box_log(x + 9, y - 4, 2, 10, COL_SNOW);
        box_log(x + 11, y - 4, 5, 4, COL_SNOW);
    } else {
        box_log(x + 3, y - 2, 6, 3, COL_BASE);
        box_log(x + 5, y - 5, 2, 3, COL_BASE);
    }
}

static void draw_static(void)
{
    draw_dragon();
    draw_ground();
    draw_bridge();
    draw_castle();
    draw_wizard();
}

static void underlay(int x, int y)
{
    int i, k;
    if (y > 130) {
        if (x < 64)
            box_log(x, 160, 64 - x > 17 ? 17 : 64 - x,
                    20, COL_LEDGE);
        if (x + 17 > 64 && x < 100)
            box_log(x > 64 ? x : 64, 160,
                    (x + 17 > 100 ? 100 : x + 17)
                    - (x > 64 ? x : 64), 20, COL_BASE);
        if (bridge_down && x + 17 > 62 && x < 102)
            box_log(x > 62 ? x : 62, 154,
                    (x + 17 > 102 ? 102 : x + 17)
                    - (x > 62 ? x : 62), 6, COL_FACE);
        if (x + 17 > 100) {
            box_log(100, 130, 28, 50, COL_FACE);
            box_log(106, 138, 16, 42, COL_BASE);
        }
    } else {
        i = x >> 3;
        for (k = i - 1; k <= i + 1; k++) {
            if (k < 0 || k > 10)
                continue;
            box_log(4 + k * 8, 128 - k * 8, 13, 8,
                    COL_ROCK);
        }
        if (x > 76) {
            box_log(86, 36, 16, 11, COL_ROCK);
            box_log(90, 39, 3, 3, COL_SNOW);
        }
    }
}

static void draw_men(void)
{
    int i;
    for (i = 0; i < MAXMEN; i++) {
        if (!man_state[i])
            continue;
        if (man_px[i] == man_x[i]
            && man_py[i] == man_y[i])
            continue;
        draw_man_at(man_x[i], man_y[i], man_kind[i]);
        man_px[i] = man_x[i];
        man_py[i] = man_y[i];
    }
}

static void erase_dynamic(void)
{
    int i;
    for (i = 0; i < MAXMEN; i++) {
        if (man_px[i] < 0)
            continue;
        if (man_state[i]
            && man_px[i] == man_x[i]
            && man_py[i] == man_y[i])
            continue;
        box_log(man_px[i], man_py[i] - 6, 17, 21,
                C_BG);
        underlay(man_px[i], man_py[i]);
        man_px[i] = -1;
    }
    if (prev_player_x >= 0
        && prev_player_x != player_x) {
        box_log(prev_player_x, 19, 13, 18, C_BG);
        if (prev_player_x > 76) {
            box_log(86, 36, 16, 11, COL_ROCK);
            box_log(100, 26, 28, 8, COL_FACE);
        }
        prev_player_x = -1;
    }
}

static void draw_dynamic(void)
{
    draw_men();
    if (prev_player_x != player_x) {
        draw_archer_at(player_x);
        prev_player_x = player_x;
    }
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    time_left = timer_no;
    clues_no = allies_no;
    clue_x = allies_no;
    clue_row = quota_no;
    safe_up = bridge_down;
    climb_row = quota_no - allies_no;
    next_kind = -1;
    next_x = 0;
    climber_on = 0;
    climber_x = player_x;
    for (i = 0; i < MAXMEN; i++) {
        if (man_state[i] == 1 && man_x[i] < 64
            && man_x[i] >= next_x) {
            next_x = man_x[i];
            next_kind = man_kind[i];
        }
        if (man_state[i] == 2
            && man_x[i] >= climber_x) {
            climber_on = 1;
            climber_x = man_x[i];
        }
    }
    if (!climber_on)
        climber_x = player_x;
    target_x = climber_x;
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
        + allies_no * 13 + bridge_down * 31;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, "N", level_no);
        pair(buf, "V", lives);
        pair(buf, "T", timer_no);
        pair(buf, "A", allies_no);
        scat(buf, "/");
        pair(buf, "", quota_no);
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
        pair(buf, " T", timer_no);
        pair(buf, " ALIADOS ", allies_no);
        scat(buf, "/");
        pair(buf, "", quota_no);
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
        scat(buf, "ALIADO ENTROU!");
    else if (msg_id == 2)
        scat(buf, "INIMIGO NO FOSSO");
    else if (msg_id == 3)
        scat(buf, "ESCALADOR CAIU!");
    else if (msg_id == 4)
        scat(buf, "CERCO VENCIDO!");
    else if (msg_id == 5)
        scat(buf, "INIMIGO ENTROU!");
    else if (msg_id == 6)
        scat(buf, "TEMPO ESGOTADO!");
    else if (msg_id == 7)
        scat(buf, "ALIADO CAIU!");
    else if (msg_id == 8)
        scat(buf, "PONTE LEVANTADA");
    else if (msg_id == 9)
        scat(buf, "PONTE BAIXADA");
    else if (msg_id == 10)
        scat(buf, "AMEIAS TOMADAS!");
    else
        scat(buf, "DEFENDA!");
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
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_static();
    draw_dynamic();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    bridge_down = 1;
    draw_static();
    draw_archer_at(56);
    draw_man_at(30, 146, 1);
    draw_man_at(44, 82, 0);
}

static void draw_title(void)
{
    static const char *const ls[8] = {"TROJAN DRAGON",
        "ZX81 1983", "FAWKES",
        "DEFENDA O", "CASTELO",
        "A NIVEL 2 JOGAD", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
#ifndef SG6
    draw_scene();
#endif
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
        "O P ARQUEIRO", "A LEVANTA PONTE",
        "Z BAIXA PONTE", "M FLECHA",
        "ALIADO BANDEIRA", "INIMIGO ELMO",
        "PONTE BAIXA P/", "ALIADO ENTRAR",
        "LEVANTE P/", "INIMIGO CAIR",
        "T TITULO"};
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
    panel_line(4, "CASTELO CAIU", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " CERCOS ", cross_no);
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
        scat(buf, "DEFENSOR REAL!");
    else if (score >= 300)
        scat(buf, "CAVALEIRO");
    else
        scat(buf, "O BRUXO VENCEU");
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
    int i;
    quota_no = 3 + level_no;
    if (quota_no > 7) quota_no = 7;
    player_x = 56;
    player_y = 22;
    prev_player_x = -1;
    bridge_down = 1;
    arrow_on = 0;
    prev_arrow_y = -1;
    spawn_no = 0;
    timer_no = 90 - skill_mode * 15;
    timer_deadline = ticks + 368U;
    next_spawn_tick = ticks + 180U;
    prev_held = 0;
    for (i = 0; i < MAXMEN; i++) {
        man_state[i] = 0;
        man_px[i] = -1;
    }
    msg_id = 0;
    game_state = 2;
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(19830 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    lives = 3;
    level_no = 1;
    allies_no = 0;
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
    p_mask[cur_player] = allies_no;
}

static void load_player(int p)
{
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    allies_no = p_mask[p];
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
    box_log(player_x, 20, 13, 17, C_BG);
    box_log(player_x + 1, 28, 11, 3, COL_CLIMBER);
    box_log(player_x + 1, 33, 11, 3, COL_CLIMBER);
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

static void level_complete(void)
{
    hits_no++;
    cross_no++;
    score += 100 + timer_no;
    level_no++;
    allies_no = 0;
    respawn();
    set_msg(4);
    tone_set(90, 9, 8);
    sync_score();
    draw_header();
}

static void set_bridge(int down)
{
    int i;
    if (bridge_down == down)
        return;
    bridge_down = down;
    draw_bridge();
    for (i = 0; i < MAXMEN; i++)
        if (man_py[i] > 130)
            man_px[i] = -1;
    draw_dynamic();
    set_msg(down ? 9 : 8);
    tone_set(down ? 220 : 330, 8, 4);
    sync_score();
    header2_cache = -30000;
    draw_header();
}

static void spawn_man(void)
{
    /* padrao do cerco: aliado, inimigo,
     * escalador, inimigo, aliado... */
    static const int pat_kind[8] =
        {1, 0, 0, 0, 1, 0, 0, 1};
    static const int pat_route[8] =
        {1, 1, 2, 1, 1, 2, 1, 1};
    int i, idx, climbers;
    idx = spawn_no & 7;
    spawn_no++;
    climbers = 0;
    for (i = 0; i < MAXMEN; i++)
        if (man_state[i] == 2)
            climbers++;
    for (i = 0; i < MAXMEN; i++) {
        if (man_state[i])
            continue;
        man_kind[i] = pat_kind[idx];
        man_state[i] = pat_route[idx];
        if (man_state[i] == 2 && climbers >= 2) {
            man_state[i] = 1;
            man_kind[i] = 0;
        }
        man_tick[i] = ticks;
        man_px[i] = -1;
        if (man_state[i] == 2) {
            man_x[i] = 6;
            man_y[i] = 110;
        } else {
            man_x[i] = 16;
            man_y[i] = 146;
        }
        return;
    }
}

static void update_men(void)
{
    int i, div, divc, p;
    unsigned int elapsed, interval;
    if ((int)(ticks - next_spawn_tick) >= 0) {
        spawn_man();
        interval = (unsigned int)(1150
            - skill_mode * 120 - level_no * 30);
        if ((int)interval < 650) interval = 650U;
        next_spawn_tick = ticks + interval;
    }
    div = 20 - skill_mode * 2;
    if (level_no > 2) div--;
    if (div < 10) div = 10;
    divc = 36 - skill_mode * 3;
    if (level_no > 2) divc -= 2;
    if (divc < 18) divc = 18;
    for (i = 0; i < MAXMEN; i++) {
        if (!man_state[i])
            continue;
        elapsed = ticks - man_tick[i];
        if (man_state[i] == 1) {
            man_x[i] = 16 + (int)(elapsed
                / (unsigned int)div);
            man_y[i] = 146;
            if (man_x[i] >= 62 && !bridge_down) {
                man_state[i] = 3;
                man_x[i] = 66;
                man_fy[i] = 146;
                man_tick[i] = ticks;
                if (man_kind[i]) {
                    set_msg(7);
                    tone_set(500, 8, 5);
                } else {
                    score += 20;
                    set_msg(2);
                    tone_set(170, 8, 4);
                }
                header_cache = -30000;
                draw_header();
            } else if (man_x[i] >= 100) {
                man_state[i] = 0;
                man_x[i] = 100;
                if (man_kind[i]) {
                    allies_no++;
                    score += 30;
                    set_msg(1);
                    tone_set(128, 9, 5);
                    sync_score();
                    header_cache = -30000;
                    header2_cache = -30000;
                    draw_header();
                    if (allies_no >= quota_no) {
                        level_complete();
                        return;
                    }
                } else {
                    erase_dynamic();
                    draw_dynamic();
                    die(5);
                    return;
                }
            }
        } else if (man_state[i] == 2) {
            p = (int)(elapsed / (unsigned int)divc);
            if (p >= 100) {
                man_state[i] = 0;
                erase_dynamic();
                draw_dynamic();
                die(10);
                return;
            }
            man_x[i] = 6 + p * 82 / 100;
            man_y[i] = 110 - p * 72 / 100;
        } else {
            man_y[i] = man_fy[i] + (int)(elapsed / 6U);
            if (man_y[i] > 170)
                man_state[i] = 0;
        }
    }
    erase_dynamic();
    draw_dynamic();
}

static void update_arrow(void)
{
    int i, dx, dy;
    if (!arrow_on)
        return;
    box_log(arrow_x - 1, arrow_y, 4, 8, C_BG);
    arrow_y += 6;
    if (arrow_y > 172) {
        arrow_on = 0;
        prev_arrow_y = -1;
        return;
    }
    for (i = 0; i < MAXMEN; i++) {
        if (man_state[i] != 1 && man_state[i] != 2)
            continue;
        dx = arrow_x - man_x[i] - 5;
        if (dx < 0) dx = -dx;
        dy = arrow_y - man_y[i];
        if (dx <= 11 && dy >= -8 && dy <= 14) {
            arrow_on = 0;
            man_state[i] = 3;
            man_fy[i] = man_y[i];
            man_tick[i] = ticks;
            if (man_kind[i]) {
                set_msg(7);
                tone_set(500, 8, 5);
            } else {
                score += 25;
                set_msg(3);
                tone_set(128, 9, 5);
            }
            header_cache = -30000;
            draw_header();
            return;
        }
    }
    box_log(arrow_x, arrow_y, 2, 7, COL_SNOW);
    box_log(arrow_x - 1, arrow_y, 4, 2, COL_ROCK);
    prev_arrow_y = arrow_y;
}

static void play_frame(int input)
{
    int held, edge;
    /* O/P arqueiro, A levanta a ponte,
     * Z baixa (Q e o baixo do joystick),
     * M/fogo derruba a flecha */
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
    /* arqueiro anda enquanto a tecla esta
     * segurada; ponte e flecha sao por toque */
    if (held & 1) {
        player_x -= 2;
        if (player_x < 4) player_x = 4;
    } else if (held & 2) {
        player_x += 2;
        if (player_x > 108) player_x = 108;
    }
    if (edge & 4)
        set_bridge(0);
    else if (edge & 8)
        set_bridge(1);
    else if (edge & 16) {
        if (!arrow_on) {
            arrow_on = 1;
            arrow_x = player_x + 5;
            arrow_y = 36;
            prev_arrow_y = -1;
            shots_no++;
            tone_set(90, 8, 3);
        }
    }
    if (game_state != 2)
        return;
    /* homens e flecha pelo relogio (ticks),
     * nao pelo numero de quadros: o ritmo
     * e o mesmo nas tres versoes */
    update_men();
    if (game_state != 2)
        return;
    update_arrow();
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no--;
        timer_deadline += 368U;
        if (timer_no <= 0) {
            timer_no = 0;
            die(6);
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
    round_no = 8301;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 60;
    allies_no = 0;
    quota_no = 4;
    bridge_down = 1;
    player_x = 56;
    player_y = 22;
    prev_player_x = -1;
    arrow_on = 0;
    prev_arrow_y = -1;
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
