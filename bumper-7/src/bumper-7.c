/*
 * BUMPER 7 ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Metroid
 * Prime 4: Beyond (2025, Nintendo Switch
 * e Switch 2), sem edicao ZX81. O
 * substituto e BUMPER 7 (1981), classico
 * ZX81 de 1K da Axis Software. As regras
 * originais nao estao documentadas na
 * fonte consultada; esta e recriacao
 * livre a partir do titulo (rebatedor,
 * bola e sete bumpers), sem afirmar
 * fidelidade as regras do cassete.
 * Slug "bumper-7" ausente dos 376
 * titulos do repositorio e da sequencia
 * 95, reservado nesta sequencia.
 * Recriacao original, sem ROM, codigo
 * ou arte copiados.
 * Adaptacoes declaradas: bumpers de dois
 * toques valendo 50, tijolos de 10,
 * bonus de mesa limpa 200, empurrao da
 * mesa com tilt aos tres empurroes,
 * saque com M/fogo (automatico apos
 * 5s), nivel S 1-3 (velocidade da bola
 * e largura do rebatedor), recorde e
 * dois jogadores alternando a bola
 * (tecla 2 no titulo).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 95, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, desenho incremental,
 * Q=baixo do joystick 1 (empurra a bola
 * para baixo), quem comeca escolhe
 * teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, placar em letras de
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
/* CG6: grama verde, faixa amarela,
 * pista azul, carro vermelho */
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
    /* H M 9 T espaco ENTER A Z S 2-8 na matriz
     * (1 e 9 sao direita/fogo do joystick:
     * esses jogos entram pelo cursor) */
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7,
         0xFD, 0xFB, 0xF7, 0xFB, 0xF7, 0xEF,
         0xDF, 0xBF, 0x7F, 0xFE};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08,
         0x01, 0x08, 0x04, 0x10, 0x10, 0x10,
         0x10, 0x10, 0x10, 0x20};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[',
         'A', 'Z', 'S', '2', '3', '4',
         '5', '6', '7', '8'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 16; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)((unsigned int)1 << i);
    ev_char = 0;
    for (i = 0; i < 16; i++)
        if ((cur & ((unsigned int)1 << i))
            && !(ev_prev & ((unsigned int)1 << i))) {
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
/* ---------------- o jogo: SUPER INVADERS ----------------
 * SUPER INVADERS (1982), ZX81. Adaptacoes no cabecalho. */
/* ---------------- o jogo: BUMPER 7 ----------------
 * BUMPER 7 (1981), ZX81 1K, Axis
 * Software. As regras originais nao
 * estao documentadas na fonte
 * consultada; esta e uma recriacao
 * livre a partir do titulo: rebatedor,
 * bola e sete bumpers para derrubar,
 * sem afirmar fidelidade as regras do
 * cassete de 1K. */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAYER 1
#define COL_BUMPER 3
#define COL_BRICK  0
#define COL_BALL   1
#define COL_WALL   2
#define COL_DARK   4
#define COL_LIGHT  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_PLAYER 0
#define COL_BUMPER 0
#define COL_BRICK  0
#define COL_BALL   0
#define COL_WALL   0
#define COL_DARK   0
#define COL_LIGHT  1
#else
/* CG6: mesa azul, rebatedor amarelo,
 * bumpers vermelhos, tijolos verdes */
#define COL_BG     2
#define COL_PLAYER 1
#define COL_BUMPER 3
#define COL_BRICK  0
#define COL_BALL   1
#define COL_WALL   0
#define COL_DARK   2
#define COL_LIGHT  1
#endif

#define MAXOPP 7
#define MAXPICK 8
#define FIELD_TOP 24
#define FIELD_BOT 176
#define PADDLE_Y 164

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
int game_no, menu_no;
int treasure_x[MAXPICK], treasure_y[MAXPICK];
int treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
int guard_state[MAXOPP];
int guard_speed[MAXOPP];
unsigned char maze_cells[128];
static int header_cache, header2_cache, msg_cache;
static unsigned int rng_state;
static int ball_cx, ball_cy, ball_dx, ball_dy;
static int prev_px, prev_bx, prev_by;
static int prev_held, grace_no, tilt_no, tilt_cd;
static int paddle_w, serve_cd;
static int p_score[2], p_lives[2], p_done[2];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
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

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw <= bx) return 0;
    if (bx + bw <= ax) return 0;
    if (ay + ah <= by) return 0;
    if (by + bh <= ay) return 0;
    return 1;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9500 + level_no;
    guard_no = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i] > 0)
            guard_no++;
    enemy_no = guard_no;
    time_left = guard_no;
    kills_no = hits_no;
    lamp_left = lives;
    cell_x = player_x >> 3;
    cell_y = tilt_no;
    facing_no = ball_dx + 4;
    speed_no = ball_dy;
    dist_no = cross_no;
    scroll_no = serve_cd;
    exit_x = ball_cx;
    exit_y = ball_cy;
    target_x = ball_cx;
    target_y = ball_cy;
    reveal_no = tilt_no;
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

