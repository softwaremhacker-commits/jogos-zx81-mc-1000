/*
 * TABLES COUNTDOWN ZX81 -> CCE MC-1000
 * Troca declarada: o pedido era Countdown
 * (letras/numeros do programa de TV), mas
 * nao se confirmou edicao ZX81 dele: a
 * adaptacao do programa de TV e do ZX
 * Spectrum/C64/BBC (Macsen/Central
 * Solutions, 1985/86) e no ZX81 "Countdown"
 * e a serie educativa da AVC Software
 * (French/Tables/Similes Countdown).
 * Entrou TABLES COUNTDOWN, dessa serie:
 * edicao ZX81 confirmada pela resenha na
 * Sinclair User de set/1982 (AVC Software,
 * 3 libras: testa as quatro operacoes, sem
 * ajuda, em quatro niveis, com recompensa
 * grafica e placar) e pela lista de fitas
 * ZX81 do zx81stuff.org.uk. Slug
 * tables-countdown conferido contra o
 * CATALOGO-ZX81.md e o repo/: ausente.
 * Recriacao original a partir da descricao
 * publica, sem ROM, codigo ou arte
 * copiados. Adaptacoes declaradas no
 * codigo e no README. Textos em pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 117, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick (Q=baixo so no
 * joystick 1), desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (pretas sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * painel em letras de bloco, EMU1000 nao
 * renderiza SG6). BSS<$4000.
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
/* CG6: ceu azul, texto amarelo,
 * ameaca vermelha, gema verde */
#define C_BG      0  /* feltro verde */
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
    ld      (hl), 0x00  /* feltro verde CG6 */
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

static const unsigned int font[47] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38, 0x724F, 0x72C2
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
    if (ch == ']') return font[45];
    if (ch == '?') return font[46];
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
        bg = 0;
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
        /* simbolos com desenho 3x3 proprio:
         * amostrar a fonte 3x5 apagava o = */
        if (*s == '+') { digit = 1; g = 0x0BA; }
        else if (*s == '-') { digit = 1; g = 0x038; }
        else if (*s == 'X') { digit = 1; g = 0x155; }
        else if (*s == '/') { digit = 1; g = 0x054; }
        else if (*s == '=') { digit = 1; g = 0x1C7; }
        else if (*s == '?') { digit = 1; g = 0x1CA; }
        else if (*s == ']') { digit = 1; g = 0x1CF; }
        else if (*s == '!') { digit = 1; g = 0x092; }
        else if (digit)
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

/* matriz completa: 8 linhas (latch ~(1<<linha)),
 * 6 colunas; colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco,
 * ] = apaga) / 01234567 / 89:;,-./
 * Borda de subida por tecla, ev_char = tecla nova. */
static unsigned char ev_prev_mat[8];

static void poll_input(void)
{
    static const char *const col_chars[6] = {
        "@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
        "XYZ[\\]^_", "01234567", "89:;,-./"
    };
    int line, col;
    unsigned char cur, fresh;
    ev_char = 0;
    for (line = 0; line < 8; line++) {
        cur = scan_line((unsigned char)~(1 << line))
              & 0x3F;
        fresh = (unsigned char)(cur
                & (unsigned char)~ev_prev_mat[line]);
        if (fresh && !ev_char) {
            for (col = 0; col < 6; col++) {
                if (fresh & (1 << col)) {
                    const char *cs = col_chars[col];
                    ev_char = cs[line];
                    break;
                }
            }
        }
        ev_prev_mat[line] = cur;
    }
}

