/*
 * SUPER CHESS ZX81 MC-1000 - conversao para o CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Super
 * Chess para Sinclair ZX81 (CP Software, 1982, cassete
 * 16K; a edicao norte-americana da Softsync e descrita
 * na imprensa da epoca como programa de 16K com 10
 * niveis de dificuldade, mais forte que as versoes da
 * Sinclair/Timex). As regras sao as classicas publicas
 * do xadrez: todos os lances legais, roque, captura en
 * passant, promocao, xeque, xeque-mate e empate
 * (afogamento, 50 lances, material insuficiente e
 * triplice repeticao). Nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som do original foi copiado;
 * pecas, sons e motor sao originais, feitos para o
 * hardware do MC-1000. Adaptacoes e cortes declarados
 * no README (busca limitada para caber em 16 KB).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 15 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-14: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, pecas em letras de bloco; A/S
 * global, sem misturar texto com blocos; EMU1000 nao
 * renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
 * Sem soma de comparacoes booleanas (sccz80 miscompila).
 */

#include <stdint.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* CG6 CSS=0: 0 verde 1 amarelo 2 azul 3 vermelho.
 * Casa clara amarela, escura verde; peca branca
 * vermelha, preta azul com contorno. MONO: 1 branco,
 * 0 preto. SG6: idem CG6 mais 4 = preto (apagado). */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_LIGHT   1
#define C_DARK    0
#define C_WHITE   3
#define C_BLACK   4
#define C_MARK    3
#define C_SEL     2
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_LIGHT   1
#define C_DARK    0
#define C_WHITE   1
#define C_BLACK   0
#define C_MARK    0
#define C_SEL     0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_LIGHT   1
#define C_DARK    0
#define C_WHITE   3
#define C_BLACK   2
#define C_MARK    3
#define C_SEL     1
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
    dst[0] = (char)('0' + value);
    dst[1] = 0;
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

#ifdef SG6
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
#endif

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
    (void)scale;
#ifndef SG6
#ifdef MONO
    draw_text1(x, y, s, c ? 3 : 0);
#else
    draw_text1(x, y, s, c);
#endif
    return;
#else
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
#endif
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
    int x = (64 - slen(s) * 4) >> 1;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 1);
#else
    int x = (128 - slen(s) * 4) >> 1;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row) + 4, s, c, 1);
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
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;

