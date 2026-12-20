/*
 * SNAKES AND LADDERS MC-1000 - conversao para o CCE MC-1000
 * ----------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do jogo de tabuleiro
 * Snakes and Ladders (cobras e escadas), um jogador contra
 * a CPU: tabuleiro de 100 casas em zigue-zague, um dado por
 * vez, pe do pe da escada sobe ao topo, cabeca da cobra
 * desce a cauda, tirar 6 joga de novo, passar de 100 fica
 * onde esta e vence quem pousar exatamente na casa 100
 * (a escada 80->100 tambem vence). Tabuleiro classico de
 * 9 escadas e 9 cobras (lista no README).
 * CONFIRMACAO: a busca publica achou anuncio de epoca de
 * fita ZX81 16K com snakes and ladders para dois jogadores
 * (Popular Computing Weekly, 1982), mas a edicao ZX81
 * especifica e as regras exatas dela NAO foram confirmadas;
 * o implementado sao as regras classicas do jogo de
 * tabuleiro, com adaptacoes declaradas no README. Nenhuma
 * ROM foi baixada e nenhum codigo, desenho ou som de
 * qualquer original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 23 do conjunto ZX 81 - MC 1000. Motor no
 * padrao da sequencia 22 (dominoes): modo de jogo do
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
 * Snakes and Ladders classico, 1 jogador contra a CPU:
 * tabuleiro 10x10 numerado em zigue-zague da casa 1
 * (embaixo a esquerda) a 100 (em cima a esquerda), pecas
 * comecam fora do tabuleiro (posicao 0). Na vez, rola um
 * dado e anda; parar no pe de uma escada sobe ao topo,
 * parar na cabeca de uma cobra desce a cauda (so a casa
 * final conta, sem encadear). Tirar 6 joga de novo.
 * Passar de 100: a peca fica onde esta. Vence quem pousar
 * exatamente no 100 (inclusive pela escada 80->100).
 * Escadas: 1-38 4-14 9-31 21-42 28-84 36-44 51-67 71-91
 * 80-100. Cobras: 16-6 47-26 49-11 56-53 62-19 64-60
 * 87-24 93-73 95-75 98-78. */

#if defined(SG6)
#define C_CELL_A 0
#define C_CELL_B 2
#define C_LAD    1
#define C_SNK    3
#define C_P1     1
#define C_P2     3
#elif defined(MONO)
#define C_CELL_A 1
#define C_CELL_B 1
#define C_LAD    0
#define C_SNK    0
#define C_P1     0
#define C_P2     1
#else
#define C_CELL_A 0
#define C_CELL_B 2
#define C_LAD    1
#define C_SNK    3
#define C_P1     1
#define C_P2     3
#endif

/* estados: 0 titulo 1 ajuda 3 jogo 4 fim */
int game_state;
int player_pos, cpu_pos, turn, winner, illegal;
int last_roll, last_jump;
int last_player_roll, last_player_to, last_player_jump;
int last_cpu_roll, last_cpu_to, last_cpu_jump;
int rolls, player_rolls, cpu_rolls, sixes;
int ladders_p, ladders_c, snakes_p, snakes_c;
int wins, losses, games, counted;
int score, hi_score;
char msg[36];
char msg2[36];
unsigned int rng_state;

static const unsigned char lad_from[9] =
    {1, 4, 9, 21, 28, 36, 51, 71, 80};
static const unsigned char lad_to[9] =
    {38, 14, 31, 42, 84, 44, 67, 91, 100};
static const unsigned char snk_from[10] =
    {16, 47, 49, 56, 62, 64, 87, 93, 95, 98};
static const unsigned char snk_to[10] =
    {6, 26, 11, 53, 19, 60, 24, 73, 75, 78};

/* destino do salto a partir da casa, 0 se nao ha;
 * *kind: 1 escada, -1 cobra */
static int jump_dest(int sq, int *kind)
{
    int i;
    for (i = 0; i < 9; i++)
        if (lad_from[i] == sq) {
            *kind = 1;
            return lad_to[i];
        }
    for (i = 0; i < 10; i++)
        if (snk_from[i] == sq) {
            *kind = -1;
            return snk_to[i];
        }
    *kind = 0;
    return 0;
}

