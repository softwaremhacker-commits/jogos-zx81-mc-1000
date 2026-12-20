/*
 * ARCADE ACTION ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Ninja
 * Gaiden: Ragebound (2025, PC/consoles),
 * sem edicao ZX81. O substituto e
 * ARCADE ACTION (Micromega, 1983),
 * classico ZX81 de 1K com cinco jogos:
 * Overtaker, Missile Man, Spacefighter
 * Pilot, Greedy Gobbler e Extra
 * Terrestrial. Slug "arcade-action"
 * ausente dos 364 titulos do repositorio
 * e reservado na sequencia 92.
 * Recriacao original, sem ROM, codigo
 * ou arte copiados.
 * Adaptacoes declaradas: menu 1-5,
 * tres habilidades (A), 3 vidas, tempo,
 * recorde e rodadas seguintes mais
 * rapidas; Overtaker com freio (Z),
 * Gobbler completa com 24 pontos
 * comidos, Pilot protege a nave-mae
 * (3 impactos) destruindo 6 canhoes e
 * Terrestrial bombardeia 6 cidades.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 92, conjunto ZX 81 - MC 1000.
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
    /* H M 9 T espaco ENTER A Z 1-5 Y */
    static const unsigned char latch[14] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFD, 0xFB, 0xF7, 0xEF, 0xDF, 0xFD};
    static const unsigned char mask[14] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x10, 0x10, 0x10, 0x10, 0x08};
    static const char chars[14] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '1', '2', '3', '4', '5', 'Y'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 14; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 14; i++)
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

int held_p, held_o, held_a;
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
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
    ay_noise(16, 0);
}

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
/* ---------------- o jogo: ARCADE ACTION ----------------
 * ARCADE ACTION (Micromega, ZX81 1K, 1983):
 * cinco jogos num so. Adaptacoes no cabecalho. */
#if defined(SG6)
#define COL_SKY    4
#define COL_GROUND 0
#define COL_RUNWAY 2
#define COL_PLANE  3
#define COL_BLD    1
#define COL_BLD2   3
#define COL_DARK   4
#define COL_LIGHT  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_SKY    1
#define COL_GROUND 0
#define COL_RUNWAY 0
#define COL_PLANE  0
#define COL_BLD    0
#define COL_BLD2   0
#define COL_DARK   0
#define COL_LIGHT  1
#else
/* CG6: ceu azul, chao verde, entidades
 * amarelas/vermelhas */
#define COL_SKY    2
#define COL_GROUND 0
#define COL_RUNWAY 3
#define COL_PLANE  1
#define COL_BLD    3
#define COL_BLD2   1
#define COL_DARK   0
#define COL_LIGHT  1
#endif

#define MAXOPP 8
#define MAXPICK 3
#define GROUND_Y 160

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
static int header_cache;
static signed char msg_cache;
static unsigned char death_timer, tone_timer, noise_on;
static unsigned char prev_held;
static unsigned int timer_deadline;
static unsigned int rng_state;
static unsigned char accel_cnt, bomb_cd, invuln_cnt;
static unsigned char score_cnt;
static signed char alien_dir, mother_dir;
static unsigned char spawn_cnt;
static int mother_x;
static int eshot_x, eshot_y;
static unsigned char eshot_on;
static unsigned char dot_state[30];
static const unsigned char lanes[4] = {36, 52, 68, 84};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
    if (y < 0) {
        h += y;
        y = 0;
    }
    if (h <= 0 || w <= 0)
        return;
#ifdef SG6
    {
        int ew, eh;
        ew = w >> 1;
        if (ew < 1) ew = 1;
        eh = h >> 2;
        if (eh < 1) eh = 1;
        rect_el(x >> 1, y >> 2, ew, eh, c);
    }
#else
    rect(x, y, w, h, c);
#endif
}

static const unsigned char quota_tab[6] =
    {0, 8, 8, 6, 24, 6};
