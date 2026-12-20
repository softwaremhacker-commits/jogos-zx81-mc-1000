/*
 * DEATH WORM ZX81 -> CCE MC-1000
 * Troca declarada: Worm nao se confirmou como
 * jogo ZX81 distinto (Chromasoft e Spectrum;
 * WORM da T-S Horizons e processador de texto
 * TS1000; snake/snakebite ja convertidos).
 * Substituto: "Death Worm", ZX81 16K na
 * Sinclair Library (editora nao registrada);
 * type-in de K. R. Littlefield em Your
 * Computer v3 n9, set/1983. Slug death-worm
 * ausente no CATALOGO-ZX81.md e no repo
 * (grep -i worm vazio nos dois).
 * Recriacao original, sem ROM, codigo ou arte
 * copiados. Descricao publica e escassa;
 * adaptacoes declaradas: minhoca come digitos
 * 1-9, cresce o valor do digito, pontos =
 * digito x10, nivel a cada 5 digitos com
 * obstaculos e mais velocidade, primeira
 * comida a frente da cabeca, opcoes de
 * velocidade/vidas/obstaculos. Textos pt-BR
 * sem acentos. Na SG6 a comida e bloco de cor
 * (o digito vai no placar), pois nao cabe
 * algarismo na celula de blocos.
 * Titulo: A velocidade, Z vidas, 2 obstaculos,
 * H ajuda, M/ENTER teclado, fogo joystick 1
 * (Q = baixo do joystick; nao misture).
 * Jogo: O/P/A/Z ou joystick, : pausa
 * (fogo pausa no joystick).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 119, conjunto ZX 81 - MC 1000.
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
#define COL_WORM 0
#define COL_HEAD 1
#define COL_FOOD 3
#define COL_WALLC 2
#define COL_OBST 2
#elif defined(MONO)
#define COL_WORM 0
#define COL_HEAD 0
#define COL_FOOD 0
#define COL_WALLC 0
#define COL_OBST 0
#else
#define COL_WORM 0
#define COL_HEAD 1
#define COL_FOOD 3
#define COL_WALLC 1
#define COL_OBST 1
#endif
#define COLS 15
#define ROWS 18
#define MAXLEN 120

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
int worm_len, worm_dir, pending_grow, food_digit;
int dir_x, dir_y, move_delay, obst_opt, lives_opt;
int seg_x[MAXLEN];
int seg_y[MAXLEN];
int obst_x[24];
int obst_y[24];
int obst_n;
int time_left, attempts_no, hint_used, picker_no;
int grid_n, sel_len, min_len;
char cur_word[12];
char scr_word[12];
char ans_word[12];
int word_len, ans_len;
int player_cards[8];
int dealer_cards[8];
char grid_cells[26];

static int prev_input;
static unsigned int rng_state;
static char msg_buf[20];
static int move_count, first_food;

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
    cell_x = player_x; cell_y = player_y;
    phase_no = (game_state == 5) ? 1 : 0;
    round_no = 11900 + level_no;
    quota_no = 5;
    time_left = quota_no - (hits_no % 5);
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
/* celula logica -> pixels: campo x=4..124,
 * y=32..176, celula 8x8 (SG6: 4x2 elementos) */
