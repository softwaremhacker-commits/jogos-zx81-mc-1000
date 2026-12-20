/*
 * ALIEN RAIN ZX81 -> MC-1000
 * TROCA DECLARADA: o pedido era
 * TERMINATOR: SURVIVORS, jogo de
 * sobrevivencia da Nacon anunciado em
 * 2022 para PC/consoles modernos, sem
 * edicao ZX81 nas descricoes publicas.
 * O substituto e ALIEN RAIN, com edicao
 * ZX81 confirmada nas descricoes publicas
 * (CRL, 1983, ZX81 16K, fita "Alien Rain
 * & Outrider"; catalogo Sinclair): chuva
 * de aliens sobre a base. Titulo e slug
 * "alien-rain" conferidos com grep -i
 * contra as pastas do repositorio (426
 * titulos) e contra o catalogo: ausentes.
 * Pasta reservada na sequencia 108, sem
 * colisao com as demais pastas da
 * sequencia. Recriacao original, sem ROM,
 * codigo, arte ou texto copiados; ondas
 * de 12 aliens, bombas, 3 vidas, niveis
 * e habilidade 1-10 sao adaptacoes desta
 * versao.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 108, conjunto ZX 81 - MC 1000.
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
/* CG6: obra azul, heroi amarelo,
 * macaco e vigas vermelhos */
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
    ld      (hl), 0xAA  /* espaco azul CG6 */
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


/* ---------------- o jogo: ALIEN RAIN ----------------
 * Chuva de aliens: a nave defende a base
 * no rodape, aliens descem balancando e
 * soltam bombas. O/P ou joystick move,
 * A/Z ou I/Q sobe/desce (Q = baixo do
 * joystick 1), M ou fogo atira. Matar a
 * onda inteira sobe o nivel; alien que
 * pousa ou bomba que acerta custa 1 vida
 * (3 vidas). No titulo, A sobe e 2 desce
 * a habilidade 1-10, H ajuda, M comeca no
 * teclado e o fogo comeca no joystick.
 * T volta ao titulo. */
#if defined(SG6)
#define COL_BG     4
#define COL_ALIEN  0
#define COL_SHIP   1
#define COL_BULLET 3
#define COL_BOMB   2
#define COL_GROUND 2
#elif defined(MONO)
#define COL_BG     1
#define COL_ALIEN  0
#define COL_SHIP   0
#define COL_BULLET 0
#define COL_BOMB   0
#define COL_GROUND 0
#else
#define COL_BG     2
#define COL_ALIEN  0
#define COL_SHIP   1
#define COL_BULLET 3
#define COL_BOMB   3
#define COL_GROUND 0
#endif

#define NALIENS 12

int game_state, score, hi_score, round_no, games;
int frame_no, level_no, skill_mode;
int lives_no, kills_no, shots_no, hits_no;
int ship_x, ship_y, alien_count, end_reason;
int bullet_active, bullet_x, bullet_y;
int bomb_active, bomb_x, bomb_y;
int alien_x[NALIENS], alien_y[NALIENS];
int alien_alive[NALIENS];
static int tone_timer, alien_timer, bomb_timer;
static int fire_cool, invuln_timer, wave_kills;
unsigned int rng_no;

static void pair(char *buf, const char *label, int value)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, value);
    scat(buf, num);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void box(int lx, int ly, int lw, int lh,
                unsigned char c)
{
#ifdef SG6
    rect_el(lx, ly - 1, lw, lh, c);
#else
    rect(lx * 2, ly * 4, lw * 2, lh * 4, c);
#endif
}

static int rnd(int n)
{
    rng_no = rng_no * 251U + 11U;
    return (int)((rng_no >> 4) % (unsigned int)n);
}

static void draw_alien(int i)
{
    int x = alien_x[i], y = alien_y[i];
    box(x + 2, y - 1, 1, 1, COL_ALIEN);
    box(x + 1, y, 3, 1, COL_ALIEN);
    box(x, y + 1, 5, 1, COL_ALIEN);
    box(x + 1, y, 1, 1, COL_BG);
    box(x + 3, y, 1, 1, COL_BG);
    box(x, y + 2, 1, 1, COL_ALIEN);
    box(x + 4, y + 2, 1, 1, COL_ALIEN);
}

