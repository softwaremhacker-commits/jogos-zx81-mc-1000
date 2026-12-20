/*
 * MOTHERSHIP ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ---------------------------------------------------
 * TROCA DECLARADA: o jogo pedido era Xevious, mas nao
 * se confirmou edicao ZX81 dele nas descricoes
 * publicas: as listas de plataformas do Xevious
 * (Namco, 1982/83) trazem arcade, NES, ZX Spectrum e
 * outras, sem ZX81; no ZX81 ha apenas um homebrew
 * recente tipo-Xevious (Zevious Seven, 2026), que nao
 * e o Xevious nem um classico da epoca. No lugar,
 * Mothership (Softsync, ZX81 16K, 1983), classico
 * premiado do ZX81/TS1000. Regras recriadas das
 * descricoes publicas da epoca: cacador voando pelo
 * corredor/trincheira Zarway sob as estrelas, nave-mae
 * cruzando o topo e lancando drones que vem em sua
 * direcao atirando ou em missao suicida; drone vale
 * 100 a 500 pontos conforme a altura no corredor
 * (mais alto, mais pontos e mais velocidade); apos
 * derrubar dez drones sem perder uma nave, o ataque
 * de drones para e a nave-mae passa a atirar: tres
 * acertos a destroem, valendo 1000 a 5000 conforme a
 * altura; tres niveis (1: drones nao atiram e parede
 * nao mata; 2: drones atiram; 3: mais dificil e
 * bater na parede do corredor mata).
 * Nao havia pasta mothership entre os 164 jogos ja
 * convertidos (sequencias 01-41) nem entre os outros
 * da sequencia 42 (Time Pilot, Gyruss e 1942),
 * conferido em jogos-zx81-mc1000-github/repo/.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 42 do conjunto ZX 81 - MC 1000. Modo de
 * jogo, IRQ propria, matriz direta pelo AY com reg7
 * reescrito a cada varredura, desenho incremental,
 * quem comeca escolhe teclado/joystick (Q e o baixo
 * do joystick 1). Tres versoes: CG6 colorida
 * 128x192/4 cores ($80=$98), fiel RG6/HGR mono
 * 256x192 ($80=$9E) e blocos SG6 64x48 ($80=$60,
 * letras de bloco; A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80 miscompila).
 */



#include <stdint.h>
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
#define C_WALL    2
#define C_PLAYER  1
#define C_ANT   3
#define C_DOT     1
#define C_LOOT    1
#define C_CAP    0
#define C_GREN     1
#define C_PAD     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_ANT   0
#define C_DOT     0
#define C_FRUIT   0
#define C_CAP    0
#define C_GREN     0
#define C_PAD     0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PLAYER  1
#define C_ANT   3
#define C_DOT     1
#define C_LOOT    1
#define C_CAP    1
#define C_GREN     1
#define C_PAD     3
#define BG_BYTE   0xAA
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

static void rect(int x, int y, int w, int h, unsigned char c)
{
    if (w <= 0 || h <= 0 || x < 0 || y < 0 || x >= 128 || y >= 192)
        return;
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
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
    ld      (hl), 0xAA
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01}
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

/* retangulo em coordenadas logicas 128x192 */
static void rect(int x, int y, int w, int h, unsigned char c)
{
    int ew = w >> 1, eh = h >> 2;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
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
    if (value < 0) {
        dst[j++] = '-';
        value = -value;
    }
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

static const unsigned char font[43][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {0,2,0,2,0},
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

/* texto em coordenadas nativas: pixels (CG6/RG6, scale 1 ou 2)
 * ou elementos (SG6, glifo 3x5, avanco 4). Linhas de ate 15
 * caracteres cabem nas tres versoes. */
#ifndef SG6
/* pixel direto na VRAM em assembly (o rect por pixel, e
 * depois o plot em C com shifts variaveis, deixavam a
 * folha lenta demais: segundos por redesenho) */
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)         ; x
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a              ; shift = 6-2*(x&3)
    ld a,(ix+4)         ; c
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
    ld b,a              ; mascara invertida
    ld l,(ix+6)         ; y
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
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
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

static int line_y(int row)
{
#ifdef SG6
    return row * 6;
#else
    return 6 + row * 16;
#endif
}

static void draw_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 1);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 2);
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
int input_down_held;
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;

