/*
 * QS INVADERS MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * NOTA DE EDICAO: o titulo pedido, "The Invaders", nao se
 * confirmou nas descricoes publicas como uma edicao ZX81
 * distinta (ha varios "Invaders" genericos no ZX81). O
 * substituto confirmado e o QS INVADERS (Quicksilva, Sinclair
 * ZX81, 1982), descrito publicamente com 7 fileiras de 13
 * invasores, 3 escudos, 3 canhoes laser, disco voador aleatorio
 * de pontos misteriosos, 3 niveis de habilidade, canhao bonus
 * apos cinco conjuntos destruidos, placar e recorde, velocidade
 * crescente conforme a formacao e dizimada.
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir dessas descricoes publicas: nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do original foi
 * copiado; invasores, canhao, escudos, disco e sons foram
 * criados para o hardware do MC-1000.
 * Sequencia 11 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Regras desta conversao: formacao 7x13 (91) que marcha de um
 * lado ao outro, desce ao bater na borda e acelera conforme e
 * dizimada; bombas dos invasores de baixo de cada coluna;
 * 3 escudos que se desgastam dos dois lados; um tiro por vez;
 * disco misterioso no topo valendo 50 a 300 conforme o numero
 * de tiros; fileiras valem 30/20/20/10/10/10/10; 3 canhoes,
 * nivel 1-3 no titulo (velocidade da formacao, bombas e queda),
 * canhao bonus ao comecar a sexta onda (cinco conjuntos
 * destruidos); se a formacao alcancar a linha do canhao, a
 * invasao vence. Um jogador.
 *
 * Motor no padrao provado das sequencias 01-10: modo de jogo do
 * MC-1000 (fita -subtype=gaming/TLOAD, pagina 0x0100-0x01FF
 * reinicializada, placar espelhado, IRQ da ROM nao encadeada,
 * tick proprio de 368 Hz, matriz direta pelo AY-3-8910 com reg7
 * reescrito a cada varredura, desenho incremental).
 * Tres variantes do mesmo fonte: colorida CG6 128x192 4 cores
 * (porta $80=$98, CSS=0, ceu azul); fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E, preto sobre branco como no ZX81); blocos
 * SG6 (-DSG6, $80=$60, 64x48 elementos, uma cor por celula 2x3,
 * placar em letras de bloco; EMU1000 nao renderiza SG6,
 * conferida em harness proprio). Joystick 1 em paralelo a
 * linha Y1; quem comeca escolhe o modo (fogo = joystick,
 * M/espaco = teclado: O/P lados, M/espaco atira). Nao misture.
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

#define HUD_H    14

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
    {'H', {5,5,7,5,5}}, {'K', {5,5,6,5,5}}, {'W', {5,5,7,7,5}},
    {'Z', {7,1,2,4,7}},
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
    char buf[8];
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
    char buf[8];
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
static int sfx_kind; /*1 tiro 2 abate 3 passo 5 morte 6 onda/bonus 7 disco*/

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





/* ---------------- estado exposto (smoke le pelo .map) -------- */
#define ROWS_A   7
#define COLS_A   13
#define N_ALIENS 91
#define PLAYER_Y 172
#define PLAYER_W 12
#define SHIELD_Y 148
#define SAUCER_Y 16
#define MAX_BOMBS 4

#if defined(SG6)
#define BG_BYTE 0
#elif defined(MONO)
#define BG_BYTE 0xFF
#else
#define BG_BYTE 0xAA
#endif

int game_state;                 /* 0 titulo 1 jogando 2 fim */
int player_x;
unsigned int score;
int hi_score;
int lives;
int wave;
int skill_sel;                  /* 1..3 */
int aliens_alive;
int kills;
int shots_fired;
int form_x, form_y, form_dir, form_timer;
int shot_on, shot_x, shot_y;
int saucer_on, saucer_x, saucer_hits, saucer_timer;
int shield_hp;
int deaths;
int bonus_awarded;
int bombs_active;
int frame_no;
unsigned char alien_alive[N_ALIENS];
unsigned char shield_cell[3][54];       /* 9x6 celulas de 2px */

static unsigned int rng_state;
static int anim_frame;
int bomb_x[MAX_BOMBS], bomb_y[MAX_BOMBS];
unsigned char bomb_on[MAX_BOMBS];
int bomb_timer;
static int saucer_dir;
static int banner_frames;
static int invuln_frames;
static int form_dirty, shield_dirty;
static int drawn_form_y;
static int hud_score, hud_lives, hud_wave;

