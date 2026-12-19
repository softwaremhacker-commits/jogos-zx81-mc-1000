/*
 * FLIGHT SIMULATION MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do simulador de
 * voo leve Flight Simulation (Psion/Sinclair, Sinclair
 * ZX81, 1982): painel com instrumentos (velocidade,
 * altitude, rumo, variometro, horizonte artificial,
 * bussola, potencia e combustivel), vista pela janela com
 * pista em perspectiva, decolagem, circuito (subir a 500
 * pes, perna do vento rumo 180, final rumo 000) e pouso
 * avaliado com nota. Nenhuma ROM foi baixada e nenhum
 * codigo, grafico ou som original foi copiado; fisica,
 * desenhos e sons sao originais.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor reaproveitado dos portes anteriores do conjunto
 * ZX 81 - MC 1000: modo de jogo do MC-1000 (fita principal
 * -subtype=gaming/TLOAD, pagina 0x0100-0x01FF
 * reinicializada, placar espelhado em MC_SCOREA/MC_SCOREB,
 * IRQ da ROM NAO encadeada, tick proprio de 368 Hz), duas
 * versoes do mesmo fonte (-DVIDEO_RG6=0/1) nas mesmas
 * coordenadas logicas 128x192: FIEL MONOCROMATICA em RG6
 * (256x192, branco sobre preto, porta 0x80 = 0x9E) e
 * COLORIDA em CG6 (128x192, porta 0x80 = 0x98, CSS=0:
 * ceu azul, solo verde, pista amarela, avisos vermelhos).
 * AY-3-8910 direto, reg7 reescrito a cada varredura.
 * Quem comeca escolhe o modo (joystick 1 em paralelo a
 * linha Y1): fogo = joystick, M/espaco = teclado.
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

static void rect_fast(int x, int y, int w, int h, unsigned char c);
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

#endasm
#endif

/* rect_fast em assembly nas duas versoes: na RG6 o pixel
 * logico ocupa 2 bits como na CG6 (branco=11, preto=00). */
#asm
rect_set_pat:
    ld b,a
    ld a,(_video_rg6)
    or a
    jr z,rect_pat_cg
    ld a,b
    cp 2
    jr z,rect_pat_black
    ld a,$FF
    jr rect_pat_store
rect_pat_black:
    xor a
    jr rect_pat_store
rect_pat_cg:
    ld a,b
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
rect_pat_store:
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
    /* bits IN_* definidos adiante; valores duplicados aqui */
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (scan_line(0xDF) & 0x02) input_fire_key = 1;    /* M */
    if (scan_line(0xEF) & 0x08) input_fire_key = 1;    /* espaco */
    if (input_fire_joy || input_fire_key) input |= 64; /* IN_FIRE */
    if (scan_line(0xFB) & 0x01) input |= 128;          /* B freio */
    if (control_joystick_mode) {
        if (y1 & 0x08) input |= 1;        /* joy esquerda */
        if (y1 & 0x10) input |= 2;        /* joy direita */
        if (y1 & 0x02) input |= 8;        /* empurrar: nariz desce */
        if (y1 & 0x04) input |= 4;        /* puxar: nariz sobe */
        if (input_fire_joy) input |= 16;  /* segurar fogo: potencia */
    } else {
        if (scan_line(0x7F) & 0x02) input |= 1;   /* O inclina esq */
        if (scan_line(0xFE) & 0x04) input |= 2;   /* P inclina dir */
        if (y1 & 0x04) input |= 4;        /* Q nariz sobe */
        if (y1 & 0x01) input |= 8;        /* A nariz desce */
        if (y1 & 0x10) input |= 16;       /* 1 potencia sobe */
        if (y1 & 0x08) input |= 32;       /* Y potencia desce */
        if (input_fire_key) input |= 16;  /* M/espaco potencia sobe */
    }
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
    {'V', {5,5,5,5,2}}, {'K', {5,5,6,5,5}}, {'W', {5,5,7,7,5}},
    {'X', {5,5,2,5,5}}, {'Z', {7,1,2,4,7}}, {'+', {0,2,7,2,0}},
    {':', {0,2,0,2,0}}, {'/', {1,1,2,4,4}}, {'Y', {5,5,2,2,2}}, {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}},
    {0, {0,0,0,0,0}}
};

