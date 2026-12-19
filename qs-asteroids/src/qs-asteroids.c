/*
 * QS ASTEROIDS MC-1000 - conversao para o CCE MC-1000
 * ---------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras classicas do Asteroids (arcade da
 * Atari; no Sinclair ZX81, o QS Asteroids da Quicksilva):
 * nave que gira em 16 direcoes com impulso e inercia num
 * campo que envolve nas bordas, asteroides grandes que se
 * partem em medios e pequenos, OVNI ocasional que atira,
 * hiperespaco, vidas, fases e placar. Nenhuma ROM foi
 * baixada e nenhum codigo, grafico ou som original foi
 * copiado; desenhos vetoriais e sons sao originais, feitos
 * para o hardware do MC-1000 a partir de descricoes
 * publicas das regras.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor reaproveitado dos portes anteriores do conjunto
 * ZX 81 - MC 1000 (Galaxians/QS Scramble MC-1000):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de
 *    variaveis 0x0100-0x01FF reinicializada na partida,
 *    placar espelhado em MC_SCOREA/MC_SCOREB e IRQ da ROM
 *    NAO encadeada; tick proprio de 368 Hz.
 *  - Duas versoes do mesmo fonte (-DVIDEO_RG6=0/1), mesma
 *    logica e mesmas coordenadas logicas 128x192:
 *    FIEL MONOCROMATICA em RG6 (256x192, branco sobre
 *    preto, porta 0x80 = 0x9E, CSS=1), como o vetorial do
 *    arcade e a tela do ZX81: cada pixel logico vira 2
 *    pixels RG6 e tudo e contorno branco; e COLORIDA em
 *    CG6 (128x192, 4 cores, porta 0x80 = 0x98, CSS=0
 *    verde/amarelo/azul/vermelho; sem preto no CG6, o ceu
 *    e azul, asteroides verdes, nave amarela, OVNI e
 *    tiros vermelhos).
 *  - Desenho incremental vetorial: cada entidade e apagada
 *    redesenhando suas linhas na cor do fundo na posicao
 *    anterior e desenhada na nova; nada de apagar a tela
 *    por quadro. Entidades perto da borda tambem sao
 *    desenhadas do outro lado (o campo envolve).
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura.
 *    Joystick 1 em paralelo a linha Y1 (cima=I, baixo=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe
 *    o modo: fogo = joystick; M/espaco = teclado
 *    (O/P gira, Q impulso, M/espaco atira, A hiperespaco;
 *    no joystick, cima impulso e baixo hiperespaco).
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#ifndef VIDEO_RG6
#define VIDEO_RG6 0
#endif
#if VIDEO_RG6
#define VIDEO_PORT 0x9E         /* RG6, CSS=1 branco/preto */
#define BG_BYTE    0x00
#else
#define VIDEO_PORT 0x98         /* CG6, CSS=0 verde/amarelo/azul/vermelho */
#define BG_BYTE    0xAA
#endif

#define COL_GREEN   0
#define COL_YELLOW  1
#define COL_BLUE    2           /* fundo: azul CG6 / preto RG6 */
#define COL_RED     3

#define HUD_H       14
#define PLAY_H      (192 - HUD_H)
#define MAX_AST     14
#define MAX_BUL     4
#define MAX_PART    3

#if VIDEO_RG6
/* RG6: coordenadas logicas 128x192, cada pixel logico = 2 px
 * RG6 (256x192); cor COL_BLUE = preto, qualquer outra = branco.
 * plot em assembly (o desenho vetorial chama plot milhares de
 * vezes por quadro; em C o quadro ficava lento demais). */
static void plot(int x, int y, unsigned char c);
#asm
_plot:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor
    ld (plot_c),a
    ld l,(ix+6)         ; y
    ld h,(ix+7)
    ld (plot_y),hl
    ld l,(ix+8)         ; x
    ld h,(ix+9)
    ld (plot_x),hl
    pop ix
plot_core:
    ld hl,(plot_y)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 192
    ret nc
    ld hl,(plot_x)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 128
    ret nc
    ld (rplot_xb),a
    ld hl,(plot_y)
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(rplot_xb)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld a,(rplot_xb)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,3
    inc b
rplot_shift:
    dec b
    jr z,rplot_done
    sla a
    jr rplot_shift
rplot_done:
    ld b,a              ; mascara
    ld a,(plot_c)
    cp 2                ; COL_BLUE = preto
    jr z,rplot_clear
    ld a,b
    or (hl)
    ld (hl),a
    ret
rplot_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
    ret
plot_x: dw 0
plot_y: dw 0
plot_c: db 0
rplot_xb: db 0
#endasm

static void rect_fast(int x, int y, int w, int h, unsigned char c)
{
    int bx0, bx1, b, r;
    unsigned char m0, m1;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
    bx0 = x >> 2;
    bx1 = (x + w - 1) >> 2;
    m0 = (unsigned char)(0xFF >> ((x & 3) * 2));
    m1 = (unsigned char)(0xFF << (6 - ((x + w - 1) & 3) * 2));
    for (r = 0; r < h; r++) {
        unsigned char *p = (unsigned char *)
            (0x8000 + (y + r) * 32 + bx0);
        for (b = bx0; b <= bx1; b++, p++) {
            unsigned char m = 0xFF;
            if (b == bx0) m &= m0;
            if (b == bx1) m &= m1;
            if (c == COL_BLUE)
                *p &= (unsigned char)~m;
            else
                *p |= m;
        }
    }
}
#else
static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);

/* plot/rect/rect_fast em assembly, reaproveitados do Freeway v2 */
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
plot_x: dw 0
plot_y: dw 0
plot_c: db 0

rect_set_pat:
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
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    input_fire_key = 0;
    if (scan_line(0xDF) & 0x02) input_fire_key = 1;    /* M */
    if (scan_line(0xEF) & 0x08) input_fire_key = 1;    /* espaco */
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


/* ---------------- fonte 3x5 original ---------------- */
struct glyph { char ch; unsigned char rows[5]; };
static const struct glyph font[] = {
    {' ', {0,0,0,0,0}},
    {'0', {7,5,5,5,7}}, {'1', {2,6,2,2,7}}, {'2', {7,1,7,4,7}},
    {'3', {7,1,3,1,7}}, {'4', {5,5,7,1,1}}, {'5', {7,4,7,1,7}},
    {'6', {7,4,7,5,7}}, {'7', {7,1,2,2,2}}, {'8', {7,5,7,5,7}},
    {'9', {7,5,7,1,7}},
    {'A', {2,5,7,5,5}}, {'B', {6,5,6,5,6}}, {'C', {3,4,4,4,3}},
    {'D', {6,5,5,5,6}}, {'E', {7,4,6,4,7}}, {'F', {7,4,6,4,4}},
    {'G', {3,4,5,5,3}}, {'H', {5,5,7,5,5}}, {'I', {7,2,2,2,7}},
    {'J', {3,1,1,5,2}}, {'L', {4,4,4,4,7}},
    {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}}, {'O', {2,5,5,5,2}},
    {'P', {6,5,6,4,4}}, {'Q', {3,5,5,6,3}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'U', {5,5,5,5,7}},
    {'V', {5,5,5,5,2}}, {'Y', {5,5,2,2,2}}, {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}},
    {0, {0,0,0,0,0}}
};

