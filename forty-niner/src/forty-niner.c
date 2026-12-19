/*
 * FORTY NINER MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir das descricoes publicas do Forty Niner (Software Farm,
 * ZX81 16K, 1982, de Julian Chappell), jogo de alta resolucao da
 * corrida do ouro de 1849: cave a mina e recolha todas as pepitas
 * de cada tela; ratos gigantes perseguem o mineiro e correm mais
 * nos tuneis que ele cava; atrair um rato sobre uma toca de cobra
 * solta a cobra, que sobe devorando tudo no caminho (inclusive o
 * mineiro); na superficie um gremlin come o monte de terra
 * escavada para entrar na mina, e voltar a entrada e depositar a
 * terra carregada reabastece o monte; recolhidas as pepitas, uma
 * porta aparece e atravessa-la leva a proxima tela, com mais
 * ratos e menos cobras. O quinto controle derruba uma escora e
 * provoca desmoronamento. Nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som do original foi copiado.
 * Sequencia 10 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Regras desta conversao: grade 16x13 (superficie, 11 fileiras
 * de mina, rocha no fundo e nas laterais), galerias pre-cavadas
 * com escoras, pepita 100 pontos, cavar 5, rato morto por cobra
 * ou desmoronamento 200, bonus de fase 500 + 5 por ponto do
 * monte, vida extra a cada 5000, tres vidas, nivel de
 * dificuldade 1-5 no titulo. Cavar carrega terra (max. 30) que
 * e depositada ao voltar a superficie. Se o monte zerar, o
 * gremlin entra e persegue o mineiro. Um jogador.
 *
 * Motor no padrao provado das sequencias 01-09: modo de jogo do
 * MC-1000 (fita -subtype=gaming/TLOAD, pagina 0x0100-0x01FF
 * reinicializada, placar espelhado, IRQ da ROM nao encadeada,
 * tick proprio de 368 Hz, matriz direta pelo AY-3-8910 com reg7
 * reescrito a cada varredura, desenho incremental por celula).
 * Tres variantes do mesmo fonte: colorida CG6 128x192 4 cores
 * (porta $80=$98, CSS=0: terra vermelha, tunel azul, ouro
 * amarelo, grama verde); fiel monocromatica RG6/HGR (-DMONO,
 * $80=$9E, preto sobre branco como no ZX81); blocos SG6 (-DSG6,
 * $80=$60, 64x48 elementos, uma cor por celula 2x3, placar em
 * letras de bloco; EMU1000 nao renderiza SG6, conferida em
 * harness proprio). Joystick 1 em paralelo a linha Y1; quem
 * comeca escolhe o modo (fogo = joystick, M/espaco = teclado:
 * Q sobe, A desce, O/P lados, M/espaco derruba a escora da
 * frente). Nao misture.
 */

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
    {'G', {3,4,5,5,3}}, {'I', {7,2,2,2,7}},
    {'L', {4,4,4,4,7}},
    {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}}, {'O', {2,5,5,5,2}},
    {'P', {6,5,6,4,4}}, {'Q', {2,5,5,6,3}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'V', {5,5,5,5,2}}, {'Y', {5,5,2,2,2}}, {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}}, {'U', {5,5,5,5,7}},
    {'B', {6,5,6,5,6}}, {'J', {7,1,1,5,2}}, {'X', {5,5,2,5,5}},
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
    static const unsigned char frames[8] = {30,3,6,3,8,45,60,30};
    sfx_kind = kind;
    sfx_frames = frames[kind & 7];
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
#define COLS 16
#define ROWS 13                 /* 0 superficie, 1-11 mina, 12 rocha */
#define CELL_W 8
#define CELL_H 12
#define FIELD_Y 16
#define ENTRANCE_X 7
#define DOOR_X 2
#define MAX_RATS 5
#define MAX_SNAKES 3

#define T_EARTH   0
#define T_TUNNEL  1
#define T_NUGGET  2
#define T_SUPPORT 3
#define T_PIT     4
#define T_RUBBLE  5
#define T_DOOR    6
#define T_SURFACE 7
#define T_PILE    8
#define T_BEDROCK 9

#if defined(SG6)
#define COL_EARTH   3
#define COL_TUNNEL  4
#define COL_SKY     4
#define COL_GRASS   0
#define COL_NUGGET  1
#define COL_SUPPORT 1
#define COL_RAT     0
#define COL_SNAKE   0
#define COL_PLAYER  1
#define COL_GREMLIN 0
#define COL_RUBBLE  2
#define COL_BEDROCK 2
#define COL_DETAIL  4
#define COL_DOOR    1
#elif !defined(MONO)
#define COL_EARTH   3
#define COL_TUNNEL  2
#define COL_SKY     2
#define COL_GRASS   0
#define COL_NUGGET  1
#define COL_SUPPORT 1
#define COL_RAT     0
#define COL_SNAKE   0
#define COL_PLAYER  1
#define COL_GREMLIN 0
#define COL_RUBBLE  0
#define COL_BEDROCK 0
#define COL_DETAIL  1
#define COL_DOOR    1
#else
#define COL_EARTH   0
#define COL_TUNNEL  1
#define COL_SKY     1
#define COL_GRASS   0
#define COL_NUGGET  1
#define COL_SUPPORT 0
#define COL_RAT     0
#define COL_SNAKE   0
#define COL_PLAYER  0
#define COL_GREMLIN 0
#define COL_RUBBLE  0
#define COL_BEDROCK 0
#define COL_DETAIL  1
#define COL_DOOR    0
#endif

