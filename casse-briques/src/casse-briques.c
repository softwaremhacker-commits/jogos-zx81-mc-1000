/*
 * CASSE-BRIQUES ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o titulo da fila era
 * NIGHTFLITE (Hewson Consultants, 1982),
 * mas nao se confirmou edicao ZX81 nas
 * descricoes publicas: e jogo do
 * ZX Spectrum 16K (o antecessor de
 * simulacao de voo da Hewson no ZX81,
 * PILOT, ja foi convertido neste
 * conjunto). O substituto e
 * CASSE-BRIQUES, com edicao ZX81
 * confirmada: ERE Informatique, 1983,
 * ZX81 16K, o quebra-tijolos frances
 * (raquete, bola e parede de tijolos).
 * Titulo e slug casse-briques conferidos
 * com grep -i contra as pastas do
 * repositorio (434 titulos) e contra o
 * CATALOGO-ZX81.md: ausentes dos dois.
 * Pasta reservada nightflite na
 * sequencia 110, sem tocar nas dos
 * agentes paralelos. Recriacao original
 * a partir da descricao publica do
 * genero, sem ROM, codigo ou arte
 * copiados; desenhos de parede, valores
 * e ritmo sao adaptacao declarada.
 * Opcoes no titulo: A dificuldade
 * FACIL/NORMAL/DIFICIL (velocidade da
 * bola), Z raquete larga, 2 velocidade
 * da raquete 1-4. Teclado O/P move,
 * I/Q sobe/desce a raquete, M solta a
 * bola; joystick 1 move e fogo solta,
 * Q e o baixo do joystick 1.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 110, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick.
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
/* ---------------- o jogo: CASSE-BRIQUES ----------------
 * Quebra-tijolos: rebata a bola com a
 * raquete e quebre todos os tijolos da
 * parede. Fileiras de cima valem mais;
 * nos niveis seguintes alguns tijolos
 * aguentam duas boladas e o desenho da
 * parede muda. De vez em quando cai uma
 * capsula: pegando, a raquete alarga ate
 * perder a bola. Bola que passa da
 * raquete custa uma das 3 vidas. Limpar
 * a parede abre o nivel seguinte.
 * I/Q sobem e descem a raquete um pouco
 * (mais perto dos tijolos, mais risco). */
#if defined(SG6)
#define COL_BG     4
#define COL_PADDLE 1
#define COL_BALL   3
#define COL_WALL   2
#define COL_CAP    0
#elif defined(MONO)
#define COL_BG     1
#define COL_PADDLE 0
#define COL_BALL   0
#define COL_WALL   0
#define COL_CAP    0
#else
#define COL_BG     2
#define COL_PADDLE 1
#define COL_BALL   3
#define COL_WALL   0
#define COL_CAP    1
#endif

#define BROWS 5
#define BCOLS 8
#define BRICK_X0 8
#define BRICK_Y0 40
#define BRICK_W 13
#define BRICK_H 6
#define BALL_S 4
#define PAD_H 4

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

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};
/* cor de cada fileira de tijolos */
static const unsigned char row_col[BROWS] = {
    3, 1, 0, 3, 1
};

static int diff_opt, wide_opt, spd_opt;
static int px, py, prev_px, prev_py, pad_w, prev_pad_w;
static int bx, by, prev_bx, prev_by;
static int bdx, bdy, ball_stuck;
static unsigned char brick_hp[BROWS][BCOLS];
static int bricks_left, broken_no;
static int cap_x, cap_y, cap_on, prev_cap_on;
static int prev_cap_x, prev_cap_y;
static int rng_state, prev_input, field_full;
static int stall_no;
static int field_dirty;
static char msg_buf[20];
static char last_lines[5][20];
static int lines_valid;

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

static int ball_speed(void)
{
    return 2 + diff_opt;   /* facil 2, normal 3, dificil 4 */
}

static void draw_brick(int r, int c)
{
    int x, y, hp;
    unsigned char col;
    x = BRICK_X0 + c * 14;
    y = BRICK_Y0 + r * 8;
    hp = brick_hp[r][c];
    if (hp <= 0) {
        box_log(x, y, BRICK_W, BRICK_H, COL_BG);
        return;
    }
#if defined(MONO)
    col = 0;
    box_log(x, y, BRICK_W, BRICK_H, col);
    if (hp >= 2)
        box_log(x + 2, y + 2, BRICK_W - 4, 2, COL_BG);
    else if ((r & 1) == 0)
        box_log(x + 2, y + 2, 3, 2, COL_BG);
#else
    col = row_col[r];
    if (hp >= 2)
        col = 3;
    box_log(x, y, BRICK_W, BRICK_H, col);
#endif
}