static const unsigned char row_col[ROWS_A] = {3, 1, 0, 1, 0, 3, 0};
static const unsigned char row_pts[ROWS_A] = {30, 20, 20, 10, 10, 10, 10};
static const unsigned char shield_x[3] = {14, 55, 96};
static const char shield_shape[6][10] = {
    "011111110", "111111111", "111111111",
    "111111111", "111000111", "111000111"
};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 10 > 255 ? 255 : score / 10);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 10 > 255 ? 255 : hi_score / 10);
}

static int count_alive(void)
{
    int i, n = 0;
    for (i = 0; i < N_ALIENS; i++)
        if (alien_alive[i])
            n++;
    aliens_alive = n;
    return n;
}

static int count_shield(void)
{
    int s, i, n = 0;
    for (s = 0; s < 3; s++)
        for (i = 0; i < 54; i++)
            if (shield_cell[s][i])
                n++;
    shield_hp = n;
    return n;
}

static void setup_wave(void)
{
    int i, s, r, c;
    for (i = 0; i < N_ALIENS; i++)
        alien_alive[i] = 1;
    for (s = 0; s < 3; s++)
        for (r = 0; r < 6; r++)
            for (c = 0; c < 9; c++)
                shield_cell[s][r * 9 + c] =
                    shield_shape[r][c] == '1' ? 1 : 0;
    form_x = 7;
    form_y = 28 + (wave - 1) * 4;
    if (form_y > 40)
        form_y = 40;
    form_dir = 1;
    form_timer = 10;
    anim_frame = 0;
    shot_on = 0;
    for (i = 0; i < MAX_BOMBS; i++)
        bomb_on[i] = 0;
    bombs_active = 0;
    bomb_timer = 70;
    saucer_on = 0;
    saucer_x = -16;
    saucer_timer = 650;
    player_x = 58;
    banner_frames = 30;
    invuln_frames = 0;
    form_dirty = 1;
    shield_dirty = 1;
    drawn_form_y = form_y;
    count_alive();
    count_shield();
}

/* ---------------- desenho ---------------- */
static void clear_screen(void)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#else
    memset((void *)0x8000, BG_BYTE, 6144);
#endif
    hud_score = -1;
    hud_lives = -1;
    hud_wave = -1;
}

static void draw_alien(int x, int y, int row)
{
    /* tres retangulos por invasor: o sccz80 e lento demais
       para plot por pixel em 91 invasores */
    unsigned char c = row_col[row];
#ifdef MONO
    c = 0;
#endif
#ifdef SG6
    /* bloco unico: redesenhar 91 invasores em SG6 precisa
       ser barato, senao a formacao vive no meio do desenho */
    rect_fast(x, y + 1, 6, 4, c);
    return;
#endif
    if (row == 0)
        rect_fast(x + 1, y, 4, 1, c);           /* cabeca larga */
    else
        rect_fast(x + 2, y, 2, 1, c);           /* antenas */
    rect_fast(x, y + 1, 6, 2, c);               /* corpo */
    if (anim_frame == 0) {                      /* pernas abertas */
        rect_fast(x, y + 4, 2, 1, c);
        rect_fast(x + 4, y + 4, 2, 1, c);
    } else {                                    /* pernas fechadas */
        rect_fast(x + 1, y + 4, 2, 1, c);
        rect_fast(x + 3, y + 4, 2, 1, c);
    }
}

static void draw_player(void)
{
    if (invuln_frames > 0 && ((frame_no >> 2) & 1))
        return;
    rect_fast(player_x + 5, PLAYER_Y, 2, 3, C_GREEN);   /* cano */
    rect_fast(player_x + 2, PLAYER_Y + 3, 8, 2, C_GREEN);
    rect_fast(player_x, PLAYER_Y + 5, PLAYER_W, 3, C_GREEN);
    rect_fast(player_x + 5, PLAYER_Y + 5, 2, 1, C_YELLOW);
}

