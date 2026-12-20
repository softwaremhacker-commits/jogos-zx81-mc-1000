/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 54
 * era TARGET RENEGADE, mas nao se confirmou edicao
 * ZX81 dele em descricoes publicas: Target: Renegade
 * (Imagine/Ocean, 1988) consta para ZX Spectrum,
 * Commodore 64, Amstrad CPC e NES, sem ZX81 nas
 * listas de plataformas. Por isso esta conversao e
 * de outro classico ZX81 confirmado e ainda nao
 * convertido no conjunto (conferido contra os slugs
 * do repositorio do conjunto e as pastas ja criadas
 * da sequencia 54, sem repetir os 212 anteriores nem
 * os outros pedidos da sequencia 54 -- Renegade,
 * Double Dragon e Final Fight): ZOMBIES.
 *
 * ZOMBIES ZX81 -> CCE MC-1000
 * ----------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Zombies consta como jogo ZX81 16K da Artic
 * Computing (1981) nas listas publicas de software
 * ZX81, e o anuncio da Silversoft descreve a regra
 * central: escapar dos zumbis comedores de gente
 * levando-os aos pocos ("leading them into the
 * pits"). Recriacao original, escrita do zero em C
 * (z88dk, +mc1000), a partir dessa descricao: arena
 * de cemiterio com pocos e lapides, zumbis que
 * perseguem o jogador e caem nos pocos, ondas
 * crescentes. Nenhuma ROM foi baixada e nenhum
 * codigo, texto, desenho ou som de edicao alguma
 * foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 54 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (jogador,
 * zumbis e HUD so redesenham quando mudam), quem
 * comeca escolhe teclado/joystick (Q e baixo do
 * joystick 1). Tres versoes: CG6 colorida (128x192,
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48,
 * $80=$60; A/S global, sem misturar texto com blocos,
 * placar em letras de bloco; EMU1000 nao renderiza
 * SG6). BSS abaixo de $4000 (16 KB). Sem soma de
 * comparacoes booleanas.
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
#define C_BG     4
#define C_TXT    1
#define C_TUFT   0
#define C_TOMB   1
#define C_PIT    2
#define C_RIM    3
#define C_FACE   1
#define C_HAT    3
#define C_BODY   2
#define C_ZHEAD  0
#define C_ZSHIRT 3
#define C_EYE    3
#define C_PANEL  4
#define C_PTXT   1
#define C_CROSS  4
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_TUFT   0
#define C_TOMB   0
#define C_PIT    0
#define C_RIM    1
#define C_FACE   0
#define C_HAT    0
#define C_BODY   0
#define C_ZHEAD  0
#define C_ZSHIRT 0
#define C_EYE    1
#define C_PANEL  0
#define C_PTXT   1
#define C_CROSS  1
#define BG_BYTE  0xFF
#else
#define C_BG     0
#define C_TXT    1
#define C_TUFT   1
#define C_TOMB   1
#define C_PIT    2
#define C_RIM    3
#define C_FACE   1
#define C_HAT    3
#define C_BODY   2
#define C_ZHEAD  2
#define C_ZSHIRT 3
#define C_EYE    3
#define C_PANEL  3
#define C_PTXT   1
#define C_CROSS  0
#define BG_BYTE  0xAA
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

static const unsigned char font[44][5] = {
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,4,2,1,1},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/\\";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

#ifndef SG6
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
 * Y5 (0xDF): M=02   Y4 (0xEF): espaco=08.
 * Matriz completa p/ teclas de evento: linha r pelo
 * latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco) /
 * 01234567 / 89:;,-./ */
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
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0xDF) & 0x02) {         /* M = cavar */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = cavar */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;  /* 6 */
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

static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* zumbi no poco */
    {128,5,96,5,64,5,48,12},            /* onda limpa */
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
    mini_centered(1, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 4, s, C_TXT, 2);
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

/* ---------------- o jogo ----------------------------------------
 * ZOMBIES: arena de cemiterio 16x22 celulas. Os
 * zumbis perseguem o jogador em linha quase reta e
 * caem nos pocos (100 pontos); o jogador tambem cai
 * se pisar num poco e morre se um zumbi alcanca-lo.
 * Limpar a onda (todos nos pocos) traz onda maior e
 * mais rapida, com bonus. Adaptacoes declaradas:
 * lapides como obstaculos, pa com 3 cavadas por onda
 * (fogo cava um poco a frente), 3 vidas, vida extra
 * a cada 5000 pontos e nivel D 0 a 2. */
#define COLS 16
#define ROWS 22
#define ARENA_Y 16
#define MAXZ 12
#define CELL_EMPTY 0
#define CELL_PIT   1
#define CELL_TOMB  2

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int lives, wave, zombies_left, kills, deaths;
int digs_left, digs_used, waves_cleared;
int player_x, player_y, facing_x, facing_y;
int paused, frame_no, invuln, pit_count;
int pit0_x, pit0_y;
unsigned char grid[COLS * ROWS];
int zombie_x[MAXZ];
int zombie_y[MAXZ];
int zombie_alive[MAXZ];
static int zprev_x[MAXZ];
static int zprev_y[MAXZ];
static int prev_px, prev_py, prev_leg;
static int sfx_timer, msg_timer, hud_dirty, anim;
static int fire_prev_u, seed_counter;
static unsigned int rng_state, next_extra;
static char msg[32];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void add_score(int n)
{
    if (n > 0) {
        score += (unsigned int)n;
        if (score > 65000U) score = 65000U;
        if (score >= next_extra) {
            next_extra += 5000U;
            lives++;
            sfx_ok();
        }
    }
    mirror_score();
    hud_dirty = 1;
}
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}
static void set_msg(const char *s)
{
    scopy(msg, s);
    msg_timer = 150;
    hud_dirty = 1;
}
static int cell_x_of(int x) { return clampi(x >> 3, 0, COLS - 1); }
static int cell_y_of(int y)
{
    return clampi((y - ARENA_Y) >> 3, 0, ROWS - 1);
}
static int grid_at(int cx, int cy)
{
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return CELL_TOMB;
    return grid[cy * COLS + cx];
}

