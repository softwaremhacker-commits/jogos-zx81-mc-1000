/*
 * HAMMURABI ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Anno
 * 117: Pax Romana (2025, PC/PS5/Xbox
 * Series X|S), sem edicao ZX81. O
 * substituto e HAMMURABI, classico de
 * gestao de cidade antiga com edicao
 * ZX81 16K (Creative Computing; tambem
 * em pacote de jogos ZX81 da era).
 * Slug "hammurabi" ausente dos 376
 * titulos do repositorio e reservado
 * na sequencia 95. Recriacao original,
 * sem ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: reinado de
 * 10 anos, menu com cursor (terra,
 * comida, plantio, confirmar), preco
 * da terra 17-26, colheita 1-5 por
 * acre conforme nivel, ratos, peste,
 * fome (mais de 45% famintos derruba
 * o rei), imigracao, recorde, tres
 * niveis (A no titulo) e dois
 * jogadores alternando o reinado
 * inteiro (2 no titulo).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 95, conjunto ZX 81 - MC 1000.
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
/* CG6: grama verde, faixa amarela,
 * pista azul, carro vermelho */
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
/* ---------------- o jogo: HAMMURABI ----------------
 * Gestao da cidade antiga em 10 anos.
 * Adaptacoes declaradas no cabecalho. */
#if defined(SG6)
#define COL_BG     4
#define COL_SUN    1
#define COL_CITY   3
#define COL_FIELD  0
#define COL_DARK   4
#define COL_LIGHT  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_SUN    0
#define COL_CITY   0
#define COL_FIELD  0
#define COL_DARK   0
#define COL_LIGHT  1
#else
/* CG6: ceu azul, sol e texto amarelos,
 * cidade vermelha, campo verde */
#define COL_BG     2
#define COL_SUN    1
#define COL_CITY   3
#define COL_FIELD  0
#define COL_DARK   2
#define COL_LIGHT  1
#endif

#define MAXOPP 32
#define MAXPICK 6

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
int treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
int guard_state[MAXOPP];
int guard_speed[MAXOPP];
unsigned char maze_cells[128];
/* estado do reinado (legivel no smoke) */
int year_no, pop_no, acres_no, grain_no;
int price_no, delta_no, feed_no, plant_no;
int cursor_no, last_harvest, last_rats;
int last_starved, last_imm, plague_no;
static int header_cache, header2_cache, msg_cache;
static int tone_timer, noise_on;
static int prev_held;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;
static int move_cd;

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

static int rating(void)
{
    int r = pop_no * 2 + acres_no / 2
        + grain_no / 10;
    if (r < 0) r = 0;
    if (r > 9999) r = 9999;
    return r;
}

