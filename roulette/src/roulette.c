/*
 * ROULETTE MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), da roleta europeia classica: roda de zero
 * unico (0-36, ordem europeia), mesa de apostas com
 * numero cheio (35/1), vermelho/preto, par/impar e
 * baixo/alto (1/1) e duzias (2/1); o zero perde todas
 * as apostas externas. Saldo inicial 100, meta 500,
 * apostas de 5/10/25/50.
 * RESSALVA: a busca em descricoes publicas falhou na
 * sessao de conversao, entao a edicao ZX81 do Roulette
 * e as regras exatas dela NAO foram confirmadas
 * (precedente das sequencias 19/20); nada foi presumido
 * pelo nome alem do genero (roleta) e as adaptacoes
 * estao declaradas no README. Nenhuma ROM foi baixada
 * e nenhum codigo, desenho ou som de qualquer original
 * foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 21 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias anteriores: modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98;
 * o azul faz as casas pretas, que a paleta nao tem),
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
#define C_DIM     2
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
 * Roleta europeia, 1 jogador: saldo 100, meta 500,
 * apostas 5/10/25/50. Tipos: 0 numero cheio 35/1,
 * 1 vermelho, 2 preto, 3 par, 4 impar, 5 baixo (1-18),
 * 6 alto (19-36) a 1/1, 7/8/9 duzias a 2/1. Zero perde
 * toda aposta externa. A bola gira desacelerando e para
 * numa casa da roda; pagamento no fim. Encerra na meta,
 * sem saldo p/ aposta minima ou com Q. */

/* estados: 0 titulo 1 ajuda 2 aposta 3 giro 4 resultado 5 fim */
int game_state;
int bankroll, bet, bet_idx, spin_no, wins, losses, illegal;
int games, score, hi_score, chosen, bet_type, field;
int result, last_payout, last_credit, bankroll_before;
int ball_pos, spin_left, spin_wait, paused;
static unsigned int rng_state;

static const int bet_options[4] = {5, 10, 25, 50};
/* ordem classica da roda europeia de zero unico */
static const unsigned char wheel[37] = {
    0,32,15,19,4,21,2,25,17,34,6,27,13,36,11,30,8,23,10,
    5,24,16,33,1,20,14,31,9,22,18,29,7,28,12,35,3,26
};
static const char *type_names[10] = {
    "NUMERO", "VERMELHO", "PRETO", "PAR", "IMPAR",
    "BAIXO 1-18", "ALTO 19-36", "DUZIA 1-12",
    "DUZIA 13-24", "DUZIA 25-36"
};
static const int type_mult[10] = {35,1,1,1,1,1,1,2,2,2};

static int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0xFFU);
}

static int is_red(int n)
{
    static const unsigned char reds[18] = {
        1,3,5,7,9,12,14,16,18,19,21,23,25,27,30,32,34,36
    };
    int i;
    for (i = 0; i < 18; i++)
        if (reds[i] == n)
            return 1;
    return 0;
}

static int bet_covers(int n)
{
    if (bet_type == 0) return n == chosen;
    if (n == 0) return 0;
    if (bet_type == 1) return is_red(n);
    if (bet_type == 2) return !is_red(n);
    if (bet_type == 3) return (n & 1) == 0;
    if (bet_type == 4) return (n & 1) != 0;
    if (bet_type == 5) return n <= 18;
    if (bet_type == 6) return n >= 19;
    if (bet_type == 7) return n <= 12;
    if (bet_type == 8) return n >= 13 && n <= 24;
    return n >= 25;
}

