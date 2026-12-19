/*
 * 3D MONSTER MAZE MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do classico do Sinclair ZX81
 * 3D Monster Maze (1981, Malcolm Evans / J.K. Greye): labirinto
 * em primeira pessoa, vista em perspectiva com paredes em blocos,
 * um T. rex cacando o jogador sem parar, mensagens de tensao em
 * ingles ("HE IS HUNTING FOR YOU", "REX HAS SEEN YOU",
 * "RUN - HE IS BEHIND YOU") e a saida para achar antes de ser
 * pego. Sem arma, sem mapa: so as mensagens e o som dos passos
 * do rex, mais fortes conforme ele se aproxima. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som do original foi
 * copiado: labirinto, perspectiva, rex e sons sao originais,
 * feitos para o hardware do MC-1000. Sequencia 01 do conjunto
 * "Jogos ZX81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor reaproveitado dos portes provados (Freeway/H.E.R.O./
 * Missile Command/Canyon Climber MC-1000):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada na partida, placar espelhado em
 *    MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada.
 *  - MC6847 em RG6/HGR: 256x192 monocromatico, 1 bit por pixel,
 *    VRAM em 0x8000, porta 0x80 = 0x9E (CSS=1: branco/preto).
 *    Combina com o ZX81 preto e branco e da a perspectiva limpa
 *    que o jogo pede: paredes pretas em blocos sobre fundo
 *    branco, como no original.
 *  - Desenho incremental: a vista so e redesenhada quando algo
 *    muda (passo, giro, passo do rex ou mensagem nova); parada,
 *    a tela nao pisca. HUD e faixa de mensagem so redesenham
 *    quando o conteudo muda.
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura da matriz.
 *  - Joystick 1 em paralelo a linha Y1 (sobe=I, desce=Q,
 *    esquerda=Y, direita=1, fogo=9). Quem comeca escolhe o modo:
 *    fogo = joystick (cima avanca, baixo recua, lados giram);
 *    M/espaco = teclado (Q avanca, A recua, O/P giram). Sem isso
 *    Q geraria avanca+recua e cancelaria.
 *  - IRQ propria de 368 Hz so contando ticks; quadro de ~30 fps.
 *
 * Labirinto perfeito de 16x16 celulas gerado a cada nivel
 * (backtracker iterativo). O rex caca pelo caminho mais curto
 * (busca em largura) um passo de cada vez, mais rapido a cada
 * nivel. Pontos: 25 por celula nova visitada e bonus por
 * escapar. Tres vidas; pego, perde uma e volta ao inicio.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* Variante fiel (padrao): RG6/HGR 256x192 monocromatico,
 * porta 0x80 = 0x9E. Variante paralela (-DCOLOR_CG6): CG6
 * 128x192, 4 cores CSS=0 (verde/amarelo/azul/vermelho),
 * porta 0x80 = 0x98: paredes vermelhas com juntas amarelas,
 * fundo azul, rex verde, texto amarelo sobre vermelho.
 * Semigrafico SG4/SG6 nao foi usado: no MC-1000 de fabrica o
 * A/S da porta $80 e global e SG4 nao mistura texto com
 * blocos (mistura e fiacao CoCo/Dragon); as mensagens pedem
 * texto de verdade, que RG6/CG6 dao e o bloco semigrafico
 * so daria desenhado em blocos, perdendo a perspectiva. */
#ifdef COLOR_CG6
#define COL_WALL   3
#define COL_BG     2
#define COL_ACCENT 1
#define COL_REX    0
#define COL_ON_BG  1
#define CLEAR_BYTE 0xAA
#define SCR_W      128
#define CX         64
#define VIEW_X     4
#define VIEW_W     120
#define MSG_SCALE  1
#else
#define COL_WALL   0
#define COL_BG     1
#define COL_ACCENT 1
#define COL_REX    0
#define COL_ON_BG  0
#define CLEAR_BYTE 0xFF
#define SCR_W      256
#define CX         128
#define VIEW_X     8
#define VIEW_W     240
#define MSG_SCALE  2
#endif

#define MAZE_W 16
#define MAZE_H 16
#define NCELL  256

/* paredes por celula: bits N=1 E=2 S=4 W=8 */
#define WALL_N 1
#define WALL_E 2
#define WALL_S 4
#define WALL_W 8

static int iabs(int v) { return v < 0 ? -v : v; }

#ifdef COLOR_CG6
static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);

/* plot/rect_fast CG6 em assembly (2 bits/pixel, do Canyon Climber) */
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

static void hline(int x, int y, int w, unsigned char c)
{
    rect_fast(x, y, w, 1, c);
}

static void rect_fill(int x, int y, int w, int h, unsigned char c)
{
    rect_fast(x, y, w, h, c);
}

