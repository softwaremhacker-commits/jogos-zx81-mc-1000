/*
 * GULPMAN MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir das descricoes publicas do jogo da Campbell Systems:
 * no ZX81 ele saiu como Gulp 2 / Gulp II (1982, 16K); a versao
 * Spectrum/TS2068 chama-se Gulpman e o anuncio da epoca diz que
 * e o Gulp II "plus colour and sound". Regras confirmadas no
 * manual publico e nas resenhas da epoca: 15 labirintos (pomares)
 * selecionaveis, 4 Wormoids perseguindo o homenzinho, macas de
 * 10 pontos espalhadas pelos corredores, 9 vidas, SEM pilulas de
 * energia - a defesa e uma pistola laser de carga limitada que,
 * na linha de tiro (quatro direcoes, ate a parede), manda o
 * Wormoid de volta ao seu canto; limpar todas as macas rende
 * lasers de bonus e um novo pomar cheio; a cada 1000 pontos os
 * Wormoids andam um pouco mais rapido; opcoes de labirinto e de
 * tempo (velocidade) antes de jogar. Nenhuma ROM foi baixada e
 * nenhum codigo, desenho, som ou labirinto do original foi
 * copiado: os 15 labirintos, os desenhos e os sons sao originais,
 * feitos para o MC-1000.
 * Sequencia 08 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Parametros desta conversao (a descricao publica nao da os
 * numeros): laser comeca com 24 cargas e ganha +8 ao limpar o
 * labirinto; o jogador anda quadrado a quadrado segurando a
 * tecla (como no original), um pouco mais rapido que os
 * Wormoids; Wormoid atingido fica atordoado um instante no
 * canto; ao perder uma vida as macas ja comidas continuam
 * comidas e todos voltam aos cantos/partida.
 *
 * Motor no padrao provado das sequencias 01-07:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada na
 *    partida, placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da ROM
 *    NAO encadeada; tick proprio de 368 Hz, matriz lida direto
 *    pelo AY-3-8910 (reg7 reescrito a cada varredura), desenho
 *    incremental (so a celula que muda e as entidades, que
 *    apagam repintando a celula sob elas). Labirinto de 14x12
 *    celulas de 8x12 em (8,36), alinhado as celulas do SG6.
 *  - Tres variantes do mesmo fonte:
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/
 *    azul/vermelho) - pomar verde, paredes azuis, macas
 *    vermelhas, homenzinho amarelo, Wormoids vermelhos de
 *    cara amarrada (sorriem so quando pegam voce, diz o manual).
 *    fiel monocromatica RG6/HGR (-DMONO): 256x192, porta
 *    0x80 = 0x9E (CSS=1: branco/preto), preto sobre branco como
 *    no ZX81; as coordenadas logicas continuam 128x192 e cada
 *    pixel logico ocupa 2 px RG6.
 *    blocos SG6 (-DSG6): semigrafico 6, 64x48 elementos, porta
 *    0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1, CSS=0), 512 bytes de
 *    VRAM, uma cor por celula de 2x3 elementos. No MC-1000 de
 *    fabrica o A/S e global na porta $80: a tela inteira e texto,
 *    SG4 ou SG6, sem misturar texto com blocos, entao placar e
 *    mensagens vao em letras de bloco. O EMU1000 nao renderiza
 *    SG6, entao a variante e conferida em harness proprio
 *    (tests/smoke_z80.py decodifica o SG6 pelo datasheet do
 *    MC6847), sem teste em hardware real.
 *  - Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick; M/espaco = teclado (O/P lados, Q sobe,
 *    A desce; M/espaco atira o laser). Nao misture no meio do
 *    jogo. No titulo, O/P escolhem o labirinto (1-15) e Q/A o
 *    tempo (1-9).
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
#define C_BLACK  4              /* elemento apagado */
#define C_BG     4
#define C_WALL   0              /* cerca verde */
#define C_APPLE  3              /* maca vermelha */
#define C_PLAYER 1              /* amarelo */
#define C_WORM   2              /* azul sobre o preto */
#define C_MOUTH  3
#define C_TEXT   0
#define C_ACCENT 1
#define C_DETAIL 4
#elif !defined(MONO)
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     0              /* pomar verde */
#define C_WALL   2              /* parede azul */
#define C_APPLE  3
#define C_PLAYER 1
#define C_WORM   3
#define C_MOUTH  1
#define C_TEXT   1
#define C_ACCENT 3
#define C_DETAIL 0
#else
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define C_GREEN  0
#define C_YELLOW 0
#define C_BLUE   0
#define C_RED    0
#define C_BG     1
#define C_WALL   0
#define C_APPLE  0
#define C_PLAYER 0
#define C_WORM   0
#define C_MOUTH  1
#define C_TEXT   0
#define C_ACCENT 0
#define C_DETAIL 1
#endif

#define HUD_H    24
#define COLS     14
#define ROWS     12
#define CELL_W   8
#define CELL_H   12
#define GRID_X   8
#define GRID_Y   36
#define NWORM    4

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
    {'P', {6,5,6,4,4}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'V', {5,5,5,5,2}}, {'W', {5,5,7,7,5}}, {'Y', {5,5,2,2,2}}, {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}}, {'U', {5,5,5,5,7}},
    {'B', {6,5,6,5,6}}, {'J', {7,1,1,5,2}},
    {'Q', {2,5,5,6,3}}, {'X', {5,5,2,5,5}},
    {'Z', {7,1,2,4,7}}, {'K', {5,6,4,6,5}},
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
    int n = 0;
    while (s[n])
        n++;
    return n * 4 * scale - scale;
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