static void poll_input(void)
{
    static const char keytab[49] =
        "@ABCDEFGHIJKLMNO"
        "PQRSTUVWXYZ[\\]^_"
        "0123456789:;,-./";
    int r, c;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (r = 0; r < 8 && !ev_char; r++) {
        unsigned char bits = (unsigned char)(rows_now[r]
                                             & ~rows_prev[r]);
        for (c = 0; c < 6; c++)
            if (bits & (1 << c)) {
                ev_char = keytab[c * 8 + r];
                break;
            }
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
    /* so a linha do joystick (Y1): I/Q/Y/1/9 dividem as
     * linhas; teclado usa ev_char (O/P/Q/A/ENTER/M) */
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;
    if (y1 & 0x04) input |= MOVE_DOWN;
    if (y1 & 0x08) input |= MOVE_LEFT;
    if (y1 & 0x10) input |= MOVE_RIGHT;
    if (y1 & 0x20) input |= MOVE_FIRE;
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

static void sfx(int kind)
{
    static const int notes[5][4] = {
        {192, 128, 0, 0}, {500, 0, 0, 0}, {384, 170, 0, 0},
        {256, 192, 128, 96}, {764, 0, 0, 0}
    };
    int i;
    if (kind == 4)
        ay_noise(12, 8);
    for (i = 0; i < 4 && notes[kind][i]; i++)
        beep(notes[kind][i], 10, kind == 3 ? 6 : 3);
    if (kind == 4) {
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
 * Xadrez completo contra o computador (ou 2 jogadores, ou
 * computador contra computador): todos os lances legais,
 * roque, en passant, promocao com escolha da peca, xeque,
 * mate, afogamento, empate por 50 lances, material
 * insuficiente. 10 niveis (0-9) e
 * estilo tatico/posicional, como na familia Superchess.
 * Corte declarado p/ 16 KB: busca negamax alfa-beta de
 * profundidade 1 a 3 (4 nos niveis 8-9 com teto de tempo),
 * busca de capturas nos niveis altos, ruido nos baixos,
 * geracao limitada a 40 lances por posicao; sem livro de
 * aberturas, sem tabela de transposicao, sem triplice
 * repeticao, sem dica nem tela de ajuda. */
#define P_PAWN 1
#define P_KNIGHT 2
#define P_BISHOP 3
#define P_ROOK 4
#define P_QUEEN 5
#define P_KING 6
#define MATE_SCORE 30000
#define MAXMV 40
#define MAXPLY 40

/* estados: 0 titulo 1 ajuda 2 jogo 3 fim 4 promocao */
int game_state;
signed char board[64];          /* a1=0 .. h8=63; +brancas -pretas */
int side, castle, ep_sq, halfmove, ply_count;
int level, style, mode, human_side, flipped;
int cursor_sq, selected_sq, last_from, last_to;
int in_check, legal_count, game_result, winner_side;
int illegal, games, score, hi_score;
int hint_from, hint_to, promo_from, promo_to, thinking;
unsigned int rng_state;
static unsigned int nodes, node_deadline;
static int time_up;

/* historico compacto (desfazer + repeticao), 40 meios-lances */
static unsigned int hist_mv[MAXPLY];
static unsigned char hist_cap[MAXPLY];
static unsigned char hist_ce[MAXPLY];   /* castle | (ep_file+1)<<4 */
static unsigned char hist_half[MAXPLY];

/* lances por profundidade: from | to<<6 | promo<<12 */
static unsigned int mv_list[7][MAXMV];
static unsigned int *mp;
static int mv_n;

static const int piece_val[7] = {0, 100, 320, 330, 500, 975, 0};
/* mascara de direitos de roque por casa de origem/destino */
static const unsigned char castle_mask[64] = {
  13,15,15,15,12,15,15,14, 15,15,15,15,15,15,15,15,
  15,15,15,15,15,15,15,15, 15,15,15,15,15,15,15,15,
  15,15,15,15,15,15,15,15, 15,15,15,15,15,15,15,15,
  15,15,15,15,15,15,15,15, 7,15,15,15,3,15,15,11
};

static int iabs(int v) { return v < 0 ? -v : v; }
static int ptype(signed char p) { return p < 0 ? -p : p; }
static int pcolor(signed char p)
{
    if (p > 0) return 1;
    if (p < 0) return -1;
    return 0;
}
static unsigned int rng_next(void)
{
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 9;
    rng_state ^= rng_state << 8;
    return rng_state;
}
static int king_sq(int color)
{
    int i;
    for (i = 0; i < 64; i++)
        if (board[i] == (signed char)(color * P_KING))
            return i;
    return -1;
}

/* attacked/gen_moves em assembly Z80 (corte p/ caber em
 * 16 KB: as versoes em C passavam de 2,7 KB). Mesma
 * semantica: attacked(sq,by), gen_moves(depth,color)
 * gerando em mv_list[depth] via mp/mv_n. Convencao
 * sccz80: ultimo argumento em (ix+4), retorno em HL. */
static int attacked(int sq, int by);
static int gen_moves(int depth, int color);
#asm
board_at:               ; A=casa -> A=board[casa]
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld a,(hl)
    ret
table_at:               ; HL=tabela, A=indice -> A=valor
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    ret
abs_a:
    or a
    ret p
    neg
    ret

_attacked:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (atk_by),a
    ld a,(ix+6)
    ld (atk_sq),a
    and 7
    ld (atk_f),a
    ld a,(atk_sq)
    rrca
    rrca
    rrca
    and 7
    ld (atk_r),a
    ; peoes: atacante uma fileira atras
    ld a,(atk_by)
    ld b,a
    ld a,(atk_r)
    sub b
    cp 8
    jr nc,atk_knight
    ld a,(atk_by)
    add a,a
    add a,a
    add a,a
    ld b,a
    ld a,(atk_sq)
    sub b
    ld (atk_to),a
    ld a,(atk_f)
    or a
    jr z,atk_p2
    ld a,(atk_to)
    dec a
    call board_at
    ld b,a
    ld a,(atk_by)
    cp b
    jp z,atk_yes
atk_p2:
    ld a,(atk_f)
    cp 7
    jr nc,atk_knight
    ld a,(atk_to)
    inc a
    call board_at
    ld b,a
    ld a,(atk_by)
    cp b
    jp z,atk_yes
atk_knight:
    xor a
    ld (atk_i),a
atk_kn_loop:
    ld hl,kn_df
    ld a,(atk_i)
    call table_at
    ld b,a
    ld a,(atk_f)
    add a,b
    cp 8
    jr nc,atk_kn_next
    ld hl,kn_dr
    ld a,(atk_i)
    call table_at
    ld b,a
    ld a,(atk_r)
    add a,b
    cp 8
    jr nc,atk_kn_next
    ld hl,kn_off
    ld a,(atk_i)
    call table_at
    ld b,a
    ld a,(atk_sq)
    add a,b
    call board_at
    ld b,a
    ld a,(atk_by)
    add a,a
    cp b
    jp z,atk_yes
atk_kn_next:
    ld a,(atk_i)
    inc a
    ld (atk_i),a
    cp 8
    jr c,atk_kn_loop
    ; rei e deslizantes
    xor a
    ld (atk_i),a
atk_sl_loop:
    ld a,(atk_f)
    ld (atk_nf),a
    ld a,(atk_r)
    ld (atk_nr),a
    ld a,(atk_sq)
    ld (atk_to),a
    ld a,1
    ld (atk_first),a
atk_sl_step:
    ld hl,dir_df
    ld a,(atk_i)
    call table_at
    ld b,a
    ld a,(atk_nf)
    add a,b
    cp 8
    jr nc,atk_sl_next
    ld (atk_nf),a
    ld hl,dir_dr
    ld a,(atk_i)
    call table_at
    ld b,a
    ld a,(atk_nr)
    add a,b
    cp 8
    jr nc,atk_sl_next
    ld (atk_nr),a
    ld hl,dir_off
    ld a,(atk_i)
    call table_at
    ld b,a
    ld a,(atk_to)
    add a,b
    ld (atk_to),a
    call board_at
    or a
    jr nz,atk_sl_piece
    xor a
    ld (atk_first),a
    jr atk_sl_step
atk_sl_piece:
    ld b,a
    ld a,(atk_by)
    xor b
    jp m,atk_sl_next
    ld a,b
    call abs_a
    ld b,a
    cp 5
    jp z,atk_yes
    cp 6
    jr nz,atk_sl_notking
    ld a,(atk_first)
    or a
    jr nz,atk_yes
    jr atk_sl_next
atk_sl_notking:
    ld a,(atk_i)
    cp 4
    jr nc,atk_sl_rook
    ld a,b
    cp 3
    jp z,atk_yes
    jr atk_sl_next
atk_sl_rook:
    ld a,b
    cp 4
    jp z,atk_yes
atk_sl_next:
    ld a,(atk_i)
    inc a
    ld (atk_i),a
    cp 8
    jp c,atk_sl_loop
    ld hl,0
    pop ix
    ret
atk_yes:
    ld hl,1
    pop ix
    ret
atk_sq: db 0
atk_by: db 0
atk_f: db 0
atk_r: db 0
atk_i: db 0
atk_nf: db 0
atk_nr: db 0
atk_to: db 0
atk_first: db 0
dir_off: db 9,7,-7,-9,1,-1,8,-8
dir_df: db 1,-1,1,-1,1,-1,0,0
dir_dr: db 1,1,-1,-1,0,0,1,-1
kn_off: db 17,15,10,6,-6,-10,-15,-17
kn_df: db 1,-1,2,-2,2,-2,1,-1
kn_dr: db 2,2,1,1,-1,-1,-2,-2

; add_mv: B=from C=to D=promo; preserva BC,DE,IX
add_mv:
    push bc
    push de
    ld a,(_mv_n)
    cp 40
    jr nc,add_mv_done
    ld a,c
    and 3
    rrca
    rrca
    or b
    ld l,a
    ld a,c
    srl a
    srl a
    ld h,a
    ld a,d
    add a,a
    add a,a
    add a,a
    add a,a
    or h
    ld h,a
    ld de,(_mp)
    ld a,l
    ld (de),a
    inc de
    ld a,h
    ld (de),a
    inc de
    ld (_mp),de
    ld hl,(_mv_n)
    inc hl
    ld (_mv_n),hl
add_mv_done:
    pop de
    pop bc
    ret
add_sq_to:              ; gen_sq -> gen_to, sem promocao
    ld a,(gen_sq)
    ld b,a
    ld a,(gen_to)
    ld c,a
    ld d,0
    jp add_mv
add_promos_sq_to:
    ld a,(gen_sq)
    ld b,a
    ld a,(gen_to)
    ld c,a
    ld d,5
    call add_mv
    ld d,2
    call add_mv
    ld d,4
    call add_mv
    ld d,3
    jp add_mv
; atk_call: A=casa B=cor -> A=attacked(casa,cor)
atk_call:
    ld e,a
    ld d,0
    push de
    ld e,b
    ld a,b
    add a,a
    sbc a,a
    ld d,a
    push de
    call _attacked
    pop bc
    pop bc
    ld a,l
    ret

_gen_moves:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (gen_color),a
    ld a,(ix+6)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld e,l
    ld d,h
    add hl,hl
    add hl,hl
    add hl,de
    ld de,_mv_list
    add hl,de
    ld (_mp),hl
    ld hl,0
    ld (_mv_n),hl
    ld a,(gen_color)
    cp 1
    jr z,gen_scan_white
    ld a,63
    ld (gen_sq),a
    ld a,-1
    ld (gen_step),a
    ld a,255
    ld (gen_end),a
    jr gen_sq_loop
gen_scan_white:
    xor a
    ld (gen_sq),a
    ld a,1
    ld (gen_step),a
    ld a,64
    ld (gen_end),a
gen_sq_loop:
    ld a,(gen_sq)
    call board_at
    or a
    jr z,gen_next_sq
    ld b,a
    ld a,(gen_color)
    xor b
    jp m,gen_next_sq
    ld a,b
    call abs_a
    ld (gen_t),a
    ld a,(gen_sq)
    and 7
    ld (gen_f),a
    ld a,(gen_sq)
    rrca
    rrca
    rrca
    and 7
    ld (gen_r),a
    ld a,(gen_t)
    cp 1
    jp z,gen_pawn
    cp 2
    jp z,gen_knight_king
    cp 6
    jp z,gen_knight_king
    jp gen_slider
gen_next_sq:
    ld a,(gen_step)
    ld b,a
    ld a,(gen_sq)
    add a,b
    ld (gen_sq),a
    ld b,a
    ld a,(gen_end)
    cp b
    jp nz,gen_sq_loop
    ld hl,(_mv_n)
    pop ix
    ret

gen_pawn:
    ld a,(gen_color)
    add a,a
    add a,a
    add a,a
    ld (gen_dir),a
    ld b,a
    ld a,(gen_sq)
    add a,b
    ld (gen_to),a
    call board_at
    or a
    jr nz,gen_pawn_cap
    call gen_is_promo
    jr z,gen_pawn_promo
    call add_sq_to
    ; avanco duplo
    ld a,(gen_color)
    cp 1
    ld a,1
    jr z,gen_pawn_start
    ld a,6
gen_pawn_start:
    ld b,a
    ld a,(gen_r)
    cp b
    jr nz,gen_pawn_cap
    ld a,(gen_dir)
    add a,a
    ld b,a
    ld a,(gen_sq)
    add a,b
    ld (gen_to),a
    call board_at
    or a
    jr nz,gen_pawn_cap
    call add_sq_to
    jr gen_pawn_cap
gen_pawn_promo:
    call add_promos_sq_to
gen_pawn_cap:
    ld a,-1
    ld (gen_i),a
gen_pawn_cap_loop:
    ld a,(gen_i)
    ld b,a
    ld a,(gen_f)
    add a,b
    cp 8
    jr nc,gen_pawn_cap_next
    ld a,(gen_dir)
    ld b,a
    ld a,(gen_i)
    add a,b
    ld b,a
    ld a,(gen_sq)
    add a,b
    ld (gen_to),a
    call board_at
    or a
    jr z,gen_pawn_ep
    ld b,a
    ld a,(gen_color)
    xor b
    jp p,gen_pawn_cap_next
    jr gen_pawn_cap_ok
gen_pawn_ep:
    ld a,(gen_to)
    ld b,a
    ld a,(_ep_sq)
    cp b
    jr nz,gen_pawn_cap_next
gen_pawn_cap_ok:
    call gen_is_promo
    jr z,gen_pawn_cap_promo
    call add_sq_to
    jr gen_pawn_cap_next
gen_pawn_cap_promo:
    call add_promos_sq_to
gen_pawn_cap_next:
    ld a,(gen_i)
    cp 1
    jp z,gen_next_sq
    ld a,1
    ld (gen_i),a
    jr gen_pawn_cap_loop
; gen_is_promo: ZF=1 se gen_to esta na fileira de promocao
gen_is_promo:
    ld a,(gen_to)
    rrca
    rrca
    rrca
    and 7
    ld b,a
    ld a,(gen_color)
    cp 1
    ld a,7
    jr z,gen_promo_cmp
    xor a
gen_promo_cmp:
    cp b
    ret

gen_knight_king:
    ld a,(gen_t)
    cp 2
    jr nz,gen_king_tables
    ld hl,kn_off
    ld (gen_offp),hl
    ld hl,kn_df
    ld (gen_dfp),hl
    ld hl,kn_dr
    ld (gen_drp),hl
    jr gen_kk_loop_init
gen_king_tables:
    ld hl,dir_off
    ld (gen_offp),hl
    ld hl,dir_df
    ld (gen_dfp),hl
    ld hl,dir_dr
    ld (gen_drp),hl
gen_kk_loop_init:
    xor a
    ld (gen_i),a
gen_kk_loop:
    ld hl,(gen_dfp)
    ld a,(gen_i)
    call table_at
    ld b,a
    ld a,(gen_f)
    add a,b
    cp 8
    jr nc,gen_kk_next
    ld hl,(gen_drp)
    ld a,(gen_i)
    call table_at
    ld b,a
    ld a,(gen_r)
    add a,b
    cp 8
    jr nc,gen_kk_next
    ld hl,(gen_offp)
    ld a,(gen_i)
    call table_at
    ld b,a
    ld a,(gen_sq)
    add a,b
    ld (gen_to),a
    call board_at
    or a
    jr z,gen_kk_add
    ld b,a
    ld a,(gen_color)
    xor b
    jp p,gen_kk_next
gen_kk_add:
    call add_sq_to
gen_kk_next:
    ld a,(gen_i)
    inc a
    ld (gen_i),a
    cp 8
    jp c,gen_kk_loop
    ld a,(gen_t)
    cp 6
    jp nz,gen_next_sq
    ; roque
    ld a,(gen_color)
    cp 1
    jp nz,gen_castle_black
    ld a,(gen_sq)
    cp 4
    jp nz,gen_next_sq
    ld a,(_castle)
    and 1
    jp z,gen_castle_wq
    ld a,5
    call board_at
    or a
    jp nz,gen_castle_wq
    ld a,6
    call board_at
    or a
    jp nz,gen_castle_wq
    ld a,7
    call board_at
    cp 4
    jp nz,gen_castle_wq
    ld a,4
    ld b,-1
    call atk_call
    or a
    jp nz,gen_castle_wq
    ld a,5
    ld b,-1
    call atk_call
    or a
    jp nz,gen_castle_wq
    ld a,6
    ld b,-1
    call atk_call
    or a
    jp nz,gen_castle_wq
    ld b,4
    ld c,6
    ld d,0
    call add_mv
gen_castle_wq:
    ld a,(_castle)
    and 2
    jp z,gen_next_sq
    ld a,3
    call board_at
    or a
    jp nz,gen_next_sq
    ld a,2
    call board_at
    or a
    jp nz,gen_next_sq
    ld a,1
    call board_at
    or a
    jp nz,gen_next_sq
    ld a,0
    call board_at
    cp 4
    jp nz,gen_next_sq
    ld a,4
    ld b,-1
    call atk_call
    or a
    jp nz,gen_next_sq
    ld a,3
    ld b,-1
    call atk_call
    or a
    jp nz,gen_next_sq
    ld a,2
    ld b,-1
    call atk_call
    or a
    jp nz,gen_next_sq
    ld b,4
    ld c,2
    ld d,0
    call add_mv
    jp gen_next_sq
gen_castle_black:
    ld a,(gen_sq)
    cp 60
    jp nz,gen_next_sq
    ld a,(_castle)
    and 4
    jp z,gen_castle_bq
    ld a,61
    call board_at
    or a
    jp nz,gen_castle_bq
    ld a,62
    call board_at
    or a
    jp nz,gen_castle_bq
    ld a,63
    call board_at
    cp 252
    jp nz,gen_castle_bq
    ld a,60
    ld b,1
    call atk_call
    or a
    jp nz,gen_castle_bq
    ld a,61
    ld b,1
    call atk_call
    or a
    jp nz,gen_castle_bq
    ld a,62
    ld b,1
    call atk_call
    or a
    jp nz,gen_castle_bq
    ld b,60
    ld c,62
    ld d,0
    call add_mv
gen_castle_bq:
    ld a,(_castle)
    and 8
    jp z,gen_next_sq
    ld a,59
    call board_at
    or a
    jp nz,gen_next_sq
    ld a,58
    call board_at
    or a
    jp nz,gen_next_sq
    ld a,57
    call board_at
    or a
    jp nz,gen_next_sq
    ld a,56
    call board_at
    cp 252
    jp nz,gen_next_sq
    ld a,60
    ld b,1
    call atk_call
    or a
    jp nz,gen_next_sq
    ld a,59
    ld b,1
    call atk_call
    or a
    jp nz,gen_next_sq
    ld a,58
    ld b,1
    call atk_call
    or a
    jp nz,gen_next_sq
    ld b,60
    ld c,58
    ld d,0
    call add_mv
    jp gen_next_sq

gen_slider:
    ld a,(gen_t)
    cp 4
    ld a,4
    jr z,gen_slider_lo
    xor a
gen_slider_lo:
    ld (gen_i),a
    ld a,(gen_t)
    cp 3
    ld a,4
    jr z,gen_slider_hi
    ld a,8
gen_slider_hi:
    ld (gen_hi),a
gen_slider_loop:
    ld a,(gen_f)
    ld (gen_nf),a
    ld a,(gen_r)
    ld (gen_nr),a
    ld a,(gen_sq)
    ld (gen_to),a
gen_slider_step:
    ld hl,dir_df
    ld a,(gen_i)
    call table_at
    ld b,a
    ld a,(gen_nf)
    add a,b
    cp 8
    jr nc,gen_slider_next
    ld (gen_nf),a
    ld hl,dir_dr
    ld a,(gen_i)
    call table_at
    ld b,a
    ld a,(gen_nr)
    add a,b
    cp 8
    jr nc,gen_slider_next
    ld (gen_nr),a
    ld hl,dir_off
    ld a,(gen_i)
    call table_at
    ld b,a
    ld a,(gen_to)
    add a,b
    ld (gen_to),a
    call board_at
    or a
    jr z,gen_slider_add
    ld b,a
    ld a,(gen_color)
    xor b
    jp p,gen_slider_next
    call add_sq_to
    jr gen_slider_next
gen_slider_add:
    call add_sq_to
    jr gen_slider_step
gen_slider_next:
    ld a,(gen_i)
    inc a
    ld (gen_i),a
    ld b,a
    ld a,(gen_hi)
    cp b
    jp nz,gen_slider_loop
    jp gen_next_sq
gen_color: db 0
gen_sq: db 0
gen_f: db 0
gen_r: db 0
gen_t: db 0
gen_i: db 0
gen_dir: db 0
gen_to: db 0
gen_nf: db 0
gen_nr: db 0
gen_hi: db 0
gen_step: db 0
gen_end: db 0
gen_offp: dw 0
gen_dfp: dw 0
gen_drp: dw 0
#endasm

static signed char undo_cap[8];
static unsigned char undo_castle[8];
static signed char undo_ep[8];
static unsigned char undo_half[8];

/* make_move/unmake_move/evaluate em assembly (idem
 * corte de tamanho). Convencao sccz80: ultimo
 * argumento em (ix+4), retorno em HL. */
static void make_move(int depth, unsigned int mv, int color);
static void unmake_move(int depth, unsigned int mv, int color);
static int evaluate(int color);
#asm
; decodifica mv/color/depth da pilha p/ variaveis mk_*
mk_decode:
    ld a,(ix+4)
    ld (mk_color),a
    ld a,(ix+8)
    ld (mk_depth),a
    ld l,(ix+6)
    ld h,(ix+7)
    ld a,l
    and 63
    ld (mk_from),a
    ld a,h
    add a,a
    add a,a
    ld b,a
    ld a,l
    rrca
    rrca
    rrca
    rrca
    rrca
    rrca
    and 3
    or b
    and 63
    ld (mk_to),a
    ld a,h
    rrca
    rrca
    rrca
    rrca
    and 7
    ld (mk_promo),a
    ret
; HL = base + mk_depth
mk_undo_ptr:
    ld a,(mk_depth)
    ld e,a
    ld d,0
    add hl,de
    ret
; torre do roque: A=to, B=0 faz / 1 desfaz
mk_castle_rook:
    cp 6
    jr nz,mk_cr2
    ld c,7
    ld a,5
    jr mk_cr_go
mk_cr2:
    cp 2
    jr nz,mk_cr62
    ld c,0
    ld a,3
    jr mk_cr_go
mk_cr62:
    cp 62
    jr nz,mk_cr58
    ld c,63
    ld a,61
    jr mk_cr_go
mk_cr58:
    ld c,56
    ld a,59
mk_cr_go:               ; C=origem da torre, A=destino
    ld (mk_rt),a
    ld a,c
    ld (mk_rf),a
    ld a,b
    or a
    jr nz,mk_cr_undo
    ld a,(mk_rf)
    call board_at
    ld b,a
    ld a,(mk_rt)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
    ld a,(mk_rf)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),0
    ret
mk_cr_undo:
    ld a,(mk_rt)
    call board_at
    ld b,a
    ld a,(mk_rf)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
    ld a,(mk_rt)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),0
    ret
; board[mk_to] = A
mk_store_to:
    ld b,a
    ld a,(mk_to)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
    ret
mk_store_from:
    ld b,a
    ld a,(mk_from)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
    ret

_make_move:
    push ix
    ld ix,0
    add ix,sp
    call mk_decode
    ld a,(mk_from)
    call board_at
    ld (mk_p),a
    ld a,(mk_to)
    call board_at
    ld (mk_cap),a
    ld hl,_undo_cap
    call mk_undo_ptr
    ld a,(mk_cap)
    ld (hl),a
    ld hl,_undo_castle
    call mk_undo_ptr
    ld a,(_castle)
    ld (hl),a
    ld hl,_undo_ep
    call mk_undo_ptr
    ld a,(_ep_sq)
    ld (hl),a
    ld hl,_undo_half
    call mk_undo_ptr
    ld a,(_halfmove)
    ld (hl),a
    inc a
    ld (_halfmove),a
    ld a,(mk_p)
    call abs_a
    cp 1
    jr z,mk_half0
    ld a,(mk_cap)
    or a
    jr nz,mk_half0
    jr mk_ep_check
mk_half0:
    xor a
    ld (_halfmove),a
mk_ep_check:
    ld a,(mk_p)
    call abs_a
    cp 1
    jr nz,mk_place
    ld a,(mk_cap)
    or a
    jr nz,mk_place
    ld a,(mk_to)
    ld b,a
    ld a,(_ep_sq)
    cp b
    jr nz,mk_place
    ld a,(mk_from)
    and 7
    ld b,a
    ld a,(mk_to)
    and 7
    cp b
    jr z,mk_place
    ld a,(mk_from)
    and 56
    ld b,a
    ld a,(mk_to)
    and 7
    or b
    ld (mk_capsq),a
    call board_at
    ld b,a
    ld hl,_undo_cap
    call mk_undo_ptr
    ld (hl),b
    ld a,(mk_capsq)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),0
mk_place:
    ld a,(mk_promo)
    or a
    jr z,mk_place_p
    ld b,a
    ld a,(mk_color)
    cp 1
    ld a,b
    jr z,mk_place_store
    neg
    jr mk_place_store
mk_place_p:
    ld a,(mk_p)
mk_place_store:
    call mk_store_to
    xor a
    call mk_store_from
    ld a,(mk_p)
    call abs_a
    cp 6
    jr nz,mk_castle_mask
    ld a,(mk_to)
    ld b,a
    ld a,(mk_from)
    sub b
    call abs_a
    cp 2
    jr nz,mk_castle_mask
    ld a,(mk_to)
    ld b,0
    call mk_castle_rook
mk_castle_mask:
    ld hl,_castle_mask
    ld a,(mk_from)
    call table_at
    ld b,a
    ld hl,_castle_mask
    ld a,(mk_to)
    call table_at
    and b
    ld b,a
    ld a,(_castle)
    and b
    ld (_castle),a
    ld hl,-1
    ld (_ep_sq),hl
    ld a,(mk_p)
    call abs_a
    cp 1
    jr nz,mk_done
    ld a,(mk_to)
    ld b,a
    ld a,(mk_from)
    sub b
    call abs_a
    cp 16
    jr nz,mk_done
    ld a,(mk_from)
    ld b,a
    ld a,(mk_to)
    add a,b
    srl a
    ld l,a
    ld h,0
    ld (_ep_sq),hl
mk_done:
    pop ix
    ret

_unmake_move:
    push ix
    ld ix,0
    add ix,sp
    call mk_decode
    ld a,(mk_to)
    call board_at
    ld (mk_p),a
    ld a,(mk_promo)
    or a
    jr z,um_king
    ld a,(mk_color)
    ld (mk_p),a
um_king:
    ld a,(mk_p)
    call abs_a
    cp 6
    jr nz,um_place
    ld a,(mk_to)
    ld b,a
    ld a,(mk_from)
    sub b
    call abs_a
    cp 2
    jr nz,um_place
    ld a,(mk_to)
    ld b,1
    call mk_castle_rook
um_place:
    ld a,(mk_p)
    call mk_store_from
    xor a
    call mk_store_to
    ld hl,_undo_cap
    call mk_undo_ptr
    ld a,(hl)
    ld (mk_cap),a
    ld hl,_undo_ep
    call mk_undo_ptr
    ld a,(hl)
    ld (mk_uep),a
    ld a,(mk_p)
    call abs_a
    cp 1
    jr nz,um_restore_cap
    ld a,(mk_cap)
    or a
    jr z,um_restore_cap
    ld a,(mk_to)
    ld b,a
    ld a,(mk_uep)
    cp b
    jr nz,um_restore_cap
    ld a,(mk_from)
    and 7
    ld b,a
    ld a,(mk_to)
    and 7
    cp b
    jr z,um_restore_cap
    ld a,(mk_from)
    and 56
    ld b,a
    ld a,(mk_to)
    and 7
    or b
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld a,(mk_cap)
    ld (hl),a
    jr um_restore
um_restore_cap:
    ld a,(mk_cap)
    call mk_store_to
um_restore:
    ld hl,_undo_castle
    call mk_undo_ptr
    ld a,(hl)
    ld l,a
    ld h,0
    ld (_castle),hl
    ld a,(mk_uep)
    ld l,a
    add a,a
    sbc a,a
    ld h,a
    ld (_ep_sq),hl
    ld hl,_undo_half
    call mk_undo_ptr
    ld a,(hl)
    ld l,a
    ld h,0
    ld (_halfmove),hl
    pop ix
    ret
mk_from: db 0
mk_to: db 0
mk_promo: db 0
mk_color: db 0
mk_depth: db 0
mk_p: db 0
mk_cap: db 0
mk_capsq: db 0
mk_uep: db 0
mk_rf: db 0
mk_rt: db 0

_evaluate:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (ev_color),a
    ld hl,0
    ld (ev_s),hl
    xor a
    ld (ev_i),a
    ld (ev_nbw),a
    ld (ev_nbb),a
ev_loop:
    ld a,(ev_i)
    call board_at
    or a
    jp z,ev_next
    ld (ev_p),a
    call abs_a
    ld (ev_t),a
    ; valor material
    add a,a
    ld e,a
    ld d,0
    ld hl,_piece_val
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld (ev_val),de
    ld hl,0
    ld (ev_pst),hl
    ld a,(ev_t)
    cp 1
    jr z,ev_pawn
    cp 2
    jr z,ev_knight
    jr ev_sum
ev_pawn:
    ld a,(ev_i)
    rrca
    rrca
    rrca
    and 7
    ld b,a
    ld a,(ev_p)
    or a
    jp p,ev_pawn_adv
    ld a,7
    sub b
    ld b,a
ev_pawn_adv:            ; B=avanco
    ld a,b
    ld (ev_adv),a
    or a
    jp z,ev_sum
    add a,a
    ld c,a
    xor a
ev_pawn_sq:
    add a,c
    djnz ev_pawn_sq
    ld l,a
    ld h,0
    ld (ev_pst),hl
    ld a,(ev_i)
    and 7
    cp 3
    jr c,ev_sum
    cp 5
    jr nc,ev_sum
    ld a,(ev_adv)
    cp 2
    jr c,ev_sum
    cp 5
    jr nc,ev_sum
    ld hl,(ev_pst)
    ld de,15
    add hl,de
    ld (ev_pst),hl
    jr ev_sum
ev_knight:
    ld a,(ev_i)
    and 7
    cp 4
    jr c,ev_kn_cf
    ld b,a
    ld a,7
    sub b
ev_kn_cf:
    ld (ev_adv),a
    ld a,(ev_i)
    rrca
    rrca
    rrca
    and 7
    cp 4
    jr c,ev_kn_cr
    ld b,a
    ld a,7
    sub b
ev_kn_cr:
    ld b,a
    ld a,(ev_adv)
    add a,b
    ld b,a
    add a,a
    add a,a
    add a,b
    sub 15
    ld l,a
    add a,a
    sbc a,a
    ld h,a
    ld (ev_pst),hl
ev_sum:
    ld a,(_style)
    or a
    jr z,ev_total
    ld hl,(ev_pst)
    add hl,hl
    ld (ev_pst),hl
ev_total:
    ld hl,(ev_val)
    ld de,(ev_pst)
    add hl,de
    ex de,hl
    ld hl,(ev_s)
    ld a,(ev_p)
    or a
    jp p,ev_add
    or a
    sbc hl,de
    jr ev_store
ev_add:
    add hl,de
ev_store:
    ld (ev_s),hl
    ld a,(ev_t)
    cp 3
    jr nz,ev_next
    ld a,(ev_p)
    or a
    jp p,ev_bw
    ld a,(ev_nbb)
    inc a
    ld (ev_nbb),a
    jr ev_next
ev_bw:
    ld a,(ev_nbw)
    inc a
    ld (ev_nbw),a
ev_next:
    ld a,(ev_i)
    inc a
    ld (ev_i),a
    cp 64
    jp c,ev_loop
    ld a,(_style)
    or a
    jr z,ev_ret
    ld a,(ev_nbw)
    cp 2
    jr c,ev_bb_check
    ld hl,(ev_s)
    ld de,30
    add hl,de
    ld (ev_s),hl
ev_bb_check:
    ld a,(ev_nbb)
    cp 2
    jr c,ev_ret
    ld hl,(ev_s)
    ld de,30
    or a
    sbc hl,de
    ld (ev_s),hl
ev_ret:
    ld hl,(ev_s)
    ld a,(ev_color)
    or a
    jp p,ev_done
    ld a,l
    cpl
    ld l,a
    ld a,h
    cpl
    ld h,a
    inc hl
ev_done:
    pop ix
    ret
ev_color: db 0
ev_i: db 0
ev_p: db 0
ev_t: db 0
ev_adv: db 0
ev_nbw: db 0
ev_nbb: db 0
ev_s: dw 0
ev_val: dw 0
ev_pst: dw 0
#endasm

static int move_legal(int depth, unsigned int mv, int color)
{
    int ok;
    make_move(depth, mv, color);
    ok = !attacked(king_sq(color), -color);
    unmake_move(depth, mv, color);
    return ok;
}

static int count_legal(int color)
{
    int n = gen_moves(6, color), i, c = 0;
    for (i = 0; i < n; i++)
        if (move_legal(6, mv_list[6][i], color))
            c++;
    return c;
}

static int move_order_score(unsigned int mv)
{
    int to = (int)((mv >> 6) & 63);
    int sc = piece_val[ptype(board[to])] * 16
        - (piece_val[ptype(board[mv & 63])] >> 4);
    if ((mv >> 12) & 7)
        sc += 9000;
    if (to == ep_sq && ptype(board[mv & 63]) == P_PAWN)
        sc += 1600;
    return sc;
}

static unsigned int root_best_mv;
static int root_noise;

/* search (negamax) em assembly - idem corte de tamanho.
 * Parametros sccz80: qd (ix+4), color (+6), beta (+8),
 * alpha (+10), ply (+12), depth (+14). Locais: n -2,
 * i -4, legal -6, best -8, bs/sc -10, pass -12,
 * mv -14, list -16. */
static int search(int depth, int ply, int alpha, int beta,
                  int color, int qd);
#asm
cmp_signed:             ; carry se HL < DE (com sinal)
    ld a,h
    xor d
    jp p,cmp_norm
    ld a,h
    add a,a
    ret
cmp_norm:
    or a
    sbc hl,de
    ret
neg_hl:
    ld a,l
    cpl
    ld l,a
    ld a,h
    cpl
    ld h,a
    inc hl
    ret

_search:
    push ix
    ld ix,0
    add ix,sp
    ld hl,-16
    add hl,sp
    ld sp,hl
    ld hl,0
    ld (ix-6),l
    ld (ix-5),h
    ld a,(ix+12)
    or (ix+13)
    jp nz,sr_normal
    ; ply == 0: busca de capturas
    ld a,(ix+4)
    or (ix+5)
    jp z,sr_eval_ret
    bit 7,(ix+5)
    jp nz,sr_eval_ret
    call sr_evaluate
    ld (ix-10),l
    ld (ix-9),h
    ld e,(ix+8)
    ld d,(ix+9)
    call cmp_signed
    jp nc,sr_ret_beta
    ld l,(ix+10)
    ld h,(ix+11)
    ld e,(ix-10)
    ld d,(ix-9)
    call cmp_signed
    jp nc,sr_q_best
    ld a,(ix-10)
    ld (ix+10),a
    ld a,(ix-9)
    ld (ix+11),a
sr_q_best:
    ld a,(ix+10)
    ld (ix-8),a
    ld a,(ix+11)
    ld (ix-7),a
    jp sr_gen
sr_eval_ret:
    call sr_evaluate
    jp sr_ret_hl
sr_ret_beta:
    ld l,(ix+8)
    ld h,(ix+9)
    jp sr_ret_hl
sr_normal:
    ld hl,-31000
    ld (ix-8),l
    ld (ix-7),h
    ld hl,(_nodes)
    inc hl
    ld (_nodes),hl
    ld a,l
    or a
    jr nz,sr_time_done
    ld a,h
    and 3
    jr nz,sr_time_done
    ld hl,(_node_deadline)
    ld a,h
    or l
    jr z,sr_time_done
    ex de,hl
    ld hl,(_ticks)
    or a
    sbc hl,de
    ld a,h
    or l
    jr z,sr_time_done
    bit 7,h
    jr nz,sr_time_done
    ld hl,1
    ld (_time_up),hl
sr_time_done:
    ld a,(_time_up)
    or a
    jp nz,sr_eval_ret
sr_gen:
    ld l,(ix+14)
    ld h,(ix+15)
    push hl
    ld l,(ix+6)
    ld h,(ix+7)
    push hl
    call _gen_moves
    pop bc
    pop bc
    ld (ix-2),l
    ld (ix-1),h
    ld a,(ix+14)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld e,l
    ld d,h
    add hl,hl
    add hl,hl
    add hl,de
    ld de,_mv_list
    add hl,de
    ld (ix-16),l
    ld (ix-15),h
    xor a
    ld (ix-12),a
sr_pass_loop:
    ld hl,0
    ld (ix-4),l
    ld (ix-3),h
sr_i_loop:
    ld l,(ix-4)
    ld h,(ix-3)
    ld e,(ix-2)
    ld d,(ix-1)
    call cmp_signed
    jp nc,sr_pass_next
    ld l,(ix-4)
    ld h,(ix-3)
    add hl,hl
    ld e,(ix-16)
    ld d,(ix-15)
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ex de,hl
    ld (ix-14),l
    ld (ix-13),h
    push hl
    call _move_order_score
    pop bc
    ld (ix-10),l
    ld (ix-9),h
    ld hl,0
    ld e,(ix-10)
    ld d,(ix-9)
    call cmp_signed
    jr c,sr_bs_pos
    ld a,(ix-12)
    or a
    jp z,sr_i_next
    ld a,(ix+12)
    or (ix+13)
    jp z,sr_i_next
    jr sr_legal
sr_bs_pos:
    ld a,(ix-12)
    or a
    jp nz,sr_i_next
sr_legal:
    ld l,(ix+14)
    ld h,(ix+15)
    push hl
    ld l,(ix-14)
    ld h,(ix-13)
    push hl
    ld l,(ix+6)
    ld h,(ix+7)
    push hl
    call _move_legal
    pop bc
    pop bc
    pop bc
    ld a,h
    or l
    jp z,sr_i_next
    ld l,(ix-6)
    ld h,(ix-5)
    inc hl
    ld (ix-6),l
    ld (ix-5),h
    call sr_make
    ld l,(ix+14)
    ld h,(ix+15)
    inc hl
    push hl
    ld a,(ix+12)
    or (ix+13)
    jr z,sr_ply0
    ld l,(ix+12)
    ld h,(ix+13)
    dec hl
    jr sr_push_ply
sr_ply0:
    ld hl,0
sr_push_ply:
    push hl
    ld l,(ix+8)
    ld h,(ix+9)
    call neg_hl
    push hl
    ld l,(ix+10)
    ld h,(ix+11)
    call neg_hl
    push hl
    ld l,(ix+6)
    ld h,(ix+7)
    call neg_hl
    push hl
    ld l,(ix+4)
    ld h,(ix+5)
    dec hl
    push hl
    call _search
    pop bc
    pop bc
    pop bc
    pop bc
    pop bc
    pop bc
    call neg_hl
    ld (ix-10),l
    ld (ix-9),h
    call sr_unmake
    ld a,(ix+14)
    or (ix+15)
    jp nz,sr_compare
    ld a,(_root_noise)
    or a
    jp z,sr_compare
    call _rng_next
    ld a,h
    sub 128
    ld l,a
    add a,a
    sbc a,a
    ld h,a
    ld a,(_root_noise)
    rrca
    rrca
    rrca
    rrca
    and 15
    ld b,a
    ld de,0
sr_noise_mul:
    ld a,b
    or a
    jr z,sr_noise_shift
    ex de,hl
    add hl,de
    ex de,hl
    dec b
    jr sr_noise_mul
sr_noise_shift:
    ex de,hl
    sra h
    rr l
    sra h
    rr l
    sra h
    rr l
    ld e,(ix-10)
    ld d,(ix-9)
    add hl,de
    ld (ix-10),l
    ld (ix-9),h
sr_compare:
    ld l,(ix-8)
    ld h,(ix-7)
    ld e,(ix-10)
    ld d,(ix-9)
    call cmp_signed
    jp nc,sr_alpha
    ld a,(ix-10)
    ld (ix-8),a
    ld a,(ix-9)
    ld (ix-7),a
    ld a,(ix+14)
    or (ix+15)
    jp nz,sr_alpha
    ld a,(ix-14)
    ld (_root_best_mv),a
    ld a,(ix-13)
    ld (_root_best_mv+1),a
sr_alpha:
    ld l,(ix+10)
    ld h,(ix+11)
    ld e,(ix-10)
    ld d,(ix-9)
    call cmp_signed
    jp nc,sr_cutoff
    ld a,(ix-10)
    ld (ix+10),a
    ld a,(ix-9)
    ld (ix+11),a
sr_cutoff:
    ld l,(ix+10)
    ld h,(ix+11)
    ld e,(ix+8)
    ld d,(ix+9)
    call cmp_signed
    jp nc,sr_ret_best
    ld a,(ix+14)
    or (ix+15)
    jp nz,sr_i_next
    ld a,(_time_up)
    or a
    jp nz,sr_ret_best
sr_i_next:
    ld l,(ix-4)
    ld h,(ix-3)
    inc hl
    ld (ix-4),l
    ld (ix-3),h
    jp sr_i_loop
sr_pass_next:
    ld a,(ix-12)
    inc a
    ld (ix-12),a
    cp 2
    jp c,sr_pass_loop
    ld a,(ix+12)
    or (ix+13)
    jp z,sr_ret_best
    ld a,(ix-6)
    or (ix-5)
    jp nz,sr_half
    ld l,(ix+6)
    ld h,(ix+7)
    push hl
    call _king_sq
    pop bc
    push hl
    ld l,(ix+6)
    ld h,(ix+7)
    call neg_hl
    push hl
    call _attacked
    pop bc
    pop bc
    ld a,h
    or l
    jp z,sr_ret_zero
    ld l,(ix+12)
    ld h,(ix+13)
    ld de,30000
    add hl,de
    call neg_hl
    jp sr_ret_hl
sr_ret_zero:
    ld hl,0
    jp sr_ret_hl
sr_half:
    ld hl,(_halfmove)
    ld de,100
    call cmp_signed
    jp c,sr_ret_best
    ld hl,0
    jp sr_ret_hl
sr_ret_best:
    ld l,(ix-8)
    ld h,(ix-7)
sr_ret_hl:
    ex de,hl
    ld hl,16
    add hl,sp
    ld sp,hl
    pop ix
    ex de,hl
    ret
sr_evaluate:
    ld l,(ix+6)
    ld h,(ix+7)
    push hl
    call _evaluate
    pop bc
    ret
sr_make:
    ld l,(ix+14)
    ld h,(ix+15)
    push hl
    ld l,(ix-14)
    ld h,(ix-13)
    push hl
    ld l,(ix+6)
    ld h,(ix+7)
    push hl
    call _make_move
    pop bc
    pop bc
    pop bc
    ret
sr_unmake:
    ld l,(ix+14)
    ld h,(ix+15)
    push hl
    ld l,(ix-14)
    ld h,(ix-13)
    push hl
    ld l,(ix+6)
    ld h,(ix+7)
    push hl
    call _unmake_move
    pop bc
    pop bc
    pop bc
    ret
#endasm

/* lance do computador; niveis: 0-1 prof.1, 2-3 prof.2,
 * 4-7 prof.3, 8-9 prof.4 com teto de tempo; ruido nos
 * baixos; busca de capturas do nivel 6 em diante */
static unsigned int engine_move(int color, int for_hint)
{
    static const unsigned char depth_tab[10] =
        {1, 1, 2, 2, 3, 3, 3, 3, 4, 4};
    int depth = depth_tab[level], qd = 0;
    if (for_hint && depth > 3)
        depth = 3;
    if (level >= 6)
        qd = level >= 8 ? 3 : 2;
    root_noise = level == 0 ? 160 : level == 2 ? 60
        : level == 4 ? 25 : 0;
    nodes = 0;
    time_up = 0;
    root_best_mv = 0;
    node_deadline = depth == 4 ? ticks + 368U * 25U : 0;
    search(0, depth, -MATE_SCORE - 1000, MATE_SCORE + 1000,
           color, qd);
    return root_best_mv;
}

static int insufficient_material(void)
{
    int i, minors = 0;
    for (i = 0; i < 64; i++) {
        int t = ptype(board[i]);
        if (t == P_PAWN || t == P_ROOK || t == P_QUEEN)
            return 0;
        if (t == P_KNIGHT || t == P_BISHOP)
            minors++;
    }
    return minors <= 1;
}

static void setup_position(void)
{
    static const signed char back[8] =
        {4, 2, 3, 5, 6, 3, 2, 4};
    int i;
    for (i = 0; i < 64; i++)
        board[i] = 0;
    for (i = 0; i < 8; i++) {
        board[i] = back[i];
        board[8 + i] = 1;
        board[48 + i] = -1;
        board[56 + i] = (signed char)-back[i];
    }
    side = 1;
    castle = 15;
    ep_sq = -1;
    halfmove = 0;
    ply_count = 0;
    selected_sq = -1;
    last_from = -1;
    last_to = -1;
    hint_from = -1;
    hint_to = -1;
    game_result = 0;
    winner_side = 0;
    cursor_sq = human_side > 0 ? 12 : 52;
    flipped = human_side < 0 ? 1 : 0;
    in_check = 0;
    legal_count = 20;
}

static void mirror_score(void)
{
    int s = evaluate(human_side) >> 3;
    if (s < 0) s = 0;
    if (s > 255) s = 255;
    score = s;
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 = (unsigned char)hi_score;
}

/* pecas 9x9, desenho original (bit 8 = esquerda) */
static const unsigned int piece_glyph[6][9] = {
    {0x038, 0x07C, 0x07C, 0x038, 0x07C, 0x0FE, 0x0FE, 0x1FF, 0x1FF},   /* PAWN */
    {0x01C, 0x03E, 0x066, 0x042, 0x03C, 0x018, 0x038, 0x07C, 0x0FE},   /* KNIGHT */
    {0x010, 0x038, 0x07C, 0x06C, 0x07C, 0x038, 0x07C, 0x0FE, 0x1FF},   /* BISHOP */
    {0x0D6, 0x0D6, 0x0FE, 0x07C, 0x07C, 0x07C, 0x07C, 0x0FE, 0x1FF},   /* ROOK */
    {0x129, 0x1AB, 0x0FE, 0x07C, 0x07C, 0x038, 0x07C, 0x0FE, 0x1FF},   /* QUEEN */
    {0x010, 0x038, 0x010, 0x07C, 0x0FE, 0x0FE, 0x038, 0x0FE, 0x1FF},   /* KING */
};

static const char piece_letter[8] = " PNBRQK";

static void sq_name(char *dst, int sq)
{
    dst[0] = (char)('A' + (sq & 7));
    dst[1] = (char)('1' + (sq >> 3));
    dst[2] = 0;
}

static int disp_file(int sq)
{
    int f = sq & 7;
    return flipped ? 7 - f : f;
}
static int disp_rank(int sq)
{
    int r = sq >> 3;
    return flipped ? r : 7 - r;
}
static int sq_at_disp(int df, int dr)
{
    int f = flipped ? 7 - df : df;
    int r = flipped ? dr : 7 - dr;
    return r * 8 + f;
}

#ifndef SG6
#define SQ_PX 14
#define BOARD_OX 8
#define BOARD_OY 24

/* peca 9x9 em assembly: contorno expandido + preenchimento,
 * plot direto na VRAM (o laco em C levava segundos). */
static void piece_asm(int x, int y, int t, int fill, int outline);
#asm
plot_px:                ; A=x E=y C=cor; preserva BC,DE,HL,IX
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
    jr z,pp_noshift
pp_shift:
    sla c
    sla a
    dec d
    jr nz,pp_shift
pp_noshift:
    cpl
    ld (pp_mask),a
    ld a,c
    ld (pp_val),a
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
    ld a,(pp_mask)
    and b
    ld b,a
    ld a,(pp_val)
    or b
    ld (hl),a
    pop hl
    pop de
    pop bc
    ret
pp_mask: db 0
pp_val: db 0

_piece_asm:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (pc_outline),a
    ld a,(ix+6)
    ld (pc_fill),a
    ld a,(ix+8)
    dec a
    ld l,a
    ld h,0
    add hl,hl
    ld e,l
    ld d,h
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,de
    ld de,_piece_glyph
    add hl,de
    ld (pc_glyph),hl
    ld a,(ix+10)
    ld (pc_y),a
    ld a,(ix+12)
    ld (pc_x),a
    xor a
    ld (pc_pass),a
pc_pass_loop:
    xor a
    ld (pc_r),a
pc_row_loop:
    ld a,(pc_r)
    add a,a
    ld e,a
    ld d,0
    ld hl,(pc_glyph)
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ex de,hl
    ld a,(pc_pass)
    or a
    jr nz,pc_bits_ok
    ld e,l
    ld d,h
    add hl,hl
    ld a,l
    or e
    ld l,a
    ld a,h
    or d
    ld h,a
    srl d
    rr e
    ld a,l
    or e
    ld l,a
    ld a,h
    or d
    ld h,a
pc_bits_ok:
    ld (pc_bits),hl
    ld a,(pc_pass)
    or a
    ld hl,$0200
    jr z,pc_mask_ok
    ld hl,$0100
pc_mask_ok:
    ld (pc_mask),hl
    xor a
    ld (pc_c),a
pc_col_loop:
    ld a,(pc_pass)
    or a
    ld a,11
    jr z,pc_width_ok
    ld a,9
pc_width_ok:
    ld b,a
    ld a,(pc_c)
    cp b
    jr nc,pc_row_next
    ld hl,(pc_bits)
    ld de,(pc_mask)
    ld a,h
    and d
    jr nz,pc_plot
    ld a,l
    and e
    jr z,pc_col_next
pc_plot:
    ld a,(pc_x)
    ld b,a
    ld a,(pc_c)
    add a,b
    ld b,a
    ld a,(pc_pass)
    or a
    jr nz,pc_plot_x
    dec b
pc_plot_x:
    ld a,(pc_y)
    ld e,a
    ld a,(pc_r)
    add a,e
    ld e,a
    ld a,(pc_pass)
    or a
    ld a,(pc_outline)
    jr z,pc_plot_color
    ld a,(pc_fill)
pc_plot_color:
    ld c,a
    ld a,b
    call plot_px
pc_col_next:
    ld hl,(pc_mask)
    srl h
    rr l
    ld (pc_mask),hl
    ld a,(pc_c)
    inc a
    ld (pc_c),a
    jr pc_col_loop
pc_row_next:
    ld a,(pc_r)
    inc a
    ld (pc_r),a
    cp 9
    jp c,pc_row_loop
    ld a,(pc_pass)
    inc a
    ld (pc_pass),a
    cp 2
    jp c,pc_pass_loop
    pop ix
    ret
pc_x: db 0
pc_y: db 0
pc_fill: db 0
pc_outline: db 0
pc_pass: db 0
pc_r: db 0
pc_c: db 0
pc_glyph: dw 0
pc_bits: dw 0
pc_mask: dw 0
#endasm

static void draw_piece_px(int x, int y, signed char p)
{
    int fill = p > 0 ? C_WHITE : C_BLACK;
#ifdef MONO
    int outline = fill ? 0 : 3;
    fill = fill ? 3 : 0;
#else
    int outline = 1;
#endif
    piece_asm(x, y, ptype(p), fill, outline);
}

static void border_px(int x, int y, int w, int h, unsigned char c)
{
    rect(x, y, w, 2, c);
    rect(x, y + h - 2, w, 2, c);
    rect(x, y, 2, h, c);
    rect(x + w - 2, y, 2, h, c);
}
#endif /* !SG6 */

static void draw_square(int sq)
{
    int df = flipped ? 7 - (sq & 7) : sq & 7;
    int dr = flipped ? sq >> 3 : 7 - (sq >> 3);
    unsigned char sqc = ((sq & 7) + (sq >> 3)) & 1
        ? C_LIGHT : C_DARK;
    int border = -1;
    if (sq == selected_sq)
        border = C_SEL;
    if (sq == cursor_sq && game_state == 2)
        border = C_MARK;
#ifdef SG6
    {
        int ex = df * 6, ey = 6 + dr * 5;
        rect_el(ex, ey, 6, 5, sqc);
        if (board[sq] != 0) {
            char buf[2];
            buf[0] = piece_letter[ptype(board[sq])];
            buf[1] = 0;
            draw_text_xy(ex + 2, ey, buf,
                         board[sq] > 0 ? C_WHITE : C_BLACK, 1);
        }
        if (sq == last_from || sq == last_to)
            rect_el(ex, ey + 4, 6, 1, C_MARK);
        if (border >= 0) {
            rect_el(ex, ey, 6, 1, (unsigned char)border);
            rect_el(ex, ey + 4, 6, 1, (unsigned char)border);
            rect_el(ex, ey, 1, 5, (unsigned char)border);
            rect_el(ex + 5, ey, 1, 5, (unsigned char)border);
        }
    }
#else
    {
        int x = BOARD_OX + df * SQ_PX;
        int y = BOARD_OY + dr * SQ_PX;
        rect(x, y, SQ_PX, SQ_PX, sqc);
        if (sq == last_from || sq == last_to)
            rect(x, y + SQ_PX - 2, SQ_PX, 2, C_MARK);
        if (board[sq] != 0)
            draw_piece_px(x + 2, y + 2, board[sq]);
        if (border >= 0)
            border_px(x, y, SQ_PX, SQ_PX,
                      (unsigned char)border);
    }
#endif
}

static void draw_board(void)
{
    int sq;
    for (sq = 0; sq < 64; sq++)
        draw_square(sq);
#ifndef SG6
    {
        int df;
        for (df = 0; df < 8; df++) {
            char buf[2];
            buf[0] = (char)('A' + (sq_at_disp(df, 0) & 7));
            buf[1] = 0;
            draw_text_xy(BOARD_OX + df * SQ_PX + 5,
                         BOARD_OY + 8 * SQ_PX + 3, buf, C_TXT, 1);
            buf[0] = (char)('1' + (sq_at_disp(0, df) >> 3));
            draw_text_xy(1, BOARD_OY + df * SQ_PX + 4, buf,
                         C_TXT, 1);
        }
    }
#endif
}

static void txt_center1(int y, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) >> 1;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, c, 1);
#else
    int x = (128 - slen(s) * 4) >> 1;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, c, 1);
