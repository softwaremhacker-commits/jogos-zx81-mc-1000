/*
 * THE KNIGHT'S QUEST ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Alan Wake 2,
 * mas nao ha edicao ZX81: e um jogo de 2023
 * da Remedy para PS5, Windows e Xbox Series.
 * Substituto: The Knight's Quest, da Phipps
 * Associates, com versao ZX81 16K confirmada
 * nas descricoes publicas e ainda nao
 * convertido neste conjunto (slug exato
 * conferido nos 308 jogos do repo e nas
 * pastas da sequencia 78). Descricao publica:
 * procurar tesouros perdidos, resgatar a
 * princesa da feiticeira e enfrentar
 * monstros com magias e armas (escorpioes,
 * elfos, gigante, dragao). Recriacao original
 * em acao dessas regras publicas, sem ROM,
 * codigo ou arte copiados; salas, monstros,
 * espada, pocao e portao sao adaptacoes
 * declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 78, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria sem encadear a da ROM,
 * matriz AY reg7 reescrito a cada varredura,
 * desenho incremental, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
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
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 8; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 8; i++)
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
int held_z, held_m, held_q;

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
    held_z = held_m = held_q = 0;
    if (!control_joystick_mode) {
        /* Q sobe, A desce, O esq, P dir, M espada */
        if (scan_line(0xFD) & 0x04) held_q = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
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






/* ---------------- o jogo: The Knight's Quest ----------------
 * Aventura da Phipps Associates com versao
 * ZX81 16K confirmada nas descricoes
 * publicas: procurar tesouros perdidos,
 * resgatar a princesa da feiticeira e
 * enfrentar monstros com magias e armas
 * (escorpioes, elfos, gigante, dragao).
 * Recriacao original em acao dessas regras
 * publicas, sem ROM, codigo ou arte
 * copiados; salas, monstros e a espada sao
 * adaptacoes declaradas: 3 niveis, 3
 * tesouros por nivel abrem o portao, pocao
 * restaura energia, princesa no nivel 3. */
#if defined(SG6)
#define COL_KNIGHT 1
#define COL_MON    3
#define COL_TREAS  2
#define COL_GROUND 2
#define COL_DARK   4
#define COL_STAR   1
#define COL_GATE   3
#define COL_PRIN   1
#elif defined(MONO)
#define COL_KNIGHT 0
#define COL_MON    0
#define COL_TREAS  0
#define COL_GROUND 0
#define COL_DARK   1
#define COL_STAR   0
#define COL_GATE   0
#define COL_PRIN   0
#else
#define COL_KNIGHT 1
#define COL_MON    3
#define COL_TREAS  1
#define COL_GROUND 0
#define COL_DARK   2
#define COL_STAR   1
#define COL_GATE   3
#define COL_PRIN   1
#endif

#define MAX_MON 4
#define MAX_TREAS 3
#define MAX_WALL 6
#define ENERGY_START 90
#define KN_W 14
#define KN_H 16

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
static int energy, drawn_x, drawn_y, header_cache, msg_cache;
static int header2_cache, facing, fire_cool, slash_timer;
static int slash_x, slash_y, slash_w, slash_h, slash_drawn;
static int death_timer, tone_timer, noise_on, drain_timer;
static int treas_level, treas_total, gate_open, won;
static unsigned int rng_state;
static int mon_x[MAX_MON], mon_y[MAX_MON];
static int mon_dx[MAX_MON], mon_dy[MAX_MON];
static int mon_type[MAX_MON], mon_hp[MAX_MON];
static int mon_alive[MAX_MON], mon_cool[MAX_MON];
static int tr_x[MAX_TREAS], tr_y[MAX_TREAS], tr_alive[MAX_TREAS];
static int pot_x, pot_y, pot_alive;
static int wall_x[MAX_WALL], wall_y[MAX_WALL];
static int wall_w[MAX_WALL], wall_h[MAX_WALL];

static const unsigned char peb_x[16] = {
    8, 34, 58, 86, 112, 22, 70, 100,
    44, 124, 16, 64, 94, 40, 78, 118
};
static const unsigned char peb_y[16] = {
    30, 52, 36, 64, 42, 96, 88, 110,
    128, 84, 148, 140, 154, 74, 122, 138
};

