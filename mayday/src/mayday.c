/*
 * MAYDAY ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Star Wars Zero Company, tatica
 * por turnos da Bit Reactor lancada
 * em 2026 para PC, PlayStation 5 e
 * Xbox Series X/S, sem edicao ZX81
 * nas descricoes publicas. O
 * substituto e MAYDAY, classico com
 * edicao ZX81 (cassete Sinclair
 * Games 4, 1981, ZX81 16K: "reduziu
 * a area de busca a 343 quilometros
 * cubicos do espaco profundo").
 * Slug "mayday" e titulo "Mayday"
 * ausentes dos 414 titulos do
 * repositorio e do catalogo
 * (conferido com grep -i no titulo
 * e no slug), reservado na
 * sequencia 105 sem colisao com os
 * demais titulos dela. Recriacao
 * original a partir da descricao
 * publica, sem ROM, codigo, arte ou
 * texto copiados.
 * Regras: cubo 7x7x7 (343), nave
 * oculta, sonda nas 3 dimensoes,
 * sonar custa 3 de oxigenio e diz a
 * faixa da distancia Manhattan
 * (treino: exata) e quente/frio;
 * ping exato resgata (500+10/O2);
 * asteroide custa 6 a mais e se
 * revela; 5 missoes; vida extra a
 * cada 2000. No titulo, A gira a
 * missao inicial de 1 a 5 e 2
 * alterna normal/treino (9 vidas,
 * oxigenio em dobro, distancia
 * exata).
 * Adaptacoes declaradas: sonda,
 * sonar por faixas, oxigenio,
 * asteroides, missoes, pontuacao e
 * treino.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 105, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, painel em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos.
 */
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#define C_WALL    2
#define C_FRIGHT  0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     1
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: ceu azul, texto amarelo,
 * alien vermelho, chao verde */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    2
#define C_FRIGHT  2
#endif

#ifndef SG6
static void rect_raw(int x, int y, int w, int h, unsigned char c);
#asm
_rect_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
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
    ld a,(ix+6)
    ld (rect_h),a
    ld a,(ix+8)
    or a
    jp z,rect_done
    ld b,a
    ld a,(ix+12)
    ld c,a
    add a,b
    dec a
    ld (rect_x2),a
    ld a,c
    srl a
    srl a
    ld (rect_bx0),a
    ld a,(rect_x2)
    srl a
    srl a
    ld (rect_bx1),a
    ld a,c
    and 3
    add a,a
    ld b,a
    ld a,$FF
rect_m0lp:
    dec b
    jp m,rect_m0ok
    srl a
    jr rect_m0lp
rect_m0ok:
    ld (rect_m0),a
    ld a,(rect_x2)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,$FF
rect_m1lp:
    dec b
    jp m,rect_m1ok
    sla a
    jr rect_m1lp
rect_m1ok:
    ld (rect_m1),a
    ld l,(ix+10)
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(rect_bx0)
    ld e,a
    ld d,0
    add hl,de
rect_row:
    push hl
    ld a,(rect_bx1)
    ld b,a
    ld a,(rect_bx0)
    cp b
    jr z,rect_single
    ld a,(rect_m0)
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(rect_pat)
    and c
    or b
    ld (hl),a
    inc hl
    ld a,(rect_bx1)
    ld b,a
    ld a,(rect_bx0)
    inc a
    cp b
    jr z,rect_last
    ld c,a
    ld a,b
    sub c
    ld b,a
    ld a,(rect_pat)
rect_mid:
    ld (hl),a
    inc hl
    djnz rect_mid
rect_last:
    ld a,(rect_m1)
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(rect_pat)
    and c
    or b
    ld (hl),a
    jr rect_next
rect_single:
    ld a,(rect_m0)
    ld b,a
    ld a,(rect_m1)
    and b
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(rect_pat)
    and c
    or b
    ld (hl),a
rect_next:
    pop hl
    ld de,32
    add hl,de
    ld a,(rect_h)
    dec a
    ld (rect_h),a
    jr nz,rect_row
rect_done:
    pop ix
    ret
