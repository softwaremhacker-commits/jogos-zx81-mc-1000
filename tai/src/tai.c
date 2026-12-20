/*
 * TAI ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Killing
 * Floor 3 (Tripwire, 2025, PC/PS5/Xbox
 * Series), sem edicao ZX81. O substituto
 * e TAI (PSS, ZX81 16K), confirmado na
 * lista de jogos do ZX81 e em catalogo
 * ZX81 16K: defender o planeta Tai dos
 * invasores imperiais, maze shooter de
 * duas telas. Slug "tai" ausente dos 360
 * titulos do repositorio e reservado na
 * sequencia 91. Recriacao original, sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: vista de cima,
 * dois setores alternados, cota de
 * invasores por setor, tiro na direcao
 * andada, bomba limitada (3 por setor),
 * cristais de energia (+25, +5 tempo),
 * portal no topo apos a cota, tempo,
 * 3 vidas (progresso mantido), recorde,
 * tres habilidades e dois jogadores
 * alternando a cada vida perdida.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 91, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, desenho incremental,
 * Q=baixo do joystick 1, quem comeca
 * escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, placar em letras de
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
/* CG6: fundo azul, texto amarelo,
 * destaque vermelho */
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[9] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE, 0xFB};
    static const unsigned char mask[9] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08, 0x10};
    static const char chars[9] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z', '2'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 9; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 9; i++)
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
int held_z, held_m, held_b;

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
    held_z = held_m = held_b = 0;
    if (!control_joystick_mode) {
        /* O/P/A/Z move, M fogo, B bomba */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
            input_fire_key = 1;
        }
        if (scan_line(0xFB) & 0x01) held_b = 1;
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
static void small_text_at(int pos, const char *s,
                          unsigned char c)
{
#ifdef SG6
    text_at(pos, s, c);
#else
    int x;
    rect(0, pos, 128, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}
/* ---------------- o jogo: TAI ----------------
 * TAI (PSS, ZX81 16K): defender o planeta
 * Tai dos invasores imperiais, maze shooter
 * de duas telas. Adaptacoes no cabecalho. */
#if defined(SG6)
#define COL_WALL  2
#define COL_PLAYER 1
#define COL_ENEMY 3
#define COL_PICK  1
#define COL_PORTAL 3
#define COL_BULLET 1
#define COL_DARK  4
#define COL_LIGHT 1
#define COL_BG2   4
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_WALL  0
#define COL_PLAYER 0
#define COL_ENEMY 0
#define COL_PICK  0
#define COL_PORTAL 0
#define COL_BULLET 0
#define COL_DARK  0
#define COL_LIGHT 1
#define COL_BG2   1
#else
#define COL_WALL  0
#define COL_PLAYER 1
#define COL_ENEMY 3
#define COL_PICK  1
#define COL_PORTAL 3
#define COL_BULLET 1
#define COL_DARK  2
#define COL_LIGHT 1
#define COL_BG2   2
#endif

#define MAXOPP 4
#define MAXPICK 3
#define FIELD_Y 20
#define PLAYER_START_X 58
#define PLAYER_START_Y 164
#define PORTAL_X 58
#define PORTAL_Y 22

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
int sector_kills_no, bullet_state, bullet_x, bullet_y;
int treasure_x[MAXPICK], treasure_y[MAXPICK];
int treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
int guard_state[MAXOPP];
int guard_speed[MAXOPP];
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_bomb, bullet_dir, fire_cool;
static int spawn_idx;
static unsigned int timer_deadline, spawn_deadline;
static unsigned int pick_deadline;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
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

/* dois setores (duas telas), grade 8x10
 * de celulas de 16 px; centro livre */
static const char *const sector_map[2][10] = {
    {"........", ".##..##.", "........",
     "..#..#..", "........", ".#....#.",
     "........", "..#..#..", ".##..##.",
     "........"},
    {"........", "..#..#..", ".#....#.",
     "........", ".##..##.", "........",
     "..#..#..", "........", ".#....#.",
     "........"}
};

static int wall_at_cell(int cx, int cy)
{
    if (cx < 0 || cx > 7 || cy < 0 || cy > 9)
        return 1;
    return sector_map[(level_no - 1) & 1][cy][cx] == '#';
}

static int entity_blocked(int x, int y)
{
    int cx0, cx1, cy0, cy1;
    if (x < 1 || x > 115 || y < FIELD_Y + 1 || y > 167)
        return 1;
    cx0 = (x + 1) >> 4;
    cx1 = (x + 10) >> 4;
    cy0 = (y - FIELD_Y + 1) >> 4;
    cy1 = (y - FIELD_Y + 10) >> 4;
    if (wall_at_cell(cx0, cy0)) return 1;
    if (wall_at_cell(cx1, cy0)) return 1;
    if (wall_at_cell(cx0, cy1)) return 1;
    if (wall_at_cell(cx1, cy1)) return 1;
    return 0;
}

static int sector_quota(void)
{
    int q = 3 + skill_mode + level_no - 1;
    if (q > 12) q = 12;
    return q;
}

static int sector_time(void)
{
    int t = 95 - skill_mode * 5 - level_no * 2;
    if (t < 60) t = 60;
    return t;
}

static void sync_score(void)
{
    int i, best, d, dx, dy;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9100 + level_no;
    time_left = timer_no;
    quota_no = sector_quota();
    kills_no = hits_no;
    treasure_got = clues_no;
    treasure_left = quota_no - sector_kills_no;
    if (treasure_left < 0) treasure_left = 0;
    exit_x = PORTAL_X;
    exit_y = PORTAL_Y;
    target_x = PORTAL_X;
    target_y = PORTAL_Y;
    best = 9999;
    for (i = 0; i < MAXOPP; i++) {
        if (!guard_state[i]) continue;
        dx = guard_x[i] - player_x;
        dy = guard_y[i] - player_y;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        d = dx + dy;
        if (d < best) {
            best = d;
            target_x = guard_x[i];
            target_y = guard_y[i];
        }
    }
    guard_no = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]) guard_no++;
    enemy_no = guard_no;
    cell_x = player_x;
    cell_y = player_y;
    dist_no = sector_kills_no * 10 + clues_no;
    scroll_no = frame_no;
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

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + (int)hi_score * 11;
    int code2 = level_no * 101 + lives * 17
        + timer_no * 7 + cur_player * 1000
        + sector_kills_no * 131 + lamp_left * 1009
        + clues_no * 17 + exit_open * 5003;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " I", sector_kills_no);
        pair(buf, "/", quota_no);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
        small_text_at(2, buf, C_TXT);