int player_x, player_y;
int face_dx, face_dy;
int level_no;
int skill_sel;                  /* 1..5 */
unsigned int score;
int lives;
int nuggets_left, nuggets_got;
int deaths_count, phases_cleared;
int last_death_cause;           /* 1 rato 2 cobra 3 gremlin 4 desmoronamento */
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int pile;                       /* monte de terra 0..100 */
int soil_carried;
int rats_alive, rats_killed;
int snakes_released, snake_active_count;
int supports_knocked;
int door_open;
int gremlin_in, gremlin_x, gremlin_y;
int frame_no;
unsigned char grid[COLS * ROWS];
int rat_x[MAX_RATS], rat_y[MAX_RATS], rat_alive_arr[MAX_RATS];
int snake_x[MAX_SNAKES], snake_y[MAX_SNAKES];
int snake_active_arr[MAX_SNAKES];

static unsigned int hi_score;
static int rng_state;
static int prev_input;
static int move_timer;
static int rat_timer[MAX_RATS];
static int rat_spawn_x[MAX_RATS], rat_spawn_y[MAX_RATS];
static int snake_timer[MAX_SNAKES];
static int snake_grace[MAX_SNAKES];
static int gremlin_timer;
static int pile_timer;
static int pending_death;
static int pending_complete;
static int next_extra;
static int hud_score, hud_lives, hud_level, hud_nuggets;
static int hud_pile, hud_soil;

static int cell_type(int cx, int cy)
{
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return T_BEDROCK;
    return grid[cy * COLS + cx];
}

static void set_cell(int cx, int cy, unsigned char t)
{
    if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS)
        grid[cy * COLS + cx] = t;
}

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

static int rnd_range(int n)
{
    return rnd() % n;
}

/* ---------------- desenho das celulas e bichos ------------- */
/* bichos em bitmap 8x12 de uma cor (silhueta + olho) */
static const unsigned char spr_player[12] = {
    0x3C,0x7E,0x18,0x3C,0x7E,0x3C,0x3C,0x3C,0x24,0x24,0x66,0x00
};
static const unsigned char spr_rat[12] = {
    0x00,0x06,0x0F,0x7E,0xFF,0x7E,0x24,0x00,0x00,0x00,0x00,0x00
};
static const unsigned char spr_snake[12] = {
    0x38,0x28,0x18,0x78,0xC0,0x78,0x0C,0x1E,0x78,0xC0,0x70,0x00
};
static const unsigned char spr_gremlin[12] = {
    0x81,0xC3,0x7E,0x7E,0x7E,0x3C,0x7E,0x3C,0x3C,0x24,0x66,0x00
};

static void draw_sprite(int cx, int cy, const unsigned char *rows,
                        unsigned char c)
{
    int x = cx * CELL_W;
    int y = FIELD_Y + cy * CELL_H;
    int r, col;
    for (r = 0; r < 12; r++)
        for (col = 0; col < 8; col++)
            if (rows[r] & (0x80 >> col))
                plot(x + col, y + r, c);
}

static void draw_player_at(int cx, int cy)
{
    draw_sprite(cx, cy, spr_player, COL_PLAYER);
    plot(cx * CELL_W + 7, FIELD_Y + cy * CELL_H + 4, COL_DETAIL);
}

static void draw_rat_at(int cx, int cy)
{
    draw_sprite(cx, cy, spr_rat, COL_RAT);
    plot(cx * CELL_W + 6, FIELD_Y + cy * CELL_H + 3, C_RED);
}

static void draw_snake_at(int cx, int cy)
{
    draw_sprite(cx, cy, spr_snake, COL_SNAKE);
    plot(cx * CELL_W + 4, FIELD_Y + cy * CELL_H + 1, C_RED);
}

static void draw_gremlin_at(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = FIELD_Y + cy * CELL_H;
    draw_sprite(cx, cy, spr_gremlin, COL_GREMLIN);
    plot(x + 2, y + 3, C_RED);
    plot(x + 5, y + 3, C_RED);
}

