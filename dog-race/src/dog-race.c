/*
 * DOG RACE ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricoes
 * publicas: Dog Race, EZRA GROUP II,
 * 1K, ZX81/TS 1000 (catalogo Timex/
 * Sinclair); a lista NVG/World of
 * Spectrum registra Dog Race. ZX81
 * (dogs.p). Ano nao localizado nas
 * descricoes consultadas. A descricao
 * irma Dog Races, da mesma editora,
 * resume a mecanica: ver os caes
 * perseguirem o coelho e adivinhar o
 * vencedor. Titulo e slug dog-race
 * conferidos com grep -i contra o
 * CATALOGO-ZX81.md e as pastas do
 * repositorio (442 titulos): ausentes
 * dos dois (so Night Gunner e Klingons
 * citam dog). Recriacao original a
 * partir dessa descricao, sem ROM,
 * codigo ou arte copiados. Adaptacoes
 * declaradas: aposta em pontos com
 * cotacao pela forma, segundo lugar
 * devolve metade, campeonato de 8
 * corridas, valores e ritmo sao desta
 * conversao. Opcoes no titulo: A
 * velocidade LENTA/NORMAL/RAPIDA,
 * Z caes 6/4/5, 2 forma sim/nao.
 * Teclado: 1-6 escolhe o cao, O/P
 * ajusta a aposta, M larga; joystick
 * 1: cima/baixo escolhe (Q e o baixo),
 * esquerda/direita aposta, fogo larga.
 * Nao misture os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 112, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental
 * na corrida.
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
static unsigned long ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[19] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD, 0xF7,
         0xEF, 0xDF, 0xBF};
    static const unsigned char mask[19] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04, 0x10,
         0x10, 0x10, 0x10};
    static const char chars[19] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q', '3',
         '4', '5', '6'};
    unsigned long cur = 0;
    int i;
    for (i = 0; i < 19; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (1UL << i);
    ev_char = 0;
    for (i = 0; i < 19; i++)
        if ((cur & (1UL << i)) && !(ev_prev & (1UL << i))) {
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
    if (y1 & 0x02) input |= MOVE_UP;      /* I / joystick sobe */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        if (y1 & 0x08) input |= MOVE_LEFT;   /* joystick esq ou Y */
        if (y1 & 0x10) input |= MOVE_RIGHT;  /* joystick dir ou 1 */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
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

/* ---------------- o jogo: DOG RACE ----------------
 * Adivinhe o vencedor: escolha um cao,
 * ajuste a aposta e veja os caes
 * perseguirem o coelho ate a chegada.
 * A forma de cada cao (estrelas) manda
 * na cotacao: cao em forma paga menos
 * e corre com vantagem. Vencer paga
 * aposta x cotacao; segundo lugar
 * devolve metade. Campeonato de 8
 * corridas com 200 pontos iniciais;
 * acaba tambem se o saldo nao cobrir
 * a aposta minima. Valores, cotacoes
 * e ritmo sao adaptacao declarada. */
#if defined(SG6)
#define COL_BG     4
#define COL_LINE   2
#define COL_RAB    1
#define COL_CUR    3
#define COL_FIN    1
#elif defined(MONO)
#define COL_BG     1
#define COL_LINE   0
#define COL_RAB    0
#define COL_CUR    0
#define COL_FIN    0
#else
#define COL_BG     2
#define COL_LINE   0
#define COL_RAB    1
#define COL_CUR    3
#define COL_FIN    1
#endif

#define TRACK_LEN 96
#define RACES_MAX 8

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
int chosen_no, winner_no, second_no, bet_no;
int odds_no, payout_no, money_no, dogs_no, leader_no;

static const char *const mode_tab[3] = {
    "LENTA", "NORMAL", "RAPIDA"
};
static const int dogs_tab[3] = {6, 4, 5};
#if defined(SG6)
static const unsigned char dog_col[6] = {3, 1, 0, 2, 3, 1};
#elif defined(MONO)
static const unsigned char dog_col[6] = {0, 0, 0, 0, 0, 0};
#else
static const unsigned char dog_col[6] = {3, 1, 0, 3, 1, 0};
#endif

