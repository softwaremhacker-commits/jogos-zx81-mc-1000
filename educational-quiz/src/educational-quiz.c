/*
 * EDUCATIONAL QUIZ ZX81 -> CCE MC-1000
 * Troca declarada: Blockbusters nao
 * tem edicao ZX81 (Macsen 1984 e
 * TV Games 1987 sao ZX Spectrum;
 * tambem C64/CPC/BBC). Substituto
 * confirmado no ZX81: Educational
 * Quiz, Rose Cassettes, ZX81 16K,
 * 4 programas de quiz (conhecimentos
 * gerais, raciocinio, ingles e
 * matematica), perguntas sorteadas
 * (RND), contra o relogio, com
 * penalidade por demora (zx81stuff
 * MIA n.311; Timex/Sinclair).
 * Slug educational-quiz ausente do
 * catalogo e do repo do conjunto.
 * Recriacao original a partir da
 * descricao publica, sem ROM, codigo
 * ou arte copiados; perguntas novas
 * em pt-BR sem acentos. Adaptacoes:
 * ingles vira portugues; 4 opcoes
 * com cursor; materia mista opcional;
 * matematica gerada por sorteio;
 * 5/10/15 perguntas; tempo por
 * pergunta 30/20/12 s; acerto vale
 * 100 + bonus de tempo e de sequencia,
 * erro/tempo esgotado tira 25 pontos
 * (penalidade do original); nota final.
 * Teclado A/Z move, M/espaco/ENTER
 * confirma, T pausa; joystick 1
 * cima/baixo e fogo (Q e o baixo do
 * joystick 1, nao usado no teclado).
 * Nao misture teclado e joystick.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 118, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem
 * encadear a da ROM, matriz AY reg7
 * reescrito a cada varredura, quem
 * comeca escolhe teclado/joystick,
 * desenho incremental sem flicker.
 * CG6 $98, RG6 -DMONO $9E (preto
 * sobre branco), SG6 -DSG6 $60 (A/S
 * global, placar em letras de bloco,
 * EMU1000 nao renderiza SG6).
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
 * ameaca vermelha, gema verde */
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
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M corre (seguradas). Q nao e
         * usado no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (y1 & 0x01) { held_a = 1; input |= MOVE_UP; }
        if (scan_line(0xFB) & 0x08) { held_z = 1; input |= MOVE_DOWN; }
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

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
}

/* som sem bloquear o jogo: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga (rebote e tijolo
 * acontecem toda hora neste jogo) */
static int sfx_left;
static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    ay_tone(0, per[kind], 10);
    sfx_left = kind == 3 ? 18 : 4;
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

/* ---------------- o jogo: EDUCATIONAL QUIZ ----------------
 * 4 materias do original (geral,
 * raciocinio, portugues no lugar de
 * ingles, matematica) + misto.
 * Perguntas sorteadas sem repetir ate
 * esgotar o banco da materia; a de
 * matematica e gerada por sorteio
 * (RND do original). Contra o relogio,
 * penalidade por erro/demora. */
#if defined(SG6)
#define C_OK   0
#define C_BAD  3
#define C_BOX1 1
#define C_BOX2 2
#define C_BOX3 3
#define C_BOX4 0
#elif defined(MONO)
#define C_OK   0
#define C_BAD  0
#define C_BOX1 0
#define C_BOX2 0
#define C_BOX3 0
#define C_BOX4 0
#else
#define C_OK   0
#define C_BAD  3
#define C_BOX1 3
#define C_BOX2 0
#define C_BOX3 3
#define C_BOX4 0
#endif

int game_state;
unsigned int score, hi_score;
int games, frame_no, msg_id, round_no;
int diff_opt, mode_opt, first_opt;
int quiz_q, quiz_total, quiz_subject;
int quiz_index, quiz_correct_pos;
int quiz_chosen, phase_no, feedback_timer;
int hits_no, errors_no, streak_no, best_streak;
int time_left, time_total, sel_y, end_reason;
int lives, level_no, cell_y, target_x;
char cur_word[16];
int word_len;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;
static int used_mask[4];
static char q_line1[20], q_line2[20];
static char opt_text[4][16];
static int last_bar_w;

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