static int quota_for(void) { return quota_tab[phase_no]; }

static int timer_for(void)
{
    static const unsigned char t_tab[6] =
        {0, 50, 65, 65, 80, 65};
    int t = t_tab[phase_no] - skill_mode * 3 - level_no * 2;
    if (t < 35) t = 35;
    return t;
}

static int overlap(int x, int y, int w, int h,
                   int x2, int y2, int w2, int h2)
{
    if (x + w <= x2) return 0;
    if (x2 + w2 <= x) return 0;
    if (y + h <= y2) return 0;
    if (y2 + h2 <= y) return 0;
    return 1;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9200 + level_no;
    time_left = timer_no;
    quota_no = quota_for();
    treasure_got = clues_no;
    treasure_left = quota_no - treasure_got;
    if (treasure_left < 0) treasure_left = 0;
    lamp_left = (phase_no == 3) ? reveal_no : treasure_left;
    exit_open = treasure_left == 0;
    guard_no = 0;
    target_x = player_x;
    target_y = player_y;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]) {
            guard_no++;
            if (guard_no == 1) {
                target_x = guard_x[i];
                target_y = guard_y[i];
            }
        }
    enemy_no = guard_no;
    exit_x = target_x;
    exit_y = target_y;
    cell_x = player_x;
    cell_y = player_y;
    facing_no = speed_no;
    kills_no = hits_no;
    dist_no = player_x;
    scroll_no = player_y;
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
    int code = (int)score * 3 + level_no * 101
        + lives * 17 + timer_no * 7 + phase_no * 1000
        + clues_no * 131 + speed_no * 1009;
    if (code == header_cache)
        return;
    header_cache = code;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "", (int)score);
    pair(buf, " V", lives);
    pair(buf, " T", timer_no);
    pair(buf, " ", clues_no);
    pair(buf, "/", quota_no);
    text_at(0, buf, C_TXT);
#else
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "JOGO ", phase_no);
    pair(buf, " NIV", level_no);
    pair(buf, " V", lives);
    pair(buf, " T", timer_no);
    pair(buf, " ", clues_no);
    pair(buf, "/", quota_no);
    pair(buf, " VEL", speed_no);
    small_text_at(11, buf, C_ACC);
#endif
}

