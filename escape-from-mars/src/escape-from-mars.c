/*
 * ESCAPE FROM MARS ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Escape
 * from Tarkov (Battlestate Games,
 * Windows; alfa 2016, 1.0 em 2025),
 * sem edicao ZX81. O substituto e
 * ESCAPE FROM MARS, classico ZX81 16K
 * da Aardvark (Rodger Olsen): nave
 * caida em Marte, explorar a cidade,
 * reparar a nave e fugir. Slug
 * "escape-from-mars" ausente dos 376
 * titulos do repositorio e da
 * sequencia 95, reservado nela.
 * Recriacao original, sem ROM, codigo
 * ou arte copiados: aventura de acao
 * vista de cima - colete as 6 pecas
 * (injetor, tubo, grao, agua, garrafa
 * de oxigenio e isqueiro, do enredo
 * original), desvie ou atire nos
 * marcianos, cuide do oxigenio e
 * volte a nave para extrair; cada
 * fuga sobe o nivel. Adaptacoes:
 * recorde, 3 habilidades (A no titulo)
 * e 2 jogadores alternando a partida
 * inteira (tecla 2 no titulo).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 95, conjunto ZX 81 - MC 1000.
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
/* CG6: solo vermelho de Marte,
 * texto amarelo, acento verde */
#define C_BG      3
#define C_TXT     1
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     3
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
    ld      (hl), 0xFF  /* solo vermelho CG6 */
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
/* ---------------- o jogo: ESCAPE FROM MARS ----------------
 * Cidade marciana vista de cima: 6 pecas,
 * marcianos em patrulha, oxigenio e a nave
 * como ponto de extracao. */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAYER 1
#define COL_WALL   3
#define COL_ITEM   2
#define COL_MART   0
#define COL_SHIP   1
#define COL_BEAM   1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_PLAYER 0
#define COL_WALL   0
#define COL_ITEM   0
#define COL_MART   0
#define COL_SHIP   0
#define COL_BEAM   0
#else
/* CG6: solo vermelho, astronauta amarelo,
 * predios azuis, itens amarelos,
 * marcianos verdes, nave amarela */
#define COL_BG     3
#define COL_PLAYER 1
#define COL_WALL   2
#define COL_ITEM   1
#define COL_MART   0
#define COL_SHIP   1
#define COL_BEAM   1
#endif

#define MAXOPP 6
#define MAXPICK 6
#define NWALL 8
#define FIELD_TOP 24
#define FIELD_BOT 176
#define SHIP_X 54
#define SHIP_Y 160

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
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;
static int move_cd, guard_cd, crack_cd;
static int face_dx, face_dy;
static int ball_cx, ball_cy, ball_dx, ball_dy, ball_cd;
static int keeper_cd, grace_no;
static int oxygen_no, got_no, mart_no;
static int guard_dx[MAXOPP], guard_dy[MAXOPP];
static int guard_lo[MAXOPP], guard_hi[MAXOPP];
static int guard_respawn[MAXOPP];
static int prev_px, prev_py;
static int prev_gx[MAXOPP], prev_gy[MAXOPP];
static int beam_on, beam_x2, beam_y2, prev_beam;

static const int wall_x[NWALL] =
    {16, 88, 16, 88, 52, 16, 88, 52};
static const int wall_y[NWALL] =
    {44, 44, 92, 92, 68, 140, 140, 116};
static const char *const item_name[MAXPICK] =
    {"INJETOR!", "TUBO!", "GRAO!",
     "AGUA!", "OXIGENIO!", "ISQUEIRO!"};
