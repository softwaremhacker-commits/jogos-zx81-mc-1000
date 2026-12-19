/*
 * MONSTER MUNCHER MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do Monster Muncher (labirinto
 * tipo Pac-Man dos micros Sinclair da epoca): comer todos os
 * pontos/macas do labirinto fugindo dos monstros; os impulsionadores
 * (pilulas de poder) dos cantos deixam o Muncher superpoderoso por
 * pouco tempo e ai ele come os monstros; fruta de bonus aparece no
 * meio da fase; limpar o labirinto sobe de fase, mais rapido.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho, som ou
 * labirinto do original foi copiado: o labirinto de 16x21 celulas,
 * os desenhos e os sons sao originais, feitos para o hardware do
 * MC-1000. Sequencia 06 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Regras desta conversao: ponto 10, pilula 50, monstro comido em
 * sequencia na mesma pilula 100/200/400/800, fruta 100 na fase 1
 * subindo 200 por fase (teto 900), aparecendo aos 70 e aos 140
 * pontos comidos da fase. Tres vidas; Muncher extra aos 2000
 * pontos e a cada 4000 depois. Quatro monstros com personalidades
 * proprias (persegue, embosca a frente, flanqueia e o timido que
 * foge de perto), ondas de perseguicao e dispersao para os cantos,
 * tunel lateral que atravessa a tela (monstro anda devagar nele),
 * saida escalonada da casa central. Monstro comido volta para a
 * casa e espera para sair de novo (sem a animacao dos olhos
 * voltando). Um jogador.
 *
 * Motor no padrao provado das sequencias 01-05:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada na
 *    partida, placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da ROM
 *    NAO encadeada; tick proprio de 368 Hz, matriz lida direto
 *    pelo AY-3-8910 (reg7 reescrito a cada varredura), desenho
 *    incremental (o labirinto so redesenha a celula que muda e as
 *    entidades apagam redesenhando as celulas sob elas).
 *  - Tres variantes do mesmo fonte:
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/
 *    azul/vermelho) - fundo azul, paredes verdes, pontos e
 *    Muncher amarelos, monstros vermelhos e amarelos, assustados
 *    verdes piscando para amarelo no fim do poder.
 *    fiel monocromatica RG6/HGR (-DMONO): 256x192, porta
 *    0x80 = 0x9E (CSS=1: branco/preto), preto sobre branco como
 *    no ZX81; as coordenadas logicas continuam 128x192 e cada
 *    pixel logico ocupa 2 px RG6. Monstro assustado e branco com
 *    contorno e olhos pretos.
 *    blocos SG6 (-DSG6): semigrafico 6, 64x48 elementos, porta
 *    0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1, CSS=0), 512 bytes de
 *    VRAM, uma cor por celula de 2x3 elementos - cada celula do
 *    labirinto (8x8 logicos) vira 4x2 elementos sobre fundo
 *    preto, paredes e pontos azuis (mesma cor, para a cor
 *    da celula de caractere nao sangrar), assustados azuis. No MC-1000
 *    de fabrica o A/S e global na porta $80: a tela inteira e
 *    texto, SG4 ou SG6, sem misturar texto com blocos, entao
 *    placar e mensagens vao em letras de bloco. O EMU1000 nao
 *    renderiza SG6, entao a variante e conferida em harness
 *    proprio (tests/smoke_z80.py decodifica o SG6 pelo datasheet
 *    do MC6847), sem teste em hardware real.
 *  - Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick (Q desce); M/espaco = teclado (Q sobe,
 *    A desce, O/P lados). Sem isso Q geraria sobe+desce e
 *    cancelaria.
 *
 * Controles: O/P esquerda/direita, Q sobe, A desce (teclado) ou
 * joystick 1 nas quatro direcoes. A direcao pedida fica guardada
 * e vira na primeira esquina possivel, como no fliperama.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* direcoes do labirinto */
#define DIR_RIGHT 0
#define DIR_LEFT  1
#define DIR_DOWN  2
#define DIR_UP    3

#if defined(SG6)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     4              /* elemento apagado: preto */
#define C_WALL   2              /* paredes azuis */
#define C_DOT    2              /* pontos azuis: mesma cor da
                                   parede, senao a cor da celula
                                   de caractere sangra p/ a parede */
#define C_PLAYER 1
#define C_FRIGHT 2              /* assustado azul */
#define C_DETAIL 4              /* olhos/boca: preto */
#elif !defined(MONO)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     2              /* fundo azul */
#define C_WALL   0              /* paredes verdes */
#define C_DOT    1
#define C_PLAYER 1
#define C_FRIGHT 0              /* assustado verde */
#define C_DETAIL 2
#else
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define C_GREEN  0
#define C_YELLOW 0
#define C_BLUE   0
#define C_RED    0
#define C_BG     1
#define C_WALL   0
#define C_DOT    0
#define C_PLAYER 0
#define C_FRIGHT 1              /* assustado branco */
#define C_DETAIL 1
#endif

