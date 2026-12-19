/*
 * BREAKOUT ZX81 MC-1000 - conversao para o CCE MC-1000
 * ---------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Breakout
 * para Sinclair ZX81 (J.K. Greye Software, 1981; outras
 * edicoes ZX81 da CDS e da Macronics, 1981-82). A regra
 * distintiva descrita para a versao ZX81 e mantida: a
 * parede e feita de tijolos "libra" - o primeiro acerto
 * transforma o tijolo em "dolar" e o segundo o remove -,
 * com dez bolas e o objetivo de limpar a parede inteira
 * somando o maximo de dinheiro. Nenhuma ROM foi baixada
 * e nenhum codigo, desenho ou som do original foi
 * copiado; desenhos, padroes de parede e sons sao
 * originais, feitos para o hardware do MC-1000.
 * Adaptacoes declaradas no README (escolha de 1/3/5
 * paredes e de velocidade, bonus de parede limpa).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 15 do conjunto ZX 81 - MC 1000. Nota de
 * catalogo: nao houve The Hobbit para ZX81 (o jogo da
 * Melbourne House/Beam, 1982, saiu para ZX Spectrum
 * 48K e outras maquinas, nao para o ZX81); o classico
 * ZX81 confirmado desta sequencia e o Breakout.
 * Motor no padrao das sequencias 01-14: modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
 * Sem soma de comparacoes booleanas (sccz80 miscompila).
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
#define C_WALL    0
#define C_PADDLE  1
#define C_BALL    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PADDLE  0
#define C_BALL    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PADDLE  1
#define C_BALL    3
#define BG_BYTE   0xAA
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
    ld      (hl), 0xAA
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
 * Breakout do ZX81: raquete embaixo, bola rebatendo numa
 * parede de 7x5 tijolos. Cada tijolo nasce "libra" (2):
 * o 1o acerto vira "dolar" (1, +5) e o 2o remove (+10).
 * Dez bolas; limpar a parede vale bonus de 1000. A
 * partida e limpar 1, 3 ou 5 paredes (padroes distintos,
 * raquete encolhendo e bola acelerando a cada parede e
 * a cada 10 acertos). Sete angulos de rebatida conforme
 * o ponto da raquete, com efeito do movimento dela.
 * Coordenadas logicas 128x192 nas tres versoes (a RG6
 * dobra cada pixel logico; a SG6 mapeia 2x4 logicos por
 * elemento). Velocidades em dezesseis avos de pixel por
 * quadro (~30 fps), fisica em 4 subpassos por quadro
 * para a bola nao atravessar tijolo nem raquete. */

#define COLS 7
#define ROWS 5
#define BRICK_X0 8
#define BRICK_Y0 22
#define BRICK_W 15
#define BRICK_H 8
#define PADDLE_Y 176
#define FIELD_L 7
#define FIELD_R 118
#define FIELD_T 17

int game_state;                 /* 0 titulo 1 ajuda 2 jogo
                                   3 fim 4 parede limpa */
int walls_total, wall_no;       /* paredes da partida/atual */
int speed_sel;                  /* 0 lenta 1 normal 2 rapida */
int score, hi_score, balls, games, winner;
int bricks[COLS * ROWS];        /* 0 vazio 1 dolar 2 libra */
int bricks_left, bricks_hit;
int paddle_x, paddle_w, paddle_dir;
int ball_x, ball_y, ball_vx, ball_vy, ball_stuck, paused;
static int ball_x16, ball_y16;
static int sfx_timer, serve_dir;

static const unsigned char row_color[ROWS] = {
#if defined(SG6)
    3, 1, 0, 2, 3
#elif defined(MONO)
    0, 0, 0, 0, 0
#else
    3, 1, 0, 3, 1
#endif
};

static int vy_mag(void)
{
    int base = speed_sel == 0 ? 36 : speed_sel == 1 ? 48 : 64;
    int tier = bricks_hit / 10;
    if (tier > 4)
        tier = 4;
    return base + tier * 4 + (wall_no - 1) * 4;
}

static void mirror_score(void)
{
    int v = score;
    if (v > 255)
        v = 255;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}

