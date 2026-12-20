/*
 * CHECKERS ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada: Checkers,
 * Biocal Software, para TS1000 (versao
 * americana do ZX81), 16K, com jogo de
 * demonstracao e modo 2 jogadores
 * (lista de jogos Timex/Sinclair).
 * Titulo distinto de Draughts, ja
 * convertido neste conjunto; slug
 * checkers ausente do catalogo e do
 * repo. Recriacao original das regras
 * americanas 8x8 a partir de descricao
 * publica, sem ROM, codigo ou arte
 * copiados. Adaptacoes declaradas:
 * cursor com selecao em duas etapas
 * (peca e destino), captura obrigatoria,
 * captura multipla encadeada, dama anda
 * 1 casa na diagonal, CPU em 3 niveis,
 * modos contra CPU, 2 jogadores e
 * demonstracao, empate apos 80 lances
 * sem captura.
 * Teclado O/P/A/Z move o cursor,
 * M/espaco/ENTER seleciona/confirma,
 * T pausa; joystick 1 direcoes e fogo
 * (Q e o baixo do joystick 1, nao usado
 * no teclado). Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 117, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (desenho preto
 * sobre fundo branco), SG6 -DSG6 $60
 * (A/S global, placar em letras de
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
 * ameaca vermelha, gema verde */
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
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row * 4, s, c);
#else
    text_at(row * 16, s, c);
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
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[15] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD};
    static const unsigned char mask[15] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04};
    static const char chars[15] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 15; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 15; i++)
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

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M corre (seguradas). Q nao e
         * usado no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (y1 & 0x01) { held_a = 1; input |= MOVE_UP; }
        if (scan_line(0xFB) & 0x08) { held_z = 1; input |= MOVE_DOWN; }
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
            input_fire_key = 1;
            input |= MOVE_FIRE;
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

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
}

/* som sem bloquear o jogo: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga (rebote e tijolo
 * acontecem toda hora neste jogo) */
static int sfx_left;
static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    ay_tone(0, per[kind], 10);
    sfx_left = kind == 3 ? 18 : 4;
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}



/* ---------------- o jogo: CHECKERS ----------------
 * Damas americanas 8x8: 12 pecas por
 * lado nas casas escuras, homem anda e
 * captura 1 casa na diagonal para a
 * frente, dama anda/captura 1 casa em
 * qualquer diagonal, captura obrigatoria
 * e multipla encadeada, promocao na
 * ultima fileira encerra o lance.
 * Lado de baixo = jogador (vermelho),
 * lado de cima = CPU (azul). */
#if defined(SG6)
#define SQ_L 1
#define SQ_D 2
#define P_HUM 3
#define P_CPU 0
#define P_MARK 1
#define CUR_C 3
#define CUR_B 1
#elif defined(MONO)
#define SQ_L 1
#define SQ_D 0
#define P_HUM 0
#define P_CPU 1
#define P_MARK 1
#define CUR_C 0
#define CUR_B 1
#else
#define SQ_L 1
#define SQ_D 0
#define P_HUM 3
#define P_CPU 2
#define P_MARK 1
#define CUR_C 1
#define CUR_B 3
#endif

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, exit_open;
int phase_no, kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no, exit_x, exit_y, treasure_left, facing_no;
int guard_no, reveal_no, lamp_left;
int speed_no, dist_no, scroll_no;
int ball_dx, ball_dy;
int treasure_x[1], treasure_y[1];
unsigned char treasure_state[1];
int guard_x[12], guard_y[12];
unsigned char guard_state[12];
unsigned char guard_speed[12];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
unsigned char cell_state[64];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[16];
int word_len, errors_no, max_errors;

int diff_opt, mode_opt, first_opt;
unsigned char board_cells[64];
/* nao-static: o sccz80 ja serviu valor
 * velho de static em sync_score */
int human_pieces, cpu_pieces, move_count;
int sel_x, sel_y, must_cap, winner_no;
int last_from, last_to, chain_no;
static int cpu_timer, halfmove_no;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;
static int hud_key_a, hud_key_b;

