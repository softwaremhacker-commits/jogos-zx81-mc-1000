/*
 * DO NOT PASS GO ZX81 -> MC-1000
 * TROCA DECLARADA: Candy Land nao
 * tem edicao ZX81/TS1000 confirmada
 * (buscas NVG/WOS, Sinclair Library,
 * Timex/Sinclair, zx81stuff: nada;
 * so o jogo de tabuleiro de 1949 e
 * versoes de outras plataformas).
 * Substituto: Do Not Pass Go, Work
 * Force, ZX81 1982/83 (anuncios de
 * epoca e inlay no zx81stuff; a
 * versao Spectrum veio depois).
 * Slug do-not-pass-go ausente do
 * catalogo, do repo e da sequencia
 * 126. Mecanica recriada de
 * descricoes publicas: dados, volta
 * no tabuleiro, compra de imoveis,
 * aluguel, sorte/reves, prisao,
 * imposto e falencia. Adaptacoes:
 * tabuleiro reduzido de 24 casas,
 * voce contra 1 a 3 CPUs, sem casas
 * nem hoteis, par dobra o aluguel,
 * prisao perde uma vez, fim por
 * rodadas ou falencia, maior
 * fortuna vence. Sem codigo, arte
 * ou nomes de ruas copiados;
 * pt-BR sem acentos.
 * Teclado M rola/compra, Z recusa,
 * T pausa; joystick fogo rola/
 * compra, Q=baixo recusa (so no
 * joystick). Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 126, conjunto ZX 81.
 * Modo de jogo, IRQ propria, matriz
 * AY reg7 reescrito a cada varredura,
 * desenho incremental sem flicker.
 * CG6 $98, RG6 -DMONO $9E (preto
 * sobre branco), SG6 -DSG6 $60 (A/S
 * global, placar em blocos, EMU1000
 * nao renderiza SG6). BSS<$4000.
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
 * destaque vermelho, cartas amarelas */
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


/* ---- o jogo: bar-dice ---- */
/* Coordenadas logicas 128x192.

/* ---- o jogo: do-not-pass-go ---- */
/* Coordenadas logicas 128x192.
 * CG6/RG6: pixels. SG6: x/2, y/4.
 * Tabuleiro reduzido de 24 casas
 * em volta da tela; voce contra
 * 1 a 3 CPUs. */
int game_state;
unsigned int score, hi_score;
int games, frame_no, round_no;
int diff_opt, mode_opt, first_opt;
int n_players, turn_no, target_no;
int money_no[4], pos_no[4], alive_no[4];
int jail_skip[4], owner_no[24];
int dice1_no, dice2_no, doubles_no;
int rolls_no, buys_no, rents_no;
int chance_no, jail_no, bankrupt_no;
int go_no, turns_no, rounds_no;
int winner_no, end_reason, last_square;
int last_amount, illegal_no, cpu_steps;
int msg_id, prev_state;
static int hud_dirty, msg_timer, cpu_timer;
static int wait_timer;
static int prev_pos[4], prev_owner[24];
static int board_valid;
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;
static unsigned int rng_state;

static const char *const sq_name[24] = {
    "PARTIDA", "RUA DO SOL", "SORTE",
    "RUA DA LUA", "IMPOSTO", "ESTACAO N",
    "AV DO MAR", "SORTE", "AV DO RIO",
    "PRISAO", "RUA NOVA", "COMP LUZ",
    "RUA VELHA", "SORTE", "AV PARQUE",
    "ESTACAO S", "RUA ALTA", "IMPOSTO",
    "RUA BAIXA", "VA PRISAO", "AV DO OURO",
    "SORTE", "AV DA PRATA", "FERIADO"
};
/* tipo: 0 partida 1 imovel 2 sorte
 * 3 imposto 4 prisao-visita
 * 5 va p/ prisao 6 feriado */
