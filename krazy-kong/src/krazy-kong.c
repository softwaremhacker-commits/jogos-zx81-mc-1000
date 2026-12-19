/*
 * KRAZY KONG MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do classico Krazy Kong
 * (PSS, 1983, para o Sinclair ZX81; clone de Donkey Kong): um
 * gorila no topo de uma estrutura de vigas inclinadas rola
 * barris que descem rolando de viga em viga; o heroi sobe pelas
 * escadas, pulando os barris (100 pontos) ou destruindo-os com
 * o martelo temporario (300 pontos, mas com ele nao da para
 * subir escada), ate resgatar a moca no topo antes que o bonus
 * acabe. Vidas, placar, vida extra a cada 10000 e fases cada
 * vez mais rapidas, com barris mais frequentes. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som do original foi
 * copiado: estrutura, sprites e sons sao originais, feitos para
 * o hardware do MC-1000. Sequencia 01 do conjunto
 * "Jogos ZX81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor reaproveitado dos portes provados (Freeway/H.E.R.O./
 * Pitfall!/Canyon Climber MC-1000, testados no MAME4droid):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada na partida, placar espelhado em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada.
 *  - Duas variantes do mesmo fonte (determinacao de 2026-12-18:
 *    fiel monocromatica E paralela colorida, por titulo):
 *    colorida (padrao): MC6847 em CG6, 128x192, 4 cores, VRAM em
 *    0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/azul/
 *    vermelho) - fundo azul da noite, vigas vermelhas com topo
 *    amarelo, escadas verdes e o gorila vermelho com rosto
 *    amarelo se destacam de relance. O CSS=1 (buff/ciano/
 *    magenta/laranja) daria fundo magenta e tiraria o verde das
 *    escadas.
 *    monocromatica fiel ao ZX81 (-DMONO): MC6847 em RG6/HGR,
 *    256x192, 1 bit/pixel, porta 0x80 = 0x9E (CSS=1: branco/
 *    preto). As coordenadas logicas continuam 128x192 e a camada
 *    de desenho dobra o x (cada pixel logico = 2 px RG6), entao
 *    logica, colisoes e save-under (4 bytes/linha) sao os mesmos
 *    nas duas; so plot/rect_fast, os sprites, o espelhamento do
 *    blit (reversao de bits) e os detalhes de cena mudam.
 *    semigrafica fiel-colorida de blocos (-DSG6): MC6847 em SG6,
 *    64x48 elementos, porta 0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1,
 *    CSS=0: verde/amarelo/azul/vermelho + preto), 512 bytes de
 *    VRAM, uma cor por celula de 2x3 elementos - a grade de
 *    blocos do ZX81 (32x24 celulas de 2x2) ja colorida. Fundo
 *    preto (elemento apagado), placar e titulo em letras de
 *    bloco (no MC-1000 de fabrica o A/S e global: nada de texto
 *    misturado com blocos). A cena estatica vive numa sombra de
 *    512 bytes e e copiada para a VRAM a cada quadro no lugar do
 *    save-under. SG4 (64x32) foi avaliado e descartado para este
 *    titulo: 32 linhas de elementos achatam heroi (2,3 elementos
 *    de altura), barril (1,3) e o espacamento das vigas (4,7),
 *    e as 8 cores nao compensam. O EMU1000 so renderiza SG4,
 *    entao a SG6 e conferida em harness proprio (tests/
 *    smoke_z80.py renderiza o SG6 pelo datasheet do MC6847),
 *    sem teste em hardware real.
 *  - Desenho incremental: cena desenhada uma vez por fase;
 *    dentro da fase so as entidades que mudam sao apagadas
 *    (save-under) e redesenhadas.
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura da matriz.
 *  - Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick (Q desce); M/espaco = teclado (Q sobe/pula,
 *    A desce, O/P lados, M/espaco pula). Sem isso Q geraria
 *    sobe+desce e cancelaria.
 *  - IRQ propria de 368 Hz so contando ticks; movimento
 *    compensado por dt (passos por quadro).
 *
 * Controles: O/P ou joystick correr; Q/I/cima sobre a escada
 * sobe, A/baixo desce; fora da escada Q/cima ou fogo pula.
 * Chegar a moca na viga do topo vence a fase.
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
#define COL_GREEN   0
#define COL_YELLOW  1
#define COL_BLUE    4           /* fundo: elemento apagado (preto) */
#define COL_RED     3
#define COL_STRIPE  4           /* faixa preta no tambor */
#define COL_FLAME_IN COL_YELLOW
#elif !defined(MONO)
#define COL_GREEN   0
#define COL_YELLOW  1
#define COL_BLUE    2
#define COL_RED     3
#define COL_STRIPE  COL_YELLOW  /* faixa clara sobre o tambor */
#define COL_FLAME_IN COL_GREEN  /* miolo da chama */
#else
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta).
 * COL_BLUE e o fundo nas duas variantes; o resto e tinta. */
#define COL_GREEN   0
#define COL_YELLOW  0
#define COL_BLUE    1
#define COL_RED     0
#define COL_STRIPE  1           /* faixa branca no tambor preto */
#define COL_FLAME_IN 1          /* miolo branco da chama preta */
#endif

#define HUD_H       14
#define HERO_W      10
#define HERO_H      14
#define NSCREEN     3
#define NGIRDER     6
#define NBARREL     6
#define NHAMMER     2

static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);
#ifdef SG6
static unsigned char sg_shadow[512];
static unsigned char *sg_target;
static void sg_plot_el(int ex, int ey, unsigned char c);
static void sg_text_el(int ex, int ey, const char *str,
                       unsigned char c, int scale);
static void sg_text_el_c(int ex, int ey, const char *str,
                         unsigned char c);
static void sg_num_el(int ex, int ey, unsigned int value,
                      int digits, unsigned char c);
#endif

#ifndef SG6
/* plot/rect_fast em assembly, reaproveitados do Freeway v2.
 * Servem as duas variantes: no RG6 cada pixel logico ocupa os
 * mesmos 2 bits (dobrado na horizontal), entao bx, deslocamento
 * e tabelas de mascara sao identicos; mudam so o padrao de
 * preenchimento (cor 2bpp x branco/preto) e o plot. */
#asm
_plot:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor
    and 3
    ld (plot_c),a
    ld l,(ix+6)         ; y
    ld h,(ix+7)
    ld (plot_y),hl
    ld l,(ix+8)         ; x
    ld h,(ix+9)
    ld (plot_x),hl
    pop ix
plot_core:
    ld hl,(plot_x)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 128
    ret nc
    ld hl,(plot_y)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 192
    ret nc
    ; p = $8000 + y*32 + x/4
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(plot_x)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
#ifdef MONO
    ; mascara = $C0 >> ((x&3)*2); cor 1 acende, 0 apaga os 2 bits
    ld a,(plot_x)
    and 3
    add a,a
    ld b,a
    ld a,$C0
    inc b
plot_msh:
    dec b
    jr z,plot_mdone
    srl a
    jr plot_msh
plot_mdone:
    ld b,a
    ld a,(plot_c)
    or a
    jr z,plot_off
    ld a,b
    or (hl)
    ld (hl),a
    ret
plot_off:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
    ret
#else
    ; shift = 6 - (x&3)*2 ; mascara = 3<<shift ; padrao = cor<<shift
    ld a,(plot_x)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,3
    ld c,a
    ld a,(plot_c)
    inc b
plot_shift:
    dec b
    jr z,plot_done
    sla c
    sla a
    jr plot_shift
plot_done:
    ld b,a              ; padrao
    ld a,c
    cpl
    and (hl)
    or b
    ld (hl),a
    ret
#endif
plot_x: dw 0
plot_y: dw 0
plot_c: db 0

rect_set_pat:
#ifdef MONO
    or a
    ld a,0
    jr z,rect_pat_done
    ld a,$FF
rect_pat_done:
    ld (rect_pat),a
    ret
#else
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
    ret
#endif

; span_small: retangulo pequeno com y/h ja validos; recorta so x.
; Entrada: span_x (dw, com sinal), span_y/w/h (db), rect_pat.
span_small:
    ld hl,(span_x)
    bit 7,h
    jr z,span_xok
    ld a,(span_w)
    ld e,a
    ld d,0
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld a,l
    ld (span_w),a
    ld hl,0
    ld (span_x),hl
span_xok:
    ld a,(span_x)
    cp 128
    ret nc
    ld b,a
    ld a,(span_w)
    or a
    ret z
    add a,b
    cp 129
    jr c,span_wok
    ld a,128
    sub b
    ld (span_w),a
span_wok:
    ld a,(span_x)
    ld b,a
    ld a,(span_w)
    add a,b
    dec a
    ld (span_x2),a
    ld a,b
    srl a
    srl a
    ld (span_bx),a
    ld a,(span_x2)
    srl a
    srl a
    ld c,a
    ld a,(span_bx)
    ld b,a
    ld a,c
    sub b
    ld (span_n),a
    ld a,(span_x)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m1tab
    add hl,de
    ld a,(hl)
    ld (rect_m1v),a
    ld a,(span_x2)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m2tab
    add hl,de
    ld a,(hl)
    ld (rect_m2v),a
    ld a,(rect_m1v)
    ld b,a
    cpl
    ld (rect_nm1),a
    ld a,(rect_pat)
    and b
    ld (rect_pat1),a
    ld a,(rect_m2v)
    ld b,a
    cpl
    ld (rect_nm2),a
    ld a,(rect_pat)
    and b
    ld (rect_pat2),a
    ld a,(rect_m1v)
    ld b,a
    ld a,(rect_m2v)
    and b
    ld b,a
    cpl
    ld (rect_nm),a
    ld a,(rect_pat)
    and b
    ld (rect_patm),a
    ld a,(span_y)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(span_bx)
    ld e,a
    ld d,0
    add hl,de
    ld a,(span_h)
    ld (span_rows),a
