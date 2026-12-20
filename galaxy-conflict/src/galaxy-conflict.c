/*
 * GALAXY CONFLICT ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Like a
 * Dragon: Infinite Wealth, mas nao ha
 * edicao ZX81: e um jogo de 2024 da Sega
 * para plataformas modernas. O substituto
 * anterior War of the Worlds duplicou o da
 * vaga Tekken e foi descartado. O substituto
 * e Galaxy Conflict, da Martech (1983),
 * confirmado para o ZX81 16K (jogo de
 * tabuleiro moderado pelo computador, com
 * tabuleiro, contadores e programa; dois
 * jogadores constroem frotas de Eoncruisers
 * e lutam pela supremacia da galaxia) e
 * ainda nao convertido neste conjunto (slug
 * "galaxy-conflict" ausente do repositorio
 * de 312 jogos e das demais pastas da
 * sequencia 79). Recriacao original dessas
 * regras publicas, sem ROM, codigo ou arte
 * copiados; mapa de 12 planetas na tela,
 * creditos, construcao na base, rival do
 * computador e metas sao adaptacoes
 * declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 79, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria sem encadear a da ROM,
 * matriz AY reg7 reescrito a cada varredura,
 * desenho incremental, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E, SG6 -DSG6 $60
 * (A/S global, placar em letras de bloco,
 * EMU1000 nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
 */
#define MOVE_FIRE  16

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






/* ---------------- o jogo: GALAXY CONFLICT ------------
 * Descricao publica da epoca da versao ZX81
 * (Martech, 1983, 16K): jogo de tabuleiro
 * moderado pelo computador, com tabuleiro,
 * contadores, marcadores e programa; dois
 * jogadores constroem e mantem frotas de
 * batalha de "Eoncruisers" e lutam pela
 * supremacia da galaxia. Adaptacoes
 * declaradas: o tabuleiro vira o mapa de 12
 * planetas na tela, um jogador contra a
 * frota rival controlada pelo computador
 * (dois jogadores alternam campanhas),
 * creditos dos planetas constroem cruzadores
 * na base e o fogo ataca planeta vizinho;
 * vence quem tomar a base rival ou 9
 * planetas, perde quem tiver a base tomada. */
#if defined(SG6)
#define COL_SHIP   1
#define COL_ENEMY  3
#define COL_LASER  1
#define COL_PAD    2
#define COL_GROUND 2
#define COL_DARK   4
#define COL_STAR   1
#elif defined(MONO)
#define COL_SHIP   0
#define COL_ENEMY  0
#define COL_LASER  0
#define COL_PAD    0
#define COL_GROUND 0
#define COL_DARK   1
#define COL_STAR   0
#else
#define COL_SHIP   1
#define COL_ENEMY  3
#define COL_LASER  1
#define COL_PAD    0
#define COL_GROUND 0
#define COL_DARK   2
#define COL_STAR   1
#endif

#define NPLANET 12
#define HOME_P 0
#define HOME_E 1

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
int players_mode, cur_player;
int fleet_no, credits_no, planets_no;
int enemy_x, enemy_y, enemy_fleet;
static int ship_drawn_x, ship_drawn_y;
static int en_drawn_x, en_drawn_y;
static int header_cache, header2_cache, msg_cache;
static int fire_cool, death_timer, tone_timer;
static int noise_on, quota, income_timer, ai_timer;
static int p_score[2], p_lives[2];
static unsigned int rng_state;
static int pl_x[NPLANET], pl_y[NPLANET];
static int pl_owner[NPLANET], pl_garr[NPLANET];

static const unsigned char star_x[16] = {
    8, 34, 58, 86, 112, 22, 70, 100,
    44, 124, 16, 64, 94, 40, 78, 118
};
static const unsigned char star_y[16] = {
    30, 52, 36, 64, 42, 96, 88, 110,
    128, 84, 148, 140, 154, 74, 122, 138
};
static const unsigned char base_x[NPLANET] = {
    12, 104, 36, 60, 84, 36, 60, 84, 36, 60, 84, 60
};
static const unsigned char base_y[NPLANET] = {
    84, 84, 36, 28, 36, 84, 76, 84, 132, 140, 132, 108
};
static const unsigned char base_g[NPLANET] = {
    5, 5, 2, 3, 2, 2, 4, 3, 3, 2, 4, 5
};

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

static void draw_stars_in(int x, int y, int w, int h)
{
    int i;
    for (i = 0; i < 16; i++)
        if (star_x[i] >= x && star_x[i] < x + w &&
            star_y[i] >= y && star_y[i] < y + h)
            box_log(star_x[i], star_y[i], 2, 2, COL_STAR);
}