#ifndef SG6
static void fast_text(int x, int y, const char *s,
                      unsigned char c)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++) {
            col = 0;
            while (col < 3) {
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (col == 0 ? 4
                                       : col == 1 ? 2 : 1)))
                        col++;
                    rect(x + start, y + r, col - start, 1, c);
                } else {
                    col++;
                }
            }
        }
        x += 4;
    }
}
#endif

static void draw_hud(void)
{
    char buf[40];
    char num[10];
    rect(0, 0, 128, 16, C_PANEL);
#ifdef SG6
    num_buf(buf, "PTS", (int)score, " V");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " O");
    num_to_str(num, wave); scat(buf, num);
    scat(buf, " Z");
    num_to_str(num, zombies_left); scat(buf, num);
    mini_text(0, 0, buf, C_PTXT);
#else
    num_buf(buf, "PTS ", (int)score, " VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " ONDA ");
    num_to_str(num, wave); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    if (msg_timer > 0) {
        fast_text(2, 10, msg, C_PTXT);
    } else {
        num_buf(buf, "ZUMBIS ", zombies_left, " PAS ");
        num_to_str(num, digs_left); scat(buf, num);
        fast_text(2, 10, buf, C_PTXT);
    }
#endif
    hud_dirty = 0;
}

static void draw_cell(int cx, int cy)
{
    int x = cx * 8;
    int y = ARENA_Y + cy * 8;
    int v = grid_at(cx, cy);
    rect(x, y, 8, 8, C_BG);
    if (v == CELL_PIT) {
        rect(x + 1, y + 1, 6, 6, C_PIT);
        rect(x, y, 8, 1, C_RIM);
        rect(x, y + 7, 8, 1, C_RIM);
        rect(x, y, 1, 8, C_RIM);
        rect(x + 7, y, 1, 8, C_RIM);
        rect(x + 3, y + 3, 2, 2, C_RIM);
    } else if (v == CELL_TOMB) {
        rect(x + 2, y + 1, 4, 7, C_TOMB);
        rect(x + 1, y + 7, 6, 1, C_TOMB);
        rect(x + 3, y + 2, 2, 4, C_CROSS);
        rect(x + 2, y + 3, 4, 1, C_CROSS);
    } else {
        int t = cx * 7 + cy * 13;
        if (t % 5 == 0) {
            rect(x + 2, y + 5, 1, 2, C_TUFT);
            rect(x + 5, y + 4, 1, 3, C_TUFT);
        }
    }
}

