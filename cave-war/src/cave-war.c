/*
 * CAVE WAR ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * STATE OF DECAY 3, jogo moderno de
 * sobrevivencia zumbi para Xbox
 * Series X|S, PC e PlayStation 5,
 * lancamento em 2027, sem edicao
 * ZX81 nas descricoes publicas.
 * O substituto e CAVE WAR, edicao
 * ZX81 de Steven Reid (1985)
 * confirmada em descricoes publicas:
 * descer um tunel desviando das
 * paredes e, na caverna, explodir a
 * parede para seguir. Titulo e slug
 * cave-war conferidos com grep -i
 * contra todas as pastas do
 * repositorio (418 titulos) e contra
 * o CATALOGO-ZX81.md: ausentes dos
 * dois. Pasta reservada com mkdir na
 * sequencia 106, sem colidir com as
 * outras pastas da sequencia.
 * Recriacao original: tunel, desenho
 * e codigo proprios, sem ROM, codigo
 * ou arte copiados. Regras: pilotar
 * a nave pelo tunel que rola, sem
 * bater nas paredes nem nas rochas
 * (atire nelas), ate a caverna; la,
 * explodir 10 tijolos da parede que
 * fecha a passagem para avancar de
 * nivel (tunel mais estreito e
 * rapido). 3 ou 5 vidas (tecla 2),
 * dificuldade 1-3 (tecla A).
 * Teclado O/P e A/Z movem, M atira;
 * joystick 1 move e fogo atira
 * (Q=baixo). 0 volta ao titulo.
 * Quem comeca escolhe o controle.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 106, conjunto ZX 81 - MC 1000.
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


/* ---------------- o jogo: CAVE WAR ----------------
 * Tunel que rola: desviar das paredes
 * e das rochas (ou atirar nelas) ate
 * a caverna, onde uma parede de
 * tijolos fecha a passagem: explodir
 * 10 tijolos avanca de nivel. Cenario,
 * desenho e codigo originais. */
#if defined(SG6)
#define COL_WALLX 0
#define COL_SHIP 1
#define COL_BULLET 3
#define COL_ROCK 3
#define COL_BRICK 2
#define COL_LINE 1
#define COL_DARK 4
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_WALLX 0
#define COL_SHIP 0
#define COL_BULLET 0
#define COL_ROCK 0
#define COL_BRICK 0
#define COL_LINE 0
#define COL_DARK 0
#else
/* CG6: fundo azul, paredes verdes,
 * nave amarela, tiro e rochas
 * vermelhos, tijolos amarelos */
#define COL_WALLX 0
#define COL_SHIP 1
#define COL_BULLET 3
#define COL_ROCK 3
#define COL_BRICK 1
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

/* centro do tunel por faixa (desenho proprio) */
static const signed char bend[16] =
    {0, 4, 8, 12, 8, 4, 0, -4, -8, -12, -8, -4, 0, 6, 0, -6};

static int ship_x, ship_y;
static int progress_no, bricks_got, msg_code;
static int bullet_x, bullet_y, bullet_on;
static int rock_x[4], rock_y[4], rock_on[4];
static unsigned char brick_on[21];
static int start_lives;
static int drawn_ship_x, drawn_ship_y;
static int drawn_bullet_y;

static void tone_set(int period, int vol, int frames);

static int half_width(void)
{
    int hw;
    hw = 44 - level_no * 2 - skill_mode * 2;
    if (hw < 26)
        hw = 26;
    return hw;
}

static int center_at(int band)
{
    int idx;
    idx = (band + (scroll_no >> 4)) & 15;
    return 64 + bend[idx];
}

