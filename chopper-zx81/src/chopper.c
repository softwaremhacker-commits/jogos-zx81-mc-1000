/*
 * CHOPPER ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricoes
 * publicas: a lista NVG/World of Spectrum
 * dos snaps ZX81 registra "Chopper
 * (FNAR! Ed). ZX81" (zx81/snaps/chopper.p)
 * e o catalogo Timex/Sinclair descreve
 * Chopper, da Just Games, 16K para
 * TS 1000 (familia ZX81), anunciado na
 * Sync de nov/dez de 1982: manobrar o
 * helicoptero pela caverna ate a base
 * inimiga, desviando do fogo constante
 * dos tanques, dos misseis e dos
 * obstaculos, em terreno acidentado.
 * Titulo exato e slug chopper-zx81
 * conferidos com grep -i contra o
 * CATALOGO-ZX81.md e o repo/ (446
 * titulos): ausentes dos dois (so ha o
 * distinto Chopper Drop 3000, de 2009).
 * Recriacao original a partir da descricao
 * publica, sem ROM, codigo ou arte
 * copiados. Adaptacoes declaradas:
 * caverna com rolagem, gravidade e
 * inercia, tiro do helicoptero, valores,
 * vidas, opcoes e ritmo sao desta
 * conversao. Opcoes no titulo: A
 * dificuldade FACIL/NORMAL/DIFICIL,
 * Z vidas 3/5, 2 velocidade rapida sim/nao.
 * Teclado O/P/A/Z e M atira; joystick 1
 * direcoes e fogo atira (Q e o baixo do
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

/* ---------------- o jogo: CHOPPER ----------------
 * Helicoptero pela caverna ate a base
 * inimiga, desviando do fogo dos tanques,
 * dos misseis e do terreno. A/Z sobe e
 * desce (com gravidade e inercia), O/P
 * avanca e recua, M atira. Distancia vale
 * pontos; tanque abatido 50, missil 30;
 * chegar a base vale bonus e sobe o nivel
 * (caverna mais longa e estreita, mais
 * inimigos). Bater no terreno ou ser
 * atingido custa uma vida. Adaptacao
 * declarada a partir da descricao publica. */
#if defined(SG6)
#define COL_BG     4
#define COL_HELI   1
#define COL_ROCK   2
#define COL_TANK   3
#define COL_BASE   0
#define COL_SHOT   3
#define COL_WIN    4
#elif defined(MONO)
#define COL_BG     1
#define COL_HELI   0
#define COL_ROCK   0
#define COL_TANK   0
#define COL_BASE   0
#define COL_SHOT   0
#define COL_WIN    1
#else
#define COL_BG     2
#define COL_HELI   1
#define COL_ROCK   0
#define COL_TANK   3
#define COL_BASE   3
#define COL_SHOT   3
#define COL_WIN    2
#endif

#define START_X 28
#define START_Y 96
#define MAX_ENT 8
#define ENT_TANK 1
#define ENT_MISS 2
#define ENT_SHELL 3
#define MAX_PM 3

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
static int prev_px, prev_py, spawn_timer, scroll_clock;
static int py8, vy8, fire_clock;
static int ent_vx[8], ent_vy[8], ent_timer[8];
static int pm_x[3], pm_y[3];
static unsigned char pm_state[3];
static unsigned char ceil_h[32], floor_h[32];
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

static int goal_dist(void)
{
    return 70 + diff_opt * 20 + (level_no - 1) * 15;
}

static int rock_max(void)
{
    int n;
    n = 18 + diff_opt * 6 + (level_no - 1) * 2;
    if (n > 34) n = 34;
    return n;
}

static int scroll_interval(void)
{
    int n;
    n = 5 - diff_opt;
    if (speed_opt) n -= 2;
    if (n < 2) n = 2;
    return n;
}

static int spawn_interval(void)
{
    int n;
    n = 110 - diff_opt * 25 - level_no * 5;
    if (n < 40) n = 40;
    return n;
}

static void draw_terrain_col(int cx)
{
    box_log(cx * 4, 32, 4, ceil_h[cx], COL_ROCK);
    box_log(cx * 4, 176 - floor_h[cx], 4,
            floor_h[cx], COL_ROCK);
}