static void erase_box(int x, int y, int w, int h)
{
    int cx0 = cell_x_of(x);
    int cx1 = cell_x_of(x + w - 1);
    int cy0 = cell_y_of(y);
    int cy1 = cell_y_of(y + h - 1);
    int cx, cy;
    if (y < ARENA_Y)
        cy0 = 0;
    for (cy = cy0; cy <= cy1; cy++)
        for (cx = cx0; cx <= cx1; cx++)
            draw_cell(cx, cy);
}

static void draw_player_at(int x, int y, int leg)
{
    rect(x - 4, y - 6, 9, 2, C_HAT);
    rect(x - 2, y - 8, 5, 2, C_HAT);
    rect(x - 2, y - 4, 5, 4, C_FACE);
    rect(x - 1, y - 3, 1, 1, C_EYE);
    rect(x + 1, y - 3, 1, 1, C_EYE);
    rect(x - 3, y, 7, 4, C_BODY);
    if (facing_x > 0)
        rect(x + 4, y + 1, 3, 2, C_FACE);
    else if (facing_x < 0)
        rect(x - 7, y + 1, 3, 2, C_FACE);
    if (leg) {
        rect(x - 3, y + 4, 3, 3, C_HAT);
        rect(x + 1, y + 4, 3, 3, C_HAT);
    } else {
        rect(x - 1, y + 4, 3, 3, C_HAT);
    }
}

static void draw_zombie_at(int x, int y, int phase)
{
    int arm = player_x >= x ? 1 : -1;
    rect(x - 3, y - 6, 7, 5, C_ZHEAD);
    rect(x - 2, y - 4, 1, 1, C_EYE);
    rect(x + 1, y - 4, 1, 1, C_EYE);
    rect(x - 1, y - 2, 3, 1, C_EYE);
    rect(x - 3, y - 1, 7, 5, C_ZSHIRT);
    if (arm > 0) {
        rect(x + 4, y, 4, 2, C_ZHEAD);
    } else {
        rect(x - 8, y, 4, 2, C_ZHEAD);
    }
    if (phase & 1) {
        rect(x - 3, y + 4, 3, 3, C_BODY);
        rect(x + 1, y + 4, 3, 3, C_BODY);
    } else {
        rect(x - 1, y + 4, 3, 3, C_BODY);
    }
}

static void draw_entities(void)
{
    int i;
    int leg = (anim >> 2) & 1;
    if (player_x != prev_px || player_y != prev_py
        || leg != prev_leg) {
        if (prev_px > -30)
            erase_box(prev_px - 8, prev_py - 9, 17, 17);
        draw_player_at(player_x, player_y, leg);
        prev_px = player_x;
        prev_py = player_y;
        prev_leg = leg;
    }
    for (i = 0; i < MAXZ; i++) {
        int zx, zy;
        if (!zombie_alive[i])
            continue;
        zx = zombie_x[i];
        zy = zombie_y[i];
        if (zx != zprev_x[i] || zy != zprev_y[i]
            || (anim & 7) == 0) {
            if (zprev_x[i] > -30)
                erase_box(zprev_x[i] - 9, zprev_y[i] - 7,
                          18, 15);
            draw_zombie_at(zx, zy, (anim >> 3) + i);
            zprev_x[i] = zx;
            zprev_y[i] = zy;
        }
    }
    /* jogador por cima se um zumbi apagou parte dele */
    if (game_state == 2)
        draw_player_at(player_x, player_y, leg);
}

