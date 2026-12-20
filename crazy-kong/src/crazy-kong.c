/*
 * CRAZY KONG ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ----------------------------------------------------
 * EDICAO DISTINTA CONFIRMADA (troca declarada): o titulo
 * pedido era Donkey Kong, mas nao ha edicao ZX81 oficial
 * de Donkey Kong nas descricoes publicas (as edicoes
 * catalogadas sao arcade e outras maquinas, incl. ZX
 * Spectrum); no ZX81 o tema veio em clones, e Krazy Kong
 * e Kongs Revenge ja foram convertidos neste conjunto.
 * Entrou a edicao distinta confirmada ainda nao
 * convertida: Crazy Kong, ZX81 16K, 1983, de Christoph
 * Zwerschke - versao inspirada em Donkey Kong com
 * graficos grandes e campo varias telas de altura com
 * rolagem ao subir; o heroi corre, sobe escadas, pula e
 * usa os martelos espalhados para esmagar barris, entre
 * perigos e itens, ate alcancar o topo e salvar a moca.
 * Recriacao original em tela unica (adaptacao declarada:
 * sem rolagem, sem elevadores), escrita do zero em C
 * (z88dk, alvo +mc1000). Nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som do original foi copiado (o som
 * e adaptacao: o ZX81 nao tinha). Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 40 do conjunto ZX 81 - MC 1000. Motor no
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
#define C_WALL    2
#define C_FIELD   0
#define C_PLAYER  1
#define C_ALIEN   3
#define C_WEAPON  1
#define C_EYE     4
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_FIELD   0
#define C_PLAYER  0
#define C_ALIEN   0
#define C_WEAPON  0
#define C_EYE     1
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_FIELD   0
#define C_PLAYER  1
#define C_ALIEN   3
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
 * Crazy Kong (ZX81 16K, 1983, Christoph Zwerschke): a
 * edicao ZX81 distinta, inspirada em Donkey Kong, com
 * graficos grandes e campo varias telas de altura com
 * rolagem ao subir; o heroi corre, sobe escadas, pula e
 * usa os martelos espalhados para esmagar barris, entre
 * perigos, itens e elevadores/pisos que desabam, ate
 * alcancar o topo. Recriacao original, tela unica
 * (adaptacao declarada), desenhos proprios. */
