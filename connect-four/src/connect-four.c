/*
 * CONNECT FOUR MC-1000 - conversao para o CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), do quatro em linha classico: grade de 7
 * colunas por 6 linhas, um jogador contra a CPU, fichas
 * caindo na coluna escolhida e vencendo quem alinhar
 * quatro fichas na horizontal, vertical ou diagonal;
 * grade cheia sem linha e empate. Rodadas em sequencia
 * com placar de vitorias e alternancia de quem abre.
 * Edicao ZX81 confirmada em descricao publica: "Dodgems
 * and Connect 4" (CDS Microsystems, 1982, ZX81 16K) e o
 * anuncio do "3D O & X + Connect Four" da Macronics na
 * Sinclair User de 1982; as regras exatas daquelas
 * edicoes nao foram lidas, entao vale a regra classica
 * do jogo, com adaptacoes declaradas no README. Nenhuma
 * ROM foi baixada e nenhum codigo, desenho ou som de
 * qualquer original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 23 do conjunto ZX 81 - MC 1000. Motor no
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
#define C_FRAME   2
#define C_P1      1
#define C_P2      3
#define C_EMPTY   4
#define C_MARK    0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_FRAME   0
#define C_P1      0
#define C_P2      1
#define C_EMPTY   1
#define C_MARK    0
#define BG_BYTE   0xFF
#else
#define C_BG      0
#define C_TXT     1
#define C_FRAME   2
#define C_P1      1
#define C_P2      3
#define C_EMPTY   0
#define C_MARK    1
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
 * Quatro em linha classico, 1 jogador contra a CPU: grade
 * de 7 colunas x 6 linhas; na sua vez, solte uma ficha numa
 * coluna e ela cai na casa livre mais baixa. Vence quem
 * alinhar 4 fichas na horizontal, vertical ou diagonal;
 * grade cheia (42 fichas) sem linha e empate. Rodadas em
 * sequencia, placar de vitorias/empates e quem abre
 * alterna a cada rodada (rodada 1: o jogador). Coluna
 * cheia recusa a ficha sem perder a vez. CPU determinista:
 * joga para vencer se puder, bloqueia a vitoria imediata
 * do jogador, senao escolhe a coluna de melhor avaliacao
 * das janelas de 4 casas (desempate do centro para fora).
 * board[linha*7+coluna], linha 0 embaixo; 0 vazio, 1
 * jogador, 2 CPU. heights[coluna] = fichas na coluna. */

/* estados: 0 titulo 1 ajuda 2 rodada 3 jogo 4 fim rodada 5 fim */
int game_state;
int player_score, cpu_score, draws, round_no, wins, losses, illegal;
int games, score, hi_score, cursor;
int board[42], heights[7];
int moves, player_moves, cpu_moves;
int winner, last_col, last_row, last_player, first_player;
int win_cells[4];
char msg[36];

/* maior linha de who passando por (col,row); se for 4 ou
 * mais e record, guarda as 4 casas em win_cells. */
static int line_through(int col, int row, int who, int record)
{
    int d, k, n, sc, sr, dc, dr, step, c, r, idx, sidx, best;
    best = 0;
    for (d = 0; d < 4; d++) {
        if (d == 0) { dc = 1; dr = 0; step = 1; }
        else if (d == 1) { dc = 0; dr = 1; step = 7; }
        else if (d == 2) { dc = 1; dr = 1; step = 8; }
        else { dc = 1; dr = -1; step = -6; }
        sc = col;
        sr = row;
        sidx = row * 7 + col;
        for (;;) {
            c = sc - dc;
            r = sr - dr;
            if (c < 0 || c > 6 || r < 0 || r > 5)
                break;
            if (board[sidx - step] != who)
                break;
            sc = c;
            sr = r;
            sidx -= step;
        }
        n = 0;
        c = sc;
        r = sr;
        idx = sidx;
        while (c >= 0 && c <= 6 && r >= 0 && r <= 5
               && board[idx] == who) {
            n++;
            c += dc;
            r += dr;
            idx += step;
        }
        if (n > best)
            best = n;
        if (n >= 4) {
            if (record)
                for (k = 0; k < 4; k++)
                    win_cells[k] = sidx + k * step;
            return n;
        }
    }
    return best;
}

/* soltar who na coluna col venceria agora? (sem jogar) */
static int drop_wins(int col, int who)
{
    int row, r;
    if (heights[col] >= 6)
        return 0;
    row = heights[col];
    board[row * 7 + col] = who;
    r = line_through(col, row, who, 0);
    board[row * 7 + col] = 0;
    return r >= 4;
}

