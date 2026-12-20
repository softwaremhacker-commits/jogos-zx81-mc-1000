/*
 * LYNCHMOB ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * EXODUS (Archetype Entertainment),
 * RPG de ficcao cientifica para
 * PlayStation 5, Windows e Xbox
 * Series X|S, sem edicao ZX81 nas
 * descricoes publicas. O substituto
 * e LYNCHMOB, edicao ZX81 16K da
 * Bridge Software confirmada em
 * descricoes publicas (Sinclair User:
 * versao de Hangman para ZX81 e
 * Spectrum, 2 a 6 jogadores, o
 * computador como arbitro, sequencia
 * de enforcamento animada e grande
 * cadafalso). Titulo e slug lynchmob
 * conferidos com grep -i contra
 * todas as pastas do repositorio
 * (410 titulos) e contra o
 * CATALOGO-ZX81.md: ausentes dos
 * dois. Pasta reservada com mkdir na
 * sequencia 104, sem colidir com as
 * outras pastas da sequencia.
 * Recriacao original: cenario, desenho
 * e codigo proprios, sem ROM, codigo
 * ou arte copiados. Regras: no modo
 * arbitro (2 a 6 jogadores, tecla 2
 * no titulo gira 1-6), quem arma a
 * rodada digita a palavra secreta
 * escondida (3 a 10 letras, ENTER
 * confirma, ] apaga) e os demais
 * adivinham em turnos; letra certa
 * vale 10 por ocorrencia, completar
 * vale 50 mais 5 por erro restante,
 * enforcar da 50 a quem armou; cada
 * um arma uma rodada e vence quem
 * somar mais. Adaptacao declarada:
 * modo solo (1 jogador) contra o
 * computador, com dica, 3 vidas e
 * palavras sorteadas, pois a edicao
 * original nao deixava um jogador
 * desafiar o computador. Tres
 * habilidades (A): 8/7/6 erros.
 * Teclado digita a letra; joystick 1
 * move o cursor no alfabeto e o fogo
 * escolhe (Q=baixo). 0 volta ao
 * titulo durante a adivinhacao.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 104, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick
 * (a palavra secreta e sempre digitada
 * no teclado).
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
/* CG6: espaco azul, texto amarelo */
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
static unsigned int ev_prev_lo, ev_prev_hi;
int ev_char;

/* matriz completa: letras p/ adivinhar e
 * digitar a palavra secreta, mais H/M/9/T/
 * espaco/ENTER/A/Z/2/0/] (apaga) */
static void poll_input(void)
{
    static const unsigned char latch[39] =
        {0xFE,0xDF,0xFD,0xEF,0xEF,0xF7,0xFD,0xFB,0xFB,0xFE,0xDF,0xFB,0xF7,0xEF,0xDF,0xBF,0x7F,0xFD,0xFB,0xF7,0xEF,0xBF,0x7F,0xFE,0xFD,0xFB,0xF7,0xDF,0xBF,0x7F,0xFE,0xFD,0xFD,0xF7,0xEF,0xDF,0xBF,0x7F,0xFE};
    static const unsigned char mask[39] =
        {0x02,0x02,0x20,0x04,0x08,0x08,0x01,0x08,0x10,0x10,0x08,0x01,0x01,0x01,0x01,0x01,0x01,0x02,0x02,0x02,0x02,0x02,0x02,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x08,0x08,0x10,0x10,0x10,0x10,0x10,0x10,0x20};
    static const char chars[39] =
        {'H','M','9','T','\\','[','A','Z','2','0',']','B','C','D','E','F','G','I','J','K','L','N','O','P','Q','R','S','U','V','W','X','Y','1','3','4','5','6','7','8'};
    unsigned int cur_lo = 0, cur_hi = 0;
    int i;
    for (i = 0; i < 39; i++)
        if (scan_line(latch[i]) & mask[i]) {
            if (i < 16)
                cur_lo |= (unsigned int)(1 << i);
            else
                cur_hi |= (unsigned int)(1 << (i - 16));
        }
    ev_char = 0;
    for (i = 0; i < 39; i++) {
        unsigned int cur = i < 16 ? cur_lo : cur_hi;
        unsigned int prev = i < 16 ? ev_prev_lo : ev_prev_hi;
        int bit = i < 16 ? i : i - 16;
        if ((cur & (1 << bit)) && !(prev & (1 << bit))) {
            ev_char = chars[i];
            break;
        }
    }
    ev_prev_lo = cur_lo;
    ev_prev_hi = cur_hi;
}

