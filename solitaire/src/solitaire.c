/*
 * SOLITAIRE MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas da paciencia Klondike:
 * sete colunas, monte/descarte virando uma carta, quatro
 * fundos do as ao rei por naipe, colunas descendo com
 * cores alternadas e rei em coluna vazia.
 * RESSALVA: a busca em descricoes publicas falhou na
 * sessao de conversao, entao a edicao ZX81 e as regras
 * exatas dela NAO foram confirmadas; nada foi presumido
 * alem das regras classicas do jogo de cartas, e as
 * adaptacoes estao declaradas no README. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som de qualquer
 * original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 22 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias anteriores: modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza
 * SG6). Limite duro 16 KB: BSS abaixo de $4000 (o
 * build.sh confere). Sem soma de comparacoes booleanas
 * (sccz80 miscompila esse padrao).
 */


#include <stdint.h>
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
#define C_FACE    1
#define C_PIP     4
#define C_MARK    3
#define C_DIM     0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_FACE    1
#define C_PIP     0
#define C_MARK    0
#define C_DIM     0
#define BG_BYTE   0xFF
#else
#define C_BG      0
#define C_TXT     1
#define C_FACE    1
#define C_PIP     3
#define C_MARK    3
#define C_DIM     2
#define BG_BYTE   0x00
#endif

/* ---------------- desenho basico ------------------------------- */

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

static void rect(int x, int y, int w, int h, unsigned char c)
{
    if (w <= 0 || h <= 0 || x < 0 || y < 0 || x >= 128 || y >= 192)
        return;
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
#ifdef MONO
    rect_raw(x, y, w, h, c ? 3 : 0);
#else
    rect_raw(x, y, w, h, c);
#endif
}

static void plot(int x, int y, unsigned char c)
{
    rect(x, y, 1, 1, c);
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
    ld      (hl), 0x00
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01}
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

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c)
{
    int i, j;
    for (j = 0; j < eh; j++)
        for (i = 0; i < ew; i++)
            sg_plot_el(ex + i, ey + j, c);
}

/* retangulo em coordenadas logicas 128x192 */
static void rect(int x, int y, int w, int h, unsigned char c)
{
    int ew = w >> 1, eh = h >> 2;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
}

static void plot(int x, int y, unsigned char c)
{
    sg_plot_el(x >> 1, y >> 2, c);
}

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0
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
    if (value < 0) {
        dst[j++] = '-';
        value = -value;
    }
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

static const unsigned char font[53][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {0,2,0,2,0},
    {3,6,2,3,6}, {5,2,7,2,5}, {0,2,7,2,0}, {0,0,0,0,2},
    {0,0,0,2,4}, {7,1,3,0,2}, {1,1,2,4,4}, {5,1,2,4,5},
    {1,2,2,2,1}, {4,2,2,2,4}, {4,2,1,2,4}, {1,2,4,2,1},
    {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:$*+.,?/%()><=";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

/* texto em coordenadas nativas: pixels (CG6/RG6, scale 1 ou 2)
 * ou elementos (SG6, glifo 3x5, avanco 4). Linhas de ate 15
 * caracteres cabem nas tres versoes. */
#ifndef SG6
/* pixel direto na VRAM em assembly (o rect por pixel, e
 * depois o plot em C com shifts variaveis, deixavam a
 * folha lenta demais: segundos por redesenho) */
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)         ; x
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a              ; shift = 6-2*(x&3)
    ld a,(ix+4)         ; c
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
    ld b,a              ; mascara invertida
    ld l,(ix+6)         ; y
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

static void plot_fast(int x, int y, unsigned char c)
{
#ifdef MONO
    plot_raw(x, y, c ? 3 : 0);
#else
    plot_raw(x, y, c);
#endif
}
#endif


#ifndef SG6
/* blitter de texto scale 1 em assembly: o laco em C do
 * sccz80 levava segundos para redesenhar a folha */
static void draw_text1(int x, int y, const char *s,
                       unsigned char c);
#asm
_draw_text1:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+10)
    ld (dt_x),a
    ld a,(ix+8)
    ld (dt_y),a
    ld l,(ix+6)
    ld h,(ix+7)
    ld (dt_s),hl
    ld a,(ix+4)
    and 3
    ld (dt_c),a
