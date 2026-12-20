/*
 * ZX GALAXIANS ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era MOON
 * CRESTA, mas nao se confirmou edicao
 * ZX81: as descricoes publicas listam
 * arcade (Nichibutsu, 1980) e conversoes
 * Incentive de 1985 para ZX Spectrum,
 * C64, CPC, Dragon e BBC, sem ZX81; o
 * CATALOGO-ZX81.md ja registrava "Moon
 * Cresta nao e ZX81". Entrou ZX
 * GALAXIANS, shooter de formacao com
 * edicao ZX81 confirmada: Artic
 * Computing, 1982, 16K (Sinclair
 * Library/Spectrum Computing e
 * Timex/Sinclair Computers: formacao
 * que quebra e mergulha no canhao,
 * bombas, 4 vidas, placar e recorde).
 * Distinto do Galaxians da Quicksilva
 * ja convertido na sequencia 01: este e
 * o ZX-Galaxians da Artic. Slug
 * zx-galaxians conferido com grep -i
 * cresta/galaxians contra o
 * CATALOGO-ZX81.md e o repo/: ausente.
 * Pasta moon-cresta renomeada para
 * zx-galaxians, sem tocar nas pastas
 * paralelas. Recriacao original a
 * partir de descricoes publicas, sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: comandante e
 * escoltas na fileira do topo, pontos
 * em dobro no mergulho, reforcos uma
 * vez por onda, placar no topo (no
 * original, a direita), opcoes de
 * dificuldade/vidas/velocidade, vida
 * extra a 2000 e ritmo sao desta
 * conversao. Textos pt-BR sem acentos.
 * Opcoes: A FACIL/NORMAL/DIFICIL,
 * Z 4/6 vidas, 2 velocidade 1-4.
 * Teclado O/P move, M atira; joystick
 * 1 move e fogo atira, Q e o baixo do
 * joystick 1 (sem uso, jogo horizontal).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 118, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (pretas sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em blocos, EMU1000 nao
 * renderiza SG6). BSS<$4000.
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
/* ---------------- o jogo: ZX GALAXIANS ----------------
 * Formacao de aves alienigenas em V
 * balanca no topo; membros quebram a
 * formacao e mergulham em curva no
 * canhao, soltando bombas, e voltam
 * pelo topo. Comandante no centro da
 * fileira de cima, com duas escoltas.
 * Um tiro por vez; abate no mergulho
 * vale o dobro. Reforcos chegam uma
 * vez por onda quando a formacao fica
 * rala. Sem escudos e sem pouso: perde
 * vida por bomba ou colisao no
 * mergulho. Limpar a onda abre outra,
 * com mergulhos mais frequentes. */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAYER 1
#define COL_ALIEN  3
#define COL_ALIEN2 0
#define COL_FLAG   1
#define COL_BULLET 1
#define COL_BOMB   3
#elif defined(MONO)
#define COL_BG     1
#define COL_PLAYER 0
#define COL_ALIEN  0
#define COL_ALIEN2 0
#define COL_FLAG   0
#define COL_BULLET 0
#define COL_BOMB   0
#else
#define COL_BG     2
#define COL_PLAYER 1
#define COL_ALIEN  3
#define COL_ALIEN2 0
#define COL_FLAG   1
#define COL_BULLET 1
#define COL_BOMB   3
#endif

#define MAXR 5
#define MAXC 8
#define MAXA 40
#define MAXB 4
#define MAXD 3
#define PL_Y 158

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

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};
static const unsigned char row_pts[MAXR] = {
    30, 20, 20, 10, 10
};

