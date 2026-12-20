/*
 * ADVENTURE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Where
 * Winds Meet (2025, PS5/Windows/Android/
 * iOS, Xbox Series X|S em 2026), sem
 * edicao ZX81. O substituto e ADVENTURE
 * (1982), aventura ZX81 da Simpson
 * Software resenhada na Sinclair User
 * n.2: castelo mitico com 25 locais
 * ligados e criaturas como hobbits,
 * anoes e piratas. Slug
 * "adventure-zx81" ausente dos 376
 * titulos do repositorio e da sequencia
 * 95, reservado nesta sequencia.
 * Recriacao original, sem ROM, codigo,
 * texto ou arte copiados: castelo 5x5,
 * seis tesouros, espada, chave, lampiao,
 * pocao, monstros e cofre trancado.
 * Adaptacoes declaradas: acao em tempo
 * real com M/fogo em vez de comandos
 * digitados, vidas, niveis, recorde e
 * habilidade A no titulo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 95, conjunto ZX 81 - MC 1000.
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
/* ---------------- o jogo: ADVENTURE ----------------
 * Castelo 5x5 (25 locais), seis tesouros. */
#if defined(SG6)
#define COL_BG 4
#define COL_PLAYER 1
#define COL_ENEMY 3
#define COL_PICK 0
#define COL_WALL 2
#define COL_DARK 4
#elif defined(MONO)
/* RG6 fiel: preto (0) sobre branco (1) */
#define COL_BG 1
#define COL_PLAYER 0
#define COL_ENEMY 0
#define COL_PICK 0
#define COL_WALL 0
#define COL_DARK 0
#else
#define COL_BG 2
#define COL_PLAYER 1
#define COL_ENEMY 3
#define COL_PICK 0
#define COL_WALL 0
#define COL_DARK 0
#endif
#define MAXOPP 8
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
int speed_no, dist_no, scroll_no, room_no;
int has_sword, has_key, has_lamp;
int treasure_x[MAXPICK], treasure_y[MAXPICK];
int treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
int guard_state[MAXOPP], guard_speed[MAXOPP];
unsigned char maze_cells[128];
static int header_cache, msg_cache;
static int tone_timer, noise_on, prev_held;
static unsigned int rng_state;
static int crack_cd, grace_no, guard_cd;
static int item_room[4], item_state[4];
static int mon_x, mon_y, mon_idx;
static int prev_px, prev_py, prev_mx, prev_my;
static int face_dx, face_dy;

static const char *const room_names[25] = {
    "ENTRADA", "SALAO", "TORRE OESTE",
    "BIBLIOTECA", "CAPELA", "CORREDOR",
    "CALABOUCO", "ADEGA", "COZINHA", "JARDIM",
    "GALERIA", "ARSENAL", "CRIPTA",
    "LABORATORIO", "OBSERVATORIO", "ESCADARIA",
    "PRISAO", "SALA DO TRONO", "REFEITORIO",
    "VARANDA", "MASMORRA", "OFICINA",
    "TESOURO MENOR", "ANTECAMARA", "COFRE"};
static const char *const item_names[4] = {
    "ESPADA!", "CHAVE!", "LAMPIAO!", "POCAO! +VIDA"};
static const unsigned char item_px[4] = {30, 90, 60, 90};
static const unsigned char item_py[4] = {124, 124, 52, 64};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}
static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew = w >> 1, eh = h >> 2;
    rect_el(x >> 1, y >> 2, ew ? ew : 1,
            eh ? eh : 1, c);
#else
    rect(x, y, w, h, c);
