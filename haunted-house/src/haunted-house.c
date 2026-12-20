/*
 * HAUNTED HOUSE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * THE BLOOD OF DAWNWALKER, RPG de
 * acao em mundo aberto da Rebel
 * Wolves lancado em 2026 para
 * Windows, PlayStation 5 e Xbox
 * Series X/S (descricoes publicas:
 * Coen, amaldicoado pelo vampirismo,
 * tem 30 dias para salvar a familia
 * na Europa do seculo XIV) -- nao
 * ha edicao ZX81 dele. O substituto
 * e HAUNTED HOUSE, aventura com
 * edicao ZX81 confirmada em
 * descricoes publicas: o livro da
 * Usborne "Write Your Own Adventure
 * Programs for Your Microcomputer"
 * (Jenny Tyler e Les Howarth) traz
 * Haunted House como exemplo, com
 * versao ZX81 reduzida a 36 comodos.
 * Titulo e slug haunted-house
 * conferidos com grep -i contra as
 * pastas do repositorio (410
 * titulos) e contra o
 * CATALOGO-ZX81.md: ausentes dos
 * dois. Pasta reservada com mkdir
 * na sequencia 104, sem colidir com
 * as demais da sequencia.
 * Recriacao original: cenario,
 * desenho e codigo proprios, sem
 * ROM, codigo ou arte copiados.
 * Adaptacao declarada: a aventura
 * de texto vira exploracao em
 * grade da casa assombrada --
 * pegue os 6 objetos (vela, chave,
 * alho, estaca, cruz e moeda),
 * fuja dos fantasmas (spray com
 * M/Z ou fogo os bane, cargas
 * limitadas) e saia pela porta
 * antes do amanhecer (60 s/casa).
 * Teclado O/P/Q/A move (Q=cima,
 * A=baixo); joystick 1 move com
 * Y/1/I/Q (Q=baixo) e fogo spray.
 * Habilidade 0-6 com A e alcance
 * do spray 1/2 com 2 no titulo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 104, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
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
    static const unsigned char latch[13] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD};
    static const unsigned char mask[13] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10};
    static const char chars[13] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 13; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 13; i++)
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
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (!control_joystick_mode) {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
            input_fire_key = 1;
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

static void ay_noise(int period, int vol)
{
    ay_write(6, (unsigned char)(period & 0x1F));
    ay_write(10, (unsigned char)vol);
}

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
    ay_noise(16, 0);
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
    if (kind == 4)
        ay_noise(12, 8);
    beep(per[kind], 10, kind == 3 ? 6 : 3);
    if (kind == 4)
        ay_noise(16, 0);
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
/* ---------------- o jogo: HAUNTED HOUSE ----------------
 * Casa assombrada em grade 16x16:
 * pegue os 6 objetos (vela, chave,
 * alho, estaca, cruz e moeda),
 * fuja dos fantasmas (spray com
 * M/Z ou fogo os bane para longe,
 * cargas limitadas) e saia pela
 * porta antes do amanhecer. */
#if defined(SG6)
#define COL_BG     4
#define COL_WALL   2
#define COL_PLAYER 1
#define COL_GHOST  3
#define COL_OBJ    1
#define COL_DOOR   0
#define COL_MOON   1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_WALL   0
#define COL_PLAYER 0
#define COL_GHOST  0
#define COL_OBJ    0
#define COL_DOOR   0
#define COL_MOON   0
#else
/* CG6: casa azul-noite, paredes
 * vermelhas, jogador e objetos
 * amarelos, fantasmas verdes */
#define COL_BG     2
#define COL_WALL   3
#define COL_PLAYER 1
#define COL_GHOST  0
#define COL_OBJ    1
#define COL_DOOR   0
#define COL_MOON   1
#endif

