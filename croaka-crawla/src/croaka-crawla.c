/*
 * CROAKA-CRAWLA MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir das descricoes publicas do Croaka-Crawla (Quicksilva,
 * ZX81 16K, 1982/83), clone do Frogger de fliperama: o sapo
 * atravessa uma estrada movimentada desviando do trafego, cruza
 * o rio pulando sobre troncos e costas de tartarugas (com
 * crocodilos), e entra numa das vagas da margem oposta; de vez
 * em quando aparece uma mosca (ou sapinho) valendo pontos extras.
 * Ser atingido por veiculo, cair no rio ou tocar as laterais da
 * tela custa uma de tres vidas. Antes da partida escolhe-se a
 * velocidade do jogo de 1 a 100, sendo 1 a mais rapida. Nenhuma
 * ROM foi baixada e nenhum codigo, desenho ou som do original
 * foi copiado: sapo, veiculos, troncos, tartarugas, crocodilos
 * e sons sao originais, feitos para o MC-1000.
 * Sequencia 09 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Regras desta conversao: 5 faixas de estrada (carros e caminhoes
 * em sentidos alternados), faixa de grama no meio, 5 faixas de
 * rio (troncos, tartarugas que mergulham e crocodilos cuja
 * cabeca mata - o dorso e seguro), 5 vagas na margem de cima.
 * O sapo pula nas quatro direcoes (a descricao publica cita
 * esquerda, direita e frente; o pulo para tras entra como no
 * Frogger). Pulo para faixa nova vale 10, vaga vale 50, mosca
 * na vaga vale 200 extras, fechar as 5 vagas sobe de fase com
 * bonus de 1000 e trafego/rio mais rapidos. Vida extra a cada
 * 5000 pontos. Tres vidas. Um jogador.
 *
 * Motor no padrao provado das sequencias 01-08:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada na
 *    partida, placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da
 *    ROM NAO encadeada; tick proprio de 368 Hz, matriz lida
 *    direto pelo AY-3-8910 (reg7 reescrito a cada varredura),
 *    desenho incremental (so as faixas que se moveram e a faixa
 *    do sapo sao redesenhadas).
 *  - Tres variantes do mesmo fonte:
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/
 *    azul/vermelho) - rio azul, estrada vermelha, grama verde,
 *    sapo amarelo.
 *    fiel monocromatica RG6/HGR (-DMONO): 256x192, porta
 *    0x80 = 0x9E (CSS=1: branco/preto), preto sobre branco como
 *    no ZX81; coordenadas logicas 128x192, cada pixel logico
 *    ocupa 2 px RG6.
 *    blocos SG6 (-DSG6): semigrafico 6, 64x48 elementos, porta
 *    0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1, CSS=0), 512 bytes de
 *    VRAM, uma cor por celula de 2x3 elementos - rio e grama em
 *    blocos sobre preto. No MC-1000 de fabrica o A/S e global
 *    na porta $80: a tela inteira e texto, SG4 ou SG6, sem
 *    misturar texto com blocos, entao placar e mensagens vao em
 *    letras de bloco. O EMU1000 nao renderiza SG6; a variante e
 *    conferida em harness proprio (tests/smoke_z80.py decodifica
 *    o SG6 pelo datasheet do MC6847), sem teste em hardware real.
 *  - Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick; M/espaco = teclado (Q sobe, A desce,
 *    O/P lados). Nao misture.
 *
 * Controles: Q/A/O/P pula (teclado) ou joystick 1 nas quatro
 * direcoes. No titulo, O/P escolhe a velocidade 1-100
 * (1 = mais rapida, como no original) e M/espaco ou fogo comeca.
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
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_SKY    4              /* elemento apagado: preto */
#define C_DETAIL 4
#define C_WIN    4              /* janela apagada no bloco */
#elif !defined(MONO)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_SKY    2              /* ceu azul */
#define C_DETAIL 2
#define C_WIN    1              /* janela acesa amarela */
#else
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define C_GREEN  0
#define C_YELLOW 0
#define C_BLUE   0
#define C_RED    0
#define C_SKY    1
#define C_DETAIL 1
#define C_WIN    1
#endif

#define HUD_H    16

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

/* rect_fast SG6 em assembly: a versao em C custava centenas
 * de ciclos por elemento e o campo inteiro levava segundos. */
#asm
_rect_fast:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (rf_c),a
    ld a,(ix+6)
    ld (rf_h),a
    ld a,(ix+8)
    ld (rf_w),a
    ld a,(ix+10)
    ld (rf_y),a
    ld l,(ix+12)
    ld h,(ix+13)
    ld (rf_x),hl
    pop ix
    ld a,(rf_w)
    or a
    ret z
    ld a,(rf_h)
    or a
    ret z
    ; clip x < 0
    ld hl,(rf_x)
    bit 7,h
    jr z,rf_xpos
    ld a,(rf_w)
    ld e,a
    ld d,0
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld a,l
    ld (rf_w),a
    ld hl,0
    ld (rf_x),hl
rf_xpos:
    ld a,(rf_x)
    cp 128
    ret nc
    ; ex1 = x/2, ex2 = (x+w-1)/2 (max 63)
    srl a
    ld (rf_ex1),a
    ld a,(rf_x)
    ld b,a
    ld a,(rf_w)
    add a,b
    dec a
    cp 128
    jr c,rf_ex2ok
    ld a,127
rf_ex2ok:
    srl a
    ld (rf_ex2),a
    ; ey = y/4, ey2 = (y+h-1)/4 (max 47)
    ld a,(rf_y)
    cp 192
    ret nc
    srl a
    srl a
    ld (rf_ey),a
    ld a,(rf_y)
    ld b,a
    ld a,(rf_h)
    add a,b
    dec a
    cp 192
    jr c,rf_ey2ok
    ld a,191
rf_ey2ok:
    srl a
    srl a
    ld (rf_ey2),a
rf_row:
    ; hl = sg_target + sg_row_off[ey]
    ld a,(rf_ey)
    add a,a
    ld e,a
    ld d,0
    ld hl,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,(_sg_target)
    add hl,de
    ld (rf_rowp),hl
    ; mascaras da fileira
    ld a,(rf_ey)
    add a,a
    ld e,a
    ld d,0
    ld hl,_sg_mask
    add hl,de
    ld a,(hl)
    ld (rf_ml),a
    inc hl
    ld a,(hl)
    ld (rf_mr),a
    ld a,(rf_ex1)
    ld (rf_ex),a
rf_col:
    ld a,(rf_ex)
    srl a
    ld e,a
    ld d,0
    ld hl,(rf_rowp)
    add hl,de
    ld a,(rf_ex)
    and 1
    jr z,rf_left
    ld a,(rf_mr)
    jr rf_bit
rf_left:
    ld a,(rf_ml)
rf_bit:
    ld b,a
    ld a,(rf_c)
    cp 4
    jr nc,rf_clear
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
    jr rf_next
rf_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
rf_next:
    ld a,(rf_ex)
    ld b,a
    ld a,(rf_ex2)
    cp b
    jr z,rf_rowdone
    inc b
    ld a,b
    ld (rf_ex),a
    jr rf_col
