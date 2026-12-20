/*
 * MANCALA ZX81 -> CCE MC-1000
 * Troca declarada: o pedido era Klondike,
 * mas nao se confirmou edicao ZX81 distinta
 * dele: a Sinclair Library registra
 * "Klondike" so para ZX Spectrum 48K, o
 * "Patience" da Haven Hardware e de ZX
 * Spectrum (a resenha anuncia "ZX81 due
 * next month", sem prova de lancamento),
 * o indice NVG de snaps ZX81 nao traz
 * klondike/patience e o Solitaire ja
 * convertido (sequencia 22) ja e a
 * paciencia Klondike. Entrou MANCALA:
 * edicao ZX81 confirmada na pagina de
 * software ZX81 da RWAP, que lista
 * "Mancala" entre os programas de exemplo
 * do pacote Toddy Forth (kmurta, jan/2011)
 * para o ZX81; distinto do Awari ja
 * convertido (este e o Kalah, com
 * armazens, vez extra e captura da cova
 * oposta). Slug mancala conferido contra
 * o CATALOGO-ZX81.md e o repo/: ausente.
 * Recriacao original das regras classicas
 * do Kalah a partir de descricoes
 * publicas, sem ROM, codigo ou arte
 * copiados. Adaptacoes declaradas:
 * oponente do computador em 3 niveis,
 * opcoes de sementes/nivel/desfazer,
 * desfazer a ultima jogada (com a resposta
 * da CPU), contadores e pontos sao desta
 * conversao. Textos em pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 116, conjunto ZX 81 - MC 1000.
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
static unsigned long ev_prev; /* 18 teclas: nao cabe em 16 bits */
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[21] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD, 0xF7,
         0xDF, 0xFB, 0xEF, 0xDF, 0xBF};
    static const unsigned char mask[21] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04, 0x10,
         0x04, 0x04, 0x10, 0x10, 0x10};
    static const char chars[21] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q', '3',
         'U', 'R', '4', '5', '6'};
    unsigned long cur = 0;
    int i;
    for (i = 0; i < 21; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (1UL << i);
    ev_char = 0;
    for (i = 0; i < 21; i++)
        if ((cur & (1UL << i)) && !(ev_prev & (1UL << i))) {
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

/* ---------------- o jogo: MANCALA (KALAH) ----------------
 * Regras classicas: 6 covas por lado e um
 * armazem por jogador. Na vez, pegam-se
 * todas as sementes de uma cova propria e
 * semeia-se uma a uma nas covas seguintes,
 * passando pelo proprio armazem e pulando
 * o do adversario. Ultima semente no
 * proprio armazem: joga de novo. Ultima
 * semente em cova propria vazia com a
 * oposta cheia: captura as duas para o
 * armazem. Quando um lado esvazia, as
 * sementes restantes vao para o armazem
 * do dono do lado e vence quem tiver mais
 * no armazem. Opcoes no titulo: A sementes
 * por cova 3 a 6, Z nivel da CPU, 2
 * desfazer sim/nao. Adaptacoes: CPU em 3
 * niveis, desfazer com a resposta da CPU,
 * contadores e pontos sao desta conversao.
 * pits[0..5] covas do jogador, pits[6]
 * armazem do jogador, pits[7..12] covas da
 * CPU, pits[13] armazem da CPU. */
#if defined(SG6)
#define COL_BG     4
#define COL_BOARD  2
#define COL_PIT    1
#define COL_SEED_P 0
#define COL_SEED_C 3
#define COL_CURSOR 3
#elif defined(MONO)
#define COL_BG     1
#define COL_BOARD  0
#define COL_PIT    1
#define COL_SEED_P 0
#define COL_SEED_C 0
#define COL_CURSOR 0
#else
#define COL_BG     0
#define COL_BOARD  3
#define COL_PIT    1
#define COL_SEED_P 0
#define COL_SEED_C 3
#define COL_CURSOR 1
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

int pits[14];
int cursor_pit, moves_no, cpu_moves;
int captures_no, cpu_captures, extra_no;
int last_pit, last_capture, last_extra;
int animating, winner_no, total_seeds;
int undo_pits[14], undo_ok;
static int seeds_opt, diff_opt, undo_opt;
static int undo_moves, undo_cpu_moves;
static int undo_captures, undo_cpu_captures;
static int undo_extra, move_cool, elapsed_frames;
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

static int side_sum_board(int *b, int player)
{
    int i, s;
    s = 0;
    if (player == 0) {
        for (i = 0; i < 6; i++) s += b[i];
    } else {
        for (i = 7; i < 13; i++) s += b[i];
    }
    return s;
}

static int total_board(int *b)
{
    int i, s;
    s = 0;
    for (i = 0; i < 14; i++) s += b[i];
    return s;
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11600 + seeds_opt * 10 + diff_opt;
    level_no = diff_opt;
    skill_mode = seeds_opt;
    lives = pits[6];
    player_x = cursor_pit;
    player_y = cur_player;
    deaths = errors_no;
    hits_no = captures_no;
    shots_no = moves_no;
    bullet_no = cpu_moves;
    time_left = elapsed_frames / 30;
    timer_no = time_left;
    target_x = pits[13];
    target_y = side_sum_board(pits, 1);
    exit_x = pits[6];
    exit_y = side_sum_board(pits, 0);
    enemy_no = cpu_captures;
    guard_no = extra_no;
    quota_no = total_seeds;
    treasure_left = total_board(pits);
    treasure_got = kills_no;
    exit_open = (game_state == 4);
    cell_x = cursor_pit;
    cell_y = last_pit;
    phase_no = last_extra;
    facing_no = undo_opt;
    dist_no = last_capture;
    holes_no = spawn_no;
    speed_no = diff_opt;
    lamp_left = undo_ok;
    max_errors = errors_no;
    treasure_x[0] = pits[6];
    treasure_y[0] = pits[13];
    treasure_state[0] = 1;
    guard_x[0] = side_sum_board(pits, 0);
    guard_y[0] = side_sum_board(pits, 1);
    guard_x[1] = animating;
    guard_state[0] = 1;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void recompute_score(void)
{
    score = (unsigned int)(pits[6] * 10
                           + captures_no * 5);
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

static const char *diff_name(void)
{
    if (diff_opt == 0) return "FACIL";
    if (diff_opt == 2) return "DIFICIL";
    return "NORMAL";
}

static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = pits[6] * 131 + pits[13] * 17 + moves_no;
    kb = errors_no * 1000 + msg_id * 10
         + elapsed_frames / 30 + cpu_moves * 100
         + cursor_pit;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "VOCE ", pits[6]);
    pair(buf, " CPU ", pits[13]);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, diff_name());
    pair(buf, " M", moves_no);
    pair(buf, " T", elapsed_frames / 30);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, "M SEMEIA A COVA",
                         C_TXT);
    lines_valid = 1;
}