static void draw_arena(void)
{
    int cx, cy, i;
    clear_screen();
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    draw_hud();
    prev_px = -40;
    prev_py = -40;
    prev_leg = -1;
    for (i = 0; i < MAXZ; i++) {
        zprev_x[i] = -40;
        zprev_y[i] = -40;
    }
    draw_entities();
}

static void draw_title_scene(void)
{
    int i;
    rect(0, 104, 128, 48, C_BG);
    for (i = 0; i < 3; i++) {
        int x = 6 + i * 52;
        rect(x, 118 + (i % 2) * 8, 8, 16, C_TOMB);
        rect(x + 3, 122 + (i % 2) * 8, 2, 8, C_CROSS);
        rect(x + 1, 125 + (i % 2) * 8, 6, 2, C_CROSS);
    }
    rect(52, 140, 24, 8, C_PIT);
    rect(52, 140, 24, 2, C_RIM);
    rect(52, 146, 24, 2, C_RIM);
    facing_x = 1;
    facing_y = 0;
    player_x = 34;
    player_y = 132;
    draw_player_at(34, 132, 0);
    draw_zombie_at(88, 130, 1);
    draw_zombie_at(100, 142, 0);
}
static void draw_title(void)
{
    char buf[40];
    char buf2[20];
    clear_screen();
    big_title("ZOMBIES");
    txt3(30, 7, "FUJA DOS ZUMBIS", "FUJA DELES");
    txt3(44, 11, "LEVE-OS AOS POCOS", "AOS POCOS");
    num_buf(buf, "NIVEL ", start_skill, " - D MUDA");
    num_buf(buf2, "NIVEL ", start_skill, " D MUDA");
    txt3(58, 15, buf, buf2);
    txt3(72, 19, "M COMECA NO TECLADO", "M TECLADO");
    txt3(82, 23, "FOGO COMECA NO JOYSTICK", "FOGO JOYSTICK");
#ifndef SG6
    txt2(94, 30, "H AJUDA");
#endif
    draw_title_scene();
#ifdef SG6
    rect(0, 158, 128, 34, C_BG);
    mini_centered(40, "PREPARADO POR");
    mini_centered(44, "MARCELO C SILVA");
    sg_plot_el(62, 46, C_TXT);
#elif defined(MONO)
    rect(0, 152, 128, 40, C_BG);
    draw_text_xy(38, 162, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 172, "MARCELO COELHO SILVA", 0, 1);
    rect(103, 176, 2, 2, 0);
#else
    rect(0, 152, 128, 40, 2);
    txt2(162, 40, "PREPARADO POR");
    txt3(172, 44, "MARCELO COELHO SILVA", "MARCELO C SILVA");
    rect(103, 176, 2, 2, C_TXT);
#endif
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt3(40, 8, "5 8 7 6 OU SETAS MOVEM", "5 8 7 6 MOVEM");
    txt3(56, 12, "M OU FOGO CAVA POCO", "FOGO CAVA POCO");
    txt3(72, 16, "3 PAS POR ONDA", "3 PAS POR ONDA");
    txt3(88, 20, "ZUMBI NO POCO: 100", "ZUMBI 100 PTS");
    txt3(104, 24, "NAO PISE NO POCO", "NAO PISE NELE");
    txt3(120, 28, "LAPIDE BARRA O CAMINHO", "LAPIDE BARRA");
    txt3(136, 32, "LIMPE A ONDA TODA", "LIMPE A ONDA");
    txt3(156, 38, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

static void place_zombies(void)
{
    int i, tries;
    for (i = 0; i < MAXZ; i++) {
        if (!zombie_alive[i])
            continue;
        for (tries = 0; tries < 40; tries++) {
            int edge = (int)(rnd() % 4);
            int x, y;
            if (edge == 0) {
                x = 8 + (int)(rnd() % 112);
                y = 24;
            } else if (edge == 1) {
                x = 8 + (int)(rnd() % 112);
                y = 184;
            } else if (edge == 2) {
                x = 8;
                y = 24 + (int)(rnd() % 160);
            } else {
                x = 120;
                y = 24 + (int)(rnd() % 160);
            }
            if (iabs(x - player_x) + iabs(y - player_y) < 56)
                continue;
            if (grid_at(cell_x_of(x), cell_y_of(y)) != CELL_EMPTY)
                continue;
            zombie_x[i] = x;
            zombie_y[i] = y;
            break;
        }
    }
}

static void generate_wave(void)
{
    int i, cx, cy, tries, want;
    for (i = 0; i < COLS * ROWS; i++)
        grid[i] = CELL_EMPTY;
    player_x = 68;
    player_y = 164;
    facing_x = 1;
    facing_y = 0;
    pit_count = 0;
    pit0_x = -1;
    pit0_y = -1;
    want = 7 + wave;
    if (want > 14) want = 14;
    for (i = 0; i < want; i++) {
        for (tries = 0; tries < 60; tries++) {
            cx = (int)(rnd() % COLS);
            cy = (int)(rnd() % ROWS);
            if (iabs(cx - 8) <= 1 && iabs(cy - 18) <= 1)
                continue;
            if (grid_at(cx, cy) != CELL_EMPTY)
                continue;
            grid[cy * COLS + cx] = CELL_PIT;
            if (pit0_x < 0) {
                pit0_x = cx;
                pit0_y = cy;
            }
            pit_count++;
            break;
        }
    }
    want = 8 + wave;
    if (want > 16) want = 16;
    for (i = 0; i < want; i++) {
        for (tries = 0; tries < 60; tries++) {
            cx = (int)(rnd() % COLS);
            cy = (int)(rnd() % ROWS);
            if (iabs(cx - 8) <= 1 && iabs(cy - 18) <= 1)
                continue;
            if (grid_at(cx, cy) != CELL_EMPTY)
                continue;
            grid[cy * COLS + cx] = CELL_TOMB;
            break;
        }
    }
    want = 4 + wave + skill;
    if (want > MAXZ) want = MAXZ;
    zombies_left = want;
    for (i = 0; i < MAXZ; i++) {
        zombie_alive[i] = i < want ? 1 : 0;
        zombie_x[i] = 8;
        zombie_y[i] = 24;
    }
    place_zombies();
    digs_left = 3;
    invuln = 60;
    fire_prev_u = 1;
    hud_dirty = 1;
    draw_arena();
}

static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    score = 0;
    next_extra = 5000U;
    mirror_score();
    skill = start_skill;
    lives = 3;
    wave = 1;
    kills = 0;
    deaths = 0;
    digs_used = 0;
    waves_cleared = 0;
    paused = 0;
    anim = 0;
    set_msg("LEVE OS ZUMBIS AOS POCOS");
    game_state = 2;
    generate_wave();
}

static void end_game(const char *why)
{
    char buf[40];
    char num[10];
    game_state = 3;
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    txt2(44, 10, why);
    num_buf(buf, "PTS ", (int)score, " ONDA ");
    num_to_str(num, wave); scat(buf, num);
    txt2(64, 16, buf);
    num_buf(buf, "ZUMBIS ", kills, " MORTES ");
    num_to_str(num, deaths); scat(buf, num);
    txt2(80, 21, buf);
    txt3(104, 27, "M OU FOGO JOGA DE NOVO", "M JOGA DE NOVO");
    txt3(120, 32, "X VOLTA AO TITULO", "X TITULO");
    sfx_doom();
}
static void to_title(void)
{
    game_state = 0;
    paused = 0;
    draw_title();
}
static void die(const char *why)
{
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        end_game(why);
        return;
    }
    set_msg(why);
    player_x = 68;
    player_y = 164;
    facing_x = 1;
    facing_y = 0;
    place_zombies();
    invuln = 90;
    fire_prev_u = 1;
    hud_dirty = 1;
    draw_arena();
}