static const int item_pos[12][2] = {
    {8, 28}, {112, 28}, {8, 76}, {112, 76},
    {60, 28}, {8, 124}, {112, 124}, {60, 100},
    {36, 28}, {84, 124}, {36, 124}, {84, 28}
};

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

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9500 + level_no;
    guard_no = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            guard_no++;
    enemy_no = guard_no;
    time_left = oxygen_no / 30;
    treasure_got = got_no;
    treasure_left = MAXPICK - got_no;
    lamp_left = lives;
    exit_open = (got_no >= MAXPICK) ? 1 : 0;
    exit_x = SHIP_X;
    exit_y = SHIP_Y;
    target_x = ball_cx;
    target_y = ball_cy;
    cell_x = player_x / 8;
    cell_y = player_y / 8;
    facing_no = face_dx + face_dy * 3 + 4;
    kills_no = hits_no;
    dist_no = oxygen_no;
    scroll_no = mart_no;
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
    int code = (int)score + (int)hi_score * 3;
    int code2 = level_no * 101 + lives * 17
        + got_no * 7 + (oxygen_no / 30) * 1009
        + cur_player * 100000;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " R", (int)hi_score);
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
        pair(buf, "V", lives);
        pair(buf, " NIV", level_no);
        pair(buf, " PECAS ", got_no);
        pair(buf, "/6 O2 ", oxygen_no / 30);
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
    if (msg_id >= 10 && msg_id < 10 + MAXPICK) {
        scat(buf, "PECA: ");
        scat(buf, item_name[msg_id - 10]);
    } else if (msg_id == 1)
        scat(buf, "MARCIANO! PERDEU VIDA");
    else if (msg_id == 2)
        scat(buf, "ESCAPOU! BONUS 300");
    else if (msg_id == 3)
        scat(buf, "SEM OXIGENIO!");
    else if (msg_id == 4)
        scat(buf, "TODAS AS PECAS! A NAVE!");
    else if (msg_id == 5)
        scat(buf, "MARCIANO ABATIDO +50");
    else
        scat(buf, "COLETE 6 PECAS E FUJA");
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_walls(void)
{
    int i;
    for (i = 0; i < NWALL; i++) {
        box_log(wall_x[i], wall_y[i], 24, 12, COL_WALL);
        box_log(wall_x[i] + 4, wall_y[i] + 3, 4, 3, COL_BG);
        box_log(wall_x[i] + 14, wall_y[i] + 3, 4, 3, COL_BG);
    }
}

static void draw_ship(void)
{
    box_log(SHIP_X + 8, SHIP_Y, 4, 4, COL_SHIP);
    box_log(SHIP_X + 4, SHIP_Y + 4, 12, 5, COL_SHIP);
    box_log(SHIP_X, SHIP_Y + 9, 20, 4, COL_SHIP);
    box_log(SHIP_X + 8, SHIP_Y + 5, 4, 3, COL_BG);
}

static void draw_item(int i)
{
    int x = treasure_x[i], y = treasure_y[i];
    if (!treasure_state[i])
        return;
    box_log(x + 2, y, 4, 2, COL_ITEM);
    box_log(x, y + 2, 8, 5, COL_ITEM);
    box_log(x + 3, y + 3, 2, 3, COL_BG);
}

static void draw_items(void)
{
    int i;
    for (i = 0; i < MAXPICK; i++)
        draw_item(i);
}

static void draw_player_at(int x, int y)
{
    box_log(x + 2, y, 4, 3, COL_PLAYER);
    box_log(x + 1, y + 3, 6, 4, COL_PLAYER);
    box_log(x, y + 7, 3, 2, COL_PLAYER);
    box_log(x + 5, y + 7, 3, 2, COL_PLAYER);
    box_log(x + 3, y + 1, 2, 1, COL_BG);
}

static void draw_mart_at(int x, int y)
{
    box_log(x + 1, y, 2, 2, COL_MART);
    box_log(x + 5, y, 2, 2, COL_MART);
    box_log(x, y + 2, 8, 4, COL_MART);
    box_log(x + 1, y + 3, 2, 2, COL_BG);
    box_log(x + 5, y + 3, 2, 2, COL_BG);
    box_log(x + 1, y + 6, 2, 3, COL_MART);
    box_log(x + 5, y + 6, 2, 3, COL_MART);
}

static void save_prev(void)
{
    int i;
    prev_px = player_x;
    prev_py = player_y;
    for (i = 0; i < MAXOPP; i++) {
        prev_gx[i] = guard_x[i];
        prev_gy[i] = guard_y[i];
    }
    prev_beam = beam_on;
}

static void draw_beam(void)
{
    int x, y, i;
    if (!beam_on)
        return;
    x = ball_cx;
    y = ball_cy;
    for (i = 0; i < 28; i++) {
        if (x < 0 || x > 126 || y < FIELD_TOP
            || y > FIELD_BOT - 2)
            break;
        box_log(x, y, 2, 2, COL_BEAM);
        x += ball_dx * 2;
        y += ball_dy * 2;
        if (x == beam_x2 && y == beam_y2)
            break;
    }
}