#endif
}

static const char *status1(void)
{
    if (game_result == 1) return "XEQUE-MATE!";
    if (game_result == 3) return "DESISTENCIA";
    if (game_result == 2) return "EMPATE";
    if (thinking) return "PENSANDO...";
    if (game_state == 4) return "PROMOCAO Q R B N";
    return side > 0 ? "BRANCAS JOGAM" : "PRETAS JOGAM";
}
static const char *status2(void)
{
    if (game_result == 1 || game_result == 3)
        return winner_side > 0 ? "BRANCAS VENCEM"
            : "PRETAS VENCEM";
    if (game_result == 2) return "PARTIDA EMPATADA";
    if (thinking) return side > 0 ? "BRANCAS" : "PRETAS";
    if (game_state == 4) return "ENTER = DAMA";
    if (mode == 1) return "2 JOGADORES";
    if (mode == 2) return "CPU X CPU";
    return side == human_side ? "SUA VEZ" : "COMPUTADOR";
}

static void draw_scene(void)
{
    char buf[32], a[4], b[4];
    clear_screen();
#ifdef SG6
    txt_center1(0, "SUPER CHESS", C_TXT);
    draw_board();
    draw_text_xy(48, 8, side > 0 ? "BRAN" : "PRET", C_TXT, 1);
    if (in_check && game_result == 0)
        draw_text_xy(48, 14, "XEQUE", C_MARK, 1);
    if (thinking)
        draw_text_xy(48, 20, "PENSA", C_TXT, 1);
    if (game_result == 1)
        draw_text_xy(48, 20, "MATE!", C_MARK, 1);
    if (game_result == 2)
        draw_text_xy(48, 20, "EMPATE", C_MARK, 1);
    if (last_from >= 0) {
        sq_name(a, last_from);
        sq_name(b, last_to);
        scopy(buf, a);
        scat(buf, b);
        draw_text_xy(48, 26, buf, C_TXT, 1);
    }
    scopy(buf, "NIV");
    buf[3] = (char)('0' + level);
    buf[4] = 0;
    draw_text_xy(48, 32, buf, C_TXT, 1);
    if (game_state == 4)
        draw_text_xy(48, 38, "QRBN", C_MARK, 1);
#else
    txt_center1(2, "SUPER CHESS", C_TXT);
    scopy(buf, status1());
    if (game_result == 0 && game_state == 2 && in_check)
        scat(buf, " XEQUE!");
    txt_center1(10, buf, C_TXT);
    draw_board();
    txt_center1(150, status2(), C_TXT);
    scopy(buf, "NIVEL ");
    buf[6] = (char)('0' + level);
    buf[7] = 0;
    scat(buf, style ? " POSICIONAL" : " TATICO");
    if (last_from >= 0) {
        sq_name(a, last_from);
        sq_name(b, last_to);
        scat(buf, " ");
        scat(buf, a);
        scat(buf, "-");
        scat(buf, b);
    }
    txt_center1(159, buf, C_TXT);
    txt_center1(172, "O/P/Q/A CURSOR ENTER LANCE", C_TXT);
    txt_center1(181, "U DESFAZ N NOVO R DESISTE", C_TXT);
#endif
}

