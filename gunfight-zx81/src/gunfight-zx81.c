/*
 * GUNFIGHT ZX81 MC-1000 - conversao
 * ---------------------------------
 * TROCA DECLARADA: o jogo pedido era Stargate, mas
 * nao se confirmou edicao ZX81 dele nas descricoes
 * publicas: Stargate (Williams/Vid Kidz, 1981), a
 * continuacao de Defender, saiu para arcade, IBM PC,
 * Apple II, Commodore 64, Atari 2600, NES, Amiga e
 * Atari ST (em varios casos como Defender II), sem
 * ZX81 nas listas de plataformas; no ZX81 o Defender
 * ja foi convertido neste conjunto (QS Defenda e
 * 3D Defender). No lugar entrou GUNFIGHT, da
 * Cassette Four de Michael Orwin (ZX81 16K, 1982,
 * oito jogos, sete em codigo de maquina): as resenhas
 * da epoca descrevem o duelo contra um pistoleiro
 * que e preciso matar num tiroteio, com dois cactos
 * e uma carroca que sobe e desce continuamente pela
 * tela como obstaculos, o computador rapido no saque
 * e opcao de um ou dois jogadores. Nao havia pasta
 * gunfight-zx81 entre os 172 jogos ja convertidos
 * (sequencias 01-43) nem entre os outros da
 * sequencia 44, conferido em
 * jogos-zx81-mc1000-github/repo/.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM foi baixada e nenhum codigo ou desenho
 * original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 44 do conjunto ZX 81 - MC 1000. Modo de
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
 * GUNFIGHT: duelo de cowboys. O jogador, a esquerda,
 * move-se e atira no rival a direita; dois cactos e
 * uma carroca que sobe e desce pelo meio da tela
 * bloqueiam as balas. Seis tiros por recarga; vence
 * quem acertar o outro cinco vezes. */
#if defined(SG6)
#define C_COWBOY 1
#define C_RIVAL  3
#define C_CACTUS 0
#define C_WAGON  2
#define C_GROUND 0
#define C_BULLET 1
#define C_EBULLET 3
#elif defined(MONO)
#define C_COWBOY 0
#define C_RIVAL  0
#define C_CACTUS 0
#define C_WAGON  0
#define C_GROUND 0
#define C_BULLET 0
#define C_EBULLET 0
#else
#define C_COWBOY 1
#define C_RIVAL  3
#define C_CACTUS 0
#define C_WAGON  1
#define C_GROUND 0
#define C_BULLET 1
#define C_EBULLET 3
#endif

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, level, start_level, paused, frame_no;
int player_x, player_y, enemy_x, enemy_y;
int hits_player, hits_enemy, shots_left, round_no;
int bullet_on, bullet_x, bullet_y;
int ebullet_on, ebullet_x, ebullet_y;
int wagon_y, reloading, won;
static int wagon_dir, wagon_tick, freeze_t;
static int fire_cool, enemy_cool, enemy_tick, reload_t;
static char msg[28];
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
    extern int sound_timer_g;
    sound_timer_g = 3;
}
int sound_timer_g;
int fire_prev_g;

/* ---------------- desenho -------------------------------------- */
static void clear_top(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 0; i < 96; i++)
        v[i] = 0;
#else
    rect(0, 0, 128, 28, C_BG);