#define HUD_H    24
#define COLS     16
#define ROWS     21
#define CELL     8
#define TUNNEL_ROW 10
#define NMON     4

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
 * 1 ponto, 2 pilula, 3 monstro comido, 4 fruta, 5 morte,
 * 6 fase limpa, 7 vida extra */
static int sfx_kind;

static void sfx_start(int kind)
{
    sfx_kind = kind;
    if (kind == 1) sfx_frames = 4;
    else if (kind == 2) sfx_frames = 18;
    else if (kind == 3) sfx_frames = 20;
    else if (kind == 4) sfx_frames = 16;
    else if (kind == 5) sfx_frames = 45;
    else if (kind == 6) sfx_frames = 60;
    else sfx_frames = 30;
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
        ay_tone(0, 160 - sfx_frames * 24, 8);            /* ponto */
    } else if (sfx_kind == 2) {
        ay_tone(0, 320 - (18 - sfx_frames) * 14, 11);    /* pilula */
    } else if (sfx_kind == 3) {
        ay_tone(0, 80 + (20 - sfx_frames) * 10, 12);     /* monstro */
        ay_noise(8, 6);
    } else if (sfx_kind == 4) {
        ay_tone(0, 127 - ((16 - sfx_frames) / 4) * 21, 11);
    } else if (sfx_kind == 5) {
        ay_tone(0, 80 + (45 - sfx_frames) * 16, 12);     /* morte */
        ay_noise(10, 9);
    } else if (sfx_kind == 6) {
        ay_tone(0, 255 - ((60 - sfx_frames) / 12) * 40, 11);
    } else {
        ay_tone(0, 127 - ((30 - sfx_frames) / 6) * 16, 11);
    }
}

/* ---------------- estado exposto (smoke test le pelo .map) -- */
/* posicoes em pixels do labirinto: x 0..127, y 0..167 (sem HUD) */
int player_x, player_y;
int player_dir, desired_dir;
int level_no;                   /* fase, comeca em 1 */
unsigned int score;
int lives;
int deaths_count;
int phases_cleared;
int dots_left, dots_eaten;
int power_timer;                /* quadros de poder restantes */
int power_eaten;
int ghosts_eaten;
int fruit_on, fruit_timer, fruit_eaten;
int mon_x[NMON], mon_y[NMON], mon_dir[NMON];
int mon_state[NMON];            /* 0 esperando na casa, 1 solto */
int mon_wait[NMON];
unsigned char grid[ROWS * COLS]; /* 0 vazio 1 ponto 2 pilula 3 parede */

static unsigned int hi_score;
static int title_mode;
static int rng_state;
static int frame_no;
static int next_extra;
static int ghost_chain;         /* proximo valor da sequencia */
int wave_timer;          /* quadros da onda atual */
int wave_scatter;        /* 1 dispersao, 0 perseguicao */
static int fruit_stage;         /* frutas ja oferecidas na fase */
static int hud_score, hud_lives, hud_level, hud_hi;
static int power_blink;

static const char *const maze_def[ROWS] = {
    "################",
    "#o...#....#...o#",
    "#.##........##.#",
    "#.##.######.##.#",
    "#....#....#....#",
    "#.##.#.##.#.##.#",
    "#..#........#..#",
    "###..######..###",
    "#..............#",
    "#.##.##  ##.##.#",
    " ....#    #.... ",
    "#.##.#....#.##.#",
    "#...#......#...#",
    "#.##.#.##.#.##.#",
    "#....#....#....#",
    "#.##.######.##.#",
    "#.##........##.#",
    "#o...#....#...o#",
    "#.####....####.#",
    "#..............#",
    "################"
};

static const int dir_dx[4] = { 1, -1, 0, 0 };
static const int dir_dy[4] = { 0, 0, 1, -1 };
static const int dir_opp[4] = { 1, 0, 3, 2 };
/* casa central e cantos de dispersao, em celulas */
static const int home_cx[NMON] = { 7, 8, 6, 9 };
static const int home_cy[NMON] = { 10, 10, 10, 10 };
static const int corner_cx[NMON] = { 14, 1, 14, 1 };
static const int corner_cy[NMON] = { 1, 1, 19, 19 };
#ifndef MONO
static const unsigned char mon_color[NMON] = {
    C_RED, C_YELLOW, C_RED, C_YELLOW
};
#else
static const unsigned char mon_color[NMON] = { 0, 0, 0, 0 };
#endif

static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7FFF) % n;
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
        /* Muncher extra aos 2000 e a cada 4000 depois */
        if (next_extra == 2000)
            next_extra = 6000;
        else
            next_extra += 4000;
        if (lives < 6)
            lives++;
        sfx_start(7);
    }
}

static int cell_wall(int cx, int cy)
{
    if (cy == TUNNEL_ROW && (cx < 0 || cx >= COLS))
        return 0;               /* tunel atravessa */
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return 1;
    return grid[cy * COLS + cx] == 3;
}