#define GROUND_Y 170
#define GIRDER_N 5
static const int gir_y[5] = {170, 140, 110, 80, 50};
static const int gir_x0[5] = {0, 0, 16, 0, 16};
static const int gir_x1[5] = {128, 112, 128, 112, 128};
static const int lad_x[4][2] = {{96, 24}, {32, 104}, {96, 24}, {32, 104}};
int game_state;
int score, hi_score, level, lives, paused, frame_no, games;
int player_x, player_y, player_vy, grounded, facing;
int climbing, jumping, hammer_timer, bonus, rescued;
int substate, sub_timer, smashed, jumped_over;
int barrel_x[6], barrel_y[6], barrel_gir[6], barrel_alive[6];
int barrels_alive, invuln_timer, spawn_timer;
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int jump_cd, hammer_x, hammer_y, hammer_taken, bonus_tick;
static int prev_px, prev_py, prev_bx[6], prev_by[6], prev_alive[6];
static unsigned int rng_state;
static void mirror_score(void){*(volatile unsigned char*)0x0123=(unsigned char)score;*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);if(score>hi_score)hi_score=score;}
static void add_score(int n){score+=n;if(score>32000)score=32000;mirror_score();hud_dirty=1;}
static void draw_small_centered(int y,const char*s){
#ifdef SG6
 int x=(64-slen(s)*4)/2; if(x<0)x=0; draw_text_xy(x,y,s,C_TXT,1);
#else
 int x=(128-slen(s)*4)/2; if(x<0)x=0; draw_text_xy(x,y,s,C_TXT,1);
#endif
}
static unsigned int rnd(void){rng_state^=rng_state<<7;rng_state^=rng_state>>9;rng_state^=rng_state<<8;return rng_state;}
static void blip(int period){ay_tone(1,period,7);sound_timer=2;}
static unsigned char col_a(void){
#if defined(MONO)
 return 0;
#else
 return 1;
#endif
}
static unsigned char col_b(void){
#if defined(MONO)
 return 0;
#else
 return 3;
#endif
}
static unsigned char col_c(void){
#if defined(MONO)
 return 0;
#else
 return 0;
#endif
}
static void draw_girders(void){int i,j,x;
#ifdef SG6
 for(i=0;i<GIRDER_N;i++)
  rect_el(gir_x0[i]>>1,gir_y[i]>>2,
          (gir_x1[i]-gir_x0[i])>>1,1,col_b());
 for(i=0;i<4;i++)for(j=0;j<2;j++){
  rect_el(lad_x[i][j]>>1,gir_y[i+1]>>2,1,7,col_a());
  rect_el((lad_x[i][j]>>1)+3,gir_y[i+1]>>2,1,7,col_a());}
 return;
#endif
 for(i=0;i<GIRDER_N;i++){
  rect(gir_x0[i],gir_y[i],gir_x1[i]-gir_x0[i],3,col_b());
  rect(gir_x0[i],gir_y[i]+3,gir_x1[i]-gir_x0[i],1,col_a());
  for(x=gir_x0[i]+4;x<gir_x1[i]-2;x+=12)
   rect(x,gir_y[i]+1,2,1,C_BG==1?1:2);}
 for(i=0;i<4;i++)for(j=0;j<2;j++){
  x=lad_x[i][j];
  rect(x,gir_y[i+1],2,gir_y[i]-gir_y[i+1],col_a());
  rect(x+6,gir_y[i+1],2,gir_y[i]-gir_y[i+1],col_a());
  for(x=gir_y[i+1]+5;x<gir_y[i];x+=7)
   rect(lad_x[i][j],x,8,1,col_a());}
}
static void draw_kong(void){
 rect(20,28,16,6,col_b());
 rect(23,30,3,3,col_a());rect(30,30,3,3,col_a());
 rect(18,34,20,10,col_b());
 rect(24,37,8,7,col_a());
 rect(14,36,5,12,col_c());rect(37,36,5,12,col_c());
}
static void draw_girl(void){
 rect(112,34,6,5,col_a());
 rect(110,39,10,7,col_b());
 rect(111,46,3,4,col_a());rect(116,46,3,4,col_a());
}
static void draw_player_at(int x,int y){
 rect(x+2,y,5,4,col_a());
 rect(x+1,y+4,7,5,col_b());
 rect(x+(facing>0?7:0),y+4,2,5,col_a());
 rect(x+1,y+9,3,3,col_c());
 rect(x+5,y+9,3,3,col_c());
 if(hammer_timer>0){
  int hx=x+(facing>0?9:-5);
  int hy=((frame_no/4)%2==0)?y-6:y+2;
  rect(hx,hy,5,4,col_a());
  rect(hx+2,hy+4,2,5,col_c());}
}
static void draw_barrel_at(int x,int y){
 rect(x+1,y,6,8,col_c());
 rect(x,y+1,8,6,col_c());
 rect(x+1,y+2,6,1,col_a());
 rect(x+1,y+5,6,1,col_a());
}
static void draw_hammer_at(int x,int y){
 rect(x,y,7,4,col_a());
 rect(x+3,y+4,2,5,col_c());
}
static void erase_sprite(int x,int y,int w,int h){
 rect(x-2,y-8,w+6,h+10,C_BG);}