static void draw_cell(int cx, int cy, unsigned char c)
{
    box_log(4 + cx * 8, 32 + cy * 8, 8, 8, c);
}
static void draw_seg(int i)
{
    unsigned char c = (i == 0) ? COL_HEAD : COL_WORM;
    draw_cell(seg_x[i], seg_y[i], c);
#ifdef MONO
    if (i == 0)
        box_log(4 + seg_x[i] * 8 + 3, 32 + seg_y[i] * 8 + 3,
                2, 2, 1);
#endif
#ifndef SG6
#ifndef MONO
    if (i == 0)
        box_log(4 + seg_x[i] * 8 + 3, 32 + seg_y[i] * 8 + 3,
                2, 2, 3);
#endif
#endif
}
static void draw_food(void)
{
    char one[2];
    draw_cell(target_x, target_y, COL_FOOD);
#ifndef SG6
    one[0] = (char)('0' + food_digit); one[1] = 0;
#ifdef MONO
    draw_text_xy(4 + target_x * 8 + 2, 32 + target_y * 8 + 1,
                 one, 1, 1);
#else
    draw_text_xy(4 + target_x * 8 + 2, 32 + target_y * 8 + 1,
                 one, 1, 1);
#endif
#endif
}
static void draw_hud(void)
{
    char buf[36];
    sync_score();
    buf[0] = 0; pair(buf, "PONTOS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0; pair(buf, "V", lives);
    pair(buf, " N", level_no);
    pair(buf, " COMIDA ", food_digit);
    panel_line(1, buf, C_ACC);
}
static void draw_walls_obst(void)
{
    int i;
    for (i = 0; i < COLS; i++) {
        draw_cell(i, 0, COL_WALLC);
        draw_cell(i, ROWS - 1, COL_WALLC);
    }
    for (i = 0; i < ROWS; i++) {
        draw_cell(0, i, COL_WALLC);
        draw_cell(COLS - 1, i, COL_WALLC);
    }
    for (i = 0; i < obst_n; i++)
        draw_cell(obst_x[i], obst_y[i], COL_OBST);
}
static void draw_field_full(void)
{
    int i;
    clear_screen();
    draw_hud();
    draw_walls_obst();
    draw_food();
    for (i = worm_len - 1; i >= 0; i--)
        draw_seg(i);
    panel_line(11, msg_buf, C_TXT);
}
static void make_obstacles(void)
{
    int i, n;
    obst_n = 0;
    if (!obst_opt) return;
    n = level_no * 2;
    if (n > 16) n = 16;
    {
        static const unsigned char ox[16] = {
            3,11,3,11,7,7,2,12,2,12,5,9,5,9,4,4};
        static const unsigned char oy[16] = {
            3,3,14,14,4,13,6,6,12,12,2,2,15,15,10,7};
        for (i = 0; i < n; i++) {
            obst_x[obst_n] = ox[i];
            obst_y[obst_n] = oy[i];
            obst_n++;
        }
    }
}
static int cell_blocked(int x, int y, int ignore_tail)
{
    int i, lim;
    if (x <= 0 || y <= 0 || x >= COLS - 1 || y >= ROWS - 1)
        return 1;
    for (i = 0; i < obst_n; i++)
        if (obst_x[i] == x && obst_y[i] == y) return 1;
    lim = worm_len;
    if (ignore_tail && pending_grow == 0) lim--;
    for (i = 0; i < lim; i++)
        if (seg_x[i] == x && seg_y[i] == y) return 1;
    return 0;
}
static void place_food(void)
{
    int tries;
    food_digit = 1 + rng_next(9);
    if (first_food) {
        first_food = 0;
        target_x = player_x + 5;
        target_y = player_y;
        food_digit = 3;
        return;
    }
    for (tries = 0; tries < 200; tries++) {
        target_x = 1 + rng_next(COLS - 2);
        target_y = 1 + rng_next(ROWS - 2);
        if (!cell_blocked(target_x, target_y, 0)) return;
    }
    target_x = 1; target_y = 1;
}
static void reset_worm(void)
{
    int i;
    worm_len = 4;
    pending_grow = 0;
    dir_x = 1; dir_y = 0; worm_dir = 1;
    for (i = 0; i < worm_len; i++) {
        seg_x[i] = 7 - i;
        seg_y[i] = 9;
    }
    player_x = seg_x[0]; player_y = seg_y[0];
    move_count = 0;
}
static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0; pair(buf, "A VELOCIDADE ", speed_opt + 1);
    panel_line(8, buf, C_ACC);
    buf[0] = 0; pair(buf, "Z VIDAS ", lives);
    panel_line(9, buf, C_TXT);
    panel_line(10, obst_opt ? "2 OBST SIM"
                            : "2 OBST NAO", C_ACC);
    panel_line(11, "M JOGA H AJUDA", C_TXT);
}
static void draw_title(void)
{
    int i;
    phase_no = 0; clear_screen();
    panel_line(0, "DEATH", C_ACC);
    panel_line(1, "WORM", C_TXT);
    /* minhoca decorativa */
    for (i = 0; i < 8; i++)
        box_log(16 + i * 12, 56 + (i & 1) * 8, 10, 8,
                (i == 7) ? COL_HEAD : COL_WORM);
    box_log(112, 56, 8, 8, COL_FOOD);
    panel_line(5, "PREPARADO POR", C_TXT);
    panel_line(6, "MARCELO COELHO", C_TXT);
    panel_line(7, "SILVA", C_TXT);
    draw_title_status();
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "COMA OS DIGITOS","CRESCE O VALOR",
        "PONTOS DIGITO X10","NIVEL A CADA 5",
        "PAREDE MATA","MORDER A SI MATA",
        "O P A Z DIRECAO",": PAUSA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "FOGO PAUSA NO JOY", C_TXT);
    panel_line(11, "M TITULO", C_ACC);
}
static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, "FIM DE JOGO", C_ACC);
    buf[0] = 0; pair(buf, "PONTOS ", (int)score);
    panel_line(2, buf, C_TXT);
    buf[0] = 0; pair(buf, "RECORDE ", (int)hi_score);
    panel_line(3, buf, C_ACC);
    buf[0] = 0; pair(buf, "DIGITOS ", hits_no);
    pair(buf, " NIVEL ", level_no);
    panel_line(4, buf, C_TXT);
    buf[0] = 0; pair(buf, "TAMANHO ", worm_len);
    panel_line(5, buf, C_ACC);
    panel_line(7, "PREPARADO POR", C_TXT);
    panel_line(8, "MARCELO COELHO", C_TXT);
    panel_line(9, "SILVA", C_TXT);
    panel_line(11, "M DE NOVO T TITULO", C_ACC);
}
static void game_over(void)
{
    end_reason = 2; games++;
    sync_score(); game_state = 5; phase_no = 1;
    draw_game_over();
}
static void setup_game(void)
{
    static const int lv[3] = {1, 3, 5};
    level_no = 1;
    lives = lv[lives_opt];
    score = 0; hits_no = 0; deaths = 0;
    errors_no = 0; result_no = 0; end_reason = 0;
    first_food = 1;
    make_obstacles();
    reset_worm();
    place_food();
    prev_input = 31;
    game_state = 2;
    set_msg("COMA OS DIGITOS");
    sync_score(); draw_field_full();
}
static void die(void)
{
    deaths++; errors_no++; result_no = 2;
    sfx_boom();
    lives--;
    if (lives <= 0) {
        lives = 0;
        sync_score(); game_over();
        return;
    }
    set_msg("PERDEU UMA VIDA");
    reset_worm();
    /* comida continua onde estava, salvo se
     * caiu sobre a minhoca nova */
    if (cell_blocked(target_x, target_y, 0))
        place_food();
    prev_input = 31;
    sync_score(); draw_field_full();
}
static void step_worm(void)
{
    int nx, ny, i, tail_x, tail_y;
    nx = seg_x[0] + dir_x;
    ny = seg_y[0] + dir_y;
    if (cell_blocked(nx, ny, 1)) {
        die();
        return;
    }
    tail_x = seg_x[worm_len - 1];
    tail_y = seg_y[worm_len - 1];
    if (pending_grow > 0 && worm_len < MAXLEN) {
        worm_len++;
        pending_grow--;
    }
    for (i = worm_len - 1; i > 0; i--) {
        seg_x[i] = seg_x[i - 1];
        seg_y[i] = seg_y[i - 1];
    }
    seg_x[0] = nx; seg_y[0] = ny;
    player_x = nx; player_y = ny;
    /* desenho incremental: apaga a cauda se ela
     * nao foi reaproveitada, redesenha cabeca
     * e o segmento seguinte */
    if (seg_x[worm_len - 1] != tail_x
        || seg_y[worm_len - 1] != tail_y)
        draw_cell(tail_x, tail_y, C_BG);
    draw_seg(1);
    draw_seg(0);
    if (nx == target_x && ny == target_y) {
        hits_no++;
        bet_no = food_digit * 10;
        score += (unsigned int)bet_no;
        pending_grow += food_digit;
        result_no = 1;
        sfx_ok();
        if (hits_no % 5 == 0) {
            level_no++;
            make_obstacles();
            set_msg("NIVEL NOVO");
            place_food();
            draw_field_full();
        } else {
            set_msg("DIGITO COMIDO");
            place_food();
            draw_food();
            draw_hud();
            panel_line(11, msg_buf, C_TXT);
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


static void set_dir(int dx, int dy, int code)
{
    /* sem reversao direta */
    if (dx == -dir_x && dy == -dir_y) return;
    if (dx == dir_x && dy == dir_y) return;
    dir_x = dx; dir_y = dy; worm_dir = code;
}
static void play_frame(int input)
{
    static const int delays[3] = {7, 5, 3};
    int edge = input & ~prev_input;
    prev_input = input;
    if (input & MOVE_LEFT) set_dir(-1, 0, 2);
    else if (input & MOVE_RIGHT) set_dir(1, 0, 1);
    else if (input & MOVE_UP) set_dir(0, -1, 8);
    else if (input & MOVE_DOWN) set_dir(0, 1, 4);
    if (control_joystick_mode && (edge & MOVE_FIRE)) {
        game_state = 3;
        panel_line(5, "PAUSA", C_ACC);
        panel_line(6, "FOGO VOLTA", C_TXT);
        return;
    }
    move_delay = delays[speed_opt] - (level_no - 1);
    if (move_delay < 2) move_delay = 2;
    move_count++;
    if (move_count >= move_delay) {
        move_count = 0;
        step_worm();
    }
    sync_score();
}

int main(void)
{
    int i;
    round_no = 11901; games = 0; wins_no = 0;
    hi_score = 0; score = 0; frame_no = 0; msg_id = 0;
    speed_opt = 0; lives_opt = 1; obst_opt = 1;
    skill_mode = 0; players_mode = 1; lives = 3;
    level_no = 1; player_x = 7; player_y = 9;
    cell_x = 7; cell_y = 9; hits_no = 0;
    target_x = 12; target_y = 9; food_digit = 3;
    phase_no = 0; errors_no = 0; deaths = 0;
    end_reason = 0; bet_no = 0; result_no = 0;
    insurance_no = 0; doubled_no = 0;
    player_n = 4; dealer_n = 0; deck_pos = 0;
    space_edge = 0; prev_input = 0;
    attempts_no = 0; hint_used = 0; picker_no = 0;
    grid_n = 0; sel_len = 0; ans_len = 0;
    word_len = 0; time_left = 5; quota_no = 5;
    worm_len = 4; worm_dir = 1; pending_grow = 0;
    dir_x = 1; dir_y = 0; move_delay = 7;
    obst_n = 0; first_food = 1; move_count = 0;
    rng_state = 11907;
    for (i = 0; i < 8; i++) {
        player_cards[i] = i; dealer_cards[i] = i + 13;
    }
    scopy(cur_word, "WORM"); scopy(scr_word, "WORM");
    ans_word[0] = 0; scopy(grid_cells, "WORM");
    scopy(msg_buf, "COMA OS DIGITOS");
    reset_worm(); make_obstacles();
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
                speed_opt++; if (speed_opt > 2) speed_opt = 0;
                skill_mode = speed_opt; draw_title_status();
            } else if (ev_char == 'Z') {
                static const int lv[3] = {1, 3, 5};
                lives_opt++; if (lives_opt > 2) lives_opt = 0;
                players_mode = lives_opt;
                lives = lv[lives_opt]; draw_title_status();
            } else if (ev_char == '2') {
                obst_opt = obst_opt ? 0 : 1;
                draw_title_status();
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
                draw_title(); game_state = 0;
            }
        } else if (game_state == 5) {
            if (ev_char == 'T') {
                draw_title(); game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == ':' && !control_joystick_mode) {
                game_state = 2; draw_field_full();
            } else if (control_joystick_mode
                       && input_fire_joy
                       && !(prev_input & MOVE_FIRE)) {
                game_state = 2; draw_field_full();
            } else if (ev_char == 'T'
                       && !control_joystick_mode) {
                draw_title(); game_state = 0;
            }
            prev_input = input;
        } else if (game_state == 2) {
            if (ev_char == ':' && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, ": VOLTA T TITULO", C_TXT);
                prev_input = input;
            } else {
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