/* salas por nivel: paredes internas */
static const unsigned char lvl_wall[3][MAX_WALL][4] = {
    {{70,24,6,50},{70,120,6,48},{30,44,30,6},
     {30,140,30,6},{92,70,6,44},{0,0,0,0}},
    {{44,24,6,66},{44,128,6,40},{82,52,6,66},
     {20,96,24,6},{96,132,24,6},{0,0,0,0}},
    {{36,60,6,80},{64,24,6,54},{64,118,6,50},
     {90,66,26,6},{14,36,22,6},{0,0,0,0}}
};
static const unsigned char lvl_treas[3][MAX_TREAS][2] = {
    {{34,88},{102,34},{102,142}},
    {{16,34},{60,142},{108,34}},
    {{16,142},{50,34},{104,142}}
};
static const unsigned char lvl_mon[3][MAX_MON][3] = {
    {{62,88,0},{104,88,1},{40,142,0},{0,0,0}},
    {{70,40,1},{104,120,0},{24,120,1},{0,0,0}},
    {{52,88,1},{84,36,0},{96,88,2},{24,60,0}}
};
static const unsigned char lvl_pot[3][2] = {
    {16,142},{108,142},{50,142}
};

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
    if (ax + aw < bx) return 0;
    if (bx + bw < ax) return 0;
    if (ay + ah < by) return 0;
    if (by + bh < ay) return 0;
    return 1;
}

static void draw_pebbles_in(int x, int y, int w, int h)
{
    int i;
    for (i = 0; i < 16; i++)
        if (peb_x[i] >= x && peb_x[i] < x + w &&
            peb_y[i] >= y && peb_y[i] < y + h)
            box_log(peb_x[i], peb_y[i], 2, 2, COL_STAR);
}

static void draw_knight_at(int x, int y)
{
    box_log(x + 4, y, 6, 5, COL_KNIGHT);      /* elmo */
    box_log(x + 6, y + 2, 2, 2, COL_DARK);    /* viseira */
    box_log(x + 6, y - 2, 2, 2, COL_MON);     /* pluma */
    box_log(x + 3, y + 5, 8, 6, COL_KNIGHT);  /* armadura */
    box_log(x + 5, y + 7, 4, 2, COL_MON);     /* brasao */
    box_log(x, y + 5, 3, 7, COL_GATE);        /* escudo */
    box_log(x + 11, y + 6, 3, 2, COL_TREAS);  /* espada */
    box_log(x + 3, y + 11, 3, 5, COL_KNIGHT); /* pernas */
    box_log(x + 8, y + 11, 3, 5, COL_KNIGHT);
}

static void draw_mon_at(int type, int x, int y)
{
    if (type == 0) {                          /* escorpiao */
        box_log(x + 2, y + 6, 12, 5, COL_MON);
        box_log(x, y + 4, 4, 4, COL_MON);     /* garra */
        box_log(x + 12, y, 4, 6, COL_MON);    /* cauda */
        box_log(x + 5, y + 11, 2, 3, COL_MON);
        box_log(x + 10, y + 11, 2, 3, COL_MON);
        box_log(x + 4, y + 7, 2, 2, COL_DARK);
    } else if (type == 1) {                   /* elfo */
        box_log(x + 5, y, 6, 5, COL_TREAS);   /* cabeca */
        box_log(x + 2, y + 1, 3, 2, COL_TREAS);
        box_log(x + 11, y + 1, 3, 2, COL_TREAS);
        box_log(x + 4, y + 5, 8, 6, COL_GROUND);
        box_log(x + 5, y + 11, 2, 4, COL_MON);
        box_log(x + 9, y + 11, 2, 4, COL_MON);
        box_log(x + 12, y + 6, 4, 2, COL_DARK);
    } else {                                  /* dragao */
        box_log(x + 3, y + 5, 10, 7, COL_MON);
        box_log(x, y, 6, 5, COL_MON);         /* asa */
        box_log(x + 11, y + 2, 5, 5, COL_MON);/* cabeca */
        box_log(x + 14, y + 4, 2, 2, COL_TREAS);
        box_log(x + 4, y + 12, 3, 3, COL_MON);
        box_log(x + 10, y + 12, 3, 3, COL_MON);
    }
}

