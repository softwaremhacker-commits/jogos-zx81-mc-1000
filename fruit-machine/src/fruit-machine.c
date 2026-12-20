/*
 * FRUIT MACHINE MC-1000 - conversao para o CCE MC-1000
 * ---------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), do caca-niqueis classico britanico de tres
 * rolos: simbolos de fruta (cereja, limao, laranja,
 * ameixa, sino, BAR e sete), tabela de premios por
 * trinca, par devolvendo a aposta, e os recursos
 * classicos HOLD (segurar rolos p/ o proximo giro) e
 * NUDGE (empurrar um rolo um simbolo adiante antes da
 * coleta). Saldo inicial 100, meta 500, apostas de
 * 5/10/25/50 por giro.
 * RESSALVA: a busca em descricoes publicas falhou na
 * sessao de conversao, entao a edicao ZX81 do Fruit
 * Machine e as regras exatas dela NAO foram
 * confirmadas; nada foi presumido pelo nome alem do
 * genero (caca-niqueis de tres rolos com hold/nudge) e
 * as adaptacoes estao declaradas no README. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som de
 * qualquer original foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 21 do conjunto ZX 81 - MC 1000. Motor no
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
#define C_FACE    2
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
#define C_FACE    2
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
                    if (scale > 1)
                        rect(px, py, scale, scale, c);
                    else
                        plot_fast(px, py, c);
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
 * Caca-niqueis de tres rolos, 1 jogador: saldo inicial
 * 100, meta 500; apostas de 5/10/25/50 por giro. Cada
 * rolo tem tira de 16 simbolos (cereja x4, limao/
 * laranja/ameixa x3, sino/BAR/sete x1). Trinca paga
 * multiplo da aposta (total devolvido): cereja 8,
 * limao 12, laranja 15, ameixa 20, sino 40, BAR 75,
 * sete 150 (jackpot). Par (exatamente dois iguais)
 * devolve a aposta. Apos o giro pode sair HOLD (30%:
 * segurar rolos p/ o proximo giro pago) ou NUDGE (20%:
 * 1 a 3 empurroes de um simbolo antes da coleta).
 * Encerra na meta, sem saldo p/ aposta minima ou Q. */

/* estados: 0 titulo 1 ajuda 2 pronto 3 girando
 * 4 nudge 5 resultado 6 fim */
int game_state;
int bankroll, bet, bet_idx, spin_no, wins, losses, pushes;
int illegal, games, score, hi_score, sel_reel;
int reel_pos[3], reel_target[3], holds[3];
int hold_offered, pending_feature, pending_nudges;
int nudges_left, last_mult, last_credit, last_payout;
int bankroll_before, spin_steps;
static unsigned int rng_state;
static int show_neighbors = 1;

#define SYM_CHERRY 0
#define SYM_LEMON  1
#define SYM_ORANGE 2
#define SYM_PLUM   3
#define SYM_BELL   4
#define SYM_BAR    5
#define SYM_SEVEN  6

static const int bet_options[4] = {5, 10, 25, 50};
static const int pay_mult[7] = {8, 12, 15, 20, 40, 75, 150};
static const char *sym_names[7] = {
    "CEREJA", "LIMAO", "LARANJA", "AMEIXA", "SINO", "BAR",
    "SETE"
};
static const char *sym_codes[7] = {
    "CER", "LIM", "LAR", "AME", "SIN", "BAR", "7"
};
/* tiras dos rolos, 16 posicoes cada */
static const unsigned char strip[3][16] = {
    {0,1,2,3,0,4,1,2,0,3,5,1,0,2,3,6},
    {1,0,3,2,1,0,5,3,2,0,4,1,3,0,2,6},
    {2,3,0,1,2,4,0,3,1,0,5,2,3,0,1,6}
};

static int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0xFFU);
}

