/*
 * DANS REVENGE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Borderlands 4 (Gearbox/2K, 2025, PC e
 * consoles atuais), sem edicao ZX81.
 * O substituto e DANS REVENGE (1986),
 * classico ZX81 16K de Steven McDonald,
 * sequencia de Rock Crush em alta
 * resolucao: guiar Diamond Dan pelas
 * cavernas coletando diamantes e
 * fugindo dos monstros e das pedras.
 * Slug "dans-revenge" ausente dos 364
 * titulos do repositorio e reservado na
 * sequencia 92. Recriacao original, sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: caverna vista
 * de cima em grade, 6 diamantes por
 * caverna (+100 cada), porta de saida
 * que abre apos todos (+200 e o tempo),
 * 4 a 6 monstros em patrulha, pedras
 * empurraveis com M/fogo (+10), tempo,
 * 3 vidas (diamantes coletados ficam
 * coletados), recorde, tres habilidades
 * (velocidade dos monstros e tempo) e
 * dois jogadores alternando a cada vida
 * perdida. Cavernas seguintes alternam
 * o desenho, com mais monstros, mais
 * rapidos e menos tempo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 92, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, desenho incremental,
 * Q=baixo do joystick 1, quem comeca
 * escolhe teclado/joystick.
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[9] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE, 0xFB};
    static const unsigned char mask[9] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08, 0x10};
    static const char chars[9] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z', '2'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 9; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 9; i++)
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
/* ---------------- o jogo: DANS REVENGE ----------------
 * DANS REVENGE (1986), ZX81. Adaptacoes no cabecalho. */
#if defined(SG6)
#define COL_FLOOR  4
#define COL_WALL   2
#define COL_DAN    1
#define COL_HAT    3
#define COL_DIAM   1
#define COL_MON    3
#define COL_ROCK   0
#define COL_DOOR   3
#define COL_OPEN   0
#define COL_DARK   4
#define COL_LIGHT  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_FLOOR  1
#define COL_WALL   0
#define COL_DAN    0
#define COL_HAT    0
#define COL_DIAM   0
#define COL_MON    0
#define COL_ROCK   0
#define COL_DOOR   0
#define COL_OPEN   1
#define COL_DARK   0
#define COL_LIGHT  1
#else
/* CG6: caverna azul, paredes verdes,
 * Dan amarelo/vermelho, diamantes
 * amarelos, monstros vermelhos */
#define COL_FLOOR  2
#define COL_WALL   0
#define COL_DAN    1
#define COL_HAT    3
#define COL_DIAM   1
#define COL_MON    3
#define COL_ROCK   0
#define COL_DOOR   3
#define COL_OPEN   0
#define COL_DARK   2
#define COL_LIGHT  1
#endif

#define MAXOPP 8
#define MAXPICK 8
#define MAXROCK 4
#define COLS 16
#define ROWS 17
#define FIELD_Y 24
#define START_CX 1
#define START_CY 15
#define EXIT_CX 14
#define EXIT_CY 1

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
int rock_x[MAXROCK], rock_y[MAXROCK];
int rock_state[MAXROCK], rock_no;
unsigned char wall_map[COLS * ROWS];
static int guard_dir[MAXOPP], guard_axis[MAXOPP];
static int guard_home_x[MAXOPP], guard_home_y[MAXOPP];
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held;
static unsigned int timer_deadline;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;
static int move_cnt, mon_cnt, push_cd;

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

static int cell_px(int cx) { return cx * 8; }
static int cell_py(int cy) { return FIELD_Y + cy * 8; }

static int is_wall(int cx, int cy)
{
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return 1;
    return wall_map[cy * COLS + cx] != 0;
}

static int rock_at(int cx, int cy)
{
    int i;
    for (i = 0; i < MAXROCK; i++)
        if (rock_state[i]
            && rock_x[i] == cell_px(cx)
            && rock_y[i] == cell_py(cy))
            return i;
    return -1;
}

static int diamond_at(int cx, int cy)
{
    int i;
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i]
            && treasure_x[i] == cell_px(cx)
            && treasure_y[i] == cell_py(cy))
            return i;
    return -1;
}