static void draw_text(int x, int y, const char *s, unsigned char c,
                      int scale)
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

static void draw_text_c(int y, const char *s, unsigned char c, int scale)
{
    draw_text((128 - ((int)strlen(s) * 4 * scale - scale)) >> 1,
              y, s, c, scale);
}

static void draw_num(int x, int y, unsigned int value, int digits,
                     unsigned char c)
{
    char buf[7];
    int i;
    for (i = digits - 1; i >= 0; i--) {
        buf[i] = (char)('0' + value % 10);
        value /= 10;
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c, 1);
}

/* linha de Bresenham em assembly (vetores da nave,
 * asteroides e OVNI): o desenho chama plot a cada pixel,
 * em C o quadro ficava lento demais nas duas versoes. */
static const unsigned char video_rg6 = VIDEO_RG6;
static void draw_line(int x0, int y0, int x1, int y1,
                      unsigned char c);
#asm
_draw_line:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (plot_c),a
    ld l,(ix+6)
    ld h,(ix+7)
    ld (ly1),hl
    ld l,(ix+8)
    ld h,(ix+9)
    ld (lx1),hl
    ld l,(ix+10)
    ld h,(ix+11)
    ld (ly0),hl
    ld l,(ix+12)
    ld h,(ix+13)
    ld (lx0),hl
    pop ix
dl_setup:
    ; tabelas mascara/padrao por posicao no byte (0..3),
    ; remontadas so quando a cor muda
    ld a,(plot_c)
    ld b,a
    ld a,(dl_last_c)
    cp b
    jp z,dl_tables_done
    ld a,b
    ld (dl_last_c),a
    xor a
    ld (dl_i),a
    ld a,6
    ld (dl_shift),a
dl_tabloop:
    ld a,(dl_shift)
    or a
    ld a,3
    jr z,dl_maskdone
    ld b,a
    ld a,(dl_shift)
    ld b,a
    ld a,3
dl_maskshift:
    sla a
    djnz dl_maskshift
dl_maskdone:
    ld (dl_mask),a
    ld hl,dl_tab
    ld a,(dl_i)
    add a,a
    ld e,a
    ld d,0
    add hl,de
    ld a,(dl_mask)
    ld (hl),a
    ; padrao: RG6 preto=0/branco=mascara; CG6 cor<<shift
    ld a,(_video_rg6)
    or a
    jr z,dl_patcg
    ld a,(plot_c)
    cp 2
    jr z,dl_patzero
    ld a,(dl_mask)
    jr dl_patstore
dl_patzero:
    xor a
    jr dl_patstore
dl_patcg:
    ld a,(dl_shift)
    or a
    ld a,(plot_c)
    jr z,dl_patstore
    ld b,a
    ld a,(dl_shift)
    ld b,a
    ld a,(plot_c)
dl_patshift:
    sla a
    djnz dl_patshift
dl_patstore:
    ld (dl_pat_tmp),a
    ld hl,dl_tab
    ld a,(dl_i)
    add a,a
    inc a
    ld e,a
    ld d,0
    add hl,de
    ld a,(dl_pat_tmp)
    ld (hl),a
    ld a,(dl_shift)
    sub 2
    ld (dl_shift),a
    ld a,(dl_i)
    inc a
    ld (dl_i),a
    cp 4
    jr nz,dl_tabloop
dl_tables_done:
    ; dx = abs(x1-x0), sx
    ld hl,(lx1)
    ld de,(lx0)
    or a
    sbc hl,de
    ld de,1
    bit 7,h
    jr z,dl_dxpos
    ld de,-1
    ld a,h
    cpl
    ld h,a
    ld a,l
    cpl
    ld l,a
    inc hl
dl_dxpos:
    ld (ldx),hl
    ld (lsx),de
    ; dy = abs(y1-y0), sy
    ld hl,(ly1)
    ld de,(ly0)
    or a
    sbc hl,de
    ld de,1
    bit 7,h
    jr z,dl_dypos
    ld de,-1
    ld a,h
    cpl
    ld h,a
    ld a,l
    cpl
    ld l,a
    inc hl
dl_dypos:
    ld (ldy),hl
    ld (lsy),de
    ld hl,(lsy)
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld (lsy32),hl
    ; err = dx - dy
    ld hl,(ldx)
    ld de,(ldy)
    or a
    sbc hl,de
    ld (lerr),hl
    ; contador de pixels = max(dx,dy)+1 (linhas do jogo < 64)
    ld hl,(ldx)
    ld de,(ldy)
    or a
    sbc hl,de
    jr c,dl_cnt_dy
    ld hl,(ldx)
    jr dl_cnt_done
dl_cnt_dy:
    ld hl,(ldy)
dl_cnt_done:
    inc hl
    ld a,l
    ld (dl_count),a
    ; ponteiro VRAM incremental (iy), tabela (ix), x=bc, y=de,
    ; erro=hl; ix/iy salvos para o chamador
    push ix
    push iy
    ld a,(lx0)
    and 3
    ld (dl_bitpos),a
    add a,a
    ld e,a
    ld d,0
    ld ix,dl_tab
    add ix,de
    ld hl,(lx0)
    sra h
    rr l
    sra h
    rr l
    ex de,hl
    ld hl,(ly0)
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,de
    ld de,$8000
    add hl,de
    push hl
    pop iy
    ld bc,(lx0)
    ld de,(ly0)
    ld hl,(lerr)
dl_loop:
    ; plot se dentro da tela (bc=x, de=y, hl=erro)
    ld a,b
    or a
    jr nz,dl_skip
    ld a,c
    cp 128
    jr nc,dl_skip
    ld a,d
    or a
    jr nz,dl_skip
    ld a,e
    cp 192
    jr nc,dl_skip
    ld a,(ix+0)
    cpl
    and (iy+0)
    or (ix+1)
    ld (iy+0),a
dl_skip:
    ld a,(dl_count)
    dec a
    ld (dl_count),a
    jr nz,dl_step
    pop iy
    pop ix
    ret
dl_step:
    push hl
    add hl,hl
    ld (le2),hl
    pop hl
    ; if e2 > -dy: err -= dy; x += sx
    push hl
    push de
    ld hl,(le2)
    ld de,(ldy)
    add hl,de
    ld a,h
    pop de
    pop hl
    bit 7,a
    jr nz,dl_nox
    push hl
    push de
    ld hl,(le2)
    ld de,(ldy)
    add hl,de
    ld a,h
    or l
    pop de
    pop hl
    jr z,dl_nox
    push de
    ld de,(ldy)
    or a
    sbc hl,de
    pop de
    ld a,(lsx)
    bit 7,a
    jr nz,dl_xneg
    inc bc
    ld a,(dl_bitpos)
    inc a
    cp 4
    jr nz,dl_xstore
    xor a
    inc iy
    ld (dl_bitpos),a
    push de
    ld de,-6
    add ix,de
    pop de
    jr dl_nox
