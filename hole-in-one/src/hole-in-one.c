/*
 * HOLE IN ONE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * THE EXPANSE: OSIRIS REBORN
 * (Owlcat Games), RPG de acao para
 * PlayStation 5, Windows e Xbox
 * Series X|S, lancamento em 2027,
 * sem edicao ZX81 nas descricoes
 * publicas. O substituto e
 * HOLE IN ONE, edicao ZX81 da
 * Novus Software (1983) confirmada
 * em descricoes publicas (lista de
 * jogos ZX81). Titulo e slug
 * hole-in-one conferidos com grep -i
 * contra todas as pastas do
 * repositorio (414 titulos) e contra
 * o CATALOGO-ZX81.md: ausentes dos
 * dois (so Black Holes, outro jogo).
 * Pasta reservada com mkdir na
 * sequencia 105, sem colidir com as
 * outras pastas da sequencia.
 * Recriacao original: campo, desenho
 * e codigo proprios, sem ROM, codigo
 * ou arte copiados. Regras: golfe
 * visto de cima, 9 ou 18 buracos
 * (tecla 2), mira em 16 direcoes,
 * forca 1-20, vento por nivel
 * (tecla A gira 0-3), areia freia,
 * agua pune +1 e devolve a bola,
 * arvore para, limite de 10 tacadas
 * por buraco, cartao com total x par.
 * Teclado O/P mira, A/Z forca, M
 * tacada; joystick 1 mira/forca e
 * fogo tacada (Q=baixo). 0 volta ao
 * titulo. Quem comeca escolhe o
 * controle.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 105, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, painel em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos.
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
/* CG6: espaco azul, texto amarelo */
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
    ld      (hl), 0xAA  /* ceu azul CG6 */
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
    ld      (hl), 0x00  /* fundo preto SG6 */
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

static const unsigned int font[45] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38
};

static unsigned int glyph_for(char ch)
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
    unsigned int g;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 3)) & 7) & (4 >> col)) {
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
        unsigned int g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 6)) & 7) & (4 >> col))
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
static unsigned int ev_prev_lo, ev_prev_hi;
int ev_char;

/* matriz completa: letras p/ adivinhar e
 * digitar a palavra secreta, mais H/M/9/T/
 * espaco/ENTER/A/Z/2/0/] (apaga) */
static void poll_input(void)
{
    static const unsigned char latch[39] =
        {0xFE,0xDF,0xFD,0xEF,0xEF,0xF7,0xFD,0xFB,0xFB,0xFE,0xDF,0xFB,0xF7,0xEF,0xDF,0xBF,0x7F,0xFD,0xFB,0xF7,0xEF,0xBF,0x7F,0xFE,0xFD,0xFB,0xF7,0xDF,0xBF,0x7F,0xFE,0xFD,0xFD,0xF7,0xEF,0xDF,0xBF,0x7F,0xFE};
    static const unsigned char mask[39] =
        {0x02,0x02,0x20,0x04,0x08,0x08,0x01,0x08,0x10,0x10,0x08,0x01,0x01,0x01,0x01,0x01,0x01,0x02,0x02,0x02,0x02,0x02,0x02,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x08,0x08,0x10,0x10,0x10,0x10,0x10,0x10,0x20};
    static const char chars[39] =
        {'H','M','9','T','\\','[','A','Z','2','0',']','B','C','D','E','F','G','I','J','K','L','N','O','P','Q','R','S','U','V','W','X','Y','1','3','4','5','6','7','8'};
    unsigned int cur_lo = 0, cur_hi = 0;
    int i;
    for (i = 0; i < 39; i++)
        if (scan_line(latch[i]) & mask[i]) {
            if (i < 16)
                cur_lo |= (unsigned int)(1 << i);
            else
                cur_hi |= (unsigned int)(1 << (i - 16));
        }
    ev_char = 0;
    for (i = 0; i < 39; i++) {
        unsigned int cur = i < 16 ? cur_lo : cur_hi;
        unsigned int prev = i < 16 ? ev_prev_lo : ev_prev_hi;
        int bit = i < 16 ? i : i - 16;
        if ((cur & (1 << bit)) && !(prev & (1 << bit))) {
            ev_char = chars[i];
            break;
        }
    }
    ev_prev_lo = cur_lo;
    ev_prev_hi = cur_hi;
}