dt_char:
    ld hl,(dt_s)
    ld a,(hl)
    or a
    jp z,dt_done
    inc hl
    ld (dt_s),hl
    ld (dt_ch),a
    cp '0'
    jr c,dt_punct
    cp '9'+1
    jr c,dt_digit
    cp 'A'
    jr c,dt_punct
    cp 'Z'+1
    jr c,dt_letter
dt_punct:
    ld hl,dt_puncts
    ld b,0
dt_ploop:
    ld a,(hl)
    or a
    jr z,dt_space
    ld c,a
    ld a,(dt_ch)
    cp c
    jr z,dt_pfound
    inc hl
    inc b
    jr dt_ploop
dt_pfound:
    ld a,b
    add a,37
    jr dt_glyph
dt_space:
    xor a
    jr dt_glyph
dt_digit:
    sub '0'-1
    jr dt_glyph
dt_letter:
    sub 'A'-11
dt_glyph:
    ld l,a
    ld h,0
    ld e,a
    ld d,0
    add hl,hl
    add hl,hl
    add hl,de           ; indice*5
    ld de,_font
    add hl,de
    ld (dt_g),hl
    xor a
    ld (dt_r),a
dt_row:
    ld hl,(dt_g)
    ld a,(dt_r)
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    ld (dt_bits),a
    xor a
    ld (dt_col),a
dt_colloop:
    ld a,(dt_col)
    cp 3
    jr nc,dt_nextrow
    ld b,a
    ld a,4
    inc b
    dec b
    jr z,dt_bitok
dt_bitshift:
    srl a
    djnz dt_bitshift
dt_bitok:
    ld b,a
    ld a,(dt_bits)
    and b
    jr z,dt_nextcol
    ld a,(dt_y)
    ld b,a
    ld a,(dt_r)
    add a,b
    ld e,a              ; y em E
    ld a,(dt_c)
    ld c,a              ; cor em C
    ld a,(dt_x)
    ld b,a
    ld a,(dt_col)
    add a,b             ; x em A
    call dt_plot
dt_nextcol:
    ld a,(dt_col)
    inc a
    ld (dt_col),a
    jr dt_colloop
dt_nextrow:
    ld a,(dt_r)
    inc a
    ld (dt_r),a
    cp 5
    jr c,dt_row
    ld a,(dt_x)
    add a,4
    ld (dt_x),a
    jp dt_char
dt_done:
    pop ix
    ret
; plot: A=x, E=y, C=cor; preserva IX
dt_plot:
    push bc
    push de
    push hl
    ld b,a
    and 3
    add a,a
    ld d,a
    ld a,6
    sub d
    ld d,a
    ld a,c
    and 3
    ld c,a
    ld a,3
    inc d
    dec d
    jr z,dt_noshift
dt_shift:
    sla c
    sla a
    dec d
    jr nz,dt_shift
dt_noshift:
    cpl
    ld (dt_mask),a
    ld a,c
    ld (dt_val),a
    ld l,e
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,b
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    ld b,a
    ld a,(dt_mask)
    and b
    ld b,a
    ld a,(dt_val)
    or b
    ld (hl),a
    pop hl
    pop de
    pop bc
    ret
dt_puncts: db "-!:$*+.,?/%()><=",0
dt_ch: db 0
dt_x: db 0
dt_y: db 0
dt_c: db 0
dt_r: db 0
dt_col: db 0
dt_bits: db 0
dt_mask: db 0
dt_val: db 0
dt_s: dw 0
dt_g: dw 0
#endasm
#endif

static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    const unsigned char *g;
#ifndef SG6
    if (scale == 1) {
#ifdef MONO
        draw_text1(x, y, s, c ? 3 : 0);
#else
        draw_text1(x, y, s, c);
#endif
        return;
    }
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    int px = x + col * scale;
                    int py = y + r * scale;
                    plot_fast(px, py, c);
                    if (scale > 1) {
                        plot_fast(px + 1, py, c);
                        plot_fast(px, py + 1, c);
                        plot_fast(px + 1, py + 1, c);
                    }
#endif
                }
#ifdef SG6
        x += 4;
#else
        x += 4 * scale;
#endif
    }
}

static int line_y(int row)
{
#ifdef SG6
    return row * 6;
#else
    return 6 + row * 16;
#endif
}

static void draw_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 1);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 2);
#endif
}

/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de evento:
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
static int input_fire_key;
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;