/* som curto nao bloqueante no canal 0 */
static void blip(int period, int frames)
{
    ay_tone(0, period, 10);
    sfx_timer = frames;
}

static void draw_brick(int c, int r)
{
    int x = BRICK_X0 + c * 16;
    int y = BRICK_Y0 + r * 10;
    int st = bricks[r * COLS + c];
    unsigned char col = row_color[r];
    rect(x, y, BRICK_W, BRICK_H, C_BG);
    if (st == 0)
        return;
#ifdef SG6
    if (st == 2)
        rect(x, y, BRICK_W, BRICK_H, col);
    else {
        rect(x, y + 3, BRICK_W, 2, col);
        rect(x + 6, y, 3, BRICK_H, col);
    }
#else
    if (st == 2) {
        rect(x, y, BRICK_W, BRICK_H, col);
        /* libra desenhada a mao: haste, curva e traco */
        rect(x + 7, y + 1, 1, 5, C_BG);
        rect(x + 5, y + 1, 4, 1, C_BG);
        rect(x + 5, y + 3, 4, 1, C_BG);
        rect(x + 5, y + 5, 5, 1, C_BG);
    } else {
        rect(x, y, BRICK_W, 1, col);
        rect(x, y + BRICK_H - 1, BRICK_W, 1, col);
        rect(x, y, 1, BRICK_H, col);
        rect(x + BRICK_W - 1, y, 1, BRICK_H, col);
        draw_text_xy(x + 6, y + 1, "$", C_TXT, 1);
    }
#endif
}

static void draw_paddle(int erase)
{
    rect(paddle_x, PADDLE_Y, paddle_w, 4,
         erase ? C_BG : C_PADDLE);
#ifndef SG6
    if (!erase)
        rect(paddle_x + 2, PADDLE_Y, paddle_w - 4, 1, C_BG);
#endif
}

static void draw_ball(int erase)
{
    rect(ball_x, ball_y, 3, 3, erase ? C_BG : C_BALL);
}


