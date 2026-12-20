/*
 * 3D SKELETON MAZE ZX81 -> CCE MC-1000
 * ------------------------------------
 * TROCA DECLARADA: o titulo pedido foi Resident
 * Evil, mas nao se confirmou edicao ZX81 nas
 * descricoes publicas consultadas: Resident Evil
 * e o survival horror da Capcom (1996, PlayStation)
 * e as ligacoes com o ZX81 sao historicas (o
 * 3D Monster Maze do ZX81 e citado como ancestral
 * do genero), sem edicao ZX81 do jogo. Escolheu-se
 * outro titulo ZX81 confirmado e ainda nao
 * convertido, no mesmo clima de horror: 3D
 * SKELETON MAZE (Bukster Games, 2020, cassette
 * Cronosoft; catalogado como ZX81 16K, 2021).
 * Descricoes publicas o listam entre os programas
 * ZX81 compativeis com a interface de cor Chroma 81
 * e nas bases de jogos ZX81 da Cronosoft; pelo
 * titulo e pelo genero consagrado no ZX81, e um
 * labirinto 3D em primeira pessoa perseguido por
 * um esqueleto, a procura da saida. Recriacao
 * original, escrita do zero em C (z88dk, +mc1000),
 * a partir dessa descricao. Nenhuma ROM foi baixada
 * e nenhum codigo, texto, desenho ou som de edicao
 * alguma foi copiado. Adaptacoes declaradas:
 * labirinto 15x15 gerado, vista pseudo-3D de 5
 * casas, esqueleto que caca por caminho mais curto
 * a cada acao, mensagens de proximidade, pontos
 * por passo com ele perto, lanterna de clarao que
 * o atordoa, vidas, niveis sucessivos e placar sao
 * desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 64 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (a vista so
 * e redesenhada quando posicao/direcao/esqueleto
 * mudam, mais HUD quando muda), quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). Tres
 * versoes: CG6 colorida (128x192, CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * $80=$9E) e blocos SG6 (-DSG6, 64x48, $80=$60; A/S
 * global, sem misturar texto com blocos, placar em
 * letras de bloco; EMU1000 nao renderiza SG6). BSS
 * abaixo de $4000 (16 KB). Sem soma de comparacoes
 * booleanas.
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
#define C_STAR   1
#define C_DRONE   3
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   1
#define C_SHIP2    3
#define C_GOLD   1
#define C_GROUND  0
#define C_FLAME 3
#define C_EYE    4
#define C_PANEL  4
#define C_PTXT   1
#define C_DARK  4
#define C_LAND   0
#define C_DETAIL 1
#define C_HILL   1
#define C_WATER  2
#define C_ENEMY  1
#define C_WAVE   1
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_STAR   0
#define C_DRONE   0
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   0
#define C_SHIP2    0
#define C_GOLD   0
#define C_GROUND  0
#define C_FLAME 0
#define C_EYE    1
#define C_PANEL  0
#define C_PTXT   1
#define C_DARK  1
#define C_LAND   0
#define C_DETAIL 0
#define C_HILL   1
#define C_WATER  0
#define C_ENEMY  1
#define C_WAVE   1
#define BG_BYTE  0xFF
#else
#define C_BG     2
#define C_TXT    1
#define C_STAR   1
#define C_DRONE   3
#define C_BOMB    0
#define C_DRONE2    1
#define C_SHIP   1
#define C_SHIP2    3
#define C_GOLD   1
#define C_GROUND  0
#define C_FLAME 3
#define C_EYE    2
#define C_PANEL  3
#define C_PTXT   1
#define C_DARK  2
#define C_LAND   0
#define C_DETAIL 1
#define C_HILL   1
#define C_WATER  2
#define C_ENEMY  1
#define C_WAVE   1
#define BG_BYTE  0xAA
#endif

#define C_WALLC C_DRONE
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
    if (scan_line(0xDF) & 0x02) {         /* M = atira */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = atira */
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
 * 3D SKELETON MAZE (Bukster Games/Cronosoft, ZX81
 * 16K): labirinto em primeira pessoa, um esqueleto
 * cacando e uma saida a encontrar. Frente/tras
 * andam, esquerda/direita viram; a cada acao o
 * esqueleto da um passo pelo caminho mais curto
 * (mais rapido nos niveis altos). Mensagem avisa a
 * proximidade; passo com ele perto vale pontos.
 * M/fogo dispara o clarao da lanterna: se o
 * esqueleto estiver a vista, fica atordoado por
 * algumas acoes. Alcancar a saida fecha o nivel
 * com bonus e abre outro labirinto; ser pego custa
 * uma vida. Sem soma de comparacoes booleanas. */