static void sync_score(void)
{
    int i, planted;
    score = (unsigned int)rating();
    if (score > hi_score)
        hi_score = score;
    round_no = 9500 + year_no;
    level_no = year_no;
    lives = 11 - year_no;
    if (lives < 0) lives = 0;
    time_left = lives;
    quota_no = 10;
    enemy_no = pop_no;
    guard_no = acres_no / 10;
    treasure_left = grain_no / 10;
    treasure_got = last_harvest / 10;
    lamp_left = feed_no / 10;
    exit_open = plague_no;
    exit_x = price_no;
    exit_y = year_no;
    target_x = cursor_no;
    target_y = price_no;
    cell_x = cursor_no;
    cell_y = cursor_no;
    player_x = cursor_no;
    player_y = year_no;
    facing_no = skill_mode;
    kills_no = deaths;
    dist_no = acres_no;
    scroll_no = grain_no;
    speed_no = pop_no;
    planted = plant_no / 32;
    if (planted > MAXOPP) planted = MAXOPP;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 8 + (i & 7) * 14;
        guard_y[i] = 64 + (i >> 3) * 4;
        guard_speed[i] = 1;
        guard_state[i] = i < planted ? 1 : 0;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 12 + i * 18;
        treasure_y[i] = 56;
        treasure_state[i] = pop_no > i * 25 ? 1 : 0;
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

/* zigurate, casas, sol e trigo plantado */
static void draw_scene(void)
{
    int i, stalks;
    box_log(0, 32, 128, 48, COL_BG);
    box_log(104, 34, 12, 10, COL_SUN);
    box_log(108, 32, 4, 14, COL_SUN);
    /* zigurate em degraus */
    box_log(8, 68, 36, 8, COL_CITY);
    box_log(13, 60, 26, 8, COL_CITY);
    box_log(18, 52, 16, 8, COL_CITY);
    box_log(22, 44, 8, 8, COL_CITY);
    box_log(24, 38, 4, 6, COL_LIGHT);
    box_log(24, 62, 4, 6, COL_BG);
    /* casas conforme a populacao */
    for (i = 0; i < 4; i++)
        if (pop_no > i * 30) {
            box_log(52 + i * 14, 62, 10, 10,
                    COL_CITY);
            box_log(50 + i * 14, 58, 14, 4,
                    COL_LIGHT);
            box_log(55 + i * 14, 66, 3, 6,
                    COL_BG);
        }
    /* chao e trigo conforme o plantio */
    box_log(0, 76, 128, 4, COL_FIELD);
    stalks = plant_no / 50;
    if (stalks > 20) stalks = 20;
    for (i = 0; i < stalks; i++) {
        box_log(4 + i * 6, 70, 2, 6, COL_FIELD);
        box_log(3 + i * 6, 68, 4, 3, COL_SUN);
    }
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "ANO ", year_no);
    pair(buf, "/10 P", pop_no);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "T", acres_no);
    pair(buf, " G", grain_no);
    pair(buf, " P", price_no);
    panel_line(1, buf, C_ACC);
}

static void draw_report(void)
{
    char buf[40];
    buf[0] = 0;
    if (hits_no == 0) {
        scat(buf, "GOVERNE A CIDADE");
        panel_line(5, buf, C_ACC);
        panel_line(11, "10 ANOS DE REINO",
                   C_TXT);
        return;
    }
    pair(buf, "COLHEITA ", last_harvest);
    panel_line(5, buf, C_ACC);
    buf[0] = 0;
    if (plague_no)
        scat(buf, "PESTE! POVO /2");
    else if (last_starved > 0) {
        pair(buf, "RATOS", last_rats);
        pair(buf, " FOME", last_starved);
    } else {
        pair(buf, "RATOS", last_rats);
        pair(buf, " NOVOS", last_imm);
    }
    panel_line(11, buf, C_TXT);
}

static void menu_line(int row, const char *label,
                      int v, int show_v)
{
    char buf[40];
    buf[0] = 0;
    scat(buf, cursor_no == row ? ">" : " ");
    scat(buf, label);
    if (show_v) {
        if (v > 0 && row == 0)
            scat(buf, " +");
        else
            scat(buf, " ");
        pair(buf, "", v);
    }
    panel_line(6 + row, buf,
               cursor_no == row ? C_ACC : C_TXT);
}

static void draw_menu(void)
{
    menu_line(0, "TERRA", delta_no, 1);
    menu_line(1, "COMIDA", feed_no, 1);
    menu_line(2, "PLANTIO", plant_no, 1);
    menu_line(3, "CONFIRMAR ANO", 0, 0);
    panel_line(10, "O P AJUSTA M OK", C_TXT);
}

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_header();
    draw_scene();
    draw_report();
    draw_menu();
    sync_score();
}

