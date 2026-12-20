/*
 * AROUND EUROPE IN EIGHTY HOURS
 * ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era South
 * of Midnight (Compulsion Games, Xbox
 * Series X|S e PC em 2025), sem edicao
 * ZX81. O substituto e AROUND EUROPE
 * IN EIGHTY HOURS (International
 * Publishing & Software Inc, 1982),
 * confirmado para o ZX81 16K: aposta
 * feita num clube de Londres para dar
 * a volta a Europa em oitenta horas.
 * Slug ausente dos 340 titulos do
 * repositorio e reservado na sequencia
 * 86. Recriacao original do genero
 * publico (viagem de tabuleiro), sem
 * ROM, codigo ou arte copiados; mapa
 * de 16 cidades e rotas, cidades-alvo,
 * dinheiro, atrasos, cartao postal,
 * rival, espera em hotel, tres viagens,
 * recorde, tres habilidades e dois
 * jogadores sao adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 86, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, desenho incremental,
 * Q=baixo do joystick 1, quem comeca
 * escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E, SG6 -DSG6 $60
 * (A/S global, placar em letras de bloco,
 * EMU1000 nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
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
/* CG6: espaco azul, nave amarela,
 * cruzador vermelho, asteroides verdes */
#define C_BG      2
#define C_TXT     1
#define C_ACC     0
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
    ld      (hl), 0xAA  /* espaco azul CG6 */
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
    ld      (hl), 0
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

