/*
 * CRIBBAGE MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do cribbage de dois
 * jogadores (voce contra a CPU), meta 121: descarte de
 * duas cartas para o crib do dealer, vira com "his heels"
 * (valete virado = 2 para o dealer), pegging ate 31 (15 e
 * 31 valem 2, pares/trincas/quadras, sequencias, ultima
 * carta/"go") e contagem na ordem mao do nao-dealer, mao
 * do dealer, crib (quinzes, pares, sequencias, flush - no
 * crib so com as cinco - e "nobs").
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
    if (w <= 0 || h <= 0)
        return;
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

static void ay_init(void)
{
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
}

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(0, period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0, 0);
}

static const short sfx_notes[5][8] = {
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
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

/* ---------------- o jogo ----------------------------------------
 * Cribbage classico de dois jogadores (voce contra a CPU),
 * meta 121: seis cartas para cada um, cada um descarta duas
 * para o crib do dealer, vira-se a carta inicial (valete
 * virado = "his heels", 2 pontos para o dealer), pegging
 * alternado somando ate 31 (15 e 31 valem 2, pares/trincas/
 * quadras 2/6/12, sequencias de 3+ o comprimento, ultima
 * carta ou "go" 1), e contagem nesta ordem: mao de quem nao
 * deu, mao do dealer, crib (quinzes, pares, sequencias,
 * flush - no crib so com as cinco - e "nobs", valete do
 * naipe da vira, 1). Quem bater 121 em qualquer fase vence
 * na hora; a contagem para onde estiver. Carta: 0-51,
 * naipe = c/13 (0 espadas, 1 copas, 2 ouros, 3 paus),
 * valor = c%13+1 (1 as, 11 valete, 12 dama, 13 rei); no
 * pegging e nos quinzes, figura vale 10. */

/* estados: 0 titulo 1 ajuda 2 distribuir 3 descarte
 * 4 pegging 5 contagem 6 fim */
int game_state;
int peg_p, peg_c, dealer, hand_no, starter, turn;
int wins, losses, games, illegal, cursor;
int player_hand[6], cpu_hand[6];
int player_cards[4], cpu_cards[4], crib[4];
int discard[6], played_p[4], played_c[4];
int peg_seq[8], peg_len, peg_total;
int show_step, show_points[3], show_break[5], show_owner;
int last_points, last_who, heels, pending_end;
int score;
int deck[52], deck_pos;
static int cpu_timer;
static unsigned int rng_state;

static int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0xFFU);
}

static void shuffle_deck(void)
{
    int i, j, t;
    for (i = 0; i < 52; i++)
        deck[i] = i;
    for (i = 51; i > 0; i--) {
        j = rng_next() % (i + 1);
        t = deck[i]; deck[i] = deck[j]; deck[j] = t;
    }
    deck_pos = 0;
}

static int card_rank(int c) { return c % 13 + 1; }
static int card_suit(int c) { return c / 13; }
static int card_val(int c)
{
    int r = card_rank(c);
    return r > 10 ? 10 : r;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)peg_p;
    *(volatile unsigned char *)0x0124 = (unsigned char)peg_c;
    score = peg_p;
}

static void add_points(int who, int pts)
{
    if (pts <= 0)
        return;
    last_points = pts;
    last_who = who;
    if (who == 0)
        peg_p += pts;
    else
        peg_c += pts;
    if (peg_p >= 121 || peg_c >= 121)
        pending_end = 1;
    mirror_score();
}