static void draw_treas_at(int idx, int x, int y)
{
    if (idx == 1) {                           /* gema */
        box_log(x + 4, y, 5, 4, COL_TREAS);
        box_log(x + 2, y + 4, 9, 4, COL_TREAS);
        box_log(x + 5, y + 8, 3, 4, COL_TREAS);
        box_log(x + 5, y + 2, 2, 2, COL_DARK);
    } else {                                  /* bau */
        box_log(x + 1, y + 3, 11, 9, COL_GATE);
        box_log(x + 1, y + 3, 11, 3, COL_TREAS);
        box_log(x + 5, y + 6, 3, 3, COL_TREAS);
    }
}

static void draw_potion_at(int x, int y)
{
    box_log(x + 5, y, 3, 3, COL_TREAS);
    box_log(x + 3, y + 3, 7, 9, COL_MON);
    box_log(x + 5, y + 5, 3, 3, COL_TREAS);
}

static void draw_gate_at(int x, int y)
{
    box_log(x, y, 4, 24, COL_GATE);
    box_log(x + 8, y, 4, 24, COL_GATE);
    box_log(x, y, 12, 4, COL_GATE);
    if (gate_open)
        box_log(x + 4, y + 4, 4, 20, COL_DARK);
    else
        box_log(x + 4, y + 4, 4, 20, COL_MON);
}

static void draw_princess_at(int x, int y)
{
    box_log(x + 5, y - 2, 4, 3, COL_TREAS);   /* coroa */
    box_log(x + 4, y + 1, 6, 5, COL_PRIN);    /* cabeca */
    box_log(x + 3, y + 6, 8, 10, COL_MON);    /* vestido */
    box_log(x + 1, y + 12, 12, 4, COL_MON);
}

static void redraw_static_in(int x, int y, int w, int h)
{
    int i, ix, iy, iw, ih;
    draw_pebbles_in(x, y, w, h);
    for (i = 0; i < MAX_WALL; i++)
        if (wall_w[i] > 0 &&
            overlap(x, y, w, h, wall_x[i], wall_y[i],
                    wall_w[i], wall_h[i])) {
            ix = x > wall_x[i] ? x : wall_x[i];
            iy = y > wall_y[i] ? y : wall_y[i];
            iw = x + w < wall_x[i] + wall_w[i] ?
                 x + w - ix : wall_x[i] + wall_w[i] - ix;
            ih = y + h < wall_y[i] + wall_h[i] ?
                 y + h - iy : wall_y[i] + wall_h[i] - iy;
            if (iw > 0 && ih > 0)
                box_log(ix, iy, iw, ih, COL_GROUND);
        }
    for (i = 0; i < MAX_TREAS; i++)
        if (tr_alive[i] &&
            overlap(x, y, w, h, tr_x[i], tr_y[i], 13, 13))
            draw_treas_at(i, tr_x[i], tr_y[i]);
    if (pot_alive &&
        overlap(x, y, w, h, pot_x, pot_y, 13, 13))
        draw_potion_at(pot_x, pot_y);
    if (level_no < 3) {
        if (overlap(x, y, w, h, 114, 80, 12, 24))
            draw_gate_at(114, 80);
    } else if (overlap(x, y, w, h, 104, 84, 14, 18))
        draw_princess_at(104, 84);
}

