/*
 * ALIEN TREASURE ZX81 -> CCE MC-1000
 * Troca declarada: nao se confirmou
 * edicao ZX81 de "Diamond" (so ZX
 * Spectrum 1988/1998 na Sinclair
 * Library). Substituto confirmado:
 * Alien Treasure, de Gary G.
 * Chandler, SYNC v2 n4, jul/ago 1982,
 * programa para ZX80/81 16K
 * (Timex/Sinclair Computers).
 * Regras publicas: robo recolhe
 * tesouros de 1 e 10 pontos num
 * campo, monstro guarda a area e
 * persegue, salto vai para linha
 * aleatoria da mesma coluna.
 * Slug alien-treasure ausente do
 * catalogo e do repo (conferido).
 * Recriacao original, sem codigo ou
 * arte copiados. Adaptacoes: campo
 * 16x10 com rochas, ate 3 monstros,
 * cota por fase, vidas e opcoes.
 * Textos pt-BR sem acentos.
 * Teclado O/P/A/Z move, M salta,
 * T pausa; joystick 1 direcoes e
 * fogo salta (Q=baixo so joystick).
 * Nao misture teclado e joystick.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 120, conjunto ZX 81.
 * Modo de jogo, IRQ propria, matriz
 * AY reg7 reescrito a cada varredura,
 * desenho incremental sem flicker.
 * CG6 $98, RG6 -DMONO $9E (preto
 * sobre branco), SG6 -DSG6 $60 (A/S
 * global, placar em blocos, EMU1000
 * nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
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
#define C_WALL    0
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

/* ---- o jogo: labirinto do castelo ---- */

/* ---- o jogo: campo de tesouros ---- */
#define COLS 16
#define ROWS 10
#define MAXMON 3
int game_state;
unsigned int score, hi_score;
int games, frame_no, round_no;
int diff_opt, mode_opt, first_opt;
int lives, level_no, end_reason;
int px, py, face_x, face_y;
int gems_no, jumps_no, level_score;
int quota, phase_no, msg_id;
int mon_count, invuln, jump_cd;
int cell_y, target_x, sel_y;
static int move_cd, mon_cd;
static int hud_dirty, msg_timer;
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;
static unsigned int rng_state;
static unsigned char grid[ROWS][COLS];
static int mon_x[MAXMON], mon_y[MAXMON];
static int start_x, start_y;

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{
    scopy(msg_buf, s); msg_id++; msg_timer = 90;
    hud_dirty = 1;
}
static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    round_no = 12000 + level_no;
    cell_y = py; target_x = px; sel_y = level_score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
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
                same = 0; break;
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
static int start_lives(void) { return 3 + first_opt; }
static int level_quota(void)
{
    int q;
    q = 30 + (level_no - 1) * 15;
    if (q > 90) q = 90;
    return q;
}

/* celula CG6/RG6 8x12 em y=32..151;
 * SG6 4x3 elementos em y=12..41 */