#endif
    }
    if (code2 != header2_cache) {
        header2_cache = code2;
        buf[0] = 0;
#ifdef SG6
        header_cache = -30000;
        draw_header();
        return;
#else
        pair(buf, "S", level_no);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " INV", sector_kills_no);
        pair(buf, "/", quota_no);
        pair(buf, " B", lamp_left);
        pair(buf, " J", cur_player + 1);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    char buf[40];
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
    buf[0] = 0;
    if (msg_id == 1)
        scat(buf, "PEGARAM VOCE!");
    else if (msg_id == 2)
        scat(buf, "INVASOR +100");
    else if (msg_id == 3)
        scat(buf, "PORTAL ABERTO!");
    else if (msg_id == 4)
        scat(buf, "SEM TEMPO!");
    else if (msg_id == 5)
        scat(buf, "BOMBA!");
    else if (msg_id == 6)
        scat(buf, "SEM BOMBA!");
    else if (msg_id == 7)
        scat(buf, "SETOR LIMPO!");
    else if (msg_id == 8)
        scat(buf, "CRISTAL +25 +5T");
    else
        scat(buf, "DEFENDA TAI!");
#ifdef SG6
    text_at(45, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_player_at(int x, int y)
{
    /* nave defensora vista de cima */
    box_log(x + 5, y, 2, 4, COL_PLAYER);
    box_log(x + 3, y + 3, 6, 7, COL_PLAYER);
    box_log(x, y + 8, 12, 3, COL_PLAYER);
    box_log(x + 5, y + 5, 2, 3, COL_DARK);
    box_log(x + 1, y + 11, 3, 1, COL_ENEMY);
    box_log(x + 8, y + 11, 3, 1, COL_ENEMY);
}

static void draw_enemy_at(int x, int y)
{
    /* disco invasor imperial */
    box_log(x + 4, y, 4, 3, COL_ENEMY);
    box_log(x + 1, y + 3, 10, 4, COL_ENEMY);
    box_log(x, y + 7, 12, 3, COL_ENEMY);
    box_log(x + 5, y + 4, 2, 2, COL_LIGHT);
    box_log(x + 2, y + 10, 2, 2, COL_ENEMY);
    box_log(x + 8, y + 10, 2, 2, COL_ENEMY);
}

static void draw_pick_at(int x, int y)
{
    /* cristal de energia */
    box_log(x + 3, y, 2, 2, COL_PICK);
    box_log(x + 1, y + 2, 6, 4, COL_PICK);
    box_log(x + 2, y + 6, 4, 3, COL_PICK);
    box_log(x + 3, y + 9, 2, 2, COL_PICK);
    box_log(x + 3, y + 3, 2, 3, COL_DARK);
}

static void draw_portal_at(int x, int y)
{
    unsigned char c;
    c = exit_open ? COL_PICK : COL_PORTAL;
    if (exit_open && ((frame_no >> 3) & 1))
        c = COL_PORTAL;
    box_log(x, y, 12, 2, c);
    box_log(x, y + 10, 12, 2, c);
    box_log(x, y, 2, 12, c);
    box_log(x + 10, y, 2, 12, c);
    if (exit_open)
        box_log(x + 5, y + 3, 2, 6, COL_LIGHT);
}

static int prev_px, prev_py;
static int prev_ox[MAXOPP], prev_oy[MAXOPP];
static int prev_ostate[MAXOPP];
static int prev_tx[MAXPICK], prev_ty[MAXPICK];
static int prev_tstate[MAXPICK];
static int prev_bx, prev_by, prev_bstate;

static void save_prev(void)
{
    int i;
    prev_px = player_x;
    prev_py = player_y;
    for (i = 0; i < MAXOPP; i++) {
        prev_ox[i] = guard_x[i];
        prev_oy[i] = guard_y[i];
        prev_ostate[i] = guard_state[i];
    }
    for (i = 0; i < MAXPICK; i++) {
        prev_tx[i] = treasure_x[i];
        prev_ty[i] = treasure_y[i];
        prev_tstate[i] = treasure_state[i];
    }
    prev_bx = bullet_x;
    prev_by = bullet_y;
    prev_bstate = bullet_state;
}

static void draw_wall_cell(int cx, int cy);
static void draw_walls(void)
{
    int cx, cy;
    for (cy = 0; cy < 10; cy++)
        for (cx = 0; cx < 8; cx++)
            if (wall_at_cell(cx, cy))
                draw_wall_cell(cx, cy);
}

static void draw_wall_cell(int cx, int cy)
{
    box_log(cx * 16 + 1, FIELD_Y + cy * 16 + 1,
            14, 14, COL_WALL);
    box_log(cx * 16 + 4, FIELD_Y + cy * 16 + 4,
            8, 3, COL_BG2);
}

/* so as paredes encostadas na caixa apagada */
static void draw_walls_near(int x, int y)
{
    int cx, cy, cx0, cx1, cy0, cy1;
    cx0 = (x - 4) >> 4;
    cx1 = (x + 14) >> 4;
    cy0 = (y - FIELD_Y - 4) >> 4;
    cy1 = (y - FIELD_Y + 14) >> 4;
    for (cy = cy0; cy <= cy1; cy++)
        for (cx = cx0; cx <= cx1; cx++)
            if (wall_at_cell(cx, cy))
                draw_wall_cell(cx, cy);
}

static void erase_entities(void)
{
    int i;
    if (prev_bstate)
        box_log(prev_bx, prev_by, 4, 4, COL_BG2);
    for (i = 0; i < MAXPICK; i++)
        if (prev_tstate[i])
            box_log(prev_tx[i], prev_ty[i], 8, 12, COL_BG2);
    for (i = 0; i < MAXOPP; i++)
        if (prev_ostate[i])
            box_log(prev_ox[i], prev_oy[i], 12, 12, COL_BG2);
    box_log(prev_px, prev_py, 12, 12, COL_BG2);
    box_log(PORTAL_X, PORTAL_Y, 12, 12, COL_BG2);
}

static void draw_entities(void)
{
    int i;
    draw_portal_at(PORTAL_X, PORTAL_Y);
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i])
            draw_pick_at(treasure_x[i], treasure_y[i]);
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_enemy_at(guard_x[i], guard_y[i]);
    draw_player_at(player_x, player_y);
    if (bullet_state)
        box_log(bullet_x, bullet_y, 4, 4, COL_BULLET);
}

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_walls();
    draw_entities();
    save_prev();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    draw_player_at(16, 4);
    draw_enemy_at(56, 4);
    draw_pick_at(96, 5);
    exit_open = 1;
    draw_portal_at(112, 4);
    exit_open = 0;
}