static void sync_score(void)
{
    int i, rocks;
    rocks = 0;
    for (i = 0; i < 4; i++)
        if (rock_on[i])
            rocks++;
    if (score > hi_score)
        hi_score = score;
    round_no = 10600 + level_no;
    phase_no = game_state;
    player_x = ship_x;
    player_y = ship_y;
    dist_no = progress_no;
    quota_no = game_state == 3 ? 10 : 240;
    treasure_got = bricks_got;
    hits_no = kills_no;
    enemy_no = rocks;
    cell_x = center_at(9) - half_width();
    cell_y = center_at(9) + half_width();
    target_x = bullet_x;
    target_y = bullet_y;
    exit_x = 64;
    exit_y = 32;
    facing_no = bullet_on;
    speed_no = skill_mode + level_no;
    seg_no = scroll_no & 15;
    curve_no = center_at(9);
    time_left = quota_no - (game_state == 3
                            ? bricks_got : progress_no);
    if (time_left < 0)
        time_left = 0;
    timer_no = time_left;
    guard_no = invuln_no;
    spawn_no = start_lives;
    treasure_left = 10 - bricks_got;
    if (treasure_left < 0)
        treasure_left = 0;
    lamp_left = bullet_on;
    stance_no = msg_code;
    exit_open = bricks_got >= 10;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void draw_hud(void)
{
    char buf[40];
    buf[0] = 0;
#ifdef SG6
    pair(buf, "N", level_no);
    pair(buf, " V", lives);
    pair(buf, " P", (int)score);
#else
    pair(buf, "NIVEL ", level_no);
    pair(buf, " VIDAS ", lives);
    pair(buf, " PTS ", (int)score);
#endif
    txt_log(2, 2, buf, COL_LINE, 1);
    buf[0] = 0;
    if (game_state == 3) {
#ifdef SG6
        pair(buf, "TIJOLOS ", bricks_got);
        pair(buf, "/10", 0);
        buf[slen(buf) - 1] = 0;
#else
        pair(buf, "EXPLODA TIJOLOS ", bricks_got);
        scat(buf, "/10");
#endif
    } else {
#ifdef SG6
        pair(buf, "TUNEL ", progress_no);
        scat(buf, "/240");
#else
        pair(buf, "TUNEL ", progress_no);
        scat(buf, "/240 ATE A CAVERNA");
#endif
    }
    txt_log(2, 10, buf, COL_LINE, 1);
    if (msg_code == 1)
        txt_log(34, 184, "BATEU!", COL_LINE, 1);
    else if (msg_code == 2)
        txt_log(26, 184, "CAVERNA!", COL_LINE, 1);
    else if (msg_code == 3)
        txt_log(22, 184, "PAREDE ABERTA!", COL_LINE, 1);
    else if (game_state == 3)
        txt_log(18, 184, "EXPLODA A PAREDE", COL_LINE, 1);
    else
        txt_log(22, 184, "DESVIE E ATIRE", COL_LINE, 1);
}

static void draw_ship(void)
{
    if (invuln_no && (frame_no & 4))
        return;
    box_log(ship_x - 1, ship_y - 8, 2, 6, COL_SHIP);
    box_log(ship_x - 3, ship_y - 2, 6, 4, COL_SHIP);
    box_log(ship_x - 7, ship_y + 2, 14, 3, COL_SHIP);
    box_log(ship_x - 1, ship_y + 5, 2, 3, COL_BULLET);
}

static void draw_field(void)
{
    int band, c, hw, i, col, row;
    clear_screen();
    if (game_state == 3) {
        /* caverna: teto, chao e parede de tijolos */
        box_log(0, 20, 128, 8, COL_WALLX);
        box_log(0, 176, 128, 8, COL_WALLX);
        box_log(0, 20, 6, 164, COL_WALLX);
        box_log(122, 20, 6, 164, COL_WALLX);
        for (row = 0; row < 3; row++)
            for (col = 0; col < 7; col++)
                if (brick_on[row * 7 + col]) {
                    box_log(16 + col * 14, 36 + row * 14,
                            13, 12, COL_BRICK);
#ifdef MONO
                    box_log(18 + col * 14, 38 + row * 14,
                            9, 8, COL_DARK == 0 ? 1 : 1);
#endif
                }
    } else {
        hw = half_width();
        for (band = 0; band < 10; band++) {
            c = center_at(band);
            box_log(0, 20 + band * 16, c - hw, 16,
                    COL_WALLX);
            box_log(c + hw, 20 + band * 16,
                    128 - c - hw, 16, COL_WALLX);
        }
        for (i = 0; i < 4; i++)
            if (rock_on[i]) {
                box_log(rock_x[i] - 4, rock_y[i] - 3, 8, 6,
                        COL_ROCK);
                box_log(rock_x[i] - 2, rock_y[i] - 5, 4, 2,
                        COL_ROCK);
            }
    }
    if (bullet_on)
        box_log(bullet_x - 1, bullet_y - 4, 2, 6,
                COL_BULLET);
    draw_ship();
    drawn_ship_x = ship_x;
    drawn_ship_y = ship_y;
    drawn_bullet_y = bullet_y;
    draw_hud();
    sync_score();
}

/* quadro leve entre redesenhos completos:
 * apaga e redesenha so nave, tiro e rochas */
static void draw_dynamic(void)
{
    int i;
    box_log(drawn_ship_x - 8, drawn_ship_y - 9, 16, 18,
            C_BG);
    for (i = 0; i < 4; i++)
        if (rock_on[i])
            box_log(rock_x[i] - 5, rock_y[i] - 9, 10, 8,
                    C_BG);
    if (bullet_on)
        box_log(bullet_x - 1, drawn_bullet_y - 4, 2, 12,
                C_BG);
    for (i = 0; i < 4; i++)
        if (rock_on[i] && game_state == 2) {
            box_log(rock_x[i] - 4, rock_y[i] - 3, 8, 6,
                    COL_ROCK);
            box_log(rock_x[i] - 2, rock_y[i] - 5, 4, 2,
                    COL_ROCK);
        }
    if (bullet_on)
        box_log(bullet_x - 1, bullet_y - 4, 2, 6,
                COL_BULLET);
    draw_ship();
    drawn_ship_x = ship_x;
    drawn_ship_y = ship_y;
    drawn_bullet_y = bullet_y;
    sync_score();
}

static void draw_title_status(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "A DIFICULDADE ", skill_mode);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VIDAS ", start_lives);
    panel_line(8, buf, C_TXT);
    sync_score();
}

