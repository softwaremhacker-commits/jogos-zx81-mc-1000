/*
 * YAHTZEE ZX81 MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Yahtzee
 * para Sinclair ZX81 16K (listagem na Sinclair Programs
 * de junho de 1983; edicao de Carlo Delhez, 1983; a
 * descricao da Sync de 1983 fala em 1 a 4 jogadores, 5
 * dados, melhorar a rolada rerolando dados e marcar numa
 * folha de 13 linhas). Regras classicas publicas do jogo
 * de dados: 3 roladas por turno segurando dados entre
 * elas, 13 categorias (uns a seis, trinca, quadra, full
 * house 25, sequencia menor 30, sequencia maior 40,
 * yahtzee 50, chance), bonus superior de 35 com 63+ na
 * parte de cima e +100 por yahtzee extra com a casa ja
 * em 50. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado; desenhos e
 * sons sao originais, feitos para o hardware do MC-1000.
 * Adaptacoes declaradas no README (sem regra joker).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 14 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-13: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco e folha em fonte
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
#define C_BG      2
#define C_TXT     1
#define C_FACE    1
#define C_PIP     3
#define C_MARK    0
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
 * Yahtzee classico: 1 a 4 jogadores no mesmo aparelho, 13
 * rodadas, 5 dados e ate 3 roladas por turno segurando
 * dados entre elas; ao fim do turno marca-se uma das 13
 * categorias ainda livres da folha. Bonus superior de 35
 * com 63+ em uns..seis; +100 por yahtzee extra quando a
 * casa YAHTZEE ja esta em 50. Sem regra joker (declarado):
 * full house e sequencias valem so na forma natural. */
#define NCAT 13

/* estados: 0 titulo 1 ajuda 2 jogo 3 fim */
int game_state;
int players, cur_player, round_no, rolls_used, cursor;
int dice[5], held[5];
int scores[52];                 /* [jogador*13 + categoria], -1 livre */
int ybonus[4];                  /* bonus de yahtzee extra */
int totals[4];
int last_score, last_cat, last_player, illegal, games, winner;
int score, hi_score;
static unsigned int rng_state;

static const char *cat_name[NCAT] = {
    "UNS", "DOIS", "TRES", "QUATRO", "CINCO", "SEIS",
    "TRINCA", "QUADRA", "FULL", "SEQ-", "SEQ+", "YAHTZEE",
    "CHANCE"
};

static int rng_die(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 9) % 6U) + 1;
}

static void roll_dice(int all)
{
    int i;
    for (i = 0; i < 5; i++)
        if (all || !held[i])
            dice[i] = rng_die();
}

static int dice_counts(int counts[7])
{
    int i, sum = 0;
    for (i = 0; i < 7; i++)
        counts[i] = 0;
    for (i = 0; i < 5; i++) {
        counts[dice[i]]++;
        sum += dice[i];
    }
    return sum;
}

static int is_yahtzee(void)
{
    int counts[7], i;
    dice_counts(counts);
    for (i = 1; i <= 6; i++)
        if (counts[i] == 5)
            return 1;
    return 0;
}

/* pontos dos dados atuais na categoria c (0..12) */
static int cat_points(int c)
{
    int counts[7], sum, i, has2 = 0, has3 = 0;
    sum = dice_counts(counts);
    if (c < 6)
        return counts[c + 1] * (c + 1);
    if (c == 12)
        return sum;
    if (c == 11) {
        for (i = 1; i <= 6; i++)
            if (counts[i] == 5)
                return 50;
        return 0;
    }
    if (c == 6 || c == 7) {
        int need = (c == 6) ? 3 : 4;
        for (i = 1; i <= 6; i++)
            if (counts[i] >= need)
                return sum;
        return 0;
    }
    if (c == 8) {
        for (i = 1; i <= 6; i++) {
            if (counts[i] == 3) has3 = 1;
            if (counts[i] == 2) has2 = 1;
        }
        if (has3 && has2)
            return 25;
        return 0;
    }
    if (c == 9) {
        if (counts[1] && counts[2] && counts[3] && counts[4])
            return 30;
        if (counts[2] && counts[3] && counts[4] && counts[5])
            return 30;
        if (counts[3] && counts[4] && counts[5] && counts[6])
            return 30;
        return 0;
    }
    /* c == 10: sequencia maior */
    if (counts[1] && counts[2] && counts[3] && counts[4]
        && counts[5])
        return 40;
    if (counts[2] && counts[3] && counts[4] && counts[5]
        && counts[6])
        return 40;
    return 0;
}