static void draw_title(void)
{
    static const char *const ls[6] = {"TAI",
        "ZX81 PSS", "DEFENDA TAI",
        "DESTRUA A COTA",
        "PEGUE CRISTAIS", "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 3);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "O P A Z MOVE", "M ATIRA B BOMBA",
        "DESTRUA A COTA", "PORTAL NO TOPO",
        "CRISTAL +5 TEMPO", "NAO ENCOSTE",
        "T VOLTA TITULO"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "TAI CAIU!", C_ACC);
    buf[0] = 0;
    pair(buf, "S", level_no);
    pair(buf, " INV ", hits_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
    }
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (score >= 1200)
        scat(buf, "DEFENSOR DE TAI!");
    else if (score >= 500)
        scat(buf, "BOM PILOTO");
    else
        scat(buf, "O IMPERIO VENCEU");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAXOPP; i++)
        guard_state[i] = 0;
    for (i = 0; i < MAXPICK; i++)
        treasure_state[i] = 0;
    bullet_state = 0;
}

static const int gate_x[4] = {4, 112, 4, 112};
static const int gate_y[4] = {24, 24, 164, 164};

static void spawn_enemy(void)
{
    int i, active, limit, g, dx, dy;
    limit = 1 + skill_mode;
    if (limit > MAXOPP) limit = MAXOPP;
    active = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]) active++;
    if (active >= limit) return;
    for (i = 0; i < MAXOPP; i++) {
        if (guard_state[i]) continue;
        g = spawn_idx & 3;
        spawn_idx++;
        dx = gate_x[g] - player_x;
        dy = gate_y[g] - player_y;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dx < 36 && dy < 36)
            g = (g + 2) & 3;
        guard_x[i] = gate_x[g];
        guard_y[i] = gate_y[g];
        guard_speed[i] = skill_mode;
        guard_state[i] = 1;
        return;
    }
}