span_row:
    push hl
    ld a,(span_n)
    or a
    jr z,span_single
    ld a,(rect_nm1)
    and (hl)
    ld b,a
    ld a,(rect_pat1)
    or b
    ld (hl),a
    inc hl
    ld a,(span_n)
    dec a
    jr z,span_last
    ld b,a
    ld a,(rect_pat)
span_mid:
    ld (hl),a
    inc hl
    djnz span_mid
span_last:
    ld a,(rect_nm2)
    and (hl)
    ld b,a
    ld a,(rect_pat2)
    or b
    ld (hl),a
    jr span_next
span_single:
    ld a,(rect_nm)
    and (hl)
    ld b,a
    ld a,(rect_patm)
    or b
    ld (hl),a
span_next:
    pop hl
    ld de,32
    add hl,de
    ld a,(span_rows)
    dec a
    ld (span_rows),a
    jr nz,span_row
    ret
rect_pat: db 0
rect_pat1: db 0
rect_pat2: db 0
rect_patm: db 0
rect_m1v: db 0
rect_m2v: db 0
rect_nm1: db 0
rect_nm2: db 0
rect_nm: db 0
span_m1tab: db $FF,$3F,$0F,$03
span_m2tab: db $C0,$F0,$FC,$FF
span_x: dw 0
span_y: db 0
span_w: db 0
span_h: db 0
span_bx: db 0
span_x2: db 0
span_n: db 0
span_rows: db 0

_rect_fast:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    call rect_set_pat
    ld a,(ix+6)
    ld (span_h),a
    ld a,(ix+8)
    ld (span_w),a
    ld a,(ix+10)
    ld (span_y),a
    ld l,(ix+12)
    ld h,(ix+13)
    ld (span_x),hl
    pop ix
    jp span_small
#endasm

#endif /* !SG6: plot/rect_fast em assembly */


#ifdef SG6
/* ---------- desenho SG6: elementos 64x48, celula 2x3 ----------
 * Byte da celula: D7:D6 = cor (CSS=0), D5:D4 = par de cima,
 * D3:D2 = par do meio, D1:D0 = par de baixo; no par, o bit alto
 * e o elemento da esquerda. Elemento apagado = preto.
 * Coordenadas logicas 128x192 mapeiam ex = x/2, ey = y/4. */
static const unsigned int sg_row_off[48] = {
    0,0,0,32,32,32,64,64,64,96,96,96,128,128,128,160,160,160,
    192,192,192,224,224,224,256,256,256,288,288,288,320,320,320,
    352,352,352,384,384,384,416,416,416,448,448,448,480,480,480
};
/* mascara do elemento (esquerda, direita) por linha de elementos */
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

/* sg_plot_el em assembly: o C do sccz80 e lento demais para
 * ser chamado por elemento (titulo levava segundos) */
#asm
_sg_plot_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+9)         ; ex alto
    or a
    jr nz,sgpe_ret
    ld a,(ix+8)         ; ex
    cp 64
    jr nc,sgpe_ret
    ld b,a
    ld a,(ix+7)         ; ey alto
    or a
    jr nz,sgpe_ret
    ld a,(ix+6)         ; ey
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
    add hl,de           ; hl = celula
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
    ld b,(hl)           ; mascara do elemento
    pop hl
    ld a,(ix+4)         ; cor
    cp 4
    jr nc,sgpe_clear
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a             ; cor << 6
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

static void plot(int x, int y, unsigned char c)
{
    sg_plot_el(x >> 1, y >> 2, c);
}

static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
    int ex, ey, ex1, ex2, ey2;
    if (w <= 0 || h <= 0)
        return;
    ex1 = x >> 1; ey = y >> 2;
    ex2 = (x + w - 1) >> 1; ey2 = (y + h - 1) >> 2;
    if (ex1 < 0) ex1 = 0;
    if (ey < 0) ey = 0;
    if (ex2 > 63) ex2 = 63;
    if (ey2 > 47) ey2 = 47;
    for (; ey <= ey2; ey++) {
        unsigned char *row = sg_target + sg_row_off[ey];
        const unsigned char *mr = sg_mask[ey];
        for (ex = ex1; ex <= ex2; ex++) {
            unsigned char *p = row + (ex >> 1);
            unsigned char bit = mr[ex & 1];
            if (c >= 4)
                *p &= (unsigned char)~bit;
            else
                *p = (unsigned char)((*p & 0x3F) | (c << 6) | bit);
        }
    }
}
#endif

struct glyph { char ch; unsigned char rows[5]; };
static const struct glyph font[] = {
    {' ', {0,0,0,0,0}},
    {'0', {7,5,5,5,7}}, {'1', {2,6,2,2,7}}, {'2', {7,1,7,4,7}},
    {'3', {7,1,3,1,7}}, {'4', {5,5,7,1,1}}, {'5', {7,4,7,1,7}},
    {'6', {7,4,7,5,7}}, {'7', {7,1,2,2,2}}, {'8', {7,5,7,5,7}},
    {'9', {7,5,7,1,7}},
    {'A', {2,5,7,5,5}}, {'C', {3,4,4,4,3}},
    {'D', {6,5,5,5,6}}, {'E', {7,4,6,4,7}}, {'F', {7,4,6,4,4}},
    {'G', {3,4,5,5,3}}, {'H', {5,5,7,5,5}}, {'I', {7,2,2,2,7}},
    {'L', {4,4,4,4,7}},
    {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}}, {'O', {2,5,5,5,2}},
    {'P', {6,5,6,4,4}}, {'Q', {2,5,5,6,3}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'V', {5,5,5,5,2}}, {'Y', {5,5,2,2,2}}, {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}}, {'U', {5,5,5,5,7}}, {':', {0,2,0,2,0}},
    {'B', {6,5,6,5,6}}, {'J', {7,1,1,5,2}}, {'K', {5,5,6,5,5}},
    {'W', {5,5,7,7,5}}, {'X', {5,5,2,5,5}}, {'Z', {7,1,2,4,7}},
    {0, {0,0,0,0,0}}
};

static void draw_text(int x, int y, const char *s, unsigned char c, int scale)
{
    int r, col;
    const struct glyph *g;
    for (; *s; s++) {
        g = font;
        while (g->ch && g->ch != *s) g++;
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g->rows[r] & (4 >> col)) {
                    if (scale == 1)
                        plot(x + col, y + r, c);
                    else
                        rect_fast(x + col * scale, y + r * scale,
                             scale, scale, c);
                }
        x += 4 * scale;
    }
}

static int text_w(const char *s, int scale)
{
    return (int)strlen(s) * 4 * scale - scale;
}

static void draw_text_c(int y, const char *s, unsigned char c, int scale)
{
    draw_text((128 - text_w(s, scale)) / 2, y, s, c, scale);
}

static void draw_num(int x, int y, unsigned int value, int digits, unsigned char c)
{
    char buf[6];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c, 1);
}


/* sprites originais (mascara+dados, 2bpp CG6; na variante
 * MONO, 1bpp RG6 com cada pixel logico dobrado na horizontal:
 * amarelo vira branco, salvo encostando no transparente, onde
 * vira contorno preto; as demais cores viram preto) */
