/*
 * STAR WARS ZX81 MC-1000 - conversao
 * ----------------------------------------------------
 * Edicao ZX81 CONFIRMADA em descricoes publicas: o
 * catalogo Sinclair Library registra Star Wars para
 * ZX81 16K (editora nao registrada) e um anuncio de
 * 1981 (Practical Computing, K. J. Gouldstone) descreve
 * "ZX81 STAR WARS, 16K, full realtime moving graphics,
 * on screen scoring, fire the photon gun and explode
 * the empire ship, written in Basic". E essa a base:
 * graficos em tempo real, placar na tela, atirar a arma
 * de fotons e explodir a nave do Imperio. Nao e o
 * Star Wars de arcade/Spectrum (Domark, 1987), nem o
 * Star Trek nem o Galactic Patrol ja convertidos.
 * Recriacao original escrita do zero em C (z88dk, alvo
 * +mc1000). Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado (o som e
 * adaptacao: o ZX81 nao tinha). Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 43 do conjunto ZX 81 - MC 1000. Motor no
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
 * Star Wars (ZX81 16K, BASIC, anuncio de 1981): graficos
 * em tempo real, placar na tela, atire a arma de fotons
 * e exploda a nave do Imperio. Recriacao original a
 * partir dessa descricao publica, desenhos proprios.
 * Adaptacoes declaradas (a descricao nao detalha
 * pontos, vidas nem tipos): mira livre com o caca
 * rebelde embaixo seguindo a mira, quatro tipos de
 * nave do Imperio, 20 cargas de foton, escudo de 3
 * pontos e escudo defletor que protege mas impede
 * atirar, nivel a cada 4 abates com +4 fotons e
 * reparo de escudo a cada 8 abates. */