/* ---------------- desenho do labirinto e entidades ---------- */
#ifdef SG6
/* celula do labirinto = 4x2 elementos = 2 bytes de caractere
 * por fileira de elementos; escrita direta na VRAM */
static void sg_fill_cell(int cx, int cy, unsigned char c)
{
    int r, b;
    for (r = 0; r < 2; r++) {
        int ey = 6 + cy * 2 + r;
        unsigned char *p = (unsigned char *)0x8000
            + sg_row_off[ey] + cx * 2;
        unsigned char mask = sg_mask[ey][0] | sg_mask[ey][1];
        for (b = 0; b < 2; b++) {
            if (c >= 4)
                p[b] &= (unsigned char)~mask;
            else
                p[b] = (unsigned char)((p[b] & ~(0xC0 | mask))
                                       | (c << 6) | mask);
        }
    }
}
#endif

static void draw_cell(int cx, int cy)
{
    int x, y;
    unsigned char g;
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return;
    x = cx * CELL;
    y = HUD_H + cy * CELL;
    g = grid[cy * COLS + cx];
#ifdef SG6
    if (g == 3) {
        sg_fill_cell(cx, cy, C_WALL);
        return;
    }
    sg_fill_cell(cx, cy, C_BG);
    if (g == 1) {
        sg_plot_el(cx * 4 + 1, 6 + cy * 2, C_DOT);
        sg_plot_el(cx * 4 + 2, 6 + cy * 2, C_DOT);
    } else if (g == 2) {
        if (power_blink) {
            sg_plot_el(cx * 4 + 1, 6 + cy * 2, C_RED);
            sg_plot_el(cx * 4 + 2, 6 + cy * 2, C_RED);
            sg_plot_el(cx * 4 + 1, 7 + cy * 2, C_RED);
            sg_plot_el(cx * 4 + 2, 7 + cy * 2, C_RED);
        } else {
            sg_plot_el(cx * 4 + 1, 6 + cy * 2, C_DOT);
            sg_plot_el(cx * 4 + 2, 6 + cy * 2, C_DOT);
        }
    }
    if (fruit_on && cx == 7 && cy == 12) {
        sg_plot_el(cx * 4 + 1, 7 + cy * 2, C_RED);
        sg_plot_el(cx * 4 + 2, 7 + cy * 2, C_RED);
        sg_plot_el(cx * 4 + 2, 6 + cy * 2, C_GREEN);
    }
    return;
#else
    if (g == 3) {
        rect_fast(x, y, CELL, CELL, C_WALL);
        rect_fast(x + 1, y + 1, CELL - 2, CELL - 2, C_BG);
        return;
    }
    rect_fast(x, y, CELL, CELL, C_BG);
    if (g == 1)
        rect_fast(x + 3, y + 3, 2, 2, C_DOT);
    else if (g == 2) {
        if (power_blink)
            rect_fast(x + 2, y + 2, 4, 4, C_RED);
        else
            rect_fast(x + 3, y + 3, 2, 2, C_DOT);
    }
    if (fruit_on && cx == 7 && cy == 12) {
        /* fruta de bonus: corpo redondo com folhinha */
        rect_fast(x + 2, y + 3, 4, 4, C_RED);
        rect_fast(x + 3, y + 2, 2, 1, C_RED);
        plot(x + 4, y + 1, C_GREEN);
        plot(x + 5, y + 1, C_GREEN);
    }
#endif
}

static void redraw_under(int px, int py)
{
    /* redesenha as celulas sob uma entidade de 8x8 em px,py
     * (pixels do labirinto, sem HUD) */
    int cx1 = px / CELL;
    int cy1 = py / CELL;
    int cx2 = (px + CELL - 1) / CELL;
    int cy2 = (py + CELL - 1) / CELL;
    int cx, cy;
    if (px < 0) cx1 = -1;
    if (py < 0) cy1 = -1;
    for (cy = cy1; cy <= cy2; cy++)
        for (cx = cx1; cx <= cx2; cx++)
            draw_cell(cx, cy);
    /* fora da grade (tunel) e fundo puro */
    if (px < 0)
        rect_fast(0, HUD_H + py, CELL + px, CELL, C_BG);
    if (px > 120)
        rect_fast(px, HUD_H + py, 128 - px, CELL, C_BG);
}

static int drawn_px, drawn_py, drawn_player;
static int drawn_mx[NMON], drawn_my[NMON], drawn_mon[NMON];

static void erase_entities(void)
{
    int i;
    if (drawn_player)
        redraw_under(drawn_px, drawn_py);
    for (i = 0; i < NMON; i++)
        if (drawn_mon[i])
            redraw_under(drawn_mx[i], drawn_my[i]);
    drawn_player = 0;
    for (i = 0; i < NMON; i++)
        drawn_mon[i] = 0;
}

