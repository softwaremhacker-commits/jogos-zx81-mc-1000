/*
 * SETS ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * FREECELL, mas nao se confirmou
 * edicao ZX81 distinta: a Sinclair
 * Library so lista Free Cell (1998,
 * Free Group, Spectrum 128K) e
 * Freecell (2008, YRS, Spectrum 48K);
 * uma mencao de 2008 a um Freecell
 * 1K de Dr Beep num forum nao diz a
 * plataforma, e o Solitaire ja
 * convertido e a paciencia Klondike.
 * grep -i freecell no CATALOGO e no
 * repo: ausente. Entrou SETS, edicao
 * ZX81 confirmada: pagina do autor
 * Jonathan Cauldwell no itch.io,
 * "fast, frantic card game for the
 * 16K ZX81", com a descricao da
 * mecanica (trio central, 4 conjuntos
 * de 3 colunas, linhas de 3 iguais na
 * horizontal/diagonal, pontos e
 * tempo). Slug sets conferido contra
 * o CATALOGO-ZX81.md e o repo/:
 * ausente dos dois. Pasta freecell
 * renomeada para sets, sem tocar nas
 * pastas paralelas.
 * Recriacao original a partir da
 * descricao publica, sem ROM, codigo
 * ou arte copiados. Adaptacoes
 * declaradas no bloco do jogo.
 * Textos pt-BR sem acentos.
 * Opcoes: A FACIL/NORMAL/DIFICIL
 * (3/4/5 simbolos), Z tempo 60/90,
 * 2 velocidade 1-4.
 * Teclado A/Z/O/P manda o trio
 * cima/baixo/esquerda/direita;
 * joystick 1 nas direcoes, Q e o
 * baixo do joystick 1.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 120, conjunto ZX 81 - MC 1000.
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
/* ---------------- o jogo: SETS ----------------
 * Descricao publica (itch.io do autor):
 * tres simbolos aparecem no centro em
 * coluna vertical e o jogador os move
 * para um de 4 conjuntos de 3 colunas
 * com cima/baixo/esquerda/direita;
 * formar linhas de 3 simbolos iguais
 * na horizontal ou diagonal marca
 * pontos e ganha tempo; decisoes
 * rapidas duram mais. Adaptacoes
 * declaradas: o trio entra na coluna
 * mais baixa do conjunto escolhido
 * (empate: a primeira), cada coluna
 * guarda ate 6 simbolos, linhas
 * limpam e as colunas descem (cadeias
 * valem), conjunto sem coluna com 3
 * vagas recusa o trio, fim por tempo
 * ou por todos os conjuntos cheios,
 * simbolos/tempo/velocidade nas
 * opcoes e valores sao desta
 * conversao. */
#if defined(SG6)
#define COL_BG     4
#define COL_FRAME  2
#define COL_EMPTY  4
#elif defined(MONO)
#define COL_BG     1
#define COL_FRAME  0
#define COL_EMPTY  1
#else
#define COL_BG     2
#define COL_FRAME  0
#define COL_EMPTY  2
#endif

/* grupos: 0 cima, 1 baixo, 2 esquerda,
 * 3 direita. celula [grupo][col][linha]
 * linha 0 = fundo. -1 = vazia. */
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
int trio_sym[3];
int cell_sym[72];
int col_h[12];
int last_group, lines_no, placed_no, rejected_no;
int avail_no, filled_no, chain_no, nsym_no;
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
static int diff_opt, ammo_opt, spd_opt;
static int rng_state, prev_input, field_full;
static int msg_timer, drain_timer, dirty_group;
static int trio_dirty, hud_dirty;
static char msg_buf[20];
static char last_lines[5][20];
static int lines_valid;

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
    hud_dirty = 1;
}

/* geometria dos conjuntos */
static void group_geom(int g, int *gx, int *gy,
                       int *cw, int *ch)
{
    if (g == 0) { *gx = 46; *gy = 32; *cw = 12; *ch = 8; }
    else if (g == 1) { *gx = 46; *gy = 124; *cw = 12; *ch = 8; }
    else if (g == 2) { *gx = 2; *gy = 60; *cw = 10; *ch = 12; }
    else { *gx = 96; *gy = 60; *cw = 10; *ch = 12; }
}

static unsigned char sym_color(int s)
{
#if defined(SG6)
    static const unsigned char t[5] = {0, 1, 2, 3, 1};
    return t[s];
#elif defined(MONO)
    (void)s;
    return 0;
#else
    static const unsigned char t[5] = {1, 3, 1, 3, 0};
    return t[s];
#endif
}

/* simbolo desenhado so com retangulos:
 * 0 circulo, 1 quadrado, 2 triangulo,
 * 3 cruz, 4 losango */
