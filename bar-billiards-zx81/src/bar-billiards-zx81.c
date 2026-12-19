/*
 * BAR BILLIARDS ZX81 MC-1000 - conversao para o CCE MC-1000
 * ---------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Bar
 * Billiards para Sinclair ZX81 (Meow Micros, 1983, 16K) e
 * das regras publicas do jogo de mesa ingles: mesa de uma
 * so ponta, nove buracos na superficie (fileira do fundo
 * 30-20-10-20-30, diamante 50-100-50 e o 200 guardado
 * pelo pino preto), sete bolas brancas e uma vermelha
 * (vermelha vale o dobro), pinos brancos ao lado do 100,
 * tacadas sempre do D, serie (break) que continua
 * enquanto encaçapar, falta sem contato ou derrubando
 * pino branco perde a serie, derrubar o pino preto perde
 * o total e bola que volta para tras da linha de baulk
 * perde os pontos da tacada. Nenhuma ROM foi baixada e
 * nenhum codigo, desenho ou som do original foi copiado.
 * Adaptacoes declaradas no README (partida por numero de
 * tacadas em vez do relogio da mesa, 1 ou 2 jogadores).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 16 do conjunto ZX 81 - MC 1000. Nota de
 * catalogo: nao se confirmou um Pool para ZX81 (os Pool
 * da CDS e da Bug-Byte, 1983, sao do ZX Spectrum); este
 * classico ZX81 confirmado da mesma familia de mesa e
 * taco entra no lugar dele. Nao publicado no GitHub.
 * Motor no padrao das sequencias 01-15: modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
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
#define C_WALL    0
#define C_PADDLE  1
#define C_BALL    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PADDLE  0
#define C_BALL    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PADDLE  1
#define C_BALL    3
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

/* preenchimento por bytes (2 elementos por byte): o laco
 * elemento a elemento deixava o redesenho da mesa SG6 lento
 * demais para a mira responder as teclas */
