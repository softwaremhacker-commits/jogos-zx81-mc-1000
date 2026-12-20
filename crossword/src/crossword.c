/*
 * CROSSWORD ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricoes
 * publicas: "Crossword", da Computatutor,
 * listada no indice MIA do ZX81
 * (zx81stuff.org.uk, ref. Sinclair User 2);
 * "Games" da Bridge Software para ZX81
 * inclui Crossword (timexsinclair.com);
 * e "Crossword" (1982), ferramenta BASIC
 * de montar e resolver palavras cruzadas
 * em grade de 5 a 15 casas com dicas
 * horizontais e verticais validadas contra
 * a grade (timexsinclair.com). Slug
 * crossword conferido com grep -i contra
 * o CATALOGO-ZX81.md e o repo/: ausente
 * dos dois. Recriacao original a partir
 * das descricoes publicas, sem ROM, codigo
 * ou arte copiados. Adaptacoes declaradas:
 * grade 9x9 de 5 temas, 8 palavras
 * cruzadas por grade, de temas em pt-BR sem acentos, dicas,
 * valores, opcoes e ritmo sao desta
 * conversao. Opcoes no titulo: A ajuda
 * FACIL/NORMAL/DIFICIL (letras dadas e
 * dica), Z tema inicial, 2 tempo
 * 180/360/LIVRE. Teclado: O/P/A/Z move no
 * modo MOVER, ESPACO alterna MOVER e
 * DIGITAR (letras A-Z preenchem), ENTER
 * alterna horizontal/vertical ao digitar
 * e pausa ao mover, H revela letra, ]
 * apaga. Joystick 1: direcoes movem, fogo
 * abre o seletor de letra (cima/baixo
 * giram, fogo confirma). Q e o baixo do
 * joystick 1. Nao misture os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 116, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (letras pretas
 * sobre fundo branco), SG6 -DSG6 $60 (A/S
 * global, grade e dicas em letras de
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
 * boi vermelho, nota verde */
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
    if (ch == '!') return font[38];
    if (ch == '/') return font[41];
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
    /* matriz completa: linha r pelo latch
     * ~(1<<r), bit = grupo de colunas.
     * Grupos: @ABCDEFG / HIJKLMNO /
     * PQRSTUVW / XYZ[\]^_ ([ = ENTER,
     * \ = espaco, ] = apaga) / 01234567 /
     * 89:;,-./  (I/Q/Y/1/9 sao tambem o
     * joystick 1: so valem como letra no
     * modo teclado) */
    static const char *const cols[6] = {
        "@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
        "XYZ[\\]^_", "01234567", "89:;,-./"
    };
    static unsigned char prev_rows[8];
    unsigned char rows, fresh;
    int r, g;
    ev_char = 0;
    for (r = 0; r < 8; r++) {
        rows = scan_line((unsigned char)~(1 << r));
        fresh = rows & (unsigned char)~prev_rows[r];
        prev_rows[r] = rows;
        if (fresh && !ev_char)
            for (g = 0; g < 6; g++)
                if (fresh & (1 << g)) {
                    ev_char = cols[g][r];
                    break;
                }
    }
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
         * Z desce, M gira a palavra (seguradas).
         * Q nao e usado no teclado: e o baixo
         * do joystick 1 */
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;
        if (y1 & 0x01) input |= MOVE_UP;
        if (scan_line(0xFB) & 0x08) input |= MOVE_DOWN;
        if (scan_line(0xDF) & 0x02) {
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
/* ---------------- o jogo: CROSSWORD ----------------
 * Palavras cruzadas: grade 9x9, 8 palavras
 * cruzadas por tema (5 grades montadas para
 * esta conversao, temas girando a cada
 * nivel); o resto e casa preta. A dica da
 * palavra sob o cursor aparece abaixo da
 * grade (na SG6, a direita, em blocos).
 * Palavra completa e certa trava verde e
 * vale 10 pontos por letra; completa e
 * errada custa 5 pontos, 10 segundos e
 * conta para o limite de 8 erros. Completar
 * todas fecha o nivel com bonus de tempo.
 * H revela a letra sob o cursor por 20
 * pontos (menos no DIFICIL, que tambem
 * esconde a dica; no FACIL um terco das
 * letras ja vem dado). Grades, temas,
 * palavras e dicas em pt-BR, valores,
 * opcoes e ritmo sao adaptacao declarada. */
#if defined(SG6)
#define COL_CELL   2
#define COL_LET    1
#define COL_BLACK  4
#define COL_FOUND  0
#define COL_GIVEN  3
#define COL_CUR    3
#elif defined(MONO)
#define COL_CELL   1
#define COL_LET    0
#define COL_BLACK  0
#define COL_FOUND  0
#define COL_GIVEN  0
#define COL_CUR    0
#else
#define COL_CELL   1
#define COL_LET    2
#define COL_BLACK  2
#define COL_FOUND  0
#define COL_GIVEN  3
#define COL_CUR    3
#endif

#define GRID_W 9
#define GRID_H 9
#define MAX_WORDS 8
#define MAX_ERRORS 8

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
int ball_dx, ball_dy;
char cur_word[8];
int word_len, errors_no, max_errors;

/* estado proprio das cruzadas (lido pelo
 * smoke, sem pokes): grid_cells e a solucao
 * (0 = casa preta), player_cells o que o
 * jogador escreveu (0 = vazia) */
char grid_cells[GRID_W * GRID_H];
char player_cells[GRID_W * GRID_H];
unsigned char found_cells[GRID_W * GRID_H];
unsigned char given_cells[GRID_W * GRID_H];
int w_x[MAX_WORDS], w_y[MAX_WORDS];
int w_dx[MAX_WORDS], w_dy[MAX_WORDS];
int w_len[MAX_WORDS], w_found[MAX_WORDS];
int w_wrong[MAX_WORDS];
int words_no, found_no, theme_no;
int dir_mode, edit_mode, cur_wi;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};
static const char *const theme_tab[5] = {
    "ANIMAIS", "FRUTAS", "CORES", "ESCOLA",
    "NATUREZA"
};
/* 5 grades 9x9 ('.' = casa preta), palavras
 * e dicas em pt-BR sem acentos (charset);
 * w_pos = y*9+x da primeira letra e o bit
 * alto marca vertical */