#ifndef MONO
static const unsigned char spr_hero_run1[] = { 0x03,0x01,0xFF,0x55,0xC0,0x40,0x0F,0x05,0xFF,0x55,0xF0,0x50,0x00,0x00,0xFF,0x55,0x00,0x00,0x00,0x00,0xFF,0x7D,0x00,0x00,0x03,0x03,0xFF,0xFF,0xC0,0xC0,0x0F,0x0F,0xFF,0xFF,0xF0,0xF0,0x0C,0x04,0xFF,0xFF,0x30,0x10,0x00,0x00,0xFF,0xFF,0x00,0x00,0x03,0x00,0xFF,0x00,0xC0,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x0F,0x00,0x00,0x00,0xF0,0x00,0x0F,0x00,0x00,0x00,0x3C,0x00,0x3F,0x00,0x00,0x00,0x0F,0x00,0x3F,0x3F,0x00,0x00,0x3F,0x3F }; /* 12x14 wb=3 */
static const unsigned char spr_hero_run2[] = { 0x03,0x01,0xFF,0x55,0xC0,0x40,0x0F,0x05,0xFF,0x55,0xF0,0x50,0x00,0x00,0xFF,0x55,0x00,0x00,0x00,0x00,0xFF,0x7D,0x00,0x00,0x03,0x03,0xFF,0xFF,0xC0,0xC0,0x0F,0x0F,0xFF,0xFF,0xF0,0xF0,0x0C,0x04,0xFF,0xFF,0x30,0x10,0x00,0x00,0xFF,0xFF,0x00,0x00,0x03,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x0F,0x0F,0xC3,0xC3,0xF0,0xF0 }; /* 12x14 wb=3 */
static const unsigned char spr_barrel[] = { 0x0F,0x0F,0xF0,0xF0,0x3F,0x35,0xFC,0x5C,0xFF,0xDF,0xFF,0xF7,0xFF,0xD5,0xFF,0x57,0xFF,0xD5,0xFF,0x57,0xFF,0xDF,0xFF,0xF7,0x3F,0x35,0xFC,0x5C,0x0F,0x0F,0xF0,0xF0 }; /* 8x8 wb=2 */
static const unsigned char spr_gorilla[] = { 0x00,0x00,0x0F,0x0F,0xFF,0xFF,0xF0,0xF0,0x00,0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x03,0x03,0xFF,0xF5,0xFF,0x55,0xFF,0x5F,0xC0,0xC0,0x0F,0x0F,0xFF,0x5F,0xFF,0x55,0xFF,0xF5,0xF0,0xF0,0x0F,0x0F,0xFF,0x55,0xFF,0x55,0xFF,0x55,0xF0,0xF0,0x3F,0x3F,0xFF,0x5F,0xFF,0xFF,0xFF,0xF5,0xFC,0xFC,0x3F,0x3D,0xFF,0x55,0xFF,0x55,0xFF,0x55,0xFC,0x7C,0xFF,0xFF,0xFF,0x55,0xFF,0xFF,0xFF,0xF5,0xFF,0x5F,0xFC,0xFC,0xFF,0xF5,0xFF,0x55,0xFF,0x5F,0x3F,0x3F,0xF0,0xF0,0xFF,0xFD,0xFF,0x55,0xFF,0x7F,0x0F,0x0F,0xF0,0xF0,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x0F,0x0F,0x30,0x30,0xFF,0xFD,0xFF,0x55,0xFF,0x7F,0x0C,0x0C,0x00,0x00,0xFF,0xF5,0xFF,0x55,0xFF,0x5F,0x00,0x00,0x00,0x00,0xFF,0xFD,0xFF,0x55,0xFF,0x7F,0x00,0x00,0x03,0x03,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xC0,0xC0,0x0F,0x0F,0xFC,0xFC,0x3C,0x3C,0x3F,0x3F,0xF0,0xF0,0x0F,0x0F,0xF0,0xF0,0x0F,0x0F,0x03,0x03,0xFC,0xFC,0x3F,0x3F,0xC0,0xC0,0x0F,0x0F,0x00,0x00,0xFF,0xFF }; /* 20x18 wb=5 */
static const unsigned char spr_girl[] = { 0x00,0x00,0xFF,0x55,0x00,0x00,0x03,0x01,0xFF,0x55,0xC0,0x40,0x03,0x01,0xFF,0xFF,0xC0,0x40,0x03,0x03,0xFF,0xFF,0xC0,0xC0,0x00,0x00,0xFF,0xFF,0x00,0x00,0x0F,0x0F,0xFF,0xFF,0xF0,0xF0,0x3F,0x3F,0xFF,0xFF,0xFC,0xFC,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFC,0xFC,0xFF,0xFF,0x3F,0x3F,0x00,0x00,0xFF,0xFF,0x00,0x00,0x03,0x03,0xC3,0xC3,0xC0,0xC0,0x03,0x03,0xC3,0xC3,0xC0,0xC0,0x03,0x03,0xC3,0xC3,0xC0,0xC0,0x0F,0x0F,0xC3,0xC3,0xF0,0xF0 }; /* 12x14 wb=3 */
static const unsigned char spr_hammer[] = { 0xFF,0x55,0xFF,0x55,0x00,0x00,0xFF,0x55,0xFF,0x55,0xC0,0x40,0xFF,0x55,0xFF,0x55,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x03,0x00,0xFC,0x00,0x00,0x00 }; /* 12x10 wb=3 */
#else
static const unsigned char spr_hero_run1[] = { 0x03,0x00,0xFF,0x00,0xC0,0x00,0x0F,0x00,0xFF,0xFF,0xF0,0x00,0x00,0x00,0xFF,0x3C,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xFF,0x00,0xC0,0x00,0x0F,0x00,0xFF,0x00,0xF0,0x00,0x0C,0x00,0xFF,0x00,0x30,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xFF,0x00,0xC0,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x0F,0x00,0x00,0x00,0xF0,0x00,0x0F,0x00,0x00,0x00,0x3C,0x00,0x3F,0x00,0x00,0x00,0x0F,0x00,0x3F,0x00,0x00,0x00,0x3F,0x00 }; /* 12x14 wb=3 mono */
static const unsigned char spr_hero_run2[] = { 0x03,0x00,0xFF,0x00,0xC0,0x00,0x0F,0x00,0xFF,0xFF,0xF0,0x00,0x00,0x00,0xFF,0x3C,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xFF,0x00,0xC0,0x00,0x0F,0x00,0xFF,0x00,0xF0,0x00,0x0C,0x00,0xFF,0x00,0x30,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x0F,0x00,0xC3,0x00,0xF0,0x00 }; /* 12x14 wb=3 mono */
static const unsigned char spr_barrel[] = { 0x0F,0x00,0xF0,0x00,0x3F,0x0F,0xFC,0xF0,0xFF,0x30,0xFF,0x0C,0xFF,0x3F,0xFF,0xFC,0xFF,0x3F,0xFF,0xFC,0xFF,0x30,0xFF,0x0C,0x3F,0x0F,0xFC,0xF0,0x0F,0x00,0xF0,0x00 }; /* 8x8 wb=2 mono */
static const unsigned char spr_gorilla[] = { 0x00,0x00,0x0F,0x00,0xFF,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xFF,0x0F,0xFF,0xFF,0xFF,0xF0,0xC0,0x00,0x0F,0x00,0xFF,0xF0,0xFF,0xFF,0xFF,0x0F,0xF0,0x00,0x0F,0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xF0,0x00,0x3F,0x00,0xFF,0xF0,0xFF,0x00,0xFF,0x0F,0xFC,0x00,0x3F,0x03,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFC,0xC0,0xFF,0x00,0xFF,0xFF,0xFF,0x00,0xFF,0x0F,0xFF,0x30,0xFC,0x00,0xFF,0x0F,0xFF,0xFF,0xFF,0xF0,0x3F,0x00,0xF0,0x00,0xFF,0x03,0xFF,0xFF,0xFF,0xC0,0x0F,0x00,0xF0,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0x0F,0x00,0x30,0x00,0xFF,0x03,0xFF,0xFF,0xFF,0xC0,0x0C,0x00,0x00,0x00,0xFF,0x0F,0xFF,0xFF,0xFF,0xF0,0x00,0x00,0x00,0x00,0xFF,0x03,0xFF,0xFF,0xFF,0xC0,0x00,0x00,0x03,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xC0,0x00,0x0F,0x00,0xFC,0x00,0x3C,0x00,0x3F,0x00,0xF0,0x00,0x0F,0x00,0xF0,0x00,0x0F,0x00,0x03,0x00,0xFC,0x00,0x3F,0x00,0xC0,0x00,0x0F,0x00,0x00,0x00,0xFF,0x00 }; /* 20x18 wb=5 mono */
static const unsigned char spr_girl[] = { 0x00,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xFF,0xFF,0xC0,0x00,0x03,0x00,0xFF,0x00,0xC0,0x00,0x03,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x0F,0x00,0xFF,0x00,0xF0,0x00,0x3F,0x00,0xFF,0x00,0xFC,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFC,0x00,0xFF,0x00,0x3F,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x03,0x00,0xC3,0x00,0xC0,0x00,0x0F,0x00,0xC3,0x00,0xF0,0x00 }; /* 12x14 wb=3 mono */
static const unsigned char spr_hammer[] = { 0xFF,0x00,0xFF,0x00,0x00,0x00,0xFF,0x3F,0xFF,0xFF,0xC0,0x00,0xFF,0x00,0xFF,0xF0,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x03,0x00,0xFC,0x00,0x00,0x00 }; /* 12x10 wb=3 mono */
#endif

static void blit_sprite(int x, int y, int wb, int h,
                        const unsigned char *spr, int mirror);
#ifndef SG6
#asm
_blit_sprite:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; mirror
    ld (bs_mirror),a
    ld l,(ix+6)         ; spr
    ld h,(ix+7)
    ld (bs_spr),hl
    ld a,(ix+8)         ; h
    ld (bs_h),a
    ld a,(ix+10)        ; wb
    ld (bs_wb),a
    ld l,(ix+12)        ; y
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(ix+14)        ; x
    ld b,a
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld (bs_dst),hl
    ld a,b
    and 3
    add a,a
    ld (bs_shift),a
    pop ix
bs_row:
    xor a
    ld (bs_pm),a
    ld (bs_pd),a
    ld (bs_col),a
bs_col_loop:
    xor a
    ld (bs_m),a
    ld (bs_d),a
    ld a,(bs_col)
    ld b,a
    ld a,(bs_wb)
    cp b
    jr z,bs_have
    jr c,bs_have
    ld a,(bs_mirror)
    or a
    jr z,bs_idx_ok
    ld a,(bs_wb)
    dec a
    sub b
    ld b,a
bs_idx_ok:
    ld a,b
    add a,a
    ld e,a
    ld d,0
    ld hl,(bs_spr)
    add hl,de
    ld a,(hl)
    ld (bs_m),a
    inc hl
    ld a,(hl)
    ld (bs_d),a
    ld a,(bs_mirror)
    or a
    jr z,bs_have
    ld a,(bs_m)
    call bs_mirror_byte
    ld (bs_m),a
    ld a,(bs_d)
    call bs_mirror_byte
    ld (bs_d),a