static void input_reset(void)
{
    int i;
    for (i = 0; i < 8; i++)
        ev_prev_mat[i] = 0;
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

/* ---------------- o jogo: TABLES COUNTDOWN ----------------
 * Original ZX81 (AVC Software, resenha na
 * Sinclair User de set/1982): testa as
 * quatro operacoes, sem ajuda, em quatro
 * niveis de dificuldade, com recompensa
 * grafica e placar. Recriacao original a
 * partir dessa descricao publica, sem ROM,
 * codigo ou arte copiados.
 * Adaptacoes declaradas: contagem
 * regressiva por pergunta (o "countdown"
 * do titulo), opcao de operacoes e de
 * 10/20 perguntas, pontos com bonus de
 * tempo e de sequencia, seletor de digitos
 * para o joystick, estrela de recompensa
 * por acerto e nota final sao desta
 * conversao. Respostas nunca negativas e
 * divisao sempre exata. Textos em pt-BR
 * sem acentos.
 * q_op: 0 soma, 1 subtracao, 2 mult., 3 div.
 * game_state: 0 titulo, 1 ajuda, 2 jogo,
 * 3 pausa, 4 fim. phase_no: 0 respondendo,
 * 1 mostrando o resultado. */
#if defined(SG6)
#define COL_BG     4
#define COL_FRAME  2
#define COL_STAR   1
#define COL_CURSOR 3
#elif defined(MONO)
#define COL_BG     1
#define COL_FRAME  0
#define COL_STAR   0
#define COL_CURSOR 0
#else
#define COL_BG     0
#define COL_FRAME  2
#define COL_STAR   1
#define COL_CURSOR 3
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

int q_a, q_b, q_op, q_answer;
int ans_value, ans_len, question_no;
int correct_no, wrong_no, streak_no, best_streak;
int last_result, last_answer, last_points;
int selector_no, reward_no, time_frames;
int time_total_frames, feedback_frames;
int level_opt, ops_opt, total_opt;
static char ans_digits[6];
static unsigned int rng_state;
static int move_cool, elapsed_frames, shown_sec;
static unsigned int time_deadline;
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

static void small_text(int x, int y, const char *s,
                       unsigned char c)
{
#ifdef SG6
    mini_text(x >> 1, y >> 2, s, c);
#else
    draw_text_xy(x, y, s, c, 1);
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

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static int time_seconds(void)
{
    return (time_frames + 29) / 30;
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11700 + level_opt * 10 + ops_opt;
    level_no = level_opt + 1;
    skill_mode = ops_opt;
    lives = correct_no;
    player_x = selector_no;
    player_y = question_no;
    deaths = wrong_no;
    hits_no = correct_no;
    shots_no = correct_no + wrong_no;
    time_left = time_seconds();
    timer_no = time_left;
    target_x = q_answer;
    target_y = q_a;
    exit_x = q_b;
    exit_y = q_op;
    enemy_no = streak_no;
    guard_no = best_streak;
    quota_no = total_opt ? 20 : 10;
    treasure_left = quota_no - shots_no;
    treasure_got = reward_no;
    exit_open = (game_state == 4);
    cell_x = ans_value;
    cell_y = ans_len;
    facing_no = total_opt;
    dist_no = last_points;
    holes_no = last_result;
    speed_no = level_opt;
    lamp_left = feedback_frames;
    max_errors = errors_no;
    treasure_x[0] = q_a;
    treasure_y[0] = q_b;
    treasure_state[0] = (unsigned char)q_op;
    guard_x[0] = correct_no;
    guard_y[0] = wrong_no;
    guard_x[1] = ans_value;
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

static const char *ops_name(void)
{
    if (ops_opt == 1) return "+ E -";
    if (ops_opt == 2) return "X E /";
    return "TODAS";
}

static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = question_no * 131 + correct_no * 17
         + wrong_no * 7 + level_opt;
    kb = (int)score * 3 + msg_id * 10
         + time_seconds() + streak_no * 100;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "NIVEL", level_opt + 1);
    pair(buf, " PERG ", question_no);
    pair(buf, "/", total_opt ? 20 : 10);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    draw_line_cached(1, 1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "TEMPO ", time_seconds());
    pair(buf, " SEQ ", streak_no);
    draw_line_cached(2, 8, buf, C_TXT);
    if (msg_buf[0])
        draw_line_cached(3, 6, msg_buf, C_ACC);
    lines_valid = 1;
}

/* recompensa grafica: uma estrela (bloco
 * com pontas) por acerto, ate 20 */
static void draw_reward(int y)
{
    int i, x;
    box_log(4, y, 120, 12, COL_BG);
    for (i = 0; i < reward_no && i < 20; i++) {
        x = 6 + i * 6;
        box_log(x, y + 2, 4, 8, COL_STAR);
        box_log(x - 1, y + 4, 6, 4, COL_STAR);
    }
}

static void draw_question(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "", q_a);
    if (q_op == 0) scat(buf, " + ");
    else if (q_op == 1) scat(buf, " - ");
    else if (q_op == 2) scat(buf, " X ");
    else scat(buf, " / ");
    pair(buf, "", q_b);
    scat(buf, " = ?");
    panel_line(2, "QUANTO E", C_TXT);
    panel_line(3, buf, C_ACC);
}