static void sg_num_el_c(int ex, int ey, unsigned int value,
                        int digits, unsigned char c)
{
    char buf[6];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    sg_text_el_c(ex, ey, buf, c);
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
static int sfx_kind; /* tipos definidos nos efeitos abaixo */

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
 * 1 maca comida, 2 morte, 3 labirinto limpo, 4 wormoid
 * atingido, 5 fim de jogo, 6 tiro de laser */

static void sfx_start(int kind)
{
    static const unsigned char len[7] = { 0, 4, 40, 60, 16, 70, 8 };
    sfx_kind = kind;
    sfx_frames = len[kind];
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
        ay_tone(0, 110, 9);                     /* blip da maca */
    } else if (sfx_kind == 2) {
        ay_tone(0, 90 + (40 - sfx_frames) * 7, 12);
        ay_noise(10, 6);
    } else if (sfx_kind == 3) {
        ay_tone(0, 255 - ((60 - sfx_frames) / 12) * 40, 11);
    } else if (sfx_kind == 4) {
        ay_tone(0, 80 + (16 - sfx_frames) * 16, 12);
        ay_noise(8, 7);
    } else if (sfx_kind == 5) {
        ay_tone(0, 120 + (70 - sfx_frames) * 4, 11);
        ay_noise(12, 5);
    } else {
        ay_tone(0, 60 + (8 - sfx_frames) * 45, 11);
        ay_noise(20, 4);
    }
}

#ifndef SG6
#ifdef MONO
static const unsigned char pat_wall[24] = {
    0x00,0x00,0x3C,0x3C,0x00,0x00,
    0x0C,0xC0,0x00,0x00,0xC3,0x0C,
    0x00,0x00,0x3C,0x3C,0x00,0x00,
    0x0C,0xC0,0x00,0x00,0xC3,0x0C,
};
static const unsigned char pat_apple[24] = {
    0xFF,0xFF,0xFC,0xFF,0xF3,0xFF,
    0xF0,0x3F,0xC0,0x0F,0x03,0x03,
    0x00,0x03,0x00,0x03,0xC0,0x0F,
    0xF0,0x3F,0xFF,0xFF,0xFF,0xFF,
};
static const unsigned char pat_empty[24] = {
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
};
static const unsigned char pat_player0[24] = {
    0xFC,0x3F,0xFC,0x3F,0xF0,0x0F,
    0xCC,0x33,0x3C,0x3C,0xFC,0x3F,
    0xF3,0xCF,0xCF,0xF3,0xCF,0xF3,
    0x3F,0xFC,0xFF,0xFF,0xFF,0xFF,
};
static const unsigned char pat_player1[24] = {
    0xFC,0x3F,0xFC,0x3F,0xF0,0x0F,
    0xCC,0x33,0x3C,0x3C,0xFC,0x3F,
    0xF3,0xCF,0xFC,0x3F,0xF3,0xCF,
    0xCF,0xF3,0xFF,0xFF,0xFF,0xFF,
};
static const unsigned char pat_worm0[24] = {
    0xF0,0x0F,0x00,0x00,0x3C,0x3C,
    0x3C,0x3C,0x00,0x00,0x03,0xC0,
    0x0C,0x30,0x0C,0x30,0x00,0x00,
    0xC0,0x03,0xF3,0xCF,0xFF,0xFF,
};
static const unsigned char pat_worm1[24] = {
    0xF0,0x0F,0x00,0x00,0x3C,0x3C,
    0x3C,0x3C,0x00,0x00,0x03,0xC0,
    0x0C,0x30,0x0C,0x30,0x00,0x00,
    0xC0,0x03,0xFC,0x3F,0xFF,0xFF,
};
static const unsigned char pat_smile[24] = {
    0xF0,0x0F,0x00,0x00,0x3C,0x3C,
    0x3C,0x3C,0x00,0x00,0x0C,0x30,
    0x0C,0x30,0x03,0xC0,0x00,0x00,
    0xC0,0x03,0xF3,0xCF,0xFF,0xFF,
};
#else
static const unsigned char pat_wall[24] = {
    0xAA,0xAA,0x8A,0x28,0xAA,0xAA,
    0xA2,0x2A,0xAA,0xAA,0x28,0xA2,
    0xAA,0xAA,0x8A,0x28,0xAA,0xAA,
    0xA2,0x2A,0xAA,0xAA,0x28,0xA2,
};
static const unsigned char pat_apple[24] = {
    0x00,0x00,0x01,0x00,0x04,0x00,
    0x0F,0xC0,0x3F,0xF0,0xFC,0xFC,
    0xFF,0xFC,0xFF,0xFC,0x3F,0xF0,
    0x0F,0xC0,0x00,0x00,0x00,0x00,
};
static const unsigned char pat_empty[24] = {
    0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,
};
static const unsigned char pat_player0[24] = {
    0x01,0x40,0x01,0x40,0x05,0x50,
    0x11,0x44,0x41,0x41,0x01,0x40,
    0x04,0x10,0x10,0x04,0x10,0x04,
    0x40,0x01,0x00,0x00,0x00,0x00,
};
static const unsigned char pat_player1[24] = {
    0x01,0x40,0x01,0x40,0x05,0x50,
    0x11,0x44,0x41,0x41,0x01,0x40,
    0x04,0x10,0x01,0x40,0x04,0x10,
    0x10,0x04,0x00,0x00,0x00,0x00,
};
static const unsigned char pat_worm0[24] = {
    0x3F,0xFC,0xFF,0xFF,0xD7,0xD7,
    0xD7,0xD7,0xFF,0xFF,0xFD,0x7F,
    0xF7,0xDF,0xF7,0xDF,0xFF,0xFF,
    0x3F,0xFC,0x0C,0x30,0x00,0x00,
};
static const unsigned char pat_worm1[24] = {
    0x3F,0xFC,0xFF,0xFF,0xD7,0xD7,
    0xD7,0xD7,0xFF,0xFF,0xFD,0x7F,
    0xF7,0xDF,0xF7,0xDF,0xFF,0xFF,
    0x3F,0xFC,0x03,0xC0,0x00,0x00,
};
static const unsigned char pat_smile[24] = {
    0x3F,0xFC,0xFF,0xFF,0xD7,0xD7,
    0xD7,0xD7,0xFF,0xFF,0xF7,0xDF,
    0xF7,0xDF,0xFD,0x7F,0xFF,0xFF,
    0x3F,0xFC,0x0C,0x30,0x00,0x00,
};
#endif

