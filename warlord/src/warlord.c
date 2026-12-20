/*
 * WARLORD ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Sekiro:
 * Shadows Die Twice, mas nao ha edicao ZX81
 * confirmada: e jogo de 2019 (PlayStation 4,
 * Xbox One e PC). Substituto tematico: Warlord,
 * da MC Lothlorien (1982), confirmado para o
 * ZX81: no Japao de 1201, inicio do periodo
 * Kamakura, o jogador governa uma aldeia
 * costeira e a cada ano decide treinar tropas,
 * contratar samurais e mercenarios, construir
 * navios mercantes, ajustar os camponeses nos
 * campos, importar/exportar comida para
 * alimentar o povo e encher o tesouro, atacar
 * piratas ou invadir vizinhos; senhores rivais
 * podem desafiar (pagar tributo ou lutar) e os
 * proprios samurais podem se voltar contra um
 * lider fraco. Termina ao subjugar os rivais,
 * apos 30 anos de reinado ou com a morte do
 * senhor. Tres niveis de dificuldade. A versao
 * ZX81 nao mostra mapa nem animacoes.
 * Recriacao original das regras publicas, sem
 * ROM, codigo ou arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 70, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria, matriz AY reg7
 * reescrito, desenho incremental, Q=baixo do
 * joystick 1, quem comeca escolhe teclado/
 * joystick. CG6 $98, RG6 -DMONO $9E, SG6
 * -DSG6 $60 (A/S global, placar em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de comparacoes booleanas.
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
/* CG6: terra verde, texto/castelo amarelos,
 * telhados vermelhos, mar azul */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   2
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
    ld      (hl), 0x00  /* fundo verde CG6 */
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