static const char *const grid_tab[5] = {
    "..Z........E...G....B..CAO...R...T...CAVALO...O...E....B..PATO.URSO.O....A.......",
    "..........P.MACA...E.E......R.L.B.K..ABACAXI....O.N.W...U..A.I...V..N....MANGA...",
    "...M...C.LILAS..I....R.P.N....R.R.Z..VIOLETA..E.M.T..R.R...OURO.D......S.E......A",
    "...PAPEL........I........V...L....R..CADERNO...P..E..M..I..G..AMESA.U..P.....AULA",
    ".P........E...F....D.SOL....R...O....ARVORE.....E......M.NUVEM..A.T......RIO....."
};
static const char *const word_tab[40] = {
    "CAVALO", "COBRA", "ZEBRA", "LEAO",
    "GATO", "URSO", "PATO", "CAO",
    "ABACAXI", "BANANA", "MELAO", "MANGA",
    "KIWI", "PERA", "MACA", "UVA",
    "VIOLETA", "MARROM", "CINZA", "LILAS",
    "PRETO", "VERDE", "OURO", "ROSA",
    "CADERNO", "LAPIS", "REGUA", "LIVRO",
    "PAPEL", "AULA", "MAPA", "MESA",
    "ARVORE", "VENTO", "NUVEM", "PEDRA",
    "FLOR", "RIO", "SOL", "MAR"
};
static const char *const clue_tab[40] = {
    "GALOPA", "RASTEJA",
    "LISTRADA", "REI DA SELVA",
    "MIA E CACA RATO", "DORME NO FRIO",
    "NADA E FAZ QUA", "MELHOR AMIGO",
    "FRUTA DE COROA", "AMARELA E CURVA",
    "GRANDE E DOCE", "DOCE E MACIA",
    "PEQUENO E VERDE", "VERDE E DOCE",
    "DA MACIEIRA", "VIRA VINHO",
    "FLOR ROXA", "COR DA TERRA",
    "COR DA CHUVA", "ROXO CLARO",
    "COR DA NOITE", "COR DA FOLHA",
    "METAL AMARELO", "FLOR E COR",
    "DAS AULAS", "ESCREVE",
    "MEDE", "TEM PAGINAS",
    "FOLHA BRANCA", "DE APRENDER",
    "DESENHO DO SITIO", "PARA ESTUDAR",
    "TEM TRONCO", "SOPRA",
    "FLUTUA NO CEU", "DURA",
    "DO JARDIM", "CORRE AO MAR",
    "ESTRELA DO DIA", "AGUA SALGADA"
};
static const unsigned char pos_tab[40] = {
    37, 37+128, 2+128, 41+128, 15+128, 63, 58, 23,
    37, 32+128, 12+128, 73, 34+128, 10+128, 12, 56+128,
    37, 3+128, 7+128, 9, 23+128, 37+128, 59, 53+128,
    37, 29+128, 41+128, 7+128, 3, 77, 53+128, 63,
    37, 39+128, 57, 1+128, 14+128, 73, 21, 55+128
};