static void mirror_score(void)
{
    int v = bankroll;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 = (unsigned char)spin_no;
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

static void small_at(int x, int y, const char *s, unsigned char c)
{
#ifdef SG6
    mini_text(x, y, s, c);
#else
    draw_text_xy(x, y, s, c, 1);
#endif
}

/* cor da casa: zero verde/amarelo, vermelho, preto (azul
 * nas paletas de 4 cores, que nao tem preto util) */
static unsigned char pocket_color(int n)
{
#ifdef SG6
    if (n == 0) return 0;               /* verde */
    return is_red(n) ? 3 : 2;           /* vermelho / azul=preto */
#elif defined(MONO)
    return C_TXT;
#else
    if (n == 0) return 1;               /* amarelo (fundo verde) */
    return is_red(n) ? 3 : 2;           /* vermelho / azul=preto */
#endif
}

static void header_line(char *buf)
{
    char num[10];
    scopy(buf, "SALDO ");
    num_to_str(num, bankroll); scat(buf, num);
    scat(buf, " GIRO ");
    num_to_str(num, spin_no); scat(buf, num);
}

/* mesa de apostas: zero a esquerda, 1-36 em 12 colunas
 * (linha de cima 3,6,..36; meio 2,5,..; baixo 1,4,..) */
static void draw_table(void)
{
    char buf[8];
    int n, col, row;
#ifdef SG6
    rect_el(0, 6, 4, 17, pocket_color(0));
    
    for (n = 1; n <= 36; n++) {
        col = (n - 1) / 3;
        row = 2 - ((n - 1) % 3);
        rect_el(5 + col * 5, 6 + row * 6, 4, 5, pocket_color(n));
        if (bet_covers(n))
            rect_el(5 + col * 5, 10 + row * 6, 4, 1, C_TXT);
        if (bet_type == 0 && n == chosen)
            rect_el(5 + col * 5, 6 + row * 6, 4, 1, C_TXT);
    }
    if (bet_type == 0 && chosen == 0)
        rect_el(0, 6, 4, 1, C_TXT);
#else
    rect(2, 28, 9, 37, pocket_color(0));
    small_at(4, 43, "0", C_BG);
    if (bet_type == 0 && chosen == 0)
        rect(2, 28, 9, 2, C_TXT);
    for (n = 1; n <= 36; n++) {
        int x, y;
        col = (n - 1) / 3;
        row = 2 - ((n - 1) % 3);
        x = 13 + col * 9;
        y = 28 + row * 13;
        rect(x, y, 8, 12, pocket_color(n));
        num_to_str(buf, n);
#ifdef MONO
        if (is_red(n))
            small_at(x + (8 - slen(buf) * 4) / 2, y + 3, buf, C_BG);
        else {
            rect(x, y, 8, 12, C_BG);
            small_at(x + (8 - slen(buf) * 4) / 2, y + 3, buf, C_TXT);
        }
#else
        small_at(x + (8 - slen(buf) * 4) / 2, y + 3, buf, C_TXT);
#endif
        if (bet_covers(n))
            rect(x, y + 10, 8, 2, C_TXT);
        if (bet_type == 0 && n == chosen)
            rect(x, y, 8, 2, C_TXT);
    }
#endif
}

static void draw_bet_screen(void)
{
    char buf[40], num[10];
    clear_screen();
#ifdef SG6
    num_to_str(buf, bankroll);
    scat(buf, " G");
    num_to_str(num, spin_no); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    draw_table();
    scopy(buf, type_names[bet_type]);
    if (bet_type == 0) {
        scat(buf, " ");
        num_to_str(num, chosen); scat(buf, num);
    }
    mini_text(1, 25, buf, C_TXT);
    scopy(buf, "APOSTA ");
    num_to_str(num, bet); scat(buf, num);
    scat(buf, " PAGA ");
    num_to_str(num, type_mult[bet_type]); scat(buf, num);
    mini_text(1, 30, buf, C_TXT);
    mini_text(1, 36, "Z X TIPO O P VALOR", C_TXT);
    mini_text(1, 41, "0 A 9 NUMERO ENTER", C_TXT);
#else
    header_line(buf);
    small_at(2, 2, buf, C_TXT);
    draw_small_centered(13, "MESA DE APOSTAS");
    draw_table();
    scopy(buf, "APOSTA: ");
    scat(buf, type_names[bet_type]);
    if (bet_type == 0) {
        scat(buf, " ");
        num_to_str(num, chosen); scat(buf, num);
    }
    scat(buf, "  $");
    num_to_str(num, bet); scat(buf, num);
    draw_small_centered(76, buf);
    scopy(buf, "PAGA ");
    num_to_str(num, type_mult[bet_type]); scat(buf, num);
    scat(buf, "/1  GANHA +");
    num_to_str(num, bet * type_mult[bet_type]); scat(buf, num);
    draw_small_centered(88, buf);
    draw_small_centered(108, "Z/X TIPO DE APOSTA");
    draw_small_centered(120, "0-9 NUMERO  O/P VALOR");
    draw_small_centered(140, "ENTER GIRA A RODA");
    draw_small_centered(164, "Q ENCERRA  META 500");
#endif
}

/* posicoes das 37 casas na elipse da roda */
#ifndef SG6
static const unsigned char wheel_x[37] = {
    64,72,81,88,95,102,107,110,113,114,114,112,109,104,99,92,85,
    77,68,60,51,43,36,29,24,19,16,14,14,15,18,21,26,33,40,47,56
};
static const unsigned char wheel_y[37] = {
    26,27,30,34,40,47,55,65,75,85,96,106,116,125,133,139,144,
    148,150,150,148,144,139,133,125,116,106,96,85,75,65,55,47,
    40,34,30,27
};
#else
static const unsigned char wheel_x[37] = {
    32,37,41,45,49,52,55,57,58,59,59,58,56,54,51,47,43,39,34,
    30,25,21,17,13,10,8,6,5,5,6,7,9,12,15,19,23,27
};
static const unsigned char wheel_y[37] = {
    5,5,6,8,9,12,15,18,21,24,28,31,34,37,39,42,43,44,45,45,
    44,43,42,39,37,34,31,28,24,21,18,15,12,9,8,6,5
};
#endif

static void draw_wheel(void)
{
    char buf[40], num[10];
    int i, cur;
    clear_screen();
    cur = wheel[ball_pos];
#ifdef SG6
    num_to_str(buf, bankroll);
    scat(buf, " A");
    num_to_str(num, bet); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    for (i = 0; i < 37; i++)
        rect_el(wheel_x[i], wheel_y[i], 2, 2,
                pocket_color(wheel[i]));
    rect_el(wheel_x[ball_pos], wheel_y[ball_pos], 2, 2, C_TXT);
    num_to_str(buf, cur);
    mini_text(28, 23, buf, C_TXT);
#else
    header_line(buf);
    small_at(2, 2, buf, C_TXT);
    for (i = 0; i < 37; i++) {
        int n = wheel[i];
#ifdef MONO
        if (n == 0 || is_red(n))
            rect(wheel_x[i] - 3, wheel_y[i] - 3, 7, 7, C_TXT);
        else {
            rect(wheel_x[i] - 3, wheel_y[i] - 3, 7, 7, C_TXT);
            rect(wheel_x[i] - 2, wheel_y[i] - 2, 5, 5, C_BG);
        }
#else
        rect(wheel_x[i] - 3, wheel_y[i] - 3, 7, 7, pocket_color(n));
#endif
    }
    rect(wheel_x[ball_pos] - 2, wheel_y[ball_pos] - 2, 5, 5, C_TXT);
    num_to_str(buf, cur);
    draw_text_xy(64 - slen(buf) * 4, 80, buf, C_TXT, 2);
    scopy(buf, type_names[bet_type]);
    if (bet_type == 0) {
        scat(buf, " ");
        num_to_str(num, chosen); scat(buf, num);
    }
    scat(buf, " $");
    num_to_str(num, bet); scat(buf, num);
    draw_small_centered(168, buf);
    draw_small_centered(180, "ESPACO PAUSA");
#endif
}

static void draw_result(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "RESULTADO", C_TXT);
    num_to_str(buf, result);
#ifdef SG6
    draw_text_xy(28, 10, buf, pocket_color(result), 1);
    if (result == 0)
        draw_small_centered(18, "ZERO VERDE");
    else
        draw_small_centered(18, is_red(result) ? "VERMELHO" : "PRETO");
#else
    draw_text_xy(64 - slen(buf) * 4, 44, buf, C_TXT, 2);
    rect(44, 62, 40, 8, pocket_color(result));
    if (result == 0)
        draw_small_centered(76, "ZERO VERDE");
    else
        draw_small_centered(76, is_red(result) ? "VERMELHO" : "PRETO");
#endif
    scopy(buf, type_names[bet_type]);
    if (bet_type == 0) {
        scat(buf, " ");
        num_to_str(num, chosen); scat(buf, num);
    }
    scat(buf, " $");
    num_to_str(num, bet); scat(buf, num);
#ifdef SG6
    draw_small_centered(26, buf);
#else
    draw_small_centered(92, buf);
#endif
    if (last_payout > 0)
        scopy(buf, "GANHOU +");
    else if (last_payout < 0)
        scopy(buf, "PERDEU ");
    else
        scopy(buf, "ZERO ");
    num_to_str(num, last_payout > 0 ? last_payout : -last_payout);
    scat(buf, num);
#ifdef SG6
    draw_small_centered(33, buf);
    header_line(buf);
    draw_small_centered(38, buf);
    draw_small_centered(43, "ENTER PROXIMA");
#else
    draw_small_centered(112, buf);
    header_line(buf);
    draw_small_centered(128, buf);
    draw_small_centered(156, "ENTER PROXIMA APOSTA");
    draw_small_centered(172, "Q ENCERRA");
#endif
}