#ifdef SG6
/* fonte mini 3x3 (desenho proprio do conjunto), p/ HUD SG6 */
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *t, unsigned char c)
{
    int r, col;
    for (; *t; t++) {
        const unsigned char *g = 0;
        if (*t >= 'A' && *t <= 'Z') g = mini[*t - 'A'];
        if (*t >= '0' && *t <= '9') g = mini[26 + *t - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void draw_pause(void)
{
#ifdef SG6
    mini_text(22, 24, "PAUSA", C_TXT);
#else
    draw_text_xy(54, 100, "PAUSA", C_TXT, 1);
#endif
}

static void draw_hud(void)
{
    char buf[40], num[10];
    rect(0, 0, 128, 13, C_BG);
#ifdef SG6
    scopy(buf, "");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " B");
    num_to_str(num, balls); scat(buf, num);
    scat(buf, " P");
    num_to_str(num, wall_no); scat(buf, num);
    scat(buf, " ");
    num_to_str(num, walls_total); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
#else
    scopy(buf, "$");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(4, 3, buf, C_TXT, 1);
    scopy(buf, "BOLAS ");
    num_to_str(num, balls); scat(buf, num);
    scat(buf, " MURO ");
    num_to_str(num, wall_no); scat(buf, num);
    scat(buf, "/");
    num_to_str(num, walls_total); scat(buf, num);
    draw_text_xy(128 - slen(buf) * 4 - 4, 3, buf, C_TXT, 1);
#endif
}

static void draw_field(void)
{
    int c, r;
    clear_screen();
    draw_hud();
    rect(4, 14, 3, 178, C_WALL);
    rect(121, 14, 3, 178, C_WALL);
    rect(4, 14, 120, 3, C_WALL);
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            draw_brick(c, r);
    draw_paddle(0);
    draw_ball(0);
}

static int pattern_present(int pat, int c, int r)
{
    if (pat == 0)
        return 1;
    if (pat == 1)                       /* xadrez com base */
        return ((r + c) & 1) == 0 || r == ROWS - 1;
    if (pat == 2) {                     /* piramide */
        int half = r;
        if (r > 3)
            half = 3;
        return c >= 3 - half && c <= 3 + half;
    }
    if (pat == 3)                       /* colunas */
        return (c & 1) == 0 || r == 0 || r == ROWS - 1;
    /* fortaleza: moldura e cruz */
    return r == 0 || r == ROWS - 1 || c == 0 || c == COLS - 1
        || c == 3 || r == 2;
}

static void serve(void)
{
    ball_stuck = 1;
    ball_x = paddle_x + paddle_w / 2 - 1;
    ball_y = PADDLE_Y - 3;
    ball_x16 = ball_x * 16;
    ball_y16 = ball_y * 16;
    serve_dir = -serve_dir;
    ball_vx = serve_dir * vy_mag() / 2;
    ball_vy = -vy_mag();
}

static void setup_wall(void)
{
    int c, r, pat = (wall_no - 1) % 5;
    bricks_left = 0;
    bricks_hit = 0;
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++) {
            int on = pattern_present(pat, c, r);
            bricks[r * COLS + c] = on ? 2 : 0;
            if (on)
                bricks_left++;
        }
    paddle_w = 22 - (wall_no - 1) * 2;
    if (paddle_w < 16)
        paddle_w = 16;
    if (speed_sel == 0)
        paddle_w += 2;
    paddle_x = 64 - paddle_w / 2;
    paddle_dir = 0;
    paused = 0;
    serve();
    draw_field();
}

static void end_game(int won)
{
    winner = won;
    games++;
    if (score > hi_score)
        hi_score = score;
    game_state = 3;
    mirror_score();
    clear_screen();
    draw_line(0, won ? "PAREDE LIMPA!" : "FIM DE JOGO", C_TXT);
    draw_line(1, won ? "VOCE VENCEU" : "SEM BOLAS", C_TXT);
    {
        char buf[40], num[10];
        scopy(buf, "DINHEIRO $");
        num_to_str(num, score); scat(buf, num);
        draw_line(3, buf, C_TXT);
        scopy(buf, "RECORDE $");
        num_to_str(num, hi_score); scat(buf, num);
        draw_line(4, buf, C_TXT);
        scopy(buf, "PAREDES ");
        num_to_str(num, won ? walls_total : wall_no - 1);
        scat(buf, num);
        scat(buf, "/");
        num_to_str(num, walls_total); scat(buf, num);
        draw_line(5, buf, C_TXT);
    }
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
    if (won)
        sfx_fanfare();
    else
        sfx_doom();
}

static void setup_game(void)
{
    score = 0;
    balls = 10;
    wall_no = 1;
    winner = -1;
    serve_dir = 1;
    game_state = 2;
    mirror_score();
    setup_wall();
    sfx_enc();
}

static const char *speed_name(void)
{
    return speed_sel == 0 ? "LENTA" :
           speed_sel == 1 ? "NORMAL" : "RAPIDA";
}

static void draw_title(void)
{
    char buf[40], num[10];
    int c, r;
    clear_screen();
    draw_line(0, "BREAKOUT", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
    /* parede de enfeite: libra em cima, dolar embaixo */
    for (r = 0; r < 2; r++)
        for (c = 0; c < COLS; c++) {
            bricks[(r + 3) * COLS + c] = r == 0 ? 2 : 1;
            draw_brick(c, r + 3);
        }
    scopy(buf, "PAREDES ");
    num_to_str(num, walls_total); scat(buf, num);
    scat(buf, " ");
    scat(buf, speed_name());
    draw_line(5, buf, C_TXT);
    draw_line(6, "1-3 PAREDE V VEL", C_TXT);
    draw_line(7, "M/FOGO COMECA H", C_TXT);
#ifndef SG6
    draw_text_xy(16, 184, "O/P MOVE A RAQUETE", C_TXT, 1);
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "TIJOLO LIBRA +5", C_TXT);
    draw_line(2, "VIRA DOLAR +10", C_TXT);
    draw_line(3, "2 ACERTOS REMOVE", C_TXT);
    draw_line(4, "10 BOLAS PAREDE", C_TXT);
    draw_line(5, "LIMPA BONUS 1000", C_TXT);
    draw_line(6, "O/P MOVE T SAI", C_TXT);
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
}

static void draw_wall_clear(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "PAREDE LIMPA!", C_TXT);
    scopy(buf, "BONUS $1000");
    draw_line(2, buf, C_TXT);
    scopy(buf, "DINHEIRO $");
    num_to_str(num, score); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "BOLAS ");
    num_to_str(num, balls); scat(buf, num);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M/FOGO PROXIMA", C_TXT);
    sfx_fanfare();
}