static void draw_title(void)
{
    char buf[16];
    const char *opts[4];
    int i;
    clear_screen();
    scopy(buf, "NIVEL ");
    buf[6] = (char)('0' + level);
    buf[7] = 0;
    scat(buf, " O/P");
    opts[0] = buf;
    opts[1] = style ? "T POSICIONAL" : "T TATICO";
    opts[2] = mode == 0 ? "V CONTRA CPU"
        : mode == 1 ? "V 2 JOGADORES" : "V CPU X CPU";
    opts[3] = human_side > 0 ? "C BRANCAS" : "C PRETAS";
    draw_line(0, "SUPER CHESS", C_TXT);
    draw_line(1, "ZX81 - 1982", C_MARK);
#ifdef SG6
    for (i = 0; i < 4; i++)
        draw_line(2 + i, opts[i], C_TXT);
    draw_line(7, "M COMECA", C_MARK);
#else
    {
        int j;
        static const signed char row[6] = {6, 5, 4, 3, 2, 1};
        for (j = 0; j < 2; j++)
            for (i = 0; i < 6; i++) {
                rect(19 + i * 16, 40 + j * 16, 14, 14,
                     (i + j) & 1 ? C_DARK : C_LIGHT);
                draw_piece_px(21 + i * 16, 42 + j * 16,
                              (signed char)(j ? -row[i] : row[i]));
            }
    }
    for (i = 0; i < 4; i++)
        txt_center1(82 + i * 10, opts[i], C_TXT);
    draw_line(8, "M COMECA", C_MARK);
    txt_center1(152, "FOGO = JOYSTICK", C_TXT);
    txt_center1(172, "DR MARCELO COELHO SILVA", C_TXT);
    txt_center1(181, "ADVOGADO OAB-ES 28266", C_TXT);
#endif
}