static int diff_opt, theme_opt, dica_opt;
static int dog_pos[6], dog_prev[6];
static int dog_form[6], dog_odds[6];
static int rabbit_x, rabbit_prev;
static int race_tick, prev_state;
static unsigned int rng_state;
static int prev_input;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;
static int hud_key_a, hud_key_b;

static int rnd(int n)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)n);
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

/* texto pequeno em coordenadas logicas
 * 128x192 (SG6: mini-letra de bloco) */
static void small_text(int x, int y, const char *s,
                       unsigned char c)
{
#ifdef SG6
    mini_text(x >> 1, y >> 2, s, c);
#else
    draw_text_xy(x, y, s, c, 1);
#endif
}

static int lane_y(int i) { return 52 + i * 18; }

/* cao de perfil olhando para a direita,
 * patas alternam com a fase */
static void draw_dog(int x, int y, unsigned char c,
                     int phase)
{
#ifdef SG6
    int ex, ey;
    ex = x >> 1;
    ey = y >> 2;
    rect_el(ex, ey + 1, 5, 1, c);
    rect_el(ex + 5, ey, 2, 2, c);
    rect_el(ex - 1, ey, 1, 1, c);
    if (phase & 1) {
        rect_el(ex, ey + 2, 1, 1, c);
        rect_el(ex + 4, ey + 2, 1, 1, c);
    } else {
        rect_el(ex + 1, ey + 2, 1, 1, c);
        rect_el(ex + 3, ey + 2, 1, 1, c);
    }
    return;
#endif
    box_log(x, y + 3, 10, 4, c);          /* corpo */
    box_log(x + 9, y, 4, 4, c);           /* cabeca */
    box_log(x + 12, y + 2, 2, 2, c);      /* focinho */
    box_log(x + 9, y - 2, 2, 2, c);       /* orelha */
    box_log(x - 2, y + 1, 3, 2, c);       /* rabo */
    if (phase & 1) {
        box_log(x + 1, y + 7, 2, 4, c);
        box_log(x + 7, y + 7, 2, 4, c);
    } else {
        box_log(x + 3, y + 7, 2, 4, c);
        box_log(x + 5, y + 7, 2, 4, c);
    }
}

static void erase_dog(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 2, y >> 2, 10, 3, COL_BG);
#else
    box_log(x - 3, y - 3, 18, 15, COL_BG);
#endif
}

static void draw_rabbit(int x, int y)
{
#ifdef SG6
    int ex, ey;
    ex = x >> 1;
    ey = y >> 2;
    rect_el(ex, ey + 1, 4, 1, COL_RAB);
    rect_el(ex + 4, ey, 2, 2, COL_RAB);
    rect_el(ex + 4, ey - 1, 1, 1, COL_RAB);
    rect_el(ex - 1, ey + 1, 1, 1, COL_RAB);
    rect_el(ex, ey + 2, 1, 1, COL_RAB);
    rect_el(ex + 3, ey + 2, 1, 1, COL_RAB);
    return;
#endif
    box_log(x, y + 3, 7, 4, COL_RAB);
    box_log(x + 6, y + 1, 3, 3, COL_RAB);
    box_log(x + 6, y - 3, 2, 4, COL_RAB);  /* orelha */
    box_log(x - 2, y + 3, 2, 2, COL_RAB);  /* rabo */
    box_log(x + 1, y + 7, 2, 3, COL_RAB);
    box_log(x + 5, y + 7, 2, 3, COL_RAB);
}

