/*
 * 1K ZX CHESS MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * inspirada no classico de David Horne para o Sinclair ZX81 de
 * 1 KB (1982), a partir de descricoes publicas: xadrez completo
 * contra o computador. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado: motor, tabuleiro,
 * pecas desenhadas e sons sao originais, feitos para o hardware
 * do MC-1000. Sequencia 04 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Regras completas: movimentos e capturas de todas as pecas,
 * xeque, xeque-mate, afogamento (stalemate), roque pequeno e
 * grande (com as casas de passagem livres de ataque), captura
 * en passant, promocao com escolha da peca (dama/torre/bispo/
 * cavalo), empate por regra dos 50 lances, por material
 * insuficiente e por tripla repeticao. Entrada por cursor
 * (O/P/Q/A ou joystick 1 + fogo) ou digitando coordenadas
 * (tecla T alterna; ex.: E2E4, G1F3). Tres niveis de forca:
 * 1 = busca de 1 lance com ruido (erra de proposito),
 * 2 = 2 lances + busca de capturas, 3 = 3 lances + capturas.
 * U desfaz o par de lances, F vira o tabuleiro, H pede dica,
 * N volta ao titulo. No titulo, W/B escolhe a cor do jogador
 * e 1/2/3 comeca no nivel; fogo do joystick comeca no nivel 2
 * em modo joystick (nao misture: o Q e o "baixo" do joystick).
 *
 * Motor no padrao provado das sequencias 01-03:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada na partida, material espelhado
 *    em MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada.
 *  - Tres variantes do mesmo fonte:
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0). Casas claras
 *    verdes e escuras azuis; brancas amarelas, pretas vermelhas,
 *    com contorno e detalhe na cor oposta. Fundo azul.
 *    fiel-colorida SG6 (-DSG6): MC6847 em SG6, 64x48 elementos,
 *    porta 0x80 = 0x60, 512 bytes de VRAM. Tabuleiro de grade:
 *    casa de 6x4 elementos, casa clara marcada por barra verde
 *    a esquerda, peca como letra de bloco (P C B T D R, notacao
 *    portuguesa) amarela (brancas) ou vermelha (pretas) sobre
 *    preto; coordenadas e mensagens em letras de bloco, sem
 *    misturar texto (no MC-1000 de fabrica o A/S e global).
 *    O EMU1000 so renderiza SG4: a SG6 e conferida em harness
 *    proprio (tests/smoke_z80.py decodifica o SG6).
 *    fiel monocromatica (-DMONO): MC6847 em RG6/HGR, 256x192,
 *    porta 0x80 = 0x9E (CSS=1: branco/preto), como no ZX81:
 *    casas brancas e pretas, pecas desenhadas brancas com
 *    contorno preto e pretas com contorno branco.
 *  - Geometria: coordenadas logicas 128x192 com pixel logico de
 *    largura dupla na tela; casa de 10x20 logicos aparece
 *    quadrada. Tabuleiro a esquerda, painel de estado a direita
 *    (nivel, vez, ultimo lance, material, capturas).
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura da
 *    matriz (8 linhas). Matriz (coluna x linha, EMU1000):
 *    col0 @ABCDEFG col1 HIJKLMNO col2 PQRSTUVW col3 XYZ[\]^_
 *    col4 01234567 col5 89:;,-./  ([ = ENTER, \ = espaco).
 *    Joystick 1 em paralelo a linha 1 (sobe=I, desce=Q, esq=Y,
 *    dir=1, fogo=9); quem comeca escolhe o modo.
 *  - IRQ propria de 368 Hz so contando ticks.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#if defined(SG6)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     4              /* elemento apagado: preto */
#define C_TEXT   1
#define C_TEXT2  0
#elif !defined(MONO)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     2              /* fundo azul */
#define C_TEXT   1
#define C_TEXT2  0
#else
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   0
#define C_RED    0
#define C_BG     1
#define C_TEXT   0
#define C_TEXT2  0
#endif

static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);
#ifdef SG6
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
#ifdef SG6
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
    {'+', {0,2,7,2,0}}, {'=', {0,7,0,7,0}},
    {'.', {0,0,0,0,2}}, {'/', {1,1,2,4,4}},
    {'(', {1,2,2,2,1}}, {')', {4,2,2,2,4}},
    {0, {0,0,0,0,0}}
};

#else
static const unsigned char font_flat[64][5] = {
    {0,0,0,0,0}, {2,2,2,0,2}, {0,0,0,0,0}, {0,0,0,0,0},
    {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0},
    {1,2,2,2,1}, {4,2,2,2,4}, {0,0,0,0,0}, {0,2,7,2,0},
    {0,0,0,0,0}, {0,0,7,0,0}, {0,0,0,0,2}, {1,1,2,4,4},
    {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7}, {7,1,3,1,7},
    {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7}, {7,1,2,2,2},
    {7,5,7,5,7}, {7,5,7,1,7}, {0,2,0,2,0}, {0,0,0,0,0},
    {0,0,0,0,0}, {0,7,0,7,0}, {0,0,0,0,0}, {0,0,0,0,0},
    {0,0,0,0,0}, {2,5,7,5,5}, {6,5,6,5,6}, {3,4,4,4,3},
    {6,5,5,5,6}, {7,4,6,4,7}, {7,4,6,4,4}, {3,4,5,5,3},
    {5,5,7,5,5}, {7,2,2,2,7}, {7,1,1,5,2}, {5,5,6,5,5},
    {4,4,4,4,7}, {5,7,7,5,5}, {5,7,7,7,5}, {2,5,5,5,2},
    {6,5,6,4,4}, {2,5,5,6,3}, {6,5,6,5,5}, {3,4,2,1,6},
    {7,2,2,2,2}, {5,5,5,5,7}, {5,5,5,5,2}, {5,5,7,7,5},
    {5,5,2,5,5}, {5,5,2,2,2}, {7,1,2,4,7}, {0,0,0,0,0},
    {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0},
};

#endif
#ifndef SG6
/* Texto escala 1 em assembly: escrita direta na VRAM.
 * draw_text_fast(x, y, str, padrao_de_byte_da_cor) */
static void draw_text_fast(int x, int y, const char *str,
                           unsigned char pat);
#asm
_draw_text_fast:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (dt_pat),a
    ld l,(ix+6)
    ld h,(ix+7)
    ld (dt_str),hl
    ld a,(ix+8)
    ld (dt_y),a
    ld a,(ix+10)
    ld (dt_x),a
    pop ix
dt_char:
    ld hl,(dt_str)
    ld a,(hl)
    or a
    ret z
    inc hl
    ld (dt_str),hl
    sub 32
    cp 64
    jr c,dt_ok
    xor a
dt_ok:
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    ld e,a
    ld d,0
    add hl,de
    ld de,_font_flat
    add hl,de
    ld (dt_glyph),hl
    ld a,(dt_y)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld (dt_base),hl
    ld a,5
    ld (dt_rows),a
dt_row:
    ld hl,(dt_glyph)
    ld a,(hl)
    inc hl
    ld (dt_glyph),hl
    ld (dt_bits),a
    ld a,(dt_x)
    ld (dt_px),a
    ld a,4
    ld (dt_bit),a
dt_col:
    ld a,(dt_bits)
    ld b,a
    ld a,(dt_bit)
    and b
    jr z,dt_next
    ld a,(dt_px)
    srl a
    srl a
    ld e,a
    ld d,0
    ld hl,(dt_base)
    add hl,de
    ld a,(dt_px)
    and 3
    ld e,a
    ld d,0
    push hl
    ld hl,dt_masktab
    add hl,de
    ld a,(hl)
    pop hl
    ld b,a
    cpl
    and (hl)
    ld c,a
    ld a,(dt_pat)
    and b
    or c
    ld (hl),a
dt_next:
    ld a,(dt_px)
    inc a
    ld (dt_px),a
    ld a,(dt_bit)
    srl a
    ld (dt_bit),a
    jr nz,dt_col
    ld hl,(dt_base)
    ld de,32
    add hl,de
    ld (dt_base),hl
    ld a,(dt_rows)
    dec a
    ld (dt_rows),a
    jr nz,dt_row
    ld a,(dt_x)
    add a,4
    ld (dt_x),a
    jp dt_char
