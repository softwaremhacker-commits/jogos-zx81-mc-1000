/*
 * WORD MASTERMIND ZX81 -> CCE MC-1000
 * Troca declarada: Wheel of Fortune nao se
 * confirmou como edicao ZX81 distinta (so
 * versoes TS2068 tipo Money Machine, e
 * hangman/pendu ja convertidos). Substituto:
 * "Word Mastermind", ZX81 16K, 1981, na
 * Sinclair Library (editora nao registrada);
 * tambem na Cassette 2 de Michael Orwin
 * (Sinclair User, nov/1982). Slug conferido
 * com grep -i no CATALOGO-ZX81.md e no repo:
 * ausente (mastermind numerico e outro jogo).
 * Recriacao original das regras publicas do
 * Mastermind de palavras, sem ROM, codigo ou
 * arte copiados. Adaptacoes: palavra secreta
 * pt-BR sem acentos de lista embutida, tamanho
 * 4/5/6, 8/10/12 tentativas, retorno so em
 * contagem (certas no lugar / perto fora do
 * lugar, sem dizer quais), palpite precisa
 * estar na lista, dica opcional revela uma
 * letra e custa 1 tentativa, pontos por
 * tentativas restantes. Textos pt-BR.
 * Titulo: A tamanho, Z tentativas, 2 dica,
 * H ajuda, M/ENTER teclado, fogo joystick 1
 * (Q = baixo do joystick; nao misture).
 * Jogo: letras digitam, ENTER confirma,
 * ] apaga, espaco limpa, / dica, : pausa.
 * Joystick move no alfabeto, fogo escolhe,
 * - apaga, = confirma.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 118, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY reg7
 * reescrito a cada varredura, desenho
 * incremental. CG6 $98, RG6 -DMONO $9E
 * (preto sobre branco), SG6 -DSG6 $60
 * (A/S global, tudo em blocos; EMU1000 nao
 * renderiza SG6). BSS<$4000. Sem soma de
 * comparacoes booleanas.
 */
#include <arch/z80.h>
#include <string.h>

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

/* matriz completa: 8 linhas (latch ~(1<<linha)),
 * 6 colunas; colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\\]^_ ([ = ENTER, \\ = espaco,
 * ] = apaga) / 01234567 / 89:;,-./
 * Borda de subida por tecla, ev_char = tecla nova. */
static unsigned char ev_prev_mat[8];

static void poll_input(void)
{
    static const char *const col_chars[6] = {
        "@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
        "XYZ[\\]^_", "01234567", "89:;,-./"
    };
    int line, col;
    unsigned char cur, fresh;
    ev_char = 0;
    for (line = 0; line < 8; line++) {
        cur = scan_line((unsigned char)~(1 << line))
              & 0x3F;
        fresh = (unsigned char)(cur
                & (unsigned char)~ev_prev_mat[line]);
        if (fresh && !ev_char) {
            for (col = 0; col < 6; col++) {
                if (fresh & (1 << col)) {
                    const char *cs = col_chars[col];
                    ev_char = cs[line];
                    break;
                }
            }
        }
        ev_prev_mat[line] = cur;
    }
}

