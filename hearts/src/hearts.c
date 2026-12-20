/*
 * HEARTS MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do Hearts (copas) de
 * quatro jogadores (voce contra tres CPUs): 13 cartas
 * para cada um, passagem de 3 cartas girando esquerda/
 * direita/frente/sem passagem, 2 de paus sai na primeira
 * vaza, seguir o naipe, copas so sai depois de quebrado
 * (ou so tendo copas), sem pontos na primeira vaza,
 * cada copa vale 1 e a dama de espadas vale 13, lua
 * (todas as copas + dama) vale -26 para quem a fizer,
 * partida ate alguem bater 100, menor placar vence
 * (empate no menor: outra mao).
 * RESSALVA: a busca em descricoes publicas nao confirmou
 * edicao ZX81 do Hearts (so apareceram edicoes ZX
 * Spectrum); nada foi presumido alem das regras
 * classicas do jogo de cartas, e as adaptacoes estao
 * declaradas no README. Confirmar a edicao ZX81 antes
 * de publicar. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som de qualquer original foi copiado.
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
 * Hearts classico, voce (0, sul) contra tres CPUs (1 oeste,
 * 2 norte, 3 leste): 13 cartas cada, passagem de 3 girando
 * esquerda/direita/frente/sem passagem por mao, 2 de paus
 * abre a primeira vaza, seguir o naipe, copas nao sai antes
 * de quebrado (salvo so ter copas), primeira vaza sem pontos
 * (quem esta sem o naipe nao descarta copa nem dama de
 * espadas, salvo so ter pontos), copa = 1, dama de espadas
 * = 13, lua = -26 para quem pegar os 26, partida ate alguem
 * bater 100 e o menor placar vence (empate no menor joga
 * outra mao). Carta 0-51: naipe c/13 (0 espadas, 1 copas,
 * 2 ouros, 3 paus), valor c%13+1 (1 as ... 12 dama, 13 rei;
 * as e a maior na vaza). */

/* estados: 0 titulo 1 ajuda 2 distribuir 3 passagem
 * 4 vaza 5 fim da mao 6 fim da partida */
int game_state;
int scores[4], hand_no, pass_dir;
unsigned char hand_pts[4];
int turn, leader, trick_no, trick_count, hearts_broken;
signed char trick_cards[4];
int last_winner, last_trick_pts;
unsigned char hands[4][13], hand_count[4], marked[13];
int wins, losses, games, illegal, cursor;
int winner, moon, game_over, trick_done;
int score;
unsigned char deck[52];
static int cpu_timer, done_timer;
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
}

static int card_rank(int c) { return c % 13 + 1; }
static int card_suit(int c) { return c / 13; }
static int rank_hi(int c)               /* as vale 14 */
{
    int r = card_rank(c);
    return r == 1 ? 14 : r;
}
static int card_points(int c)
{
    if (card_suit(c) == 1)
        return 1;
    if (c == 11)                        /* dama de espadas */
        return 13;
    return 0;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)scores[0];
    *(volatile unsigned char *)0x0124 =
        (unsigned char)scores[2];
    score = scores[0];
}

static int has_suit(int who, int suit)
{
    int i;
    for (i = 0; i < hand_count[who]; i++)
        if (card_suit(hands[who][i]) == suit)
            return 1;
    return 0;
}

static int legal_card(int who, int idx)
{
    int c, i, led;
    if (idx < 0 || idx >= hand_count[who])
        return 0;
    c = hands[who][idx];
    if (trick_count == 0) {
        if (trick_no == 0)
            return c == 40;             /* 2 de paus */
        if (card_suit(c) == 1 && !hearts_broken
            && (has_suit(who, 0) || has_suit(who, 2)
                || has_suit(who, 3)))
            return 0;
        return 1;
    }
    led = card_suit(trick_cards[leader]);
    if (has_suit(who, led))
        return card_suit(c) == led;
    if (trick_no == 0 && card_points(c) > 0) {
        for (i = 0; i < hand_count[who]; i++)
            if (card_points(hands[who][i]) == 0)
                return 0;
    }
    return 1;
}

