/*
 * THE ORACLE'S CAVE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * SUBSTITUTO DECLARADO: Pengo nao teve edicao ZX81 (o
 * arcade da Sega, 1982, foi portado para Atari 2600/5200/
 * 8-bit, Commodore 64 e Game Gear; no Spectrum houve
 * clones como Freez'Bees/Pengy, sem edicao ZX81 do Pengo
 * em descricao publica). No lugar entra um classico ZX81
 * confirmado e ainda nao convertido: The Oracle's Cave
 * (Doric Computer Services, ZX81, 1981; refeito depois
 * para Spectrum/C64). Recriacao original, escrita do zero
 * em C (z88dk, +mc1000), das descricoes publicas: o
 * aventureiro esta preso na entrada da caverna do Oraculo;
 * para sair precisa juntar pelo menos 40 de tesouro,
 * derrotar o monstro escolhido da missao (gigante, aranha,
 * dragao ou cavaleiro), recuperar o tesouro que ele guarda
 * e por fim derrotar o Oraculo, dentro de cinco dias, com
 * energia, ferimentos, armas e descanso. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som do original foi
 * copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 27 do conjunto ZX 81 - MC 1000. Padrao da
 * sequencia 26 (space-panic): modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick. Tres versoes: CG6 colorida (128x192,
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48, $80=$60;
 * A/S global, sem misturar texto com blocos; EMU1000 nao
 * renderiza SG6). BSS abaixo de $4000 (16 KB).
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

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   1
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define C_LINE 3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_MON   0
#define C_ACC    0
#define C_TREAS    0
#define C_DANGER   0
#define BG_BYTE   0xFF
#define C_LINE 0
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   1
#define C_ACC    1
#define C_TREAS    1
#define C_DANGER   3
#define BG_BYTE   0xAA
#define C_LINE 1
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
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    input_down_held = 0;
    if (y1 & 0x04) {                     /* Q / joystick desce */
        input |= MOVE_DOWN;
        input_down_held = 1;
    }
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xFE) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xDF) & 0x20) input |= MOVE_DOWN;  /* 6 */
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

/* ---------------- o jogo ----------------------------------------
 * Caverna de 4 niveis em grade 16x20. Missao escolhida no
 * titulo: gigante, aranha, dragao ou cavaleiro (nivel 3).
 * Para desselar o Oraculo (nivel 4): tesouro >= 40 E o
 * tesouro da missao recuperado. Derrotado o Oraculo, a
 * saida abre. Energia 12, ferimentos matam aos 8, armas
 * sobem com espadas, descanso (R) recupera energia e cura
 * 1 ferimento custando 1 hora; limite de 5 dias. */
#define COLS 16
#define ROWS 20
#define GY0 16
#define MAX_M 8

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int level, lives, score, hi_score;
int px, py, facing, paused;
int energy, wounds, weapons, treasure;
int quest, quest_done, oracle_dead, won;
int kills, deaths, completed, games, frame_no;
int day, hour, clock_frames, monsters_alive;
int rests, attacks, pickups;
static int hud_dirty, sound_timer, atk_cool, msg_id, msg_timer;
static int last_cell, mon_timer;
static unsigned int rng_state;
unsigned char cave[COLS * ROWS];
static int taken_mask[4];
int quest_dropped;
unsigned char mx[MAX_M], my[MAX_M], malive[MAX_M], mkind[MAX_M];
unsigned char mhp[MAX_M], mcool[MAX_M];

static const signed char dir_x[4] = {1, -1, 0, 0};
static const signed char dir_y[4] = {0, 0, -1, 1};
static const char *quest_name[4] = {
    "GIGANTE", "ARANHA", "DRAGAO", "CAVALEIRO"
};
static const unsigned char quest_hp[4] = {12, 6, 10, 9};
static const char *msg_text[8] = {
    "", "TESOURO!", "COMIDA: ENERGIA", "ESPADA: ARMA +2",
    "ORACULO SELADO", "FERIDO!", "DESCANSOU 1H",
    "TESOURO DA MISSAO!"
};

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
    if (score > hi_score)
        hi_score = score;
}

static void add_score(int n)
{
    score += n;
    mirror_score();
    hud_dirty = 1;
}