dt_masktab: db $C0,$30,$0C,$03
dt_str: dw 0
dt_glyph: dw 0
dt_base: dw 0
dt_x: db 0
dt_y: db 0
dt_px: db 0
dt_bit: db 0
dt_bits: db 0
dt_rows: db 0
dt_pat: db 0
#endasm
#endif
static void draw_text(int x, int y, const char *s, unsigned char c, int scale)
{
    int r, col;
    for (; *s; s++) {
        if (scale == 1) {
#ifdef SG6
            const struct glyph *g = font;
            while (g->ch && g->ch != *s) g++;
            for (r = 0; r < 5; r++)
                for (col = 0; col < 3; col++)
                    if (g->rows[r] & (4 >> col))
                        plot(x + col, y + r, c);
#else
            unsigned char pat;
#ifdef MONO
            pat = c ? 0xFF : 0x00;
#else
            pat = (unsigned char)(c * 0x55);
#endif
            draw_text_fast(x, y, s, pat);
            return;
#endif
        } else {
#ifdef SG6
            const struct glyph *g = font;
            while (g->ch && g->ch != *s) g++;
            for (r = 0; r < 5; r++)
                for (col = 0; col < 3; col++)
                    if (g->rows[r] & (4 >> col))
                        rect_fast(x + col * scale, y + r * scale,
                                  scale, scale, c);
#else
            const unsigned char *rows =
                font_flat[(*s >= 32 && *s < 96) ? *s - 32 : 0];
            for (r = 0; r < 5; r++)
                for (col = 0; col < 3; col++)
                    if (rows[r] & (4 >> col))
                        rect_fast(x + col * scale, y + r * scale,
                                  scale, scale, c);
#endif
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


#ifdef SG6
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

#define AY_MIXER 0x5C
/* ---------------- entrada: matriz completa pelo AY ----------
 * Linha r selecionada pelo latch ~(1<<r) no reg 14; leitura no
 * reg 15, bit c = coluna c (ativo em 0). Colunas (EMU1000):
 * col0 @ABCDEFG col1 HIJKLMNO col2 PQRSTUVW col3 XYZ[\]^_
 * col4 01234567 col5 89:;,-./   ([ = ENTER, \ = espaco,
 * ] = DEL). Joystick 1 na linha 1: I/Q/Y/1/9 = sobe/desce/
 * esquerda/direita/fogo. */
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
static const char *col_chars[6] = {
    "@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
    "XYZ[\\]^_", "01234567", "89:;,-./"
};

#define DIR_LEFT 1
#define DIR_RIGHT 2
#define DIR_UP 4
#define DIR_DOWN 8

static int ev_char;             /* tecla nova (ASCII) ou 0 */
static int ev_dir;              /* direcao nova/repetida ou 0 */
static int ev_fire;             /* fogo novo */
static int dir_held;
static int dir_frames;

static int fire_now(void)
{
    if (rows_now[1] & 0x20) return 1;       /* 9 / fogo joystick */
    if (rows_now[5] & 0x02) return 1;       /* M */
    if (rows_now[4] & 0x08) return 1;       /* espaco */
    if (rows_now[3] & 0x08) return 1;       /* ENTER */
    return 0;
}

static int dir_now(void)
{
    int d = 0;
    unsigned char y1 = rows_now[1];
    if (rows_now[7] & 0x02) d |= DIR_LEFT;  /* O */
    if (y1 & 0x08) d |= DIR_LEFT;           /* Y / joy esquerda */
    if (rows_now[0] & 0x04) d |= DIR_RIGHT; /* P */
    if (y1 & 0x10) d |= DIR_RIGHT;          /* 1 / joy direita */
    if (y1 & 0x02) d |= DIR_UP;             /* I / joy sobe */
    if (y1 & 0x04)                          /* Q */
        d |= control_joystick_mode ? DIR_DOWN : DIR_UP;
    if (y1 & 0x01) d |= DIR_DOWN;           /* A */
    return d;
}

/* Varre a matriz e gera eventos de borda (tecla, direcao com
 * repeticao apos segurar, fogo). Chamar 1x por quadro. */
static void poll_input(void)
{
    int r, c, d;
    static int fire_prev;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (c = 0; c < 6 && !ev_char; c++)
        for (r = 0; r < 8; r++)
            if ((rows_now[r] & (1 << c)) &&
                !(rows_prev[r] & (1 << c))) {
                ev_char = col_chars[c][r];
                break;
            }
    d = dir_now();
    ev_dir = 0;
    if (d && d != dir_held) {
        ev_dir = d;
        dir_frames = 0;
    } else if (d) {
        dir_frames++;
        if (dir_frames > 14 && (dir_frames & 3) == 0)
            ev_dir = d;                     /* repeticao */
    } else {
        dir_frames = 0;
    }
    dir_held = d;
    ev_fire = 0;
    if (fire_now() && !fire_prev)
        ev_fire = 1;
    fire_prev = fire_now();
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
    dir_held = 0;
    dir_frames = 0;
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
 * Canal A: efeitos; ruido no canal C na captura. Mixer 0x5C:
 * IOA saida, IOB entrada, tom A ligado, ruido so no C. A
 * varredura da matriz reescreve este valor no reg7. */
static int sfx_frames;
static int sfx_kind; /*1 clique 2 lance 3 captura 4 ilegal
                        5 xeque 6 mate 7 promocao 8 empate*/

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

static void sfx_start(int kind)
{
    sfx_kind = kind;
    if (kind == 1) sfx_frames = 3;
    else if (kind == 2) sfx_frames = 7;
    else if (kind == 3) sfx_frames = 10;
    else if (kind == 4) sfx_frames = 12;
    else if (kind == 5) sfx_frames = 18;
    else if (kind == 6) sfx_frames = 55;
    else if (kind == 7) sfx_frames = 30;
    else sfx_frames = 35;
}

static void sfx_tick(void)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames--;
    if (sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    } else if (sfx_kind == 1) {
        ay_tone(0, 95, 8);                          /* clique */
    } else if (sfx_kind == 2) {
        ay_tone(0, 143, 10);                        /* lance */
    } else if (sfx_kind == 3) {
        ay_tone(0, 214, 11);                        /* captura */
        ay_noise(8, 8);
    } else if (sfx_kind == 4) {
        ay_tone(0, 478, 9);                         /* ilegal */
    } else if (sfx_kind == 5) {                     /* xeque: 2 notas */
        ay_tone(0, sfx_frames > 9 ? 95 : 71, 11);
    } else if (sfx_kind == 6) {                     /* mate: desce */
        ay_tone(0, 95 + (55 - sfx_frames) * 6, 12);
    } else if (sfx_kind == 7) {                     /* promocao: sobe */
        ay_tone(0, 191 - ((30 - sfx_frames) / 8) * 32, 11);
    } else {                                        /* empate */
        ay_tone(0, 143 + ((35 - sfx_frames) / 12) * 24, 10);
    }
}

/* ================= motor de xadrez =================
 * Casa sq = fileira*8 + coluna; fileira 0 = fileira 1 das
 * brancas, coluna 0 = coluna A. Peca: +tipo brancas, -tipo
 * pretas; tipo 1 peao 2 cavalo 3 bispo 4 torre 5 dama 6 rei.
 * Lance empacotado: origem + destino*64 + promocao*4096. */
#define PT_PAWN 1
#define PT_KNIGHT 2
#define PT_BISHOP 3
#define PT_ROOK 4
#define PT_QUEEN 5
#define PT_KING 6
#define MAXPLY 7
#define MAXMOVES 192
#define MAXHIST 192
#define MATE_SCORE 30000
#define INF_SCORE 31000

signed char board[64];
int side_to_move;               /* +1 brancas, -1 pretas */
int player_side;
int level_no;                   /* 1, 2 ou 3 */
int castling;                   /* 1 WK 2 WQ 4 BK 8 BQ */
int ep_sq;                      /* casa en passant ou -1 */
int halfmove_clock;
int moves_played;               /* meios-lances */
int game_state;                 /* 0 titulo 1 jogando 2 pensando
                                   3 fim 4 promocao */
int result_code;                /* 0 nenhum 1 mate das brancas
                                   2 mate das pretas 3 empate
                                   4 afogamento (empate) */
int cursor_sq;
int selected_sq;
int entry_mode;                 /* 0 cursor, 1 digitando */
int typed_from;                 /* origem digitada ou -1 */
int last_from, last_to, last_promo;
int in_check_flag;
int legal_count;
int eval_score;                 /* centipeoes, visao das brancas */
int material_score;
int hint_from, hint_to;
int setup_dirty;                /* smoke test: ressincronizar */
int illegal_count;
int undo_count;
int computer_moves;
int player_moves;
int flip_view;
int promo_from, promo_to;
unsigned int nodes_searched;    /* em blocos de 16 nos */

static int king_pos[2];         /* [0] brancas, [1] pretas */
static int ply_sp;
static int undo_depth;
static int undo_move[MAXHIST];
static signed char undo_captured[MAXHIST];
static signed char undo_castling[MAXHIST];
static signed char undo_ep[MAXHIST];
static signed char undo_half[MAXHIST];
static int undo_eval[MAXHIST];
static int undo_material[MAXHIST];
static unsigned int hist_hash[MAXHIST + 1];
static unsigned int hist_hash2[MAXHIST + 1];
static int move_buf[MAXPLY][MAXMOVES];
static unsigned char dest_mask[64];
static unsigned char dirty_mask[64];
static char last_notation[12];
static char hint_notation[12];
static char typed_buf[6];
static int typed_len;
static signed char cap_by_white[16];
static signed char cap_by_black[16];
static int cap_w_count, cap_b_count;
static unsigned int rng_state;
static unsigned int node_cap;   /* em blocos de 16 nos */
static unsigned char node_sub;
static int search_abort;

static int ptype(int p) { return p > 0 ? p : -p; }
static int pside(int p) { return p > 0 ? 1 : -1; }
#define PTY(p) ((p) > 0 ? (p) : -(p))
#define PSD(p) ((p) > 0 ? 1 : -1)
static int iabs(int v) { return v < 0 ? -v : v; }

static const int piece_value[7] = {0, 100, 320, 330, 500, 900, 0};
static const unsigned char order_value[7] = {0, 6, 20, 20, 31, 56, 0};
static const char piece_letter[7] = {' ', 'P', 'C', 'B', 'T', 'D', 'R'};

static const signed char pst[7][64] = {
    {0},
    {0,0,6,6,6,6,0,0,7,7,13,13,13,13,7,7,14,14,20,20,20,20,14,14,21,21,27,27,27,27,21,21,28,28,34,34,34,34,28,28,35,35,41,41,41,41,35,35,82,82,88,88,88,88,82,82,49,49,55,55,55,55,49,49},
    {-14,-7,0,7,7,0,-7,-14,-7,0,7,14,14,7,0,-7,0,7,14,21,21,14,7,0,7,14,21,28,28,21,14,7,7,14,21,28,28,21,14,7,0,7,14,21,21,14,7,0,-7,0,7,14,14,7,0,-7,-14,-7,0,7,7,0,-7,-14},
    {-8,-4,0,4,4,0,-4,-8,-4,0,4,8,8,4,0,-4,0,4,8,12,12,8,4,0,4,8,12,16,16,12,8,4,4,8,12,16,16,12,8,4,0,4,8,12,12,8,4,0,-4,0,4,8,8,4,0,-4,-8,-4,0,4,4,0,-4,-8},
    {0,3,6,9,9,6,3,0,0,3,6,9,9,6,3,0,0,3,6,9,9,6,3,0,0,3,6,9,9,6,3,0,0,3,6,9,9,6,3,0,0,3,6,9,9,6,3,0,18,21,24,27,27,24,21,18,0,3,6,9,9,6,3,0},
    {-6,-4,-2,0,0,-2,-4,-6,-4,-2,0,2,2,0,-2,-4,-2,0,2,4,4,2,0,-2,0,2,4,6,6,4,2,0,0,2,4,6,6,4,2,0,-2,0,2,4,4,2,0,-2,-4,-2,0,2,2,0,-2,-4,-6,-4,-2,0,0,-2,-4,-6},
    {24,15,24,-3,-3,6,33,24,24,15,24,-3,-3,6,33,24,0,-9,0,-27,-27,-18,9,0,0,-9,0,-27,-27,-18,9,0,0,-9,0,-27,-27,-18,9,0,0,-9,0,-27,-27,-18,9,0,0,-9,0,-27,-27,-18,9,0,0,-9,0,-27,-27,-18,9,0},
};
/* Valor da peca na casa (material + posicao), sem sinal. */
static int piece_score(int type, int sq, int side)
{
    return piece_value[type] +
           pst[type][side > 0 ? sq : sq ^ 56];
}

static void compute_eval(void)
{
    int sq, p;
    eval_score = 0;
    material_score = 0;
    for (sq = 0; sq < 64; sq++) {
        p = board[sq];
        if (!p) continue;
        if (p > 0) {
            eval_score += piece_score(p, sq, 1);
            material_score += piece_value[p];
        } else {
            eval_score -= piece_score(-p, sq, -1);
            material_score -= piece_value[-p];
        }
    }
}

static void find_kings(void)
{
    int sq;
    king_pos[0] = king_pos[1] = -1;
    for (sq = 0; sq < 64; sq++) {
        if (board[sq] == PT_KING) king_pos[0] = sq;
        else if (board[sq] == -PT_KING) king_pos[1] = sq;
    }
}

/* Nucleo quente em assembly Z80 (attacked, gen_moves,
 * make/unmake, ordenacao): o C do sccz80 fazia ~24 nos/s na
 * busca; em assembly a mesma busca roda em segundos. As
 * assinaturas e a semantica sao as das versoes em C que este
 * bloco substitui; os cenarios do smoke test cobrem as regras
 * (roque, en passant, promocao, mate, afogamento). */
static int attacked(int sq, int by);
static int gen_moves(int side, int ply);
static void make_move(int mv);
static void unmake_move(void);
static void order_scores(int *buf, int n, unsigned char *scores);
static int partition_moves(int *buf, int n, unsigned char *scores);
#asm
koff_f: db 1,2,2,1,-1,-2,-2,-1
koff_r: db 2,1,-1,-2,-2,-1,1,2
koff_s: db 17,10,-6,-15,-17,-10,6,15
dirs_f: db 1,-1,0,0,1,1,-1,-1
dirs_r: db 0,0,1,-1,1,-1,1,-1
dirs_s: db 1,-1,8,-8,9,-7,7,-9

; ---------- attacked(sq, by) -> hl 0/1 ----------
_attacked:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+6)
    ld (at_sq),a
    ld a,(ix+4)
    ld (at_by),a
    pop ix
at_core:
    ld a,(at_sq)
    and 7
    ld (at_f),a
    ld a,(at_sq)
    srl a
    srl a
    srl a
    ld (at_r),a
    ; peoes
    ld a,(at_by)
    cp 1
    jr nz,at_pawn_black
    ld a,(at_r)
    or a
    jr z,at_knights
    ld a,(at_f)
    or a
    jr z,at_pw2
    ld a,(at_sq)
    sub 9
    call at_board
    cp 1
    jp z,at_yes
at_pw2:
    ld a,(at_f)
    cp 7
    jr z,at_knights
    ld a,(at_sq)
    sub 7
    call at_board
    cp 1
    jp z,at_yes
    jr at_knights
at_pawn_black:
    ld a,(at_r)
    cp 7
    jr z,at_knights
    ld a,(at_f)
    or a
    jr z,at_pb2
    ld a,(at_sq)
    add a,7
    call at_board
    cp $FF
    jp z,at_yes
at_pb2:
    ld a,(at_f)
    cp 7
    jr z,at_knights
    ld a,(at_sq)
    add a,9
    call at_board
    cp $FF
    jp z,at_yes
at_knights:
    ld a,(at_by)
    add a,a
    ld (at_want),a          ; by*2 (cavalo com sinal)
    ld hl,koff_f
    ld (at_tab),hl
    call at_leapers
    or a
    jp nz,at_yes
    ld a,(at_by)
    ld b,a
    add a,a
    add a,a
    add a,b
    add a,b                 ; by*6 (rei com sinal)
    ld (at_want),a
    ld hl,dirs_f
    ld (at_tab),hl
    call at_leapers
    or a
    jp nz,at_yes
    ; deslizantes
    xor a
    ld (at_i),a
at_dir_loop:
    ld a,(at_f)
    ld (at_nf),a
    ld a,(at_r)
    ld (at_nr),a
    ld a,(at_sq)
    ld (at_pos),a
at_ray:
    ld a,(at_i)
    ld e,a
    ld d,0
    ld hl,dirs_f
    add hl,de
    ld a,(at_nf)
    add a,(hl)
    ld (at_nf),a
    cp 8
    jr nc,at_next_dir       ; fora (inclui negativo)
    ld hl,dirs_r
    add hl,de
    ld a,(at_nr)
    add a,(hl)
    ld (at_nr),a
    cp 8
    jr nc,at_next_dir
    ld hl,dirs_s
    add hl,de
    ld a,(at_pos)
    add a,(hl)
    ld (at_pos),a
    call at_board
    or a
    jr z,at_ray             ; casa vazia: continua
    ld (at_p),a
    ; sinal confere com by?
    ld a,(at_by)
    cp 1
    jr z,at_sign_w
    ld a,(at_p)
    bit 7,a
    jr z,at_next_dir
    neg
    jr at_type
at_sign_w:
    ld a,(at_p)
    bit 7,a
    jr nz,at_next_dir
at_type:
    cp 5
    jp z,at_yes             ; dama
    ld b,a
    ld a,(at_i)
    cp 4
    jr nc,at_diag
    ld a,b
    cp 4
    jp z,at_yes             ; torre
    jr at_next_dir
at_diag:
    ld a,b
    cp 3
    jp z,at_yes             ; bispo
at_next_dir:
    ld a,(at_i)
    inc a
    ld (at_i),a
    cp 8
    jp nz,at_dir_loop
    ld hl,0
    ret
at_yes:
    ld hl,1
    ret
; board[a] -> a (preserva bc,de,hl? usa hl)
at_board:
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld a,(hl)
    ret
; saltadores: tabela at_tab (f), r em +8, passo em +16
at_leapers:
    xor a
    ld (at_i),a
at_leap_loop:
    ld a,(at_i)
    ld e,a
    ld d,0
    ld hl,(at_tab)
    add hl,de
    ld a,(at_f)
    add a,(hl)
    cp 8
    jr nc,at_leap_next
    ld hl,(at_tab)
    ld bc,8
    add hl,bc
    add hl,de
    ld a,(at_r)
    add a,(hl)
    cp 8
    jr nc,at_leap_next
    ld hl,(at_tab)
    ld bc,16
    add hl,bc
    add hl,de
    ld a,(at_sq)
    add a,(hl)
    call at_board
    ld b,a
    ld a,(at_want)
    cp b
    jr z,at_leap_yes
at_leap_next:
    ld a,(at_i)
    inc a
    ld (at_i),a
    cp 8
    jr nz,at_leap_loop
    xor a
    ret
at_leap_yes:
    ld a,1
    ret
at_sq: db 0
at_by: db 0
at_f: db 0
at_r: db 0
at_nf: db 0
at_nr: db 0
at_pos: db 0
at_p: db 0
at_i: db 0
at_want: db 0
at_tab: dw 0

; ---------- gen_moves(side, ply) -> hl conta ----------
_gen_moves:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+6)
    ld (gn_side),a
    ld a,(ix+4)             ; ply: buf = move_buf + ply*384
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl               ; ply*128
    ld e,l
    ld d,h
    add hl,hl
    add hl,de               ; ply*384
    ld de,_move_buf
    add hl,de
    ld (gn_buf),hl
    pop ix
    xor a
    ld (gn_n),a
    ld (gn_sq),a
gn_loop:
    ld a,(gn_sq)
    call at_board
    or a
    jp z,gn_next
    ld (gn_p),a
    ld a,(gn_side)
    cp 1
    jr z,gn_sign_w
    ld a,(gn_p)
    bit 7,a
    jp z,gn_next
    neg
    jr gn_have
gn_sign_w:
    ld a,(gn_p)
    bit 7,a
    jp nz,gn_next
gn_have:
    ld (gn_t),a
    ld a,(gn_sq)
    and 7
    ld (gn_f),a
    ld a,(gn_sq)
    srl a
    srl a
    srl a
    ld (gn_r),a
    ld a,(gn_t)
    cp 1
    jp z,gn_pawn
    cp 2
    jp z,gn_leaper_k
    cp 6
    jp z,gn_leaper_g
    jp gn_slider
gn_next:
    ld a,(gn_sq)
    inc a
    ld (gn_sq),a
    cp 64
    jp nz,gn_loop
    ld a,(gn_n)
    ld l,a
    ld h,0
    ret
; acrescenta lance gn_sq -> gn_to, promocao gn_promo
gn_add:
    ld a,(gn_n)
    cp 192
    ret nc
    ld a,(gn_to)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl               ; to<<6
    ld a,(gn_sq)
    or l
    ld l,a
    ld a,(gn_promo)
    add a,a
    add a,a
    add a,a
    add a,a                 ; promo<<4 no byte alto
    or h
    ld h,a
    push hl
    ld a,(gn_n)
    ld l,a
    ld h,0
    add hl,hl
    ld de,(gn_buf)
    add hl,de
    pop de
    ld (hl),e
    inc hl
    ld (hl),d
    ld a,(gn_n)
    inc a
    ld (gn_n),a
    ret
gn_pawn:
    ld a,(gn_side)
    cp 1
    jr z,gn_pw
    ld a,-8
    ld (gn_dir),a
    ld a,6
    ld (gn_start),a
    xor a
    ld (gn_promor),a
    jr gn_pawn_go
gn_pw:
    ld a,8
    ld (gn_dir),a
    ld a,1
    ld (gn_start),a
    ld a,7
    ld (gn_promor),a
gn_pawn_go:
    ld a,(gn_sq)
    ld b,a
    ld a,(gn_dir)
    add a,b
    ld (gn_to),a
    cp 64
    jr nc,gn_pawn_caps      ; fora do tabuleiro
    call at_board
    or a
    jr nz,gn_pawn_caps
    call gn_pawn_add
    ld a,(gn_r)
    ld b,a
    ld a,(gn_start)
    cp b
    jr nz,gn_pawn_caps
    ld a,(gn_sq)
    ld b,a
    ld a,(gn_dir)
    add a,a
    add a,b
    ld (gn_to),a
    call at_board
    or a
    jr nz,gn_pawn_caps
    xor a
    ld (gn_promo),a
    call gn_add
gn_pawn_caps:
    ld a,-1
    ld (gn_df),a
gn_cap_loop:
    ld a,(gn_f)
    ld b,a
    ld a,(gn_df)
    add a,b
    cp 8
    jr nc,gn_cap_next
    ld a,(gn_sq)
    ld b,a
    ld a,(gn_dir)
    add a,b
    ld b,a
    ld a,(gn_df)
    add a,b
    ld (gn_to),a
    cp 64
    jr nc,gn_cap_next
    call at_board
    or a
    jr z,gn_cap_ep
    ; captura se sinal oposto
    ld b,a
    ld a,(gn_side)
    cp 1
    jr z,gn_cap_w
    ld a,b
    bit 7,a
    jr nz,gn_cap_next       ; mesma cor (pretas)
    jr gn_cap_ok
gn_cap_w:
    ld a,b
    bit 7,a
    jr z,gn_cap_next        ; mesma cor (brancas)
    jr gn_cap_ok
gn_cap_ep:
    ld a,(_ep_sq)
    ld b,a
    ld a,(gn_to)
    cp b
    jr nz,gn_cap_next
gn_cap_ok:
    call gn_pawn_add
gn_cap_next:
    ld a,(gn_df)
    cp 1
    jp z,gn_next
    ld a,1
    ld (gn_df),a
    jr gn_cap_loop
; lance de peao para gn_to (com promocoes se na ultima fileira)
gn_pawn_add:
    ld a,(gn_to)
    srl a
    srl a
    srl a
    ld b,a
    ld a,(gn_promor)
    cp b
    jr nz,gn_pa_plain
    ld a,2
    ld (gn_promo),a
gn_pa_loop:
    call gn_add
    ld a,(gn_promo)
    inc a
    ld (gn_promo),a
    cp 6
    jr nz,gn_pa_loop
    ret
gn_pa_plain:
    xor a
    ld (gn_promo),a
    jp gn_add
gn_leaper_k:
    ld hl,koff_f
    ld (gn_tab),hl
    call gn_leapers
    jp gn_next
gn_leaper_g:
    ld hl,dirs_f
    ld (gn_tab),hl
    call gn_leapers
    call gn_castle
    jp gn_next
gn_leapers:
    xor a
    ld (gn_i),a
    ld (gn_promo),a
gn_leap_loop:
    ld a,(gn_i)
    ld e,a
    ld d,0
    ld hl,(gn_tab)
    add hl,de
    ld a,(gn_f)
    add a,(hl)
    cp 8
    jr nc,gn_leap_next
    ld hl,(gn_tab)
    ld bc,8
    add hl,bc
    add hl,de
    ld a,(gn_r)
    add a,(hl)
    cp 8
    jr nc,gn_leap_next
    ld hl,(gn_tab)
    ld bc,16
    add hl,bc
    add hl,de
    ld a,(gn_sq)
    add a,(hl)
    ld (gn_to),a
    call at_board
    or a
    jr z,gn_leap_add
    ld b,a
    ld a,(gn_side)
    cp 1
    jr z,gn_leap_w
    ld a,b
    bit 7,a
    jr nz,gn_leap_next
    jr gn_leap_add
gn_leap_w:
    ld a,b
    bit 7,a
    jr z,gn_leap_next
gn_leap_add:
    call gn_add
gn_leap_next:
    ld a,(gn_i)
    inc a
    ld (gn_i),a
    cp 8
    jr nz,gn_leap_loop
    ret
gn_castle:
    ld a,(gn_side)
    cp 1
    jr z,gn_cw
    ld a,60
    ld (gn_home),a
    ld a,12
    ld (gn_rights),a
    jr gn_cgo
gn_cw:
    ld a,4
    ld (gn_home),a
    ld a,3
    ld (gn_rights),a
gn_cgo:
    ld a,(gn_sq)
    ld b,a
    ld a,(gn_home)
    cp b
    ret nz
    ld a,(_castling)
    ld b,a
    ld a,(gn_rights)
    and b
    ret z
    ld a,(gn_home)
    ld (at_sq),a
    ld a,(gn_side)
    neg
    ld (at_by),a
    call at_core
    ld a,l
    or a
    ret nz                  ; em xeque: sem roque
    xor a
    ld (gn_promo),a
    ; roque pequeno
    ld a,(gn_side)
    cp 1
    jr z,gn_cks_w
    ld a,4
    jr gn_cks
gn_cks_w:
    ld a,1
gn_cks:
    ld b,a
    ld a,(_castling)
    and b
    jr z,gn_cqs
    ld a,(gn_home)
    add a,3
    call at_board
    ld b,a
    ld a,(gn_side)
    add a,a
    add a,a                 ; side*4 torre
    cp b
    jr nz,gn_cqs
    ld a,(gn_home)
    inc a
    call at_board
    or a
    jr nz,gn_cqs
    ld a,(gn_home)
    add a,2
    call at_board
    or a
    jr nz,gn_cqs
    ld a,(gn_home)
    inc a
    call gn_not_attacked
    jr nz,gn_cqs
    ld a,(gn_home)
    add a,2
    call gn_not_attacked
    jr nz,gn_cqs
    ld a,(gn_home)
    add a,2
    ld (gn_to),a
    call gn_add
gn_cqs:
    ld a,(gn_side)
    cp 1
    jr z,gn_cqs_w
    ld a,8
    jr gn_cqs2
gn_cqs_w:
    ld a,2
gn_cqs2:
    ld b,a
    ld a,(_castling)
    and b
    ret z
    ld a,(gn_home)
    sub 4
    call at_board
    ld b,a
    ld a,(gn_side)
    add a,a
    add a,a
    cp b
    ret nz
    ld a,(gn_home)
    dec a
    call at_board
    or a
    ret nz
    ld a,(gn_home)
    sub 2
    call at_board
    or a
    ret nz
    ld a,(gn_home)
    sub 3
    call at_board
    or a
    ret nz
    ld a,(gn_home)
    dec a
    call gn_not_attacked
    ret nz
    ld a,(gn_home)
    sub 2
    call gn_not_attacked
    ret nz
    ld a,(gn_home)
    sub 2
    ld (gn_to),a
    jp gn_add
; a=casa; retorna z se nao atacada pelo inimigo
gn_not_attacked:
    ld (at_sq),a
    ld a,(gn_side)
    neg
    ld (at_by),a
    call at_core
    ld a,l
    or a
    ret
gn_slider:
    ld a,(gn_t)
    cp 3
    jr z,gn_sl_b
    xor a
    ld (gn_i),a
    jr gn_sl_hi
gn_sl_b:
    ld a,4
    ld (gn_i),a
gn_sl_hi:
    ld a,(gn_t)
    cp 4
    jr z,gn_sl_r
    ld a,8
    ld (gn_hi),a
    jr gn_sl_loop
gn_sl_r:
    ld a,4
    ld (gn_hi),a
gn_sl_loop:
    ld a,(gn_f)
    ld (gn_nf),a
    ld a,(gn_r)
    ld (gn_nr),a
    ld a,(gn_sq)
    ld (gn_to),a
    xor a
    ld (gn_promo),a
gn_ray:
    ld a,(gn_i)
    ld e,a
    ld d,0
    ld hl,dirs_f
    add hl,de
    ld a,(gn_nf)
    add a,(hl)
    ld (gn_nf),a
    cp 8
    jr nc,gn_sl_next
    ld hl,dirs_r
    add hl,de
    ld a,(gn_nr)
    add a,(hl)
    ld (gn_nr),a
    cp 8
    jr nc,gn_sl_next
    ld hl,dirs_s
    add hl,de
    ld a,(gn_to)
    add a,(hl)
    ld (gn_to),a
    call at_board
    or a
    jr z,gn_ray_add
    ld b,a
    ld a,(gn_side)
    cp 1
    jr z,gn_ray_w
    ld a,b
    bit 7,a
    jr nz,gn_sl_next
    jr gn_ray_cap
gn_ray_w:
    ld a,b
    bit 7,a
    jr z,gn_sl_next
gn_ray_cap:
    call gn_add
    jr gn_sl_next
gn_ray_add:
    call gn_add
    jr gn_ray
gn_sl_next:
    ld a,(gn_i)
    inc a
    ld (gn_i),a
    ld b,a
    ld a,(gn_hi)
    cp b
    jp nz,gn_sl_loop
    jp gn_next
gn_side: db 0
gn_buf: dw 0
gn_n: db 0
gn_sq: db 0
gn_p: db 0
gn_t: db 0
gn_f: db 0
gn_r: db 0
gn_to: db 0
gn_promo: db 0
gn_dir: db 0
gn_start: db 0
gn_promor: db 0
gn_df: db 0
gn_i: db 0
gn_hi: db 0
gn_nf: db 0
gn_nr: db 0
gn_home: db 0
gn_rights: db 0
gn_tab: dw 0

; ---------- piece_score asm: ps_type/ps_sq/ps_side -> hl ----------
ps_core:
    ld a,(ps_type)
    ld e,a
    ld d,0
    ld hl,_piece_value
    add hl,de
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)               ; de = valor material
    push de
    ld a,(ps_type)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl               ; tipo*64
    ld a,(ps_sq)
    ld b,a
    ld a,(ps_side)
    cp 1
    jr z,ps_idx
    ld a,b
    xor 56
    ld b,a