static void draw_title(void)
{
    int i;
    clear_screen();
    draw_line(0, "ROULETTE", C_TXT);
    bet_type = 1;               /* mesa do titulo: vermelho */
    chosen = 0;
#ifdef SG6
    draw_table();
    draw_small_centered(28, "H AJUDA");
    draw_small_centered(40, "M OU FOGO");
#else
    draw_table();
    draw_small_centered(92, "ROLETA EUROPEIA");
    draw_small_centered(104, "ZERO UNICO 0 A 36");
    draw_small_centered(124, "SALDO 100 META 500");
    draw_small_centered(148, "H AJUDA");
    draw_small_centered(176, "M/ESPACO OU FOGO COMECA");
#endif
    (void)i;
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "NUMERO PAGA 35/1", C_TXT);
    draw_line(3, "DUZIA PAGA 2/1", C_TXT);
    draw_line(4, "COR PAR IMPAR 1/1", C_TXT);
    draw_line(5, "BAIXO ALTO 1/1", C_TXT);
    draw_line(6, "ZERO PERDE EXTERNA", C_TXT);
#ifndef SG6
    draw_line(7, "META 500", C_TXT);
#endif
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(9, "Z/X TIPO O/P VALOR", C_TXT);
    draw_line(10, "0-9 NUMERO ENTER GIRA", C_TXT);
    draw_line(12, "M OU FOGO VOLTA", C_TXT);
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
    scopy(buf, "GIROS ");
    num_to_str(num, spin_no); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "GANHOU ");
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

