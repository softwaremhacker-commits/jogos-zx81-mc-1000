/*
 * LASER BASES ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * REPLACED, plataforma de acao 2.5D
 * da Sad Cat Studios lancada em
 * 2026 para PC, Xbox Series X/S e
 * Android (descricoes publicas:
 * R.E.A.C.H., IA presa num corpo
 * humano numa America alternativa
 * dos anos 1980) -- nao ha edicao
 * ZX81 dele. O substituto e LASER
 * BASES, jogo de combate com edicao
 * ZX81 confirmada em descricoes
 * publicas da epoca (Sinclair User,
 * 1982: Cassette Two de Michael
 * Orwin, dez jogos em BASIC para
 * ZX81 16K, entre eles Laser Bases,
 * citado como jogo de combate).
 * Titulo e slug laser-bases
 * conferidos com grep -i contra as
 * pastas do repositorio (406
 * titulos) e contra o
 * CATALOGO-ZX81.md: ausentes dos
 * dois. Pasta reservada com mkdir
 * na sequencia 103, sem colidir com
 * mines-of-saturn e run-a-railroad.
 * Recriacao original: cenario,
 * desenho e codigo proprios, sem
 * ROM, codigo ou arte copiados.
 * Como as descricoes publicas so
 * confirmam titulo, ano, plataforma
 * e genero de combate, as regras
 * sao adaptacao declarada desta
 * conversao: tres bases laser no
 * solo, canhao movel entre elas,
 * naves descem e bombardeiam;
 * derrube a cota da fase (12 +
 * 2xfase + 2xhabilidade; disco 20,
 * dardo 30, nave-mae 50 com 2
 * tiros, bomba no ar 5) antes que
 * destruam as 3 bases (3 de
 * integridade cada, reparo a cada
 * 1000 pontos). Baixo (Z no teclado
 * ou Q no joystick) levanta o
 * escudo sobre as bases com carga
 * limitada; fogo (M/fogo) dispara.
 * Habilidade 0-6 com A e laser
 * simples/duplo com 2 no titulo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 103, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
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
    static const unsigned char latch[13] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD};
    static const unsigned char mask[13] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10};
    static const char chars[13] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 13; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 13; i++)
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

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}
/* ---------------- o jogo: LASER BASES ----------------
 * Tres bases laser no solo e um
 * canhao movel entre elas. Naves
 * descem e bombardeiam: derrube a
 * cota da fase antes que destruam
 * as bases. Baixo (Z/Q) levanta o
 * escudo sobre as bases, com carga
 * limitada; fogo (M/fogo) dispara. */
#if defined(SG6)
#define COL_BG     4
#define COL_STAR   1
#define COL_BASE   3
#define COL_COIN   1
#define COL_BAG    2
#define COL_GEM    0
#define COL_BOMB   3
#define COL_BANK   2
#define COL_GND    0
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_STAR   0
#define COL_BASE   0
#define COL_COIN   0
#define COL_BAG    0
#define COL_GEM    0
#define COL_BOMB   0
#define COL_BANK   0
#define COL_GND    0
#else
/* CG6: ceu azul, bases amarelas,
 * canhao e naves vermelhos, laser
 * amarelo, chao verde */
#define COL_BG     2
#define COL_STAR   1
#define COL_BASE   3
#define COL_COIN   1
#define COL_BAG    0
#define COL_GEM    3
#define COL_BOMB   3
#define COL_BANK   1
#define COL_GND    0
#endif

