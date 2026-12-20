/*
 * MENACE ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricao
 * publica: o INDEX da biblioteca TSLIB
 * no NVG (snaps ZX81) registra MENACE.P
 * como "'avoid the nasties' game,
 * collision detect doesn't work" (jogo de
 * fugir das ameacas; a deteccao de colisao
 * nao funcionava). Editora e ano nao
 * constam dessa descricao; nao confundir
 * com o Menace do ZX Spectrum (Fashionsoft,
 * 1983) nem com o do Amiga (Psygnosis).
 * Titulo e slug menace conferidos com
 * grep -i contra o CATALOGO-ZX81.md e o
 * repo/ (446 titulos): ausentes dos dois.
 * Recriacao original a partir da descricao
 * publica, sem ROM, codigo ou arte
 * copiados. Adaptacoes declaradas: arena,
 * ameacas que perseguem (parte vagueia),
 * gemas (3 por nivel), colisao funcionando,
 * valores, vidas, opcoes e ritmo sao
 * desta conversao. Opcoes no titulo: A
 * dificuldade FACIL/NORMAL/DIFICIL,
 * Z vidas 3/5, 2 velocidade rapida sim/nao.
 * Teclado O/P/A/Z e M corre; joystick 1
 * direcoes e fogo corre (Q e o baixo do
 * joystick 1). Nao misture os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 113, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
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

/* ---------------- o jogo: MENACE ----------------
 * Fuja das ameacas ("avoid the nasties"):
 * ameacas surgem nas bordas da arena e
 * perseguem o jogador (parte vagueia em
 * diagonal, rebatendo nas paredes). Pegar
 * 3 gemas fecha o nivel com bonus e traz
 * mais ameacas, mais rapidas; sobreviver
 * pontua 1 por segundo e gema vale 50.
 * Ser alcancado custa uma vida e volta ao
 * centro, com breve invulnerabilidade; a
 * colisao aqui funciona (a descricao do
 * original avisa que la nao funcionava).
 * Arena, gemas, valores, vidas, opcoes e
 * ritmo sao adaptacao declarada. */
#if defined(SG6)
#define COL_BG     4
#define COL_MAN    1
#define COL_NASTY  3
#define COL_GEM    0
#define COL_EYE    4
#define COL_WALL   2
#elif defined(MONO)
#define COL_BG     1
#define COL_MAN    0
#define COL_NASTY  0
#define COL_GEM    0
#define COL_EYE    1
#define COL_WALL   0
#else
#define COL_BG     2
#define COL_MAN    1
#define COL_NASTY  3
#define COL_GEM    0
#define COL_EYE    2
#define COL_WALL   0
#endif

#define START_X 60
#define START_Y 96
#define MAX_NASTY 8
#define GEMS_PER_LEVEL 3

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
int guard_x[8], guard_y[8];
unsigned char guard_state[8];
unsigned char guard_speed[8];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[12];
int word_len, errors_no, max_errors;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};

static int diff_opt, vidas_opt, speed_opt;
static int prev_px, prev_py, spawn_timer, nasty_clock;
static int survive_clock;
static int nasty_dx[8], nasty_dy[8];
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;
static int hud_key_a, hud_key_b;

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

static int max_nasties(void)
{
    int n;
    n = 2 + diff_opt + level_no - 1;
    if (n > MAX_NASTY) n = MAX_NASTY;
    return n;
}

static int spawn_interval(void)
{
    int n;
    n = 150 - diff_opt * 35 - level_no * 8;
    if (speed_opt) n -= 20;
    if (n < 45) n = 45;
    return n;
}

static void draw_arena(void)
{
    box_log(2, 32, 124, 3, COL_WALL);
    box_log(2, 170, 124, 3, COL_WALL);
    box_log(2, 32, 2, 141, COL_WALL);
    box_log(124, 32, 2, 141, COL_WALL);
}

static void draw_gem_at(int x, int y, int erase)
{
    unsigned char c;
    if (erase) {
        box_log(x - 2, y - 2, 12, 14, COL_BG);
        return;
    }
    c = COL_GEM;
#ifdef SG6
    rect_el(x >> 1, y >> 2, 3, 2, c);
    rect_el((x >> 1) + 1, (y >> 2) + 2, 1, 1, c);
    return;
#endif
    box_log(x + 3, y, 2, 2, c);
    box_log(x + 1, y + 2, 6, 3, c);
    box_log(x + 2, y + 5, 4, 2, c);
    box_log(x + 3, y + 7, 2, 2, c);
    box_log(x + 3, y + 3, 1, 1, COL_BG);
}

