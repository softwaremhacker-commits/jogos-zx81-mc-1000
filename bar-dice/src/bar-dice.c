/*
 * BAR-DICE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: Kismet nao tem
 * edicao ZX81 confirmada (buscas
 * Sinclair Library, Timex/Sinclair,
 * NVG/WOS, zx81stuff: nada; so o
 * jogo de dados de mesa de 1964).
 * Substituto: Bar-Dice, Biocal
 * Software p/ TS 1000 (familia
 * ZX81), descrito no indice
 * Timex/Sinclair como variacao de
 * Yahtzee. Slug bar-dice ausente
 * do catalogo, do repo e da
 * sequencia 125. Yahtzee ZX81 ja
 * convertido e titulo distinto.
 * Mecanica recriada das regras
 * publicas dos dados de bar/poker:
 * 5 dados 9 10 J Q K A, ate 3
 * rolagens guardando dados, mao
 * de poker mais forte vence a
 * rodada contra a CPU. Adaptacoes:
 * meta de rodadas (Z), nivel da
 * CPU (A), quem abre (2), pontos
 * por rodada e bonus de 50 na
 * quadra de cinco iguais (cinco
 * iguais). Sem codigo ou arte
 * copiados; pt-BR sem acentos.
 * Teclado O/P cursor, M guarda/
 * solta, A rola, Z para, T pausa;
 * joystick Y/1 cursor, fogo
 * guarda, cima rola, Q=baixo so
 * no joystick para. Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 125, conjunto ZX 81.
 * Modo de jogo, IRQ propria, matriz
 * AY reg7 reescrito a cada varredura,
 * desenho incremental sem flicker.
 * CG6 $98, RG6 -DMONO $9E (preto
 * sobre branco), SG6 -DSG6 $60 (A/S
 * global, placar em blocos, EMU1000
 * nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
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
#define C_SUIT    1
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
 * destaque vermelho, cartas amarelas */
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
#define C_BORDER  2
#define C_WALL    0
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


/* ---- o jogo: bar-dice ---- */
/* Coordenadas logicas 128x192.
 * CG6/RG6: pixels. SG6: x/2, y/4
 * em elementos de bloco.
 * Valores 1..6 = 9,10,J,Q,K,A. */
int game_state;
unsigned int score, hi_score;
int games, frame_no, round_no;
int diff_opt, mode_opt, first_opt;
int dice_p[5], dice_c[5];
int hold_p[5], hold_c[5];
int hand_p_tie[5], hand_c_tie[5];
int cursor_no, rolls_left, cpu_rolls_left;
int turn_no, opener_no, target_no;
int wins_no, losses_no, draws_no, rounds_no;
int hand_p_rank, hand_c_rank;
int hand_p_pts, hand_c_pts;
int last_winner, last_pts, bonus_no;
int rolls_no, holds_no, illegal_no, cpu_steps;
int end_reason, msg_id;
static int hud_dirty, msg_timer, cpu_timer;
static int prev_dp[5], prev_dc[5];
static int prev_hp[5], prev_hc[5];
static int prev_cursor, dice_valid;
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;
static unsigned int rng_state;

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{
    scopy(msg_buf, s); msg_id++; msg_timer = 200;
    hud_dirty = 1;
}
static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static int target_wins(void)
{
    static const int g[4] = {2, 3, 5, 7};
    return g[mode_opt];
}
/* avalia mao: rank 0 carta alta, 1 par,
 * 2 dois pares, 3 trinca, 4 sequencia,
 * 5 full house, 6 quadra, 7 cinco iguais.
 * tie[] expandido p/ desempate lexico. */