static void draw_cell(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = FIELD_Y + cy * CELL_H;
    int t = cell_type(cx, cy);
    int i;
    if (t == T_SURFACE || t == T_PILE || t == T_DOOR) {
        rect_fast(x, y, CELL_W, 8, COL_SKY);
        rect_fast(x, y + 8, CELL_W, 4, COL_GRASS);
        if (t == T_SURFACE && cx == ENTRANCE_X) {
            rect_fast(x + 2, y + 8, 4, 4, COL_TUNNEL);  /* boca da mina */
            rect_fast(x + 1, y + 6, 1, 6, COL_SUPPORT);
            rect_fast(x + 6, y + 6, 1, 6, COL_SUPPORT);
            rect_fast(x + 1, y + 6, 6, 1, COL_SUPPORT);
        }
        if (t == T_PILE) {
            int h = pile / 12;                  /* 0..8 */
            if (h > 8)
                h = 8;
            if (h > 0) {
                rect_fast(x, y + 12 - h, CELL_W, h, COL_EARTH);
                plot(x + 2, y + 11 - h, COL_DETAIL);
                plot(x + 5, y + 12 - h, COL_DETAIL);
            }
        }
        if (t == T_DOOR) {
            rect_fast(x + 1, y + 1, 6, 11, COL_DOOR);
            rect_fast(x + 2, y + 2, 4, 10, COL_TUNNEL);
            plot(x + 5, y + 7, COL_NUGGET);
        }
        return;
    }
    if (t == T_EARTH || t == T_NUGGET || t == T_PIT) {
        rect_fast(x, y, CELL_W, CELL_H, COL_EARTH);
        for (i = 0; i < 3; i++)
            plot(x + ((cx * 3 + cy * 5 + i * 3) & 7),
                 y + ((cx * 7 + cy * 3 + i * 4) % 12), COL_DETAIL);
        if (t == T_NUGGET) {
            rect_fast(x + 3, y + 3, 2, 2, COL_NUGGET);
            rect_fast(x + 2, y + 5, 4, 3, COL_NUGGET);
            rect_fast(x + 3, y + 8, 2, 2, COL_NUGGET);
        }
        if (t == T_PIT) {
            rect_fast(x + 1, y + 7, 6, 4, COL_TUNNEL);  /* toca */
            rect_fast(x + 2, y + 5, 4, 2, COL_SNAKE);   /* cobra enrolada */
            plot(x + 5, y + 4, COL_SNAKE);
            plot(x + 5, y + 5, C_RED);
        }
        return;
    }
    if (t == T_BEDROCK) {
        rect_fast(x, y, CELL_W, CELL_H, COL_BEDROCK);
        for (i = 0; i < 4; i++) {
            plot(x + 1 + i, y + 2 + i * 2, COL_DETAIL);
            plot(x + 6 - i, y + 2 + i * 2, COL_DETAIL);
        }
        return;
    }
    /* tunel, escora e entulho tem fundo de tunel */
    rect_fast(x, y, CELL_W, CELL_H, COL_TUNNEL);
    rect_fast(x, y + 11, CELL_W, 1, COL_EARTH);
    if (t == T_SUPPORT) {
        rect_fast(x, y, CELL_W, 2, COL_SUPPORT);    /* viga */
        rect_fast(x + 3, y, 2, CELL_H, COL_SUPPORT);/* escora */
        plot(x + 3, y + 5, C_RED);
        plot(x + 4, y + 8, C_RED);
    }
    if (t == T_RUBBLE) {
        rect_fast(x, y + 6, 4, 6, COL_RUBBLE);
        rect_fast(x + 4, y + 4, 4, 8, COL_EARTH);
        rect_fast(x + 2, y + 2, 3, 3, COL_RUBBLE);
        plot(x + 5, y + 3, COL_DETAIL);
    }
}

static void redraw_cell(int cx, int cy)
{
    int i;
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return;
    draw_cell(cx, cy);
    if (!gremlin_in && cx == 14 && cy == 0)
        draw_gremlin_at(cx, cy);
    for (i = 0; i < MAX_RATS; i++)
        if (rat_alive_arr[i] && rat_x[i] == cx && rat_y[i] == cy)
            draw_rat_at(cx, cy);
    for (i = 0; i < MAX_SNAKES; i++)
        if (snake_active_arr[i] && snake_x[i] == cx &&
            snake_y[i] == cy)
            draw_snake_at(cx, cy);
    if (gremlin_in && gremlin_x == cx && gremlin_y == cy)
        draw_gremlin_at(cx, cy);
    if (player_x == cx && player_y == cy)
        draw_player_at(cx, cy);
}

static void redraw_pile(void)
{
    redraw_cell(11, 0);
    redraw_cell(12, 0);
    redraw_cell(13, 0);
    redraw_cell(14, 0);
}

/* ---------------- HUD -------------------------------------- */
static void draw_bottom(int force)
{
#ifdef SG6
    int ex;
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000 + 448, 0, 64);
        sg_text_el_c(0, 43, "TERRA", C_GREEN);
        sg_text_el_c(40, 43, "SOLO", C_GREEN);
        hud_pile = hud_soil = -1;
    }
    if (pile != hud_pile) {
        hud_pile = pile;
        for (ex = 16; ex < 40; ex++)
            sg_plot_el(ex, 45, ex - 16 < pile * 24 / 100
                       ? C_YELLOW : C_SKY);
    }
    if (soil_carried != hud_soil) {
        hud_soil = soil_carried;
        sg_num_el(52, 43, soil_carried, 2, C_YELLOW);
    }