int game_state;
int score, hi_score, level, shields, paused, frame_no, games;
int cross_x, cross_y, exposed, photons;
int kills, shots_fired, hits_taken, escapes;
int shield_downs, shield_ups, shield_saves;
int enemy_type, enemy_x, enemy_y, enemy_w, enemy_h;
int enemy_dir, enemy_alive, enemy_hp, spawn_count;
int bolt_active, bolt_x, bolt_y, bolt_tx, bolt_ty;
int shot_active, shot_x, shot_y;
int substate, sub_timer, msg_code;
static int hud_dirty, sound_timer, msg_drawn, msg_timer;
static int fire_prev, enemy_move_cd, enemy_fire_cd;
static int bolt_dx, bolt_dy;
static int prev_cx, prev_cy, prev_ex, prev_ey, prev_shipx;
static int prev_bx, prev_by, prev_tx2, prev_ty2;
static int prev_exp, prev_sub;
static unsigned int rng_state;
static const int type_w[4] = {22, 28, 18, 32};
static const int type_h[4] = {10, 12, 8, 14};
static const int type_hp[4] = {1, 2, 1, 3};
static const int type_pts[4] = {100, 200, 300, 500};
static const int type_period[4] = {2, 3, 1, 4};
static const int type_dx[4] = {1, 1, 2, 1};
static const unsigned char star_xy[30][2] = {
 {8,36},{31,52},{57,40},{83,58},{109,38},{121,74},
 {14,86},{42,74},{68,90},{96,82},{118,104},{22,112},
 {49,122},{76,116},{104,130},{9,140},{36,148},{63,138},
 {90,150},{116,144},{26,64},{71,66},{99,100},{52,104},
 {16,126},{85,124},{124,52},{44,34},{67,152},{112,160}
};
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
static int iabs(int v){if(v<0)return -v;return v;}
static unsigned char ecol(int t){
#if defined(MONO)
 (void)t; return 0;
#else
 if(t==0)return 3;
 if(t==1)return 0;
 if(t==2)return 1;
 return 3;
#endif
}
static unsigned char cross_col(void){
#if defined(MONO)
 return 0;
#else
 return 3;
#endif
}
static unsigned char ship_col(void){
#if defined(MONO)
 return 0;
#elif defined(SG6)
 return exposed ? 1 : 0;
#else
 return exposed ? 1 : 0;
#endif
}
static void draw_stars(void){
 int i;
 for(i=0;i<30;i++)
  rect(star_xy[i][0],star_xy[i][1],1,1,C_TXT);
}
static void erase_area(int x,int y,int w,int h){
 int i;
 rect(x,y,w,h,C_BG);
#ifdef SG6
 (void)i;
 return;
#endif
 for(i=0;i<30;i++){
  int sx=star_xy[i][0],sy=star_xy[i][1];
  if(sx>=x&&sx<x+w&&sy>=y&&sy<y+h)
   rect(sx,sy,1,1,C_TXT);
 }
}
static void draw_enemy_shape(int x,int y,int t){
 unsigned char c=ecol(t);
 int w=type_w[t],h=type_h[t];
 if(t==0){                    /* caca do Imperio: paineis */
  rect(x,y,4,h,c);
  rect(x+w-4,y,4,h,c);
  rect(x+4,y+4,w-8,2,c);
  rect(x+9,y+2,4,6,c);
 }else if(t==1){              /* cruzador em cunha */
  rect(x,y+2,w-10,3,c);
  rect(x+3,y+5,w-8,3,c);
  rect(x+7,y+8,w-12,3,c);
  rect(x+w-8,y,5,5,c);
 }else if(t==2){              /* dardo rapido */
  rect(x,y+3,w,2,c);
  rect(x+5,y+1,w-10,2,c);
  rect(x+7,y+5,w-14,2,c);
  rect(x+8,y,2,8,c);
 }else{                       /* nave capital em cunha */
  rect(x,y+2,w-14,4,c);
  rect(x+4,y+6,w-12,4,c);
  rect(x+9,y+10,w-18,4,c);
  rect(x+w-10,y,7,6,c);
  rect(x+13,y+7,5,2,C_BG);
 }
}
static void draw_enemy(void){
 if(enemy_alive)
  draw_enemy_shape(enemy_x,enemy_y,enemy_type);
}
static void draw_cross(void){
 unsigned char c=cross_col();
 rect(cross_x-5,cross_y,4,1,c);
 rect(cross_x+2,cross_y,4,1,c);
 rect(cross_x,cross_y-5,1,4,c);
 rect(cross_x,cross_y+2,1,4,c);
 rect(cross_x,cross_y,1,1,c);
}
static void draw_ship(void){
 int x=cross_x;
 unsigned char c=ship_col();
 rect(x-1,172,3,12,c);          /* fuselagem */
 rect(x-12,180,10,3,c);         /* asas em X */
 rect(x+2,180,10,3,c);
 rect(x-12,187,10,3,c);
 rect(x+2,187,10,3,c);
 rect(x-13,178,2,4,c);
 rect(x+11,178,2,4,c);
 rect(x-13,188,2,4,c);
 rect(x+11,188,2,4,c);
 if(!exposed){                  /* escudo defletor */
#ifndef MONO
  rect(x-15,170,30,1,cross_col());
  rect(x-15,170,1,22,cross_col());
  rect(x+14,170,1,22,cross_col());
#endif
 }
}
static void draw_bolt(void){
 if(bolt_active)
  rect(bolt_x-1,bolt_y-1,3,3,cross_col());
}
static void draw_shot(void){
 if(shot_active){
  rect(shot_x,shot_y,2,5,C_TXT);
  rect(shot_x,shot_y+5,2,3,cross_col());
 }
}
static void draw_burst(void){
 int cx=enemy_x+enemy_w/2,cy=enemy_y+enemy_h/2;
 int r=4+(24-sub_timer)/2;
 unsigned char c=cross_col();
 rect(cx-r,cy,2*r,2,c);
 rect(cx,cy-r,2,2*r,c);
 rect(cx-r/2,cy-r/2,r,r,C_TXT);
}
static void draw_hud(void){char buf[40],num[10];
#ifdef SG6
 rect_el(0,0,64,6,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);
 draw_text_xy(1,0,buf,C_TXT,1);
 scopy(buf,"N");num_to_str(num,level);scat(buf,num);
 draw_text_xy(22,0,buf,C_TXT,1);
 scopy(buf,"E");num_to_str(num,shields);scat(buf,num);
 draw_text_xy(31,0,buf,C_TXT,1);
 scopy(buf,"F");num_to_str(num,photons);scat(buf,num);
 draw_text_xy(40,0,buf,C_TXT,1);
 draw_text_xy(50,0,exposed?"LIV":"ESC",C_TXT,1);
#else
 rect(0,0,128,26,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);
 draw_text_xy(2,2,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);
 draw_text_xy(74,2,buf,C_TXT,1);
 scopy(buf,"ESCUDO ");num_to_str(num,shields);scat(buf,num);
 draw_text_xy(2,10,buf,C_TXT,1);
 scopy(buf,"FOTONS ");num_to_str(num,photons);scat(buf,num);
 draw_text_xy(62,10,buf,C_TXT,1);
 scopy(buf,"ABATES ");num_to_str(num,kills);scat(buf,num);
 draw_text_xy(2,18,buf,C_TXT,1);
 draw_text_xy(74,18,exposed?"CANHAO LIVRE":"ESCUDO LIGADO",
              exposed?cross_col():C_TXT,1);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
 if(code==1)return "BAIXE O ESCUDO";
 if(code==2)return "NAVE DESTRUIDA";
 if(code==3)return "ERROU O FOTON";
 if(code==4)return "ESCUDO ATINGIDO";
 if(code==5)return "ESCUDO SALVOU";
 if(code==6)return "DESVIOU DO FOGO";
 if(code==7)return "CANHAO LIVRE";
 if(code==8)return "ESCUDO LIGADO";
 if(code==9)return "FOTONS +4";
 if(code==10)return "ATINGIU A NAVE";
 if(code==11)return "NAVE ESCAPOU";
 if(code==12)return "ESCUDO +1";
 if(code==13)return "MIRE E ATIRE";
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;
 msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,41,64,5,4);
 if(msg_code)draw_small_centered(41,msg_text(msg_code));
