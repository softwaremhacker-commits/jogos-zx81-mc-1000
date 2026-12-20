/*
 * TREK ADVENTURE ZX81 -> CCE MC-1000
 * Troca declarada: Voodoo Castle nao
 * teve edicao ZX81/TS1000 confirmada
 * (Adventure International, 1979;
 * Sinclair Library registra so a
 * edicao ZX Spectrum 48K de 1984).
 * Substituto: Trek Adventure, da
 * Aardvark, aventura de texto em
 * BASIC de Bob Retelle; a lista de
 * aventuras do IF Archive / Adventureland
 * registra edicao ZX81 16K. Descricao
 * publica: sozinho numa nave familiar
 * abandonada pela tripulacao, em apuros.
 * Recriacao original, sem ROM, codigo,
 * texto ou arte copiados. Adaptacao
 * declarada: a aventura de texto vira
 * arcade/puzzle em tela unica - mapa
 * de salas da nave, recolher a cota
 * de cristais de energia (encostando
 * ou com o sensor nos 8 vizinhos),
 * desviar das faiscas de plasma que
 * caem dos conduites e dos consoles
 * que bloqueiam, e alcancar a capsula
 * de fuga (so abre com a cota) antes
 * do oxigenio acabar (60 segundos).
 * Teclado O/P/A/Z move, M/espaco/
 * ENTER usa o sensor, T pausa;
 * joystick 1 direcoes movem e fogo
 * usa o sensor (Q e o baixo do
 * joystick 1, nao usado no teclado).
 * Nao misture os dois.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 119, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (desenho preto
 * sobre fundo branco), SG6 -DSG6 $60
 * (A/S global, placar em letras de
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
 * ameaca vermelha, gema verde */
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
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M corre (seguradas). Q nao e
         * usado no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (y1 & 0x01) { held_a = 1; input |= MOVE_UP; }
        if (scan_line(0xFB) & 0x08) { held_z = 1; input |= MOVE_DOWN; }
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



/* ---------------- o jogo: TREK ADVENTURE ----------------
 * Original ZX81 16K (Aardvark, aventura
 * de texto). Aqui, adaptacao arcade
 * declarada: grade 16x11 (salas da
 * nave), cristal vale 10, o sensor
 * recolhe os 8 vizinhos valendo 15
 * cada, faiscas de plasma caem dos
 * conduites e tiram vida, cota por
 * nivel, capsula na parede direita e
 * oxigenio de 60 segundos. */
#if defined(SG6)
#define COL_EARTH  2
#define COL_NUGGET 1
#define COL_PLAYER 3
#define COL_GUARD  0
#define COL_ROCK   4
#define COL_WALL   1
#elif defined(MONO)
#define COL_EARTH  1
#define COL_NUGGET 0
#define COL_PLAYER 0
#define COL_GUARD  0
#define COL_ROCK   0
#define COL_WALL   0
#else
#define COL_EARTH  0
#define COL_NUGGET 1
#define COL_PLAYER 3
#define COL_GUARD  2
#define COL_ROCK   3
#define COL_WALL   1
#endif

#define COLS 16
#define ROWS 11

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
int guard_x[12], guard_y[12];
unsigned char guard_state[12];
unsigned char guard_speed[12];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
unsigned char cell_state[72];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[16];
int word_len, errors_no, max_errors;

int diff_opt, vidas_opt, speed_opt;
unsigned char grid_cells[176];
/* nao-static: o sccz80 ja serviu valor
 * velho de static em sync_score */
int quota, level_got, nuggets_left;
int guard_count, time_frames;
static int move_clock, guard_clock, trans_timer;
static int blink_clock;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;
static int hud_key_a, hud_key_b;

static const int vidas_tab[3] = {3, 5, 7};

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

static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}

static int cell_px(int cx) { return 8 + cx * 7; }
static int cell_py(int cy) { return 38 + cy * 11; }