static void poll_input(void)
{
    int r, c;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (c = 0; c < 6 && !ev_char; c++)
        for (r = 0; r < 8; r++)
            if ((rows_now[r] & (1 << c))
                && !(rows_prev[r] & (1 << c))) {
                if (c < 4)
                    ev_char = '@' + c * 8 + r;
                else if (c == 4)
                    ev_char = '0' + r;
                else if (r < 2)
                    ev_char = '8' + r;
                break;
            }
    for (r = 0; r < 8; r++)
        rows_prev[r] = rows_now[r];
}

static void input_reset(void)
{
    int r;
    for (r = 0; r < 8; r++) {
        rows_now[r] = 0;
        rows_prev[r] = 0;
    }
    ev_char = 0;
}

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {                      /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (input_fire_key) input |= MOVE_FIRE;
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
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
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

static const int sfx_notes[5][8] = {
    {192,2,128,2,0,0,0,0},              /* ok */
    {500,4,0,0,0,0,0,0},                /* erro */
    {384,2,256,2,170,4,0,0},            /* encontro */
    {256,5,192,5,128,5,96,12},          /* vitoria */
    {128,6,192,6,384,14,764,8}          /* morte */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i], 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 4) {
        ay_noise(12, 8);
        beep(764, 9, 6);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

/* ---------------- o jogo ----------------------------------------
 * Solitaire classico (paciencia Klondike), implementacao
 * original: baralho de 52, sete colunas (1 a 7 cartas, so
 * a do topo virada), monte e descarte virando uma carta
 * por vez, quatro fundos do as ao rei por naipe. Nas
 * colunas desce alternando a cor; coluna vazia so recebe
 * rei. Reciclar o descarte para o monte e ilimitado, com
 * penalidade de pontos. Pontos: descarte->coluna 5,
 * descarte/fundo e coluna->fundo 10, virar carta da
 * coluna 5, fundo->coluna -15, reciclar -20 (piso zero).
 * Carta: 0-51, naipe = c/13 (0 espadas, 1 copas, 2
 * ouros, 3 paus; copas/ouros vermelhos), valor = c%13+1.
 * Pilhas (cursor/selecao): 0 monte, 1 descarte, 3-6
 * fundos, 7-13 colunas 0-6 (2 e o vao da fileira de
 * cima, pulado pelo cursor). */

/* estados: 0 titulo 1 ajuda 2 jogando 3 vitoria */
int game_state;
int score, moves, illegal, games, won, flips, redeals;
int cursor, sel_pile, sel_count;
int stock[24], stock_n;
int waste[24], waste_n;
int found[52], found_n[4];
int tab[133], tab_n[7], tab_down[7];
int deck[52];
char msg[32];
static unsigned int rng_state;

static int card_rank(int c) { return c % 13 + 1; }
static int card_suit(int c) { return c / 13; }
static int card_red(int c)
{
    int s = c / 13;
    if (s == 1) return 1;
    if (s == 2) return 1;
    return 0;
}

static int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0xFFU);
}

static void mirror_score(void)
{
    int v = score;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    v = moves;
    if (v > 255) v = 255;
    *(volatile unsigned char *)0x0124 = (unsigned char)v;
}

static void set_msg(const char *s)
{
    scopy(msg, s);
}

static void add_score(int d)
{
    score += d;
    if (score < 0)
        score = 0;
}

/* ---------------- regras --------------------------------------- */

static int pile_top(int pile)           /* -1 se vazia/sem topo */
{
    if (pile == 1) {
        if (waste_n > 0) return waste[waste_n - 1];
        return -1;
    }
    if (pile >= 3 && pile <= 6) {
        int f = pile - 3;
        if (found_n[f] > 0) return found[f * 13 + found_n[f] - 1];
        return -1;
    }
    if (pile >= 7 && pile <= 13) {
        int col = pile - 7;
        if (tab_n[col] > tab_down[col])
            return tab[col * 19 + tab_n[col] - 1];
        return -1;
    }
    return -1;
}

static int can_on_tableau(int c, int col)
{
    int top;
    if (tab_n[col] == 0)
        return card_rank(c) == 13;
    if (tab_n[col] <= tab_down[col])
        return 0;
    top = tab[col * 19 + tab_n[col] - 1];
    if (card_rank(top) != card_rank(c) + 1)
        return 0;
    if (card_red(top) == card_red(c))
        return 0;
    return 1;
}