static void draw_line(int x0, int y0, int x1, int y1, unsigned char c)
{
    int dx = iabs(x1 - x0), dy = -iabs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2;
    for (;;) {
        plot(x0, y0, c);
        if (x0 == x1 && y0 == y1)
            break;
        e2 = err + err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

#else
static void plot(int x, int y, unsigned char c);

/* plot em assembly no formato RG6 (1 bit/pixel, 32 bytes/linha) */
#asm
_plot:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor (0/1)
    ld (plot_c),a
    ld l,(ix+6)         ; y
    ld h,(ix+7)
    ld (plot_y),hl
    ld l,(ix+8)         ; x
    ld h,(ix+9)
    ld (plot_x),hl
    pop ix
    ld a,h
    or a
    ret nz              ; x fora de 0..255 (inclui negativos)
    ld hl,(plot_y)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 192
    ret nc
    ; p = $8000 + y*32 + x/8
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
    srl a
    ld e,a
    ld d,0
    add hl,de
    ; mascara = $80 >> (x&7)
    ld a,(plot_x)
    and 7
    ld b,a
    ld a,$80
    inc b
plot_sh:
    dec b
    jr z,plot_msk
    srl a
    jr plot_sh
plot_msk:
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
plot_x: dw 0
plot_y: dw 0
plot_c: db 0
#endasm


/* linha horizontal em assembly (1 bit/pixel, com recorte) */
static void hline(int x, int y, int w, unsigned char c);
#asm
_hline:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor
    or a
    ld a,0
    jr z,hl_fill
    ld a,$FF
hl_fill:
    ld (hl_pat),a
    ld l,(ix+6)         ; w
    ld h,(ix+7)
    ld (hl_w),hl
    ld a,(ix+8)         ; y
    ld (hl_y),a
    ld a,(ix+9)
    or a
    jp nz,hl_ret        ; y fora de 0..255
    ld a,(hl_y)
    cp 192
    jp nc,hl_ret
    ld l,(ix+10)        ; x
    ld h,(ix+11)
    ld (hl_x),hl
    pop ix
    ; recorte a esquerda
    ld hl,(hl_x)
    bit 7,h
    jr z,hl_xok
    ld de,(hl_w)
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld (hl_w),hl
    ld hl,0
    ld (hl_x),hl
hl_xok:
    ld a,(hl_x+1)
    or a
    ret nz              ; x >= 256
    ld hl,(hl_w)
    bit 7,h
    ret nz              ; w negativo
    ld a,h
    or l
    ret z               ; w = 0
    ; recorte a direita: x+w <= 256
    ld de,(hl_x)
    add hl,de
    ld a,h
    or a
    jr z,hl_wok
    ld a,0              ; 256-x (x>0 aqui se estourou)
    ld hl,(hl_x)
    ld a,l
    neg
    ld l,a
    ld h,0
    ld (hl_w),hl
hl_wok:
    ; x2 = x+w-1, b1 = x/8, b2 = x2/8, n = b2-b1
    ld hl,(hl_x)
    ld de,(hl_w)
    add hl,de
    dec hl
    ld a,l
    srl a
    srl a
    srl a
    ld (hl_b2),a
    ld a,(hl_x)
    srl a
    srl a
    srl a
    ld (hl_b1),a
    ld b,a
    ld a,(hl_b2)
    sub b
    ld (hl_n),a
    ; mascaras das bordas
    ld a,(hl_x)
    and 7
    ld e,a
    ld d,0
    ld hl,hl_m1tab
    add hl,de
    ld a,(hl)
    ld (hl_m1),a
    ld hl,(hl_x)
    ld de,(hl_w)
    add hl,de
    dec hl
    ld a,l
    and 7
    ld e,a
    ld d,0
    ld hl,hl_m2tab
    add hl,de
    ld a,(hl)
    ld (hl_m2),a
    ; p = $8000 + y*32 + b1
    ld a,(hl_y)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(hl_b1)
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl_n)
    or a
    jr z,hl_single
    ; primeiro byte
    ld a,(hl_m1)
    ld b,a
    cpl
    and (hl)
    ld c,a
    ld a,(hl_pat)
    and b
    or c
    ld (hl),a
    inc hl
    ld a,(hl_n)
    dec a
    jr z,hl_last
    ld b,a
    ld a,(hl_pat)
hl_mid:
    ld (hl),a
    inc hl
    djnz hl_mid
hl_last:
    ld a,(hl_m2)
    ld b,a
    cpl
    and (hl)
    ld c,a
    ld a,(hl_pat)
    and b
    or c
    ld (hl),a
    ret
hl_single:
    ld a,(hl_m1)
    ld b,a
    ld a,(hl_m2)
    and b
    ld b,a
    cpl
    and (hl)
    ld c,a
    ld a,(hl_pat)
    and b
    or c
    ld (hl),a
    ret
hl_ret:
    pop ix
    ret
hl_m1tab: db $FF,$7F,$3F,$1F,$0F,$07,$03,$01
hl_m2tab: db $80,$C0,$E0,$F0,$F8,$FC,$FE,$FF
hl_x: dw 0
hl_w: dw 0
hl_y: db 0
hl_pat: db 0
hl_b1: db 0
hl_b2: db 0
hl_n: db 0
hl_m1: db 0
hl_m2: db 0
#endasm

/* retangulo cheio em assembly (1 bit/pixel, com recorte) */
static void rect_fill(int x, int y, int w, int h, unsigned char c);
#asm
_rect_fill:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor
    or a
    ld a,0
    jr z,rf_fill
    ld a,$FF
rf_fill:
    ld (rf_pat),a
    ld a,(ix+6)         ; h
    ld (rf_h),a
    ld a,(ix+7)
    or a
    jp nz,rf_ret
    ld a,(rf_h)
    or a
    jp z,rf_ret
    ld l,(ix+8)         ; w
    ld h,(ix+9)
    ld (rf_w),hl
    ld a,(ix+10)        ; y
    ld (rf_y),a
    ld a,(ix+11)
    or a
    jp nz,rf_ret
    ld a,(rf_y)
    cp 192
    jp nc,rf_ret
    ld l,(ix+12)        ; x
    ld h,(ix+13)
    ld (rf_x),hl
    pop ix
    ; recorte vertical: y+h <= 192
    ld a,(rf_y)
    ld b,a
    ld a,(rf_h)
    add a,b
    jr nc,rf_hok
    ld a,192
    sub b
    ld (rf_h),a
rf_hok:
    ld a,b
    ld c,a
    ld a,(rf_h)
    add a,c
    cp 193
    jr c,rf_hok2
    ld a,192
    sub c
    ld (rf_h),a
rf_hok2:
    ; recorte a esquerda
    ld hl,(rf_x)
    bit 7,h
    jr z,rf_xok
    ld de,(rf_w)
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld (rf_w),hl
    ld hl,0
    ld (rf_x),hl
rf_xok:
    ld a,(rf_x+1)
    or a
    ret nz
    ld hl,(rf_w)
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld de,(rf_x)
    add hl,de
    ld a,h
    or a
    jr z,rf_wok
    ld hl,(rf_x)
    ld a,l
    neg
    ld l,a
    ld h,0
    ld (rf_w),hl
rf_wok:
    ld hl,(rf_x)
    ld de,(rf_w)
    add hl,de
    dec hl
    ld a,l
    srl a
    srl a
    srl a
    ld (rf_b2),a
    ld a,(rf_x)
    srl a
    srl a
    srl a
    ld (rf_b1),a
    ld b,a
    ld a,(rf_b2)
    sub b
    ld (rf_n),a
    ld a,(rf_x)
    and 7
    ld e,a
    ld d,0
    ld hl,rf_m1tab
    add hl,de
    ld a,(hl)
    ld (rf_m1),a
    ld hl,(rf_x)
    ld de,(rf_w)
    add hl,de
    dec hl
    ld a,l
    and 7
    ld e,a
    ld d,0
    ld hl,rf_m2tab
    add hl,de
    ld a,(hl)
    ld (rf_m2),a
    ; p = $8000 + y*32 + b1
    ld a,(rf_y)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(rf_b1)
    ld e,a
    ld d,0
    add hl,de
    ld (rf_p),hl
    ld a,(rf_h)
    ld (rf_rows),a
rf_row:
    ld hl,(rf_p)
    ld a,(rf_n)
    or a
    jr z,rf_single
    ld a,(rf_m1)
    ld b,a
    cpl
    and (hl)
    ld c,a
    ld a,(rf_pat)
    and b
    or c
    ld (hl),a
    inc hl
    ld a,(rf_n)
    dec a
    jr z,rf_last
    ld b,a
    ld a,(rf_pat)
rf_mid:
    ld (hl),a
    inc hl
    djnz rf_mid
rf_last:
    ld a,(rf_m2)
    ld b,a
    cpl
    and (hl)
    ld c,a
    ld a,(rf_pat)
    and b
    or c
    ld (hl),a
    jr rf_next
rf_single:
    ld a,(rf_m1)
    ld b,a
    ld a,(rf_m2)
    and b
    ld b,a
    cpl
    and (hl)
    ld c,a
    ld a,(rf_pat)
    and b
    or c
    ld (hl),a
rf_next:
    ld hl,(rf_p)
    ld de,32
    add hl,de
    ld (rf_p),hl
    ld a,(rf_rows)
    dec a
    ld (rf_rows),a
    jr nz,rf_row
    ret
rf_ret:
    pop ix
    ret
rf_m1tab: db $FF,$7F,$3F,$1F,$0F,$07,$03,$01
rf_m2tab: db $80,$C0,$E0,$F0,$F8,$FC,$FE,$FF
rf_x: dw 0
rf_w: dw 0
rf_p: dw 0
rf_y: db 0
rf_h: db 0
rf_pat: db 0
rf_b1: db 0
rf_b2: db 0
rf_n: db 0
rf_m1: db 0
rf_m2: db 0
rf_rows: db 0
#endasm



static void draw_line(int x0, int y0, int x1, int y1, unsigned char c);
#asm
_draw_line:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (dl_c),a
    ld l,(ix+6)
    ld h,(ix+7)
    ld (dl_y1),hl
    ld l,(ix+8)
    ld h,(ix+9)
    ld (dl_x1),hl
    ld l,(ix+10)
    ld h,(ix+11)
    ld (dl_y0),hl
    ld l,(ix+12)
    ld h,(ix+13)
    ld (dl_x0),hl
    pop ix
    ; dx = abs(x1-x0), sx
    ld hl,(dl_x1)
    ld de,(dl_x0)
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
    ld (dl_dx),hl
    ld (dl_sx),de
    ; dy = -abs(y1-y0), sy
    ld hl,(dl_y1)
    ld de,(dl_y0)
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
    ld (dl_sy),de
    ld a,h
    cpl
    ld h,a
    ld a,l
    cpl
    ld l,a
    inc hl
    ld (dl_dy),hl
    ; err = dx + dy
    ld de,(dl_dx)
    add hl,de
    ld (dl_err),hl
dl_loop:
    ; plot(x0,y0) se dentro da tela
    ld hl,(dl_x0)
    ld a,h
    or a
    jr nz,dl_noplot
    ld hl,(dl_y0)
    ld a,h
    or a
    jr nz,dl_noplot
    ld a,l
    cp 192
    jr nc,dl_noplot
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(dl_x0)
    srl a
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld a,(dl_x0)
    and 7
    ld b,a
    ld a,$80
    inc b
dl_sh:
    dec b
    jr z,dl_msk
    srl a
    jr dl_sh
dl_msk:
    ld b,a
    ld a,(dl_c)
    or a
    jr z,dl_off
    ld a,b
    or (hl)
    ld (hl),a
    jr dl_noplot
dl_off:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
dl_noplot:
    ld hl,(dl_x0)
    ld de,(dl_x1)
    or a
    sbc hl,de
    jr nz,dl_step
    ld hl,(dl_y0)
    ld de,(dl_y1)
    or a
    sbc hl,de
    ret z
dl_step:
    ld hl,(dl_err)
    add hl,hl
    ld (dl_e2),hl
    ; if e2 >= dy: err += dy; x0 += sx
    ld de,(dl_dy)
    or a
    sbc hl,de
    bit 7,h
    jr nz,dl_nox
    ld hl,(dl_err)
    ld de,(dl_dy)
    add hl,de
    ld (dl_err),hl
    ld hl,(dl_x0)
    ld de,(dl_sx)
    add hl,de
    ld (dl_x0),hl
dl_nox:
    ; if e2 <= dx: err += dx; y0 += sy
    ld hl,(dl_dx)
    ld de,(dl_e2)
    or a
    sbc hl,de
    bit 7,h
    jp nz,dl_loop
    ld hl,(dl_err)
    ld de,(dl_dx)
    add hl,de
    ld (dl_err),hl
    ld hl,(dl_y0)
    ld de,(dl_sy)
    add hl,de
    ld (dl_y0),hl
    jp dl_loop
dl_x0: dw 0
dl_y0: dw 0
dl_x1: dw 0
dl_y1: dw 0
dl_dx: dw 0
dl_dy: dw 0
dl_sx: dw 0
dl_sy: dw 0
dl_err: dw 0
dl_e2: dw 0
dl_c: db 0
#endasm

#endif

/* ---------------- desenho basico ---------------- */
static void clear_bg(void)
{
    memset((void *)0x8000, CLEAR_BYTE, 6144);
}

static void rect_outline(int x, int y, int w, int h, unsigned char c)
{
    hline(x, y, w, c);
    hline(x, y + h - 1, w, c);
    rect_fill(x, y, 1, h, c);
    rect_fill(x + w - 1, y, 1, h, c);
}

struct glyph { char ch; unsigned int bits; };
static const struct glyph font[] = {
    {' ', 0x0000},
    {'0', 0x7B6F},
    {'1', 0x2C97},
    {'2', 0x73E7},
    {'3', 0x72CF},
    {'4', 0x5BC9},
    {'5', 0x79CF},
    {'6', 0x79EF},
    {'7', 0x7292},
    {'8', 0x7BEF},
    {'9', 0x7BCF},
    {'A', 0x2BED},
    {'B', 0x6BAE},
    {'C', 0x3923},
    {'D', 0x6B6E},
    {'E', 0x79A7},
    {'F', 0x79A4},
    {'G', 0x396B},
    {'H', 0x5BED},
    {'I', 0x7497},
    {'J', 0x726A},
    {'K', 0x5BAD},
    {'L', 0x4927},
    {'M', 0x5FED},
    {'N', 0x5FFD},
    {'O', 0x2B6A},
    {'P', 0x6BA4},
    {'Q', 0x2B73},
    {'R', 0x6BAD},
    {'S', 0x388E},
    {'T', 0x7492},
    {'U', 0x5B6F},
    {'V', 0x5B6A},
    {'W', 0x5BFD},
    {'X', 0x5AAD},
    {'Y', 0x5A92},
    {'Z', 0x72A7},
    {'-', 0x01C0},
    {'!', 0x2482},
    {':', 0x0410},
    {'.', 0x0002},
    {'/', 0x12A4},
    {0, 0}
};

static void draw_text(int x, int y, const char *s, unsigned char c,
                      int scale)
{
    int r, cy;
    const struct glyph *g;
    for (; *s; s++) {
        unsigned int bits;
        g = font;
        while (g->ch && g->ch != *s) g++;
        bits = g->bits;
        cy = y;
        for (r = 0; r < 5; r++) {
            int row = bits >> 12;
            int cx = x;
            int mask;
            bits <<= 3;
            for (mask = 4; mask != 0; mask >>= 1) {
                if (row & mask) {
                    if (scale == 1)
                        plot(cx, cy, c);
                    else
                        rect_fill(cx, cy, scale, scale, c);
                }
                cx += scale;
            }
            cy += scale;
        }
        x += 4 * scale;
    }
}

static int text_w(const char *s, int scale)
{
    return (int)strlen(s) * 4 * scale - scale;
}

static void draw_text_c(int y, const char *s, unsigned char c,
                        int scale)
{
    draw_text((SCR_W - text_w(s, scale)) / 2, y, s, c, scale);
}

static void draw_num(int x, int y, unsigned int value, int digits,
                     unsigned char c)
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
 * Canal A: efeitos. Ruido no canal C: passos do rex e rugido.
 * Mixer 0x5C: IOA saida (bit6=1), IOB entrada (bit7=0), tom A
 * ligado, tons B/C desligados, ruido so no C. A varredura da
 * matriz reescreve este mesmo valor no reg7. */
static int sfx_frames;
static int sfx_kind; /*1 batida 2 rugido 3 pego 4 fuga
                        5 passo jogador 6 passo rex*/
static int sfx_vol;

static void ay_write(unsigned char reg, unsigned char val)
{
    z80_outp(0x20, reg);
    z80_outp(0x60, val);
}

static void ay_tone(int chan, int period, int vol)
{
    ay_write((unsigned char)(chan * 2),
             (unsigned char)(period & 0xFF));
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

static void sfx_start(int kind)
{
    sfx_kind = kind;
    if (kind == 1) sfx_frames = 6;
    else if (kind == 2) sfx_frames = 45;
    else if (kind == 3) sfx_frames = 60;
    else if (kind == 4) sfx_frames = 60;
    else if (kind == 5) sfx_frames = 4;
    else sfx_frames = 7;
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
        ay_tone(0, 900, 10);                    /* batida na parede */
        ay_noise(20, 6);
    } else if (sfx_kind == 2) {
        ay_tone(0, 220 + (45 - sfx_frames) * 9, 13); /* rugido */
        ay_noise(9, 11);
    } else if (sfx_kind == 3) {
        ay_tone(0, 160 + (60 - sfx_frames) * 11, 13); /* pego */
        ay_noise(12, 10);
    } else if (sfx_kind == 4) {
        ay_tone(0, 320 - ((60 - sfx_frames) / 10) * 38, 11);
    } else if (sfx_kind == 5) {
        ay_noise(24, 4);                        /* passo do jogador */
    } else {
        ay_noise(28, sfx_vol);                  /* passo do rex */
        ay_tone(0, 1400, sfx_vol / 2);
    }
}

/* ---------------- estado do jogo ----------------
 * Variaveis sem static de proposito: o smoke test le os
 * enderecos pelo .map do build. */
unsigned char maze_walls[NCELL / 4]; /* 2 bits/celula: E,S */
int player_x, player_y, player_dir;     /* dir 0=N 1=E 2=S 3=W */
int rex_x, rex_y;
int exit_x, exit_y;
int level_no, lives;
unsigned int score, hi_score;
int escapes_count, deaths_count, steps_count, turns_count;
int rex_dist;                           /* distancia BFS rex->jogador */
int rex_seen, rex_seen_depth;
int msg_code;  /*0 longe 1 cacando 2 perto 3 viu 4 atras*/
int frame_no;

static unsigned char visited[NCELL / 8]; /* 1 bit/celula */
static unsigned char bfs_dist[NCELL]; /* 255 = nao alcancado */
static unsigned char bfs_queue[NCELL];
static int rng_state;

static const signed char dir_dx[4] = {0, 1, 0, -1};
static const signed char dir_dy[4] = {-1, 0, 1, 0};
static const unsigned char dir_wall[4] = {
    WALL_N, WALL_E, WALL_S, WALL_W
};

static int rng_next(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7FFF) % n;
}