static void sort_player(void)
{
    static const unsigned char ord[4] = {2, 3, 0, 1};
    int i, j, t;
    for (i = 0; i < hand_count[0]; i++)
        for (j = i + 1; j < hand_count[0]; j++) {
            int a = hands[0][i], b = hands[0][j];
            int ka = ord[card_suit(a)] * 14 + rank_hi(a);
            int kb = ord[card_suit(b)] * 14 + rank_hi(b);
            if (kb < ka) {
                t = hands[0][i];
                hands[0][i] = hands[0][j];
                hands[0][j] = t;
            }
        }
}

static void draw_scene(void);
static void end_game(void);
static void new_hand(void);

static void remove_card(int who, int idx)
{
    int i;
    for (i = idx; i + 1 < hand_count[who]; i++)
        hands[who][i] = hands[who][i + 1];
    hand_count[who]--;
}

static void play_card(int who, int idx)
{
    int c, i, pts, best;
    c = hands[who][idx];
    remove_card(who, idx);
    if (who == 0)
        sort_player();
    trick_cards[who] = c;
    trick_count++;
    if (card_suit(c) == 1)
        hearts_broken = 1;
    cpu_timer = 0;
    if (cursor >= hand_count[0] && hand_count[0] > 0)
        cursor = hand_count[0] - 1;
    if (trick_count < 4) {
        turn = (who + 1) & 3;
        draw_scene();
        beep(256, 6, 1);
        return;
    }
    /* fecha a vaza */
    best = -1;
    last_winner = leader;
    pts = 0;
    for (i = 0; i < 4; i++) {
        pts += card_points(trick_cards[i]);
        if (card_suit(trick_cards[i])
                == card_suit(trick_cards[leader])
            && rank_hi(trick_cards[i]) > best) {
            best = rank_hi(trick_cards[i]);
            last_winner = i;
        }
    }
    last_trick_pts = pts;
    hand_pts[last_winner] += pts;
    trick_done = 1;
    done_timer = 0;
    turn = last_winner;
    draw_scene();
    if (pts >= 13)
        sfx_doom();
    else if (pts > 0)
        sfx_bad();
    else
        sfx_ok();
}

static void player_play(int idx)
{
    if (turn != 0 || trick_done)
        return;
    if (!legal_card(0, idx)) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    }
    cursor = idx;
    play_card(0, idx);
}

/* CPU: descarta dama/as/rei de espadas e copas altas sem o
 * naipe; seguindo o naipe, foge por baixo da carta que esta
 * ganhando; saindo, carta baixa fora de copas. */
static int cpu_choose(int who)
{
    int i, c, led, win_hi, bi, bv, v;
    bi = -1;
    if (trick_count == 0) {
        bv = 1000;
        for (i = 0; i < hand_count[who]; i++) {
            if (!legal_card(who, i))
                continue;
            c = hands[who][i];
            v = rank_hi(c);
            if (card_suit(c) == 1)
                v += 40;
            if (card_suit(c) == 0 && rank_hi(c) >= 12)
                v += 30;
            if (v < bv) { bv = v; bi = i; }
        }
        return bi;
    }
    led = card_suit(trick_cards[leader]);
    if (!has_suit(who, led)) {
        bv = -1000;
        for (i = 0; i < hand_count[who]; i++) {
            if (!legal_card(who, i))
                continue;
            c = hands[who][i];
            v = rank_hi(c);
            if (c == 11)
                v = 200;
            else if (card_suit(c) == 0 && rank_hi(c) > 12)
                v = 150;
            else if (card_suit(c) == 1)
                v = 100 + rank_hi(c);
            if (v > bv) { bv = v; bi = i; }
        }
        return bi;
    }
    win_hi = 0;
    for (i = 0; i < 4; i++)
        if (trick_cards[i] >= 0
            && card_suit(trick_cards[i]) == led
            && rank_hi(trick_cards[i]) > win_hi)
            win_hi = rank_hi(trick_cards[i]);
    bv = -1;
    for (i = 0; i < hand_count[who]; i++) {
        if (!legal_card(who, i))
            continue;
        v = rank_hi(hands[who][i]);
        if (v < win_hi && v > bv) { bv = v; bi = i; }
    }
    if (bi >= 0)
        return bi;
    bv = 1000;
    for (i = 0; i < hand_count[who]; i++) {
        if (!legal_card(who, i))
            continue;
        v = rank_hi(hands[who][i]);
        if (v < bv) { bv = v; bi = i; }
    }
    return bi;
}

static void cpu_move(void)
{
    int idx = cpu_choose(turn);
    if (idx >= 0)
        play_card(turn, idx);
}