static void draw_player(void)
{
    int x = player_x;
    int y = HUD_H + player_y;
    int open = (frame_no >> 2) & 1;
#ifdef SG6
    {
        int ex = x >> 1;
        int ey = y >> 2;
        int dx, dy;
        for (dy = 0; dy < 2; dy++)
            for (dx = 0; dx < 3; dx++)
                sg_plot_el(ex + dx, ey + dy, C_PLAYER);
        if (open)
            sg_plot_el(ex + 1 + dir_dx[player_dir],
                       ey + (dir_dy[player_dir] > 0 ? 1 : 0),
                       C_DETAIL);
    }
    return;
#endif
    /* corpo redondo 7x7 */
    rect_fast(x + 2, y, 4, 1, C_PLAYER);
    rect_fast(x + 1, y + 1, 6, 5, C_PLAYER);
    rect_fast(x + 2, y + 6, 4, 1, C_PLAYER);
    if (open) {
        /* boca em cunha para a direcao do movimento */
        if (player_dir == DIR_RIGHT) {
            rect_fast(x + 4, y + 3, 4, 1, C_DETAIL);
            rect_fast(x + 5, y + 2, 3, 1, C_DETAIL);
            rect_fast(x + 5, y + 4, 3, 1, C_DETAIL);
        } else if (player_dir == DIR_LEFT) {
            rect_fast(x, y + 3, 4, 1, C_DETAIL);
            rect_fast(x, y + 2, 3, 1, C_DETAIL);
            rect_fast(x, y + 4, 3, 1, C_DETAIL);
        } else if (player_dir == DIR_DOWN) {
            rect_fast(x + 3, y + 4, 1, 4, C_DETAIL);
            rect_fast(x + 2, y + 5, 1, 3, C_DETAIL);
            rect_fast(x + 4, y + 5, 1, 3, C_DETAIL);
        } else {
            rect_fast(x + 3, y, 1, 4, C_DETAIL);
            rect_fast(x + 2, y, 1, 3, C_DETAIL);
            rect_fast(x + 4, y, 1, 3, C_DETAIL);
        }
    }
}

static void draw_monster(int i)
{
    int x = mon_x[i];
    int y = HUD_H + mon_y[i];
    unsigned char body = mon_color[i];
    int fright = 0;
    if (power_timer > 0 && mon_state[i] == 1)
        fright = 1;
    if (fright) {
        body = C_FRIGHT;
        if (power_timer < 90 && (frame_no & 8))
            body = C_YELLOW;    /* piscando: poder acabando */
    }
#ifdef SG6
    {
        int ex = x >> 1;
        int ey = y >> 2;
        int dx, dy;
        for (dy = 0; dy < 2; dy++)
            for (dx = 0; dx < 3; dx++)
                sg_plot_el(ex + dx, ey + dy, body);
        sg_plot_el(ex, ey, fright ? C_YELLOW : C_DETAIL);
        sg_plot_el(ex + 2, ey, fright ? C_YELLOW : C_DETAIL);
    }
    return;
#endif
    /* cabeca redonda, corpo e saia com pes alternados */
    rect_fast(x + 2, y, 4, 1, body);
    rect_fast(x + 1, y + 1, 6, 5, body);
    if ((frame_no >> 2) & 1) {
        rect_fast(x + 1, y + 6, 2, 1, body);
        rect_fast(x + 4, y + 6, 2, 1, body);
    } else {
        rect_fast(x + 2, y + 6, 2, 1, body);
        rect_fast(x + 5, y + 6, 2, 1, body);
    }
#ifdef MONO
    if (fright) {
        /* branco sobre branco: contorno preto */
        rect_fast(x + 1, y + 1, 6, 1, C_WALL);
        rect_fast(x + 1, y + 5, 6, 1, C_WALL);
        rect_fast(x + 1, y + 1, 1, 5, C_WALL);
        rect_fast(x + 6, y + 1, 1, 5, C_WALL);
    }
#endif
    if (fright) {
        /* carinha assustada */
        plot(x + 2, y + 2, C_YELLOW);
        plot(x + 5, y + 2, C_YELLOW);
        rect_fast(x + 2, y + 4, 4, 1, C_YELLOW);
    } else {
        /* olhos olhando para a direcao do movimento */
        int ex = dir_dx[mon_dir[i]];
        int ey = dir_dy[mon_dir[i]];
        rect_fast(x + 1, y + 1, 2, 3, C_DETAIL);
        rect_fast(x + 5, y + 1, 2, 3, C_DETAIL);
        plot(x + 2 + ex, y + 2 + ey, C_WALL);
        plot(x + 6 + ex, y + 2 + ey, C_WALL);
    }
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < NMON; i++) {
        if (mon_state[i] == 0 && (frame_no & 16))
            continue;           /* esperando: pisca na casa */
        drawn_mon[i] = 1;
        drawn_mx[i] = mon_x[i];
        drawn_my[i] = mon_y[i];
        draw_monster(i);
    }
    if (!title_mode) {
        drawn_player = 1;
        drawn_px = player_x;
        drawn_py = player_y;
        draw_player();
    }
}