static void new_spin(void)
{
    spin_no++;
    result = -1;
    paused = 0;
    field = 0;
    while (bet_idx > 0 && bet_options[bet_idx] > bankroll)
        bet_idx--;
    bet = bet_options[bet_idx];
    game_state = 2;
    mirror_score();
    draw_bet_screen();
}

static void start_game(void)
{
    bankroll = 100;
    bet_idx = 1;
    bet = 10;
    spin_no = 0;
    wins = 0;
    losses = 0;
    illegal = 0;
    chosen = 7;
    bet_type = 0;
    last_payout = 0;
    last_credit = 0;
    ball_pos = 0;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    new_spin();
}

static void start_spin(void)
{
    if (bet > bankroll) {
        illegal++;
        sfx_bad();
        return;
    }
    bankroll_before = bankroll;
    bankroll -= bet;
    ball_pos = rng_next() % 37;
    spin_left = 55 + rng_next() % 25;
    spin_wait = 0;
    paused = 0;
    game_state = 3;
    mirror_score();
    draw_wheel();
    sfx_enc();
    poll_input();               /* sincroniza a matriz pos-som */
    ev_char = 0;
}

static void settle_spin(void)
{
    int credit = 0;
    result = wheel[ball_pos];
    if (bet_covers(result))
        credit = bet + bet * type_mult[bet_type];
    last_credit = credit;
    bankroll += credit;
    last_payout = bankroll - bankroll_before;
    if (last_payout > 0)
        wins++;
    else
        losses++;
    mirror_score();
    game_state = 4;
    draw_result();
    if (last_payout > 0)
        sfx_fanfare();
    else if (last_payout < 0)
        sfx_doom();
    else
        sfx_ok();
    poll_input();               /* sincroniza a matriz pos-som */
    ev_char = 0;
}

