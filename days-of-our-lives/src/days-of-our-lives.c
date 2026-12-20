/*
 * DAYS OF OUR LIVES ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricao
 * publica: a lista NVG/World of Spectrum
 * (oth-zx81) registra "Days Of Our Lives.
 * Calculates how many days you have
 * lived. ZX81", arquivo dolives.p.
 * Editora e ano nao constam dessa
 * descricao. Titulo e slug
 * days-of-our-lives conferidos com
 * grep -i contra o CATALOGO-ZX81.md e
 * o repo/ (450 titulos): ausentes.
 * Recriacao original a partir da
 * descricao publica, sem ROM, codigo
 * ou arte copiados. Adaptacao declarada:
 * o calculo de dias vividos vira jogo
 * de datas/quiz: dadas a data de
 * nascimento e a data de hoje, escolher
 * entre 4 opcoes quantos dias foram
 * vividos (conta exata, com anos
 * bissextos). Valores, vidas, timer,
 * niveis, opcoes e ritmo sao desta
 * conversao. Opcoes no titulo: A
 * dificuldade FACIL/NORMAL/DIFICIL
 * (intervalo de anos, distancia das
 * opcoes erradas e tempo), Z vidas
 * 3/5, 2 tempo rapido sim/nao.
 * Teclado O/P/A/Z move o cursor entre
 * as opcoes e M confirma; joystick 1
 * direcoes e fogo confirma (Q e o
 * baixo do joystick 1). Nao misture
 * os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 114, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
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
    if (scale == 2 && x >= 0 && (x & 3) == 0) {
        /* caminho rapido: texto de painel/opcoes
         * sobre o fundo, 2 bytes por caractere e
         * linha do glifo (escala 2), direto na
         * VRAM. Sem isto, redesenhar a pergunta
         * levava mais de um segundo e perdia
         * teclas apertadas durante o desenho. */
        unsigned char *p;
        int bg, bits, v0, v1, v2, b0, b1;
#ifdef MONO
        bg = 3;
#else
        bg = 2;
#endif
        p = (unsigned char *)(0x8000 + y * 32
                              + (x >> 2));
        for (; *s; s++) {
            g = glyph_for(*s);
            for (r = 0; r < 5; r++) {
                bits = (int)((g >> (12 - r * 3)) & 7);
                v2 = (bits & 4) ? c : bg;
                v1 = (bits & 2) ? c : bg;
                v0 = (bits & 1) ? c : bg;
                b0 = (v2 << 6) | (v2 << 4)
                     | (v1 << 2) | v1;
                b1 = (v0 << 6) | (v0 << 4)
                     | (bg << 2) | bg;
                p[r * 64] = (unsigned char)b0;
                p[r * 64 + 1] = (unsigned char)b1;
                p[r * 64 + 32] = (unsigned char)b0;
                p[r * 64 + 33] = (unsigned char)b1;
            }
            p += 2;
        }
        return;
    }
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
/* letras de bloco 3x3 (placar/painel SG6);
 * digitos com desenho 3x3 proprio, pois
 * amostrar a fonte 3x5 fechava o 2 e o 5
 * em bloco solido e as datas/opcoes sao
 * o coracao deste jogo */
static const unsigned int mini_digit[10] = {
    0x1EF, 0x0B7, 0x197, 0x1DF, 0x179,
    0x1F3, 0x0FF, 0x1CA, 0x17D, 0x1DE
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        unsigned int g;
        int digit;
        digit = (*s >= '0' && *s <= '9');
        if (digit)
            g = mini_digit[*s - '0'];
        else
            g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++) {
                int bits;
                if (digit)
                    bits = (int)((g >> (6 - r * 3)) & 7);
                else
                    bits = (int)((g >> (12 - r * 6)) & 7);
                if (bits & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
            }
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

/* ---------------- o jogo: DAYS OF OUR LIVES ----------------
 * O original calcula quantos dias voce
 * viveu. Aqui vira quiz de datas: dadas
 * a data de nascimento e a de hoje,
 * escolher entre 4 opcoes o numero
 * exato de dias (com anos bissextos).
 * Acerto vale 100 + segundos restantes;
 * erro ou fim do tempo custa uma vida;
 * 3 acertos fecham o nivel com bonus.
 * Dificuldade muda o intervalo de anos,
 * a distancia das opcoes erradas e o
 * tempo. Adaptacao declarada. */
#if defined(SG6)
#define COL_BG     4
#define COL_PAGE   1
#define COL_RING   3
#define COL_GRID   2
#define COL_CURSOR 0
#elif defined(MONO)
#define COL_BG     1
#define COL_PAGE   1
#define COL_RING   0
#define COL_GRID   0
#define COL_CURSOR 0
#else
#define COL_BG     2
#define COL_PAGE   1
#define COL_RING   3
#define COL_GRID   2
#define COL_CURSOR 0
#endif

#define QUOTA 3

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
int guard_x[8], guard_y[8];
unsigned char guard_state[8];
unsigned char guard_speed[8];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[12];
int word_len, errors_no, max_errors;
int birth_d, birth_m, birth_y;
int today_d, today_m, today_y;
unsigned int answer_days;
unsigned int opt_days[4];
int correct_idx, sel_idx;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};

