/*
 * LOVE AND DEATH ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Silent
 * Hill f (Konami, 2025, PS5/Xbox Series/
 * Windows), sem edicao ZX81. O substituto
 * e LOVE AND DEATH (1982), classico ZX81
 * da Automata UK (Mel Croucher): o ciclo
 * da vida, da juventude a velhice, com a
 * Morte no encalco. Slug "love-and-death"
 * ausente dos 368 titulos do repositorio
 * e reservado na sequencia 93. Recriacao
 * original e bem-comportada, sem ROM,
 * codigo ou arte copiados.
 * Adaptacoes declaradas: labirinto de
 * 16x13 com 3 cenarios, 4 coracoes das
 * fases da vida por cenario (M/fogo
 * recolhe o coracao ao lado), figuras da
 * Morte perseguindo pelo caminho mais
 * curto, saida que abre com todos os
 * coracoes, tempo, 3 vidas (coracoes ja
 * recolhidos ficam), recorde, tres
 * habilidades e dois jogadores alternando
 * a cada vida perdida. Cenarios seguintes
 * giram os mapas, com Morte extra e menos
 * tempo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 93, conjunto ZX 81 - MC 1000.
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
/* ---------------- o jogo: LOVE AND DEATH ----------------
 * LOVE AND DEATH (1982), ZX81. Adaptacoes no cabecalho. */
#if defined(SG6)
#define COL_FLOOR  4
#define COL_WALLC  2
#define COL_SAFE   1
#define COL_GUARD  3
#define COL_PLAYER 0
#define COL_EXIT   1
#define COL_DARK   4
#define COL_LIGHT  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_FLOOR  1
#define COL_WALLC  0
#define COL_SAFE   0
#define COL_GUARD  0
#define COL_PLAYER 0
#define COL_EXIT   0
#define COL_DARK   0
#define COL_LIGHT  1
#else
/* CG6: chao verde, paredes azuis,
 * cofres amarelos, guardas vermelhos,
 * ladrao amarelo, saida vermelha */
#define COL_FLOOR  0
#define COL_WALLC  2
#define COL_SAFE   3
#define COL_GUARD  0
#define COL_PLAYER 1
#define COL_EXIT   3
#define COL_DARK   0
#define COL_LIGHT  1
#endif

#define MAXOPP 4
#define MAXPICK 6
#define COLS 16
#define ROWS 13
#define CELL_W 8
#define CELL_H 12
#define FIELD_Y 24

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
unsigned char maze_cells[COLS * ROWS];
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held;
static unsigned int timer_deadline;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;
static int move_cd, guard_cd, crack_cd;
static int start_cx, start_cy, exit_cx, exit_cy;
static int guard_cx[MAXOPP], guard_cy[MAXOPP];
static int safe_cx[MAXPICK], safe_cy[MAXPICK];
static int safe_val[MAXPICK];

static const char *const maps[3] = {
    "################"
    "#P...#....S....#"
    "#.##.#.##.####.#"
    "#....#....#....#"
    "#.####.##.#.##.#"
    "#S.....#..#..G.#"
    "###.##.#.##.#..#"
    "#...#..#....#..#"
    "#.###.####.###.#"
    "#.....S..#.....#"
    "#.##.###.#.###.#"
    "#G...#...S...#E#"
    "################",
    "################"
    "#S..#.....#...G#"
    "#.###.###.#.##.#"
    "#...#...#.#..S.#"
    "###.#.###.####.#"
    "#...#.....#..S.#"
    "#.#####.#.#.##.#"
    "#.....#.#.#....#"
    "#.###.#...####.#"
    "#...#.#.##.....#"
    "#G#...#....###.#"
    "#P..S....#....E#"
    "################",
    "################"
    "#P....#....#..S#"
    "#.##..#..#.#.#.#"
    "#..#..##.#...#.#"
    "#..#.....#####.#"
    "#.####.#..S..#.#"
    "#S...#.#.###.#.#"
    "####.#...#...#.#"
    "#....#####.#G#.#"
    "#.##.....#.#...#"
    "#..#.###.#.###.#"
    "#G...#..S....#E#"
    "################"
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

static int cell_px(int cx) { return cx * CELL_W; }
static int cell_py(int cy) { return FIELD_Y + cy * CELL_H; }

static int is_wall(int cx, int cy)
{
    if (cx < 0 || cy < 0 || cx >= COLS || cy >= ROWS)
        return 1;
    return maze_cells[cy * COLS + cx] == '#';
}

static int level_time(void)
{
    int t = 105 - skill_mode * 10 - level_no * 3;
    if (t < 55) t = 55;
    return t;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9200 + level_no;
    time_left = timer_no;
    treasure_got = clues_no;
    treasure_left = quota_no - treasure_got;
    if (treasure_left < 0) treasure_left = 0;
    lamp_left = treasure_left;
    exit_open = treasure_left == 0;
    exit_x = cell_px(exit_cx);
    exit_y = cell_py(exit_cy);
    target_x = exit_x;
    target_y = exit_y;
    guard_no = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]) {
            guard_no++;
            if (guard_no == 1) {
                target_x = guard_x[i];
                target_y = guard_y[i];
            }
        }
    enemy_no = guard_no;
    cell_x = player_x / CELL_W;
    cell_y = (player_y - FIELD_Y) / CELL_H;
    facing_no = speed_no;
    kills_no = hits_no;
    dist_no = cell_x;
    scroll_no = cell_y;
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
        + clues_no * 131;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " C", clues_no);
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
        pair(buf, "VIDA ", level_no);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " CORAC ", clues_no);
        pair(buf, "/", quota_no);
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
        scat(buf, "PEGO PELA MORTE!");
    else if (msg_id == 2)
        scat(buf, "CORACAO DA VIDA!");
    else if (msg_id == 3)
        scat(buf, "SAIDA ABERTA! VIVA!");
    else if (msg_id == 4)
        scat(buf, "SEM TEMPO!");
    else if (msg_id == 5)
        scat(buf, "VIDA COMPLETA!");
    else if (msg_id == 6)
        scat(buf, "FALTA CORACAO P/ SAIR!");
    else
        scat(buf, "PEGUE CORACOES COM M!");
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