static void draw_hud(void){char buf[40],num[10];
#ifdef SG6
 rect_el(0,0,64,6,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);
 draw_text_xy(1,0,buf,C_TXT,1);
 scopy(buf,"N");num_to_str(num,level);scat(buf,num);
 draw_text_xy(29,0,buf,C_TXT,1);
 scopy(buf,"V");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(41,0,buf,C_TXT,1);
 scopy(buf,"B");num_to_str(num,bonus/100);scat(buf,num);
 draw_text_xy(51,0,buf,C_TXT,1);
#else
 rect(0,0,128,20,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);
 draw_text_xy(2,2,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);
 draw_text_xy(74,2,buf,C_TXT,1);
 scopy(buf,"VIDAS ");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(2,11,buf,C_TXT,1);
 scopy(buf,"BONUS ");num_to_str(num,bonus);scat(buf,num);
 draw_text_xy(58,11,buf,C_TXT,1);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
 if(code==1)return "MARTELO";
 if(code==2)return "BARRIL ESMAGADO";
 if(code==3)return "SALVOU A MOCA";
 if(code==4)return "PULOU O BARRIL";
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;
 msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,43,64,5,4);
 if(msg_code)draw_small_centered(43,msg_text(msg_code));
#else
 rect(0,180,128,10,C_BG);
 if(msg_code)draw_small_centered(182,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){
 msg_code=code;msg_timer=frames;}
static void draw_scene(void){int i;
 clear_screen();draw_hud();draw_girders();
 draw_kong();draw_girl();
 if(!hammer_taken)draw_hammer_at(hammer_x,hammer_y);
 msg_drawn=-1;draw_msg();
 prev_px=player_x;prev_py=player_y;
 for(i=0;i<6;i++){prev_bx[i]=barrel_x[i];
  prev_by[i]=barrel_y[i];prev_alive[i]=barrel_alive[i];}
}
static void count_barrels(void){int i,n=0;
 for(i=0;i<6;i++)if(barrel_alive[i])n++;
 barrels_alive=n;}
static void spawn_barrel(void){int i;
 for(i=0;i<6;i++)if(!barrel_alive[i]){
  barrel_alive[i]=1;barrel_gir[i]=4;
  barrel_x[i]=44;barrel_y[i]=gir_y[4]-8;
  count_barrels();return;}}
static void setup_level(void){int i;
 player_x=8;player_y=GROUND_Y-12;player_vy=0;
 grounded=1;facing=1;climbing=0;jumping=0;
 hammer_timer=0;hammer_taken=0;
 hammer_x=60;hammer_y=gir_y[2]-9;
 bonus=5000;bonus_tick=0;
 substate=0;sub_timer=0;invuln_timer=60;jump_cd=30;
 spawn_timer=40;
 for(i=0;i<6;i++)barrel_alive[i]=0;
 count_barrels();draw_scene();}
static void setup_game(void){
 score=0;level=1;lives=3;smashed=0;jumped_over=0;
 rescued=0;games++;
 rng_state=(unsigned int)(ticks+frame_no+games*7919+0xACE1);
 frame_no=0;paused=0;msg_code=0;msg_timer=0;
 mirror_score();game_state=2;
 setup_level();sfx_enc();}
static void draw_title(void){int i;
 level=1;facing=1;hammer_timer=30;frame_no=0;
 for(i=0;i<6;i++)barrel_alive[i]=0;
 hammer_taken=0;hammer_x=60;hammer_y=gir_y[2]-9;
 clear_screen();
 draw_line(0,"CRAZY KONG",C_TXT);
 draw_girders();draw_kong();draw_girl();
 draw_player_at(52,gir_y[1]-12);
 draw_barrel_at(84,gir_y[1]-8);
 draw_barrel_at(30,gir_y[3]-8);
 draw_hammer_at(hammer_x,hammer_y);
 hammer_timer=0;
#ifdef SG6
 draw_small_centered(37,"M FOGO COMECA");
#else
 draw_text_xy(2,178,"SUBA E SALVE A MOCA",C_TXT,1);
 {char buf[40],num[10];
  scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
  draw_text_xy(58,24,buf,C_TXT,1);
  draw_text_xy(58,32,"M FOGO COMECA",C_TXT,1);
  draw_text_xy(58,40,"H AJUDA",C_TXT,1);}
#endif
}
static void draw_help(void){clear_screen();
 draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(10,"SUBA AS ESCADAS");
 draw_small_centered(17,"PULE OS BARRIS");
 draw_small_centered(24,"PEGUE O MARTELO");
 draw_small_centered(31,"ESMAGUE BARRIS");
 draw_small_centered(38,"SALVE A MOCA");
 draw_small_centered(43,"M FOGO VOLTA");
#else
 draw_small_centered(36,"O MACACO JOGA BARRIS DO TOPO");
 draw_small_centered(48,"SUBA PELAS ESCADAS ATE A MOCA");
 draw_small_centered(60,"PULANDO OU DESVIANDO DOS BARRIS");
 draw_small_centered(72,"PEGUE O MARTELO PARA ESMAGAR");
 draw_small_centered(84,"BARRIS POR ALGUNS SEGUNDOS");
 draw_small_centered(96,"O BONUS CAI COM O TEMPO");
 draw_small_centered(110,"5 8 MOVE  7 6 ESCADA");
 draw_small_centered(122,"M OU FOGO PULA");
 draw_small_centered(134,"ENTER PAUSA  T TITULO");
 draw_small_centered(152,"M OU FOGO VOLTA");
#endif
}
static void draw_num_line(int row,const char*label,int v){
 char buf[40],num[10];scopy(buf,label);
 num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();
 draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);
 draw_num_line(3,"NIVEL ",level);
 draw_num_line(4,"ESMAGADOS ",smashed);
 draw_num_line(5,"RECORD ",hi_score);