static int cell_idx(int x, int y)
{
    return (y << 4) + x;
}

static const unsigned char bit_mask[8] = {
    1, 2, 4, 8, 16, 32, 64, 128
};

static int wall_bit(int x, int y, int bit)
{
    int idx = cell_idx(x, y);
    return maze_walls[idx >> 2] &
           bit_mask[((idx & 3) << 1) + bit];
}

static void wall_clear_bit(int x, int y, int bit)
{
    int idx = cell_idx(x, y);
    maze_walls[idx >> 2] &=
        (unsigned char)~bit_mask[((idx & 3) << 1) + bit];
}

/* so as paredes E (bit0) e S (bit1) sao guardadas; N e a S da
 * celula de cima e W e a E da celula da esquerda */
static int has_wall(int x, int y, int dir)
{
    if (x < 0 || x >= MAZE_W || y < 0 || y >= MAZE_H)
        return 1;
    if (dir == 0)
        return y == 0 || wall_bit(x, y - 1, 1);
    if (dir == 1)
        return wall_bit(x, y, 0);
    if (dir == 2)
        return wall_bit(x, y, 1);
    return x == 0 || wall_bit(x - 1, y, 0);
}

static void clear_wall(int x, int y, int dir)
{
    if (dir == 0) wall_clear_bit(x, y - 1, 1);
    else if (dir == 1) wall_clear_bit(x, y, 0);
    else if (dir == 2) wall_clear_bit(x, y, 1);
    else wall_clear_bit(x - 1, y, 0);
}