/* avaliacao das janelas de 4 casas do ponto de vista da CPU */
static int window_score(int base, int step)
{
    int k, mine, theirs, v;
    int *cell;
    mine = 0;
    theirs = 0;
    cell = board + base;
    for (k = 0; k < 4; k++) {
        v = *cell;
        if (v == 2)
            mine++;
        else if (v == 1)
            theirs++;
        cell += step;
    }
    if (mine > 0 && theirs > 0)
        return 0;
    if (mine == 3)
        return 90;
    if (mine == 2)
        return 12;
    if (mine == 1)
        return 2;
    if (theirs == 3)
        return -80;
    if (theirs == 2)
        return -10;
    if (theirs == 1)
        return -1;
    return 0;
}

/* soma das janelas de 4 que passam pela casa (col,row)
 * com a ficha ja solta: avaliar so essas janelas evita
 * varrer a grade inteira a cada coluna candidata */
static int window_sum_through(int col, int row)
{
    int k, c0, r0, s;
    s = 0;
    for (k = 0; k < 4; k++) {
        c0 = col - k;
        if (c0 >= 0 && c0 <= 3)
            s += window_score(row * 7 + c0, 1);
        r0 = row - k;
        if (r0 >= 0 && r0 <= 2)
            s += window_score(r0 * 7 + col, 7);
        c0 = col - k;
        r0 = row - k;
        if (c0 >= 0 && c0 <= 3 && r0 >= 0 && r0 <= 2)
            s += window_score(r0 * 7 + c0, 8);
        r0 = row + k;
        if (c0 >= 0 && c0 <= 3 && r0 >= 3 && r0 <= 5)
            s += window_score(r0 * 7 + c0, -6);
    }
    return s;
}

/* quantas colunas venceriam agora para who */
static int count_winning_drops(int who)
{
    int col, n;
    n = 0;
    for (col = 0; col < 7 && n < 2; col++)
        if (drop_wins(col, who))
            n++;
    return n;
}

static int cpu_choose(void)
{
    static const int order[7] = {3, 2, 4, 1, 5, 0, 6};
    int i, col, row, best, best_score, s;
    for (i = 0; i < 7; i++)
        if (drop_wins(order[i], 2))
            return order[i];
    for (i = 0; i < 7; i++)
        if (drop_wins(order[i], 1))
            return order[i];
    best = -1;
    best_score = -30000;
    for (i = 0; i < 7; i++) {
        col = order[i];
        if (heights[col] >= 6)
            continue;
        row = heights[col];
        board[row * 7 + col] = 2;
        heights[col]++;
        s = window_sum_through(col, row);
        if (col == 3)
            s += 6;
        /* ameaca dupla propria vale muito: o jogador so
         * bloqueia uma das duas colunas vencedoras (so
         * confere se a ficha fechou uma linha de 3) */
        if (line_through(col, row, 2, 0) >= 3
            && count_winning_drops(2) >= 2)
            s += 300;
        /* nao entregar vitoria imediata ao jogador, nem
         * deixar o jogador criar ameaca dupla na resposta */
        {
            int j, prow;
            for (j = 0; j < 7; j++) {
                if (heights[j] >= 6)
                    continue;
                if (drop_wins(j, 1)) {
                    s -= 400;
                    continue;
                }
                prow = heights[j];
                board[prow * 7 + j] = 1;
                heights[j]++;
                if (line_through(j, prow, 1, 0) >= 3
                    && count_winning_drops(1) >= 2)
                    s -= 300;
                heights[j]--;
                board[prow * 7 + j] = 0;
            }
        }
        heights[col]--;
        board[row * 7 + col] = 0;
        if (s > best_score) {
            best_score = s;
            best = col;
        }
    }
    return best;
}

static void mirror_score(void)
{
    int v = player_score;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 = (unsigned char)round_no;
    score = player_score;
    if (player_score > hi_score)
        hi_score = player_score;
}

