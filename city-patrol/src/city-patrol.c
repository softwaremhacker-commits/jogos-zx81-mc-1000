/*
 * CITY PATROL MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir da descricao publica do City Patrol (Macronics/
 * Sinclair, ZX81 16K, 1982): o comandante de uma nave laser
 * patrulha uma cidade futurista de quatro ruas de arranha-ceus
 * em pseudo-3D, procurando as naves suicidas alienigenas que
 * descem atras dos predios ate o solo; se chegam ao chao,
 * explodem e destroem parte da cidade. A patente sobe conforme
 * os alienigenas destruidos em relacao a destruicao da cidade,
 * e ha tres niveis: medio, dificil e impossivel. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do original foi
 * copiado: cidade, naves e sons sao originais, feitos para o
 * hardware do MC-1000. Sequencia 07 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Regras desta conversao: a cidade tem 4 setores lado a lado
 * (patrulha atravessando a borda da tela, com aceleracao: toque
 * anda devagar, segurar chega a velocidade maxima, como o
 * "devagar ou a toda" das resenhas) e 4 ruas em profundidade;
 * em cada setor veem-se as 4 fileiras de predios, e a nave
 * suicida desce numa das ruas, passando atras dos predios das
 * ruas da frente (o laser tambem e barrado pelo predio da
 * frente: atire acima dos telhados ou pelos vao entre predios).
 * O HUD indica a direcao do alienigena mais proximo, pois eles
 * descem mesmo nos setores vizinhos. Suicida que pousa destroi
 * o predio da rua dele e danifica os vizinhos (a serie de
 * explosoes das resenhas); a integridade da cidade cai e, a
 * 50% ou menos, a cidade cai. Pontos por rua (longe vale mais,
 * o alvo e menor): 250/200/150/100. Onda com cota de suicidas;
 * limpar a onda paga bonus de integridade e as equipes reparam
 * ate 4 predios em ruina. Tres vidas, vida extra a cada 5000.
 * Patente (CADETE a SUPREMO) pelos abates menos a destruicao.
 * Sem bomba: a nave do classico e de laser. Um jogador.
 *
 * Motor no padrao provado das sequencias 01-06:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada na
 *    partida, placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da
 *    ROM NAO encadeada; tick proprio de 368 Hz, matriz lida
 *    direto pelo AY-3-8910 (reg7 reescrito a cada varredura),
 *    desenho incremental (entidades apagam redesenhando o ceu e
 *    os predios sob elas; a cidade so redesenha inteira ao
 *    trocar de setor).
 *  - Tres variantes do mesmo fonte:
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/
 *    azul/vermelho) - ceu azul, ruas de tras verdes, da frente
 *    vermelhas, janelas e nave amarelas, suicidas vermelhos.
 *    fiel monocromatica RG6/HGR (-DMONO): 256x192, porta
 *    0x80 = 0x9E (CSS=1: branco/preto), preto sobre branco como
 *    no ZX81; coordenadas logicas 128x192, cada pixel logico
 *    ocupa 2 px RG6.
 *    blocos SG6 (-DSG6): semigrafico 6, 64x48 elementos, porta
 *    0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1, CSS=0), 512 bytes de
 *    VRAM, uma cor por celula de 2x3 elementos - cidade em
 *    blocos sobre preto, janelas apagadas. No MC-1000 de
 *    fabrica o A/S e global na porta $80: a tela inteira e
 *    texto, SG4 ou SG6, sem misturar texto com blocos, entao
 *    placar e mensagens vao em letras de bloco. O EMU1000 nao
 *    renderiza SG6; a variante e conferida em harness proprio
 *    (tests/smoke_z80.py decodifica o SG6 pelo datasheet do
 *    MC6847), sem teste em hardware real.
 *  - Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick (Q desce); M/espaco = teclado (Q sobe,
 *    A desce, O/P lados). Sem isso Q geraria sobe+desce.
 *
 * Controles: O/P esquerda/direita (segurar acelera), Q sobe,
 * A desce, M/espaco laser (teclado) ou joystick 1 + fogo.
 * No titulo, O/P escolhe a dificuldade.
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

#define HUD_H    24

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
 * 1 laser, 2 alienigena abatido, 3 predio atingido, 4 bonus, 5 morte,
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
        ay_tone(0, 60 + t * 30, 9);                     /* laser */
    } else if (sfx_kind == 2 || sfx_kind == 3 || sfx_kind == 5) {
        ay_tone(0, 90 + t * 8, 12);                     /* explosao */
        ay_noise(10, 9);
    } else {
        ay_tone(0, 255 - (t / 6) * 32, 11);             /* jingle */
    }
}

/* ---------------- estado exposto (smoke test le pelo .map) -- */
#define NLAYER 4
#define NSECT  4
#define BLD_SECT 8
#define BLD_LAYER 32
#define NALIEN 4
#define NBOLT  3