static int visited_get(int idx)
{
    return visited[idx >> 3] & bit_mask[idx & 7];
}

static void visited_set(int idx)
{
    visited[idx >> 3] |= bit_mask[idx & 7];
}

/* labirinto perfeito: backtracker iterativo com pilha
 * (reusa visited como marca de visita e bfs_queue como pilha) */
static void gen_maze(void)
{
    int i, sp, cx, cy;
    for (i = 0; i < NCELL / 4; i++)
        maze_walls[i] = 0xFF;
    for (i = 0; i < NCELL / 8; i++)
        visited[i] = 0;
    cx = 0;
    cy = MAZE_H - 1;
    visited_set(cell_idx(cx, cy));
    sp = 0;
    bfs_queue[sp++] = (unsigned char)cell_idx(cx, cy);
    while (sp > 0) {
        int cur = bfs_queue[sp - 1];
        int start, k, moved;
        cx = cur & 15;
        cy = cur >> 4;
        start = rng_next(4);
        moved = 0;
        for (k = 0; k < 4 && !moved; k++) {
            int d = (start + k) & 3;
            int nx = cx + dir_dx[d];
            int ny = cy + dir_dy[d];
            if (nx < 0 || nx >= MAZE_W || ny < 0 || ny >= MAZE_H)
                continue;
            if (visited_get(cell_idx(nx, ny)))
                continue;
            clear_wall(cx, cy, d);
            visited_set(cell_idx(nx, ny));
            bfs_queue[sp++] = (unsigned char)cell_idx(nx, ny);
            moved = 1;
        }
        if (!moved)
            sp--;
    }
    for (i = 0; i < NCELL / 8; i++)
        visited[i] = 0;
}

/* BFS a partir do jogador: distancia de cada celula ate ele
 * (em bytes, teto 254; 255 = nao alcancado). Sem chamadas por
 * vizinho: os bits de parede sao lidos direto, senao o sccz80
 * gasta segundos so em chamadas. */
static void bfs_from_player(void)
{
    int i, head, tail;
    for (i = 0; i < NCELL; i++)
        bfs_dist[i] = 255;
    head = 0;
    tail = 0;
    bfs_dist[cell_idx(player_x, player_y)] = 0;
    bfs_queue[tail++] = (unsigned char)cell_idx(player_x, player_y);
    while (head < tail) {
        int cur = bfs_queue[head++];
        int cx = cur & 15;
        int cy = cur >> 4;
        int nd = bfs_dist[cur] + 1;
        unsigned char byte = maze_walls[cur >> 2];
        int shift = (cur & 3) << 1;
        if (nd > 254) nd = 254;
        /* norte: parede S da celula de cima */
        if (cy > 0 && bfs_dist[cur - 16] == 255 &&
            !(maze_walls[(cur - 16) >> 2] &
              bit_mask[(((cur - 16) & 3) << 1) + 1])) {
            bfs_dist[cur - 16] = (unsigned char)nd;
            bfs_queue[tail++] = (unsigned char)(cur - 16);
        }
        /* leste: bit0 da propria celula */
        if (cx < 15 && bfs_dist[cur + 1] == 255 &&
            !(byte & bit_mask[shift])) {
            bfs_dist[cur + 1] = (unsigned char)nd;
            bfs_queue[tail++] = (unsigned char)(cur + 1);
        }
        /* sul: bit1 da propria celula */
        if (cy < 15 && bfs_dist[cur + 16] == 255 &&
            !(byte & bit_mask[shift + 1])) {
            bfs_dist[cur + 16] = (unsigned char)nd;
            bfs_queue[tail++] = (unsigned char)(cur + 16);
        }
        /* oeste: parede E da celula da esquerda */
        if (cx > 0 && bfs_dist[cur - 1] == 255 &&
            !(maze_walls[(cur - 1) >> 2] &
              bit_mask[((cur - 1) & 3) << 1])) {
            bfs_dist[cur - 1] = (unsigned char)nd;
            bfs_queue[tail++] = (unsigned char)(cur - 1);
        }
    }
    rex_dist = bfs_dist[cell_idx(rex_x, rex_y)];
    if (rex_dist == 255)
        rex_dist = -1;
}

