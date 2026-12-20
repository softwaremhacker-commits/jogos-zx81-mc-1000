/*
 * WHIST ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * PATIENCE, mas nao se confirmou
 * edicao ZX81 distinta: a Spectrum
 * Computing lista Patience da Haven
 * Hardware para ZX Spectrum 16K,
 * com "ZX81 due next month", e a
 * descricao e o Carlton/Klondike de
 * 7 colunas - a mesma paciencia do
 * Solitaire ja convertido. grep -i
 * patience no CATALOGO e no repo:
 * ausente. Entrou WHIST, edicao ZX81
 * confirmada: indice MIA do
 * zx81stuff.org.uk lista "Bug Byte
 * Whist" (Sinclair User 1) e o
 * anuncio da Bug-Byte na Sinclair
 * User n.1 (abril/1982) oferece
 * Whist a 4 libras entre os titulos
 * ZX81. Slug whist conferido contra
 * CATALOGO, repo e pastas da
 * sequencia 121: ausente/livre.
 * Pasta patience renomeada whist.
 * Recriacao original das regras
 * classicas do whist, sem ROM,
 * codigo ou arte copiados.
 * Adaptacoes declaradas no bloco
 * do jogo. Textos pt-BR sem acentos.
 * Opcoes: A nivel da CPU, Z meta
 * 5/7, 2 velocidade da CPU 1-4.
 * Teclado O/P cursor, M joga;
 * joystick 1 esquerda/direita/fogo,
 * Q e o baixo do joystick 1 (sem
 * uso aqui). Quem comeca escolhe.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 121, conjunto ZX 81 -
 * MC 1000. Modo de jogo, IRQ propria
 * sem encadear a da ROM, matriz AY
 * reg7 reescrito a cada varredura,
 * desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (pretas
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
    if (y1 & 0x02) input |= MOVE_UP;      /* I / joystick sobe */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        if (y1 & 0x08) input |= MOVE_LEFT;   /* joystick esq ou Y */
        if (y1 & 0x10) input |= MOVE_RIGHT;  /* joystick dir ou 1 */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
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
    push    af
    push    hl
    ld      hl, (_ticks)
    inc     hl
    ld      (_ticks), hl
    pop     hl
    pop     af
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
    beep(per[kind], 10, kind == 3 ? 6 : 3);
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

/* ---------------- o jogo: WHIST ----------------
 * Regras classicas recriadas: 4
 * jogadores em duplas (voce+parceiro
 * contra esquerda+direita), 13 cartas
 * cada, trunfo e o naipe da ultima
 * carta do carteador, quem esta a
 * esquerda do carteador sai, obriga
 * seguir o naipe da saida se tiver,
 * vaza e do maior trunfo ou, sem
 * trunfo, da maior carta do naipe da
 * saida; quem faz a vaza sai na
 * seguinte. Dupla com mais de 6
 * vazas marca o excedente; vence a
 * partida quem chega a meta.
 * Adaptacoes declaradas: sem pontos
 * de honras, jogada ilegal e recusada
 * (sem penalidade de renuncio),
 * carteador gira a cada mao, meta
 * 5/7 e niveis/velocidade da CPU nas
 * opcoes, heuristicas da CPU e
 * valores sao desta conversao.
 * Carta id = naipe*13 + valor
 * (0=2 .. 8=10, 9=J, 10=Q, 11=K, 12=A).
 * Naipes: 0 copas, 1 ouros, 2 paus,
 * 3 espadas. Jogadores: 0 voce,
 * 1 esquerda, 2 parceiro, 3 direita. */
#if defined(SG6)
#define COL_BG     4
#define COL_CARD   1
#define COL_FRAME  2
#define COL_RED    3
#define COL_BLACK  0
#elif defined(MONO)
#define COL_BG     1
#define COL_CARD   1
#define COL_FRAME  0
#define COL_RED    0
#define COL_BLACK  0
#else
#define COL_BG     2
#define COL_CARD   1
#define COL_FRAME  0
#define COL_RED    3
#define COL_BLACK  0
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
int alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
int hand_card[52];
int hand_n[4];
int trick_card[4];
int tricks_team[2];
int points_team[2];
int trump_suit, trump_card, dealer_no;
int leader_no, turn_no, led_suit, trick_n;
int winner_no, deal_no, cursor_no;
int rejected_no, played_no, cpu_plays;
int legal_no, tricks_played, match_winner;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};
static const char *const suit_tab[4] = {
    "COPAS", "OUROS", "PAUS", "ESPADAS"
};
static const char *const who_tab[4] = {
    "VOCE", "ESQUERDA", "PARCEIRO", "DIREITA"
};
static int diff_opt, meta_opt, spd_opt;
static int rng_state, prev_input, field_full;
static int msg_timer, cpu_timer, trick_done;
static int deal_done, deal_scored;
static int hud_dirty, hand_dirty, trick_dirty;
static char msg_buf[24];
static char last_lines[5][24];
static int lines_valid;

