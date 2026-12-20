/*
 * SLIPPERY SID ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), das regras do classico jogo da cobra do
 * Sinclair ZX81: Sid desliza sem parar pelo campo e o
 * jogador muda o rumo dele para comer as macas; cada
 * maca faz Sid crescer e o jogo acelerar; bater na
 * parede, num bloco ou no proprio corpo custa uma vida.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou
 * som do original foi copiado; desenhos, campo, blocos
 * e sons sao originais, feitos para o MC-1000.
 * Acrescentados e declarados no README: 3 vidas, niveis
 * com blocos, maca dourada temporaria, pausa e joystick.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 19 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (cabeca nova e cauda
 * apagada). Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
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
#define C_SNAKE   0
#define C_HEAD    1
#define C_FOOD    3
#define C_BONUS   1
#define C_OBST    2
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_SNAKE   0
#define C_HEAD    0
#define C_FOOD    0
#define C_BONUS   0
#define C_OBST    0
#define BG_BYTE   0xFF
#else
#define C_BG      0
#define C_TXT     1
#define C_WALL    2
#define C_SNAKE   1
#define C_HEAD    3
#define C_FOOD    3
#define C_BONUS   1
#define C_OBST    2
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
 * Campo 28x20 celulas de 4x8 px logicos (x=8..119,
 * y=16..175; no SG6 cada celula e 2x2 elementos). Sid
 * anda sem parar, uma celula por passo; o jogador so
 * muda o rumo (sem meia-volta). Maca: 10 pontos e +1 de
 * comprimento. A cada 5 macas vem uma maca dourada
 * temporaria: 50 pontos e +3. A cada 8 macas sobe o
 * nivel: Sid acelera e surgem blocos no campo. Parede,
 * bloco ou o proprio corpo: perde uma das 3 vidas. */
