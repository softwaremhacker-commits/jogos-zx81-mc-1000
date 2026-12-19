/*
 * THRO' THE WALL MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir das descricoes publicas do Thro' the Wall (Psion/
 * Mikro-Gen, ZX81, 1982, pacote "Thro' The Wall also Scramble";
 * o mesmo classico de raquete e bola da fita de demonstracao
 * Horizons): o jogador move a raquete na base da tela, rebate a
 * bola para cima e derruba os tijolos da parede; se a bola passa
 * pela raquete, perde uma de tres vidas; ha escolha de velocidade
 * da bola - Normal, Fast e Superfast. Nenhuma ROM foi baixada e
 * nenhum codigo, desenho ou som do original foi copiado: parede,
 * raquete, bola e sons sao originais, feitos para o MC-1000.
 * Sequencia 08 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Regras desta conversao: parede de 9x6 tijolos (fileira de cima
 * vale 60, descendo de 10 em 10 ate 10), tres vidas, velocidade
 * NORMAL/RAPIDA/SUPER escolhida no titulo com O/P, saque com
 * M/espaco ou fogo (a bola espera sobre a raquete), angulo de
 * saida conforme o ponto da raquete onde a bola bate, fases com
 * desenhos de parede diferentes (cheia, xadrez, piramide,
 * colunas e fortaleza com tijolos de dois golpes), bola um pouco
 * mais rapida a cada fase e a cada 12 tijolos, raquete que
 * encolhe quando a bola atravessa a parede e bate no teto
 * (restaurada no saque seguinte) e vida extra a cada 3000
 * pontos. Um jogador.
 *
 * Motor no padrao provado das sequencias 01-07:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada na
 *    partida, placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da
 *    ROM NAO encadeada; tick proprio de 368 Hz, matriz lida
 *    direto pelo AY-3-8910 (reg7 reescrito a cada varredura),
 *    desenho incremental (bola e raquete apagam so o retangulo
 *    anterior; tijolo apaga ao cair).
 *  - Tres variantes do mesmo fonte:
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/
 *    azul/vermelho) - fundo azul, fileiras de tijolos vermelhas,
 *    amarelas e verdes, raquete e bola amarelas.
 *    fiel monocromatica RG6/HGR (-DMONO): 256x192, porta
 *    0x80 = 0x9E (CSS=1: branco/preto), preto sobre branco como
 *    no ZX81; coordenadas logicas 128x192, cada pixel logico
 *    ocupa 2 px RG6.
 *    blocos SG6 (-DSG6): semigrafico 6, 64x48 elementos, porta
 *    0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1, CSS=0), 512 bytes de
 *    VRAM, uma cor por celula de 2x3 elementos - parede em
 *    blocos sobre preto. No MC-1000 de fabrica o A/S e global
 *    na porta $80: a tela inteira e texto, SG4 ou SG6, sem
 *    misturar texto com blocos, entao placar e mensagens vao em
 *    letras de bloco. O EMU1000 nao renderiza SG6; a variante e
 *    conferida em harness proprio (tests/smoke_z80.py decodifica
 *    o SG6 pelo datasheet do MC6847), sem teste em hardware real.
 *  - Joystick 1 em paralelo a linha Y1 (esquerda=Y, direita=1,
 *    fogo=9). Quem comeca escolhe o modo: fogo = joystick;
 *    M/espaco = teclado (O/P lados, M/espaco saca). Nao misture.
 *
 * Controles: O/P move a raquete, M/espaco saca a bola (teclado)
 * ou joystick 1 esquerda/direita + fogo. No titulo, O/P escolhe
 * a velocidade da bola.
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
#define NCOL 9
#define NROW 6
#define BRICK_X0 10
#define BRICK_Y0 32
#define BRICK_PX 12
#define BRICK_PY 12
#define BRICK_W 10
#define BRICK_H 8
#define WALL_L 8                /* face interna da parede esq. */
#define WALL_R 120              /* face interna da parede dir. */
#define WALL_T 28               /* face interna do teto */
#define PADDLE_Y 176
#define PADDLE_H 5
#define BALL_S 4