static void set_msg(int id)
{
    msg_id = id;
    msg_timer = 90;
    hud_dirty = 1;
}

static int pcx(void) { return px / 8; }
static int pcy(void) { return (py - GY0) / 8; }

static unsigned char cell_at(int lv, int x, int y)
{
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS)
        return 1;
    (void)lv;
    return cave[y * COLS + x];
}

static void set_cell(int lv, int x, int y, unsigned char v)
{
    (void)lv;
    cave[y * COLS + x] = v;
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
#endif

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    int i;
    for (i = 0; i < 32; i++)
        ((volatile unsigned char *)0x8000)[i] = 0;
    for (i = 0; i < 32; i++)
        ((volatile unsigned char *)0x8000)[448 + i] = 0;
    scopy(buf, "P"); num_to_str(num, score); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "T"); num_to_str(num, treasure); scat(buf, num);
    mini_text(28, 0, buf, C_TXT);
    scopy(buf, "D"); num_to_str(num, day); scat(buf, num);
    mini_text(48, 0, buf, C_TXT);
    scopy(buf, "E"); num_to_str(num, energy); scat(buf, num);
    scat(buf, " F"); num_to_str(num, wounds); scat(buf, num);
    scat(buf, " A"); num_to_str(num, weapons); scat(buf, num);
    mini_text(1, 45, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    rect(0, 176, 128, 16, C_BG);
    scopy(buf, "PTS "); num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "TES "); num_to_str(num, treasure);
    scat(buf, num); scat(buf, "/40");
    draw_text_xy(52, 2, buf, C_TXT, 1);
    scopy(buf, "DIA "); num_to_str(num, day); scat(buf, num);
    draw_text_xy(96, 2, buf, C_TXT, 1);
    scopy(buf, "ENE "); num_to_str(num, energy); scat(buf, num);
    scat(buf, " FER "); num_to_str(num, wounds); scat(buf, num);
    scat(buf, " ARM "); num_to_str(num, weapons); scat(buf, num);
    draw_text_xy(2, 178, buf, C_TXT, 1);
    if (msg_timer > 0)
        draw_text_xy(2, 186, msg_text[msg_id], C_TXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_cell(int x, int y)
{
    int gx = x * 8, gy = GY0 + y * 8;
    unsigned char c = cell_at(level, x, y);
    rect(gx, gy, 8, 8, C_BG);
    if (c == 1) {                              /* parede */
        rect(gx, gy, 8, 8, C_WALL);
#ifndef SG6
        rect(gx + 1, gy + 1, 2, 2, C_BG);
        rect(gx + 5, gy + 5, 2, 2, C_BG);
#endif
    } else if (c == 2) {                       /* tesouro */
        rect(gx + 3, gy + 1, 2, 2, C_TREAS);
        rect(gx + 2, gy + 3, 4, 2, C_TREAS);
        rect(gx + 3, gy + 5, 2, 2, C_TREAS);
    } else if (c == 3) {                       /* comida */
        rect(gx + 2, gy + 3, 4, 3, C_PLAYER);
        rect(gx + 3, gy + 1, 2, 2, C_DANGER);
    } else if (c == 4) {                       /* espada */
        rect(gx + 3, gy + 1, 2, 5, C_TXT);
        rect(gx + 1, gy + 5, 6, 1, C_TREAS);
    } else if (c == 5 || c == 6) {             /* escadas */
        int i;
        for (i = 0; i < 3; i++)
            rect(gx + 1 + i * 2, gy + 2 + i * 2, 6 - i * 2, 1,
                 C_ACC);
        if (c == 5)
            rect(gx + 3, gy + 6, 2, 2, C_TXT);
    } else if (c == 7) {                       /* saida */
        rect(gx + 1, gy, 6, 8, oracle_dead ? C_PLAYER : C_WALL);
        rect(gx + 3, gy + 2, 2, 6, C_BG);
    } else if (c == 8) {                       /* tesouro missao */
        rect(gx + 2, gy + 2, 4, 4, C_TREAS);
        rect(gx + 3, gy + 3, 2, 2, C_DANGER);
    }
}

static unsigned char mon_color(int i)
{
#ifdef MONO
    (void)i;
    return C_MON;
#else
    if (mkind[i] == 10) return 3;              /* Oraculo vermelho */
    if (mkind[i] == 9) return 1;               /* missao amarelo */
    return 0;                                  /* comum verde */
#endif
}

static void draw_monster(int i)
{
    int gx = mx[i] * 8, gy = GY0 + my[i] * 8;
    unsigned char c = mon_color(i);
    int wob = (frame_no >> 3) & 1;
    rect(gx + 1, gy + 1 + wob, 6, 5, c);
    rect(gx + 2, gy + 3 + wob, 1, 1, C_BG);
    rect(gx + 5, gy + 3 + wob, 1, 1, C_BG);
    rect(gx + 1, gy + 6, 2, 2, c);
    rect(gx + 5, gy + 6, 2, 2, c);
    if (mkind[i] >= 9)                         /* chifres/coroa */
        rect(gx + 1, gy, 6, 1, C_TREAS);
}

static void draw_player(void)
{
    rect(px - 2, py - 4, 5, 3, C_TREAS);       /* chapeu */
    rect(px - 2, py - 1, 5, 4, C_PLAYER);      /* corpo */
    rect(px - 2, py + 3, 2, 2, C_PLAYER);
    rect(px + 1, py + 3, 2, 2, C_PLAYER);
    rect(px + dir_x[facing] * 4 - 1, py + dir_y[facing] * 4 - 1,
         2, 2, C_TXT);                         /* arma a frente */
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAX_M; i++)
        if (malive[i])
            draw_monster(i);
    draw_player();
}

