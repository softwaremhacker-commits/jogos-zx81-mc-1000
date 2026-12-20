/*
 * DOMINOES MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do domino duplo-seis de
 * compra (draw dominoes), um jogador contra a CPU: 28
 * pedras, sete para cada lado, monte de compra, maior
 * carroca abre a rodada, casar uma das pontas da mesa,
 * comprar quando nao tiver pedra jogavel, passar com o
 * monte vazio; quem bate (esvazia a mao) soma os pontos
 * da mao do adversario e, se travar, quem tem menos
 * pontos na mao soma a diferenca. Partida ate 50 pontos.
 * RESSALVA: a busca em descricoes publicas falhou na
 * sessao de conversao, entao a edicao ZX81 e as regras
 * exatas dela NAO foram confirmadas; nada foi presumido
 * alem das regras classicas do domino, e as adaptacoes
 * estao declaradas no README. Nenhuma ROM foi baixada e
 * nenhum codigo, desenho ou som de qualquer original foi
 * copiado.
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
 * Domino classico duplo-seis de compra, 1 jogador contra a
 * CPU: 28 pedras (0-0 a 6-6), sete para cada lado, monte
 * de 14. A maior carroca (duplo) abre a rodada; se ninguem
 * tiver carroca, abre a pedra de mais pontos. Na vez, casar
 * uma pedra numa das duas pontas da mesa; sem pedra
 * jogavel, comprar do monte (uma de cada vez para o
 * jogador; a CPU compra ate poder jogar) e, com o monte
 * vazio, passar. Quem bate (esvazia a mao) soma os pontos
 * da mao do adversario; se os dois travarem com o monte
 * vazio, quem tem menos pontos na mao soma a diferenca
 * (empate nao pontua). Partida ate 50 pontos. CPU: joga a
 * pedra jogavel de mais pontos (empate: a primeira da mao),
 * na ponta esquerda se casar nas duas.
 * Pedra: id = a*7+b, com 0<=a<=b<=6. Mesa: chain_a/chain_b
 * orientados da esquerda para a direita; pontas sao
 * chain_a[0] e chain_b[chain_n-1]. */

/* estados: 0 titulo 1 ajuda 2 rodada 3 jogo 4 fim rodada 5 fim */
int game_state;
int player_score, cpu_score, round_no, wins, losses, illegal;
int games, score, hi_score, cursor, sel_end;
int player_hand[21], cpu_hand[21];
int player_count, cpu_count;
int stock[28], stock_pos;
int chain_a[28], chain_b[28], chain_n;
int end_left, end_right;
int lead_owner, lead_idx, first_move;
int last_result, last_points, blocked;
int player_draws, cpu_draws, passes, cpu_passes;
char msg[36];
static unsigned int rng_state;

static int tile_a(int id) { return id / 7; }
static int tile_b(int id) { return id % 7; }
static int tile_pips(int id) { return tile_a(id) + tile_b(id); }

static int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) & 0xFFU);
}

static void shuffle_stock(void)
{
    int i, j, t, n;
    unsigned int r;
    n = 0;
    for (i = 0; i < 7; i++)
        for (j = i; j < 7; j++)
            stock[n++] = i * 7 + j;
    for (i = 27; i > 0; i--) {
        r = (unsigned int)rng_next();
        r = (r << 8) | (unsigned int)rng_next();
        j = (int)(r % (unsigned int)(i + 1));
        t = stock[i]; stock[i] = stock[j]; stock[j] = t;
    }
    stock_pos = 0;
}

static int hand_pips(int *hand, int count)
{
    int i, s;
    s = 0;
    for (i = 0; i < count; i++)
        s += tile_pips(hand[i]);
    return s;
}

static int tile_fits_end(int id, int end)
{
    int v;
    if (chain_n == 0)
        return 1;
    v = end == 0 ? end_left : end_right;
    if (tile_a(id) == v)
        return 1;
    if (tile_b(id) == v)
        return 1;
    return 0;
}