int player_x;                   /* raquete, canto esquerdo */
int paddle_w;                   /* 24 normal, 16 apos o teto */
int ball_x, ball_y;             /* bola em pixels (canto sup.) */
int ball_vx, ball_vy;           /* 1/16 de pixel por quadro */
int ball_state;                 /* 0 sobre a raquete, 1 voando */
int level_no;                   /* fase, comeca em 1 */
int difficulty;                 /* 1 normal 2 rapida 3 super */
unsigned int score;
int lives;
int bricks_left, bricks_broken;
int deaths_count, phases_cleared;
int launches, paddle_hits, wall_hits, top_hits;
int game_state;                 /* 0 titulo 1 jogando 2 fim */
unsigned char brick_hp[NROW * NCOL];

static unsigned int hi_score;
static int frame_no;
static int next_extra;
static int ball_x16, ball_y16;  /* posicao em 1/16 de pixel */
static int prev_input;
static int serve_dir;
static int hud_score, hud_lives, hud_level;

#if defined(SG6)
static const unsigned char row_color[NROW] = { 3, 1, 0, 3, 1, 0 };
#elif !defined(MONO)
static const unsigned char row_color[NROW] = { 3, 1, 0, 3, 1, 0 };
#else
static const unsigned char row_color[NROW] = { 0, 0, 0, 0, 0, 0 };
#endif
static const char *const speed_name[3] = {
    "NORMAL", "RAPIDA", "SUPER"
};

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
        next_extra += 3000;
        if (lives < 6)
            lives++;
        sfx_start(7);
    }
}

/* velocidade vertical da bola (1/16 px/quadro, multiplo de 4):
 * base pela escolha do titulo, +fase, +tijolos derrubados */
static int ball_speed(void)
{
    static const int base[3] = { 28, 40, 52 };
    int v = base[difficulty - 1] + (level_no - 1) * 4
          + (bricks_broken / 12) * 4;
    if (v > 72)
        v = 72;
    return v;
}

/* ---------------- parede de tijolos ------------------------ */
static int brick_x(int c) { return BRICK_X0 + c * BRICK_PX; }
static int brick_y(int r) { return BRICK_Y0 + r * BRICK_PY; }

static void draw_brick(int r, int c)
{
    int hp = brick_hp[r * NCOL + c];
    int x = brick_x(c), y = brick_y(r);
    if (hp <= 0) {
        rect_fast(x, y, BRICK_W, BRICK_H, C_SKY);
        return;
    }
    rect_fast(x, y, BRICK_W, BRICK_H, row_color[r]);
    if (hp >= 2) {
        /* tijolo duro: miolo na cor do fundo */
        rect_fast(x + 3, y + 3, 4, 2, C_SKY);
    } else {
#ifdef SG6
        /* brilho nao cabe no bloco: fileira ja diz a cor */
#else
        rect_fast(x, y, BRICK_W, 1, C_SKY);
#endif
    }
}

static void draw_wall(void)
{
    rect_fast(4, WALL_T - 4, 4, 192 - (WALL_T - 4), C_GREEN);
    rect_fast(120, WALL_T - 4, 4, 192 - (WALL_T - 4), C_GREEN);
    rect_fast(4, WALL_T - 4, 120, 4, C_GREEN);
}

static void draw_bricks(void)
{
    int r, c;
    for (r = 0; r < NROW; r++)
        for (c = 0; c < NCOL; c++)
            draw_brick(r, c);
}

/* redesenha os tijolos vivos sob um retangulo apagado */
static void redraw_bricks_in(int x, int y, int w, int h)
{
    int r, c;
    for (r = 0; r < NROW; r++) {
        if (y + h <= brick_y(r))
            continue;
        if (y >= brick_y(r) + BRICK_H)
            continue;
        for (c = 0; c < NCOL; c++) {
            if (brick_hp[r * NCOL + c] <= 0)
                continue;
            if (x + w <= brick_x(c))
                continue;
            if (x >= brick_x(c) + BRICK_W)
                continue;
            draw_brick(r, c);
        }
    }
}

