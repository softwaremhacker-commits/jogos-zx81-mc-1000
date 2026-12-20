/*
 * LOST ISLAND ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Enshrouded, mas nao ha edicao ZX81
 * dele (Keen Games, acesso antecipado
 * no PC em 2024; PC/PS5/Xbox). O
 * substituto e LOST ISLAND, da JRS
 * Software (1982), confirmado para o
 * ZX81 e ainda nao convertido neste
 * conjunto (slug "lost-island" ausente
 * do repositorio e das demais pastas da
 * sequencia 80). Descricao publica: o
 * naufrago deve escapar da ilha; o
 * objetivo principal e acender uma
 * fogueira de sinal e esperar o navio,
 * com espada para cortar as urtigas,
 * cobra, idolo, telescopio, coco e
 * polvora util, sem tesouro necessario.
 * Recriacao original dessas regras
 * publicas, sem ROM, codigo ou arte
 * copiados; saude/fome, caranguejo,
 * tres lenhas, barco de fuga, ilhas
 * seguintes, vidas e dois jogadores
 * sao adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 80, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear a
 * da ROM, matriz AY reg7 reescrito a cada
 * varredura, desenho incremental, Q=baixo
 * do joystick 1, quem comeca escolhe
 * teclado/joystick.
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
/* CG6: fundo azul, nave/laser amarelos,
 * inimigos vermelhos, solo verde */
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

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c)
{
    int i, j;
    for (j = 0; j < eh; j++)
        for (i = 0; i < ew; i++)
            sg_plot_el(ex + i, ey + j, c);
}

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
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de evento:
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






/* ---------------- o jogo: LOST ISLAND ----------------
 * Descricao publica: aventura de texto da
 * JRS Software (1982) para o ZX81; o
 * naufrago deve escapar da ilha, e o
 * objetivo principal e acender uma
 * fogueira de sinal e esperar o navio.
 * Na sequencia publica entram a espada
 * para cortar as urtigas, a cobra que so
 * morre com a espada, o idolo, o
 * telescopio para procurar o mar, o coco
 * e a polvora como item util (tesouro
 * nao e necessario). Recriacao original
 * em acao vista de cima dessas regras,
 * sem ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: saude que cai
 * com a fome e com mordidas de cobra e
 * caranguejo, cocos que restauram saude,
 * tres lenhas para a fogueira, barco de
 * fuga depois do sinal, ilhas seguintes
 * mais rapidas, 3 vidas, recorde, tres
 * niveis de habilidade e dois jogadores
 * alternando a cada vida perdida. */
#if defined(SG6)
#define COL_SEA    2
#define COL_SAND   1
#define COL_JUNGLE 0
#define COL_TREE   1
#define COL_COCONUT 0
#define COL_TRUNK  3
#define COL_DARK   4
#define COL_SKIN   1
#define COL_SHIRT  3
#define COL_PANTS  2
#define COL_ITEM   3
#define COL_FIRE   3
#elif defined(MONO)
#define COL_SEA    1
#define COL_SAND   1
#define COL_JUNGLE 1
#define COL_TREE   0
#define COL_COCONUT 0
#define COL_TRUNK  0
#define COL_DARK   0
#define COL_SKIN   1
#define COL_SHIRT  0
#define COL_PANTS  0
#define COL_ITEM   0
#define COL_FIRE   0
#else
#define COL_SEA    2
#define COL_SAND   1
#define COL_JUNGLE 0
#define COL_TREE   1
#define COL_COCONUT 0
#define COL_TRUNK  3
#define COL_DARK   2
#define COL_SKIN   1
#define COL_SHIRT  3
#define COL_PANTS  2
#define COL_ITEM   3
#define COL_FIRE   3
#endif

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int players_mode, cur_player;
int shield_no, rams_no;
int quest_no, wood_no, has_sword, has_scope;
int has_powder, nettles_cut, snake_alive;
int fire_lit, snake_x, snake_y, crab_x;
static int player_dx, player_dy, header_cache;
static int header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int invuln_timer, fire_prev, hunger_timer;
static int snake_dir, crab_dir, crab_y;
static int p_score[2], p_lives[2];
static unsigned int rng_state;
static int item_taken[10];

/* itens: 0 espada, 1 telescopio, 2 polvora,
 * 3-5 lenha, 6-8 coco, 9 fogueira (local) */
static const int item_x[10] =
    {36, 106, 16, 34, 48, 84, 14, 64, 44, 104};