static void erase_box(int x, int y, int w, int h)
{
    box_log(x, y, w, h, C_BG);
    redraw_static_in(x, y, w, h);
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    time_left = energy;
    target_x = -1;
    for (i = 0; i < MAX_MON; i++)
        if (mon_alive[i]) {
            target_x = mon_x[i];
            break;
        }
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
    int code2 = level_no * 101 + lives * 17 +
                treas_total * 13 + energy * 7;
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
        pair(buf, "N", level_no);
        pair(buf, " V", lives);
        pair(buf, " T", treas_total);
        pair(buf, " E", energy);
        text_at(4, buf, C_ACC);
#else
        pair(buf, "NIVEL ", level_no);
        pair(buf, " VIDAS ", lives);
        pair(buf, " TES ", treas_total);
        pair(buf, " EN ", energy);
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
        scat(buf, "TESOURO +50!");
    else if (msg_id == 2)
        scat(buf, "PORTAO ABERTO!");
    else if (msg_id == 3)
        scat(buf, "CAVALEIRO CAIU!");
    else if (msg_id == 4)
        scat(buf, "POCAO +30 EN");
    else if (msg_id == 5)
        scat(buf, "SALVE A PRINCESA!");
    else if (msg_id == 6)
        scat(buf, "FALTAM TESOUROS!");
    else
        scat(buf, "PEGUE OS TESOUROS!");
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
    int i;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_pebbles_in(0, 20, 128, 148);
    box_log(0, 20, 128, 4, COL_GROUND);
    box_log(0, 168, 128, 4, COL_GROUND);
    box_log(0, 20, 4, 152, COL_GROUND);
    box_log(124, 20, 4, 152, COL_GROUND);
    for (i = 0; i < MAX_WALL; i++)
        if (wall_w[i] > 0)
            box_log(wall_x[i], wall_y[i],
                    wall_w[i], wall_h[i], COL_GROUND);
    for (i = 0; i < MAX_TREAS; i++)
        if (tr_alive[i])
            draw_treas_at(i, tr_x[i], tr_y[i]);
    if (pot_alive)
        draw_potion_at(pot_x, pot_y);
    if (level_no < 3)
        draw_gate_at(114, 80);
    else
        draw_princess_at(104, 84);
    draw_knight_at(player_x, player_y);
    drawn_x = player_x;
    drawn_y = player_y;
    for (i = 0; i < MAX_MON; i++)
        if (mon_alive[i]) {
            draw_mon_at(mon_type[i], mon_x[i], mon_y[i]);
            mon_dx[i] = mon_x[i];
            mon_dy[i] = mon_y[i];
        }
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    draw_pebbles_in(0, 0, 128, 64);
    draw_knight_at(16, 28);
    draw_treas_at(0, 44, 32);
    draw_mon_at(2, 72, 28);
    draw_princess_at(104, 28);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"KNIGHTS QUEST",
        "ZX81 PHIPPS", "TESOUROS E",
        "PRINCESA", "A VEL H AJUDA",
        "M COMECA"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "VELOCIDADE ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
    panel_line(11, "FOGO JOYSTICK", C_TXT);
}

