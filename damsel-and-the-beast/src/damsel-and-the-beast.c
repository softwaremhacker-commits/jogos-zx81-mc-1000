/*
 * THE DAMSEL AND THE BEAST ZX81 MC-1000 - conversao
 * ----------------------------------------------------
 * TROCA DECLARADA: o titulo pedido era Popeye, mas as
 * descricoes publicas NAO confirmam edicao ZX81 de
 * Popeye: o Popeye da DK'Tronics (Don Priestley, 1985)
 * e do ZX Spectrum 48K (depois Amstrad CPC e C64).
 * Entrou um classico ZX81 confirmado ainda nao
 * convertido neste conjunto: The Damsel and the Beast,
 * ZX81 16K, Bug-Byte, 1981, de Don Priestley. Regras
 * das descricoes publicas: palacio escuro de 35 salas
 * com portas aleatorias; achar a donzela, matar a fera
 * e so entao guia-la ate a saida antes que ela morra;
 * tochas de uso unico iluminam uma linha ate a parede;
 * clavas de uso unico derrubam parede ou matam a fera
 * a distancia; buracos custam clavas/tochas; a fera se
 * move sozinha e persegue; tres dificuldades mudam o
 * estoque inicial. Recriacao original escrita do zero
 * em C (z88dk, alvo +mc1000). Nenhuma ROM foi baixada e
 * nenhum codigo, desenho ou som do original foi
 * copiado (o som e adaptacao: o ZX81 nao tinha).
 * Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 41 do conjunto ZX 81 - MC 1000. Motor no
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
 * The Damsel and the Beast (ZX81 16K, Bug-Byte, 1981,
 * Don Priestley): palacio escuro de 35 salas (7x5) com
 * portas aleatorias. Ache a donzela, mate a fera com uma
 * clava e so entao guie a donzela ate a saida antes que
 * os movimentos acabem. Tochas iluminam uma linha ate a
 * parede; clavas derrubam parede ou matam a fera a
 * distancia; buracos custam estoque; a fera anda sozinha
 * e persegue o heroi. Recriacao original, desenhos
 * proprios. Adaptacoes: salas ligadas garantidas (sem
 * sala isolada), celulas visitadas ficam lembradas no
 * mapa, 3 vidas e pontos sao acrescimos desta versao. */
#define GW 29
#define GH 21
#define NCELL 609
int game_state;
int score, hi_score, level, lives, paused, frame_no, games;
int player_gx, player_gy, facing_dir;
int beast_gx, beast_gy, beast_alive;
int damsel_gx, damsel_gy, damsel_found, damsel_following;
int torches, clubs, moves_left, rescued, beast_kills;
int holes_hit, walls_broken, torches_used, clubs_used;
int substate, sub_timer, msg_code, beast_near;
/* grades empacotadas em bits (609 celulas em 77 bytes) */
unsigned char grid_wall[77];
unsigned char grid_seen[77];
unsigned char grid_hole[77];
static int gbit(unsigned char*a,int idx){return (a[idx>>3]>>(idx&7))&1;}
static void gset(unsigned char*a,int idx,int v){if(v)a[idx>>3]|=(unsigned char)(1<<(idx&7));else a[idx>>3]&=(unsigned char)~(1<<(idx&7));}
static int hud_dirty, sound_timer, msg_drawn, msg_timer;
static int move_cd, beast_cd, fire_prev, warn_cd;
static int prev_px, prev_py, prev_bx, prev_by, prev_dx, prev_dy;
static unsigned int rng_state;
static const int dir_dx[4] = {1,-1,0,0};
static const int dir_dy[4] = {0,0,1,-1};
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
static int cell_idx(int gx,int gy){return gy*GW+gx;}
static int inside(int gx,int gy){
 if(gx<0||gy<0||gx>=GW||gy>=GH)return 0;
 return 1;}
static int is_exit(int gx,int gy){
 if(gx==26&&gy==20)return 1;
 return 0;}
