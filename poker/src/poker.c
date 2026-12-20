/*
 * POKER MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do draw poker de cinco
 * cartas: aposta, cinco cartas, troca de ate tres,
 * showdown contra a banca pelas categorias classicas
 * (carta alta a royal flush, roda A-2-3-4-5 incluida),
 * lucro igual a aposta com bonus para full house/quadra
 * (dobro) e straight/royal flush (triplo) e empate
 * devolvendo a aposta.
 * RESSALVA: a busca em descricoes publicas falhou na
 * sessao de conversao, entao a edicao ZX81 e as regras
 * exatas dela NAO foram confirmadas; nada foi presumido
 * alem das regras classicas do jogo de cartas, e as
 * adaptacoes estao declaradas no README. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som de qualquer
 * original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 21 do conjunto ZX 81 - MC 1000. Motor no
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
 * Poker classico de troca (draw poker), 1 jogador contra
 * a banca: saldo inicial 100, meta 500; apostas de
 * 5/10/25/50 por mao. Cinco cartas para cada lado (as da
 * banca ocultas); o jogador marca ate 3 cartas para
 * trocar e confirma; a banca troca pela propria leitura
 * (segura par ou melhor, quatro para flush/sequencia, ou
 * as duas cartas mais altas). Showdown pelas categorias
 * classicas: carta alta, par, dois pares, trinca,
 * sequencia (a roda A-2-3-4-5 vale sequencia de 5),
 * flush, full house, quadra, straight flush e royal
 * flush, com desempate carta a carta. Vitoria paga lucro
 * igual a aposta; full house e quadra pagam o dobro do
 * lucro e straight/royal flush o triplo; empate devolve
 * a aposta. Carta: 0-51, naipe = c/13 (0 espadas, 1
 * copas, 2 ouros, 3 paus), valor = c%13+1 (1 as, 11
 * valete, 12 dama, 13 rei). */

/* estados: 0 titulo 1 ajuda 2 aposta 3 troca 4 resultado 5 fim */
int game_state;
int bankroll, bet, bet_idx, hand_no, wins, losses, illegal;
int games, score, hi_score, cursor;
int player_cards[5], bank_cards[5];
int discard[5], bank_discard[5];
int player_cat, bank_cat, player_tie[5], bank_tie[5];
int bank_hidden, exchanged, bank_exchanged;
int deck[52], deck_pos;
int last_payout, last_result, bankroll_before;
static unsigned int rng_state;

static const int bet_options[4] = {5, 10, 25, 50};
#ifdef SG6
static const char *cat_names[10] = {
    "ALTA", "PAR", "2 PARES", "TRINCA", "SEQ",
    "FLUSH", "FULL", "QUADRA", "STR FL", "ROYAL"
};
#else
static const char *cat_names[10] = {
    "CARTA ALTA", "PAR", "DOIS PARES", "TRINCA", "SEQUENCIA",
    "FLUSH", "FULL HOUSE", "QUADRA", "STR FLUSH", "ROYAL FLUSH"
};
#endif

static int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0xFFU);
}

static void shuffle_deck(void)
{
    int i, j, t;
    unsigned int r;
    for (i = 0; i < 52; i++)
        deck[i] = i;
    for (i = 51; i > 0; i--) {
        r = (unsigned int)rng_next();
        r = (r << 8) | (unsigned int)rng_next();
        j = (int)(r % (unsigned int)(i + 1));
        t = deck[i]; deck[i] = deck[j]; deck[j] = t;
    }
    deck_pos = 0;
}

static int draw_card(void)
{
    if (deck_pos >= 52)
        shuffle_deck();
    return deck[deck_pos++];
}

static int card_rank(int c)             /* 2..14, as = 14 */
{
    int r = c % 13 + 1;
    if (r == 1)
        r = 14;
    return r;
}

