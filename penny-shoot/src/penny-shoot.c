/*
 * PENNY SHOOT ZX81 -> CCE MC-1000
 * TROCA DECLARADA: Snap nao tem
 * edicao ZX81 confirmada (Sinclair
 * Library lista Snap so p/ ZX
 * Spectrum 16K). Substituto:
 * Penny Shoot, da Cassette Two de
 * Michael Orwin, dez jogos BASIC
 * p/ ZX81 16K (anuncio Sinclair
 * User nov/1982; resenha no
 * Spectrum Computing: robo atira
 * em moedas que chovem do ceu).
 * Slug penny-shoot ausente do
 * catalogo, do repo e da seq. 124.
 * Adaptacoes declaradas: robo anda
 * no chao e atira p/ cima; moedas
 * valem 1/2/5 (pontos x10); moeda
 * no chao custa vida; meta de
 * acertos (Z), velocidade (A) e
 * vidas (2) no titulo; nivel sobe
 * a cada 10 acertos. Sem codigo
 * ou arte copiados; pt-BR sem
 * acentos.
 * Teclado O/P move, M atira, T
 * pausa; joystick Y/1 move (Q=
 * baixo so no joystick, inerte
 * aqui), fogo atira. Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 124, conjunto ZX 81.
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
#define C_SUIT    1
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: fundo azul, texto amarelo,
 * destaque vermelho, cartas amarelas */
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
#define C_BORDER  2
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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

/* ---- o jogo: penny shoot ---- */
/* Coordenadas logicas 128x192.
 * CG6/RG6: pixels. SG6: x/2, y/4
 * em elementos de bloco. */
