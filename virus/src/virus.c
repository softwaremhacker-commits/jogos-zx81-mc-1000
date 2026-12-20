/*
 * VIRUS ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * INTERGALACTIC: THE HERETIC
 * PROPHET, jogo da Naughty Dog
 * para PlayStation 5 anunciado
 * para 2027 nas descricoes
 * publicas (cacadora Jordan A.
 * Mun encalhada no planeta
 * Sempiria) -- nao ha edicao
 * ZX81 dele. O substituto e
 * VIRUS, classico moderno do
 * ZX81 com edicao confirmada em
 * descricoes publicas: Bob's
 * Stuff (Bob Smith), 2010,
 * ZX81 16K, shoot'em-up em que
 * a municao e limitada para
 * conter o surto do virus, com
 * fases e risco de ser sufocado
 * pela infeccao. Titulo e slug
 * virus conferidos com grep -i
 * contra as pastas do
 * repositorio (426 titulos) e
 * contra o CATALOGO-ZX81.md:
 * ausentes dos dois. Pasta
 * reservada com mkdir na
 * sequencia 108, sem colidir
 * com as demais. Recriacao
 * original a partir da
 * descricao publica da
 * mecanica, sem ROM, codigo ou
 * arte copiados; detalhes de
 * fases, valores e ritmo sao
 * adaptacao declarada.
 * Opcoes no titulo: A
 * dificuldade FACIL/NORMAL/
 * DIFICIL, Z municao extra,
 * 2 velocidade 1-4. Teclado
 * I/Q/O/P move, M atira na
 * direcao encarada; joystick 1
 * move e fogo atira, Q e o
 * baixo do joystick 1.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 108, conjunto ZX 81 - MC 1000.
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
/* ---------------- o jogo: VIRUS ----------------
 * Arena com paredes internas.
 * O jogador move-se nas 4
 * direcoes e atira na direcao
 * encarada, com municao
 * limitada (recargas surgem na
 * arena). As bolhas do virus
 * perseguem o jogador e se
 * multiplicam com o tempo ate
 * um teto; tocar numa bolha
 * custa uma das 3 vidas.
 * Destruir todas limpa a fase;
 * a seguinte traz mais bolhas,
 * mais rapidas e teto maior. */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAYER 1
#define COL_VIRUS  3
#define COL_WALL   0
#define COL_BULLET 1
#define COL_PICK   2
#elif defined(MONO)
#define COL_BG     1
#define COL_PLAYER 0
#define COL_VIRUS  0
#define COL_WALL   0
#define COL_BULLET 0
#define COL_PICK   0
#else
#define COL_BG     2
#define COL_PLAYER 1
#define COL_VIRUS  3
#define COL_WALL   0
#define COL_BULLET 1
#define COL_PICK   1
#endif

#define FIELD_Y 32
#define FIELD_B 144
#define PL_S    8
#define VI_S    8
#define MAXV    14
#define MAXB    3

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

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};
/* paredes internas por fase (x,y,w,h) x4, 4 fases */
static const unsigned char wall_tab[4][16] = {
    {28,52,32,6, 68,52,32,6, 28,112,32,6, 68,112,32,6},
    {60,44,8,36, 60,96,8,36, 16,84,32,6, 80,84,32,6},
    {20,48,8,48, 100,48,8,48, 44,80,40,6, 44,120,40,6},
    {16,56,40,6, 72,56,40,6, 16,108,40,6, 72,108,40,6}
};

static int diff_opt, ammo_opt, spd_opt;
static int px, py, prev_px, prev_py, face;
static int vx[MAXV], vy[MAXV], prev_vx[MAXV], prev_vy[MAXV];
static unsigned char v_on[MAXV];
static int v_count, v_cap, v_timer, mul_timer;
static int bx_[MAXB], by_[MAXB], bdx[MAXB], bdy[MAXB];
static int prev_bx[MAXB], prev_by[MAXB];
static unsigned char b_on[MAXB];
static int ammo, pick_x, pick_y, pick_on, pick_timer;
static int prev_pick_on;
static int invuln, rng_state, prev_input, field_full;
static char msg_buf[24];
static char last_lines[5][24];
static int lines_valid;