static int passable(int gx,int gy){
 if(!inside(gx,gy))return 0;
 if(gbit(grid_wall,cell_idx(gx,gy)))return 0;
 return 1;}
static int iabs(int v){if(v<0)return -v;return v;}
static int manhattan(int ax,int ay,int bx,int by){
 return iabs(ax-bx)+iabs(ay-by);}

/* desenho de celula: CG6/MONO 4x6 px em (6,28);
 * SG6 2x2 elementos em (3,6) */
static void draw_cell(int gx,int gy){
 int idx,seen,wall;
 if(!inside(gx,gy))return;
 idx=cell_idx(gx,gy);
 seen=gbit(grid_seen,idx);wall=gbit(grid_wall,idx);
#ifdef SG6
 {
  int ex=3+gx*2,ey=6+gy*2;
  if(!seen){rect_el(ex,ey,2,2,4);return;}
  if(wall){rect_el(ex,ey,2,2,2);return;}
  rect_el(ex,ey,2,2,0);
  if(is_exit(gx,gy))rect_el(ex,ey,2,2,1);
  else if(gbit(grid_hole,idx))rect_el(ex,ey,1,2,3);
  if(gx==damsel_gx&&gy==damsel_gy&&damsel_found)
   rect_el(ex,ey,2,2,1);
  if(beast_alive&&gx==beast_gx&&gy==beast_gy&&beast_near)
   rect_el(ex,ey,2,2,3);
  if(gx==player_gx&&gy==player_gy)
   rect_el(ex,ey,2,2,1);
 }
#else
 {
  int x=6+gx*4,y=28+gy*6;
  if(!seen){rect(x,y,4,6,C_BG);return;}
  if(wall){
   rect(x,y,4,6,col_b());
   rect(x,y,4,1,col_a());
   return;}
#ifdef MONO
  rect(x,y,4,6,C_BG);
#else
  rect(x,y,4,6,col_c());
#endif
  if(is_exit(gx,gy)){
   rect(x,y,4,6,col_a());
   rect(x+1,y+1,2,4,C_BG);}
  else if(gbit(grid_hole,idx)){
   rect(x,y+2,4,3,C_BG);
   rect(x+1,y+3,2,1,col_b());}
  if(gx==damsel_gx&&gy==damsel_gy&&damsel_found){
   rect(x+1,y,2,2,col_a());
   rect(x,y+2,4,4,col_b());}
  if(beast_alive&&gx==beast_gx&&gy==beast_gy&&beast_near){
   rect(x,y+1,4,4,col_b());
   rect(x+1,y+2,1,1,col_a());
   rect(x+2,y+2,1,1,col_a());}
  if(gx==player_gx&&gy==player_gy){
   rect(x+1,y,2,2,col_a());
   rect(x,y+2,4,3,col_a());
   rect(x+1,y+5,1,1,col_b());
   rect(x+2,y+5,1,1,col_b());}
 }
#endif
}
static void draw_map(void){int gx,gy;
 for(gy=0;gy<GH;gy++)
  for(gx=0;gx<GW;gx++)
   draw_cell(gx,gy);
 prev_px=player_gx;prev_py=player_gy;
 prev_bx=beast_gx;prev_by=beast_gy;
 prev_dx=damsel_gx;prev_dy=damsel_gy;}