/* tabuleiros e lances da busca da CPU */
static unsigned char sboard[4][64];
static int smv_from[4][40];
static int smv_to[4][40];
static int smv_cap[4][40];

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
    msg_id++;
}

static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}

static int side_of(int piece)
{
    if (piece == 1 || piece == 2) return 0;
    if (piece == 3 || piece == 4) return 1;
    return -1;
}

static int is_king(int piece)
{
    if (piece == 2 || piece == 4) return 1;
    return 0;
}

/* gera lances do lado (0 baixo, 1 cima)
 * no tabuleiro b; se houver captura, so
 * capturas (obrigatoria). Devolve a
 * quantidade. Sem soma de booleanos. */
static int gen_moves(unsigned char *b, int side,
                     int *mfrom, int *mto, int *mcap)
{
    int n, caps, x, y, dx, dy, nx, ny, jx, jy;
    int piece, mid, dir;
    n = 0;
    caps = 0;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            piece = b[y * 8 + x];
            if (side_of(piece) != side) continue;
            for (dy = -1; dy <= 1; dy += 2) {
                for (dx = -1; dx <= 1; dx += 2) {
                    if (!is_king(piece)) {
                        dir = side == 0 ? -1 : 1;
                        if (dy != dir) continue;
                    }
                    nx = x + dx;
                    ny = y + dy;
                    if (nx < 0 || nx > 7) continue;
                    if (ny < 0 || ny > 7) continue;
                    if (b[ny * 8 + nx] == 0) {
                        if (!caps && n < 40) {
                            mfrom[n] = y * 8 + x;
                            mto[n] = ny * 8 + nx;
                            mcap[n] = -1;
                            n++;
                        }
                    } else {
                        mid = b[ny * 8 + nx];
                        if (side_of(mid) == side)
                            continue;
                        jx = x + dx * 2;
                        jy = y + dy * 2;
                        if (jx < 0 || jx > 7) continue;
                        if (jy < 0 || jy > 7) continue;
                        if (b[jy * 8 + jx] != 0)
                            continue;
                        if (!caps) {
                            caps = 1;
                            n = 0;
                        }
                        if (n < 40) {
                            mfrom[n] = y * 8 + x;
                            mto[n] = jy * 8 + jx;
                            mcap[n] = ny * 8 + nx;
                            n++;
                        }
                    }
                }
            }
        }
    }
    return n;
}

static int any_capture_at(unsigned char *b, int pos)
{
    int mf[40], mt[40], mc[40];
    int n, i, side;
    side = side_of(b[pos]);
    if (side < 0) return 0;
    n = gen_moves(b, side, mf, mt, mc);
    for (i = 0; i < n; i++) {
        if (mc[i] >= 0) {
            if (mf[i] == pos) return 1;
        }
    }
    return 0;
}

/* aplica lance; devolve 1 se promoveu */
static int apply_move(unsigned char *b, int from,
                      int to, int cap)
{
    int piece;
    piece = b[from];
    b[from] = 0;
    if (cap >= 0) b[cap] = 0;
    b[to] = (unsigned char)piece;
    if (piece == 1) {
        if (to < 8) {
            b[to] = 2;
            return 1;
        }
    }
    if (piece == 3) {
        if (to >= 56) {
            b[to] = 4;
            return 1;
        }
    }
    return 0;
}

static int eval_board(unsigned char *b, int side)
{
    int i, piece, v, total;
    total = 0;
    for (i = 0; i < 64; i++) {
        piece = b[i];
        if (piece == 0) continue;
        if (is_king(piece))
            v = 175;
        else {
            v = 100;
            if (side_of(piece) == 0)
                v = v + (7 - i / 8) * 3;
            else
                v = v + (i / 8) * 3;
        }
        if (side_of(piece) == side)
            total = total + v;
        else
            total = total - v;
    }
    return total;
}