static void set_msg_drop(const char *who, int col)
{
    char num[6];
    scopy(msg, who);
    scat(msg, " COL ");
    num_to_str(num, col + 1);
    scat(msg, num);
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

#ifndef SG6
static void txt_at(int x, int y, const char *s, unsigned char c)
{
    draw_text_xy(x, y, s, c, 1);
}

/* ficha redonda-ish numa caixa de 12x17 em (x,y) */
static void draw_disc(int x, int y, int who)
{
    unsigned char c = who == 1 ? C_P1 : C_P2;
#ifdef MONO
    if (who == 1) {
        rect(x + 3, y + 1, 6, 15, C_P1);
        rect(x + 1, y + 4, 10, 9, C_P1);
        rect(x + 2, y + 2, 8, 13, C_P1);
        return;
    }
    if (who == 2) {
        rect(x, y, 12, 17, C_FRAME);
        rect(x + 1, y + 1, 10, 15, C_BG);
        rect(x + 5, y + 7, 2, 3, C_FRAME);
        return;
    }
#endif
    rect(x + 2, y, 8, 17, c);
    rect(x, y + 3, 12, 11, c);
    rect(x + 1, y + 1, 10, 15, c);
}

static int is_win_cell(int col, int row)
{
    int k;
    if (winner == 0)
        return 0;
    for (k = 0; k < 4; k++)
        if (win_cells[k] == row * 7 + col)
            return 1;
    return 0;
}

static void draw_board(void)
{
    int col, row, x, y, v;
    /* cursor sobre a coluna */
    x = 8 + cursor * 16;
    rect(x + 6, 24, 4, 3, C_MARK);
    rect(x + 7, 27, 2, 3, C_MARK);
    rect(6, 32, 116, 130, C_FRAME);
    for (col = 0; col < 7; col++)
        for (row = 0; row < 6; row++) {
            x = 10 + col * 16;
            y = 36 + (5 - row) * 21;
            v = board[row * 7 + col];
            if (v == 0)
                rect(x, y, 12, 17, C_EMPTY);
            else
                draw_disc(x, y, v);
            if (is_win_cell(col, row)) {
                rect(x - 2, y - 2, 16, 2, C_MARK);
                rect(x - 2, y + 17, 16, 2, C_MARK);
                rect(x - 2, y - 2, 2, 21, C_MARK);
                rect(x + 12, y - 2, 2, 21, C_MARK);
            } else if (col == last_col && row == last_row
                       && game_state == 3)
                rect(x + 5, y + 7, 2, 3, C_FRAME);
        }
    for (col = 0; col < 7; col++) {
        char num[4];
        num_to_str(num, col + 1);
        txt_at(14 + col * 16, 166, num, C_TXT);
    }
}

static void draw_scene(void)
{
    char buf[40], num[10];
    clear_screen();
    scopy(buf, "VOCE ");
    num_to_str(num, player_score); scat(buf, num);
    scat(buf, " CPU ");
    num_to_str(num, cpu_score); scat(buf, num);
    scat(buf, " EMP ");
    num_to_str(num, draws); scat(buf, num);
    scat(buf, " ROD ");
    num_to_str(num, round_no); scat(buf, num);
    txt_at(2, 2, buf, C_TXT);
    scopy(buf, "FICHAS ");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, "/42 ");
    scat(buf, msg);
    txt_at(2, 12, buf, C_TXT);
    draw_board();
    if (game_state == 4) {
        if (winner == 1)
            draw_small_centered(178, "VOCE VENCEU! ENTER CONTINUA");
        else if (winner == 2)
            draw_small_centered(178, "CPU VENCEU ENTER CONTINUA");
        else
            draw_small_centered(178, "EMPATE ENTER CONTINUA");
    } else
        draw_small_centered(178, "1-7 SOLTA Z/X ENTER Q SAI");
}
#else /* SG6: grade e HUD em blocos, fonte mini 3x3 */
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


static void draw_disc_sg(int x, int y, int who)
{
    unsigned char c = who == 1 ? C_P1 : C_P2;
    rect_el(x + 1, y, 4, 3, c);
    rect_el(x, y + 1, 6, 1, c);
}

static int is_win_cell(int col, int row)
{
    int k;
    if (winner == 0)
        return 0;
    for (k = 0; k < 4; k++)
        if (win_cells[k] == row * 7 + col)
            return 1;
    return 0;
}