/* ---- contagem: quinzes, pares e sequencias de n cartas ---- */
static int score_core(int *all, int n, int *brk)
{
    int cnt[14], vals[5], ranks[5];
    int i, j, mask, sum, bits, r, seg, prod;
    brk[0] = 0; brk[1] = 0; brk[2] = 0;
    for (i = 0; i < n; i++) {
        vals[i] = card_val(all[i]);
        ranks[i] = card_rank(all[i]);
    }
    for (mask = 1; mask < (1 << n); mask++) {
        sum = 0; bits = 0;
        for (i = 0; i < n; i++)
            if (mask & (1 << i)) {
                sum += vals[i];
                bits++;
            }
        if (bits >= 2 && sum == 15)
            brk[0] += 2;
    }
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (ranks[i] == ranks[j])
                brk[1] += 2;
    for (r = 0; r < 14; r++)
        cnt[r] = 0;
    for (i = 0; i < n; i++)
        cnt[ranks[i]]++;
    r = 1;
    while (r <= 13) {
        if (cnt[r] == 0) { r++; continue; }
        seg = 0; prod = 1;
        while (r <= 13 && cnt[r] > 0) {
            seg++; prod *= cnt[r]; r++;
        }
        if (seg >= 3)
            brk[2] += seg * prod;
    }
    return brk[0] + brk[1] + brk[2];
}

static int flush4(int *cards)
{
    return card_suit(cards[0]) == card_suit(cards[1])
        && card_suit(cards[0]) == card_suit(cards[2])
        && card_suit(cards[0]) == card_suit(cards[3]);
}

/* mao/crib: 4 cartas + vira; brk 0 quinzes 1 pares
 * 2 sequencias 3 flush 4 nobs */
static int score_cards(int *cards, int is_crib, int *brk)
{
    int all[5], i, total;
    for (i = 0; i < 4; i++)
        all[i] = cards[i];
    all[4] = starter;
    total = score_core(all, 5, brk);
    brk[3] = 0; brk[4] = 0;
    if (flush4(cards)) {
        if (card_suit(starter) == card_suit(cards[0]))
            brk[3] = 5;
        else if (!is_crib)
            brk[3] = 4;
    }
    for (i = 0; i < 4; i++)
        if (card_rank(cards[i]) == 11
            && card_suit(cards[i]) == card_suit(starter))
            brk[4] = 1;
    return total + brk[3] + brk[4];
}

/* valor de guardar 4 cartas, sem a vira (descarte da CPU) */
static int score_keep4(int *cards)
{
    int brk[5];
    return score_core(cards, 4, brk) + (flush4(cards) ? 4 : 0);
}

/* CPU descarta as duas que maximizam a mao guardada, com
 * ajuste simples pelo crib: par ou quinze descartado vale
 * +2 se o crib e dela, -2 se e do jogador. */
static void cpu_choose_discards(void)
{
    int i, j, k, n, keep[4], val, best, bi, bj;
    best = -1000; bi = 0; bj = 1;
    for (i = 0; i < 6; i++)
        for (j = i + 1; j < 6; j++) {
            n = 0;
            for (k = 0; k < 6; k++)
                if (k != i && k != j)
                    keep[n++] = cpu_hand[k];
            val = score_keep4(keep);
            k = 0;
            if (card_rank(cpu_hand[i]) == card_rank(cpu_hand[j]))
                k += 2;
            if (card_val(cpu_hand[i]) + card_val(cpu_hand[j]) == 15)
                k += 2;
            val += dealer == 1 ? k : -k;
            if (val > best) {
                best = val; bi = i; bj = j;
            }
        }
    n = 0;
    for (k = 0; k < 6; k++)
        if (k != bi && k != bj)
            cpu_cards[n++] = cpu_hand[k];
    crib[2] = cpu_hand[bi];
    crib[3] = cpu_hand[bj];
}

/* ---- pegging ---- */
static int peg_pts_sim(int c)
{
    int i, k, pts, total, mn, mx, dup, same, rank;
    rank = card_rank(c);
    total = peg_total + card_val(c);
    pts = 0;
    if (total == 15 || total == 31)
        pts += 2;
    same = 1;
    for (i = peg_len - 1; i >= 0; i--) {
        if (peg_seq[i] == rank)
            same++;
        else
            break;
    }
    if (same >= 2)
        pts += same * (same - 1);
    for (k = peg_len + 1; k >= 3; k--) {
        mn = 14; mx = 0; dup = 0;
        for (i = peg_len + 1 - k; i < peg_len; i++) {
            int j;
            if (peg_seq[i] < mn) mn = peg_seq[i];
            if (peg_seq[i] > mx) mx = peg_seq[i];
            for (j = i + 1; j < peg_len; j++)
                if (peg_seq[i] == peg_seq[j])
                    dup = 1;
            if (peg_seq[i] == rank)
                dup = 1;
        }
        if (rank < mn) mn = rank;
        if (rank > mx) mx = rank;
        if (!dup && mx - mn == k - 1) {
            pts += k;
            break;
        }
    }
    return pts;
}