static void draw_header(void)
{
    char buf[48];
    int code = (int)score + (int)hi_score * 3;
    int code2 = level_no * 101 + lives * 17
        + enemy_no * 7 + cur_player * 1000;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " R", (int)hi_score);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
        small_text_at(2, buf, C_TXT);
#endif
    }
    if (code2 != header2_cache) {
        header2_cache = code2;
        buf[0] = 0;
#ifdef SG6
        header_cache = -30000;
        draw_header();
        return;
#else
        pair(buf, "VIDAS ", lives);
        pair(buf, " ONDA ", level_no);
        pair(buf, " RESTAM ", enemy_no);
        pair(buf, " J", cur_player + 1);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    char buf[40];
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
    buf[0] = 0;
    if (msg_id == 1)
        scat(buf, "BOLA PERDIDA!");
    else if (msg_id == 2)
        scat(buf, "MESA LIMPA! BONUS 200");
    else if (msg_id == 3)
        scat(buf, "BUMPER! +50");
    else if (msg_id == 4)
        scat(buf, "TILT! MESA TRAVOU");
    else if (msg_id == 5)
        scat(buf, "M OU FOGO LANCA");
    else
        scat(buf, "O P MOVE - A Z EMPURRA");
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

/* ---------- desenho ---------- */

static void draw_bumper(int i)
{
    int x = guard_x[i], y = guard_y[i];
    box_log(x, y, 12, 12, COL_BG);
    if (guard_state[i] <= 0) {
        box_log(x + 5, y + 5, 2, 2, COL_WALL);
        return;
    }
    box_log(x + 3, y, 6, 2, COL_BUMPER);
    box_log(x + 1, y + 2, 10, 8, COL_BUMPER);
    box_log(x + 3, y + 10, 6, 2, COL_BUMPER);
    box_log(x + 4, y + 4, 4, 4,
            guard_state[i] > 1 ? COL_LIGHT : COL_DARK);
}

static void draw_brick(int i)
{
    box_log(treasure_x[i], treasure_y[i], 12, 6,
            treasure_state[i] ? COL_BRICK : COL_BG);
    if (treasure_state[i])
        box_log(treasure_x[i] + 5, treasure_y[i] + 2,
                2, 2, COL_BG);
}

static void draw_paddle_at(int x)
{
    box_log(x, PADDLE_Y, paddle_w, 4, COL_PLAYER);
    box_log(x + 2, PADDLE_Y - 2, paddle_w - 4, 2,
            COL_PLAYER);
}

static void draw_field(void)
{
    int i;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    box_log(0, FIELD_TOP, 128, 3, COL_WALL);
    box_log(0, FIELD_TOP, 3, 152, COL_WALL);
    box_log(125, FIELD_TOP, 3, 152, COL_WALL);
    for (i = 0; i < MAXOPP; i++)
        draw_bumper(i);
    for (i = 0; i < MAXPICK; i++)
        draw_brick(i);
    sync_score();
    box_log(ball_cx, ball_cy, 4, 4, COL_BALL);
    draw_paddle_at(player_x);
    prev_px = player_x;
    prev_bx = ball_cx;
    prev_by = ball_cy;
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
    static const int bx[7] = {14, 42, 70, 98, 28, 56, 84};
    static const int by[7] = {6, 6, 6, 6, 18, 18, 18};
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = bx[i];
        guard_y[i] = by[i];
        guard_state[i] = 2;
        draw_bumper(i);
    }
}

