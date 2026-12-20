/*
 * KALEIDOSCOPE ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada: Kaleidoscope,
 * J.K. Greye Software Ltd, 1981, ZX81 1K,
 * na coletanea 10 Games / Gamestape 1.
 * Descricao publica: programa baseado no
 * brinquedo, pontos movendo-se pela tela
 * formando desenhos simetricos, sem
 * interacao do jogador (nao era jogo).
 * Nao confundir com Kaleidoscope do ZX
 * Spectrum nem com o de 2014 (Paul Farrow,
 * ZX81 16K). Titulo e slug kaleidoscope
 * conferidos com grep -i contra o
 * CATALOGO-ZX81.md e o repo/ (450 titulos):
 * ausentes dos dois.
 * Recriacao original a partir da descricao
 * publica, sem ROM, codigo ou arte
 * copiados. Adaptacao declarada: vira jogo
 * de padrao/memoria -- um padrao simetrico
 * (espelhado nos 4 quadrantes, como no
 * caleidoscopio) e mostrado por alguns
 * segundos e depois escondido; o jogador
 * move o cursor espelhado e marca as
 * celulas do padrao de memoria. Acerto
 * vale 50, erro custa uma vida, fechar o
 * nivel rende bonus com o tempo restante.
 * Grade, valores, vidas, opcoes, tempo e
 * ritmo sao desta conversao. Opcoes no
 * titulo: A dificuldade FACIL/NORMAL/
 * DIFICIL (tamanho do padrao e tempo de
 * exibicao), Z vidas 3/5, 2 cursor rapido
 * e exibicao curta sim/nao.
 * Teclado O/P/A/Z move e M marca; joystick
 * 1 direcoes e fogo marca (Q e o baixo do
 * joystick 1). Nao misture os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 114, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (desenho preto
 * sobre fundo branco), SG6 -DSG6 $60
 * (A/S global, painel em letras de bloco,
 * EMU1000 nao renderiza SG6).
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
/* CG6: ceu azul, texto amarelo,
 * ameaca vermelha, gema verde */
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
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[15] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD};
    static const unsigned char mask[15] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04};
    static const char chars[15] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 15; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 15; i++)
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
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M corre (seguradas). Q nao e
         * usado no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (y1 & 0x01) { held_a = 1; input |= MOVE_UP; }
        if (scan_line(0xFB) & 0x08) { held_z = 1; input |= MOVE_DOWN; }
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
            input_fire_key = 1;
            input |= MOVE_FIRE;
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

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
}

/* som sem bloquear o jogo: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga (rebote e tijolo
 * acontecem toda hora neste jogo) */
static int sfx_left;
static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    ay_tone(0, per[kind], 10);
    sfx_left = kind == 3 ? 18 : 4;
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}


/* ---------------- o jogo: KALEIDOSCOPE ----------------
 * Original ZX81 (J.K. Greye, 1981): pontos
 * simetricos sem interacao. Aqui, adaptacao
 * declarada: jogo de padrao/memoria. Um
 * padrao de celulas num quadrante, espelhado
 * nos 4 quadrantes, aparece por segundos e
 * some; o jogador move o cursor (tambem
 * espelhado) e marca as celulas lembradas.
 * Acerto 50 pts; erro custa uma vida; tempo
 * esgotado custa uma vida e o padrao volta
 * a ser mostrado; fechar rende bonus de
 * 100 + 20 por nivel + tempo restante. */
#if defined(SG6)
#define COL_BG     4
#define COL_SHOW   1
#define COL_OK     0
#define COL_WRONG  3
#define COL_CURSOR 2
#define COL_WALL   2
#elif defined(MONO)
#define COL_BG     1
#define COL_SHOW   0
#define COL_OK     0
#define COL_WRONG  0
#define COL_CURSOR 0
#define COL_WALL   0
#else
#define COL_BG     2
#define COL_SHOW   1
#define COL_OK     0
#define COL_WRONG  3
#define COL_CURSOR 1
#define COL_WALL   0
#endif

#define COLS 8
#define ROWS 9
#define MAX_TARGET 12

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
int ball_dx, ball_dy;
int treasure_x[1], treasure_y[1];
unsigned char treasure_state[1];
int guard_x[12], guard_y[12];
unsigned char guard_state[12];
unsigned char guard_speed[12];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
unsigned char cell_state[72];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[16];
int word_len, errors_no, max_errors;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};

static int diff_opt, vidas_opt, speed_opt;
static int show_timer, move_clock, sec_clock;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;
static int hud_key_a, hud_key_b;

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

static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_id++;
}

static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}