/* desenho incremental: repoe as celulas da area e as
 * entidades proximas, sem redesenhar a caverna inteira */
static void erase_area(int x, int y, int w, int h)
{
    int cx, cy, i;
    int x0 = x / 8, x1 = (x + w) / 8;
    int y0 = (y - GY0) / 8, y1 = (y + h - GY0) / 8;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= COLS) x1 = COLS - 1;
    if (y1 >= ROWS) y1 = ROWS - 1;
    for (cy = y0; cy <= y1; cy++)
        for (cx = x0; cx <= x1; cx++)
            draw_cell(cx, cy);
    for (i = 0; i < MAX_M; i++)
        if (malive[i] && mx[i] * 8 - x > -12
            && mx[i] * 8 - x < w + 12
            && GY0 + my[i] * 8 - y > -12
            && GY0 + my[i] * 8 - y < h + 12)
            draw_monster(i);
    if (px - x > -12 && px - x < w + 12
        && py - y > -12 && py - y < h + 12)
        draw_player();
}

static void draw_scene(void)
{
    int x, y;
    clear_screen();
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            draw_cell(x, y);
    draw_hud();
    draw_entities();
}

static int count_monsters(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_M; i++)
        if (malive[i])
            n++;
    monsters_alive = n;
    return n;
}

static const unsigned char item_x[6] = {3, 12, 6, 13, 2, 11};
static const unsigned char item_y[6] = {2, 3, 7, 8, 12, 17};

static int item_slot(int lv, int x, int y)
{
    int i;
    for (i = 0; i < 6; i++)
        if ((item_x[i] + lv - 1) % 14 + 1 == x && item_y[i] == y)
            return i;
    if (x == 7 && y == 3) return 6;
    if (x == 4 && y == 13) return 7;
    if (lv == 2 && x == 8 && y == 17) return 8;
    return -1;
}

static void mark_taken(int x, int y)
{
    int slot = item_slot(level, x, y);
    if (slot >= 0)
        taken_mask[level - 1] |= 1 << slot;
}

