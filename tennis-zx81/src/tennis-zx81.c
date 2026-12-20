/*
 * TENNIS ZX81 MC-1000 - conversao (sequencia 44)
 * ----------------------------------------------------
 * TROCA DECLARADA: o titulo pedido era Ms. Pac-Man, mas
 * as descricoes publicas NAO confirmam edicao ZX81: o
 * catalogo Sinclair Library registra "Ms. Pac-Man 1984
 * Atarisoft ZX-Spectrum 48K" e a lista de plataformas
 * traz ZX Spectrum (UK 1985), sem ZX81; a categoria
 * "Sinclair ZX81/Spectrum" de alguns sites junta as
 * duas maquinas. Pac-Man, Byte-Man, Puckman e
 * Gobbleman ja foram convertidos. Entra em seu lugar
 * TENNIS, classico ZX81 confirmado e ainda nao
 * convertido: Sinclair Library registra "Tennis 1984
 * Loriciels ZX81 16K" e a descricao publica (TechPlay/
 * IGDB) diz: clone de Pong com os pontos do tenis,
 * dois jogadores no mesmo teclado, sem computador,
 * quadra vista de cima, raquete rebatendo a bola para
 * passar pelo adversario, opcoes de velocidade das
 * raquetes/bola e partida em 3 ou 5 sets.
 * Recriacao original escrita do zero em C (z88dk, alvo
 * +mc1000). Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado (o som e
 * adaptacao: o ZX81 nao tinha). Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 44 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). Tres
 * versoes do mesmo fonte: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, letras de bloco; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6). Limite
 * duro 16 KB: BSS abaixo de $4000. Sem soma de
 * comparacoes booleanas (sccz80 miscompila).
 */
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
#define C_WALL    1
#define C_FIELD   0
#define C_PLAYER  3
#define C_ALIEN   2
#define C_WEAPON  1
#define C_EYE     4
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_FIELD   1
#define C_PLAYER  0
#define C_ALIEN   0
#define C_WEAPON  0
#define C_EYE     1
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    1
#define C_FIELD   0
#define C_PLAYER  3
#define C_ALIEN   2
#define C_WEAPON  1
#define C_EYE     2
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
    if (ex == 0 && ew >= 64) {   /* fileira inteira: direto no byte */
        for (j = 0; j < eh; j++) {
            int yy = ey + j;
            unsigned char *p;
            unsigned char mask;
            if (yy < 0 || yy >= 48)
                continue;
            p = sg_target + sg_row_off[yy];
            mask = (yy % 3 == 0) ? 0x30 : (yy % 3 == 1) ? 0x0C : 0x03;
            for (i = 0; i < 32; i++) {
                if (c >= 4)
                    p[i] &= (unsigned char)~mask;
                else
                    p[i] = (unsigned char)((c << 6) | (p[i] & 0x3F) | mask);
            }
        }
        return;
    }
    if ((ex & 1) == 0 && ex >= 0 && ex + ew <= 64) {
        /* caminho rapido: pares de elementos por byte */
        for (j = 0; j < eh; j++) {
            int yy = ey + j;
            unsigned char *p;
            unsigned char mask;
            if (yy < 0 || yy >= 48)
                continue;
            p = sg_target + sg_row_off[yy] + (ex >> 1);
            mask = (yy % 3 == 0) ? 0x30
                 : (yy % 3 == 1) ? 0x0C : 0x03;
            for (i = 0; i < (ew >> 1); i++) {
                if (c >= 4)
                    p[i] &= (unsigned char)~mask;
                else
                    p[i] = (unsigned char)
                        ((c << 6) | (p[i] & 0x3F) | mask);
            }
            if (ew & 1)
                sg_plot_el(ex + ew - 1, yy, c);
        }
        return;
    }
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
    {5,7,5,5,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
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
    /* usa a foto da matriz que poll_input acabou de varrer
     * (reg7 reescrito a cada linha da varredura) */
    int input = 0;
    unsigned char y1 = rows_now[1];
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) {
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir (cursor) */
        if (rows_now[5] & 0x10) input |= MOVE_LEFT;   /* 5 */
        if (rows_now[6] & 0x10) {                     /* 6 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (rows_now[7] & 0x10) input |= MOVE_UP;     /* 7 */
        if (rows_now[0] & 0x20) input |= MOVE_RIGHT;  /* 8 */
    }
    if (rows_now[5] & 0x02) {                         /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (rows_now[4] & 0x08) {         /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (rows_now[6] & 0x01) {         /* F, como no original */
        input |= MOVE_FIRE;
        input_fire_key = 1;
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
 * Tennis (ZX81 16K, Loriciels, 1984): clone de Pong visto
 * de cima, raquetes rebatendo a bola para passar pelo
 * adversario, pontos do tenis, dois jogadores no mesmo
 * teclado, opcoes de velocidade e partida em 3 ou 5 sets.
 * Recriacao original a partir dessas descricoes publicas,
 * desenhos proprios. Adaptacoes declaradas no README:
 * modo 1 jogador contra o computador (o original nao
 * tinha), quadra vertical, sem falta nem bola fora (as
 * laterais rebatem), tie-break simplificado (7-6 fecha
 * o set) e som pelo AY (o ZX81 nao tinha). */
int game_state;
int score, hi_score, paused, frame_no, games;
int players, sets_to_win, speed_opt;
int p1_x, p1_y, p2_x, p2_y;
int ball_x, ball_y, ball_vx, ball_vy, ball_speed;
int serving, server, serve_timer;
int pts1, pts2, games1, games2, sets1, sets2;
int rally, hits, points_played, winner, matches1;
int substate, sub_timer, msg_code;
static int hud_dirty, sound_timer, msg_drawn, msg_timer;
static int fire_prev, p2_fire_prev, cpu_err;
static int prev_p1x, prev_p1y, prev_p2x, prev_p2y;
static int prev_bx, prev_by;
static unsigned int rng_state;
#define COURT_X 14
#define COURT_R 114
#define COURT_Y 32
#define COURT_B 186
#define PAD_W 24
static void mirror_score(void){
 score = sets1 * 100 + games1 * 10 + pts1;
 *(volatile unsigned char*)0x0123 = (unsigned char)score;
 *(volatile unsigned char*)0x0124 =
  (unsigned char)((score >> 8) & 0xFF);
 hi_score = matches1;
}
static void draw_small_centered(int y, const char *s){
#ifdef SG6
 int x = (64 - slen(s) * 4) / 2; if (x < 0) x = 0;
 draw_text_xy(x, y, s, C_TXT, 1);
#else
 int x = (128 - slen(s) * 4) / 2; if (x < 0) x = 0;
 draw_text_xy(x, y, s, C_TXT, 1);
#endif
}
static unsigned int rnd(void){
 rng_state ^= rng_state << 7;
 rng_state ^= rng_state >> 9;
 rng_state ^= rng_state << 8;
 return rng_state;
}
static void blip(int period){ ay_tone(1, period, 7); sound_timer = 2; }
static int iabs(int v){ if (v < 0) return -v; return v; }
static int clampi(int v, int lo, int hi){
 if (v < lo) return lo;
 if (v > hi) return hi;
 return v;
}
static const char *pts_str(int mine, int other){
 if (mine >= 3 && other >= 3) {
  if (mine > other) return "AD";
  return "40";
 }
 if (mine == 0) return "0";
 if (mine == 1) return "15";
 if (mine == 2) return "30";
 return "40";
}
static void draw_court_lines(void){
 int i;
#ifdef SG6
 /* elementos, colunas pares p/ caminho rapido do rect_el */
 rect_el(6, 8, 2, 38, 1);
 rect_el(56, 8, 2, 38, 1);
 rect_el(6, 8, 52, 1, 1);
 rect_el(6, 45, 52, 1, 1);
 rect_el(6, 17, 52, 1, 1);
 rect_el(6, 36, 52, 1, 1);
 rect_el(30, 17, 2, 20, 1);
 rect_el(6, 26, 52, 1, 1);
 return;
#endif
 rect(COURT_X, COURT_Y, 2, COURT_B - COURT_Y, C_WALL);
 rect(COURT_R - 2, COURT_Y, 2, COURT_B - COURT_Y, C_WALL);
 rect(COURT_X, COURT_Y, COURT_R - COURT_X, 2, C_WALL);
 rect(COURT_X, COURT_B - 2, COURT_R - COURT_X, 2, C_WALL);
 rect(COURT_X, 70, COURT_R - COURT_X, 1, C_WALL);
 rect(COURT_X, 146, COURT_R - COURT_X, 1, C_WALL);
 rect(63, 70, 2, 77, C_WALL);
 for (i = 0; i < 12; i++)
  rect(COURT_X + 2 + i * 8, 107, 5, 2, C_TXT);
}
static void draw_paddle1(void){
#ifdef SG6
 rect_el((p1_x >> 1) & ~1, p1_y >> 2, 14, 1, 3);
#else
 rect(p1_x, p1_y, PAD_W, 4, C_PLAYER);
#endif
}
static void draw_paddle2(void){
#ifdef SG6
 rect_el((p2_x >> 1) & ~1, p2_y >> 2, 14, 1, 2);
#else
 rect(p2_x, p2_y, PAD_W, 4, C_ALIEN);
#endif
}
static void draw_ball(void){
#ifdef SG6
 rect_el((ball_x >> 1) & ~1, ball_y >> 2, 2, 1, 1);
#else
 rect(ball_x, ball_y, 4, 4, C_WEAPON);
#endif
}
static void erase_mover(int x, int y, int w){
#ifdef SG6
 rect_el((x >> 1) & ~1, y >> 2, (w >> 1) + 2, 1, 0);
#else
 rect(x, y, w, 4, C_FIELD);
#endif
}
#ifndef SG6
/* repoe so os trechos de linha que um apagamento cortou */
static void vline_in(int lx, int ly0, int ly1,
                     int x, int y, int w, int h){
 int top, bot;
 if (lx + 2 <= x || lx >= x + w) return;
 top = y > ly0 ? y : ly0;
 bot = y + h < ly1 ? y + h : ly1;
 if (bot > top) rect(lx, top, 2, bot - top, C_WALL);
}
static void hline_in(int ly, int lh,
                     int x, int y, int w, int h){
 int left, right;
 if (ly + lh <= y || ly >= y + h) return;
 left = x > COURT_X ? x : COURT_X;
 right = x + w < COURT_R ? x + w : COURT_R;
 if (right > left) rect(left, ly, right - left, lh, C_WALL);
}
static void restore_lines(int x, int y, int w, int h){
 int i;
 vline_in(COURT_X, COURT_Y, COURT_B, x, y, w, h);
 vline_in(COURT_R - 2, COURT_Y, COURT_B, x, y, w, h);
 vline_in(63, 70, 147, x, y, w, h);
 hline_in(COURT_Y, 2, x, y, w, h);
 hline_in(COURT_B - 2, 2, x, y, w, h);
 hline_in(70, 1, x, y, w, h);
 hline_in(146, 1, x, y, w, h);
 if (107 + 2 > y && 107 < y + h)
  for (i = 0; i < 12; i++) {
   int dx = COURT_X + 2 + i * 8;
   if (dx + 5 > x && dx < x + w)
    rect(dx, 107, 5, 2, C_TXT);
  }
}
#endif
static void draw_hud(void){
 char buf[40], num[10];
#ifdef SG6
 rect_el(0, 0, 64, 6, 4);
 /* placar de bloco: pontos-games-sets, * = saque */
 scopy(buf, pts_str(pts1, pts2)); scat(buf, "-");
 scat(buf, pts_str(pts2, pts1)); scat(buf, " G");
 num_to_str(num, games1); scat(buf, num); scat(buf, "-");
 num_to_str(num, games2); scat(buf, num); scat(buf, " S");
 num_to_str(num, sets1); scat(buf, num); scat(buf, "-");
 num_to_str(num, sets2); scat(buf, num);
 if (server == 1) scat(buf, "*");
 draw_text_xy(1, 0, buf, C_TXT, 1);
#else
 rect(0, 0, 128, 28, C_BG);
 scopy(buf, "P1 "); scat(buf, pts_str(pts1, pts2));
 scat(buf, "  GAMES "); num_to_str(num, games1); scat(buf, num);
 scat(buf, "  SETS "); num_to_str(num, sets1); scat(buf, num);
 if (server == 1) scat(buf, " *");
 draw_text_xy(4, 2, buf, C_TXT, 1);
 scopy(buf, "P2 "); scat(buf, pts_str(pts2, pts1));
 scat(buf, "  GAMES "); num_to_str(num, games2); scat(buf, num);
 scat(buf, "  SETS "); num_to_str(num, sets2); scat(buf, num);
 if (server == 2) scat(buf, " *");
 draw_text_xy(4, 10, buf, C_TXT, 1);
 scopy(buf, players == 1 ? "1P CPU" : "2P");
 scat(buf, "  MELHOR DE ");
 num_to_str(num, sets_to_win * 2 - 1); scat(buf, num);
 scat(buf, "  VEL "); num_to_str(num, speed_opt); scat(buf, num);
 draw_text_xy(4, 18, buf, C_TXT, 1);
#endif
 hud_dirty = 0;
}
static const char *msg_text(int code){
 if (code == 1) return "PONTO P1";
 if (code == 2) return "PONTO P2";
 if (code == 3) return "GAME P1";
 if (code == 4) return "GAME P2";
 if (code == 5) return "SET P1";
 if (code == 6) return "SET P2";
 if (code == 7) return "SAQUE P1 M";
 if (code == 8) return "SAQUE P2";
 if (code == 9) return "DEUCE";
 if (code == 10) return "VANTAGEM P1";
 if (code == 11) return "VANTAGEM P2";
 return "";
}
static void draw_msg(void){
 if (msg_code == msg_drawn) return;
 msg_drawn = msg_code;
#ifdef SG6
 rect_el(8, 22, 48, 5, 0);
 draw_court_lines();
 if (msg_code) draw_small_centered(22, msg_text(msg_code));
#else
 rect(24, 92, 80, 7, C_FIELD);
 draw_court_lines();
 if (msg_code) draw_small_centered(93, msg_text(msg_code));
#endif
}
static void set_msg(int code, int frames){
 msg_code = code; msg_timer = frames;
}
static void draw_scene(void){
 clear_screen();
#ifdef SG6
 rect_el(6, 8, 52, 39, 0);
#else
 rect(COURT_X, COURT_Y, COURT_R - COURT_X,
      COURT_B - COURT_Y, C_FIELD);
#endif
 draw_court_lines();
 draw_hud();
 draw_paddle1(); draw_paddle2(); draw_ball();
 prev_p1x = p1_x; prev_p1y = p1_y;
 prev_p2x = p2_x; prev_p2y = p2_y;
 prev_bx = ball_x; prev_by = ball_y;
 msg_drawn = -1; draw_msg();
}
static void place_ball_at_server(void){
 if (server == 1) {
  ball_x = p1_x + PAD_W / 2 - 2;
  ball_y = p1_y - 6;
 } else {
  ball_x = p2_x + PAD_W / 2 - 2;
  ball_y = p2_y + 6;
 }
 ball_vx = 0; ball_vy = 0;
}
static void setup_serve(void){
 serving = 1; serve_timer = 0; rally = 0;
 ball_speed = speed_opt + 1;
 p1_x = 52; p1_y = 176;
 p2_x = 52; p2_y = 36;
 cpu_err = (int)(rnd() % 17) - 8;
 place_ball_at_server();
 hud_dirty = 1;
 set_msg(server == 1 ? 7 : 8, 150);
}
static void setup_game(void){
 pts1 = 0; pts2 = 0; games1 = 0; games2 = 0;
 sets1 = 0; sets2 = 0; server = 1; winner = 0;
 hits = 0; points_played = 0;
 substate = 0; sub_timer = 0;
 games++;
 rng_state = (unsigned int)(ticks + frame_no + games * 7919 + 0xACE1);
 frame_no = 0; paused = 0; fire_prev = 0; p2_fire_prev = 0;
 game_state = 2;
 setup_serve();
 mirror_score();
 draw_scene();
 sfx_enc();
}
static void draw_title(void){
 char buf[40], num[10];
 clear_screen();
 draw_line(0, "TENNIS", C_TXT);
#ifndef SG6
 rect(COURT_X, 44, COURT_R - COURT_X, 84, C_FIELD);
 rect(COURT_X, 44, 2, 84, C_WALL);
 rect(COURT_R - 2, 44, 2, 84, C_WALL);
 rect(COURT_X, 44, COURT_R - COURT_X, 2, C_WALL);
 rect(COURT_X, 126, COURT_R - COURT_X, 2, C_WALL);
 rect(63, 62, 2, 48, C_WALL);
 { int i; for (i = 0; i < 12; i++)
    rect(COURT_X + 2 + i * 8, 85, 5, 2, C_TXT); }
 rect(52, 52, PAD_W, 4, C_ALIEN);
 rect(52, 116, PAD_W, 4, C_PLAYER);
 rect(62, 76, 4, 4, C_WEAPON);
 scopy(buf, players == 1 ? "T 1P CONTRA CPU" : "T 2P TECLADO");
 draw_small_centered(134, buf);
 scopy(buf, "B MELHOR DE ");
 num_to_str(num, sets_to_win * 2 - 1); scat(buf, num);
 scat(buf, " SETS");
 draw_small_centered(144, buf);
 scopy(buf, "V VELOCIDADE ");
 num_to_str(num, speed_opt); scat(buf, num);
 draw_small_centered(154, buf);
 draw_small_centered(166, "M FOGO COMECA");
 draw_small_centered(178, "H AJUDA");
#else
 rect_el(6, 14, 52, 20, 0);
 rect_el(6, 14, 52, 1, 1); rect_el(6, 33, 52, 1, 1);
 rect_el(6, 14, 2, 20, 1); rect_el(56, 14, 2, 20, 1);
 rect_el(26, 17, 12, 1, 2);
 rect_el(26, 30, 12, 1, 3);
 rect_el(31, 22, 2, 1, 1);
 scopy(buf, players == 1 ? "T1P CPU" : "T2P");
 scat(buf, " B");
 num_to_str(num, sets_to_win * 2 - 1); scat(buf, num);
 scat(buf, " V");
 num_to_str(num, speed_opt); scat(buf, num);
 draw_small_centered(36, buf);
 draw_small_centered(42, "M FOGO H AJUDA");
#endif
}
static void draw_help(void){
 clear_screen();
 draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
 draw_small_centered(9, "REBATA A BOLA");
 draw_small_centered(15, "PASSE O RIVAL");
 draw_small_centered(21, "15 30 40 GAME");
 draw_small_centered(27, "5 8 MOVE M SAQUE");
 draw_small_centered(33, "2P O P E PONTO");
 draw_small_centered(39, "M FOGO VOLTA");
#else
 draw_small_centered(40, "QUADRA VISTA DE CIMA");
 draw_small_centered(54, "REBATA COM A RAQUETE");
 draw_small_centered(68, "FACA PASSAR O RIVAL");
 draw_small_centered(82, "15 30 40 DEUCE GAME");
 draw_small_centered(96, "6 GAMES FECHAM O SET");
 draw_small_centered(110, "5 8 7 6 MOVE P1");
 draw_small_centered(124, "M OU FOGO SAQUE P1");
 draw_small_centered(138, "2P O P MOVE . SAQUE");
 draw_small_centered(152, "T JOGADORES B SETS V VEL");
 draw_small_centered(166, "ENTER PAUSA A ABANDONA");
#endif
}
static void draw_num_line(int row, const char *label, int v){
 char buf[40], num[10];
 scopy(buf, label); num_to_str(num, v); scat(buf, num);
 draw_line(row, buf, C_TXT);
}
static void draw_end(void){
 char buf[40], num[10];
 clear_screen();
 draw_line(0, winner == 1 ? "VITORIA P1" : "VITORIA P2", C_TXT);
 draw_num_line(2, "SETS P1 ", sets1);
 draw_num_line(3, "SETS P2 ", sets2);
 draw_num_line(4, "PONTOS ", points_played);
 draw_num_line(5, "REBATIDAS ", hits);
 scopy(buf, "PARTIDAS P1 ");
 num_to_str(num, matches1); scat(buf, num);
#ifdef SG6
 draw_small_centered(38, buf);
 draw_small_centered(43, "M FOGO VOLTA");
#else
 draw_small_centered(140, buf);
 draw_small_centered(156, "M OU FOGO VOLTA");
#endif
}
static void game_over(void){
 game_state = 3;
 if (winner == 1) matches1++;
 mirror_score();
 draw_end();
 sfx_fanfare();
}
static void award_point(int w){
 int game_won, set_won;
 points_played++;
 if (w == 1) pts1++; else pts2++;
 mirror_score(); hud_dirty = 1;
 game_won = 0; set_won = 0;
 if (pts1 >= 4 && pts1 - pts2 >= 2) game_won = 1;
 if (pts2 >= 4 && pts2 - pts1 >= 2) game_won = 2;
 if (!game_won) {
  if (pts1 >= 3 && pts2 >= 3 && pts1 == pts2)
   set_msg(9, 120);
  else if (pts1 >= 4 && pts1 > pts2)
   set_msg(10, 120);
  else if (pts2 >= 4 && pts2 > pts1)
   set_msg(11, 120);
  else
   set_msg(w == 1 ? 1 : 2, 120);
  sfx_ok();
  substate = 1; sub_timer = 50;
  return;
 }
 if (game_won == 1) games1++; else games2++;
 pts1 = 0; pts2 = 0;
 server = (server == 1) ? 2 : 1;
 if (games1 >= 6 && games1 - games2 >= 2) set_won = 1;
 if (games2 >= 6 && games2 - games1 >= 2) set_won = 2;
 if (games1 == 7) set_won = 1;
 if (games2 == 7) set_won = 2;
 if (!set_won) {
  set_msg(game_won == 1 ? 3 : 4, 150);
  sfx_enc();
  mirror_score(); hud_dirty = 1;
  substate = 1; sub_timer = 70;
  return;
 }
 if (set_won == 1) sets1++; else sets2++;
 games1 = 0; games2 = 0;
 mirror_score(); hud_dirty = 1;
 if (sets1 >= sets_to_win || sets2 >= sets_to_win) {
  winner = (sets1 >= sets_to_win) ? 1 : 2;
  game_over();
  return;
 }
 set_msg(set_won == 1 ? 5 : 6, 170);
 sfx_enc();
 substate = 1; sub_timer = 90;
}
static void do_serve(int dirx){
 serving = 0; rally = 0;
 ball_speed = speed_opt + 1;
 ball_vx = dirx * 2;
 ball_vy = (server == 1) ? -ball_speed : ball_speed;
 cpu_err = (int)(rnd() % 17) - 8;
 msg_code = 0;
 blip(96);
}
static void paddle_hit(int who){
 int cx, off;
 cx = (who == 1) ? p1_x + PAD_W / 2 : p2_x + PAD_W / 2;
 off = ball_x + 2 - cx;
 ball_vx = clampi(off / 4, -3, 3);
 hits++; rally++;
 if ((rally % 6) == 0 && ball_speed < speed_opt + 3)
  ball_speed++;
 ball_vy = (who == 1) ? -ball_speed : ball_speed;
 if (who == 1) cpu_err = (int)(rnd() % 17) - 8;
 blip(who == 1 ? 128 : 160);
}
static void step_game(int input){
 int fire_now, p2_fire, dirx;
 frame_no++;
 if (sound_timer > 0 && --sound_timer == 0) ay_tone(1, 0, 0);
 if (msg_timer > 0 && --msg_timer == 0) msg_code = 0;
 /* P1 move */
 if (input & MOVE_LEFT) p1_x -= 3;
 if (input & MOVE_RIGHT) p1_x += 3;
 if (input & MOVE_UP) p1_y -= 2;
 if (input & MOVE_DOWN) p1_y += 2;
 p1_x = clampi(p1_x, COURT_X + 2, COURT_R - 2 - PAD_W);
 p1_y = clampi(p1_y, 148, 180);
 /* P2: teclado O/P ou computador */
 if (players == 2) {
  if (rows_now[7] & 0x02) p2_x -= 3;   /* O */
  if (rows_now[0] & 0x04) p2_x += 3;   /* P */
 } else {
  int target, spd;
  if (!serving && ball_vy < 0)
   target = ball_x + 2 + cpu_err - PAD_W / 2;
  else
   target = 52;
  spd = (speed_opt >= 3) ? 3 : 2;
  if (p2_x < target - 1) p2_x += spd;
  else if (p2_x > target + 1) p2_x -= spd;
  if (p2_y > 36) p2_y--;
  else if (p2_y < 36) p2_y++;
 }
 p2_x = clampi(p2_x, COURT_X + 2, COURT_R - 2 - PAD_W);
 p2_y = clampi(p2_y, 34, 64);
 fire_now = (input & MOVE_FIRE) ? 1 : 0;
 p2_fire = (rows_now[7] & 0x20) ? 1 : 0;   /* . */
 if (substate == 1) {
  if (--sub_timer <= 0) {
   substate = 0;
   setup_serve();
   draw_scene();
  }
 } else if (serving) {
  serve_timer++;
  place_ball_at_server();
  dirx = 0;
  if (input & MOVE_LEFT) dirx = -1;
  if (input & MOVE_RIGHT) dirx = 1;
  if (server == 1) {
   if (fire_now && !fire_prev) do_serve(dirx);
  } else if (players == 2) {
   if ((p2_fire && !p2_fire_prev)
       || (fire_now && !fire_prev)) {
    dirx = 0;
    if (rows_now[7] & 0x02) dirx = -1;
    if (rows_now[0] & 0x04) dirx = 1;
    do_serve(dirx);
   }
  } else {
   if (serve_timer > 75)
    do_serve((int)(rnd() % 3) - 1);
  }
 } else {
  ball_x += ball_vx;
  ball_y += ball_vy;
  if (ball_x < COURT_X + 2) {
   ball_x = COURT_X + 2;
   if (ball_vx < 0) ball_vx = -ball_vx;
   blip(192);
  }
  if (ball_x > COURT_R - 6) {
   ball_x = COURT_R - 6;
   if (ball_vx > 0) ball_vx = -ball_vx;
   blip(192);
  }
  if (ball_vy > 0 && ball_y + 4 >= p1_y
      && ball_y <= p1_y + 4
      && ball_x + 4 >= p1_x && ball_x <= p1_x + PAD_W) {
   ball_y = p1_y - 4;
   paddle_hit(1);
  } else if (ball_vy < 0 && ball_y <= p2_y + 4
      && ball_y + 4 >= p2_y
      && ball_x + 4 >= p2_x && ball_x <= p2_x + PAD_W) {
   ball_y = p2_y + 4;
   paddle_hit(2);
  } else if (ball_y < COURT_Y - 4) {
   award_point(1);
   if (game_state != 2) { fire_prev = fire_now; return; }
  } else if (ball_y > COURT_B) {
   award_point(2);
   if (game_state != 2) { fire_prev = fire_now; return; }
  }
 }
 fire_prev = fire_now;
 p2_fire_prev = p2_fire;
 /* desenho incremental: apaga so o que moveu, repoe as
  * linhas da quadra e redesenha raquetes e bola */
 if (p1_x != prev_p1x || p1_y != prev_p1y
     || p2_x != prev_p2x || p2_y != prev_p2y
     || ball_x != prev_bx || ball_y != prev_by
     || msg_code != msg_drawn) {
  { int p1m, p2m, bm;
   p1m = (p1_x != prev_p1x || p1_y != prev_p1y);
   p2m = (p2_x != prev_p2x || p2_y != prev_p2y);
   bm = (ball_x != prev_bx || ball_y != prev_by);
   if (p1m) erase_mover(prev_p1x, prev_p1y, PAD_W);
   if (p2m) erase_mover(prev_p2x, prev_p2y, PAD_W);
   if (bm) erase_mover(prev_bx, prev_by, 4);
#ifdef SG6
   draw_court_lines();
#else
   if (p1m) restore_lines(prev_p1x, prev_p1y, PAD_W, 4);
   if (p2m) restore_lines(prev_p2x, prev_p2y, PAD_W, 4);
   if (bm) restore_lines(prev_bx, prev_by, 4, 4);
#endif
   if (p1m || (bm && prev_by + 4 >= p1_y
               && prev_by <= p1_y + 4
               && prev_bx + 4 >= p1_x
               && prev_bx <= p1_x + PAD_W))
    draw_paddle1();
   if (p2m || (bm && prev_by + 4 >= p2_y
               && prev_by <= p2_y + 4
               && prev_bx + 4 >= p2_x
               && prev_bx <= p2_x + PAD_W))
    draw_paddle2();
   draw_ball();
  }
  prev_p1x = p1_x; prev_p1y = p1_y;
  prev_p2x = p2_x; prev_p2y = p2_y;
  prev_bx = ball_x; prev_by = ball_y;
  /* so repoe a mensagem se o apagamento passou por ela */
  if (msg_code && prev_by > 80 && prev_by < 116)
   msg_drawn = -1;
 }
 draw_msg();
 if (hud_dirty) draw_hud();
}
#define MC_PLAY ((volatile unsigned char*)0x0104)
#define MC_PLAYMX ((volatile unsigned char*)0x0105)
#define MC_HEAD ((volatile unsigned char*)0x0106)
#define MC_RCRDPT ((volatile unsigned int*)0x0109)
#define MC_RECORD ((volatile unsigned char*)0x010B)
#define MC_JOB ((volatile unsigned char*)0x0120)
#define MC_SCOREA ((volatile unsigned char*)0x0123)
#define MC_SCOREB ((volatile unsigned char*)0x0124)
#define MC_JOBM ((volatile unsigned char*)0x0130)
#define MC_DSNAM ((volatile unsigned int*)0x0163)
#define MC_DENAM ((volatile unsigned int*)0x0165)
static void gaming_mode_init(void){int i;
 volatile unsigned char*page=(volatile unsigned char*)0x0100;
 for(i=0;i<256;i++)page[i]=0xFF;
 *MC_PLAY=0x01;*MC_PLAYMX=0x01;*MC_HEAD=0x00;*MC_RCRDPT=0x010B;
 for(i=0;i<16;i++)MC_RECORD[i]=0;
 *MC_JOB=0xC9;*MC_SCOREA=0;*MC_SCOREB=0;*MC_JOBM=0xC9;
 page[0x39]=0;page[0x42]=0;page[0x4B]=0;page[0x5E]=0;
 *MC_DSNAM=0x8000;*MC_DENAM=0x8200;}
int main(void){
 score = 0; hi_score = 0; paused = 0; frame_no = 0;
 games = 0; hud_dirty = 0; sound_timer = 0;
 msg_code = 0; msg_drawn = -1; msg_timer = 0; rng_state = 0xACE1;
 players = 1; sets_to_win = 2; speed_opt = 2;
 p1_x = 52; p1_y = 176; p2_x = 52; p2_y = 36;
 ball_x = 62; ball_y = 170; ball_vx = 0; ball_vy = 0;
 ball_speed = 3; serving = 1; server = 1; serve_timer = 0;
 pts1 = 0; pts2 = 0; games1 = 0; games2 = 0;
 sets1 = 0; sets2 = 0; rally = 0; hits = 0;
 points_played = 0; winner = 0; matches1 = 0;
 substate = 0; sub_timer = 0;
 fire_prev = 0; p2_fire_prev = 0; cpu_err = 0;
 prev_p1x = 52; prev_p1y = 176; prev_p2x = 52; prev_p2y = 36;
 prev_bx = 62; prev_by = 170;
 game_state = 0; control_joystick_mode = 0;
#ifdef SG6
 sg_target = (unsigned char*)0x8000;
#endif
 __asm__("\tdi\n"); gaming_mode_init();
#if defined(SG6)
 z80_outp(0x80, 0x60);
#elif defined(MONO)
 z80_outp(0x80, 0x9E);
#else
 z80_outp(0x80, 0x98);
#endif
 ay_init();
 *(unsigned char*)0x0038 = 0xC3;
 *(unsigned int*)0x0039 = (unsigned int)tick_isr;
 ticks = 0; next_frame = 0; input_reset();
 __asm__("\tei\n"); draw_title();
 for (;;) { int input, back;
  poll_input(); input = read_input();
  back = control_joystick_mode ? ev_char == '9'
       : ev_char == 'M' || ev_char == '\\';
  if (game_state == 0) {
   if (ev_char == 'H') { game_state = 1; draw_help(); }
   else if (ev_char == 'T') {
    players = (players == 1) ? 2 : 1; draw_title();
   } else if (ev_char == 'B') {
    sets_to_win = (sets_to_win == 2) ? 3 : 2; draw_title();
   } else if (ev_char == 'V') {
    speed_opt = (speed_opt >= 3) ? 1 : speed_opt + 1;
    draw_title();
   } else if (ev_char == 'M' || ev_char == '\\'
              || ev_char == '[') {
    control_joystick_mode = 0; setup_game();
   } else if (ev_char == '9') {
    control_joystick_mode = 1; setup_game();
   }
  } else if (game_state == 1) {
   if (ev_char == 'M' || ev_char == '\\' || ev_char == '9') {
    game_state = 0; draw_title();
   }
  } else if (game_state == 3) {
   if (back) { game_state = 0; draw_title(); }
  } else if (game_state == 2) {
   if (ev_char == 'A') { game_state = 0; draw_title(); }
   else if (ev_char == '[') {
    paused = paused ? 0 : 1;
    if (paused) {
#ifndef SG6
     draw_small_centered(100, "PAUSA");
#else
     draw_text_xy(22, 22, "PAUSA", C_TXT, 1);
#endif
    } else draw_scene();
   } else if (!paused) {
    step_game(input);
   }
  }
  frame_wait();
 }
 return 0;
}