static int pattern_size(void)
{
    int n;
    n = 4 + diff_opt * 2 + level_no - 1;
    if (n > MAX_TARGET) n = MAX_TARGET;
    return n;
}

static int show_frames(void)
{
    int n;
    n = 150 - diff_opt * 30;
    if (speed_opt) n = n / 2;
    return n;
}

static int level_seconds(void)
{
    int n;
    n = 80 - diff_opt * 10 - (level_no - 1) * 2;
    if (n < 50) n = 50;
    return n;
}

static void draw_arena(void)
{
    box_log(2, 32, 124, 2, COL_WALL);
    box_log(2, 170, 124, 2, COL_WALL);
    box_log(2, 32, 2, 140, COL_WALL);
    box_log(124, 32, 2, 140, COL_WALL);
    box_log(63, 34, 2, 136, COL_WALL);
    box_log(4, 101, 120, 2, COL_WALL);
}

/* kind: 0 apaga, 1 padrao mostrado,
 * 2 acerto, 3 erro, 4 cursor (ponto) */
static void draw_stamp_cell(int cx, int cy, int kind)
{
    int xs[2], ys[2], i, j;
    unsigned char c;
#ifdef SG6
    if (kind == 1) c = COL_SHOW;
    else if (kind == 2) c = COL_OK;
    else if (kind == 3) c = COL_WRONG;
    else if (kind == 4) c = COL_CURSOR;
    else c = COL_BG;
    xs[0] = 2 + cx * 3;
    xs[1] = 59 - cx * 3;
    ys[0] = 10 + (cy * 3) / 2;
    ys[1] = 40 - (cy * 3) / 2;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++) {
            if (kind == 4)
                rect_el(xs[i], ys[j], 1, 1, c);
            else if (kind == 3)
                rect_el(xs[i], ys[j], 1, 1, c);
            else
                rect_el(xs[i], ys[j], 2, 1, c);
        }
    return;
#endif
    xs[0] = 8 + cx * 7;
    xs[1] = 114 - cx * 7;
    ys[0] = 36 + cy * 7;
    ys[1] = 161 - cy * 7;
    if (kind == 1) c = COL_SHOW;
    else if (kind == 2) c = COL_OK;
    else if (kind == 3) c = COL_WRONG;
    else if (kind == 4) c = COL_CURSOR;
    else c = COL_BG;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++) {
            if (kind == 4) {
                box_log(xs[i] + 2, ys[j] + 2, 2, 2, c);
            } else if (kind == 3) {
                box_log(xs[i] + 1, ys[j] + 1, 4, 4, c);
                box_log(xs[i] + 2, ys[j] + 2, 2, 2,
                        COL_BG);
            } else {
                box_log(xs[i], ys[j], 6, 6, c);
                if (kind == 2)
                    box_log(xs[i] + 2, ys[j] + 2, 2, 2,
                            COL_BG);
            }
        }
}

static void erase_cursor_at(int cx, int cy)
{
    int st;
    st = cell_state[cy * COLS + cx];
    if (st == 2 || st == 3)
        draw_stamp_cell(cx, cy, st);
    else
        draw_stamp_cell(cx, cy, 0);
}

static void draw_cursor(void)
{
    draw_stamp_cell(player_x, player_y, 4);
}

static int remaining(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < MAX_TARGET; i++)
        if (guard_state[i]) n++;
    return n;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    round_no = 11400 + level_no;
    enemy_no = remaining();
    guard_no = enemy_no;
    target_x = -1;
    target_y = -1;
    for (i = 0; i < MAX_TARGET; i++)
        if (guard_state[i]) {
            target_x = guard_x[i];
            target_y = guard_y[i];
            break;
        }
    treasure_x[0] = target_x;
    treasure_y[0] = target_y;
    treasure_state[0] =
        (unsigned char)(enemy_no > 0 ? 1 : 0);
    exit_x = target_x;
    exit_y = target_y;
    exit_open = game_state == 2 ? 1 : 0;
    timer_no = time_left;
    phase_no = show_timer;
    bullet_no = shots_no;
    lamp_left = speed_opt;
    holes_no = deaths;
    speed_no = diff_opt;
    treasure_left = enemy_no;
    treasure_got = hits_no;
    cell_x = player_x;
    cell_y = player_y;
    facing_no = vidas_opt;
    dist_no = enemy_no;
    errors_no = deaths;
    max_errors = lives + deaths;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void draw_line_cached(int idx, int row,
                             const char *s,
                             unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 20; i++) {
            if (last_lines[idx][i] != s[i]) {
                same = 0;
                break;
            }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && s[i]; i++)
        last_lines[idx][i] = s[i];
    last_lines[idx][i] = 0;
    panel_line(row, s, c);
}