#define MW 15
#define MH 15
int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int level, lives, px, py, dir, steps, flashes, stun;
int skx, sky, exit_x, exit_y, dist_skel, won, frame_no;
unsigned char maze[MW * MH];    /* 1 parede 0 passagem */
static unsigned char bfs_dist[MW * MH];
static unsigned char bfs_queue[MW * MH];
static int prev_input, hud_dirty, view_dirty, msg_timer, sfx_timer;
static int seed_counter, action_count;
static unsigned int rng_state;
static char msg[28];
static const signed char DX[4] = {0, 1, 0, -1};
static const signed char DY[4] = {-1, 0, 1, 0};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void refresh_score(void)
{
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
    msg_timer = 300;
    hud_dirty = 1;
}
#ifndef SG6
#define fast_text(x,y,s,c) draw_text_xy(x,y,s,c,1)
#endif

static int is_wall(int x, int y)
{
    if (x < 0 || y < 0 || x >= MW || y >= MH)
        return 1;
    return maze[y * MW + x] != 0;
}

/* distancia por caminho (BFS) a partir do jogador */
static void compute_dist(void)
{
    int i, head, tail, cur, cx, cy, d, nx, ny;
    for (i = 0; i < MW * MH; i++)
        bfs_dist[i] = 255;
    head = 0; tail = 0;
    bfs_dist[py * MW + px] = 0;
    bfs_queue[tail++] = (unsigned char)(py * MW + px);
    while (head < tail) {
        cur = bfs_queue[head++];
        cx = cur % MW; cy = cur / MW;
        for (d = 0; d < 4; d++) {
            nx = cx + DX[d]; ny = cy + DY[d];
            if (!is_wall(nx, ny)
                && bfs_dist[ny * MW + nx] == 255) {
                bfs_dist[ny * MW + nx] =
                    (unsigned char)(bfs_dist[cur] + 1);
                bfs_queue[tail++] =
                    (unsigned char)(ny * MW + nx);
            }
        }
    }
    dist_skel = bfs_dist[sky * MW + skx];
}

static void proximity_msg(void)
{
    if (stun > 0)
        set_msg("ESQUELETO ATORDOADO");
    else if (dist_skel > 8)
        set_msg("ESQUELETO LONGE");
    else if (dist_skel > 5)
        set_msg("ELE PROCURA VOCE");
    else if (dist_skel > 3)
        set_msg("ELE ESTA PERTO");
    else if (dist_skel > 1)
        set_msg("CORRA - ELE VEM AI");
    else
        set_msg("ELE ESTA AO SEU LADO");
}

/* quadros da vista pseudo-3D, profundidade 0..4 */
static const unsigned char FR_X[5] = {4, 20, 34, 44, 52};
static const unsigned char FR_Y[5] = {28, 42, 54, 64, 72};
static const unsigned char FR_W[5] = {120, 88, 60, 40, 24};
static const unsigned char FR_H[5] = {120, 92, 68, 48, 32};

static void draw_skeleton_at(int cx, int cy, int s)
{
    /* esqueleto de frente - desenho proprio */
    int w = s, h = s * 2;
    rect(cx - w / 2, cy - h / 2, w, h / 3, C_TXT);
    rect(cx - w / 3, cy - h / 2 + h / 6, w / 4, h / 8, C_EYE);
    rect(cx + w / 8, cy - h / 2 + h / 6, w / 4, h / 8, C_EYE);
    rect(cx - 1, cy - h / 6, 2, h / 8, C_EYE);
    rect(cx - w / 3, cy - h / 8, w * 2 / 3, 2, C_EYE);
    rect(cx - 2, cy, 4, h / 3, C_TXT);
    rect(cx - w / 2, cy + h / 12, w, 2, C_TXT);
    rect(cx - w / 3, cy + h / 6, w * 2 / 3, 2, C_TXT);
    rect(cx - w / 2 - 2, cy - h / 12, 3, h / 3, C_TXT);
    rect(cx + w / 2 - 1, cy - h / 12, 3, h / 3, C_TXT);
    rect(cx - w / 3, cy + h / 3, 3, h / 6, C_TXT);
    rect(cx + w / 3 - 3, cy + h / 3, 3, h / 6, C_TXT);
}