static void start_sector(int fresh)
{
    phase_no = 1;
    if (fresh) {
        sector_kills_no = 0;
        exit_open = 0;
        lamp_left = 3;
    }
    timer_no = sector_time();
    timer_deadline = ticks + 368U;
    spawn_deadline = ticks + 1100U;
    pick_deadline = ticks + 2600U;
    prev_bomb = 0;
    fire_cool = 0;
    player_x = PLAYER_START_X;
    player_y = PLAYER_START_Y;
    facing_no = 0;
    speed_no = 2;
    clear_entities();
    spawn_enemy();
    spawn_enemy();
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void respawn(void)
{
    timer_no = sector_time();
    timer_deadline = ticks + 368U;
    spawn_deadline = ticks + 1100U;
    pick_deadline = ticks + 2600U;
    player_x = PLAYER_START_X;
    player_y = PLAYER_START_Y;
    facing_no = 0;
    clear_entities();
    spawn_enemy();
    spawn_enemy();
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(91031 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    reveal_no = 0;
    clues_no = 0;
    spawn_idx = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_level[0] = 1; p_level[1] = 1;
    p_treas[0] = 0; p_treas[1] = 0;
    start_sector(1);
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_treas[cur_player] = clues_no;
}

static void load_player(int p)
{
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    start_sector(1);
    sync_score();
    draw_field();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    save_player();
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(int reason)
{
    lives--;
    deaths++;
    save_player();
    game_state = 4;
    death_timer = 24;
    box_log(player_x, player_y + 1, 12, 3, COL_ENEMY);
    box_log(player_x, player_y + 5, 12, 3, COL_PICK);
    box_log(player_x, player_y + 9, 12, 3, COL_ENEMY);
    set_msg(reason);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static void after_death(void)
{
    int other = 1 - cur_player;
    if (players_mode == 2 && p_lives[other] > 0)
        load_player(other);
    else if (lives > 0)
        respawn();
    else
        game_over();
}

static void sector_done(void)
{
    cross_no++;
    score += 200 + timer_no;
    level_no++;
    start_sector(1);
    set_msg(7);
    tone_set(90, 9, 8);
    sync_score();
    draw_header();
}

static int overlap(int ax, int ay, int bx, int by,
                   int dx, int dy)
{
    int ddx = ax - bx;
    int ddy = ay - by;
    if (ddx < 0) ddx = -ddx;
    if (ddy < 0) ddy = -ddy;
    if (ddx < dx && ddy < dy)
        return 1;
    return 0;
}

static void kill_enemy(int i, int pts)
{
    guard_state[i] = 0;
    hits_no++;
    sector_kills_no++;
    score += pts;
    if (sector_kills_no >= sector_quota()
        && !exit_open) {
        exit_open = 1;
        set_msg(3);
        tone_set(90, 9, 8);
    } else {
        set_msg(2);
        tone_set(128, 8, 4);
    }
    header2_cache = -30000;
    sync_score();
}

static void use_bomb(void)
{
    int i, dx, dy;
    if (lamp_left <= 0) {
        set_msg(6);
        tone_set(500, 7, 3);
        return;
    }
    lamp_left--;
    reveal_no++;
    set_msg(5);
    ay_noise(12, 9);
    noise_on = 1;
    tone_set(90, 9, 8);
    for (i = 0; i < MAXOPP; i++) {
        if (!guard_state[i]) continue;
        dx = guard_x[i] - player_x;
        dy = guard_y[i] - player_y;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dx < 44 && dy < 44)
            kill_enemy(i, 50);
    }
    header2_cache = -30000;
    draw_header();
    sync_score();
}

static void fire_bullet(void)
{
    if (bullet_state || fire_cool > 0)
        return;
    shots_no++;
    bullet_state = 1;
    bullet_dir = facing_no;
    bullet_x = player_x + 4;
    bullet_y = player_y + 4;
    fire_cool = 10;
    tone_set(170, 7, 2);
    sync_score();
}

static void spawn_pick(void)
{
    int i, tries, cx, cy, active;
    active = 0;
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i]) active++;
    if (active >= 2) return;
    for (i = 0; i < MAXPICK; i++) {
        if (treasure_state[i]) continue;
        for (tries = 0; tries < 12; tries++) {
            cx = (int)(rnd() & 7);
            cy = 1 + (int)(rnd() % 8U);
            if (wall_at_cell(cx, cy)) continue;
            treasure_x[i] = cx * 16 + 4;
            treasure_y[i] = FIELD_Y + cy * 16 + 2;
            treasure_state[i] = 1;
            return;
        }
        return;
    }
}

static void move_entity(int *x, int *y, int dx, int dy)
{
    if (dx != 0 && !entity_blocked(*x + dx, *y))
        *x += dx;
    if (dy != 0 && !entity_blocked(*x, *y + dy))
        *y += dy;
}

static void play_frame(int input)
{
    int held, i, dx, dy, bomb_held;
    held = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) held |= 1;
        if (input & MOVE_RIGHT) held |= 2;
        if (input & MOVE_UP) held |= 4;
        if (input & MOVE_DOWN) held |= 8;
        if (input_fire_joy) held |= 16;
        bomb_held = 0;
        if (input_fire_joy && (input & MOVE_DOWN))
            bomb_held = 1;
    } else {
        if (held_o) held |= 1;
        if (held_p) held |= 2;
        if (held_a) held |= 4;
        if (held_z) held |= 8;
        if (held_m) held |= 16;
        bomb_held = held_b;
    }
    if (bomb_held && !prev_bomb)
        use_bomb();
    prev_bomb = bomb_held;
    /* movimento continuo, direcao do tiro
     * e a ultima direcao andada */
    dx = 0;
    dy = 0;
    if (held & 1) { dx = -2; facing_no = 3; }
    if (held & 2) { dx = 2; facing_no = 1; }
    if (held & 4) { dy = -2; facing_no = 0; }
    if (held & 8) { dy = 2; facing_no = 2; }
    if (dx != 0 && dy != 0)
        dy = 0;
    move_entity(&player_x, &player_y, dx, dy);
    if (fire_cool > 0) fire_cool--;
    if (held & 16)
        fire_bullet();
    /* tiro anda e acerta parede/invasor */
    if (bullet_state) {
        if (bullet_dir == 0) bullet_y -= 4;
        else if (bullet_dir == 1) bullet_x += 4;
        else if (bullet_dir == 2) bullet_y += 4;
        else bullet_x -= 4;
        if (bullet_x < 0 || bullet_x > 124
            || bullet_y < FIELD_Y || bullet_y > 176
            || entity_blocked(bullet_x - 4, bullet_y - 4)) {
            bullet_state = 0;
        } else {
            for (i = 0; i < MAXOPP; i++)
                if (guard_state[i]
                    && overlap(bullet_x, bullet_y,
                               guard_x[i] + 4,
                               guard_y[i] + 4, 8, 8)) {
                    bullet_state = 0;
                    kill_enemy(i, 100);
                    break;
                }
        }
    }
    /* nascimento de invasores e cristais */
    if ((int)(ticks - spawn_deadline) >= 0) {
        spawn_enemy();
        spawn_deadline = ticks
            + (unsigned int)(1250 - skill_mode * 120
                             - level_no * 40);
        if ((int)(spawn_deadline - ticks) < 600)
            spawn_deadline = ticks + 600U;
    }
    if ((int)(ticks - pick_deadline) >= 0) {
        spawn_pick();
        pick_deadline = ticks + 4200U;
    }
    /* invasores perseguem o defensor */
    for (i = 0; i < MAXOPP; i++) {
        int ex, ey, mx, my, ox, oy;
        if (!guard_state[i]) continue;
        if (skill_mode == 1
            && ((frame_no + i) % 3) != 0)
            continue;
        if (skill_mode == 2 && ((frame_no + i) & 1))
            continue;
        ex = player_x - guard_x[i];
        ey = player_y - guard_y[i];
        mx = 0;
        my = 0;
        if (ex > 1) mx = 1;
        else if (ex < -1) mx = -1;
        if (ey > 1) my = 1;
        else if (ey < -1) my = -1;
        ox = guard_x[i];
        oy = guard_y[i];
        if ((ex < 0 ? -ex : ex) >= (ey < 0 ? -ey : ey)) {
            move_entity(&guard_x[i], &guard_y[i], mx, 0);
            if (guard_x[i] == ox)
                move_entity(&guard_x[i], &guard_y[i], 0, my);
        } else {
            move_entity(&guard_x[i], &guard_y[i], 0, my);
            if (guard_y[i] == oy)
                move_entity(&guard_x[i], &guard_y[i], mx, 0);
        }
        if (guard_x[i] == ox && guard_y[i] == oy) {
            int dir = ((frame_no >> 4) + i) & 3;
            if (dir == 0)
                move_entity(&guard_x[i], &guard_y[i], 0, -1);
            else if (dir == 1)
                move_entity(&guard_x[i], &guard_y[i], 1, 0);
            else if (dir == 2)
                move_entity(&guard_x[i], &guard_y[i], 0, 1);
            else
                move_entity(&guard_x[i], &guard_y[i], -1, 0);
        }
    }
    /* contato, cristal e portal */
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]
            && overlap(player_x, player_y,
                       guard_x[i], guard_y[i], 10, 10)) {
            die(1);
            return;
        }
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i]
            && overlap(player_x, player_y,
                       treasure_x[i], treasure_y[i],
                       11, 13)) {
            treasure_state[i] = 0;
            clues_no++;
            timer_no += 5;
            score += 25;
            set_msg(8);
            tone_set(170, 8, 4);
            header2_cache = -30000;
        }
    if (exit_open
        && overlap(player_x, player_y,
                   PORTAL_X, PORTAL_Y, 10, 10)) {
        sector_done();
        return;
    }
    erase_entities();
    draw_walls_near(prev_px, prev_py);
    for (i = 0; i < MAXOPP; i++)
        if (prev_ostate[i])
            draw_walls_near(prev_ox[i], prev_oy[i]);
    for (i = 0; i < MAXPICK; i++)
        if (prev_tstate[i])
            draw_walls_near(prev_tx[i], prev_ty[i]);
    draw_entities();
    save_prev();
    draw_header();
    draw_msg();
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no--;
        timer_deadline += 368U;
        if (timer_no <= 0) {
            timer_no = 0;
            die(4);
            return;
        }
        draw_header();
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
    int i;
    round_no = 9101;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 83;
    reveal_no = 0;
    lamp_left = 3;
    phase_no = 1;
    kills_no = 0;
    quota_no = 5;
    treasure_left = 5;
    dist_no = 0;
    speed_no = 2;
    player_x = PLAYER_START_X;
    player_y = PLAYER_START_Y;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = gate_x[i];
        guard_y[i] = gate_y[i];
        guard_state[i] = 0;
    }
    treasure_x[0] = 62;
    treasure_y[0] = 40;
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
                if (skill_mode > 3) skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                play_frame(input);
        } else if (game_state == 4) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                death_timer--;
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
                if (death_timer <= 0)
                    after_death();
            }
        }
        frame_wait();
    }
    return 0;
}