static void draw_bricks(void)
{
    int r, c;
    for (r = 0; r < BROWS; r++)
        for (c = 0; c < BCOLS; c++)
            draw_brick(r, c);
}

static void draw_walls(void)
{
    box_log(4, 34, 3, 108, COL_WALL);
    box_log(121, 34, 3, 108, COL_WALL);
    box_log(4, 34, 120, 3, COL_WALL);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11000 + level_no;
    player_x = px;
    player_y = py;
    pfloor_no = (py - 126) / 4;
    target_x = bx;
    target_y = by;
    ball_dx = bdx;
    ball_dy = bdy;
    phase_no = ball_stuck;
    quota_no = bricks_left;
    enemy_no = bricks_left;
    time_left = bricks_left;
    timer_no = bricks_left;
    bullet_no = ball_speed();
    lamp_left = spd_opt + 1;
    holes_no = pad_w;
    speed_no = pad_w;
    trapped_no = cap_on;
    treasure_left = cap_on;
    treasure_got = bottle_no;
    exit_x = cap_on ? cap_x : -20;
    exit_y = cap_on ? cap_y : -20;
    treasure_x[0] = cap_on ? cap_x : -20;
    treasure_y[0] = cap_on ? cap_y : -20;
    treasure_state[0] =
        (unsigned char)(cap_on ? 1 : 0);
    /* primeiro tijolo restante (mira) */
    guard_x[0] = -20;
    guard_y[0] = -20;
    {
        int r, c;
        for (r = 0; r < BROWS; r++)
            for (c = 0; c < BCOLS; c++)
                if (brick_hp[r][c] > 0
                    && guard_x[0] < 0) {
                    guard_x[0] =
                        BRICK_X0 + c * 14 + 6;
                    guard_y[0] = BRICK_Y0 + r * 8;
                }
    }
    facing_no = bdx >= 0 ? 3 : 2;
    dist_no = iabs(bx - px);
    exit_open = bricks_left == 0 ? 1 : 0;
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

static int hud_key_a, hud_key_b;
static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + level_no * 17 + lives;
    kb = bricks_left * 1000 + pad_w * 10 + msg_id;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " NIV", level_no);
    pair(buf, " VID", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TIJ", bricks_left);
    pair(buf, " RAQ", pad_w);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 9, msg_buf, C_TXT);
    else
        draw_line_cached(2, 9, "QUEBRE OS TIJOLOS",
                         C_TXT);
    buf[0] = 0;
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " REC", (int)hi_score);
    draw_line_cached(3, 10, buf, C_ACC);
    lines_valid = 1;
}

static void draw_entities(void)
{
    if (cap_on)
        box_log(cap_x, cap_y, 6, 4, COL_CAP);
    box_log(px, py, pad_w, PAD_H, COL_PADDLE);
    box_log(bx, by, BALL_S, BALL_S, COL_BALL);
}

static void remember_prev(void)
{
    prev_px = px;
    prev_py = py;
    prev_pad_w = pad_w;
    prev_bx = bx;
    prev_by = by;
    prev_cap_on = cap_on;
    prev_cap_x = cap_x;
    prev_cap_y = cap_y;
}

static void draw_field_full(void)
{
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    draw_walls();
    draw_bricks();
    draw_entities();
    remember_prev();
    lines_valid = 0;
    field_full = 0;
    field_dirty = 0;
    draw_hud();
    sync_score();
}

static void draw_field(void)
{
    if (field_full) {
        draw_field_full();
        return;
    }
    /* desenho incremental: apaga so bola,
     * raquete e capsula na posicao anterior;
     * parede de tijolos so quando um quebra */
    box_log(prev_bx, prev_by, BALL_S, BALL_S, COL_BG);
    box_log(prev_px, prev_py, prev_pad_w, PAD_H, COL_BG);
    if (prev_cap_on)
        box_log(prev_cap_x, prev_cap_y, 6, 4, COL_BG);
    if (field_dirty) {
        draw_bricks();
        field_dirty = 0;
    }
    draw_entities();
    remember_prev();
    draw_hud();
    sync_score();
}