static void draw_cell(int cx, int cy)
{
#ifdef SG6
    int v;
    v = grid_cells[cy * COLS + cx];
    rect_el(cx * 4, 9 + cy * 3, 4, 3, 4);
    if (v == 2)
        rect_el(cx * 4 + 1, 9 + cy * 3, 2, 3, 3);
    else if (v == 1) {
        rect_el(cx * 4 + 1, 9 + cy * 3, 2, 1,
                COL_NUGGET);
        rect_el(cx * 4 + 1, 11 + cy * 3, 2, 1,
                COL_NUGGET);
    } else if (v == 3) {
        rect_el(cx * 4, 9 + cy * 3, 4, 3, 1);
        rect_el(cx * 4 + 1, 10 + cy * 3, 2, 2, 4);
    }
#else
    int x, y, v;
    x = cell_px(cx);
    y = cell_py(cy);
    v = grid_cells[cy * COLS + cx];
    box_log(x, y, 7, 11, COL_EARTH);
#ifdef MONO
    box_log(x, y, 1, 1, COL_WALL);
#endif
    if (v == 2) {
        box_log(x + 1, y + 2, 5, 7, COL_ROCK);
#ifdef MONO
        box_log(x + 2, y + 4, 3, 3, COL_EARTH);
#endif
    } else if (v == 1) {
        /* cristal de energia */
        box_log(x + 3, y + 1, 1, 2, COL_NUGGET);
        box_log(x + 1, y + 3, 5, 3, COL_NUGGET);
        box_log(x + 2, y + 6, 3, 3, COL_NUGGET);
        box_log(x + 3, y + 9, 1, 1, COL_NUGGET);
#ifdef MONO
        box_log(x + 3, y + 6, 1, 3, COL_EARTH);
#endif
    } else if (v == 3) {
        /* capsula de fuga */
        box_log(x, y, 7, 11, COL_WALL);
        box_log(x + 1, y + 1, 5, 9, COL_EARTH);
        box_log(x + 4, y + 5, 1, 2, COL_WALL);
    }
#endif
}

static void draw_actor(int cx, int cy, int is_guard)
{
#ifdef SG6
    if (is_guard)
        rect_el(cx * 4, 9 + cy * 3, 4, 3, 2);
    else
        rect_el(cx * 4 + 1, 9 + cy * 3, 2, 3,
                COL_PLAYER);
#else
    int x, y;
    unsigned char c;
    x = cell_px(cx);
    y = cell_py(cy);
    c = is_guard ? COL_GUARD : COL_PLAYER;
    if (is_guard) {
        box_log(x + 3, y, 1, 3, c);
        box_log(x + 1, y + 3, 5, 3, c);
        box_log(x + 3, y + 6, 1, 4, c);
    } else {
        box_log(x + 1, y + 3, 5, 7, c);
        box_log(x + 2, y + 1, 3, 3, c);
#ifndef MONO
        /* faixa do uniforme */
        box_log(x + 2, y + 5, 3, 2, COL_NUGGET);
#endif
    }
#ifdef MONO
    if (is_guard)
        box_log(x + 1, y + 1, 5, 1, COL_EARTH);
    else
        box_log(x + 3, y + 5, 1, 3, COL_EARTH);
#endif
#endif
}

static void draw_all_cells(void)
{
    int cx, cy, i;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    for (i = 0; i < guard_count; i++)
        draw_actor(guard_x[i], guard_y[i], 1);
    draw_actor(player_x, player_y, 0);
}

static void sync_score(void)
{
    int i, fx, fy;
    if (score > hi_score)
        hi_score = score;
    round_no = 11900 + hits_no;
    quota_no = quota;
    treasure_left = nuggets_left;
    treasure_got = level_got;
    enemy_no = guard_count;
    guard_no = guard_count;
    cell_x = player_x;
    cell_y = player_y;
    time_left = time_frames / 30;
    timer_no = time_frames;
    phase_no = trans_timer;
    bullet_no = shots_no;
    lamp_left = invuln_no;
    holes_no = deaths;
    speed_no = speed_opt;
    facing_no = diff_opt;
    dist_no = level_got;
    errors_no = deaths;
    spawn_no = guard_count;
    exit_open = level_got >= quota ? 1 : 0;
    fx = -1; fy = -1;
    for (i = 0; i < COLS * ROWS; i++) {
        if (grid_cells[i] == 1) {
            if (fx < 0) {
                fx = i % COLS;
                fy = i / COLS;
            }
        }
        if (i < 72)
            cell_state[i] = grid_cells[i];
    }
    treasure_x[0] = fx;
    treasure_y[0] = fy;
    treasure_state[0] =
        (unsigned char)(fx >= 0 ? 1 : 0);
    exit_x = 15;
    exit_y = 5;
    target_x = fx;
    target_y = fy;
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
    ka = (int)score * 131 + lives * 17 + level_got;
    kb = deaths * 1000 + msg_id * 10
         + (time_frames / 30) * 100
         + level_no * 10000 + game_state;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "CRIS ", level_got);
    pair(buf, "/", quota);
    pair(buf, " VID ", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " TEMPO ", time_frames / 30);
    draw_line_cached(1, 1, buf, C_ACC);