rect_pat: db 0
rect_h: db 0
rect_x2: db 0
rect_bx0: db 0
rect_bx1: db 0
rect_m0: db 0
rect_m1: db 0
#endasm

static void rect(int x, int y, int w, int h,
                 unsigned char c)
{
#ifdef MONO
    rect_raw(x, y, w, h, c ? 3 : 0);
#else
    rect_raw(x, y, w, h, c);
#endif
}

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
#endasm
#ifdef MONO
#asm
    ld      (hl), 0xFF
    ldir
#endasm
#else
#asm
    ld      (hl), 0xAA  /* ceu azul CG6 */
    ldir
#endasm
#endif
}
#else /* SG6 */
static unsigned char *sg_target;
static void sg_plot_el(int ex, int ey, unsigned char c);
static const unsigned int sg_row_off[48] = {
    0,0,0,32,32,32,64,64,64,96,96,96,128,128,128,160,160,160,
    192,192,192,224,224,224,256,256,256,288,288,288,320,320,320,
    352,352,352,384,384,384,416,416,416,448,448,448,480,480,480
};
static const unsigned char sg_mask[48][2] = {
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01}
};
#asm
_sg_plot_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+9)
    or a
    jr nz,sgpe_ret
    ld a,(ix+8)
    cp 64
    jr nc,sgpe_ret
    ld b,a
    ld a,(ix+7)
    or a
    jr nz,sgpe_ret
    ld a,(ix+6)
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
    add hl,de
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
    ld b,(hl)
    pop hl
    ld a,(ix+4)
    cp 4
    jr nc,sgpe_clear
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

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c);
#asm
; rect_el em assembly: a versao em C deixava
; a faixa do rio lenta demais na SG6
_rect_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (re_c),a
    rrca
    rrca
    and $C0
    ld (re_col),a
    ld a,(ix+12)
    ld (re_ex),a
    cp 64
    jp nc,re_done
    ld a,(ix+10)
    ld (re_ey),a
    cp 48
    jp nc,re_done
    ld a,(ix+8)
    ld (re_ew),a
    ld a,(ix+6)
    ld (re_eh),a
re_row:
    ld a,(re_eh)
    or a
    jp z,re_done
    dec a
    ld (re_eh),a
    ld a,(re_ey)
    cp 48
    jp nc,re_nextrow
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,(_sg_target)
    add hl,de
    ld a,(re_ex)
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld (re_ptr),hl
    ld a,(re_ey)
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_mask
    add hl,de
    ld (re_mask),hl
    ld a,(re_ew)
    ld (re_i),a
    ld a,(re_ex)
    ld (re_x),a
re_elem:
    ld a,(re_i)
    or a
    jp z,re_nextrow
    dec a
    ld (re_i),a
    ld a,(re_x)
    cp 64
    jp nc,re_nextrow
    and 1
    ld e,a
    ld d,0
    ld hl,(re_mask)
    add hl,de
    ld b,(hl)
    ld hl,(re_ptr)
    ld a,(re_c)
    cp 4
    jp nc,re_clear
    ld a,(hl)
    ld c,a
    ld a,b
    cpl
    and c
    and $3F
    ld c,a
    ld a,(re_col)
    or c
    or b
    ld (hl),a
    jp re_adv
re_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
re_adv:
    ld a,(re_x)
    inc a
    ld (re_x),a
    and 1
    jp nz,re_elem
    ld hl,(re_ptr)
    inc hl
    ld (re_ptr),hl
    jp re_elem
re_nextrow:
    ld a,(re_ey)
    inc a
    ld (re_ey),a
    jp re_row
re_done:
    pop ix
    ret
re_c: db 0
re_col: db 0
re_ex: db 0
re_ey: db 0
re_ew: db 0
re_eh: db 0
re_i: db 0
re_x: db 0
re_ptr: dw 0
re_mask: dw 0
#endasm

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0x00  /* fundo preto SG6 */
    ldir
#endasm
}
#endif

static int slen(const char *s)
{
    int n = 0;
    while (s[n])
        n++;
    return n;
}