static int search(int depth, int side)
{
    int n, i, j, best, val, kinged;
    unsigned char *b;
    b = sboard[depth];
    if (depth == 0)
        return eval_board(b, side);
    n = gen_moves(b, side, smv_from[depth],
                  smv_to[depth], smv_cap[depth]);
    if (n == 0) return -10000 - depth * 10;
    best = -20000;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 64; j++)
            sboard[depth - 1][j] = b[j];
        kinged = apply_move(sboard[depth - 1],
                            smv_from[depth][i],
                            smv_to[depth][i],
                            smv_cap[depth][i]);
        (void)kinged;
        val = -search(depth - 1, side ? 0 : 1);
        if (val > best) best = val;
    }
    return best;
}

/* escolhe um lance da CPU p/ o lado;
 * devolve indice via ponteiros */
static int cpu_choose(int side, int *ofrom,
                      int *oto, int *ocap)
{
    int depth, n, i, j, best, val, pick, jitter;
    depth = diff_opt + 1;
    for (j = 0; j < 64; j++)
        sboard[depth][j] = board_cells[j];
    n = gen_moves(sboard[depth], side,
                  smv_from[depth], smv_to[depth],
                  smv_cap[depth]);
    if (n == 0) return 0;
    best = -30000;
    pick = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 64; j++)
            sboard[depth - 1][j] = board_cells[j];
        apply_move(sboard[depth - 1],
                   smv_from[depth][i],
                   smv_to[depth][i],
                   smv_cap[depth][i]);
        if (depth > 1)
            val = -search(depth - 1, side ? 0 : 1);
        else
            val = eval_board(sboard[0], side);
        if (smv_cap[depth][i] >= 0)
            val = val + 5;
        jitter = 0;
        if (diff_opt == 0) jitter = rng_next(70);
        if (diff_opt == 1) jitter = rng_next(16);
        val = val + jitter;
        if (val > best) {
            best = val;
            pick = i;
        }
    }
    *ofrom = smv_from[depth][pick];
    *oto = smv_to[depth][pick];
    *ocap = smv_cap[depth][pick];
    return 1;
}

static void count_pieces(void)
{
    int i;
    human_pieces = 0;
    cpu_pieces = 0;
    for (i = 0; i < 64; i++) {
        if (side_of(board_cells[i]) == 0)
            human_pieces++;
        if (side_of(board_cells[i]) == 1)
            cpu_pieces++;
    }
    /* espelhos atualizados aqui mesmo: em
     * sync_score o sccz80 servia valor velho */
    lives = human_pieces;
    level_no = cpu_pieces;
    enemy_no = cpu_pieces;
    guard_no = cpu_pieces;
}