static int iabs(int v) { return v < 0 ? -v : v; }
static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7FFF) % n;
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
}

static int wall_at(int x, int y, int w, int h)
{
    int i, wx, wy, ww, wh;
    const unsigned char *t =
        wall_tab[(level_no - 1) & 3];
    if (x < 2 || y < FIELD_Y + 2
        || x + w > 126 || y + h > FIELD_B - 2)
        return 1;
    for (i = 0; i < 4; i++) {
        wx = t[i * 4]; wy = t[i * 4 + 1];
        ww = t[i * 4 + 2]; wh = t[i * 4 + 3];
        if (x + w > wx && x < wx + ww
            && y + h > wy && y < wy + wh)
            return 1;
    }
    return 0;
}

static void draw_walls(void)
{
    int i;
    const unsigned char *t =
        wall_tab[(level_no - 1) & 3];
    box_log(0, FIELD_Y, 128, 2, COL_WALL);
    box_log(0, FIELD_B - 2, 128, 2, COL_WALL);
    box_log(0, FIELD_Y, 2, FIELD_B - FIELD_Y,
            COL_WALL);
    box_log(126, FIELD_Y, 2, FIELD_B - FIELD_Y,
            COL_WALL);
    for (i = 0; i < 4; i++)
        box_log(t[i * 4], t[i * 4 + 1],
                t[i * 4 + 2], t[i * 4 + 3],
                COL_WALL);
}

static void draw_player_at(int x, int y,
                           unsigned char c)
{
    box_log(x, y, PL_S, PL_S, c);
#ifdef SG6
    return;
#endif
    if (c != COL_BG) {
        /* viseira na direcao encarada */
        if (face == 0)
            box_log(x + 3, y, 2, 2, COL_BG);
        else if (face == 1)
            box_log(x + 3, y + 6, 2, 2, COL_BG);
        else if (face == 2)
            box_log(x, y + 3, 2, 2, COL_BG);
        else
            box_log(x + 6, y + 3, 2, 2, COL_BG);
    }
}

static void draw_virus_at(int x, int y,
                          unsigned char c)
{
#ifdef SG6
    box_log(x, y, VI_S, VI_S, c);
    return;
#endif
    box_log(x + 2, y, 4, 8, c);
    box_log(x, y + 2, 8, 4, c);
    if (c != COL_BG)
        box_log(x + 3, y + 3, 2, 2, COL_BG);
}

