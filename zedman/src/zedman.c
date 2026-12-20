/*
 * ZEDMAN ZX81 -> MC-1000
 * TROCA DECLARADA: o pedido era JOHN
 * CARPENTER'S TOXIC COMMANDO, FPS
 * cooperativo da Saber Interactive /
 * Focus Entertainment lancado em
 * 12/03/2026 para PC, PlayStation 5 e
 * Xbox Series X|S, sem edicao ZX81 nas
 * descricoes publicas. O substituto e
 * ZEDMAN, com edicao ZX81 16K confirmada
 * nas descricoes publicas (Babtech,
 * 1982; resenha na Sinclair User n.6,
 * set/1982): um rato num labirinto
 * 19x19 come os pontos fugindo de
 * quatro fantasmas; os sinais de dolar
 * dos cantos tornam os fantasmas
 * comestiveis por pouco tempo (e eles
 * escorregam: nao corra atras deles).
 * Tres vidas e dez niveis de habilidade.
 * Titulo e slug "zedman" conferidos com
 * grep -i contra as pastas do
 * repositorio (414 titulos) e contra o
 * catalogo: ausentes. Pasta reservada
 * na sequencia 105, sem colisao com as
 * demais pastas da sequencia.
 * Recriacao original, sem ROM, codigo,
 * arte ou texto copiados; labirinto,
 * regras de pontuacao e adaptacoes
 * (tunel lateral, bonus de fase, vida
 * extra aos 5000) sao desta versao.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 105, conjunto ZX 81 - MC 1000.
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
/* CG6: obra azul, heroi amarelo,
 * macaco e vigas vermelhos */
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

/* ---------------- o jogo: ZEDMAN ----------------
 * Rato no labirinto 19x19: coma todos
 * os pontos, fuja dos quatro fantasmas
 * e use os sinais dos cantos para
 * come-los por pouco tempo. O/P lados,
 * A/Z sobe/desce; joystick 1 com
 * I/Q/Y/1 e fogo (Q = baixo). No
 * titulo, A sobe e 2 desce a habilidade
 * 1-10, H ajuda, M comeca no teclado e
 * o fogo comeca no joystick. T volta
 * ao titulo. */
#if defined(SG6)
#define COL_BG     4
#define COL_WALL   2
#define COL_DOT    2
#define COL_MOUSE  1
#define COL_GHOST  3
#define COL_FRIGHT 0
#define COL_EYE    1
#define COL_DETAIL 3
#elif defined(MONO)
#define COL_BG     1
#define COL_WALL   0
#define COL_DOT    0
#define COL_MOUSE  0
#define COL_GHOST  0
#define COL_FRIGHT 0
#define COL_EYE    1
#define COL_DETAIL 1
#else
#define COL_BG     2
#define COL_WALL   0
#define COL_DOT    1
#define COL_MOUSE  1
#define COL_GHOST  3
#define COL_FRIGHT 0
#define COL_EYE    1
#define COL_DETAIL 3
#endif

#define MAZE_W 19
#define MAZE_H 19
#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

int game_state, score, hi_score, round_no, games;
int frame_no, lives, level_no, skill_mode;
int player_x, player_y, player_dir, want_dir;
int deaths, kills_no, dots_left, dots_eaten;
int time_left, phase_no, phase_timer, end_reason;
int guard_x[4], guard_y[4], guard_dir[4];
int guard_state[4], guard_timer[4];
int chain_no, extra_given, scatter_no, msg_id;
int hud_dirty, tone_timer, mouse_cd, ghost_cd;
unsigned int rng_no;

static unsigned char cell_state[MAZE_W * MAZE_H];
static unsigned char dist_map[MAZE_W * MAZE_H];
static int bfs_queue[MAZE_W * MAZE_H];

static const signed char dir_dx[4] = {0, 1, 0, -1};
static const signed char dir_dy[4] = {-1, 0, 1, 0};