static void input_reset(void)
{
    int i;
    for (i = 0; i < 8; i++)
        ev_prev_mat[i] = 0;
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

/* ---------------- o jogo ---------------- */
#if defined(SG6)
#define COL_TILE_A 4
#define COL_BORD_A 2
#define COL_INK_A  1
#define COL_TILE_B 1
#define COL_BORD_B 3
#define COL_INK_B  4
#define COL_CURSOR 3
#elif defined(MONO)
#define COL_TILE_A 1
#define COL_BORD_A 0
#define COL_INK_A  0
#define COL_TILE_B 0
#define COL_BORD_B 0
#define COL_INK_B  1
#define COL_CURSOR 0
#else
#define COL_TILE_A 1
#define COL_BORD_A 0
#define COL_INK_A  2
#define COL_TILE_B 3
#define COL_BORD_B 1
#define COL_INK_B  1
#define COL_CURSOR 1
#endif
#define TILE_H 28

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, quota_no, cell_x, cell_y;
int phase_no, errors_no, target_x, target_y;
int players_mode, speed_opt;
int bet_no, result_no, insurance_no;
int doubled_no, player_n, dealer_n, deck_pos;
int wins_no, space_edge;
int player_cards[8];
int dealer_cards[8];
char cur_word[12];
char scr_word[12];
char ans_word[12];
int word_len, ans_len;
int time_left, attempts_no, hint_used, picker_no;
char grid_cells[26];
int grid_n, sel_len, min_len;

static const char *const dict4[] = {
 "CASA","BOLA","GATO","PATO","MESA","FOGO","VELA","RODA",
 "DADO","SAPO","BOLO","FACA","MAPA","NAVE","FLOR","LOBO",
 "PIPA","LUNA","COPO","DEDO","RATO","VACA","URSO","ONCA"
};
static const char *const dict5[] = {
 "LIVRO","PEIXE","ZEBRA","PRAIA","CAMPO","PORTA","BANCO","CARRO",
 "PONTE","FONTE","MONTE","VERDE","PEDRA","TERRA","FOLHA","CHUVA",
 "NUVEM","VENTO","FESTA","DANCA","CALCA","MEIAS","CORES","TIGRE"
};
static const char *const dict6[] = {
 "PLANTA","MUSICA","JANELA","ESCOLA","BANANA","MACACO","CAVALO","BRANCO",
 "FLORES","PEDRAS","FOLHAS","CAMISA","SAPATO","QUADRO","PAREDE","COELHO",
 "TELHAS","PORTAS","LIVROS","PEIXES","ZEBRAS","PRAIAS","CAMPOS","BANCOS"
};

static int tam_opt, tent_opt, dica_opt;
static int prev_input;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[6][20];
static int lines_valid;
static int hud_key_a, hud_key_b;
static char hist[12][8];
static int hist_n;
static int hist_c[12], hist_p[12];

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1; if (ew < 1) ew = 1;
    eh = h >> 2; if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}