/* ---------------- o jogo: Warlord ----------------
 * Japao, 1201. Governe a aldeia por ate 30
 * anos: a cada ano escolha acoes no menu
 * (treinar, samurais, navios, camponeses,
 * importar/exportar, piratas, invadir) e
 * encerre o ano para colheita, consumo,
 * impostos, eventos e desafios. Subjugue os
 * 4 senhores rivais ou sobreviva 30 anos;
 * moral zerada ou povo dizimado e a morte. */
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
int jump_timer, climb_timer, screens_done;
int year_no, pop_no, food_no, gold_no;
int troops_no, samurai_no, ships_no, farm_pct;
int morale_no, rivals_left, cursor_no, step_no;
int phase_no, battles_no, pirate_wins;
static int prev_dirs, header_cache, msg_cache;
static int timer_no, menu_top, scene_cache;
static int after_report, pending_challenge;
static char rep[7][24];
int prev_fire_key;
static unsigned int rng_state;
static int rnd(int n){rng_state=rng_state*25173U+13849U;return (int)((rng_state>>8)%(unsigned int)n);}
static int power_no(void){return troops_no+samurai_no*10;}
static void sync_score(void){
 score=(unsigned int)(gold_no+food_no/2+pop_no+troops_no*2
  +samurai_no*25+ships_no*40+screens_done*500+dist_no*50
  +morale_no*2);
 if(score>hi_score)hi_score=score;
 round_no=year_no;level_no=skill_mode;lives=morale_no;
 player_x=cursor_no;player_y=phase_no;phase=phase_no;
 dots_left=rivals_left;air_left=food_no;
 dots_eaten=pirate_wins;ghosts_eaten=screens_done;
 boosts=battles_no;frightened=deaths;chain=step_no;
 seq_len=dist_no;seq_pos=cursor_no;
 *(volatile unsigned char*)0x0123=(unsigned char)(score&0xFF);
 *(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);
}
static void pair(char*buf,const char*label,int v){char num[10];scat(buf,label);if(v<0){scat(buf,"-");num_to_str(num,-v);}else num_to_str(num,v);scat(buf,num);}
static void draw_header(void){
 char buf[48];
 int code=year_no+pop_no*3+food_no*5+gold_no*7+troops_no*11
  +samurai_no*13+ships_no*17+farm_pct*19+morale_no*23
  +rivals_left*29+step_no*31+(int)score;
 if(code==header_cache)return;
 header_cache=code;
#ifdef SG6
 buf[0]=0;pair(buf,"ANO ",year_no);pair(buf," P",(int)score);
 text_at(0,buf,C_TXT);
 buf[0]=0;pair(buf,"POP",pop_no);pair(buf," TRO",troops_no);
 text_at(4,buf,C_TXT);
 buf[0]=0;pair(buf,"COM",food_no);pair(buf," OUR",gold_no);
 text_at(8,buf,C_ACC);
 buf[0]=0;pair(buf,"SAM",samurai_no);pair(buf," NAV",ships_no);
 pair(buf," RIV",rivals_left);
 text_at(12,buf,C_TXT);
 buf[0]=0;pair(buf,"MOR",morale_no);pair(buf," CAM",farm_pct);
 pair(buf," X",step_no);
 text_at(16,buf,C_ACC);
#else
 buf[0]=0;pair(buf,"ANO ",year_no);pair(buf," NIVEL ",skill_mode);
 pair(buf," PTS ",(int)score);
 small_text_at(2,buf,C_TXT);
 buf[0]=0;pair(buf,"POP ",pop_no);pair(buf," COMIDA ",food_no);
 pair(buf," OURO ",gold_no);
 small_text_at(11,buf,C_TXT);
 buf[0]=0;pair(buf,"TROPAS ",troops_no);
 pair(buf," SAMURAI ",samurai_no);pair(buf," NAVIOS ",ships_no);
 small_text_at(20,buf,C_ACC);
 buf[0]=0;pair(buf,"CAMPO ",farm_pct);pair(buf," MORAL ",morale_no);
 pair(buf," RIV ",rivals_left);pair(buf," PASSO ",step_no);
 small_text_at(29,buf,C_ACC);
#endif
}
static void draw_msg(void){
 const char*s;
 if(msg_id==msg_cache)return;
 msg_cache=msg_id;
#ifdef SG6
 if(msg_id==1)s="GOVERNE BEM!";else if(msg_id==2)s="SEM RECURSOS!";
 else if(msg_id==3)s="TROPAS PRONTAS";else if(msg_id==4)s="SAMURAI CONTRATADO";
 else if(msg_id==5)s="NAVIO PRONTO";else if(msg_id==6)s="CAMPONESES OK";
 else if(msg_id==7)s="COMIDA COMPRADA";else if(msg_id==8)s="COMIDA VENDIDA";
 else if(msg_id==9)s="PIRATAS VENCIDOS!";else if(msg_id==10)s="PIRATAS VENCERAM";
 else if(msg_id==11)s="VIZINHO SUBJUGADO!";else if(msg_id==12)s="INVASAO FALHOU";
 else if(msg_id==13)s="FIM DO ANO";else if(msg_id==14)s="DESAFIO RIVAL!";
 else if(msg_id==15)s="TRIBUTO PAGO";else if(msg_id==16)s="DEFESA VENCEU!";
 else if(msg_id==17)s="DEFESA CAIU";else if(msg_id==18)s="SEM RIVAIS!";
 else s="ESCOLHA A ACAO";
#else
 if(msg_id==1)s="GOVERNE BEM SENHOR!";else if(msg_id==2)s="SEM OURO OU COMIDA!";
 else if(msg_id==3)s="TROPAS TREINADAS";else if(msg_id==4)s="SAMURAI CONTRATADO";
 else if(msg_id==5)s="NAVIO MERCANTE PRONTO";else if(msg_id==6)s="CAMPONESES AJUSTADOS";
 else if(msg_id==7)s="COMIDA IMPORTADA";else if(msg_id==8)s="COMIDA EXPORTADA";
 else if(msg_id==9)s="PIRATAS VENCIDOS: SAQUE!";else if(msg_id==10)s="PIRATAS VENCERAM...";
 else if(msg_id==11)s="VIZINHO SUBJUGADO!";else if(msg_id==12)s="INVASAO REPELIDA...";
 else if(msg_id==13)s="FIM DO ANO: O RELATO";else if(msg_id==14)s="UM SENHOR RIVAL DESAFIA!";
 else if(msg_id==15)s="TRIBUTO PAGO, PAZ COMPRADA";else if(msg_id==16)s="SUA DEFESA VENCEU!";
 else if(msg_id==17)s="A DEFESA CAIU: SAQUE";else if(msg_id==18)s="NAO RESTAM RIVAIS!";
 else s="ESCOLHA A ACAO DO ANO";
#endif
#ifdef SG6
 text_at(44,s,C_ACC);
#else
 small_text_at(180,s,C_ACC);
#endif
}
static void set_msg(int id){msg_id=id;draw_msg();}
/* cena: castelo, aldeia, campos, mar e navio */
static void draw_scene_strip(void){
 int code=ships_no*7+samurai_no*3+rivals_left;
 int i;
 if(code==scene_cache)return;
 scene_cache=code;
#ifdef SG6
 rect_el(0,20,64,3,C_BG);
 for(i=0;i<3;i++)rect_el(2+i,22-i,10-i*2,1,C_GHOST);
 rect_el(20,20,8,1,C_ACC);rect_el(21,21,6,2,C_TXT);
 rect_el(30,21,3,2,C_TXT);rect_el(30,20,3,1,C_ACC);
 rect_el(36,21,3,2,C_TXT);rect_el(36,20,3,1,C_ACC);
 for(i=0;i<4;i++)rect_el(42+i*3,22,2,1,C_TXT);
 rect_el(56,20,8,3,C_FOG);
 if(ships_no>0){rect_el(58,21,4,1,C_TXT);rect_el(59,20,1,1,C_ACC);}
#else
 rect(0,40,128,38,C_BG);
 /* sol e montanhas */
 rect(108,42,8,8,C_TXT);
 for(i=0;i<5;i++){
  rect(2+i*2,66-i*4,26-i*4,3,C_GHOST);
 }
 /* castelo de tres andares */
 rect(46,70,26,8,C_TXT);rect(43,66,32,4,C_ACC);
 rect(50,58,18,8,C_TXT);rect(47,54,24,4,C_ACC);
 rect(54,47,10,7,C_TXT);rect(51,43,16,4,C_ACC);
 rect(57,62,4,8,C_BG);rect(57,50,3,4,C_BG);
 /* casas da aldeia */
 rect(28,70,10,7,C_TXT);rect(27,67,12,3,C_ACC);
 rect(78,70,10,7,C_TXT);rect(77,67,12,3,C_ACC);
 /* campos */
 for(i=0;i<5;i++)rect(4+i*10,75,7,2,C_TXT);
 /* mar e navio mercante */
 rect(104,68,24,10,C_GHOST);
 if(ships_no>0){
#ifdef MONO
  rect(110,73,12,3,C_BG);rect(115,65,2,8,C_BG);
  rect(117,65,6,6,C_BG);
#else
  rect(110,73,12,3,C_ACC);rect(115,65,2,8,C_TXT);
  rect(117,65,6,6,C_TXT);
#endif
 }
#endif
}
static void draw_scene(void){
 int i;
#ifdef SG6
 rect_el(0,0,64,12,C_BG);
 for(i=0;i<4;i++)rect_el(2+i,10-i*2,14-i*2,2,C_GHOST);
 rect_el(24,2,16,2,C_ACC);rect_el(26,4,12,3,C_TXT);
 rect_el(27,7,10,2,C_ACC);rect_el(25,9,14,3,C_TXT);
 rect_el(44,8,5,4,C_TXT);rect_el(44,6,5,2,C_ACC);
 rect_el(54,6,10,6,C_FOG);rect_el(56,8,5,2,C_TXT);
 rect_el(57,5,1,3,C_ACC);
#else
 rect(0,0,128,62,C_BG);
 rect(106,4,10,10,C_TXT);
 for(i=0;i<6;i++){
  rect(0+i*2,52-i*6,34-i*5,4,C_GHOST);
  rect(92+i*2,54-i*5,30-i*5,4,C_GHOST);
 }
 rect(46,50,36,12,C_TXT);rect(42,44,44,6,C_ACC);
 rect(51,34,26,10,C_TXT);rect(47,28,34,6,C_ACC);
 rect(56,20,16,8,C_TXT);rect(52,14,24,6,C_ACC);
 rect(61,38,6,12,C_BG);rect(61,22,4,6,C_BG);
 rect(24,50,12,9,C_TXT);rect(22,46,16,4,C_ACC);
 rect(88,50,12,9,C_TXT);rect(86,46,16,4,C_ACC);
 for(i=0;i<6;i++)rect(2+i*12,60,8,2,C_TXT);
#endif
}
#ifdef SG6
#define VIS 5
static const char*const menu_labels[10]={
 "TREINAR","SAMURAI","NAVIO","CAMPO +","CAMPO -",
 "IMPORTAR","EXPORTAR","PIRATAS","VIZINHO","FIM ANO"};