static const unsigned char font[45][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2},
    {4,2,1,2,4}, {0,2,7,2,0}, {1,1,2,4,4},
    {0,2,0,2,0}, {0,0,0,0,2}, {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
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
    const unsigned char *g;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col)) {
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
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (g[r * 2] & (4 >> col))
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


/* ---------------- o jogo: AROUND EUROPE ----------------
 * A aposta: sair de Londres, visitar as
 * cidades-alvo e voltar em 80 horas.
 * Cursor O/P/A/Z (joystick Y/1/I/Q,
 * Q=baixo), M/fogo viaja para a cidade
 * sob o cursor se houver rota; M sobre
 * a propria cidade espera 4h no hotel.
 * Cada rota consome horas e dinheiro;
 * atrasos e greves custam mais; cartao
 * postal da pontos e dinheiro; o rival
 * vagueia e rouba 2h se encostar; o
 * relogio real tambem consome 1h a
 * cada 8 segundos. Tres viagens. */
#if defined(SG6)
#define COL_LAND 0
#define COL_CITY 1
#define COL_TARGET 3
#define COL_PLAYER 1
#define COL_RIVAL 2
#define COL_ROUTE 1
#elif defined(MONO)
#define COL_LAND 1
#define COL_CITY 0
#define COL_TARGET 0
#define COL_PLAYER 0
#define COL_RIVAL 0
#define COL_ROUTE 0
#else
#define COL_LAND 0
#define COL_CITY 1
#define COL_TARGET 3
#define COL_PLAYER 1
#define COL_RIVAL 2
#define COL_ROUTE 1
#endif

#define NCITY 16
#define NEDGE 28
#define MAXTGT 7

static const char *const city_name[NCITY] = {
    "LONDRES", "PARIS", "BRUXELAS", "AMSTERDA",
    "BERLIM", "COPENHAGUE", "ESTOCOLMO", "PRAGA",
    "VIENA", "VARSOVIA", "BUDAPESTE", "ROMA",
    "MADRI", "LISBOA", "ATENAS", "ISTAMBUL"
};
static const char *const city_code[NCITY] = {
    "LON", "PAR", "BRU", "AMS", "BER", "COP",
    "EST", "PRA", "VIE", "VAR", "BUD", "ROM",
    "MAD", "LIS", "ATE", "IST"
};
static const int city_x[NCITY] = {
    2, 3, 4, 5, 8, 7, 9, 9, 10, 11, 11, 8, 2, 1, 12, 14
};
static const int city_y[NCITY] = {
    3, 5, 4, 3, 3, 1, 1, 5, 6, 4, 7, 9, 8, 9, 9, 8
};
static const int edge_a[NEDGE] = {
    0, 0, 0, 1, 1, 1, 2, 2, 3, 3,
    4, 4, 4, 5, 6, 7, 7, 7, 8, 8,
    9, 10, 10, 10, 11, 11, 12, 14
};
static const int edge_b[NEDGE] = {
    1, 2, 3, 2, 12, 4, 3, 4, 4, 5,
    5, 7, 9, 6, 9, 8, 9, 10, 10, 11,
    10, 15, 14, 11, 14, 12, 13, 15
};
static const int edge_h[NEDGE] = {
    3, 3, 4, 2, 6, 7, 2, 5, 4, 5,
    4, 3, 4, 5, 7, 2, 4, 4, 2, 6,
    5, 8, 8, 7, 6, 7, 3, 5
};
static const char *const land_row[11] = {
    "      XXXX      ",
    "  XX  XXXXXX    ",
    "  XXX XXXXXXXX  ",
    "  XXXXXXXXXXXXX ",
    "   XXXXXXXXXXX  ",
    "  XXXXXXXXXXX   ",
    "  XXXXXXXXXXX   ",
    " XXXXXXXXXXXX   ",
    " XXXXXX  XXXXXX ",
    " XXX    XXXXX   ",
    "         X  X   "
};

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, safe_up;
int phase_no, kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no, boss_x, boss_y, boss_hp, facing_no, mini_no;
int city_no, money_no, sel_city, visited_mask;
int target_city[MAXTGT];
static int target_got[MAXTGT];
static int souvenir_city, rival_city;
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held, pending_success;
static unsigned int hour_deadline, rival_deadline;
static int p_score[2], p_lives[2], p_level[2];
static unsigned int rng_state;
static char msg_buf[40];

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
static int cell_py(int cy) { return 24 + cy * 12; }

static int edge_hours(int a, int b)
{
    int i;
    for (i = 0; i < NEDGE; i++) {
        if (edge_a[i] == a && edge_b[i] == b)
            return edge_h[i];
        if (edge_a[i] == b && edge_b[i] == a)
            return edge_h[i];
    }
    return 0;
}

static int is_target(int city)
{
    int i;
    for (i = 0; i < quota_no; i++)
        if (target_city[i] == city && !target_got[i])
            return 1;
    return 0;
}

static int targets_left(void)
{
    int i, n = 0;
    for (i = 0; i < quota_no; i++)
        if (!target_got[i]) n++;
    return n;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 8600 + level_no;
    time_left = timer_no;
    clues_no = kills_no;
    treasure_got = treasure_got;
    target_x = -1;
    target_y = -1;
    for (i = 0; i < quota_no; i++)
        if (!target_got[i]) {
            target_x = target_city[i];
            target_y = i;
            break;
        }
    boss_hp = targets_left();
    enemy_no = rival_city;
    boss_x = city_x[rival_city];
    boss_y = city_y[rival_city];
    mini_no = souvenir_city;
    facing_no = city_no;
    sel_city = -1;
    for (i = 0; i < NCITY; i++)
        if (city_x[i] == cell_x && city_y[i] == cell_y)
            sel_city = i;
    safe_up = 0;
    if (sel_city >= 0 && sel_city != city_no)
        if (edge_hours(city_no, sel_city) > 0)
            safe_up = 1;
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
        + money_no * 3 + kills_no * 131
        + quota_no * 13;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, " H", timer_no);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PONTOS ", (int)score);
        pair(buf, " RECORDE ", (int)hi_score);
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
        pair(buf, "N", level_no);
        pair(buf, " V", lives);
        pair(buf, " H", timer_no);
        pair(buf, " $", money_no);
        pair(buf, " ALVOS ", kills_no);
        pair(buf, "/", quota_no);
        pair(buf, " J", cur_player + 1);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
#ifdef SG6
    text_at(44, msg_buf, C_ACC);
#else
    small_text_at(182, msg_buf, C_ACC);
#endif
}

static void set_msg(const char *s)
{
    msg_buf[0] = 0;
    scat(msg_buf, s);
    msg_id++;
    draw_msg();
}

static void default_msg(void)
{
    char buf[40];
    buf[0] = 0;
    scat(buf, city_name[city_no]);
    pair(buf, " $", money_no);
    pair(buf, " ", kills_no);
    pair(buf, "/", quota_no);
    set_msg(buf);
}

