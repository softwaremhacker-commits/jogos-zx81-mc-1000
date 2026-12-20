/*
 * DOT GRID ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricoes
 * publicas: a lista NVG/World of Spectrum
 * dos snaps ZX81 registra "Dot Grid. Plot
 * grid of dots. ZX81" no arquivo
 * dotgame.p, e o INDEX da biblioteca
 * TSLIB no NVG descreve DOTGAME.P como
 * "'just for kicks' piece of programming".
 * Editora e ano nao constam dessas
 * descricoes (a data de 1994 e do arquivo
 * do acervo, nao do lancamento). Titulo e
 * slug dot-grid conferidos com grep -i
 * contra o CATALOGO-ZX81.md e o repo/
 * (446 titulos): ausentes dos dois.
 * Recriacao original a partir da descricao
 * publica, sem ROM, codigo ou arte
 * copiados. Adaptacao declarada: a grade
 * de pontos vira o jogo classico de
 * pontos e caixas (ligar dois pontos
 * vizinhos, fechar a caixa vale ponto e
 * joga de novo), contra o computador ou
 * a dois, com opcoes, valores e ritmo
 * desta conversao.
 * Opcoes no titulo: A dificuldade do
 * computador FACIL/NORMAL/DIFICIL, Z
 * adversario CPU/2 JOGADORES, 2 grade
 * 4X4/5X5 caixas.
 * Teclado O/P/A/Z move o cursor e M ou
 * espaco liga o segmento; joystick 1
 * direcoes e fogo liga (Q e o baixo do
 * joystick 1). Nao misture os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 113, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, painel em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos, sem
 * indexar vetor unsigned char com char
 * sinalizado.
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

/* ---------------- o jogo: DOT GRID ----------------
 * Grade de pontos: ligue dois pontos
 * vizinhos com um segmento; quem fecha
 * o quarto lado de uma caixa fica com
 * ela e joga de novo. Vence quem tiver
 * mais caixas no fim. Contra o
 * computador (tres dificuldades) ou a
 * dois no mesmo controle, alternando.
 * O cursor anda pela rede de pontos,
 * segmentos e centros; M/espaco ou o
 * fogo liga o segmento sob o cursor.
 * Adaptacao declarada no cabecalho. */
#if defined(SG6)
#define COL_BG     4
#define COL_DOT    1
#define COL_P1     0
#define COL_P2     3
#define COL_CUR    1
#define COL_LET1   1
#define COL_LET2   1
#elif defined(MONO)
#define COL_BG     1
#define COL_DOT    0
#define COL_P1     0
#define COL_P2     0
#define COL_CUR    0
#define COL_LET1   1
#define COL_LET2   0
#else
#define COL_BG     2
#define COL_DOT    1
#define COL_P1     0
#define COL_P2     3
#define COL_CUR    1
#define COL_LET1   1
#define COL_LET2   1
#endif

#define MAXN 5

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
int treasure_x[1], treasure_y[1];
unsigned char treasure_state[1];
int guard_x[8], guard_y[8];
unsigned char guard_state[8];
unsigned char guard_speed[8];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[12];
int word_len, errors_no, max_errors;
int grid_opt, boxes_p1, boxes_p2, edges_left;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};

static int diff_opt;
static int cur_cx, cur_cy, blink_phase, cpu_timer;
static unsigned int lock_until;
static int wait_release;
static int fire_prev;
static unsigned int rng_state;
static unsigned char h_edge[30];  /* (MAXN+1)*MAXN */
static unsigned char v_edge[30];
static unsigned char box_owner[25];
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;
static int hud_key_a, hud_key_b;

static int board_n(void)
{
    return grid_opt ? 5 : 4;
}

static int board_sp(void)
{
    return grid_opt ? 19 : 24;
}

#define BX0 16
#define BY0 40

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

/* dono do segmento na rede (cx,cy): 0 livre,
 * 1 jogador 1, 2 jogador 2/cpu; -1 nao e
 * segmento (ponto ou centro) */
static int edge_owner_at(int cx, int cy)
{
    int n;
    n = board_n();
    if ((cx & 1) && !(cy & 1))
        return h_edge[(cy >> 1) * MAXN + (cx >> 1)];
    if (!(cx & 1) && (cy & 1))
        return v_edge[(cy >> 1) * (MAXN + 1) + (cx >> 1)];
    (void)n;
    return -1;
}