dl_xneg:
    dec bc
    ld a,(dl_bitpos)
    dec a
    cp $FF
    jr nz,dl_xstore
    ld a,3
    dec iy
    ld (dl_bitpos),a
    push de
    ld de,6
    add ix,de
    pop de
    jr dl_nox
dl_xstore:
    ld (dl_bitpos),a
    ld a,(lsx)
    bit 7,a
    jr nz,dl_ixdec
    inc ix
    inc ix
    jr dl_nox
dl_ixdec:
    dec ix
    dec ix
dl_nox:
    ; if e2 < dx: err += dx; y += sy
    push hl
    push de
    ld hl,(ldx)
    ld de,(le2)
    or a
    sbc hl,de
    ld a,h
    or l
    ld (dl_tmp),a
    ld a,h
    pop de
    pop hl
    bit 7,a
    jp nz,dl_loop
    ld a,(dl_tmp)
    or a
    jp z,dl_loop
    push de
    ld de,(ldx)
    add hl,de
    pop de
    ld a,(lsy)
    bit 7,a
    jr nz,dl_yneg
    inc de
    jr dl_ystore
dl_yneg:
    dec de
dl_ystore:
    push de
    ld de,(lsy32)
    add iy,de
    pop de
    jp dl_loop
lx0: dw 0
ly0: dw 0
lx1: dw 0
ly1: dw 0
ldx: dw 0
ldy: dw 0
lsx: dw 0
lsy: dw 0
lsy32: dw 0
lerr: dw 0
le2: dw 0
dl_tab: db 0,0,0,0,0,0,0,0
dl_i: db 0
dl_shift: db 0
dl_mask: db 0
dl_pat_tmp: db 0
dl_bitpos: db 0
dl_count: db 0
dl_tmp: db 0
dl_last_c: db $FF
#endasm

/* ---------------- som (AY-3-8910), efeitos originais ----------
 * Canal A: tons. Ruido no canal C: explosoes/impulso. Mixer
 * 0x5C: IOA saida (bit6=1), IOB entrada (bit7=0), tom A
 * ligado, tons B/C desligados, ruido so no C. A varredura
 * da matriz reescreve este mesmo valor no reg7. */
static unsigned char sfx_frames;
static unsigned char sfx_kind; /*1 tiro 2 explosao pequena
    3 explosao grande/morte 4 OVNI 5 vida extra 6 fase
    6 fase/hiperespaco*/

static void ay_write(unsigned char reg, unsigned char val)
{
    z80_outp(0x20, reg);
    z80_outp(0x60, val);
}

static void ay_tone(int period, int vol)
{
    ay_write(0, (unsigned char)(period & 0xFF));
    ay_write(1, (unsigned char)((period >> 8) & 0x0F));
    ay_write(8, (unsigned char)vol);
}

static void ay_noise(int period, int vol)
{
    ay_write(6, (unsigned char)(period & 0x1F));
    ay_write(10, (unsigned char)vol);
}

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    ay_tone(0, 0);
    ay_write(9, 0);
    ay_write(10, 0);
    ay_noise(16, 0);
    (void)i;
    sfx_frames = 0;
}

