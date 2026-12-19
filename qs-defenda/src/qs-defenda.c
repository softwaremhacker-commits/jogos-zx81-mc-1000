/*
 * QS DEFENDA MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * a partir das descricoes publicas do QS Defenda (Quicksilva,
 * ZX80/ZX81, 1981; nasceu QS Defender e foi renomeado): tiro
 * lateral inspirado no Defender de arcade, mas SEM radar, SEM
 * humanoides para resgatar e SEM virar de rumo - a rolagem e
 * constante num sentido so, sobre a superficie planetaria em
 * movimento. O jogador sobe, desce, atira e usa o thrust para
 * acelerar o avanco. Um unico tipo de alienigena, em ondas cada
 * vez mais cheias, ate oito na tela; seis misseis do defensor e
 * quatro misseis alienigenas por vez (missel do jogador nao
 * destroi missel alienigena); 100 pontos por alienigena; nove
 * naves; ao ser atingido, a tela apaga por uns segundos e o
 * jogo recomeca com a tela limpa e uma nave a menos. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do original foi
 * copiado: naves, superficie e sons sao originais, feitos para o
 * hardware do MC-1000. Sequencia 08 do conjunto "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-07:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada na
 *    partida, placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da
 *    ROM NAO encadeada; tick proprio de 368 Hz, matriz lida
 *    direto pelo AY-3-8910 (reg7 reescrito a cada varredura),
 *    desenho incremental (entidades apagam com o ceu; so a faixa
 *    da superficie redesenha a cada quadro, pois ela rola).
 *  - Tres variantes do mesmo fonte:
 *    colorida CG6 (padrao): MC6847 em CG6, 128x192, 4 cores,
 *    VRAM em 0x8000, porta 0x80 = 0x98 (CSS=0: verde/amarelo/
 *    azul/vermelho) - ceu azul, superficie verde, defensor
 *    amarelo, alienigenas e misseis deles vermelhos.
 *    fiel monocromatica RG6/HGR (-DMONO): 256x192, porta
 *    0x80 = 0x9E (CSS=1: branco/preto), preto sobre branco como
 *    no ZX81; coordenadas logicas 128x192, cada pixel logico
 *    ocupa 2 px RG6.
 *    blocos SG6 (-DSG6): semigrafico 6, 64x48 elementos, porta
 *    0x80 = 0x60 (A/G=0, A/S=1, INT/EXT=1, CSS=0), 512 bytes de
 *    VRAM, uma cor por celula de 2x3 elementos - cena em blocos
 *    sobre preto. No MC-1000 de fabrica o A/S e global na porta
 *    $80: a tela inteira e texto, SG4 ou SG6, sem misturar texto
 *    com blocos, entao placar e mensagens vao em letras de
 *    bloco. O EMU1000 nao renderiza SG6; a variante e conferida
 *    em harness proprio (tests/smoke_z80.py decodifica o SG6 pelo
 *    datasheet do MC6847), sem teste em hardware real.
 *  - Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick (Q desce, direita = thrust); M/espaco =
 *    teclado (Q sobe, A desce, P = thrust). Sem isso Q geraria
 *    sobe+desce.
 *
 * Controles: Q sobe, A desce, P thrust (segurar acelera o
 * avanco; sem thrust a rolagem segue na velocidade base, nunca
 * para nem volta), M/espaco missel (teclado) ou joystick 1
 * cima/baixo + direita thrust + fogo.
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
#if defined(SG6)
#define C_TERRAIN 0             /* superficie verde em blocos */
#define C_STAR    1             /* estrela amarela */
#elif !defined(MONO)
#define C_TERRAIN 0             /* superficie verde */
#define C_STAR    1             /* estrela amarela */
#else
#define C_TERRAIN 0             /* tinta preta */
#define C_STAR    0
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
#define NALIEN 8                /* ate oito na tela, como o classico */
#define NBOLT  6                /* seis misseis do defensor */
#define NABOLT 4                /* quatro misseis alienigenas */
#define PLAYER_X 22