static int eval_hand(int *dice, int *tie)
{
    int cnt[7];
    int i, v, maxc, pairs, distinct, mn, mx;
    int used[7];
    int ti, best, bestc;
    for (v = 0; v < 7; v++) { cnt[v] = 0; used[v] = 0; }
    for (i = 0; i < 5; i++) {
        v = dice[i];
        if (v >= 1 && v <= 6) cnt[v] = cnt[v] + 1;
    }
    maxc = 0; pairs = 0; distinct = 0; mn = 7; mx = 0;
    for (v = 1; v <= 6; v++) {
        if (cnt[v] > maxc) maxc = cnt[v];
        if (cnt[v] == 2) pairs++;
        if (cnt[v] > 0) {
            distinct++;
            if (v < mn) mn = v;
            if (v > mx) mx = v;
        }
    }
    ti = 0;
    while (ti < 5) {
        best = 0; bestc = -1;
        for (v = 6; v >= 1; v--) {
            if (!used[v] && cnt[v] > 0) {
                if (cnt[v] > bestc) {
                    bestc = cnt[v]; best = v;
                }
            }
        }
        if (best == 0) break;
        used[best] = 1;
        for (i = 0; i < bestc && ti < 5; i++)
            tie[ti++] = best;
    }
    while (ti < 5) tie[ti++] = 0;
    if (maxc == 5) return 7;
    if (maxc == 4) return 6;
    if (maxc == 3 && pairs == 1) return 5;
    if (distinct == 5 && mx - mn == 4) return 4;
    if (maxc == 3) return 3;
    if (pairs == 2) return 2;
    if (pairs == 1) return 1;
    return 0;
}
static int hand_pts(int *dice, int rank)
{
    int i, s;
    s = rank * 10;
    for (i = 0; i < 5; i++) s += dice[i];
    return s;
}
static void refresh_hands(void)
{
    hand_p_rank = eval_hand(dice_p, hand_p_tie);
    hand_c_rank = eval_hand(dice_c, hand_c_tie);
    hand_p_pts = hand_pts(dice_p, hand_p_rank);
    hand_c_pts = hand_pts(dice_c, hand_c_rank);
}
/* 1 jogador, 2 cpu, 0 empate */
static int compare_hands(void)
{
    int i, a, b;
    refresh_hands();
    if (hand_p_rank > hand_c_rank) return 1;
    if (hand_p_rank < hand_c_rank) return 2;
    for (i = 0; i < 5; i++) {
        a = hand_p_tie[i]; b = hand_c_tie[i];
        if (a > b) return 1;
        if (a < b) return 2;
    }
    return 0;
}
static const char *rank_name(int r)
{
    static const char *const n[8] = {
        "CARTA ALTA", "UM PAR", "DOIS PARES",
        "TRINCA", "SEQUENCIA", "FULL HOUSE",
        "QUADRA", "CINCO IGUAIS"
    };
    if (r < 0) r = 0;
    if (r > 7) r = 7;
    return n[r];
}
static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
    round_no = 12500 + rounds_no;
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
                same = 0; break;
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
static void lrect(int x, int y, int w, int h,
                  unsigned char c)
{
#ifdef SG6
    int ew = w / 2, eh = h / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}
/* dado i na fileira y: caixa 20x24,
 * face 9/10/J/Q/K/A, guardado com
 * borda de destaque e SEG abaixo */