rf_rowdone:
    ld a,(rf_ey)
    ld b,a
    ld a,(rf_ey2)
    cp b
    ret z
    inc b
    ld a,b
    ld (rf_ey),a
    jp rf_row
rf_x: dw 0
rf_rowp: dw 0
rf_y: db 0
rf_w: db 0
rf_h: db 0
rf_c: db 0
rf_ex: db 0
rf_ex1: db 0
rf_ex2: db 0
rf_ey: db 0
rf_ey2: db 0
rf_ml: db 0
rf_mr: db 0
#endasm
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

#ifndef SG6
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


#endif /* !SG6: texto em pixel */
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
    next_frame += 18;                   /* ~20 fps */
    if ((int)(ticks - next_frame) > 18)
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
static int sfx_kind; /*1 tiro 2 segmento 3 cogumelo 4 morte
                        5 bicho 6 fase limpa 7 vida extra*/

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

/* ---------------- efeitos sonoros (canal A + ruido no C) ----
 * 1 raquete, 2 tijolo, 3 parede, 4 saque, 5 bola perdida,
 * 6 fase limpa, 7 vida extra */
static int sfx_kind;

static void sfx_start(int kind)
{
    sfx_kind = kind;
    if (kind == 1) sfx_frames = 3;
    else if (kind == 2) sfx_frames = 6;
    else if (kind == 3) sfx_frames = 3;
    else if (kind == 4) sfx_frames = 8;
    else if (kind == 5) sfx_frames = 45;
    else if (kind == 6) sfx_frames = 60;
    else sfx_frames = 30;
}

static void sfx_tick(int dt)
{
    int t;
    if (sfx_frames <= 0)
        return;
    sfx_frames -= dt;
    if (sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
        return;
    }
    t = sfx_frames;
    if (sfx_kind == 1) {
        ay_tone(0, 170, 10);                            /* raquete */
    } else if (sfx_kind == 2) {
        ay_tone(0, 70 + t * 18, 11);                    /* tijolo */
    } else if (sfx_kind == 3) {
        ay_tone(0, 250, 8);                             /* parede */
    } else if (sfx_kind == 5) {
        ay_tone(0, 90 + t * 8, 12);                     /* bola perdida */
        ay_noise(10, 9);
    } else {
        ay_tone(0, 255 - (t / 6) * 32, 11);             /* jingle */
    }
}



/* ---------------- estado exposto (smoke test le pelo .map) -- */
#define NLANE 13
#define LANE_H 13
#define FROG_W 10
/* faixas: 0 vagas, 1-5 rio, 6 grama, 7-11 estrada, 12 partida */
#define KIND_NONE 0
#define KIND_VEH  1
#define KIND_LOG  2
#define KIND_TURT 3
#define KIND_CROC 4

int frog_x;                     /* canto esquerdo do sapo */
int frog_lane;                  /* 0..12 */
int level_no;                   /* fase, comeca em 1 */
int speed_sel;                  /* 1..100, 1 = mais rapida */
unsigned int score;
int lives;
int homes_filled;
int deaths_count, phases_cleared;
int hops, bonus_eaten;
int last_death_cause;           /* 1 veiculo 2 rio 3 lateral
                                   4 cerca/vaga 5 cabeca do croc */
int bonus_home;                 /* vaga com mosca, -1 nenhuma */
int game_state;                 /* 0 titulo 1 jogando 2 fim */
unsigned char homes[5];
int lane_offset[NLANE];         /* deslocamento em px da faixa */

static unsigned int hi_score;
int frame_no;
static int next_extra;
int max_lane;            /* faixa mais alta alcancada */
static int prev_input;
static int hop_timer;
static int bonus_timer;
static int bonus_wait;
static int rng_state;
static int hud_score, hud_lives, hud_level;
static int lane_pos16[NLANE];
static int lane_inc[NLANE];     /* avanco 1/16 px/quadro */
static int lane_delta[NLANE];
static int lane_drawn_off[NLANE];

struct lane_def {
    signed char dir;
    unsigned char len;
    unsigned char gap;
    unsigned char rate;         /* 1/16 px/quadro na vel. ~50 */
    unsigned char kind;
};
static const struct lane_def lane_defs[NLANE] = {
    { 0,  0,  0,  0, KIND_NONE },   /* 0 vagas */
    { 1, 34, 30, 14, KIND_LOG  },   /* 1 tronco longo */
    {-1, 24, 28, 11, KIND_TURT },   /* 2 tres tartarugas */
    { 1, 26, 24, 18, KIND_LOG  },   /* 3 tronco */
    {-1, 30, 34, 12, KIND_CROC },   /* 4 crocodilo */
    { 1, 16, 26, 15, KIND_TURT },   /* 5 duas tartarugas */
    { 0,  0,  0,  0, KIND_NONE },   /* 6 grama */
    {-1, 14, 26, 16, KIND_VEH  },   /* 7 carro */
    { 1, 20, 34, 12, KIND_VEH  },   /* 8 caminhao */
    {-1, 12, 22, 20, KIND_VEH  },   /* 9 carro rapido */
    { 1, 14, 28, 15, KIND_VEH  },   /* 10 carro */
    {-1, 20, 36, 11, KIND_VEH  },   /* 11 caminhao */
    { 0,  0,  0,  0, KIND_NONE }    /* 12 partida */
};

/* cores por variante */
#if defined(SG6)
/* SG6: blocos sobre preto, como nas sequencias anteriores;
 * fundo colorido por faixa sangra entre celulas vizinhas */
#define COL_GRASS 4
#define COL_RIVER 4
#define COL_ROAD  4             /* preto */
#define COL_LOG   3
#define COL_TURT  0
#define COL_CROC  0
#define COL_FROG  1
#define COL_DASH  1
#define COL_HOME  0
#elif !defined(MONO)
#define COL_GRASS 0
#define COL_RIVER 2
#define COL_ROAD  3
#define COL_LOG   1
#define COL_TURT  0
#define COL_CROC  0
#define COL_FROG  1
#define COL_DASH  1
#define COL_HOME  2
#else
#define COL_GRASS 1
#define COL_RIVER 1
#define COL_ROAD  1
#define COL_LOG   0
#define COL_TURT  0
#define COL_CROC  0
#define COL_FROG  0
#define COL_DASH  0
#define COL_HOME  1
#endif
#if defined(SG6)
static const unsigned char veh_color[3] = { 3, 1, 2 };
#elif !defined(MONO)
static const unsigned char veh_color[3] = { 1, 0, 2 };
#else
static const unsigned char veh_color[3] = { 0, 0, 0 };
#endif

