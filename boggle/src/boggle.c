/*
 * BOGGLE (caca-palavras de dados) ZX81
 * -> CCE MC-1000
 * Edicao ZX81 confirmada em listas publicas:
 * "Boggle for ZX81", type-in na revista
 * Big K n. 5, de agosto de 1984; e entrada
 * "Boggle" ZX81 16K (editora nao registrada)
 * na Sinclair Library (zx-spectrum-archive).
 * Slug boggle conferido com grep -i contra o
 * CATALOGO-ZX81.md e o repo/: ausente dos dois.
 * Recriacao original a partir das descricoes
 * publicas do jogo de dados de letras, sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: grade 4x4 (opcao
 * 5x5), palavras em pt-BR sem acentos
 * validadas contra lista embutida de cerca
 * de 190 palavras (palavra fora da lista nao
 * vale, mesmo existindo em portugues), grade
 * gerada com palavras da lista plantadas por
 * caminhos de vizinhos para sempre haver o
 * que achar, tempo de rodada 30/60/120 s,
 * minimo de 3 ou 4 letras, pontos classicos
 * do Boggle (3-4 letras 1, 5 vale 2, 6 vale
 * 3, 7 vale 5, 8 ou mais vale 11), um
 * jogador contra o relogio. Textos pt-BR.
 * Opcoes no titulo: A tempo 30/60/120,
 * Z grade 4X4/5X5, 2 minimo 3/4 letras.
 * Teclado digita a palavra, ENTER confirma,
 * ] apaga, espaco limpa, : pausa; o caminho
 * na grade e conferido pelo programa.
 * Joystick 1 move o cursor na grade, fogo
 * seleciona celula vizinha, fogo na ultima
 * celula confirma, fogo em celula ja
 * selecionada desfaz ate ela (Q e o baixo
 * do joystick 1). Nao misture os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 117, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental
 * (so celulas e linhas que mudam sao
 * redesenhadas).
 * CG6 $98, RG6 -DMONO $9E (letras pretas
 * sobre fundo branco), SG6 -DSG6 $60
 * (A/S global, grade e painel em blocos,
 * EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos.
 */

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

/* ---------------- o jogo: BOGGLE ----------------
 * Grade de dados de letras; forme palavras
 * ligando celulas vizinhas (inclusive na
 * diagonal) sem reusar celula, antes do
 * tempo acabar. Lista, valores e ritmo sao
 * adaptacao declarada. */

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
#define SCR_Y 32
#define MAX_FOUND 32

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

static const char *const tempo_tab[3] = {
    "30S", "60S", "120S"
};
static const int tempo_secs[3] = {30, 60, 120};

/* lista embutida (adaptacao declarada):
 * palavras pt-BR sem acentos, 3 a 8 letras */