static void draw_text(int x, int y, const char *s, unsigned char c,
                      int scale)
{
    int r, col, px, py;
    unsigned char bits;
    const unsigned char *g;
    for (; *s; s++) {
        /* fonte como bytes: g++ em struct de 6 bytes vira
         * multiplicacao no sccz80 e domina o quadro */
        g = (const unsigned char *)font;
        while (*g && *g != (unsigned char)*s) g += 6;
        py = y;
        for (r = 0; r < 5; r++) {
            bits = g[1 + r];
            px = x;
            for (col = 0; col < 3; col++) {
                if (bits & 4) {
                    if (scale == 1)
                        plot(px, py, c);
                    else
                        rect_fast(px, py, scale, scale, c);
                }
                bits <<= 1;
                px += scale;
            }
            py += scale;
        }
        x += scale + scale + scale + scale;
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
int game_state;                 /* 0 titulo 1 voo 2 fim */
int flight_phase;               /* 0 solo 1 ar 2 pousado 3 acidente */
int mission;                    /* 0 decolar 1 subir 2 vento 3 final 4 fim */
int speed_kt, altitude_ft, heading_deg, vsi_fpm;
int throttle_pct, pitch_deg, bank_deg, fuel_pct;
int pos_x, pos_y;               /* unidades do mundo (pista: x=0) */
unsigned int score;
unsigned int hi_score;
int landings, crashes, takeoffs;
int stall_flag, frame_no;
static int pos_fx, pos_fy;      /* 1/16 de unidade */
static int alt_f;               /* 1/16 de pe */
static int spd_f;               /* 1/16 de kt */
static int head_f;              /* 1/16 de grau */
static int fuel_f;              /* 1/16 de % */
static int prev_input;
static int end_grade;
static int step_no, fuel_acc, alt_acc;           /* 0..3 nota do pouso */

#define IN_BANK_L 1
#define IN_BANK_R 2
#define IN_NOSE_UP 4
#define IN_NOSE_DN 8
#define IN_THR_UP 16
#define IN_THR_DN 32
#define IN_FIRE 64
#define IN_BRAKE 128

#if VIDEO_RG6
#define COL_SKY COL_BLUE
#define COL_GND COL_BLUE
#else
#define COL_SKY COL_BLUE
#define COL_GND COL_GREEN
#endif
#define COL_TXT COL_YELLOW
#define COL_OK COL_GREEN
#define COL_WARN COL_RED

/* seno/cosseno a cada 10 graus, escala 16 */
static const signed char sin_tab[36] = {
    0,3,5,8,10,12,14,15,16,16,16,15,14,12,10,8,5,3,
    0,-3,-5,-8,-10,-12,-14,-15,-16,-16,-16,-15,-14,-12,-10,-8,-5,-3};
static const signed char cos_tab[36] = {
    16,16,15,14,12,10,8,5,3,0,-3,-5,-8,-10,-12,-14,-15,-16,
    -16,-16,-15,-14,-12,-10,-8,-5,-3,0,3,5,8,10,12,14,15,16};

static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static int absi(int v) { return v < 0 ? -v : v; }

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

/* ---------------- desenho ---------------- */
static void box(int x, int y, int w, int h, unsigned char c)
{
    draw_line(x, y, x + w - 1, y, c);
    draw_line(x, y + h - 1, x + w - 1, y + h - 1, c);
    draw_line(x, y, x, y + h - 1, c);
    draw_line(x + w - 1, y, x + w - 1, y + h - 1, c);
}

static void fill_rows(int y, int h, unsigned char c)
{
    unsigned char pat;
#if VIDEO_RG6
    pat = c == COL_BLUE ? 0x00 : 0xFF;
#else
    pat = (unsigned char)(c * 0x55);
#endif
    memset((void *)(0x8000 + y * 32), pat, (unsigned int)h * 32U);
}

static void bar_gauge(int x, int y, int w, int pct, unsigned char c)
{
    int fill;
    box(x, y, w, 7, COL_TXT);
    rect_fast(x + 1, y + 1, w - 2, 5, COL_BLUE);
    fill = (w - 2) * clampi(pct, 0, 100) / 100;
    if (fill > 0)
        rect_fast(x + 1, y + 1, fill, 5, c);
}

/* janela: ceu, solo, horizonte inclinado e pista em perspectiva.
 * A pista corre para o norte (rumo 0) de y=-10 a y=330, largura
 * 16 unidades; projeta as bordas a frente do aviao. */
static void draw_window(void)
{
    int hy, tilt, i;
    int rel, dx, dy, cx, halfw, topy;
    hy = 42 + pitch_deg * 2;            /* nariz sobe: horizonte desce */
    hy = clampi(hy, 6, 78);
    tilt = bank_deg / 2;                /* inclinacao do horizonte */
    fill_rows(0, 84, COL_SKY);
#if !VIDEO_RG6
    /* solo verde abaixo da linha do horizonte, faixa a faixa */
    {
        int x;
        for (x = 0; x < 128; x += 4) {
            int ey = hy + (x - 64) * tilt / 64;
            if (ey < 84)
                rect_fast(x, ey < 0 ? 0 : ey, 4,
                          84 - (ey < 0 ? 0 : ey), COL_GND);
        }
    }
#endif
    draw_line(0, hy - tilt, 127, hy + tilt, COL_TXT);
    /* pista: so quando o rumo aponta mais ou menos para ela */
    rel = heading_deg;
    if (rel > 180) rel -= 360;
    dy = 330 - pos_y;                   /* fim da pista a frente */
    if (absi(rel) < 70 && dy > 0 && altitude_ft < 900) {
        int near_d = 12 + altitude_ft / 12;
        int far_d = dy;
        int ncx, fcx, nhw, fhw, ny, fy;
        if (far_d > 260) far_d = 260;
        /* centro da pista deslocado pelo desvio lateral e rumo */
        ncx = 64 - pos_x * 3 - rel;
        fcx = 64 - pos_x - rel * 2;
        nhw = 26 - altitude_ft / 40;
        if (nhw < 6) nhw = 6;
        fhw = 3;
        ny = 83;
        fy = hy + 6 + altitude_ft / 30;
        if (pos_y > 0) fy += pos_y / 16;
        if (fy > 80) fy = 80;
        if (fy < hy + 2) fy = hy + 2;
        cx = ncx; halfw = nhw; topy = fy; dx = fcx;
        (void)near_d; (void)cx; (void)halfw; (void)topy; (void)dx;
        /* faixa da pista */
#if !VIDEO_RG6
        {
            int r;
            for (r = fy; r <= ny; r += 3) {
                int t = (r - fy) * 16 / ((ny - fy) > 0 ? (ny - fy) : 1);
                int ccx = fcx + (ncx - fcx) * t / 16;
                int chw = fhw + (nhw - fhw) * t / 16;
                rect_fast(ccx - chw, r, chw * 2, 3, COL_YELLOW);
            }
        }
#endif
        draw_line(ncx - nhw, ny, fcx - fhw, fy, COL_TXT);
        draw_line(ncx + nhw, ny, fcx + fhw, fy, COL_TXT);
        draw_line(fcx - fhw, fy, fcx + fhw, fy, COL_TXT);
        /* eixo tracejado */
        for (i = 0; i < 5; i++) {
            int t0 = i * 3, t1 = t0 + 2;
            int x0 = fcx + (ncx - fcx) * t0 / 16;
            int x1 = fcx + (ncx - fcx) * t1 / 16;
            int y0 = fy + (ny - fy) * t0 / 16;
            int y1 = fy + (ny - fy) * t1 / 16;
            draw_line(x0, y0, x1, y1, COL_WARN);
        }
    }
    /* marcador do nariz e montantes da janela */
    draw_line(52, 42, 60, 42, COL_WARN);
    draw_line(68, 42, 76, 42, COL_WARN);
    plot(64, 42, COL_WARN);
    draw_line(0, 0, 10, 83, COL_TXT);
    draw_line(127, 0, 117, 83, COL_TXT);
    draw_line(0, 83, 127, 83, COL_TXT);
}

static const char *mission_text(void)
{
    if (flight_phase == 2) return "POUSO COMPLETO";
    if (flight_phase == 3) return "ACIDENTE";
    if (mission == 0) return "DECOLE 55KT Q SOBE";
    if (mission == 1) return "SUBA A 500 PES";
    if (mission == 2) return "VIRE RUMO 180";
    if (mission == 3) return "FINAL RUMO 000 POUSE";
    return "VOO LIVRE";
}

static int drawn_mission = -1;

static void draw_panel_static(void)
{
    fill_rows(84, 108, COL_BLUE);
    draw_line(0, 84, 127, 84, COL_TXT);
    box(4, 88, 40, 30, COL_TXT);
    draw_text(8, 120, "HORIZ", COL_OK, 1);
    box(48, 88, 76, 16, COL_TXT);
    draw_text(48, 106, "RUMO", COL_OK, 1);
    draw_text(4, 130, "VEL", COL_OK, 1);
    draw_text(36, 130, "KT", COL_OK, 1);
    draw_text(4, 140, "ALT", COL_OK, 1);
    draw_text(40, 140, "FT", COL_OK, 1);
    draw_text(56, 140, "VAR", COL_OK, 1);
    draw_text(4, 150, "POT", COL_OK, 1);
    draw_text(80, 150, "COMB", COL_OK, 1);
    draw_text(4, 160, "PONTOS", COL_OK, 1);
    draw_text(4, 182, "POS X", COL_OK, 1);
    draw_text(64, 182, "Y", COL_OK, 1);
    drawn_mission = -1;
}

static void draw_panel(void)
{
    int hy;
    /* horizonte artificial */
    rect_fast(5, 89, 38, 28, COL_BLUE);
    hy = 103 + pitch_deg;
    hy = clampi(hy, 90, 116);
#if !VIDEO_RG6
    rect_fast(5, hy, 38, 117 - hy, COL_GND);
#endif
    draw_line(5, hy - bank_deg / 3, 42, hy + bank_deg / 3, COL_TXT);
    draw_line(14, 103, 20, 103, COL_WARN);
    draw_line(28, 103, 34, 103, COL_WARN);
    plot(24, 103, COL_WARN);
    /* bussola: fita de rumos */
    rect_fast(49, 89, 74, 14, COL_BLUE);
    {
        int i, base = heading_deg - 40;
        for (i = 0; i <= 80; i += 10) {
            int h = base + i;
            int x = 50 + i * 72 / 80;
            while (h < 0) h += 360;
            while (h >= 360) h -= 360;
            if ((h % 90) == 0) {
                char c = h == 0 ? 'N' : h == 90 ? 'E' :
                         h == 180 ? 'S' : 'O';
                char s[2];
                s[0] = c; s[1] = 0;
                draw_text(x - 1, 90, s, COL_WARN, 1);
            } else
                plot(x, 96, COL_TXT);
        }
        draw_line(86, 100, 86, 103, COL_WARN);
    }
    rect_fast(68, 106, 12, 5, COL_BLUE);
    draw_num(68, 106, (unsigned int)heading_deg, 3, COL_TXT);
    /* instrumentos digitais */
    rect_fast(20, 130, 12, 5, COL_BLUE);
    draw_num(20, 130, (unsigned int)speed_kt, 3, COL_TXT);
    bar_gauge(52, 129, 72, speed_kt * 100 / 150,
              speed_kt < 50 ? COL_WARN : COL_OK);
    rect_fast(20, 140, 16, 5, COL_BLUE);
    draw_num(20, 140, (unsigned int)altitude_ft, 4, COL_TXT);
    rect_fast(72, 140, 20, 5, COL_BLUE);
    if (vsi_fpm < 0) {
        draw_text(72, 140, "-", COL_WARN, 1);
        draw_num(76, 140, (unsigned int)(-vsi_fpm), 4, COL_TXT);
    } else {
        draw_text(72, 140, "+", COL_OK, 1);
        draw_num(76, 140, (unsigned int)vsi_fpm, 4, COL_TXT);
    }
    rect_fast(20, 150, 12, 5, COL_BLUE);
    draw_num(20, 150, (unsigned int)throttle_pct, 3, COL_TXT);
    bar_gauge(36, 149, 40, throttle_pct, COL_YELLOW);
    bar_gauge(100, 149, 24, fuel_pct,
              fuel_pct < 20 ? COL_WARN : COL_OK);
    rect_fast(32, 160, 20, 5, COL_BLUE);
    draw_num(32, 160, score, 5, COL_TXT);
    rect_fast(64, 160, 40, 5, COL_BLUE);
    if (stall_flag)
        draw_text(64, 160, "STALL!", COL_WARN, 1);
    else if (fuel_pct <= 0)
        draw_text(64, 160, "SEM COMB", COL_WARN, 1);
    fill_rows(182, 7, COL_BLUE);
    draw_text(4, 182, "POS X", COL_OK, 1);
    if (pos_x < 0) {
        draw_text(28, 182, "-", COL_WARN, 1);
        draw_num(32, 182, (unsigned int)(-pos_x), 4, COL_TXT);
    } else
        draw_num(28, 182, (unsigned int)pos_x, 4, COL_TXT);
    draw_text(56, 182, "Y", COL_OK, 1);
    if (pos_y < 0) {
        draw_text(64, 182, "-", COL_WARN, 1);
        draw_num(68, 182, (unsigned int)(-pos_y), 4, COL_TXT);
    } else
        draw_num(64, 182, (unsigned int)pos_y, 4, COL_TXT);
    draw_text(92, 182, "PISTA X0", COL_OK, 1);
    if (drawn_mission != mission * 4 + flight_phase) {
        drawn_mission = mission * 4 + flight_phase;
        fill_rows(170, 9, COL_BLUE);
        draw_text_c(171, mission_text(), COL_YELLOW, 1);
    }
}

static void draw_scene(void)
{
    draw_window();
    draw_panel_static();
    draw_panel();
}

/* ---------------- fisica ---------------- */
static void end_flight(int landed)
{
    flight_phase = landed ? 2 : 3;
    mission = 4;
    if (landed) {
        int pts = 300;
        landings++;
        if (absi(pos_x) < 4) pts += 200;
        if (speed_kt < 65) pts += 150;
        if (vsi_fpm > -300) pts += 200;
        if (mission == 4) pts += 0;
        end_grade = pts >= 750 ? 3 : pts >= 600 ? 2 :
                    pts >= 450 ? 1 : 0;
        score += (unsigned int)pts;
        sfx_start(5);
    } else {
        crashes++;
        end_grade = 0;
        sfx_start(3);
    }
    mirror_score();
}

static void update_step(int input)
{
    int target_spd, idx, vx, vy;
    if (flight_phase >= 2)
        return;
    /* comandos */
    step_no++;
    if (input & IN_BANK_L) bank_deg -= 2;
    if (input & IN_BANK_R) bank_deg += 2;
    if (!(input & (IN_BANK_L | IN_BANK_R))) {
        if (bank_deg > 0) bank_deg--;
        if (bank_deg < 0) bank_deg++;
    }
    bank_deg = clampi(bank_deg, -35, 35);
    if ((step_no & 1) == 0) {
        if (input & IN_NOSE_UP) pitch_deg += 1;
        if (input & IN_NOSE_DN) pitch_deg -= 1;
    }
    pitch_deg = clampi(pitch_deg, -12, 16);
    if (fuel_pct > 0) {
        if (input & IN_THR_UP) throttle_pct += 2;
        if (input & IN_THR_DN) throttle_pct -= 2;
        if (control_joystick_mode && !(input & IN_THR_UP) &&
            throttle_pct > 0 && (step_no & 1) == 0)
            throttle_pct -= 1;  /* joystick: soltar o fogo reduz */
    } else
        throttle_pct = 0;
    if (input & IN_BRAKE)
        throttle_pct = throttle_pct > 6 ? throttle_pct - 6 : 0;
    throttle_pct = clampi(throttle_pct, 0, 100);

    /* velocidade: potencia contra arrasto e subida */
    target_spd = throttle_pct * 3 / 2 - pitch_deg * 2;
    if (flight_phase == 0 && (input & IN_BRAKE))
        target_spd = 0;
    spd_f += (target_spd * 16 - spd_f) / 24;
    if (spd_f < 0) spd_f = 0;
    speed_kt = spd_f / 16;

    /* rumo pela inclinacao (so voando ou rolando rapido) */
    if (flight_phase == 1 || speed_kt > 20) {
        head_f += bank_deg * 16 / 36;
        while (head_f < 0) head_f += 360 * 16;
        while (head_f >= 360 * 16) head_f -= 360 * 16;
        heading_deg = head_f / 16;
    }

    /* variometro e altitude */
    stall_flag = 0;
    if (flight_phase == 1) {
        vsi_fpm = pitch_deg * speed_kt * 3 / 2 - 120;
        if (vsi_fpm > 2000) vsi_fpm = 2000;
        if (speed_kt < 48) {
            stall_flag = 1;
            vsi_fpm -= (48 - speed_kt) * 45;
            if (pitch_deg > 0) pitch_deg--;
        }
        alt_acc += vsi_fpm;
        while (alt_acc >= 112) { alt_acc -= 112; alt_f++; }
        while (alt_acc <= -112) { alt_acc += 112; alt_f--; }
        if (alt_f <= 0) {
            alt_f = 0;
            altitude_ft = 0;
            /* toque no solo: avalia o pouso */
            {
                int rel = heading_deg;
                int on_rwy, gentle;
                if (rel > 180) rel -= 360;
                on_rwy = 0; gentle = 0;
                if (absi(pos_x) <= 8 && pos_y >= -15 &&
                    pos_y <= 330 && absi(rel) <= 25)
                    on_rwy = 1;
                if (speed_kt <= 78 && vsi_fpm >= -650 &&
                    absi(bank_deg) <= 16)
                    gentle = 1;
                if (on_rwy && gentle) {
                    if (mission == 3)
                        score += 400;   /* circuito completo */
                    end_flight(1);
                } else if (gentle && speed_kt <= 60) {
                    score += 100;       /* pouso fora da pista */
                    end_flight(1);
                    end_grade = 0;
                } else
                    end_flight(0);
            }
            return;
        }
        altitude_ft = alt_f / 16;
    } else {
        vsi_fpm = 0;
        altitude_ft = 0;
        /* decolagem: velocidade + nariz levantado */
        if (speed_kt >= 55 && pitch_deg >= 5) {
            flight_phase = 1;
            takeoffs++;
            alt_f = 16;
            altitude_ft = 1;
            if (mission == 0) {
                mission = 1;
                score += 200;
                sfx_start(6);
            }
        }
        /* fim da pista sem decolar */
        if (pos_y > 345 && speed_kt > 30) {
            end_flight(0);
            return;
        }
    }

    /* posicao no mundo */
    idx = (heading_deg + 5) / 10;
    if (idx >= 36) idx -= 36;
    vx = sin_tab[idx] * speed_kt / 16;
    vy = cos_tab[idx] * speed_kt / 16;
    pos_fx += vx / 4;
    pos_fy += vy / 4;
    pos_x = pos_fx / 16;
    pos_y = pos_fy / 16;

    /* combustivel */
    fuel_acc += throttle_pct;
    while (fuel_acc >= 750) { fuel_acc -= 750; fuel_f--; }
    if (fuel_f < 0) fuel_f = 0;
    fuel_pct = fuel_f / 16;

    /* missoes do circuito */
    if (flight_phase == 1) {
        if (mission == 1 && altitude_ft >= 500) {
            mission = 2;
            score += 200;
            sfx_start(6);
        } else if (mission == 2 && heading_deg >= 155 &&
                   heading_deg <= 205) {
            mission = 3;
            score += 200;
            sfx_start(6);
        }
    }
    mirror_score();
}

static void engine_sound(void)
{
    if (sfx_frames > 0)
        return;
    if (flight_phase >= 2 || throttle_pct <= 0) {
        ay_tone(0, 0);
        ay_noise(16, 0);
        return;
    }
    ay_tone(420 - throttle_pct * 3, 5);
    ay_noise(20 - throttle_pct / 8, 3 + throttle_pct / 14);
}

static int play_game(void)
{
    unsigned int last_ticks = ticks;
    score = 0;
    flight_phase = 0;
    mission = 0;
    speed_kt = 0; altitude_ft = 0; heading_deg = 0; vsi_fpm = 0;
    throttle_pct = 0; pitch_deg = 0; bank_deg = 0;
    fuel_pct = 100; fuel_f = 100 * 16;
    pos_x = 0; pos_y = -5;
    pos_fx = 0; pos_fy = -5 * 16;
    alt_f = 0; spd_f = 0; head_f = 0;
    stall_flag = 0; end_grade = 0;
    prev_input = 0xFFFF;
    mirror_score();
    draw_window();
    draw_panel_static();
    draw_panel();
    while (flight_phase < 2) {
        int input, dt, step;
        unsigned int now = ticks;
        dt = (int)((now - last_ticks) / 12U);
        if (dt < 1) dt = 1;
        if (dt > 12) {
            dt = 12;   /* quadro ~2fps: fisica em tempo real */
            last_ticks = now;
        } else
            last_ticks += (unsigned int)dt * 12U;
        frame_no++;
        input = read_input();
        for (step = 0; step < dt; step++)
            update_step(input);
        sfx_tick(dt);
        engine_sound();
        draw_window();
        draw_panel();
        frame_wait();
    }
    /* tela de avaliacao */
    draw_window();
    draw_panel();
    {
        int input, prev = 0xFFFF;
        game_state = 2;
        rect_fast(14, 30, 100, 74, COL_OK);
        rect_fast(16, 32, 96, 70, COL_BLUE);
        if (flight_phase == 2) {
            draw_text_c(38, "POUSO", COL_YELLOW, 2);
            draw_text_c(56, end_grade >= 3 ? "NOTA A" :
                        end_grade == 2 ? "NOTA B" :
                        end_grade == 1 ? "NOTA C" : "NOTA D",
                        COL_OK, 1);
        } else {
            draw_text_c(38, "ACIDENTE", COL_WARN, 2);
            draw_text_c(56, "TENTE OUTRA VEZ", COL_TXT, 1);
        }
        draw_text(30, 70, "PONTOS", COL_OK, 1);
        draw_num(58, 70, score, 5, COL_TXT);
        draw_text_c(84, "FOGO VOLTA", COL_OK, 1);
        sound_off();
        for (;;) {
            input = read_input();
            if ((input & IN_FIRE) && !(prev & IN_FIRE))
                return 0;
            prev = input;
            frame_wait();
            frame_no++;
        }
    }
}

/* ---------------- titulo ---------------- */
static void draw_title(void)
{
    flight_phase = 0;
    mission = 0;
    speed_kt = 0; altitude_ft = 0; heading_deg = 0;
    pitch_deg = 6; bank_deg = 0; throttle_pct = 0;
    fuel_pct = 100; pos_x = 0; pos_y = 60;
    vsi_fpm = 0; score = 0;
    draw_window();
    draw_panel_static();
    draw_panel();
    rect_fast(8, 8, 112, 34, COL_BLUE);
    box(8, 8, 112, 34, COL_TXT);
    draw_text_c(12, "FLIGHT", COL_YELLOW, 2);
    draw_text_c(26, "SIMULATION", COL_OK, 1);
    rect_fast(8, 46, 112, 34, COL_BLUE);
    box(8, 46, 112, 34, COL_TXT);
    draw_text_c(49, "1 POT SOBE Y DESCE", COL_TXT, 1);
    draw_text_c(57, "B FREIO  M POT SOBE", COL_TXT, 1);
    draw_text_c(65, "MARCELO COELHO SILVA", COL_YELLOW, 1);
    draw_text_c(73, "OAB-ES 28266", COL_YELLOW, 1);
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    game_state = 0;
    draw_title();
    for (;;) {
        input = read_input();
        if ((input & IN_FIRE) && !(prev & IN_FIRE)) {
            control_joystick_mode = input_fire_joy && !input_fire_key;
            return;
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
            fill_rows(118, 9, COL_BLUE);
            if ((frame_no >> 4) & 1)
                draw_text_c(119, "M TECLADO - FOGO JOYSTICK",
                            COL_YELLOW, 1);
        }
    }
}

static void game_over_screen(void)
{
    /* a avaliacao ja foi mostrada em play_game */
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