static int roll_die(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 9) % 6U) + 1;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)player_pos;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)cpu_pos;
    score = player_pos;
    if (player_pos > hi_score)
        hi_score = player_pos;
}

/* coluna 0-9 e linha 0-9 de baixo para cima da casa */
static void square_col_row(int sq, int *col, int *row)
{
    int r, c;
    if (sq < 1)
        sq = 1;
    if (sq > 100)
        sq = 100;
    r = (sq - 1) / 10;
    c = (sq - 1) % 10;
    if (r & 1)
        c = 9 - c;
    *col = c;
    *row = r;
}

/* ---------------- desenho -------------------------------------- */

/* fundo sob as pecas, para atualizar so HUD/dado/pecas a
 * cada rolagem sem redesenhar o tabuleiro inteiro */
int tok_drawn[2];
int tok_bx[2], tok_by[2], tok_bw[2], tok_bh[2];
unsigned char tok_save[2][20];

static void tok_region_save(int who, int bx, int by,
                            int bw, int bh)
{
    int r, c;
    unsigned char *vram = (unsigned char *)0x8000;
    tok_bx[who] = bx; tok_by[who] = by;
    tok_bw[who] = bw; tok_bh[who] = bh;
    for (r = 0; r < bh; r++)
        for (c = 0; c < bw; c++)
            tok_save[who][r * bw + c] =
                vram[(by + r) * 32 + bx + c];
    tok_drawn[who] = 1;
}

static void tok_restore(int who)
{
    int r, c;
    unsigned char *vram = (unsigned char *)0x8000;
    if (!tok_drawn[who])
        return;
    for (r = 0; r < tok_bh[who]; r++)
        for (c = 0; c < tok_bw[who]; c++)
            vram[(tok_by[who] + r) * 32 + tok_bx[who] + c] =
                tok_save[who][r * tok_bw[who] + c];
    tok_drawn[who] = 0;
}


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

#ifndef SG6
static void txt_at(int x, int y, const char *s, unsigned char c)
{
    draw_text_xy(x, y, s, c, 1);
}

/* linha de Bresenham em pixels logicos 128x192 */
static void draw_line_px(int x0, int y0, int x1, int y1,
                         unsigned char c)
{
    int dx, dy, sx, sy, err, e2, guard;
    dx = x1 - x0; if (dx < 0) dx = -dx;
    dy = y1 - y0; if (dy < 0) dy = -dy;
    sx = x0 < x1 ? 1 : -1;
    sy = y0 < y1 ? 1 : -1;
    err = dx - dy;
    guard = 0;
    for (;;) {
        plot_fast(x0, y0, c);
        if (x0 == x1 && y0 == y1)
            break;
        if (++guard > 300)
            break;
        e2 = err * 2;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 < dx)  { err += dx; y0 += sy; }
    }
}

/* linha pontilhada: um ponto 2x2 a cada ~3 pixels */
static void draw_dotted_px(int x0, int y0, int x1, int y1,
                           unsigned char c, int wave)
{
    static const signed char wv[8] = {0,2,3,2,0,-2,-3,-2};
    int dx, dy, steps, i, x, y;
    dx = x1 - x0; if (dx < 0) dx = -dx;
    dy = y1 - y0; if (dy < 0) dy = -dy;
    steps = (dx > dy ? dx : dy) / 4;
    if (steps < 1) steps = 1;
    for (i = 0; i <= steps; i++) {
        x = x0 + (x1 - x0) * i / steps;
        y = y0 + (y1 - y0) * i / steps;
        if (wave && i > 0 && i < steps)
            x += wv[(i / 2) & 7];
        plot_fast(x, y, c);
        plot_fast(x + 1, y, c);
        plot_fast(x, y + 1, c);
    }
}

#define BOARD_X 4
#define BOARD_Y 18
#define CELL 12

static void cell_center(int sq, int *cx, int *cy)
{
    int col, row;
    square_col_row(sq, &col, &row);
    *cx = BOARD_X + col * CELL + CELL / 2;
    *cy = BOARD_Y + (9 - row) * CELL + CELL / 2;
}