#ifdef SG6
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(150,"M OU FOGO VOLTA");
#endif
}
static void game_over(void){game_state=3;mirror_score();
 draw_end();sfx_doom();}
static int overlap(int ax,int ay,int aw,int ah,
                   int bx,int by,int bw,int bh){
 if(ax+aw<=bx)return 0;
 if(bx+bw<=ax)return 0;
 if(ay+ah<=by)return 0;
 if(by+bh<=ay)return 0;
 return 1;}
static void die(void){
 substate=1;sub_timer=45;sfx_doom();}
static void respawn(void){
 lives--;hud_dirty=1;
 if(lives<=0){game_over();return;}
 setup_level();}
static void rescue(void){
 rescued++;add_score(bonus);
 set_msg(3,120);sfx_fanfare();
 level++;hud_dirty=1;setup_level();}
static int girder_at_feet(int feet,int cx){int i;
 for(i=0;i<GIRDER_N;i++)
  if(feet==gir_y[i]&&cx>=gir_x0[i]&&cx<gir_x1[i])
   return i;
 return -1;}
static int ladder_near(int cx,int feet,int up){int i,j;
 for(i=0;i<4;i++)for(j=0;j<2;j++){
  int lx=lad_x[i][j]+4;
  if(cx<lx-4||cx>lx+4)continue;
  if(up&&feet==gir_y[i])return lx;
  if(!up&&feet==gir_y[i+1])return lx;}
 return -1;}
static int on_ladder_span(int cx,int feet){int i,j;
 for(i=0;i<4;i++)for(j=0;j<2;j++){
  int lx=lad_x[i][j]+4;
  if(cx<lx-3||cx>lx+3)continue;
  if(feet>gir_y[i+1]&&feet<gir_y[i])return lx;}
 return -1;}