static const char *const maze_rows[MAZE_H] = {
    "###################",
    "#$.......#.......$#",
    "#.##.###.#.###.##.#",
    "#.................#",
    "#.##.#.#####.#.##.#",
    "#....#...#...#....#",
    "####.###.#.###.####",
    "####.#.......#.####",
    "####.#.##-##.#.####",
    ".......#GGG#.......",
    "####.#.#####.#.####",
    "####.#.......#.####",
    "####.#.#####.#.####",
    "#........#........#",
    "#.##.###.#.###.##.#",
    "#$..#....M....#..$#",
    "##.#.#.##.##.#.#.##",
    "#....#...#...#....#",
    "###################"
};
/* coluna central aberta abaixo do rato */
static int maze_char(int x, int y)
{
    if (y < 0 || y >= MAZE_H)
        return '#';
    if (x < 0) x += MAZE_W;
    else if (x >= MAZE_W) x -= MAZE_W;
    if (x == 9 && y >= 13 && y <= 17 && y != 15)
        return '.';
    return maze_rows[y][x];
}

static int wrap_x(int x)
{
    if (x < 0) return x + MAZE_W;
    if (x >= MAZE_W) return x - MAZE_W;
    return x;
}

static int blocked(int x, int y, int ghost)
{
    int c;
    if (y < 0 || y >= MAZE_H)
        return 1;
    c = maze_char(x, y);
    if (c == '#')
        return 1;
    if (c == '-' && !ghost)
        return 1;
    if (c == '-' && ghost)
        return 1;
    return 0;
}

static int bfs_cache_tx = -1, bfs_cache_ty = -1;
static int bfs_cache_frame = -1;
static void bfs_from(int tx, int ty)
{
    int i, head, tail, x, y, d, nx, ny;
    if (tx == bfs_cache_tx && ty == bfs_cache_ty
        && frame_no == bfs_cache_frame)
        return;
    bfs_cache_tx = tx;
    bfs_cache_ty = ty;
    bfs_cache_frame = frame_no;
    for (i = 0; i < MAZE_W * MAZE_H; i++)
        dist_map[i] = 255;
    if (blocked(tx, ty, 0)) {
        /* alvo em parede: usa a casa do rato */
        tx = player_x;
        ty = player_y;
    }
    head = 0;
    tail = 0;
    bfs_queue[tail++] = ty * MAZE_W + tx;
    dist_map[ty * MAZE_W + tx] = 0;
    while (head < tail) {
        x = bfs_queue[head] % MAZE_W;
        y = bfs_queue[head] / MAZE_W;
        head++;
        for (d = 0; d < 4; d++) {
            nx = wrap_x(x + dir_dx[d]);
            ny = y + dir_dy[d];
            if (ny < 0 || ny >= MAZE_H)
                continue;
            if (blocked(nx, ny, 0))
                continue;
            if (dist_map[ny * MAZE_W + nx] != 255)
                continue;
            dist_map[ny * MAZE_W + nx] =
                (unsigned char)(dist_map[y * MAZE_W + x] + 1);
            bfs_queue[tail++] = ny * MAZE_W + nx;
        }
    }
}

static void pair(char *buf, const char *label, int value)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, value);
    scat(buf, num);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

/* ---------- desenho das celulas ---------- */
#ifdef SG6
#define CELL_OX 12  /* par: celula alinhada ao byte SG6 */
#define CELL_OY 5
static void cell_box(int cx, int cy, int dx, int dy,
                     int w, int h, unsigned char c)
{
    rect_el(CELL_OX + cx * 2 + dx, CELL_OY + cy * 2 + dy,
            w, h, c);
}
#else
#define CELL_OX 7
#define CELL_OY 36
static void cell_box(int cx, int cy, int dx, int dy,
                     int w, int h, unsigned char c)
{
    rect(CELL_OX + cx * 6 + dx, CELL_OY + cy * 6 + dy,
         w, h, c);
}
#endif

