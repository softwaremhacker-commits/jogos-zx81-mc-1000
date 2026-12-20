/*
 * SWORD OF PEACE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Grand Theft Auto VI (PS5 e Xbox
 * Series X|S), sem edicao ZX81.
 * O substituto e SWORD OF PEACE,
 * classico com edicao ZX81 da Artic
 * Computing (vendido com ZX-Galaxians;
 * origem em listagem de 1979).
 * Slug "sword-of-peace" ausente dos
 * 384 titulos do repositorio e
 * reservado na sequencia 97.
 * Recriacao original a partir de
 * descricoes publicas, sem ROM,
 * codigo ou arte copiados.
 * Regras recriadas: principe de Oz,
 * 5 andares de 100x100, ponto magico
 * com Anel, Orbe, Vestes e Espada
 * (5o ponto = vitoria), forca 500,
 * monstros bons/neutros/maus, 1o bom
 * da medidor de distancia, 2o da
 * bussola, bons ensinam magias ou
 * curam, magias 0=fugir e 1-10 com
 * fraqueza por especie, magias de
 * objeto 11-14 de uso unico, parede
 * custa 10% da forca.
 * Adaptacoes declaradas: movimento
 * continuo em janela do andar em vez
 * de digitar coordenadas (passo de
 * ate 20 vira andar segurando a
 * direcao), encontros periodicos,
 * recorde, tres niveis (A no titulo)
 * e dois jogadores alternando a
 * partida inteira (2 no titulo).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 97, conjunto ZX 81 - MC 1000.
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
/* ---------------- o jogo: SWORD OF PEACE ----------------
 * Principe de Oz: ache o ponto magico de
 * cada andar 100x100 e os 4 objetos. */
#if defined(SG6)
#define COL_BG     4
#define COL_F1     0
#define COL_F2     2
#define COL_PRINCE 1
#define COL_EVIL   3
#define COL_GOOD   0
#define COL_SPOT   1
#define COL_WALL   2
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_F1     1
#define COL_F2     1
#define COL_PRINCE 0
#define COL_EVIL   0
#define COL_GOOD   0
#define COL_SPOT   0
#define COL_WALL   0
#else
/* CG6: chao verde/azul, principe e ponto
 * amarelos, monstro mau vermelho, bom verde */
#define COL_BG     2
#define COL_F1     0
#define COL_F2     2
#define COL_PRINCE 1
#define COL_EVIL   3
#define COL_GOOD   0
#define COL_SPOT   1
#define COL_WALL   3
#endif

#define MAXOPP 32
#define MAXPICK 6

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
int treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
int guard_state[MAXOPP];
int guard_speed[MAXOPP];
unsigned char maze_cells[128];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
/* estado da busca */
static int strength, objects, known_spells, cur_spell;
static int has_meter, has_compass, good_seen;
static int monster_species, monster_align; /*0 bom 1 neutro 2 mau*/
static int monster_hp, monster_weak, attack_cd;
static int encounter_cd, msg_timer, move_cd;
static int object_used[4];
static int header_key, tone_timer, noise_on;
static int p_score[2], p_done[2];
static unsigned int rng_state;
static char msg_buf[24];

static const char *const species_name[10] = {
    "DRAGAO", "BRUXA", "MAGO", "VAMPIRO", "ROCHA",
    "MUMIA", "CAVALO", "AREIA", "GIGANTE", "VERME"};
static const unsigned char species_weak[10] = {
    3, 7, 10, 7, 8, 3, 2, 9, 5, 6};
static const char *const spell_name[15] = {
    "FUGIR", "DESLIZ", "VENTO", "FOGO", "LAGO",
    "BURACO", "PANTANO", "AGUA", "TERREM", "CHUVA",
    "TROVAO", "ANEL", "ORBE", "VESTES", "ESPADA"};
static const char *const object_name[5] = {
    "ANEL", "ORBE", "VESTES", "ESPADA", "COROA"};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static int iabs(int v) { return v < 0 ? -v : v; }
static int isign(int v)
{
    if (v > 0) return 1;
    if (v < 0) return -1;
    return 0;
}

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