static void draw_hud(void){char buf[40],num[10];
#ifdef SG6
 rect_el(0,0,64,6,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);
 draw_text_xy(1,0,buf,C_TXT,1);
 scopy(buf,"N");num_to_str(num,level);scat(buf,num);
 draw_text_xy(15,0,buf,C_TXT,1);
 scopy(buf,"V");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(24,0,buf,C_TXT,1);
 scopy(buf,"T");num_to_str(num,torches);scat(buf,num);
 draw_text_xy(33,0,buf,C_TXT,1);
 scopy(buf,"C");num_to_str(num,clubs);scat(buf,num);
 draw_text_xy(46,0,buf,C_TXT,1);
 if(damsel_following){
  scopy(buf,"M");num_to_str(num,moves_left);scat(buf,num);
  draw_text_xy(33,0,buf,C_TXT,1);}
#else
 rect(0,0,128,26,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);
 draw_text_xy(2,2,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);
 draw_text_xy(74,2,buf,C_TXT,1);
 scopy(buf,"VIDAS ");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(2,10,buf,C_TXT,1);
 scopy(buf,"TOCHAS ");num_to_str(num,torches);scat(buf,num);
 draw_text_xy(62,10,buf,C_TXT,1);
 scopy(buf,"CLAVAS ");num_to_str(num,clubs);scat(buf,num);
 draw_text_xy(2,18,buf,C_TXT,1);
 if(damsel_following){
  scopy(buf,"PASSOS ");num_to_str(num,moves_left);scat(buf,num);
  draw_text_xy(62,18,buf,C_TXT,1);}
 else if(beast_near&&beast_alive)
  draw_text_xy(62,18,"FERA PERTO",col_b(),1);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
 if(code==1)return "ACHE A DONZELA";
 if(code==2)return "MATE A FERA";
 if(code==3)return "DONZELA ACHADA";
 if(code==4)return "FERA MORTA";
 if(code==5)return "GUIE ATE A SAIDA";
 if(code==6)return "BURACO CUSTOU";
 if(code==7)return "PAREDE CAIU";
 if(code==8)return "SEM TOCHAS";
 if(code==9)return "SEM CLAVAS";
 if(code==10)return "A FERA PEGOU";
 if(code==11)return "SALVOU A DONZELA";
 if(code==12)return "O TEMPO ACABOU";
 if(code==13)return "SAIDA SO COM ELA";
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;
 msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,43,64,5,4);
 if(msg_code)draw_small_centered(43,msg_text(msg_code));
 else{int gx,gy;
  for(gy=18;gy<GH;gy++)
   for(gx=0;gx<GW;gx++)draw_cell(gx,gy);}
#else
 rect(0,160,128,14,C_BG);
 if(msg_code)draw_small_centered(162,msg_text(msg_code));
 rect(0,176,128,10,C_BG);
 draw_small_centered(178,"T TOCHA C CLAVA");
#endif
}
static void set_msg(int code,int frames){
 msg_code=code;msg_timer=frames;}
static void draw_scene(void){
 clear_screen();draw_hud();draw_map();
 msg_drawn=-1;draw_msg();}
static void reveal_around(int gx,int gy){int dx,dy;
 for(dy=-1;dy<=1;dy++)
  for(dx=-1;dx<=1;dx++)
   if(inside(gx+dx,gy+dy))
    gset(grid_seen,cell_idx(gx+dx,gy+dy),1);}

static void carve_door_between(int rx1,int ry1,int rx2,int ry2){
 int gx,gy;
 if(rx2==rx1+1){gx=(rx1+1)*4;gy=ry1*4+2;}
 else if(rx1==rx2+1){gx=(rx2+1)*4;gy=ry1*4+2;}
 else if(ry2==ry1+1){gx=rx1*4+2;gy=(ry1+1)*4;}
 else{gx=rx1*4+2;gy=(ry2+1)*4;}
 gset(grid_wall,cell_idx(gx,gy),0);}