ps_idx:
    ld e,b
    ld d,0
    add hl,de
    ld de,_pst
    add hl,de
    ld a,(hl)               ; pst com sinal
    ld l,a
    bit 7,a
    jr z,ps_pos
    ld h,$FF
    jr ps_sum
ps_pos:
    ld h,0
ps_sum:
    pop de
    add hl,de
    ret
ps_type: db 0
ps_sq: db 0
ps_side: db 0

; ---------- make_move(mv) ----------
_make_move:
    push ix
    ld ix,0
    add ix,sp
    ld l,(ix+4)
    ld h,(ix+5)
    ld (mk_mv),hl
    pop ix
    ld a,l
    and 63
    ld (mk_from),a
    ld a,h
    and 15
    add a,a
    add a,a
    ld b,a
    ld a,l
    srl a
    srl a
    srl a
    srl a
    srl a
    srl a
    or b
    and 63
    ld (mk_to),a
    ld a,h
    srl a
    srl a
    srl a
    srl a
    and 7
    ld (mk_promo),a
    ld a,(mk_from)
    call at_board
    ld (mk_p),a
    bit 7,a
    jr z,mk_white
    ld a,-1
    ld (mk_side),a
    ld a,(mk_p)
    neg
    jr mk_type
mk_white:
    ld a,1
    ld (mk_side),a
    ld a,(mk_p)