static void draw_scene_title(void)
{
    int r, c;
    box_log(0, 0, 128, 80, COL_BG);
    for (r = 0; r < 3; r++)
        for (c = 0; c < BCOLS; c++) {
            brick_hp[r][c] = 1;
            draw_brick(r, c);
        }
    box_log(50, 70, 28, 4, COL_PADDLE);
    box_log(62, 62, 4, 4, COL_BALL);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "CASSE-BRIQUES", "ERE 1983 ZX81",
        "M TECLADO", "FOGO JOYSTICK"};
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 4, 5);
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    scat(buf, wide_opt ? "Z RAQ LARGA"
                       : "Z RAQ NORMAL");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[6] = {"AJUDA",
        "QUEBRE OS TIJOLOS",
        "OP MOVE M SOLTA",
        "IQ SOBE DESCE",
        "CAPSULA ALARGA",
        "ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 6, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " FASES ", kills_no);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void serve_ball(void)
{
    pad_w = wide_opt ? 28 : 20;
    px = 64 - pad_w / 2;
    py = 130;
    ball_stuck = 1;
    bdx = 1;
    bdy = -ball_speed();
    bx = px + pad_w / 2 - 2;
    by = py - BALL_S;
    cap_on = 0;
    prev_cap_on = 0;
}

static void setup_level(void)
{
    int r, c, pat, on;
    pat = (level_no - 1) & 3;
    bricks_left = 0;
    for (r = 0; r < BROWS; r++) {
        for (c = 0; c < BCOLS; c++) {
            /* passos simples, sem soma de
             * comparacoes booleanas */
            on = 1;
            if (pat == 1) {
                if ((c & 1) == (r & 1))
                    on = 0;
                if (r == 0 || r == BROWS - 1)
                    on = 1;
            } else if (pat == 2) {
                if (c < r - 1)
                    on = 0;
                if (c > BCOLS - r)
                    on = 0;
            } else if (pat == 3) {
                if (r == 2 && c >= 3 && c <= 4)
                    on = 0;
            }
            if (!on) {
                brick_hp[r][c] = 0;
            } else {
                brick_hp[r][c] = 1;
                if (level_no >= 2 && r == 0)
                    brick_hp[r][c] = 2;
                if (diff_opt == 2 && r <= 1)
                    brick_hp[r][c] = 2;
                bricks_left++;
            }
        }
    }
    broken_no = 0;
    stall_no = 0;
    serve_ball();
    field_full = 1;
    set_msg("M SOLTA A BOLA");
    game_state = 2;
    prev_input = read_input();
    draw_field();
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    digs_no = 0;
    bonks_no = 0;
    bottle_no = 0;
    spawn_no = 0;
    rng_state = 12345 + frame_no * 37;
    games++;
    setup_level();
}

static void game_over(void)
{
    game_state = 5;
    sync_score();
    draw_game_over();
}

static void add_score(int pts)
{
    score += (unsigned int)pts;
    if (score > hi_score)
        hi_score = score;
}

static void level_cleared(void)
{
    kills_no++;
    add_score(100 + lives * 25);
    set_msg("PAREDE LIMPA");
    draw_field();
    sfx_fanfare();
    level_no++;
    setup_level();
    draw_field();
}

static void lose_life(void)
{
    deaths++;
    end_reason = 1;
    set_msg("PERDEU A BOLA");
    draw_field();
    sfx_boom();
    lives--;
    if (lives <= 0) {
        game_over();
        return;
    }
    serve_ball();
    set_msg("M SOLTA A BOLA");
    field_full = 1;
    draw_field();
}

static void hit_brick(void)
{
    int cx, cy, c, r, hp;
    cx = bx + 2;
    cy = by + 2;
    if (cy < BRICK_Y0)
        return;
    if (cy >= BRICK_Y0 + BROWS * 8)
        return;
    if (cx < BRICK_X0)
        return;
    if (cx >= BRICK_X0 + BCOLS * 14)
        return;
    c = (cx - BRICK_X0) / 14;
    r = (cy - BRICK_Y0) / 8;
    /* dentro do vao entre tijolos nao conta */
    if ((cx - BRICK_X0) % 14 >= BRICK_W)
        return;
    if ((cy - BRICK_Y0) % 8 >= BRICK_H)
        return;
    hp = brick_hp[r][c];
    if (hp <= 0)
        return;
    hp--;
    brick_hp[r][c] = (unsigned char)hp;
    field_dirty = 1;
    /* bateu por cima/baixo inverte o dy;
     * bateu de lado inverte o dx */
    if (prev_by + 2 < BRICK_Y0 + r * 8
        || prev_by + 2 >= BRICK_Y0 + r * 8 + BRICK_H)
        bdy = -bdy;
    else if (bdx != 0)
        bdx = -bdx;
    else
        bdy = -bdy;
    if (hp > 0) {
        set_msg("TIJOLO DURO");
        sfx_bad();
        return;
    }
    bricks_left--;
    broken_no++;
    stall_no = 0;
    hits_no++;
    add_score((BROWS - r) * 10);
    set_msg("TIJOLO QUEBRADO");
    sfx_flag();
    /* capsula a cada 8 tijolos quebrados */
    if ((broken_no % 8) == 0 && !cap_on) {
        cap_on = 1;
        cap_x = BRICK_X0 + c * 14 + 3;
        cap_y = BRICK_Y0 + r * 8 + 6;
        spawn_no++;
    }
}

static void play_frame(int input)
{
    int edge, sp, rel;
    edge = input & ~prev_input;
    prev_input = input;
    sp = spd_opt + 1;
    if (input & MOVE_LEFT)
        px -= sp;
    if (input & MOVE_RIGHT)
        px += sp;
    if (input & MOVE_UP)
        py -= 1;
    if (input & MOVE_DOWN)
        py += 1;
    if (px < 7) px = 7;
    if (px > 121 - pad_w) px = 121 - pad_w;
    if (py < 126) py = 126;
    if (py > 138) py = 138;
    if (ball_stuck) {
        bx = px + pad_w / 2 - 2;
        by = py - BALL_S;
        if (edge & MOVE_FIRE) {
            ball_stuck = 0;
            bdx = (input & MOVE_LEFT) ? -1 : 1;
            bdy = -ball_speed();
            shots_no++;
            set_msg("QUEBRE OS TIJOLOS");
            sfx_ok();
        }
        draw_field();
        return;
    }
    bx += bdx;
    by += bdy;
    if (bx <= 7) {
        bx = 7;
        if (bdx < 0) bdx = -bdx;
        bonks_no++;
        sfx_ok();
    }
    if (bx >= 117) {
        bx = 117;
        if (bdx > 0) bdx = -bdx;
        bonks_no++;
        sfx_ok();
    }
    if (by <= 37) {
        by = 37;
        if (bdy < 0) bdy = -bdy;
        bonks_no++;
        sfx_ok();
    }
    hit_brick();
    if (bricks_left <= 0) {
        level_cleared();
        return;
    }
    /* rebote na raquete: o ponto de contato
     * manda no angulo de saida */
    if (bdy > 0 && by + BALL_S >= py
        && by < py + PAD_H
        && bx + BALL_S > px && bx < px + pad_w) {
        by = py - BALL_S;
        bdy = -ball_speed();
        rel = (bx + 2) - (px + pad_w / 2);
        bdx = rel / 4;
        if (bdx > 2) bdx = 2;
        if (bdx < -2) bdx = -2;
        if (bdx == 0)
            bdx = rel >= 0 ? 1 : -1;
        digs_no++;
        /* anti-laco: muito rebote sem quebrar
         * tijolo muda o angulo da bola */
        stall_no++;
        if (stall_no >= 10) {
            stall_no = 0;
            if (bdx == 2) bdx = 1;
            else if (bdx == -2) bdx = -1;
            else bdx = bdx * 2;
            set_msg("BOLA MUDA ANGULO");
        }
        sfx_ok();
    }
    if (cap_on) {
        cap_y += 1;
        if (cap_y + 4 >= py && cap_y < py + PAD_H
            && cap_x + 6 > px && cap_x < px + pad_w) {
            cap_on = 0;
            bottle_no++;
            add_score(50);
            if (pad_w < 32)
                pad_w = 32;
            if (px > 121 - pad_w)
                px = 121 - pad_w;
            set_msg("RAQUETE LARGA");
            sfx_flag();
        } else if (cap_y > 142) {
            cap_on = 0;
        }
    }
    if (by > 142) {
        lose_life();
        return;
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
    round_no = 11001;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    diff_opt = 1;
    wide_opt = 0;
    spd_opt = 1;
    px = 54;
    py = 130;
    pad_w = 20;
    bx = 62;
    by = 126;
    bdx = 1;
    bdy = -3;
    ball_stuck = 1;
    bricks_left = 40;
    cap_on = 0;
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
    sync_score();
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
                draw_title_status();
            } else if (ev_char == 'Z') {
                wide_opt = wide_opt ? 0 : 1;
                players_mode = wide_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                spd_opt++;
                if (spd_opt > 3) spd_opt = 0;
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
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                prev_input = read_input();
                field_full = 1;
                draw_field();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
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