static void setup_wall(void)
{
    int r, c, pat = (level_no - 1) % 5;
    bricks_left = 0;
    for (r = 0; r < NROW; r++) {
        for (c = 0; c < NCOL; c++) {
            int hp = 1;
            if (pat == 1) {
                /* xadrez com buracos */
                if (((r + c) % 4) == 0)
                    hp = 0;
            } else if (pat == 2) {
                /* piramide: estreita no topo */
                int margin = (NROW - 1 - r) / 2;
                if (c < margin)
                    hp = 0;
                if (c >= NCOL - margin)
                    hp = 0;
            } else if (pat == 3) {
                /* colunas com vao, topo duro */
                if ((c % 3) == 1 && r >= 2)
                    hp = 0;
                if (r < 2)
                    hp = 2;
            } else if (pat == 4) {
                /* fortaleza: borda dura, miolo xadrez */
                if (r == 0 || r == NROW - 1 || c == 0 ||
                    c == NCOL - 1)
                    hp = 2;
                else if (((r + c) % 2) == 0)
                    hp = 0;
            }
            if (level_no >= 6 && pat == 0 && r < 2)
                hp = 2;         /* voltas seguintes endurecem */
            brick_hp[r * NCOL + c] = (unsigned char)hp;
            if (hp > 0)
                bricks_left++;
        }
    }
}

/* ---------------- raquete e bola --------------------------- */
static void draw_paddle(void)
{
    rect_fast(player_x, PADDLE_Y, paddle_w, PADDLE_H, C_YELLOW);
    rect_fast(player_x, PADDLE_Y, paddle_w, 2, C_RED);
}

static void draw_ball(void)
{
    rect_fast(ball_x, ball_y, BALL_S, BALL_S, C_YELLOW);
}

static void erase_ball_paddle(int old_bx, int old_by,
                              int old_px, int old_pw)
{
    rect_fast(old_bx, old_by, BALL_S, BALL_S, C_SKY);
    redraw_bricks_in(old_bx, old_by, BALL_S, BALL_S);
    rect_fast(old_px, PADDLE_Y, old_pw, PADDLE_H, C_SKY);
}

static void serve_reset(void)
{
    paddle_w = 24;
    player_x = 64 - paddle_w / 2;
    ball_state = 0;
    ball_vx = 0;
    ball_vy = 0;
    ball_x = player_x + paddle_w / 2 - BALL_S / 2;
    ball_y = PADDLE_Y - BALL_S;
    ball_x16 = ball_x * 16;
    ball_y16 = ball_y * 16;
}

static void launch_ball(void)
{
    ball_state = 1;
    ball_vy = -ball_speed();
    ball_vx = serve_dir * 20;
    serve_dir = -serve_dir;
    launches++;
    sfx_start(4);
}

/* ---------------- HUD -------------------------------------- */
static void draw_hud(int force)
{
    int i;
#ifdef SG6
    /* placar em letras de bloco (A/S global): pontos, vidas
     * em blocos e fase, sem texto misturado */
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
        draw_text(2, 2, "PONTOS", C_GREEN, 1);
        draw_text(62, 2, "VIDAS", C_GREEN, 1);
        draw_text(2, 11, "FASE", C_GREEN, 1);
        draw_text(52, 11, speed_name[difficulty - 1], C_GREEN, 1);
        hud_score = hud_lives = hud_level = -1;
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
        for (i = 0; i < lives && i < 6; i++)
            rect_fast(86 + i * 7, 2, 6, 4, C_YELLOW);
    }
    if (level_no != hud_level) {
        hud_level = level_no;
        rect_fast(22, 11, 12, 5, C_SKY);
        draw_num(22, 11, level_no, 2, C_YELLOW);
    }
#endif
}

static void draw_field(void)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, HUD_H, 128, 192 - HUD_H, C_SKY);
#endif
    draw_wall();
    draw_bricks();
    draw_paddle();
    draw_ball();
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

