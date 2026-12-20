/*
 * 3 CARD BRAG ZX81 -> CCE MC-1000
 * Troca declarada: Spades nao se confirmou
 * como edicao ZX81 nas buscas publicas
 * (NVG/WOS, zx81stuff, Sinclair Library,
 * Timex/Sinclair Computers, Spectrum
 * Computing). Substituto confirmado:
 * 3 Card Brag, da Newline, anunciado na
 * Sinclair User n. 3 (jun/1982) e resenhado
 * na n. 5 (ago/1982, "3 Card Brag & Craps
 * from Newline Software"); consta no indice
 * MIA do zx81stuff. Slug 3-card-brag ausente
 * no CATALOGO-ZX81.md, no repo e nas pastas
 * da sequencia 122 (uno, euchre, canasta).
 * Recriacao original das regras publicas do
 * brag de 3 cartas, sem ROM, codigo ou arte
 * copiados. Voce contra 3 rivais CPU, 3
 * cartas cada, ante 10, 500 fichas cada.
 * Ranking: prial (trinca; 3-3-3 e a maior),
 * sequencia de naipe, sequencia (A-2-3 e a
 * maior), flush, par, carta alta. Acoes:
 * cobrir, subir (+10, teto 80), desistir e
 * ver (so com 2 ativos: paga o dobro da
 * aposta e mostra; empate favorece quem foi
 * visto). Adaptacoes declaradas: sem blind
 * (cego), sem all-in (quem nao cobre
 * desiste), sem potes laterais, rivais com
 * limiares simples. Naipes E C O P, X = 10.
 * Titulo: A rival, Z velocidade, 2 som,
 * H ajuda, M/ENTER teclado, fogo joystick
 * 1 (Q = baixo do joystick; nao misture).
 * Jogo: O/P escolhe a acao, M confirma;
 * joystick esq/dir e cima/baixo escolhem,
 * fogo confirma, esq+dir pausa; : pausa.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 122, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito a cada varredura, desenho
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
#define C_BG      0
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
    ld      (hl), 0x00  /* feltro verde CG6 */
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

/* som sem bloquear: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga
 */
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

/* ---------------- o jogo: 3 card brag ---------------- */
#if defined(SG6)
#define C_SEL 2
#elif defined(MONO)
#define C_SEL 0
#else
#define C_SEL 2
#endif

int game_state;   /* 0 titulo 1 ajuda 2 apostas
                     4 fim da mao
                     5 fim da partida 6 pausa */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int level_no, start_opt, speed_opt, sound_opt;
int cycle_no, correct_no, hits_no, errors_no;
int attempts_no, result_no, end_reason;
int phase_no, time_left, quota_no, skill_mode;
int player_x, player_y, cell_x, cell_y;
int target_x, target_y, wins_no, deaths;
int hand_card[4][3];  /* id 0..51 */
int hand_score[4];
int hand_cat[4];      /* 0 alta 1 par 2 flush
                         3 sequencia 4 seq.naipe
                         5 prial */
int chips_no[4];
int bet_no[4];        /* apostado nesta mao */
int active_no[4];     /* 1 na mao, 0 fora */
int pot_no, current_bet, current_player;
int cursor_pos;       /* 0 cobrir 1 subir
                         2 desistir 3 ver */
int winner_no, pot_won, deck_unique, hand_no;
int illegal_no, showdown_no, raise_no;
int call_no, drop_no, ai_timer, acted_no;
int last_raiser, revealed_no, prev_state;

static int prev_input;
static unsigned int rng_state;
static char msg_buf[24];

static const char suit_ch[5] = "ECOP";
static const char rank_ch[14] = "23456789XJQKA";
static const char *const act_name[4] = {
    "COBRIR", "SUBIR", "DESISTIR", "VER" };
static const char *const cat_name[6] = {
    "CARTA ALTA", "PAR", "FLUSH",
    "SEQUENCIA", "SEQ NAIPE", "PRIAL" };
