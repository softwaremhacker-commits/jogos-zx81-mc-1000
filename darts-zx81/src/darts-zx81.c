/*
 * DARTS ZX81 MC-1000 - conversao para o CCE MC-1000
 * ------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Darts
 * para Sinclair ZX81 16K (edicao ZX81 16K catalogada
 * nas bases de software Sinclair; a KMC Programs teve
 * um Darts para o TS1000, clone do ZX81, descrito como
 * jogo realista de dardos contra o computador; houve
 * tambem listagem DARTS na Sinclair Programs de junho
 * de 1983) e das regras publicas do 501: 20 setores na
 * ordem classica (20 entre 1 e 5), simples, duplo no
 * anel externo, triplo no anel do meio, 25 no anel do
 * centro e 50 no bull (que conta como duplo), visitas
 * de 3 dardos subtraindo de 501 (ou 301/701) ate zero
 * exato fechando em duplo ou bull; passar, ficar em 1
 * ou zerar sem duplo e bust e a visita inteira volta.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou
 * som do original foi copiado; alvo, balanco da mao,
 * desenhos, sons e o adversario foram criados para o
 * hardware do MC-1000. Adaptacoes declaradas no README.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 17 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-16: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco e HUD em fonte
 * mini 3x3; A/S global, sem misturar texto com blocos;
 * EMU1000 nao renderiza SG6).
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
#define COL_SEC_E 2
#define COL_SEC_O 1
#define COL_RING_E 3
#define COL_RING_O 0
#define COL_BULL  3
#define COL_OUTER 0
#define C_AIM1    3
#define C_AIM2    1
#define C_DART    1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define COL_SEC_E 0
#define COL_SEC_O 1
#define COL_RING_E 1
#define COL_RING_O 0
#define COL_BULL  0
#define COL_OUTER 1
#define C_AIM1    0
#define C_AIM2    1
#define C_DART    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define COL_SEC_E 2
#define COL_SEC_O 1
#define COL_RING_E 3
#define COL_RING_O 0
#define COL_BULL  3
#define COL_OUTER 0
#define C_AIM1    3
#define C_AIM2    1
#define C_DART    0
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
 * 501 double-out (301/701 na tecla V): visitas de 3 dardos,
 * simples/duplo/triplo, 25 e bull 50 (duplo para fechar).
 * Bust (passar, ficar em 1 ou zerar sem duplo) devolve a
 * visita inteira. Modos: 1 solo (treino, conta dardos e
 * visitas), 2 dois jogadores, 3 contra o computador
 * (padrao; D = nivel 1-3, erro de mira decrescente).
 * Mira: cruz que o jogador move sobre o alvo com um
 * balanco continuo da mao (sway) somado na hora do
 * lancamento, mais dispersao pequena do dardo. */
int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
int mode;                       /* 1 solo 2 dois jog 3 computador */
int start_score;                /* 301, 501 ou 701 */
int level;                      /* nivel do computador 1-3 */
int remaining[2];
int cur_player;
int visit_dart;                 /* dardos ja lancados na visita */
int visit_score;
int visit_start_rem;
int last_dart_score;
int last_dart_seg;              /* setor 1-20, 25 ou 50; 0 = fora */
int last_dart_ring;             /* 0 fora 1 simples 2 duplo
                                   3 triplo 4 anel 25 5 bull */
int last_bust, last_checkout;
int winner;                     /* -1 nenhum, 0/1 jogador */
int legs[2];
int visits[2];
int darts_thrown[2];
int total_scored[2];
int dart_dx[3], dart_dy[3];     /* dardos da visita no alvo */
int aim_x, aim_y;               /* mira, rel. ao centro (-62..62) */
int sway_x, sway_y;             /* balanco da mao no instante */
int illegal, games;
int score, hi_score;
static unsigned int rng_state;
static int sway_phase;
static int board_dirty;

/* ordem classica dos setores, do topo no sentido horario */
static const unsigned char sector_order[20] = {
    20, 1, 18, 4, 13, 6, 10, 15, 2, 17,
    3, 19, 7, 16, 8, 11, 14, 9, 12, 5
};
/* direcao do centro de cada setor (dx,dy) x100, mesmo indice */
static const signed char sector_dir[20][2] = {
    {0,-100}, {31,-95}, {59,-81}, {81,-59}, {95,-31},
    {100,0}, {95,31}, {81,59}, {59,81}, {31,95},
    {0,100}, {-31,95}, {-59,81}, {-81,59}, {-95,31},
    {-100,0}, {-95,-31}, {-81,-59}, {-59,-81}, {-31,-95}
};

/* raios do alvo em coordenadas logicas: bull 4, anel 25 ate
 * 8, triplo 28-35, duplo 47-54, fora alem de 54 */
#define R2_BULL   16
#define R2_OUTER  64
#define R2_TRE_LO 784
#define R2_TRE_HI 1225
#define R2_DBL_LO 2209
#define R2_BOARD  2916

static int rng_range(int span)  /* 0..span-1 */
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 9) % (unsigned int)span);
}

/* indice do setor (0 = 20 no topo, horario) por CORDIC
 * inteiro: angulo de (dx,dy) a partir do topo, em
 * dezesseis avos de grau */