static int blocked_tomb(int x, int y)
{
    if (grid_at(cell_x_of(x - 3), cell_y_of(y - 4)) == CELL_TOMB)
        return 1;
    if (grid_at(cell_x_of(x + 3), cell_y_of(y - 4)) == CELL_TOMB)
        return 1;
    if (grid_at(cell_x_of(x - 3), cell_y_of(y + 5)) == CELL_TOMB)
        return 1;
    if (grid_at(cell_x_of(x + 3), cell_y_of(y + 5)) == CELL_TOMB)
        return 1;
    return 0;
}

static void dig_pit(void)
{
    int cx = cell_x_of(player_x) + facing_x;
    int cy = cell_y_of(player_y) + facing_y;
    if (digs_left <= 0) {
        set_msg("SEM PAS NESTA ONDA");
        sfx_bad();
        return;
    }
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS) {
        sfx_bad();
        return;
    }
    if (grid_at(cx, cy) != CELL_EMPTY) {
        set_msg("NAO DA PARA CAVAR AI");
        sfx_bad();
        return;
    }
    grid[cy * COLS + cx] = CELL_PIT;
    pit_count++;
    digs_left--;
    digs_used++;
    draw_cell(cx, cy);
    set_msg("POCO CAVADO");
    blip(96);
    hud_dirty = 1;
}