static void redraw_terrain_at(int x, int w,
                              int y, int h)
{
    int cx, c0, c1;
    c0 = x >> 2;
    c1 = (x + w) >> 2;
    if (c0 < 0) c0 = 0;
    if (c1 > 31) c1 = 31;
    for (cx = c0; cx <= c1; cx++) {
        if (y < 32 + ceil_h[cx])
            box_log(cx * 4, 32, 4, ceil_h[cx],
                    COL_ROCK);
        if (y + h > 176 - floor_h[cx])
            box_log(cx * 4, 176 - floor_h[cx], 4,
                    floor_h[cx], COL_ROCK);
    }
}

static void draw_base_at(int x, int y)
{
    /* base inimiga: torre, cupula e porta */
    box_log(x, y, 18, 16, COL_BASE);
    box_log(x + 5, y - 6, 8, 6, COL_BASE);
    box_log(x + 8, y - 10, 2, 4, COL_SHOT);
    box_log(x + 6, y + 6, 6, 10, COL_WIN);
    box_log(x + 2, y + 3, 3, 3, COL_WIN);
    box_log(x + 13, y + 3, 3, 3, COL_WIN);
}

static void draw_heli_at(int x, int y, int erase)
{
    if (erase) {
        box_log(x - 8, y - 4, 28, 15, COL_BG);
        redraw_terrain_at(x - 8, 28, y - 4, 15);
        return;
    }
#ifdef SG6
    rect_el((x - 6) >> 1, y >> 2, 9, 2, COL_HELI);
    rect_el((x + 2) >> 1, (y + 2) >> 2, 2, 1, COL_BG);
    return;
#endif
    if ((frame_no >> 2) & 1)
        box_log(x - 4, y - 3, 18, 1, COL_HELI);
    else
        box_log(x - 1, y - 3, 12, 1, COL_HELI);
    box_log(x + 3, y - 2, 2, 2, COL_HELI);
    box_log(x, y, 11, 5, COL_HELI);       /* fuselagem */
    box_log(x + 7, y + 1, 3, 2, COL_WIN); /* cabine */
    box_log(x - 7, y + 1, 7, 2, COL_HELI);/* cauda */
    box_log(x - 8, y - 1, 2, 4, COL_HELI);
    box_log(x + 1, y + 6, 9, 1, COL_HELI);/* patim */
}

static void draw_ent_at(int i, int erase)
{
    int x, y;
    x = guard_x[i];
    y = guard_y[i];
    if (erase) {
        box_log(x - 2, y - 3, 18, 14, COL_BG);
        redraw_terrain_at(x - 2, 18, y - 3, 14);
        return;
    }
    if (guard_speed[i] == ENT_TANK) {
#ifdef SG6
        rect_el(x >> 1, y >> 2, 6, 2, COL_TANK);
        return;
#endif
        box_log(x + 3, y, 6, 3, COL_TANK);   /* torre */
        box_log(x + 1, y + 3, 11, 3, COL_TANK);
        box_log(x, y + 6, 13, 3, COL_TANK);  /* lagartas */
        box_log(x - 3, y - 2, 6, 2, COL_TANK);/* cano */
    } else if (guard_speed[i] == ENT_MISS) {
#ifdef SG6
        rect_el(x >> 1, y >> 2, 4, 1, COL_SHOT);
        return;
#endif
        box_log(x, y + 1, 8, 3, COL_SHOT);
        box_log(x + 8, y, 3, 5, COL_SHOT);   /* aletas */
        box_log(x - 2, y + 2, 2, 1, COL_HELI);
    } else {
        box_log(x, y, 3, 3, COL_SHOT);
    }
}

static void draw_pm_at(int i, int erase)
{
    if (erase) {
        box_log(pm_x[i] - 1, pm_y[i] - 1, 9, 4, COL_BG);
        redraw_terrain_at(pm_x[i] - 1, 9, pm_y[i] - 1, 4);
        return;
    }
    box_log(pm_x[i], pm_y[i], 7, 2, COL_HELI);
}

static void sync_score(void)
{
    int i, n;
    if (score > hi_score)
        hi_score = score;
    round_no = 11300 + level_no;
    n = 0;
    for (i = 0; i < MAX_ENT; i++)
        if (guard_state[i]) n++;
    enemy_no = n;
    guard_no = n;
    target_x = 108;
    target_y = 140;
    exit_x = 108;
    exit_y = 140;
    quota_no = goal_dist();
    time_left = invuln_no;
    timer_no = spawn_timer;
    bullet_no = shots_no;
    lamp_left = speed_opt;
    holes_no = spawn_no;
    speed_no = diff_opt;
    treasure_left = quota_no - dist_no;
    treasure_got = kills_no;
    exit_open = dist_no > quota_no - 20 ? 1 : 0;
    cell_x = player_x >> 3;
    cell_y = player_y >> 3;
    phase_no = deaths;
    facing_no = vidas_opt;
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
    int ka, kb;
    ka = ((int)score / 5) * 131 + level_no * 17 + lives;
    kb = deaths * 1000 + msg_id * 10 + diff_opt
         + (dist_no / 5) * 7 + kills_no;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "P", (int)score);
    pair(buf, " N", level_no);
    pair(buf, " V", lives);
    pair(buf, " AB", kills_no);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " D", dist_no);
    pair(buf, "/", goal_dist());
    draw_line_cached(1, 1, buf, C_ACC);