static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7F) % n;
}
static int card_suit(int c) { return c / 13; }
static int card_rank(int c) { return c % 13; }
static int team_of(int p) { return p & 1; }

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
    msg_timer = 120;
    hud_dirty = 1;
}
static int has_suit(int p, int suit)
{
    int i, c;
    for (i = 0; i < hand_n[p]; i++) {
        c = hand_card[p * 13 + i];
        if (card_suit(c) == suit)
            return 1;
    }
    return 0;
}
static int is_legal(int p, int idx)
{
    int c;
    if (idx < 0) return 0;
    if (idx >= hand_n[p]) return 0;
    if (trick_n == 0) return 1;
    c = hand_card[p * 13 + idx];
    if (card_suit(c) == led_suit) return 1;
    if (has_suit(p, led_suit)) return 0;
    return 1;
}
static int count_legal(int p)
{
    int i, n;
    n = 0;
    for (i = 0; i < hand_n[p]; i++)
        if (is_legal(p, i))
            n++;
    return n;
}
/* a carta c vence a atual melhor b? */
static int beats(int c, int b)
{
    int cs, bs;
    cs = card_suit(c);
    bs = card_suit(b);
    if (cs == trump_suit) {
        if (bs != trump_suit) return 1;
        if (card_rank(c) > card_rank(b)) return 1;
        return 0;
    }
    if (bs == trump_suit) return 0;
    if (cs != led_suit) return 0;
    if (card_rank(c) > card_rank(b)) return 1;
    return 0;
}
static int current_winner(void)
{
    int i, p, best_p, best_c, c;
    best_p = leader_no;
    best_c = trick_card[leader_no];
    for (i = 1; i < trick_n; i++) {
        p = leader_no + i;
        if (p > 3) p -= 4;
        c = trick_card[p];
        if (beats(c, best_c)) {
            best_c = c;
            best_p = p;
        }
    }
    return best_p;
}

/* ---------------- desenho ---------------- */
static unsigned char suit_color(int suit)
{
    if (suit == 0) return COL_RED;
    if (suit == 1) return COL_RED;
    return COL_BLACK;
}
static const char *rank_str(int r)
{
    static const char *const t[13] = {
        "2", "3", "4", "5", "6", "7", "8",
        "9", "10", "J", "Q", "K", "A"
    };
    return t[r];
}
/* naipe desenhado so com retangulos,
 * centrado em (cx,cy), meia-largura u */
