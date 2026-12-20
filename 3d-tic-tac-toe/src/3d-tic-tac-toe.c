/*
 * 3D TIC-TAC-TOE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 54 pedia Double
 * Dragon, mas nenhuma edicao ZX81 dele se confirmou
 * em descricoes publicas: Double Dragon (Technos,
 * 1987) saiu para arcade, Amiga, Amstrad CPC, Atari
 * 2600/7800/ST, C64, DOS, NES, Master System, Game
 * Boy, MSX, Genesis, Lynx, GBA, Xbox 360 e Wii, e a
 * edicao Sinclair e ZX Spectrum 48K (Melbourne
 * House, 1989), sem ZX81 (listas de plataformas e
 * Sinclair Library). Entra 3D TIC-TAC-TOE, classico
 * com edicao ZX81 confirmada e ainda nao convertido
 * (conferido nos slugs do repositorio e nas pastas
 * ja criadas da sequencia 54: admiral-graf-spee,
 * bears-in-the-wood e zombies, sem repetir Renegade,
 * Target Renegade e Final Fight): 3D Tic-Tac-Toe
 * (em BASIC, na Cassette 4 de Michael Orwin, 1982,
 * 8 jogos para ZX81 16K), descrito publicamente
 * como jogado num tabuleiro 4 x 4 x 4, "jogo para o
 * cerebro", muito dificil de vencer o computador
 * (anuncios na Sinclair User, 1982; Centre for
 * Computing History). Recriacao original em C
 * (z88dk, +mc1000) a partir dessas descricoes
 * publicas; nenhuma ROM baixada, nenhum codigo,
 * desenho ou som do original copiado - desenhos,
 * sons e a inteligencia do computador sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 54 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so a celula que
 * muda), quem comeca escolhe teclado/joystick (Q e
 * o baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS < $4000. Sem soma de comparacoes
 * booleanas.
 *
 * Regras: tabuleiro 4x4x4 em 4 camadas; o jogador
 * (X) e o computador (O) marcam casas vagas ate um
 * fazer 4 em linha - reta ou diagonal, dentro da
 * camada ou atravessando camadas - ou o tabuleiro
 * encher (empate). No titulo, S escolhe o nivel do
 * computador (0 facil, 1 normal, 2 dificil) e A
 * alterna quem comeca. Adaptacoes no README.
 */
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
#define C_SHIP    1
#define C_ENEMY   3
#define C_LASER   1
#define C_PLANET  1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_SHIP    0
#define C_ENEMY   0
#define C_LASER   0
#define C_PLANET  0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#define C_BORDER  0
#else
/* CG6: fundo azul, paredes verdes, jogador amarelo */
#define C_BG      2
#define C_SHIP    1
#define C_ENEMY   3
#define C_LASER   1
#define C_PLANET  0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  1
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
    ld      (hl), 0x00  /* SG6: preto */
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