/* passagem da CPU: manda as/rei de espadas, copas altas e
 * cartas altas; guarda a dama se tiver espadas de protecao */
static void cpu_pass_pick(int who, int *out)
{
    int i, k, c, spades, bi, bv, v;
    unsigned char used[13];
    spades = 0;
    for (i = 0; i < 13; i++) {
        used[i] = 0;
        if (card_suit(hands[who][i]) == 0)
            spades++;
    }
    for (k = 0; k < 3; k++) {
        bi = -1; bv = -1000;
        for (i = 0; i < 13; i++) {
            if (used[i])
                continue;
            c = hands[who][i];
            v = rank_hi(c);
            if (card_suit(c) == 0 && rank_hi(c) > 12)
                v = 150;
            else if (c == 11)
                v = spades <= 2 ? 140 : -50;
            else if (card_suit(c) == 1)
                v = 60 + rank_hi(c);
            if (v > bv) { bv = v; bi = i; }
        }
        used[bi] = 1;
        out[k] = hands[who][bi];
    }
}

static int count_marks(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < 13; i++)
        if (marked[i])
            n++;
    return n;
}

static void toggle_mark(int i)
{
    if (i < 0 || i >= hand_count[0])
        return;
    cursor = i;
    if (marked[i])
        marked[i] = 0;
    else if (count_marks() >= 3) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    } else
        marked[i] = 1;
    draw_scene();
    sfx_ok();
}

static void begin_tricks(void)
{
    int p, i;
    leader = 0;
    for (p = 0; p < 4; p++)
        for (i = 0; i < hand_count[p]; i++)
            if (hands[p][i] == 40)
                leader = p;
    turn = leader;
    trick_no = 0;
    trick_count = 0;
    trick_done = 0;
    hearts_broken = 0;
    last_trick_pts = 0;
    for (p = 0; p < 4; p++)
        trick_cards[p] = -1;
    cursor = 0;
    cpu_timer = 0;
    game_state = 4;
    draw_scene();
}

static void confirm_pass(void)
{
    int p, i, k, n, delta, passed[4][3];
    if (pass_dir != 3 && count_marks() != 3) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    }
    delta = pass_dir == 0 ? 1 : pass_dir == 1 ? 3 : 2;
    n = 0;
    for (i = 0; i < 13; i++)
        if (marked[i])
            passed[0][n++] = hands[0][i];
    for (p = 1; p < 4; p++)
        cpu_pass_pick(p, passed[p]);
    for (p = 0; p < 4; p++) {
        n = 0;
        for (i = 0; i < 13; i++) {
            int c = hands[p][i], is_pass = 0;
            for (k = 0; k < 3; k++)
                if (passed[p][k] == c)
                    is_pass = 1;
            if (!is_pass)
                hands[p][n++] = (unsigned char)c;
        }
        for (k = 0; k < 3; k++)
            hands[p][10 + k] =
                (unsigned char)passed[(p + 4 - delta) & 3][k];
        hand_count[p] = 13;
    }
    for (i = 0; i < 13; i++)
        marked[i] = 0;
    sort_player();
    begin_tricks();
    sfx_enc();
}

static void finish_hand(void)
{
    int p, low, nlow, any100;
    moon = -1;
    for (p = 0; p < 4; p++)
        if (hand_pts[p] == 26)
            moon = p;
    for (p = 0; p < 4; p++) {
        if (moon >= 0)
            scores[p] += p == moon ? -26 : 0;
        else
            scores[p] += hand_pts[p];
    }
    any100 = 0;
    low = 10000;
    for (p = 0; p < 4; p++) {
        if (scores[p] >= 100)
            any100 = 1;
        if (scores[p] < low)
            low = scores[p];
    }
    nlow = 0;
    winner = -1;
    for (p = 0; p < 4; p++)
        if (scores[p] == low) {
            nlow++;
            winner = p;
        }
    game_over = any100 && nlow == 1;
    if (!game_over)
        winner = -1;
    game_state = 5;
    mirror_score();
    draw_scene();
    if (moon == 0)
        sfx_fanfare();
    else if (moon > 0)
        sfx_doom();
    else
        sfx_enc();
}