static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11800 + quiz_q;
    lives = hits_no;
    level_no = streak_no;
    cell_y = sel_y;
    target_x = quiz_correct_pos;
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
        for (i = 0; i < 20; i++) {
            if (last_lines[idx][i] != s[i]) {
                same = 0;
                break;
            }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && s[i]; i++)
        last_lines[idx][i] = s[i];
    last_lines[idx][i] = 0;
    panel_line(row, s, c);
}

static const char *subject_name(int s)
{
    if (s == 0) return "GERAL";
    if (s == 1) return "RACIOCINIO";
    if (s == 2) return "PORTUGUES";
    if (s == 3) return "MATEMATICA";
    return "MISTO";
}

/* banco: linha1, linha2, correta e
 * 3 distratores (a exibicao gira a
 * ordem por sorteio). Textos novos. */
static const char *const bank[24][6] = {
    {"CAPITAL DO", "BRASIL?",
     "BRASILIA", "SAO PAULO", "RIO", "RECIFE"},
    {"MAIOR PLANETA", "DO SISTEMA SOLAR",
     "JUPITER", "SATURNO", "MARTE", "TERRA"},
    {"QUEM PINTOU A", "MONA LISA?",
     "DA VINCI", "PICASSO", "VAN GOGH", "MONET"},
    {"RIO MAIS LONGO", "DO BRASIL?",
     "AMAZONAS", "PARANA", "TOCANTINS", "SAO FRANCISCO"},
    {"METAL LIQUIDO A", "TEMP. AMBIENTE?",
     "MERCURIO", "FERRO", "COBRE", "ZINCO"},
    {"QUANTOS LADOS", "TEM UM HEXAGONO?",
     "SEIS", "CINCO", "SETE", "OITO"},
    {"QUAL E O MAIOR", "OCEANO DA TERRA?",
     "PACIFICO", "ATLANTICO", "INDICO", "ARTICO"},
    {"ANIMAL QUE SALTA", "E TEM BOLSA?",
     "CANGURU", "CAVALO", "TIGRE", "URSO"},
    {"2 4 8 16", "QUAL O PROXIMO?",
     "32", "24", "20", "64"},
    {"1 1 2 3 5", "QUAL O PROXIMO?",
     "8", "6", "7", "10"},
    {"ONTEM FOI SEXTA.", "AMANHA SERA?",
     "DOMINGO", "SABADO", "SEGUNDA", "QUINTA"},
    {"SE TODO A E B E", "TODO B E C LOGO:",
     "TODO A E C", "TODO C E A", "NENHUM A E C",
     "A NAO E B"},
    {"100 90 81 73", "QUAL O PROXIMO?",
     "66", "64", "65", "68"},
    {"A C E G", "QUAL A PROXIMA?",
     "I", "H", "J", "K"},
    {"PAI DE JOAO: 4", "ZE LI LU E QUEM?",
     "JOAO", "PEDRO", "PAULO", "CAIO"},
    {"HOJE E QUARTA.", "DAQUI A 3 DIAS?",
     "SABADO", "SEXTA", "DOMINGO", "QUINTA"},
    {"PLURAL DE", "CIDADAO?",
     "CIDADAOS", "CIDADOES", "CIDADAES", "CIDADAO"},
    {"SINONIMO DE", "RAPIDO?",
     "VELOZ", "LENTO", "CALMO", "PESADO"},
    {"ANTONIMO DE", "CHEIO?",
     "VAZIO", "PLENO", "TOTAL", "ABERTO"},
    {"QUAL PALAVRA", "E UM VERBO?",
     "CORRER", "MESA", "AZUL", "ONTEM"},
    {"FEMININO DE", "ATOR?",
     "ATRIZ", "ATORA", "AUTORA", "ACTORA"},
    {"QUAL PALAVRA TEM", "DITONGO?",
     "PAI", "MESA", "LIVRO", "CASA"},
    {"SINGULAR DE", "LAPIS?",
     "LAPIS", "LAPI", "LAPIZ", "LAPISA"},
    {"QUANTAS SILABAS", "TEM BORBOLETA?",
     "QUATRO", "TRES", "CINCO", "DUAS"}
};

static int time_seconds(void)
{
    if (diff_opt == 0) return 30;
    if (diff_opt == 1) return 20;
    return 12;
}