#define COLS 28
#define ROWS 20
#define FIELD_X 8
#define FIELD_Y 16
#define CELL_W 4
#define CELL_H 8
#define MAX_LEN 220

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 nivel */
int level, lives, score, hi_score;
int snake_len, dir, pending_dir, head_x, head_y;
int food_x, food_y, food_type, food_timer;
int eaten, deaths, paused, games, state_timer, frame_no;
int step_period, grow_pending;
unsigned char snake_x[MAX_LEN];
unsigned char snake_y[MAX_LEN];
static int step_count, hud_dirty, sound_timer;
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
    mini_text(28, 0, buf, C_TXT);
    scopy(buf, "T");
    num_to_str(num, snake_len); scat(buf, num);
    mini_text(40, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(54, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 14, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 3, buf, C_TXT, 1);
    scopy(buf, "NV");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(56, 3, buf, C_TXT, 1);
    scopy(buf, "TAM");
    num_to_str(num, snake_len); scat(buf, num);
    draw_text_xy(80, 3, buf, C_TXT, 1);
    scopy(buf, "VD");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(108, 3, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

static int is_wall(int cx, int cy)
{
    if (cx <= 0 || cy <= 0 || cx >= COLS - 1 || cy >= ROWS - 1)
        return 1;
    if (level >= 2) {
        if (cx == 7 && cy >= 4 && cy <= 7) return 1;
        if (cx == 20 && cy >= 12 && cy <= 15) return 1;
    }
    if (level >= 3) {
        if (cx == 20 && cy >= 4 && cy <= 7) return 1;
        if (cx == 7 && cy >= 12 && cy <= 15) return 1;
    }
    if (level >= 4) {
        if (cy == 5 && cx >= 11 && cx <= 16) return 1;
        if (cy == 14 && cx >= 11 && cx <= 16) return 1;
    }
    if (level >= 5) {
        if (cx == 13 && cy >= 8 && cy <= 11 && cy != 10)
            return 1;
        if (cx == 14 && cy >= 8 && cy <= 11 && cy != 10)
            return 1;
    }
    return 0;
}

static int on_snake(int cx, int cy, int skip_tail)
{
    int i, n = snake_len;
    if (skip_tail && grow_pending == 0)
        n--;
    for (i = 0; i < n; i++)
        if (snake_x[i] == cx && snake_y[i] == cy)
            return 1;
    return 0;
}

static void draw_cell_bg(int cx, int cy)
{
    int x = FIELD_X + cx * CELL_W;
    int y = FIELD_Y + cy * CELL_H;
#ifdef SG6
    if (is_wall(cx, cy))
        rect_el(x >> 1, y >> 2, 2, 2, C_WALL);
    else
        rect_el(x >> 1, y >> 2, 2, 2, C_BG);
#else
    if (is_wall(cx, cy)) {
        rect(x, y, CELL_W, CELL_H, C_WALL);
        rect(x, y + 3, CELL_W, 1, C_BG);
    } else
        rect(x, y, CELL_W, CELL_H, C_BG);
#endif
}

static void draw_seg(int cx, int cy, int is_head)
{
    int x = FIELD_X + cx * CELL_W;
    int y = FIELD_Y + cy * CELL_H;
#ifdef SG6
    rect_el(x >> 1, y >> 2, 2, 2, is_head ? C_HEAD : C_SNAKE);
    if (is_head)
        sg_plot_el((x >> 1) + 1, y >> 2, C_BG);
#else
    rect(x, y + 1, CELL_W, CELL_H - 2,
         is_head ? C_HEAD : C_SNAKE);
    if (is_head) {
        rect(x + 1, y + 2, 1, 1, C_BG);
        rect(x + 2, y + 2, 1, 1, C_BG);
    } else
        rect(x + 1, y + 3, 2, 2, C_BG);
#endif
}

static void draw_food(void)
{
    int x = FIELD_X + food_x * CELL_W;
    int y = FIELD_Y + food_y * CELL_H;
#ifdef SG6
    rect_el(x >> 1, y >> 2, 2, 2,
            food_type ? C_BONUS : C_FOOD);
    sg_plot_el(x >> 1, y >> 2, C_BG);
#else
    rect(x + 1, y, 1, 2, C_SNAKE);          /* cabinho */
    rect(x, y + 2, CELL_W, 5, food_type ? C_BONUS : C_FOOD);
    rect(x + 1, y + 3, 1, 1, C_BG);         /* brilho */
#endif
}

static void draw_scene(void)
{
    int cx, cy, i;
    clear_screen();
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell_bg(cx, cy);
    draw_food();
    for (i = snake_len - 1; i >= 0; i--)
        draw_seg(snake_x[i], snake_y[i], i == 0);
    draw_hud();
#ifndef SG6
    draw_small_centered(182, "COMA AS MACAS");
#endif
}

static void place_food(void)
{
    int tries, cx, cy;
    food_type = ((eaten + 1) % 5 == 0) ? 1 : 0;
    food_timer = food_type ? 360 : 0;
    for (tries = 0; tries < 300; tries++) {
        cx = 1 + (rnd() % (COLS - 2));
        cy = 1 + (rnd() % (ROWS - 2));
        if (!is_wall(cx, cy) && !on_snake(cx, cy, 0)) {
            food_x = cx;
            food_y = cy;
            return;
        }
    }
    food_x = 2;
    food_y = 2;
}

static void reset_snake(void)
{
    int i;
    snake_len = 5;
    dir = 2;
    pending_dir = 2;
    grow_pending = 0;
    for (i = 0; i < snake_len; i++) {
        snake_x[i] = (unsigned char)(14 - i);
        snake_y[i] = 10;
    }
    head_x = 14;
    head_y = 10;
    step_count = 0;
    step_period = 7 - level;
    if (step_period < 2) step_period = 2;
    place_food();
    hud_dirty = 1;
    draw_scene();
}

static void load_level(void)
{
    reset_snake();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    eaten = 0;
    deaths = 0;
    paused = 0;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_level();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "SLIPPERY SID", C_TXT);
    draw_line(1, "ZX81 A COBRA", C_TXT);
#ifdef SG6
    for (i = 0; i < 8; i++)
        rect_el(16 + i * 2, 20 + (i & 1) * 2, 2, 2,
                i == 7 ? C_HEAD : C_SNAKE);
    rect_el(48, 20, 2, 2, C_FOOD);
    draw_small_centered(30, "COMA AS MACAS");
    draw_small_centered(36, "H AJUDA");
    draw_small_centered(42, "M/FOGO COMECA");
#else
    for (i = 0; i < 9; i++)
        draw_seg(5 + i, 9 + (i & 1), i == 8);
    food_x = 22; food_y = 9; food_type = 0;
    draw_food();
    draw_small_centered(118, "COMA AS MACAS");
    draw_small_centered(130, "NAO BATA NA PAREDE");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(146, buf);
    draw_small_centered(162, "H AJUDA");
    draw_small_centered(180, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "SID ANDA SEM PARAR");
    draw_small_centered(18, "COMA AS MACAS");
    draw_small_centered(24, "CADA MACA: CRESCE");
    draw_small_centered(30, "DOURADA VALE 50");
    draw_small_centered(36, "PAREDE OU CORPO: MORRE");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(2, "SID ANDA SEM PARAR", C_TXT);
    draw_line(3, "VOCE MUDA O RUMO", C_TXT);
    draw_line(4, "Q A O P OU 5 6 7 8", C_TXT);
    draw_line(5, "COMA AS MACAS", C_TXT);
    draw_line(6, "CADA MACA: +1 TAMANHO", C_TXT);
    draw_line(7, "MACA DOURADA: 50 PTS", C_TXT);
    draw_line(8, "PAREDE OU CORPO MATA", C_TXT);
    draw_line(9, "A CADA NIVEL ACELERA", C_TXT);
    draw_line(10, "ENTER PAUSA T SAI", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(2, buf, C_TXT);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " MACAS ");
    num_to_str(num, eaten); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_level_msg(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(1, "NIVEL COMPLETO!", C_TXT);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(5, buf, C_TXT);
}

static void die(void)
{
    deaths++;
    lives--;
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3;
        mirror_score();
        draw_end();
        return;
    }
    reset_snake();
}

static void step_snake(void)
{
    static const signed char dx[5] = {0, 0, 1, 0, -1};
    static const signed char dy[5] = {0, -1, 0, 1, 0};
    int nx, ny, i, tail_x, tail_y, old_head_x, old_head_y, grew;
    dir = pending_dir;
    nx = snake_x[0] + dx[dir];
    ny = snake_y[0] + dy[dir];
    if (is_wall(nx, ny) || on_snake(nx, ny, 1)) {
        die();
        return;
    }
    tail_x = snake_x[snake_len - 1];
    tail_y = snake_y[snake_len - 1];
    old_head_x = snake_x[0];
    old_head_y = snake_y[0];
    grew = 0;
    if (grow_pending > 0 && snake_len < MAX_LEN) {
        snake_len++;
        grow_pending--;
        grew = 1;
    }
    for (i = snake_len - 1; i > 0; i--) {
        snake_x[i] = snake_x[i - 1];
        snake_y[i] = snake_y[i - 1];
    }
    snake_x[0] = (unsigned char)nx;
    snake_y[0] = (unsigned char)ny;
    head_x = nx;
    head_y = ny;
    /* desenho incremental: apaga a cauda (se nao cresceu),
     * a cabeca antiga vira corpo e a nova cabeca entra */
    if (!grew
        && !(tail_x == nx && tail_y == ny))
        draw_cell_bg(tail_x, tail_y);
    draw_seg(old_head_x, old_head_y, 0);
    draw_seg(nx, ny, 1);
    if (nx == food_x && ny == food_y) {
        eaten++;
        if (food_type) {
            score += 50;
            grow_pending += 3;
            sfx_fanfare();
        } else {
            score += 10;
            grow_pending += 1;
            sfx_ok();
        }
        mirror_score();
        hud_dirty = 1;
        if (eaten % 8 == 0) {
            level++;
            game_state = 4;
            state_timer = 60;
            draw_level_msg();
            return;
        }
        place_food();
        draw_food();
        draw_seg(nx, ny, 1);
    }
}

static void step_game(int input)
{
    int want = 0;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (input & MOVE_UP) want = 1;
    else if (input & MOVE_DOWN) want = 3;
    else if (input & MOVE_LEFT) want = 4;
    else if (input & MOVE_RIGHT) want = 2;
    if (want != 0) {
        int opposite = dir + 2;
        if (opposite > 4) opposite -= 4;
        if (want != opposite)
            pending_dir = want;
    }
    if (food_type && food_timer > 0) {
        food_timer--;
        if (food_timer == 0) {
            draw_cell_bg(food_x, food_y);
            food_type = 0;
            place_food();
            food_type = 0;
            draw_food();
        } else if ((food_timer & 15) == 0) {
            if (food_timer & 16)
                draw_food();
            else
                draw_cell_bg(food_x, food_y);
        }
    }
    step_count++;
    if (step_count >= step_period) {
        step_count = 0;
        step_snake();
        if (game_state != 2)
            return;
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
    int i;
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    snake_len = 5;
    dir = 2;
    pending_dir = 2;
    head_x = 14;
    head_y = 10;
    food_x = 22;
    food_y = 10;
    food_type = 0;
    food_timer = 0;
    eaten = 0;
    deaths = 0;
    paused = 0;
    games = 0;
    state_timer = 0;
    frame_no = 0;
    step_period = 6;
    grow_pending = 0;
    for (i = 0; i < snake_len; i++) {
        snake_x[i] = (unsigned char)(14 - i);
        snake_y[i] = 10;
    }
    step_count = 0;
    hud_dirty = 0;
    sound_timer = 0;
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
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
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