#endif
}
static int is_dark(int room)
{
    return room == 6 || room == 12 || room == 18;
}
static int can_go(int room, int dir)
{
    /* 0=N 1=S 2=O 3=L; cofre (24) so pela
     * porta leste da antecamara, com chave */
    if (dir == 0)
        return room >= 5 && room != 7
            && room != 17 && room != 24;
    if (dir == 1)
        return room < 20 && room != 2
            && room != 12 && room != 19;
    if (dir == 2)
        return (room % 5) > 0 && room != 8
            && room != 18;
    return (room % 5) < 4 && room != 7
        && room != 17;
}
static void sync_score(void)
{
    int i;
    if (score > hi_score) hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9500 + level_no;
    guard_no = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]) guard_no++;
    enemy_no = guard_no;
    quota_no = MAXPICK;
    time_left = MAXPICK - treasure_got;
    treasure_left = time_left;
    lamp_left = has_lamp;
    exit_open = has_key;
    exit_x = 24;
    exit_y = mon_idx;
    target_x = mon_x;
    target_y = mon_y;
    cell_x = room_no;
    cell_y = room_no / 5;
    facing_no = has_sword;
    kills_no = hits_no;
    dist_no = room_no;
    scroll_no = timer_no;
    speed_no = skill_mode;
    phase_no = is_dark(room_no) && !has_lamp;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v < 0 ? -v : v);
    if (v < 0) scat(buf, "-");
    scat(buf, num);
}
static void draw_header(void)
{
    char buf[48];
    int code = (int)score + lives * 10007
        + level_no * 101 + room_no * 1009
        + treasure_got * 7 + has_sword * 3
        + has_key * 5 + has_lamp * 11;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "", (int)score);
    pair(buf, " R", (int)hi_score);
    pair(buf, " V", lives);
    pair(buf, " T", treasure_got);
    text_at(0, buf, C_TXT);
#else
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VIDAS ", lives);
    pair(buf, " TESOUROS ", treasure_got);
    scat(buf, "/6");
    pair(buf, " SALA ", room_no + 1);
    small_text_at(11, buf, C_ACC);
#endif
}
static void draw_msg(void)
{
    char buf[44];
    int code = msg_id * 100 + has_sword * 4
        + has_key * 2 + has_lamp + room_no;
    if (code == msg_cache)
        return;
    msg_cache = code;
    buf[0] = 0;
    if (msg_id == 1)
        scat(buf, "MONSTRO ATINGIU VOCE!");
    else if (msg_id == 2)
        scat(buf, "CASTELO LIMPO! BONUS 200");
    else if (msg_id == 3)
        scat(buf, "TESOURO! VOLTE A ENTRADA");
    else if (msg_id == 4)
        scat(buf, "PORTA TRANCADA! ACHE A CHAVE");
    else if (msg_id == 5)
        scat(buf, "SEM ESPADA! FUJA!");
    else if (msg_id >= 10 && msg_id < 14)
        scat(buf, item_names[msg_id - 10]);
    else if (is_dark(room_no) && !has_lamp)
        scat(buf, "ESCURO! PRECISA LAMPIAO");
    else {
        if (has_sword) scat(buf, "ESPADA ");
        if (has_key) scat(buf, "CHAVE ");
        if (has_lamp) scat(buf, "LAMPIAO ");
        if (!has_sword && !has_key && !has_lamp)
            scat(buf, "EXPLORE O CASTELO");
    }
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}
static void set_msg(int id) { msg_id = id; draw_msg(); }
static void tone_set(int p, int v, int f)
{
    ay_tone(0, p, v);
    tone_timer = f;
}