static int diff_opt, vidas_opt;
int speed_opt;
static int timer_max, move_cool, last_bar_w;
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

static void num_to_str_u(char *dst, unsigned int value)
{
    char tmp[8];
    int i = 0, j = 0;
    if (value == 0)
        tmp[i++] = '0';
    while (value > 0) {
        tmp[i++] = (char)('0' + value % 10U);
        value /= 10U;
    }
    while (i > 0)
        dst[j++] = tmp[--i];
    dst[j] = 0;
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

static void pair_u(char *buf, const char *label,
                   unsigned int v)
{
    char num[10];
    scat(buf, label);
    num_to_str_u(num, v);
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

/* conta exata de dias, com bissextos */
static int is_leap(int y)
{
    if (y % 400 == 0) return 1;
    if (y % 100 == 0) return 0;
    if (y % 4 == 0) return 1;
    return 0;
}

static unsigned int days_since_1900(int d, int m, int y)
{
    static const int cum[12] = {
        0, 31, 59, 90, 120, 151,
        181, 212, 243, 273, 304, 334
    };
    unsigned int total;
    int leaps;
    total = (unsigned int)(y - 1900) * 365U;
    leaps = (y - 1) / 4 - (y - 1) / 100
            + (y - 1) / 400 - 460;
    total += (unsigned int)leaps;
    total += (unsigned int)cum[m - 1];
    if (m > 2) {
        if (is_leap(y))
            total += 1U;
    }
    total += (unsigned int)(d - 1);
    return total;
}

static void append_ch(char *buf, char ch)
{
    int n = slen(buf);
    buf[n] = ch;
    buf[n + 1] = 0;
}

static void append_2dig(char *buf, int v)
{
    append_ch(buf, (char)('0' + v / 10));
    append_ch(buf, (char)('0' + v % 10));
}

static void date_str(char *buf, const char *label,
                     int d, int m, int y)
{
    char num[10];
    buf[0] = 0;
    scat(buf, label);
    append_2dig(buf, d);
    scat(buf, "/");
    append_2dig(buf, m);
    scat(buf, "/");
    num_to_str(num, y);
    scat(buf, num);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11400 + level_no;
    enemy_no = 4;
    guard_no = correct_idx;
    target_x = correct_idx;
    target_y = correct_idx >> 1;
    exit_x = correct_idx & 1;
    exit_y = target_y;
    quota_no = QUOTA;
    timer_no = time_left;
    bullet_no = shots_no;
    lamp_left = speed_opt;
    holes_no = spawn_no;
    speed_no = diff_opt;
    treasure_left = quota_no - hits_no;
    treasure_got = kills_no;
    exit_open = 1;
    cell_x = player_x;
    cell_y = player_y;
    phase_no = deaths;
    facing_no = vidas_opt;
    dist_no = sel_idx;
    errors_no = deaths;
    max_errors = lives + deaths;
    treasure_x[0] = (int)(answer_days & 0x7FFFU);
    treasure_y[0] = birth_y;
    treasure_state[0] = 1;
    guard_x[0] = birth_y;
    guard_y[0] = today_y;
    guard_state[0] = 1;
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
         + hits_no * 100 + time_left / 30;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " NIV", level_no);
    pair(buf, " VID", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " AC", hits_no);
    pair(buf, "/3 T", time_left / 30);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, "ESCOLHA OS DIAS",
                         C_TXT);
    lines_valid = 1;
}

/* calendario decorativo (titulo e fim) */
static void draw_calendar(int cx, int cy)
{
    int i, j;
    box_log(cx + 8, cy - 6, 4, 12, COL_RING);
    box_log(cx + 36, cy - 6, 4, 12, COL_RING);
    box_log(cx, cy, 48, 44, COL_RING);
    box_log(cx + 2, cy + 2, 44, 40, COL_PAGE);
    box_log(cx + 2, cy + 2, 44, 10, COL_RING);
    for (j = 0; j < 3; j++)
        for (i = 0; i < 4; i++)
            box_log(cx + 6 + i * 10, cy + 17 + j * 8,
                    5, 4, COL_GRID);
}

