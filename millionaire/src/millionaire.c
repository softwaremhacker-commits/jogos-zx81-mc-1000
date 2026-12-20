/*
 * MILLIONAIRE MC-1000 - conversao para o CCE MC-1000
 * ---------------------------------------------------
 * Simulacao de bolsa/negocios em implementacao 100%
 * original, escrita do zero em C (z88dk, alvo +mc1000):
 * comeca com 10000 creditos, meta de patrimonio liquido
 * de 100000 em 60 dias, seis empresas com precos diarios,
 * jornal que anuncia alta/queda do fechamento, corretagem,
 * dividendos, emprestimo com juros e falencia.
 * RESSALVA: a busca em descricoes publicas falhou na
 * sessao desta conversao, entao a edicao ZX81 de
 * Millionaire e as regras exatas dela NAO foram
 * confirmadas; nada foi presumido pelo nome alem do tema
 * bolsa/negocios indicado na tarefa, e as regras acima
 * sao originais desta versao (ver README). Nenhuma ROM
 * foi baixada e nenhum codigo, texto, desenho ou som de
 * qualquer original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 20 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias anteriores: modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz completa do
 * teclado direto pelo AY-3-8910 com reg7 reescrito a
 * cada varredura (entrada digitada; sem joystick).
 * Tres versoes do mesmo fonte: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, HUD em letras de bloco; A/S global, sem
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
#define C_PIP     3
#define C_MARK    3
#define C_DIM     0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_FACE    0
#define C_PIP     0
#define C_MARK    0
#define C_DIM     0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_FACE    0
#define C_PIP     3
#define C_MARK    3
#define C_DIM     0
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
 * Simulacao de bolsa original: comeca com 10000, meta de
 * patrimonio liquido de 100000 em 60 dias (o "milionario"
 * da sessao; valores em creditos). Seis empresas com
 * precos que andam todo dia (passeio aleatorio conforme a
 * volatilidade de cada uma). O jornal da manha anuncia um
 * fato de uma empresa que mexe no preco dela no fechamento
 * do dia (alta de 25-50% ou queda de 20-40%, alem do
 * passeio): ler o jornal e posicionar-se e o coracao do
 * jogo. Compra/venda com corretagem de 1% (minimo 1),
 * dividendos de 2% a cada 10 dias, emprestimo bancario de
 * ate 20000 com juros de 1% ao dia sobre a divida,
 * desdobramento 2:1 se o preco passar de 400. Falencia se
 * o patrimonio liquido zerar; fim do prazo no dia 61. */
#define NSTOCK 6
#define GOAL 100000L
#define DAY_LIMIT 60
#define LOAN_MAX 20000L

static const char *ticker[NSTOCK] = {
    "FER", "BNC", "PET", "TEC", "AGR", "OUR"
};
static const char *firm[NSTOCK] = {
    "FERRO", "BANCO", "PETRO", "TECNO", "AGRO", "OURO"
};
static const int base_price[NSTOCK] = {45, 80, 60, 30, 25, 120};
static const int volatility[NSTOCK] = {12, 8, 15, 20, 10, 6};
static const char *good_news[3] = {
    "CONTRATO NOVO", "LUCRO RECORDE", "EXPORTA MAIS"
};
static const char *bad_news[3] = {
    "GREVE", "PREJUIZO", "FISCALIZACAO"
};

/* estados: 0 titulo 1 ajuda 2 pregao 3 quantidade 4 fim */
int game_state;
long cash, loan, networth, hi_net;
int day, sel, end_kind, trades;
int price[NSTOCK], prev_price[NSTOCK], shares[NSTOCK];
int news_stock, news_dir, news_pct, news_text;
static unsigned char hist[NSTOCK][16];
static int qty_mode;            /* 0 compra 1 venda */
static char qty_buf[8];
static int qty_len;
static char msg1[34];
static char msg2[34];
static unsigned int rng_state;
static int help_from;

static int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0xFF);
}