/* rex da um passo pelo caminho mais curto ate o jogador */
static void rex_step(void)
{
    int d, best_dir, best_dist;
    bfs_from_player();
    if (rex_dist <= 0)
        return;
    best_dir = -1;
    best_dist = 999;
    for (d = 0; d < 4; d++) {
        int nx, ny, nd;
        if (has_wall(rex_x, rex_y, d))
            continue;
        nx = rex_x + dir_dx[d];
        ny = rex_y + dir_dy[d];
        if (nx < 0 || nx >= MAZE_W || ny < 0 || ny >= MAZE_H)
            continue;
        nd = bfs_dist[cell_idx(nx, ny)];
        if (nd != 255 && nd < best_dist) {
            best_dist = nd;
            best_dir = d;
        }
    }
    if (best_dir >= 0) {
        rex_x += dir_dx[best_dir];
        rex_y += dir_dy[best_dir];
        rex_dist = best_dist;
    }
}

/* rex esta na linha de visada a frente? a que profundidade? */
static void update_seen(void)
{
    int d, cx, cy;
    rex_seen = 0;
    rex_seen_depth = 0;
    cx = player_x;
    cy = player_y;
    for (d = 1; d <= 5; d++) {
        if (has_wall(cx, cy, player_dir))
            break;
        cx += dir_dx[player_dir];
        cy += dir_dy[player_dir];
        if (cx == rex_x && cy == rex_y) {
            rex_seen = 1;
            rex_seen_depth = d;
            return;
        }
    }
}

static void update_msg(void)
{
    int behind;
    update_seen();
    /* rex atras: vetor ate ele contra a direcao do olhar */
    behind = 0;
    if (rex_dist >= 1 && rex_dist <= 3) {
        int vx = rex_x - player_x;
        int vy = rex_y - player_y;
        int dot = vx * dir_dx[player_dir] +
                  vy * dir_dy[player_dir];
        if (dot < 0)
            behind = 1;
    }
    if (rex_seen)
        msg_code = 3;
    else if (behind)
        msg_code = 4;
    else if (rex_dist >= 0 && rex_dist <= 2)
        msg_code = 2;
    else if (rex_dist >= 0 && rex_dist <= 7)
        msg_code = 1;
    else
        msg_code = 0;
}

static const char *msg_text(void)
{
    if (msg_code == 3) return "REX HAS SEEN YOU";
    if (msg_code == 4) return "RUN - HE IS BEHIND YOU";
    if (msg_code == 2) return "REX IS CLOSE!";
    if (msg_code == 1) return "HE IS HUNTING FOR YOU";
    return "FIND THE WAY OUT";
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score / 100 > 255 ? 255 : score / 100);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(hi_score / 100 > 255 ? 255 : hi_score / 100);
}

/* ---------------- o T. rex (desenho original) ----------------
 * Silhueta de perfil numa grade 20x20, escalada para (w,h)
 * com os pes em feet_y e centro cx. Preto sobre branco, olho e
 * dentes brancos. */
static int rex_cx, rex_feet, rex_w, rex_h;
static unsigned char rex_xs[21], rex_ys[21];

static void rex_rect(int ux, int uy, int uw, int uh,
                     unsigned char c)
{
    int w = rex_xs[ux + uw] - rex_xs[ux];
    int h = rex_ys[uy + uh] - rex_ys[uy];
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    rect_fill(rex_cx - rex_w / 2 + rex_xs[ux],
              rex_feet - rex_h + rex_ys[uy], w, h, c);
}

/* pecas da silhueta: x,y,w,h na grade 20x20; w negativo = branco */
static const signed char rex_parts[][4] = {
    {0,14,3,2}, {2,12,3,2}, {4,11,3,2}, {6,10,2,3},   /* cauda */
    {7,7,6,2}, {6,9,8,5},                              /* corpo */
    {11,6,3,3}, {12,4,3,3},                            /* pescoco */
    {13,2,6,4}, {18,4,2,2},                            /* cabeca */
    {14,8,5,1},                                        /* mandibula */
    {13,7,-6,1},                                       /* boca */
    {15,7,1,1}, {17,7,1,1},                            /* dentes */
    {15,3,-1,1},                                       /* olho */
    {12,11,3,1}, {14,12,1,1},                          /* bracinho */
    {7,13,3,4}, {7,16,2,3}, {7,19,3,1},                /* perna tras */
    {11,13,3,4}, {12,16,2,3}, {12,19,3,1},             /* perna frente */
    {8,9,-1,3}, {10,9,-1,3},                           /* listras */
    {0,0,0,0}
};

static void draw_rex(int cx, int feet_y, int h)
{
    int i, pass;
    static const signed char off[3][2] = {
        {-2, 0}, {2, 0}, {0, 0}
    };
    rex_h = h;
    rex_w = h * 11 / 10;
    for (i = 0; i <= 20; i++) {
        rex_xs[i] = (unsigned char)(i * rex_w / 20);
        rex_ys[i] = (unsigned char)(i * rex_h / 20);
    }
    hline(cx - rex_w / 2, feet_y, rex_w, COL_WALL);    /* sombra */
    for (pass = 0; pass < 3; pass++) {
        rex_cx = cx + off[pass][0];
        rex_feet = feet_y + off[pass][1];
        for (i = 0; rex_parts[i][3] != 0; i++) {
            int w = rex_parts[i][2];
            rex_rect(rex_parts[i][0], rex_parts[i][1],
                     w < 0 ? -w : w, rex_parts[i][3],
                     pass < 2 ? COL_BG : (w < 0 ? COL_ACCENT : COL_REX));
        }
    }
}

/* ---------------- vista em perspectiva ----------------
 * Quadros aninhados por profundidade: meia-largura e
 * meia-altura de cada nivel; centro (128,90). */
#ifdef COLOR_CG6
static const unsigned char depth_hw[7] = {60, 37, 23, 14, 8, 5, 3};
#else
static const unsigned char depth_hw[7] = {120, 74, 46, 28, 17, 10, 6};
#endif
static const unsigned char depth_hh[7] = {72, 44, 27, 17, 10, 6, 4};

#define view_x0(d) (CX - depth_hw[d])
#define view_x1(d) (CX + depth_hw[d] - 1)
#define view_y0(d) (90 - depth_hh[d])
#define view_y1(d) (90 + depth_hh[d] - 1)

/* parede lateral em blocos: trapezio por scanline, preto com
 * juntas brancas. A borda externa e vertical em xo, a interna
 * vertical em xi; topo e base sao as linhas de fuga. */