/* cobra ondulada entre os centros das casas */
static void draw_snake_px(int from, int to)
{
    int x0, y0, x1, y1;
    cell_center(from, &x0, &y0);
    cell_center(to, &x1, &y1);
    draw_dotted_px(x0, y0, x1, y1, C_SNK, 1);
    rect(x0 - 2, y0 - 2, 5, 5, C_SNK);   /* cabeca */
    rect(x0 - 1, y0 - 1, 1, 1, C_FACE);
    rect(x0 + 1, y0 - 1, 1, 1, C_FACE);
}

/* escada: dois montantes e degraus */
static void draw_ladder_px(int from, int to)
{
    int x0, y0, x1, y1, i, x, y;
    cell_center(from, &x0, &y0);
    cell_center(to, &x1, &y1);
    draw_dotted_px(x0 - 2, y0, x1 - 2, y1, C_LAD, 0);
    draw_dotted_px(x0 + 2, y0, x1 + 2, y1, C_LAD, 0);
    for (i = 1; i < 6; i++) {
        x = x0 + (x1 - x0) * i / 6;
        y = y0 + (y1 - y0) * i / 6;
        rect(x - 2, y, 5, 1, C_LAD);
    }
}

static void draw_token_px(int sq, int who)
{
    int cx, cy, x0;
    if (sq < 1) {
        tok_drawn[who] = 0;
        return;
    }
    cell_center(sq, &cx, &cy);
    x0 = who == 0 ? cx - 5 : cx + 1;
    tok_region_save(who, x0 >> 2, cy + 1,
                    ((x0 + 4) >> 2) - (x0 >> 2) + 1, 5);
    if (who == 0) {
        rect(cx - 5, cy + 1, 5, 5, C_P1);
        rect(cx - 4, cy + 2, 3, 3, C_PIP);
    } else {
        rect(cx + 1, cy + 1, 5, 5, C_P2);
#ifdef MONO
        rect(cx + 1, cy + 1, 5, 1, C_PIP);
        rect(cx + 1, cy + 5, 5, 1, C_PIP);
        rect(cx + 1, cy + 1, 1, 5, C_PIP);
        rect(cx + 5, cy + 1, 1, 5, C_PIP);
#else
        rect(cx + 2, cy + 2, 3, 3, C_FACE);
#endif
    }
}

static void draw_die_px(int x, int y, int v)
{
    static const unsigned char pip_xy[6][2] = {
        {2,2},{11,2},{2,7},{11,7},{2,12},{11,12}
    };
    static const unsigned char pip_mask[7] = {
        0x00, 0x00, 0x21, 0x21, 0x33, 0x33, 0x3F
    };
    int i;
    rect(x, y, 17, 17, C_FACE);
    rect(x, y, 17, 1, C_PIP);
    rect(x, y + 16, 17, 1, C_PIP);
    rect(x, y, 1, 17, C_PIP);
    rect(x + 16, y, 1, 17, C_PIP);
    if (v == 1 || v == 3 || v == 5)
        rect(x + 7, y + 7, 3, 3, C_PIP);
    for (i = 0; i < 6; i++)
        if (pip_mask[v] & (1 << i))
            rect(x + pip_xy[i][0], y + pip_xy[i][1],
                 3, 3, C_PIP);
}

static void draw_hud_px(void)
{
    char buf[40], num[10];
    rect(0, 0, 128, 18, C_BG);
    scopy(buf, "VOCE ");
    num_to_str(num, player_pos); scat(buf, num);
    scat(buf, " CPU ");
    num_to_str(num, cpu_pos); scat(buf, num);
    scat(buf, " META 100");
    txt_at(2, 2, buf, C_TXT);
    scopy(buf, "ESC ");
    num_to_str(num, ladders_p); scat(buf, num);
    scat(buf, "/");
    num_to_str(num, ladders_c); scat(buf, num);
    scat(buf, " COB ");
    num_to_str(num, snakes_p); scat(buf, num);
    scat(buf, "/");
    num_to_str(num, snakes_c); scat(buf, num);
    scat(buf, " DADO ");
    num_to_str(num, last_roll); scat(buf, num);
    txt_at(2, 10, buf, C_TXT);
    rect(0, 142, 128, 24, C_BG);
    draw_die_px(4, 142, last_roll);
    txt_at(26, 144, msg, C_TXT);
    txt_at(26, 154, msg2, C_TXT);
    if (game_state == 3)
        draw_small_centered(166, "ENTER ROLA DADO Q SAI");
}