#endif
}
static void clear_bottom(void)
{
#ifdef SG6
    unsigned char *v = (unsigned char *)0x8000;
    int i;
    for (i = 352; i < 512; i++)
        v[i] = 0;
#else
    rect(0, 160, 128, 32, C_BG);
#endif
}
static void draw_cowboy(int x, int y, int c, int flip)
{
    rect(x + 1, y, 9, 3, c);             /* chapeu */
    rect(x + 3, y - 3, 5, 3, c);
    rect(x + 3, y + 3, 5, 5, c);         /* cabeca */
    rect(x + 2, y + 8, 7, 9, c);         /* tronco */
    if (flip) {
        rect(x - 6, y + 9, 8, 3, c);     /* braco e revolver */
        rect(x - 8, y + 8, 3, 2, c);
    } else {
        rect(x + 9, y + 9, 8, 3, c);
        rect(x + 16, y + 8, 3, 2, c);
    }
    rect(x + 2, y + 17, 3, 8, c);        /* pernas */
    rect(x + 7, y + 17, 3, 8, c);
    rect(x + 1, y + 25, 5, 2, c);        /* botas */
    rect(x + 7, y + 25, 5, 2, c);
}
static void erase_cowboy(int x, int y)
{
    rect(x - 9, y - 4, 29, 32, C_BG);
}
static void draw_cactus(int x, int y)
{
    rect(x + 2, y, 3, 30, C_CACTUS);
    rect(x - 2, y + 8, 4, 3, C_CACTUS);
    rect(x - 2, y + 3, 3, 8, C_CACTUS);
    rect(x + 5, y + 14, 4, 3, C_CACTUS);
    rect(x + 6, y + 9, 3, 8, C_CACTUS);
}
static void draw_wagon(void)
{
    rect(58, wagon_y + 6, 16, 12, C_WAGON);   /* carroceria */
    rect(60, wagon_y, 12, 7, C_RIVAL);        /* cobertura */
    rect(59, wagon_y + 18, 5, 5, C_CACTUS);   /* rodas */
    rect(69, wagon_y + 18, 5, 5, C_CACTUS);
}
static void draw_obstacles(void)
{
    draw_cactus(44, 56);
    draw_cactus(80, 100);
    draw_wagon();
}
static void draw_arena(void)
{
    rect(0, 30, 128, 122, C_BG);
    rect(0, 152, 128, 4, C_GROUND);
    draw_obstacles();
    draw_cowboy(player_x, player_y, C_COWBOY, 0);
    draw_cowboy(enemy_x, enemy_y, C_RIVAL, 1);
}
static void draw_hud(void)
{
    char buf[40], curto[16];
    clear_top();
    scopy(buf, "VOCE ");
    scat_num(buf, "", hits_enemy);
    scat(buf, " X ");
    scat_num(buf, "", hits_player);
    scat(buf, " RIVAL");
    scopy(curto, "V");
    scat_num(curto, "", hits_enemy);
    scat(curto, " X ");
    scat_num(curto, "", hits_player);
    scat(curto, " R");
    txt3(2, 0, buf, curto);
    scopy(buf, "TIROS ");
    scat_num(buf, "", shots_left);
    scat(buf, " NIVEL ");
    scat_num(buf, "", level);
    scat(buf, " ROD ");
    scat_num(buf, "", round_no);
    scopy(curto, "T");
    scat_num(curto, "", shots_left);
    scat(curto, " N");
    scat_num(curto, "", level);
    txt3(14, 4, buf, curto);
}
static void draw_msg(void)
{
    clear_bottom();
    if (msg[0])
        txt2(164, 41, msg);
    txt3(178, 45, "5 ACERTOS VENCE O DUELO", "5 ACERTOS");
}
static void draw_all(void)
{
    draw_hud();
    draw_arena();
    draw_msg();
}

/* ---------------- telas ----------------------------------------- */
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("GUNFIGHT");
    txt3(16, 4, "DUELO NO OESTE", "DUELO OESTE");
    draw_arena();
    clear_bottom();
    num_buf(buf, "NIVEL ", start_level, "  D MUDA");
    txt3(162, 40, buf, "D NIVEL");
    txt3(174, 44, "M FOGO JOGA  H AJUDA", "M FOGO H");
    txt3(186, 44, "CUIDADO COM A CARROCA", "");
}
static const char *help_lines[8] = {
    "DUELO DE COWBOYS", "ATIRE NO RIVAL",
    "CACTOS PARAM BALAS", "A CARROCA TAMBEM",
    "SEIS TIROS E RECARGA", "5 ACERTOS VENCEM",
    "MOVA-SE PARA MIRAR", "NAO FIQUE PARADO"
};
static void draw_help(void)
{
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    for (i = 0; i < 8; i++)
        txt2(40 + i * 14, 6 + i * 4, help_lines[i]);
    txt2(168, 41, "M FOGO VOLTA");
}
static void draw_over(void)
{
    char buf[40];
    clear_screen();
    big_title(won ? "VITORIA" : "DERROTA");
    draw_arena();
    clear_bottom();
    num_buf(buf, "PONTOS ", score, "");
    txt2(162, 40, buf);
    scopy(buf, "ACERTOS ");
    scat_num(buf, "", hits_enemy);
    scat(buf, " X ");
    scat_num(buf, "", hits_player);
    txt3(174, 44, buf, "");
    txt3(186, 44, "M FOGO NOVO  X TITULO", "M NOVO X");
}