static void sound_off(void)
{
    ay_tone(0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

static const unsigned char sfx_len[7] =
    {0, 6, 14, 30, 18, 48, 36};
static const int sfx_base[7] =
    {0, 220, 420, 560, 320, 255, 191};
static const signed char sfx_step[7] =
    {0, -28, 18, -12, -8, 4, 4};

static void sfx_start(int kind)
{
    /* explosao grande nao e cortada pelo tiro */
    if (sfx_frames > 0 && sfx_kind == 3 &&
        kind == 1)
        return;
    sfx_kind = (unsigned char)kind;
    sfx_frames = sfx_len[kind];
}

static void sfx_tick(int dt)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames -= dt;
    if (sfx_frames <= 0) {
        ay_tone(0, 0);
        ay_noise(16, 0);
    } else {
        ay_tone(sfx_base[sfx_kind] +
                   sfx_step[sfx_kind] * sfx_frames, 11);
        if (sfx_kind == 2 || sfx_kind == 3)
            ay_noise(9, sfx_kind == 3 ? 13 : 10);
    }
}


/* ---------------- estado exposto (smoke le pelo .map) -------- */
int game_state;                 /* 0 titulo 1 jogando 2 fim */
int player_x, player_y;         /* nave, px */
int ship_fx, ship_fy;           /* nave, 1/16 px */
int ship_vx, ship_vy;           /* 1/16 px por passo */
int ship_angle;                 /* 0..15, 0 = para cima */
unsigned int score;
int lives;
int fase;
int invuln;
int asteroids_alive;
int kills;                      /* asteroides destruidos */
int splits;                     /* vezes que um se partiu */
int shots_fired;
int ufo_kills;
int hypers;                     /* hiperespacos usados */
int deaths;
int ast_fx[MAX_AST], ast_fy[MAX_AST];
signed char ast_vx[MAX_AST], ast_vy[MAX_AST];
unsigned char ast_on[MAX_AST];
unsigned char ast_size[MAX_AST];        /* 3 grande 2 medio 1 pequeno */
int bul_fx[MAX_BUL], bul_fy[MAX_BUL];
unsigned char bul_on[MAX_BUL];
unsigned char ufo_on;
unsigned char ufo_small;
int ufo_fx, ufo_fy, ufo_vx;
int ufo_timer;

static unsigned int hi_score;
static unsigned int rng_state;
static unsigned char frame_no;
static unsigned char drawn_fase;
static int next_extra;
static unsigned char fire_cool, rotate_cool, hyper_cool;
static unsigned char prev_input;
static unsigned char thrusting;
static signed char bul_vx[MAX_BUL], bul_vy[MAX_BUL];
static unsigned char bul_life[MAX_BUL];
static int ufo_vy;
static int ufo_shoot_cool;
static int ufo_zig;
static unsigned char ast_shape[MAX_AST];
static unsigned char ast_rot[MAX_AST];
static signed char ast_spin[MAX_AST];
static unsigned char ast_spin_t[MAX_AST];
static int part_fx[MAX_PART], part_fy[MAX_PART];
static signed char part_vx[MAX_PART], part_vy[MAX_PART];
static unsigned char part_life[MAX_PART];
static unsigned char star_x[10], star_y[10];

/* estado desenhado no quadro anterior (apagar incremental) */
static unsigned char d_ship_x, d_ship_y, d_ship_angle;
static unsigned char d_ship_on, d_flame;
static unsigned char d_ast_x[MAX_AST], d_ast_y[MAX_AST];
static unsigned char d_ast_on[MAX_AST], d_ast_size[MAX_AST];
static unsigned char d_ast_shape[MAX_AST], d_ast_rot[MAX_AST];
static unsigned char d_bul_x[MAX_BUL], d_bul_y[MAX_BUL];
static unsigned char d_bul_on[MAX_BUL];
static unsigned char d_ufo_x, d_ufo_y;
static unsigned char d_ufo_on, d_ufo_small;
static unsigned char d_ubul_x, d_ubul_y;
static unsigned char d_ubul_on;
static int ubul_fx, ubul_fy;
static signed char ubul_vx, ubul_vy;
static unsigned char ubul_on, ubul_life;
static unsigned char d_part_x[MAX_PART], d_part_y[MAX_PART];
static unsigned char d_part_on[MAX_PART];
static unsigned char d_ship_vis;

/* direcoes 0..15 (0 = cima, sentido horario), escala 32 */
static const signed char dir_x[16] =
    {0, 12, 23, 30, 32, 30, 23, 12, 0, -12, -23, -30, -32, -30, -23, -12};
static const signed char dir_y[16] =
    {-32, -30, -23, -12, 0, 12, 23, 30, 32, 30, 23, 12, 0, -12, -23, -30};
/* raio de cada asteroide por tamanho; forma irregular /8 */
static const unsigned char ast_radius[4] = {0, 4, 7, 11};
static const unsigned char ast_form[3][8] = {
    {8, 6, 8, 5, 7, 8, 6, 7},
    {6, 8, 5, 8, 6, 7, 8, 5},
    {7, 5, 7, 8, 5, 6, 8, 6}
};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

/* divisao por potencia de 2 truncando p/ zero, sem a
 * biblioteca de divisao com sinal do sccz80 (tamanho) */
static int ashr(int v, int n)
{
    if (v >= 0)
        return v >> n;
    return -((-v) >> n);
}

static void mirror_score(void)
{
    {
        unsigned int d = score / 10;
        *(volatile unsigned char *)0x0123 =
            (unsigned char)(d > 255 ? 255 : d);
        d = hi_score / 10;
        *(volatile unsigned char *)0x0124 =
            (unsigned char)(d > 255 ? 255 : d);
    }
}

static int hud_score;
static unsigned char hud_lives, hud_fase;

static void draw_hud(int force)
{
    int i;
    if (force) {
        rect_fast(0, 0, 128, HUD_H, COL_BLUE);
        rect_fast(0, HUD_H - 1, 128, 1, COL_GREEN);
        draw_text(2, 2, "PONTOS", COL_GREEN, 1);
        draw_text(66, 2, "FASE", COL_GREEN, 1);
        draw_text(98, 2, "VIDAS", COL_GREEN, 1);
        hud_score = -1;
        hud_lives = hud_fase = 255;
    }
    if ((int)score != hud_score) {
        hud_score = (int)score;
        rect_fast(28, 2, 24, 5, COL_BLUE);
        draw_num(28, 2, score, 6, COL_YELLOW);
        mirror_score();
    }
    if ((unsigned char)fase != hud_fase) {
        hud_fase = (unsigned char)fase;
        rect_fast(84, 2, 8, 5, COL_BLUE);
        draw_num(84, 2, (unsigned int)fase, 2, COL_YELLOW);
    }
    if ((unsigned char)lives != hud_lives) {
        hud_lives = (unsigned char)lives;
        rect_fast(98, 8, 28, 5, COL_BLUE);
        for (i = 0; i < lives - 1 && i < 5; i++) {
            rect_fast(98 + i * 6, 8, 4, 4, COL_YELLOW);
        }
    }
}

static void add_score(int points)
{
    score += (unsigned int)points;
    if (score > 60000U)
        score = 60000U;
    if ((int)score >= next_extra) {
        next_extra += 10000;
        if (lives < 6) {
            lives++;
            sfx_start(5);               /* vida extra */
        }
    }
}

static void init_stars(void)
{
    unsigned int s = 24680U;
    int i;
    for (i = 0; i < 10; i++) {
        s = s * 25173U + 13849U;
        star_x[i] = (unsigned char)((s >> 8) & 127);
        s = s * 25173U + 13849U;
        star_y[i] = (unsigned char)(HUD_H + ((s >> 8) & 127) + ((s >> 12) & 31));
    }
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 10; i++) {
        plot(star_x[i], star_y[i],
             (unsigned char)((i & 3) == 0 ? COL_RED :
                             (i & 3) == 1 ? COL_YELLOW : COL_GREEN));
    }
}

static void draw_scene(void)
{
    memset((void *)(0x8000 + HUD_H * 32), BG_BYTE, PLAY_H * 32);
    draw_stars();
    d_ship_on = 0;
    d_ship_vis = 0;
    d_ufo_on = 0;
    d_ubul_on = 0;
    memset(d_ast_on, 0, sizeof(d_ast_on));
    memset(d_bul_on, 0, sizeof(d_bul_on));
    memset(d_part_on, 0, sizeof(d_part_on));
}

/* ---------- desenho vetorial das entidades ---------- */
static void ship_point(int cx, int cy, int angle, int lx, int ly,
                       int *ox, int *oy)
{
    int fx = dir_x[angle], fy = dir_y[angle];
    int rx = dir_x[(angle + 4) & 15], ry = dir_y[(angle + 4) & 15];
    *ox = cx + ashr(rx * lx - fx * ly, 5);
    *oy = cy + ashr(ry * lx - fy * ly, 5);
}

static void draw_ship_at(int cx, int cy, int angle, int flame,
                         unsigned char c)
{
    int nx, ny, lx, ly, rx, ry, tx, ty;
    ship_point(cx, cy, angle, 0, -7, &nx, &ny);
    ship_point(cx, cy, angle, 5, 5, &rx, &ry);
    ship_point(cx, cy, angle, 0, 2, &tx, &ty);
    ship_point(cx, cy, angle, -5, 5, &lx, &ly);
    draw_line(nx, ny, rx, ry, c);
    draw_line(rx, ry, tx, ty, c);
    draw_line(tx, ty, lx, ly, c);
    draw_line(lx, ly, nx, ny, c);
    if (flame) {
        int ex, ey;
        ship_point(cx, cy, angle, 0, 10, &ex, &ey);
        draw_line(tx, ty, ex, ey,
                  c == COL_BLUE ? COL_BLUE : COL_RED);
    }
}

static void draw_ast_at(int cx, int cy, int size, int shape,
                        int rot, unsigned char c);
#asm
_draw_ast_at:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (da_c),a
    ld a,(ix+6)
    ld (da_rot),a
    ld a,(ix+8)
    ld (da_shape),a
    ld a,(ix+10)
    ld (da_size),a
    ld l,(ix+12)
    ld h,(ix+13)
    ld (da_cy),hl
    ld l,(ix+14)
    ld h,(ix+15)
    ld (da_cx),hl
    pop ix
    ; raio base e ponteiro da forma
    ld a,(da_size)
    ld e,a
    ld d,0
    ld hl,_ast_radius
    add hl,de
    ld a,(hl)
    ld (da_base),a
    ld a,(da_shape)
    add a,a
    add a,a
    add a,a
    ld e,a
    ld d,0
    ld hl,_ast_form
    add hl,de
    ld (da_form),hl
    xor a
    ld (da_i),a
    call da_vertex
    ld hl,(da_px)
    ld (da_fx),hl
    ld (da_vx),hl
    ld hl,(da_py)
    ld (da_fy),hl
    ld (da_vy),hl