#else
    if (force) {
        rect_fast(0, 172, 128, 20, COL_SKY);
        draw_text(2, 174, "TERRA", C_GREEN, 1);
        draw_text(78, 174, "SOLO", C_GREEN, 1);
        draw_text(2, 183, "M DERRUBA ESCORA", C_GREEN, 1);
        hud_pile = hud_soil = -1;
    }
    if (pile != hud_pile) {
        hud_pile = pile;
        rect_fast(26, 174, 48, 5, C_RED);
        rect_fast(26, 174, pile * 48 / 100, 5, C_YELLOW);
    }
    if (soil_carried != hud_soil) {
        hud_soil = soil_carried;
        rect_fast(98, 174, 12, 5, COL_SKY);
        draw_num(98, 174, soil_carried, 2, C_YELLOW);
    }
#endif
}

static void draw_hud(int force)
{
    int i;
#ifdef SG6
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 64);
        hud_score = hud_lives = hud_level = hud_nuggets = -1;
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
        sg_num_el(40, 0, level_no, 2, C_YELLOW);
    }
    if (nuggets_left != hud_nuggets) {
        hud_nuggets = nuggets_left;
        sg_num_el(52, 0, nuggets_left, 2, C_YELLOW);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, COL_SKY);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
        draw_text(2, 1, "PONTOS", C_GREEN, 1);
        draw_text(62, 1, "VIDAS", C_GREEN, 1);
        draw_text(2, 9, "FASE", C_GREEN, 1);
        draw_text(40, 9, "OURO", C_GREEN, 1);
        hud_score = hud_lives = hud_level = hud_nuggets = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 1, 24, 5, COL_SKY);
        draw_num(30, 1, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(86, 0, 42, 7, COL_SKY);
        for (i = 0; i < lives && i < 6; i++)
            rect_fast(86 + i * 7, 1, 6, 4, COL_PLAYER);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(22, 9, 12, 5, COL_SKY);
        draw_num(22, 9, level_no, 2, C_YELLOW);
    }
    if (nuggets_left != hud_nuggets) {
        hud_nuggets = nuggets_left;
        rect_fast(62, 9, 12, 5, COL_SKY);
        draw_num(62, 9, nuggets_left, 2, C_YELLOW);
    }
#endif
    draw_bottom(force);
}

static void draw_field(void)
{
    int cx, cy, i;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#endif
    /* fundo em faixas; so as celulas especiais sao desenhadas
     * uma a uma (o campo inteiro celula a celula levava ~3 s) */
    rect_fast(0, FIELD_Y, 128, 8, COL_SKY);
    rect_fast(0, FIELD_Y + 8, 128, 4, COL_GRASS);
    rect_fast(0, FIELD_Y + CELL_H, 128, CELL_H * 11, COL_EARTH);
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++) {
            int t = cell_type(cx, cy);
            if (t == T_EARTH) {
                if ((cx + cy) & 1)
                    plot(cx * CELL_W + ((cx * 3 + cy) & 7),
                         FIELD_Y + cy * CELL_H +
                         ((cx + cy * 5) % 12), COL_DETAIL);
            } else if (t != T_SURFACE)
                draw_cell(cx, cy);
        }
    redraw_cell(ENTRANCE_X, 0);
    redraw_pile();
    for (i = 0; i < MAX_RATS; i++)
        if (rat_alive_arr[i])
            redraw_cell(rat_x[i], rat_y[i]);
    redraw_cell(player_x, player_y);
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
    rect_fast(16, 118, 96, 30, COL_SKY);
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

/* ---------------- fase ------------------------------------- */
static void place_random(unsigned char t, int count, int y0, int y1)
{
    int placed = 0;
    int tries = 0;
    while (placed < count && tries < 400) {
        int cx, cy;
        tries++;
        cx = 1 + rnd_range(14);
        cy = y0 + rnd_range(y1 - y0 + 1);
        if (cell_type(cx, cy) != T_EARTH)
            continue;
        if (cx == ENTRANCE_X && cy <= 3)
            continue;
        set_cell(cx, cy, t);
        placed++;
    }
}