static void blit_cell(int cx, int cy, const unsigned char *pat)
{
    unsigned char *p = (unsigned char *)0x8000
        + (GRID_Y + cy * CELL_H) * 32 + 2 + cx * 2;
    int i;
    for (i = 0; i < CELL_H; i++) {
        p[0] = pat[0];
        p[1] = pat[1];
        p += 32;
        pat += 2;
    }
}
#else
/* SG6: cada celula sao 2 celulas de caractere (4x3 elementos).
 * Byte: cor<<6 | pares de elementos (cima/meio/baixo). */
static const unsigned char pat_sg_wall[2] = { 0x3F, 0x3F };
static const unsigned char pat_sg_apple[2] = { 0xDD, 0xCE };
static const unsigned char pat_sg_empty[2] = { 0x00, 0x00 };
static const unsigned char pat_sg_player[2] = { 0x5E, 0x6D };
static const unsigned char pat_sg_worm[2] = { 0xBB, 0xB7 };
static const unsigned char pat_sg_smile[2] = { 0xBD, 0xBE };

static void blit_cell_sg(int cx, int cy, const unsigned char *pat)
{
    unsigned char *p = (unsigned char *)0x8000
        + (3 + cy) * 32 + 2 + cx * 2;
    p[0] = pat[0];
    p[1] = pat[1];
}
#endif

/* 15 labirintos originais desta conversao (14x12):
 * '#' parede, '.' corredor com maca (menos partida e
 * os quatro cantos dos Wormoids). Todos conexos. */
static const char *const mazes[15] = {
    "##############" "#......#.#...#" "#..#......#..#" "##...#..##..##" "#..........#.#" "#.#......#...#" "#..#...###.#.#" "#....#..#....#" "#.#.#...#...##" "#....#..####.#" "#............#" "##############",
    "##############" "#...#....##..#" "#......#.#...#" "#.#.....##..##" "#......#..#..#" "#..##.#..#..##" "##..#.......##" "##..##......##" "#.........#..#" "#............#" "#...#...#.#..#" "##############",
    "##############" "#.#...##.....#" "#.......#....#" "#......#...#.#" "#.......##...#" "#.#.....##.#.#" "#..........###" "###.......####" "##...#.#.....#" "#####......#.#" "#............#" "##############",
    "##############" "#............#" "#.#..........#" "#..#.#.#.#...#" "#.#..........#" "#..##..#....##" "#....#.#.##..#" "#............#" "#.##.........#" "#.#.#.....####" "#....#.......#" "##############",
    "##############" "#..#.....#.#.#" "#...#......#.#" "#.........#..#" "#.....#...#..#" "#......##....#" "#.###........#" "##.#.....#...#" "##.......#...#" "#..#......#..#" "#..#.....#...#" "##############",
    "##############" "#.#...##.#...#" "#.##..#...#..#" "#.....##.#...#" "#......#...#.#" "#............#" "#....#.....#.#" "##..#.......##" "##........#.##" "#..#.#.......#" "#.#..........#" "##############",
    "##############" "#...#........#" "#.#....#...#.#" "###...#....###" "###.#.......##" "#..##.##.....#" "#....##.#..#.#" "#........#..##" "###.....#.#..#" "#....#.....#.#" "#...#...#....#" "##############",
    "##############" "#.......#....#" "#....#....#..#" "#........#...#" "##.....#.#...#" "##..#........#" "#....#..###..#" "#.#.#....#..##" "#........#.#.#" "#...#..##....#" "#.........##.#" "##############",
    "##############" "#.#.#.....#..#" "#......#.....#" "###..###.#..##" "#.#..#.#.....#" "#.##.....#...#" "#......##..#.#" "#............#" "#.#...##.....#" "#.#.....##...#" "#.#........#.#" "##############",
    "##############" "#........##..#" "#...........##" "#..##.......##" "#.###..#..#..#" "#....#.#.#...#" "#...#.....#..#" "#..##.......##" "#....#......##" "#......##..###" "#.......#....#" "##############",
    "##############" "#......#.....#" "#.#...#...#..#" "##...........#" "#.....#......#" "#.#......#.#.#" "#.#..#.......#" "#..#.........#" "#.........#..#" "#............#" "#.........#..#" "##############",
    "##############" "#..#.......#.#" "#......#.#...#" "##...........#" "#......#.....#" "##.#.#.#..#.##" "#......#....##" "#.......#....#" "#.........##.#" "#......#...###" "#.#.#........#" "##############",
    "##############" "#....#.##....#" "##........#..#" "#.....#...#..#" "#...#...#..#.#" "#.#..........#" "#.#..#....#..#" "#.#..#.......#" "##...#..#..#.#" "#.#.#...#..#.#" "#.........#..#" "##############",
    "##############" "#....##......#" "#..##.#.....##" "#.......#.#.##" "#....#..##...#" "#.#...##..##.#" "#........#...#" "#...##.......#" "#.#....#.#...#" "#...##..#...##" "#........##..#" "##############",
    "##############" "#..#.#...###.#" "#..#.........#" "##.#.........#" "#...##..##.#.#" "##.##..#...#.#" "#............#" "#..#......##.#" "#.#.........##" "#......#.....#" "#.#.....#....#" "##############",
};