/* ---------------- logica da bola --------------------------- */
/* 0 segue, 1 bola perdida, 2 parede limpa */
static int update_ball(void)
{
    int step;
    if (ball_state == 0) {
        ball_x = player_x + paddle_w / 2 - BALL_S / 2;
        ball_y = PADDLE_Y - BALL_S;
        ball_x16 = ball_x * 16;
        ball_y16 = ball_y * 16;
        return 0;
    }
    for (step = 0; step < 4; step++) {
        int prev_x = ball_x, prev_y = ball_y;
        int r, c, hit = 0;
        ball_x16 += ball_vx / 4;
        ball_y16 += ball_vy / 4;
        ball_x = ball_x16 / 16;
        ball_y = ball_y16 / 16;

        if (ball_x < WALL_L) {
            ball_x = WALL_L;
            ball_x16 = ball_x * 16;
            if (ball_vx < 0)
                ball_vx = -ball_vx;
            wall_hits++;
            sfx_start(3);
        }
        if (ball_x + BALL_S > WALL_R) {
            ball_x = WALL_R - BALL_S;
            ball_x16 = ball_x * 16;
            if (ball_vx > 0)
                ball_vx = -ball_vx;
            wall_hits++;
            sfx_start(3);
        }
        if (ball_y < WALL_T) {
            ball_y = WALL_T;
            ball_y16 = ball_y * 16;
            if (ball_vy < 0)
                ball_vy = -ball_vy;
            top_hits++;
            wall_hits++;
            if (paddle_w > 16) {
                /* atravessou a parede: raquete encolhe */
                paddle_w = 16;
                if (player_x + paddle_w > WALL_R)
                    player_x = WALL_R - paddle_w;
            }
            sfx_start(3);
        }

        /* tijolos: so as fileiras/colunas sob a bola */
        for (r = 0; r < NROW && !hit; r++) {
            if (ball_y + BALL_S <= brick_y(r))
                continue;
            if (ball_y >= brick_y(r) + BRICK_H)
                continue;
            for (c = 0; c < NCOL && !hit; c++) {
                int bx = brick_x(c), by = brick_y(r);
                if (brick_hp[r * NCOL + c] <= 0)
                    continue;
                if (ball_x + BALL_S <= bx)
                    continue;
                if (ball_x >= bx + BRICK_W)
                    continue;
                /* bateu: eixo pela posicao anterior */
                if (prev_y + BALL_S <= by ||
                    prev_y >= by + BRICK_H) {
                    if (ball_vy > 0 && prev_y + BALL_S <= by)
                        ball_vy = -ball_speed();
                    else if (ball_vy < 0 && prev_y >= by + BRICK_H)
                        ball_vy = ball_speed();
                    else
                        ball_vy = -ball_vy;
                } else {
                    ball_vx = -ball_vx;
                    if (ball_vx == 0)
                        ball_vx = ball_x < bx ? -16 : 16;
                }
                brick_hp[r * NCOL + c]--;
                if (brick_hp[r * NCOL + c] <= 0) {
                    bricks_left--;
                    bricks_broken++;
                    add_score((NROW - r) * 10);
                }
                draw_brick(r, c);
                sfx_start(2);
                hit = 1;
            }
        }
        if (hit) {
            if (bricks_left <= 0)
                return 2;
            break;              /* um tijolo por quadro */
        }

        /* raquete */
        if (ball_vy > 0 &&
            ball_y + BALL_S >= PADDLE_Y &&
            ball_y < PADDLE_Y + PADDLE_H &&
            ball_x + BALL_S > player_x &&
            ball_x < player_x + paddle_w) {
            int rel = (ball_x + BALL_S / 2) -
                      (player_x + paddle_w / 2);
            ball_y = PADDLE_Y - BALL_S;
            ball_y16 = ball_y * 16;
            ball_vy = -ball_speed();
            ball_vx = ((rel * 3) / 4) * 4;
            if (ball_vx > 40)
                ball_vx = 40;
            if (ball_vx < -40)
                ball_vx = -40;
            paddle_hits++;
            sfx_start(1);
            break;
        }
        if (ball_y > 190)
            return 1;
    }
    return 0;
}

static void update_paddle(int input)
{
    if (input & MOVE_RIGHT)
        player_x += 4;
    if (input & MOVE_LEFT)
        player_x -= 4;
    if (player_x < WALL_L)
        player_x = WALL_L;
    if (player_x + paddle_w > WALL_R)
        player_x = WALL_R - paddle_w;
}

