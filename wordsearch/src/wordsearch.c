/*
 * WORDSEARCH ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricao
 * publica: "Create a Word Search Puzzle",
 * de Bill McCray, SYNC v1 n6 (nov/dez
 * 1981), programa de caca-palavras 15x11
 * para ZX80, depois convertido para
 * ZX81/TS1000 (Duncan Teague, nov/dez
 * 1986, "Wordsearch: A Comparison between
 * the ZX80 and TS1000", timexsinclair.com,
 * que declara ZX81 equivalente ao TS1000);
 * tambem "Word Search" na ZX-Appeal (verao
 * 1990, antes Puzzle Generator, 1989).
 * Slug wordsearch conferido com grep -i
 * word contra o CATALOGO-ZX81.md e o repo/
 * (455 titulos): ausente dos dois (so
 * sword-of-peace). Recriacao original a
 * partir das descricoes publicas, sem ROM,
 * codigo ou arte copiados. Adaptacoes
 * declaradas: grade 9x10, temas e palavras
 * em pt-BR sem acentos, selecao pelos dois
 * extremos, valores, opcoes e ritmo sao
 * desta conversao. Opcoes no titulo:
 * A dificuldade FACIL/NORMAL/DIFICIL
 * (direcoes das palavras), Z palavras
 * 5/7/9, 2 tempo 120/240/LIVRE. Teclado
 * O/P/A/Z move, M marca; joystick 1
 * direcoes e fogo marca (Q e o baixo do
 * joystick 1). Nao misture os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 115, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (letras pretas
 * sobre fundo branco), SG6 -DSG6 $60 (A/S
 * global, grade e lista em letras de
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
/* ---------------- o jogo: WORDSEARCH ----------------
 * Caca-palavras: grade 9x10 de letras com
 * palavras de um tema escondidas em linha
 * reta (horizontal, vertical e, conforme a
 * dificuldade, diagonais e sentidos
 * invertidos). Mova o cursor ate a primeira
 * letra, marque com M/fogo, va ate a ultima
 * letra e confirme: achou, a palavra fica
 * destacada e riscada da lista. Erro custa
 * 5 pontos, 10 segundos e conta para o
 * limite de 8 erros. Achar todas fecha o
 * nivel com bonus de tempo e traz tema novo.
 * Grade, temas, palavras em pt-BR, valores,
 * opcoes e ritmo sao adaptacao declarada. */
#if defined(SG6)
#define COL_BG     4
#define COL_TXT    1
#define COL_FOUND  0
#define COL_SEL    3
#define COL_CUR    3
#elif defined(MONO)
#define COL_BG     1
#define COL_TXT    0
#define COL_FOUND  0
#define COL_SEL    0
#define COL_CUR    0
#else
#define COL_BG     2
#define COL_TXT    1
#define COL_FOUND  0
#define COL_SEL    3
#define COL_CUR    3
#endif

#define GRID_W 9
#define GRID_H 10
#define MAX_WORDS 9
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
char cur_word[12];
int word_len, errors_no, max_errors;

/* estado proprio do caca-palavras (lido
 * pelo smoke, sem pokes) */
char grid_cells[GRID_W * GRID_H];
unsigned char found_cells[GRID_W * GRID_H];
int w_x[MAX_WORDS], w_y[MAX_WORDS];
int w_dx[MAX_WORDS], w_dy[MAX_WORDS];
int w_len[MAX_WORDS], w_found[MAX_WORDS];
int words_no, found_no, theme_no;
int sel_x, sel_y, sel_active;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};
static const char *const theme_tab[5] = {
    "ANIMAIS", "FRUTAS", "CORES", "ESCOLA",
    "NATUREZA"
};
/* 5 temas x 12 palavras, 3 a 6 letras,
 * pt-BR sem acentos (charset) */