static void draw_view(void)
{
    int d, cx, cy, lx, ly, rx, ry, fx, fy;
    int ldir = (dir + 3) & 3, rdir = (dir + 1) & 3;
    int seen_skel = 0, seen_exit = 0, skel_d = 0, exit_d = 0;
    /* fundo: teto escuro, chao */
#ifdef SG6
    rect(0, 24, 128, 128, 4);
    rect(0, 108, 128, 44, 2);
#elif defined(MONO)
    rect(0, 24, 128, 128, 1);
    rect(0, 108, 128, 44, 0);
#else
    rect(0, 24, 128, 84, 2);
    rect(0, 108, 128, 44, 0);
#endif
    for (d = 4; d >= 0; d--) {
        cx = px + DX[dir] * d;
        cy = py + DY[dir] * d;
        if (is_wall(cx, cy))
            continue;
        lx = cx + DX[ldir]; ly = cy + DY[ldir];
        rx = cx + DX[rdir]; ry = cy + DY[rdir];
        fx = cx + DX[dir]; fy = cy + DY[dir];
        if (d < 4) {
            /* parede lateral ou abertura */
            if (is_wall(lx, ly)) {
                rect(FR_X[d], FR_Y[d],
                     FR_X[d + 1] - FR_X[d], FR_H[d],
                     (d & 1) ? C_LAND : C_HILL);
                rect(FR_X[d], FR_Y[d] + FR_H[d] / 3,
                     FR_X[d + 1] - FR_X[d], 2, C_DETAIL);
                rect(FR_X[d], FR_Y[d] + FR_H[d] * 2 / 3,
                     FR_X[d + 1] - FR_X[d], 2, C_DETAIL);
            }
            if (is_wall(rx, ry)) {
                rect(FR_X[d + 1] + FR_W[d + 1], FR_Y[d],
                     FR_X[d] + FR_W[d]
                     - FR_X[d + 1] - FR_W[d + 1], FR_H[d],
                     (d & 1) ? C_HILL : C_LAND);
                rect(FR_X[d + 1] + FR_W[d + 1],
                     FR_Y[d] + FR_H[d] / 3,
                     FR_X[d] + FR_W[d]
                     - FR_X[d + 1] - FR_W[d + 1], 2, C_DETAIL);
                rect(FR_X[d + 1] + FR_W[d + 1],
                     FR_Y[d] + FR_H[d] * 2 / 3,
                     FR_X[d] + FR_W[d]
                     - FR_X[d + 1] - FR_W[d + 1], 2, C_DETAIL);
            }
            if (is_wall(fx, fy)) {
                rect(FR_X[d + 1], FR_Y[d + 1],
                     FR_W[d + 1], FR_H[d + 1], C_WALLC);
                rect(FR_X[d + 1], FR_Y[d + 1] + FR_H[d + 1] / 3,
                     FR_W[d + 1], 2, C_DETAIL);
                rect(FR_X[d + 1],
                     FR_Y[d + 1] + FR_H[d + 1] * 2 / 3,
                     FR_W[d + 1], 2, C_DETAIL);
                rect(FR_X[d + 1] + FR_W[d + 1] / 2 - 1,
                     FR_Y[d + 1], 2, FR_H[d + 1], C_DETAIL);
            }
        }
    }
    /* linha de visada: saida e esqueleto ate 4 casas */
    for (d = 1; d <= 4; d++) {
        cx = px + DX[dir] * d;
        cy = py + DY[dir] * d;
        if (is_wall(cx, cy))
            break;
        if (cx == exit_x && cy == exit_y) {
            seen_exit = 1; exit_d = d;
        }
        if (cx == skx && cy == sky) {
            seen_skel = 1; skel_d = d;
        }
    }
    if (seen_exit) {
        int s = 44 - exit_d * 8;
        rect(64 - s / 2, 88 - s, s, s * 2, C_GOLD);
        rect(64 - s / 2 + 3, 88 - s + 3, s - 6, s * 2 - 3,
             C_BG);
        draw_text_xy(64 - 6, 80, "SAIDA", C_TXT, 1);
    }
    if (seen_skel) {
        int s = 36 - skel_d * 6;
        if (s < 8) s = 8;
        draw_skeleton_at(64, 92, s);
    }
    view_dirty = 0;
}