static void init_level(int lv)
{
    int x, y, i;
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++) {
            unsigned char v = 0;
            if (x == 0 || x == COLS - 1 || y == 0
                || y == ROWS - 1)
                v = 1;
            if ((x % 4) == 0 && (y % 4) == 0 && x > 0 && y > 0)
                v = 1;
            if ((y == 5 || y == 10 || y == 15) && x >= 2
                && x <= 13) {
                int gap = 3 + ((lv * 3 + y) % 10);
                if (x != gap)
                    v = 1;
            }
            set_cell(lv, x, y, v);
        }
    for (i = 0; i < 6; i++)
        if (!(taken_mask[lv - 1] & (1 << i)))
            set_cell(lv, (item_x[i] + lv - 1) % 14 + 1,
                     item_y[i], 2);
    if (!(taken_mask[lv - 1] & 64))
        set_cell(lv, 7, 3, 3);
    if (!(taken_mask[lv - 1] & 128))
        set_cell(lv, 4, 13, 3);
    if (lv == 2 && !(taken_mask[lv - 1] & 256))
        set_cell(lv, 8, 17, 4);
    if (lv < 4)
        set_cell(lv, 14, 18, 5);
    if (lv > 1)
        set_cell(lv, 1, 1, 6);
    if (lv == 4)
        set_cell(lv, 14, 2, 7);
    set_cell(lv, 2, 1, 0);
    set_cell(lv, 1, 2, 0);
    if (lv == 1)
        set_cell(lv, 1, 1, 0);
    if (lv == 3 && quest_dropped && !quest_done)
        set_cell(lv, 8, 9, 8);
}

static void spawn_monsters(void)
{
    static const unsigned char sx[6] = {13, 3, 12, 5, 9, 13};
    static const unsigned char sy[6] = {2, 8, 12, 17, 3, 13};
    int i, n = 2 + level;
    if (n > 6) n = 6;
    for (i = 0; i < MAX_M; i++) {
        malive[i] = 0;
        mkind[i] = 1;
        mhp[i] = 0;
        mcool[i] = 0;
    }
    for (i = 0; i < n; i++) {
        malive[i] = 1;
        mx[i] = sx[i];
        my[i] = sy[i];
        mhp[i] = 3 + level;
        set_cell(level, mx[i], my[i], 0);
    }
    if (level == 3 && !quest_done && !quest_dropped) {
        malive[6] = 1;
        mkind[6] = 9;
        mx[6] = 8;
        my[6] = 9;
        mhp[6] = quest_hp[quest];
        set_cell(level, 8, 9, 0);
    }
    if (level == 4 && !oracle_dead) {
        malive[7] = 1;
        mkind[7] = 10;
        mx[7] = 8;
        my[7] = 3;
        mhp[7] = 16;
        set_cell(level, 8, 3, 0);
    }
    count_monsters();
}

static void enter_level(int lv, int at_down_stair)
{
    level = lv;
    init_level(lv);
    if (at_down_stair) {
        px = 14 * 8 + 4;
        py = GY0 + 18 * 8 + 4;
    } else {
        px = 1 * 8 + 4;
        py = GY0 + 1 * 8 + 4;
    }
    facing = 0;
    last_cell = pcy() * COLS + pcx();
    spawn_monsters();
    hud_dirty = 1;
    draw_scene();
}

static void setup_game(void)
{
    score = 0;
    energy = 12;
    wounds = 0;
    weapons = 1;
    treasure = 0;
    quest_done = 0;
    oracle_dead = 0;
    won = 0;
    kills = 0;
    rests = 0;
    attacks = 0;
    pickups = 0;
    day = 1;
    hour = 0;
    clock_frames = 0;
    paused = 0;
    frame_no = 0;
    atk_cool = 0;
    msg_timer = 0;
    games++;
    quest_dropped = 0;
    {
        int a;
        for (a = 0; a < 4; a++)
            taken_mask[a] = 0;
    }
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    enter_level(1, 0);
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    level = 1;
    init_level(1);
    spawn_monsters();
    px = 12;
    py = GY0 + 12;
    facing = 0;
#ifdef SG6
    draw_small_centered(1, "ORACLES CAVE");
    for (i = 0; i < 4; i++) {
        scopy(buf, i == quest ? "- " : "  ");
        num_to_str(num, i + 1); scat(buf, num);
        scat(buf, " "); scat(buf, quest_name[i]);
        draw_small_centered(10 + i * 6, buf);
    }
    draw_small_centered(37, "H AJUDA");
    draw_small_centered(43, "M/FOGO COMECA");
#else
    draw_line(0, "ORACLES", C_TXT);
    draw_line(1, "CAVE", C_TXT);
    draw_small_centered(44, "ESCOLHA A MISSAO O/P OU 1-4");
    for (i = 0; i < 4; i++) {
        scopy(buf, i == quest ? "- " : "  ");
        num_to_str(num, i + 1); scat(buf, num);
        scat(buf, " "); scat(buf, quest_name[i]);
        draw_small_centered(58 + i * 12, buf);
    }
    draw_small_centered(116, "40 DE TESOURO EM 5 DIAS");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(152, buf);
    draw_small_centered(172, "H AJUDA M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P I Q MOVE");
    draw_small_centered(18, "M/FOGO ATACA");
    draw_small_centered(24, "R DESCANSA");
    draw_small_centered(30, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "O P I Q OU 5 8 7 6 MOVE");
    draw_small_centered(54, "M/FOGO: ATACA A FRENTE");
    draw_small_centered(68, "JUNTE 40 DE TESOURO");
    draw_small_centered(82, "MATE O MONSTRO DA MISSAO");
    draw_small_centered(96, "PEGUE O TESOURO DELE");
    draw_small_centered(124, "R: DESCANSA 1 HORA");
    draw_small_centered(138, "CINCO DIAS DE PRAZO");
    draw_small_centered(172, "M OU FOGO VOLTA");
#endif
}