static void sync_score(void)
{
    score = (unsigned int)money_no;
    if (score > hi_score)
        hi_score = score;
    round_no = 11200 + level_no;
    player_x = 14 + dog_pos[chosen_no];
    player_y = lane_y(chosen_no);
    cell_x = chosen_no;
    cell_y = bet_no / 10;
    target_x = leader_no;
    target_y = winner_no + 1;
    phase_no = game_state == 6 ? 1
        : game_state == 4 ? 2 : 0;
    quota_no = dogs_no;
    enemy_no = dogs_no;
    time_left = RACES_MAX - level_no;
    timer_no = time_left;
    treasure_left = time_left;
    treasure_got = hits_no;
    kills_no = hits_no;
    bullet_no = bet_no;
    lamp_left = dica_opt;
    speed_no = diff_opt;
    facing_no = theme_opt;
    dist_no = leader_no;
    exit_open = winner_no >= 0 ? 1 : 0;
    guard_x[0] = chosen_no;
    guard_y[0] = winner_no;
    holes_no = dogs_no;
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
    ka = money_no * 131 + level_no * 17 + bet_no;
    kb = chosen_no * 1000 + msg_id * 10 + game_state;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", money_no);
    pair(buf, " COR", level_no);
    scat(buf, "/8");
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CAO", chosen_no + 1);
    pair(buf, " AP", bet_no);
    pair(buf, " COT", dog_odds[chosen_no]);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, "ESCOLHA O CAO",
                         C_TXT);
    lines_valid = 1;
}

/* linha de aposta de um cao */
static void draw_bet_row(int i)
{
    char buf[36];
    int y, j;
    y = lane_y(i);
    box_log(0, y - 4, 128, 18, COL_BG);
    if (i == chosen_no) {
        box_log(0, y - 4, 128, 2, COL_CUR);
        box_log(0, y + 12, 128, 2, COL_CUR);
    }
    buf[0] = 0;
    pair(buf, "", i + 1);
    small_text(4, y, buf, C_TXT);
    draw_dog(16, y, dog_col[i], 1);
    buf[0] = 0;
    scat(buf, "F");
    if (dica_opt) {
        for (j = 0; j < dog_form[i]; j++)
            scat(buf, "+");
        for (j = dog_form[i]; j < 5; j++)
            scat(buf, "-");
    } else
        scat(buf, "?????");
    pair(buf, " COT", dog_odds[i]);
    small_text(34, y + 2, buf, C_TXT);
}