static void setup_level(void)
{
    int cx, cy, i, g;
    int n_nuggets, n_pits, n_rats;
    static const unsigned char gallery_row[3] = {4, 7, 10};
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            set_cell(cx, cy, T_EARTH);
    for (cx = 0; cx < COLS; cx++) {
        set_cell(cx, 0, T_SURFACE);
        set_cell(cx, ROWS - 1, T_BEDROCK);
    }
    for (cy = 1; cy < ROWS; cy++) {
        set_cell(0, cy, T_BEDROCK);
        set_cell(COLS - 1, cy, T_BEDROCK);
    }
    set_cell(11, 0, T_PILE);
    set_cell(12, 0, T_PILE);
    set_cell(13, 0, T_PILE);
    /* poco de entrada e galerias com escoras */
    for (cy = 1; cy <= 4; cy++)
        set_cell(ENTRANCE_X, cy, T_TUNNEL);
    for (g = 0; g < 3; g++) {
        int row = gallery_row[g];
        int x0 = (g & 1) ? 8 : 2;
        if ((level_no + g) & 1)
            x0 = (g & 1) ? 2 : 8;
        for (cx = x0; cx < x0 + 6; cx++)
            set_cell(cx, row, T_TUNNEL);
        set_cell(x0 + 1, row, T_SUPPORT);
        set_cell(x0 + 4, row, T_SUPPORT);
        set_cell(ENTRANCE_X, row, T_TUNNEL);
    }
    n_nuggets = 8 + level_no;
    if (n_nuggets > 14)
        n_nuggets = 14;
    place_random(T_NUGGET, n_nuggets, 2, 11);
    nuggets_left = 0;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            if (cell_type(cx, cy) == T_NUGGET)
                nuggets_left++;
    n_pits = 4 - (level_no - 1) / 2;
    if (n_pits < 1)
        n_pits = 1;
    place_random(T_PIT, n_pits, 3, 11);
    /* ratos nas galerias, longe da entrada */
    n_rats = 1 + level_no + (skill_sel - 1) / 2;
    if (n_rats > MAX_RATS)
        n_rats = MAX_RATS;
    rats_alive = 0;
    for (i = 0; i < MAX_RATS; i++) {
        rat_alive_arr[i] = 0;
        rat_timer[i] = 10 + i * 7;
        if (i < n_rats) {
            int row = gallery_row[i % 3];
            int col = (i & 1) ? 3 : 12;
            if (cell_type(col, row) == T_SUPPORT)
                col++;
            rat_x[i] = rat_spawn_x[i] = col;
            rat_y[i] = rat_spawn_y[i] = row;
            rat_alive_arr[i] = 1;
            rats_alive++;
        }
    }
    for (i = 0; i < MAX_SNAKES; i++)
        snake_active_arr[i] = 0;
    snake_active_count = 0;
    player_x = ENTRANCE_X;
    player_y = 0;
    face_dx = 0;
    face_dy = 1;
    soil_carried = 0;
    pile = 70;
    pile_timer = 30;
    gremlin_in = 0;
    gremlin_x = 14;
    gremlin_y = 0;
    gremlin_timer = 6;
    door_open = 0;
    move_timer = 0;
    pending_death = 0;
    pending_complete = 0;
}

static void open_door_if_done(void)
{
    if (nuggets_left <= 0 && !door_open) {
        door_open = 1;
        set_cell(DOOR_X, 0, T_DOOR);
        redraw_cell(DOOR_X, 0);
        sfx_start(6);
    }
}

static void release_snake(int cx, int cy)
{
    int i;
    for (i = 0; i < MAX_SNAKES; i++) {
        if (!snake_active_arr[i]) {
            snake_active_arr[i] = 1;
            snake_x[i] = cx;
            snake_y[i] = cy;
            snake_timer[i] = 8;
            snake_grace[i] = 2;
            snake_active_count++;
            snakes_released++;
            sfx_start(3);
            redraw_cell(cx, cy);
            return;
        }
    }
}

static void kill_rat(int i, int points)
{
    if (!rat_alive_arr[i])
        return;
    rat_alive_arr[i] = 0;
    rats_alive--;
    rats_killed++;
    add_score(points);
    redraw_cell(rat_x[i], rat_y[i]);
}

/* ---------------- jogador ---------------------------------- */
static void player_try_move(int dx, int dy)
{
    int nx, ny, t, i;
    face_dx = dx;
    face_dy = dy;
    nx = player_x + dx;
    ny = player_y + dy;
    t = cell_type(nx, ny);
    if (t == T_BEDROCK || t == T_RUBBLE || t == T_SUPPORT ||
        t == T_PILE) {
        move_timer = 6;
        sfx_start(1);
        return;
    }
    if (t == T_DOOR) {
        pending_complete = 1;
        return;
    }
    if (t == T_EARTH || t == T_NUGGET || t == T_PIT) {
        set_cell(nx, ny, T_TUNNEL);
        soil_carried += 2;
        if (soil_carried > 30)
            soil_carried = 30;
        add_score(5);
        move_timer = 9;                 /* cavar e mais lento */
        sfx_start(1);
        if (t == T_NUGGET) {
            nuggets_left--;
            nuggets_got++;
            add_score(100);
            sfx_start(2);
            open_door_if_done();
        }
    } else {
        move_timer = 6;
    }
    redraw_cell(player_x, player_y);
    player_x = nx;
    player_y = ny;
    redraw_cell(player_x, player_y);
    if (t == T_PIT)
        release_snake(nx, ny);
    if (player_y == 0 && soil_carried > 0) {
        pile += soil_carried;
        if (pile > 100)
            pile = 100;
        soil_carried = 0;
        redraw_pile();
        sfx_start(2);
    }
    for (i = 0; i < MAX_RATS; i++)
        if (rat_alive_arr[i] && rat_x[i] == player_x &&
            rat_y[i] == player_y)
            pending_death = 1;
    if (gremlin_in && gremlin_x == player_x &&
        gremlin_y == player_y)
        pending_death = 3;
}