static void scopy(char *dst, const char *src)
{
    while ((*dst++ = *src++) != 0)
        ;
}

static void scat(char *dst, const char *src)
{
    scopy(dst + slen(dst), src);
}

static void num_to_str(char *dst, int value)
{
    char tmp[8];
    int i = 0, j = 0;
    if (value == 0)
        tmp[i++] = '0';
    while (value > 0) {
        tmp[i++] = (char)('0' + value % 10);
        value /= 10;
    }
    while (i > 0)
        dst[j++] = tmp[--i];
    dst[j] = 0;
}

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned int font[45] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38
};

static unsigned int glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '+') return font[40];
    if (ch == '/') return font[41];
    if (ch == ':') return font[42];
    if (ch == '.') return font[43];
    if (ch == '=') return font[44];
    return font[0];
}

#ifndef SG6
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,(ix+4)
    and 3
    ld c,a
    ld a,3
    inc b
    dec b
    jr z,plot_noshift
plot_shift:
    sla c
    sla a
    djnz plot_shift
plot_noshift:
    cpl
    ld b,a
    ld l,(ix+6)
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(ix+8)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    and b
    or c
    ld (hl),a
    pop ix
    ret
#endasm
#endif

static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    unsigned int g;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 3)) & 7) & (4 >> col)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    if (scale > 1)
                        rect(x + col * scale, y + r * scale,
                             scale, scale, c);
                    else
                        plot_raw(x + col, y + r, c);
#endif
                }
#ifdef SG6
        x += 4;
#else
        x += 4 * scale;
#endif
    }
}

#ifdef SG6
/* letras de bloco 3x3 (placar/painel SG6) */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        unsigned int g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 6)) & 7) & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

/* linha de texto: apaga a faixa e escreve centrado.
 * row 0..11 nas telas de painel; no jogo, pos e o y
 * (pixels CG6/RG6, elementos SG6). */
static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(0, pos, 64, 3, C_BG);
    x = (64 - (slen(s) << 2)) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - (slen(s) << 3)) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row << 2, s, c);
#else
    text_at(row << 4, s, c);
#endif
}

/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de erajada:
 * linha r pelo latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco) / 01234567 /
 * 89:;,-./ */
#define AY_MIXER 0x5C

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
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 R I Q */
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFB, 0xFD, 0xFD};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x04, 0x02, 0x04};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'R', 'I', 'Q'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 16; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 16; i++)
        if ((cur & (1 << i)) && !(ev_prev & (1 << i))) {
            ev_char = chars[i];
            break;
        }
    ev_prev = cur;
}

static void input_reset(void)
{
    ev_prev = 0;
    ev_char = 0;
}

int held_p, held_o, held_a, held_s, held_k, held_l;
int held_z, held_m;
int held_i, held_q;

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    held_i = held_q = 0;
    if (!control_joystick_mode) {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xFD) & 0x02) held_i = 1;
        if (scan_line(0xFD) & 0x04) held_q = 1;
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
            input_fire_key = 1;
        }
    }
    return input;
}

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
        if (++guard > 40000U) {
            next_frame = ticks;
            break;
        }
    }
}

/* ---------------- som pelo AY-3-8910 --------------------------- */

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
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
    ay_noise(16, 0);
}

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(0, period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0, 0);
}

static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    if (kind == 4)
        ay_noise(12, 8);
    beep(per[kind], 10, kind == 3 ? 6 : 3);
    if (kind == 4)
        ay_noise(16, 0);
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)
static void small_text_at(int pos, const char *s,
                          unsigned char c)
{
#ifdef SG6
    text_at(pos, s, c);
#else
    int x;
    rect(0, pos, 128, 8, C_BG);
    x = (128 - (slen(s) << 2)) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}