static void draw_cell(int cx, int cy)
{
    unsigned char g;
    int i;
    g = grid[cy][cx];
#ifdef SG6
    rect_el(cx * 4, 12 + cy * 3, 4, 3, C_BG);
    if (g == '#') {
        rect_el(cx * 4, 12 + cy * 3, 4, 3, C_WALL);
        sg_plot_el(cx * 4 + 1, 12 + cy * 3 + 1, C_BG);
        sg_plot_el(cx * 4 + 2, 12 + cy * 3 + 1, C_BG);
    } else if (g == '*') {
        sg_plot_el(cx * 4 + 1, 12 + cy * 3, C_TXT);
        sg_plot_el(cx * 4 + 2, 12 + cy * 3, C_TXT);
        rect_el(cx * 4 + 1, 12 + cy * 3 + 1, 2, 1, C_ACC);
        sg_plot_el(cx * 4 + 1, 12 + cy * 3 + 2, C_TXT);
        sg_plot_el(cx * 4 + 2, 12 + cy * 3 + 2, C_TXT);
    } else if (g == '.') {
        sg_plot_el(cx * 4 + 1, 12 + cy * 3 + 1, C_TXT);
    }
#else
    rect(cx * 8, 32 + cy * 12, 8, 12, C_BG);
    if (g == '#') {
        rect(cx * 8, 32 + cy * 12, 8, 12, C_WALL);
        rect(cx * 8 + 1, 32 + cy * 12 + 5, 6, 1, C_BG);
        rect(cx * 8 + 3, 32 + cy * 12 + 1, 1, 4, C_BG);
        rect(cx * 8 + 5, 32 + cy * 12 + 7, 1, 4, C_BG);
    } else if (g == '*') {
        rect(cx * 8 + 3, 32 + cy * 12 + 2, 2, 2, C_TXT);
        rect(cx * 8 + 2, 32 + cy * 12 + 4, 4, 2, C_TXT);
        rect(cx * 8 + 3, 32 + cy * 12 + 6, 2, 3, C_ACC);
    } else if (g == '.') {
        rect(cx * 8 + 3, 32 + cy * 12 + 5, 2, 2, C_TXT);
    }
#endif
    for (i = 0; i < mon_count; i++) {
        if (mon_x[i] == cx && mon_y[i] == cy) {
#ifdef SG6
            rect_el(cx * 4 + 1, 12 + cy * 3, 2, 3, C_ACC);
            sg_plot_el(cx * 4 + 1, 12 + cy * 3, C_BG);
            sg_plot_el(cx * 4 + 2, 12 + cy * 3, C_BG);
#else
            rect(cx * 8 + 2, 32 + cy * 12 + 1, 4, 4, C_ACC);
            rect(cx * 8 + 1, 32 + cy * 12 + 5, 6, 6, C_ACC);
            rect(cx * 8 + 2, 32 + cy * 12 + 2, 1, 1, C_BG);
            rect(cx * 8 + 5, 32 + cy * 12 + 2, 1, 1, C_BG);
#endif
        }
    }
    if (px == cx && py == cy) {
        if (invuln > 0 && (frame_no & 4))
            return;
#ifdef SG6
        sg_plot_el(cx * 4 + 1, 12 + cy * 3, C_TXT);
        sg_plot_el(cx * 4 + 2, 12 + cy * 3, C_TXT);
        rect_el(cx * 4 + 1, 12 + cy * 3 + 1, 2, 2, 0);
#else
        rect(cx * 8 + 3, 32 + cy * 12, 1, 2, C_TXT);
        rect(cx * 8 + 2, 32 + cy * 12 + 2, 4, 3, C_SKIN);
        rect(cx * 8 + 2, 32 + cy * 12 + 5, 4, 4, C_SUIT);
        rect(cx * 8 + 2, 32 + cy * 12 + 9, 1, 3, C_TXT);
        rect(cx * 8 + 5, 32 + cy * 12 + 9, 1, 3, C_TXT);
        rect(cx * 8 + 3, 32 + cy * 12 + 3, 1, 1, C_BG);
        rect(cx * 8 + 5, 32 + cy * 12 + 3, 1, 1, C_BG);
#endif
    }
}
static void draw_board(void)
{
    int x, y;
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            draw_cell(x, y);
}
static void draw_hud(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " F", level_no);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "V", lives);
    pair(buf, " META ", level_score);
    pair(buf, "/", quota);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_timer > 0)
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, "CATE TESOUROS", C_ACC);
    hud_dirty = 0;
    sync_score();
}
static void draw_play_full(void)
{
    clear_screen();
    lines_valid = 0;
    draw_board();
    draw_hud();
    lines_valid = 1;
}