static int upper_sum(int p)
{
    int c, s = 0;
    for (c = 0; c < 6; c++)
        if (scores[p * NCAT + c] > 0)
            s += scores[p * NCAT + c];
    return s;
}

static int total_for(int p)
{
    int c, s = ybonus[p];
    for (c = 0; c < NCAT; c++)
        if (scores[p * NCAT + c] > 0)
            s += scores[p * NCAT + c];
    if (upper_sum(p) >= 63)
        s += 35;
    return s;
}

static void refresh_totals(void)
{
    int p;
    for (p = 0; p < 4; p++)
        totals[p] = total_for(p);
}

static void mirror_score(void)
{
    int v;
    refresh_totals();
    v = totals[cur_player];
    if (v > 255) v = 255;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 = (unsigned char)round_no;
    score = totals[cur_player];
    hi_score = totals[0];
    for (v = 1; v < players; v++)
        if (totals[v] > hi_score)
            hi_score = totals[v];
}

/* ---------------- desenho da partida --------------------------- */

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

/* dado de 21x21 em (x,y), face clara e pontos escuros */
static void draw_die(int i, int x, int y)
{
    static const unsigned char pip_xy[7][6] = {
        {0,0,0,0,0,0},                 /* nao usado */
        {10,10,0,0,0,0},
        {5,5,15,15,0,0},
        {5,5,10,10,15,15},
        {5,5,15,5,5,15},               /* + 4o abaixo */
        {5,5,15,5,10,10},              /* + 2 abaixo */
        {5,4,15,4,5,10}                /* + 3 abaixo */
    };
    int v = dice[i], k, n;
    rect(x, y, 21, 21, C_FACE);
    rect(x, y, 21, 1, C_PIP);
    rect(x, y + 20, 21, 1, C_PIP);
    rect(x, y, 1, 21, C_PIP);
    rect(x + 20, y, 1, 21, C_PIP);
    if (held[i] || cursor == i) {
        rect(x, y, 21, 2, C_MARK);
        rect(x, y + 19, 21, 2, C_MARK);
        rect(x, y, 2, 21, C_MARK);
        rect(x + 19, y, 2, 21, C_MARK);
    }
    n = v;
    if (n > 3) n = 3;
    for (k = 0; k < n; k++)
        rect(x + pip_xy[v][k * 2] - 2, y + pip_xy[v][k * 2 + 1] - 2,
             4, 4, C_PIP);
    if (v == 4)
        rect(x + 13, y + 13, 4, 4, C_PIP);
    if (v == 5) {
        rect(x + 3, y + 13, 4, 4, C_PIP);
        rect(x + 13, y + 13, 4, 4, C_PIP);
    }
    if (v == 6) {
        rect(x + 13, y + 8, 4, 4, C_PIP);
        rect(x + 3, y + 14, 4, 4, C_PIP);
        rect(x + 13, y + 14, 4, 4, C_PIP);
    }
    {
        char buf[2];
        buf[0] = (char)('1' + i);
        buf[1] = 0;
        txt_at(x + 9, y + 23, buf, held[i] ? C_MARK : C_TXT);
    }
}