static int monster_at(int cx, int cy)
{
    int i;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]
            && guard_x[i] == cell_px(cx)
            && guard_y[i] == cell_py(cy))
            return i;
    return -1;
}

static int cave_time(void)
{
    int t = 78 - skill_mode * 5 - level_no * 3;
    if (t < 45) t = 45;
    return t;
}

static int monster_count(void)
{
    int n = 3 + level_no;
    if (n > 6) n = 6;
    return n;
}

static int monster_period(void)
{
    int p = 17 - skill_mode * 2 - level_no;
    if (p < 7) p = 7;
    return p;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9200 + level_no;
    time_left = timer_no;
    quota_no = 6;
    treasure_got = clues_no;
    treasure_left = quota_no - treasure_got;
    if (treasure_left < 0) treasure_left = 0;
    lamp_left = treasure_left;
    exit_open = treasure_left == 0;
    exit_x = cell_px(EXIT_CX);
    exit_y = cell_py(EXIT_CY);
    target_x = exit_x;
    target_y = exit_y;
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i]) {
            target_x = treasure_x[i];
            target_y = treasure_y[i];
            break;
        }
    guard_no = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            guard_no++;
    enemy_no = guard_no;
    rock_no = 0;
    for (i = 0; i < MAXROCK; i++)
        if (rock_state[i])
            rock_no++;
    cell_x = player_x >> 3;
    cell_y = (player_y - FIELD_Y) >> 3;
    speed_no = monster_period();
    kills_no = cross_no;
    scroll_no = shots_no;
    reveal_no = exit_open;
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
    int code = (int)score * 3 + (int)hi_score * 11;
    int code2 = level_no * 101 + lives * 17
        + timer_no * 7 + cur_player * 1000
        + clues_no * 131;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " D", clues_no);
        pair(buf, "/", quota_no);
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
        pair(buf, "CAVERNA ", level_no);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " DIAM ", clues_no);
        pair(buf, "/", quota_no);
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
        scat(buf, "MONSTRO!");
    else if (msg_id == 2)
        scat(buf, "DIAMANTE +100");
    else if (msg_id == 3)
        scat(buf, "SAIDA ABERTA!");
    else if (msg_id == 4)
        scat(buf, "SEM TEMPO!");
    else if (msg_id == 5)
        scat(buf, "PEDRA EMPURRADA");
    else if (msg_id == 6)
        scat(buf, "PEDRA PRESA!");
    else if (msg_id == 7)
        scat(buf, "CAVERNA LIMPA!");
    else if (msg_id == 8)
        scat(buf, "PORTA FECHADA!");
    else
        scat(buf, "PEGUE DIAMANTES");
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

static void draw_dan_at(int x, int y)
{
    /* Diamond Dan: chapeu, cabeca, corpo,
     * cinto, pernas e picareta */
    box_log(x + 1, y, 6, 2, COL_HAT);
    box_log(x + 2, y + 2, 4, 2, COL_DAN);
    box_log(x + 2, y + 4, 4, 2, COL_HAT);
    box_log(x + 1, y + 6, 2, 2, COL_DAN);
    box_log(x + 5, y + 6, 2, 2, COL_DAN);
    if (facing_no == 1)
        box_log(x + 7, y + 3, 1, 4, COL_LIGHT);
    else if (facing_no == 3)
        box_log(x, y + 3, 1, 4, COL_LIGHT);
}

static void draw_monster_at(int x, int y)
{
    /* monstro da caverna: corpo, olhos,
     * presas e pes */
    box_log(x + 1, y + 1, 6, 5, COL_MON);
    box_log(x + 2, y + 2, 1, 1, COL_LIGHT);
    box_log(x + 5, y + 2, 1, 1, COL_LIGHT);
    box_log(x + 2, y + 5, 1, 1, COL_LIGHT);
    box_log(x + 5, y + 5, 1, 1, COL_LIGHT);
    box_log(x + 1, y + 6, 2, 2, COL_MON);
    box_log(x + 5, y + 6, 2, 2, COL_MON);
}

static void draw_diamond_at(int x, int y)
{
    box_log(x + 3, y + 1, 2, 1, COL_DIAM);
    box_log(x + 2, y + 2, 4, 2, COL_DIAM);
    box_log(x + 3, y + 4, 2, 2, COL_DIAM);
    box_log(x + 3, y + 2, 1, 1, COL_LIGHT);
}

