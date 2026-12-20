/*
 * SLALOM ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 50 pedia Winter
 * Games, mas nenhuma edicao ZX81 dele se confirmou
 * em descricoes publicas: Winter Games (Epyx, 1985)
 * saiu para Commodore 64, Apple II, Amiga, Atari
 * ST/2600/7800, Amstrad CPC, MSX, ZX Spectrum 48K
 * (U.S. Gold, 1986), IBM PC e NES, sem ZX81
 * (Wikipedia; Spectrum Computing/ZXDB e Sinclair
 * Library, que registram a edicao Spectrum 48K).
 * No lugar entra SLALOM, classico de esqui com
 * edicao ZX81 confirmada e ainda nao convertido
 * (conferido nos slugs do repositorio, nas pastas
 * ja criadas da sequencia 50 - inclusive Castle
 * Colditz, reservada por outro agente - e sem
 * repetir os demais pedidos da sequencia: Summer
 * Games, World Games e California Games): programa
 * ZX81/TS1000 descrito publicamente como slalom
 * horizontal em que o jogador guia o esquiador por
 * seis portas (portoes) espalhadas pela tela,
 * subindo e descendo com as teclas 7 e 6
 * (Timex/Sinclair Computers, descricao do programa
 * Slalom; tambem consta de coletaneas ZX81 de 1K
 * como Slalom Ski, da Artic Computing).
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessa descricao publica; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 50 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so a caixa do
 * esquiador e a linha do placar que muda), quem
 * comeca escolhe teclado/joystick (Q e o baixo do
 * joystick 1). CG6 128x192 CSS=0 $80=$98, fiel
 * RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48 $80=$60
 * (A/S global, sem mistura texto+blocos; EMU1000
 * nao renderiza SG6). BSS < $4000.
 * Sem soma de comparacoes booleanas.
 *
 * Regras: cinco descidas horizontais, seis portas
 * por descida, como na descricao do original.
 * Subir/descer guia o esquiador; fogo e posicao de
 * corrida (mais rapido e vale bonus), esquerda
 * freia. Passar pela abertura da porta vale 100
 * (mais bonus de corrida); bater no poste derruba,
 * custa uma das 3 vidas e a porta. Fechar a
 * descida da bonus de tempo. Completar as cinco
 * descidas vence, com medalha pelo placar.
 * Dificuldade no titulo (A, 1 a 3): velocidade
 * maior e abertura menor. Adaptacoes no README.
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
#define C_SHIP    2
#define C_ENEMY   3
#define C_LASER   3
#define C_PLANET  0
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
/* CG6: neve amarela, montanha azul, pinheiro verde */
#define C_BG      1
#define C_SHIP    2
#define C_ENEMY   3
#define C_LASER   3
#define C_PLANET  0
#define C_TXT     2
#define C_ACC     0
#define C_DANGER  3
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
    ld      (hl), 0x55  /* neve amarela CG6 */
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
static unsigned char ev_prev;
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A na matriz */
    static const unsigned char latch[7] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD};
    static const unsigned char mask[7] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01};
    static const char chars[7] =
        {'H', 'M', '9', 'T', '\\', '[', 'A'};
    unsigned char cur = 0;
    int i;
    for (i = 0; i < 7; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned char)(1 << i);
    ev_char = 0;
    for (i = 0; i < 7; i++)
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
 * Slalom: cinco descidas horizontais, seis portas
 * por descida (nucleo da descricao publica ZX81).
 * Coordenadas logicas 128x192 nas tres versoes;
 * SG6 amostra /2 em x e /4 em y, placar em letras
 * de bloco. Desenho incremental: so a caixa do
 * esquiador (com a porta sobreposta refeita) e a
 * linha do placar que muda sao redesenhadas. */

#define SLOPE_TOP 36
#define SLOPE_BOT 174
#define FINISH_X  118

int game_state;   /* 0 titulo 1 ajuda 2 descida 3 entre
                     descidas 4 queda 5 fim */
unsigned int score, hi_score;
int run_no, lives, games, frame_no, wins;
int gates_passed, gates_missed, crashes, next_gate;
int skier_x, skier_y, skill_mode, end_reason;
    /* 1 completou 2 sem vidas */
int time_sec, run_bonus, tuck_frames, medal;
int gate_y[6];
static int prev_input, walker_x, walker_px;
static int speed_acc, time_frames, crash_timer;
static int last_sec, last_score_shown;
static unsigned int rng_state;