da_loop:
    ld a,(da_i)
    inc a
    ld (da_i),a
    cp 9
    ret z
    and 7
    ld (da_idx),a
    call da_vertex
    ld hl,(da_vx)
    ld (lx0),hl
    ld hl,(da_vy)
    ld (ly0),hl
    ld hl,(da_px)
    ld (lx1),hl
    ld (da_vx),hl
    ld hl,(da_py)
    ld (ly1),hl
    ld (da_vy),hl
    ld a,(da_c)
    ld (plot_c),a
    call dl_setup
    jr da_loop
; vertice da_idx (0 na primeira chamada, via da_i=0)
da_vertex:
    ld a,(da_i)
    or a
    jr nz,da_vidx
    xor a
    ld (da_idx),a
da_vidx:
    ; r = base * forma[idx] >> 3
    ld hl,(da_form)
    ld a,(da_idx)
    ld e,a
    ld d,0
    add hl,de
    ld b,(hl)           ; forma
    ld a,(da_base)
    ld e,a
    ld d,0
    ld hl,0
da_rmul:
    add hl,de
    djnz da_rmul
    srl h
    rr l
    srl h
    rr l
    srl h
    rr l
    ld a,l
    ld (da_r),a
    ; ang = (rot + idx*2) & 15
    ld a,(da_idx)
    add a,a
    ld b,a
    ld a,(da_rot)
    add a,b
    and 15
    ld (da_ang),a
    ; px = cx + ashr(dir_x[ang]*r,5)
    ld e,a
    ld d,0
    ld hl,_dir_x
    add hl,de
    ld a,(hl)
    call da_off
    ld de,(da_cx)
    add hl,de
    ld (da_px),hl
    ; py = cy + ashr(dir_y[ang]*r,5)
    ld a,(da_ang)
    ld e,a
    ld d,0
    ld hl,_dir_y
    add hl,de
    ld a,(hl)
    call da_off
    ld de,(da_cy)
    add hl,de
    ld (da_py),hl
    ret
; hl = ashr(a * da_r, 5), a com sinal
da_off:
    ld e,a
    ld d,0
    bit 7,a
    jr z,da_offpos
    ld d,$FF
da_offpos:
    ld hl,0
    ld a,(da_r)
    or a
    ret z
    ld b,a
da_offmul:
    add hl,de
    djnz da_offmul
    ld b,5
da_offshr:
    sra h
    rr l
    djnz da_offshr
    ret
da_cx: dw 0
da_cy: dw 0
da_fx: dw 0
da_fy: dw 0
da_vx: dw 0
da_vy: dw 0
da_px: dw 0
da_py: dw 0
da_form: dw 0
da_c: db 0
da_rot: db 0
da_shape: db 0
da_size: db 0
da_base: db 0
da_i: db 0
da_idx: db 0
da_r: db 0
da_ang: db 0
#endasm

static void draw_ufo_at(int cx, int cy, int small, unsigned char c)
{
    int w = small ? 5 : 8;
    int h = small ? 2 : 3;
    draw_line(cx - w, cy, cx - (w >> 1), cy - h, c);
    draw_line(cx - (w >> 1), cy - h, cx + (w >> 1), cy - h, c);
    draw_line(cx + (w >> 1), cy - h, cx + w, cy, c);
    draw_line(cx + w, cy, cx + (w >> 1), cy + h, c);
    draw_line(cx + (w >> 1), cy + h, cx - (w >> 1), cy + h, c);
    draw_line(cx - (w >> 1), cy + h, cx - w, cy, c);
    draw_line(cx - (w >> 1), cy - h, cx, cy - h - 3, c);
    draw_line(cx, cy - h - 3, cx + (w >> 1), cy - h, c);
}

/* desenha tambem do outro lado quando perto da borda (envolve) */
static void draw_ship_wrap(int cx, int cy, int angle, int flame,
                           unsigned char c)
{
    draw_ship_at(cx, cy, angle, flame, c);
    if (cx < 12) draw_ship_at(cx + 128, cy, angle, flame, c);
    if (cx > 115) draw_ship_at(cx - 128, cy, angle, flame, c);
    if (cy < HUD_H + 12) draw_ship_at(cx, cy + PLAY_H, angle, flame, c);
    if (cy > 179) draw_ship_at(cx, cy - PLAY_H, angle, flame, c);
}

static void draw_ast_wrap(int cx, int cy, int size, int shape,
                          int rot, unsigned char c)
{
    draw_ast_at(cx, cy, size, shape, rot, c);
    if (cx < 14) draw_ast_at(cx + 128, cy, size, shape, rot, c);
    if (cx > 113) draw_ast_at(cx - 128, cy, size, shape, rot, c);
    if (cy < HUD_H + 14)
        draw_ast_at(cx, cy + PLAY_H, size, shape, rot, c);
    if (cy > 177) draw_ast_at(cx, cy - PLAY_H, size, shape, rot, c);
}

static void erase_movers(void)
{
    int i;
    if (d_ship_on && d_ship_vis)
        draw_ship_wrap(d_ship_x, d_ship_y, d_ship_angle,
                       d_flame, COL_BLUE);
    for (i = 0; i < MAX_AST; i++)
        if (d_ast_on[i])
            draw_ast_wrap(d_ast_x[i], d_ast_y[i], d_ast_size[i],
                          d_ast_shape[i], d_ast_rot[i], COL_BLUE);
    for (i = 0; i < MAX_BUL; i++)
        if (d_bul_on[i])
            rect_fast(d_bul_x[i], d_bul_y[i], 2, 2, COL_BLUE);
    if (d_ufo_on)
        draw_ufo_at(d_ufo_x, d_ufo_y, d_ufo_small, COL_BLUE);
    if (d_ubul_on)
        rect_fast(d_ubul_x, d_ubul_y, 2, 2, COL_BLUE);
    for (i = 0; i < MAX_PART; i++)
        if (d_part_on[i])
            plot(d_part_x[i], d_part_y[i], COL_BLUE);
}