static void draw_hud(int force)
{
    int i;
#ifdef SG6
    /* placar em letras de bloco: pontos | vidas | fase.
     * Sem texto misturado com blocos (A/S global). */
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 96);
        hud_score = hud_lives = hud_level = hud_hi = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        memset((void *)0x8000, 0, 10);
        memset((void *)0x8020, 0, 10);
        sg_num_el(0, 0, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        memset((void *)0x800A, 0, 7);
        memset((void *)0x802A, 0, 7);
        for (i = 0; i < lives && i < 6; i++) {
            sg_plot_el(22 + i * 2, 1, C_YELLOW);
            sg_plot_el(22 + i * 2, 2, C_YELLOW);
            sg_plot_el(22 + i * 2, 3, C_YELLOW);
        }
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        memset((void *)0x801A, 0, 6);
        memset((void *)0x803A, 0, 6);
        sg_num_el(56, 0, level_no, 2, C_YELLOW);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_BG);
        rect_fast(0, HUD_H - 1, 128, 1, C_WALL);
        draw_text(2, 2, "PONTOS", C_GREEN, 1);
        draw_text(2, 10, "RECORDE", C_GREEN, 1);
        draw_text(74, 2, "VIDAS", C_GREEN, 1);
        draw_text(74, 10, "FASE", C_GREEN, 1);
        hud_score = hud_lives = hud_level = hud_hi = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 2, 24, 5, C_BG);
        draw_num(30, 2, score, 5, C_YELLOW);
        mirror_score();
    }
    if ((int)hi_score != hud_hi) {
        hud_hi = (int)hi_score;
        rect_fast(34, 10, 24, 5, C_BG);
        draw_num(34, 10, hi_score, 5, C_YELLOW);
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(98, 1, 30, 7, C_BG);
        for (i = 0; i < lives && i < 6; i++) {
            rect_fast(98 + i * 5, 1, 4, 4, C_PLAYER);
            rect_fast(101 + i * 5, 2, 2, 1, C_DETAIL);
        }
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(98, 10, 12, 5, C_BG);
        draw_num(98, 10, level_no, 2, C_YELLOW);
    }
#endif
}

static void draw_scene(void)
{
    int cx, cy, i;
#ifdef SG6
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, HUD_H, 128, 192 - HUD_H, C_BG);
#endif
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    drawn_player = 0;
    for (i = 0; i < NMON; i++)
        drawn_mon[i] = 0;
    draw_hud(1);
}


/* ---------------- fase, renascimento e movimento ------------ */
static void setup_maze(void)
{
    int cx, cy;
    dots_left = 0;
    dots_eaten = 0;
    fruit_stage = 0;
    fruit_on = 0;
    fruit_timer = 0;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++) {
            char c = maze_def[cy][cx];
            unsigned char g = 0;
            if (c == '#')
                g = 3;
            else if (c == '.') {
                g = 1;
                dots_left++;
            } else if (c == 'o') {
                g = 2;
                dots_left++;
            }
            grid[cy * COLS + cx] = g;
        }
}

static void reset_positions(void)
{
    int i;
    player_x = 7 * CELL;
    player_y = 19 * CELL;
    player_dir = DIR_LEFT;
    desired_dir = DIR_LEFT;
    power_timer = 0;
    ghost_chain = 100;
    wave_scatter = 1;
    wave_timer = 210;           /* 7 s de dispersao */
    for (i = 0; i < NMON; i++) {
        mon_x[i] = home_cx[i] * CELL;
        mon_y[i] = home_cy[i] * CELL;
        mon_dir[i] = DIR_UP;
        mon_state[i] = 0;
        mon_wait[i] = i * 90;   /* saida escalonada */
        if (level_no >= 3)
            mon_wait[i] = i * 45;
    }
    mon_state[0] = 1;
    mon_wait[0] = 0;
}

static void respawn(void)
{
    reset_positions();
    draw_scene();
    draw_entities();
}

static int aligned(int px, int py)
{
    if (px % CELL != 0)
        return 0;
    if (py % CELL != 0)
        return 0;
    return 1;
}

static int can_go(int px, int py, int dir)
{
    int cx = px / CELL + dir_dx[dir];
    int cy = py / CELL + dir_dy[dir];
    return !cell_wall(cx, cy);
}

static void wrap_tunnel(int *px, int py)
{
    if (py != TUNNEL_ROW * CELL)
        return;
    if (*px < -CELL)
        *px = 128;
    else if (*px > 128)
        *px = -CELL;
}