static int sector_index(int dx, int dy)
{
    static const int atan_tab[8] = {
        720, 425, 225, 114, 57, 29, 14, 7
    };
    int x = -dy, y = dx, ang = 0, i, nx;
    if (x < 0) {
        x = -x;
        y = -y;
        ang = 180 * 16;
    }
    x <<= 6;
    y <<= 6;
    for (i = 0; i < 8; i++) {
        if (y > 0) {
            nx = x + (y >> i);
            y = y - (x >> i);
            x = nx;
            ang += atan_tab[i];
        } else {
            nx = x - (y >> i);
            y = y + (x >> i);
            x = nx;
            ang -= atan_tab[i];
        }
    }
    if (ang < 0)
        ang += 360 * 16;
    return ((ang + 9 * 16) / (18 * 16)) % 20;
}

static int sector_of_value(int v)   /* valor 1-20 -> indice */
{
    int i;
    for (i = 0; i < 20; i++)
        if (sector_order[i] == v)
            return i;
    return 0;
}

/* pontua um dardo em (dx,dy): devolve pontos e grava
 * setor/anel em last_dart_seg/last_dart_ring */
static int score_dart_at(int dx, int dy)
{
    int r2 = dx * dx + dy * dy;
    int seg;
    if (r2 <= R2_BULL) {
        last_dart_seg = 50;
        last_dart_ring = 5;
        return 50;
    }
    if (r2 <= R2_OUTER) {
        last_dart_seg = 25;
        last_dart_ring = 4;
        return 25;
    }
    if (r2 > R2_BOARD) {
        last_dart_seg = 0;
        last_dart_ring = 0;
        return 0;
    }
    seg = sector_order[sector_index(dx, dy)];
    last_dart_seg = seg;
    if (r2 >= R2_TRE_LO && r2 <= R2_TRE_HI) {
        last_dart_ring = 3;
        return seg * 3;
    }
    if (r2 >= R2_DBL_LO) {
        last_dart_ring = 2;
        return seg * 2;
    }
    last_dart_ring = 1;
    return seg;
}

static int is_double_dart(void)
{
    if (last_dart_ring == 2)
        return 1;
    if (last_dart_ring == 5)
        return 1;
    return 0;
}

static void dart_label(char *buf)
{
    char num[8];
    if (last_dart_ring == 0)
        scopy(buf, "FORA");
    else if (last_dart_ring == 5)
        scopy(buf, "BULL");
    else if (last_dart_ring == 4)
        scopy(buf, "25");
    else {
        if (last_dart_ring == 3)
            scopy(buf, "T");
        else if (last_dart_ring == 2)
            scopy(buf, "D");
        else
            buf[0] = 0;
        num_to_str(num, last_dart_seg);
        scat(buf, num);
    }
}

static void mirror_score(void)
{
    int v = remaining[cur_player];
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)legs[cur_player];
    score = remaining[cur_player];
    hi_score = legs[0];
    if (legs[1] > hi_score)
        hi_score = legs[1];
}

/* ---------------- desenho do alvo ------------------------------ */

#ifndef SG6
#define BOARD_CX 64
#define BOARD_CY 96

/* alvo pre-renderizado em RLE (classe<<5 | comprimento,
 * linhas de dy=-54..54, dx=-54..54), gerado da mesma
 * geometria e do mesmo CORDIC da pontuacao: desenhar
 * pixel a pixel ou por faixas com a aritmetica do sccz80
 * levava segundos. Classes: 0 fundo, 1 setor par,
 * 2 setor impar, 3 anel par, 4 anel impar, 5 bull,
 * 6 anel 25. */
