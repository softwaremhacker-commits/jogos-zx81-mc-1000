/*
 * MONEYGRABBER ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Mouse: P.I. For Hire, FPS noir da
 * Fumi Games/PlaySide lancado em
 * abril de 2026 para PC, PS5 e
 * Switch 2 (descricoes publicas:
 * Unity, detetive Jack Pepper em
 * Mouseburg) -- nao ha edicao ZX81
 * dele. O substituto e
 * MONEYGRABBER, arcade com edicao
 * ZX81 confirmada em listagem
 * publica (Sinclair Library:
 * Moneygrabber, 1984, ZX81 16K,
 * arcade, editor nao registrado).
 * Titulo e slug moneygrabber
 * conferidos com grep -i contra as
 * 402 pastas do repositorio e
 * contra o CATALOGO-ZX81.md:
 * ausentes dos dois. Pasta
 * reservada com mkdir na sequencia
 * 102, sem colidir com mazezam,
 * tank-attack e zx-galaxia.
 * Recriacao original: cenario,
 * desenho e codigo proprios, sem
 * ROM, codigo ou arte copiados.
 * Como a listagem publica so
 * confirma titulo/ano/plataforma,
 * as regras sao adaptacao declarada
 * desta conversao: moedas, sacos e
 * gemas caem das janelas do banco;
 * apanhe a cota da fase com o saco
 * (moeda 10, saco 25, gema 50, no
 * ar vale o dobro pulando com
 * M/fogo); bomba apanhada ou
 * explodindo perto no chao custa
 * uma das 3 vidas (extra aos 1500),
 * abaixar com Z no teclado ou
 * baixo/Q no joystick protege da
 * explosao (carga limitada).
 * Habilidade 0-6 com A e saco
 * normal/grande com 2 no titulo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 102, conjunto ZX 81 - MC 1000.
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
/* ---------------- o jogo: MONEYGRABBER ----------------
 * Moedas, sacos e gemas caem das
 * janelas do banco; apanhe a cota
 * da fase com o saco. Bombas caem
 * junto: apanhar ou deixar explodir
 * perto custa uma vida; abaixar
 * com Z/Q protege da explosao e
 * pular com M/fogo apanha no ar
 * valendo o dobro. */
#if defined(SG6)
#define COL_BG     4
#define COL_STAR   1
#define COL_BASE   0
#define COL_COIN   1
#define COL_BAG    0
#define COL_GEM    3
#define COL_BOMB   3
#define COL_BANK   2
#define COL_GND    2
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_STAR   0
#define COL_BASE   0
#define COL_COIN   0
#define COL_BAG    0
#define COL_GEM    0
#define COL_BOMB   0
#define COL_BANK   0
#define COL_GND    0
#else
/* CG6: ceu azul, banco vermelho,
 * moedas e saco amarelos, gema e
 * bombas vermelhas, chao verde */
#define COL_BG     2
#define COL_STAR   1
#define COL_BASE   3
#define COL_COIN   1
#define COL_BAG    0
#define COL_GEM    3
#define COL_BOMB   3
#define COL_BANK   3
#define COL_GND    0
#endif

#define MAXOPP 40
#define MAXPICK 6
#define NFALL 8
#define BASE_Y 158
#define KIND_COIN 0
#define KIND_BAG  1
#define KIND_GEM  2
#define KIND_BOMB 3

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
/* estado da queda */
static int fall_x[NFALL], fall_y[NFALL];
static int fall_vx[NFALL];
static unsigned char fall_on[NFALL];
static unsigned char fall_kind[NFALL];
static int prev_fire, msg_timer;
static int header_key, bottom_key, tone_timer, noise_on;
static int duck_charge, ducking, flash_no, invuln_t;
static int drop_timer, jump_t;
static int quota_total, quota_left;
static int next_extra, fall_parity;
static int field_dirty, prev_player_x, prev_player_y;
static int prev_fall_x[NFALL], prev_fall_y[NFALL];
static unsigned char prev_fall_on[NFALL];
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

static int sack_w(void)
{
    return players_mode == 2 ? 18 : 12;
}

static int drop_interval(void)
{
    int v = 34 - skill_mode * 2 - (level_no - 1) * 2;
    if (v < 20) v = 20;
    return v;
}