static void eat_at_player(void)
{
    int cx, cy;
    unsigned char g;
    if (!aligned(player_x, player_y))
        return;
    cx = player_x / CELL;
    cy = player_y / CELL;
    if (cx < 0 || cx >= COLS)
        return;
    g = grid[cy * COLS + cx];
    if (g == 1 || g == 2) {
        grid[cy * COLS + cx] = 0;
        dots_left--;
        dots_eaten++;
        if (g == 1) {
            add_score(10);
            sfx_start(1);
        } else {
            int i;
            add_score(50);
            power_eaten++;
            power_timer = 390 - level_no * 30;
            if (power_timer < 150)
                power_timer = 150;
            ghost_chain = 100;
            /* monstros soltos invertem o sentido */
            for (i = 0; i < NMON; i++)
                if (mon_state[i] == 1)
                    mon_dir[i] = dir_opp[mon_dir[i]];
            sfx_start(2);
        }
        draw_cell(cx, cy);
        if (!fruit_on && fruit_stage < 2) {
            int at = 70;
            if (fruit_stage == 1)
                at = 140;
            if (dots_eaten >= at) {
                fruit_on = 1;
                fruit_timer = 270;
                fruit_stage++;
                draw_cell(7, 12);
            }
        }
    }
    if (fruit_on && cx == 7 && cy == 12) {
        int value = 100 + (level_no - 1) * 200;
        if (value > 900)
            value = 900;
        fruit_on = 0;
        fruit_timer = 0;
        fruit_eaten++;
        add_score(value);
        sfx_start(4);
        draw_cell(7, 12);
    }
}

static void update_player(int input)
{
    if (input & MOVE_RIGHT) desired_dir = DIR_RIGHT;
    if (input & MOVE_LEFT) desired_dir = DIR_LEFT;
    if (input & MOVE_DOWN) desired_dir = DIR_DOWN;
    if (input & MOVE_UP) desired_dir = DIR_UP;
    if (desired_dir == dir_opp[player_dir])
        player_dir = desired_dir;       /* meia-volta imediata */
    if (aligned(player_x, player_y)) {
        eat_at_player();        /* ponto da celula de partida */
        if (can_go(player_x, player_y, desired_dir))
            player_dir = desired_dir;
        if (!can_go(player_x, player_y, player_dir)) {
            eat_at_player();
            return;                     /* encostou na parede */
        }
    }
    player_x += dir_dx[player_dir];
    player_y += dir_dy[player_dir];
    wrap_tunnel(&player_x, player_y);
    eat_at_player();
}

/* alvo de cada monstro, em celulas, pela personalidade */
static void monster_target(int i, int *tx, int *ty)
{
    int pcx = player_x / CELL;
    int pcy = player_y / CELL;
    if (wave_scatter || power_timer > 0) {
        *tx = corner_cx[i];
        *ty = corner_cy[i];
        return;
    }
    if (i == 0) {
        *tx = pcx;                      /* persegue direto */
        *ty = pcy;
    } else if (i == 1) {
        *tx = pcx + dir_dx[player_dir] * 4;    /* embosca */
        *ty = pcy + dir_dy[player_dir] * 4;
    } else if (i == 2) {
        /* flanqueia: espelha o jogador em relacao ao monstro 0 */
        *tx = pcx * 2 - mon_x[0] / CELL;
        *ty = pcy * 2 - mon_y[0] / CELL;
    } else {
        int dx = mon_x[i] / CELL - pcx;
        int dy = mon_y[i] / CELL - pcy;
        int dist = dx * dx + dy * dy;
        if (dist > 36) {
            *tx = pcx;                  /* longe: persegue */
            *ty = pcy;
        } else {
            *tx = corner_cx[i];         /* perto: foge p/ o canto */
            *ty = corner_cy[i];
        }
    }
}

static void choose_monster_dir(int i)
{
    int cx = mon_x[i] / CELL;
    int cy = mon_y[i] / CELL;
    int tx, ty, d, best, best_dir, options;
    monster_target(i, &tx, &ty);
    best = 32000;
    best_dir = -1;
    options = 0;
    for (d = 0; d < 4; d++) {
        int nx, ny, dx, dy, dist;
        if (d == dir_opp[mon_dir[i]])
            continue;                   /* nao volta atras */
        nx = cx + dir_dx[d];
        ny = cy + dir_dy[d];
        if (cell_wall(nx, ny))
            continue;
        options++;
        if (power_timer > 0) {
            /* assustado: escolha ao acaso */
            if (rnd(4) == 0 || best_dir < 0)
                best_dir = d;
            continue;
        }
        dx = nx - tx;
        dy = ny - ty;
        dist = dx * dx + dy * dy;
        if (dist < best) {
            best = dist;
            best_dir = d;
        }
    }
    if (options == 0)
        best_dir = dir_opp[mon_dir[i]]; /* beco sem saida */
    if (best_dir >= 0)
        mon_dir[i] = best_dir;
}