static const char *const pname[4] = {
    "VOCE", "R1", "R2", "R3" };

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
static void beep(int kind)
{
    if (sound_opt) sfx(kind);
}
static int active_count(void)
{
    int p, n;
    n = 0;
    for (p = 0; p < 4; p++)
        if (active_no[p]) n++;
    return n;
}
static void sync_score(void)
{
    phase_no = (game_state == 5) ? 2
             : (game_state >= 2) ? 1 : 0;
    round_no = 12200 + hand_no;
    quota_no = pot_no;
    time_left = ai_timer;
    skill_mode = start_opt;
    player_x = current_player;
    player_y = current_bet;
    cell_x = cursor_pos;
    cell_y = winner_no;
    target_x = pot_no;
    target_y = hand_cat[0];
    level_no = current_bet / 10;
    cycle_no = active_count();
    correct_no = wins_no;
    errors_no = deaths;
    score = (unsigned int)chips_no[0];
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
static void big_text(int y, const char *s,
                     unsigned char c)
{
#ifdef SG6
    int x, r, col;
    unsigned int g;
    x = (64 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 3)) & 7)
                    & (4 >> col))
                    rect_el(x + col * 2, y + r * 2,
                            2, 2, c);
        x += 8;
    }
#else
    int x;
    x = (128 - slen(s) * 12) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, c, 3);
#endif
}
static void erase_row(int row)
{
#ifdef SG6
    rect_el(0, row * 4, 64, 3, C_BG);
#else
    rect(0, row * 16, 128, 16, C_BG);
#endif
}
static void draw_left(int row, int col,
                      const char *s, unsigned char c)
{
#ifdef SG6
    mini_text(col * 4, row * 4, s, c);
#else
    draw_text_xy(col * 8, row * 16 + 2, s, c, 2);
#endif
}
static void underline_sel(int row, int col, int w)
{
#ifdef SG6
    rect_el(col * 4, row * 4 + 3, w * 4, 1, C_SEL);
#else
    rect(col * 8, row * 16 + 13, w * 8, 2, C_SEL);
#endif
}

static int card_suit(int card) { return card / 13; }
static int card_rank(int card) { return card % 13; }

/* avalia a mao de 3 cartas do jogador p:
 * preenche hand_cat e hand_score.
 * Sem soma de comparacoes booleanas. */
static void eval_hand(int p)
{
    int v[3], s[3], i, j, tmp;
    int flush, run, cat, tie;
    for (i = 0; i < 3; i++) {
        v[i] = card_rank(hand_card[p][i]) + 2;
        s[i] = card_suit(hand_card[p][i]);
    }
    for (i = 0; i < 2; i++)
        for (j = i + 1; j < 3; j++)
            if (v[j] > v[i]) {
                tmp = v[i]; v[i] = v[j]; v[j] = tmp;
            }
    flush = 0;
    if (s[0] == s[1] && s[1] == s[2]) flush = 1;
    run = 0;
    if (v[0] == 14 && v[1] == 3 && v[2] == 2)
        run = 15;                 /* A-2-3 maior */
    else if (v[0] - v[1] == 1 && v[1] - v[2] == 1)
        run = v[0];
    if (v[0] == v[1] && v[1] == v[2]) {
        cat = 5;
        tie = v[0];
        if (v[0] == 3) tie = 15;  /* 3-3-3 maior */
    } else if (run && flush) {
        cat = 4; tie = run;
    } else if (run) {
        cat = 3; tie = run;
    } else if (flush) {
        cat = 2;
        tie = v[0] * 225 + v[1] * 15 + v[2];
    } else if (v[0] == v[1]) {
        cat = 1; tie = v[0] * 15 + v[2];
    } else if (v[1] == v[2]) {
        cat = 1; tie = v[1] * 15 + v[0];
    } else {
        cat = 0;
        tie = v[0] * 225 + v[1] * 15 + v[2];
    }
    hand_cat[p] = cat;
    hand_score[p] = cat * 10000 + tie;
}