static void poll_input(void)
{
    int r, c;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (c = 0; c < 6 && !ev_char; c++)
        for (r = 0; r < 8; r++)
            if ((rows_now[r] & (1 << c))
                && !(rows_prev[r] & (1 << c))) {
                if (c < 4)
                    ev_char = '@' + c * 8 + r;
                else if (c == 4)
                    ev_char = '0' + r;
                else if (r < 2)
                    ev_char = '8' + r;
                break;
            }
    for (r = 0; r < 8; r++)
        rows_prev[r] = rows_now[r];
}

static void input_reset(void)
{
    int r;
    for (r = 0; r < 8; r++) {
        rows_now[r] = 0;
        rows_prev[r] = 0;
    }
    ev_char = 0;
}

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe */
        if (y1 & 0x04) {                      /* Q = baixo joy1 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq */
        if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {         /* M = pausa */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xEF) & 0x08) {         /* espaco = pausa */
            input |= MOVE_FIRE;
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
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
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

/* periodos guardados pela metade (x2 no beep) */
static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* encontro */
    {128,5,96,5,64,5,48,12},            /* vitoria */
    {64,6,96,6,192,14,255,8}            /* morte */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i] * 2, 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 4) {
        ay_noise(12, 8);
        beep(510, 9, 6);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

#ifdef SG6
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = 0;
        if (*s >= 'A' && *s <= 'Z') g = mini[*s - 'A'];
        if (*s >= '0' && *s <= '9') g = mini[26 + *s - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif


/* ---------------- o programa ------------------------------------
 * Mothership: corredor Zarway, drones da nave-mae,
 * dez drones sem perder nave abrem o ataque a nave-mae
 * (tres acertos), pontos pela altura no corredor. */
#if defined(SG6)
#define C_MOTHER 0
#define C_DOME   1
#define C_DRONE  3
#define C_SHIP   1
#define C_SHOT   1
#define C_ESHOT  3
#define C_RUNG   2
#define C_STAR   1
#elif defined(MONO)
#define C_MOTHER 0
#define C_DOME   0
#define C_DRONE  0
#define C_SHIP   0
#define C_SHOT   0
#define C_ESHOT  0
#define C_RUNG   0
#define C_STAR   0
#else
#define C_MOTHER 0
#define C_DOME   1
#define C_DRONE  3
#define C_SHIP   1
#define C_SHOT   3
#define C_ESHOT  3
#define C_RUNG   0
#define C_STAR   1
#endif

#define NDRONE 3
#define NSHOT 2
#define NESHOT 3
#define NRUNG 6
int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, lives, level, start_level, wave;
int phase;        /* 0 drones 1 nave-mae atira */
int kills, mother_hp, mother_x, mother_dir;
int player_x, player_y, paused, frame_no, invuln;
int drone_z[NDRONE], drone_tx[NDRONE], drone_ty[NDRONE];
int drone_x[NDRONE], drone_y[NDRONE], drone_on[NDRONE];
int drone_sx[NDRONE];
static char msg[28];
static int shot_x[NSHOT], shot_y[NSHOT];
int shot_on[NSHOT];
static int eshot_x[NESHOT], eshot_y[NESHOT];
static int eshot_vx[NESHOT], eshot_vy[NESHOT];
int eshot_on[NESHOT];
static int prev_mx, prev_px, prev_py;
static int prev_dx[NDRONE], prev_dy[NDRONE], prev_ds[NDRONE];
static int prev_sx[NSHOT], prev_sy[NSHOT], prev_son[NSHOT];
static int prev_ex[NESHOT], prev_ey[NESHOT], prev_eon[NESHOT];
static int prev_rung_y[NRUNG], prev_rung_hw[NRUNG];
static int rung_phase, spawn_timer, fire_cool, mother_flash;
static int hud_score, hud_lives, hud_kills, hud_factor;
static int combo_prev;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
static int height_factor(void)
{
    int f = 1 + (148 - player_y) / 17;
    if (f < 1) f = 1;
    if (f > 5) f = 5;
    return f;
}
static void draw_small_centered(int y, const char *s)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#else
    int x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#endif
}
static void txt2(int y, int ysg, const char *s)
{
#ifdef SG6
    char buf[16];
    int i;
    for (i = 0; i < 15 && s[i]; i++)
        buf[i] = s[i];
    buf[i] = 0;
    mini_centered(ysg, buf);
    (void)y;
#else
    draw_small_centered(y, s);
    (void)ysg;
#endif
}
static void txt3(int y, int ysg, const char *s, const char *curto)
{
#ifdef SG6
    mini_centered(ysg, curto);
    (void)y; (void)s;
#else
    draw_small_centered(y, s);
    (void)ysg; (void)curto;
#endif
}
static void big_title(const char *s)
{
#ifdef SG6
    mini_centered(0, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 2, s, C_TXT, 2);
#endif
}
static void num_buf(char *buf, const char *pre, int v,
                    const char *post)
{
    char num[10];
    scopy(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
    scat(buf, post);
}
static void scat_num(char *buf, const char *pre, int v)
{
    char num[10];
    scat(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
}
static void tone_short(int period)
{
    ay_tone(0, period, 9);
    /* desligado pelo temporizador do laco principal */
    extern int sound_timer_g;
int fire_prev_g;
    sound_timer_g = 3;
}
int sound_timer_g;
int fire_prev_g;

/* ---------------- desenho do corredor --------------------------- */
static void clear_top(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 0; i < 64; i++)
        v[i] = 0;
#else
    rect(0, 0, 128, 20, C_BG);
#endif
}
static void clear_bottom(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 416; i < 512; i++)
        v[i] = 0;
#else
    rect(0, 158, 128, 34, C_BG);
#endif
}
static void draw_stars(void)
{
    static const unsigned char sx[12] = {
        5, 17, 30, 45, 58, 72, 85, 98, 111, 122, 24, 104
    };
    static const unsigned char sy[12] = {
        24, 38, 27, 42, 25, 40, 28, 44, 26, 36, 47, 48
    };
    int i;
    for (i = 0; i < 12; i++)
        rect(sx[i], sy[i], 1, 1, C_STAR);
}
static void draw_walls(void)
{
    int i;
    for (i = 0; i < 13; i++) {
        int y = 52 + i * 8;
        int hw = 6 + i * 4;
        rect(64 - hw, y, 2, 8, C_WALL);
        rect(64 + hw - 2, y, 2, 8, C_WALL);
    }
    rect(58, 50, 12, 2, C_WALL);        /* boca do corredor */
}
static void erase_rungs(void)
{
    int i;
    for (i = 0; i < NRUNG; i++)
        if (prev_rung_y[i] > 0) {
            rect(64 - prev_rung_hw[i], prev_rung_y[i],
                 prev_rung_hw[i] * 2, 2, C_BG);
            prev_rung_y[i] = 0;
        }
}
static void draw_rungs(void)
{
    int i;
    erase_rungs();
    for (i = 0; i < NRUNG; i++) {
        int d = (rung_phase + i * 16) % 96;
        int y = 54 + d;
        int hw = 6 + d * 52 / 96;
        prev_rung_y[i] = y;
        prev_rung_hw[i] = hw;
        rect(64 - hw, y, hw * 2, 2, C_RUNG);
    }
}
static void erase_mother(void)
{
    rect(prev_mx, 20, 38, 18, C_BG);
}
static void draw_mother(void)
{
    int c = mother_flash > 0 ? C_DRONE : C_MOTHER;
    prev_mx = mother_x;
    rect(mother_x + 12, 21, 14, 7, C_DOME);
    rect(mother_x, 28, 38, 7, c);
    rect(mother_x + 6, 35, 26, 3, c);
    rect(mother_x + 4, 30, 3, 3, C_DOME);
    rect(mother_x + 17, 30, 4, 3, C_DOME);
    rect(mother_x + 31, 30, 3, 3, C_DOME);
}
static void erase_player(void)
{
    rect(prev_px - 9, prev_py - 11, 19, 19, C_BG);
}
static void draw_player(void)
{
    prev_px = player_x;
    prev_py = player_y;
    if (invuln > 0 && (frame_no & 4))
        return;                          /* pisca apos morrer */
    rect(player_x - 1, player_y - 10, 3, 6, C_SHIP);
    rect(player_x - 3, player_y - 5, 7, 11, C_SHIP);
    rect(player_x - 9, player_y + 2, 19, 4, C_SHIP);
    rect(player_x - 1, player_y - 3, 3, 4, C_DRONE);
}
static int drone_size(int i)
{
    return 3 + drone_z[i] / 9;
}
static void erase_drones(void)
{
    int i;
    for (i = 0; i < NDRONE; i++)
        if (prev_ds[i] > 0) {
            rect(prev_dx[i] - prev_ds[i] / 2 - 1,
                 prev_dy[i] - prev_ds[i] / 2 - 1,
                 prev_ds[i] + 2, prev_ds[i] + 2, C_BG);
            prev_ds[i] = 0;
        }
}
static void draw_drones(void)
{
    int i;
    for (i = 0; i < NDRONE; i++) {
        int s;
        if (!drone_on[i])
            continue;
        s = drone_size(i);
        prev_dx[i] = drone_x[i];
        prev_dy[i] = drone_y[i];
        prev_ds[i] = s;
        rect(drone_x[i] - s / 2, drone_y[i] - s / 2, s, s,
             C_DRONE);
        if (s >= 7)
            rect(drone_x[i] - 1, drone_y[i] - 1, 3, 3, C_DOME);
    }
}
static void erase_shots(void)
{
    int i;
    for (i = 0; i < NSHOT; i++)
        if (prev_son[i]) {
            rect(prev_sx[i] - 1, prev_sy[i] - 1, 4, 8, C_BG);
            prev_son[i] = 0;
        }
    for (i = 0; i < NESHOT; i++)
        if (prev_eon[i]) {
            rect(prev_ex[i] - 1, prev_ey[i] - 1, 5, 5, C_BG);
            prev_eon[i] = 0;
        }
}
static void draw_shots(void)
{
    int i;
    for (i = 0; i < NSHOT; i++)
        if (shot_on[i]) {
            prev_sx[i] = shot_x[i];
            prev_sy[i] = shot_y[i];
            prev_son[i] = 1;
            rect(shot_x[i], shot_y[i], 2, 6, C_SHOT);
        }
    for (i = 0; i < NESHOT; i++)
        if (eshot_on[i]) {
            prev_ex[i] = eshot_x[i];
            prev_ey[i] = eshot_y[i];
            prev_eon[i] = 1;
            rect(eshot_x[i], eshot_y[i], 3, 3, C_ESHOT);
        }
}
static void draw_scene(void)
{
    erase_shots();
    erase_drones();
    erase_player();
    erase_mother();
    draw_rungs();
    draw_walls();
    draw_stars();
    draw_mother();
    draw_drones();
    draw_shots();
    draw_player();
}
static void draw_bottom(void)
{
    clear_bottom();
    if (msg[0])
        txt2(162, 39, msg);
    if (game_state == 2) {
        txt3(174, 42, "SETAS VOAM FOGO ATIRA",
             "SETAS FOGO");
        txt3(184, 45, "ALTO VALE MAIS P PAUSA",
             "ALTO VALE");
    }
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    scopy(buf, "PONTOS");
    scat_num(buf, " ", score);
    scat_num(buf, " NAVES ", lives);
    scopy(curto, "PTS");
    scat_num(curto, " ", score);
    scat_num(curto, " N", lives);
    txt3(2, 0, buf, curto);
    if (phase == 1) {
        scopy(buf, "NAVE-MAE");
        scat_num(buf, " ACERTOS ", 3 - mother_hp);
        scat_num(buf, "/3 ALT X", height_factor());
        scopy(curto, "MAE");
        scat_num(curto, " ", 3 - mother_hp);
        scat_num(curto, "/3 X", height_factor());
    } else {
        scopy(buf, "DRONES");
        scat_num(buf, " ", kills);
        scat(buf, "/10");
        scat_num(buf, " ALT X", height_factor());
        scopy(curto, "DR");
        scat_num(curto, " ", kills);
        scat(curto, "/10");
        scat_num(curto, " X", height_factor());
    }
    txt3(11, 3, buf, curto);
    hud_score = score;
    hud_lives = lives;
    hud_kills = kills;
    hud_factor = height_factor();
}
static void reset_prev(void)
{
    int i;
    prev_mx = mother_x;
    prev_px = player_x;
    prev_py = player_y;
    for (i = 0; i < NDRONE; i++) prev_ds[i] = 0;
    for (i = 0; i < NSHOT; i++) prev_son[i] = 0;
    for (i = 0; i < NESHOT; i++) prev_eon[i] = 0;
    for (i = 0; i < NRUNG; i++) prev_rung_y[i] = 0;
}
static void draw_arena(void)
{
    clear_screen();
    reset_prev();
    draw_hud();
    draw_scene();
    draw_bottom();
}

/* ---------------- telas ----------------------------------------- */
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    reset_prev();
    big_title("MOTHERSHIP");
    draw_scene();
    clear_bottom();
    num_buf(buf, "NIVEL ", start_level, "  D MUDA");
    txt3(162, 39, buf, "D NIVEL");
    txt3(172, 42, "M FOGO JOGA  H AJUDA", "M FOGO H");
    txt3(182, 45, "DEZ DRONES E A MAE!", "DEZ DRONES");
}
static const char *help_lines[8] = {
    "VOE PELO CORREDOR", "DRONES VEM DA NAVE-MAE",
    "ATIRE NOS DRONES", "DEZ SEM PERDER NAVE",
    "E A MAE PASSA A ATIRAR", "TRES ACERTOS NELA",
    "MAIS ALTO VALE MAIS", "NIVEL 3 PAREDE MATA"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    for (i = 0; i < 8; i++)
        txt2(40 + i * 14, 9 + i * 3, help_lines[i]);
    txt2(168, 42, "M FOGO VOLTA");
}
static void draw_over(void)
{
    char buf[40], num[10];
    clear_screen();
    big_title("FIM DE JOGO");
    num_buf(buf, "PONTOS ", score, "");
    txt2(60, 12, buf);
    scopy(buf, "ONDA ");
    num_to_str(num, wave);
    scat(buf, num);
    scat(buf, "  NIVEL ");
    num_to_str(num, level);
    scat(buf, num);
    txt3(76, 18, buf, buf);
    txt3(100, 27, "M FOGO JOGA DE NOVO", "M FOGO NOVO");
    txt3(114, 30, "X TITULO", "X TITULO");
}