static const char *const word_tab[60] = {
    "GATO", "CAVALO", "PEIXE", "PATO",
    "LOBO", "URSO", "LEAO", "TIGRE",
    "ZEBRA", "MACACO", "COBRA", "CAO",
    "MACA", "PERA", "UVA", "BANANA",
    "MANGA", "LIMAO", "MELAO", "KIWI",
    "FIGO", "AMEIXA", "CAJU", "ABACAXI",
    "AZUL", "VERDE", "PRETO", "BRANCO",
    "ROSA", "CINZA", "OURO", "PRATA",
    "LILAS", "BEGE", "MARROM", "VIOLETA",
    "LIVRO", "LAPIS", "REGUA", "MESA",
    "LOUSA", "PROVA", "AULA", "MAPA",
    "GLOBO", "TINTA", "PAPEL", "CADERNO",
    "FLOR", "ARVORE", "PEDRA", "NUVEM",
    "CHUVA", "VENTO", "TERRA", "FOLHA",
    "LAGO", "RIO", "MAR", "SOL"
};
/* palavras com mais de 6 letras nao entram
 * (ABACAXI, VIOLETA, CADERNO ficam fora
 * pela regra de tamanho na escolha) */

static int diff_opt, words_opt, tempo_opt;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;
static int hud_key_a, hud_key_b;
static int prev_input, repeat_timer, sec_timer;
static int blink_no;
static const char *w_text[MAX_WORDS];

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

static int iabs(int v)
{
    if (v < 0) return -v;
    return v;
}

static int tempo_secs(void)
{
    if (tempo_opt == 0) return 120;
    if (tempo_opt == 1) return 240;
    return 0;                 /* sem tempo */
}

/* ---------------- desenho da grade ----------------
 * CG6/RG6: celula 12x11, letra escala 2,
 * grade x=10..118 y=34..144, lista abaixo.
 * SG6: celula 4x4 elementos, letra de bloco
 * 3x3, grade x=0..36 y=4..44, lista a
 * direita em letras de bloco. */
#ifdef SG6
#define GX 0
#define GY 4
#define CW 4
#define CH 4
#else
#define GX 10
#define GY 34
#define CW 12
#define CH 11
#endif

static int in_selection(int cx, int cy)
{
    int dx, dy, sx, sy, steps, i, x, y;
    if (!sel_active)
        return 0;
    dx = cell_x - sel_x;
    dy = cell_y - sel_y;
    if (dx != 0 && dy != 0 && iabs(dx) != iabs(dy))
        return 0;
    sx = 0; sy = 0;
    if (dx > 0) sx = 1;
    if (dx < 0) sx = -1;
    if (dy > 0) sy = 1;
    if (dy < 0) sy = -1;
    steps = iabs(dx);
    if (iabs(dy) > steps) steps = iabs(dy);
    x = sel_x; y = sel_y;
    for (i = 0; i <= steps; i++) {
        if (x == cx && y == cy)
            return 1;
        x += sx; y += sy;
    }
    return 0;
}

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
    int r, col;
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

static void draw_cell(int cx, int cy)
{
    int idx, x, y;
    unsigned char c;
    char buf[2];
    idx = cy * GRID_W + cx;
    x = GX + cx * CW;
    y = GY + cy * CH;
    c = COL_TXT;
    if (found_cells[idx])
        c = COL_FOUND;
    if (in_selection(cx, cy))
        c = COL_SEL;
    buf[0] = grid_cells[idx];
    buf[1] = 0;
#ifdef SG6
    rect_el(x, y, CW, CH, COL_BG);
    sg_text4(x, y, buf, c);
    if (found_cells[idx])
        rect_el(x + 3, y, 1, 4, COL_FOUND);
    if (in_selection(cx, cy)
        && !(cx == cell_x && cy == cell_y))
        rect_el(x + 3, y, 1, 4, COL_SEL);
    if (cx == cell_x && cy == cell_y
        && game_state == 2 && !(blink_no & 16)) {
        sg_plot_el(x + 3, y, COL_CUR);
        sg_plot_el(x + 3, y + 3, COL_CUR);
        sg_plot_el(x, y + 3, COL_CUR);
    }
    if (sel_active && cx == sel_x && cy == sel_y)
        rect_el(x + 3, y, 1, 4, COL_SEL);
#else
    rect(x, y, CW, CH, COL_BG);
    draw_text_xy(x + 3, y + 1, buf, c, 2);
    if (found_cells[idx])
        rect(x + 2, y + 10, 8, 1, COL_FOUND);
    if (in_selection(cx, cy)
        && !(cx == cell_x && cy == cell_y))
        rect(x + 2, y, 8, 1, COL_SEL);
    if (cx == cell_x && cy == cell_y
        && game_state == 2 && !(blink_no & 16)) {
        rect(x, y, CW, 1, COL_CUR);
        rect(x, y + CH - 1, CW, 1, COL_CUR);
        rect(x, y, 1, CH, COL_CUR);
        rect(x + CW - 1, y, 1, CH, COL_CUR);
    }
    if (sel_active && cx == sel_x && cy == sel_y)
        rect(x, y, 2, 2, COL_SEL);
#endif
}