static void sync_score(void)
{
    int dx, dy;
    if (score > hi_score)
        hi_score = score;
    round_no = 9700 + level_no;
    lives = strength;
    time_left = encounter_cd;
    timer_no = attack_cd;
    enemy_no = phase_no ? monster_species + 1 : 0;
    guard_no = phase_no ? 1 : 0;
    alien_no = guard_no;
    bomb_no = monster_align;
    bullet_no = monster_hp;
    lamp_left = monster_hp;
    treasure_got = objects;
    treasure_left = 5 - level_no;
    quota_no = 5;
    clues_no = cur_spell;
    facing_no = known_spells;
    reveal_no = has_meter;
    exit_open = has_compass;
    dx = target_x - cell_x;
    dy = target_y - cell_y;
    exit_x = isign(dx);
    exit_y = isign(dy);
    dist_no = iabs(dx) + iabs(dy);
    speed_no = dist_no;
    player_x = cell_x;
    player_y = cell_y;
    invuln_no = encounter_cd;
    guard_state[0] = phase_no ? 1 : 0;
    guard_x[0] = 88;
    guard_y[0] = 80;
    guard_speed[0] = monster_species;
    guard_speed[1] = monster_weak;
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
    msg_timer = 110;
    msg_id++;
}

static void draw_prince_at(int x, int y, unsigned char c)
{
    box_log(x + 2, y, 4, 3, c);          /* cabeca/coroa */
    box_log(x + 1, y + 3, 6, 4, c);      /* corpo */
    box_log(x, y + 7, 3, 2, c);          /* pernas */
    box_log(x + 5, y + 7, 3, 2, c);
    if (c != COL_BG)
        box_log(x + 3, y + 1, 2, 1, COL_BG);
}

static void draw_monster_at(int x, int y, int big,
                            unsigned char c)
{
    int s = big ? 3 : 1;
    box_log(x, y, 2 * s, 3 * s, c);              /* chifre */
    box_log(x + 6 * s, y, 2 * s, 3 * s, c);      /* chifre */
    box_log(x + s, y + 2 * s, 6 * s, 4 * s, c);  /* cabeca */
    box_log(x, y + 6 * s, 8 * s, 3 * s, c);      /* corpo */
    if (c != COL_BG) {
        box_log(x + 2 * s, y + 3 * s, s, s, COL_BG);
        box_log(x + 5 * s, y + 3 * s, s, s, COL_BG);
    }
}

static void draw_spot_at(int x, int y)
{
    box_log(x + 3, y, 2, 8, COL_SPOT);
    box_log(x, y + 3, 8, 2, COL_SPOT);
    box_log(x + 3, y + 3, 2, 2, COL_EVIL);
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "FOR ", strength);
    pair(buf, " PTS ", (int)score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    if (phase_no == 1) {
        pair(buf, "MAGIA ", cur_spell);
        scat(buf, " ");
        scat(buf, spell_name[cur_spell]);
    } else {
        pair(buf, "ANDAR ", level_no);
        scat(buf, " ");
        scat(buf, object_name[level_no - 1]);
    }
    panel_line(1, buf, C_ACC);
}

static void draw_bottom(void)
{
    char buf[40];
    if (phase_no == 1) {
        buf[0] = 0;
        scat(buf, species_name[monster_species]);
        pair(buf, " HP", monster_hp);
        panel_line(11, buf, C_ACC);
        return;
    }
    if (msg_timer > 0) {
        panel_line(11, msg_buf, C_ACC);
        return;
    }
    buf[0] = 0;
    if (has_meter)
        pair(buf, "DIST ", dist_no);
    else
        scat(buf, "SEM MEDIDOR");
    if (has_compass) {
        pair(buf, " B", exit_x);
        pair(buf, ",", exit_y);
    }
    panel_line(11, buf, C_TXT);
}

/* janela 8x9 (casas de 16px) do andar
 * 100x100, principe no centro. Chao em
 * faixas + casas alternadas (rapido). */
static void draw_map(void)
{
    int tx, ty, wx, wy;
    for (ty = 0; ty < 9; ty++) {
        wy = cell_y - 4 + ty;
        if (wy < 0 || wy > 99) {
            box_log(0, 32 + ty * 16, 128, 16, COL_WALL);
            continue;
        }
        box_log(0, 32 + ty * 16, 128, 16, COL_F2);
        for (tx = 0; tx < 8; tx++) {
            wx = cell_x - 4 + tx;
            if (wx < 0 || wx > 99)
                box_log(tx * 16, 32 + ty * 16, 16, 16,
                        COL_WALL);
            else if ((wx + wy) & 1) {
#ifdef MONO
                box_log(tx * 16 + 7, 32 + ty * 16 + 7,
                        2, 2, 0);
#else
                box_log(tx * 16, 32 + ty * 16, 16, 16,
                        COL_F1);
#endif
            }
            if (wx == target_x && wy == target_y
                && dist_no <= 3)
                draw_spot_at(tx * 16 + 4,
                             32 + ty * 16 + 4);
        }
#ifdef MONO
        box_log(0, 32 + ty * 16, 128, 1, 0);
#endif
    }
    if (phase_no == 1) {
        draw_monster_at(80, 72, 3, COL_EVIL);
        draw_prince_at(24, 88, COL_PRINCE);
    } else {
        if (phase_no == 2)
            draw_monster_at(100, 99, 1,
                            monster_align == 2
                                ? COL_EVIL : COL_GOOD);
        draw_prince_at(68, 99, COL_PRINCE);
    }
}