#ifdef SG6
    if (msg_buf[0])
        draw_line_cached(2, 11, msg_buf, C_TXT);
    else
        draw_line_cached(2, 11, "PEGUE CRISTAIS", C_TXT);
#else
    if (msg_buf[0])
        draw_line_cached(2, 10, msg_buf, C_TXT);
    else
        draw_line_cached(2, 10, "PEGUE CRISTAIS", C_TXT);
#endif
    lines_valid = 1;
}

static void draw_field_full(void)
{
    clear_screen();
#ifdef SG6
    rect_el(0, 8, 64, 1, COL_WALL);
    rect_el(0, 42, 64, 1, COL_WALL);
    draw_all_cells();
#else
    box_log(6, 36, 116, 2, COL_WALL);
    box_log(6, 159, 116, 2, COL_WALL);
    box_log(6, 36, 2, 125, COL_WALL);
    box_log(120, 36, 2, 125, COL_WALL);
    draw_all_cells();
    panel_line(11, "M SENSOR PAUSA", C_ACC);
#endif
    lines_valid = 0;
    draw_hud();
    sync_score();
}

static void place_random(int what, int count)
{
    int placed, tries, cx, cy, dx, dy;
    placed = 0;
    tries = 0;
    while (placed < count) {
        if (tries > 400) break;
        tries++;
        cx = rng_next(COLS);
        cy = rng_next(ROWS);
        dx = cx - 8;
        if (dx < 0) dx = -dx;
        dy = cy - 5;
        if (dy < 0) dy = -dy;
        if (dx + dy < 3) continue;
        if (grid_cells[cy * COLS + cx] != 0)
            continue;
        grid_cells[cy * COLS + cx] =
            (unsigned char)what;
        placed++;
    }
}

static void reset_actors(void)
{
    player_x = 8;
    player_y = 5;
    guard_x[0] = 6;  guard_y[0] = 0;
    guard_x[1] = 10; guard_y[1] = 0;
    guard_x[2] = 8;  guard_y[2] = 0;
}

static void setup_level(void)
{
    int i, rocks, nuggets;
    for (i = 0; i < COLS * ROWS; i++)
        grid_cells[i] = 0;
    quota = 4 + diff_opt * 2 + level_no;
    if (quota > 14) quota = 14;
    nuggets = quota + 3;
    rocks = 8 + level_no * 2;
    if (rocks > 20) rocks = 20;
    place_random(2, rocks);
    place_random(1, nuggets);
    /* capsula na parede direita */
    if (grid_cells[5 * COLS + 15] == 1)
        nuggets--;
    grid_cells[5 * COLS + 15] = 3;
    /* cruz inicial livre */
    if (grid_cells[5 * COLS + 9] == 2)
        grid_cells[5 * COLS + 9] = 0;
    if (grid_cells[5 * COLS + 7] == 2)
        grid_cells[5 * COLS + 7] = 0;
    if (grid_cells[4 * COLS + 8] == 2)
        grid_cells[4 * COLS + 8] = 0;
    if (grid_cells[6 * COLS + 8] == 2)
        grid_cells[6 * COLS + 8] = 0;
    nuggets_left = nuggets;
    level_got = 0;
    guard_count = 1 + diff_opt;
    if (level_no >= 4) {
        if (guard_count < 3) guard_count++;
    }
    for (i = 0; i < 12; i++) {
        guard_state[i] =
            (unsigned char)(i < guard_count ? 1 : 0);
        guard_speed[i] = (unsigned char)diff_opt;
    }
    reset_actors();
    time_frames = 1800;
    move_clock = 0;
    guard_clock = 0;
    invuln_no = 240;
    game_state = 2;
    set_msg("PEGUE CRISTAIS!");
    draw_field_full();
}

static void setup_game(void)
{
    games++;
    score = 0;
    lives = vidas_tab[vidas_opt];
    level_no = 1;
    hits_no = 0;
    kills_no = 0;
    deaths = 0;
    shots_no = 0;
    landed_no = 0;
    end_reason = 0;
    rng_state = (unsigned int)(23456 + frame_no * 131);
    setup_level();
}