static void draw_option(int i)
{
    char buf[12];
    int col, row, x;
    col = i & 1;
    row = 6 + (i >> 1);
    x = col * 64;
    buf[0] = 0;
    scat(buf, i == sel_idx ? ">" : " ");
    pair_u(buf, "", opt_days[i]);
#ifdef SG6
    rect_el(x >> 1, row * 4, 32, 4, COL_BG);
#else
    rect(x, row * 16, 64, 16, COL_BG);
#endif
    if (i == sel_idx) {
        /* moldura do cursor, so nas bordas,
         * desenhada antes do texto; na SG6
         * sem a borda de cima, que cairia
         * sobre a primeira linha do texto */
#ifndef SG6
        box_log(x, row * 16, 62, 2, COL_CURSOR);
#endif
        box_log(x, row * 16 + 14, 62, 2, COL_CURSOR);
        box_log(x, row * 16, 2, 16, COL_CURSOR);
        box_log(x + 60, row * 16, 2, 16, COL_CURSOR);
    }
#ifdef SG6
    mini_text((x >> 1) + 2, row * 4, buf,
              i == sel_idx ? C_ACC : C_TXT);
#else
    draw_text_xy(x + 4, row * 16 + 2, buf,
                 i == sel_idx ? C_ACC : C_TXT, 2);
#endif
}

static void draw_timer_bar(int force)
{
    int w;
    if (timer_max <= 0)
        w = 0;
    else
        w = (int)(112L * (long)time_left
                  / (long)timer_max);
    if (w < 0) w = 0;
    if (w > 112) w = 112;
    if (!force && w == last_bar_w)
        return;
    last_bar_w = w;
    box_log(8, 148, 112, 8, COL_BG);
    if (w > 0)
        box_log(8, 148, w, 8, COL_RING);
}

/* linhas fixas da tela da pergunta: desenhadas
 * uma vez por nivel, nao a cada pergunta */
static void draw_static(void)
{
    panel_line(4, "QUANTOS DIAS", C_ACC);
    panel_line(5, "VOCE JA VIVEU", C_TXT);
    panel_line(8, control_joystick_mode
               ? "FOGO CONFIRMA" : "M CONFIRMA",
               C_TXT);
    panel_line(10, "TEMPO", C_ACC);
}

static void draw_question(void)
{
    char buf[20];
    int i;
    date_str(buf, "NASC ", birth_d, birth_m, birth_y);
    panel_line(2, buf, C_TXT);
    date_str(buf, "HOJE ", today_d, today_m, today_y);
    panel_line(3, buf, C_TXT);
    for (i = 0; i < 4; i++)
        draw_option(i);
    last_bar_w = -1;
    draw_timer_bar(1);
    draw_hud();
    sync_score();
}

