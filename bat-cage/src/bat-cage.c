/*
 * BAT CAGE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o titulo pedido para esta vaga,
 * Transylvanian Tower (Richard Shepherd Software, 1982),
 * nao teve edicao ZX81: descricoes publicas o registram
 * para ZX Spectrum 48K (anuncio da epoca: "for the 48K
 * Spectrum only"), com versoes Commodore 64 e Dragon 32.
 * Substituto: BAT CAGE (Timex Computer Corporation,
 * 1982), edicao ZX81/TS1000 confirmada em descricoes
 * publicas, ainda nao convertido no conjunto.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000), das descricoes publicas: gaiola embaixo,
 * morcego voando em cima, oito ovos quicando; a barra
 * livre captura um ovo e o leva a gaiola; na eclosao o
 * morcego mergulha para resgatar e a barra o rebate
 * (como no Breakout), pontuando enquanto o ovo eclode,
 * ate o atacante desistir; niveis bonus e mais
 * atacantes com o progresso; habilidade 1-36 muda a
 * velocidade. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado. Adaptacoes
 * no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 29 do conjunto ZX 81 - MC 1000. Padrao das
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
 * BAT CAGE: oito ovos quicam na caverna e um morcego voa
 * no topo. A barra livre (move em qualquer direcao)
 * captura um ovo e o leva a gaiola no chao. Comecada a
 * eclosao, o morcego (depois mais de um) mergulha para
 * resgatar o ovo: rebata-o com a barra, como no Breakout,
 * e pontue enquanto o ovo eclode, ate o atacante
 * desistir e recuar. Se ele alcancar a gaiola, resgata o
 * ovo e voce perde uma barra. Eclodidos os ovos do nivel,
 * bonus e nivel seguinte, com mais atacantes; a cada tres
 * niveis, um nivel bonus (eclosao vale o dobro, um so
 * atacante). Habilidade 1-36 regula a velocidade. */
#define CAGE_X 44
#define CAGE_Y 156
#define BAR_W 16

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int phase;        /* 0 buscar 1 carregar 2 eclodir */
int score, hi_score, lives, level, skill;
int hatched, lost, hatched_level, lost_level;
int captures, deflects, rescues, completed, games;
int px, py, carrying, hatch_timer, paused, frame_no;
int attackers_active, eggs_left, bonus_level;
unsigned char egg_x[8], egg_y[8], egg_alive[8];
signed char egg_vx[8], egg_vy[8];
unsigned char bat_x[3], bat_y[3], bat_state[3];
signed char bat_vx[3];
static int bat_wait[3];
static int prev_px, prev_py;
static unsigned char prev_egg_x[8], prev_egg_y[8];
static unsigned char prev_bat_x[3], prev_bat_y[3];
static int hud_dirty, msg_id, msg_timer, sound_timer;
static int drop_cool;
static unsigned int rng_state;