static void draw_title_status(void);
static void draw_title(void)
{
    int i;
    clear_screen();
    panel_line(0, "TREK ADVENTURE", C_ACC);
    panel_line(1, "NAVE VAZIA!", C_TXT);
    /* nave abandonada */
    box_log(14, 40, 100, 56, COL_EARTH);
    box_log(14, 40, 100, 3, COL_WALL);
    box_log(14, 93, 100, 3, COL_WALL);
    for (i = 0; i < 12; i++)
        box_log(20 + (i * 37) % 84,
                48 + (i * 23) % 38, 5, 5,
                COL_NUGGET);
    box_log(56, 58, 10, 20, COL_PLAYER);
    box_log(58, 50, 7, 8, COL_PLAYER);
    box_log(86, 46, 16, 16, COL_GUARD);
    box_log(91, 51, 6, 6, COL_EARTH);
    panel_line(6, "M JOGA  H AJUDA", C_TXT);
    panel_line(11, "MARCELO C SILVA", C_TXT);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A FAISCAS ", 1 + diff_opt);
    draw_line_cached(0, 7, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    pair(buf, "Z VIDAS ", vidas_tab[vidas_opt]);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 RAPIDO ");
    scat(buf, speed_opt ? "SIM" : "NAO");
    panel_line(9, buf, C_ACC);
    panel_line(10, "PEGUE E FUJA!", C_TXT);
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "PEGUE A COTA",
        "DEPOIS A CAPSULA",
        "M SENSOR VIZINHOS",
        "DESVIE DAS FAISCAS",
        "CONSOLE NAO PASSA",
        "OXIGENIO 60 SEG",
        "JOY FOGO SENSOR"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 7, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, "FIM DA MISSAO", C_ACC);
    box_log(34, 40, 60, 40, COL_EARTH);
    box_log(52, 52, 16, 16, COL_NUGGET);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " CRIS ", hits_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " REC ", (int)hi_score);
    panel_line(7, buf, C_ACC);
    panel_line(9, "M TITULO", C_TXT);
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    draw_game_over();
    sync_score();
}

static void level_clear(void)
{
    int bonus;
    bonus = time_frames / 30;
    score = score + (unsigned int)(bonus * 2);
    landed_no++;
    trans_timer = 90;
    game_state = 6;
    set_msg("FUGA A TEMPO!");
    sfx_fanfare();
    draw_hud();
    sync_score();
}

static void lose_life(void)
{
    deaths++;
    lives--;
    sfx_boom();
    if (lives <= 0) {
        lives = 0;
        sync_score();
        game_over();
        return;
    }
    set_msg("FAISCA PEGOU!");
    reset_actors();
    invuln_no = 240;
    time_frames = 1800;
    draw_field_full();
}

static int guard_here(int cx, int cy)
{
    int i;
    for (i = 0; i < guard_count; i++) {
        if (guard_x[i] == cx) {
            if (guard_y[i] == cy)
                return 1;
        }
    }
    return 0;
}

static void check_collision(void)
{
    if (invuln_no > 0) return;
    if (guard_here(player_x, player_y))
        lose_life();
}

static void collect_at(int cx, int cy, int pts)
{
    grid_cells[cy * COLS + cx] = 0;
    nuggets_left--;
    level_got++;
    /* copia direta: sync_score ja serviu
     * valor velho destas duas (sccz80) */
    treasure_left = nuggets_left;
    treasure_got = level_got;
    hits_no++;
    kills_no++;
    score = score + (unsigned int)pts;
    sfx_ok();
}

static void try_move_player(int dx, int dy)
{
    int nx, ny, v;
    nx = player_x + dx;
    ny = player_y + dy;
    if (nx < 0) return;
    if (nx >= COLS) return;
    if (ny < 0) return;
    if (ny >= ROWS) return;
    v = grid_cells[ny * COLS + nx];
    if (v == 2) {
        sfx_bad();
        return;
    }
    if (v == 3) {
        if (level_got >= quota) {
            draw_cell(player_x, player_y);
            player_x = nx;
            player_y = ny;
            draw_actor(player_x, player_y, 0);
            level_clear();
        } else {
            set_msg("CAPSULA FECHADA");
            sfx_bad();
            draw_hud();
            sync_score();
        }
        return;
    }
    draw_cell(player_x, player_y);
    player_x = nx;
    player_y = ny;
    facing_no = dx + dy * 2;
    if (v == 1) {
        collect_at(nx, ny, 10);
        set_msg("CRISTAL +10");
    }
    draw_actor(player_x, player_y, 0);
    check_collision();
    if (game_state != 2) return;
    if (level_got >= quota)
        set_msg("VA A CAPSULA!");
    draw_hud();
    sync_score();
}