/* ---------------- regras ---------------------------------------- */
static void spawn_drone(int i)
{
    drone_on[i] = 1;
    drone_z[i] = 0;
    drone_tx[i] = 22 + (int)(rnd() % 85);
    drone_ty[i] = 118 + (int)(rnd() % 32);
    drone_sx[i] = mother_x + 19;
    drone_x[i] = drone_sx[i];
    drone_y[i] = 40;
}
static void clear_field(void)
{
    int i;
    for (i = 0; i < NDRONE; i++) drone_on[i] = 0;
    for (i = 0; i < NSHOT; i++) shot_on[i] = 0;
    for (i = 0; i < NESHOT; i++) eshot_on[i] = 0;
    spawn_timer = 20;
}
static void setup_title(void)
{
    game_state = 0;
    level = start_level;
    score = 0;
    lives = 3;
    wave = 1;
    phase = 0;
    kills = 0;
    mother_hp = 3;
    mother_x = 45;
    mother_dir = 1;
    player_x = 64;
    player_y = 132;
    paused = 0;
    invuln = 0;
    rung_phase = 0;
    clear_field();
    drone_on[0] = 1;
    drone_z[0] = 55;
    drone_tx[0] = 40;
    drone_ty[0] = 130;
    drone_sx[0] = 64;
    drone_x[0] = 52;
    drone_y[0] = 90;
    scopy(msg, "");
    draw_title();
}
static void new_game(void)
{
    game_state = 2;
    level = start_level;
    score = 0;
    lives = 3;
    wave = 1;
    phase = 0;
    kills = 0;
    mother_hp = 3;
    mother_x = 45;
    mother_dir = 1;
    player_x = 64;
    player_y = 132;
    paused = 0;
    invuln = 0;
    rung_phase = 0;
    fire_cool = 0;
    mother_flash = 0;
    rng_state = (unsigned int)(0x51F7U + level * 7919);
    clear_field();
    scopy(msg, "DRONES A CAMINHO!");
    mirror_score();
    draw_arena();
}
static void add_score(int pts)
{
    score += pts;
    mirror_score();
}
static void game_over(void)
{
    game_state = 3;
    ay_tone(1, 0, 0);
    draw_over();
}
static void lose_ship(const char *why)
{
    lives--;
    kills = 0;
    phase = 0;
    mother_hp = 3;
    player_x = 64;
    player_y = 132;
    invuln = 70;
    clear_field();
    scopy(msg, why);
    sfx_doom();
    if (lives <= 0) {
        game_over();
        return;
    }
    draw_arena();
}
static void fire_shot(void)
{
    int i;
    if (fire_cool > 0)
        return;
    for (i = 0; i < NSHOT; i++)
        if (!shot_on[i]) {
            shot_on[i] = 1;
            shot_x[i] = player_x - 1;
            shot_y[i] = player_y - 14;
            fire_cool = 7;
            tone_short(90);
            return;
        }
}
static void enemy_shot(int x, int y)
{
    int i;
    for (i = 0; i < NESHOT; i++)
        if (!eshot_on[i]) {
            eshot_on[i] = 1;
            eshot_x[i] = x;
            eshot_y[i] = y;
            eshot_vx[i] = (player_x - x) / 18;
            eshot_vy[i] = (player_y - y) / 18;
            if (eshot_vy[i] < 2) eshot_vy[i] = 2;
            return;
        }
}
static int abs_i(int v)
{
    return v < 0 ? -v : v;
}
static void update_game(int input, int fire_held)
{
    int i, j, hw, f;
    /* voo */
    if (input & MOVE_LEFT) player_x -= 3;
    if (input & MOVE_RIGHT) player_x += 3;
    if (input & MOVE_UP) player_y -= 3;
    if (input & MOVE_DOWN) player_y += 3;
    if (player_y < 64) player_y = 64;
    if (player_y > 148) player_y = 148;
    if (player_x < 12) player_x = 12;
    if (player_x > 116) player_x = 116;
    hw = 6 + (player_y - 52) / 2;       /* meia-largura local */
    if (player_x < 64 - hw + 8 || player_x > 64 + hw - 8) {
        if (level == 3 && invuln == 0) {
            lose_ship("PAREDE DO CORREDOR!");
            return;
        }
        if (player_x < 64 - hw + 8) player_x = 64 - hw + 8;
        if (player_x > 64 + hw - 8) player_x = 64 + hw - 8;
    }
    f = height_factor();
    rung_phase = (rung_phase + f + level) % 96;
    if (fire_cool > 0) fire_cool--;
    if (fire_held)
        fire_shot();
    if (mother_flash > 0) mother_flash--;
    if (invuln > 0) invuln--;
    /* nave-mae cruza o topo */
    mother_x += mother_dir * (1 + wave / 3);
    if (mother_x < 8) { mother_x = 8; mother_dir = 1; }
    if (mother_x > 82) { mother_x = 82; mother_dir = -1; }
    /* drones */
    if (phase == 0) {
        int active = 0;
        for (i = 0; i < NDRONE; i++)
            if (drone_on[i]) active++;
        if (active < NDRONE) {
            spawn_timer--;
            if (spawn_timer <= 0) {
                for (i = 0; i < NDRONE; i++)
                    if (!drone_on[i]) {
                        spawn_drone(i);
                        break;
                    }
                spawn_timer = 45 - level * 8 - wave * 2;
                if (spawn_timer < 14) spawn_timer = 14;
            }
        }
        for (i = 0; i < NDRONE; i++) {
            if (!drone_on[i])
                continue;
            drone_z[i] += 2 + level + wave / 2;
            drone_x[i] = drone_sx[i]
                + (drone_tx[i] - drone_sx[i]) * drone_z[i] / 100;
            drone_y[i] = 40 + (drone_ty[i] - 40) * drone_z[i] / 100;
            if (level >= 2 && drone_z[i] > 35
                && drone_z[i] < 85 && (rnd() % 100) < 2 + level)
                enemy_shot(drone_x[i], drone_y[i]);
            if (drone_z[i] >= 98) {
                if (invuln == 0
                    && abs_i(drone_x[i] - player_x) < 11
                    && abs_i(drone_y[i] - player_y) < 11) {
                    lose_ship("DRONE SUICIDA!");
                    return;
                }
                drone_on[i] = 0;         /* passou: sem credito */
                spawn_timer = 10;
            }
        }
    } else {
        /* nave-mae atira */
        if ((rnd() % 100) < 4 + level + wave)
            enemy_shot(mother_x + 19, 40);
    }
    /* tiros do jogador */
    for (i = 0; i < NSHOT; i++) {
        if (!shot_on[i])
            continue;
        shot_y[i] -= 7;
        if (shot_y[i] < 18) {
            shot_on[i] = 0;
            continue;
        }
        if (phase == 1 && shot_y[i] <= 38
            && shot_x[i] >= mother_x
            && shot_x[i] <= mother_x + 38) {
            shot_on[i] = 0;
            mother_hp--;
            mother_flash = 6;
            tone_short(60);
            if (mother_hp <= 0) {
                add_score(1000 * f);
                wave++;
                phase = 0;
                kills = 0;
                mother_hp = 3;
                clear_field();
                scopy(msg, "NAVE-MAE DESTRUIDA!");
                sfx_fanfare();
                draw_arena();
                return;
            }
            scopy(msg, "ACERTOU A NAVE-MAE!");
            draw_bottom();
            draw_hud();
            continue;
        }
        for (j = 0; j < NDRONE; j++) {
            int s;
            if (!drone_on[j])
                continue;
            s = drone_size(j);
            if (abs_i(shot_x[i] - drone_x[j]) <= s / 2 + 3
                && abs_i(shot_y[i] - drone_y[j]) <= s / 2 + 5) {
                shot_on[i] = 0;
                drone_on[j] = 0;
                kills++;
                add_score(100 * f);
                tone_short(120);
                spawn_timer = 12;
                if (kills >= 10) {
                    phase = 1;
                    mother_hp = 3;
                    clear_field();
                    scopy(msg, "ATAQUE A NAVE-MAE!");
                    sfx_enc();
                    draw_arena();
                    return;
                }
                draw_hud();
                break;
            }
        }
    }
    /* tiros inimigos */
    for (i = 0; i < NESHOT; i++) {
        if (!eshot_on[i])
            continue;
        eshot_x[i] += eshot_vx[i];
        eshot_y[i] += eshot_vy[i];
        if (eshot_y[i] > 156 || eshot_x[i] < 2
            || eshot_x[i] > 124) {
            eshot_on[i] = 0;
            continue;
        }
        if (invuln == 0
            && abs_i(eshot_x[i] - player_x) < 7
            && abs_i(eshot_y[i] - player_y) < 8) {
            lose_ship("ATINGIDO!");
            return;
        }
    }
    draw_scene();
    if (score != hud_score || lives != hud_lives
        || kills != hud_kills || f != hud_factor)
        draw_hud();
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
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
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
    game_state = 0;
    score = 0;
    lives = 3;
    level = 1;
    start_level = 1;
    wave = 1;
    phase = 0;
    kills = 0;
    mother_hp = 3;
    mother_x = 45;
    mother_dir = 1;
    player_x = 64;
    player_y = 132;
    paused = 0;
    frame_no = 0;
    invuln = 0;
    rung_phase = 0;
    spawn_timer = 20;
    fire_cool = 0;
    mother_flash = 0;
    combo_prev = 0;
    sound_timer_g = 0;
    hud_score = -1;
    hud_lives = -1;
    hud_kills = -1;
    hud_factor = -1;
    rng_state = 0xACE1U;
    for (i = 0; i < NDRONE; i++) {
        drone_on[i] = 0;
        drone_z[i] = 0;
        drone_x[i] = 64;
        drone_y[i] = 40;
        drone_tx[i] = 64;
        drone_ty[i] = 130;
    }
    scopy(msg, "");
    control_joystick_mode = 0;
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
    setup_title();
    for (;;) {
        int input, fire_held, fire_edge, combo;
        static int update_counter;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (sound_timer_g > 0) {
            sound_timer_g--;
            if (sound_timer_g == 0)
                ay_tone(0, 0, 0);
        }
        if (!paused)
            frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_level++;
                if (start_level > 3)
                    start_level = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev_g = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            combo = 0;
            if (control_joystick_mode && fire_held
                && input_down_held)
                combo = 1;
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if (ev_char == 'A'
                       && !control_joystick_mode
                       && !paused) {
                game_over();
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "");
                draw_bottom();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "");
                draw_bottom();
            }
            combo_prev = combo;
            if (game_state == 2 && !paused) {
                update_counter++;
                if (update_counter >= 2) {
                    update_counter = 0;
                    update_game(input, fire_held);
                }
            }
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'
                               || ev_char == '['))) {
                new_game();
                fire_prev_g = 1;
            }
        }
        frame_wait();
    }
    return 0;
}