static void gen_palace(void){
 int gx,gy,rx,ry,i,visited[35],stack[35],sp,cur,nb[4],nn;
 for(gy=0;gy<GH;gy++)
  for(gx=0;gx<GW;gx++){
   int idx=cell_idx(gx,gy);
   gset(grid_seen,idx,0);gset(grid_hole,idx,0);
   gset(grid_wall,idx,((gx%4)==0||(gy%4)==0)?1:0);}
 /* arvore geradora aleatoria: toda sala alcancavel */
 for(i=0;i<35;i++)visited[i]=0;
 sp=0;stack[sp++]=0;visited[0]=1;
 while(sp>0){
  cur=stack[sp-1];rx=cur%7;ry=cur/7;nn=0;
  if(rx>0&&!visited[cur-1])nb[nn++]=cur-1;
  if(rx<6&&!visited[cur+1])nb[nn++]=cur+1;
  if(ry>0&&!visited[cur-7])nb[nn++]=cur-7;
  if(ry<4&&!visited[cur+7])nb[nn++]=cur+7;
  if(nn==0){sp--;continue;}
  i=nb[rnd()%nn];
  carve_door_between(rx,ry,i%7,i/7);
  visited[i]=1;stack[sp++]=i;}
 /* portas extras aleatorias */
 for(ry=0;ry<5;ry++)
  for(rx=0;rx<6;rx++)
   if((rnd()%100)<30)carve_door_between(rx,ry,rx+1,ry);
 for(ry=0;ry<4;ry++)
  for(rx=0;rx<7;rx++)
   if((rnd()%100)<30)carve_door_between(rx,ry,rx,ry+1);
 gset(grid_wall,cell_idx(26,20),0);      /* saida */
}
static void setup_level(void){
 int i,tries,gx,gy;
 gen_palace();
 player_gx=2;player_gy=18;facing_dir=0;
 damsel_gx=26;damsel_gy=2;
 beast_gx=14;beast_gy=10;
 for(tries=0;tries<200;tries++){
  gx=(rnd()%7)*4+2;gy=(rnd()%5)*4+2;
  if(manhattan(gx,gy,player_gx,player_gy)>=20){
   damsel_gx=gx;damsel_gy=gy;break;}}
 for(tries=0;tries<200;tries++){
  gx=(rnd()%7)*4+2;gy=(rnd()%5)*4+2;
  if(manhattan(gx,gy,player_gx,player_gy)>=16
     &&manhattan(gx,gy,damsel_gx,damsel_gy)>=12){
   beast_gx=gx;beast_gy=gy;break;}}
 for(i=0;i<6+level&&i<12;i++){
  for(tries=0;tries<60;tries++){
   gx=1+rnd()%(GW-2);gy=1+rnd()%(GH-2);
   if(gbit(grid_wall,cell_idx(gx,gy)))continue;
   if(manhattan(gx,gy,player_gx,player_gy)<4)continue;
   if(gx==damsel_gx&&gy==damsel_gy)continue;
   if(gx==beast_gx&&gy==beast_gy)continue;
   gset(grid_hole,cell_idx(gx,gy),1);break;}}
 beast_alive=1;damsel_found=0;damsel_following=0;
 torches=15-level;if(torches<7)torches=7;
 clubs=10-level;if(clubs<5)clubs=5;
 moves_left=0;substate=0;sub_timer=0;
 move_cd=0;beast_cd=30;fire_prev=0;warn_cd=0;
 beast_near=0;msg_code=1;msg_timer=150;
 reveal_around(player_gx,player_gy);
 hud_dirty=1;draw_scene();}
static void setup_game(void){
 score=0;level=1;lives=3;rescued=0;beast_kills=0;
 holes_hit=0;walls_broken=0;torches_used=0;clubs_used=0;
 games++;
 rng_state=(unsigned int)(ticks+frame_no+games*7919+0xACE1);
 frame_no=0;paused=0;
 mirror_score();game_state=2;
 setup_level();sfx_enc();}
static void draw_hero_big(int x,int y){
 rect(x+4,y,6,6,col_a());
 rect(x+2,y+6,10,10,col_b());
 rect(x,y+7,3,9,col_a());
 rect(x+11,y+7,3,9,col_a());
 rect(x+3,y+16,3,7,col_b());
 rect(x+8,y+16,3,7,col_b());}