static void sync_score(void)
{
    int i, best, d;
    if (score > hi_score)
        hi_score = score;
    round_no = 10800 + level_no;
    player_x = px;
    player_y = py;
    best = 9999;
    target_x = -20;
    target_y = -20;
    for (i = 0; i < MAXV; i++) {
        if (v_on[i]) {
            d = iabs(vx[i] - px) + iabs(vy[i] - py);
            if (d < best) {
                best = d;
                target_x = vx[i];
                target_y = vy[i];
            }
        }
    }
    cell_x = px;
    cell_y = py;
    exit_x = pick_x;
    exit_y = pick_y;
    dist_no = best > 9000 ? -1 : best;
    time_left = mul_timer;
    timer_no = mul_timer;
    lamp_left = spd_opt + 1;
    bullet_no = ammo;
    quota_no = v_count;
    enemy_no = v_count;
    guard_no = v_count;
    alien_no = spawn_no;
    bomb_no = deaths;
    treasure_left = pick_on;
    treasure_got = kills_no;
    clues_no = diff_opt;
    speed_no = v_cap;
    reveal_no = invuln > 0 ? 1 : 0;
    phase_no = invuln > 0 ? 1 : 0;
    exit_open = v_count == 0 ? 1 : 0;
    landed_no = deaths;
    facing_no = face;
    ball_dx = face == 3 ? 1 : face == 2 ? -1 : 0;
    ball_dy = face == 1 ? 1 : face == 0 ? -1 : 0;
    invuln_no = invuln;
    for (i = 0; i < 8; i++) {
        treasure_x[i] = -20;
        treasure_y[i] = -20;
        treasure_state[i] = 0;
    }
    if (pick_on) {
        treasure_x[0] = pick_x;
        treasure_y[0] = pick_y;
        treasure_state[0] = 1;
    }
    for (i = 0; i < 12; i++) {
        guard_x[i] = -20;
        guard_y[i] = -20;
        guard_state[i] = 0;
        guard_speed[i] = 1;
    }
    for (i = 0; i < 12 && i < MAXV; i++) {
        if (v_on[i]) {
            guard_x[i] = vx[i];
            guard_y[i] = vy[i];
            guard_state[i] = 1;
        }
    }
    for (i = 0; i < 32; i++) {
        maze_cells[i] = 0;
        defl_cells[i] = 0;
        defl_cells[i + 32] = 0;
    }
    for (i = 0; i < MAXV; i++)
        if (v_on[i])
            defl_cells[i >> 3] |=
                (unsigned char)(1 << (i & 7));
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

static int hud_key_a, hud_key_b;
static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + level_no * 17 + lives;
    kb = v_count * 1000 + ammo * 10 + msg_id;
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
    pair(buf, "VIR", v_count);
    pair(buf, " MUN", ammo);
    pair(buf, " T", v_cap);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 9, msg_buf, C_TXT);
    else
        draw_line_cached(2, 9, "CONTENHA SURTO",
                         C_TXT);
    buf[0] = 0;
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " REC", (int)hi_score);
    draw_line_cached(3, 10, buf, C_ACC);
    draw_line_cached(4, 11, control_joystick_mode
                     ? "JOY FOGO ATIRA"
                     : "IQOP M ATIRA", C_TXT);
    lines_valid = 1;
}

static void draw_entities(void)
{
    int i;
    if (pick_on)
        box_log(pick_x, pick_y, 6, 6, COL_PICK);
    for (i = 0; i < MAXV; i++)
        if (v_on[i])
            draw_virus_at(vx[i], vy[i], COL_VIRUS);
    for (i = 0; i < MAXB; i++)
        if (b_on[i])
            box_log(bx_[i], by_[i], 4, 4,
                    COL_BULLET);
    draw_player_at(px, py, COL_PLAYER);
}

static void remember_prev(void)
{
    int i;
    prev_px = px;
    prev_py = py;
    for (i = 0; i < MAXV; i++) {
        if (v_on[i]) {
            prev_vx[i] = vx[i];
            prev_vy[i] = vy[i];
        } else
            prev_vx[i] = -20;
    }
    for (i = 0; i < MAXB; i++) {
        if (b_on[i]) {
            prev_bx[i] = bx_[i];
            prev_by[i] = by_[i];
        } else
            prev_bx[i] = -20;
    }
}

static void redraw_walls_hit(int x, int y, int w, int h)
{
    int i, wx, wy, ww, wh;
    const unsigned char *t =
        wall_tab[(level_no - 1) & 3];
    if (y < FIELD_Y + 2)
        box_log(0, FIELD_Y, 128, 2, COL_WALL);
    if (y + h > FIELD_B - 2)
        box_log(0, FIELD_B - 2, 128, 2, COL_WALL);
    if (x < 2)
        box_log(0, FIELD_Y, 2,
                FIELD_B - FIELD_Y, COL_WALL);
    if (x + w > 126)
        box_log(126, FIELD_Y, 2,
                FIELD_B - FIELD_Y, COL_WALL);
    for (i = 0; i < 4; i++) {
        wx = t[i * 4]; wy = t[i * 4 + 1];
        ww = t[i * 4 + 2]; wh = t[i * 4 + 3];
        if (x + w > wx && x < wx + ww
            && y + h > wy && y < wy + wh)
            box_log(wx, wy, ww, wh, COL_WALL);
    }
}