#define MAXP 6
int game_state;
unsigned int score, hi_score;
int games, frame_no, round_no;
int diff_opt, mode_opt, first_opt;
int robot_x, bullet_x, bullet_y, bullet_on;
int penny_x[MAXP], penny_y[MAXP];
int penny_val[MAXP], penny_on[MAXP];
int hits_no, misses_no, shots_no;
int spawned_no, active_no, quota_no;
int lives_left, level_no, end_reason;
int wins_no, losses_no, msg_id;
int last_hit_val, illegal_no;
static int hud_dirty, msg_timer;
static int act_cd, spawn_timer, fall_tick;
static int prev_robot_x, prev_bx, prev_by, prev_bon;
static int prev_px[MAXP], prev_py[MAXP], prev_pon[MAXP];
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;
static unsigned int rng_state;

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
    scopy(msg_buf, s); msg_id++; msg_timer = 200;
    hud_dirty = 1;
}
static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static int quota_hits(void)
{
    static const int g[4] = {5, 10, 15, 20};
    return g[mode_opt];
}
static int fall_speed(void)
{
    static const int s[4] = {1, 2, 3, 4};
    int v = s[diff_opt] + level_no;
    if (v > 6) v = 6;
    return v;
}
static int start_lives(void)
{
    static const int e[4] = {3, 5, 8, 12};
    return e[first_opt];
}
static void sync_score(void)
{
    int i, act;
    act = 0;
    for (i = 0; i < MAXP; i++)
        if (penny_on[i]) act++;
    active_no = act;
    if (score > hi_score) hi_score = score;
    round_no = 12400 + hits_no;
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
/* retangulo em coordenadas logicas */
static void lrect(int x, int y, int w, int h,
                  unsigned char c)
{
#ifdef SG6
    int ew = w / 2, eh = h / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}
static void draw_ground(void)
{
    lrect(0, 172, 128, 4, C_WALL);
#ifdef SG6
    rect_el(0, 43, 64, 1, C_ACC);
#else
    rect(0, 172, 128, 2, C_ACC);
#endif
}
static void draw_robot_at(int x, int erase)
{
    if (erase) {
        lrect(x, 152, 16, 20, C_BG);
        return;
    }
    /* pernas, corpo, cabeca, canhao */
    lrect(x + 2, 166, 4, 6, C_ACC);
    lrect(x + 10, 166, 4, 6, C_ACC);
#ifdef MONO
    lrect(x + 1, 158, 14, 9, 0);
    lrect(x + 4, 160, 8, 4, 1);
#else
    lrect(x + 1, 158, 14, 9, C_SUIT);
    lrect(x + 4, 160, 8, 4, C_ACC);
#endif
    lrect(x + 7, 148, 2, 6, C_TXT);
    lrect(x + 3, 152, 10, 6, C_SKIN);
#ifdef MONO
    rect(x + 5, 154, 2, 2, 1);
    rect(x + 9, 154, 2, 2, 1);
#endif
}
static void draw_penny_at(int i, int x, int y,
                          int erase)
{
    char lbl[2];
    if (erase) {
#ifdef SG6
        rect_el(x / 2, y / 4, 6, 4, C_BG);
#else
        lrect(x, y, 12, 12, C_BG);
#endif
        return;
    }
    lbl[0] = (char)('0' + penny_val[i]);
    lbl[1] = 0;
#ifdef SG6
    rect_el(x / 2, y / 4, 6, 4, C_TXT);
    mini_text(x / 2 + 1, y / 4, lbl, C_ACC);
#elif defined(MONO)
    rect(x, y, 12, 12, 0);
    rect(x + 1, y + 1, 10, 10, 1);
    draw_text_xy(x + 4, y + 3, lbl, 0, 1);
#else
    rect(x, y, 12, 12, C_TXT);
    rect(x + 2, y + 2, 8, 8, C_ACC);
    draw_text_xy(x + 4, y + 3, lbl, C_TXT, 1);
#endif
}
static void draw_bullet_at(int x, int y, int erase)
{
    lrect(x, y, 2, 8, erase ? C_BG : C_BEAM);
}
static void draw_hud(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "ACERTOS ", hits_no);
    pair(buf, "/", quota_no);
    pair(buf, " V", lives_left);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " NIV ", level_no + 1);
    draw_line_cached(1, 1, buf, C_ACC);
    draw_line_cached(3, 11, msg_buf, C_TXT);
    hud_dirty = 0;
    sync_score();
}
static void snapshot_prev(void)
{
    int i;
    prev_robot_x = robot_x;
    prev_bx = bullet_x; prev_by = bullet_y;
    prev_bon = bullet_on;
    for (i = 0; i < MAXP; i++) {
        prev_px[i] = penny_x[i];
        prev_py[i] = penny_y[i];
        prev_pon[i] = penny_on[i];
    }
}
static void draw_play_full(void)
{
    int i;
    clear_screen();
    lines_valid = 0;
    draw_ground();
    for (i = 0; i < MAXP; i++)
        if (penny_on[i])
            draw_penny_at(i, penny_x[i], penny_y[i], 0);
    if (bullet_on)
        draw_bullet_at(bullet_x, bullet_y, 0);
    draw_robot_at(robot_x, 0);
    draw_hud();
    lines_valid = 1;
    snapshot_prev();
}
/* desenho incremental: apaga so o
 * que se moveu e redesenha */