static void draw_rock_at(int x, int y)
{
    box_log(x + 1, y + 2, 6, 5, COL_ROCK);
    box_log(x + 2, y + 1, 4, 1, COL_ROCK);
    box_log(x + 2, y + 3, 2, 1, COL_LIGHT);
}

static void draw_cell_bg(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    if (is_wall(cx, cy)) {
        box_log(x, y, 8, 8, COL_WALL);
        box_log(x + 2, y + 2, 2, 2, COL_DARK);
        box_log(x + 5, y + 5, 2, 2, COL_DARK);
        return;
    }
    box_log(x, y, 8, 8, COL_FLOOR);
    if (cx == EXIT_CX && cy == EXIT_CY) {
        box_log(x + 1, y, 6, 8,
                exit_open ? COL_OPEN : COL_DOOR);
        box_log(x + 3, y + 2, 2, 4, COL_DARK);
    } else if (diamond_at(cx, cy) >= 0)
        draw_diamond_at(x, y);
    else if (rock_at(cx, cy) >= 0)
        draw_rock_at(x, y);
}

static int prev_px, prev_py;
static int prev_ox[MAXOPP], prev_oy[MAXOPP];
static int prev_ostate[MAXOPP];
static int prev_rx[MAXROCK], prev_ry[MAXROCK];
static int prev_rstate[MAXROCK];
static int prev_facing;

static void save_prev(void)
{
    int i;
    prev_px = player_x;
    prev_py = player_y;
    prev_facing = facing_no;
    for (i = 0; i < MAXOPP; i++) {
        prev_ox[i] = guard_x[i];
        prev_oy[i] = guard_y[i];
        prev_ostate[i] = guard_state[i];
    }
    for (i = 0; i < MAXROCK; i++) {
        prev_rx[i] = rock_x[i];
        prev_ry[i] = rock_y[i];
        prev_rstate[i] = rock_state[i];
    }
}

static void erase_entities(void)
{
    int i;
    for (i = 0; i < MAXROCK; i++)
        if (prev_rstate[i])
            draw_cell_bg(prev_rx[i] >> 3,
                         (prev_ry[i] - FIELD_Y) >> 3);
    for (i = 0; i < MAXOPP; i++)
        if (prev_ostate[i])
            draw_cell_bg(prev_ox[i] >> 3,
                         (prev_oy[i] - FIELD_Y) >> 3);
    draw_cell_bg(prev_px >> 3,
                 (prev_py - FIELD_Y) >> 3);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXROCK; i++)
        if (rock_state[i])
            draw_rock_at(rock_x[i], rock_y[i]);
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_monster_at(guard_x[i], guard_y[i]);
    draw_dan_at(player_x, player_y);
}