static void draw_saucer(void)
{
    if (!saucer_on)
        return;
    rect_fast(saucer_x + 5, SAUCER_Y, 4, 2, C_YELLOW);  /* cupula */
    rect_fast(saucer_x + 2, SAUCER_Y + 2, 10, 2, C_RED);
    rect_fast(saucer_x, SAUCER_Y + 4, 14, 1, C_RED);
    plot(saucer_x + 3, SAUCER_Y + 3, C_YELLOW);
    plot(saucer_x + 7, SAUCER_Y + 3, C_YELLOW);
    plot(saucer_x + 11, SAUCER_Y + 3, C_YELLOW);
}

static void draw_formation(void)
{
    int r, c, ax, ay = form_y;
    unsigned char *alive = alien_alive;
    for (r = 0; r < ROWS_A; r++) {
        ax = form_x;
        for (c = 0; c < COLS_A; c++) {
            if (*alive)
                draw_alien(ax, ay, r);
            alive++;
            ax += 9;
        }
        ay += 9;
    }
    drawn_form_y = form_y;
    form_dirty = 0;
}

static void erase_formation_band(void)
{
    int y0 = drawn_form_y < form_y ? drawn_form_y : form_y;
    int y1 = drawn_form_y > form_y ? drawn_form_y : form_y;
    int h = (y1 - y0) + ROWS_A * 9;
    if (y0 < HUD_H)
        y0 = HUD_H;
#ifdef SG6
    /* apaga por fileiras de celulas (memset), nao elemento
       a elemento; y0 >= 27 mantem o HUD (celulas 0-1) */
    {
        int cell0 = y0 / 12;
        int cells = h / 12 + 2;
        memset((void *)(0x8000 + cell0 * 32), 0, cells * 32);
    }
#else
    memset((void *)(0x8000 + y0 * 32), BG_BYTE, h * 32);
#endif
}

static void draw_shields(void)
{
    /* trechos continuos por fileira: poucos retangulos */
    int s, r, c, run;
    rect_fast(0, SHIELD_Y, 128, 12, C_SKY);
    for (s = 0; s < 3; s++)
        for (r = 0; r < 6; r++) {
            c = 0;
            while (c < 9) {
                if (!shield_cell[s][r * 9 + c]) {
                    c++;
                    continue;
                }
                run = 0;
                while (c + run < 9 && shield_cell[s][r * 9 + c + run])
                    run++;
                rect_fast(shield_x[s] + c * 2, SHIELD_Y + r * 2,
                          run * 2, 2, C_GREEN);
                c += run;
            }
        }
    shield_dirty = 0;
}

static void draw_ground(void)
{
    rect_fast(0, 184, 128, 2, C_GREEN);
}

static void draw_hud(int force)
{
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_SKY);
        hud_score = -1;
        hud_lives = -1;
        hud_wave = -1;
#ifdef SG6
        sg_text_el_c(0, 0, "PONTOS", C_GREEN);
        sg_text_el_c(44, 0, "VIDA", C_GREEN);
#else
        draw_text(2, 2, "PONTOS", C_GREEN, 1);
        draw_text(58, 2, "ONDA", C_GREEN, 1);
        draw_text(92, 2, "VIDAS", C_GREEN, 1);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
#endif
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
#ifdef SG6
        rect_fast(36, 0, 44, 12, C_SKY);
        sg_num_el(19, 0, score, 5, C_YELLOW);
#else
        rect_fast(28, 2, 24, 5, C_SKY);
        draw_num(28, 2, score, 6, C_YELLOW);
#endif
        mirror_score();
    }
    if (wave != hud_wave) {
        hud_wave = wave;
#ifndef SG6
        rect_fast(76, 2, 8, 5, C_SKY);
        draw_num(76, 2, (unsigned int)wave, 2, C_YELLOW);
#endif
    }
    if (lives != hud_lives) {
        int i;
        hud_lives = lives;
#ifdef SG6
        rect_fast(112, 0, 16, 12, C_SKY);
        sg_num_el(57, 0, (unsigned int)lives, 1, C_YELLOW);
#else
        rect_fast(92, 8, 34, 5, C_SKY);
        for (i = 0; i < lives - 1 && i < 5; i++) {
            rect_fast(92 + i * 7, 10, 5, 2, C_GREEN);
            rect_fast(94 + i * 7, 8, 1, 2, C_GREEN);
        }
#endif
    }
}

