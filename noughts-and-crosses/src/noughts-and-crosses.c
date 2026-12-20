/*
 * NOUGHTS AND CROSSES ZX81 -> MC-1000
 * TROCA DECLARADA: o pedido era
 * UNBEATABLE, sem edicao ZX81
 * confirmada (registro no arquivo
 * Sinclair: CSSCGC 2011, Laszlo Simon,
 * sem maquina ZX81 registrada; e
 * titulo do concurso de jogos do
 * Spectrum). O substituto, no tema do
 * adversario invencivel, e NOUGHTS AND
 * CROSSES (jogo da velha), classico
 * com edicao ZX81 confirmada na
 * Cassette 50 (Cascade, 1983, edicao
 * ZX81) e versoes de revista da era
 * (Sinclair User, 1982, o ZX81 que
 * aprende e fica invencivel). Slug
 * "noughts-and-crosses" ausente dos
 * 380 titulos do repositorio e
 * reservado na sequencia 96.
 * Recriacao original, sem ROM, codigo
 * ou arte copiados.
 * Adaptacoes declaradas: tabuleiro
 * 3x3 com cursor, voce e o X e o
 * computador o O, placar de vitorias
 * e empates entre rodadas, recorde,
 * tres niveis (A no titulo): 1 facil
 * (aleatorio), 2 medio (vence e
 * bloqueia) e 3 INVENCIVEL
 * (estrategia perfeita, nunca perde,
 * o tema do pedido), dois jogadores
 * no teclado (2 no titulo) e quem
 * alterna a cada rodada.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 96, conjunto ZX 81 - MC 1000.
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
/* ---------------- o jogo: NOUGHTS AND CROSSES ----------------
 * Jogo da velha 3x3 contra o computador
 * (nivel 3 invencivel) ou a dois.
 * Adaptacoes declaradas no cabecalho. */
#if defined(SG6)
#define COL_BG     4
#define COL_GRID   1
#define COL_X      3
#define COL_O      2
#define COL_CUR    1
#define COL_WIN    0
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_GRID   0
#define COL_X      0
#define COL_O      0
#define COL_CUR    0
#define COL_WIN    0
#else
/* CG6: fundo azul, grade e texto
 * amarelos, X vermelho, O verde */
#define COL_BG     2
#define COL_GRID   1
#define COL_X      3
#define COL_O      0
#define COL_CUR    1
#define COL_WIN    1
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
/* estado da partida (legivel no smoke) */
int board_no[9];
int turn_no, starter_no, matches_no;
int wins_x, wins_o, draws_no, moves_no;
int win_line, last_move, cpu_no;
static int tone_timer, noise_on;
static int prev_held;
static unsigned int rng_state;
static int move_cd;