static void draw_beast_big(int x,int y){
 rect(x+2,y+4,16,12,col_b());
 rect(x,y,4,6,col_b());
 rect(x+16,y,4,6,col_b());
 rect(x+5,y+8,3,3,col_a());
 rect(x+12,y+8,3,3,col_a());
 rect(x+6,y+13,8,2,col_a());}
static void draw_damsel_big(int x,int y){
 rect(x+4,y,6,6,col_a());
 rect(x+2,y+6,10,12,col_b());
 rect(x+1,y+18,12,5,col_a());}
static void draw_title(void){
 clear_screen();
 draw_line(0,"THE DAMSEL",C_TXT);
 draw_line(1,"AND THE BEAST",C_TXT);
#ifndef SG6
#ifdef MONO
 rect(8,44,112,84,C_BG);
#else
 rect(8,44,112,84,col_c());
#endif
 rect(8,44,112,3,col_b());
 rect(8,125,112,3,col_b());
 rect(8,44,3,84,col_b());
 rect(117,44,3,84,col_b());
 rect(44,44,3,50,col_b());
 rect(80,78,3,50,col_b());
 draw_hero_big(18,86);
 draw_damsel_big(92,52);
 draw_beast_big(54,96);
 {char buf[40],num[10];
  scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
  draw_small_centered(136,buf);}
 draw_small_centered(150,"M FOGO COMECA");
 draw_small_centered(162,"H AJUDA");
#else
 rect_el(4,14,56,20,0);
 rect_el(4,14,56,1,3);rect_el(4,33,56,1,3);
 rect_el(4,14,1,20,3);rect_el(59,14,1,20,3);
 rect_el(10,24,4,8,1);
 rect_el(48,17,4,8,1);
 rect_el(28,26,8,6,3);
 draw_small_centered(37,"M FOGO COMECA");
#endif
}
static void draw_help(void){clear_screen();
 draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(10,"PALACIO ESCURO");
 draw_small_centered(17,"ACHE A DONZELA");
 draw_small_centered(24,"MATE A FERA");
 draw_small_centered(31,"GUIE ATE A SAIDA");
 draw_small_centered(38,"T TOCHA C CLAVA");
 draw_small_centered(43,"M FOGO VOLTA");
#else
 draw_small_centered(36,"PALACIO ESCURO DE 35 SALAS");
 draw_small_centered(48,"ACHE A DONZELA E MATE A FERA");
 draw_small_centered(60,"COM UMA CLAVA A DISTANCIA");
 draw_small_centered(72,"SO ENTAO GUIE ELA ATE A SAIDA");
 draw_small_centered(84,"ANTES QUE OS PASSOS ACABEM");
 draw_small_centered(96,"TOCHA ILUMINA UMA LINHA");
 draw_small_centered(108,"CLAVA DERRUBA PAREDE");
 draw_small_centered(120,"BURACO CUSTA ESTOQUE");
 draw_small_centered(132,"5 8 7 6 MOVE  T TOCHA");
 draw_small_centered(144,"C CLAVA  ENTER PAUSA");
 draw_small_centered(162,"M OU FOGO VOLTA");
#endif
}
static void draw_num_line(int row,const char*label,int v){
 char buf[40],num[10];scopy(buf,label);
 num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();
 draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);
 draw_num_line(3,"NIVEL ",level);
 draw_num_line(4,"SALVAS ",rescued);
 draw_num_line(5,"RECORD ",hi_score);
#ifdef SG6
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(150,"M OU FOGO VOLTA");
#endif
}
static void game_over(void){game_state=3;mirror_score();
 draw_end();sfx_doom();}
static void die(int code){
 set_msg(code,120);substate=1;sub_timer=60;sfx_doom();}
static void respawn(void){
 lives--;hud_dirty=1;
 if(lives<=0){game_over();return;}
 setup_level();}
static void rescue(void){
 rescued++;add_score(1000+moves_left*10);
 set_msg(11,150);sfx_fanfare();
 level++;hud_dirty=1;setup_level();}