int player_y;                   /* x fixo: quem anda e o mundo */
int thrust_level;               /* 0 base .. 3 thrust maximo */
int scroll_x;                   /* avanco acumulado da superficie */
int wave_no;                    /* onda, comeca em 1 */
unsigned int score;
int lives;                      /* nove naves */
int kills, deaths_count, waves_cleared, wave_kills;
int aliens_active, aliens_spawned, wave_quota, aliens_escaped;
int alien_active[NALIEN];
int alien_x[NALIEN], alien_y[NALIEN];
int bolt_active[NBOLT];
int bolt_x[NBOLT], bolt_y[NBOLT];
int abolt_active[NABOLT];
int abolt_x[NABOLT], abolt_y[NABOLT];
int shots_fired, shots_hit, alien_shots;
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int spawn_timer;

static unsigned int hi_score;
static int rng_state;
static int frame_no;
static int fire_cooldown;
static int invuln_timer;
static int thrust_timer;
static int alien_timer[NALIEN];
static int alien_fire[NALIEN];
static int expl_x, expl_y, expl_timer;
static int hud_score, hud_lives, hud_wave;
static int star_x[24], star_y[24];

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

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw <= bx) return 0;
    if (bx + bw <= ax) return 0;
    if (ay + ah <= by) return 0;
    if (by + bh <= ay) return 0;
    return 1;
}

/* superficie planetaria: colinas deterministicas do mundo,
 * periodo de 256 px; topo entre y=158 e y=182 */
static const unsigned char hill[16] = {
    2, 6, 12, 18, 22, 18, 12, 6, 2, 0, 4, 10, 16, 12, 6, 2
};

static int surface_y(int wx)
{
    return 182 - hill[(wx >> 4) & 15];
}

static void draw_terrain(void)
{
    int x, top;
#ifdef SG6
    /* escrita direta nas celulas da faixa da superficie
     * (fileiras de elementos 36..47): elemento a elemento
     * pelo rect_fast derrubava o quadro no SG6 */
    int cx, crow, sub;
    for (crow = 12; crow < 16; crow++)
        for (cx = 0; cx < 32; cx++) {
            unsigned char bits = 0;
            top = surface_y(scroll_x + cx * 4) >> 2;
            for (sub = 0; sub < 3; sub++) {
                int ey = crow * 3 + sub;
                if (ey >= top)
                    bits |= (unsigned char)(0x30 >> (sub * 2));
            }
            ((unsigned char *)0x8000)[crow * 32 + cx] =
                bits ? (unsigned char)((C_TERRAIN << 6) | bits) : 0;
        }
#else
    rect_fast(0, 150, 128, 42, C_SKY);
    for (x = 0; x < 128; x += 4) {
        top = surface_y(scroll_x + x);
        rect_fast(x, top, 4, 192 - top, C_TERRAIN);
        rect_fast(x, top, 4, 1, C_STAR);
    }
#endif
}

static void init_stars(void)
{
    int i;
    for (i = 0; i < 24; i++) {
        star_x[i] = (i * 37 + 11) & 127;
        star_y[i] = HUD_H + 4 + ((i * 53) % 104);
    }
}

static void draw_stars(int erase)
{
    int i;
    for (i = 0; i < 24; i++)
        plot(star_x[i], star_y[i], erase ? C_SKY : C_STAR);
}

/* retangulos desenhados das entidades, para apagar com o ceu
 * (desenho incremental; a faixa da superficie redesenha sempre,
 * pois ela rola) */
#define NRECT 24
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

static void erase_entities(void)
{
    int r;
    for (r = 0; r < n_rect; r++) {
        int y = rect_y[r];
        int h = rect_h[r];
        if (y < HUD_H) {
            h -= HUD_H - y;
            y = HUD_H;
        }
        if (h > 0)
            rect_fast(rect_x[r], y, rect_w[r], h, C_SKY);
    }
    n_rect = 0;
}

static void draw_player(void)
{
    int x = PLAYER_X, y = player_y;
    record_rect(x - 2, y, 18, 7);
    rect_fast(x, y + 2, 11, 3, C_YELLOW);       /* fuselagem */
    rect_fast(x + 11, y + 3, 4, 1, C_YELLOW);   /* nariz */
    rect_fast(x + 4, y, 5, 2, C_RED);           /* cabine */
    rect_fast(x, y, 2, 2, C_RED);               /* leme */
    if (frame_no & 2)
        plot(x - 2, y + 3, C_RED);              /* motor */
    if (thrust_level > 0)
        rect_fast(x - 2 - thrust_level, y + 3,
                  thrust_level, 1, C_RED);      /* chama do thrust */
}

