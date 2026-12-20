/*
 * MIND THAT METEOR ZX81 -> MC-1000
 * Troca declarada: Operation nao
 * se confirmou como edicao
 * ZX81/TS1000 (buscas NVG/WOS,
 * Sinclair Library, Timex/Sinclair,
 * zx81stuff so trouxeram o jogo
 * de tabuleiro fisico de destreza
 * e Operation Wolf do Spectrum).
 * Substituto: Mind That Meteor,
 * ICL Super Programs, ZX81 1K:
 * pilotar a nave da esquerda a
 * direita pelo campo de meteoros.
 * Slug livre no catalogo, repo e
 * sequencia 127. Recriacao
 * original da descricao publica:
 * sem ROM/codigo/arte copiados.
 * pt-BR sem acentos. Titulo:
 * A velocidade, Z meteoros,
 * N vidas, 2 nivel, H ajuda.
 * Teclado O/P/A/Z, M comeca;
 * joystick 1 dir. + fogo
 * (Q = baixo do joy 1). Quem
 * comeca escolhe; nao misturar.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 127, ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6 $98,
 * RG6 -DMONO $9E pretas sobre
 * branco, SG6 -DSG6 $60 blocos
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
 * Campo logico 128x192. Blocos
 * 10x10=100 no topo (y 20..89),
 * 5 muros (y 96,106,116,126,136)
 * de 8 segmentos com resistencia
 * e vao alternado, raquete y 176.
 * Bola em subpixels /16. Fases:
 * 0 saque, 1 jogando, 2 nivel
 * vencido (espera), 3 fim. */
/* ---------------- o jogo ----------------
 * Campo logico 128x192, HUD no
 * topo, area y 20..183, saida na
 * direita x 120..127. Nave 8x6
 * parte de x 4; atravessar ate
 * x 116 completa a travessia.
 * Meteoros derivam p/ esquerda
 * e ricocheteiam em cima/baixo.
 * Fases: 0 pronto, 1 voando,
 * 3 fim. Adaptacoes declaradas
 * no README (campo maior que a
 * metade superior do 1K, vidas,
 * niveis, quase-colisao). */
int game_state, score, hi_score, round_no, frame_no;
int skill_mode, time_left, players_mode, phase_no;
int speed_no, turn_no, cursor_no, sel_no;
int ship_x, ship_y, lives_no, level_no;
int meteors_no, crossings_no, hits_no, near_no;
int lost_no, levels_done, dist_no, best_dist;
static int spd_opt, den_opt, liv_opt, lvl_opt;
static int rng_state, hud_dirty, hud_timer;
static int prev_sx, prev_sy, invuln, msg_timer;
static int mx[20], my[20], mvx[20], mvy[20];
static int mnear[20], pmx[20], pmy[20];
static char msg_buf[24];