static const unsigned char sq_type[24] = {
    0,1,2,1,3,1,1,2,1,4,1,1,
    1,2,1,1,1,3,1,5,1,2,1,6
};
static const int sq_price[24] = {
    0,60,0,60,0,200,100,0,100,0,120,150,
    140,0,160,200,180,0,180,0,220,0,240,0
};
static const unsigned char sq_group[24] = {
    0,1,0,1,0,2,3,0,3,0,4,5,
    4,0,6,2,7,0,7,0,8,0,8,0
};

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
    scopy(msg_buf, s); msg_id++; msg_timer = 200;
    hud_dirty = 1;
}
static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static int target_rounds(void)
{
    static const int g[4] = {10, 20, 30, 50};
    return g[mode_opt];
}
static int net_worth(int p)
{
    int i, s;
    s = money_no[p];
    for (i = 0; i < 24; i++)
        if (owner_no[i] == p) s += sq_price[i];
    return s;
}
static void sync_score(void)
{
    int nw;
    nw = net_worth(0);
    score = nw > 0 ? (unsigned int)nw : 0;
    if (score > hi_score) hi_score = score;
    round_no = 12600 + rounds_no;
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
static void lrect(int x, int y, int w, int h,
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
static void sq_xy(int idx, int *x, int *y)
{
    int col, row;
    if (idx < 7) { col = idx; row = 0; }
    else if (idx < 12) { col = 6; row = idx - 6; }
    else if (idx < 19) { col = 18 - idx; row = 6; }
    else { col = 0; row = 24 - idx; }
    *x = 8 + col * 16;
    *y = 48 + row * 16;
}
static unsigned char player_color(int p)
{
#ifdef SG6
    static const unsigned char c[4] = {1, 3, 0, 2};
    return c[p];
#elif defined(MONO)
    return 0;
#else
    static const unsigned char c[4] = {1, 3, 0, 1};
    return c[p];
#endif
}
static unsigned char sq_color(int idx)
{
#ifdef SG6
    if (sq_type[idx] == 2) return 3;
    if (sq_type[idx] == 1)
        return (unsigned char)(sq_group[idx] % 3);
    return 1;
#elif defined(MONO)
    return 0;
#else
    if (sq_type[idx] == 2) return C_ACC;
    if (sq_type[idx] == 1) return C_TXT;
    return C_SKIN;
#endif
}
static void draw_square(int idx)
{
    int x, y, p, tx, ty;
    sq_xy(idx, &x, &y);
    lrect(x, y, 16, 16, sq_color(idx));
    lrect(x + 2, y + 2, 12, 12, C_BG);
    if (owner_no[idx] >= 0)
        lrect(x + 5, y + 2, 6, 3,
              player_color(owner_no[idx]));
    for (p = 0; p < n_players; p++) {
        if (!alive_no[p]) continue;
        if (pos_no[p] != idx) continue;
        tx = x + 2 + (p & 1) * 7;
        ty = y + 6 + (p >> 1) * 6;
#ifdef MONO
        if (p == 0 || p == 2) {
            rect(tx, ty, 6, 5, 0);
            if (p == 2) rect(tx + 2, ty + 1, 2, 3, 1);
        } else {
            rect(tx, ty, 6, 5, 0);
            rect(tx + 1, ty + 1, 4, 3, 1);
            if (p == 3) rect(tx + 2, ty + 2, 2, 1, 0);
        }
#else
        lrect(tx, ty, 6, 5, player_color(p));
        if (p == 3)
            lrect(tx + 2, ty + 1, 2, 3, C_ACC);
#endif
    }
}
static void draw_board_delta(int force)
{
    int i, p, need;
    for (i = 0; i < 24; i++) {
        need = force || !board_valid;
        if (prev_owner[i] != owner_no[i]) need = 1;
        for (p = 0; p < 4; p++) {
            if (prev_pos[p] == i && pos_no[p] != i)
                need = 1;
            if (pos_no[p] == i && prev_pos[p] != i)
                need = 1;
        }
        if (need) draw_square(i);
        prev_owner[i] = owner_no[i];
    }
    for (p = 0; p < 4; p++) prev_pos[p] = pos_no[p];
    board_valid = 1;
}
static void player_label(char *buf, int p)
{
    if (p == 0) scat(buf, "VOCE");
    else pair(buf, "CPU", p);
}
static void draw_hud(void)
{
    char buf[36];
    int i;
    buf[0] = 0;
    scat(buf, "VEZ ");
    player_label(buf, turn_no);
    if (dice1_no > 0) {
        pair(buf, " ", dice1_no);
        pair(buf, "+", dice2_no);
    }
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "V", money_no[0]);
    if (n_players > 1) pair(buf, " C1 ", money_no[1]);
    draw_line_cached(1, 1, buf, C_ACC);
    buf[0] = 0;
    if (n_players > 2) {
        pair(buf, "C2 ", money_no[2]);
        if (n_players > 3)
            pair(buf, " C3 ", money_no[3]);
    } else {
        pair(buf, "RODADA ", rounds_no);
        pair(buf, "/", target_no);
    }
    draw_line_cached(2, 2, buf, C_TXT);
    buf[0] = 0;
    scat(buf, sq_name[pos_no[turn_no]]);
    i = pos_no[turn_no];
    if (sq_type[i] == 1) pair(buf, " ", sq_price[i]);
    draw_line_cached(3, 10, buf, C_ACC);
    draw_line_cached(4, 11, msg_buf, C_TXT);
    hud_dirty = 0;
    sync_score();
}
static void draw_die_face(int x, int y, int val);
static void draw_center(void)
{
    lrect(30, 76, 68, 56, C_ACC);
    lrect(32, 78, 64, 52, C_BG);
#ifndef SG6
    draw_text_xy(40, 82, "DO NOT", C_TXT, 2);
    draw_text_xy(36, 94, "PASS GO", C_ACC, 2);
#endif
#ifdef SG6
    draw_die_face(38, 112, dice1_no ? dice1_no : 6);
    draw_die_face(70, 112, dice2_no ? dice2_no : 5);
#else
    draw_die_face(38, 106, dice1_no ? dice1_no : 6);
    draw_die_face(70, 106, dice2_no ? dice2_no : 5);
#endif
}
static void draw_play_full(void)
{
    clear_screen();
    lines_valid = 0;
    board_valid = 0;
    draw_board_delta(1);
    draw_center();
    draw_hud();
    lines_valid = 1;
}
static void draw_game_over(void);
static int alive_count(void)
{
    int p, n;
    n = 0;
    for (p = 0; p < n_players; p++)
        if (alive_no[p]) n++;
    return n;
}
static void finish_game(void)
{
    int p, best, nw;
    winner_no = 0; best = -30000;
    for (p = 0; p < n_players; p++) {
        if (!alive_no[p] && p != 0) continue;
        nw = net_worth(p);
        if (nw > best) { best = nw; winner_no = p; }
    }
    if (!alive_no[0]) {
        /* falido nao vence mesmo com imoveis */
        winner_no = 1; best = -30000;
        for (p = 1; p < n_players; p++) {
            if (!alive_no[p]) continue;
            nw = net_worth(p);
            if (nw > best) { best = nw; winner_no = p; }
        }
    }
    end_reason = winner_no == 0 ? 1 : 2;
    game_state = 5;
    sync_score();
    draw_game_over();
    sync_score();
}
/* 1 se a falencia encerrou o jogo */
static int check_bankrupt(int p)
{
    int i;
    if (!alive_no[p] || money_no[p] >= 0) return 0;
    alive_no[p] = 0;
    bankrupt_no++;
    for (i = 0; i < 24; i++)
        if (owner_no[i] == p) owner_no[i] = -1;
    if (p == 0) set_msg("VOCE FALIU");
    else set_msg("CPU FALIU");
    draw_board_delta(0);
    if (p == 0 || alive_count() <= 1) {
        finish_game();
        return 1;
    }
    return 0;
}
static void after_resolve(void);
static void resolve_square(void)
{
    int p, idx, own, rent, card, i, pair_owned;
    char buf[20];
    p = turn_no;
    idx = pos_no[p];
    last_square = idx;
    last_amount = 0;
    if (sq_type[idx] == 1) {
        own = owner_no[idx];
        if (own < 0) {
            if (money_no[p] < sq_price[idx]) {
                set_msg("SEM DINHEIRO");
            } else if (p == 0) {
                buf[0] = 0;
                pair(buf, "COMPRAR ", sq_price[idx]);
                scat(buf, "? M/Z");
                set_msg(buf);
                game_state = 6;
                draw_board_delta(0);
                draw_hud();
                return;
            } else {
                static const int reserve[4] =
                    {300, 150, 50, 0};
                if (money_no[p] - sq_price[idx] >=
                    reserve[diff_opt]) {
                    money_no[p] -= sq_price[idx];
                    owner_no[idx] = p;
                    buys_no++;
                    last_amount = sq_price[idx];
                    set_msg("CPU COMPROU");
                } else
                    set_msg("CPU NAO QUIS");
            }
        } else if (own == p) {
            set_msg("CASA SUA");
        } else {
            rent = sq_price[idx] / 5;
            pair_owned = 0;
            for (i = 0; i < 24; i++) {
                if (i == idx) continue;
                if (sq_group[i] == sq_group[idx] &&
                    sq_group[idx] != 0 &&
                    owner_no[i] == own)
                    pair_owned = 1;
            }
            if (pair_owned) rent = rent * 2;
            money_no[p] -= rent;
            money_no[own] += rent;
            rents_no++;
            last_amount = rent;
            buf[0] = 0;
            pair(buf, "ALUGUEL ", rent);
            set_msg(buf);
            if (check_bankrupt(p)) return;
        }
    } else if (sq_type[idx] == 2) {
        card = rng_next(6);
        chance_no++;
        if (card == 0) {
            money_no[p] += 100;
            last_amount = 100;
            set_msg("SORTE +100");
        } else if (card == 1) {
            money_no[p] -= 50;
            last_amount = -50;
            set_msg("REVES -50");
            if (check_bankrupt(p)) return;
        } else if (card == 2) {
            set_msg("AVANCE 3");
            pos_no[p] += 3;
            if (pos_no[p] >= 24) {
                pos_no[p] -= 24;
                money_no[p] += 200;
                go_no++;
            }
            draw_board_delta(0);
            resolve_square();
            return;
        } else if (card == 3) {
            set_msg("VOLTE 3");
            pos_no[p] -= 3;
            if (pos_no[p] < 0) pos_no[p] += 24;
            draw_board_delta(0);
            resolve_square();
            return;
        } else if (card == 4) {
            pos_no[p] = 9;
            jail_skip[p] = 1;
            jail_no++;
            set_msg("VA P/ PRISAO");
        } else {
            money_no[p] += 50;
            last_amount = 50;
            set_msg("SORTE +50");
        }
    } else if (sq_type[idx] == 3) {
        money_no[p] -= 100;
        last_amount = -100;
        set_msg("IMPOSTO -100");
        if (check_bankrupt(p)) return;
    } else if (sq_type[idx] == 5) {
        pos_no[p] = 9;
        jail_skip[p] = 1;
        jail_no++;
        set_msg("VA P/ PRISAO");
    } else if (sq_type[idx] == 6) {
        money_no[p] += 100;
        last_amount = 100;
        set_msg("FERIADO +100");
    } else if (sq_type[idx] == 4) {
        set_msg("SO VISITA");
    } else {
        set_msg("PARTIDA +200");
    }
    after_resolve();
}
static void after_resolve(void)
{
    draw_board_delta(0);
    if (game_state == 5) return;
    if (doubles_no && alive_no[turn_no]) {
        doubles_no = 0;
        set_msg("DADOS IGUAIS");
        if (turn_no == 0) game_state = 2;
        else {
            game_state = 4;
            cpu_timer = 35;
        }
    } else {
        game_state = 7;
        wait_timer = 35;
    }
    draw_hud();
}
static void start_turn(void)
{
    int guard;
    guard = 0;
    while (!alive_no[turn_no] && guard < 8) {
        turn_no++;
        if (turn_no >= n_players) turn_no = 0;
        guard++;
    }
    dice1_no = 0; dice2_no = 0; doubles_no = 0;
    if (jail_skip[turn_no]) {
        jail_skip[turn_no] = 0;
        set_msg("PRESO PERDE VEZ");
        game_state = 7;
        wait_timer = 35;
    } else if (turn_no == 0) {
        set_msg("M ROLA DADOS");
        game_state = 2;
    } else {
        set_msg("CPU JOGANDO");
        game_state = 4;
        cpu_timer = 35;
    }
    draw_board_delta(0);
    draw_hud();
}
static void advance_turn(void)
{
    turns_no++;
    if (turns_no >= target_no * n_players) {
        finish_game();
        return;
    }
    turn_no++;
    if (turn_no >= n_players) turn_no = 0;
    rounds_no = turns_no / n_players + 1;
    start_turn();
}
static void do_roll(void)
{
    int p, sum;
    p = turn_no;
    dice1_no = rng_next(6) + 1;
    dice2_no = rng_next(6) + 1;
    doubles_no = dice1_no == dice2_no ? 1 : 0;
    rolls_no++;
    sum = dice1_no + dice2_no;
    pos_no[p] += sum;
    if (pos_no[p] >= 24) {
        pos_no[p] -= 24;
        money_no[p] += 200;
        go_no++;
    }
    draw_board_delta(0);
    draw_center();
    draw_hud();
    resolve_square();
}
static void setup_game(void)
{
    int i;
    games++;
    n_players = first_opt + 2;
    target_no = target_rounds();
    for (i = 0; i < 4; i++) {
        money_no[i] = 1500;
        pos_no[i] = 0;
        alive_no[i] = i < n_players ? 1 : 0;
        jail_skip[i] = 0;
        prev_pos[i] = -1;
    }
    for (i = 0; i < 24; i++) {
        owner_no[i] = -1;
        prev_owner[i] = -2;
    }
    turn_no = 0; turns_no = 0; rounds_no = 1;
    dice1_no = 0; dice2_no = 0; doubles_no = 0;
    rolls_no = 0; buys_no = 0; rents_no = 0;
    chance_no = 0; jail_no = 0; bankrupt_no = 0;
    go_no = 0; winner_no = -1; end_reason = 0;
    last_square = 0; last_amount = 0;
    illegal_no = 0; cpu_steps = 0;
    rng_state = (unsigned int)(27183 + frame_no * 131);
    set_msg("M ROLA DADOS");
    sync_score();
    draw_play_full();
    start_turn();
}
static void draw_die_face(int x, int y, int val)
{
    static const unsigned char px[6] = {0,0,1,0,1,1};
    static const unsigned char py[6] = {0,1,0,1,0,1};
    int i;
    /* pips por valor 1..6 em grade 2x3 */
    static const unsigned char pip[7] = {
        0, 0x08, 0x21, 0x29, 0x2D, 0x3D, 0x3F
    };
#ifdef MONO
    rect(x, y, 20, 20, 0);
    rect(x + 2, y + 2, 16, 16, 1);
#else
    lrect(x, y, 20, 20, C_TXT);
    lrect(x + 2, y + 2, 16, 16, C_BG);
#endif
    for (i = 0; i < 6; i++) {
        if (pip[val] & (1 << i)) {
            int dx, dy;
            dx = x + 5 + px[i] * 8;
            dy = y + 4 + py[i] * 5;
            if (i == 3 && val == 1) { dx = x + 8; dy = y + 8; }
            lrect(dx, dy, 4, 4, C_ACC);
        }
    }
}
static void draw_title_status(void);
static void draw_title(void)
{
    int i, x, y;
    clear_screen();
    panel_line(0, "DO NOT PASS GO", C_ACC);
    panel_line(1, "TABULEIRO ZX81", C_TXT);
    draw_die_face(34, 40, 6);
    draw_die_face(74, 40, 5);
    for (i = 0; i < 7; i++) {
        sq_xy(i, &x, &y);
        lrect(x, 68, 16, 12, sq_color(i));
        lrect(x + 2, 70, 12, 8, C_BG);
    }
    panel_line(5, "COMPRE IMOVEIS", C_TXT);
    panel_line(6, "COBRE ALUGUEL", C_ACC);
    lines_valid = 0;
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[36];
    static const char *const lv[4] = {
        "FACIL", "NORMAL", "FORTE", "MESTRE"
    };
    buf[0] = 0;
    pair(buf, "A JOGADORES ", first_opt + 2);
    draw_line_cached(4, 7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "Z RODADAS ", target_rounds());
    draw_line_cached(5, 8, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 CPU ");
    scat(buf, lv[diff_opt]);
    draw_line_cached(6, 9, buf, C_ACC);
    draw_line_cached(7, 10, "M JOGA H AJUDA", C_TXT);
    draw_line_cached(3, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "ROLE 2 DADOS",
        "COMPRE IMOVEIS",
        "COBRE ALUGUEL",
        "PAR DOBRA ALUGUEL",
        "PARTIDA PAGA 200",
        "PRISAO PERDE VEZ",
        "FALIDO SAI FORA",
        "MAIOR FORTUNA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(11, "M TITULO", C_TXT);
}
static void draw_game_over(void)
{
    char buf[36];
    int p;
    clear_screen();
    if (end_reason == 1)
        panel_line(0, "VOCE VENCEU", C_ACC);
    else {
        buf[0] = 0;
        scat(buf, "VENCEU ");
        player_label(buf, winner_no);
        panel_line(0, buf, C_ACC);
    }
    for (p = 0; p < n_players; p++) {
        buf[0] = 0;
        player_label(buf, p);
        pair(buf, " ", net_worth(p));
        if (!alive_no[p]) scat(buf, " FORA");
        panel_line(2 + p, buf,
                   p == winner_no ? C_ACC : C_TXT);
    }
    buf[0] = 0;
    pair(buf, "COMPRAS ", buys_no);
    pair(buf, " ALUG ", rents_no);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(8, buf, C_ACC);
    panel_line(11, "M TITULO", C_ACC);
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
static int cur_input;
static void player_action(char ch)
{
    if (game_state == 2) {
        if (control_joystick_mode) {
            if (ch == '9') { sfx_ok(); do_roll(); }
            else illegal_no++;
        } else {
            if (ch == 'M' || ch == '\\' || ch == '[') {
                sfx_ok(); do_roll();
            } else if (ch != 'Q')
                illegal_no++;
            /* Q inerte no teclado: e o
             * baixo do joystick 1 */
        }
    } else if (game_state == 6) {
        if (control_joystick_mode) {
            if (ch == '9') {
                money_no[0] -= sq_price[pos_no[0]];
                owner_no[pos_no[0]] = 0;
                buys_no++;
                last_amount = sq_price[pos_no[0]];
                set_msg("VOCE COMPROU");
                sfx_flag();
                after_resolve();
            } else if (ch == 'Q') {
                set_msg("NAO COMPROU");
                after_resolve();
            } else
                illegal_no++;
        } else {
            if (ch == 'M') {
                money_no[0] -= sq_price[pos_no[0]];
                owner_no[pos_no[0]] = 0;
                buys_no++;
                last_amount = sq_price[pos_no[0]];
                set_msg("VOCE COMPROU");
                sfx_flag();
                after_resolve();
            } else if (ch == 'Z') {
                set_msg("NAO COMPROU");
                after_resolve();
            } else if (ch != 'Q')
                illegal_no++;
        }
    }
}
int main(void)
{
    int i;
    round_no = 12600;
    games = 0; hi_score = 0; frame_no = 0;
    diff_opt = 1; mode_opt = 0; first_opt = 0;
    score = 0; target_no = 10;
    n_players = 2; turn_no = 0;
    turns_no = 0; rounds_no = 1;
    dice1_no = 0; dice2_no = 0; doubles_no = 0;
    rolls_no = 0; buys_no = 0; rents_no = 0;
    chance_no = 0; jail_no = 0; bankrupt_no = 0;
    go_no = 0; winner_no = -1; end_reason = 0;
    last_square = 0; last_amount = 0;
    illegal_no = 0; cpu_steps = 0; msg_id = 0;
    cpu_timer = 0; msg_timer = 0; wait_timer = 0;
    prev_state = 2;
    for (i = 0; i < 4; i++) {
        money_no[i] = 1500; pos_no[i] = 0;
        alive_no[i] = i < 2 ? 1 : 0;
        jail_skip[i] = 0; prev_pos[i] = -1;
    }
    for (i = 0; i < 24; i++) {
        owner_no[i] = -1; prev_owner[i] = -2;
    }
    rng_state = 34567;
    scopy(msg_buf, "DO NOT PASS GO");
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
    ticks = 0; next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    sync_score();
    lines_valid = 0;
    draw_title();
    for (;;) {
        poll_input();
        cur_input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                first_opt++;
                if (first_opt > 2) first_opt = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                mode_opt++;
                if (mode_opt > 3) mode_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                diff_opt++;
                if (diff_opt > 3) diff_opt = 0;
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
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = prev_state;
                draw_play_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 4) {
            if (--cpu_timer <= 0) {
                cpu_steps++;
                sfx_ok();
                do_roll();
            }
        } else if (game_state == 7) {
            if (--wait_timer <= 0)
                advance_turn();
        } else if (game_state == 2 || game_state == 6) {
            if (ev_char == 'T'
                && !control_joystick_mode) {
                prev_state = game_state;
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA", C_TXT);
                panel_line(7, "T TITULO", C_ACC);
            } else if (ev_char)
                player_action(ev_char);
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