static int sym_at(int reel, int pos)
{
    return strip[reel][pos & 15];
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

static unsigned char sym_color(int sym)
{
#ifdef MONO
    (void)sym;
    return C_TXT;
#else
    static const unsigned char cols[7] = {3, 1, 3, 0, 1, 3, 1};
    return cols[sym];
#endif
}

#ifndef SG6
static void disc(int cx, int cy, int r, unsigned char c)
{
    int dy, half;
    for (dy = -r; dy <= r; dy++) {
        int ady = dy < 0 ? -dy : dy;
        half = r - ady * ady / (r + 1);
        if (half < 1) half = 1;
        rect(cx - half, cy + dy, half * 2 + 1, 1, c);
    }
}

/* icone do simbolo na janela (x..x+35, y..y+35) */
static void draw_symbol(int x, int y, int sym)
{
    unsigned char c = sym_color(sym);
    int cx = x + 18, cy = y + 18;
    if (sym == SYM_CHERRY) {
        rect(cx - 2, y + 2, 2, 8, C_DIM == 2 ? 0 : C_TXT);
        rect(cx + 6, y + 4, 2, 8, C_DIM == 2 ? 0 : C_TXT);
        disc(cx - 8, cy + 6, 7, c);
        disc(cx + 8, cy + 8, 7, c);
    } else if (sym == SYM_LEMON) {
        disc(cx, cy, 8, c);
        rect(cx - 14, cy - 4, 28, 9, c);
        disc(cx - 13, cy, 4, c);
        disc(cx + 13, cy, 4, c);
    } else if (sym == SYM_ORANGE) {
        disc(cx, cy + 2, 11, c);
        rect(cx - 1, y + 2, 3, 6, C_DIM == 2 ? 0 : C_TXT);
        rect(cx + 2, y + 3, 8, 3, C_DIM == 2 ? 0 : C_TXT);
    } else if (sym == SYM_PLUM) {
        disc(cx, cy + 3, 10, c);
        rect(cx - 1, y + 3, 2, 7, C_DIM == 2 ? 0 : C_TXT);
    } else if (sym == SYM_BELL) {
        rect(cx - 3, y + 3, 6, 4, c);
        rect(cx - 6, y + 7, 12, 6, c);
        rect(cx - 9, y + 13, 18, 8, c);
        rect(cx - 12, y + 21, 24, 4, c);
        disc(cx, y + 29, 3, c);
    } else if (sym == SYM_BAR) {
        rect(x + 3, cy - 8, 30, 16, c);
        draw_text_xy(x + 9, cy - 5, "BAR", C_FACE, 2);
    } else {                            /* sete */
        rect(x + 6, y + 4, 24, 6, c);
        rect(x + 22, y + 10, 6, 8, c);
        rect(x + 16, y + 18, 6, 8, c);
        rect(x + 10, y + 26, 6, 8, c);
    }
}
#else
/* icone em blocos na janela (ex..ex+15, ey..ey+13) */
static void draw_symbol_el(int ex, int ey, int sym)
{
    unsigned char c = sym_color(sym);
    if (sym == SYM_CHERRY) {
        rect_el(ex + 7, ey + 1, 1, 4, 0);
        rect_el(ex + 2, ey + 6, 5, 5, c);
        rect_el(ex + 9, ey + 8, 5, 5, c);
    } else if (sym == SYM_LEMON) {
        rect_el(ex + 2, ey + 4, 12, 6, c);
        rect_el(ex + 4, ey + 3, 8, 1, c);
        rect_el(ex + 4, ey + 10, 8, 1, c);
    } else if (sym == SYM_ORANGE) {
        rect_el(ex + 3, ey + 3, 10, 10, c);
        rect_el(ex + 7, ey + 1, 2, 2, 0);
        rect_el(ex + 9, ey + 1, 4, 2, 0);
    } else if (sym == SYM_PLUM) {
        rect_el(ex + 3, ey + 4, 10, 9, c);
        rect_el(ex + 7, ey + 1, 1, 3, 0);
    } else if (sym == SYM_BELL) {
        rect_el(ex + 6, ey + 1, 4, 3, c);
        rect_el(ex + 4, ey + 4, 8, 5, c);
        rect_el(ex + 2, ey + 9, 12, 2, c);
        rect_el(ex + 7, ey + 12, 2, 2, c);
    } else if (sym == SYM_BAR) {
        rect_el(ex + 1, ey + 4, 14, 6, c);
    } else {
        rect_el(ex + 3, ey + 1, 10, 2, c);
        rect_el(ex + 10, ey + 3, 3, 4, c);
        rect_el(ex + 7, ey + 7, 3, 4, c);
        rect_el(ex + 4, ey + 11, 3, 3, c);
    }
}
#endif

/* as tres janelas com vizinhos (anterior/acima, proximo/
 * abaixo: o nudge avanca p/ o simbolo de baixo) */
static void draw_windows(void)
{
    int i, sym;
    for (i = 0; i < 3; i++) {
        sym = sym_at(i, reel_pos[i]);
#ifdef SG6
        int ex = 4 + i * 20;
        if (show_neighbors)
            mini_text(ex + 2, 5,
                      sym_codes[sym_at(i, reel_pos[i] - 1)], C_TXT);
        rect_el(ex, 9, 16, 1, C_FACE);
        rect_el(ex, 22, 16, 1, C_FACE);
        rect_el(ex, 9, 1, 14, C_FACE);
        rect_el(ex + 15, 9, 1, 14, C_FACE);
        draw_symbol_el(ex, 9, sym);
        mini_text(ex + 2, 24, sym_codes[sym], C_TXT);
        if (show_neighbors)
            mini_text(ex + 2, 28,
                      sym_codes[sym_at(i, reel_pos[i] + 1)], C_TXT);
        if (holds[i])
            mini_text(ex + 1, 33, "HOLD", C_MARK);
        if (i == sel_reel && control_joystick_mode)
            rect_el(ex, 23, 16, 1, C_MARK);
#else
        int x = 6 + i * 40;
        const char *nm = sym_names[sym];
        if (show_neighbors)
            draw_text_xy(x + (36 - slen(sym_names[sym_at(i, reel_pos[i] - 1)]) * 4) / 2,
                         30, sym_names[sym_at(i, reel_pos[i] - 1)], C_TXT, 1);
        rect(x, 42, 36, 54, C_FACE);
        draw_symbol(x, 46, sym);
        draw_text_xy(x + (36 - slen(nm) * 4) / 2, 86, nm, C_TXT, 1);
        if (show_neighbors)
            draw_text_xy(x + (36 - slen(sym_names[sym_at(i, reel_pos[i] + 1)]) * 4) / 2,
                         100, sym_names[sym_at(i, reel_pos[i] + 1)], C_TXT, 1);
        if (holds[i])
            draw_text_xy(x + 10, 110, "HOLD", C_MARK, 1);
        if (i == sel_reel && control_joystick_mode)
            rect(x, 97, 36, 2, C_MARK);
#endif
    }
}

static void header_line(char *buf)
{
    char num[10];
    scopy(buf, "SALDO ");
    num_to_str(num, bankroll); scat(buf, num);
    scat(buf, " GIRO ");
    num_to_str(num, spin_no); scat(buf, num);
}

/* tela dos rolos: cabecalho, janelas, mensagem e comandos */
static void draw_reels(const char *msg, const char *prompt)
{
    char buf[40];
    clear_screen();
#ifdef SG6
    num_to_str(buf, bankroll);
    mini_text(1, 0, buf, C_TXT);
    draw_windows();
    draw_small_centered(38, msg);
    mini_text(1, 44, prompt, C_TXT);
#else
    header_line(buf);
    small_at(2, 2, buf, C_TXT);
    scopy(buf, "APOSTA $");
    {
        char num[10];
        num_to_str(num, bet); scat(buf, num);
    }
    draw_small_centered(13, buf);
    draw_windows();
    draw_small_centered(126, msg);
    draw_small_centered(142, prompt);
    draw_small_centered(156, "TRINCA PAGA PAR DEVOLVE");
    draw_small_centered(170, "CEREJA8 LIMAO12 LAR15");
    draw_small_centered(180, "AMEIXA20 SINO40 BAR75 7=150");
#endif
}

static void draw_ready(void)
{
#ifdef SG6
    draw_reels(holds[0] || holds[1] || holds[2]
               ? "HOLD ATIVO" : "PRONTO",
               "O P ENTER GIRA");
#else
    draw_reels(holds[0] || holds[1] || holds[2]
               ? "HOLD ATIVO NO PROXIMO GIRO" : "PRONTO P GIRAR",
               "O/P APOSTA ENTER GIRA Q FIM");
#endif
}

static void draw_result(void)
{
    char buf[40], num[10];
    if (last_mult >= 8) {
        scopy(buf, "TRINCA! +");
        num_to_str(num, last_payout); scat(buf, num);
    } else if (last_mult == 1)
        scopy(buf, "PAR: APOSTA DE VOLTA");
    else {
        scopy(buf, "PERDEU ");
        num_to_str(num, -last_payout); scat(buf, num);
    }
#ifdef SG6
    draw_reels(buf, hold_offered ? "1 3 HOLD ENTER"
                                 : "ENTER PROXIMO");
#else
    draw_reels(buf, hold_offered
               ? "1-3 HOLD ENTER PROXIMO Q FIM"
               : "ENTER PROXIMO Q ENCERRA");
#endif
}

static void draw_nudge(void)
{
    char buf[40], num[10];
    scopy(buf, "NUDGE! RESTAM ");
    num_to_str(num, nudges_left); scat(buf, num);
#ifdef SG6
    draw_reels(buf, "1 A 3 ENTER");
#else
    draw_reels(buf, "1-3 EMPURRA ENTER COLETA");
#endif
}

static void draw_title(void)
{
    clear_screen();
    reel_pos[0] = 0;                    /* cereja */
    reel_pos[1] = 10;                   /* sino */
    reel_pos[2] = 15;                   /* sete */
    draw_line(0, "FRUIT MACHINE", C_TXT);
    show_neighbors = 0;
#ifdef SG6
    draw_windows();
    show_neighbors = 1;
    draw_small_centered(36, "H AJUDA");
    draw_small_centered(42, "M OU FOGO");
#else
    draw_line(1, "ZX81 16K", C_TXT);
    draw_windows();
    show_neighbors = 1;
    draw_small_centered(126, "CACA-NIQUEIS 3 ROLOS");
    draw_small_centered(140, "SALDO 100 META 500");
    draw_small_centered(158, "H AJUDA");
    draw_small_centered(178, "M/ESPACO OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "3 ROLOS DE FRUTAS", C_TXT);
    draw_line(3, "TRINCA PAGA ATE 150X", C_TXT);
    draw_line(4, "PAR DEVOLVE A APOSTA", C_TXT);
    draw_line(5, "HOLD SEGURA O ROLO", C_TXT);
    draw_line(6, "NUDGE EMPURRA 1 PASSO", C_TXT);
    draw_line(7, "META 500", C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(9, "O/P APOSTA ENTER GIRA", C_TXT);
    draw_line(10, "1-3 HOLD OU NUDGE", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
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

static void adjust_bet(void)
{
    while (bet_idx > 0 && bet_options[bet_idx] > bankroll)
        bet_idx--;
    bet = bet_options[bet_idx];
}

static void start_game(void)
{
    bankroll = 100;
    bet_idx = 1;
    bet = 10;
    spin_no = 0;
    wins = 0;
    losses = 0;
    pushes = 0;
    illegal = 0;
    sel_reel = 0;
    reel_pos[0] = 0;
    reel_pos[1] = 0;
    reel_pos[2] = 0;
    holds[0] = holds[1] = holds[2] = 0;
    hold_offered = 0;
    pending_feature = 0;
    pending_nudges = 0;
    nudges_left = 0;
    last_mult = 0;
    last_credit = 0;
    last_payout = 0;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    game_state = 2;
    mirror_score();
    draw_ready();
}

static void start_spin(void)
{
    int i, roll;
    adjust_bet();
    if (bet > bankroll) {
        illegal++;
        sfx_bad();
        return;
    }
    bankroll_before = bankroll;
    bankroll -= bet;
    spin_no++;
    for (i = 0; i < 3; i++)
        reel_target[i] = holds[i] ? reel_pos[i]
                                  : rng_next() & 15;
    roll = rng_next() % 10;
    if (roll < 3) {
        pending_feature = 1;            /* hold */
        pending_nudges = 0;
    } else if (roll < 5) {
        pending_feature = 2;            /* nudge */
        pending_nudges = 1 + rng_next() % 3;
    } else {
        pending_feature = 0;
        pending_nudges = 0;
    }
    hold_offered = 0;
    spin_steps = 0;
    game_state = 3;
    mirror_score();
    draw_reels("GIRANDO...", "");
    sfx_enc();
    poll_input();               /* sincroniza a matriz pos-som */
    ev_char = 0;
}

static void settle(void)
{
    int a = sym_at(0, reel_pos[0]);
    int b = sym_at(1, reel_pos[1]);
    int c = sym_at(2, reel_pos[2]);
    if (a == b && b == c)
        last_mult = pay_mult[a];
    else if (a == b || b == c || a == c)
        last_mult = 1;
    else
        last_mult = 0;
    last_credit = bet * last_mult;
    bankroll += last_credit;
    last_payout = bankroll - bankroll_before;
    if (last_payout > 0)
        wins++;
    else if (last_payout < 0)
        losses++;
    else
        pushes++;
    holds[0] = holds[1] = holds[2] = 0;
    hold_offered = pending_feature == 1;
    pending_feature = 0;
    nudges_left = 0;
    game_state = 5;
    mirror_score();
    draw_result();
    if (last_mult >= 40)
        sfx_fanfare();
    else if (last_payout > 0)
        sfx_enc();
    else if (last_payout < 0)
        sfx_doom();
    else
        sfx_ok();
    poll_input();               /* sincroniza a matriz pos-som */
    ev_char = 0;
}

/* um passo do giro: rolos livres avancam e param em
 * sequencia (passos 18/28/38) na posicao sorteada */
static void spin_step(void)
{
    int i, stop_at;
    spin_steps++;
    for (i = 0; i < 3; i++) {
        stop_at = 18 + i * 10;
        if (!holds[i] && spin_steps < stop_at)
            reel_pos[i] = (reel_pos[i] + 1) & 15;
        else if (spin_steps == stop_at)
            reel_pos[i] = reel_target[i];
    }
    draw_windows();
    if (spin_steps == 18 || spin_steps == 28
        || spin_steps == 38)
        beep(192, 8, 1);
    if (spin_steps >= 40) {
        if (pending_feature == 2 && pending_nudges > 0) {
            nudges_left = pending_nudges;
            pending_feature = 0;
            holds[0] = holds[1] = holds[2] = 0;
            game_state = 4;
            draw_nudge();
            sfx_enc();
            poll_input();
            ev_char = 0;
        } else
            settle();
    }
}

static void do_nudge(int i)
{
    if (i < 0 || i > 2 || nudges_left <= 0) {
        illegal++;
        sfx_bad();
        return;
    }
    reel_pos[i] = (reel_pos[i] + 1) & 15;
    nudges_left--;
    sfx_ok();
    if (nudges_left <= 0)
        settle();
    else
        draw_nudge();
    poll_input();
    ev_char = 0;
}

static void toggle_hold(int i)
{
    if (!hold_offered || i < 0 || i > 2) {
        illegal++;
        sfx_bad();
        return;
    }
    holds[i] = holds[i] ^ 1;
    draw_result();
    sfx_ok();
    poll_input();
    ev_char = 0;
}

static void change_bet(int delta)
{
    int idx = bet_idx + delta;
    if (idx < 0) idx = 0;
    if (idx > 3) idx = 3;
    bet_idx = idx;
    adjust_bet();
    draw_ready();
    sfx_ok();
    poll_input();
    ev_char = 0;
}

static void next_or_end(void)
{
    if (bankroll >= 500 || bankroll < 5) {
        games++;
        game_state = 6;
        mirror_score();
        draw_end();
        if (bankroll >= 500)
            sfx_fanfare();
        else
            sfx_doom();
    } else {
        adjust_bet();
        game_state = 2;
        draw_ready();
    }
    poll_input();
    ev_char = 0;
}

static void end_session(void)
{
    games++;
    game_state = 6;
    mirror_score();
    draw_end();
    sfx_ok();
    poll_input();
    ev_char = 0;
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
    int i, frame_no;
    game_state = 0;
    bankroll = 100;
    bet = 10;
    bet_idx = 1;
    spin_no = 0;
    wins = 0;
    losses = 0;
    pushes = 0;
    illegal = 0;
    games = 0;
    score = 0;
    hi_score = 0;
    sel_reel = 0;
    hold_offered = 0;
    pending_feature = 0;
    pending_nudges = 0;
    nudges_left = 0;
    last_mult = 0;
    last_credit = 0;
    last_payout = 0;
    bankroll_before = 100;
    spin_steps = 0;
    rng_state = 0xACE1U;
    for (i = 0; i < 3; i++) {
        reel_pos[i] = 0;
        reel_target[i] = 0;
        holds[i] = 0;
    }
    control_joystick_mode = 0;
    frame_no = 0;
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
        frame_no++;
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
        } else if (game_state == 1 || game_state == 6) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {   /* pronto p/ girar */
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    sel_reel = (sel_reel + 2) % 3;
                    draw_ready();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    sel_reel = (sel_reel + 1) % 3;
                    draw_ready();
                } else if ((input & MOVE_UP)
                           && !(prev_joy & MOVE_UP))
                    change_bet(1);
                else if ((input & MOVE_DOWN)
                         && !(prev_joy & MOVE_DOWN))
                    change_bet(-1);
                else if ((input & MOVE_FIRE)
                         && !(prev_joy & MOVE_FIRE))
                    start_spin();
            } else if (ev_char == 'O')
                change_bet(-1);
            else if (ev_char == 'P')
                change_bet(1);
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                start_spin();
            else if (ev_char == 'Q')
                end_session();
        } else if (game_state == 3) {   /* girando */
            if ((frame_no & 1) == 0)
                spin_step();
        } else if (game_state == 4) {   /* nudge */
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    sel_reel = (sel_reel + 2) % 3;
                    draw_nudge();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    sel_reel = (sel_reel + 1) % 3;
                    draw_nudge();
                } else if (((input & MOVE_UP)
                            && !(prev_joy & MOVE_UP))
                         || ((input & MOVE_FIRE)
                             && !(prev_joy & MOVE_FIRE)))
                    do_nudge(sel_reel);
                else if ((input & MOVE_DOWN)
                         && !(prev_joy & MOVE_DOWN))
                    settle();
            } else if (ev_char >= '1' && ev_char <= '3')
                do_nudge(ev_char - '1');
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                settle();
        } else if (game_state == 5) {   /* resultado/hold */
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    sel_reel = (sel_reel + 2) % 3;
                    draw_result();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    sel_reel = (sel_reel + 1) % 3;
                    draw_result();
                } else if (((input & MOVE_UP)
                            && !(prev_joy & MOVE_UP))
                         || ((input & MOVE_DOWN)
                             && !(prev_joy & MOVE_DOWN)))
                    toggle_hold(sel_reel);
                else if ((input & MOVE_FIRE)
                         && !(prev_joy & MOVE_FIRE))
                    next_or_end();
            } else if (ev_char >= '1' && ev_char <= '3')
                toggle_hold(ev_char - '1');
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                next_or_end();
            else if (ev_char == 'Q')
                end_session();
        }
        frame_wait();
    }
    return 0;
}