static void draw_scene(void)
{
    char buf[40], num[10];
    int i, c, x, y;
    clear_screen();
    scopy(buf, "JOG ");
    num_to_str(num, cur_player + 1); scat(buf, num);
    scat(buf, "/"); num_to_str(num, players); scat(buf, num);
    scat(buf, " ROD "); num_to_str(num, round_no); scat(buf, num);
    scat(buf, "/13 ROL "); num_to_str(num, rolls_used); scat(buf, num);
    scat(buf, "/3");
    txt_at(2, 2, buf, C_TXT);
    for (i = 0; i < 5; i++)
        draw_die(i, 3 + i * 25, 14);
    /* folha em duas colunas: A-G a esquerda, H-M a direita */
    for (c = 0; c < NCAT; c++) {
        int filled = scores[cur_player * NCAT + c] >= 0;
        int val = filled ? scores[cur_player * NCAT + c]
                         : cat_points(c);
        x = (c < 7) ? 2 : 66;
        y = 48 + (c < 7 ? c : c - 7) * 11;
        buf[0] = (char)('A' + c);
        buf[1] = ' ';
        buf[2] = 0;
        scat(buf, cat_name[c]);
        while (slen(buf) < 10)
            scat(buf, " ");
        if (filled)
            num_to_str(num, val);
        else {
            scopy(num, "(");
            {
                char n2[8];
                num_to_str(n2, val);
                scat(num, n2);
            }
            scat(num, ")");
        }
        scat(buf, num);
        if (cursor == 6 + c) {
            rect(x - 1, y - 2, 62, 9, C_MARK);
            txt_at(x, y, buf, C_BG == 2 ? C_TXT : C_FACE);
        } else
            txt_at(x, y, buf, filled ? C_TXT : C_DIM);
    }
    scopy(buf, "CIMA ");
    num_to_str(num, upper_sum(cur_player)); scat(buf, num);
    scat(buf, "/63 BONUS 35");
    txt_at(2, 130, buf, C_TXT);
    if (ybonus[cur_player] > 0) {
        scopy(buf, "BONUS YAHTZEE +");
        num_to_str(num, ybonus[cur_player]); scat(buf, num);
        txt_at(2, 140, buf, C_TXT);
    }
    /* totais de todos */
    buf[0] = 0;
    for (i = 0; i < players; i++) {
        scat(buf, "J");
        num_to_str(num, i + 1); scat(buf, num);
        scat(buf, ":");
        num_to_str(num, totals[i]); scat(buf, num);
        scat(buf, " ");
    }
    txt_at(2, 152, buf, C_TXT);
    if (last_cat >= 0) {
        scopy(buf, "J");
        num_to_str(num, last_player + 1); scat(buf, num);
        scat(buf, " MARCOU ");
        num[0] = (char)('A' + last_cat); num[1] = 0; scat(buf, num);
        scat(buf, " = ");
        num_to_str(num, last_score); scat(buf, num);
        txt_at(2, 162, buf, C_TXT);
    }
    txt_at(2, 176, "1-5 SEGURA R/ESPACO ROLA", C_TXT);
    txt_at(2, 185, "A-M MARCA O/P+ENTER CURSOR", C_TXT);
}
#else /* SG6: dados em blocos e folha em fonte mini 3x3 */
/* fonte mini 3x3 (desenho proprio), linhas de 3 bits */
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

static void draw_die_sg(int i, int x, int y)
{
    static const unsigned char pip_xy[7][6] = {
        {0,0,0,0,0,0},{4,4,0,0,0,0},{2,2,6,6,0,0},
        {2,2,4,4,6,6},{2,2,6,2,2,6},{2,2,6,2,4,4},
        {2,1,6,1,2,4}
    };
    int v = dice[i], k, n;
    rect_el(x, y, 9, 9, C_FACE);
    if (held[i] || cursor == i) {
        rect_el(x, y, 9, 1, C_MARK);
        rect_el(x, y + 8, 9, 1, C_MARK);
        rect_el(x, y, 1, 9, C_MARK);
        rect_el(x + 8, y, 1, 9, C_MARK);
    }
    n = v;
    if (n > 3) n = 3;
    for (k = 0; k < n; k++)
        sg_plot_el(x + pip_xy[v][k * 2], y + pip_xy[v][k * 2 + 1],
                   C_PIP);
    if (v == 4 || v == 5)
        sg_plot_el(x + 6, y + 6, C_PIP);
    if (v == 5)
        sg_plot_el(x + 2, y + 6, C_PIP);
    if (v == 6) {
        sg_plot_el(x + 6, y + 4, C_PIP);
        sg_plot_el(x + 2, y + 7, C_PIP);
        sg_plot_el(x + 6, y + 7, C_PIP);
    }
}