static void erase_movers(void)
{
    int i;
    rect_fast(player_x - 2, PLAYER_Y, PLAYER_W + 4, 8, C_SKY);
    if (shot_on) {
        rect_fast(shot_x, shot_y, 2, 6, C_SKY);
        if (shot_y < form_y + ROWS_A * 9 && shot_y + 6 > form_y)
            form_dirty = 1;
        if (shot_y < SHIELD_Y + 12 && shot_y + 6 > SHIELD_Y)
            shield_dirty = 1;
    }
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i]) {
            rect_fast(bomb_x[i], bomb_y[i], 2, 5, C_SKY);
            if (bomb_y[i] < SHIELD_Y + 12 && bomb_y[i] + 5 > SHIELD_Y)
                shield_dirty = 1;
        }
    if (saucer_on)
        rect_fast(saucer_x - 1, SAUCER_Y, 16, 5, C_SKY);
}

static void draw_movers(void)
{
    int i;
    draw_saucer();
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i]) {
            rect_fast(bomb_x[i], bomb_y[i], 2, 5, C_RED);
            rect_fast(bomb_x[i], bomb_y[i] + 2, 2, 1, C_YELLOW);
        }
    if (shot_on)
        rect_fast(shot_x, shot_y, 2, 6, C_YELLOW);
    draw_player();
}

static void draw_banner(void)
{
#ifdef SG6
    sg_text_el(14, 20, "ONDA", C_YELLOW, 2);
    sg_num_el(50, 20, (unsigned int)wave, 2, C_YELLOW);
#else
    rect_fast(34, 86, 60, 16, C_SKY);
    draw_text(42, 90, "ONDA", C_YELLOW, 2);
    draw_num(76, 93, (unsigned int)wave, 2, C_YELLOW);
#endif
}

static void clear_banner(void)
{
#ifdef SG6
    rect_fast(0, 80, 128, 48, C_SKY);   /* letras de bloco altas */
#else
    rect_fast(0, 80, 128, 28, C_SKY);
#endif
    form_dirty = 1;
    shield_dirty = 1;
}

/* ---------------- regras ---------------- */
/* celula de escudo atingida pelo ponto (x,y): erode e devolve 1 */
static int shield_hit(int x, int y)
{
    int s, c, r;
    if (y < SHIELD_Y || y >= SHIELD_Y + 12)
        return 0;
    for (s = 0; s < 3; s++) {
        if (x >= shield_x[s] && x < shield_x[s] + 18) {
            c = (x - shield_x[s]) >> 1;
            r = (y - SHIELD_Y) >> 1;
            if (shield_cell[s][r * 9 + c]) {
                shield_cell[s][r * 9 + c] = 0;
                shield_dirty = 1;
                count_shield();
                return 1;
            }
        }
    }
    return 0;
}

static void add_score(int points)
{
    score += (unsigned int)points;
    if (score > 60000U)
        score = 60000U;
}

static void spawn_bomb(void)
{
    int i, tries, col, row, active = 0;
    int max_bombs = skill_sel + 1;
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i])
            active++;
    bombs_active = active;
    if (active >= max_bombs)
        return;
    for (tries = 0; tries < 16; tries++) {
        i = (int)(rng() % N_ALIENS);
        if (!alien_alive[i])
            continue;
        col = i % COLS_A;
        row = ROWS_A - 1;
        while (row >= 0 && !alien_alive[row * COLS_A + col])
            row--;
        if (row < 0)
            continue;
        for (i = 0; i < MAX_BOMBS; i++)
            if (!bomb_on[i]) {
                bomb_on[i] = 1;
                bomb_x[i] = form_x + col * 9 + 2;
                bomb_y[i] = form_y + row * 9 + 6;
                bombs_active = active + 1;
                return;
            }
        return;
    }
}