static const int item_y[10] =
    {146, 48, 48, 64, 34, 56, 122, 122, 84, 72};
static const int tree_x[6] = {36, 58, 78, 18, 64, 90};
static const int tree_y[6] = {32, 44, 32, 72, 78, 84};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

/* caixa em coordenadas logicas 128x192; na SG6
 * vira elementos 64x48 (x/2, y/4) */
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

static void fill_clip(int x, int y, int w, int h,
                      int rx, int ry, int rw, int rh,
                      unsigned char c)
{
    int x0, y0, x1, y1;
    x0 = x;
    if (rx > x0) x0 = rx;
    y0 = y;
    if (ry > y0) y0 = ry;
    x1 = x + w;
    if (rx + rw < x1) x1 = rx + rw;
    y1 = y + h;
    if (ry + rh < y1) y1 = ry + rh;
    if (x1 > x0 && y1 > y0)
        box_log(x0, y0, x1 - x0, y1 - y0, c);
}

static void draw_item_at(int i)
{
    int x, y;
    if (item_taken[i])
        return;
    x = item_x[i];
    y = item_y[i];
    if (i == 0) {                             /* espada */
        box_log(x, y + 8, 3, 3, COL_TRUNK);
        box_log(x + 2, y + 5, 3, 3, COL_ITEM);
        box_log(x + 4, y + 2, 3, 3, COL_ITEM);
        box_log(x + 6, y, 2, 3, COL_ITEM);
    } else if (i == 1) {                      /* telescopio */
        box_log(x, y + 4, 10, 3, COL_ITEM);
        box_log(x + 8, y + 3, 3, 5, COL_DARK);
        box_log(x + 3, y + 7, 2, 4, COL_TRUNK);
        box_log(x + 6, y + 7, 2, 4, COL_TRUNK);
    } else if (i == 2) {                      /* polvora */
        box_log(x, y, 10, 10, COL_TRUNK);
        box_log(x, y + 3, 10, 2, COL_DARK);
        box_log(x + 3, y + 5, 4, 3, COL_SAND);
    } else if (i >= 3 && i <= 5) {            /* lenha */
        box_log(x, y + 5, 12, 3, COL_TRUNK);
        box_log(x + 1, y + 1, 10, 3, COL_TRUNK);
        box_log(x + 10, y + 5, 2, 3, COL_SAND);
    } else if (i >= 6 && i <= 8) {            /* coco */
        box_log(x + 1, y, 6, 2, COL_COCONUT);
        box_log(x, y + 2, 8, 6, COL_COCONUT);
        box_log(x + 2, y + 3, 2, 2, COL_DARK);
    }
}

static void draw_fire_spot(void)
{
    int x, y;
    x = item_x[9];
    y = item_y[9];
    box_log(x - 2, y + 9, 16, 3, COL_TRUNK);
    box_log(x, y + 6, 12, 3, COL_TRUNK);
    if (fire_lit) {
        box_log(x + 4, y, 4, 7, COL_FIRE);
        box_log(x + 2, y + 3, 8, 4, COL_FIRE);
        box_log(x + 5, y + 2, 2, 4, COL_SAND);
    } else
        box_log(x + 4, y + 3, 4, 3, COL_DARK);
}

static void draw_boat(void)
{
    box_log(102, 156, 20, 4, COL_TRUNK);
    box_log(104, 152, 16, 4, COL_TRUNK);
    box_log(111, 140, 2, 12, COL_DARK);
    if (fire_lit)
        box_log(113, 140, 8, 8, COL_SAND);
    else
        box_log(113, 143, 6, 6, COL_SAND);
}