static void next_trick(void)
{
    int p;
    trick_done = 0;
    trick_no++;
    trick_count = 0;
    for (p = 0; p < 4; p++)
        trick_cards[p] = -1;
    if (hand_count[0] == 0) {
        finish_hand();
        return;
    }
    leader = last_winner;
    turn = leader;
    cpu_timer = 0;
    draw_scene();
}

static void new_hand(void)
{
    int p, i;
    hand_no++;
    pass_dir = (hand_no - 1) & 3;       /* 0 esq 1 dir 2 frente 3 nao */
    cursor = 0;
    cpu_timer = 0;
    trick_done = 0;
    hearts_broken = 0;
    moon = -1;
    game_over = 0;
    for (p = 0; p < 4; p++) {
        hand_pts[p] = 0;
        hand_count[p] = 13;
        trick_cards[p] = -1;
    }
    for (i = 0; i < 13; i++)
        marked[i] = 0;
    shuffle_deck();
    game_state = 2;
    mirror_score();
    draw_scene();
}

static void start_game(void)
{
    int p;
    for (p = 0; p < 4; p++)
        scores[p] = 0;
    hand_no = 0;
    wins = 0;
    losses = 0;
    illegal = 0;
    winner = -1;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    new_hand();
}

static void deal(void)
{
    int p, i;
    for (p = 0; p < 4; p++) {
        for (i = 0; i < 13; i++)
            hands[p][i] = deck[p * 13 + i];
        hand_count[p] = 13;
        hand_pts[p] = 0;
    }
    sort_player();
    cursor = 0;
    if (pass_dir == 3) {
        begin_tricks();
        sfx_enc();
    } else {
        game_state = 3;
        draw_scene();
        sfx_enc();
    }
}

static void end_game(void)
{
    games++;
    if (winner == 0)
        wins++;
    else if (winner > 0)
        losses++;
    game_state = 6;
    mirror_score();
    draw_scene();
    if (winner == 0)
        sfx_fanfare();
    else if (winner > 0)
        sfx_doom();
    else
        sfx_ok();
}

static void hand_advance(void)
{
    if (game_over)
        end_game();
    else
        new_hand();
}

/* ---------------- desenho -------------------------------------- */

static const char *pname[4] = {"VOCE", "ESQ", "NORTE", "DIR"};
static const char *pass_name[4] = {
    "PASSE 3 ESQ", "PASSE 3 DIR", "PASSE 3 FRENTE",
    "SEM PASSAGEM"
};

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