static void draw_movers(void)
{
    int i;
    draw_stars();
    for (i = 0; i < MAX_AST; i++) {
        d_ast_on[i] = ast_on[i];
        if (ast_on[i]) {
            d_ast_x[i] = ast_fx[i] >> 4;
            d_ast_y[i] = ast_fy[i] >> 4;
            d_ast_size[i] = ast_size[i];
            d_ast_shape[i] = ast_shape[i];
            d_ast_rot[i] = ast_rot[i];
            draw_ast_wrap(d_ast_x[i], d_ast_y[i], ast_size[i],
                          ast_shape[i], ast_rot[i], COL_GREEN);
        }
    }
    d_ufo_on = ufo_on;
    if (ufo_on) {
        d_ufo_x = ufo_fx >> 4;
        d_ufo_y = ufo_fy >> 4;
        d_ufo_small = ufo_small;
        draw_ufo_at(d_ufo_x, d_ufo_y, ufo_small, COL_RED);
    }
    for (i = 0; i < MAX_BUL; i++) {
        d_bul_on[i] = bul_on[i];
        if (bul_on[i]) {
            d_bul_x[i] = bul_fx[i] >> 4;
            d_bul_y[i] = bul_fy[i] >> 4;
            rect_fast(d_bul_x[i], d_bul_y[i], 2, 2, COL_RED);
        }
    }
    d_ubul_on = ubul_on;
    if (ubul_on) {
        d_ubul_x = ubul_fx >> 4;
        d_ubul_y = ubul_fy >> 4;
        rect_fast(d_ubul_x, d_ubul_y, 2, 2, COL_YELLOW);
    }
    for (i = 0; i < MAX_PART; i++) {
        d_part_on[i] = part_life[i] > 0 ? 1 : 0;
        if (part_life[i] > 0) {
            d_part_x[i] = part_fx[i] >> 4;
            d_part_y[i] = part_fy[i] >> 4;
            plot(d_part_x[i], d_part_y[i], COL_YELLOW);
        }
    }
    /* nave piscando enquanto invencivel */
    d_ship_on = 1;
    d_ship_x = player_x;
    d_ship_y = player_y;
    d_ship_angle = ship_angle;
    d_flame = thrusting && (frame_no & 1) ? 1 : 0;
    d_ship_vis = (invuln <= 0 || (frame_no & 2)) ? 1 : 0;
    if (d_ship_vis)
        draw_ship_wrap(player_x, player_y, ship_angle,
                       d_flame, COL_YELLOW);
    else
        d_flame = 0;
}

/* ---------- mundo ---------- */
static int wrap_fx(int fx)
{
    if (fx < 0) fx += 128 * 16;
    if (fx >= 128 * 16) fx -= 128 * 16;
    return fx;
}

static int wrap_fy(int fy)
{
    if (fy < HUD_H * 16) fy += PLAY_H * 16;
    if (fy >= 192 * 16) fy -= PLAY_H * 16;
    return fy;
}

static int spawn_ast(int fx, int fy, int size)
{
    int i, ang, mag;
    for (i = 0; i < MAX_AST; i++)
        if (!ast_on[i])
            break;
    if (i >= MAX_AST)
        return -1;
    ang = rng() & 15;
    if (size == 3) mag = 12 + (rng() & 7);
    else if (size == 2) mag = 16 + (rng() & 7);
    else mag = 20 + (rng() & 15);
    if (fase > 1) {
        mag += fase - 1;
        if (mag > 36) mag = 36;
    }
    ast_on[i] = 1;
    ast_size[i] = (unsigned char)size;
    ast_fx[i] = wrap_fx(fx);
    ast_fy[i] = wrap_fy(fy);
    ast_vx[i] = ashr(dir_x[ang] * mag, 5);
    ast_vy[i] = ashr(dir_y[ang] * mag, 5);
    { int q = (rng() >> 3) & 3; ast_shape[i] = (unsigned char)(q == 3 ? 0 : q); }
    ast_rot[i] = (unsigned char)(rng() & 15);
    ast_spin[i] = (rng() & 1) ? 1 : -1;
    ast_spin_t[i] = 20;
    asteroids_alive++;
    return i;
}

static void spawn_particles(int fx, int fy, int n)
{
    int i, k;
    for (k = 0; k < n; k++) {
        int ang;
        for (i = 0; i < MAX_PART; i++)
            if (part_life[i] == 0)
                break;
        if (i >= MAX_PART)
            return;
        ang = rng() & 15;
        part_fx[i] = fx;
        part_fy[i] = fy;
        part_vx[i] = ashr(dir_x[ang] * (10 + (rng() & 15)), 5);
        part_vy[i] = ashr(dir_y[ang] * (10 + (rng() & 15)), 5);
        part_life[i] = (unsigned char)(14 + (rng() & 15));
    }
}

static void setup_phase(void)
{
    int i, n;
    for (i = 0; i < MAX_AST; i++)
        ast_on[i] = 0;
    for (i = 0; i < MAX_BUL; i++)
        bul_on[i] = 0;
    for (i = 0; i < MAX_PART; i++)
        part_life[i] = 0;
    ufo_on = 0;
    ubul_on = 0;
    ufo_timer = 700;
    ship_fx = 64 * 16;
    ship_fy = 103 * 16;
    ship_vx = 0;
    ship_vy = 0;
    ship_angle = 0;
    player_x = 64;
    player_y = 103;
    invuln = 75;
    fire_cool = 0;
    hyper_cool = 0;
    drawn_fase = (unsigned char)fase;
    asteroids_alive = 0;
    n = 3 + fase;
    if (n > 7) n = 7;
    for (i = 0; i < n; i++) {
        int x = rng() & 127;
        int y = HUD_H + (rng() & 127) + (rng() & 31);
        int dx = x - 64, dy = y - 103;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dx < 34 && dy < 34)         /* longe do centro */
            x = (x + 64) & 127;
        spawn_ast(x * 16, y * 16, 3);
    }
}

static int dist2_wrap(int ax, int ay, int bx, int by)
{
    int dx = ax - bx, dy = ay - by;
    if (dx > 64) dx -= 128;
    if (dx < -64) dx += 128;
    if (dy > 89) dy -= PLAY_H;
    if (dy < -89) dy += PLAY_H;
    return dx * dx + dy * dy;
}

static void kill_ast(int i)
{
    int size = ast_size[i];
    ast_on[i] = 0;
    asteroids_alive--;
    kills++;
    add_score(size == 3 ? 20 : size == 2 ? 50 : 100);
    spawn_particles(ast_fx[i], ast_fy[i], size == 1 ? 5 : 8);
    sfx_start(size == 3 ? 3 : 2);
    if (size > 1) {
        splits++;
        spawn_ast(ast_fx[i], ast_fy[i], size - 1);
        spawn_ast(ast_fx[i], ast_fy[i], size - 1);
    }
}

static void spawn_ufo(void)
{
    ufo_on = 1;
    ufo_small = fase >= 3 ? 1 : 0;
    if (rng() & 1) {
        ufo_fx = 2 * 16;
        ufo_vx = ufo_small ? 36 : 24;
    } else {
        ufo_fx = 125 * 16;
        ufo_vx = ufo_small ? -36 : -24;
    }
    ufo_fy = (HUD_H + 20 + (rng() & 127)) * 16;
    ufo_vy = 0;
    ufo_zig = 30;
    ufo_shoot_cool = 40;
    sfx_start(4);
}