static const char *msg_text[8] = {
    "", "OVO CAPTURADO!", "ECLODINDO!",
    "REBATIDO!", "OVO RESGATADO!", "ECLODIU!",
    "NIVEL BONUS!", "SEM OVO"
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void add_score(int v)
{
    score += v;
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    hud_dirty = 1;
}

static void set_msg(int id)
{
    msg_id = id;
    msg_timer = 110;
    hud_dirty = 1;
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
/* letras de bloco 3x3 derivadas da fonte 3x5: o placar
 * SG6 nao mistura texto com blocos (A/S global) */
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

static void hud_pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void draw_hud(void)
{
    char buf[40];
#ifdef SG6
    int i;
    for (i = 0; i < 32; i++) {
        ((volatile unsigned char *)0x8000)[i] = 0;
        ((volatile unsigned char *)0x8000)[448 + i] = 0;
    }
    buf[0] = 0; hud_pair(buf, "P", score);
    mini_text(1, 0, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "N", level);
    hud_pair(buf, " V", lives);
    mini_text(28, 0, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "O", eggs_left);
    mini_text(52, 0, buf, C_TXT);
    if (msg_timer > 0)
        mini_text(1, 45, msg_text[msg_id], C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    rect(0, 178, 128, 14, C_BG);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "NIV ", level);
    draw_text_xy(56, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "VID ", lives);
    draw_text_xy(92, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "OVOS ", eggs_left);
    hud_pair(buf, " ECLO ", hatched);
    draw_text_xy(2, 180, buf, C_TXT, 1);
    if (msg_timer > 0)
        draw_text_xy(64, 180, msg_text[msg_id], C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* desenhos proprios: morcego de asas abertas/fechadas,
 * ovo, barra e gaiola com filhotes */
static void draw_bat(int x, int y, unsigned char c, int flap)
{
    if (flap) {                     /* asas para cima */
        rect(x, y, 7, 2, c);
        rect(x + 11, y, 7, 2, c);
    } else {                        /* asas para baixo */
        rect(x, y + 4, 7, 2, c);
        rect(x + 11, y + 4, 7, 2, c);
    }
    rect(x + 7, y, 4, 7, c);        /* corpo e orelhas */
    if (c != C_BG)
        rect(x + 8, y + 3, 2, 1, C_TXT);   /* olhos */
}

static void draw_egg(int x, int y, unsigned char c)
{
    rect(x, y + 1, 6, 6, c);
    rect(x + 1, y, 4, 8, c);
    if (c != C_BG)
        rect(x + 2, y + 3, 2, 2, C_DANGER);
}

static void draw_bar(int x, int y, unsigned char c)
{
    rect(x, y, BAR_W, 3, c);
}

static void draw_cage(void)
{
    int i;
    rect(CAGE_X - 2, CAGE_Y - 2, 44, 22, C_BG);
    rect(CAGE_X - 2, CAGE_Y - 2, 44, 2, C_WALL);
    rect(CAGE_X - 2, CAGE_Y + 18, 44, 2, C_WALL);
    for (i = 0; i < 9; i++)
        rect(CAGE_X + i * 5, CAGE_Y, 1, 18, C_WALL);
    for (i = 0; i < hatched_level && i < 8; i++)
        draw_bat(CAGE_X + 2 + (i % 4) * 10,
                 CAGE_Y + 2 + (i / 4) * 8, C_ACC, i & 1);
    if (phase == 2) {
        draw_egg(61, CAGE_Y + 8, C_TREAS);
        rect(CAGE_X, CAGE_Y - 6, 40, 2, C_BG);
        rect(CAGE_X, CAGE_Y - 6,
             (360 - hatch_timer) / 9, 2, C_ACC);
    }
}

static void draw_cave_top(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        rect(i * 16, 12, 10, 2, C_WALL);
        rect(i * 16 + 2, 14, 6, 2, C_WALL);
        rect(i * 16 + 4, 16, 2, 3, C_WALL);
    }
    rect(0, 176, 128, 2, C_WALL);
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    draw_cave_top();
    draw_cage();
    for (i = 0; i < 8; i++)
        if (egg_alive[i] && i != carrying)
            draw_egg(egg_x[i], egg_y[i], C_TREAS);
    for (i = 0; i < 3; i++)
        if (bat_state[i] != 3)
            draw_bat(bat_x[i], bat_y[i], C_MON,
                     (frame_no >> 3) & 1);
    draw_bar(px, py, C_PLAYER);
    if (carrying >= 0)
        draw_egg(px + 5, py - 9, C_TREAS);
    draw_hud();
}

static void draw_skill_line(void);

static void draw_title(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "BAT CAGE", C_TXT);
    draw_line(1, "PEGUE O OVO", C_TXT);
    draw_line(2, "LEVE A GAIOLA", C_TXT);
    draw_line(3, "DEFENDA A BARRA", C_TXT);
    draw_skill_line();
    draw_line(5, "M TECLADO", C_TXT);
    draw_line(6, "FOGO JOYSTICK", C_TXT);
    draw_line(7, "H AJUDA", C_TXT);
#else
    draw_line(0, "BAT CAGE", C_TXT);
    draw_bat(28, 34, C_MON, 1);
    draw_bat(82, 34, C_MON, 0);
    draw_egg(61, 40, C_TREAS);
    draw_bar(56, 58, C_PLAYER);
    draw_line(4, "PEGUE O OVO", C_TXT);
    draw_line(5, "LEVE A GAIOLA", C_TXT);
    draw_line(6, "DEFENDA A BARRA", C_TXT);
    draw_skill_line();
    draw_line(8, "M TECLADO", C_TXT);
    draw_line(9, "FOGO JOYSTICK", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
#endif
}

static void draw_skill_line(void)
{
    char buf[32];
#ifdef SG6
    rect(0, 96, 128, 24, C_BG);
#else
    rect(0, 112, 128, 16, C_BG);
#endif
    buf[0] = 0;
    scat(buf, "HAB ");
    hud_pair(buf, "", skill);
    scat(buf, " O/P");
#ifdef SG6
    draw_line(4, buf, C_TXT);
#else
    draw_line(7, buf, C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "8 OVOS QUICAM", C_TXT);
    draw_line(2, "BARRA LIVRE", C_TXT);
    draw_line(3, "PEGUE 1 OVO", C_TXT);
    draw_line(4, "LEVE A GAIOLA", C_TXT);
    draw_line(5, "MORCEGO ATACA", C_TXT);
    draw_line(6, "REBATA NA BARRA", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "8 OVOS QUICAM", C_TXT);
    draw_line(3, "BARRA LIVRE", C_TXT);
    draw_line(4, "PEGUE 1 OVO", C_TXT);
    draw_line(5, "LEVE A GAIOLA", C_TXT);
    draw_line(6, "MORCEGO ATACA", C_TXT);
    draw_line(7, "REBATA NA BARRA", C_TXT);
    draw_line(8, "ECLOSAO PONTUA", C_TXT);
    draw_line(9, "FOGO SOLTA OVO", C_TXT);
    draw_line(10, "HAB 1 A 36", C_TXT);
    draw_line(11, "M VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[32];
    clear_screen();
#ifdef SG6
    draw_line(0, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_line(2, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(3, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ECLO ", hatched);
    hud_pair(buf, " NIV ", level);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M TITULO", C_TXT);
#else
    draw_bat(55, 36, C_MON, 1);
    draw_line(4, "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_line(6, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(7, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ECLO ", hatched);
    hud_pair(buf, " NIV ", level);
    draw_line(8, buf, C_TXT);
    draw_line(10, "M TITULO", C_TXT);
#endif
}

static void setup_level(void)
{
    int i;
    bonus_level = (level % 3 == 0) ? 1 : 0;
    hatched_level = 0;
    lost_level = 0;
    eggs_left = 8;
    phase = 0;
    carrying = -1;
    hatch_timer = 0;
    attackers_active = bonus_level ? 1
        : 1 + (level > 1 ? 1 : 0) + (level > 4 ? 1 : 0);
    for (i = 0; i < 8; i++) {
        egg_alive[i] = 1;
        egg_x[i] = (unsigned char)(8 + i * 14);
        egg_y[i] = (unsigned char)(34 + (i % 3) * 26);
        egg_vx[i] = (i & 1) ? -1 : 1;
        egg_vy[i] = (i & 2) ? -1 : 1;
        prev_egg_x[i] = egg_x[i];
        prev_egg_y[i] = egg_y[i];
    }
    for (i = 0; i < 3; i++) {
        bat_x[i] = (unsigned char)(16 + i * 40);
        bat_y[i] = 22;
        bat_state[i] = (i == 0) ? 0 : 3;
        bat_vx[i] = 1;
        bat_wait[i] = 0;
        prev_bat_x[i] = bat_x[i];
        prev_bat_y[i] = bat_y[i];
    }
    px = 56; py = 120;
    prev_px = px; prev_py = py;
    if (bonus_level)
        set_msg(6);
    draw_scene();
}

static void setup_game(void)
{
    games++;
    score = 0;
    lives = 3;
    level = 1;
    hatched = 0; lost = 0;
    captures = 0; deflects = 0; rescues = 0; completed = 0;
    paused = 0; frame_no = 0;
    msg_id = 0; msg_timer = 0;
    rng_state = 0xACE1U;
    game_state = 2;
    add_score(0);
    setup_level();
}

static void end_game(void)
{
    game_state = 3;
    sfx_doom();
    draw_end();
}

static void level_resolved(void)
{
    if (hatched_level + lost_level < 8)
        return;
    if (hatched_level == 0) {
        end_game();
        return;
    }
    completed++;
    add_score(250 + 50 * hatched_level);
    sfx_fanfare();
    level++;
    setup_level();
}

static void egg_rescued(void)
{
    lost++;
    lost_level++;
    rescues++;
    eggs_left--;
    phase = 0;
    hatch_timer = 0;
    set_msg(4);
    sfx_bad();
    lives--;
    hud_dirty = 1;
    draw_cage();
    if (lives <= 0) {
        end_game();
        return;
    }
    level_resolved();
}

static void egg_hatched(void)
{
    hatched++;
    hatched_level++;
    eggs_left--;
    phase = 0;
    hatch_timer = 0;
    add_score(100);
    set_msg(5);
    sfx_fanfare();
    draw_cage();
    level_resolved();
}

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw <= bx) return 0;
    if (bx + bw <= ax) return 0;
    if (ay + ah <= by) return 0;
    if (by + bh <= ay) return 0;
    return 1;
}

static void step_eggs(void)
{
    int i, period = skill > 12 ? 1 : 2;
    if (frame_no % period != 0)
        return;
    for (i = 0; i < 8; i++) {
        if (!egg_alive[i] || i == carrying)
            continue;
        if (phase == 2 && egg_x[i] == 61
            && egg_y[i] == CAGE_Y + 8)
            continue;
        egg_x[i] = (unsigned char)(egg_x[i] + egg_vx[i]);
        egg_y[i] = (unsigned char)(egg_y[i] + egg_vy[i]);
        if (egg_x[i] <= 3 || egg_x[i] >= 119)
            egg_vx[i] = (signed char)-egg_vx[i];
        if (egg_y[i] <= 21 || egg_y[i] >= 118)
            egg_vy[i] = (signed char)-egg_vy[i];
    }
}

static void step_bats(void)
{
    int i, dive_speed;
    dive_speed = 1;
    if (skill > 18) dive_speed++;
    if (level > 3 && !bonus_level) dive_speed++;
    for (i = 0; i < 3; i++) {
        if (bat_state[i] == 3) {
            if (phase == 2 && i < attackers_active
                && --bat_wait[i] <= 0) {
                bat_state[i] = 0;
                bat_x[i] = (unsigned char)(10 + rnd() % 100);
                bat_y[i] = 22;
            }
            continue;
        }
        if (bat_state[i] == 0) {          /* voando no topo */
            bat_x[i] = (unsigned char)(bat_x[i] + bat_vx[i]);
            if (bat_x[i] <= 3 || bat_x[i] >= 107)
                bat_vx[i] = (signed char)-bat_vx[i];
            if (phase == 2 && i < attackers_active) {
                if (--bat_wait[i] <= 0)
                    bat_state[i] = 1;     /* mergulha */
            }
        } else if (bat_state[i] == 1) {   /* mergulho */
            if (bat_x[i] + 9 < 64) bat_x[i]++;
            else if (bat_x[i] + 9 > 64) bat_x[i]--;
            bat_y[i] = (unsigned char)(bat_y[i] + dive_speed);
            if (phase == 2
                && overlap(bat_x[i], bat_y[i], 18, 8,
                           px - 2, py - 2, BAR_W + 4, 7)) {
                bat_state[i] = 2;         /* rebatido */
                deflects++;
                add_score(25);
                set_msg(3);
                sfx_ok();
            } else if (bat_y[i] >= CAGE_Y - 6) {
                bat_state[i] = 2;
                if (phase == 2) {
                    egg_rescued();
                    return;
                }
            }
        } else {                          /* recua/desiste */
            bat_y[i] = (unsigned char)(bat_y[i] - 2);
            if (bat_y[i] <= 22) {
                bat_y[i] = 22;
                bat_state[i] = 0;
                bat_wait[i] = 90 + (int)(rnd() % 60);
            }
        }
    }
}

static void step_game(int input, int fire_edge)
{
    int i;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (msg_timer > 0 && --msg_timer == 0)
        hud_dirty = 1;

    /* barra livre em qualquer direcao */
    if (input & MOVE_LEFT) px -= 2;
    if (input & MOVE_RIGHT) px += 2;
    if (input & MOVE_UP) py -= 2;
    if (input & MOVE_DOWN) py += 2;
    if (px < 2) px = 2;
    if (px > 110) px = 110;
    if (py < 22) py = 22;
    if (py > 150) py = 150;

    if (fire_edge && phase == 1 && carrying >= 0) {
        egg_x[carrying] = (unsigned char)(px + 5);
        egg_y[carrying] = (unsigned char)(py - 9);
        carrying = -1;
        phase = 0;
        drop_cool = 15;   /* nao recaptura o ovo soltado */
        set_msg(7);
    }

    step_eggs();
    step_bats();
    if (game_state != 2)
        return;

    if (drop_cool > 0)
        drop_cool--;
    if (phase == 0 && drop_cool == 0) {
        for (i = 0; i < 8; i++) {
            if (egg_alive[i]
                && overlap(px, py, BAR_W, 3,
                           egg_x[i], egg_y[i], 6, 8)) {
                carrying = i;
                phase = 1;
                captures++;
                set_msg(1);
                sfx_ok();
                break;
            }
        }
    } else if (phase == 1) {
        if (py >= 146 && px + BAR_W / 2 >= CAGE_X
            && px + BAR_W / 2 <= CAGE_X + 40) {
            egg_alive[carrying] = 0;
            egg_x[carrying] = 61;
            egg_y[carrying] = CAGE_Y + 8;
            carrying = -1;
            phase = 2;
            hatch_timer = 360;
            for (i = 0; i < 3; i++)
                bat_wait[i] = 30 + i * 120;
            set_msg(2);
            sfx_enc();
            draw_cage();
        }
    } else if (phase == 2) {
        if (frame_no % 6 == 0)
            add_score(bonus_level ? 2 : 1);
        if (--hatch_timer <= 0) {
            egg_hatched();
            if (game_state != 2)
                return;
        }
    }

    /* desenho incremental: apaga posicoes anteriores;
     * teto da caverna e gaiola so redesenham se algum
     * sprite passou por cima deles */
    {
        int top_dirty = prev_py < 28 || py < 28;
        int cage_dirty = prev_py > 138 || py > 138;
        rect(prev_px, prev_py, BAR_W, 3, C_BG);
        if (carrying >= 0)
            rect(prev_px + 5, prev_py - 9, 6, 8, C_BG);
        for (i = 0; i < 8; i++)
            if (egg_alive[i] && i != carrying) {
                rect(prev_egg_x[i], prev_egg_y[i], 6, 8, C_BG);
                if (prev_egg_y[i] < 28) top_dirty = 1;
            }
        for (i = 0; i < 3; i++) {
            rect(prev_bat_x[i], prev_bat_y[i], 18, 8, C_BG);
            if (prev_bat_y[i] < 28) top_dirty = 1;
            if (prev_bat_y[i] > 138) cage_dirty = 1;
        }
        if (top_dirty)
                    if (cage_dirty)
            draw_cage();
        else if (phase == 2) {
            rect(CAGE_X, CAGE_Y - 6, 40, 2, C_BG);
            rect(CAGE_X, CAGE_Y - 6,
                 (360 - hatch_timer) / 9, 2, C_ACC);
        }
    }
    for (i = 0; i < 8; i++)
        if (egg_alive[i] && i != carrying)
            draw_egg(egg_x[i], egg_y[i], C_TREAS);
    for (i = 0; i < 3; i++)
        if (bat_state[i] != 3)
            draw_bat(bat_x[i], bat_y[i], C_MON,
                     (frame_no >> 3) & 1);
    draw_bar(px, py, C_PLAYER);
    if (carrying >= 0)
        draw_egg(px + 5, py - 9, C_TREAS);
    prev_px = px; prev_py = py;
    for (i = 0; i < 8; i++) {
        prev_egg_x[i] = egg_x[i];
        prev_egg_y[i] = egg_y[i];
    }
    for (i = 0; i < 3; i++) {
        prev_bat_x[i] = bat_x[i];
        prev_bat_y[i] = bat_y[i];
    }
    if (hud_dirty)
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
    game_state = 0; phase = 0;
    score = 0; hi_score = 0; lives = 3; level = 1; skill = 6;
    hatched = 0; lost = 0; hatched_level = 0; lost_level = 0;
    captures = 0; deflects = 0; rescues = 0; completed = 0;
    games = 0; px = 56; py = 120; carrying = -1;
    hatch_timer = 0; paused = 0; frame_no = 0;
    attackers_active = 1; eggs_left = 8; bonus_level = 0;
    for (i = 0; i < 8; i++) {
        egg_x[i] = 0; egg_y[i] = 0; egg_alive[i] = 0;
        egg_vx[i] = 1; egg_vy[i] = 1;
        prev_egg_x[i] = 0; prev_egg_y[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        bat_x[i] = 0; bat_y[i] = 22; bat_state[i] = 3;
        bat_vx[i] = 1; bat_wait[i] = 0;
        prev_bat_x[i] = 0; prev_bat_y[i] = 22;
    }
    prev_px = px; prev_py = py;
    hud_dirty = 0; msg_id = 0; msg_timer = 0; sound_timer = 0;
    drop_cool = 0;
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
            } else if (ev_char == 'O' || ev_char == 'Y') {
                skill = skill > 1 ? skill - 1 : 36;
                draw_skill_line();
            } else if (ev_char == 'P') {
                skill = skill < 36 ? skill + 1 : 1;
                draw_skill_line();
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
                step_game(input, fire_edge);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