static void draw_player_at(int x, int y)
{
    box_log(x + 2, y, 4, 4, COL_PLAYER);
    box_log(x + 1, y + 4, 6, 5, COL_PLAYER);
    box_log(x, y + 9, 3, 4, COL_PLAYER);
    box_log(x + 5, y + 9, 3, 4, COL_PLAYER);
    if (has_sword)
        box_log(x + 8, y + 2, 2, 8, COL_PICK);
}
static void draw_monster_at(int x, int y)
{
    box_log(x + 1, y, 8, 5, COL_ENEMY);
    box_log(x + 2, y + 1, 2, 2, COL_BG);
    box_log(x + 6, y + 1, 2, 2, COL_BG);
    box_log(x, y + 5, 10, 5, COL_ENEMY);
    box_log(x, y + 10, 3, 4, COL_ENEMY);
    box_log(x + 7, y + 10, 3, 4, COL_ENEMY);
}
static void draw_treasure_at(int x, int y)
{
    box_log(x, y + 3, 12, 7, COL_PICK);
    box_log(x + 1, y, 10, 3, COL_PICK);
    box_log(x + 5, y + 4, 2, 3, COL_BG);
}
static void draw_item_at(int i, int x, int y)
{
    if (i == 0) {                /* espada */
        box_log(x + 4, y, 2, 10, COL_PICK);
        box_log(x, y + 8, 10, 2, COL_ENEMY);
    } else if (i == 1) {         /* chave */
        box_log(x, y, 6, 6, COL_PICK);
        box_log(x + 2, y + 2, 2, 2, COL_BG);
        box_log(x + 6, y + 2, 6, 2, COL_PICK);
        box_log(x + 10, y + 4, 2, 3, COL_PICK);
    } else if (i == 2) {         /* lampiao */
        box_log(x + 2, y, 6, 2, COL_ENEMY);
        box_log(x + 1, y + 2, 8, 8, COL_PICK);
        box_log(x + 4, y + 4, 2, 4, COL_BG);
    } else {                     /* pocao */
        box_log(x + 4, y, 3, 3, COL_ENEMY);
        box_log(x + 1, y + 3, 9, 8, COL_PICK);
    }
}
static int treasure_px(int i)
{
    return 24 + (i % 3) * 36;
}
static int treasure_py(int i)
{
    return 58 + (i / 3) * 52;
}
static void draw_room(void)
{
    int i, dark;
    clear_screen();
    header_cache = -30000;
    msg_cache = -1;
    dark = is_dark(room_no) && !has_lamp;
#ifndef SG6
    small_text_at(20, room_names[room_no], C_TXT);
#endif
    /* paredes com vao nas portas */
    box_log(8, 30, 112, 4, COL_WALL);
    box_log(8, 166, 112, 4, COL_WALL);
    box_log(8, 30, 4, 140, COL_WALL);
    box_log(116, 30, 4, 140, COL_WALL);
    if (can_go(room_no, 0))
        box_log(56, 30, 16, 4, COL_BG);
    if (can_go(room_no, 1))
        box_log(56, 166, 16, 4, COL_BG);
    if (can_go(room_no, 2))
        box_log(8, 92, 4, 16, COL_BG);
    if (can_go(room_no, 3)) {
        box_log(116, 92, 4, 16, COL_BG);
        if (room_no == 23 && !has_key)
            box_log(116, 96, 4, 8, COL_ENEMY);
    }
    if (dark) {
        box_log(12, 34, 104, 132, COL_DARK);
#ifndef SG6
        small_text_at(96, "ESCURO!", C_TXT);
#endif
    } else {
        for (i = 0; i < 6; i++)
            box_log(20 + i * 16, 44 + (i & 1) * 104,
                    3, 3, COL_WALL);
        for (i = 0; i < MAXPICK; i++)
            if (treasure_state[i]
                && treasure_x[i] == room_no)
                draw_treasure_at(treasure_px(i),
                                 treasure_py(i));
        for (i = 0; i < 4; i++)
            if (item_state[i] && item_room[i] == room_no)
                draw_item_at(i, item_px[i], item_py[i]);
        if (mon_idx >= 0)
            draw_monster_at(mon_x, mon_y);
    }
    if (grace_no == 0 || (frame_no & 4))
        draw_player_at(player_x, player_y);
    prev_px = player_x;
    prev_py = player_y;
    prev_mx = mon_x;
    prev_my = mon_y;
    sync_score();
    draw_header();
    draw_msg();
}
static void draw_title(void)
{
    char buf[40];
    int i;
    clear_screen();
    box_log(14, 8, 100, 6, COL_WALL);
    box_log(14, 8, 6, 34, COL_WALL);
    box_log(108, 8, 6, 34, COL_WALL);
    for (i = 0; i < 4; i++)
        box_log(28 + i * 22, 16, 10, 12, COL_ENEMY);
    draw_player_at(60, 30);
    panel_line(3, "ADVENTURE", C_ACC);
    panel_line(4, "ZX81 1982", C_TXT);
    panel_line(5, "25 SALAS", C_TXT);
    panel_line(6, "6 TESOUROS", C_TXT);
    panel_line(7, "ESPADA E CHAVE", C_TXT);
    buf[0] = 0;
    pair(buf, "HAB ", skill_mode);
    panel_line(9, buf, C_ACC);
    panel_line(10, "M OU FOGO", C_TXT);
    panel_line(11, "H AJUDA A HAB", C_TXT);
}
static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "O P A Z ANDA",
        "M LUTA ESPADA",
        "TESOURO ANDANDO",
        "COFRE: A CHAVE",
        "ESCURO: LAMPIAO",
        "VOLTE COM 6",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 8, 1);
}
static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_player_at(60, 32);
    panel_line(4, "FIM DA AVENTURA!", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TESOUROS ", treasure_got);
    pair(buf, " NIVEIS ", clues_no);
    panel_line(6, buf, C_TXT);
    panel_line(7, clues_no > 0 ? "LENDA VIVA!"
               : "TREINE MAIS", C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}
static void find_monster(void)
{
    int i;
    mon_idx = -1;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i] && guard_x[i] == room_no) {
            mon_idx = i;
            mon_x = guard_y[i];
            mon_y = guard_speed[i];
            return;
        }
}
static void level_clear(void);
static void enter_room(int room)
{
    room_no = room;
    timer_no++;
    if (grace_no < 30) grace_no = 30;
    find_monster();
    msg_id = 0;
    draw_room();
    if (room_no == 0 && treasure_got >= MAXPICK)
        level_clear();
}