static void draw_cell(int cx, int cy)
{
    int c = maze_char(cx, cy);
    unsigned char st = cell_state[cy * MAZE_W + cx];
#ifdef SG6
    cell_box(cx, cy, 0, 0, 2, 2, COL_BG);
    if (c == '#') {
        cell_box(cx, cy, 0, 0, 2, 2, COL_WALL);
    } else if (c == '-') {
        cell_box(cx, cy, 0, 0, 2, 1, COL_DETAIL);
    } else if (st == 1) {
        cell_box(cx, cy, 0, 0, 1, 1, COL_DOT);
    } else if (st == 2) {
        cell_box(cx, cy, 0, 0, 2, 2, COL_DOT);
        cell_box(cx, cy, 0, 0, 1, 1, COL_BG);
    }
#else
    cell_box(cx, cy, 0, 0, 6, 6, COL_BG);
    if (c == '#') {
        cell_box(cx, cy, 0, 0, 6, 6, COL_WALL);
        cell_box(cx, cy, 1, 1, 4, 4, COL_BG);
        cell_box(cx, cy, 2, 2, 2, 2, COL_WALL);
    } else if (c == '-') {
        cell_box(cx, cy, 0, 2, 6, 2, COL_DETAIL);
    } else if (st == 1) {
        cell_box(cx, cy, 2, 2, 2, 2, COL_DOT);
    } else if (st == 2) {
        /* sinal de dolar desenhado a mao */
        cell_box(cx, cy, 2, 0, 2, 6, COL_DOT);
        cell_box(cx, cy, 1, 0, 4, 1, COL_DOT);
        cell_box(cx, cy, 1, 2, 4, 1, COL_DOT);
        cell_box(cx, cy, 1, 5, 4, 1, COL_DOT);
    }
#endif
}

static void draw_mouse(void)
{
#ifdef SG6
    cell_box(player_x, player_y, 0, 0, 2, 2, COL_MOUSE);
    cell_box(player_x, player_y, 0, 0, 1, 1, COL_DETAIL);
#else
    cell_box(player_x, player_y, 0, 1, 5, 4, COL_MOUSE);
    cell_box(player_x, player_y, 0, 0, 2, 2, COL_MOUSE);
    cell_box(player_x, player_y, 4, 2, 1, 1, COL_EYE);
    cell_box(player_x, player_y, 5, 4, 1, 1, COL_DETAIL);
    if (player_dir == DIR_LEFT)
        cell_box(player_x, player_y, 0, 2, 1, 1, COL_BG);
    else if (player_dir == DIR_RIGHT)
        cell_box(player_x, player_y, 4, 2, 1, 1, COL_BG);
#endif
}

static void draw_ghost(int i)
{
    unsigned char body;
    if (guard_state[i] == 3)
        body = COL_BG;
    else if (time_left > 0 && guard_state[i] == 2)
        body = COL_FRIGHT;
    else
        body = COL_GHOST;
#ifdef SG6
    cell_box(guard_x[i], guard_y[i], 0, 0, 2, 2, body);
    cell_box(guard_x[i], guard_y[i], 0, 0, 1, 1, COL_EYE);
    cell_box(guard_x[i], guard_y[i], 1, 0, 1, 1, COL_EYE);
#else
    cell_box(guard_x[i], guard_y[i], 0, 0, 6, 5, body);
    cell_box(guard_x[i], guard_y[i], 0, 5, 1, 1, body);
    cell_box(guard_x[i], guard_y[i], 2, 5, 2, 1, body);
    cell_box(guard_x[i], guard_y[i], 5, 5, 1, 1, body);
    cell_box(guard_x[i], guard_y[i], 1, 1, 1, 2, COL_EYE);
    cell_box(guard_x[i], guard_y[i], 4, 1, 1, 2, COL_EYE);
#endif
}

static void draw_actors(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_ghost(i);
    draw_mouse();
}

static void draw_maze(void)
{
    int x, y;
    for (y = 0; y < MAZE_H; y++)
        for (x = 0; x < MAZE_W; x++)
            draw_cell(x, y);
    draw_actors();
}