/* ---------------- estado exposto (smoke test le pelo .map) -- */
int player_cx, player_cy;       /* homenzinho, celula do labirinto */
int player_dir;                 /* 0 dir, 1 esq, 2 baixo, 3 cima */
int level_no;                   /* labirinto atual, 1-15 */
int maze_sel;                   /* labirinto escolhido no titulo */
int tempo;                      /* velocidade 1-9 (titulo, Q/A) */
unsigned int score;
int lives;                      /* comeca com 9 */
int remaining;                  /* macas restantes no labirinto */
int lasers;                     /* cargas do laser */
int mazes_cleared;
int deaths;
int worms_zapped;               /* Wormoids mandados ao canto */
int lasers_fired;
int invuln_timer;
int pause_timer;
/* grade: 0 corredor vazio, 1 maca, 2 parede */
unsigned char grid[ROWS * COLS];
int worm_cx[NWORM], worm_cy[NWORM], worm_dir[NWORM];
int worm_stun[NWORM];           /* atordoado no canto apos laser */

static unsigned int hi_score;
static int title_mode;
static int rng_state;
static int frame_no;
static int player_timer;
static int worm_timer;
static int smile_timer;         /* Wormoid sorrindo apos pegar */
static int smile_worm;
static int pending_reset;       /* voltar aos cantos apos a pausa */
static int beam_timer;          /* feixe do laser na tela */
static int beam_x, beam_y, beam_dir, beam_len;
static int hud_score, hud_level, hud_lives, hud_remaining;
static int hud_lasers;
static int drawn_pcx, drawn_pcy, drawn_bob;
static int drawn_wcx[NWORM], drawn_wcy[NWORM];
static unsigned char bfs_dist[ROWS * COLS];
static unsigned char bfs_queue[ROWS * COLS];

static const int dir_dx[4] = { 1, -1, 0, 0 };
static const int dir_dy[4] = { 0, 0, 1, -1 };
/* cantos dos Wormoids e partida do jogador */
static const int worm_home_x[NWORM] = { 1, COLS - 2, 1, COLS - 2 };
static const int worm_home_y[NWORM] = { 1, 1, ROWS - 2, ROWS - 2 };
#define SPAWN_X 6
#define SPAWN_Y (ROWS - 2)

static int iabs(int v)
{
    return v < 0 ? -v : v;
}

static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 4) & 0x3FF) % n;  /* nunca negativo */
}

static void mirror_score(void)
{
    volatile unsigned char *a = (volatile unsigned char *)0x0123;
    volatile unsigned char *b = (volatile unsigned char *)0x0124;
    *a = (unsigned char)(score & 0xFF);
    *b = (unsigned char)((score >> 8) & 0xFF);
}

static void add_score(int points)
{
    score += (unsigned int)points;
    mirror_score();
}

static int cell_free(int cx, int cy)
{
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return 0;
    return grid[cy * COLS + cx] != 2;
}

/* ---------------- desenho das celulas e entidades ---------- */
static void draw_cell(int cx, int cy)
{
    unsigned char g = grid[cy * COLS + cx];
#ifndef SG6
    blit_cell(cx, cy, g == 2 ? pat_wall
              : g == 1 ? pat_apple : pat_empty);
#else
    blit_cell_sg(cx, cy, g == 2 ? pat_sg_wall
                 : g == 1 ? pat_sg_apple : pat_sg_empty);
#endif
}

static void draw_player(void)
{
    int bob = (frame_no >> 3) & 1;
    if (invuln_timer > 0 && bob) {
        draw_cell(player_cx, player_cy);  /* pisca invulneravel */
        return;
    }
#ifndef SG6
    blit_cell(player_cx, player_cy,
              bob ? pat_player1 : pat_player0);
#else
    blit_cell_sg(player_cx, player_cy, pat_sg_player);
#endif
}

static void draw_worm(int i)
{
    if (smile_timer > 0 && i == smile_worm) {
#ifndef SG6
        blit_cell(worm_cx[i], worm_cy[i], pat_smile);
#else
        blit_cell_sg(worm_cx[i], worm_cy[i], pat_sg_smile);
#endif
        return;
    }
#ifndef SG6
    {
        int bob = ((frame_no >> 3) + i) & 1;
        blit_cell(worm_cx[i], worm_cy[i],
                  bob ? pat_worm1 : pat_worm0);
    }
#else
    blit_cell_sg(worm_cx[i], worm_cy[i], pat_sg_worm);
#endif
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < NWORM; i++)
        draw_worm(i);
    draw_player();
    drawn_pcx = player_cx;
    drawn_pcy = player_cy;
    drawn_bob = (frame_no >> 3) & 1;
    for (i = 0; i < NWORM; i++) {
        drawn_wcx[i] = worm_cx[i];
        drawn_wcy[i] = worm_cy[i];
    }
}

