/*
 * CASTLE ADVENTURE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Castle Adventure (CDS Microsystems, 1982, ZX81 16K).
 * Nao confundir com o homonimo de MS-DOS (1984) nem com
 * o de ZX Spectrum da Zenobi. Regras das descricoes
 * publicas: encontrar a saida escondida do castelo e
 * sair com o maximo de energia possivel; inimigos como
 * dragao, cobra, anoes, goblins e aranhas tentam
 * impedir; salas com quebra-cabecas de fechadura e
 * chave, tabuleiro de xadrez com anoes, labirintos,
 * codigo azul que da a chave preta, tocha que espanta
 * o goblin e da a chave de ouro, besta com raio de
 * plasma, varinha que da a esmeralda e a esmeralda
 * que abre a saida. Recriacao original, escrita do
 * zero em C (z88dk, +mc1000); nenhuma ROM foi baixada
 * e nenhum codigo, desenho ou som do original foi
 * copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 33 do conjunto ZX 81 - MC 1000. Padrao das
 * sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). Tres
 * versoes: CG6 colorida (128x192, CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6). BSS abaixo
 * de $4000 (16 KB). Sem soma de comparacoes booleanas.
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
#define C_MON   3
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
#define C_MON   3
#define C_ACC    0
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
    if (!control_joystick_mode) {
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;   /* O */
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;  /* P */
        if (scan_line(0xDF) & 0x02) {                     /* M */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
        if (scan_line(0xFD) & 0x01) input |= MOVE_DOWN; /* A */
        if (scan_line(0xEF) & 0x08) {        /* espaco */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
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

/* ---------------- o jogo ----------------------------------------
 * CASTLE ADVENTURE (CDS Microsystems, ZX81 16K, 1982):
 * achar a saida escondida e sair com o maximo de energia.
 * Cadeia desta conversao, das descricoes publicas: espada
 * corta a teia da aranha; no salao de xadrez, codigo azul
 * e raio de plasma, dragao guarda o bau da chave preta;
 * porta preta leva a tocha, que espanta o goblin e solta
 * a chave de ouro; porta de ouro leva a besta, que com o
 * raio derruba o anao que guarda a varinha; a varinha
 * abre o bau da esmeralda e a esmeralda abre a saida.
 * Cobra e aranhas caem com a espada. Energia cai com
 * contato de inimigo e com a marcha; placar = energia
 * com que se sai. */
#define MW 20
#define MH 14
#define IT_SWORD 1
#define IT_TORCH 2
#define IT_BLACK 4
#define IT_GOLD 8
#define IT_CROSS 16
#define IT_BOLT 32
#define IT_WAND 64
#define IT_EMERALD 128
#define IT_CODE 256

int game_state;   /* 0 titulo 1 ajuda 2 jogando 3 saiu 4 morto */
int energy, score, hi_score, items, moves, kills, swings;
int player_x, player_y, facing, paused, frame_no, games;
int doors_open, invuln, hud_dirty, msg_id;
unsigned char map_tiles[MW * MH];
unsigned char enemy_x[6], enemy_y[6], enemy_alive[6];
unsigned char enemy_type[6], enemy_hp[6];
/* tipos: 0 cobra 1 aranha 2 dragao 3 goblin 4 anao */
static unsigned int rng_state;
static int move_timer, enemy_timer, msg_dirty;
static const char *msg_text;
static const char *const map_init[MH] = {
    "####################",
    "#...#....#........c#",
    "#...#....#....#....#",
    "#...#..../....#....#",
    "#.s......#....#....#",
    "#........#b...#...k#",
    "###############B####",
    "#e.......#.........#",
    "#...#....#....#....#",
    "#...#....#....#....#",
    "X...#....G.........#",
    "#...#....#....#....#",
    "#w..#..x.#........t#",
    "####################"
};
static const unsigned char enemy_init[6][5] = {
    {6,2,0,1,0}, {7,4,1,1,0}, {15,2,2,3,1},
    {12,9,3,1,2}, {16,9,1,1,2}, {4,10,4,1,3}
};
/* quadrante: x0,x1,y0,y1 por indice de quadrante */
static const unsigned char quad[4][4] = {
    {1,8,1,5}, {10,18,1,5}, {10,18,7,12}, {1,8,7,12}
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    score = energy;
    if (game_state == 3 && score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

#ifdef SG6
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

static void draw_row_text(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    rect_el(0, row * 4, 64, 4, C_BG);
    mini_text(x, row * 4 + 1, s, c);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    rect(0, line_y(row), 128, 16, C_BG);
    draw_text_xy(x, line_y(row), s, c, 2);
#endif
}

static void hud_pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static int item_count(void)
{
    int i, n = 0, m = items;
    for (i = 0; i < 9; i++) {
        if (m & 1) n++;
        m >>= 1;
    }
    return n;
}

static void draw_hud(void)
{
    char buf[32];
    buf[0] = 0;
    hud_pair(buf, "EN", energy);
    hud_pair(buf, " IT", item_count());
    hud_pair(buf, " MV", moves);
    draw_row_text(0, buf, C_TXT);
    if (msg_dirty) {
        draw_row_text(1, msg_text, C_TREAS);
        msg_dirty = 0;
    }
    hud_dirty = 0;
}

static void set_msg(const char *s, int id)
{
    if (msg_text != s)
        msg_dirty = 1;
    msg_text = s;
    msg_id = id;
    hud_dirty = 1;
}

static char tile_at(int x, int y)
{
    if (x < 0 || y < 0 || x >= MW || y >= MH) return '#';
    return (char)map_tiles[y * MW + x];
}

static int enemy_at(int x, int y)
{
    int i;
    for (i = 0; i < 6; i++)
        if (enemy_alive[i] && enemy_x[i] == x && enemy_y[i] == y)
            return i;
    return -1;
}

/* desenho de celula: CG6/RG6 celula 6x11 em (4+6x, 34+11y);
 * SG6 celula 3x2 elementos em (2+3x, 10+2y) */
static void cell_rect(int cx, int cy, int dx, int dy,
                      int w, int h, unsigned char c)
{
#ifdef SG6
    (void)dx; (void)dy;
    rect_el(2 + cx * 3, 10 + cy * 2, w > 2 ? 3 : w,
            h > 1 ? 2 : 1, c);
#else
    rect(4 + cx * 6 + dx, 34 + cy * 11 + dy, w, h, c);
#endif
}

static void draw_cell(int cx, int cy)
{
    char t = tile_at(cx, cy);
    int e = enemy_at(cx, cy);
    unsigned char floor_c = C_BG;
#ifdef SG6
    /* celula SG6 3x2 elementos: cor cheia por tipo */
    if (t == '#')
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2, C_WALL);
    else if (t == '/' || t == 'B' || t == 'G' || t == 'X')
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2,
                t == 'G' || t == 'X' ? C_TREAS : C_WALL);
    else if (cx >= 10 && cy <= 5 && ((cx + cy) & 1))
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2, C_TXT);
    else
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2, C_BG);
    if (t != '.' && t != '#' && t != '/' && t != 'B'
        && t != 'G' && t != 'X')
        sg_plot_el(3 + cx * 3, 10 + cy * 2,
                   t == 'k' || t == 'e' || t == 'g'
                   ? C_TREAS : C_ACC);
    if (e >= 0)
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2,
                enemy_type[e] == 3 ? C_ACC : C_MON);
    if (cx == player_x && cy == player_y
        && (invuln == 0 || (frame_no & 4) == 0)) {
        rect_el(2 + cx * 3, 10 + cy * 2, 3, 2, C_PLAYER);
        sg_plot_el(3 + cx * 3, 10 + cy * 2, C_TREAS);
    }
    return;