static void draw_grid_full(void)
{
    int cx, cy;
    for (cy = 0; cy < GRID_H; cy++)
        for (cx = 0; cx < GRID_W; cx++)
            draw_cell(cx, cy);
}

/* redesenha as celulas da linha de selecao
 * entre (ax,ay) e (bx,by), se for reta */
static void redraw_line(int ax, int ay, int bx, int by)
{
    int dx, dy, sx, sy, steps, i, x, y;
    dx = bx - ax;
    dy = by - ay;
    if (dx != 0 && dy != 0 && iabs(dx) != iabs(dy)) {
        draw_cell(ax, ay);
        draw_cell(bx, by);
        return;
    }
    sx = 0; sy = 0;
    if (dx > 0) sx = 1;
    if (dx < 0) sx = -1;
    if (dy > 0) sy = 1;
    if (dy < 0) sy = -1;
    steps = iabs(dx);
    if (iabs(dy) > steps) steps = iabs(dy);
    x = ax; y = ay;
    for (i = 0; i <= steps; i++) {
        draw_cell(x, y);
        x += sx; y += sy;
    }
}

static void draw_word_list(void)
{
    int i, x, y, len;
#ifdef SG6
    for (i = 0; i < MAX_WORDS; i++) {
        y = 4 + i * 4;
        rect_el(37, y, 27, 4, COL_BG);
        if (i < words_no)
            sg_text4(37, y, w_text[i],
                     w_found[i] ? COL_FOUND
                                : COL_TXT);
    }
#else
    rect(0, 146, 128, 28, COL_BG);
    x = 2; y = 148;
    for (i = 0; i < words_no; i++) {
        len = w_len[i];
        if (x + len * 4 > 126) {
            x = 2;
            y += 12;
        }
        draw_text_xy(x, y, w_text[i],
                     w_found[i] ? COL_FOUND : COL_TXT,
                     1);
        if (w_found[i])
            rect(x, y + 2, len * 4 - 1, 1,
                 COL_FOUND);
        x += (len + 1) * 4;
    }
#endif
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    round_no = 11500 + level_no;
    lives = MAX_ERRORS - errors_no;
    hits_no = found_no;
    quota_no = words_no;
    treasure_left = words_no - found_no;
    treasure_got = kills_no;
    clues_no = theme_no;
    enemy_no = words_no - found_no;
    guard_no = sel_active;
    target_x = -1;
    target_y = -1;
    exit_x = -1;
    exit_y = -1;
    for (i = 0; i < words_no; i++) {
        if (!w_found[i]) {
            target_x = w_x[i];
            target_y = w_y[i];
            exit_x = w_x[i] + w_dx[i] * (w_len[i] - 1);
            exit_y = w_y[i] + w_dy[i] * (w_len[i] - 1);
            break;
        }
    }
    exit_open = (found_no >= words_no) ? 1 : 0;
    timer_no = tempo_opt;
    lamp_left = words_opt;
    speed_no = diff_opt;
    phase_no = deaths;
    facing_no = sel_active;
    dist_no = shots_no;
    cell_x = cell_x;
    player_x = cell_x;
    player_y = cell_y;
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

static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + level_no * 17
         + time_left;
    kb = errors_no * 1000 + msg_id * 10
         + found_no * 100 + theme_no;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    if (tempo_opt < 2)
        pair(buf, " T", time_left);
    pair(buf, " E", errors_no);
    draw_line_cached(0, 0, buf, C_TXT);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, theme_tab[theme_no],
                         C_ACC);