static void draw_answer(void)
{
    char buf[36];
    int i;
    buf[0] = 0;
    scat(buf, "= ");
    if (ans_len == 0)
        scat(buf, "-");
    else
        for (i = 0; i < ans_len; i++) {
            char one[2];
            one[0] = ans_digits[i];
            one[1] = 0;
            scat(buf, one);
        }
    panel_line(5, buf, C_TXT);
}

static void draw_timer_bar(void)
{
    int w;
    box_log(14, 114, 100, 10, COL_FRAME);
    box_log(16, 116, 96, 6, COL_BG);
    if (time_total_frames > 0) {
        w = (96 * time_seconds())
            / (time_total_frames / 30);
        if (w > 0)
            box_log(16, 116, w, 6,
                    time_seconds() <= 5
                    ? C_ACC : COL_STAR);
    }
}

static void draw_selector_cursor(void)
{
    box_log(24, 157, 80, 3, COL_BG);
    box_log(24 + selector_no * 8, 157, 6, 3,
            COL_CURSOR);
}

static void draw_selector(void)
{
    panel_line(9, "0123456789", C_TXT);
    draw_selector_cursor();
}

static void draw_play_full(void)
{
    clear_screen();
    lines_valid = 0;
    hud_key_a = -1;
    draw_hud();
    draw_question();
    draw_reward(66);
    draw_answer();
    if (msg_buf[0])
        panel_line(6, msg_buf, C_ACC);
    draw_timer_bar();
    draw_selector();
    if (control_joystick_mode) {
        panel_line(10, "FOGO DIGITA", C_TXT);
        panel_line(11, "CIMA CONFIRMA", C_ACC);
    } else {
        panel_line(10, "ENTER CONFIRMA", C_TXT);
        panel_line(11, "] APAGA", C_ACC);
    }
    lines_valid = 1;
}