static void draw_entities(void)
{
    int i;
#ifdef SG6
    draw_walls();
#endif
    draw_items();
    draw_ship();
    draw_beam();
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_mart_at(guard_x[i], guard_y[i]);
    if (grace_no == 0 || (frame_no & 4))
        draw_player_at(player_x, player_y);
}

static void erase_entities(void)
{
    int i;
    if (prev_beam) {
        int x0 = ball_cx - 58, y0 = ball_cy - 58;
        if (x0 < 0) x0 = 0;
        if (y0 < FIELD_TOP) y0 = FIELD_TOP;
        box_log(x0, ball_cy - 2, 128 - x0, 6, COL_BG);
        box_log(ball_cx - 2, y0, 6, FIELD_BOT - y0, COL_BG);
        draw_walls();
    }
    /* SG6: sprite ocupa 3 fileiras de blocos,
     * apagar 12 de altura; nos outros modos 9
     * para nao morder o predio de baixo */
    for (i = 0; i < MAXOPP; i++)
#ifdef SG6
        box_log(prev_gx[i], prev_gy[i], 8, 12, COL_BG);
#else
        box_log(prev_gx[i], prev_gy[i], 8, 9, COL_BG);
#endif
#ifdef SG6
    box_log(prev_px, prev_py, 8, 12, COL_BG);
#else
    box_log(prev_px, prev_py, 8, 9, COL_BG);
#endif
}

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_walls();
    sync_score();
    draw_entities();
    save_prev();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_mart_at(16 + i * 28, 6);
    draw_player_at(28, 28);
    for (i = 0; i < 3; i++) {
        treasure_x[i] = 52 + i * 20;
        treasure_y[i] = 28;
        treasure_state[i] = 1;
        draw_item(i);
    }
}

static void draw_title(void)
{
    static const char *const ls[6] = {"ESCAPE",
        "FROM MARS", "ZX81 AARDVARK",
        "COLETE 6 PECAS", "VOLTE A NAVE",
        "M OU FOGO"};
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
        "O P A Z MOVE", "M ATIRA NO RUMO",
        "6 PECAS DA NAVE", "CUIDE DO O2",
        "MARCIANO TIRA VIDA",
        "COMPLETO VOLTE A NAVE",
        "FUGA VALE 300"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA FUGA!", C_ACC);
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
    }
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FUGAS ", clues_no);
    pair(buf, " ABATES ", hits_no);
    panel_line(6, buf, C_TXT);
    panel_line(7, clues_no > 0 ? "VOCE ESCAPOU!" :
               "PRESO EM MARTE", C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void setup_level(void)
{
    int i, off;
    off = (level_no - 1) * 3;
    got_no = 0;
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = item_pos[(i * 2 + off) % 12][0];
        treasure_y[i] = item_pos[(i * 2 + off) % 12][1];
        treasure_state[i] = 1;
    }
    mart_no = skill_mode + 2 + level_no - 1;
    if (mart_no > MAXOPP) mart_no = MAXOPP;
    for (i = 0; i < MAXOPP; i++) {
        guard_state[i] = (i < mart_no) ? 1 : 0;
        guard_respawn[i] = 0;
        guard_speed[i] = 1;
        if (i == 0) {
            guard_x[i] = 8; guard_y[i] = 60;
            guard_dx[i] = 1; guard_dy[i] = 0;
            guard_lo[i] = 4; guard_hi[i] = 112;
        } else if (i == 1) {
            guard_x[i] = 112; guard_y[i] = 108;
            guard_dx[i] = -1; guard_dy[i] = 0;
            guard_lo[i] = 4; guard_hi[i] = 112;
        } else if (i == 2) {
            guard_x[i] = 44; guard_y[i] = 28;
            guard_dx[i] = 0; guard_dy[i] = 1;
            guard_lo[i] = 26; guard_hi[i] = 148;
        } else if (i == 3) {
            guard_x[i] = 76; guard_y[i] = 148;
            guard_dx[i] = 0; guard_dy[i] = -1;
            guard_lo[i] = 26; guard_hi[i] = 148;
        } else if (i == 4) {
            guard_x[i] = 60; guard_y[i] = 82;
            guard_dx[i] = 1; guard_dy[i] = 0;
            guard_lo[i] = 4; guard_hi[i] = 112;
        } else {
            guard_x[i] = 8; guard_y[i] = 130;
            guard_dx[i] = 1; guard_dy[i] = 0;
            guard_lo[i] = 4; guard_hi[i] = 112;
        }
    }
    oxygen_no = 1500 - skill_mode * 150
        - (level_no - 1) * 60;
    if (oxygen_no < 750) oxygen_no = 750;
    player_x = 60;
    player_y = 146;
    face_dx = 0;
    face_dy = -1;
    beam_on = 0;
    phase_no = 0;
    crack_cd = 0;
    grace_no = 60;
    guard_cd = 0;
}