static int can_on_foundation(int c, int f)
{
    int top;
    if (found_n[f] == 0)
        return card_rank(c) == 1;
    top = found[f * 13 + found_n[f] - 1];
    if (card_suit(top) != card_suit(c))
        return 0;
    return card_rank(c) == card_rank(top) + 1;
}

static int found_total(void)
{
    return found_n[0] + found_n[1] + found_n[2] + found_n[3];
}

static void draw_scene(void);
static void draw_end(void);

static void after_move(void)
{
    mirror_score();
    if (found_total() >= 52) {
        won = 1;
        games++;
        game_state = 3;
        draw_end();
        sfx_fanfare();
        return;
    }
    draw_scene();
}

/* move a selecao atual para a pilha destino; 1 se moveu */
static int move_selected_to(int dest)
{
    int src = sel_pile, count = sel_count, i, c, col, f;
    int cards[19];
    if (src < 0 || dest == src || dest == 0 || dest == 1
        || dest == 2)
        return 0;
    if (src == 1) {
        if (waste_n <= 0 || count != 1) return 0;
        cards[0] = waste[waste_n - 1];
    } else if (src >= 3 && src <= 6) {
        f = src - 3;
        if (found_n[f] <= 0 || count != 1) return 0;
        cards[0] = found[f * 13 + found_n[f] - 1];
    } else if (src >= 7 && src <= 13) {
        col = src - 7;
        if (count < 1 || count > tab_n[col] - tab_down[col])
            return 0;
        for (i = 0; i < count; i++)
            cards[i] = tab[col * 19 + tab_n[col] - count + i];
    } else
        return 0;
    if (dest >= 3 && dest <= 6) {
        if (count != 1) return 0;
        if (!can_on_foundation(cards[0], dest - 3)) return 0;
    } else {
        if (!can_on_tableau(cards[0], dest - 7)) return 0;
    }
    /* retira da origem */
    if (src == 1)
        waste_n--;
    else if (src >= 3 && src <= 6)
        found_n[src - 3]--;
    else
        tab_n[src - 7] -= count;
    /* coloca no destino */
    if (dest >= 3 && dest <= 6) {
        f = dest - 3;
        found[f * 13 + found_n[f]] = cards[0];
        found_n[f]++;
    } else {
        col = dest - 7;
        for (i = 0; i < count; i++)
            tab[col * 19 + tab_n[col] + i] = cards[i];
        tab_n[col] += count;
    }
    /* pontos */
    if (src == 1 && dest >= 7) add_score(5);
    if (src == 1 && dest >= 3 && dest <= 6) add_score(10);
    if (src >= 7 && dest >= 3 && dest <= 6) add_score(10);
    if (src >= 3 && src <= 6 && dest >= 7) add_score(-15);
    /* vira carta exposta da coluna de origem */
    c = 0;
    if (src >= 7 && src <= 13) {
        col = src - 7;
        if (tab_n[col] > 0 && tab_n[col] == tab_down[col]) {
            tab_down[col]--;
            flips++;
            add_score(5);
            c = 1;
        }
    }
    moves++;
    sel_pile = -1;
    sel_count = 0;
    set_msg(c ? "CARTA VIRADA" : "BOA");
    return 1;
}

static void illegal_move(void)
{
    illegal++;
    set_msg("NAO PODE");
    draw_scene();
    sfx_bad();
}

static void draw_from_stock(void)
{
    int i;
    if (stock_n > 0) {
        waste[waste_n++] = stock[--stock_n];
        moves++;
        set_msg("VIROU");
        mirror_score();
        draw_scene();
        sfx_ok();
        return;
    }
    if (waste_n > 0) {
        for (i = 0; i < waste_n; i++)
            stock[i] = waste[waste_n - 1 - i];
        stock_n = waste_n;
        waste_n = 0;
        redeals++;
        moves++;
        add_score(-20);
        set_msg("RECICLOU -20");
        mirror_score();
        draw_scene();
        sfx_enc();
        return;
    }
    illegal_move();
}