int player_x, player_y;         /* na tela do setor, 0..116 / 28..168 */
int player_sector;              /* 0..3 */
int player_vx, facing;          /* velocidade -3..3, rumo -1/+1 */
int level_no;                   /* onda, comeca em 1 */
int difficulty;                 /* 1 medio 2 dificil 3 impossivel */
unsigned int score;
int lives;
int kills, deaths_count, waves_cleared;
int buildings_down, integrity;  /* integridade 100..0 */
int aliens_active, aliens_spawned, wave_quota;
int alien_active[NALIEN];
int alien_x[NALIEN];            /* x no mundo, 0..511 */
int alien_y[NALIEN];
int alien_depth[NALIEN];        /* rua 0 (fundo) .. 3 (frente) */
int bolt_active[NBOLT];
int bolt_x[NBOLT], bolt_y[NBOLT];
int shots_fired, shots_hit, bolts_blocked;
int rank_no;                    /* 0 cadete .. 4 supremo */
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int city_fallen;
unsigned char city_h[NLAYER * BLD_LAYER];

static unsigned int hi_score;
static int rng_state;
static int frame_no;
static int next_extra;
int spawn_timer;
static int fire_cooldown;
static int invuln_timer;
static int alien_timer[NALIEN];
static int alien_sway[NALIEN];
static int bolt_vx[NBOLT];
static int bolt_sector[NBOLT];
static int expl_x, expl_y, expl_sector, expl_timer;
static int hud_score, hud_lives, hud_level, hud_integ, hud_alert;

static const int base_y[NLAYER] = { 108, 132, 156, 188 };
static const int base_h[NLAYER] = { 26, 32, 38, 44 };
static const unsigned char h_pat[8] = { 0, 14, 6, 20, 10, 24, 4, 16 };
#if defined(SG6)
static const unsigned char bld_color[NLAYER] = { 2, 0, 2, 3 };
static const unsigned char street_color[NLAYER] = { 2, 0, 2, 0 };
#elif !defined(MONO)
static const unsigned char bld_color[NLAYER] = { 0, 0, 3, 3 };
static const unsigned char street_color[NLAYER] = { 0, 0, 0, 0 };
#else
static const unsigned char bld_color[NLAYER] = { 0, 0, 0, 0 };
static const unsigned char street_color[NLAYER] = { 0, 0, 0, 0 };
#endif
static const char *const rank_name[5] = {
    "CADETE", "PILOTO", "CAPITAO", "COMANDANTE", "SUPREMO"
};
static const char *const diff_name[3] = {
    "MEDIO", "DIFICIL", "IMPOSSIVEL"
};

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

static void update_rank(void)
{
    static const int need[4] = { 60, 150, 300, 500 };
    int pts = kills * 10 - buildings_down * 15;
    int i;
    rank_no = 0;
    for (i = 0; i < 4; i++)
        if (pts >= need[i])
            rank_no = i + 1;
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

static void setup_city(void)
{
    int layer, i;
    for (layer = 0; layer < NLAYER; layer++)
        for (i = 0; i < BLD_LAYER; i++)
            city_h[layer * BLD_LAYER + i] = (unsigned char)(
                base_h[layer] + h_pat[(i + layer * 3) & 7]);
    buildings_down = 0;
    integrity = 100;
}

/* ---------------- desenho da cidade ------------------------ */

#ifdef SG6
/* predio em blocos, so as fileiras de elementos ey1..ey2:
 * apagar entidade nao pode redesenhar o predio inteiro */
static void sg_building_rows(int layer, int i, int ey1, int ey2)
{
    int idx = player_sector * BLD_SECT + i;
    int h = city_h[layer * BLD_LAYER + idx];
    int top_ey = (base_y[layer] - h) >> 2;
    int ey, b;
    if (ey1 < top_ey)
        ey1 = top_ey;
    if (ey2 > ((base_y[layer] - 1) >> 2))
        ey2 = (base_y[layer] - 1) >> 2;
    for (ey = ey1; ey <= ey2; ey++) {
        unsigned char *pp = (unsigned char *)0x8000
            + sg_row_off[ey] + i * 4;
        unsigned char mask = sg_mask[ey][0] | sg_mask[ey][1];
        unsigned char col = bld_color[layer];
        if (ey == top_ey && h > 8)
            col = C_YELLOW;             /* telhado */
        for (b = 0; b < 4; b++)
            pp[b] = (unsigned char)((pp[b] & ~(0xC0 | mask))
                                    | (col << 6) | mask);
    }
}
#endif

static void draw_building(int layer, int i)
{
    /* i = predio dentro do setor, 0..7 */
    int idx = player_sector * BLD_SECT + i;
    int h = city_h[layer * BLD_LAYER + idx];
    int bx = i * 16 + 1;
    int top = base_y[layer] - h;
    int wy, row;
#ifdef SG6
    sg_building_rows(layer, i, 0, 47);
    return;
#endif
    rect_fast(bx, top, 14, h, bld_color[layer]);
    if (h <= 8) {
        /* ruina: entulho irregular */
        rect_fast(bx + 2, top - 3, 4, 3, bld_color[layer]);
        rect_fast(bx + 9, top - 2, 3, 2, bld_color[layer]);
        return;
    }
    rect_fast(bx, top, 14, 2, C_WIN);           /* telhado */
    if (layer < 2)
        return;                 /* fundo: so a silhueta */
    row = 0;
    for (wy = top + 5; wy < base_y[layer] - 4; wy += 7) {
        if (((i + row + layer) % 3) != 0)
            rect_fast(bx + 3, wy, 2, 2, C_WIN);
        if (((i + row + layer + 1) % 3) != 0)
            rect_fast(bx + 9, wy, 2, 2, C_WIN);
        row++;
    }
}

static void draw_moon(void)
{
#ifndef SG6
    rect_fast(112, 30, 8, 8, C_WIN);
    rect_fast(110, 32, 12, 4, C_WIN);
#endif
}

static void draw_hud(int force);

static void draw_city_hud(int force_hud)
{
    int layer, i;
#ifdef SG6
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, HUD_H, 128, 192 - HUD_H, C_SKY);
#endif
    draw_moon();
    for (layer = 0; layer < NLAYER; layer++) {
        for (i = 0; i < BLD_SECT; i++)
            draw_building(layer, i);
#ifdef SG6
        {
            int ey = base_y[layer] >> 2;
            unsigned char *pp = (unsigned char *)0x8000
                + sg_row_off[ey];
            unsigned char mask = sg_mask[ey][0] | sg_mask[ey][1];
            int b;
            for (b = 0; b < 32; b++)
                pp[b] = (unsigned char)((pp[b] & ~(0xC0 | mask))
                        | (street_color[layer] << 6) | mask);
        }
#else
        rect_fast(0, base_y[layer], 128, 4, street_color[layer]);
#endif
    }
    if (force_hud)
        draw_hud(1);
    else
        hud_alert = -1;         /* alerta depende do setor */
}