static void input_reset(void)
{
    ev_prev_lo = 0;
    ev_prev_hi = 0;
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


/* ---------------- o jogo: LYNCHMOB ----------------
 * Forca com arbitro: palavra secreta
 * digitada escondida (2 a 6 jogadores)
 * ou sorteada com dica no solo.

/* ---------------- o jogo: HOLE IN ONE ----------------
 * Golfe em 9 ou 18 buracos, vista de cima:
 * mira em 16 direcoes, forca 1-20, vento,
 * areia freia, agua pune e devolve, arvore
 * para a bola. Cenario, desenho e codigo
 * originais. */
#if defined(SG6)
#define COL_FAIR 0
#define COL_GREEN 1
#define COL_BALL 1
#define COL_FLAG 3
#define COL_SAND 1
#define COL_WATER 2
#define COL_TREE 0
#define COL_LINE 1
#define COL_DARK 4
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_FAIR 1
#define COL_GREEN 1
#define COL_BALL 0
#define COL_FLAG 0
#define COL_SAND 0
#define COL_WATER 0
#define COL_TREE 0
#define COL_LINE 0
#define COL_DARK 0
#else
/* CG6: fairway verde, green e areia
 * amarelos, bola amarela, bandeira e
 * arvores vermelhas, agua azul */
#define COL_FAIR 0
#define COL_GREEN 1
#define COL_BALL 1
#define COL_FLAG 3
#define COL_SAND 1
#define COL_WATER 2
#define COL_TREE 3
#define COL_LINE 1
#define COL_DARK 2
#endif

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, exit_open;
int phase_no, kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no, exit_x, exit_y, treasure_left, facing_no;
int guard_no, reveal_no, lamp_left;
int speed_no, dist_no, scroll_no;
int treasure_x[3], treasure_y[3];
int treasure_state[3];
int guard_x[4], guard_y[4];
int guard_state[4];
int guard_speed[4];
unsigned char maze_cells[221];
int curve_no, curve_target, seg_no;
int spawn_no, invuln_no, boost_no;
int ball_vx, ball_vy, swing_no, pause_no;
int runs_last, stance_no, advance_no;
int ebul_x[3], ebul_y[3], ebul_state[3];
int p_score[6];
static int tone_timer, noise_on;
static int prev_held;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
    if (x < 0) { w += x; x = 0; }
    if (x + w > 128) w = 128 - x;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    {
        int ew, eh;
        ew = (w + 1) >> 1;
        if (ew < 1) ew = 1;
        eh = (h + 3) >> 2;
        if (eh < 1) eh = 1;
        rect_el(x >> 1, y >> 2, ew, eh, c);
    }
#else
    rect(x, y, w, h, c);
#endif
}