static void sync_score(void)
{
    int i, n, best_y;
    if (score > hi_score)
        hi_score = score;
    round_no = 10200 + level_no;
    quota_left = quota_total - wave_kills;
    if (quota_left < 0) quota_left = 0;
    time_left = quota_left;
    timer_no = duck_charge;
    lamp_left = duck_charge;
    phase_no = ducking;
    invuln_no = invuln_t;
    quota_no = quota_total;
    treasure_left = quota_left;
    treasure_got = wave_kills;
    clues_no = players_mode;
    facing_no = skill_mode;
    cell_x = player_x;
    cell_y = player_y;
    speed_no = skill_mode;
    dist_no = landed_no;
    reveal_no = 0;
    exit_open = 0;
    n = 0;
    best_y = -1;
    target_x = -20;
    target_y = -20;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = -20;
        guard_y[i] = -20;
        guard_state[i] = 0;
        guard_speed[i] = 1;
    }
    for (i = 0; i < NFALL; i++) {
        maze_cells[i * 3] = fall_on[i];
        maze_cells[i * 3 + 1] =
            (unsigned char)(fall_x[i] + 5);
        maze_cells[i * 3 + 2] =
            (unsigned char)fall_y[i];
        if (fall_on[i]) {
            guard_x[n] = fall_x[i];
            guard_y[n] = fall_y[i];
            guard_state[n] = 1;
            guard_speed[n] =
                (unsigned char)(fall_kind[i] + 1);
            n++;
            if (fall_kind[i] == KIND_BOMB) {
                reveal_no = 1;
                exit_open = 1;
            } else if (fall_y[i] > best_y) {
                best_y = fall_y[i];
                target_x = fall_x[i];
                target_y = fall_y[i];
            }
        }
    }
    bomb_no = n;
    guard_no = n;
    enemy_no = n;
    alien_no = n;
    bullet_no = shots_no;
    maze_cells[24] = (unsigned char)quota_left;
    maze_cells[25] = (unsigned char)landed_no;
    exit_x = quota_left;
    exit_y = player_x;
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

/* desenhos proprios 10x8 dos itens */
static void draw_item_at(int x, int y, int kind)
{
    if (kind == KIND_COIN) {
        box_log(x + 2, y, 6, 1, COL_COIN);
        box_log(x + 1, y + 1, 8, 6, COL_COIN);
        box_log(x + 2, y + 7, 6, 1, COL_COIN);
        box_log(x + 4, y + 2, 2, 4, COL_BG);
    } else if (kind == KIND_BAG) {
        box_log(x + 3, y, 4, 2, COL_BAG);
        box_log(x + 2, y + 2, 6, 1, COL_BAG);
        box_log(x + 1, y + 3, 8, 4, COL_BAG);
        box_log(x + 2, y + 7, 6, 1, COL_BAG);
        box_log(x + 4, y + 4, 2, 2, COL_COIN);
    } else if (kind == KIND_GEM) {
        box_log(x + 2, y, 6, 2, COL_GEM);
        box_log(x + 1, y + 2, 8, 2, COL_GEM);
        box_log(x + 3, y + 4, 4, 2, COL_GEM);
        box_log(x + 4, y + 6, 2, 2, COL_GEM);
        box_log(x + 3, y + 1, 2, 1, COL_COIN);
    } else {
        box_log(x + 2, y + 2, 6, 1, COL_BOMB);
        box_log(x + 1, y + 3, 8, 4, COL_BOMB);
        box_log(x + 2, y + 7, 6, 1, COL_BOMB);
        box_log(x + 4, y, 2, 2, COL_BOMB);
        if (fall_parity)
            box_log(x + 6, y, 2, 1, COL_COIN);
        else
            box_log(x + 2, y, 2, 1, COL_COIN);
    }
}

/* apanhador: saco sobre a cabeca,
 * corpo e pernas; abaixado, o saco
 * vira escudo rente ao chao */
static void draw_base_at(int x, int y)
{
    int sw = sack_w();
    int sx = x + 7 - sw / 2;
    if (ducking) {
        box_log(sx, y - 4, sw, 4, COL_COIN);
        box_log(x + 2, y, 10, 4, COL_BASE);
        box_log(x, y + 4, 14, 3, COL_BASE);
        return;
    }
    box_log(sx + 2, y - 14, sw - 4, 2, COL_COIN);
    box_log(sx, y - 12, sw, 5, COL_COIN);
    box_log(sx + 2, y - 7, sw - 4, 2, COL_COIN);
    box_log(x + 5, y - 5, 4, 4, COL_BASE);
    box_log(x + 1, y - 6, 2, 5, COL_BASE);
    box_log(x + 11, y - 6, 2, 5, COL_BASE);
    box_log(x + 3, y - 1, 8, 5, COL_BASE);
    box_log(x + 3, y + 4, 3, 3, COL_BASE);
    box_log(x + 8, y + 4, 3, 3, COL_BASE);
}