static const unsigned char board_rle[1405] = {
    31,23,97,31,23,31,13,130,113,130,31,13,31,9,134,113,
    134,31,9,31,6,138,111,138,31,6,31,3,141,111,141,31,
    3,31,1,143,111,143,31,1,30,145,111,145,30,28,98,145,
    111,145,98,28,26,101,142,66,47,66,142,101,26,25,102,138,
    70,47,70,138,102,25,23,105,134,74,45,74,134,105,23,22,
    106,132,76,45,76,132,106,22,21,108,79,45,79,108,21,19,
    109,33,79,45,79,33,109,19,18,108,36,78,45,78,36,108,
    18,17,107,39,77,45,77,39,107,17,16,107,40,78,43,78,
    40,106,129,16,15,130,105,42,77,43,77,42,104,131,15,14,
    132,102,44,77,43,77,44,101,133,14,13,134,100,46,76,37,
    97,37,76,46,99,135,13,13,135,98,47,73,131,107,131,73,
    47,97,136,13,12,137,49,69,134,107,134,69,48,65,137,12,
    11,137,66,48,66,138,105,138,66,47,67,137,11,10,137,68,
    47,97,139,105,139,97,46,69,137,10,10,136,70,44,99,139,
    105,139,99,43,71,136,10,9,137,71,42,101,138,105,138,101,
    41,72,137,9,8,137,73,39,103,138,105,138,103,38,74,137,
    8,8,136,75,37,105,134,67,41,67,134,105,36,76,136,8,
    7,136,77,35,106,131,70,41,70,131,106,34,78,136,7,7,
    136,78,33,108,73,39,73,108,79,136,7,6,98,134,79,129,
    106,34,73,39,73,34,105,130,79,134,98,6,6,100,132,78,
    131,104,36,72,39,72,36,103,132,78,132,100,6,5,103,129,
    78,133,101,38,72,39,72,38,100,134,78,129,103,5,5,103,
    34,76,135,99,40,71,39,71,40,98,136,76,34,103,5,4,
    104,35,75,136,97,41,71,39,71,41,137,75,35,104,4,4,
    104,37,72,137,65,42,71,37,71,41,66,137,72,37,104,4,
    4,103,40,69,137,67,41,71,37,71,40,68,137,69,40,103,
    4,3,104,42,67,136,69,41,70,37,70,40,70,136,67,42,
    104,3,3,103,45,137,70,40,70,37,70,39,71,137,45,103,
    3,3,103,45,98,134,72,40,69,37,69,39,73,134,98,45,
    103,3,2,104,44,101,131,74,39,69,37,69,38,75,131,101,
    44,104,2,2,103,45,103,129,75,39,68,37,68,38,76,129,
    103,45,103,2,2,103,45,103,34,75,38,69,35,69,37,76,
    34,103,45,103,2,2,103,44,104,36,74,38,68,35,68,37,
    75,36,104,44,103,2,1,104,44,103,39,73,37,68,35,68,
    36,74,39,103,44,104,1,1,103,45,103,41,72,37,67,35,
    67,36,73,41,103,45,103,1,1,130,101,44,104,43,71,36,
    67,33,193,33,67,35,72,43,104,44,101,130,1,1,135,66,
    42,103,46,70,36,199,35,71,46,103,42,66,135,1,1,135,
    72,36,103,48,69,33,203,70,48,103,36,72,135,1,1,135,
    76,130,101,50,67,205,67,50,101,130,76,135,1,1,135,76,
    135,66,50,65,198,161,198,65,50,66,135,76,135,1,1,135,
    76,135,72,44,197,165,197,44,72,135,76,135,1,1,135,76,
    135,79,37,196,167,196,37,79,135,76,135,1,1,135,76,135,
    84,196,167,196,84,135,76,135,1,136,75,136,83,196,169,196,
    83,136,75,136,1,135,76,135,84,196,167,196,84,135,76,135,
    1,1,135,76,135,79,37,196,167,196,37,79,135,76,135,1,
    1,135,76,135,72,44,197,165,197,44,72,135,76,135,1,1,
    135,76,135,66,50,65,198,161,198,65,50,66,135,76,135,1,
    1,135,76,130,101,50,67,205,67,50,101,130,76,135,1,1,
    135,72,36,103,48,70,203,33,69,48,103,36,72,135,1,1,
    135,66,42,103,46,71,35,199,36,70,46,103,42,66,135,1,
    1,130,101,44,104,43,72,35,67,33,193,33,67,36,71,43,
    104,44,101,130,1,1,103,45,103,41,73,36,67,35,67,37,
    72,41,103,45,103,1,1,104,44,103,39,74,36,68,35,68,
    37,73,39,103,44,104,1,2,103,44,104,36,75,37,68,35,
    68,38,74,36,104,44,103,2,2,103,45,103,34,76,37,69,
    35,69,38,75,34,103,45,103,2,2,103,45,103,129,76,38,
    68,37,68,39,75,129,103,45,103,2,2,104,44,101,131,75,
    38,69,37,69,39,74,131,101,44,104,2,3,103,45,98,134,
    73,39,69,37,69,40,72,134,98,45,103,3,3,103,45,137,
    71,39,70,37,70,40,70,137,45,103,3,3,104,42,67,136,
    70,40,70,37,70,41,69,136,67,42,104,3,4,103,40,69,
    137,68,40,71,37,71,41,67,137,69,40,103,4,4,104,37,
    72,137,66,41,71,37,71,42,65,137,72,37,104,4,4,104,
    35,75,137,41,71,39,71,41,97,136,75,35,104,4,5,103,
    34,76,136,98,40,71,39,71,40,99,135,76,34,103,5,5,
    103,129,78,134,100,38,72,39,72,38,101,133,78,129,103,5,
    6,100,132,78,132,103,36,72,39,72,36,104,131,78,132,100,
    6,6,98,134,79,130,105,34,73,39,73,34,106,129,79,134,
    98,6,7,136,79,108,73,39,73,108,33,78,136,7,7,136,
    78,34,106,131,70,41,70,131,106,35,77,136,7,8,136,76,
    36,105,134,67,41,67,134,105,37,75,136,8,8,137,74,38,
    103,138,105,138,103,39,73,137,8,9,137,72,41,101,138,105,
    138,101,42,71,137,9,10,136,71,43,99,139,105,139,99,44,
    70,136,10,10,137,69,46,97,139,105,139,97,47,68,137,10,
    11,137,67,47,66,138,105,138,66,48,66,137,11,12,137,65,
    48,69,134,107,134,69,49,137,12,13,136,97,47,73,131,107,
    131,73,47,98,135,13,13,135,99,46,76,37,97,37,76,46,
    100,134,13,14,133,101,44,77,43,77,44,102,132,14,15,131,
    104,42,77,43,77,42,105,130,15,16,129,106,40,78,43,78,
    40,107,16,17,107,39,77,45,77,39,107,17,18,108,36,78,
    45,78,36,108,18,19,109,33,79,45,79,33,109,19,21,108,
    79,45,79,108,21,22,106,132,76,45,76,132,106,22,23,105,
    134,74,45,74,134,105,23,25,102,138,70,47,70,138,102,25,
    26,101,142,66,47,66,142,101,26,28,98,145,111,145,98,28,
    30,145,111,145,30,31,1,143,111,143,31,1,31,3,141,111,
    141,31,3,31,6,138,111,138,31,6,31,9,134,113,134,31,
    9,31,13,130,113,130,31,13,31,23,97,31,23,
};