static void setup_level(void)
{
    int x, y, i, r, rocks;
    quota = level_quota();
    level_score = 0;
    invuln = 30; jump_cd = 0;
    move_cd = 0; mon_cd = 0;
    face_x = 1; face_y = 0;
    start_x = 8; start_y = 5;
    px = start_x; py = start_y;
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++) {
            if (x == 0 || y == 0 || x == COLS - 1
                || y == ROWS - 1) {
                grid[y][x] = '#';
            } else {
                r = rng_next(100);
                if (r < 12) grid[y][x] = '*';
                else if (r < 47) grid[y][x] = '.';
                else grid[y][x] = ' ';
            }
        }
    rocks = 0;
    while (rocks < 6) {
        x = 1 + rng_next(COLS - 2);
        y = 1 + rng_next(ROWS - 2);
        if (x > 6 && x < 10 && y > 3 && y < 7)
            continue;
        if (grid[y][x] == '#') continue;
        grid[y][x] = '#';
        rocks++;
    }
    grid[py][px] = ' ';
    mon_count = mode_opt + 1;
    mon_x[0] = 1; mon_y[0] = 1;
    mon_x[1] = COLS - 2; mon_y[1] = 1;
    mon_x[2] = 1; mon_y[2] = ROWS - 2;
    for (i = 0; i < MAXMON; i++)
        grid[mon_y[i]][mon_x[i]] = ' ';
    phase_no = 0;
    set_msg("CATE TESOUROS");
    draw_play_full();
}
static void setup_game(void)
{
    games++;
    score = 0; lives = start_lives(); level_no = 1;
    gems_no = 0; jumps_no = 0; end_reason = 0;
    rng_state = (unsigned int)(23456 + frame_no * 131);
    game_state = 2;
    setup_level();
}
static void draw_game_over(void);
static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    sfx_boom();
    draw_game_over();
    sync_score();
}
static void hurt(const char *why)
{
    int ox, oy;
    lives--;
    sfx_bad();
    if (lives <= 0) {
        lives = 0;
        set_msg(why);
        game_over();
        return;
    }
    ox = px; oy = py;
    px = start_x; py = start_y;
    invuln = 90;
    set_msg(why);
    draw_cell(ox, oy);
    draw_cell(px, py);
    hud_dirty = 1;
}
static int mon_at(int x, int y)
{
    int i;
    for (i = 0; i < mon_count; i++)
        if (mon_x[i] == x && mon_y[i] == y)
            return i;
    return -1;
}
static void collect_here(void)
{
    unsigned char g;
    g = grid[py][px];
    if (g == '.') {
        grid[py][px] = ' ';
        gems_no++;
        score = score + 1;
        level_score = level_score + 1;
        set_msg("TESOURO +1"); sfx_ok();
    } else if (g == '*') {
        grid[py][px] = ' ';
        gems_no++;
        score = score + 10;
        level_score = level_score + 10;
        set_msg("GRANDE +10"); sfx_flag();
    }
    hud_dirty = 1;
}
static void after_collect(void)
{
    if (level_score >= quota) {
        score = score + 20;
        sfx_fanfare();
        level_no++;
        setup_level();
        set_msg("COTA FEITA +20");
        hud_dirty = 1;
    }
}
static void try_move(int dx, int dy)
{
    int nx, ny, ox, oy;
    face_x = dx; face_y = dy;
    nx = px + dx; ny = py + dy;
    if (nx < 1 || nx >= COLS - 1 || ny < 1
        || ny >= ROWS - 1)
        return;
    if (grid[ny][nx] == '#') {
        draw_cell(px, py);
        return;
    }
    ox = px; oy = py;
    px = nx; py = ny;
    draw_cell(ox, oy);
    collect_here();
    draw_cell(px, py);
    if (mon_at(px, py) >= 0 && invuln <= 0) {
        hurt("MONSTRO PEGOU!");
        return;
    }
    after_collect();
}
static void do_jump(void)
{
    int ox, oy, ny, tries;
    if (jump_cd > 0) return;
    jump_cd = 45;
    jumps_no++;
    ox = px; oy = py;
    ny = py;
    for (tries = 0; tries < 8; tries++) {
        ny = 1 + rng_next(ROWS - 2);
        if (grid[ny][px] != '#') break;
    }
    if (grid[ny][px] == '#') ny = oy;
    py = ny;
    set_msg("SALTO!");
    sfx_flag();
    draw_cell(ox, oy);
    collect_here();
    draw_cell(px, py);
    if (mon_at(px, py) >= 0 && invuln <= 0) {
        hurt("CAIU NO MONSTRO!");
        return;
    }
    after_collect();
}
static void move_monsters(void)
{
    int i, nx, ny, ox, oy, sx, sy;
    for (i = 0; i < mon_count; i++) {
        sx = 0; sy = 0;
        if (px > mon_x[i]) sx = 1;
        else if (px < mon_x[i]) sx = -1;
        if (py > mon_y[i]) sy = 1;
        else if (py < mon_y[i]) sy = -1;
        nx = mon_x[i] + sx;
        ny = mon_y[i] + sy;
        if (grid[ny][nx] == '#'
            || mon_at(nx, ny) >= 0) {
            if (sx != 0
                && grid[mon_y[i]][mon_x[i] + sx] != '#'
                && mon_at(mon_x[i] + sx, mon_y[i]) < 0) {
                nx = mon_x[i] + sx; ny = mon_y[i];
            } else if (sy != 0
                && grid[mon_y[i] + sy][mon_x[i]] != '#'
                && mon_at(mon_x[i], mon_y[i] + sy) < 0) {
                nx = mon_x[i]; ny = mon_y[i] + sy;
            } else {
                continue;
            }
        }
        ox = mon_x[i]; oy = mon_y[i];
        mon_x[i] = nx; mon_y[i] = ny;
        draw_cell(ox, oy);
        draw_cell(nx, ny);
        if (nx == px && ny == py && invuln <= 0) {
            hurt("MONSTRO PEGOU!");
            if (game_state != 2) return;
        }
    }
}

