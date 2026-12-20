/*
 * QUACK! ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * JUDAS, o FPS narrativo da Ghost
 * Story Games anunciado para 2027
 * em PS5, Xbox Series X/S e PC, sem
 * edicao ZX81 nas descricoes
 * publicas. O substituto e QUACK!,
 * com edicao ZX81 confirmada (Bob's
 * Stuff, 2014, ZX81 16K: o pato
 * bate as asas entre os vaos de
 * canos sem fim, no estilo do
 * fenomeno dos passaros de celular
 * daquele ano). Slug "quack" e
 * titulo "Quack!" ausentes dos 418
 * titulos do repositorio e do
 * catalogo (conferido com grep -i
 * no titulo e no slug), reservado
 * na sequencia 106 sem colisao com
 * cave-war e squash, os demais
 * titulos dela. Recriacao original
 * a partir da descricao publica,
 * sem ROM, codigo, arte ou texto
 * copiados.
 * Regras: gravidade puxa o pato,
 * bater as asas sobe; cada cano
 * passado vale 1 ponto, medalha a
 * cada 10, vida extra a cada 20;
 * bater custa uma das 3 vidas e o
 * voo recomeca com os pontos. No
 * titulo, A gira a velocidade
 * inicial de 1 a 3 e 2 alterna
 * normal/treino (9 vidas, vao
 * maior).
 * Adaptacoes declaradas: vidas,
 * medalhas, mover para os lados,
 * mergulho, treino e recorde.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 106, conjunto ZX 81 - MC 1000.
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
    x = (64 - (slen(s) << 2)) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - (slen(s) << 3)) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row << 2, s, c);
#else
    text_at(row << 4, s, c);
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
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 R I Q */
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFB, 0xFD, 0xFD};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x04, 0x02, 0x04};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'R', 'I', 'Q'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 16; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 16; i++)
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
int held_i, held_q;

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
    held_i = held_q = 0;
    if (!control_joystick_mode) {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xFD) & 0x02) held_i = 1;
        if (scan_line(0xFD) & 0x04) held_q = 1;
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
    x = (128 - (slen(s) << 2)) / 2;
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
/* ---------------- o jogo: QUACK! ----------------
 * O pato avanca sozinho e a
 * gravidade puxa para baixo: bater
 * as asas (M/espaco/fogo/cima)
 * sobe, soltar cai. Passe pelo vao
 * dos canos que vem da direita:
 * cada cano vale 1 ponto, medalha
 * a cada 10 (bronze, prata, ouro,
 * platina), vida extra a cada 20.
 * Bater no cano ou no chao custa
 * uma das 3 vidas e o voo recomeca
 * com os pontos mantidos. No
 * titulo, A gira a velocidade
 * inicial de 1 a 3 e 2 alterna
 * normal/treino (treino: 9 vidas e
 * vao maior). A velocidade sobe 1
 * apos 15 canos.
 * Adaptacoes declaradas: vidas com
 * recomeco, medalhas, mover o pato
 * para os lados (O/P), mergulho
 * com Q/baixo, treino e recorde. */
#if defined(SG6)
#define COL_BG     4
#define COL_PIPE   0
#define COL_PIPE2  1
#define COL_DUCK   1
#define COL_BEAK   3
#define COL_EYE    4
#define COL_WING   3
#define COL_CLOUD  2
#define COL_GROUND 3
#define COL_DASH   1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0)
 * sobre fundo branco (1), ZX81 */
#define COL_BG     1
#define COL_PIPE   0
#define COL_PIPE2  1
#define COL_DUCK   0
#define COL_BEAK   0
#define COL_EYE    1
#define COL_WING   1
#define COL_CLOUD  0
#define COL_GROUND 0
#define COL_DASH   1
#else
/* CG6: ceu azul, pato amarelo,
 * canos verdes, bico e chao
 * vermelhos */
#define COL_BG     2
#define COL_PIPE   0
#define COL_PIPE2  1
#define COL_DUCK   1
#define COL_BEAK   3
#define COL_EYE    2
#define COL_WING   3
#define COL_CLOUD  1
#define COL_GROUND 3
#define COL_DASH   1
#endif