static void draw_cell(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy), i;
    if (is_wall(cx, cy)) {
        box_log(x, y, CELL_W, CELL_H, COL_WALLC);
#ifdef MONO
        box_log(x + 1, y + 1, CELL_W - 2, 2, COL_LIGHT);
#endif
        return;
    }
    box_log(x, y, CELL_W, CELL_H, COL_FLOOR);
    if (cx == exit_cx && cy == exit_cy) {
        box_log(x + 1, y + 1, 6, 10, COL_EXIT);
        box_log(x + 2, y + 2, 4, 8, COL_LIGHT);
        box_log(x + 3, y + 4, 2, 3, COL_EXIT);
        return;
    }
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i] && safe_cx[i] == cx
            && safe_cy[i] == cy) {
            /* coracao da fase da vida */
            box_log(x + 1, y + 2, 3, 3, COL_SAFE);
            box_log(x + 4, y + 2, 3, 3, COL_SAFE);
            box_log(x + 1, y + 4, 6, 3, COL_SAFE);
            box_log(x + 2, y + 7, 4, 2, COL_SAFE);
            box_log(x + 3, y + 9, 2, 2, COL_SAFE);
            return;
        }
}

static void draw_player_at(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    /* viajante: cabelo, rosto, corpo, coracao */
    box_log(x + 1, y + 1, 6, 2, COL_DARK);
    box_log(x + 2, y + 3, 4, 3, COL_PLAYER);
    box_log(x + 2, y + 6, 4, 4, COL_PLAYER);
    box_log(x + 5, y + 7, 3, 3, COL_LIGHT);
    box_log(x + 2, y + 10, 2, 2, COL_DARK);
    box_log(x + 5, y + 10, 2, 2, COL_DARK);
}

static void draw_guard_at(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    /* Morte: capuz, rosto palido, manto, foice */
    box_log(x + 1, y + 1, 6, 3, COL_GUARD);
    box_log(x + 2, y + 3, 4, 3, COL_LIGHT);
    box_log(x + 1, y + 6, 6, 4, COL_GUARD);
    box_log(x, y + 2, 1, 8, COL_DARK);
    box_log(x, y + 2, 3, 1, COL_LIGHT);
    box_log(x + 2, y + 10, 2, 2, COL_DARK);
    box_log(x + 5, y + 10, 2, 2, COL_DARK);
}

static int prev_pcx, prev_pcy;
static int prev_gcx[MAXOPP], prev_gcy[MAXOPP];

static void save_prev(void)
{
    int i;
    prev_pcx = cell_x;
    prev_pcy = cell_y;
    for (i = 0; i < MAXOPP; i++) {
        prev_gcx[i] = guard_cx[i];
        prev_gcy[i] = guard_cy[i];
    }
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_guard_at(guard_cx[i], guard_cy[i]);
    draw_player_at(cell_x, cell_y);
}

static void erase_entities(void)
{
    int i;
    draw_cell(prev_pcx, prev_pcy);
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_cell(prev_gcx[i], prev_gcy[i]);
}