static void input_reset(void)
{
    ev_prev_lo = 0;
    ev_prev_hi = 0;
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


/* ---------------- o jogo: LYNCHMOB ----------------
 * Forca com arbitro: palavra secreta
 * digitada escondida (2 a 6 jogadores)
 * ou sorteada com dica no solo.
 * Cenario, desenho e codigo originais. */
#if defined(SG6)
#define COL_GROUND 4
#define COL_SCAFF  1
#define COL_FIG    3
#define COL_WORD   1
#define COL_ALPHA  1
#define COL_OK     0
#define COL_WRONG  3
#define COL_CURSOR 1
#define COL_LIGHT  1
#define COL_DARK   4
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_GROUND 1
#define COL_SCAFF  0
#define COL_FIG    0
#define COL_WORD   0
#define COL_ALPHA  0
#define COL_OK     0
#define COL_WRONG  1
#define COL_CURSOR 0
#define COL_LIGHT  1
#define COL_DARK   0
#else
/* CG6: campo verde, cadafalso e palavra
 * amarelos, boneco e erros vermelhos,
 * acertos verdes, cursor amarelo */
#define COL_GROUND 0
#define COL_SCAFF  1
#define COL_FIG    3
#define COL_WORD   1
#define COL_ALPHA  1
#define COL_OK     0
#define COL_WRONG  3
#define COL_CURSOR 1
#define COL_LIGHT  1
#define COL_DARK   2
#endif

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
int treasure_x[3], treasure_y[3];
int treasure_state[3];
int guard_x[4], guard_y[4];
int guard_state[4];
int guard_speed[4];
unsigned char maze_cells[221];
int curve_no, curve_target, seg_no;
int spawn_no, invuln_no, boost_no;
int ball_vx, ball_vy, swing_no, pause_no;
int runs_last, stance_no, advance_no;
int ebul_x[3], ebul_y[3], ebul_state[3];
int p_score[6];
static int header_cache, header2_cache, msg_cache;
static int tone_timer, noise_on;
static int prev_held;
static unsigned int rng_state;
static char word_buf[12];
static char hint_buf[16];
static unsigned char guessed[26];
static int word_len, wrong_no, max_err;
static int setter_no, guesser_no, last_result;
static int cursor_col, cursor_row, last_word_idx;
static int dirty_no;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
    if (x < 0) { w += x; x = 0; }
    if (x + w > 128) w = 128 - x;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    {
        int ew, eh;
        ew = (w + 1) >> 1;
        if (ew < 1) ew = 1;
        eh = (h + 3) >> 2;
        if (eh < 1) eh = 1;
        rect_el(x >> 1, y >> 2, ew, eh, c);
    }
#else
    rect(x, y, w, h, c);
#endif
}

static void txt_log(int x, int y, const char *s,
                    unsigned char c, int scale)
{
#ifdef SG6
    (void)scale;
    draw_text_xy(x >> 1, y >> 2, s, c, 1);
#else
    draw_text_xy(x, y, s, c, scale);
#endif
}