/* uma cova/armazem: moldura, numero e
 * sementes em pontinhos (incremental) */
static void draw_pit_box(int x, int y, int w, int h,
                         int n, unsigned char seed_c,
                         unsigned char border_c)
{
    char buf[8];
    int i, cols, rows, shown;
#ifdef SG6
    /* SG6: a cor e por celula de 2x3
     * elementos, entao a cova vai na cor do
     * lado e numero/barra em amarelo */
    box_log(x, y, w, h, border_c);
    box_log(x + 1, y + 1, w - 2, h - 2, seed_c);
    buf[0] = 0;
    pair(buf, "", n);
    rect_el((x >> 1) + 1, (y >> 2) + 1, 4, 3, 4);
    mini_text((x >> 1) + (n < 10 ? 2 : 1),
              (y >> 2) + 1, buf, COL_PIT);
    shown = n;
    if (shown > (w >> 1) - 2) shown = (w >> 1) - 2;
    rect_el((x >> 1) + 1,
            (y >> 2) + (h >> 2) - 3,
            (w >> 1) - 2, 2, 4);
    if (shown > 0)
        rect_el((x >> 1) + 1,
                (y >> 2) + (h >> 2) - 2,
                shown, 1, COL_PIT);
    if (n > (w >> 1) - 2)
        rect_el((x >> 1) + 1,
                (y >> 2) + (h >> 2) - 3,
                shown, 1, COL_PIT);
    return;
#endif
    box_log(x, y, w, h, border_c);
    box_log(x + 1, y + 1, w - 2, h - 2, COL_PIT);
    buf[0] = 0;
    pair(buf, "", n);
    small_text(x + (n < 10 ? 5 : 3), y + 3, buf,
               seed_c);
    cols = 3;
    if (w < 13) cols = 2;
    rows = (h - 12) / 5;
    if (rows < 0) rows = 0;
    shown = n;
    if (shown > cols * rows) shown = cols * rows;
    for (i = 0; i < shown; i++)
        box_log(x + 2 + (i % cols) * 4,
                y + 10 + (i / cols) * 5, 3, 3,
                seed_c);
}