static void draw_title(void)
{
    static const char *const ls[6] = {"BUMPER",
        "SEVEN", "ZX81 1981",
        "DERRUBE OS 7", "BUMPERS DA MESA",
        "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 3);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
    game_state = 0;
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[9] = {"AJUDA",
        "O P MOVE",
        "M LANCA A BOLA",
        "BUMPER VALE 50",
        "2 TOQUES DERRUBA",
        "TIJOLO VALE 10",
        "A Z EMPURRA MESA",
        "3 EMPURROES TILT",
        "S NIVEL 2 JOG"};
    clear_screen();
    panel_lines(ls, 9, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA MESA!", C_ACC);
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
    }
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ACERTOS ", hits_no);
    pair(buf, " ONDAS ", clues_no);
    panel_line(6, buf, C_TXT);
    panel_line(7, clues_no > 0 ? "MESA DOMINADA!" :
               "TREINE MAIS", C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------- preparacao ---------- */

static void setup_wave(void)
{
    int i, row, col;
    static const int bx[7] = {14, 42, 70, 98, 28, 56, 84};
    for (i = 0; i < MAXOPP; i++) {
        row = i / 4;
        col = i % 4;
        guard_x[i] = bx[i]
            + ((level_no + row) % 2) * 4 - 2;
        guard_y[i] = 52 + row * 34;
        guard_state[i] = 2;
        guard_speed[i] = 1;
        (void)col;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 8 + i * 15;
        treasure_y[i] = 34;
        treasure_state[i] = 1;
    }
    treasure_left = MAXPICK;
    quota_no = MAXOPP;
}

static void serve_ball(void)
{
    phase_no = 0;
    serve_cd = 150;
    tilt_no = 0;
    tilt_cd = 0;
    grace_no = 20;
    ball_cx = player_x + paddle_w / 2 - 2;
    ball_cy = PADDLE_Y - 6;
    ball_dx = (rnd() & 1) ? 2 : -2;
    ball_dy = -(1 + skill_mode);
    if (level_no > 2 && ball_dy > -4)
        ball_dy--;
    msg_id = 5;
}

static void setup_game(void)
{
    games++;
    game_no = 1;
    menu_no = 0;
    rng_state = (unsigned int)(95082 + frame_no * 97
                               + games * 7919);
    (void)rnd();
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    clues_no = 0;
    dist_no = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    paddle_w = 24 - skill_mode * 4;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_done[0] = 0; p_done[1] = 0;
    player_x = 56;
    player_y = PADDLE_Y;
    prev_held = 1;
    game_state = 2;
    setup_wave();
    serve_ball();
    draw_field();
    sync_score();
    sfx_flag();
}

static void game_over(int reason)
{
    end_reason = reason;
    p_score[cur_player] = (int)score;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void lose_ball(int tilt)
{
    int other;
    deaths++;
    lives--;
    sfx_boom();
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    if (lives <= 0)
        p_done[cur_player] = 1;
    other = 1 - cur_player;
    if (players_mode == 2 && !p_done[other]) {
        cur_player = other;
        score = (unsigned int)p_score[cur_player];
        lives = p_lives[cur_player];
        serve_ball();
        draw_field();
        set_msg(tilt ? 4 : 1);
        return;
    }
    if (lives <= 0) {
        game_over(tilt ? 4 : 1);
        return;
    }
    serve_ball();
    draw_field();
    set_msg(tilt ? 4 : 1);
}

static void wave_clear(void)
{
    clues_no++;
    score += 200;
    level_no++;
    sfx_fanfare();
    setup_wave();
    serve_ball();
    draw_field();
    set_msg(2);
}

/* ---------- jogo ---------- */

static void launch_ball(void)
{
    if (phase_no)
        return;
    phase_no = 1;
    shots_no++;
    msg_id = 0;
    sfx_ok();
}

static void nudge(int dx, int dy)
{
    if (tilt_cd > 0 || !phase_no)
        return;
    tilt_cd = 30;
    tilt_no++;
    cross_no++;
    ball_dx += dx;
    ball_dy += dy;
    if (ball_dx > 3) ball_dx = 3;
    if (ball_dx < -3) ball_dx = -3;
    if (ball_dx == 0) ball_dx = dx ? dx : 1;
    if (ball_dy > 4) ball_dy = 4;
    if (ball_dy < -4) ball_dy = -4;
    if (ball_dy == 0) ball_dy = dy ? dy : 1;
    sfx_ok();
    if (tilt_no >= 3)
        lose_ball(1);
}

static void play_frame(int input)
{
    int i, fire, fire_edge;
    int left = 0, right = 0, up = 0, down = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) left = 1;
        if (input & MOVE_RIGHT) right = 1;
        if (input & MOVE_UP) up = 1;
        if (input & MOVE_DOWN) down = 1;
        fire = (input & MOVE_FIRE) != 0;
    } else {
        left = held_o;
        right = held_p;
        up = held_a;
        down = held_z;
        fire = held_m;
    }
    fire_edge = 0;
    if (fire && !prev_held)
        fire_edge = 1;
    prev_held = fire;
    if (grace_no > 0)
        grace_no--;
    if (tilt_cd > 0)
        tilt_cd--;
    if ((frame_no & 127) == 0 && tilt_no > 0)
        tilt_no--;

    box_log(prev_px, PADDLE_Y - 2, paddle_w, 6, COL_BG);
    box_log(prev_bx, prev_by, 4, 4, COL_BG);

    if (left) player_x -= 3;
    if (right) player_x += 3;
    if (player_x < 3) player_x = 3;
    if (player_x > 125 - paddle_w)
        player_x = 125 - paddle_w;
    player_y = PADDLE_Y;

    if (fire_edge)
        launch_ball();
    if (up)
        nudge(-1, 0);
    if (down && control_joystick_mode)
        nudge(0, 1);
    else if (down)
        nudge(1, 0);
    if (game_state != 2)
        return;

    if (!phase_no) {
        ball_cx = player_x + paddle_w / 2 - 2;
        ball_cy = PADDLE_Y - 6;
        serve_cd--;
        if (serve_cd <= 0)
            launch_ball();
    } else {
        ball_cx += ball_dx;
        ball_cy += ball_dy;
        if (ball_cx <= 3) {
            ball_cx = 3;
            ball_dx = -ball_dx;
            sfx_ok();
        }
        if (ball_cx >= 121) {
            ball_cx = 121;
            ball_dx = -ball_dx;
            sfx_ok();
        }
        if (ball_cy <= FIELD_TOP + 3) {
            ball_cy = FIELD_TOP + 3;
            ball_dy = -ball_dy;
            sfx_ok();
        }
        for (i = 0; i < MAXPICK; i++) {
            if (!treasure_state[i])
                continue;
            if (overlap(ball_cx, ball_cy, 4, 4,
                        treasure_x[i], treasure_y[i],
                        12, 6)) {
                treasure_state[i] = 0;
                treasure_left--;
                treasure_got++;
                score += 10;
                hits_no++;
                ball_dy = -ball_dy;
                draw_brick(i);
                sfx_flag();
                break;
            }
        }
        for (i = 0; i < MAXOPP; i++) {
            if (guard_state[i] <= 0)
                continue;
            if (overlap(ball_cx, ball_cy, 4, 4,
                        guard_x[i], guard_y[i],
                        12, 12)) {
                int cx = guard_x[i] + 6;
                int cy = guard_y[i] + 6;
                guard_state[i]--;
                score += 50;
                hits_no++;
                kills_no = hits_no;
                if (ball_cx + 2 < cx)
                    ball_dx = -2;
                else
                    ball_dx = 2;
                if (ball_cy + 2 < cy)
                    ball_dy = -(1 + skill_mode);
                else
                    ball_dy = 1 + skill_mode;
                draw_bumper(i);
                sfx_flag();
                set_msg(3);
                sync_score();
                if (enemy_no == 0) {
                    wave_clear();
                    return;
                }
                break;
            }
        }
        if (ball_dy > 0
            && overlap(ball_cx, ball_cy, 4, 4,
                       player_x, PADDLE_Y - 2,
                       paddle_w, 6)) {
            int off = ball_cx - player_x
                - paddle_w / 2 + 2;
            ball_cy = PADDLE_Y - 6;
            ball_dy = -(1 + skill_mode);
            if (level_no > 2)
                ball_dy--;
            ball_dx = off >> 2;
            if (ball_dx == 0)
                ball_dx = off < 0 ? -1 : 1;
            if (ball_dx > 3) ball_dx = 3;
            if (ball_dx < -3) ball_dx = -3;
            score += 5;
            sfx_ok();
        }
        if (ball_cy > FIELD_BOT - 2) {
            lose_ball(0);
            return;
        }
    }
    sync_score();
    box_log(ball_cx, ball_cy, 4, 4, COL_BALL);
    draw_paddle_at(player_x);
    prev_px = player_x;
    prev_bx = ball_cx;
    prev_by = ball_cy;
    draw_header();
    draw_msg();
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
    round_no = 9501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    game_no = 1;
    menu_no = 0;
    timer_no = 0;
    quota_no = MAXOPP;
    clues_no = 0;
    treasure_left = MAXPICK;
    lamp_left = 3;
    phase_no = 0;
    paddle_w = 16;
    player_x = 56;
    player_y = PADDLE_Y;
    ball_cx = 62;
    ball_cy = PADDLE_Y - 6;
    target_x = ball_cx;
    target_y = ball_cy;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 0;
        guard_y[i] = FIELD_TOP;
        guard_state[i] = 0;
        guard_speed[i] = 1;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 0;
        treasure_y[i] = FIELD_TOP;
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
            } else if (ev_char == 'S') {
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
                || ev_char == '\\' || ev_char == '[')
                draw_title();
        } else if (game_state == 2) {
            if (ev_char == 'T')
                draw_title();
            else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
