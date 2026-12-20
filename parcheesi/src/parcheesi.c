/*
 * PARCHEESI (familia Parchisi) ZX81
 * -> CCE MC-1000
 * Confirmacao: titulo exato
 * Parcheesi/Pachisi/Parchisi nao
 * consta p/ ZX81 (o Parchisi do
 * Timex/Sinclair Computers, de
 * Ferry Groothedde/Cedric
 * Bastiaans, e p/ TS2068 e ZX
 * Spectrum 48K, LISTing ago/1987).
 * A mesma familia consta no ZX81:
 * Mens Erger Je Niet, 1983, ZX81
 * 16K, e Mensch Aergere Dich
 * Nicht, 1987, ZX81 16K (Sinclair
 * Library, editora nao
 * registrada) - o "Dont Be
 * Aggravated", variante holan-
 * desa/alema do Parchisi, titulo
 * distinto do Ludo ja convertido.
 * Slug parcheesi ausente no
 * CATALOGO e no repo. Recriacao
 * original das regras publicas do
 * Parchis/Parcheesi: sem ROM,
 * codigo, tabuleiro ou arte
 * copiados. Adaptacoes declaradas
 * no bloco do jogo. pt-BR sem
 * acentos. Opcoes no titulo: A
 * nivel da CPU, Z pecas 4/2, N
 * humanos 1/2/4, 2 velocidade.
 * Teclado: M/espaco rola e
 * confirma, O/P escolhe a peca;
 * joystick 1: fogo rola/confirma,
 * esquerda/direita escolhe (Q e o
 * baixo do joystick 1). Quem
 * comeca escolhe; nao misturar.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 124, conjunto ZX 81 -
 * MC 1000. Modo de jogo, IRQ
 * propria sem encadear a da ROM,
 * matriz AY reg7 reescrito a cada
 * varredura, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (pretas
 * sobre branco), SG6 -DSG6 $60
 * (A/S global, placar em blocos,
 * EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de
 * comparacoes booleanas.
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

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned int font[45] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38
};

static unsigned int glyph_for(char ch)
{
    static const char *const tab =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-!>+/:.=";
    int i;
    for (i = 0; tab[i]; i++)
        if (tab[i] == ch)
            return font[i + 1];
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
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD, 0xBF};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04, 0x02};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q', 'N'};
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


static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        /* joystick 1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O/P/A/Z cursor, M fogo.
         * Q nao e baixo no teclado: Q e o
         * baixo do joystick 1. */
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;
        if (y1 & 0x01) input |= MOVE_UP;       /* A */
        if (scan_line(0xFB) & 0x08) input |= MOVE_DOWN; /* Z */
        if (scan_line(0xDF) & 0x02) {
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

/* ---------------- o jogo ----------------
 * Parchis/Parcheesi reduzido e
 * declarado: 4 jogadores (humanos
 * 1/2/4, resto CPU), 4 pecas cada
 * (opcao 2), 1 dado de 1 a 6.
 * Tabuleiro reduzido: anel de 40
 * casas (o classico tem 68), reta
 * final de 4 e centro; progresso
 * -1 ninho, 0..39 anel, 40..43
 * reta, 44 centro exato (passar
 * nao pode). Sai do ninho so com
 * 5. Saidas (5/15/25/35 no anel
 * global) e estrelas (0/10/20/30)
 * sao casas seguras: sem captura
 * nelas, cabem 2 pecas. Duas
 * pecas do mesmo jogador numa
 * casa do anel formam bloqueio:
 * adversario nao passa nem pousa,
 * terceira peca nao pousa. Pousar
 * em adversario sozinho fora de
 * casa segura captura: volta ao
 * ninho. Adaptacao: captura, 6 e
 * chegada ao centro dao vez extra
 * (sem bonus de 20/10 casas nem
 * penalidade de tres 6 seguidos).
 * Sem jogada legal, passa a vez.
 * Vence quem levar todas as pecas
 * ao centro. Fases: 0 rolar,
 * 1 escolher peca, 2 espera CPU/
 * mensagem, 3 fim. */
int game_state, score, hi_score, round_no, frame_no;
int skill_mode, time_left, players_mode, phase_no;
int speed_no, turn_no, cursor_no, sel_no;
int pawn_pos[16], dice_no, winner_no, legal_no;
int rolls_no, moves_no, captures_no, exits_no;
int blocks_no, safe_no, cpu_plays, rejected_no;
int finished_no[4], human_no, pawns_no;
static int diff_opt, pawns_opt, humans_opt, spd_opt;
static int rng_state, prev_input, field_full;
static int msg_timer, cpu_timer, hud_dirty, map_dirty;
static int legal_mask[4], extra_turn, six_streak;
static int dirty_x[16], dirty_y[16], dirty_n, board_full;
static char msg_buf[24];

static int rnd(int n)
{
    rng_state = (rng_state * 75 + 74) % 65537;
    if (rng_state < 0) rng_state = -rng_state;
    return (rng_state >> 4) % n;
}
static void pair(char *buf, const char *label, int v)
{
    char tmp[8];
    int i, neg;
    scat(buf, label);
    neg = 0;
    if (v < 0) { neg = 1; v = -v; }
    i = 0;
    if (v == 0) tmp[i++] = '0';
    while (v > 0) { tmp[i++] = (char)('0' + v % 10); v /= 10; }
    if (neg) scat(buf, "-");
    while (i > 0) {
        char one[2];
        one[0] = tmp[--i]; one[1] = 0;
        scat(buf, one);
    }
}
static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_timer = 90;
    hud_dirty = 1;
}
static int is_human(int pl)
{
    if (humans_opt == 4) return 1;
    if (humans_opt == 2) {
        if (pl == 0) return 1;
        if (pl == 2) return 1;
        return 0;
    }
    return pl == 0;
}
static int entry_of(int pl) { return pl * 10 + 5; }
static int global_of(int pl, int pos)
{
    int g;
    if (pos < 0) return -1;
    if (pos >= 40) return -2;
    g = entry_of(pl) + pos;
    if (g >= 40) g -= 40;
    return g;
}
static int is_safe_global(int g)
{
    if (g < 0) return 0;
    if (g % 10 == 5) return 1;
    if (g % 10 == 0) return 1;
    return 0;
}
/* quantas pecas de pl (ou -1=todos)
 * estao na casa global g do anel */