static void collapse_cell(int cx, int cy)
{
    int i;
    if (cell_type(cx, cy) == T_NUGGET)
        nuggets_left--;
    set_cell(cx, cy, T_RUBBLE);
    for (i = 0; i < MAX_RATS; i++)
        if (rat_alive_arr[i] && rat_x[i] == cx && rat_y[i] == cy)
            kill_rat(i, 200);
    if (player_x == cx && player_y == cy)
        pending_death = 4;
    redraw_cell(cx, cy);
}

static void knock_support(void)
{
    int tx, ty, y;
    tx = player_x + face_dx;
    ty = player_y + face_dy;
    if (cell_type(tx, ty) != T_SUPPORT) {
        sfx_start(1);
        return;
    }
    supports_knocked++;
    sfx_start(5);
    /* desmoronamento: a coluna da escora e os tuneis acima
     * dela (e a celula abaixo) viram entulho */
    for (y = ty; y >= 1; y--) {
        int t = cell_type(tx, y);
        if (y < ty && t != T_TUNNEL && t != T_NUGGET &&
            t != T_PIT)
            break;
        collapse_cell(tx, y);
    }
    if (cell_type(tx, ty + 1) == T_TUNNEL)
        collapse_cell(tx, ty + 1);
    open_door_if_done();
}

/* passo guloso em direcao ao jogador; devolve 1 se andou.
 * Custo do terreno: tunel barato, terra cara (o rato cava
 * devagar na terra e corre nos tuneis do jogador). */
static int chase_step(int *ex, int *ey, int is_gremlin)
{
    static const signed char dirs[4][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };
    int best = -1;
    int best_cost = 10000;
    int d;
    for (d = 0; d < 4; d++) {
        int nx = *ex + dirs[d][0];
        int ny = *ey + dirs[d][1];
        int t = cell_type(nx, ny);
        int cost;
        if (t == T_BEDROCK || t == T_RUBBLE || t == T_SUPPORT ||
            t == T_PILE || t == T_DOOR)
            continue;
        if (!is_gremlin && ny == 0)
            continue;                   /* rato nao sai da mina */
        if (t == T_NUGGET)
            continue;                   /* rato nao come o ouro */
        cost = (nx > player_x ? nx - player_x : player_x - nx) * 4
             + (ny > player_y ? ny - player_y : player_y - ny) * 4;
        if (t == T_EARTH)
            cost += 6;
        if (t == T_PIT)
            cost += 2;
        cost += rnd_range(3);
        if (cost < best_cost) {
            best_cost = cost;
            best = d;
        }
    }
    if (best < 0)
        return 0;
    {
        int ox = *ex;
        int oy = *ey;
        int nx = ox + dirs[best][0];
        int ny = oy + dirs[best][1];
        int t = cell_type(nx, ny);
        if (t == T_EARTH || t == T_PIT)
            set_cell(nx, ny, T_TUNNEL);
        *ex = nx;
        *ey = ny;
        redraw_cell(ox, oy);
        redraw_cell(nx, ny);
        if (t == T_PIT)
            release_snake(nx, ny);
    }
    return 1;
}

static void update_rats(void)
{
    int i;
    for (i = 0; i < MAX_RATS; i++) {
        if (!rat_alive_arr[i])
            continue;
        if (cell_type(rat_x[i], rat_y[i]) == T_PIT) {
            set_cell(rat_x[i], rat_y[i], T_TUNNEL);
            release_snake(rat_x[i], rat_y[i]);
        }
        if (rat_x[i] == player_x && rat_y[i] == player_y) {
            pending_death = 1;
            continue;
        }
        if (rat_timer[i] > 0) {
            rat_timer[i]--;
            continue;
        }
        chase_step(&rat_x[i], &rat_y[i], 0);
        /* corre no tunel, cava devagar na terra */
        if (cell_type(rat_x[i], rat_y[i]) == T_TUNNEL)
            rat_timer[i] = 11 - skill_sel - level_no;
        else
            rat_timer[i] = 18 - skill_sel;
        if (rat_timer[i] < 4)
            rat_timer[i] = 4;
        if (rat_x[i] == player_x && rat_y[i] == player_y)
            pending_death = 1;
    }
}

static void snake_devour(int cx, int cy)
{
    int i;
    for (i = 0; i < MAX_RATS; i++)
        if (rat_alive_arr[i] && rat_x[i] == cx && rat_y[i] == cy)
            kill_rat(i, 200);
    if (player_x == cx && player_y == cy)
        pending_death = 2;
}