static void draw_suit(int cx, int cy, int suit,
                      unsigned char c, int u)
{
#ifdef SG6
    (void)suit; (void)u;
    rect_el((cx >> 1) - 1, cy >> 2, 3, 2, c);
    rect_el(cx >> 1, (cy >> 2) + 2, 1, 1, c);
    return;
#endif
    if (suit == 1) {            /* ouros */
        box_log(cx - 1, cy - u, 2, 2, c);
        box_log(cx - 2, cy - u + 2, 4, 2, c);
        box_log(cx - u, cy - 1, u * 2, 2, c);
        box_log(cx - 2, cy + 1, 4, 2, c);
        box_log(cx - 1, cy + u - 2, 2, 2, c);
    } else if (suit == 2) {     /* paus */
        box_log(cx - 2, cy - u, 4, 4, c);
        box_log(cx - u, cy - 1, 4, 4, c);
        box_log(cx + u - 4, cy - 1, 4, 4, c);
        box_log(cx - 1, cy + 2, 2, u - 1, c);
    } else if (suit == 0) {     /* copas */
        box_log(cx - u, cy - u, u - 1, 4, c);
        box_log(cx + 1, cy - u, u - 1, 4, c);
        box_log(cx - u + 1, cy - 1, u * 2 - 2, 2, c);
        box_log(cx - 2, cy + 1, 4, 2, c);
        box_log(cx - 1, cy + u - 2, 2, 2, c);
    } else {                    /* espadas */
        box_log(cx - 1, cy - u, 2, 2, c);
        box_log(cx - 2, cy - u + 2, 4, 2, c);
        box_log(cx - u + 1, cy - 1, u * 2 - 2, 2, c);
        box_log(cx - u, cy + 1, u - 1, 3, c);
        box_log(cx + 1, cy + 1, u - 1, 3, c);
        box_log(cx - 1, cy + u - 2, 2, 2, c);
    }
}
static void draw_card(int x, int y, int w, int h,
                      int card, int face, int sel)
{
    unsigned char c;
    int suit;
#ifdef SG6
    /* em blocos: carta em elementos,
     * valor em mini-letra e naipe como
     * bloco colorido no rodape */
    {
        int ex, ey, ew, eh;
        ex = x >> 1; ey = y >> 2;
        ew = w >> 1; eh = h >> 2;
        if (ew < 3) ew = 3;
        if (eh < 3) eh = 3;
        rect_el(ex, ey, ew, eh, COL_BG);
        c = sel ? C_ACC : COL_FRAME;
        rect_el(ex, ey, ew, 1, c);
        rect_el(ex, ey + eh - 1, ew, 1, c);
        if (!face) {
            rect_el(ex + 1, ey + 1, ew - 2,
                    eh - 2, C_ACC);
            return;
        }
        rect_el(ex, ey, ew, 1,
                suit_color(card_suit(card)));
        rect_el(ex, ey, 1, eh,
                suit_color(card_suit(card)));
        rect_el(ex + ew - 1, ey, 1, eh,
                suit_color(card_suit(card)));
        suit = card_suit(card);
        mini_text(ex + 1, ey + 1,
                  rank_str(card_rank(card)),
                  suit_color(suit));
        rect_el(ex + ew / 2 - 1, ey + eh - 2,
                2, 1, suit_color(suit));
        return;
    }
#else
    box_log(x, y, w, h, COL_CARD);
    c = sel ? C_ACC : COL_FRAME;
    box_log(x, y, w, 1, c);
    box_log(x, y + h - 1, w, 1, c);
    box_log(x, y, 1, h, c);
    box_log(x + w - 1, y, 1, h, c);
    if (!face) {
        box_log(x + 3, y + 3, w - 6, 2, C_ACC);
        box_log(x + 3, y + h - 5, w - 6, 2, C_ACC);
        box_log(x + 3, y + 3, 2, h - 6, C_ACC);
        box_log(x + w - 5, y + 3, 2, h - 6, C_ACC);
        return;
    }
    suit = card_suit(card);
    c = suit_color(suit);
#ifdef SG6
    mini_text((x >> 1) + 1, (y >> 2) + 1,
              rank_str(card_rank(card)), c);
#else
    draw_text_xy(x + 2, y + 2,
                 rank_str(card_rank(card)), c, 1);
#endif
    draw_suit(x + w / 2, y + h - 7, suit, c,
              w > 12 ? 4 : 3);
#endif
}
static void sync_score(void)
{
    int i, total;
    score = (unsigned int)points_team[0];
    if (score > hi_score)
        hi_score = score;
    round_no = 12100 + deal_no;
    level_no = deal_no;
    skill_mode = diff_opt;
    players_mode = meta_opt;
    speed_no = spd_opt + 1;
    lamp_left = spd_opt + 1;
    lives = 1;
    time_left = 13 - tricks_played;
    timer_no = time_left;
    dist_no = time_left;
    phase_no = turn_no;
    cur_player = turn_no;
    target_x = trump_suit;
    target_y = trump_card;
    player_x = cursor_no;
    player_y = hand_n[0];
    quota_no = meta_opt ? 7 : 5;
    treasure_got = tricks_team[0];
    treasure_left = tricks_team[1];
    exit_x = leader_no;
    exit_y = winner_no;
    exit_open = trick_n;
    cell_x = cursor_no;
    cell_y = led_suit;
    enemy_no = hand_n[1];
    alien_no = hand_n[3];
    guard_no = hand_n[2];
    clues_no = points_team[1];
    cross_no = rejected_no;
    bullet_no = cpu_plays;
    bomb_no = played_no;
    trapped_no = legal_no;
    holes_no = tricks_played;
    digs_no = deal_no;
    bonks_no = rejected_no;
    bottle_no = points_team[0];
    spawn_no = kills_no;
    facing_no = turn_no;
    ball_dx = trump_suit;
    ball_dy = cursor_no;
    invuln_no = 0;
    landed_no = trick_n;
    pfloor_no = 4;
    total = 0;
    for (i = 0; i < 4; i++)
        total += hand_n[i];
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    (void)total;
}

