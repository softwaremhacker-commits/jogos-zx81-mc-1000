/*
 * CLIMBER ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era BioShock,
 * mas nao ha edicao ZX81 confirmada: e jogo
 * de 2007 (Windows, Xbox 360, PlayStation 3,
 * Mac OS X, iOS). Substituto: Climber, da
 * Unicorn, confirmado para o ZX81 em resenha
 * da Sinclair Programs: versao de Kong em
 * que o jogador sobe de nivel em nivel numa
 * tela, pulando os monstros e pegando pontos,
 * ate alcancar o ponto certo no nivel de
 * cima para passar a tela seguinte. Ainda
 * nao convertido neste conjunto (e a pasta
 * blitz ja existia na sequencia 69). Recriacao
 * original das regras publicas, sem ROM,
 * codigo ou arte copiados: 5 andares com
 * escadas, monstros patrulhando, moedas,
 * pulo, porta no topo, 3 vidas e 3 telas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 69, conjunto ZX 81 - MC 1000. Modo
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






/* ---------------- o jogo: Climber ----------------
 * Cinco andares ligados por escadas alternadas.
 * Suba de andar em andar, pule os monstros que
 * patrulham os andares do meio, pegue as moedas
 * para pontos e chegue a porta no andar de cima
 * para passar a tela seguinte (monstros mais
 * rapidos). Completar a tela 3 vence. Encostar
 * num monstro sem estar no alto do pulo custa
 * 1 de 3 vidas e volta ao terreo. Pular por
 * cima de um monstro vale bonus. */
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
int seq[16];
int seq_len, seq_pos, phase, show_pos;
int lit_pad, pending, base_score;
int jump_timer, climb_timer, climb_target, screens_done;
static int prev_dirs, prev_fire, header_cache, msg_cache;
static int timer_no, move_tick, invuln, jump_scored;
static int monster_x[3], monster_dir[3];
static int old_px, old_py, old_jump, old_mx[3];
static unsigned char coin_taken[13];
int prev_fire_key;
static unsigned int rng_state;
static const int ladder_x[4] = {104, 16, 104, 16};
static const int monster_level[3] = {1, 2, 3};
static const int coin_x[13] =
    {32, 64, 96, 32, 64, 96, 32, 64, 96, 32, 64, 96, 64};