static void redraw_sfx(int kind)
{
    draw_scene();
    sfx(kind);
}
static void move_sfx(void)
{
    redraw_sfx(game_result == 1 ? 3 : in_check ? 2 : 0);
}

/* ---------------- fluxo da partida ------------------------------ */

static void update_status(void)
{
    in_check = attacked(king_sq(side), -side);
    legal_count = count_legal(side);
    if (legal_count == 0) {
        if (in_check) {
            game_result = 1;
            winner_side = -side;
        } else {
            game_result = 2;
            winner_side = 0;
        }
    } else if (halfmove >= 100 || insufficient_material()) {
        game_result = 2;
        winner_side = 0;
    }
    if (game_result != 0 && game_state == 2) {
        games++;
        game_state = 3;
    }
    mirror_score();
}

static void apply_game_move(unsigned int mv)
{
    int from = (int)(mv & 63);
    int to = (int)((mv >> 6) & 63);
    if (ply_count < MAXPLY) {
        hist_mv[ply_count] = mv;
        hist_ce[ply_count] = (unsigned char)(castle
            | ((ep_sq >= 0 ? (ep_sq & 7) + 1 : 0) << 4));
        hist_half[ply_count] = (unsigned char)halfmove;
    }
    make_move(0, mv, side);
    if (ply_count < MAXPLY)
        hist_cap[ply_count] = (unsigned char)(undo_cap[0] + 8);
    ply_count++;
    side = -side;
    last_from = from;
    last_to = to;
    selected_sq = -1;
    hint_from = -1;
    hint_to = -1;
    cursor_sq = to;
    update_status();
}