static void draw_scene(void)
{
    char buf[24], num[10];
    int i, c, x, y;
    clear_screen();
    scopy(buf, "J");
    num_to_str(num, cur_player + 1); scat(buf, num);
    scat(buf, " R"); num_to_str(num, round_no); scat(buf, num);
    scat(buf, " "); num_to_str(num, rolls_used); scat(buf, num);
    scat(buf, "3 T"); num_to_str(num, totals[cur_player]);
    scat(buf, num);
    mini_text(0, 0, buf, C_TXT);
    for (i = 0; i < 5; i++)
        draw_die_sg(i, 2 + i * 12, 5);
    for (c = 0; c < NCAT; c++) {
        int filled = scores[cur_player * NCAT + c] >= 0;
        int val = filled ? scores[cur_player * NCAT + c]
                         : cat_points(c);
        x = (c < 7) ? 0 : 33;
        y = 16 + (c < 7 ? c : c - 7) * 4;
        buf[0] = (char)('A' + c);
        buf[1] = ' ';
        buf[2] = 0;
        num_to_str(num, val);
        scat(buf, num);
        if (!filled)
            scat(buf, "P");     /* P = previa */
        if (cursor == 6 + c)
            rect_el(x, y + 3, 16, 1, C_MARK);
        mini_text(x, y, buf, filled ? C_TXT : C_DIM);
    }
    buf[0] = 0;
    for (i = 0; i < players; i++) {
        scat(buf, "J");
        num_to_str(num, i + 1); scat(buf, num);
        scat(buf, " ");
        num_to_str(num, totals[i]); scat(buf, num);
        scat(buf, " ");
    }
    mini_text(0, 45, buf, C_TXT);
}
#endif

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "YAHTZEE", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
    scopy(buf, "JOGADORES ");
    num_to_str(num, players); scat(buf, num);
    draw_line(3, buf, C_TXT);
#ifdef SG6
    draw_small_centered(30, "O/P JOG H AJUDA");
#else
    draw_small_centered(72, "O/P OU 1-4: JOGADORES");
    draw_small_centered(82, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
    /* dados de enfeite */
    for (i = 0; i < 5; i++) {
        dice[i] = i + 2;
        held[i] = 0;
    }
    cursor = -1;
#ifdef SG6
    for (i = 0; i < 5; i++)
        draw_die_sg(i, 2 + i * 12, 36);
#else
    for (i = 0; i < 5; i++)
        draw_die(i, 3 + i * 25, 100);
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "5 DADOS 3 ROLADAS", C_TXT);
    draw_line(3, "1-5 SEGURA DADO", C_TXT);
    draw_line(4, "R OU ESPACO ROLA", C_TXT);
    draw_line(5, "A-M MARCA NA FOLHA", C_TXT);
    draw_line(6, "13 RODADAS 1-4 JOG", C_TXT);
    draw_line(7, "FULL 25 SEQ 30/40", C_TXT);
    draw_line(8, "YAHTZEE 50 BONUS 35", C_TXT);
    draw_line(9, "SE CIMA SOMAR 63+", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
}

static void draw_end(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (winner >= 0) {
        scopy(buf, "VENCE JOG ");
        num_to_str(num, winner + 1); scat(buf, num);
    } else
        scopy(buf, "EMPATE!");
    draw_line(2, buf, C_TXT);
    for (i = 0; i < players; i++) {
        scopy(buf, "JOG ");
        num_to_str(num, i + 1); scat(buf, num);
        scat(buf, " ");
        num_to_str(num, totals[i]); scat(buf, num);
        draw_line(4 + i, buf, C_TXT);
    }
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
}

/* ---------------- fluxo da partida ------------------------------ */

static void start_turn(void)
{
    int i, c;
    for (i = 0; i < 5; i++)
        held[i] = 0;
    rolls_used = 1;
    roll_dice(1);
    cursor = 6;
    for (c = 0; c < NCAT; c++)
        if (scores[cur_player * NCAT + c] < 0) {
            cursor = 6 + c;
            break;
        }
    mirror_score();
    draw_scene();
    sfx_enc();
}