static int diff_opt, words_opt, tempo_opt;
static char msg_buf[20];
static char last_lines[3][20];
static int lines_valid;
static int hud_key_a, hud_key_b;
static int prev_input, repeat_timer, sec_timer;
static int blink_no;
static const char *w_text[MAX_WORDS];
static const char *w_clue[MAX_WORDS];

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

static int tempo_secs(void)
{
    if (tempo_opt == 0) return 180;
    if (tempo_opt == 1) return 360;
    return 0;                 /* sem tempo */
}

/* ---------------- desenho da grade ----------------
 * CG6/RG6: celula 11x11, letra escala 2,
 * grade x=14..113 y=34..133, dica abaixo.
 * SG6: celula 4x4 elementos, letra de bloco
 * 3x4, grade x=0..36 y=4..40, dica a
 * direita em letras de bloco. */
#ifdef SG6
#define GX 0
#define GY 4
#define CW 4
#define CH 4
#else
#define GX 14
#define GY 34
#define CW 11
#define CH 11
#endif

#ifdef SG6
/* letras de bloco 3x4 desenhadas para a
 * grade: as 26 sao distintas entre si
 * (a mini 3x3 do painel confunde H/M/N/W) */
static const unsigned int sg_font4[26] = {
    0x57D, 0xDAE, 0x723, 0xD6E, 0xFA7, 0xFA4,
    0x72B, 0xBED, 0xE97, 0x26A, 0xBAD, 0x927,
    0xF6D, 0xD6D, 0x56A, 0xD74, 0x573, 0xD75,
    0x70E, 0xE92, 0xB6F, 0xB6A, 0xB7F, 0xA95,
    0xB52, 0xE57
};