static void sync_score(void)
{
    int i;
    count_pieces();
    if (score > hi_score)
        hi_score = score;
    round_no = 11700 + move_count;
    /* leitura volatil: o sccz80 ja serviu
     * valor velho destas contagens aqui */
    lives = *(volatile int *)&human_pieces;
    level_no = *(volatile int *)&cpu_pieces;
    enemy_no = *(volatile int *)&cpu_pieces;
    guard_no = *(volatile int *)&cpu_pieces;
    quota_no = must_cap;
    phase_no = cur_player;
    cell_x = player_x;
    cell_y = player_y;
    target_x = sel_x;
    target_y = sel_y;
    exit_x = last_from;
    exit_y = last_to;
    treasure_left = cpu_pieces;
    treasure_got = hits_no;
    kills_no = hits_no;
    deaths = 12 - human_pieces;
    time_left = halfmove_no;
    timer_no = cpu_timer;
    bullet_no = shots_no;
    facing_no = diff_opt;
    speed_no = mode_opt;
    dist_no = winner_no;
    errors_no = chain_no;
    for (i = 0; i < 64; i++)
        cell_state[i] = board_cells[i];
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

/* ---------------- desenho do tabuleiro ---------------- */

static void draw_cell(int cx, int cy)
{
    int piece, dark;
    piece = board_cells[cy * 8 + cx];
    dark = (cx + cy) & 1;
#ifdef SG6
    /* celula 6x4 alinhada ao byte SG6;
     * peca = faixa central, dama = miolo */
    rect_el(8 + cx * 6, 8 + cy * 4, 6, 4,
            dark ? SQ_D : SQ_L);
    if (piece) {
        rect_el(8 + cx * 6, 9 + cy * 4, 6, 2,
                side_of(piece) == 0 ? P_HUM : P_CPU);
        if (is_king(piece))
            rect_el(10 + cx * 6, 9 + cy * 4, 2, 2,
                    P_MARK);
    }
#else
    {
        int x, y;
        x = 20 + cx * 11;
        y = 40 + cy * 11;
        rect(x, y, 11, 11, dark ? SQ_D : SQ_L);
        if (piece) {
#ifdef MONO
            /* anel claro + miolo da cor */
            rect(x + 1, y + 1, 9, 9, P_MARK);
#endif
            rect(x + 2, y + 2, 7, 7,
                 side_of(piece) == 0 ? P_HUM : P_CPU);
            if (is_king(piece))
                rect(x + 4, y + 4, 3, 3, P_MARK);
#ifdef MONO
            if (side_of(piece) == 1)
                rect(x + 4, y + 4, 3, 3, SQ_D);
#endif
        }
    }
#endif
}

static void draw_cursor(void)
{
#ifdef SG6
    rect_el(8 + player_x * 6, 8 + player_y * 4,
            6, 1, CUR_C);
    rect_el(8 + player_x * 6, 11 + player_y * 4,
            6, 1, CUR_C);
#else
    int x, y;
    x = 20 + player_x * 11;
    y = 40 + player_y * 11;
    rect(x, y, 11, 2, CUR_C);
    rect(x, y + 9, 11, 2, CUR_C);
    rect(x, y, 2, 11, CUR_C);
    rect(x + 9, y, 2, 11, CUR_C);
    rect(x + 2, y + 2, 7, 1, CUR_B);
    rect(x + 2, y + 8, 7, 1, CUR_B);
    rect(x + 2, y + 2, 1, 7, CUR_B);
    rect(x + 8, y + 2, 1, 7, CUR_B);
#endif
    if (sel_x >= 0) {
        /* marca a peca selecionada */
#ifdef SG6
        rect_el(8 + sel_x * 6, 8 + sel_y * 4,
                6, 1, P_MARK);
        rect_el(8 + sel_x * 6, 11 + sel_y * 4,
                6, 1, P_MARK);
#else
        int sx, sy;
        sx = 20 + sel_x * 11;
        sy = 40 + sel_y * 11;
        rect(sx + 4, sy, 3, 2, P_MARK);
        rect(sx + 4, sy + 9, 3, 2, P_MARK);
#endif
    }
}

static void draw_board(void)
{
    int cx, cy;
    for (cy = 0; cy < 8; cy++)
        for (cx = 0; cx < 8; cx++)
            draw_cell(cx, cy);
    draw_cursor();
}

static void draw_line_cached(int idx, int row,
                             const char *s,
                             unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 20; i++) {
            if (last_lines[idx][i] != s[i]) {
                same = 0;
                break;
            }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && s[i]; i++)
        last_lines[idx][i] = s[i];
    last_lines[idx][i] = 0;
    panel_line(row, s, c);
}

static const char *turn_name(void)
{
    if (mode_opt == 2) return "DEMO CPU X CPU";
    if (mode_opt == 1)
        return cur_player ? "VEZ DO JOG 2"
                          : "VEZ DO JOG 1";
    return cur_player ? "CPU PENSA" : "SUA VEZ";
}

static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    count_pieces();
    ka = human_pieces * 100 + cpu_pieces
         + move_count * 10000;
    kb = msg_id * 10 + cur_player * 1000
         + game_state + must_cap * 100;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    if (mode_opt == 1) {
        pair(buf, "J1 ", human_pieces);
        pair(buf, " J2 ", cpu_pieces);
    } else {
        pair(buf, "VOCE ", human_pieces);
        pair(buf, " CPU ", cpu_pieces);
    }
    draw_line_cached(0, 0, buf, C_TXT);
    draw_line_cached(1, 1, turn_name(), C_ACC);
#ifdef SG6
    draw_line_cached(2, 10, msg_buf, C_TXT);
#else
    draw_line_cached(2, 8, msg_buf, C_TXT);