static void sync_score(void)
{
    char buf[36];
    if (score > hi_score)
        hi_score = score;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "PTS", score);
    pair(buf, " V", lives);
    pair(buf, " N", level_no);
    small_text_at(0, buf, C_TXT);
    buf[0] = 0;
    if (phase_no == 3)
        scat(buf, "PREPARE-SE");
    else if (phase_no == 1)
        scat(buf, "PEGARAM VOCE");
    else if (phase_no == 2)
        scat(buf, "LABIRINTO LIMPO");
    else if (time_left > 0)
        scat(buf, "COMA FANTASMAS");
    else
        pair(buf, "PONTOS ", dots_left);
    small_text_at(44, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "PTS ", score);
    pair(buf, " REC ", hi_score);
    small_text_at(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VIDAS ", lives);
    pair(buf, " NIVEL ", level_no);
    pair(buf, " HAB ", skill_mode);
    small_text_at(16, buf, C_ACC);
    buf[0] = 0;
    if (phase_no == 3)
        scat(buf, "PREPARE-SE");
    else if (phase_no == 1)
        scat(buf, "PEGARAM VOCE");
    else if (phase_no == 2)
        scat(buf, "LABIRINTO LIMPO +500");
    else if (time_left > 0)
        scat(buf, "COMA OS FANTASMAS");
    else
        pair(buf, "PONTOS RESTANTES ", dots_left);
    small_text_at(156, buf, C_TXT);
#endif
    hud_dirty = 0;
}

/* ---------- telas ---------- */
static void draw_title_art(void)
{
#ifdef SG6
    rect_el(16, 14, 12, 10, COL_MOUSE);
    rect_el(16, 11, 5, 5, COL_MOUSE);
    rect_el(25, 17, 2, 2, COL_EYE);
    rect_el(28, 22, 4, 2, COL_DETAIL);
    rect_el(38, 12, 12, 12, COL_GHOST);
    rect_el(40, 15, 2, 3, COL_EYE);
    rect_el(45, 15, 2, 3, COL_EYE);
    rect_el(38, 24, 3, 3, COL_GHOST);
    rect_el(43, 24, 3, 3, COL_GHOST);
    rect_el(48, 24, 2, 3, COL_GHOST);
#else
    rect(24, 58, 34, 24, COL_MOUSE);
    rect(24, 48, 14, 14, COL_MOUSE);
    rect(50, 66, 4, 4, COL_EYE);
    rect(58, 78, 12, 3, COL_DETAIL);
    rect(76, 50, 34, 32, COL_GHOST);
    rect(82, 58, 5, 8, COL_EYE);
    rect(97, 58, 5, 8, COL_EYE);
    rect(76, 82, 7, 7, COL_GHOST);
    rect(89, 82, 8, 7, COL_GHOST);
    rect(103, 82, 7, 7, COL_GHOST);
#endif
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "HABILIDADE ", skill_mode);
    panel_line(9, buf, C_ACC);
}