/* categoria 0-9 e vetor de desempate (5 valores) */
static int evaluate(int *cards, int *tie)
{
    int cnt[15];
    int i, r, suit, flush, distinct, mn, mx, straight, high;
    int pairs, trips, quads, pos, want;
    for (r = 0; r < 15; r++)
        cnt[r] = 0;
    suit = cards[0] / 13;
    flush = 1;
    for (i = 0; i < 5; i++) {
        cnt[card_rank(cards[i])]++;
        if (cards[i] / 13 != suit)
            flush = 0;
    }
    distinct = 0; mn = 15; mx = 0;
    for (r = 2; r <= 14; r++)
        if (cnt[r]) {
            distinct++;
            if (r < mn) mn = r;
            if (r > mx) mx = r;
        }
    straight = 0; high = 0;
    if (distinct == 5 && mx - mn == 4) {
        straight = 1;
        high = mx;
    }
    if (cnt[14] && cnt[5] && cnt[4] && cnt[3] && cnt[2]) {
        straight = 1;
        high = 5;                       /* roda */
    }
    pairs = 0; trips = 0; quads = 0;
    for (r = 2; r <= 14; r++) {
        if (cnt[r] == 2) pairs++;
        if (cnt[r] == 3) trips++;
        if (cnt[r] == 4) quads++;
    }
    if (straight) {
        tie[0] = high;
        for (i = 1; i < 5; i++)
            tie[i] = 0;
    } else {
        pos = 0;
        for (want = 4; want >= 1; want--)
            for (r = 14; r >= 2; r--)
                if (cnt[r] == want)
                    for (i = 0; i < want; i++)
                        tie[pos++] = r;
    }
    if (straight && flush)
        return high == 14 ? 9 : 8;
    if (quads) return 7;
    if (trips && pairs) return 6;
    if (flush) return 5;
    if (straight) return 4;
    if (trips) return 3;
    if (pairs == 2) return 2;
    if (pairs == 1) return 1;
    return 0;
}

static int compare_hands(void)          /* >0 jogador, <0 banca */
{
    int i;
    if (player_cat != bank_cat)
        return player_cat - bank_cat;
    for (i = 0; i < 5; i++)
        if (player_tie[i] != bank_tie[i])
            return player_tie[i] - bank_tie[i];
    return 0;
}

static void refresh_cats(void)
{
    player_cat = evaluate(player_cards, player_tie);
    bank_cat = evaluate(bank_cards, bank_tie);
}

static int count_marks(int *marks)
{
    int i, n = 0;
    for (i = 0; i < 5; i++)
        if (marks[i])
            n++;
    return n;
}

/* leitura da banca: o que ela troca */
static void bank_choose_discards(void)
{
    int i, j, r, cat, tie[5], cnt[15], suit_cnt[4];
    int kept;
    for (i = 0; i < 5; i++)
        bank_discard[i] = 0;
    cat = evaluate(bank_cards, tie);
    if (cat >= 4 || cat == 2)
        return;                         /* mao feita: segura */
    if (cat == 1 || cat == 3) {
        for (r = 0; r < 15; r++)
            cnt[r] = 0;
        for (i = 0; i < 5; i++)
            cnt[card_rank(bank_cards[i])]++;
        for (i = 0; i < 5; i++)
            if (cnt[card_rank(bank_cards[i])] == 1)
                bank_discard[i] = 1;
        return;
    }
    /* carta alta: quatro para flush? */
    for (i = 0; i < 4; i++)
        suit_cnt[i] = 0;
    for (i = 0; i < 5; i++)
        suit_cnt[bank_cards[i] / 13]++;
    for (i = 0; i < 5; i++)
        if (suit_cnt[bank_cards[i] / 13] == 1) {
            for (j = 0; j < 4; j++)
                if (suit_cnt[j] == 4)
                    bank_discard[i] = 1;
        }
    if (count_marks(bank_discard) == 1)
        return;
    for (i = 0; i < 5; i++)
        bank_discard[i] = 0;
    /* quatro para sequencia? (descarta uma e ve as 4) */
    for (i = 0; i < 5; i++) {
        int seen[15], distinct, mn, mx, wheel;
        for (r = 0; r < 15; r++)
            seen[r] = 0;
        distinct = 0; mn = 15; mx = 0; wheel = 1;
        for (j = 0; j < 5; j++) {
            if (j == i)
                continue;
            r = card_rank(bank_cards[j]);
            if (!seen[r]) {
                seen[r] = 1;
                distinct++;
            }
            if (r < mn) mn = r;
            if (r > mx) mx = r;
            if (r != 14 && r > 5)
                wheel = 0;
        }
        if (distinct == 4 && (mx - mn <= 4 || wheel)) {
            bank_discard[i] = 1;
            return;
        }
    }
    /* segura as duas mais altas, troca tres */
    kept = 0;
    for (i = 0; i < 5; i++)
        bank_discard[i] = 1;
    for (r = 14; r >= 2 && kept < 2; r--)
        for (i = 0; i < 5 && kept < 2; i++)
            if (card_rank(bank_cards[i]) == r) {
                bank_discard[i] = 0;
                kept++;
            }
}