static void sync_score(void)
{
    int i, best;
    score = (unsigned int)p_score[cur_player];
    best = 0;
    for (i = 0; i < players_mode; i++)
        if (p_score[i] > best)
            best = p_score[i];
    if ((unsigned int)best > hi_score)
        hi_score = (unsigned int)best;
    round_no = 10400 + level_no;
    time_left = max_err - wrong_no;
    if (time_left < 0)
        time_left = 0;
    timer_no = time_left;
    treasure_left = quota_no - dist_no;
    enemy_no = guesser_no;
    guard_no = setter_no;
    target_x = setter_no;
    target_y = guesser_no;
    exit_x = setter_no;
    exit_y = guesser_no;
    exit_open = quota_no > 0 && dist_no >= quota_no ? 1 : 0;
    seg_no = dist_no;
    kills_no = hits_no;
    reveal_no = wrong_no;
    clues_no = wrong_no;
    speed_no = max_err;
    cell_x = cursor_col;
    cell_y = cursor_row;
    facing_no = cursor_row * 13 + cursor_col;
    curve_no = facing_no;
    player_x = 4 + cursor_col * 9;
    player_y = 138 + cursor_row * 12;
    ball_vx = shots_no;
    ball_vy = wrong_no;
    lamp_left = time_left;
    stance_no = last_result;
    boost_no = 0;
    invuln_no = 0;
    spawn_no = word_len;
    curve_target = players_mode;
    cross_no = setter_no;
    advance_no = guesser_no;
    scroll_no = frame_no;
    swing_no = wrong_no;
    pause_no = 0;
    phase_no = last_result;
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

static void add_score(int who, int pts)
{
    p_score[who] += pts;
    runs_last = pts;
    sync_score();
}

/* ------------- desenho: cadafalso e boneco ------------- */
static void draw_scaffold(int stage)
{
    int dx;
    dx = 0;
    if (game_state == 4 && last_result == 0)
        dx = (frame_no >> 4) & 1 ? 2 : -2;
    if (stage >= 1)
        box_log(6, 112, 52, 4, COL_SCAFF);      /* base */
    if (stage >= 2)
        box_log(14, 42, 4, 72, COL_SCAFF);      /* poste */
    if (stage >= 3) {
        box_log(14, 42, 38, 4, COL_SCAFF);      /* viga */
        box_log(20, 52, 4, 4, COL_SCAFF);       /* escora */
        box_log(24, 48, 4, 4, COL_SCAFF);
    }
    if (stage >= 4)
        box_log(48 + dx, 46, 2, 12, COL_FIG);   /* corda */
    if (stage >= 5) {                           /* cabeca */
        box_log(42 + dx, 58, 14, 14, COL_FIG);
        box_log(45 + dx, 61, 8, 8, COL_GROUND);
        box_log(46 + dx, 63, 2, 2, COL_FIG);
        box_log(51 + dx, 63, 2, 2, COL_FIG);
    }
    if (stage >= 6)
        box_log(48 + dx, 72, 3, 22, COL_FIG);   /* tronco */
    if (stage >= 7) {                           /* bracos */
        box_log(38 + dx, 76, 10, 3, COL_FIG);
        box_log(51 + dx, 76, 10, 3, COL_FIG);
        box_log(36 + dx, 79, 3, 6, COL_FIG);
        box_log(60 + dx, 79, 3, 6, COL_FIG);
    }
    if (stage >= 8) {                           /* pernas */
        box_log(42 + dx, 94, 7, 3, COL_FIG);
        box_log(50 + dx, 94, 7, 3, COL_FIG);
        box_log(40 + dx, 97, 3, 10, COL_FIG);
        box_log(56 + dx, 97, 3, 10, COL_FIG);
    }
}

static int scaffold_stage(void)
{
    if (game_state == 4 && last_result == 0)
        return 8;
    if (max_err <= 0)
        return 0;
    return wrong_no * 8 / max_err;
}

static void draw_word(void)
{
    int i, x, w;
    char one[2];
    w = word_len * 10;
    x = (128 - w) / 2;
    if (x < 0)
        x = 0;
    for (i = 0; i < word_len; i++) {
        int shown;
        shown = guessed[word_buf[i] - 'A']
            || game_state == 4;
        if (shown) {
            one[0] = word_buf[i];
            one[1] = 0;
#ifdef SG6
            txt_log(x + i * 10 + 1, 92, one,
                    COL_WORD, 2);
#else
            txt_log(x + i * 10 + 1, 118, one,
                    COL_WORD, 2);
#endif
        }
#ifdef SG6
        box_log(x + i * 10, 104, 8, 2, COL_WORD);
#else
        box_log(x + i * 10, 130, 8, 2, COL_WORD);
#endif
    }
}

static void draw_alpha_cell(int i)
{
#ifdef SG6
    {
        int col, row, ex, ey;
        char one[2];
        col = i % 13;
        row = i / 13;
        ex = 6 + col * 4;
        ey = 31 + row * 6;
        one[0] = (char)('A' + i);
        one[1] = 0;
        if (guessed[i] == 1) {
            rect_el(ex, ey, 3, 5, COL_OK);
            draw_text_xy(ex, ey, one, COL_LIGHT, 1);
        } else if (guessed[i] == 2) {
            rect_el(ex, ey, 3, 5, COL_WRONG);
            draw_text_xy(ex, ey, one, COL_LIGHT, 1);
        } else
            draw_text_xy(ex, ey, one, COL_ALPHA, 1);
        if (control_joystick_mode && game_state == 2
            && col == cursor_col && row == cursor_row) {
            rect_el(ex - 1, ey - 1, 5, 1, COL_CURSOR);
            rect_el(ex - 1, ey + 5, 5, 1, COL_CURSOR);
        }
    }
#else
    {
        int col, row, x, y;
        char one[2];
        col = i % 13;
        row = i / 13;
        x = 4 + col * 9;
        y = 138 + row * 12;
        one[0] = (char)('A' + i);
        one[1] = 0;
        if (guessed[i] == 1) {
            box_log(x, y, 8, 10, COL_OK);
            txt_log(x + 2, y + 2, one, COL_LIGHT, 1);
        } else if (guessed[i] == 2) {
            box_log(x, y, 8, 10, COL_WRONG);
            txt_log(x + 2, y + 2, one,
                    COL_WRONG == COL_LIGHT
                        ? COL_DARK : COL_LIGHT, 1);
            box_log(x + 1, y + 4, 6, 2,
                    COL_WRONG == COL_LIGHT
                        ? COL_DARK : COL_LIGHT);
        } else
            txt_log(x + 2, y + 2, one, COL_ALPHA, 1);
        if (control_joystick_mode && game_state == 2
            && col == cursor_col && row == cursor_row) {
            box_log(x - 1, y - 1, 10, 2, COL_CURSOR);
            box_log(x - 1, y + 9, 10, 2, COL_CURSOR);
            box_log(x - 1, y - 1, 2, 12, COL_CURSOR);
            box_log(x + 7, y - 1, 2, 12, COL_CURSOR);
        }
    }
#endif
}

static void erase_alpha_cell(int i)
{
#ifdef SG6
    rect_el(5 + (i % 13) * 4, 30 + (i / 13) * 6,
            5, 7, COL_GROUND);
#else
    box_log(3 + (i % 13) * 9, 137 + (i / 13) * 12,
            10, 12, COL_GROUND);
#endif
}

static void draw_alphabet(void)
{
    int i;
    for (i = 0; i < 26; i++)
        draw_alpha_cell(i);
}

/* atualizacao leve apos um chute: sem
 * redesenhar a tela inteira (a varredura
 * do teclado nao pode perder teclas) */
static void draw_header(void);
static void draw_footer(void)
{
    char buf[40];
    if (game_state == 4)
        panel_line(11, last_result ? "ACERTOU M SEGUE"
                                   : "ENFORCADO M SEGUE",
                   C_ACC);
    else if (hint_buf[0]) {
        buf[0] = 0;
        scat(buf, "DICA ");
        scat(buf, hint_buf);
        panel_line(11, buf, C_TXT);
    } else if (control_joystick_mode)
        panel_line(11, "CURSOR E FOGO", C_TXT);
    else
        panel_line(11, "DIGITE A LETRA", C_TXT);
}
static int last_guess_idx;
static void draw_guess_update(void)
{
    draw_header();
    box_log(0, 32, 72, 84, COL_GROUND);
#ifdef SG6
    box_log(0, 88, 128, 24, COL_GROUND);
#else
    box_log(0, 116, 128, 18, COL_GROUND);
#endif
    draw_scaffold(scaffold_stage());
    draw_word();
    if (last_guess_idx >= 0)
        draw_alpha_cell(last_guess_idx);
    draw_footer();
    sync_score();
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "J", guesser_no + 1);
    pair(buf, " P", p_score[guesser_no]);
    if (players_mode == 1)
        pair(buf, " V", lives);
    else
        pair(buf, " RD", level_no);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PAL ", dist_no);
    pair(buf, "/", quota_no);
    pair(buf, " ERR ", wrong_no);
    pair(buf, "/", max_err);
    panel_line(1, buf, C_ACC);
}