static int free_room(unsigned char *used, int allow_vault)
{
    int room, tries;
    for (tries = 0; tries < 60; tries++) {
        room = 1 + (int)(rnd() % 23U);
        if (!used[room]) {
            used[room] = 1;
            return room;
        }
    }
    (void)allow_vault;
    for (room = 1; room < 24; room++)
        if (!used[room]) {
            used[room] = 1;
            return room;
        }
    return 1;
}
static void setup_level(void)
{
    unsigned char used[25];
    int i, n;
    for (i = 0; i < 25; i++)
        used[i] = 0;
    used[0] = 1;
    used[24] = 1;
    used[6] = used[12] = used[18] = 1;
    treasure_got = 0;
    has_sword = has_key = has_lamp = 0;
    for (i = 0; i < 4; i++) {
        item_room[i] = free_room(used, 0);
        item_state[i] = 1;
    }
    used[6] = used[12] = used[18] = 0;
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = i == 0 ? 24
            : free_room(used, 0);
        treasure_y[i] = treasure_px(i);
        treasure_state[i] = 1;
    }
    n = 3 + skill_mode + level_no - 1;
    if (n > MAXOPP) n = MAXOPP;
    for (i = 0; i < MAXOPP; i++) {
        if (i < n) {
            guard_x[i] = free_room(used, 0);
            guard_y[i] = 30 + (int)(rnd() % 60U);
            guard_speed[i] = 48 + (int)(rnd() % 80U);
            guard_state[i] = 1;
        } else
            guard_state[i] = 0;
    }
    room_no = 0;
    player_x = 60;
    player_y = 140;
    grace_no = 45;
    guard_cd = 0;
    find_monster();
    sync_score();
}
static void start_game(void)
{
    setup_level();
    msg_id = 0;
    game_state = 2;
    draw_room();
    sync_score();
}
static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(95082 + frame_no * 97
        + games * 7919 + skill_mode * 104729);
    (void)rnd();
    score = 0;
    deaths = end_reason = hits_no = shots_no = 0;
    cross_no = clues_no = reveal_no = timer_no = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    players_mode = 1;
    prev_held = crack_cd = 0;
    start_game();
    sfx_flag();
}
static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}
static void player_hit(void)
{
    if (grace_no > 0)
        return;
    lives--;
    deaths++;
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 16);
    sync_score();
    header_cache = -30000;
    draw_header();
    if (lives <= 0) {
        game_over();
        return;
    }
    grace_no = 90;
    room_no = 0;
    player_x = 60;
    player_y = 140;
    find_monster();
    draw_room();
    set_msg(1);
}
static void level_clear(void)
{
    clues_no++;
    score += 200;
    level_no++;
    tone_set(90, 9, 10);
    setup_level();
    draw_room();
    set_msg(2);
    sync_score();
}
static int near_xy(int x, int y, int d)
{
    int dx = player_x - x, dy = player_y - y;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx <= d && dy <= d;
}
static void kill_monster(void)
{
    guard_state[mon_idx] = 0;
    box_log(mon_x, mon_y, 10, 14, COL_BG);
    mon_idx = -1;
    hits_no++;
    score += 50;
    tone_set(140, 9, 6);
    sync_score();
    header_cache = -30000;
    draw_header();
}
static void action(void)
{
    if (crack_cd > 0)
        return;
    shots_no++;
    crack_cd = 8;
    if (mon_idx >= 0 && near_xy(mon_x, mon_y, 20)) {
        if (has_sword)
            kill_monster();
        else {
            set_msg(5);
            tone_set(500, 8, 5);
        }
        return;
    }
    tone_set(220, 7, 3);
    set_msg(0);
}
static void pickups(void)
{
    int i;
    if (is_dark(room_no) && !has_lamp)
        return;
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i]
            && treasure_x[i] == room_no
            && near_xy(treasure_px(i),
                       treasure_py(i), 12)) {
            treasure_state[i] = 0;
            treasure_got++;
            score += 100;
            box_log(treasure_px(i), treasure_py(i),
                    12, 10, COL_BG);
            tone_set(110, 9, 7);
            sync_score();
            header_cache = -30000;
            draw_header();
            set_msg(3);
        }
    for (i = 0; i < 4; i++)
        if (item_state[i] && item_room[i] == room_no
            && near_xy(item_px[i], item_py[i], 12)) {
            item_state[i] = 0;
            box_log(item_px[i], item_py[i],
                    12, 12, COL_BG);
            if (i == 0) has_sword = 1;
            else if (i == 1) has_key = 1;
            else if (i == 2) has_lamp = 1;
            else if (lives < 5) lives++;
            score += 25;
            tone_set(150, 9, 6);
            sync_score();
            header_cache = -30000;
            msg_cache = -1;
            draw_header();
            set_msg(10 + i);
            if (i == 2)
                draw_room();
        }
}