static int diff_opt, ammo_opt, spd_opt;
static int px, prev_px, face;
static int rows, cols, quota, total_aliens;
static unsigned char alien_on[MAXA];
static unsigned char alien_diving[MAXA];
static int form_x, form_y, alien_dir;
static int prev_form_x, prev_form_y, form_moved;
static int alien_timer, bomb_timer, dive_timer;
static int bullet_on, bullet_x, bullet_y;
static int prev_bullet_on, prev_bullet_x, prev_bullet_y;
static int fire_cool;
static int bomb_on[MAXB], bomb_x[MAXB], bomb_y[MAXB];
static int prev_bomb_on[MAXB];
static int prev_bomb_x[MAXB], prev_bomb_y[MAXB];
static int dive_on[MAXD], dive_idx[MAXD];
static int dive_x[MAXD], dive_y[MAXD], dive_vx[MAXD];
static int prev_dive_on[MAXD];
static int prev_dive_x[MAXD], prev_dive_y[MAXD];
static int dives_launched, dive_kills, flag_kills;
static int reinforcements, reinf_left;
static int invuln, rng_state, prev_input;
static int field_full, field_dirty, msg_timer;
static int next_extra;
static char msg_buf[20];
static char last_lines[5][20];
static int lines_valid;

static int iabs(int v) { return v < 0 ? -v : v; }

static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7F) % n;
}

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
    msg_timer = 90;
}

static int alien_ax(int c) { return form_x + c * 14; }
static int alien_ay(int r) { return form_y + r * 12; }
static int flag_col(void) { return cols / 2; }

static int alien_period(void)
{
    int base;
    base = 14 - diff_opt * 3 - (level_no - 1);
    if (base < 6) base = 6;
    return base;
}

static int divers_active(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < MAXD; i++)
        if (dive_on[i]) n++;
    return n;
}

/* ave em V: asas levantadas, corpo no meio.
 * Comandante (r=0, coluna central) maior
 * e de outra cor na CG6/SG6. */
static void draw_alien_at(int x, int y, int r, int c)
{
    unsigned char col;
    col = (r & 1) ? COL_ALIEN2 : COL_ALIEN;
    if (r == 0 && c == flag_col())
        col = COL_FLAG;
#ifdef SG6
    rect_el(x >> 1, y >> 2, 5, 1, col);
    rect_el((x >> 1) + 1, (y >> 2) + 1, 3, 1, col);
    sg_plot_el((x >> 1) + 2, (y >> 2) + 2, col);
    return;
#endif
    box_log(x, y, 3, 3, col);            /* asa esq */
    box_log(x + 7, y, 3, 3, col);        /* asa dir */
    box_log(x + 2, y + 2, 6, 3, col);    /* corpo */
    box_log(x + 4, y + 5, 2, 3, col);    /* bico/corpo */
    box_log(x + 4, y + 2, 2, 1, COL_BG); /* olho */
    if (r == 0 && c == flag_col()) {
        box_log(x + 1, y - 2, 2, 2, col);
        box_log(x + 7, y - 2, 2, 2, col);
    }
}

static void draw_player_at(int x, unsigned char c)
{
#ifdef SG6
    rect_el((x >> 1) + 2, 39, 1, 1, c);
    rect_el(x >> 1, 40, 5, 1, c);
    return;
#endif
    box_log(x + 4, PL_Y, 2, 4, c);       /* cano */
    box_log(x + 2, PL_Y + 4, 6, 3, c);   /* torre */
    box_log(x, PL_Y + 7, 10, 3, c);      /* base */
}

