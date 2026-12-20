/*
 * NIGHT DRIVER ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ---------------------------------------------------
 * TROCA DECLARADA: o jogo pedido era BurgerTime, mas
 * nao se confirmou edicao ZX81 dele nas descricoes
 * publicas (as listas de plataformas do BurgerTime
 * nao incluem o ZX81; no Sinclair houve clones de
 * Spectrum, como Mr Wimpy e Barmy Burgers). No lugar,
 * Night Driver: edicao ZX81 listada nas bases de
 * software Sinclair (Night Driver, ZX81 2K, 1982).
 * Regras recriadas das descricoes publicas: dirigir
 * a noite em primeira pessoa por estrada invisivel
 * marcada so pelos postes refletores das bordas,
 * volante e acelerador (segurar acelera, soltar
 * desacelera), marchas com teto de velocidade,
 * pistas novice/pro/expert com curvas mais fechadas
 * e frequentes, estrada que estreita e serpenteia,
 * pontos pela distancia contra o relogio, tempo
 * extra ao atingir a meta de pontos, batida nos
 * postes ou no trafego para o carro e custa tempo.
 * Nao havia pasta night-driver entre os 160 jogos ja
 * convertidos (sequencias 01-40) nem entre os outros
 * da sequencia 41, conferido em
 * jogos-zx81-mc1000-github/repo/.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 41 do conjunto ZX 81 - MC 1000. Modo de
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
 * Night Driver: estrada noturna em primeira pessoa,
 * postes refletores, volante, acelerador e marchas,
 * pontos pela distancia contra o relogio. Original. */
#if defined(SG6)
#define C_POST   1
#define C_POST2  3
#define C_HOOD   3
#define C_CAR    0
#define C_STAR   1
#elif defined(MONO)
#define C_POST   0
#define C_POST2  0
#define C_HOOD   0
#define C_CAR    0
#define C_STAR   0
#else
#define C_POST   1
#define C_POST2  3
#define C_HOOD   3
#define C_CAR    0
#define C_STAR   1
#endif