static int hand_has_move(int *hand, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (tile_fits_end(hand[i], 0))
            return 1;
        if (tile_fits_end(hand[i], 1))
            return 1;
    }
    return 0;
}

static void refresh_ends(void)
{
    if (chain_n == 0) {
        end_left = -1;
        end_right = -1;
    } else {
        end_left = chain_a[0];
        end_right = chain_b[chain_n - 1];
    }
}

/* poe a pedra hand[idx] na ponta end (0 esquerda, 1 direita) */
static void place_tile(int *hand, int *count, int idx, int end)
{
    int id, i, other;
    id = hand[idx];
    for (i = idx; i + 1 < *count; i++)
        hand[i] = hand[i + 1];
    (*count)--;
    if (chain_n == 0) {
        chain_a[0] = tile_a(id);
        chain_b[0] = tile_b(id);
        chain_n = 1;
    } else if (end == 0) {
        other = tile_a(id) == end_left ? tile_b(id) : tile_a(id);
        for (i = chain_n; i > 0; i--) {
            chain_a[i] = chain_a[i - 1];
            chain_b[i] = chain_b[i - 1];
        }
        chain_a[0] = other;
        chain_b[0] = end_left;
        chain_n++;
    } else {
        other = tile_a(id) == end_right ? tile_b(id) : tile_a(id);
        chain_a[chain_n] = end_right;
        chain_b[chain_n] = other;
        chain_n++;
    }
    refresh_ends();
}