#ifdef SG6
    /* na SG6 a linha de mensagem cairia
     * sobre o chao da caverna: fica vazia */
    draw_line_cached(2, 11, "", C_TXT);
#else
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, "ATE A BASE",
                         C_TXT);
#endif
    lines_valid = 1;
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAX_ENT; i++)
        guard_state[i] = 0;
    for (i = 0; i < MAX_PM; i++)
        pm_state[i] = 0;
}

static void init_terrain(void)
{
    int cx, ch, fh, mx;
    mx = rock_max();
    ch = 10;
    fh = 10;
    for (cx = 0; cx < 32; cx++) {
        if (cx > 6) {
            ch += rng_next(9) - 4;
            fh += rng_next(9) - 4;
        }
        if (ch < 4) ch = 4;
        if (ch > mx) ch = mx;
        if (fh < 4) fh = 4;
        if (fh > mx) fh = mx;
        ceil_h[cx] = (unsigned char)ch;
        floor_h[cx] = (unsigned char)fh;
    }
}

static void draw_field_full(void)
{
    int i, cx;
    clear_screen();
    for (cx = 0; cx < 32; cx++)
        draw_terrain_col(cx);
    for (i = 0; i < MAX_ENT; i++)
        if (guard_state[i])
            draw_ent_at(i, 0);
    draw_heli_at(player_x, player_y, 0);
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
        "M JOGA  H AJUDA", "DESVIE E ATIRE"
    };
    int cx;
    init_terrain();
    clear_screen();
#ifndef SG6
    for (cx = 0; cx < 32; cx++)
        draw_terrain_col(cx);
#endif
    panel_line(0, "CHOPPER", C_ACC);
    panel_line(1, "CAVERNA INIMIGA", C_TXT);
    panel_lines(ls, 2, 7);
    lines_valid = 0;
    draw_title_status();
    draw_heli_at(34, 84, 0);
#ifndef SG6
    guard_x[0] = 8;
    guard_y[0] = 176 - floor_h[3] - 9;
    guard_speed[0] = ENT_TANK;
    draw_ent_at(0, 0);
    draw_base_at(104, 176 - floor_h[28] - 16);