static int total_questions(void)
{
    if (first_opt == 0) return 5;
    if (first_opt == 1) return 10;
    return 15;
}

/* monta pergunta de matematica por
 * sorteio; opcoes[0] e a correta */
static void make_math(char opts[4][16])
{
    int a, b, op, ans, d, i, v;
    char num[10];
    op = rng_next(3);
    if (diff_opt == 0) {
        a = 2 + rng_next(11);
        b = 2 + rng_next(11);
    } else if (diff_opt == 1) {
        a = 6 + rng_next(40);
        b = 3 + rng_next(30);
    } else {
        a = 12 + rng_next(80);
        b = 6 + rng_next(60);
    }
    if (op == 2) {          /* multiplicacao */
        if (a > 15) a = 3 + rng_next(10);
        if (b > 15) b = 3 + rng_next(10);
        ans = a * b;
    } else if (op == 1) {   /* subtracao */
        if (b > a) { v = a; a = b; b = v; }
        ans = a - b;
    } else
        ans = a + b;
    q_line1[0] = 0;
    scat(q_line1, "QUANTO E ");
    num_to_str(num, a);
    scat(q_line1, num);
    if (op == 0) scat(q_line1, " + ");
    if (op == 1) scat(q_line1, " - ");
    if (op == 2) scat(q_line1, " X ");
    num_to_str(num, b);
    scat(q_line1, num);
    scat(q_line1, "?");
    scopy(q_line2, "MATEMATICA");
    d = 1 + rng_next(9);
    for (i = 0; i < 4; i++) {
        if (i == 0) v = ans;
        if (i == 1) v = ans + d;
        if (i == 2) v = ans - d;
        if (i == 3) v = ans + 10;
        if (v < 0) v = ans + d + 5;
        num_to_str(opts[i], v);
    }
    quiz_index = -1;
}

static void next_question(void)
{
    char opts[4][16];
    int i, idx, tries, offset, pos;
    quiz_q++;
    if (mode_opt < 4)
        quiz_subject = mode_opt;
    else
        quiz_subject = rng_next(4);
    scopy(cur_word, subject_name(quiz_subject));
    word_len = slen(cur_word);
    if (quiz_subject == 3) {
        make_math(opts);
    } else {
        idx = rng_next(8);
        tries = 0;
        while (used_mask[quiz_subject] & (1 << idx)) {
            idx++;
            if (idx > 7) idx = 0;
            tries++;
            if (tries > 8) {
                used_mask[quiz_subject] = 0;
                break;
            }
        }
        used_mask[quiz_subject] |= (1 << idx);
        quiz_index = quiz_subject * 8 + idx;
        scopy(q_line1, bank[quiz_index][0]);
        scopy(q_line2, bank[quiz_index][1]);
        for (i = 0; i < 4; i++)
            scopy(opts[i], bank[quiz_index][2 + i]);
    }
    /* gira a ordem das opcoes */
    offset = rng_next(4);
    for (pos = 0; pos < 4; pos++)
        scopy(opt_text[pos], opts[(pos + offset) & 3]);
    quiz_correct_pos = (4 - offset) & 3;
    quiz_chosen = -1;
    sel_y = 0;
    phase_no = 0;
    time_total = time_seconds() * 30;
    time_left = time_total;
    last_bar_w = -1;
    set_msg("ESCOLHA A OPCAO");
}

/* ---------------- desenho ---------------- */

static void draw_option(int pos)
{
    char buf[20];
    unsigned char c;
    buf[0] = 0;
    if (phase_no == 1 && pos == quiz_correct_pos)
        scat(buf, "*");
    else if (phase_no == 1 && pos == quiz_chosen)
        scat(buf, "X");
    else if (pos == sel_y)
        scat(buf, ">");
    else
        scat(buf, " ");
    buf[slen(buf) + 1] = 0;
    buf[slen(buf)] = (char)('A' + pos);
    scat(buf, " ");
    scat(buf, opt_text[pos]);
    c = C_TXT;
    if (phase_no == 1 && pos == quiz_correct_pos)
        c = C_OK;
    if (phase_no == 1 && pos == quiz_chosen)
        if (pos != quiz_correct_pos)
            c = C_BAD;
    if (phase_no == 0 && pos == sel_y)
        c = C_ACC;
    panel_line(5 + pos, buf, c);
}