static void draw_msg(void)
{
    static const char *const msgs[9] = {
        "", "BATIDA!", "PONTO! +50", "ACERTOU! +100",
        "SEM TEMPO!", "FOGO!", "ERROU!",
        "RODADA FEITA!", "NAVE FERIDA!"};
    static const char *const objs[6] = {"",
        "ULTRAPASSE 8!",
        "MATE ALIENS!",
        "PROTEJA A NAVE!",
        "COMA 24!",
        "BOMBE CIDADES!"};
    const char *buf;
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
    buf = msg_id ? msgs[msg_id] : objs[phase_no];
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

/* ---------- desenhos das entidades ---------- */

/* formas como tabelas de retangulos:
 * dx,dy,w,h,cor (0 escura,1 clara,2 jogador,
 * 3 corpo,4 corpo2,5 ceu,6 corpo dado) */
static const unsigned char shape_data[] = {
 /* carro */ 1,0,8,14,6, 2,4,6,5,0, 0,2,2,3,0,
   8,2,2,3,0, 0,10,2,3,0, 8,10,2,3,0,
   2,1,2,2,1, 6,1,2,2,1,
 /* alien */ 1,0,8,6,4, 0,2,10,3,4, 2,2,2,2,0,
   6,2,2,2,0, 1,6,2,2,3, 7,6,2,2,3,
 /* nave */ 4,0,4,4,2, 2,4,8,4,2, 0,8,12,3,3,
   5,2,2,2,0,
 /* canhao */ 0,6,12,8,3, 5,0,3,7,0, 2,9,3,3,1,
   7,9,3,3,1,
 /* gobbler */ 1,0,5,7,2, 0,1,7,5,2, 4,3,3,2,5,
   2,1,1,1,0,
 /* fantasma */ 1,0,5,7,6, 0,1,7,6,6, 1,2,2,2,1,
   4,2,2,2,1, 2,3,1,1,0, 5,3,1,1,0,
 /* ufo */ 4,0,6,4,2, 1,4,12,4,4, 0,6,14,3,3,
   2,7,2,2,1, 6,7,2,2,1, 10,7,2,2,1,
 /* cidade */ 0,0,16,20,3, 3,0,10,4,4,
   2,3,3,3,1, 7,3,3,3,1, 12,3,2,3,1,
   2,9,3,3,1, 7,9,3,3,1, 12,9,2,3,1,
   2,15,3,3,1, 7,15,3,3,1, 12,15,2,3,1,
 /* nave-mae */ 0,2,26,5,4, 8,0,10,3,2,
   3,7,4,3,3, 19,7,4,3,3, 11,3,4,3,0
};
static const unsigned char shape_off[9] =
    {0, 40, 70, 90, 110, 130, 160, 190, 245};
static const unsigned char shape_len[9] =
    {8, 6, 4, 4, 4, 6, 6, 11, 5};
static const unsigned char shape_col[6] =
    {COL_DARK, COL_LIGHT, COL_PLANE, COL_BLD,
     COL_BLD2, COL_SKY};

static void draw_shape(int x, int y, int idx,
                       unsigned char body)
{
    int i, p;
    for (i = 0; i < shape_len[idx]; i++) {
        unsigned char c;
        p = shape_off[idx] + i * 5;
        c = shape_data[p + 4];
        box_log(x + shape_data[p], y + shape_data[p + 1],
                shape_data[p + 2], shape_data[p + 3],
                c == 6 ? body : shape_col[c]);
    }
}

static const unsigned char gw_tab[6] = {0,10,10,12,7,16};
static const unsigned char gh_tab[6] = {0,14,8,14,7,20};
static int guard_w(void) { return gw_tab[phase_no]; }
static int guard_h(void) { return gh_tab[phase_no]; }

static void draw_guard_at(int i, int x, int y)
{
    static const unsigned char idx[6] = {0,0,1,3,5,7};
    draw_shape(x, y, idx[phase_no],
               (i & 1) ? COL_BLD : COL_BLD2);
}

static void draw_player_at(int x, int y)
{
    static const unsigned char idx[6] = {0,0,2,2,4,6};
    draw_shape(x, y, idx[phase_no], COL_PLANE);
}

static unsigned char prev_px, prev_py, prev_mx;
static unsigned char prev_ox[MAXOPP], prev_oy[MAXOPP];
static unsigned char prev_ostate[MAXOPP];
static unsigned char prev_tx[MAXPICK], prev_ty[MAXPICK];
static unsigned char prev_tstate[MAXPICK];
static unsigned char prev_ex, prev_ey, prev_eon;

static void save_prev(void)
{
    int i;
    prev_px = player_x;
    prev_py = player_y;
    prev_mx = mother_x;
    prev_ex = eshot_x;
    prev_ey = eshot_y;
    prev_eon = eshot_on;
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
}

/* ---------- labirinto do Gobbler ---------- */

static int is_wall(int cx, int cy)
{
    static const unsigned char seg[8][4] = {
        {4,3,1,4},{9,3,1,4},{4,10,1,4},{9,10,1,4},
        {2,8,4,1},{8,8,4,1},{6,4,1,1},{7,12,1,1}};
    int i;
    if (cx <= 0 || cx >= 13 || cy <= 0 || cy >= 16)
        return 1;
    for (i = 0; i < 8; i++)
        if (cx >= seg[i][0] && cx < seg[i][0] + seg[i][2]
            && cy >= seg[i][1]
            && cy < seg[i][1] + seg[i][3])
            return 1;
    return 0;
}

static int can_move(int x, int y)
{
    static const unsigned char off[4][2] =
        {{0,0},{6,0},{0,6},{6,6}};
    int i;
    for (i = 0; i < 4; i++)
        if (is_wall((x + off[i][0] - 8) >> 3,
                    (y + off[i][1] - 28) >> 3))
            return 0;
    return 1;
}

static void draw_dot_cell(int cx, int cy)
{
    if (cx < 0 || cx > 13 || cy < 0 || cy > 16)
        return;
    if (dot_state[(cy * 14 + cx) >> 3]
        & (1 << ((cy * 14 + cx) & 7)))
        box_log(8 + cx * 8 + 3, 28 + cy * 8 + 3, 2, 2,
                COL_PLANE);
}

static void draw_stars(void)
{
    static const unsigned char st[12][2] = {
        {6,26},{43,49},{80,72},{117,95},{26,118},
        {63,141},{100,34},{9,57},{46,80},{83,103},
        {120,126},{29,149}};
    int i;
    for (i = 0; i < 12; i++)
        box_log(st[i][0], st[i][1], 2, 2, COL_PLANE);
}

static void draw_dashes(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        box_log(46, 26 + i * 19, 3, 10, COL_PLANE);
        box_log(79, 26 + i * 19, 3, 10, COL_PLANE);
    }
}