static void play_game(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    bricks_broken = 0;
    deaths_count = 0;
    phases_cleared = 0;
    launches = 0;
    paddle_hits = 0;
    wall_hits = 0;
    top_hits = 0;
    next_extra = 3000;
    serve_dir = 1;
    game_state = 1;
    setup_wall();
    serve_reset();
    prev_input = 0xFFFF;        /* saque so apos soltar o fogo */
    draw_field();

    while (lives > 0) {
        int input, dt, step, event = 0;
        int old_bx, old_by, old_px, old_pw;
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
        old_bx = ball_x; old_by = ball_y;
        old_px = player_x; old_pw = paddle_w;
        erase_ball_paddle(old_bx, old_by, old_px, old_pw);
        for (step = 0; step < dt; step++) {
            update_paddle(input);
            if (ball_state == 0 &&
                (input & MOVE_FIRE) &&
                !(prev_input & MOVE_FIRE))
                launch_ball();
            event = update_ball();
            if (event != 0)
                break;
        }
        prev_input = input;
        draw_paddle();
        draw_ball();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();

        if (event == 1) {
            lives--;
            deaths_count++;
            sfx_start(5);
            message_box("BOLA PERDIDA",
                        lives > 0 ? "SAQUE DE NOVO" : "FIM DE JOGO");
            wait_frames(50);
            if (lives <= 0)
                break;
            serve_reset();
            prev_input = 0xFFFF;
            draw_field();
        } else if (event == 2) {
            phases_cleared++;
            add_score(100 * level_no);
            sfx_start(6);
            message_box("PAREDE LIMPA", "PROXIMA FASE");
            wait_frames(60);
            level_no++;
            setup_wall();
            serve_reset();
            prev_input = 0xFFFF;
            draw_field();
        }
    }
    game_state = 2;
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title(void)
{
    game_state = 0;
    score = 0;
    lives = 3;
    level_no = 1;
    bricks_broken = 0;
    setup_wall();
    serve_reset();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el_sp(20, 0, "THRO", C_YELLOW, 2, 3);
    sg_text_el_sp(8, 11, "THE WALL", C_YELLOW, 2, 3);
    /* faixa de tijolos de vitrine */
    {
        int r, c;
        for (r = 0; r < 3; r++)
            for (c = 0; c < NCOL; c++)
                rect_fast(brick_x(c), 84 + r * BRICK_PY,
                          BRICK_W, BRICK_H, row_color[r]);
    }
    sg_text_el(2, 31, "VEL", C_GREEN, 1);
    sg_text_el(18, 31, speed_name[difficulty - 1], C_YELLOW, 1);
    sg_text_el_c(11, 37, "O P VEL M FOGO", C_GREEN);
    sg_text_el_c(2, 43, "MARCELO COELHO SILVA", C_YELLOW);
#else
    rect_fast(0, 0, 128, 192, C_SKY);
    draw_wall();
    draw_bricks();
    draw_paddle();
    draw_ball();
    rect_fast(8, 104, 112, 52, C_GREEN);
    rect_fast(10, 106, 108, 48, C_SKY);
    draw_text_c(110, "THRO THE WALL", C_RED, 1);
    draw_text_c(109, "THRO THE WALL", C_YELLOW, 1);
    draw_text_c(119, "MC-1000", C_YELLOW, 1);
    draw_text_c(128, "DERRUBE A PAREDE", C_GREEN, 1);
    draw_text(24, 138, "VEL", C_GREEN, 1);
    draw_text(44, 138, speed_name[difficulty - 1], C_YELLOW, 1);
    draw_text_c(158, "O P RAQUETE M SACA", C_GREEN, 1);
    draw_text_c(167, "O P NO TITULO: VELOCIDADE", C_GREEN, 1);
    draw_text_c(184, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
#endif
}

static void draw_speed(void)
{
#ifdef SG6
    int ex, ey;
    for (ey = 31; ey < 36; ey++)
        for (ex = 18; ex < 64; ex++)
            sg_plot_el(ex, ey, C_SKY);
    sg_text_el(18, 31, speed_name[difficulty - 1], C_YELLOW, 1);
#else
    rect_fast(44, 138, 44, 5, C_SKY);
    draw_text(44, 138, speed_name[difficulty - 1], C_YELLOW, 1);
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
            draw_speed();
        }
        if ((input & MOVE_LEFT) && !(prev & MOVE_LEFT)) {
            difficulty--;
            if (difficulty < 1)
                difficulty = 3;
            draw_speed();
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
                sg_text_el_c(11, 37, "O P VEL M FOGO", c);
            }
#else
            rect_fast(8, 146, 112, 9, C_SKY);
            if ((frame_no >> 4) & 1)
                draw_text_c(148, "M TECLADO - FOGO JOYSTICK",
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
    sg_text_el(8, 33, "TIJOLOS", C_GREEN, 1);
    sg_num_el(36, 33, bricks_broken, 3, C_YELLOW);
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
    draw_text(24, 98, "TIJOLOS", C_GREEN, 1);
    draw_num(60, 98, bricks_broken, 3, C_YELLOW);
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