static void plot_log(int x, int y, unsigned char c)
{
#ifdef SG6
    sg_plot_el(x >> 1, y >> 2, c);
#else
#ifdef MONO
    plot_raw(x, y, c ? 3 : 0);
#else
    plot_raw(x, y, c);
#endif
#endif
}

static void draw_routes_clip(int rx0, int ry0,
                             int rx1, int ry1)
{
    int e, s, steps, x0, y0, x1, y1, x, y;
    int bx0, bx1, by0, by1;
    for (e = 0; e < NEDGE; e++) {
        x0 = cell_px(city_x[edge_a[e]]) + 4;
        y0 = cell_py(city_y[edge_a[e]]) + 6;
        x1 = cell_px(city_x[edge_b[e]]) + 4;
        y1 = cell_py(city_y[edge_b[e]]) + 6;
        bx0 = x0 < x1 ? x0 : x1;
        bx1 = x0 < x1 ? x1 : x0;
        by0 = y0 < y1 ? y0 : y1;
        by1 = y0 < y1 ? y1 : y0;
        if (bx1 < rx0 || bx0 > rx1
            || by1 < ry0 || by0 > ry1)
            continue;
        steps = bx1 - bx0;
        if (by1 - by0 > steps) steps = by1 - by0;
        if (steps < 4) steps = 4;
        for (s = 0; s <= steps; s += 3) {
            x = x0 + (x1 - x0) * s / steps;
            y = y0 + (y1 - y0) * s / steps;
            if (x >= rx0 && x <= rx1
                && y >= ry0 && y <= ry1)
                plot_log(x, y, COL_ROUTE);
        }
    }
}

static void draw_city(int city)
{
    int x = cell_px(city_x[city]);
    int y = cell_py(city_y[city]);
    unsigned char c = COL_CITY;
    if (is_target(city))
        c = COL_TARGET;
    else if (visited_mask & (1 << city))
        c = C_BG;
    if (city == souvenir_city)
        c = COL_TARGET;
    box_log(x + 1, y + 3, 6, 6, c);
    box_log(x + 3, y + 5, 2, 2, C_BG);
#ifndef SG6
    {
        int lx = x - 2;
        if (lx < 0) lx = 0;
        if (lx > 116) lx = 116;
        draw_text_xy(lx, y - 6, city_code[city],
                     C_TXT, 1);
    }
#endif
}

static void draw_cell_map(int cx, int cy)
{
    int i;
    box_log(cell_px(cx), cell_py(cy), 8, 12, C_BG);
    if (land_row[cy][cx] == 'X')
        box_log(cell_px(cx), cell_py(cy), 8, 12,
                COL_LAND);
    for (i = 0; i < NCITY; i++)
        if (city_x[i] == cx && city_y[i] == cy)
            draw_city(i);
}

static void draw_entities(void)
{
    int x, y;
    /* rival: X azul */
    x = cell_px(city_x[rival_city]);
    y = cell_py(city_y[rival_city]);
    box_log(x, y + 1, 2, 2, COL_RIVAL);
    box_log(x + 6, y + 1, 2, 2, COL_RIVAL);
    box_log(x + 3, y + 4, 2, 3, COL_RIVAL);
    box_log(x, y + 8, 2, 2, COL_RIVAL);
    box_log(x + 6, y + 8, 2, 2, COL_RIVAL);
    /* jogador: moldura amarela, centro vermelho */
    x = cell_px(city_x[city_no]);
    y = cell_py(city_y[city_no]);
    box_log(x, y + 2, 8, 2, COL_PLAYER);
    box_log(x, y + 9, 8, 2, COL_PLAYER);
    box_log(x, y + 2, 2, 9, COL_PLAYER);
    box_log(x + 6, y + 2, 2, 9, COL_PLAYER);
    box_log(x + 3, y + 5, 2, 2, COL_TARGET);
    /* cursor: cantos vermelhos */
    x = cell_px(cell_x);
    y = cell_py(cell_y);
    box_log(x, y, 3, 2, COL_TARGET);
    box_log(x + 5, y, 3, 2, COL_TARGET);
    box_log(x, y + 10, 3, 2, COL_TARGET);
    box_log(x + 5, y + 10, 3, 2, COL_TARGET);
    box_log(x, y, 2, 4, COL_TARGET);
    box_log(x + 6, y, 2, 4, COL_TARGET);
    box_log(x, y + 8, 2, 4, COL_TARGET);
    box_log(x + 6, y + 8, 2, 4, COL_TARGET);
}