static void draw_betting(void)
{
    int i;
    clear_screen();
    for (i = 0; i < dogs_no; i++)
        draw_bet_row(i);
    small_text(8, 164, "1-6 CAO O/P AP",
               C_ACC);
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void draw_finish(void)
{
    int i, y;
    for (i = 0; i < 16; i++) {
        y = 50 + i * 8;
        if (y > 158) break;
        box_log(112, y, 4, 4,
                (i & 1) ? COL_BG : COL_FIN);
        box_log(116, y, 4, 4,
                (i & 1) ? COL_FIN : COL_BG);
    }
}

/* pista: raias, chegada quadriculada
 * e coelho na raia de cima */
static void draw_track(void)
{
    int i, y;
    clear_screen();
    box_log(0, 48, 128, 2, COL_LINE);
    for (i = 0; i < dogs_no; i++) {
        y = lane_y(i);
        box_log(0, y + 13, 128, 2, COL_LINE);
        {
            char buf[4];
            buf[0] = 0;
            pair(buf, "", i + 1);
            small_text(4, y + 2, buf, C_TXT);
        }
        if (i == chosen_no)
            box_log(0, y - 4, 8, 2, COL_CUR);
    }
    draw_finish();
    rabbit_prev = rabbit_x;
    draw_rabbit(rabbit_x, 36);
    for (i = 0; i < dogs_no; i++) {
        dog_prev[i] = dog_pos[i];
        draw_dog(14 + dog_pos[i], lane_y(i),
                 dog_col[i], 0);
    }
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA H AJUDA", "ADIVINHE QUEM"
    };
    int i;
    clear_screen();
    panel_line(0, "DOG RACE", C_ACC);
    panel_line(1, "CORRIDA DE CAES", C_TXT);
    draw_rabbit(104, 36);
    for (i = 0; i < 3; i++)
        draw_dog(16 + i * 26, 58 + i * 16,
                 dog_col[i], 1);
    box_log(0, 52, 128, 2, COL_LINE);
    box_log(0, 106, 128, 2, COL_LINE);
    panel_lines(ls, 2, 7);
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
    pair(buf, "Z CAES ", dogs_tab[theme_opt]);
    pair(buf, " REC", (int)hi_score);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 FORMA ");
    scat(buf, dica_opt ? "SIM" : "NAO");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "ESCOLHA E APOSTE",
        "FORMA ALTA PAGA",
        "MENOS. VENCER",
        "PAGA APOSTA X",
        "COT. SEGUNDO",
        "DEVOLVE METADE",
        "8 CORRIDAS",
        "JOY CIMA BAIXO"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_rabbit(56, 52);
    draw_dog(24, 80, dog_col[0], 1);
    draw_dog(64, 100, dog_col[1], 1);
    panel_line(0, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PONTOS ", money_no);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VITORIAS ", hits_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_race(void)
{
    int i;
    dogs_no = dogs_tab[theme_opt];
    for (i = 0; i < 6; i++) {
        dog_pos[i] = 0;
        dog_prev[i] = 0;
        dog_form[i] = 1 + rnd(5);
        dog_odds[i] = 7 - dog_form[i];
    }
    if (chosen_no >= dogs_no)
        chosen_no = 0;
    if (bet_no > money_no)
        bet_no = money_no;
    if (bet_no < 10)
        bet_no = 10;
    winner_no = -1;
    second_no = -1;
    payout_no = 0;
    leader_no = 0;
    rabbit_x = 30;
    race_tick = 0;
    lives = RACES_MAX - level_no + 1;
    set_msg("");
    game_state = 2;
    draw_betting();
    prev_input = read_input();
}

static void setup_game(void)
{
    games++;
    money_no = 200;
    score = 200;
    level_no = 1;
    hits_no = 0;
    deaths = 0;
    shots_no = 0;
    end_reason = 0;
    chosen_no = 0;
    bet_no = 20;
    odds_no = 0;
    rng_state = (unsigned int)(12345 + frame_no * 37);
    setup_race();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    draw_game_over();
    sync_score();
}

static void finish_race(void)
{
    int i, best, second;
    best = 0;
    for (i = 1; i < dogs_no; i++)
        if (dog_pos[i] > dog_pos[best])
            best = i;
    winner_no = best;
    second = -1;
    for (i = 0; i < dogs_no; i++) {
        if (i == best) continue;
        if (second < 0
            || dog_pos[i] > dog_pos[second])
            second = i;
    }
    second_no = second;
    leader_no = dog_pos[best];
    if (chosen_no == winner_no) {
        payout_no = bet_no * odds_no;
        hits_no++;
        sfx_fanfare();
        set_msg("VENCEU M SEGUE");
    } else if (chosen_no == second_no) {
        payout_no = bet_no / 2;
        sfx_flag();
        set_msg("SEGUNDO M SEGUE");
    } else {
        payout_no = 0;
        deaths++;
        sfx_boom();
        set_msg("PERDEU M SEGUE");
    }
    money_no += payout_no;
    game_state = 4;
    draw_hud();
    sync_score();
}

static void launch_race(void)
{
    odds_no = dog_odds[chosen_no];
    money_no -= bet_no;
    shots_no++;
    race_tick = 0;
    set_msg("ATRAS DO COELHO");
    game_state = 6;
    draw_track();
    sfx_flag();
}

static void race_frame(void)
{
    int i, step, every, done;
    race_tick++;
    every = diff_opt == 0 ? 3 : diff_opt == 1 ? 2 : 1;
    if (race_tick % every)
        return;
    done = 0;
    leader_no = 0;
    for (i = 0; i < dogs_no; i++) {
        step = rnd(3);
        if (dog_form[i] >= 3 && rnd(10) < dog_form[i] - 2)
            step++;
        dog_pos[i] += step;
        if (dog_pos[i] > TRACK_LEN)
            dog_pos[i] = TRACK_LEN;
        if (dog_pos[i] > leader_no)
            leader_no = dog_pos[i];
        if (dog_pos[i] >= TRACK_LEN)
            done = 1;
    }
    /* desenho incremental: apaga so a
     * caixa antiga de cada cao que andou */
    for (i = 0; i < dogs_no; i++) {
        if (dog_pos[i] != dog_prev[i]) {
            erase_dog(14 + dog_prev[i], lane_y(i));
            box_log(0, lane_y(i) + 13, 128, 2,
                    COL_LINE);
            draw_dog(14 + dog_pos[i], lane_y(i),
                     dog_col[i], race_tick);
            dog_prev[i] = dog_pos[i];
        }
    }
    draw_finish();
    rabbit_x = 30 + leader_no;
    if (rabbit_x > 116) rabbit_x = 116;
    if (rabbit_x != rabbit_prev) {
#ifdef SG6
        rect_el((rabbit_prev >> 1) - 2, 8, 10, 4,
                COL_BG);
#else
        box_log(rabbit_prev - 3, 33, 16, 14, COL_BG);
#endif
        box_log(0, 48, 128, 2, COL_LINE);
        draw_rabbit(rabbit_x, 36);
        rabbit_prev = rabbit_x;
    }
    if ((race_tick & 7) == 0)
        sfx_ok();
    sync_score();
    if (done)
        finish_race();
}

static void pick_dog(int i)
{
    int old;
    if (i < 0 || i >= dogs_no || i == chosen_no)
        return;
    old = chosen_no;
    chosen_no = i;
    draw_bet_row(old);
    draw_bet_row(chosen_no);
    sfx_flag();
    draw_hud();
    sync_score();
}

static void adjust_bet(int delta)
{
    int nb;
    nb = bet_no + delta;
    if (nb < 10) nb = 10;
    if (nb > 100) nb = 100;
    if (nb > money_no) nb = money_no;
    if (nb == bet_no)
        return;
    bet_no = nb;
    sfx_flag();
    draw_hud();
    sync_score();
}

static void betting_frame(int input)
{
    int edge;
    if (!control_joystick_mode) {
        if (ev_char >= '1' && ev_char <= '6')
            pick_dog(ev_char - '1');
        else if (ev_char == 'O')
            adjust_bet(-10);
        else if (ev_char == 'P')
            adjust_bet(10);
        else if (ev_char == 'M')
            launch_race();
        return;
    }
    edge = input & ~prev_input;
    prev_input = input;
    if (edge & MOVE_DOWN)
        pick_dog(chosen_no + 1 >= dogs_no
                 ? 0 : chosen_no + 1);
    else if (edge & MOVE_UP)
        pick_dog(chosen_no <= 0
                 ? dogs_no - 1 : chosen_no - 1);
    else if (edge & MOVE_LEFT)
        adjust_bet(-10);
    else if (edge & MOVE_RIGHT)
        adjust_bet(10);
    else if (edge & MOVE_FIRE)
        launch_race();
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
    round_no = 11201;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = RACES_MAX;
    level_no = 1;
    diff_opt = 1;
    theme_opt = 0;
    dica_opt = 1;
    chosen_no = 0;
    bet_no = 20;
    money_no = 0;
    dogs_no = 6;
    winner_no = -1;
    second_no = -1;
    leader_no = 0;
    rng_state = 12345;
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
    /* valores iniciais das raias p/ sync */
    {
        int i;
        for (i = 0; i < 6; i++) {
            dog_pos[i] = 0;
            dog_form[i] = 3;
            dog_odds[i] = 4;
        }
    }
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
                theme_opt++;
                if (theme_opt > 2) theme_opt = 0;
                players_mode = theme_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                dica_opt = dica_opt ? 0 : 1;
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
            if ((control_joystick_mode && ev_char == '9')
                || (!control_joystick_mode
                    && (ev_char == 'M'
                        || ev_char == '['))) {
                if (level_no >= RACES_MAX
                    || money_no < 10)
                    game_over();
                else {
                    level_no++;
                    setup_race();
                }
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = prev_state;
                if (prev_state == 6)
                    draw_track();
                else
                    draw_betting();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == '['
                && !control_joystick_mode) {
                prev_state = 2;
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA",
                           C_TXT);
            } else
                betting_frame(input);
        } else if (game_state == 6) {
            if (ev_char == '['
                && !control_joystick_mode) {
                prev_state = 6;
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA",
                           C_TXT);
            } else
                race_frame();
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