#define MAXOPP 12
#define MAXPICK 2
#define NFALL 6
#define NBUL 4
#define NBOMB 4
#define NBASE 3
#define BASE_Y 158
#define KIND_SAUCER 0
#define KIND_DART   1
#define KIND_MOTHER 2
#define KIND_BOMB   4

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
int treasure_x[MAXPICK], treasure_y[MAXPICK];
unsigned char treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
unsigned char guard_state[MAXOPP];
unsigned char guard_speed[MAXOPP];
unsigned char maze_cells[32];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
/* estado das naves, tiros e bombas */
static int fall_x[NFALL], fall_y[NFALL];
static int fall_vx[NFALL], fall_hp[NFALL];
static unsigned char fall_on[NFALL];
static unsigned char fall_kind[NFALL];
static int bul_x[NBUL], bul_y[NBUL];
static unsigned char bul_on[NBUL];
static int bomb_x[NBOMB], bomb_y[NBOMB];
static unsigned char bomb_on[NBOMB];
static int base_hp[NBASE];
static const int base_cx[NBASE] = {24, 64, 104};
static int prev_fire, msg_timer, fire_cd;
static int header_key, bottom_key, tone_timer, noise_on;
static int shield_charge, shielding, flash_no, invuln_t;
static int drop_timer, stun_t;
static int quota_total, quota_left;
static int next_extra, fall_parity;
static int field_dirty, prev_player_x, prev_player_y;
static int prev_shielding;
static int prev_fall_x[NFALL], prev_fall_y[NFALL];
static unsigned char prev_fall_on[NFALL];
static int prev_bul_x[NBUL], prev_bul_y[NBUL];
static unsigned char prev_bul_on[NBUL];
static int prev_bomb_x[NBOMB], prev_bomb_y[NBOMB];
static unsigned char prev_bomb_on[NBOMB];
static unsigned int rng_state;
static char msg_buf[24];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static int iabs(int v) { return v < 0 ? -v : v; }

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

static int alien_w(int kind)
{
    return kind == KIND_MOTHER ? 16 : 12;
}

static int drop_interval(void)
{
    int v = 40 - skill_mode * 2 - (level_no - 1) * 2;
    if (v < 24) v = 24;
    return v;
}

static int bases_alive(void)
{
    int i, n = 0;
    for (i = 0; i < NBASE; i++)
        if (base_hp[i] > 0) n++;
    return n;
}

static void sync_score(void)
{
    int i, n, best_y;
    if (score > hi_score)
        hi_score = score;
    round_no = 10300 + level_no;
    quota_left = quota_total - wave_kills;
    if (quota_left < 0) quota_left = 0;
    time_left = quota_left;
    timer_no = shield_charge;
    lamp_left = shield_charge;
    phase_no = shielding;
    invuln_no = invuln_t;
    quota_no = quota_total;
    treasure_left = quota_left;
    treasure_got = wave_kills;
    clues_no = players_mode;
    facing_no = skill_mode;
    cell_x = player_x;
    cell_y = player_y;
    speed_no = skill_mode;
    dist_no = landed_no;
    reveal_no = 0;
    exit_open = 0;
    n = 0;
    best_y = -1;
    target_x = -20;
    target_y = -20;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = -20;
        guard_y[i] = -20;
        guard_state[i] = 0;
        guard_speed[i] = 1;
    }
    for (i = 0; i < NFALL; i++) {
        maze_cells[i * 3] = fall_on[i];
        maze_cells[i * 3 + 1] =
            (unsigned char)(fall_x[i] + 5);
        maze_cells[i * 3 + 2] =
            (unsigned char)fall_y[i];
        if (fall_on[i]) {
            guard_x[n] = fall_x[i];
            guard_y[n] = fall_y[i];
            guard_state[n] = 1;
            guard_speed[n] =
                (unsigned char)(fall_kind[i] + 1);
            n++;
            if (fall_y[i] > best_y) {
                best_y = fall_y[i];
                target_x = fall_x[i];
                target_y = fall_y[i];
            }
        }
    }
    for (i = 0; i < NBOMB; i++) {
        if (bomb_on[i]) {
            guard_x[n] = bomb_x[i];
            guard_y[n] = bomb_y[i];
            guard_state[n] = 1;
            guard_speed[n] = KIND_BOMB + 1;
            n++;
            reveal_no = 1;
            exit_open = 1;
        }
    }
    bomb_no = n;
    guard_no = n;
    enemy_no = n;
    alien_no = n;
    bullet_no = shots_no;
    maze_cells[24] = (unsigned char)quota_left;
    maze_cells[25] = (unsigned char)landed_no;
    exit_x = quota_left;
    exit_y = player_x;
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

static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_timer = 45;
    msg_id++;
}

