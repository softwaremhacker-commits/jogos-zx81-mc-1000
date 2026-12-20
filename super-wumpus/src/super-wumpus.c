/*
 * SUPER WUMPUS ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * PERFECT DARK (reboot), shooter
 * da The Initiative/Crystal
 * Dynamics para Windows e Xbox
 * Series X/S, cancelado em julho
 * de 2025 nas descricoes publicas
 * -- nao ha edicao ZX81 dele. O
 * substituto e SUPER WUMPUS,
 * classico com edicao ZX81
 * confirmada em descricoes
 * publicas: Silversoft, 1981,
 * ZX81 16K, aventura de texto com
 * visao das salas vizinhas e
 * parametros ajustaveis (comida,
 * flechas e desenho da caverna)
 * antes de cacar o Wumpus.
 * Titulo e slug super-wumpus
 * conferidos com grep -i contra
 * as pastas do repositorio e
 * contra o CATALOGO-ZX81.md:
 * ausentes dos dois (so consta
 * Wumpus Adventure, ja convertido,
 * jogo distinto da Carnell).
 * Pasta reservada com mkdir na
 * sequencia 106, sem colidir com
 * as demais. Recriacao original
 * a partir da descricao publica
 * da mecanica, sem ROM, codigo
 * ou arte copiados: caverna em
 * grade, salas visitadas e
 * vizinhas a vista, avisos de
 * cheiro/brisa/morcegos, pocos,
 * morcegos que teleportam, comida
 * que acaba e flecha em linha
 * reta de ate 3 salas; errar
 * acorda o Wumpus, que se move.
 * Parametros no titulo: A flechas
 * 3/5/8, Z comida 40/80/140,
 * 2 desenho NOVATO/ALEATORIO/PRO.
 * Teclado O/P esquerda/direita,
 * I sobe, Q desce, M mira/atira;
 * joystick 1 direcoes e fogo,
 * Q=baixo do joystick 1.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 106, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick.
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
/* ---------------- o jogo: SUPER WUMPUS ----------------
 * Caverna 10x7, salas visitadas e
 * vizinhas a vista. Avisos nas
 * salas ao lado: cheiro (Wumpus),
 * brisa (poco), morcegos. Poco
 * mata, morcego teleporta, comida
 * acaba a cada passo. M/fogo mira
 * e a direcao atira ate 3 salas;
 * errar acorda o Wumpus, que se
 * move. Parametros no titulo. */
#if defined(SG6)
#define COL_BG     4
#define COL_FLOOR  2
#define COL_WALL   0
#define COL_PLAYER 1
#define COL_WUMPUS 3
#define COL_PIT    4
#define COL_BAT    3
#define COL_DOT    1
#define COL_ARROW  1
#elif defined(MONO)
#define COL_BG     1
#define COL_FLOOR  1
#define COL_WALL   0
#define COL_PLAYER 0
#define COL_WUMPUS 0
#define COL_PIT    0
#define COL_BAT    0
#define COL_DOT    0
#define COL_ARROW  0
#else
#define COL_BG     2
#define COL_FLOOR  0
#define COL_WALL   2
#define COL_PLAYER 1
#define COL_WUMPUS 3
#define COL_PIT    2
#define COL_BAT    3
#define COL_DOT    1
#define COL_ARROW  1
#endif

#define GW 10
#define GH 7
#define MAXPIT 4
#define MAXBAT 3
#define DIR_R 0
#define DIR_D 1
#define DIR_L 2
#define DIR_U 3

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
int treasure_x[8], treasure_y[8];
unsigned char treasure_state[8];
int guard_x[12], guard_y[12];
unsigned char guard_state[12];
unsigned char guard_speed[12];
unsigned char maze_cells[32];
unsigned char defl_cells[64];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;

static const int dir_dx[4] = {1, 0, -1, 0};
static const int dir_dy[4] = {0, 1, 0, -1};
static const int arrows_tab[3] = {3, 5, 8};
static const int food_tab[3] = {40, 80, 140};
static const char *const layout_tab[3] = {
    "NOVATO", "ALEATORIO", "PRO"
};

static int arrows_opt, food_opt, layout_opt;
static int arrows_left, food_left, aim_mode;
static int wumpus_x, wumpus_y, wumpus_dead;
static int pit_x[MAXPIT], pit_y[MAXPIT], n_pit;
static int bat_x[MAXBAT], bat_y[MAXBAT], n_bat;
static unsigned char visited[GW * GH];
static int moves_no, prev_input, reveal_all;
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