static void set_msg_tile(const char *who, int id, int end)
{
    char num[6];
    scopy(msg, who);
    scat(msg, " JOGOU ");
    num_to_str(num, tile_a(id)); scat(msg, num);
    scat(msg, "-");
    num_to_str(num, tile_b(id)); scat(msg, num);
    scat(msg, end == 0 ? " ESQ" : " DIR");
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

/* pips de um valor 0-6 numa caixa de 10x10 */
static void draw_pips(int x, int y, int v, unsigned char ink)
{
    static const unsigned char pip_xy[6][2] = {
        {0,0},{8,0},{0,4},{8,4},{0,8},{8,8}
    };
    static const unsigned char pip_mask[7] = {
        0x00, 0x00, 0x21, 0x21, 0x33, 0x33, 0x3F
    };
    int i;
    if (v == 1) {
        rect(x + 4, y + 4, 3, 3, ink);
        return;
    }
    if (v == 3)
        rect(x + 4, y + 4, 3, 3, ink);
    if (v == 5)
        rect(x + 4, y + 4, 3, 3, ink);
    for (i = 0; i < 6; i++)
        if (pip_mask[v] & (1 << i))
            rect(x + pip_xy[i][0], y + pip_xy[i][1], 2, 2, ink);
}

/* pedra vertical 14x28 (mao) */
static void draw_tile_v(int id, int x, int y)
{
    rect(x, y, 14, 28, C_FACE);
    rect(x, y, 14, 1, C_PIP);
    rect(x, y + 27, 14, 1, C_PIP);
    rect(x, y, 1, 28, C_PIP);
    rect(x + 13, y, 1, 28, C_PIP);
    rect(x + 1, y + 13, 12, 1, C_PIP);
    draw_pips(x + 2, y + 2, tile_a(id), C_PIP);
    draw_pips(x + 2, y + 16, tile_b(id), C_PIP);
}

/* pedra horizontal 22x12 (mesa), valores ja orientados */
static void draw_tile_h(int a, int b, int x, int y)
{
    char num[4];
    rect(x, y, 22, 12, C_FACE);
    rect(x, y, 22, 1, C_PIP);
    rect(x, y + 11, 22, 1, C_PIP);
    rect(x, y, 1, 12, C_PIP);
    rect(x + 21, y, 1, 12, C_PIP);
    rect(x + 10, y + 1, 1, 10, C_PIP);
    num_to_str(num, a);
    txt_at(x + 4, y + 4, num, C_PIP);
    num_to_str(num, b);
    txt_at(x + 15, y + 4, num, C_PIP);
}

static int hand_window_start(void)
{
    int start;
    start = cursor - 3;
    if (start > player_count - 7)
        start = player_count - 7;
    if (start < 0)
        start = 0;
    return start;
}

static void draw_scene(void)
{
    char buf[40], num[10];
    int i, start, shown;
    clear_screen();
    scopy(buf, "VOCE ");
    num_to_str(num, player_score); scat(buf, num);
    scat(buf, " CPU ");
    num_to_str(num, cpu_score); scat(buf, num);
    scat(buf, " ROD ");
    num_to_str(num, round_no); scat(buf, num);
    scat(buf, " META 50");
    txt_at(2, 2, buf, C_TXT);
    scopy(buf, "CPU ");
    num_to_str(num, cpu_count); scat(buf, num);
    scat(buf, " PEDRAS MONTE ");
    num_to_str(num, 28 - stock_pos); scat(buf, num);
    txt_at(2, 12, buf, C_TXT);
    shown = cpu_count > 14 ? 14 : cpu_count;
    for (i = 0; i < shown; i++) {
        rect(4 + i * 9, 21, 7, 10, C_DIM);
        rect(4 + i * 9, 21, 7, 1, C_TXT);
    }
    scopy(buf, "MESA ");
    num_to_str(num, chain_n); scat(buf, num);
    if (chain_n > 0) {
        scat(buf, " ESQ ");
        num_to_str(num, end_left); scat(buf, num);
        scat(buf, " DIR ");
        num_to_str(num, end_right); scat(buf, num);
    }
    txt_at(2, 36, buf, C_TXT);
    if (chain_n <= 5) {
        start = (128 - chain_n * 24) / 2;
        for (i = 0; i < chain_n; i++)
            draw_tile_h(chain_a[i], chain_b[i],
                        start + i * 24, 46);
    } else {
        for (i = 0; i < 3; i++)
            draw_tile_h(chain_a[i], chain_b[i], 2 + i * 24, 46);
        txt_at(74, 50, "...", C_TXT);
        for (i = 0; i < 2; i++)
            draw_tile_h(chain_a[chain_n - 2 + i],
                        chain_b[chain_n - 2 + i],
                        80 + i * 24, 46);
    }
    draw_small_centered(64, msg);
    scopy(buf, "SUA MAO ");
    num_to_str(num, player_count); scat(buf, num);
    scat(buf, sel_end == 0 ? " PONTA ESQ" : " PONTA DIR");
    txt_at(2, 76, buf, C_TXT);
    start = hand_window_start();
    shown = player_count - start;
    if (shown > 7)
        shown = 7;
    for (i = 0; i < shown; i++) {
        draw_tile_v(player_hand[start + i], 4 + i * 17, 86);
        num_to_str(num, start + i + 1);
        txt_at(8 + i * 17, 117, num, C_TXT);
        if (start + i == cursor)
            rect(4 + i * 17, 114, 14, 2, C_MARK);
    }
    if (game_state == 4) {
        if (last_result > 0)
            scopy(buf, "VOCE PONTUOU +");
        else if (last_result < 0)
            scopy(buf, "CPU PONTUOU +");
        else
            scopy(buf, "TRAVOU EMPATADO +");
        num_to_str(num, last_points); scat(buf, num);
        if (blocked)
            scat(buf, " (TRAVOU)");
        draw_small_centered(128, buf);
        draw_small_centered(140, "ENTER CONTINUA Q SAI");
    } else if (cursor >= player_count)
        draw_small_centered(128, "> COMPRAR/PASSAR <");
    else {
        draw_small_centered(128, "1-9 Z/X O/P ENTER JOGA");
        draw_small_centered(140, "D COMPRA/PASSA Q SAI");
    }
}
#else /* SG6: pedras e HUD em blocos, fonte mini 3x3 */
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

static void draw_tile_sg(int a, int b, int x, int y)
{
    char num[4];
    rect_el(x, y, 7, 11, C_FACE);
    rect_el(x + 1, y + 5, 5, 1, C_BG);
    num_to_str(num, a);
    draw_text_xy(x + 2, y, num, C_BG, 1);
    num_to_str(num, b);
    draw_text_xy(x + 2, y + 6, num, C_BG, 1);
}

static void draw_scene(void)
{
    char buf[28], num[10];
    int i, start, shown;
    clear_screen();
    num_to_str(buf, player_score);
    scat(buf, " X ");
    num_to_str(num, cpu_score); scat(buf, num);
    scat(buf, " R");
    num_to_str(num, round_no); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "CPU ");
    num_to_str(num, cpu_count); scat(buf, num);
    scat(buf, " MONTE ");
    num_to_str(num, 28 - stock_pos); scat(buf, num);
    mini_text(1, 4, buf, C_TXT);
    shown = cpu_count > 14 ? 14 : cpu_count;
    for (i = 0; i < shown; i++)
        rect_el(2 + i * 4, 8, 3, 4, C_DIM);
    scopy(buf, "MESA ");
    num_to_str(num, chain_n); scat(buf, num);
    if (chain_n > 0) {
        scat(buf, " ");
        num_to_str(num, end_left); scat(buf, num);
        scat(buf, " ");
        num_to_str(num, end_right); scat(buf, num);
    }
    scat(buf, sel_end == 0 ? " ESQ" : " DIR");
    mini_text(1, 14, buf, C_TXT);
    shown = chain_n > 5 ? 5 : chain_n;
    start = chain_n - shown;
    for (i = 0; i < shown; i++) {
        char na[4], nb[4];
        rect_el(2 + i * 12, 18, 11, 5, C_FACE);
        rect_el(7 + i * 12, 18, 1, 5, C_BG);
        num_to_str(na, chain_a[start + i]);
        num_to_str(nb, chain_b[start + i]);
        draw_text_xy(3 + i * 12, 18, na, C_BG, 1);
        draw_text_xy(8 + i * 12, 18, nb, C_BG, 1);
    }
    {
        char mbuf[16];
        int k;
        for (k = 0; k < 15 && msg[k]; k++)
            mbuf[k] = msg[k];
        mbuf[k] = 0;
        mini_text(1, 25, mbuf, C_TXT);
    }
    start = cursor - 3;
    if (start > player_count - 7)
        start = player_count - 7;
    if (start < 0)
        start = 0;
    shown = player_count - start;
    if (shown > 7)
        shown = 7;
    for (i = 0; i < shown; i++) {
        draw_tile_sg(tile_a(player_hand[start + i]),
                     tile_b(player_hand[start + i]),
                     2 + i * 9, 30);
        if (start + i == cursor)
            rect_el(2 + i * 9, 42, 7, 1, C_MARK);
    }
    if (game_state == 4) {
        scopy(buf, last_result > 0 ? "VOCE MAIS "
                   : last_result < 0 ? "CPU MAIS " : "EMPATE ");
        num_to_str(num, last_points); scat(buf, num);
        mini_text(16, 44, buf, C_TXT);
    } else if (cursor >= player_count)
        mini_text(8, 44, "COMPRAR PASSAR", C_TXT);
    else
        mini_text(16, 44, "ENTER JOGA", C_TXT);
}
#endif