static void erase_box(int x, int y, int w, int h)
{
    box_log(x, y, w, h, C_BG);
    draw_stars_in(x, y, w, h);
}

static int owner_color(int owner)
{
    if (owner == 1) return COL_SHIP;
    if (owner == 2) return COL_ENEMY;
    return COL_PAD;
}

static void draw_planet(int i)
{
    int x, y, c;
    x = pl_x[i];
    y = pl_y[i];
    c = owner_color(pl_owner[i]);
    box_log(x + 2, y, 8, 3, c);
    box_log(x, y + 3, 12, 6, c);
    box_log(x + 2, y + 9, 8, 3, c);
    box_log(x + 4, y + 4, 4, 4, COL_DARK);
    box_log(x + 5, y + 5, 2, 2, COL_LASER);
    if (i == HOME_P || i == HOME_E) {
        box_log(x + 5, y - 4, 2, 4, COL_LASER);
        box_log(x + 3, y + 12, 6, 2, COL_LASER);
    }
}

static void draw_planets(void)
{
    int i;
    for (i = 0; i < NPLANET; i++)
        draw_planet(i);
}

static void draw_planets_near(int x, int y)
{
    int i, dx, dy;
    for (i = 0; i < NPLANET; i++) {
        dx = pl_x[i] - x;
        if (dx < 0) dx = -dx;
        dy = pl_y[i] - y;
        if (dy < 0) dy = -dy;
        if (dx < 28 && dy < 28)
            draw_planet(i);
    }
}

static void draw_ship_at(int x, int y, int enemy)
{
    int c;
    c = enemy ? COL_ENEMY : COL_SHIP;
    box_log(x + 6, y, 4, 4, c);
    box_log(x + 2, y + 4, 12, 4, c);
    box_log(x, y + 8, 16, 3, c);
    box_log(x + 6, y + 5, 4, 3, COL_DARK);
    box_log(x + 1, y + 11, 4, 3, COL_LASER);
    box_log(x + 11, y + 11, 4, 3, COL_LASER);
}

static int count_planets(int owner)
{
    int i, n;
    n = 0;
    for (i = 0; i < NPLANET; i++)
        if (pl_owner[i] == owner)
            n++;
    return n;
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    planets_no = count_planets(1);
    time_left = quota - planets_no;
    if (time_left < 0) time_left = 0;
    target_x = enemy_x;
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
    int code, code2;
    sync_score();
    code = (int)score * 3 + (int)hi_score * 11
        + credits_no * 101 + fleet_no * 17;
    code2 = level_no * 101 + lives * 17
        + planets_no * 7 + cur_player * 1000
        + enemy_fleet * 13;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "PTS ", (int)score);
        pair(buf, " CR ", credits_no);
        pair(buf, " FR ", fleet_no);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PONTOS ", (int)score);
        pair(buf, " CRED ", credits_no);
        pair(buf, " FROTA ", fleet_no);
        small_text_at(2, buf, C_TXT);
#endif
    }
    if (code2 != header2_cache) {
        header2_cache = code2;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "G", level_no);
        pair(buf, " V", lives);
        pair(buf, " PL ", planets_no);
        pair(buf, "/9 R", enemy_fleet);
        text_at(4, buf, C_ACC);