static void txt_log(int x, int y, const char *s,
                    unsigned char c, int scale)
{
#ifdef SG6
    (void)scale;
    draw_text_xy(x >> 1, y >> 2, s, c, 1);
#else
    draw_text_xy(x, y, s, c, scale);
#endif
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

/* dados dos 9 buracos (desenho proprio):
 * tee, buraco, par, vento, fairway,
 * areia, agua, 2 arvores, mira inicial */
static const unsigned char tee_x[9] =
    {64, 30, 100, 64, 24, 104, 64, 36, 92};
static const unsigned char tee_y[9] =
    {160, 160, 160, 164, 150, 150, 164, 164, 164};
static const unsigned char hole_x[9] =
    {64, 92, 36, 64, 104, 28, 30, 96, 40};
static const unsigned char hole_y[9] =
    {40, 48, 52, 36, 56, 60, 44, 40, 44};
static const unsigned char hole_par[9] =
    {3, 4, 4, 5, 4, 4, 3, 4, 5};
static const signed char wind_x[9] =
    {0, 1, -1, 0, 2, -2, 1, -1, 0};
static const signed char wind_y[9] =
    {0, 0, 1, -1, 0, 1, -1, 0, 1};
static const unsigned char fair_x[9] =
    {44, 24, 28, 40, 20, 24, 24, 28, 32};
static const unsigned char fair_w[9] =
    {40, 80, 76, 48, 88, 84, 72, 76, 68};
static const unsigned char sand_x[9] =
    {84, 56, 60, 88, 60, 56, 76, 60, 84};
static const unsigned char sand_y[9] =
    {90, 96, 100, 84, 104, 96, 92, 100, 88};
static const unsigned char water_x[9] =
    {20, 96, 16, 16, 16, 96, 16, 16, 16};
static const unsigned char water_y[9] =
    {70, 120, 76, 110, 80, 116, 120, 72, 104};
static const unsigned char tree_x[9] =
    {30, 44, 84, 34, 44, 84, 88, 48, 76};
static const unsigned char tree_y[9] =
    {120, 72, 72, 120, 88, 84, 76, 84, 120};
static const unsigned char tree2_x[9] =
    {96, 76, 52, 92, 76, 44, 52, 80, 52};
static const unsigned char tree2_y[9] =
    {60, 128, 128, 64, 128, 128, 128, 128, 72};
static const unsigned char aim0[9] =
    {0, 2, 14, 0, 2, 14, 15, 1, 15};
static const signed char dir_x[16] =
    {0, 2, 3, 4, 4, 4, 3, 2, 0, -2, -3, -4, -4, -4, -3, -2};
static const signed char dir_y[16] =
    {-4, -4, -3, -2, 0, 2, 3, 4, 4, 4, 3, 2, 0, -2, -3, -4};

static int hole_no, holes_total, par_total;
static int strokes_hole, strokes_total;
static int ball_x, ball_y, prev_x, prev_y;
static int ball_fx, ball_fy;
static int aim_no, power_no, roll_steps, roll_total;
static int roll_dx, roll_dy, sand_hit, msg_code;
static int water_pen, birdies_no, holed_no;
static int drawn_x, drawn_y;

static void tone_set(int period, int vol, int frames);
static int cur_idx(void)
{
    return (hole_no - 1) % 9;
}

static void sync_score(void)
{
    int i, dx, dy;
    i = cur_idx();
    score = (unsigned int)strokes_total;
    if (score > hi_score)
        hi_score = score;
    round_no = 10500 + hole_no;
    level_no = hole_no;
    quota_no = hole_par[i];
    shots_no = strokes_hole;
    hits_no = strokes_total;
    player_x = ball_x;
    player_y = ball_y;
    target_x = hole_x[i];
    target_y = hole_y[i];
    exit_x = target_x;
    exit_y = target_y;
    facing_no = aim_no;
    curve_no = aim_no;
    speed_no = power_no;
    seg_no = power_no;
    phase_no = game_state;
    lives = holes_total - hole_no + 1;
    if (lives < 0)
        lives = 0;
    time_left = 10 - strokes_hole;
    if (time_left < 0)
        time_left = 0;
    timer_no = time_left;
    cell_x = wind_x[i] * skill_mode;
    enemy_no = wind_y[i] * skill_mode;
    guard_no = sand_hit;
    deaths = water_pen;
    kills_no = birdies_no;
    treasure_got = holed_no;
    spawn_no = par_total;
    dist_no = strokes_total - par_total;
    dx = target_x - ball_x;
    if (dx < 0)
        dx = -dx;
    dy = target_y - ball_y;
    if (dy < 0)
        dy = -dy;
    treasure_left = dx + dy;
    lamp_left = roll_steps;
    ball_vx = roll_dx;
    ball_vy = roll_dy;
    stance_no = msg_code;
    scroll_no = frame_no;
    exit_open = holed_no;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void draw_hud(void)
{
    char buf[24];
    int i;
    i = cur_idx();
    buf[0] = 0;
#ifdef SG6
    pair(buf, "B", hole_no);
    pair(buf, " P", hole_par[i]);
    pair(buf, " T", strokes_hole);
#else
    pair(buf, "BURACO ", hole_no);
    pair(buf, " PAR ", hole_par[i]);
    pair(buf, " TAC ", strokes_hole);
#endif
    txt_log(2, 2, buf, COL_LINE, 1);
    buf[0] = 0;
#ifdef SG6
    pair(buf, "TOT ", strokes_total);
    pair(buf, " V", wind_x[i] * skill_mode);
#else
    pair(buf, "TOTAL ", strokes_total);
    pair(buf, " VENTO ", wind_x[i] * skill_mode);
#endif
    txt_log(2, 10, buf, COL_LINE, 1);
    /* barra de forca no rodape */
    txt_log(2, 176, "FORCA", COL_LINE, 1);
    box_log(26, 176, 80, 6, COL_DARK);
    box_log(27, 177, power_no * 4 - 2, 4, COL_FLAG);
    buf[0] = 0;
    pair(buf, "", power_no);
    txt_log(110, 176, buf, COL_LINE, 1);
    if (msg_code == 1)
        txt_log(34, 184, "AGUA +1", COL_LINE, 1);
    else if (msg_code == 2)
        txt_log(30, 184, "AREIA!", COL_LINE, 1);
    else if (msg_code == 3)
        txt_log(26, 184, "ARVORE!", COL_LINE, 1);
    else if (msg_code == 4)
        txt_log(22, 184, "NO BURACO!", COL_LINE, 1);
    else if (msg_code == 5)
        txt_log(18, 184, "HOLE IN ONE!", COL_LINE, 1);
    else if (msg_code == 6)
        txt_log(14, 184, "LIMITE 10 TACADAS", COL_LINE, 1);
    else
        txt_log(18, 184, "MIRA E TACADA", COL_LINE, 1);
}

static void draw_field(void)
{
    int i, k, ax, ay;
    i = cur_idx();
    clear_screen();
    /* fairway e green */
    box_log(fair_x[i], 28, fair_w[i], 140, COL_FAIR);
#ifdef MONO
    box_log(fair_x[i], 28, fair_w[i], 2, COL_LINE);
    box_log(fair_x[i], 166, fair_w[i], 2, COL_LINE);
    box_log(fair_x[i], 28, 2, 140, COL_LINE);
    box_log(fair_x[i] + fair_w[i] - 2, 28, 2, 140,
            COL_LINE);
#endif
    box_log(hole_x[i] - 12, hole_y[i] - 10, 24, 20,
            COL_GREEN);
#ifdef MONO
    box_log(hole_x[i] - 12, hole_y[i] - 10, 24, 2,
            COL_LINE);
    box_log(hole_x[i] - 12, hole_y[i] + 8, 24, 2,
            COL_LINE);
#endif
    /* areia, agua, arvores */
    box_log(sand_x[i], sand_y[i], 16, 12, COL_SAND);
    box_log(water_x[i] - 1, water_y[i] - 1, 18, 22,
            COL_LINE);
    box_log(water_x[i], water_y[i], 16, 20, COL_WATER);
    box_log(tree_x[i], tree_y[i], 8, 8, COL_TREE);
    box_log(tree_x[i] + 3, tree_y[i] + 8, 2, 4, COL_TREE);
    box_log(tree2_x[i], tree2_y[i], 8, 8, COL_TREE);
    box_log(tree2_x[i] + 3, tree2_y[i] + 8, 2, 4,
            COL_TREE);
    /* tee, buraco e bandeira */
    box_log(tee_x[i] - 4, tee_y[i] + 4, 8, 2, COL_LINE);
    box_log(hole_x[i] - 2, hole_y[i] - 2, 4, 4, COL_DARK);
    box_log(hole_x[i], hole_y[i] - 16, 1, 16, COL_LINE);
    box_log(hole_x[i] + 1, hole_y[i] - 16, 7, 5, COL_FLAG);
    /* seta de mira */
    if (game_state == 2) {
        for (k = 1; k <= 4; k++) {
            ax = ball_x + dir_x[aim_no] * k * 2;
            ay = ball_y + dir_y[aim_no] * k * 2;
            box_log(ax - 1, ay - 1, 2, 2, COL_FLAG);
        }
    }
    /* bola */
    box_log(ball_x - 2, ball_y - 2, 4, 4, COL_BALL);
    drawn_x = ball_x;
    drawn_y = ball_y;
    draw_hud();
    sync_score();
}

static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "VENTO A NIVEL ", skill_mode);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 BURACOS ", holes_total);
    panel_line(8, buf, C_TXT);
    sync_score();
}