static void undo_one(void)
{
    int i;
    unsigned int mv;
    if (ply_count <= 0 || ply_count > MAXPLY)
        return;
    i = ply_count - 1;
    mv = hist_mv[i];
    undo_cap[0] = (signed char)(hist_cap[i] - 8);
    undo_castle[0] = (unsigned char)(hist_ce[i] & 15);
    undo_ep[0] = (hist_ce[i] >> 4)
        ? (signed char)(((side > 0) ? 40 : 16)
                        + (hist_ce[i] >> 4) - 1)
        : -1;
    undo_half[0] = hist_half[i];
    side = -side;
    unmake_move(0, mv, side);
    ply_count--;
    selected_sq = -1;
    hint_from = -1;
    hint_to = -1;
    game_result = 0;
    winner_side = 0;
    if (ply_count > 0) {
        last_from = (int)(hist_mv[ply_count - 1] & 63);
        last_to = (int)((hist_mv[ply_count - 1] >> 6) & 63);
    } else {
        last_from = -1;
        last_to = -1;
    }
    cursor_sq = (int)(mv & 63);
    in_check = attacked(king_sq(side), -side);
    legal_count = count_legal(side);
    mirror_score();
}

static int cpu_turn(void)
{
    if (game_result != 0)
        return 0;
    if (mode == 2)
        return 1;
    if (mode == 0 && side != human_side)
        return 1;
    return 0;
}