static void draw_side_wall(int d, int left)
{
    int xo, xi, y, k;
    int y0o = view_y0(d), y1o = view_y1(d);
    int y0i = view_y0(d + 1), y1i = view_y1(d + 1);
    if (left) {
        xo = view_x0(d);
        xi = view_x0(d + 1);
    } else {
        xo = view_x1(d);
        xi = view_x1(d + 1);
    }
    {
        int top_h = y0i - y0o;
        int bot_h = y1o - y1i;
        int step_top = top_h > 0 ? (xi - xo) * 16 / top_h : 0;
        int step_bot = bot_h > 0 ? (xo - xi) * 16 / bot_h : 0;
        int xe16 = xo * 16;
        for (y = y0o; y <= y1o; y += 2) {
            int xe;
            if (y < y0i) {
                xe = xe16 >> 4;
                xe16 += step_top + step_top;
            } else if (y > y1i) {
                if (y == y1i + 1 || y == y1i + 2)
                    xe16 = xi * 16;
                xe16 += step_bot + step_bot;
                xe = xe16 >> 4;
            } else {
                xe = xi;
            }
            if (left)
                rect_fill(xo, y, xe - xo + 1, 2, COL_WALL);
            else
                rect_fill(xe, y, xo - xe + 1, 2, COL_WALL);
        }
    }
    /* juntas horizontais dos blocos */
    for (k = 1; k <= 3; k++) {
        int yo = y0o + (y1o - y0o) * k / 4;
        int yi = y0i + (y1i - y0i) * k / 4;
        draw_line(xo, yo, xi, yi, COL_ACCENT);
    }
    /* junta vertical no meio */
    draw_line((xo + xi) / 2, (y0o + y0i) / 2,
              (xo + xi) / 2, (y1o + y1i) / 2, COL_ACCENT);
}

/* parede da frente em blocos, no quadro da profundidade d */
static void draw_front_wall(int d)
{
    int x0 = view_x0(d), x1 = view_x1(d);
    int y0 = view_y0(d), y1 = view_y1(d);
    int k, rows;
    rect_fill(x0, y0, x1 - x0 + 1, y1 - y0 + 1, COL_WALL);
    rows = depth_hh[d] / 6;
    if (rows < 1) rows = 1;
    if (rows > 5) rows = 5;
    for (k = 1; k <= rows; k++) {
        int y = y0 + (y1 - y0) * k / (rows + 1);
        hline(x0, y, x1 - x0 + 1, COL_ACCENT);
    }
    for (k = 1; k <= 3; k++) {
        int x = x0 + (x1 - x0) * k / 4;
        draw_line(x, y0, x, y1, COL_ACCENT);
    }
}

/* placa da saida vista a profundidade d */
static void draw_exit_sign(int d)
{
    int scale = d <= 2 ? 2 : 1;
    int w = text_w("EXIT", scale) + 8;
    int h = 5 * scale + 6;
    int x = CX - w / 2;
    int y = view_y0(d) + 4;
    rect_fill(x, y, w, h, COL_ACCENT);
    rect_outline(x, y, w, h, COL_WALL);
    draw_text(x + 4, y + 3, "EXIT", COL_WALL, scale);
    /* porta embaixo da placa */
    {
        int dw = depth_hw[d] / 2;
        int dh = depth_hh[d];
        if (dw < 8) dw = 8;
        rect_outline(CX - dw / 2, view_y1(d) - dh + 1,
                     dw, dh, COL_WALL);
        plot(CX + dw / 4, view_y1(d) - dh / 2, COL_WALL);
    }
}

static void draw_view(void)
{
    int d, cx, cy, left_dir, right_dir, exit_depth;
    rect_fill(VIEW_X, 18, VIEW_W, 144, COL_BG);
    left_dir = (player_dir + 3) & 3;
    right_dir = (player_dir + 1) & 3;
    cx = player_x;
    cy = player_y;
    exit_depth = -1;
    for (d = 0; d <= 5; d++) {
        int ax0 = view_x0(d), ax1 = view_x1(d);
        int ay0 = view_y0(d), ay1 = view_y1(d);
        int bx0 = view_x0(d + 1), bx1 = view_x1(d + 1);
        int by0 = view_y0(d + 1), by1 = view_y1(d + 1);
        /* linhas de fuga (teto e chao) */
        draw_line(ax0, ay0, bx0, by0, COL_WALL);
        draw_line(ax1, ay0, bx1, by0, COL_WALL);
        draw_line(ax0, ay1, bx0, by1, COL_WALL);
        draw_line(ax1, ay1, bx1, by1, COL_WALL);
        if (has_wall(cx, cy, left_dir))
            draw_side_wall(d, 1);
        if (has_wall(cx, cy, right_dir))
            draw_side_wall(d, 0);
        /* degrau do chao/teto na entrada da proxima celula */
        hline(bx0, by1, bx1 - bx0 + 1, COL_WALL);
        hline(bx0, by0, bx1 - bx0 + 1, COL_WALL);
        if (cx == exit_x && cy == exit_y && d > 0)
            exit_depth = d;
        if (has_wall(cx, cy, player_dir)) {
            draw_front_wall(d + 1);
            break;
        }
        cx += dir_dx[player_dir];
        cy += dir_dy[player_dir];
        if (d == 5) {
            /* corredor segue alem da vista: escuridao */
            rect_fill(bx0, by0, bx1 - bx0 + 1, by1 - by0 + 1,
                      COL_WALL);
        }
    }
    rect_outline(VIEW_X, 18, VIEW_W, 144, COL_WALL);
    if (exit_depth > 0)
        draw_exit_sign(exit_depth);
    /* rex na linha de visada, tamanho pela profundidade */
    update_seen();
    if (rex_seen) {
        int rd = rex_seen_depth;
        int h = depth_hh[rd] * 17 / 10;
        if (h < 10) h = 10;
        draw_rex(CX, view_y1(rd) - 1, h);
    }
}

static void draw_hud(void)
{
    rect_fill(0, 0, SCR_W, 16, COL_WALL);
#ifdef COLOR_CG6
    draw_text(4, 5, "PTS", COL_ACCENT, 1);
    draw_num(18, 5, score, 5, COL_ACCENT);
    draw_text(46, 5, "NIV", COL_ACCENT, 1);
    draw_num(60, 5, (unsigned int)level_no, 2, COL_ACCENT);
    draw_text(74, 5, "VID", COL_ACCENT, 1);
    draw_num(88, 5, (unsigned int)lives, 1, COL_ACCENT);
    draw_text(98, 5, "REX", COL_ACCENT, 1);
    if (rex_dist >= 0 && rex_dist < 99)
        draw_num(114, 5, (unsigned int)rex_dist, 2, COL_ACCENT);
#else
    draw_text(8, 5, "PONTOS", COL_ACCENT, 1);
    draw_num(36, 5, score, 5, COL_ACCENT);
    draw_text(104, 5, "NIVEL", COL_ACCENT, 1);
    draw_num(128, 5, (unsigned int)level_no, 2, COL_ACCENT);
    draw_text(168, 5, "VIDAS", COL_ACCENT, 1);
    draw_num(192, 5, (unsigned int)lives, 1, COL_ACCENT);
    draw_text(216, 5, "REX", COL_ACCENT, 1);
    if (rex_dist >= 0 && rex_dist < 99)
        draw_num(232, 5, (unsigned int)rex_dist, 2, COL_ACCENT);
#endif
}

