/*
 * LUDO MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do Ludo: um jogador
 * contra a CPU, quatro peoes para cada lado, circuito de
 * 52 casas, sair da base so com 6, 6 joga de novo,
 * capturar peao adversario na mesma casa (exceto casas
 * seguras: saidas e estrelas), reta final propria e
 * chegada exata; vence quem trouxer os quatro peoes.
 * RESSALVA: a busca publica indicou um Ludo num compendio
 * ZX81 da Dymond Software, mas a edicao e as regras
 * exatas dela NAO foram confirmadas; nada foi presumido
 * alem das regras classicas do Ludo, e as adaptacoes
 * estao declaradas no README. Nenhuma ROM foi baixada e
 * nenhum codigo, desenho ou som de qualquer original foi
 * copiado.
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
 * Ludo classico, 1 jogador contra a CPU, 4 peoes cada.
 * Progresso do peao: -1 base, 0..50 circuito de 52 casas
 * (saida do jogador na casa global 0, da CPU na 26),
 * 51..55 reta final propria, 56 chegada (exata). Sair da
 * base so com 6; 6 joga de novo; pousar em casa do
 * circuito com peao adversario captura (volta a base),
 * exceto nas casas seguras globais 0, 8, 13, 21, 26, 34,
 * 39 e 47 (saidas e estrelas). Sem bloqueio de dois
 * peoes. CPU: chegada > captura > sair da base > reta
 * final > peao mais avancado, empate pelo primeiro.
 * dice_script e o roteiro de dados do harness de teste
 * (vazio no jogo normal, dado pelo gerador). */

/* estados: 0 titulo 1 ajuda 2 rolar 3 escolher 4 fim */
int game_state;
int player_pos[4], cpu_pos[4];
int dice, cursor, turn_no, rolls, cpu_rolls;
int captures, cpu_captures, illegal, passes, cpu_passes;
int player_home, cpu_home, wins, losses, games;
int score, hi_score;
int dice_script[128], dice_spos, dice_slen;
char msg[36];
static unsigned int rng_state;

static const unsigned char track_x[52] = {
    1,2,3,4,5,6,6,6,6,6,6,7,8,8,8,8,8,9,10,11,12,13,14,14,14,
    13,12,11,10,9,8,8,8,8,8,8,7,6,6,6,6,6,5,4,3,2,1,0,0,0
};
static const unsigned char track_y[52] = {
    6,6,6,6,6,5,4,3,2,1,0,0,0,1,2,3,4,5,6,6,6,6,6,6,7,
    8,8,8,8,8,9,10,11,12,13,14,14,14,13,12,11,10,9,8,8,8,8,8,8,7,6
};

static int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0xFFU);
}

static int roll_dice(void)
{
    if (dice_spos < dice_slen)
        return dice_script[dice_spos++];
    return rng_next() % 6 + 1;
}

static int legal_dest(int pos, int d)
{
    if (pos == -1)
        return d == 6 ? 0 : -2;
    if (pos + d > 56)
        return -2;
    return pos + d;
}

static int global_sq(int side, int prog)
{
    int g = prog + (side == 0 ? 0 : 26);
    if (g >= 52)
        g -= 52;
    return g;
}

static int is_safe(int g)
{
    if (g == 0 || g == 8 || g == 13 || g == 21)
        return 1;
    if (g == 26 || g == 34 || g == 39 || g == 47)
        return 1;
    return 0;
}

static int capture_count(int side, int idx, int d)
{
    int *pos = side == 0 ? player_pos : cpu_pos;
    int *opp = side == 0 ? cpu_pos : player_pos;
    int dest = legal_dest(pos[idx], d);
    int g, i, n;
    if (dest < 0 || dest > 50)
        return 0;
    g = global_sq(side, dest);
    if (is_safe(g))
        return 0;
    n = 0;
    for (i = 0; i < 4; i++)
        if (opp[i] >= 0 && opp[i] <= 50
            && global_sq(1 - side, opp[i]) == g)
            n++;
    return n;
}

static int any_legal(int side, int d)
{
    int *pos = side == 0 ? player_pos : cpu_pos;
    int i;
    for (i = 0; i < 4; i++)
        if (legal_dest(pos[i], d) != -2)
            return 1;
    return 0;
}

static int choose_cpu(int d)
{
    int i, best, best_score, dest, s;
    best = -1;
    best_score = -1;
    for (i = 0; i < 4; i++) {
        dest = legal_dest(cpu_pos[i], d);
        if (dest == -2)
            continue;
        s = dest;
        if (dest == 56)
            s = 100;
        else if (capture_count(1, i, d) > 0)
            s = 80;
        else if (cpu_pos[i] == -1)
            s = 70;
        else if (dest >= 51)
            s = 60 + dest;
        if (s > best_score) {
            best_score = s;
            best = i;
        }
    }
    return best;
}