static void use_torch(int dir){
 int gx=player_gx,gy=player_gy;
 if(torches<=0){set_msg(8,90);sfx_bad();return;}
 torches--;torches_used++;hud_dirty=1;
 for(;;){
  gx+=dir_dx[dir];gy+=dir_dy[dir];
  if(!inside(gx,gy))break;
  gset(grid_seen,cell_idx(gx,gy),1);
  draw_cell(gx,gy);
  if(gbit(grid_wall,cell_idx(gx,gy)))break;}
 if(beast_alive&&manhattan(player_gx,player_gy,
                           beast_gx,beast_gy)<=6)
  gset(grid_seen,cell_idx(beast_gx,beast_gy),1);
 blip(96);set_msg(0,1);}
static void use_club(int dir){
 int gx=player_gx,gy=player_gy;
 if(clubs<=0){set_msg(9,90);sfx_bad();return;}
 clubs--;clubs_used++;hud_dirty=1;
 for(;;){
  gx+=dir_dx[dir];gy+=dir_dy[dir];
  if(!inside(gx,gy))break;
  gset(grid_seen,cell_idx(gx,gy),1);
  if(beast_alive&&gx==beast_gx&&gy==beast_gy){
   beast_alive=0;beast_kills++;
   add_score(500);set_msg(4,150);sfx_enc();
   draw_cell(gx,gy);return;}
  if(gbit(grid_wall,cell_idx(gx,gy))){
   if(gx>0&&gy>0&&gx<GW-1&&gy<GH-1){
    gset(grid_wall,cell_idx(gx,gy),0);
    walls_broken++;add_score(50);
    set_msg(7,120);sfx_ok();}
   else{set_msg(0,1);blip(192);}
   draw_cell(gx,gy);return;}
  draw_cell(gx,gy);}
 blip(128);}
static void beast_step(void){
 int dir,best,bestd,gx,gy,d,order[4],i,j,tmp;
 if(!beast_alive)return;
 for(i=0;i<4;i++)order[i]=i;
 for(i=0;i<4;i++){
  j=rnd()%4;tmp=order[i];order[i]=order[j];order[j]=tmp;}
 best=-1;bestd=999;
 for(i=0;i<4;i++){
  dir=order[i];
  gx=beast_gx+dir_dx[dir];gy=beast_gy+dir_dy[dir];
  if(!passable(gx,gy))continue;
  if(is_exit(gx,gy))continue;
  d=manhattan(gx,gy,player_gx,player_gy);
  if(manhattan(beast_gx,beast_gy,player_gx,player_gy)>10)
   d=(int)(rnd()%20);
  if(d<bestd){bestd=d;best=dir;}}
 if(best>=0){
  beast_gx+=dir_dx[best];
  beast_gy+=dir_dy[best];}}
static void hero_step(int dir){
 int gx,gy,oldx,oldy;
 facing_dir=dir;
 gx=player_gx+dir_dx[dir];gy=player_gy+dir_dy[dir];
 if(!passable(gx,gy)){blip(224);return;}
 if(is_exit(gx,gy)&&!damsel_following){
  set_msg(13,90);sfx_bad();return;}
 oldx=player_gx;oldy=player_gy;
 player_gx=gx;player_gy=gy;
 reveal_around(gx,gy);
 if(damsel_following){
  damsel_gx=oldx;damsel_gy=oldy;
  moves_left--;hud_dirty=1;
  if(is_exit(gx,gy)){rescue();return;}
  if(moves_left<=0){die(12);return;}}
 if(gbit(grid_hole,cell_idx(gx,gy))){
  gset(grid_hole,cell_idx(gx,gy),0);holes_hit++;
  if(clubs>0)clubs--;
  if(torches>0)torches--;
  hud_dirty=1;set_msg(6,120);sfx_bad();}
 if(gx==damsel_gx&&gy==damsel_gy&&!damsel_following){
  if(!damsel_found){
   damsel_found=1;add_score(200);sfx_enc();}
  if(beast_alive)set_msg(2,150);
  else{
   damsel_following=1;
   moves_left=280-level*15;
   if(moves_left<170)moves_left=170;
   hud_dirty=1;set_msg(5,150);sfx_enc();}}
 if(beast_alive&&gx==beast_gx&&gy==beast_gy)
  die(10);}