static void draw_bank(void)
{
    int i;
    box_log(0, 32, 128, 20, COL_BANK);
    for (i = 0; i < 8; i++)
        box_log(6 + i * 16, 36, 8, 10, COL_BG);
    box_log(0, 50, 128, 2, COL_COIN);
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FASE ", level_no);
    pair(buf, " VIDA ", lives);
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
    pair(buf, "FALTA ", quota_left);
    pair(buf, " AB ", duck_charge);
    panel_line(11, buf, C_TXT);
}

static void draw_dynamic(void)
{
    int i;
    for (i = 0; i < NFALL; i++)
        if (fall_on[i])
            draw_item_at(fall_x[i], fall_y[i],
                         fall_kind[i]);
    if (flash_no > 0 && (flash_no & 1))
        box_log(player_x - 4, player_y - 14, 22, 22,
                COL_BOMB);
    else if (invuln_t > 30 && (frame_no & 4))
        box_log(player_x - 2, player_y - 14, 18, 21,
                COL_BG);
    else
        draw_base_at(player_x, player_y);
    prev_player_x = player_x;
    prev_player_y = player_y;
    for (i = 0; i < NFALL; i++) {
        prev_fall_x[i] = fall_x[i];
        prev_fall_y[i] = fall_y[i];
        prev_fall_on[i] = fall_on[i];
    }
}

/* redesenho incremental: banco e
 * chao so quando mudam; nos demais
 * quadros apaga e redesenha moveis */