static void edge_set_at(int cx, int cy, int owner)
{
    if ((cx & 1) && !(cy & 1))
        h_edge[(cy >> 1) * MAXN + (cx >> 1)] =
            (unsigned char)owner;
    else if (!(cx & 1) && (cy & 1))
        v_edge[(cy >> 1) * (MAXN + 1) + (cx >> 1)] =
            (unsigned char)owner;
}

static int box_sides(int bx, int by)
{
    int n;
    n = 0;
    if (h_edge[by * MAXN + bx]) n++;
    if (h_edge[(by + 1) * MAXN + bx]) n++;
    if (v_edge[by * (MAXN + 1) + bx]) n++;
    if (v_edge[by * (MAXN + 1) + bx + 1]) n++;
    return n;
}

static int total_edges(void)
{
    int n;
    n = board_n();
    return 2 * n * (n + 1);
}

static void sync_score(void)
{
    int n;
    n = board_n();
    score = (unsigned int)(boxes_p1 * 10);
    if (score > hi_score)
        hi_score = score;
    round_no = 11300 + level_no;
    kills_no = boxes_p1;
    hits_no = boxes_p1;
    enemy_no = boxes_p2;
    deaths = boxes_p2;
    guard_no = boxes_p2;
    quota_no = n * n;
    lives = quota_no - boxes_p1 - boxes_p2;
    bullet_no = shots_no;
    treasure_left = edges_left;
    treasure_got = boxes_p1;
    target_x = cur_cx;
    target_y = cur_cy;
    cell_x = cur_cx;
    cell_y = cur_cy;
    exit_x = cur_cx;
    exit_y = cur_cy;
    exit_open = 1;
    phase_no = cur_player;
    player_x = BX0 + (cur_cx * board_sp()) / 2;
    player_y = BY0 + (cur_cy * board_sp()) / 2;
    time_left = cpu_timer;
    timer_no = cpu_timer;
    lamp_left = grid_opt;
    speed_no = diff_opt;
    facing_no = players_mode;
    dist_no = edges_left;
    max_errors = quota_no;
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
    ka = boxes_p1 * 131 + boxes_p2 * 17 + cur_player;
    kb = msg_id * 10 + diff_opt + players_mode * 100
        + grid_opt * 1000 + edges_left;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    if (players_mode) {
        pair(buf, "J1 ", boxes_p1);
        pair(buf, " J2 ", boxes_p2);
    } else {
        pair(buf, "VOCE ", boxes_p1);
        pair(buf, " CPU ", boxes_p2);
    }
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    if (players_mode)
        scat(buf, "2 JOG");
    else
        scat(buf, mode_tab[diff_opt]);
    pair(buf, " ", board_n());
    scat(buf, "X");
    pair(buf, "", board_n());
    if (cur_player == 0)
        scat(buf, players_mode ? " J1" : " VOCE");
    else
        scat(buf, players_mode ? " J2" : " CPU");
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
#ifdef SG6
        draw_line_cached(2, 11, "", C_TXT);
#else
        draw_line_cached(2, 11, "FECHE AS CAIXAS",
                         C_TXT);
#endif
    lines_valid = 1;
}

static void draw_dot(int cx, int cy)
{
    int x, y;
    x = BX0 + (cx >> 1) * board_sp();
    y = BY0 + (cy >> 1) * board_sp();
    box_log(x - 2, y - 2, 5, 5, COL_DOT);
}

static void draw_box_cell(int bx, int by)
{
    int x, y, sp, owner;
    sp = board_sp();
    x = BX0 + bx * sp;
    y = BY0 + by * sp;
    owner = box_owner[by * MAXN + bx];
    if (!owner) {
        box_log(x + 3, y + 3, sp - 5, sp - 5, COL_BG);
        return;
    }
#ifdef MONO
    if (owner == 1) {
        box_log(x + 3, y + 3, sp - 5, sp - 5, 0);
        draw_text_xy(x + sp / 2 - 3, y + sp / 2 - 5,
                     "1", COL_LET1, 2);
    } else {
        box_log(x + 3, y + 3, sp - 5, sp - 5, 1);
        draw_text_xy(x + sp / 2 - 3, y + sp / 2 - 5,
                     "2", COL_LET2, 2);
    }
#elif defined(SG6)
    box_log(x + 3, y + 3, sp - 5, sp - 5,
            owner == 1 ? COL_P1 : COL_P2);
#else
    box_log(x + 3, y + 3, sp - 5, sp - 5,
            owner == 1 ? COL_P1 : COL_P2);
    draw_text_xy(x + sp / 2 - 3, y + sp / 2 - 5,
                 owner == 1 ? "1" : "2",
                 owner == 1 ? COL_LET1 : COL_LET2, 2);
#endif
}

