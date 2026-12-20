/*
 * TOWER OF HANOI ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricao
 * publica: a Sinclair Library registra
 * "Tower of Hanoi 1983, ZX81 16K" (editora
 * nao registrada) e "Towers of Hanoi,
 * Logical Computers, ZX81 16K", alem de
 * uma edicao ZX81 1K sem editora; a ZX
 * Computing de out/nov 1983 traz "Towers
 * Of Hanoi", de G Jackson, para o ZX81.
 * Titulo e slug tower-of-hanoi conferidos
 * com grep -i hanoi contra o
 * CATALOGO-ZX81.md e o repo/: ausentes.
 * Recriacao original das regras classicas
 * a partir de descricoes publicas, sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: cursor de pino,
 * disco levantado seguindo o cursor,
 * opcoes de discos/meta/desfazer, desfazer
 * o ultimo movimento, contadores e pontos
 * sao desta conversao. Textos em pt-BR.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 115, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick (Q=baixo so no
 * joystick 1), desenho incremental.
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
static unsigned long ev_prev; /* 18 teclas: nao cabe em 16 bits */
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[18] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD, 0xF7,
         0xDF, 0xFB};
    static const unsigned char mask[18] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04, 0x10,
         0x04, 0x04};
    static const char chars[18] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q', '3',
         'U', 'R'};
    unsigned long cur = 0;
    int i;
    for (i = 0; i < 18; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (1UL << i);
    ev_char = 0;
    for (i = 0; i < 18; i++)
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


/* ---------------- o jogo: TOWER OF HANOI ----------------
 * Regras classicas recriadas: tres pinos,
 * discos de tamanhos distintos empilhados
 * no pino 1; mover um disco por vez, so o
 * do topo, nunca um maior sobre um menor;
 * remontar a torre inteira no pino meta
 * (3, ou 2 pela opcao Z). Minimo de
 * movimentos 2^n-1. Opcoes no titulo: A
 * discos 3 a 7, Z pino meta 3/2, 2 desfazer
 * sim/nao. Adaptacoes declaradas: cursor
 * de pino, disco levantado seguindo o
 * cursor, desfazer o ultimo movimento,
 * contadores de movimentos/erros/tempo e
 * pontos por torre fechada sao desta
 * conversao. */
#if defined(SG6)
#define COL_BG     4
#define COL_PEG    1
#define COL_BASE   2
#define COL_CURSOR 3
#elif defined(MONO)
#define COL_BG     1
#define COL_PEG    0
#define COL_BASE   0
#define COL_CURSOR 0
#else
#define COL_BG     2
#define COL_PEG    1
#define COL_BASE   0
#define COL_CURSOR 0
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
/* estado proprio da torre */
int ndisks, moves_no, min_moves, held_disk;
int held_from, cursor_peg, target_peg;
int peg_h[3];
int peg_disk[21];          /* peg_disk[pino*7+nivel] */
int undo_from, undo_to, undo_disk, undo_ok;

static int disks_opt, meta_opt, undo_opt;
static int move_cool, elapsed_frames;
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

static int peg_cx(int p)
{
    return 21 + p * 43;
}

static unsigned char disk_color(int size)
{
#if defined(SG6)
    static const unsigned char tab[4] = {0, 1, 3, 2};
    return tab[size & 3];
#elif defined(MONO)
    (void)size;
    return 0;               /* preto sobre branco */
#else
    static const unsigned char tab[8] =
        {0, 0, 3, 1, 0, 3, 1, 0};
    return tab[size & 7];
#endif
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11500 + ndisks;
    level_no = ndisks;
    skill_mode = disks_opt;
    lives = ndisks;
    player_x = cursor_peg;
    player_y = held_disk;
    deaths = errors_no;
    hits_no = moves_no;
    shots_no = moves_no + errors_no;
    bullet_no = moves_no;
    time_left = elapsed_frames / 30;
    timer_no = time_left;
    target_x = target_peg;
    target_y = peg_h[target_peg];
    exit_x = peg_h[2];
    exit_y = peg_h[1];
    enemy_no = 3;
    guard_no = peg_h[0];
    quota_no = min_moves;
    treasure_left = ndisks - peg_h[target_peg];
    treasure_got = kills_no;
    exit_open = (peg_h[target_peg] == ndisks);
    cell_x = cursor_peg;
    cell_y = held_from;
    phase_no = held_disk;
    facing_no = undo_opt;
    dist_no = cursor_peg;
    holes_no = spawn_no;
    speed_no = disks_opt;
    lamp_left = undo_ok;
    max_errors = errors_no;
    treasure_x[0] = moves_no;
    treasure_y[0] = min_moves;
    treasure_state[0] = 1;
    guard_x[0] = peg_h[0];
    guard_y[0] = peg_h[1];
    guard_x[1] = peg_h[2];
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
    ka = (int)score * 131 + ndisks * 17 + moves_no;
    kb = errors_no * 1000 + msg_id * 10
         + elapsed_frames / 30 + held_disk * 100
         + cursor_peg;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "DISC", ndisks);
    pair(buf, " MOV", moves_no);
    pair(buf, "/", min_moves);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "META", target_peg + 1);
    pair(buf, " T", elapsed_frames / 30);
    pair(buf, " ERR", errors_no);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, "M LEVANTA/SOLTA",
                         C_TXT);
    lines_valid = 1;
}