static void draw_title_status(void);
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "ALIEN", C_ACC);
    panel_line(1, "TREASURE", C_TXT);
#ifdef SG6
    rect_el(28, 9, 8, 2, C_TXT);
    rect_el(26, 11, 12, 2, C_TXT);
    rect_el(28, 13, 8, 1, C_ACC);
    rect_el(30, 14, 4, 2, C_ACC);
    sg_plot_el(20, 14, C_TXT);
    sg_plot_el(43, 14, C_TXT);
#else
    rect(54, 36, 20, 7, C_TXT);
    rect(46, 43, 36, 7, C_TXT);
    rect(52, 50, 24, 6, C_ACC);
    rect(58, 56, 12, 6, C_ACC);
    rect(62, 62, 4, 6, C_ACC);
    rect(24, 58, 4, 4, C_TXT);
    rect(100, 58, 4, 4, C_TXT);
#endif
    panel_line(6, "CATE TESOUROS", C_TXT);
    lines_valid = 0;
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A MONSTROS ", mode_opt + 1);
    draw_line_cached(3, 7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "Z VELOC ", diff_opt + 1);
    draw_line_cached(4, 8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VIDAS ", start_lives());
    draw_line_cached(5, 9, buf, C_ACC);
    draw_line_cached(6, 10, "M JOGA H AJUDA", C_TXT);
    draw_line_cached(7, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "ROBO NO PLANETA",
        "TESOURO VALE 1",
        "GRANDE VALE 10",
        "MONSTRO PERSEGUE",
        "FUJA E CATE A",
        "COTA DA FASE",
        "O/P/A/Z MOVE",
        "M SALTA COLUNA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(11, "M TITULO", C_TXT);
}
static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, "MONSTRO VENCEU", C_ACC);
    panel_line(2, "ROBO PAROU", C_TXT);
    buf[0] = 0;
    pair(buf, "FASE ", level_no);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TESOUROS ", gems_no);
    panel_line(5, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "SALTOS ", jumps_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(8, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(9, buf, C_TXT);
    panel_line(11, "M TITULO", C_ACC);
}
static int cur_input;
static void play_frame(void)
{
    if (invuln > 0) {
        invuln--;
        if ((invuln & 7) == 0)
            draw_cell(px, py);
    }
    if (jump_cd > 0) jump_cd--;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) hud_dirty = 1;
    }
    if (move_cd > 0) move_cd--;
    if (cur_input & MOVE_FIRE)
        do_jump();
    else if (move_cd == 0) {
        if (cur_input & MOVE_LEFT) {
            try_move(-1, 0); move_cd = 7;
        } else if (cur_input & MOVE_RIGHT) {
            try_move(1, 0); move_cd = 7;
        } else if (cur_input & MOVE_UP) {
            try_move(0, -1); move_cd = 7;
        } else if (cur_input & MOVE_DOWN) {
            try_move(0, 1); move_cd = 7;
        }
        if (game_state != 2) return;
    }
    mon_cd--;
    if (mon_cd <= 0) {
        mon_cd = diff_opt == 0 ? 26
               : diff_opt == 1 ? 19 : 13;
        if (level_no > 2 && mon_cd > 9) mon_cd -= 3;
        move_monsters();
        if (game_state != 2) return;
    }
    if (hud_dirty) draw_hud();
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
    round_no = 12000;
    games = 0; hi_score = 0; frame_no = 0;
    diff_opt = 1; mode_opt = 0; first_opt = 0;
    score = 0; lives = 3; level_no = 1;
    px = 8; py = 5; face_x = 1; face_y = 0;
    gems_no = 0; jumps_no = 0; level_score = 0;
    quota = 30; phase_no = 0; end_reason = 0;
    mon_count = 0; invuln = 0; jump_cd = 0;
    rng_state = 34567;
    scopy(msg_buf, "ALIEN TREASURE");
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
    ticks = 0; next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    sync_score();
    lines_valid = 0;
    draw_title();
    for (;;) {
        poll_input();
        cur_input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                mode_opt++;
                if (mode_opt > 2) mode_opt = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                first_opt++;
                if (first_opt > 2) first_opt = 0;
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
                draw_play_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T'
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA", C_TXT);
                panel_line(7, "T TITULO", C_ACC);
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