/* desenha a casa da rede (ponto, segmento
 * ou centro) no estado atual, sem cursor */
static void draw_slot(int cx, int cy)
{
    int sp, x, y, owner;
    sp = board_sp();
    if (!(cx & 1) && !(cy & 1)) {
        draw_dot(cx, cy);
        return;
    }
    if ((cx & 1) && (cy & 1)) {
        draw_box_cell(cx >> 1, cy >> 1);
        return;
    }
    owner = edge_owner_at(cx, cy);
    if ((cx & 1)) {          /* horizontal */
        x = BX0 + (cx >> 1) * sp;
        y = BY0 + (cy >> 1) * sp;
        if (owner)
            box_log(x, y - 1, sp, 3,
                    owner == 1 ? COL_P1 : COL_P2);
        else
            box_log(x, y - 2, sp, 5, COL_BG);
        draw_dot(cx - 1, cy);
        draw_dot(cx + 1, cy);
    } else {                 /* vertical */
        x = BX0 + (cx >> 1) * sp;
        y = BY0 + (cy >> 1) * sp;
        if (owner)
            box_log(x - 1, y, 3, sp,
                    owner == 1 ? COL_P1 : COL_P2);
        else
            box_log(x - 2, y, 5, sp, COL_BG);
        draw_dot(cx, cy - 1);
        draw_dot(cx, cy + 1);
    }
}

static void draw_cursor(void)
{
    int sp, x, y;
    sp = board_sp();
    x = BX0 + (cur_cx * sp) / 2;
    y = BY0 + (cur_cy * sp) / 2;
    if ((cur_cx & 1) && !(cur_cy & 1)) {
        box_log(x - sp / 2, y - 2, sp, 5, COL_CUR);
        draw_dot(cur_cx - 1, cur_cy);
        draw_dot(cur_cx + 1, cur_cy);
    } else if (!(cur_cx & 1) && (cur_cy & 1)) {
        box_log(x - 2, y - sp / 2, 5, sp, COL_CUR);
        draw_dot(cur_cx, cur_cy - 1);
        draw_dot(cur_cx, cur_cy + 1);
    } else if (!(cur_cx & 1) && !(cur_cy & 1)) {
        box_log(x - 4, y - 4, 9, 3, COL_CUR);
        box_log(x - 4, y + 2, 9, 3, COL_CUR);
        draw_dot(cur_cx, cur_cy);
    } else {
        box_log(x - sp / 2 + 3, y - sp / 2 + 3,
                sp - 5, 3, COL_CUR);
        box_log(x - sp / 2 + 3, y + sp / 2 - 5,
                sp - 5, 3, COL_CUR);
    }
}

static void draw_board_full(void)
{
    int cx, cy, n;
    n = board_n();
    clear_screen();
    for (cy = 0; cy <= 2 * n; cy++)
        for (cx = 0; cx <= 2 * n; cx++)
            draw_slot(cx, cy);
    draw_cursor();
    blink_phase = 1;
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "FECHE AS CAIXAS"
    };
    int i, j;
    clear_screen();
    panel_line(0, "DOT GRID", C_ACC);
    panel_line(1, "PONTOS E CAIXAS", C_TXT);
    /* grade de pontos de enfeite, com duas
     * caixas fechadas */
    for (j = 0; j < 4; j++)
        for (i = 0; i < 5; i++)
            box_log(28 + i * 18 - 2, 44 + j * 18 - 2,
                    5, 5, COL_DOT);
    box_log(28, 43, 18, 3, COL_P1);
    box_log(27, 44, 3, 18, COL_P1);
    box_log(28, 61, 18, 3, COL_P1);
    box_log(45, 44, 3, 18, COL_P1);
    box_log(31, 47, 13, 13, COL_P1);
    box_log(64, 61, 18, 3, COL_P2);
    box_log(63, 62, 3, 18, COL_P2);
    box_log(64, 79, 18, 3, COL_P2);
    box_log(81, 62, 3, 18, COL_P2);
    box_log(67, 65, 13, 13, COL_P2);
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
    scat(buf, players_mode ? "2 JOGADORES" : "CONTRA CPU");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 GRADE ");
    pair(buf, "", board_n());
    scat(buf, "X");
    pair(buf, "", board_n());
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "LIGUE DOIS PONTOS",
        "VIZINHOS COM UM",
        "SEGMENTO. FECHAR",
        "A CAIXA VALE PONTO",
        "E JOGA DE NOVO",
        "OPAZ M LIGA",
        "JOY FOGO LIGA"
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
    if (boxes_p1 > boxes_p2)
        panel_line(2, players_mode ?
                   "JOGADOR 1 VENCE" : "VOCE VENCEU",
                   C_TXT);
    else if (boxes_p2 > boxes_p1)
        panel_line(2, players_mode ?
                   "JOGADOR 2 VENCE" : "CPU VENCEU",
                   C_TXT);
    else
        panel_line(2, "EMPATE", C_TXT);
    buf[0] = 0;
    pair(buf, players_mode ? "J1 " : "VOCE ", boxes_p1);
    pair(buf, players_mode ? " J2 " : " CPU ", boxes_p2);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(5, buf, C_TXT);
    panel_line(7, control_joystick_mode ?
                   "FOGO TITULO" : "ENTER TITULO",
                   C_TXT);
}