static void lnum_to_str(char *dst, long value)
{
    char tmp[12];
    int i = 0, j = 0;
    if (value < 0) {
        dst[j++] = '-';
        value = -value;
    }
    if (value == 0)
        tmp[i++] = '0';
    while (value > 0) {
        tmp[i++] = (char)('0' + (int)(value % 10L));
        value /= 10L;
    }
    while (i > 0)
        dst[j++] = tmp[--i];
    dst[j] = 0;
}

static long calc_net(void)
{
    long t = cash - loan;
    int i;
    for (i = 0; i < NSTOCK; i++)
        t += (long)shares[i] * (long)price[i];
    return t;
}

static void mirror_score(void)
{
    long v = networth / 1000L;
    if (v < 0) v = 0;
    if (v > 255L) v = 255L;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    v = hi_net / 1000L;
    if (v > 255L) v = 255L;
    *(volatile unsigned char *)0x0124 = (unsigned char)v;
}

static void set_msg(const char *a, const char *b)
{
    scopy(msg1, a);
    scopy(msg2, b);
}

static void roll_news(void)
{
    news_stock = rng_next() % NSTOCK;
    news_dir = (rng_next() % 10 < 7) ? 1 : -1;
    news_pct = news_dir > 0 ? 25 + rng_next() % 26
                            : 20 + rng_next() % 21;
    news_text = rng_next() % 3;
}

/* ---------------- desenho -------------------------------------- */

/* linha de texto: CG6/RG6 fonte 3x5 (ate 31 colunas),
 * SG6 fonte mini de blocos (ate 16 colunas) */
static void txt_row(int row, const char *s, unsigned char c)
{
#ifdef SG6
    draw_text_xy(2, row * 6, s, c, 1);
#else
    draw_text_xy(2, 2 + row * 9, s, c, 1);
#endif
}

static void txt_center(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, row * 6, s, c, 1);
#else
    int x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 2 + row * 9, s, c, 1);
#endif
}