static void draw_field(void)
{
    int cx, cy;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    sync_score();
    /* o piso ja e a cor do clear_screen:
     * so paredes, porta, diamantes e
     * pedras precisam de desenho */
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            if (is_wall(cx, cy)
                || (cx == EXIT_CX && cy == EXIT_CY)
                || diamond_at(cx, cy) >= 0
                || rock_at(cx, cy) >= 0)
                draw_cell_bg(cx, cy);
    draw_entities();
    save_prev();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
    for (i = 0; i < 8; i++)
        box_log(i * 16, 0, 14, 6, COL_WALL);
    draw_dan_at(14, 14);
    draw_diamond_at(48, 14);
    draw_monster_at(80, 14);
    draw_rock_at(108, 14);
    box_log(0, 24, 128, 4, COL_WALL);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"DANS REVENGE",
        "ZX81 1986", "PEGUE OS",
        "DIAMANTES", "FUJA MONSTROS",
        "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 3);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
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
    static const char *const ls[8] = {"AJUDA",
        "O P A Z MOVE", "M EMPURRA PEDRA",
        "DIAMANTE +100", "6 ABREM A PORTA",
        "SAIA PELA PORTA", "MONSTRO MATA",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA BUSCA!", C_ACC);
    buf[0] = 0;
    pair(buf, "CAVERNA ", level_no);
    pair(buf, " LIMPAS ", cross_no);
    panel_line(5, buf, C_TXT);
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
    if (score >= 1500)
        scat(buf, "REI DIAMANTES");
    else if (score >= 600)
        scat(buf, "BOM CACADOR");
    else
        scat(buf, "TREINE MAIS");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

/* desenhos de caverna (originais): pares
 * x,y de parede interna, 255 fecha */
static const unsigned char wall_tpl[3][40] = {
    {4,3, 5,3, 10,3, 11,3, 7,5, 8,5,
     3,7, 3,8, 12,7, 12,8, 6,10, 7,10,
     9,10, 10,10, 4,12, 11,12, 7,14, 8,14,
     255,255},
    {3,3, 4,3, 11,3, 12,3, 7,4, 8,4,
     5,6, 10,6, 3,9, 12,9, 6,11, 7,11,
     8,11, 9,11, 4,13, 11,13, 8,14,
     255,255},
    {6,2, 9,2, 3,5, 4,5, 11,5, 12,5,
     7,7, 8,7, 2,9, 13,9, 5,11, 10,11,
     7,13, 8,13, 11,15, 255,255}
};
static const unsigned char diam_tpl[3][6][2] = {
    {{2,2},{13,3},{7,7},{2,11},{13,11},{8,15}},
    {{13,2},{2,5},{7,8},{13,12},{2,12},{9,15}},
    {{2,2},{13,4},{5,8},{10,9},{2,13},{13,13}}
};
/* x, y, eixo (0 horizontal, 1 vertical) */
static const unsigned char mon_tpl[3][6][3] = {
    {{8,3,0},{5,9,0},{11,14,0},{2,6,1},
     {13,9,0},{6,13,1}},
    {{8,7,0},{4,10,0},{12,5,1},{6,14,0},
     {13,14,0},{2,8,1}},
    {{8,4,0},{4,12,0},{12,12,0},{7,10,1},
     {13,7,0},{3,7,1}}
};
static const unsigned char rock_tpl[3][3][2] = {
    {{3,15},{6,6},{10,13}},
    {{3,15},{9,9},{5,12}},
    {{3,15},{6,9},{9,6}}
};

static int tpl_no(void)
{
    return (level_no - 1) % 3;
}

static void setup_cave(void)
{
    int cx, cy, i, t;
    t = tpl_no();
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            wall_map[cy * COLS + cx] =
                (cx == 0 || cy == 0
                 || cx == COLS - 1
                 || cy == ROWS - 1) ? 1 : 0;
    for (i = 0; i < 38; i += 2) {
        if (wall_tpl[t][i] == 255)
            break;
        wall_map[wall_tpl[t][i + 1] * COLS
                 + wall_tpl[t][i]] = 1;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_state[i] = 0;
        if (i < 6) {
            treasure_x[i] = cell_px(diam_tpl[t][i][0]);
            treasure_y[i] = cell_py(diam_tpl[t][i][1]);
            treasure_state[i] = 1;
        }
    }
    for (i = 0; i < MAXROCK; i++) {
        rock_state[i] = 0;
        if (i < 3) {
            rock_x[i] = cell_px(rock_tpl[t][i][0]);
            rock_y[i] = cell_py(rock_tpl[t][i][1]);
            rock_state[i] = 1;
        }
    }
    clues_no = 0;
}

static void reset_monsters(void)
{
    int i, t, n;
    t = tpl_no();
    n = monster_count();
    for (i = 0; i < MAXOPP; i++) {
        guard_state[i] = 0;
        guard_speed[i] = monster_period();
        if (i < n) {
            guard_home_x[i] = mon_tpl[t][i][0];
            guard_home_y[i] = mon_tpl[t][i][1];
            guard_axis[i] = mon_tpl[t][i][2];
            guard_x[i] = cell_px(guard_home_x[i]);
            guard_y[i] = cell_py(guard_home_y[i]);
            guard_dir[i] = (i & 1) ? -1 : 1;
            guard_state[i] = 1;
        }
    }
}

static void start_sector(int fresh)
{
    phase_no = 1;
    if (fresh)
        setup_cave();
    reset_monsters();
    timer_no = cave_time();
    timer_deadline = ticks + 368U;
    prev_held = 0;
    player_x = cell_px(START_CX);
    player_y = cell_py(START_CY);
    facing_no = 1;
    move_cnt = 0;
    mon_cnt = 0;
    push_cd = 0;
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void respawn(void)
{
    /* diamantes ja coletados e pedras
     * movidas ficam como estao */
    start_sector(0);
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(92086 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    dist_no = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_level[0] = 1; p_level[1] = 1;
    p_treas[0] = 0; p_treas[1] = 0;
    start_sector(1);
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_treas[cur_player] = clues_no;
}

static void load_player(int p)
{
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    start_sector(1);
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    save_player();
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(int reason)
{
    lives--;
    deaths++;
    save_player();
    game_state = 4;
    death_timer = 24;
    box_log(player_x, player_y + 2, 8, 3, COL_MON);
    box_log(player_x, player_y + 6, 8, 2, COL_LIGHT);
    set_msg(reason);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static void after_death(void)
{
    int other = 1 - cur_player;
    if (players_mode == 2 && p_lives[other] > 0)
        load_player(other);
    else if (lives > 0)
        respawn();
    else
        game_over();
}

static void sector_done(void)
{
    cross_no++;
    score += 200 + timer_no;
    level_no++;
    start_sector(1);
    set_msg(7);
    tone_set(90, 9, 8);
    sync_score();
    draw_header();
}

static void push_rock(void)
{
    int cx, cy, dx, dy, ri;
    if (push_cd > 0)
        return;
    push_cd = 10;
    cx = player_x >> 3;
    cy = (player_y - FIELD_Y) >> 3;
    dx = 0; dy = 0;
    if (facing_no == 0) dy = -1;
    else if (facing_no == 1) dx = 1;
    else if (facing_no == 2) dy = 1;
    else dx = -1;
    ri = rock_at(cx + dx, cy + dy);
    if (ri < 0)
        return;
    if (is_wall(cx + dx * 2, cy + dy * 2)
        || rock_at(cx + dx * 2, cy + dy * 2) >= 0
        || diamond_at(cx + dx * 2, cy + dy * 2) >= 0
        || monster_at(cx + dx * 2, cy + dy * 2) >= 0
        || (cx + dx * 2 == EXIT_CX
            && cy + dy * 2 == EXIT_CY)) {
        set_msg(6);
        tone_set(500, 7, 3);
        return;
    }
    rock_x[ri] = cell_px(cx + dx * 2);
    rock_y[ri] = cell_py(cy + dy * 2);
    shots_no++;
    score += 10;
    set_msg(5);
    tone_set(300, 7, 3);
    sync_score();
}

static int try_step(int dx, int dy, int face)
{
    int cx, cy, nx, ny, di;
    cx = player_x >> 3;
    cy = (player_y - FIELD_Y) >> 3;
    facing_no = face;
    nx = cx + dx;
    ny = cy + dy;
    if (is_wall(nx, ny) || rock_at(nx, ny) >= 0)
        return 0;
    if (nx == EXIT_CX && ny == EXIT_CY
        && !exit_open) {
        set_msg(8);
        return 0;
    }
    player_x = cell_px(nx);
    player_y = cell_py(ny);
    dist_no++;
    di = diamond_at(nx, ny);
    if (di >= 0) {
        treasure_state[di] = 0;
        clues_no++;
        hits_no++;
        score += 100;
        sync_score();
        if (exit_open)
            set_msg(3);
        else
            set_msg(2);
        tone_set(128, 9, 5);
        draw_cell_bg(EXIT_CX, EXIT_CY);
    }
    if (nx == EXIT_CX && ny == EXIT_CY
        && exit_open) {
        sector_done();
        return 2;
    }
    if (monster_at(nx, ny) >= 0) {
        die(1);
        return 2;
    }
    return 1;
}

static int move_monsters(void)
{
    int i, cx, cy, nx, ny;
    for (i = 0; i < MAXOPP; i++) {
        if (!guard_state[i])
            continue;
        cx = guard_x[i] >> 3;
        cy = (guard_y[i] - FIELD_Y) >> 3;
        nx = cx;
        ny = cy;
        if (guard_axis[i] == 0)
            nx = cx + guard_dir[i];
        else
            ny = cy + guard_dir[i];
        if (is_wall(nx, ny)
            || rock_at(nx, ny) >= 0
            || diamond_at(nx, ny) >= 0
            || monster_at(nx, ny) >= 0
            || (nx == EXIT_CX && ny == EXIT_CY)
            || nx < guard_home_x[i] - 3
            || nx > guard_home_x[i] + 3
            || ny < guard_home_y[i] - 3
            || ny > guard_home_y[i] + 3) {
            guard_dir[i] = -guard_dir[i];
            nx = cx;
            ny = cy;
            if (guard_axis[i] == 0)
                nx = cx + guard_dir[i];
            else
                ny = cy + guard_dir[i];
            if (is_wall(nx, ny)
                || rock_at(nx, ny) >= 0
                || diamond_at(nx, ny) >= 0
                || monster_at(nx, ny) >= 0
                || (nx == EXIT_CX && ny == EXIT_CY))
                continue;
        }
        guard_x[i] = cell_px(nx);
        guard_y[i] = cell_py(ny);
        if (nx == (player_x >> 3)
            && ny == ((player_y - FIELD_Y) >> 3)) {
            die(1);
            return 1;
        }
    }
    return 0;
}

static void play_frame(int input)
{
    int held, edge, r;
    held = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) held |= 1;
        if (input & MOVE_RIGHT) held |= 2;
        if (input & MOVE_UP) held |= 4;
        if (input & MOVE_DOWN) held |= 8;
        if (input_fire_joy) held |= 16;
    } else {
        if (held_o) held |= 1;
        if (held_p) held |= 2;
        if (held_a) held |= 4;
        if (held_z) held |= 8;
        if (held_m) held |= 16;
    }
    edge = held & ~prev_held;
    prev_held = held;
    if (push_cd > 0) push_cd--;
    if (edge & 16)
        push_rock();
    move_cnt++;
    if (move_cnt >= 5) {
        move_cnt = 0;
        r = 0;
        if (held & 4)
            r = try_step(0, -1, 0);
        else if (held & 8)
            r = try_step(0, 1, 2);
        else if (held & 1)
            r = try_step(-1, 0, 3);
        else if (held & 2)
            r = try_step(1, 0, 1);
        if (r == 2)
            return;
    }
    mon_cnt++;
    if (mon_cnt >= monster_period()) {
        mon_cnt = 0;
        if (move_monsters())
            return;
    }
    /* desenho incremental: so redesenha
     * se alguma entidade mudou de celula */
    {
        int i, changed;
        changed = 0;
        if (player_x != prev_px || player_y != prev_py
            || facing_no != prev_facing)
            changed = 1;
        for (i = 0; i < MAXOPP; i++)
            if (guard_state[i] != prev_ostate[i]
                || (guard_state[i]
                    && (guard_x[i] != prev_ox[i]
                        || guard_y[i] != prev_oy[i])))
                changed = 1;
        for (i = 0; i < MAXROCK; i++)
            if (rock_state[i] != prev_rstate[i]
                || (rock_state[i]
                    && (rock_x[i] != prev_rx[i]
                        || rock_y[i] != prev_ry[i])))
                changed = 1;
        if (changed) {
            erase_entities();
            draw_entities();
            save_prev();
        }
    }
    draw_header();
    draw_msg();
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no--;
        timer_deadline += 368U;
        if (timer_no <= 0) {
            timer_no = 0;
            die(4);
            return;
        }
        draw_header();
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
    round_no = 9201;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 65;
    phase_no = 1;
    kills_no = 0;
    quota_no = 6;
    treasure_left = 6;
    dist_no = 0;
    facing_no = 1;
    player_x = cell_px(START_CX);
    player_y = cell_py(START_CY);
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = cell_px(8);
        guard_y[i] = cell_py(3);
        guard_speed[i] = 12;
        guard_state[i] = 0;
    }
    treasure_x[0] = cell_px(2);
    treasure_y[0] = cell_py(2);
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
        } else if (game_state == 4) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                death_timer--;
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
                if (death_timer <= 0)
                    after_death();
            }
        }
        frame_wait();
    }
    return 0;
}