static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_id++; }
static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static void sync_score(void)
{
    time_left = quota_no - attempts_no;
    if (time_left < 0) time_left = 0;
    lives = time_left;
    target_x = hits_no;
    target_y = dealer_n;
    cell_x = player_x; cell_y = player_y;
    picker_no = player_y * 14 + player_x;
    phase_no = (game_state == 5) ? 1 : 0;
    round_no = 11800 + level_no;
    wins_no = games;
    player_n = word_len;
    sel_len = ans_len;
    min_len = word_len;
    grid_n = word_len;
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
static int tile_w_for(int len)
{ if (len <= 4) return 24; if (len == 5) return 22; return 19; }
static void draw_one_tile(int y, const char *str,
    int filled, int len, int i, unsigned char tile,
    unsigned char bord, unsigned char ink)
{
    int tw, total, x; char one[2];
    tw = tile_w_for(len);
    total = len * tw + (len - 1) * 2;
    x = (128 - total) / 2 + i * (tw + 2);
#ifdef SG6
    { int ex, ey, ew, eh;
      ex = x >> 1; ey = y >> 2; ew = tw >> 1; eh = 8;
      rect_el(ex, ey - 1, ew, eh + 2, C_BG);
      rect_el(ex, ey, ew, eh, bord);
      rect_el(ex + 1, ey + 1, ew - 2, eh - 2, tile);
      if (i < filled) { one[0] = str[i]; one[1] = 0;
        draw_text_xy(ex + ew / 2 - 1, ey + 1, one, ink, 1); } }
#else
    box_log(x, y - 2, tw, TILE_H + 6, C_BG);
    box_log(x, y, tw, TILE_H, bord);
    box_log(x + 2, y + 2, tw - 4, TILE_H - 4, tile);
    if (i < filled) { one[0] = str[i]; one[1] = 0;
      draw_text_xy(x + tw / 2 - 4, y + 7, one, ink, 3); }
#endif
}
static void draw_tiles(int y, const char *str,
    int filled, int len, unsigned char tile,
    unsigned char bord, unsigned char ink)
{
    int i;
    box_log(0, y - 2, 128, TILE_H + 6, C_BG);
    for (i = 0; i < len; i++)
        draw_one_tile(y, str, filled, len, i, tile, bord, ink);
}
static void draw_line_cached(int idx, int row,
                             const char *s, unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 20; i++) {
            if (last_lines[idx][i] != s[i]) { same = 0; break; }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && s[i]; i++) last_lines[idx][i] = s[i];
    last_lines[idx][i] = 0;
    panel_line(row, s, c);
}
static void draw_picker(void)
{
    if (control_joystick_mode) {
        panel_line(10, "ABCDEFGHIJKLMN", C_TXT);
        panel_line(11, "OPQRSTUVWXYZ-=", C_TXT);
#ifdef SG6
        rect_el(4 + player_x * 4, (10 + player_y) * 4 + 3,
                3, 1, C_ACC);
#else
        rect(8 + player_x * 8, (10 + player_y) * 16 + 13,
             7, 2, C_ACC);
#endif
    } else {
        panel_line(10, "DIGITE PALAVRA", C_TXT);
        panel_line(11, "ENTER CONFIRMA", C_ACC);
    }
}
static void draw_history(void)
{
    char buf[36]; int i, start, row;
#ifdef SG6
    start = hist_n > 3 ? hist_n - 3 : 0;
    row = 7;
#else
    start = hist_n > 4 ? hist_n - 4 : 0;
    row = 6;
#endif
    for (i = start; i < hist_n; i++) {
        buf[0] = 0; scat(buf, hist[i]);
        pair(buf, " C=", hist_c[i]);
        pair(buf, " P=", hist_p[i]);
        panel_line(row, buf, C_TXT); row++;
    }
    for (; row < 10; row++) panel_line(row, "", C_TXT);
}
static void draw_hud(void)
{
    char buf[36]; int ka, kb;
    sync_score();
    ka = (int)score * 131 + attempts_no * 17 + time_left;
    kb = msg_id * 1000 + ans_len * 100 + game_state;
    if (lines_valid && ka == hud_key_a && kb == hud_key_b)
        return;
    hud_key_a = ka; hud_key_b = kb;
    buf[0] = 0; pair(buf, "PONTOS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0; pair(buf, "T", attempts_no);
    pair(buf, "/", quota_no);
    pair(buf, " FALTA ", time_left);
    draw_line_cached(1, 1, buf, C_ACC);
    draw_line_cached(2, 2, msg_buf, C_ACC);
    lines_valid = 1;
}
static void draw_guess(void)
{
    char buf[12]; int i;
    for (i = 0; i < word_len; i++)
        buf[i] = i < ans_len ? ans_word[i] : '-';
    buf[word_len] = 0;
    draw_tiles(50, buf, word_len, word_len,
               COL_TILE_A, COL_BORD_A, COL_INK_A);
}
static void draw_feedback(void)
{
    char buf[36];
    buf[0] = 0;
    if (attempts_no > 0) {
        pair(buf, "CERTA ", hits_no);
        pair(buf, " PERTO ", dealer_n);
    } else scat(buf, "ADIVINHE A PALAVRA");
#ifdef SG6
    panel_line(6, buf, C_TXT);
#else
    panel_line(5, buf, C_TXT);
#endif
}
static void draw_field_full(void)
{
    clear_screen(); lines_valid = 0;
    draw_hud(); draw_guess(); draw_feedback();
    draw_history(); draw_picker();
}
static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0; pair(buf, "A TAMANHO ", word_len);
    panel_line(8, buf, C_ACC);
    buf[0] = 0; pair(buf, "Z TENTATIVAS ", quota_no);
    panel_line(9, buf, C_TXT);
    panel_line(10, dica_opt ? "2 DICA SIM" : "2 DICA NAO",
               C_ACC);
    panel_line(11, "M JOGA H AJUDA", C_TXT);
}
static void draw_title(void)
{
    phase_no = 0; clear_screen();
    panel_line(0, "WORD", C_ACC);
    draw_tiles(20, "WORD", 4, 4,
               COL_TILE_A, COL_BORD_A, COL_INK_A);
    panel_line(4, "MASTERMIND", C_TXT);
    panel_line(5, "PREPARADO POR", C_TXT);
    panel_line(6, "MARCELO COELHO", C_TXT);
    panel_line(7, "SILVA", C_TXT);
    lines_valid = 0; draw_title_status();
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "PALAVRA SECRETA","CERTAS NO LUGAR",
        "PERTO FORA DELE","NAO DIZ QUAIS",
        "ENTER CONFIRMA","APAGA ULTIMA",
        "ESPACO LIMPA","/ DICA -1 TENT"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, ": PAUSA", C_TXT);
    panel_line(11, "M TITULO", C_ACC);
}
static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, end_reason == 1 ? "ACERTOU" : "FIM DE JOGO",
               C_ACC);
    draw_tiles(20, cur_word, word_len, word_len,
               COL_TILE_B, COL_BORD_B, COL_INK_B);
    buf[0] = 0; pair(buf, "T", attempts_no);
    panel_line(4, buf, C_TXT);
    buf[0] = 0; pair(buf, "PONTOS ", (int)score);
    panel_line(5, buf, C_ACC);
    buf[0] = 0; pair(buf, "RECORDE ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "VITORIAS ", wins_no);
    pair(buf, "/", games);
    panel_line(7, buf, C_TXT);
    panel_line(8, "PREPARADO POR", C_TXT);
    panel_line(9, "MARCELO COELHO", C_TXT);
    panel_line(10, "SILVA", C_TXT);
    panel_line(11, "M DE NOVO T TITULO", C_ACC);
}
static int same_word(const char *a, const char *b)
{
    int i;
    for (i = 0; a[i] || b[i]; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}
static const char *const *dict_for(int len)
{
    if (len == 4) return dict4;
    if (len == 5) return dict5;
    return dict6;
}
static int in_dict(const char *w)
{
    const char *const *d = dict_for(word_len); int i;
    for (i = 0; i < 24; i++)
        if (same_word(w, d[i])) return 1;
    return 0;
}
static int already_tried(const char *w)
{
    int i;
    for (i = 0; i < hist_n; i++)
        if (same_word(w, hist[i])) return 1;
    return 0;
}
static void clear_answer(void)
{ ans_len = 0; ans_word[0] = 0; sel_len = 0; }
static void game_over(int won)
{
    end_reason = won ? 1 : 2;
    games++; deaths = won ? deaths : deaths + 1;
    if (won) wins_no++;
    sync_score(); game_state = 5; phase_no = 1;
    lines_valid = 0; draw_game_over();
}
static void reject_guess(int code, const char *msg)
{
    result_no = code; errors_no++;
    set_msg(msg); clear_answer();
    sfx_bad(); draw_hud(); draw_guess();
}
static void submit_guess(void)
{
    int i, j, certas, perto;
    int used_s[6], used_g[6];
    if (ans_len != word_len) {
        reject_guess(2, "PALAVRA CURTA"); return;
    }
    if (!in_dict(ans_word)) {
        reject_guess(4, "NAO ESTA NA LISTA"); return;
    }
    if (already_tried(ans_word)) {
        reject_guess(3, "JA TENTOU ESSA"); return;
    }
    certas = 0; perto = 0;
    for (i = 0; i < word_len; i++) {
        used_s[i] = 0; used_g[i] = 0;
        if (ans_word[i] == cur_word[i]) {
            certas++; used_s[i] = 1; used_g[i] = 1;
        }
    }
    for (i = 0; i < word_len; i++) {
        if (used_g[i]) continue;
        for (j = 0; j < word_len; j++) {
            if (used_s[j]) continue;
            if (ans_word[i] == cur_word[j]) {
                perto++; used_s[j] = 1; break;
            }
        }
    }
    scopy(hist[hist_n], ans_word);
    hist_c[hist_n] = certas;
    hist_p[hist_n] = perto;
    hist_n++; attempts_no++;
    scopy(scr_word, ans_word);
    hits_no = certas; dealer_n = perto;
    clear_answer();
    if (certas == word_len) {
        bet_no = (quota_no - attempts_no + 1) * 10
               + word_len * 5;
        score += (unsigned int)bet_no;
        result_no = 1; set_msg("ACERTOU");
        sfx_fanfare(); sync_score();
        game_over(1); return;
    }
    result_no = 7; bet_no = 0;
    if (attempts_no >= quota_no) {
        set_msg("SEM TENTATIVAS");
        sfx_boom(); sync_score();
        game_over(0); return;
    }
    set_msg(certas > 0 ? "TEM LETRA CERTA" : "SIGA TENTANDO");
    sfx_ok(); sync_score();
    draw_hud(); draw_guess(); draw_feedback();
    draw_history(); draw_picker();
}
static void insert_letter(char ch)
{
    if (ans_len >= word_len) {
        result_no = 6; set_msg("PALAVRA CHEIA");
        sfx_bad(); draw_hud(); return;
    }
    ans_word[ans_len++] = ch;
    ans_word[ans_len] = 0; sel_len = ans_len;
    result_no = 0; sfx_flag();
    draw_guess();
}
static void erase_letter(void)
{
    if (ans_len > 0) {
        ans_len--; ans_word[ans_len] = 0;
        sel_len = ans_len; draw_guess();
    }
}
static void use_hint(void)
{
    char buf[20]; int pos;
    if (!dica_opt) {
        result_no = 8; set_msg("DICA DESLIGADA");
        sfx_bad(); draw_hud(); return;
    }
    if (hint_used) {
        result_no = 8; set_msg("DICA JA USADA");
        sfx_bad(); draw_hud(); return;
    }
    if (attempts_no + 1 >= quota_no) {
        result_no = 8; set_msg("SEM MARGEM P DICA");
        sfx_bad(); draw_hud(); return;
    }
    hint_used = 1; attempts_no++;
    pos = rng_next(word_len);
    buf[0] = 0; pair(buf, "LETRA ", pos + 1);
    scat(buf, " = ");
    buf[slen(buf) + 1] = 0;
    buf[slen(buf)] = cur_word[pos];
    set_msg(buf); result_no = 9; sfx_flag();
    sync_score(); draw_hud(); draw_feedback();
    draw_history();
}
static void key_action(int ch)
{
    if (ch >= 'A' && ch <= 'Z') insert_letter((char)ch);
    else if (ch == '[') submit_guess();
    else if (ch == ']') erase_letter();
    else if (ch == '\\') { clear_answer(); draw_guess(); }
    else if (ch == '/') use_hint();
}
static void joy_fire_action(void)
{
    int idx = player_y * 14 + player_x;
    if (idx < 26) insert_letter((char)('A' + idx));
    else if (idx == 26) erase_letter();
    else submit_guess();
    draw_picker();
}
static void play_frame(int input)
{
    int edge = input & ~prev_input;
    prev_input = input;
    if (!control_joystick_mode) return;
    if (edge & MOVE_LEFT) {
        player_x = player_x > 0 ? player_x - 1 : 13;
        draw_picker();
    }
    if (edge & MOVE_RIGHT) {
        player_x = player_x < 13 ? player_x + 1 : 0;
        draw_picker();
    }
    if (edge & MOVE_UP) {
        player_y = player_y > 0 ? 0 : 1;
        draw_picker();
    }
    if (edge & MOVE_DOWN) {
        player_y = player_y < 1 ? 1 : 0;
        draw_picker();
    }
    if (edge & MOVE_FIRE) joy_fire_action();
    sync_score();
}
static void setup_game(void)
{
    const char *const *d;
    level_no++;
    word_len = 4 + tam_opt;
    quota_no = 8 + tent_opt * 2;
    d = dict_for(word_len);
    scopy(cur_word, d[rng_next(24)]);
    scopy(scr_word, cur_word);
    scopy(grid_cells, cur_word);
    attempts_no = 0; hist_n = 0; errors_no = 0; hint_used = 0;
    hits_no = 0; dealer_n = 0; bet_no = 0;
    result_no = 0; end_reason = 0;
    player_x = 0; player_y = 0;
    clear_answer(); prev_input = 31;
    game_state = 2;
    set_msg("ADIVINHE A PALAVRA");
    sync_score(); draw_field_full();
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
    round_no = 11801; games = 0; wins_no = 0;
    hi_score = 0; score = 0; frame_no = 0; msg_id = 0;
    tam_opt = 1; tent_opt = 1; dica_opt = 1;
    skill_mode = 1; players_mode = 1; speed_opt = 1;
    word_len = 5; quota_no = 10; min_len = 5;
    level_no = 0; lives = 10; time_left = 10;
    player_x = 0; player_y = 0; cell_x = 0; cell_y = 0;
    hits_no = 0; dealer_n = 0; phase_no = 0;
    errors_no = 0; deaths = 0; end_reason = 0;
    bet_no = 0; result_no = 0; insurance_no = 0;
    doubled_no = 0; player_n = 5; deck_pos = 0;
    space_edge = 0; prev_input = 0;
    attempts_no = 0; hint_used = 0; picker_no = 0;
    grid_n = 5; sel_len = 0; ans_len = 0;
    rng_state = 11807;
    for (i = 0; i < 8; i++) {
        player_cards[i] = i; dealer_cards[i] = i + 13;
    }
    scopy(cur_word, "LIVRO"); scopy(scr_word, "LIVRO");
    ans_word[0] = 0; scopy(grid_cells, "LIVRO");
    scopy(msg_buf, "ADIVINHE A PALAVRA");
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
    ticks = 0; next_frame = 0; input_reset();
    __asm__("\tei\n");
    sync_score(); lines_valid = 0; draw_title();
    for (;;) {
        int input;
        poll_input(); input = read_input(); frame_no++;
        if (game_state == 0) {
            rng_state++;
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                tam_opt++; if (tam_opt > 2) tam_opt = 0;
                skill_mode = tam_opt;
                word_len = 4 + tam_opt; draw_title_status();
            } else if (ev_char == 'Z') {
                tent_opt++; if (tent_opt > 2) tent_opt = 0;
                players_mode = tent_opt;
                quota_no = 8 + tent_opt * 2;
                draw_title_status();
            } else if (ev_char == '2') {
                dica_opt = dica_opt ? 0 : 1;
                speed_opt = dica_opt; draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0; setup_game();
            } else if (ev_char == '9' || ev_char == 'Y'
                       || ev_char == '1' || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1; setup_game();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                lines_valid = 0; draw_title();
                game_state = 0;
            }
        } else if (game_state == 5) {
            if (ev_char == 'T') {
                lines_valid = 0; draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == ':') {
                game_state = 2; draw_field_full();
            } else if (ev_char == 'T') {
                lines_valid = 0; draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == ':' && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, ": VOLTA T TITULO", C_TXT);
            } else {
                if (!control_joystick_mode)
                    key_action(ev_char);
                play_frame(input);
            }
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