/* um disco centrado em cx, topo em y */
static void draw_disk(int cx, int y, int size)
{
    int w;
    w = 10 + size * 4;      /* 14..38 */
    box_log(cx - w / 2, y, w, 10, disk_color(size));
#ifdef MONO
    /* friso branco para separar os discos
     * pretos empilhados */
    box_log(cx - w / 2 + 2, y + 2, w - 4, 2, 1);
#endif
}

/* redesenha so a faixa de um pino (incremental) */
static void draw_peg(int p)
{
    int cx, i, size;
    cx = peg_cx(p);
    box_log(cx - 20, 52, 40, 104, COL_BG);
    box_log(cx - 1, 56, 2, 96, COL_PEG);
    box_log(cx - 20, 152, 40, 4, COL_BASE);
    for (i = 0; i < peg_h[p]; i++) {
        size = peg_disk[p * 7 + i];
        draw_disk(cx, 142 - i * 12, size);
    }
    if (p == target_peg)
        box_log(cx - 6, 158, 12, 3, COL_CURSOR);
}

static void draw_cursor(void)
{
    int p, cx;
    for (p = 0; p < 3; p++) {
        cx = peg_cx(p);
        box_log(cx - 8, 44, 16, 6, COL_BG);
    }
    cx = peg_cx(cursor_peg);
    box_log(cx - 6, 44, 12, 3, COL_CURSOR);
    box_log(cx - 2, 47, 4, 3, COL_CURSOR);
    if (held_disk > 0)
        draw_disk(cx, 30, held_disk);
    else
        box_log(cx - 20, 28, 40, 12, COL_BG);
}

static void draw_field_full(void)
{
    int p;
    clear_screen();
    lines_valid = 0;
    for (p = 0; p < 3; p++)
        draw_peg(p);
    draw_cursor();
    panel_line(10, control_joystick_mode
               ? "FOGO LEV/SOLTA"
               : "O/P E 1/2/3 PINO", C_TXT);
    draw_hud();
    sync_score();
}

/* torre decorativa compacta do titulo/fim:
 * cabe entre o titulo e as linhas de texto */