static void draw_statics_in(int x, int y, int w, int h)
{
    int i;
    /* cabana da aldeia e idolo */
    if (overlap(x, y, w, h, 8, 28, 20, 14)) {
        box_log(8, 34, 20, 8, COL_TRUNK);
        box_log(6, 28, 24, 6, COL_ITEM);
        box_log(15, 36, 6, 6, COL_DARK);
    }
    if (overlap(x, y, w, h, 102, 28, 18, 14)) {
        box_log(104, 28, 14, 12, COL_DARK);
        box_log(107, 31, 3, 3, COL_FIRE);
        box_log(113, 31, 3, 3, COL_FIRE);
        box_log(108, 37, 7, 2, COL_FIRE);
    }
    for (i = 0; i < 6; i++)
        if (overlap(x, y, w, h, tree_x[i], tree_y[i],
                    10, 12)) {
            box_log(tree_x[i], tree_y[i], 10, 8,
                    COL_TREE);
            box_log(tree_x[i] + 2, tree_y[i] + 2, 6, 4,
                    COL_JUNGLE);
            box_log(tree_x[i] + 4, tree_y[i] + 8, 2, 4,
                    COL_TRUNK);
        }
    if (!nettles_cut &&
        overlap(x, y, w, h, 6, 100, 82, 8)) {
        for (i = 0; i < 14; i++) {
            box_log(8 + i * 6, 100, 3, 8, COL_TREE);
            box_log(9 + i * 6, 98, 1, 3, COL_ITEM);
        }
    }
    for (i = 0; i < 9; i++)
        if (overlap(x, y, w, h, item_x[i], item_y[i],
                    12, 11))
            draw_item_at(i);
    if (overlap(x, y, w, h, 100, 70, 18, 14))
        draw_fire_spot();
    if (overlap(x, y, w, h, 100, 138, 24, 24))
        draw_boat();
}

/* repinta o terreno numa caixa (apaga entidade) */
static void paint_base(int x, int y, int w, int h)
{
    box_log(x, y, w, h, COL_SEA);
    fill_clip(x, y, w, h, 6, 26, 116, 146, COL_SAND);
    fill_clip(x, y, w, h, 6, 26, 116, 78, COL_JUNGLE);
#ifdef MONO
    fill_clip(x, y, w, h, 6, 26, 116, 2, COL_DARK);
    fill_clip(x, y, w, h, 6, 170, 116, 2, COL_DARK);
    fill_clip(x, y, w, h, 6, 26, 2, 146, COL_DARK);
    fill_clip(x, y, w, h, 120, 26, 2, 146, COL_DARK);
#endif
    draw_statics_in(x, y, w, h);
}

static void draw_player_at(int x, int y)
{
    box_log(x + 3, y, 4, 4, COL_SKIN);        /* cabeca */
    box_log(x + 2, y + 4, 6, 4, COL_SHIRT);   /* camisa */
    box_log(x, y + 4, 2, 4, COL_SKIN);
    box_log(x + 8, y + 4, 2, 4, COL_SKIN);
    box_log(x + 2, y + 8, 2, 4, COL_PANTS);   /* pernas */
    box_log(x + 6, y + 8, 2, 4, COL_PANTS);
    if (has_sword)
        box_log(x + 9, y + 6, 4, 2, COL_ITEM);
}

static void draw_snake(void)
{
    if (!snake_alive)
        return;
    box_log(snake_x, snake_y + 2, 14, 4, COL_TREE);
    box_log(snake_x + 2, snake_y, 4, 3, COL_TREE);
    box_log(snake_x + 11, snake_y, 4, 4, COL_ITEM);
    box_log(snake_x + 13, snake_y + 1, 1, 1, COL_DARK);
}

static void draw_crab(void)
{
    box_log(crab_x + 2, crab_y + 2, 8, 4, COL_ITEM);
    box_log(crab_x, crab_y, 3, 3, COL_ITEM);
    box_log(crab_x + 9, crab_y, 3, 3, COL_ITEM);
    box_log(crab_x + 1, crab_y + 6, 3, 2, COL_ITEM);
    box_log(crab_x + 8, crab_y + 6, 3, 2, COL_ITEM);
    box_log(crab_x + 4, crab_y + 3, 1, 1, COL_DARK);
    box_log(crab_x + 7, crab_y + 3, 1, 1, COL_DARK);
}