static void setup_game(void)
{
    int i;
    games++;
    level_no = games;
    boxes_p1 = 0;
    boxes_p2 = 0;
    shots_no = 0;
    errors_no = 0;
    clues_no = 0;
    end_reason = 0;
    cur_player = 0;
    cur_cx = 1;
    cur_cy = 0;
    cpu_timer = 0;
    edges_left = total_edges();
    for (i = 0; i < 30; i++) {
        h_edge[i] = 0;
        v_edge[i] = 0;
    }
    for (i = 0; i < 25; i++)
        box_owner[i] = 0;
    rng_state = (unsigned int)(23456 + frame_no * 41
                               + games * 977);
    set_msg("");
    game_state = 2;
    draw_board_full();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    /* ignora a tecla que fechou a ultima
     * caixa ainda pressionada */
    lock_until = ticks + 180;
    wait_release = 1;
    if (boxes_p1 > boxes_p2)
        sfx_fanfare();
    else
        sfx_boom();
    draw_game_over();
    sync_score();
}

/* liga o segmento (cx,cy) para o jogador
 * da vez; devolve quantas caixas fechou,
 * ou -1 se nao da. Troca a vez se nao
 * fechar caixa. */
static int place_edge(int cx, int cy)
{
    int owner, closed, bx, by, n;
    owner = edge_owner_at(cx, cy);
    if (owner < 0 || owner > 0)
        return -1;
    n = board_n();
    edge_set_at(cx, cy, cur_player + 1);
    shots_no++;
    edges_left--;
    closed = 0;
    if ((cx & 1)) {
        bx = cx >> 1;
        by = (cy >> 1) - 1;
        if (by >= 0 && box_sides(bx, by) == 4) {
            box_owner[by * MAXN + bx] =
                (unsigned char)(cur_player + 1);
            closed++;
            draw_box_cell(bx, by);
        }
        by = cy >> 1;
        if (by < n && box_sides(bx, by) == 4) {
            box_owner[by * MAXN + bx] =
                (unsigned char)(cur_player + 1);
            closed++;
            draw_box_cell(bx, by);
        }
    } else {
        by = cy >> 1;
        bx = (cx >> 1) - 1;
        if (bx >= 0 && box_sides(bx, by) == 4) {
            box_owner[by * MAXN + bx] =
                (unsigned char)(cur_player + 1);
            closed++;
            draw_box_cell(bx, by);
        }
        bx = cx >> 1;
        if (bx < n && box_sides(bx, by) == 4) {
            box_owner[by * MAXN + bx] =
                (unsigned char)(cur_player + 1);
            closed++;
            draw_box_cell(bx, by);
        }
    }
    draw_slot(cx, cy);
    if (closed > 0) {
        if (cur_player == 0)
            boxes_p1 += closed;
        else
            boxes_p2 += closed;
        clues_no += closed;
        sfx_flag();
        set_msg("CAIXA! JOGA DE NOVO");
    } else {
        sfx_ok();
        set_msg("");
        cur_player = cur_player ? 0 : 1;
        if (cur_player == 1 && !players_mode)
            cpu_timer = 22;
    }
    draw_hud();
    sync_score();
    if (boxes_p1 + boxes_p2 >= n * n)
        game_over();
    return closed;
}

static void human_fire(void)
{
    int r;
    r = place_edge(cur_cx, cur_cy);
    if (r < 0) {
        errors_no++;
        sfx_bad();
        if (edge_owner_at(cur_cx, cur_cy) > 0)
            set_msg("JA TEM SEGMENTO");
        else
            set_msg("CURSOR NO SEGMENTO");
        draw_hud();
        sync_score();
        return;
    }
    if (game_state == 2)
        draw_cursor();
}