/* limit 31: pode jogar agora; 99: ainda tem carta */
static int can_play(int who, int limit)
{
    int i, c;
    for (i = 0; i < 4; i++) {
        if (who == 0 ? played_p[i] : played_c[i])
            continue;
        c = who == 0 ? player_cards[i] : cpu_cards[i];
        if (peg_total + card_val(c) <= limit)
            return 1;
    }
    return 0;
}

static void draw_scene(void);
static void enter_show(void);

static void play_card(int who, int idx)
{
    int c, pts, other;
    c = who == 0 ? player_cards[idx] : cpu_cards[idx];
    pts = peg_pts_sim(c);
    if (who == 0)
        played_p[idx] = 1;
    else
        played_c[idx] = 1;
    peg_seq[peg_len++] = card_rank(c);
    peg_total += card_val(c);
    last_points = 0;
    add_points(who, pts);
    cpu_timer = 0;
    if (pending_end) {
        draw_scene();
        sfx_fanfare();
        return;
    }
    other = 1 - who;
    if (!can_play(0, 99) && !can_play(1, 99)) {
        if (peg_total < 31)
            add_points(who, 1);         /* ultima carta */
        if (pending_end) {
            draw_scene();
            sfx_fanfare();
            return;
        }
        enter_show();
        return;
    }
    if (peg_total == 31) {
        peg_len = 0;
        peg_total = 0;
        turn = can_play(other, 99) ? other : who;
    } else if (can_play(other, 31)) {
        turn = other;
    } else if (can_play(who, 31)) {
        turn = who;                     /* outro deu "go" */
    } else {
        add_points(who, 1);             /* go */
        if (pending_end) {
            draw_scene();
            sfx_fanfare();
            return;
        }
        peg_len = 0;
        peg_total = 0;
        turn = can_play(other, 99) ? other : who;
    }
    draw_scene();
    if (pts > 0)
        sfx_ok();
    else
        beep(256, 6, 1);
}

static void cpu_pegging_move(void)
{
    int i, best, bi, pts;
    best = -1; bi = -1;
    for (i = 0; i < 4; i++) {
        if (played_c[i])
            continue;
        if (peg_total + card_val(cpu_cards[i]) > 31)
            continue;
        pts = peg_pts_sim(cpu_cards[i]);
        if (pts > best) {
            best = pts; bi = i;
        }
    }
    if (bi >= 0)
        play_card(1, bi);
}

static void player_play(int idx)
{
    if (turn != 0 || pending_end)
        return;
    if (played_p[idx]
        || peg_total + card_val(player_cards[idx]) > 31) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    }
    cursor = idx;
    play_card(0, idx);
}

/* ---- contagem ---- */
static void compute_show_step(void)
{
    int pts;
    if (show_step == 0)
        show_owner = 1 - dealer;
    else
        show_owner = dealer;
    if (show_step == 2)
        pts = score_cards(crib, 1, show_break);
    else if (show_owner == 0)
        pts = score_cards(player_cards, 0, show_break);
    else
        pts = score_cards(cpu_cards, 0, show_break);
    show_points[show_step] = pts;
    last_points = 0;
    add_points(show_owner, pts);
    draw_scene();
    if (pending_end)
        sfx_fanfare();
    else
        sfx_ok();
}

static void enter_show(void)
{
    game_state = 5;
    show_step = 0;
    compute_show_step();
}

static void new_hand(void);
static void end_game(void);