bs_have:
    ld a,(bs_shift)
    or a
    jr z,bs_noshift
    ld b,a
    ld a,(bs_m)
    call bs_shr
    ld c,a
    ld a,(bs_shift)
    ld b,a
    ld a,8
    sub b
    ld b,a
    ld a,(bs_pm)
    call bs_shl
    or c
    ld (bs_om),a
    ld a,(bs_shift)
    ld b,a
    ld a,(bs_d)
    call bs_shr
    ld c,a
    ld a,(bs_shift)
    ld b,a
    ld a,8
    sub b
    ld b,a
    ld a,(bs_pd)
    call bs_shl
    or c
    ld (bs_od),a
    jr bs_write
bs_noshift:
    ld a,(bs_m)
    ld (bs_om),a
    ld a,(bs_d)
    ld (bs_od),a
bs_write:
    ld a,(bs_om)
    or a
    jr z,bs_next
    ld hl,(bs_dst)
    ld a,(bs_col)
    ld e,a
    ld d,0
    add hl,de
    ld a,(bs_om)
    cpl
    and (hl)
    ld b,a
    ld a,(bs_od)
    or b
    ld (hl),a
bs_next:
    ld a,(bs_m)
    ld (bs_pm),a
    ld a,(bs_d)
    ld (bs_pd),a
    ld a,(bs_col)
    inc a
    ld (bs_col),a
    ld b,a
    ld a,(bs_wb)
    cp b
    jp nc,bs_col_loop
    ld hl,(bs_spr)
    ld a,(bs_wb)
    add a,a
    ld e,a
    ld d,0
    add hl,de
    ld (bs_spr),hl
    ld hl,(bs_dst)
    ld de,32
    add hl,de
    ld (bs_dst),hl
    ld a,(bs_h)
    dec a
    ld (bs_h),a
    jp nz,bs_row
    ret
bs_mirror_byte:
#ifdef MONO
    ; RG6 1bpp: reversao completa dos bits do byte
    ld b,8
    ld c,a
    xor a
bs_mir_bit:
    sla c
    rra
    djnz bs_mir_bit
    ret
#else
    ld b,a
    srl a
    srl a
    and $33
    ld c,a
    ld a,b
    sla a
    sla a
    and $CC
    or c
    rlca
    rlca
    rlca
    rlca
    ret
#endif
bs_shr:
    srl a
    djnz bs_shr
    ret
bs_shl:
    sla a
    djnz bs_shl
    ret
bs_dst: dw 0
bs_spr: dw 0
bs_wb: db 0
bs_h: db 0
bs_shift: db 0
bs_mirror: db 0
bs_col: db 0
bs_m: db 0
bs_d: db 0
bs_pm: db 0
bs_pd: db 0
bs_om: db 0
bs_od: db 0
#endasm
#endif /* !SG6: blit em assembly */




#ifdef SG6
/* blit SG6: padroes de elementos pre-computados dos sprites
 * (amostragem majoritaria do bloco logico 2x4, alinhamento
 * fixo; 0 = transparente, senao cor+1), com uma cor so por
 * entidade para nao brigar com o atributo da celula. A posicao
 * e quantizada
 * para a grade de elementos, sem morfismo entre quadros. */
static const unsigned char sg_pat_hero_run1[] = {0,2,2,2,2,0,0,2,2,2,2,0,0,2,2,2,2,2,2,2,0,0,2,2}; /* 6x4 */
static const unsigned char sg_pat_hero_run2[] = {0,2,2,2,2,0,0,2,2,2,2,0,0,2,2,2,2,2,0,0,2,2,2,2}; /* 6x4 */
static const unsigned char sg_pat_barrel[] = {2,2,2,2,2,0,0,2}; /* 4x2 */
static const unsigned char sg_pat_gorilla[] = {0,4,4,4,4,4,4,4,4,0,4,4,0,4,4,4,4,0,4,4,4,0,4,4,0,0,4,4,0,4,0,4,4,4,4,4,4,4,4,4,0,4,4,4,0,0,4,0,0,4}; /* 10x5 */
static const unsigned char sg_pat_girl[] = {0,4,4,4,4,0,4,4,4,4,4,4,0,4,4,4,4,0,0,4,4,4,4,0}; /* 6x4 */
static const unsigned char sg_pat_hammer[] = {2,2,2,2,2,0,0,0,2,0,0,0,0,2,2,2,0,0}; /* 6x3 */

static void blit_sprite(int x, int y, int wb, int h,
                        const unsigned char *spr, int mirror)
{
    const unsigned char *pat;
    int ew, eh, ex, ey;
    (void)wb; (void)h;
    if (spr == spr_hero_run1) {
        pat = sg_pat_hero_run1; ew = 6; eh = 4;
    } else if (spr == spr_hero_run2) {
        pat = sg_pat_hero_run2; ew = 6; eh = 4;
    } else if (spr == spr_barrel) {
        pat = sg_pat_barrel; ew = 4; eh = 2;
    } else if (spr == spr_gorilla) {
        pat = sg_pat_gorilla; ew = 10; eh = 5;
    } else if (spr == spr_girl) {
        pat = sg_pat_girl; ew = 6; eh = 4;
    } else {
        pat = sg_pat_hammer; ew = 6; eh = 3;
    }
    for (ey = 0; ey < eh; ey++)
        for (ex = 0; ex < ew; ex++) {
            unsigned char v = pat[ey * ew +
                                  (mirror ? ew - 1 - ex : ex)];
            if (v)
                sg_plot_el((x >> 1) + ex, (y >> 2) + ey,
                           (unsigned char)(v - 1));
        }
}

/* letras de bloco: glifo 3x5 da fonte, 1 elemento por pixel
 * (scale multiplica o bloco de cada pixel do glifo) */
static void sg_text_el_sp(int ex, int ey, const char *str,
                          unsigned char c, int scale, int spacing)
{
    int r, col, dx, dy;
    const struct glyph *g;
    for (; *str; str++) {
        g = font;
        while (g->ch && g->ch != *str) g++;
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g->rows[r] & (4 >> col)) {
                    int bx = ex + col * scale;
                    int by = ey + r * scale;
                    for (dy = 0; dy < scale; dy++)
                        for (dx = 0; dx < scale; dx++)
                            sg_plot_el(bx + dx, by + dy, c);
                }
        ex += spacing * scale;
    }
}

static void sg_text_el(int ex, int ey, const char *str,
                       unsigned char c, int scale)
{
    sg_text_el_sp(ex, ey, str, c, scale, 4);
}

/* compacto: glifos encostados, para linhas longas do titulo */
static void sg_text_el_c(int ex, int ey, const char *str,
                         unsigned char c)
{
    sg_text_el_sp(ex, ey, str, c, 1, 3);
}

static void sg_num_el(int ex, int ey, unsigned int value,
                      int digits, unsigned char c)
{
    char buf[6];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    sg_text_el(ex, ey, buf, c, 1);
}
#endif

#define AY_MIXER 0x5C
/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08 */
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
    {
        static const unsigned char keys[4][3] = {
            {0x7F, 0x02, MOVE_LEFT},   /* O */
            {0xFE, 0x04, MOVE_RIGHT},  /* P */
            {0xDF, 0x02, MOVE_FIRE},   /* M */
            {0xEF, 0x08, MOVE_FIRE}    /* espaco */
        };
        int i;
        input_fire_key = 0;
        for (i = 0; i < 4; i++)
            if (scan_line(keys[i][0]) & keys[i][1]) {
                input |= keys[i][2];
                if (keys[i][2] == MOVE_FIRE)
                    input_fire_key = 1;
            }
    }
    if (input_fire_key) input |= MOVE_FIRE;
    return input;
}


/* IRQ propria de 368 Hz, sem encadear a da ROM */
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
        if (++guard > 20000U) {
            next_frame = ticks;
            break;
        }
    }
}




/* ---------------- som (AY-3-8910) ----------------
 * Canal A: efeitos. Ruido no canal C: martelada.
 * Mixer 0x5C: IOA saida (bit6=1), IOB entrada (bit7=0), tom A
 * ligado, tons B/C desligados, ruido so no C. A varredura da
 * matriz reescreve este mesmo valor no reg7. */
static int sfx_frames;
static int sfx_kind; /*1 pulo 2 martelo pego 3 martelada 4 morte
                        5 barril pulado 6 resgate 7 barril novo*/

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
    sfx_frames = 0;
}