/* apaga repintando a celula sob quem se moveu (ou piscou) */
static void refresh_entities(void)
{
    int i;
    int bob = (frame_no >> 3) & 1;
    if (drawn_pcx != player_cx || drawn_pcy != player_cy
        || drawn_bob != bob)
        draw_cell(drawn_pcx, drawn_pcy);
    for (i = 0; i < NWORM; i++)
        if (drawn_wcx[i] != worm_cx[i]
            || drawn_wcy[i] != worm_cy[i]
            || drawn_bob != bob)
            draw_cell(drawn_wcx[i], drawn_wcy[i]);
    draw_entities();
}

/* feixe do laser: linha na direcao do tiro, ate a parede */
static void draw_beam(void)
{
    int i, cx = beam_x, cy = beam_y;
    for (i = 0; i < beam_len; i++) {
        cx += dir_dx[beam_dir];
        cy += dir_dy[beam_dir];
#ifdef SG6
        blit_cell_sg(cx, cy, pat_sg_apple);
#else
        {
            int x = GRID_X + cx * CELL_W;
            int y = GRID_Y + cy * CELL_H;
            if (beam_dir < 2)
                rect_fast(x, y + 5, CELL_W, 2, C_ACCENT);
            else
                rect_fast(x + 3, y, 2, CELL_H, C_ACCENT);
        }
#endif
    }
}

static void erase_beam(void)
{
    int i, cx = beam_x, cy = beam_y;
    for (i = 0; i < beam_len; i++) {
        cx += dir_dx[beam_dir];
        cy += dir_dy[beam_dir];
        draw_cell(cx, cy);
    }
    draw_entities();
}

#ifdef SG6
/* limpa celulas de caractere do HUD (linhas 0-1) direto na VRAM */
static void sg_clear_hud(int col, int n)
{
    memset((void *)(0x8000 + col), 0, n);
    memset((void *)(0x8020 + col), 0, n);
}
#endif

static void draw_hud(int force)
{
    if (!force && hud_score == (int)score && hud_level == level_no
        && hud_lives == lives && hud_remaining == remaining
        && hud_lasers == lasers)
        return;
#ifdef SG6
    if (!force && (frame_no & 7))
        return;                 /* HUD de blocos: 4x por segundo */
    sg_clear_hud(0, 32);
    /* pontos L<lab> V<vidas> M<macas> Z<laser>, letras encostadas */
    sg_num_el_c(0, 0, score, 5, C_ACCENT);
    sg_text_el_c(16, 0, "L", C_TEXT);
    sg_num_el_c(19, 0, (unsigned int)level_no, 2, C_ACCENT);
    sg_text_el_c(26, 0, "V", C_TEXT);
    sg_num_el_c(29, 0, (unsigned int)lives, 1, C_RED);
    sg_text_el_c(33, 0, "M", C_TEXT);
    sg_num_el_c(36, 0, (unsigned int)remaining, 3, C_ACCENT);
    sg_text_el_c(46, 0, "Z", C_TEXT);
    sg_num_el_c(49, 0, (unsigned int)lasers, 2, C_ACCENT);
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_BG);
        draw_text(2, 3, "PONTOS", C_TEXT, 1);
        draw_text(54, 3, "LAB", C_TEXT, 1);
        draw_text(80, 3, "VIDAS", C_TEXT, 1);
        draw_text(2, 13, "MACAS", C_TEXT, 1);
        draw_text(54, 13, "LASER", C_TEXT, 1);
    }
    if (force || hud_score != (int)score) {
        rect_fast(28, 3, 20, 5, C_BG);
        draw_num(28, 3, score, 5, C_ACCENT);
    }
    if (force || hud_level != level_no) {
        rect_fast(68, 3, 8, 5, C_BG);
        draw_num(68, 3, (unsigned int)level_no, 2, C_ACCENT);
    }
    if (force || hud_lives != lives) {
        rect_fast(102, 3, 4, 5, C_BG);
        draw_num(102, 3, (unsigned int)lives, 1, C_ACCENT);
    }
    if (force || hud_remaining != remaining) {
        rect_fast(24, 13, 12, 5, C_BG);
        draw_num(24, 13, (unsigned int)remaining, 3, C_ACCENT);
    }
    if (force || hud_lasers != lasers) {
        rect_fast(76, 13, 8, 5, C_BG);
        draw_num(76, 13, (unsigned int)lasers, 2, C_ACCENT);
    }
#endif
    hud_score = (int)score;
    hud_level = level_no;
    hud_lives = lives;
    hud_remaining = remaining;
    hud_lasers = lasers;
}

static void draw_scene(void)
{
    int cx, cy;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, 0, 128, 192, C_BG);
#endif
    hud_score = -1;
    draw_hud(1);
    /* moldura do labirinto */
#ifdef SG6
    {
        unsigned char *v = (unsigned char *)0x8000;
        int i;
        for (i = 1; i < 31; i++) {
            v[2 * 32 + i] = 0x3F;       /* verde cheio */
            v[15 * 32 + i] = 0x3F;
        }
        for (i = 2; i < 16; i++) {
            v[i * 32 + 1] = 0x3F;
            v[i * 32 + 30] = 0x3F;
        }
    }
#else
    rect_fast(GRID_X - 2, GRID_Y - 2, COLS * CELL_W + 4, 2,
              C_WALL);
    rect_fast(GRID_X - 2, GRID_Y + ROWS * CELL_H,
              COLS * CELL_W + 4, 2, C_WALL);
    rect_fast(GRID_X - 2, GRID_Y - 2, 2, ROWS * CELL_H + 4,
              C_WALL);
    rect_fast(GRID_X + COLS * CELL_W, GRID_Y - 2, 2,
              ROWS * CELL_H + 4, C_WALL);
#endif
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    draw_entities();
}