static int bottom_key;
static int header_key_now(void)
{
    return strength * 131 + (int)score * 7 + level_no * 4
        + objects + cur_spell * 2 + phase_no;
}
static int bottom_key_now(void)
{
    return phase_no * 100000 + msg_id * 1000
        + (msg_timer > 0 ? 500 : 0) + dist_no * 4
        + exit_x + 1 + (exit_y + 1) * 3
        + has_meter * 7 + has_compass * 11
        + monster_hp + monster_species * 17;
}
static void draw_field(void)
{
    int hk, bk;
    sync_score();
    hk = header_key_now();
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
    draw_map();
    bk = bottom_key_now();
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

static void draw_scene_title(void)
{
    int i;
    box_log(0, 32, 128, 48, COL_F2);
    for (i = 0; i < 16; i++)
        if (i & 1)
            box_log(i * 8, 64, 8, 16, COL_F1);
    draw_monster_at(16, 44, 1, COL_EVIL);
    draw_monster_at(104, 44, 1, COL_GOOD);
    draw_prince_at(60, 52, COL_PRINCE);
    draw_spot_at(84, 52);
    box_log(0, 76, 128, 4, COL_WALL);
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "SWORD OF PEACE", "ZX81 16K",
        "PRINCIPE DE OZ", "4 OBJETOS",
        "5 ANDARES", "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(11, buf, C_ACC);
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
    static const char *const ls[8] = {"AJUDA",
        "O P A Z MOVE", "O P MAGIA",
        "M LANCAR MAGIA", "0 FUGIR",
        "BOM DA MEDIDOR", "2O BOM BUSSOLA",
        "PAREDE -10%"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, end_reason == 2 ? "VITORIA DE OZ!"
                                  : "FIM DA BUSCA",
               C_ACC);
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
    }
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "OBJETOS ", objects);
    pair(buf, " ANDAR ", level_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, end_reason == 2 ? "REI DE OZ!"
               : objects >= 3 ? "QUASE REI"
               : objects >= 1 ? "BOM PRINCIPE"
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

static void place_spot(void)
{
    int span, dx, dy;
    span = 18 + level_no * 7;      /* 25..53 */
    dx = (int)(rnd() % (unsigned int)(span * 2 + 1)) - span;
    dy = (int)(rnd() % (unsigned int)(span * 2 + 1)) - span;
    if (iabs(dx) + iabs(dy) < 12)
        dx += dx >= 0 ? 12 : -12;
    target_x = cell_x + dx;
    target_y = cell_y + dy;
    if (target_x < 2) target_x = 2;
    if (target_x > 97) target_x = 97;
    if (target_y < 2) target_y = 2;
    if (target_y > 97) target_y = 97;
}

static void start_floor(void)
{
    cell_x = 50;
    cell_y = 50;
    phase_no = 0;
    encounter_cd = 85;
    msg_timer = 0;
    header_key = -999;
    bottom_key = -999;
    clear_screen();
    place_spot();
    sync_score();
    draw_field();
}

static void start_quest(void)
{
    int i;
    score = 0;
    strength = 500;
    level_no = 1;
    objects = 0;
    known_spells = 3;
    cur_spell = 3;
    has_meter = 0;
    has_compass = 0;
    good_seen = 0;
    kills_no = 0;
    wave_kills = 0;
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
    move_cd = 0;
    monster_species = 0;
    monster_align = 2;
    monster_hp = 0;
    monster_weak = 3;
    for (i = 0; i < 4; i++)
        object_used[i] = 0;
    for (i = 0; i < MAXOPP; i++) {
        guard_state[i] = 0;
        guard_x[i] = 8 + (i & 7) * 14;
        guard_y[i] = 40 + (i >> 3) * 4;
        guard_speed[i] = 1;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 12 + i * 18;
        treasure_y[i] = 180;
        treasure_state[i] = 0;
    }
    game_state = 2;
    start_floor();
    set_msg("BUSQUE O ANEL");
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(97082 + frame_no * 97
                               + games * 7919);
    (void)rnd();
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_done[0] = 0; p_done[1] = 0;
    start_quest();
    sfx_flag();
}

static void game_over(void)
{
    int other = 1 - cur_player;
    sync_score();
    p_score[cur_player] = (int)score;
    p_done[cur_player] = 1;
    if (players_mode == 2 && !p_done[other]) {
        cur_player = other;
        start_quest();
        return;
    }
    game_state = 5;
    sync_score();
    draw_game_over();
    if (end_reason == 2)
        sfx_fanfare();
    else
        sfx_bad();
}

static void die(void)
{
    strength = 0;
    deaths++;
    end_reason = 1;
    phase_no = 0;
    tone_set(420, 10, 8, 1);
    game_over();
}

static void reach_spot(void)
{
    if (level_no >= 5) {
        score += 1000 + (unsigned int)strength;
        end_reason = 2;
        phase_no = 0;
        sync_score();
        game_over();
        return;
    }
    objects++;
    treasure_state[objects - 1] = 1;
    score += 500;
    strength += 50;
    if (strength > 600) strength = 600;
    level_no++;
    tone_set(128, 10, 6, 0);
    start_floor();
    set_msg("OBJETO ACHADO!");
    draw_field();
}

static void good_benefit(void)
{
    good_seen++;
    score += 50;
    if (!has_meter) {
        has_meter = 1;
        set_msg("MEDIDOR GANHO!");
    } else if (!has_compass) {
        has_compass = 1;
        set_msg("BUSSOLA GANHA!");
    } else if (known_spells < 10) {
        known_spells++;
        set_msg("MAGIA APRENDIDA!");
    } else {
        strength += 40;
        if (strength > 600) strength = 600;
        set_msg("FORCA +40");
    }
    tone_set(170, 9, 4, 0);
}

static void spawn_encounter(void)
{
    unsigned int r;
    cross_no++;
    spawn_no++;
    if (cross_no == 1) {
        monster_species = 0;       /* dragao mau */
        monster_align = 2;
    } else if (cross_no == 2 || cross_no == 3) {
        monster_species = 6;       /* cavalo bom */
        monster_align = 0;
    } else {
        monster_species = (int)(rnd() % 10U);
        r = rnd() % 100U;
        if (r < 65U)
            monster_align = 2;
        else if (r < 85U)
            monster_align = 1;
        else
            monster_align = 0;
    }
    monster_weak = species_weak[monster_species];
    monster_hp = 90 + level_no * 10;
    attack_cd = 45;
    if (monster_align == 0) {
        phase_no = 2;
        msg_timer = 80;
        good_benefit();
    } else if (monster_align == 1 && (rnd() & 1)) {
        phase_no = 2;
        msg_timer = 80;
        good_benefit();
    } else {
        phase_no = 1;
        set_msg("MONSTRO MAU!");
        tone_set(500, 9, 4, 1);
    }
    sync_score();
    draw_field();
}

static int max_spell(void)
{
    int m = known_spells;
    if (objects > 0)
        m = 10 + objects;
    return m;
}

static void cast_spell(void)
{
    int dmg;
    shots_no++;
    if (cur_spell == 0) {
        phase_no = 0;
        encounter_cd = 150;
        set_msg("FUGIU!");
        tone_set(300, 8, 3, 0);
        sync_score();
        draw_field();
        return;
    }
    if (cur_spell > 10) {
        int oi = cur_spell - 11;
        if (oi >= objects || object_used[oi]) {
            set_msg("SEM OBJETO");
            draw_field();
            return;
        }
        object_used[oi] = 1;
        /* objeto mata a especie certa */
        if ((oi == 0 && monster_species == 4)
            || (oi == 1 && monster_species == 5)
            || (oi == 2 && monster_species == 8)
            || (oi == 3 && monster_species == 2))
            dmg = 999;
        else
            dmg = 30;
    } else if (cur_spell == monster_weak)
        dmg = 55;
    else if (cur_spell <= known_spells)
        dmg = 8;
    else {
        set_msg("NAO CONHECE");
        draw_field();
        return;
    }
    hits_no++;
    monster_hp -= dmg;
    tone_set(dmg > 50 ? 90 : 260, 10, 3, 1);
    if (monster_hp <= 0) {
        monster_hp = 0;
        kills_no++;
        wave_kills++;
        score += 100;
        phase_no = 0;
        encounter_cd = 160;
        set_msg("MONSTRO MORTO!");
    } else
        set_msg(dmg > 50 ? "MAGIA FORTE!" : "MAGIA FRACA");
    sync_score();
    draw_field();
}

static void play_frame(int input)
{
    int left, right, up, down;
    left = right = up = down = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) left = 1;
        if (input & MOVE_RIGHT) right = 1;
        if (input & MOVE_UP) up = 1;
        if (input & MOVE_DOWN) down = 1;
    } else {
        if (held_o) left = 1;
        if (held_p) right = 1;
        if (held_a) up = 1;
        if (held_z) down = 1;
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
    if (msg_timer > 0 && phase_no != 2) {
        msg_timer--;
        if (msg_timer == 0) {
            draw_bottom();
            bottom_key = bottom_key_now();
        }
    }
    /* combate: O/P ou Y/1 escolhe, fogo lanca */
    if (phase_no == 1) {
        if (ev_char == 'O' || ev_char == 'Y') {
            cur_spell--;
            if (cur_spell < 0) cur_spell = 0;
            sync_score();
            draw_header();
            header_key = header_key_now();
        } else if (ev_char == 'P' || ev_char == '1') {
            cur_spell++;
            if (cur_spell > max_spell())
                cur_spell = max_spell();
            sync_score();
            draw_header();
            header_key = header_key_now();
        } else if (ev_char == 'M' || ev_char == '9'
                   || ev_char == '\\' || ev_char == '[') {
            cast_spell();
            if (game_state != 2)
                return;
        }
        if (phase_no == 1) {
            attack_cd--;
            if (attack_cd <= 0) {
                int dmg = 22 + skill_mode * 5
                    + level_no * 2;
                attack_cd = 24;
                strength -= dmg;
                tone_set(420, 10, 4, 1);
                set_msg("MONSTRO ATACA!");
                sync_score();
                if (strength <= 0) {
                    die();
                    return;
                }
                draw_header();
                header_key = header_key_now();
                draw_bottom();
                bottom_key = bottom_key_now();
            }
        }
        sync_score();
        return;
    }
    if (phase_no == 2) {
        msg_timer--;
        if (msg_timer <= 0) {
            phase_no = 0;
            encounter_cd = 140;
            sync_score();
            draw_field();
        }
        return;
    }
    /* explorar o andar */
    if (move_cd > 0)
        move_cd--;
    if (move_cd == 0 && (left || right || up || down)) {
        int nx = cell_x, ny = cell_y;
        if (left) nx--;
        if (right) nx++;
        if (up) ny--;
        if (down) ny++;
        move_cd = 2;
        if (nx < 0 || nx > 99 || ny < 0 || ny > 99) {
            int loss = strength / 10;
            if (loss < 10) loss = 10;
            strength -= loss;
            landed_no++;
            move_cd = 25;
            set_msg("PAREDE! -10%");
            tone_set(500, 10, 5, 1);
            sync_score();
            if (strength <= 0) {
                die();
                return;
            }
            draw_field();
            return;
        }
        cell_x = nx;
        cell_y = ny;
        scroll_no++;
        sync_score();
        if (cell_x == target_x && cell_y == target_y) {
            reach_spot();
            return;
        }
        draw_field();
    }
    if (ev_char == 'M' || ev_char == '9'
        || ev_char == '\\' || ev_char == '[') {
        /* examinar: mostra distancia/bussola */
        msg_timer = 0;
        sync_score();
        draw_bottom();
        bottom_key = bottom_key_now();
        tone_set(170, 7, 2, 0);
    }
    encounter_cd--;
    if (encounter_cd <= 0) {
        encounter_cd = 140;
        spawn_encounter();
        return;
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
    round_no = 9701;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    strength = 500;
    lives = 500;
    level_no = 1;
    objects = 0;
    known_spells = 3;
    cur_spell = 3;
    cell_x = 50;
    cell_y = 50;
    target_x = 60;
    target_y = 40;
    phase_no = 0;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 8 + (i & 7) * 14;
        guard_y[i] = 40 + (i >> 3) * 4;
        guard_speed[i] = 1;
        guard_state[i] = 0;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 12 + i * 18;
        treasure_y[i] = 180;
        treasure_state[i] = 0;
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
                if (skill_mode > 3) skill_mode = 1;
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