static int update_step(int input)
{
    int i, b, hit = 0;

    /* girar */
    if (rotate_cool > 0)
        rotate_cool--;
    if (input & MOVE_LEFT) {
        if (rotate_cool <= 0) {
            ship_angle = (ship_angle + 15) & 15;
            rotate_cool = 2;
        }
    } else if (input & MOVE_RIGHT) {
        if (rotate_cool <= 0) {
            ship_angle = (ship_angle + 1) & 15;
            rotate_cool = 2;
        }
    } else
        rotate_cool = 0;

    /* impulso com inercia e atrito leve */
    thrusting = (input & MOVE_UP) ? 1 : 0;
    if (thrusting) {
        ship_vx += ashr(dir_x[ship_angle], 3);
        ship_vy += ashr(dir_y[ship_angle], 3);
    }
    ship_vx -= ashr(ship_vx, 5);
    ship_vy -= ashr(ship_vy, 5);
    if (ship_vx > 56) ship_vx = 56;
    if (ship_vx < -56) ship_vx = -56;
    if (ship_vy > 56) ship_vy = 56;
    if (ship_vy < -56) ship_vy = -56;
    ship_fx = wrap_fx(ship_fx + ship_vx);
    ship_fy = wrap_fy(ship_fy + ship_vy);
    player_x = ship_fx >> 4;
    player_y = ship_fy >> 4;

    /* hiperespaco: some e reaparece, com recarga */
    if (hyper_cool > 0)
        hyper_cool--;
    if ((input & MOVE_DOWN) && !(prev_input & MOVE_DOWN) &&
        hyper_cool <= 0) {
        hypers++;
        ship_fx = (rng() & 127) * 16;
        ship_fy = (HUD_H + (rng() & 127) + (rng() & 31)) * 16;
        ship_vx = 0;
        ship_vy = 0;
        player_x = ship_fx >> 4;
        player_y = ship_fy >> 4;
        if (invuln < 45) invuln = 45;
        hyper_cool = 120;
        sfx_start(6);
    }

    /* tiro (ate 4 em voo) */
    if (fire_cool > 0)
        fire_cool--;
    if ((input & MOVE_FIRE) && fire_cool <= 0) {
        for (b = 0; b < MAX_BUL; b++)
            if (!bul_on[b])
                break;
        if (b < MAX_BUL) {
            int nx, ny;
            ship_point(player_x, player_y, ship_angle, 0, -8,
                       &nx, &ny);
            bul_on[b] = 1;
            bul_fx[b] = wrap_fx(nx * 16);
            bul_fy[b] = wrap_fy(ny * 16);
            bul_vx[b] = ship_vx + dir_x[ship_angle] * 2;
            bul_vy[b] = ship_vy + dir_y[ship_angle] * 2;
            bul_life[b] = 42;
            shots_fired++;
            fire_cool = 8;
            sfx_start(1);
        }
    }
    for (b = 0; b < MAX_BUL; b++)
        if (bul_on[b]) {
            bul_fx[b] = wrap_fx(bul_fx[b] + bul_vx[b]);
            bul_fy[b] = wrap_fy(bul_fy[b] + bul_vy[b]);
            if (--bul_life[b] <= 0)
                bul_on[b] = 0;
        }

    /* asteroides derivam e giram devagar */
    for (i = 0; i < MAX_AST; i++)
        if (ast_on[i]) {
            ast_fx[i] = wrap_fx(ast_fx[i] + ast_vx[i]);
            ast_fy[i] = wrap_fy(ast_fy[i] + ast_vy[i]);
            if (--ast_spin_t[i] <= 0) {
                ast_spin_t[i] = 24;
                ast_rot[i] = (unsigned char)
                    ((ast_rot[i] + ast_spin[i]) & 15);
            }
        }

    /* OVNI ocasional atravessando e atirando */
    if (!ufo_on) {
        if (--ufo_timer <= 0)
            spawn_ufo();
    } else {
        ufo_fx += ufo_vx;
        ufo_fy = wrap_fy(ufo_fy + ufo_vy);
        if (--ufo_zig <= 0) {
            ufo_zig = 30;
            ufo_vy = (((int)(rng() & 3)) - 1) * 12;
        }
        if (ufo_fx < -10 * 16 || ufo_fx > 138 * 16) {
            ufo_on = 0;
            ufo_timer = 650 + (rng() & 255) - fase * 30;
            if (ufo_timer < 350) ufo_timer = 350;
        } else if (--ufo_shoot_cool <= 0 && !ubul_on) {
            int ang, dx, dy;
            ufo_shoot_cool = ufo_small ? 38 : 55;
            dx = player_x - (ufo_fx >> 4);
            dy = player_y - (ufo_fy >> 4);
            ang = rng() & 15;
            if (ufo_small) {            /* pequeno mira na nave */
                int ax = dx < 0 ? -dx : dx;
                int ay = dy < 0 ? -dy : dy;
                if (ax > ay * 2) ang = dx > 0 ? 4 : 12;
                else if (ay > ax * 2) ang = dy > 0 ? 8 : 0;
                else if (dx > 0) ang = dy > 0 ? 6 : 2;
                else ang = dy > 0 ? 10 : 14;
            }
            ubul_on = 1;
            ubul_fx = wrap_fx(ufo_fx);
            ubul_fy = wrap_fy(ufo_fy);
            ubul_vx = ashr(dir_x[ang] * 5, 2);
            ubul_vy = ashr(dir_y[ang] * 5, 2);
            ubul_life = 50;
        }
    }
    if (ubul_on) {
        ubul_fx = wrap_fx(ubul_fx + ubul_vx);
        ubul_fy = wrap_fy(ubul_fy + ubul_vy);
        if (--ubul_life <= 0)
            ubul_on = 0;
        else if (invuln <= 0 &&
                 dist2_wrap(ubul_fx >> 4, ubul_fy >> 4,
                            player_x, player_y) < 36) {
            ubul_on = 0;
            hit = 1;
        }
    }

    /* particulas */
    for (i = 0; i < MAX_PART; i++)
        if (part_life[i] > 0) {
            part_fx[i] = wrap_fx(part_fx[i] + part_vx[i]);
            part_fy[i] = wrap_fy(part_fy[i] + part_vy[i]);
            part_life[i]--;
        }

    /* tiro x asteroides e OVNI */
    for (b = 0; b < MAX_BUL; b++) {
        if (!bul_on[b])
            continue;
        for (i = 0; i < MAX_AST; i++) {
            int r;
            if (!ast_on[i])
                continue;
            r = ast_radius[ast_size[i]] + 1;
            if (dist2_wrap(bul_fx[b] >> 4, bul_fy[b] >> 4,
                           ast_fx[i] >> 4, ast_fy[i] >> 4) < r * r) {
                bul_on[b] = 0;
                kill_ast(i);
                break;
            }
        }
        if (bul_on[b] && ufo_on) {
            int r = ufo_small ? 6 : 9;
            if (dist2_wrap(bul_fx[b] >> 4, bul_fy[b] >> 4,
                           ufo_fx >> 4, ufo_fy >> 4) < r * r) {
                bul_on[b] = 0;
                ufo_on = 0;
                ufo_kills++;
                add_score(ufo_small ? 1000 : 200);
                spawn_particles(ufo_fx, ufo_fy, 10);
                sfx_start(3);
                ufo_timer = 650 + (rng() & 255);
            }
        }
    }

    /* nave x asteroides e OVNI */
    if (invuln <= 0) {
        for (i = 0; i < MAX_AST; i++) {
            int r;
            if (!ast_on[i])
                continue;
            r = ast_radius[ast_size[i]] + 4;
            if (dist2_wrap(player_x, player_y,
                           ast_fx[i] >> 4, ast_fy[i] >> 4) < r * r) {
                kill_ast(i);
                hit = 1;
                break;
            }
        }
        if (!hit && ufo_on &&
            dist2_wrap(player_x, player_y,
                       ufo_fx >> 4, ufo_fy >> 4) < 144) {
            ufo_on = 0;
            spawn_particles(ufo_fx, ufo_fy, 10);
            ufo_timer = 650;
            hit = 1;
        }
    }

    prev_input = input;
    return hit;
}