#else
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    if (tempo_opt < 2)
        pair(buf, " T", time_left);
    pair(buf, " ER", errors_no);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, theme_tab[theme_no]);
    pair(buf, " ", found_no);
    pair(buf, "/", words_no);
    pair(buf, " N", level_no);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, "ACHE PALAVRAS",
                         C_TXT);
#endif
    lines_valid = 1;
}

static void draw_field_full(void)
{
    clear_screen();
    draw_grid_full();
    draw_word_list();
    lines_valid = 0;
    draw_hud();
    sync_score();
}

/* ---------------- geracao do quebra-cabeca ------- */

static int dir_count(void)
{
    if (diff_opt == 0) return 2;
    if (diff_opt == 1) return 4;
    return 8;
}

static void dir_of(int d, int *dx, int *dy)
{
    /* 0=E 1=S 2=SE 3=NE 4=O 5=N 6=SO 7=NO */
    static const int tab[8][2] = {
        {1, 0}, {0, 1}, {1, 1}, {1, -1},
        {-1, 0}, {0, -1}, {-1, 1}, {-1, -1}
    };
    *dx = tab[d][0];
    *dy = tab[d][1];
}

static int try_place(int wi)
{
    int tries, d, dx, dy, x, y, i, ex, ey, ok;
    const char *w;
    w = w_text[wi];
    for (tries = 0; tries < 300; tries++) {
        d = rng_next(dir_count());
        dir_of(d, &dx, &dy);
        x = rng_next(GRID_W);
        y = rng_next(GRID_H);
        ex = x + dx * (w_len[wi] - 1);
        ey = y + dy * (w_len[wi] - 1);
        if (ex < 0 || ex >= GRID_W
            || ey < 0 || ey >= GRID_H)
            continue;
        ok = 1;
        for (i = 0; i < w_len[wi]; i++) {
            char cell;
            cell = grid_cells[(y + dy * i) * GRID_W
                              + x + dx * i];
            if (cell != 0 && cell != w[i]) {
                ok = 0;
                break;
            }
        }
        if (!ok)
            continue;
        for (i = 0; i < w_len[wi]; i++)
            grid_cells[(y + dy * i) * GRID_W
                       + x + dx * i] = w[i];
        w_x[wi] = x;
        w_y[wi] = y;
        w_dx[wi] = dx;
        w_dy[wi] = dy;
        return 1;
    }
    return 0;
}

static void generate_puzzle(void)
{
    static const char fill[] =
        "AEIOUAEIOUBCDFGLMNPRSTV";
    int i, j, idx, restart, ok, tmp;
    const char *tw;
    theme_no = (level_no - 1) % 5;
    words_no = 5 + words_opt * 2;
    /* escolhe palavras distintas do tema,
     * com 3 a 6 letras */
    for (i = 0; i < words_no; i++) {
        for (;;) {
            idx = theme_no * 12 + rng_next(12);
            tw = word_tab[idx];
            if (slen(tw) > 6)
                continue;
            ok = 1;
            for (j = 0; j < i; j++)
                if (w_text[j] == tw)
                    ok = 0;
            if (ok)
                break;
        }
        w_text[i] = tw;
        w_len[i] = slen(tw);
        w_found[i] = 0;
    }
    /* mais longas primeiro (colocacao) */
    for (i = 0; i < words_no; i++)
        for (j = i + 1; j < words_no; j++)
            if (w_len[j] > w_len[i]) {
                tw = w_text[i];
                w_text[i] = w_text[j];
                w_text[j] = tw;
                tmp = w_len[i];
                w_len[i] = w_len[j];
                w_len[j] = tmp;
            }
    for (restart = 0; restart < 20; restart++) {
        for (i = 0; i < GRID_W * GRID_H; i++) {
            grid_cells[i] = 0;
            found_cells[i] = 0;
        }
        ok = 1;
        for (i = 0; i < words_no; i++)
            if (!try_place(i)) {
                ok = 0;
                break;
            }
        if (ok)
            break;
    }
    if (!ok) {
        /* reserva garantida: uma palavra por
         * linha, da esquerda para a direita */
        for (i = 0; i < GRID_W * GRID_H; i++) {
            grid_cells[i] = 0;
            found_cells[i] = 0;
        }
        for (i = 0; i < words_no; i++) {
            w_x[i] = 0;
            w_y[i] = i;
            w_dx[i] = 1;
            w_dy[i] = 0;
            for (j = 0; j < w_len[i]; j++)
                grid_cells[i * GRID_W + j] =
                    w_text[i][j];
        }
    }
    for (i = 0; i < GRID_W * GRID_H; i++)
        if (grid_cells[i] == 0)
            grid_cells[i] = fill[rng_next(23)];
    found_no = 0;
    scopy(cur_word, w_text[0]);
    word_len = w_len[0];
}