static void draw_scene(void)
{
    char buf[64], num[14];
    int i, pct;
    clear_screen();
    networth = calc_net();
    /* HUD */
#ifdef SG6
    scopy(buf, "D"); num_to_str(num, day); scat(buf, num);
    scat(buf, " P"); lnum_to_str(num, networth); scat(buf, num);
    scat(buf, " $"); lnum_to_str(num, cash); scat(buf, num);
    txt_row(0, buf, C_TXT);
    if (game_state == 3) {
        scopy(buf, qty_mode == 0 ? "COMPRA " : "VENDE ");
        scat(buf, ticker[sel]); scat(buf, " ");
        qty_buf[qty_len] = 0;
        scat(buf, qty_buf); scat(buf, "_");
        txt_row(1, buf, C_TXT);
    } else {
        scopy(buf, ticker[news_stock]);
        scat(buf, news_dir > 0 ? " SOBE HOJE" : " CAI HOJE");
        txt_row(1, buf, news_dir > 0 ? C_DIM : C_MARK);
    }
#else
    scopy(buf, "DIA "); num_to_str(num, day); scat(buf, num);
    scat(buf, " CAIXA "); lnum_to_str(num, cash); scat(buf, num);
    scat(buf, " DIV "); lnum_to_str(num, loan); scat(buf, num);
    txt_row(0, buf, C_TXT);
    scopy(buf, "PATRIMONIO "); lnum_to_str(num, networth);
    scat(buf, num); scat(buf, " META 100000");
    txt_row(1, buf, C_FACE);
    scopy(buf, "JORNAL: "); scat(buf, firm[news_stock]);
    scat(buf, " ");
    scat(buf, news_dir > 0 ? good_news[news_text]
                           : bad_news[news_text]);
    txt_row(2, buf, news_dir > 0 ? C_FACE : C_MARK);
    txt_row(3, "  EMPRESA   PRECO  VAR%  ACOES", C_TXT);
#endif
    for (i = 0; i < NSTOCK; i++) {
        pct = prev_price[i] > 0
            ? (price[i] - prev_price[i]) * 100 / prev_price[i] : 0;
#ifdef SG6
        num_to_str(buf, i + 1); scat(buf, ticker[i]);
        scat(buf, " "); num_to_str(num, price[i]); scat(buf, num);
        scat(buf, pct >= 0 ? " +" : " ");
        num_to_str(num, pct); scat(buf, num);
        scat(buf, " "); num_to_str(num, shares[i]); scat(buf, num);
        txt_row(2 + i, buf,
                i == sel ? C_MARK : C_TXT);
#else
        scopy(buf, i == sel ? "> " : "  ");
        num_to_str(num, i + 1); scat(buf, num);
        scat(buf, " "); scat(buf, firm[i]);
        while (slen(buf) < 13) scat(buf, " ");
        num_to_str(num, price[i]); scat(buf, num);
        while (slen(buf) < 19) scat(buf, " ");
        if (pct >= 0) scat(buf, "+");
        num_to_str(num, pct); scat(buf, num);
        while (slen(buf) < 25) scat(buf, " ");
        num_to_str(num, shares[i]); scat(buf, num);
        txt_row(4 + i, buf, i == sel ? C_MARK : C_TXT);
#endif
    }
    if (game_state == 3) {
        scopy(buf, qty_mode == 0 ? "COMPRAR " : "VENDER ");
        scat(buf, ticker[sel]); scat(buf, " QTD ");
        qty_buf[qty_len] = 0;
        scat(buf, qty_buf); scat(buf, "_");
        txt_row(10, buf, C_TXT);
        txt_row(11, "T=TUDO ENTER X=SAI", C_TXT);
        return;
    }
#ifdef SG6
    return;
#else
    txt_row(10, msg1, C_TXT);
    txt_row(11, msg2, C_TXT);
    txt_row(12, "1-6 ESCOLHE C COMPRA V VENDE", C_FACE);
    txt_row(13, "N FECHA O DIA E EMPRESTIMO", C_FACE);
    txt_row(14, "D PAGA DIVIDA A AJUDA Q SAI", C_FACE);
    /* grafico de 16 dias da empresa selecionada */
    scopy(buf, "GRAFICO "); scat(buf, firm[sel]);
    txt_row(15, buf, C_TXT);
    for (i = 0; i < 16; i++) {
        int h = (int)hist[sel][i] / 3;
        if (h < 1) h = 1;
        if (h > 40) h = 40;
        rect(6 + i * 7, 188 - h, 5, h,
             i == 15 ? C_MARK : C_FACE);
    }
#endif
}

static void draw_title(void)
{
    int i;
    clear_screen();
    draw_line(0, "MILLIONAIRE", C_TXT);
    draw_line(1, "BOLSA ZX81", C_FACE);
#ifndef SG6
    for (i = 0; i < 12; i++) {
        int h = 6 + (i * i) / 4;
        rect(10 + i * 9, 118 - h, 6, h,
             i % 3 == 2 ? C_MARK : C_FACE);
    }
    txt_center(14, "10000 P/ 100000 EM 60 DIAS", C_TXT);
    txt_center(15, "LEIA O JORNAL TODO DIA", C_TXT);
    txt_center(17, "MARCELO COELHO SILVA", C_TXT);
    txt_center(19, "ENTER COMECA  A AJUDA", C_FACE);
#else
    for (i = 0; i < 12; i++) {
        int h = 1 + i / 3;
        rect_el(4 + i * 5, 22 - h, 3, h,
                i % 3 == 2 ? C_MARK : C_DIM);
    }
    txt_center(4, "META 100000", C_TXT);
    txt_center(5, "1-6 C V N E D Q", C_TXT);
    txt_center(6, "M COELHO SILVA", C_TXT);
    txt_center(7, "ENTER A AJUDA", C_FACE);
#endif
    if (hi_net > 0) {
        char buf[40], num[14];
        scopy(buf, "RECORDE ");
        lnum_to_str(num, hi_net); scat(buf, num);
#ifndef SG6
        txt_center(18, buf, C_FACE);
#else
        txt_center(4, buf, C_FACE);
#endif
    }
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "META 100000", C_TXT);
    draw_line(3, "EM 60 DIAS", C_TXT);
    draw_line(4, "JORNAL ANUNCIA", C_FACE);
    draw_line(5, "ALTA OU QUEDA", C_FACE);
    draw_line(6, "DO FECHAMENTO", C_FACE);