/* ENTER/fogo na pilha do cursor: pega, estende ou solta */
static void press_pile(void)
{
    int col, faceup;
    if (sel_pile < 0) {
        if (cursor == 0) {
            draw_from_stock();
            return;
        }
        if (pile_top(cursor) < 0) {
            illegal_move();
            return;
        }
        sel_pile = cursor;
        sel_count = 1;
        set_msg("PEGOU");
        draw_scene();
        sfx_ok();
        return;
    }
    if (cursor == sel_pile) {
        if (cursor >= 7) {
            col = cursor - 7;
            faceup = tab_n[col] - tab_down[col];
            sel_count++;
            if (sel_count > faceup)
                sel_count = 1;
            set_msg("PEGOU MAIS");
            draw_scene();
            sfx_ok();
        } else {
            sel_pile = -1;
            sel_count = 0;
            set_msg("SOLTOU");
            draw_scene();
            sfx_ok();
        }
        return;
    }
    if (move_selected_to(cursor)) {
        after_move();
        if (game_state == 2)
            sfx_ok();
    } else
        illegal_move();
}

/* F: manda o topo da pilha do cursor para um fundo */
static void auto_foundation(void)
{
    int f, save_pile, save_count;
    if (cursor != 1 && cursor < 7) {
        illegal_move();
        return;
    }
    if (pile_top(cursor) < 0) {
        illegal_move();
        return;
    }
    save_pile = sel_pile;
    save_count = sel_count;
    sel_pile = cursor;
    sel_count = 1;
    for (f = 0; f < 4; f++)
        if (move_selected_to(3 + f)) {
            after_move();
            if (game_state == 2)
                sfx_enc();
            return;
        }
    sel_pile = save_pile;
    sel_count = save_count;
    illegal_move();
}

static void move_cursor(int dir)        /* 0 esq 1 dir 2 cima 3 baixo */
{
    static const unsigned char top_row[6] = {0, 1, 3, 4, 5, 6};
    int i, idx;
    if (dir == 0 || dir == 1) {
        if (cursor <= 6) {
            idx = 0;
            for (i = 0; i < 6; i++)
                if (top_row[i] == cursor)
                    idx = i;
            idx += (dir == 1) ? 1 : 5;
            cursor = top_row[idx % 6];
        } else {
            idx = cursor - 7 + ((dir == 1) ? 1 : 6);
            cursor = 7 + idx % 7;
        }
    } else if (dir == 2) {
        if (cursor >= 7) {
            idx = cursor - 7;
            if (idx == 2) idx = 1;
            cursor = idx;
        }
    } else {
        if (cursor <= 6)
            cursor = cursor + 7;
    }
    draw_scene();
}

/* ---------------- desenho -------------------------------------- */

#ifdef SG6
#define CARD_W 8
#define CARD_H 7
#define TOP_Y 4
#define TAB_Y 13
#define OFF_MAX 4
#define OFF_NUM 24
#define SLOT_X(c) (1 + (c) * 9)
#define PRECT rect_el
#else
#define CARD_W 15
#define CARD_H 24
#define TOP_Y 10
#define TAB_Y 40
#define OFF_MAX 8
#define OFF_NUM 108
#define SLOT_X(c) (5 + (c) * 17)
#define PRECT rect
#endif

static void draw_small_centered(int y, const char *s)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#else
    int x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#endif
}

static void rank_str(char *buf, int c)
{
    int r = c % 13 + 1;
    if (r == 1) scopy(buf, "A");
    else if (r == 11) scopy(buf, "J");
    else if (r == 12) scopy(buf, "Q");
    else if (r == 13) scopy(buf, "K");
    else num_to_str(buf, r);
}