static void show_advance(void)
{
    if (pending_end) {
        end_game();
        return;
    }
    if (show_step < 2) {
        show_step++;
        compute_show_step();
    } else {
        dealer = 1 - dealer;
        new_hand();
    }
}

/* ---- fluxo ---- */
static void new_hand(void)
{
    int i;
    hand_no++;
    cursor = 0;
    cpu_timer = 0;
    pending_end = 0;
    heels = 0;
    last_points = 0;
    show_step = 0;
    peg_len = 0;
    peg_total = 0;
    for (i = 0; i < 6; i++) {
        discard[i] = 0;
        if (i < 4) {
            played_p[i] = 0;
            played_c[i] = 0;
        }
        if (i < 3)
            show_points[i] = 0;
    }
    shuffle_deck();
    game_state = 2;
    mirror_score();
    draw_scene();
}

static void start_game(void)
{
    peg_p = 0;
    peg_c = 0;
    dealer = 0;
    hand_no = 0;
    wins = 0;
    losses = 0;
    illegal = 0;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    new_hand();
}

static void deal(void)
{
    int i;
    for (i = 0; i < 6; i++) {
        player_hand[i] = deck[i];
        cpu_hand[i] = deck[6 + i];
        discard[i] = 0;
    }
    deck_pos = 12;
    cursor = 0;
    game_state = 3;
    draw_scene();
    sfx_enc();
}

static int count_marks(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < 6; i++)
        if (discard[i])
            n++;
    return n;
}

static void toggle_discard(int i)
{
    cursor = i;
    if (discard[i])
        discard[i] = 0;
    else if (count_marks() >= 2) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    } else
        discard[i] = 1;
    draw_scene();
    sfx_ok();
}

static void confirm_discard(void)
{
    int i, n, m;
    if (count_marks() != 2) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    }
    n = 0; m = 0;
    for (i = 0; i < 6; i++) {
        if (discard[i])
            crib[m++] = player_hand[i];
        else
            player_cards[n++] = player_hand[i];
    }
    cpu_choose_discards();
    starter = deck[deck_pos++];
    heels = 0;
    last_points = 0;
    if (card_rank(starter) == 11) {
        heels = 2;
        add_points(dealer, 2);          /* his heels */
    }
    for (i = 0; i < 4; i++) {
        played_p[i] = 0;
        played_c[i] = 0;
    }
    peg_len = 0;
    peg_total = 0;
    turn = 1 - dealer;                  /* nao-dealer sai */
    cursor = 0;
    cpu_timer = 0;
    game_state = 4;
    draw_scene();
    if (pending_end)
        sfx_fanfare();
    else if (heels)
        sfx_enc();
    else
        sfx_ok();
}

static void end_game(void)
{
    games++;
    if (peg_p >= 121)
        wins++;
    else if (peg_c >= 121)
        losses++;
    game_state = 6;
    mirror_score();
    draw_scene();
    if (peg_p >= 121)
        sfx_fanfare();
    else if (peg_c >= 121)
        sfx_doom();
    else
        sfx_ok();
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
    int r = card_rank(c);
    if (r == 10) {
        scopy(buf, "10");
        return;
    }
    buf[0] = "A23456789JQK"[r < 10 ? r - 1 : r - 2];
    buf[1] = 0;
}

#ifndef SG6
static void txt_at(int x, int y, const char *s, unsigned char c)
{
    draw_text_xy(x, y, s, c, 1);
}