/* ---------------- labirinto, jogador e Wormoids ------------ */
static void place_entities(void)
{
    int i;
    player_cx = SPAWN_X;
    player_cy = SPAWN_Y;
    player_dir = 0;             /* olhando para a direita */
    player_timer = 0;
    for (i = 0; i < NWORM; i++) {
        worm_cx[i] = worm_home_x[i];
        worm_cy[i] = worm_home_y[i];
        worm_dir[i] = i & 1 ? 1 : 0;
        worm_stun[i] = 0;
    }
    worm_timer = 0;
    smile_timer = 0;
    beam_timer = 0;
}

static void setup_maze(int draw)
{
    int cx, cy, i;
    const char *m = mazes[level_no - 1];
    remaining = 0;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++) {
            unsigned char g = m[cy * COLS + cx] == '#' ? 2 : 1;
            grid[cy * COLS + cx] = g;
            if (g == 1)
                remaining++;
        }
    /* partida e cantos sem maca */
    grid[SPAWN_Y * COLS + SPAWN_X] = 0;
    remaining--;
    for (i = 0; i < NWORM; i++) {
        grid[worm_home_y[i] * COLS + worm_home_x[i]] = 0;
        remaining--;
    }
    place_entities();
    invuln_timer = 0;
    pause_timer = 0;
    if (draw)
        draw_scene();
}

/* intervalos em quadros (~30 fps): tempo 1 lento, 9 rapido */
static int player_interval(void)
{
    return 10 - tempo;          /* tempo 5: 5 quadros por passo */
}

static int worm_interval(void)
{
    /* um pouco mais lento que o jogador; acelera a cada
     * 1000 pontos e a cada labirinto limpo (manual) */
    int n = player_interval() + 2;
    n -= (int)(score / 1000);
    n -= mazes_cleared;
    if (n < 3)
        n = 3;
    return n;
}

static int touching_worm(void)
{
    int i;
    if (invuln_timer > 0)
        return -1;
    for (i = 0; i < NWORM; i++)
        if (worm_cx[i] == player_cx && worm_cy[i] == player_cy)
            return i;
    return -1;
}

static void die(int worm)
{
    lives--;
    deaths++;
    smile_worm = worm;          /* ele sorri quando pega voce */
    smile_timer = 45;
    sfx_start(2);
    draw_worm(worm);
    if (lives <= 0)
        return;
    /* pausa vendo o sorriso; ao fim dela todos voltam aos
     * cantos/partida e as macas comidas continuam comidas */
    pause_timer = 45;
    pending_reset = 1;
}

static void eat_here(void)
{
    int idx = player_cy * COLS + player_cx;
    if (grid[idx] == 1) {
        grid[idx] = 0;
        remaining--;
        if (!title_mode) {
            add_score(10);      /* 10 pontos por maca */
            sfx_start(1);
        }
    }
}

static void player_step(int dir)
{
    int nx = player_cx + dir_dx[dir];
    int ny = player_cy + dir_dy[dir];
    player_dir = dir;
    if (!cell_free(nx, ny))
        return;                 /* parede: fica, mas vira */
    player_cx = nx;
    player_cy = ny;
    eat_here();
}

/* laser: feixe na direcao que o jogador olha, ate a parede;
 * Wormoid na linha volta ao seu canto (manual) */
static void fire_laser(void)
{
    int cx = player_cx, cy = player_cy, i;
    if (lasers <= 0 || beam_timer > 0)
        return;
    lasers--;
    lasers_fired++;
    beam_x = player_cx;
    beam_y = player_cy;
    beam_dir = player_dir;
    beam_len = 0;
    for (;;) {
        cx += dir_dx[beam_dir];
        cy += dir_dy[beam_dir];
        if (!cell_free(cx, cy))
            break;
        beam_len++;
        for (i = 0; i < NWORM; i++)
            if (worm_cx[i] == cx && worm_cy[i] == cy) {
                draw_cell(worm_cx[i], worm_cy[i]);
                worm_cx[i] = worm_home_x[i];
                worm_cy[i] = worm_home_y[i];
                worm_stun[i] = 60;      /* atordoado no canto */
                worms_zapped++;
                sfx_start(4);
            }
    }
    if (sfx_frames <= 0)
        sfx_start(6);
    beam_timer = 6;
    draw_beam();
}

/* distancia de cada celula ate o jogador (BFS pelos corredores),
 * para os Wormoids perseguirem pelo caminho mais curto */
static void bfs_from_player(void)
{
    int head = 0, tail = 0, i;
    for (i = 0; i < ROWS * COLS; i++)
        bfs_dist[i] = 255;
    bfs_dist[player_cy * COLS + player_cx] = 0;
    bfs_queue[tail++] = (unsigned char)(player_cy * COLS + player_cx);
    while (head < tail) {
        int cur = bfs_queue[head++];
        int cx = cur % COLS, cy = cur / COLS, d;
        for (d = 0; d < 4; d++) {
            int nx = cx + dir_dx[d], ny = cy + dir_dy[d];
            int nidx;
            if (!cell_free(nx, ny))
                continue;
            nidx = ny * COLS + nx;
            if (bfs_dist[nidx] != 255)
                continue;
            bfs_dist[nidx] = (unsigned char)(bfs_dist[cur] + 1);
            bfs_queue[tail++] = (unsigned char)nidx;
        }
    }
}