#ifdef SG6
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},          /* A-Z */
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},          /* 0-4 */
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}           /* 5-9 */
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = 0;
        if (*s >= 'A' && *s <= 'Z') g = mini[*s - 'A'];
        if (*s >= '0' && *s <= '9') g = mini[26 + *s - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void small_text(int x, int y, const char *s, unsigned char c)
{
#ifdef SG6
    mini_text(x, y, s, c);
#else
    draw_text_xy(x, y, s, c, 1);
#endif
}

static void border_px(int x, int y, int w, int h, unsigned char c)
{
    PRECT(x, y, w, 1, c);
    PRECT(x, y + h - 1, w, 1, c);
    PRECT(x, y, 1, h, c);
    PRECT(x + w - 1, y, 1, h, c);
}

#ifndef SG6
/* naipe pequeno 5x6 em (x,y) */
static void draw_pip(int suit, int x, int y, unsigned char ink)
{
    if (suit == 2) {                    /* ouros */
        rect(x + 2, y, 1, 2, ink);
        rect(x + 1, y + 2, 3, 2, ink);
        rect(x + 2, y + 4, 1, 2, ink);
    } else if (suit == 1) {             /* copas */
        rect(x, y, 2, 2, ink);
        rect(x + 3, y, 2, 2, ink);
        rect(x + 1, y + 2, 3, 2, ink);
        rect(x + 2, y + 4, 1, 2, ink);
    } else if (suit == 0) {             /* espadas */
        rect(x + 2, y, 1, 2, ink);
        rect(x + 1, y + 2, 3, 2, ink);
        rect(x + 2, y + 4, 1, 2, ink);
    } else {                            /* paus */
        rect(x + 2, y, 2, 2, ink);
        rect(x, y + 2, 2, 2, ink);
        rect(x + 3, y + 2, 2, 2, ink);
        rect(x + 2, y + 4, 1, 2, ink);
    }
}
#endif

static void draw_card_at(int c, int x, int y, int hidden)
{
    char buf[4];
    int suit;
    unsigned char ink;
    if (hidden) {
#ifdef SG6
        /* bloco verde solido com furo preto: uma cor por
         * celula 2x3, sem misturar com a carta vizinha */
        PRECT(x, y, CARD_W, CARD_H, C_DIM);
        PRECT(x + 3, y + 3, 2, 1, 4);
#elif defined(MONO)
        {
            int i, j;
            PRECT(x, y, CARD_W, CARD_H, 1);
            border_px(x, y, CARD_W, CARD_H, 0);
            for (j = 0; j < 5; j++)
                for (i = 0; i < 3; i++)
                    if ((i + j) % 2 == 0)
                        rect(x + 2 + i * 4, y + 2 + j * 4, 3, 3,
                             0);
        }
#else
        {
            int i, j;
            PRECT(x, y, CARD_W, CARD_H, C_DIM);
            border_px(x, y, CARD_W, CARD_H, C_TXT);
            for (j = 0; j < 5; j++)
                for (i = 0; i < 3; i++)
                    if ((i + j) % 2 == 0)
                        rect(x + 2 + i * 4, y + 2 + j * 4, 3, 3,
                             C_TXT);
        }
#endif
        return;
    }
    suit = card_suit(c);
#ifdef MONO
    ink = C_PIP;
#elif defined(SG6)
    /* face preta e tinta unica (vermelha ou amarela):
     * a celula 2x3 tem uma cor so */
    ink = card_red(c) ? C_PIP : C_TXT;
#else
    ink = card_red(c) ? C_PIP : C_DIM;
#endif
    rank_str(buf, c);
#ifdef SG6
    /* face preta, valor em glifo 3x5 e linha de base na
     * cor do naipe (vermelho ou amarelo p/ preto) */
    PRECT(x, y, CARD_W, CARD_H, 4);
    PRECT(x, y + CARD_H - 1, CARD_W, 1, ink);
    if (slen(buf) > 1)
        draw_text_xy(x, y + 1, buf, ink, 1);
    else {
        draw_text_xy(x + 1, y + 1, buf, ink, 1);
        PRECT(x + 5, y + 1, 2, 2, ink);
    }
#else
    PRECT(x, y, CARD_W, CARD_H, C_FACE);
    border_px(x, y, CARD_W, CARD_H, ink);
    draw_text_xy(x + 1, y + 1, buf, ink, 1);
    draw_pip(suit, x + 9, y + 1, ink);
    draw_pip(suit, x + 5, y + 10, ink);
    draw_text_xy(x + CARD_W - 1 - slen(buf) * 4, y + CARD_H - 7,
                 buf, ink, 1);
#endif
}

static void draw_empty_slot(int x, int y, const char *label)
{
#ifdef SG6
    border_px(x, y, CARD_W, CARD_H, C_TXT);
    if (label[0])
        draw_text_xy(x + 2, y + 1, label, C_TXT, 1);
#else
    border_px(x, y, CARD_W, CARD_H, C_DIM);
    if (label[0])
        draw_text_xy(x + 6, y + 9, label, C_TXT, 1);
#endif
}

static int col_offset(int col)
{
    int n = tab_n[col], off;
    if (n <= 1)
        return OFF_MAX;
    off = OFF_NUM / (n - 1);
    if (off > OFF_MAX) off = OFF_MAX;
    if (off < 1) off = 1;
    return off;
}

static void draw_scene(void)
{
    char buf[40], num[10];
    int i, col, x, y, off, top;
    clear_screen();
#ifdef SG6
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " MOV ");
    num_to_str(num, moves); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
#else
    scopy(buf, "SOLITAIRE PTS ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " MOV ");
    num_to_str(num, moves); scat(buf, num);
    draw_text_xy(2, 1, buf, C_TXT, 1);
#endif
    /* fileira de cima: monte, descarte, vao, fundos */
    x = SLOT_X(0);
    if (stock_n > 0)
        draw_card_at(0, x, TOP_Y, 1);
    else
        draw_empty_slot(x, TOP_Y, waste_n > 0 ? "R" : "");
    x = SLOT_X(1);
    top = pile_top(1);
    if (top >= 0)
        draw_card_at(top, x, TOP_Y, 0);
    else
        draw_empty_slot(x, TOP_Y, "");
    for (i = 0; i < 4; i++) {
        x = SLOT_X(3 + i);
        top = pile_top(3 + i);
        if (top >= 0)
            draw_card_at(top, x, TOP_Y, 0);
        else
            draw_empty_slot(x, TOP_Y, "A");
    }
    /* colunas */
    for (col = 0; col < 7; col++) {
        x = SLOT_X(col);
        if (tab_n[col] == 0) {
            draw_empty_slot(x, TAB_Y, "K");
            continue;
        }
        off = col_offset(col);
        for (i = 0; i < tab_n[col]; i++) {
            y = TAB_Y + i * off;
            draw_card_at(tab[col * 19 + i], x, y,
                         i < tab_down[col]);
        }
    }
    /* selecao (vermelho) e cursor (claro) */
    if (sel_pile >= 0) {
        if (sel_pile <= 6) {
            x = SLOT_X(sel_pile);
            border_px(x - 1, TOP_Y - 1, CARD_W + 2, CARD_H + 2,
                      C_MARK);
        } else {
            col = sel_pile - 7;
            off = col_offset(col);
            y = TAB_Y + (tab_n[col] - sel_count) * off;
            border_px(SLOT_X(col) - 1, y - 1, CARD_W + 2,
                      CARD_H + (sel_count - 1) * off + 2, C_MARK);
        }
    }
    if (cursor <= 6) {
        x = SLOT_X(cursor);
#ifdef SG6
        PRECT(x, TOP_Y + CARD_H + 1, CARD_W, 1, C_TXT);
#else
        rect(x, TOP_Y + CARD_H + 2, CARD_W, 2, C_TXT);
#endif
    } else {
        col = cursor - 7;
        x = SLOT_X(col);
        if (tab_n[col] == 0)
            y = TAB_Y + CARD_H;
        else
            y = TAB_Y + (tab_n[col] - 1) * col_offset(col)
                + CARD_H;
#ifdef SG6
        if (y > 44) y = 44;
        PRECT(x, y, CARD_W, 1, C_TXT);
#else
        if (y > 172) y = 172;
        rect(x, y, CARD_W, 2, C_TXT);
#endif
    }
    /* rodape */
#ifdef SG6
    {
        int mx = (64 - slen(msg) * 4) / 2;
        if (mx < 0) mx = 0;
        mini_text(mx, 45, msg, C_TXT);
    }
#else
    draw_small_centered(176, msg);
    draw_small_centered(184, "Q/A/O/P ENTER D VIRA F FUNDO");
#endif
}

static void draw_title(void)
{
    int i;
    clear_screen();
    draw_line(0, "SOLITAIRE", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
#ifdef SG6
    for (i = 0; i < 5; i++)
        draw_card_at(12 - i, SLOT_X(1 + i), 15, 0);
    draw_small_centered(26, "PACIENCIA");
    draw_small_centered(34, "H AJUDA");
    draw_small_centered(42, "M OU FOGO");
#else
    for (i = 0; i < 5; i++)
        draw_card_at(12 - i, SLOT_X(1 + i), 52, 0);
    draw_small_centered(88, "PACIENCIA CLASSICA");
    draw_small_centered(100, "MONTE AS AO REI");
    draw_small_centered(124, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_line(2, "DESCE ALT COR", C_TXT);
    draw_line(3, "REI VAZIA", C_TXT);
    draw_line(4, "AS AO REI", C_TXT);
    draw_line(5, "D VIRA F FUNDO", C_TXT);
    draw_line(6, "ENTER PEGA", C_TXT);
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(2, "COLUNAS DESCE", C_TXT);
    draw_line(3, "ALTERNANDO COR", C_TXT);
    draw_line(4, "REI COLUNA VAZIA", C_TXT);
    draw_line(5, "FUNDOS AS AO REI", C_TXT);
    draw_line(6, "MESMO NAIPE", C_TXT);
    draw_line(7, "D VIRA CARTA", C_TXT);
    draw_line(8, "F MANDA FUNDO", C_TXT);
    draw_line(9, "ENTER PEGA SOLTA", C_TXT);
    draw_line(10, "C CANCELA N NOVO", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "VITORIA!", C_TXT);
    draw_line(2, "BARALHO NO FUNDO", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "MOVIMENTOS ");
    num_to_str(num, moves); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "RECICLAGENS ");
    num_to_str(num, redeals); scat(buf, num);
    draw_line(6, buf, C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

/* ---------------- partida -------------------------------------- */

static void new_game(void)
{
    int i, j, t, pos, col;
    unsigned int r;
    for (i = 0; i < 52; i++)
        deck[i] = i;
    for (i = 51; i > 0; i--) {
        r = (unsigned int)rng_next();
        r = (r << 8) | (unsigned int)rng_next();
        j = (int)(r % (unsigned int)(i + 1));
        t = deck[i]; deck[i] = deck[j]; deck[j] = t;
    }
    pos = 0;
    for (col = 0; col < 7; col++) {
        tab_n[col] = col + 1;
        tab_down[col] = col;
        for (i = 0; i <= col; i++)
            tab[col * 19 + i] = deck[pos++];
    }
    stock_n = 0;
    while (pos < 52)
        stock[stock_n++] = deck[pos++];
    waste_n = 0;
    for (i = 0; i < 4; i++)
        found_n[i] = 0;
    score = 0;
    moves = 0;
    illegal = 0;
    flips = 0;
    redeals = 0;
    won = 0;
    cursor = 0;
    sel_pile = -1;
    sel_count = 0;
    set_msg("BOA SORTE");
    game_state = 2;
    mirror_score();
    draw_scene();
}

static void start_game(void)
{
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    new_game();
}

/* ---------------- modo de jogo e partida ------------------------ */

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
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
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
    game_state = 0;
    score = 0;
    moves = 0;
    illegal = 0;
    games = 0;
    won = 0;
    flips = 0;
    redeals = 0;
    cursor = 0;
    sel_pile = -1;
    sel_count = 0;
    stock_n = 0;
    waste_n = 0;
    for (i = 0; i < 4; i++)
        found_n[i] = 0;
    for (i = 0; i < 7; i++) {
        tab_n[i] = 0;
        tab_down[i] = 0;
    }
    set_msg("");
    rng_state = 0xACE1U;
    control_joystick_mode = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);               /* SG6, CSS=0 */
#elif defined(MONO)
    z80_outp(0x80, 0x9E);               /* RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);               /* CG6, CSS=0 */
#endif
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input, prev_joy;
        static int prev_input;
        poll_input();
        input = read_input();
        prev_joy = prev_input;
        prev_input = input;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_game();
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT))
                    move_cursor(0);
                else if ((input & MOVE_RIGHT)
                         && !(prev_joy & MOVE_RIGHT))
                    move_cursor(1);
                else if ((input & MOVE_UP)
                         && !(prev_joy & MOVE_UP))
                    move_cursor(2);
                else if ((input & MOVE_DOWN)
                         && !(prev_joy & MOVE_DOWN))
                    move_cursor(3);
                else if ((input & MOVE_FIRE)
                         && !(prev_joy & MOVE_FIRE))
                    press_pile();
            } else if (ev_char == 'O')
                move_cursor(0);
            else if (ev_char == 'P')
                move_cursor(1);
            else if (ev_char == 'Q')
                move_cursor(2);
            else if (ev_char == 'A')
                move_cursor(3);
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                press_pile();
            else if (ev_char == 'D')
                draw_from_stock();
            else if (ev_char == 'F')
                auto_foundation();
            else if (ev_char == 'C') {
                sel_pile = -1;
                sel_count = 0;
                set_msg("CANCELOU");
                draw_scene();
            } else if (ev_char == 'N')
                new_game();
            else if (ev_char == 'X') {
                game_state = 0;
                draw_title();
            }
        }
        frame_wait();
    }
    return 0;
}