static void draw_play_delta(void)
{
    int i, ground_dirty;
    ground_dirty = 0;
    for (i = 0; i < MAXP; i++) {
        if (prev_pon[i] &&
            (!penny_on[i] || prev_px[i] != penny_x[i]
             || prev_py[i] != penny_y[i])) {
            draw_penny_at(i, prev_px[i], prev_py[i], 1);
            if (prev_py[i] > 156) ground_dirty = 1;
        }
    }
    if (prev_bon &&
        (!bullet_on || prev_bx != bullet_x
         || prev_by != bullet_y))
        draw_bullet_at(prev_bx, prev_by, 1);
    if (prev_robot_x != robot_x) {
        draw_robot_at(prev_robot_x, 1);
        ground_dirty = 1;
    }
    if (ground_dirty) draw_ground();
    for (i = 0; i < MAXP; i++)
        if (penny_on[i] &&
            (!prev_pon[i] || prev_px[i] != penny_x[i]
             || prev_py[i] != penny_y[i]))
            draw_penny_at(i, penny_x[i], penny_y[i], 0);
    if (bullet_on &&
        (!prev_bon || prev_bx != bullet_x
         || prev_by != bullet_y))
        draw_bullet_at(bullet_x, bullet_y, 0);
    if (prev_robot_x != robot_x)
        draw_robot_at(robot_x, 0);
    snapshot_prev();
}
static void spawn_penny(void)
{
    int i, j, col, x, ok, tries;
    static const int vals[5] = {1, 1, 2, 2, 5};
    for (i = 0; i < MAXP; i++)
        if (!penny_on[i]) break;
    if (i >= MAXP) return;
    x = 8;
    for (tries = 0; tries < 8; tries++) {
        col = rng_next(15);
        x = 4 + col * 8;
        ok = 1;
        for (j = 0; j < MAXP; j++) {
            if (penny_on[j] && penny_y[j] < 52) {
                if (penny_x[j] > x - 14 &&
                    penny_x[j] < x + 14)
                    ok = 0;
            }
        }
        if (ok) break;
    }
    penny_x[i] = x;
    penny_y[i] = 36;
    penny_val[i] = vals[rng_next(5)];
    penny_on[i] = 1;
    spawned_no++;
    sync_score();
}
static void setup_game(void)
{
    int i;
    games++;
    wins_no = 0; losses_no = 0;
    act_cd = 0; spawn_timer = 10; fall_tick = 0;
    rng_state = (unsigned int)(27183 + frame_no * 131);
    score = 0;
    hits_no = 0; misses_no = 0; shots_no = 0;
    spawned_no = 0; level_no = 0;
    quota_no = quota_hits();
    lives_left = start_lives();
    end_reason = 0; last_hit_val = 0; illegal_no = 0;
    robot_x = 56;
    bullet_on = 0; bullet_x = 63; bullet_y = 140;
    for (i = 0; i < MAXP; i++) {
        penny_on[i] = 0;
        penny_x[i] = 4 + i * 20;
        penny_y[i] = 36;
        penny_val[i] = 1;
    }
    game_state = 2;
    set_msg("ATIRE MOEDAS");
    spawn_penny();
    draw_play_full();
    sync_score();
}
static void draw_game_over(void);
static void end_round(int won)
{
    end_reason = won ? 1 : 2;
    if (won) {
        wins_no++;
        score += 200;
        sfx_fanfare();
    } else {
        losses_no++;
        sfx_bad();
    }
    game_state = 5;
    sync_score();
    draw_game_over();
    sync_score();
}
static int cur_input;
static void play_frame(void)
{
    int i, spd, interval;
    if (msg_timer > 0) msg_timer--;
    if (act_cd > 0) act_cd--;
    /* robo */
    if (cur_input & MOVE_LEFT) {
        robot_x -= 3;
        if (robot_x < 0) robot_x = 0;
    }
    if (cur_input & MOVE_RIGHT) {
        robot_x += 3;
        if (robot_x > 112) robot_x = 112;
    }
    /* tiro */
    if ((cur_input & MOVE_FIRE) && !bullet_on
        && act_cd == 0) {
        bullet_on = 1;
        bullet_x = robot_x + 7;
        bullet_y = 140;
        shots_no++;
        act_cd = 10;
        sfx_ok();
        hud_dirty = 1;
    } else if ((cur_input & MOVE_FIRE) && bullet_on
               && act_cd == 0) {
        illegal_no++;
        act_cd = 10;
    }
    if (bullet_on) {
        bullet_y -= 7;
        if (bullet_y < 32) bullet_on = 0;
    }
    /* moedas caem em meio passo */
    fall_tick++;
    if ((fall_tick & 1) == 0) {
        spd = fall_speed();
        for (i = 0; i < MAXP; i++) {
            if (!penny_on[i]) continue;
            penny_y[i] += spd;
            if (penny_y[i] >= 160) {
                penny_on[i] = 0;
                misses_no++;
                lives_left--;
                last_hit_val = 0;
                set_msg("MOEDA NO CHAO!");
                sfx_bad();
                hud_dirty = 1;
            }
        }
    }
    /* colisao tiro x moeda */
    if (bullet_on) {
        for (i = 0; i < MAXP; i++) {
            if (!penny_on[i]) continue;
            if (bullet_x >= penny_x[i] - 1 &&
                bullet_x <= penny_x[i] + 11 &&
                bullet_y <= penny_y[i] + 11 &&
                bullet_y + 8 >= penny_y[i]) {
                penny_on[i] = 0;
                bullet_on = 0;
                hits_no++;
                last_hit_val = penny_val[i];
                score += (unsigned int)(penny_val[i] * 10);
                level_no = hits_no / 10;
                set_msg("ACERTOU!");
                sfx_flag();
                hud_dirty = 1;
                break;
            }
        }
    }
    /* novas moedas */
    if (--spawn_timer <= 0) {
        spawn_penny();
        interval = 52 - diff_opt * 7 - level_no * 5;
        if (interval < 20) interval = 20;
        spawn_timer = interval;
    }
    draw_play_delta();
    if (hud_dirty) draw_hud();
    sync_score();
    if (hits_no >= quota_no) {
        end_round(1);
        return;
    }
    if (lives_left <= 0) {
        end_round(0);
        return;
    }
}
static void draw_title_status(void);
static void draw_title(void)
{
    int i;
    clear_screen();
    panel_line(0, "PENNY SHOOT", C_ACC);
    panel_line(1, "MOEDAS DO CEU", C_TXT);
    /* robo e moedas de exemplo */
    robot_x = 56;
    for (i = 0; i < MAXP; i++) {
        penny_on[i] = 0;
        penny_val[i] = (i % 3 == 2) ? 5 : (i % 3) + 1;
        penny_x[i] = 12 + i * 20;
        penny_y[i] = 44 + (i % 2) * 16;
        draw_penny_at(i, penny_x[i], penny_y[i], 0);
    }
    lines_valid = 0;
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[36];
    static const char *const sp[4] = {
        "LENTA", "NORMAL", "RAPIDA", "TURBO"
    };
    buf[0] = 0;
    scat(buf, "A VELOC ");
    scat(buf, sp[diff_opt]);
    draw_line_cached(4, 7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "Z META ", quota_hits());
    scat(buf, " ACERT");
    draw_line_cached(5, 8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VIDAS ", start_lives());
    draw_line_cached(6, 9, buf, C_ACC);
    draw_line_cached(7, 10, "M JOGA H AJUDA", C_TXT);
    draw_line_cached(3, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "O ROBO ATIRA NAS",
        "MOEDAS QUE CAEM",
        "DO CEU VALENDO",
        "1 2 OU 5 PONTOS",
        "MOEDA NO CHAO",
        "CUSTA UMA VIDA",
        "META DE ACERTOS",
        "VENCE O JOGO"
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
    panel_line(0, end_reason == 1 ? "VOCE VENCEU"
                                  : "FIM DE JOGO",
               C_ACC);
    buf[0] = 0;
    pair(buf, "ACERTOS ", hits_no);
    pair(buf, "/", quota_no);
    panel_line(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TIROS ", shots_no);
    pair(buf, " PERD ", misses_no);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(5, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(7, buf, C_ACC);
    panel_line(11, "M TITULO", C_ACC);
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
    round_no = 12400;
    games = 0; hi_score = 0; frame_no = 0;
    diff_opt = 1; mode_opt = 1; first_opt = 1;
    robot_x = 56; bullet_on = 0;
    bullet_x = 63; bullet_y = 140;
    hits_no = 0; misses_no = 0; shots_no = 0;
    spawned_no = 0; active_no = 0;
    quota_no = 10; lives_left = 5; level_no = 0;
    end_reason = 0; msg_id = 0;
    wins_no = 0; losses_no = 0; illegal_no = 0;
    last_hit_val = 0; act_cd = 0;
    spawn_timer = 10; fall_tick = 0;
    for (i = 0; i < MAXP; i++) {
        penny_on[i] = 0;
        penny_x[i] = 12 + i * 20;
        penny_y[i] = 44;
        penny_val[i] = 1;
    }
    rng_state = 34567;
    scopy(msg_buf, "PENNY SHOOT");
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
                diff_opt++;
                if (diff_opt > 3) diff_opt = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                mode_opt++;
                if (mode_opt > 3) mode_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                first_opt++;
                if (first_opt > 3) first_opt = 0;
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