/* ---------------- telas ---------------- */

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "ACHE PALAVRAS"
    };
    int i;
    clear_screen();
    panel_line(0, "WORDSEARCH", C_ACC);
    panel_line(1, "CACAPALAVRAS", C_TXT);
    /* grade decorativa com GATO destacado */
    {
        static const char *const deco[4] = {
            "GATOX", "XPEIX", "LOBOZ", "MACA"
        };
        int r;
        for (r = 0; r < 4; r++) {
#ifdef SG6
            sg_text4(22, 9 + r * 5, deco[r],
                     r == 0 ? COL_FOUND : COL_TXT);
#else
            draw_text_xy(34, 44 + r * 16, deco[r],
                         r == 0 ? COL_FOUND : COL_TXT,
                         2);
#endif
        }
    }
    for (i = 0; i < 1; i++)
        ;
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
    scat(buf, "Z PALAVRAS ");
    pair(buf, "", 5 + words_opt * 2);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 TEMPO ");
    if (tempo_opt == 0) scat(buf, "120");
    else if (tempo_opt == 1) scat(buf, "240");
    else scat(buf, "LIVRE");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "ACHE AS PALAVRAS",
        "DA LISTA NA GRADE",
        "MARQUE A PRIMEIRA",
        "E A ULTIMA LETRA",
        "ERRO CUSTA TEMPO",
        "OPAZ M MARCA",
        "JOY FOGO MARCA"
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
    panel_line(1, end_reason == 2 ? "TEMPO ESGOTADO"
                                  : "MUITOS ERROS",
               C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ACHADAS ", kills_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_level(void)
{
    generate_puzzle();
    cell_x = 0;
    cell_y = 0;
    sel_active = 0;
    sel_x = 0;
    sel_y = 0;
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
    end_reason = 0;
    max_errors = MAX_ERRORS;
    rng_state = (unsigned int)(34567 + frame_no * 41);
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
    panel_line(5, "NIVEL COMPLETO", C_ACC);
    panel_line(6, "M SEGUE", C_TXT);
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void selection_error(const char *why)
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
    set_msg(why);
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

static void confirm_selection(void)
{
    int i, ex, ey, dx, dy, len, sx, sy, x, y;
    if (!sel_active) {
        sel_active = 1;
        sel_x = cell_x;
        sel_y = cell_y;
        sfx_ok();
        set_msg("ESCOLHA O FIM");
        draw_cell(cell_x, cell_y);
        draw_hud();
        sync_score();
        return;
    }
    if (cell_x == sel_x && cell_y == sel_y) {
        sel_active = 0;
        set_msg("");
        draw_cell(cell_x, cell_y);
        draw_hud();
        sync_score();
        return;
    }
    shots_no++;
    dx = cell_x - sel_x;
    dy = cell_y - sel_y;
    len = iabs(dx);
    if (iabs(dy) > len) len = iabs(dy);
    len++;
    if ((dx != 0 && dy != 0 && iabs(dx) != iabs(dy))
        || len < 3) {
        redraw_line(sel_x, sel_y, cell_x, cell_y);
        sel_active = 0;
        redraw_line(sel_x, sel_y, cell_x, cell_y);
        selection_error("LINHA RETA 3+");
        return;
    }
    for (i = 0; i < words_no; i++) {
        if (w_found[i])
            continue;
        ex = w_x[i] + w_dx[i] * (w_len[i] - 1);
        ey = w_y[i] + w_dy[i] * (w_len[i] - 1);
        if ((sel_x == w_x[i] && sel_y == w_y[i]
             && cell_x == ex && cell_y == ey)
            || (sel_x == ex && sel_y == ey
                && cell_x == w_x[i]
                && cell_y == w_y[i])) {
            /* achou */
            w_found[i] = 1;
            found_no++;
            kills_no++;
            score += (unsigned int)(10 * w_len[i]);
            sx = w_dx[i];
            sy = w_dy[i];
            x = w_x[i];
            y = w_y[i];
            {
                int k;
                for (k = 0; k < w_len[i]; k++) {
                    found_cells[y * GRID_W + x]++;
                    x += sx;
                    y += sy;
                }
            }
            sel_active = 0;
            sfx_flag();
            set_msg("ACHOU!");
            redraw_line(w_x[i], w_y[i], ex, ey);
            draw_cell(cell_x, cell_y);
            draw_word_list();
            if (found_no >= words_no) {
                level_won();
                return;
            }
            draw_hud();
            sync_score();
            return;
        }
    }
    redraw_line(sel_x, sel_y, cell_x, cell_y);
    sel_active = 0;
    redraw_line(sel_x, sel_y, cell_x, cell_y);
    selection_error("NAO ACHOU");
}

static void move_cursor(int dx, int dy)
{
    int ox, oy, nx, ny;
    ox = cell_x;
    oy = cell_y;
    nx = cell_x + dx;
    ny = cell_y + dy;
    if (nx < 0) nx = 0;
    if (nx >= GRID_W) nx = GRID_W - 1;
    if (ny < 0) ny = 0;
    if (ny >= GRID_H) ny = GRID_H - 1;
    if (nx == ox && ny == oy)
        return;
    cell_x = nx;
    cell_y = ny;
    if (sel_active) {
        redraw_line(sel_x, sel_y, ox, oy);
        redraw_line(sel_x, sel_y, nx, ny);
    } else {
        draw_cell(ox, oy);
        draw_cell(nx, ny);
    }
    sync_score();
}

static void play_frame(int input)
{
    int dx, dy, fresh;
    dx = 0; dy = 0;
    if (input & MOVE_LEFT) dx = -1;
    if (input & MOVE_RIGHT) dx = 1;
    if (input & MOVE_UP) dy = -1;
    if (input & MOVE_DOWN) dy = 1;
    fresh = input & ~prev_input;
    if (fresh & 15) {
        move_cursor(dx, dy);
        repeat_timer = 0;
    } else if (input & 15) {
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
    round_no = 11501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = MAX_ERRORS;
    level_no = 1;
    diff_opt = 1;
    words_opt = 1;
    tempo_opt = 1;
    cell_x = 0;
    cell_y = 0;
    sel_active = 0;
    words_no = 0;
    found_no = 0;
    theme_no = 0;
    errors_no = 0;
    max_errors = MAX_ERRORS;
    time_left = 240;
    prev_input = 15;
    blink_no = 0;
    rng_state = 23456;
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
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                words_opt++;
                if (words_opt > 2) words_opt = 0;
                players_mode = words_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                tempo_opt++;
                if (tempo_opt > 2) tempo_opt = 0;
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
            if (ev_char == '['
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA",
                           C_TXT);
            } else if (control_joystick_mode
                       ? ev_char == '9'
                       : (ev_char == 'M'
                          || ev_char == '\\')) {
                confirm_selection();
                if (game_state == 2)
                    play_frame(input);
            } else if (ev_char == 'T'
                       && !control_joystick_mode
                       && sel_active) {
                redraw_line(sel_x, sel_y,
                            cell_x, cell_y);
                sel_active = 0;
                set_msg("");
                redraw_line(sel_x, sel_y,
                            cell_x, cell_y);
                draw_hud();
            } else
                play_frame(input);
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