static void recount_home(void)
{
    int i;
    player_home = 0;
    cpu_home = 0;
    for (i = 0; i < 4; i++) {
        if (player_pos[i] == 56)
            player_home++;
        if (cpu_pos[i] == 56)
            cpu_home++;
    }
    score = player_home;
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)player_home;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)cpu_home;
}

/* move o peao; devolve quantos capturou */
static int apply_move(int side, int idx, int d)
{
    int *pos = side == 0 ? player_pos : cpu_pos;
    int *opp = side == 0 ? cpu_pos : player_pos;
    int dest = legal_dest(pos[idx], d);
    int cap = capture_count(side, idx, d);
    int g, i;
    pos[idx] = dest;
    if (cap > 0) {
        g = global_sq(side, dest);
        for (i = 0; i < 4; i++)
            if (opp[i] >= 0 && opp[i] <= 50
                && global_sq(1 - side, opp[i]) == g)
                opp[i] = -1;
        if (side == 0)
            captures += cap;
        else
            cpu_captures += cap;
    }
    recount_home();
    return cap;
}

static void set_msg_move(const char *who, int idx, int d,
                         int cap)
{
    char num[6];
    scopy(msg, who);
    scat(msg, " DADO ");
    num_to_str(num, d); scat(msg, num);
    scat(msg, " PEAO ");
    num_to_str(num, idx + 1); scat(msg, num);
    if (cap > 0)
        scat(msg, " CAPTUROU!");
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

/* celula do tabuleiro 15x15 -> tela */
static void cell_xy(int side, int idx, int *cx, int *cy)
{
    int pos = side == 0 ? player_pos[idx] : cpu_pos[idx];
    int g;
    if (pos == -1) {
        if (side == 0) {
            *cx = 1 + (idx & 1) * 2;
            *cy = 1 + (idx >> 1) * 2;
        } else {
            *cx = 11 + (idx & 1) * 2;
            *cy = 11 + (idx >> 1) * 2;
        }
    } else if (pos <= 50) {
        g = global_sq(side, pos);
        *cx = track_x[g];
        *cy = track_y[g];
    } else if (pos <= 55) {
        *cy = 7;
        *cx = side == 0 ? pos - 50 : 64 - pos;
    } else {
        *cy = 7;
        *cx = side == 0 ? 6 : 8;
    }
}

#ifndef SG6
static void txt_at(int x, int y, const char *s, unsigned char c)
{
    draw_text_xy(x, y, s, c, 1);
}

#define BX 4
#define BY 24
#define CELL 8

static void draw_cell(int cx, int cy, unsigned char c)
{
    rect(BX + cx * CELL, BY + cy * CELL, CELL - 1, CELL - 1, c);
}

static void draw_board(void)
{
    int i, cx, cy;
    char num[4];
    /* circuito */
    for (i = 0; i < 52; i++) {
        draw_cell(track_x[i], track_y[i], C_FACE);
        if (is_safe(i))
            rect(BX + track_x[i] * CELL + 2,
                 BY + track_y[i] * CELL + 2, 3, 3, C_MARK);
    }
#ifdef MONO
    /* grade da cruz com poucas linhas (contorno por casa
     * deixava o redesenho lento demais) */
    for (i = 0; i <= 6; i++) {
        rect(BX + 6 * CELL, BY + i * CELL, 3 * CELL, 1, C_TXT);
        rect(BX + 6 * CELL, BY + (9 + i) * CELL, 3 * CELL, 1,
             C_TXT);
        rect(BX + i * CELL, BY + 6 * CELL, 1, 3 * CELL, C_TXT);
        rect(BX + (9 + i) * CELL, BY + 6 * CELL, 1, 3 * CELL,
             C_TXT);
    }
    for (i = 6; i <= 9; i++) {
        rect(BX + i * CELL, BY, 1, 6 * CELL, C_TXT);
        rect(BX + i * CELL, BY + 9 * CELL, 1, 6 * CELL, C_TXT);
        rect(BX, BY + i * CELL, 6 * CELL, 1, C_TXT);
        rect(BX + 9 * CELL, BY + i * CELL, 6 * CELL, 1, C_TXT);
    }
#endif
    /* retas finais e centro */
    for (i = 1; i <= 5; i++) {
        draw_cell(i, 7, C_MARK);
        draw_cell(14 - i, 7, C_DIM);
    }
    draw_cell(6, 7, C_MARK);
    draw_cell(7, 7, C_FACE);
    draw_cell(8, 7, C_DIM);
    /* bases nos cantos: contorno e vagas dos peoes */
    rect(BX, BY, 6 * CELL, 2, C_MARK);
    rect(BX, BY + 6 * CELL - 2, 6 * CELL, 2, C_MARK);
    rect(BX, BY, 2, 6 * CELL, C_MARK);
    rect(BX + 6 * CELL - 2, BY, 2, 6 * CELL, C_MARK);
    rect(BX + 9 * CELL, BY + 9 * CELL, 6 * CELL, 2, C_DIM);
    rect(BX + 9 * CELL, BY + 15 * CELL - 2, 6 * CELL, 2, C_DIM);
    rect(BX + 9 * CELL, BY + 9 * CELL, 2, 6 * CELL, C_DIM);
    rect(BX + 15 * CELL - 2, BY + 9 * CELL, 2, 6 * CELL, C_DIM);
    for (i = 0; i < 4; i++) {
        draw_cell(1 + (i & 1) * 2, 1 + (i >> 1) * 2, C_FACE);
        draw_cell(11 + (i & 1) * 2, 11 + (i >> 1) * 2, C_FACE);
    }
    /* peoes: CPU primeiro, jogador por cima */
    for (i = 0; i < 4; i++) {
        cell_xy(1, i, &cx, &cy);
        rect(BX + cx * CELL, BY + cy * CELL, CELL - 1,
             CELL - 1, C_DIM);
        num_to_str(num, i + 1);
#ifdef MONO
        txt_at(BX + cx * CELL + 2, BY + cy * CELL + 1, num,
               C_FACE);
#else
        txt_at(BX + cx * CELL + 2, BY + cy * CELL + 1, num,
               C_TXT);
#endif
    }
    for (i = 0; i < 4; i++) {
        cell_xy(0, i, &cx, &cy);
        rect(BX + cx * CELL, BY + cy * CELL, CELL - 1,
             CELL - 1, C_MARK);
        num_to_str(num, i + 1);
#ifdef MONO
        txt_at(BX + cx * CELL + 2, BY + cy * CELL + 1, num,
               C_FACE);
#else
        txt_at(BX + cx * CELL + 2, BY + cy * CELL + 1, num,
               C_TXT);
#endif
        if (i == cursor && game_state == 3) {
            rect(BX + cx * CELL - 1, BY + cy * CELL - 1,
                 CELL + 1, 1, C_TXT);
            rect(BX + cx * CELL - 1,
                 BY + cy * CELL + CELL - 1, CELL + 1, 1,
                 C_TXT);
        }
    }
}

static void draw_scene(void)
{
    char buf[40], num[10];
    clear_screen();
    scopy(buf, "VOCE ");
    num_to_str(num, player_home); scat(buf, num);
    scat(buf, "/4 CPU ");
    num_to_str(num, cpu_home); scat(buf, num);
    scat(buf, "/4 DADO ");
    num_to_str(num, dice); scat(buf, num);
    txt_at(2, 2, buf, C_TXT);
    scopy(buf, "CAPTURAS ");
    num_to_str(num, captures); scat(buf, num);
    scat(buf, " X ");
    num_to_str(num, cpu_captures); scat(buf, num);
    scat(buf, " VEZ ");
    num_to_str(num, turn_no); scat(buf, num);
    txt_at(2, 12, buf, C_TXT);
    draw_board();
    draw_small_centered(148, msg);
    if (game_state == 2)
        draw_small_centered(162, "ENTER ROLA O DADO");
    else if (game_state == 3 && any_legal(0, dice))
        draw_small_centered(162, "1-4 OU Z/X+ENTER MOVE");
    else if (game_state == 3)
        draw_small_centered(162, "SEM JOGADA ENTER PASSA");
    draw_small_centered(176, "Q ENCERRA");
}
#else /* SG6: casa = 1 byte de caractere (2x3 elementos),
       * tabuleiro 30x45 a esquerda e HUD mini a direita;
       * assim a cor de cada casa nao vaza para a vizinha */
#define SBX 0
#define SBY 0

static void draw_cell_sg(int cx, int cy, unsigned char c)
{
    rect_el(SBX + cx * 2, SBY + cy * 3, 2, 3, c);
}

static void draw_scene(void)
{
    char buf[16], num[10];
    int i, cx, cy;
    clear_screen();
    for (i = 0; i < 4; i++) {
        draw_cell_sg(1 + (i & 1) * 2, 1 + (i >> 1) * 2, C_FACE);
        draw_cell_sg(11 + (i & 1) * 2, 11 + (i >> 1) * 2,
                     C_FACE);
    }
    for (i = 0; i < 52; i++)
        draw_cell_sg(track_x[i], track_y[i],
                     is_safe(i) ? C_MARK : C_FACE);
    for (i = 1; i <= 5; i++) {
        draw_cell_sg(i, 7, C_MARK);
        draw_cell_sg(14 - i, 7, C_DIM);
    }
    draw_cell_sg(6, 7, C_MARK);
    draw_cell_sg(7, 7, C_FACE);
    draw_cell_sg(8, 7, C_DIM);
    for (i = 0; i < 4; i++) {
        cell_xy(1, i, &cx, &cy);
        draw_cell_sg(cx, cy, C_DIM);
    }
    for (i = 0; i < 4; i++) {
        cell_xy(0, i, &cx, &cy);
        draw_cell_sg(cx, cy,
                     i == cursor && game_state == 3
                         ? C_TXT : C_MARK);
    }
    scopy(buf, "VOCE ");
    num_to_str(num, player_home); scat(buf, num);
    mini_text(34, 3, buf, C_TXT);
    scopy(buf, "CPU ");
    num_to_str(num, cpu_home); scat(buf, num);
    mini_text(34, 9, buf, C_TXT);
    scopy(buf, "DADO ");
    num_to_str(num, dice); scat(buf, num);
    mini_text(34, 15, buf, C_TXT);
    scopy(buf, "CAP ");
    num_to_str(num, captures); scat(buf, num);
    scat(buf, "X");
    num_to_str(num, cpu_captures); scat(buf, num);
    mini_text(34, 21, buf, C_TXT);
    if (game_state == 2) {
        mini_text(34, 30, "ENTER", C_TXT);
        mini_text(34, 36, "ROLA", C_TXT);
    } else if (game_state == 3 && any_legal(0, dice)) {
        mini_text(34, 30, "1 A 4", C_TXT);
        mini_text(34, 36, "MOVE", C_TXT);
    } else if (game_state == 3) {
        mini_text(34, 30, "ENTER", C_TXT);
        mini_text(34, 36, "PASSA", C_TXT);
    }
}
#endif

static void draw_title(void)
{
    int i;
    clear_screen();
    draw_line(0, "LUDO", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
#ifdef SG6
    for (i = 0; i < 4; i++)
        rect_el(14 + i * 10, 16, 6, 6, i & 1 ? C_DIM : C_MARK);
    draw_small_centered(28, "H AJUDA");
    draw_small_centered(36, "M OU FOGO");
#else
    for (i = 0; i < 4; i++) {
        rect(28 + i * 20, 52, 14, 14, i & 1 ? C_DIM : C_MARK);
        rect(32 + i * 20, 56, 6, 6, C_TXT);
    }
    draw_small_centered(84, "4 PEOES CONTRA A CPU");
    draw_small_centered(96, "SAIA COM 6 CAPTURE");
    draw_small_centered(108, "CHEGUE EXATO");
    draw_small_centered(132, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "4 PEOES CADA", C_TXT);
    draw_line(3, "SAIR SO COM 6", C_TXT);
    draw_line(4, "6 JOGA DE NOVO", C_TXT);
    draw_line(5, "POUSAR CAPTURA", C_TXT);
    draw_line(6, "ESTRELA PROTEGE", C_TXT);
    draw_line(7, "CHEGADA EXATA", C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(8, "4 EM CASA VENCE", C_TXT);
    draw_line(9, "1-4 MOVE O PEAO", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (player_home >= 4)
        draw_line(2, "VOCE VENCEU!", C_TXT);
    else if (cpu_home >= 4)
        draw_line(2, "CPU VENCEU", C_TXT);
    else
        draw_line(2, "PARTIDA ENCERRADA", C_TXT);
    scopy(buf, "VOCE ");
    num_to_str(num, player_home); scat(buf, num);
    scat(buf, "/4");
    draw_line(4, buf, C_TXT);
    scopy(buf, "CPU ");
    num_to_str(num, cpu_home); scat(buf, num);
    scat(buf, "/4");
    draw_line(5, buf, C_TXT);
    scopy(buf, "CAPTURAS ");
    num_to_str(num, captures); scat(buf, num);
    scat(buf, " X ");
    num_to_str(num, cpu_captures); scat(buf, num);
    draw_line(6, buf, C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

/* ---------------- fluxo da partida ------------------------------ */

static void end_game(void)
{
    games++;
    if (player_home >= 4)
        wins++;
    else if (cpu_home >= 4)
        losses++;
    game_state = 4;
    recount_home();
    draw_end();
    if (player_home >= 4)
        sfx_fanfare();
    else if (cpu_home >= 4)
        sfx_doom();
    else
        sfx_ok();
}

static void cpu_turn(void)
{
    int idx, cap;
    for (;;) {
        dice = roll_dice();
        cpu_rolls++;
        idx = choose_cpu(dice);
        if (idx < 0) {
            cpu_passes++;
            scopy(msg, "CPU SEM JOGADA");
            draw_scene();
            sfx_ok();
            return;
        }
        cap = apply_move(1, idx, dice);
        set_msg_move("CPU", idx, dice, cap);
        draw_scene();
        if (cap > 0)
            sfx_enc();
        else
            sfx_ok();
        if (cpu_home >= 4) {
            end_game();
            return;
        }
        if (dice != 6)
            return;
    }
}

static void after_player(void)
{
    if (player_home >= 4) {
        end_game();
        return;
    }
    if (dice == 6) {
        game_state = 2;
        scat(msg, " DE NOVO");
        draw_scene();
        return;
    }
    cpu_turn();
    if (game_state != 4) {
        game_state = 2;
        draw_scene();
    }
}

static void player_roll(void)
{
    int i;
    dice = roll_dice();
    rolls++;
    turn_no++;
    game_state = 3;
    cursor = 0;
    for (i = 0; i < 4; i++)
        if (legal_dest(player_pos[i], dice) != -2) {
            cursor = i;
            break;
        }
    if (any_legal(0, dice)) {
        char num[6];
        scopy(msg, "DADO ");
        num_to_str(num, dice); scat(msg, num);
        scat(msg, " ESCOLHA O PEAO");
    } else
        scopy(msg, "SEM JOGADA");
    draw_scene();
    sfx_ok();
}

static void player_pass(void)
{
    passes++;
    scopy(msg, "VOCE PASSOU");
    draw_scene();
    sfx_ok();
    cpu_turn();
    if (game_state != 4) {
        game_state = 2;
        draw_scene();
    }
}

static void player_attempt(int idx)
{
    int cap;
    if (!any_legal(0, dice)) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    }
    if (legal_dest(player_pos[idx], dice) == -2) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    }
    cursor = idx;
    cap = apply_move(0, idx, dice);
    set_msg_move("VOCE", idx, dice, cap);
    draw_scene();
    if (cap > 0)
        sfx_enc();
    else
        sfx_ok();
    after_player();
}

static void start_game(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        player_pos[i] = -1;
        cpu_pos[i] = -1;
    }
    dice = 0;
    cursor = 0;
    turn_no = 0;
    rolls = 0;
    cpu_rolls = 0;
    captures = 0;
    cpu_captures = 0;
    illegal = 0;
    passes = 0;
    cpu_passes = 0;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    recount_home();
    scopy(msg, "SUA VEZ ROLE O DADO");
    game_state = 2;
    draw_scene();
    sfx_enc();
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
    dice = 0;
    cursor = 0;
    turn_no = 0;
    rolls = 0;
    cpu_rolls = 0;
    captures = 0;
    cpu_captures = 0;
    illegal = 0;
    passes = 0;
    cpu_passes = 0;
    player_home = 0;
    cpu_home = 0;
    wins = 0;
    losses = 0;
    games = 0;
    score = 0;
    hi_score = 0;
    dice_spos = 0;
    dice_slen = 0;
    rng_state = 0xACE1U;
    scopy(msg, "LUDO");
    for (i = 0; i < 4; i++) {
        player_pos[i] = -1;
        cpu_pos[i] = -1;
    }
    for (i = 0; i < 128; i++)
        dice_script[i] = 0;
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
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    player_roll();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                player_roll();
            else if (ev_char == 'Q')
                end_game();
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    cursor = cursor > 0 ? cursor - 1 : 3;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    cursor = cursor < 3 ? cursor + 1 : 0;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE))
                    {
                        if (any_legal(0, dice))
                            player_attempt(cursor);
                        else
                            player_pass();
                    }
            } else if (ev_char >= '1' && ev_char <= '4')
                player_attempt(ev_char - '1');
            else if (ev_char == 'Z') {
                cursor = cursor > 0 ? cursor - 1 : 3;
                draw_scene();
            } else if (ev_char == 'X') {
                cursor = cursor < 3 ? cursor + 1 : 0;
                draw_scene();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\') {
                if (any_legal(0, dice))
                    player_attempt(cursor);
                else
                    player_pass();
            }
            else if (ev_char == 'Q')
                end_game();
        }
        frame_wait();
    }
    return 0;
}
