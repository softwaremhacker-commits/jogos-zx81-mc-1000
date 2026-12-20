/*
 * THE PUZZLER ZX81/TS1000 -> MC-1000.
 * Troca declarada: o cogitado Freeze Tag
 * nao tem edicao ZX81/TS1000 confirmada
 * (buscas NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers e zx81stuff
 * so mostram a brincadeira de pega-pega
 * e jogos modernos; nada de ZX81 nem de
 * ZX Spectrum classico com esse nome).
 * Substituto: "The Puzzler", da Timex
 * Computer Corporation, para TS1000
 * (1982; lista de jogos ZX81 e catalogo
 * Timex/Sinclair Computers): duas
 * variantes de quebra-cabeca de pecas
 * deslizantes de larguras variadas, para
 * rearranjar ate casar com a solucao,
 * com senha para proteger o progresso.
 * Mecanica recriada dessa descricao
 * publica; codigo e arte proprios, sem
 * ROM, listagem ou arte copiados.
 * Adaptacoes: pecas numeradas em grade
 * 3x3, 4x4 ou 5x3 (larguras variadas),
 * embaralhamento por movimentos validos
 * (sempre soluvel), guia de pecas certas,
 * contagem de movimentos/tempo e senha
 * de 4 digitos que recria o mesmo
 * embaralhamento. pt-BR sem acentos.
 * Teclado O/P/A/Z desliza o vazio,
 * M embaralha, T pausa; joystick
 * Y/1/I/Q desliza (Q=baixo so no
 * joystick), fogo embaralha. Nao misture
 * teclado e joystick.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 132, conjunto ZX 81.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em blocos, EMU1000 nao renderiza
 * SG6). BSS<$4000. Sem soma de booleanos.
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
#define C_SUIT    1
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: fundo azul, texto amarelo,
 * bolinha/casa vermelha, calha verde */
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
#define C_BORDER  2
#define C_WALL    0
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
    ld      (hl), 0xAA  /* azul noite CG6 */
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
static unsigned long ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[24] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD, 0xFB,
         0xF7, 0xFE, 0xF7, 0xEF, 0xDF, 0xBF, 0x7F, 0xFE};
    static const unsigned char mask[24] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04, 0x04,
         0x04, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x20};
    static const char chars[24] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q', 'R',
         'S', '0', '3', '4', '5', '6', '7', '8'};
    unsigned long cur = 0;
    int i;
    for (i = 0; i < 24; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned long)1 << i;
    ev_char = 0;
    for (i = 0; i < 24; i++)
        if ((cur & ((unsigned long)1 << i))
            && !(ev_prev & ((unsigned long)1 << i))) {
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

/* ---- o jogo: the puzzler (pecas deslizantes) ---- */
int game_state;
unsigned int score, hi_score;
int games, frame_no;
int diff_opt, mode_opt, first_opt;
int px_no, py_no, mx_no, my_no;
int moves_no, illegal_no, wins_no, correct_no;
int seed_no, senha_no, best_no, seconds_no;
int board_no[16];
static int hud_dirty, hud_cool;
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;
static unsigned int rng_state;
static int start_frame;
static int senha_digits, senha_value;

static const int var_w[3] = {3, 4, 5};
static const int var_h[3] = {3, 4, 3};
static const int shuf_tab[3] = {20, 60, 150};

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{
    scopy(msg_buf, s); hud_dirty = 1;
}
static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static void sync_score(void)
{
    score = (unsigned int)moves_no;
    hi_score = best_no > 0 ? (unsigned int)best_no : 0;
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
                same = 0; break;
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
static void frect(int x, int y, int w, int h,
                  unsigned char c)
{
#ifdef SG6
    int ew = w / 2, eh = h / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}
static void small_text(int x, int y, const char *s,
                       unsigned char c)
{
#ifdef SG6
    draw_text_xy(x / 2, y / 4, s, c, 1);
#else
    draw_text_xy(x, y, s, c, 1);
#endif
}
static int tile_w(void) { return mx_no == 5 ? 22 : mx_no == 4 ? 26 : 32; }
static int tile_h(void) { return my_no == 4 ? 28 : 34; }
static int board_x0(void)
{
    return (128 - mx_no * tile_w()) / 2;
}
static int board_y0(void) { return 36; }
static int count_correct(void)
{
    int i, n, total;
    n = 0; total = mx_no * my_no;
    for (i = 0; i < total - 1; i++)
        if (board_no[i] == i + 1) n++;
    return n;
}
static void draw_tile(int idx)
{
    int tx, ty, v, x, y, w, h;
    char buf[4];
    unsigned char fill, ink;
    tx = idx % mx_no; ty = idx / mx_no;
    w = tile_w(); h = tile_h();
    x = board_x0() + tx * w;
    y = board_y0() + ty * h;
    v = board_no[idx];
    if (v == 0) {
        frect(x, y, w - 2, h - 2, C_BG);
        frect(x, y, w - 2, 2, C_TXT);
        frect(x, y + h - 4, w - 2, 2, C_TXT);
        frect(x, y, 2, h - 2, C_TXT);
        frect(x + w - 4, y, 2, h - 2, C_TXT);
        return;
    }
    if (first_opt && v == idx + 1) {
#ifdef SG6
        fill = C_ACC; ink = C_TXT;
#elif defined(MONO)
        fill = C_TXT; ink = C_BG;
#else
        fill = C_SKIN; ink = C_TXT;
#endif
    } else {
#ifdef SG6
        fill = C_TXT; ink = C_BG;
#elif defined(MONO)
        fill = C_BG; ink = C_TXT;
#else
        fill = C_SUIT; ink = C_BG;
#endif
    }
    frect(x, y, w - 2, h - 2, fill);
    if (!first_opt || v != idx + 1) {
        /* moldura para a peca fora do lugar */
#ifdef MONO
        frect(x, y, w - 2, 2, C_TXT);
        frect(x, y + h - 4, w - 2, 2, C_TXT);
        frect(x, y, 2, h - 2, C_TXT);
        frect(x + w - 4, y, 2, h - 2, C_TXT);
#endif
    }
    num_to_str(buf, v);
#ifdef SG6
    draw_text_xy((x + w / 2) / 2 - slen(buf) * 2,
                 (y + h / 2) / 4 - 2, buf, ink, 1);
#else
    draw_text_xy(x + w / 2 - slen(buf) * 4,
                 y + h / 2 - 5, buf, ink, 2);
#endif
}
static void draw_board(void)
{
    int i, total;
    clear_screen();
    total = mx_no * my_no;
    for (i = 0; i < total; i++)
        draw_tile(i);
    lines_valid = 0;
    hud_dirty = 1; hud_cool = 0;
}
static void draw_hud(void)
{
    char buf[36];
    seconds_no = (frame_no - start_frame) / 30;
    if (seconds_no < 0) seconds_no = 0;
    if (!hud_dirty && lines_valid) {
        /* tempo muda 1x por segundo */
        static int last_sec;
        if (seconds_no == last_sec) return;
        last_sec = seconds_no;
    }
    if (hud_cool > 0) { hud_cool--; return; }
    hud_cool = 4;
    buf[0] = 0;
    pair(buf, "MOV ", moves_no);
    pair(buf, " T ", seconds_no);
    draw_line_cached(0, 0, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "CERTAS ", correct_no);
    pair(buf, "/", mx_no * my_no - 1);
    draw_line_cached(1, 1, buf, C_TXT);
    draw_line_cached(3, 11, msg_buf, C_TXT);
    lines_valid = 1;
    hud_dirty = 0;
}
static void setup_board(int seed)
{
    int i, total, steps, dir, nx, ny, prev_dir, tries;
    mx_no = var_w[mode_opt];
    my_no = var_h[mode_opt];
    total = mx_no * my_no;
    for (i = 0; i < 16; i++)
        board_no[i] = i < total - 1 ? i + 1 : 0;
    px_no = mx_no - 1; py_no = my_no - 1;
    seed_no = seed % 1000;
    if (seed_no < 0) seed_no = -seed_no;
    senha_no = (mode_opt + 1) * 1000 + seed_no;
    rng_state = (unsigned int)(seed_no * 37
                + mode_opt * 101 + diff_opt * 7 + 12345);
    steps = shuf_tab[diff_opt];
    prev_dir = -1;
    for (i = 0; i < steps; i++) {
        tries = 0;
        for (;;) {
            dir = rng_next(4);
            tries++;
            if (tries > 20) break;
            if (prev_dir == 0 && dir == 1) continue;
            if (prev_dir == 1 && dir == 0) continue;
            if (prev_dir == 2 && dir == 3) continue;
            if (prev_dir == 3 && dir == 2) continue;
            nx = px_no; ny = py_no;
            if (dir == 0) nx--;
            if (dir == 1) nx++;
            if (dir == 2) ny--;
            if (dir == 3) ny++;
            if (nx < 0 || ny < 0) continue;
            if (nx >= mx_no || ny >= my_no) continue;
            break;
        }
        nx = px_no; ny = py_no;
        if (dir == 0) nx--;
        if (dir == 1) nx++;
        if (dir == 2) ny--;
        if (dir == 3) ny++;
        if (nx < 0 || ny < 0 || nx >= mx_no
            || ny >= my_no)
            continue;
        board_no[py_no * mx_no + px_no] =
            board_no[ny * mx_no + nx];
        board_no[ny * mx_no + nx] = 0;
        px_no = nx; py_no = ny;
        prev_dir = dir;
    }
    if (count_correct() == total - 1) {
        /* nunca comeca resolvido */
        board_no[py_no * mx_no + px_no] =
            board_no[py_no * mx_no + px_no - 1];
        board_no[py_no * mx_no + px_no - 1] = 0;
        px_no--;
    }
    moves_no = 0; illegal_no = 0;
    correct_no = count_correct();
    start_frame = frame_no;
    seconds_no = 0;
    {
        char buf[20];
        buf[0] = 0;
        pair(buf, "SENHA ", senha_no);
        set_msg(buf);
    }
    sync_score();
}
static void setup_game_seed(int seed)
{
    games++;
    setup_board(seed);
    draw_board();
    game_state = 2;
}
static void setup_game(void)
{
    int seed;
    seed = (int)((frame_no * 13 + (int)ticks) % 1000);
    setup_game_seed(seed);
}
static void finish_game(void)
{
    char buf[36];
    wins_no++;
    if (best_no == 0 || moves_no < best_no)
        best_no = moves_no;
    buf[0] = 0;
    scat(buf, "RESOLVIDO EM ");
    pair(buf, "", moves_no);
    scat(buf, " MOV");
    clear_screen();
    panel_line(0, "THE PUZZLER", C_ACC);
    panel_line(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TEMPO ", seconds_no);
    scat(buf, " SEG");
    panel_line(3, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "SENHA ", senha_no);
    panel_line(4, buf, C_TXT);
    panel_line(5, "GUARDE A SENHA", C_ACC);
    panel_line(7, "M JOGA DE NOVO", C_TXT);
    panel_line(8, "T TITULO", C_ACC);
    panel_line(10, "MARCELO C SILVA", C_TXT);
    lines_valid = 0;
    game_state = 5;
    sfx_fanfare();
    sync_score();
}
/* dir: 0 esq 1 dir 2 sobe 3 desce (o vazio) */
static void slide_blank(int dir)
{
    int nx, ny, old_idx, new_idx;
    nx = px_no; ny = py_no;
    if (dir == 0) nx--;
    if (dir == 1) nx++;
    if (dir == 2) ny--;
    if (dir == 3) ny++;
    if (nx < 0 || ny < 0 || nx >= mx_no
        || ny >= my_no) {
        illegal_no++;
        sfx_bad();
        set_msg("SEM PECA AI");
        return;
    }
    old_idx = py_no * mx_no + px_no;
    new_idx = ny * mx_no + nx;
    board_no[old_idx] = board_no[new_idx];
    board_no[new_idx] = 0;
    px_no = nx; py_no = ny;
    moves_no++;
    correct_no = count_correct();
    draw_tile(old_idx);
    draw_tile(new_idx);
    set_msg("DESLIZE PECAS");
    sfx_ok();
    sync_score();
    if (correct_no == mx_no * my_no - 1
        && px_no == mx_no - 1
        && py_no == my_no - 1)
        finish_game();
}
static void draw_title_status(void);
static void draw_title(void)
{
    int i, x, y;
    char buf[4];
    clear_screen();
    panel_line(0, "THE PUZZLER", C_ACC);
    panel_line(1, "QUEBRA CABECA", C_TXT);
    /* grade 3x3 de exemplo */
    for (i = 0; i < 9; i++) {
        x = 34 + (i % 3) * 20;
#ifdef SG6
        y = 34 + (i / 3) * 20;
#else
        y = 36 + (i / 3) * 14;
#endif
        if (i < 8) {
            frect(x, y, 18,
#ifdef SG6
                  16,
#else
                  12,
#endif
                  (i & 1) ? C_ACC : C_SUIT);
            num_to_str(buf, i + 1);
#ifdef SG6
            mini_text((x + 7) / 2, (y + 4) / 4, buf,
                      C_BG);
#else
            small_text(x + 7, y + 3, buf,
#ifdef MONO
                       (i & 1) ? C_BG : C_TXT);
#else
                       C_BG);
#endif
#endif
        } else {
            frect(x, y, 18, 2, C_TXT);
            frect(x, y + 10, 18, 2, C_TXT);
        }
    }
    lines_valid = 0;
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A GRADE ");
    pair(buf, "", var_w[mode_opt]);
    scat(buf, "X");
    pair(buf, "", var_h[mode_opt]);
    draw_line_cached(4, 6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "Z EMBARALHA ", shuf_tab[diff_opt]);
    draw_line_cached(5, 7, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 GUIA ");
    scat(buf, first_opt ? "SIM" : "NAO");
    draw_line_cached(6, 8, buf, C_ACC);
    draw_line_cached(7, 9, "M JOGA H AJUDA", C_TXT);
    draw_line_cached(3, 10, "S SENHA", C_ACC);
    draw_line_cached(2, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "PONHA EM ORDEM",
        "1 2 3 E ASSIM",
        "O VAZIO ANDA",
        "A PECA DESLIZA",
        "GUIA MARCA CERTA",
        "O P A Z M T",
        "SENHA RECRIA",
        "JOY Y 1 I Q FOGO"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(11, "M TITULO", C_TXT);
}
static void draw_senha(void)
{
    char buf[36];
    int i;
    clear_screen();
    panel_line(0, "SENHA", C_ACC);
    panel_line(2, "DIGITE 4 NUM", C_TXT);
    buf[0] = 0;
    for (i = 0; i < senha_digits; i++)
        scat(buf, "*");
    if (senha_digits == 0) scat(buf, "-");
    panel_line(4, buf, C_ACC);
    panel_line(6, "T CANCELA", C_TXT);
    lines_valid = 0;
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
    games = 0; hi_score = 0; frame_no = 0;
    diff_opt = 0; mode_opt = 0; first_opt = 1;
    moves_no = 0; illegal_no = 0; wins_no = 0;
    correct_no = 0; seed_no = 0; senha_no = 0;
    best_no = 0; seconds_no = 0;
    mx_no = 3; my_no = 3; px_no = 2; py_no = 2;
    for (i = 0; i < 16; i++) board_no[i] = 0;
    start_frame = 0;
    senha_digits = 0; senha_value = 0;
    hud_dirty = 1; hud_cool = 0;
    rng_state = 13579;
    scopy(msg_buf, "THE PUZZLER");
    game_state = 0;
    control_joystick_mode = 0;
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
    ticks = 0; next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    sync_score();
    lines_valid = 0;
    draw_title();
    for (;;) {
        poll_input();
        (void)read_input();
        frame_no++;
        rng_state += 7;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                mode_opt++;
                if (mode_opt > 2) mode_opt = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                first_opt = first_opt ^ 1;
                draw_title_status();
            } else if (ev_char == 'S') {
                senha_digits = 0; senha_value = 0;
                draw_senha(); game_state = 6;
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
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
        } else if (game_state == 6) {
            if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            } else if (ev_char >= '0'
                       && ev_char <= '9') {
                senha_value = senha_value * 10
                    + (ev_char - '0');
                senha_digits++;
                if (senha_digits >= 4) {
                    int v, sd;
                    v = senha_value / 1000;
                    sd = senha_value % 1000;
                    if (v >= 1 && v <= 3) {
                        mode_opt = v - 1;
                        control_joystick_mode = 0;
                        setup_game_seed(sd);
                    } else {
                        senha_digits = 0;
                        senha_value = 0;
                        draw_senha();
                        panel_line(8, "SENHA RUIM",
                                   C_ACC);
                    }
                } else {
                    draw_senha();
                }
            }
        } else if (game_state == 5) {
            if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\'
                       || ev_char == '[') {
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_board();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (!control_joystick_mode) {
                if (ev_char == 'T') {
                    game_state = 3;
                    panel_line(5, "PAUSA", C_ACC);
                    panel_line(6, "ENTER VOLTA",
                               C_TXT);
                    panel_line(7, "T TITULO", C_ACC);
                } else if (ev_char == 'O')
                    slide_blank(0);
                else if (ev_char == 'P')
                    slide_blank(1);
                else if (ev_char == 'A')
                    slide_blank(2);
                else if (ev_char == 'Z')
                    slide_blank(3);
                else if (ev_char == 'M'
                         || ev_char == '['
                         || ev_char == '\\')
                    setup_game();
            } else {
                if (ev_char == 'Y')
                    slide_blank(0);
                else if (ev_char == '1')
                    slide_blank(1);
                else if (ev_char == 'I')
                    slide_blank(2);
                else if (ev_char == 'Q')
                    slide_blank(3);
                else if (ev_char == '9')
                    setup_game();
            }
            if (game_state == 2)
                draw_hud();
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