static void draw_city(void)
{
    draw_city_hud(1);
}

/* retangulos desenhados das entidades, para apagar redesenhando
 * o ceu e os predios sob eles (desenho incremental) */
#define NRECT 12
static int rect_x[NRECT], rect_y[NRECT], rect_w[NRECT], rect_h[NRECT];
static int n_rect;

static void record_rect(int x, int y, int w, int h)
{
    if (n_rect >= NRECT)
        return;
    rect_x[n_rect] = x;
    rect_y[n_rect] = y;
    rect_w[n_rect] = w;
    rect_h[n_rect] = h;
    n_rect++;
}

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw <= bx) return 0;
    if (bx + bw <= ax) return 0;
    if (ay + ah <= by) return 0;
    if (by + bh <= ay) return 0;
    return 1;
}

static void erase_entities(void)
{
    int r, layer, i;
    for (r = 0; r < n_rect; r++) {
        int x = rect_x[r], y = rect_y[r];
        int w = rect_w[r], h = rect_h[r];
        if (y < HUD_H) {
            h -= HUD_H - y;
            y = HUD_H;
        }
        if (h <= 0)
            continue;
        rect_fast(x, y, w, h, C_SKY);
        {
            /* so os predios sob o retangulo (chamar overlap()
             * para os 32 predios derrubava o fps) */
            int i1 = x / 16;
            int i2 = (x + w - 1) / 16;
            if (i1 < 0) i1 = 0;
            if (i2 >= BLD_SECT) i2 = BLD_SECT - 1;
            for (layer = 0; layer < NLAYER; layer++) {
                if (y + h > base_y[layer] &&
                    y < base_y[layer] + 4)
                    rect_fast(x, base_y[layer], w, 4,
                              street_color[layer]);
                for (i = i1; i <= i2; i++) {
                    int idx = player_sector * BLD_SECT + i;
                    int bh = city_h[layer * BLD_LAYER + idx];
                    if (y + h > base_y[layer] - bh - 3 &&
                        y < base_y[layer])
#ifdef SG6
                        sg_building_rows(layer, i, y >> 2,
                                         (y + h - 1) >> 2);
#else
                        draw_building(layer, i);
#endif
                }
            }
        }
    }
    n_rect = 0;
    draw_moon();
}

static void draw_player(void)
{
    int x = player_x, y = player_y;
    int nose = facing > 0 ? 9 : 0;
    int tail = facing > 0 ? 0 : 10;
    record_rect(x, y, 12, 6);
    rect_fast(x + (facing > 0 ? 0 : 3), y + 2, 9, 3, C_YELLOW);
    rect_fast(x + nose, y + 3, 3, 1, C_YELLOW);     /* nariz */
    rect_fast(x + 4, y, 4, 2, C_RED);               /* cabine */
    rect_fast(x + tail, y, 2, 2, C_RED);            /* leme */
    if (frame_no & 2)
        plot(x + (facing > 0 ? -1 : 12), y + 3, C_RED); /* motor */
}

