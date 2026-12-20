/*
 * PANIC HR ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Pokemon Red,
 * mas nao ha edicao ZX81 (Pokemon Red e de
 * 1996, Game Boy). Substituto: Panic HR
 * (Toddy Software, ZX81 16K, 2010), confirmado
 * no catalogo Sinclair Library e ainda nao
 * convertido. Regras do genero Panic/Space
 * Panic em descricoes publicas: plataformas e
 * escadas, cavar buracos, prender monstros,
 * fechar o buraco para derruba-los; fortes
 * caem mais andares; oxigenio limitado.
 * Recriacao original, sem ROM/codigo/arte.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 65, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz AY reg7
 * reescrito, desenho incremental, Q=baixo do
 * joystick 1, quem comeca escolhe teclado/
 * joystick. CG6 $98, RG6 -DMONO $9E, SG6
 * -DSG6 $60 (A/S global, placar em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de comparacoes booleanas.
 */

#define MOVE_UP    8
#define MOVE_FIRE  16

#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     2
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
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
#else
/* CG6: agua azul, rocha verde, submersivel
 * e tesouro amarelos, tubarao/mina vermelhos */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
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
    if (!control_joystick_mode) {
        /* P O A S K L seguradas (cerco e ajuste) */
        static const unsigned char latch[6] =
            {0xFE, 0x7F, 0xFD, 0xF7, 0xF7, 0xEF};
        static const unsigned char mask[6] =
            {0x04, 0x02, 0x01, 0x04, 0x02, 0x02};
        int *held[6];
        int i;
        held[0] = &held_p;
        held[1] = &held_o;
        held[2] = &held_a;
        held[3] = &held_s;
        held[4] = &held_k;
        held[5] = &held_l;
        for (i = 0; i < 6; i++)
            if (scan_line(latch[i]) & mask[i])
                *held[i] = 1;
        if (scan_line(0xDF) & 0x02)
            input_fire_key = 1;           /* M */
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






/* ---------------- o jogo: Panic HR ----------------
 * Plataformas e escadas: cave buracos no piso
 * (fogo), atraia os monstros para cair neles e
 * aperte fogo de novo para fechar o buraco e
 * derrubar o monstro preso. Monstro forte
 * (numero 2 ou 3) so morre caindo esse numero
 * de andares de uma vez: alinhe buracos na
 * vertical. Se ele sair do buraco, fica mais
 * forte. Piso de baixo nao se cava. Oxigenio
 * acaba com o tempo. Limpe 3 telas para vencer. */
#define COLS 16
#define FLOORS 5
#define CELL_W 8
#define ORIG_Y 24
#define FLOOR_H 30
#define NMON 3
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, speed, want_dir;
int dots_left, dots_eaten, ghosts_eaten, deaths;
int boosts, frightened, chain, end_reason;
int air_left, torp_x, torp_y, torp_dir, torp_on;
int bomb_x, bomb_y, bomb_on;
int dist_no, scroll_timer;
int mon_x[NMON], mon_y[NMON], mon_str[NMON], mon_on[NMON];
int mon_trap[NMON], mon_timer[NMON];
int holes[FLOORS]; /* bitmask de colunas cavadas */
int move_timer, mon_tick, air_tick;
static int prev_input, header_cache, msg_cache;
int prev_fire_key;
static unsigned int rng_state;
#if defined(SG6)
#define C_PLAT 2
#define C_BG2 4
#define C_LAD 1
#define C_MON 0
#define C_PLAYER 3
#define C_HOLE 4
#elif defined(MONO)
#define C_PLAT 0
#define C_BG2 1
#define C_LAD 0
#define C_MON 0
#define C_PLAYER 0
#define C_HOLE 1
#else
#define C_PLAT 0
#define C_BG2 2
#define C_LAD 1
#define C_MON 3
#define C_PLAYER 1
#define C_HOLE 2
#endif
/* escadas entre o andar f e f+1: duas colunas */
static const int ladder_x[4][2]={{3,11},{7,13},{2,9},{6,12}};
static unsigned int rng(void){rng_state=rng_state*25173U+13849U;return (rng_state>>8)&0xFF;}
static void sync_score(void){if(score>hi_score)hi_score=score;level_no=round_no;*(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void rect_log(int x,int y,int w,int h,unsigned char c){
#ifdef SG6
 int ew=(w+1)/2,eh=(h+3)/4;if(ew<1)ew=1;if(eh<1)eh=1;rect_el(x/2,y/4,ew,eh,c);
#else
 rect(x,y,w,h,c);
#endif
}
static int floor_top(int f){return ORIG_Y+f*FLOOR_H;}
static int has_hole(int f,int cx){return (holes[f]>>cx)&1;}
static int is_ladder(int f,int cx){ /* escada ligando f a f+1 */
 if(f<0||f>3)return 0;
 if(ladder_x[f][0]==cx)return 1;
 if(ladder_x[f][1]==cx)return 1;
 return 0;}
static void draw_header(void){char buf[48];int code=(int)score+lives*31+round_no*101+dots_eaten*13+air_left/10;if(code==header_cache)return;header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"P",(int)score);pair(buf," V",lives);pair(buf," AR",air_left/10);text_at(1,buf,C_TXT);
#else
 pair(buf,"PTS ",(int)score);pair(buf," TELA ",round_no);pair(buf,"/3 VIDAS ",lives);small_text_at(2,buf,C_TXT);buf[0]=0;pair(buf,"MONSTROS ",dots_left);pair(buf," AR ",air_left/10);small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){const char*s;if(msg_id==msg_cache)return;msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="CAVE E PRENDA";else if(msg_id==2)s="BURACO CAVADO";else if(msg_id==3)s="MONSTRO PRESO!";else if(msg_id==4)s="PEGOU VOCE";else if(msg_id==5)s="MORREU NA QUEDA";else if(msg_id==6)s="SEM OXIGENIO";else if(msg_id==7)s="PISO FIRME";else if(msg_id==8)s="ESCAPOU FORTE";else if(msg_id==9)s="VOCE VENCEU!";else s="FECHE O BURACO";
#else
 if(msg_id==1)s="CAVE BURACOS E PRENDA";else if(msg_id==2)s="BURACO CAVADO";else if(msg_id==3)s="MONSTRO PRESO: FECHE!";else if(msg_id==4)s="O MONSTRO PEGOU VOCE";else if(msg_id==5)s="MONSTRO MORREU NA QUEDA";else if(msg_id==6)s="ACABOU O OXIGENIO";else if(msg_id==7)s="PISO DE BAIXO NAO CAVA";else if(msg_id==8)s="ESCAPOU MAIS FORTE";else if(msg_id==9)s="PANICO VENCIDO!";else s="FECHE O BURACO COM FOGO";
#endif
#ifdef SG6
 text_at(45,s,C_ACC);
#else
 small_text_at(182,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
static void draw_cell(int cx,int f){
 int x=cx*CELL_W,y=floor_top(f);
 rect_log(x,y,CELL_W,FLOOR_H,C_BG2);
 /* escadas que sobem deste andar e descem dele */
 if(is_ladder(f-1,cx)){rect_log(x+1,y,1,18,C_LAD);rect_log(x+6,y,1,18,C_LAD);
#ifndef SG6
  rect_log(x+1,y+4,6,1,C_LAD);rect_log(x+1,y+10,6,1,C_LAD);
#endif
 }
 if(is_ladder(f,cx)){rect_log(x+1,y+18,1,12,C_LAD);rect_log(x+6,y+18,1,12,C_LAD);}
 /* plataforma */
 if(has_hole(f,cx)){
  rect_log(x,y+18,1,4,C_PLAT);rect_log(x+7,y+18,1,4,C_PLAT);
 }else{
  rect_log(x,y+18,CELL_W,4,C_PLAT);
#ifndef SG6
  rect_log(x,y+18,CELL_W,1,C_LAD);
#endif
 }
}
static void draw_player(void){int x=player_x*CELL_W,y=floor_top(player_y);
 rect_log(x+3,y+2,2,3,C_PLAYER);rect_log(x+2,y+5,4,7,C_PLAYER);
 rect_log(x+2,y+12,2,6,C_PLAYER);rect_log(x+5,y+12,2,6,C_PLAYER);
 rect_log(x+6,y+8,2,2,C_ACC);}
static void draw_mon(int i){int x=mon_x[i]*CELL_W,y=floor_top(mon_y[i]);
 unsigned char c=mon_trap[i]>0?C_LAD:C_MON;
 if(mon_trap[i]>0)y+=8; /* afundado no buraco */
 rect_log(x+1,y+6,6,8,c);rect_log(x+2,y+3,4,3,c);
 rect_log(x+1,y+14,2,4,c);rect_log(x+5,y+14,2,4,c);
#ifndef SG6
 rect_log(x+3,y+7,1,2,C_BG2);rect_log(x+5,y+7,1,2,C_BG2);
#endif
 /* forca: riscos acima */
 {int k;for(k=0;k<mon_str[i];k++)rect_log(x+1+k*3,y,2,2,C_ACC);}
}
static void draw_field(void){int cx,f,i;clear_screen();header_cache=-30000;msg_cache=-1;sync_score();draw_header();
 for(f=0;f<FLOORS;f++)for(cx=0;cx<COLS;cx++)draw_cell(cx,f);
 for(i=0;i<NMON;i++)if(mon_on[i])draw_mon(i);
 draw_player();draw_msg();}
static void draw_scene(void){
#ifdef SG6
 rect_el(0,2,64,3,C_PLAT);rect_el(0,8,64,3,C_PLAT);rect_el(16,3,3,5,C_LAD);rect_el(40,6,6,2,C_MON);rect_el(8,5,4,3,C_PLAYER);
#else
 rect(0,20,128,5,C_PLAT);rect(0,44,128,5,C_PLAT);rect(30,25,3,19,C_LAD);rect(38,25,3,19,C_LAD);rect(80,28,16,16,C_MON);rect(84,22,8,6,C_MON);rect(14,28,10,16,C_PLAYER);
#endif
}
static void draw_title(void){static const char*const ls[6]={"PANIC HR","ZX81","CAVE E PRENDA","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[24];clear_screen();draw_scene();panel_lines(ls,6,4);buf[0]=0;pair(buf,"NIVEL ",skill_mode);if(hi_score>0)pair(buf," REC ",(int)hi_score);panel_line(10,buf,C_ACC);}
static void draw_help(void){static const char*const ls[12]={"AJUDA","PLATAFORMAS E ESCADAS","K S A L OU SETAS","FOGO CAVA BURACO","MONSTRO CAI E PRENDE","FOGO FECHA E DERRUBA","FORTE CAI MAIS ANDARES","ALINHE BURACOS","SE SAIR FICA FORTE","OXIGENIO ACABA","LIMPE 3 TELAS","T TITULO"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[28];clear_screen();draw_scene();panel_line(4,end_reason==2?"PANICO VENCIDO!":"FIM DO PANICO",C_ACC);panel_line(5,end_reason==2?"MONSTROS DERROTADOS":"OS MONSTROS VENCERAM",C_TXT);buf[0]=0;pair(buf,"MORTOS ",ghosts_eaten);pair(buf," MORTES ",deaths);panel_line(6,buf,C_TXT);buf[0]=0;pair(buf,"TELA ",round_no);pair(buf," BURACOS ",boosts);panel_line(7,buf,C_TXT);buf[0]=0;pair(buf,"TOTAL ",(int)score);panel_line(8,buf,C_ACC);panel_line(10,"M TITULO",C_TXT);}
static void reset_actors(void){
 int i;
 player_x=2;player_y=4;
 for(i=0;i<FLOORS;i++)holes[i]=0;
 mon_x[0]=12;mon_y[0]=3;mon_str[0]=1;
 mon_x[1]=4;mon_y[1]=2;mon_str[1]=1+(round_no>1?1:0);
 mon_x[2]=13;mon_y[2]=1;mon_str[2]=round_no>2?3:2;
 for(i=0;i<NMON;i++){mon_on[i]=1;mon_trap[i]=0;mon_timer[i]=0;}
 dots_left=NMON;dots_eaten=0;air_left=2700;move_timer=0;mon_tick=0;air_tick=0;frightened=0;
 prev_input=MOVE_FIRE;prev_fire_key=1;}
static void setup_round(void){reset_actors();msg_id=0;sync_score();}
static void setup_game(void){games++;score=0;round_no=1;lives=3;ghosts_eaten=0;deaths=0;boosts=0;end_reason=0;game_state=2;setup_round();draw_field();set_msg(1);sfx_flag();}
static void game_over(int won){end_reason=won?2:1;game_state=5;sync_score();set_msg(won?9:6);draw_game_over();sfx_fanfare();}
static void lose_life(int why){lives--;deaths++;sync_score();sfx_boom();if(lives<=0){game_over(0);return;}
 set_msg(why);reset_actors();header_cache=-30000;draw_field();set_msg(why);}
static void drop_monster(int i){
 /* fecha o buraco: monstro cai andares seguidos
  * enquanto houver buraco alinhado abaixo */
 int falls=1;int f=mon_y[i];
 while(f+falls<FLOORS-1&&has_hole(f+falls,mon_x[i]))falls++;
 draw_cell(mon_x[i],mon_y[i]);
 mon_trap[i]=0;
 if(falls>=mon_str[i]||f+falls>=FLOORS-1&&falls>=mon_str[i]){
  mon_on[i]=0;dots_left--;dots_eaten++;ghosts_eaten++;
  score+=100*mon_str[i];set_msg(5);sfx_ok();
  header_cache=-30000;draw_header();
  if(dots_left<=0){
   score+=500;sfx_fanfare();
   if(round_no>=3){game_over(1);return;}
   round_no++;setup_round();draw_field();set_msg(1);return;
  }
 }else{
  mon_y[i]=f+falls;if(mon_y[i]>FLOORS-1)mon_y[i]=FLOORS-1;
  if(mon_str[i]<3)mon_str[i]++;
  set_msg(8);draw_mon(i);
 }
}
static void dig_or_fill(void){
 int f=player_y,cx=player_x;int i;
 if(f>=FLOORS-1){set_msg(7);return;}
 if(!has_hole(f,cx)){
  holes[f]|=(1<<cx);boosts++;set_msg(2);sfx_ok();
  draw_cell(cx,f);draw_player();
 }else{
  holes[f]&=~(1<<cx);set_msg(0);sfx_flag();
  draw_cell(cx,f);draw_player();
  for(i=0;i<NMON;i++)
   if(mon_on[i]&&mon_trap[i]>0&&mon_y[i]==f&&mon_x[i]==cx){
    drop_monster(i);return;
   }
 }
}
static void play_frame(int input){
 int dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);int fire_edge=0;int i,nx,ny;
 if(!control_joystick_mode){dirs=0;if(held_a||held_o)dirs|=MOVE_LEFT;if(held_l||held_p)dirs|=MOVE_RIGHT;if(held_k)dirs|=MOVE_UP;if(held_s)dirs|=MOVE_DOWN;if(ev_char=='M'||ev_char=='\\'||ev_char=='[')fire_edge=1;if(input_fire_key&&!prev_fire_key)fire_edge=1;prev_fire_key=input_fire_key;}
 else if((input&MOVE_FIRE)&&!(prev_input&MOVE_FIRE))fire_edge=1;
 prev_input=dirs|(input&MOVE_FIRE);
 if(fire_edge)dig_or_fill();
 if(game_state!=2)return;
 /* oxigenio */
 air_tick++;
 if(air_tick>=3){air_tick=0;air_left--;draw_header();
  if(air_left<=0){lose_life(6);return;}}
 /* movimento do jogador */
 if(move_timer>0)move_timer--;
 if(dirs&&move_timer==0){
  nx=player_x;ny=player_y;
  if(dirs&MOVE_LEFT)nx--;else if(dirs&MOVE_RIGHT)nx++;
  else if(dirs&MOVE_UP){if(is_ladder(player_y-1,player_x))ny--;}
  else if(dirs&MOVE_DOWN){if(is_ladder(player_y,player_x))ny++;}
  move_timer=5;
  if(nx<0)nx=0;if(nx>=COLS)nx=COLS-1;
  if(nx!=player_x||ny!=player_y){
   draw_cell(player_x,player_y);
   player_x=nx;player_y=ny;dist_no++;
   /* caiu em buraco do proprio piso */
   if(has_hole(player_y,player_x)&&player_y<FLOORS-1){
    player_y++;sfx_bad();
   }
   draw_player();
  }
 }
 /* monstros */
 mon_tick++;
 if(mon_tick>=16-skill_mode*3){
  mon_tick=0;
  for(i=0;i<NMON;i++){
   if(!mon_on[i])continue;
   if(mon_trap[i]>0){
    mon_trap[i]--;
    if(mon_trap[i]==0){
     if(mon_str[i]<3)mon_str[i]++;
     set_msg(8);draw_cell(mon_x[i],mon_y[i]);draw_mon(i);
    }
    continue;
   }
   nx=mon_x[i];ny=mon_y[i];
   if(mon_y[i]!=player_y&&is_ladder(mon_y[i]<player_y?mon_y[i]:mon_y[i]-1,mon_x[i])&&(rng()&3)!=0){
    ny=mon_y[i]+(player_y>mon_y[i]?1:-1);
   }else if(mon_x[i]<player_x)nx++;
   else if(mon_x[i]>player_x)nx--;
   else if(mon_y[i]!=player_y){
    /* procura a escada mais perto */
    int gap=mon_y[i]<player_y?mon_y[i]:mon_y[i]-1;
    int d0=ladder_x[gap][0]-mon_x[i];if(d0<0)d0=-d0;
    int d1=ladder_x[gap][1]-mon_x[i];if(d1<0)d1=-d1;
    nx=mon_x[i]+((d0<=d1?ladder_x[gap][0]:ladder_x[gap][1])>mon_x[i]?1:-1);
   }
   draw_cell(mon_x[i],mon_y[i]);
   mon_x[i]=nx;mon_y[i]=ny;
   if(has_hole(mon_y[i],mon_x[i])){
    mon_trap[i]=40;frightened++;set_msg(3);sfx_flag();
   }
   draw_mon(i);
   if(mon_trap[i]==0&&mon_x[i]==player_x&&mon_y[i]==player_y){lose_life(4);return;}
  }
  draw_player();
 }
 for(i=0;i<NMON;i++)
  if(mon_on[i]&&mon_trap[i]==0&&mon_x[i]==player_x&&mon_y[i]==player_y){lose_life(4);return;}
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
    round_no = 1;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    lives = 3;
    dots_left = 0;
    air_left = 0;
    setup_round();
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
                round_no = skill_mode;
                setup_round();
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
