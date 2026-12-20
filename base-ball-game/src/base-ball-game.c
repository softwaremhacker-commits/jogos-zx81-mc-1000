/*
 * BASE BALL GAME ZX81 -> MC-1000.
 * Troca declarada: o cogitado
 * Kickball (jogo de rua) nao tem
 * edicao ZX81/TS1000 confirmada nas
 * buscas NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers e
 * zx81stuff; o Kickball conhecido e
 * do PC Engine (1990). Substituto
 * tematico (rebater e correr bases):
 * "Base Ball Game", de Hideyuki
 * Kimura, listagem ZX81 16K da
 * revista Micom BASIC, set/1982,
 * descrita publicamente no Gaming
 * Alexandria: voce contra o
 * computador em 5 entradas, tecla B
 * para rebater, resultado sorteado
 * pela tabela do original (simples
 * 1/6, dupla 1/10, tripla 1/15,
 * home run 1/15, foul 1/30,
 * strikeout 1/10, fly interno 1/6,
 * fly externo 1/10, grounder 1/5).
 * Adaptacoes declaradas: tempo da
 * rebatida importa (no ponto certo,
 * foul/strikeout viram simples;
 * cedo/tarde e foul; sem rebater e
 * strike cantado), 3 strikes e 3
 * outs por meia entrada, corredores
 * avancam o numero de bases da
 * rebatida, entradas 3/5/9 (5 e o
 * padrao do original), modo 2
 * jogadores, empate vai a entrada
 * extra. Codigo e arte proprios,
 * sem ROM, codigo ou arte copiados.
 * pt-BR sem acentos. B, M ou ENTER
 * arremessa/rebate; R recomeca,
 * T pausa; joystick fogo arremessa
 * e rebate (Q=baixo so no joystick,
 * sem uso aqui). Nao misture
 * teclado e joystick.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 135, conjunto ZX 81.
 * Modo de jogo, IRQ propria, matriz
 * AY reg7 reescrito, desenho
 * incremental. CG6 $98, RG6 -DMONO
 * $9E (preto sobre branco), SG6
 * -DSG6 $60 (A/S global, placar em
 * blocos, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos.
 */
#include <string.h>
#include <arch/z80.h>

#include <arch/z80.h>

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
/* CG6: campo verde, texto amarelo,
 * destaque vermelho */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     0
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  1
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
    ld      (hl), 0x00  /* campo verde CG6 */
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
         0xFB, 0xFE, 0xF7, 0xEF, 0xDF, 0xBF, 0x7F, 0xFE};
    static const unsigned char mask[24] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04, 0x04,
         0x01, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x20};
    static const char chars[24] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q', 'R',
         'B', '0', '3', '4', '5', '6', '7', '8'};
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

/* ---- o jogo: base ball game ---- */