static const unsigned char lane_bg_tab[NLANE] = {
    COL_GRASS, COL_RIVER, COL_RIVER, COL_RIVER, COL_RIVER,
    COL_RIVER, COL_GRASS, COL_ROAD, COL_ROAD, COL_ROAD,
    COL_ROAD, COL_ROAD, COL_GRASS
};
#ifndef SG6
static const unsigned int lane_vram[NLANE] = {
    0x8000 + 17 * 32, 0x8000 + 30 * 32, 0x8000 + 43 * 32,
    0x8000 + 56 * 32, 0x8000 + 69 * 32, 0x8000 + 82 * 32,
    0x8000 + 95 * 32, 0x8000 + 108 * 32, 0x8000 + 121 * 32,
    0x8000 + 134 * 32, 0x8000 + 147 * 32, 0x8000 + 160 * 32,
    0x8000 + 173 * 32
};
#ifdef MONO
static const unsigned char pat_tab[4] = { 0x00, 0xFF, 0xFF, 0xFF };
#else
static const unsigned char pat_tab[4] = { 0x00, 0x55, 0xAA, 0xFF };
#endif
/* mascara de w pixels a partir da coluna x0 do byte */
static const unsigned char strip_mask[4][4] = {
    {0xC0, 0xF0, 0xFC, 0xFF},
    {0x30, 0x3C, 0x3F, 0x3F},
    {0x0C, 0x0F, 0x0F, 0x0F},
    {0x03, 0x03, 0x03, 0x03}
};
#endif
static const unsigned char veh_idx[13][5] = {
    {0, 1, 2, 0, 1},
    {1, 2, 0, 1, 2},
    {2, 0, 1, 2, 0},
    {0, 1, 2, 0, 1},
    {1, 2, 0, 1, 2},
    {2, 0, 1, 2, 0},
    {0, 1, 2, 0, 1},
    {1, 2, 0, 1, 2},
    {2, 0, 1, 2, 0},
    {0, 1, 2, 0, 1},
    {1, 2, 0, 1, 2},
    {2, 0, 1, 2, 0},
    {0, 1, 2, 0, 1},
};
static int lane_y(int lane) { return HUD_H + lane * LANE_H; }
static int lane_period(int lane)
{
    return lane_defs[lane].len + lane_defs[lane].gap;
}
static int is_river(int lane) { return lane >= 1 && lane <= 5; }
static int is_road(int lane) { return lane >= 7 && lane <= 11; }

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 100 > 255 ? 255 : score / 100);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 100 > 255 ? 255 : hi_score / 100);
}

static void add_score(int points)
{
    score = (unsigned int)((int)score + points);
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {
        next_extra += 5000;
        if (lives < 6)
            lives++;
        sfx_start(7);
    }
}

static int rnd(void)
{
    rng_state = rng_state * 25173 + 13849;
    return (rng_state >> 8) & 0x7FFF;
}

/* tartaruga mergulhada: grupos alternados somem por um tempo */
static int turtle_diving(int lane, int obj)
{
    int phase;
    if (lane_defs[lane].kind != KIND_TURT)
        return 0;
    phase = (frame_no / 100 + obj + lane) % 4;
    return phase == 3;
}

/* objeto da faixa sob o intervalo [x0,x1): devolve indice ou -1,
 * e o canto esquerdo em *ox_out */
static int obj_overlap(int lane, int x0, int x1, int *ox_out)
{
    int period = lane_period(lane);
    int len = lane_defs[lane].len;
    int k;
    if (period <= 0)
        return -1;
    for (k = -1; k < 4; k++) {
        int ox = lane_offset[lane] + k * period - period;
        if (x1 <= ox)
            continue;
        if (x0 >= ox + len)
            continue;
        *ox_out = ox;
        return k + 1;
    }
    return -1;
}

/* ---------------- desenho das faixas ------------------------ */
static void draw_frog_at(int x, int y)
{
    /* pernas, corpo, olhos */
    rect_fast(x, y + 6, 3, 3, COL_FROG);
    rect_fast(x + 7, y + 6, 3, 3, COL_FROG);
    rect_fast(x + 1, y + 2, 8, 6, COL_FROG);
    rect_fast(x + 1, y, 3, 3, COL_FROG);
    rect_fast(x + 6, y, 3, 3, COL_FROG);
#ifdef MONO
    plot(x + 2, y + 1, 1);
    plot(x + 7, y + 1, 1);
#else
    plot(x + 2, y + 1, C_RED);
    plot(x + 7, y + 1, C_RED);
#endif
}

static void draw_vehicle(int lane, int ox, int obj)
{
    int y = lane_y(lane);
    int len = lane_defs[lane].len;
    unsigned char c = veh_color[veh_idx[lane][obj]];
    unsigned char cab_c = veh_color[veh_idx[lane][obj] == 2 ? 0 : veh_idx[lane][obj] + 1];
    int cab = lane_defs[lane].dir > 0 ? ox + len - 6 : ox;
    rect_fast(ox, y + 2, len, 7, c);
    rect_fast(cab, y + 2, 6, 7, cab_c);
    rect_fast(ox, y + 5, len, 2, C_WIN);
}

static void draw_log(int lane, int ox)
{
    int y = lane_y(lane);
    int len = lane_defs[lane].len;
    rect_fast(ox, y + 3, len, 6, COL_LOG);
    rect_fast(ox, y + 5, len, 2, C_DETAIL);
}

static void draw_turtles(int lane, int ox, int obj)
{
    int y = lane_y(lane);
    int len = lane_defs[lane].len;
    int n = len / 8;
    int i;
    if (turtle_diving(lane, obj)) {
        /* mergulhada: so a marola */
        for (i = 0; i < n; i++)
            rect_fast(ox + i * 8 + 2, y + 6, 4, 1, COL_TURT);
        return;
    }
    for (i = 0; i < n; i++) {
        int tx = ox + i * 8;
        rect_fast(tx, y + 3, 7, 6, COL_TURT);
        rect_fast(tx + 2, y + 5, 3, 2, C_DETAIL);
    }
}

static void draw_croc(int lane, int ox)
{
    int y = lane_y(lane);
    int len = lane_defs[lane].len;
    if (lane_defs[lane].dir > 0) {
        rect_fast(ox, y + 5, 6, 2, COL_CROC);       /* cauda */
        rect_fast(ox + 6, y + 3, len - 6, 6, COL_CROC);
        rect_fast(ox + len - 8, y + 6, 8, 1, C_RED); /* boca */
    } else {
        rect_fast(ox + len - 6, y + 5, 6, 2, COL_CROC);
        rect_fast(ox, y + 3, len - 6, 6, COL_CROC);
        rect_fast(ox, y + 6, 8, 1, C_RED);
    }
}

static unsigned char lane_bg(int lane)
{
    return lane_bg_tab[lane];
}

static void draw_lane_objects(int lane, int offset, int erase)
{
    int k;
    for (k = -1; k < 4; k++) {
        int ox = offset + k * lane_period(lane) - lane_period(lane);
        if (ox + lane_defs[lane].len < 0)
            continue;
        if (ox >= 128)
            continue;
        if (erase) {
            rect_fast(ox - 2, lane_y(lane) + 1,
                      lane_defs[lane].len + 4, 11, lane_bg(lane));
            continue;
        }
        if (lane_defs[lane].kind == KIND_VEH)
            draw_vehicle(lane, ox, k + 1);
        else if (lane_defs[lane].kind == KIND_LOG)
            draw_log(lane, ox);
        else if (lane_defs[lane].kind == KIND_TURT)
            draw_turtles(lane, ox, k + 1);
        else
            draw_croc(lane, ox);
    }
}