static void draw_title(void)
{
    static const char *const ls[5] = {
        "CAVE WAR", "TUNEL E CAVERNA ZX81", "",
        "M TECLADO  FOGO JOY", "H AJUDA"
    };
    clear_screen();
    panel_lines(ls, 5, 1);
    /* tunel de enfeite com a nave */
    box_log(0, 108, 44, 56, COL_WALLX);
    box_log(84, 108, 44, 56, COL_WALLX);
    box_log(62, 140, 4, 8, COL_SHIP);
    box_log(56, 148, 16, 4, COL_SHIP);
    box_log(63, 128, 2, 8, COL_BULLET);
    panel_line(11, "PREPARADO POR MARCELO", C_TXT);
    draw_title_status();
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P A Z MOVEM",
        "M ATIRA", "JOY MOVE",
        "FOGO ATIRA", "Q DESCE NO JOY",
        "NAO BATA NAS PAREDES", "ATIRE NAS ROCHAS",
        "EXPLODA 10 TIJOLOS", "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 10, 1);
    sync_score();
}

static void setup_level(void)
{
    int i;
    ship_x = 64;
    ship_y = 152;
    progress_no = 0;
    bricks_got = 0;
    bullet_on = 0;
    invuln_no = 30;
    msg_code = 0;
    for (i = 0; i < 4; i++)
        rock_on[i] = 0;
    for (i = 0; i < 21; i++)
        brick_on[i] = 1;
    game_state = 2;
    draw_field();
}

static void setup_game(void)
{
    level_no = 1;
    score = 0;
    kills_no = 0;
    shots_no = 0;
    deaths = 0;
    lives = start_lives;
    scroll_no = 0;
    games++;
    setup_level();
    sfx_flag();
}