/* um quadro do giro: a bola avanca casa a casa e
 * desacelera perto do fim */
static void spin_frame(void)
{
    int delay;
    if (spin_wait > 0) {
        spin_wait--;
        return;
    }
    ball_pos++;
    if (ball_pos >= 37)
        ball_pos = 0;
    spin_left--;
    if (spin_left <= 0) {
        settle_spin();
        return;
    }
    if (spin_left > 40) delay = 0;
    else if (spin_left > 24) delay = 1;
    else if (spin_left > 12) delay = 2;
    else if (spin_left > 4) delay = 4;
    else delay = 7;
    spin_wait = delay;
    draw_wheel();
    beep(300, 6, 1);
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
    draw_bet_screen();
    sfx_ok();
}

static void change_type(int delta)
{
    bet_type += delta;
    if (bet_type < 0) bet_type = 9;
    if (bet_type > 9) bet_type = 0;
    draw_bet_screen();
    sfx_ok();
}

static void type_digit(int d)
{
    int n = chosen * 10 + d;
    if (n > 36)
        n = d;
    chosen = n;
    bet_type = 0;
    draw_bet_screen();
    sfx_ok();
}

static void next_spin_or_end(void)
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
        new_spin();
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
    game_state = 0;
    bankroll = 100;
    bet = 10;
    bet_idx = 1;
    spin_no = 0;
    wins = 0;
    losses = 0;
    illegal = 0;
    games = 0;
    score = 0;
    hi_score = 0;
    chosen = 7;
    bet_type = 1;
    field = 0;
    result = -1;
    last_payout = 0;
    last_credit = 0;
    bankroll_before = 100;
    ball_pos = 0;
    spin_left = 0;
    spin_wait = 0;
    paused = 0;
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
                /* fogo do joystick (tecla 9 divide a linha) */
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
                /* esquerda/direita: campo (tipo/numero/
                 * valor); cima/baixo: muda; fogo: gira */
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    field = (field + 2) % 3;
                    draw_bet_screen();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    field = (field + 1) % 3;
                    draw_bet_screen();
                } else if ((input & MOVE_UP)
                           && !(prev_joy & MOVE_UP)) {
                    if (field == 0)
                        change_type(1);
                    else if (field == 1) {
                        chosen = (chosen + 1) % 37;
                        bet_type = 0;
                        draw_bet_screen();
                        sfx_ok();
                    } else
                        change_bet(1);
                } else if ((input & MOVE_DOWN)
                           && !(prev_joy & MOVE_DOWN)) {
                    if (field == 0)
                        change_type(-1);
                    else if (field == 1) {
                        chosen = (chosen + 36) % 37;
                        bet_type = 0;
                        draw_bet_screen();
                        sfx_ok();
                    } else
                        change_bet(-1);
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE))
                    start_spin();
            } else if (ev_char >= '0' && ev_char <= '9')
                type_digit(ev_char - '0');
            else if (ev_char == 'Z')
                change_type(-1);
            else if (ev_char == 'X')
                change_type(1);
            else if (ev_char == 'O')
                change_bet(-1);
            else if (ev_char == 'P')
                change_bet(1);
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                start_spin();
            else if (ev_char == 'Q')
                end_session();
        } else if (game_state == 3) {
            if (ev_char == '\\'
                || (control_joystick_mode && ev_char == '9')) {
                paused = paused ^ 1;
                if (paused) {
#ifdef SG6
                    mini_text(44, 44, "PAUSA", C_TXT);
#else
                    draw_small_centered(12, "PAUSA");
#endif
                }
                else
                    draw_wheel();
                sfx_ok();
            } else if (!paused)
                spin_frame();
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    next_spin_or_end();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                next_spin_or_end();
            else if (ev_char == 'Q')
                end_session();
        }
        frame_wait();
    }
    return 0;
}