static void draw_alien(int i)
{
    int x = alien_x[i], y = alien_y[i];
    record_rect(x, y, 13, 7);
    rect_fast(x + 4, y, 5, 2, C_YELLOW);        /* cupula */
    rect_fast(x, y + 2, 13, 2, C_RED);          /* disco */
    rect_fast(x + 2, y + 4, 9, 2, C_RED);
    if (frame_no & 4) {
        plot(x + 1, y + 3, C_YELLOW);
        plot(x + 11, y + 3, C_YELLOW);
    }
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < NALIEN; i++)
        if (alien_active[i])
            draw_alien(i);
    for (i = 0; i < NBOLT; i++)
        if (bolt_active[i]) {
            record_rect(bolt_x[i], bolt_y[i], 6, 2);
            rect_fast(bolt_x[i], bolt_y[i], 6, 1, C_YELLOW);
        }
    for (i = 0; i < NABOLT; i++)
        if (abolt_active[i]) {
            record_rect(abolt_x[i], abolt_y[i], 5, 2);
            rect_fast(abolt_x[i], abolt_y[i], 5, 1, C_RED);
        }
    if (expl_timer > 0) {
        record_rect(expl_x - 6, expl_y - 6, 13, 13);
        rect_fast(expl_x - 6, expl_y, 13, 2, C_RED);
        rect_fast(expl_x, expl_y - 6, 2, 13, C_RED);
        rect_fast(expl_x - 3, expl_y - 3, 7, 7, C_YELLOW);
    }
    if (invuln_timer <= 0 || (frame_no & 4))
        draw_player();
    else
        record_rect(PLAYER_X - 2, player_y, 18, 7);
}

static void draw_hud(int force)
{
    int i;
#ifdef SG6
    /* placar em letras de bloco: pontos | naves | onda (A/S global) */
    if (force) {
        sg_target = (unsigned char *)0x8000;
        memset((void *)0x8000, 0, 64);
        hud_score = hud_lives = hud_wave = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        for (i = 0; i < 2; i++)
            memset((void *)(0x8000 + i * 32), 0, 10);
        sg_num_el(0, 0, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        sg_num_el(26, 0, lives, 1, C_YELLOW);
    }
    if (wave_no != hud_wave) {
        hud_wave = wave_no;
        sg_num_el(56, 0, wave_no, 2, C_GREEN);
    }
#else
    if (force) {
        rect_fast(0, 0, 128, HUD_H, C_SKY);
        rect_fast(0, HUD_H - 1, 128, 1, C_GREEN);
        draw_text(2, 2, "PONTOS", C_GREEN, 1);
        draw_text(2, 11, "NAVES", C_GREEN, 1);
        draw_text(84, 11, "ONDA", C_GREEN, 1);
        hud_score = hud_lives = hud_wave = -1;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(30, 2, 24, 5, C_SKY);
        draw_num(30, 2, score, 5, C_YELLOW);
        mirror_score();
    }
    if (lives != hud_lives) {
        hud_lives = lives;
        rect_fast(26, 10, 54, 7, C_SKY);
        for (i = 0; i < lives && i < 9; i++) {
            rect_fast(26 + i * 6, 13, 5, 2, C_YELLOW);
            rect_fast(28 + i * 6, 11, 2, 2, C_RED);
        }
    }
    if (wave_no != hud_wave) {
        hud_wave = wave_no;
        rect_fast(104, 11, 12, 5, C_SKY);
        draw_num(104, 11, wave_no, 2, C_YELLOW);
    }
#endif
}

static void draw_scene(void)
{
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);
#else
    rect_fast(0, HUD_H, 128, 192 - HUD_H, C_SKY);
#endif
    init_stars();
    draw_stars(0);
    draw_terrain();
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
    rect_fast(14, 76, 100, 34, C_GREEN);
    rect_fast(16, 78, 96, 30, C_SKY);
    draw_text_c(84, line1, C_YELLOW, 1);
    draw_text_c(94, line2, C_GREEN, 1);
#endif
}