static void draw_player_at(int x, int y, int erase)
{
    unsigned char c;
    if (erase) {
        box_log(x - 2, y - 4, 12, 18, COL_BG);
        return;
    }
    c = COL_MAN;
#ifdef SG6
    rect_el(x >> 1, y >> 2, 4, 3, c);
    rect_el((x >> 1) + 1, y >> 2, 1, 1, COL_BG);
    return;
#endif
    box_log(x + 2, y, 4, 3, c);
    box_log(x + 1, y + 3, 6, 4, c);
    box_log(x, y + 4, 1, 3, c);
    box_log(x + 7, y + 4, 1, 3, c);
    box_log(x + 1, y + 7, 2, 3, c);
    box_log(x + 5, y + 7, 2, 3, c);
}

static void draw_nasty_at(int i, int erase)
{
    int x, y;
    unsigned char c;
    x = guard_x[i];
    y = guard_y[i];
    if (erase) {
        box_log(x - 2, y - 4, 12, 16, COL_BG);
        return;
    }
    c = COL_NASTY;
#ifdef SG6
    rect_el(x >> 1, y >> 2, 4, 3, c);
    rect_el((x >> 1) + 1, (y >> 2) + 1, 1, 1, COL_EYE);
    rect_el((x >> 1) + 2, (y >> 2) + 1, 1, 1, COL_EYE);
    return;
#endif
    box_log(x + 1, y, 1, 2, c);        /* espinhos */
    box_log(x + 6, y, 1, 2, c);
    box_log(x, y + 2, 8, 5, c);        /* corpo */
    box_log(x + 1, y + 7, 2, 2, c);    /* patas */
    box_log(x + 5, y + 7, 2, 2, c);
    box_log(x + 2, y + 3, 1, 2, COL_EYE);
    box_log(x + 5, y + 3, 1, 2, COL_EYE);
}

static void sync_score(void)
{
    int i, n;
    if (score > hi_score)
        hi_score = score;
    round_no = 11300 + level_no;
    n = 0;
    for (i = 0; i < MAX_NASTY; i++)
        if (guard_state[i]) n++;
    enemy_no = n;
    guard_no = n;
    target_x = treasure_x[0];
    target_y = treasure_y[0];
    exit_x = treasure_x[0];
    exit_y = treasure_y[0];
    quota_no = GEMS_PER_LEVEL;
    time_left = invuln_no;
    timer_no = spawn_timer;
    bullet_no = shots_no;
    lamp_left = speed_opt;
    holes_no = spawn_no;
    speed_no = diff_opt;
    treasure_left = quota_no - hits_no;
    treasure_got = kills_no;
    exit_open = 1;
    cell_x = player_x >> 3;
    cell_y = player_y >> 3;
    phase_no = deaths;
    facing_no = vidas_opt;
    dist_no = shots_no;
    errors_no = deaths;
    max_errors = lives + deaths;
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

static void draw_hud(void)
{
    char buf[36];
    int ka, kb, n, i;
    n = 0;
    for (i = 0; i < MAX_NASTY; i++)
        if (guard_state[i]) n++;
    ka = (int)score * 131 + level_no * 17 + lives;
    kb = deaths * 1000 + msg_id * 10 + diff_opt
         + hits_no * 100 + n;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " NIV", level_no);
    pair(buf, " VID", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " G", hits_no);
    pair(buf, "/3 A", n);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
#ifdef SG6
        draw_line_cached(2, 11, "", C_TXT);
#else
        draw_line_cached(2, 11, "FUJA AMEACAS",
                         C_TXT);
#endif
    lines_valid = 1;
}

static void clear_nasties(void)
{
    int i;
    for (i = 0; i < MAX_NASTY; i++)
        guard_state[i] = 0;
}

static void place_gem(void)
{
    int tries, dx, dy;
    for (tries = 0; tries < 12; tries++) {
        treasure_x[0] = 12 + rng_next(96);
        treasure_y[0] = 44 + rng_next(104);
        dx = treasure_x[0] - player_x;
        if (dx < 0) dx = -dx;
        dy = treasure_y[0] - player_y;
        if (dy < 0) dy = -dy;
        if (dx + dy > 36)
            break;
    }
    treasure_state[0] = 1;
    draw_gem_at(treasure_x[0], treasure_y[0], 0);
}