static const unsigned char board_class_col[7] = {
    C_BG, COL_SEC_E, COL_SEC_O, COL_RING_E, COL_RING_O,
    COL_BULL, COL_OUTER
};

static void draw_board(void)
{
    const unsigned char *p = board_rle;
    int dy, x, len, i, nx, ny;
    char num[8];
    for (dy = -54; dy <= 54; dy++) {
        x = -54;
        while (x <= 54) {
            len = *p & 31;
            rect(BOARD_CX + x, BOARD_CY + dy, len, 1,
                 board_class_col[*p >> 5]);
            x += len;
            p++;
        }
    }
    /* numeros dos setores ao redor, fonte pequena */
    for (i = 0; i < 20; i++) {
        num_to_str(num, sector_order[i]);
        nx = BOARD_CX + (sector_dir[i][0] * 60) / 100
             - (slen(num) * 4 - 1) / 2;
        ny = BOARD_CY + (sector_dir[i][1] * 60) / 100 - 2;
        if (nx < 0) nx = 0;
        if (nx > 120) nx = 120;
        draw_text_xy(nx, ny, num, C_TXT, 1);
    }
    board_dirty = 0;
}

/* leitura de pixel logico (valor cru de 2 bits) p/ a cruz */
static int get_pixel_raw(int x, int y)
{
    unsigned char b;
    if (x < 0 || x >= 128 || y < 0 || y >= 192)
        return -1;
    b = *(unsigned char *)(0x8000 + y * 32 + (x >> 2));
    return (b >> (6 - (x & 3) * 2)) & 3;
}

static void put_pixel_raw(int x, int y, int v)
{
    if (x < 0 || x >= 128 || y < 0 || y >= 192)
        return;
    plot_raw(x, y, (unsigned char)v);
}

static void put_pixel_col(int x, int y, unsigned char c)
{
    plot_fast(x, y, c);
}
#else /* SG6: alvo em elementos, centro (32,24), raio 20 */
#define BOARD_CX 32
#define BOARD_CY 24

/* mesmo RLE pre-renderizado, amostrado na grade de
 * elementos (linhas ey=4..44, ex=12..52) */
static const unsigned char board_rle[495] = {
    20,97,20,14,132,101,132,14,11,135,101,135,11,9,99,131,
    67,37,67,131,99,9,8,100,129,69,37,69,129,100,8,7,
    100,34,69,37,69,34,100,7,6,100,35,69,37,69,35,99,
    129,6,5,130,98,37,68,34,97,34,68,37,97,131,5,4,
    132,38,65,132,99,132,65,37,65,132,4,3,132,66,36,98,
    132,99,132,98,35,67,132,3,3,131,68,34,99,131,65,35,
    65,131,99,33,69,131,3,2,97,130,70,100,33,67,35,67,
    33,99,129,70,130,97,2,2,99,69,130,97,35,67,35,67,
    35,131,69,99,2,2,98,35,66,131,65,36,66,35,66,35,
    66,131,66,35,98,2,1,99,37,131,66,35,66,35,66,34,
    67,131,37,99,1,1,98,37,99,68,35,65,35,65,34,69,
    99,37,98,1,1,98,37,99,34,67,34,66,33,66,33,68,
    34,99,37,98,1,1,98,37,99,36,66,34,65,193,65,33,
    67,36,99,37,98,1,1,130,69,98,39,65,197,65,39,98,
    69,130,1,1,130,69,130,70,34,193,163,193,34,70,130,69,
    130,1,131,68,131,71,194,163,194,71,131,68,131,1,130,69,
    130,70,34,193,163,193,34,70,130,69,130,1,1,130,69,98,
    39,65,197,65,39,98,69,130,1,1,98,37,99,36,67,33,
    65,193,65,34,66,36,99,37,98,1,1,98,37,99,34,68,
    33,66,33,66,34,67,34,99,37,98,1,1,98,37,99,69,
    34,65,35,65,35,68,99,37,98,1,1,99,37,131,67,34,
    66,35,66,35,66,131,37,99,1,2,98,35,66,131,66,35,
    66,35,66,36,65,131,66,35,98,2,2,99,69,131,35,67,
    35,67,35,97,130,69,99,2,2,97,130,70,129,99,33,67,
    35,67,33,100,70,130,97,2,3,131,69,33,99,131,65,35,
    65,131,99,34,68,131,3,3,132,67,35,98,132,99,132,98,
    36,66,132,3,4,132,65,37,65,132,99,132,65,38,132,4,
    5,131,97,37,68,34,97,34,68,37,98,130,5,6,129,99,
    35,69,37,69,35,100,6,7,100,34,69,37,69,34,100,7,
    8,100,129,69,37,69,129,100,8,9,99,131,67,37,67,131,
    99,9,11,135,101,135,11,14,132,101,132,14,20,97,20,
};