static void redraw_around(int cx, int cy)
{
    int dx, dy, x, y;
    for (dy = -1; dy <= 1; dy++)
        for (dx = -1; dx <= 1; dx++) {
            x = cx + dx;
            y = cy + dy;
            if (x >= 0 && x < 16 && y >= 0 && y < 11)
                draw_cell_map(x, y);
        }
    draw_routes_clip(cell_px(cx - 1), cell_py(cy - 1),
                     cell_px(cx + 1) + 7,
                     cell_py(cy + 1) + 11);
    for (dy = -1; dy <= 2; dy++)
        for (dx = -2; dx <= 2; dx++) {
            int i;
            x = cx + dx;
            y = cy + dy;
            for (i = 0; i < NCITY; i++)
                if (city_x[i] == x && city_y[i] == y)
                    draw_city(i);
        }
    draw_entities();
}

static void draw_field(void)
{
    int cx, cy, i;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    for (cy = 0; cy < 11; cy++)
        for (cx = 0; cx < 16; cx++)
            draw_cell_map(cx, cy);
    draw_routes_clip(0, 24, 127, 155);
    for (i = 0; i < NCITY; i++)
        draw_city(i);
    draw_entities();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int cx, cy, i, save_city, save_rival;
    int save_cx, save_cy;
    save_city = city_no;
    save_rival = rival_city;
    save_cx = cell_x;
    save_cy = cell_y;
    for (cy = 0; cy < 11; cy++)
        for (cx = 0; cx < 16; cx++)
            draw_cell_map(cx, cy);
    draw_routes_clip(0, 24, 127, 155);
    for (i = 0; i < NCITY; i++)
        draw_city(i);
    draw_entities();
    city_no = save_city;
    rival_city = save_rival;
    cell_x = save_cx;
    cell_y = save_cy;
}