static void draw_card_xy(int c, int x, int y, int hidden)
{
    char buf[4];
    int suit, i, j;
    unsigned char ink;
    suit = card_suit(c);
#ifdef MONO
    ink = C_PIP;
#else
    ink = (suit == 1 || suit == 2) ? C_PIP : C_DIM;
#endif
    rect(x, y, 18, 28, ink);
    rect(x + 1, y + 1, 16, 26, C_FACE);
    if (hidden) {
        rect(x + 3, y + 3, 12, 22, C_DIM);
        for (j = 0; j < 5; j++)
            for (i = 0; i < 3; i++)
                if ((i + j) % 2 == 0)
                    rect(x + 4 + i * 4, y + 4 + j * 4, 3, 3,
                         C_FACE);
        return;
    }
    rank_str(buf, c);
    txt_at(x + 2, y + 2, buf, ink);
    txt_at(x + 18 - 2 - slen(buf) * 4, y + 21, buf, ink);
    /* naipe desenhado no centro, retangulos por tabela */
    {
        static const unsigned char pips[4][16] = {
            {8,9,2,2, 6,11,6,3, 8,14,2,3, 0,0,0,0},
            {5,10,3,3, 10,10,3,3, 6,13,6,2, 8,15,2,2},
            {8,10,2,2, 6,12,6,2, 8,14,2,2, 0,0,0,0},
            {8,9,3,3, 5,12,3,3, 10,12,3,3, 8,15,2,2}
        };
        for (i = 0; i < 4; i++)
            if (pips[suit][i * 4 + 2])
                rect(x + pips[suit][i * 4],
                     y + pips[suit][i * 4 + 1],
                     pips[suit][i * 4 + 2],
                     pips[suit][i * 4 + 3], ink);
    }
}

static void peg_bars(int y)
{
    int i, w;
    for (i = 0; i < 2; i++) {
        txt_at(2, y + i * 8, i ? "C" : "V", C_TXT);
        rect(10, y + i * 8, 104, 5, C_DIM);
        w = (i ? peg_c : peg_p) * 104 / 121;
        if (w > 104) w = 104;
        rect(10, y + i * 8, w, 5, i ? C_TXT : C_MARK);
    }
}