#else
 rect(0,162,128,7,C_BG);
 if(msg_code)draw_small_centered(163,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){
 msg_code=code;msg_timer=frames;}
static void draw_scene(void){
 clear_screen();
#ifndef SG6
 draw_stars();
 rect(0,26,128,1,C_WALL);
 rect(0,160,128,1,C_WALL);
#else
 rect_el(0,6,64,1,2);
 rect_el(0,40,64,1,2);
#endif
 draw_hud();
 draw_enemy();draw_bolt();draw_shot();
 draw_cross();draw_ship();
 prev_cx=cross_x;prev_cy=cross_y;
 prev_ex=enemy_x;prev_ey=enemy_y;
 prev_shipx=cross_x;prev_exp=exposed;
 prev_bx=bolt_x;prev_by=bolt_y;
 prev_tx2=shot_x;prev_ty2=shot_y;
 msg_drawn=-1;draw_msg();}
static void spawn_enemy(void){
 spawn_count++;
 if(spawn_count==1){
  enemy_type=0;enemy_dir=1;
 }else{
  enemy_type=(int)(rnd()%4);
  enemy_dir=(rnd()&1)?-1:1;
 }
 enemy_w=type_w[enemy_type];
 enemy_h=type_h[enemy_type];
 enemy_hp=type_hp[enemy_type];
 enemy_y=38+(int)(rnd()%92);
 enemy_x=(enemy_dir>0)?2:128-enemy_w-2;
 enemy_alive=1;
 enemy_move_cd=type_period[enemy_type];
 enemy_fire_cd=130+(int)(rnd()%70)-level*6;
 if(enemy_fire_cd<55)enemy_fire_cd=55;
 prev_ex=enemy_x;prev_ey=enemy_y;
}
static void setup_game(void){
 score=0;level=1;shields=3;photons=20;
 kills=0;shots_fired=0;hits_taken=0;escapes=0;
 shield_downs=0;shield_ups=0;shield_saves=0;
 cross_x=64;cross_y=96;exposed=1;
 bolt_active=0;shot_active=0;
 substate=0;sub_timer=0;spawn_count=0;
 games++;
 rng_state=(unsigned int)(ticks+frame_no+games*7919+0xACE1);
 frame_no=0;paused=0;fire_prev=0;
 mirror_score();game_state=2;
 set_msg(13,180);
 spawn_enemy();
 hud_dirty=1;draw_scene();sfx_enc();}