#endif
    /* salao de xadrez no quadrante do dragao */
    if (cx >= 10 && cy <= 5 && ((cx + cy) & 1))
        floor_c = C_TXT;
#ifdef MONO
    floor_c = C_BG;      /* xadrez mono: ponto, nao fundo */
#endif
    cell_rect(cx, cy, 0, 0, 6, 11, floor_c);
#ifdef MONO
    if (cx >= 10 && cy <= 5 && ((cx + cy) & 1) && t == '.')
        cell_rect(cx, cy, 0, 0, 2, 3, C_TXT);
#endif
    if (t == '#') {
        cell_rect(cx, cy, 0, 0, 6, 11, C_WALL);
        cell_rect(cx, cy, 1, 3, 4, 1, C_BG);
        cell_rect(cx, cy, 1, 7, 4, 1, C_BG);
    } else if (t == '/' || t == 'B' || t == 'G' || t == 'X') {
        cell_rect(cx, cy, 1, 0, 4, 11,
                  t == 'G' || t == 'X' ? C_TREAS : C_WALL);
        cell_rect(cx, cy, 2, 4, 2, 3, C_BG);
    } else if (t == 'k' || t == 'e') {       /* bau */
        cell_rect(cx, cy, 0, 4, 6, 6, C_TREAS);
        cell_rect(cx, cy, 2, 6, 2, 2, C_WALL);
    } else if (t != '.') {                    /* item */
        cell_rect(cx, cy, 2, 2, 2, 7,
                  t == 'g' || t == 'c' ? C_TREAS : C_ACC);
        cell_rect(cx, cy, 1, 2, 4, 2,
                  t == 'g' || t == 'c' ? C_TREAS : C_ACC);
    }
    if (e >= 0) {
        unsigned char c = enemy_type[e] == 3 ? C_ACC : C_MON;
        cell_rect(cx, cy, 1, 2, 4, 6, c);
        cell_rect(cx, cy, 1, 3, 1, 1, C_BG);  /* olhos */
        cell_rect(cx, cy, 4, 3, 1, 1, C_BG);
        if (enemy_type[e] == 2) {             /* asas dragao */
            cell_rect(cx, cy, 0, 1, 2, 3, c);
            cell_rect(cx, cy, 4, 1, 2, 3, c);
        }
    }
    if (cx == player_x && cy == player_y) {
        if (invuln == 0 || (frame_no & 4) == 0) {
            cell_rect(cx, cy, 2, 1, 2, 3, C_TREAS); /* cabeca */
            cell_rect(cx, cy, 1, 4, 4, 6, C_PLAYER); /* corpo */
        }
    }
}