static void draw_scene(void)
{
    int i, col, row, sq;
    clear_screen();
#ifndef MONO
    for (row = 0; row < 10; row++)
        for (col = 0; col < 10; col++)
            if ((col + row) & 1)
                rect(BOARD_X + col * CELL,
                     BOARD_Y + row * CELL, CELL, CELL,
                     C_CELL_B);
#endif
#ifdef MONO
    for (i = 0; i <= 10; i++) {
        rect(BOARD_X, BOARD_Y + i * CELL, 120, 1, C_TXT);
        rect(BOARD_X + i * CELL, BOARD_Y, 1, 120, C_TXT);
    }
#endif
    for (i = 0; i < 9; i++)
        draw_ladder_px(lad_from[i], lad_to[i]);
    for (i = 0; i < 10; i++)
        draw_snake_px(snk_from[i], snk_to[i]);
    for (row = 0; row < 10; row++) {
        char line[32];
        int k;
        for (k = 0; k < 31; k++)
            line[k] = ' ';
        line[31] = 0;
        for (col = 0; col < 10; col++) {
            sq = (row & 1) ? row * 10 + (10 - col)
                           : row * 10 + col + 1;
            if (sq == 100) {
                line[col * 3] = '1';
                line[col * 3 + 1] = '0';
                line[col * 3 + 2] = '0';
            } else if (sq >= 10) {
                line[col * 3] = (char)('0' + sq / 10);
                line[col * 3 + 1] = (char)('0' + sq % 10);
            } else
                line[col * 3] = (char)('0' + sq);
        }
        txt_at(BOARD_X + 1, BOARD_Y + (9 - row) * CELL + 1,
               line, C_TXT);
    }
    draw_hud_px();
    draw_token_px(player_pos, 0);
    draw_token_px(cpu_pos, 1);
    draw_small_centered(184, "SNAKES AND LADDERS");
}

static void update_scene(void)
{
    tok_restore(1);
    tok_restore(0);
    draw_hud_px();
    draw_token_px(player_pos, 0);
    draw_token_px(cpu_pos, 1);
}
#else /* SG6: tabuleiro e HUD em blocos, fonte mini 3x3 */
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

#define BOARD_X 1
#define BOARD_Y 4
#define CELL_W 5
#define CELL_H 4

static void cell_center_el(int sq, int *cx, int *cy)
{
    int col, row;
    square_col_row(sq, &col, &row);
    *cx = BOARD_X + col * CELL_W + 2;
    *cy = BOARD_Y + (9 - row) * CELL_H + 2;
}

static void draw_line_el(int x0, int y0, int x1, int y1,
                         unsigned char c)
{
    int dx, dy, sx, sy, err, e2, guard;
    dx = x1 - x0; if (dx < 0) dx = -dx;
    dy = y1 - y0; if (dy < 0) dy = -dy;
    sx = x0 < x1 ? 1 : -1;
    sy = y0 < y1 ? 1 : -1;
    err = dx - dy;
    guard = 0;
    for (;;) {
        if (((x0 + y0) % 3) == 0)
            sg_plot_el(x0, y0, c);
        if (x0 == x1 && y0 == y1)
            break;
        if (++guard > 200)
            break;
        e2 = err * 2;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 < dx)  { err += dx; y0 += sy; }
    }
}

static void draw_token_el(int sq, int who)
{
    int cx, cy, x0;
    if (sq < 1) {
        tok_drawn[who] = 0;
        return;
    }
    cell_center_el(sq, &cx, &cy);
    x0 = who == 0 ? cx - 2 : cx + 1;
    tok_region_save(who, x0 >> 1, cy / 3,
                    ((x0 + 1) >> 1) - (x0 >> 1) + 1,
                    (cy + 1) / 3 - cy / 3 + 1);
    rect_el(x0, cy, 2, 2, who == 0 ? C_P1 : C_P2);
}