static int rnd(int n)
{
    rng_state = rng_state * 75 + 74;
    return ((rng_state >> 8) & 0x7FFF) % n;
}
static void pair(char *buf, const char *label, int v)
{
    char num[8];
    int i = 0, j;
    scat(buf, label);
    if (v == 0) num[i++] = '0';
    else {
        char rev[8]; int r = 0;
        while (v > 0) { rev[r++] = '0' + v % 10; v /= 10; }
        while (r > 0) num[i++] = rev[--r];
    }
    num[i] = 0;
    for (j = 0; num[j]; j++) scat(buf, num + j), j = slen(num) - 1;
}
static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    *(unsigned char *)0x0123 = (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 = (unsigned char)(hi_score & 0xFF);
}
static void urect(int x, int y, int w, int h, int c)
{
#ifdef SG6
    int ex = x / 2, ey = y / 4;
    int ew = (x + w) / 2 - ex, eh = (y + h) / 4 - ey;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(ex, ey, ew, eh, (unsigned char)c);
#else
    rect(x, y, w, h, (unsigned char)c);
#endif
}
static int meteor_color(int i)
{
#ifdef MONO
    (void)i; return 0;
#elif defined(SG6)
    return 1 + (i % 3);
#else
    return i % 2 ? 3 : 1;
#endif
}
static void draw_ship_at(int x, int y, int erase)
{
#ifdef SG6
    rect_el(x / 2, y / 4, 5, 2,
            (unsigned char)(erase ? C_BG :
                            invuln ? 3 : 1));
    return;
#endif
    if (erase) { urect(x, y, 9, 7, C_BG); return; }
#ifdef MONO
    urect(x, y + 2, 6, 3, 0);
    urect(x + 6, y + 3, 3, 1, 0);
    urect(x + 1, y, 2, 2, 0);
    urect(x + 1, y + 5, 2, 2, 0);
#else
    urect(x, y + 2, 6, 3, C_TXT);
    urect(x + 6, y + 3, 3, 1, C_ACC);
    urect(x + 1, y, 2, 2, C_ACC);
    urect(x + 1, y + 5, 2, 2, C_ACC);
#endif
}
static void draw_meteor_at(int i, int x, int y, int erase)
{
#ifdef SG6
    rect_el(x / 2, y / 4, 4, 2,
            (unsigned char)(erase ? C_BG :
                            meteor_color(i)));
    return;
#endif
    if (erase) { urect(x, y, 7, 7, C_BG); return; }
    urect(x + 1, y, 5, 7, meteor_color(i));
    urect(x, y + 2, 7, 3, meteor_color(i));
#ifdef MONO
    urect(x + 3, y + 3, 1, 1, 1);
#else
    urect(x + 3, y + 3, 1, 1, C_BG);
#endif
}
static void draw_exit(void)
{
#ifdef MONO
    urect(121, 20, 3, 164, 0);
    urect(125, 20, 2, 164, 0);
#else
    urect(121, 20, 3, 164, 0);
    urect(125, 20, 2, 164, 1);
#endif
}
static void draw_hud(void)
{
    char buf[32];
    if (!hud_dirty) return;
    hud_dirty = 0;
    buf[0] = 0;
    pair(buf, "PTS ", score);
    pair(buf, " V", lives_no);
    pair(buf, " N", level_no);
    text_at(0, buf, C_TXT);
    sync_score();
}
static void draw_field_full(void)
{
    int i;
    clear_screen();
    urect(0, 18, 128, 2, C_TXT);
    urect(0, 186, 128, 2, C_TXT);
    for (i = 0; i < 40; i++)
        urect(4 + rnd(112), 24 + rnd(156), 1, 1, C_TXT);
    draw_exit();
    for (i = 0; i < meteors_no; i++) {
        draw_meteor_at(i, mx[i], my[i], 0);
        pmx[i] = mx[i]; pmy[i] = my[i];
    }
    draw_ship_at(ship_x, ship_y, 0);
    prev_sx = ship_x; prev_sy = ship_y;
    hud_dirty = 1;
    draw_hud();
}
static void setup_level(void)
{
    int i;
    meteors_no = den_opt == 0 ? 8 : den_opt == 1 ? 12 : 16;
    if (level_no > 2 && meteors_no < 20)
        meteors_no += level_no - 2;
    if (meteors_no > 20) meteors_no = 20;
    for (i = 0; i < meteors_no; i++) {
        mx[i] = 28 + rnd(84);
        my[i] = 24 + rnd(150);
        mvx[i] = -(1 + rnd(2));
        mvy[i] = rnd(3) - 1;
        if (mvy[i] == 0) mvy[i] = 1;
        mnear[i] = 0;
    }
    ship_x = 4; ship_y = 98;
    dist_no = 0; time_left = 0;
    phase_no = 0;
    invuln = 45;
    hud_dirty = 1;
}
static void setup_game(void)
{
    score = 0;
    lives_no = liv_opt;
    level_no = lvl_opt;
    crossings_no = 0; hits_no = 0; near_no = 0;
    lost_no = 0; levels_done = 0; best_dist = 0;
    turn_no = 0; cursor_no = 0; sel_no = -1;
    game_state = 2;
    setup_level();
    draw_field_full();
}
static void draw_scene_title(void)
{
    int i;
    for (i = 0; i < 14; i++)
        draw_meteor_at(i, 10 + (i * 37) % 104,
                       6 + (i * 23) % 44, 0);
    draw_ship_at(10, 30, 0);
    urect(112, 4, 4, 52, 0);
}
static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[5] = {
        "MIND THAT", "METEOR ZX81",
        "ATRAVESSE O",
        "CAMPO A DIREITA",
        "M TECL FOGO JOY"};
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 5, 4);
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[32];
    buf[0] = 0;
    pair(buf, "A VEL ", spd_opt);
    pair(buf, " MET ", den_opt == 0 ? 8 :
         den_opt == 1 ? 12 : 16);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "N VID ", liv_opt);
    pair(buf, " 2NV ", lvl_opt);
    panel_line(10, buf, C_TXT);
    panel_line(11, "H AJUDA O/P/A/Z", C_ACC);
}
static void draw_help(void)
{
    static const char *const ls[9] = {"AJUDA",
        "O/P/A/Z PILOTA",
        "JOY 1 TAMBEM",
        "SAIDA A DIREITA",
        "DESVIE METEOROS",
        "QUASE VALE 5",
        "TRAVESSIA 100",
        "COLISAO VIDA",
        "NIVEL SOBE"};
    clear_screen();
    panel_lines(ls, 9, 1);
    panel_line(10, "ENTER PAUSA", C_TXT);
    panel_line(11, "T TIT M VOLTA", C_ACC);
}
static void draw_game_over(void)
{
    char buf[32];
    clear_screen();
    draw_scene_title();
    panel_line(5, "FIM DE JOGO", C_ACC);
    buf[0] = 0; pair(buf, "PONTOS ", score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "TRAV ", crossings_no);
    pair(buf, " NV ", levels_done);
    panel_line(7, buf, C_TXT);
    buf[0] = 0; pair(buf, "RECORDE ", hi_score);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}