static void hit_brick(int c, int r)
{
    int idx = r * COLS + c;
    bricks_hit++;
    if (bricks[idx] == 2) {
        bricks[idx] = 1;
        score += 5;
        blip(256, 2);
    } else {
        bricks[idx] = 0;
        bricks_left--;
        score += 10;
        blip(170, 2);
    }
    draw_brick(c, r);
    draw_hud();
    mirror_score();
    if (bricks_left == 0) {
        score += 1000;
        mirror_score();
        if (wall_no >= walls_total)
            end_game(1);
        else {
            game_state = 4;
            draw_wall_clear();
        }
    }
}

static void lose_ball(void)
{
    balls--;
    draw_hud();
    if (balls <= 0) {
        end_game(0);
        return;
    }
    blip(764, 6);
    serve();
    draw_paddle(0);
    draw_ball(0);
}

/* um quadro de fisica: raquete pelo input, bola em
 * 4 subpassos com colisoes */
static void play_frame(int input)
{
    int step, old_px = paddle_x;
    paddle_dir = 0;
    if (input & MOVE_LEFT)
        paddle_dir = -1;
    if (input & MOVE_RIGHT)
        paddle_dir = 1;
    if (paddle_dir != 0) {
        draw_paddle(1);
        if (ball_stuck)
            draw_ball(1);
        paddle_x += paddle_dir * 5;
        if (paddle_x < FIELD_L)
            paddle_x = FIELD_L;
        if (paddle_x > FIELD_R - paddle_w + 3)
            paddle_x = FIELD_R - paddle_w + 3;
        draw_paddle(0);
    }
    if (ball_stuck) {
        ball_x = paddle_x + paddle_w / 2 - 1;
        ball_y = PADDLE_Y - 3;
        ball_x16 = ball_x * 16;
        ball_y16 = ball_y * 16;
        draw_ball(0);
        return;
    }
    (void)old_px;
    draw_ball(1);
    for (step = 0; step < 4; step++) {
        int prev_cx, prev_cy, cx, cy;
        if (game_state != 2)
            return;
        prev_cx = ball_x + 1;
        prev_cy = ball_y + 1;
        ball_x16 += ball_vx / 4;
        ball_y16 += ball_vy / 4;
        ball_x = ball_x16 / 16;
        ball_y = ball_y16 / 16;
        if (ball_x < FIELD_L) {
            ball_x = FIELD_L;
            ball_x16 = ball_x * 16;
            if (ball_vx < 0)
                ball_vx = -ball_vx;
            blip(384, 1);
        }
        if (ball_x > FIELD_R) {
            ball_x = FIELD_R;
            ball_x16 = ball_x * 16;
            if (ball_vx > 0)
                ball_vx = -ball_vx;
            blip(384, 1);
        }
        if (ball_y < FIELD_T) {
            ball_y = FIELD_T;
            ball_y16 = ball_y * 16;
            if (ball_vy < 0)
                ball_vy = -ball_vy;
            blip(384, 1);
        }
        cx = ball_x + 1;
        cy = ball_y + 1;
        /* tijolo sob o centro da bola */
        if (cy >= BRICK_Y0 && cy < BRICK_Y0 + ROWS * 10
            && cx >= BRICK_X0 && cx < BRICK_X0 + COLS * 16) {
            int c = (cx - BRICK_X0) / 16;
            int r = (cy - BRICK_Y0) / 10;
            int in_x = (cx - BRICK_X0) % 16 < BRICK_W;
            int in_y = (cy - BRICK_Y0) % 10 < BRICK_H;
            if (in_x && in_y && bricks[r * COLS + c] != 0) {
                int top = BRICK_Y0 + r * 10;
                int left = BRICK_X0 + c * 16;
                if (prev_cy < top || prev_cy >= top + BRICK_H) {
                    ball_vy = -ball_vy;
                    ball_y = ball_vy > 0 ? top + BRICK_H
                                         : top - 3;
                    ball_y16 = ball_y * 16;
                } else if (prev_cx < left
                           || prev_cx >= left + BRICK_W) {
                    ball_vx = -ball_vx;
                    ball_x = ball_vx > 0 ? left + BRICK_W
                                         : left - 3;
                    ball_x16 = ball_x * 16;
                } else {
                    ball_vy = -ball_vy;
                }
                hit_brick(c, r);
                if (game_state != 2)
                    return;
                continue;
            }
        }
        /* raquete: sete angulos + efeito */
        if (ball_vy > 0 && ball_y + 3 >= PADDLE_Y
            && ball_y < PADDLE_Y + 4
            && cx >= paddle_x - 1
            && cx <= paddle_x + paddle_w) {
            static const int zone_vx[7] =
                { -56, -40, -20, 0, 20, 40, 56 };
            int zone = (cx - paddle_x) * 7 / paddle_w;
            if (zone < 0)
                zone = 0;
            if (zone > 6)
                zone = 6;
            ball_vy = -vy_mag();
            ball_vx = zone_vx[zone] * vy_mag() / 48;
            ball_vx += paddle_dir * 8;
            if (ball_vx > 72)
                ball_vx = 72;
            if (ball_vx < -72)
                ball_vx = -72;
            ball_y = PADDLE_Y - 3;
            ball_y16 = ball_y * 16;
            blip(512, 1);
        }
        if (ball_y > 188) {
            lose_ball();
            return;
        }
    }
    draw_ball(0);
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
    walls_total = 3;
    wall_no = 1;
    speed_sel = 1;
    score = 0;
    hi_score = 0;
    balls = 10;
    games = 0;
    winner = -1;
    bricks_left = 0;
    bricks_hit = 0;
    paddle_x = 53;
    paddle_w = 22;
    paddle_dir = 0;
    ball_x = 63;
    ball_y = PADDLE_Y - 3;
    ball_vx = 0;
    ball_vy = 0;
    ball_stuck = 1;
    paused = 0;
    ball_x16 = ball_x * 16;
    ball_y16 = ball_y * 16;
    sfx_timer = 0;
    serve_dir = 1;
    for (i = 0; i < COLS * ROWS; i++)
        bricks[i] = 0;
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
        int input;
        static int prev_input;
        poll_input();
        input = read_input();
        if (sfx_timer > 0 && --sfx_timer == 0)
            ay_tone(0, 0, 0);
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char >= '1' && ev_char <= '3') {
                walls_total = ev_char == '1' ? 1 :
                              ev_char == '2' ? 3 : 5;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'V') {
                speed_sel = (speed_sel + 1) % 3;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'O') {
                if (walls_total > 1)
                    walls_total -= 2;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'P') {
                if (walls_total < 5)
                    walls_total += 2;
                draw_title();
                sfx_ok();
            } else if (control_joystick_mode == 0
                       && (input & MOVE_UP)
                       && !(prev_input & MOVE_UP)) {
                speed_sel = (speed_sel + 1) % 3;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                /* fogo do joystick (tecla 9 divide a linha) */
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                wall_no++;
                game_state = 2;
                setup_wall();
                sfx_enc();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0;
                ay_tone(0, 0, 0);
                draw_title();
            } else if (ev_char == '[' && !ball_stuck) {
                paused = !paused;
                if (paused)
                    draw_pause();
                else
                    draw_field();
            } else if (control_joystick_mode
                       && (input & MOVE_UP)
                       && !(prev_input & MOVE_UP)
                       && !ball_stuck) {
                paused = !paused;
                if (paused)
                    draw_pause();
                else
                    draw_field();
            } else if (!paused) {
                if (ball_stuck
                    && (ev_char == 'M' || ev_char == '\\'
                        || ev_char == '[' || ev_char == '9'
                        || ((input & MOVE_FIRE)
                            && !(prev_input & MOVE_FIRE)))) {
                    ball_stuck = 0;
                    blip(384, 2);
                }
                play_frame(input);
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