static const unsigned char font[41][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {4,2,1,2,4},
    {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '/') return font[40];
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
        for (r = 0; r < 5; r++) {
#ifdef SG6
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
#else
            /* trechos horizontais do glifo */
            col = 0;
            while (col < 3) {
                if (g[r] & (4 >> col)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (4 >> col)))
                        col++;
                    rect(x + start * scale,
                         y + r * scale,
                         (col - start) * scale,
                         scale, c);
                } else
                    col++;
            }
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
static int input_fire_key;
static unsigned int ev_prev; /* 10 teclas: nao cabe em byte */
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A S Z X na matriz */
    static const unsigned char latch[10] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xF7,
         0xFB, 0xFE};  /* Z linha2, X linha0, col3 */
    static const unsigned char mask[10] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x04,
         0x08, 0x08};
    static const char chars[10] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'S',
         'Z', 'X'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 10; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 10; i++)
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
    if (!control_joystick_mode) {
        /* O P M A espaco 5 8 7 6 (7/6 do original) */
        static const unsigned char latch[9] =
            {0x7F, 0xFE, 0xDF, 0xFD, 0xEF,
             0xDF, 0xFE, 0x7F, 0xBF};
        static const unsigned char mask[9] =
            {0x02, 0x04, 0x02, 0x01, 0x08,
             0x10, 0x20, 0x10, 0x10};
        static const unsigned char move[9] =
            {MOVE_LEFT, MOVE_RIGHT, MOVE_FIRE,
             MOVE_DOWN, MOVE_FIRE, MOVE_LEFT,
             MOVE_RIGHT, MOVE_UP, MOVE_DOWN};
        int i;
        for (i = 0; i < 9; i++)
            if (scan_line(latch[i]) & mask[i]) {
                input |= move[i];
                if (move[i] == MOVE_FIRE)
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

/* ---------------- o jogo ----------------------------------------
 * 3D Tic-Tac-Toe: tabuleiro 4x4x4 desenhado como 4
 * camadas 4x4 (2x2 na tela logica 128x192; SG6
 * amostra /2 em x e /4 em y, placar em letras de
 * bloco). 76 linhas vencedoras de 4 casas (retas e
 * diagonais, dentro e entre camadas), geradas na
 * partida. Desenho incremental: so a casa que muda
 * (cursor, marca, linha vencedora) e redesenhada. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 4 fim */
unsigned int score, hi_score;
int games, frame_no, cpu_level, first_cpu;
int wins, losses, draws, moves, cpu_moves, rejected;
int cursor_idx, cursor_x, cursor_y, cursor_z;
int want_dir, end_reason, last_cpu;
unsigned char board_cells[64];

static unsigned char win_lines[76][4];
static int n_lines;
static int win_line[4];
static int cpu_timer, cursor_on, blink_timer;
static int prev_input, confirm_lock, dir_hold, last_dir;
static unsigned int rng_state;
static char msg_buf[24];

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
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
        v = -v;
    }
    num_to_str(num, v);
    scat(buf, num);
}

static void rect_log(int x, int y, int w, int h,
                     unsigned char c)
{
    if (w <= 0 || h <= 0)
        return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    {
        int ew = (x + w - 1) / 2 - x / 2 + 1;
        int eh = (y + h - 1) / 4 - y / 4 + 1;
        rect_el(x / 2, y / 4, ew, eh, c);
    }
#else
    rect(x, y, w, h, c);
#endif
}

static void init_lines(void)
{
    int dx, dy, dz, x, y, z, k;
    n_lines = 0;
    for (dz = -1; dz <= 1; dz++)
        for (dy = -1; dy <= 1; dy++)
            for (dx = -1; dx <= 1; dx++) {
                if (dz < 0)
                    continue;
                if (dz == 0 && dy < 0)
                    continue;
                if (dz == 0 && dy == 0 && dx <= 0)
                    continue;
                for (z = 0; z < 4; z++)
                    for (y = 0; y < 4; y++)
                        for (x = 0; x < 4; x++) {
                            int ex = x + dx * 3;
                            int ey = y + dy * 3;
                            int ez = z + dz * 3;
                            if (ex < 0 || ex > 3
                                || ey < 0 || ey > 3
                                || ez < 0 || ez > 3)
                                continue;
                            for (k = 0; k < 4; k++)
                                win_lines[n_lines][k] =
                                    (unsigned char)
                                    ((z + dz * k) * 16
                                     + (y + dy * k) * 4
                                     + x + dx * k);
                            n_lines++;
                        }
            }
}

static int find_win(int who)
{
    int i, k, n;
    for (i = 0; i < n_lines; i++) {
        n = 0;
        for (k = 0; k < 4; k++)
            if (board_cells[win_lines[i][k]] == who)
                n++;
        if (n == 4) {
            for (k = 0; k < 4; k++)
                win_line[k] = win_lines[i][k];
            return 1;
        }
    }
    return 0;
}

static int is_win_cell(int idx)
{
    int k;
    if (end_reason != 1 && end_reason != 2)
        return 0;
    for (k = 0; k < 4; k++)
        if (win_line[k] == idx)
            return 1;
    return 0;
}

