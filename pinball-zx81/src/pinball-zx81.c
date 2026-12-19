/*
 * PINBALL ZX81 MC-1000 - conversao para o CCE MC-1000
 * ---------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Pinball
 * para Sinclair ZX81 (Timex Computer Corporation, 1982).
 * Regras descritas e mantidas: dois flippers embaixo de
 * uma mesa retangular, bola rebatendo em obstaculos e
 * bumpers, letras T-I-M-E-X na mesa, duas pistas que dao
 * bonus e duas pistas externas laterais que perdem a
 * bola, cinco bolas por partida, lancamento sem ajuste
 * de forca com trajetoria um pouco aleatoria e placar
 * tambem como medidor de letras A-Z na lateral esquerda.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou
 * som do original foi copiado; mesa, fisica, desenhos e
 * sons sao originais, feitos para o hardware do MC-1000.
 * Adaptacoes declaradas no README (valores em pontos,
 * TIMEX completo acende os bumpers, escolha de
 * velocidade).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 17 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-16: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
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

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    0
#define C_PADDLE  1
#define C_BALL    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PADDLE  0
#define C_BALL    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PADDLE  1
#define C_BALL    3
#define BG_BYTE   0xAA
#endif

/* ---------------- desenho basico ------------------------------- */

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

static void plot(int x, int y, unsigned char c)
{
    rect(x, y, 1, 1, c);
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

static void plot(int x, int y, unsigned char c)
{
    sg_plot_el(x >> 1, y >> 2, c);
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

static const unsigned char font[39][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-/";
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
/* blitter de texto scale 1 em assembly: o laco em C do
 * sccz80 levava segundos para redesenhar a folha */
static void draw_text1(int x, int y, const char *s,
                       unsigned char c);
#asm
_draw_text1:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+10)
    ld (dt_x),a
    ld a,(ix+8)
    ld (dt_y),a
    ld l,(ix+6)
    ld h,(ix+7)
    ld (dt_s),hl
    ld a,(ix+4)
    and 3
    ld (dt_c),a
dt_char:
    ld hl,(dt_s)
    ld a,(hl)
    or a
    jp z,dt_done
    inc hl
    ld (dt_s),hl
    ld (dt_ch),a
    cp '0'
    jr c,dt_punct
    cp '9'+1
    jr c,dt_digit
    cp 'A'
    jr c,dt_punct
    cp 'Z'+1
    jr c,dt_letter
dt_punct:
    ld hl,dt_puncts
    ld b,0
dt_ploop:
    ld a,(hl)
    or a
    jr z,dt_space
    ld c,a
    ld a,(dt_ch)
    cp c
    jr z,dt_pfound
    inc hl
    inc b
    jr dt_ploop
dt_pfound:
    ld a,b
    add a,37
    jr dt_glyph
dt_space:
    xor a
    jr dt_glyph
dt_digit:
    sub '0'-1
    jr dt_glyph
dt_letter:
    sub 'A'-11
dt_glyph:
    ld l,a
    ld h,0
    ld e,a
    ld d,0
    add hl,hl
    add hl,hl
    add hl,de           ; indice*5
    ld de,_font
    add hl,de
    ld (dt_g),hl
    xor a
    ld (dt_r),a
dt_row:
    ld hl,(dt_g)
    ld a,(dt_r)
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    ld (dt_bits),a
    xor a
    ld (dt_col),a
dt_colloop:
    ld a,(dt_col)
    cp 3
    jr nc,dt_nextrow
    ld b,a
    ld a,4
    inc b
    dec b
    jr z,dt_bitok
dt_bitshift:
    srl a
    djnz dt_bitshift
dt_bitok:
    ld b,a
    ld a,(dt_bits)
    and b
    jr z,dt_nextcol
    ld a,(dt_y)
    ld b,a
    ld a,(dt_r)
    add a,b
    ld e,a              ; y em E
    ld a,(dt_c)
    ld c,a              ; cor em C
    ld a,(dt_x)
    ld b,a
    ld a,(dt_col)
    add a,b             ; x em A
    call dt_plot
dt_nextcol:
    ld a,(dt_col)
    inc a
    ld (dt_col),a
    jr dt_colloop
dt_nextrow:
    ld a,(dt_r)
    inc a
    ld (dt_r),a
    cp 5
    jr c,dt_row
    ld a,(dt_x)
    add a,4
    ld (dt_x),a
    jp dt_char
dt_done:
    pop ix
    ret
; plot: A=x, E=y, C=cor; preserva IX
dt_plot:
    push bc
    push de
    push hl
    ld b,a
    and 3
    add a,a
    ld d,a
    ld a,6
    sub d
    ld d,a
    ld a,c
    and 3
    ld c,a
    ld a,3
    inc d
    dec d
    jr z,dt_noshift
dt_shift:
    sla c
    sla a
    dec d
    jr nz,dt_shift
dt_noshift:
    cpl
    ld (dt_mask),a
    ld a,c
    ld (dt_val),a
    ld l,e
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,b
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    ld b,a
    ld a,(dt_mask)
    and b
    ld b,a
    ld a,(dt_val)
    or b
    ld (hl),a
    pop hl
    pop de
    pop bc
    ret
dt_puncts: db "-/",0
dt_ch: db 0
dt_x: db 0
dt_y: db 0
dt_c: db 0
dt_r: db 0
dt_col: db 0
dt_bits: db 0
dt_mask: db 0
dt_val: db 0
dt_s: dw 0
dt_g: dw 0
#endasm
#endif

static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    const unsigned char *g;
#ifndef SG6
    if (scale == 1) {
#ifdef MONO
        draw_text1(x, y, s, c ? 3 : 0);
#else
        draw_text1(x, y, s, c);
#endif
        return;
    }
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    rect(x + col * scale, y + r * scale,
                         scale, scale, c);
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
    unsigned char y1 = rows_now[1];     /* Y1, do poll_input */
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (rows_now[7] & 0x02) input |= MOVE_LEFT;        /* O */
    if (rows_now[0] & 0x04) input |= MOVE_RIGHT;       /* P */
    if (rows_now[5] & 0x02) {                          /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (rows_now[4] & 0x08) {                          /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (input_fire_key) input |= MOVE_FIRE;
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

static const int sfx_notes[3][8] = {
    {192,2,128,2,0,0,0,0},              /* ok */
    {384,2,256,2,170,4,0,0},            /* encontro */
    {128,6,192,6,384,14,764,8}          /* morte */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i], 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 2) {
        ay_noise(12, 8);
        beep(764, 9, 6);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_enc()     sfx(1)
#define sfx_doom()    sfx(2)

/* ---------------- o jogo ----------------------------------------
 * Pinball do ZX81 (Timex, 1982): mesa vista de cima, dois
 * flippers embaixo, bola rebatendo em bumpers e nas letras
 * T-I-M-E-X do topo, duas pistas internas de bonus e duas
 * pistas externas laterais que perdem a bola, cinco bolas,
 * lancamento pela pista da direita com trajetoria um pouco
 * aleatoria (sem ajuste de forca, como descrito) e placar
 * tambem como medidor de letras A-Z na lateral esquerda.
 * Coordenadas logicas 128x192 nas tres versoes (a RG6 dobra
 * cada pixel logico; a SG6 mapeia 2x4 logicos por elemento).
 * Posicoes em dezesseis avos de pixel, gravidade propria e
 * fisica em 4 subpassos por quadro (~30 fps). */

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
int speed_sel;                  /* 0 lenta 1 normal 2 rapida */
int score, hi_score, balls, games;
int ball_x, ball_y, ball_vx, ball_vy, ball_stuck, paused;
int ball_x16, ball_y16;
int flip_l, flip_r, flipper_hits;
int timex_lit;                  /* mascara das 5 letras */
int bumpers_lit, bumper_hits, lane_bonus, drains;
int gauge_letter;               /* 0=A .. 25=Z */
static int sfx_timer, lane_armed, stuck_timer;
static int dirty_gauge, dirty_timex, dirty_bumper, dirty_lower;
static int gauge_h_drawn;
static int bumper_flash, bumper_flash_timer, bumper_cool[3];
static int sling_cool, wall_cool;
static unsigned char timex_cool[5];
static unsigned int rng_state;

static const unsigned char bumper_cx[3] = { 30, 60, 90 };
static const unsigned char bumper_cy[3] = { 62, 50, 62 };
static const char timex_word[6] = "TIMEX";

/* obstaculos retangulares: x, y, w, h, tipo
 * tipo 0 guia/divisoria, 1 slingshot, 2..6 letras T..X,
 * 7 divisoria da pista de lancamento */
static const unsigned char obstacles[][5] = {
    { 20, 132, 3, 32, 0 },      /* divisoria externa esquerda */
    { 97, 132, 3, 32, 0 },      /* divisoria externa direita */
    { 20, 164, 6, 3, 0 }, { 26, 168, 6, 3, 0 },
    { 32, 172, 6, 3, 0 }, { 38, 176, 6, 3, 0 },
    { 94, 164, 6, 3, 0 }, { 88, 168, 6, 3, 0 },
    { 82, 172, 6, 3, 0 }, { 76, 176, 6, 3, 0 },
    { 34, 146, 4, 14, 1 }, { 38, 150, 4, 10, 1 },
    { 42, 154, 4, 6, 1 },
    { 82, 146, 4, 14, 1 }, { 78, 150, 4, 10, 1 },
    { 74, 154, 4, 6, 1 },
    { 16, 22, 16, 10, 2 }, { 34, 22, 16, 10, 3 },
    { 52, 22, 16, 10, 4 }, { 70, 22, 16, 10, 5 },
    { 88, 22, 16, 10, 6 },
    { 109, 36, 3, 152, 7 }
};
#define N_OBSTACLES 22

static int gravity(void)
{
    return speed_sel == 0 ? 1 : speed_sel == 1 ? 2 : 3;
}

static int launch_base(void)
{
    return speed_sel == 0 ? 118 : speed_sel == 1 ? 132 : 146;
}

static int flipper_impulse(void)
{
    return speed_sel == 0 ? 90 : speed_sel == 1 ? 100 : 110;
}

static unsigned int next_rand(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    int v = score;
    if (v > 255)
        v = 255;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}

/* som curto nao bloqueante no canal 0 */
static void blip(int period, int frames)
{
    ay_tone(0, period, 10);
    sfx_timer = frames;
}

#ifdef SG6
/* fonte mini 3x3 (desenho proprio do conjunto), p/ HUD SG6 */
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *t, unsigned char c)
{
    int r, col;
    for (; *t; t++) {
        const unsigned char *g = 0;
        if (*t >= 'A' && *t <= 'Z') g = mini[*t - 'A'];
        if (*t >= '0' && *t <= '9') g = mini[26 + *t - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void draw_pause(void)
{
#ifdef SG6
    mini_text(22, 24, "PAUSA", C_TXT);
#else
    draw_text_xy(54, 100, "PAUSA", C_TXT, 1);
#endif
}

static void draw_hud(void)
{
    char buf[24], num[8];
    rect(0, 0, 128, 13, C_BG);
#ifdef SG6
    scopy(buf, "");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " B");
    num_to_str(num, balls); scat(buf, num);
    scat(buf, " ");
    num[0] = (char)('A' + gauge_letter);
    num[1] = 0;
    scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
#else
    num_to_str(buf, score);
    draw_text_xy(12, 3, buf, C_TXT, 1);
    scopy(buf, "NIVEL ");
    num[0] = (char)('A' + gauge_letter);
    num[1] = 0;
    scat(buf, num);
    draw_text_xy(48, 3, buf, C_TXT, 1);
    scopy(buf, "BOLAS ");
    num_to_str(num, balls); scat(buf, num);
    draw_text_xy(128 - slen(buf) * 4 - 4, 3, buf, C_TXT, 1);
#endif
}

static void draw_score_hud(void)
{
    char buf[24], num[8];
#ifdef SG6
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " B");
    num_to_str(num, balls); scat(buf, num);
    scat(buf, " ");
    num[0] = (char)('A' + gauge_letter);
    num[1] = 0;
    scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
#else
    rect(12, 3, 28, 5, C_BG);
    num_to_str(buf, score);
    draw_text_xy(12, 3, buf, C_TXT, 1);
    rect(48, 3, 36, 5, C_BG);
    scopy(buf, "NIVEL ");
    num[0] = (char)('A' + gauge_letter);
    num[1] = 0;
    scat(buf, num);
    draw_text_xy(48, 3, buf, C_TXT, 1);
#endif
}

static void add_score(int points)
{
    score += points;
    if (score > 9990)
        score = 9990;
    gauge_letter = score / 100;
    if (gauge_letter > 25)
        gauge_letter = 25;
    draw_score_hud();
    mirror_score();
    dirty_gauge = 1;            /* medidor A-Z muda */
}

static void draw_timex_letter(int x, int base_y, const char *s,
                              unsigned char col)
{
#ifdef SG6
    mini_text(x / 2 + 3, base_y / 4, s, col);
#else
    draw_text_xy(x + 6, base_y + 2, s, col, 1);
#endif
}

static void draw_timex_one(int i, int base_y)
{
    int x = 16 + i * 18;
    int lit = (timex_lit >> i) & 1;
    char s[2];
    s[0] = timex_word[i];
    s[1] = 0;
    rect(x, base_y, 16, 10, C_BG);
    if (lit) {
#if defined(MONO)
        rect(x, base_y, 16, 10, 0);
        draw_timex_letter(x, base_y, s, 1);
#elif defined(SG6)
        rect(x, base_y, 16, 10, 1);
        draw_timex_letter(x, base_y, s, 3);
#else
        rect(x, base_y, 16, 10, 1);
        draw_timex_letter(x, base_y, s, 3);
#endif
    } else {
        rect(x, base_y, 16, 1, C_WALL);
        rect(x, base_y + 9, 16, 1, C_WALL);
        rect(x, base_y, 1, 10, C_WALL);
        rect(x + 15, base_y, 1, 10, C_WALL);
        draw_timex_letter(x, base_y, s, C_TXT);
    }
}

static void draw_timex_at(int base_y)
{
    int i;
    for (i = 0; i < 5; i++)
        draw_timex_one(i, base_y);
}

static void draw_bumper_rows(int i, int r0, int r1)
{
    int cx = bumper_cx[i], cy = bumper_cy[i], r;
    unsigned char col;
#if defined(MONO)
    col = 0;
#else
    col = i == 1 ? 3 : 0;
#endif
    if (bumpers_lit)
        col = C_TXT;
    if (bumper_flash == i && bumper_flash_timer > 0)
        col = C_BALL;
    for (r = r0; r <= r1; r++) {
        int half;
        if (r < -8 || r > 8)
            continue;
        half = 8 - (r < 0 ? -r : r) / 2;
        if (r == -8 || r == 8)
            half = 3;
        rect(cx - half, cy + r, half * 2 + 1, 1, col);
    }
}

static void draw_bumper_center(int i)
{
    rect(bumper_cx[i] - 2, bumper_cy[i] - 2, 5, 5, C_BG);
    rect(bumper_cx[i] - 1, bumper_cy[i] - 1, 3, 3, C_BALL);
}

static void draw_bumper(int i)
{
    draw_bumper_rows(i, -8, 8);
    draw_bumper_center(i);
}

static void draw_flipper_area(int left, int ox, int oy, int all)
{
    int px = left ? 42 : 78;
    int up = left ? flip_l : flip_r;
    int tx = left ? 56 : 64;
    int ty = up ? 172 : 184;
    int i;
    for (i = 0; i <= 7; i++) {
        int x = px + (tx - px) * i / 7;
        int y = 178 + (ty - 178) * i / 7;
        if (all || (ox + 3 > x - 1 && ox < x + 2
                    && oy + 3 > y - 1 && oy < y + 2))
            rect(x - 1, y - 1, 3, 3, C_PADDLE);
    }
    if (all || (ox + 3 > px - 2 && ox < px + 3
                && oy + 3 > 176 && oy < 181))
        rect(px - 2, 176, 5, 5, C_PADDLE);
}

static void draw_flipper(int left)
{
    draw_flipper_area(left, 0, 0, 1);
}

static void draw_gauge(void)
{
    int h = gauge_letter * 156 / 25;
    rect(1, 20, 5, 158, C_BG);
    rect(1, 20, 1, 158, C_WALL);
    rect(5, 20, 1, 158, C_WALL);
    rect(1, 20, 5, 1, C_WALL);
    rect(1, 177, 5, 1, C_WALL);
    if (h > 0)
        rect(2, 177 - h, 3, h, C_BALL);
    gauge_h_drawn = h;
}

static void draw_gauge_delta(void)
{
    int h = gauge_letter * 156 / 25;
    if (h > gauge_h_drawn)
        rect(2, 177 - h, 3, h - gauge_h_drawn, C_BALL);
    else if (h < gauge_h_drawn)
        rect(2, 177 - gauge_h_drawn, 3, gauge_h_drawn - h, C_BG);
    gauge_h_drawn = h;
}

static void draw_obstacle(int i);

static void draw_static(void)
{
    int i;
    draw_gauge();
    rect(8, 14, 3, 175, C_WALL);        /* parede esquerda */
    rect(121, 14, 3, 175, C_WALL);      /* parede direita */
    rect(8, 14, 116, 3, C_WALL);        /* teto */
    rect(109, 36, 3, 153, C_WALL);      /* pista de lancamento */
    draw_timex_at(22);
    for (i = 0; i < 3; i++)
        draw_bumper(i);
    for (i = 0; i < 16; i++)
        draw_obstacle(i);
    draw_flipper(1);
    draw_flipper(0);
    dirty_gauge = 0;
    dirty_timex = 0;
    dirty_bumper = 0;
    dirty_lower = 0;
}

static void draw_ball(int erase)
{
    rect(ball_x, ball_y, 3, 3, erase ? C_BG : C_BALL);
}

/* redesenha so as partes que mudaram (a mesa inteira a
 * cada quadro deixava o jogo a poucos quadros por segundo) */
static void draw_obstacle(int i)
{
    rect(obstacles[i][0], obstacles[i][1],
         obstacles[i][2], obstacles[i][3],
         obstacles[i][4] == 1 ? C_BALL : C_WALL);
}

static void draw_lower(void)
{
    int i;
    for (i = 0; i < 16; i++)
        draw_obstacle(i);
    draw_flipper(1);
    draw_flipper(0);
}

static void apply_dirty(void)
{
    int i;
    if (dirty_gauge) {
        draw_gauge_delta();
        dirty_gauge = 0;
    }
    if (dirty_timex) {
        draw_timex_at(22);
        dirty_timex = 0;
    }
    if (dirty_bumper) {
        for (i = 0; i < 3; i++)
            draw_bumper(i);
        dirty_bumper = 0;
    }
    if (dirty_lower) {
        draw_lower();
        dirty_lower = 0;
    }
}

/* restaura o desenho estatico sob a posicao antiga da bola */
static void restore_under(int ox, int oy)
{
    int i, cx = ox + 1, cy = oy + 1;
    if (ox < 11) {
        int h = gauge_letter * 156 / 25;
        int y0 = oy - 2;
        if (y0 < 20)
            y0 = 20;
        rect(1, y0, 5, 7, C_BG);
        rect(1, y0, 1, 7, C_WALL);
        rect(5, y0, 1, 7, C_WALL);
        if (h > 0 && y0 + 7 > 177 - h)
            rect(2, y0 > 177 - h ? y0 : 177 - h, 3,
                 y0 + 7 - (y0 > 177 - h ? y0 : 177 - h),
                 C_BALL);
        rect(8, oy - 2 < 14 ? 14 : oy - 2, 3, 7, C_WALL);
    }
    if (oy < 17)
        rect(ox - 2, 14, 7, 3, C_WALL);
    if (ox > 103 && ox < 114 && oy > 33)
        rect(109, oy - 2, 3, 7, C_WALL);
    if (ox > 118)
        rect(121, oy - 2, 3, 7, C_WALL);
    if (oy < 35 && oy + 3 > 19) {
        for (i = 0; i < 5; i++)
            if (ox + 3 > 16 + i * 18 && ox < 32 + i * 18)
                draw_timex_one(i, 22);
    }
    for (i = 0; i < 3; i++) {
        int dx = cx - bumper_cx[i];
        int dy = cy - bumper_cy[i];
        if (dx * dx + dy * dy < 169) {
            draw_bumper_rows(i, oy - bumper_cy[i] - 1,
                             oy - bumper_cy[i] + 4);
            if (oy + 3 > bumper_cy[i] - 2
                && oy < bumper_cy[i] + 3)
                draw_bumper_center(i);
        }
    }
    if (oy > 124) {
        for (i = 0; i < N_OBSTACLES; i++) {
            int type = obstacles[i][4];
            if ((type == 0 || type == 1)
                && ox + 3 > obstacles[i][0]
                && ox < obstacles[i][0] + obstacles[i][2]
                && oy + 3 > obstacles[i][1]
                && oy < obstacles[i][1] + obstacles[i][3])
                draw_obstacle(i);
        }
        if (oy > 163 && ox > 35 && ox < 85) {
            draw_flipper_area(1, ox, oy, 0);
            draw_flipper_area(0, ox, oy, 0);
        }
    }
}

static void draw_field(void)
{
    clear_screen();
    draw_hud();
    draw_static();
    draw_ball(0);
}

static void serve(void)
{
    ball_stuck = 1;
    ball_x = 115;
    ball_y = 179;
    ball_x16 = ball_x * 16;
    ball_y16 = ball_y * 16;
    ball_vx = 0;
    ball_vy = 0;
    lane_armed = 1;
    stuck_timer = 0;
}

static void end_game(void)
{
    char buf[24], num[8];
    games++;
    if (score > hi_score)
        hi_score = score;
    game_state = 3;
    mirror_score();
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    draw_line(1, "SEM BOLAS", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "NIVEL ");
    num[0] = (char)('A' + gauge_letter);
    num[1] = 0;
    scat(buf, num);
    draw_line(5, buf, C_TXT);
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
    sfx_doom();
}

static void setup_game(void)
{
    int i;
    score = 0;
    balls = 5;
    gauge_letter = 0;
    timex_lit = 0;
    bumpers_lit = 0;
    bumper_hits = 0;
    lane_bonus = 0;
    drains = 0;
    flipper_hits = 0;
    flip_l = 0;
    flip_r = 0;
    paused = 0;
    bumper_flash = -1;
    bumper_flash_timer = 0;
    for (i = 0; i < 3; i++)
        bumper_cool[i] = 0;
    for (i = 0; i < 5; i++)
        timex_cool[i] = 0;
    sling_cool = 0;
    wall_cool = 0;
    rng_state = (unsigned int)(ticks + games * 977 + 12345);
    game_state = 2;
    mirror_score();
    serve();
    draw_field();
    sfx_enc();
}

static void lose_ball(void)
{
    balls--;
    drains++;
    timex_lit = 0;
    bumpers_lit = 0;
    draw_hud();
    if (balls <= 0) {
        end_game();
        return;
    }
    blip(764, 6);
    serve();
    draw_field();
}

static void draw_title(void)
{
    char buf[24];
    clear_screen();
    draw_line(0, "PINBALL", C_TXT);
    draw_line(1, "ZX81 1982", C_TXT);
#ifndef SG6
    timex_lit = 21;
    draw_timex_at(44);
    draw_bumper(0);
    draw_bumper(2);
#endif
    scopy(buf, "VEL ");
    scat(buf, speed_sel == 0 ? "LENTA" :
              speed_sel == 1 ? "NORMAL" : "RAPIDA");
    draw_line(5, buf, C_TXT);
    draw_line(6, "O P FLIPPERS", C_TXT);
    draw_line(7, "M/FOGO LANCAR H", C_TXT);
#ifndef SG6
    draw_text_xy(16, 184, "5 BOLAS TIMEX A-Z", C_TXT, 1);
#endif
}

static void draw_help(void)
{
    static const char *lines[8] = {
        "AJUDA", "BUMPER 10/20", "LETRA TIMEX 50",
        "TIMEX TODO 500", "PISTA INTERNA 25",
        "EXTERNA PERDE", "O P FLIP T SAI", "M OU FOGO VOLTA"
    };
    int i;
    clear_screen();
    for (i = 0; i < 8; i++)
        draw_line(i, lines[i], C_TXT);
}

static void hit_timex(int idx)
{
    if ((timex_lit >> idx) & 1) {
        add_score(10);
        blip(256, 2);
        return;
    }
    timex_lit |= 1 << idx;
    blip(170, 3);
    if (timex_lit == 31) {
        bumpers_lit = 1;
        add_score(550);
        sfx_ok();
    } else {
        add_score(50);
    }
    dirty_timex = 1;
    dirty_bumper = 1;
}

/* colisao da bola (centro cx,cy, raio 2) com um retangulo;
 * devolve 1 se houve contato e ja reposiciona/reflete */
static int collide_rect(const unsigned char *o)
{
    int x = o[0], y = o[1];
    int w = o[2], h = o[3];
    int type = o[4];
    int cx = ball_x + 1, cy = ball_y + 1;
    int left_pen, right_pen, top_pen, bottom_pen, min_pen;
    if (type >= 2 && type <= 6) {
        /* letra plana na mesa: passa por cima e acende */
        if (cx >= x && cx < x + w && cy >= y && cy < y + h
            && timex_cool[type - 2] == 0) {
            timex_cool[type - 2] = 30;
            hit_timex(type - 2);
        }
        return 0;
    }
    if (cx <= x - 2 || cx >= x + w + 2
        || cy <= y - 2 || cy >= y + h + 2)
        return 0;
    left_pen = cx - (x - 2);
    right_pen = (x + w + 2) - cx;
    top_pen = cy - (y - 2);
    bottom_pen = (y + h + 2) - cy;
    min_pen = left_pen;
    if (right_pen < min_pen) min_pen = right_pen;
    if (top_pen < min_pen) min_pen = top_pen;
    if (bottom_pen < min_pen) min_pen = bottom_pen;
    if (min_pen == top_pen) {
        cy = y - 2;
        if (type == 0 && y >= 164) {
            /* guia inclinada: amortece e rola p/ o flipper */
            if (ball_vy > 0)
                ball_vy = -ball_vy / 4;
            if (x < 60 && ball_vx < 24)
                ball_vx = 24;
            if (x >= 60 && ball_vx > -24)
                ball_vx = -24;
        } else if (ball_vy > 0) {
            ball_vy = -ball_vy * 3 / 4;
        }
    } else if (min_pen == bottom_pen) {
        cy = y + h + 2;
        if (ball_vy < 0)
            ball_vy = -ball_vy * 3 / 4;
    } else if (min_pen == left_pen) {
        cx = x - 2;
        if (ball_vx > 0)
            ball_vx = -ball_vx * 3 / 4;
    } else {
        cx = x + w + 2;
        if (ball_vx < 0)
            ball_vx = -ball_vx * 3 / 4;
    }
    ball_x = cx - 1;
    ball_y = cy - 1;
    ball_x16 = ball_x * 16;
    ball_y16 = ball_y * 16;
    if (type == 1 && sling_cool == 0) {
        sling_cool = 12;
        add_score(5);
        blip(384, 1);
        if (x < 60)
            ball_vx += 24;
        else
            ball_vx -= 24;
        ball_vy -= 16;
    }
    return 1;
}

static void collide_bumpers(void)
{
    int i;
    int cx = ball_x + 1, cy = ball_y + 1;
    for (i = 0; i < 3; i++) {
        int dx = cx - bumper_cx[i];
        int dy = cy - bumper_cy[i];
        int adx = dx < 0 ? -dx : dx;
        int ady = dy < 0 ? -dy : dy;
        if (dx * dx + dy * dy >= 100)
            continue;
        if (adx > ady) {
            cx = bumper_cx[i] + (dx < 0 ? -10 : 10);
            ball_vx = dx < 0 ? -72 : 72;
            ball_vy = dy * 5;
        } else {
            cy = bumper_cy[i] + (dy < 0 ? -10 : 10);
            ball_vy = dy < 0 ? -72 : 72;
            ball_vx = dx * 5;
        }
        ball_x = cx - 1;
        ball_y = cy - 1;
        ball_x16 = ball_x * 16;
        ball_y16 = ball_y * 16;
        bumper_flash = i;
        bumper_flash_timer = 6;
        dirty_bumper = 1;
        if (bumper_cool[i] == 0) {
            bumper_cool[i] = 15;
            bumper_hits++;
            blip(128, 2);
            add_score(bumpers_lit ? 20 : 10);
        }
        return;
    }
}

static void collide_flipper(int left)
{
    int px = left ? 42 : 78;
    int py = 178;
    int up = left ? flip_l : flip_r;
    int tx = left ? 56 : 64;
    int ty = up ? 172 : 184;
    int dx = tx - px, dy = ty - py;
    int len2 = dx * dx + dy * dy;
    int cx = ball_x + 1, cy = ball_y + 1;
    int tnum = (cx - px) * dx + (cy - py) * dy;
    int qx, qy, ddx, ddy;
    if (tnum < 0)
        tnum = 0;
    if (tnum > len2)
        tnum = len2;
    qx = px + dx * tnum / len2;
    qy = py + dy * tnum / len2;
    ddx = cx - qx;
    ddy = cy - qy;
    if (ddx * ddx + ddy * ddy >= 16)
        return;
    if (cy > qy + 2)
        return;                 /* veio por baixo */
    if (up) {
        if (ball_vy > -40) {
            flipper_hits++;
            ball_vy = -flipper_impulse();
            if (left)
                ball_vx = -28 + 76 * tnum / len2;
            else
                ball_vx = 28 - 76 * tnum / len2;
            blip(512, 1);
        }
    } else {
        if (ball_vy > 24)
            ball_vy = -ball_vy / 3;
        else if (ball_vy > 0)
            ball_vy = 0;
        if (left) {
            ball_vx += 3;
            if (ball_vx > 36)
                ball_vx = 36;
        } else {
            ball_vx -= 3;
            if (ball_vx < -36)
                ball_vx = -36;
        }
    }
    ball_y = qy - 5;
    ball_y16 = ball_y * 16;
}

/* um quadro de fisica: flippers pelo input, gravidade e
 * bola em 4 subpassos com colisoes */
static void play_frame(int input)
{
    int step, i, old_x, old_y, new_l, new_r;
    new_l = (input & MOVE_LEFT) ? 1 : 0;
    new_r = (input & MOVE_RIGHT) ? 1 : 0;
    if (new_l != flip_l || new_r != flip_r) {
        rect(38, 166, 44, 24, C_BG);
        flip_l = new_l;
        flip_r = new_r;
        dirty_lower = 1;
    }
    if (bumper_flash_timer > 0 && --bumper_flash_timer == 0)
        dirty_bumper = 1;
    for (i = 0; i < 3; i++)
        if (bumper_cool[i] > 0)
            bumper_cool[i]--;
    for (i = 0; i < 5; i++)
        if (timex_cool[i] > 0)
            timex_cool[i]--;
    if (sling_cool > 0)
        sling_cool--;
    if (wall_cool > 0)
        wall_cool--;
    if (ball_stuck) {
        apply_dirty();
        draw_ball(0);
        return;
    }
    old_x = ball_x;
    old_y = ball_y;
    draw_ball(1);
    restore_under(old_x, old_y);
    ball_vy += gravity();
    if (ball_vy > 112)
        ball_vy = 112;
    if (ball_vx > 96)
        ball_vx = 96;
    if (ball_vx < -96)
        ball_vx = -96;
    /* bola parada em algum canto: empurrao de desempate */
    if (ball_vx > -8 && ball_vx < 8
        && ball_vy > -8 && ball_vy < 8 && ball_y < 165) {
        if (++stuck_timer > 90) {
            stuck_timer = 0;
            ball_vx = ball_x < 60 ? 28 : -28;
            ball_vy = -36;
        }
    } else {
        stuck_timer = 0;
    }
    for (step = 0; step < 4; step++) {
        int cx, cy, prev_cy;
        if (game_state != 2 || ball_stuck)
            return;
        prev_cy = ball_y + 1;
        ball_x16 += ball_vx / 4;
        ball_y16 += ball_vy / 4;
        ball_x = ball_x16 / 16;
        ball_y = ball_y16 / 16;
        cx = ball_x + 1;
        cy = ball_y + 1;
        /* topo da pista de lancamento: desvia para a mesa */
        if (cx > 108 && cy < 34 && ball_vx > -52)
            ball_vx = -52;
        if (cx < 12 || cx > 118 || cy < 18) {
        if (cx < 12) {
            cx = 12;
            if (ball_vx < 0)
                ball_vx = -ball_vx * 3 / 4;
            if (wall_cool == 0) {
                wall_cool = 10;
                blip(384, 1);
            }
        }
        if (cx > 118) {
            cx = 118;
            if (ball_vx > 0)
                ball_vx = -ball_vx * 3 / 4;
        }
        if (cy < 18) {
            cy = 18;
            if (ball_vy < 0)
                ball_vy = -ball_vy * 3 / 4;
            if (wall_cool == 0) {
                wall_cool = 10;
                blip(384, 1);
            }
        }
        ball_x = cx - 1;
        ball_y = cy - 1;
        ball_x16 = ball_x * 16;
        ball_y16 = ball_y * 16;
        }
        /* pista interna de bonus */
        if (lane_armed && ball_vy > 0
            && prev_cy < 142 && cy >= 142
            && ((cx >= 24 && cx <= 33)
                || (cx >= 87 && cx <= 96))) {
            lane_armed = 0;
            lane_bonus++;
            blip(192, 2);
            add_score(25);
        }
        if (cy < 110)
            lane_armed = 1;
        if (step & 1) {
            const unsigned char *o;
            int n;
            if (cy < 40) {
                o = &obstacles[16][0];
                n = 6;
            } else if (cy > 124) {
                o = &obstacles[0][0];
                n = 16;
            } else {
                o = &obstacles[21][0];
                n = cx > 100 ? 1 : 0;
            }
            for (i = 0; i < n; i++, o += 5)
                if (collide_rect(o))
                    break;
            if (cy > 124 && i == 16 && cx > 100)
                collide_rect(&obstacles[21][0]);
            if (game_state != 2)
                return;
            if (cy > 34 && cy < 82)
                collide_bumpers();
            if (cy > 160) {
                collide_flipper(1);
                collide_flipper(0);
            }
        }
        cx = ball_x + 1;
        cy = ball_y + 1;
        /* pista externa ou centro: bola perdida */
        if (cy > 189
            || (cy > 176 && cx < 20)
            || (cy > 176 && cx > 99 && cx < 109)) {
            lose_ball();
            return;
        }
    }
    apply_dirty();
    draw_ball(0);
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
    speed_sel = 1;
    score = 0;
    hi_score = 0;
    balls = 5;
    games = 0;
    gauge_letter = 0;
    timex_lit = 0;
    bumpers_lit = 0;
    bumper_hits = 0;
    lane_bonus = 0;
    drains = 0;
    flipper_hits = 0;
    flip_l = 0;
    flip_r = 0;
    ball_x = 115;
    ball_y = 179;
    ball_vx = 0;
    ball_vy = 0;
    ball_stuck = 1;
    paused = 0;
    ball_x16 = ball_x * 16;
    ball_y16 = ball_y * 16;
    sfx_timer = 0;
    dirty_gauge = 0;
    dirty_timex = 0;
    dirty_bumper = 0;
    dirty_lower = 0;
    lane_armed = 1;
    stuck_timer = 0;
    bumper_flash = -1;
    bumper_flash_timer = 0;
    bumper_cool[0] = 0;
    bumper_cool[1] = 0;
    bumper_cool[2] = 0;
    sling_cool = 0;
    wall_cool = 0;
    rng_state = 12345;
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
        static int prev_input;
        poll_input();
        input = read_input();
        if (sfx_timer > 0 && --sfx_timer == 0)
            ay_tone(0, 0, 0);
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'V') {
                speed_sel = (speed_sel + 1) % 3;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                /* fogo do joystick (tecla 9 divide a linha) */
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
                ay_tone(0, 0, 0);
                draw_title();
            } else if (ev_char == '[' && !ball_stuck) {
                paused = !paused;
                if (paused)
                    draw_pause();
                else
                    draw_field();
            } else if (control_joystick_mode
                       && (input & MOVE_UP)
                       && !(prev_input & MOVE_UP)
                       && !ball_stuck) {
                paused = !paused;
                if (paused)
                    draw_pause();
                else
                    draw_field();
            } else if (!paused) {
                if (ball_stuck
                    && (ev_char == 'M' || ev_char == '\\'
                        || ev_char == '[' || ev_char == '9'
                        || ((input & MOVE_FIRE)
                            && !(prev_input & MOVE_FIRE)))) {
                    ball_stuck = 0;
                    ball_vy = -(launch_base()
                                + (int)next_rand() % 21 - 10);
                    ball_vx = (int)next_rand() % 9 - 4;
                    blip(384, 2);
                }
                play_frame(input);
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