static void draw_hud_sg(void)
{
    char buf[28], num[10], mbuf[16];
    int i, k;
    rect_el(0, 0, 64, 4, C_BG);
    scopy(buf, "V");
    num_to_str(num, player_pos); scat(buf, num);
    scat(buf, " C");
    num_to_str(num, cpu_pos); scat(buf, num);
    scat(buf, " D");
    num_to_str(num, last_roll); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    /* painel direito: dado e contagens em blocos */
    rect_el(52, 4, 12, 34, C_BG);
    rect_el(53, 4, 9, 9, C_FACE);
    {
        static const unsigned char pip_xy[6][2] = {
            {1,1},{6,1},{1,4},{6,4},{1,7},{6,7}
        };
        static const unsigned char pip_mask[7] = {
            0x00, 0x00, 0x21, 0x21, 0x33, 0x33, 0x3F
        };
        if (last_roll == 1 || last_roll == 3
            || last_roll == 5)
            rect_el(56, 7, 2, 2, C_PIP);
        for (i = 0; i < 6; i++)
            if (pip_mask[last_roll] & (1 << i))
                rect_el(53 + pip_xy[i][0],
                        4 + pip_xy[i][1], 2, 2, C_PIP);
    }
    mini_text(53, 15, "ESC", C_TXT);
    num_to_str(buf, ladders_p);
    scat(buf, "/");
    num_to_str(num, ladders_c); scat(buf, num);
    mini_text(53, 19, buf, C_TXT);
    mini_text(53, 24, "COB", C_TXT);
    num_to_str(buf, snakes_p);
    scat(buf, "/");
    num_to_str(num, snakes_c); scat(buf, num);
    mini_text(53, 28, buf, C_TXT);
    rect_el(0, 45, 64, 3, C_BG);
    for (k = 0; k < 15 && msg[k]; k++)
        mbuf[k] = msg[k];
    mbuf[k] = 0;
    mini_text(1, 45, mbuf, C_TXT);
}

static void draw_scene(void)
{
    int i, col, row, x0, y0, x1, y1;
    clear_screen();
    for (row = 0; row < 10; row++)
        for (col = 0; col < 10; col++)
            rect_el(BOARD_X + col * CELL_W,
                    BOARD_Y + row * CELL_H, CELL_W, CELL_H,
                    ((col + row) & 1) ? C_CELL_B : C_CELL_A);
    for (i = 0; i < 9; i++) {
        cell_center_el(lad_from[i], &x0, &y0);
        cell_center_el(lad_to[i], &x1, &y1);
        draw_line_el(x0 - 1, y0, x1 - 1, y1, C_LAD);
        draw_line_el(x0 + 1, y0, x1 + 1, y1, C_LAD);
    }
    for (i = 0; i < 10; i++) {
        cell_center_el(snk_from[i], &x0, &y0);
        cell_center_el(snk_to[i], &x1, &y1);
        draw_line_el(x0, y0, x1, y1, C_SNK);
        rect_el(x0 - 1, y0 - 1, 3, 2, C_SNK);
    }
    draw_hud_sg();
    draw_token_el(player_pos, 0);
    draw_token_el(cpu_pos, 1);
}

static void update_scene(void)
{
    tok_restore(1);
    tok_restore(0);
    draw_hud_sg();
    draw_token_el(player_pos, 0);
    draw_token_el(cpu_pos, 1);
}
#endif