static void draw_cell_idx(int idx)
{
    int z = idx / 16, y = (idx / 4) & 3, x = idx & 3;
    int sx = 8 + (z & 1) * 60 + x * 13;
    int sy = 36 + (z >> 1) * 56 + y * 13;
    int v = board_cells[idx];
    int i;
    rect_log(sx, sy, 12, 12,
             is_win_cell(idx) ? C_ACC : C_BG);
    rect_log(sx, sy, 12, 1, C_ACC);
    rect_log(sx, sy, 1, 12, C_ACC);
    if (v == 1) {                    /* X do jogador */
        for (i = 0; i < 7; i++) {
            rect_log(sx + 2 + i, sy + 2 + i, 2, 2,
                     C_SHIP);
            rect_log(sx + 8 - i, sy + 2 + i, 2, 2,
                     C_SHIP);
        }
    } else if (v == 2) {             /* O do computador */
        rect_log(sx + 3, sy + 2, 6, 2, C_ENEMY);
        rect_log(sx + 3, sy + 8, 6, 2, C_ENEMY);
        rect_log(sx + 2, sy + 3, 2, 6, C_ENEMY);
        rect_log(sx + 8, sy + 3, 2, 6, C_ENEMY);
    } else {
        rect_log(sx + 5, sy + 5, 2, 2, C_ACC);
    }
    if (game_state == 2 && idx == cursor_idx
        && cursor_on) {
        rect_log(sx, sy, 12, 2, C_TXT);
        rect_log(sx, sy + 10, 12, 2, C_TXT);
        rect_log(sx, sy, 2, 12, C_TXT);
        rect_log(sx + 10, sy, 2, 12, C_TXT);
    }
}

static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "X", wins);
    pair(buf, " O", losses);
    pair(buf, " E", draws);
    pair(buf, " PTS", (int)score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CAMADA ", cursor_z + 1);
    pair(buf, " NIV ", cpu_level);
    panel_line(1, buf, C_ACC);
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    for (i = 0; i < 64; i++)
        draw_cell_idx(i);
    draw_header();
    panel_line(11, msg_buf, C_ACC);
}

static void set_msg(const char *s)
{
    msg_buf[0] = 0;
    scat(msg_buf, s);
    panel_line(11, msg_buf, C_ACC);
}

static void draw_title(void)
{
    char buf[24];
    int i, j, z;
    clear_screen();
    panel_line(1, "3D TIC TAC TOE", C_TXT);
#ifdef SG6
    panel_line(3, "X X X X", C_SHIP);
    panel_line(4, "O O O O", C_ENEMY);
#else
    /* 4 camadas em miniatura, com X e O */
    for (z = 0; z < 4; z++) {
        int ox = 14 + (z & 1) * 56;
        int oy = 36 + (z >> 1) * 24;
        for (j = 0; j < 4; j++)
            for (i = 0; i < 4; i++) {
                rect_log(ox + i * 11, oy + j * 5, 9, 4,
                         C_PLANET);
                rect_log(ox + i * 11 + 1, oy + j * 5 + 1,
                         7, 2, C_BG);
            }
    }
    rect_log(17, 37, 3, 3, C_SHIP);
    rect_log(81, 42, 3, 3, C_ENEMY);
    rect_log(28, 65, 3, 3, C_SHIP);
    rect_log(92, 70, 3, 3, C_ENEMY);
#endif
    buf[0] = 0;
    pair(buf, "S NIVEL CPU ", cpu_level);
    panel_line(6, buf, C_TXT);
    panel_line(7, first_cpu ? "A CPU COMECA"
                            : "A VOCE COMECA", C_ACC);
    panel_line(8, "H AJUDA", C_TXT);
    panel_line(9, "M COMECA", C_ACC);
    panel_line(10, "FOGO JOYSTICK", C_TXT);
    if (hi_score > 0) {
        buf[0] = 0;
        pair(buf, "RECORDE ", (int)hi_score);
        panel_line(11, buf, C_ACC);
    }
}

static void draw_help(void)
{
    static const char *const ls[11] = {
        "AJUDA", "TABULEIRO 4X4X4",
        "4 CAMADAS", "FACA 4 EM LINHA",
        "RETA E DIAGONAL", "VOCE E O X",
        "CPU E O O", "OP IA MOVE",
        "Z X CAMADA", "M MARCA",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 11, 0);
}