static int alien_w(int depth) { return 8 + depth * 2; }
static int alien_h(int depth) { return 5 + depth; }

static void draw_alien(int i)
{
    int sx = alien_x[i] & 127;
    int y = alien_y[i];
    int w = alien_w(alien_depth[i]);
    int h = alien_h(alien_depth[i]);
    record_rect(sx, y, w, h);
    rect_fast(sx + w / 2 - 2, y, 5, 2, C_YELLOW);   /* cupula */
    rect_fast(sx, y + 2, w, 2, C_RED);              /* disco */
    rect_fast(sx + 2, y + 4, w - 4, h - 4, C_RED);
    if (frame_no & 4) {
        plot(sx + 1, y + 3, C_YELLOW);
        plot(sx + w - 2, y + 3, C_YELLOW);
    }
    /* ruas da frente passam na frente do suicida */
    {
        int layer, b;
        int b1 = sx / 16;
        int b2 = (sx + w - 1) / 16;
        if (b1 < 0) b1 = 0;
        if (b2 >= BLD_SECT) b2 = BLD_SECT - 1;
        for (layer = alien_depth[i] + 1; layer < NLAYER; layer++)
            for (b = b1; b <= b2; b++) {
                int idx = player_sector * BLD_SECT + b;
                int bh = city_h[layer * BLD_LAYER + idx];
                if (y + h > base_y[layer] - bh &&
                    y < base_y[layer])
#ifdef SG6
                    sg_building_rows(layer, b, y >> 2,
                                     (y + h - 1) >> 2);
#else
                    draw_building(layer, b);
#endif
            }
    }
}

static void draw_entities(void)
{
    int depth, i;
    for (depth = 0; depth < NLAYER; depth++)
        for (i = 0; i < NALIEN; i++)
            if (alien_active[i] && alien_depth[i] == depth &&
                (alien_x[i] >> 7) == player_sector)
                draw_alien(i);
    for (i = 0; i < NBOLT; i++)
        if (bolt_active[i] && bolt_sector[i] == player_sector) {
            record_rect(bolt_x[i], bolt_y[i], 5, 2);
            rect_fast(bolt_x[i], bolt_y[i], 5, 2, C_YELLOW);
        }
    if (expl_timer > 0 && expl_sector == player_sector) {
        int x = expl_x, y = expl_y;
        record_rect(x - 6, y - 6, 13, 13);
        rect_fast(x - 6, y, 13, 2, C_RED);
        rect_fast(x, y - 6, 2, 13, C_RED);
        rect_fast(x - 3, y - 3, 7, 7, C_YELLOW);
        if (expl_timer & 2)
            rect_fast(x - 5, y - 5, 3, 3, C_RED);
    }
    if (invuln_timer <= 0 || (frame_no & 4))
        draw_player();
    else
        record_rect(player_x, player_y, 12, 6);
}

/* alerta: 0 nenhum, 1 neste setor, 2 esquerda, 3 direita;
 * distancia em setores no digito baixo */
static int alert_code(void)
{
    int i, best = 99, code = 0;
    for (i = 0; i < NALIEN; i++) {
        int diff;
        if (!alien_active[i])
            continue;
        diff = (alien_x[i] >> 7) - player_sector;
        if (diff == 0)
            return 10;
        if (diff == 1 || diff == -3) {
            if (1 < best) { best = 1; code = 30 + 1; }
        } else if (diff == -1 || diff == 3) {
            if (1 < best) { best = 1; code = 20 + 1; }
        } else {
            if (2 < best) { best = 2; code = 20 + 2; }
        }
    }
    return code;
}

static void draw_hud(int force)
{
    int i, alert;
#ifdef SG6
    /* placar em letras de bloco: pontos | vidas | cidade | onda,
     * seta de alerta em blocos na fileira 5 (A/S global) */
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 64);
        hud_score = hud_lives = hud_level = hud_integ = -1;
        hud_alert = -1;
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
                sg_plot_el(22 + i * 2, ey,
                           i < lives ? C_YELLOW : C_SKY);
    }
    if (integrity != hud_integ) {
        hud_integ = integrity;
        sg_num_el(36, 0, integrity, 3, C_GREEN);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        sg_num_el(56, 0, level_no, 2, C_YELLOW);
    }
    alert = alert_code();
    if (alert != hud_alert) {
        hud_alert = alert;
        for (i = 0; i < 64; i++)
            sg_plot_el(i, 5, C_SKY);
        if (alert == 10) {
            for (i = 28; i < 36; i++)
                sg_plot_el(i, 5, C_RED);
        } else if (alert >= 20) {
            int ax = alert >= 30 ? 60 : 1;
            for (i = 0; i < 3; i++)
                sg_plot_el(ax + i, 5, C_RED);
        }
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_SKY);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
        draw_text(2, 2, "PONTOS", C_GREEN, 1);
        draw_text(62, 2, "VIDAS", C_GREEN, 1);
        draw_text(2, 11, "CIDADE", C_GREEN, 1);
        draw_text(48, 11, "ONDA", C_GREEN, 1);
        hud_score = hud_lives = hud_level = hud_integ = -1;
        hud_alert = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 2, 24, 5, C_SKY);
        draw_num(30, 2, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(86, 1, 42, 7, C_SKY);
        for (i = 0; i < lives && i < 6; i++) {
            rect_fast(86 + i * 7, 3, 6, 2, C_YELLOW);
            rect_fast(88 + i * 7, 1, 3, 2, C_RED);
        }
    }
    if (integrity != hud_integ) {
        hud_integ = integrity;
        rect_fast(30, 11, 16, 5, C_SKY);
        draw_num(30, 11, integrity, 3, C_YELLOW);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(68, 11, 12, 5, C_SKY);
        draw_num(68, 11, level_no, 2, C_YELLOW);
    }
    alert = alert_code();
    if (alert != hud_alert) {
        hud_alert = alert;
        rect_fast(84, 11, 44, 5, C_SKY);
        if (alert == 10)
            draw_text(88, 11, "ALVO AQUI", C_RED, 1);
        else if (alert >= 30) {
            draw_text(88, 11, "ALVO DIR", C_RED, 1);
            draw_num(122, 11, alert - 30, 1, C_RED);
        } else if (alert >= 20) {
            draw_text(88, 11, "ALVO ESQ", C_RED, 1);
            draw_num(122, 11, alert - 20, 1, C_RED);
        }
    }