static void setup_game(void)
{
    int i;
    for (i = 0; i < 52; i++)
        scores[i] = -1;
    for (i = 0; i < 4; i++) {
        ybonus[i] = 0;
        totals[i] = 0;
    }
    cur_player = 0;
    round_no = 1;
    illegal = 0;
    last_cat = -1;
    last_score = 0;
    last_player = 0;
    winner = -1;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    game_state = 2;
    start_turn();
}

static void toggle_hold(int i)
{
    held[i] = held[i] ? 0 : 1;
    draw_scene();
    sfx_ok();
}

static void reroll(void)
{
    if (rolls_used >= 3) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    }
    rolls_used++;
    roll_dice(0);
    draw_scene();
    sfx_enc();
}

static void score_cat(int c)
{
    int pts;
    if (scores[cur_player * NCAT + c] >= 0) {
        illegal++;
        draw_scene();
        sfx_bad();
        return;
    }
    pts = cat_points(c);
    if (is_yahtzee() && scores[cur_player * NCAT + 11] == 50)
        ybonus[cur_player] += 100;
    scores[cur_player * NCAT + c] = pts;
    last_score = pts;
    last_cat = c;
    last_player = cur_player;
    cur_player++;
    if (cur_player >= players) {
        cur_player = 0;
        round_no++;
    }
    mirror_score();
    if (round_no > 13) {
        int i, best = -1;
        round_no = 13;
        winner = -1;
        for (i = 0; i < players; i++) {
            if (totals[i] > best) {
                best = totals[i];
                winner = i;
            } else if (totals[i] == best)
                winner = -1;
        }
        games++;
        game_state = 3;
        mirror_score();
        draw_end();
        sfx_fanfare();
        return;
    }
    if (pts >= 40)
        sfx_fanfare();
    else
        sfx_ok();
    start_turn();
}

static void activate_cursor(void)
{
    if (cursor < 5)
        toggle_hold(cursor);
    else if (cursor == 5)
        reroll();
    else
        score_cat(cursor - 6);
}

static void move_cursor(int delta)
{
    cursor += delta;
    if (cursor < 0)
        cursor += 19;
    if (cursor > 18)
        cursor -= 19;
    draw_scene();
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
    players = 1;
    cur_player = 0;
    round_no = 1;
    rolls_used = 0;
    cursor = -1;
    illegal = 0;
    games = 0;
    winner = -1;
    last_cat = -1;
    last_score = 0;
    last_player = 0;
    score = 0;
    hi_score = 0;
    rng_state = 0xACE1U;
    for (i = 0; i < 52; i++)
        scores[i] = -1;
    for (i = 0; i < 4; i++) {
        ybonus[i] = 0;
        totals[i] = 0;
        dice[i] = i + 1;
        held[i] = 0;
    }
    dice[4] = 5;
    held[4] = 0;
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
            } else if (ev_char >= '1' && ev_char <= '4') {
                players = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'O') {
                if (players > 1) players--;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'P') {
                if (players < 4) players++;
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
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT))
                    move_cursor(-1);
                else if ((input & MOVE_RIGHT)
                         && !(prev_joy & MOVE_RIGHT))
                    move_cursor(1);
                else if ((input & MOVE_UP) && !(prev_joy & MOVE_UP))
                    move_cursor(-6);
                else if ((input & MOVE_DOWN)
                         && !(prev_joy & MOVE_DOWN))
                    move_cursor(6);
                else if ((input & MOVE_FIRE)
                         && !(prev_joy & MOVE_FIRE))
                    activate_cursor();
            } else if (ev_char >= '1' && ev_char <= '5')
                toggle_hold(ev_char - '1');
            else if (ev_char == 'R' || ev_char == '\\')
                reroll();
            else if (ev_char >= 'A' && ev_char <= 'M')
                score_cat(ev_char - 'A');
            else if (ev_char == 'O')
                move_cursor(-1);
            else if (ev_char == 'P')
                move_cursor(1);
            else if (ev_char == '[')    /* ENTER ativa o cursor */
                activate_cursor();
        }
        frame_wait();
    }
    return 0;
}