static void use_ajuda(void)
{
    int dx, dy, cx, cy, got;
    shots_no++;
    digs_no++;
    got = 0;
    for (dy = -1; dy <= 1; dy++) {
        for (dx = -1; dx <= 1; dx++) {
            cx = player_x + dx;
            cy = player_y + dy;
            if (cx < 0) continue;
            if (cx >= COLS) continue;
            if (cy < 0) continue;
            if (cy >= ROWS) continue;
            if (grid_cells[cy * COLS + cx] == 1) {
                collect_at(cx, cy, 15);
                got++;
                draw_cell(cx, cy);
            }
        }
    }
    draw_actor(player_x, player_y, 0);
    if (got > 0) {
        set_msg("SENSOR! +15");
        sfx_flag();
    } else {
        set_msg("NADA PERTO");
        sfx_bad();
    }
    if (level_got >= quota)
        set_msg("VA A CAPSULA!");
    draw_hud();
    sync_score();
}

static void move_guards(void)
{
    /* faiscas de plasma que caem dos
     * conduites, perto do jogador */
    int i, nx, ny, v;
    for (i = 0; i < guard_count; i++) {
        nx = guard_x[i];
        ny = guard_y[i] + 1;
        if (ny < ROWS)
            v = grid_cells[ny * COLS + nx];
        else
            v = 2;
        draw_cell(guard_x[i], guard_y[i]);
        if (v == 2 || v == 3) {
            nx = player_x + rng_next(5) - 2;
            if (nx < 0) nx = 0;
            if (nx >= COLS) nx = COLS - 1;
            ny = 0;
            if (grid_cells[ny * COLS + nx] == 2)
                nx = (nx + 3) % COLS;
        }
        guard_x[i] = nx;
        guard_y[i] = ny;
        draw_actor(nx, ny, 1);
    }
    if (invuln_no > 0)
        draw_actor(player_x, player_y, 0);
    check_collision();
    sync_score();
}

static void play_frame(int input)
{
    int period, gperiod;
    if (game_state == 6) {
        trans_timer--;
        if (trans_timer <= 0) {
            level_no++;
            setup_level();
        } else
            sync_score();
        return;
    }
    /* fogo: sensor (ev_char e a borda) */
    if (control_joystick_mode) {
        if (ev_char == '9') {
            use_ajuda();
            return;
        }
    } else {
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == '[') {
            use_ajuda();
            return;
        }
    }
    period = speed_opt ? 4 : 6;
    move_clock++;
    if (move_clock >= period) {
        move_clock = 0;
        if (input & MOVE_LEFT)
            try_move_player(-1, 0);
        else if (input & MOVE_RIGHT)
            try_move_player(1, 0);
        else if (input & MOVE_UP)
            try_move_player(0, -1);
        else if (input & MOVE_DOWN)
            try_move_player(0, 1);
        if (game_state != 2) return;
    }
    gperiod = 16 - diff_opt * 2 - level_no;
    if (speed_opt) gperiod = gperiod - 4;
    if (gperiod < 7) gperiod = 7;
    guard_clock++;
    if (guard_clock >= gperiod) {
        guard_clock = 0;
        move_guards();
        if (game_state != 2) return;
    }
    if (invuln_no > 0) {
        invuln_no--;
        blink_clock++;
        if (blink_clock >= 10) {
            blink_clock = 0;
            if ((invuln_no / 10) & 1)
                draw_cell(player_x, player_y);
            else
                draw_actor(player_x, player_y, 0);
        }
    }
    time_frames--;
    if (time_frames <= 0) {
        time_frames = 0;
        set_msg("SEM OXIGENIO!");
        lose_life();
        return;
    }
    draw_hud();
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
    round_no = 11901;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 0;
    players_mode = 0;
    cur_player = 0;
    lives = 10;
    level_no = 1;
    diff_opt = 0;
    vidas_opt = 0;
    speed_opt = 0;
    score = 0;
    lives = 3;
    level_no = 1;
    quota = 5;
    invuln_no = 0;
    time_frames = 1800;
    rng_state = 34567;
    guard_count = 1;
    player_x = 8;
    player_y = 5;
    for (i = 0; i < COLS * ROWS; i++)
        grid_cells[i] = 0;
    scopy(cur_word, "TREK ADVENTURE");
    word_len = 14;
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
                vidas_opt++;
                if (vidas_opt > 2) vidas_opt = 0;
                players_mode = vidas_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                speed_opt = speed_opt ? 0 : 1;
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
        } else if (game_state == 6) {
            play_frame(input);
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_field_full();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T'
                       && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA",
                           C_TXT);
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