static void draw_deco(void)
{
    int i, x;
    panel_line(2, "+ - X /", C_ACC);
    panel_line(3, "7 X 8 = 56", C_TXT);
    panel_line(4, "9 + 6 = 15", C_ACC);
    box_log(14, 34, 3, 46, COL_FRAME);
    box_log(111, 34, 3, 46, COL_FRAME);
    for (i = 0; i < 5; i++) {
        x = 34 + i * 14;
        box_log(x, 84, 4, 8, COL_STAR);
        box_log(x - 1, 86, 6, 4, COL_STAR);
    }
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "4 OPERACOES"
    };
    clear_screen();
    panel_line(0, "TABLES", C_ACC);
    panel_line(1, "COUNTDOWN", C_TXT);
    draw_deco();
    panel_lines(ls, 2, 6);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A NIVEL ", level_opt + 1);
    draw_line_cached(0, 9, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    scat(buf, "Z OPS ");
    scat(buf, ops_name());
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 PERGUNTAS ", total_opt ? 20 : 10);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[9] = {
        "RESPONDA A CONTA",
        "ANTES DO TEMPO",
        "ACABAR: + - X /",
        "SEM AJUDA!",
        "ACERTO VALE",
        "PONTOS E ESTRELA",
        "DIGITE E ENTER",
        "] APAGA",
        "ESPACO PAUSA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 9, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_end(void)
{
    char buf[36];
    clear_screen();
    lines_valid = 0;
    if (end_reason == 2)
        panel_line(0, "EXCELENTE!", C_ACC);
    else if (end_reason == 1)
        panel_line(0, "MUITO BEM!", C_ACC);
    else
        panel_line(0, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "ACERTOS ", correct_no);
    pair(buf, "/", total_opt ? 20 : 10);
    panel_line(1, buf, C_TXT);
    draw_reward(36);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MELHOR SEQ ", best_streak);
    panel_line(5, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_opt + 1);
    scat(buf, " OPS ");
    scat(buf, ops_name());
    panel_line(6, buf, C_TXT);
    panel_line(8, "M NOVO JOGO", C_TXT);
    panel_line(9, "T TITULO", C_ACC);
}

static void gen_question(void)
{
    int lo, hi, d, q;
    if (ops_opt == 0)
        q_op = rnd(4);
    else if (ops_opt == 1)
        q_op = rnd(2);
    else
        q_op = 2 + rnd(2);
    if (q_op == 0) {
        hi = 10;
        if (level_opt == 1) hi = 50;
        if (level_opt == 2) hi = 99;
        if (level_opt == 3) hi = 199;
        q_a = 2 + rnd(hi - 1);
        q_b = 2 + rnd(level_opt == 3 ? 98 : hi - 1);
        q_answer = q_a + q_b;
    } else if (q_op == 1) {
        hi = 10;
        if (level_opt == 1) hi = 50;
        if (level_opt == 2) hi = 99;
        if (level_opt == 3) hi = 199;
        q_a = 3 + rnd(hi - 2);
        q_b = 1 + rnd(q_a - 1);
        q_answer = q_a - q_b;
    } else if (q_op == 2) {
        if (level_opt == 0) {
            q_a = 2 + rnd(4);
            q_b = 2 + rnd(4);
        } else if (level_opt == 1) {
            q_a = 3 + rnd(7);
            q_b = 3 + rnd(7);
        } else if (level_opt == 2) {
            q_a = 6 + rnd(7);
            q_b = 3 + rnd(7);
        } else {
            q_a = 11 + rnd(9);
            q_b = 6 + rnd(4);
        }
        q_answer = q_a * q_b;
    } else {
        if (level_opt == 0) {
            d = 2 + rnd(4);
            q = 2 + rnd(4);
        } else if (level_opt == 1) {
            d = 2 + rnd(8);
            q = 2 + rnd(8);
        } else if (level_opt == 2) {
            d = 3 + rnd(10);
            q = 3 + rnd(10);
        } else {
            d = 6 + rnd(10);
            q = 6 + rnd(10);
        }
        q_b = d;
        q_a = d * q;
        q_answer = q;
    }
    lo = 0;
    ans_len = 0;
    ans_value = 0;
    ans_digits[0] = 0;
    phase_no = 0;
    last_result = 0;
    last_points = 0;
    time_total_frames = (30 - level_opt * 5) * 30;
    time_frames = time_total_frames;
    /* contagem por ticks (360 Hz), nao por
     * quadros: redesenhar o painel na SG6
     * nao acelera o relogio */
    time_deadline = ticks
        + (unsigned int)(time_total_frames * 12);
    shown_sec = time_seconds();
    set_msg("");
    sync_score();
    draw_play_full();
}

static void finish_game(void)
{
    int quota;
    quota = total_opt ? 20 : 10;
    games++;
    if (correct_no * 10 >= quota * 8)
        end_reason = 2;
    else if (correct_no * 10 >= quota * 5)
        end_reason = 1;
    else
        end_reason = 0;
    game_state = 4;
    sync_score();
    draw_end();
    sfx_fanfare();
}

static void after_feedback(void)
{
    int quota;
    quota = total_opt ? 20 : 10;
    if (question_no >= quota) {
        finish_game();
        return;
    }
    question_no++;
    gen_question();
}

static void show_result(void)
{
    char buf[36];
    phase_no = 1;
    feedback_frames = 45;
    if (last_result == 1) {
        buf[0] = 0;
        pair(buf, "CERTO! +", last_points);
        set_msg(buf);
        sfx_ok();
    } else if (last_result == 3) {
        buf[0] = 0;
        pair(buf, "TEMPO! ERA ", q_answer);
        set_msg(buf);
        sfx_bad();
    } else {
        buf[0] = 0;
        pair(buf, "ERRADO: ERA ", q_answer);
        set_msg(buf);
        sfx_bad();
    }
    sync_score();
    draw_hud();
    draw_reward(66);
}

static void submit_answer(void)
{
    if (phase_no != 0)
        return;
    if (ans_len == 0) {
        errors_no++;
        set_msg("DIGITE A RESPOSTA");
        draw_hud();
        sfx_bad();
        sync_score();
        return;
    }
    last_answer = ans_value;
    if (ans_value == q_answer) {
        last_result = 1;
        last_points = 10 * (level_opt + 1)
                      + time_seconds()
                      + streak_no * 2;
        score += (unsigned int)last_points;
        correct_no++;
        reward_no = correct_no;
        streak_no++;
        if (streak_no > best_streak)
            best_streak = streak_no;
    } else {
        last_result = 2;
        last_points = 0;
        wrong_no++;
        streak_no = 0;
    }
    show_result();
}

static void timeout_question(void)
{
    last_answer = ans_value;
    last_result = 3;
    last_points = 0;
    wrong_no++;
    streak_no = 0;
    time_frames = 0;
    draw_timer_bar();
    show_result();
}

static void type_digit(int d)
{
    if (phase_no != 0)
        return;
    if (ans_len >= 4) {
        errors_no++;
        sfx_bad();
        sync_score();
        return;
    }
    ans_digits[ans_len] = (char)('0' + d);
    ans_len++;
    ans_digits[ans_len] = 0;
    ans_value = ans_value * 10 + d;
    selector_no = d;
    draw_answer();
    draw_selector_cursor();
    sfx_flag();
    sync_score();
}

static void erase_digit(void)
{
    if (phase_no != 0 || ans_len == 0)
        return;
    ans_len--;
    ans_digits[ans_len] = 0;
    ans_value = ans_value / 10;
    draw_answer();
    sfx_flag();
    sync_score();
}

static void setup_game(void)
{
    score = 0;
    correct_no = 0;
    wrong_no = 0;
    streak_no = 0;
    best_streak = 0;
    reward_no = 0;
    errors_no = 0;
    elapsed_frames = 0;
    question_no = 1;
    selector_no = 0;
    rng_state = (unsigned int)(ticks
                + (unsigned int)frame_no * 251U
                + (unsigned int)games * 997U
                + 0x1234U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    game_state = 2;
    gen_question();
}

static void play_frame(int input)
{
    elapsed_frames++;
    if (phase_no == 1) {
        feedback_frames--;
        if (feedback_frames <= 0)
            after_feedback();
        sync_score();
        return;
    }
    if (move_cool > 0)
        move_cool--;
    else if (input & MOVE_LEFT) {
        selector_no--;
        if (selector_no < 0)
            selector_no = 9;
        move_cool = 8;
        draw_selector_cursor();
    } else if (input & MOVE_RIGHT) {
        selector_no++;
        if (selector_no > 9)
            selector_no = 0;
        move_cool = 8;
        draw_selector_cursor();
    }
    {
        int remain;
        remain = (int)(time_deadline - ticks);
        time_frames = remain > 0 ? remain / 12 : 0;
    }
    if (time_seconds() != shown_sec) {
        shown_sec = time_seconds();
        draw_timer_bar();
        draw_hud();
        if (shown_sec <= 5 && shown_sec > 0)
            sfx_flag();
    }
    if (time_frames <= 0)
        timeout_question();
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
    round_no = 11701;
    games = 0;
    hi_score = 0;
    score = 0;
    frame_no = 0;
    level_opt = 0;
    ops_opt = 0;
    total_opt = 0;
    players_mode = 1;
    cur_player = 0;
    correct_no = 0;
    wrong_no = 0;
    streak_no = 0;
    best_streak = 0;
    errors_no = 0;
    elapsed_frames = 0;
    question_no = 1;
    q_a = 7;
    q_b = 8;
    q_op = 2;
    q_answer = 56;
    ans_value = 0;
    ans_len = 0;
    selector_no = 0;
    reward_no = 0;
    phase_no = 0;
    last_result = 0;
    end_reason = 0;
    time_total_frames = 900;
    time_frames = 900;
    scopy(cur_word, "TABLES");
    word_len = 6;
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
                level_opt++;
                if (level_opt > 3) level_opt = 0;
                lines_valid = 0;
                draw_title_status();
                sync_score();
            } else if (ev_char == 'Z') {
                ops_opt++;
                if (ops_opt > 2) ops_opt = 0;
                lines_valid = 0;
                draw_title_status();
                sync_score();
            } else if (ev_char == '2') {
                total_opt = total_opt ? 0 : 1;
                lines_valid = 0;
                draw_title_status();
                sync_score();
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
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if (ev_char == '9') {
                    setup_game();
                } else if (ev_char == 'Q') {
                    lines_valid = 0;
                    draw_title();
                    game_state = 0;
                }
            } else if (ev_char == 'M'
                       || ev_char == '[') {
                setup_game();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[' || ev_char == '\\') {
                game_state = 2;
                time_deadline = ticks
                    + (unsigned int)(time_frames * 12);
                draw_play_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if (ev_char == '9')
                    type_digit(selector_no);
                else if (ev_char == 'I')
                    submit_answer();
                else if (ev_char == 'Q')
                    erase_digit();
            } else {
                if (ev_char >= '0' && ev_char <= '9')
                    type_digit(ev_char - '0');
                else if (ev_char == '['
                         || ev_char == 'M')
                    submit_answer();
                else if (ev_char == ']')
                    erase_digit();
                else if (ev_char == '\\') {
                    game_state = 3;
                    panel_line(5, "PAUSA", C_ACC);
                    panel_line(6, "ENTER VOLTA", C_TXT);
                } else if (ev_char == 'R')
                    setup_game();
            }
            if (game_state == 2)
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