static void draw_title(void)
{
    static const char *const ls[5] = {
        "HOLE IN ONE", "GOLFE ZX81", "",
        "M TECLADO  FOGO JOY", "H AJUDA"
    };
    clear_screen();
    panel_lines(ls, 5, 1);
    /* fairway de enfeite com bandeira */
    box_log(44, 108, 40, 56, COL_FAIR);
    box_log(52, 108, 24, 16, COL_GREEN);
    box_log(62, 112, 4, 4, COL_DARK);
    box_log(64, 96, 1, 16, COL_LINE);
    box_log(65, 96, 9, 6, COL_FLAG);
    box_log(62, 152, 4, 4, COL_BALL);
    panel_line(11, "PREPARADO POR MARCELO", C_TXT);
    draw_title_status();
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P MIRA TECLADO",
        "A Z FORCA", "M TACADA",
        "JOY MIRA E FORCA", "FOGO TACADA",
        "Q DESCE NO JOY", "AREIA FREIA",
        "AGUA +1 E VOLTA", "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 10, 1);
    sync_score();
}

static void setup_hole(void)
{
    int i;
    i = cur_idx();
    ball_x = tee_x[i];
    ball_y = tee_y[i];
    prev_x = ball_x;
    prev_y = ball_y;
    aim_no = aim0[i];
    power_no = 10;
    strokes_hole = 0;
    holed_no = 0;
    msg_code = 0;
    sand_hit = 0;
    roll_steps = 0;
    game_state = 2;
    draw_field();
}