#define MAXOPP 12
#define MAXPICK 8
#define NOBJ 6
#define NGHOST 6
#define GRID_W 16
#define GRID_H 16
#define CELL_W 8
#define CELL_H 9
#define PLAY_Y 32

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
int treasure_x[MAXPICK], treasure_y[MAXPICK];
unsigned char treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
unsigned char guard_state[MAXOPP];
unsigned char guard_speed[MAXOPP];
unsigned char maze_cells[32];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
/* estado interno da casa */
static const unsigned char wall_rows[32] = {
    0xFF,0xFF, 0x01,0x80, 0x6D,0xB6, 0x01,0x80,
    0xC9,0x93, 0x09,0x90, 0xBD,0xBD, 0x01,0x80,
    0x19,0x98, 0xC1,0x83, 0x0D,0x80, 0x61,0x86,
    0x09,0x90, 0xBD,0xBD, 0x01,0x80, 0xFF,0xFF
};
static const int obj_spots[NOBJ][2] = {
    {14,1},{1,1},{7,3},{14,7},{8,10},{12,14}
};
static const int ghost_spots[NGHOST][2] = {
    {14,3},{1,5},{14,10},{7,7},{14,14},{1,11}
};
static const char *const obj_names[NOBJ] = {
    "VELA!","CHAVE!","ALHO!","ESTACA!","CRUZ!","MOEDA!"
};
static int ghost_x[NGHOST], ghost_y[NGHOST];
static int prev_ghost_x[NGHOST], prev_ghost_y[NGHOST];
static int obj_x[NOBJ], obj_y[NOBJ];
static unsigned char obj_on[NOBJ];
static int n_ghosts, face_dx, face_dy;
static int prev_cell_x, prev_cell_y;
static int prev_fire, msg_timer, fire_cd;
static int header_key, bottom_key, tone_timer, noise_on;
static int shield_charge, shielding, flash_no, invuln_t;
static int move_cd, ghost_cd, time_frames;
static int quota_total, quota_left;
static int next_extra, fall_parity;
static int field_dirty;
static unsigned int rng_state;
static char msg_buf[24];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static int iabs(int v) { return v < 0 ? -v : v; }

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

static int is_wall(int x, int y)
{
    if (x < 0 || x >= GRID_W || y < 0 || y >= GRID_H)
        return 1;
    return (wall_rows[y * 2 + (x >> 3)] >> (x & 7)) & 1;
}

static int ghost_interval(void)
{
    int v = 14 - skill_mode - level_no;
    if (v < 7) v = 7;
    return v;
}

static void sync_score(void)
{
    int i, best, bd;
    if (score > hi_score)
        hi_score = score;
    round_no = 10400 + level_no;
    quota_left = quota_total - wave_kills;
    if (quota_left < 0) quota_left = 0;
    time_left = time_frames / 30;
    timer_no = time_left;
    lamp_left = shield_charge;
    phase_no = exit_open;
    invuln_no = invuln_t;
    quota_no = quota_total;
    treasure_left = quota_left;
    treasure_got = wave_kills;
    clues_no = players_mode;
    cell_x = cell_x;
    speed_no = ghost_interval();
    dist_no = 0;
    reveal_no = n_ghosts;
    enemy_no = n_ghosts;
    guard_no = n_ghosts;
    alien_no = n_ghosts;
    bomb_no = n_ghosts;
    bullet_no = shots_no;
    landed_no = deaths;
    facing_no = face_dx + face_dy * 2 + 2;
    player_x = cell_x * CELL_W;
    player_y = PLAY_Y + cell_y * CELL_H;
    for (i = 0; i < 32; i++)
        maze_cells[i] = wall_rows[i];
    for (i = 0; i < MAXOPP; i++) {
        if (i < n_ghosts) {
            guard_x[i] = ghost_x[i];
            guard_y[i] = ghost_y[i];
            guard_state[i] = 1;
            guard_speed[i] = (unsigned char)speed_no;
        } else {
            guard_x[i] = -20;
            guard_y[i] = -20;
            guard_state[i] = 0;
            guard_speed[i] = 1;
        }
    }
    for (i = 0; i < MAXPICK; i++) {
        if (i < NOBJ) {
            treasure_x[i] = obj_x[i];
            treasure_y[i] = obj_y[i];
            treasure_state[i] = obj_on[i];
        } else {
            treasure_x[i] = -20;
            treasure_y[i] = -20;
            treasure_state[i] = 0;
        }
    }
    target_x = exit_x;
    target_y = exit_y;
    best = -1;
    bd = 999;
    for (i = 0; i < NOBJ; i++) {
        if (obj_on[i]) {
            int d = iabs(obj_x[i] - cell_x)
                  + iabs(obj_y[i] - cell_y);
            if (d < bd) {
                bd = d;
                best = i;
            }
        }
    }
    if (best >= 0) {
        target_x = obj_x[best];
        target_y = obj_y[best];
        dist_no = bd;
    } else {
        dist_no = iabs(exit_x - cell_x)
                + iabs(exit_y - cell_y);
    }
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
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
    msg_timer = 45;
    msg_id++;
}