static void update_snakes(void)
{
    int i;
    for (i = 0; i < MAX_SNAKES; i++) {
        int ox, oy, ny, t;
        if (!snake_active_arr[i])
            continue;
        if (snake_timer[i] > 0) {
            snake_timer[i]--;
            continue;
        }
        snake_timer[i] = 7;
        ox = snake_x[i];
        oy = snake_y[i];
        if (snake_grace[i] > 0) {
            snake_grace[i]--;
            if (snake_grace[i] == 0) {
                snake_devour(ox, oy);
                redraw_cell(ox, oy);
            }
            continue;
        }
        ny = oy - 1;
        if (ny < 0) {
            snake_active_arr[i] = 0;
            snake_active_count--;
            redraw_cell(ox, oy);
            continue;
        }
        t = cell_type(ox, ny);
        if (t == T_BEDROCK || t == T_RUBBLE || t == T_SUPPORT) {
            /* desvia para o lado se o teto esta fechado */
            if (cell_type(ox + 1, ny) == T_TUNNEL ||
                cell_type(ox + 1, ny) == T_EARTH)
                snake_x[i] = ox + 1;
            else if (cell_type(ox - 1, ny) == T_TUNNEL ||
                     cell_type(ox - 1, ny) == T_EARTH)
                snake_x[i] = ox - 1;
            else {
                snake_active_arr[i] = 0;
                snake_active_count--;
                redraw_cell(ox, oy);
                continue;
            }
            t = cell_type(snake_x[i], ny);
        }
        snake_y[i] = ny;
        if (ny >= 1) {
            if (t == T_NUGGET)
                nuggets_left--;
            set_cell(snake_x[i], ny, T_TUNNEL);
        }
        redraw_cell(ox, oy);
        redraw_cell(snake_x[i], ny);
        snake_devour(snake_x[i], ny);
        if (t == T_PIT)
            release_snake(snake_x[i], ny);
        open_door_if_done();
    }
}

static void update_gremlin(void)
{
    if (!gremlin_in) {
        if (pile_timer > 0) {
            pile_timer--;
            return;
        }
        pile_timer = 44 - skill_sel * 4 - level_no * 2;
        if (pile_timer < 16)
            pile_timer = 16;
        if (pile > 0)
            pile--;
        redraw_pile();
        if (pile == 20)
            sfx_start(3);
        if (pile <= 0) {
            gremlin_in = 1;
            gremlin_x = 13;
            gremlin_y = 0;
            gremlin_timer = 6;
            sfx_start(5);
            redraw_pile();
            redraw_cell(gremlin_x, gremlin_y);
        }
        return;
    }
    if (gremlin_x == player_x && gremlin_y == player_y) {
        pending_death = 3;
        return;
    }
    if (gremlin_timer > 0) {
        gremlin_timer--;
        return;
    }
    gremlin_timer = 5;
    chase_step(&gremlin_x, &gremlin_y, 1);
    if (gremlin_x == player_x && gremlin_y == player_y)
        pending_death = 3;
}

static void reset_after_death(void)
{
    int i;
    player_x = ENTRANCE_X;
    player_y = 0;
    face_dx = 0;
    face_dy = 1;
    soil_carried = 0;
    if (pile < 45)
        pile = 45;
    gremlin_in = 0;
    gremlin_x = 14;
    gremlin_y = 0;
    for (i = 0; i < MAX_SNAKES; i++)
        snake_active_arr[i] = 0;
    snake_active_count = 0;
    for (i = 0; i < MAX_RATS; i++)
        if (rat_alive_arr[i]) {
            rat_x[i] = rat_spawn_x[i];
            rat_y[i] = rat_spawn_y[i];
            rat_timer[i] = 20 + i * 7;
        }
    pending_death = 0;
    draw_field();
}