static void draw_scene(void)
{
    char buf[28], num[10];
    int col, row, x, y, v;
    clear_screen();
    num_to_str(buf, player_score);
    scat(buf, " X ");
    num_to_str(num, cpu_score); scat(buf, num);
    scat(buf, " E");
    num_to_str(num, draws); scat(buf, num);
    scat(buf, " R");
    num_to_str(num, round_no); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    /* cursor */
    rect_el(6 + cursor * 8, 4, 4, 1, C_P1);
    rect_el(7 + cursor * 8, 5, 2, 1, C_P1);
    /* moldura e separadores */
    rect_el(3, 8, 58, 1, C_FRAME);
    rect_el(3, 39, 58, 1, C_FRAME);
    rect_el(3, 8, 1, 32, C_FRAME);
    rect_el(60, 8, 1, 32, C_FRAME);
    for (col = 1; col < 7; col++)
        rect_el(3 + col * 8, 8, 1, 32, C_FRAME);
    for (row = 1; row < 6; row++)
        rect_el(3, 8 + row * 5, 58, 1, C_FRAME);
    for (col = 0; col < 7; col++)
        for (row = 0; row < 6; row++) {
            x = 5 + col * 8;
            y = 9 + (5 - row) * 5;
            v = board[row * 7 + col];
            if (v != 0)
                draw_disc_sg(x, y, v);
            if (is_win_cell(col, row))
                rect_el(x + 2, y + 1, 2, 1, C_MARK);
            else if (col == last_col && row == last_row
                     && game_state == 3 && v != 0)
                rect_el(x + 2, y + 1, 2, 1, C_BG);
        }
    for (col = 0; col < 7; col++) {
        char nbuf[4];
        num_to_str(nbuf, col + 1);
        mini_text(6 + col * 8, 42, nbuf, C_TXT);
    }
    if (game_state == 4) {
        if (winner == 1)
            mini_text(12, 45, "VOCE VENCEU", C_TXT);
        else if (winner == 2)
            mini_text(16, 45, "CPU VENCEU", C_TXT);
        else
            mini_text(24, 45, "EMPATE", C_TXT);
    } else {
        char mbuf[16];
        int k;
        for (k = 0; k < 15 && msg[k]; k++)
            mbuf[k] = msg[k];
        mbuf[k] = 0;
        mini_text(1, 45, mbuf, C_TXT);
    }
}
#endif