static void sound_off(void)
{
    ay_tone(0, 0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

static void sfx_start(int kind)
{
    sfx_kind = kind;
    if (kind == 1) sfx_frames = 10;
    else if (kind == 2) sfx_frames = 24;
    else if (kind == 3) sfx_frames = 10;
    else if (kind == 4) sfx_frames = 40;
    else if (kind == 5) sfx_frames = 14;
    else if (kind == 6) sfx_frames = 60;
    else sfx_frames = 8;
}

static void sfx_tick(int dt)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames -= dt;
    if (sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    } else if (sfx_kind == 1) {
        ay_tone(0, 60 + sfx_frames * 18, 10);          /* pulo */
    } else if (sfx_kind == 2) {
        ay_tone(0, 191 - ((24 - sfx_frames) / 6) * 32, 11);
    } else if (sfx_kind == 3) {
        ay_tone(0, 700, 12);                           /* martelada */
        ay_noise(4, 10);
    } else if (sfx_kind == 4) {
        ay_tone(0, 100 + (40 - sfx_frames) * 14, 12);  /* morte */
    } else if (sfx_kind == 5) {
        ay_tone(0, 255 - ((14 - sfx_frames) / 4) * 40, 11);
    } else if (sfx_kind == 6) {
        ay_tone(0, 255 - ((60 - sfx_frames) / 12) * 40, 11);
    } else {
        ay_tone(0, 600, 8);                            /* barril novo */
    }
}

/* ---------------- estado exposto (smoke test le pelo .map) ------- */
int hero_x, hero_y;
int hero_level;                 /* viga 0 (baixo) .. 5 (topo) */
int level_no;                   /* fase, comeca em 1 */
unsigned int score;
int lives;
int hero_state;                 /* 0 livre, 1 na escada */
int jumps_count;
int barrels_jumped;             /* barris pulados (+100) */
int barrels_smashed;            /* barris destruidos no martelo */
int deaths_count;
int phases_cleared;
int hammer_timer;               /* quadros restantes do martelo */
int bonus;                      /* bonus da fase, cai com o tempo */
int phase_speed;                /* passos de barril por quadro x10 */
int barrel_x[NBARREL], barrel_y[NBARREL], barrel_on[NBARREL];
int barrel_level[NBARREL], barrel_dir[NBARREL];
int invuln;
static int title_mode;

static unsigned int hi_score;
static int facing;
static int hero_vy;
static int air_vx;
static int grounded;
static int climb_ladder;
static int frame_no;
static int run_anim;
static int rng_state;
static int spawn_timer;
static int spawn_interval;
static int barrel_acc;
static int barrel_fall[NBARREL];
static int barrel_vy[NBARREL];
static int barrel_scored[NBARREL];
static int ham_on[NHAMMER];
static int bonus_timer;
static int next_extra;

static const unsigned char girder_base[NGIRDER] =
    { 184, 156, 128, 100, 72, 44 };
static const signed char girder_dir[NGIRDER] =
    { -1, 1, -1, 1, -1, 1 };
static const unsigned char ladder_x[NGIRDER - 1] =
    { 104, 16, 104, 16, 104 };
static const unsigned char ham_x[NHAMMER] = { 58, 58 };
static const unsigned char ham_level[NHAMMER] = { 2, 4 };

/* altura dos pes sobre a viga inclinada (desce 8 px de ponta a
 * ponta, no sentido de girder_dir: e para la que o barril rola) */
static int feet_at(int level, int cx)
{
    int slope = (cx * 8) >> 7;
    if (girder_dir[level] > 0)
        return girder_base[level] - 4 + slope;
    return girder_base[level] + 4 - slope;
}

/* save-under: bytes da VRAM sob cada entidade, restaurados ao
 * apagar (desenho incremental). Slots: 0-5 barris, 6 heroi
 * (com o martelo por cima). */
#define NSAVE 7
static unsigned char save_mem[288];
static unsigned char *save_buf[NSAVE] = {
    save_mem, save_mem + 32, save_mem + 64, save_mem + 96,
    save_mem + 128, save_mem + 160, save_mem + 192
};
static unsigned char save_bx[NSAVE], save_y[NSAVE], save_h[NSAVE],
                     save_on[NSAVE];

static void save_under(int slot, int x, int y, int h)
{
#ifdef SG6
    (void)x; (void)y; (void)h;
    save_on[slot] = 1;
#else
    int bx = x >> 2, r;
    unsigned char *dst = save_buf[slot];
    const unsigned char *src;
    if (bx < 0) bx = 0;
    if (bx > 28) bx = 28;
    if (y < 0) y = 0;
    if (y + h > 192) h = 192 - y;
    save_bx[slot] = (unsigned char)bx;
    save_y[slot] = (unsigned char)y;
    save_h[slot] = (unsigned char)h;
    save_on[slot] = 1;
    src = (const unsigned char *)(0x8000 + y * 32 + bx);
    for (r = 0; r < h; r++, src += 32, dst += 4)
        memcpy(dst, src, 4);
#endif
}

static void restore_under(int slot)
{
    int r;
    unsigned char *dst;
    const unsigned char *src = save_buf[slot];
    if (!save_on[slot])
        return;
    save_on[slot] = 0;
    dst = (unsigned char *)(0x8000 + save_y[slot] * 32 +
                            save_bx[slot]);
    for (r = 0; r < save_h[slot]; r++, dst += 32, src += 4)
        memcpy(dst, src, 4);
}

static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7FFF) % n;
}

static void add_score(int points)
{
    score = (unsigned int)((int)score + points);
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {     /* vida extra a cada 10000 */
        next_extra += 10000;
        if (lives < 6)
            lives++;
        sfx_start(2);
    }
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 100 > 255 ? 255 : score / 100);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 100 > 255 ? 255 : hi_score / 100);
}

static void setup_phase(void)
{
    int i;
    for (i = 0; i < NBARREL; i++) {
        barrel_on[i] = 0;
        barrel_y[i] = -16;
        barrel_fall[i] = 0;
    }
    for (i = 0; i < NHAMMER; i++)
        ham_on[i] = 1;
    phase_speed = 10 + (level_no - 1) * 2;
    if (phase_speed > 18)
        phase_speed = 18;
    spawn_interval = 150 - (level_no - 1) * 15;
    if (spawn_interval < 80)
        spawn_interval = 80;
    spawn_timer = 50;
    barrel_acc = 0;
}

static void clear_barrels(void)
{
    int i;
    for (i = 0; i < NBARREL; i++) {
        barrel_on[i] = 0;
        barrel_y[i] = -16;
        barrel_fall[i] = 0;
    }
    spawn_timer = 50;
}

/* ---------------- HUD e cena ---------------- */
static int hud_score, hud_lives, hud_level, hud_bonus, hud_hammer;