/* ---------------- regras ---------------------------------------- */
static void reset_positions(void)
{
    player_x = 10;
    player_y = 80;
    enemy_x = 104;
    enemy_y = 80;
    bullet_on = 0;
    ebullet_on = 0;
    wagon_y = 80;
    wagon_dir = 1;
    shots_left = 6;
    reloading = 0;
    reload_t = 0;
    fire_cool = 0;
    enemy_cool = 45;
}
static void setup_title(void)
{
    game_state = 0;
    level = start_level;
    score = 0;
    hits_player = 0;
    hits_enemy = 0;
    round_no = 1;
    paused = 0;
    won = 0;
    freeze_t = 0;
    reset_positions();
    scopy(msg, "");
    draw_title();
}
static void new_game(void)
{
    game_state = 2;
    level = start_level;
    score = 0;
    hits_player = 0;
    hits_enemy = 0;
    round_no = 1;
    paused = 0;
    won = 0;
    freeze_t = 0;
    rng_state = (unsigned int)(0x5EEDU + level * 7919);
    reset_positions();
    scopy(msg, "SAQUE!");
    mirror_score();
    draw_all();
}
static void game_over(int win)
{
    won = win;
    game_state = 3;
    if (win)
        score += 500;
    mirror_score();
    draw_over();
    if (win)
        sfx_fanfare();
    else
        sfx_doom();
}
static int overlap(int x, int y, int w, int h,
                   int ox, int oy, int ow, int oh)
{
    if (x + w <= ox) return 0;
    if (ox + ow <= x) return 0;
    if (y + h <= oy) return 0;
    if (oy + oh <= y) return 0;
    return 1;
}
static int bullet_blocked(int x, int y)
{
    if (overlap(x, y, 4, 2, 42, 56, 9, 30)) return 1;
    if (overlap(x, y, 4, 2, 78, 100, 9, 30)) return 1;
    if (overlap(x, y, 4, 2, 58, wagon_y, 16, 23)) return 1;
    return 0;
}
static void round_hit(int player_scored)
{
    bullet_on = 0;
    ebullet_on = 0;
    if (player_scored) {
        hits_enemy++;
        score += 100;
        scopy(msg, "ACERTOU O RIVAL!");
        sfx_enc();
    } else {
        hits_player++;
        scopy(msg, "VOCE CAIU!");
        sfx_bad();
    }
    mirror_score();
    if (hits_enemy >= 5) {
        game_over(1);
        return;
    }
    if (hits_player >= 5) {
        game_over(0);
        return;
    }
    round_no++;
    freeze_t = 45;
    reset_positions();
    draw_all();
}
static void player_fire(void)
{
    if (bullet_on || fire_cool > 0 || freeze_t > 0)
        return;
    if (shots_left <= 0) {
        tone_short(220);
        return;
    }
    shots_left--;
    bullet_on = 1;
    bullet_x = player_x + 19;
    bullet_y = player_y + 9;
    fire_cool = 12;
    tone_short(70);
    if (shots_left == 0) {
        reloading = 1;
        reload_t = 75;
        scopy(msg, "RECARREGANDO...");
        draw_msg();
    }
    draw_hud();
}
static void enemy_fire(void)
{
    ebullet_on = 1;
    ebullet_x = enemy_x - 12;
    ebullet_y = enemy_y + 9;
    enemy_cool = 85 - level * 15 + (int)(rnd() % 30);
    tone_short(110);
}
static void update_game(int input, int fire_edge)
{
    int ox, oy, dy;
    if (freeze_t > 0) {
        freeze_t--;
        if (freeze_t == 0) {
            scopy(msg, "SAQUE!");
            draw_msg();
        }
        return;
    }
    /* carroca sobe e desce pelo meio */
    wagon_tick++;
    if (wagon_tick >= 2) {
        wagon_tick = 0;
        rect(58, wagon_y, 16, 23, C_BG);
        wagon_y += wagon_dir;
        if (wagon_y >= 126) {
            wagon_y = 126;
            wagon_dir = -1;
        }
        if (wagon_y <= 36) {
            wagon_y = 36;
            wagon_dir = 1;
        }
        draw_wagon();
    }
    /* jogador */
    ox = player_x;
    oy = player_y;
    if (input & MOVE_UP) player_y -= 2;
    if (input & MOVE_DOWN) player_y += 2;
    if (input & MOVE_LEFT) player_x -= 2;
    if (input & MOVE_RIGHT) player_x += 2;
    if (player_y < 38) player_y = 38;
    if (player_y > 122) player_y = 122;
    if (player_x < 4) player_x = 4;
    if (player_x > 24) player_x = 24;
    if (ox != player_x || oy != player_y) {
        erase_cowboy(ox, oy);
        draw_cowboy(player_x, player_y, C_COWBOY, 0);
    }
    if (fire_cool > 0)
        fire_cool--;
    if (fire_edge)
        player_fire();
    if (reloading) {
        reload_t--;
        if (reload_t <= 0) {
            reloading = 0;
            shots_left = 6;
            scopy(msg, "RECARREGADO!");
            draw_hud();
            draw_msg();
        }
    }
    /* rival: persegue a altura do jogador e atira alinhado */
    oy = enemy_y;
    enemy_tick++;
    if (enemy_tick >= 5 - level) {
        enemy_tick = 0;
        if (bullet_on && level > 1
            && bullet_y > enemy_y - 4
            && bullet_y < enemy_y + 28
            && (rnd() % 100) < 35 + level * 15) {
            enemy_y += bullet_y < enemy_y + 12 ? 3 : -3;
        } else if (enemy_y < player_y) {
            enemy_y++;
        } else if (enemy_y > player_y) {
            enemy_y--;
        }
        if (enemy_y < 38) enemy_y = 38;
        if (enemy_y > 122) enemy_y = 122;
    }
    if (oy != enemy_y) {
        erase_cowboy(enemy_x, oy);
        draw_cowboy(enemy_x, enemy_y, C_RIVAL, 1);
    }
    if (enemy_cool > 0)
        enemy_cool--;
    dy = enemy_y - player_y;
    if (dy < 0) dy = -dy;
    if (!ebullet_on && enemy_cool <= 0 && dy <= 5)
        enemy_fire();
    /* balas */
    if (bullet_on) {
        rect(bullet_x, bullet_y, 4, 2, C_BG);
        bullet_x += 4;
        if (bullet_x > 124) {
            bullet_on = 0;
        } else if (overlap(bullet_x, bullet_y, 4, 2,
                           enemy_x, enemy_y, 11, 27)) {
            round_hit(1);
            return;
        } else if (bullet_blocked(bullet_x, bullet_y)) {
            bullet_on = 0;
            tone_short(180);
            draw_obstacles();
        } else {
            rect(bullet_x, bullet_y, 4, 2, C_BULLET);
        }
    }
    if (ebullet_on) {
        rect(ebullet_x, ebullet_y, 4, 2, C_BG);
        ebullet_x -= 4;
        if (ebullet_x < 0) {
            ebullet_on = 0;
        } else if (overlap(ebullet_x, ebullet_y, 4, 2,
                           player_x, player_y, 11, 27)) {
            round_hit(0);
            return;
        } else if (bullet_blocked(ebullet_x, ebullet_y)) {
            ebullet_on = 0;
            tone_short(180);
            draw_obstacles();
        } else {
            rect(ebullet_x, ebullet_y, 4, 2, C_EBULLET);
        }
    }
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
    level = 1;
    start_level = 1;
    paused = 0;
    frame_no = 0;
    hits_player = 0;
    hits_enemy = 0;
    round_no = 1;
    won = 0;
    freeze_t = 0;
    wagon_tick = 0;
    enemy_tick = 0;
    sound_timer_g = 0;
    rng_state = 0xACE1U;
    reset_positions();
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
        static int combo_prev;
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
                game_over(0);
            } else if (ev_char == 'P'
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "SAQUE!");
                draw_msg();
            } else if (combo && !combo_prev) {
                paused = paused ? 0 : 1;
                scopy(msg, paused ? "PAUSA" : "SAQUE!");
                draw_msg();
            }
            combo_prev = combo;
            if (game_state == 2 && !paused)
                update_game(input, fire_edge);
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