#endif
}

/* ---------------- logica ----------------------------------- */
static void start_explosion(int sx, int y, int sector)
{
    expl_x = sx;
    expl_y = y;
    expl_sector = sector;
    expl_timer = 18;
}

static void damage_building(int layer, int idx, int destroy)
{
    int h = city_h[layer * BLD_LAYER + idx];
    if (destroy) {
        if (h > 8)
            buildings_down++;
        city_h[layer * BLD_LAYER + idx] = 6;
    } else {
        int nh = h / 2;
        if (nh < 6)
            nh = 6;
        if (h > 8 && nh <= 8)
            buildings_down++;
        city_h[layer * BLD_LAYER + idx] = (unsigned char)nh;
    }
    integrity = (NLAYER * BLD_LAYER - buildings_down) * 100
        / (NLAYER * BLD_LAYER);
    update_rank();
}

static void alien_suicide(int i)
{
    int sector = alien_x[i] >> 7;
    int sx = alien_x[i] & 127;
    int layer = alien_depth[i];
    int idx = sector * BLD_SECT +
              (sx + alien_w(layer) / 2) / 16;
    int left, right;
    if (idx >= sector * BLD_SECT + BLD_SECT)
        idx = sector * BLD_SECT + BLD_SECT - 1;
    alien_active[i] = 0;
    start_explosion(sx + alien_w(layer) / 2,
                    base_y[layer] - 6, sector);
    /* a serie de explosoes: predio da rua cai, vizinhos sofrem */
    damage_building(layer, idx, 1);
    left = idx - 1;
    if (left < 0) left = BLD_LAYER - 1;
    right = idx + 1;
    if (right >= BLD_LAYER) right = 0;
    damage_building(layer, left, 0);
    damage_building(layer, right, 0);
    sfx_start(3);
    if (sector == player_sector) {
        int b;
        for (b = 0; b < BLD_SECT; b++)
            if (sector * BLD_SECT + b == idx ||
                sector * BLD_SECT + b == left ||
                sector * BLD_SECT + b == right)
                draw_building(layer, b);
    }
    if (integrity <= 50)
        city_fallen = 1;
}

static void spawn_alien(void)
{
    int i;
    for (i = 0; i < NALIEN; i++)
        if (!alien_active[i])
            break;
    if (i >= NALIEN)
        return;
    alien_active[i] = 1;
    alien_y[i] = HUD_H + 4;
    alien_timer[i] = 0;
    alien_sway[i] = rnd(2) ? 1 : -1;
    if (aliens_spawned == 0) {
        /* primeiro suicida no setor do jogador, para aprender */
        alien_x[i] = player_sector * 128 + 92;
        alien_depth[i] = 2;
    } else {
        alien_x[i] = rnd(512);
        alien_depth[i] = rnd(NLAYER);
    }
    aliens_spawned++;
}

static int alien_period(void)
{
    int p = 6 - difficulty - (level_no - 1) / 2;
    if (p < 2)
        p = 2;
    return p;
}

static void update_aliens(void)
{
    int i;
    aliens_active = 0;
    for (i = 0; i < NALIEN; i++) {
        if (!alien_active[i])
            continue;
        aliens_active++;
        alien_timer[i]++;
        if (alien_timer[i] >= alien_period()) {
            alien_timer[i] = 0;
            alien_y[i]++;
        }
        if ((frame_no % 24) == (i * 6)) {
            alien_x[i] += alien_sway[i];
            if (alien_x[i] < 0)
                alien_x[i] += 512;
            if (alien_x[i] >= 512)
                alien_x[i] -= 512;
            if (rnd(4) == 0)
                alien_sway[i] = -alien_sway[i];
        }
        if (alien_y[i] + alien_h(alien_depth[i]) >=
            base_y[alien_depth[i]]) {
            alien_suicide(i);
            aliens_active--;
        }
    }
}