static void game_over(void)
{
    phase_no = 3;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_boom();
}
static void hit_meteor(void)
{
    hits_no++;
    lives_no--;
    lost_no++;
    hud_dirty = 1;
    sfx_bad();
    if (lives_no <= 0) { game_over(); return; }
    ship_x = 4; ship_y = 98;
    dist_no = 0;
    phase_no = 0;
    invuln = 60;
    draw_field_full();
}
static void crossing_done(void)
{
    crossings_no++;
    levels_done++;
    score += 100 + level_no * 10;
    if (time_left < 300) score += (300 - time_left) / 10;
    level_no++;
    hud_dirty = 1;
    sfx_fanfare();
    setup_level();
    draw_field_full();
}
static void play_frame(int input)
{
    int i, step, mstep;
    time_left++;
    if (invuln > 0) invuln--;
    step = spd_opt;
    if (input & MOVE_LEFT) ship_x -= step;
    if (input & MOVE_RIGHT) ship_x += step;
    if (input & MOVE_UP) ship_y -= step;
    if (input & MOVE_DOWN) ship_y += step;
    if (input & 15) phase_no = 1;
    if (ship_x < 2) ship_x = 2;
    if (ship_y < 21) ship_y = 21;
    if (ship_y > 176) ship_y = 176;
    if (ship_x > dist_no) {
        if (ship_x / 8 > dist_no / 8) {
            score += 1;
            hud_dirty = 1;
        }
        dist_no = ship_x;
        if (dist_no > best_dist) best_dist = dist_no;
    }
    if (ship_x >= 116) { crossing_done(); return; }
    mstep = 0;
    if ((frame_no & 1) == 0) mstep = 1;
    if (spd_opt == 3) mstep = 1;
    if (level_no >= 4) mstep = 1;
    if (mstep) {
        for (i = 0; i < meteors_no; i++) {
            mx[i] += mvx[i];
            my[i] += mvy[i];
            if (my[i] < 22) { my[i] = 22; mvy[i] = 1; }
            if (my[i] > 175) { my[i] = 175; mvy[i] = -1; }
            if (mx[i] < 14) {
                mx[i] = 108 + rnd(8);
                my[i] = 24 + rnd(150);
                mnear[i] = 0;
            }
        }
    }
    for (i = 0; i < meteors_no; i++) {
        int dx = mx[i] - ship_x;
        int dy = my[i] - ship_y;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (invuln == 0) {
            if (dx < 8) {
                if (dy < 6) { hit_meteor(); return; }
            }
        }
        if (!mnear[i]) {
            if (dx < 13) {
                if (dy >= 6) {
                    if (dy < 12) {
                        mnear[i] = 1;
                        near_no++;
                        score += 5;
                        hud_dirty = 1;
                        sfx_flag();
                    }
                }
            }
        }
    }
    for (i = 0; i < meteors_no; i++) {
        if (pmx[i] != mx[i] || pmy[i] != my[i]) {
            draw_meteor_at(i, pmx[i], pmy[i], 1);
            draw_meteor_at(i, mx[i], my[i], 0);
            pmx[i] = mx[i]; pmy[i] = my[i];
        }
    }
    draw_exit();
    if (prev_sx != ship_x || prev_sy != ship_y
        || invuln > 0) {
        draw_ship_at(prev_sx, prev_sy, 1);
        draw_ship_at(ship_x, ship_y, 0);
        prev_sx = ship_x; prev_sy = ship_y;
    }
    hud_timer++;
    if (hud_timer > 12) {
        hud_timer = 0;
        draw_hud();
    }
    (void)msg_timer; (void)msg_buf;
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
    round_no = 12701;
    skill_mode = 1;
    players_mode = 0;
    spd_opt = 1;
    den_opt = 1;
    meteors_no = 12;
    liv_opt = 3;
    lvl_opt = 1;
    speed_no = 1;
    lives_no = 3;
    level_no = 1;
    sel_no = -1;
    rng_state = 27001;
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
                spd_opt++;
                if (spd_opt > 3) spd_opt = 1;
                speed_no = spd_opt;
                skill_mode = spd_opt;
                draw_title_status();
            } else if (ev_char == 'Z') {
                den_opt++;
                if (den_opt > 2) den_opt = 0;
                meteors_no = den_opt == 0 ? 8 :
                             den_opt == 1 ? 12 : 16;
                draw_title_status();
            } else if (ev_char == 'N') {
                liv_opt = liv_opt == 3 ? 5 : 3;
                lives_no = liv_opt;
                players_mode = liv_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                lvl_opt++;
                if (lvl_opt > 3) lvl_opt = 1;
                level_no = lvl_opt;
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
                draw_field_full();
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