static void step_game(int input){int i,cx,feet,sp;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 if(jump_cd>0)jump_cd--;
 if(invuln_timer>0)invuln_timer--;
 if(hammer_timer>0)hammer_timer--;
 if(substate==1){
  if(--sub_timer<=0)respawn();
  draw_msg();if(hud_dirty)draw_hud();
  return;}
 if(++bonus_tick>=30){bonus_tick=0;
  if(bonus>0){bonus-=100;hud_dirty=1;}
  else{die();draw_msg();return;}}
 cx=player_x+4;feet=player_y+12;
 if(climbing){
  if(input&MOVE_UP)player_y-=3;
  if(input&MOVE_DOWN)player_y+=3;
  feet=player_y+12;
  if(on_ladder_span(cx,feet)<0){
   climbing=0;
   if(girder_at_feet(feet,cx)>=0){
    grounded=1;player_vy=0;}
   else grounded=0;}
 }else if(jumping||!grounded){
  if(input&MOVE_LEFT){player_x-=2;facing=-1;}
  if(input&MOVE_RIGHT){player_x+=2;facing=1;}
  player_vy+=1;if(player_vy>5)player_vy=5;
  {int old_feet=feet;
   player_y+=player_vy;feet=player_y+12;
   if(player_vy>=0){
    for(i=0;i<GIRDER_N;i++){
     if(player_x+4<gir_x0[i]||player_x+4>=gir_x1[i])continue;
     if(old_feet<=gir_y[i]&&feet>=gir_y[i]){
      player_y=gir_y[i]-12;player_vy=0;
      grounded=1;jumping=0;}}}}
 }else{
  if(input&MOVE_LEFT){player_x-=2;facing=-1;}
  if(input&MOVE_RIGHT){player_x+=2;facing=1;}
  cx=player_x+4;
  if((input&MOVE_UP)&&hammer_timer==0){
   int lx=ladder_near(cx,feet,1);
   if(lx>=0){player_x=lx-4;climbing=1;grounded=0;
    player_y-=3;}}
  else if((input&MOVE_DOWN)&&hammer_timer==0){
   int lx=ladder_near(cx,feet,0);
   if(lx>=0){player_x=lx-4;climbing=1;grounded=0;
    player_y+=3;}}
  else if((input&MOVE_FIRE)&&jump_cd==0&&hammer_timer==0){
   jumping=1;grounded=0;player_vy=-6;jump_cd=18;
   blip(160);}
  else if(girder_at_feet(feet,cx)<0){
   grounded=0;player_vy=1;}
 }
 if(player_x<0)player_x=0;
 if(player_x>119)player_x=119;
 if(!hammer_taken&&overlap(player_x,player_y,9,12,
                            hammer_x,hammer_y,7,9)){
  hammer_taken=1;hammer_timer=240;
  set_msg(1,90);sfx_ok();}
 if(player_y+12==gir_y[4]&&player_x>=100){
  rescue();draw_msg();if(hud_dirty)draw_hud();return;}
 count_barrels();
 {int wanted=2+level;if(wanted>6)wanted=6;
  if(barrels_alive<wanted&&--spawn_timer<=0){
   spawn_barrel();
   spawn_timer=110-level*10;
   if(spawn_timer<45)spawn_timer=45;}}
 sp=1+(level>=3?1:0);
 for(i=0;i<6;i++){int dir,g;
  if(!barrel_alive[i])continue;
  g=barrel_gir[i];
  dir=(g%2==0)?1:-1;
  if(barrel_y[i]+8<gir_y[g]){
   barrel_y[i]+=3;
   if(barrel_y[i]+8>=gir_y[g])barrel_y[i]=gir_y[g]-8;
  }else{
   barrel_x[i]+=dir*sp;
   if(g>0&&(rnd()%90)==0){
    int j;
    for(j=0;j<2;j++)
     if(barrel_x[i]+4>=lad_x[g-1][j]
        &&barrel_x[i]+4<=lad_x[g-1][j]+8){
      barrel_gir[i]=g-1;break;}}
   if(dir>0&&barrel_x[i]+8>=gir_x1[g]){
    if(g==0){barrel_alive[i]=0;}
    else{barrel_gir[i]=g-1;barrel_x[i]=gir_x1[g]-8;}}
   if(dir<0&&barrel_x[i]<=gir_x0[g]){
    if(g==0){barrel_alive[i]=0;}
    else{barrel_gir[i]=g-1;barrel_x[i]=gir_x0[g];}}}
  if(!barrel_alive[i])continue;
  if(overlap(player_x,player_y,9,12,
             barrel_x[i],barrel_y[i],8,8)){
   if(hammer_timer>0){
    barrel_alive[i]=0;smashed++;
    add_score(300);set_msg(2,90);blip(64);
    erase_sprite(barrel_x[i],barrel_y[i],8,8);
   }else if(invuln_timer==0){
    die();break;}}
  else if(jumping&&player_vy>=-2
          &&barrel_x[i]+8>player_x
          &&barrel_x[i]<player_x+9
          &&player_y+12<=barrel_y[i]+2
          &&player_y+12>barrel_y[i]-8){
   if(invuln_timer==0){
    jumped_over++;add_score(100);
    set_msg(4,60);invuln_timer=20;blip(96);}}}
 count_barrels();
 if(substate!=0){draw_msg();if(hud_dirty)draw_hud();return;}
 erase_sprite(prev_px,prev_py,9,12);
 for(i=0;i<6;i++)
  if(prev_alive[i])erase_sprite(prev_bx[i],prev_by[i],8,8);
 draw_girders();draw_kong();draw_girl();
 if(!hammer_taken)draw_hammer_at(hammer_x,hammer_y);
 for(i=0;i<6;i++)if(barrel_alive[i])
  draw_barrel_at(barrel_x[i],barrel_y[i]);
 if(invuln_timer==0||(frame_no%6)<3||hammer_timer>0)
  draw_player_at(player_x,player_y);
 prev_px=player_x;prev_py=player_y;
 for(i=0;i<6;i++){prev_bx[i]=barrel_x[i];
  prev_by[i]=barrel_y[i];prev_alive[i]=barrel_alive[i];}
 draw_msg();
 if(hud_dirty)draw_hud();}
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
 int i;
 score=0;hi_score=0;level=1;lives=3;paused=0;frame_no=0;
 games=0;hud_dirty=0;sound_timer=0;
 msg_code=0;msg_drawn=-1;msg_timer=0;rng_state=0xACE1;
 player_x=8;player_y=GROUND_Y-12;player_vy=0;
 grounded=1;facing=1;climbing=0;jumping=0;
 hammer_timer=0;bonus=5000;rescued=0;
 substate=0;sub_timer=0;smashed=0;jumped_over=0;
 barrels_alive=0;invuln_timer=0;spawn_timer=40;
 jump_cd=0;hammer_x=60;hammer_y=gir_y[2]-9;
 hammer_taken=0;bonus_tick=0;
 game_state=0;control_joystick_mode=0;
 for(i=0;i<6;i++){barrel_x[i]=0;barrel_y[i]=0;
  barrel_gir[i]=4;barrel_alive[i]=0;
  prev_bx[i]=0;prev_by[i]=0;prev_alive[i]=0;}
 prev_px=8;prev_py=GROUND_Y-12;