static void update_cursor_xyz(void)
{
    cursor_z = cursor_idx / 16;
    cursor_y = (cursor_idx / 4) & 3;
    cursor_x = cursor_idx & 3;
}

static void move_cursor(int delta)
{
    int old = cursor_idx;
    int old_z = cursor_z;
    cursor_idx = (cursor_idx + delta) & 63;
    update_cursor_xyz();
    draw_cell_idx(old);
    draw_cell_idx(cursor_idx);
    if (cursor_z != old_z)
        draw_header();
}

static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 64; i++)
        board_cells[i] = 0;
    moves = 0;
    cpu_moves = 0;
    rejected = 0;
    end_reason = 0;
    last_cpu = -1;
    cursor_idx = 0;
    update_cursor_xyz();
    cursor_on = 1;
    blink_timer = 0;
    dir_hold = 0;
    last_dir = -1;
    want_dir = 0;
    rng_state = (unsigned int)(4241 + games * 733
                               + cpu_level * 97);
    confirm_lock = 1;
    game_state = 2;
    msg_buf[0] = 0;
    scat(msg_buf, first_cpu ? "CPU COMECA"
                            : "SUA VEZ - X");
    cpu_timer = first_cpu ? 20 : 0;
    draw_scene();
}

static void finish(int reason)
{
    int k;
    end_reason = reason;
    if (reason == 1) {
        wins++;
        score += (unsigned int)(100
                 + (moves < 32 ? (32 - moves) * 2 : 0));
    } else if (reason == 2) {
        losses++;
        score += 10;
    } else {
        draws++;
        score += 30;
    }
    sync_score();
    game_state = 4;
    for (k = 0; k < 4; k++)
        draw_cell_idx(win_line[k]);
    draw_header();
    panel_line(10, reason == 1 ? "VOCE VENCEU!"
                   : reason == 2 ? "CPU VENCEU"
                                 : "EMPATE",
               reason == 2 ? C_DANGER : C_TXT);
    set_msg("M TITULO");
    if (reason == 2)
        sfx_bad();
    else
        sfx_fanfare();
}

static int board_full(void)
{
    return moves + cpu_moves >= 64;
}

static void place_player(void)
{
    if (cpu_timer > 0)
        return;
    if (board_cells[cursor_idx] != 0) {
        rejected++;
        set_msg("CASA OCUPADA");
        sfx_bad();
        return;
    }
    board_cells[cursor_idx] = 1;
    moves++;
    draw_cell_idx(cursor_idx);
    if (find_win(1)) {
        finish(1);
        return;
    }
    if (board_full()) {
        finish(3);
        return;
    }
    cpu_timer = 18;
    set_msg("CPU PENSA");
    sfx_ok();
}

/* Avaliacao de uma casa vaga para o computador:
 * linhas com pecas proprias valem, linhas do
 * jogador pedem bloqueio; no nivel dificil, ameacas
 * criadas (forks) e ameacas restantes pesam mais. */
static int evaluate(int idx)
{
    static const int own_w[5] = {0, 2, 20, 400, 4000};
    static const int opp_w[5] = {0, 1, 18, 380, 0};
    int i, k, total = 0;
    int x = idx & 3, y = (idx / 4) & 3, z = idx / 16;
    if (x == 1 || x == 2)
        total += 1;
    if (y == 1 || y == 2)
        total += 1;
    if (z == 1 || z == 2)
        total += 1;
    for (i = 0; i < n_lines; i++) {
        int c = 0, p = 0, here = 0;
        for (k = 0; k < 4; k++) {
            int cell = win_lines[i][k];
            if (cell == idx)
                here = 1;
            if (board_cells[cell] == 2)
                c++;
            else if (board_cells[cell] == 1)
                p++;
        }
        if (!here)
            continue;
        if (p == 0)
            total += own_w[c];
        else if (c == 0)
            total += opp_w[p];
    }
    if (cpu_level >= 2) {
        int threats = 0, danger = 0;
        board_cells[idx] = 2;
        for (i = 0; i < n_lines; i++) {
            int c = 0, p = 0;
            for (k = 0; k < 4; k++) {
                int cell = win_lines[i][k];
                if (board_cells[cell] == 2)
                    c++;
                else if (board_cells[cell] == 1)
                    p++;
            }
            if (c == 3 && p == 0)
                threats++;
            if (p == 3 && c == 0)
                danger++;
        }
        board_cells[idx] = 0;
        total += threats * 120;
        total -= danger * 100;
    }
    return total;
}