static const int win_lines[8][3] = {
    {0,1,2},{3,4,5},{6,7,8},{0,3,6},
    {1,4,7},{2,5,8},{0,4,8},{2,4,6}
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

static int winner(void)
{
    int i, a;
    for (i = 0; i < 8; i++) {
        a = board_no[win_lines[i][0]];
        if (a != 0
            && a == board_no[win_lines[i][1]]
            && a == board_no[win_lines[i][2]]) {
            win_line = i;
            return a;
        }
    }
    return 0;
}

static int board_full(void)
{
    int i;
    for (i = 0; i < 9; i++)
        if (board_no[i] == 0)
            return 0;
    return 1;
}

static void sync_score(void)
{
    int i, empty;
    score = (unsigned int)(wins_x * 100
            + draws_no * 30 + moves_no);
    if (score > hi_score)
        hi_score = score;
    round_no = 9600 + matches_no;
    level_no = skill_mode;
    empty = 9 - moves_no;
    lives = empty;
    time_left = empty;
    quota_no = 9;
    enemy_no = wins_o;
    guard_no = moves_no;
    treasure_left = draws_no;
    treasure_got = wins_x;
    lamp_left = empty;
    exit_open = win_line >= 0 ? 1 : 0;
    exit_x = last_move;
    exit_y = turn_no;
    target_x = cell_x;
    target_y = cell_y;
    player_x = cell_x;
    player_y = cell_y;
    facing_no = turn_no;
    kills_no = wins_x;
    deaths = wins_o;
    dist_no = matches_no;
    scroll_no = cpu_no;
    speed_no = skill_mode;
    hits_no = moves_no;
    shots_no = moves_no;
    cross_no = draws_no;
    timer_no = empty;
    phase_no = end_reason;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = i % 3;
        guard_y[i] = i / 3;
        guard_speed[i] = 1;
        guard_state[i] = i < 9 ? board_no[i] : 0;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = i;
        treasure_y[i] = wins_x;
        treasure_state[i] = i < wins_x ? 1 : 0;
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

/* tabuleiro: grade, X, O e cursor */
#define BX 37
#define BY 34
#define CELL 18

static void draw_mark(int idx, unsigned char c)
{
    int x, y, i;
    x = BX + (idx % 3) * CELL;
    y = BY + (idx / 3) * CELL;
    if (board_no[idx] == 1) {
        for (i = 0; i < 5; i++) {
            box_log(x + 4 + i * 2, y + 4 + i * 2,
                    3, 3, c);
            box_log(x + 12 - i * 2, y + 4 + i * 2,
                    3, 3, c);
        }
    } else if (board_no[idx] == 2) {
        box_log(x + 5, y + 3, 8, 3, c);
        box_log(x + 5, y + 12, 8, 3, c);
        box_log(x + 3, y + 5, 3, 8, c);
        box_log(x + 12, y + 5, 3, 8, c);
    }
}

static void draw_board(void)
{
    int i, cx, cy;
    box_log(0, 32, 128, 64, COL_BG);
    box_log(BX - 2, BY - 2, CELL * 3 + 4, 2,
            COL_GRID);
    box_log(BX - 2, BY + CELL * 3, CELL * 3 + 4,
            2, COL_GRID);
    box_log(BX - 2, BY - 2, 2, CELL * 3 + 4,
            COL_GRID);
    box_log(BX + CELL * 3, BY - 2, 2,
            CELL * 3 + 4, COL_GRID);
    box_log(BX + CELL - 1, BY, 2, CELL * 3,
            COL_GRID);
    box_log(BX + CELL * 2 - 1, BY, 2, CELL * 3,
            COL_GRID);
    box_log(BX, BY + CELL - 1, CELL * 3, 2,
            COL_GRID);
    box_log(BX, BY + CELL * 2 - 1, CELL * 3, 2,
            COL_GRID);
    for (i = 0; i < 9; i++)
        if (board_no[i] != 0)
            draw_mark(i, board_no[i] == 1
                         ? COL_X : COL_O);
    if (win_line >= 0)
        for (i = 0; i < 3; i++)
            draw_mark(win_lines[win_line][i],
                      COL_WIN);
    if (game_state == 2) {
        cx = BX + cell_x * CELL;
        cy = BY + cell_y * CELL;
        box_log(cx, cy, CELL, 2, COL_CUR);
        box_log(cx, cy + CELL - 2, CELL, 2,
                COL_CUR);
        box_log(cx, cy, 2, CELL, COL_CUR);
        box_log(cx + CELL - 2, cy, 2, CELL,
                COL_CUR);
    }
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "X ", wins_x);
    pair(buf, " O ", wins_o);
    pair(buf, " E ", draws_no);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    if (game_state == 3) {
        if (end_reason == 1)
            scat(buf, "X VENCEU!");
        else if (end_reason == 2)
            scat(buf, "O VENCEU!");
        else
            scat(buf, "EMPATE!");
    } else {
        pair(buf, "RODADA ", matches_no);
        scat(buf, turn_no == 1 ? " VEZ X"
                               : " VEZ O");
    }
    panel_line(1, buf, C_ACC);
}

static void draw_field(void)
{
    clear_screen();
    draw_header();
    draw_board();
    panel_line(6, skill_mode == 3 && players_mode == 1
               ? "NIVEL IMBATIVEL"
               : players_mode == 2
               ? "DOIS JOGADORES" : "VOCE E O X",
               C_ACC);
    panel_line(10, "A Z O P M MARCA", C_TXT);
    panel_line(11, "T TITULO", C_TXT);
    sync_score();
}

static void draw_title(void)
{
    static const char *const ls[5] = {"NOUGHTS AND",
        "CROSSES", "JOGO DA VELHA",
        "NIVEL IMBATIVEL", "M OU FOGO"};
    char buf[36];
    int i;
    clear_screen();
    for (i = 0; i < 9; i++)
        board_no[i] = 0;
    board_no[0] = 1; board_no[4] = 2;
    board_no[8] = 1; board_no[2] = 2;
    win_line = -1;
    draw_board();
    panel_lines(ls, 5, 6);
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
        "TRES EM LINHA", "A Z O P MOVE",
        "M MARCA A CASA", "VOCE X CPU O",
        "NIVEL IMBATIVEL", "2 DOIS JOGADORES",
        "COMECA ALTERNADO"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_round_end(void)
{
    char buf[40];
    draw_header();
    draw_board();
    panel_line(6, end_reason == 1 ? "X VENCEU!"
               : end_reason == 2 ? "O VENCEU!"
               : "EMPATE!", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M PROXIMA RODADA", C_TXT);
    panel_line(11, "T TITULO", C_TXT);
    sync_score();
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static int find_line_move(int who)
{
    int i, j, empty, count;
    for (i = 0; i < 8; i++) {
        count = 0;
        empty = -1;
        for (j = 0; j < 3; j++) {
            if (board_no[win_lines[i][j]] == who)
                count++;
            else if (board_no[win_lines[i][j]] == 0)
                empty = win_lines[i][j];
        }
        if (count == 2 && empty >= 0)
            return empty;
    }
    return -1;
}

/* Estrategia perfeita do nivel 3 (sem
 * recursao): vencer, bloquear, garfo,
 * bloquear garfo, centro, canto oposto,
 * canto, lado. Verificada exaustivamente
 * contra todas as linhas do X, comecando
 * o X ou o O: nunca perde. */
static int threats_no(int who)
{
    int i, j, count, empty, total;
    total = 0;
    for (i = 0; i < 8; i++) {
        count = 0;
        empty = 0;
        for (j = 0; j < 3; j++) {
            if (board_no[win_lines[i][j]] == who)
                count++;
            else if (board_no[win_lines[i][j]] == 0)
                empty++;
        }
        if (count == 2 && empty == 1)
            total++;
    }
    return total;
}

static int fork_count;
static int fork_move(int who)
{
    int i, first;
    first = -1;
    fork_count = 0;
    for (i = 0; i < 9; i++) {
        if (board_no[i] == 0) {
            board_no[i] = who;
            if (threats_no(who) >= 2) {
                if (first < 0)
                    first = i;
                fork_count++;
            }
            board_no[i] = 0;
        }
    }
    return first;
}

static int cpu_choose(void)
{
    int i, best, val, pick, n;
    static const int pref[9] =
        {4, 0, 2, 6, 8, 1, 3, 5, 7};
    if (skill_mode == 3) {
        static const int sides[9] =
            {1, 3, 5, 7, 0, 2, 6, 8, 4};
        static const int corners[4] = {0, 2, 6, 8};
        pick = find_line_move(2);
        if (pick >= 0)
            return pick;
        pick = find_line_move(1);
        if (pick >= 0)
            return pick;
        pick = fork_move(2);
        if (pick >= 0)
            return pick;
        pick = fork_move(1);
        if (fork_count == 1)
            return pick;
        if (fork_count > 1) {
            /* jogada forcante: cria ameaca que
             * o X tem de bloquear sem criar
             * duas ameacas de uma vez */
            for (n = 0; n < 9; n++) {
                i = sides[n];
                if (board_no[i] == 0) {
                    int tcell, ok;
                    board_no[i] = 2;
                    tcell = find_line_move(2);
                    ok = 0;
                    if (tcell >= 0) {
                        board_no[tcell] = 1;
                        if (winner() != 1
                            && threats_no(1) <= 1)
                            ok = 1;
                        board_no[tcell] = 0;
                    }
                    board_no[i] = 0;
                    if (ok)
                        return i;
                }
            }
            for (n = 0; n < 4; n++)
                if (board_no[corners[n]] == 0)
                    return corners[n];
            for (n = 0; n < 4; n++)
                if (board_no[sides[n]] == 0)
                    return sides[n];
        }
        if (board_no[4] == 0)
            return 4;
        if (board_no[0] == 1 && board_no[8] == 0)
            return 8;
        if (board_no[8] == 1 && board_no[0] == 0)
            return 0;
        if (board_no[2] == 1 && board_no[6] == 0)
            return 6;
        if (board_no[6] == 1 && board_no[2] == 0)
            return 2;
        for (n = 0; n < 4; n++)
            if (board_no[corners[n]] == 0)
                return corners[n];
        for (n = 0; n < 4; n++)
            if (board_no[sides[n]] == 0)
                return sides[n];
        return -1;
    }
    if (skill_mode == 2) {
        pick = find_line_move(2);
        if (pick >= 0)
            return pick;
        pick = find_line_move(1);
        if (pick >= 0)
            return pick;
        for (i = 0; i < 9; i++)
            if (board_no[pref[i]] == 0)
                return pref[i];
        return -1;
    }
    /* nivel 1: aleatorio entre as livres */
    n = 0;
    for (i = 0; i < 9; i++)
        if (board_no[i] == 0)
            n++;
    if (n == 0)
        return -1;
    pick = (int)(rnd() % (unsigned int)n);
    for (i = 0; i < 9; i++) {
        if (board_no[i] == 0) {
            if (pick == 0)
                return i;
            pick--;
        }
    }
    return -1;
}

static void finish_round(int w)
{
    end_reason = w;
    if (w == 1)
        wins_x++;
    else if (w == 2)
        wins_o++;
    else
        draws_no++;
    clues_no++;
    game_state = 3;
    sync_score();
    draw_round_end();
    if (w == 1)
        sfx_fanfare();
    else if (w == 2)
        sfx_bad();
    else
        sfx_flag();
}

static void place(int idx, int who)
{
    int w;
    board_no[idx] = who;
    last_move = idx;
    moves_no++;
    win_line = -1;
    w = winner();
    if (w != 0) {
        finish_round(w);
        return;
    }
    if (board_full()) {
        win_line = -1;
        finish_round(0);
        return;
    }
    turn_no = who == 1 ? 2 : 1;
    sync_score();
    draw_header();
    draw_board();
}

static void cpu_turn(void)
{
    int idx;
    idx = cpu_choose();
    if (idx < 0)
        return;
    cpu_no++;
    tone_set(200, 9, 4);
    place(idx, 2);
}

static void start_round(void)
{
    int i;
    for (i = 0; i < 9; i++)
        board_no[i] = 0;
    matches_no++;
    moves_no = 0;
    win_line = -1;
    end_reason = 0;
    last_move = -1;
    cell_x = 1;
    cell_y = 1;
    turn_no = starter_no;
    starter_no = starter_no == 1 ? 2 : 1;
    prev_held = 0;
    move_cd = 0;
    game_state = 2;
    sync_score();
    draw_field();
    if (players_mode == 1 && turn_no == 2)
        cpu_turn();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(96082 + frame_no * 97 +
                               games * 7919);
    (void)rnd();
    wins_x = 0;
    wins_o = 0;
    draws_no = 0;
    matches_no = 0;
    cpu_no = 0;
    clues_no = 0;
    starter_no = 1;
    cur_player = 0;
    score = 0;
    start_round();
    sfx_flag();
}

static void play_frame(int input)
{
    int held, edge, idx;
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
    if (move_cd > 0)
        move_cd--;
    if ((edge & 15) && move_cd == 0) {
        if (edge & 1) {
            cell_x--;
            if (cell_x < 0) cell_x = 0;
        }
        if (edge & 2) {
            cell_x++;
            if (cell_x > 2) cell_x = 2;
        }
        if (edge & 4) {
            cell_y--;
            if (cell_y < 0) cell_y = 0;
        }
        if (edge & 8) {
            cell_y++;
            if (cell_y > 2) cell_y = 2;
        }
        move_cd = 3;
        sync_score();
        draw_board();
        tone_set(320, 6, 2);
    }
    if (edge & 16) {
        idx = cell_y * 3 + cell_x;
        if (board_no[idx] == 0) {
            tone_set(140, 9, 4);
            place(idx, turn_no);
            if (game_state == 2
                && players_mode == 1
                && turn_no == 2)
                cpu_turn();
        } else
            sfx_bad();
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
    round_no = 9601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    matches_no = 0;
    wins_x = 0;
    wins_o = 0;
    draws_no = 0;
    moves_no = 0;
    win_line = -1;
    last_move = -1;
    cpu_no = 0;
    turn_no = 1;
    starter_no = 1;
    cell_x = 1;
    cell_y = 1;
    lives = 9;
    level_no = 2;
    quota_no = 9;
    clues_no = 0;
    hits_no = 0;
    shots_no = 0;
    phase_no = 0;
    for (i = 0; i < 9; i++)
        board_no[i] = 0;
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
        } else if (game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\' || ev_char == '[')
                start_round();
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