static void draw_field(void)
{
    char buf[40];
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    box_log(0, 32, 128, 144, COL_GROUND);
    draw_header();
    buf[0] = 0;
    if (players_mode > 1) {
        pair(buf, "ARMA J", setter_no + 1);
#ifdef SG6
        mini_text(34, 10, buf, COL_WORD);
#else
        txt_log(74, 40, buf, COL_WORD, 1);
#endif
    }
    draw_scaffold(scaffold_stage());
    draw_word();
    draw_alphabet();
    draw_footer();
    dirty_no = 0;
    sync_score();
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "LYNCHMOB", "ZX81 16K",
        "FORCA COM", "ARBITRO",
        "2 A 6 JOGAM", "M OU FOGO"};
    char buf[36];
    ay_tone(1, 0, 0);
    clear_screen();
    box_log(0, 32, 128, 144, COL_GROUND);
    wrong_no = 5;
    max_err = 8;
    word_len = 0;
    quota_no = 0;
    dist_no = 0;
    hint_buf[0] = 0;
#ifndef SG6
    draw_scaffold(5);
#endif
    panel_lines(ls, 6, 2);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(11, buf, C_ACC);
    sync_score();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[9] = {"AJUDA",
        "2 GIRA JOG 1-6", "A GIRA NIVEL",
        "ARMA DIGITA A", "PALAVRA OCULTA",
        "LETRA CERTA 10", "COMPLETAR 50",
        "ENFORCAR ARMA 50", "0 TITULO"};
    clear_screen();
    panel_lines(ls, 9, 1);
}