static void move_cursor(int dx, int dy)
{
    int nx, ny, n;
    n = board_n();
    nx = cur_cx + dx;
    ny = cur_cy + dy;
    if (nx < 0) nx = 0;
    if (nx > 2 * n) nx = 2 * n;
    if (ny < 0) ny = 0;
    if (ny > 2 * n) ny = 2 * n;
    if (nx == cur_cx && ny == cur_cy)
        return;
    draw_slot(cur_cx, cur_cy);
    cur_cx = nx;
    cur_cy = ny;
    blink_phase = 1;
    draw_cursor();
    sync_score();
}

/* caixas vizinhas do segmento (cx,cy):
 * preenche bx/by com ate 2 caixas e
 * devolve quantas sao */
static int edge_boxes(int cx, int cy, int *bx, int *by)
{
    int n, cnt;
    n = board_n();
    cnt = 0;
    if ((cx & 1)) {
        if ((cy >> 1) > 0) {
            bx[cnt] = cx >> 1;
            by[cnt] = (cy >> 1) - 1;
            cnt++;
        }
        if ((cy >> 1) < n) {
            bx[cnt] = cx >> 1;
            by[cnt] = cy >> 1;
            cnt++;
        }
    } else {
        if ((cx >> 1) > 0) {
            bx[cnt] = (cx >> 1) - 1;
            by[cnt] = cy >> 1;
            cnt++;
        }
        if ((cx >> 1) < n) {
            bx[cnt] = cx >> 1;
            by[cnt] = cy >> 1;
            cnt++;
        }
    }
    return cnt;
}

/* classifica o segmento livre: 2 fecha
 * caixa, 1 seguro (nao entrega caixa),
 * 0 entrega; penalty conta caixas que
 * ficariam com 3 lados */
static int edge_class(int cx, int cy, int *penalty)
{
    int bx[2], by[2], cnt, i, sides, cls;
    cnt = edge_boxes(cx, cy, bx, by);
    cls = 1;
    *penalty = 0;
    for (i = 0; i < cnt; i++) {
        sides = box_sides(bx[i], by[i]);
        if (sides == 3)
            cls = 2;
        else if (sides == 2) {
            if (cls == 1)
                cls = 0;
            (*penalty)++;
        }
    }
    return cls;
}

static void cpu_move(void)
{
    int cx, cy, n, want, count, pick, penalty, cls;
    int best_pen;
    n = board_n();
    want = -1;
    if (diff_opt > 0) {
        /* procura fechar, depois seguro */
        for (want = 2; want >= 1; want--) {
            count = 0;
            for (cy = 0; cy <= 2 * n; cy++)
                for (cx = 0; cx <= 2 * n; cx++)
                    if (edge_owner_at(cx, cy) == 0
                        && edge_class(cx, cy,
                                      &penalty) == want)
                        count++;
            if (count > 0)
                break;
        }
        if (want < 1 && diff_opt == 2) {
            /* dificil: entrega o minimo */
            best_pen = 99;
            for (cy = 0; cy <= 2 * n; cy++)
                for (cx = 0; cx <= 2 * n; cx++)
                    if (edge_owner_at(cx, cy) == 0) {
                        cls = edge_class(cx, cy,
                                         &penalty);
                        if (penalty < best_pen)
                            best_pen = penalty;
                    }
            count = 0;
            for (cy = 0; cy <= 2 * n; cy++)
                for (cx = 0; cx <= 2 * n; cx++)
                    if (edge_owner_at(cx, cy) == 0) {
                        cls = edge_class(cx, cy,
                                         &penalty);
                        if (penalty == best_pen)
                            count++;
                    }
            pick = rng_next(count);
            for (cy = 0; cy <= 2 * n; cy++)
                for (cx = 0; cx <= 2 * n; cx++)
                    if (edge_owner_at(cx, cy) == 0) {
                        cls = edge_class(cx, cy,
                                         &penalty);
                        if (penalty == best_pen) {
                            if (pick == 0) {
                                place_edge(cx, cy);
                                return;
                            }
                            pick--;
                        }
                    }
            return;
        }
    }
    if (want < 1) {
        /* facil (ou sem saida): qualquer livre */
        count = 0;
        for (cy = 0; cy <= 2 * n; cy++)
            for (cx = 0; cx <= 2 * n; cx++)
                if (edge_owner_at(cx, cy) == 0)
                    count++;
        if (count == 0)
            return;
        pick = rng_next(count);
        for (cy = 0; cy <= 2 * n; cy++)
            for (cx = 0; cx <= 2 * n; cx++)
                if (edge_owner_at(cx, cy) == 0) {
                    if (pick == 0) {
                        place_edge(cx, cy);
                        return;
                    }
                    pick--;
                }
        return;
    }
    pick = rng_next(count);
    for (cy = 0; cy <= 2 * n; cy++)
        for (cx = 0; cx <= 2 * n; cx++)
            if (edge_owner_at(cx, cy) == 0
                && edge_class(cx, cy, &penalty) == want) {
                if (pick == 0) {
                    place_edge(cx, cy);
                    return;
                }
                pick--;
            }
}