static void draw_msg_bar(void)
{
    int i, pips;
    rect_fill(0, 166, SCR_W, 26, COL_WALL);
    draw_text_c(169, msg_text(), COL_ACCENT, MSG_SCALE);
    /* pegadas: quanto mais perto o rex, mais marcas acesas */
    if (rex_dist < 0) pips = 0;
    else if (rex_dist <= 2) pips = 5;
    else if (rex_dist <= 4) pips = 4;
    else if (rex_dist <= 6) pips = 3;
    else if (rex_dist <= 9) pips = 2;
    else pips = 1;
    draw_text(8, 184, "PEGADAS", COL_ACCENT, 1);
    for (i = 0; i < 5; i++) {
#ifdef COLOR_CG6
        int x = 40 + i * 8;
#else
        int x = 44 + i * 10;
#endif
        if (i < pips)
            rect_fill(x, 183, 6, 6, COL_ACCENT);
        else
            rect_outline(x, 183, 6, 6, COL_ACCENT);
    }
}

static void draw_all(void)
{
    draw_view();
    draw_hud();
    draw_msg_bar();
}

/* ---------------- partida ---------------- */
static void place_actors(void)
{
    int d;
    player_x = 0;
    player_y = MAZE_H - 1;
    exit_x = MAZE_W - 1;
    exit_y = 0;
    rex_x = MAZE_W - 1;
    rex_y = MAZE_H - 1;
    /* nasce olhando para uma abertura (norte de preferencia) */
    player_dir = 0;
    for (d = 0; d < 4; d++) {
        int cand = (d == 0) ? 0 : (d == 1) ? 1 : (d == 2) ? 2 : 3;
        if (!has_wall(player_x, player_y, cand)) {
            player_dir = cand;
            break;
        }
    }
    visited_set(cell_idx(player_x, player_y));
    bfs_from_player();
    update_msg();
}

static void setup_level(void)
{
    gen_maze();
    place_actors();
}