static void draw_sym(int x, int y, int w, int h, int s)
{
    unsigned char c;
    int mx, my;
    c = sym_color(s);
    mx = x + w / 2;
    my = y + h / 2;
    if (s == 0) {
        box_log(mx - 2, y + 1, 4, h - 2, c);
        box_log(x + 1, my - 1, w - 2, 2, c);
    } else if (s == 1) {
        box_log(x + 1, y + 1, w - 2, 2, c);
        box_log(x + 1, y + h - 3, w - 2, 2, c);
        box_log(x + 1, y + 1, 2, h - 2, c);
        box_log(x + w - 3, y + 1, 2, h - 2, c);
    } else if (s == 2) {
        box_log(mx - 1, y + 1, 2, 2, c);
        box_log(mx - 3, my - 1, 6, 2, c);
        box_log(x + 1, y + h - 3, w - 2, 2, c);
    } else if (s == 3) {
        box_log(mx - 1, y + 1, 2, h - 2, c);
        box_log(x + 1, my - 1, w - 2, 2, c);
    } else {
        box_log(mx - 1, y + 1, 2, 2, c);
        box_log(mx - 3, my - 1, 6, 2, c);
        box_log(mx - 1, y + h - 3, 2, 2, c);
    }
}

static void draw_cell(int x, int y, int w, int h, int s)
{
#ifdef SG6
    /* em blocos a moldura fina encheria a
     * celula: fundo do conjunto, miolo
     * preto e simbolo colorido */
    box_log(x, y, w, h, COL_FRAME);
    box_log(x + 2, y + 2, w - 4, h - 4, COL_EMPTY);
    if (s >= 0)
        draw_sym(x, y, w, h, s);
    return;
#endif
    box_log(x, y, w, h, COL_EMPTY);
    box_log(x, y, w, 1, COL_FRAME);
    box_log(x, y + h - 1, w, 1, COL_FRAME);
    box_log(x, y, 1, h, COL_FRAME);
    box_log(x + w - 1, y, 1, h, COL_FRAME);
    if (s >= 0)
        draw_sym(x, y, w, h, s);
}

static void draw_group(int g)
{
    int gx, gy, cw, ch, col, row, s;
    group_geom(g, &gx, &gy, &cw, &ch);
    for (col = 0; col < 3; col++)
        for (row = 0; row < 6; row++) {
            s = cell_sym[g * 18 + col * 6 + row];
            draw_cell(gx + col * cw,
                      gy + (5 - row) * ch, cw, ch, s);
        }
}

static void draw_trio(void)
{
    int i;
    box_log(52, 80, 24, 44, COL_BG);
    for (i = 0; i < 3; i++)
        draw_cell(58, 84 + i * 12, 12, 12,
                  trio_sym[i]);
}

static void sync_score(void)
{
    int i, filled, avail, g, col, best;
    if (score > hi_score)
        hi_score = score;
    round_no = 12000 + level_no;
    player_x = 64;
    player_y = 85;
    target_x = trio_sym[0];
    target_y = trio_sym[1];
    treasure_x[0] = trio_sym[2];
    treasure_y[0] = nsym_no;
    treasure_state[0] = 1;
    treasure_got = lines_no;
    treasure_left = avail_no;
    exit_x = last_group;
    exit_y = placed_no;
    exit_open = avail_no;
    quota_no = nsym_no;
    enemy_no = filled_no;
    alien_no = lines_no;
    guard_no = last_group;
    clues_no = chain_no;
    cross_no = rejected_no;
    cell_x = last_group;
    cell_y = placed_no;
    bullet_no = rejected_no;
    bomb_no = filled_no;
    trapped_no = avail_no;
    holes_no = lines_no;
    digs_no = placed_no;
    bonks_no = rejected_no;
    bottle_no = chain_no;
    spawn_no = kills_no;
    timer_no = time_left;
    lamp_left = spd_opt + 1;
    speed_no = spd_opt + 1;
    phase_no = last_group;
    facing_no = last_group;
    ball_dx = trio_sym[0];
    ball_dy = trio_sym[2];
    dist_no = time_left;
    invuln_no = 0;
    landed_no = filled_no;
    pfloor_no = 4;
    filled = 0;
    for (i = 0; i < 12; i++)
        filled += col_h[i];
    filled_no = filled;
    avail = 0;
    for (g = 0; g < 4; g++) {
        best = 6;
        for (col = 0; col < 3; col++)
            if (col_h[g * 3 + col] < best)
                best = col_h[g * 3 + col];
        if (best <= 3)
            avail++;
    }
    avail_no = avail;
    for (i = 0; i < 8; i++) {
        guard_x[i] = i;
        guard_y[i] = col_h[i];
        guard_state[i] = 1;
    }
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
    if (!hud_dirty && lines_valid)
        return;
    hud_dirty = 0;
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " T", time_left);
    pair(buf, " L", lines_no);
    draw_line_cached(0, 0, buf, C_TXT);
    if (msg_timer > 0 && msg_buf[0])
        draw_line_cached(1, 1, msg_buf, C_ACC);
    else {
        buf[0] = 0;
        pair(buf, "REC", (int)hi_score);
        pair(buf, " N", level_no);
        draw_line_cached(1, 1, buf, C_ACC);
    }
    lines_valid = 1;
    /* barra de tempo no rodape */
    box_log(4, 178, 120, 6, COL_EMPTY);
    if (time_left > 0) {
        int w;
        w = time_left;
        if (w > 120) w = 120;
        box_log(4, 178, w, 6, C_ACC);
    }
}