static void draw_title(void)
{
    clear_screen();
    draw_line(0, "SNAKES AND", C_TXT);
    draw_line(1, "LADDERS", C_TXT);
    draw_line(2, "ZX81 16K", C_TXT);
#ifdef SG6
    {
        int i, col, row;
        for (row = 0; row < 4; row++)
            for (col = 0; col < 10; col++)
                rect_el(7 + col * 5, 20 + row * 4, 5, 4,
                        ((col + row) & 1) ? C_CELL_B
                                          : C_CELL_A);
        draw_line_el(9, 35, 40, 21, C_LAD);
        draw_line_el(12, 35, 43, 21, C_LAD);
        draw_line_el(52, 21, 24, 35, C_SNK);
        rect_el(51, 20, 3, 2, C_SNK);
        rect_el(8, 34, 2, 2, C_P1);
        rect_el(50, 22, 2, 2, C_P2);
    }
    draw_small_centered(38, "H AJUDA");
    draw_small_centered(44, "M OU FOGO");
#else
    {
        int col, row;
        for (row = 0; row < 6; row++)
            for (col = 0; col < 10; col++)
                rect(24 + col * 8, 52 + row * 8, 8, 8,
                     ((col + row) & 1) ? C_CELL_B : C_CELL_A);
#ifdef MONO
        {
            int i;
            for (i = 0; i <= 6; i++)
                rect(24, 52 + i * 8, 80, 1, C_TXT);
            for (i = 0; i <= 10; i++)
                rect(24 + i * 8, 52, 1, 48, C_TXT);
        }
#endif
        draw_line_px(30, 96, 84, 56, C_LAD);
        draw_line_px(35, 96, 89, 56, C_LAD);
        draw_line_px(98, 56, 52, 96, C_SNK);
        draw_line_px(99, 56, 53, 96, C_SNK);
        rect(96, 54, 5, 5, C_SNK);
        rect(26, 92, 5, 5, C_P1);
        rect(92, 58, 5, 5, C_P2);
    }
    draw_small_centered(108, "COBRAS E ESCADAS");
    draw_small_centered(120, "PRIMEIRO AO 100");
    draw_small_centered(140, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "ROLE O DADO", C_TXT);
    draw_line(3, "ESCADA SOBE", C_TXT);
    draw_line(4, "COBRA DESCE", C_TXT);
    draw_line(5, "6 JOGA DE NOVO", C_TXT);
    draw_line(6, "100 EXATO VENCE", C_TXT);
    draw_line(7, "PASSOU FICA", C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(8, "ENTER ROLA", C_TXT);
    draw_line(9, "Q SAI", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (winner == 1)
        draw_line(2, "VOCE VENCEU!", C_TXT);
    else if (winner == 2)
        draw_line(2, "CPU VENCEU", C_TXT);
    else
        draw_line(2, "PARTIDA ENCERRADA", C_TXT);
    scopy(buf, "VOCE ");
    num_to_str(num, player_pos); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "CPU ");
    num_to_str(num, cpu_pos); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "DADOS ");
    num_to_str(num, rolls); scat(buf, num);
    draw_line(6, buf, C_TXT);
    scopy(buf, "ESC ");
    num_to_str(num, ladders_p + ladders_c); scat(buf, num);
    scat(buf, " COB ");
    num_to_str(num, snakes_p + snakes_c); scat(buf, num);
    draw_line(7, buf, C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

/* ---------------- fluxo da partida ------------------------------ */

static void build_msg(char *dst, const char *who, int roll,
                      int from, int to, int jump)
{
    char num[10];
    scopy(dst, who);
    scat(dst, " ");
    num_to_str(num, roll); scat(dst, num);
    if (jump == 2) {
        scat(dst, " PASSOU FICA ");
        num_to_str(num, to); scat(dst, num);
    } else if (jump == 1) {
        scat(dst, " ESCADA ");
        num_to_str(num, from); scat(dst, num);
        scat(dst, "-");
        num_to_str(num, to); scat(dst, num);
    } else if (jump == -1) {
        scat(dst, " COBRA ");
        num_to_str(num, from); scat(dst, num);
        scat(dst, "-");
        num_to_str(num, to); scat(dst, num);
    } else {
        scat(dst, " CASA ");
        num_to_str(num, to); scat(dst, num);
    }
    if (roll == 6 && to < 100)
        scat(dst, " +");
}

/* rola e move quem (0 jogador, 1 CPU); devolve o dado */
static int do_roll(int who)
{
    int roll, pos, dest, kind, jump, landed;
    roll = roll_die();
    rolls++;
    if (roll == 6)
        sixes++;
    pos = who == 0 ? player_pos : cpu_pos;
    jump = 0;
    landed = pos + roll;
    if (landed > 100) {
        jump = 2;
        landed = pos;
    } else {
        dest = jump_dest(landed, &kind);
        if (dest > 0) {
            jump = kind;
            if (kind == 1) {
                if (who == 0) ladders_p++;
                else ladders_c++;
            } else {
                if (who == 0) snakes_p++;
                else snakes_c++;
            }
            landed = dest;
        }
    }
    if (who == 0) {
        player_pos = landed;
        player_rolls++;
        last_player_roll = roll;
        last_player_to = landed;
        last_player_jump = jump;
        build_msg(msg, "VOCE", roll,
                  pos + roll > 100 ? pos : pos + roll,
                  landed, jump);
    } else {
        cpu_pos = landed;
        cpu_rolls++;
        last_cpu_roll = roll;
        last_cpu_to = landed;
        last_cpu_jump = jump;
        build_msg(msg2, "CPU", roll,
                  pos + roll > 100 ? pos : pos + roll,
                  landed, jump);
    }
    last_roll = roll;
    last_jump = jump;
    if (landed == 100)
        winner = who + 1;
    mirror_score();
    return roll;
}

static void play_sfx(int jump, int who)
{
    if (winner)
        sfx(winner == 1 ? 3 : 4);
    else if (jump == 1)
        sfx_enc();
    else if (jump == -1)
        sfx_doom();
    else if (jump == 2)
        sfx_bad();
    else
        sfx_ok();
    (void)who;
}

static void end_match(void)
{
    if (!counted) {
        counted = 1;
        games++;
        if (winner == 1)
            wins++;
        else if (winner == 2)
            losses++;
    }
    game_state = 4;
    draw_end();
}

static void player_roll(void)
{
    int roll, guard;
    if (game_state != 3 || winner)
        return;
    turn = 0;
    roll = do_roll(0);
    update_scene();
    play_sfx(last_player_jump, 0);
    if (winner) {
        end_match();
        return;
    }
    if (roll == 6) {
        update_scene();
        return;
    }
    /* vez da CPU, repetindo enquanto tirar 6 */
    turn = 1;
    guard = 0;
    for (;;) {
        roll = do_roll(1);
        update_scene();
        play_sfx(last_cpu_jump, 1);
        if (winner) {
            end_match();
            return;
        }
        if (roll != 6)
            break;
        if (++guard > 20)
            break;
    }
    turn = 0;
    update_scene();
}

static void start_game(void)
{
    player_pos = 0;
    cpu_pos = 0;
    turn = 0;
    winner = 0;
    counted = 0;
    last_roll = 0;
    last_jump = 0;
    last_player_roll = 0;
    last_player_to = 0;
    last_player_jump = 0;
    last_cpu_roll = 0;
    last_cpu_to = 0;
    last_cpu_jump = 0;
    rolls = 0;
    player_rolls = 0;
    cpu_rolls = 0;
    sixes = 0;
    ladders_p = 0;
    ladders_c = 0;
    snakes_p = 0;
    snakes_c = 0;
    rng_state ^= (unsigned int)(ticks & 0xFFFFU);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    tok_drawn[0] = 0;
    tok_drawn[1] = 0;
    scopy(msg, "SUA VEZ ENTER ROLA");
    scopy(msg2, "CPU ESPERA");
    mirror_score();
    game_state = 3;
    draw_scene();
}

static void illegal_move(void)
{
    illegal++;
    scopy(msg, "TECLA SEM USO");
    update_scene();
    sfx_bad();
}

static void end_session(void)
{
    if (game_state == 3)
        end_match();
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
    game_state = 0;
    player_pos = 0;
    cpu_pos = 0;
    turn = 0;
    winner = 0;
    illegal = 0;
    last_roll = 0;
    last_jump = 0;
    last_player_roll = 0;
    last_player_to = 0;
    last_player_jump = 0;
    last_cpu_roll = 0;
    last_cpu_to = 0;
    last_cpu_jump = 0;
    rolls = 0;
    player_rolls = 0;
    cpu_rolls = 0;
    sixes = 0;
    ladders_p = 0;
    ladders_c = 0;
    snakes_p = 0;
    snakes_c = 0;
    wins = 0;
    losses = 0;
    games = 0;
    counted = 0;
    score = 0;
    hi_score = 0;
    rng_state = 0xACE1U;
    scopy(msg, "SNAKES AND LADDERS");
    scopy(msg2, "");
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
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    player_roll();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                player_roll();
            else if (ev_char == 'Q')
                end_session();
            else if (ev_char == 'D')
                illegal_move();
        }
        frame_wait();
    }
    return 0;
}