static void draw_line_cached(int idx, int row,
                             const char *s,
                             unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 24; i++) {
            if (last_lines[idx][i] != s[i]) {
                same = 0;
                break;
            }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 23 && s[i]; i++)
        last_lines[idx][i] = s[i];
    last_lines[idx][i] = 0;
    panel_line(row, s, c);
}
static void draw_hud(void)
{
    char buf[36];
    if (!hud_dirty && lines_valid)
        return;
    hud_dirty = 0;
    buf[0] = 0;
    pair(buf, "NOS", points_team[0]);
    pair(buf, "/", tricks_team[0]);
    pair(buf, " ELES", points_team[1]);
    pair(buf, "/", tricks_team[1]);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "TRUNFO ");
    scat(buf, trump_suit == 3 ? "ESPAD" :
              suit_tab[trump_suit]);
    pair(buf, " M", meta_opt ? 7 : 5);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_timer > 0 && msg_buf[0])
        draw_line_cached(2, 7, msg_buf, C_ACC);
    else if (turn_no == 0 && !trick_done
             && !deal_done)
        draw_line_cached(2, 7, "SUA VEZ O/P M",
                         C_TXT);
    else {
        buf[0] = 0;
        scat(buf, "VEZ ");
        scat(buf, who_tab[turn_no]);
        draw_line_cached(2, 7, buf, C_TXT);
    }
    buf[0] = 0;
    pair(buf, "VOCE", hand_n[0]);
    pair(buf, " PARC", hand_n[2]);
    draw_line_cached(3, 10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ESQ", hand_n[1]);
    pair(buf, " DIR", hand_n[3]);
    pair(buf, " V", tricks_played + 1 > 13 ?
         13 : tricks_played + 1);
    draw_line_cached(4, 11, buf, C_ACC);
    lines_valid = 1;
}
static void draw_hand(void)
{
    int i, x, sel;
#ifdef SG6
    rect_el(0, 31, 64, 9, COL_BG);
    for (i = 0; i < hand_n[0]; i++) {
        int ex, card;
        ex = 1 + i * 4;
        card = hand_card[i];
        if (i == cursor_no)
            rect_el(ex + 1, 31, 2, 1, C_ACC);
        rect_el(ex, 32, 3, 7, COL_BG);
        rect_el(ex, 32, 3, 1,
                i == cursor_no ? C_ACC :
                suit_color(card_suit(card)));
        mini_text(ex, 33,
                  rank_str(card_rank(card)),
                  suit_color(card_suit(card)));
        rect_el(ex, 37, 3, 1,
                suit_color(card_suit(card)));
    }
    return;
#else
    box_log(0, 126, 128, 34, COL_BG);
    for (i = 0; i < hand_n[0]; i++) {
        x = 5 + i * 9;
        sel = 0;
        if (i == cursor_no) sel = 1;
        if (sel) {
            box_log(x + 3, 126, 3, 2, C_ACC);
            box_log(x + 4, 128, 1, 2, C_ACC);
        }
        draw_card(x, 130, 9, 26,
                  hand_card[i], 1, sel);
    }
#endif
}
static void draw_trick(void)
{
    int p, x, y;
    box_log(24, 34, 80, 76, COL_BG);
    /* versos dos adversarios/parceiro */
    draw_card(54, 34, 20, 8, 0, 0, 0);
    draw_card(24, 64, 8, 20, 0, 0, 0);
    draw_card(96, 64, 8, 20, 0, 0, 0);
    for (p = 0; p < 4; p++) {
        if (trick_card[p] < 0) continue;
        if (p == 0) { x = 56; y = 84; }
        else if (p == 2) { x = 56; y = 44; }
        else if (p == 1) { x = 34; y = 64; }
        else { x = 78; y = 64; }
        draw_card(x, y, 16, 24, trick_card[p],
                  1, p == winner_no && trick_done);
    }
}
static void draw_field_full(void)
{
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    lines_valid = 0;
    field_full = 0;
    hand_dirty = 0;
    trick_dirty = 0;
    hud_dirty = 1;
    draw_trick();
    draw_hand();
    draw_hud();
    sync_score();
}
static void draw_field(void)
{
    if (field_full) {
        draw_field_full();
        return;
    }
    /* incremental: so vaza, mao ou placar */
    if (trick_dirty) {
        draw_trick();
        trick_dirty = 0;
    }
    if (hand_dirty) {
        draw_hand();
        hand_dirty = 0;
    }
    draw_hud();
    sync_score();
}
static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 80, COL_BG);
    for (i = 0; i < 4; i++)
        draw_card(14 + i * 26, 10, 20, 30,
                  i * 13 + 12, 1, 0);
    for (i = 0; i < 4; i++)
        draw_suit(24 + i * 26, 62, i,
                  suit_color(i), 5);
}
static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "WHIST", "ZX81 BUG-BYTE",
        "M TECLADO", "FOGO JOYSTICK"};
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 4, 5);
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A CPU ");
    scat(buf, mode_tab[diff_opt]);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "Z META ", meta_opt ? 7 : 5);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}