static void erase_alien(int i)
{
    box(alien_x[i], alien_y[i] - 1, 5, 4, COL_BG);
}

static void draw_ship(void)
{
    box(ship_x + 3, ship_y, 1, 1, COL_SHIP);
    box(ship_x + 2, ship_y + 1, 3, 1, COL_SHIP);
    box(ship_x, ship_y + 2, 7, 1, COL_SHIP);
}

static void erase_ship(void)
{
    box(ship_x, ship_y, 7, 3, COL_BG);
}

static void sync_score(void)
{
    char buf[36];
    if (score > hi_score)
        hi_score = score;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "PTS", score);
    pair(buf, " V", lives_no);
    pair(buf, " N", level_no);
    pair(buf, " A", alien_count);
    rect_el(0, 0, 64, 6, COL_BG);
    draw_text_xy((64 - slen(buf) * 4) / 2, 1,
                 buf, C_TXT, 1);
#else
    buf[0] = 0;
    pair(buf, "PTS ", score);
    pair(buf, "  VIDAS ", lives_no);
    pair(buf, "  NIVEL ", level_no);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ALIENS ", alien_count);
    pair(buf, "  ABATIDOS ", kills_no);
    pair(buf, "  HAB ", skill_mode);
    small_text_at(11, buf, C_ACC);
    small_text_at(184, "OP MOVE  M ATIRA  T TITULO",
                  C_TXT);
#endif
}

static void draw_ground(void)
{
    box(0, 45, 64, 1, COL_GROUND);
}

static void spawn_wave(void)
{
    int i;
    alien_count = NALIENS;
    wave_kills = 0;
    for (i = 0; i < NALIENS; i++) {
        alien_alive[i] = 1;
        alien_x[i] = 6 + (i % 4) * 14;
        alien_y[i] = 7 + (i / 4) * 5;
        draw_alien(i);
    }
}

static void draw_field(void)
{
    int i;
    clear_screen();
    sync_score();
    draw_ground();
    for (i = 0; i < NALIENS; i++)
        if (alien_alive[i])
            draw_alien(i);
    draw_ship();
}

static void draw_title_art(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        alien_x[i] = 8 + i * 14;
        alien_y[i] = 14;
        draw_alien(i);
    }
    ship_x = 29;
    ship_y = 21;
    draw_ship();
    box(32, 18, 1, 2, COL_BULLET);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "HABILIDADE ", skill_mode);
    panel_line(9, buf, C_ACC);
}