static void draw_entities(void)
{
    draw_snake();
    draw_crab();
    draw_player_at(player_x, player_y);
    player_dx = player_x;
    player_dy = player_y;
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    time_left = 7 - quest_no;
    if (time_left < 0) time_left = 0;
    if (quest_no == 0) target_x = item_x[0];
    else if (quest_no == 1) target_x = 40;
    else if (quest_no == 2) target_x = snake_x;
    else if (quest_no == 3) target_x = item_x[1];
    else if (quest_no == 4) target_x = item_x[9];
    else if (quest_no == 5) target_x = item_x[9];
    else target_x = 106;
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
        + shield_no * 7 + cur_player * 1000
        + quest_no * 13 + wood_no * 31;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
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
        pair(buf, "I", level_no);
        pair(buf, " V", lives);
        pair(buf, " SAU", shield_no);
        pair(buf, " J", cur_player + 1);
        text_at(3, buf, C_ACC);
#else
        pair(buf, "ILHA ", level_no);
        pair(buf, " VIDAS ", lives);
        pair(buf, " SAUDE ", shield_no);
        pair(buf, " J", cur_player + 1);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    char buf[40];
    int code;
    code = msg_id * 10 + wood_no;
    if (code == msg_cache)
        return;
    msg_cache = code;
    buf[0] = 0;
    if (msg_id == 1)
        scat(buf, "ESPADA NA MAO!");
    else if (msg_id == 2)
        scat(buf, "URTIGAS CORTADAS!");
    else if (msg_id == 3)
        scat(buf, "COBRA MORTA!");
    else if (msg_id == 4)
        scat(buf, "TELESCOPIO!");
    else if (msg_id == 5)
        scat(buf, "POLVORA!");
    else if (msg_id == 6) {
        pair(buf, "LENHA ", wood_no);
        scat(buf, "/3");
    } else if (msg_id == 7)
        scat(buf, "COCO: SAUDE +");
    else if (msg_id == 8)
        scat(buf, "SINAL ACESO! AO BARCO");
    else if (msg_id == 9)
        scat(buf, "MORDIDA!");
    else if (msg_id == 10)
        scat(buf, "FALTA LENHA/POLVORA");
    else if (quest_no == 0)
        scat(buf, "PEGUE A ESPADA");
    else if (quest_no == 1)
        scat(buf, "CORTE AS URTIGAS: M");
    else if (quest_no == 2)
        scat(buf, "MATE A COBRA: M");
    else if (quest_no == 3)
        scat(buf, "PEGUE O TELESCOPIO");
    else if (quest_no == 4)
        scat(buf, "LENHA 3 E POLVORA");
    else if (quest_no == 5)
        scat(buf, "ACENDA O SINAL: M");
    else
        scat(buf, "NAVIO A VISTA! AO BARCO");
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

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    paint_base(0, 24, 128, 152);
    draw_entities();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    box_log(0, 44, 128, 16, COL_SEA);
    box_log(10, 36, 108, 10, COL_SAND);
    box_log(30, 28, 68, 10, COL_JUNGLE);
    box_log(56, 14, 3, 16, COL_TRUNK);        /* palmeira */
    box_log(46, 8, 24, 6, COL_TREE);
    box_log(80, 26, 10, 8, COL_TRUNK);        /* fogueira */
    box_log(83, 18, 4, 8, COL_FIRE);
    box_log(81, 21, 8, 5, COL_FIRE);
    draw_player_at(36, 30);
    box_log(100, 48, 20, 4, COL_TRUNK);       /* barco */
    box_log(108, 38, 2, 10, COL_DARK);
    box_log(110, 38, 7, 7, COL_SAND);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"LOST ISLAND",
        "ZX81 1982", "ESCAPE DA ILHA",
        "A NIVEL 2 JOGAD", "M COMECA",
        "FOGO JOYSTICK"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "NAUFRAGO NA ILHA", "ESPADA E URTIGAS",
        "COBRA E TELESCOPIO", "O P A Z MOVE",
        "M ACAO", "JOYSTICK E FOGO",
        "LENHA 3 POLVORA", "ACENDA O SINAL",
        "NAVIO E BARCO", "COCO DA SAUDE",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM NA ILHA", C_ACC);
    buf[0] = 0;
    pair(buf, "ILHAS ", level_no);
    pair(buf, " FEITOS ", hits_no);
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
    if (score >= 800)
        scat(buf, "QUASE EM CASA");
    else if (score >= 300)
        scat(buf, "SINAL NA MEMORIA");
    else
        scat(buf, "A ILHA VENCEU");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void clear_entities(void)
{
    snake_alive = 1;
    snake_x = 40;
    snake_y = 88;
    snake_dir = 1;
    crab_x = 60;
    crab_y = 156;
    crab_dir = 1;
}

static void reset_island(void)
{
    int i;
    for (i = 0; i < 10; i++) item_taken[i] = 0;
    quest_no = 0;
    wood_no = 0;
    has_sword = 0;
    has_scope = 0;
    has_powder = 0;
    nettles_cut = 0;
    fire_lit = 0;
    clear_entities();
}

static void respawn(void)
{
    player_x = 14;
    player_y = 146;
    shield_no = 100;
    invuln_timer = 30;
    fire_prev = 0;
    hunger_timer = 0;
    if (snake_alive) {
        snake_x = 40;
        snake_y = 88;
    }
    crab_x = 60;
    crab_y = 156;
    msg_id = 0;
    game_state = 2;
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
    rams_no = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0;
    p_score[1] = 0;
    p_lives[0] = 3;
    p_lives[1] = 3;
    reset_island();
    respawn();
    sfx_flag();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    p_score[cur_player] = (int)score;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(void)
{
    lives--;
    deaths++;
    p_lives[cur_player] = lives;
    p_score[cur_player] = (int)score;
    game_state = 4;
    death_timer = 45;
    paint_base(player_dx, player_dy, 14, 12);
    box_log(player_x + 1, player_y + 6, 10, 4,
            COL_SHIRT);
    set_msg(9);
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
    if (players_mode == 2 && p_lives[other] > 0) {
        cur_player = other;
        score = (unsigned int)p_score[cur_player];
        lives = p_lives[cur_player];
        respawn();
    } else if (lives > 0) {
        respawn();
    } else if (players_mode == 2 && p_lives[other] > 0) {
        cur_player = other;
        score = (unsigned int)p_score[cur_player];
        lives = p_lives[cur_player];
        respawn();
    } else
        game_over();
}

static int solid_at(int x, int y)
{
    int i;
    if (x < 6 || x > 112 || y < 26 || y > 160)
        return 1;
    if (overlap(x, y, 10, 12, 8, 28, 20, 14))
        return 1;
    if (overlap(x, y, 10, 12, 102, 28, 18, 14))
        return 1;
    for (i = 0; i < 6; i++)
        if (overlap(x, y, 10, 12, tree_x[i], tree_y[i],
                    10, 12))
            return 1;
    if (!nettles_cut &&
        overlap(x, y, 10, 12, 6, 100, 82, 8))
        return 1;
    return 0;
}

static void advance_quest(void)
{
    quest_no++;
    hits_no++;
    msg_id = 0;
    msg_cache = -1;
}

static void collect_items(void)
{
    int i;
    for (i = 0; i < 9; i++)
        if (!item_taken[i] &&
            overlap(player_x, player_y, 10, 12,
                    item_x[i], item_y[i], 12, 11)) {
            item_taken[i] = 1;
            paint_base(item_x[i], item_y[i], 12, 11);
            draw_entities();
            if (i == 0) {
                has_sword = 1;
                score += 50;
                set_msg(1);
                if (quest_no == 0) advance_quest();
            } else if (i == 1) {
                has_scope = 1;
                score += 50;
                set_msg(4);
                if (quest_no == 3) advance_quest();
            } else if (i == 2) {
                has_powder = 1;
                score += 50;
                set_msg(5);
                if (quest_no == 4 && wood_no >= 3)
                    advance_quest();
            } else if (i >= 3 && i <= 5) {
                wood_no++;
                score += 25;
                set_msg(6);
                if (quest_no == 4 && wood_no >= 3 &&
                    has_powder)
                    advance_quest();
            } else {
                shield_no += 25;
                if (shield_no > 100) shield_no = 100;
                score += 10;
                set_msg(7);
            }
            tone_set(128, 9, 6);
            sync_score();
            draw_header();
        }
}

static int near_rect(int rx, int ry, int rw, int rh,
                     int pad)
{
    return overlap(player_x, player_y, 10, 12,
                   rx - pad, ry - pad,
                   rw + pad * 2, rh + pad * 2);
}

static void do_action(void)
{
    shots_no++;
    rams_no++;
    if (quest_no == 1 && has_sword &&
        near_rect(6, 100, 82, 8, 8)) {
        nettles_cut = 1;
        score += 50;
        paint_base(6, 96, 84, 16);
        draw_entities();
        set_msg(2);
        advance_quest();
        tone_set(170, 9, 6);
    } else if (snake_alive && has_sword &&
               near_rect(snake_x, snake_y, 14, 6, 8)) {
        snake_alive = 0;
        score += 100;
        paint_base(snake_x, snake_y, 16, 8);
        draw_entities();
        set_msg(3);
        if (quest_no == 2) advance_quest();
        ay_noise(14, 7);
        noise_on = 1;
        tone_set(90, 9, 6);
    } else if (!fire_lit &&
               near_rect(item_x[9], item_y[9], 12, 12,
                         8)) {
        if (wood_no >= 3 && has_powder) {
            fire_lit = 1;
            score += 200;
            paint_base(100, 68, 22, 16);
            paint_base(100, 138, 24, 24);
            draw_entities();
            set_msg(8);
            if (quest_no == 5) advance_quest();
            tone_set(90, 10, 10);
        } else {
            set_msg(10);
            tone_set(500, 8, 5);
        }
    } else
        tone_set(220, 6, 3);
    sync_score();
    draw_header();
    draw_msg();
}

static void hurt(int dmg)
{
    if (invuln_timer > 0 || game_state != 2)
        return;
    shield_no -= dmg;
    invuln_timer = 35;
    set_msg(9);
    ay_noise(12, 8);
    noise_on = 1;
    tone_set(400, 9, 6);
    sync_score();
    header2_cache = -30000;
    draw_header();
    if (shield_no <= 0) {
        shield_no = 0;
        die();
    }
}

static void escape_island(void)
{
    score += 300 + shield_no;
    hits_no++;
    level_no++;
    reset_island();
    respawn();
    set_msg(8);
    sfx_fanfare();
    sync_score();
    draw_header();
}

static void play_frame(int input)
{
    int fire, nx, ny, period;
    int old_sx, old_cx;
    if (control_joystick_mode) {
        fire = input_fire_joy;
        nx = player_x;
        ny = player_y;
        if (input & MOVE_LEFT) nx -= 2;
        if (input & MOVE_RIGHT) nx += 2;
        if (input & MOVE_UP) ny -= 2;
        if (input & MOVE_DOWN) ny += 2;
    } else {
        fire = held_m;
        nx = player_x;
        ny = player_y;
        if (held_o) nx -= 2;
        if (held_p) nx += 2;
        if (held_a) ny -= 2;
        if (held_z) ny += 2;
    }
    if (!solid_at(nx, player_y))
        player_x = nx;
    if (!solid_at(player_x, ny))
        player_y = ny;
    if (invuln_timer > 0) invuln_timer--;
    /* fome: a saude cai com o tempo */
    hunger_timer++;
    period = 40 - skill_mode * 7 - level_no * 2;
    if (period < 12) period = 12;
    if (hunger_timer >= period) {
        hunger_timer = 0;
        shield_no--;
        header2_cache = -30000;
        draw_header();
        if (shield_no <= 0) {
            shield_no = 0;
            die();
            return;
        }
    }
    /* cobra patrulha a selva */
    old_sx = snake_x;
    if (snake_alive) {
        period = 4 - skill_mode;
        if (level_no >= 3 && period > 1) period--;
        if (period < 1) period = 1;
        if ((frame_no % period) == 0) {
            snake_x += snake_dir;
            if (snake_x > 72) snake_dir = -1;
            if (snake_x < 24) snake_dir = 1;
        }
    }
    /* caranguejo patrulha a praia */
    old_cx = crab_x;
    period = 5 - skill_mode;
    if (period < 2) period = 2;
    if ((frame_no % period) == 0) {
        crab_x += crab_dir;
        if (crab_x > 96) crab_dir = -1;
        if (crab_x < 12) crab_dir = 1;
    }
    if (player_x != player_dx || player_y != player_dy ||
        snake_x != old_sx || crab_x != old_cx) {
        paint_base(player_dx, player_dy, 14, 12);
        if (snake_alive)
            paint_base(old_sx, snake_y, 16, 8);
        paint_base(old_cx, crab_y, 12, 8);
        draw_entities();
    }
    collect_items();
    if (quest_no == 4 && wood_no >= 3 && has_powder)
        advance_quest();
    if (quest_no == 5 && fire_lit)
        advance_quest();
    if (fire && !fire_prev)
        do_action();
    fire_prev = fire;
    if (game_state != 2)
        return;
    if (snake_alive &&
        overlap(player_x, player_y, 10, 12,
                snake_x, snake_y, 14, 6))
        hurt(12 + skill_mode * 3);
    if (game_state != 2)
        return;
    if (overlap(player_x, player_y, 10, 12,
                crab_x, crab_y, 12, 8))
        hurt(8 + skill_mode * 2);
    if (game_state != 2)
        return;
    if (fire_lit && has_scope &&
        overlap(player_x, player_y, 10, 12,
                102, 146, 20, 14))
        escape_island();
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
    round_no = 8001;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    quest_no = 0;
    wood_no = 0;
    shield_no = 100;
    player_x = 14;
    player_y = 146;
    clear_entities();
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
                draw_title();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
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