static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "DUPLAS VOCE+PARCEIRO",
        "13 CARTAS TRUNFO VIRA",
        "SIGA O NAIPE DA SAIDA",
        "MAIOR TRUNFO FAZ A VAZA",
        "VAZAS ALEM DE 6 PONTUAM",
        "O/P CURSOR M JOGA",
        "ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 8, 1);
}
static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, match_winner == 0 ?
               "VITORIA DA DUPLA" :
               "DERROTA DA DUPLA", C_ACC);
    buf[0] = 0;
    pair(buf, "NOS", points_team[0]);
    pair(buf, " ELES", points_team[1]);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MAOS ", deal_no);
    pair(buf, " VAZAS", hits_no);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- partida ---------------- */
static void sort_hand(int p)
{
    int i, j, a, b, tmp;
    for (i = 0; i < hand_n[p]; i++)
        for (j = i + 1; j < hand_n[p]; j++) {
            a = hand_card[p * 13 + i];
            b = hand_card[p * 13 + j];
            if (card_suit(b) < card_suit(a)
                || (card_suit(b) == card_suit(a)
                    && card_rank(b) > card_rank(a))) {
                tmp = a;
                hand_card[p * 13 + i] = b;
                hand_card[p * 13 + j] = tmp;
            }
        }
}
static void new_deal(void)
{
    int deck[52];
    int i, j, tmp, p;
    for (i = 0; i < 52; i++)
        deck[i] = i;
    for (i = 51; i > 0; i--) {
        j = rnd(i + 1);
        tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
    leader_no = dealer_no + 1;
    if (leader_no > 3) leader_no = 0;
    for (p = 0; p < 4; p++) {
        hand_n[p] = 0;
        trick_card[p] = -1;
    }
    for (i = 0; i < 52; i++) {
        p = leader_no + i;
        while (p > 3) p -= 4;
        hand_card[p * 13 + hand_n[p]] = deck[i];
        hand_n[p]++;
    }
    trump_card = deck[51];
    trump_suit = card_suit(trump_card);
    for (p = 0; p < 4; p++)
        sort_hand(p);
    tricks_team[0] = 0;
    tricks_team[1] = 0;
    tricks_played = 0;
    trick_n = 0;
    led_suit = -1;
    winner_no = -1;
    turn_no = leader_no;
    cursor_no = 0;
    trick_done = 0;
    deal_done = 0;
    deal_scored = 0;
    cpu_timer = 0;
    legal_no = count_legal(0);
    deal_no++;
    field_full = 1;
    set_msg("NOVA MAO");
    sync_score();
}
static void setup_game(void)
{
    points_team[0] = 0;
    points_team[1] = 0;
    dealer_no = rnd(4);
    deal_no = 0;
    rejected_no = 0;
    played_no = 0;
    cpu_plays = 0;
    hits_no = 0;
    shots_no = 0;
    deaths = 0;
    kills_no = 0;
    match_winner = -1;
    rng_state = 12345 + frame_no * 37;
    games++;
    game_state = 2;
    new_deal();
    prev_input = read_input();
    draw_field();
}
static void game_over(void)
{
    end_reason = match_winner + 1;
    deaths++;
    lives = 0;
    game_state = 5;
    sync_score();
    draw_game_over();
    if (match_winner == 0)
        sfx_fanfare();
    else
        sfx_boom();
}
/* custo p/ CPU: trunfo caro, carta alta cara */
static int card_cost(int c)
{
    int v;
    v = card_rank(c);
    if (card_suit(c) == trump_suit)
        v += 20;
    return v;
}
static int cpu_choose(int p)
{
    int legal[13];
    int i, n, idx, c, best, best_i, win_p;
    int partner_winning, must_follow;
    n = 0;
    for (i = 0; i < hand_n[p]; i++)
        if (is_legal(p, i))
            legal[n++] = i;
    if (n == 1) return legal[0];
    if (diff_opt == 0)
        return legal[rnd(n)];
    if (trick_n == 0) {
        /* saida: maior carta do naipe nao
         * trunfo mais longo (dificil sai
         * baixo desse naipe sem A/K) */
        int suit_n[4];
        int s, bs, bn;
        for (s = 0; s < 4; s++) suit_n[s] = 0;
        for (i = 0; i < hand_n[p]; i++)
            suit_n[card_suit(hand_card[p * 13 + i])]++;
        bs = -1;
        bn = -1;
        for (s = 0; s < 4; s++) {
            if (s == trump_suit) continue;
            if (suit_n[s] > bn) {
                bn = suit_n[s];
                bs = s;
            }
        }
        if (bs < 0) bs = trump_suit;
        best = -1;
        best_i = legal[0];
        for (i = 0; i < n; i++) {
            c = hand_card[p * 13 + legal[i]];
            if (card_suit(c) != bs) continue;
            if (card_rank(c) > best) {
                best = card_rank(c);
                best_i = legal[i];
            }
        }
        if (diff_opt == 2 && best < 11) {
            best = 99;
            for (i = 0; i < n; i++) {
                c = hand_card[p * 13 + legal[i]];
                if (card_suit(c) != bs) continue;
                if (card_rank(c) < best) {
                    best = card_rank(c);
                    best_i = legal[i];
                }
            }
        }
        return best_i;
    }
    win_p = current_winner();
    partner_winning = 0;
    if (team_of(win_p) == team_of(p))
        partner_winning = 1;
    must_follow = has_suit(p, led_suit);
    if (!partner_winning) {
        /* menor carta que faz a vaza;
         * dificil so trunfa se for a
         * ultima ou trunfo baixo */
        best = 99;
        best_i = -1;
        for (i = 0; i < n; i++) {
            idx = legal[i];
            c = hand_card[p * 13 + idx];
            if (!beats(c, trick_card[win_p]))
                continue;
            if (diff_opt == 2
                && card_suit(c) == trump_suit
                && led_suit != trump_suit
                && trick_n < 3
                && card_rank(c) > 5)
                continue;
            if (card_cost(c) < best) {
                best = card_cost(c);
                best_i = idx;
            }
        }
        if (best_i >= 0)
            return best_i;
    }
    /* parceiro fazendo ou sem como fazer:
     * menor carta legal, evitando trunfo
     * quando pode descartar */
    best = 99;
    best_i = legal[0];
    for (i = 0; i < n; i++) {
        idx = legal[i];
        c = hand_card[p * 13 + idx];
        if (card_cost(c) < best) {
            best = card_cost(c);
            best_i = idx;
        }
    }
    (void)must_follow;
    return best_i;
}
static void play_card(int p, int idx)
{
    int i, c;
    c = hand_card[p * 13 + idx];
    for (i = idx; i < hand_n[p] - 1; i++)
        hand_card[p * 13 + i] =
            hand_card[p * 13 + i + 1];
    hand_n[p]--;
    if (trick_n == 0)
        led_suit = card_suit(c);
    trick_card[p] = c;
    trick_n++;
    played_no++;
    if (p == 0) {
        shots_no++;
        hand_dirty = 1;
        if (cursor_no >= hand_n[0])
            cursor_no = hand_n[0] - 1;
        if (cursor_no < 0) cursor_no = 0;
    } else
        cpu_plays++;
    trick_dirty = 1;
    hud_dirty = 1;
    sfx_ok();
    if (trick_n == 4) {
        winner_no = current_winner();
        tricks_team[team_of(winner_no)]++;
        if (team_of(winner_no) == 0)
            hits_no++;
        tricks_played++;
        trick_done = 1;
        cpu_timer = 0;
        set_msg(team_of(winner_no) == 0 ?
                "VAZA NOSSA" : "VAZA DELES");
    } else {
        turn_no = p + 1;
        if (turn_no > 3) turn_no = 0;
        cpu_timer = 0;
        if (turn_no == 0)
            legal_no = count_legal(0);
    }
    sync_score();
    draw_field();
}
static void try_player_play(void)
{
    if (turn_no != 0) return;
    if (trick_done || deal_done) return;
    if (!is_legal(0, cursor_no)) {
        rejected_no++;
        set_msg("SIGA O NAIPE");
        sfx_bad();
        hud_dirty = 1;
        sync_score();
        draw_field();
        return;
    }
    play_card(0, cursor_no);
}

static void finish_trick(void)
{
    int p, meta;
    for (p = 0; p < 4; p++)
        trick_card[p] = -1;
    trick_n = 0;
    led_suit = -1;
    trick_done = 0;
    trick_dirty = 1;
    hud_dirty = 1;
    if (tricks_played >= 13) {
        if (!deal_scored) {
            deal_scored = 1;
            if (tricks_team[0] > 6)
                points_team[0] +=
                    tricks_team[0] - 6;
            if (tricks_team[1] > 6)
                points_team[1] +=
                    tricks_team[1] - 6;
        }
        meta = meta_opt ? 7 : 5;
        if (points_team[0] >= meta
            || points_team[1] >= meta) {
            match_winner =
                points_team[0] > points_team[1]
                ? 0 : 1;
            draw_field();
            game_over();
            return;
        }
        deal_done = 1;
        cpu_timer = 0;
        set_msg("FIM DA MAO");
        sync_score();
        draw_field();
        return;
    }
    leader_no = winner_no;
    turn_no = winner_no;
    winner_no = -1;
    cpu_timer = 0;
    if (turn_no == 0)
        legal_no = count_legal(0);
    sync_score();
    draw_field();
}
static void play_frame(int input)
{
    int edge, delay;
    edge = input & ~prev_input;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            hud_dirty = 1;
    }
    delay = 42 - spd_opt * 11;
    if (delay < 8) delay = 8;
    if (deal_done) {
        cpu_timer++;
        if (cpu_timer >= delay * 3) {
            dealer_no++;
            if (dealer_no > 3) dealer_no = 0;
            new_deal();
            draw_field();
        }
        return;
    }
    if (trick_done) {
        cpu_timer++;
        if (cpu_timer >= delay * 2)
            finish_trick();
        else
            draw_field();
        return;
    }
    if (turn_no != 0) {
        cpu_timer++;
        if (cpu_timer >= delay)
            play_card(turn_no,
                      cpu_choose(turn_no));
        else
            draw_field();
        return;
    }
    /* sua vez */
    if (control_joystick_mode) {
        if (edge & MOVE_LEFT) {
            if (cursor_no > 0) cursor_no--;
            hand_dirty = 1;
            sfx_flag();
        } else if (edge & MOVE_RIGHT) {
            if (cursor_no < hand_n[0] - 1)
                cursor_no++;
            hand_dirty = 1;
            sfx_flag();
        } else if (edge & MOVE_FIRE) {
            try_player_play();
            return;
        }
        draw_field();
    } else {
        if (ev_char == 'O') {
            if (cursor_no > 0) cursor_no--;
            hand_dirty = 1;
            sfx_flag();
        } else if (ev_char == 'P') {
            if (cursor_no < hand_n[0] - 1)
                cursor_no++;
            hand_dirty = 1;
            sfx_flag();
        } else if (ev_char == 'M'
                   || ev_char == '\\') {
            try_player_play();
            return;
        }
        draw_field();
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
    round_no = 12101;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 1;
    level_no = 1;
    diff_opt = 1;
    meta_opt = 0;
    spd_opt = 1;
    pfloor_no = 4;
    dealer_no = 0;
    deal_no = 0;
    trump_suit = 0;
    trump_card = 12;
    turn_no = 0;
    leader_no = 0;
    winner_no = -1;
    led_suit = -1;
    rng_state = 12345;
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
                draw_title_status();
            } else if (ev_char == 'Z') {
                meta_opt = meta_opt ? 0 : 1;
                players_mode = meta_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                spd_opt++;
                if (spd_opt > 3) spd_opt = 0;
                speed_no = spd_opt + 1;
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
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                prev_input = read_input();
                field_full = 1;
                draw_field();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                game_state = 3;
                panel_line(7, "PAUSA", C_ACC);
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