#endif
    lines_valid = 1;
}

static void draw_field_full(void)
{
    clear_screen();
    draw_board();
#ifndef SG6
    panel_line(9, "M SELECIONA", C_ACC);
    panel_line(10, "CAPTURA OBRIG.", C_TXT);
    panel_line(11, "T PAUSA", C_ACC);
#else
    panel_line(11, "M SELECIONA", C_ACC);
#endif
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void setup_board(void)
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            board_cells[y * 8 + x] = 0;
            if ((x + y) & 1) {
                if (y < 3)
                    board_cells[y * 8 + x] = 3;
                if (y > 4)
                    board_cells[y * 8 + x] = 1;
            }
        }
}

static void update_must_cap(void)
{
    int mf[40], mt[40], mc[40];
    int n;
    n = gen_moves(board_cells, cur_player,
                  mf, mt, mc);
    must_cap = 0;
    if (n > 0) {
        if (mc[0] >= 0) must_cap = 1;
    }
}

static void setup_game(void)
{
    games++;
    score = 0;
    hits_no = 0;
    kills_no = 0;
    shots_no = 0;
    move_count = 0;
    chain_no = 0;
    halfmove_no = 0;
    winner_no = -1;
    end_reason = 0;
    sel_x = -1;
    sel_y = -1;
    last_from = -1;
    last_to = -1;
    player_x = 0;
    player_y = 5;
    cur_player = first_opt ? 1 : 0;
    cpu_timer = 25;
    rng_state = (unsigned int)(23456 + frame_no * 131);
    setup_board();
    update_must_cap();
    game_state = 2;
    if (mode_opt == 2)
        set_msg("DEMONSTRACAO");
    else if (cur_player == 1 && mode_opt == 0)
        set_msg("CPU COMECA");
    else
        set_msg("SELECIONE PECA");
    draw_field_full();
}