#define ROWS 12
int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, crashes, track, start_track;
int speed, gear, player_pos, road_curve;
int time_frames, bonus_at, dist_acc;
int car_z, car_lane;
int paused, frame_no, invuln;
static char msg[28];
static int fire_prev, prev_input, update_counter;
static int sound_timer, last_fire_frame;
static int curve_target, curve_timer, curve_counter;
static int push_acc, hud_second, hud_score;
static unsigned int rng_state;
static int prev_lx[ROWS], prev_rx[ROWS], prev_pw[ROWS];
static int prev_car_x, prev_car_y, prev_car_w, prev_car_h;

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
static void tone_short(int period)
{
    ay_tone(0, period, 9);
    sound_timer = 3;
}
static void scat_num(char *buf, const char *pre, int v)
{
    char num[10];
    scat(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
}
static int gear_max(void)
{
    if (gear == 1) return 35;
    if (gear == 2) return 65;
    if (gear == 3) return 95;
    return 125;
}
static int road_half(void)
{
    int h = 58;
    int narrow;
    if (track == 2) h = 50;
    if (track == 3) h = 42;
    narrow = score / 500;
    if (narrow > 10) narrow = 10;
    return h - narrow;
}
static int track_time(void)
{
    if (track == 1) return 90;
    if (track == 2) return 75;
    return 60;
}
static int curve_max(void)
{
    if (track == 1) return 6;
    if (track == 2) return 8;
    return 10;
}

/* ---------------- desenho da estrada ---------------------------- */
static void clear_top(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 0; i < 64; i++)
        v[i] = 0;
#else
    rect(0, 0, 128, 24, C_BG);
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
    rect(0, 156, 128, 36, C_BG);
#endif
}
static void draw_sky(void)
{
    static const unsigned char star_x[14] = {
        6, 18, 31, 44, 57, 70, 83, 96, 109, 120,
        12, 50, 88, 114
    };
    static const unsigned char star_y[14] = {
        28, 36, 26, 40, 30, 38, 27, 41, 29, 35,
        42, 33, 39, 25
    };
    int i;
    for (i = 0; i < 14; i++)
        rect(star_x[i], star_y[i], 1, 1, C_STAR);
    rect(108, 26, 8, 8, C_POST);        /* lua */
    rect(110, 24, 4, 12, C_POST);
}
static void draw_hood(void)
{
    rect(54, 134, 20, 8, C_HOOD);
    rect(42, 142, 44, 14, C_HOOD);
    rect(44, 146, 6, 4, C_POST);        /* farois */
    rect(78, 146, 6, 4, C_POST);
}
static void erase_posts(void)
{
    int i;
    for (i = 0; i < ROWS; i++) {
        if (prev_pw[i] > 0) {
            int h = 2 + i / 3;
            rect(prev_lx[i], 48 + i * 8, prev_pw[i], h, C_BG);
            rect(prev_rx[i], 48 + i * 8, prev_pw[i], h, C_BG);
            prev_pw[i] = 0;
        }
    }
}
static void draw_posts(void)
{
    int i;
    erase_posts();
    for (i = 0; i < ROWS; i++) {
        int half = 5 + i * 4;
        int center = 64 - player_pos * (i + 3) / 40
                   + road_curve * i * i / 48;
        int w = 1;
        int h = 2 + i / 3;
        int lx, rx;
        if (i >= 6) w = 2;
        if (i >= 10) w = 3;
        lx = center - half;
        rx = center + half - w;
        prev_lx[i] = lx;
        prev_rx[i] = rx;
        prev_pw[i] = w;
        if (lx >= 0 && lx < 128)
            rect(lx, 48 + i * 8, w, h,
                 (i & 1) ? C_POST2 : C_POST);
        if (rx >= 0 && rx < 128)
            rect(rx, 48 + i * 8, w, h,
                 (i & 1) ? C_POST : C_POST2);
    }
}
static void erase_traffic(void)
{
    if (prev_car_w > 0) {
        rect(prev_car_x, prev_car_y - prev_car_h / 3,
             prev_car_w, prev_car_h + prev_car_h / 3, C_BG);
        prev_car_w = 0;
    }
}
static void draw_traffic(void)
{
    int w, h, cx, x, y;
    if (car_z < 0 || car_z > 100)
        return;
    w = 4 + (100 - car_z) / 4;
    h = w * 2 / 3;
    if (h < 3) h = 3;
    cx = 64 + (car_lane - player_pos) / 2
       + road_curve * (100 - car_z) / 40;
    x = cx - w / 2;
    y = 140 - h - car_z * car_z / 200;
    if (x < 0 || x >= 128)
        return;
    prev_car_x = x;
    prev_car_y = y;
    prev_car_w = w;
    prev_car_h = h;
    rect(x, y, w, h, C_CAR);
    rect(x + w / 4, y - h / 3, w / 2, h / 3, C_CAR);
    if (w >= 10) {
        rect(x + 1, y + h - 3, 3, 2, C_POST2);
        rect(x + w - 4, y + h - 3, 3, 2, C_POST2);
    }
}
static void draw_road(void)
{
    erase_traffic();
    draw_posts();
    draw_traffic();
    draw_hood();
}
static void draw_bottom(void)
{
    clear_bottom();
    if (msg[0])
        txt2(160, 39, msg);
    if (game_state == 2) {
        txt3(172, 42, "FOGO ACELERA SETAS GUIA",
             "FOGO ACELERA");
        txt3(182, 45, "CIMA BAIXO MARCHA P",
             "MARCHA P");
    }
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    scopy(buf, "PONTOS");
    scat_num(buf, " ", score);
    scat_num(buf, " TEMPO ", time_frames / 30);
    scopy(curto, "PTS");
    scat_num(curto, " ", score);
    scat_num(curto, " T", time_frames / 30);
    txt3(4, 0, buf, curto);
    scopy(buf, "PISTA");
    scat_num(buf, " ", track);
    scat_num(buf, " MARCHA ", gear);
    scat_num(buf, " VEL ", speed);
    scopy(curto, "P");
    scat_num(curto, "", track);
    scat_num(curto, " M", gear);
    scat_num(curto, " V", speed);
    txt3(14, 3, buf, curto);
    hud_second = time_frames / 30;
    hud_score = score;
}
static void draw_arena(void)
{
    int i;
    clear_screen();
    for (i = 0; i < ROWS; i++)
        prev_pw[i] = 0;
    prev_car_w = 0;
    draw_hud();
    draw_sky();
    draw_road();
    draw_bottom();
}