/* desenhos proprios: jogador com
 * vela, fantasma, objetos, porta */
static void draw_player_at(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = PLAY_Y + cy * CELL_H;
    if (invuln_t > 0 && (frame_no & 4))
        return;
    box_log(x + 3, y, 3, 2, COL_PLAYER);
    box_log(x + 2, y + 2, 4, 3, COL_PLAYER);
    box_log(x + 1, y + 5, 6, 3, COL_PLAYER);
    box_log(x + 6, y + 3, 2, 2, COL_OBJ);
}

static void draw_ghost_at(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = PLAY_Y + cy * CELL_H;
    box_log(x + 2, y, 4, 2, COL_GHOST);
    box_log(x + 1, y + 2, 6, 4, COL_GHOST);
    box_log(x + 1, y + 6, 2, 2, COL_GHOST);
    box_log(x + 4, y + 6, 2, 2, COL_GHOST);
    box_log(x + 2, y + 2, 1, 1, COL_BG);
    box_log(x + 5, y + 2, 1, 1, COL_BG);
}

static void draw_obj_at(int cx, int cy, int kind)
{
    int x = cx * CELL_W;
    int y = PLAY_Y + cy * CELL_H;
    if (kind == 0) {          /* vela */
        box_log(x + 3, y + 1, 2, 2, COL_OBJ);
        box_log(x + 3, y + 3, 2, 5, COL_OBJ);
    } else if (kind == 1) {   /* chave */
        box_log(x + 1, y + 2, 3, 3, COL_OBJ);
        box_log(x + 4, y + 3, 3, 1, COL_OBJ);
        box_log(x + 6, y + 4, 1, 2, COL_OBJ);
    } else if (kind == 2) {   /* alho */
        box_log(x + 3, y + 1, 2, 2, COL_OBJ);
        box_log(x + 2, y + 3, 4, 4, COL_OBJ);
    } else if (kind == 3) {   /* estaca */
        box_log(x + 3, y + 1, 2, 5, COL_OBJ);
        box_log(x + 3, y + 6, 1, 2, COL_OBJ);
    } else if (kind == 4) {   /* cruz */
        box_log(x + 3, y + 1, 2, 7, COL_OBJ);
        box_log(x + 1, y + 3, 6, 2, COL_OBJ);
    } else {                  /* moeda */
        box_log(x + 2, y + 2, 4, 4, COL_OBJ);
    }
}

static void draw_cell(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = PLAY_Y + cy * CELL_H;
    int i;
    if (is_wall(cx, cy)) {
        box_log(x, y, CELL_W, CELL_H, COL_WALL);
        box_log(x + 1, y + 1, 2, 2, COL_BG);
        return;
    }
    box_log(x, y, CELL_W, CELL_H, COL_BG);
    if (cx == exit_x && cy == exit_y) {
        box_log(x + 1, y, 6, CELL_H, COL_DOOR);
        if (exit_open)
            box_log(x + 3, y + 2, 2, 5, COL_OBJ);
        else
            box_log(x + 3, y + 3, 2, 2, COL_OBJ);
    }
    for (i = 0; i < NOBJ; i++)
        if (obj_on[i] && obj_x[i] == cx && obj_y[i] == cy)
            draw_obj_at(cx, cy, i);
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CASA ", level_no);
    pair(buf, " VIDAS ", lives);
    panel_line(1, buf, C_ACC);
}

static void draw_bottom(void)
{
    char buf[40];
    if (msg_timer > 0) {
        panel_line(11, msg_buf, C_ACC);
        return;
    }
    buf[0] = 0;
    pair(buf, "OBJ", wave_kills);
    pair(buf, "/6 SP", shield_charge);
    pair(buf, " T", time_left);
    panel_line(11, buf, C_TXT);
}