static void wait_frames(int n)
{
    int i;
    for (i = 0; i < n; i++) {
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
}

/* pego pelo rex: rugido, rex enorme na tela, perde vida */
static void caught_sequence(void)
{
    deaths_count++;
    lives--;
    sfx_start(3);
    rect_fill(VIEW_X, 18, VIEW_W, 144, COL_BG);
    rect_outline(VIEW_X, 18, VIEW_W, 144, COL_WALL);
    draw_rex(CX, 158, 128);
    rect_fill(0, 166, SCR_W, 26, COL_WALL);
    draw_text_c(169, "REX GOT YOU!", COL_ACCENT, MSG_SCALE);
    draw_hud();
    wait_frames(75);
    sound_off();
}

static void escaped_sequence(void)
{
    unsigned int bonus = 500 + (unsigned int)level_no * 100;
    escapes_count++;
    score += bonus;
    mirror_score();
    sfx_start(4);
    rect_fill(VIEW_X, 18, VIEW_W, 144, COL_BG);
    rect_outline(VIEW_X, 18, VIEW_W, 144, COL_WALL);
    draw_text_c(56, "YOU ESCAPED!", COL_ON_BG, MSG_SCALE + 1);
    draw_text_c(88, "BONUS", COL_ON_BG, 2);
    draw_num(CX - 10, 106, bonus, 5, COL_ON_BG);
    draw_text_c(128, "O REX FICOU PARA TRAS", COL_ON_BG, 1);
    draw_hud();
    wait_frames(90);
    sound_off();
}

static int drawn_px, drawn_py, drawn_dir, drawn_rx, drawn_ry;
static int drawn_msg, drawn_lives, drawn_level, drawn_dist;
static unsigned int drawn_score;

static void reset_drawn(void)
{
    drawn_px = player_x; drawn_py = player_y;
    drawn_dir = player_dir;
    drawn_rx = rex_x; drawn_ry = rex_y;
    drawn_msg = msg_code; drawn_lives = lives;
    drawn_level = level_no; drawn_score = score;
    drawn_dist = rex_dist;
}

static int rex_interval(void)
{
    int v = 42 - level_no * 3;
    if (v < 20) v = 20;
    return v;
}

static void play_game(void)
{
    int prev_input = 0xFFFF;
    int cooldown = 0;
    int rex_timer = 0;
    int seen_roared = 0;

    score = 0;
    lives = 3;
    level_no = 1;
    escapes_count = 0;
    deaths_count = 0;
    steps_count = 0;
    turns_count = 0;
    rng_state = (int)ticks * 7 + 12345;
    if ((rng_state & 1) == 0)
        rng_state |= 1;
    setup_level();
    mirror_score();
    clear_bg();
    draw_all();
    reset_drawn();

    for (;;) {
        int input = read_input();
        int acted = 0;

        /* movimento do jogador, com repeticao ao segurar */
        if (cooldown > 0)
            cooldown--;
        if ((input & (MOVE_UP | MOVE_DOWN |
                      MOVE_LEFT | MOVE_RIGHT)) && cooldown == 0) {
            int fresh = ((prev_input & (MOVE_UP | MOVE_DOWN |
                          MOVE_LEFT | MOVE_RIGHT)) == 0);
            if (input & MOVE_LEFT) {
                player_dir = (player_dir + 3) & 3;
                turns_count++;
                acted = 1;
            } else if (input & MOVE_RIGHT) {
                player_dir = (player_dir + 1) & 3;
                turns_count++;
                acted = 1;
            } else {
                int dir = (input & MOVE_UP) ? player_dir
                                            : (player_dir + 2) & 3;
                if (!has_wall(player_x, player_y, dir)) {
                    player_x += dir_dx[dir];
                    player_y += dir_dy[dir];
                    steps_count++;
                    sfx_start(5);
                } else {
                    sfx_start(1);
                }
                acted = 1;
            }
            if (acted)
                cooldown = fresh ? 13 : 9;
        }
        prev_input = input;

        if (acted) {
            int idx = cell_idx(player_x, player_y);
            if (!visited_get(idx)) {
                visited_set(idx);
                score += 25;
                mirror_score();
            }
            bfs_from_player();
            update_msg();
        }

        /* chegou na saida? */
        if (player_x == exit_x && player_y == exit_y) {
            escaped_sequence();
            level_no++;
            setup_level();
            rex_timer = 0;
            seen_roared = 0;
            clear_bg();
            draw_all();
            drawn_px = player_x; drawn_py = player_y;
            drawn_dir = player_dir;
            drawn_rx = rex_x; drawn_ry = rex_y;
            drawn_msg = msg_code; drawn_lives = lives;
            drawn_level = level_no; drawn_score = score;
    drawn_dist = rex_dist;
            prev_input = 0xFFFF;
            continue;
        }

        /* andou para cima do rex? */
        if (player_x == rex_x && player_y == rex_y) {
            caught_sequence();
            if (lives <= 0)
                return;
            place_actors();
            rex_timer = 0;
            seen_roared = 0;
            clear_bg();
            draw_all();
            drawn_px = player_x; drawn_py = player_y;
            drawn_dir = player_dir;
            drawn_rx = rex_x; drawn_ry = rex_y;
            drawn_msg = msg_code; drawn_lives = lives;
            drawn_level = level_no; drawn_score = score;
    drawn_dist = rex_dist;
            prev_input = 0xFFFF;
            continue;
        }

        /* o rex caca, um passo de cada vez */
        rex_timer++;
        if (rex_timer >= rex_interval()) {
            rex_timer = 0;
            rex_step();
            update_msg();
            /* passo audivel: volume pela distancia */
            if (rex_dist <= 2) sfx_vol = 13;
            else if (rex_dist <= 4) sfx_vol = 10;
            else if (rex_dist <= 6) sfx_vol = 7;
            else if (rex_dist <= 9) sfx_vol = 4;
            else sfx_vol = 2;
            if (sfx_frames <= 0)
                sfx_start(6);
            if (rex_x == player_x && rex_y == player_y) {
                update_msg();
                draw_all();
                wait_frames(20);
                caught_sequence();
                if (lives <= 0)
                    return;
                place_actors();
                rex_timer = 0;
                seen_roared = 0;
                clear_bg();
                draw_all();
                drawn_px = player_x; drawn_py = player_y;
                drawn_dir = player_dir;
                drawn_rx = rex_x; drawn_ry = rex_y;
                drawn_msg = msg_code; drawn_lives = lives;
                drawn_level = level_no; drawn_score = score;
    drawn_dist = rex_dist;
                prev_input = 0xFFFF;
                continue;
            }
        }

        /* rugido quando ele ve voce pela primeira vez */
        update_msg();
        if (rex_seen && !seen_roared) {
            seen_roared = 1;
            sfx_start(2);
        }
        if (!rex_seen)
            seen_roared = 0;

        /* redesenha so o que mudou (sem piscar) */
        if (player_x != drawn_px || player_y != drawn_py ||
            player_dir != drawn_dir ||
            rex_x != drawn_rx || rex_y != drawn_ry) {
            draw_view();
            drawn_px = player_x; drawn_py = player_y;
            drawn_dir = player_dir;
            drawn_rx = rex_x; drawn_ry = rex_y;
        }
        if (msg_code != drawn_msg || rex_dist != drawn_dist) {
            draw_msg_bar();
            drawn_msg = msg_code;
        }
        if (score != drawn_score || lives != drawn_lives ||
            level_no != drawn_level || rex_dist != drawn_dist) {
            draw_hud();
            drawn_score = score;
            drawn_lives = lives;
            drawn_level = level_no;
        }
        drawn_dist = rex_dist;

        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
}

/* ---------------- titulo e fim de jogo ---------------- */
static void draw_title(void)
{
    int d;
    clear_bg();
    /* corredor em perspectiva ao fundo */
    for (d = 0; d <= 5; d++) {
        rect_outline(view_x0(d), view_y0(d) - 2,
                     view_x1(d) - view_x0(d) + 1,
                     view_y1(d) - view_y0(d) + 5, COL_WALL);
    }
#ifdef COLOR_CG6
    rect_fill(14, 8, 100, 40, COL_ACCENT);
    rect_outline(14, 8, 100, 40, COL_WALL);
    draw_text_c(14, "3D MONSTER", COL_WALL, 2);
    draw_text_c(28, "MAZE", COL_WALL, 2);
    draw_rex(34, 158, 56);
    draw_text(62, 104, "UM T. REX", COL_ON_BG, 1);
    draw_text(62, 114, "CACA VOCE.", COL_ON_BG, 1);
    draw_text(62, 126, "ACHE A SAIDA", COL_ON_BG, 1);
    draw_text(62, 136, "ANTES DE SER", COL_ON_BG, 1);
    draw_text(62, 146, "PEGO.", COL_ON_BG, 1);
#else
    rect_fill(28, 8, 200, 52, COL_ACCENT);
    rect_outline(28, 8, 200, 52, COL_WALL);
    draw_text_c(14, "3D MONSTER", COL_WALL, 4);
    draw_text_c(38, "MAZE", COL_WALL, 4);
    draw_rex(88, 150, 62);
    rect_fill(128, 96, 120, 62, COL_ACCENT);
    rect_outline(128, 96, 120, 62, COL_WALL);
    draw_text(136, 102, "UM T. REX CACA VOCE", COL_WALL, 1);
    draw_text(136, 124, "ACHE A SAIDA ANTES", COL_WALL, 1);
    draw_text(136, 134, "DE SER PEGO.", COL_WALL, 1);
    draw_text(136, 146, "SEM ARMA. SEM MAPA.", COL_WALL, 1);
#endif
    rect_fill(0, 164, SCR_W, 28, COL_WALL);
    draw_text_c(168, "Q AVANCA  A RECUA  O/P GIRA", COL_ACCENT, 1);
    if (hi_score > 0) {
        draw_text(CX - 52, 180, "RECORDE", COL_ACCENT, 1);
        draw_num(CX - 20, 180, hi_score, 5, COL_ACCENT);
    }
}

static void title_screen(void)
{
    /* prev=0: segurar M/fogo durante o desenho do titulo ja comeca */
    int input, prev = 0;
    draw_title();
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE)) {
                control_joystick_mode =
                    input_fire_joy && !input_fire_key;
                return;
            }
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
            rect_fill(CX - 52, 178, 104, 9, COL_WALL);
            if ((frame_no >> 4) & 1)
                draw_text_c(180, "M TECLADO - FOGO JOYSTICK",
                            COL_ACCENT, 1);
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    clear_bg();
    rect_outline(VIEW_X, 18, VIEW_W, 144, COL_WALL);
    draw_rex(CX, 140, 84);
#ifdef COLOR_CG6
    rect_fill(14, 30, 100, 28, COL_ACCENT);
    rect_outline(14, 30, 100, 28, COL_WALL);
    draw_text_c(38, "FIM DE JOGO", COL_WALL, 2);
#else
    rect_fill(38, 30, 180, 40, COL_ACCENT);
    rect_outline(38, 30, 180, 40, COL_WALL);
    draw_text_c(38, "FIM DE JOGO", COL_WALL, 3);
#endif
    rect_fill(0, 166, SCR_W, 26, COL_WALL);
#ifdef COLOR_CG6
    draw_text(4, 170, "PTS", COL_ACCENT, 1);
    draw_num(18, 170, score, 5, COL_ACCENT);
    draw_text(46, 170, "FUGAS", COL_ACCENT, 1);
    draw_num(68, 170, (unsigned int)escapes_count, 2, COL_ACCENT);
    draw_text(82, 170, "REC", COL_ACCENT, 1);
    draw_num(96, 170, hi_score, 5, COL_ACCENT);
#else
    draw_text(30, 170, "PONTOS", COL_ACCENT, 1);
    draw_num(58, 170, score, 5, COL_ACCENT);
    draw_text(100, 170, "FUGAS", COL_ACCENT, 1);
    draw_num(124, 170, (unsigned int)escapes_count, 2, COL_ACCENT);
    draw_text(150, 170, "RECORDE", COL_ACCENT, 1);
    draw_num(182, 170, hi_score, 5, COL_ACCENT);
#endif
    if (score >= hi_score && score > 0)
        draw_text_c(182, "NOVO RECORDE!", COL_ACCENT, 1);
    else
        draw_text_c(182, "FOGO VOLTA", COL_ACCENT, 1);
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
    frame_no = 0;
    score = 0;
    lives = 3;
    level_no = 1;
    __asm__("\tdi\n");
    gaming_mode_init();
    #ifdef COLOR_CG6
    z80_outp(0x80, 0x98);           /* MC6847 CG6, CSS=0 */
#else
    z80_outp(0x80, 0x9E);           /* MC6847 RG6, CSS=1 */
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