static void draw_bar(void)
{
    int w;
    w = 0;
    if (time_total > 0)
        w = (time_left * 56) / time_total;
    if (w == last_bar_w) return;
    last_bar_w = w;
#ifdef SG6
    rect_el(4, 37, 56, 2, C_BG);
    if (w > 0)
        rect_el(4, 37, w, 2, C_ACC);
#else
    rect(8, 148, 112, 6, C_BG);
    if (w > 0)
        rect(8, 148, w * 2, 6, C_ACC);
#endif
}

static void draw_hud(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, subject_name(quiz_subject));
    scat(buf, " ");
    pair(buf, "", quiz_q);
    pair(buf, "/", quiz_total);
    draw_line_cached(0, 0, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " T ", (time_left + 29) / 30);
    draw_line_cached(1, 1, buf, C_TXT);
    draw_line_cached(2, 10, msg_buf, C_TXT);
    lines_valid = 1;
}

static void draw_play_full(void)
{
    int i;
    clear_screen();
    lines_valid = 0;
    panel_line(2, q_line1, C_TXT);
    panel_line(3, q_line2, C_TXT);
    for (i = 0; i < 4; i++)
        draw_option(i);
    panel_line(11, control_joystick_mode
               ? "CIMA/BAIXO FOGO"
               : "A/Z M CONFIRMA", C_ACC);
    last_bar_w = -1;
    draw_bar();
    draw_hud();
    sync_score();
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char letters[4] = {'G', 'R', 'P', 'M'};
    static const unsigned char boxc[4] =
        {C_BOX1, C_BOX2, C_BOX3, C_BOX4};
    int i;
    char one[2];
    clear_screen();
    panel_line(0, "EDUCATIONAL", C_ACC);
    panel_line(1, "QUIZ ZX81", C_TXT);
    one[1] = 0;
    for (i = 0; i < 4; i++) {
        one[0] = letters[i];
#ifdef SG6
        rect_el(8 + i * 13, 10, 10, 8, boxc[i]);
        rect_el(11 + i * 13, 12, 4, 4, C_BG);
#else
        rect(10 + i * 29, 38, 24, 40, boxc[i]);
#ifdef MONO
        rect(12 + i * 29, 40, 20, 36, C_BG);
#endif
        draw_text_xy(18 + i * 29, 52, one,
                     C_TXT, 2);
#endif
    }
    panel_line(6, "CONTRA RELOGIO", C_TXT);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, subject_name(mode_opt));
    draw_line_cached(3, 7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "Z TEMPO ", time_seconds());
    scat(buf, "S");
    draw_line_cached(4, 8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 PERGUNTAS ", total_questions());
    draw_line_cached(5, 9, buf, C_ACC);
    draw_line_cached(6, 10, "M JOGA H AJUDA", C_TXT);
    draw_line_cached(7, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "4 MATERIAS MISTO",
        "PERGUNTA SORTEIO",
        "A/Z MOVE CURSOR",
        "M CONFIRMA OPCAO",
        "ACERTO 100+BONUS",
        "ERRO TIRA 25 PTS",
        "TEMPO ESGOTADO",
        "TAMBEM TIRA 25"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(11, "M TITULO", C_TXT);
}

static const char *grade_text(void)
{
    int pct;
    pct = 0;
    if (quiz_total > 0)
        pct = (hits_no * 100) / quiz_total;
    if (pct >= 90) return "NOTA A GENIO!";
    if (pct >= 75) return "NOTA B OTIMO";
    if (pct >= 60) return "NOTA C BOM";
    if (pct >= 40) return "NOTA D REGULAR";
    return "NOTA E ESTUDE";
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, "FIM DO QUIZ", C_ACC);
    panel_line(2, grade_text(), C_TXT);
    buf[0] = 0;
    pair(buf, "ACERTOS ", hits_no);
    pair(buf, "/", quiz_total);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ERROS ", errors_no);
    panel_line(5, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "SEQUENCIA ", best_streak);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(8, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(9, buf, C_TXT);
    panel_line(11, "M TITULO", C_ACC);
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    if (hits_no * 2 >= quiz_total)
        sfx_fanfare();
    else
        sfx_boom();
    draw_game_over();
    sync_score();
}

static void setup_game(void)
{
    int i;
    games++;
    score = 0;
    hits_no = 0;
    errors_no = 0;
    streak_no = 0;
    best_streak = 0;
    quiz_q = 0;
    quiz_total = total_questions();
    end_reason = 0;
    for (i = 0; i < 4; i++)
        used_mask[i] = 0;
    rng_state = (unsigned int)(23456 + frame_no * 131);
    game_state = 2;
    next_question();
    draw_play_full();
}

/* responde com a opcao escolhida
 * (-1 = tempo esgotado) */
static void answer(int chosen)
{
    char buf[36];
    int gain;
    quiz_chosen = chosen;
    phase_no = 1;
    feedback_timer = 55;
    if (chosen == quiz_correct_pos) {
        hits_no++;
        streak_no++;
        if (streak_no > best_streak)
            best_streak = streak_no;
        gain = 100 + (time_left / 30) * 2;
        if (streak_no >= 3)
            gain = gain + 25;
        score = score + (unsigned int)gain;
        buf[0] = 0;
        pair(buf, "CERTO! +", gain);
        set_msg(buf);
        sfx_ok();
    } else {
        errors_no++;
        streak_no = 0;
        if (score >= 25)
            score = score - 25;
        else
            score = 0;
        if (chosen < 0) {
            end_reason = 2;
            set_msg("TEMPO ESGOTADO");
        } else {
            buf[0] = 0;
            scat(buf, "ERA ");
            scat(buf, opt_text[quiz_correct_pos]);
            set_msg(buf);
        }
        sfx_bad();
    }
    draw_option(0);
    draw_option(1);
    draw_option(2);
    draw_option(3);
    draw_hud();
    sync_score();
}

static void advance(void)
{
    if (quiz_q >= quiz_total) {
        game_over();
        return;
    }
    next_question();
    draw_play_full();
}

static void move_cursor(int dy)
{
    int old;
    old = sel_y;
    sel_y = sel_y + dy;
    if (sel_y < 0) sel_y = 3;
    if (sel_y > 3) sel_y = 0;
    draw_option(old);
    draw_option(sel_y);
    sync_score();
}

static void play_frame(void)
{
    if (phase_no == 1) {
        if (ev_char == 'M' || ev_char == '9'
            || ev_char == '\\' || ev_char == '[') {
            advance();
            return;
        }
        feedback_timer--;
        if (feedback_timer <= 0)
            advance();
        return;
    }
    if (control_joystick_mode) {
        if (ev_char == 'I') move_cursor(-1);
        else if (ev_char == 'Q') move_cursor(1);
        else if (ev_char == '9') answer(sel_y);
    } else {
        if (ev_char == 'A') move_cursor(-1);
        else if (ev_char == 'Z') move_cursor(1);
        else if (ev_char == 'M' || ev_char == '\\'
                 || ev_char == '[')
            answer(sel_y);
    }
    if (phase_no == 0) {
        time_left--;
        if (time_left <= 0) {
            time_left = 0;
            draw_bar();
            answer(-1);
            return;
        }
        draw_bar();
        draw_hud();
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
    round_no = 11800;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    diff_opt = 1;
    mode_opt = 4;
    first_opt = 1;
    score = 0;
    quiz_q = 0;
    quiz_total = 10;
    quiz_subject = 0;
    quiz_index = -1;
    quiz_correct_pos = 0;
    quiz_chosen = -1;
    phase_no = 0;
    hits_no = 0;
    errors_no = 0;
    streak_no = 0;
    best_streak = 0;
    time_left = 0;
    time_total = 0;
    sel_y = 0;
    end_reason = 0;
    rng_state = 34567;
    scopy(cur_word, "MISTO");
    word_len = 5;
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
    lines_valid = 0;
    draw_title();
    for (;;) {
        poll_input();
        (void)read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                mode_opt++;
                if (mode_opt > 4) mode_opt = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                first_opt++;
                if (first_opt > 2) first_opt = 0;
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
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_play_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T'
                && !control_joystick_mode
                && phase_no == 0) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA", C_TXT);
                panel_line(7, "T TITULO", C_ACC);
            } else
                play_frame();
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0)
                ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