static void setup_game(void)
{
    hole_no = 1;
    strokes_total = 0;
    par_total = 0;
    water_pen = 0;
    birdies_no = 0;
    games++;
    setup_hole();
    sfx_flag();
}

static void hole_done(void)
{
    char buf[24];
    int i, diff;
    i = cur_idx();
    par_total += hole_par[i];
    diff = strokes_hole - hole_par[i];
    if (diff < 0)
        birdies_no++;
    game_state = 5;
    draw_field();
    panel_line(3, "BURACO FEITO", C_TXT);
    buf[0] = 0;
    pair(buf, "TACADAS ", strokes_hole);
    pair(buf, " PAR ", hole_par[i]);
    panel_line(4, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "TOTAL ", strokes_total);
    pair(buf, " PAR ", par_total);
    panel_line(5, buf, C_TXT);
    if (strokes_hole == 1)
        panel_line(6, "HOLE IN ONE!", C_ACC);
    else if (diff < 0)
        panel_line(6, "ABAIXO DO PAR!", C_ACC);
    else if (diff == 0)
        panel_line(6, "NO PAR", C_TXT);
    else
        panel_line(6, "ACIMA DO PAR", C_TXT);
    panel_line(8, "M OU FOGO SEGUE", C_TXT);
    if (holed_no)
        sfx_fanfare();
    sync_score();
}