static void draw_field(void)
{
    int cx, cy;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    sync_score();
    draw_entities();
    save_prev();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
    for (i = 0; i < 8; i++)
        box_log(8 + i * 14, 8, 10, 12, COL_GUARD);
    box_log(20, 26, 6, 8, COL_SAFE);
    box_log(56, 26, 6, 8, COL_SAFE);
    box_log(92, 26, 6, 8, COL_SAFE);
    draw_player_at(4, 1);
    draw_guard_at(11, 1);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"LOVE AND DEATH",
        "ZX81 1982", "PEGUE CORACOES",
        "FUJA DA MORTE", "VIVA CADA FASE",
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
        "O P A Z ANDA", "M PEGA CORACAO",
        "CORACAO VALE PONTOS", "MORTE PEGA = VIDA",
        "TODOS OS CORACOES", "ABREM A SAIDA",
        "SEM TEMPO - T"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA JORNADA!", C_ACC);
    buf[0] = 0;
    pair(buf, "VIDA ", level_no);
    pair(buf, " VIDAS ", cross_no);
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
    if (score >= 1500)
        scat(buf, "VIDA LONGA!");
    else if (score >= 600)
        scat(buf, "BOA JORNADA");
    else
        scat(buf, "TREINE MAIS");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void setup_level(void)
{
    const char *m = maps[(level_no - 1) % 3];
    int cx, cy, ns = 0, ng = 0, i;
    for (i = 0; i < MAXOPP; i++)
        guard_state[i] = 0;
    for (i = 0; i < MAXPICK; i++)
        treasure_state[i] = 0;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++) {
            char c = m[cy * COLS + cx];
            maze_cells[cy * COLS + cx] =
                (unsigned char)(c == '#' ? '#' : '.');
            if (c == 'P') {
                start_cx = cx; start_cy = cy;
            } else if (c == 'E') {
                exit_cx = cx; exit_cy = cy;
            } else if (c == 'S' && ns < MAXPICK) {
                safe_cx[ns] = cx; safe_cy[ns] = cy;
                safe_val[ns] = 100 + (int)(rnd() & 3) * 50
                    + level_no * 10;
                treasure_x[ns] = cell_px(cx);
                treasure_y[ns] = cell_py(cy);
                treasure_state[ns] = 1;
                ns++;
            } else if (c == 'G' && ng < MAXOPP) {
                guard_cx[ng] = cx; guard_cy[ng] = cy;
                guard_x[ng] = cell_px(cx);
                guard_y[ng] = cell_py(cy);
                guard_speed[ng] = 1;
                guard_state[ng] = 1;
                ng++;
            }
        }
    /* bancos seguintes: guarda extra em
     * canto livre, ate o teto */
    if (level_no >= 3 && ng < MAXOPP
        && !is_wall(14, 1)) {
        guard_cx[ng] = 14; guard_cy[ng] = 1;
        guard_x[ng] = cell_px(14);
        guard_y[ng] = cell_py(1);
        guard_speed[ng] = 1;
        guard_state[ng] = 1;
        ng++;
    }
    quota_no = ns;
    clues_no = 0;
    cell_x = start_cx;
    cell_y = start_cy;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
}

static void setup_level_keep(void);