static void fire_bolt(void)
{
    int i;
    for (i = 0; i < NBOLT; i++)
        if (!bolt_active[i])
            break;
    if (i >= NBOLT)
        return;
    bolt_active[i] = 1;
    bolt_sector[i] = player_sector;
    bolt_vx[i] = facing * 6;
    bolt_x[i] = facing > 0 ? player_x + 12 : player_x - 5;
    bolt_y[i] = player_y + 3;
    shots_fired++;
    fire_cooldown = 8;
    sfx_start(1);
}

static void update_bolts(void)
{
    int i, a;
    for (i = 0; i < NBOLT; i++) {
        if (!bolt_active[i])
            continue;
        bolt_x[i] += bolt_vx[i];
        if (bolt_x[i] < -5 || bolt_x[i] > 128) {
            bolt_active[i] = 0;
            continue;
        }
        /* alienigena antes do predio: na rua da frente ele esta
         * na frente dos predios */
        for (a = 0; a < NALIEN; a++) {
            if (!alien_active[a])
                continue;
            if ((alien_x[a] >> 7) != bolt_sector[i])
                continue;
            if (overlap(bolt_x[i], bolt_y[i], 5, 2,
                        alien_x[a] & 127, alien_y[a],
                        alien_w(alien_depth[a]),
                        alien_h(alien_depth[a]))) {
                bolt_active[i] = 0;
                alien_active[a] = 0;
                kills++;
                shots_hit++;
                add_score(250 - alien_depth[a] * 50);
                update_rank();
                start_explosion((alien_x[a] & 127) +
                                alien_w(alien_depth[a]) / 2,
                                alien_y[a] + 3, bolt_sector[i]);
                sfx_start(2);
                break;
            }
        }
        if (!bolt_active[i])
            continue;
        /* predio da rua da frente barra o laser */
        if (bolt_x[i] >= 0 && bolt_x[i] < 128) {
            int b = bolt_x[i] / 16;
            int idx = bolt_sector[i] * BLD_SECT + b;
            int top = base_y[3] - city_h[3 * BLD_LAYER + idx];
            if (bolt_x[i] + 5 > b * 16 + 1 &&
                bolt_x[i] < b * 16 + 15 &&
                bolt_y[i] + 1 > top && bolt_y[i] < base_y[3]) {
                bolt_active[i] = 0;
                bolts_blocked++;
                start_explosion(bolt_x[i] + 2, bolt_y[i],
                                bolt_sector[i]);
            }
        }
    }
}

static void update_player(int input)
{
    if (input & MOVE_RIGHT) {
        facing = 1;
        if ((frame_no & 3) == 0 && player_vx < 3)
            player_vx++;
        if (player_vx < 1)
            player_vx = 1;
    } else if (input & MOVE_LEFT) {
        facing = -1;
        if ((frame_no & 3) == 0 && player_vx > -3)
            player_vx--;
        if (player_vx > -1)
            player_vx = -1;
    } else {
        if ((frame_no & 3) == 0) {
            if (player_vx > 0) player_vx--;
            if (player_vx < 0) player_vx++;
        }
    }
    player_x += player_vx;
    if (player_x > 116) {
        player_sector = (player_sector + 1) & 3;
        player_x = 0;
        n_rect = 0;
        draw_city_hud(0);
    } else if (player_x < 0) {
        player_sector = (player_sector + 3) & 3;
        player_x = 116;
        n_rect = 0;
        draw_city_hud(0);
    }
    if (input & MOVE_UP)
        player_y -= 2;
    if (input & MOVE_DOWN)
        player_y += 2;
    if (player_y < HUD_H + 4)
        player_y = HUD_H + 4;
    if (player_y > 168)
        player_y = 168;
}

/* 0 nada, 1 morreu */
static int check_player_hit(void)
{
    int i;
    if (invuln_timer > 0)
        return 0;
    for (i = 0; i < NALIEN; i++) {
        if (!alien_active[i])
            continue;
        if ((alien_x[i] >> 7) != player_sector)
            continue;
        if (overlap(player_x + 2, player_y + 1, 8, 4,
                    alien_x[i] & 127, alien_y[i],
                    alien_w(alien_depth[i]),
                    alien_h(alien_depth[i]))) {
            alien_active[i] = 0;
            kills++;
            return 1;
        }
    }
    return 0;
}

static void repair_city(void)
{
    int layer, i, fixed = 0;
    for (layer = 0; layer < NLAYER && fixed < 4; layer++)
        for (i = 0; i < BLD_LAYER && fixed < 4; i++)
            if (city_h[layer * BLD_LAYER + i] <= 8) {
                city_h[layer * BLD_LAYER + i] =
                    (unsigned char)(base_h[layer] / 2);
                buildings_down--;
                fixed++;
            }
    integrity = (NLAYER * BLD_LAYER - buildings_down) * 100
        / (NLAYER * BLD_LAYER);
    update_rank();
}