static void game_over(void)
{
    char buf[24];
    game_state = 6;
    clear_screen();
    panel_line(1, "FIM DO JOGO", C_TXT);
    buf[0] = 0;
    pair(buf, "BURACOS ", holes_total);
    panel_line(3, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TACADAS ", strokes_total);
    panel_line(4, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "PAR TOTAL ", par_total);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "DIFERENCA ", strokes_total - par_total);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "AGUA ", water_pen);
    pair(buf, " BIRDIES ", birdies_no);
    panel_line(7, buf, C_TXT);
    panel_line(9, "M TITULO", C_TXT);
    panel_line(11, "PREPARADO POR MARCELO", C_TXT);
    sfx_fanfare();
    sync_score();
}

static void next_hole(void)
{
    if (hole_no >= holes_total) {
        game_over();
        return;
    }
    hole_no++;
    setup_hole();
}

static void shoot(void)
{
    prev_x = ball_x;
    prev_y = ball_y;
    ball_fx = ball_x * 16;
    ball_fy = ball_y * 16;
    roll_dx = dir_x[aim_no];
    roll_dy = dir_y[aim_no];
    roll_total = power_no * 4;
    roll_steps = roll_total;
    sand_hit = 0;
    msg_code = 0;
    strokes_hole++;
    strokes_total++;
    game_state = 4;
    sfx_ok();
    sync_score();
}

static int in_rect(int x, int y, int rx, int ry,
                   int rw, int rh)
{
    if (x < rx || x >= rx + rw)
        return 0;
    if (y < ry || y >= ry + rh)
        return 0;
    return 1;
}

static void roll_frame(void)
{
    int i, dx, dy;
    i = cur_idx();
    if (roll_steps <= 0) {
        if (strokes_hole >= 10 && !holed_no) {
            msg_code = 6;
            hole_done();
        } else {
            game_state = 2;
            draw_field();
        }
        return;
    }
    roll_steps--;
    ball_fx += roll_dx * 8;
    ball_fy += roll_dy * 8;
    ball_fx += wind_x[i] * skill_mode;
    ball_fy += wind_y[i] * skill_mode;
    ball_x = ball_fx / 16;
    ball_y = ball_fy / 16;
    /* paredes do campo */
    if (ball_x < 6) {
        ball_x = 6;
        ball_fx = ball_x * 16;
        roll_dx = -roll_dx;
    }
    if (ball_x > 122) {
        ball_x = 122;
        ball_fx = ball_x * 16;
        roll_dx = -roll_dx;
    }
    if (ball_y < 26) {
        ball_y = 26;
        ball_fy = ball_y * 16;
        roll_dy = -roll_dy;
    }
    if (ball_y > 168) {
        ball_y = 168;
        ball_fy = ball_y * 16;
        roll_dy = -roll_dy;
    }
    /* buraco: entra se perto e sem pressa */
    dx = ball_x - hole_x[i];
    if (dx < 0)
        dx = -dx;
    dy = ball_y - hole_y[i];
    if (dy < 0)
        dy = -dy;
    if (dx <= 3 && dy <= 3 && roll_steps <= 6) {
        ball_x = hole_x[i];
        ball_y = hole_y[i];
        holed_no = 1;
        msg_code = strokes_hole == 1 ? 5 : 4;
        roll_steps = 0;
        hole_done();
        return;
    }
    /* agua: punicao e volta */
    if (in_rect(ball_x, ball_y, water_x[i], water_y[i],
                16, 20)) {
        water_pen++;
        strokes_hole++;
        strokes_total++;
        ball_x = prev_x;
        ball_y = prev_y;
        msg_code = 1;
        roll_steps = 0;
        sfx_bad();
        if (strokes_hole >= 10) {
            hole_done();
        } else {
            game_state = 2;
            draw_field();
        }
        return;
    }
    /* arvore para a bola */
    if (in_rect(ball_x, ball_y, tree_x[i], tree_y[i], 8, 8)
        || in_rect(ball_x, ball_y, tree2_x[i],
                   tree2_y[i], 8, 8)) {
        ball_x -= roll_dx;
        ball_y -= roll_dy;
        msg_code = 3;
        roll_steps = 0;
        sfx_bad();
        if (strokes_hole >= 10) {
            hole_done();
        } else {
            game_state = 2;
            draw_field();
        }
        return;
    }
    /* areia freia uma vez */
    if (!sand_hit
        && in_rect(ball_x, ball_y, sand_x[i], sand_y[i],
                   16, 12)) {
        sand_hit = 1;
        roll_steps = roll_steps / 2;
        msg_code = 2;
        tone_set(300, 7, 3);
    }
    /* fora do fairway o mato freia */
    if (ball_x < fair_x[i]
        || ball_x >= fair_x[i] + fair_w[i]) {
        if (roll_steps > 0)
            roll_steps--;
    }
    /* move so a bola (campo inteiro e lento) */
    box_log(drawn_x - 2, drawn_y - 2, 4, 4, COL_FAIR);
    box_log(ball_x - 2, ball_y - 2, 4, 4, COL_BALL);
    drawn_x = ball_x;
    drawn_y = ball_y;
    sync_score();
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void play_frame(int input)
{
    int changed;
    changed = 0;
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0)
            ay_tone(0, 0, 0);
    }
    if (game_state == 4) {
        roll_frame();
        return;
    }
    if (game_state != 2)
        return;
    if (frame_no % 5 == 0) {
        if (control_joystick_mode) {
            if (input & MOVE_LEFT) {
                aim_no = (aim_no + 15) % 16;
                changed = 1;
            }
            if (input & MOVE_RIGHT) {
                aim_no = (aim_no + 1) % 16;
                changed = 1;
            }
            if (input & MOVE_UP) {
                if (power_no < 20)
                    power_no++;
                changed = 1;
            }
            if (input & MOVE_DOWN) {
                if (power_no > 1)
                    power_no--;
                changed = 1;
            }
        } else {
            if (held_o) {
                aim_no = (aim_no + 15) % 16;
                changed = 1;
            }
            if (held_p) {
                aim_no = (aim_no + 1) % 16;
                changed = 1;
            }
            if (held_a) {
                if (power_no < 20)
                    power_no++;
                changed = 1;
            }
            if (held_z) {
                if (power_no > 1)
                    power_no--;
                changed = 1;
            }
        }
    }
    if (changed) {
        tone_set(200, 6, 2);
        draw_field();
    }
    sync_score();
}