int game_state;
unsigned int score, hi_score;
int games, frame_no;
int diff_opt, mode_opt, first_opt;
int inning_no, half_no, batting_no;
int outs_no, strikes_no, winner_no;
int runs1_no, runs2_no, hits1_no, hits2_no;
int bases_no[3];
int pitches_no, swings_no, hr_no, fouls_no;
int last_outcome, illegal_no, wins_no, losses_no;
int ball_x, ball_y;
static int hud_dirty, hud_cool;
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;
static unsigned int rng_state;
static int cpu_cool, result_cool, over_no;
static int ball_tx, ball_ty, pitch_auto;
static const int inn_total[3] = {3, 5, 9};
/* bases: home, 1a, 2a, 3a (x,y) */
static const int base_x[4] = {64, 98, 64, 30};
static const int base_y[4] = {118, 92, 66, 92};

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
    score = (unsigned int)(runs1_no * 100 + hits1_no * 10
                           + hr_no * 25);
    if (score > hi_score) hi_score = score;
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
static void draw_figure(int x, int y, unsigned char c)
{
    frect(x - 2, y - 8, 5, 5, c);      /* cabeca */
    frect(x - 3, y - 3, 7, 8, c);      /* corpo */
    frect(x - 3, y + 5, 3, 5, c);      /* pernas */
    frect(x + 1, y + 5, 3, 5, c);
}
static void draw_base_sq(int i)
{
    frect(base_x[i] - 4, base_y[i] - 3, 9, 7, C_TXT);
    if (i > 0 && bases_no[i - 1])
        frect(base_x[i] - 2, base_y[i] - 9, 5, 6, C_ACC);
}
static void draw_ball(void)
{
    frect(ball_x - 2, ball_y - 2, 5, 5, C_ACC);
}
static void erase_ball(void)
{
    frect(ball_x - 2, ball_y - 2, 5, 5, C_BG);
}
static void draw_field(void)
{
    int i, x, y;
    clear_screen();
    /* linhas do diamante */
    for (i = 0; i <= 26; i++) {
        x = 64 + i * 34 / 26; y = 118 - i;
        frect(x, y, 3, 3, C_TXT);
        x = 98 - i * 34 / 26; y = 92 - i;
        frect(x, y, 3, 3, C_TXT);
        x = 64 - i * 34 / 26; y = 66 + i;
        frect(x, y, 3, 3, C_TXT);
        x = 30 + i * 34 / 26; y = 92 + i;
        frect(x, y, 3, 3, C_TXT);
    }
    /* defensores (Y do original, desenho proprio) */
    draw_figure(64, 52, C_TXT);
    draw_figure(24, 62, C_TXT);
    draw_figure(104, 62, C_TXT);
    draw_figure(44, 80, C_TXT);
    draw_figure(84, 80, C_TXT);
    draw_figure(64, 92, C_ACC);        /* arremessador */
    draw_figure(50, 112, C_ACC);       /* rebatedor */
    frect(54, 100, 3, 12, C_TXT);      /* taco */
    for (i = 0; i < 4; i++)
        draw_base_sq(i);
    draw_ball();
    lines_valid = 0;
    hud_dirty = 1; hud_cool = 0;
}
static const char *bat_name(void)
{
    if (mode_opt == 1)
        return batting_no == 0 ? "JOG 1" : "JOG 2";
    return batting_no == 0 ? "VOCE" : "CPU";
}
static void draw_hud(void)
{
    char buf[36];
    if (!hud_dirty && lines_valid) return;
    if (hud_cool > 0) { hud_cool--; return; }
    hud_cool = 3;
    buf[0] = 0;
    pair(buf, "ENT ", inning_no);
    scat(buf, "/");
    pair(buf, "", inn_total[diff_opt]);
    pair(buf, " OUT ", outs_no);
    draw_line_cached(0, 0, buf, C_ACC);
    buf[0] = 0;
    pair(buf, mode_opt == 1 ? "J1 " : "VOCE ", runs1_no);
    pair(buf, mode_opt == 1 ? " J2 " : " CPU ", runs2_no);
    draw_line_cached(1, 1, buf, C_TXT);
    draw_line_cached(2, 8, msg_buf, C_ACC);
    buf[0] = 0;
    scat(buf, bat_name());
    pair(buf, " STRIKE ", strikes_no);
    draw_line_cached(3, 9, buf, C_TXT);
    draw_line_cached(4, 10,
        game_state == 5 ? "M NOVO T TITULO" :
        game_state == 6 ? "B REBATE!" :
        "B ARREMESSA", C_ACC);
    draw_line_cached(5, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
    hud_dirty = 0;
}
static void new_half(void)
{
    int i;
    outs_no = 0;
    strikes_no = 0;
    for (i = 0; i < 3; i++) bases_no[i] = 0;
    if (half_no == 0)
        batting_no = first_opt ? 0 : 1;
    else
        batting_no = first_opt ? 1 : 0;
    ball_x = 64; ball_y = 92;
    cpu_cool = 50;
    game_state = 2;
    set_msg("PLAY BALL!");
    draw_field();
    draw_hud();
}
static void setup_game(void)
{
    games++;
    inning_no = 1;
    half_no = 0;
    runs1_no = 0; runs2_no = 0;
    hits1_no = 0; hits2_no = 0;
    pitches_no = 0; swings_no = 0;
    hr_no = 0; fouls_no = 0;
    last_outcome = -1;
    winner_no = -1;
    sync_score();
    new_half();
}
static void finish_game(void)
{
    game_state = 5;
    over_no = frame_no;
    if (runs1_no > runs2_no) winner_no = 0;
    else winner_no = 1;
    if (mode_opt == 1) {
        if (winner_no == 0) wins_no++;
        else losses_no++;
        set_msg(winner_no == 0 ? "JOG 1 VENCEU" :
                                 "JOG 2 VENCEU");
    } else if (winner_no == 0) {
        wins_no++;
        set_msg("VOCE VENCEU!");
        sfx_fanfare();
    } else {
        losses_no++;
        set_msg("CPU VENCEU");
        sfx_boom();
    }
    sync_score();
    hud_dirty = 1;
    draw_hud();
}
/* fim da meia entrada: troca ou encerra;
 * empate apos o total vai a extra */
static void end_half(void)
{
    if (half_no == 0) {
        half_no = 1;
        new_half();
        return;
    }
    half_no = 0;
    inning_no++;
    if (inning_no > inn_total[diff_opt]
        && runs1_no != runs2_no) {
        finish_game();
        return;
    }
    new_half();
}
static void add_run(void)
{
    if (batting_no == 0) runs1_no++;
    else runs2_no++;
}
/* avanca corredores n bases; rebatedor
 * entra na base n (4 = home run) */
static void advance(int n)
{
    int i, nb[3];
    for (i = 0; i < 3; i++) nb[i] = 0;
    for (i = 2; i >= 0; i--) {
        if (!bases_no[i]) continue;
        if (i + 1 + n >= 4) add_run();
        else nb[i + n] = 1;
    }
    if (n >= 4) add_run();
    else nb[n - 1] = 1;
    for (i = 0; i < 3; i++) bases_no[i] = nb[i];
    if (batting_no == 0) hits1_no++;
    else hits2_no++;
    if (n == 4) hr_no++;
}
static void register_out(void)
{
    outs_no++;
    strikes_no = 0;
}
/* tabela do original, pesos em 30:
 * simples 5, dupla 3, tripla 2,
 * home run 2, foul 1, strikeout 3,
 * fly interno 5, fly externo 3,
 * grounder 6 */
static int roll_outcome(void)
{
    int r = rng_next(30);
    if (r < 5) return 0;
    if (r < 8) return 1;
    if (r < 10) return 2;
    if (r < 12) return 3;
    if (r == 12) return 4;
    if (r < 16) return 5;
    if (r < 21) return 6;
    if (r < 24) return 7;
    return 8;
}
static void resolve(int oc)
{
    int i;
    last_outcome = oc;
    ball_tx = 64; ball_ty = 60;
    if (oc >= 0 && oc <= 3) {
        advance(oc + 1);
        set_msg(oc == 0 ? "SIMPLES!" :
                oc == 1 ? "DUPLA!" :
                oc == 2 ? "TRIPLA!" : "HOME RUN!");
        ball_tx = oc == 3 ? 64 : (oc & 1) ? 104 : 24;
        ball_ty = oc == 3 ? 40 : 62;
        sfx_fanfare();
    } else if (oc == 4) {
        fouls_no++;
        if (strikes_no < 2) strikes_no++;
        set_msg("FOUL BALL");
        ball_tx = 20; ball_ty = 124;
        sfx_bad();
    } else if (oc == 5 || oc == 9 || oc == 10) {
        if (oc == 5) {
            register_out();
            set_msg("STRIKEOUT!");
        } else {
            strikes_no++;
            set_msg(oc == 9 ? "STRIKE CANTADO" :
                              "STRIKE! ERROU");
            if (strikes_no >= 3) {
                register_out();
                set_msg("STRIKEOUT!");
            }
        }
        ball_tx = 64; ball_ty = 124;
        sfx_boom();
    } else {
        register_out();
        set_msg(oc == 6 ? "FLY INTERNO" :
                oc == 7 ? "FLY EXTERNO" : "GROUNDER");
        ball_tx = oc == 6 ? 44 : oc == 7 ? 64 : 84;
        ball_ty = oc == 7 ? 52 : 80;
        sfx_bad();
    }
    strikes_no = (oc >= 0 && oc <= 3) ? 0 : strikes_no;
    for (i = 0; i < 4; i++)
        draw_base_sq(i);
    sync_score();
    game_state = 7;
    result_cool = 45;
    hud_dirty = 1;
    draw_hud();
}
static void start_pitch(int automatic)
{
    pitches_no++;
    pitch_auto = automatic;
    ball_x = 64; ball_y = 92;
    draw_field();
    game_state = 6;
    set_msg("ARREMESSO...");
    hud_dirty = 1;
    draw_hud();
}
static void do_swing(void)
{
    int oc;
    swings_no++;
    if (pitch_auto) {
        resolve(roll_outcome());
        return;
    }
    if (ball_y < 104 || ball_y > 122) {
        /* muito cedo ou tarde demais */
        resolve(4);
        return;
    }
    if (ball_y < 110) {
        resolve(4);
        return;
    }
    /* no ponto: foul/strikeout da
     * tabela viram simples */
    oc = roll_outcome();
    if (oc == 4 || oc == 5) oc = 0;
    resolve(oc);
}
static void draw_title_status(void);
static void draw_title(void)
{
    int i;
    for (i = 0; i < 3; i++) bases_no[i] = 1;
    ball_x = 64; ball_y = 92;
    game_state = 0;
    draw_field();
    panel_line(0, "BASE BALL GAME", C_ACC);
    panel_line(1, "ZX81 1982", C_TXT);
    lines_valid = 0;
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_opt == 1 ? "2 JOG" : "CPU");
    pair(buf, " Z ENT ", inn_total[diff_opt]);
    draw_line_cached(4, 8, buf, C_ACC);
    buf[0] = 0;
    scat(buf, "2 ");
    scat(buf, first_opt ? "VOCE REBATE" :
             mode_opt == 1 ? "JOG2 REBATE" :
                             "CPU REBATE");
    draw_line_cached(5, 9, buf, C_TXT);
    draw_line_cached(6, 10, "M JOGA H AJUDA", C_ACC);
    draw_line_cached(7, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "5 ENTRADAS",
        "B ARREMESSA",
        "B DE NOVO REBATE",
        "NO PONTO CERTO",
        "3 STRIKES 3 OUTS",
        "CORRA AS BASES",
        "R RECOMECA T PAUSA",
        "JOY FOGO REBATE"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(11, "M TITULO", C_TXT);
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
static int swing_pressed(void)
{
    if (control_joystick_mode)
        return ev_char == '9';
    return ev_char == 'B' || ev_char == 'M'
        || ev_char == '[';
}
int main(void)
{
    int i, inp;
    games = 0; hi_score = 0; score = 0; frame_no = 0;
    diff_opt = 1; mode_opt = 0; first_opt = 1;
    inning_no = 1; half_no = 0; batting_no = 0;
    outs_no = 0; strikes_no = 0; winner_no = -1;
    runs1_no = 0; runs2_no = 0;
    hits1_no = 0; hits2_no = 0;
    pitches_no = 0; swings_no = 0;
    hr_no = 0; fouls_no = 0; last_outcome = -1;
    illegal_no = 0; wins_no = 0; losses_no = 0;
    ball_x = 64; ball_y = 92;
    for (i = 0; i < 3; i++) bases_no[i] = 1;
    cpu_cool = 0; result_cool = 0; over_no = 0;
    hud_dirty = 1; hud_cool = 0;
    rng_state = 13579;
    scopy(msg_buf, "BASE BALL");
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
        inp = read_input();
        (void)inp;
        frame_no++;
        rng_state += 7;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                mode_opt = mode_opt ^ 1;
                draw_title_status();
            } else if (ev_char == 'Z') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                first_opt = first_opt ^ 1;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == 'B'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == 'B' || ev_char == '[') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 5) {
            if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            } else if (swing_pressed()) {
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_field();
                draw_hud();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (!control_joystick_mode
                && ev_char == 'T') {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA", C_TXT);
                panel_line(7, "T TITULO", C_ACC);
            } else if (!control_joystick_mode
                       && ev_char == 'R') {
                setup_game();
            } else if (mode_opt == 0 && batting_no == 1) {
                if (cpu_cool > 0) cpu_cool--;
                else start_pitch(1);
            } else if (swing_pressed()) {
                start_pitch(0);
            }
            if (game_state == 2)
                draw_hud();
        } else if (game_state == 6) {
            erase_ball();
            ball_y += 2;
            if (ball_y <= 104)
                draw_figure(64, 92, C_ACC);
            draw_ball();
            draw_base_sq(0);
            if (pitch_auto) {
                if (ball_y >= 112)
                    do_swing();
            } else if (swing_pressed()) {
                do_swing();
            } else if (ball_y >= 124) {
                resolve(9);
            }
            if (game_state == 6)
                draw_hud();
        } else if (game_state == 7) {
            erase_ball();
            if (ball_x < ball_tx) ball_x += 3;
            if (ball_x > ball_tx) ball_x -= 3;
            if (ball_y < ball_ty) ball_y += 3;
            if (ball_y > ball_ty) ball_y -= 3;
            draw_ball();
            if (result_cool > 0) result_cool--;
            else if (outs_no >= 3) {
                end_half();
            } else {
                ball_x = 64; ball_y = 92;
                draw_field();
                cpu_cool = 50;
                game_state = 2;
                set_msg("PROXIMO!");
                hud_dirty = 1;
                draw_hud();
            }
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