/* Faixa vertical de um objeto que acabou de entrar (e a que
 * sai, apagada com a cor do fundo). Objetos sao bandas
 * horizontais, entao so a borda muda. Fora do SG6 escreve
 * direto na VRAM: 11 linhas, 1-2 bytes por linha - bem mais
 * barato que varios rect_fast por objeto e por quadro.
 * Codigos de linha: 0 fundo, 1 cor principal, 2 detalhe,
 * 3 janela. */
static const unsigned char strip_rows[5][11] = {
    {0,0,0,0,0,0,0,0,0,0,0},          /* apagar */
    {0,1,1,1,3,3,1,1,0,0,0},          /* veiculo */
    {0,0,1,1,2,2,1,1,0,0,0},          /* tronco */
    {0,0,1,1,2,2,1,1,0,0,0},          /* tartaruga */
    {0,0,1,1,1,2,1,1,0,0,0}           /* crocodilo */
};

#ifndef SG6
static void strip_vram(int lane, int kind, int x, int w,
                       unsigned char main_c, unsigned char det_c);
/* strip_vram em assembly: a versao em C do sccz80 custava
 * ~16 mil ciclos por chamada (locais na pilha) e derrubava o
 * quadro para 3 fps; esta faz o mesmo em ~400 ciclos. */
#asm
_strip_vram:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (sv_det),a
    ld a,(ix+6)
    ld (sv_main),a
    ld l,(ix+8)
    ld h,(ix+9)
    ld (sv_w),hl
    ld l,(ix+10)
    ld h,(ix+11)
    ld (sv_x),hl
    ld a,(ix+12)
    ld (sv_kind),a
    ld a,(ix+14)
    ld (sv_lane),a
    pop ix
    ; clip x < 0: w += x, x = 0
    ld hl,(sv_x)
    bit 7,h
    jr z,sv_xpos
    ld de,(sv_w)
    add hl,de
    ld (sv_w),hl
    ld hl,0
    ld (sv_x),hl
sv_xpos:
    ld hl,(sv_w)
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld hl,(sv_x)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 128
    ret nc
    ; w = min(w, 128 - x)
    ld b,a
    ld a,128
    sub b
    ld c,a
    ld a,(sv_w)
    cp c
    jr c,sv_wok
    ld a,c
    ld (sv_w),a
sv_wok:
    ; x0 = x & 3; se x0 + w > 4, w = 4 - x0
    ld a,(sv_x)
    and 3
    ld (sv_x0),a
    ld b,a
    ld a,(sv_w)
    add a,b
    cp 5
    jr c,sv_wok2
    ld a,4
    sub b
    ld (sv_w),a
sv_wok2:
    ; mask = strip_mask[x0][w-1]
    ld a,(sv_x0)
    add a,a
    add a,a
    ld e,a
    ld a,(sv_w)
    dec a
    add a,e
    ld e,a
    ld d,0
    ld hl,_strip_mask
    add hl,de
    ld a,(hl)
    ld (sv_mask),a
    cpl
    ld (sv_nmask),a
    ; pat0 = pat_tab[lane_bg_tab[lane] & 3]
    ld a,(sv_lane)
    ld e,a
    ld d,0
    ld hl,_lane_bg_tab
    add hl,de
    ld a,(hl)
    and 3
    ld e,a
    ld hl,_pat_tab
    add hl,de
    ld a,(hl)
    ld (sv_pat0),a
    ld a,(sv_main)
    and 3
    ld e,a
    ld d,0
    ld hl,_pat_tab
    add hl,de
    ld a,(hl)
    ld (sv_pat1),a
    ld a,(sv_det)
    and 3
    ld e,a
    ld hl,_pat_tab
    add hl,de
    ld a,(hl)
    ld (sv_pat2),a
    ld a,1
    ld e,a
    ld hl,_pat_tab
    add hl,de
    ld a,(hl)
    ld (sv_pat3),a
    ; rows = strip_rows + kind*11
    ld a,(sv_kind)
    ld l,a
    ld h,0
    ld d,h
    ld e,l
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,de
    add hl,de
    add hl,de
    ld de,_strip_rows
    add hl,de
    ld (sv_rows),hl
    ; p = lane_vram[lane] + x/4
    ld a,(sv_lane)
    add a,a
    ld e,a
    ld d,0
    ld hl,_lane_vram
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld a,(sv_x)
    srl a
    srl a
    ld l,a
    ld h,0
    add hl,de
    ld b,11
sv_loop:
    push hl
    push bc
    ld hl,(sv_rows)
    ld a,(hl)
    inc hl
    ld (sv_rows),hl
    or a
    jr z,sv_p0
    dec a
    jr z,sv_p1
    dec a
    jr z,sv_p2
    ld a,(sv_pat3)
    jr sv_have
sv_p0:
    ld a,(sv_pat0)
    jr sv_have
sv_p1:
    ld a,(sv_pat1)
    jr sv_have
sv_p2:
    ld a,(sv_pat2)
sv_have:
    ld c,a
    ld a,(sv_mask)
    and c
    ld (sv_pat),a
    pop bc
    pop hl
    ld a,(sv_nmask)
    and (hl)
    ld c,a
    ld a,(sv_pat)
    or c
    ld (hl),a
    ld de,32
    add hl,de
    djnz sv_loop
    ret
sv_x: dw 0
sv_w: dw 0
sv_rows: dw 0
sv_lane: db 0
sv_kind: db 0
sv_main: db 0
sv_det: db 0
sv_x0: db 0
sv_mask: db 0
sv_nmask: db 0
sv_pat0: db 0
sv_pat1: db 0
sv_pat2: db 0
sv_pat3: db 0
sv_pat: db 0
#endasm
#endif