static void update_game(int input, int fire_held)
{
    int i, nx, ny, period;
    anim++;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            hud_dirty = 1;
    }
    if (invuln > 0)
        invuln--;

    /* jogador */
    nx = player_x;
    ny = player_y;
    if (input & MOVE_LEFT) {
        nx -= 2;
        facing_x = -1;
        facing_y = 0;
    }
    if (input & MOVE_RIGHT) {
        nx += 2;
        facing_x = 1;
        facing_y = 0;
    }
    nx = clampi(nx, 5, 123);
    if (!blocked_tomb(nx, player_y))
        player_x = nx;
    ny = player_y;
    if (input & MOVE_UP) {
        ny -= 2;
        facing_y = -1;
        facing_x = 0;
    }
    if (input & MOVE_DOWN) {
        ny += 2;
        facing_y = 1;
        facing_x = 0;
    }
    ny = clampi(ny, 23, 186);
    if (!blocked_tomb(player_x, ny))
        player_y = ny;

    if (fire_held && !fire_prev_u)
        dig_pit();
    fire_prev_u = fire_held;

    if (grid_at(cell_x_of(player_x), cell_y_of(player_y))
        == CELL_PIT) {
        die("CAIU NO POCO");
        return;
    }

    /* zumbis: perseguem, lapide desvia, poco nao */
    period = 4 - skill - wave / 3;
    if (period < 2) period = 2;
    for (i = 0; i < MAXZ; i++) {
        int zx, zy, dx, dy, mx, my;
        if (!zombie_alive[i])
            continue;
        if (((frame_no + i) % period) == 0) {
            zx = zombie_x[i];
            zy = zombie_y[i];
            dx = player_x - zx;
            dy = player_y - zy;
            mx = 0;
            my = 0;
            if (iabs(dx) >= iabs(dy)) {
                mx = dx > 0 ? 2 : -2;
                if (dx == 0) mx = 0;
            } else {
                my = dy > 0 ? 2 : -2;
                if (dy == 0) my = 0;
            }
            nx = clampi(zx + mx, 5, 123);
            ny = clampi(zy + my, 23, 186);
            if (grid_at(cell_x_of(nx), cell_y_of(ny))
                == CELL_TOMB) {
                /* tenta o outro eixo */
                mx = 0;
                my = 0;
                if (iabs(dx) >= iabs(dy)) {
                    my = dy > 0 ? 2 : -2;
                    if (dy == 0) my = 2;
                } else {
                    mx = dx > 0 ? 2 : -2;
                    if (dx == 0) mx = 2;
                }
                nx = clampi(zx + mx, 5, 123);
                ny = clampi(zy + my, 23, 186);
                if (grid_at(cell_x_of(nx), cell_y_of(ny))
                    == CELL_TOMB) {
                    nx = zx;
                    ny = zy;
                }
            }
            zombie_x[i] = nx;
            zombie_y[i] = ny;
        }
        if (grid_at(cell_x_of(zombie_x[i]),
                    cell_y_of(zombie_y[i])) == CELL_PIT) {
            zombie_alive[i] = 0;
            zombies_left--;
            kills++;
            if (zprev_x[i] > -30)
                erase_box(zprev_x[i] - 9, zprev_y[i] - 7,
                          18, 15);
            zprev_x[i] = -40;
            add_score(100);
            set_msg("ZUMBI NO POCO +100");
            sfx_enc();
            if (zombies_left <= 0) {
                waves_cleared++;
                add_score(200 + wave * 50);
                wave++;
                sfx_fanfare();
                set_msg("ONDA LIMPA");
                generate_wave();
                return;
            }
            continue;
        }
        if (invuln == 0
            && iabs(zombie_x[i] - player_x) < 6
            && iabs(zombie_y[i] - player_y) < 7) {
            die("O ZUMBI PEGOU VOCE");
            return;
        }
    }

    draw_entities();
    if (hud_dirty)
        draw_hud();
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
    skill = 0;
    start_skill = 0;
    lives = 3;
    wave = 1;
    zombies_left = 0;
    kills = 0;
    deaths = 0;
    digs_left = 3;
    digs_used = 0;
    waves_cleared = 0;
    player_x = 68;
    player_y = 164;
    facing_x = 1;
    facing_y = 0;
    paused = 0;
    frame_no = 0;
    invuln = 0;
    pit_count = 0;
    pit0_x = -1;
    pit0_y = -1;
    for (i = 0; i < COLS * ROWS; i++)
        grid[i] = 0;
    for (i = 0; i < MAXZ; i++) {
        zombie_x[i] = 8;
        zombie_y[i] = 24;
        zombie_alive[i] = 0;
        zprev_x[i] = -40;
        zprev_y[i] = -40;
    }
    prev_px = -40;
    prev_py = -40;
    prev_leg = -1;
    sfx_timer = 0;
    msg_timer = 0;
    hud_dirty = 0;
    anim = 0;
    fire_prev_u = 0;
    seed_counter = 0;
    rng_state = 0xACE1U;
    next_extra = 5000U;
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
    draw_title();
    for (;;) {
        int input, fire_held, fire_edge;
        static int fire_prev_g;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (!paused)
            frame_no++;
        if (sfx_timer > 0) {
            sfx_timer--;
            if (sfx_timer == 0) {
                ay_tone(0, 0, 0);
                ay_noise(16, 0);
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_skill++;
                if (start_skill > 2)
                    start_skill = 0;
                draw_title();
                blip(192);
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_game();
                fire_prev_g = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused)
                    txt2(60, 14, "PAUSA");
                else
                    draw_arena();
            } else if (!paused) {
                update_game(input, fire_held);
            }
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'))) {
                start_game();
                fire_prev_g = 1;
            }
        }
        frame_wait();
    }
    return 0;
}