/* desenhos proprios das naves */
static void draw_alien_at(int x, int y, int kind)
{
    if (kind == KIND_SAUCER) {
        box_log(x + 4, y, 4, 2, COL_GEM);
        box_log(x + 2, y + 2, 8, 2, COL_GEM);
        box_log(x, y + 4, 12, 2, COL_GEM);
        box_log(x + 2, y + 6, 8, 2, COL_COIN);
    } else if (kind == KIND_DART) {
        box_log(x + 5, y, 2, 3, COL_COIN);
        box_log(x + 3, y + 3, 6, 2, COL_GEM);
        box_log(x, y + 5, 12, 2, COL_GEM);
        box_log(x + 5, y + 7, 2, 1, COL_COIN);
    } else {
        box_log(x + 5, y, 6, 2, COL_GEM);
        box_log(x + 2, y + 2, 12, 3, COL_GEM);
        box_log(x, y + 5, 16, 3, COL_GEM);
        box_log(x + 2, y + 8, 12, 2, COL_COIN);
    }
}

static void draw_bomb_at(int x, int y)
{
    box_log(x + 1, y, 2, 2, COL_BOMB);
    box_log(x, y + 2, 4, 4, COL_BOMB);
    if (fall_parity)
        box_log(x + 1, y + 6, 2, 1, COL_COIN);
}

/* base laser: cupula, torre e antena;
 * pips mostram a integridade */
static void draw_base_dome(int idx)
{
    int cx = base_cx[idx];
    int i;
    if (base_hp[idx] <= 0) {
        box_log(cx - 9, 164, 6, 4, COL_BOMB);
        box_log(cx - 2, 162, 5, 6, COL_BOMB);
        box_log(cx + 4, 165, 6, 3, COL_BOMB);
        return;
    }
    box_log(cx - 6, 152, 12, 3, COL_BANK);
    box_log(cx - 9, 155, 18, 5, COL_BANK);
    box_log(cx - 10, 160, 20, 8, COL_BANK);
    box_log(cx - 1, 142, 2, 10, COL_COIN);
    if (base_hp[idx] < 3)
        box_log(cx - 6, 158, 3, 6, COL_BG);
    if (base_hp[idx] < 2)
        box_log(cx + 4, 156, 3, 8, COL_BG);
    for (i = 0; i < base_hp[idx]; i++)
        box_log(cx - 7 + i * 6, 170, 4, 3, COL_COIN);
}

/* canhao movel sobre trilho */
static void draw_cannon_at(int x, int y)
{
    box_log(x + 6, y - 12, 2, 8, COL_BASE);
    box_log(x + 4, y - 14, 6, 2, COL_COIN);
    box_log(x + 2, y - 4, 10, 5, COL_BASE);
    box_log(x, y + 1, 14, 4, COL_BASE);
    box_log(x + 1, y + 5, 12, 3, COL_COIN);
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        box_log(6 + i * 16, 40 + (i & 3) * 7,
                2, 2, COL_STAR);
        box_log(14 + i * 16, 88 + (i & 3) * 6,
                2, 2, COL_STAR);
    }
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FASE ", level_no);
    pair(buf, " BASES ", lives);
    panel_line(1, buf, C_ACC);
}

static void draw_bottom(void)
{
    char buf[40];
    if (msg_timer > 0) {
        panel_line(11, msg_buf, C_ACC);
        return;
    }
    buf[0] = 0;
    pair(buf, "FALTA ", quota_left);
    pair(buf, " ES ", shield_charge);
    panel_line(11, buf, C_TXT);
}

static void draw_dynamic(void)
{
    int i;
    for (i = 0; i < NBASE; i++)
        draw_base_dome(i);
    if (shielding) {
        for (i = 0; i < 16; i++)
            box_log(i * 8, 140, 6, 2, COL_COIN);
    }
    for (i = 0; i < NFALL; i++)
        if (fall_on[i])
            draw_alien_at(fall_x[i], fall_y[i],
                          fall_kind[i]);
    for (i = 0; i < NBOMB; i++)
        if (bomb_on[i])
            draw_bomb_at(bomb_x[i], bomb_y[i]);
    for (i = 0; i < NBUL; i++)
        if (bul_on[i])
            box_log(bul_x[i], bul_y[i], 2, 6, COL_COIN);
    if (flash_no > 0 && (flash_no & 1)) {
        box_log(player_x, player_y - 14, 14, 4,
                COL_BOMB);
        box_log(player_x + 2, player_y - 6, 10, 4,
                COL_BOMB);
    }
    else if (stun_t > 0 && (frame_no & 4))
        box_log(player_x, player_y - 14, 14, 22, COL_BG);
    else
        draw_cannon_at(player_x, player_y);
    prev_player_x = player_x;
    prev_player_y = player_y;
    prev_shielding = shielding;
    for (i = 0; i < NFALL; i++) {
        prev_fall_x[i] = fall_x[i];
        prev_fall_y[i] = fall_y[i];
        prev_fall_on[i] = fall_on[i];
    }
    for (i = 0; i < NBUL; i++) {
        prev_bul_x[i] = bul_x[i];
        prev_bul_y[i] = bul_y[i];
        prev_bul_on[i] = bul_on[i];
    }
    for (i = 0; i < NBOMB; i++) {
        prev_bomb_x[i] = bomb_x[i];
        prev_bomb_y[i] = bomb_y[i];
        prev_bomb_on[i] = bomb_on[i];
    }
}