static void draw_obj_strip(int lane, int obj, int new_ox,
                           int x, int w)
{
    int kind = lane_defs[lane].kind;
#ifdef SG6
    /* faixa em elementos: 3 fileiras de blocos por objeto */
    {
        int ex, ex2, ey0, ey1, ey2;
        unsigned char c0, c1, c2;
        if (kind == KIND_VEH) {
            c0 = c2 = veh_color[veh_idx[lane][obj] == 2 ? 0
                                : veh_idx[lane][obj] + 1];
            c1 = C_WIN;
        } else if (kind == KIND_LOG) {
            c0 = c2 = COL_LOG;
            c1 = C_DETAIL;
        } else if (kind == KIND_CROC) {
            c0 = c2 = COL_CROC;
            c1 = C_RED;
        } else if (turtle_diving(lane, obj)) {
            c0 = c2 = lane_bg(lane);
            c1 = COL_TURT;
        } else {
            c0 = c2 = COL_TURT;
            c1 = C_DETAIL;
        }
        ex = x >> 1;
        ex2 = (x + w - 1) >> 1;
        ey0 = 4 + lane * 3;
        ey1 = ey0 + 1;
        ey2 = ey0 + 2;
        for (; ex <= ex2; ex++) {
            sg_plot_el(ex, ey0, c0);
            sg_plot_el(ex, ey1, c1);
            sg_plot_el(ex, ey2, c2);
        }
    }
#else
    if (kind == KIND_VEH) {
        strip_vram(lane, kind, x, w,
                   veh_color[veh_idx[lane][obj] == 2 ? 0 : veh_idx[lane][obj] + 1], C_WIN);
        if ((x & 3) + w > 4)
            strip_vram(lane, kind, x + (4 - (x & 3)),
                       w - (4 - (x & 3)),
                       veh_color[veh_idx[lane][obj] == 2 ? 0 : veh_idx[lane][obj] + 1], C_WIN);
    } else if (kind == KIND_LOG) {
        strip_vram(lane, kind, x, w, COL_LOG, C_DETAIL);
        if ((x & 3) + w > 4)
            strip_vram(lane, kind, x + (4 - (x & 3)),
                       w - (4 - (x & 3)), COL_LOG, C_DETAIL);
    } else if (kind == KIND_CROC) {
        strip_vram(lane, kind, x, w, COL_CROC, C_RED);
        if ((x & 3) + w > 4)
            strip_vram(lane, kind, x + (4 - (x & 3)),
                       w - (4 - (x & 3)), COL_CROC, C_RED);
    } else if (kind == KIND_TURT) {
        int i;
        if (turtle_diving(lane, obj)) {
            strip_vram(lane, 0, x, w, COL_TURT, COL_TURT);
            return;
        }
        for (i = 0; i < w; i++) {
            int pp = (x + i - new_ox) & 7;
            if (pp < 7)
                strip_vram(lane, kind, x + i, 1, COL_TURT,
                           (pp >= 2 && pp <= 4)
                               ? C_DETAIL : COL_TURT);
            else
                strip_vram(lane, 0, x + i, 1, COL_TURT,
                           COL_TURT);
        }
    }
#endif
}

static void erase_obj_strip(int lane, int x, int w)
{
#ifdef SG6
    {
        int ex, ex2, ey0, ey1, ey2;
        unsigned char bg = lane_bg(lane);
        ex = x >> 1;
        ex2 = (x + w - 1) >> 1;
        ey0 = 4 + lane * 3;
        ey1 = ey0 + 1;
        ey2 = ey0 + 2;
        for (; ex <= ex2; ex++) {
            sg_plot_el(ex, ey0, bg);
            sg_plot_el(ex, ey1, bg);
            sg_plot_el(ex, ey2, bg);
        }
    }
#else
    strip_vram(lane, 0, x, w, lane_bg(lane), lane_bg(lane));
    if ((x & 3) + w > 4 && x >= 0)
        strip_vram(lane, 0, x + (4 - (x & 3)),
                   w - (4 - (x & 3)),
                   lane_bg(lane), lane_bg(lane));
#endif
}

static void move_lane_objects(int lane, int delta)
{
    int k, len = lane_defs[lane].len;
    int period = lane_period(lane);
    int ox = lane_drawn_off[lane] - 2 * period;
    for (k = -1; k < 4; k++) {
        ox += period;
        if (ox + len < -4 || ox >= 132)
            continue;
        if (delta > 0) {
            erase_obj_strip(lane, ox, delta);
            draw_obj_strip(lane, k + 1, ox + delta,
                           ox + len, delta);
        } else {
            erase_obj_strip(lane, ox + len + delta, -delta);
            draw_obj_strip(lane, k + 1, ox + delta,
                           ox + delta, -delta);
        }
    }
    lane_drawn_off[lane] = lane_offset[lane];
}

#ifdef SG6
static void draw_lane_sg(int lane)
{
    int ex, ey0 = 4 + lane * 3;
    unsigned char bg = lane_bg(lane);
    lane_drawn_off[lane] = lane_offset[lane];
    for (ex = 0; ex < 64; ex++) {
        sg_plot_el(ex, ey0, bg);
        sg_plot_el(ex, ey0 + 1, bg);
        sg_plot_el(ex, ey0 + 2, bg);
    }
    if (lane == 0) {
        int i;
        for (i = 0; i < 5; i++) {
            int sx = (6 + i * 24) >> 1;
            for (ex = sx; ex < sx + 8; ex++) {
                sg_plot_el(ex, ey0, COL_HOME);
                sg_plot_el(ex, ey0 + 1, COL_HOME);
                sg_plot_el(ex, ey0 + 2, COL_HOME);
            }
            if (homes[i]) {
                sg_plot_el(sx + 2, ey0, COL_FROG);
                sg_plot_el(sx + 5, ey0, COL_FROG);
                for (ex = sx + 1; ex < sx + 7; ex++)
                    sg_plot_el(ex, ey0 + 1, COL_FROG);
                sg_plot_el(sx + 1, ey0 + 2, COL_FROG);
                sg_plot_el(sx + 6, ey0 + 2, COL_FROG);
            } else if (bonus_home == i) {
                sg_plot_el(sx + 3, ey0 + 1, C_RED);
                sg_plot_el(sx + 4, ey0 + 1, C_RED);
            }
        }
        return;
    }
    if (lane_defs[lane].kind == KIND_NONE) {
        for (ex = 0; ex < 64; ex += 4)
            sg_plot_el(ex, ey0 + 1, C_GREEN);
        return;
    }
    {
        int k, period = lane_period(lane);
        int ox = lane_offset[lane] - 2 * period;
        for (k = -1; k < 4; k++) {
            int ex1, ex2;
            unsigned char c0, c1;
            ox += period;
            if (ox + lane_defs[lane].len < 0 || ox >= 128)
                continue;
            if (lane_defs[lane].kind == KIND_VEH) {
                c0 = veh_color[veh_idx[lane][k + 1]];
                c1 = C_WIN;
            } else if (lane_defs[lane].kind == KIND_LOG) {
                c0 = COL_LOG;
                c1 = C_DETAIL;
            } else if (lane_defs[lane].kind == KIND_CROC) {
                c0 = COL_CROC;
                c1 = C_RED;
            } else if (turtle_diving(lane, k + 1)) {
                c0 = bg;
                c1 = COL_TURT;
            } else {
                c0 = COL_TURT;
                c1 = C_DETAIL;
            }
            ex1 = ox >> 1;
            ex2 = (ox + lane_defs[lane].len - 1) >> 1;
            if (ex1 < 0)
                ex1 = 0;
            if (ex2 > 63)
                ex2 = 63;
            for (ex = ex1; ex <= ex2; ex++) {
                sg_plot_el(ex, ey0, c0);
                sg_plot_el(ex, ey0 + 1, c1);
                sg_plot_el(ex, ey0 + 2, c0);
            }
        }
    }
}
#endif