/* ---------------- o jogo: CRYSTAL 5 ----------------
/* ---------------- o jogo: MAYDAY ----------------
 * Resgate no cubo 7x7x7 (343): a
 * nave perdida esta numa celula
 * oculta; a sonda (cursor) anda nas
 * 3 dimensoes e o sonar (M/fogo)
 * custa 3 de oxigenio e diz a faixa
 * da distancia Manhattan (treino:
 * distancia exata) e se esquentou
 * ou esfriou desde o ultimo ping.
 * Ping na celula exata resgata:
 * 500 + 10 por oxigenio restante.
 * Ping em asteroide custa 6 a mais
 * e o revela. 5 missoes, oxigenio
 * cai e asteroides sobem; limpar a
 * 5a vence. Vida extra a cada 2000.
 * Adaptacoes declaradas: sonda,
 * sonar por faixas, oxigenio,
 * asteroides, missoes e treino. */
#if defined(SG6)
#define COL_BG     4
#define COL_GRID   2
#define COL_CURSOR 1
#define COL_SHIP   1
#define COL_AST    3
#define COL_PING   3
#define COL_STAR   1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0)
 * sobre fundo branco (1), ZX81 */
#define COL_BG     1
#define COL_GRID   0
#define COL_CURSOR 0
#define COL_SHIP   0
#define COL_AST    0
#define COL_PING   0
#define COL_STAR   0
#else
/* CG6: fundo azul, sonda verde,
 * nave e texto amarelos, perigo
 * vermelho */
#define COL_BG     2
#define COL_GRID   0
#define COL_CURSOR 0
#define COL_SHIP   1
#define COL_AST    3
#define COL_PING   1
#define COL_STAR   1
#endif

#define NLEVELS 5
#define MAXAST 14
#define MAXHIST 16

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int players_mode, cur_player;
int cursor_x, cursor_y, cursor_z;
int ship_x, ship_y, ship_z;
int oxygen_no, pings_no, dist_no, prev_dist;
int rescues_no, retries_no, moves_no;
int ast_n, hist_n, cycle_no;
int ast_x[MAXAST], ast_y[MAXAST], ast_z[MAXAST];
unsigned char ast_seen[MAXAST];
int hist_x[MAXHIST], hist_y[MAXHIST];
int hist_z[MAXHIST], hist_d[MAXHIST];

static unsigned int rng_state;
static int prev_dir, repeat_no, prev_fire;
static int combo_used, prev_up, prev_down;
static int msg_timer, header_key, bottom_key;
static int tone_timer, noise_on, next_extra;
static char msg_buf[24];

static int iabs(int v) { return v < 0 ? -v : v; }

static int rnd7(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 9) % 7U);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 10500 + level_no;
    player_x = cursor_x;
    player_y = cursor_y;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) {
        scat(buf, "-");
        num_to_str(num, -v);
    } else
        num_to_str(num, v);
    scat(buf, num);
}

static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_timer = 90;
    msg_id++;
}

/* caixa em coordenadas logicas
 * 128x192; SG6 vira elementos 64x48 */
static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static int ast_at(int x, int y, int z)
{
    int i;
    for (i = 0; i < ast_n; i++)
        if (ast_x[i] == x && ast_y[i] == y
            && ast_z[i] == z)
            return i;
    return -1;
}

static int hist_at(int x, int y, int z)
{
    int i;
    for (i = hist_n - 1; i >= 0; i--)
        if (hist_x[i] == x && hist_y[i] == y
            && hist_z[i] == z)
            return hist_d[i];
    return -1;
}

/* celula (x,y) da camada atual:
 * origem (10,44), 14x16 logicos */
