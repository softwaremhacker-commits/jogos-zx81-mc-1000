/*
 * SNOOKER ZX81 MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Snooker
 * para Sinclair ZX81 16K (edicao ZX81 catalogada nas
 * bases de software Sinclair, ao lado de Sinclair
 * Snooker para ZX81) e das regras publicas do snooker:
 * 15 vermelhas (1), amarela 2, verde 3, marrom 4, azul
 * 5, rosa 6, preta 7; vermelha e cor alternadas, cores
 * recolocadas enquanto houver vermelhas e sequencia
 * final 2-7. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado; fisica,
 * desenhos e sons sao originais, feitos para o MC-1000.
 * Adaptacoes declaradas no README (6/10/15 vermelhas,
 * modos solo/2 jogadores/computador, falta simplificada
 * sem free ball nem miss, bola na mao so no D).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 * Sequencia 16 do conjunto ZX 81 - MC 1000.
 * Motor no padrao das sequencias 01-15: modo de jogo do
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
#define C_TABLE   0
#define C_CUSH    1
#define C_POCKET  4
#define C_CUE     1
#define C_RED     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_TABLE   1
#define C_CUSH    0
#define C_POCKET  0
#define C_CUE     1
#define C_RED     0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_TABLE   0
#define C_CUSH    1
#define C_POCKET  2
#define C_CUE     1
#define C_RED     3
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
    if (ew >= 8 && (ex & 1) == 0 && (ew & 1) == 0) {
        /* preenchimento largo direto nos bytes do SG6 */
        for (j = 0; j < eh; j++) {
            int y = ey + j;
            unsigned char *ptr = (unsigned char *)0x8000
                + (y / 3) * 32 + ex / 2;
            unsigned char mask = (unsigned char)(0x30 >> (2 * (y % 3)));
            for (i = 0; i < ew / 2; i++) {
                if (c >= 4)
                    ptr[i] &= (unsigned char)~mask;
                else
                    ptr[i] = (unsigned char)((ptr[i] & 0x3F
                        & ~mask) | mask | (c << 6));
            }
        }
        return;
    }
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