static void buf_num(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void hud(void)
{
    char buf[40];
    buf[0] = 0;
    buf_num(buf, "VOCE ", peg_p);
    buf_num(buf, " CPU ", peg_c);
    buf_num(buf, " MAO ", hand_no);
    txt_at(2, 2, buf, C_TXT);
    txt_at(92, 2, dealer == 0 ? "D:VOCE" : "D:CPU", C_TXT);
}

static void draw_scene(void)
{
    char buf[44], num[10];
    int i;
    clear_screen();
    if (game_state == 6) {
        draw_line(0, "FIM DE JOGO", C_TXT);
        if (peg_p >= 121)
            draw_line(2, "VOCE VENCEU!", C_TXT);
        else if (peg_c >= 121)
            draw_line(2, "CPU VENCEU", C_TXT);
        else
            draw_line(2, "SESSAO ENCERRADA", C_TXT);
        buf[0] = 0; buf_num(buf, "VOCE ", peg_p);
        draw_line(4, buf, C_TXT);
        buf[0] = 0; buf_num(buf, "CPU ", peg_c);
        draw_line(5, buf, C_TXT);
        buf[0] = 0; buf_num(buf, "MAOS ", hand_no);
        draw_line(6, buf, C_TXT);
        peg_bars(130);
        draw_line(11, "M OU FOGO VOLTA", C_TXT);
        return;
    }
    hud();
    if (game_state == 2) {
        draw_line(2, "CRIBBAGE", C_TXT);
        buf[0] = 0; buf_num(buf, "MAO ", hand_no);
        draw_line(4, buf, C_TXT);
        draw_line(5, dealer == 0 ? "VOCE DA"
                                 : "CPU DA", C_TXT);
        draw_small_centered(112, dealer == 0
                            ? "CRIB E SEU" : "CRIB E DA CPU");
        draw_small_centered(128, "META 121");
        draw_small_centered(150, "ENTER DISTRIBUI");
        return;
    }
    if (game_state == 3) {
        for (i = 0; i < 6; i++)
            draw_card_xy(cpu_hand[i], 4 + i * 20, 16, 1);
        draw_small_centered(50, dealer == 0
                            ? "DESCARTE 2 P/ SEU CRIB"
                            : "DESCARTE 2 P/ CRIB CPU");
        for (i = 0; i < 6; i++) {
            draw_card_xy(player_hand[i], 4 + i * 20, 62, 0);
            num_to_str(num, i + 1);
            txt_at(11 + i * 20, 93, num, C_TXT);
            if (discard[i])
                rect(4 + i * 20, 91, 18, 2, C_MARK);
        }
        if (cursor < 6)
            rect(4 + cursor * 20, 98, 18, 2, C_TXT);
        else
            rect(44, 112, 40, 2, C_TXT);
        buf[0] = 0; buf_num(buf, "MARCADAS ", count_marks());
        scat(buf, "/2");
        draw_small_centered(106, buf);
        draw_small_centered(120, "1-6 MARCA ENTER");
        return;
    }
    if (game_state == 4) {
        txt_at(2, 12, "VIRA", C_TXT);
        draw_card_xy(starter, 2, 20, 0);
        for (i = 0; i < 4; i++)
            draw_card_xy(cpu_cards[i], 28 + i * 24, 20,
                         !played_c[i]);
        buf[0] = 0; buf_num(buf, "TOTAL ", peg_total);
        if (last_points > 0)
            buf_num(buf, last_who == 0 ? "  VOCE +" : "  CPU +",
                    last_points);
        if (heels && peg_len == 0 && peg_total == 0)
            scat(buf, "  HEELS +2");
        draw_small_centered(60, buf);
        for (i = 0; i < 4; i++) {
            if (played_p[i])
                rect(28 + i * 24, 86, 18, 28, C_DIM);
            else
                draw_card_xy(player_cards[i], 28 + i * 24, 86, 0);
            num_to_str(num, i + 1);
            txt_at(35 + i * 24, 117, num, C_TXT);
        }
        rect(28 + cursor * 24, 123, 18, 2, C_TXT);
        if (pending_end)
            draw_small_centered(132, "121! ENTER FECHA");
        else if (turn == 0)
            draw_small_centered(132, "SUA VEZ: 1-4 JOGA");
        else
            draw_small_centered(132, "CPU JOGANDO...");
        peg_bars(148);
        return;
    }
    /* contagem */
    draw_small_centered(14, show_step == 2 ? "CRIB"
                        : show_owner == 0 ? "SUA MAO"
                                          : "MAO DA CPU");
    for (i = 0; i < 4; i++)
        draw_card_xy(show_step == 2 ? crib[i]
                     : show_owner == 0 ? player_cards[i]
                                       : cpu_cards[i],
                     4 + i * 24, 24, 0);
    draw_card_xy(starter, 100, 24, 0);
    buf[0] = 0;
    buf_num(buf, "QUINZES ", show_break[0]);
    buf_num(buf, " PARES ", show_break[1]);
    draw_small_centered(64, buf);
    buf[0] = 0;
    buf_num(buf, "SEQ ", show_break[2]);
    buf_num(buf, " FLUSH ", show_break[3]);
    buf_num(buf, " NOBS ", show_break[4]);
    draw_small_centered(76, buf);
    buf[0] = 0;
    buf_num(buf, "+", show_points[show_step]);
    scat(buf, show_owner == 0 ? " P/ VOCE" : " P/ CPU");
    draw_line(6, buf, C_TXT);
    peg_bars(128);
    draw_small_centered(152, pending_end ? "121! ENTER FECHA"
                                         : "ENTER CONTINUA");
}
#else /* SG6: cartas e HUD em blocos, fonte mini 3x3 */
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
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
    suit = card_suit(c);
    ink = (suit == 1 || suit == 2) ? C_PIP : 4;
    rank_str(buf, c);
    draw_text_xy(x + 1, y + 1, buf, ink, 1);
    if (hgt >= 10)
        rect_el(x + 4, y + 8, 2, 2, ink);
}

static void peg_bars_sg(int y)
{
    int w;
    mini_text(0, y, "V", C_TXT);
    w = peg_p * 52 / 121;
    if (w > 52) w = 52;
    rect_el(5, y, w, 2, C_MARK);
    mini_text(0, y + 4, "C", C_TXT);
    w = peg_c * 52 / 121;
    if (w > 52) w = 52;
    rect_el(5, y + 4, w, 2, C_TXT);
}