static void draw_map(void)
{
    int x, y;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            draw_cell(x, y);
}

static void draw_play(void)
{
    clear_screen();
    draw_hud();
    draw_map();
}

static void draw_title(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "CASTLE", C_TXT);
    draw_line(1, "ADVENTURE", C_TXT);
    rect_el(6, 13, 8, 9, C_WALL);
    rect_el(50, 13, 8, 9, C_WALL);
    rect_el(14, 17, 36, 5, C_WALL);
    rect_el(29, 18, 6, 4, C_BG);
    draw_line(4, "ACHE A SAIDA", C_TREAS);
    draw_line(5, "M TECLADO", C_TXT);
    draw_line(6, "FOGO JOYSTICK", C_TXT);
    draw_line(7, "H AJUDA", C_TXT);
#else
    draw_line(0, "CASTLE", C_TXT);
    draw_line(1, "ADVENTURE", C_TXT);
    rect(14, 44, 20, 52, C_WALL);       /* torres */
    rect(94, 44, 20, 52, C_WALL);
    rect(34, 64, 60, 32, C_WALL);
    rect(14, 38, 6, 8, C_WALL);
    rect(28, 38, 6, 8, C_WALL);
    rect(94, 38, 6, 8, C_WALL);
    rect(108, 38, 6, 8, C_WALL);
    rect(58, 74, 12, 22, C_BG);         /* porta */
    rect(61, 62, 6, 8, C_TREAS);        /* janela */
    draw_line(7, "ACHE A SAIDA", C_TREAS);
    draw_line(8, "M TECLADO", C_TXT);
    draw_line(9, "FOGO JOYSTICK", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "O P I A MOVE", C_TXT);
    draw_line(2, "M USA ATACA", C_TXT);
    draw_line(3, "ESPADA TEIA", C_TXT);
    draw_line(4, "CODIGO CHAVE", C_TXT);
    draw_line(5, "TOCHA GOBLIN", C_TXT);
    draw_line(6, "ESMERALDA SAI", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "O P ESQ DIR", C_TXT);
    draw_line(3, "I SOBE A DESCE", C_TXT);
    draw_line(4, "M USA E ATACA", C_TXT);
    draw_line(5, "ESPADA NA TEIA", C_TXT);
    draw_line(6, "CODIGO DA CHAVE", C_TXT);
    draw_line(7, "TOCHA ESPANTA", C_TXT);
    draw_line(8, "O GOBLIN", C_TXT);
    draw_line(9, "ESMERALDA ABRE", C_TXT);
    draw_line(10, "A SAIDA M VOLTA", C_TXT);