/* ---------------- telas ----------------------------------------- */
static void draw_title(void)
{
    char buf[40];
    int i;
    clear_screen();
    for (i = 0; i < ROWS; i++)
        prev_pw[i] = 0;
    prev_car_w = 0;
    big_title("NIGHT DRIVER");
    draw_sky();
    draw_road();
    clear_bottom();
    num_buf(buf, "PISTA ", start_track, "  D MUDA");
    txt3(160, 39, buf, "D PISTA");
    txt3(170, 42, "M FOGO JOGA  H AJUDA", "M FOGO H");
    txt3(180, 45, "SIGA OS POSTES!", "POSTES!");
}
static const char *help_lines[8] = {
    "ESTRADA SO NOS POSTES", "FOGO SEGURADO ACELERA",
    "SOLTAR DESACELERA", "SETAS GUIAM O CARRO",
    "CIMA BAIXO E MARCHA", "PONTOS PELA DISTANCIA",
    "META DA TEMPO EXTRA", "BATIDA PARA E CUSTA"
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
    big_title("FIM DA CORRIDA");
    num_buf(buf, "PONTOS ", score, "");
    txt2(60, 12, buf);
    scopy(buf, "PISTA ");
    num_to_str(num, track);
    scat(buf, num);
    scat(buf, "  BATIDAS ");
    num_to_str(num, crashes);
    scat(buf, num);
    txt3(76, 18, buf, buf);
    txt3(100, 27, "M FOGO CORRE DE NOVO", "M FOGO NOVO");
    txt3(114, 30, "X TITULO", "X TITULO");
}
static void spawn_car(void)
{
    int lane = (int)(rnd() % 3);
    car_z = 100;
    car_lane = lane == 0 ? -35 : lane == 1 ? 0 : 35;
}
static void setup_title(void)
{
    game_state = 0;
    track = start_track;
    score = 0;
    crashes = 0;
    speed = 0;
    gear = 1;
    player_pos = 0;
    road_curve = 3;
    curve_target = 3;
    time_frames = track_time() * 30;
    bonus_at = 350;
    dist_acc = 0;
    car_z = 45;
    car_lane = -25;
    paused = 0;
    scopy(msg, "");
    draw_title();
}
static void new_game(void)
{
    game_state = 2;
    track = start_track;
    score = 0;
    crashes = 0;
    speed = 0;
    gear = 1;
    player_pos = 0;
    road_curve = 0;
    curve_target = 0;
    curve_timer = 150;
    curve_counter = 0;
    push_acc = 0;
    time_frames = track_time() * 30;
    bonus_at = 350;
    dist_acc = 0;
    invuln = 0;
    paused = 0;
    rng_state = (unsigned int)(0x2F6EU + track * 7919);
    spawn_car();
    scopy(msg, "ACELERE!");
    mirror_score();
    draw_arena();
}