static void update_monsters(void)
{
    int i;
    for (i = 0; i < NMON; i++) {
        int move = 1;
        if (mon_state[i] == 0) {
            if (mon_wait[i] > 0)
                mon_wait[i]--;
            if (mon_wait[i] <= 0)
                mon_state[i] = 1;
            continue;
        }
        /* ritmo: fase 1 anda 3 de 4 quadros; assustado e no
         * tunel, metade; da fase 3 em diante, todo quadro */
        if (power_timer > 0) {
            if ((frame_no + i) & 1)
                move = 0;
        } else if (mon_y[i] == TUNNEL_ROW * CELL) {
            if (mon_x[i] < 3 * CELL || mon_x[i] > 12 * CELL) {
                if ((frame_no + i) & 1)
                    move = 0;
            }
        } else if (level_no < 3) {
            if (((frame_no + i) & 3) == 0)
                move = 0;
        }
        if (!move)
            continue;
        if (aligned(mon_x[i], mon_y[i])) {
            if (!can_go(mon_x[i], mon_y[i], mon_dir[i]) ||
                mon_x[i] % CELL == 0)
                choose_monster_dir(i);
            if (!can_go(mon_x[i], mon_y[i], mon_dir[i]))
                continue;
        }
        mon_x[i] += dir_dx[mon_dir[i]];
        mon_y[i] += dir_dy[mon_dir[i]];
        wrap_tunnel(&mon_x[i], mon_y[i]);
    }
}

/* 0 nada, 1 morreu, 2 fase limpa */
static int check_collisions(void)
{
    int i;
    if (dots_left <= 0)
        return 2;
    for (i = 0; i < NMON; i++) {
        int dx, dy;
        if (mon_state[i] == 0)
            continue;
        dx = mon_x[i] - player_x;
        if (dx < 0) dx = -dx;
        dy = mon_y[i] - player_y;
        if (dy < 0) dy = -dy;
        if (dx >= 5 || dy >= 5)
            continue;
        if (power_timer > 0) {
            add_score(ghost_chain);
            ghosts_eaten++;
            ghost_chain *= 2;
            if (ghost_chain > 800)
                ghost_chain = 800;
            /* volta para a casa e espera para sair */
            mon_x[i] = home_cx[i] * CELL;
            mon_y[i] = home_cy[i] * CELL;
            mon_dir[i] = DIR_UP;
            mon_state[i] = 0;
            mon_wait[i] = 150;
            sfx_start(3);
        } else {
            return 1;
        }
    }
    return 0;
}