static int pit_x(int pos)
{
    if (pos == 13) return 2;
    if (pos == 6) return 114;
    if (pos < 6) return 17 + pos * 15;
    return 17 + (12 - pos) * 15;
}

static void draw_pit(int pos)
{
    int x, y, w, h;
    unsigned char seed_c, border_c;
    x = pit_x(pos);
    if (pos == 6 || pos == 13) {
        w = 12; y = 53; h = 63;
    } else if (pos < 6) {
        w = 13; y = 88; h = 28;
    } else {
        w = 13; y = 53; h = 28;
    }
    if (pos < 7) seed_c = COL_SEED_P;
    else seed_c = COL_SEED_C;
    border_c = COL_BOARD;
    if (game_state == 2 && pos == cursor_pit)
        border_c = COL_CURSOR;
    box_log(x - 1, y - 1, w + 2, h + 2, COL_BG);
    draw_pit_box(x, y, w, h, pits[pos], seed_c,
                 border_c);
}

static void draw_cursor(void)
{
    int cx;
    box_log(14, 123, 100, 9, COL_BG);
    cx = pit_x(cursor_pit) + 6;
    box_log(cx - 4, 124, 8, 3, COL_CURSOR);
    box_log(cx - 1, 127, 2, 4, COL_CURSOR);
}

static void draw_board_full(void)
{
    int i;
    clear_screen();
    lines_valid = 0;
    box_log(0, 42, 128, 96, COL_BOARD);
    box_log(2, 44, 124, 92, COL_BG);
#ifndef SG6
    small_text(56, 45, "CPU", C_ACC);
    small_text(52, 117, "VOCE", C_TXT);
#endif
    for (i = 0; i < 14; i++)
        draw_pit(i);
    draw_cursor();
    panel_line(10, control_joystick_mode
               ? "FOGO/Q DESFAZ"
               : "O/P E 1-6 COVA", C_TXT);
    draw_hud();
    sync_score();
}