#ifndef SG6
    txt_center(11, "1-6 EMPRESA C COMPRA V VENDE", C_TXT);
    txt_center(12, "QTD+ENTER T=TUDO DEL APAGA", C_TXT);
    txt_center(13, "N FECHA O DIA E MUDA PRECOS", C_TXT);
    txt_center(14, "E EMPRESTIMO D PAGA DIVIDA", C_TXT);
    txt_center(15, "CORRETAGEM 1% DIVIDENDO 2%", C_TXT);
    txt_center(16, "JUROS 1% AO DIA NA DIVIDA", C_MARK);
    txt_center(18, "ENTER VOLTA", C_FACE);
#else
    txt_center(7, "ENTER VOLTA", C_FACE);
#endif
}

static void draw_end(void)
{
    char buf[40], num[14];
    clear_screen();
    if (end_kind == 1) {
        draw_line(0, "MILIONARIO!", C_FACE);
        draw_line(2, "META BATIDA", C_TXT);
    } else if (end_kind == 2) {
        draw_line(0, "FALENCIA", C_MARK);
        draw_line(2, "PATRIMONIO ZERO", C_TXT);
    } else if (end_kind == 3) {
        draw_line(0, "FIM DO PRAZO", C_MARK);
        draw_line(2, "60 DIAS", C_TXT);
    } else {
        draw_line(0, "SESSAO", C_TXT);
        draw_line(1, "ENCERRADA", C_TXT);
    }
    scopy(buf, "PAT ");
    lnum_to_str(num, networth); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "DIA ");
    num_to_str(num, day); scat(buf, num);
    scat(buf, " NEGOCIOS ");
    num_to_str(num, trades); scat(buf, num);
#ifndef SG6
    txt_center(9, buf, C_TXT);
    txt_center(11, "ENTER VOLTA", C_FACE);
#else
    txt_center(6, buf, C_TXT);
    txt_center(7, "ENTER VOLTA", C_FACE);
#endif
}

/* ---------------- regras --------------------------------------- */

static void end_game(int kind)
{
    end_kind = kind;
    game_state = 4;
    networth = calc_net();
    if (networth > hi_net)
        hi_net = networth;
    mirror_score();
    draw_end();
    if (kind == 1)
        sfx_fanfare();
    else if (kind == 2)
        sfx_doom();
    else
        sfx_enc();
}

static void check_end(void)
{
    if (game_state == 4)
        return;
    networth = calc_net();
    mirror_score();
    if (networth >= GOAL)
        end_game(1);
    else if (networth <= 0L)
        end_game(2);
    else if (day > DAY_LIMIT)
        end_game(3);
}

static void new_game(void)
{
    int i, j;
    cash = 10000L;
    loan = 0L;
    day = 1;
    sel = 0;
    trades = 0;
    end_kind = 0;
    for (i = 0; i < NSTOCK; i++) {
        price[i] = base_price[i];
        prev_price[i] = base_price[i];
        shares[i] = 0;
        for (j = 0; j < 16; j++)
            hist[i][j] = (unsigned char)(base_price[i] / 2);
    }
    rng_state = (unsigned int)(ticks * 977U + 24681U);
    roll_news();
    set_msg("PREGAO ABERTO", "LEIA O JORNAL E INVISTA");
    game_state = 2;
    networth = calc_net();
    mirror_score();
    draw_scene();
}