static int count_at(int pl, int g)
{
    int p, k, n;
    n = 0;
    for (p = 0; p < 4; p++) {
        if (pl >= 0 && p != pl) continue;
        for (k = 0; k < pawns_no; k++)
            if (global_of(p, pawn_pos[p * 4 + k]) == g)
                n++;
    }
    return n;
}
static int owner_at(int g)
{
    int p, k;
    for (p = 0; p < 4; p++)
        for (k = 0; k < pawns_no; k++)
            if (global_of(p, pawn_pos[p * 4 + k]) == g)
                return p;
    return -1;
}
static int blockade_at(int g)
{
    int p;
    for (p = 0; p < 4; p++)
        if (count_at(p, g) >= 2) return 1;
    return 0;
}
/* destino ou -99 se ilegal; usa
 * dice_no. Sem soma de booleanos. */
static int dest_of(int pl, int k)
{
    int pos, dest, step, g;
    pos = pawn_pos[pl * 4 + k];
    if (pos >= 44) return -99;
    if (pos < 0) {
        if (dice_no != 5) return -99;
        g = entry_of(pl);
        if (count_at(-1, g) >= 2) return -99;
        return 0;
    }
    dest = pos + dice_no;
    if (dest > 44) return -99;
    for (step = pos + 1; step <= dest; step++) {
        if (step >= 40) break;
        g = global_of(pl, step);
        if (blockade_at(g)) {
            if (step == dest) return -99;
            if (count_at(pl, g) < 2) return -99;
        }
    }
    if (dest < 40) {
        g = global_of(pl, dest);
        if (count_at(-1, g) >= 2) return -99;
    }
    return dest;
}
static void compute_legal(void)
{
    int k;
    legal_no = 0;
    for (k = 0; k < 4; k++) {
        legal_mask[k] = 0;
        if (k < pawns_no) {
            if (dest_of(turn_no, k) != -99) {
                legal_mask[k] = 1;
                legal_no++;
            }
        }
    }
}
static void recount(void)
{
    int p, k, s, n;
    int *pp;
    s = 0;
    pp = pawn_pos;
    for (p = 0; p < 4; p++) {
        n = 0;
        for (k = 0; k < 4; k++) {
            if (k < pawns_no) {
                if (*pp >= 44) n++;
                if (p == 0 && *pp > 0) s += *pp;
            }
            pp++;
        }
        (void)n;
    }
    score = s + captures_no * 10;
    if (score > hi_score) hi_score = score;
}
static void sync_score(void)
{
    recount();
    *(unsigned char *)0x0123 = (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 = (unsigned char)(hi_score & 0xFF);
}

/* ---------------- desenho ---------------- */
#if defined(SG6)
#define BX 1
#define BY 1
#define CELL 4
#else
#define BX 3
#define BY 26
#define CELL 11
#endif
static int player_color(int pl)
{
#ifdef MONO
    (void)pl; return 0;
#elif defined(SG6)
    static const int c[4] = {3, 2, 1, 0};
    return c[pl];
#else
    static const int c[4] = {3, 2, 0, 1};
    return c[pl];
#endif
}
static void urect(int x, int y, int w, int h, int c)
{
#ifdef SG6
    rect_el(x, y, w, h, (unsigned char)c);
#else
    rect(x, y, w, h, (unsigned char)c);
#endif
}
static void utext(int x, int y, const char *s, int c)
{
#ifdef SG6
    mini_text(x, y, s, (unsigned char)c);
#else
    draw_text_xy(x, y, s, (unsigned char)c, 1);
#endif
}
static void track_coord(int g, int *x, int *y)
{
    if (g < 11) { *x = g; *y = 0; }
    else if (g < 20) { *x = 10; *y = g - 10; }
    else if (g < 31) { *x = 30 - g; *y = 10; }
    else { *x = 0; *y = 40 - g; }
}
static void pawn_coord(int pl, int k, int *x, int *y)
{
    int pos, g, h;
    pos = pawn_pos[pl * 4 + k];
    if (pos < 0) {
        int nx[4], ny[4];
        nx[0] = 1; ny[0] = 1;
        nx[1] = 8; ny[1] = 1;
        nx[2] = 8; ny[2] = 8;
        nx[3] = 1; ny[3] = 8;
        *x = nx[pl] + (k & 1);
        *y = ny[pl] + (k >> 1);
        return;
    }
    if (pos >= 44) { *x = 5; *y = 5; return; }
    if (pos >= 40) {
        h = pos - 39; /* 1..4 rumo centro */
        if (pl == 0) { *x = 5; *y = h; }
        else if (pl == 1) { *x = 10 - h; *y = 5; }
        else if (pl == 2) { *x = 5; *y = 10 - h; }
        else { *x = h; *y = 5; }
        return;
    }
    g = global_of(pl, pos);
    track_coord(g, x, y);
}
static void mark_dirty(int cx, int cy)
{
    int i;
    for (i = 0; i < dirty_n; i++)
        if (dirty_x[i] == cx && dirty_y[i] == cy)
            return;
    if (dirty_n < 16) {
        dirty_x[dirty_n] = cx;
        dirty_y[dirty_n] = cy;
        dirty_n++;
    }
    map_dirty = 1;
}
static void mark_pawn(int pl, int k)
{
    int x, y;
    pawn_coord(pl, k, &x, &y);
    mark_dirty(x, y);
}
static void draw_cell_xy(int cx, int cy)
{
    int x, y, g, c, p, k, px, py, n, idx, board;
    x = BX + cx * CELL;
    y = BY + cy * CELL;
    c = C_BG;
    board = 0;
    /* anel */
    g = -1;
    {
        int gg, tx, ty;
        for (gg = 0; gg < 40; gg++) {
            track_coord(gg, &tx, &ty);
            if (tx == cx && ty == cy) g = gg;
        }
    }
    if (g >= 0) {
        board = 1;
#ifdef MONO
        c = 1;
#else
        c = 1; /* amarelo */
#endif
        if (is_safe_global(g)) c = C_ACC;
        if (g % 10 == 5) c = player_color(g / 10);
    } else if (cx == 5 || cy == 5) {
        if (cx >= 1 && cx <= 9 && cy >= 1 && cy <= 9) {
            board = 1;
            c = 1;
            if (cx == 5 && cy == 5) c = C_ACC;
        }
    }
    urect(x, y, CELL, CELL, c);
    if (board) {
#ifdef SG6
        urect(x, y, CELL, 1, C_BG);
        urect(x, y, 1, CELL, C_BG);
#elif defined(MONO)
        rect(x, y, CELL, 1, 0);
        rect(x, y + CELL - 1, CELL, 1, 0);
        rect(x, y, 1, CELL, 0);
        rect(x + CELL - 1, y, 1, CELL, 0);
#else
        rect(x, y, CELL, 1, C_BG);
        rect(x, y + CELL - 1, CELL, 1, C_BG);
        rect(x, y, 1, CELL, C_BG);
        rect(x + CELL - 1, y, 1, CELL, C_BG);
#endif
    }
    /* pecas nesta casa (ate 2 no anel;
     * ninho/centro mostram todas) */
    n = 0;
    for (p = 0; p < 4; p++)
        for (k = 0; k < pawns_no; k++) {
            pawn_coord(p, k, &px, &py);
            if (px == cx && py == cy) n++;
        }
    idx = 0;
    for (p = 0; p < 4; p++)
        for (k = 0; k < pawns_no; k++) {
            int ox, oy, sz, sel;
            pawn_coord(p, k, &px, &py);
            if (px != cx || py != cy) continue;
            sel = 0;
            if (game_state == 2 && phase_no == 1)
                if (p == turn_no && k == sel_no)
                    sel = 1;
#ifdef SG6
            sz = 3;
            ox = x; oy = y;
            if (n > 1) { ox = x + (idx & 1) * 2; oy = y + (idx >> 1) * 2; sz = 2; }
            urect(ox, oy, sz, sz, player_color(p));
            if (sel) urect(ox, oy, sz, 1, 1);
#else
            sz = 7;
            ox = x + 2; oy = y + 2;
            if (n > 1) {
                ox = x + 1 + (idx & 1) * 5;
                oy = y + 1 + (idx >> 1) * 5;
                sz = 5;
            }
            if (sel) rect(ox - 1, oy - 1, sz + 2, sz + 2, C_ACC);
            rect(ox, oy, sz, sz, (unsigned char)player_color(p));
            rect(ox + 1, oy + 1, sz - 2, sz - 2,
                 (unsigned char)(player_color(p) == 1 ? 3 : 1));
            {
                char d[2];
                d[0] = (char)('1' + p); d[1] = 0;
                draw_text_xy(ox + (sz - 3) / 2,
                             oy + (sz - 5) / 2, d,
                             (unsigned char)player_color(p), 1);
            }
#endif
            idx++;
        }
}
static void draw_board(void)
{
    int cx, cy, i;
    if (board_full) {
        for (cy = 0; cy < 11; cy++)
            for (cx = 0; cx < 11; cx++)
                draw_cell_xy(cx, cy);
        board_full = 0;
    } else {
        for (i = 0; i < dirty_n; i++)
            draw_cell_xy(dirty_x[i], dirty_y[i]);
    }
    dirty_n = 0;
    map_dirty = 0;
}
static void draw_hud(void)
{
    char buf[28];
    int p;
    if (!hud_dirty) return;
    hud_dirty = 0;
#ifdef SG6
    urect(46, 0, 18, 48, C_BG);
    utext(47, 1, "PARC", C_TXT);
    buf[0] = 0; pair(buf, "VEZ", turn_no + 1);
    utext(47, 6, buf, C_ACC);
    buf[0] = 0; pair(buf, "DAD", dice_no);
    utext(47, 11, buf, C_TXT);
    for (p = 0; p < 4; p++) {
        buf[0] = 0;
        pair(buf, "P", p + 1);
        pair(buf, ":", finished_no[p]);
        utext(47, 17 + p * 5, buf, player_color(p));
    }
    buf[0] = 0; pair(buf, "CAP", captures_no);
    utext(47, 38, buf, C_TXT);
#else
    rect(0, 0, 128, 24, C_BG);
    buf[0] = 0;
    pair(buf, "VEZ P", turn_no + 1);
    pair(buf, " DADO ", dice_no);
    utext(4, 2, buf, C_TXT);
    buf[0] = 0;
    for (p = 0; p < 4; p++) {
        pair(buf, "P", p + 1);
        pair(buf, ":", finished_no[p]);
        scat(buf, " ");
    }
    utext(4, 10, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "CAP ", captures_no);
    pair(buf, " BLOQ ", blocks_no);
    utext(4, 18, buf, C_TXT);
    rect(0, BY + 11 * CELL + 2, 128, 30, C_BG);
    if (msg_timer > 0)
        utext(4, BY + 11 * CELL + 4, msg_buf, C_ACC);
    else if (game_state == 2 && phase_no == 0)
        utext(4, BY + 11 * CELL + 4,
              is_human(turn_no) ? "M ROLA O DADO" : "CPU PENSA",
              C_TXT);
    else if (game_state == 2 && phase_no == 1)
        utext(4, BY + 11 * CELL + 4, "O/P PECA M MOVE", C_TXT);
#endif
}
static void draw_field(void)
{
    if (game_state == 5) return;
    if (field_full) {
        clear_screen();
        field_full = 0;
        board_full = 1;
        map_dirty = 1;
        hud_dirty = 1;
    }
    if (map_dirty) draw_board();
    draw_hud();
    sync_score();
}
static void draw_scene_title(void)
{
    int i;
#ifdef SG6
    urect(0, 0, 64, 14, C_BG);
    for (i = 0; i < 4; i++)
        urect(8 + i * 12, 4, 6, 6, player_color(i));
#else
    rect(0, 0, 128, 64, C_BG);
    for (i = 0; i < 4; i++) {
        rect(14 + i * 28, 18, 18, 18,
             (unsigned char)player_color(i));
        rect(18 + i * 28, 22, 10, 10, 1);
    }
    /* dado */
    rect(52, 42, 24, 24, 1);
    rect(58, 48, 4, 4, C_ACC);
    rect(66, 56, 4, 4, C_ACC);
    rect(62, 52, 4, 4, C_ACC);
#endif
}
static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[5] = {
        "PARCHEESI", "FAMILIA PARCHIS",
        "ZX81 1983/1987", "M TECLADO",
        "FOGO JOYSTICK"};
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 5, 4);
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[24];
    panel_line(9, diff_opt == 0 ? "A CPU FACIL" :
               diff_opt == 1 ? "A CPU NORMAL" :
               "A CPU DIFICIL", C_ACC);
    buf[0] = 0;
    pair(buf, "Z PEC ", pawns_opt);
    pair(buf, " N HUM ", humans_opt);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}