static void draw_title(void)
{
    static const char *const ls[6] = {"HAMMURABI",
        "ZX81 16K", "GOVERNE A CIDADE",
        "10 ANOS DE REINO", "GRAO TERRA POVO",
        "M OU FOGO"};
    char buf[36];
    clear_screen();
    pop_no = 100;
    plant_no = 800;
    draw_scene();
    panel_lines(ls, 6, 5);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "GOVERNE 10 ANOS", "A Z ESCOLHE",
        "O P AJUSTA", "M CONFIRMA ANO",
        "20 GRAOS PESSOA", "10 ACRES PESSOA",
        "RATOS PESTE FOME"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene();
    panel_line(5, end_reason == 2 ?
               "REI DERRUBADO!" : "FIM DO REINADO",
               C_ACC);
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
    pair(buf, "POVO ", pop_no);
    pair(buf, " TERRA ", acres_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, end_reason == 2 ? "FOME DEMAIS" :
               score >= 1300 ? "REI SABIO!" :
               score >= 900 ? "BOM GOVERNO" :
               "TREINE MAIS", C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void new_year_defaults(void)
{
    int cap;
    price_no = 17 + (int)(rnd() % 10U);
    delta_no = 0;
    cursor_no = 0;
    /* padrao reserva um terco p/ semente */
    feed_no = pop_no * 20;
    if (feed_no > grain_no * 2 / 3)
        feed_no = grain_no * 2 / 3;
    cap = acres_no;
    if (cap > pop_no * 10)
        cap = pop_no * 10;
    if (cap > grain_no - feed_no)
        cap = grain_no - feed_no;
    if (cap < 0)
        cap = 0;
    plant_no = cap;
}

static void start_reign(void)
{
    year_no = 1;
    pop_no = 100;
    acres_no = 1000;
    grain_no = 3000;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    last_harvest = 0;
    last_rats = 0;
    last_starved = 0;
    last_imm = 0;
    plague_no = 0;
    phase_no = 0;
    prev_held = 0;
    move_cd = 0;
    new_year_defaults();
    game_state = 2;
    sync_score();
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(95082 + frame_no * 97 +
                               games * 7919);
    (void)rnd();
    end_reason = 0;
    clues_no = 0;
    reveal_no = 0;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 0; p_lives[1] = 0;
    p_level[0] = 0; p_level[1] = 0;
    p_treas[0] = 0; p_treas[1] = 0;
    start_reign();
    sfx_flag();
}

static void game_over(void)
{
    int other = 1 - cur_player;
    sync_score();
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = pop_no;
    p_level[cur_player] = hits_no;
    p_treas[cur_player] = 1;
    if (players_mode == 2 && !p_treas[other]) {
        cur_player = other;
        start_reign();
        return;
    }
    game_state = 5;
    sync_score();
    draw_game_over();
    if (end_reason == 2)
        sfx_bad();
    else
        sfx_fanfare();
}

static void confirm_year(void)
{
    int yield_no, fed, rat_pct;
    shots_no++;
    /* terra: compra (+) ou venda (-) */
    if (delta_no > 0) {
        int cost = delta_no * price_no;
        if (cost > grain_no) {
            delta_no = grain_no / price_no;
            cost = delta_no * price_no;
        }
        grain_no -= cost;
        acres_no += delta_no;
    } else if (delta_no < 0) {
        if (-delta_no > acres_no)
            delta_no = -acres_no;
        grain_no += (-delta_no) * price_no;
        acres_no += delta_no;
    }
    if (acres_no > 2500)
        acres_no = 2500;
    /* comida e semente cabem no celeiro */
    if (feed_no > grain_no)
        feed_no = grain_no;
    if (feed_no < 0)
        feed_no = 0;
    if (plant_no > grain_no - feed_no)
        plant_no = grain_no - feed_no;
    if (plant_no > acres_no)
        plant_no = acres_no;
    if (plant_no > pop_no * 10)
        plant_no = pop_no * 10;
    if (plant_no < 0)
        plant_no = 0;
    grain_no -= feed_no;
    grain_no -= plant_no;
    /* colheita conforme o nivel */
    if (skill_mode == 1)
        yield_no = 3 + (int)(rnd() % 3U);
    else if (skill_mode == 3)
        yield_no = 1 + (int)(rnd() % 4U);
    else
        yield_no = 1 + (int)(rnd() % 5U);
    last_harvest = plant_no * yield_no;
    grain_no += last_harvest;
    /* ratos no celeiro */
    rat_pct = (int)(rnd() %
                    (unsigned int)(skill_mode * 4));
    last_rats = grain_no * rat_pct / 100;
    grain_no -= last_rats;
    if (grain_no > 9000)
        grain_no = 9000;
    if (grain_no < 0)
        grain_no = 0;
    /* fome */
    fed = feed_no / 20;
    last_starved = 0;
    if (fed < pop_no)
        last_starved = pop_no - fed;
    deaths += last_starved;
    hits_no++;
    if (last_starved * 100 > pop_no * 45) {
        pop_no -= last_starved;
        if (pop_no < 0)
            pop_no = 0;
        phase_no = 1;
        end_reason = 2;
        sync_score();
        game_over();
        return;
    }
    pop_no -= last_starved;
    /* imigracao se ninguem passou fome */
    last_imm = 0;
    if (last_starved == 0) {
        last_imm = 1 + (int)(rnd() % 5U)
            + acres_no / 1000;
        if (last_imm > 10)
            last_imm = 10;
        pop_no += last_imm;
        cross_no += last_imm;
    }
    /* peste */
    plague_no = 0;
    if ((int)(rnd() % 100U) < skill_mode * 5) {
        plague_no = 1;
        deaths += pop_no / 2;
        pop_no = pop_no / 2;
    }
    if (pop_no > 500)
        pop_no = 500;
    if (pop_no <= 0) {
        pop_no = 0;
        phase_no = 1;
        end_reason = 2;
        sync_score();
        game_over();
        return;
    }
    year_no++;
    sync_score();
    if (year_no > 10) {
        year_no = 10;
        clues_no++;
        end_reason = 1;
        sync_score();
        game_over();
        return;
    }
    new_year_defaults();
    sync_score();
    draw_field();
    tone_set(140, 9, 5);
}

static void adjust(int dir)
{
    reveal_no++;
    if (cursor_no == 0) {
        delta_no += dir * 10;
        if (delta_no < -acres_no)
            delta_no = -acres_no;
        if (delta_no > 500)
            delta_no = 500;
    } else if (cursor_no == 1) {
        feed_no += dir * 50;
        if (feed_no < 0)
            feed_no = 0;
        if (feed_no > grain_no)
            feed_no = grain_no;
    } else if (cursor_no == 2) {
        int cap = acres_no;
        if (cap > pop_no * 10)
            cap = pop_no * 10;
        plant_no += dir * 50;
        if (plant_no < 0)
            plant_no = 0;
        if (plant_no > cap)
            plant_no = cap;
    }
    sync_score();
    draw_menu();
    if (cursor_no == 2) {
        draw_scene();
        draw_report();
    }
}

static void play_frame(int input)
{
    int held, edge;
    held = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) held |= 1;
        if (input & MOVE_RIGHT) held |= 2;
        if (input & MOVE_UP) held |= 4;
        if (input & MOVE_DOWN) held |= 8;
        if (input_fire_joy) held |= 16;
    } else {
        if (held_o) held |= 1;
        if (held_p) held |= 2;
        if (held_a) held |= 4;
        if (held_z) held |= 8;
        if (held_m) held |= 16;
    }
    edge = held & ~prev_held;
    prev_held = held;
    if (edge & 4) {
        cursor_no--;
        if (cursor_no < 0)
            cursor_no = 0;
        sync_score();
        draw_menu();
    }
    if (edge & 8) {
        cursor_no++;
        if (cursor_no > 3)
            cursor_no = 3;
        sync_score();
        draw_menu();
    }
    if (move_cd > 0)
        move_cd--;
    if ((held & 3) && move_cd == 0
        && cursor_no < 3) {
        adjust((held & 2) ? 1 : -1);
        move_cd = 5;
    }
    if (edge & 16) {
        if (cursor_no < 3) {
            cursor_no++;
            sync_score();
            draw_menu();
        } else
            confirm_year();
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
    round_no = 9501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    year_no = 1;
    pop_no = 100;
    acres_no = 1000;
    grain_no = 3000;
    price_no = 20;
    delta_no = 0;
    feed_no = 2000;
    plant_no = 800;
    cursor_no = 0;
    lives = 10;
    level_no = 1;
    quota_no = 10;
    clues_no = 0;
    hits_no = 0;
    shots_no = 0;
    phase_no = 0;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 8 + (i & 7) * 14;
        guard_y[i] = 64 + (i >> 3) * 4;
        guard_speed[i] = 1;
        guard_state[i] = 1;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 12 + i * 18;
        treasure_y[i] = 56;
        treasure_state[i] = 1;
    }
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
                if (skill_mode > 3) skill_mode = 1;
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