static void draw_lane(int lane)
{
#ifdef SG6
    draw_lane_sg(lane);
    return;
#endif
    int y = lane_y(lane);
    lane_drawn_off[lane] = lane_offset[lane];
    if (lane == 0) {
        int i;
        rect_fast(0, y, 128, LANE_H, COL_GRASS);
#ifdef MONO
        rect_fast(0, y, 128, 2, 0);               /* cerca */
#endif
        for (i = 0; i < 5; i++) {
            int sx = 6 + i * 24;
            rect_fast(sx, y + 1, 16, LANE_H - 2, COL_HOME);
            if (homes[i])
                draw_frog_at(sx + 3, y + 2);
            else if (bonus_home == i) {
                /* mosca esperando na vaga */
                rect_fast(sx + 6, y + 4, 4, 3, C_RED);
                plot(sx + 5, y + 3, C_YELLOW);
                plot(sx + 10, y + 3, C_YELLOW);
            }
        }
        return;
    }
    if (is_river(lane)) {
        rect_fast(0, y, 128, LANE_H, COL_RIVER);
#ifdef MONO
        {
            int x;
            for (x = (lane * 7) % 16; x < 128; x += 16)
                rect_fast(x, y + 10, 5, 1, 0);    /* marola */
        }
#endif
    } else if (is_road(lane)) {
        int x;
        rect_fast(0, y, 128, LANE_H, COL_ROAD);
        for (x = 2; x < 128; x += 12)
            rect_fast(x, y + LANE_H - 1, 6, 1, COL_DASH);
    } else {
        rect_fast(0, y, 128, LANE_H, COL_GRASS);
#ifdef MONO
        {
            int x;
            for (x = (lane * 5) % 12; x < 128; x += 12)
                rect_fast(x, y + 9, 2, 3, 0);     /* capim */
        }
#endif
    }
    if (lane_defs[lane].kind == KIND_NONE)
        return;
    draw_lane_objects(lane, lane_offset[lane], 0);
}

static void draw_frog(void)
{
#ifdef SG6
    int ex = frog_x >> 1;
    int ey = 4 + frog_lane * 3;
    sg_plot_el(ex + 1, ey, COL_FROG);
    sg_plot_el(ex + 3, ey, COL_FROG);
    sg_plot_el(ex, ey + 1, COL_FROG);
    sg_plot_el(ex + 1, ey + 1, COL_FROG);
    sg_plot_el(ex + 2, ey + 1, COL_FROG);
    sg_plot_el(ex + 3, ey + 1, COL_FROG);
    sg_plot_el(ex + 4, ey + 1, COL_FROG);
    sg_plot_el(ex, ey + 2, COL_FROG);
    sg_plot_el(ex + 4, ey + 2, COL_FROG);
#else
    draw_frog_at(frog_x, lane_y(frog_lane) + 2);
#endif
}

/* apaga o sapo de (lane,x) redesenhando so aquele trecho */
static void erase_frog_at(int lane, int x)
{
#ifdef SG6
    (void)x;
    draw_lane(lane);
    return;
#endif
    if (lane == 0) {
        draw_lane(0);
        return;
    }
    rect_fast(x - 1, lane_y(lane) + 1, FROG_W + 2, 11,
              lane_bg(lane));
    if (lane_defs[lane].kind != KIND_NONE)
        draw_lane_objects(lane, lane_offset[lane], 0);
}

/* ---------------- HUD -------------------------------------- */
static void draw_hud(int force)
{
    int i;
#ifdef SG6
    /* placar em letras de bloco (A/S global) */
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 64);
        hud_score = hud_lives = hud_level = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        for (i = 0; i < 2; i++)
            memset((void *)(0x8000 + i * 32), 0, 10);
        sg_num_el(0, 0, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        int ey;
        hud_lives = lives;
        for (i = 0; i < 6; i++)
            for (ey = 1; ey < 4; ey++)
                sg_plot_el(24 + i * 2, ey,
                           i < lives ? C_YELLOW : C_SKY);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        sg_num_el(56, 0, level_no, 2, C_YELLOW);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_SKY);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
        draw_text(2, 1, "PONTOS", C_GREEN, 1);
        draw_text(62, 1, "VIDAS", C_GREEN, 1);
        draw_text(2, 9, "FASE", C_GREEN, 1);
        draw_text(40, 9, "VEL", C_GREEN, 1);
        draw_num(54, 9, speed_sel, 3, C_YELLOW);
        hud_score = hud_lives = hud_level = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 1, 24, 5, C_SKY);
        draw_num(30, 1, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(86, 0, 42, 7, C_SKY);
        for (i = 0; i < lives && i < 6; i++)
            rect_fast(86 + i * 7, 1, 6, 4, COL_FROG);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(22, 9, 12, 5, C_SKY);
        draw_num(22, 9, level_no, 2, C_YELLOW);
    }
#endif
}

static void draw_field(void)
{
    int lane;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, HUD_H, 128, 192 - HUD_H, C_SKY);
#endif
    for (lane = 0; lane < NLANE; lane++)
        draw_lane(lane);
#ifdef SG6
    rect_fast(0, 172, 128, 20, COL_GRASS);
#else
    rect_fast(0, 185, 128, 7, COL_GRASS);
#endif
    draw_frog();
    draw_hud(1);
}

static void message_box(const char *line1, const char *line2)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000 + 320, 0, 192);
    sg_text_el(14, 31, line1, C_YELLOW, 1);
    sg_text_el(14, 37, line2, C_GREEN, 1);
#else
    rect_fast(14, 116, 100, 34, C_GREEN);
    rect_fast(16, 118, 96, 30, C_SKY);
    draw_text_c(124, line1, C_YELLOW, 1);
    draw_text_c(134, line2, C_GREEN, 1);
#endif
}