static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "SAI DO NINHO COM 5",
        "6 CAPTURA E CENTRO",
        "DAO VEZ EXTRA",
        "2 PECAS = BLOQUEIO",
        "SAIDA/ESTRELA SEGURA",
        "CENTRO SO EXATO",
        "LEVE TODAS AO CENTRO"};
    clear_screen();
    panel_lines(ls, 8, 1);
    panel_line(10, "O/P ESCOLHE M MOVE", C_TXT);
    panel_line(11, "ENTER PAUSA H AJUDA", C_ACC);
}
static void draw_game_over(void)
{
    char buf[24];
    clear_screen();
    draw_scene_title();
    buf[0] = 0;
    pair(buf, "VENCE P", winner_no + 1);
    panel_line(5, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "CAPTURAS ", captures_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ROLAGENS ", rolls_no);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- partida ---------------- */
static void game_over(void)
{
    phase_no = 3;
    game_state = 5;
    sync_score();
    draw_game_over();
    if (winner_no == 0) sfx_fanfare();
    else sfx_boom();
}
static void setup_game(void)
{
    int i;
    pawns_no = pawns_opt;
    human_no = humans_opt;
    skill_mode = diff_opt;
    players_mode = humans_opt;
    speed_no = spd_opt + 1;
    for (i = 0; i < 16; i++) pawn_pos[i] = -1;
    turn_no = 0;
    round_no = 1;
    dice_no = 0;
    winner_no = -1;
    rolls_no = 0; moves_no = 0; captures_no = 0;
    exits_no = 0; blocks_no = 0; safe_no = 0;
    cpu_plays = 0; rejected_no = 0;
    sel_no = 0; cursor_no = 0;
    finished_no[0] = 0; finished_no[1] = 0;
    finished_no[2] = 0; finished_no[3] = 0;
    extra_turn = 0; six_streak = 0;
    phase_no = 0;
    cpu_timer = 0;
    msg_timer = 0;
    game_state = 2;
    field_full = 1;
    set_msg("P1 COMECA: ROLE");
    draw_field();
}
static void next_turn(void)
{
    if (extra_turn) {
        extra_turn = 0;
        phase_no = 0;
        cpu_timer = 0;
        hud_dirty = 1;
        return;
    }
    six_streak = 0;
    turn_no++;
    if (turn_no > 3) {
        turn_no = 0;
        round_no++;
    }
    phase_no = 0;
    cpu_timer = 0;
    hud_dirty = 1;
}
static void do_roll(void)
{
    dice_no = rnd(6) + 1;
    rolls_no++;
    if (dice_no == 6) six_streak++;
    else six_streak = 0;
    compute_legal();
    hud_dirty = 1;
    if (legal_no == 0) {
        char buf[24];
        buf[0] = 0;
        pair(buf, "P", turn_no + 1);
        scat(buf, " SEM JOGADA");
        set_msg(buf);
        sfx_bad();
        phase_no = 2;
        cpu_timer = 0;
        return;
    }
    sel_no = 0;
    while (sel_no < 4 && !legal_mask[sel_no]) sel_no++;
    cursor_no = sel_no;
    mark_pawn(turn_no, sel_no);
    phase_no = 1;
    cpu_timer = 0;
    sfx_flag();
}
static void apply_move(int k)
{
    int pl, pos, dest, g, p, kk, cap;
    pl = turn_no;
    pos = pawn_pos[pl * 4 + k];
    dest = dest_of(pl, k);
    if (dest == -99) {
        rejected_no++;
        set_msg("JOGADA ILEGAL");
        sfx_bad();
        return;
    }
    cap = 0;
    mark_pawn(pl, k);
    if (dest < 40) {
        g = global_of(pl, dest);
        if (!is_safe_global(g)) {
            for (p = 0; p < 4; p++) {
                if (p == pl) continue;
                for (kk = 0; kk < pawns_no; kk++)
                    if (global_of(p, pawn_pos[p * 4 + kk]) == g) {
                        mark_pawn(p, kk);
                        pawn_pos[p * 4 + kk] = -1;
                        mark_pawn(p, kk);
                        cap = 1;
                    }
            }
        } else safe_no++;
    }
    pawn_pos[pl * 4 + k] = dest;
    mark_pawn(pl, k);
    if (dest >= 44) {
        /* sem finished_no[pl]++: sccz80
         * miscompilou incremento de
         * elemento de array aqui */
        if (pl == 0) finished_no[0] = finished_no[0] + 1;
        else if (pl == 1) finished_no[1] = finished_no[1] + 1;
        else if (pl == 2) finished_no[2] = finished_no[2] + 1;
        else finished_no[3] = finished_no[3] + 1;
    }
    moves_no++;
    if (pos < 0) exits_no++;
    if (cap) captures_no++;
    if (dest < 40)
        if (count_at(pl, global_of(pl, dest)) >= 2)
            blocks_no++;
    extra_turn = 0;
    if (dice_no == 6) extra_turn = 1;
    if (cap) extra_turn = 1;
    if (dest >= 44) extra_turn = 1;
    hud_dirty = 1;
    recount();
    if (cap) { set_msg("CAPTURA! VEZ EXTRA"); sfx_boom(); }
    else if (dest >= 44) { set_msg("CHEGOU AO CENTRO"); sfx_fanfare(); }
    else if (pos < 0) { set_msg("SAIU DO NINHO"); sfx_ok(); }
    else if (extra_turn) { set_msg("SEIS: VEZ EXTRA"); sfx_ok(); }
    else sfx_ok();
    if (finished_no[pl] >= pawns_no) {
        winner_no = pl;
        game_over();
        return;
    }
    next_turn();
}
static int cpu_choose(void)
{
    int k, best, bestv, dest, g, v;
    best = -1; bestv = -1000;
    for (k = 0; k < pawns_no; k++) {
        if (!legal_mask[k]) continue;
        dest = dest_of(turn_no, k);
        v = dest;
        if (pawn_pos[turn_no * 4 + k] < 0) v += 30;
        if (dest >= 44) v += 100;
        if (dest >= 40) v += 20;
        if (dest < 40) {
            g = global_of(turn_no, dest);
            if (is_safe_global(g)) v += 12;
            if (count_at(turn_no, g) >= 1) v += 18;
            if (!is_safe_global(g))
                if (count_at(-1, g) >= 1)
                    if (owner_at(g) != turn_no)
                        v += 60;
        }
        if (diff_opt == 0) v = rnd(100);
        if (diff_opt == 2) v += rnd(6);
        else if (diff_opt == 1) v += rnd(20);
        if (v > bestv) { bestv = v; best = k; }
    }
    return best;
}
static void cycle_sel(int dir)
{
    int i, k;
    if (legal_no == 0) return;
    for (i = 0; i < 4; i++) {
        k = sel_no + dir * (i + 1);
        k = ((k % 4) + 4) % 4;
        if (legal_mask[k]) {
            mark_pawn(turn_no, sel_no);
            sel_no = k;
            cursor_no = k;
            mark_pawn(turn_no, sel_no);
            sfx_flag();
            return;
        }
    }
}
static void play_frame(int input)
{
    int edge, delay;
    edge = input & ~prev_input;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) hud_dirty = 1;
    }
    delay = 36 - spd_opt * 9;
    if (delay < 6) delay = 6;
    if (phase_no == 2) {
        cpu_timer++;
        if (cpu_timer >= delay) {
            cpu_timer = 0;
            extra_turn = 0;
            if (dice_no == 6) extra_turn = 1;
            next_turn();
        }
        draw_field();
        return;
    }
    if (!is_human(turn_no)) {
        cpu_timer++;
        if (cpu_timer >= delay) {
            cpu_timer = 0;
            if (phase_no == 0) {
                cpu_plays++;
                do_roll();
            } else if (phase_no == 1) {
                int k;
                k = cpu_choose();
                if (k >= 0) apply_move(k);
                else { phase_no = 2; }
            }
        }
        draw_field();
        return;
    }
    if (control_joystick_mode) {
        if (edge & MOVE_LEFT) cycle_sel(-1);
        else if (edge & MOVE_RIGHT) cycle_sel(1);
        else if (edge & MOVE_FIRE) {
            if (phase_no == 0) do_roll();
            else if (phase_no == 1) apply_move(sel_no);
            draw_field();
            return;
        }
    } else {
        if (ev_char == 'O') cycle_sel(-1);
        else if (ev_char == 'P') cycle_sel(1);
        else if (ev_char == 'M' || ev_char == '\\') {
            if (phase_no == 0) do_roll();
            else if (phase_no == 1) apply_move(sel_no);
            draw_field();
            return;
        }
    }
    draw_field();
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
    round_no = 12401;
    skill_mode = 1;
    players_mode = 0;
    diff_opt = 1;
    pawns_opt = 4;
    humans_opt = 1;
    pawns_no = 4;
    human_no = 1;
    spd_opt = 1;
    winner_no = -1;
    sel_no = -1;
    rng_state = 19835;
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
        rng_state += 7;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'A') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                draw_title_status();
            } else if (ev_char == 'Z') {
                pawns_opt = pawns_opt == 4 ? 2 : 4;
                pawns_no = pawns_opt;
                draw_title_status();
            } else if (ev_char == 'N') {
                humans_opt = humans_opt == 1 ? 2 :
                    humans_opt == 2 ? 4 : 1;
                human_no = humans_opt;
                players_mode = humans_opt;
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