static void rect_el(int ex, int ey, int ew, int eh, unsigned char c)
{
    int i, j;
    for (j = 0; j < eh; j++) {
        int y = ey + j;
        unsigned char *ptr;
        if (y < 0 || y >= 48)
            continue;
        ptr = sg_target + sg_row_off[y];
        for (i = 0; i < ew; i++) {
            int x = ex + i;
            unsigned char bit;
            if (x < 0 || x >= 64)
                continue;
            bit = (unsigned char)(1 << (5 - 2 * (y % 3)
                                        - (x & 1)));
            if (c >= 4)
                ptr[x >> 1] &= (unsigned char)~bit;
            else
                ptr[x >> 1] = (unsigned char)
                    ((ptr[x >> 1] & 0x3F) | bit | (c << 6));
        }
    }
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
 * Bar Billiards: mesa vertical de uma so ponta (D embaixo).
 * Coordenadas logicas 128x192 nas tres versoes (a RG6 dobra
 * cada pixel logico; a SG6 mapeia 2x4 logicos por elemento).
 * Posicoes das bolas em dezesseis avos de pixel, velocidades
 * em dezesseis avos de pixel por quadro (~30 fps), fisica em
 * 4 subpassos. Buracos: fundo 30-20-10-20-30, diamante
 * 50-100-50, 200 perto do D guardado pelo pino preto; pinos
 * brancos ao lado do 100. Vermelha vale o dobro. */

#if defined(SG6)
#define C_TABLE 0
#define C_CUSH  2
#define C_HOLE  4
#define C_WHITE 1
#define C_RED   3
#define C_PEGW  1
#define C_PEGB  2
#elif defined(MONO)
#define C_TABLE 1
#define C_CUSH  0
#define C_HOLE  0
#define C_WHITE 0
#define C_RED   0
#define C_PEGW  0
#define C_PEGB  0
#else
#define C_TABLE 0
#define C_CUSH  2
#define C_HOLE  2
#define C_WHITE 1
#define C_RED   3
#define C_PEGW  1
#define C_PEGB  3
#endif

#define TAB_L 14
#define TAB_R 113
#define TAB_T 24
#define TAB_B 180
#define BAULK_Y 164
#define CUE_Y 160
#define NBALLS 8
#define NHOLES 9
#define NPEGS 3

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
int players;                    /* 1 ou 2 */
int strikes_total;              /* tacadas por jogador */
int score[2];
int strikes_left[2];
int current_player;             /* 0 ou 1 */
int break_score;                /* serie em curso */
int shot_points;                /* pontos da tacada em curso */
int last_points;                /* pontos da ultima tacada */
int foul_code;                  /* 0 nenhuma 1 sem contato
                                   2 pino branco 3 pino preto
                                   4 volta ao baulk */
int phase;                      /* 0 mira 1 rolando 2 mensagem */
int aim_angle;                  /* -24..24 (passo de 2,5 graus) */
int power;                      /* 1..10 */
int cue_x;                      /* posicao da bola no D */
int cue_idx;                    /* indice da bola da tacada */
int cue_red;                    /* bola da tacada e a vermelha */
int contact_made;
int balls_on;                   /* bolas ativas na mesa */
int potted_total;
int hi_score, games, winner;    /* winner: 0, 1 ou 2 empate */
int paused;
int bx[NBALLS], by[NBALLS];     /* centro, pixels logicos */
int bvx[NBALLS], bvy[NBALLS];
int bactive[NBALLS], bred[NBALLS];

static int bx16[NBALLS], by16[NBALLS];
static int peg_down[NPEGS];
static int msg_timer;
static int roll_frames;
static int objects_at_shot;
static int was_front[NBALLS];
static int sfx_timer;
static char msg_text[24];

static const int hole_x[NHOLES] = {24, 44, 64, 84, 104,
                                   30, 98, 64, 64};
static const int hole_y[NHOLES] = {36, 36, 36, 36, 36,
                                   96, 96, 76, 118};
static const int hole_v[NHOLES] = {30, 20, 10, 20, 30,
                                   50, 50, 100, 200};
static const int peg_x[NPEGS] = {46, 82, 64};
static const int peg_y[NPEGS] = {76, 76, 127};
/* peg 2 = preto, guardando o 200; 0 e 1 = brancos do 100 */

static const int dir_x[49] = {
    -222,-216,-210,-203,-196,-189,-181,-173,-165,-156,-147,
    -138,-128,-118,-108,-98,-88,-77,-66,-55,-44,-33,-22,-11,
    0,11,22,33,44,55,66,77,88,98,108,118,128,138,147,156,
    165,173,181,189,196,203,210,216,222
};
static const int dir_y[49] = {
    -128,-138,-147,-156,-165,-173,-181,-189,-196,-203,-210,
    -216,-222,-227,-232,-237,-241,-244,-247,-250,-252,-254,
    -255,-256,-256,-256,-255,-254,-252,-250,-247,-244,-241,
    -237,-232,-227,-222,-216,-210,-203,-196,-189,-181,-173,
    -165,-156,-147,-138,-128
};

static void mirror_score(void)
{
    int v = score[0];
    if (score[1] > v)
        v = score[1];
    if (v > 255)
        *(volatile unsigned char *)0x0123 = 255;
    else
        *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(v >> 8);
}

/* som curto nao bloqueante no canal 0 */
static void blip(int period, int frames)
{
    ay_tone(0, period, 10);
    sfx_timer = frames;
}

#ifdef SG6
/* fonte mini 3x3 (desenho proprio do conjunto), p/ HUD SG6 */
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *t, unsigned char c)
{
    int r, col;
    for (; *t; t++) {
        const unsigned char *g = 0;
        if (*t >= 'A' && *t <= 'Z') g = mini[*t - 'A'];
        if (*t >= '0' && *t <= '9') g = mini[26 + *t - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void draw_pause(void)
{
#ifdef SG6
    mini_text(22, 24, "PAUSA", C_TXT);
#else
    draw_text_xy(54, 100, "PAUSA", C_TXT, 1);
#endif
}

static void draw_hud(void)
{
    char buf[40], num[10];
    rect(0, 0, 128, 18, C_BG);
#ifdef SG6
    scopy(buf, "P1 ");
    num_to_str(num, score[0]); scat(buf, num);
    if (players == 2) {
        scat(buf, " P2 ");
        num_to_str(num, score[1]); scat(buf, num);
    } else {
        scat(buf, " S");
        num_to_str(num, break_score); scat(buf, num);
    }
    mini_text(1, 0, buf, C_TXT);
#else
    scopy(buf, "P1 ");
    num_to_str(num, score[0]); scat(buf, num);
    scat(buf, "  P2 ");
    num_to_str(num, score[1]); scat(buf, num);
    scat(buf, "  SERIE ");
    num_to_str(num, break_score); scat(buf, num);
    draw_text_xy(2, 1, buf, C_TXT, 1);
    scopy(buf, "VEZ P");
    num_to_str(num, current_player + 1); scat(buf, num);
    scat(buf, " TAC ");
    num_to_str(num, strikes_left[current_player]);
    scat(buf, num);
    scat(buf, " FORCA ");
    num_to_str(num, power); scat(buf, num);
    if (cue_red)
        scat(buf, " VERM");
    draw_text_xy(2, 9, buf, C_TXT, 1);
#endif
}

static void draw_hole(int i)
{
    int x = hole_x[i], y = hole_y[i];
    rect(x - 3, y - 2, 7, 5, C_HOLE);
    rect(x - 2, y - 3, 5, 7, C_HOLE);
#ifndef SG6
    /* valor ao lado, so nos buracos do diamante e do 200 */
    if (i >= 5) {
        char num[6];
        num_to_str(num, hole_v[i]);
        draw_text_xy(x + 5, y - 2, num,
                     C_TXT, 1);
    }
#endif
}

static void draw_peg(int i)
{
    int x = peg_x[i], y = peg_y[i];
    unsigned char c;
    if (peg_down[i]) {
        rect(x - 3, y - 1, 7, 2, C_TABLE);
        rect(x - 1, y - 3, 3, 7, C_TABLE);
        return;
    }
    c = i == 2 ? C_PEGB : C_PEGW;
    rect(x - 1, y - 4, 3, 7, c);
    rect(x - 2, y - 5, 5, 2, c);
    rect(x - 2, y + 2, 5, 2, c);
}

static void draw_ball_at(int x, int y, int red, int erase)
{
    unsigned char c;
    if (erase) {
        rect(x - 3, y - 3, 7, 7, C_TABLE);
        return;
    }
    c = red ? C_RED : C_WHITE;
    rect(x - 2, y - 3, 5, 7, c);
    rect(x - 3, y - 2, 7, 5, c);
#ifndef SG6
    if (red) {
        /* cruz clara marca a vermelha tambem no mono */
        rect(x, y - 2, 1, 5, C_TABLE);
        rect(x - 2, y, 5, 1, C_TABLE);
    } else {
        rect(x - 1, y - 2, 2, 2, C_TABLE);
    }
#endif
}

static void draw_balls(void)
{
    int i;
    for (i = 0; i < NBALLS; i++)
        if (bactive[i])
            draw_ball_at(bx[i], by[i], bred[i], 0);
}

static void draw_features(void)
{
    int i;
    for (i = 0; i < NHOLES; i++)
        draw_hole(i);
    for (i = 0; i < NPEGS; i++)
        draw_peg(i);
}

static void draw_guide(int erase)
{
    int d, len, x, y;
    len = 16 + power * 4;
    for (d = 10; d < len; d += 5) {
        x = cue_x + dir_x[aim_angle + 24] * d / 256;
        y = CUE_Y + dir_y[aim_angle + 24] * d / 256;
        if (x > TAB_L && x < TAB_R && y > TAB_T)
            rect(x, y, 2, 2, erase ? C_TABLE : C_TXT);
    }
}

static void draw_baulk(void)
{
    int i;
    rect(TAB_L, BAULK_Y, TAB_R - TAB_L + 1, 1, C_TXT);
    for (i = -5; i <= 5; i++) {
        int x = 64 + i * 2;
        int dy = 10 - i * i * 10 / 25;
        rect(x, BAULK_Y - dy, 2, 1, C_TXT);
    }
    rect(63, 149, 3, 3, C_TXT);
}

static void draw_field(void)
{
    clear_screen();
    draw_hud();
    /* mesa e tabelas */
    rect(TAB_L - 4, TAB_T - 4, TAB_R - TAB_L + 9,
         TAB_B - TAB_T + 9, C_CUSH);
    rect(TAB_L, TAB_T, TAB_R - TAB_L + 1,
         TAB_B - TAB_T + 1, C_TABLE);
    draw_baulk();
    draw_features();
    draw_balls();
    if (phase == 0)
        draw_guide(0);
    if (phase == 2) {
#ifdef SG6
        mini_text((64 - slen(msg_text) * 4) / 2, 44,
                  msg_text, C_TXT);
#else
        rect(0, 182, 128, 10, C_BG);
        draw_text_xy((128 - slen(msg_text) * 4) / 2, 184,
                     msg_text, C_TXT, 1);
#endif
    }
}

/* redesenho incremental da mira: apaga guia e bola antigos
 * sem redesenhar a mesa inteira (essencial no SG6) */
static void redraw_aim(int old_x, int old_angle, int old_power)
{
    int cur_x = cue_x, cur_a = aim_angle, cur_p = power;
    cue_x = old_x;
    aim_angle = old_angle;
    power = old_power;
    draw_guide(1);
    draw_ball_at(old_x, CUE_Y, 0, 1);
    cue_x = cur_x;
    aim_angle = cur_a;
    power = cur_p;
    draw_baulk();
    draw_features();
    draw_balls();
    draw_guide(0);
    draw_hud();
}

static int red_on_table(void)
{
    int i;
    for (i = 0; i < NBALLS; i++)
        if (bactive[i] && bred[i])
            return 1;
    return 0;
}

static void count_balls(void)
{
    int i;
    balls_on = 0;
    for (i = 0; i < NBALLS; i++)
        if (bactive[i])
            balls_on++;
}

/* prepara a bola da tacada no D: branca do deposito, ou a
 * vermelha se escolhida e estiver no deposito; se todas as
 * 8 estao na mesa, recolhe a mais perto do baulk */
static void setup_cue(void)
{
    int i, slot = -1;
    for (i = 0; i < NPEGS; i++)
        peg_down[i] = 0;
    if (cue_red && red_on_table())
        cue_red = 0;
    for (i = 0; i < NBALLS; i++)
        if (!bactive[i]) {
            slot = i;
            break;
        }
    if (slot < 0) {
        int best_y = -1;
        for (i = 0; i < NBALLS; i++)
            if (bactive[i] && !bred[i] && by[i] > best_y) {
                best_y = by[i];
                slot = i;
            }
        if (slot < 0)
            slot = 0;
    }
    cue_idx = slot;
    bactive[slot] = 1;
    bred[slot] = cue_red;
    bx[slot] = cue_x;
    by[slot] = CUE_Y;
    bx16[slot] = cue_x * 16;
    by16[slot] = CUE_Y * 16;
    bvx[slot] = 0;
    bvy[slot] = 0;
    aim_angle = 0;
    power = 5;
    phase = 0;
    foul_code = 0;
    shot_points = 0;
    contact_made = 0;
    count_balls();
    draw_field();
}

static void setup_game(void)
{
    int i;
    for (i = 0; i < NBALLS; i++) {
        bactive[i] = 0;
        bred[i] = 0;
        bvx[i] = 0;
        bvy[i] = 0;
    }
    score[0] = 0;
    score[1] = 0;
    strikes_left[0] = strikes_total;
    strikes_left[1] = players == 2 ? strikes_total : 0;
    current_player = 0;
    break_score = 0;
    potted_total = 0;
    last_points = 0;
    winner = -1;
    paused = 0;
    cue_x = 64;
    cue_red = 0;
    game_state = 2;
    /* vermelha no ponto, entre o D e o pino preto */
    bactive[0] = 1;
    bred[0] = 1;
    bx[0] = 64;
    by[0] = 150;
    bx16[0] = 64 * 16;
    by16[0] = 150 * 16;
    mirror_score();
    setup_cue();
    sfx_enc();
}

static void end_game(void)
{
    games++;
    if (score[0] > hi_score)
        hi_score = score[0];
    if (score[1] > hi_score)
        hi_score = score[1];
    if (players == 1)
        winner = 0;
    else if (score[0] > score[1])
        winner = 0;
    else if (score[1] > score[0])
        winner = 1;
    else
        winner = 2;
    game_state = 3;
    mirror_score();
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (players == 1)
        draw_line(1, "SUA MESA", C_TXT);
    else if (winner == 2)
        draw_line(1, "EMPATE", C_TXT);
    else
        draw_line(1, winner == 0 ? "P1 VENCEU" : "P2 VENCEU",
                  C_TXT);
    {
        char buf[40], num[10];
        scopy(buf, "P1 ");
        num_to_str(num, score[0]); scat(buf, num);
        draw_line(3, buf, C_TXT);
        if (players == 2) {
            scopy(buf, "P2 ");
            num_to_str(num, score[1]); scat(buf, num);
            draw_line(4, buf, C_TXT);
        }
        scopy(buf, "RECORDE ");
        num_to_str(num, hi_score); scat(buf, num);
        draw_line(5, buf, C_TXT);
    }
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
    sfx_fanfare();
}

/* fecha a tacada: aplica serie/faltas, troca a vez se for
 * o caso e mostra a mensagem antes da proxima tacada */
static void resolve_shot(void)
{
    int pass_turn = 0;
    last_points = shot_points;
    if (foul_code == 3) {
        score[current_player] = 0;
        break_score = 0;
        scopy(msg_text, "PINO PRETO! 0");
        pass_turn = 1;
        sfx_doom();
    } else if (foul_code == 1 || foul_code == 2) {
        break_score = 0;
        scopy(msg_text, foul_code == 1 ?
              "FALTA CONTATO" : "PINO BRANCO! 0");
        pass_turn = 1;
        sfx_bad();
    } else if (foul_code == 4) {
        score[current_player] += break_score;
        break_score = 0;
        scopy(msg_text, "VOLTOU BAULK");
        pass_turn = 1;
        sfx_bad();
    } else if (shot_points > 0) {
        break_score += shot_points;
        scopy(msg_text, "ENCACAPOU +");
        {
            char num[8];
            num_to_str(num, shot_points);
            scat(msg_text, num);
        }
        sfx_ok();
    } else {
        score[current_player] += break_score;
        break_score = 0;
        scopy(msg_text, "SEM PONTO");
        pass_turn = 1;
    }
    mirror_score();
    /* fim da partida: guarda a serie e encerra */
    if (strikes_left[0] <= 0 && strikes_left[1] <= 0) {
        score[current_player] += break_score;
        break_score = 0;
        phase = 2;
        msg_timer = 45;
        draw_field();
        return;
    }
    if (pass_turn && players == 2) {
        int other = 1 - current_player;
        if (strikes_left[other] > 0)
            current_player = other;
    }
    phase = 2;
    msg_timer = 45;
    draw_field();
}

static void fire_shot(void)
{
    int speed = 28 + power * 8;
    strikes_left[current_player]--;
    objects_at_shot = balls_on - 1;
    {
        int i;
        for (i = 0; i < NBALLS; i++)
            was_front[i] = by[i] <= BAULK_Y;
    }
    contact_made = 0;
    foul_code = 0;
    shot_points = 0;
    bvx[cue_idx] = dir_x[aim_angle + 24] * speed / 256;
    bvy[cue_idx] = dir_y[aim_angle + 24] * speed / 256;
    phase = 1;
    roll_frames = 0;
    draw_field();
    blip(320, 2);
}

static int iabs(int v)
{
    return v < 0 ? -v : v;
}

/* um quadro de fisica com as bolas rolando */
static void roll_frame(void)
{
    int i, j, step, moving;
    /* apaga as bolas nas posicoes antigas */
    for (i = 0; i < NBALLS; i++)
        if (bactive[i])
            draw_ball_at(bx[i], by[i], bred[i], 1);
    for (step = 0; step < 4; step++) {
        for (i = 0; i < NBALLS; i++) {
            if (!bactive[i])
                continue;
            bx16[i] += bvx[i] / 4;
            by16[i] += bvy[i] / 4;
            bx[i] = bx16[i] / 16;
            by[i] = by16[i] / 16;
            /* tabelas */
            if (bx[i] < TAB_L + 3) {
                bx[i] = TAB_L + 3;
                bx16[i] = bx[i] * 16;
                if (bvx[i] < 0)
                    bvx[i] = -bvx[i] * 3 / 4;
            }
            if (bx[i] > TAB_R - 3) {
                bx[i] = TAB_R - 3;
                bx16[i] = bx[i] * 16;
                if (bvx[i] > 0)
                    bvx[i] = -bvx[i] * 3 / 4;
            }
            if (by[i] < TAB_T + 3) {
                by[i] = TAB_T + 3;
                by16[i] = by[i] * 16;
                if (bvy[i] < 0)
                    bvy[i] = -bvy[i] * 3 / 4;
            }
            if (by[i] > TAB_B - 3) {
                by[i] = TAB_B - 3;
                by16[i] = by[i] * 16;
                if (bvy[i] > 0)
                    bvy[i] = -bvy[i] * 3 / 4;
            }
            /* volta para tras da linha de baulk */
            if (was_front[i] && by[i] > BAULK_Y + 2
                && foul_code == 0)
                foul_code = 4;
            /* buracos */
            for (j = 0; j < NHOLES; j++) {
                int dx = bx[i] - hole_x[j];
                int dy = by[i] - hole_y[j];
                if (dx * dx + dy * dy <= 25) {
                    int v = hole_v[j];
                    if (bred[i])
                        v = v * 2;
                    shot_points += v;
                    potted_total++;
                    bactive[i] = 0;
                    bvx[i] = 0;
                    bvy[i] = 0;
                    blip(170, 3);
                    break;
                }
            }
            if (!bactive[i])
                continue;
            /* pinos */
            for (j = 0; j < NPEGS; j++) {
                int dx, dy;
                if (peg_down[j])
                    continue;
                dx = bx[i] - peg_x[j];
                dy = by[i] - peg_y[j];
                if (dx * dx + dy * dy <= 20) {
                    peg_down[j] = 1;
                    if (j == 2)
                        foul_code = 3;
                    else if (foul_code != 3)
                        foul_code = 2;
                    bvx[i] = -bvx[i] / 2;
                    bvy[i] = -bvy[i] / 2;
                    blip(700, 4);
                    break;
                }
            }
        }
        /* colisoes bola-bola: troca a componente normal */
        for (i = 0; i < NBALLS; i++) {
            if (!bactive[i])
                continue;
            for (j = i + 1; j < NBALLS; j++) {
                int dx, dy, d2, dvx, dvy, dot, p16;
                if (!bactive[j])
                    continue;
                dx = bx[j] - bx[i];
                dy = by[j] - by[i];
                d2 = dx * dx + dy * dy;
                if (d2 >= 36 || d2 == 0)
                    continue;
                dvx = bvx[i] - bvx[j];
                dvy = bvy[i] - bvy[j];
                dot = dvx * dx + dvy * dy;
                if (dot <= 0)
                    continue;
                if (i == cue_idx || j == cue_idx)
                    contact_made = 1;
                p16 = dot * 16 / d2;
                bvx[i] -= p16 * dx / 16;
                bvy[i] -= p16 * dy / 16;
                bvx[j] += p16 * dx / 16;
                bvy[j] += p16 * dy / 16;
                /* separa a sobreposicao */
                bx16[i] -= dx * 2;
                by16[i] -= dy * 2;
                bx16[j] += dx * 2;
                by16[j] += dy * 2;
                bx[i] = bx16[i] / 16;
                by[i] = by16[i] / 16;
                bx[j] = bx16[j] / 16;
                by[j] = by16[j] / 16;
                blip(256, 2);
            }
        }
    }
    /* atrito do pano */
    moving = 0;
    for (i = 0; i < NBALLS; i++) {
        if (!bactive[i])
            continue;
        bvx[i] -= bvx[i] / 32;
        bvy[i] -= bvy[i] / 32;
        if (bvx[i] > 0)
            bvx[i]--;
        else if (bvx[i] < 0)
            bvx[i]++;
        if (bvy[i] > 0)
            bvy[i]--;
        else if (bvy[i] < 0)
            bvy[i]++;
        if (iabs(bvx[i]) >= 4 || iabs(bvy[i]) >= 4)
            moving = 1;
        else {
            bvx[i] = 0;
            bvy[i] = 0;
        }
    }
    draw_features();
    draw_balls();
    roll_frames++;
    if (!moving || roll_frames > 900) {
        count_balls();
        if (!contact_made && objects_at_shot > 0
            && foul_code == 0)
            foul_code = 1;
        resolve_shot();
    }
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "BAR BILLIARDS", C_TXT);
    draw_line(1, "ZX81 16K", C_TXT);
    /* mesa de enfeite com buracos, pinos e bolas (no SG6
     * mais baixa e menor, para nao cobrir as linhas) */
#ifdef SG6
    rect(TAB_L - 4, 48, TAB_R - TAB_L + 9, 36, C_CUSH);
    rect(TAB_L, 52, TAB_R - TAB_L + 1, 28, C_TABLE);
    for (i = 0; i < NHOLES; i++) {
        int y = 52 + (hole_y[i] - TAB_T) / 6;
        rect(hole_x[i] - 3, y - 2, 7, 5, C_HOLE);
    }
    for (i = 0; i < NPEGS; i++) {
        int y = 52 + (peg_y[i] - TAB_T) / 6;
        rect(peg_x[i] - 1, y - 4, 3, 7,
             i == 2 ? C_PEGB : C_PEGW);
    }
    draw_ball_at(64, 72, 1, 0);
    draw_ball_at(56, 76, 0, 0);
#else
    rect(TAB_L - 4, 40, TAB_R - TAB_L + 9, 48, C_CUSH);
    rect(TAB_L, 44, TAB_R - TAB_L + 1, 40, C_TABLE);
    for (i = 0; i < NHOLES; i++) {
        int y = 44 + (hole_y[i] - TAB_T) / 4;
        rect(hole_x[i] - 3, y - 2, 7, 5, C_HOLE);
    }
    for (i = 0; i < NPEGS; i++) {
        int y = 44 + (peg_y[i] - TAB_T) / 4;
        rect(peg_x[i] - 1, y - 4, 3, 7,
             i == 2 ? C_PEGB : C_PEGW);
    }
    draw_ball_at(64, 76, 1, 0);
    draw_ball_at(56, 80, 0, 0);
#endif
    scopy(buf, players == 1 ? "1 JOG " : "2 JOG ");
    num_to_str(num, strikes_total); scat(buf, num);
    scat(buf, " TAC");
    draw_line(5, buf, C_TXT);
    draw_line(6, "1/2 JOG V TAC", C_TXT);
    draw_line(7, "M/FOGO COMECA H", C_TXT);
#ifndef SG6
    draw_text_xy(8, 184, "O/P MIRA Z/X BOLA Q/A FORCA",
                 C_TXT, 1);
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "ENCACAPE NOS 9", C_TXT);
    draw_line(2, "BURACOS 10-200", C_TXT);
    draw_line(3, "VERMELHA DOBRA", C_TXT);
    draw_line(4, "SERIE CONTINUA", C_TXT);
    draw_line(5, "PINO PRETO ZERA", C_TXT);
    draw_line(6, "O/P MIRA M TACA", C_TXT);
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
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
    players = 1;
    strikes_total = 12;
    score[0] = 0;
    score[1] = 0;
    strikes_left[0] = 12;
    strikes_left[1] = 0;
    current_player = 0;
    break_score = 0;
    shot_points = 0;
    last_points = 0;
    foul_code = 0;
    phase = 0;
    aim_angle = 0;
    power = 5;
    cue_x = 64;
    cue_idx = 1;
    cue_red = 0;
    contact_made = 0;
    balls_on = 0;
    potted_total = 0;
    hi_score = 0;
    games = 0;
    winner = -1;
    paused = 0;
    msg_timer = 0;
    sfx_timer = 0;
    msg_text[0] = 0;
    for (i = 0; i < NBALLS; i++) {
        bactive[i] = 0;
        bred[i] = 0;
        bx[i] = 0;
        by[i] = 0;
        bvx[i] = 0;
        bvy[i] = 0;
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
        int input;
        static int prev_input;
        static int aim_tick;
        poll_input();
        input = read_input();
        if (sfx_timer > 0 && --sfx_timer == 0)
            ay_tone(0, 0, 0);
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == '1' || ev_char == '2') {
                players = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'V') {
                strikes_total = strikes_total == 8 ? 12 :
                                strikes_total == 12 ? 16 : 8;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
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
            if (ev_char == 'T') {
                game_state = 0;
                ay_tone(0, 0, 0);
                draw_title();
            } else if (phase == 2) {
                if (--msg_timer <= 0) {
                    if (strikes_left[0] <= 0
                        && strikes_left[1] <= 0)
                        end_game();
                    else
                        setup_cue();
                }
            } else if (phase == 1) {
                if (ev_char == '[') {
                    paused = !paused;
                    if (paused)
                        draw_pause();
                    else
                        draw_field();
                } else if (!paused)
                    roll_frame();
            } else {
                /* mira: O/P ou joystick giram, Z/X movem a
                 * bola no D, Q/A ou cima/baixo a forca,
                 * R troca para a vermelha do deposito */
                int changed = 0;
                int old_x = cue_x;
                int old_a = aim_angle;
                int old_p = power;
                aim_tick++;
                if ((input & MOVE_LEFT) && aim_tick % 2 == 0
                    && aim_angle > -24) {
                    aim_angle--;
                    changed = 1;
                }
                if ((input & MOVE_RIGHT) && aim_tick % 2 == 0
                    && aim_angle < 24) {
                    aim_angle++;
                    changed = 1;
                }
                if (ev_char == 'Z' && cue_x > 52) {
                    cue_x -= 1;
                    bx[cue_idx] = cue_x;
                    bx16[cue_idx] = cue_x * 16;
                    changed = 1;
                }
                if (ev_char == 'X' && cue_x < 76) {
                    cue_x += 1;
                    bx[cue_idx] = cue_x;
                    bx16[cue_idx] = cue_x * 16;
                    changed = 1;
                }
                if (ev_char == 'Q' && power < 10) {
                    power++;
                    changed = 1;
                }
                if (ev_char == 'A' && power > 1) {
                    power--;
                    changed = 1;
                }
                if (control_joystick_mode
                    && (input & MOVE_UP)
                    && !(prev_input & MOVE_UP) && power < 10) {
                    power++;
                    changed = 1;
                }
                if (control_joystick_mode
                    && (input & MOVE_DOWN)
                    && !(prev_input & MOVE_DOWN) && power > 1) {
                    power--;
                    changed = 1;
                }
                if (ev_char == 'R'
                    && (cue_red || !red_on_table())) {
                    cue_red = !cue_red;
                    bred[cue_idx] = cue_red;
                    changed = 1;
                }
                if (changed)
                    redraw_aim(old_x, old_a, old_p);
                if (ev_char == 'M' || ev_char == '\\'
                    || ev_char == '[' || ev_char == '9'
                    || ((input & MOVE_FIRE)
                        && !(prev_input & MOVE_FIRE)))
                    fire_shot();
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