static void formation_step(void)
{
    int r, c, left = COLS_A, right = -1, bottom = -1;
    static const unsigned char base_interval[4] = {0, 16, 11, 7};
    {
        unsigned char *alive = alien_alive;
        for (r = 0; r < ROWS_A; r++)
            for (c = 0; c < COLS_A; c++) {
                if (*alive) {
                    if (c < left) left = c;
                    if (c > right) right = c;
                    if (r > bottom) bottom = r;
                }
                alive++;
            }
    }
    if (right < 0)
        return;
    if (form_dir > 0 && form_x + right * 9 + 8 >= 126) {
        form_dir = -1;
        form_y += 5;
    } else if (form_dir < 0 && form_x + left * 9 - 2 <= 0) {
        form_dir = 1;
        form_y += 5;
    } else {
        form_x += form_dir * 2;
    }
    anim_frame = anim_frame ? 0 : 1;
    form_dirty = 1;
    sfx_start(3);                       /* passo da formacao */
    /* intervalo encurta conforme a formacao e dizimada */
    form_timer = 2 + (int)base_interval[skill_sel] * aliens_alive
                     / N_ALIENS;
    /* invasores sobre os escudos comem as celulas */
    if (form_y + bottom * 9 + 5 > SHIELD_Y) {
        int s;
        for (s = 0; s < 3; s++) {
            int i;
            for (i = 0; i < 54; i++)
                if (SHIELD_Y + (i / 9) * 2 < form_y + bottom * 9 + 5)
                    shield_cell[s][i] = 0;
        }
        shield_dirty = 1;
        count_shield();
    }
}

/* devolve 1 se o canhao foi atingido ou a invasao chegou */
static int update_step(int input)
{
    int i, r, c;
    count_alive();

    if (input & MOVE_LEFT)
        player_x -= 2;
    if (input & MOVE_RIGHT)
        player_x += 2;
    if (player_x < 0) player_x = 0;
    if (player_x > 116) player_x = 116;
    if ((input & MOVE_FIRE) && !shot_on) {
        shot_on = 1;
        shot_x = player_x + 5;
        shot_y = PLAYER_Y - 6;
        shots_fired++;
        sfx_start(1);
    }
    if (invuln_frames > 0)
        invuln_frames--;

    /* formacao */
    if (--form_timer <= 0)
        formation_step();

    /* disco voador misterioso */
    if (saucer_on) {
        saucer_x += saucer_dir;
        if (saucer_x < -16 || saucer_x > 128) {
            saucer_on = 0;
            saucer_timer = 500 + (int)(rng() & 255);
        }
    } else if (--saucer_timer <= 0) {
        saucer_on = 1;
        if (rng() & 1) {
            saucer_dir = 1;
            saucer_x = -14;
        } else {
            saucer_dir = -1;
            saucer_x = 128;
        }
        sfx_start(7);
    }

    /* bombas dos invasores */
    if (--bomb_timer <= 0) {
        int interval = 46 - skill_sel * 8 - wave * 2;
        if (interval < 14)
            interval = 14;
        bomb_timer = interval + (int)(rng() & 15);
        spawn_bomb();
    }
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i]) {
            bomb_y[i] += 2 + skill_sel;
            if (bomb_y[i] > 182) {
                bomb_on[i] = 0;
            } else if (shield_hit(bomb_x[i] + 1, bomb_y[i] + 4)) {
                bomb_on[i] = 0;
            } else if (invuln_frames <= 0 &&
                       bomb_x[i] + 1 > player_x &&
                       bomb_x[i] < player_x + PLAYER_W &&
                       bomb_y[i] + 5 > PLAYER_Y &&
                       bomb_y[i] < PLAYER_Y + 8) {
                bomb_on[i] = 0;
                return 1;
            }
        }
    {
        int active = 0;
        for (i = 0; i < MAX_BOMBS; i++)
            if (bomb_on[i])
                active++;
        bombs_active = active;
    }

    /* tiro do canhao */
    if (shot_on) {
        shot_y -= 6;
        if (shot_y < HUD_H) {
            shot_on = 0;
        } else if (shield_hit(shot_x + 1, shot_y)) {
            shot_on = 0;
        } else if (saucer_on && shot_x + 1 >= saucer_x &&
                   shot_x < saucer_x + 14 &&
                   shot_y < SAUCER_Y + 5 && shot_y + 6 > SAUCER_Y) {
            /* pontos misteriosos: 50..300 conforme os tiros */
            add_score(50 + (shots_fired % 6) * 50);
            saucer_on = 0;
            saucer_hits++;
            saucer_timer = 500 + (int)(rng() & 255);
            shot_on = 0;
            sfx_start(7);
        } else {
            {
                unsigned char *alive = alien_alive;
                int ay = form_y;
                for (r = 0; r < ROWS_A && shot_on; r++) {
                    int ax = form_x;
                    for (c = 0; c < COLS_A; c++) {
                        if (*alive &&
                            shot_x + 1 > ax && shot_x < ax + 6 &&
                            shot_y < ay + 5 && shot_y + 6 > ay) {
                            *alive = 0;
                            kills++;
                            add_score(row_pts[r]);
                            shot_on = 0;
                            form_dirty = 1;
                            count_alive();
                            sfx_start(2);
                            break;
                        }
                        alive++;
                        ax += 9;
                    }
                    if (shot_on)
                        alive += COLS_A - c;
                    ay += 9;
                }
            }
        }
    }

    /* invasao chegou a linha do canhao */
    for (r = ROWS_A - 1; r >= 0; r--) {
        int any = 0;
        for (c = 0; c < COLS_A; c++)
            if (alien_alive[r * COLS_A + c])
                any = 1;
        if (any) {
            if (form_y + r * 9 + 5 >= PLAYER_Y)
                return 2;
            break;
        }
    }
    return 0;
}