/* tabuleiro decorativo do titulo/fim */
static void draw_board_deco(void)
{
    int i, x;
    box_log(0, 34, 128, 46, COL_BOARD);
    box_log(2, 36, 124, 42, COL_BG);
    draw_pit_box(2, 40, 12, 36, pits[13],
                 COL_SEED_C, COL_BOARD);
    draw_pit_box(114, 40, 12, 36, pits[6],
                 COL_SEED_P, COL_BOARD);
    for (i = 0; i < 6; i++) {
        x = 17 + i * 15;
        draw_pit_box(x, 40, 13, 16, pits[12 - i],
                     COL_SEED_C, COL_BOARD);
        draw_pit_box(x, 60, 13, 16, pits[i],
                     COL_SEED_P, COL_BOARD);
    }
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "SEMEIE/CAPTURE"
    };
    clear_screen();
    panel_line(0, "MANCALA", C_ACC);
    panel_line(1, "KALAH", C_TXT);
    draw_board_deco();
    panel_lines(ls, 2, 6);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A SEMENTES ", 3 + seeds_opt);
    draw_line_cached(0, 9, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    scat(buf, "Z NIVEL ");
    scat(buf, diff_name());
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 DESFAZER ");
    scat(buf, undo_opt ? "SIM" : "NAO");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[9] = {
        "SEMEIE UMA COVA",
        "SUA UMA A UMA",
        "ULTIMA SEMENTE",
        "NO ARMAZEM:",
        "JOGA DE NOVO",
        "COVA SUA VAZIA",
        "CAPTURA OPOSTA",
        "U DESFAZ",
        "R REINICIA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 9, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_win(void)
{
    char buf[36];
    clear_screen();
    draw_board_deco();
    if (winner_no == 0)
        panel_line(0, "VOCE VENCEU!", C_ACC);
    else if (winner_no == 1)
        panel_line(0, "CPU VENCEU", C_ACC);
    else
        panel_line(0, "EMPATE!", C_ACC);
    buf[0] = 0;
    pair(buf, "VOCE ", pits[6]);
    pair(buf, " CPU ", pits[13]);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " R", (int)hi_score);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MOV ", moves_no);
    pair(buf, " CAP", captures_no);
    pair(buf, " T", elapsed_frames / 30);
    panel_line(9, buf, C_ACC);
    panel_line(10, "M NOVO JOGO", C_TXT);
}

static void wait_ticks(int n)
{
    unsigned int t;
    t = ticks + (unsigned int)n;
    while ((int)(ticks - t) < 0)
        ;
}

/* semeia no tabuleiro b (sem desenhar);
 * devolve 1 se joga de novo */
static int sim_sow(int *b, int player, int pit,
                   int *cap_out)
{
    int seeds, pos, store, opp;
    *cap_out = 0;
    store = player ? 13 : 6;
    seeds = b[pit];
    b[pit] = 0;
    pos = pit;
    while (seeds > 0) {
        pos++;
        if (pos > 13) pos = 0;
        if (player == 0 && pos == 13) continue;
        if (player == 1 && pos == 6) continue;
        b[pos]++;
        seeds--;
    }
    if (pos == store)
        return 1;
    if (player == 0 && pos < 6 && b[pos] == 1) {
        opp = 12 - pos;
        if (b[opp] > 0) {
            *cap_out = b[opp] + 1;
            b[store] += *cap_out;
            b[pos] = 0;
            b[opp] = 0;
        }
    }
    if (player == 1 && pos > 6 && pos < 13
        && b[pos] == 1) {
        opp = 12 - pos;
        if (b[opp] > 0) {
            *cap_out = b[opp] + 1;
            b[store] += *cap_out;
            b[pos] = 0;
            b[opp] = 0;
        }
    }
    return 0;
}

static int board_ended(int *b)
{
    if (side_sum_board(b, 0) == 0) return 1;
    if (side_sum_board(b, 1) == 0) return 1;
    return 0;
}

static void sweep_board(int *b)
{
    int i;
    for (i = 0; i < 6; i++) {
        b[6] += b[i];
        b[i] = 0;
    }
    for (i = 7; i < 13; i++) {
        b[13] += b[i];
        b[i] = 0;
    }
}

/* avaliacao do ponto de vista da CPU */
static int eval_cpu(int *b)
{
    int tmp[14];
    int i;
    for (i = 0; i < 14; i++) tmp[i] = b[i];
    if (board_ended(tmp)) {
        sweep_board(tmp);
        return (tmp[13] - tmp[6]) * 20;
    }
    return (b[13] - b[6]) * 12
        + (side_sum_board(b, 1)
           - side_sum_board(b, 0)) * 2;
}

static int choose_cpu_pit(void)
{
    int pit, best_pit, best_val, first;
    int b[14], b2[14];
    int i, cap, cap2, extra, val, reply, gain;
    best_pit = 7;
    best_val = 0;
    first = 1;
    for (pit = 7; pit < 13; pit++) {
        if (pits[pit] == 0) continue;
        for (i = 0; i < 14; i++) b[i] = pits[i];
        extra = sim_sow(b, 1, pit, &cap);
        val = eval_cpu(b) + cap * 3;
        if (extra) val += 8;
        if (diff_opt == 2 && !extra
            && !board_ended(b)) {
            /* desconta a melhor resposta sua */
            reply = 0;
            for (i = 0; i < 6; i++) {
                if (b[i] == 0) continue;
                {
                    int j;
                    for (j = 0; j < 14; j++)
                        b2[j] = b[j];
                }
                sim_sow(b2, 0, i, &cap2);
                gain = eval_cpu(b) - eval_cpu(b2)
                       + cap2 * 3;
                if (gain > reply) reply = gain;
            }
            val -= reply;
        }
        if (first) {
            first = 0;
            best_val = val;
            best_pit = pit;
        } else if (diff_opt == 0) {
            if (val < best_val) {
                best_val = val;
                best_pit = pit;
            }
        } else {
            if (val > best_val) {
                best_val = val;
                best_pit = pit;
            }
        }
    }
    return best_pit;
}

/* semeia desenhando cova a cova */
static int sow_draw(int player, int pit)
{
    int seeds, pos, store, opp, cap;
    store = player ? 13 : 6;
    last_pit = pit;
    last_capture = 0;
    seeds = pits[pit];
    pits[pit] = 0;
    draw_pit(pit);
    sfx_ok();
    wait_ticks(14);
    pos = pit;
    while (seeds > 0) {
        pos++;
        if (pos > 13) pos = 0;
        if (player == 0 && pos == 13) continue;
        if (player == 1 && pos == 6) continue;
        pits[pos]++;
        seeds--;
        draw_pit(pos);
        sfx_ok();
        wait_ticks(14);
    }
    last_extra = 0;
    if (pos == store) {
        last_extra = 1;
        return 1;
    }
    cap = 0;
    opp = 12 - pos;
    if (player == 0 && pos < 6 && pits[pos] == 1
        && pits[opp] > 0)
        cap = pits[opp] + 1;
    if (player == 1 && pos > 6 && pos < 13
        && pits[pos] == 1 && pits[opp] > 0)
        cap = pits[opp] + 1;
    if (cap > 0) {
        pits[store] += cap;
        pits[pos] = 0;
        pits[opp] = 0;
        last_capture = cap;
        if (player == 0) captures_no++;
        else cpu_captures++;
        draw_pit(pos);
        draw_pit(opp);
        draw_pit(store);
        sfx_flag();
        wait_ticks(30);
    }
    return 0;
}

static void finish_game(void)
{
    sweep_board(pits);
    if (pits[6] > pits[13]) winner_no = 0;
    else if (pits[13] > pits[6]) winner_no = 1;
    else winner_no = 2;
    recompute_score();
    if (winner_no == 0) {
        score += 100;
        kills_no++;
    } else if (winner_no == 2) {
        score += 50;
    }
    if (score > hi_score)
        hi_score = score;
    end_reason = 1;
    game_state = 4;
    animating = 0;
    cur_player = 0;
    sfx_fanfare();
    draw_win();
    sync_score();
}

static void snapshot_undo(void)
{
    int i;
    for (i = 0; i < 14; i++)
        undo_pits[i] = pits[i];
    undo_moves = moves_no;
    undo_cpu_moves = cpu_moves;
    undo_captures = captures_no;
    undo_cpu_captures = cpu_captures;
    undo_extra = extra_no;
    undo_ok = undo_opt;
}

static void human_move(void)
{
    int extra, cpu_pit, player_cap;
    if (pits[cursor_pit] == 0) {
        errors_no++;
        sfx_bad();
        set_msg("COVA VAZIA!");
        lines_valid = 0;
        draw_hud();
        sync_score();
        return;
    }
    snapshot_undo();
    animating = 1;
    cur_player = 0;
    extra = sow_draw(0, cursor_pit);
    player_cap = last_capture;
    moves_no++;
    if (extra) extra_no++;
    recompute_score();
    if (board_ended(pits)) {
        finish_game();
        return;
    }
    if (extra) {
        animating = 0;
        set_msg("JOGUE DE NOVO!");
        lines_valid = 0;
        draw_hud();
        sync_score();
        return;
    }
    /* vez da CPU, com vez extra dela */
    cur_player = 1;
    set_msg("CPU SEMEIA");
    lines_valid = 0;
    draw_hud();
    for (;;) {
        cpu_pit = choose_cpu_pit();
        extra = sow_draw(1, cpu_pit);
        cpu_moves++;
        if (board_ended(pits)) {
            finish_game();
            return;
        }
        if (!extra) break;
        set_msg("CPU DE NOVO");
        lines_valid = 0;
        draw_hud();
    }
    cur_player = 0;
    animating = 0;
    if (last_capture > 0 && last_pit > 6)
        set_msg("CPU CAPTURA!");
    else if (player_cap > 0)
        set_msg("CAPTURA!");
    else
        set_msg("");
    recompute_score();
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void undo_move(void)
{
    int i;
    if (!undo_opt) {
        set_msg("DESFAZER OFF");
        lines_valid = 0;
        draw_hud();
        return;
    }
    if (!undo_ok) {
        sfx_bad();
        set_msg("NADA A DESFAZER");
        lines_valid = 0;
        draw_hud();
        return;
    }
    for (i = 0; i < 14; i++)
        pits[i] = undo_pits[i];
    moves_no = undo_moves;
    cpu_moves = undo_cpu_moves;
    captures_no = undo_captures;
    cpu_captures = undo_cpu_captures;
    extra_no = undo_extra;
    undo_ok = 0;
    cur_player = 0;
    animating = 0;
    recompute_score();
    sfx_ok();
    set_msg("DESFEITO");
    draw_board_full();
    sync_score();
}

static void setup_board(void)
{
    int i, n;
    n = 3 + seeds_opt;
    for (i = 0; i < 14; i++)
        pits[i] = 0;
    for (i = 0; i < 6; i++) {
        pits[i] = n;
        pits[7 + i] = n;
    }
    total_seeds = n * 12;
    cursor_pit = 0;
    cur_player = 0;
    moves_no = 0;
    cpu_moves = 0;
    captures_no = 0;
    cpu_captures = 0;
    extra_no = 0;
    errors_no = 0;
    elapsed_frames = 0;
    last_pit = -1;
    last_capture = 0;
    last_extra = 0;
    animating = 0;
    winner_no = -1;
    undo_ok = 0;
    move_cool = 0;
    spawn_no++;
    recompute_score();
    set_msg("");
    game_state = 2;
    draw_board_full();
}

static void setup_game(void)
{
    games++;
    kills_no = 0;
    deaths = 0;
    end_reason = 0;
    setup_board();
}

static void move_cursor_to(int p)
{
    int old;
    if (p < 0) p = 0;
    if (p > 5) p = 5;
    if (p == cursor_pit)
        return;
    old = cursor_pit;
    cursor_pit = p;
    draw_pit(old);
    draw_pit(cursor_pit);
    draw_cursor();
    sfx_ok();
    sync_score();
}

static void play_frame(int input)
{
    if (move_cool > 0)
        move_cool--;
    if (move_cool == 0) {
        if (input & MOVE_LEFT) {
            move_cursor_to(cursor_pit - 1);
            move_cool = 12;
        } else if (input & MOVE_RIGHT) {
            move_cursor_to(cursor_pit + 1);
            move_cool = 12;
        }
    }
    elapsed_frames++;
    if (elapsed_frames % 30 == 0) {
        lines_valid = 0;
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
    int i;
    round_no = 11601;
    games = 0;
    hi_score = 0;
    score = 0;
    frame_no = 0;
    seeds_opt = 1;          /* 4 sementes */
    diff_opt = 1;           /* normal */
    undo_opt = 1;
    players_mode = 1;
    cur_player = 0;
    cursor_pit = 0;
    moves_no = 0;
    cpu_moves = 0;
    captures_no = 0;
    cpu_captures = 0;
    extra_no = 0;
    errors_no = 0;
    elapsed_frames = 0;
    kills_no = 0;
    spawn_no = 0;
    undo_ok = 0;
    animating = 0;
    winner_no = -1;
    total_seeds = 48;
    last_pit = -1;
    for (i = 0; i < 14; i++)
        pits[i] = 0;
    for (i = 0; i < 6; i++) {
        pits[i] = 4;
        pits[7 + i] = 4;
    }
    scopy(cur_word, "MANCALA");
    word_len = 7;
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
                seeds_opt++;
                if (seeds_opt > 3) seeds_opt = 0;
                skill_mode = seeds_opt;
                /* deco acompanha a opcao */
                for (i = 0; i < 6; i++) {
                    pits[i] = 3 + seeds_opt;
                    pits[7 + i] = 3 + seeds_opt;
                }
                pits[6] = 0;
                pits[13] = 0;
                total_seeds = (3 + seeds_opt) * 12;
                draw_board_deco();
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                level_no = diff_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                undo_opt = undo_opt ? 0 : 1;
                players_mode = undo_opt;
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
                    lines_valid = 0;
                    draw_title();
                    game_state = 0;
                }
            } else if (ev_char == 'M'
                       || ev_char == '[') {
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_board_full();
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
                panel_line(6, "ENTER VOLTA", C_TXT);
            } else if (control_joystick_mode
                       && ev_char == '9') {
                human_move();
            } else if (control_joystick_mode
                       && ev_char == 'Q') {
                undo_move();
            } else if (!control_joystick_mode
                       && (ev_char == 'M'
                           || ev_char == '\\')) {
                human_move();
            } else if (!control_joystick_mode
                       && ev_char >= '1'
                       && ev_char <= '6') {
                move_cursor_to(ev_char - '1');
            } else if (!control_joystick_mode
                       && ev_char == 'U') {
                undo_move();
            } else if (!control_joystick_mode
                       && ev_char == 'R') {
                setup_board();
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