static void draw_help(void)
{
    static const char *const ls[12] = {"AJUDA",
        "Q SOBE A DESCE", "O ESQ P DIR",
        "M ESPADA", "JOYSTICK MOVE",
        "FOGO ESPADA", "3 TESOUROS",
        "ABRE O PORTAO", "MATE MONSTROS",
        "ESCORPIAO 25", "ELFO 40 DRAGAO",
        "SALVE PRINCESA"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, won ? "PRINCESA SALVA!" :
               "FIM DA BUSCA", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " TESOUROS ", treas_total);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " RECORDE ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (won)
        scat(buf, "HEROI DO REINO!");
    else if (score >= 300)
        scat(buf, "BUSCA VALENTE");
    else
        scat(buf, "A BUSCA CONTINUA");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void load_level(int keep_treas)
{
    int i, lv = level_no - 1;
    for (i = 0; i < MAX_WALL; i++) {
        wall_x[i] = lvl_wall[lv][i][0];
        wall_y[i] = lvl_wall[lv][i][1];
        wall_w[i] = lvl_wall[lv][i][2];
        wall_h[i] = lvl_wall[lv][i][3];
    }
    if (!keep_treas) {
        treas_level = 0;
        gate_open = 0;
        for (i = 0; i < MAX_TREAS; i++) {
            tr_x[i] = lvl_treas[lv][i][0];
            tr_y[i] = lvl_treas[lv][i][1];
            tr_alive[i] = 1;
        }
        pot_x = lvl_pot[lv][0];
        pot_y = lvl_pot[lv][1];
        pot_alive = 1;
    }
    for (i = 0; i < MAX_MON; i++) {
        mon_x[i] = lvl_mon[lv][i][0];
        mon_y[i] = lvl_mon[lv][i][1];
        mon_type[i] = lvl_mon[lv][i][2];
        mon_alive[i] = mon_x[i] > 0 ? 1 : 0;
        mon_hp[i] = mon_type[i] == 2 ? 3 :
                    mon_type[i] == 1 ? 2 : 1;
        mon_cool[i] = 0;
        mon_dx[i] = mon_x[i];
        mon_dy[i] = mon_y[i];
    }
    player_x = 10;
    player_y = 88;
    facing = 0;
    fire_cool = 0;
    slash_timer = 0;
    slash_drawn = 0;
    drain_timer = 0;
    msg_id = level_no == 3 ? 5 : 0;
    game_state = 2;
    draw_field();
    sync_score();
}

static void respawn(void)
{
    energy = ENERGY_START;
    load_level(1);
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(31415 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    lives = 3;
    level_no = 1;
    treas_total = 0;
    won = 0;
    energy = ENERGY_START;
    load_level(0);
    sfx_flag();
}

static void game_over(void)
{
    end_reason = won ? 2 : 1;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(void)
{
    lives--;
    deaths++;
    game_state = 4;
    death_timer = 45;
    erase_box(drawn_x, drawn_y - 2, KN_W, KN_H + 2);
    box_log(player_x + 2, player_y + 2, 10, 10, COL_MON);
    box_log(player_x + 5, player_y + 5, 4, 4, COL_TREAS);
    if (slash_drawn) {
        erase_box(slash_x, slash_y, slash_w, slash_h);
        slash_drawn = 0;
    }
    set_msg(3);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static int hits_wall(int x, int y, int w, int h)
{
    int i;
    if (x < 5 || y < 25 || x + w > 123 || y + h > 167)
        return 1;
    for (i = 0; i < MAX_WALL; i++)
        if (wall_w[i] > 0 &&
            overlap(x, y, w, h, wall_x[i], wall_y[i],
                    wall_w[i], wall_h[i]))
            return 1;
    return 0;
}

static void kill_mon(int i)
{
    erase_box(mon_dx[i], mon_dy[i], 16, 15);
    mon_alive[i] = 0;
    hits_no++;
    if (mon_type[i] == 0) score += 25;
    else if (mon_type[i] == 1) score += 40;
    else score += 100;
    ay_noise(14, 7);
    noise_on = 1;
    tone_set(90, 9, 6);
    sync_score();
    draw_header();
}

static void play_frame(int input)
{
    int i, fire, dx, dy, nx, ny, step;
    dx = 0;
    dy = 0;
    if (control_joystick_mode) {
        if (input & MOVE_UP) dy = -2;
        if (input & MOVE_DOWN) dy = 2;
        if (input & MOVE_LEFT) dx = -2;
        if (input & MOVE_RIGHT) dx = 2;
        fire = input_fire_joy;
    } else {
        if (held_q) dy = -2;
        if (held_a) dy = 2;
        if (held_o) dx = -2;
        if (held_p) dx = 2;
        fire = held_m;
    }
    if (dx > 0) facing = 0;
    else if (dx < 0) facing = 1;
    else if (dy < 0) facing = 2;
    else if (dy > 0) facing = 3;
    nx = player_x + dx;
    if (dx != 0 && !hits_wall(nx, player_y, KN_W, KN_H))
        player_x = nx;
    ny = player_y + dy;
    if (dy != 0 && !hits_wall(player_x, ny, KN_W, KN_H))
        player_y = ny;
    if (player_x != drawn_x || player_y != drawn_y) {
        erase_box(drawn_x, drawn_y - 2, KN_W, KN_H + 2);
        draw_knight_at(player_x, player_y);
        drawn_x = player_x;
        drawn_y = player_y;
    }
    /* espada */
    if (fire_cool > 0) fire_cool--;
    if (slash_timer > 0) {
        slash_timer--;
        if (slash_timer == 0 && slash_drawn) {
            erase_box(slash_x, slash_y, slash_w, slash_h);
            slash_drawn = 0;
            if (player_x == drawn_x && player_y == drawn_y)
                draw_knight_at(player_x, player_y);
        }
    }
    if (fire && fire_cool == 0 && slash_timer == 0) {
        shots_no++;
        fire_cool = 14;
        slash_timer = 6;
        if (facing == 0) {
            slash_x = player_x + KN_W;
            slash_y = player_y + 4;
            slash_w = 14; slash_h = 4;
        } else if (facing == 1) {
            slash_x = player_x - 14;
            slash_y = player_y + 4;
            slash_w = 14; slash_h = 4;
        } else if (facing == 2) {
            slash_x = player_x + 5;
            slash_y = player_y - 12;
            slash_w = 4; slash_h = 12;
        } else {
            slash_x = player_x + 5;
            slash_y = player_y + KN_H;
            slash_w = 4; slash_h = 12;
        }
        if (slash_x < 4) slash_x = 4;
        if (slash_y < 24) slash_y = 24;
        box_log(slash_x, slash_y, slash_w, slash_h,
                COL_TREAS);
        slash_drawn = 1;
        tone_set(160, 7, 4);
    }
    if (slash_timer > 0)
        for (i = 0; i < MAX_MON; i++)
            if (mon_alive[i] && mon_cool[i] == 0 &&
                overlap(slash_x, slash_y, slash_w, slash_h,
                        mon_x[i], mon_y[i], 16, 15)) {
                mon_hp[i]--;
                mon_cool[i] = 20;
                if (mon_hp[i] <= 0)
                    kill_mon(i);
                else
                    tone_set(220, 8, 4);
            }
    /* monstros perseguem */
    step = skill_mode == 1 ? 5 : skill_mode == 3 ? 3 : 4;
    for (i = 0; i < MAX_MON; i++)
        if (mon_alive[i]) {
            if (mon_cool[i] > 0) mon_cool[i]--;
            if ((frame_no + i) % step == 0) {
                dx = 0;
                dy = 0;
                if (player_x > mon_x[i] + 2) dx = 1;
                else if (player_x + 2 < mon_x[i]) dx = -1;
                if (player_y > mon_y[i] + 2) dy = 1;
                else if (player_y + 2 < mon_y[i]) dy = -1;
                if (dx != 0 &&
                    !hits_wall(mon_x[i] + dx, mon_y[i],
                               16, 15))
                    mon_x[i] += dx;
                else if (dy != 0 &&
                         !hits_wall(mon_x[i],
                                    mon_y[i] + dy, 16, 15))
                    mon_y[i] += dy;
                if (mon_x[i] != mon_dx[i] ||
                    mon_y[i] != mon_dy[i]) {
                    erase_box(mon_dx[i], mon_dy[i], 16, 15);
                    draw_mon_at(mon_type[i],
                                mon_x[i], mon_y[i]);
                    mon_dx[i] = mon_x[i];
                    mon_dy[i] = mon_y[i];
                }
            }
        }
    /* tesouros e pocao */
    for (i = 0; i < MAX_TREAS; i++)
        if (tr_alive[i] &&
            overlap(player_x, player_y, KN_W, KN_H,
                    tr_x[i], tr_y[i], 13, 13)) {
            tr_alive[i] = 0;
            treas_level++;
            treas_total++;
            score += 50;
            erase_box(tr_x[i], tr_y[i], 13, 13);
            draw_knight_at(player_x, player_y);
            tone_set(128, 9, 6);
            if (treas_level >= 3 && level_no < 3) {
                gate_open = 1;
                draw_gate_at(114, 80);
                set_msg(2);
            } else if (treas_level >= 3)
                set_msg(5);
            else
                set_msg(1);
            sync_score();
            draw_header();
        }
    if (pot_alive &&
        overlap(player_x, player_y, KN_W, KN_H,
                pot_x, pot_y, 13, 13)) {
        pot_alive = 0;
        energy += 30;
        if (energy > 99) energy = 99;
        score += 15;
        erase_box(pot_x, pot_y, 13, 13);
        draw_knight_at(player_x, player_y);
        set_msg(4);
        tone_set(128, 9, 6);
        sync_score();
        draw_header();
    }
    /* portao / princesa */
    if (level_no < 3 && gate_open &&
        overlap(player_x, player_y, KN_W, KN_H,
                114, 80, 12, 24)) {
        level_no++;
        score += 100;
        energy = ENERGY_START;
        load_level(0);
        sfx_flag();
        return;
    }
    if (level_no == 3 &&
        overlap(player_x, player_y, KN_W, KN_H,
                104, 84, 14, 18)) {
        if (treas_level >= 3) {
            won = 1;
            score += 200;
            game_over();
            return;
        }
        set_msg(6);
    }
    /* contato com monstro */
    for (i = 0; i < MAX_MON; i++)
        if (mon_alive[i] &&
            overlap(player_x + 2, player_y + 2,
                    KN_W - 4, KN_H - 4,
                    mon_x[i] + 2, mon_y[i] + 2, 12, 11)) {
            die();
            return;
        }
    /* energia drena devagar */
    drain_timer++;
    if (drain_timer >= 60) {
        drain_timer = 0;
        energy--;
        sync_score();
        draw_header();
        if (energy <= 0) {
            energy = 0;
            die();
            return;
        }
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
    round_no = 7801;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    lives = 3;
    level_no = 1;
    player_x = 10;
    player_y = 88;
    energy = ENERGY_START;
    lives = 3;
    level_no = 1;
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
                if (death_timer <= 0) {
                    if (lives > 0)
                        respawn();
                    else
                        game_over();
                }
            }
        }
        frame_wait();
    }
    return 0;
}