static void draw_title(void)
{
    clear_screen();
    panel_line(0, "ALIEN RAIN", C_TXT);
    panel_line(1, "ZX81", C_ACC);
    draw_title_art();
    panel_line(6, "CHUVA DE ALIENS", C_TXT);
    panel_line(7, "DEFENDA A BASE", C_ACC);
    panel_line(8, "3 VIDAS", C_TXT);
    draw_title_status();
    panel_line(10, "M JOGA H AJUDA", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[11] = {"AJUDA",
        "ALIENS DESCEM", "NAO DEIXE POUSAR",
        "OP MOVE A NAVE", "AZ SOBE E DESCE",
        "M ATIRA", "JOYSTICK 1",
        "Q E BAIXO", "FOGO ATIRA",
        "ONDA LIMPA SOBE", "T TITULO"};
    clear_screen();
    panel_lines(ls, 11, 0);
    panel_line(11, "M VOLTA", C_TXT);
}

static void draw_end(void)
{
    char buf[36];
    clear_screen();
    panel_line(1, end_reason == 1 ? "BASE SALVA"
                                  : "FIM DE JOGO",
               C_TXT);
    draw_title_art();
    buf[0] = 0;
    pair(buf, "PTS ", score);
    pair(buf, " REC ", hi_score);
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ABATIDOS ", kills_no);
    pair(buf, " NIVEL ", level_no);
    panel_line(8, buf, C_TXT);
#ifdef SG6
    text_at(36, "M NOVO T TITULO", C_TXT);
    text_at(39, "PREPARADO POR", C_TXT);
    text_at(42, "MARCELO COELHO", C_TXT);
    text_at(45, "SILVA", C_TXT);
#else
    panel_line(10, "M NOVO  T TITULO", C_TXT);
    small_text_at(176, "PREPARADO POR", C_TXT);
    small_text_at(184, "MARCELO COELHO SILVA", C_TXT);
#endif
}

static void setup_game(void)
{
    games++;
    score = 0;
    lives_no = 3;
    kills_no = 0;
    shots_no = 0;
    hits_no = 0;
    level_no = 1;
    end_reason = 0;
    ship_x = 29;
    ship_y = 41;
    bullet_active = 0;
    bomb_active = 0;
    alien_timer = 8;
    bomb_timer = 60;
    fire_cool = 0;
    invuln_timer = 0;
    game_state = 2;
    clear_screen();
    sync_score();
    draw_ground();
    spawn_wave();
    draw_ship();
}

static void end_game(int reason)
{
    end_reason = reason;
    game_state = 3;
    tone_set(reason == 1 ? 60 : 420, 12, 24);
    if (reason != 1)
        ay_noise(12, 8);
    draw_end();
}

static void lose_life(void)
{
    lives_no--;
    tone_set(500, 12, 16);
    ay_noise(12, 8);
    invuln_timer = 70;
    sync_score();
    if (lives_no <= 0)
        end_game(2);
}

static void next_wave(void)
{
    score += 100;
    level_no++;
    if (level_no > 5) {
        end_game(1);
        return;
    }
    tone_set(60, 12, 20);
    bullet_active = 0;
    bomb_active = 0;
    clear_screen();
    sync_score();
    draw_ground();
    spawn_wave();
    draw_ship();
}

static void play_frame(int input)
{
    int i, dx, dy, interval;
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            ay_noise(16, 0);
        }
    }
    if (fire_cool > 0)
        fire_cool--;
    if (invuln_timer > 0)
        invuln_timer--;

    /* nave: teclado O/P+A/Z ou joystick */
    dx = 0;
    dy = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) dx = -1;
        if (input & MOVE_RIGHT) dx = 1;
        if (input & MOVE_UP) dy = -1;
        if (input & MOVE_DOWN) dy = 1;
    } else {
        if (held_o) dx = -1;
        if (held_p) dx = 1;
        if (held_a) dy = -1;
        if (held_z) dy = 1;
    }
    if ((dx != 0 || dy != 0) && (frame_no & 1) == 0) {
        erase_ship();
        ship_x += dx;
        ship_y += dy;
        if (ship_x < 1) ship_x = 1;
        if (ship_x > 56) ship_x = 56;
        if (ship_y < 36) ship_y = 36;
        if (ship_y > 41) ship_y = 41;
        draw_ship();
    }

    /* tiro da nave */
    if (!bullet_active && fire_cool == 0) {
        if ((control_joystick_mode
             && (input & MOVE_FIRE))
            || (!control_joystick_mode && held_m)) {
            bullet_active = 1;
            bullet_x = ship_x + 3;
            bullet_y = ship_y - 2;
            shots_no++;
            fire_cool = 10;
            tone_set(140, 8, 3);
            box(bullet_x, bullet_y, 1, 2, COL_BULLET);
        }
    }
    if (bullet_active) {
        box(bullet_x, bullet_y, 1, 2, COL_BG);
        bullet_y -= 2;
        if (bullet_y < 5) {
            bullet_active = 0;
        } else {
            box(bullet_x, bullet_y, 1, 2, COL_BULLET);
            for (i = 0; i < NALIENS; i++) {
                if (!alien_alive[i])
                    continue;
                if (bullet_x >= alien_x[i]
                    && bullet_x <= alien_x[i] + 4
                    && bullet_y <= alien_y[i] + 2
                    && bullet_y + 1 >= alien_y[i] - 1) {
                    erase_alien(i);
                    box(bullet_x, bullet_y, 1, 2,
                        COL_BG);
                    alien_alive[i] = 0;
                    alien_count--;
                    wave_kills++;
                    kills_no++;
                    hits_no++;
                    score += 10 + skill_mode * 2;
                    bullet_active = 0;
                    tone_set(90, 12, 8);
                    sync_score();
                    break;
                }
            }
            if (game_state == 2 && alien_count <= 0) {
                next_wave();
                return;
            }
        }
    }

    /* aliens descem balancando */
    alien_timer--;
    if (alien_timer <= 0) {
        interval = 12 - skill_mode - level_no;
        if (interval < 3)
            interval = 3;
        alien_timer = interval;
        for (i = 0; i < NALIENS; i++) {
            if (!alien_alive[i])
                continue;
            erase_alien(i);
            alien_y[i]++;
            if ((alien_y[i] & 3) == 0)
                alien_x[i]++;
            else if ((alien_y[i] & 3) == 2)
                alien_x[i]--;
            if (alien_x[i] < 1) alien_x[i] = 1;
            if (alien_x[i] > 58) alien_x[i] = 58;
            if (alien_y[i] >= 43) {
                /* pousou: custa uma vida e volta
                 * ao topo da chuva */
                alien_y[i] = 7;
                alien_x[i] = 4 + rnd(52);
                draw_alien(i);
                if (invuln_timer == 0) {
                    lose_life();
                    if (game_state != 2)
                        return;
                }
            } else {
                draw_alien(i);
            }
        }
        draw_ship();
        draw_ground();
    }

    /* bomba alienigena */
    if (!bomb_active) {
        bomb_timer--;
        if (bomb_timer <= 0) {
            bomb_timer = 45 + rnd(40);
            i = rnd(NALIENS);
            if (alien_alive[i]) {
                bomb_active = 1;
                bomb_x = alien_x[i] + 2;
                bomb_y = alien_y[i] + 3;
                box(bomb_x, bomb_y, 1, 2, COL_BOMB);
            }
        }
    } else if ((frame_no & 1) == 0) {
        box(bomb_x, bomb_y, 1, 2, COL_BG);
        bomb_y++;
        if (bomb_y > 44) {
            bomb_active = 0;
            draw_ground();
        } else {
            box(bomb_x, bomb_y, 1, 2, COL_BOMB);
            if (invuln_timer == 0
                && bomb_x >= ship_x
                && bomb_x <= ship_x + 6
                && bomb_y + 1 >= ship_y
                && bomb_y <= ship_y + 2) {
                box(bomb_x, bomb_y, 1, 2, COL_BG);
                bomb_active = 0;
                erase_ship();
                draw_ship();
                lose_life();
                if (game_state != 2)
                    return;
            }
        }
    }

    /* colisao alien x nave */
    if (invuln_timer == 0) {
        for (i = 0; i < NALIENS; i++) {
            if (!alien_alive[i])
                continue;
            if (alien_y[i] + 2 >= ship_y
                && alien_y[i] <= ship_y + 2
                && alien_x[i] + 4 >= ship_x
                && alien_x[i] <= ship_x + 6) {
                erase_alien(i);
                alien_y[i] = 7;
                alien_x[i] = 4 + rnd(52);
                draw_alien(i);
                erase_ship();
                draw_ship();
                lose_life();
                break;
            }
        }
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
    round_no = 10801;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 3;
    level_no = 1;
    score = 0;
    lives_no = 3;
    kills_no = 0;
    shots_no = 0;
    hits_no = 0;
    ship_x = 29;
    ship_y = 41;
    alien_count = 12;
    bullet_active = 0;
    bomb_active = 0;
    end_reason = 0;
    rng_no = 12345U;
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
                skill_mode++;
                if (skill_mode > 10) skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                skill_mode--;
                if (skill_mode < 1) skill_mode = 10;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\' || ev_char == '[')
                setup_game();
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