static const unsigned char board_class_col[7] = {
    C_BG, COL_SEC_E, COL_SEC_O, COL_RING_E, COL_RING_O,
    COL_BULL, COL_OUTER
};

static void draw_board(void)
{
    const unsigned char *p = board_rle;
    int ey, ex, len;
    for (ey = 4; ey <= 44; ey++) {
        ex = 12;
        while (ex <= 52) {
            len = *p & 31;
            rect_el(ex, ey, len, 1, board_class_col[*p >> 5]);
            ex += len;
            p++;
        }
    }
    board_dirty = 0;
}

static int get_pixel_raw(int x, int y)
{
    unsigned char b;
    int bit;
    if (x < 0 || x >= 64 || y < 0 || y >= 48)
        return -1;
    b = *(unsigned char *)(0x8000 + (y / 3) * 32 + (x >> 1));
    bit = 5 - 2 * (y % 3) - (x & 1);
    if (!((b >> bit) & 1))
        return 4;               /* preto */
    return (b >> 6) & 3;
}

static void put_pixel_raw(int x, int y, int v)
{
    if (x < 0 || x >= 64 || y < 0 || y >= 48)
        return;
    sg_plot_el(x, y, (unsigned char)v);
}

static void put_pixel_col(int x, int y, unsigned char c)
{
    sg_plot_el(x, y, c);
}
#endif

/* cruz de mira com salva/restaura do fundo */
#ifdef SG6
#define CROSS_R 2
#else
#define CROSS_R 4
#endif
static int cross_saved[17];
static int cross_px[17], cross_py[17];
static int cross_n, cross_drawn;

static void cross_hide(void)
{
    int i;
    if (!cross_drawn)
        return;
    for (i = 0; i < cross_n; i++)
        if (cross_saved[i] >= 0)
            put_pixel_raw(cross_px[i], cross_py[i],
                          cross_saved[i]);
    cross_drawn = 0;
    cross_n = 0;
}

static void cross_show(int nx, int ny)
{
    int i, k;
    cross_hide();
    k = 0;
    for (i = -CROSS_R; i <= CROSS_R; i++) {
        cross_px[k] = nx + i;
        cross_py[k] = ny;
        k++;
        if (i != 0) {
            cross_px[k] = nx;
            cross_py[k] = ny + i;
            k++;
        }
    }
    cross_n = k;
    for (i = 0; i < cross_n; i++)
        cross_saved[i] = get_pixel_raw(cross_px[i], cross_py[i]);
    for (i = 0; i < cross_n; i++)
        put_pixel_col(cross_px[i], cross_py[i],
                      (i & 1) ? C_AIM1 : C_AIM2);
    cross_drawn = 1;
}

/* posicao nativa (pixel ou elemento) de um ponto do alvo */
static void board_native(int dx, int dy, int *nx, int *ny)
{
#ifdef SG6
    *nx = BOARD_CX + (dx * 20) / 54;
    *ny = BOARD_CY + (dy * 20) / 54;
#else
    *nx = BOARD_CX + dx;
    *ny = BOARD_CY + dy;
#endif
}

static void draw_dart_marker(int dx, int dy)
{
    int nx, ny, i;
    board_native(dx, dy, &nx, &ny);
#ifdef SG6
    put_pixel_col(nx, ny, C_DART);
    put_pixel_col(nx - 1, ny - 1, C_DART);
    put_pixel_col(nx + 1, ny - 1, C_DART);
    put_pixel_col(nx - 1, ny + 1, C_DART);
    put_pixel_col(nx + 1, ny + 1, C_DART);
#else
    for (i = -2; i <= 2; i++) {
        put_pixel_col(nx + i, ny + i, C_DART);
        put_pixel_col(nx + i, ny - i, C_DART);
    }
    put_pixel_col(nx, ny, C_AIM1);
#endif
}

static void draw_darts(void)
{
    int i;
    for (i = 0; i < visit_dart; i++)
        draw_dart_marker(dart_dx[i], dart_dy[i]);
}

/* ---------------- HUD e telas ----------------------------------- */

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

#ifdef SG6
/* fonte mini 3x3 (desenho proprio do conjunto) */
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

static const char *player_name(int p)
{
    if (mode == 1)
        return "SOLO";
    if (mode == 3 && p == 1)
        return "CPU";
    return p == 0 ? "JOG1" : "JOG2";
}

static char msg_buf[32];