static void sync_score(void)
{
    int r, c, i, bombs, best_r, best_d, d;
    if (score > hi_score)
        hi_score = score;
    round_no = 11800 + level_no;
    player_x = px;
    player_y = PL_Y;
    pfloor_no = rows;
    target_x = -20;
    target_y = -20;
    best_r = -1;
    best_d = 9999;
    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            i = r * MAXC + c;
            if (alien_on[i] && !alien_diving[i]) {
                d = iabs(alien_ax(c) - px);
                if (r > best_r
                    || (r == best_r && d < best_d)) {
                    best_r = r;
                    best_d = d;
                    target_x = alien_ax(c);
                    target_y = alien_ay(r);
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (alien_on[i] && !alien_diving[i]) {
            guard_x[i] = alien_ax(i % MAXC);
            guard_y[i] = alien_ay(i / MAXC);
            guard_state[i] = 1;
        } else
            guard_state[i] = 0;
    }
    bombs = 0;
    for (i = 0; i < MAXB; i++)
        if (bomb_on[i])
            bombs++;
    quota_no = quota;
    enemy_no = quota;
    alien_no = quota;
    guard_no = quota;
    clues_no = rows;
    cross_no = cols;
    cell_x = form_x;
    cell_y = form_y;
    bullet_no = bullet_on;
    bomb_no = bombs;
    trapped_no = bombs;
    holes_no = divers_active();
    bonks_no = dives_launched;
    digs_no = dive_kills;
    bottle_no = flag_kills;
    spawn_no = reinforcements;
    i = flag_col();
    treasure_got = flag_kills;
    treasure_left = alien_on[i] ? 1 : 0;
    treasure_x[0] = alien_on[i] ? alien_ax(i) : -20;
    treasure_y[0] = alien_on[i] ? alien_ay(0) : -20;
    treasure_state[0] =
        (unsigned char)(alien_on[i] ? 1 : 0);
    exit_x = treasure_x[0];
    exit_y = treasure_y[0];
    exit_open = quota == 0 ? 1 : 0;
    time_left = dive_timer;
    timer_no = dive_timer;
    lamp_left = spd_opt + 1;
    speed_no = alien_period();
    phase_no = alien_dir + 1;
    facing_no = alien_dir;
    ball_dx = alien_dir;
    ball_dy = 0;
    dist_no = best_d > 9000 ? -1 : best_d;
    invuln_no = invuln;
    landed_no = reinf_left;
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

static int hud_key_a, hud_key_b;
static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + level_no * 17 + lives;
    kb = quota * 1000 + msg_id * 10
        + (msg_timer > 0 ? 1 : 0);
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " N", level_no);
    pair(buf, " V", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    if (msg_timer > 0 && msg_buf[0])
        draw_line_cached(1, 1, msg_buf, C_ACC);
    else {
        buf[0] = 0;
        pair(buf, "ALI", quota);
        pair(buf, " REC", (int)hi_score);
        draw_line_cached(1, 1, buf, C_ACC);
    }
    lines_valid = 1;
}

static void draw_aliens(void)
{
    int r, c, i;
    for (r = 0; r < rows; r++)
        for (c = 0; c < cols; c++) {
            i = r * MAXC + c;
            if (alien_on[i] && !alien_diving[i])
                draw_alien_at(alien_ax(c),
                              alien_ay(r), r, c);
        }
}

static void draw_entities(void)
{
    int i, idx;
    for (i = 0; i < MAXD; i++) {
        if (dive_on[i]) {
            idx = dive_idx[i];
            draw_alien_at(dive_x[i], dive_y[i],
                          idx / MAXC, idx % MAXC);
        }
    }
    for (i = 0; i < MAXB; i++)
        if (bomb_on[i])
            box_log(bomb_x[i], bomb_y[i], 2, 5,
                    COL_BOMB);
    if (bullet_on)
        box_log(bullet_x, bullet_y, 2, 5,
                COL_BULLET);
    draw_player_at(px, COL_PLAYER);
}

static void remember_prev(void)
{
    int i;
    prev_px = px;
    prev_form_x = form_x;
    prev_form_y = form_y;
    prev_bullet_on = bullet_on;
    prev_bullet_x = bullet_x;
    prev_bullet_y = bullet_y;
    for (i = 0; i < MAXB; i++) {
        prev_bomb_on[i] = bomb_on[i];
        prev_bomb_x[i] = bomb_x[i];
        prev_bomb_y[i] = bomb_y[i];
    }
    for (i = 0; i < MAXD; i++) {
        prev_dive_on[i] = dive_on[i];
        prev_dive_x[i] = dive_x[i];
        prev_dive_y[i] = dive_y[i];
    }
}

static void draw_field_full(void)
{
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    draw_aliens();
    draw_entities();
    remember_prev();
    lines_valid = 0;
    field_full = 0;
    field_dirty = 0;
    form_moved = 0;
    draw_hud();
    sync_score();
}

static void draw_field(void)
{
    int i;
    if (field_full) {
        draw_field_full();
        return;
    }
    /* desenho incremental: apaga so as
     * entidades na posicao anterior; a
     * formacao so repinta quando anda,
     * quando um membro sai/volta do
     * mergulho ou quando um cai */
    box_log(prev_px, PL_Y, 10, 10, COL_BG);
    if (prev_bullet_on)
        box_log(prev_bullet_x, prev_bullet_y,
                2, 5, COL_BG);
    for (i = 0; i < MAXB; i++)
        if (prev_bomb_on[i])
            box_log(prev_bomb_x[i], prev_bomb_y[i],
                    2, 5, COL_BG);
    for (i = 0; i < MAXD; i++)
        if (prev_dive_on[i])
            box_log(prev_dive_x[i] - 1,
                    prev_dive_y[i] - 2,
                    12, 12, COL_BG);
    if (form_moved) {
        box_log(prev_form_x - 1, prev_form_y - 3,
                cols * 14 + 2, rows * 12 + 3,
                COL_BG);
        draw_aliens();
        form_moved = 0;
    }
    draw_entities();
    remember_prev();
    draw_hud();
    sync_score();
}

static void draw_scene_title(void)
{
    box_log(0, 0, 128, 80, COL_BG);
    draw_alien_at(52, 14, 0, flag_col());
    draw_alien_at(24, 18, 1, 0);
    draw_alien_at(80, 18, 1, 0);
    draw_alien_at(38, 36, 2, 0);
    draw_alien_at(66, 36, 3, 0);
    draw_alien_at(52, 52, 1, 0);   /* mergulhando */
    box_log(63, 68, 2, 4, COL_PLAYER);
    box_log(61, 72, 6, 3, COL_PLAYER);
    box_log(59, 75, 10, 3, COL_PLAYER);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "ZX GALAXIANS", "ARTIC 1982",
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
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    scat(buf, ammo_opt ? "Z 6 VIDAS"
                       : "Z 4 VIDAS");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[6] = {"AJUDA",
        "ELES MERGULHAM",
        "NO MERGULHO VALE 2X",
        "OP M ATIRA",
        "COMANDANTE E BONUS",
        "ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 6, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ONDA ", level_no);
    pair(buf, " ABATES ", hits_no);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_level(void)
{
    int r, c, i;
    rows = 3 + diff_opt;
    cols = 6 + diff_opt;
    quota = 0;
    for (r = 0; r < MAXR; r++)
        for (c = 0; c < MAXC; c++) {
            i = r * MAXC + c;
            alien_diving[i] = 0;
            /* topo: comandante + escoltas */
            if (r < rows && c < cols
                && (r > 0
                    || (c >= flag_col() - 1
                        && c <= flag_col() + 1))) {
                alien_on[i] = 1;
                quota++;
            } else
                alien_on[i] = 0;
        }
    total_aliens = quota;
    form_x = (128 - (cols * 14 - 4)) / 2;
    form_y = 44;
    alien_dir = 1;
    alien_timer = 0;
    bomb_timer = 50;
    dive_timer = 140;
    bullet_on = 0;
    prev_bullet_on = 0;
    fire_cool = 0;
    reinf_left = 1;
    for (i = 0; i < MAXB; i++) {
        bomb_on[i] = 0;
        prev_bomb_on[i] = 0;
    }
    for (i = 0; i < MAXD; i++) {
        dive_on[i] = 0;
        prev_dive_on[i] = 0;
    }
    px = 59;
    face = 3;
    invuln = 30;
    field_full = 1;
    form_moved = 0;
    set_msg("ELES MERGULHAM");
    game_state = 2;
    prev_input = read_input();
    draw_field();
}

static void setup_game(void)
{
    score = 0;
    lives = ammo_opt ? 6 : 4;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    dives_launched = 0;
    dive_kills = 0;
    flag_kills = 0;
    reinforcements = 0;
    wave_kills = 0;
    next_extra = 2000;
    rng_state = 12345 + frame_no * 37;
    games++;
    setup_level();
}

static void game_over(void)
{
    game_state = 5;
    sync_score();
    draw_game_over();
}

static void add_score(int pts)
{
    score += (unsigned int)pts;
    if (score > hi_score)
        hi_score = score;
    if ((int)score >= next_extra) {
        lives++;
        next_extra += 2000;
        set_msg("VIDA EXTRA");
        sfx_fanfare();
    }
}

static void level_cleared(void)
{
    kills_no++;
    add_score(100 + 50 * level_no);
    set_msg("ONDA LIMPA");
    draw_field();
    sfx_fanfare();
    level_no++;
    wave_kills = 0;
    setup_level();
    draw_field();
}

static void lose_life(int reason)
{
    int i;
    deaths++;
    end_reason = reason;
    set_msg("CANHAO PERDIDO");
    draw_field();
    sfx_boom();
    lives--;
    if (lives <= 0) {
        game_over();
        return;
    }
    px = 59;
    bullet_on = 0;
    for (i = 0; i < MAXB; i++)
        bomb_on[i] = 0;
    for (i = 0; i < MAXD; i++) {
        if (dive_on[i]) {
            alien_diving[dive_idx[i]] = 0;
            dive_on[i] = 0;
        }
    }
    invuln = 50;
    field_full = 1;
    draw_field();
}

/* formacao balanca de lado a lado, sem
 * descer: quem ataca e o mergulho */
static void move_aliens(void)
{
    int c, r, i, min_c, max_c, left, right;
    alien_timer++;
    if (alien_timer < alien_period())
        return;
    alien_timer = 0;
    min_c = cols - 1;
    max_c = 0;
    for (r = 0; r < rows; r++)
        for (c = 0; c < cols; c++) {
            i = r * MAXC + c;
            if (alien_on[i] && !alien_diving[i]) {
                if (c < min_c) min_c = c;
                if (c > max_c) max_c = c;
            }
        }
    form_x += alien_dir;
    left = alien_ax(min_c);
    right = alien_ax(max_c) + 10;
    if (right > 124 || left < 4) {
        alien_dir = -alien_dir;
        form_x += alien_dir;
    }
    form_moved = 1;
}

static void launch_dive(void)
{
    int slot, i, r, c, pick, seen, max_divers;
    max_divers = 1 + diff_opt;
    if (level_no > 2 && max_divers < MAXD)
        max_divers++;
    if (divers_active() >= max_divers)
        return;
    slot = -1;
    for (i = 0; i < MAXD; i++)
        if (!dive_on[i] && slot < 0)
            slot = i;
    if (slot < 0)
        return;
    /* sorteia um membro da formacao;
     * comandante mergulha com escolta
     * quando ela ainda vive */
    pick = -1;
    seen = 0;
    for (r = 0; r < rows; r++)
        for (c = 0; c < cols; c++) {
            i = r * MAXC + c;
            if (alien_on[i] && !alien_diving[i]) {
                seen++;
                if (rnd(seen) == 0)
                    pick = i;
            }
        }
    if (pick < 0)
        return;
    dive_on[slot] = 1;
    dive_idx[slot] = pick;
    dive_x[slot] = alien_ax(pick % MAXC);
    dive_y[slot] = alien_ay(pick / MAXC);
    dive_vx[slot] =
        (px + 5 > dive_x[slot] + 5) ? 1 : -1;
    alien_diving[pick] = 1;
    dives_launched++;
    form_moved = 1;
    set_msg("MERGULHO");
}

/* reforcos: uma vez por onda, quando a
 * formacao fica rala, vagas vazias das
 * fileiras de baixo voltam a encher */
static void maybe_reinforce(void)
{
    int r, c, i, added;
    if (!reinf_left)
        return;
    if (quota > 6)
        return;
    added = 0;
    for (r = rows - 1; r >= 1 && added < 4; r--)
        for (c = 0; c < cols && added < 4; c++) {
            i = r * MAXC + c;
            if (!alien_on[i]) {
                alien_on[i] = 1;
                alien_diving[i] = 0;
                quota++;
                added++;
            }
        }
    if (added > 0) {
        reinf_left = 0;
        reinforcements++;
        total_aliens += added;
        form_moved = 1;
        set_msg("REFORCOS");
        sfx_flag();
    }
}

static void spawn_bomb(void)
{
    int i, slot, bx, by;
    slot = -1;
    for (i = 0; i < MAXB; i++)
        if (!bomb_on[i] && slot < 0)
            slot = i;
    if (slot < 0)
        return;
    /* bomba de quem mergulha; sem
     * mergulho, da fileira de baixo */
    bx = -20;
    by = -20;
    for (i = 0; i < MAXD; i++) {
        if (dive_on[i]) {
            bx = dive_x[i] + 4;
            by = dive_y[i] + 9;
        }
    }
    if (bx < 0) {
        int r, c, best_d, d;
        best_d = 9999;
        for (r = 0; r < rows; r++)
            for (c = 0; c < cols; c++) {
                i = r * MAXC + c;
                if (alien_on[i]
                    && !alien_diving[i]) {
                    d = iabs(alien_ax(c) + 5
                             - (px + 5));
                    d = d - r * 4;
                    if (d < best_d) {
                        best_d = d;
                        bx = alien_ax(c) + 4;
                        by = alien_ay(r) + 9;
                    }
                }
            }
    }
    if (bx < 0)
        return;
    bomb_on[slot] = 1;
    bomb_x[slot] = bx;
    bomb_y[slot] = by;
}

/* abate o alienigena i; diving=1 vale
 * o dobro, comandante vale bonus.
 * Passos simples de proposito: nada de
 * soma de comparacoes booleanas nem
 * elemento de array direto em expressao
 * (o sccz80 ja miscompilou isso). */
static void kill_alien(int i, int diving)
{
    int r, pts;
    r = i / MAXC;
    alien_on[i] = (unsigned char)0;
    alien_diving[i] = (unsigned char)0;
    quota = quota - 1;
    hits_no = hits_no + 1;
    wave_kills = wave_kills + 1;
    if (r == 0 && (i % MAXC) == flag_col()) {
        flag_kills++;
        pts = diving ? 200 : 60;
        set_msg("COMANDANTE CAIU");
    } else {
        pts = row_pts[r];
        if (diving)
            pts = pts * 2;
    }
    if (diving)
        dive_kills++;
    add_score(pts);
    sfx_flag();
    form_moved = 1;
}

static void play_frame(int input)
{
    int i, r, c, sp, period, max_bombs, bombs;
    prev_input = input;
    if (msg_timer > 0)
        msg_timer--;
    if (fire_cool > 0)
        fire_cool--;
    sp = spd_opt + 1;
    if (input & MOVE_LEFT) {
        px -= sp;
        face = 2;
    }
    if (input & MOVE_RIGHT) {
        px += sp;
        face = 3;
    }
    if (px < 2) px = 2;
    if (px > 116) px = 116;
    if ((input & MOVE_FIRE) && !bullet_on
        && fire_cool <= 0) {
        bullet_on = 1;
        bullet_x = px + 4;
        bullet_y = PL_Y - 6;
        fire_cool = 8;
        shots_no++;
        sfx_ok();
    }
    if (bullet_on) {
        bullet_y -= 5;
        if (bullet_y <= 32)
            bullet_on = 0;
    }
    move_aliens();
    /* mergulhos: curva para o canhao e
     * volta pelo topo a formacao */
    dive_timer--;
    if (dive_timer <= 0) {
        period = 200 - diff_opt * 45
            - (level_no - 1) * 12;
        if (period < 65) period = 65;
        dive_timer = period + rnd(40);
        launch_dive();
    }
    for (i = 0; i < MAXD; i++) {
        if (!dive_on[i])
            continue;
        dive_y[i] += 2 + diff_opt;
        if ((frame_no & 7) == 0) {
            if (dive_x[i] + 5 < px + 5)
                dive_vx[i] = 1;
            else if (dive_x[i] + 5 > px + 5)
                dive_vx[i] = -1;
        }
        dive_x[i] += dive_vx[i];
        if (dive_x[i] < 2) {
            dive_x[i] = 2;
            dive_vx[i] = 1;
        }
        if (dive_x[i] > 116) {
            dive_x[i] = 116;
            dive_vx[i] = -1;
        }
        if (dive_y[i] > 176) {
            /* volta pelo topo a vaga dele */
            alien_diving[dive_idx[i]] = 0;
            dive_on[i] = 0;
            form_moved = 1;
        }
    }
    maybe_reinforce();
    /* bombas */
    period = 155 - diff_opt * 35
        - (level_no - 1) * 8;
    if (period < 40) period = 40;
    max_bombs = 2 + diff_opt;
    if (level_no > 2 && max_bombs < MAXB)
        max_bombs++;
    bombs = 0;
    for (i = 0; i < MAXB; i++)
        if (bomb_on[i])
            bombs++;
    bomb_timer--;
    if (bomb_timer <= 0) {
        bomb_timer = period;
        if (bombs < max_bombs)
            spawn_bomb();
    }
    for (i = 0; i < MAXB; i++) {
        if (bomb_on[i]) {
            bomb_y[i] += diff_opt == 2 ? 3 : 2;
            if (bomb_y[i] > 172)
                bomb_on[i] = 0;
        }
    }
    /* tiro x mergulho / formacao */
    if (bullet_on) {
        for (i = 0; i < MAXD && bullet_on; i++) {
            if (dive_on[i]
                && bullet_x + 1 >= dive_x[i]
                && bullet_x <= dive_x[i] + 9
                && bullet_y + 4 >= dive_y[i]
                && bullet_y <= dive_y[i] + 7) {
                dive_on[i] = 0;
                bullet_on = 0;
                kill_alien(dive_idx[i], 1);
            }
        }
        for (r = 0; r < rows && bullet_on; r++) {
            for (c = 0; c < cols; c++) {
                i = r * MAXC + c;
                if (alien_on[i]
                    && !alien_diving[i]
                    && bullet_x + 1 >= alien_ax(c)
                    && bullet_x <= alien_ax(c) + 9
                    && bullet_y + 4 >= alien_ay(r)
                    && bullet_y <= alien_ay(r) + 7) {
                    bullet_on = 0;
                    kill_alien(i, 0);
                    break;
                }
            }
        }
        /* tiro x bomba: anulam-se */
        if (bullet_on) {
            for (i = 0; i < MAXB; i++) {
                if (bomb_on[i]
                    && iabs(bomb_x[i] - bullet_x) <= 2
                    && iabs(bomb_y[i] - bullet_y) <= 6) {
                    bomb_on[i] = 0;
                    bullet_on = 0;
                    add_score(5);
                    break;
                }
            }
        }
    }
    if (quota <= 0) {
        level_cleared();
        return;
    }
    if (invuln > 0)
        invuln--;
    /* mergulho x canhao */
    if (invuln <= 0) {
        for (i = 0; i < MAXD; i++) {
            if (dive_on[i]
                && dive_x[i] + 9 >= px
                && dive_x[i] <= px + 9
                && dive_y[i] + 7 >= PL_Y
                && dive_y[i] <= PL_Y + 9) {
                alien_diving[dive_idx[i]] = 0;
                dive_on[i] = 0;
                lose_life(2);
                return;
            }
        }
    }
    /* bomba x canhao */
    for (i = 0; i < MAXB; i++) {
        if (!bomb_on[i])
            continue;
        if (invuln <= 0
            && bomb_x[i] + 1 >= px
            && bomb_x[i] <= px + 9
            && bomb_y[i] + 4 >= PL_Y
            && bomb_y[i] <= PL_Y + 9) {
            bomb_on[i] = 0;
            lose_life(1);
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
    round_no = 11801;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 4;
    level_no = 1;
    diff_opt = 1;
    ammo_opt = 0;
    spd_opt = 1;
    px = 59;
    pfloor_no = 4;
    player_y = 158;
    face = 3;
    quota = 0;
    bullet_no = 0;
    invuln = 0;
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
                ammo_opt = ammo_opt ? 0 : 1;
                players_mode = ammo_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                spd_opt++;
                if (spd_opt > 3) spd_opt = 0;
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
                panel_line(5, "PAUSA", C_ACC);
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