/* ---------------- desenho da mesa ---------------- */
static void card_str(char *buf, int card)
{
    buf[0] = rank_ch[card_rank(card)];
    buf[1] = suit_ch[card_suit(card)];
    buf[2] = 0;
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0; pair(buf, "POTE", pot_no);
    pair(buf, " APOSTA", current_bet);
    panel_line(0, buf, C_TXT);
}
static void draw_player_row(int p)
{
    char buf[24], cs[4];
    int i, show;
    erase_row(1 + p);
    buf[0] = 0;
    if (p == current_player && game_state == 2)
        scat(buf, ">");
    scat(buf, pname[p]);
    show = revealed_no;
    if (p == 0) show = 1;
    if (chips_no[p] <= 0 && !active_no[p]
        && bet_no[p] == 0) {
        scat(buf, " FORA");
    } else {
        for (i = 0; i < 3; i++) {
            scat(buf, " ");
            if (show) {
                card_str(cs, hand_card[p][i]);
                scat(buf, cs);
            } else {
                scat(buf, "XX");
            }
        }
        if (!active_no[p]) scat(buf, " SAIU");
    }
    draw_left(1 + p, 0, buf,
              p == 0 ? C_ACC : C_TXT);
    (void)buf;
}
static void draw_actions(void)
{
    int i, col, row;
    erase_row(8);
    erase_row(9);
    if (game_state != 2 || current_player != 0) {
        if (game_state == 2)
            panel_line(8, "RIVAL PENSA", C_TXT);
        return;
    }
    for (i = 0; i < 4; i++) {
        row = 8 + i / 2;
        col = (i % 2) ? 9 : 0;
        draw_left(row, col, act_name[i],
                  i == cursor_pos ? C_SEL : C_TXT);
        if (i == cursor_pos)
            underline_sel(row, col, slen(act_name[i]));
    }
}
static void draw_chips_row(void)
{
    char buf[24];
    buf[0] = 0; pair(buf, "F", chips_no[0]);
    pair(buf, " ", chips_no[1]);
    pair(buf, " ", chips_no[2]);
    pair(buf, " ", chips_no[3]);
    panel_line(5, buf, C_TXT);
}
static void draw_table(void)
{
    char buf[24];
    int p;
    sync_score();
    draw_hud();
    for (p = 0; p < 4; p++)
        draw_player_row(p);
    draw_chips_row();
    buf[0] = 0; scat(buf, "MAO: ");
    scat(buf, cat_name[hand_cat[0]]);
    panel_line(6, buf, C_ACC);
    buf[0] = 0; pair(buf, "COBRIR CUSTA ",
                     current_bet - bet_no[0]);
    panel_line(7, buf, C_TXT);
    draw_actions();
    panel_line(10, msg_buf, C_ACC);
    buf[0] = 0; pair(buf, "MAO", hand_no);
    pair(buf, " VITORIAS", wins_no);
    panel_line(11, buf, C_TXT);
}
static void draw_table_partial(void)
{
    draw_table();
}
static void draw_title_status(void)
{
    static const char *const sp[3] = {
        "LENTA", "NORMAL", "RAPIDA"};
    char buf[24];
    buf[0] = 0; scat(buf, "A RIVAL ");
    scat(buf, start_opt ? "NORMAL" : "FACIL");
    panel_line(8, buf, C_ACC);
    buf[0] = 0; scat(buf, "Z VELOC ");
    scat(buf, sp[speed_opt]);
    panel_line(9, buf, C_TXT);
    panel_line(10, sound_opt ? "2 SOM SIM"
                             : "2 SOM NAO", C_ACC);
    panel_line(11, "M JOGA H AJUDA", C_TXT);
}
static void draw_title(void)
{
    phase_no = 0; clear_screen();
    panel_line(0, "3 CARD BRAG", C_ACC);
    panel_line(1, "APOSTE OU SAIA", C_TXT);
#ifdef SG6
    big_text(8, "333", C_TXT);
#else
    big_text(40, "333", C_TXT);
#endif
    panel_line(5, "PREPARADO POR", C_TXT);
    panel_line(6, "MARCELO COELHO", C_TXT);
    panel_line(7, "SILVA", C_TXT);
    draw_title_status();
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "3 CARTAS CADA",
        "PRIAL E O MAIOR",
        "3 3 3 VENCE TUDO",
        "SEQ NAIPE SEQ",
        "FLUSH PAR ALTA",
        "A 2 3 SEQ MAIOR",
        "VER SO COM 2",
        "PAGA O DOBRO"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "O/P ACAO M FAZ", C_TXT);
    panel_line(11, "M TITULO", C_ACC);
}
static void draw_hand_end(void)
{
    char buf[24];
    int p;
    clear_screen();
    buf[0] = 0; scat(buf, pname[winner_no]);
    scat(buf, " LEVOU");
    panel_line(0, buf, C_ACC);
    buf[0] = 0; pair(buf, "POTE ", pot_won);
    panel_line(1, buf, C_TXT);
    for (p = 0; p < 4; p++)
        draw_player_row(p);
    draw_chips_row();
    buf[0] = 0; scat(buf, "VENCEDORA: ");
    scat(buf, cat_name[hand_cat[winner_no]]);
    panel_line(6, buf, C_ACC);
    panel_line(8, "PREPARADO POR", C_TXT);
    panel_line(9, "MARCELO COELHO", C_TXT);
    panel_line(10, "SILVA", C_TXT);
    panel_line(11, "M MAO T TITULO", C_ACC);
}
static void draw_match_end(void)
{
    char buf[24];
    clear_screen();
    panel_line(0, end_reason == 1 ? "VOCE VENCEU"
                                  : "FIM DAS FICHAS",
               C_ACC);
    buf[0] = 0; pair(buf, "FICHAS ", chips_no[0]);
    panel_line(2, buf, C_TXT);
    buf[0] = 0; pair(buf, "MAOS", games);
    pair(buf, " VITORIAS", wins_no);
    panel_line(3, buf, C_ACC);
    panel_line(5, "PREPARADO POR", C_TXT);
    panel_line(6, "MARCELO COELHO", C_TXT);
    panel_line(7, "SILVA", C_TXT);
    panel_line(9, "M NOVO T TITULO", C_ACC);
}