static void mirror_score(void)
{
    int v = bankroll;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 = (unsigned char)hand_no;
    score = bankroll;
    if (bankroll > hi_score)
        hi_score = bankroll;
}

/* ---------------- desenho -------------------------------------- */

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

#ifndef SG6
static void txt_at(int x, int y, const char *s, unsigned char c)
{
    draw_text_xy(x, y, s, c, 1);
}

/* carta de 18x28; oculta = verso xadrez */
static void draw_card_xy(int c, int x, int y, int hidden)
{
    char buf[4];
    int suit, i, j;
    unsigned char ink;
    rect(x, y, 18, 28, C_FACE);
    suit = c / 13;
#ifdef MONO
    ink = C_PIP;
#else
    ink = (suit == 1 || suit == 2) ? C_PIP : C_DIM;
#endif
    rect(x, y, 18, 1, ink);
    rect(x, y + 27, 18, 1, ink);
    rect(x, y, 1, 28, ink);
    rect(x + 17, y, 1, 28, ink);
    if (hidden) {
        for (j = 0; j < 7; j++)
            for (i = 0; i < 4; i++)
                if ((i + j) % 2 == 0)
                    rect(x + 2 + i * 4, y + 2 + j * 4, 3, 3,
                         C_DIM);
        return;
    }
    rank_str(buf, c);
    txt_at(x + 2, y + 2, buf, ink);
    txt_at(x + 18 - 2 - slen(buf) * 4, y + 21, buf, ink);
    /* naipe desenhado no centro */
    if (suit == 2) {                    /* ouros: losango */
        rect(x + 8, y + 10, 2, 2, ink);
        rect(x + 6, y + 12, 6, 2, ink);
        rect(x + 8, y + 14, 2, 2, ink);
    } else if (suit == 1) {             /* copas */
        rect(x + 5, y + 10, 3, 3, ink);
        rect(x + 10, y + 10, 3, 3, ink);
        rect(x + 6, y + 13, 6, 2, ink);
        rect(x + 8, y + 15, 2, 2, ink);
    } else if (suit == 0) {             /* espadas */
        rect(x + 8, y + 9, 2, 2, ink);
        rect(x + 6, y + 11, 6, 3, ink);
        rect(x + 8, y + 14, 2, 3, ink);
    } else {                            /* paus */
        rect(x + 8, y + 9, 3, 3, ink);
        rect(x + 5, y + 12, 3, 3, ink);
        rect(x + 10, y + 12, 3, 3, ink);
        rect(x + 8, y + 15, 2, 2, ink);
    }
}

static void draw_hand_row(int *cards, int y, int hide_all)
{
    int i;
    for (i = 0; i < 5; i++)
        draw_card_xy(cards[i], 4 + i * 24, y, hide_all);
}