static void draw_title_status(void);
static void draw_title(void)
{
    int cx, cy, piece, dark;
    clear_screen();
    panel_line(0, "CHECKERS", C_ACC);
    panel_line(1, "DAMAS 8X8 ZX81", C_TXT);
    setup_board();
    for (cy = 0; cy < 8; cy++)
        for (cx = 0; cx < 8; cx++) {
            piece = board_cells[cy * 8 + cx];
            dark = (cx + cy) & 1;
#ifdef SG6
            rect_el(16 + cx * 4, 8 + cy * 2, 4, 2,
                    dark ? SQ_D : SQ_L);
            if (piece)
                rect_el(16 + cx * 4, 8 + cy * 2, 4, 1,
                        side_of(piece) == 0
                        ? P_HUM : P_CPU);
#else
            rect(32 + cx * 8, 36 + cy * 8, 8, 8,
                 dark ? SQ_D : SQ_L);
            if (piece) {
#ifdef MONO
                rect(33 + cx * 8, 37 + cy * 8, 6, 6,
                     P_MARK);
#endif
                rect(34 + cx * 8, 38 + cy * 8, 4, 4,
                     side_of(piece) == 0
                     ? P_HUM : P_CPU);
            }
#endif
        }
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    /* so a linha que mudou e redesenhada:
     * texto em escala 2 e lento e redesenhar
     * tudo engolia a tecla seguinte */
    buf[0] = 0;
    pair(buf, "A NIVEL CPU ", diff_opt + 1);
    draw_line_cached(3, 7, buf, C_ACC);
    buf[0] = 0;
    scat(buf, "Z MODO ");
    if (mode_opt == 0) scat(buf, "CPU");
    if (mode_opt == 1) scat(buf, "2 JOG");
    if (mode_opt == 2) scat(buf, "DEMO");
    draw_line_cached(4, 8, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 COMECA ");
    scat(buf, first_opt ? "CPU" : "VOCE");
    draw_line_cached(5, 9, buf, C_ACC);
    draw_line_cached(6, 10, "M JOGA H AJUDA", C_TXT);
    draw_line_cached(7, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "MOVA O CURSOR",
        "M SELECIONA",
        "M CONFIRMA",
        "CAPTURA OBRIG.",
        "CAPTURA MULTIPLA",
        "DAMA ANDA 1 CASA",
        "SEM LANCE PERDE"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 7, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    if (winner_no == 0)
        panel_line(0, mode_opt == 1
                   ? "JOG 1 VENCEU!" : "VOCE VENCEU!",
                   C_ACC);
    else if (winner_no == 1)
        panel_line(0, mode_opt == 1
                   ? "JOG 2 VENCEU!" : "CPU VENCEU",
                   C_ACC);
    else
        panel_line(0, "EMPATE", C_ACC);
    draw_board();
    count_pieces();
    buf[0] = 0;
    pair(buf, "PECAS ", human_pieces);
    pair(buf, " X ", cpu_pieces);
#ifndef SG6
    panel_line(9, buf, C_TXT);
#endif
    buf[0] = 0;
    pair(buf, "LANCES ", move_count);
    pair(buf, " PTS ", (int)score);
    panel_line(10, buf, C_ACC);
    panel_line(11, "M TITULO", C_TXT);
}

static void game_over(int winner)
{
    winner_no = winner;
    end_reason = 1;
    game_state = 5;
    if (winner == 0) sfx_fanfare();
    else sfx_boom();
    draw_game_over();
    sync_score();
}

/* troca o turno e confere fim de jogo */
static void end_turn(void)
{
    int mf[40], mt[40], mc[40];
    int n;
    sel_x = -1;
    sel_y = -1;
    chain_no = 0;
    cur_player = cur_player ? 0 : 1;
    cpu_timer = 25;
    n = gen_moves(board_cells, cur_player,
                  mf, mt, mc);
    update_must_cap();
    if (n == 0) {
        game_over(cur_player ? 0 : 1);
        return;
    }
    if (halfmove_no >= 80) {
        game_over(2);
        return;
    }
    if (must_cap)
        set_msg("CAPTURA OBRIG.");
    else if (mode_opt == 0 && cur_player == 1)
        set_msg("CPU PENSA");
    else
        set_msg("SELECIONE PECA");
    draw_hud();
    sync_score();
}

/* executa um lance ja validado */
static void do_move(int from, int to, int cap)
{
    int kinged, fx, fy, tx, ty;
    kinged = apply_move(board_cells, from, to, cap);
    last_from = from;
    last_to = to;
    move_count++;
    shots_no++;
    if (cap >= 0) {
        halfmove_no = 0;
        if (cur_player == 0) {
            hits_no++;
            score = score + 10;
        }
        sfx_flag();
    } else {
        halfmove_no++;
        sfx_ok();
    }
    if (kinged) {
        if (cur_player == 0)
            score = score + 5;
        set_msg("VIROU DAMA!");
        sfx_fanfare();
    }
    fx = from % 8; fy = from / 8;
    tx = to % 8;   ty = to / 8;
    draw_cell(fx, fy);
    if (cap >= 0)
        draw_cell(cap % 8, cap / 8);
    draw_cell(tx, ty);
    player_x = tx;
    player_y = ty;
    /* captura multipla: mesma peca segue */
    if (cap >= 0 && !kinged) {
        if (any_capture_at(board_cells, to)) {
            sel_x = tx;
            sel_y = ty;
            chain_no = 1;
            must_cap = 1;
            set_msg("CONTINUE CAPTURA");
            draw_cursor();
            draw_hud();
            sync_score();
            return;
        }
    }
    draw_cursor();
    end_turn();
}

static int human_turn(void)
{
    if (mode_opt == 2) return 0;
    if (mode_opt == 1) return 1;
    if (cur_player == 0) return 1;
    return 0;
}

static void confirm_cursor(void)
{
    int mf[40], mt[40], mc[40];
    int n, i, pos, piece;
    pos = player_y * 8 + player_x;
    if (sel_x < 0) {
        piece = board_cells[pos];
        if (side_of(piece) != cur_player) {
            set_msg("PECAS SUAS!");
            sfx_bad();
            draw_hud();
            sync_score();
            return;
        }
        /* se ha captura, so peca que captura */
        if (must_cap) {
            if (!any_capture_at(board_cells, pos)) {
                set_msg("CAPTURA OBRIG.");
                sfx_bad();
                draw_hud();
                sync_score();
                return;
            }
        }
        sel_x = player_x;
        sel_y = player_y;
        set_msg("DESTINO?");
        sfx_ok();
        draw_cursor();
        draw_hud();
        sync_score();
        return;
    }
    /* confirmar destino */
    if (player_x == sel_x && player_y == sel_y) {
        if (chain_no) {
            set_msg("CONTINUE CAPTURA");
            sfx_bad();
        } else {
            sel_x = -1;
            sel_y = -1;
            set_msg("SELECIONE PECA");
            draw_cell(player_x, player_y);
            draw_cursor();
        }
        draw_hud();
        sync_score();
        return;
    }
    n = gen_moves(board_cells, cur_player,
                  mf, mt, mc);
    for (i = 0; i < n; i++) {
        if (mf[i] == sel_y * 8 + sel_x) {
            if (mt[i] == pos) {
                do_move(mf[i], mt[i], mc[i]);
                return;
            }
        }
    }
    set_msg("JOGADA INVALIDA");
    sfx_bad();
    draw_hud();
    sync_score();
}

static void move_cursor(int dx, int dy)
{
    int nx, ny;
    nx = player_x + dx;
    ny = player_y + dy;
    if (nx < 0 || nx > 7) return;
    if (ny < 0 || ny > 7) return;
    draw_cell(player_x, player_y);
    if (sel_x >= 0)
        draw_cell(sel_x, sel_y);
    player_x = nx;
    player_y = ny;
    draw_cursor();
    sync_score();
}

static void play_frame(void)
{
    int from, to, cap;
    if (!human_turn()) {
        if (cpu_timer > 0) {
            cpu_timer--;
            return;
        }
        if (cpu_choose(cur_player, &from, &to, &cap))
            do_move(from, to, cap);
        else
            game_over(cur_player ? 0 : 1);
        cpu_timer = 25;
        return;
    }
    if (control_joystick_mode) {
        if (ev_char == 'Y') move_cursor(-1, 0);
        else if (ev_char == '1') move_cursor(1, 0);
        else if (ev_char == 'I') move_cursor(0, -1);
        else if (ev_char == 'Q') move_cursor(0, 1);
        else if (ev_char == '9') confirm_cursor();
    } else {
        if (ev_char == 'O') move_cursor(-1, 0);
        else if (ev_char == 'P') move_cursor(1, 0);
        else if (ev_char == 'A') move_cursor(0, -1);
        else if (ev_char == 'Z') move_cursor(0, 1);
        else if (ev_char == 'M' || ev_char == '\\'
                 || ev_char == '[')
            confirm_cursor();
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
    round_no = 11701;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 0;
    players_mode = 0;
    cur_player = 0;
    diff_opt = 0;
    mode_opt = 0;
    first_opt = 0;
    score = 0;
    move_count = 0;
    winner_no = -1;
    sel_x = -1;
    sel_y = -1;
    last_from = -1;
    last_to = -1;
    player_x = 0;
    player_y = 5;
    must_cap = 0;
    chain_no = 0;
    halfmove_no = 0;
    cpu_timer = 25;
    rng_state = 34567;
    setup_board();
    for (i = 0; i < 64; i++)
        cell_state[i] = board_cells[i];
    scopy(cur_word, "CHECKERS");
    word_len = 8;
    game_state = 0;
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
    lines_valid = 0;
    draw_title();
    for (;;) {
        poll_input();
        (void)read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                draw_title_status();
            } else if (ev_char == 'Z') {
                mode_opt++;
                if (mode_opt > 2) mode_opt = 0;
                players_mode = mode_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                first_opt = first_opt ? 0 : 1;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9' || ev_char == 'Y'
                       || ev_char == '1' || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_field_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (mode_opt == 2
                && (ev_char == 'M' || ev_char == '9')) {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            } else if (ev_char == 'T'
                && !control_joystick_mode
                && human_turn()) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA", C_TXT);
            } else
                play_frame();
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0)
                ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