static const int gate_x[6] = {26, 42, 58, 74, 90, 106};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int gap_half(void)
{
    int g = 21 - skill_mode * 3 - (run_no - 1);
    if (g < 10) g = 10;
    return g;
}

static void sync_score(void)
{
    if (score > hi_score) hi_score = score;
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

/* desenho em coordenadas logicas 128x192 */
static void plot_log(int x, int y, unsigned char c)
{
    if (x < 0 || x > 127 || y < 0 || y > 191)
        return;
#ifdef SG6
    sg_plot_el(x / 2, y / 4, c);
#else
#ifdef MONO
    plot_raw(x, y, c ? 3 : 0);
#else
    plot_raw(x, y, c);
#endif
#endif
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

/* esquiador de perfil, desenho proprio */
static void draw_skier(int x, int y)
{
    rect_log(x + 5, y, 3, 3, C_TXT);        /* cabeca */
    rect_log(x + 4, y + 3, 3, 4, C_DANGER); /* tronco */
    rect_log(x + 2, y + 7, 3, 3, C_SHIP);   /* pernas */
    rect_log(x, y + 10, 10, 1, C_TXT);      /* esquis */
    rect_log(x + 7, y + 4, 1, 6, C_TXT);    /* bastao */
    rect_log(x + 8, y + 2, 3, 1, C_DANGER); /* cachecol */
}

static void draw_fallen(int x, int y)
{
    rect_log(x, y + 8, 10, 2, C_DANGER);    /* corpo na neve */
    rect_log(x + 8, y + 5, 3, 3, C_TXT);    /* cabeca */
    rect_log(x, y + 4, 8, 1, C_TXT);        /* esqui solto */
    rect_log(x + 2, y + 11, 8, 1, C_SHIP);
}

static void draw_tree(int x, int y)
{
    rect_log(x + 3, y, 2, 3, C_PLANET);
    rect_log(x + 2, y + 3, 4, 3, C_PLANET);
    rect_log(x + 1, y + 6, 6, 3, C_PLANET);
    rect_log(x + 3, y + 9, 2, 2, C_TXT);
}

static void draw_scene(void)
{
    int i;
    rect_log(104, 4, 10, 10, C_DANGER);     /* sol */
    for (i = 0; i < 5; i++) {               /* montanhas */
        rect_log(8 + i * 4, 32 - i * 6, 56 - i * 8, 6,
                 C_SHIP);
        rect_log(58 + i * 3, 32 - i * 5, 42 - i * 6, 5,
                 C_ACC);
    }
    rect_log(30, 4, 12, 5, C_BG);           /* pico nevado */
    rect_log(72, 10, 10, 4, C_BG);
    draw_tree(4, 38);
    draw_tree(112, 38);
    rect_log(0, 50, 128, 3, C_PLANET);      /* pista */
    draw_skier(walker_x, 38);
    walker_px = walker_x;
}

static void animate_title(void)
{
    if (frame_no & 3)
        return;
    walker_x += 2;
    if (walker_x > 114)
        walker_x = 2;
    rect_log(walker_px, 38, 11, 12, C_BG);
    rect_log(0, 50, 128, 3, C_PLANET);
    if (walker_px < 14)
        draw_tree(4, 38);
    if (walker_px > 100)
        draw_tree(112, 38);
    draw_skier(walker_x, 38);
    walker_px = walker_x;
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "SLALOM", "5 DESCIDAS",
        "6 PORTAS CADA", "A DIFICULDADE H",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    walker_x = 8;
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "DIFICULDADE ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "7 SOBE 6 DESCE",
        "I A TAMBEM", "FOGO CORRE",
        "ESQ FREIA", "PASSE NA PORTA",
        "POSTE DERRUBA", "3 VIDAS",
        "5 DESCIDAS VENCE", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

/* placar pequeno e fixo: redesenhar as duas linhas
 * grandes a cada segundo congelava o jogo; por
 * segundo so os digitos do tempo sao refeitos */
static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "PT ", (int)score);
    pair(buf, " DESC ", run_no);
    scat(buf, "/5");
#ifdef SG6
    rect_el(0, 0, 64, 8, C_BG);
    mini_text(2, 0, buf, C_TXT);
#else
    rect_log(0, 0, 128, 20, C_BG);
    draw_text_xy(4, 1, buf, C_TXT, 1);
#endif
    buf[0] = 0;
    pair(buf, "PORTA ", next_gate);
    scat(buf, "/6 V");
    pair(buf, "", lives);
    pair(buf, " T", time_sec);
#ifdef SG6
    mini_text(2, 4, buf, C_ACC);
#else
    draw_text_xy(4, 9, buf, C_ACC, 1);
#endif
    last_sec = time_sec;
    last_score_shown = (int)score;
}

static void draw_time_only(void)
{
    char buf[8];
    buf[0] = 0;
    pair(buf, "", time_sec);
#ifdef SG6
    rect_el(58, 4, 6, 3, C_BG);
    mini_text(58, 4, buf, C_ACC);
#else
    rect_log(60, 9, 12, 6, C_BG);
    draw_text_xy(60, 9, buf, C_ACC, 1);
#endif
    last_sec = time_sec;
}

static void draw_gate(int i)
{
    int gy = gate_y[i];
    int g = gap_half();
    unsigned char c = (i & 1) ? C_SHIP : C_DANGER;
    rect_log(gate_x[i], SLOPE_TOP, 2,
             gy - g - SLOPE_TOP, c);
    rect_log(gate_x[i], gy + g, 2,
             SLOPE_BOT - gy - g, c);
    rect_log(gate_x[i] - 2, gy - g - 3, 6, 3, c);
    rect_log(gate_x[i] - 2, gy + g, 6, 3, c);
}

static void draw_slope(void)
{
    int i;
    clear_screen();
    draw_header();
    rect_log(0, SLOPE_TOP - 3, 128, 2, C_PLANET);
    rect_log(0, SLOPE_BOT + 2, 128, 2, C_PLANET);
    for (i = 0; i < 8; i++) {
        draw_tree(2 + i * 16, SLOPE_TOP - 14);
        draw_tree(10 + i * 16, SLOPE_BOT + 5);
    }
    for (i = 0; i < 6; i++)
        draw_gate(i);
    for (i = SLOPE_TOP; i < SLOPE_BOT; i += 8)
        rect_log(FINISH_X + 4, i, 3, 4,
                 ((i / 8) & 1) ? C_TXT : C_DANGER);
    draw_skier(skier_x, skier_y);
}

static const char *medal_text(void)
{
    if (medal == 3) return "MEDALHA OURO!";
    if (medal == 2) return "MEDALHA PRATA";
    if (medal == 1) return "MEDALHA BRONZE";
    return "SEM MEDALHA";
}

static void draw_between(void)
{
    char buf[24];
    clear_screen();
    buf[0] = 0;
    pair(buf, "DESCIDA ", run_no);
    scat(buf, " FEITA");
    panel_line(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "BONUS TEMPO ", run_bonus);
    panel_line(4, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "PORTAS ", gates_passed);
    pair(buf, " QUEDAS ", crashes);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PT ", (int)score);
    pair(buf, " VIDAS ", lives);
    panel_line(6, buf, C_ACC);
    panel_line(8, "FOGO CONTINUA", C_TXT);
}

static void draw_game_over(void)
{
    char buf[24];
    clear_screen();
    panel_line(2, "FIM DE JOGO", C_TXT);
    if (end_reason == 1) {
        panel_line(3, "COMPLETOU!", C_ACC);
        panel_line(4, medal_text(), C_DANGER);
    } else
        panel_line(3, "SEM VIDAS!", C_DANGER);
    buf[0] = 0;
    pair(buf, "PT ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "PORTAS ", gates_passed);
    pair(buf, "/30 Q", crashes);
    panel_line(7, buf, C_TXT);
    panel_line(9, "M TITULO", C_TXT);
}

/* ---------------- montagem -------------------------------------- */

static void setup_run(void)
{
    int i, prev = 104;
    for (i = 0; i < 6; i++) {
        int gy = 62 + (int)(rng() % 84);
        if (gy > prev + 44) gy = prev + 44;
        if (gy < prev - 44) gy = prev - 44;
        gate_y[i] = gy;
        prev = gy;
    }
    skier_x = 4;
    skier_y = 98;
    next_gate = 0;
    speed_acc = 0;
    time_frames = 0;
    time_sec = 0;
    game_state = 2;
    draw_slope();
}

static void setup_game(void)
{
    score = 0;
    run_no = 1;
    lives = 3;
    gates_passed = 0;
    gates_missed = 0;
    crashes = 0;
    run_bonus = 0;
    tuck_frames = 0;
    medal = 0;
    end_reason = 0;
    games++;
    rng_state = (unsigned int)(27449 + games * 613
                               + skill_mode * 271);
    sync_score();
    setup_run();
}

static void finish_run(void)
{
    run_bonus = 320 - time_sec * 18
        - (skill_mode - 1) * 30;
    if (run_bonus < 0) run_bonus = 0;
    score += (unsigned int)run_bonus;
    sync_score();
    if (run_no >= 5) {
        end_reason = 1;
        wins++;
        medal = 0;
        if (score >= 2400) medal = 1;
        if (score >= 3000) medal = 2;
        if (score >= 3600) medal = 3;
        game_state = 5;
        draw_game_over();
        sfx_fanfare();
    } else {
        game_state = 3;
        draw_between();
        sfx_flag();
    }
}

static void crash(void)
{
    gates_missed++;
    crashes++;
    lives--;
    next_gate++;
    crash_timer = 50;
    game_state = 4;
    rect_log(skier_x, skier_y, 11, 12, C_BG);
    draw_fallen(skier_x, skier_y);
    draw_header();
    sfx_boom();
}

static void after_crash(void)
{
    if (lives <= 0) {
        end_reason = 2;
        game_state = 5;
        draw_game_over();
        sfx_bad();
        return;
    }
    skier_x += 6;
    if (skier_x > FINISH_X - 4)
        skier_x = FINISH_X - 4;
    game_state = 2;
    draw_slope();
}

static void play_frame(int input)
{
    int old_x = skier_x;
    int old_y = skier_y;
    int pts, i;
    time_frames++;
    if (time_frames >= 30) {
        time_frames = 0;
        time_sec++;
    }
    if (input & MOVE_UP)
        skier_y -= 2;
    if (input & MOVE_DOWN)
        skier_y += 2;
    if (skier_y < SLOPE_TOP + 2)
        skier_y = SLOPE_TOP + 2;
    if (skier_y > SLOPE_BOT - 13)
        skier_y = SLOPE_BOT - 13;
    pts = 3 + skill_mode + (run_no - 1);
    if (input & MOVE_FIRE) {
        pts += 5;
        tuck_frames++;
    }
    if (input & MOVE_LEFT)
        pts -= 3;
    if (input & MOVE_RIGHT)
        pts += 2;
    if (pts < 1) pts = 1;
    speed_acc += pts;
    while (speed_acc >= 12) {
        speed_acc -= 12;
        skier_x++;
    }
    if (skier_x == old_x && skier_y == old_y) {
        if (time_sec != last_sec)
            draw_time_only();
        return;
    }
    /* desenho incremental: apaga a caixa, refaz a
     * porta sobreposta, desenha na nova posicao */
    rect_log(old_x, old_y, 11, 12, C_BG);
    for (i = 0; i < 6; i++)
        if (gate_x[i] + 4 >= old_x
            && gate_x[i] - 2 <= old_x + 11)
            draw_gate(i);
    plot_log(old_x - 2, old_y + 10, C_SHIP);
    draw_skier(skier_x, skier_y);
    if (next_gate < 6
        && old_x + 5 < gate_x[next_gate]
        && skier_x + 5 >= gate_x[next_gate]) {
        int dy = skier_y + 5 - gate_y[next_gate];
        if (dy < 0) dy = -dy;
        if (dy <= gap_half() - 4) {
            gates_passed++;
            next_gate++;
            score += 100;
            if (input & MOVE_FIRE)
                score += 25;
            sync_score();
            draw_header();
            sfx_ok();
        } else {
            crash();
            return;
        }
    }
    if (skier_x >= FINISH_X) {
        finish_run();
        return;
    }
    if ((int)score != last_score_shown)
        draw_header();
    else if (time_sec != last_sec)
        draw_time_only();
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
    run_no = 1;
    lives = 3;
    skill_mode = 1;
    rng_state = 27449;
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
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            animate_title();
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
        } else if (game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\'
                       || ev_char == '[') {
                run_no++;
                setup_run();
            }
        } else if (game_state == 4) {
            if (--crash_timer <= 0)
                after_crash();
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