static void draw_secret(void)
{
    char buf[40];
    int i;
    clear_screen();
    box_log(0, 32, 128, 144, COL_GROUND);
    panel_line(2, "PALAVRA SECRETA", C_ACC);
    buf[0] = 0;
    pair(buf, "JOGADOR ", setter_no + 1);
    scat(buf, " ARMA");
    panel_line(3, buf, C_TXT);
    panel_line(4, "DIGITE 3 A 10", C_TXT);
    panel_line(5, "LETRAS ESCONDIDAS", C_TXT);
    buf[0] = 0;
    for (i = 0; i < word_len; i++)
        scat(buf, "- ");
    if (word_len == 0)
        scat(buf, "-");
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "LETRAS ", word_len);
    panel_line(8, buf, C_TXT);
    panel_line(9, "ENTER CONFIRMA", C_TXT);
    panel_line(10, "] APAGA", C_TXT);
    panel_line(11, "NAO MOSTRE A TELA", C_ACC);
    sync_score();
}

static void draw_secret_update(void)
{
    char buf[40];
    int i;
    buf[0] = 0;
    for (i = 0; i < word_len; i++)
        scat(buf, "- ");
    if (word_len == 0)
        scat(buf, "-");
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "LETRAS ", word_len);
    panel_line(8, buf, C_TXT);
    sync_score();
}