static void sg_text4(int x, int y, const char *s,
                     unsigned char c)
{
    unsigned char r, col;
    unsigned int g;
    for (; *s; s++) {
        if (*s >= 'A' && *s <= 'Z') {
            g = sg_font4[*s - 'A'];
            for (r = 0; r < 4; r++)
                for (col = 0; col < 3; col++)
                    if (((g >> (9 - r * 3)) & 7)
                        & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        }
        x += 4;
    }
}
#endif

/* a casa (cx,cy) pertence a palavra wi? */
static int word_has(int wi, int cx, int cy)
{
    unsigned char k;
    int x, y;
    x = w_x[wi];
    y = w_y[wi];
    for (k = 0; k < w_len[wi]; k++) {
        if (x == cx && y == cy)
            return 1;
        x += w_dx[wi];
        y += w_dy[wi];
    }
    return 0;
}

/* palavra sob o cursor: na direcao atual se
 * houver, senao na outra; -1 em casa preta */
static int word_at_cursor(void)
{
    unsigned char i;
    int want_dx, fallback;
    if (!grid_cells[cell_y * GRID_W + cell_x])
        return -1;
    want_dx = dir_mode == 0 ? 1 : 0;
    fallback = -1;
    for (i = 0; i < words_no; i++)
        if (word_has(i, cell_x, cell_y)) {
            if (w_dx[i] == want_dx)
                return i;
            fallback = i;
        }
    return fallback;
}

static void draw_cursor_box(int x, int y)
{
#ifdef SG6
    sg_plot_el(x + 3, y, COL_CUR);
    sg_plot_el(x + 3, y + 3, COL_CUR);
    sg_plot_el(x, y + 3, COL_CUR);
#else
    rect(x, y, CW, 1, COL_CUR);
    rect(x, y + CH - 1, CW, 1, COL_CUR);
    rect(x, y, 1, CH, COL_CUR);
    rect(x + CW - 1, y, 1, CH, COL_CUR);
#endif
}

static void draw_cell(int cx, int cy)
{
    int idx, x, y;
    unsigned char bg, c;
    char buf[2];
    idx = cy * GRID_W + cx;
    x = GX + cx * CW;
    y = GY + cy * CH;
    if (!grid_cells[idx]) {
        /* casa preta */
#ifdef SG6
        rect_el(x, y, CW, CH, COL_BLACK);
#else
        rect(x, y, CW, CH, COL_BLACK);
#endif
    } else {
#ifdef SG6
        /* cor SG6 e por byte (2x3): fundo preto
         * e letra colorida, senao funde tudo */
        bg = COL_BLACK;
#else
        bg = COL_CELL;
#endif
        c = COL_LET;
        if (found_cells[idx]) {
#ifdef SG6
            c = COL_FOUND;
#else
            bg = COL_FOUND;
            c = 1;  /* clara sobre verde/preto */
#endif
        } else if (given_cells[idx])
            c = COL_GIVEN;
        buf[0] = player_cells[idx];
        buf[1] = 0;
#ifdef SG6
        rect_el(x, y, CW, CH, bg);
        if (buf[0])
            sg_text4(x, y, buf, c);
        else
            sg_plot_el(x + 1, y + 1, COL_CELL);
        if (cur_wi >= 0 && word_has(cur_wi, cx, cy)
            && !found_cells[idx])
            sg_plot_el(x + 3, y, COL_CUR);
#else
        rect(x, y, CW, CH, bg);
#ifdef MONO
        /* grade fina preta entre as casas */
        rect(x, y, CW, 1, 0);
        rect(x, y, 1, CH, 0);
        if (cx == GRID_W - 1)
            rect(x + CW - 1, y, 1, CH, 0);
        if (cy == GRID_H - 1)
            rect(x, y + CH - 1, CW, 1, 0);
#endif
        if (buf[0])
            draw_text_xy(x + 2, y + 1, buf, c, 2);
        if (given_cells[idx] && !found_cells[idx])
            rect(x + 1, y + CH - 2, 2, 1,
                 COL_GIVEN);
        if (cur_wi >= 0 && word_has(cur_wi, cx, cy)
            && !(cx == cell_x && cy == cell_y))
            rect(x + 1, y, CW - 2, 1,
                 found_cells[idx] ? COL_FOUND
                                  : COL_CUR);
#endif
    }
    if (cx == cell_x && cy == cell_y
        && game_state == 2 && !(blink_no & 16))
        draw_cursor_box(x, y);
}

static void draw_grid_full(void)
{
    unsigned char cx, cy;
    for (cy = 0; cy < GRID_H; cy++)
        for (cx = 0; cx < GRID_W; cx++)
            draw_cell(cx, cy);
}

static void redraw_word(int wi)
{
    unsigned char k;
    int x, y;
    if (wi < 0)
        return;
    x = w_x[wi];
    y = w_y[wi];
    for (k = 0; k < w_len[wi]; k++) {
        draw_cell(x, y);
        x += w_dx[wi];
        y += w_dy[wi];
    }
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11600 + level_no;
    lives = MAX_ERRORS - errors_no;
    hits_no = found_no;
    quota_no = words_no;
    enemy_no = words_no - found_no;
    guard_no = edit_mode;
    target_x = cell_x;
    target_y = cell_y;
    exit_x = cur_wi;
    exit_y = dir_mode;
    exit_open = (found_no >= words_no) ? 1 : 0;
    timer_no = tempo_opt;
    lamp_left = words_opt;
    speed_no = diff_opt;
    phase_no = deaths;
    facing_no = dir_mode;
    dist_no = shots_no;
    player_x = cell_x;
    player_y = cell_y;
    cross_no = cur_wi;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void draw_line_cached(int idx, int row,
                             const char *s,
                             unsigned char c)
{
    unsigned char i;
    int same;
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

/* dica da palavra sob o cursor */
static void draw_clue(void)
{
    char buf[36];
    const char *clue;
    unsigned char i, n;
#ifdef SG6
    rect_el(37, 4, 27, 36, COL_BLACK);
    if (cur_wi < 0) {
        mini_text(37, 4, "PRETA", C_TXT);
        return;
    }
    buf[0] = 0;
    scat(buf, w_dx[cur_wi] ? "HOR" : "VER");
    pair(buf, " ", w_len[cur_wi]);
    mini_text(37, 4, buf, C_ACC);
    if (diff_opt == 2) {
        mini_text(37, 9, "SEM", C_TXT);
        mini_text(37, 13, "DICA", C_TXT);
        return;
    }
    clue = w_clue[cur_wi];
    n = (unsigned char)slen(clue);
    /* quebra em linhas de 6 letras */
    for (i = 0; i < n && i < 36; i += 6) {
        unsigned char j;
        for (j = 0; j < 6 && clue[i + j]; j++)
            buf[j] = clue[i + j];
        buf[j] = 0;
        mini_text(37, 9 + (i / 6) * 4, buf, C_TXT);
    }
#else
    rect(0, 136, 128, 22, C_BG);
    if (cur_wi < 0) {
        draw_text_xy(2, 138, "PRETA",
                     C_TXT, 1);
        return;
    }
    buf[0] = 0;
    scat(buf, w_dx[cur_wi] ? "HOR " : "VER ");
    pair(buf, "", w_len[cur_wi]);
    if (w_found[cur_wi])
        scat(buf, " OK");
    draw_text_xy(2, 138, buf, C_ACC, 1);
    if (diff_opt == 2)
        draw_text_xy(2, 148, "SEM DICA",
                     C_TXT, 1);
    else
        draw_text_xy(2, 148, w_clue[cur_wi],
                     C_TXT, 1);
#endif
}

static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + level_no * 17
         + time_left;
    kb = errors_no * 1000 + msg_id * 10
         + found_no * 100 + theme_no
         + edit_mode * 7 + dir_mode * 3;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    if (tempo_opt < 2)
        pair(buf, " T", time_left);
    pair(buf, " ER", errors_no);
    draw_line_cached(0, 0, buf, C_TXT);
#ifndef SG6
    buf[0] = 0;
    scat(buf, theme_tab[theme_no]);
    pair(buf, " ", found_no);
    pair(buf, "/", words_no);
    pair(buf, " N", level_no);
    draw_line_cached(1, 1, buf, C_ACC);
#endif
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11,
                         edit_mode ? "DIGITAR"
                                   : "MOVER",
                         C_ACC);
    lines_valid = 1;
}

static void draw_field_full(void)
{
    clear_screen();
    cur_wi = word_at_cursor();
    draw_grid_full();
    draw_clue();
    lines_valid = 0;
    draw_hud();
    sync_score();
}

/* ---------------- montagem da grade ------- */

static void generate_puzzle(void)
{
    unsigned char i, j;
    int pos;
    theme_no = (words_opt + level_no - 1) % 5;
    words_no = MAX_WORDS;
    for (i = 0; i < GRID_H; i++)
        for (j = 0; j < GRID_W; j++) {
            char ch;
            int idx;
            idx = i * GRID_W + j;
            ch = grid_tab[theme_no][idx];
            grid_cells[idx] = ch == '.' ? 0 : ch;
            player_cells[idx] = 0;
            found_cells[idx] = 0;
            given_cells[idx] = 0;
        }
    for (i = 0; i < MAX_WORDS; i++) {
        j = (unsigned char)(theme_no * MAX_WORDS + i);
        w_text[i] = word_tab[j];
        w_clue[i] = clue_tab[j];
        w_len[i] = slen(w_text[i]);
        w_found[i] = 0;
        w_wrong[i] = 0;
        pos = pos_tab[j];
        w_dx[i] = pos & 128 ? 0 : 1;
        w_dy[i] = pos & 128 ? 1 : 0;
        pos &= 127;
        w_x[i] = pos % GRID_W;
        w_y[i] = pos / GRID_W;
    }
    if (diff_opt == 0) {
        /* FACIL: um terco das letras dadas */
        for (i = 0; i < GRID_W * GRID_H; i++)
            if (grid_cells[i]
                && ((i * 7 + level_no) % 3) == 0) {
                player_cells[i] = grid_cells[i];
                given_cells[i] = 1;
            }
        /* vertical pode vir toda dada (passo 9
         * mantem o resto): libera a primeira */
        for (i = 0; i < MAX_WORDS; i++)
            if (w_dy[i]) {
                int idx2;
                idx2 = w_y[i] * GRID_W + w_x[i];
                if (given_cells[idx2]) {
                    given_cells[idx2] = 0;
                    player_cells[idx2] = 0;
                }
            }
    }
    found_no = 0;
    scopy(cur_word, w_text[0]);
    word_len = w_len[0];
    cell_x = w_x[0];
    cell_y = w_y[0];
    dir_mode = w_dx[0] ? 0 : 1;
    edit_mode = 0;
}

/* ---------------- telas ---------------- */

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "CRUZE PALAVRAS"
    };
    clear_screen();
    panel_line(0, "CROSSWORD", C_ACC);
    panel_line(1, "CRUZADAS", C_TXT);
    panel_line(3, "GATO", COL_FOUND);
    panel_line(4, "PATO", C_TXT);
    panel_lines(ls, 2, 7);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    draw_line_cached(0, 9, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    scat(buf, "Z ");
    scat(buf, theme_tab[words_opt]);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 TEMPO ");
    if (tempo_opt == 0) scat(buf, "180");
    else if (tempo_opt == 1) scat(buf, "360");
    else scat(buf, "LIVRE");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "COMPLETE A GRADE",
        "PELAS DICAS",
        "OPAZ MOVE O CURSOR",
        "ESPACO DIGITA LETRAS",
        "ENTER GIRA A PALAVRA",
        "H REVELA POR 20",
        "JOY FOGO ESCOLHE"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 7, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, "FIM DO JOGO", C_ACC);
    panel_line(1, end_reason == 2 ? "TEMPO!"
                                  : "ERROS!",
               C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PALAVRAS ", kills_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_level(void)
{
    generate_puzzle();
    errors_no = 0;
    time_left = tempo_secs();
    sec_timer = 0;
    prev_input = 15;
    repeat_timer = 0;
    set_msg("");
    game_state = 2;
    draw_field_full();
}

static void setup_game(void)
{
    games++;
    score = 0;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    shots_no = 0;
    clues_no = 0;
    end_reason = 0;
    max_errors = MAX_ERRORS;
    setup_level();
}

static void game_over(int reason)
{
    end_reason = reason;
    deaths++;
    game_state = 5;
    draw_game_over();
    sync_score();
}

static void level_won(void)
{
    int bonus;
    bonus = 50;
    if (tempo_opt < 2)
        bonus += time_left / 2;
    score += (unsigned int)bonus;
    sfx_fanfare();
    set_msg("NIVEL! M SEGUE");
    game_state = 4;
    draw_grid_full();
    panel_line(5, "COMPLETO", C_ACC);
    panel_line(6, "M SEGUE", C_TXT);
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void word_error(void)
{
    errors_no++;
    if (score >= 5)
        score -= 5;
    else
        score = 0;
    if (tempo_opt < 2) {
        time_left -= 10;
        if (time_left < 0)
            time_left = 0;
    }
    sfx_bad();
    set_msg("ERRADA");
    if (errors_no >= MAX_ERRORS) {
        game_over(1);
        return;
    }
    if (tempo_opt < 2 && time_left <= 0) {
        game_over(2);
        return;
    }
    draw_hud();
    sync_score();
}

/* confere as palavras que passam pela casa
 * (cx,cy) depois de escrever/apagar letra */
static void check_words_at(int cx, int cy)
{
    unsigned char i, k;
    int x, y, full, right;
    for (i = 0; i < words_no; i++) {
        if (w_found[i] || !word_has(i, cx, cy))
            continue;
        full = 1;
        right = 1;
        x = w_x[i];
        y = w_y[i];
        for (k = 0; k < w_len[i]; k++) {
            int idx;
            idx = y * GRID_W + x;
            if (!player_cells[idx])
                full = 0;
            else if (player_cells[idx]
                     != grid_cells[idx])
                right = 0;
            x += w_dx[i];
            y += w_dy[i];
        }
        if (!full) {
            w_wrong[i] = 0;
            continue;
        }
        if (right) {
            w_found[i] = 1;
            found_no++;
            kills_no++;
            score += (unsigned int)(10 * w_len[i]);
            x = w_x[i];
            y = w_y[i];
            for (k = 0; k < w_len[i]; k++) {
                found_cells[y * GRID_W + x] = 1;
                x += w_dx[i];
                y += w_dy[i];
            }
            sfx_flag();
            set_msg("ACERTOU!");
            redraw_word(i);
            if (found_no >= words_no) {
                level_won();
                return;
            }
            draw_clue();
            draw_hud();
            sync_score();
        } else if (!w_wrong[i]) {
            w_wrong[i] = 1;
            shots_no++;
            word_error();
            if (game_state != 2)
                return;
        }
    }
}

static int locked_at(int idx)
{
    return given_cells[idx] || found_cells[idx];
}

static void set_cursor(int nx, int ny)
{
    int ox, oy, ow;
    ox = cell_x;
    oy = cell_y;
    ow = cur_wi;
    cell_x = nx;
    cell_y = ny;
    cur_wi = word_at_cursor();
    redraw_word(ow);
    redraw_word(cur_wi);
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    draw_clue();
    sync_score();
}

/* avanca o cursor na direcao da palavra,
 * pulando casas travadas (dadas/achadas) */
static void advance_cursor(void)
{
    int dx, dy, nx, ny;
    unsigned char guard;
    dx = dir_mode == 0 ? 1 : 0;
    dy = dir_mode == 0 ? 0 : 1;
    nx = cell_x;
    ny = cell_y;
    for (guard = 0; guard < GRID_W; guard++) {
        nx += dx;
        ny += dy;
        if (nx >= GRID_W || ny >= GRID_H)
            return;
        if (!grid_cells[ny * GRID_W + nx])
            return;
        if (!locked_at(ny * GRID_W + nx))
            break;
    }
    if (nx < GRID_W && ny < GRID_H
        && grid_cells[ny * GRID_W + nx]
        && !locked_at(ny * GRID_W + nx))
        set_cursor(nx, ny);
}

static void type_letter(char ch)
{
    int idx;
    idx = cell_y * GRID_W + cell_x;
    if (!grid_cells[idx]) {
        set_msg("PRETA");
        draw_hud();
        return;
    }
    if (locked_at(idx)) {
        set_msg("TRAVADA");
        draw_hud();
        advance_cursor();
        return;
    }
    player_cells[idx] = ch;
    sfx_ok();
    draw_cell(cell_x, cell_y);
    check_words_at(cell_x, cell_y);
    if (game_state != 2)
        return;
    advance_cursor();
    draw_hud();
    sync_score();
}

static void erase_letter(void)
{
    int idx, dx, dy;
    idx = cell_y * GRID_W + cell_x;
    if (grid_cells[idx] && !locked_at(idx)
        && player_cells[idx]) {
        player_cells[idx] = 0;
        draw_cell(cell_x, cell_y);
        check_words_at(cell_x, cell_y);
        draw_hud();
        sync_score();
        return;
    }
    /* casa vazia/travada: volta uma casa */
    dx = dir_mode == 0 ? 1 : 0;
    dy = dir_mode == 0 ? 0 : 1;
    if (cell_x - dx >= 0 && cell_y - dy >= 0
        && grid_cells[(cell_y - dy) * GRID_W
                      + cell_x - dx]) {
        set_cursor(cell_x - dx, cell_y - dy);
        idx = cell_y * GRID_W + cell_x;
        if (!locked_at(idx) && player_cells[idx]) {
            player_cells[idx] = 0;
            draw_cell(cell_x, cell_y);
            check_words_at(cell_x, cell_y);
        }
        draw_hud();
        sync_score();
    }
}

static void reveal_letter(void)
{
    int idx;
    idx = cell_y * GRID_W + cell_x;
    if (diff_opt == 2 || !grid_cells[idx]
        || locked_at(idx)
        || player_cells[idx] == grid_cells[idx]) {
        set_msg(diff_opt == 2 ? "SEM AJUDA"
                              : "NADA");
        draw_hud();
        return;
    }
    if (score >= 20)
        score -= 20;
    else
        score = 0;
    clues_no++;
    player_cells[idx] = grid_cells[idx];
    given_cells[idx] = 1;
    sfx_flag();
    set_msg("REVELADA");
    draw_cell(cell_x, cell_y);
    check_words_at(cell_x, cell_y);
    if (game_state != 2)
        return;
    draw_hud();
    sync_score();
}

/* seletor de letra do joystick: gira a
 * letra da casa atual (vazia -> A/Z) */
static void joy_cycle(int step)
{
    int idx;
    char ch;
    idx = cell_y * GRID_W + cell_x;
    if (!grid_cells[idx] || locked_at(idx))
        return;
    ch = player_cells[idx];
    if (!ch)
        ch = step > 0 ? 'A' : 'Z';
    else {
        ch = (char)(ch + step);
        if (ch > 'Z') ch = 'A';
        if (ch < 'A') ch = 'Z';
    }
    player_cells[idx] = ch;
    sfx_ok();
    draw_cell(cell_x, cell_y);
    sync_score();
}

static void joy_confirm(void)
{
    int idx;
    idx = cell_y * GRID_W + cell_x;
    edit_mode = 0;
    if (grid_cells[idx] && player_cells[idx]
        && !locked_at(idx)) {
        check_words_at(cell_x, cell_y);
        if (game_state != 2)
            return;
        advance_cursor();
    }
    set_msg("");
    draw_hud();
    sync_score();
}

static void move_cursor(int dx, int dy)
{
    int nx, ny;
    nx = cell_x + dx;
    ny = cell_y + dy;
    if (nx < 0) nx = 0;
    if (nx >= GRID_W) nx = GRID_W - 1;
    if (ny < 0) ny = 0;
    if (ny >= GRID_H) ny = GRID_H - 1;
    if (nx == cell_x && ny == cell_y)
        return;
    if (dx != 0)
        if (dy != 0)
        dir_mode = 1;
    set_cursor(nx, ny);
}

static void toggle_dir(void)
{
    dir_mode = dir_mode ? 0 : 1;
    cur_wi = word_at_cursor();
    draw_grid_full();
    draw_clue();
}

static void play_frame(int input)
{
    int dx, dy, fresh;
    dx = 0; dy = 0;
    if (!edit_mode) {
        if (input & MOVE_LEFT) dx = -1;
        if (input & MOVE_RIGHT) dx = 1;
        if (input & MOVE_UP) dy = -1;
        if (input & MOVE_DOWN) dy = 1;
    }
    fresh = input & ~prev_input;
    if ((fresh & 15) && !edit_mode) {
        move_cursor(dx, dy);
        repeat_timer = 0;
    } else if ((input & 15) && !edit_mode) {
        repeat_timer++;
        if (repeat_timer >= 14) {
            move_cursor(dx, dy);
            repeat_timer = 8;
        }
    } else
        repeat_timer = 0;
    prev_input = input;
    blink_no++;
    if ((blink_no & 31) == 0
        || (blink_no & 31) == 16)
        draw_cell(cell_x, cell_y);
    if (tempo_opt < 2) {
        sec_timer++;
        if (sec_timer >= 30) {
            sec_timer = 0;
            time_left--;
            if (time_left <= 0) {
                time_left = 0;
                game_over(2);
                return;
            }
            draw_hud();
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
    round_no = 11601;
    hi_score = 0;
    lives = MAX_ERRORS;
    level_no = 1;
    diff_opt = 1;
    words_opt = 0;
    tempo_opt = 1;
    cur_wi = -1;
    max_errors = MAX_ERRORS;
    time_left = 360;
    prev_input = 15;
    scopy(cur_word, "GATO");
    word_len = 4;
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
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                if (++diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                if (++words_opt > 4) words_opt = 0;
                players_mode = words_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                if (++tempo_opt > 2) tempo_opt = 0;
                lines_valid = 0;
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
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if (ev_char == '9') {
                    level_no++;
                    setup_level();
                }
            } else if (ev_char == 'M'
                       || ev_char == '[') {
                level_no++;
                setup_level();
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_field_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if (edit_mode) {
                    if (ev_char == 'I')
                        joy_cycle(1);
                    else if (ev_char == 'Q')
                        joy_cycle(-1);
                    else if (ev_char == '9')
                        joy_confirm();
                    play_frame(0);
                } else if (ev_char == '9') {
                    edit_mode = 1;
                    set_msg("GIRE A LETRA");
                    draw_hud();
                    play_frame(0);
                } else
                    play_frame(input);
            } else if (edit_mode) {
                if (ev_char == '\\') {
                    edit_mode = 0;
                    set_msg("");
                    draw_hud();
                    play_frame(0);
                } else if (ev_char == '[') {
                    toggle_dir();
                    play_frame(0);
                } else if (ev_char == ']') {
                    erase_letter();
                    play_frame(0);
                } else if (ev_char >= 'A'
                           && ev_char <= 'Z') {
                    type_letter((char)ev_char);
                    if (game_state == 2)
                        play_frame(0);
                } else
                    play_frame(0);
            } else {
                if (ev_char == '[') {
                    game_state = 3;
                    panel_line(5, "PAUSA", C_ACC);
                    panel_line(6, "ENTER VOLTA",
                               C_TXT);
                } else if (ev_char == '\\') {
                    edit_mode = 1;
                    set_msg("");
                    draw_hud();
                    play_frame(0);
                } else if (ev_char == 'H') {
                    reveal_letter();
                    if (game_state == 2)
                        play_frame(0);
                } else if (ev_char == 'M') {
                    toggle_dir();
                    play_frame(0);
                } else if (ev_char == ']') {
                    erase_letter();
                    play_frame(0);
                } else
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