static void play_frame(void)
{
    int phase;
    if (cur_player == 1 && !players_mode) {
        if (cpu_timer > 0) {
            cpu_timer--;
            sync_score();
            return;
        }
        cpu_move();
        if (game_state == 2
            && cur_player == 1 && !players_mode)
            cpu_timer = 22;
        if (game_state == 2)
            draw_cursor();
        return;
    }
    phase = (frame_no / 15) & 1;
    if (phase != blink_phase) {
        blink_phase = phase;
        if (phase)
            draw_cursor();
        else
            draw_slot(cur_cx, cur_cy);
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
    round_no = 11301;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 16;
    level_no = 1;
    diff_opt = 1;
    grid_opt = 0;
    boxes_p1 = 0;
    boxes_p2 = 0;
    edges_left = 40;
    cur_cx = 1;
    cur_cy = 0;
    cpu_timer = 0;
    lock_until = 0;
    wait_release = 0;
    blink_phase = 1;
    rng_state = 23456;
    scopy(cur_word, "DOT GRID");
    word_len = 8;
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
        if ((game_state == 5 || game_state == 0)
            && (int)(ticks - lock_until) <= 0)
            wait_release = 1;
        else if (wait_release && ev_prev == 0)
            wait_release = 0;
        input = read_input();
        (void)input;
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
                players_mode = players_mode ? 0 : 1;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                grid_opt = grid_opt ? 0 : 1;
                lines_valid = 0;
                draw_title_status();
            } else if ((int)(ticks - lock_until) > 0 && !wait_release
                       && (ev_char == 'M'
                           || ev_char == '\\')) {
                control_joystick_mode = 0;
                setup_game();
            } else if ((int)(ticks - lock_until) > 0 && !wait_release
                       && (ev_char == '9'
                           || ev_char == 'Y'
                           || ev_char == '1'
                           || ev_char == 'I'
                           || ev_char == 'Q')) {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            /* no fim, volta com ENTER (teclado)
             * ou fogo (joystick): nao com o M que
             * ligou o ultimo segmento */
            if ((int)(ticks - lock_until) > 0
                && !wait_release
                && ((game_state == 1
                     && (ev_char == 'M' || ev_char == '9'
                         || ev_char == '\\'
                         || ev_char == '['))
                    || (game_state == 5
                        && ((control_joystick_mode
                             && ev_char == '9')
                            || (!control_joystick_mode
                                && ev_char == '['))))) {
                lines_valid = 0;
                draw_title();
                game_state = 0;
                lock_until = ticks + 60;
                wait_release = 1;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_board_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (cur_player == 1 && !players_mode) {
                play_frame();
            } else if (control_joystick_mode) {
                if (ev_char == 'Y')
                    move_cursor(-1, 0);
                else if (ev_char == '1')
                    move_cursor(1, 0);
                else if (ev_char == 'I')
                    move_cursor(0, -1);
                else if (ev_char == 'Q')
                    move_cursor(0, 1);
                else if (ev_char == '9')
                    human_fire();
                play_frame();
            } else {
                if (ev_char == '[') {
                    game_state = 3;
                    panel_line(5, "PAUSA", C_ACC);
                    panel_line(6, "ENTER VOLTA",
                               C_TXT);
                } else if (ev_char == 'O')
                    move_cursor(-1, 0);
                else if (ev_char == 'P')
                    move_cursor(1, 0);
                else if (ev_char == 'A')
                    move_cursor(0, -1);
                else if (ev_char == 'Z')
                    move_cursor(0, 1);
                else if (ev_char == 'M'
                         || ev_char == '\\')
                    human_fire();
                if (game_state == 2)
                    play_frame();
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