#define MC_PLAY    ((volatile unsigned char *)0x010B)
#define MC_PLAYMX  ((volatile unsigned char *)0x010C)
#define MC_HEAD    ((volatile unsigned char *)0x010D)
#define MC_RCRDPT  ((volatile unsigned char *)0x010E)
#define MC_RECORD  ((volatile unsigned char *)0x010F)
#define MC_JOB     ((volatile unsigned char *)0x011F)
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
    round_no = 10501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    holes_total = 9;
    players_mode = 1;
    cur_player = 0;
    hole_no = 1;
    strokes_total = 0;
    strokes_hole = 0;
    par_total = 0;
    water_pen = 0;
    birdies_no = 0;
    holed_no = 0;
    ball_x = 64;
    ball_y = 160;
    aim_no = 0;
    power_no = 10;
    msg_code = 0;
    sand_hit = 0;
    roll_steps = 0;
    rng_state = 0x1050;
    (void)rnd();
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
    game_state = 0;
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
                if (skill_mode > 3)
                    skill_mode = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                if (holes_total == 9)
                    holes_total = 18;
                else
                    holes_total = 9;
                players_mode = holes_total / 9;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 6) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[')
                next_hole();
        } else if (game_state == 2) {
            if (ev_char == '0') {
                draw_title();
                game_state = 0;
            } else if (!control_joystick_mode
                       && (ev_char == 'M' || ev_char == '\\'
                           || ev_char == '[')) {
                shoot();
            } else if (control_joystick_mode
                       && ev_char == '9') {
                shoot();
            } else {
                play_frame(input);
            }
        } else if (game_state == 4) {
            play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