static void wait_frames(int n)
{
    int f;
    for (f = 0; f < n; f++) {
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

/* ---------------- logica ----------------------------------- */
static void frog_reset(void)
{
    frog_x = 59;
    frog_lane = 12;
    max_lane = 12;
    hop_timer = 0;
}

static void setup_level(void)
{
    int i, lane;
    for (i = 0; i < 5; i++)
        homes[i] = 0;
    homes_filled = 0;
    bonus_home = -1;
    bonus_timer = 0;
    bonus_wait = 400;
    for (lane = 0; lane < NLANE; lane++) {
        int rate = lane_defs[lane].rate + (level_no - 1) * 2;
        if (rate > 34)
            rate = 34;
        /* velocidade 1 = mais rapida, 100 = mais lenta */
        lane_inc[lane] = rate * (101 - speed_sel) / 33;
        if (lane_inc[lane] < 1)
            lane_inc[lane] = 1;
        lane_pos16[lane] = (lane * 37 % 64) * 16;
        lane_offset[lane] = lane_pos16[lane] / 16;
        lane_delta[lane] = 0;
        lane_drawn_off[lane] = -1;
    }
    frog_reset();
}

/* move as faixas; devolve o delta em px de cada uma */
static void move_lanes(void)
{
    int lane;
    for (lane = 0; lane < NLANE; lane++) {
        int inc, old_off, period16;
        lane_delta[lane] = 0;
        if (lane_defs[lane].kind == KIND_NONE)
            continue;
        inc = lane_inc[lane];
        old_off = lane_offset[lane];
        lane_pos16[lane] += lane_defs[lane].dir * inc;
        period16 = lane_period(lane) * 16;
        if (lane_pos16[lane] >= period16)
            lane_pos16[lane] -= period16;
        if (lane_pos16[lane] < 0)
            lane_pos16[lane] += period16;
        lane_offset[lane] = lane_pos16[lane] / 16;
        lane_delta[lane] = lane_offset[lane] - old_off;
        if (lane_delta[lane] > 8)
            lane_delta[lane] -= lane_period(lane);
        if (lane_delta[lane] < -8)
            lane_delta[lane] += lane_period(lane);
    }
}

/* 0 segue, 1 morreu, 2 entrou na vaga */
static int check_hazard(void)
{
    int ox, obj, center;
    if (frog_x < 0 || frog_x + FROG_W > 128) {
        last_death_cause = 3;           /* tocou a lateral */
        return 1;
    }
    if (is_road(frog_lane)) {
        obj = obj_overlap(frog_lane, frog_x + 1,
                          frog_x + FROG_W - 1, &ox);
        if (obj >= 0) {
            last_death_cause = 1;       /* veiculo */
            return 1;
        }
        return 0;
    }
    if (is_river(frog_lane)) {
        center = frog_x + FROG_W / 2;
        obj = obj_overlap(frog_lane, center, center + 1, &ox);
        if (obj < 0) {
            last_death_cause = 2;       /* caiu no rio */
            return 1;
        }
        if (lane_defs[frog_lane].kind == KIND_TURT &&
            turtle_diving(frog_lane, obj)) {
            last_death_cause = 2;       /* tartaruga mergulhou */
            return 1;
        }
        if (lane_defs[frog_lane].kind == KIND_CROC) {
            int head0, head1;
            if (lane_defs[frog_lane].dir > 0) {
                head0 = ox + lane_defs[frog_lane].len - 8;
                head1 = ox + lane_defs[frog_lane].len;
            } else {
                head0 = ox;
                head1 = ox + 8;
            }
            if (center >= head0 && center < head1) {
                last_death_cause = 5;   /* cabeca do crocodilo */
                return 1;
            }
        }
    }
    return 0;
}

/* pulo: devolve 0 segue, 1 morreu, 2 entrou na vaga */
static int frog_hop(int dx, int dlane)
{
    int new_lane = frog_lane + dlane;
    hops++;
    if (new_lane < 0)
        new_lane = 0;
    if (new_lane > 12)
        new_lane = 12;
    frog_x += dx;
    frog_lane = new_lane;
    sfx_start(1);
    if (frog_lane == 0) {
        int i, center = frog_x + FROG_W / 2;
        for (i = 0; i < 5; i++) {
            int sx = 6 + i * 24;
            if (center < sx || center >= sx + 16)
                continue;
            if (homes[i]) {
                last_death_cause = 4;   /* vaga ocupada */
                return 1;
            }
            homes[i] = 1;
            homes_filled++;
            add_score(50);
            if (bonus_home == i) {
                add_score(200);         /* mosca! */
                bonus_eaten++;
                bonus_home = -1;
                sfx_start(7);
            } else {
                sfx_start(6);
            }
            return 2;
        }
        last_death_cause = 4;           /* bateu na cerca */
        return 1;
    }
    if (frog_lane < max_lane) {
        add_score(10 * (max_lane - frog_lane));
        max_lane = frog_lane;
    }
    return check_hazard();
}

static void update_bonus(void)
{
    if (bonus_home >= 0) {
        if (--bonus_timer <= 0) {
            bonus_home = -1;
            bonus_wait = 400 + (rnd() % 400);
            draw_lane(0);
        }
        return;
    }
    if (--bonus_wait > 0)
        return;
    bonus_wait = 400 + (rnd() % 400);
    if (homes_filled < 5) {
        int i, tries;
        for (tries = 0; tries < 8; tries++) {
            i = rnd() % 5;
            if (!homes[i]) {
                bonus_home = i;
                bonus_timer = 300;
                draw_lane(0);
                break;
            }
        }
    }
}

static const char *death_text(void)
{
    if (last_death_cause == 1)
        return "ATROPELADO";
    if (last_death_cause == 2)
        return "CAIU NO RIO";
    if (last_death_cause == 3)
        return "SAIU DA TELA";
    if (last_death_cause == 5)
        return "CROCODILO!";
    return "BATEU NA CERCA";
}

static void play_game(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    deaths_count = 0;
    phases_cleared = 0;
    hops = 0;
    bonus_eaten = 0;
    last_death_cause = 0;
    next_extra = 5000;
    rng_state = 12345 + (int)ticks;
    game_state = 1;
    setup_level();
    prev_input = 0xFFFF;
    draw_field();

    while (lives > 0) {
        int input, event = 0;
        int prev_lane, prev_x, lane;
        frame_no++;
        input = read_input();
        prev_lane = frog_lane;
        prev_x = frog_x;

        /* pulo: toque ou segurar com repeticao */
        if (hop_timer > 0)
            hop_timer--;
        if (hop_timer == 0 && event == 0) {
            int dir = input & (MOVE_UP | MOVE_DOWN |
                               MOVE_LEFT | MOVE_RIGHT);
            int fresh = dir & ~prev_input;
            if (fresh & MOVE_UP)
                event = frog_hop(0, -1);
            else if (fresh & MOVE_DOWN)
                event = frog_hop(0, 1);
            else if (fresh & MOVE_LEFT)
                event = frog_hop(-8, 0);
            else if (fresh & MOVE_RIGHT)
                event = frog_hop(8, 0);
            else if (dir & MOVE_UP) {
                event = frog_hop(0, -1);
                hop_timer = 5;
            } else if (dir & MOVE_DOWN) {
                event = frog_hop(0, 1);
                hop_timer = 5;
            } else if (dir & MOVE_LEFT) {
                event = frog_hop(-8, 0);
                hop_timer = 5;
            } else if (dir & MOVE_RIGHT) {
                event = frog_hop(8, 0);
                hop_timer = 5;
            }
            if (fresh)
                hop_timer = 5;
        }
        prev_input = input;

        if (event == 0) {
            move_lanes();
            if (is_river(frog_lane))
                frog_x += lane_delta[frog_lane];
            event = check_hazard();
            update_bonus();
        }

        /* desenho incremental a cada 2 quadros (a logica anda
         * todo quadro): objetos das faixas movidas e o trecho
         * onde o sapo estava */
        if ((frame_no & 1) == 0) {
            for (lane = 0; lane < NLANE; lane++) {
                int dd;
                if (lane_defs[lane].kind == KIND_NONE)
                    continue;
                if (lane_defs[lane].kind == KIND_TURT &&
                    (frame_no % 100) == 0) {
                    /* mergulho/volta: redesenha a faixa */
                    draw_lane_objects(lane,
                                      lane_drawn_off[lane], 1);
                    draw_lane_objects(lane, lane_offset[lane], 0);
                    lane_drawn_off[lane] = lane_offset[lane];
                    continue;
                }
                dd = lane_offset[lane] - lane_drawn_off[lane];
                if (dd > 8)
                    dd -= lane_period(lane);
                if (dd < -8)
                    dd += lane_period(lane);
                if (dd != 0)
                    move_lane_objects(lane, dd);
            }
        }
        if (prev_lane != frog_lane || prev_x != frog_x) {
            erase_frog_at(prev_lane, prev_x);
            if (event != 2)
                draw_frog();
        } else if (event != 2 && (frame_no & 1) == 0 &&
                   is_river(frog_lane)) {
            draw_frog();
        } else if (event != 2 && (frame_no & 1) == 0 &&
                   is_road(frog_lane)) {
            draw_frog();
        }
        draw_hud(0);
        sfx_tick(1);
        frame_wait();

        if (event == 1) {
            lives--;
            deaths_count++;
            sfx_start(5);
            message_box(death_text(),
                        lives > 0 ? "TENTE DE NOVO" : "FIM DE JOGO");
            wait_frames(30);
            if (lives <= 0)
                break;
            frog_reset();
            prev_input = 0xFFFF;
            draw_field();
        } else if (event == 2) {
            if (homes_filled >= 5) {
                phases_cleared++;
                add_score(1000);
                sfx_start(6);
                message_box("TODAS EM CASA!", "PROXIMA FASE");
                wait_frames(40);
                level_no++;
                setup_level();
            } else {
                message_box("EM CASA!", "CONTINUE");
                wait_frames(20);
                frog_reset();
            }
            prev_input = 0xFFFF;
            draw_field();
        }
    }
    game_state = 2;
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_speed(void)
{
#ifdef SG6
    int ex, ey;
    for (ey = 31; ey < 36; ey++)
        for (ex = 40; ex < 64; ex++)
            sg_plot_el(ex, ey, C_SKY);
    sg_num_el(40, 31, speed_sel, 3, C_YELLOW);
#else
    rect_fast(76, 138, 20, 5, C_SKY);
    draw_num(76, 138, speed_sel, 3, C_YELLOW);
#endif
}

static void draw_title(void)
{
    game_state = 0;
    score = 0;
    lives = 3;
    level_no = 1;
    setup_level();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el_sp(8, 0, "CROAKA", C_YELLOW, 2, 4);
    sg_text_el_sp(8, 11, "CRAWLA", C_YELLOW, 2, 4);
    /* vitrine: rio com tronco e estrada com carro */
    rect_fast(0, 88, 128, 12, C_BLUE);
    rect_fast(20, 91, 34, 6, COL_LOG);
    rect_fast(0, 104, 128, 12, COL_ROAD);
    rect_fast(60, 107, 14, 6, C_RED);
    sg_text_el(2, 31, "VEL 1-100", C_GREEN, 1);
    draw_speed();
    sg_text_el_c(8, 37, "O P VEL M FOGO", C_GREEN);
    sg_text_el_c(2, 43, "MARCELO COELHO SILVA", C_YELLOW);
#else
    draw_field();
    rect_fast(8, 104, 112, 62, C_GREEN);
    rect_fast(10, 106, 108, 58, C_SKY);
    draw_text_c(110, "CROAKA-CRAWLA", C_RED, 1);
    draw_text_c(109, "CROAKA-CRAWLA", C_YELLOW, 1);
    draw_text_c(119, "MC-1000", C_YELLOW, 1);
    draw_text_c(128, "ATRAVESSE O SAPO", C_GREEN, 1);
    draw_text(24, 138, "VEL 1-100", C_GREEN, 1);
    draw_speed();
    draw_text_c(147, "Q A O P PULA", C_GREEN, 1);
    draw_text_c(156, "1 MAIS RAPIDA", C_GREEN, 1);
    draw_text_c(184, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
#endif
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    int repeat = 0;
    draw_title();
    for (;;) {
        input = read_input();
        /* O diminui o numero (mais rapida), P aumenta */
        if (input & (MOVE_LEFT | MOVE_RIGHT)) {
            int fresh = input & ~prev;
            if (fresh & (MOVE_LEFT | MOVE_RIGHT))
                repeat = 14;
            else if (repeat > 0)
                repeat--;
            if (fresh & (MOVE_LEFT | MOVE_RIGHT) || repeat == 0) {
                if (input & MOVE_RIGHT) {
                    speed_sel++;
                    if (speed_sel > 100)
                        speed_sel = 100;
                } else {
                    speed_sel--;
                    if (speed_sel < 1)
                        speed_sel = 1;
                }
                draw_speed();
                if (repeat == 0)
                    repeat = 3;
            }
        } else {
            repeat = 0;
        }
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE)) {
                if (input_fire_joy && !input_fire_key)
                    control_joystick_mode = 1;
                else
                    control_joystick_mode = 0;
                return;
            }
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
#ifdef SG6
            {
                unsigned char c = ((frame_no >> 4) & 1)
                    ? C_YELLOW : C_GREEN;
                sg_text_el_c(8, 37, "O P VEL M FOGO", c);
            }
#else
            rect_fast(8, 166, 112, 9, C_SKY);
            if ((frame_no >> 4) & 1)
                draw_text_c(168, "M TECLADO - FOGO JOYSTICK",
                            C_YELLOW, 1);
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
    sg_text_el(9, 2, "FIM DE", C_YELLOW, 2);
    sg_text_el(17, 13, "JOGO", C_YELLOW, 2);
    sg_text_el(8, 23, "PONTOS", C_GREEN, 1);
    sg_num_el(36, 23, score, 5, C_YELLOW);
    sg_text_el(8, 28, "FASE", C_GREEN, 1);
    sg_num_el(36, 28, level_no, 2, C_YELLOW);
    sg_text_el(8, 33, "CASAS", C_GREEN, 1);
    sg_num_el(36, 33, homes_filled, 1, C_YELLOW);
    sg_text_el(8, 38, "RECORDE", C_GREEN, 1);
    sg_num_el(40, 38, hi_score, 5, C_YELLOW);
    sg_text_el(8, 43, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(12, 48, 104, 100, C_GREEN);
    rect_fast(14, 50, 100, 96, C_SKY);
    draw_text_c(58, "FIM DE JOGO", C_RED, 2);
    draw_text_c(56, "FIM DE JOGO", C_YELLOW, 2);
    draw_text(24, 78, "PONTOS", C_GREEN, 1);
    draw_num(56, 78, score, 5, C_YELLOW);
    draw_text(24, 88, "FASE", C_GREEN, 1);
    draw_num(56, 88, level_no, 2, C_YELLOW);
    draw_text(24, 98, "CASAS", C_GREEN, 1);
    draw_num(56, 98, homes_filled, 1, C_YELLOW);
    draw_text(24, 108, "RECORDE", C_GREEN, 1);
    draw_num(56, 108, hi_score, 5, C_YELLOW);
    if (score >= hi_score && score > 0)
        draw_text_c(120, "NOVO RECORDE!", C_RED, 1);
    draw_text_c(132, "FOGO VOLTA", C_GREEN, 1);
#endif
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
    speed_sel = 50;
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