static void draw_field(void)
{
    int i, hk, bk, cx, cy;
    sync_score();
    hk = (int)score * 7 + lives * 131 + level_no * 4;
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
    if (field_dirty) {
        field_dirty = 0;
        for (cy = 0; cy < GRID_H; cy++)
            for (cx = 0; cx < GRID_W; cx++)
                draw_cell(cx, cy);
    } else {
        draw_cell(prev_cell_x, prev_cell_y);
        for (i = 0; i < n_ghosts; i++)
            draw_cell(prev_ghost_x[i], prev_ghost_y[i]);
        draw_cell(cell_x, cell_y);
        for (i = 0; i < n_ghosts; i++)
            draw_cell(ghost_x[i], ghost_y[i]);
    }
    if (flash_no > 0) {
        int fx = cell_x + face_dx;
        int fy = cell_y + face_dy;
        if (!is_wall(fx, fy))
            box_log(fx * CELL_W + 2,
                    PLAY_Y + fy * CELL_H + 2,
                    4, 4, COL_OBJ);
    }
    for (i = 0; i < n_ghosts; i++)
        draw_ghost_at(ghost_x[i], ghost_y[i]);
    draw_player_at(cell_x, cell_y);
    prev_cell_x = cell_x;
    prev_cell_y = cell_y;
    for (i = 0; i < n_ghosts; i++) {
        prev_ghost_x[i] = ghost_x[i];
        prev_ghost_y[i] = ghost_y[i];
    }
    bk = msg_id * 1000 + (msg_timer > 0 ? 500 : 0)
        + shield_charge * 30 + wave_kills * 7
        + time_left;
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 80, COL_BG);
    box_log(104, 6, 10, 10, COL_MOON);
    box_log(110, 6, 8, 8, COL_BG);
    for (i = 0; i < 6; i++)
        box_log(8 + i * 18, 8 + (i & 1) * 6, 2, 2,
                COL_MOON);
    /* telhado e paredes da casa */
    box_log(54, 18, 20, 4, COL_WALL);
    box_log(44, 22, 40, 4, COL_WALL);
    box_log(34, 26, 60, 4, COL_WALL);
    box_log(38, 30, 52, 48, COL_WALL);
    box_log(44, 36, 10, 12, COL_OBJ);
    box_log(74, 36, 10, 12, COL_OBJ);
    box_log(48, 38, 2, 8, COL_BG);
    box_log(78, 38, 2, 8, COL_BG);
    box_log(58, 54, 12, 24, COL_DOOR);
    box_log(63, 56, 2, 20, COL_OBJ);
    draw_ghost_at(2, 2);
    draw_ghost_at(13, 2);
    box_log(0, 78, 128, 3, COL_DOOR);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[6] = {
        "HAUNTED HOUSE", "ZX81 USBORNE",
        "CASA ASSOMBRADA", "PEGUE 6 OBJETOS",
        "FUJA FANTASMAS", "M COMECA"};
    shielding = 0;
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "HAB ", skill_mode);
    pair(buf, " SPRAY ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "O P Q A MOVE", "M OU Z SPRAY",
        "JOY MOVE E FOGO", "Q=BAIXO NO JOY",
        "PEGUE 6 OBJETOS", "SAIA PELA PORTA",
        "ANTES DO AMANHECER"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    shielding = 0;
    clear_screen();
    draw_scene_title();
    panel_line(5, end_reason == 2 ? "AMANHECEU!"
                                  : "FIM DA NOITE",
               C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CASA ", level_no);
    pair(buf, " OBJ ", treasure_got);
    panel_line(7, buf, C_TXT);
    panel_line(8, level_no >= 3 ? "CACADOR NOTURNO"
               : kills_no >= 10 ? "SPRAY CERTEIRO"
               : level_no >= 2 ? "SAIU DA CASA"
                                : "TREINE MAIS",
               C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames,
                     int noise)
{
    ay_tone(0, period, vol);
    if (noise) {
        ay_noise(10, 9);
        noise_on = 1;
    }
    tone_timer = frames;
}

static void init_positions(void)
{
    int i, off;
    off = (level_no - 1) % NOBJ;
    cell_x = 1;
    cell_y = 14;
    exit_x = 14;
    exit_y = 14;
    face_dx = 1;
    face_dy = 0;
    n_ghosts = 3 + level_no - 1;
    if (n_ghosts > NGHOST) n_ghosts = NGHOST;
    for (i = 0; i < NOBJ; i++) {
        int s = (i + off) % NOBJ;
        obj_x[i] = obj_spots[s][0];
        obj_y[i] = obj_spots[s][1];
        obj_on[i] = 1;
    }
    for (i = 0; i < NGHOST; i++) {
        ghost_x[i] = ghost_spots[i][0];
        ghost_y[i] = ghost_spots[i][1];
        prev_ghost_x[i] = ghost_x[i];
        prev_ghost_y[i] = ghost_y[i];
    }
    prev_cell_x = cell_x;
    prev_cell_y = cell_y;
}

static void start_level(void)
{
    wave_kills = 0;
    quota_total = NOBJ;
    quota_left = NOBJ;
    exit_open = 0;
    prev_fire = 0;
    fire_cd = 0;
    flash_no = 0;
    shielding = 0;
    invuln_t = 60;
    move_cd = 0;
    ghost_cd = 30;
    time_frames = 1800;
    fall_parity = 0;
    header_key = -999;
    bottom_key = -999;
    init_positions();
    field_dirty = 1;
    spawn_no++;
    clear_screen();
    sync_score();
    draw_field();
}

static void start_house(void)
{
    score = 0;
    level_no = 1;
    kills_no = 0;
    hits_no = 0;
    shots_no = 0;
    deaths = 0;
    cross_no = 0;
    spawn_no = 0;
    landed_no = 0;
    scroll_no = 0;
    end_reason = 0;
    tone_timer = 0;
    noise_on = 0;
    shield_charge = 6;
    next_extra = 2000;
    lives = 3;
    game_state = 2;
    start_level();
    set_msg("PEGUE OS OBJETOS");
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(104082 + frame_no * 97
                               + games * 7919);
    (void)rnd();
    cur_player = 0;
    start_house();
    sfx_flag();
}

static void game_over(void)
{
    shielding = 0;
    sync_score();
    game_state = 5;
    draw_game_over();
    sfx_bad();
}

static void add_score(int pts)
{
    score += pts;
    if ((int)score >= next_extra) {
        next_extra += 2000;
        if (lives < 5) {
            lives++;
            set_msg("VIDA EXTRA!");
        }
    }
}

static void lose_life(int reason)
{
    int i;
    lives--;
    deaths++;
    end_reason = reason;
    flash_no = 8;
    tone_set(420, 10, 5, 1);
    if (lives <= 0) {
        lives = 0;
        sync_score();
        game_over();
        return;
    }
    set_msg(reason == 2 ? "AMANHECEU!" : "FANTASMA!");
    cell_x = 1;
    cell_y = 14;
    face_dx = 1;
    face_dy = 0;
    invuln_t = 120;
    ghost_cd = 40;
    if (reason == 2)
        time_frames = 1800;
    for (i = 0; i < NGHOST; i++) {
        ghost_x[i] = ghost_spots[i][0];
        ghost_y[i] = ghost_spots[i][1];
    }
    field_dirty = 1;
}

static void level_clear(void)
{
    score += 200 + time_left * 2;
    cross_no++;
    level_no++;
    shield_charge += 2;
    if (shield_charge > 9) shield_charge = 9;
    set_msg("SAIU DA CASA!");
    tone_set(128, 10, 6, 0);
    start_level();
    set_msg("OUTRA CASA!");
    draw_field();
}

static void spray(void)
{
    int i, hit;
    shots_no++;
    fire_cd = 10;
    flash_no = 4;
    shielding = 1;
    if (shield_charge <= 0) {
        set_msg("SEM SPRAY!");
        tone_set(500, 8, 3, 0);
        return;
    }
    shield_charge--;
    hit = 0;
    for (i = 0; i < n_ghosts; i++) {
        int d = iabs(ghost_x[i] - cell_x)
              + iabs(ghost_y[i] - cell_y);
        if (d <= players_mode) {
            ghost_x[i] = ghost_spots[i][0];
            ghost_y[i] = ghost_spots[i][1];
            if (ghost_x[i] == cell_x
                && ghost_y[i] == cell_y)
                ghost_x[i] = 14;
            hits_no++;
            kills_no++;
            hit = 1;
            add_score(50);
        }
    }
    if (hit) {
        set_msg("BANIDO!");
        tone_set(140, 10, 3, 1);
        field_dirty = 1;
    } else {
        tone_set(220, 7, 2, 0);
    }
}

static void move_ghosts(void)
{
    int i, dir, best_d, bx, by, d;
    static const int dxs[4] = {1,-1,0,0};
    static const int dys[4] = {0,0,1,-1};
    for (i = 0; i < n_ghosts; i++) {
        bx = ghost_x[i];
        by = ghost_y[i];
        best_d = 999;
        /* de vez em quando vagueia */
        if ((rnd() % 6U) == 0) {
            dir = (int)(rnd() % 4U);
            if (!is_wall(ghost_x[i] + dxs[dir],
                         ghost_y[i] + dys[dir])) {
                ghost_x[i] += dxs[dir];
                ghost_y[i] += dys[dir];
            }
            continue;
        }
        for (dir = 0; dir < 4; dir++) {
            int nx = ghost_x[i] + dxs[dir];
            int ny = ghost_y[i] + dys[dir];
            if (is_wall(nx, ny)) continue;
            d = iabs(nx - cell_x) + iabs(ny - cell_y);
            if (d < best_d) {
                best_d = d;
                bx = nx;
                by = ny;
            }
        }
        ghost_x[i] = bx;
        ghost_y[i] = by;
    }
}

static void play_frame(int input)
{
    int left, right, up, down, fire, i;
    left = right = up = down = fire = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) left = 1;
        if (input & MOVE_RIGHT) right = 1;
        if (input & MOVE_UP) up = 1;       /* I=cima */
        if (input & MOVE_DOWN) down = 1;   /* Q=baixo */
        if (input & MOVE_FIRE) fire = 1;
    } else {
        if (held_o) left = 1;
        if (held_p) right = 1;
        if (input & MOVE_DOWN) up = 1;     /* Q=cima */
        if (held_a) down = 1;              /* A=baixo */
        if (held_m) fire = 1;
        if (held_z) fire = 1;
    }
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            if (noise_on) {
                ay_noise(16, 0);
                noise_on = 0;
            }
        }
    }
    if (msg_timer > 0) msg_timer--;
    if (flash_no > 0) flash_no--;
    if (invuln_t > 0) invuln_t--;
    if (fire_cd > 0) fire_cd--;
    if (move_cd > 0) move_cd--;
    scroll_no++;
    shielding = flash_no > 0 ? 1 : 0;
    time_frames--;
    if (time_frames <= 0) {
        lose_life(2);
        if (game_state != 2) return;
        draw_field();
        return;
    }
    /* movimento em grade, 1 celula
     * a cada 4 quadros */
    if (move_cd == 0) {
        int dx = 0, dy = 0;
        if (left) dx = -1;
        else if (right) dx = 1;
        else if (up) dy = -1;
        else if (down) dy = 1;
        if (dx != 0 || dy != 0) {
            face_dx = dx;
            face_dy = dy;
            if (!is_wall(cell_x + dx, cell_y + dy)) {
                cell_x += dx;
                cell_y += dy;
                move_cd = 3;
            } else {
                move_cd = 2;
            }
        }
    }
    if (fire && !prev_fire && fire_cd == 0)
        spray();
    prev_fire = fire;
    /* objetos e porta */
    for (i = 0; i < NOBJ; i++) {
        if (obj_on[i] && obj_x[i] == cell_x
            && obj_y[i] == cell_y) {
            obj_on[i] = 0;
            wave_kills++;
            add_score(100);
            if (shield_charge < 9) shield_charge++;
            set_msg(obj_names[i]);
            tone_set(170, 10, 3, 0);
            field_dirty = 1;
            if (wave_kills >= NOBJ) {
                exit_open = 1;
                set_msg("SAIDA ABERTA!");
            }
        }
    }
    if (exit_open && cell_x == exit_x
        && cell_y == exit_y) {
        level_clear();
        return;
    }
    /* fantasmas perseguem */
    ghost_cd--;
    if (ghost_cd <= 0) {
        ghost_cd = ghost_interval();
        move_ghosts();
    }
    for (i = 0; i < n_ghosts; i++) {
        if (ghost_x[i] == cell_x
            && ghost_y[i] == cell_y
            && invuln_t == 0) {
            lose_life(1);
            if (game_state != 2) return;
            break;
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
    int i;
    round_no = 10401;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 2;          /* alcance do spray */
    cur_player = 0;
    lives = 3;
    level_no = 1;
    shield_charge = 6;
    shielding = 0;

    cell_x = 1;
    cell_y = 14;
    exit_x = 14;
    exit_y = 14;
    level_no = 1;
    init_positions();
    phase_no = 0;
    quota_total = 6;
    quota_left = 6;
    time_frames = 1800;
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
        if (game_state != 2 || (frame_no & 3) == 0)
            poll_input();
        else
            ev_char = 0;
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 6) skill_mode = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
