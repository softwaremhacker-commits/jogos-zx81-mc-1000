/*
 * SHOGUN ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Onimusha: Way of the Sword, acao de
 * samurai da Capcom para PS5, Xbox
 * Series X|S, PC e Nintendo Switch 2
 * (2026 nas descricoes publicas), sem
 * edicao ZX81. O substituto e SHOGUN,
 * jogo de tabuleiro para ZX81 16K da
 * YRS (2011, listagem publica da
 * Sinclair Library), inspirado no jogo
 * de tabuleiro homonimo: cada lado tem
 * o shogun e 7 peoes numerados; o peao
 * anda exatamente o numero dele,
 * ortogonal, com no maximo uma virada,
 * sem pular pecas nem voltar atras;
 * pousar em peca inimiga captura e o
 * terreno oculto da casa define o novo
 * numero do peao (1 a 4); o shogun anda
 * 1 ou 2. Vence capturar o shogun ou
 * reduzir o rival a shogun + 1 peao.
 * Slug "shogun" ausente dos titulos do
 * repositorio e do catalogo (grep -i)
 * e reservado na sequencia 100, sem
 * colisao com as pastas ja presentes.
 * Recriacao original a partir de
 * descricoes publicas, sem ROM, codigo
 * ou arte copiados.
 * Adaptacoes declaradas: numeros
 * iniciais fixos 1-2-3-S-3-2-1-2;
 * terreno oculto sorteado por partida;
 * lance sem saida no meio do caminho
 * desfaz e volta a casa inicial; lado
 * sem lance legal perde; limite de 60
 * lances com desempate por pecas e
 * pontos; nivel A 1-3 regula a CPU;
 * dois jogadores no mesmo aparelho
 * (tecla 2); selecao passo a passo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 100, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1
 * (cursor para baixo), quem comeca
 * escolhe teclado/joystick.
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
/* CG6: rio azul, texto amarelo,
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
    ld      (hl), 0xAA  /* rio azul CG6 */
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
/* ---------------- o jogo: SHOGUN ----------------
 * Tabuleiro 8x8: cada lado tem o shogun
 * e 7 peoes numerados. O peao anda
 * exatamente o numero dele, ortogonal,
 * com no maximo uma virada, sem pular
 * pecas nem voltar atras; pousar em
 * peca inimiga captura. Ao pousar, o
 * terreno oculto da casa define o novo
 * numero do peao (1 a 4). O shogun anda
 * 1 ou 2. Vence capturar o shogun ou
 * reduzir o rival a shogun + 1 peao.
 * Adaptacoes declaradas no cabecalho. */
#if defined(SG6)
#define COL_BANK  2
#define COL_EDGE  1
#define COL_HOLE  0
#elif defined(MONO)
#define COL_BANK  1
#define COL_EDGE  0
#define COL_HOLE  1
#else
#define COL_BANK  0
#define COL_EDGE  1
#define COL_HOLE  2
#endif

#define MAXOPP 8
#define MAXPICK 6
#define MOVE_LIMIT 60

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
/* estado do shogun (legivel no smoke) */
int px, py, moves_no, captures_no;
int p_pawns, e_pawns, last_capture, score_no, msg_no;
int result_no, turn_timer, elapsed_no;
int sel_x, sel_y, sel_piece, steps_left, steps_done;
int cur_side, wrong_no, combo_no, streak_no;
int terrain_cells[64];
int path_x[8], path_y[8], path_len;
static int tone_timer, noise_on;
static int prev_held, prev_dir, turned_no;
static int p_score[2], p_treas[2];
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

static int cell_at(int cx, int cy)
{
    if (cx < 0 || cx > 7 || cy < 0 || cy > 7)
        return -1;
    return maze_cells[cy * 8 + cx];
}

static int side_of(int v)
{
    if (v >= 1 && v <= 9) return 0;
    if (v >= 17) return 1;
    return -1;
}

static int is_shogun(int v)
{
    return v == 9 || v == 25;
}