static void draw_die(int i, int y, int val,
                     int held, int cursor)
{
    int x;
    char lbl[3];
    x = 4 + i * 25;
    lrect(x - 2, y - 6, 24, 6, C_BG);
    if (cursor)
        lrect(x + 6, y - 5, 8, 4, C_ACC);
    if (val < 1 || val > 6) {
        lrect(x, y, 20, 20, C_BG);
        lrect(x, y, 20, 2, C_TXT);
        lrect(x, y + 18, 20, 2, C_TXT);
        lbl[0] = '-'; lbl[1] = 0;
    } else {
        if (val == 1) { lbl[0] = '9'; lbl[1] = 0; }
        else if (val == 2) {
            lbl[0] = '1'; lbl[1] = '0'; lbl[2] = 0;
        }
        else if (val == 3) { lbl[0] = 'J'; lbl[1] = 0; }
        else if (val == 4) { lbl[0] = 'Q'; lbl[1] = 0; }
        else if (val == 5) { lbl[0] = 'K'; lbl[1] = 0; }
        else { lbl[0] = 'A'; lbl[1] = 0; }
#ifdef MONO
        if (held) {
            rect(x, y, 20, 20, 0);
            draw_text_xy(x + (val == 2 ? 6 : 8),
                         y + 5, lbl, 1, 2);
        } else {
            rect(x, y, 20, 20, 0);
            rect(x + 2, y + 2, 16, 16, 1);
            draw_text_xy(x + (val == 2 ? 6 : 8),
                         y + 5, lbl, 0, 2);
        }
#elif defined(SG6)
        rect_el(x / 2, y / 4, 10, 5,
                held ? C_ACC : C_TXT);
        /* face como furos pretos: a cor
         * da celula SG6 e unica */
        draw_text_xy(x / 2 + (val == 2 ? 2 : 4),
                     y / 4, lbl, C_BG, 1);
#else
        rect(x, y, 20, 20, held ? C_ACC : C_TXT);
        rect(x + 2, y + 2, 16, 16, C_TXT);
        draw_text_xy(x + (val == 2 ? 6 : 8),
                     y + 5, lbl,
                     val >= 5 ? C_ACC : C_BG, 2);
#endif
    }
    lrect(x - 2, y + 20, 24, 8, C_BG);
    if (held) {
#ifdef SG6
        mini_text(x / 2 + 2, y / 4 + 5, "SEG", C_ACC);
#else
        draw_text_xy(x + 4, y + 21, "SEG", C_ACC, 1);
#endif
    }
}
static void draw_dice_delta(int force)
{
    int i, cur;
    for (i = 0; i < 5; i++) {
        cur = 0;
        if (game_state == 2 && cursor_no == i) cur = 1;
        if (force || !dice_valid ||
            prev_dp[i] != dice_p[i] ||
            prev_hp[i] != hold_p[i] ||
            (prev_cursor == i) != (cur == 1))
            draw_die(i, 66, dice_p[i], hold_p[i], cur);
        if (force || !dice_valid ||
            prev_dc[i] != dice_c[i] ||
            prev_hc[i] != hold_c[i])
            draw_die(i, 116, dice_c[i], hold_c[i], 0);
        prev_dp[i] = dice_p[i]; prev_hp[i] = hold_p[i];
        prev_dc[i] = dice_c[i]; prev_hc[i] = hold_c[i];
    }
    prev_cursor = (game_state == 2) ? cursor_no : -1;
    dice_valid = 1;
}
static void draw_hud(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "VOCE ", wins_no);
    pair(buf, " X ", losses_no);
    scat(buf, " CPU");
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "META ", target_no);
    pair(buf, " PTS ", (int)score);
    draw_line_cached(1, 1, buf, C_ACC);
    if (game_state == 2) {
        buf[0] = 0;
        pair(buf, "SUA VEZ ROL ", rolls_left);
        draw_line_cached(2, 2, buf, C_TXT);
    } else if (game_state == 4) {
        buf[0] = 0;
        pair(buf, "VEZ CPU ROL ", cpu_rolls_left);
        draw_line_cached(2, 2, buf, C_ACC);
    } else if (game_state == 6) {
        if (last_winner == 1)
            draw_line_cached(2, 2, "RODADA SUA",
                             C_TXT);
        else if (last_winner == 2)
            draw_line_cached(2, 2, "RODADA DA CPU",
                             C_ACC);
        else
            draw_line_cached(2, 2, "EMPATE NA RODADA",
                             C_TXT);
    }
    draw_line_cached(3, 3, "SEUS DADOS", C_TXT);
    draw_line_cached(4, 6, "DADOS DA CPU", C_ACC);
    buf[0] = 0;
    scat(buf, rank_name(hand_p_rank));
    pair(buf, " ", hand_p_pts);
    draw_line_cached(5, 9, buf, C_TXT);
    buf[0] = 0;
    scat(buf, rank_name(hand_c_rank));
    pair(buf, " ", hand_c_pts);
    draw_line_cached(6, 10, buf, C_ACC);
    draw_line_cached(7, 11, msg_buf, C_TXT);
    hud_dirty = 0;
    sync_score();
}
static void draw_play_full(void)
{
    clear_screen();
    lines_valid = 0;
    dice_valid = 0;
    refresh_hands();
    draw_dice_delta(1);
    draw_hud();
    lines_valid = 1;
}
static void roll_dice(int *dice, int *hold)
{
    int i;
    for (i = 0; i < 5; i++)
        if (!hold[i]) dice[i] = rng_next(6) + 1;
    rolls_no++;
    refresh_hands();
    hud_dirty = 1;
}
static void clear_holds(int *hold)
{
    int i;
    for (i = 0; i < 5; i++) hold[i] = 0;
}
static void draw_game_over(void);
static void finish_round(void)
{
    int pts;
    last_winner = compare_hands();
    rounds_no++;
    last_pts = 0;
    if (last_winner == 1) {
        wins_no++;
        pts = 10 + hand_p_rank * 10;
        if (hand_p_rank == 7) {
            pts += 50;
            bonus_no++;
            set_msg("BONUS 50");
        } else
            set_msg("RODADA SUA");
        last_pts = pts;
        score += (unsigned int)pts;
        sfx_fanfare();
    } else if (last_winner == 2) {
        losses_no++;
        set_msg("RODADA DA CPU");
        sfx_bad();
    } else {
        draws_no++;
        set_msg("EMPATE");
        sfx_flag();
    }
    sync_score();
    if (wins_no >= target_no || losses_no >= target_no) {
        end_reason = (wins_no >= target_no) ? 1 : 2;
        if (end_reason == 1) {
            score += 100;
            set_msg("BONUS 100");
        }
        game_state = 5;
        sync_score();
        draw_game_over();
        sync_score();
        return;
    }
    game_state = 6;
    hud_dirty = 1;
    draw_dice_delta(0);
    draw_hud();
}
static void start_player_turn(void)
{
    int i;
    turn_no = 0;
    clear_holds(hold_p);
    for (i = 0; i < 5; i++) hold_p[i] = 0;
    rolls_left = 3;
    cursor_no = 0;
    roll_dice(dice_p, hold_p);
    rolls_left = 2;
    game_state = 2;
    set_msg("M GUARDA A ROLA");
    draw_play_full();
}
static void start_cpu_turn(void)
{
    int i;
    turn_no = 1;
    clear_holds(hold_c);
    for (i = 0; i < 5; i++) {
        dice_c[i] = 0;
        hold_c[i] = 0;
    }
    cpu_rolls_left = 3;
    cpu_timer = 20;
    game_state = 4;
    set_msg("CPU PENSANDO");
    draw_play_full();
}
static void end_player_turn(void)
{
    clear_holds(hold_p);
    if (opener_no == 0)
        start_cpu_turn();
    else
        finish_round();
}
static void end_cpu_turn(void)
{
    clear_holds(hold_c);
    if (opener_no == 1)
        start_player_turn();
    else
        finish_round();
}
static void start_round(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        dice_p[i] = 0; dice_c[i] = 0;
        hold_p[i] = 0; hold_c[i] = 0;
    }
    last_winner = 0; last_pts = 0;
    if (first_opt == 0) opener_no = 0;
    else if (first_opt == 1) opener_no = 1;
    else if (first_opt == 2)
        opener_no = rounds_no & 1;
    else
        opener_no = rng_next(2);
    refresh_hands();
    if (opener_no == 0)
        start_player_turn();
    else
        start_cpu_turn();
}
static void setup_game(void)
{
    games++;
    wins_no = 0; losses_no = 0; draws_no = 0;
    rounds_no = 0; bonus_no = 0;
    rolls_no = 0; holds_no = 0; illegal_no = 0;
    cpu_steps = 0; end_reason = 0;
    score = 0;
    target_no = target_wins();
    rng_state = (unsigned int)(27183 + frame_no * 131);
    sync_score();
    start_round();
}
/* CPU guarda o maior grupo; nivel
 * forte tambem busca sequencia */