static void do_buy(long qty)
{
    long cost, fee, afford;
    if (qty <= 0L) {
        set_msg("QUANTIDADE ZERO", "");
        sfx_bad();
        return;
    }
    afford = cash / (long)price[sel];
    if (qty > afford)
        qty = afford;
    if (qty > 30000L - (long)shares[sel])
        qty = 30000L - (long)shares[sel];
    if (qty <= 0L) {
        set_msg("SEM CAIXA P/ COMPRAR", "VENDA OU EMPRESTIMO E");
        sfx_bad();
        return;
    }
    cost = qty * (long)price[sel];
    fee = cost / 100L;
    if (fee < 1L) fee = 1L;
    if (cost + fee > cash) {
        qty--;
        if (qty <= 0L) {
            set_msg("SEM CAIXA P/ TAXA", "");
            sfx_bad();
            return;
        }
        cost = qty * (long)price[sel];
        fee = cost / 100L;
        if (fee < 1L) fee = 1L;
    }
    cash -= cost + fee;
    shares[sel] += (int)qty;
    trades++;
    {
        char buf[34], num[14];
        scopy(buf, "COMPROU ");
        lnum_to_str(num, qty); scat(buf, num);
        scat(buf, " "); scat(buf, ticker[sel]);
        set_msg(buf, "BOA SORTE NO FECHAMENTO");
    }
    sfx_ok();
}

static void do_sell(long qty)
{
    long gross, fee;
    if (qty > (long)shares[sel])
        qty = (long)shares[sel];
    if (qty <= 0L) {
        set_msg("SEM ACOES DESSA EMPRESA", "");
        sfx_bad();
        return;
    }
    gross = qty * (long)price[sel];
    fee = gross / 100L;
    if (fee < 1L) fee = 1L;
    cash += gross - fee;
    shares[sel] -= (int)qty;
    trades++;
    {
        char buf[34], num[14];
        scopy(buf, "VENDEU ");
        lnum_to_str(num, qty); scat(buf, num);
        scat(buf, " "); scat(buf, ticker[sel]);
        set_msg(buf, "CAIXA REFORCADO");
    }
    sfx_ok();
}

static long qty_value(void)
{
    int i;
    long v = 0L;
    for (i = 0; i < qty_len; i++)
        v = v * 10L + (long)(qty_buf[i] - '0');
    return v;
}

static void close_day(void)
{
    int i, j, move, p;
    long interest, dividend;
    for (i = 0; i < NSTOCK; i++) {
        prev_price[i] = price[i];
        move = (rng_next() % (2 * volatility[i] + 1))
               - volatility[i];
        if (i == news_stock)
            move += news_dir * news_pct;
        p = price[i] * (100 + move) / 100;
        if (p < 2) p = 2;
        price[i] = p;
        if (price[i] > 400) {           /* desdobramento 2:1 */
            price[i] /= 2;
            shares[i] *= 2;
        }
        for (j = 0; j < 15; j++)
            hist[i][j] = hist[i][j + 1];
        hist[i][15] = (unsigned char)(price[i] / 2 > 255
                                      ? 255 : price[i] / 2);
    }
    interest = loan / 100L;
    cash -= interest;
    dividend = 0L;
    if (day % 10 == 0) {
        for (i = 0; i < NSTOCK; i++)
            dividend += (long)shares[i] * (long)price[i] / 50L;
        cash += dividend;
    }
    day++;
    roll_news();
    {
        char buf[34], num[14];
        scopy(buf, "FECHOU DIA ");
        num_to_str(num, day - 1); scat(buf, num);
        scat(buf, ". NOVO JORNAL");
        if (dividend > 0L) {
            scopy(msg2, "DIVIDENDOS +");
            lnum_to_str(num, dividend); scat(msg2, num);
            scopy(msg1, buf);
        } else if (interest > 0L) {
            scopy(msg2, "JUROS -");
            lnum_to_str(num, interest); scat(msg2, num);
            scopy(msg1, buf);
        } else {
            set_msg(buf, "PRECOS NOVOS NA TABELA");
        }
    }
    sfx_enc();
    check_end();
    if (game_state != 4)
        draw_scene();
}