static void draw_hud(void)
{
    char buf[40], num[10], lab[10];
    cross_hide();
#ifdef SG6
    rect_el(0, 0, 64, 4, C_BG);
    rect_el(0, 45, 64, 3, C_BG);
    scopy(buf, player_name(0));
    scat(buf, " ");
    num_to_str(num, remaining[0]); scat(buf, num);
    if (mode != 1) {
        scat(buf, " ");
        scat(buf, player_name(1));
        scat(buf, " ");
        num_to_str(num, remaining[1]); scat(buf, num);
    }
    mini_text(0, 0, buf, C_TXT);
    scopy(buf, "VEZ ");
    scat(buf, player_name(cur_player));
    scat(buf, " D");
    num_to_str(num, visit_dart + 1); scat(buf, num);
    scat(buf, " ");
    num_to_str(num, visit_score); scat(buf, num);
    mini_text(0, 45, buf, C_TXT);
    if (msg_buf[0])
        mini_text(36, 45, msg_buf, C_TXT);
#else
    rect(0, 0, 128, 32, C_BG);
    rect(0, 160, 128, 32, C_BG);
    scopy(buf, player_name(0));
    scat(buf, " ");
    num_to_str(num, remaining[0]); scat(buf, num);
    scat(buf, "  LEGS ");
    num_to_str(num, legs[0]); scat(buf, num);
    if (mode != 1) {
        scat(buf, "   ");
        scat(buf, player_name(1));
        scat(buf, " ");
        num_to_str(num, remaining[1]); scat(buf, num);
        scat(buf, "  LEGS ");
        num_to_str(num, legs[1]); scat(buf, num);
    }
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "VEZ ");
    scat(buf, player_name(cur_player));
    scat(buf, " DARDO ");
    num_to_str(num, visit_dart + 1); scat(buf, num);
    scat(buf, "/3 VISITA ");
    num_to_str(num, visit_score); scat(buf, num);
    if (remaining[cur_player] <= 170
        && remaining[cur_player] > 1)
        scat(buf, " FECHA!");
    draw_text_xy(2, 12, buf, C_TXT, 1);
    if (last_dart_ring >= 0 && darts_thrown[0]
        + darts_thrown[1] > 0) {
        dart_label(lab);
        scopy(buf, "ULTIMO ");
        scat(buf, lab);
        scat(buf, " = ");
        num_to_str(num, last_dart_score); scat(buf, num);
        draw_text_xy(2, 22, buf, C_TXT, 1);
    }
    if (msg_buf[0])
        draw_small_centered(164, msg_buf);
    draw_small_centered(176, "O/P/Q/A MIRA M/ESPACO LANCA");
    draw_small_centered(186, "T TITULO");
#endif
}