static void draw_game_over(void)
{
    char buf[40];
    int i, best, winner;
    clear_screen();
    box_log(0, 32, 128, 144, COL_GROUND);
    draw_scaffold(8);
    panel_line(2, "FIM DE JOGO", C_ACC);
    best = -1;
    winner = 0;
    for (i = 0; i < players_mode; i++) {
        buf[0] = 0;
        pair(buf, "J", i + 1);
        pair(buf, " ", p_score[i]);
        panel_line(4 + i, buf, C_TXT);
        if (p_score[i] > best) {
            best = p_score[i];
            winner = i;
        }
    }
    buf[0] = 0;
    if (players_mode > 1) {
        pair(buf, "VENCE J", winner + 1);
    } else {
        pair(buf, "ACERTOS ", treasure_got);
        pair(buf, " R", (int)hi_score);
    }
    panel_line(10, buf, C_ACC);
    panel_line(11, "M TITULO", C_TXT);
    sync_score();
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

/* ------------- regras ------------- */
static const char *const solo_words[24] = {
    "GATO", "CACHORRO", "CAVALO", "PEIXE",
    "BANANA", "MACA", "UVA", "LARANJA",
    "CASA", "ESCOLA", "PONTE", "FAROL",
    "BARCO", "TREM", "AVIAO", "BICICLETA",
    "SOL", "LUA", "ESTRELA", "COMETA",
    "LIVRO", "PIANO", "VIOLAO", "TAMBOR"
};
static const char *const solo_hints[24] = {
    "ANIMAL", "ANIMAL", "ANIMAL", "ANIMAL",
    "FRUTA", "FRUTA", "FRUTA", "FRUTA",
    "LUGAR", "LUGAR", "LUGAR", "LUGAR",
    "TRANSPORTE", "TRANSPORTE", "TRANSPORTE",
    "TRANSPORTE", "CEU", "CEU", "CEU", "CEU",
    "OBJETO", "MUSICA", "MUSICA", "MUSICA"
};

static void reset_round_state(void)
{
    int i;
    for (i = 0; i < 26; i++)
        guessed[i] = 0;
    wrong_no = 0;
    dist_no = 0;
    quota_no = word_len;
    max_err = 9 - skill_mode;
    cursor_col = 0;
    cursor_row = 0;
    last_result = 0;
    guesser_no = players_mode > 1
        ? (setter_no + 1) % players_mode : 0;
    cur_player = guesser_no;
    prev_held = 16;
    sync_score();
}

static void start_guessing(void)
{
    reset_round_state();
    game_state = 2;
    draw_field();
}

static void new_solo_word(void)
{
    int idx;
    idx = (int)(rnd() % 24U);
    if (idx == last_word_idx)
        idx = (idx + 1) % 24;
    last_word_idx = idx;
    scopy(word_buf, solo_words[idx]);
    scopy(hint_buf, solo_hints[idx]);
    word_len = slen(word_buf);
    start_guessing();
}

static void start_secret(void)
{
    word_len = 0;
    word_buf[0] = 0;
    hint_buf[0] = 0;
    quota_no = 0;
    dist_no = 0;
    wrong_no = 0;
    max_err = 9 - skill_mode;
    guesser_no = (setter_no + 1) % players_mode;
    cur_player = guesser_no;
    game_state = 3;
    draw_secret();
}

static void setup_game(void)
{
    int i;
    games++;
    rng_state = (unsigned int)(104104 + frame_no * 97 +
                               games * 7919);
    (void)rnd();
    for (i = 0; i < 6; i++)
        p_score[i] = 0;
    lives = 3;
    level_no = 1;
    setter_no = 0;
    deaths = 0;
    treasure_got = 0;
    hits_no = 0;
    shots_no = 0;
    end_reason = 0;
    runs_last = 0;
    last_word_idx = -1;
    prev_held = 16;
    if (players_mode > 1)
        start_secret();
    else
        new_solo_word();
    sfx_flag();
}

static void game_over(void)
{
    game_state = 5;
    end_reason = 1;
    draw_game_over();
    sfx_fanfare();
}

static void round_end(int won)
{
    last_result = won;
    game_state = 4;
    if (won) {
        treasure_got++;
        add_score(guesser_no,
                  50 + (max_err - wrong_no) * 5);
        draw_guess_update();
        sfx_fanfare();
    } else {
        deaths++;
        if (players_mode > 1)
            add_score(setter_no, 50);
        else
            lives--;
        draw_guess_update();
        sfx_boom();
    }
    sync_score();
}

static void next_after_round(void)
{
    if (players_mode == 1) {
        if (lives <= 0) {
            lives = 0;
            game_over();
            return;
        }
        level_no++;
        new_solo_word();
        return;
    }
    if (level_no >= players_mode) {
        game_over();
        return;
    }
    level_no++;
    setter_no = (setter_no + 1) % players_mode;
    start_secret();
}

static void guess_letter(char ch)
{
    int i, occ;
    if (ch < 'A' || ch > 'Z')
        return;
    if (guessed[ch - 'A'])
        return;
    shots_no++;
    last_guess_idx = ch - 'A';
    occ = 0;
    for (i = 0; i < word_len; i++)
        if (word_buf[i] == ch)
            occ++;
    if (occ > 0) {
        guessed[ch - 'A'] = 1;
        hits_no++;
        dist_no += occ;
        add_score(guesser_no, 10 * occ);
        if (dist_no >= quota_no) {
            round_end(1);
            return;
        }
        draw_guess_update();
        sfx_ok();
    } else {
        guessed[ch - 'A'] = 2;
        wrong_no++;
        if (wrong_no >= max_err) {
            round_end(0);
            return;
        }
        draw_guess_update();
        sfx_bad();
    }
    if (players_mode > 1) {
        guesser_no = (guesser_no + 1) % players_mode;
        if (guesser_no == setter_no)
            guesser_no = (guesser_no + 1) % players_mode;
        cur_player = guesser_no;
        draw_header();
    }
    sync_score();
}

static void play_frame(int input)
{
    int held;
    held = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) held |= 1;
        if (input & MOVE_RIGHT) held |= 2;
        if (input & MOVE_UP) held |= 4;
        if (input & MOVE_DOWN) held |= 8;
        if (input_fire_joy) held |= 16;
    }
    advance_no = held ? 1 : 0;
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
    if (game_state == 2 && control_joystick_mode) {
        int edge, old_idx;
        edge = held & ~prev_held;
        old_idx = cursor_row * 13 + cursor_col;
        if (edge & 1) {
            cursor_col--;
            if (cursor_col < 0)
                cursor_col = 12;
            dirty_no = 1;
        }
        if (edge & 2) {
            cursor_col++;
            if (cursor_col > 12)
                cursor_col = 0;
            dirty_no = 1;
        }
        if (edge & 4) {
            cursor_row = 0;
            dirty_no = 1;
        }
        if (edge & 8) {
            cursor_row = 1;
            dirty_no = 1;
        }
        if (dirty_no) {
            erase_alpha_cell(old_idx);
            draw_alpha_cell(old_idx);
            draw_alpha_cell(cursor_row * 13 + cursor_col);
            dirty_no = 0;
        }
        if (edge & 16) {
            prev_held = held;
            guess_letter((char)('A' + cursor_row * 13
                                + cursor_col));
            sync_score();
            return;
        }
    }
    prev_held = held;
    if (game_state == 4 && (frame_no % 16) == 0) {
        box_log(0, 32, 72, 84, COL_GROUND);
        draw_scaffold(scaffold_stage());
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
    int i;
    round_no = 10401;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    guesser_no = 0;
    setter_no = 0;
    lives = 3;
    level_no = 1;
    quota_no = 0;
    max_err = 7;
    last_word_idx = -1;
    (void)i;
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
    game_state = 0;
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
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode++;
                if (players_mode > 6) players_mode = 1;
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
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                if (word_len >= 3) {
                    word_buf[word_len] = 0;
                    hint_buf[0] = 0;
                    start_guessing();
                    sfx_flag();
                } else
                    sfx_bad();
            } else if (ev_char == ']') {
                if (word_len > 0) {
                    word_len--;
                    word_buf[word_len] = 0;
                    draw_secret_update();
                }
            } else if (ev_char >= 'A' && ev_char <= 'Z'
                       && word_len < 10) {
                word_buf[word_len] = (char)ev_char;
                word_len++;
                word_buf[word_len] = 0;
                draw_secret_update();
                tone_set(170, 7, 2);
            }
            sync_score();
        } else if (game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[')
                next_after_round();
            else
                play_frame(input);
        } else if (game_state == 2) {
            if (ev_char == '0') {
                draw_title();
                game_state = 0;
            } else {
                if (!control_joystick_mode
                    && ev_char >= 'A' && ev_char <= 'Z')
                    guess_letter((char)ev_char);
                if (game_state == 2)
                    play_frame(input);
            }
        }
        frame_wait();
    }
    return 0;
}