/* ---------------- regras ---------------- */
static int ai_delay(void)
{
    static const int d[3] = {36, 18, 5};
    return d[speed_opt];
}
static void deal_hand(void)
{
    int deck[52], seen[52];
    int i, j, tmp, p;
    for (i = 0; i < 52; i++) {
        deck[i] = i; seen[i] = 0;
    }
    for (i = 51; i > 0; i--) {
        j = rng_next(i + 1);
        tmp = deck[i]; deck[i] = deck[j]; deck[j] = tmp;
    }
    deck_unique = 0;
    for (i = 0; i < 52; i++) {
        tmp = deck[i];
        if (!seen[tmp]) deck_unique++;
        seen[tmp] = 1;
    }
    pot_no = 0;
    for (p = 0; p < 4; p++) {
        for (i = 0; i < 3; i++)
            hand_card[p][i] = deck[p * 3 + i];
        eval_hand(p);
        bet_no[p] = 0;
        if (chips_no[p] >= 10) {
            active_no[p] = 1;
            chips_no[p] -= 10;    /* ante */
            pot_no += 10;
        } else {
            active_no[p] = 0;
        }
    }
    current_bet = 10;
    current_player = 0;
    if (!active_no[0]) current_player = 1;
    cursor_pos = 0;
    winner_no = -1; pot_won = 0;
    illegal_no = 0; showdown_no = 0;
    raise_no = 0; call_no = 0; drop_no = 0;
    attempts_no = 0; acted_no = 0;
    last_raiser = -1; revealed_no = 0;
    ai_timer = ai_delay();
    set_msg("SUA VEZ: O/P+M");
    game_state = 2;
    sync_score(); clear_screen(); draw_table();
}
static void setup_match(void)
{
    int p;
    for (p = 0; p < 4; p++)
        chips_no[p] = 500;
    hand_no = 1; games = 0;
    wins_no = 0; deaths = 0;
    hits_no = 0; errors_no = 0;
    result_no = 0; end_reason = 0;
    deal_hand();
}
static void finish_hand(int showdown)
{
    int p, best;
    games++;
    revealed_no = showdown;
    if (active_count() == 1) {
        for (p = 0; p < 4; p++)
            if (active_no[p]) winner_no = p;
    } else {
        /* maior mao entre ativos; empate:
         * quem pagou para ver perde, logo o
         * outro ativo vence (last_raiser
         * guarda quem viu, -2 = teto) */
        best = -1; winner_no = -1;
        for (p = 0; p < 4; p++) {
            if (!active_no[p]) continue;
            if (best < 0 || hand_score[p] > best) {
                best = hand_score[p];
                winner_no = p;
            } else if (hand_score[p] == best
                       && last_raiser >= 0
                       && winner_no == last_raiser) {
                winner_no = p;
            }
        }
    }
    pot_won = pot_no;
    chips_no[winner_no] += pot_no;
    pot_no = 0;
    if (winner_no == 0) {
        wins_no++; hits_no++;
        result_no = 1;
        beep(3);
    } else {
        errors_no++;
        result_no = 2;
        beep(4);
    }
    if (chips_no[0] < 10) {
        end_reason = 2;
        game_state = 5;
        sync_score(); draw_match_end();
    } else if (chips_no[1] < 10 && chips_no[2] < 10
               && chips_no[3] < 10) {
        end_reason = 1;
        game_state = 5;
        sync_score(); draw_match_end();
    } else {
        game_state = 4;
        sync_score(); draw_hand_end();
    }
}
static int next_active(int p)
{
    int i;
    for (i = 0; i < 4; i++) {
        p++;
        if (p > 3) p = 0;
        if (active_no[p]) return p;
    }
    return p;
}
/* rodada fecha quando todos os ativos
 * cobriram a aposta e agiram apos a
 * ultima subida */