#else
        pair(buf, "GAL ", level_no);
        pair(buf, " VIDAS ", lives);
        pair(buf, " PLAN ", planets_no);
        pair(buf, "/9 RIV ", enemy_fleet);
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
        scat(buf, "PLANETA TOMADO!");
    else if (msg_id == 2)
        scat(buf, "CRUZADOR PRONTO!");
    else if (msg_id == 3)
        scat(buf, "BASE TOMADA!");
    else if (msg_id == 4)
        scat(buf, "FROTA PERDIDA!");
    else if (msg_id == 5)
        scat(buf, "RIVAL AVANCA!");
    else if (msg_id == 6)
        scat(buf, "SEM CREDITOS!");
    else if (msg_id == 7)
        scat(buf, "ATAQUE FALHOU!");
    else
        scat(buf, "TOME 9 PLANETAS!");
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
    draw_stars_in(0, 20, 128, 150);
    draw_planets();
    draw_ship_at(enemy_x, enemy_y, 1);
    en_drawn_x = enemy_x;
    en_drawn_y = enemy_y;
    draw_ship_at(player_x, player_y, 0);
    ship_drawn_x = player_x;
    ship_drawn_y = player_y;
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
    draw_stars_in(0, 0, 128, 60);
    for (i = 0; i < 5; i++) {
        pl_x[i] = 10 + i * 26;
        pl_y[i] = 24;
        pl_owner[i] = (i == 0) ? 1 : (i == 4) ? 2 : 0;
        draw_planet(i);
    }
    draw_ship_at(24, 40, 0);
    draw_ship_at(88, 40, 1);
    box_log(44, 46, 40, 2, COL_LASER);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"GALAXY",
        "CONFLICT ZX81", "FROTAS E PLANETAS",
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
        "O P A Z MOVEM", "M ATACA CONSTROI",
        "JOYSTICK MOVE", "E FOGO ATACA",
        "NA BASE CONSTROI", "CUSTA 10 CRED",
        "PLANETA DA CRED", "TOME 9 PLANETAS",
        "OU A BASE RIVAL", "NAO PERCA A SUA",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, end_reason == 2 ?
               "SUPREMACIA!" : "GALAXIA PERDIDA",
               C_ACC);
    buf[0] = 0;
    pair(buf, "GALAXIAS ", level_no);
    pair(buf, " TOMADAS ", hits_no);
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
    if (score >= 600)
        scat(buf, "ALMIRANTE GALACTICO!");
    else if (score >= 250)
        scat(buf, "FROTA VITORIOSA");
    else
        scat(buf, "O RIVAL DOMINA");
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
    int i;
    for (i = 0; i < NPLANET; i++) {
        pl_x[i] = base_x[i];
        pl_y[i] = base_y[i];
        pl_owner[i] = 0;
        pl_garr[i] = base_g[i];
    }
    pl_owner[HOME_P] = 1;
    pl_owner[HOME_E] = 2;
}