static void hud_sg(void)
{
    char buf[24], num[10];
    scopy(buf, "V");
    num_to_str(num, peg_p); scat(buf, num);
    scat(buf, " C");
    num_to_str(num, peg_c); scat(buf, num);
    scat(buf, " M");
    num_to_str(num, hand_no); scat(buf, num);
    scat(buf, dealer == 0 ? " DV" : " DC");
    mini_text(1, 0, buf, C_TXT);
}

static void draw_scene(void)
{
    char buf[28], num[10];
    int i;
    clear_screen();
    if (game_state == 6) {
        draw_line(0, "FIM", C_TXT);
        draw_line(2, peg_p >= 121 ? "VOCE VENCEU"
                     : peg_c >= 121 ? "CPU VENCEU" : "ENCERRADO",
                  C_TXT);
        scopy(buf, "V");
        num_to_str(num, peg_p); scat(buf, num);
        scat(buf, " C");
        num_to_str(num, peg_c); scat(buf, num);
        draw_line(4, buf, C_TXT);
        peg_bars_sg(34);
        draw_small_centered(42, "M OU FOGO");
        return;
    }
    hud_sg();
    if (game_state == 2) {
        draw_line(1, "CRIBBAGE", C_TXT);
        scopy(buf, "MAO ");
        num_to_str(num, hand_no); scat(buf, num);
        draw_line(3, buf, C_TXT);
        draw_small_centered(28, dealer == 0 ? "VOCE DA"
                                            : "CPU DA");
        peg_bars_sg(34);
        draw_small_centered(43, "ENTER DA");
        return;
    }
    if (game_state == 3) {
        for (i = 0; i < 6; i++)
            draw_card_sg(cpu_hand[i], 2 + i * 10, 4, 1, 8);
        mini_text(8, 14, dealer == 0 ? "SEU CRIB" : "CRIB CPU",
                  C_TXT);
        for (i = 0; i < 6; i++) {
            draw_card_sg(player_hand[i], 2 + i * 10, 19, 0, 13);
            if (discard[i])
                rect_el(2 + i * 10, 33, 9, 2, C_MARK);
        }
        if (cursor < 6)
            rect_el(2 + cursor * 10, 36, 9, 1, C_TXT);
        else
            rect_el(24, 36, 16, 1, C_TXT);
        mini_text(12, 39, "1 6 DESCARTA", C_TXT);
        scopy(buf, "MARC ");
        num_to_str(num, count_marks()); scat(buf, num);
        mini_text(22, 44, buf, C_TXT);
        return;
    }
    if (game_state == 4) {
        draw_card_sg(starter, 1, 4, 0, 13);
        for (i = 0; i < 4; i++)
            draw_card_sg(cpu_cards[i], 13 + i * 12, 4,
                         !played_c[i], 9);
        scopy(buf, "TOTAL ");
        num_to_str(num, peg_total); scat(buf, num);
        if (last_points > 0) {
            scat(buf, last_who == 0 ? " V " : " C ");
            num_to_str(num, last_points); scat(buf, num);
        }
        mini_text(13, 15, buf, C_TXT);
        mini_text(13, 20, pending_end ? "121 ENTER"
                          : turn == 0 ? "SUA VEZ 1 4"
                                      : "CPU JOGA", C_TXT);
        for (i = 0; i < 4; i++) {
            if (played_p[i])
                rect_el(13 + i * 12, 25, 9, 13, C_DIM);
            else
                draw_card_sg(player_cards[i], 13 + i * 12, 25,
                             0, 13);
        }
        rect_el(13 + cursor * 12, 39, 9, 1, C_TXT);
        peg_bars_sg(40);
        return;
    }
    mini_text(16, 4, show_step == 2 ? "CRIB"
              : show_owner == 0 ? "SUA MAO" : "MAO CPU", C_TXT);
    for (i = 0; i < 4; i++)
        draw_card_sg(show_step == 2 ? crib[i]
                     : show_owner == 0 ? player_cards[i]
                                       : cpu_cards[i],
                     2 + i * 12, 9, 0, 13);
    draw_card_sg(starter, 50, 9, 0, 13);
    scopy(buf, "15 ");
    num_to_str(num, show_break[0]); scat(buf, num);
    scat(buf, " PAR ");
    num_to_str(num, show_break[1]); scat(buf, num);
    mini_text(8, 25, buf, C_TXT);
    scopy(buf, "SEQ ");
    num_to_str(num, show_break[2]); scat(buf, num);
    scat(buf, " FL ");
    num_to_str(num, show_break[3]); scat(buf, num);
    scat(buf, " NB ");
    num_to_str(num, show_break[4]); scat(buf, num);
    mini_text(8, 30, buf, C_TXT);
    scopy(buf, "MAIS ");
    num_to_str(num, show_points[show_step]); scat(buf, num);
    scat(buf, show_owner == 0 ? " V" : " C");
    mini_text(18, 36, buf, C_TXT);
    mini_text(18, 43, pending_end ? "121 ENTER" : "ENTER",
              C_TXT);
}
#endif