#endif
}

static void draw_end(int won)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, won ? "VOCE SAIU!" : "SEM ENERGIA", C_TXT);
    buf[0] = 0; hud_pair(buf, "ENERGIA ", energy);
    draw_line(2, buf, C_TREAS);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(3, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "PASSOS ", moves);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M TITULO", C_TXT);
#else
    draw_line(2, won ? "VOCE SAIU!" : "SEM ENERGIA", C_TXT);
    buf[0] = 0; hud_pair(buf, "ENERGIA ", energy);
    draw_line(4, buf, C_TREAS);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(5, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "PASSOS ", moves);
    draw_line(6, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ABATES ", kills);
    draw_line(7, buf, C_TXT);
    draw_line(9, "M TITULO", C_TXT);
#endif
}

static void setup_game(void)
{
    int i, x, y;
    games++;
    energy = 100; items = 0; moves = 0; kills = 0; swings = 0;
    doors_open = 0; invuln = 0; paused = 0; frame_no = 0;
    player_x = 2; player_y = 2; facing = MOVE_RIGHT;
    move_timer = 0; enemy_timer = 0; msg_dirty = 1;
    rng_state = 0xACE1U + (unsigned int)games * 977U;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            map_tiles[y * MW + x] =
                (unsigned char)map_init[y][x];
    for (i = 0; i < 6; i++) {
        enemy_x[i] = enemy_init[i][0];
        enemy_y[i] = enemy_init[i][1];
        enemy_type[i] = enemy_init[i][2];
        enemy_hp[i] = enemy_init[i][3];
        enemy_alive[i] = 1;
    }
    set_msg("PEGUE A ESPADA", 1);
    game_state = 2;
    sync_score();
    draw_play();
}

static void hurt(int dmg, const char *why)
{
    if (invuln > 0 || game_state != 2)
        return;
    energy -= dmg;
    invuln = 180;
    set_msg(why, 90);
    sfx_bad();
    if (energy <= 0) {
        energy = 0;
        sync_score();
        draw_end(0);
        game_state = 4;
    }
}

static void pickup(char t, int x, int y)
{
    map_tiles[y * MW + x] = '.';
    if (t == 's') { items |= IT_SWORD; set_msg("ESPADA!", 2); }
    else if (t == 'c') { items |= IT_CODE; set_msg("CODIGO AZUL!", 3); }
    else if (t == 'b') { items |= IT_BOLT; set_msg("RAIO PLASMA!", 4); }
    else if (t == 't') {
        items |= IT_TORCH;
        set_msg("TOCHA!", 5);
        /* a tocha espanta o goblin, que solta a chave */
        if (enemy_alive[3]) {
            enemy_alive[3] = 0;
            map_tiles[enemy_y[3] * MW + enemy_x[3]] = 'g';
            set_msg("GOBLIN FUGIU!", 6);
        }
    }
    else if (t == 'g') { items |= IT_GOLD; set_msg("CHAVE DE OURO!", 7); }
    else if (t == 'x') { items |= IT_CROSS; set_msg("BESTA!", 8); }
    else if (t == 'w') { items |= IT_WAND; set_msg("VARINHA!", 9); }
    sfx_ok();
    hud_dirty = 1;
}

static int door_condition(char t)
{
    if (t == '/') return (items & IT_SWORD) != 0;
    if (t == 'B') return (items & IT_BLACK) != 0;
    if (t == 'G') return (items & IT_GOLD) != 0;
    if (t == 'X') return (items & IT_EMERALD) != 0;
    return 1;
}