static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + level_no * 17 + lives;
    kb = deaths * 1000 + msg_id * 10 + diff_opt
         + hits_no * 100 + time_left
         + game_state * 10000;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "P", (int)score);
    pair(buf, " N", level_no);
    pair(buf, " V", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " ", hits_no);
    pair(buf, "/", quota_no);
    pair(buf, " T", time_left);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else if (game_state == 6)
        draw_line_cached(2, 11, "MEMORIZE!", C_TXT);
    else
        draw_line_cached(2, 11, "REPRODUZA",
                         C_TXT);
    lines_valid = 1;
}

static void clear_nasties(void)
{
    int i;
    for (i = 0; i < MAX_TARGET; i++)
        guard_state[i] = 0;
    for (i = 0; i < COLS * ROWS; i++)
        cell_state[i] = 0;
}

static void draw_field_full(void)
{
    int cx, cy, st;
    clear_screen();
    draw_arena();
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++) {
            st = cell_state[cy * COLS + cx];
            if (st == 2 || st == 3)
                draw_stamp_cell(cx, cy, st);
            else if (st == 1 && game_state == 6)
                draw_stamp_cell(cx, cy, 1);
        }
    if (game_state == 2)
        draw_cursor();
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "MEMORIZE PADRAO"
    };
    static const unsigned char deco[4][2] = {
        {14,10},{30,22},{46,8},{22,34}
    };
    int i, sx, sy;
    clear_screen();
    panel_line(0, "KALEIDOSCOPE", C_ACC);
    panel_line(1, "CALEIDOSCOPIO", C_TXT);
    for (i = 0; i < 4; i++)
        for (sx = 0; sx < 2; sx++)
            for (sy = 0; sy < 2; sy++)
                box_log(sx ? 61 + deco[i][0]
                           : 61 - deco[i][0],
                        sy ? 85 + deco[i][1]
                           : 85 - deco[i][1],
                        6, 6,
                        i & 1 ? COL_OK : COL_SHOW);
    panel_lines(ls, 2, 7);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    draw_line_cached(0, 9, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    scat(buf, "Z VIDAS ");
    pair(buf, "", vidas_opt ? 5 : 3);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 RAPIDO ");
    scat(buf, speed_opt ? "SIM" : "NAO");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "PADRAO APARECE",
        "E DEPOIS SOME",
        "MARQUE CELULAS",
        "DE MEMORIA",
        "ACERTO VALE 50",
        "OPAZ M MARCA",
        "JOY FOGO MARCA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 7, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    box_log(46, 64, 6, 6, COL_WRONG);
    box_log(76, 64, 6, 6, COL_WRONG);
    box_log(46, 94, 6, 6, COL_SHOW);
    box_log(76, 94, 6, 6, COL_SHOW);
    panel_line(0, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ACERTOS ", kills_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void show_pattern(void)
{
    int i;
    game_state = 6;
    show_timer = show_frames();
    set_msg("MEMORIZE!");
    clear_screen();
    draw_arena();
    for (i = 0; i < MAX_TARGET; i++)
        if (guard_state[i])
            draw_stamp_cell(guard_x[i], guard_y[i], 1);
    for (i = 0; i < COLS * ROWS; i++)
        if (cell_state[i] == 2 || cell_state[i] == 3)
            draw_stamp_cell(i % COLS, i / COLS,
                            cell_state[i]);
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void setup_level(void)
{
    int i, idx, tries;
    clear_nasties();
    quota_no = pattern_size();
    hits_no = 0;
    player_x = 3;
    player_y = 4;
    move_clock = 0;
    sec_clock = 0;
    time_left = level_seconds();
    for (i = 0; i < quota_no; i++) {
        idx = 0;
        for (tries = 0; tries < 40; tries++) {
            idx = rng_next(COLS * ROWS);
            if (!cell_state[idx])
                break;
        }
        while (cell_state[idx])
            idx = (idx + 1) % (COLS * ROWS);
        cell_state[idx] = 1;
        guard_state[i] = 1;
        guard_x[i] = idx % COLS;
        guard_y[i] = idx / COLS;
        guard_speed[i] = 0;
    }
    spawn_no = quota_no;
    show_pattern();
}

static void setup_game(void)
{
    games++;
    score = 0;
    lives = vidas_opt ? 5 : 3;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    landed_no = 0;
    end_reason = 0;
    rng_state = (unsigned int)(34567 + frame_no * 41);
    setup_level();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    draw_game_over();
    sync_score();
}

static void level_won(void)
{
    int bonus;
    bonus = 100 + level_no * 20 + time_left;
    score += (unsigned int)bonus;
    landed_no++;
    sfx_fanfare();
    set_msg("NIVEL! M SEGUE");
    game_state = 4;
    draw_hud();
    sync_score();
}

static void hide_pattern(void)
{
    int i;
    for (i = 0; i < MAX_TARGET; i++)
        if (guard_state[i])
            draw_stamp_cell(guard_x[i], guard_y[i], 0);
    game_state = 2;
    move_clock = 0;
    sec_clock = 0;
    set_msg("REPRODUZA!");
    draw_cursor();
    draw_hud();
    sync_score();
}

static void stamp_cell(void)
{
    int idx, st, i;
    idx = player_y * COLS + player_x;
    st = cell_state[idx];
    if (st == 2 || st == 3) {
        set_msg("JA MARCADO");
        sfx_bad();
        draw_hud();
        return;
    }
    shots_no++;
    if (st == 1) {
        cell_state[idx] = 2;
        for (i = 0; i < MAX_TARGET; i++)
            if (guard_state[i]
                && guard_x[i] == player_x
                && guard_y[i] == player_y)
                guard_state[i] = 0;
        hits_no++;
        kills_no++;
        score += 50;
        sfx_flag();
        draw_stamp_cell(player_x, player_y, 2);
        draw_cursor();
        if (hits_no >= quota_no) {
            level_won();
            return;
        }
        set_msg("ACERTOU! +50");
    } else {
        cell_state[idx] = 3;
        deaths++;
        lives--;
        sfx_boom();
        draw_stamp_cell(player_x, player_y, 3);
        draw_cursor();
        if (lives <= 0) {
            game_over();
            return;
        }
        set_msg("ERROU! -VIDA");
    }
    draw_hud();
    sync_score();
}

static void time_out(void)
{
    lives--;
    deaths++;
    sfx_boom();
    if (lives <= 0) {
        game_over();
        return;
    }
    time_left = level_seconds();
    set_msg("TEMPO! OLHE");
    show_pattern();
    set_msg("TEMPO! OLHE");
    draw_hud();
}

static void play_frame(int input)
{
    int nx, ny;
    if (game_state == 6) {
        show_timer--;
        if (show_timer <= 0)
            hide_pattern();
        sync_score();
        return;
    }
    /* marcar: M no teclado, fogo no joystick */
    if (control_joystick_mode) {
        if (ev_char == '9') {
            stamp_cell();
            return;
        }
    } else if (ev_char == 'M') {
        stamp_cell();
        return;
    }
    if (move_clock > 0)
        move_clock--;
    nx = player_x;
    ny = player_y;
    if (input & MOVE_LEFT) nx--;
    if (input & MOVE_RIGHT) nx++;
    if (input & MOVE_UP) ny--;
    if (input & MOVE_DOWN) ny++;
    if (nx < 0) nx = 0;
    if (nx >= COLS) nx = COLS - 1;
    if (ny < 0) ny = 0;
    if (ny >= ROWS) ny = ROWS - 1;
    if ((nx != player_x || ny != player_y)
        && move_clock <= 0) {
        erase_cursor_at(player_x, player_y);
        player_x = nx;
        player_y = ny;
        draw_cursor();
        move_clock = speed_opt ? 3 : 6;
        sfx_ok();
    }
    if (!(input & (MOVE_LEFT | MOVE_RIGHT
                   | MOVE_UP | MOVE_DOWN)))
        move_clock = 0;
    sec_clock++;
    if (sec_clock >= 30) {
        sec_clock = 0;
        time_left--;
        if (time_left <= 0) {
            time_out();
            return;
        }
        draw_hud();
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
    round_no = 11401;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    diff_opt = 1;
    vidas_opt = 0;
    speed_opt = 0;
    player_x = 3;
    player_y = 4;
    invuln_no = 0;
    show_timer = 0;
    rng_state = 23456;
    scopy(cur_word, "KALEIDOSCOPE");
    word_len = 12;
    game_state = 0;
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
    clear_nasties();
    sync_score();
    lines_valid = 0;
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
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                vidas_opt = vidas_opt ? 0 : 1;
                players_mode = vidas_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                speed_opt = speed_opt ? 0 : 1;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9' || ev_char == 'Y'
                       || ev_char == '1' || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 6) {
            play_frame(input);
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if (ev_char == '9') {
                    level_no++;
                    setup_level();
                }
            } else if (ev_char == 'M'
                       || ev_char == '[') {
                level_no++;
                setup_level();
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_field_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == '['
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA",
                           C_TXT);
            } else
                play_frame(input);
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0)
                ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