static int count_pawns(int side)
{
    int i, n, v;
    n = 0;
    for (i = 0; i < 64; i++) {
        v = maze_cells[i];
        if (side_of(v) == side && !is_shogun(v))
            n++;
    }
    return n;
}

static void sync_score(void)
{
    int i;
    p_pawns = count_pawns(0);
    e_pawns = count_pawns(1);
    score = (unsigned int)score_no;
    if (score > hi_score)
        hi_score = score;
    round_no = 10001;
    level_no = skill_mode;
    lives = p_pawns;
    time_left = steps_left;
    quota_no = MOVE_LIMIT;
    enemy_no = e_pawns;
    guard_no = captures_no;
    treasure_left = moves_no;
    treasure_got = captures_no;
    clues_no = wrong_no;
    kills_no = captures_no;
    cross_no = result_no;
    exit_open = result_no;
    target_x = sel_x;
    target_y = sel_y;
    cell_x = px;
    cell_y = py;
    player_x = px;
    player_y = py;
    dist_no = moves_no;
    scroll_no = elapsed_no;
    speed_no = skill_mode;
    timer_no = turn_timer;
    reveal_no = shots_no;
    lamp_left = p_pawns;
    facing_no = cur_side;
    exit_x = sel_x;
    exit_y = sel_y;
    cur_player = cur_side;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = px;
        guard_y[i] = py;
        guard_state[i] = captures_no;
        guard_speed[i] = skill_mode;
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

static void draw_cell(int cx, int cy)
{
    int x, y, v, i, on_path;
    char dig[2];
    x = 16 + cx * 12;
    y = 32 + cy * 12;
    v = cell_at(cx, cy);
#ifdef MONO
    box_log(x, y, 12, 12, 1);
    box_log(x, y, 12, 1, 0);
    box_log(x, y + 11, 12, 1, 0);
    box_log(x, y, 1, 12, 0);
    box_log(x + 11, y, 1, 12, 0);
#else
    box_log(x, y, 12, 12,
            ((cx + cy) & 1) ? COL_HOLE : COL_BANK);
#endif
    on_path = 0;
    if (phase_no == 1)
        for (i = 0; i < path_len; i++)
            if (path_x[i] == cx && path_y[i] == cy)
                on_path = 1;
    if (on_path && v == 0)
#ifdef SG6
        rect_el(8 + cx * 6 + 2, 8 + cy * 3 + 1, 2, 1, 1);
#else
        box_log(x + 5, y + 5, 2, 2,
#ifdef MONO
                0
#else
                1
#endif
                );
#endif
    if (v != 0) {
#ifdef MONO
        if (side_of(v) == 0)
            box_log(x + 2, y + 2, 8, 8, 0);
        else {
            box_log(x + 2, y + 2, 8, 8, 1);
            box_log(x + 2, y + 2, 8, 1, 0);
            box_log(x + 2, y + 9, 8, 1, 0);
            box_log(x + 2, y + 2, 1, 8, 0);
            box_log(x + 9, y + 2, 1, 8, 0);
        }
#else
        box_log(x + 2, y + 2, 8, 8,
                side_of(v) == 0 ? 3 : 1);
#endif
#ifdef SG6
        if (is_shogun(v)) {
            rect_el(8 + cx * 6 + 2, 8 + cy * 3, 2, 1,
                    side_of(v) == 0 ? 1 : 3);
            rect_el(8 + cx * 6 + 2, 8 + cy * 3 + 2, 2, 1,
                    side_of(v) == 0 ? 1 : 3);
        } else {
            int n;
            n = (v >= 17) ? v - 16 : v;
            for (i = 0; i < n; i++)
                rect_el(8 + cx * 6 + 1 + i,
                        8 + cy * 3 + 1, 1, 1,
                        side_of(v) == 0 ? 1 : 3);
        }
#else
        if (is_shogun(v))
            dig[0] = 'S';
        else
            dig[0] = (char)('0' +
                     ((v >= 17) ? v - 16 : v));
        dig[1] = 0;
#ifdef MONO
        draw_text_xy(x + 4, y + 3, dig,
                     side_of(v) == 0 ? 1 : 0, 1);
#else
        draw_text_xy(x + 4, y + 3, dig,
                     side_of(v) == 0 ? 1 : 3, 1);
#endif
#endif
    }
    if (phase_no == 1 && cx == sel_x && cy == sel_y) {
        /* peca em movimento: moldura */
#ifdef SG6
        rect_el(8 + cx * 6, 8 + cy * 3, 6, 1, 1);
        rect_el(8 + cx * 6, 8 + cy * 3 + 2, 6, 1, 1);
#else
        box_log(x, y, 12, 1, COL_EDGE);
        box_log(x, y + 11, 12, 1, COL_EDGE);
        box_log(x, y, 1, 12, COL_EDGE);
        box_log(x + 11, y, 1, 12, COL_EDGE);
#endif
    }
    if (cx == px && cy == py && phase_no != 2) {
        /* cursor */
#ifdef SG6
        rect_el(8 + cx * 6, 8 + cy * 3, 6, 1, 3);
        rect_el(8 + cx * 6, 8 + cy * 3 + 2, 6, 1, 3);
        rect_el(8 + cx * 6, 8 + cy * 3, 1, 3, 3);
        rect_el(8 + cx * 6 + 5, 8 + cy * 3, 1, 3, 3);
#else
#ifdef MONO
        box_log(x + 1, y + 1, 10, 1, 0);
        box_log(x + 1, y + 10, 10, 1, 0);
        box_log(x + 1, y + 1, 1, 10, 0);
        box_log(x + 10, y + 1, 1, 10, 0);
#else
        box_log(x + 1, y + 1, 10, 1, 1);
        box_log(x + 1, y + 10, 10, 1, 1);
        box_log(x + 1, y + 1, 1, 10, 1);
        box_log(x + 10, y + 1, 1, 10, 1);
#endif
#endif
    }
}

static const char *msg_text(void)
{
    if (msg_no == 1) return "CAPTUROU!";
    if (msg_no == 2) return "CPU MOVEU";
    if (msg_no == 3) return "SEM CAMINHO!";
    if (msg_no == 4) return "CASA VAZIA!";
    if (msg_no == 5) return "PECAS DO RIVAL!";
    if (msg_no == 6) return "SEM SAIDA! VOLTA";
    if (msg_no == 7) return "ESCOLHA A PECA";
    if (msg_no == 8) return "SHOGUN CAIU!";
    if (msg_no == 9) return "MOVEU!";
    return "CAPTURE O SHOGUN";
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", count_pawns(0) + 1);
        pair(buf, " J2 ", count_pawns(1) + 1);
    } else {
        pair(buf, "VOCE ", count_pawns(0) + 1);
        pair(buf, " CPU ", count_pawns(1) + 1);
    }
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS", score_no);
    pair(buf, " LANCE ", moves_no);
    panel_line(1, buf, C_ACC);
}