mk_type:
    ld (mk_t),a
    ld a,(mk_to)
    call at_board
    ld (mk_cap),a
    ld a,(mk_to)
    ld (mk_capsq),a
    ; en passant?
    ld a,(mk_t)
    cp 1
    jr nz,mk_undo
    ld a,(mk_cap)
    or a
    jr nz,mk_undo
    ld a,(_ep_sq)
    ld b,a
    ld a,(mk_to)
    cp b
    jr nz,mk_undo
    ld a,(mk_from)
    and 7
    ld b,a
    ld a,(mk_to)
    and 7
    cp b
    jr z,mk_undo
    ld a,(mk_side)
    cp 1
    jr z,mk_ep_w
    ld a,(mk_to)
    add a,8
    jr mk_ep_sq
mk_ep_w:
    ld a,(mk_to)
    sub 8
mk_ep_sq:
    ld (mk_capsq),a
    call at_board
    ld (mk_cap),a
mk_undo:
    ; empilha desfazer em ply_sp
    ld hl,(_ply_sp)
    ld (mk_sp),hl
    add hl,hl
    ld de,_undo_move
    add hl,de
    ld de,(mk_mv)
    ld (hl),e
    inc hl
    ld (hl),d
    ld hl,(mk_sp)
    add hl,hl
    ld de,_undo_eval
    add hl,de
    ld de,(_eval_score)
    ld (hl),e
    inc hl
    ld (hl),d
    ld hl,(mk_sp)
    add hl,hl
    ld de,_undo_material
    add hl,de
    ld de,(_material_score)
    ld (hl),e
    inc hl
    ld (hl),d
    ld hl,(mk_sp)
    ld de,_undo_captured
    add hl,de
    ld a,(mk_cap)
    ld (hl),a
    ld hl,(mk_sp)
    ld de,_undo_castling
    add hl,de
    ld a,(_castling)
    ld (hl),a
    ld hl,(mk_sp)
    ld de,_undo_ep
    add hl,de
    ld a,(_ep_sq)
    ld (hl),a
    ld hl,(mk_sp)
    ld de,_undo_half
    add hl,de
    ld a,(_halfmove_clock)
    ld (hl),a
    ld hl,(mk_sp)
    inc hl
    ld (_ply_sp),hl
    ; captura: avalia e limpa
    ld a,(mk_cap)
    or a
    jr z,mk_move_piece
    bit 7,a
    jr z,mk_cap_w
    ld a,-1
    ld (ps_side),a
    ld a,(mk_cap)
    neg
    jr mk_cap_t
mk_cap_w:
    ld a,1
    ld (ps_side),a
    ld a,(mk_cap)
mk_cap_t:
    ld (ps_type),a
    ld a,(mk_capsq)
    ld (ps_sq),a
    call ps_core            ; hl = score da capturada
    ld a,(ps_side)
    cp 1
    jr z,mk_cap_sub
    ; capturada preta: eval += score, material += valor
    ld de,(_eval_score)
    add hl,de
    ld (_eval_score),hl
    jr mk_cap_mat
mk_cap_sub:
    ld de,(_eval_score)
    ex de,hl
    or a
    sbc hl,de
    ld (_eval_score),hl
mk_cap_mat:
    ld a,(ps_type)
    ld e,a
    ld d,0
    ld hl,_piece_value
    add hl,de
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld a,(ps_side)
    cp 1
    jr z,mk_cap_msub
    ld hl,(_material_score)
    add hl,de
    ld (_material_score),hl
    jr mk_cap_clear
mk_cap_msub:
    ld hl,(_material_score)
    or a
    sbc hl,de
    ld (_material_score),hl
mk_cap_clear:
    ld a,(mk_capsq)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),0
mk_move_piece:
    ; retira a peca da origem na avaliacao
    ld a,(mk_t)
    ld (ps_type),a
    ld a,(mk_from)
    ld (ps_sq),a
    ld a,(mk_side)
    ld (ps_side),a
    call ps_core
    ld a,(mk_side)
    cp 1
    jr z,mk_from_sub
    ld de,(_eval_score)
    add hl,de
    ld (_eval_score),hl
    jr mk_board
mk_from_sub:
    ld de,(_eval_score)
    ex de,hl
    or a
    sbc hl,de
    ld (_eval_score),hl
mk_board:
    ld a,(mk_from)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),0
    ld a,(mk_promo)
    or a
    jr nz,mk_promo_go
    ld a,(mk_p)
    ld b,a
    ld a,(mk_to)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
    ld a,(mk_t)
    ld (ps_type),a
    jr mk_to_score
mk_promo_go:
    ld (ps_type),a
    ld b,a
    ld a,(mk_side)
    cp 1
    jr z,mk_promo_w
    ld a,b
    neg
    ld b,a
mk_promo_w:
    ld a,(mk_to)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
    ; material += side*(valor promo - 100)
    ld a,(ps_type)
    ld e,a
    ld d,0
    ld hl,_piece_value
    add hl,de
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,-100
    add hl,de
    ex de,hl
    ld a,(mk_side)
    cp 1
    jr z,mk_promo_madd
    ld hl,(_material_score)
    or a
    sbc hl,de
    ld (_material_score),hl
    jr mk_to_score
mk_promo_madd:
    ld hl,(_material_score)
    add hl,de
    ld (_material_score),hl
mk_to_score:
    ld a,(mk_to)
    ld (ps_sq),a
    ld a,(mk_side)
    ld (ps_side),a
    call ps_core
    ld a,(mk_side)
    cp 1
    jr z,mk_to_add
    ld de,(_eval_score)
    ex de,hl
    or a
    sbc hl,de
    ld (_eval_score),hl
    jr mk_king
mk_to_add:
    ld de,(_eval_score)
    add hl,de
    ld (_eval_score),hl
mk_king:
    ld a,(mk_t)
    cp 6
    jp nz,mk_rights
    ld a,(mk_side)
    cp 1
    jr z,mk_king_w
    ld a,(mk_to)
    ld (_king_pos+2),a
    xor a
    ld (_king_pos+3),a
    jr mk_castle_chk
mk_king_w:
    ld a,(mk_to)
    ld (_king_pos),a
    xor a
    ld (_king_pos+1),a
mk_castle_chk:
    ld a,(mk_to)
    ld b,a
    ld a,(mk_from)
    sub b
    cp 2
    jr z,mk_castle
    cp -2
    jp nz,mk_king_rights
mk_castle:
    ld a,(mk_to)
    ld b,a
    ld a,(mk_from)
    cp b
    jr c,mk_castle_ks       ; to > from: pequeno
    ld a,(mk_from)
    sub 4
    ld (mk_rf),a
    ld a,(mk_from)
    dec a
    ld (mk_rt),a
    jr mk_castle_go
mk_castle_ks:
    ld a,(mk_from)
    add a,3
    ld (mk_rf),a
    ld a,(mk_from)
    inc a
    ld (mk_rt),a
mk_castle_go:
    ld a,(mk_rf)
    call at_board
    ld b,a
    ld a,(mk_rf)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),0
    ld a,(mk_rt)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
    ; eval da torre: score(rt)-score(rf), com sinal do lado
    ld a,4
    ld (ps_type),a
    ld a,(mk_side)
    ld (ps_side),a
    ld a,(mk_rt)
    ld (ps_sq),a
    call ps_core
    push hl
    ld a,(mk_rf)
    ld (ps_sq),a
    call ps_core
    pop de
    ex de,hl
    or a
    sbc hl,de               ; hl = diferenca
    ld a,(mk_side)
    cp 1
    jr z,mk_castle_add
    ld de,(_eval_score)
    ex de,hl
    or a
    sbc hl,de
    ld (_eval_score),hl
    jp mk_king_rights
mk_castle_add:
    ld de,(_eval_score)
    add hl,de
    ld (_eval_score),hl
mk_king_rights:
    ld a,(mk_side)
    cp 1
    jr z,mk_kr_w
    ld a,(_castling)
    and 3
    ld (_castling),a
    jr mk_rights
mk_kr_w:
    ld a,(_castling)
    and 12
    ld (_castling),a
mk_rights:
    ; torre sai da casa inicial ou e capturada nela
    ld a,(mk_from)
    or a
    jr z,mk_r0
    ld a,(mk_to)
    or a
    jr nz,mk_r7
mk_r0:
    ld a,(_castling)
    and 13
    ld (_castling),a
mk_r7:
    ld a,(mk_from)
    cp 7
    jr z,mk_r7c
    ld a,(mk_to)
    cp 7
    jr nz,mk_r56
mk_r7c:
    ld a,(_castling)
    and 14
    ld (_castling),a
mk_r56:
    ld a,(mk_from)
    cp 56
    jr z,mk_r56c
    ld a,(mk_to)
    cp 56
    jr nz,mk_r63
mk_r56c:
    ld a,(_castling)
    and 7
    ld (_castling),a
mk_r63:
    ld a,(mk_from)
    cp 63
    jr z,mk_r63c
    ld a,(mk_to)
    cp 63
    jr nz,mk_ep_set
mk_r63c:
    ld a,(_castling)
    and 11
    ld (_castling),a
mk_ep_set:
    ld a,-1
    ld (_ep_sq),a
    xor a
    ld (_ep_sq+1),a
    ld a,(mk_t)
    cp 1
    jr nz,mk_half
    ld a,(mk_to)
    ld b,a
    ld a,(mk_from)
    sub b
    cp 16
    jr z,mk_ep_yes
    cp -16
    jr nz,mk_half
mk_ep_yes:
    ld a,(mk_from)
    ld b,a
    ld a,(mk_to)
    add a,b
    srl a
    ld (_ep_sq),a
    xor a
    ld (_ep_sq+1),a
mk_half:
    ld a,(mk_t)
    cp 1
    jr z,mk_half0
    ld a,(mk_cap)
    or a
    jr nz,mk_half0
    ld hl,(_halfmove_clock)
    inc hl
    ld (_halfmove_clock),hl
    jr mk_side_flip
mk_half0:
    ld hl,0
    ld (_halfmove_clock),hl
mk_side_flip:
    ld a,(mk_side)
    neg
    ld (_side_to_move),a
    bit 7,a
    jr z,mk_sf_pos
    ld a,$FF
    ld (_side_to_move+1),a
    ret
mk_sf_pos:
    xor a
    ld (_side_to_move+1),a
    ret
mk_mv: dw 0
mk_sp: dw 0
mk_from: db 0
mk_to: db 0
mk_promo: db 0
mk_p: db 0
mk_side: db 0
mk_t: db 0
mk_cap: db 0
mk_capsq: db 0
mk_rf: db 0
mk_rt: db 0

; ---------- unmake_move() ----------
_unmake_move:
    ld hl,(_ply_sp)
    dec hl
    ld (_ply_sp),hl
    ld (mk_sp),hl
    add hl,hl
    ld de,_undo_move
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld (mk_mv),de
    ld a,e
    and 63
    ld (mk_from),a
    ld a,d
    and 15
    add a,a
    add a,a
    ld b,a
    ld a,e
    srl a
    srl a
    srl a
    srl a
    srl a
    srl a
    or b
    and 63
    ld (mk_to),a
    ld a,d
    srl a
    srl a
    srl a
    srl a
    and 7
    ld (mk_promo),a
    ld a,(mk_to)
    call at_board
    ld (mk_p),a
    bit 7,a
    jr z,um_white
    ld a,-1
    ld (mk_side),a
    jr um_type
um_white:
    ld a,1
    ld (mk_side),a
um_type:
    ld a,(mk_promo)
    or a
    jr nz,um_pawn
    ld a,(mk_p)
    bit 7,a
    jr z,um_tpos
    neg
um_tpos:
    ld (mk_t),a
    jr um_cap
um_pawn:
    ld a,1
    ld (mk_t),a
um_cap:
    ld hl,(mk_sp)
    ld de,_undo_captured
    add hl,de
    ld a,(hl)
    ld (mk_cap),a
    ; roque: devolve a torre
    ld a,(mk_p)
    bit 7,a
    jr z,um_kchk
    neg
um_kchk:
    cp 6
    jr nz,um_board
    ld a,(mk_to)
    ld b,a
    ld a,(mk_from)
    sub b
    cp 2
    jr z,um_castle
    cp -2
    jr nz,um_board
um_castle:
    ld a,(mk_to)
    ld b,a
    ld a,(mk_from)
    cp b
    jr c,um_cks
    ld a,(mk_from)
    sub 4
    ld (mk_rf),a
    ld a,(mk_from)
    dec a
    ld (mk_rt),a
    jr um_cgo
um_cks:
    ld a,(mk_from)
    add a,3
    ld (mk_rf),a
    ld a,(mk_from)
    inc a
    ld (mk_rt),a
um_cgo:
    ld a,(mk_rt)
    call at_board
    ld b,a
    ld a,(mk_rt)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),0
    ld a,(mk_rf)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
um_board:
    ld a,(mk_t)
    ld b,a
    ld a,(mk_side)
    cp 1
    jr z,um_bw
    ld a,b
    neg
    ld b,a
um_bw:
    ld a,(mk_from)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
    ld a,(mk_to)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),0
    ld a,(mk_cap)
    or a
    jr z,um_king
    ld a,(mk_to)
    ld (mk_capsq),a
    ld a,(mk_t)
    cp 1
    jr nz,um_cap_put
    ld hl,(mk_sp)
    ld de,_undo_ep
    add hl,de
    ld a,(hl)
    ld b,a
    ld a,(mk_to)
    cp b
    jr nz,um_cap_put
    ld a,(mk_from)
    and 7
    ld b,a
    ld a,(mk_to)
    and 7
    cp b
    jr z,um_cap_put
    ld a,(mk_side)
    cp 1
    jr z,um_ep_w
    ld a,(mk_to)
    add a,8
    jr um_ep_sq
um_ep_w:
    ld a,(mk_to)
    sub 8
um_ep_sq:
    ld (mk_capsq),a
um_cap_put:
    ld a,(mk_cap)
    ld b,a
    ld a,(mk_capsq)
    ld e,a
    ld d,0
    ld hl,_board
    add hl,de
    ld (hl),b
um_king:
    ld a,(mk_t)
    cp 6
    jr nz,um_restore
    ld a,(mk_side)
    cp 1
    jr z,um_kw
    ld a,(mk_from)
    ld (_king_pos+2),a
    xor a
    ld (_king_pos+3),a
    jr um_restore