static void draw_title(void)
{
    clear_screen();
    panel_line(0, "ZEDMAN", C_TXT);
    panel_line(1, "O RATO", C_ACC);
    draw_title_art();
    panel_line(6, "COMA OS PONTOS", C_TXT);
    panel_line(7, "FUJA FANTASMAS", C_ACC);
    panel_line(8, "SINAL VIRA JOGO", C_TXT);
    draw_title_status();
    panel_line(10, "M JOGA H AJUDA", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[11] = {"AJUDA",
        "OP LADOS", "AZ SOBE DESCE",
        "JOYSTICK 1", "Q E BAIXO",
        "PONTO 10 PTS", "SINAL 50 PTS",
        "FANTASMA 200+", "3 VIDAS",
        "VIDA EXTRA 5000", "T TITULO"};
    clear_screen();
    panel_lines(ls, 11, 0);
    panel_line(11, "M VOLTA", C_TXT);
}

static void draw_end(void)
{
    char buf[36];
    clear_screen();
    panel_line(1, "FIM DE JOGO", C_TXT);
    draw_title_art();
    buf[0] = 0;
    pair(buf, "PTS ", score);
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RECORDE ", hi_score);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    panel_line(9, buf, C_ACC);
    panel_line(10, "M NOVO JOGO", C_TXT);
    panel_line(11, "T TITULO", C_ACC);
}

/* ---------- preparacao ---------- */
static void reset_dots(void)
{
    int x, y, c;
    dots_left = 0;
    dots_eaten = 0;
    for (y = 0; y < MAZE_H; y++)
        for (x = 0; x < MAZE_W; x++) {
            c = maze_char(x, y);
            if (c == '.') {
                cell_state[y * MAZE_W + x] = 1;
                dots_left++;
            } else if (c == '$') {
                cell_state[y * MAZE_W + x] = 2;
                dots_left++;
            } else {
                cell_state[y * MAZE_W + x] = 0;
            }
        }
}

static void reset_positions(void)
{
    static const int gx[4] = {9, 8, 9, 10};
    static const int gy[4] = {7, 9, 9, 9};
    int i, base;
    player_x = 9;
    player_y = 15;
    player_dir = DIR_LEFT;
    want_dir = DIR_LEFT;
    time_left = 0;
    chain_no = 0;
    mouse_cd = 0;
    ghost_cd = 0;
    base = 70 - skill_mode * 5;
    if (base < 15)
        base = 15;
    for (i = 0; i < 4; i++) {
        guard_x[i] = gx[i];
        guard_y[i] = gy[i];
        guard_dir[i] = DIR_UP;
        guard_state[i] = i == 0 ? 2 : 0;
        guard_timer[i] = base * i;
    }
}

static void draw_field(void)
{
    clear_screen();
    draw_maze();
#ifndef SG6
    small_text_at(168, "OP LADOS AZ SOBE DESCE", C_ACC);
    small_text_at(180, "T TITULO", C_TXT);
#endif
    sync_score();
}

static void start_level(void)
{
    reset_dots();
    reset_positions();
    phase_no = 3;
    phase_timer = 45;
    msg_id = 1;
    draw_field();
}

static void setup_game(void)
{
    games++;
    score = 0;
    lives = 3;
    deaths = 0;
    kills_no = 0;
    level_no = 1;
    extra_given = 0;
    scatter_no = 0;
    end_reason = 0;
    game_state = 2;
    start_level();
}

static void add_score(int pts)
{
    score += pts;
    if (!extra_given && score >= 5000) {
        extra_given = 1;
        lives++;
        tone_set(60, 12, 18);
    }
    hud_dirty = 1;
}

/* ---------- movimento ---------- */
static int ghost_every(void)
{
    int e = 10 - skill_mode / 2 - (level_no - 1);
    if (time_left > 0)
        e += 3;
    if (e < 4)
        e = 4;
    return e;
}

static void check_collision(void)
{
    int i, pts;
    if (phase_no != 0)
        return;
    for (i = 0; i < 4; i++) {
        if (guard_state[i] != 2)
            continue;
        if (guard_x[i] != player_x || guard_y[i] != player_y)
            continue;
        if (time_left > 0) {
            pts = 200 << chain_no;
            if (chain_no < 3)
                chain_no++;
            kills_no++;
            add_score(pts);
            guard_state[i] = 3;
            tone_set(70, 12, 14);
            draw_cell(guard_x[i], guard_y[i]);
            draw_mouse();
        } else {
            deaths++;
            lives--;
            phase_no = 1;
            phase_timer = 60;
            msg_id = 2;
            ay_noise(10, 10);
            tone_timer = 30;
            hud_dirty = 1;
            return;
        }
    }
}

static void eat_cell(void)
{
    unsigned char st =
        cell_state[player_y * MAZE_W + player_x];
    int i;
    if (st == 0)
        return;
    cell_state[player_y * MAZE_W + player_x] = 0;
    dots_left--;
    dots_eaten++;
    if (st == 1) {
        add_score(10);
        tone_set(dots_eaten & 1 ? 220 : 260, 6, 3);
    } else {
        add_score(50);
        time_left = 330 - skill_mode * 24;
        if (time_left < 90)
            time_left = 90;
        chain_no = 0;
        tone_set(90, 12, 16);
        for (i = 0; i < 4; i++) {
            if (guard_state[i] == 2) {
                guard_dir[i] = (guard_dir[i] + 2) & 3;
                draw_cell(guard_x[i], guard_y[i]);
                draw_ghost(i);
            }
        }
        hud_dirty = 1;
    }
    if (dots_left <= 0) {
        add_score(500);
        phase_no = 2;
        phase_timer = 75;
        msg_id = 3;
        tone_set(55, 12, 24);
    }
}

static void move_mouse(void)
{
    int nx, ny, old_x, old_y;
    nx = wrap_x(player_x + dir_dx[want_dir]);
    ny = player_y + dir_dy[want_dir];
    if (!blocked(nx, ny, 0)) {
        player_dir = want_dir;
    } else {
        nx = wrap_x(player_x + dir_dx[player_dir]);
        ny = player_y + dir_dy[player_dir];
        if (blocked(nx, ny, 0))
            return;
    }
    old_x = player_x;
    old_y = player_y;
    player_x = nx;
    player_y = ny;
    draw_cell(old_x, old_y);
    eat_cell();
    draw_mouse();
    check_collision();
}

static void ghost_step_cell(int i, int nx, int ny)
{
    int old_x = guard_x[i];
    int old_y = guard_y[i];
    guard_x[i] = wrap_x(nx);
    guard_y[i] = ny;
    draw_cell(old_x, old_y);
    if (old_x == player_x && old_y == player_y)
        draw_mouse();
    draw_ghost(i);
}

static void move_ghost(int i)
{
    static const int corner_x[4] = {1, 17, 1, 17};
    static const int corner_y[4] = {1, 1, 17, 17};
    int d, nx, ny, best_dir, best_val, val, tx, ty;
    int reverse;
    if (guard_state[i] == 0) {
        if (guard_timer[i] > 0)
            guard_timer[i] -= ghost_every();
        if (guard_timer[i] <= 0)
            guard_state[i] = 1;
        return;
    }
    if (guard_state[i] == 1) {
        if (guard_x[i] < 9) {
            guard_dir[i] = DIR_RIGHT;
            ghost_step_cell(i, guard_x[i] + 1, guard_y[i]);
        } else if (guard_x[i] > 9) {
            guard_dir[i] = DIR_LEFT;
            ghost_step_cell(i, guard_x[i] - 1, guard_y[i]);
        } else if (guard_y[i] > 7) {
            guard_dir[i] = DIR_UP;
            ghost_step_cell(i, guard_x[i], guard_y[i] - 1);
        } else {
            guard_state[i] = 2;
            guard_dir[i] = (i & 1) ? DIR_RIGHT : DIR_LEFT;
        }
        return;
    }
    if (guard_state[i] == 3) {
        if (guard_x[i] == 9 && guard_y[i] == 7) {
            guard_dir[i] = DIR_DOWN;
            ghost_step_cell(i, 9, 8);
            ghost_step_cell(i, 9, 9);
            guard_state[i] = 1;
            draw_ghost(i);
            return;
        }
        tx = 9;
        ty = 7;
        bfs_from(tx, ty);
        best_dir = -1;
        best_val = 999;
        for (d = 0; d < 4; d++) {
            nx = wrap_x(guard_x[i] + dir_dx[d]);
            ny = guard_y[i] + dir_dy[d];
            if (blocked(nx, ny, 1))
                continue;
            val = dist_map[ny * MAZE_W + nx];
            if (val < best_val) {
                best_val = val;
                best_dir = d;
            }
        }
        if (best_dir >= 0) {
            guard_dir[i] = best_dir;
            ghost_step_cell(i, guard_x[i] + dir_dx[best_dir],
                            guard_y[i] + dir_dy[best_dir]);
        }
        return;
    }
    /* ativo: alvo conforme o temperamento */
    if (time_left > 0) {
        tx = player_x;
        ty = player_y;
    } else if ((scatter_no / 420) & 1) {
        tx = corner_x[i];
        ty = corner_y[i];
    } else if (i == 1) {
        tx = wrap_x(player_x + dir_dx[player_dir] * 2);
        ty = player_y + dir_dy[player_dir] * 2;
        if (ty < 1) ty = 1;
        if (ty > 17) ty = 17;
    } else if (i == 3) {
        bfs_from(player_x, player_y);
        if (dist_map[guard_y[i] * MAZE_W + guard_x[i]] < 7) {
            tx = corner_x[i];
            ty = corner_y[i];
        } else {
            tx = player_x;
            ty = player_y;
        }
    } else {
        tx = player_x;
        ty = player_y;
    }
    bfs_from(tx, ty);
    reverse = (guard_dir[i] + 2) & 3;
    best_dir = -1;
    best_val = time_left > 0 ? -1 : 999;
    rng_no = rng_no * 251U + 11U;
    for (d = 0; d < 4; d++) {
        int dd = (d + (int)(rng_no & 3U)) & 3;
        nx = wrap_x(guard_x[i] + dir_dx[dd]);
        ny = guard_y[i] + dir_dy[dd];
        if (blocked(nx, ny, 1))
            continue;
        if (dd == reverse)
            continue;
        val = dist_map[ny * MAZE_W + nx];
        if (time_left > 0) {
            if (val > best_val && val != 255) {
                best_val = val;
                best_dir = dd;
            }
        } else if (val < best_val) {
            best_val = val;
            best_dir = dd;
        }
    }
    if (best_dir < 0) {
        nx = wrap_x(guard_x[i] + dir_dx[reverse]);
        ny = guard_y[i] + dir_dy[reverse];
        if (!blocked(nx, ny, 1))
            best_dir = reverse;
    }
    if (best_dir >= 0) {
        guard_dir[i] = best_dir;
        ghost_step_cell(i, guard_x[i] + dir_dx[best_dir],
                        guard_y[i] + dir_dy[best_dir]);
    }
    check_collision();
}

static void play_frame(int input)
{
    int i;
    if (control_joystick_mode) {
        if (input & MOVE_UP) want_dir = DIR_UP;
        else if (input & MOVE_DOWN) want_dir = DIR_DOWN;
        else if (input & MOVE_LEFT) want_dir = DIR_LEFT;
        else if (input & MOVE_RIGHT) want_dir = DIR_RIGHT;
    } else {
        if (held_a) want_dir = DIR_UP;
        else if (held_z) want_dir = DIR_DOWN;
        else if (held_o) want_dir = DIR_LEFT;
        else if (held_p) want_dir = DIR_RIGHT;
    }
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            ay_noise(16, 0);
        }
    }
    if (phase_no != 0) {
        phase_timer--;
        if (phase_timer <= 0) {
            if (phase_no == 1) {
                if (lives <= 0) {
                    end_reason = 1;
                    game_state = 3;
                    draw_end();
                    return;
                }
                reset_positions();
                phase_no = 3;
                phase_timer = 45;
                draw_maze();
            } else if (phase_no == 2) {
                level_no++;
                start_level();
                return;
            } else {
                phase_no = 0;
            }
            hud_dirty = 1;
        }
        if (hud_dirty)
            sync_score();
        return;
    }
    scatter_no++;
    if (time_left > 0) {
        time_left--;
        if (time_left == 0) {
            chain_no = 0;
            for (i = 0; i < 4; i++)
                if (guard_state[i] == 2) {
                    draw_cell(guard_x[i], guard_y[i]);
                    draw_ghost(i);
                }
            hud_dirty = 1;
        }
    }
    mouse_cd--;
    if (mouse_cd <= 0) {
        mouse_cd = 3;
        move_mouse();
        if (phase_no != 0) {
            sync_score();
            return;
        }
    }
    ghost_cd--;
    if (ghost_cd <= 0) {
        ghost_cd = ghost_every();
        for (i = 0; i < 4; i++) {
            move_ghost(i);
            if (phase_no != 0)
                break;
        }
    }
    if (hud_dirty)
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
    round_no = 10501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 3;
    lives = 3;
    level_no = 1;
    deaths = 0;
    kills_no = 0;
    phase_no = 0;
    msg_id = 0;
    end_reason = 0;
    score = 0;
    dots_left = 0;
    dots_eaten = 0;
    time_left = 0;
    rng_no = 12345U;
    game_state = 0;
    reset_dots();
    reset_positions();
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
                if (skill_mode > 10) skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                skill_mode--;
                if (skill_mode < 1) skill_mode = 10;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\' || ev_char == '[')
                setup_game();
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