static int betting_done(void)
{
    int p;
    if (active_count() <= 1) return 1;
    for (p = 0; p < 4; p++)
        if (active_no[p] && bet_no[p] < current_bet)
            return 0;
    if (acted_no < active_count()) return 0;
    return 1;
}
static void advance_turn(void)
{
    if (active_count() <= 1) {
        finish_hand(0);
        return;
    }
    if (betting_done()) {
        /* teto coberto ou todos cobriram:
         * mostra as maos */
        showdown_no = 1;
        finish_hand(1);
        return;
    }
    current_player = next_active(current_player);
    cursor_pos = 0;
    ai_timer = ai_delay();
    if (current_player == 0)
        set_msg("SUA VEZ: O/P+M");
    else
        set_msg("RIVAL PENSA");
    sync_score(); draw_table();
}
/* executa acao 0..3 para o jogador p.
 * Retorna 1 se valeu, 0 se ilegal. */
static int do_action(int p, int act)
{
    int cost;
    if (act == 2) {                 /* desistir */
        active_no[p] = 0;
        drop_no++;
        if (p == 0) deaths++;
        attempts_no++;
        beep(1);
        set_msg(p == 0 ? "VOCE DESISTIU"
                       : "RIVAL DESISTIU");
        advance_turn();
        return 1;
    }
    if (act == 3) {                 /* ver */
        if (active_count() != 2) return 0;
        cost = current_bet * 2 - bet_no[p];
        if (chips_no[p] < cost) return 0;
        chips_no[p] -= cost;
        bet_no[p] += cost;
        pot_no += cost;
        attempts_no++;
        showdown_no = 1;
        last_raiser = p;  /* quem ve perde empate */
        beep(2);
        finish_hand(1);
        return 1;
    }
    if (act == 1) {                 /* subir */
        if (current_bet >= 80) return 0;
        cost = current_bet + 10 - bet_no[p];
        if (chips_no[p] < cost) return 0;
        chips_no[p] -= cost;
        bet_no[p] += cost;
        pot_no += cost;
        current_bet += 10;
        raise_no++;
        attempts_no++;
        acted_no = 1;
        last_raiser = p;
        beep(2);
        set_msg(p == 0 ? "VOCE SUBIU"
                       : "RIVAL SUBIU");
        advance_turn();
        return 1;
    }
    /* cobrir */
    cost = current_bet - bet_no[p];
    if (chips_no[p] < cost) return 0;
    chips_no[p] -= cost;
    bet_no[p] += cost;
    pot_no += cost;
    call_no++;
    attempts_no++;
    acted_no++;
    beep(0);
    set_msg(p == 0 ? "VOCE COBRIU"
                   : "RIVAL COBRIU");
    advance_turn();
    return 1;
}
/* forca da mao p/ limiares do rival:
 * categoria manda, desempate ajuda */