static void draw_cell(int x, int y)
{
    int ox, oy, d, ai;
    ox = 10 + x * 14;
    oy = 44 + y * 16;
    box_log(ox, oy, 14, 16, COL_BG);
    box_log(ox, oy, 14, 1, COL_GRID);
    box_log(ox, oy, 1, 16, COL_GRID);
    if (((x * 7 + y * 13 + cursor_z * 5) % 9) == 0)
        box_log(ox + 3, oy + 3, 2, 2, COL_STAR);
    d = hist_at(x, y, cursor_z);
    if (d >= 0) {
        box_log(ox + 5, oy + 6, 4, 4, COL_PING);
#ifdef SG6
        {
            char nb[2];
            nb[0] = (char)('0' + (d > 9 ? 9 : d));
            nb[1] = 0;
            mini_text(ox >> 1, (oy >> 2) + 1, nb,
                      COL_PING);
        }
#else
        {
            char nb[2];
            nb[0] = (char)('0' + (d > 9 ? 9 : d));
            nb[1] = 0;
            draw_text_xy(ox + 1, oy + 1, nb,
                         COL_PING, 1);
        }
#endif
    }
    ai = ast_at(x, y, cursor_z);
    if (ai >= 0 && ast_seen[ai]) {
        box_log(ox + 3, oy + 4, 8, 7, COL_AST);
        box_log(ox + 5, oy + 2, 4, 11, COL_AST);
        box_log(ox + 5, oy + 6, 2, 2, COL_BG);
    }
    if (x == cursor_x && y == cursor_y) {
        box_log(ox, oy, 14, 2, COL_CURSOR);
        box_log(ox, oy + 14, 14, 2, COL_CURSOR);
        box_log(ox, oy, 2, 16, COL_CURSOR);
        box_log(ox + 12, oy, 2, 16, COL_CURSOR);
        box_log(ox + 6, oy + 7, 2, 2, COL_CURSOR);
    }
}

static void draw_layers(void)
{
    int z;
    for (z = 0; z < 7; z++) {
        box_log(112, 44 + z * 16, 12, 14,
                z == cursor_z ? COL_CURSOR : COL_BG);
        box_log(112, 44 + z * 16, 12, 1, COL_GRID);
#ifdef SG6
        {
            char nb[2];
            nb[0] = (char)('1' + z);
            nb[1] = 0;
            mini_text(57, 11 + z * 4, nb,
                      z == cursor_z ? COL_BG : COL_PING);
        }
#else
        {
            char nb[2];
            nb[0] = (char)('1' + z);
            nb[1] = 0;
            draw_text_xy(116, 48 + z * 16, nb,
                         z == cursor_z ? COL_BG
                                       : COL_PING, 1);
        }
#endif
    }
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "M", level_no);
    if (players_mode == 2)
        scat(buf, " TREINO");
    else
        pair(buf, " V", lives);
    pair(buf, " RESG", rescues_no);
    panel_line(1, buf, C_ACC);
}

static void draw_bottom(void)
{
    char buf[40];
    if (msg_timer > 0) {
        panel_line(11, msg_buf, C_ACC);
        return;
    }
    buf[0] = 0;
    pair(buf, "O2 ", oxygen_no);
    pair(buf, " CAM ", cursor_z + 1);
    pair(buf, " PING ", pings_no);
    panel_line(11, buf, C_TXT);
}