#define NPIPE 3
#define PIPE_W 14
#define PIPE_GAP_X 64
#define GROUNDY 160
#define DUCK_W 16
#define DUCK_H 9

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int players_mode, cur_player;
int duck_x, duck_y, vy_no, yq_no;
int speed_no, gap_h, invuln_no, wing_no;
int flaps_no, passed_no, retries_no, medal_no;
int pipe_x[NPIPE], gap_y[NPIPE];
unsigned char pipe_passed[NPIPE];

static unsigned int rng_state;
static int prev_duck_x, prev_duck_y, prev_frame;
static int prev_pipe_x[NPIPE], prev_gap_y[NPIPE];
static int full_redraw;
static int prev_fire;
static int msg_timer, header_key, bottom_key;
static int tone_timer, noise_on, next_extra;
static char msg_buf[24];

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 10600 + skill_mode;
    level_no = speed_no;
    player_x = duck_x;
    player_y = duck_y;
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
    msg_timer = 90;
    msg_id++;
}

/* caixa em coordenadas logicas
 * 128x192; SG6 vira elementos 64x48 */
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

static void cbox(int x, int y, int w, int h,
                     unsigned char c)
{
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (y < 0) {
        h += y;
        y = 0;
    }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
    box_log(x, y, w, h, c);
}

static const char *medal_name(void)
{
    if (medal_no >= 4) return "PLATINA";
    if (medal_no == 3) return "OURO";
    if (medal_no == 2) return "PRATA";
    if (medal_no == 1) return "BRONZE";
    return "NENHUMA";
}

static void draw_duck_at(int x, int y, int wing_up)
{
    cbox(x - 3, y + 3, 4, 3, COL_WING);   /* cauda */
    cbox(x, y + 3, 10, 6, COL_DUCK);      /* corpo */
    cbox(x + 7, y, 6, 6, COL_DUCK);       /* cabeca */
    cbox(x + 13, y + 2, 4, 3, COL_BEAK);  /* bico */
    cbox(x + 10, y + 2, 2, 2, COL_EYE);   /* olho */
    cbox(x + 2, y + (wing_up ? 2 : 5), 6, 3,
             COL_WING);                       /* asa */
}

static void draw_pipe_at(int x, int gy, int gh)
{
    int by;
    by = gy + gh;
    cbox(x, 32, PIPE_W, gy - 32, COL_PIPE);
    cbox(x - 1, gy - 6, PIPE_W + 2, 6, COL_PIPE);
    cbox(x, by, PIPE_W, GROUNDY - by, COL_PIPE);
    cbox(x - 1, by, PIPE_W + 2, 6, COL_PIPE);
}

static void draw_clouds_at(int f, int erase)
{
    int i, cx, cy;
    unsigned char c;
    c = erase ? COL_BG : COL_CLOUD;
    for (i = 0; i < 3; i++) {
        cx = (f >> 1) + i * 53;
        cx = 130 - (cx % 150);
        cy = 40 + (i * 23) % 46;
        cbox(cx, cy - 2, 12, 6, c);
        if (!erase) {
            cbox(cx, cy, 12, 3, COL_CLOUD);
            cbox(cx + 3, cy - 2, 7, 2, COL_CLOUD);
        }
    }
}

static void draw_dashes_at(int f, int erase)
{
    int i, cx;
    unsigned char c;
    c = erase ? COL_GROUND : COL_DASH;
    for (i = 0; i < 5; i++) {
        cx = ((i * 29 - (f & 15)) % 144) - 8;
        cbox(cx, GROUNDY + 6, 8, 3, c);
    }
}

static void draw_sky_ground(void)
{
    cbox(0, 32, 128, GROUNDY - 32, COL_BG);
    draw_clouds_at(frame_no, 0);
    cbox(0, GROUNDY, 128, 16, COL_GROUND);
    draw_dashes_at(frame_no, 0);
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "V", speed_no);
    if (players_mode == 2)
        scat(buf, " TREINO");
    pair(buf, " VID", lives);
    scat(buf, " ");
    scat(buf, medal_name());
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
    pair(buf, "CANOS ", passed_no);
    pair(buf, " ASAS ", flaps_no);
    panel_line(11, buf, C_TXT);
}