static void buf_num(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

#ifndef SG6
static void txt_at(int x, int y, const char *s, unsigned char c)
{
    draw_text_xy(x, y, s, c, 1);
}

static void draw_card_xy(int c, int x, int y, int hidden)
{
    char buf[4];
    int suit;
    unsigned char ink;
    suit = card_suit(c);
#ifdef MONO
    ink = C_PIP;
#else
    ink = (suit == 1 || suit == 2) ? C_PIP : C_DIM;
#endif
    rect(x, y, 18, 26, ink);
    rect(x + 1, y + 1, 16, 24, C_FACE);
    if (hidden) {
        rect(x + 3, y + 3, 12, 20, C_DIM);
        rect(x + 6, y + 8, 6, 10, C_FACE);
        return;
    }
    rank_str(buf, c);
    txt_at(x + 2, y + 2, buf, ink);
    rect(x + 6, y + 10, 6, 5, ink);
    if (suit == 1)
        rect(x + 8, y + 15, 2, 3, ink);
    else if (suit == 2)
        rect(x + 8, y + 8, 2, 2, ink);
}

/* carta estreita da mao do jogador: 9x20, valor + naipe */
static void draw_mini_card(int c, int x, int y)
{
    char buf[4];
    int suit;
    unsigned char ink;
    suit = card_suit(c);
#ifdef MONO
    ink = C_PIP;
#else
    ink = (suit == 1 || suit == 2) ? C_PIP : C_DIM;
#endif
    rect(x, y, 9, 20, ink);
    rect(x + 1, y + 1, 7, 18, C_FACE);
    rank_str(buf, c);
    if (slen(buf) > 1)
        buf[0] = 'T', buf[1] = 0;       /* 10 vira T na mini */
    txt_at(x + 2, y + 2, buf, ink);
    rect(x + 3, y + 10, 3, 3, ink);
    if (suit == 1)
        rect(x + 4, y + 13, 1, 2, ink);
}

static void hud(void)
{
    char buf[44];
    buf[0] = 0;
    buf_num(buf, "V ", scores[0]);
    buf_num(buf, " E ", scores[1]);
    buf_num(buf, " N ", scores[2]);
    buf_num(buf, " D ", scores[3]);
    buf_num(buf, "  MAO ", hand_no);
    txt_at(2, 2, buf, C_TXT);
}

static void draw_player_hand(int y)
{
    int i, x;
    static const char keys[] = "1234567890ABC";
    for (i = 0; i < hand_count[0]; i++) {
        x = 4 + i * 9;
        if (game_state == 3 && marked[i])
            rect(x, y - 4, 9, 3, C_MARK);
        draw_mini_card(hands[0][i], x, y);
        {
            char kb[2];
            kb[0] = keys[i];
            kb[1] = 0;
            txt_at(x + 2, y + 22, kb, C_TXT);
        }
    }
    if (hand_count[0] > 0)
        rect(cursor >= 13 ? 44 : 4 + cursor * 9, y + 29,
             cursor >= 13 ? 40 : 9, 2, C_TXT);
}

static void draw_scene(void)
{
    char buf[48];
    int i, p;
    clear_screen();
    if (game_state == 6) {
        draw_line(0, "FIM DE JOGO", C_TXT);
        if (winner == 0)
            draw_line(2, "VOCE VENCEU!", C_TXT);
        else if (winner > 0) {
            buf[0] = 0;
            scat(buf, pname[winner]);
            scat(buf, " VENCEU");
            draw_line(2, buf, C_TXT);
        } else
            draw_line(2, "SESSAO ENCERRADA", C_TXT);
        for (p = 0; p < 4; p++) {
            buf[0] = 0;
            scat(buf, pname[p]);
            buf_num(buf, " ", scores[p]);
            draw_line(4 + p, buf, C_TXT);
        }
        draw_line(10, "MENOR VENCE", C_TXT);
        draw_line(11, "M OU FOGO VOLTA", C_TXT);
        return;
    }
    hud();
    if (game_state == 2) {
        draw_line(2, "HEARTS", C_TXT);
        buf[0] = 0; buf_num(buf, "MAO ", hand_no);
        draw_line(4, buf, C_TXT);
        draw_small_centered(96, pass_name[pass_dir]);
        draw_small_centered(112, "COPA 1 DAMA ESP 13");
        draw_small_centered(128, "META 100 MENOR VENCE");
        draw_small_centered(152, "ENTER DISTRIBUI");
        return;
    }
    if (game_state == 5) {
        draw_line(1, "FIM DA MAO", C_TXT);
        if (moon >= 0) {
            buf[0] = 0;
            scat(buf, pname[moon]);
            scat(buf, " FEZ A LUA -26");
            draw_small_centered(38, buf);
        }
        for (p = 0; p < 4; p++) {
            buf[0] = 0;
            scat(buf, pname[p]);
            buf_num(buf, " MAO ", hand_pts[p]);
            buf_num(buf, " TOTAL ", scores[p]);
            draw_small_centered(54 + p * 12, buf);
        }
        draw_small_centered(116, game_over
                            ? "ALGUEM BATEU 100"
                            : "ENTER PROXIMA MAO");
        if (game_over)
            draw_small_centered(130, "ENTER FECHA");
        return;
    }
    /* mesa: norte de costas, contagens dos lados */
    for (i = 0; i < hand_count[2]; i++)
        rect(28 + i * 6, 12, 5, 8, C_DIM);
    buf[0] = 0; buf_num(buf, "E ", hand_count[1]);
    txt_at(2, 60, buf, C_TXT);
    buf[0] = 0; buf_num(buf, "D ", hand_count[3]);
    txt_at(112, 60, buf, C_TXT);
    buf[0] = 0;
    buf_num(buf, "PTS MAO V", hand_pts[0]);
    buf_num(buf, " E", hand_pts[1]);
    buf_num(buf, " N", hand_pts[2]);
    buf_num(buf, " D", hand_pts[3]);
    draw_small_centered(24, buf);
    if (game_state == 3) {
        draw_small_centered(48, pass_name[pass_dir]);
        buf[0] = 0;
        buf_num(buf, "MARCADAS ", count_marks());
        scat(buf, "/3");
        draw_small_centered(64, buf);
        draw_small_centered(84, "TECLA MARCA");
        draw_small_centered(98, "ENTER CONFIRMA");
        draw_player_hand(140);
        return;
    }
    /* vaza no centro */
    if (trick_cards[2] >= 0)
        draw_card_xy(trick_cards[2], 55, 34, 0);
    if (trick_cards[1] >= 0)
        draw_card_xy(trick_cards[1], 30, 56, 0);
    if (trick_cards[3] >= 0)
        draw_card_xy(trick_cards[3], 80, 56, 0);
    if (trick_cards[0] >= 0)
        draw_card_xy(trick_cards[0], 55, 80, 0);
    if (trick_done) {
        buf[0] = 0;
        scat(buf, pname[last_winner]);
        buf_num(buf, " LEVA ", last_trick_pts);
        draw_small_centered(112, buf);
    } else if (turn == 0)
        draw_small_centered(112, hearts_broken
                            ? "SUA VEZ" : "SUA VEZ (COPAS FECHADO)");
    else {
        buf[0] = 0;
        scat(buf, pname[turn]);
        scat(buf, " JOGANDO");
        draw_small_centered(112, buf);
    }
    draw_player_hand(140);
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

static void hud_sg(void)
{
    char buf[28];
    buf[0] = 0;
    buf_num(buf, "V", scores[0]);
    buf_num(buf, " E", scores[1]);
    buf_num(buf, " N", scores[2]);
    buf_num(buf, " D", scores[3]);
    mini_text(1, 0, buf, C_TXT);
}

static void draw_player_hand_sg(void)
{
    int i, x;
    char buf[4];
    for (i = 0; i < hand_count[0]; i++) {
        x = 6 + i * 4;
        if (game_state == 3 && marked[i])
            rect_el(x, 33, 4, 2, C_MARK);
        rect_el(x, 36, 4, 9, C_FACE);
        rank_str(buf, hands[0][i]);
        if (slen(buf) > 1)
            buf[0] = 'T', buf[1] = 0;
        draw_text_xy(x, 37, buf,
                     card_suit(hands[0][i]) == 1
                     || card_suit(hands[0][i]) == 2
                     ? C_PIP : 4, 1);
    }
    if (hand_count[0] > 0)
        rect_el(cursor >= 13 ? 24 : 6 + cursor * 4, 46,
                cursor >= 13 ? 16 : 4, 1, C_TXT);
}

static void draw_scene(void)
{
    char buf[32];
    int i, p;
    clear_screen();
    if (game_state == 6) {
        draw_line(0, "FIM", C_TXT);
        draw_line(2, winner == 0 ? "VOCE VENCEU"
                     : winner > 0 ? "CPU VENCEU" : "ENCERRADO",
                  C_TXT);
        for (p = 0; p < 4; p++) {
            buf[0] = 0;
            scat(buf, pname[p]);
            buf_num(buf, " ", scores[p]);
            mini_text(14, 20 + p * 5, buf, C_TXT);
        }
        draw_small_centered(42, "M OU FOGO");
        return;
    }
    hud_sg();
    if (game_state == 2) {
        draw_line(1, "HEARTS", C_TXT);
        buf[0] = 0; buf_num(buf, "MAO ", hand_no);
        draw_line(3, buf, C_TXT);
        draw_small_centered(28, pass_dir == 3 ? "SEM PASSAGEM"
                                : "PASSE 3");
        draw_small_centered(43, "ENTER DA");
        return;
    }
    if (game_state == 5) {
        draw_line(0, "FIM MAO", C_TXT);
        if (moon >= 0) {
            buf[0] = 0;
            scat(buf, pname[moon]);
            scat(buf, " LUA");
            mini_text(16, 8, buf, C_TXT);
        }
        for (p = 0; p < 4; p++) {
            buf[0] = 0;
            scat(buf, pname[p]);
            buf_num(buf, " ", hand_pts[p]);
            buf_num(buf, " T", scores[p]);
            mini_text(10, 14 + p * 5, buf, C_TXT);
        }
        draw_small_centered(43, "ENTER");
        return;
    }
    for (i = 0; i < hand_count[2]; i++)
        rect_el(14 + i * 3, 4, 2, 3, C_DIM);
    buf[0] = 0;
    buf_num(buf, "E", hand_count[1]);
    mini_text(0, 16, buf, C_TXT);
    buf[0] = 0;
    buf_num(buf, "D", hand_count[3]);
    mini_text(56, 16, buf, C_TXT);
    if (game_state == 3) {
        draw_small_centered(12, pass_dir == 0 ? "PASSE ESQ"
                                : pass_dir == 1 ? "PASSE DIR"
                                                : "PASSE FRENTE");
        buf[0] = 0;
        buf_num(buf, "MARC ", count_marks());
        mini_text(22, 20, buf, C_TXT);
        mini_text(14, 26, "ENTER CONFIRMA", C_TXT);
        draw_player_hand_sg();
        return;
    }
    if (trick_cards[2] >= 0)
        draw_card_sg(trick_cards[2], 28, 8, 0, 9);
    if (trick_cards[1] >= 0)
        draw_card_sg(trick_cards[1], 14, 16, 0, 9);
    if (trick_cards[3] >= 0)
        draw_card_sg(trick_cards[3], 42, 16, 0, 9);
    if (trick_cards[0] >= 0)
        draw_card_sg(trick_cards[0], 28, 24, 0, 9);
    if (trick_done) {
        buf[0] = 0;
        scat(buf, pname[last_winner]);
        buf_num(buf, " ", last_trick_pts);
        mini_text(20, 30, buf, C_TXT);
    } else
        mini_text(20, 30, turn == 0 ? "SUA VEZ" : "CPU JOGA",
                  C_TXT);
    draw_player_hand_sg();
}
#endif

static void draw_title(void)
{
    /* dama de espadas e tres copas */
    static const unsigned char demo[4] = {11, 25, 23, 12};
    int i;
    clear_screen();
    draw_line(0, "HEARTS", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
#ifdef SG6
    for (i = 0; i < 4; i++)
        draw_card_sg(demo[i], 8 + i * 12, 14, 0, 13);
    draw_small_centered(30, "COPA 1 DAMA 13");
    draw_small_centered(36, "H AJUDA");
    draw_small_centered(42, "M OU FOGO");
#else
    for (i = 0; i < 4; i++)
        draw_card_xy(demo[i], 16 + i * 24, 52, 0);
    draw_small_centered(92, "EVITE COPAS E A DAMA");
    draw_small_centered(106, "LUA VALE -26");
    draw_small_centered(132, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static const char *help_lines[7] = {
    "PASSE 3 CARTAS", "2 DE PAUS SAI", "SIGA O NAIPE",
    "COPA 1 DAMA 13", "COPAS SO QUEBRADO",
    "LUA -26 META 100", "M OU FOGO VOLTA"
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
    for (i = 0; i < 7; i++)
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

/* tecla direta da carta: 1-9,0,A,B,C = posicoes 0-12 */
static int key_card_index(int ch)
{
    if (ch >= '1' && ch <= '9')
        return ch - '1';
    if (ch == '0')
        return 9;
    if (ch >= 'A' && ch <= 'C')
        return 10 + ch - 'A';
    return -1;
}

int main(void)
{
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
        int input, prev_joy, idx;
        static int prev_input;
        poll_input();
        input = read_input();
        prev_joy = prev_input;
        prev_input = input;
        idx = key_card_index(ev_char);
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
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    deal();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                deal();
            else if (ev_char == 'Q')
                end_game();
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    cursor = (cursor + 13) % 14;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    cursor = (cursor + 1) % 14;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE)) {
                    if (cursor >= 13)
                        confirm_pass();
                    else
                        toggle_mark(cursor);
                }
            } else if (idx >= 0)
                toggle_mark(idx);
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                confirm_pass();
            else if (ev_char == 'Q')
                end_game();
        } else if (game_state == 4) {
            if (trick_done) {
                if (++done_timer >= 28)
                    next_trick();
            } else if (turn != 0) {
                if (++cpu_timer >= 12)
                    cpu_move();
            } else if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)
                    && hand_count[0] > 0) {
                    cursor--;
                    if (cursor < 0)
                        cursor = hand_count[0] - 1;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)
                           && hand_count[0] > 0) {
                    cursor++;
                    if (cursor >= hand_count[0])
                        cursor = 0;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE))
                    player_play(cursor);
            } else if (idx >= 0)
                player_play(idx);
            else if (ev_char == 'Q')
                end_game();
        } else if (game_state == 5) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    hand_advance();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                hand_advance();
            else if (ev_char == 'Q')
                end_game();
        }
        frame_wait();
    }
    return 0;
}