static void draw_field(void)
{
    int x, y, hk, bk;
    sync_score();
    hk = (int)score * 7 + lives * 131 + level_no * 4
        + rescues_no * 17 + players_mode;
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
    box_log(0, 32, 128, 16, COL_BG);
    {
        char buf[40];
        buf[0] = 0;
        pair(buf, "X", cursor_x + 1);
        pair(buf, " Y", cursor_y + 1);
        pair(buf, " Z", cursor_z + 1);
        if (dist_no >= 0) {
            if (players_mode == 2)
                pair(buf, " DIST ", dist_no);
            else if (dist_no == 0)
                scat(buf, " AQUI!");
            else if (dist_no <= 2)
                scat(buf, " PERTO");
            else if (dist_no <= 5)
                scat(buf, " MEDIO");
            else if (dist_no <= 9)
                scat(buf, " LONGE");
            else
                scat(buf, " MUITO LONGE");
        } else
            scat(buf, " SEM SINAL");
        small_text_at(
#ifdef SG6
            8,
#else
            34,
#endif
            buf, C_TXT);
    }
    for (y = 0; y < 7; y++)
        for (x = 0; x < 7; x++)
            draw_cell(x, y);
    box_log(10 + 7 * 14, 44, 1, 7 * 16, COL_GRID);
    box_log(10, 44 + 7 * 16, 7 * 14, 1, COL_GRID);
    draw_layers();
    bk = msg_id * 1000 + (msg_timer > 0 ? 500 : 0)
        + oxygen_no * 10 + cursor_z;
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

/* cena do titulo: nave e estrelas */
static const unsigned char scene_boxes[] =
    "\60\54\30\6\3\54\60\42\6\3\64\46\14\10\3"
    "\70\42\6\6\2\46\62\10\10\2\112\62\10\10\2"
    "\0\126\200\4\2\0\134\200\1\0"
    "\20\44\3\3\2\150\40\3\3\2\36\70\4\4\2"
    "\130\70\4\4\2\377";
static const unsigned char scene_col[4] = {
    COL_BG, COL_GRID, COL_STAR, COL_SHIP
};

static void draw_scene_title(void)
{
    const unsigned char *b;
    box_log(0, 32, 128, 48, COL_BG);
    b = scene_boxes;
    while (*b != 255) {
        box_log(b[0], b[1], b[2], b[3], scene_col[b[4]]);
        b += 5;
    }
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "MAYDAY", "ZX81 16K",
        "CUBO 7X7X7 343", "SONDE COM M",
        "RESGATE A NAVE", "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    buf[0] = 0;
    pair(buf, "MISSAO ", skill_mode);
    scat(buf, players_mode == 2 ? " TREINO"
                                : " NORMAL");
    panel_line(11, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "MISSAO ", skill_mode);
    scat(buf, players_mode == 2 ? " TREINO"
                                : " NORMAL");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[9] = {"AJUDA",
        "O P ESQ DIR", "I SOBE Q DESCE",
        "A Z CAMADA", "M SONAR -3 O2",
        "JOY FOGO SONAR", "FOGO+I/Q CAMADA",
        "PERTO MEDIO LONGE", "ASTEROIDE -6 O2"};
    clear_screen();
    panel_lines(ls, 9, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, end_reason == 1 ? "VOCE VENCEU!"
                                  : "SEM VIDAS",
               C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MISSAO ", level_no);
    pair(buf, " RESG ", rescues_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, end_reason == 1 ? "CINCO RESGATES"
               : rescues_no >= 3 ? "QUASE LA"
               : rescues_no >= 1 ? "BOM CAMINHO"
                                 : "TREINE MAIS",
               C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames,
                     int noise)
{
    ay_tone(0, period, vol);
    if (noise) {
        ay_noise(10, 9);
        noise_on = 1;
    }
    tone_timer = frames;
}

static void load_mission(void)
{
    int i, tries;
    cursor_x = 3;
    cursor_y = 3;
    cursor_z = 3;
    oxygen_no = 46 - level_no * 2 - cycle_no * 4;
    if (oxygen_no < 24)
        oxygen_no = 24;
    if (players_mode == 2)
        oxygen_no += oxygen_no;
    pings_no = 0;
    dist_no = -1;
    prev_dist = -1;
    hist_n = 0;
    rng_state = (unsigned int)(frame_no * 977
                + level_no * 131 + games * 17
                + rescues_no * 57 + deaths * 31
                + retries_no * 7 + 10501);
    do {
        ship_x = rnd7();
        ship_y = rnd7();
        ship_z = rnd7();
    } while (ship_x == 3 && ship_y == 3 && ship_z == 3);
    ast_n = 3 + level_no * 2;
    if (ast_n > MAXAST)
        ast_n = MAXAST;
    for (i = 0; i < ast_n; i++) {
        tries = 0;
        do {
            ast_x[i] = rnd7();
            ast_y[i] = rnd7();
            ast_z[i] = rnd7();
            tries++;
        } while (tries < 60
                 && ((ast_x[i] == ship_x
                      && ast_y[i] == ship_y
                      && ast_z[i] == ship_z)
                     || (ast_x[i] == 3 && ast_y[i] == 3
                         && ast_z[i] == 3)
                     || ast_at(ast_x[i], ast_y[i],
                               ast_z[i]) != i));
        ast_seen[i] = 0;
    }
    prev_dir = 0;
    repeat_no = 0;
    header_key = -999;
    bottom_key = -999;
    clear_screen();
    sync_score();
    draw_field();
}

static void start_game(void)
{
    score = 0;
    lives = players_mode == 2 ? 9 : 3;
    level_no = skill_mode;
    rescues_no = 0;
    retries_no = 0;
    deaths = 0;
    moves_no = 0;
    cycle_no = 0;
    end_reason = 0;
    tone_timer = 0;
    noise_on = 0;
    next_extra = 2000;
    prev_fire = 1;   /* quem comecou nao sonda */
    combo_used = 1;
    prev_up = 0;
    prev_down = 0;
    game_state = 2;
    load_mission();
    set_msg("ACHE A NAVE!");
    draw_field();
}

static void setup_game(void)
{
    games++;
    cur_player = 0;
    start_game();
    sfx_flag();
}

static void game_over(void)
{
    sync_score();
    game_state = 5;
    draw_game_over();
    if (end_reason == 1)
        sfx_fanfare();
    else
        sfx_bad();
}

static void add_score(int pts)
{
    score += pts;
    if ((int)score >= next_extra) {
        lives++;
        next_extra += 2000;
        set_msg("VIDA EXTRA!");
    }
}

static void die(const char *why)
{
    deaths++;
    lives--;
    if (lives <= 0) {
        lives = 0;
        end_reason = 2;
        sync_score();
        game_over();
        return;
    }
    load_mission();
    set_msg(why);
    tone_set(500, 10, 6, 1);
    draw_field();
}

static void retry_level(void)
{
    retries_no++;
    die("RECOMECOU!");
}

static void rescue(void)
{
    int bonus;
    bonus = 500 + oxygen_no * 10;
    add_score(bonus);
    rescues_no++;
    tone_set(128, 10, 6, 0);
    if (level_no >= NLEVELS) {
        end_reason = 1;
        game_over();
        return;
    }
    level_no++;
    load_mission();
    set_msg("NAVE RESGATADA!");
    draw_field();
}

static void ping(void)
{
    int d, ai;
    pings_no++;
    oxygen_no -= 3;
    d = iabs(cursor_x - ship_x)
        + iabs(cursor_y - ship_y)
        + iabs(cursor_z - ship_z);
    prev_dist = dist_no;
    dist_no = d;
    if (hist_n < MAXHIST) {
        hist_x[hist_n] = cursor_x;
        hist_y[hist_n] = cursor_y;
        hist_z[hist_n] = cursor_z;
        hist_d[hist_n] = d;
        hist_n++;
    } else {
        int i;
        for (i = 1; i < MAXHIST; i++) {
            hist_x[i - 1] = hist_x[i];
            hist_y[i - 1] = hist_y[i];
            hist_z[i - 1] = hist_z[i];
            hist_d[i - 1] = hist_d[i];
        }
        hist_x[MAXHIST - 1] = cursor_x;
        hist_y[MAXHIST - 1] = cursor_y;
        hist_z[MAXHIST - 1] = cursor_z;
        hist_d[MAXHIST - 1] = d;
    }
    if (d == 0) {
        rescue();
        return;
    }
    ai = ast_at(cursor_x, cursor_y, cursor_z);
    if (ai >= 0 && !ast_seen[ai]) {
        ast_seen[ai] = 1;
        oxygen_no -= 6;
        set_msg("ASTEROIDE! -6 O2");
        tone_set(510, 10, 6, 1);
    } else if (prev_dist >= 0 && d < prev_dist) {
        set_msg("ESQUENTOU!");
        tone_set(170, 9, 3, 0);
    } else if (prev_dist >= 0 && d > prev_dist) {
        set_msg("ESFRIOU...");
        tone_set(360, 9, 3, 0);
    } else {
        set_msg("SINAL RECEBIDO");
        tone_set(220, 9, 3, 0);
    }
    if (oxygen_no <= 0) {
        oxygen_no = 0;
        die("SEM OXIGENIO!");
        return;
    }
    bottom_key = -999;
    draw_field();
}

static void step_dir(int dir)
{
    int nx, ny, nz;
    nx = cursor_x;
    ny = cursor_y;
    nz = cursor_z;
    if (dir == 1) nx--;
    if (dir == 2) nx++;
    if (dir == 3) ny--;
    if (dir == 4) ny++;
    if (dir == 5) nz++;
    if (dir == 6) nz--;
    if (nx < 0 || nx > 6 || ny < 0 || ny > 6
        || nz < 0 || nz > 6) {
        tone_set(500, 6, 2, 0);
        return;
    }
    cursor_x = nx;
    cursor_y = ny;
    cursor_z = nz;
    moves_no++;
    tone_set(300, 4, 1, 0);
    draw_field();
}

static void play_frame(int input)
{
    int dir, fire, up, down;
    dir = 0;
    fire = 0;
    up = 0;
    down = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) dir = 1;
        if (input & MOVE_RIGHT) dir = 2;
        if (input & MOVE_UP) up = 1;
        if (input & MOVE_DOWN) down = 1; /* Q=baixo */
        if (input & MOVE_FIRE) fire = 1;
        if (fire && up && !prev_up) {
            combo_used = 1;
            step_dir(5);
        } else if (fire && down && !prev_down) {
            combo_used = 1;
            step_dir(6);
        } else if (!fire) {
            if (up) dir = 3;
            if (down) dir = 4;
        }
        if (!fire && prev_fire && !combo_used)
            ping();
        if (fire && !prev_fire)
            combo_used = 0;
        prev_fire = fire;
        prev_up = up;
        prev_down = down;
    } else {
        if (held_o) dir = 1;
        if (held_p) dir = 2;
        if (held_i) dir = 3;
        if (held_q) dir = 4;
        if (held_a) dir = 5;
        if (held_z) dir = 6;
        if (held_m) fire = 1;
        if (fire && !prev_fire)
            ping();
        prev_fire = fire;
    }
    if (game_state != 2)
        return;
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            if (noise_on) {
                ay_noise(16, 0);
                noise_on = 0;
            }
        }
    }
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) {
            bottom_key = -999;
            draw_field();
        }
    }
    if (dir == 0) {
        repeat_no = 0;
        prev_dir = 0;
    } else if (dir != prev_dir || repeat_no == 0) {
        prev_dir = dir;
        repeat_no = 7;
        step_dir(dir);
    } else {
        repeat_no--;
        if (repeat_no <= 0) {
            repeat_no = 5;
            step_dir(dir);
        }
    }
}
#define MC_PLAY    ((volatile unsigned char *)0x0104)
#define MC_PLAYMX  ((volatile unsigned char *)0x0105)
#define MC_HEAD    ((volatile unsigned char *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile unsigned char *)0x010B)
#define MC_JOB     ((volatile unsigned char *)0x0120)
#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)
#define MC_JOBM    ((volatile unsigned char *)0x0130)
#define MC_DSNAM   ((volatile unsigned int *)0x0163)
#define MC_DENAM   ((volatile unsigned int *)0x0165)