um_kw:
    ld a,(mk_from)
    ld (_king_pos),a
    xor a
    ld (_king_pos+1),a
um_restore:
    ld hl,(mk_sp)
    ld de,_undo_castling
    add hl,de
    ld a,(hl)
    ld (_castling),a
    xor a
    ld (_castling+1),a
    ld hl,(mk_sp)
    ld de,_undo_ep
    add hl,de
    ld a,(hl)
    ld (_ep_sq),a
    bit 7,a
    jr z,um_ep_pos
    ld a,$FF
    ld (_ep_sq+1),a
    jr um_half
um_ep_pos:
    xor a
    ld (_ep_sq+1),a
um_half:
    ld hl,(mk_sp)
    ld de,_undo_half
    add hl,de
    ld a,(hl)
    ld (_halfmove_clock),a
    xor a
    ld (_halfmove_clock+1),a
    ld hl,(mk_sp)
    add hl,hl
    ld de,_undo_eval
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld (_eval_score),de
    ld hl,(mk_sp)
    add hl,hl
    ld de,_undo_material
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld (_material_score),de
    ld a,(mk_side)
    ld (_side_to_move),a
    bit 7,a
    jr z,um_sf_pos
    ld a,$FF
    ld (_side_to_move+1),a
    ret
um_sf_pos:
    xor a
    ld (_side_to_move+1),a
    ret

; ---------- order_scores(buf, n, scores) ----------
_order_scores:
    push ix
    ld ix,0
    add ix,sp
    ld l,(ix+8)
    ld h,(ix+9)
    ld (os_buf),hl
    ld a,(ix+6)
    ld (os_n),a
    ld l,(ix+4)
    ld h,(ix+5)
    ld (os_scores),hl
    pop ix
    xor a
    ld (os_i),a
os_loop:
    ld a,(os_i)
    ld b,a
    ld a,(os_n)
    cp b
    ret z
    ret c
    ld a,(os_i)
    ld l,a
    ld h,0
    add hl,hl
    ld de,(os_buf)
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)               ; de = lance
    ld (os_mv),de
    ld a,d
    and 15
    add a,a
    add a,a
    ld b,a
    ld a,e
    srl a
    srl a
    srl a
    srl a
    srl a
    srl a
    or b
    and 63
    ld (os_to),a
    call at_board
    or a
    jr z,os_ep
    bit 7,a
    jr z,os_vpos
    neg
os_vpos:
    ld e,a
    ld d,0
    ld hl,_order_value
    add hl,de
    ld a,(hl)
    jr os_promo
os_ep:
    xor a
    ld (os_sc),a
    ld a,(_ep_sq)
    ld b,a
    ld a,(os_to)
    cp b
    jr nz,os_promo2
    ld a,(os_mv)
    and 63
    call at_board
    bit 7,a
    jr z,os_ep_pos
    neg
os_ep_pos:
    cp 1
    jr nz,os_promo2
    ld a,6
    ld (os_sc),a
    jr os_promo2
os_promo:
    ld (os_sc),a
os_promo2:
    ld a,(os_mv+1)
    srl a
    srl a
    srl a
    srl a
    and 7
    jr z,os_store
    ld a,(os_sc)
    add a,40
    ld (os_sc),a
os_store:
    ld a,(os_i)
    ld e,a
    ld d,0
    ld hl,(os_scores)
    add hl,de
    ld a,(os_sc)
    ld (hl),a
    ld a,(os_i)
    inc a
    ld (os_i),a
    jp os_loop
os_buf: dw 0
os_scores: dw 0
os_mv: dw 0
os_n: db 0
os_i: db 0
os_to: db 0
os_sc: db 0

; ---------- partition_moves(buf, n, scores) -> hl ----------
_partition_moves:
    push ix
    ld ix,0
    add ix,sp
    ld l,(ix+8)
    ld h,(ix+9)
    ld (os_buf),hl
    ld a,(ix+6)
    dec a
    ld (pm_j),a
    ld l,(ix+4)
    ld h,(ix+5)
    ld (os_scores),hl
    pop ix
    xor a
    ld (pm_i),a
pm_loop:
    ld a,(pm_i)
    ld b,a
    ld a,(pm_j)
    cp b
    jp c,pm_done            ; j < i
    ; scores[i] ?
    ld a,(pm_i)
    ld e,a
    ld d,0
    ld hl,(os_scores)
    add hl,de
    ld a,(hl)
    or a
    jr z,pm_check_j
    ld a,(pm_i)
    inc a
    ld (pm_i),a
    jp pm_loop
pm_check_j:
    ld a,(pm_i)
    ld b,a
    ld a,(pm_j)
    cp b
    jp z,pm_done            ; i == j e scores[i] == 0
    ld a,(pm_j)
    ld e,a
    ld d,0
    ld hl,(os_scores)
    add hl,de
    ld a,(hl)
    or a
    jr nz,pm_swap
    ld a,(pm_j)
    dec a
    ld (pm_j),a
    jp pm_loop
pm_swap:
    ; troca buf[i]/buf[j] e scores[i]/scores[j]
    ld a,(pm_i)
    ld l,a
    ld h,0
    add hl,hl
    ld de,(os_buf)
    add hl,de
    push hl
    ld a,(pm_j)
    ld l,a
    ld h,0
    add hl,hl
    ld de,(os_buf)
    add hl,de
    pop de                  ; de=&buf[i], hl=&buf[j]
    ld a,(de)
    ld b,a
    ld a,(hl)
    ld (de),a
    ld a,b
    ld (hl),a
    inc de
    inc hl
    ld a,(de)
    ld b,a
    ld a,(hl)
    ld (de),a
    ld a,b
    ld (hl),a
    ld a,(pm_i)
    ld e,a
    ld d,0
    ld hl,(os_scores)
    add hl,de
    push hl
    ld a,(pm_j)
    ld e,a
    ld d,0
    ld hl,(os_scores)
    add hl,de
    pop de
    ld a,(de)
    ld b,a
    ld a,(hl)
    ld (de),a
    ld a,b
    ld (hl),a
    ld a,(pm_i)
    inc a
    ld (pm_i),a
    ld a,(pm_j)
    dec a
    ld (pm_j),a
    jp pm_loop
pm_done:
    ld a,(pm_i)
    ld l,a
    ld h,0
    ret
pm_i: db 0
pm_j: db 0
#endasm

static int in_check_side(int side)
{
    int k = king_pos[side > 0 ? 0 : 1];
    if (k < 0) return 0;
    return attacked(k, -side);
}

/* Filtra move_buf[ply] para lances legais; devolve a conta. */
static int legal_moves(int side, int ply)
{
    int n = gen_moves(side, ply);
    int *buf = move_buf[ply];
    int i, m = 0;
    for (i = 0; i < n; i++) {
        int mv = buf[i];
        make_move(mv);
        if (!in_check_side(side))
            buf[m++] = mv;
        unmake_move();
    }
    return m;
}

/* Hash de posicao em dois canais de 16 bits (sem aritmetica
 * de 32 bits, que puxaria a biblioteca longa do z88dk). */
static unsigned int hash_pos(int channel)
{
    unsigned int h = channel ? 0x9E37U : 0x811CU;
    int sq;
    for (sq = 0; sq < 64; sq++) {
        h ^= (unsigned int)(board[sq] + 8 + sq);
        h = h * (channel ? 0x45D9U : 0x0193U);
        h ^= h >> 11;
    }
    h ^= (unsigned int)(side_to_move > 0 ? 0x9E37 : 0x51F7);
    h ^= (unsigned int)(castling * 257 + (ep_sq + 1) * 17);
    return h;
}

static int insufficient_material(void)
{
    int sq, p, t, minors = 0, bishops = 0, bishop_colors = 0;
    for (sq = 0; sq < 64; sq++) {
        p = board[sq];
        if (!p) continue;
        t = PTY(p);
        if (t == PT_PAWN || t == PT_ROOK || t == PT_QUEEN)
            return 0;
        if (t == PT_KNIGHT || t == PT_BISHOP) {
            minors++;
            if (t == PT_BISHOP) {
                bishops++;
                bishop_colors |= 1 << (((sq & 7) + (sq >> 3)) & 1);
            }
        }
    }
    if (minors <= 1) return 1;
    if (minors == 2 && bishops == 2 && bishop_colors != 3)
        return 1;           /* bispos de casas da mesma cor */
    return 0;
}

/* Atualiza xeque, conta de legais e resultado da partida. */
static void update_status(void)
{
    int reps = 0;
    int i;
    in_check_flag = in_check_side(side_to_move);
    legal_count = legal_moves(side_to_move, 0);
    if (legal_count == 0) {
        if (in_check_flag)
            result_code = side_to_move > 0 ? 2 : 1;
        else
            result_code = 4;                /* afogamento */
        return;
    }
    if (halfmove_clock >= 100 || insufficient_material() ||
        moves_played >= MAXHIST - 16) {
        result_code = 3;
        return;
    }
    for (i = 0; i <= moves_played; i++)
        if (hist_hash[i] == hist_hash[moves_played] &&
            hist_hash2[i] == hist_hash2[moves_played])
            reps++;
    if (reps >= 3)
        result_code = 3;                    /* tripla repeticao */
}

/* ---------------- busca (negamax alfa-beta) ---------------- */
static int eval_side(void)
{
    return side_to_move > 0 ? eval_score : -eval_score;
}

static int qsearch(int alpha, int beta, int ply)
{
    int stand, best, n, i, score;
    unsigned char scores[MAXMOVES];
    if ((++node_sub & 15) == 0)
        nodes_searched++;
    if (nodes_searched > node_cap) {
        search_abort = 1;
        return eval_side();
    }
    stand = eval_side();
    if (stand >= beta)
        return beta;
    best = stand;
    if (stand > alpha)
        alpha = stand;
    if (ply >= MAXPLY - 1)
        return best;
    n = gen_moves(side_to_move, ply);
    order_scores(move_buf[ply], n, scores);
    n = partition_moves(move_buf[ply], n, scores);
    for (i = 0; i < n; i++) {
        int mv = move_buf[ply][i];
        make_move(mv);
        if (in_check_side(-side_to_move)) {
            unmake_move();
            continue;
        }
        score = -qsearch(-beta, -alpha, ply + 1);
        unmake_move();
        if (search_abort)
            return best;
        if (score > best) {
            best = score;
            if (score > alpha)
                alpha = score;
            if (alpha >= beta)
                break;
        }
    }
    return best;
}

static int negamax(int depth, int alpha, int beta, int ply)
{
    int n, i, legal = 0, best = -INF_SCORE;
    unsigned char scores[MAXMOVES];
    if ((++node_sub & 15) == 0)
        nodes_searched++;
    if (nodes_searched > node_cap) {
        search_abort = 1;
        return eval_side();
    }
    if (halfmove_clock >= 100)
        return 0;
    if (depth <= 0) {
        if (level_no >= 2)
            return qsearch(alpha, beta, ply);
        return eval_side();
    }
    n = gen_moves(side_to_move, ply);
    order_scores(move_buf[ply], n, scores);
    partition_moves(move_buf[ply], n, scores);
    for (i = 0; i < n; i++) {
        int mv = move_buf[ply][i];
        int score;
        make_move(mv);
        if (in_check_side(-side_to_move)) {
            unmake_move();
            continue;
        }
        legal++;
        score = -negamax(depth - 1, -beta, -alpha, ply + 1);
        unmake_move();
        if (search_abort && legal > 1)
            return best;
        if (score > best) {
            best = score;
            if (score > alpha)
                alpha = score;
            if (alpha >= beta)
                break;
        }
    }
    if (!legal) {
        if (in_check_side(side_to_move))
            return -MATE_SCORE + ply;       /* mate mais rapido */
        return 0;                           /* afogamento */
    }
    return best;
}

static unsigned int rand16(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return rng_state >> 4;
}

/* Melhor lance do lado da vez; -1 se nao ha lance legal. */
static int search_root(void)
{
    int depth = level_no;                   /* 1, 2 ou 3 */
    int n, i, best_mv = -1, best = -INF_SCORE;
    unsigned char scores[MAXMOVES];
    int alpha = -INF_SCORE;
    nodes_searched = 0;
    search_abort = 0;
    node_cap = level_no == 1 ? 1250U :
               level_no == 2 ? 2500U : 5000U;
    node_sub = 0;
    n = gen_moves(side_to_move, 0);
    order_scores(move_buf[0], n, scores);
    partition_moves(move_buf[0], n, scores);
    for (i = 0; i < n; i++) {
        int mv = move_buf[0][i];
        int score;
        make_move(mv);
        if (in_check_side(-side_to_move)) {
            unmake_move();
            continue;
        }
        score = -negamax(depth - 1, -INF_SCORE, -alpha, 1);
        unmake_move();
        if (level_no == 1)
            score += (int)(rand16() % 121U) - 60;   /* ruido */
        if (best_mv < 0 || score > best) {
            best = score;
            best_mv = mv;
            if (score > alpha)
                alpha = score;
        }
        if (search_abort && best_mv >= 0)
            break;
    }
    return best_mv;
}

/* ---------------- notacao e aplicacao real ---------------- */
static void square_name(int sq, char *out)
{
    out[0] = (char)('A' + (sq & 7));
    out[1] = (char)('1' + (sq >> 3));
    out[2] = 0;
}

/* Notacao portuguesa curta (CF3, EXD5, O-O, D8=D); o sinal de
 * xeque/mate e acrescentado depois de aplicado o lance. */