static void draw_tower_deco(void)
{
    int p, i, cx, w;
    for (p = 0; p < 3; p++) {
        cx = peg_cx(p);
        box_log(cx - 1, 38, 2, 52, COL_PEG);
        box_log(cx - 20, 90, 40, 4, COL_BASE);
    }
    for (i = 0; i < 5; i++) {
        w = 8 + (5 - i) * 3;
        box_log(peg_cx(0) - w / 2, 84 - i * 7,
                w, 8, disk_color(5 - i));
    }
    for (i = 0; i < 3; i++) {
        w = 8 + (3 - i) * 3;
        box_log(peg_cx(2) - w / 2, 84 - i * 7,
                w, 8, disk_color(3 - i));
    }
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "MOVA A TORRE"
    };
    clear_screen();
    panel_line(0, "TORRE DE", C_ACC);
    panel_line(1, "HANOI", C_TXT);
    draw_tower_deco();
    panel_lines(ls, 2, 6);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A DISCOS ", 3 + disks_opt);
    draw_line_cached(0, 9, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    pair(buf, "Z META PINO ", meta_opt ? 2 : 3);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 DESFAZER ");
    scat(buf, undo_opt ? "SIM" : "NAO");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "MOVA A TORRE DO",
        "PINO 1 AO PINO",
        "META, UM DISCO",
        "POR VEZ, SEM POR",
        "MAIOR SOBRE MENOR",
        "MINIMO 2^N-1 MOV",
        "U DESFAZ O ULTIMO",
        "Z/Q CANCELA/DESFAZ"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_win(void)
{
    char buf[36];
    clear_screen();
    draw_tower_deco();
    panel_line(0, "TORRE PRONTA!", C_ACC);
    buf[0] = 0;
    pair(buf, "MOV ", moves_no);
    pair(buf, " MIN ", min_moves);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TEMPO ", elapsed_frames / 30);
    pair(buf, " ERR ", errors_no);
    panel_line(9, buf, C_ACC);
    panel_line(10, ndisks >= 7
               ? "M TITULO" : "M MAIS DISCOS",
               C_TXT);
}

static void setup_tower(void)
{
    int i, p;
    ndisks = 3 + disks_opt;
    target_peg = meta_opt ? 1 : 2;
    min_moves = (1 << ndisks) - 1;
    for (p = 0; p < 3; p++)
        peg_h[p] = 0;
    for (i = 0; i < 21; i++)
        peg_disk[i] = 0;
    for (i = 0; i < ndisks; i++)
        peg_disk[i] = ndisks - i;
    peg_h[0] = ndisks;
    held_disk = 0;
    held_from = -1;
    cursor_peg = 0;
    moves_no = 0;
    errors_no = 0;
    elapsed_frames = 0;
    undo_ok = 0;
    undo_disk = 0;
    move_cool = 0;
    spawn_no++;
    set_msg("");
    game_state = 2;
    draw_field_full();
}

static void setup_game(void)
{
    games++;
    score = 0;
    kills_no = 0;
    deaths = 0;
    end_reason = 0;
    setup_tower();
}

static void tower_won(void)
{
    int bonus;
    kills_no++;
    bonus = ndisks * 100;
    if (moves_no == min_moves)
        bonus += 500;
    else if (moves_no <= min_moves + ndisks)
        bonus += 200;
    else if (moves_no <= min_moves * 2)
        bonus += 50;
    score += (unsigned int)bonus;
    sfx_fanfare();
    end_reason = 1;
    game_state = 4;
    draw_win();
    sync_score();
}

static void pick_or_drop(void)
{
    int p, top;
    p = cursor_peg;
    if (held_disk == 0) {
        if (peg_h[p] == 0) {
            errors_no++;
            sfx_bad();
            set_msg("PINO VAZIO!");
        } else {
            peg_h[p]--;
            held_disk = peg_disk[p * 7 + peg_h[p]];
            peg_disk[p * 7 + peg_h[p]] = 0;
            held_from = p;
            sfx_ok();
            set_msg("SOLTE NO PINO");
            draw_peg(p);
            draw_cursor();
        }
    } else if (p == held_from) {
        /* devolve ao mesmo pino: cancela,
         * sem contar movimento */
        peg_disk[p * 7 + peg_h[p]] = held_disk;
        peg_h[p]++;
        held_disk = 0;
        held_from = -1;
        sfx_ok();
        set_msg("CANCELADO");
        draw_peg(p);
        draw_cursor();
    } else {
        top = 0;
        if (peg_h[p] > 0)
            top = peg_disk[p * 7 + peg_h[p] - 1];
        if (top != 0 && top < held_disk) {
            errors_no++;
            sfx_bad();
            set_msg("MAIOR SOBRE MENOR!");
        } else {
            undo_from = held_from;
            undo_to = p;
            undo_disk = held_disk;
            undo_ok = undo_opt;
            peg_disk[p * 7 + peg_h[p]] = held_disk;
            peg_h[p]++;
            held_disk = 0;
            held_from = -1;
            moves_no++;
            sfx_flag();
            set_msg("");
            draw_peg(p);
            draw_cursor();
            if (peg_h[target_peg] == ndisks) {
                draw_hud();
                tower_won();
                return;
            }
        }
    }
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void cancel_held(void)
{
    int p;
    if (held_disk == 0)
        return;
    p = held_from;
    peg_disk[p * 7 + peg_h[p]] = held_disk;
    peg_h[p]++;
    held_disk = 0;
    held_from = -1;
    sfx_ok();
    set_msg("CANCELADO");
    draw_peg(p);
    draw_cursor();
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void undo_move(void)
{
    if (!undo_opt) {
        set_msg("DESFAZER DESLIGADO");
        lines_valid = 0;
        draw_hud();
        return;
    }
    if (held_disk != 0 || !undo_ok
        || peg_h[undo_to] == 0
        || peg_disk[undo_to * 7 + peg_h[undo_to] - 1]
           != undo_disk) {
        sfx_bad();
        set_msg("NADA A DESFAZER");
        lines_valid = 0;
        draw_hud();
        return;
    }
    peg_h[undo_to]--;
    peg_disk[undo_to * 7 + peg_h[undo_to]] = 0;
    peg_disk[undo_from * 7 + peg_h[undo_from]]
        = undo_disk;
    peg_h[undo_from]++;
    if (moves_no > 0)
        moves_no--;
    undo_ok = 0;
    sfx_ok();
    set_msg("DESFEITO");
    draw_peg(undo_from);
    draw_peg(undo_to);
    draw_cursor();
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void move_cursor_to(int p)
{
    if (p < 0) p = 0;
    if (p > 2) p = 2;
    if (p == cursor_peg)
        return;
    cursor_peg = p;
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
            move_cursor_to(cursor_peg - 1);
            move_cool = 12;
        } else if (input & MOVE_RIGHT) {
            move_cursor_to(cursor_peg + 1);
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
    round_no = 11501;
    games = 0;
    hi_score = 0;
    score = 0;
    frame_no = 0;
    disks_opt = 2;          /* 5 discos */
    meta_opt = 0;           /* meta pino 3 */
    undo_opt = 1;
    players_mode = 1;
    cur_player = 0;
    ndisks = 5;
    target_peg = 2;
    min_moves = 31;
    cursor_peg = 0;
    held_disk = 0;
    held_from = -1;
    moves_no = 0;
    errors_no = 0;
    elapsed_frames = 0;
    kills_no = 0;
    spawn_no = 0;
    undo_ok = 0;
    for (i = 0; i < 3; i++)
        peg_h[i] = 0;
    for (i = 0; i < 21; i++)
        peg_disk[i] = 0;
    peg_h[0] = 5;
    for (i = 0; i < 5; i++)
        peg_disk[i] = 5 - i;
    scopy(cur_word, "HANOI");
    word_len = 5;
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
                disks_opt++;
                if (disks_opt > 4) disks_opt = 0;
                skill_mode = disks_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                meta_opt = meta_opt ? 0 : 1;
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
                    if (ndisks >= 7) {
                        lines_valid = 0;
                        draw_title();
                        game_state = 0;
                    } else {
                        disks_opt++;
                        setup_tower();
                    }
                }
            } else if (ev_char == 'M'
                       || ev_char == '[') {
                if (ndisks >= 7) {
                    lines_valid = 0;
                    draw_title();
                    game_state = 0;
                } else {
                    disks_opt++;
                    setup_tower();
                }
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
                panel_line(6, "ENTER VOLTA", C_TXT);
            } else if (control_joystick_mode
                       && ev_char == '9') {
                pick_or_drop();
            } else if (control_joystick_mode
                       && ev_char == 'Q') {
                if (held_disk != 0)
                    cancel_held();
                else
                    undo_move();
            } else if (!control_joystick_mode
                       && (ev_char == 'M'
                           || ev_char == '\\')) {
                pick_or_drop();
            } else if (!control_joystick_mode
                       && ev_char == '1') {
                move_cursor_to(0);
            } else if (!control_joystick_mode
                       && ev_char == '2') {
                move_cursor_to(1);
            } else if (!control_joystick_mode
                       && ev_char == '3') {
                move_cursor_to(2);
            } else if (!control_joystick_mode
                       && ev_char == 'U') {
                undo_move();
            } else if (!control_joystick_mode
                       && ev_char == 'Z') {
                if (held_disk != 0)
                    cancel_held();
                else
                    undo_move();
            } else if (!control_joystick_mode
                       && ev_char == 'R') {
                setup_tower();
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