static void draw_field(void)
{
    char buf[40];
    int cx, cy;
    clear_screen();
    draw_header();
    for (cy = 0; cy < 8; cy++)
        for (cx = 0; cx < 8; cx++)
            draw_cell(cx, cy);
    if (phase_no == 1) {
        buf[0] = 0;
        pair(buf, "PASSOS ", steps_left);
        if (is_shogun(sel_piece))
            scat(buf, " M PARA");
        panel_line(10, buf, C_ACC);
    } else if (phase_no == 3)
        panel_line(10, "CPU PENSA...", C_ACC);
    else
        panel_line(10, msg_text(), C_ACC);
    panel_line(11, control_joystick_mode ?
               "JOY E FOGO" : "A Z O P M", C_TXT);
    sync_score();
}

static void draw_board_art(void)
{
    int cx, cy, v;
    for (cy = 0; cy < 8; cy++)
        for (cx = 0; cx < 8; cx++) {
            int x, y;
            x = 32 + cx * 8;
            y = 40 + cy * 6;
#ifdef MONO
            box_log(x, y, 8, 6, 1);
            box_log(x, y, 8, 1, 0);
            box_log(x, y + 5, 8, 1, 0);
            box_log(x, y, 1, 6, 0);
            box_log(x + 7, y, 1, 6, 0);
#else
            box_log(x, y, 8, 6,
                    ((cx + cy) & 1) ? COL_HOLE : COL_BANK);
#endif
            v = cell_at(cx, cy);
            if (v != 0)
#ifdef MONO
                box_log(x + 2, y + 1, 4, 4,
                        side_of(v) == 0 ? 0 : 1);
#else
                box_log(x + 2, y + 1, 4, 4,
                        side_of(v) == 0 ? 3 : 1);
#endif
#ifdef MONO
            if (v != 0 && side_of(v) == 1) {
                box_log(x + 2, y + 1, 4, 1, 0);
                box_log(x + 2, y + 4, 4, 1, 0);
                box_log(x + 2, y + 1, 1, 4, 0);
                box_log(x + 5, y + 1, 1, 4, 0);
            }
#endif
        }
}