static void draw_scene(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    refresh_cats();
    scopy(buf, "SALDO ");
    num_to_str(num, bankroll); scat(buf, num);
    scat(buf, " MAO ");
    num_to_str(num, hand_no); scat(buf, num);
    scat(buf, " APOSTA ");
    num_to_str(num, bet); scat(buf, num);
    txt_at(2, 2, buf, C_TXT);
    if (game_state == 2) {
        draw_line(2, "SUA APOSTA", C_TXT);
        scopy(buf, "$ ");
        num_to_str(num, bet); scat(buf, num);
        draw_line(4, buf, C_TXT);
        rect(24, 96, 16, 16, C_MARK);
        rect(56, 92, 16, 16, C_TXT);
        rect(88, 96, 16, 16, C_MARK);
        draw_small_centered(128, "O/P MUDA ENTER DA AS CARTAS");
        draw_small_centered(140, "META 500 Q ENCERRA");
        return;
    }
    scopy(buf, "BANCA ");
    if (bank_hidden)
        scat(buf, "?");
    else
        scat(buf, cat_names[bank_cat]);
    txt_at(2, 13, buf, C_TXT);
    draw_hand_row(bank_cards, 22, bank_hidden);
    scopy(buf, "VOCE ");
    scat(buf, cat_names[player_cat]);
    txt_at(2, 72, buf, C_TXT);
    draw_hand_row(player_cards, 82, 0);
    for (i = 0; i < 5; i++) {
        num_to_str(num, i + 1);
        txt_at(11 + i * 24, 113, num, C_TXT);
        if (discard[i])
            rect(4 + i * 24, 111, 18, 2, C_MARK);
    }
    if (game_state == 3) {
        draw_small_centered(126, "1-5 MARCA TROCA (MAX 3)");
        draw_small_centered(138, "ENTER TROCA");
        if (cursor < 5)
            rect(4 + cursor * 24, 121, 18, 2, C_TXT);
        else
            rect(44, 146, 40, 2, C_TXT);
    } else if (game_state == 4) {
        if (last_payout > 0)
            scopy(buf, "GANHOU +");
        else if (last_payout < 0)
            scopy(buf, "PERDEU ");
        else
            scopy(buf, "EMPATE ");
        num_to_str(num, last_payout > 0 ? last_payout
                                        : -last_payout);
        scat(buf, num);
        draw_small_centered(126, buf);
        draw_small_centered(140, "ENTER PROXIMA MAO Q ENCERRA");
    }
}
#else /* SG6: cartas e HUD em blocos, fonte mini 3x3 */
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

static void draw_card_sg(int c, int x, int y, int hidden, int hgt)
{
    char buf[4];
    int suit;
    unsigned char ink;
    rect_el(x, y, 9, hgt, C_FACE);
    if (hidden) {
        rect_el(x + 2, y + 1, 5, hgt - 2, C_DIM);
        return;
    }
    suit = c / 13;
    ink = (suit == 1 || suit == 2) ? C_PIP : 4;
    rank_str(buf, c);
    draw_text_xy(x + 1, y + 1, buf, ink, 1);
    if (hgt >= 10)
        rect_el(x + 4, y + 8, 2, 2, ink);
}

static void draw_scene(void)
{
    char buf[24], num[10];
    int i;
    clear_screen();
    refresh_cats();
    num_to_str(buf, bankroll);
    scat(buf, " M");
    num_to_str(num, hand_no); scat(buf, num);
    scat(buf, " A");
    num_to_str(num, bet); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    if (game_state == 2) {
        draw_line(1, "APOSTA", C_TXT);
        scopy(buf, "$ ");
        num_to_str(num, bet); scat(buf, num);
        draw_line(3, buf, C_TXT);
        draw_small_centered(36, "O/P ENTER");
        return;
    }
    scopy(buf, "BANCA ");
    if (!bank_hidden)
        scat(buf, cat_names[bank_cat]);
    mini_text(1, 4, buf, C_TXT);
    for (i = 0; i < 5; i++)
        draw_card_sg(bank_cards[i], 4 + i * 12, 8,
                     bank_hidden, 9);
    scopy(buf, "VOCE ");
    scat(buf, cat_names[player_cat]);
    mini_text(1, 19, buf, C_TXT);
    for (i = 0; i < 5; i++) {
        draw_card_sg(player_cards[i], 4 + i * 12, 23, 0, 13);
        if (discard[i])
            rect_el(4 + i * 12, 37, 9, 2, C_MARK);
    }
    if (game_state == 3) {
        mini_text(14, 43, "1 5 TROCA", C_TXT);
        if (cursor < 5)
            rect_el(4 + cursor * 12, 40, 9, 1, C_TXT);
        else
            rect_el(40, 41, 16, 1, C_TXT);
    } else if (game_state == 4) {
        scopy(buf, last_payout > 0 ? "MAIS "
                   : last_payout < 0 ? "MENOS " : "EMPATE ");
        num_to_str(num, last_payout > 0 ? last_payout
                                        : -last_payout);
        scat(buf, num);
        mini_text(20, 43, buf, C_TXT);
    }
}
#endif