static void death_animation(void)
{
    int i;
    sfx_start(5);
    for (i = 0; i < 22; i++) {
        int rad = i < 8 ? i + 1 : 15 - i / 2;
        erase_movers();
        if (form_dirty) {
            erase_formation_band();
            draw_formation();
        }
        if (shield_dirty)
            draw_shields();
        draw_movers();
        rect_fast(player_x, PLAYER_Y, PLAYER_W, 8, C_SKY);
        rect_fast(player_x + 6 - rad, PLAYER_Y + 3, rad * 2, 2,
                  C_YELLOW);
        rect_fast(player_x + 5, PLAYER_Y + 4 - rad / 2, 2, rad,
                  C_RED);
        draw_hud(0);
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static void play_game(void)
{
    int input, hit;
    game_state = 1;
    score = 0;
    lives = 3;
    wave = 1;
    kills = 0;
    shots_fired = 0;
    saucer_hits = 0;
    deaths = 0;
    bonus_awarded = 0;
    rng_state = (unsigned int)(ticks * 977U + 24681U);
    setup_wave();
    clear_screen();
    draw_hud(1);
    draw_ground();
    draw_formation();
    draw_shields();
    draw_movers();

    while (lives > 0) {
        input = read_input();
        erase_movers();
        frame_no++;
        if (banner_frames > 0) {
            banner_frames--;
            if (banner_frames == 29)
                draw_banner();
            if (banner_frames == 0) {
                clear_banner();
                erase_formation_band();
                draw_formation();
                draw_shields();
                draw_ground();
            }
            draw_movers();
            draw_hud(0);
            sfx_tick(1);
            frame_wait();
            continue;
        }
        hit = update_step(input);
        if (form_dirty) {
            erase_formation_band();
            draw_formation();
        }
        if (shield_dirty) {
            draw_shields();
            if (form_y + ROWS_A * 9 > SHIELD_Y) {
                erase_formation_band();
                draw_formation();
            }
        }
        draw_movers();
        draw_hud(0);
        if (hit == 2) {                 /* invasao completada */
            lives = 0;
            deaths++;
            sfx_start(5);
            break;
        }
        if (hit == 1) {
            lives--;
            deaths++;
            draw_hud(0);
            death_animation();
            if (lives <= 0)
                break;
            shot_on = 0;
            {
                int i;
                for (i = 0; i < MAX_BOMBS; i++)
                    bomb_on[i] = 0;
            }
            bombs_active = 0;
            player_x = 58;
            invuln_frames = 70;
            form_dirty = 1;
            shield_dirty = 1;
            continue;
        }
        if (aliens_alive == 0) {        /* conjunto destruido */
            wave++;
            if (wave == 6 && !bonus_awarded) {
                /* canhao bonus apos cinco conjuntos */
                bonus_awarded = 1;
                lives++;
                sfx_start(6);
            } else {
                sfx_start(6);
            }
            setup_wave();
            clear_screen();
            draw_hud(1);
            draw_ground();
            draw_formation();
            draw_shields();
            draw_movers();
            continue;
        }
        sfx_tick(1);
        frame_wait();
    }
}

/* ---------------- titulo e fim de jogo ---------------- */
static void draw_skill(void)
{
#ifdef SG6
    rect_fast(100, 92, 16, 16, C_SKY);
    sg_num_el(52, 23, (unsigned int)skill_sel, 1, C_YELLOW);
#else
    rect_fast(84, 132, 8, 5, C_SKY);
    draw_num(84, 132, (unsigned int)skill_sel, 1, C_YELLOW);
#endif
}

static void draw_title(void)
{
    game_state = 0;
    score = 0;
    lives = 3;
    wave = 1;
    setup_wave();
    banner_frames = 0;
    clear_screen();
#ifdef SG6
    sg_text_el_sp(16, 0, "QS", C_YELLOW, 2, 4);
    sg_text_el_sp(0, 10, "INVADERS", C_YELLOW, 2, 4);
    draw_alien(20, 84, 0);
    draw_alien(44, 84, 1);
    draw_alien(68, 84, 3);
    draw_alien(92, 84, 5);
    draw_ground();
    sg_text_el(8, 23, "NIVEL 1-3", C_GREEN, 1);
    draw_skill();
    sg_text_el_c(8, 29, "O P MOVE M ATIRA", C_GREEN);
    sg_text_el_c(2, 41, "MARCELO COELHO SILVA", C_YELLOW);
#else
    draw_text_c(16, "QS INVADERS", C_RED, 2);
    draw_text_c(14, "QS INVADERS", C_YELLOW, 2);
    draw_text_c(30, "MC-1000", C_GREEN, 1);
    form_y = 44;
    draw_formation();
    draw_shields();
    draw_player();
    draw_ground();
    draw_text(40, 132, "NIVEL 1-3", C_GREEN, 1);
    draw_skill();
    draw_text_c(108, "7 FILEIRAS DE 13", C_GREEN, 1);
    draw_text_c(116, "3 ESCUDOS 3 CANHOES", C_GREEN, 1);
    draw_text_c(124, "O P MOVE  M ATIRA", C_GREEN, 1);
    if (hi_score > 0) {
        draw_text(34, 2, "RECORDE", C_GREEN, 1);
        draw_num(66, 2, (unsigned int)hi_score, 6, C_YELLOW);
    }
    draw_text_c(163, "MARCELO COELHO SILVA", C_YELLOW, 1);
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
            if (skill_sel < 3)
                skill_sel++;
            draw_skill();
        }
        if ((input & MOVE_FIRE) && !(prev & MOVE_FIRE)) {
            control_joystick_mode = input_fire_joy && !input_fire_key;
            return;
        }
        prev = input;
        frame_wait();
        frame_no++;
#ifdef SG6
        if ((frame_no & 31) == 0) {
            rect_fast(0, 140, 128, 20, C_SKY);
            if ((frame_no >> 5) & 1)
                sg_text_el_c(5, 35, "M TECLADO FOGO JOYSTICK",
                             C_YELLOW);
        }
#else
        if ((frame_no & 31) == 0) {
            rect_fast(8, 140, 112, 7, C_SKY);
            if ((frame_no >> 5) & 1)
                draw_text_c(141, "M TECLADO - FOGO JOYSTICK",
                            C_YELLOW, 1);
        }
#endif
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 2;
    sound_off();
#ifdef SG6
    rect_fast(0, 64, 128, 64, C_SKY);
    sg_text_el_sp(4, 16, "FIM DE", C_YELLOW, 2, 4);
    sg_text_el_sp(8, 27, "JOGO", C_YELLOW, 2, 4);
    sg_text_el_c(8, 38, "PONTOS", C_GREEN);
    sg_num_el(34, 38, score, 5, C_YELLOW);
#else
    rect_fast(18, 58, 92, 72, C_GREEN);
    rect_fast(20, 60, 88, 68, C_SKY);
    draw_text_c(68, "FIM DE JOGO", C_RED, 2);
    draw_text_c(66, "FIM DE JOGO", C_YELLOW, 2);
    draw_text(34, 88, "PONTOS", C_GREEN, 1);
    draw_num(62, 88, score, 6, C_YELLOW);
    draw_text(34, 98, "ABATES", C_GREEN, 1);
    draw_num(62, 98, (unsigned int)kills, 3, C_YELLOW);
    draw_text(34, 108, "RECORDE", C_GREEN, 1);
    draw_num(62, 108, (unsigned int)hi_score, 6, C_YELLOW);
    draw_text_c(118, "FOGO VOLTA", C_GREEN, 1);
#endif
    for (;;) {
        input = read_input();
        if ((input & MOVE_FIRE) && !(prev & MOVE_FIRE))
            return;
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