static void draw_scene(void)
{
    clear_screen();
    cross_drawn = 0;
    cross_n = 0;
    draw_board();
    draw_darts();
    draw_hud();
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    cross_drawn = 0;
    cross_n = 0;
    visit_dart = 0;
    draw_line(0, "DARTS", C_TXT);
#ifdef SG6
    draw_line(1, "ZX81 16K", C_TXT);
    draw_line(2, "1 SOLO 2 JOG", C_TXT);
    draw_line(3, "3 CPU H AJUDA", C_TXT);
    draw_line(4, "V INICIO D NIV", C_TXT);
    scopy(buf, "MODO ");
    num_to_str(num, mode); scat(buf, num);
    scat(buf, " ");
    num_to_str(num, start_score); scat(buf, num);
    scat(buf, " NIV ");
    num_to_str(num, level); scat(buf, num);
    draw_line(6, buf, C_TXT);
    draw_line(7, "M OU FOGO COMECA", C_TXT);
#else
    draw_small_centered(24, "ZX81 16K - 501 DOUBLE OUT");
    draw_board();
    scopy(buf, "1 SOLO 2 DOIS JOG 3 CPU: MODO ");
    num_to_str(num, mode); scat(buf, num);
    draw_small_centered(162, buf);
    scopy(buf, "V INICIO ");
    num_to_str(num, start_score); scat(buf, num);
    scat(buf, " D NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " H AJUDA");
    draw_small_centered(172, buf);
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    cross_drawn = 0;
    cross_n = 0;
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_line(1, "501 ATE ZERO", C_TXT);
    draw_line(2, "3 DARDOS/VEZ", C_TXT);
    draw_line(3, "FECHA DUPLO", C_TXT);
    draw_line(4, "OU BULL 50", C_TXT);
    draw_line(5, "PASSOU: BUST", C_TXT);
    draw_line(6, "O/P/Q/A MIRA", C_TXT);
    draw_line(7, "M LANCA/VOLTA", C_TXT);
#else
    draw_line(2, "501 ATE ZERO", C_TXT);
    draw_line(3, "3 DARDOS POR VEZ", C_TXT);
    draw_line(4, "FECHA EM DUPLO", C_TXT);
    draw_line(5, "OU NO BULL 50", C_TXT);
    draw_line(6, "PASSOU E BUST", C_TXT);
    draw_line(7, "A VISITA VOLTA", C_TXT);
    draw_line(8, "O/P/Q/A MIRA", C_TXT);
    draw_line(9, "M/ESPACO LANCA", C_TXT);
    draw_line(10, "CUIDADO O BALANCO", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    int p, avg;
    clear_screen();
    cross_drawn = 0;
    cross_n = 0;
    draw_line(0, "FIM DO LEG", C_TXT);
    if (mode == 1) {
        scopy(buf, "FECHOU EM ");
        num_to_str(num, darts_thrown[0]); scat(buf, num);
        scat(buf, " DARDOS");
    } else {
        scopy(buf, "VENCE ");
        scat(buf, player_name(winner));
        scat(buf, "!");
    }
#ifdef SG6
    draw_line(1, buf, C_TXT);
#else
    draw_line(2, buf, C_TXT);
#endif
    for (p = 0; p < 2; p++) {
        if (mode == 1 && p == 1)
            break;
        avg = 0;
        if (darts_thrown[p] > 0)
            avg = (total_scored[p] * 3) / darts_thrown[p];
        scopy(buf, player_name(p));
        scat(buf, " MEDIA ");
        num_to_str(num, avg); scat(buf, num);
#ifdef SG6
        draw_line(2 + p * 2, buf, C_TXT);
#else
        draw_line(4 + p * 2, buf, C_TXT);
#endif
        scopy(buf, "VISITAS ");
        num_to_str(num, visits[p]); scat(buf, num);
        scat(buf, " DARDOS ");
        num_to_str(num, darts_thrown[p]); scat(buf, num);
#ifdef SG6
        draw_line(3 + p * 2, buf, C_TXT);
#else
        draw_line(5 + p * 2, buf, C_TXT);
#endif
    }
    if (mode != 1) {
        scopy(buf, "LEGS ");
        num_to_str(num, legs[0]); scat(buf, num);
        scat(buf, " X ");
        num_to_str(num, legs[1]); scat(buf, num);
#ifdef SG6
        draw_line(6, buf, C_TXT);
    }
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
#else
        draw_line(9, buf, C_TXT);
    }
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

/* ---------------- fluxo da partida ------------------------------ */

/* balanco da mao: tabela de seno de 16 passos, amplitude
 * 3 px em x e 2 px em y, fases diferentes */
static const signed char sway_tab[16] = {
    0, 1, 2, 3, 3, 3, 2, 1, 0, -1, -2, -3, -3, -3, -2, -1
};

static void update_sway(void)
{
    sway_phase++;
    sway_x = sway_tab[(sway_phase >> 2) & 15];
    sway_y = (sway_tab[((sway_phase >> 2) + 4) & 15] * 2) / 3;
}

static void delay_frames(int n)
{
    int i;
    for (i = 0; i < n; i++) {
        poll_input();
        read_input();
        frame_wait();
    }
}

static void setup_game(void)
{
    int p;
    for (p = 0; p < 2; p++) {
        remaining[p] = start_score;
        visits[p] = 0;
        darts_thrown[p] = 0;
        total_scored[p] = 0;
    }
    cur_player = 0;
    visit_dart = 0;
    visit_score = 0;
    visit_start_rem = start_score;
    last_dart_score = 0;
    last_dart_seg = 0;
    last_dart_ring = -1;
    last_bust = 0;
    last_checkout = 0;
    winner = -1;
    aim_x = 0;
    aim_y = 0;
    msg_buf[0] = 0;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    game_state = 2;
    mirror_score();
    draw_scene();
    sfx_enc();
}

/* encerra a visita: pausa com a mensagem, limpa os dardos
 * do alvo e passa a vez (ou fecha o leg) */
static void end_visit(void)
{
    visits[cur_player]++;
    mirror_score();
    draw_hud();
    draw_darts();
    delay_frames(50);
    if (winner >= 0) {
        games++;
        game_state = 3;
        mirror_score();
        draw_end();
        sfx_fanfare();
        return;
    }
    if (mode != 1)
        cur_player = 1 - cur_player;
    visit_dart = 0;
    visit_score = 0;
    visit_start_rem = remaining[cur_player];
    msg_buf[0] = 0;
    mirror_score();
    draw_scene();
}

/* lanca um dardo do jogador da vez em (dx,dy) do alvo e
 * aplica as regras; devolve 1 se a visita acabou */
static int apply_dart(int dx, int dy)
{
    int pts, rem_after;
    char lab[10], num[10];
    pts = score_dart_at(dx, dy);
    last_dart_score = pts;
    dart_dx[visit_dart] = dx;
    dart_dy[visit_dart] = dy;
    visit_dart++;
    darts_thrown[cur_player]++;
    visit_score += pts;
    rem_after = remaining[cur_player] - pts;
    last_bust = 0;
    last_checkout = 0;
    if (rem_after < 0 || rem_after == 1
        || (rem_after == 0 && !is_double_dart())) {
        /* bust: a visita inteira volta */
        last_bust = 1;
        remaining[cur_player] = visit_start_rem;
        scopy(msg_buf, "BUST!");
        cross_hide();
        draw_darts();
        draw_hud();
        draw_darts();
        sfx_bad();
        end_visit();
        return 1;
    }
    remaining[cur_player] = rem_after;
    total_scored[cur_player] += pts;
    dart_label(lab);
    scopy(msg_buf, lab);
    scat(msg_buf, " = ");
    num_to_str(num, pts);
    scat(msg_buf, num);
    if (visit_score == 180 && visit_dart == 3)
        scopy(msg_buf, "180!");
    cross_hide();
    draw_darts();
    draw_hud();
    draw_darts();
    if (rem_after == 0) {
        last_checkout = 1;
        winner = cur_player;
        legs[cur_player]++;
        scopy(msg_buf, "FECHOU!");
        draw_hud();
        draw_darts();
        end_visit();
        return 1;
    }
    if (pts >= 50)
        sfx_enc();
    else if (pts == 0)
        sfx_bad();
    else
        sfx_ok();
    mirror_score();
    if (visit_dart >= 3) {
        end_visit();
        return 1;
    }
    return 0;
}

static void human_throw(void)
{
    int dx = aim_x + sway_x + rng_range(3) - 1;
    int dy = aim_y + sway_y + rng_range(3) - 1;
    apply_dart(dx, dy);
}

/* ponto de mira do computador para (setor, raio) */
static void cpu_aim_point(int seg_value, int radius,
                          int *dx, int *dy)
{
    int idx = sector_of_value(seg_value);
    *dx = (sector_dir[idx][0] * radius) / 100;
    *dy = (sector_dir[idx][1] * radius) / 100;
}

/* escolhe o alvo do computador conforme o que falta */
static void cpu_choose(int *dx, int *dy)
{
    int rem = remaining[1];
    int t, left;
    if (rem == 50) {
        *dx = 0;
        *dy = 0;
        return;
    }
    if (rem <= 40 && (rem & 1) == 0) {
        cpu_aim_point(rem / 2, 50, dx, dy);     /* duplo */
        return;
    }
    if (rem <= 41 && (rem & 1) == 1) {
        cpu_aim_point(1, 42, dx, dy);           /* simples 1 */
        return;
    }
    if (rem <= 170) {
        /* procura triplo que deixe duplo fechavel */
        for (t = 20; t >= 1; t--) {
            left = rem - 3 * t;
            if (left >= 2 && left <= 40 && (left & 1) == 0) {
                cpu_aim_point(t, 31, dx, dy);
                return;
            }
        }
    }
    cpu_aim_point(20, 31, dx, dy);              /* triplo 20 */
}

static void cpu_visit(void)
{
    int dx, dy, err, done = 0;
    err = 12 - level * 3;       /* nivel 1:9 2:6 3:3 (+- px) */
    if (err < 3)
        err = 3;
    while (!done && game_state == 2) {
        delay_frames(22);
        cpu_choose(&dx, &dy);
        dx += rng_range(err * 2 + 1) - err;
        dy += rng_range(err * 2 + 1) - err;
        aim_x = dx;
        aim_y = dy;
        done = apply_dart(dx, dy);
    }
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
    mode = 3;
    start_score = 501;
    level = 2;
    cur_player = 0;
    visit_dart = 0;
    visit_score = 0;
    visit_start_rem = 501;
    last_dart_score = 0;
    last_dart_seg = 0;
    last_dart_ring = -1;
    last_bust = 0;
    last_checkout = 0;
    winner = -1;
    illegal = 0;
    games = 0;
    score = 501;
    hi_score = 0;
    aim_x = 0;
    aim_y = 0;
    sway_x = 0;
    sway_y = 0;
    sway_phase = 0;
    msg_buf[0] = 0;
    rng_state = 0xACE1U;
    for (i = 0; i < 2; i++) {
        remaining[i] = 501;
        legs[i] = 0;
        visits[i] = 0;
        darts_thrown[i] = 0;
        total_scored[i] = 0;
    }
    game_state = 0;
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
        int input, prev_joy, nx, ny;
        static int prev_input;
        poll_input();
        input = read_input();
        prev_joy = prev_input;
        prev_input = input;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char >= '1' && ev_char <= '3') {
                mode = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'V') {
                if (start_score == 301)
                    start_score = 501;
                else if (start_score == 501)
                    start_score = 701;
                else
                    start_score = 301;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'D') {
                level++;
                if (level > 3)
                    level = 1;
                draw_title();
                sfx_ok();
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
        } else if (game_state == 2) {
            if (mode == 3 && cur_player == 1) {
                cpu_visit();
            } else {
                if (input & MOVE_LEFT) aim_x--;
                if (input & MOVE_RIGHT) aim_x++;
                if (input & MOVE_UP) aim_y--;
                if (input & MOVE_DOWN) aim_y++;
                if (aim_x < -62) aim_x = -62;
                if (aim_x > 62) aim_x = 62;
                if (aim_y < -62) aim_y = -62;
                if (aim_y > 62) aim_y = 62;
                update_sway();
                board_native(aim_x + sway_x, aim_y + sway_y,
                             &nx, &ny);
                cross_show(nx, ny);
                if (!control_joystick_mode && ev_char == 'T') {
                    game_state = 0;
                    draw_title();
                } else if (control_joystick_mode) {
                    if ((input & MOVE_FIRE)
                        && !(prev_joy & MOVE_FIRE))
                        human_throw();
                } else if (ev_char == 'M' || ev_char == '\\'
                           || ev_char == '[')
                    human_throw();
            }
        }
        frame_wait();
    }
    return 0;
}