static void draw_field_full(void)
{
    clear_screen();
    draw_static();
    lines_valid = 0;
    draw_question();
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "QUANTOS DIAS"
    };
    clear_screen();
    panel_line(0, "DAYS OF OUR", C_ACC);
    panel_line(1, "LIVES", C_TXT);
    draw_calendar(40, 40);
    panel_lines(ls, 2, 6);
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
        "NASC E HOJE",
        "QUANTOS DIAS",
        "VOCE JA VIVEU",
        "ESCOLHA 1 DE 4",
        "EX 01/01/2000",
        "A 01/01/2026",
        "= 9497 DIAS"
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
    draw_calendar(40, 52);
    panel_line(0, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ACERTOS ", kills_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    pair_u(buf, "ULTIMA ERA ", answer_days);
    panel_line(9, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void new_question(void)
{
    int span, i, k, set_no;
    int off[3];
    if (diff_opt == 0)
        span = 5 + rng_next(11);
    else if (diff_opt == 1)
        span = 16 + rng_next(25);
    else
        span = 40 + rng_next(41);
    span += (level_no - 1) * 2;
    if (span > 85) span = 85;
    today_y = 2015 + rng_next(12);
    birth_y = today_y - span;
    birth_m = 1 + rng_next(12);
    birth_d = 1 + rng_next(28);
    today_m = 1 + rng_next(12);
    today_d = 1 + rng_next(28);
    answer_days = days_since_1900(today_d, today_m,
                                  today_y)
                - days_since_1900(birth_d, birth_m,
                                  birth_y);
    set_no = rng_next(3);
    if (diff_opt == 0) {
        if (set_no == 0) {
            off[0] = 365; off[1] = -365; off[2] = 730;
        } else if (set_no == 1) {
            off[0] = -730; off[1] = 365; off[2] = -365;
        } else {
            off[0] = 1095; off[1] = -365; off[2] = 365;
        }
    } else if (diff_opt == 1) {
        if (set_no == 0) {
            off[0] = 30; off[1] = -30; off[2] = 365;
        } else if (set_no == 1) {
            off[0] = -365; off[1] = 30; off[2] = -90;
        } else {
            off[0] = 90; off[1] = -30; off[2] = 30;
        }
    } else {
        if (set_no == 0) {
            off[0] = 1; off[1] = -1; off[2] = 7;
        } else if (set_no == 1) {
            off[0] = -7; off[1] = 1; off[2] = -1;
        } else {
            off[0] = -1; off[1] = 7; off[2] = -7;
        }
    }
    correct_idx = rng_next(4);
    k = 0;
    for (i = 0; i < 4; i++) {
        if (i == correct_idx)
            opt_days[i] = answer_days;
        else {
            opt_days[i] = (unsigned int)
                ((int)answer_days + off[k]);
            k++;
        }
    }
    sel_idx = 0;
    player_x = 0;
    player_y = 0;
    move_cool = 0;
    if (diff_opt == 0)
        timer_max = 2700;
    else if (diff_opt == 1)
        timer_max = 1800;
    else
        timer_max = 1200;
    timer_max -= (level_no - 1) * 60;
    if (timer_max < 600) timer_max = 600;
    if (speed_opt)
        timer_max /= 2;
    time_left = timer_max;
    spawn_no++;
    game_state = 2;
    draw_question();
}

static void setup_level(void)
{
    hits_no = 0;
    set_msg("");
    clear_screen();
    draw_static();
    lines_valid = 0;
    new_question();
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
    spawn_no = 0;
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
    bonus = 100 + level_no * 20;
    score += (unsigned int)bonus;
    landed_no++;
    sfx_fanfare();
    set_msg("NIVEL! M SEGUE");
    game_state = 4;
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void miss_question(int timed_out)
{
    char buf[20];
    deaths++;
    lives--;
    sfx_boom();
    if (lives <= 0) {
        game_over();
        return;
    }
    buf[0] = 0;
    pair_u(buf, timed_out ? "TEMPO ERA " : "ERRADO ERA ",
           answer_days);
    set_msg(buf);
    new_question();
}

static void answer_confirm(void)
{
    char buf[20];
    int bonus;
    shots_no++;
    if (sel_idx == correct_idx) {
        hits_no++;
        kills_no++;
        bonus = 100 + time_left / 30;
        score += (unsigned int)bonus;
        sfx_flag();
        if (hits_no >= QUOTA) {
            level_won();
            return;
        }
        buf[0] = 0;
        pair(buf, "CERTO! +", bonus);
        set_msg(buf);
        new_question();
    } else
        miss_question(0);
}

static void play_frame(int input)
{
    int col, row, old;
    if (move_cool > 0)
        move_cool--;
    col = player_x;
    row = player_y;
    if (move_cool == 0) {
        if (input & MOVE_LEFT) col--;
        if (input & MOVE_RIGHT) col++;
        if (input & MOVE_UP) row--;
        if (input & MOVE_DOWN) row++;
        if (col < 0) col = 0;
        if (col > 1) col = 1;
        if (row < 0) row = 0;
        if (row > 1) row = 1;
        if (col != player_x || row != player_y) {
            old = sel_idx;
            player_x = col;
            player_y = row;
            sel_idx = row * 2 + col;
            /* desenho incremental: so as
             * duas opcoes afetadas */
            draw_option(old);
            draw_option(sel_idx);
            move_cool = 4;
            sfx_ok();
        }
    }
    time_left--;
    if (time_left <= 0) {
        shots_no++;
        miss_question(1);
        return;
    }
    if (time_left % 30 == 0) {
        lines_valid = 0;
        draw_hud();
    }
    draw_timer_bar(0);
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
    player_x = 0;
    player_y = 0;
    sel_idx = 0;
    correct_idx = 0;
    birth_d = 1; birth_m = 1; birth_y = 2000;
    today_d = 1; today_m = 1; today_y = 2026;
    answer_days = 9497U;
    opt_days[0] = 9497U;
    opt_days[1] = 9527U;
    opt_days[2] = 9467U;
    opt_days[3] = 9862U;
    time_left = 0;
    timer_max = 1800;
    rng_state = 23456;
    scopy(cur_word, "DAYS");
    word_len = 4;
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
            } else if (control_joystick_mode
                       && ev_char == '9') {
                answer_confirm();
            } else if (!control_joystick_mode
                       && (ev_char == 'M'
                           || ev_char == '\\')) {
                answer_confirm();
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