/* ---------------- logica ----------------------------------- */
static void start_explosion(int x, int y)
{
    expl_x = x;
    expl_y = y;
    expl_timer = 18;
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < NALIEN; i++)
        alien_active[i] = 0;
    for (i = 0; i < NBOLT; i++)
        bolt_active[i] = 0;
    for (i = 0; i < NABOLT; i++)
        abolt_active[i] = 0;
    aliens_active = 0;
    expl_timer = 0;
    n_rect = 0;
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
    alien_x[i] = 118;
    alien_y[i] = HUD_H + 8 + rnd(96);
    alien_timer[i] = rnd(20);
    alien_fire[i] = 50 + rnd(90);
    aliens_spawned++;
}

static void alien_shoot(int i)
{
    int b;
    for (b = 0; b < NABOLT; b++)
        if (!abolt_active[b])
            break;
    if (b >= NABOLT)
        return;
    abolt_active[b] = 1;
    abolt_x[b] = alien_x[i] - 5;
    abolt_y[b] = alien_y[i] + 3;
    alien_shots++;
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
        /* deriva para a esquerda contra o avanco e balanca */
        if (alien_timer[i] % 3 == 0)
            alien_x[i]--;
        if (alien_timer[i] % 24 == 0)
            alien_y[i] += ((alien_timer[i] / 24) & 1) ? 2 : -2;
        if (alien_y[i] < HUD_H + 4)
            alien_y[i] = HUD_H + 4;
        if (alien_y[i] > 142)
            alien_y[i] = 142;
        if (alien_x[i] < -14) {
            /* escapou pela esquerda: reentra pela direita,
             * a onda so limpa abatendo a cota */
            aliens_escaped++;
            alien_x[i] = 118;
            alien_y[i] = HUD_H + 8 + rnd(96);
        }
        if (alien_fire[i] > 0)
            alien_fire[i]--;
        if (alien_fire[i] <= 0) {
            int gap = 130 - wave_no * 8;
            if (gap < 45)
                gap = 45;
            alien_fire[i] = gap + rnd(70);
            if (alien_x[i] > PLAYER_X + 20)
                alien_shoot(i);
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
    bolt_x[i] = PLAYER_X + 15;
    bolt_y[i] = player_y + 3;
    shots_fired++;
    fire_cooldown = 7;
    sfx_start(1);
}

static void update_bolts(void)
{
    int i, a;
    for (i = 0; i < NBOLT; i++) {
        if (!bolt_active[i])
            continue;
        bolt_x[i] += 6;
        if (bolt_x[i] > 128) {
            bolt_active[i] = 0;
            continue;
        }
        /* missel do jogador nao destroi missel alienigena:
         * eles se cruzam sem se tocar, como no classico */
        for (a = 0; a < NALIEN; a++) {
            if (!alien_active[a])
                continue;
            if (overlap(bolt_x[i], bolt_y[i], 6, 2,
                        alien_x[a], alien_y[a], 13, 7)) {
                bolt_active[i] = 0;
                alien_active[a] = 0;
                kills++;
                wave_kills++;
                shots_hit++;
                score = (unsigned int)((int)score + 100);
                if (score > 60000U)
                    score = 60000U;
                start_explosion(alien_x[a] + 6, alien_y[a] + 3);
                sfx_start(2);
                break;
            }
        }
    }
    for (i = 0; i < NABOLT; i++) {
        if (!abolt_active[i])
            continue;
        abolt_x[i] -= 3;
        if (abolt_x[i] < -5)
            abolt_active[i] = 0;
    }
}

static void update_player(int input)
{
    int i, speed;
    if (input & MOVE_UP)
        player_y -= 2;
    if (input & MOVE_DOWN)
        player_y += 2;
    if (player_y < HUD_H + 4)
        player_y = HUD_H + 4;
    if (player_y > 168)
        player_y = 168;
    /* thrust: segurar acelera o avanco; soltar volta a base.
     * A rolagem nunca para nem inverte: nao ha volta de rumo. */
    thrust_timer++;
    if (thrust_timer >= 6) {
        thrust_timer = 0;
        if (input & MOVE_RIGHT) {
            if (thrust_level < 3)
                thrust_level++;
        } else if (thrust_level > 0)
            thrust_level--;
    }
    speed = 1 + thrust_level;
    scroll_x += speed;
    if (scroll_x > 30000)
        scroll_x -= 25600;      /* multiplo do periodo das colinas */
    for (i = 0; i < 24; i++) {
        star_x[i] -= (speed > 1) ? 1 : 0;
        if ((frame_no & 1) && speed == 1)
            star_x[i]--;
        if (star_x[i] < 0)
            star_x[i] += 128;
    }
}

/* 0 nada, 1 morreu (alienigena, missel alienigena ou superficie) */
static int check_player_hit(void)
{
    int i;
    if (invuln_timer > 0)
        return 0;
    if (player_y + 6 >= surface_y(scroll_x + PLAYER_X + 6))
        return 1;
    for (i = 0; i < NALIEN; i++) {
        if (!alien_active[i])
            continue;
        if (overlap(PLAYER_X + 2, player_y + 1, 11, 5,
                    alien_x[i], alien_y[i], 13, 7)) {
            alien_active[i] = 0;
            kills++;
            wave_kills++;
            return 1;
        }
    }
    for (i = 0; i < NABOLT; i++) {
        if (!abolt_active[i])
            continue;
        if (overlap(PLAYER_X + 2, player_y + 1, 11, 5,
                    abolt_x[i], abolt_y[i], 5, 2)) {
            abolt_active[i] = 0;
            return 1;
        }
    }
    return 0;
}

static void play_game(void)
{
    score = 0;
    lives = 9;
    wave_no = 1;
    kills = 0;
    deaths_count = 0;
    waves_cleared = 0;
    aliens_escaped = 0;
    shots_fired = 0;
    shots_hit = 0;
    alien_shots = 0;
    rng_state = (int)ticks | 1;
    game_state = 1;
    player_y = 80;
    thrust_level = 0;
    thrust_timer = 0;
    scroll_x = 0;
    invuln_timer = 0;
    fire_cooldown = 0;
    clear_entities();
    aliens_spawned = 0;
    wave_kills = 0;
    wave_quota = 6 + wave_no * 2;
    spawn_timer = 25;
    draw_scene();
    draw_entities();

    while (lives > 0) {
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
        draw_stars(1);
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
            /* onda: cota de alienigenas, poucos no comeco e
             * ate oito na tela conforme as ondas sobem */
            if (aliens_spawned < wave_quota) {
                int max_on = 2 + wave_no;
                if (max_on > NALIEN)
                    max_on = NALIEN;
                if (spawn_timer > 0)
                    spawn_timer--;
                if (spawn_timer <= 0 && aliens_active < max_on) {
                    spawn_alien();
                    spawn_timer = 110 - wave_no * 8;
                    if (spawn_timer < 35)
                        spawn_timer = 35;
                }
            }
            if (check_player_hit()) {
                died = 1;
                break;
            }
        }
        draw_terrain();
        draw_stars(0);
        draw_entities();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();

        if (died) {
            int f;
            lives--;
            deaths_count++;
            start_explosion(PLAYER_X + 6, player_y + 3);
            sfx_start(5);
            for (f = 0; f < 20; f++) {
                erase_entities();
                if (expl_timer > 0)
                    expl_timer--;
                draw_entities();
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            if (lives <= 0)
                break;
            /* como no classico: a tela apaga por uns segundos
             * e o jogo recomeca com a tela limpa, uma nave a
             * menos, mesma onda e mesmo placar */
#ifdef SG6
            memset((void *)0x8000, 0, 512);
#else
            rect_fast(0, 0, 128, 192, C_SKY);
#endif
            for (f = 0; f < 70; f++) {
                frame_wait();
                frame_no++;
            }
            clear_entities();
            aliens_spawned = wave_kills;
            player_y = 80;
            thrust_level = 0;
            invuln_timer = 90;
            spawn_timer = 40;
            draw_scene();
            continue;
        }
        if (wave_kills >= wave_quota) {
            int f;
            waves_cleared++;
            sfx_start(6);
            message_box("ONDA LIMPA", "PROXIMA ONDA");
            for (f = 0; f < 55; f++) {
                sfx_tick(1);
                frame_wait();
                frame_no++;
            }
            sound_off();
            wave_no++;
            clear_entities();
            aliens_spawned = 0;
            wave_kills = 0;
            wave_quota = 6 + wave_no * 2;
            spawn_timer = 50;
            player_y = 80;
            invuln_timer = 60;
            draw_scene();
            continue;
        }
    }
    game_state = 2;
}

/* ---------------- titulo e fim de jogo ---------------------- */
static void draw_title(void)
{
    game_state = 0;
    score = 0;
    lives = 9;
    wave_no = 1;
    kills = 0;
    scroll_x = 0;
    thrust_level = 1;
    player_y = 96;
    invuln_timer = 0;
    clear_entities();
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
    memset((void *)0x8000, 0, 512);     /* titulo em preto */
    sg_text_el(16, 0, "QS", C_YELLOW, 2);
    sg_text_el(4, 11, "DEFENDA", C_YELLOW, 2);
    sg_text_el_c(5, 22, "SEM RADAR SEM HUMANOS", C_GREEN);
    draw_terrain();
    draw_player();
    alien_active[0] = 1;
    alien_x[0] = 88;
    alien_y[0] = 92;
    draw_alien(0);
    alien_active[0] = 0;
    n_rect = 0;
    sg_text_el_c(2, 38, "Q SOBE A DESCE P THRUST", C_GREEN);
    sg_text_el_c(8, 43, "M MISSEL - 9 NAVES", C_GREEN);
#else
    draw_scene();
    draw_player();
    alien_active[0] = 1;
    alien_x[0] = 88;
    alien_y[0] = 92;
    draw_alien(0);
    alien_active[0] = 0;
    n_rect = 0;
    rect_fast(8, 30, 112, 62, C_GREEN);
    rect_fast(10, 32, 108, 58, C_SKY);
    draw_text_c(38, "QS DEFENDA", C_RED, 2);
    draw_text_c(36, "QS DEFENDA", C_YELLOW, 2);
    draw_text_c(52, "MC-1000", C_YELLOW, 1);
    draw_text_c(62, "SEM RADAR - SEM HUMANOS", C_GREEN, 1);
    draw_text_c(72, "SO AVANCA - THRUST ACELERA", C_GREEN, 1);
    rect_fast(0, 132, 128, 26, C_SKY);
    draw_text_c(132, "Q SOBE A DESCE P THRUST", C_GREEN, 1);
    draw_text_c(141, "M MISSEL - 9 NAVES - 100 PTS", C_GREEN, 1);
    draw_text_c(150, "DR MARCELO COELHO SILVA", C_YELLOW, 1);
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
            {
                unsigned char c = ((frame_no >> 4) & 1)
                    ? C_YELLOW : C_GREEN;
                sg_text_el_c(5, 33, "M TECLADO FOGO JOYSTICK", c);
            }
#else
            rect_fast(8, 112, 112, 9, C_SKY);
            if ((frame_no >> 4) & 1)
                draw_text_c(114, "M TECLADO - FOGO JOYSTICK",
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
    sg_text_el(8, 25, "PONTOS", C_GREEN, 1);
    sg_num_el(36, 25, score, 5, C_YELLOW);
    sg_text_el(8, 30, "ABATES", C_GREEN, 1);
    sg_num_el(36, 30, kills, 3, C_YELLOW);
    sg_text_el(8, 35, "ONDA", C_GREEN, 1);
    sg_num_el(36, 35, wave_no, 2, C_YELLOW);
    sg_text_el(8, 42, "FOGO VOLTA", C_GREEN, 1);
#else
    rect_fast(12, 48, 104, 92, C_GREEN);
    rect_fast(14, 50, 100, 88, C_SKY);
    draw_text_c(58, "FIM DE JOGO", C_RED, 2);
    draw_text_c(56, "FIM DE JOGO", C_YELLOW, 2);
    draw_text(24, 78, "PONTOS", C_GREEN, 1);
    draw_num(56, 78, score, 5, C_YELLOW);
    draw_text(24, 88, "ABATES", C_GREEN, 1);
    draw_num(56, 88, kills, 3, C_YELLOW);
    draw_text(24, 98, "ONDA", C_GREEN, 1);
    draw_num(56, 98, wave_no, 2, C_YELLOW);
    if (score >= hi_score && score > 0)
        draw_text_c(112, "NOVO RECORDE!", C_RED, 1);
    draw_text_c(124, "FOGO VOLTA", C_GREEN, 1);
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