static void gaming_mode_init(void)
{
    volatile unsigned char *page =
        (volatile unsigned char *)0x0100;
    memset((void *)page, 0xFF, 256);
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    memset((void *)MC_RECORD, 0, 16);
    *MC_JOB = 0xC9;
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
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
    int i;
    round_no = 10501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;            /* missao inicial */
    players_mode = 1;          /* 1 normal, 2 treino */
    cur_player = 0;
    lives = 3;
    level_no = 1;
    cursor_x = 3;
    cursor_y = 3;
    cursor_z = 3;
    ship_x = 0;
    ship_y = 0;
    ship_z = 0;
    oxygen_no = 44;
    dist_no = -1;
    prev_dist = -1;
    rescues_no = 0;
    ast_n = 0;
    hist_n = 0;
    for (i = 0; i < MAXAST; i++) {
        ast_x[i] = -20;
        ast_y[i] = -20;
        ast_z[i] = -20;
        ast_seen[i] = 0;
    }
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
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
    input_reset();
    __asm__("\tei\n");
    sync_score();
    draw_title();
    for (;;) {
        int input;
        if (game_state != 2 || (frame_no & 3) == 0)
            poll_input();
        else
            ev_char = 0;
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > NLEVELS)
                    skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else if (ev_char == 'R')
                retry_level();
            else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