static void draw_ship_big(int x,int y){
 unsigned char c=C_TXT;
 rect(x+11,y,4,26,c);
 rect(x,y+16,11,4,c);
 rect(x+15,y+16,11,4,c);
 rect(x,y+24,11,4,c);
 rect(x+15,y+24,11,4,c);
 rect(x+12,y+6,2,4,cross_col());
}
static void draw_title(void){
 clear_screen();
 draw_line(0,"STAR",C_TXT);
 draw_line(1,"WARS",C_TXT);
#ifndef SG6
#ifdef MONO
 rect(8,44,112,84,C_BG);
#else
 rect(8,44,112,84,2);
#endif
 rect(8,44,112,3,cross_col());
 rect(8,125,112,3,cross_col());
 rect(8,44,3,84,cross_col());
 rect(117,44,3,84,cross_col());
 draw_stars();
 draw_enemy_shape(16,56,1);
 draw_enemy_shape(78,52,3);
 draw_enemy_shape(30,84,0);
 draw_enemy_shape(88,88,2);
 draw_ship_big(51,96);
 {char buf[40],num[10];
  scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
  draw_small_centered(136,buf);}
 draw_small_centered(150,"M FOGO COMECA");
 draw_small_centered(162,"H AJUDA");
#else
 rect_el(4,14,56,20,4);
 rect_el(4,14,56,1,3);rect_el(4,33,56,1,3);
 rect_el(4,14,1,20,3);rect_el(59,14,1,20,3);
 rect_el(10,18,10,3,3);
 rect_el(42,17,12,4,3);
 rect_el(16,26,8,3,1);
 rect_el(28,24,6,8,1);
 draw_small_centered(37,"M FOGO COMECA");
 draw_small_centered(43,"H AJUDA");
#endif
}
static void draw_help(void){clear_screen();
 draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(10,"ARMA DE FOTONS");
 draw_small_centered(17,"EXPLODA A NAVE");
 draw_small_centered(24,"DO IMPERIO");
 draw_small_centered(31,"S ESCUDO");
 draw_small_centered(38,"ESCUDO NAO ATIRA");
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(40,"PILOTO REBELDE");
 draw_small_centered(54,"ARMA DE FOTONS");
 draw_small_centered(68,"EXPLODA AS NAVES");
 draw_small_centered(82,"DO IMPERIO 4 TIPOS");
 draw_small_centered(96,"20 CARGAS DE FOTON");
 draw_small_centered(110,"S LIGA O ESCUDO");
 draw_small_centered(124,"5 8 7 6 MIRA");
 draw_small_centered(138,"M OU FOGO ATIRA");
 draw_small_centered(152,"DIRECAO+FOGO ESCUDO");
 draw_small_centered(166,"ENTER PAUSA A ABANDONA");
#endif
}
static void draw_num_line(int row,const char*label,int v){
 char buf[40],num[10];scopy(buf,label);
 num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();
 draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);
 draw_num_line(3,"ABATES ",kills);
 draw_num_line(4,"NIVEL ",level);
 draw_num_line(5,"RECORD ",hi_score);
#ifdef SG6
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(150,"M OU FOGO VOLTA");
#endif
}
static void game_over(void){game_state=3;mirror_score();
 draw_end();sfx_doom();}