static void start_sector(int fresh)
{
    phase_no = 1;
    if (fresh)
        setup_level();
    else {
        int i;
        cell_x = start_cx;
        cell_y = start_cy;
        player_x = cell_px(cell_x);
        player_y = cell_py(cell_y);
        for (i = 0; i < MAXOPP; i++)
            if (guard_state[i]) {
                /* guardas voltam aos postos:
                 * relidos do mapa */
            }
        setup_level_keep();
    }
    timer_no = level_time();
    timer_deadline = ticks + 368U;
    prev_held = 0;
    move_cd = 0;
    guard_cd = 0;
    crack_cd = 0;
    speed_no = skill_mode;
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void setup_level_keep(void)
{
    /* morte: cofres ja abertos continuam
     * abertos; ladrao e guardas recomecam */
    int saved_state[MAXPICK];
    int saved_clues = clues_no, i;
    for (i = 0; i < MAXPICK; i++)
        saved_state[i] = treasure_state[i];
    setup_level();
    for (i = 0; i < MAXPICK; i++)
        treasure_state[i] = saved_state[i];
    clues_no = saved_clues;
}

static void respawn(void)
{
    start_sector(0);
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(92082 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    reveal_no = 0;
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
    box_log(player_x, player_y + 2, 8, 3, COL_GUARD);
    box_log(player_x, player_y + 7, 8, 3, COL_LIGHT);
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
    set_msg(5);
    tone_set(90, 9, 8);
    sync_score();
    draw_header();
}

/* BFS do guarda ate o ladrao: primeiro passo */
static unsigned char bfs_dist[COLS * ROWS];
static unsigned char bfs_q[COLS * ROWS];

static void guard_step(int gi)
{
    int head = 0, tail = 0, i, cx, cy, d;
    static const signed char dx[4] = {1, -1, 0, 0};
    static const signed char dy[4] = {0, 0, 1, -1};
    for (i = 0; i < COLS * ROWS; i++)
        bfs_dist[i] = 255;
    bfs_q[tail++] = (unsigned char)(cell_y * COLS + cell_x);
    bfs_dist[cell_y * COLS + cell_x] = 0;
    while (head < tail) {
        int cur = bfs_q[head++];
        cx = cur % COLS;
        cy = cur / COLS;
        for (d = 0; d < 4; d++) {
            int nx = cx + dx[d], ny = cy + dy[d];
            if (is_wall(nx, ny))
                continue;
            if (bfs_dist[ny * COLS + nx] != 255)
                continue;
            bfs_dist[ny * COLS + nx] =
                (unsigned char)(bfs_dist[cur] + 1);
            bfs_q[tail++] = (unsigned char)(ny * COLS + nx);
        }
    }
    cx = guard_cx[gi];
    cy = guard_cy[gi];
    {
        int best = bfs_dist[cy * COLS + cx];
        int bx = cx, by = cy;
        for (d = 0; d < 4; d++) {
            int nx = cx + dx[d], ny = cy + dy[d], nd;
            if (is_wall(nx, ny))
                continue;
            nd = bfs_dist[ny * COLS + nx];
            if (nd != 255 && nd < best) {
                best = nd;
                bx = nx;
                by = ny;
            }
        }
        guard_cx[gi] = bx;
        guard_cy[gi] = by;
        guard_x[gi] = cell_px(bx);
        guard_y[gi] = cell_py(by);
    }
}

static void crack_safe(void)
{
    int i;
    if (crack_cd > 0)
        return;
    shots_no++;
    crack_cd = 8;
    for (i = 0; i < MAXPICK; i++) {
        int adx = safe_cx[i] - cell_x;
        int ady = safe_cy[i] - cell_y;
        if (adx < 0) adx = -adx;
        if (ady < 0) ady = -ady;
        if (treasure_state[i] && adx + ady <= 1) {
            treasure_state[i] = 0;
            clues_no++;
            hits_no++;
            score += (unsigned int)safe_val[i];
            draw_cell(safe_cx[i], safe_cy[i]);
            if (clues_no >= quota_no) {
                set_msg(3);
                draw_cell(exit_cx, exit_cy);
            } else
                set_msg(2);
            tone_set(128, 9, 5);
            sync_score();
            draw_header();
            return;
        }
    }
    tone_set(300, 6, 3);
}

static void play_frame(int input)
{
    int held, edge, i, dx = 0, dy = 0;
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
    if (edge & 16)
        crack_safe();
    if (move_cd > 0) move_cd--;
    if (held & 1) dx = -1;
    if (held & 2) dx = 1;
    if (held & 4) dy = -1;
    if (held & 8) dy = 1;
    if ((dx || dy) && move_cd == 0) {
        int nx = cell_x + dx, ny = cell_y + dy;
        if (dx && dy) {
            if (!is_wall(nx, cell_y))
                ny = cell_y;
            else if (!is_wall(cell_x, ny))
                nx = cell_x;
            else {
                nx = cell_x;
                ny = cell_y;
            }
        }
        if (!is_wall(nx, ny)
            && (nx != cell_x || ny != cell_y)) {
            cell_x = nx;
            cell_y = ny;
            player_x = cell_px(cell_x);
            player_y = cell_py(cell_y);
            move_cd = 5;
            reveal_no++;
        }
    }
    /* guardas perseguem, mais devagar que
     * o ladrao; habilidade acelera */
    guard_cd++;
    if (guard_cd >= 20 - skill_mode * 3) {
        guard_cd = 0;
        for (i = 0; i < MAXOPP; i++)
            if (guard_state[i])
                guard_step(i);
    }
    erase_entities();
    draw_entities();
    save_prev();
    draw_header();
    draw_msg();
    /* pego? */
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i] && guard_cx[i] == cell_x
            && guard_cy[i] == cell_y) {
            die(1);
            return;
        }
    /* saida */
    if (cell_x == exit_cx && cell_y == exit_cy) {
        if (clues_no >= quota_no) {
            sector_done();
            return;
        }
        if (msg_id != 6)
            set_msg(6);
    }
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
    round_no = 9201;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 85;
    reveal_no = 0;
    lamp_left = 4;
    phase_no = 1;
    kills_no = 0;
    quota_no = 4;
    treasure_left = 4;
    dist_no = 0;
    speed_no = 2;
    player_x = 8;
    player_y = 36;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 104;
        guard_y[i] = 84;
        guard_speed[i] = 1;
        guard_state[i] = 0;
    }
    treasure_x[0] = 80;
    treasure_y[0] = 36;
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
            if (ev_char == 'T' || ev_char == 'M'
                || ev_char == '9'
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