static const char *const dict[] = {
    "SOL", "MAR", "LUA", "RIO", "PAO", "MAE",
    "PAI", "CEU", "FLOR", "CASA", "BOLA", "GATO",
    "PATO", "MESA", "FOGO", "VELA", "RODA", "PELE",
    "DADO", "SAPO", "BOLO", "FACA", "MAPA", "NAVE",
    "AGUA", "TERRA", "VENTO", "CHUVA", "NEVE", "GELO",
    "PEDRA", "AREIA", "MATA", "LAGO", "ILHA", "PORTO",
    "FAROL", "TORRE", "PONTE", "LIVRO", "PEIXE", "ZEBRA",
    "PRAIA", "CAMPO", "PORTA", "BANCO", "CARRO", "FESTA",
    "GALHO", "HOTEL", "LIMAO", "NAVIO", "PIANO", "TIGRE",
    "VIOLA", "JANELA", "ESCOLA", "JARDIM", "QUEIJO", "SAPATO",
    "BANANA", "IGREJA", "ORELHA", "QUADRO", "VIAGEM", "XADREZ",
    "AMIGOS", "BONECA", "CANETA", "ESPADA", "CIDADE", "CAMINHO",
    "MONTANHA", "ESTRELA", "ARVORE", "FOLHA", "FRUTA", "UVA",
    "PERA", "MACA", "MELAO", "ARROZ", "FEIJAO", "CARNE",
    "LEITE", "CAFE", "SUCO", "DOCE", "SAL", "OVO",
    "MEL", "MAO", "OLHO", "BOCA", "NARIZ", "CABELO",
    "BRACO", "PERNA", "DEDO", "CORPO", "ALMA", "VIDA",
    "AMOR", "PAZ", "LUZ", "COR", "SOM", "VOZ",
    "DIA", "NOITE", "MANHA", "TARDE", "ANO", "MES",
    "HORA", "TEMPO", "MUNDO", "POVO", "REI", "RAINHA",
    "PRINCIPE", "MENINO", "MENINA", "HOMEM", "MULHER", "AMIGO",
    "CAVALO", "VACA", "PORCO", "GALINHA", "COELHO", "RATO",
    "LOBO", "URSO", "LEAO", "MACACO", "COBRA", "AVE",
    "ASA", "NINHO", "OVOS", "PENA", "BARCO", "TREM",
    "AVIAO", "MOTO", "RUA", "PRACA", "LOJA", "MERCADO",
    "FEIRA", "PARQUE", "CINEMA", "TEATRO", "MUSICA", "DANCA",
    "JOGO", "REDE", "GOL", "TIME", "ONDA", "ESPUMA",
    "CONCHA", "OURO", "PRATA", "FERRO", "VIDRO", "PAPEL",
    "LAPIS", "CARTA", "CONTA", "PRECO", "MOEDA", "CHAVE",
    "PAREDE", "TETO", "CHAO", "QUARTO", "SALA", "COZINHA",
    "BANHO", "CAMA", "CADEIRA", "SOFA", "ARMARIO", "ESPELHO",
    "RELOGIO", "LAMPADA", "FOGAO", "FORNO"
};
#define DICT_N (sizeof(dict) / sizeof(dict[0]))

static int tempo_opt, grade_opt, minimo_opt;
static int prev_input;
static int timer_frames, grid_dirty;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[6][20];
static int lines_valid;
static int hud_key_a, hud_key_b;
static int sel_path[16];
static char found_words[MAX_FOUND][9];
static char vis_cells[25];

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
    time_left = (timer_frames + 29) / 30;
    if (time_left < 0) time_left = 0;
    target_x = time_left;
    target_y = grid_n;
    cell_x = player_x;
    cell_y = player_y;
    picker_no = player_y * grid_n + player_x;
    phase_no = (game_state == 5) ? 1 : 0;
    round_no = 11700 + level_no;
    wins_no = hits_no;
    dealer_n = hits_no;
    player_n = grid_n;
    attempts_no = sel_len;
    quota_no = min_len;
    lives = time_left;
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

/* fichas do titulo/fim (como no conjunto) */
static int tile_w_for(int len)
{
    if (len <= 4) return 24;
    if (len == 5) return 22;
    return 19;
}

static void draw_one_tile(int y, const char *str,
                          int filled, int len, int i,
                          unsigned char tile,
                          unsigned char bord,
                          unsigned char ink)
{
    int tw, total, x;
    char one[2];
    tw = tile_w_for(len);
    total = len * tw + (len - 1) * 2;
    x = (128 - total) / 2 + i * (tw + 2);
#ifdef SG6
    {
        int ex, ey, ew, eh;
        ex = x >> 1;
        ey = y >> 2;
        ew = tw >> 1;
        eh = 8;
        rect_el(ex, ey - 1, ew, eh + 2, C_BG);
        rect_el(ex, ey, ew, eh, bord);
        rect_el(ex + 1, ey + 1, ew - 2, eh - 2,
                tile);
        if (i < filled) {
            one[0] = str[i];
            one[1] = 0;
            draw_text_xy(ex + ew / 2 - 1, ey + 1,
                         one, ink, 1);
        }
    }
#else
    box_log(x, y - 2, tw, TILE_H + 6, C_BG);
    box_log(x, y, tw, TILE_H, bord);
    box_log(x + 2, y + 2, tw - 4, TILE_H - 4, tile);
    if (i < filled) {
        one[0] = str[i];
        one[1] = 0;
        draw_text_xy(x + tw / 2 - 4, y + 7,
                     one, ink, 3);
    }
#endif
}