static void handle_key(int ch)
{
    if (game_state == 0) {
        if (ch == 'A') {
            help_from = 0;
            game_state = 1;
            draw_help();
        } else if (ch == '[' || ch == '\\' || ch == 'M') {
            control_joystick_mode = 0;
            new_game();
        }
        return;
    }
    if (game_state == 1) {
        if (ch == '[' || ch == '\\' || ch == 'M' || ch == 'X') {
            if (help_from == 2) {
                game_state = 2;
                draw_scene();
            } else {
                game_state = 0;
                draw_title();
            }
        }
        return;
    }
    if (game_state == 4) {
        if (ch == '[' || ch == '\\' || ch == 'M') {
            game_state = 0;
            draw_title();
        }
        return;
    }
    if (game_state == 3) {              /* quantidade */
        if (ch >= '0' && ch <= '9') {
            if (qty_len < 6) {
                qty_buf[qty_len++] = (char)ch;
                draw_scene();
            }
        } else if (ch == ']') {         /* DEL */
            if (qty_len > 0)
                qty_len--;
            draw_scene();
        } else if (ch == 'T') {
            game_state = 2;
            if (qty_mode == 0)
                do_buy(1000000L);
            else
                do_sell(1000000L);
            check_end();
            if (game_state != 4)
                draw_scene();
        } else if (ch == '[') {         /* ENTER */
            long q = qty_value();
            game_state = 2;
            if (qty_mode == 0)
                do_buy(q);
            else
                do_sell(q);
            check_end();
            if (game_state != 4)
                draw_scene();
        } else if (ch == 'X') {
            game_state = 2;
            set_msg("CANCELADO", "");
            draw_scene();
        }
        return;
    }
    /* pregao */
    if (ch >= '1' && ch <= '6') {
        sel = ch - '1';
        draw_scene();
    } else if (ch == 'C') {
        qty_mode = 0;
        qty_len = 0;
        game_state = 3;
        draw_scene();
    } else if (ch == 'V') {
        qty_mode = 1;
        qty_len = 0;
        game_state = 3;
        draw_scene();
    } else if (ch == 'N') {
        close_day();
    } else if (ch == 'E') {
        if (loan + 5000L <= LOAN_MAX) {
            loan += 5000L;
            cash += 5000L;
            set_msg("EMPRESTIMO +5000", "JUROS 1% AO DIA");
            sfx_ok();
        } else {
            set_msg("LIMITE DE EMPRESTIMO", "PAGUE COM D");
            sfx_bad();
        }
        networth = calc_net();
        mirror_score();
        draw_scene();
    } else if (ch == 'D') {
        long pay = cash < loan ? cash : loan;
        if (pay > 0L) {
            cash -= pay;
            loan -= pay;
            set_msg("DIVIDA PAGA (PARTE/TUDO)", "");
            sfx_ok();
        } else {
            set_msg("NADA A PAGAR/SEM CAIXA", "");
            sfx_bad();
        }
        networth = calc_net();
        mirror_score();
        draw_scene();
    } else if (ch == 'A') {
        help_from = 2;
        game_state = 1;
        draw_help();
    } else if (ch == 'Q') {
        end_game(4);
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
    game_state = 0;
    cash = 0L;
    loan = 0L;
    networth = 0L;
    hi_net = 0L;
    day = 0;
    sel = 0;
    end_kind = 0;
    trades = 0;
    news_stock = 0;
    news_dir = 1;
    news_pct = 0;
    news_text = 0;
    for (i = 0; i < NSTOCK; i++) {
        price[i] = base_price[i];
        prev_price[i] = base_price[i];
        shares[i] = 0;
    }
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
        poll_input();
        if (ev_char)
            handle_key(ev_char);
        frame_wait();
    }
    return 0;
}