static void monster_step(void)
{
    int step;
    if (mon_idx < 0)
        return;
    guard_cd++;
    step = 10 - skill_mode * 2;
    if (guard_cd < step)
        return;
    guard_cd = 0;
    if (mon_x < player_x) mon_x += 3;
    else if (mon_x > player_x) mon_x -= 3;
    if (mon_y < player_y) mon_y += 3;
    else if (mon_y > player_y) mon_y -= 3;
    guard_y[mon_idx] = mon_x;
    guard_speed[mon_idx] = mon_y;
    if (near_xy(mon_x, mon_y, 9)) {
        if (has_sword)
            kill_monster();
        else
            player_hit();
    }
}
static void play_frame(int input)
{
    int held, edge, dx = 0, dy = 0;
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
    if (crack_cd > 0) crack_cd--;
    if (grace_no > 0) grace_no--;
    if (edge & 16)
        action();
    if (held & 1) dx = -1;
    if (held & 2) dx = 1;
    if (held & 4) dy = -1;
    if (held & 8) dy = 1;
    player_x += dx * 3;
    player_y += dy * 3;
    if (dx || dy) {
        face_dx = dx;
        face_dy = dy;
        reveal_no++;
    }
    /* portas */
    if (player_y <= 36 && player_x >= 52
        && player_x <= 72 && can_go(room_no, 0)) {
        player_y = 148;
        enter_room(room_no - 5);
        return;
    }
    if (player_y >= 154 && player_x >= 52
        && player_x <= 72 && can_go(room_no, 1)) {
        player_y = 42;
        enter_room(room_no + 5);
        return;
    }
    if (player_x <= 14 && player_y >= 88
        && player_y <= 110 && can_go(room_no, 2)) {
        player_x = 100;
        enter_room(room_no - 1);
        return;
    }
    if (player_x >= 106 && player_y >= 88
        && player_y <= 110 && can_go(room_no, 3)) {
        if (room_no == 23 && !has_key) {
            player_x = 100;
            set_msg(4);
            tone_set(500, 8, 5);
        } else {
            player_x = 20;
            enter_room(room_no + 1);
            return;
        }
    }
    if (player_x < 14) player_x = 14;
    if (player_x > 106) player_x = 106;
    if (player_y < 36) player_y = 36;
    if (player_y > 154) player_y = 154;
    pickups();
    monster_step();
    if (game_state != 2)
        return;
    /* desenho incremental */
    if (is_dark(room_no) && !has_lamp)
        box_log(prev_px, prev_py, 10, 13, COL_DARK);
    else
        box_log(prev_px, prev_py, 10, 13, COL_BG);
    if (mon_idx >= 0
        && !(is_dark(room_no) && !has_lamp)) {
        box_log(prev_mx, prev_my, 10, 14, COL_BG);
        draw_monster_at(mon_x, mon_y);
    }
    if (grace_no == 0 || (frame_no & 4))
        draw_player_at(player_x, player_y);
    prev_px = player_x;
    prev_py = player_y;
    prev_mx = mon_x;
    prev_my = mon_y;
    draw_header();
    draw_msg();
    if (tone_timer > 0 && --tone_timer == 0) {
        ay_tone(0, 0, 0);
        if (noise_on) {
            ay_noise(16, 0);
            noise_on = 0;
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
    round_no = 9501;
    games = frame_no = hi_score = 0;
    skill_mode = 2;
    players_mode = 1;
    lives = 3;
    level_no = 1;
    quota_no = MAXPICK;
    room_no = 0;
    player_x = 60;
    player_y = 140;
    mon_idx = -1;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = i + 1;
        guard_y[i] = 40;
        guard_speed[i] = 60;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = i + 1;
        treasure_y[i] = treasure_px(i);
        treasure_state[i] = 1;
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
    ticks = next_frame = 0;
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
                draw_title();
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