static void draw_field_full(void)
{
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    draw_walls();
    draw_entities();
    remember_prev();
    lines_valid = 0;
    field_full = 0;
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
    /* desenho incremental: apaga so o que
     * moveu/morreu, repinta a parede atingida
     * e redesenha as entidades vivas */
    if (prev_px != px || prev_py != py) {
        draw_player_at(prev_px, prev_py, COL_BG);
        redraw_walls_hit(prev_px, prev_py,
                         PL_S, PL_S);
    }
    for (i = 0; i < MAXV; i++) {
        if (prev_vx[i] >= 0
            && (!v_on[i] || prev_vx[i] != vx[i]
                || prev_vy[i] != vy[i])) {
            draw_virus_at(prev_vx[i], prev_vy[i],
                          COL_BG);
            redraw_walls_hit(prev_vx[i],
                             prev_vy[i],
                             VI_S, VI_S);
        }
    }
    for (i = 0; i < MAXB; i++) {
        if (prev_bx[i] >= 0) {
            box_log(prev_bx[i], prev_by[i], 4, 4,
                    COL_BG);
            redraw_walls_hit(prev_bx[i],
                             prev_by[i], 4, 4);
        }
    }
    if (!pick_on && prev_pick_on) {
        box_log(pick_x, pick_y, 6, 6, COL_BG);
        redraw_walls_hit(pick_x, pick_y, 6, 6);
    }
    prev_pick_on = pick_on;
    if (pick_on)
        box_log(pick_x, pick_y, 6, 6, COL_PICK);
    for (i = 0; i < MAXV; i++)
        if (v_on[i] && (prev_vx[i] < 0
            || prev_vx[i] != vx[i]
            || prev_vy[i] != vy[i]))
            draw_virus_at(vx[i], vy[i],
                          COL_VIRUS);
    for (i = 0; i < MAXB; i++)
        if (b_on[i])
            box_log(bx_[i], by_[i], 4, 4,
                    COL_BULLET);
    draw_player_at(px, py, COL_PLAYER);
    remember_prev();
    draw_hud();
    sync_score();
}