static void draw_title(void)
{
    int i;
    clear_screen();
    draw_line(0, "POKER", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
#ifdef SG6
    for (i = 0; i < 5; i++)
        draw_card_sg(i == 4 ? 0 : 9 + i, 4 + i * 12, 14, 0, 13);
    draw_small_centered(30, "H AJUDA");
    draw_small_centered(38, "M OU FOGO");
#else
    for (i = 0; i < 5; i++)
        draw_card_xy(i == 4 ? 0 : 9 + i, 4 + i * 24, 52, 0);
    draw_small_centered(96, "DRAW POKER 5 CARTAS");
    draw_small_centered(108, "SALDO 100 META 500");
    draw_small_centered(132, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "TROQUE ATE 3", C_TXT);
    draw_line(3, "PAR A ROYAL", C_TXT);
    draw_line(4, "FULL PAGA DOBRO", C_TXT);
    draw_line(5, "STR FLUSH TRIPLO", C_TXT);
    draw_line(6, "EMPATE DEVOLVE", C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(7, "1-5 MARCA", C_TXT);
    draw_line(8, "ENTER TROCA", C_TXT);
    draw_line(9, "O/P APOSTA", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (bankroll >= 500)
        draw_line(2, "META BATIDA!", C_TXT);
    else if (bankroll < 5)
        draw_line(2, "SEM SALDO", C_TXT);
    else
        draw_line(2, "SESSAO ENCERRADA", C_TXT);
    scopy(buf, "SALDO ");
    num_to_str(num, bankroll); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "MAOS ");
    num_to_str(num, hand_no); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "VENCEU ");
    num_to_str(num, wins); scat(buf, num);
    draw_line(6, buf, C_TXT);
    scopy(buf, "PERDEU ");
    num_to_str(num, losses); scat(buf, num);
    draw_line(7, buf, C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

/* ---------------- fluxo da partida ------------------------------ */

static void new_bet_round(void)
{
    int i;
    hand_no++;
    cursor = 0;
    bank_hidden = 1;
    exchanged = 0;
    bank_exchanged = 0;
    for (i = 0; i < 5; i++) {
        discard[i] = 0;
        bank_discard[i] = 0;
    }
    while (bet_idx > 0 && bet_options[bet_idx] > bankroll)
        bet_idx--;
    bet = bet_options[bet_idx];
    shuffle_deck();
    game_state = 2;
    mirror_score();
    draw_scene();
}

static void start_game(void)
{
    bankroll = 100;
    bet_idx = 1;
    bet = 10;
    hand_no = 0;
    wins = 0;
    losses = 0;
    illegal = 0;
    last_payout = 0;
    last_result = 0;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    new_bet_round();
}

static void deal(void)
{
    int i;
    bankroll_before = bankroll;
    bankroll -= bet;
    for (i = 0; i < 5; i++) {
        player_cards[i] = draw_card();
        bank_cards[i] = draw_card();
        discard[i] = 0;
        bank_discard[i] = 0;
    }
    bank_hidden = 1;
    cursor = 0;
    refresh_cats();
    mirror_score();
    game_state = 3;
    draw_scene();
    sfx_enc();
}

static void toggle_discard(int i)
{
    cursor = i;
    if (discard[i]) {
        discard[i] = 0;
    } else if (count_marks(discard) >= 3) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    } else {
        discard[i] = 1;
    }
    draw_scene();
    sfx_ok();
}

static void exchange_and_settle(void)
{
    int i, cmp, credit;
    exchanged = 0;
    for (i = 0; i < 5; i++)
        if (discard[i]) {
            player_cards[i] = draw_card();
            exchanged++;
        }
    bank_choose_discards();
    bank_exchanged = 0;
    for (i = 0; i < 5; i++)
        if (bank_discard[i]) {
            bank_cards[i] = draw_card();
            bank_exchanged++;
        }
    bank_hidden = 0;
    refresh_cats();
    cmp = compare_hands();
    credit = 0;
    if (cmp > 0) {
        int mult = 1;
        if (player_cat >= 8)
            mult = 3;
        else if (player_cat >= 6)
            mult = 2;
        credit = bet + bet * mult;
        last_result = mult;
        wins++;
    } else if (cmp < 0) {
        last_result = -1;
        losses++;
    } else {
        credit = bet;                   /* empate devolve */
        last_result = 0;
    }
    bankroll += credit;
    last_payout = bankroll - bankroll_before;
    mirror_score();
    game_state = 4;
    draw_scene();
    if (last_payout > 0)
        sfx_fanfare();
    else if (last_payout < 0)
        sfx_doom();
    else
        sfx_ok();
}

static void change_bet(int delta)
{
    int idx = bet_idx + delta;
    if (idx < 0) idx = 0;
    if (idx > 3) idx = 3;
    while (idx > 0 && bet_options[idx] > bankroll)
        idx--;
    bet_idx = idx;
    bet = bet_options[bet_idx];
    draw_scene();
    sfx_ok();
}

static void next_round_or_end(void)
{
    if (bankroll >= 500 || bankroll < 5) {
        games++;
        game_state = 5;
        mirror_score();
        draw_end();
        if (bankroll >= 500)
            sfx_fanfare();
        else
            sfx_doom();
    } else
        new_bet_round();
}

static void end_session(void)
{
    games++;
    game_state = 5;
    mirror_score();
    draw_end();
    sfx_ok();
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
    bankroll = 100;
    bet = 10;
    bet_idx = 1;
    hand_no = 0;
    wins = 0;
    losses = 0;
    illegal = 0;
    games = 0;
    score = 0;
    hi_score = 0;
    cursor = 0;
    bank_hidden = 1;
    exchanged = 0;
    bank_exchanged = 0;
    player_cat = 0;
    bank_cat = 0;
    deck_pos = 0;
    last_payout = 0;
    last_result = 0;
    bankroll_before = 100;
    rng_state = 0xACE1U;
    for (i = 0; i < 5; i++) {
        player_cards[i] = i;
        bank_cards[i] = i + 13;
        discard[i] = 0;
        bank_discard[i] = 0;
        player_tie[i] = 0;
        bank_tie[i] = 0;
    }
    for (i = 0; i < 52; i++)
        deck[i] = i;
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
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT))
                    change_bet(-1);
                else if ((input & MOVE_RIGHT)
                         && !(prev_joy & MOVE_RIGHT))
                    change_bet(1);
                else if ((input & MOVE_FIRE)
                         && !(prev_joy & MOVE_FIRE))
                    deal();
            } else if (ev_char == 'O')
                change_bet(-1);
            else if (ev_char == 'P')
                change_bet(1);
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                deal();
            else if (ev_char == 'Q')
                end_session();
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    cursor = (cursor + 5) % 6;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    cursor = (cursor + 1) % 6;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE)) {
                    if (cursor < 5)
                        toggle_discard(cursor);
                    else
                        exchange_and_settle();
                }
            } else if (ev_char >= '1' && ev_char <= '5')
                toggle_discard(ev_char - '1');
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                exchange_and_settle();
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    next_round_or_end();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                next_round_or_end();
            else if (ev_char == 'Q')
                end_session();
        }
        frame_wait();
    }
    return 0;
}