static void setup_galaxy(void)
{
    clear_entities();
    pl_garr[HOME_E] = 4 + skill_mode + level_no;
    player_x = pl_x[HOME_P];
    player_y = pl_y[HOME_P] - 16;
    enemy_x = pl_x[HOME_E];
    enemy_y = pl_y[HOME_E] - 16;
    fleet_no = 6;
    enemy_fleet = 6 + skill_mode + level_no;
    credits_no = 20;
    fire_cool = 0;
    income_timer = 90;
    ai_timer = 70;
    msg_id = 0;
    game_state = 2;
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(19830 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    lives = 3;
    level_no = 1;
    quota = 9;
    cur_player = 0;
    p_score[0] = 0;
    p_score[1] = 0;
    p_lives[0] = 3;
    p_lives[1] = 3;
    setup_galaxy();
    sfx_flag();
}

static void game_over(int won)
{
    end_reason = won ? 2 : 1;
    game_state = 5;
    p_score[cur_player] = (int)score;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(int base_taken)
{
    lives--;
    deaths++;
    p_lives[cur_player] = lives;
    p_score[cur_player] = (int)score;
    game_state = 4;
    death_timer = 45;
    erase_box(ship_drawn_x, ship_drawn_y, 16, 15);
    box_log(player_x + 1, player_y + 2, 14, 10, COL_ENEMY);
    box_log(player_x + 5, player_y + 5, 6, 4, COL_LASER);
    set_msg(base_taken ? 3 : 4);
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
        setup_galaxy();
    } else if (lives > 0) {
        setup_galaxy();
    } else if (players_mode == 2 && p_lives[other] > 0) {
        cur_player = other;
        score = (unsigned int)p_score[cur_player];
        lives = p_lives[cur_player];
        setup_galaxy();
    } else
        game_over(0);
}

static int near_planet(int x, int y)
{
    int i, dx, dy, best, best_d;
    best = -1;
    best_d = 1000;
    for (i = 0; i < NPLANET; i++) {
        dx = x - pl_x[i];
        if (dx < 0) dx = -dx;
        dy = (y + 8) - pl_y[i];
        if (dy < 0) dy = -dy;
        if (dx <= 15 && dy <= 20 && dx + dy < best_d) {
            best_d = dx + dy;
            best = i;
        }
    }
    return best;
}

static void win_galaxy(void)
{
    score += 200;
    hits_no++;
    level_no++;
    if (level_no > 5) {
        game_over(1);
        return;
    }
    set_msg(1);
    setup_galaxy();
    set_msg(1);
    sfx_fanfare();
}

static void player_action(void)
{
    int i;
    i = near_planet(player_x, player_y);
    shots_no++;
    if (i < 0) {
        tone_set(220, 7, 4);
        return;
    }
    if (pl_owner[i] == 1) {
        if (credits_no >= 10) {
            credits_no -= 10;
            fleet_no++;
            pl_garr[i]++;
            set_msg(2);
            tone_set(140, 8, 5);
        } else {
            set_msg(6);
            tone_set(400, 8, 5);
        }
    } else if (fleet_no > pl_garr[i]) {
        fleet_no -= pl_garr[i] / 2;
        if (fleet_no < 1) fleet_no = 1;
        pl_owner[i] = 1;
        pl_garr[i] = 3;
        hits_no++;
        score += 50;
        if (i == HOME_E) {
            draw_field();
            win_galaxy();
            return;
        }
        set_msg(1);
        ay_noise(14, 7);
        noise_on = 1;
        tone_set(90, 9, 6);
        draw_field();
        if (count_planets(1) >= quota) {
            win_galaxy();
            return;
        }
    } else {
        pl_garr[i] -= fleet_no / 2;
        fleet_no -= 2;
        set_msg(7);
        ay_noise(12, 8);
        noise_on = 1;
        tone_set(300, 9, 6);
        if (fleet_no <= 0) {
            fleet_no = 0;
            draw_header();
            die(0);
            return;
        }
    }
    draw_header();
}

static void enemy_step(void)
{
    int i, dx, dy, defence;
    /* constroi e avanca rumo a base do jogador,
     * tomando os planetas do caminho */
    enemy_fleet++;
    i = near_planet(enemy_x, enemy_y);
    if (i >= 0 && pl_owner[i] != 2) {
        if (i == HOME_P) {
            defence = pl_garr[i] + fleet_no;
            if (enemy_fleet > defence) {
                pl_owner[i] = 2;
                draw_field();
                die(1);
                return;
            }
            pl_garr[i] -= 2;
            if (pl_garr[i] < 0) pl_garr[i] = 0;
            enemy_fleet -= 1;
            set_msg(5);
            draw_header();
            return;
        }
        if (enemy_fleet > pl_garr[i]) {
            enemy_fleet -= pl_garr[i] / 2;
            pl_owner[i] = 2;
            pl_garr[i] = 3;
            set_msg(5);
            draw_field();
            return;
        }
        pl_garr[i] -= 1;
        if (pl_garr[i] < 1) pl_garr[i] = 1;
    }
    dx = pl_x[HOME_P] - enemy_x;
    dy = (pl_y[HOME_P] - 16) - enemy_y;
    if (dx < -3) enemy_x -= 6;
    else if (dx > 3) enemy_x += 6;
    else if (dy < -3) enemy_y -= 6;
    else if (dy > 3) enemy_y += 6;
    erase_box(en_drawn_x, en_drawn_y, 16, 15);
    draw_planets_near(en_drawn_x, en_drawn_y);
    draw_ship_at(enemy_x, enemy_y, 1);
    en_drawn_x = enemy_x;
    en_drawn_y = enemy_y;
    draw_ship_at(player_x, player_y, 0);
    ship_drawn_x = player_x;
    ship_drawn_y = player_y;
    draw_header();
}

static void play_frame(int input)
{
    int fire, moved;
    moved = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) { player_x -= 2; moved = 1; }
        if (input & MOVE_RIGHT) { player_x += 2; moved = 1; }
        if (input & MOVE_UP) { player_y -= 2; moved = 1; }
        if (input & MOVE_DOWN) { player_y += 2; moved = 1; }
        fire = input_fire_joy;
    } else {
        if (held_o) { player_x -= 2; moved = 1; }
        if (held_p) { player_x += 2; moved = 1; }
        if (held_a) { player_y -= 2; moved = 1; }
        if (held_z) { player_y += 2; moved = 1; }
        fire = held_m;
    }
    if (player_x < 2) player_x = 2;
    if (player_x > 110) player_x = 110;
    if (player_y < 22) player_y = 22;
    if (player_y > 160) player_y = 160;
    if (moved) {
        erase_box(ship_drawn_x, ship_drawn_y, 16, 15);
        draw_planets_near(ship_drawn_x, ship_drawn_y);
        draw_ship_at(enemy_x, enemy_y, 1);
        en_drawn_x = enemy_x;
        en_drawn_y = enemy_y;
        draw_ship_at(player_x, player_y, 0);
        ship_drawn_x = player_x;
        ship_drawn_y = player_y;
    }
    if (fire_cool > 0) fire_cool--;
    if (fire && fire_cool == 0) {
        fire_cool = 14;
        player_action();
        if (game_state != 2)
            return;
    }
    if (income_timer > 0) income_timer--;
    else {
        income_timer = 90;
        credits_no += count_planets(1) * 2;
        if (credits_no > 99) credits_no = 99;
        score += 1;
        draw_header();
    }
    if (ai_timer > 0) ai_timer--;
    else {
        ai_timer = 46 - skill_mode * 7 - level_no * 2;
        if (ai_timer < 16) ai_timer = 16;
        enemy_step();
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
    round_no = 7901;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    quota = 9;
    player_x = 12;
    player_y = 84;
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