static void draw_static(void)
{
    int i, cx, cy;
    if (phase_no == 1) {
        box_log(0, 22, 28, 154, COL_GROUND);
        box_log(100, 22, 28, 154, COL_GROUND);
        box_log(28, 22, 72, 154, COL_SKY);
        box_log(28, 22, 2, 154, COL_LIGHT);
        box_log(98, 22, 2, 154, COL_LIGHT);
        draw_dashes();
    } else if (phase_no == 2) {
        draw_stars();
        box_log(0, 172, 128, 4, COL_GROUND);
    } else if (phase_no == 3) {
        draw_stars();
        box_log(0, GROUND_Y + 12, 128, 8, COL_GROUND);
    } else if (phase_no == 4) {
        for (cy = 0; cy < 17; cy++)
            for (cx = 0; cx < 14; cx++) {
                if (is_wall(cx, cy))
                    box_log(8 + cx * 8, 28 + cy * 8, 8, 8,
                            COL_BLD);
                else
                    draw_dot_cell(cx, cy);
            }
    } else {
        draw_stars();
        box_log(0, GROUND_Y, 128, 16, COL_GROUND);
    }
}

static void redraw_dots(int x, int y)
{
    int cx, cy;
    for (cy = 0; cy < 2; cy++)
        for (cx = 0; cx < 2; cx++)
            draw_dot_cell(((x - 8) >> 3) + cx,
                          ((y - 28) >> 3) + cy);
}