static void cpu_decide(void)
{
    int cnt[7];
    int i, v, best, bestc, distinct, mn, mx;
    for (v = 0; v < 7; v++) cnt[v] = 0;
    for (i = 0; i < 5; i++) {
        v = dice_c[i];
        if (v >= 1 && v <= 6) cnt[v] = cnt[v] + 1;
    }
    best = 0; bestc = 0; distinct = 0; mn = 7; mx = 0;
    for (v = 1; v <= 6; v++) {
        if (cnt[v] >= bestc) { bestc = cnt[v]; best = v; }
        if (cnt[v] > 0) {
            distinct++;
            if (v < mn) mn = v;
            if (v > mx) mx = v;
        }
    }
    clear_holds(hold_c);
    if (diff_opt == 0) {
        for (i = 0; i < 5; i++)
            hold_c[i] = rng_next(2);
        return;
    }
    if (diff_opt >= 2 && distinct == 4 &&
        mx - mn <= 4 && bestc == 2) {
        /* guarda um de cada valor */
        for (v = 1; v <= 6; v++) cnt[v] = 0;
        for (i = 0; i < 5; i++) {
            v = dice_c[i];
            if (cnt[v] == 0) {
                hold_c[i] = 1;
                cnt[v] = 1;
            }
        }
        return;
    }
    if (bestc >= 2) {
        for (i = 0; i < 5; i++)
            if (dice_c[i] == best) hold_c[i] = 1;
        return;
    }
    /* sem par: guarda o maior */
    for (i = 0; i < 5; i++)
        if (dice_c[i] == mx) hold_c[i] = 1;
}
static int cpu_should_stand(void)
{
    if (cpu_rolls_left <= 0) return 1;
    refresh_hands();
    if (hand_c_rank >= 5) return 1;
    if (diff_opt == 0 && rng_next(2) == 0) return 1;
    if (diff_opt == 3 && opener_no == 0) {
        if (compare_hands() == 2 &&
            hand_c_rank >= 2)
            return 1;
    }
    if (diff_opt >= 2 && hand_c_rank >= 4) return 1;
    return 0;
}
static void cpu_step(void)
{
    cpu_steps++;
    if (cpu_rolls_left == 3) {
        roll_dice(dice_c, hold_c);
        cpu_rolls_left = 2;
        sfx_ok();
        set_msg("CPU ROLOU");
        return;
    }
    if (cpu_should_stand()) {
        set_msg("CPU PAROU");
        end_cpu_turn();
        return;
    }
    cpu_decide();
    roll_dice(dice_c, hold_c);
    cpu_rolls_left--;
    sfx_ok();
    set_msg("CPU ROLOU");
    if (cpu_rolls_left <= 0) {
        /* mostra a mao final um pouco */
        cpu_timer = 25;
    }
}
static void draw_title_status(void);
static void draw_title(void)
{
    int i;
    static const int ex[5] = {6, 6, 6, 5, 5};
    clear_screen();
    panel_line(0, "BAR-DICE", C_ACC);
    panel_line(1, "DADOS DE BAR", C_TXT);
    for (i = 0; i < 5; i++)
        draw_die(i, 44, ex[i], i < 3, 0);
    panel_line(5, "FULL HOUSE", C_TXT);
    lines_valid = 0;
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[36];
    static const char *const lv[4] = {
        "FACIL", "NORMAL", "FORTE", "MESTRE"
    };
    static const char *const op[4] = {
        "VOCE", "CPU", "ALTERNA", "SORTEIO"
    };
    buf[0] = 0;
    scat(buf, "A CPU ");
    scat(buf, lv[diff_opt]);
    draw_line_cached(4, 7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "Z META ", target_wins());
    scat(buf, " ROD");
    draw_line_cached(5, 8, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 ABRE ");
    scat(buf, op[first_opt]);
    draw_line_cached(6, 9, buf, C_ACC);
    draw_line_cached(7, 10, "M JOGA H AJUDA", C_TXT);
    draw_line_cached(3, 11, "MARCELO C SILVA", C_TXT);
    lines_valid = 1;
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "DADOS 9 10 J Q K A",
        "ATE 3 ROLAGENS",
        "GUARDE OS BONS",
        "MAO DE POKER",
        "MAIS FORTE VENCE",
        "A RODADA CONTRA",
        "A CPU META DE",
        "RODADAS VENCE"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(11, "M TITULO", C_TXT);
}
static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, end_reason == 1 ? "VOCE VENCEU"
                                  : "CPU VENCEU",
               C_ACC);
    buf[0] = 0;
    pair(buf, "RODADAS ", wins_no);
    pair(buf, " X ", losses_no);
    panel_line(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "EMPATES ", draws_no);
    pair(buf, " BONUS ", bonus_no);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(5, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(7, buf, C_ACC);
    panel_line(11, "M TITULO", C_ACC);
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
static int cur_input;
static void player_action(char ch)
{
    if (control_joystick_mode) {
        if (ch == 'Y') {
            if (cursor_no > 0) cursor_no--;
        } else if (ch == '1') {
            if (cursor_no < 4) cursor_no++;
        } else if (ch == '9') {
            hold_p[cursor_no] = hold_p[cursor_no] ? 0 : 1;
            holds_no++;
            sfx_flag();
        } else if (ch == 'I') {
            if (rolls_left > 0) {
                roll_dice(dice_p, hold_p);
                rolls_left--;
                sfx_ok();
                set_msg("ROLAGEM FEITA");
                if (rolls_left <= 0) {
                    draw_dice_delta(0);
                    end_player_turn();
                    return;
                }
            } else
                illegal_no++;
        } else if (ch == 'Q') {
            end_player_turn();
            return;
        }
    } else {
        if (ch == 'O') {
            if (cursor_no > 0) cursor_no--;
        } else if (ch == 'P') {
            if (cursor_no < 4) cursor_no++;
        } else if (ch == 'M') {
            hold_p[cursor_no] = hold_p[cursor_no] ? 0 : 1;
            holds_no++;
            sfx_flag();
        } else if (ch == 'A') {
            if (rolls_left > 0) {
                roll_dice(dice_p, hold_p);
                rolls_left--;
                sfx_ok();
                set_msg("ROLAGEM FEITA");
                if (rolls_left <= 0) {
                    draw_dice_delta(0);
                    end_player_turn();
                    return;
                }
            } else
                illegal_no++;
        } else if (ch == 'Z') {
            end_player_turn();
            return;
        }
    }
    hud_dirty = 1;
    draw_dice_delta(0);
    if (hud_dirty) draw_hud();
}
int main(void)
{
    int i;
    round_no = 12500;
    games = 0; hi_score = 0; frame_no = 0;
    diff_opt = 1; mode_opt = 1; first_opt = 0;
    score = 0; target_no = 3;
    wins_no = 0; losses_no = 0; draws_no = 0;
    rounds_no = 0; bonus_no = 0;
    rolls_no = 0; holds_no = 0; illegal_no = 0;
    cpu_steps = 0; end_reason = 0; msg_id = 0;
    cursor_no = 0; rolls_left = 0; cpu_rolls_left = 0;
    turn_no = 0; opener_no = 0;
    last_winner = 0; last_pts = 0;
    cpu_timer = 0; msg_timer = 0;
    for (i = 0; i < 5; i++) {
        dice_p[i] = 0; dice_c[i] = 0;
        hold_p[i] = 0; hold_c[i] = 0;
        hand_p_tie[i] = 0; hand_c_tie[i] = 0;
    }
    refresh_hands();
    rng_state = 34567;
    scopy(msg_buf, "BAR-DICE");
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
    ticks = 0; next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    sync_score();
    lines_valid = 0;
    draw_title();
    for (;;) {
        poll_input();
        cur_input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                diff_opt++;
                if (diff_opt > 3) diff_opt = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                mode_opt++;
                if (mode_opt > 3) mode_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                first_opt++;
                if (first_opt > 3) first_opt = 0;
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
        } else if (game_state == 6) {
            if (control_joystick_mode) {
                if (ev_char == '9')
                    start_round();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[')
                start_round();
        } else if (game_state == 4) {
            if (ev_char == 'T' && !control_joystick_mode) {
                /* pausa so na vez do jogador */
                illegal_no++;
            }
            if (--cpu_timer <= 0) {
                cpu_timer = 25;
                cpu_step();
                if (game_state == 4) {
                    draw_dice_delta(0);
                    draw_hud();
                }
            }
        } else if (game_state == 2) {
            if (ev_char == 'T'
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA", C_TXT);
                panel_line(7, "T TITULO", C_ACC);
            } else if (ev_char)
                player_action(ev_char);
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