/* redesenho incremental: ceu e chao
 * so quando mudam; nos demais
 * quadros apaga e redesenha moveis */
static void draw_field(void)
{
    int i, hk, bk;
    sync_score();
    hk = (int)score * 7 + lives * 131 + level_no * 4;
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
    if (field_dirty) {
        field_dirty = 0;
        box_log(0, 32, 128, 144, COL_BG);
        draw_stars();
        box_log(0, 168, 128, 8, COL_GND);
    } else {
        box_log(prev_player_x - 4, prev_player_y - 16,
                22, 24, COL_BG);
        for (i = 0; i < NFALL; i++)
            if (prev_fall_on[i])
                box_log(prev_fall_x[i], prev_fall_y[i],
                        16, 10, COL_BG);
        for (i = 0; i < NBUL; i++)
            if (prev_bul_on[i])
                box_log(prev_bul_x[i], prev_bul_y[i],
                        2, 6, COL_BG);
        for (i = 0; i < NBOMB; i++)
            if (prev_bomb_on[i])
                box_log(prev_bomb_x[i], prev_bomb_y[i],
                        4, 7, COL_BG);
        if (prev_shielding && !shielding)
            box_log(0, 140, 128, 2, COL_BG);
        draw_stars();
        box_log(0, 168, 128, 8, COL_GND);
    }
    draw_dynamic();
    bk = msg_id * 1000 + (msg_timer > 0 ? 500 : 0)
        + (shield_charge / 20) * 30 + quota_left;
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 80, COL_BG);
    for (i = 0; i < 8; i++)
        box_log(6 + i * 16, 8, 2, 2, COL_STAR);
    draw_alien_at(16, 34, KIND_SAUCER);
    draw_alien_at(56, 28, KIND_MOTHER);
    draw_alien_at(98, 36, KIND_DART);
    box_log(62, 40, 2, 14, COL_COIN);
    for (i = 0; i < NBASE; i++) {
        int cx = base_cx[i];
        box_log(cx - 6, 62, 12, 3, COL_BANK);
        box_log(cx - 9, 65, 18, 5, COL_BANK);
        box_log(cx - 10, 70, 20, 8, COL_BANK);
        box_log(cx - 1, 56, 2, 6, COL_BANK);
    }
    draw_cannon_at(58, 70);
    box_log(0, 78, 128, 3, COL_GND);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[6] = {
        "LASER BASES", "ZX81 1982",
        "DEFENDA BASES", "DERRUBE NAVES",
        "Z ESCUDO", "M DISPARA"};
    shielding = 0;
    player_y = BASE_Y;
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "HAB ", skill_mode);
    pair(buf, " LASER ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "O P MOVE", "M DISPARA",
        "Z ESCUDO", "JOY: Y 1 FOGO",
        "Q=BAIXO ESCUDO", "NAVE 20 30 50",
        "SALVE AS BASES"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    shielding = 0;
    clear_screen();
    draw_scene_title();
    panel_line(5, "BASES PERDIDAS", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FASE ", level_no);
    pair(buf, " NAVES ", kills_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, level_no >= 3 ? "GUARDIAO LASER"
               : kills_no >= 40 ? "MIRA CERTEIRA"
               : kills_no >= 20 ? "BOM DEFENSOR"
                                : "TREINE MAIS",
               C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames,
                     int noise)
{
    ay_tone(0, period, vol);
    if (noise) {
        ay_noise(10, 9);
        noise_on = 1;
    }
    tone_timer = frames;
}

static void start_level(void)
{
    int i;
    wave_kills = 0;
    quota_total = 12 + level_no * 2 + skill_mode * 2;
    quota_left = quota_total;
    drop_timer = 20;
    prev_fire = 0;
    fire_cd = 0;
    flash_no = 0;
    shielding = 0;
    stun_t = 0;
    invuln_t = 30;
    fall_parity = 0;
    shield_charge += 150;
    if (shield_charge > 300) shield_charge = 300;
    header_key = -999;
    bottom_key = -999;
    player_x = 58;
    player_y = BASE_Y;
    for (i = 0; i < NFALL; i++) fall_on[i] = 0;
    for (i = 0; i < NBUL; i++) bul_on[i] = 0;
    for (i = 0; i < NBOMB; i++) bomb_on[i] = 0;
    field_dirty = 1;
    prev_player_x = player_x;
    prev_player_y = player_y;
    prev_shielding = 0;
    for (i = 0; i < NFALL; i++) prev_fall_on[i] = 0;
    for (i = 0; i < NBUL; i++) prev_bul_on[i] = 0;
    for (i = 0; i < NBOMB; i++) prev_bomb_on[i] = 0;
    spawn_no++;
    clear_screen();
    sync_score();
    draw_field();
}

static void start_defense(void)
{
    int i;
    score = 0;
    level_no = 1;
    kills_no = 0;
    hits_no = 0;
    shots_no = 0;
    deaths = 0;
    cross_no = 0;
    spawn_no = 0;
    landed_no = 0;
    scroll_no = 0;
    end_reason = 0;
    tone_timer = 0;
    noise_on = 0;
    shield_charge = 150;
    next_extra = 1000;
    player_x = 58;
    player_y = BASE_Y;
    for (i = 0; i < NBASE; i++) base_hp[i] = 3;
    lives = NBASE;
    game_state = 2;
    start_level();
    set_msg("NAVES!");
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(103082 + frame_no * 97
                               + games * 7919);
    (void)rnd();
    cur_player = 0;
    start_defense();
    sfx_flag();
}

static void game_over(void)
{
    shielding = 0;
    sync_score();
    game_state = 5;
    draw_game_over();
    sfx_bad();
}

static void repair_base(void)
{
    int i, best;
    best = -1;
    for (i = 0; i < NBASE; i++)
        if (base_hp[i] <= 0) {
            best = i;
            break;
        }
    if (best >= 0) {
        base_hp[best] = 2;
        lives = bases_alive();
        set_msg("BASE NOVA!");
        return;
    }
    for (i = 0; i < NBASE; i++)
        if (base_hp[i] < 3) {
            base_hp[i]++;
            set_msg("REPARO!");
            return;
        }
    set_msg("INTACTAS!");
}

static void add_score(int pts)
{
    score += pts;
    if ((int)score >= next_extra) {
        next_extra += 1000;
        repair_base();
    }
}

static void damage_base(int idx)
{
    if (idx < 0 || idx >= NBASE) return;
    if (base_hp[idx] <= 0) return;
    base_hp[idx]--;
    landed_no++;
    flash_no = 8;
    tone_set(420, 10, 5, 1);
    if (base_hp[idx] <= 0) {
        deaths++;
        end_reason = 1;
        lives = bases_alive();
        set_msg("BASE PERDIDA!");
        field_dirty = 1;
        if (lives <= 0) {
            lives = 0;
            sync_score();
            game_over();
        }
    } else {
        set_msg("BASE FERIDA!");
    }
}

static int nearest_base(int cx)
{
    int i, best, bd;
    best = 0;
    bd = 999;
    for (i = 0; i < NBASE; i++) {
        int d = iabs(cx - base_cx[i]);
        if (base_hp[i] > 0 && d < bd) {
            bd = d;
            best = i;
        }
    }
    return best;
}

static void level_clear(void)
{
    int i;
    score += 100 + level_no * 50;
    level_no++;
    set_msg("LIMPO!");
    tone_set(128, 10, 6, 0);
    for (i = 0; i < NBASE; i++)
        if (base_hp[i] > 0 && base_hp[i] < 3) {
            base_hp[i]++;
            break;
        }
    start_level();
    draw_field();
}

static void drop_alien(void)
{
    int i, best, r;
    best = -1;
    for (i = 0; i < NFALL; i++)
        if (!fall_on[i]) {
            best = i;
            break;
        }
    if (best < 0) return;
    r = (int)(rnd() % 10U);
    fall_on[best] = 1;
    if (r < 6)
        fall_kind[best] = KIND_SAUCER;
    else if (r < 9)
        fall_kind[best] = KIND_DART;
    else
        fall_kind[best] = KIND_MOTHER;
    fall_hp[best] = fall_kind[best] == KIND_MOTHER ? 2 : 1;
    fall_x[best] = 4 + (int)(rnd() % 104U);
    fall_y[best] = 36;
    fall_vx[best] = (rnd() & 1U) ? 1 : -1;
    cross_no++;
}

static void drop_bomb(int x, int y)
{
    int i;
    for (i = 0; i < NBOMB; i++)
        if (!bomb_on[i]) {
            bomb_on[i] = 1;
            bomb_x[i] = x;
            bomb_y[i] = y;
            return;
        }
}

static void fire_laser(void)
{
    int i, n;
    n = players_mode == 2 ? 2 : 1;
    for (i = 0; i < NBUL && n > 0; i++) {
        if (!bul_on[i]) {
            bul_on[i] = 1;
            bul_x[i] = player_x + 6
                + (players_mode == 2
                   ? (n == 2 ? -4 : 4) : 0);
            bul_y[i] = player_y - 16;
            n--;
        }
    }
    shots_no++;
    fire_cd = 8;
    tone_set(220, 7, 2, 0);
}

static void kill_alien(int i)
{
    int pts;
    fall_on[i] = 0;
    pts = fall_kind[i] == KIND_MOTHER ? 50
        : fall_kind[i] == KIND_DART ? 30 : 20;
    hits_no++;
    kills_no++;
    wave_kills++;
    add_score(pts);
    tone_set(fall_kind[i] == KIND_MOTHER ? 90 : 140,
             10, 3, 0);
}

static void play_frame(int input)
{
    int left, right, fire, shield_key, i, j;
    left = right = fire = shield_key = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) left = 1;
        if (input & MOVE_RIGHT) right = 1;
        if (input & MOVE_FIRE) fire = 1;
        if (input & MOVE_DOWN) shield_key = 1; /* Q=baixo */
    } else {
        if (held_o) left = 1;
        if (held_p) right = 1;
        if (held_m) fire = 1;
        if (held_z) shield_key = 1;
    }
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
    if (msg_timer > 0) msg_timer--;
    if (flash_no > 0) flash_no--;
    if (invuln_t > 0) invuln_t--;
    if (stun_t > 0) stun_t--;
    if (fire_cd > 0) fire_cd--;
    scroll_no++;
    if ((frame_no & 7) == 0)
        fall_parity = 1 - fall_parity;
    /* escudo: carga limitada, sem andar
     * nem atirar; recarrega devagar */
    shielding = 0;
    if (shield_key && shield_charge > 0 && stun_t == 0) {
        shielding = 1;
        shield_charge--;
    } else if ((frame_no & 7) == 0
               && shield_charge < 300) {
        shield_charge++;
    }
    if (!shielding && stun_t == 0) {
        if (left && player_x > 2) player_x -= 4;
        if (right && player_x < 112) player_x += 4;
        if (player_x < 2) player_x = 2;
        if (player_x > 112) player_x = 112;
        if (fire && fire_cd == 0)
            fire_laser();
    }
    prev_fire = fire;
    /* naves chegam em ondas */
    drop_timer--;
    if (drop_timer <= 0) {
        drop_timer = drop_interval()
            + (int)(rnd() % 12U);
        drop_alien();
    }
    /* tiros sobem */
    for (i = 0; i < NBUL; i++) {
        if (!bul_on[i]) continue;
        bul_y[i] -= 6;
        if (bul_y[i] < 34) {
            bul_on[i] = 0;
            continue;
        }
        for (j = 0; j < NFALL; j++) {
            if (!fall_on[j]) continue;
            if (bul_x[i] + 2 >= fall_x[j]
                && bul_x[i] <= fall_x[j]
                    + alien_w(fall_kind[j])
                && bul_y[i] <= fall_y[j] + 9
                && bul_y[i] + 6 >= fall_y[j]) {
                bul_on[i] = 0;
                fall_hp[j]--;
                if (fall_hp[j] <= 0)
                    kill_alien(j);
                else
                    tone_set(300, 8, 2, 0);
                break;
            }
        }
        if (!bul_on[i]) continue;
        for (j = 0; j < NBOMB; j++) {
            if (!bomb_on[j]) continue;
            if (bul_x[i] + 2 >= bomb_x[j]
                && bul_x[i] <= bomb_x[j] + 4
                && bul_y[i] <= bomb_y[j] + 6
                && bul_y[i] + 6 >= bomb_y[j]) {
                bul_on[i] = 0;
                bomb_on[j] = 0;
                hits_no++;
                add_score(5);
                set_msg("BOMBA!");
                tone_set(180, 8, 2, 0);
                break;
            }
        }
    }
    if (wave_kills >= quota_total) {
        level_clear();
        return;
    }
    /* naves descem, balancam e
     * bombardeiam as bases */
    for (i = 0; i < NFALL; i++) {
        int cx;
        if (!fall_on[i]) continue;
        if (fall_kind[i] == KIND_MOTHER) {
            if ((frame_no & 1) == 0) fall_y[i]++;
        } else {
            fall_y[i]++;
            if (fall_kind[i] == KIND_DART
                && (frame_no & 1) == 0)
                fall_y[i]++;
        }
        if ((skill_mode >= 5 || level_no >= 4)
            && (frame_no & 3) == 0)
            fall_y[i]++;
        if ((frame_no & 3) == 0) {
            fall_x[i] += fall_vx[i];
            if (fall_x[i] < 2) {
                fall_x[i] = 2;
                fall_vx[i] = 1;
            }
            if (fall_x[i] > 110) {
                fall_x[i] = 110;
                fall_vx[i] = -1;
            }
        }
        cx = fall_x[i] + alien_w(fall_kind[i]) / 2;
        if (fall_y[i] > 62 && fall_y[i] < 130
            && (rnd() % 200U) == 0)
            drop_bomb(cx - 2, fall_y[i] + 10);
        if (shielding && fall_y[i] >= 130) {
            fall_on[i] = 0;
            set_msg("ESCUDO!");
            tone_set(260, 9, 3, 1);
            continue;
        }
        if (fall_y[i] >= 146) {
            fall_on[i] = 0;
            if (iabs(cx - (player_x + 7)) < 12
                && invuln_t == 0 && stun_t == 0) {
                stun_t = 50;
                invuln_t = 90;
                flash_no = 8;
                set_msg("CANHAO FORA!");
                tone_set(420, 10, 5, 1);
            } else {
                damage_base(nearest_base(cx));
                if (game_state != 2) return;
            }
        }
    }
    /* bombas caem sobre bases e canhao */
    for (i = 0; i < NBOMB; i++) {
        int cx;
        if (!bomb_on[i]) continue;
        bomb_y[i] += 2;
        if (skill_mode >= 4 && (frame_no & 1) == 0)
            bomb_y[i]++;
        cx = bomb_x[i] + 2;
        if (shielding && bomb_y[i] >= 134) {
            bomb_on[i] = 0;
            set_msg("ESCUDO!");
            tone_set(260, 9, 3, 1);
            continue;
        }
        if (bomb_y[i] >= 150
            && iabs(cx - (player_x + 7)) < 9
            && invuln_t == 0 && stun_t == 0) {
            bomb_on[i] = 0;
            stun_t = 50;
            invuln_t = 90;
            flash_no = 8;
            if (score >= 50) score -= 50;
            set_msg("CANHAO FORA!");
            tone_set(420, 10, 5, 1);
            continue;
        }
        if (bomb_y[i] >= 156) {
            bomb_on[i] = 0;
            damage_base(nearest_base(cx));
            if (game_state != 2) return;
        }
    }
    draw_field();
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
    round_no = 10301;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 2;          /* laser duplo */
    cur_player = 0;
    lives = 3;
    level_no = 1;
    shield_charge = 300;
    shielding = 0;
    stun_t = 0;
    player_x = 58;
    player_y = BASE_Y;
    phase_no = 0;
    quota_total = 18;
    quota_left = 18;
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
    for (;;) {
        int input;
        if (game_state != 2 || (frame_no & 3) == 0)
            poll_input();
        else
            ev_char = 0;
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 6) skill_mode = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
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
        } else if (game_state == 2) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