static int choose_cpu(void)
{
    int i, start, best = -1, best_val = -30000;
    if (cpu_level == 0 && (rng() % 10) < 7) {
        int empties[64], n = 0;
        for (i = 0; i < 64; i++)
            if (board_cells[i] == 0)
                empties[n++] = i;
        if (n > 0)
            return empties[rng() % n];
    }
    start = (int)(rng() % 64);
    for (i = 0; i < 64; i++) {
        int idx = (start + i) & 63;
        int v;
        if (board_cells[idx] != 0)
            continue;
        v = evaluate(idx);
        if (v > best_val) {
            best_val = v;
            best = idx;
        }
    }
    return best;
}

static void cpu_move(void)
{
    int idx = choose_cpu();
    if (idx < 0) {
        finish(3);
        return;
    }
    board_cells[idx] = 2;
    cpu_moves++;
    last_cpu = idx;
    draw_cell_idx(idx);
    if (find_win(2)) {
        finish(2);
        return;
    }
    if (board_full()) {
        finish(3);
        return;
    }
    set_msg("SUA VEZ - X");
    sfx_flag();
}

static void update_game(int input)
{
    static const int delta[4] = {1, -1, 4, -4};
    int dir = -1;
    blink_timer++;
    if (blink_timer >= 16) {
        blink_timer = 0;
        cursor_on = !cursor_on;
        draw_cell_idx(cursor_idx);
    }
    if (cpu_timer > 0) {
        cpu_timer--;
        if (cpu_timer == 0)
            cpu_move();
        return;
    }
    if (input & MOVE_RIGHT)
        dir = 0;
    else if (input & MOVE_LEFT)
        dir = 1;
    else if (input & MOVE_DOWN)
        dir = 2;
    else if (input & MOVE_UP)
        dir = 3;
    if (dir < 0) {
        dir_hold = 0;
        last_dir = -1;
        return;
    }
    want_dir = dir;
    if (dir != last_dir) {
        last_dir = dir;
        dir_hold = 0;
        move_cursor(delta[dir]);
        return;
    }
    dir_hold++;
    if (dir_hold >= 12 && (dir_hold & 3) == 0)
        move_cursor(delta[dir]);
}
/* ---------------- modo de jogo e partida ------------------------ */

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
    cpu_level = 2;
    first_cpu = 0;
    wins = 0;
    losses = 0;
    draws = 0;
    score = 0;
    hi_score = 0;
    games = 0;
    cursor_idx = 0;
    update_cursor_xyz();
    cursor_on = 1;
    rng_state = 4241;
    init_lines();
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
    prev_input = 0;
    confirm_lock = 0;
    cpu_timer = 0;
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (!(input & MOVE_FIRE))
            confirm_lock = 0;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'S') {
                cpu_level = (cpu_level + 1) % 3;
                draw_title();
            } else if (ev_char == 'A') {
                first_cpu = !first_cpu;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (!control_joystick_mode
                       && ev_char == 'Z') {
                move_cursor(-16);
            } else if (!control_joystick_mode
                       && ev_char == 'X') {
                move_cursor(16);
            } else if (!control_joystick_mode
                       && (ev_char == 'M'
                           || ev_char == '\\'
                           || ev_char == '[')) {
                place_player();
            } else if (control_joystick_mode
                       && (input & MOVE_FIRE)
                       && !(prev_input & MOVE_FIRE)
                       && !confirm_lock) {
                place_player();
            } else {
                update_game(input);
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
