/*
 * Q*BERT ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Q*Bert
 * para Sinclair ZX81 1K (YRS, 2013, da linha de jogos
 * hires de 1K do Dr Beep) e das regras classicas do
 * jogo: piramide de 28 cubos, pular na diagonal mudando
 * a cor dos cubos ate a cor-alvo, Coily que persegue,
 * Sam que desfaz cores, bolas vermelha e verde, Ugg e
 * Wrongway pelas bordas e discos flutuantes que levam
 * de volta ao topo. Nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som do original foi copiado;
 * desenhos e sons sao originais, feitos para o MC-1000.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 24 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias anteriores: modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental dos cubos vizinhos.
 * Tres versoes do mesmo fonte: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza
 * SG6). Limite duro 16 KB: BSS abaixo de $4000.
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
#define C_TOP0    2
#define C_TOP1    3
#define C_TOP2    1
#define C_SIDEL   0
#define C_SIDER   3
#define C_PLAYER  1
#define C_COILY   3
#define C_SAM     0
#define C_BALLR   3
#define C_BALLG   0
#define C_DISC    1
#define C_DISC2   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_TOP0    1
#define C_TOP1    1
#define C_TOP2    0
#define C_SIDEL   1
#define C_SIDER   0
#define C_PLAYER  0
#define C_COILY   0
#define C_SAM     0
#define C_BALLR   0
#define C_BALLG   0
#define C_DISC    0
#define C_DISC2   1
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_TOP0    3
#define C_TOP1    0
#define C_TOP2    1
#define C_SIDEL   0
#define C_SIDER   3
#define C_PLAYER  1
#define C_COILY   3
#define C_SAM     0
#define C_BALLR   3
#define C_BALLG   0
#define C_DISC    1
#define C_DISC2   3
#define BG_BYTE   0x00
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
    ld      (hl), 0x00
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {5,2,5,0,0},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/*";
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
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {                      /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (input_fire_key) input |= MOVE_FIRE;
    if (!control_joystick_mode) {       /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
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
 * Piramide de 28 cubos (fileiras de 1 a 7). O jogador pula
 * na diagonal entre cubos; pousar muda a cor do cubo rumo
 * a cor-alvo. Padroes por nivel, em ciclo de 4: 1 = um
 * pouso basta e fica; 2 = dois pousos (intermediaria e
 * alvo) e fica; 3 = um pouso, mas pousar de novo desfaz;
 * 4 = dois pousos e pousar de novo volta a intermediaria.
 * Pular para fora custa uma vida. Discos flutuantes dos
 * dois lados (saida dos cubos das pontas da fileira 4)
 * levam de volta ao topo; se o Coily estiver perseguindo
 * de perto, ele pula atras e cai (+500). Inimigos: bola
 * vermelha (fatal), ovo roxo que desce e choca o Coily
 * (cobra que persegue, fatal), Sam verde que desce
 * desfazendo cores (pegar vale 300), bola verde (pegar
 * vale 100 e congela os inimigos) e, do nivel 2, Ugg e
 * Wrongway subindo pelas bordas (fatais). Pontos: 15 na
 * cor intermediaria, 25 na cor-alvo, 50 por disco nao
 * usado e bonus de conclusao de 1000 + 250 por nivel
 * (teto 5000). 3 vidas, vida extra aos 10000.
 * Direcoes sao diagonais: esquerda = cima-esquerda,
 * cima = cima-direita, baixo = baixo-esquerda,
 * direita = baixo-direita. Um pulo por toque. */
#define MAX_EN 4
#define EN_RED 1
#define EN_EGG 2
#define EN_SNAKE 3
#define EN_SAM 4
#define EN_GREEN 5
#define EN_UGG 6
#define EN_WRONG 7

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 nivel */
int level, lives, score, hi_score;
int pr, pc;                       /* cubo do jogador */
int cube_state[28];
int pattern, needed, discs_left, disc_l, disc_r;
int deaths, falls, completed, hops, color_changes;
int sam_caught, green_caught, coily_defeated;
int paused, games, state_timer, frame_no;
int frozen_timer, invuln_timer, extra_given;
int en_type[MAX_EN], en_r[MAX_EN], en_c[MAX_EN];
int enemy_timer, spawn_timer, spawn_count;
static int hop_timer, hop_r, hop_c, last_dir;
static int hud_dirty;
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
    if (score > hi_score)
        hi_score = score;
}