static void erase_entities(void)
{
    int i;
    for (i = 0; i < MAXPICK; i++)
        if (prev_tstate[i])
            box_log(prev_tx[i], prev_ty[i], 3, 7, COL_SKY);
    if (prev_eon)
        box_log(prev_ex, prev_ey, 3, 7, COL_SKY);
    if (phase_no == 3)
        box_log(prev_mx, 24, 26, 10, COL_SKY);
    if (phase_no == 1 || phase_no == 2 || phase_no == 4)
        for (i = 0; i < MAXOPP; i++)
            if (prev_ostate[i])
                box_log(prev_ox[i], prev_oy[i],
                        guard_w(), guard_h(), COL_SKY);
    box_log(prev_px, prev_py, 14, 14, COL_SKY);
    if (phase_no == 1) {
        draw_dashes();
    }
    if (phase_no == 2 || phase_no == 3 || phase_no == 5)
        draw_stars();
    if (phase_no == 4) {
        redraw_dots(prev_px, prev_py);
        for (i = 0; i < 3; i++)
            if (prev_ostate[i])
                redraw_dots(prev_ox[i], prev_oy[i]);
    }
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_guard_at(i, guard_x[i], guard_y[i]);
    if (phase_no == 3)
        draw_shape(mother_x, 24, 8, COL_BLD2);
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i]) {
            if (phase_no == 5)
                box_log(treasure_x[i], treasure_y[i],
                        3, 5, COL_DARK);
            else
                box_log(treasure_x[i], treasure_y[i],
                        2, 6, COL_PLANE);
        }
    if (eshot_on)
        box_log(eshot_x, eshot_y, 2, 6, COL_BLD);
    draw_player_at(player_x, player_y);
}

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    draw_static();
    draw_entities();
    save_prev();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "SEL ", phase_no);
    pair(buf, " NIVEL ", skill_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_title(void)
{
    static const char *const ls[7] = {"ARCADE ACTION",
        "ZX81 1983", "1 OVERTAKE",
        "2 MISSILE", "3 PILOT",
        "4 GOBBLER", "5 TERRESTRE"};
    clear_screen();
    draw_shape(18, 8, 0, COL_PLANE);
    draw_shape(84, 10, 6, COL_PLANE);
    panel_lines(ls, 7, 3);
    draw_title_status();
    panel_line(11, "M OU FOGO", C_TXT);
}

static void draw_help(void)
{
    static const char *const ls[7] = {"AJUDA",
        "1-5 ESCOLHE", "O P LADOS",
        "A Z ALTURA", "M FOGO",
        "FACA A COTA", "T SAI"};
    clear_screen();
    panel_lines(ls, 7, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(4, "FIM!", C_ACC);
    buf[0] = 0;
    pair(buf, "JOGO ", phase_no);
    pair(buf, " NIVEL ", level_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void setup_guards(void)
{
    int i, cx, cy;
    for (i = 0; i < MAXOPP; i++) {
        guard_state[i] = 0;
        guard_speed[i] = 0;
    }
    clues_no = 0;
    if (phase_no == 1) {
        for (i = 0; i < 3; i++) {
            guard_x[i] = lanes[(i + (int)(rnd() & 1)) & 3];
            guard_y[i] = 30 + i * 44;
            guard_state[i] = 1;
        }
    } else if (phase_no == 2) {
        for (i = 0; i < 8; i++) {
            guard_x[i] = 14 + (i & 3) * 28;
            guard_y[i] = 38 + (i >> 2) * 22;
            guard_state[i] = 1;
        }
        alien_dir = 1;
    } else if (phase_no == 3) {
        for (i = 0; i < 6; i++) {
            guard_x[i] = 6 + i * 20;
            guard_y[i] = 156;
            guard_state[i] = 1;
        }
        reveal_no = 3;
        mother_x = 50;
        mother_dir = 1;
    } else if (phase_no == 4) {
        for (i = 0; i < 30; i++)
            dot_state[i] = 0xFF;
        for (cy = 0; cy < 17; cy++)
            for (cx = 0; cx < 14; cx++)
                if (is_wall(cx, cy))
                    dot_state[(cy * 14 + cx) >> 3] &=
                        ~(1 << ((cy * 14 + cx) & 7));
        dot_state[(15 * 14 + 6) >> 3] &=
            ~(1 << ((15 * 14 + 6) & 7));
        for (i = 0; i < 3; i++) {
            guard_x[i] = 8 + (2 + i * 5) * 8;
            guard_y[i] = 28 + 2 * 8;
            guard_state[i] = 1;
        }
    } else {
        for (i = 0; i < 6; i++) {
            guard_x[i] = 4 + i * 21;
            guard_y[i] = 136;
            guard_state[i] = 1;
        }
    }
}

static void clear_shots(void)
{
    int i;
    for (i = 0; i < MAXPICK; i++)
        treasure_state[i] = 0;
    eshot_on = 0;
    spawn_cnt = 70;
}

static void start_sector(int fresh)
{
    if (fresh)
        setup_guards();
    else if (phase_no == 1) {
        int i;
            for (i = 0; i < 3; i++) {
            guard_x[i] = lanes[(i + 1) & 3];
            guard_y[i] = 30 + i * 44;
            guard_state[i] = 1;
            guard_speed[i] = 0;
        }
    } else if (phase_no == 4) {
        int i;
        for (i = 0; i < 3; i++) {
            guard_x[i] = 8 + (2 + i * 5) * 8;
            guard_y[i] = 28 + 2 * 8;
            guard_state[i] = 1;
        }
    } else if (phase_no == 3) {
        reveal_no = 3;
        mother_x = 50;
    }
    timer_no = timer_for();
    timer_deadline = ticks + 368U;
    prev_held = 0;
    bomb_cd = 0;
    invuln_cnt = 45;
    accel_cnt = 0;
    {
        static const unsigned char px_tab[6] =
            {0, 58, 58, 58, 56, 56};
        static const unsigned char py_tab[6] =
            {0, 150, 156, 84, 148, 40};
        static const unsigned char sp_tab[6] =
            {0, 4, 3, 3, 2, 3};
        player_x = px_tab[phase_no];
        player_y = py_tab[phase_no];
        speed_no = sp_tab[phase_no];
    }
    clear_shots();
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(92083 + frame_no * 97 +
                               games * 7919 + phase_no * 131);
    score = 0;
    deaths = 0;
    hits_no = shots_no = cross_no = 0;
    lives = 3;
    level_no = 1;
    start_sector(1);
    tone_set(170, 9, 5);
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    sync_score();
    draw_game_over();
    tone_set(90, 9, 8);
}

static void die(int reason)
{
    lives--;
    deaths++;
    game_state = 4;
    death_timer = 24;
    box_log(player_x, player_y + 2, 14, 3, COL_BLD);
    box_log(player_x, player_y + 6, 14, 3, COL_LIGHT);
    set_msg(reason);
    sync_score();
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static void after_death(void)
{
    if (lives > 0)
        start_sector(0);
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

static void fire_shot(void)
{
    int i;
    if (bomb_cd > 0)
        return;
    if (phase_no != 2 && phase_no != 3 && phase_no != 5)
        return;
    for (i = 0; i < MAXPICK; i++) {
        if (treasure_state[i]) continue;
        treasure_x[i] = player_x + 5;
        if (phase_no == 2)
            treasure_y[i] = player_y - 7;
        else
            treasure_y[i] = player_y + 11;
        treasure_state[i] = 1;
        bomb_cd = 9;
        shots_no++;
        set_msg(5);
        tone_set(300, 7, 3);
        sync_score();
        return;
    }
}

static void spawn_eshot(void)
{
    int i, start;
    if (eshot_on)
        return;
    start = (int)(rnd() & 7);
    for (i = 0; i < MAXOPP; i++) {
        int j = (start + i) & 7;
        if (!guard_state[j]) continue;
        eshot_x = guard_x[j] + 5;
        if (phase_no == 2)
            eshot_y = guard_y[j] + 9;
        else
            eshot_y = guard_y[j] - 7;
        eshot_on = 1;
        return;
    }
}

static void play_frame(int input)
{
    int held, edge, i;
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
    if (bomb_cd > 0) bomb_cd--;
    if (invuln_cnt > 0) invuln_cnt--;
    if (edge & 16)
        fire_shot();

    if (phase_no == 1) {
            int dy;
        if (held & 1) player_x -= 2;
        if (held & 2) player_x += 2;
        if (player_x < 32) player_x = 32;
        if (player_x > 86) player_x = 86;
        accel_cnt++;
        if (accel_cnt >= 6) {
            accel_cnt = 0;
            if ((held & 4) && speed_no < 7) speed_no++;
            if ((held & 8) && speed_no > 2) speed_no--;
        }
        if (++score_cnt >= 30) {
            score_cnt = 0;
            score += speed_no;
        }
        dy = speed_no - 1;
        if (level_no > 2) dy++;
        if (dy < 1) dy = 1;
        for (i = 0; i < 3; i++) {
            if (!guard_state[i]) continue;
            guard_y[i] += dy;
            if (guard_speed[i] == 0
                && guard_y[i] > player_y + 14) {
                guard_speed[i] = 1;
                clues_no++;
                hits_no++;
                score += 50;
                set_msg(2);
                tone_set(128, 9, 4);
                if (clues_no >= quota_for()) {
                    sector_done();
                    return;
                }
            }
            if (guard_y[i] > 174) {
                guard_y[i] = 24;
                guard_x[i] = lanes[rnd() & 3];
                guard_speed[i] = 0;
            }
            if (invuln_cnt == 0
                && overlap(player_x, player_y, 10, 14,
                           guard_x[i], guard_y[i], 10, 14)) {
                die(1);
                return;
            }
        }
    } else if (phase_no == 4) {
        int nx, ny;
        nx = player_x;
        ny = player_y;
        if (held & 1) nx -= 2;
        else if (held & 2) nx += 2;
        else if (held & 4) ny -= 2;
        else if (held & 8) ny += 2;
        if (can_move(nx, ny)) {
            player_x = nx;
            player_y = ny;
        }
        {
            int cx = (player_x + 3 - 8) >> 3;
            int cy = (player_y + 3 - 28) >> 3;
            if (cx >= 0 && cx < 14 && cy >= 0 && cy < 17
                && (dot_state[(cy * 14 + cx) >> 3]
                    & (1 << ((cy * 14 + cx) & 7)))) {
                dot_state[(cy * 14 + cx) >> 3] &=
                    ~(1 << ((cy * 14 + cx) & 7));
                box_log(8 + cx * 8 + 3, 28 + cy * 8 + 3,
                        2, 2, COL_SKY);
                clues_no++;
                hits_no++;
                score += 10;
                if ((clues_no % 6) == 0)
                    set_msg(2);
                tone_set(170, 6, 2);
                if (clues_no >= quota_for()) {
                    sector_done();
                    return;
                }
            }
        }
        if ((frame_no & 1) == 0)
            for (i = 0; i < 3; i++) {
                int dx, dy;
                if (!guard_state[i]) continue;
                dx = player_x - guard_x[i];
                dy = player_y - guard_y[i];
                nx = guard_x[i];
                ny = guard_y[i];
                if (dx > 4 || dx < -4) {
                    if (dx > 0) nx++;
                    else nx--;
                } else {
                    if (dy > 0) ny++;
                    else if (dy < 0) ny--;
                }
                if (can_move(nx, ny)) {
                    guard_x[i] = nx;
                    guard_y[i] = ny;
                }
                if (invuln_cnt == 0
                    && overlap(player_x, player_y, 7, 7,
                               guard_x[i], guard_y[i], 7, 7)) {
                    die(1);
                    return;
                }
            }
    } else {
        if (held & 1) player_x -= 3;
        if (held & 2) player_x += 3;
        if (player_x < 2) player_x = 2;
        if (player_x > 112) player_x = 112;
        if (phase_no == 5) {
            if (held & 4) player_y -= 2;
            if (held & 8) player_y += 2;
            if (player_y < 28) player_y = 28;
            if (player_y > 78) player_y = 78;
        }
        if (phase_no == 2 && (frame_no & 1) == 0) {
            int bounce = 0;
            for (i = 0; i < MAXOPP; i++) {
                if (!guard_state[i]) continue;
                guard_x[i] += alien_dir;
                if (guard_x[i] < 4 || guard_x[i] > 112)
                    bounce = 1;
            }
            if (bounce) {
                alien_dir = -alien_dir;
                for (i = 0; i < MAXOPP; i++)
                    if (guard_state[i]) {
                        guard_x[i] += alien_dir * 2;
                        guard_y[i] += 4;
                        if (guard_y[i] > 132) {
                            die(1);
                            return;
                        }
                    }
            }
        }
        if (phase_no == 3) {
            mother_x += mother_dir;
            if (mother_x < 4 || mother_x > 98)
                mother_dir = -mother_dir;
        }
        /* tiros do jogador */
        for (i = 0; i < MAXPICK; i++) {
            int j;
            if (!treasure_state[i]) continue;
            if (phase_no == 2)
                treasure_y[i] -= 6;
            else if (phase_no == 3)
                treasure_y[i] += 6;
            else
                treasure_y[i] += 5;
            for (j = 0; j < MAXOPP; j++) {
                if (!guard_state[j]) continue;
                if (overlap(treasure_x[i], treasure_y[i],
                            3, 6, guard_x[j], guard_y[j],
                            guard_w(), guard_h())) {
                    guard_state[j] = 0;
                    treasure_state[i] = 0;
                    clues_no++;
                    hits_no++;
                    score += 100;
                    box_log(guard_x[j],
                            guard_y[j] - (phase_no == 5 ? 4 : 0),
                            guard_w(),
                            guard_h() + (phase_no == 5 ? 4 : 0),
                            COL_SKY);
                    if (phase_no == 3 || phase_no == 5)
                        box_log(0, GROUND_Y, 128, 16,
                                COL_GROUND);
                    set_msg(3);
                    tone_set(128, 9, 5);
                    ay_noise(12, 8);
                    noise_on = 1;
                    if (clues_no >= quota_for()) {
                        sector_done();
                        return;
                    }
                    break;
                }
            }
            if (treasure_state[i]
                && (treasure_y[i] < 22
                    || treasure_y[i] > 168)) {
                treasure_state[i] = 0;
                if (msg_id != 3) set_msg(6);
            }
        }
        /* tiro inimigo */
        spawn_cnt--;
        if (spawn_cnt <= 0) {
            spawn_eshot();
            spawn_cnt = 85 - skill_mode * 8 - level_no * 3;
            if (spawn_cnt < 38) spawn_cnt = 38;
        }
        if (eshot_on) {
            if (phase_no == 2)
                eshot_y += 4;
            else
                eshot_y -= 4;
            if (eshot_y < 22 || eshot_y > 168)
                eshot_on = 0;
            else if (phase_no == 3
                     && overlap(eshot_x, eshot_y, 2, 6,
                                mother_x, 24, 26, 10)) {
                eshot_on = 0;
                reveal_no--;
                set_msg(8);
                tone_set(500, 9, 6);
                if (reveal_no <= 0) {
                    die(8);
                    return;
                }
            } else if (invuln_cnt == 0
                       && overlap(eshot_x, eshot_y, 2, 6,
                                  player_x, player_y, 12, 11)) {
                die(1);
                return;
            }
        }
        if (phase_no == 2 && invuln_cnt == 0)
            for (i = 0; i < MAXOPP; i++)
                if (guard_state[i]
                    && overlap(player_x, player_y, 12, 11,
                               guard_x[i], guard_y[i],
                               10, 8)) {
                    die(1);
                    return;
                }
    }

    erase_entities();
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
    round_no = 9201;
    skill_mode = 2;
    players_mode = 1;
    lives = 3;
    level_no = 1;
    phase_no = 1;
    timer_no = 50;
    reveal_no = 3;
    lamp_left = 8;
    quota_no = 8;
    treasure_left = 8;
    speed_no = 4;
    player_x = 58;
    player_y = 150;
    mother_x = 50;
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
            } else if (ev_char >= '1' && ev_char <= '5') {
                phase_no = ev_char - '0';
                draw_title_status();
            } else if (ev_char == 'Y') {
                phase_no++;
                if (phase_no > 5) phase_no = 1;
                draw_title_status();
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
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