/* tenta lance humano from->to com promocao promo (0 = nao
 * informada). Devolve 1 se jogou, 2 se precisa escolher
 * promocao, 0 se ilegal. */
static int try_human_move(int from, int to, int promo)
{
    int n = gen_moves(0, side), i, need_promo = 0;
    for (i = 0; i < n; i++) {
        unsigned int mv = mv_list[0][i];
        int mp = (int)((mv >> 12) & 7);
        if ((int)(mv & 63) != from || (int)((mv >> 6) & 63) != to)
            continue;
        if (mp != 0 && promo == 0) {
            need_promo = 1;
            continue;
        }
        if (mp != promo)
            continue;
        if (!move_legal(0, mv, side))
            return 0;
        apply_game_move(mv);
        return 1;
    }
    if (need_promo)
        return 2;
    return 0;
}

static void select_cursor(void)
{
    int r;
    if (selected_sq < 0) {
        if (pcolor(board[cursor_sq]) == side) {
            selected_sq = cursor_sq;
            redraw_sfx(0);
        } else {
            illegal++;
            redraw_sfx(1);
        }
        return;
    }
    if (cursor_sq == selected_sq) {
        selected_sq = -1;
        draw_scene();
        return;
    }
    if (pcolor(board[cursor_sq]) == side) {
        selected_sq = cursor_sq;
        redraw_sfx(0);
        return;
    }
    r = try_human_move(selected_sq, cursor_sq, 0);
    if (r == 2) {
        promo_from = selected_sq;
        promo_to = cursor_sq;
        game_state = 4;
        redraw_sfx(2);
    } else if (r == 1) {
        move_sfx();
    } else {
        illegal++;
        sfx_bad();
    }
}