static void worm_step(int i)
{
    int d, best_dir, best_cost, smart;
    if (worm_stun[i] > 0) {
        worm_stun[i] -= worm_interval();
        return;
    }
    best_dir = worm_dir[i];
    best_cost = 1000;
    /* personalidade: cada Wormoid desvia um tanto do caminho */
    smart = 2 + i * 2;
    for (d = 0; d < 4; d++) {
        int nx = worm_cx[i] + dir_dx[d];
        int ny = worm_cy[i] + dir_dy[d];
        int cost, j;
        if (!cell_free(nx, ny))
            continue;
        cost = bfs_dist[ny * COLS + nx];
        cost += rnd(smart);
        /* evita meia-volta e empilhar em outro Wormoid */
        if (d == (worm_dir[i] ^ 1) && worm_dir[i] < 2)
            cost += 4;
        if (d == (worm_dir[i] ^ 1) && worm_dir[i] >= 2)
            cost += 4;
        for (j = 0; j < NWORM; j++)
            if (j != i && worm_cx[j] == nx && worm_cy[j] == ny)
                cost += 6;
        if (cost < best_cost) {
            best_cost = cost;
            best_dir = d;
        }
    }
    if (best_cost < 1000) {
        worm_dir[i] = best_dir;
        worm_cx[i] += dir_dx[best_dir];
        worm_cy[i] += dir_dy[best_dir];
    }
}