static void draw_hud(void)
{
    char buf[48];
    char num[10];
    rect(0, 0, 128, 24, C_PANEL);
#ifndef SG6
    rect(0, 152, 128, 40, C_PANEL);
#endif
#ifdef SG6
    num_buf(buf, "NIV", level, " VID");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " P");
    num_to_str(num, (int)score); scat(buf, num);
    mini_text(1, 1, buf, C_PTXT);
    num_buf(buf, "LAN", flashes, " DIST");
    num_to_str(num, dist_skel); scat(buf, num);
    mini_text(1, 45, buf, C_PTXT);
#else
    num_buf(buf, "NIVEL ", level, " VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " PONTOS ");
    num_to_str(num, (int)score); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    num_buf(buf, "LANTERNA ", flashes, " PASSOS ");
    num_to_str(num, steps); scat(buf, num);
    scat(buf, " DIST ");
    num_to_str(num, dist_skel); scat(buf, num);
    fast_text(2, 13, buf, C_PTXT);
    if (msg_timer > 0)
        fast_text(2, 158, msg, C_PTXT);
    else
        fast_text(2, 158, "ACHE A SAIDA", C_PTXT);
    fast_text(2, 170, "FRENTE TRAS VIRA M CLARAO",
              C_PTXT);
    /* bussola */
    fast_text(104, 158,
              dir == 0 ? "NORTE" : dir == 1 ? "LESTE"
              : dir == 2 ? "SUL" : "OESTE", C_GOLD);
#endif
    hud_dirty = 0;
}

static void draw_field(void)
{
    clear_screen();
    draw_hud();
    draw_view();
}