static void step_game(int input){
 int dir,fire_now,isnear;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 if(substate==1){
  if(--sub_timer<=0)respawn();
  draw_msg();if(hud_dirty)draw_hud();
  return;}
 if(move_cd>0)move_cd--;
 if(warn_cd>0)warn_cd--;
 dir=-1;
 if(input&MOVE_RIGHT)dir=0;
 else if(input&MOVE_LEFT)dir=1;
 else if(input&MOVE_DOWN)dir=2;
 else if(input&MOVE_UP)dir=3;
 fire_now=(input&MOVE_FIRE)?1:0;
 if(ev_char=='T')use_torch(facing_dir);
 else if(ev_char=='C')use_club(facing_dir);
 else if(fire_now&&!fire_prev){
  if(dir>=0)use_torch(dir);
  else use_club(facing_dir);}
 fire_prev=fire_now;
 if(dir>=0&&move_cd==0&&substate==0){
  hero_step(dir);
  move_cd=4;
  if(game_state!=2)return;
  if(substate!=0){draw_map();draw_msg();
   if(hud_dirty)draw_hud();return;}}
 if(beast_alive){
  if(--beast_cd<=0){
   beast_step();
   beast_cd=26-level*2;
   if(beast_cd<12)beast_cd=12;
   if(beast_gx==player_gx&&beast_gy==player_gy){
    die(10);draw_map();draw_msg();return;}}}
 isnear=0;
 if(beast_alive&&manhattan(player_gx,player_gy,
                           beast_gx,beast_gy)<=3)
  isnear=1;
 if(isnear&&!beast_near)hud_dirty=1;
 if(!isnear&&beast_near)hud_dirty=1;
 beast_near=isnear;
 if(beast_near&&warn_cd==0){blip(64);warn_cd=20;}
 /* desenho incremental: so celulas que mudaram */
 if(prev_px!=player_gx||prev_py!=player_gy){
  int dx,dy;
  for(dy=-1;dy<=1;dy++)
   for(dx=-1;dx<=1;dx++)
    draw_cell(player_gx+dx,player_gy+dy);
  draw_cell(prev_px,prev_py);}
 if(prev_bx!=beast_gx||prev_by!=beast_gy){
  draw_cell(prev_bx,prev_by);
  draw_cell(beast_gx,beast_gy);}
 if(prev_dx!=damsel_gx||prev_dy!=damsel_gy){
  draw_cell(prev_dx,prev_dy);
  draw_cell(damsel_gx,damsel_gy);}
 if((frame_no%12)==0&&beast_alive)
  draw_cell(beast_gx,beast_gy);
 prev_px=player_gx;prev_py=player_gy;
 prev_bx=beast_gx;prev_by=beast_gy;
 prev_dx=damsel_gx;prev_dy=damsel_gy;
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
 player_gx=2;player_gy=18;facing_dir=0;
 beast_gx=14;beast_gy=10;beast_alive=1;
 damsel_gx=26;damsel_gy=2;
 damsel_found=0;damsel_following=0;
 torches=14;clubs=9;moves_left=0;
 rescued=0;beast_kills=0;holes_hit=0;walls_broken=0;
 torches_used=0;clubs_used=0;substate=0;sub_timer=0;
 beast_near=0;move_cd=0;beast_cd=30;fire_prev=0;warn_cd=0;
 prev_px=2;prev_py=18;prev_bx=14;prev_by=10;
 prev_dx=26;prev_dy=2;
 for(i=0;i<77;i++){
  grid_wall[i]=0;grid_seen[i]=0;grid_hole[i]=0;}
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