static void play_game(void)
{
    int input;
    score = 0;
    lives = 3;
    level_no = 1;
    nuggets_got = 0;
    deaths_count = 0;
    phases_cleared = 0;
    rats_killed = 0;
    snakes_released = 0;
    supports_knocked = 0;
    last_death_cause = 0;
    next_extra = 5000;
    rng_state = 0x2A49 + skill_sel * 977;
    setup_level();
    game_state = 1;
    draw_field();
    prev_input = 0xFFFF;
    for (;;) {
        input = read_input();
        if (move_timer > 0)
            move_timer--;
        if (move_timer <= 0) {
            if (input & MOVE_LEFT)
                player_try_move(-1, 0);
            else if (input & MOVE_RIGHT)
                player_try_move(1, 0);
            else if (input & MOVE_UP)
                player_try_move(0, -1);
            else if (input & MOVE_DOWN)
                player_try_move(0, 1);
        }
        if ((input & MOVE_FIRE) && !(prev_input & MOVE_FIRE))
            knock_support();
        prev_input = input;
        update_rats();
        update_snakes();
        update_gremlin();
        draw_hud(0);
        sfx_tick(1);
        frame_wait();
        frame_no++;
        if (pending_complete) {
            phases_cleared++;
            add_score(500 + pile * 5);
            sfx_start(6);
            message_box("MINA LIMPA!", "PROXIMA FASE");
            wait_frames(50);
            level_no++;
            setup_level();
            draw_field();
            prev_input = 0xFFFF;
            continue;
        }
        if (pending_death) {
            last_death_cause = pending_death;
            deaths_count++;
            lives--;
            sfx_start(5);
            {
                const char *msg = "DESMORONOU!";
                if (last_death_cause == 1)
                    msg = "O RATO PEGOU!";
                else if (last_death_cause == 2)
                    msg = "A COBRA PEGOU!";
                else if (last_death_cause == 3)
                    msg = "O GREMLIN ENTROU!";
                message_box(msg, lives > 0 ? "TENTE DE NOVO"
                                           : "FIM DE JOGO");
            }
            wait_frames(50);
            if (lives <= 0)
                break;
            reset_after_death();
            prev_input = 0xFFFF;
        }
    }
    game_state = 2;
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_skill(void)
{
#ifdef SG6
    int ex, ey;
    for (ey = 31; ey < 36; ey++)
        for (ex = 40; ex < 48; ex++)
            sg_plot_el(ex, ey, C_SKY);
    sg_num_el(40, 31, skill_sel, 1, C_YELLOW);
#else
    rect_fast(76, 138, 8, 5, COL_SKY);
    draw_num(76, 138, skill_sel, 1, C_YELLOW);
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
    memset((void *)0x8000, 0, 512);
    sg_text_el_sp(8, 0, "FORTY", C_YELLOW, 2, 4);
    sg_text_el_sp(8, 11, "NINER", C_YELLOW, 2, 4);
    rect_fast(0, 84, 128, 8, COL_GRASS);
    rect_fast(0, 92, 128, 20, COL_EARTH);
    draw_player_at(7, 6);
    draw_rat_at(11, 6);
    draw_snake_at(3, 6);
    sg_text_el(2, 31, "NIVEL 1-5", C_GREEN, 1);
    draw_skill();
    sg_text_el_c(8, 37, "O P NIVEL M FOGO", C_GREEN);
    sg_text_el_c(2, 42, "MARCELO COELHO SILVA", C_YELLOW);
#else
    draw_field();
    rect_fast(8, 104, 112, 62, C_GREEN);
    rect_fast(10, 106, 108, 58, COL_SKY);
    draw_text_c(110, "FORTY NINER", C_RED, 1);
    draw_text_c(109, "FORTY NINER", C_YELLOW, 1);
    draw_text_c(119, "MC-1000", C_YELLOW, 1);
    draw_text_c(128, "CAVE E PEGUE O OURO", C_GREEN, 1);
    draw_text(24, 138, "NIVEL 1-5", C_GREEN, 1);
    draw_skill();
    draw_text_c(147, "Q A O P MOVE M ESCORA", C_GREEN, 1);
    draw_text_c(156, "FUJA DOS RATOS", C_GREEN, 1);
    rect_fast(0, 172, 128, 20, COL_SKY);
    draw_text_c(179, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
#endif
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    draw_title();
    for (;;) {
        input = read_input();
        if ((input & MOVE_LEFT) && !(prev & MOVE_LEFT)) {
            if (skill_sel > 1)
                skill_sel--;
            draw_skill();
        }
        if ((input & MOVE_RIGHT) && !(prev & MOVE_RIGHT)) {
            if (skill_sel < 5)
                skill_sel++;
            draw_skill();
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
                sg_text_el_c(8, 37, "O P NIVEL M FOGO", c);
            }
#else
            rect_fast(8, 166, 112, 9, COL_SKY);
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
    sg_text_el(8, 33, "OURO", C_GREEN, 1);
    sg_num_el(36, 33, nuggets_got, 2, C_YELLOW);
    sg_text_el(8, 38, "RECORDE", C_GREEN, 1);
    sg_num_el(40, 38, hi_score, 5, C_YELLOW);
    sg_text_el(8, 43, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(12, 48, 104, 100, C_GREEN);
    rect_fast(14, 50, 100, 96, COL_SKY);
    draw_text_c(58, "FIM DE JOGO", C_RED, 2);
    draw_text_c(56, "FIM DE JOGO", C_YELLOW, 2);
    draw_text(24, 78, "PONTOS", C_GREEN, 1);
    draw_num(56, 78, score, 5, C_YELLOW);
    draw_text(24, 88, "FASE", C_GREEN, 1);
    draw_num(56, 88, level_no, 2, C_YELLOW);
    draw_text(24, 98, "OURO", C_GREEN, 1);
    draw_num(56, 98, nuggets_got, 2, C_YELLOW);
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
        page[i] = 0xFF;
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
    for (i = 0; i < 4; i++)
        MC_KEY0[i] = 0xFF;
    *MC_JOB = 0xC9;
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
    *MC_SHAPE0 = 0xFF;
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
    hi_score = 0;
    skill_sel = 2;
    __asm__("\tdi\n");
    gaming_mode_init();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    z80_outp(0x80, 0x60);
#elif defined(MONO)
    z80_outp(0x80, 0x9E);
#else
    z80_outp(0x80, 0x98);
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