static const int coin_level[13] =
    {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4};
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static void sync_score(void){if(score>hi_score)hi_score=score;level_no=round_no;dots_left=13-dots_eaten;air_left=invuln;phase=jump_timer;seq_len=round_no;seq_pos=player_y;*(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void draw_header(void){char buf[48];int code=(int)score+lives*31+round_no*101+dots_eaten*13+ghosts_eaten*7+boosts*3+dist_no;if(code==header_cache)return;header_cache=code;buf[0]=0;
#ifdef SG6
 pair(buf,"P",(int)score);pair(buf," T",round_no);pair(buf,"/3 V",lives);text_at(0,buf,C_TXT);
#else
 pair(buf,"PTS ",(int)score);pair(buf," TELA ",round_no);pair(buf,"/3 VIDAS ",lives);small_text_at(2,buf,C_TXT);buf[0]=0;pair(buf,"MOEDAS ",dots_eaten);pair(buf,"/13 PULOS ",boosts);pair(buf," SUBIDAS ",dist_no);small_text_at(11,buf,C_ACC);
#endif
}
static void draw_msg(void){const char*s;if(msg_id==msg_cache)return;msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="SUBA ATE A PORTA!";else if(msg_id==2)s="MOEDA +50";else if(msg_id==3)s="PULOU O MONSTRO!";else if(msg_id==4)s="AI! -1 VIDA";else if(msg_id==5)s="TELA COMPLETA!";else if(msg_id==6)s="VOCE VENCEU!";else if(msg_id==7)s="FIM DO CLIMBER";else s="ESCADAS E PULOS";
#else
 if(msg_id==1)s="SUBA ATE A PORTA DO TOPO!";else if(msg_id==2)s="MOEDA! +50 PONTOS";else if(msg_id==3)s="PULOU O MONSTRO! +25";else if(msg_id==4)s="ENCOSTOU! MENOS UMA VIDA";else if(msg_id==5)s="TELA COMPLETA! MAIS RAPIDO";else if(msg_id==6)s="TOPO DA TELA 3: VENCEU!";else if(msg_id==7)s="FIM DO CLIMBER";else s="ESCADAS, MOEDAS E PULOS";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(183,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
/* coordenadas: x logico 0..127; andar 0 terreo..4 topo */
#ifdef SG6
static int floor_y(int level){return 40-level*7;}
static int scr_x(int x){return x/2;}
#else
static int floor_y(int level){return 176-level*32;}
static int scr_x(int x){return x;}
#endif
static int jump_h(void){
 int t;
 if(jump_timer<=0)return 0;
 t=14-jump_timer;
 if(t<7)return t*2;
 return (14-t)*2;
}
static void draw_ladder(int level){
 /* escada do andar level para level+1 */
 int x=scr_x(ladder_x[level]);
 int ytop=floor_y(level+1);
 int ybot=floor_y(level);
 int y;
#ifdef SG6
 rect_el(x,ytop,1,ybot-ytop,C_TXT);
 rect_el(x+3,ytop,1,ybot-ytop,C_TXT);
 for(y=ytop+2;y<ybot;y+=3)rect_el(x,y,4,1,C_TXT);
#else
 rect(x,ytop,2,ybot-ytop,C_TXT);
 rect(x+6,ytop,2,ybot-ytop,C_TXT);
 for(y=ytop+4;y<ybot;y+=7)rect(x,y,8,2,C_TXT);
#endif
}
static void draw_coin(int i){
 int x,y;
 if(coin_taken[i])return;
 x=scr_x(coin_x[i]);
 y=floor_y(coin_level[i]);
#ifdef SG6
 rect_el(x,y-3,2,2,C_TXT);
#else
 rect(x,y-7,5,5,C_TXT);
 rect(x+1,y-6,3,3,C_BG);
#endif
}
static void draw_door(void){
 int x=scr_x(108);
 int y=floor_y(4);
#ifdef SG6
 rect_el(x,y-6,6,6,C_ACC);
 rect_el(x+2,y-4,2,4,C_BG);
#else
 rect(x,y-20,14,20,C_ACC);
 rect(x+3,y-17,8,17,C_BG);
 rect(x+9,y-10,2,2,C_TXT);
#endif
}
static void draw_static(void){
 int i,level;
 for(level=0;level<5;level++){
#ifdef SG6
  rect_el(0,floor_y(level),64,1,C_GHOST);
#else
  rect(0,floor_y(level),128,3,C_GHOST);
#endif
 }
 for(i=0;i<4;i++)draw_ladder(i);
 for(i=0;i<13;i++)draw_coin(i);
 draw_door();
}
static void sprite(int x,int level,int h,int erase,int monster){
 int sx=scr_x(x);
 int fy=floor_y(level);
#ifdef SG6
 int hh=h/4;
 int y=fy-5-hh;
 if(erase){rect_el(sx,y,4,5,C_BG);return;}
 if(monster){
  rect_el(sx,y+1,4,4,C_TXT);
  rect_el(sx,y,1,1,C_TXT);rect_el(sx+3,y,1,1,C_TXT);
  rect_el(sx+1,y+2,1,1,C_BG);rect_el(sx+2,y+2,1,1,C_BG);
 }else{
  rect_el(sx+1,y,2,2,C_TXT);
  rect_el(sx,y+2,4,2,C_ACC);
  rect_el(sx,y+4,1,1,C_ACC);rect_el(sx+3,y+4,1,1,C_ACC);
 }
#else
 int y=fy-12-h;
 if(erase){rect(sx,y,9,12,C_BG);return;}
 if(monster){
  rect(sx,y+3,9,9,C_TXT);
  rect(sx,y,2,3,C_ACC);rect(sx+7,y,2,3,C_ACC);
  rect(sx+2,y+6,2,2,C_BG);rect(sx+5,y+6,2,2,C_BG);
  rect(sx+2,y+10,5,1,C_BG);
 }else{
  rect(sx+2,y,5,4,C_TXT);
  rect(sx+1,y+4,7,5,C_ACC);
  rect(sx,y+5,1,4,C_TXT);rect(sx+8,y+5,1,4,C_TXT);
  rect(sx+1,y+9,2,3,C_TXT);rect(sx+6,y+9,2,3,C_TXT);
 }
#endif
}
static int iabs(int v){return v<0?-v:v;}
static void erase_actor(int x,int level,int h){
 int i;
 sprite(x,level,h,1,0);
 /* repoe so o que o sprite podia cobrir */
#ifdef SG6
 rect_el(scr_x(x),floor_y(level),4,1,C_GHOST);
 if(level<4)rect_el(scr_x(x),floor_y(level+1),4,1,C_GHOST);
#else
 rect(x,floor_y(level),9,3,C_GHOST);
#endif
 for(i=0;i<4;i++)
  if((level==i||level==i+1)&&iabs(x-ladder_x[i])<12)
   draw_ladder(i);
 for(i=0;i<13;i++)
  if(coin_level[i]==level&&iabs(x-coin_x[i])<12)
   draw_coin(i);
 if(level==4&&x>92)draw_door();
}
static void draw_actors(void){
 int i;
 for(i=0;i<3;i++){sprite(monster_x[i],monster_level[i],0,0,1);old_mx[i]=monster_x[i];}
 sprite(player_x,player_y,jump_h(),0,0);
 old_px=player_x;old_py=player_y;old_jump=jump_h();
}
static void draw_field(void){clear_screen();header_cache=-30000;msg_cache=-1;sync_score();draw_header();draw_static();draw_actors();draw_msg();}
static void draw_scene(void){
 int level,i;
#ifdef SG6
 for(level=0;level<3;level++)rect_el(8,12-level*4,48,1,C_GHOST);
 rect_el(14,8,4,4,C_ACC);rect_el(42,5,4,3,C_TXT);
 rect_el(50,0,6,4,C_ACC);rect_el(30,10,2,2,C_TXT);
 for(i=0;i<8;i++)rect_el(48,4+i,1,1,C_TXT);
#else
 for(level=0;level<3;level++)rect(16,54-level*16,96,3,C_GHOST);
 rect(28,46,7,5,C_ACC);rect(30,42,5,4,C_TXT);
 rect(28,51,2,3,C_TXT);rect(33,51,2,3,C_TXT);
 rect(84,29,9,9,C_TXT);rect(84,26,2,3,C_ACC);rect(91,26,2,3,C_ACC);
 rect(96,8,14,14,C_ACC);rect(99,11,8,11,C_BG);
 rect(60,32,5,5,C_TXT);rect(61,33,3,3,C_BG);
 for(i=0;i<28;i+=7)rect(100,26+i,8,2,C_TXT);
 rect(100,26,2,28,C_TXT);rect(106,26,2,28,C_TXT);
#endif
}
static void draw_title(void){static const char*const ls[6]={"CLIMBER","ZX81","SUBA OS ANDARES","A NIVEL H AJUDA","M COMECA","FOGO JOYSTICK"};char buf[36];clear_screen();draw_scene();panel_lines(ls,6,4);buf[0]=0;pair(buf,"NIVEL ",skill_mode);if(hi_score>0)pair(buf," REC ",(int)hi_score);panel_line(10,buf,C_ACC);}
static void draw_help(void){static const char*const ls[12]={"AJUDA","5 ANDARES ESCADAS","SUBA ATE A PORTA","MOEDAS +50","PULE OS MONSTROS","POR CIMA +25","ENCOSTAR -1 VIDA","3 VIDAS 3 TELAS","K SOBE S DESCE","A ESQ L DIR","M PULA","T TITULO"};clear_screen();panel_lines(ls,12,0);}
static void draw_game_over(void){char buf[36];clear_screen();draw_scene();panel_line(4,end_reason==2?"VOCE VENCEU!":"FIM DO CLIMBER",C_ACC);panel_line(5,end_reason==2?"CHEGOU AO TOPO":"SEM VIDAS",C_TXT);buf[0]=0;pair(buf,"TELAS ",screens_done);pair(buf," MOEDAS ",ghosts_eaten);panel_line(6,buf,C_TXT);buf[0]=0;pair(buf,"PULOS ",boosts);pair(buf," QUEDAS ",deaths);panel_line(7,buf,C_TXT);buf[0]=0;pair(buf,"TOTAL ",(int)score);panel_line(8,buf,C_ACC);panel_line(10,"M TITULO",C_TXT);}
static void tone(int period,int frames){ay_tone(0,period,10);timer_no=frames;}
static void setup_screen(void){
 int i;
 player_x=8;player_y=0;jump_timer=0;climb_timer=0;
 dots_eaten=0;invuln=45;move_tick=0;
 for(i=0;i<13;i++)coin_taken[i]=0;
 monster_x[0]=64;monster_x[1]=40;monster_x[2]=80;
 monster_dir[0]=1;monster_dir[1]=-1;monster_dir[2]=1;
 if(skill_mode>=2){monster_x[0]=48;monster_x[2]=64;}
 prev_dirs=0;prev_fire=1;prev_fire_key=1;
}
static void setup_game(void){games++;rng_state+=(unsigned int)frame_no*97U+13U;score=0;base_score=0;lives=3;round_no=skill_mode;ghosts_eaten=0;deaths=0;boosts=0;frightened=0;chain=0;dist_no=0;screens_done=0;end_reason=0;msg_id=1;game_state=2;setup_screen();draw_field();sfx_flag();}
static void game_over(int won){end_reason=won?2:1;game_state=5;sync_score();set_msg(won?6:7);draw_game_over();sfx_fanfare();}
static void hurt(void){
 frightened++;deaths++;lives--;sync_score();
 header_cache=-30000;draw_header();
 sfx_boom();
 if(lives<=0){game_over(0);return;}
 set_msg(4);
 erase_actor(player_x,player_y,jump_h());
 player_x=8;player_y=0;jump_timer=0;climb_timer=0;invuln=90;
 draw_actors();
}
static void play_frame(int input){
 int dirs,fire_edge=0,i,interval;
 if(!control_joystick_mode){
  dirs=0;
  if(held_a||held_o)dirs|=MOVE_LEFT;
  if(held_l||held_p)dirs|=MOVE_RIGHT;
  if(held_k)dirs|=MOVE_UP;
  if(held_s)dirs|=MOVE_DOWN;
  if(input_fire_key&&!prev_fire_key)fire_edge=1;
  prev_fire_key=input_fire_key;
 }else{
  dirs=input&(MOVE_UP|MOVE_DOWN|MOVE_LEFT|MOVE_RIGHT);
  if((input&MOVE_FIRE)&&!(prev_fire))fire_edge=1;
  prev_fire=(input&MOVE_FIRE)!=0;
 }
 prev_dirs=dirs;
 if(timer_no>0){timer_no--;if(timer_no==0)ay_tone(0,0,0);}
 if(invuln>0)invuln--;
 if(climb_timer>0){
  climb_timer--;
  if(climb_timer==0){
   player_y=climb_target;dist_no++;invuln=30;tone(170,3);
   set_msg(1);
  }
 }else{
  if(fire_edge&&jump_timer==0){
   jump_timer=14;jump_scored=0;boosts++;tone(120,3);
  }
  if(dirs&MOVE_LEFT){player_x-=2;want_dir=-1;}
  if(dirs&MOVE_RIGHT){player_x+=2;want_dir=1;}
  if(player_x<2)player_x=2;
  if(player_x>116)player_x=116;
  if(jump_timer==0&&(dirs&MOVE_UP)&&player_y<4
     &&iabs(player_x-ladder_x[player_y])<=4){
   player_x=ladder_x[player_y];
   climb_target=player_y+1;climb_timer=10;
  }else if(jump_timer==0&&(dirs&MOVE_DOWN)&&player_y>0
     &&iabs(player_x-ladder_x[player_y-1])<=4){
   player_x=ladder_x[player_y-1];
   climb_target=player_y-1;climb_timer=10;
  }
 }
 if(jump_timer>0)jump_timer--;
 /* monstros patrulham */
 interval=5-skill_mode-(round_no-1);
 if(interval<1)interval=1;
 move_tick++;
 if(move_tick>=interval){
  move_tick=0;
  for(i=0;i<3;i++){
   monster_x[i]+=monster_dir[i]*2;
   if(monster_x[i]<24){monster_x[i]=24;monster_dir[i]=1;}
   if(monster_x[i]>96){monster_x[i]=96;monster_dir[i]=-1;}
  }
 }
 /* moedas */
 for(i=0;i<13;i++){
  if(!coin_taken[i]&&coin_level[i]==player_y
     &&iabs(player_x-coin_x[i])<=5){
   coin_taken[i]=1;dots_eaten++;ghosts_eaten++;
   score+=50;set_msg(2);tone(90,3);
  }
 }
 /* monstros: pular por cima ou encostar */
 for(i=0;i<3;i++){
  if(monster_level[i]==player_y
     &&iabs(player_x-monster_x[i])<=5){
   if(jump_h()>=8){
    if(!jump_scored){
     jump_scored=1;chain++;score+=25;set_msg(3);tone(80,3);
    }
   }else if(invuln<=0&&climb_timer==0){
    draw_actors();
    hurt();
    sync_score();
    return;
   }
  }
 }
 /* porta do topo */
 if(player_y==4&&player_x>=104){
  score+=200;screens_done++;
  if(round_no>=3){draw_actors();game_over(1);return;}
  round_no++;set_msg(5);sfx_fanfare();
  setup_screen();draw_field();set_msg(1);
  sync_score();
  return;
 }
 /* apaga e redesenha junto, sem piscar */
 if(old_px!=player_x||old_py!=player_y||old_jump!=jump_h())
  erase_actor(old_px,old_py,old_jump);
 for(i=0;i<3;i++)
  if(old_mx[i]!=monster_x[i])
   erase_actor(old_mx[i],monster_level[i],0);
 draw_actors();
 draw_header();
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
    round_no = skill_mode;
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
                round_no = skill_mode;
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