#else
#define VIS 10
static const char*const menu_labels[10]={
 "TREINAR TROPAS","CONTRATAR SAMURAI","CONSTRUIR NAVIO",
 "MAIS CAMPONESES","MENOS CAMPONESES","IMPORTAR COMIDA",
 "EXPORTAR COMIDA","ATACAR PIRATAS","INVADIR VIZINHO",
 "ENCERRAR O ANO"};
#endif
static void draw_menu_row(int vis){
 int item=menu_top+vis;
 const char*mark;
 if(item>9)return;
 mark=(item==cursor_no)?">":" ";
#ifdef SG6
 rect_el(0,24+vis*4,64,3,C_BG);
 mini_text(2,24+vis*4,mark,C_ACC);
 mini_text(8,24+vis*4,menu_labels[item],
           item==cursor_no?C_ACC:C_TXT);
#else
 rect(0,80+vis*9,128,8,C_BG);
 draw_text_xy(8,81+vis*9,mark,C_ACC,1);
 draw_text_xy(16,81+vis*9,menu_labels[item],
              item==cursor_no?C_ACC:C_TXT,1);
#endif
}
static void draw_menu(void){
 int vis;
 if(cursor_no<menu_top)menu_top=cursor_no;
 if(cursor_no>=menu_top+VIS)menu_top=cursor_no-VIS+1;
 for(vis=0;vis<VIS;vis++)draw_menu_row(vis);
}
static void draw_field(void){
 clear_screen();
 header_cache=-30000;msg_cache=-1;scene_cache=-1;
 sync_score();draw_header();draw_scene_strip();
 draw_menu();draw_msg();
}
static void draw_title(void){
 static const char*const ls[6]={"WARLORD","ZX81 1982",
  "JAPAO 1201","A NIVEL H AJUDA","M COMECA",
  "FOGO JOYSTICK"};
 char buf[36];
 clear_screen();draw_scene();panel_lines(ls,6,4);
 buf[0]=0;pair(buf,"NIVEL ",skill_mode);
 if(hi_score>0)pair(buf," REC ",(int)hi_score);
 panel_line(10,buf,C_ACC);
}
static void draw_help(void){
 static const char*const ls[12]={"AJUDA","30 ANOS DE REINO",
  "SUBJUGUE 4 RIVAIS","OU SOBREVIVA","TREINE E CONTRATE",
  "CAMPOS DAO COMIDA","NAVIO DA COMERCIO","PIRATA DA SAQUE",
  "TRIBUTO OU LUTA","MORAL ZERO MATA","K SOBE S DESCE",
  "A/L PASSO M FAZ"};
 clear_screen();panel_lines(ls,12,0);
}
static void draw_game_over(void){
 char buf[36];
 clear_screen();draw_scene();
 panel_line(4,end_reason==2?"RIVAIS SUBJUGADOS":
  end_reason==3?"30 ANOS DE REINO":"O SENHOR MORREU",C_ACC);
 panel_line(5,end_reason==1?"FIM DO WARLORD":"VOCE VENCEU!",C_TXT);
 buf[0]=0;pair(buf,"ANOS ",dist_no);pair(buf," RIVAIS ",screens_done);
 panel_line(6,buf,C_TXT);
 buf[0]=0;pair(buf,"POP ",pop_no);pair(buf," OURO ",gold_no);
 panel_line(7,buf,C_TXT);
 buf[0]=0;pair(buf,"TOTAL ",(int)score);
 panel_line(8,buf,C_ACC);
 panel_line(10,"M TITULO",C_TXT);
}
static void tone(int period,int frames){ay_tone(0,period,10);timer_no=frames;}
static void game_over(int reason){
 end_reason=reason;game_state=5;sync_score();
 draw_game_over();sfx_fanfare();
}
static int check_death(void){
 if(morale_no<=0||pop_no<30){
  deaths++;game_over(1);return 1;
 }
 return 0;
}
static void show_report(void){
 int i;
 clear_screen();
 panel_line(0,"RELATO DO ANO",C_ACC);
 for(i=0;i<7;i++)
  if(rep[i][0])panel_line(1+i,rep[i],(i&1)?C_ACC:C_TXT);
 panel_line(9,"M CONTINUA",C_TXT);
 phase_no=1;sync_score();
}
static void rep_line(int i,const char*label,int v){
 rep[i][0]=0;pair(rep[i],label,v);
}
static void battle(int invade){
 int enemy,loot,loss;
 battles_no++;
 if(invade){
  if(rivals_left<=0){set_msg(18);sfx_bad();return;}
  enemy=90+screens_done*40+skill_mode*20+rnd(20);
 }else
  enemy=40+dist_no*3+skill_mode*10+rnd(20);
 if(power_no()+rnd(20)>=enemy){
  loss=enemy/10;if(loss>troops_no)loss=troops_no;
  troops_no-=loss;
  loot=60+rnd(60);
  gold_no+=loot;
  if(invade){
   rivals_left--;screens_done++;morale_no+=6;
   food_no+=80;set_msg(11);
   if(morale_no>100)morale_no=100;
  }else{
   pirate_wins++;food_no+=30;set_msg(9);
  }
  tone(90,4);
 }else{
  loss=enemy/5;if(loss>troops_no)loss=troops_no;
  troops_no-=loss;
  if(samurai_no>0&&rnd(3)==0)samurai_no--;
  morale_no-=invade?10:6;
  set_msg(invade?12:10);tone(500,5);
 }
 sync_score();draw_header();
 if(invade&&rivals_left<=0){game_over(2);return;}
 check_death();
}
static void end_year(void){
 int weather,harvest,cons,taxes,upkeep,i;
 dist_no++;
 for(i=0;i<7;i++)rep[i][0]=0;
 weather=80+rnd(41);
 harvest=(pop_no*farm_pct/40)*weather/100;
 food_no+=harvest;
 rep_line(0,"COLHEITA ",harvest);
 cons=pop_no+troops_no/2+samurai_no*3;
 food_no-=cons;
 rep_line(1,"CONSUMO ",cons);
 if(food_no<0){
  pop_no-=pop_no/6+5;morale_no-=12;food_no=0;
  scopy(rep[2],"FOME NA ALDEIA!");
 }else{
  morale_no+=2;if(morale_no>100)morale_no=100;
  if(food_no>cons/2)pop_no+=pop_no/20+2;
  rep_line(2,"POPULACAO ",pop_no);
 }
 taxes=pop_no/4+ships_no*12+(80-farm_pct)/2;
 gold_no+=taxes;
 rep_line(3,"IMPOSTOS ",taxes);
 upkeep=samurai_no*5+ships_no*3+troops_no/10;
 gold_no-=upkeep;
 rep_line(4,"GASTOS ",upkeep);
 if(gold_no<0){morale_no-=8;gold_no=0;
  scopy(rep[5],"TESOURO VAZIO!");}
 pending_challenge=0;after_report=0;
 /* eventos marcados do reinado */
 if(dist_no==8||dist_no==16||dist_no==24){
  if(power_no()>=70+dist_no*2)
   scopy(rep[5],"PIRATAS REPELIDOS");
  else{
   gold_no-=60;if(gold_no<0)gold_no=0;
   food_no-=60;if(food_no<0)food_no=0;
   morale_no-=5;scopy(rep[5],"SAQUE PIRATA!");
  }
 }else if(dist_no==11||dist_no==22){
  if(ships_no>1){ships_no--;scopy(rep[5],"TEMPESTADE: NAVIO");}
  else scopy(rep[5],"TEMPESTADE!");
 }else if(morale_no<35&&samurai_no>0){
  if(gold_no>=40){gold_no-=40;
   scopy(rep[5],"SAMURAIS EXIGEM OURO");}
  else{morale_no-=10;
   scopy(rep[5],"SAMURAIS REVOLTADOS");}
 }
 if((dist_no==5||dist_no==12||dist_no==20||dist_no==27)
    &&rivals_left>0){
  pending_challenge=1;after_report=1;
 }
 rep_line(6,"ANO ",year_no);
 year_no++;
 set_msg(13);tone(170,4);
 if(morale_no<=0||pop_no<30){after_report=2;end_reason=1;}
 else if(dist_no>=30){after_report=2;end_reason=3;}
 show_report();
}
static void do_action(void){
 int n=step_no,cost;
 if(cursor_no==0){
  if(gold_no<2*n||food_no<n){set_msg(2);sfx_bad();return;}
  gold_no-=2*n;food_no-=n;troops_no+=n;set_msg(3);tone(128,3);
 }else if(cursor_no==1){
  if(gold_no<30*n){set_msg(2);sfx_bad();return;}
  gold_no-=30*n;samurai_no+=n;morale_no+=2;set_msg(4);tone(128,3);
 }else if(cursor_no==2){
  if(gold_no<80*n){set_msg(2);sfx_bad();return;}
  gold_no-=80*n;ships_no+=n;set_msg(5);tone(128,3);
 }else if(cursor_no==3){
  farm_pct+=n;if(farm_pct>80)farm_pct=80;set_msg(6);tone(170,3);
 }else if(cursor_no==4){
  farm_pct-=n;if(farm_pct<20)farm_pct=20;set_msg(6);tone(170,3);
 }else if(cursor_no==5){
  cost=10*n-ships_no*n;if(cost<5*n)cost=5*n;
  if(gold_no<cost){set_msg(2);sfx_bad();return;}
  gold_no-=cost;food_no+=20*n;set_msg(7);tone(128,3);
 }else if(cursor_no==6){
  if(food_no<20*n){set_msg(2);sfx_bad();return;}
  food_no-=20*n;gold_no+=8*n;set_msg(8);tone(128,3);
 }else if(cursor_no==7){
  battle(0);return;
 }else if(cursor_no==8){
  battle(1);return;
 }else{
  end_year();return;
 }
 if(morale_no>100)morale_no=100;
 sync_score();draw_header();draw_scene_strip();
}
static void draw_challenge(void){
 char buf[36];
 clear_screen();
 panel_line(1,"DESAFIO!",C_ACC);
 panel_line(2,"SENHOR RIVAL",C_TXT);
 panel_line(3,"EXIGE TRIBUTO",C_TXT);
 buf[0]=0;pair(buf,"TRIBUTO ",50+dist_no*5);
 panel_line(4,buf,C_ACC);
 buf[0]=0;pair(buf,"SUA FORCA ",power_no());
 panel_line(5,buf,C_TXT);
 panel_line(7,cursor_no==0?"> LUTAR":"  LUTAR",
            cursor_no==0?C_ACC:C_TXT);
 panel_line(8,cursor_no==1?"> PAGAR":"  PAGAR",
            cursor_no==1?C_ACC:C_TXT);
 panel_line(10,"K/S ESCOLHE M FAZ",C_TXT);
 phase_no=2;sync_score();
}
static void resolve_challenge(void){
 int i,enemy,loss,tribute;
 for(i=0;i<7;i++)rep[i][0]=0;
 if(cursor_no==1){
  tribute=50+dist_no*5;
  if(gold_no<tribute){
   morale_no-=6;gold_no=0;
   scopy(rep[0],"TRIBUTO FALHOU");
  }else{
   gold_no-=tribute;scopy(rep[0],"TRIBUTO PAGO");
  }
  rep_line(1,"OURO ",gold_no);
  set_msg(15);tone(170,4);
 }else{
  battles_no++;
  enemy=60+dist_no*4+skill_mode*10+rnd(20);
  if(power_no()+rnd(20)>=enemy){
   loss=enemy/12;if(loss>troops_no)loss=troops_no;
   troops_no-=loss;gold_no+=50;morale_no+=6;
   scopy(rep[0],"DEFESA VENCEU!");
   set_msg(16);tone(90,4);
  }else{
   loss=enemy/5;if(loss>troops_no)loss=troops_no;
   troops_no-=loss;
   if(samurai_no>0&&rnd(3)==0)samurai_no--;
   gold_no-=70;if(gold_no<0)gold_no=0;
   food_no-=70;if(food_no<0)food_no=0;
   morale_no-=12;
   scopy(rep[0],"A DEFESA CAIU");
   set_msg(17);tone(500,5);
  }
  rep_line(1,"TROPAS ",troops_no);
 }
 if(morale_no>100)morale_no=100;
 rep_line(2,"MORAL ",morale_no);
 pending_challenge=0;after_report=0;
 if(morale_no<=0||pop_no<30){after_report=2;end_reason=1;}
 cursor_no=9;
 show_report();
}
static void setup_game(void){
 games++;rng_state+=(unsigned int)frame_no*97U+13U;
 year_no=1201;dist_no=0;pop_no=200;food_no=600;
 gold_no=200-(skill_mode-1)*40;
 troops_no=50;samurai_no=2;ships_no=1;farm_pct=40;
 morale_no=60;rivals_left=4;screens_done=0;
 cursor_no=0;menu_top=0;step_no=1;phase_no=0;
 battles_no=0;pirate_wins=0;deaths=0;end_reason=0;
 pending_challenge=0;after_report=0;msg_id=1;
 game_state=2;prev_dirs=MOVE_FIRE;prev_fire_key=1;
 draw_field();sfx_flag();
}
static void play_frame(int input){
 int dirs,fire_edge=0,old_cursor;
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
  if((input&MOVE_FIRE)&&!(prev_dirs&MOVE_FIRE))fire_edge=1;
  if(input&MOVE_FIRE)dirs|=MOVE_FIRE;
 }
 if(timer_no>0){timer_no--;if(timer_no==0)ay_tone(0,0,0);}
 if(phase_no==1){
  if(fire_edge){
   if(after_report==2){
    if(end_reason==1)deaths++;
    game_over(end_reason);
   }else if(after_report==1){
    cursor_no=0;set_msg(14);draw_challenge();
   }else{
    phase_no=0;cursor_no=0;menu_top=0;
    msg_id=0;draw_field();
   }
  }
 }else if(phase_no==2){
  old_cursor=cursor_no;
  if((dirs&MOVE_UP)&&!(prev_dirs&MOVE_UP))cursor_no=0;
  if((dirs&MOVE_DOWN)&&!(prev_dirs&MOVE_DOWN))cursor_no=1;
  if(cursor_no!=old_cursor)draw_challenge();
  else if(fire_edge)resolve_challenge();
 }else{
  old_cursor=cursor_no;
  if((dirs&MOVE_UP)&&!(prev_dirs&MOVE_UP)){
   cursor_no--;if(cursor_no<0)cursor_no=9;
  }
  if((dirs&MOVE_DOWN)&&!(prev_dirs&MOVE_DOWN)){
   cursor_no++;if(cursor_no>9)cursor_no=0;
  }
  if((dirs&MOVE_LEFT)&&!(prev_dirs&MOVE_LEFT)){
   if(step_no==10)step_no=5;
   else if(step_no==5)step_no=1;
   sync_score();draw_header();
  }
  if((dirs&MOVE_RIGHT)&&!(prev_dirs&MOVE_RIGHT)){
   if(step_no==1)step_no=5;
   else if(step_no==5)step_no=10;
   sync_score();draw_header();
  }
  if(cursor_no!=old_cursor){
   int old_top=menu_top;
   if(cursor_no<menu_top||cursor_no>=menu_top+VIS)
    draw_menu();
   else{
    draw_menu_row(old_cursor-menu_top);
    draw_menu_row(cursor_no-menu_top);
   }
   (void)old_top;
   tone(220,1);
  }
  if(fire_edge&&game_state==2)do_action();
 }
 prev_dirs=dirs;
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
    round_no = 1201;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    lives = 60;
    dots_left = 4;
    air_left = 0;
    year_no = 1201;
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