static void try_move(int dir)
{
    int nx = player_x, ny = player_y, ox = player_x, oy = player_y;
    char t;
    facing = dir;
    if (dir == MOVE_LEFT) nx--;
    if (dir == MOVE_RIGHT) nx++;
    if (dir == MOVE_UP) ny--;
    if (dir == MOVE_DOWN) ny++;
    t = tile_at(nx, ny);
    if (enemy_at(nx, ny) >= 0) {
        set_msg("INIMIGO! USE M", 20);
        return;
    }
    if (t == '#' || t == 'k' || t == 'e') {
        if (t == 'k') set_msg("BAU: USE CODIGO", 21);
        else if (t == 'e') set_msg("BAU: VARINHA!", 22);
        return;
    }
    if (t == '/' || t == 'B' || t == 'G' || t == 'X') {
        if (!door_condition(t)) {
            if (t == '/') set_msg("TEIA: ESPADA!", 23);
            else if (t == 'B') set_msg("PORTA PRETA!", 24);
            else if (t == 'G') set_msg("PORTA DE OURO!", 25);
            else set_msg("SAIDA FECHADA!", 26);
            sfx_bad();
            return;
        }
        map_tiles[ny * MW + nx] = '.';
        doors_open++;
        if (t == '/') set_msg("TEIA CORTADA!", 27);
        else if (t == 'X') set_msg("SAIDA ABERTA!", 28);
        else set_msg("PORTA ABERTA!", 29);
        sfx_ok();
    }
    player_x = nx; player_y = ny;
    moves++;
    if (moves % 25 == 0 && energy > 1) {
        energy--;                     /* a marcha cansa */
        hud_dirty = 1;
    }
    t = tile_at(nx, ny);
    if (t != '.' && t != '#')
        pickup(t, nx, ny);
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    hud_dirty = 1;
    if (nx == 0 && ny == 10) {        /* saiu do castelo */
        game_state = 3;
        sync_score();
        sfx_fanfare();
        draw_end(1);
    }
}