#endif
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
        "VOE PELA CAVERNA",
        "ATE A BASE",
        "DESVIE DE TANQUES",
        "MISSEIS E ROCHAS",
        "OPAZ M ATIRA",
        "TANQUE 50 MISSIL 30",
        "JOY FOGO ATIRA"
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
    draw_heli_at(30, 84, 0);
    draw_base_at(96, 96);
    panel_line(0, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ABATES ", kills_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void respawn(void)
{
    player_x = START_X;
    player_y = START_Y;
    py8 = START_Y << 3;
    vy8 = 0;
    invuln_no = 90;
    prev_px = player_x;
    prev_py = player_y;
}

static void setup_level(void)
{
    clear_entities();
    init_terrain();
    dist_no = 0;
    scroll_no = 0;
    scroll_clock = 0;
    spawn_timer = 60;
    fire_clock = 0;
    respawn();
    invuln_no = 60;
    set_msg("");
    game_state = 2;
    draw_field_full();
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
    rng_state = (unsigned int)(31337 + frame_no * 41);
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
    bonus = 200 + level_no * 50;
    score += (unsigned int)bonus;
    hits_no++;
    sfx_fanfare();
    set_msg("NA BASE! M SEGUE");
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
    set_msg("ATINGIDO!");
    draw_heli_at(player_x, player_y, 1);
    respawn();
    draw_heli_at(player_x, player_y, 0);
    draw_hud();
    sync_score();
}

static int free_ent(void)
{
    int i;
    for (i = 0; i < MAX_ENT; i++)
        if (!guard_state[i])
            return i;
    return -1;
}

static void spawn_enemy(void)
{
    int i;
    i = free_ent();
    if (i < 0)
        return;
    spawn_no++;
    guard_state[i] = 1;
    ent_timer[i] = 50 + rng_next(50);
    if (spawn_no % 2 == 0) {
        guard_speed[i] = ENT_TANK;
        guard_x[i] = 118;
        guard_y[i] = 176 - floor_h[30] - 9;
        ent_vx[i] = -1;
        ent_vy[i] = 0;
    } else {
        guard_speed[i] = ENT_MISS;
        guard_x[i] = 118;
        guard_y[i] = 56 + rng_next(84);
        ent_vx[i] = -2 - diff_opt;
        ent_vy[i] = 0;
    }
    draw_ent_at(i, 0);
}

static void tank_fire(int i)
{
    int j;
    j = free_ent();
    if (j < 0)
        return;
    guard_state[j] = 1;
    guard_speed[j] = ENT_SHELL;
    guard_x[j] = guard_x[i] - 4;
    guard_y[j] = guard_y[i] - 4;
    ent_vx[j] = -2;
    if (player_y < guard_y[j] - 12)
        ent_vy[j] = -2;
    else if (player_y > guard_y[j] + 12)
        ent_vy[j] = 1;
    else
        ent_vy[j] = -1;
    if (diff_opt == 0 && ent_vy[j] == -2)
        ent_vy[j] = -1;
    draw_ent_at(j, 0);
}

static void player_fire(void)
{
    int i;
    if (fire_clock > 0)
        return;
    for (i = 0; i < MAX_PM; i++) {
        if (!pm_state[i]) {
            pm_state[i] = 1;
            pm_x[i] = player_x + 12;
            pm_y[i] = player_y + 2;
            shots_no++;
            fire_clock = 14;
            sfx_flag();
            draw_pm_at(i, 0);
            return;
        }
    }
}

static void scroll_terrain(void)
{
    int cx, ch, fh, mx, oc, of;
    mx = rock_max();
    /* desenho incremental: por coluna, so a
     * faixa que muda entre o perfil antigo e
     * o novo (rocha a mais ou fundo a mais) */
    for (cx = 0; cx < 31; cx++) {
        oc = ceil_h[cx];
        of = floor_h[cx];
        ch = ceil_h[cx + 1];
        fh = floor_h[cx + 1];
        ceil_h[cx] = (unsigned char)ch;
        floor_h[cx] = (unsigned char)fh;
        if (ch > oc)
            box_log(cx * 4, 32 + oc, 4, ch - oc,
                    COL_ROCK);
        else if (ch < oc)
            box_log(cx * 4, 32 + ch, 4, oc - ch,
                    COL_BG);
        if (fh > of)
            box_log(cx * 4, 176 - fh, 4, fh - of,
                    COL_ROCK);
        else if (fh < of)
            box_log(cx * 4, 176 - of, 4, of - fh,
                    COL_BG);
    }
    oc = ceil_h[31];
    of = floor_h[31];
    ch = ceil_h[30] + rng_next(9) - 4;
    fh = floor_h[30] + rng_next(9) - 4;
    if (ch < 4) ch = 4;
    if (ch > mx) ch = mx;
    if (fh < 4) fh = 4;
    if (fh > mx) fh = mx;
    ceil_h[31] = (unsigned char)ch;
    floor_h[31] = (unsigned char)fh;
    if (ch > oc)
        box_log(124, 32 + oc, 4, ch - oc, COL_ROCK);
    else if (ch < oc)
        box_log(124, 32 + ch, 4, oc - ch, COL_BG);
    if (fh > of)
        box_log(124, 176 - fh, 4, fh - of, COL_ROCK);
    else if (fh < of)
        box_log(124, 176 - of, 4, of - fh, COL_BG);
    dist_no++;
    scroll_no++;
    score += 1;
    draw_hud();
}

static int hits_player(int i)
{
    int dx, dy;
    dx = guard_x[i] - player_x;
    if (dx < 0) dx = -dx;
    dy = guard_y[i] - player_y;
    if (dy < 0) dy = -dy;
    if (guard_speed[i] == ENT_TANK) {
        if (dx < 12 && dy < 9) return 1;
    } else if (dx < 11 && dy < 7)
        return 1;
    return 0;
}

static void play_frame(int input)
{
    int step, i, j, cx;
    step = 2;
    if (speed_opt)
        step++;
    if (input & MOVE_LEFT) player_x -= step;
    if (input & MOVE_RIGHT) player_x += step;
    if (player_x < 14) player_x = 14;
    if (player_x > 92) player_x = 92;
    /* gravidade e inercia vertical */
    if (input & MOVE_UP)
        vy8 -= 4;
    else if (input & MOVE_DOWN)
        vy8 += 4;
    else if ((frame_no & 1) == 0)
        vy8 += 1;
    if (vy8 < -12) vy8 = -12;
    if (vy8 > 12) vy8 = 12;
    py8 += vy8;
    player_y = py8 >> 3;
    if (input & MOVE_FIRE)
        player_fire();
    if (fire_clock > 0)
        fire_clock--;
    scroll_clock++;
    if (scroll_clock >= scroll_interval()) {
        scroll_clock = 0;
        scroll_terrain();
        if (dist_no >= goal_dist()) {
            level_won();
            return;
        }
    }
    spawn_timer--;
    if (spawn_timer <= 0) {
        spawn_enemy();
        spawn_timer = spawn_interval();
    }
    /* inimigos e projeteis */
    for (i = 0; i < MAX_ENT; i++) {
        if (!guard_state[i])
            continue;
        draw_ent_at(i, 1);
        guard_x[i] += ent_vx[i];
        guard_y[i] += ent_vy[i];
        if (guard_speed[i] == ENT_TANK) {
            cx = (guard_x[i] + 6) >> 2;
            if (cx < 0) cx = 0;
            if (cx > 31) cx = 31;
            guard_y[i] = 176 - floor_h[cx] - 9;
            ent_timer[i]--;
            if (ent_timer[i] <= 0
                && guard_x[i] > player_x + 16
                && guard_x[i] < 112) {
                ent_timer[i] = 100 - diff_opt * 20;
                tank_fire(i);
            }
        }
        if (guard_speed[i] == ENT_MISS
            && (frame_no & 15) == 0)
            ent_vy[i] = rng_next(3) - 1;
        if (guard_x[i] < 2 || guard_y[i] < 34
            || guard_y[i] > 168) {
            guard_state[i] = 0;
            landed_no++;
            continue;
        }
        draw_ent_at(i, 0);
    }
    for (i = 0; i < MAX_PM; i++) {
        if (!pm_state[i])
            continue;
        draw_pm_at(i, 1);
        pm_x[i] += 4;
        if (pm_x[i] > 120) {
            pm_state[i] = 0;
            continue;
        }
        for (j = 0; j < MAX_ENT; j++) {
            int dx, dy;
            if (!guard_state[j])
                continue;
            dx = guard_x[j] - pm_x[i];
            if (dx < 0) dx = -dx;
            dy = guard_y[j] - pm_y[i];
            if (dy < 0) dy = -dy;
            if (dx < 10 && dy < 8) {
                draw_ent_at(j, 1);
                guard_state[j] = 0;
                pm_state[i] = 0;
                kills_no++;
                if (guard_speed[j] == ENT_TANK)
                    score += 50;
                else if (guard_speed[j] == ENT_MISS)
                    score += 30;
                else
                    score += 10;
                sfx_ok();
                draw_hud();
                break;
            }
        }
        if (pm_state[i])
            draw_pm_at(i, 0);
    }
    if (dist_no > goal_dist() - 20)
        draw_base_at(104, 176 - floor_h[28] - 16);
    if (player_x != prev_px || player_y != prev_py
        || (frame_no & 3) == 0) {
        draw_heli_at(prev_px, prev_py, 1);
        draw_heli_at(player_x, player_y, 0);
        prev_px = player_x;
        prev_py = player_y;
    }
    if (invuln_no > 0)
        invuln_no--;
    /* terreno: bater na rocha custa vida
     * mesmo na invulnerabilidade breve */
    cx = (player_x + 4) >> 2;
    if (cx < 0) cx = 0;
    if (cx > 31) cx = 31;
    if (player_y < 32 + ceil_h[cx] + 1
        || player_y + 7 > 176 - floor_h[cx] - 1) {
        player_hit();
        return;
    }
    if (invuln_no <= 0) {
        for (i = 0; i < MAX_ENT; i++) {
            if (guard_state[i] && hits_player(i)) {
                draw_ent_at(i, 1);
                guard_state[i] = 0;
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
    py8 = START_Y << 3;
    vy8 = 0;
    invuln_no = 0;
    spawn_timer = 0;
    rng_state = 31337;
    scopy(cur_word, "CHOPPER");
    word_len = 7;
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
    clear_entities();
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