static void build_notation(int mv, char *out)
{
    int from = mv & 63;
    int to = (mv >> 6) & 63;
    int promo = (mv >> 12) & 7;
    int p = board[from];
    int t = PTY(p);
    int capture = board[to] != 0;
    int i = 0;
    if (t == PT_PAWN && to == ep_sq && !capture &&
        (from & 7) != (to & 7))
        capture = 1;
    if (t == PT_KING && iabs(to - from) == 2) {
        const char *s = to > from ? "O-O" : "O-O-O";
        while (*s) out[i++] = *s++;
        out[i] = 0;
        return;
    }
    if (t == PT_PAWN) {
        if (capture) {
            out[i++] = (char)('A' + (from & 7));
            out[i++] = 'X';
        }
    } else {
        out[i++] = piece_letter[t];
        if (capture) out[i++] = 'X';
    }
    out[i++] = (char)('A' + (to & 7));
    out[i++] = (char)('1' + (to >> 3));
    if (promo) {
        out[i++] = '=';
        out[i++] = piece_letter[promo];
    }
    out[i] = 0;
}

static void notation_suffix(void)
{
    int i = 0;
    while (last_notation[i]) i++;
    if (result_code == 1 || result_code == 2)
        last_notation[i++] = '#';
    else if (in_check_flag)
        last_notation[i++] = '+';
    last_notation[i] = 0;
}

static void mirror_score(void)
{
    int v = material_score / 100;
    if (v < 0) v = -v;
    if (v > 99) v = 99;
    *(volatile unsigned char *)0x0123 = (unsigned char)(v / 10);
    *(volatile unsigned char *)0x0124 = (unsigned char)(v % 10);
}

/* Aplica lance real da partida (jogador ou computador). */
static void apply_real(int mv)
{
    int captured;
    int i;
    build_notation(mv, last_notation);
    for (i = 0; i < 64; i++)
        if (dest_mask[i]) dirty_mask[i] = 1;
    if (last_from >= 0) dirty_mask[last_from] = 1;
    if (last_to >= 0) dirty_mask[last_to] = 1;
    if (hint_from >= 0) dirty_mask[hint_from] = 1;
    if (hint_to >= 0) dirty_mask[hint_to] = 1;
    if (selected_sq >= 0) dirty_mask[selected_sq] = 1;
    dirty_mask[cursor_sq] = 1;
    dirty_mask[mv & 63] = 1;
    dirty_mask[(mv >> 6) & 63] = 1;
    if (PTY(board[mv & 63]) == PT_KING &&
        iabs(((mv >> 6) & 63) - (mv & 63)) == 2) {
        int from = mv & 63;
        int to = (mv >> 6) & 63;
        dirty_mask[to > from ? from + 3 : from - 4] = 1;
        dirty_mask[to > from ? from + 1 : from - 1] = 1;
    }
    if (PTY(board[mv & 63]) == PT_PAWN &&
        ((mv >> 6) & 63) == ep_sq && !board[(mv >> 6) & 63])
        dirty_mask[((mv >> 6) & 63) +
                   (side_to_move > 0 ? -8 : 8)] = 1;
    make_move(mv);
    captured = undo_captured[ply_sp - 1];
    if (captured) {
        if (side_to_move < 0) {             /* brancas capturaram */
            if (cap_w_count < 16)
                cap_by_white[cap_w_count++] =
                    (signed char)ptype(captured);
        } else {
            if (cap_b_count < 16)
                cap_by_black[cap_b_count++] =
                    (signed char)ptype(captured);
        }
    }
    last_from = mv & 63;
    last_to = (mv >> 6) & 63;
    last_promo = (mv >> 12) & 7;
    moves_played++;
    undo_depth++;
    if (moves_played <= MAXHIST) {
        hist_hash[moves_played] = hash_pos(0);
        hist_hash2[moves_played] = hash_pos(1);
    }
    selected_sq = -1;
    typed_from = -1;
    typed_len = 0;
    typed_buf[0] = 0;
    hint_from = hint_to = -1;
    update_status();
    notation_suffix();
    mirror_score();
}

/* Desfaz um lance real (com capturas e historico). */
static void undo_real(void)
{
    int captured = undo_captured[ply_sp - 1];
    if (captured) {
        if (side_to_move < 0) {             /* quem capturou: brancas */
            if (cap_w_count > 0) cap_w_count--;
        } else {
            if (cap_b_count > 0) cap_b_count--;
        }
    }
    unmake_move();
    moves_played--;
    undo_depth--;
    result_code = 0;
    last_from = last_to = -1;
    last_notation[0] = 0;
    selected_sq = -1;
    hint_from = hint_to = -1;
    update_status();
    mirror_score();
}

static void setup_initial(void)
{
    static const signed char back[8] = {
        PT_ROOK, PT_KNIGHT, PT_BISHOP, PT_QUEEN,
        PT_KING, PT_BISHOP, PT_KNIGHT, PT_ROOK
    };
    int f;
    for (f = 0; f < 64; f++) board[f] = 0;
    for (f = 0; f < 8; f++) {
        board[f] = back[f];
        board[8 + f] = PT_PAWN;
        board[48 + f] = -PT_PAWN;
        board[56 + f] = -back[f];
    }
    side_to_move = 1;
    castling = 15;
    ep_sq = -1;
    halfmove_clock = 0;
    moves_played = 0;
    ply_sp = 0;
    undo_depth = 0;
    result_code = 0;
    last_from = last_to = -1;
    last_notation[0] = 0;
    hint_from = hint_to = -1;
    selected_sq = -1;
    typed_from = -1;
    typed_len = 0;
    typed_buf[0] = 0;
    cap_w_count = cap_b_count = 0;
    find_kings();
    compute_eval();
    hist_hash[0] = hash_pos(0);
    hist_hash2[0] = hash_pos(1);
    update_status();
    mirror_score();
}

/* Ressincroniza apos posicao montada de fora (smoke test). */
static void resync_setup(void)
{
    ply_sp = moves_played;
    undo_depth = 0;
    result_code = 0;
    last_from = last_to = -1;
    last_notation[0] = 0;
    hint_from = hint_to = -1;
    selected_sq = -1;
    typed_from = -1;
    typed_len = 0;
    typed_buf[0] = 0;
    cap_w_count = cap_b_count = 0;
    find_kings();
    compute_eval();
    if (moves_played >= 0 && moves_played <= MAXHIST) {
        hist_hash[moves_played] = hash_pos(0);
        hist_hash2[moves_played] = hash_pos(1);
    }
    update_status();
    mirror_score();
    setup_dirty = 0;
}

/* ---------------- desenho ---------------- */
static const char *status_text(void)
{
    if (result_code == 1 || result_code == 2)
        return "XEQUE-MATE!";
    if (result_code == 4)
        return "AFOGAMENTO";
    if (result_code == 3)
        return "EMPATE";
    if (game_state == 2)
        return "PENSANDO";
    if (game_state == 4)
        return "PROMOVA: D T B C";
    if (in_check_flag && side_to_move == player_side)
        return "XEQUE!";
    if (side_to_move == player_side)
        return "SUA VEZ";
    return "VEZ DO PC";
}

static int disp_file(int sq)
{
    int f = sq & 7;
    return flip_view ? 7 - f : f;
}

static int disp_row(int sq)             /* 0 = topo da tela */
{
    int r = sq >> 3;
    return flip_view ? r : 7 - r;
}

#ifndef SG6
/* Pecas desenhadas 8x16 logicos (aparecem 16x16 na tela):
 * '#' corpo, 'o' detalhe. Desenho original. */
static const char *piece_glyph[7][16] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    { /* peao */
        "...##...", "..####..", "..#oo#..", "..####..",
        "...##...", "..####..", ".######.", "...##...",
        "...##...", "..####..", "..####..", ".######.",
        ".######.", "########", "########", "........"
    },
    { /* cavalo */
        "....##..", "...####.", "..#####.", ".##o###.",
        ".######.", "..####..", "...###..", "...###..",
        "..####..", "..####..", ".#####..", ".#####..",
        ".######.", "########", "########", "........"
    },
    { /* bispo */
        "...##...", "..####..", "..#oo#..", ".##oo##.",
        ".######.", ".######.", "..####..", ".######.",
        "...##...", "...##...", "..####..", ".######.",
        ".######.", "########", "########", "........"
    },
    { /* torre */
        "##.##.##", "##.##.##", "########", ".######.",
        ".##oo##.", ".######.", ".######.", ".######.",
        ".######.", ".######.", "..####..", ".######.",
        ".######.", "########", "########", "........"
    },
    { /* dama */
        "#..##..#", "##.##.##", "########", ".######.",
        ".##oo##.", ".######.", "..####..", ".######.",
        ".######.", ".######.", "..####..", ".######.",
        ".######.", "########", "########", "........"
    },
    { /* rei */
        "...##...", "...##...", ".######.", "...##...",
        "..####..", ".######.", ".##oo##.", ".######.",
        "..####..", ".######.", ".######.", "..####..",
        ".######.", "########", "########", "........"
    }
};

#define BOARD_X 14
#define BOARD_Y 18
#define SQ_W 10
#define SQ_H 20

/* Sprites das pecas 12x18 logicos (glifo 8x16 + contorno),
 * pares mascara/dados 2bpp por linha, gerados da arte acima:
 * [tipo][0=brancas,1=pretas]. CG6: brancas amarelas com linha
 * azul, pretas vermelhas com linha verde. RG6: brancas com
 * linha preta, pretas com linha branca. */