static void draw_title(void)
{
    char buf[40];
    int i;
    clear_screen();
#ifdef SG6
    mini_centered(1, "3D SKELETON");
    mini_centered(5, "MAZE");
#else
    big_title("3D SKELETON");
    draw_line(1, "MAZE", C_TXT);
#endif
    for (i = 0; i < 24; i++)
        rect((i * 37) % 124, 36 + (i * 53) % 30, 2, 2,
             C_STAR);
#ifdef SG6
    draw_skeleton_at(64, 58, 20);
#else
    draw_skeleton_at(64, 84, 30);
#endif
    txt2(112, 25, "ACHE A SAIDA");
    txt2(122, 29, "O ESQUELETO CACA");
    num_buf(buf, "HABILIDADE ", start_skill, " - D MUDA");
    txt2(134, 33, buf);
    txt2(144, 37, "M COMECA");
#ifndef SG6
    txt2(154, 40, "FOGO COMECA NO JOYSTICK");
    txt2(164, 42, "H AJUDA");
#endif
#ifdef SG6
    mini_centered(41, "PREPARADO POR");
    mini_centered(45, "MARCELO C SILVA");
#elif defined(MONO)
    rect(0, 192 - 16, 128, 16, C_BG);
    draw_text_xy(38, 178, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 186, "MARCELO COELHO SILVA", 0, 1);
#else
    rect(0, 192 - 16, 128, 16, 3);
    txt2(178, 44, "PREPARADO POR");
    txt2(186, 46, "MARCELO COELHO SILVA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt2(36, 7, "7 FRENTE 6 TRAS");
    txt2(48, 11, "5 E 8 VIRAM");
    txt2(60, 15, "ACHE A SAIDA DO");
    txt2(72, 19, "LABIRINTO 3D");
    txt2(84, 23, "O ESQUELETO CACA");
    txt2(96, 27, "A CADA ACAO SUA");
    txt2(108, 31, "M CLARAO ATORDOA");
    txt2(120, 35, "SE ELE ESTIVER A VISTA");
    txt2(132, 39, "PASSO PERTO DELE");
    txt2(144, 42, "VALE PONTOS");
}

static void end_game(const char *why)
{
    char buf[48];
    char num[10];
    game_state = 3;
    clear_screen();
    draw_line(0, "O ESQUELETO PEGOU", C_TXT);
    draw_skeleton_at(64, 70, 28);
    txt2(104, 25, why);
    num_buf(buf, "NIVEL ", level, " PONTOS ");
    num_to_str(num, (int)score); scat(buf, num);
    txt2(116, 29, buf);
    num_buf(buf, "PASSOS ", steps, "");
    txt2(128, 33, buf);
    txt2(144, 37, "M JOGA DE NOVO");
    txt2(156, 41, "X VOLTA AO TITULO");
    sfx_doom();
}

static void to_title(void)
{
    game_state = 0;
    draw_title();
}

/* labirinto por escavacao recursiva iterativa */
static void gen_maze(void)
{
    int i, x, y, sp, cur, d, tries, nx, ny;
    static unsigned char stack[64];
    for (i = 0; i < MW * MH; i++)
        maze[i] = 1;
    sp = 0;
    maze[1 * MW + 1] = 0;
    stack[sp++] = (unsigned char)(1 * MW + 1);
    while (sp > 0) {
        cur = stack[sp - 1];
        x = cur % MW; y = cur / MW;
        tries = 0;
        while (tries < 8) {
            d = (int)(rnd() & 3);
            nx = x + DX[d] * 2;
            ny = y + DY[d] * 2;
            tries++;
            if (nx > 0 && ny > 0 && nx < MW - 1
                && ny < MH - 1 && maze[ny * MW + nx]) {
                maze[(y + DY[d]) * MW + x + DX[d]] = 0;
                maze[ny * MW + nx] = 0;
                if (sp < 64)
                    stack[sp++] =
                        (unsigned char)(ny * MW + nx);
                break;
            }
        }
        if (tries >= 8)
            sp--;
    }
    /* corredores garantidos: coluna inicial e topo */
    for (y = 1; y < MH - 1; y++)
        maze[y * MW + 1] = 0;
    for (x = 1; x < MW - 1; x++)
        maze[1 * MW + x] = 0;
    /* alguns atalhos */
    for (i = 0; i < 10; i++) {
        x = 1 + (int)(rnd() % (MW - 2));
        y = 1 + (int)(rnd() % (MH - 2));
        maze[y * MW + x] = 0;
    }
}

static void new_level(void)
{
    gen_maze();
    px = 1; py = MH - 2; dir = 0;
    exit_x = MW - 2; exit_y = 1;
    skx = MW - 2; sky = MH - 2;
    maze[exit_y * MW + exit_x] = 0;
    maze[sky * MW + skx] = 0;
    stun = 0;
    action_count = 0;
    compute_dist();
    proximity_msg();
    view_dirty = 1;
    draw_field();
}

static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    skill = start_skill;
    score = 0;
    level = 1;
    lives = 3;
    steps = 0;
    flashes = 6 - skill;
    if (flashes < 2) flashes = 2;
    won = 0;
    prev_input = 0;
    game_state = 2;
    refresh_score();
    new_level();
}

static void caught(void)
{
    lives--;
    sfx_doom();
    if (lives <= 0) {
        won = 0;
        end_game("SEM VIDAS");
        return;
    }
    set_msg("PEGO - FUJA DE NOVO");
    px = 1; py = MH - 2; dir = 0;
    skx = MW - 2; sky = MH - 2;
    stun = 3;
    compute_dist();
    view_dirty = 1;
    hud_dirty = 1;
}

static void skeleton_step(void)
{
    int d, nx, ny, best, bx, by;
    if (stun > 0) {
        stun--;
        return;
    }
    compute_dist();
    best = bfs_dist[sky * MW + skx];
    bx = skx; by = sky;
    for (d = 0; d < 4; d++) {
        nx = skx + DX[d]; ny = sky + DY[d];
        if (!is_wall(nx, ny)
            && bfs_dist[ny * MW + nx] < best) {
            best = bfs_dist[ny * MW + nx];
            bx = nx; by = ny;
        }
    }
    skx = bx; sky = by;
    view_dirty = 1;
}