static void draw_tiles(int y, const char *str,
                       int filled, int len,
                       unsigned char tile,
                       unsigned char bord,
                       unsigned char ink)
{
    int i;
    box_log(0, y - 2, 128, TILE_H + 6, C_BG);
    for (i = 0; i < len; i++)
        draw_one_tile(y, str, filled, len, i,
                      tile, bord, ink);
}

/* ---------------- grade de dados ---------------- */

static int cell_selected(int idx)
{
    int i;
    for (i = 0; i < sel_len; i++)
        if (sel_path[i] == idx) return 1;
    return 0;
}

static void draw_cell(int idx)
{
    int col, row, sel, cur;
    char one[2];
    col = idx % grid_n;
    row = idx / grid_n;
    sel = cell_selected(idx);
    cur = 0;
    if (control_joystick_mode
        && col == player_x && row == player_y)
        cur = 1;
    one[0] = grid_cells[idx];
    one[1] = 0;
#ifdef SG6
    {
        int ew, eh, ex, ey;
        ew = (grid_n == 4) ? 13 : 10;
        eh = (grid_n == 4) ? 7 : 5;
        ex = (64 - grid_n * ew) / 2 + col * ew;
        ey = 8 + row * eh;
        rect_el(ex, ey, ew, eh,
                cur ? COL_CURSOR
                    : (sel ? COL_BORD_B : COL_BORD_A));
        rect_el(ex + 1, ey + 1, ew - 2, eh - 2,
                sel ? COL_TILE_B : COL_TILE_A);
        /* letra de bloco 3x3 com margem: a cor
         * SG6 e por bloco 2x3 e a letra cheia
         * grudava na borda da celula */
        mini_text(ex + ew / 2 - 1,
                  ey + (grid_n == 4 ? 2 : 1),
                  one,
                  sel ? COL_INK_B : COL_INK_A);
    }
#else
    {
        int cw, ch, x, y;
        cw = (grid_n == 4) ? 26 : 20;
        ch = (grid_n == 4) ? 24 : 19;
        x = (128 - grid_n * cw) / 2 + col * cw;
        y = 34 + row * ch;
        box_log(x, y, cw, ch,
                cur ? COL_CURSOR
                    : (sel ? COL_BORD_B : COL_BORD_A));
        box_log(x + 2, y + 2, cw - 4, ch - 4,
                sel ? COL_TILE_B : COL_TILE_A);
        draw_text_xy(x + cw / 2 - 4,
                     y + (ch - 15) / 2,
                     one,
                     sel ? COL_INK_B : COL_INK_A, 3);
    }
#endif
}