/* ---------------- partida ---------------- */
static void banner_pause(const char *msg, int frames)
{
    int i;
#ifdef SG6
    sg_text_el_c(14, 20, msg, C_ACCENT);
#else
    rect_fast(14, 76, 100, 22, C_BG);
    draw_text_c(82, msg, C_ACCENT, 2);
#endif
    for (i = 0; i < frames; i++) {
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static void play_game(void)
{
    int prev_fire;
    score = 0;
    level_no = maze_sel;
    lives = 9;
    lasers = 24;
    mazes_cleared = 0;
    deaths = 0;
    worms_zapped = 0;
    lasers_fired = 0;
    rng_state = (int)ticks | 1;
    title_mode = 0;
    mirror_score();
    setup_maze(1);
    /* estado do fogo ao entrar: segurar o M do titulo nao
     * dispara o laser, e a primeira borda nao se perde */
    prev_fire = read_input();

    while (lives > 0) {
        int input, dt, step, i, w;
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
        /* fogo (borda): atira o laser na direcao que olha */
        if ((input & MOVE_FIRE) && !(prev_fire & MOVE_FIRE)
            && pause_timer <= 0)
            fire_laser();
        prev_fire = input;

        for (step = 0; step < dt; step++) {
            if (beam_timer > 0 && --beam_timer == 0)
                erase_beam();
            if (smile_timer > 0)
                smile_timer--;
            if (pause_timer > 0) {
                if (--pause_timer == 0 && pending_reset) {
                    pending_reset = 0;
                    smile_timer = 0;
                    place_entities();
                    invuln_timer = 90;
                }
            } else {
                if (invuln_timer > 0)
                    invuln_timer--;
                w = touching_worm();
                if (w >= 0)
                    die(w);
                if (lives > 0 && ++player_timer >= player_interval()) {
                    int dir = -1;
                    player_timer = 0;
                    /* quadrado a quadrado, segurando a tecla */
                    if (input & MOVE_RIGHT) dir = 0;
                    if (input & MOVE_LEFT) dir = 1;
                    if (input & MOVE_DOWN) dir = 2;
                    if (input & MOVE_UP) dir = 3;
                    if (dir >= 0) {
                        player_step(dir);
                        w = touching_worm();
                        if (w >= 0)
                            die(w);
                    }
                }
                if (lives > 0 && remaining > 0
                    && ++worm_timer >= worm_interval()) {
                    worm_timer = 0;
                    bfs_from_player();
                    for (i = 0; i < NWORM; i++)
                        worm_step(i);
                    w = touching_worm();
                    if (w >= 0)
                        die(w);
                }
            }
            if (lives <= 0 || remaining <= 0)
                break;
        }

        refresh_entities();
        if (beam_timer > 0)
            draw_beam();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();

        if (lives > 0 && remaining <= 0) {
            mazes_cleared++;
            lasers += 8;        /* lasers de bonus (manual) */
            sfx_start(3);
            banner_pause("POMAR LIMPO!", 60);
            level_no++;
            if (level_no > 15)
                level_no = 1;
            setup_maze(1);
        }
    }
    sfx_start(5);
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title_options(void)
{
#ifdef SG6
    memset((void *)(0x8000 + 10 * 32), 0, 64);
    sg_text_el(2, 31, "LAB", C_TEXT, 1);
    sg_num_el(14, 31, (unsigned int)maze_sel, 2, C_ACCENT);
    sg_text_el(26, 31, "TEMPO", C_TEXT, 1);
    sg_num_el(47, 31, (unsigned int)tempo, 1, C_ACCENT);
#else
    rect_fast(8, 122, 112, 9, C_BG);
    draw_text(16, 124, "LABIRINTO", C_TEXT, 1);
    draw_num(54, 124, (unsigned int)maze_sel, 2, C_ACCENT);
    draw_text(68, 124, "TEMPO", C_TEXT, 1);
    draw_num(90, 124, (unsigned int)tempo, 1, C_ACCENT);
#endif
}

static void draw_title(void)
{
    level_no = maze_sel;
    score = 0;
    lives = 9;
    lasers = 24;
    rng_state = 12345;
    title_mode = 1;
    setup_maze(0);
    /* vitrine: homenzinho no meio, Wormoids nos cantos */
    player_cx = 6;
    player_cy = 5;
#ifndef SG6
    draw_scene();
#endif
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el(6, 1, "GULPMAN", C_ACCENT, 2);
    /* fileira: maca, homenzinho, Wormoid */
    {
        int i;
        for (i = 0; i < 3; i++)
            rect_fast(16 + i * 8, 48, 4, 6, C_APPLE);
        rect_fast(56, 44, 8, 12, C_PLAYER);
        rect_fast(58, 47, 2, 2, C_BG);
        rect_fast(84, 44, 8, 12, C_WORM);
        rect_fast(85, 46, 2, 2, C_BG);
        rect_fast(89, 46, 2, 2, C_BG);
        rect_fast(86, 52, 4, 2, C_MOUTH);
    }
    if (hi_score > 0) {
        sg_text_el(10, 19, "RECORDE", C_TEXT, 1);
        sg_num_el(39, 19, hi_score, 5, C_ACCENT);
    } else
        sg_text_el_c(8, 19, "COMA AS MACAS", C_TEXT);
    sg_text_el_c(5, 25, "FUJA DOS WORMOIDS", C_TEXT);
    draw_title_options();
    sg_text_el(0, 37, "M TECLA FOGO JOY", C_TEXT, 1);
    sg_text_el_c(2, 43, "MARCELO COELHO SILVA", C_ACCENT);
#else
    rect_fast(6, 56, 116, 82, C_WALL);
    rect_fast(8, 58, 112, 78, C_BG);
#ifndef MONO
    draw_text_c(64, "GULPMAN", C_WALL, 3);
#endif
    draw_text_c(62, "GULPMAN", C_ACCENT, 3);
    draw_text_c(82, "MC-1000", C_ACCENT, 2);
    draw_text_c(98, "COMA AS MACAS", C_TEXT, 1);
    draw_text_c(108, "FUJA DOS WORMOIDS", C_TEXT, 1);
    if (hi_score > 0) {
        draw_text(34, 116, "RECORDE", C_TEXT, 1);
        draw_num(66, 116, hi_score, 5, C_ACCENT);
    }
    draw_title_options();
    rect_fast(0, 142, 128, 50, C_BG);
    draw_text_c(146, "O P Q A MOVEM M LASER", C_TEXT, 1);
    draw_text_c(156, "LASER MANDA PRO CANTO", C_TEXT, 1);
    draw_text_c(166, "O P LABIRINTO Q A TEMPO", C_TEXT, 1);
    draw_text_c(178, "DR MARCELO COELHO SILVA", C_ACCENT, 1);
#endif
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    draw_title();
    for (;;) {
        input = read_input();
        /* O/P escolhem o labirinto, Q/A o tempo (borda) */
        if ((input & MOVE_LEFT) && !(prev & MOVE_LEFT)) {
            maze_sel--;
            if (maze_sel < 1)
                maze_sel = 15;
            draw_title_options();
        }
        if ((input & MOVE_RIGHT) && !(prev & MOVE_RIGHT)) {
            maze_sel++;
            if (maze_sel > 15)
                maze_sel = 1;
            draw_title_options();
        }
        if ((input & MOVE_UP) && !(prev & MOVE_UP)) {
            tempo++;
            if (tempo > 9)
                tempo = 9;
            draw_title_options();
        }
        if ((input & MOVE_DOWN) && !(prev & MOVE_DOWN)) {
            tempo--;
            if (tempo < 1)
                tempo = 1;
            draw_title_options();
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
            unsigned char c = ((frame_no >> 4) & 1)
                ? C_ACCENT : C_TEXT;
            sg_text_el(0, 37, "M TECLA FOGO JOY", c, 1);
#else
            rect_fast(8, 186, 112, 6, C_BG);
            if ((frame_no >> 4) & 1)
                draw_text_c(186, "M TECLADO - FOGO JOYSTICK",
                            C_ACCENT, 1);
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
    sg_text_el(9, 4, "FIM DE", C_ACCENT, 2);
    sg_text_el(17, 15, "JOGO", C_ACCENT, 2);
    sg_text_el(10, 27, "PONTOS", C_TEXT, 1);
    sg_num_el(35, 27, score, 5, C_ACCENT);
    sg_text_el(6, 32, "POMARES", C_TEXT, 1);
    sg_num_el(35, 32, (unsigned int)mazes_cleared, 2, C_ACCENT);
    sg_text_el(10, 37, "RECORDE", C_TEXT, 1);
    sg_num_el(39, 37, hi_score, 5, C_ACCENT);
    if (score >= hi_score && score > 0)
        sg_text_el(6, 42, "NOVO RECORDE!", C_RED, 1);
    else
        sg_text_el(12, 42, "FOGO VOLTA", C_TEXT, 1);
#else
    rect_fast(14, 52, 100, 84, C_WALL);
    rect_fast(16, 54, 96, 80, C_BG);
#ifndef MONO
    draw_text_c(64, "FIM DE JOGO", C_WALL, 2);
#endif
    draw_text_c(62, "FIM DE JOGO", C_ACCENT, 2);
    draw_text(26, 86, "PONTOS", C_TEXT, 1);
    draw_num(54, 86, score, 5, C_ACCENT);
    draw_text(26, 96, "POMARES", C_TEXT, 1);
    draw_num(58, 96, (unsigned int)mazes_cleared, 2, C_ACCENT);
    draw_text(26, 106, "RECORDE", C_TEXT, 1);
    draw_num(58, 106, hi_score, 5, C_ACCENT);
    if (score >= hi_score && score > 0)
        draw_text_c(118, "NOVO RECORDE!", C_ACCENT, 1);
    draw_text_c(126, "FOGO VOLTA", C_TEXT, 1);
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
        sfx_tick(1);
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
    maze_sel = 1;
    tempo = 5;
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