static void draw_field_full(void)
{
    int g;
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    for (g = 0; g < 4; g++)
        draw_group(g);
    draw_trio();
    lines_valid = 0;
    field_full = 0;
    dirty_group = -1;
    trio_dirty = 0;
    hud_dirty = 1;
    draw_hud();
    sync_score();
}

static void draw_field(void)
{
    if (field_full) {
        draw_field_full();
        return;
    }
    /* incremental: so o conjunto mexido,
     * o trio novo e o placar */
    if (dirty_group >= 0) {
        draw_group(dirty_group);
        dirty_group = -1;
    }
    if (trio_dirty) {
        draw_trio();
        trio_dirty = 0;
    }
    draw_hud();
    sync_score();
}

static void draw_scene_title(void)
{
    int i, g;
    box_log(0, 0, 128, 80, COL_BG);
    for (i = 0; i < 3; i++)
        draw_cell(58, 6 + i * 16, 12, 14, i);
    for (g = 0; g < 4; g++) {
        int gx, gy;
        gx = 8 + g * 30;
        gy = 58;
        draw_cell(gx, gy, 10, 12, g % 5);
        draw_cell(gx + 10, gy, 10, 12, g % 5);
        draw_cell(gx + 20, gy, 10, 12, g % 5);
    }
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "SETS", "ZX81 16K",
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
    scat(buf, ammo_opt ? "Z TEMPO 90"
                       : "Z TEMPO 60");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[7] = {"AJUDA",
        "TRIO NO CENTRO",
        "MANDE P/ UM CONJUNTO",
        "3 IGUAIS EM LINHA",
        "HORIZONTAL OU DIAGONAL",
        "LINHA DA PONTOS E TEMPO",
        "ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 7, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, end_reason == 2 ?
               "CONJUNTOS CHEIOS" : "TEMPO ESGOTADO",
               C_ACC);
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "LINHAS ", lines_no);
    pair(buf, " TRIOS ", placed_no);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void new_trio(void)
{
    int i;
    for (i = 0; i < 3; i++)
        trio_sym[i] = rnd(nsym_no);
    trio_dirty = 1;
}

static void setup_game(void)
{
    int i;
    score = 0;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    lives = 1;
    lines_no = 0;
    placed_no = 0;
    rejected_no = 0;
    chain_no = 0;
    last_group = -1;
    nsym_no = 3 + diff_opt;
    time_left = ammo_opt ? 90 : 60;
    drain_timer = 0;
    for (i = 0; i < 72; i++)
        cell_sym[i] = -1;
    for (i = 0; i < 12; i++)
        col_h[i] = 0;
    rng_state = 12345 + frame_no * 37;
    games++;
    new_trio();
    field_full = 1;
    set_msg("MANDE O TRIO");
    game_state = 2;
    prev_input = read_input();
    draw_field();
}

static void game_over(int reason)
{
    end_reason = reason;
    deaths++;
    lives = 0;
    game_state = 5;
    sync_score();
    draw_game_over();
}

/* marca linhas de 3 iguais no conjunto
 * e limpa; devolve quantas linhas.
 * Passos simples: nada de soma de
 * comparacoes booleanas. */