static void add_score(int n)
{
    score += n;
    if (score >= 10000 && !extra_given) {
        extra_given = 1;
        lives++;
        hud_dirty = 1;
    }
    mirror_score();
    hud_dirty = 1;
}

static int cube_idx(int r, int c)
{
    return r * (r + 1) / 2 + c;
}

static int cube_cx(int r, int c)
{
    return 64 + c * 16 - r * 8;
}

static int cube_cy(int r)
{
    return 40 + r * 20;
}

static void plot_l(int x, int y, unsigned char c)
{
    if (x < 0 || x >= 128 || y < 0 || y >= 192)
        return;
#ifdef SG6
    sg_plot_el(x >> 1, y >> 2, c);
#else
#ifdef MONO
    plot_raw(x, y, c ? 3 : 0);
#else
    plot_raw(x, y, c);
#endif
#endif
}

static void bg_fill(void)
{
#if defined(SG6) || defined(MONO)
    clear_screen();
#else
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
    ld      (hl), 0xAA
    ldir
#endasm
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
#asm
    push bc
    push de
    push hl
    ld hl, 0x8000
    ld de, 0x8001
    ld bc, 31
    ld (hl), 0
    ldir
    pop hl
    pop de
    pop bc
#endasm
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "N");
    num_to_str(num, level); scat(buf, num);
    mini_text(36, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(52, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "P ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 3, buf, C_TXT, 1);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(52, 3, buf, C_TXT, 1);
    scopy(buf, "V ");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(104, 3, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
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

/* ---------------- desenho da piramide e dos bichos ------------- */

static unsigned char top_color(int st)
{
    if (st >= needed)
        return C_TOP2;
    if (st == 1)
        return C_TOP1;
    return C_TOP0;
}

#ifndef SG6
/* cubo pre-renderizado 20 fileiras x 5 bytes (cx e multiplo
 * de 8, alinhamento fixo); classe 0 inicial, 1 intermediaria,
 * 2 alvo. Desenho proprio, gerado da geometria do cubo. */
static const unsigned char cube_bmp[3][20][5] =
#ifdef MONO
{{{255,255,63,255,255},{255,243,243,255,255},{255,63,255,63,255},{243,255,255,243,255},{63,255,255,255,63},{51,255,255,240,63},{63,63,255,0,63},{63,243,240,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{15,255,0,0,63},{240,255,0,0,255},{255,15,0,15,255},{255,240,0,255,255},{255,255,15,255,255}},{{255,255,63,255,255},{255,252,207,255,255},{255,51,51,63,255},{252,204,204,207,255},{51,51,51,51,63},{60,204,204,204,63},{63,51,51,0,63},{63,252,204,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{15,255,0,0,63},{240,255,0,0,255},{255,15,0,15,255},{255,240,0,255,255},{255,255,15,255,255}},{{255,255,63,255,255},{255,240,3,255,255},{255,0,0,63,255},{240,0,0,3,255},{0,0,0,0,63},{48,0,0,0,63},{63,0,0,0,63},{63,240,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{63,255,0,0,63},{15,255,0,0,63},{240,255,0,0,255},{255,15,0,15,255},{255,240,0,255,255},{255,255,15,255,255}}};
#else
{{{170,170,234,170,170},{170,175,254,170,170},{170,255,255,234,170},{175,255,255,254,170},{255,255,255,255,234},{15,255,255,255,234},{0,255,255,255,234},{0,15,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{160,0,255,255,170},{170,0,255,250,170},{170,160,255,170,170},{170,170,250,170,170}},{{170,170,42,170,170},{170,160,2,170,170},{170,0,0,42,170},{160,0,0,2,170},{0,0,0,0,42},{0,0,0,3,234},{0,0,0,63,234},{0,0,3,255,234},{0,0,63,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{160,0,255,255,170},{170,0,255,250,170},{170,160,255,170,170},{170,170,250,170,170}},{{170,170,106,170,170},{170,165,86,170,170},{170,85,85,106,170},{165,85,85,86,170},{85,85,85,85,106},{5,85,85,87,234},{0,85,85,127,234},{0,5,87,255,234},{0,0,127,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{0,0,255,255,234},{160,0,255,255,170},{170,0,255,250,170},{170,160,255,170,170},{170,170,250,170,170}}};
#endif
#endif

static void draw_cube(int r, int c)
{
    int cx = cube_cx(r, c);
    int cy = cube_cy(r);
    int st = cube_state[cube_idx(r, c)];
    int cls = st >= needed ? 2 : st;
#ifdef SG6
    /* cubo em elementos pre-renderizado: 6 fileiras x 9
     * colunas, cor uniforme por bloco 2x3 (a cor e do byte),
     * 3 variantes de alinhamento (fileira da piramide mod 3)
     * x 3 classes de topo. Desenho proprio. */
    static const unsigned char sg_cube[3][3][6][9] = {{{{4,4,4,2,2,4,4,4,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}},{{4,4,4,3,3,4,4,4,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}},{{4,4,4,1,1,4,4,4,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}}},{{{4,4,4,2,2,4,4,4,4},{2,2,2,2,2,2,2,2,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}},{{4,4,4,3,3,4,4,4,4},{3,3,3,3,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}},{{4,4,4,1,1,4,4,4,4},{1,1,1,1,1,1,1,1,4},{0,0,0,0,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}}},{{{4,4,4,2,2,4,4,4,4},{0,0,2,2,2,2,2,2,4},{0,0,2,2,2,2,2,2,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}},{{4,4,4,3,3,4,4,4,4},{0,0,3,3,3,3,3,3,4},{0,0,3,3,3,3,3,3,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}},{{4,4,4,1,1,4,4,4,4},{0,0,1,1,1,1,1,1,4},{0,0,1,1,1,1,1,1,4},{0,0,0,0,3,3,3,3,4},{4,4,0,0,3,3,3,4,4},{4,4,4,4,4,4,4,4,4}}}};
    int ex, ey;
    for (ey = 0; ey < 6; ey++)
        for (ex = 0; ex < 9; ex++)
            sg_plot_el(cx / 2 - 4 + ex, cy / 4 - 2 + ey,
                       sg_cube[r % 3][cls][ey][ex]);
#else
    unsigned char *dst =
        (unsigned char *)(0x8000 + (cy - 7) * 32 + cx / 4 - 2);
    int row;
    for (row = 0; row < 20; row++) {
        dst[0] = cube_bmp[cls][row][0];
        dst[1] = cube_bmp[cls][row][1];
        dst[2] = cube_bmp[cls][row][2];
        dst[3] = cube_bmp[cls][row][3];
        dst[4] = (dst[4] & 0x3F) | (cube_bmp[cls][row][4] & 0xC0);
        dst += 32;
    }
#endif
}

static const char *spr_player[9] = {
    ".11111..", "1111111.", "11.11111", "11111122",
    "1111112.", ".11111..", "..1.1...", ".11.11..", "........"
};
static const char *spr_snake[9] = {
    ".11111..", "11.1111.", "111111..", ".111....",
    "..111...", ".11111..", "1111111.", "1111111.", "........"
};
static const char *spr_ball[9] = {
    "........", "..111...", ".11111..", ".12111..",
    ".11111..", "..111...", "........", "........", "........"
};
static const char *spr_sam[9] = {
    "..222...", ".22222..", ".11111..", "11.1.11.",
    ".11111..", "..111...", ".1...1..", "11...11.", "........"
};
static const char *spr_ugg[9] = {
    "1......1", ".111111.", "11.11.11", ".111111.",
    "..1111..", ".1.11.1.", "1......1", "........", "........"
};

static void draw_sprite(int cx, int cy, const char **spr,
                        unsigned char main_c, unsigned char acc_c)
{
    int r, col;
    for (r = 0; r < 9; r++)
        for (col = 0; col < 8; col++) {
            char ch = spr[r][col];
            if (ch == '1')
                plot_l(cx - 4 + col, cy - 8 + r, main_c);
            else if (ch == '2')
                plot_l(cx - 4 + col, cy - 8 + r, acc_c);
        }
}

static void draw_disc_at(int cx, int cy)
{
    int dy, hw;
    for (dy = -2; dy <= 2; dy++) {
        hw = 7 - (dy < 0 ? -dy : dy) * 2;
        rect(cx - hw, cy + dy, hw * 2 + 1, 1,
             (dy & 1) ? C_DISC : C_DISC2);
    }
}

static void draw_discs(void)
{
    if (disc_l)
        draw_disc_at(22, cube_cy(3) - 6);
    if (disc_r)
        draw_disc_at(106, cube_cy(3) - 6);
}

static void draw_enemy(int i)
{
    int cx, cy;
    if (!en_type[i])
        return;
    cx = cube_cx(en_r[i], en_c[i]);
    cy = cube_cy(en_r[i]) - 4;
    if (en_type[i] == EN_SNAKE)
        draw_sprite(cx, cy, spr_snake, C_COILY, C_TXT);
    else if (en_type[i] == EN_SAM)
        draw_sprite(cx, cy, spr_sam, C_SAM, C_TXT);
    else if (en_type[i] == EN_UGG || en_type[i] == EN_WRONG)
        draw_sprite(cx, cy, spr_ugg, C_COILY, C_TXT);
    else if (en_type[i] == EN_GREEN)
        draw_sprite(cx, cy, spr_ball, C_BALLG, C_TXT);
    else
        draw_sprite(cx, cy, spr_ball, C_BALLR, C_TXT);
}

static void draw_player_at(int cx, int cy)
{
    if (invuln_timer > 0 && (frame_no & 4))
        return;                         /* pisca ao renascer */
    draw_sprite(cx, cy, spr_player, C_PLAYER, C_BALLR);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAX_EN; i++)
        draw_enemy(i);
    draw_player_at(cube_cx(pr, pc), cube_cy(pr) - 4);
}

/* redesenha so o cubo e o vizinho de cima (incremental) */
static void redraw_around(int r, int c)
{
    draw_cube(r, c);
    if (r > 0 && c > 0)
        draw_cube(r - 1, c - 1);
    if (r > 0 && c < r)
        draw_cube(r - 1, c);
    draw_discs();
    draw_entities();
}

static void draw_scene(void)
{
    int r, c;
    bg_fill();
    for (r = 0; r <= 6; r++)
        for (c = 0; c <= r; c++)
            draw_cube(r, c);
    draw_discs();
    draw_entities();
    draw_hud();
}

/* ---------------- regras --------------------------------------- */

static void clear_enemies(void)
{
    int i;
    for (i = 0; i < MAX_EN; i++)
        en_type[i] = 0;
}

static void load_level(void)
{
    int i;
    pattern = ((level - 1) & 3) + 1;
    needed = (pattern == 2 || pattern == 4) ? 2 : 1;
    for (i = 0; i < 28; i++)
        cube_state[i] = 0;
    cube_state[0] = needed;     /* cubo do topo ja nasce alvo */
    disc_l = 1;
    disc_r = 1;
    discs_left = 2;
    pr = 0; pc = 0;
    hop_timer = 0;
    last_dir = -1;
    clear_enemies();
    frozen_timer = 0;
    invuln_timer = 30;
    enemy_timer = 25;
    spawn_timer = 100;
    spawn_count = 0;
    draw_scene();
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    level = 1;
    deaths = 0; falls = 0; completed = 0;
    hops = 0; color_changes = 0;
    sam_caught = 0; green_caught = 0; coily_defeated = 0;
    extra_given = 0;
    paused = 0;
    games++;
    rng_state ^= (unsigned int)(ticks + 0xACE1U);
    mirror_score();
    game_state = 2;
    load_level();
}

static void draw_title(void)
{
    int r, c, i;
    bg_fill();
    draw_line(0, "Q*BERT", C_TXT);
    for (i = 0; i < 28; i++)
        cube_state[i] = (i & 1) ? 1 : 0;
    needed = 2;
    disc_l = 1; disc_r = 1;
    clear_enemies();
    pr = 0; pc = 0;
    invuln_timer = 0;
    for (r = 0; r <= 6; r++)
        for (c = 0; c <= r; c++)
            draw_cube(r, c);
    draw_discs();
    draw_player_at(cube_cx(0, 0), cube_cy(0) - 4);
#ifdef SG6
    draw_small_centered(45, "M COMECA H AJUDA");
#else
    draw_small_centered(176, "M COMECA  H AJUDA");
    draw_small_centered(184, "FOGO DO JOYSTICK COMECA");
#endif
}

static void draw_help(void)
{
    bg_fill();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "MUDE TODOS OS", C_TXT);
    draw_line(2, "CUBOS P A COR", C_TXT);
    draw_line(3, "ALVO PULANDO", C_TXT);
    draw_line(4, "O CIMA-ESQ", C_TXT);
    draw_line(5, "Q CIMA-DIR", C_TXT);
    draw_line(6, "A BAIXO-ESQ", C_TXT);
    draw_line(7, "P BAIXO-DIR", C_TXT);
    draw_line(8, "DISCOS SALVAM", C_TXT);
    draw_line(9, "EVITE O COILY", C_TXT);
    draw_line(10, "SAM DESFAZ COR", C_TXT);
#ifdef SG6
    draw_small_centered(45, "M VOLTA");
#else
    draw_small_centered(184, "M VOLTA");
#endif
}

static void draw_end(void)
{
    char buf[32], num[10];
    bg_fill();
    draw_line(1, "FIM DE JOGO", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M TITULO", C_TXT);
}

static void die(int fell)
{
    deaths++;
    lives--;
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) {
        lives = 0;
        game_state = 3;
        mirror_score();
        draw_end();
        return;
    }
    if (fell) {
        pr = 0; pc = 0;
    }
    clear_enemies();
    frozen_timer = 0;
    invuln_timer = 60;
    spawn_timer = 120;
    hop_timer = 0;
    draw_scene();
}

static int all_target(void)
{
    int i;
    for (i = 0; i < 28; i++)
        if (cube_state[i] < needed)
            return 0;
    return 1;
}

static void complete_level(void)
{
    int bonus = 1000 + 250 * (level - 1);
    char buf[32], num[10];
    if (bonus > 5000)
        bonus = 5000;
    add_score(bonus + discs_left * 50);
    completed++;
    level++;
    sfx_fanfare();
    game_state = 4;
    state_timer = 75;
    draw_scene();
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
#ifdef SG6
    mini_text(20, 22, buf, C_TXT);
#else
    draw_small_centered(88, buf);
#endif
}

/* contato jogador x inimigo no mesmo cubo; 1 se morreu */
static int check_contacts(void)
{
    int i;
    for (i = 0; i < MAX_EN; i++) {
        if (!en_type[i])
            continue;
        if (en_r[i] != pr || en_c[i] != pc)
            continue;
        if (en_type[i] == EN_SAM) {
            en_type[i] = 0;
            sam_caught++;
            add_score(300);
            sfx_enc();
            redraw_around(pr, pc);
        } else if (en_type[i] == EN_GREEN) {
            en_type[i] = 0;
            green_caught++;
            frozen_timer = 150;
            add_score(100);
            sfx_ok();
            redraw_around(pr, pc);
        } else if (invuln_timer <= 0) {
            die(0);
            return 1;
        }
    }
    return 0;
}

static void land_on_cube(void)
{
    int idx = cube_idx(pr, pc);
    int st = cube_state[idx];
    if (st < needed) {
        cube_state[idx] = st + 1;
        color_changes++;
        add_score(cube_state[idx] >= needed ? 25 : 15);
        sfx_ok();
    } else if (pattern == 3 || pattern == 4) {
        cube_state[idx] = needed == 1 ? 0 : 1;
        color_changes++;
        add_score(15);
        sfx_bad();
    }
    redraw_around(pr, pc);
    if (check_contacts())
        return;
    if (all_target())
        complete_level();
}

static void ride_disc(int left)
{
    int i, dist;
    if (left)
        disc_l = 0;
    else
        disc_r = 0;
    discs_left--;
    hops++;
    /* Coily perseguindo de perto pula atras e cai */
    for (i = 0; i < MAX_EN; i++)
        if (en_type[i] == EN_SNAKE) {
            dist = en_r[i] - pr;
            if (dist < 0) dist = -dist;
            dist += en_c[i] - pc < 0 ? pc - en_c[i]
                                     : en_c[i] - pc;
            if (dist <= 2) {
                coily_defeated++;
                add_score(500);
                clear_enemies();
                spawn_timer = 150;
            }
            break;
        }
    pr = 0; pc = 0;
    invuln_timer = 30;
    sfx_fanfare();
    draw_scene();
    if (check_contacts())
        return;
    if (all_target())
        complete_level();
}

/* dir: 0 cima-esq 1 cima-dir 2 baixo-esq 3 baixo-dir */
static void try_hop(int dir)
{
    int nr = pr, nc = pc;
    if (dir == 0) { nr = pr - 1; nc = pc - 1; }
    else if (dir == 1) { nr = pr - 1; nc = pc; }
    else if (dir == 2) { nr = pr + 1; nc = pc; }
    else { nr = pr + 1; nc = pc + 1; }
    if (pr == 3 && pc == 0 && dir == 0 && disc_l) {
        ride_disc(1);
        return;
    }
    if (pr == 3 && pc == 3 && dir == 1 && disc_r) {
        ride_disc(0);
        return;
    }
    hops++;
    if (nr < 0 || nr > 6 || nc < 0 || nc > nr) {
        falls++;
        die(1);
        return;
    }
    hop_r = nr;
    hop_c = nc;
    hop_timer = 4;
}

static void spawn_enemy(void)
{
    int i, type, snake_on = 0;
    for (i = 0; i < MAX_EN; i++)
        if (en_type[i] == EN_SNAKE || en_type[i] == EN_EGG)
            snake_on = 1;
    type = EN_RED;
    if (spawn_count == 0)
        type = EN_EGG;
    else if (spawn_count == 2)
        type = EN_SAM;
    else if (spawn_count == 4)
        type = EN_GREEN;
    else if (spawn_count == 5 && level >= 2)
        type = (rnd() & 1) ? EN_UGG : EN_WRONG;
    else {
        unsigned int r = rnd() % 10;
        if (r < 4) type = EN_RED;
        else if (r < 6) type = EN_SAM;
        else if (r < 7) type = EN_GREEN;
        else if (r < 8 && level >= 2)
            type = (rnd() & 1) ? EN_UGG : EN_WRONG;
        else type = EN_EGG;
    }
    if (type == EN_EGG && snake_on)
        type = EN_RED;
    for (i = 0; i < MAX_EN; i++)
        if (!en_type[i]) {
            en_type[i] = type;
            if (type == EN_UGG) {
                en_r[i] = 6; en_c[i] = 0;
            } else if (type == EN_WRONG) {
                en_r[i] = 6; en_c[i] = 6;
            } else {
                en_r[i] = 1;
                en_c[i] = (int)(rnd() & 1);
            }
            spawn_count++;
            redraw_around(en_r[i], en_c[i]);
            return;
        }
}

static void step_enemies(void)
{
    int i, period;
    if (frozen_timer > 0)
        return;
    if (--enemy_timer > 0)
        return;
    period = 27 - level * 2;
    if (period < 13)
        period = 13;
    enemy_timer = period;
    for (i = 0; i < MAX_EN; i++) {
        int orr, occ, nr, nc;
        if (!en_type[i])
            continue;
        orr = en_r[i]; occ = en_c[i];
        nr = orr; nc = occ;
        if (en_type[i] == EN_SNAKE) {
            static const signed char dr[4] = {-1, -1, 1, 1};
            static const signed char dc[4] = {-1, 0, 0, 1};
            int d, best = 99;
            for (d = 0; d < 4; d++) {
                int tr = orr + dr[d], tc = occ + dc[d];
                int dist;
                if (tr < 0 || tr > 6 || tc < 0 || tc > tr)
                    continue;
                dist = tr - pr;
                if (dist < 0) dist = -dist;
                dist += tc - pc < 0 ? pc - tc : tc - pc;
                if (dist < best) {
                    best = dist;
                    nr = tr; nc = tc;
                }
            }
        } else if (en_type[i] == EN_UGG) {
            nr = orr - 1; nc = occ;
        } else if (en_type[i] == EN_WRONG) {
            nr = orr - 1; nc = occ - 1;
        } else {
            nr = orr + 1;
            nc = occ + (int)(rnd() & 1);
        }
        if (nr < 0 || nr > 6 || nc < 0 || nc > nr) {
            en_type[i] = 0;
            redraw_around(orr, occ);
            continue;
        }
        en_r[i] = nr; en_c[i] = nc;
        if (en_type[i] == EN_EGG && nr == 6)
            en_type[i] = EN_SNAKE;      /* chocou o Coily */
        if (en_type[i] == EN_SAM) {
            int idx = cube_idx(nr, nc);
            if (cube_state[idx] > 0)
                cube_state[idx]--;      /* desfaz a cor */
        }
        redraw_around(orr, occ);
        redraw_around(nr, nc);
        if (check_contacts())
            return;
        if (game_state != 2)
            return;
    }
}

static void step_game(int input)
{
    int dir = -1;
    frame_no++;
    if (invuln_timer > 0) {
        invuln_timer--;
        if ((invuln_timer & 7) == 0)
            redraw_around(pr, pc);
    }
    if (frozen_timer > 0)
        frozen_timer--;
    if (hop_timer > 0) {
        static int prev_cx, prev_cy;
        int t = 4 - hop_timer;
        int x0 = cube_cx(pr, pc), y0 = cube_cy(pr) - 4;
        int x1 = cube_cx(hop_r, hop_c), y1 = cube_cy(hop_r) - 4;
        int cx = x0 + (x1 - x0) * t / 4;
        int cy = y0 + (y1 - y0) * t / 4 - (t < 2 ? t * 3
                                                 : (4 - t) * 3);
        hop_timer--;
        if (t == 0) {
            draw_cube(pr, pc);
            if (pr > 0 && pc > 0)
                draw_cube(pr - 1, pc - 1);
            if (pr > 0 && pc < pr)
                draw_cube(pr - 1, pc);
            draw_discs();
        } else
            rect(prev_cx - 4, prev_cy - 8, 8, 9, C_BG);
        {
            int i;
            for (i = 0; i < MAX_EN; i++)
                draw_enemy(i);
        }
        draw_player_at(cx, cy);
        prev_cx = cx; prev_cy = cy;
        if (hop_timer == 0) {
            pr = hop_r; pc = hop_c;
            land_on_cube();
            if (game_state != 2)
                return;
        }
    } else {
        if (input & MOVE_LEFT) dir = 0;
        else if (input & MOVE_UP) dir = 1;
        else if (input & MOVE_DOWN) dir = 2;
        else if (input & MOVE_RIGHT) dir = 3;
        if (dir >= 0 && dir != last_dir)
            try_hop(dir);
        last_dir = dir;
        if (game_state != 2)
            return;
    }
    if (--spawn_timer <= 0) {
        int interval = 210 - level * 15;
        if (interval < 120)
            interval = 120;
        spawn_timer = interval;
        spawn_enemy();
    }
    step_enemies();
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
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    pr = 0; pc = 0;
    deaths = 0; falls = 0; completed = 0;
    hops = 0; color_changes = 0;
    sam_caught = 0; green_caught = 0; coily_defeated = 0;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    frozen_timer = 0; invuln_timer = 0; extra_given = 0;
    hop_timer = 0; last_dir = -1; hud_dirty = 0;
    clear_enemies();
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
        int input;
        poll_input();
        input = read_input();
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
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
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                game_state = 2;
                load_level();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0;
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifdef SG6
                    mini_text(24, 22, "PAUSA", C_TXT);
#else
                    draw_small_centered(88, "PAUSA");
#endif
                } else
                    draw_scene();
            } else if (!paused) {
                step_game(input);
            }
        }
        frame_wait();
    }
    return 0;
}