/* ---------------- partida ----------------------------------- */
static void death_animation(void)
{
    int i;
    sfx_start(5);
    for (i = 0; i < 45; i++) {
        erase_entities();
        if (i & 2)
            rect_fast(player_x, HUD_H + player_y, 8, 8, C_RED);
        draw_entities();
        if (i & 2)
            rect_fast(player_x, HUD_H + player_y, 8, 8, C_RED);
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static void play_game(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    deaths_count = 0;
    phases_cleared = 0;
    power_eaten = 0;
    ghosts_eaten = 0;
    fruit_eaten = 0;
    next_extra = 2000;
    rng_state = (int)ticks | 1;
    title_mode = 0;
    setup_maze();
    respawn();

    while (lives > 0) {
        int input, dt, step, result = 0;
        unsigned int now = ticks;
        static unsigned int last_ticks;
        static int tick_acc;
        tick_acc += (int)(now - last_ticks);
        last_ticks = now;
        dt = tick_acc / 12;
        tick_acc %= 12;
        if (dt < 1) dt = 1;
        if (dt > 3) dt = 3;
        frame_no++;

        input = read_input();
        erase_entities();
        for (step = 0; step < dt; step++) {
            if (result != 0)
                break;
            update_player(input);
            update_monsters();
            if (power_timer > 0)
                power_timer--;
            if (fruit_on) {
                fruit_timer--;
                if (fruit_timer <= 0) {
                    fruit_on = 0;
                    draw_cell(7, 12);
                }
            }
            if (power_timer <= 0) {
                wave_timer--;
                if (wave_timer <= 0) {
                    int i;
                    wave_scatter = !wave_scatter;
                    wave_timer = wave_scatter ? 210 : 600;
                    for (i = 0; i < NMON; i++)
                        if (mon_state[i] == 1)
                            mon_dir[i] = dir_opp[mon_dir[i]];
                }
            }
            result = check_collisions();
        }

        /* pilulas piscam a cada meio segundo */
        if ((frame_no % 15) == 0) {
            int cx, cy;
            power_blink = !power_blink;
            for (cy = 0; cy < ROWS; cy++)
                for (cx = 0; cx < COLS; cx++)
                    if (grid[cy * COLS + cx] == 2)
                        draw_cell(cx, cy);
        }

        if (result == 2) {
            int i;
            phases_cleared++;
            draw_entities();
            draw_hud(0);
            sfx_start(6);
            for (i = 0; i < 60; i++) {
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            level_no++;
            setup_maze();
            respawn();
            continue;
        }
        if (result == 1) {
            lives--;
            deaths_count++;
            draw_hud(0);
            death_animation();
            if (lives <= 0)
                return;
            respawn();          /* pontos comidos continuam */
            continue;
        }
        draw_entities();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title(void)
{
    int i;
    level_no = 1;
    score = 0;
    lives = 3;
    rng_state = 12345;
    title_mode = 1;
    power_blink = 1;
    setup_maze();
    reset_positions();
    /* monstros posados em fila para a vitrine */
    for (i = 0; i < NMON; i++) {
        mon_state[i] = 1;
        mon_x[i] = (4 + i * 2) * CELL;
        mon_y[i] = 8 * CELL;
        mon_dir[i] = DIR_LEFT;
    }
    player_x = 2 * CELL;
    player_y = 8 * CELL;
    player_dir = DIR_RIGHT;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el(6, 0, "MONSTER", C_YELLOW, 2);
    sg_text_el(6, 11, "MUNCHER", C_YELLOW, 2);
    /* fila de blocos: Muncher e os quatro monstros */
    rect_fast(16, 88, 7, 7, C_YELLOW);
    rect_fast(21, 91, 3, 1, C_BG);
    for (i = 0; i < NMON; i++) {
        rect_fast(40 + i * 16, 88, 7, 7, mon_color[i]);
        plot(42 + i * 16, 90, C_BG);
        plot(45 + i * 16, 90, C_BG);
    }
    if (hi_score > 0) {
        sg_text_el(10, 26, "RECORDE", C_GREEN, 1);
        sg_num_el(39, 26, hi_score, 5, C_YELLOW);
    } else
        sg_text_el(8, 26, "COMA OS PONTOS", C_GREEN, 1);
    sg_text_el(6, 32, "O P Q A MOVE", C_GREEN, 1);
    sg_text_el_c(5, 37, "M TECLADO FOGO JOY", C_GREEN);
    sg_text_el_c(2, 43, "MARCELO COELHO SILVA", C_YELLOW);
    drawn_player = 0;
    for (i = 0; i < NMON; i++)
        drawn_mon[i] = 0;
#else
    draw_scene();
    title_mode = 1;
    draw_entities();
    /* Muncher da vitrine, fora do draw_entities do titulo */
    draw_player();
    rect_fast(6, 40, 116, 62, C_WALL);
    rect_fast(8, 42, 112, 58, C_BG);
#ifndef MONO
    draw_text_c(48, "MONSTER", C_RED, 2);
    draw_text_c(60, "MUNCHER", C_RED, 2);
#endif
    draw_text_c(46, "MONSTER", C_YELLOW, 2);
    draw_text_c(58, "MUNCHER", C_YELLOW, 2);
    draw_text_c(74, "MC-1000", C_YELLOW, 2);
    draw_text_c(88, "COMA OS PONTOS", C_GREEN, 1);
    if (hi_score > 0) {
        draw_text(34, 94, "RECORDE", C_GREEN, 1);
        draw_num(66, 94, hi_score, 5, C_YELLOW);
    }
    rect_fast(0, 160, 128, 32, C_BG);
    draw_text_c(162, "O P LADOS Q SOBE A DESCE", C_GREEN, 1);
    draw_text_c(171, "PILULA: COMA OS MONSTROS", C_GREEN, 1);
    draw_text_c(182, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
    drawn_player = 0;
    for (i = 0; i < NMON; i++)
        drawn_mon[i] = 0;
#endif
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    draw_title();
    for (;;) {
        input = read_input();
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
            unsigned char c = ((frame_no >> 4) & 1)
                ? C_YELLOW : C_GREEN;
            sg_text_el_c(5, 37, "M TECLADO FOGO JOY", c);
#else
            rect_fast(8, 132, 112, 9, C_BG);
            if ((frame_no >> 4) & 1)
                draw_text_c(133, "M TECLADO - FOGO JOYSTICK",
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
    sg_text_el(9, 4, "FIM DE", C_YELLOW, 2);
    sg_text_el(17, 15, "JOGO", C_YELLOW, 2);
    sg_text_el(10, 27, "PONTOS", C_GREEN, 1);
    sg_num_el(35, 27, score, 5, C_YELLOW);
    sg_text_el(10, 32, "FASES", C_GREEN, 1);
    sg_num_el(35, 32, phases_cleared, 2, C_YELLOW);
    sg_text_el(10, 37, "RECORDE", C_GREEN, 1);
    sg_num_el(39, 37, hi_score, 5, C_YELLOW);
    if (score >= hi_score && score > 0)
        sg_text_el(6, 42, "NOVO RECORDE!", C_RED, 1);
    else
        sg_text_el(12, 42, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(14, 52, 100, 84, C_WALL);
    rect_fast(16, 54, 96, 80, C_BG);
#ifndef MONO
    draw_text_c(64, "FIM DE JOGO", C_RED, 2);
#endif
    draw_text_c(62, "FIM DE JOGO", C_YELLOW, 2);
    draw_text(26, 86, "PONTOS", C_GREEN, 1);
    draw_num(54, 86, score, 5, C_YELLOW);
    draw_text(26, 96, "FASES", C_GREEN, 1);
    draw_num(54, 96, phases_cleared, 2, C_YELLOW);
    draw_text(26, 106, "RECORDE", C_GREEN, 1);
    draw_num(58, 106, hi_score, 5, C_YELLOW);
    if (score >= hi_score) {
        if (score > 0)
            draw_text_c(118, "NOVO RECORDE!", C_RED, 1);
    }
    draw_text_c(126, "FOGO VOLTA", C_GREEN, 1);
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