static void draw_title(void)
{
    static const char *const ls[2] = {"M OU FOGO",
        "H AJUDA"};
    char buf[36];
    clear_screen();
    panel_line(0, "SHOGUN", C_ACC);
    panel_line(1, "ZX81", C_TXT);
    draw_board_art();
    panel_line(6, "PEAO ANDA O NUM", C_TXT);
    panel_line(7, "CAPTURE O SHOGUN", C_ACC);
    panel_lines(ls, 2, 8);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
    panel_line(11, "A NIVEL 2 JOG", C_TXT);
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
    static const char *const ls[10] = {"AJUDA",
        "PEAO ANDA O NUM", "ORTOGONAL",
        "UMA VIRADA SO", "SEM PULAR PECA",
        "POUSAR CAPTURA", "TERRENO MUDA",
        "O NUMERO 1 A 4", "SHOGUN ANDA 1-2",
        "60 LANCES MAX"};
    clear_screen();
    panel_lines(ls, 10, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    if (result_no == 3)
        panel_line(0, "EMPATE!", C_ACC);
    else if (players_mode == 2)
        panel_line(0, result_no == 1 ?
                   "J1 VENCEU!" : "J2 VENCEU!", C_ACC);
    else
        panel_line(0, result_no == 1 ?
                   "VOCE VENCEU!" : "CPU VENCEU!",
                   C_ACC);
    panel_line(1, "SHOGUN", C_TXT);
    draw_board_art();
    buf[0] = 0;
    pair(buf, "PTS", score_no);
    pair(buf, " LANCES ", moves_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CAPTURAS ", captures_no);
    panel_line(7, buf, C_ACC);
    panel_line(9, result_no == 1 ?
               "NOVO SHOGUN!" : "TENTE DE NOVO",
               C_ACC);
    panel_line(11, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

/* ----- busca de caminhos legais (DFS) ----- */
static int dfs_side, dfs_mode, dfs_found;
static int dfs_sx, dfs_sy, dfs_piece;
static int dfs_min, dfs_max, dfs_best;
static int dfs_path_x[4], dfs_path_y[4];
static int best_sx, best_sy, best_len;
static int best_path_x[4], best_path_y[4];
static int vis_x[8], vis_y[8], vis_len;

static int in_vis(int cx, int cy)
{
    int i;
    for (i = 0; i < vis_len; i++)
        if (vis_x[i] == cx && vis_y[i] == cy)
            return 1;
    return 0;
}

static void dfs_eval(int cx, int cy, int done)
{
    int v, sc, i, j, nv;
    if (dfs_mode == 0) {
        dfs_found = 1;
        return;
    }
    v = cell_at(cx, cy);
    sc = 0;
    if (v != 0 && side_of(v) != dfs_side)
        sc += is_shogun(v) ? 10000 : 600;
    sc += cy * 25;
    sc += (cx < 4 ? cx : 7 - cx) * 5;
    if (skill_mode == 3) {
        /* evita pousar colado em peao rival */
        for (j = -1; j <= 1; j++)
            for (i = -1; i <= 1; i++) {
                if (i == 0 && j == 0) continue;
                if (i != 0 && j != 0) continue;
                nv = cell_at(cx + i, cy + j);
                if (nv > 0 && side_of(nv) != dfs_side &&
                    !is_shogun(nv))
                    sc -= 150;
            }
    }
    if (skill_mode == 1)
        sc += (int)(rnd() % 700U);
    else if (skill_mode == 2)
        sc += (int)(rnd() % 80U);
    else
        sc += (int)(rnd() % 15U);
    if (sc > dfs_best) {
        dfs_best = sc;
        best_sx = dfs_sx;
        best_sy = dfs_sy;
        best_len = done;
        for (i = 0; i < done; i++) {
            best_path_x[i] = dfs_path_x[i];
            best_path_y[i] = dfs_path_y[i];
        }
    }
}

static const int dir_dx[4] = {0, 0, -1, 1};
static const int dir_dy[4] = {-1, 1, 0, 0};

static void dfs_step(int cx, int cy, int done,
                     int prev, int turned)
{
    int d, nx, ny, v, final_ok;
    if (dfs_mode == 0 && dfs_found)
        return;
    if (done >= dfs_min)
        dfs_eval(cx, cy, done);
    if (done >= dfs_max)
        return;
    if (dfs_mode == 0 && dfs_found)
        return;
    for (d = 0; d < 4; d++) {
        if (turned && prev >= 0 && d != prev)
            continue;
        nx = cx + dir_dx[d];
        ny = cy + dir_dy[d];
        if (nx < 0 || nx > 7 || ny < 0 || ny > 7)
            continue;
        if (in_vis(nx, ny))
            continue;
        v = cell_at(nx, ny);
        if (v != 0) {
            final_ok = 0;
            if (side_of(v) != dfs_side) {
                if (is_shogun(dfs_piece))
                    final_ok = 1;
                else if (done + 1 == dfs_max)
                    final_ok = 1;
            }
            if (!final_ok)
                continue;
        }
        vis_x[vis_len] = nx;
        vis_y[vis_len] = ny;
        vis_len++;
        dfs_path_x[done] = nx;
        dfs_path_y[done] = ny;
        dfs_step(nx, ny, done + 1, d,
                 (prev >= 0 && d != prev) ? 1 : turned);
        vis_len--;
        if (dfs_mode == 0 && dfs_found)
            return;
        if (v != 0)
            continue;
    }
}

static int piece_has_path(int cx, int cy)
{
    int v;
    v = cell_at(cx, cy);
    dfs_side = side_of(v);
    dfs_mode = 0;
    dfs_found = 0;
    dfs_sx = cx;
    dfs_sy = cy;
    dfs_piece = v;
    if (is_shogun(v)) {
        dfs_min = 1;
        dfs_max = 2;
    } else {
        dfs_min = (v >= 17) ? v - 16 : v;
        dfs_max = dfs_min;
    }
    vis_len = 1;
    vis_x[0] = cx;
    vis_y[0] = cy;
    dfs_step(cx, cy, 0, -1, 0);
    return dfs_found;
}

static int side_has_move(int side)
{
    int cx, cy, v;
    for (cy = 0; cy < 8; cy++)
        for (cx = 0; cx < 8; cx++) {
            v = cell_at(cx, cy);
            if (v != 0 && side_of(v) == side &&
                piece_has_path(cx, cy))
                return 1;
        }
    return 0;
}

static void init_board(void)
{
    static const int nums[8] =
        {1, 2, 3, 0, 3, 2, 1, 2};
    int cx, cy;
    for (cy = 0; cy < 8; cy++)
        for (cx = 0; cx < 8; cx++) {
            maze_cells[cy * 8 + cx] = 0;
            terrain_cells[cy * 8 + cx] =
                1 + (int)(rnd() % 4U);
        }
    for (cx = 0; cx < 8; cx++) {
        maze_cells[cx] = (unsigned char)
            (cx == 3 ? 25 : 16 + nums[cx]);
        maze_cells[7 * 8 + cx] = (unsigned char)
            (cx == 3 ? 9 : nums[cx]);
    }
}

static void init_demo(void)
{
    rng_state = 4242U;
    init_board();
    px = 3;
    py = 6;
    sel_x = 3;
    sel_y = 7;
    phase_no = 0;
    result_no = 0;
    cur_side = 0;
    steps_left = 0;
    steps_done = 0;
    path_len = 0;
}

static void start_run(void)
{
    score_no = 0;
    captures_no = 0;
    moves_no = 0;
    last_capture = 0;
    shots_no = 0;
    wrong_no = 0;
    combo_no = 0;
    streak_no = 0;
    elapsed_no = 0;
    deaths = 0;
    px = 3;
    py = 6;
    sel_x = 3;
    sel_y = 7;
    sel_piece = 9;
    steps_left = 0;
    steps_done = 0;
    path_len = 0;
    cur_side = 0;
    phase_no = 0;
    result_no = 0;
    msg_no = 7;
    prev_held = 20;
    prev_dir = -1;
    turned_no = 0;
    init_board();
    game_state = 2;
    sync_score();
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(100082 + frame_no * 97 +
                               games * 7919);
    (void)rnd();
    end_reason = 0;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_treas[0] = 0; p_treas[1] = 0;
    start_run();
    sfx_flag();
}

static void end_run(int result)
{
    result_no = result;
    end_reason = result;
    phase_no = 2;
    turn_timer = 60;
    if (result == 1) {
        msg_no = 8;
        tone_set(110, 10, 8);
    } else if (result == 2) {
        tone_set(500, 9, 8);
    } else {
        tone_set(300, 9, 8);
    }
    sync_score();
    draw_field();
}

/* fecha o lance do lado que moveu;
 * captured_shogun decide na hora */
static void finish_turn(int side, int cap_shogun)
{
    int opp, winner;
    opp = 1 - side;
    moves_no++;
    if (cap_shogun || count_pawns(opp) <= 1) {
        p_score[side] += 300;
        score_no = p_score[0];
        end_run(side + 1);
        return;
    }
    if (moves_no >= MOVE_LIMIT) {
        if (count_pawns(0) > count_pawns(1))
            winner = 1;
        else if (count_pawns(1) > count_pawns(0))
            winner = 2;
        else if (p_score[0] > p_score[1])
            winner = 1;
        else if (p_score[1] > p_score[0])
            winner = 2;
        else
            winner = 3;
        end_run(winner);
        return;
    }
    cur_side = opp;
    if (!side_has_move(opp)) {
        p_score[side] += 300;
        score_no = p_score[0];
        end_run(side + 1);
        return;
    }
    if (players_mode == 1 && cur_side == 1) {
        phase_no = 3;
        turn_timer = 25;
    } else {
        phase_no = 0;
    }
    sync_score();
    draw_field();
}

/* aplica lance completo (CPU): caminho
 * best_path a partir de best_sx/best_sy */
static void cpu_move(void)
{
    int cx, cy, v, tx, ty, cap, cap_shogun, i;
    dfs_mode = 1;
    dfs_side = 1;
    dfs_best = -30000;
    best_len = 0;
    for (cy = 0; cy < 8; cy++)
        for (cx = 0; cx < 8; cx++) {
            v = cell_at(cx, cy);
            if (v == 0 || side_of(v) != 1)
                continue;
            dfs_sx = cx;
            dfs_sy = cy;
            dfs_piece = v;
            if (is_shogun(v)) {
                dfs_min = 1;
                dfs_max = 2;
            } else {
                dfs_min = v - 16;
                dfs_max = dfs_min;
            }
            vis_len = 1;
            vis_x[0] = cx;
            vis_y[0] = cy;
            dfs_step(cx, cy, 0, -1, 0);
        }
    if (best_len == 0) {
        end_run(1);
        return;
    }
    v = cell_at(best_sx, best_sy);
    tx = best_path_x[best_len - 1];
    ty = best_path_y[best_len - 1];
    cap = cell_at(tx, ty);
    cap_shogun = (cap != 0 && is_shogun(cap)) ? 1 : 0;
    maze_cells[best_sy * 8 + best_sx] = 0;
    if (cap != 0) {
        captures_no++;
        last_capture = cap;
        p_score[1] += cap_shogun ? 500 : 100;
        msg_no = cap_shogun ? 8 : 1;
        tone_set(160, 10, 5);
    } else {
        msg_no = 2;
        tone_set(240, 8, 3);
    }
    if (!is_shogun(v))
        v = 16 + terrain_cells[ty * 8 + tx];
    maze_cells[ty * 8 + tx] = (unsigned char)v;
    sel_x = tx;
    sel_y = ty;
    shots_no++;
    for (i = 0; i < best_len; i++) {
        path_x[i] = best_path_x[i];
        path_y[i] = best_path_y[i];
    }
    path_len = best_len;
    finish_turn(1, cap_shogun);
}

static int can_step(int nx, int ny, int d)
{
    int v, i;
    if (nx < 0 || nx > 7 || ny < 0 || ny > 7)
        return 0;
    if (turned_no && prev_dir >= 0 && d != prev_dir)
        return 0;
    for (i = 0; i < path_len; i++)
        if (path_x[i] == nx && path_y[i] == ny)
            return 0;
    v = cell_at(nx, ny);
    if (v != 0) {
        if (side_of(v) == cur_side)
            return 0;
        if (!is_shogun(sel_piece) && steps_left != 1)
            return 0;
    }
    return 1;
}

static int any_next_step(void)
{
    int d;
    for (d = 0; d < 4; d++)
        if (can_step(sel_x + dir_dx[d],
                     sel_y + dir_dy[d], d))
            return 1;
    return 0;
}

static void complete_move(int cap_shogun)
{
    int v;
    v = sel_piece;
    if (!is_shogun(v))
        v = (cur_side == 0) ?
            terrain_cells[sel_y * 8 + sel_x] :
            16 + terrain_cells[sel_y * 8 + sel_x];
    maze_cells[sel_y * 8 + sel_x] = (unsigned char)v;
    px = sel_x;
    py = sel_y;
    phase_no = 0;
    finish_turn(cur_side, cap_shogun);
}

static void undo_move(void)
{
    maze_cells[sel_y * 8 + sel_x] = 0;
    maze_cells[path_y[0] * 8 + path_x[0]] =
        (unsigned char)sel_piece;
    sel_x = path_x[0];
    sel_y = path_y[0];
    px = sel_x;
    py = sel_y;
    phase_no = 0;
    steps_left = 0;
    steps_done = 0;
    path_len = 0;
    msg_no = 6;
    wrong_no++;
    tone_set(480, 8, 3);
    sync_score();
    draw_field();
}

static void do_select(void)
{
    int v;
    v = cell_at(px, py);
    shots_no++;
    if (v == 0) {
        msg_no = 4;
        wrong_no++;
        tone_set(480, 8, 3);
        sync_score();
        draw_field();
        return;
    }
    if (side_of(v) != cur_side) {
        msg_no = 5;
        wrong_no++;
        tone_set(480, 8, 3);
        sync_score();
        draw_field();
        return;
    }
    if (!piece_has_path(px, py)) {
        msg_no = 3;
        wrong_no++;
        tone_set(480, 8, 3);
        sync_score();
        draw_field();
        return;
    }
    sel_x = px;
    sel_y = py;
    sel_piece = v;
    steps_done = 0;
    steps_left = is_shogun(v) ? 2 :
        ((v >= 17) ? v - 16 : v);
    path_len = 1;
    path_x[0] = px;
    path_y[0] = py;
    prev_dir = -1;
    turned_no = 0;
    phase_no = 1;
    msg_no = 9;
    tone_set(200, 8, 3);
    sync_score();
    draw_field();
}

static void do_step(int d)
{
    int nx, ny, v, cap_shogun;
    nx = sel_x + dir_dx[d];
    ny = sel_y + dir_dy[d];
    shots_no++;
    if (!can_step(nx, ny, d)) {
        msg_no = 3;
        wrong_no++;
        tone_set(480, 8, 3);
        sync_score();
        draw_field();
        return;
    }
    v = cell_at(nx, ny);
    cap_shogun = (v != 0 && is_shogun(v)) ? 1 : 0;
    maze_cells[sel_y * 8 + sel_x] = 0;
    maze_cells[ny * 8 + nx] = (unsigned char)sel_piece;
    if (prev_dir >= 0 && d != prev_dir)
        turned_no = 1;
    prev_dir = d;
    sel_x = nx;
    sel_y = ny;
    px = nx;
    py = ny;
    path_x[path_len] = nx;
    path_y[path_len] = ny;
    path_len++;
    steps_done++;
    steps_left--;
    if (v != 0) {
        captures_no++;
        last_capture = v;
        p_score[cur_side] += cap_shogun ? 500 : 100;
        score_no = p_score[0];
        msg_no = cap_shogun ? 8 : 1;
        tone_set(140, 10, 5);
        complete_move(cap_shogun);
        return;
    }
    if (steps_left == 0) {
        msg_no = 9;
        tone_set(220, 8, 3);
        complete_move(0);
        return;
    }
    if (!any_next_step() && !is_shogun(sel_piece)) {
        undo_move();
        return;
    }
    msg_no = 9;
    tone_set(260, 8, 2);
    sync_score();
    draw_field();
}

static void do_fire(void)
{
    if (phase_no == 0) {
        do_select();
        return;
    }
    if (phase_no == 1) {
        shots_no++;
        if (steps_done == 0) {
            phase_no = 0;
            steps_left = 0;
            path_len = 0;
            msg_no = 7;
            tone_set(300, 8, 2);
            sync_score();
            draw_field();
            return;
        }
        if (is_shogun(sel_piece)) {
            msg_no = 9;
            tone_set(220, 8, 3);
            complete_move(0);
            return;
        }
        msg_no = 3;
        wrong_no++;
        tone_set(480, 8, 3);
        sync_score();
        draw_field();
    }
}

static void play_frame(int input)
{
    int dx, dy, fire, combo, d;
    dx = 0;
    dy = 0;
    fire = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) dx = -1;
        if (input & MOVE_RIGHT) dx = 1;
        if (input & MOVE_UP) dy = -1;
        if (input & MOVE_DOWN) dy = 1;
        if (input_fire_joy) fire = 1;
    } else {
        if (held_o) dx = -1;
        if (held_p) dx = 1;
        if (held_a) dy = -1;
        if (held_z) dy = 1;
        if (held_m) fire = 1;
    }
    if (dx != 0 && dy != 0)
        dx = 0;
    combo = (dx + 1) + (dy + 1) * 3 + fire * 16;
    elapsed_no++;
    if (phase_no == 2) {
        turn_timer--;
        if (turn_timer <= 0) {
            game_state = 5;
            sync_score();
            draw_game_over();
            sfx_fanfare();
            prev_held = combo;
            return;
        }
    } else if (phase_no == 3) {
        turn_timer--;
        if (turn_timer <= 0)
            cpu_move();
    } else if (combo != prev_held && combo != 4) {
        if (fire && dx == 0 && dy == 0) {
            do_fire();
        } else if (dx != 0 || dy != 0) {
            d = (dy < 0) ? 0 : (dy > 0) ? 1 :
                (dx < 0) ? 2 : 3;
            if (phase_no == 1) {
                do_step(d);
            } else {
                shots_no++;
                if (px + dx < 0 || px + dx > 7 ||
                    py + dy < 0 || py + dy > 7) {
                    wrong_no++;
                    tone_set(480, 8, 2);
                } else {
                    px += dx;
                    py += dy;
                }
                sync_score();
                draw_field();
            }
        }
    }
    prev_held = combo;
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
    round_no = 10001;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    score_no = 0;
    hits_no = 0;
    shots_no = 0;
    wrong_no = 0;
    combo_no = 0;
    streak_no = 0;
    elapsed_no = 0;
    msg_no = 0;
    end_reason = 0;
    init_demo();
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
                init_demo();
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                init_demo();
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