static void move_cursor_disp(int ddf, int ddr)
{
    int old = cursor_sq;
    int df = disp_file(cursor_sq) + ddf;
    int dr = disp_rank(cursor_sq) + ddr;
    if (df < 0) df = 0;
    if (df > 7) df = 7;
    if (dr < 0) dr = 0;
    if (dr > 7) dr = 7;
    cursor_sq = sq_at_disp(df, dr);
    if (cursor_sq != old) {
        draw_square(old);
        draw_square(cursor_sq);
    }
}

static void do_undo(void)
{
    if (ply_count <= 0) {
        illegal++;
        sfx_bad();
        return;
    }
    game_state = 2;
    undo_one();
    if (mode == 0 && ply_count > 0 && side != human_side)
        undo_one();
    redraw_sfx(0);
}

static void start_game(void)
{
    setup_position();
    game_state = 2;
    mirror_score();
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

static void gaming_mode_init(void);
#asm
_gaming_mode_init:
    ld hl,$0100
    ld de,$0101
    ld bc,255
    ld (hl),$FF
    ldir
    ld a,1
    ld ($0104),a
    ld ($0105),a
    xor a
    ld ($0106),a
    ld hl,$010B
    ld ($0109),hl
    ld hl,$010B
    ld de,$010C
    ld bc,15
    ld (hl),0
    ldir
    ld a,$C9
    ld ($0120),a
    ld ($0130),a
    xor a
    ld ($0123),a
    ld ($0124),a
    ld ($0139),a
    ld ($0142),a
    ld ($014B),a
    ld ($015E),a
    ld hl,$8000
    ld ($0163),hl
    ld hl,$8200
    ld ($0165),hl
    ret
#endasm

int main(void)
{
    level = 3;
    human_side = 1;
    rng_state = 0xACE1U;
    setup_position();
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
        rng_state ^= (unsigned int)(ticks & 0xFF) + 1;
        if (game_state == 0) {
            if (ev_char == 'O') {
                if (level > 0) level--;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'P') {
                if (level < 9) level++;
                draw_title();
                sfx_ok();
            } else if (ev_char >= '0' && ev_char <= '8') {
                level = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'T') {
                style = style ? 0 : 1;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'V') {
                mode++;
                if (mode > 2) mode = 0;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'C') {
                human_side = -human_side;
                setup_position();
                draw_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_game();
            } else if (ev_char == '9') {
                /* fogo do joystick (tecla 9 divide a linha) */
                control_joystick_mode = 1;
                start_game();
            }
        } else if (game_state == 4) {
            int promo = 0;
            if (ev_char == 'Q' || ev_char == '[' || ev_char == '9')
                promo = P_QUEEN;
            else if (ev_char == 'R')
                promo = P_ROOK;
            else if (ev_char == 'B')
                promo = P_BISHOP;
            else if (ev_char == 'N')
                promo = P_KNIGHT;
            if (promo != 0) {
                game_state = 2;
                if (try_human_move(promo_from, promo_to, promo) == 1) {
                    redraw_sfx(3);
                } else {
                    illegal++;
                    redraw_sfx(1);
                }
            }
        } else if (game_state == 2 || game_state == 3) {
            if (game_state == 2 && cpu_turn()) {
                unsigned int mv;
                int i;
                thinking = 1;
                draw_scene();
                mv = engine_move(side, 0);
                thinking = 0;
                if (mv != 0) {
                    apply_game_move(mv);
                    move_sfx();
                } else {
                    update_status();
                    draw_scene();
                }
                if (mode == 2 && game_result == 0)
                    for (i = 0; i < 20; i++)
                        frame_wait();
            } else if (ev_char == 'N') {
                start_game();
            } else if (ev_char == 'U') {
                do_undo();
            } else if (game_state == 3
                       && (ev_char == 'M' || ev_char == '\\')) {
                game_state = 0;
                draw_title();
            } else if (game_state == 2) {
                if (control_joystick_mode) {
                    if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT))
                        move_cursor_disp(-1, 0);
                    else if ((input & MOVE_RIGHT)
                             && !(prev_joy & MOVE_RIGHT))
                        move_cursor_disp(1, 0);
                    else if ((input & MOVE_UP) && !(prev_joy & MOVE_UP))
                        move_cursor_disp(0, -1);
                    else if ((input & MOVE_DOWN)
                             && !(prev_joy & MOVE_DOWN))
                        move_cursor_disp(0, 1);
                    else if ((input & MOVE_FIRE)
                             && !(prev_joy & MOVE_FIRE))
                        select_cursor();
                } else if (ev_char == 'O')
                    move_cursor_disp(-1, 0);
                else if (ev_char == 'P')
                    move_cursor_disp(1, 0);
                else if (ev_char == 'Q')
                    move_cursor_disp(0, -1);
                else if (ev_char == 'A')
                    move_cursor_disp(0, 1);
                else if (ev_char == '[' || ev_char == 'M'
                         || ev_char == '\\')
                    select_cursor();
                else if (ev_char == 'R') {
                    game_result = 3;
                    winner_side = -side;
                    games++;
                    game_state = 3;
                    redraw_sfx(4);
                }
            }
        }
        frame_wait();
    }
    return 0;
}