static void seg_band(int x, int y, int w, int h,
                     int y0, int y1, unsigned char c)
{
    if (y < y0) {
        h -= y0 - y;
        y = y0;
    }
    if (y + h > y1)
        h = y1 - y;
    if (h > 0)
        cbox(x, y, w, h, c);
}

static void draw_pipe_band(int x, int gy, int y0,
                           int y1)
{
    seg_band(x, 32, PIPE_W, gy - 32, y0, y1, COL_PIPE);
    seg_band(x - 1, gy - 6, PIPE_W + 2, 6, y0, y1,
             COL_PIPE);
    seg_band(x - 1, gy + gap_h, PIPE_W + 2, 6, y0, y1,
             COL_PIPE);
    seg_band(x, gy + gap_h, PIPE_W,
             GROUNDY - gy - gap_h, y0, y1, COL_PIPE);
}

static int boxes_hit(int x0, int w0, int x1, int w1)
{
    return x0 < x1 + w1 && x1 < x0 + w0;
}

static void draw_field(int parts)
{
    int i, hk, bk, shift;
    sync_score();
    hk = (int)score * 7 + lives * 131 + speed_no * 4
        + medal_no * 17 + players_mode;
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
#ifdef SG6
    full_redraw = 1;
#endif
    if (full_redraw) {
        draw_sky_ground();
        for (i = 0; i < NPIPE; i++)
            draw_pipe_at(pipe_x[i], gap_y[i], gap_h);
        full_redraw = 0;
        parts = 3;
    } else {
        if (parts & 1) {
            /* apaga nuvens, tracos e o pato velhos */
            draw_clouds_at(prev_frame, 1);
            draw_dashes_at(prev_frame, 1);
            cbox(prev_duck_x - 4, prev_duck_y - 2, 24,
                 16, COL_BG);
            if (prev_duck_y + 10 > GROUNDY)
                cbox(0, GROUNDY, 128, 16, COL_GROUND);
        }
        for (i = 0; i < NPIPE; i++) {
            if (!(parts & 2))
                break;
            shift = prev_pipe_x[i] - pipe_x[i];
            if (shift < 0 || shift > 8
                || prev_gap_y[i] != gap_y[i]) {
                /* cano reciclado: apaga e redesenha */
                cbox(prev_pipe_x[i] - 1, 32, 18, 128,
                     COL_BG);
                draw_pipe_at(pipe_x[i], gap_y[i],
                             gap_h);
            } else if (shift > 0) {
                /* faixa direita some, esquerda nasce */
                cbox(pipe_x[i] + PIPE_W, 32, shift + 1,
                     128, COL_BG);
                cbox(pipe_x[i], 32, shift,
                     gap_y[i] - 32, COL_PIPE);
                cbox(pipe_x[i], gap_y[i] + gap_h, shift,
                     GROUNDY - gap_y[i] - gap_h,
                     COL_PIPE);
                cbox(pipe_x[i] - 1, gap_y[i] - 6,
                     PIPE_W + 2, 6, COL_PIPE);
                cbox(pipe_x[i] - 1, gap_y[i] + gap_h,
                     PIPE_W + 2, 6, COL_PIPE);
            }
            /* conserta furo do pato no cano */
            if (boxes_hit(prev_duck_x - 4, 24,
                          pipe_x[i] - 1, PIPE_W + 2))
                draw_pipe_band(pipe_x[i], gap_y[i],
                               prev_duck_y - 2,
                               prev_duck_y + 14);
        }
        if (parts & 1) {
            draw_clouds_at(frame_no, 0);
            draw_dashes_at(frame_no, 0);
        }
    }
    if (parts & 1) {
        if (invuln_no == 0 || (frame_no & 2) == 0)
            draw_duck_at(duck_x, duck_y, wing_no > 0);
        prev_duck_x = duck_x;
        prev_duck_y = duck_y;
        prev_frame = frame_no;
    }
    if (parts & 2)
        for (i = 0; i < NPIPE; i++) {
            prev_pipe_x[i] = pipe_x[i];
            prev_gap_y[i] = gap_y[i];
        }
    bk = msg_id * 1000 + (msg_timer > 0 ? 500 : 0)
        + passed_no * 10 + flaps_no;
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

/* cena do titulo: pato e canos */
static void draw_scene_title(void)
{
    cbox(0, 32, 128, 48, COL_BG);
    cbox(8, 40, 12, 3, COL_CLOUD);
    cbox(11, 38, 7, 2, COL_CLOUD);
    cbox(62, 52, 12, 3, COL_CLOUD);
    cbox(88, 32, PIPE_W, 26, COL_PIPE);
    cbox(87, 58, PIPE_W + 2, 6, COL_PIPE);
    cbox(114, 32, PIPE_W, 14, COL_PIPE);
    cbox(113, 46, PIPE_W + 2, 6, COL_PIPE);
    draw_duck_at(30, 58, 1);
    draw_duck_at(48, 42, 0);
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "QUACK!", "ZX81 16K",
        "BATA AS ASAS", "PASSE NOS CANOS",
        "O P MOVE Q CAI", "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    buf[0] = 0;
    pair(buf, "VEL ", skill_mode);
    if (players_mode == 2)
        scat(buf, " TREINO");
    else
        scat(buf, " NORMAL");
    panel_line(11, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "VEL ", skill_mode);
    if (players_mode == 2)
        scat(buf, " TREINO");
    else
        scat(buf, " NORMAL");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[9] = {"AJUDA",
        "M BATE A ASA", "SOLTAR CAI",
        "O P MOVE O PATO", "Q MERGULHA",
        "JOY FOGO OU CIMA", "BAIXO MERGULHA",
        "CANO VALE 1", "MEDALHA CADA 10"};
    clear_screen();
    panel_lines(ls, 9, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, "FIM DE VOO", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CANOS ", passed_no);
    scat(buf, " ");
    scat(buf, medal_name());
    panel_line(7, buf, C_TXT);
    panel_line(8, medal_no >= 4 ? "PLATINA! INCRIVEL"
               : medal_no >= 2 ? "VAI LONGE!"
               : medal_no >= 1 ? "BOM VOO"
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

static int rnd_gap(void)
{
    rng_state = rng_state * 25173U + 13849U;
    if (players_mode == 2)
        return 44 + (int)((rng_state >> 9) % 53U);
    return 48 + (int)((rng_state >> 9) % 61U);
}

static void load_run(void)
{
    int i;
    duck_x = 28;
    duck_y = 92;
    yq_no = duck_y << 2;
    vy_no = 0;
    gap_h = players_mode == 2 ? 60 : 50;
    speed_no = skill_mode;
    if (score >= 15)
        speed_no++;
    if (speed_no > 4)
        speed_no = 4;
    invuln_no = 25;
    wing_no = 0;
    for (i = 0; i < NPIPE; i++) {
        pipe_x[i] = 140 + i * PIPE_GAP_X;
        gap_y[i] = rnd_gap();
        pipe_passed[i] = 0;
    }
    header_key = -999;
    bottom_key = -999;
    full_redraw = 1;
    clear_screen();
    sync_score();
    draw_field(3);
}

static void start_game(void)
{
    score = 0;
    lives = players_mode == 2 ? 9 : 3;
    deaths = 0;
    flaps_no = 0;
    passed_no = 0;
    retries_no = 0;
    medal_no = 0;
    end_reason = 0;
    tone_timer = 0;
    noise_on = 0;
    next_extra = 20;
    prev_fire = 1;   /* quem comecou nao bate asa */
    rng_state = (unsigned int)(frame_no * 977
                + skill_mode * 131 + games * 17
                + 10601);
    game_state = 2;
    load_run();
    set_msg("BATA AS ASAS!");
    draw_field(3);
}

static void setup_game(void)
{
    games++;
    cur_player = 0;
    start_game();
    sfx_flag();
}

static void game_over(void)
{
    sync_score();
    game_state = 5;
    draw_game_over();
    sfx_bad();
}

static void die(const char *why)
{
    deaths++;
    lives--;
    if (lives <= 0) {
        lives = 0;
        end_reason = 2;
        sync_score();
        game_over();
        return;
    }
    load_run();
    set_msg(why);
    tone_set(500, 10, 6, 1);
    draw_field(3);
}

static void retry_level(void)
{
    retries_no++;
    die("RECOMECOU!");
}

static void pass_pipe(void)
{
    int old_medal;
    old_medal = medal_no;
    score++;
    passed_no++;
    if (score >= 40) medal_no = 4;
    else if (score >= 30) medal_no = 3;
    else if (score >= 20) medal_no = 2;
    else if (score >= 10) medal_no = 1;
    if (medal_no > old_medal) {
        set_msg("MEDALHA NOVA!");
        tone_set(128, 10, 6, 0);
    } else
        tone_set(220, 8, 2, 0);
    if ((int)score >= next_extra) {
        lives++;
        next_extra += 20;
        set_msg("VIDA EXTRA!");
    }
    speed_no = skill_mode;
    if (score >= 15)
        speed_no++;
    if (speed_no > 4)
        speed_no = 4;
}

static void play_frame(int input)
{
    int fire, up, down, left, right, i;
    fire = 0;
    up = 0;
    down = 0;
    left = 0;
    right = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) left = 1;
        if (input & MOVE_RIGHT) right = 1;
        if (input & MOVE_UP) up = 1;
        if (input & MOVE_DOWN) down = 1; /* Q=baixo */
        if (input & MOVE_FIRE) fire = 1;
    } else {
        if (held_o) left = 1;
        if (held_p) right = 1;
        if (held_i) up = 1;
        if (held_q) down = 1;
        if (held_m) fire = 1;
    }
    if (fire || up) {
        if (!prev_fire) {
            vy_no = -11;
            flaps_no++;
            wing_no = 6;
            tone_set(170, 8, 2, 0);
        }
        prev_fire = 1;
    } else
        prev_fire = 0;
    if (left && duck_x > 16)
        duck_x--;
    if (right && duck_x < 44)
        duck_x++;
    vy_no++;
    if (down)
        vy_no += 2;              /* mergulho */
    if (vy_no > 16)
        vy_no = 16;
    yq_no += vy_no;
    duck_y = yq_no >> 2;
    if (duck_y < 34) {
        duck_y = 34;
        yq_no = duck_y << 2;
        if (vy_no < 0)
            vy_no = 0;
    }
    for (i = 0; i < NPIPE; i++) {
        pipe_x[i] -= speed_no;
        if (pipe_x[i] + PIPE_W < 0) {
            pipe_x[i] += PIPE_GAP_X * NPIPE;
            gap_y[i] = rnd_gap();
            pipe_passed[i] = 0;
        }
        if (!pipe_passed[i]
            && pipe_x[i] + PIPE_W < duck_x) {
            pipe_passed[i] = 1;
            pass_pipe();
        }
    }
    if (invuln_no > 0)
        invuln_no--;
    if (duck_y + DUCK_H >= GROUNDY) {
        die("BATEU NO CHAO!");
        return;
    } else if (invuln_no == 0) {
        for (i = 0; i < NPIPE; i++)
            if (duck_x + DUCK_W > pipe_x[i]
                && duck_x < pipe_x[i] + PIPE_W
                && (duck_y < gap_y[i]
                    || duck_y + DUCK_H
                       > gap_y[i] + gap_h)) {
                die("BATEU NO CANO!");
                return;
            }
    }
    if (wing_no > 0)
        wing_no--;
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
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            bottom_key = -999;
    }
    /* pato/nuvens a cada 2 quadros, canos
     * a cada 3: a fisica roda todo quadro */
#ifdef SG6
    draw_field(3);
#else
    i = frame_no % 6;
    if (i == 0)
        draw_field(3);
    else if (i == 3)
        draw_field(2);
    else if (i == 2 || i == 4)
        draw_field(1);
#endif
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
    round_no = 10601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    game_state = 0;
    skill_mode = 1;            /* velocidade inicial */
    players_mode = 1;          /* 1 normal, 2 treino */
    cur_player = 0;
    lives = 3;
    speed_no = 1;
    level_no = 1;
    duck_x = 28;
    duck_y = 92;
    yq_no = duck_y << 2;
    vy_no = 0;
    gap_h = 50;
    medal_no = 0;
    passed_no = 0;
    flaps_no = 0;
    for (i = 0; i < NPIPE; i++) {
        pipe_x[i] = 140 + i * PIPE_GAP_X;
        gap_y[i] = 72;
        pipe_passed[i] = 0;
    }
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
                if (skill_mode > 3)
                    skill_mode = 1;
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
            else if (ev_char == 'R')
                retry_level();
            else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