static void start_game(void)
{
    move_cd = 0;
    prev_held = 0;
    setup_level();
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(95082 + frame_no * 97 +
                               games * 7919);
    (void)rnd();
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    clues_no = 0;
    quota_no = MAXPICK;
    reveal_no = 0;
    lives = 3;
    level_no = 1;
    timer_no = MAXPICK;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_level[0] = 1; p_level[1] = 1;
    p_treas[0] = 0; p_treas[1] = 0;
    start_game();
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_treas[cur_player] = 1;
}

static void game_over(void)
{
    int other = 1 - cur_player;
    save_player();
    if (players_mode == 2 && !p_treas[other]) {
        cur_player = other;
        score = 0;
        deaths = 0;
        clues_no = 0;
        hits_no = 0;
        cross_no = 0;
        level_no = 1;
        lives = 3;
        start_game();
        set_msg(0);
        return;
    }
    end_reason = 1;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void player_hit(int why)
{
    lives--;
    deaths++;
    beam_on = 0;
    phase_no = 0;
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 16);
    sync_score();
    header2_cache = -30000;
    draw_header();
    if (lives <= 0) {
        game_over();
        return;
    }
    player_x = 60;
    player_y = 146;
    grace_no = 90;
    if (oxygen_no < 600)
        oxygen_no = 600;
    set_msg(why);
    draw_field();
    set_msg(why);
}

static void escape_level(void)
{
    clues_no++;
    cross_no++;
    score += 300 + oxygen_no / 30;
    level_no++;
    tone_set(90, 9, 10);
    setup_level();
    draw_field();
    set_msg(2);
    sync_score();
}

static int hit_wall(int x, int y)
{
    int i;
    if (x < 2 || x > 118 || y < FIELD_TOP
        || y > FIELD_BOT - 9)
        return 1;
    for (i = 0; i < NWALL; i++)
        if (x + 8 > wall_x[i] && x < wall_x[i] + 24
            && y + 9 > wall_y[i] && y < wall_y[i] + 12)
            return 1;
    return 0;
}

static void shoot(void)
{
    int i, best, bd, d, gx, gy;
    if (crack_cd > 0)
        return;
    shots_no++;
    crack_cd = 14;
    ball_dx = face_dx;
    ball_dy = face_dy;
    ball_cx = player_x + 3 + ball_dx * 6;
    ball_cy = player_y + 4 + ball_dy * 6;
    beam_x2 = ball_cx + ball_dx * 56;
    beam_y2 = ball_cy + ball_dy * 56;
    beam_on = 5;
    phase_no = 1;
    tone_set(200, 9, 4);
    best = -1;
    bd = 999;
    for (i = 0; i < MAXOPP; i++) {
        if (!guard_state[i])
            continue;
        gx = guard_x[i] + 4;
        gy = guard_y[i] + 4;
        d = -1;
        if (ball_dx > 0 && gx > player_x
            && gy >= player_y - 2 && gy <= player_y + 11)
            d = gx - player_x;
        if (ball_dx < 0 && gx < player_x
            && gy >= player_y - 2 && gy <= player_y + 11)
            d = player_x - gx;
        if (ball_dy > 0 && gy > player_y
            && gx >= player_x - 2 && gx <= player_x + 10)
            d = gy - player_y;
        if (ball_dy < 0 && gy < player_y
            && gx >= player_x - 2 && gx <= player_x + 10)
            d = player_y - gy;
        if (d > 0 && d <= 60 && d < bd) {
            bd = d;
            best = i;
        }
    }
    if (best >= 0) {
        guard_state[best] = 0;
        guard_respawn[best] = 450;
        box_log(guard_x[best], guard_y[best], 8, 9, COL_BG);
        hits_no++;
        score += 50;
        beam_x2 = ball_cx + ball_dx * bd;
        beam_y2 = ball_cy + ball_dy * bd;
        set_msg(5);
        tone_set(140, 9, 5);
        sync_score();
        header_cache = -30000;
        draw_header();
    }
}