static void game_over(void)
{
    char buf[40];
    game_state = 6;
    clear_screen();
    panel_line(1, "FIM DO JOGO", C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    panel_line(3, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(4, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ROCHAS E TIJOLOS ", kills_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TIROS ", shots_no);
    panel_line(6, buf, C_TXT);
    panel_line(8, "M TITULO", C_TXT);
    panel_line(11, "PREPARADO POR MARCELO", C_TXT);
    sfx_fanfare();
    sync_score();
}

static void level_done(void)
{
    char buf[40];
    game_state = 5;
    msg_code = 3;
    draw_field();
    panel_line(3, "PAREDE ABERTA!", C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " PONTOS ", (int)score);
    panel_line(4, buf, C_ACC);
    panel_line(6, "M OU FOGO SEGUE", C_TXT);
    sfx_fanfare();
    sync_score();
}

static void crash(void)
{
    deaths++;
    lives--;
    msg_code = 1;
    sfx_boom();
    if (lives <= 0) {
        game_over();
        return;
    }
    ship_x = 64;
    ship_y = 152;
    bullet_on = 0;
    invuln_no = 60;
    draw_field();
}

static void fire(void)
{
    if (bullet_on)
        return;
    bullet_on = 1;
    bullet_x = ship_x;
    bullet_y = ship_y - 12;
    shots_no++;
    tone_set(140, 8, 2);
    sync_score();
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void play_frame(int input)
{
    int i, c, hw, dx, dy, col, row;
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0)
            ay_tone(0, 0, 0);
    }
    if (invuln_no > 0)
        invuln_no--;
    /* movimento da nave */
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) ship_x -= 2;
        if (input & MOVE_RIGHT) ship_x += 2;
        if (input & MOVE_UP) ship_y -= 2;
        if (input & MOVE_DOWN) ship_y += 2;
    } else {
        if (held_o) ship_x -= 2;
        if (held_p) ship_x += 2;
        if (held_a) ship_y -= 2;
        if (held_z) ship_y += 2;
    }
    if (ship_x < 12) ship_x = 12;
    if (ship_x > 116) ship_x = 116;
    if (ship_y < 96) ship_y = 96;
    if (ship_y > 168) ship_y = 168;
    if (game_state == 2 && ship_y > 160)
        ship_y = 160;

    /* tiro */
    if (bullet_on) {
        bullet_y -= 6;
        if (bullet_y < 24)
            bullet_on = 0;
        else if (game_state == 3) {
            col = (bullet_x - 16) / 14;
            row = (bullet_y - 36) / 14;
            if (col >= 0 && col < 7 && row >= 0 && row < 3
                && bullet_y >= 36 && bullet_y < 78
                && brick_on[row * 7 + col]) {
                brick_on[row * 7 + col] = 0;
                bricks_got++;
                kills_no++;
                score += 25;
                bullet_on = 0;
                tone_set(300, 9, 3);
                if (bricks_got >= 10) {
                    score += 100;
                    level_done();
                    return;
                }
            }
        } else {
            for (i = 0; i < 4; i++)
                if (rock_on[i]) {
                    dx = bullet_x - rock_x[i];
                    if (dx < 0) dx = -dx;
                    dy = bullet_y - rock_y[i];
                    if (dy < 0) dy = -dy;
                    if (dx <= 5 && dy <= 6) {
                        rock_on[i] = 0;
                        kills_no++;
                        score += 20;
                        bullet_on = 0;
                        tone_set(300, 9, 3);
                        break;
                    }
                }
        }
    }

    if (game_state == 2) {
        /* o tunel rola */
        if ((frame_no & 1) == 0) {
            scroll_no += 2;
            progress_no += 2;
            score += 1;
            for (i = 0; i < 4; i++)
                if (rock_on[i]) {
                    rock_y[i] += 4;
                    if (rock_y[i] > 176)
                        rock_on[i] = 0;
                }
            if (progress_no % 36 == 0) {
                for (i = 0; i < 4; i++)
                    if (!rock_on[i]) {
                        rock_on[i] = 1;
                        rock_y[i] = 28;
                        {
                            int off;
                            off = 12 + (int)(rnd() % 14);
                            if (rnd() & 1)
                                off = -off;
                            rock_x[i] = center_at(0) + off;
                        }
                        break;
                    }
            }
        }
        if (progress_no >= 240) {
            game_state = 3;
            msg_code = 2;
            ship_x = 64;
            ship_y = 152;
            bullet_on = 0;
            for (i = 0; i < 4; i++)
                rock_on[i] = 0;
            sfx_flag();
            draw_field();
            return;
        }
        /* colisao com paredes e rochas */
        if (!invuln_no) {
            c = center_at(9);
            hw = half_width();
            if (ship_x - 7 < c - hw || ship_x + 7 > c + hw) {
                crash();
                return;
            }
            for (i = 0; i < 4; i++)
                if (rock_on[i]) {
                    dx = ship_x - rock_x[i];
                    if (dx < 0) dx = -dx;
                    dy = ship_y - rock_y[i];
                    if (dy < 0) dy = -dy;
                    if (dx <= 9 && dy <= 8) {
                        rock_on[i] = 0;
                        crash();
                        return;
                    }
                }
        }
    }
    if (frame_no % 10 == 0)
        draw_field();
    else
        draw_dynamic();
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
    round_no = 10601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 3;
    start_lives = 3;
    cur_player = 0;
    level_no = 1;
    lives = 3;
    score = 0;
    kills_no = 0;
    shots_no = 0;
    deaths = 0;
    ship_x = 64;
    ship_y = 152;
    progress_no = 0;
    bricks_got = 0;
    bullet_on = 0;
    bullet_x = 64;
    bullet_y = 140;
    msg_code = 0;
    invuln_no = 0;
    scroll_no = 0;
    rng_state = 0x1060;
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
                    skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                if (start_lives == 3)
                    start_lives = 5;
                else
                    start_lives = 3;
                players_mode = start_lives;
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
                || ev_char == '\\' || ev_char == '[') {
                level_no++;
                setup_level();
            }
        } else if (game_state == 2 || game_state == 3) {
            if (ev_char == '0') {
                draw_title();
                game_state = 0;
            } else {
                if (!control_joystick_mode
                    && (ev_char == 'M' || ev_char == '\\'
                        || ev_char == '['))
                    fire();
                else if (control_joystick_mode
                         && ev_char == '9')
                    fire();
                play_frame(input);
            }
        }
        frame_wait();
    }
    return 0;
}