static void draw_field(void)
{
    int i, hk, bk;
    sync_score();
    hk = (int)score * 7 + lives * 131 + level_no * 4;
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
    if (field_dirty) {
        field_dirty = 0;
        box_log(0, 32, 128, 144, COL_BG);
        draw_bank();
        box_log(0, 168, 128, 8, COL_GND);
    } else {
        box_log(prev_player_x - 4, prev_player_y - 14,
                22, 22, COL_BG);
        for (i = 0; i < NFALL; i++)
            if (prev_fall_on[i])
                box_log(prev_fall_x[i], prev_fall_y[i],
                        10, 8, COL_BG);
        box_log(0, 168, 128, 8, COL_GND);
    }
    draw_dynamic();
    bk = msg_id * 1000 + (msg_timer > 0 ? 500 : 0)
        + (duck_charge / 20) * 30 + quota_left;
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

static void draw_scene_title(void)
{
    box_log(0, 0, 128, 80, COL_BG);
    draw_bank();
    draw_item_at(18, 58, KIND_COIN);
    draw_item_at(44, 66, KIND_BAG);
    draw_item_at(74, 56, KIND_GEM);
    draw_item_at(100, 64, KIND_BOMB);
    draw_base_at(58, 72);
    box_log(0, 79, 128, 3, COL_GND);
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "MONEYGRABBER", "ZX81 1984",
        "PEGUE O DINHEIRO", "FUJA DAS BOMBAS",
        "Z ABAIXA ESCUDO", "M PULA NO AR"};
    char buf[36];
    ducking = 0;
    player_y = BASE_Y;
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    buf[0] = 0;
    pair(buf, "HAB ", skill_mode);
    pair(buf, " SACO ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "HAB ", skill_mode);
    pair(buf, " SACO ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "O P MOVE O SACO", "M PULA X2",
        "Z ABAIXA", "JOY: Y 1 FOGO",
        "Q=BAIXO ABAIXA", "MOEDA 10 SACO 25",
        "GEMA 50 BOMBA NAO!"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    ducking = 0;
    clear_screen();
    draw_scene_title();
    panel_line(5, end_reason == 2 ? "BOMBA NO SACO!"
               : "FIM DA COLHEITA", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FASE ", level_no);
    pair(buf, " PEGOS ", kills_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, level_no >= 3 ? "REI DO COFRE"
               : kills_no >= 40 ? "MAO RAPIDA"
               : kills_no >= 20 ? "BOM APANHADOR"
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

static void start_level(void)
{
    int i;
    wave_kills = 0;
    quota_total = 20 + level_no * 4 + skill_mode * 2;
    quota_left = quota_total;
    drop_timer = 20;
    prev_fire = 0;
    flash_no = 0;
    ducking = 0;
    jump_t = 0;
    invuln_t = 30;
    fall_parity = 0;
    duck_charge += 150;
    if (duck_charge > 300) duck_charge = 300;
    header_key = -999;
    bottom_key = -999;
    player_x = 58;
    player_y = BASE_Y;
    for (i = 0; i < NFALL; i++) fall_on[i] = 0;
    field_dirty = 1;
    prev_player_x = player_x;
    prev_player_y = player_y;
    for (i = 0; i < NFALL; i++) prev_fall_on[i] = 0;
    spawn_no++;
    clear_screen();
    sync_score();
    draw_field();
}

static void start_defense(void)
{
    int i;
    score = 0;
    lives = 3;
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
    duck_charge = 150;
    next_extra = 1500;
    player_x = 58;
    player_y = BASE_Y;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 10 + (i % 8) * 14;
        guard_y[i] = 56 + (i / 8) * 10;
        guard_speed[i] = 1;
        guard_state[i] = 0;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 12 + i * 18;
        treasure_y[i] = 180;
        treasure_state[i] = 0;
    }
    game_state = 2;
    start_level();
    set_msg("DINHEIRO CAINDO!");
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(102081 + frame_no * 97
                               + games * 7919);
    (void)rnd();
    cur_player = 0;
    start_defense();
    sfx_flag();
}

static void game_over(void)
{
    ducking = 0;
    sync_score();
    game_state = 5;
    draw_game_over();
    sfx_bad();
}

static void lose_life(const char *why, int reason)
{
    int i;
    lives--;
    deaths++;
    end_reason = reason;
    flash_no = 8;
    set_msg(why);
    tone_set(420, 10, 5, 1);
    for (i = 0; i < NFALL; i++) fall_on[i] = 0;
    player_x = 58;
    player_y = BASE_Y;
    jump_t = 0;
    invuln_t = 60;
    field_dirty = 1;
    if (lives <= 0) {
        lives = 0;
        sync_score();
        game_over();
    }
}

static void level_clear(void)
{
    score += 100 + level_no * 50;
    level_no++;
    set_msg("COFRE CHEIO!");
    tone_set(128, 10, 6, 0);
    start_level();
    draw_field();
}

static void add_score(int pts)
{
    score += pts;
    if ((int)score >= next_extra) {
        lives++;
        next_extra += 1500;
        set_msg("VIDA EXTRA!");
    }
}

static void drop_item(void)
{
    int i, best, r;
    best = -1;
    for (i = 0; i < NFALL; i++)
        if (!fall_on[i]) {
            best = i;
            break;
        }
    if (best < 0) return;
    r = (int)(rnd() % 20U);
    fall_on[best] = 1;
    if (r < 3)
        fall_kind[best] = KIND_BOMB;
    else if (r < 5)
        fall_kind[best] = KIND_GEM;
    else if (r < 11)
        fall_kind[best] = KIND_BAG;
    else
        fall_kind[best] = KIND_COIN;
    fall_x[best] = 4 + (int)(rnd() % 104U);
    fall_y[best] = 54;
    fall_vx[best] = 0;
    if (fall_kind[best] == KIND_GEM)
        fall_vx[best] = (rnd() & 1U) ? 1 : -1;
    cross_no++;
}

/* item no chao: dinheiro se perde;
 * bomba explode e ameaca quem esta
 * perto sem abaixar */
static void land_item(int i)
{
    int cx = fall_x[i] + 5;
    fall_on[i] = 0;
    landed_no++;
    if (fall_kind[i] == KIND_BOMB) {
        tone_set(420, 10, 5, 1);
        if (iabs(cx - (player_x + 7)) < 14
            && !ducking && invuln_t == 0)
            lose_life("EXPLOSAO!", 1);
        else
            set_msg("BOMBA NO CHAO!");
    } else {
        tone_set(340, 7, 2, 0);
        set_msg("PERDEU!");
    }
}

static void catch_item(int i)
{
    int pts;
    fall_on[i] = 0;
    if (fall_kind[i] == KIND_BOMB) {
        if (invuln_t == 0)
            lose_life("BOMBA NO SACO!", 2);
        else
            tone_set(420, 10, 4, 1);
        return;
    }
    pts = fall_kind[i] == KIND_GEM ? 50
        : fall_kind[i] == KIND_BAG ? 25 : 10;
    if (player_y < BASE_Y - 8) {
        pts = pts * 2;
        set_msg("NO AR! X2");
    }
    hits_no++;
    kills_no++;
    wave_kills++;
    add_score(pts);
    tone_set(fall_kind[i] == KIND_GEM ? 90 : 140,
             10, 3, 0);
}

static void play_frame(int input)
{
    int left, right, fire, duck_key, i;
    left = right = fire = duck_key = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) left = 1;
        if (input & MOVE_RIGHT) right = 1;
        if (input & MOVE_FIRE) fire = 1;
        if (input & MOVE_DOWN) duck_key = 1; /* Q=baixo */
    } else {
        if (held_o) left = 1;
        if (held_p) right = 1;
        if (held_m) fire = 1;
        if (held_z) duck_key = 1;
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
    scroll_no++;
    if ((frame_no & 7) == 0)
        fall_parity = 1 - fall_parity;
    /* abaixar: carga limitada, sem andar
     * nem pular; recarrega devagar */
    ducking = 0;
    if (duck_key && duck_charge > 0 && jump_t == 0) {
        ducking = 1;
        duck_charge--;
    } else if ((frame_no & 7) == 0 && duck_charge < 300) {
        duck_charge++;
    }
    if (!ducking) {
        if (left && player_x > 2) player_x -= 4;
        if (right && player_x < 112) player_x += 4;
        if (player_x < 2) player_x = 2;
        if (player_x > 112) player_x = 112;
    }
    /* pulo com M/fogo: parabola curta */
    if (fire && !prev_fire && !ducking && jump_t == 0) {
        jump_t = 18;
        shots_no++;
        tone_set(220, 7, 2, 0);
    }
    prev_fire = fire;
    if (jump_t > 0) {
        int t = 18 - jump_t;
        player_y = BASE_Y - (t * (18 - t)) / 3;
        jump_t--;
        if (jump_t == 0)
            player_y = BASE_Y;
    } else
        player_y = BASE_Y;
    /* banco solta itens e bombas */
    drop_timer--;
    if (drop_timer <= 0) {
        drop_timer = drop_interval()
            + (int)(rnd() % 12U);
        drop_item();
    }
    /* itens caem */
    for (i = 0; i < NFALL; i++) {
        int sw, sx;
        if (!fall_on[i]) continue;
        fall_y[i]++;
        if (fall_kind[i] == KIND_BOMB
            && (frame_no & 1) == 0)
            fall_y[i]++;
        if ((skill_mode >= 4 || level_no >= 3)
            && (frame_no & 1) == 0)
            fall_y[i]++;
        if (fall_vx[i] && (frame_no & 3) == 0) {
            fall_x[i] += fall_vx[i];
            if (fall_x[i] < 2) {
                fall_x[i] = 2;
                fall_vx[i] = 1;
            }
            if (fall_x[i] > 116) {
                fall_x[i] = 116;
                fall_vx[i] = -1;
            }
        }
        /* apanhado pelo saco (abaixado,
         * a bomba passa e explode no chao) */
        sw = sack_w();
        sx = player_x + 7 - sw / 2;
        if (!ducking
            && fall_y[i] + 8 >= player_y - 14
            && fall_y[i] <= player_y - 2
            && fall_x[i] + 10 >= sx
            && fall_x[i] <= sx + sw) {
            catch_item(i);
            if (game_state != 2) return;
            continue;
        }
        if (fall_y[i] >= 160) {
            land_item(i);
            if (game_state != 2) return;
        }
    }
    if (wave_kills >= quota_total) {
        level_clear();
        return;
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
    round_no = 10201;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 2;          /* saco grande */
    cur_player = 0;
    lives = 3;
    level_no = 1;
    duck_charge = 300;
    ducking = 0;
    jump_t = 0;
    player_x = 58;
    player_y = BASE_Y;
    phase_no = 0;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 8 + (i & 7) * 14;
        guard_y[i] = 56 + (i >> 3) * 4;
        guard_speed[i] = 1;
        guard_state[i] = 0;
    }
    quota_total = 28;
    quota_left = 28;
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 12 + i * 18;
        treasure_y[i] = 180;
        treasure_state[i] = 0;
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