static int clear_lines(int g)
{
    int mark[18];
    int col, row, i, found, s, a, b, c;
    for (i = 0; i < 18; i++)
        mark[i] = 0;
    found = 0;
    for (row = 0; row < 6; row++) {
        s = cell_sym[g * 18 + row];
        if (s < 0) continue;
        a = cell_sym[g * 18 + 6 + row];
        b = cell_sym[g * 18 + 12 + row];
        if (a == s && b == s) {
            mark[row] = 1;
            mark[6 + row] = 1;
            mark[12 + row] = 1;
            found++;
        }
    }
    for (row = 0; row < 4; row++) {
        s = cell_sym[g * 18 + row];
        if (s >= 0) {
            a = cell_sym[g * 18 + 6 + row + 1];
            b = cell_sym[g * 18 + 12 + row + 2];
            if (a == s && b == s) {
                mark[row] = 1;
                mark[6 + row + 1] = 1;
                mark[12 + row + 2] = 1;
                found++;
            }
        }
        s = cell_sym[g * 18 + row + 2];
        if (s >= 0) {
            a = cell_sym[g * 18 + 6 + row + 1];
            b = cell_sym[g * 18 + 12 + row];
            if (a == s && b == s) {
                mark[row + 2] = 1;
                mark[6 + row + 1] = 1;
                mark[12 + row] = 1;
                found++;
            }
        }
    }
    if (!found)
        return 0;
    for (col = 0; col < 3; col++) {
        int w;
        w = 0;
        for (row = 0; row < 6; row++) {
            c = cell_sym[g * 18 + col * 6 + row];
            if (c >= 0 && !mark[col * 6 + row]) {
                cell_sym[g * 18 + col * 6 + w] = c;
                w++;
            }
        }
        for (row = w; row < 6; row++)
            cell_sym[g * 18 + col * 6 + row] = -1;
        col_h[g * 3 + col] = w;
    }
    return found;
}

static void place_trio(int g)
{
    int col, best, bc, i, n, chain;
    bc = 0;
    best = col_h[g * 3];
    for (col = 1; col < 3; col++)
        if (col_h[g * 3 + col] < best) {
            best = col_h[g * 3 + col];
            bc = col;
        }
    if (best > 3) {
        rejected_no++;
        set_msg("CONJUNTO CHEIO");
        sfx_bad();
        dirty_group = g;
        draw_field();
        return;
    }
    /* trio desce como coluna: o de baixo
     * do trio fica no fundo da pilha */
    cell_sym[g * 18 + bc * 6 + best] = trio_sym[2];
    cell_sym[g * 18 + bc * 6 + best + 1] = trio_sym[1];
    cell_sym[g * 18 + bc * 6 + best + 2] = trio_sym[0];
    col_h[g * 3 + bc] = best + 3;
    placed_no++;
    shots_no++;
    last_group = g;
    chain = 0;
    for (;;) {
        n = clear_lines(g);
        if (!n)
            break;
        chain++;
        lines_no += n;
        hits_no += n;
        score += (unsigned int)(100 * n * chain);
        time_left += 5 * n;
        if (time_left > 120)
            time_left = 120;
    }
    if (chain > chain_no)
        chain_no = chain;
    if (chain > 0) {
        set_msg(chain > 1 ? "CADEIA" : "LINHA 100");
        sfx_flag();
        if (lines_no >= level_no * 10) {
            level_no++;
            set_msg("NIVEL NOVO");
        }
    } else {
        set_msg("TRIO POSTO");
        sfx_ok();
    }
    dirty_group = g;
    hud_dirty = 1;
    new_trio();
    sync_score();
    if (avail_no <= 0) {
        draw_field();
        game_over(2);
        return;
    }
    draw_field();
    (void)i;
}

static void play_frame(int input)
{
    int edge, period;
    edge = input & ~prev_input;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            hud_dirty = 1;
    }
    /* tempo: drena conforme velocidade e
     * nivel; linha devolve tempo */
    period = 34 - spd_opt * 6 - (level_no - 1) * 2;
    if (period < 10) period = 10;
    drain_timer++;
    if (drain_timer >= period) {
        drain_timer = 0;
        time_left--;
        hud_dirty = 1;
        if (time_left <= 0) {
            time_left = 0;
            draw_field();
            game_over(1);
            return;
        }
    }
    if (control_joystick_mode) {
        if (edge & MOVE_UP) place_trio(0);
        else if (edge & MOVE_DOWN) place_trio(1);
        else if (edge & MOVE_LEFT) place_trio(2);
        else if (edge & MOVE_RIGHT) place_trio(3);
        else
            draw_field();
    } else {
        /* teclado: A cima, Z baixo, O
         * esquerda, P direita (Q e o baixo
         * do joystick 1, nao usado aqui) */
        if (ev_char == 'A') place_trio(0);
        else if (ev_char == 'Z') place_trio(1);
        else if (ev_char == 'O') place_trio(2);
        else if (ev_char == 'P') place_trio(3);
        else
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
    round_no = 12001;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 1;
    level_no = 1;
    diff_opt = 1;
    ammo_opt = 0;
    spd_opt = 1;
    pfloor_no = 4;
    player_y = 85;
    bullet_no = 0;
    nsym_no = 4;
    time_left = 60;
    last_group = -1;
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