static void death_animation(void)
{
    int i;
    deaths++;
    sfx_start(3);
    spawn_particles(ship_fx, ship_fy, 14);
    for (i = 0; i < 26; i++) {
        int r = i < 9 ? i + 2 : 20 - (i >> 1);
        erase_movers();
        /* nave some; so os destrocos e o clarao */
        d_ship_on = 0;
    d_ship_vis = 0;
        draw_movers();
        rect_fast(player_x - r, player_y - 1, r * 2, 2, COL_YELLOW);
        rect_fast(player_x - 1, player_y - (r >> 1), 2, r, COL_RED);
        sfx_tick(1);
        frame_wait();
        frame_no++;
        rect_fast(player_x - r, player_y - 1, r * 2, 2, COL_BLUE);
        rect_fast(player_x - 1, player_y - (r >> 1), 2, r, COL_BLUE);
    }
    sound_off();
}

static int play_game(void)
{
    unsigned int last_ticks = ticks;
    int i;

    score = 0;
    lives = 3;
    fase = 1;
    kills = 0;
    splits = 0;
    shots_fired = 0;
    ufo_kills = 0;
    hypers = 0;
    deaths = 0;
    next_extra = 10000;
    prev_input = 0;
    thrusting = 0;
    rng_state = (unsigned int)(ticks * 977U + 12345U);
    setup_phase();
    draw_scene();
    draw_hud(1);

    while (lives > 0) {
        int input, dt, step, hit = 0;
        unsigned int now = ticks;
        dt = (int)((now - last_ticks) / 12U);
        if (dt < 1) dt = 1;
        if (dt > 3) {
            dt = 3;             /* quadro lento: compensa ate 3 */
            last_ticks = now;   /* atraso grande: nao acumula */
        } else {
            last_ticks += (unsigned int)dt * 12U;
        }
        frame_no++;

        if (fase != drawn_fase) {       /* transicao/poke externo */
            setup_phase();
            draw_scene();
            draw_hud(1);
        }
        input = read_input();

        for (step = 0; step < dt && !hit; step++) {
            hit = update_step(input);
            if (invuln > 0)
                invuln--;
        }
        if (hit) {
            lives--;
            erase_movers();
            draw_movers();
            draw_hud(0);
            death_animation();
            if (lives <= 0)
                return 0;
            /* renasce no centro, invencivel por um tempo;
               tiros somem, asteroides ficam onde estao */
            for (i = 0; i < MAX_BUL; i++)
                bul_on[i] = 0;
            ubul_on = 0;
            ship_fx = 64 * 16;
            ship_fy = 103 * 16;
            ship_vx = 0;
            ship_vy = 0;
            ship_angle = 0;
            player_x = 64;
            player_y = 103;
            invuln = 90;
            draw_scene();
            draw_hud(1);
            last_ticks = ticks;
            continue;
        }

        /* fim da fase: campo limpo */
        if (asteroids_alive == 0) {
            fase++;
            sfx_start(6);
            setup_phase();
            draw_scene();
            draw_hud(1);
            continue;
        }

        erase_movers();
        draw_movers();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
    return 0;
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_title(void)
{
    fase = 1;
    score = 0;
    lives = 3;
    setup_phase();
    draw_scene();
    rect_fast(0, 0, 128, HUD_H, COL_BLUE);
    draw_text_c(22, "QS ASTEROIDS", COL_YELLOW, 2);
    draw_text_c(36, "MC-1000", COL_GREEN, 2);
    /* vitrine vetorial: nave, asteroides e OVNI */
    draw_ship_at(64, 78, 0, 1, COL_YELLOW);
    draw_ast_at(24, 66, 3, 0, 0, COL_GREEN);
    draw_ufo_at(26, 96, 0, COL_RED);
    draw_text_c(108, "O P GIRA  Q IMPULSO", COL_GREEN, 1);
    draw_text_c(116, "M ATIRA  A HIPERESPACO", COL_GREEN, 1);
    draw_text_c(128, "MARCELO COELHO SILVA", COL_YELLOW, 1);
    draw_text_c(136, "OAB-ES 28266", COL_YELLOW, 1);
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 0;
    draw_title();
    for (;;) {
        input = read_input();
        if ((input & MOVE_FIRE) && !(prev & MOVE_FIRE)) {
            control_joystick_mode = input_fire_joy && !input_fire_key;
            return;
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
            rect_fast(8, 162, 112, 7, COL_BLUE);
            if ((frame_no >> 4) & 1)
                draw_text_c(163, "M TECLADO - FOGO JOYSTICK",
                            COL_YELLOW, 1);
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 2;
    erase_movers();
    rect_fast(14, 52, 100, 84, COL_GREEN);
    rect_fast(16, 54, 96, 80, COL_BLUE);
    draw_text_c(62, "FIM DE JOGO", COL_YELLOW, 2);
    draw_text(30, 86, "PONTOS", COL_GREEN, 1);
    draw_num(58, 86, score, 6, COL_YELLOW);
    draw_text(30, 106, "RECORDE", COL_GREEN, 1);
    draw_num(62, 106, hi_score, 6, COL_YELLOW);
    draw_text_c(120, "FOGO VOLTA", COL_GREEN, 1);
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
        page[i] = 0xFF;             /* musica/shape/etc. desligados */
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 10; i++)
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
    init_stars();
    __asm__("\tdi\n");
    gaming_mode_init();
    z80_outp(0x80, VIDEO_PORT);     /* MC6847 CG6 ou RG6 */
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    __asm__("\tei\n");
    for (;;) {
        title_screen();
        game_state = 1;
        play_game();
        if (score > hi_score)
            hi_score = score;
        mirror_score();
        game_over_screen();
    }
    return 0;
}