static void mart_step(void)
{
    int i, interval;
    interval = 8 - skill_mode - (level_no - 1);
    if (interval < 2) interval = 2;
    guard_cd++;
    for (i = 0; i < MAXOPP; i++) {
        if (!guard_state[i] && guard_respawn[i] > 0) {
            guard_respawn[i]--;
            if (guard_respawn[i] == 0 && i < mart_no)
                guard_state[i] = 1;
        }
    }
    if (guard_cd < interval)
        return;
    guard_cd = 0;
    for (i = 0; i < MAXOPP; i++) {
        if (!guard_state[i])
            continue;
        guard_x[i] += guard_dx[i] * 2;
        guard_y[i] += guard_dy[i] * 2;
        if (guard_dx[i] > 0 && guard_x[i] >= guard_hi[i])
            guard_dx[i] = -1;
        if (guard_dx[i] < 0 && guard_x[i] <= guard_lo[i])
            guard_dx[i] = 1;
        if (guard_dy[i] > 0 && guard_y[i] >= guard_hi[i])
            guard_dy[i] = -1;
        if (guard_dy[i] < 0 && guard_y[i] <= guard_lo[i])
            guard_dy[i] = 1;
    }
}

static void play_frame(int input)
{
    int held, edge, dx = 0, dy = 0, i, nx, ny;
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
    if (crack_cd > 0) crack_cd--;
    if (grace_no > 0) grace_no--;
    if (beam_on > 0) {
        beam_on--;
        if (beam_on == 0)
            phase_no = 0;
    }
    if (edge & 16)
        shoot();
    if (held & 1) dx = -1;
    if (held & 2) dx = 1;
    if (held & 4) dy = -1;
    if (held & 8) dy = 1;
    if (dx && dy)
        dy = 0;
    if (dx || dy) {
        face_dx = dx;
        face_dy = dy;
        nx = player_x + dx * 2;
        ny = player_y + dy * 2;
        if (!hit_wall(nx, ny)) {
            player_x = nx;
            player_y = ny;
            reveal_no++;
        }
    }
    mart_step();
    oxygen_no--;
    if (oxygen_no <= 0) {
        player_hit(3);
        return;
    }
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i]
            && player_x + 8 > treasure_x[i]
            && player_x < treasure_x[i] + 8
            && player_y + 9 > treasure_y[i]
            && player_y < treasure_y[i] + 7) {
            treasure_state[i] = 0;
            got_no++;
            score += 100;
            box_log(treasure_x[i], treasure_y[i],
                    8, 7, COL_BG);
            tone_set(128, 9, 5);
            if (got_no >= MAXPICK)
                set_msg(4);
            else
                set_msg(10 + i);
            sync_score();
            header_cache = -30000;
            header2_cache = -30000;
            draw_header();
        }
    if (got_no >= MAXPICK
        && player_x + 8 > SHIP_X
        && player_x < SHIP_X + 20
        && player_y + 9 > SHIP_Y - 4
        && player_y < SHIP_Y + 13) {
        escape_level();
        return;
    }
    if (grace_no == 0)
        for (i = 0; i < MAXOPP; i++)
            if (guard_state[i]
                && player_x + 8 > guard_x[i] + 1
                && player_x < guard_x[i] + 7
                && player_y + 9 > guard_y[i] + 1
                && player_y < guard_y[i] + 8) {
                player_hit(1);
                return;
            }
    erase_entities();
    draw_entities();
    save_prev();
    draw_header();
    draw_msg();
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
    lives = 3;
    level_no = 1;
    timer_no = MAXPICK;
    quota_no = MAXPICK;
    clues_no = 0;
    treasure_left = MAXPICK;
    lamp_left = 3;
    phase_no = 0;
    setup_level();
    for (i = 0; i < 3; i++) {
        treasure_x[i] = 52 + i * 20;
        treasure_y[i] = 28;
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