static void attack(void)
{
    int tx = player_x, ty = player_y, e, i;
    char t;
    swings++;
    if (facing == MOVE_LEFT) tx--;
    if (facing == MOVE_RIGHT) tx++;
    if (facing == MOVE_UP) ty--;
    if (facing == MOVE_DOWN) ty++;
    /* baus: chave preta com o codigo, esmeralda com varinha */
    for (i = 0; i < 4; i++) {
        int bx = player_x, by = player_y;
        if (i == 0) bx--;
        if (i == 1) bx++;
        if (i == 2) by--;
        if (i == 3) by++;
        t = tile_at(bx, by);
        if (t == 'k') {
            if (items & IT_CODE) {
                map_tiles[by * MW + bx] = '.';
                items |= IT_BLACK;
                set_msg("CHAVE PRETA!", 30);
                draw_cell(bx, by);
                sfx_ok();
            } else {
                set_msg("FALTA CODIGO!", 31);
                sfx_bad();
            }
            hud_dirty = 1;
            return;
        }
        if (t == 'e') {
            if (items & IT_WAND) {
                map_tiles[by * MW + bx] = '.';
                items |= IT_EMERALD;
                set_msg("ESMERALDA!", 32);
                draw_cell(bx, by);
                sfx_fanfare();
            } else {
                set_msg("FALTA VARINHA!", 33);
                sfx_bad();
            }
            hud_dirty = 1;
            return;
        }
    }
    e = enemy_at(tx, ty);
    if (e < 0) {
        set_msg("GOLPE NO AR", 34);
        hud_dirty = 1;
        return;
    }
    if (enemy_type[e] == 3) {
        set_msg("GOBLIN: TOCHA!", 35);
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    if (enemy_type[e] == 4) {         /* anao: besta + raio */
        if ((items & IT_CROSS) && (items & IT_BOLT)) {
            items &= ~IT_BOLT;
            enemy_alive[e] = 0;
            kills++;
            set_msg("ANAO CAIU!", 36);
            draw_cell(tx, ty);
            sfx_enc();
        } else {
            set_msg("ANAO: BESTA+RAI", 37);
            sfx_bad();
        }
        hud_dirty = 1;
        return;
    }
    if (!(items & IT_SWORD)) {
        set_msg("SEM ESPADA!", 38);
        hurt(5, "SEM ESPADA! -5");
        hud_dirty = 1;
        return;
    }
    enemy_hp[e]--;
    if (enemy_hp[e] == 0) {
        enemy_alive[e] = 0;
        kills++;
        set_msg(enemy_type[e] == 2 ? "DRAGAO MORTO!" : "ABATE!", 39);
        draw_cell(tx, ty);
        sfx_enc();
    } else {
        set_msg("DRAGAO FERIDO!", 40);
        sfx_ok();
    }
    hud_dirty = 1;
}

static void step_enemies(void)
{
    int i, dir, nx, ny, q;
    enemy_timer++;
    if (enemy_timer < 24)
        return;
    enemy_timer = 0;
    for (i = 0; i < 6; i++) {
        int ox, oy;
        if (!enemy_alive[i])
            continue;
        q = enemy_init[i][4];
        dir = rnd() & 3;
        nx = enemy_x[i]; ny = enemy_y[i];
        if (dir == 0) nx--;
        if (dir == 1) nx++;
        if (dir == 2) ny--;
        if (dir == 3) ny++;
        if (nx < quad[q][0] || nx > quad[q][1]
            || ny < quad[q][2] || ny > quad[q][3])
            continue;
        if (tile_at(nx, ny) != '.')
            continue;
        if (enemy_at(nx, ny) >= 0)
            continue;
        if (nx == player_x && ny == player_y)
            continue;
        ox = enemy_x[i]; oy = enemy_y[i];
        enemy_x[i] = (unsigned char)nx;
        enemy_y[i] = (unsigned char)ny;
        draw_cell(ox, oy);
        draw_cell(nx, ny);
    }
}

static void step_play(int input, int fire_edge)
{
    int i, dx, dy;
    frame_no++;
    if (invuln > 0) invuln--;
    if (move_timer > 0) move_timer--;
    if (fire_edge)
        attack();
    if (game_state != 2)
        return;
    if (move_timer == 0) {
        if (input & MOVE_LEFT) { try_move(MOVE_LEFT); move_timer = 5; }
        else if (input & MOVE_RIGHT) { try_move(MOVE_RIGHT); move_timer = 5; }
        else if (input & MOVE_UP) { try_move(MOVE_UP); move_timer = 5; }
        else if (input & MOVE_DOWN) { try_move(MOVE_DOWN); move_timer = 5; }
    }
    if (game_state != 2)
        return;
    step_enemies();
    /* contato (inclusive diagonal, como os anoes do
     * tabuleiro) drena energia, com invulnerabilidade */
    for (i = 0; i < 6; i++) {
        if (!enemy_alive[i])
            continue;
        dx = player_x - enemy_x[i];
        if (dx < 0) dx = -dx;
        dy = player_y - enemy_y[i];
        if (dy < 0) dy = -dy;
        if (dx <= 1 && dy <= 1) {
            hurt(enemy_type[i] == 2 ? 10 : 6,
                 enemy_type[i] == 2 ? "DRAGAO! -10" : "CONTATO! -6");
            break;
        }
    }
    if (hud_dirty && game_state == 2)
        draw_hud();
    sync_score();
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
    int prev_fire = 0, prev_input = 0, i;
    game_state = 0;
    energy = 100; score = 0; hi_score = 0; items = 0;
    moves = 0; kills = 0; swings = 0; doors_open = 0;
    player_x = 2; player_y = 2; facing = MOVE_RIGHT;
    paused = 0; frame_no = 0; games = 0; invuln = 0;
    hud_dirty = 0; msg_id = 0; msg_text = "";
    move_timer = 0; enemy_timer = 0;
    for (i = 0; i < MW * MH; i++)
        map_tiles[i] = '.';
    for (i = 0; i < 6; i++) {
        enemy_alive[i] = 0; enemy_x[i] = 0; enemy_y[i] = 0;
        enemy_type[i] = 0; enemy_hp[i] = 0;
    }
    rng_state = 0xACE1U;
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
        int input, edge, fire_held, fire_edge;
        poll_input();
        input = read_input();
        edge = input & ~prev_input;
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 3
                   || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_play();
            } else if (!paused)
                step_play(input, fire_edge);
        }
        (void)edge;
        prev_fire = fire_held;
        prev_input = input;
        frame_wait();
    }
    return 0;
}