/* ---------------- regras ---------------------------------------- */
static void add_score(int pts)
{
    score += pts;
    mirror_score();
    if (score >= bonus_at) {
        bonus_at += 350;
        time_frames += 30 * 30;
        scopy(msg, "TEMPO EXTRA!");
        draw_bottom();
        sfx_enc();
    }
}
static void game_over(void)
{
    game_state = 3;
    ay_tone(1, 0, 0);
    draw_over();
}
static void crash(void)
{
    crashes++;
    speed = 0;
    gear = 1;
    player_pos = 0;
    invuln = 60;
    time_frames -= 5 * 30;
    if (time_frames < 1)
        time_frames = 1;
    spawn_car();
    scopy(msg, "BATIDA! -5S");
    sfx_doom();
    if (game_state == 2) {
        draw_arena();
    }
}
static void shift_gear(int delta)
{
    int g = gear + delta;
    if (g < 1 || g > 4)
        return;
    gear = g;
    tone_short(delta > 0 ? 160 : 240);
    draw_hud();
}
static void update_game(int input, int fire_held)
{
    int steer = 0;
    if (input & MOVE_LEFT) steer = -1;
    if (input & MOVE_RIGHT) steer = 1;
    if ((input & MOVE_UP) && !(prev_input & MOVE_UP))
        shift_gear(1);
    if ((input & MOVE_DOWN) && !(prev_input & MOVE_DOWN))
        shift_gear(-1);
    prev_input = input;
    if (fire_held) {
        if (speed < gear_max())
            speed += 3;
        if (speed > gear_max())
            speed = gear_max();
    } else {
        speed -= 4;
        if (speed < 0)
            speed = 0;
    }
    if (speed > gear_max()) {
        speed -= 2;
        if (speed < gear_max())
            speed = gear_max();
    }
    if (steer != 0 && speed > 0) {
        player_pos += steer * (2 + speed / 25);
    }
    /* a curva empurra o carro para fora */
    push_acc += road_curve * speed;
    player_pos -= push_acc / 600;
    push_acc %= 600;
    /* a estrada muda de curva com a distancia */
    curve_timer -= speed / 10 + 1;
    if (curve_timer <= 0) {
        int m = curve_max();
        curve_target = (int)(rnd() % (2 * m + 1)) - m;
        curve_timer = 120 + (int)(rnd() % 120);
    }
    curve_counter++;
    if (curve_counter >= 4) {
        curve_counter = 0;
        if (road_curve < curve_target)
            road_curve++;
        else if (road_curve > curve_target)
            road_curve--;
    }
    /* pontos pela distancia */
    dist_acc += speed;
    while (dist_acc >= 150) {
        dist_acc -= 150;
        add_score(1);
        if (game_state != 2)
            return;
    }
    /* trafego: aproxima se formos mais rapidos */
    if (speed > 25)
        car_z -= (speed - 25) / 9 + 1;
    else
        car_z += 1;
    if (car_z > 100)
        spawn_car();
    if (invuln > 0)
        invuln--;
    if (invuln == 0 && speed > 10) {
        int diff = player_pos - car_lane;
        if (diff < 0) diff = -diff;
        if (car_z <= 6 && diff < 18) {
            crash();
            return;
        }
        if (player_pos > road_half()
            || player_pos < -road_half()) {
            crash();
            return;
        }
    }
    if (car_z <= 0) {
        add_score(25);
        tone_short(110);
        spawn_car();
        if (game_state != 2)
            return;
    }
    draw_road();
    if (time_frames / 30 != hud_second || score != hud_score)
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
    game_state = 0;
    score = 0;
    crashes = 0;
    track = 1;
    start_track = 1;
    speed = 0;
    gear = 1;
    player_pos = 0;
    road_curve = 0;
    time_frames = 90 * 30;
    bonus_at = 350;
    dist_acc = 0;
    car_z = 100;
    car_lane = 0;
    paused = 0;
    frame_no = 0;
    fire_prev = 0;
    prev_input = 0;
    update_counter = 0;
    sound_timer = 0;
    last_fire_frame = -100;
    invuln = 0;
    curve_target = 0;
    curve_timer = 150;
    curve_counter = 0;
    push_acc = 0;
    hud_second = -1;
    hud_score = -1;
    rng_state = 0xACE1U;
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
        int input, fire_held, fire_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev)
            fire_edge = 1;
        fire_prev = fire_held;
        if (sound_timer > 0) {
            sound_timer--;
            if (sound_timer == 0)
                ay_tone(0, 0, 0);
        }
        if (!paused)
            frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_track++;
                if (start_track > 3)
                    start_track = 1;
                setup_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                new_game();
                fire_prev = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                new_game();
                fire_prev = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X' && !control_joystick_mode) {
                ay_tone(1, 0, 0);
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
            } else if (control_joystick_mode && fire_edge) {
                if (frame_no - last_fire_frame < 12) {
                    paused = paused ? 0 : 1;
                    scopy(msg, paused ? "PAUSA" : "");
                    draw_bottom();
                    last_fire_frame = -100;
                } else {
                    last_fire_frame = frame_no;
                }
            }
            if (game_state == 2 && !paused) {
                time_frames--;
                if (time_frames <= 0) {
                    time_frames = 0;
                    sfx_bad();
                    game_over();
                } else {
                    update_counter++;
                    if (update_counter >= 2) {
                        update_counter = 0;
                        update_game(input, fire_held);
                    }
                }
            }
            if (game_state == 2 && !paused && speed > 0)
                ay_tone(1, 420 - speed * 2, 6);
            else
                ay_tone(1, 0, 0);
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                setup_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'
                               || ev_char == '['))) {
                new_game();
                fire_prev = 1;
            }
        }
        frame_wait();
    }
    return 0;
}