static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 80, COL_BG);
    draw_virus_at(16, 14, COL_VIRUS);
    draw_virus_at(36, 34, COL_VIRUS);
    draw_virus_at(96, 20, COL_VIRUS);
    draw_virus_at(104, 48, COL_VIRUS);
    draw_virus_at(64, 10, COL_VIRUS);
    face = 3;
    draw_player_at(56, 44, COL_PLAYER);
    for (i = 0; i < 3; i++)
        box_log(68 + i * 10, 46, 5, 5,
                COL_BULLET);
    box_log(0, 68, 128, 3, COL_WALL);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "VIRUS", "ZX81 16K 2010",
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
    scat(buf, ammo_opt ? "Z MUN EXTRA"
                       : "Z MUN NORMAL");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {"AJUDA",
        "ATIRE NO VIRUS",
        "MUNICAO LIMITADA",
        "IQOP MOVE M ATIRA",
        "VIRUS SE MULTIPLICA",
        "NAO SEJA SUFOCADO",
        "PEGUE RECARGAS",
        "LIMPE A FASE",
        "3 VIDAS",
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
    pair(buf, " FASES ", kills_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, kills_no >= 3 ? "SURTO CONTIDO"
               : kills_no >= 1 ? "QUASE LA"
                                : "O VIRUS VENCEU",
               C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void spawn_virus(int x, int y)
{
    int i;
    for (i = 0; i < MAXV; i++) {
        if (!v_on[i]) {
            v_on[i] = 1;
            vx[i] = x;
            vy[i] = y;
            prev_vx[i] = x;
            prev_vy[i] = y;
            v_count++;
            spawn_no++;
            return;
        }
    }
}

static void setup_level(void)
{
    int i, n, x, y, tries;
    for (i = 0; i < MAXV; i++) {
        v_on[i] = 0;
        prev_vx[i] = -20;
    }
    for (i = 0; i < MAXB; i++) {
        b_on[i] = 0;
        prev_bx[i] = -20;
    }
    v_count = 0;
    px = 60;
    py = 84;
    face = 3;
    n = 2 + level_no + diff_opt;
    if (n > 10) n = 10;
    v_cap = 5 + level_no * 2 + diff_opt * 2;
    if (v_cap > MAXV) v_cap = MAXV;
    for (i = 0; i < n; i++) {
        tries = 0;
        do {
            x = 8 + rnd(104);
            y = FIELD_Y + 8 + rnd(88);
            tries++;
        } while (tries < 40
                 && (wall_at(x, y, VI_S, VI_S)
                     || iabs(x - px) + iabs(y - py)
                        < 44));
        spawn_virus(x, y);
    }
    ammo = 18 + level_no * 4
         + (ammo_opt ? 12 : 0);
    pick_on = 0;
    prev_pick_on = 0;
    pick_timer = 300;
    mul_timer = 360 - diff_opt * 90;
    v_timer = 0;
    invuln = 90;
    field_full = 1;
    set_msg("CONTENHA SURTO");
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
    spawn_no = 0;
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
}

static void level_cleared(void)
{
    kills_no++;
    add_score(100 + ammo * 2);
    set_msg("FASE LIMPA");
    draw_field();
    sfx_fanfare();
    beep(90, 10, 4);
    level_no++;
    setup_level();
    set_msg("NOVO SURTO");
    draw_field();
}

static void lose_life(void)
{
    deaths++;
    end_reason = 1;
    set_msg("INFECTADO");
    draw_field();
    sfx_boom();
    beep(300, 10, 4);
    lives--;
    if (lives <= 0) {
        game_over();
        return;
    }
    px = 60;
    py = 84;
    invuln = 90;
    if (ammo < 10) ammo = 10;
    field_full = 1;
    draw_field();
}

static void try_fire(void)
{
    int i;
    if (ammo <= 0) {
        set_msg("SEM MUNICAO");
        sfx_bad();
        return;
    }
    for (i = 0; i < MAXB; i++) {
        if (!b_on[i]) {
            b_on[i] = 1;
            bx_[i] = px + 2;
            by_[i] = py + 2;
            prev_bx[i] = bx_[i];
            prev_by[i] = by_[i];
            bdx[i] = face == 3 ? 4
                   : face == 2 ? -4 : 0;
            bdy[i] = face == 1 ? 4
                   : face == 0 ? -4 : 0;
            ammo--;
            shots_no++;
            set_msg("");
            sfx_ok();
            return;
        }
    }
}

static void move_bullets(void)
{
    int i, j;
    for (i = 0; i < MAXB; i++) {
        if (!b_on[i]) continue;
        bx_[i] += bdx[i];
        by_[i] += bdy[i];
        if (wall_at(bx_[i], by_[i], 4, 4)) {
            b_on[i] = 0;
            continue;
        }
        for (j = 0; j < MAXV; j++) {
            if (v_on[j]
                && bx_[i] + 4 > vx[j]
                && bx_[i] < vx[j] + VI_S
                && by_[i] + 4 > vy[j]
                && by_[i] < vy[j] + VI_S) {
                v_on[j] = 0;
                v_count--;
                b_on[i] = 0;
                hits_no++;
                add_score(50);
                set_msg("VIRUS DESTRUIDO");
                sfx_flag();
                break;
            }
        }
    }
}

static void move_viruses(void)
{
    int i, nx, ny, period;
    period = 8 - diff_opt * 2 - (level_no - 1);
    if (period < 3) period = 3;
    v_timer++;
    if (v_timer < period)
        return;
    v_timer = 0;
    for (i = 0; i < MAXV; i++) {
        if (!v_on[i]) continue;
        nx = vx[i];
        ny = vy[i];
        if (px > vx[i]) nx++;
        else if (px < vx[i]) nx--;
        if (py > vy[i]) ny++;
        else if (py < vy[i]) ny--;
        if (!wall_at(nx, vy[i], VI_S, VI_S))
            vx[i] = nx;
        if (!wall_at(vx[i], ny, VI_S, VI_S))
            vy[i] = ny;
    }
}

static void multiply(void)
{
    int i, x, y, tries;
    mul_timer--;
    if (mul_timer > 0)
        return;
    mul_timer = 360 - diff_opt * 90
              - (level_no - 1) * 30;
    if (mul_timer < 120) mul_timer = 120;
    if (v_count >= v_cap || v_count == 0)
        return;
    for (tries = 0; tries < 20; tries++) {
        i = rnd(MAXV);
        if (!v_on[i]) continue;
        x = vx[i] + (rnd(3) - 1) * 10;
        y = vy[i] + (rnd(3) - 1) * 10;
        if (!wall_at(x, y, VI_S, VI_S)
            && iabs(x - px) + iabs(y - py) > 20) {
            spawn_virus(x, y);
            set_msg("O VIRUS CRESCE");
            sfx_bad();
            return;
        }
    }
}

static void update_pickup(void)
{
    int x, y, tries;
    if (pick_on) {
        if (px + PL_S > pick_x && px < pick_x + 6
            && py + PL_S > pick_y
            && py < pick_y + 6) {
            pick_on = 0;
            ammo += 10;
            add_score(10);
            set_msg("RECARGA +10");
            sfx_flag();
            pick_timer = 360;
        }
        return;
    }
    pick_timer--;
    if (ammo < 6 && pick_timer > 90)
        pick_timer = 90;
    if (pick_timer > 0)
        return;
    for (tries = 0; tries < 30; tries++) {
        x = 8 + rnd(104);
        y = FIELD_Y + 8 + rnd(88);
        if (!wall_at(x, y, 6, 6)) {
            pick_x = x;
            pick_y = y;
            pick_on = 1;
            set_msg("RECARGA SURGIU");
            return;
        }
    }
    pick_timer = 60;
}

static void play_frame(int input)
{
    int edge, i, sp, nx, ny;
    edge = input & ~prev_input;
    prev_input = input;
    sp = spd_opt + 1;
    nx = px;
    ny = py;
    if (input & MOVE_UP) { ny -= sp; face = 0; }
    if (input & MOVE_DOWN) { ny += sp; face = 1; }
    if (input & MOVE_LEFT) { nx -= sp; face = 2; }
    if (input & MOVE_RIGHT) { nx += sp; face = 3; }
    if (!wall_at(nx, py, PL_S, PL_S))
        px = nx;
    if (!wall_at(px, ny, PL_S, PL_S))
        py = ny;
    if (edge & MOVE_FIRE)
        try_fire();
    move_bullets();
    if (v_count <= 0) {
        level_cleared();
        return;
    }
    move_viruses();
    multiply();
    update_pickup();
    if (invuln > 0)
        invuln--;
    else {
        for (i = 0; i < MAXV; i++) {
            if (v_on[i]
                && px + PL_S > vx[i]
                && px < vx[i] + VI_S
                && py + PL_S > vy[i]
                && py < vy[i] + VI_S) {
                lose_life();
                return;
            }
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
    round_no = 10801;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    diff_opt = 1;
    ammo_opt = 0;
    spd_opt = 1;
    px = 60;
    py = 84;
    face = 3;
    v_count = 0;
    v_cap = 9;
    ammo = 22;
    pick_on = 0;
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