static void draw_field_full(void)
{
    int i;
    clear_screen();
    draw_arena();
    if (treasure_state[0])
        draw_gem_at(treasure_x[0], treasure_y[0], 0);
    for (i = 0; i < MAX_NASTY; i++)
        if (guard_state[i])
            draw_nasty_at(i, 0);
    draw_player_at(player_x, player_y, 0);
    prev_px = player_x;
    prev_py = player_y;
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "PEGUE 3 GEMAS"
    };
    clear_screen();
    panel_line(0, "MENACE", C_ACC);
    panel_line(1, "FUJA AMEACAS", C_TXT);
    guard_x[0] = 24; guard_y[0] = 70;
    guard_x[1] = 92; guard_y[1] = 92;
    draw_nasty_at(0, 0);
    draw_nasty_at(1, 0);
    draw_gem_at(60, 64, 0);
    draw_player_at(60, 92, 0);
    panel_lines(ls, 2, 7);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    draw_line_cached(0, 9, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    scat(buf, "Z VIDAS ");
    pair(buf, "", vidas_opt ? 5 : 3);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 RAPIDO ");
    scat(buf, speed_opt ? "SIM" : "NAO");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "FUJA AMEACAS",
        "QUE PERSEGUEM",
        "PEGUE 3 GEMAS",
        "POR NIVEL",
        "GEMA VALE 50 PTS",
        "OPAZ M CORRE",
        "JOY FOGO CORRE"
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
    guard_x[0] = 56; guard_y[0] = 84;
    draw_nasty_at(0, 0);
    panel_line(0, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "GEMAS ", kills_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_level(void)
{
    clear_nasties();
    player_x = START_X;
    player_y = START_Y;
    hits_no = 0;
    invuln_no = 45;
    spawn_timer = 25;
    nasty_clock = 0;
    survive_clock = 0;
    set_msg("");
    game_state = 2;
    clear_screen();
    draw_arena();
    place_gem();
    draw_player_at(player_x, player_y, 0);
    prev_px = player_x;
    prev_py = player_y;
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void setup_game(void)
{
    games++;
    score = 0;
    lives = vidas_opt ? 5 : 3;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    spawn_no = 0;
    landed_no = 0;
    end_reason = 0;
    rng_state = (unsigned int)(34567 + frame_no * 41);
    setup_level();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    draw_game_over();
    sync_score();
}

static void level_won(void)
{
    int bonus;
    bonus = 100 + level_no * 20;
    score += (unsigned int)bonus;
    landed_no++;
    sfx_fanfare();
    set_msg("NIVEL! M SEGUE");
    game_state = 4;
    draw_hud();
    sync_score();
}

static void player_hit(void)
{
    deaths++;
    lives--;
    sfx_boom();
    if (lives <= 0) {
        game_over();
        return;
    }
    set_msg("ALCANCADO!");
    draw_player_at(player_x, player_y, 1);
    player_x = START_X;
    player_y = START_Y;
    invuln_no = 90;
    if (treasure_state[0])
        draw_gem_at(treasure_x[0], treasure_y[0], 0);
    draw_player_at(player_x, player_y, 0);
    prev_px = player_x;
    prev_py = player_y;
    draw_hud();
    sync_score();
}

static void spawn_nasty(void)
{
    static const int corner_x[4] = {8, 112, 8, 112};
    static const int corner_y[4] = {40, 40, 150, 150};
    int i, n, c, dx, dy;
    n = 0;
    for (i = 0; i < MAX_NASTY; i++)
        if (guard_state[i]) n++;
    if (n >= max_nasties())
        return;
    for (i = 0; i < MAX_NASTY; i++) {
        if (!guard_state[i]) {
            spawn_no++;
            c = rng_next(4);
            dx = corner_x[c] - player_x;
            if (dx < 0) dx = -dx;
            dy = corner_y[c] - player_y;
            if (dy < 0) dy = -dy;
            if (dx + dy < 60)
                c = (c + 2) & 3;
            guard_state[i] = 1;
            guard_x[i] = corner_x[c];
            guard_y[i] = corner_y[c];
            guard_speed[i] =
                (unsigned char)(spawn_no % 3);
            nasty_dx[i] = (c & 1) ? -1 : 1;
            nasty_dy[i] = (c & 2) ? -1 : 1;
            draw_nasty_at(i, 0);
            draw_hud();
            return;
        }
    }
}

static int nasty_hits_player(int i)
{
    int dx, dy;
    dx = guard_x[i] - player_x;
    if (dx < 0) dx = -dx;
    dy = guard_y[i] - player_y;
    if (dy < 0) dy = -dy;
    if (dx < 7 && dy < 9)
        return 1;
    return 0;
}

static void move_nasties(void)
{
    int i, step, dx, dy, adx, ady;
    step = 2;
    if (speed_opt)
        step++;
    for (i = 0; i < MAX_NASTY; i++) {
        if (!guard_state[i])
            continue;
        draw_nasty_at(i, 1);
        if (guard_speed[i] == 2) {
            /* vagueia em diagonal, rebatendo */
            guard_x[i] += nasty_dx[i] * step;
            guard_y[i] += nasty_dy[i] * step;
            if (guard_x[i] < 8) {
                guard_x[i] = 8;
                nasty_dx[i] = 1;
            }
            if (guard_x[i] > 112) {
                guard_x[i] = 112;
                nasty_dx[i] = -1;
            }
            if (guard_y[i] < 40) {
                guard_y[i] = 40;
                nasty_dy[i] = 1;
            }
            if (guard_y[i] > 152) {
                guard_y[i] = 152;
                nasty_dy[i] = -1;
            }
        } else {
            /* persegue pelo eixo de maior distancia */
            dx = player_x - guard_x[i];
            dy = player_y - guard_y[i];
            adx = dx < 0 ? -dx : dx;
            ady = dy < 0 ? -dy : dy;
            if (adx >= ady) {
                if (dx > 0) guard_x[i] += step;
                if (dx < 0) guard_x[i] -= step;
            } else {
                if (dy > 0) guard_y[i] += step;
                if (dy < 0) guard_y[i] -= step;
            }
            if (guard_x[i] < 6) guard_x[i] = 6;
            if (guard_x[i] > 114) guard_x[i] = 114;
            if (guard_y[i] < 38) guard_y[i] = 38;
            if (guard_y[i] > 158) guard_y[i] = 158;
        }
        draw_nasty_at(i, 0);
    }
    if (treasure_state[0])
        draw_gem_at(treasure_x[0], treasure_y[0], 0);
    draw_player_at(player_x, player_y, 0);
}

static void play_frame(int input)
{
    int step, i, period, dx, dy;
    step = 2;
    if (input & MOVE_FIRE)
        step = 3;
    if (speed_opt)
        step++;
    if (input & MOVE_LEFT) player_x -= step;
    if (input & MOVE_RIGHT) player_x += step;
    if (input & MOVE_UP) player_y -= step;
    if (input & MOVE_DOWN) player_y += step;
    if (player_x < 6) player_x = 6;
    if (player_x > 114) player_x = 114;
    if (player_y < 38) player_y = 38;
    if (player_y > 158) player_y = 158;
    if (player_x != prev_px || player_y != prev_py) {
        draw_player_at(prev_px, prev_py, 1);
        if (treasure_state[0])
            draw_gem_at(treasure_x[0],
                        treasure_y[0], 0);
        draw_player_at(player_x, player_y, 0);
        prev_px = player_x;
        prev_py = player_y;
    }
    if (invuln_no > 0)
        invuln_no--;
    /* sobreviver pontua */
    survive_clock++;
    if (survive_clock >= 30) {
        survive_clock = 0;
        shots_no++;
        score += 1;
        draw_hud();
    }
    /* pegou a gema */
    if (treasure_state[0]) {
        dx = treasure_x[0] - player_x;
        if (dx < 0) dx = -dx;
        dy = treasure_y[0] - player_y;
        if (dy < 0) dy = -dy;
        if (dx < 8 && dy < 10) {
            treasure_state[0] = 0;
            draw_gem_at(treasure_x[0],
                        treasure_y[0], 1);
            draw_player_at(player_x, player_y, 0);
            hits_no++;
            kills_no++;
            score += 50;
            sfx_flag();
            if (hits_no >= GEMS_PER_LEVEL) {
                level_won();
                return;
            }
            set_msg("GEMA! +50");
            place_gem();
            draw_hud();
        }
    }
    spawn_timer--;
    if (spawn_timer <= 0) {
        spawn_nasty();
        spawn_timer = spawn_interval();
    }
    nasty_clock++;
    period = 3 - diff_opt;
    if (level_no > 3 && period > 1)
        period--;
    if (nasty_clock >= period) {
        nasty_clock = 0;
        move_nasties();
    }
    if (invuln_no <= 0) {
        for (i = 0; i < MAX_NASTY; i++) {
            if (guard_state[i]
                && nasty_hits_player(i)) {
                guard_state[i] = 0;
                draw_nasty_at(i, 1);
                player_hit();
                return;
            }
        }
    }
    sync_score();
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
    round_no = 11301;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    diff_opt = 1;
    vidas_opt = 0;
    speed_opt = 0;
    player_x = START_X;
    player_y = START_Y;
    invuln_no = 0;
    spawn_timer = 0;
    rng_state = 23456;
    scopy(cur_word, "MENACE");
    word_len = 6;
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
    clear_nasties();
    sync_score();
    lines_valid = 0;
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                vidas_opt = vidas_opt ? 0 : 1;
                players_mode = vidas_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                speed_opt = speed_opt ? 0 : 1;
                lines_valid = 0;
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
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if (ev_char == '9') {
                    level_no++;
                    setup_level();
                }
            } else if (ev_char == 'M'
                       || ev_char == '[') {
                level_no++;
                setup_level();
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
            if (ev_char == '['
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA",
                           C_TXT);
            } else
                play_frame(input);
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