static int inside(int x, int y)
{
    if (x < 0 || x >= GW) return 0;
    if (y < 0 || y >= GH) return 0;
    return 1;
}

static int is_pit(int x, int y)
{
    int i;
    for (i = 0; i < n_pit; i++)
        if (pit_x[i] == x && pit_y[i] == y)
            return 1;
    return 0;
}

static int is_bat(int x, int y)
{
    int i;
    for (i = 0; i < n_bat; i++)
        if (bat_x[i] == x && bat_y[i] == y)
            return 1;
    return 0;
}

static int occupied(int x, int y)
{
    if (x == cell_x && y == cell_y) return 1;
    if (x == wumpus_x && y == wumpus_y) return 1;
    if (is_pit(x, y)) return 1;
    if (is_bat(x, y)) return 1;
    return 0;
}

/* sorteia sala longe do cacador e
 * livre; ordem e rng fixos para o
 * smoke replicar sem pokes */
static void place_free(int *ox, int *oy)
{
    int x, y, guard = 0;
    for (;;) {
        x = (int)(rnd() % GW);
        y = (int)(rnd() % GH);
        guard++;
        if (guard > 400) break;
        if (iabs(x - cell_x) + iabs(y - cell_y) <= 2)
            continue;
        if (occupied(x, y)) continue;
        break;
    }
    *ox = x;
    *oy = y;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    round_no = 10600 + level_no;
    player_x = cell_x;
    player_y = cell_y;
    target_x = wumpus_x;
    target_y = wumpus_y;
    exit_x = wumpus_x;
    exit_y = wumpus_y;
    dist_no = iabs(wumpus_x - cell_x)
            + iabs(wumpus_y - cell_y);
    time_left = food_left;
    timer_no = food_left;
    lamp_left = arrows_left;
    bullet_no = arrows_left;
    quota_no = n_pit;
    enemy_no = n_bat;
    guard_no = n_pit + n_bat;
    alien_no = n_bat;
    bomb_no = n_pit;
    treasure_left = wumpus_dead ? 0 : 1;
    treasure_got = kills_no;
    clues_no = layout_opt;
    speed_no = arrows_opt;
    reveal_no = reveal_all;
    phase_no = aim_mode;
    exit_open = wumpus_dead;
    landed_no = deaths;
    facing_no = aim_mode;
    ball_dx = 0;
    ball_dy = 0;
    for (i = 0; i < 8; i++) {
        treasure_x[i] = -20;
        treasure_y[i] = -20;
        treasure_state[i] = 0;
    }
    treasure_x[0] = wumpus_x;
    treasure_y[0] = wumpus_y;
    treasure_state[0] = wumpus_dead ? 0 : 1;
    for (i = 0; i < 12; i++) {
        guard_x[i] = -20;
        guard_y[i] = -20;
        guard_state[i] = 0;
        guard_speed[i] = 1;
    }
    for (i = 0; i < n_pit; i++) {
        guard_x[i] = pit_x[i];
        guard_y[i] = pit_y[i];
        guard_state[i] = 1;
    }
    for (i = 0; i < n_bat; i++) {
        guard_x[n_pit + i] = bat_x[i];
        guard_y[n_pit + i] = bat_y[i];
        guard_state[n_pit + i] = 2;
    }
    for (i = 0; i < 32; i++) {
        maze_cells[i] = 0;
        defl_cells[i] = 0;
        defl_cells[i + 32] = 0;
    }
    for (i = 0; i < GW * GH; i++)
        if (visited[i])
            maze_cells[i >> 3] |=
                (unsigned char)(1 << (i & 7));
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

/* avisos das salas vizinhas */
static int warn_wumpus(void)
{
    return iabs(wumpus_x - cell_x)
         + iabs(wumpus_y - cell_y) == 1;
}

static int warn_pit(void)
{
    int i;
    for (i = 0; i < n_pit; i++)
        if (iabs(pit_x[i] - cell_x)
            + iabs(pit_y[i] - cell_y) == 1)
            return 1;
    return 0;
}

static int warn_bat(void)
{
    int i;
    for (i = 0; i < n_bat; i++)
        if (iabs(bat_x[i] - cell_x)
            + iabs(bat_y[i] - cell_y) == 1)
            return 1;
    return 0;
}

static void draw_hunter(int px, int py)
{
    box_log(px + 5, py + 2, 3, 3, COL_PLAYER);
    box_log(px + 4, py + 5, 5, 5, COL_PLAYER);
    box_log(px + 4, py + 10, 2, 4, COL_PLAYER);
    box_log(px + 8, py + 10, 2, 4, COL_PLAYER);
    box_log(px + 9, py + 3, 3, 1, COL_ARROW);
}

static void draw_wumpus(int px, int py)
{
    box_log(px + 3, py + 3, 7, 8, COL_WUMPUS);
    box_log(px + 2, py + 1, 2, 3, COL_WUMPUS);
    box_log(px + 9, py + 1, 2, 3, COL_WUMPUS);
    box_log(px + 4, py + 5, 2, 2, COL_BG);
    box_log(px + 8, py + 5, 2, 2, COL_BG);
    box_log(px + 5, py + 9, 4, 1, COL_BG);
}

static void draw_pit(int px, int py)
{
    box_log(px + 3, py + 6, 7, 4, COL_PIT);
    box_log(px + 4, py + 5, 5, 1, COL_PIT);
    box_log(px + 4, py + 10, 5, 1, COL_PIT);
}

static void draw_bat(int px, int py)
{
    box_log(px + 1, py + 4, 4, 2, COL_BAT);
    box_log(px + 8, py + 4, 4, 2, COL_BAT);
    box_log(px + 5, py + 3, 3, 5, COL_BAT);
    box_log(px + 5, py + 8, 1, 2, COL_BAT);
    box_log(px + 7, py + 8, 1, 2, COL_BAT);
}

static int field_full, prev_reveal;
static int last_cell_x, last_cell_y;
static char last_lines[5][24];
static int lines_valid;

static void draw_cell(int x, int y)
{
    int px, py, adj;
    px = 4 + x * 12;
    py = 32 + y * 15;
    adj = iabs(x - cell_x) + iabs(y - cell_y) == 1;
    box_log(px, py, 12, 15, COL_WALL);
    if (visited[y * GW + x] || reveal_all) {
        box_log(px + 1, py + 1, 10, 13, COL_FLOOR);
        box_log(px + 2, py + 2, 2, 2, COL_DOT);
    } else {
        box_log(px + 1, py + 1, 10, 13, COL_BG);
        if (adj)
            box_log(px + 5, py + 6, 2, 2, COL_DOT);
    }
    if (reveal_all && is_pit(x, y))
        draw_pit(px, py);
    if (reveal_all && is_bat(x, y))
        draw_bat(px, py);
    if (x == wumpus_x && y == wumpus_y
        && (reveal_all || wumpus_dead))
        draw_wumpus(px, py);
    if (x == cell_x && y == cell_y && !wumpus_dead)
        draw_hunter(px, py);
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

static void draw_field(void)
{
    int x, y, dx, dy;
    char buf[36];
    if (reveal_all != prev_reveal)
        field_full = 1;
    prev_reveal = reveal_all;
    if (field_full) {
        clear_screen();
        box_log(0, 0, 128, 192, COL_BG);
        for (y = 0; y < GH; y++)
            for (x = 0; x < GW; x++)
                draw_cell(x, y);
        lines_valid = 0;
        field_full = 0;
    } else {
        for (dy = -1; dy <= 1; dy++)
            for (dx = -1; dx <= 1; dx++) {
                x = last_cell_x + dx;
                y = last_cell_y + dy;
                if (inside(x, y)) draw_cell(x, y);
                x = cell_x + dx;
                y = cell_y + dy;
                if (inside(x, y)) draw_cell(x, y);
            }
    }
    last_cell_x = cell_x;
    last_cell_y = cell_y;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " NIV", level_no);
    pair(buf, " VID", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FLECHA ", arrows_left);
    pair(buf, " COM ", food_left);
    draw_line_cached(1, 1, buf, C_ACC);
    if (aim_mode)
        draw_line_cached(2, 9, "MIRA DIRECAO", C_ACC);
    else if (msg_buf[0])
        draw_line_cached(2, 9, msg_buf, C_TXT);
    else
        draw_line_cached(2, 9, "CAVERNA", C_TXT);
    buf[0] = 0;
    if (warn_wumpus()) scat(buf, "CHEIRO ");
    if (warn_pit()) scat(buf, "BRISA ");
    if (warn_bat()) scat(buf, "MORCEGO");
    if (!buf[0]) scopy(buf, "SEM AVISO");
    draw_line_cached(3, 10, buf, C_ACC);
    draw_line_cached(4, 11, control_joystick_mode
                     ? "JOY FOGO MIRA"
                     : "OP IQ M MIRA", C_TXT);
    lines_valid = 1;
    sync_score();
}

static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 80, COL_BG);
    for (i = 0; i < 8; i++)
        box_log(4 + i * 16, 4 + (i & 1) * 4, 2, 2,
                COL_DOT);
    /* Wumpus grande e cacador */
    box_log(44, 18, 40, 38, COL_WUMPUS);
    box_log(38, 10, 8, 14, COL_WUMPUS);
    box_log(82, 10, 8, 14, COL_WUMPUS);
    box_log(52, 30, 6, 6, COL_BG);
    box_log(70, 30, 6, 6, COL_BG);
    box_log(56, 46, 16, 4, COL_BG);
    draw_hunter(12, 52);
    draw_bat(102, 20);
    draw_pit(102, 56);
    box_log(0, 74, 128, 3, COL_FLOOR);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "SUPER WUMPUS", "ZX81 SILVERSOFT",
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
    pair(buf, "A FLECHAS ", arrows_tab[arrows_opt]);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "Z COMIDA ", food_tab[food_opt]);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 ");
    scat(buf, layout_tab[layout_opt]);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {"AJUDA",
        "OP IQ ANDA",
        "M MIRA DIRECAO",
        "FLECHA 3 SALAS",
        "ERRAR MOVE ELE",
        "CHEIRO WUMPUS",
        "BRISA POCO",
        "MORCEGO LEVA",
        "COMIDA ACABA",
        "ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 10, 1);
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
    pair(buf, "NIVEL ", level_no);
    pair(buf, " CACAS ", kills_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, kills_no >= 3 ? "MESTRE CACADOR"
               : kills_no >= 1 ? "WUMPUS CAIU"
                                : "TREINE MAIS",
               C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void start_hunt(void)
{
    int i;
    cell_x = 0;
    cell_y = 3;
    wumpus_x = -20;
    wumpus_y = -20;
    wumpus_dead = 0;
    reveal_all = 0;
    aim_mode = 0;
    moves_no = 0;
    arrows_left = arrows_tab[arrows_opt];
    food_left = food_tab[food_opt];
    if (layout_opt == 0) {
        n_pit = 2;
        n_bat = 1;
    } else if (layout_opt == 2) {
        n_pit = 4;
        n_bat = 3;
    } else {
        n_pit = 3;
        n_bat = 2;
    }
    if (level_no > 1 && n_pit < MAXPIT
        && layout_opt != 0)
        n_pit++;
    for (i = 0; i < MAXPIT; i++) {
        pit_x[i] = -20;
        pit_y[i] = -20;
    }
    for (i = 0; i < MAXBAT; i++) {
        bat_x[i] = -20;
        bat_y[i] = -20;
    }
    for (i = 0; i < GW * GH; i++)
        visited[i] = 0;
    place_free(&wumpus_x, &wumpus_y);
    for (i = 0; i < n_pit; i++)
        place_free(&pit_x[i], &pit_y[i]);
    for (i = 0; i < n_bat; i++)
        place_free(&bat_x[i], &bat_y[i]);
    visited[cell_y * GW + cell_x] = 1;
    field_full = 1;
    prev_reveal = 0;
    last_cell_x = cell_x;
    last_cell_y = cell_y;
    set_msg("CACE O WUMPUS");
    game_state = 2;
    prev_input = read_input();
    draw_field();
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    games++;
    rng_state = 0xACE1U;
    start_hunt();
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
}

static void lose_life(const char *why, int reason)
{
    deaths++;
    end_reason = reason;
    reveal_all = 1;
    set_msg(why);
    draw_field();
    sfx_boom();
    beep(300, 10, 10);
    lives--;
    if (lives <= 0) {
        game_over();
        return;
    }
    start_hunt();
    set_msg(why);
    draw_field();
}

static void hunt_won(void)
{
    int pts;
    wumpus_dead = 1;
    reveal_all = 1;
    kills_no++;
    hits_no++;
    pts = 500 + food_left * 2 + arrows_left * 50;
    add_score(pts);
    set_msg("WUMPUS CAIU");
    draw_field();
    sfx_fanfare();
    beep(90, 10, 8);
    level_no++;
    start_hunt();
    set_msg("NOVA CACADA");
    draw_field();
}

static void wumpus_move(void)
{
    int i, d, nx, ny;
    for (i = 0; i < 12; i++) {
        d = (int)(rnd() % 4);
        nx = wumpus_x + dir_dx[d];
        ny = wumpus_y + dir_dy[d];
        if (!inside(nx, ny)) continue;
        if (nx == cell_x && ny == cell_y) continue;
        if (is_pit(nx, ny)) continue;
        if (is_bat(nx, ny)) continue;
        wumpus_x = nx;
        wumpus_y = ny;
        return;
    }
}

static void shoot(int dir)
{
    int i, x, y;
    aim_mode = 0;
    if (arrows_left <= 0) {
        set_msg("SEM FLECHAS");
        draw_field();
        return;
    }
    arrows_left--;
    shots_no++;
    x = cell_x;
    y = cell_y;
    for (i = 0; i < 3; i++) {
        x += dir_dx[dir];
        y += dir_dy[dir];
        if (!inside(x, y)) break;
        if (x == wumpus_x && y == wumpus_y) {
            hunt_won();
            return;
        }
    }
    sfx_bad();
    wumpus_move();
    if (arrows_left <= 0) {
        lose_life("SEM FLECHAS", 4);
        return;
    }
    set_msg("ERROU ELE MOVEU");
    draw_field();
}

static void bat_teleport(void)
{
    int x, y;
    place_free(&x, &y);
    cell_x = x;
    cell_y = y;
    visited[cell_y * GW + cell_x] = 1;
    set_msg("MORCEGO LEVOU");
    sfx_flag();
}

static void move_player(int dir)
{
    int nx, ny;
    nx = cell_x + dir_dx[dir];
    ny = cell_y + dir_dy[dir];
    if (!inside(nx, ny)) {
        set_msg("PAREDE");
        sfx_bad();
        draw_field();
        return;
    }
    cell_x = nx;
    cell_y = ny;
    moves_no++;
    food_left--;
    visited[cell_y * GW + cell_x] = 1;
    if (cell_x == wumpus_x && cell_y == wumpus_y) {
        lose_life("WUMPUS PEGOU", 1);
        return;
    }
    if (is_pit(cell_x, cell_y)) {
        lose_life("CAIU NO POCO", 2);
        return;
    }
    if (is_bat(cell_x, cell_y))
        bat_teleport();
    else
        set_msg("");
    if (food_left <= 0) {
        lose_life("SEM COMIDA", 3);
        return;
    }
    if (layout_opt == 2 && moves_no % 10 == 0) {
        wumpus_move();
        set_msg("ELE SE MOVEU");
    }
    sfx_ok();
    draw_field();
}

static void play_frame(int input)
{
    int edge;
    edge = input & ~prev_input;
    prev_input = input;
    if (edge & MOVE_FIRE) {
        aim_mode = aim_mode ? 0 : 1;
        set_msg(aim_mode ? "MIRA DIRECAO" : "");
        sfx_flag();
        draw_field();
        return;
    }
    if (edge & MOVE_RIGHT) {
        if (aim_mode) shoot(DIR_R);
        else move_player(DIR_R);
    } else if (edge & MOVE_DOWN) {
        if (aim_mode) shoot(DIR_D);
        else move_player(DIR_D);
    } else if (edge & MOVE_LEFT) {
        if (aim_mode) shoot(DIR_L);
        else move_player(DIR_L);
    } else if (edge & MOVE_UP) {
        if (aim_mode) shoot(DIR_U);
        else move_player(DIR_U);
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
    round_no = 10601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    arrows_opt = 1;
    food_opt = 1;
    layout_opt = 1;
    arrows_left = 5;
    food_left = 80;
    cell_x = 0;
    cell_y = 3;
    wumpus_x = 9;
    wumpus_y = 3;
    rng_state = 0xACE1U;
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
                arrows_opt++;
                if (arrows_opt > 2) arrows_opt = 0;
                skill_mode = arrows_opt;
                draw_title_status();
            } else if (ev_char == 'Z') {
                food_opt++;
                if (food_opt > 2) food_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                layout_opt++;
                if (layout_opt > 2) layout_opt = 0;
                players_mode = layout_opt;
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