static void num_to_str(char *dst, int v)
{
    int i = 0;
    if (v < 0) { dst[i++] = '-'; v = -v; }
    if (v >= 100) dst[i++] = '0' + v / 100;
    if (v >= 10) dst[i++] = '0' + (v / 10) % 10;
    dst[i++] = '0' + v % 10;
    dst[i] = 0;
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
                    rect(x + col * scale, y + r * scale,
                         scale, scale, c);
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

static const unsigned char sfx_notes[5][8] = {
    {48,2,32,2,0,0,0,0},{125,4,0,0,0,0,0,0},
    {96,2,64,2,42,4,0,0},{64,5,48,5,32,5,24,12},
    {32,6,48,6,96,14,191,8}
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0) break;
        beep(sfx_notes[kind][i] * 4, 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 4) {
        ay_noise(12, 8); beep(764, 9, 6);
        ay_tone(0, 0, 0); ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

/* ---------------- o jogo ----------------------------------------
 * Mesa vertical 72x144 (logico 128x192), 6 cacapas, branca
 * + ate 15 vermelhas + 6 cores. Posicoes e velocidades em
 * dezesseis avos de pixel; fisica em 4 subpassos por quadro,
 * colisao elastica de massas iguais pela normal, tabelas e
 * atrito. Regras: vermelha (1) alterna com cor (2-7, volta
 * ao ponto enquanto houver vermelhas); sem vermelhas, cores
 * em ordem 2-7 sem voltar. Falta (sem contato, primeiro
 * contato ilegal, encaçapar ilegal ou a branca): adversario
 * recebe max(4, valores envolvidos) ate 7 e a vez passa. */

#define TL 28
#define TR 99
#define TT 32
#define TB 175
#define CX 63
#define NB 22

int game_state;      /* 0 titulo 1 ajuda 2 mira 3 rolando 4 fim 5 mao */
int mode_sel;        /* 0 solo 1 dois 2 computador */
int reds_total;
int level;
int turn;
int score1, score2;
int break_pts;
int target_kind;     /* 0 vermelha 1 cor 2 sequencia final */
int final_idx;       /* 0..5 -> valores 2..7 */
int reds_left;
int aim_angle;       /* 0..63 */
int power;
int winner;          /* -1 em jogo, 0/1 vencedor, 2 empate */
int foul_last;
int msg_code;
int shots;
int first_hit;       /* valor do primeiro contato, 0 nenhum */
int potted_reds;
int potted_colour;   /* maior cor encaçapada, 0 nenhuma */
int potted_count;
int cue_potted;
int cpu_wait;
int sfx_timer;
static unsigned int rng_state;

int bx[NB], by[NB], bvx[NB], bvy[NB];
unsigned char bval[NB], bactive[NB];
static unsigned char prev_px[NB], prev_py[NB];

static const signed char dir_x[64] = {16,16,16,15,15,14,13,12,11,10,9,8,6,5,3,2,0,-2,-3,-5,-6,-8,-9,-10,-11,-12,-13,-14,-15,-15,-16,-16,-16,-16,-16,-15,-15,-14,-13,-12,-11,-10,-9,-8,-6,-5,-3,-2,0,2,3,5,6,8,9,10,11,12,13,14,15,15,16,16};
static const signed char dir_y[64] = {0,2,3,5,6,8,9,10,11,12,13,14,15,15,16,16,16,16,16,15,15,14,13,12,11,10,9,8,6,5,3,2,0,-2,-3,-5,-6,-8,-9,-10,-11,-12,-13,-14,-15,-15,-16,-16,-16,-16,-16,-15,-15,-14,-13,-12,-11,-10,-9,-8,-6,-5,-3,-2};
static const unsigned char pocket_x[6] = {TL, TR, TL, TR, TL, TR};
static const unsigned char pocket_y[6] = {TT, TT, 104, 104, TB, TB};
/* pontos das cores 2..7: amarela verde marrom azul rosa preta */
static const unsigned char spot_x[6] = {45, 81, CX, CX, CX, CX};
static const unsigned char spot_y[6] = {150, 150, 150, 104, 72, 38};

static int iabs(int v) { return v < 0 ? -v : v; }
static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    int s = turn == 0 ? score1 : score2;
    if (s < 0) s = 0;
    if (s > 511) s = 511;
    *(volatile unsigned char *)0x0123 = (unsigned char)(s & 0xFF);
    *(volatile unsigned char *)0x0124 = (unsigned char)(s >> 8);
}

static void blip(int period, int frames)
{
    ay_tone(0, period, 9);
    sfx_timer = frames;
}

static unsigned char ball_color(int i)
{
#ifdef MONO
    return bval[i] ? C_RED : C_CUE;
#else
    static const unsigned char cc[8] = {1,3,1,2,3,2,3,2};
    return cc[bval[i]];
#endif
}

static void draw_ball_at(int i, int erase)
{
    int px = bx[i] >> 4, py = by[i] >> 4;
    if (erase) {
#ifdef SG6
        rect(prev_px[i] - 2, prev_py[i] - 4, 5, 8, C_TABLE);
#else
        rect(prev_px[i] - 2, prev_py[i] - 2, 5, 5, C_TABLE);
#endif
        return;
    }
    prev_px[i] = px; prev_py[i] = py;
#ifdef SG6
    /* cor e por celula 2x3: sem cantos, bola de 2x2 elementos */
    rect(px - 2, py - 4, 5, 8, ball_color(i));
#else
    rect(px - 2, py - 2, 5, 5, ball_color(i));
    rect(px - 2, py - 2, 1, 1, C_TABLE);
    rect(px + 2, py - 2, 1, 1, C_TABLE);
    rect(px - 2, py + 2, 1, 1, C_TABLE);
    rect(px + 2, py + 2, 1, 1, C_TABLE);
#endif
#ifndef SG6
    if (bval[i] >= 2) {
        const unsigned char *g = glyph_for('0' + bval[i]);
        int r, c;
        for (r = 0; r < 5; r++)
            for (c = 0; c < 3; c++)
                if (g[r] & (4 >> c))
#ifdef MONO
                    plot(px - 1 + c, py - 2 + r, 1);
#else
                    plot(px - 1 + c, py - 2 + r,
                         ball_color(i) == 1 ? 2 : 1);
#endif
    } else if (bval[i] == 0) {
        rect(px, py, 1, 1, C_POCKET);
    }
#endif
}

static void draw_balls(void)
{
    int i;
    for (i = 0; i < NB; i++)
        if (bactive[i])
            draw_ball_at(i, 0);
}

static void erase_balls(void)
{
    int i;
    for (i = 0; i < NB; i++)
        if (bactive[i])
            draw_ball_at(i, 1);
}

static const char *target_name(void)
{
    static const char *names[8] = {"VERMELHA","COR","AMARELA 2",
        "VERDE 3","MARROM 4","AZUL 5","ROSA 6","PRETA 7"};
    return names[target_kind == 2 ? final_idx + 2 : target_kind];
}

static const char *msg_text(void)
{
    static const char *msgs[10] = {"","CAIU!","FALTA!",
        "SEM TOQUE","BRANCA CAIU","VEZ J2","VEZ J1",
        "CPU","BOLA NA MAO","FINAL"};
    return msgs[msg_code];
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

static void app_num(char *buf, const char *label, int v)
{
    char num[8];
    scat(buf, label); num_to_str(num, v); scat(buf, num);
}

static void draw_hud(void)
{
    char buf[40];
    rect(0, 0, 128, 26, C_BG);
#ifdef SG6
    scopy(buf, ""); app_num(buf, "J1 ", score1);
    app_num(buf, " J2 ", score2);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, ""); app_num(buf, "V", reds_left);
    scat(buf, " "); scat(buf, target_name());
    mini_text(1, 4, buf, C_TXT);
#else
    scopy(buf, ""); app_num(buf, "J1 ", score1);
    if (mode_sel != 0) app_num(buf, "  J2 ", score2);
    app_num(buf, "  VERM ", reds_left);
    draw_text_xy(4, 2, buf, C_TXT, 1);
    scopy(buf, turn == 0 ? "VEZ J1 " :
          mode_sel == 2 ? "VEZ CPU " : "VEZ J2 ");
    scat(buf, target_name());
    app_num(buf, " FORCA ", power);
    draw_text_xy(4, 11, buf, C_TXT, 1);
    scopy(buf, ""); app_num(buf, "BREAK ", break_pts);
    draw_text_xy(84, 20, buf, C_TXT, 1);
#endif
    mirror_score();
}

static void draw_msg(void)
{
    rect(0, 180, 128, 12, C_BG);
    if (msg_code == 0) return;
#ifdef SG6
    mini_text(2, 45, msg_text(), C_TXT);
#else
    draw_text_xy(4, 183, msg_text(), C_TXT, 1);
#endif
}

static void draw_table(void)
{
    int i;
    clear_screen();
    rect(TL - 4, TT - 4, TR - TL + 9, TB - TT + 9, C_CUSH);
    rect(TL, TT, TR - TL + 1, TB - TT + 1, C_TABLE);
    /* linha de baulk e D */
    rect(TL, 150, TR - TL + 1, 1, C_CUSH);
    for (i = 0; i < 64; i += 2) {
        int x = CX + dir_x[i] * 18 / 16;
        int y = 150 + dir_y[i] * 18 / 16;
        if (y <= 150)
            plot(x, y, C_CUSH);
    }
    for (i = 0; i < 6; i++)
        rect(pocket_x[i] - 3, pocket_y[i] - 3, 7, 7, C_POCKET);
    draw_hud();
    draw_msg();
    draw_balls();
}

static void draw_guide(int erase)
{
    int k, x = bx[0] >> 4, y = by[0] >> 4;
    int sx = dir_x[aim_angle] * 3, sy = dir_y[aim_angle] * 3;
    if (!bactive[0]) return;
    for (k = 0; k < 8; k++) {
        x += sx / 16; y += sy / 16;
        if (x > TL && x < TR && y > TT && y < TB)
            rect(x, y, 1, 1, erase ? C_TABLE : C_TXT);
    }
}

static void setup_rack(void)
{
    int i, r, c, idx;
    memset(bvx, 0, sizeof(bvx));
    memset(bvy, 0, sizeof(bvy));
    memset(bactive, 0, sizeof(bactive));
    bval[0] = 0; bactive[0] = 1;
    bx[0] = 54 * 16; by[0] = 140 * 16;
    idx = 1;
    for (r = 0; r < 5; r++)
        for (c = 0; c <= r; c++) {
            if (idx > reds_total) break;
            bval[idx] = 1; bactive[idx] = 1;
            bx[idx] = (CX - r * 3 + c * 6) * 16;
            by[idx] = (64 - r * 5) * 16;
            idx++;
        }
    for (i = 0; i < 6; i++) {
        int b = 16 + i;
        bval[b] = i + 2; bactive[b] = 1;
        bx[b] = spot_x[i] * 16; by[b] = spot_y[i] * 16;
    }
    reds_left = reds_total;
}

static void setup_game(void)
{
    score1 = 0; score2 = 0; break_pts = 0;
    turn = 0; target_kind = 0; final_idx = 0;
    aim_angle = 48; power = 6; winner = -1;
    foul_last = 0; msg_code = 0; shots = 0;
    cpu_wait = 0;
    setup_rack();
    game_state = 2;
    draw_table();
    draw_guide(0);
    sfx_enc();
}

static void draw_title(void)
{
    char buf[32];
    clear_screen();
    draw_line(0, "SNOOKER", C_TXT);
    draw_line(1, "ZX81 - MC 1000", C_TXT);
    draw_line(3, "1 SOLO 2 DOIS 3 CPU", C_TXT);
    scopy(buf, "MODO ");
    scat(buf, mode_sel == 0 ? "SOLO" : mode_sel == 1 ? "DOIS" : "CPU");
    draw_line(4, buf, C_TXT);
    scopy(buf, ""); app_num(buf, "V VERM ", reds_total);
    app_num(buf, " D NIVEL ", level);
    draw_line(5, buf, C_TXT);
    draw_line(7, "H AJUDA", C_TXT);
    draw_line(8, "M COMECA", C_TXT);
    rect(44, 150, 40, 34, C_TABLE);
    rect(62, 158, 5, 5, C_RED);
    rect(62, 176, 5, 5, C_CUE);
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "VERM E COR", C_TXT);
    draw_line(2, "ALTERNADAS", C_TXT);
    draw_line(3, "O P MIRA Q A FORCA", C_TXT);
    draw_line(4, "M TACADA T SAI", C_TXT);
    draw_line(5, "FALTA PONTUA", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static void end_game(void)
{
    game_state = 4;
    if (score1 > score2) winner = 0;
    else if (score2 > score1) winner = 1;
    else winner = 2;
    draw_table();
    rect(14, 78, 100, 42, C_BG);
    draw_line(5, "FIM DO FRAME", C_TXT);
    if (winner == 2)
        draw_line(6, "EMPATE", C_TXT);
    else if (winner == 0)
        draw_line(6, "JOGADOR 1 VENCE", C_TXT);
    else
        draw_line(6, mode_sel == 2 ? "CPU VENCE" : "JOGADOR 2 VENCE",
                  C_TXT);
    draw_line(7, "M TITULO", C_TXT);
    sfx_fanfare();
}

static int spot_free(int x, int y, int self)
{
    int i;
    for (i = 0; i < NB; i++) {
        if (i == self || !bactive[i]) continue;
        if (iabs((bx[i] >> 4) - x) < 6
            && iabs((by[i] >> 4) - y) < 6)
            return 0;
    }
    return 1;
}

static void respot_colour(int b)
{
    int k, x = spot_x[bval[b] - 2], y = spot_y[bval[b] - 2];
    for (k = 0; k < 12; k++) {
        if (spot_free(x, y + k * 6, b)) { y += k * 6; break; }
    }
    bx[b] = x * 16; by[b] = y * 16;
    bvx[b] = 0; bvy[b] = 0; bactive[b] = 1;
}

static void add_score(int who, int pts)
{
    if (who == 0) score1 += pts;
    else score2 += pts;
}

static void resolve_shot(void)
{
    int legal_first, foul, foul_pts, i;
    int was_kind = target_kind;
    shots++;
    legal_first = 0;
    if (was_kind == 0 && first_hit == 1) legal_first = 1;
    if (was_kind == 1 && first_hit >= 2) legal_first = 1;
    if (was_kind == 2 && first_hit == final_idx + 2) legal_first = 1;
    foul = 0; foul_pts = 4;
    if (!legal_first) foul = 1;
    if (cue_potted) foul = 1;
    if (was_kind == 0 && potted_colour > 0) foul = 1;
    if (was_kind == 1 && potted_reds > 0) foul = 1;
    if (was_kind == 2 && potted_colour > 0
        && potted_colour != final_idx + 2) foul = 1;
    if (was_kind == 2 && potted_reds > 0) foul = 1;
    if (first_hit > foul_pts) foul_pts = first_hit;
    if (potted_colour > foul_pts) foul_pts = potted_colour;
    if (was_kind == 2 && final_idx + 2 > foul_pts)
        foul_pts = final_idx + 2;
    if (foul_pts > 7) foul_pts = 7;
    foul_last = foul ? foul_pts : 0;

    /* cores encaçapadas: voltam salvo sequencia final legal */
    for (i = 16; i < NB; i++) {
        if (!bactive[i] && bval[i] > 0) {
            int keep_down = 0;
            if (!foul && was_kind == 2
                && bval[i] == final_idx + 2)
                keep_down = 1;
            if (!keep_down && !(was_kind == 2 && !foul
                                && bval[i] < final_idx + 2))
                respot_colour(i);
        }
    }
    reds_left = 0;
    for (i = 1; i <= 15; i++)
        if (bactive[i]) reds_left++;

    if (foul) {
        msg_code = cue_potted ? 4 : first_hit == 0 ? 3 : 2;
        if (mode_sel == 0) {
            score1 -= foul_pts;
            if (score1 < 0) score1 = 0;
        } else {
            add_score(1 - turn, foul_pts);
            turn = 1 - turn;
        }
        break_pts = 0;
        /* alvo seguinte */
        if (reds_left == 0 && was_kind != 2) {
            target_kind = 2;
            if (was_kind == 0) final_idx = 0;
            msg_code = 9;
        } else if (was_kind == 1) {
            target_kind = reds_left > 0 ? 0 : 2;
            if (reds_left == 0) final_idx = 0;
        }
        if (was_kind == 2 && final_idx == 5) {
            if (cue_potted) {
                bactive[0] = 1; bx[0] = 54 * 16; by[0] = 140 * 16;
            }
            end_game();
            return;
        }
        sfx_bad();
    } else if (potted_count > 0) {
        int pts = 0;
        if (was_kind == 0) pts = potted_reds;
        else pts = potted_colour;
        add_score(turn, pts);
        break_pts += pts;
        msg_code = 1;
        if (was_kind == 0) {
            target_kind = 1;
        } else if (was_kind == 1) {
            if (reds_left > 0) target_kind = 0;
            else { target_kind = 2; final_idx = 0; msg_code = 9; }
        } else {
            final_idx++;
            if (final_idx > 5) { end_game(); return; }
        }
        sfx_ok();
    } else {
        msg_code = 0;
        break_pts = 0;
        if (mode_sel != 0) turn = 1 - turn;
        if (was_kind == 1 && reds_left == 0) {
            target_kind = 2; final_idx = 0; msg_code = 9;
        } else if (was_kind == 1) {
            target_kind = 0;
        }
    }
    if (cue_potted) {
        bactive[0] = 1; bvx[0] = 0; bvy[0] = 0;
        bx[0] = 54 * 16; by[0] = 140 * 16;
        if (mode_sel == 2 && turn == 1) {
            game_state = 2; cpu_wait = 40;
        } else {
            game_state = 5; msg_code = 8;
        }
    } else {
        game_state = 2;
        cpu_wait = 40;
    }
    if (mode_sel != 0 && msg_code == 0)
        msg_code = turn == 0 ? 6 : mode_sel == 2 ? 7 : 5;
    draw_table();
    if (game_state == 2) draw_guide(0);
}

static void shoot(void)
{
    int speed = 18 + power * 11;
    bvx[0] = dir_x[aim_angle] * speed / 16;
    bvy[0] = dir_y[aim_angle] * speed / 16;
    first_hit = 0; potted_reds = 0; potted_colour = 0;
    potted_count = 0; cue_potted = 0;
    msg_code = 0;
    game_state = 3;
    draw_msg();
    blip(220, 2);
}

static int near_pocket(int px, int py)
{
    int i;
    for (i = 0; i < 6; i++) {
        int dx = px - pocket_x[i], dy = py - pocket_y[i];
        if (dx * dx + dy * dy <= 36)
            return 1;
    }
    return 0;
}

static void physics_frame(void)
{
    int sub, i, j, moving;
    erase_balls();
    for (sub = 0; sub < 4; sub++) {
        int *px = bx, *py = by, *pvx = bvx, *pvy = bvy;
        for (i = 0; i < NB; i++, px++, py++, pvx++, pvy++) {
            int x, y;
            if (!bactive[i] || (*pvx == 0 && *pvy == 0)) continue;
            *px += *pvx / 4; *py += *pvy / 4;
            x = *px >> 4; y = *py >> 4;
            if (near_pocket(x, y)) {
                bactive[i] = 0; *pvx = 0; *pvy = 0;
                if (i == 0) cue_potted = 1;
                else {
                    potted_count++;
                    if (bval[i] == 1) potted_reds++;
                    else if (bval[i] > potted_colour)
                        potted_colour = bval[i];
                }
                blip(160, 3);
                continue;
            }
            if (x < TL + 2) { *px = (TL + 2) * 16; *pvx = -*pvx * 3 / 4; }
            if (x > TR - 2) { *px = (TR - 2) * 16; *pvx = -*pvx * 3 / 4; }
            if (y < TT + 2) { *py = (TT + 2) * 16; *pvy = -*pvy * 3 / 4; }
            if (y > TB - 2) { *py = (TB - 2) * 16; *pvy = -*pvy * 3 / 4; }
        }
        for (i = 0; i < NB; i++) {
            if (!bactive[i]) continue;
            for (j = i + 1; j < NB; j++) {
                int dx, dy, d2, dist, nx, ny, rel, push;
                if (!bactive[j]) continue;
                if (bvx[i] == 0 && bvy[i] == 0
                    && bvx[j] == 0 && bvy[j] == 0) continue;
                dx = bx[j] - bx[i]; dy = by[j] - by[i];
                if (dx > 80 || dx < -80 || dy > 80 || dy < -80)
                    continue;
                d2 = (dx / 4) * (dx / 4) + (dy / 4) * (dy / 4);
                if (d2 >= 400 || d2 == 0) continue;
                dist = iabs(dx) > iabs(dy)
                    ? iabs(dx) + iabs(dy) / 2
                    : iabs(dy) + iabs(dx) / 2;
                nx = dx * 16 / dist; ny = dy * 16 / dist;
                rel = ((bvx[i] - bvx[j]) * nx
                       + (bvy[i] - bvy[j]) * ny) / 16;
                if (rel > 0) {
                    int ix = rel * nx / 16, iy = rel * ny / 16;
                    bvx[i] -= ix; bvy[i] -= iy;
                    bvx[j] += ix; bvy[j] += iy;
                    if (first_hit == 0 && i == 0)
                        first_hit = bval[j];
                    blip(320, 1);
                }
                push = (80 - dist) / 2 + 1;
                bx[i] -= nx * push / 16; by[i] -= ny * push / 16;
                bx[j] += nx * push / 16; by[j] += ny * push / 16;
            }
        }
    }
    moving = 0;
    for (i = 0; i < NB; i++) {
        if (!bactive[i]) continue;
        bvx[i] = bvx[i] * 31 / 32; bvy[i] = bvy[i] * 31 / 32;
        if (iabs(bvx[i]) < 4) bvx[i] = 0;
        if (iabs(bvy[i]) < 4) bvy[i] = 0;
        if (bvx[i] != 0 || bvy[i] != 0) moving = 1;
    }
    draw_balls();
    if (!moving) resolve_shot();
}

/* computador: bola legal mais perto, cacapa mais perto dela,
 * mira na bola fantasma; erro conforme o nivel. */
static void cpu_aim(void)
{
    int i, p, bi = -1, bd = 30000, bp = 0;
    int tx, ty, dx, dy, dist, gx, gy, vx, vy, a, best;
    for (i = 1; i < NB; i++) {
        int legal = 0, d;
        if (!bactive[i]) continue;
        if (target_kind == 0 && bval[i] == 1) legal = 1;
        if (target_kind == 1 && bval[i] >= 2) legal = 1;
        if (target_kind == 2 && bval[i] == final_idx + 2) legal = 1;
        if (!legal) continue;
        d = iabs((bx[i] - bx[0]) >> 4) + iabs((by[i] - by[0]) >> 4);
        if (d < bd) { bd = d; bi = i; }
    }
    if (bi < 0) return;
    tx = bx[bi] >> 4; ty = by[bi] >> 4;
    bd = 30000;
    for (p = 0; p < 6; p++) {
        int d = iabs(pocket_x[p] - tx) + iabs(pocket_y[p] - ty);
        if (d < bd) { bd = d; bp = p; }
    }
    dx = pocket_x[bp] - tx; dy = pocket_y[bp] - ty;
    dist = iabs(dx) + iabs(dy) + 1;
    gx = tx - dx / 4;
    gy = ty - dy / 4;
    vx = (gx - (bx[0] >> 4)) / 4; vy = (gy - (by[0] >> 4)) / 4;
    best = -30000;
    for (a = 0; a < 64; a++) {
        int d = vx * dir_x[a] + vy * dir_y[a];
        if (d > best) { best = d; aim_angle = a; }
    }
    if (level == 1) aim_angle += (int)(rnd() % 5) - 2;
    else if (level == 2) aim_angle += (int)(rnd() % 3) - 1;
    aim_angle &= 63;
    power = 4 + (iabs(vx) + iabs(vy)) / 7 + dist / 40;
    if (power > 10) power = 10;
    if (power < 3) power = 3;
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
    game_state = 0; mode_sel = 2; reds_total = 10; level = 2;
    turn = 0; score1 = 0; score2 = 0; break_pts = 0;
    target_kind = 0; final_idx = 0; reds_left = 10;
    aim_angle = 48; power = 6; winner = -1;
    foul_last = 0; msg_code = 0; shots = 0;
    first_hit = 0; potted_reds = 0; potted_colour = 0;
    potted_count = 0; cue_potted = 0; cpu_wait = 0;
    sfx_timer = 0; rng_state = 0xACE1;
    setup_rack();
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
        rng_state += ticks;
        if (sfx_timer > 0 && --sfx_timer == 0)
            ay_tone(0, 0, 0);
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1; draw_help();
            } else if (ev_char >= '1' && ev_char <= '3') {
                mode_sel = ev_char - '1';
                draw_title(); sfx_ok();
            } else if (ev_char == 'V') {
                reds_total = reds_total == 6 ? 10 :
                             reds_total == 10 ? 15 : 6;
                draw_title(); sfx_ok();
            } else if (ev_char == 'D') {
                level = level % 3 + 1;
                draw_title(); sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0; draw_title();
            }
        } else if (game_state == 3) {
            physics_frame();
        } else if (game_state == 5) {
            int nx = bx[0] >> 4, ny = by[0] >> 4, moved = 0;
            if (input & MOVE_LEFT) { nx--; moved = 1; }
            if (input & MOVE_RIGHT) { nx++; moved = 1; }
            if (input & MOVE_UP) { ny--; moved = 1; }
            if (input & MOVE_DOWN) { ny++; moved = 1; }
            if (moved) {
                int dx = nx - CX, dy = ny - 150;
                if (ny <= 150 && dx * dx + dy * dy <= 324
                    && spot_free(nx, ny, 0)) {
                    draw_ball_at(0, 1);
                    bx[0] = nx * 16; by[0] = ny * 16;
                    draw_table();
                }
            }
            if (ev_char == 'M' || ev_char == '\\'
                || ev_char == '[' || ev_char == '9'
                || ((input & MOVE_FIRE)
                    && !(prev_input & MOVE_FIRE))) {
                game_state = 2; msg_code = 0;
                draw_table(); draw_guide(0);
            }
        } else if (game_state == 2) {
            if (mode_sel == 2 && turn == 1) {
                if (cpu_wait > 0) {
                    if (--cpu_wait == 20) {
                        cpu_aim();
                        draw_table(); draw_guide(0);
                    }
                } else {
                    shoot();
                }
            } else if (ev_char == 'T') {
                game_state = 0;
                ay_tone(0, 0, 0);
                draw_title();
            } else {
                int changed = 0;
                if (input & (MOVE_LEFT | MOVE_RIGHT))
                    draw_guide(1);
                if (input & MOVE_LEFT) {
                    aim_angle = (aim_angle + 63) & 63; changed = 1;
                }
                if (input & MOVE_RIGHT) {
                    aim_angle = (aim_angle + 1) & 63; changed = 1;
                }
                if ((input & MOVE_UP)
                    && !(prev_input & MOVE_UP)) {
                    if (power < 10) power++;
                    changed = 1;
                }
                if ((input & MOVE_DOWN)
                    && !(prev_input & MOVE_DOWN)) {
                    if (power > 1) power--;
                    changed = 1;
                }
                if (changed) {
                    draw_hud(); draw_balls(); draw_guide(0);
                }
                if (ev_char == 'M' || ev_char == '\\'
                    || ev_char == '[' || ev_char == '9'
                    || ((input & MOVE_FIRE)
                        && !(prev_input & MOVE_FIRE))) {
                    draw_guide(1);
                    draw_balls();
                    shoot();
                }
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