static int strength(int p)
{
    int v;
    v = hand_cat[p] * 20;
    v += (hand_score[p] % 10000) / 200;
    if (v > 99) v = 99;
    return v;
}
static int cpu_choose(int p)
{
    int st, cost, thr;
    st = strength(p);
    if (start_opt == 0) {
        /* facil: cobre quase sempre,
         * sobe so com mao forte */
        if (st >= 60 && current_bet < 80
            && chips_no[p] >= current_bet + 10
                              - bet_no[p])
            return 1;
        cost = current_bet - bet_no[p];
        if (chips_no[p] < cost) return 2;
        if (st < 8 && current_bet >= 40)
            return 2;
        return 0;
    }
    thr = 18 + current_bet / 4;
    if (active_count() == 2 && st >= 55
        && chips_no[p] >= current_bet * 2
                          - bet_no[p]
        && current_bet >= 40)
        return 3;
    if (st >= 45 && current_bet < 80
        && chips_no[p] >= current_bet + 10
                          - bet_no[p])
        return 1;
    if (st < thr) return 2;
    cost = current_bet - bet_no[p];
    if (chips_no[p] < cost) return 2;
    return 0;
}
static void move_cursor(int delta)
{
    cursor_pos += delta;
    while (cursor_pos < 0) cursor_pos += 4;
    while (cursor_pos >= 4) cursor_pos -= 4;
    beep(2);
    sync_score();
    draw_actions();
}
static void human_action(void)
{
    if (!do_action(0, cursor_pos)) {
        illegal_no++;
        if (cursor_pos == 3)
            set_msg("VER SO COM 2!");
        else if (cursor_pos == 1)
            set_msg("NAO PODE SUBIR!");
        else
            set_msg("SEM FICHAS: DESISTA");
        beep(1);
        sync_score();
        panel_line(10, msg_buf, C_ACC);
    }
}
static void play_frame(int input)
{
    int edge, act;
    edge = input & ~prev_input;
    prev_input = input;
    if (game_state != 2) return;
    if (current_player != 0) {
        ai_timer--;
        if (ai_timer <= 0) {
            act = cpu_choose(current_player);
            if (!do_action(current_player, act))
                do_action(current_player, 2);
        }
        return;
    }
    if (control_joystick_mode) {
        if (edge & MOVE_LEFT) move_cursor(-1);
        else if (edge & MOVE_RIGHT) move_cursor(1);
        else if (edge & MOVE_UP) move_cursor(-2);
        else if (edge & MOVE_DOWN) move_cursor(2);
        else if (edge & MOVE_FIRE) human_action();
    } else {
        if (ev_char == 'O') move_cursor(-1);
        else if (ev_char == 'P') move_cursor(1);
        else if (ev_char == 'M' || ev_char == '\\'
                 || ev_char == '[')
            human_action();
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
    int i, p;
    round_no = 12201; games = 0; wins_no = 0;
    hi_score = 0; score = 500; frame_no = 0;
    msg_id = 0;
    start_opt = 1; speed_opt = 1; sound_opt = 1;
    level_no = 1; cycle_no = 4; correct_no = 0;
    hits_no = 0; errors_no = 0; attempts_no = 0;
    result_no = 0; end_reason = 0; deaths = 0;
    phase_no = 0; time_left = 0; quota_no = 0;
    skill_mode = 1; prev_input = 0;
    player_x = 0; player_y = 10;
    cell_x = 0; cell_y = -1;
    target_x = 0; target_y = 0;
    pot_no = 0; current_bet = 10;
    current_player = 0; cursor_pos = 0;
    winner_no = -1; pot_won = 0;
    deck_unique = 52; hand_no = 1;
    illegal_no = 0; showdown_no = 0;
    raise_no = 0; call_no = 0; drop_no = 0;
    ai_timer = 0; acted_no = 0;
    last_raiser = -1; revealed_no = 0;
    prev_state = 2;
    for (p = 0; p < 4; p++) {
        chips_no[p] = 500;
        bet_no[p] = 0;
        active_no[p] = 1;
        for (i = 0; i < 3; i++)
            hand_card[p][i] = p * 3 + i;
        eval_hand(p);
    }
    scopy(msg_buf, "3 CARD BRAG");
    rng_state = 12207;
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
    sync_score(); draw_title();
    for (;;) {
        int input;
        poll_input(); input = read_input(); frame_no++;
        if (game_state == 0) {
            rng_state++;
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                start_opt = start_opt ? 0 : 1;
                draw_title_status();
            } else if (ev_char == 'Z') {
                speed_opt++;
                if (speed_opt > 2) speed_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                sound_opt = sound_opt ? 0 : 1;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_match();
            } else if (ev_char == '9' || ev_char == 'Y'
                       || ev_char == '1' || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1;
                setup_match();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 4) {
            if (ev_char == 'T') {
                draw_title(); game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\'
                       || ev_char == '[') {
                hand_no++;
                deal_hand();
            }
        } else if (game_state == 5) {
            if (ev_char == 'T') {
                draw_title(); game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\'
                       || ev_char == '[') {
                setup_match();
            }
        } else if (game_state == 6) {
            if (ev_char == ':' && !control_joystick_mode) {
                game_state = prev_state;
                draw_table();
            } else if (ev_char == 'T'
                       && !control_joystick_mode) {
                draw_title(); game_state = 0;
            } else if (control_joystick_mode
                       && (input & (MOVE_LEFT | MOVE_RIGHT))
                          == (MOVE_LEFT | MOVE_RIGHT)
                       && !(prev_input
                            & (MOVE_LEFT | MOVE_RIGHT))) {
                game_state = prev_state;
                draw_table();
            }
            prev_input = input;
        } else if (ev_char == ':'
                   && !control_joystick_mode
                   && (game_state == 2)) {
            prev_state = game_state;
            game_state = 6;
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, ": VOLTA T TITULO", C_TXT);
            prev_input = input;
        } else if (control_joystick_mode
                   && (game_state == 2)
                   && (input & (MOVE_LEFT | MOVE_RIGHT))
                      == (MOVE_LEFT | MOVE_RIGHT)
                   && !(prev_input
                        & (MOVE_LEFT | MOVE_RIGHT))) {
            prev_state = game_state;
            game_state = 6;
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, "ESQ+DIR VOLTA", C_TXT);
            prev_input = input;
        } else {
            play_frame(input);
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