static void draw_grid(void)
{
    int i, n;
    n = grid_n * grid_n;
    for (i = 0; i < n; i++)
        draw_cell(i);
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

static void draw_hud(void)
{
    char buf[36];
    int ka, kb, i, sum;
    sync_score();
    sum = 0;
    for (i = 0; i < ans_len; i++)
        sum += ans_word[i];
    ka = (int)score * 131 + hits_no * 17
         + time_left;
    kb = msg_id * 1000 + ans_len * 100 + sum
         + game_state;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TEMPO ", time_left);
    pair(buf, " ACH ", hits_no);
    draw_line_cached(1, 1, buf, C_ACC);
    buf[0] = 0;
    if (ans_len > 0) {
        scat(buf, ">");
        scat(buf, ans_word);
        scat(buf, "<");
    } else if (control_joystick_mode)
        scat(buf, "FOGO SELECIONA");
    else
        scat(buf, "DIGITE A PALAVRA");
    draw_line_cached(2, 9, buf, C_TXT);
    draw_line_cached(3, 10, msg_buf, C_ACC);
    buf[0] = 0;
    if (hits_no > 0 && hits_no <= MAX_FOUND) {
        scat(buf, "ULTIMA ");
        scat(buf, found_words[hits_no - 1]);
    } else {
        pair(buf, "MINIMO ", min_len);
        scat(buf, " LETRAS");
    }
    draw_line_cached(4, 11, buf, C_TXT);
    lines_valid = 1;
}

static void refresh(void)
{
    if (grid_dirty) {
        draw_grid();
        grid_dirty = 0;
    }
    draw_hud();
}

static void draw_field_full(void)
{
    clear_screen();
    grid_dirty = 1;
    lines_valid = 0;
    refresh();
}

static void draw_title_status(void);
static void draw_title(void)
{
    phase_no = 0;
    clear_screen();
    panel_line(0, "BOGGLE", C_ACC);
    panel_line(1, "CACA PALAVRAS", C_TXT);
    draw_tiles(SCR_Y, "BOGGLE", 6, 6, COL_TILE_A,
               COL_BORD_A, COL_INK_A);
    panel_line(4, "FORME PALAVRAS", C_TXT);
    panel_line(5, "M JOGA H AJUDA", C_ACC);
    panel_line(6, "PREPARADO POR", C_TXT);
    panel_line(7, "MARCELO COELHO", C_TXT);
    panel_line(8, "SILVA", C_TXT);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A TEMPO ");
    scat(buf, tempo_tab[tempo_opt]);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    scat(buf, "Z GRADE ");
    scat(buf, grade_opt ? "5X5" : "4X4");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 MINIMO ", min_len);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "LIGUE VIZINHAS",
        "VALE DIAGONAL",
        "SEM REUSAR CASA",
        "ENTER CONFIRMA",
        "APAGA ULTIMA",
        "ESPACO LIMPA",
        "JOY FOGO MARCA",
        "FOGO ULTIMA VALE"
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
    int len;
    clear_screen();
    panel_line(0, "FIM DE JOGO", C_ACC);
    len = slen(scr_word);
    if (len >= 3)
        draw_tiles(SCR_Y, scr_word, len, len,
                   COL_TILE_A, COL_BORD_A, COL_INK_A);
    else
        draw_tiles(SCR_Y, "BOGGLE", 6, 6,
                   COL_TILE_A, COL_BORD_A, COL_INK_A);
    buf[0] = 0;
    pair(buf, "ACHADAS ", hits_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(7, buf, C_TXT);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "M TITULO", C_ACC);
}

/* ---------------- regras ---------------- */

static int same_word(const char *a, const char *b)
{
    int i;
    for (i = 0; a[i] || b[i]; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

static int in_dict(const char *w)
{
    unsigned int i;
    for (i = 0; i < DICT_N; i++)
        if (same_word(w, dict[i])) return 1;
    return 0;
}

static int already_found(const char *w)
{
    int i, n;
    n = hits_no;
    if (n > MAX_FOUND) n = MAX_FOUND;
    for (i = 0; i < n; i++)
        if (same_word(w, found_words[i]))
            return 1;
    return 0;
}

static int dfs_path(int pos, int idx, int len)
{
    int r, c, dr, dc, nr, nc, npos;
    if (idx >= len) return 1;
    r = pos / grid_n;
    c = pos % grid_n;
    for (dr = -1; dr <= 1; dr++) {
        for (dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            nr = r + dr;
            nc = c + dc;
            if (nr < 0 || nr >= grid_n) continue;
            if (nc < 0 || nc >= grid_n) continue;
            npos = nr * grid_n + nc;
            if (vis_cells[npos]) continue;
            if (grid_cells[npos] != ans_word[idx])
                continue;
            vis_cells[npos] = 1;
            if (dfs_path(npos, idx + 1, len))
                return 1;
            vis_cells[npos] = 0;
        }
    }
    return 0;
}

static int has_path(void)
{
    int i, n;
    n = grid_n * grid_n;
    for (i = 0; i < n; i++) {
        if (grid_cells[i] != ans_word[0])
            continue;
        {
            int j;
            for (j = 0; j < 25; j++)
                vis_cells[j] = 0;
        }
        vis_cells[i] = 1;
        if (dfs_path(i, 1, ans_len)) return 1;
    }
    return 0;
}

static int points_for(int len)
{
    if (len <= 4) return 1;
    if (len == 5) return 2;
    if (len == 6) return 3;
    if (len == 7) return 5;
    return 11;
}

/* planta uma palavra por caminho de vizinhos;
 * devolve 1 se conseguiu */
static int plant_word(const char *w)
{
    int len, tries, i, pos, r, c, dr, dc;
    int nr, nc, npos, ok, step;
    char used[25];
    int path[16];
    len = slen(w);
    for (tries = 0; tries < 40; tries++) {
        for (i = 0; i < 25; i++) used[i] = 0;
        pos = rng_next(grid_n * grid_n);
        path[0] = pos;
        used[pos] = 1;
        ok = 1;
        for (step = 1; step < len; step++) {
            r = pos / grid_n;
            c = pos % grid_n;
            ok = 0;
            for (i = 0; i < 12; i++) {
                dr = rng_next(3) - 1;
                dc = rng_next(3) - 1;
                if (dr == 0 && dc == 0) continue;
                nr = r + dr;
                nc = c + dc;
                if (nr < 0 || nr >= grid_n)
                    continue;
                if (nc < 0 || nc >= grid_n)
                    continue;
                npos = nr * grid_n + nc;
                if (used[npos]) continue;
                pos = npos;
                path[step] = pos;
                used[pos] = 1;
                ok = 1;
                break;
            }
            if (!ok) break;
        }
        if (!ok) continue;
        for (i = 0; i < len; i++)
            grid_cells[path[i]] = w[i];
        return 1;
    }
    return 0;
}

static void gen_grid(void)
{
    static const char fill[] =
        "AAAAAAAEEEEEEEEIIIIIIOOOOOOUUU"
        "BCDFGLMNPRSTVBCDFGLMNPRSTV"
        "AEIOU";
    int i, n, idx[3], k, len;
    const char *w;
    n = grid_n * grid_n;
    for (i = 0; i < n; i++)
        grid_cells[i] =
            fill[rng_next((int)sizeof(fill) - 1)];
    grid_cells[n] = 0;
    /* planta 3 palavras da lista; a ultima
     * plantada fica em cur_word e tem caminho
     * garantido na grade final */
    for (k = 0; k < 3; k++) {
        do {
            idx[k] = rng_next((int)DICT_N);
            w = dict[idx[k]];
            len = slen(w);
        } while (len < 4 || len > 6);
        plant_word(w);
        if (k == 2) {
            scopy(cur_word, w);
            word_len = len;
        }
    }
}

static void clear_answer(void)
{
    int i, old[16], n;
    n = sel_len;
    for (i = 0; i < n; i++)
        old[i] = sel_path[i];
    sel_len = 0;
    ans_len = 0;
    ans_word[0] = 0;
    for (i = 0; i < n; i++)
        draw_cell(old[i]);
}

static void reject_word(int code, const char *msg)
{
    result_no = code;
    errors_no++;
    deaths = errors_no;
    set_msg(msg);
    sfx_bad();
    clear_answer();
    lines_valid = 0;
    refresh();
}

static void submit_word(void)
{
    char buf[24];
    int pts;
    if (game_state != 2) return;
    ans_word[ans_len] = 0;
    if (ans_len < min_len) {
        reject_word(2, "CURTA");
        return;
    }
    if (already_found(ans_word)) {
        reject_word(3, "REPETIDA");
        return;
    }
    if (!in_dict(ans_word)) {
        reject_word(4, "NAO EXISTE");
        return;
    }
    if (!has_path()) {
        reject_word(5, "SEM CAMINHO");
        return;
    }
    pts = points_for(ans_len);
    bet_no = pts;
    if (hits_no < MAX_FOUND)
        scopy(found_words[hits_no], ans_word);
    if (ans_len > slen(scr_word))
        scopy(scr_word, ans_word);
    hits_no++;
    wins_no = hits_no;
    score += (unsigned int)pts;
    result_no = 1;
    buf[0] = 0;
    scat(buf, ans_word);
    pair(buf, " +", pts);
    set_msg(buf);
    sfx_fanfare();
    clear_answer();
    lines_valid = 0;
    refresh();
}

static void insert_letter(char ch)
{
    if (game_state != 2) return;
    if (ans_len >= 8) return;
    ans_word[ans_len] = ch;
    ans_len++;
    ans_word[ans_len] = 0;
    if (ans_len == 1)
        set_msg("ACHE PALAVRAS");
    sfx_flag();
    lines_valid = 0;
    refresh();
}

static void erase_letter(void)
{
    if (game_state != 2) return;
    if (ans_len <= 0) return;
    ans_len--;
    ans_word[ans_len] = 0;
    lines_valid = 0;
    refresh();
}

static void key_action(int ch)
{
    if (ch >= 'A' && ch <= 'Z')
        insert_letter((char)ch);
    else if (ch == ']')
        erase_letter();
    else if (ch == '[')
        submit_word();
    else if (ch == '\\') {
        clear_answer();
        set_msg("LIMPOU");
        lines_valid = 0;
        refresh();
    }
}

static int adjacent_cells(int a, int b)
{
    int ar, ac, br, bc, dr, dc;
    ar = a / grid_n;
    ac = a % grid_n;
    br = b / grid_n;
    bc = b % grid_n;
    dr = ar - br;
    if (dr < 0) dr = -dr;
    dc = ac - bc;
    if (dc < 0) dc = -dc;
    if (dr > 1 || dc > 1) return 0;
    if (dr == 0 && dc == 0) return 0;
    return 1;
}

static void joy_select(void)
{
    int idx, i, pos;
    idx = player_y * grid_n + player_x;
    if (sel_len > 0
        && idx == sel_path[sel_len - 1]) {
        submit_word();
        return;
    }
    pos = -1;
    for (i = 0; i < sel_len; i++)
        if (sel_path[i] == idx) pos = i;
    if (pos >= 0) {
        int old[16], n;
        n = sel_len;
        for (i = 0; i < n; i++)
            old[i] = sel_path[i];
        sel_len = pos;
        ans_len = pos;
        ans_word[ans_len] = 0;
        for (i = pos; i < n; i++)
            draw_cell(old[i]);
        set_msg("DESFEZ");
        result_no = 0;
        lines_valid = 0;
        refresh();
        return;
    }
    if (sel_len >= 8) return;
    if (sel_len > 0
        && !adjacent_cells(idx,
                           sel_path[sel_len - 1])) {
        result_no = 6;
        set_msg("NAO VIZINHA");
        sfx_bad();
        lines_valid = 0;
        refresh();
        return;
    }
    sel_path[sel_len] = idx;
    sel_len++;
    ans_word[ans_len] = grid_cells[idx];
    ans_len++;
    ans_word[ans_len] = 0;
    draw_cell(idx);
    sfx_flag();
    lines_valid = 0;
    refresh();
}

static void joy_move(int dx, int dy)
{
    int ox, oy;
    ox = player_x;
    oy = player_y;
    player_x += dx;
    player_y += dy;
    if (player_x < 0) player_x = 0;
    if (player_y < 0) player_y = 0;
    if (player_x >= grid_n) player_x = grid_n - 1;
    if (player_y >= grid_n) player_y = grid_n - 1;
    if (ox != player_x || oy != player_y) {
        draw_cell(oy * grid_n + ox);
        draw_cell(player_y * grid_n + player_x);
        sync_score();
    }
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    timer_frames = 0;
    sync_score();
    if (score > 0)
        sfx_fanfare();
    else
        sfx_boom();
    draw_game_over();
}

static void play_frame(int input)
{
    int edge;
    edge = input & ~prev_input;
    if (game_state == 2) {
        if (control_joystick_mode) {
            if (edge & MOVE_LEFT)
                joy_move(-1, 0);
            else if (edge & MOVE_RIGHT)
                joy_move(1, 0);
            else if (edge & MOVE_UP)
                joy_move(0, -1);
            else if (edge & MOVE_DOWN)
                joy_move(0, 1);
            else if (edge & MOVE_FIRE)
                joy_select();
        }
        if (game_state == 2) {
            timer_frames--;
            if (timer_frames <= 0) {
                game_over();
            } else {
                refresh();
            }
        }
    }
    prev_input = input;
}

static void setup_game(void)
{
    score = 0;
    level_no = 1;
    hits_no = 0;
    errors_no = 0;
    deaths = 0;
    end_reason = 0;
    result_no = 0;
    bet_no = 0;
    games++;
    grid_n = grade_opt ? 5 : 4;
    min_len = minimo_opt ? 4 : 3;
    player_x = 0;
    player_y = 0;
    sel_len = 0;
    ans_len = 0;
    ans_word[0] = 0;
    scr_word[0] = 0;
    gen_grid();
    timer_frames = tempo_secs[tempo_opt] * 30;
    prev_input = 31;
    game_state = 2;
    set_msg("ACHE PALAVRAS");
    draw_field_full();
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
    round_no = 11701;
    games = 0;
    hi_score = 0;
    score = 0;
    frame_no = 0;
    msg_id = 0;
    skill_mode = 1;
    players_mode = 0;
    speed_opt = 0;
    lives = 60;
    level_no = 1;
    tempo_opt = 1;
    grade_opt = 0;
    minimo_opt = 0;
    grid_n = 4;
    min_len = 3;
    sel_len = 0;
    player_x = 0;
    player_y = 0;
    cell_x = 0;
    cell_y = 0;
    hits_no = 0;
    quota_no = 3;
    phase_no = 0;
    errors_no = 0;
    deaths = 0;
    end_reason = 0;
    bet_no = 0;
    result_no = 0;
    insurance_no = 0;
    doubled_no = 0;
    player_n = 4;
    dealer_n = 0;
    deck_pos = 0;
    wins_no = 0;
    space_edge = 0;
    prev_input = 0;
    attempts_no = 0;
    hint_used = 0;
    picker_no = 0;
    timer_frames = 60 * 30;
    rng_state = 23456;
    for (i = 0; i < 8; i++) {
        player_cards[i] = i;
        dealer_cards[i] = i + 13;
    }
    scopy(cur_word, "CASA");
    scr_word[0] = 0;
    ans_word[0] = 0;
    word_len = 4;
    ans_len = 0;
    scopy(grid_cells, "BOGGLECASAFLORMA");
    scopy(msg_buf, "ACHE PALAVRAS");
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
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            rng_state++;
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                tempo_opt++;
                if (tempo_opt > 2) tempo_opt = 0;
                skill_mode = tempo_opt;
                draw_title_status();
            } else if (ev_char == 'Z') {
                grade_opt = grade_opt ? 0 : 1;
                players_mode = grade_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                minimo_opt = minimo_opt ? 0 : 1;
                speed_opt = minimo_opt;
                min_len = minimo_opt ? 4 : 3;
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
            if (ev_char == ':') {
                game_state = 2;
                draw_field_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == ':'
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, ": VOLTA", C_TXT);
            } else {
                if (!control_joystick_mode)
                    key_action(ev_char);
                play_frame(input);
            }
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