static void message_box(const char *line1, const char *line2)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000 + 320, 0, 192);
    sg_text_el(14, 31, line1, C_YELLOW, 1);
    sg_text_el(14, 37, line2, C_GREEN, 1);
#else
    rect_fast(14, 76, 100, 34, C_GREEN);
    rect_fast(16, 78, 96, 30, C_SKY);
    draw_text_c(84, line1, C_YELLOW, 1);
    draw_text_c(94, line2, C_GREEN, 1);
#endif
}

static void play_game(void)
{
    int i;
    score = 0;
    lives = 3;
    level_no = 1;
    kills = 0;
    deaths_count = 0;
    waves_cleared = 0;
    shots_fired = 0;
    shots_hit = 0;
    bolts_blocked = 0;
    city_fallen = 0;
    next_extra = 5000;
    rng_state = (int)ticks | 1;
    game_state = 1;
    setup_city();
    update_rank();
    player_sector = 0;
    player_x = 40;
    player_y = 44;
    player_vx = 0;
    facing = 1;
    invuln_timer = 0;
    expl_timer = 0;
    for (i = 0; i < NALIEN; i++)
        alien_active[i] = 0;
    for (i = 0; i < NBOLT; i++)
        bolt_active[i] = 0;
    aliens_spawned = 0;
    aliens_active = 0;
    wave_quota = 6 + level_no * 2 + difficulty * 2;
    spawn_timer = 20;
    n_rect = 0;
    draw_city();
    draw_entities();

    while (lives > 0 && !city_fallen) {
        int input, dt, step, died = 0;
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
            update_player(input);
            if (fire_cooldown > 0)
                fire_cooldown--;
            if ((input & MOVE_FIRE) && fire_cooldown <= 0)
                fire_bolt();
            update_bolts();
            update_aliens();
            if (expl_timer > 0)
                expl_timer--;
            if (invuln_timer > 0)
                invuln_timer--;
            /* onda: cota de suicidas, alguns de cada vez */
            if (aliens_spawned < wave_quota) {
                int max_on = difficulty + 1 + level_no / 3;
                if (max_on > NALIEN)
                    max_on = NALIEN;
                if (spawn_timer > 0)
                    spawn_timer--;
                if (spawn_timer <= 0 && aliens_active < max_on) {
                    spawn_alien();
                    spawn_timer = 150 - difficulty * 30
                                  - level_no * 5;
                    if (spawn_timer < 45)
                        spawn_timer = 45;
                }
            }
            if (check_player_hit()) {
                died = 1;
                break;
            }
            if (city_fallen)
                break;
        }
        draw_entities();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();

        if (died) {
            int f;
            lives--;
            deaths_count++;
            start_explosion(player_x + 6, player_y + 3,
                            player_sector);
            sfx_start(5);
            for (f = 0; f < 45; f++) {
                erase_entities();
                if (expl_timer > 0)
                    expl_timer--;
                draw_entities();
                draw_hud(0);
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            if (lives <= 0)
                break;
            player_x = 58;
            player_y = 44;
            player_vx = 0;
            invuln_timer = 90;
            n_rect = 0;
            draw_city();
            continue;
        }
        if (aliens_spawned >= wave_quota && aliens_active == 0 &&
            !city_fallen) {
            int f;
            waves_cleared++;
            add_score(integrity * 5);
            repair_city();
            sfx_start(6);
            message_box("ONDA LIMPA", "CIDADE REPARADA");
            for (f = 0; f < 60; f++) {
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            level_no++;
            aliens_spawned = 0;
            wave_quota = 6 + level_no * 2 + difficulty * 2;
            spawn_timer = 60;
            n_rect = 0;
            draw_city();
            continue;
        }
    }
    game_state = 2;
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title(void)
{
    int i;
    game_state = 0;
    score = 0;
    lives = 3;
    level_no = 1;
    integrity = 100;
    buildings_down = 0;
    kills = 0;
    update_rank();
    setup_city();
    player_sector = 0;
    player_x = 24;
    player_y = 100;
    facing = 1;
    for (i = 0; i < NALIEN; i++)
        alien_active[i] = 0;
    for (i = 0; i < NBOLT; i++)
        bolt_active[i] = 0;
    expl_timer = 0;
    invuln_timer = 0;
    n_rect = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el(10, 0, "CITY", C_YELLOW, 2);
    sg_text_el(2, 11, "PATROL", C_YELLOW, 2);
    sg_text_el_c(8, 22, "DEFENDA A CIDADE", C_GREEN);
    player_y = 112;
    draw_player();
    rect_fast(84, 114, 14, 3, C_RED);   /* suicida de vitrine */
    rect_fast(88, 112, 6, 2, C_YELLOW);
    n_rect = 0;
    sg_text_el(2, 32, "NIVEL", C_GREEN, 1);
    sg_text_el(24, 32, diff_name[difficulty - 1], C_YELLOW, 1);
    sg_text_el_c(5, 38, "O P NIVEL M FOGO", C_GREEN);
    sg_text_el_c(2, 43, "MARCELO COELHO SILVA", C_YELLOW);
#else
    draw_city();
    draw_player();
    /* suicida de vitrine descendo atras dos predios */
    alien_active[0] = 1;
    alien_x[0] = 92;
    alien_y[0] = 66;
    alien_depth[0] = 1;
    draw_alien(0);
    alien_active[0] = 0;
    n_rect = 0;
    rect_fast(8, 34, 112, 58, C_GREEN);
    rect_fast(10, 36, 108, 54, C_SKY);
    draw_text_c(40, "CITY PATROL", C_RED, 2);
    draw_text_c(38, "CITY PATROL", C_YELLOW, 2);
    draw_text_c(54, "MC-1000", C_YELLOW, 1);
    draw_text_c(64, "DEFENDA A CIDADE", C_GREEN, 1);
    draw_text(24, 74, "NIVEL", C_GREEN, 1);
    draw_text(52, 74, diff_name[difficulty - 1], C_YELLOW, 1);
    rect_fast(0, 160, 128, 32, C_SKY);
    draw_text_c(160, "O P LADOS Q SOBE A DESCE", C_GREEN, 1);
    draw_text_c(169, "M LASER - O P NO TITULO: NIVEL", C_GREEN, 1);
    draw_text_c(180, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
#endif
}

static void draw_difficulty(void)
{
#ifdef SG6
    int ex, ey;
    for (ey = 32; ey < 37; ey++)
        for (ex = 24; ex < 64; ex++)
            sg_plot_el(ex, ey, C_SKY);
    sg_text_el(24, 32, diff_name[difficulty - 1], C_YELLOW, 1);
#else
    rect_fast(52, 74, 44, 5, C_SKY);
    draw_text(52, 74, diff_name[difficulty - 1], C_YELLOW, 1);
#endif
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    draw_title();
    for (;;) {
        input = read_input();
        if ((input & MOVE_RIGHT) && !(prev & MOVE_RIGHT)) {
            difficulty++;
            if (difficulty > 3)
                difficulty = 1;
            draw_difficulty();
        }
        if ((input & MOVE_LEFT) && !(prev & MOVE_LEFT)) {
            difficulty--;
            if (difficulty < 1)
                difficulty = 3;
            draw_difficulty();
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
                sg_text_el_c(5, 38, "O P NIVEL M FOGO", c);
            }
#else
            rect_fast(8, 126, 112, 9, C_SKY);
            if ((frame_no >> 4) & 1)
                draw_text_c(128, "M TECLADO - FOGO JOYSTICK",
                            C_YELLOW, 1);
#endif
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    update_rank();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
    if (city_fallen)
        sg_text_el(6, 2, "CIDADE", C_RED, 2);
    else
        sg_text_el(9, 2, "FIM DE", C_YELLOW, 2);
    sg_text_el(17, 13, city_fallen ? "CAIU" : "JOGO",
               city_fallen ? C_RED : C_YELLOW, 2);
    sg_text_el(8, 25, "PONTOS", C_GREEN, 1);
    sg_num_el(36, 25, score, 5, C_YELLOW);
    sg_text_el(8, 30, "ABATES", C_GREEN, 1);
    sg_num_el(36, 30, kills, 3, C_YELLOW);
    sg_text_el(8, 35, "CIDADE", C_GREEN, 1);
    sg_num_el(36, 35, integrity, 3, C_YELLOW);
    sg_text_el(8, 40, rank_name[rank_no], C_YELLOW, 1);
    sg_text_el(8, 45, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(12, 48, 104, 92, C_GREEN);
    rect_fast(14, 50, 100, 88, C_SKY);
    if (city_fallen) {
        draw_text_c(56, "A CIDADE CAIU", C_RED, 2);
    } else {
        draw_text_c(58, "FIM DE JOGO", C_RED, 2);
        draw_text_c(56, "FIM DE JOGO", C_YELLOW, 2);
    }
    draw_text(24, 78, "PONTOS", C_GREEN, 1);
    draw_num(56, 78, score, 5, C_YELLOW);
    draw_text(24, 88, "ABATES", C_GREEN, 1);
    draw_num(56, 88, kills, 3, C_YELLOW);
    draw_text(24, 98, "CIDADE", C_GREEN, 1);
    draw_num(56, 98, integrity, 3, C_YELLOW);
    draw_text(24, 108, "PATENTE", C_GREEN, 1);
    draw_text(60, 108, rank_name[rank_no], C_YELLOW, 1);
    if (score >= hi_score && score > 0)
        draw_text_c(120, "NOVO RECORDE!", C_RED, 1);
    draw_text_c(130, "FOGO VOLTA", C_GREEN, 1);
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
    difficulty = 1;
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