#ifdef MONO
static const unsigned char piece_spr[7][2][108] = {
    {{0},{0}},
    { /* peao */
        {0x00,0x00,0xF0,0x00,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0x0C,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x00,0xFF,0xF0,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x00,0x00,0xF0,0xF0,0x00,0x00,0x03,0x03,0xFC,0x0C,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x0F,0x0C,0xFF,0xF3,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x03,0x03,0xFC,0x0C,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0F,0xFF,0x0F,0x00,0x00,0x03,0x03,0xFC,0x0C,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0x3F,0x3F,0xFF,0xFF,0xC0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* cavalo */
        {0x00,0x00,0x3C,0x00,0x00,0x00,0x00,0x00,0xFF,0x3C,0x00,0x00,0x03,0x00,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0x3F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x03,0x00,0xFF,0xFC,0x00,0x00,0x03,0x00,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x00,0x00,0x3C,0x3C,0x00,0x00,0x00,0x00,0xFF,0xC3,0x00,0x00,0x03,0x03,0xFF,0x00,0xC0,0xC0,0x0F,0x0C,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0xC0,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x03,0x03,0xFF,0x03,0x00,0x00,0x03,0x03,0xFF,0x03,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0x3F,0x3F,0xFF,0xFF,0xC0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* bispo */
        {0x00,0x00,0xF0,0x00,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0x0C,0x00,0x00,0x3F,0x0F,0xFF,0x0F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x00,0xFF,0xF0,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x00,0x00,0xF0,0xF0,0x00,0x00,0x03,0x03,0xFC,0x0C,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x0F,0x0C,0xFF,0xF3,0x00,0x00,0x3F,0x30,0xFF,0xF0,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0F,0xFF,0x0F,0x00,0x00,0x03,0x03,0xFC,0x0C,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0x3F,0x3F,0xFF,0xFF,0xC0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* torre */
        {0x3C,0x00,0xF3,0x00,0xC0,0x00,0xFF,0x3C,0xFF,0xF3,0xF0,0xC0,0xFF,0x3C,0xFF,0xF3,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0x0F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x3C,0x3C,0xF3,0xF3,0xC0,0xC0,0xFF,0xC3,0xFF,0x0C,0xF0,0x30,0xFF,0xC3,0xFF,0x0C,0xF0,0x30,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0xF0,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0x3F,0x3F,0xFF,0xFF,0xC0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* dama */
        {0x30,0x00,0xF0,0x00,0xC0,0x00,0xFF,0x30,0xFF,0xF0,0xF0,0xC0,0xFF,0x3C,0xFF,0xF3,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0x0F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x30,0x30,0xF0,0xF0,0xC0,0xC0,0xFF,0xCF,0xFF,0x0F,0xF0,0x30,0xFF,0xC3,0xFF,0x0C,0xF0,0x30,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0xF0,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0x3F,0x3F,0xFF,0xFF,0xC0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* rei */
        {0x00,0x00,0xF0,0x00,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x00,0xFF,0xF0,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x00,0xFF,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0x0F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x00,0x00,0xF0,0xF0,0x00,0x00,0x03,0x03,0xFC,0x0C,0x00,0x00,0x0F,0x0F,0xFF,0x0F,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0F,0xFF,0x0F,0x00,0x00,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0xF0,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0x0F,0x0C,0xFF,0x03,0x00,0x00,0x3F,0x30,0xFF,0x00,0xC0,0xC0,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0xFF,0xC0,0xFF,0x00,0xF0,0x30,0x3F,0x3F,0xFF,0xFF,0xC0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00},
    },
};
#else
static const unsigned char piece_spr[7][2][108] = {
    {{0},{0}},
    { /* peao */
        {0x00,0x00,0xF0,0xA0,0x00,0x00,0x03,0x02,0xFC,0x58,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x0F,0x09,0xFF,0xA6,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x03,0x02,0xFC,0x58,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x0A,0xFF,0x5A,0x00,0x00,0x03,0x02,0xFC,0x58,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0xFF,0x95,0xFF,0x55,0xF0,0x60,0xFF,0x95,0xFF,0x55,0xF0,0x60,0x3F,0x2A,0xFF,0xAA,0xC0,0x80,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x00,0x00,0xF0,0x00,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0x0C,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x00,0xFF,0xF0,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* cavalo */
        {0x00,0x00,0x3C,0x28,0x00,0x00,0x00,0x00,0xFF,0x96,0x00,0x00,0x03,0x02,0xFF,0x55,0xC0,0x80,0x0F,0x09,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x95,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x09,0xFF,0x56,0x00,0x00,0x03,0x02,0xFF,0x56,0x00,0x00,0x03,0x02,0xFF,0x56,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0xFF,0x95,0xFF,0x55,0xF0,0x60,0xFF,0x95,0xFF,0x55,0xF0,0x60,0x3F,0x2A,0xFF,0xAA,0xC0,0x80,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x00,0x00,0x3C,0x00,0x00,0x00,0x00,0x00,0xFF,0x3C,0x00,0x00,0x03,0x00,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0x3F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x03,0x00,0xFF,0xFC,0x00,0x00,0x03,0x00,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* bispo */
        {0x00,0x00,0xF0,0xA0,0x00,0x00,0x03,0x02,0xFC,0x58,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x0F,0x09,0xFF,0xA6,0x00,0x00,0x3F,0x25,0xFF,0xA5,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x0A,0xFF,0x5A,0x00,0x00,0x03,0x02,0xFC,0x58,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0xFF,0x95,0xFF,0x55,0xF0,0x60,0xFF,0x95,0xFF,0x55,0xF0,0x60,0x3F,0x2A,0xFF,0xAA,0xC0,0x80,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x00,0x00,0xF0,0x00,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x0F,0x03,0xFF,0x0C,0x00,0x00,0x3F,0x0F,0xFF,0x0F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x00,0xFF,0xF0,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* torre */
        {0x3C,0x28,0xF3,0xA2,0xC0,0x80,0xFF,0x96,0xFF,0x59,0xF0,0x60,0xFF,0x96,0xFF,0x59,0xF0,0x60,0xFF,0x95,0xFF,0x55,0xF0,0x60,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0xA5,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0xFF,0x95,0xFF,0x55,0xF0,0x60,0xFF,0x95,0xFF,0x55,0xF0,0x60,0x3F,0x2A,0xFF,0xAA,0xC0,0x80,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x3C,0x00,0xF3,0x00,0xC0,0x00,0xFF,0x3C,0xFF,0xF3,0xF0,0xC0,0xFF,0x3C,0xFF,0xF3,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0x0F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* dama */
        {0x30,0x20,0xF0,0xA0,0xC0,0x80,0xFF,0x9A,0xFF,0x5A,0xF0,0x60,0xFF,0x96,0xFF,0x59,0xF0,0x60,0xFF,0x95,0xFF,0x55,0xF0,0x60,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0xA5,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0xFF,0x95,0xFF,0x55,0xF0,0x60,0xFF,0x95,0xFF,0x55,0xF0,0x60,0x3F,0x2A,0xFF,0xAA,0xC0,0x80,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x30,0x00,0xF0,0x00,0xC0,0x00,0xFF,0x30,0xFF,0xF0,0xF0,0xC0,0xFF,0x3C,0xFF,0xF3,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0x0F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    },
    { /* rei */
        {0x00,0x00,0xF0,0xA0,0x00,0x00,0x03,0x02,0xFC,0x58,0x00,0x00,0x0F,0x0A,0xFF,0x5A,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x0A,0xFF,0x5A,0x00,0x00,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0xA5,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x3F,0x25,0xFF,0x55,0xC0,0x80,0x0F,0x09,0xFF,0x56,0x00,0x00,0x3F,0x25,0xFF,0x55,0xC0,0x80,0xFF,0x95,0xFF,0x55,0xF0,0x60,0xFF,0x95,0xFF,0x55,0xF0,0x60,0x3F,0x2A,0xFF,0xAA,0xC0,0x80,0x00,0x00,0x00,0x00,0x00,0x00},
        {0x00,0x00,0xF0,0x00,0x00,0x00,0x03,0x00,0xFC,0xF0,0x00,0x00,0x0F,0x00,0xFF,0xF0,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x00,0xFF,0xF0,0x00,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0x0F,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0x0F,0x03,0xFF,0xFC,0x00,0x00,0x3F,0x0F,0xFF,0xFF,0xC0,0x00,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0xFF,0x3F,0xFF,0xFF,0xF0,0xC0,0x3F,0x00,0xFF,0x00,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    },
};
#endif

static void draw_square(int sq)
{
    int f = sq & 7;
    int r = sq >> 3;
    int x = BOARD_X + disp_file(sq) * SQ_W;
    int y = BOARD_Y + disp_row(sq) * SQ_H;
    int light = ((f + r) & 1) != 0;
    int p = board[sq];
    unsigned char bg, mark, sel;
#ifdef MONO
    bg = light ? 1 : 0;
    mark = light ? 0 : 1;
    sel = mark;
#else
    bg = light ? C_GREEN : C_BLUE;
    mark = C_RED;
    sel = C_YELLOW;
#endif
    rect_fast(x, y, SQ_W, SQ_H, bg);
    if (sq == last_from || sq == last_to || sq == hint_from ||
        sq == hint_to) {
        /* cantos: ultimo lance / dica */
        unsigned char c = (sq == hint_from || sq == hint_to) ?
                          sel : mark;
        rect_fast(x, y, 3, 2, c);
        rect_fast(x + SQ_W - 3, y, 3, 2, c);
        rect_fast(x, y + SQ_H - 2, 3, 2, c);
        rect_fast(x + SQ_W - 3, y + SQ_H - 2, 3, 2, c);
    }
    if (p) {
        unsigned char fill, line;
#ifdef MONO
        fill = p > 0 ? 1 : 0;
        line = p > 0 ? 0 : 1;
#else
        fill = p > 0 ? C_YELLOW : C_RED;
        line = p > 0 ? C_BLUE : C_GREEN;
#endif
        (void)fill;
        (void)line;
        blit_sprite(x, y + 1, 3, 18,
                    piece_spr[ptype(p)][p > 0 ? 0 : 1], 0);
    }
    if (dest_mask[sq])
        rect_fast(x + 4, y + 8, 2, 4, mark);
    if (sq == selected_sq) {
        rect_fast(x, y, SQ_W, 2, sel);
        rect_fast(x, y + SQ_H - 2, SQ_W, 2, sel);
        rect_fast(x, y, 1, SQ_H, sel);
        rect_fast(x + SQ_W - 1, y, 1, SQ_H, sel);
    }
    if (sq == cursor_sq && entry_mode == 0 &&
        side_to_move == player_side && !result_code) {
        rect_fast(x, y, SQ_W, 1, mark);
        rect_fast(x, y + SQ_H - 1, SQ_W, 1, mark);
        rect_fast(x, y, 1, SQ_H, mark);
        rect_fast(x + SQ_W - 1, y, 1, SQ_H, mark);
    }
}

static void draw_panel(void)
{
    int x = 97;
    char buf[10];
    rect_fast(x, 18, 31, 160, C_BG);
    draw_text(x, 20, "NIVEL", C_TEXT2, 1);
    draw_num(x, 27, (unsigned int)level_no, 1, C_TEXT);
    draw_text(x, 38, "VOCE", C_TEXT2, 1);
    draw_text(x, 45, player_side > 0 ? "BRANCAS" : "PRETAS",
              C_TEXT, 1);
    draw_text(x, 56, "ULTIMO", C_TEXT2, 1);
    draw_text(x, 63, last_notation[0] ? last_notation : "-",
              C_TEXT, 1);
    draw_text(x, 74, "SALDO", C_TEXT2, 1);
    {
        int v = material_score / 100;
        buf[0] = v > 0 ? '+' : v < 0 ? '-' : ' ';
        buf[1] = (char)('0' + (v < 0 ? -v : v) % 10);
        buf[2] = 0;
        if (v >= 10 || v <= -10) {
            buf[1] = (char)('0' + (v < 0 ? -v : v) / 10);
            buf[2] = (char)('0' + (v < 0 ? -v : v) % 10);
            buf[3] = 0;
        }
        draw_text(x, 81, buf, C_TEXT, 1);
    }
    draw_text(x, 92, "CAPT.", C_TEXT2, 1);
    {
        signed char *cap = player_side > 0 ? cap_by_white :
                                             cap_by_black;
        int cnt = player_side > 0 ? cap_w_count : cap_b_count;
        int i, cx = x, cy = 99;
        if (!cnt) draw_text(x, 99, "-", C_TEXT, 1);
        for (i = 0; i < cnt && i < 15; i++) {
            buf[0] = piece_letter[cap[i]];
            buf[1] = 0;
            draw_text(cx, cy, buf, C_TEXT, 1);
            cx += 4;
            if (cx > x + 24) {
                cx = x;
                cy += 7;
            }
        }
    }
    draw_text(x, 128, "CURSOR", C_TEXT2, 1);
    if (entry_mode == 1) {
        draw_text(x, 135, typed_len ? typed_buf : "DIGITE",
                  C_TEXT, 1);
    } else {
        square_name(cursor_sq, buf);
        draw_text(x, 135, buf, C_TEXT, 1);
    }
    draw_text(x, 146, "MODO", C_TEXT2, 1);
    draw_text(x, 153, entry_mode ? "DIGITA" : "CURSOR", C_TEXT, 1);
    if (hint_from >= 0) {
        draw_text(x, 164, "DICA", C_TEXT2, 1);
        draw_text(x, 171, hint_notation, C_TEXT, 1);
    }
}

static void draw_status(void)
{
    rect_fast(0, 0, 128, 16, C_BG);
    draw_text(2, 2, "1K ZX CHESS", C_TEXT2, 1);
    draw_text(2, 9, status_text(), C_TEXT, 1);
    draw_num(112, 2, (unsigned int)(moves_played / 2 + 1), 2,
             C_TEXT);
}

static void draw_game(void)
{
    int sq, i;
    char buf[3];
    rect_fast(0, 0, 128, 192, C_BG);
    draw_status();
    for (sq = 0; sq < 64; sq++)
        draw_square(sq);
    /* coordenadas: fileiras a esquerda, colunas embaixo */
    for (i = 0; i < 8; i++) {
        int rank = flip_view ? i : 7 - i;
        int file = flip_view ? 7 - i : i;
        buf[0] = (char)('1' + rank);
        buf[1] = 0;
        draw_text(6, BOARD_Y + i * SQ_H + 8, buf, C_TEXT, 1);
        buf[0] = (char)('A' + file);
        draw_text(BOARD_X + i * SQ_W + 3, 181, buf, C_TEXT, 1);
    }
    draw_panel();
    if (result_code)
        draw_text(14, 181, "M TITULO  U DESFAZ", C_TEXT, 1);
}

static void draw_title(void)
{
    rect_fast(0, 0, 128, 192, C_BG);
    draw_text_c(6, "1K ZX", C_TEXT, 3);
    draw_text_c(26, "CHESS", C_TEXT, 3);
    draw_text_c(48, "XADREZ CONTRA O", C_TEXT2, 1);
    draw_text_c(56, "COMPUTADOR", C_TEXT2, 1);
    blit_sprite(42, 64, 3, 18, piece_spr[PT_KING][0], 0);
    blit_sprite(72, 64, 3, 18, piece_spr[PT_QUEEN][1], 0);
    draw_text_c(90, "1 FACIL 2 MEDIO 3 FORTE", C_TEXT, 1);
    draw_text_c(100, player_side > 0 ? "W VOCE DE BRANCAS" :
                                       "B VOCE DE PRETAS",
                C_TEXT, 1);
    draw_text_c(112, "CURSOR O P Q A + M", C_TEXT2, 1);
    draw_text_c(120, "T DIGITA E2E4  U DESFAZ", C_TEXT2, 1);
    draw_text_c(128, "F VIRA  H DICA  N TITULO", C_TEXT2, 1);
    draw_text_c(144, "PREPARADO PELO DR MARCELO", C_TEXT2, 1);
    draw_text_c(152, "COELHO SILVA OAB-ES 28266", C_TEXT2, 1);
    draw_text_c(178, "ORIGINAL ZX81 DAVID HORNE", C_TEXT2, 1);
}

#else /* SG6: letras de bloco, sem texto misturado */
/* Letra mini 3x3 (pecas, coordenadas e credito): a casa SG6
 * tem 4 elementos de altura e a letra precisa de respiro. */
static const char sg_mini_chars[] = "ABCDEFGH12345678PCBTDRWOL";
static const unsigned char sg_mini_rows[][3] = {
    {2,5,7},{6,7,6},{3,4,3},{6,5,7},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},
    {2,6,2},{6,2,7},{6,2,6},{5,7,1},{7,6,3},{3,6,7},{7,1,2},
    {5,7,5},
    {6,5,4},{3,4,3},{6,7,6},{7,2,2},{6,5,7},{6,6,5},
    {5,7,7},{2,5,7},{4,4,7}
};
static void sg_mini(int ex, int ey, char ch, unsigned char c)
{
    int i, r, col;
    const unsigned char *rows = 0;
    for (i = 0; sg_mini_chars[i]; i++)
        if (sg_mini_chars[i] == ch) {
            rows = sg_mini_rows[i];
            break;
        }
    if (!rows) return;
    for (r = 0; r < 3; r++)
        for (col = 0; col < 3; col++)
            if (rows[r] & (4 >> col))
                sg_plot_el(ex + col, ey + r, c);
}

static void sg_mini_text(int ex, int ey, const char *str,
                         unsigned char c)
{
    for (; *str; str++) {
        if (*str != ' ')
            sg_mini(ex, ey, *str, c);
        ex += 3;
    }
}

#define SG_BOARD_X 8
#define SG_BOARD_Y 12
#define SG_SQ_W 6
#define SG_SQ_H 4

static void draw_square(int sq)
{
    int f = sq & 7;
    int r = sq >> 3;
    int x = SG_BOARD_X + disp_file(sq) * SG_SQ_W;
    int y = SG_BOARD_Y + disp_row(sq) * SG_SQ_H;
    int light = ((f + r) & 1) != 0;
    int p = board[sq];
    int i, j;
    for (j = 0; j < SG_SQ_H; j++)
        for (i = 0; i < SG_SQ_W; i++)
            sg_plot_el(x + i, y + j, C_BG);
    if (light)
        for (j = 0; j < SG_SQ_H; j++)
            sg_plot_el(x, y + j, C_GREEN);
    if (sq == last_from || sq == last_to)
        sg_plot_el(x + 5, y + 3, C_BLUE);
    if (sq == hint_from || sq == hint_to)
        sg_plot_el(x + 5, y, C_BLUE);
    if (p)
        sg_mini(x + 2, y, piece_letter[ptype(p)],
                p > 0 ? C_YELLOW : C_RED);
    if (dest_mask[sq])
        sg_plot_el(x + 5, y + 1, C_BLUE);
    if (sq == selected_sq) {
        sg_plot_el(x + 1, y, C_YELLOW);
        sg_plot_el(x + 1, y + 3, C_YELLOW);
    }
    if (sq == cursor_sq && entry_mode == 0 &&
        side_to_move == player_side && !result_code) {
        sg_plot_el(x + 5, y, C_RED);
        sg_plot_el(x + 5, y + 3, C_RED);
        sg_plot_el(x + 1, y, C_RED);
        sg_plot_el(x + 1, y + 3, C_RED);
    }
}

static void draw_status(void)
{
    int i, j;
    char buf[24];
    for (j = 0; j < 11; j++)
        for (i = 0; i < 64; i++)
            sg_plot_el(i, j, C_BG);
    sg_text_el(1, 0, "1K ZX CHESS", C_GREEN, 1);
    buf[0] = 'N';
    buf[1] = (char)('0' + level_no);
    buf[2] = 0;
    sg_text_el(46, 0, buf, C_YELLOW, 1);
    sg_text_el(56, 0, player_side > 0 ? "BR" : "PR", C_YELLOW, 1);
    sg_text_el(1, 6, status_text(), C_YELLOW, 1);
    if (last_notation[0])
        sg_text_el(44, 6, last_notation, C_GREEN, 1);
    if (entry_mode == 1 && typed_len)
        sg_text_el(44, 6, typed_buf, C_RED, 1);
}

static void draw_game(void)
{
    int sq, i;
    memset((void *)0x8000, 0, 512);
    draw_status();
    for (sq = 0; sq < 64; sq++)
        draw_square(sq);
    for (i = 0; i < 8; i++) {
        int rank = flip_view ? i : 7 - i;
        int file = flip_view ? 7 - i : i;
        sg_mini(2, SG_BOARD_Y + i * SG_SQ_H,
                (char)('1' + rank), C_GREEN);
        if (!result_code)
            sg_mini(SG_BOARD_X + i * SG_SQ_W + 2, 44,
                    (char)('A' + file), C_GREEN);
    }
    if (result_code)
        sg_mini_text(8, 44, "M TITULO U DESFAZ", C_YELLOW);
}

static void draw_title(void)
{
    memset((void *)0x8000, 0, 512);
    sg_text_el(10, 1, "1K ZX", C_YELLOW, 2);
    sg_text_el(10, 12, "CHESS", C_YELLOW, 2);
    sg_text_el(4, 23, "XADREZ X O PC", C_GREEN, 1);
    sg_mini(14, 28, 'P', C_YELLOW);
    sg_mini(20, 28, 'C', C_YELLOW);
    sg_mini(26, 28, 'B', C_YELLOW);
    sg_mini(32, 28, 'T', C_RED);
    sg_mini(38, 28, 'D', C_RED);
    sg_mini(44, 28, 'R', C_RED);
    sg_text_el(4, 32, "NIVEL 1 2 3", C_YELLOW, 1);
    sg_text_el(4, 38, player_side > 0 ? "W VOCE BRANCAS" :
                                        "B VOCE PRETAS",
               C_GREEN, 1);
    sg_mini_text(1, 44, "DR MARCELO COELHO SILVA", C_GREEN);
}
#endif

/* Redesenho parcial apos um lance: so as casas afetadas. */
static void draw_dirty(void)
{
    int sq;
    if (result_code) {
        for (sq = 0; sq < 64; sq++) dirty_mask[sq] = 0;
        draw_game();
        return;
    }
    for (sq = 0; sq < 64; sq++)
        if (dirty_mask[sq]) {
            dirty_mask[sq] = 0;
            draw_square(sq);
        }
    draw_status();
#ifndef SG6
    draw_panel();
#endif
}

/* ---------------- fluxo da partida ---------------- */
static void compute_dest_mask(int from)
{
    int n, i;
    for (i = 0; i < 64; i++) dest_mask[i] = 0;
    if (from < 0) return;
    n = legal_moves(side_to_move, 0);
    for (i = 0; i < n; i++)
        if ((move_buf[0][i] & 63) == from)
            dest_mask[(move_buf[0][i] >> 6) & 63] = 1;
}

/* Procura lance legal origem->destino. Devolve o lance, -1 se
 * ilegal, -2 se precisa escolher a promocao. */
static int find_legal(int from, int to, int promo)
{
    int n = legal_moves(side_to_move, 0);
    int i, need_promo = 0;
    for (i = 0; i < n; i++) {
        int mv = move_buf[0][i];
        if ((mv & 63) == from && ((mv >> 6) & 63) == to) {
            int pr = (mv >> 12) & 7;
            if (pr && !promo)
                need_promo = 1;
            else if (pr == promo)
                return mv;
        }
    }
    return need_promo ? -2 : -1;
}

static void after_move_sound(int was_capture)
{
    if (result_code == 1 || result_code == 2)
        sfx_start(6);
    else if (result_code)
        sfx_start(8);
    else if (in_check_flag)
        sfx_start(5);
    else if (last_promo)
        sfx_start(7);
    else if (was_capture)
        sfx_start(3);
    else
        sfx_start(2);
}

static int move_is_capture(int mv)
{
    int from = mv & 63;
    int to = (mv >> 6) & 63;
    if (board[to]) return 1;
    if (ptype(board[from]) == PT_PAWN && to == ep_sq &&
        (from & 7) != (to & 7))
        return 1;
    return 0;
}

/* Tenta lance do jogador; devolve 1 se aplicado. */
static int try_player_move(int from, int to)
{
    int mv = find_legal(from, to, 0);
    int cap;
    if (mv == -2) {
        promo_from = from;
        promo_to = to;
        game_state = 4;
        draw_game();
        return 0;
    }
    if (mv < 0) {
        illegal_count++;
        sfx_start(4);
        selected_sq = -1;
        compute_dest_mask(-1);
        draw_game();
        return 0;
    }
    cap = move_is_capture(mv);
    apply_real(mv);
    player_moves++;
    compute_dest_mask(-1);
    after_move_sound(cap);
    draw_dirty();
    return 1;
}

static void computer_move(void)
{
    int mv, cap;
    game_state = 2;
    draw_status();
    mv = search_root();
    game_state = 1;
    if (mv < 0) {
        update_status();
        draw_game();
        return;
    }
    cap = move_is_capture(mv);
    apply_real(mv);
    computer_moves++;
    cursor_sq = last_to;
    after_move_sound(cap);
    draw_dirty();
}

static void do_undo(void)
{
    if (undo_depth < 2) {
        sfx_start(4);
        return;
    }
    undo_real();
    undo_real();
    undo_count++;
    compute_dest_mask(-1);
    sfx_start(1);
    draw_game();
}

static void do_hint(void)
{
    int mv;
    if (result_code || side_to_move != player_side)
        return;
    game_state = 2;
    draw_status();
    mv = search_root();
    game_state = 1;
    if (mv >= 0) {
        hint_from = mv & 63;
        hint_to = (mv >> 6) & 63;
        build_notation(mv, hint_notation);
        sfx_start(1);
    }
    draw_game();
}

static void cursor_move(int dir)
{
    int f = cursor_sq & 7;
    int r = cursor_sq >> 3;
    int old = cursor_sq;
    if (dir & DIR_LEFT) f += flip_view ? 1 : -1;
    if (dir & DIR_RIGHT) f += flip_view ? -1 : 1;
    if (dir & DIR_UP) r += flip_view ? -1 : 1;
    if (dir & DIR_DOWN) r += flip_view ? 1 : -1;
    if (f < 0) f = 0;
    if (f > 7) f = 7;
    if (r < 0) r = 0;
    if (r > 7) r = 7;
    cursor_sq = r * 8 + f;
    if (cursor_sq != old) {
        draw_square(old);
        draw_square(cursor_sq);
#ifndef SG6
        draw_panel();
#endif
    }
}

static void cursor_fire(void)
{
    int p = board[cursor_sq];
    if (selected_sq >= 0) {
        if (cursor_sq == selected_sq) {
            selected_sq = -1;
            compute_dest_mask(-1);
            draw_game();
            return;
        }
        if (p && pside(p) == player_side) {
            selected_sq = cursor_sq;
            compute_dest_mask(selected_sq);
            sfx_start(1);
            draw_game();
            return;
        }
        try_player_move(selected_sq, cursor_sq);
        return;
    }
    if (p && pside(p) == player_side) {
        selected_sq = cursor_sq;
        compute_dest_mask(selected_sq);
        sfx_start(1);
        draw_game();
    } else {
        sfx_start(4);
    }
}

/* Digitacao de coordenadas: letra, numero, letra, numero. */
static void typed_char(int ch)
{
    if (ch == ']') {                        /* DEL */
        if (typed_len > 0)
            typed_buf[--typed_len] = 0;
        if (typed_len < 2)
            typed_from = -1;
        draw_game();
        return;
    }
    if (typed_len == 0 || typed_len == 2) {
        if (ch < 'A' || ch > 'H') return;
    } else {
        if (ch < '1' || ch > '8') return;
    }
    typed_buf[typed_len++] = (char)ch;
    typed_buf[typed_len] = 0;
    sfx_start(1);
    if (typed_len == 2) {
        typed_from = (typed_buf[1] - '1') * 8 + (typed_buf[0] - 'A');
        selected_sq = typed_from;
        compute_dest_mask(typed_from);
        draw_game();
    } else if (typed_len == 4) {
        int from = (typed_buf[1] - '1') * 8 + (typed_buf[0] - 'A');
        int to = (typed_buf[3] - '1') * 8 + (typed_buf[2] - 'A');
        typed_len = 0;
        typed_buf[0] = 0;
        typed_from = -1;
        try_player_move(from, to);
    } else {
        draw_game();
    }
}

static void promo_char(int ch)
{
    int promo = 0;
    int mv, cap;
    if (ch == 'D') promo = PT_QUEEN;
    else if (ch == 'T') promo = PT_ROOK;
    else if (ch == 'B') promo = PT_BISHOP;
    else if (ch == 'C') promo = PT_KNIGHT;
    else if (ch == ']') {
        game_state = 1;
        selected_sq = -1;
        compute_dest_mask(-1);
        draw_game();
        return;
    } else if (ev_fire) {
        promo = PT_QUEEN;
    } else {
        return;
    }
    mv = find_legal(promo_from, promo_to, promo);
    game_state = 1;
    if (mv < 0) {
        illegal_count++;
        sfx_start(4);
        draw_game();
        return;
    }
    cap = move_is_capture(mv);
    apply_real(mv);
    player_moves++;
    compute_dest_mask(-1);
    after_move_sound(cap);
    draw_dirty();
}

/* Partida completa; devolve ao titulo com N ou no fim + fogo. */
static void play_game(void)
{
    setup_initial();
    flip_view = player_side < 0 ? 1 : 0;
    cursor_sq = player_side > 0 ? 12 : 52;  /* E2 / E7 */
    entry_mode = 0;
    game_state = 1;
    compute_dest_mask(-1);
    draw_game();
    for (;;) {
        if (setup_dirty) {
            resync_setup();
            compute_dest_mask(-1);
            draw_game();
        }
        if (!result_code && side_to_move != player_side &&
            game_state == 1) {
            computer_move();
            continue;
        }
        if (result_code)
            game_state = 3;
        poll_input();
        sfx_tick();
        if (game_state == 4) {
            if (ev_char || ev_fire)
                promo_char(ev_char);
        } else if (result_code) {
            if (ev_char == 'U')
                do_undo();
            else if (ev_char == 'N' || ev_fire)
                return;
        } else if (entry_mode == 1) {
            if (ev_char == 'T') {
                entry_mode = 0;
                typed_len = 0;
                typed_buf[0] = 0;
                typed_from = -1;
                draw_game();
            } else if (ev_char == 'U') {
                do_undo();
            } else if (ev_char == 'N') {
                return;
            } else if (ev_char) {
                typed_char(ev_char);
            }
        } else {
            if (ev_dir)
                cursor_move(ev_dir);
            else if (ev_fire)
                cursor_fire();
            else if (ev_char == 'T' && !control_joystick_mode) {
                entry_mode = 1;
                selected_sq = -1;
                compute_dest_mask(-1);
                draw_game();
            } else if (ev_char == 'U' && !control_joystick_mode) {
                do_undo();
            } else if (ev_char == 'N' && !control_joystick_mode) {
                return;
            } else if (ev_char == 'F' && !control_joystick_mode) {
                flip_view = flip_view ? 0 : 1;
                draw_game();
            } else if (ev_char == 'H' && !control_joystick_mode) {
                do_hint();
            } else if (ev_char == ']') {
                selected_sq = -1;
                compute_dest_mask(-1);
                draw_game();
            }
        }
        frame_wait();
    }
}

/* Titulo: W/B escolhe a cor; 1/2/3 comeca (teclado); fogo do
 * joystick ou M/espaco comeca no nivel 2. */
static void title_screen(void)
{
    game_state = 0;
    result_code = 0;
    draw_title();
    for (;;) {
        poll_input();
        sfx_tick();
        if (ev_char == 'W' || ev_char == 'B') {
            player_side = ev_char == 'W' ? 1 : -1;
            sfx_start(1);
            draw_title();
        } else if (ev_char >= '1' && ev_char <= '3') {
            level_no = ev_char - '0';
            control_joystick_mode = 0;
            rng_state = ticks * 7U + 12345U;
            sfx_start(2);
            return;
        } else if (ev_fire) {
            level_no = 2;
            control_joystick_mode =
                (rows_now[1] & 0x20) ? 1 : 0;
            rng_state = ticks * 7U + 12345U;
            sfx_start(2);
            return;
        }
        frame_wait();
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
    player_side = 1;
    level_no = 2;
    control_joystick_mode = 0;
    setup_dirty = 0;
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
    input_reset();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    __asm__("\tei\n");
    for (;;) {
        title_screen();
        play_game();
    }
    return 0;
}