static void draw_title(void)
{
    int i;
    clear_screen();
    draw_line(0, "DOMINOES", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
#ifdef SG6
    for (i = 0; i < 4; i++)
        draw_tile_sg(6 - i, 6 - i, 10 + i * 12, 14);
    draw_small_centered(28, "H AJUDA");
    draw_small_centered(36, "M OU FOGO");
#else
    for (i = 0; i < 4; i++)
        draw_tile_v((6 - i) * 7 + (6 - i), 24 + i * 22, 52);
    draw_small_centered(96, "DOMINO DUPLO SEIS");
    draw_small_centered(108, "7 PEDRAS META 50");
    draw_small_centered(132, "H AJUDA");
    draw_small_centered(184, "M/ESPACO OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "7 PEDRAS CADA", C_TXT);
    draw_line(3, "CARROCA ABRE", C_TXT);
    draw_line(4, "CASE AS PONTAS", C_TXT);
    draw_line(5, "SEM PEDRA COMPRA", C_TXT);
    draw_line(6, "BATEU SOMA MAO", C_TXT);
    draw_line(7, "TRAVOU MENOR SOMA", C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(8, "META 50 PONTOS", C_TXT);
    draw_line(9, "O/P PONTA ENTER", C_TXT);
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
    draw_line(6, "META 50", C_TXT);
#ifdef SG6
    draw_small_centered(36, "ENTER DISTRIBUI");
#else
    draw_small_centered(140, "ENTER DISTRIBUI");
    draw_small_centered(152, "Q ENCERRA");
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (player_score >= 50)
        draw_line(2, "VOCE VENCEU!", C_TXT);
    else if (cpu_score >= 50)
        draw_line(2, "CPU VENCEU", C_TXT);
    else
        draw_line(2, "PARTIDA ENCERRADA", C_TXT);
    scopy(buf, "VOCE ");
    num_to_str(num, player_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "CPU ");
    num_to_str(num, cpu_score); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "RODADAS ");
    num_to_str(num, round_no); scat(buf, num);
    draw_line(6, buf, C_TXT);
#ifdef SG6
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

/* ---------------- fluxo da partida ------------------------------ */

static void round_intro(void)
{
    shuffle_stock();
    chain_n = 0;
    refresh_ends();
    player_count = 0;
    cpu_count = 0;
    cursor = 0;
    sel_end = 0;
    first_move = 0;
    blocked = 0;
    last_result = 0;
    last_points = 0;
    scopy(msg, "DISTRIBUIR");
    game_state = 2;
    mirror_score();
    draw_intro();
}

static void start_game(void)
{
    player_score = 0;
    cpu_score = 0;
    round_no = 1;
    wins = 0;
    losses = 0;
    illegal = 0;
    player_draws = 0;
    cpu_draws = 0;
    passes = 0;
    cpu_passes = 0;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    round_intro();
}

static void end_round(int result, int points, int was_blocked)
{
    last_result = result;
    last_points = points;
    blocked = was_blocked;
    if (result > 0) {
        player_score += points;
        wins++;
    } else if (result < 0) {
        cpu_score += points;
        losses++;
    }
    if (cursor >= player_count && player_count > 0)
        cursor = player_count - 1;
    game_state = 4;
    mirror_score();
    draw_scene();
    if (result > 0)
        sfx_fanfare();
    else if (result < 0)
        sfx_doom();
    else
        sfx_ok();
}

/* travou? monte vazio e ninguem casa nas pontas */
static int check_blocked(void)
{
    int pp, cp;
    if (stock_pos < 28)
        return 0;
    if (hand_has_move(player_hand, player_count))
        return 0;
    if (hand_has_move(cpu_hand, cpu_count))
        return 0;
    pp = hand_pips(player_hand, player_count);
    cp = hand_pips(cpu_hand, cpu_count);
    scopy(msg, "TRAVOU");
    if (pp < cp)
        end_round(1, cp - pp, 1);
    else if (cp < pp)
        end_round(-1, pp - cp, 1);
    else
        end_round(0, 0, 1);
    return 1;
}

static void cpu_turn(void)
{
    int i, best, best_pips, end, id, drew;
    drew = 0;
    for (;;) {
        best = -1;
        best_pips = -1;
        for (i = 0; i < cpu_count; i++) {
            if (tile_fits_end(cpu_hand[i], 0)
                || tile_fits_end(cpu_hand[i], 1)) {
                if (tile_pips(cpu_hand[i]) > best_pips) {
                    best_pips = tile_pips(cpu_hand[i]);
                    best = i;
                }
            }
        }
        if (best >= 0)
            break;
        if (stock_pos < 28) {
            cpu_hand[cpu_count++] = stock[stock_pos++];
            cpu_draws++;
            drew++;
        } else {
            cpu_passes++;
            scopy(msg, "CPU PASSOU");
            if (check_blocked())
                return;
            draw_scene();
            sfx_ok();
            return;
        }
    }
    id = cpu_hand[best];
    end = tile_fits_end(id, 0) ? 0 : 1;
    place_tile(cpu_hand, &cpu_count, best, end);
    if (drew > 0) {
        char num[6];
        scopy(msg, "CPU COMPROU ");
        num_to_str(num, drew); scat(msg, num);
        scat(msg, ": ");
        num_to_str(num, tile_a(id)); scat(msg, num);
        scat(msg, "-");
        num_to_str(num, tile_b(id)); scat(msg, num);
    } else
        set_msg_tile("CPU", id, end);
    if (cpu_count == 0) {
        end_round(-1, hand_pips(player_hand, player_count), 0);
        return;
    }
    if (check_blocked())
        return;
    draw_scene();
    sfx_enc();
}

static void deal(void)
{
    int i, v, best_pips;
    player_count = 0;
    cpu_count = 0;
    for (i = 0; i < 7; i++) {
        player_hand[player_count++] = stock[stock_pos++];
        cpu_hand[cpu_count++] = stock[stock_pos++];
    }
    chain_n = 0;
    refresh_ends();
    cursor = 0;
    sel_end = 0;
    /* maior carroca abre; sem carroca, pedra de mais pontos */
    lead_owner = -1;
    lead_idx = -1;
    for (v = 6; v >= 0 && lead_owner < 0; v--) {
        for (i = 0; i < player_count; i++)
            if (player_hand[i] == v * 7 + v) {
                lead_owner = 0;
                lead_idx = i;
            }
        if (lead_owner < 0)
            for (i = 0; i < cpu_count; i++)
                if (cpu_hand[i] == v * 7 + v) {
                    lead_owner = 1;
                    lead_idx = i;
                }
    }
    if (lead_owner < 0) {
        best_pips = -1;
        for (i = 0; i < player_count; i++)
            if (tile_pips(player_hand[i]) > best_pips) {
                best_pips = tile_pips(player_hand[i]);
                lead_owner = 0;
                lead_idx = i;
            }
        for (i = 0; i < cpu_count; i++)
            if (tile_pips(cpu_hand[i]) > best_pips) {
                best_pips = tile_pips(cpu_hand[i]);
                lead_owner = 1;
                lead_idx = i;
            }
    }
    game_state = 3;
    if (lead_owner == 1) {
        int id = cpu_hand[lead_idx];
        first_move = 0;
        place_tile(cpu_hand, &cpu_count, lead_idx, 0);
        set_msg_tile("CPU ABRE", id, 0);
        draw_scene();
        sfx_enc();
    } else {
        first_move = 1;
        cursor = lead_idx;
        scopy(msg, "VOCE ABRE A RODADA");
        draw_scene();
        sfx_enc();
    }
}

static void illegal_move(void)
{
    illegal++;
    draw_scene();
    sfx_bad();
}

static void player_place(void)
{
    int id;
    if (cursor >= player_count) {
        /* posicao COMPRAR/PASSAR */
        if (hand_has_move(player_hand, player_count)
            && !first_move) {
            illegal_move();
            return;
        }
        if (first_move) {
            illegal_move();
            return;
        }
        if (stock_pos < 28) {
            player_hand[player_count++] = stock[stock_pos++];
            player_draws++;
            scopy(msg, "VOCE COMPROU");
            cursor = player_count - 1;
            draw_scene();
            sfx_ok();
        } else {
            passes++;
            scopy(msg, "VOCE PASSOU");
            if (check_blocked())
                return;
            cpu_turn();
        }
        return;
    }
    id = player_hand[cursor];
    if (first_move && cursor != lead_idx) {
        illegal_move();
        return;
    }
    if (!tile_fits_end(id, sel_end)) {
        illegal_move();
        return;
    }
    place_tile(player_hand, &player_count, cursor, sel_end);
    set_msg_tile("VOCE", id, sel_end);
    first_move = 0;
    if (cursor >= player_count && player_count > 0)
        cursor = player_count - 1;
    if (player_count == 0) {
        end_round(1, hand_pips(cpu_hand, cpu_count), 0);
        return;
    }
    draw_scene();
    sfx_ok();
    cpu_turn();
}

static void player_draw_pass(void)
{
    int saved;
    if (first_move || hand_has_move(player_hand, player_count)) {
        illegal_move();
        return;
    }
    saved = cursor;
    cursor = player_count;
    player_place();
    if (game_state == 3 && cursor >= player_count)
        cursor = saved < player_count ? saved : player_count - 1;
}

static void next_round_or_end(void)
{
    if (player_score >= 50 || cpu_score >= 50) {
        games++;
        game_state = 5;
        mirror_score();
        draw_end();
        if (player_score >= 50)
            sfx_fanfare();
        else
            sfx_doom();
    } else {
        round_no++;
        round_intro();
    }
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
    round_no = 1;
    wins = 0;
    losses = 0;
    illegal = 0;
    games = 0;
    score = 0;
    hi_score = 0;
    cursor = 0;
    sel_end = 0;
    player_count = 0;
    cpu_count = 0;
    stock_pos = 0;
    chain_n = 0;
    end_left = -1;
    end_right = -1;
    lead_owner = -1;
    lead_idx = -1;
    first_move = 0;
    last_result = 0;
    last_points = 0;
    blocked = 0;
    player_draws = 0;
    cpu_draws = 0;
    passes = 0;
    cpu_passes = 0;
    rng_state = 0xACE1U;
    scopy(msg, "DOMINOES");
    for (i = 0; i < 21; i++) {
        player_hand[i] = 0;
        cpu_hand[i] = 0;
    }
    for (i = 0; i < 28; i++) {
        stock[i] = 0;
        chain_a[i] = 0;
        chain_b[i] = 0;
    }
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
                    deal();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                deal();
            else if (ev_char == 'Q')
                end_session();
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    cursor = cursor > 0 ? cursor - 1
                                        : player_count;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    cursor = cursor < player_count
                                 ? cursor + 1 : 0;
                    draw_scene();
                } else if ((input & MOVE_UP)
                           && !(prev_joy & MOVE_UP)) {
                    sel_end = 0;
                    draw_scene();
                } else if ((input & MOVE_DOWN)
                           && !(prev_joy & MOVE_DOWN)) {
                    sel_end = 1;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE))
                    player_place();
            } else if (ev_char >= '1' && ev_char <= '9') {
                if (ev_char - '1' < player_count) {
                    cursor = ev_char - '1';
                    draw_scene();
                } else
                    illegal_move();
            } else if (ev_char == '0') {
                if (player_count > 9) {
                    cursor = 9;
                    draw_scene();
                } else
                    illegal_move();
            } else if (ev_char == 'Z') {
                cursor = cursor > 0 ? cursor - 1 : player_count;
                draw_scene();
            } else if (ev_char == 'X') {
                cursor = cursor < player_count ? cursor + 1 : 0;
                draw_scene();
            } else if (ev_char == 'O') {
                sel_end = 0;
                draw_scene();
            } else if (ev_char == 'P') {
                sel_end = 1;
                draw_scene();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                player_place();
            else if (ev_char == 'D')
                player_draw_pass();
            else if (ev_char == 'Q')
                end_session();
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    next_round_or_end();
            } else if (ev_char == '[' || ev_char == 'M'
                       || ev_char == '\\')
                next_round_or_end();
            else if (ev_char == 'Q')
                end_session();
        }
        frame_wait();
    }
    return 0;
}