static void draw_title(void)
{
    static const char *const ls[8] = {"AROUND EUROPE",
        "80 HORAS", "ZX81 1982",
        "VISITE OS ALVOS", "E VOLTE A",
        "LONDRES", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    int i;
    clear_screen();
    for (i = 0; i < NCITY; i++) {
        box_log(4 + i * 8, 6, 5, 5,
                i & 1 ? COL_TARGET : COL_CITY);
        box_log(4 + i * 8, 180, 5, 5,
                i & 1 ? COL_CITY : COL_TARGET);
    }
    panel_lines(ls, 8, 2);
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
    static const char *const ls[12] = {"AJUDA",
        "O P A Z CURSOR", "M VIAJA PELA",
        "ROTA ATE A", "CIDADE DO CURSOR",
        "M NA SUA CIDADE", "ESPERA 4H",
        "ALVOS VERMELHOS", "VOLTE A LONDRES",
        "EM 80 HORAS", "CUIDADO ATRASOS",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA VIAGEM", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " VOLTAS ", cross_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "PONTOS ", (int)score);
        pair(buf, " RECORDE ", (int)hi_score);
    }
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (score >= 1500)
        scat(buf, "VIAJANTE LENDARIO!");
    else if (score >= 700)
        scat(buf, "APOSTA VENCIDA");
    else
        scat(buf, "SIR ROGER VENCEU");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void place_souvenir(void)
{
    int tries, c;
    for (tries = 0; tries < 60; tries++) {
        c = 1 + (int)(rnd() % 15U);
        if (c == city_no) continue;
        if (is_target(c)) continue;
        souvenir_city = c;
        return;
    }
    souvenir_city = 13;
}

static void start_journey(void)
{
    int pool[15], i, j, tmp, pool_n;
    phase_no = 1;
    quota_no = 2 + skill_mode + level_no - 1;
    if (quota_no > MAXTGT) quota_no = MAXTGT;
    kills_no = 0;
    timer_no = 80;
    money_no = 800 - skill_mode * 100;
    if (level_no > 1)
        money_no += 50;
    city_no = 0;
    rival_city = 15;
    visited_mask = 1;
    cell_x = city_x[0];
    cell_y = city_y[0];
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    pool_n = level_no == 1 ? 10 : 15;
    for (i = 0; i < pool_n; i++)
        pool[i] = i + 1;
    for (i = pool_n - 1; i > 0; i--) {
        j = (int)(rnd() % (unsigned int)(i + 1));
        tmp = pool[i];
        pool[i] = pool[j];
        pool[j] = tmp;
    }
    for (i = 0; i < MAXTGT; i++) {
        target_city[i] = i < quota_no ? pool[i] : -1;
        target_got[i] = 0;
    }
    place_souvenir();
    hour_deadline = ticks + 2944U;
    rival_deadline = ticks + 1600U;
    prev_held = 0;
    game_state = 2;
    msg_buf[0] = 0;
    scat(msg_buf, "SAIA DE LONDRES!");
    msg_id++;
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(19820 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    treasure_got = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_level[0] = 1; p_level[1] = 1;
    start_journey();
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
}

static void load_player(int p)
{
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    start_journey();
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

static void end_journey(int success, const char *why)
{
    pending_success = success;
    if (success) {
        cross_no++;
        score += 200 + timer_no * 5 + money_no / 10;
        level_no++;
        tone_set(90, 9, 8);
    } else {
        lives--;
        deaths++;
        ay_noise(10, 10);
        noise_on = 1;
        tone_set(500, 10, 20);
    }
    save_player();
    game_state = 4;
    death_timer = 30;
    set_msg(why);
    sync_score();
    header_cache = -30000;
    header2_cache = -30000;
    draw_header();
}

static void after_journey(void)
{
    int other = 1 - cur_player;
    if (players_mode == 2 && p_lives[other] > 0)
        load_player(other);
    else if (lives > 0)
        start_journey();
    else
        game_over();
}

static int min_ticket(void)
{
    int i, best = 999, h;
    for (i = 0; i < NCITY; i++) {
        if (i == city_no) continue;
        h = edge_hours(city_no, i);
        if (h > 0 && h * 6 + 10 < best)
            best = h * 6 + 10;
    }
    return best;
}

static void check_end(void)
{
    if (game_state != 2)
        return;
    if (city_no == 0 && targets_left() == 0
        && timer_no >= 0) {
        end_journey(1, "VOLTOU A LONDRES!");
        return;
    }
    if (timer_no <= 0) {
        timer_no = 0;
        end_journey(0, "80 HORAS! APOSTA PERDIDA");
        return;
    }
    if (money_no < min_ticket())
        end_journey(0, "SEM DINHEIRO P/ BILHETE");
}

static void travel(void)
{
    int dest, h, i, ev;
    char buf[40];
    sync_score();
    dest = sel_city;
    shots_no++;
    if (dest < 0) {
        set_msg("SEM CIDADE AQUI");
        tone_set(500, 7, 3);
        return;
    }
    if (dest == city_no) {
        timer_no -= 4;
        money_no -= 10;
        if (money_no < 0) money_no = 0;
        set_msg("ESPERA NO HOTEL -4H");
        tone_set(340, 7, 3);
        header2_cache = -30000;
        draw_header();
        sync_score();
        check_end();
        return;
    }
    h = edge_hours(city_no, dest);
    if (h == 0) {
        buf[0] = 0;
        scat(buf, "SEM ROTA P/ ");
        scat(buf, city_name[dest]);
        set_msg(buf);
        tone_set(500, 7, 3);
        return;
    }
    timer_no -= h;
    money_no -= h * 6 + 10;
    if (money_no < 0) money_no = 0;
    city_no = dest;
    tone_set(170, 8, 4);
    buf[0] = 0;
    scat(buf, "CHEGOU A ");
    scat(buf, city_name[dest]);
    if (!(visited_mask & (1 << dest))) {
        visited_mask |= 1 << dest;
        score += 20;
    }
    for (i = 0; i < quota_no; i++)
        if (target_city[i] == dest && !target_got[i]) {
            target_got[i] = 1;
            kills_no++;
            hits_no++;
            score += 100;
            money_no += 40;
            buf[0] = 0;
            scat(buf, "ALVO! ");
            scat(buf, city_name[dest]);
            tone_set(128, 9, 5);
        }
    if (dest == souvenir_city) {
        treasure_got++;
        score += 50;
        money_no += 30;
        buf[0] = 0;
        scat(buf, "CARTAO POSTAL! +50");
        place_souvenir();
    }
    ev = (int)(rnd() % 100U);
    if (ev < skill_mode * 5 + level_no * 2) {
        timer_no -= 2;
        buf[0] = 0;
        scat(buf, "ATRASO EM ");
        scat(buf, city_name[dest]);
        scat(buf, " -2H");
        tone_set(500, 8, 4);
    } else if (ev < skill_mode * 5 + level_no * 2 + 5) {
        money_no -= 30;
        if (money_no < 0) money_no = 0;
        buf[0] = 0;
        scat(buf, "GREVE! TAXI -$30");
    }
    if (dest == rival_city) {
        timer_no -= 2;
        buf[0] = 0;
        scat(buf, "SIR ROGER ROUBOU 2H!");
        rival_city = 15;
    }
    set_msg(buf);
    draw_field();
    sync_score();
    header_cache = -30000;
    header2_cache = -30000;
    draw_header();
    check_end();
}

static void move_cursor(int dcx, int dcy)
{
    int ox, oy;
    ox = cell_x;
    oy = cell_y;
    cell_x += dcx;
    cell_y += dcy;
    if (cell_x < 0) cell_x = 0;
    if (cell_x > 15) cell_x = 15;
    if (cell_y < 0) cell_y = 0;
    if (cell_y > 10) cell_y = 10;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    facing_no = dcx > 0 ? 0 : dcx < 0 ? 1
        : dcy < 0 ? 2 : 3;
    tone_set(260, 5, 2);
    redraw_around(ox, oy);
    redraw_around(cell_x, cell_y);
    sync_score();
    if (sel_city >= 0) {
        char buf[40];
        int h = edge_hours(city_no, sel_city);
        buf[0] = 0;
        scat(buf, city_name[sel_city]);
        if (sel_city == city_no)
            scat(buf, " (ESPERA 4H)");
        else if (h > 0) {
            pair(buf, " ", h);
            scat(buf, "H $");
            pair(buf, "", h * 6 + 10);
        } else
            scat(buf, " SEM ROTA");
        set_msg(buf);
    }
}

static void update_rival(void)
{
    int nb[8], n = 0, i, ox, oy;
    if ((int)(ticks - rival_deadline) < 0)
        return;
    rival_deadline = ticks + 1600U;
    for (i = 0; i < NCITY; i++)
        if (edge_hours(rival_city, i) > 0)
            nb[n++] = i;
    if (n == 0) return;
    ox = city_x[rival_city];
    oy = city_y[rival_city];
    rival_city = nb[(int)(rnd() % (unsigned int)n)];
    redraw_around(ox, oy);
    redraw_around(city_x[rival_city],
                  city_y[rival_city]);
    if (rival_city == city_no) {
        timer_no -= 2;
        set_msg("SIR ROGER ROUBOU 2H!");
        rival_city = 15;
        redraw_around(city_x[15], city_y[15]);
        header2_cache = -30000;
        draw_header();
        check_end();
    }
    sync_score();
}

static void play_frame(int input)
{
    int held, edge;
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
    if (edge & 1) move_cursor(-1, 0);
    else if (edge & 2) move_cursor(1, 0);
    else if (edge & 4) move_cursor(0, -1);
    else if (edge & 8) move_cursor(0, 1);
    else if (edge & 16) travel();
    if (game_state != 2)
        return;
    update_rival();
    if (game_state != 2)
        return;
    if ((int)(ticks - hour_deadline) >= 0) {
        timer_no--;
        hour_deadline += 2944U;
        header_cache = -30000;
        header2_cache = -30000;
        draw_header();
        check_end();
        if (game_state != 2)
            return;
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
    round_no = 8601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 80;
    phase_no = 1;
    kills_no = 0;
    quota_no = 4;
    boss_hp = 4;
    boss_x = 9;
    boss_y = 1;
    cell_x = 2;
    cell_y = 3;
    city_no = 0;
    rival_city = 15;
    souvenir_city = 13;
    money_no = 600;
    visited_mask = 1;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    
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
                    after_journey();
            }
        }
        frame_wait();
    }
    return 0;
}