static void after_action(void)
{
    int extra;
    if (game_state != 2)
        return;
    if (px == skx && py == sky) {
        caught();
        return;
    }
    action_count++;
    skeleton_step();
    /* niveis altos/habilidade: passo extra as vezes */
    extra = 0;
    if (level + skill >= 6 && (action_count & 1) == 0)
        extra = 1;
    if (level + skill >= 9)
        extra = 1;
    if (extra && game_state == 2)
        skeleton_step();
    if (px == skx && py == sky) {
        caught();
        return;
    }
    compute_dist();
    proximity_msg();
    if (dist_skel <= 3 && stun == 0)
        blip(320);
    view_dirty = 1;
    hud_dirty = 1;
}

static void do_flash(void)
{
    int d, cx, cy, seen;
    if (flashes <= 0) {
        set_msg("LANTERNA SEM CARGA");
        sfx_bad();
        return;
    }
    flashes--;
    seen = 0;
    for (d = 1; d <= 4; d++) {
        cx = px + DX[dir] * d;
        cy = py + DY[dir] * d;
        if (is_wall(cx, cy))
            break;
        if (cx == skx && cy == sky)
            seen = 1;
    }
    rect(0, 24, 128, 128, C_GOLD);
    if (seen) {
        stun = 4;
        score += 50;
        set_msg("CLARAO - ATORDOADO");
        sfx_enc();
        refresh_score();
    } else {
        set_msg("CLARAO NO VAZIO");
        blip(160);
    }
    view_dirty = 1;
    hud_dirty = 1;
    after_action();
}

static void update_game(int input, int fire_edge)
{
    int edge = input & ~prev_input;
    int acted = 0, nx, ny;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) hud_dirty = 1;
    }
    if (edge & MOVE_UP) {
        nx = px + DX[dir]; ny = py + DY[dir];
        if (!is_wall(nx, ny)) {
            px = nx; py = ny; steps++; acted = 1;
            blip(220);
        } else {
            set_msg("PAREDE");
            sfx_bad();
        }
    } else if (edge & MOVE_DOWN) {
        nx = px - DX[dir]; ny = py - DY[dir];
        if (!is_wall(nx, ny)) {
            px = nx; py = ny; steps++; acted = 1;
            blip(260);
        } else {
            set_msg("PAREDE ATRAS");
            sfx_bad();
        }
    } else if (edge & MOVE_LEFT) {
        dir = (dir + 3) & 3; acted = 1;
        blip(200);
    } else if (edge & MOVE_RIGHT) {
        dir = (dir + 1) & 3; acted = 1;
        blip(180);
    }
    if (acted && game_state == 2) {
        if (px == exit_x && py == exit_y) {
            int bonus = 500 + flashes * 50 + lives * 100;
            score += (unsigned int)bonus;
            level++;
            won = 1;
            if (flashes < 6) flashes++;
            set_msg("SAIDA - OUTRO LABIRINTO");
            sfx_fanfare();
            refresh_score();
            new_level();
            return;
        }
        compute_dist();
        if (dist_skel <= 4) {
            score += 5;
            refresh_score();
        }
        after_action();
    }
    if (fire_edge && game_state == 2)
        do_flash();
    if (game_state == 2 && view_dirty)
        draw_view();
    if (game_state == 2 && hud_dirty)
        draw_hud();
}

static void gaming_mode_init(void);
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
    skill = 1;
    start_skill = 1;
    level = 1;
    lives = 3;
    px = 1; py = MH - 2; dir = 0;
    steps = 0; flashes = 5; stun = 0;
    skx = MW - 2; sky = MH - 2;
    exit_x = MW - 2; exit_y = 1;
    dist_skel = 99; won = 0; frame_no = 0;
    prev_input = 0; hud_dirty = 0; view_dirty = 0;
    msg_timer = 0; sfx_timer = 0;
    seed_counter = 0; action_count = 0;
    rng_state = 0xACE1U;
    for (i = 0; i < MW * MH; i++)
        maze[i] = 1;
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
                if (start_skill > 5)
                    start_skill = 1;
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
            }
            if (game_state == 2)
                update_game(input, fire_edge);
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