static void draw_hud(int force)
{
    int i;
#ifdef SG6
    /* placar em letras de bloco (linhas de elementos 0-4,
     * separador na 5): pontos | vidas | bonus | fase.
     * Escrito na sombra; o erase_entities traz para a VRAM. */
    unsigned char *saved_target = sg_target;
    sg_target = sg_shadow;
    if (force) {
        memset(sg_shadow, 0, 64);   /* linhas de elementos 0-5 */
        hud_score = hud_lives = hud_level = hud_bonus = -1;
        hud_hammer = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(0, 0, 40, 20, COL_BLUE);
        sg_num_el(0, 0, score, 5, COL_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(42, 0, 22, 20, COL_BLUE);
        for (i = 0; i < lives && i < 6; i++) {
            sg_plot_el(21 + i * 2, 1, COL_YELLOW);
            sg_plot_el(21 + i * 2, 2, COL_YELLOW);
            sg_plot_el(21 + i * 2, 3, COL_YELLOW);
        }
    }
    if (bonus != hud_bonus) {
        hud_bonus = bonus;
        rect_fast(66, 0, 30, 20, COL_BLUE);
        sg_num_el(33, 0, bonus > 0 ? bonus : 0, 4, COL_YELLOW);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(98, 0, 30, 20, COL_BLUE);
        sg_text_el(49, 0, "F", COL_YELLOW, 1);
        sg_num_el(53, 0, level_no, 2, COL_YELLOW);
    }
    {
        int hw = hammer_timer / 12;     /* barra do martelo */
        if (hw != hud_hammer) {
            hud_hammer = hw;
            for (i = 0; i < 20; i++)
                sg_plot_el(24 + i, 6, i < hw ? COL_RED : COL_GREEN);
        }
    }
    sg_target = saved_target;
    return;
#endif
    if (force) {
        rect_fast(0, 0, 128, HUD_H, COL_BLUE);
        rect_fast(0, HUD_H - 1, 128, 1, COL_GREEN);
        draw_text(2, 2, "PONTOS", COL_GREEN, 1);
        draw_text(2, 8, "FASE", COL_GREEN, 1);
        draw_text(62, 2, "VIDAS", COL_GREEN, 1);
        draw_text(62, 8, "BONUS", COL_GREEN, 1);
        hud_score = hud_lives = hud_level = hud_bonus = -1;
        hud_hammer = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(28, 2, 20, 5, COL_BLUE);
        draw_num(28, 2, score, 5, COL_YELLOW);
        mirror_score();
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(22, 8, 8, 5, COL_BLUE);
        draw_num(22, 8, level_no, 2, COL_YELLOW);
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(86, 1, 36, 6, COL_BLUE);
        for (i = 0; i < lives; i++) {
            if (i < 6) {
                rect_fast(86 + i * 6, 2, 4, 2, COL_YELLOW);
                rect_fast(86 + i * 6, 4, 4, 2, COL_RED);
            }
        }
    }
    if (bonus != hud_bonus) {
        hud_bonus = bonus;
        rect_fast(86, 8, 18, 5, COL_BLUE);
        draw_num(86, 8, bonus > 0 ? bonus : 0, 4, COL_YELLOW);
    }
    {
        int hw = hammer_timer / 12;     /* barra do martelo */
        if (hw != hud_hammer) {
            hud_hammer = hw;
            rect_fast(108, 8, 20, 5, COL_BLUE);
            if (hw > 0)
                rect_fast(108, 9, hw > 20 ? 20 : hw, 3, COL_RED);
        }
    }
}

/* cena inteira: so na troca de fase / renascimento */
static void draw_scene(void)
{
    int i, x, y;
    for (i = 0; i < NSAVE; i++)
        save_on[i] = 0;         /* cena nova: nada a apagar */
#ifdef SG6
    sg_target = sg_shadow;
    memset(sg_shadow, 0, 512);
#endif
    draw_hud(1);
#ifndef SG6
    rect_fast(0, HUD_H, 128, 192 - HUD_H, COL_BLUE);     /* fundo */
#endif
#if !defined(MONO) && !defined(SG6)
    for (i = 0; i < 24; i++) {                           /* estrelas */
        x = (i * 37 + 11) & 127;
        y = HUD_H + 4 + ((i * 53) % 160);
        plot(x, y, (i & 1) ? COL_GREEN : COL_YELLOW);
    }
#endif
#ifdef SG6
    /* vigas de blocos: 2 linhas de elementos, rebites amarelos */
    for (i = 0; i < NGIRDER; i++) {
        for (x = 0; x < 64; x++) {
            int ey = feet_at(i, x * 2 + 1) >> 2;
            sg_plot_el(x, ey, COL_RED);
            sg_plot_el(x, ey + 1, COL_RED);
        }
    }
#else
    /* vigas inclinadas com rebites: escrita direta na VRAM,
     * um byte por coluna de 4 px (topo amarelo, corpo vermelho) */
    for (i = 0; i < NGIRDER; i++) {
        for (x = 0; x < 32; x++) {
            int f = feet_at(i, x * 4 + 2);
            unsigned char *p =
                (unsigned char *)(0x8000 + f * 32 + x);
#ifdef MONO
            p[0] = 0x00;                /* viga preta macica */
            p[32] = 0x00;
            p[64] = (x & 3) == 1 ? 0x18 : 0x00;  /* rebite branco */
            p[96] = 0x00;
#else
            p[0] = 0x55;                /* topo amarelo */
            p[32] = 0xFF;               /* corpo vermelho */
            p[64] = (x & 3) == 1 ? 0xFC : 0xFF;  /* rebite verde */
            p[96] = 0xFF;
#endif
        }
    }
#endif
    /* escadas entre vigas vizinhas */
    for (i = 0; i < NGIRDER - 1; i++) {
        int lx = ladder_x[i];
        int lb = feet_at(i, lx + 4);
        int lt = feet_at(i + 1, lx + 4);
        rect_fast(lx, lt, 1, lb - lt, COL_GREEN);
        rect_fast(lx + 7, lt, 1, lb - lt, COL_GREEN);
        for (y = lt + 3; y < lb; y += 6)
#ifdef SG6
            rect_fast(lx, y, 8, 1, COL_GREEN);
#else
            rect_fast(lx, y, 8, 1, COL_YELLOW);
#endif
    }
    /* tambor de oleo no pe da viga de baixo, com chama */
    rect_fast(2, 176, 10, 12, COL_RED);
    rect_fast(2, 179, 10, 1, COL_STRIPE);
    rect_fast(2, 184, 10, 1, COL_STRIPE);
    rect_fast(5, 169, 4, 7, COL_YELLOW);
    rect_fast(6, 166, 2, 4, COL_FLAME_IN);
    /* gorila no topo e a moca ao lado */
    blit_sprite(2, feet_at(5, 12) - 18, 5, 18, spr_gorilla, 0);
    blit_sprite(34, feet_at(5, 40) - HERO_H, 3, HERO_H, spr_girl, 0);
    /* martelos esperando */
    for (i = 0; i < NHAMMER; i++)
        if (ham_on[i])
            blit_sprite(ham_x[i],
                        feet_at(ham_level[i], ham_x[i] + 6) - 10,
                        3, 10, spr_hammer, 0);
#ifdef SG6
    memcpy((void *)0x8000, sg_shadow, 512);
    sg_target = (unsigned char *)0x8000;
#endif
}

/* ---------------- entidades: apagar / desenhar ------------------- */
static void erase_entities(void)
{
#ifdef SG6
    memcpy((void *)0x8000, sg_shadow, 512);
#else
    int slot;
    for (slot = NSAVE - 1; slot >= 0; slot--)
        restore_under(slot);
#endif
}

static void draw_entities(void)
{
    int i, hx;
    /* braco do gorila e coracao da moca, animados sobre o fundo */
#ifdef SG6
    if (title_mode)
        return;
    rect_fast(22, 32, 6, 12, COL_BLUE);
    if ((frame_no >> 3) & 1) {
        rect_fast(22, 32, 2, 8, COL_RED);       /* braco levantado */
        rect_fast(20, 32, 6, 4, COL_RED);
    } else {
        rect_fast(22, 40, 6, 4, COL_RED);       /* braco rolando */
    }
    if ((frame_no >> 4) & 1)
        rect_fast(48, 24, 2, 4, COL_RED);
    else
        rect_fast(48, 24, 2, 4, COL_BLUE);
#else
    rect_fast(22, 19, 8, 11, COL_BLUE);
    if ((frame_no >> 3) & 1) {
        rect_fast(22, 20, 3, 7, COL_RED);       /* braco levantado */
        rect_fast(21, 18, 5, 3, COL_RED);
    } else {
        rect_fast(22, 26, 7, 3, COL_RED);       /* braco rolando */
        rect_fast(27, 25, 3, 4, COL_YELLOW);
    }
    if ((frame_no >> 4) & 1)
        rect_fast(48, 24, 3, 3, COL_RED);
    else
        rect_fast(48, 24, 3, 3, COL_BLUE);
#endif
    for (i = 0; i < NBARREL; i++)
        if (barrel_on[i]) {
            save_under(i, barrel_x[i] - 1, barrel_y[i], 8);
            blit_sprite(barrel_x[i], barrel_y[i], 2, 8, spr_barrel,
                        (frame_no >> 2) & 1);
        }
    if (invuln > 0) {
        if ((frame_no >> 2) & 1)
            return;                         /* piscada ao renascer */
    }
    hx = hero_x;
    if (hx < 1) hx = 1;
    if (hx > 117) hx = 117;
    save_under(6, hx - 1, hero_y - 10, HERO_H + 10);
    if (hammer_timer > 0) {
        int show = 1;
        if (hammer_timer < 60) {
            if ((frame_no >> 2) & 1)
                show = 0;                   /* pisca no fim */
        }
        if (show) {
            if ((frame_no >> 2) & 1)
                blit_sprite(hx + 2, hero_y - 10, 3, 10,
                            spr_hammer, 0);
            else
                blit_sprite(hx - 4, hero_y - 10, 3, 10,
                            spr_hammer, 1);
        }
    }
    if (hero_state == 1)
        blit_sprite(hx - 1, hero_y, 3, HERO_H, spr_hero_run2,
                    (frame_no >> 3) & 1);
    else if (!grounded)
        blit_sprite(hx - 1, hero_y, 3, HERO_H, spr_hero_run1,
                    facing < 0);
    else if (run_anim) {
        if ((frame_no >> 2) & 1)
            blit_sprite(hx - 1, hero_y, 3, HERO_H, spr_hero_run1,
                        facing < 0);
        else
            blit_sprite(hx - 1, hero_y, 3, HERO_H, spr_hero_run2,
                        facing < 0);
    } else
        blit_sprite(hx - 1, hero_y, 3, HERO_H, spr_hero_run2,
                    facing < 0);
}

static int boxes_overlap(int x1, int y1, int w1, int h1,
                         int x2, int y2, int w2, int h2)
{
    if (x1 >= x2 + w2) return 0;
    if (x2 >= x1 + w1) return 0;
    if (y1 >= y2 + h2) return 0;
    if (y2 >= y1 + h1) return 0;
    return 1;
}

/* ---------------- barris ---------------- */
static void spawn_barrel(void)
{
    int i, active = 0;
    int max_active = 3 + level_no;
    if (max_active > NBARREL)
        max_active = NBARREL;
    for (i = 0; i < NBARREL; i++)
        if (barrel_on[i])
            active++;
    if (active >= max_active)
        return;
    for (i = 0; i < NBARREL; i++)
        if (!barrel_on[i]) {
            barrel_on[i] = 1;
            barrel_level[i] = 5;
            barrel_dir[i] = 1;
            barrel_x[i] = 30;
            barrel_y[i] = feet_at(5, 34) - 8;
            barrel_fall[i] = 0;
            barrel_vy[i] = 0;
            barrel_scored[i] = 0;
            sfx_start(7);
            return;
        }
}

static void update_barrels(void)
{
    int i, steps, s;
    if (spawn_timer > 0)
        spawn_timer--;
    else {
        spawn_timer = spawn_interval + rnd(40);
        spawn_barrel();
    }
    barrel_acc += phase_speed;
    steps = barrel_acc / 10;
    barrel_acc -= steps * 10;
    for (s = 0; s < steps; s++) {
        for (i = 0; i < NBARREL; i++) {
            if (!barrel_on[i])
                continue;
            if (barrel_fall[i]) {
                int target;
                barrel_y[i] += barrel_vy[i];
                if ((frame_no & 1) == 0) {
                    if (barrel_vy[i] < 4)
                        barrel_vy[i]++;
                }
                target = feet_at(barrel_level[i] - 1,
                                 barrel_x[i] + 4);
                if (barrel_y[i] + 8 >= target) {
                    barrel_y[i] = target - 8;
                    barrel_level[i]--;
                    barrel_dir[i] = girder_dir[barrel_level[i]];
                    barrel_fall[i] = 0;
                    barrel_scored[i] = 0;
                }
            } else {
                barrel_x[i] += barrel_dir[i];
                barrel_y[i] =
                    feet_at(barrel_level[i], barrel_x[i] + 4) - 8;
                if (barrel_x[i] <= 4) {
                    if (barrel_level[i] == 0)
                        barrel_on[i] = 0;   /* caiu no tambor */
                    else {
                        barrel_x[i] = 4;
                        barrel_fall[i] = 1;
                        barrel_vy[i] = 1;
                    }
                }
                if (barrel_x[i] >= 116) {
                    if (barrel_level[i] == 0)
                        barrel_on[i] = 0;
                    else {
                        barrel_x[i] = 116;
                        barrel_fall[i] = 1;
                        barrel_vy[i] = 1;
                    }
                }
            }
        }
    }
}

/* ---------------- heroi ----------------
 * devolve: 0 normal, 1 morreu, 2 resgatou a moca */
static int update_hero(int input, int jump_edge)
{
    int cx = hero_x + HERO_W / 2;
    int feet = hero_y + HERO_H;
    int i;

    run_anim = 0;
    if (hero_state == 1) {                      /* na escada */
        int top_feet = feet_at(climb_ladder + 1, cx);
        int bot_feet = feet_at(climb_ladder, cx);
        if (input & MOVE_UP)
            hero_y -= 2;
        if (input & MOVE_DOWN)
            hero_y += 2;
        feet = hero_y + HERO_H;
        if (feet <= top_feet) {
            hero_y = top_feet - HERO_H;
            hero_level = climb_ladder + 1;
            hero_state = 0;
            grounded = 1;
            hero_vy = 0;
        } else if (feet >= bot_feet) {
            hero_y = bot_feet - HERO_H;
            hero_level = climb_ladder;
            hero_state = 0;
            grounded = 1;
            hero_vy = 0;
        } else if (jump_edge) {
            if (input & MOVE_FIRE) {            /* pula da escada */
                hero_state = 0;
                grounded = 0;
                hero_vy = -3;
                air_vx = 0;
                if (input & MOVE_LEFT) air_vx = -2;
                if (input & MOVE_RIGHT) air_vx = 2;
                jumps_count++;
                sfx_start(1);
            }
        }
        return 0;
    }

    /* entrar na escada: cima no pe dela, baixo no topo dela.
     * Com o martelo na mao nao da para subir (regra classica). */
    if (grounded) {
        if (hammer_timer <= 0) {
            if (input & MOVE_UP) {
                if (hero_level < NGIRDER - 1) {
                    i = hero_level;
                    if (cx >= ladder_x[i] - 2) {
                        if (cx <= ladder_x[i] + 10) {
                            hero_state = 1;
                            climb_ladder = i;
                            hero_x = ladder_x[i] - 1;
                            hero_y -= 2;
                            return 0;
                        }
                    }
                }
            }
            if (input & MOVE_DOWN) {
                if (hero_level > 0) {
                    i = hero_level - 1;
                    if (cx >= ladder_x[i] - 2) {
                        if (cx <= ladder_x[i] + 10) {
                            hero_state = 1;
                            climb_ladder = i;
                            hero_x = ladder_x[i] - 1;
                            hero_y += 2;
                            return 0;
                        }
                    }
                }
            }
        }
    }

    /* horizontal, seguindo a inclinacao da viga */
    {
        int vx = 0;
        if (input & MOVE_LEFT) { vx = -2; facing = -1; }
        if (input & MOVE_RIGHT) { vx = 2; facing = 1; }
        if (!grounded) {
            if (vx == 0)
                vx = air_vx;
        }
        if (vx != 0) {
            if (grounded)
                run_anim = 1;
        }
        hero_x += vx;
        if (hero_x < 0) hero_x = 0;
        if (hero_x > 118) hero_x = 118;
    }
    cx = hero_x + HERO_W / 2;
    if (grounded)
        hero_y = feet_at(hero_level, cx) - HERO_H;
    feet = hero_y + HERO_H;

    /* pulo (fora da escada) */
    if (jump_edge) {
        if (grounded) {
            grounded = 0;
            hero_vy = -3;
            air_vx = 0;
            if (input & MOVE_RIGHT) air_vx = 2;
            if (input & MOVE_LEFT) air_vx = -2;
            jumps_count++;
            sfx_start(1);
        }
    }

    if (!grounded) {
        int prev_feet = feet;
        int prev_head = hero_y;
        hero_y += hero_vy;
        if ((frame_no & 1) == 0) {
            if (hero_vy < 6)
                hero_vy++;
        }
        feet = hero_y + HERO_H;
        if (hero_vy >= 0) {                     /* pouso numa viga */
            for (i = NGIRDER - 1; i >= 0; i--) {
                int pf = feet_at(i, cx);
                if (prev_feet <= pf + 2) {
                    if (feet >= pf) {
                        hero_y = pf - HERO_H;
                        hero_level = i;
                        grounded = 1;
                        hero_vy = 0;
                        air_vx = 0;
                        feet = pf;
                        break;
                    }
                }
            }
        } else {                                /* teto: viga acima */
            for (i = 0; i < NGIRDER; i++) {
                int pf = feet_at(i, cx) + 4;
                if (prev_head >= pf) {
                    if (hero_y < pf) {
                        hero_y = pf;
                        hero_vy = 1;
                        break;
                    }
                }
            }
        }
    }
    feet = hero_y + HERO_H;
    if (feet > 196)
        return 1;

    /* martelos esperando */
    for (i = 0; i < NHAMMER; i++) {
        if (ham_on[i]) {
            if (hero_level == ham_level[i]) {
                if (boxes_overlap(hero_x, hero_y, HERO_W, HERO_H,
                                  ham_x[i],
                                  feet_at(ham_level[i],
                                          ham_x[i] + 6) - 10,
                                  12, 10)) {
                    ham_on[i] = 0;
                    hammer_timer = 240;         /* ~8 segundos */
                    rect_fast(ham_x[i] - 1,
                              feet_at(ham_level[i],
                                      ham_x[i] + 6) - 10,
                              14, 10, COL_BLUE);
#ifdef SG6
                    sg_target = sg_shadow;
                    rect_fast(ham_x[i] - 1,
                              feet_at(ham_level[i],
                                      ham_x[i] + 6) - 10,
                              14, 10, COL_BLUE);
                    sg_target = (unsigned char *)0x8000;
#endif
                    sfx_start(2);
                }
            }
        }
    }

    /* resgate: chegar a moca na viga do topo */
    if (grounded) {
        if (hero_level == 5) {
            if (cx <= 50)
                return 2;
        }
    }

    /* barris: martelada, pulo por cima ou morte */
    for (i = 0; i < NBARREL; i++) {
        if (!barrel_on[i])
            continue;
        if (hammer_timer > 0) {
            if (boxes_overlap(hero_x - 4, hero_y - 10,
                              HERO_W + 8, HERO_H + 10,
                              barrel_x[i], barrel_y[i], 8, 8)) {
                barrel_on[i] = 0;
                barrels_smashed++;
                add_score(300);
                sfx_start(3);
                continue;
            }
        }
        if (invuln <= 0) {
            if (boxes_overlap(hero_x + 1, hero_y + 2,
                              HERO_W - 2, HERO_H - 2,
                              barrel_x[i] + 1, barrel_y[i] + 1,
                              6, 7))
                return 1;
        }
        if (!grounded) {
            if (!barrel_scored[i]) {
                int bcx = barrel_x[i] + 4;
                if (cx >= bcx - 8) {
                    if (cx <= bcx + 8) {
                        if (feet <= barrel_y[i] + 2) {
                            if (feet > barrel_y[i] - 16) {
                                barrel_scored[i] = 1;
                                barrels_jumped++;
                                add_score(100);
                                sfx_start(5);
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

static void death_animation(void)
{
    int i;
    sfx_start(4);
    for (i = 0; i < 36; i++) {
        erase_entities();
        if (hero_y < 178)
            hero_y++;
        draw_entities();
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static void respawn(void)
{
    title_mode = 0;
    hero_x = 18;
    hero_level = 0;
    hero_y = feet_at(0, hero_x + HERO_W / 2) - HERO_H;
    facing = 1;
    hero_vy = 0;
    air_vx = 0;
    grounded = 1;
    hero_state = 0;
    hammer_timer = 0;
    invuln = 90;
    bonus = 4000;
    bonus_timer = 0;
    clear_barrels();
    draw_scene();
}

/* joga uma partida; devolve quando acabam as vidas */
static void play_game(void)
{
    int prev_input = 0xFFFF;

    score = 0;
    lives = 3;
    level_no = 1;
    jumps_count = 0;
    barrels_jumped = 0;
    barrels_smashed = 0;
    deaths_count = 0;
    phases_cleared = 0;
    next_extra = 10000;
    rng_state = (int)ticks | 1;
    setup_phase();
    respawn();

    while (lives > 0) {
        int input, dt, step, result = 0;
        unsigned int now = ticks;
        static unsigned int last_ticks;
        dt = (int)((now - last_ticks) / 12U);
        last_ticks = now;
        if (dt < 1) dt = 1;
        if (dt > 3) dt = 3;
        frame_no++;

        input = read_input();
        erase_entities();
        for (step = 0; step < dt; step++) {
            int jump_edge = 0;
            if (step == 0) {
                if (input & (MOVE_UP | MOVE_FIRE)) {
                    if (!(prev_input & (MOVE_UP | MOVE_FIRE)))
                        jump_edge = 1;
                }
            }
            if (result == 0)
                result = update_hero(input, jump_edge);
            update_barrels();
            if (invuln > 0)
                invuln--;
            if (hammer_timer > 0)
                hammer_timer--;
            if (result == 0) {
                bonus_timer++;
                if (bonus_timer >= 30) {        /* -100 por segundo */
                    bonus_timer = 0;
                    bonus -= 100;
                    if (bonus <= 0)
                        result = 1;             /* tempo esgotado */
                }
            }
        }
        prev_input = input;

        if (result == 2) {                      /* resgatou! */
            phases_cleared++;
            add_score(bonus > 0 ? bonus : 0);
            draw_entities();
            draw_hud(0);
            sfx_start(6);
            {
                int i;
                for (i = 0; i < 60; i++) {
                    erase_entities();
                    draw_entities();
                    sfx_tick(1);
                    frame_wait();
                    frame_no++;
                }
            }
            sound_off();
            level_no++;
            setup_phase();
            respawn();
            prev_input = 0xFFFF;
            continue;
        }
        if (result == 1) {                      /* morreu */
            lives--;
            deaths_count++;
            draw_hud(0);
            death_animation();
            if (lives <= 0)
                return;
            respawn();
            prev_input = 0xFFFF;
            continue;
        }
        draw_entities();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_title(void)
{
#ifdef SG6
    level_no = 1;
    score = 0;
    lives = 3;
    bonus = 4000;
    setup_phase();
    draw_scene();
    title_mode = 1;
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);          /* titulo em preto */
    sg_text_el(13, 1, "KRAZY", COL_YELLOW, 2);
    sg_text_el(17, 12, "KONG", COL_YELLOW, 2);
    if (hi_score > 0) {
        sg_text_el(10, 22, "RECORDE", COL_GREEN, 1);
        sg_num_el(39, 22, hi_score, 5, COL_YELLOW);
    } else
        sg_text_el(8, 22, "SALVE A MOCA", COL_GREEN, 1);
    sg_text_el(0, 28, "O P CORRE Q SOBE", COL_GREEN, 1);
    sg_text_el(4, 33, "A DESCE M PULA", COL_GREEN, 1);
    sg_text_el(12, 38, "DR MARCELO", COL_YELLOW, 1);
    sg_text_el(8, 43, "COELHO SILVA", COL_GREEN, 1);
    hero_x = 52;
    hero_level = 5;
    hero_y = feet_at(5, 57) - HERO_H;
    facing = 1;
    grounded = 1;
    hero_state = 0;
    invuln = 0;
    hammer_timer = 0;
    run_anim = 1;
    draw_entities();
    /* titulo vira a sombra: o erase do loop restaura ele */
    memcpy(sg_shadow, (void *)0x8000, 512);
    return;
#endif
    level_no = 1;
    score = 0;
    lives = 3;
    bonus = 4000;
    setup_phase();
    draw_scene();
    rect_fast(0, 0, 128, HUD_H, COL_BLUE);
    rect_fast(14, 50, 100, 66, COL_GREEN);
    rect_fast(16, 52, 96, 62, COL_BLUE);
#ifndef MONO
    draw_text_c(58, "KRAZY", COL_RED, 3);
    draw_text_c(76, "KONG", COL_RED, 3);
#endif
    draw_text_c(56, "KRAZY", COL_YELLOW, 3);
    draw_text_c(74, "KONG", COL_YELLOW, 3);
    draw_text_c(94, "MC-1000", COL_YELLOW, 2);
    draw_text_c(106, "SUBA E SALVE A MOCA", COL_GREEN, 1);
    hero_x = 58;
    hero_level = 2;
    hero_y = feet_at(2, 63) - HERO_H;
    facing = 1;
    grounded = 1;
    hero_state = 0;
    invuln = 0;
    hammer_timer = 0;
    run_anim = 1;
    draw_entities();
    rect_fast(0, 162, 128, 30, COL_BLUE);
    draw_text_c(166, "O P CORRE Q SOBE A DESCE", COL_GREEN, 1);
    draw_text_c(175, "M OU ESPACO PULA", COL_GREEN, 1);
    draw_text_c(184, "DR MARCELO COELHO SILVA", COL_YELLOW, 1);
    if (hi_score > 0) {
        draw_text(30, 152, "RECORDE", COL_GREEN, 1);
        draw_num(62, 152, hi_score, 5, COL_YELLOW);
    }
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    draw_title();
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE)) {
                control_joystick_mode =
                    input_fire_joy && !input_fire_key;
                return;
            }
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 3) == 0) {      /* anima gorila e heroi */
            erase_entities();
            draw_entities();
        }
        if ((frame_no & 15) == 0) {
#ifdef SG6
            unsigned char c = ((frame_no >> 4) & 1)
                ? COL_YELLOW : COL_GREEN;
            sg_target = sg_shadow;
            sg_text_el(0, 28, "O P CORRE Q SOBE", c, 1);
            sg_target = (unsigned char *)0x8000;
            sg_text_el(0, 28, "O P CORRE Q SOBE", c, 1);
#else
            rect_fast(8, 140, 112, 7, COL_BLUE);
            if ((frame_no >> 4) & 1)
                draw_text_c(141, "M TECLADO - FOGO JOYSTICK",
                            COL_YELLOW, 1);
#endif
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
    sg_text_el(9, 6, "FIM DE", COL_YELLOW, 2);
    sg_text_el(17, 17, "JOGO", COL_YELLOW, 2);
    sg_text_el(10, 28, "PONTOS", COL_GREEN, 1);
    sg_num_el(35, 28, score, 5, COL_YELLOW);
    sg_text_el(10, 33, "FASES", COL_GREEN, 1);
    sg_num_el(35, 33, phases_cleared, 2, COL_YELLOW);
    sg_text_el(10, 38, "RECORDE", COL_GREEN, 1);
    sg_num_el(39, 38, hi_score, 5, COL_YELLOW);
    if (score >= hi_score && score > 0)
        sg_text_el(6, 43, "NOVO RECORDE!", COL_RED, 1);
    else
        sg_text_el(12, 43, "FOGO VOLTA", COL_GREEN, 1);
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE))
                return;
        }
        prev = input;
        frame_wait();
        frame_no++;
    }
#endif
    rect_fast(14, 52, 100, 84, COL_GREEN);
    rect_fast(16, 54, 96, 80, COL_BLUE);
#ifndef MONO
    draw_text_c(64, "FIM DE JOGO", COL_RED, 2);
#endif
    draw_text_c(62, "FIM DE JOGO", COL_YELLOW, 2);
    draw_text(26, 86, "PONTOS", COL_GREEN, 1);
    draw_num(54, 86, score, 5, COL_YELLOW);
    draw_text(26, 96, "FASES", COL_GREEN, 1);
    draw_num(54, 96, phases_cleared, 2, COL_YELLOW);
    draw_text(26, 106, "RECORDE", COL_GREEN, 1);
    draw_num(58, 106, hi_score, 5, COL_YELLOW);
    if (score >= hi_score) {
        if (score > 0)
            draw_text_c(118, "NOVO RECORDE!", COL_RED, 1);
    }
    draw_text_c(126, "FOGO VOLTA", COL_GREEN, 1);
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE))
                return;
        }
        prev = input;
        frame_wait();
        frame_no++;
    }
}

/* ---------------- modo de jogo e partida ---------------- */

#define MC_PLAY    ((volatile unsigned char *)0x0104)
#define MC_PLAYMX  ((volatile unsigned char *)0x0105)
#define MC_HEAD    ((volatile unsigned char *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile unsigned char *)0x010B)
#define MC_KEY0    ((volatile unsigned char *)0x011B)
#define MC_JOB     ((volatile unsigned char *)0x0120)
#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)
#define MC_SHAPE0  ((volatile unsigned char *)0x0125)
#define MC_JOBM    ((volatile unsigned char *)0x0130)
#define MC_DSNAM   ((volatile unsigned int *)0x0163)
#define MC_DENAM   ((volatile unsigned int *)0x0165)

static void gaming_mode_init(void)
{
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;             /* musica/shape/etc. desligados */
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
    for (i = 0; i < 4; i++)
        MC_KEY0[i] = 0xFF;
    *MC_JOB = 0xC9;                 /* RET */
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
    *MC_SHAPE0 = 0xFF;
    *MC_JOBM = 0xC9;                /* RET */
    page[0x39] = 0;
    page[0x42] = 0;
    page[0x4B] = 0;
    page[0x5E] = 0;
    *MC_DSNAM = 0x8000;
    *MC_DENAM = 0x8200;
}

int main(void)
{
    hi_score = 0;
    __asm__("\tdi\n");
    gaming_mode_init();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    z80_outp(0x80, 0x60);           /* MC6847 SG6, CSS=0 */
#elif defined(MONO)
    z80_outp(0x80, 0x9E);           /* MC6847 RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);           /* MC6847 CG6, CSS=0 */
#endif
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    __asm__("\tei\n");
    for (;;) {
        title_screen();
        play_game();
        if (score > hi_score)
            hi_score = score;
        mirror_score();
        game_over_screen();
    }
    return 0;
}