static void draw_title(void)
{
    int i;
    /* mao dos 29: 5 5 5 J com vira 5 */
    static const unsigned char demo[5] = {4, 17, 30, 23, 43};
    clear_screen();
    draw_line(0, "CRIBBAGE", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
#ifdef SG6
    for (i = 0; i < 5; i++)
        draw_card_sg(demo[i], 2 + i * 12, 14, 0, 13);
    draw_small_centered(30, "META 121");
    draw_small_centered(36, "H AJUDA");
    draw_small_centered(42, "M OU FOGO");
#else
    for (i = 0; i < 5; i++)
        draw_card_xy(demo[i], 4 + i * 24, 52, 0);
    draw_small_centered(96, "PEGUE ATE 31");
    draw_small_centered(108, "META 121");
    draw_small_centered(132, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static const char *help_lines[9] = {
    "DESCARTE 2", "P/ CRIB DO DEALER", "PEGUE ATE 31",
    "15 E 31 VALEM 2", "PARES E SEQ PEGAM",
    "CONTE MAOS E CRIB", "META 121",
    "1-6 DESCARTA 1-4 JOGA", "M OU FOGO VOLTA"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    for (i = 0; i < 7; i++)
        draw_line(2 + i, help_lines[i], C_TXT);
    draw_small_centered(42, "M OU FOGO");
#else
    for (i = 0; i < 9; i++)
        draw_line(2 + i, help_lines[i], C_TXT);
#endif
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
    /* globais nascem zerados (BSS); so o que nao e zero */
    turn = 1;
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
        } else if (game_state == 1 || game_state == 6) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (pending_end) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    end_game();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\' || ev_char == 'Q')
                end_game();
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    deal();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                deal();
            else if (ev_char == 'Q') {
                end_game();
            }
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    cursor = (cursor + 6) % 7;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    cursor = (cursor + 1) % 7;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE)) {
                    if (cursor < 6)
                        toggle_discard(cursor);
                    else
                        confirm_discard();
                }
            } else if (ev_char >= '1' && ev_char <= '6')
                toggle_discard(ev_char - '1');
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                confirm_discard();
            else if (ev_char == 'Q') {
                end_game();
            }
        } else if (game_state == 4) {
            if (turn == 1) {
                if (++cpu_timer >= 18)
                    cpu_pegging_move();
            } else if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    cursor = (cursor + 3) % 4;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    cursor = (cursor + 1) % 4;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE))
                    player_play(cursor);
            } else if (ev_char >= '1' && ev_char <= '4')
                player_play(ev_char - '1');
            else if (ev_char == 'Q') {
                end_game();
            }
        } else if (game_state == 5) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    show_advance();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                show_advance();
            else if (ev_char == 'Q') {
                end_game();
            }
        }
        frame_wait();
    }
    return 0;
}