#ifdef SG6
 sg_target=(unsigned char*)0x8000;
#endif
 __asm__("\tdi\n");gaming_mode_init();
#if defined(SG6)
 z80_outp(0x80,0x60);
#elif defined(MONO)
 z80_outp(0x80,0x9E);
#else
 z80_outp(0x80,0x98);
#endif
 ay_init();
 *(unsigned char*)0x0038=0xC3;
 *(unsigned int*)0x0039=(unsigned int)tick_isr;
 ticks=0;next_frame=0;input_reset();
 __asm__("\tei\n");draw_title();
 for(;;){int input,back;
  poll_input();input=read_input();
  back=control_joystick_mode?ev_char=='9':ev_char=='M'||ev_char=='\\';
  if(game_state==0){
   if(ev_char=='H'){game_state=1;draw_help();}
   else if(ev_char=='M'||ev_char=='\\'||ev_char=='['){
    control_joystick_mode=0;setup_game();}
   else if(ev_char=='9'){control_joystick_mode=1;setup_game();}
  }else if(game_state==1){
   if(ev_char=='M'||ev_char=='\\'||ev_char=='9'){
    game_state=0;draw_title();}
  }else if(game_state==3){
   if(back){game_state=0;draw_title();}
  }else if(game_state==2){
   if(ev_char=='T'){game_state=0;draw_title();}
   else if(ev_char=='['){paused=paused?0:1;
    if(paused){
#ifndef SG6
     draw_small_centered(88,"PAUSA");
#else
     draw_text_xy(22,22,"PAUSA",C_TXT,1);
#endif
    }else draw_scene();
   }else if(!paused){
    step_game(input);}
  }
  frame_wait();}
 return 0;}