static void draw_title(void)
{
    int i;
    clear_screen();
    draw_line(0, "CONNECT FOUR", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
#ifdef SG6
    for (i = 0; i < 4; i++)
        draw_disc_sg(12 + i * 10, 16, 1);
    for (i = 0; i < 3; i++)
        draw_disc_sg(17 + i * 10, 22, 2);
    draw_small_centered(30, "H AJUDA");
    draw_small_centered(38, "M OU FOGO");
#else
    for (i = 0; i < 4; i++)
        draw_disc(28 + i * 20, 52, 1);
    for (i = 0; i < 3; i++)
        draw_disc(38 + i * 20, 76, 2);
    draw_small_centered(108, "QUATRO EM LINHA 7X6");
    draw_small_centered(120, "CONTRA A CPU");
    draw_small_centered(144, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "GRADE 7 POR 6", C_TXT);
    draw_line(3, "SOLTE NA COLUNA", C_TXT);
    draw_line(4, "FICHA CAI EMBAIXO", C_TXT);
    draw_line(5, "ALINHE 4 FICHAS", C_TXT);
    draw_line(6, "RETA OU DIAGONAL", C_TXT);
    draw_line(7, "CHEIA E EMPATE", C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(8, "CPU BLOQUEIA VOCE", C_TXT);
    draw_line(9, "1-7 OU Z/X ENTER", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_intro(void)
{
    char buf[40], num[10];
    clear_screen();
    scopy(buf, "RODADA ");
    num_to_str(num, round_no); scat(buf, num);
    draw_line(1, buf, C_TXT);
    scopy(buf, "VOCE ");
    num_to_str(num, player_score); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "CPU ");
    num_to_str(num, cpu_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "EMPATES ");
    num_to_str(num, draws); scat(buf, num);
    draw_line(5, buf, C_TXT);
    draw_line(7, first_player == 1 ? "VOCE ABRE" : "CPU ABRE",
              C_TXT);
#ifdef SG6
    draw_small_centered(42, "ENTER COMECA");
#else
    draw_small_centered(152, "ENTER COMECA");
    draw_small_centered(164, "Q ENCERRA");
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (player_score > cpu_score)
        draw_line(2, "VOCE VENCEU!", C_TXT);
    else if (cpu_score > player_score)
        draw_line(2, "CPU VENCEU", C_TXT);
    else
        draw_line(2, "TUDO EMPATADO", C_TXT);
    scopy(buf, "VOCE ");
    num_to_str(num, player_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "CPU ");
    num_to_str(num, cpu_score); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "EMPATES ");
    num_to_str(num, draws); scat(buf, num);
    draw_line(6, buf, C_TXT);
    scopy(buf, "RODADAS ");
    num_to_str(num, round_no); scat(buf, num);
    draw_line(7, buf, C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

/* ---------------- fluxo da partida ------------------------------ */

static void round_intro(void)
{
    int i;
    for (i = 0; i < 42; i++)
        board[i] = 0;
    for (i = 0; i < 7; i++) {
        heights[i] = 0;
        win_cells[i < 4 ? i : 3] = -1;
    }
    moves = 0;
    player_moves = 0;
    cpu_moves = 0;
    winner = 0;
    last_col = -1;
    last_row = -1;
    last_player = 0;
    cursor = 3;
    first_player = (round_no & 1) ? 1 : 2;
    scopy(msg, "SUA VEZ");
    game_state = 2;
    mirror_score();
    draw_intro();
}

static void start_game(void)
{
    player_score = 0;
    cpu_score = 0;
    draws = 0;
    round_no = 1;
    wins = 0;
    losses = 0;
    illegal = 0;
    round_intro();
}

static void end_round(int who)
{
    winner = who;
    if (who == 1) {
        player_score++;
        wins++;
        scopy(msg, "QUATRO EM LINHA!");
    } else if (who == 2) {
        cpu_score++;
        losses++;
        scopy(msg, "CPU ALINHOU 4");
    } else {
        draws++;
        scopy(msg, "GRADE CHEIA");
    }
    game_state = 4;
    mirror_score();
    draw_scene();
    if (who == 1)
        sfx_fanfare();
    else if (who == 2)
        sfx_doom();
    else
        sfx_ok();
}

/* poe a ficha de who na coluna; 1 se a rodada acabou */
static int drop_disc(int col, int who)
{
    int row;
    row = heights[col];
    board[row * 7 + col] = who;
    heights[col]++;
    moves++;
    if (who == 1)
        player_moves++;
    else
        cpu_moves++;
    last_col = col;
    last_row = row;
    last_player = who;
    cursor = col;
    set_msg_drop(who == 1 ? "VOCE" : "CPU", col);
    if (line_through(col, row, who, 1) >= 4) {
        end_round(who);
        return 1;
    }
    if (moves >= 42) {
        end_round(0);
        return 1;
    }
    return 0;
}

static void cpu_turn(void)
{
    int col;
    col = cpu_choose();
    if (col < 0) {
        end_round(0);
        return;
    }
    if (drop_disc(col, 2))
        return;
    scat(msg, " SUA VEZ");
    draw_scene();
    sfx_enc();
}

static void begin_round(void)
{
    game_state = 3;
    if (first_player == 2) {
        draw_scene();
        cpu_turn();
    } else {
        scopy(msg, "SUA VEZ");
        draw_scene();
        sfx_ok();
    }
}

static void illegal_move(void)
{
    illegal++;
    scopy(msg, "COLUNA CHEIA");
    draw_scene();
    sfx_bad();
}

static void player_drop(int col)
{
    if (col < 0 || col > 6 || heights[col] >= 6) {
        illegal_move();
        return;
    }
    if (drop_disc(col, 1))
        return;
    draw_scene();
    sfx_ok();
    cpu_turn();
}

static void next_round(void)
{
    round_no++;
    round_intro();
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
    player_score = 0;
    cpu_score = 0;
    draws = 0;
    round_no = 1;
    wins = 0;
    losses = 0;
    illegal = 0;
    games = 0;
    score = 0;
    hi_score = 0;
    cursor = 3;
    moves = 0;
    player_moves = 0;
    cpu_moves = 0;
    winner = 0;
    last_col = -1;
    last_row = -1;
    last_player = 0;
    first_player = 1;
    scopy(msg, "CONNECT FOUR");
    for (i = 0; i < 42; i++)
        board[i] = 0;
    for (i = 0; i < 7; i++)
        heights[i] = 0;
    for (i = 0; i < 4; i++)
        win_cells[i] = -1;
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
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    begin_round();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                begin_round();
            else if (ev_char == 'Q')
                end_session();
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    cursor = cursor > 0 ? cursor - 1 : 6;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    cursor = cursor < 6 ? cursor + 1 : 0;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE))
                    player_drop(cursor);
            } else if (ev_char >= '1' && ev_char <= '7')
                player_drop(ev_char - '1');
            else if (ev_char == 'Z' || ev_char == 'O') {
                cursor = cursor > 0 ? cursor - 1 : 6;
                draw_scene();
            } else if (ev_char == 'X' || ev_char == 'P') {
                cursor = cursor < 6 ? cursor + 1 : 0;
                draw_scene();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                player_drop(cursor);
            else if (ev_char == 'Q')
                end_session();
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    next_round();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                next_round();
            else if (ev_char == 'Q')
                end_session();
        }
        frame_wait();
    }
    return 0;
}