static void draw_num_line(int row, const char *label, int v)
{
    char buf[40], num[10];
    scopy(buf, label);
    num_to_str(num, v); scat(buf, num);
    draw_line(row, buf, C_TXT);
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, won ? "VOCE ESCAPOU!" : "FIM DE JOGO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    scopy(buf, "TESOURO ");
    num_to_str(num, treasure); scat(buf, num);
    scat(buf, " MORTOS ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "DIA ", day);
    draw_num_line(5, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void end_game(int victory)
{
    if (game_state != 2)
        return;
    won = victory;
    if (victory) {
        completed++;
        add_score((5 - day) * 200 + (24 - hour) * 10);
        sfx_fanfare();
    } else {
        deaths++;
        sfx_doom();
    }
    game_state = 3;
    mirror_score();
    draw_end();
}

static void hit_player(void)
{
    wounds++;
    energy--;
    set_msg(5);
    sfx_bad();
    hud_dirty = 1;
    if (wounds >= 8 || energy <= 0)
        end_game(0);
}

static void advance_hour(void)
{
    hour++;
    if (hour >= 24) {
        hour = 0;
        day++;
        energy--;
        hud_dirty = 1;
        if (day > 5) {
            end_game(0);
            return;
        }
    }
    hud_dirty = 1;
}

static void do_rest(void)
{
    rests++;
    energy += 2;
    if (energy > 12)
        energy = 12;
    if (wounds > 0)
        wounds--;
    set_msg(6);
    advance_hour();
}

static int monster_at(int x, int y)
{
    int i;
    for (i = 0; i < MAX_M; i++)
        if (malive[i] && mx[i] == x && my[i] == y)
            return i;
    return -1;
}

static void kill_monster(int i)
{
    int gx = mx[i] * 8, gy = GY0 + my[i] * 8;
    malive[i] = 0;
    kills++;
    count_monsters();
    if (mkind[i] == 9) {
        quest_dropped = 1;
        set_cell(level, mx[i], my[i], 8);
        add_score(500);
    } else if (mkind[i] == 10) {
        oracle_dead = 1;
        add_score(1000);
        draw_cell(14, 2);
    } else
        add_score(100);
    erase_area(gx - 2, gy - 2, 12, 12);
    sfx_enc();
}

static void attack(void)
{
    int tx = pcx() + dir_x[facing];
    int ty = pcy() + dir_y[facing];
    int i = monster_at(tx, ty);
    if (atk_cool > 0)
        return;
    atk_cool = 8;
    attacks++;
    erase_area(px - 8, py - 8, 17, 17);
    if (i < 0) {
        ay_tone(1, 400, 6);
        sound_timer = 2;
        return;
    }
    if (mkind[i] == 10 && (treasure < 40 || !quest_done)) {
        set_msg(4);                            /* selado */
        sfx_bad();
        return;
    }
    {
        int hp = mhp[i] - weapons - (int)(rnd() & 1);
        ay_tone(1, 160, 8);
        sound_timer = 3;
        if (hp <= 0) {
            mhp[i] = 0;
            kill_monster(i);
            return;
        }
        mhp[i] = (unsigned char)hp;
    }
    erase_area(mx[i] * 8 - 2, GY0 + my[i] * 8 - 2, 12, 12);
}

static int solid_at_pixel(int x, int y)
{
    return cell_at(level, x / 8, (y - GY0) / 8) == 1;
}

static void step_player(int input)
{
    int ox = px, oy = py, nx = px, ny = py;
    if ((frame_no & 1) == 0)
        return;                                /* meio passo */
    if (input & MOVE_LEFT) { facing = 1; nx--; }
    if (input & MOVE_RIGHT) { facing = 0; nx++; }
    if (input & MOVE_UP) { facing = 2; ny--; }
    if (input & MOVE_DOWN) { facing = 3; ny++; }
    if (nx != px && !solid_at_pixel(nx - 3, py - 3)
        && !solid_at_pixel(nx + 3, py - 3)
        && !solid_at_pixel(nx - 3, py + 3)
        && !solid_at_pixel(nx + 3, py + 3)
        && monster_at(nx / 8, pcy()) < 0)
        px = nx;
    if (ny != py && !solid_at_pixel(px - 3, ny - 3)
        && !solid_at_pixel(px + 3, ny - 3)
        && !solid_at_pixel(px - 3, ny + 3)
        && !solid_at_pixel(px + 3, ny + 3)
        && monster_at(pcx(), (ny - GY0) / 8) < 0)
        py = ny;
    if (px != ox || py != oy)
        erase_area(ox - 8, oy - 8, 17, 17);
}

static void check_cell(void)
{
    int cx = pcx(), cy = pcy();
    int idx = cy * COLS + cx;
    unsigned char c = cell_at(level, cx, cy);
    if (idx == last_cell)
        return;
    last_cell = idx;
    if (c == 2) {
        int v = 5 + ((cx + cy + level) % 3) * 5;
        treasure += v;
        pickups++;
        mark_taken(cx, cy);
        set_cell(level, cx, cy, 0);
        add_score(v * 10);
        set_msg(1);
        erase_area(cx * 8 - 2, GY0 + cy * 8 - 2, 12, 12);
    } else if (c == 3) {
        energy += 4;
        if (energy > 12)
            energy = 12;
        pickups++;
        mark_taken(cx, cy);
        set_cell(level, cx, cy, 0);
        set_msg(2);
        erase_area(cx * 8 - 2, GY0 + cy * 8 - 2, 12, 12);
    } else if (c == 4) {
        weapons += 2;
        if (weapons > 5)
            weapons = 5;
        pickups++;
        mark_taken(cx, cy);
        set_cell(level, cx, cy, 0);
        set_msg(3);
        erase_area(cx * 8 - 2, GY0 + cy * 8 - 2, 12, 12);
    } else if (c == 8) {
        quest_done = 1;
        pickups++;
        mark_taken(cx, cy);
        set_cell(level, cx, cy, 0);
        set_msg(7);
        erase_area(cx * 8 - 2, GY0 + cy * 8 - 2, 12, 12);
    } else if (c == 5 && level < 4) {
        enter_level(level + 1, 0);
    } else if (c == 6 && level > 1) {
        enter_level(level - 1, 1);
    } else if (c == 7) {
        if (oracle_dead)
            end_game(1);
        else
            set_msg(4);
    }
    hud_dirty = 1;
}

static void step_monsters(void)
{
    int i;
    mon_timer++;
    for (i = 0; i < MAX_M; i++) {
        int dx, dy, adx, ady, period, nx, ny, ox, oy;
        if (!malive[i] || game_state != 2)
            continue;
        if (mcool[i] > 0)
            mcool[i]--;
        dx = pcx() - mx[i];
        dy = pcy() - my[i];
        adx = dx < 0 ? -dx : dx;
        ady = dy < 0 ? -dy : dy;
        /* dragao cospe fogo alinhado */
        if (mkind[i] == 9 && quest == 2 && mcool[i] == 0
            && ((dx == 0 && ady <= 3 && ady > 0)
                || (dy == 0 && adx <= 3 && adx > 0))) {
            mcool[i] = 45;
            hit_player();
            continue;
        }
        if (adx + ady == 1 && mcool[i] == 0) {
            mcool[i] = 40;
            hit_player();
            continue;
        }
        period = 14;
        if (mkind[i] == 9 && quest == 1)
            period = 8;                        /* aranha rapida */
        if (mkind[i] == 9 && quest == 0)
            period = 20;                       /* gigante lento */
        if (mkind[i] == 10)
            period = 11;
        if (((mon_timer + i * 3) % period) != 0)
            continue;
        if (adx + ady > 7) {                  /* longe: vagueia */
            dx = (int)(rnd() % 3) - 1;
            dy = dx == 0 ? (int)(rnd() % 3) - 1 : 0;
        } else if (adx >= ady) {
            dx = dx > 0 ? 1 : -1;
            dy = 0;
        } else {
            dy = dy > 0 ? 1 : -1;
            dx = 0;
        }
        nx = mx[i] + dx;
        ny = my[i] + dy;
        if (cell_at(level, nx, ny) == 1
            || monster_at(nx, ny) >= 0
            || (nx == pcx() && ny == pcy())) {
            nx = mx[i];
            ny = my[i] + (dy == 0 ? (pcy() > my[i] ? 1 : -1) : 0);
            if (dy != 0) {
                nx = mx[i] + (pcx() > mx[i] ? 1 : -1);
                ny = my[i];
            }
            if (cell_at(level, nx, ny) == 1
                || monster_at(nx, ny) >= 0
                || (nx == pcx() && ny == pcy()))
                continue;
        }
        ox = mx[i];
        oy = my[i];
        mx[i] = (unsigned char)nx;
        my[i] = (unsigned char)ny;
        erase_area(ox * 8 - 2, GY0 + oy * 8 - 2, 12, 12);
        erase_area(nx * 8 - 2, GY0 + ny * 8 - 2, 12, 12);
    }
}

static void step_game(int input, int fire_edge, int ev)
{
    frame_no++;
    if (atk_cool > 0)
        atk_cool--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (msg_timer > 0 && --msg_timer == 0)
        hud_dirty = 1;
    if (++clock_frames >= 75) {                /* 1 hora */
        clock_frames = 0;
        advance_hour();
        if (game_state != 2)
            return;
    }
    if (ev == 'R' || (fire_edge && (input & MOVE_DOWN)
                      && control_joystick_mode)) {
        do_rest();
        if (game_state != 2)
            return;
    } else {
        step_player(input);
        if (fire_edge)
            attack();
    }
    check_cell();
    if (game_state != 2)
        return;
    step_monsters();
    if (hud_dirty && game_state == 2)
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
    int prev_fire = 0, i;
    level = 1;
    lives = 1;
    score = 0;
    hi_score = 0;
    px = 12; py = GY0 + 12; facing = 0;
    energy = 12; wounds = 0; weapons = 1; treasure = 0;
    quest = 0; quest_done = 0; quest_dropped = 0; oracle_dead = 0; won = 0;
    kills = 0; deaths = 0; completed = 0; games = 0;
    day = 1; hour = 0; clock_frames = 0;
    rests = 0; attacks = 0; pickups = 0;
    paused = 0; frame_no = 0;
    hud_dirty = 0; sound_timer = 0; atk_cool = 0;
    msg_id = 0; msg_timer = 0; last_cell = 0; mon_timer = 0;
    monsters_alive = 0;
    for (i = 0; i < MAX_M; i++) {
        mx[i] = 0; my[i] = 0; malive[i] = 0; mkind[i] = 1;
        mhp[i] = 0; mcool[i] = 0;
    }
    rng_state = 0xACE1U;
    game_state = 0;
    control_joystick_mode = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);               /* SG6, CSS=0 */
#elif defined(MONO)
    z80_outp(0x80, 0x9E);               /* RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);               /* CG6, CSS=0 */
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
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char >= '1' && ev_char <= '4') {
                quest = ev_char - '1';
                draw_title();
            } else if (ev_char == 'O' || ev_char == 'Y') {
                quest = (quest + 3) % 4;
                draw_title();
            } else if (ev_char == 'P') {
                quest = (quest + 1) % 4;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0;
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_edge, ev_char);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