static void toggle_shield(void){
 exposed=exposed?0:1;
 if(exposed){shield_downs++;set_msg(7,90);blip(96);}
 else{shield_ups++;set_msg(8,90);blip(192);}
 hud_dirty=1;
}
static void shoot(void){
 if(substate!=0||shot_active)return;
 if(!exposed){set_msg(1,120);sfx_bad();return;}
 if(photons<=0){sfx_bad();return;}
 photons--;shots_fired++;hud_dirty=1;
 shot_active=1;
 shot_x=cross_x-1;shot_y=168;
 prev_tx2=shot_x;prev_ty2=shot_y;
 blip(64);
}
static void resolve_shot(void){
 int hit=0;
 shot_active=0;
 msg_drawn=-1;
 if(enemy_alive&&cross_x>=enemy_x-3
    &&cross_x<enemy_x+enemy_w+3
    &&cross_y>=enemy_y-3
    &&cross_y<enemy_y+enemy_h+3)
  hit=1;
 if(!hit){
  set_msg(3,120);sfx_bad();
  if(photons<=0)game_over();
  return;
 }
 enemy_hp--;
 add_score(50);
 if(enemy_hp>0){
  set_msg(10,120);sfx_ok();
  if(photons<=0)game_over();
  return;
 }
 enemy_alive=0;kills++;
 add_score(type_pts[enemy_type]);
 level=1+kills/4;
 substate=1;sub_timer=24;
 set_msg(2,150);sfx_enc();
 if((kills%8)==0&&shields<5){
  shields++;set_msg(12,150);
 }
 if((kills%4)==0){
  photons+=4;
  if(photons>24)photons=24;
  set_msg(9,150);
 }
 hud_dirty=1;
}
static void launch_bolt(void){
 bolt_active=1;
 bolt_x=enemy_x+enemy_w/2;
 bolt_y=enemy_y+enemy_h/2;
 bolt_tx=cross_x;bolt_ty=cross_y;
 bolt_dx=(bolt_tx>bolt_x)?2:(bolt_tx<bolt_x)?-2:0;
 bolt_dy=(bolt_ty>bolt_y)?2:(bolt_ty<bolt_y)?-2:0;
 if(bolt_dx==0&&bolt_dy==0)bolt_dy=2;
 prev_bx=bolt_x;prev_by=bolt_y;
 blip(160);
}
static void resolve_bolt(void){
 bolt_active=0;
 enemy_fire_cd=120+(int)(rnd()%70)-level*6;
 if(enemy_fire_cd<50)enemy_fire_cd=50;
 if(!exposed){
  shield_saves++;set_msg(5,150);sfx_ok();return;
 }
 if(iabs(cross_x-bolt_tx)<=9&&iabs(cross_y-bolt_ty)<=9){
  shields--;hits_taken++;hud_dirty=1;
  set_msg(4,150);sfx_bad();
  if(shields<=0)game_over();
 }else{
  set_msg(6,120);blip(128);
 }
}
static void step_game(int input){
 int dir,fire_now,period;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 /* mira */
 if(input&MOVE_LEFT)cross_x-=2;
 if(input&MOVE_RIGHT)cross_x+=2;
 if(input&MOVE_UP)cross_y-=2;
 if(input&MOVE_DOWN)cross_y+=2;
 if(cross_x<6)cross_x=6;
 if(cross_x>121)cross_x=121;
 if(cross_y<32)cross_y=32;
 if(cross_y>156)cross_y=156;
 dir=-1;
 if(input&MOVE_RIGHT)dir=0;
 else if(input&MOVE_LEFT)dir=1;
 else if(input&MOVE_DOWN)dir=2;
 else if(input&MOVE_UP)dir=3;
 fire_now=(input&MOVE_FIRE)?1:0;
 if(ev_char=='S')toggle_shield();
 else if(fire_now&&!fire_prev){
  if(dir>=0)toggle_shield();
  else shoot();
  if(game_state!=2)return;
 }
 fire_prev=fire_now;
 if(substate==1){
  if(--sub_timer<=0){
   substate=0;
   erase_area(enemy_x-16,enemy_y-16,
              enemy_w+32,enemy_h+32);
   if(photons<=0){game_over();return;}
   spawn_enemy();
  }
 }else if(enemy_alive){
  period=type_period[enemy_type];
  if(level>=3&&period>1)period--;
  if(--enemy_move_cd<=0){
   enemy_move_cd=period;
   enemy_x+=enemy_dir*type_dx[enemy_type];
   if(enemy_x>130||enemy_x+enemy_w<-2){
    escapes++;set_msg(11,120);blip(224);
    erase_area(prev_ex,prev_ey,enemy_w,enemy_h);
    spawn_enemy();
   }
  }
  if(enemy_alive&&exposed&&!bolt_active){
   if(--enemy_fire_cd<=0)launch_bolt();
  }
 }
 if(bolt_active){
  bolt_x+=bolt_dx;bolt_y+=bolt_dy;
  if(iabs(bolt_x-bolt_tx)<=3&&iabs(bolt_y-bolt_ty)<=3){
   erase_area(prev_bx-2,prev_by-2,5,5);
   resolve_bolt();
   if(game_state!=2)return;
  }else if(bolt_x<0||bolt_x>127||bolt_y<28||bolt_y>160){
   erase_area(prev_bx-2,prev_by-2,5,5);
   resolve_bolt();
   if(game_state!=2)return;
  }
 }
 if(shot_active){
  shot_y-=7;
  if(shot_y<=cross_y){
   erase_area(prev_tx2-1,prev_ty2-1,4,10);
   resolve_shot();
   if(game_state!=2)return;
  }
 }
 /* desenho incremental: so apaga/redesenha o sprite
  * que mudou de posicao ou de estado (na SG6 redesenhar
  * tudo a cada quadro derrubava o ritmo) */
 {
  int enemy_moved, cross_moved, ship_moved, msg_before;
  enemy_moved=(enemy_x!=prev_ex||enemy_y!=prev_ey
               ||substate!=prev_sub);
  cross_moved=(cross_x!=prev_cx||cross_y!=prev_cy
               ||enemy_moved||bolt_active||shot_active);
  ship_moved=(cross_x!=prev_shipx||exposed!=prev_exp
              ||shot_active);
  if(enemy_moved){
   erase_area(prev_ex-16,prev_ey-16,
              enemy_w+32,enemy_h+32);
   if(substate==1)draw_burst();
   else draw_enemy();
  }
  if(bolt_active){
   erase_area(prev_bx-2,prev_by-2,5,5);
   draw_bolt();
  }
  if(shot_active){
   erase_area(prev_tx2-1,prev_ty2-1,4,10);
   draw_shot();
  }
  if(cross_moved){
   erase_area(prev_cx-5,prev_cy-5,11,11);
   if(substate!=1)draw_enemy();
   draw_bolt();draw_shot();
   draw_cross();
  }
  if(ship_moved){
   erase_area(prev_shipx-16,169,32,23);
   draw_ship();
#ifdef SG6
   msg_drawn=-1;
#endif
  }
 prev_cx=cross_x;prev_cy=cross_y;
 prev_ex=enemy_x;prev_ey=enemy_y;prev_sub=substate;
 prev_shipx=cross_x;prev_exp=exposed;
 prev_bx=bolt_x;prev_by=bolt_y;
 prev_tx2=shot_x;prev_ty2=shot_y;
 msg_before=msg_drawn;
 draw_msg();
#ifdef SG6
 /* a mensagem em blocos cobre a fileira do caca */
 if(msg_drawn!=msg_before||ship_moved)draw_ship();
#endif
 }
 if(hud_dirty)draw_hud();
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
 score=0;hi_score=0;level=1;shields=3;paused=0;frame_no=0;
 games=0;hud_dirty=0;sound_timer=0;
 msg_code=0;msg_drawn=-1;msg_timer=0;rng_state=0xACE1;
 cross_x=64;cross_y=96;exposed=1;photons=20;
 kills=0;shots_fired=0;hits_taken=0;escapes=0;
 shield_downs=0;shield_ups=0;shield_saves=0;
 enemy_type=0;enemy_x=2;enemy_y=60;enemy_w=22;enemy_h=10;
 enemy_dir=1;enemy_alive=1;enemy_hp=1;spawn_count=0;
 bolt_active=0;bolt_x=0;bolt_y=0;bolt_tx=0;bolt_ty=0;
 shot_active=0;shot_x=0;shot_y=0;
 substate=0;sub_timer=0;
 fire_prev=0;enemy_move_cd=2;enemy_fire_cd=140;
 bolt_dx=0;bolt_dy=0;
 prev_cx=64;prev_cy=96;prev_ex=2;prev_ey=60;
 prev_shipx=64;prev_exp=0;prev_sub=0;
 prev_bx=0;prev_by=0;prev_tx2=0;prev_ty2=0;
 game_state=0;control_joystick_mode=0;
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
   if(ev_char=='A'){game_state=0;draw_title();}
   else    if(ev_char=='['){paused=paused?0:1;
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
