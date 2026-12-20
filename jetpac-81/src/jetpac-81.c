/*
 * JETPAC 81 ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ----------------------------------------------------
 * TROCA DECLARADA: o titulo pedido para esta vaga era
 * Columns, mas as buscas em descricoes publicas nao
 * confirmaram edicao ZX81 de Columns (as edicoes
 * catalogadas sao do ZX Spectrum, de 1991 em diante);
 * no lugar entrou um classico confirmado do ZX81 ainda
 * nao convertido no conjunto: JetPac'81.
 * Edicao ZX81 confirmada em descricoes publicas: os
 * catalogos registram JetPac'81, 1983, ZX81 16K, a
 * edicao Chroma de Paul Farrow, 2017, ZX81 16K, e
 * JetPac, Bukster Games, 2018, ZX81 16K - a versao ZX81
 * do classico Jetpac (Ultimate, 1983, Spectrum/VIC-20/
 * BBC): tela unica com plataformas e rolagem circular,
 * astronauta com mochila a jato atirando nos aliens,
 * recolhendo as pecas do foguete que caem do ceu para
 * monta-lo, depois os tanques de combustivel, entrando
 * e decolando para o planeta seguinte; a cada quatro
 * niveis um foguete novo (com vida extra) e aliens que
 * mudam e aceleram. Recriacao original, escrita do zero
 * em C (z88dk, alvo +mc1000). Nenhuma ROM foi baixada e
 * nenhum codigo, desenho ou som do original foi copiado
 * (o som e adaptacao: o ZX81 nao tinha). Adaptacoes no
 * README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 39 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so astronauta, aliens,
 * item e laser sao apagados e redesenhados), quem
 * comeca escolhe teclado/joystick (Q e o baixo do
 * joystick 1). Tres versoes do mesmo fonte: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO, 256x192,
 * preto sobre branco, $80=$9E) e blocos SG6 (-DSG6,
 * 64x48 elementos, $80=$60, letras de bloco; A/S global,
 * sem misturar texto com blocos; EMU1000 nao renderiza
 * SG6). Limite duro 16 KB: BSS abaixo de $4000. Sem soma
 * de comparacoes booleanas (sccz80 miscompila).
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
 * JetPac'81 (ZX81 16K): catalogos publicos registram
 * JetPac'81, 1983, ZX81 16K, e a edicao Chroma de Paul
 * Farrow, 2017, alem de JetPac (Bukster Games, 2018)
 * para ZX81 16K: e a versao ZX81 do classico Jetpac
 * (Ultimate, 1983). Regras publicas do classico: tela
 * unica com plataformas e rolagem horizontal circular;
 * o astronauta voa com a mochila a jato, atira nos
 * aliens, recolhe as pecas do foguete que caem do ceu e
 * as monta, depois recolhe os tanques de combustivel,
 * entra no foguete e decola para o planeta seguinte;
 * a cada quatro niveis um foguete novo precisa ser
 * montado (com vida extra) e os aliens mudam e aceleram.
 * Recriacao original com desenhos proprios. */
#define GROUND_Y 172
#define PLAT_N 3
static const int plat_x[3] = {6, 86, 46};
static const int plat_y[3] = {132, 132, 88};
static const int plat_w[3] = {36, 36, 36};
#define ROCKET_X 104
int game_state;         /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, level, lives, paused, frame_no, games;
int player_x, player_y, player_vx, player_vy, grounded, facing;
int carrying;           /* -1 nada, 0 peca, 1 combustivel */
int rocket_parts, fuel, parts_needed, fuel_needed;
int substate;           /* 0 jogo 1 explosao 2 decolagem */
int sub_timer, kills, delivered, thrusting;
int item_active, item_kind, item_x, item_y, item_falling;
int alien_x[4], alien_y[4], alien_vx[4], alien_alive[4];
int aliens_alive, laser_timer, laser_dir, laser_y, laser_x;
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int fire_cd, spawn_timer, item_timer, invuln_timer;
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
static int rocket_top(void){
 return GROUND_Y-10-rocket_parts*9-(fuel>=fuel_needed?8:0);}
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
#elif defined(SG6)
 return 3;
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
static void draw_platforms(void){int i;
 for(i=0;i<PLAT_N;i++){
  rect(plat_x[i],plat_y[i],plat_w[i],3,col_c());
  rect(plat_x[i],plat_y[i]+3,plat_w[i],1,col_b());}
 rect(0,GROUND_Y,128,192-GROUND_Y,col_c());
 rect(0,GROUND_Y,128,2,col_a());
}
static void draw_stars(void){
 rect(12,22,2,2,col_a());rect(40,14,2,2,col_a());
 rect(70,26,2,2,col_a());rect(112,16,2,2,col_a());
 rect(24,58,2,2,col_a());rect(118,64,2,2,col_a());
}
static void draw_rocket_at(int rx,int base_y){int i,top;
 top=base_y-10-rocket_parts*9;
 rect(rx,base_y-10,12,10,col_a());
 rect(rx+2,base_y-8,8,5,col_b());
 rect(rx-2,base_y-4,4,4,col_b());
 rect(rx+10,base_y-4,4,4,col_b());
 for(i=0;i<rocket_parts;i++){
  int y=base_y-19-i*9;
  rect(rx+1,y,10,9,col_a());
  rect(rx+4,y+2,4,4,col_b());}
 if(fuel>=fuel_needed){
  rect(rx+2,top-8,8,8,col_b());
  rect(rx+4,top-13,4,5,col_a());}
 else if(rocket_parts>=parts_needed&&parts_needed>0){
  rect(rx+2,top-6,8,6,col_c());}
 /* medidor de combustivel ao lado */
 for(i=0;i<fuel_needed;i++)
  rect(rx+15,base_y-6-i*7,4,5,i<fuel?col_b():col_c());
}
static void draw_player_at(int x,int y){int fx;
 rect(x+2,y,5,4,col_a());            /* capacete */
 rect(x+3,y+1,3,2,C_BG==1?0:2);      /* visor */
 rect(x+1,y+4,7,5,col_b());          /* corpo */
 rect(x+(facing>0?0:7),y+4,2,6,col_c()); /* mochila */
 rect(x+1,y+9,3,3,col_a());
 rect(x+5,y+9,3,3,col_a());
 if(thrusting){
  fx=x+(facing>0?0:6);
  rect(fx,y+10,3,4,col_b());
  rect(fx+1,y+14,1,3,col_a());}
}
static void draw_alien_at(int x,int y){
 rect(x+1,y,6,2,col_b());
 rect(x,y+2,8,4,col_b());
 rect(x+1,y+6,6,1,col_b());
#ifndef SG6
 rect(x+2,y+2,1,1,C_EYE);
 rect(x+5,y+2,1,1,C_EYE);
#endif
}
static void draw_item_at(int x,int y,int kind){
 if(kind==0){                        /* peca do foguete */
  rect(x+1,y,6,8,col_a());
  rect(x+3,y+2,2,3,col_b());
 }else if(kind==1){                  /* tanque */
  rect(x+2,y,4,2,col_b());
  rect(x+1,y+2,6,6,col_b());
  rect(x+3,y+4,2,2,col_a());
 }else{                              /* bonus */
  rect(x+3,y,2,2,col_a());
  rect(x+1,y+2,6,3,col_a());
  rect(x+3,y+5,2,3,col_b());}
}
static void erase_sprite(int x,int y,int w,int h){
 rect(x-1,y-1,w+2,h+6,C_BG);}
static int prev_px,prev_py,prev_ax[4],prev_ay[4];
static int prev_ix,prev_iy,prev_item,prev_carry;
static void draw_hud(void){char buf[40],num[10];
#ifdef SG6
 rect_el(0,0,64,6,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);
 draw_text_xy(1,0,buf,C_TXT,1);
 scopy(buf,"N");num_to_str(num,level);scat(buf,num);
 draw_text_xy(25,0,buf,C_TXT,1);
 scopy(buf,"V");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(37,0,buf,C_TXT,1);
 scopy(buf,"F");num_to_str(num,fuel);scat(buf,num);
 scat(buf,"/");num_to_str(num,fuel_needed);scat(buf,num);
 draw_text_xy(47,0,buf,C_TXT,1);
#else
 rect(0,0,128,20,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);
 draw_text_xy(2,2,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);
 draw_text_xy(74,2,buf,C_TXT,1);
 scopy(buf,"VIDAS ");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(2,11,buf,C_TXT,1);
 if(rocket_parts<parts_needed){
  scopy(buf,"PECAS ");num_to_str(num,rocket_parts);scat(buf,num);
  scat(buf,"/");num_to_str(num,parts_needed);scat(buf,num);
 }else if(fuel<fuel_needed){
  scopy(buf,"COMB ");num_to_str(num,fuel);scat(buf,num);
  scat(buf,"/");num_to_str(num,fuel_needed);scat(buf,num);
 }else scopy(buf,"DECOLE!");
 draw_text_xy(58,11,buf,C_TXT,1);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
 if(code==1)return "PECA MONTADA";
 if(code==2)return "COMBUSTIVEL OK";
 if(code==3)return "FOGUETE PRONTO";
 if(code==4)return "DECOLAGEM";
 if(code==5)return "BONUS";
 if(code==6)return "NOVO PLANETA";
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;
 msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,42,64,5,4);
 if(msg_code)draw_small_centered(42,msg_text(msg_code));
#else
 rect(0,178,128,10,C_BG);
 if(msg_code)draw_small_centered(180,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){
 msg_code=code;msg_timer=frames;}
static void draw_scene(void){clear_screen();draw_hud();
 draw_platforms();draw_stars();
 draw_rocket_at(ROCKET_X,GROUND_Y);
 msg_drawn=-1;draw_msg();
 prev_px=player_x;prev_py=player_y;
 prev_item=0;prev_carry=-1;
 {int i;for(i=0;i<4;i++){prev_ax[i]=alien_x[i];
  prev_ay[i]=alien_y[i];}}
}
static void spawn_alien(int i){int side,sp;
 side=(int)(rnd()%2);
 alien_x[i]=side?120:0;
 alien_y[i]=24+(int)(rnd()%120);
 sp=1+(level>4?1:0);
 alien_vx[i]=side?-sp:sp;
 alien_alive[i]=1;}
static void count_aliens(void){int i,n=0;
 for(i=0;i<4;i++)if(alien_alive[i])n++;
 aliens_alive=n;}
static int aliens_wanted(void){int n=2+level/2;
 if(n>4)n=4;return n;}
static void spawn_item(void){
 if(rocket_parts<parts_needed)item_kind=0;
 else if(fuel<fuel_needed)item_kind=1;
 else if((rnd()%3)==0)item_kind=2;
 else{item_active=0;item_timer=240;return;}
 item_x=8+(int)(rnd()%88);
 if(item_x>ROCKET_X-14&&item_x<ROCKET_X+14)item_x=40;
 item_y=20;item_falling=1;item_active=1;}
static void setup_level(void){int i;
 parts_needed=((level-1)%4==0)?3:0;
 rocket_parts=parts_needed?0:3;
 fuel=0;fuel_needed=6;
 carrying=-1;item_active=0;item_timer=60;
 player_x=20;player_y=GROUND_Y-12;
 player_vx=0;player_vy=0;grounded=1;facing=1;
 substate=0;sub_timer=0;invuln_timer=60;fire_cd=0;
 laser_timer=0;thrusting=0;spawn_timer=30;
 for(i=0;i<4;i++)alien_alive[i]=0;
 count_aliens();
 draw_scene();}
static void setup_game(void){
 score=0;level=1;lives=3;kills=0;delivered=0;games++;
 rng_state=(unsigned int)(ticks+frame_no+games*7919+0xACE1);
 frame_no=0;paused=0;msg_code=0;msg_timer=0;
 mirror_score();game_state=2;
 setup_level();sfx_enc();}
static void draw_title(void){int i;
 level=1;parts_needed=3;rocket_parts=2;fuel=3;fuel_needed=6;
 facing=1;thrusting=1;
 clear_screen();
 draw_line(0,"JETPAC 81",C_TXT);
 draw_platforms();draw_stars();
 draw_rocket_at(ROCKET_X,GROUND_Y);
 draw_player_at(52,64);
 draw_alien_at(20,44);draw_alien_at(88,40);
 draw_item_at(64,100,1);
 for(i=0;i<4;i++)alien_alive[i]=0;
#ifdef SG6
 draw_small_centered(7,"MONTE DECOLE");
 draw_text_xy(1,38,"M FOGO",C_TXT,1);
#else
 draw_text_xy(2,146,"MONTE E DECOLE",C_TXT,1);
 draw_text_xy(2,158,"M FOGO COMECA",C_TXT,1);
 draw_text_xy(2,166,"H AJUDA",C_TXT,1);
 {char buf[40],num[10];
  scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
  draw_text_xy(2,24,buf,C_TXT,1);}
#endif
}
static void draw_help(void){clear_screen();
 draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(10,"VOE COM O JATO");
 draw_small_centered(17,"PEGUE AS PECAS");
 draw_small_centered(24,"DEPOIS O COMB");
 draw_small_centered(31,"ATIRE NOS ALIENS");
 draw_small_centered(38,"ENTRE E DECOLE");
 draw_small_centered(43,"M FOGO VOLTA");
#else
 draw_small_centered(36,"VOE COM A MOCHILA A JATO");
 draw_small_centered(50,"RECOLHA AS PECAS DO FOGUETE");
 draw_small_centered(62,"E LEVE ATE ELE PARA MONTAR");
 draw_small_centered(74,"DEPOIS RECOLHA 6 TANQUES");
 draw_small_centered(86,"DE COMBUSTIVEL E DECOLE");
 draw_small_centered(98,"ATIRE NOS ALIENS QUE VEM");
 draw_small_centered(110,"5 8 MOVE  7 JATO  6 DESCE");
 draw_small_centered(122,"M OU FOGO ATIRA");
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
 draw_num_line(4,"ALIENS ",kills);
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
 substate=1;sub_timer=45;thrusting=0;
 if(carrying>=0){carrying=-1;item_active=0;item_timer=90;}
 sfx_doom();}
static void respawn(void){int i;
 lives--;hud_dirty=1;
 if(lives<=0){game_over();return;}
 player_x=20;player_y=GROUND_Y-12;
 player_vx=0;player_vy=0;grounded=1;facing=1;
 invuln_timer=90;substate=0;
 for(i=0;i<4;i++)alien_alive[i]=0;
 count_aliens();spawn_timer=60;
 draw_scene();}
static void start_takeoff(void){
 substate=2;sub_timer=80;set_msg(4,90);
 add_score(250);sfx_fanfare();}
static void next_level(void){
 level++;
 if((level-1)%4==0&&lives<6){lives++;}
 set_msg(6,120);hud_dirty=1;
 setup_level();}
static void deliver(void){int kind;
 kind=carrying;carrying=-1;delivered++;
 item_active=0;item_timer=50;
 if(kind==0){
  rocket_parts++;add_score(100);
  set_msg(1,90);sfx_ok();
 }else{
  fuel++;add_score(50);
  if(fuel>=fuel_needed){set_msg(3,150);sfx_fanfare();}
  else{set_msg(2,60);sfx_ok();}}
 hud_dirty=1;
 draw_rocket_at(ROCKET_X,GROUND_Y);}
static void fire_laser(void){int i,hit;
 laser_dir=facing;laser_y=player_y+5;
 laser_x=facing>0?player_x+9:player_x-1;
 laser_timer=3;fire_cd=7;hit=0;
 for(i=0;i<4;i++){
  if(!alien_alive[i])continue;
  if(alien_y[i]+7<laser_y)continue;
  if(alien_y[i]>laser_y+1)continue;
  if(facing>0&&alien_x[i]<player_x)continue;
  if(facing<0&&alien_x[i]>player_x)continue;
  alien_alive[i]=0;kills++;hit=1;
  erase_sprite(alien_x[i],alien_y[i],8,7);
  add_score(25+level*5);}
 if(hit){count_aliens();blip(64);}
 else blip(320);}
static void step_game(int input){int i,feet,landed;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 if(fire_cd>0)fire_cd--;
 if(invuln_timer>0)invuln_timer--;
 if(substate==1){
  if(--sub_timer<=0)respawn();
  draw_msg();if(hud_dirty)draw_hud();
  return;}
 if(substate==2){
  /* foguete sobe com o astronauta dentro */
  erase_sprite(ROCKET_X-2,GROUND_Y-60,16,62);
  draw_platforms();
  {int rise=(80-sub_timer)*2;
   if(rise>150)rise=150;
   draw_rocket_at(ROCKET_X,GROUND_Y-rise);
   if(rise<140)rect(ROCKET_X+3,GROUND_Y-rise+2,6,8,col_b());}
  if(--sub_timer<=0)next_level();
  draw_msg();if(hud_dirty)draw_hud();
  return;}
 /* --- astronauta --- */
 thrusting=(input&MOVE_UP)?1:0;
 if(input&MOVE_LEFT){player_vx=-2;facing=-1;}
 else if(input&MOVE_RIGHT){player_vx=2;facing=1;}
 else if(grounded)player_vx=0;
 if(thrusting){player_vy-=2;if(player_vy<-4)player_vy=-4;
  grounded=0;if((frame_no%4)==0)blip(200);}
 else{
  player_vy+=1;
  if(input&MOVE_DOWN)player_vy+=2;
  if(player_vy>4)player_vy=4;}
 player_x+=player_vx;
 if(player_x<-8)player_x=127;
 if(player_x>127)player_x=-7;
 feet=player_y+12;
 player_y+=player_vy;
 landed=0;
 if(player_vy>=0){
  for(i=0;i<PLAT_N;i++){
   if(player_x+7<plat_x[i])continue;
   if(player_x+1>plat_x[i]+plat_w[i])continue;
   if(feet<=plat_y[i]&&player_y+12>=plat_y[i]){
    player_y=plat_y[i]-12;landed=1;}}
  if(player_y+12>=GROUND_Y){player_y=GROUND_Y-12;landed=1;}}
 if(landed){player_vy=0;grounded=1;}
 else if(player_y<22){player_y=22;player_vy=0;grounded=0;}
 else grounded=0;
 if((input&MOVE_FIRE)&&fire_cd==0)fire_laser();
 /* --- item que cai --- */
 if(!item_active&&carrying<0){
  if(--item_timer<=0)spawn_item();}
 if(item_active&&item_falling){
  int fy=item_y+8;
  item_y+=2;landed=0;
  for(i=0;i<PLAT_N;i++){
   if(item_x+7<plat_x[i])continue;
   if(item_x>plat_x[i]+plat_w[i])continue;
   if(fy<=plat_y[i]&&item_y+8>=plat_y[i]){
    item_y=plat_y[i]-8;landed=1;}}
  if(item_y+8>=GROUND_Y){item_y=GROUND_Y-8;landed=1;}
  if(landed)item_falling=0;}
 if(item_active&&overlap(player_x,player_y,9,12,
                          item_x,item_y,8,8)){
  if(item_kind==2){
   add_score(150);set_msg(5,90);sfx_enc();
   item_active=0;item_timer=200;
  }else if(carrying<0){
   carrying=item_kind;item_active=0;blip(96);}}
 if(carrying>=0&&overlap(player_x,player_y,9,12,
                         ROCKET_X-4,rocket_top(),20,
                         GROUND_Y-rocket_top()))
  deliver();
 /* entrar no foguete pronto, no chao junto dele */
 if(fuel>=fuel_needed&&grounded&&carrying<0
    &&overlap(player_x,player_y,9,12,
              ROCKET_X-4,GROUND_Y-16,20,16)){
  start_takeoff();
  draw_msg();if(hud_dirty)draw_hud();
  return;}
 /* --- aliens --- */
 count_aliens();
 if(aliens_alive<aliens_wanted()){
  if(--spawn_timer<=0){
   for(i=0;i<4;i++)if(!alien_alive[i]){spawn_alien(i);break;}
   spawn_timer=90;count_aliens();}}
 for(i=0;i<4;i++){
  if(!alien_alive[i])continue;
  alien_x[i]+=alien_vx[i];
  if(alien_x[i]<-8)alien_x[i]=127;
  if(alien_x[i]>127)alien_x[i]=-7;
  if(((frame_no/10)+i)%2==0){
   if(alien_y[i]<150)alien_y[i]++;}
  else if(alien_y[i]>24)alien_y[i]--;
  if(invuln_timer==0&&overlap(player_x,player_y,9,12,
                              alien_x[i],alien_y[i],8,7)){
   die();break;}}
 if(substate!=0){draw_msg();if(hud_dirty)draw_hud();return;}
 /* --- desenho incremental --- */
 erase_sprite(prev_px,prev_py-9,9,21);
 for(i=0;i<4;i++)
  if(alien_alive[i]||prev_ax[i]!=alien_x[i]
     ||prev_ay[i]!=alien_y[i])
   erase_sprite(prev_ax[i],prev_ay[i],8,7);
 if(prev_item)erase_sprite(prev_ix,prev_iy,8,8);
 if(laser_timer>0){
  int lx=laser_dir>0?laser_x:0;
  int lw=laser_dir>0?128-laser_x:laser_x;
  rect(lx,laser_y,lw,2,C_BG);
  if(--laser_timer>0)rect(lx,laser_y,lw,1,col_b());}
 if(prev_py>70||prev_iy>70||laser_timer>0
    ||prev_ay[0]>70||prev_ay[1]>70
    ||prev_ay[2]>70||prev_ay[3]>70)
  draw_platforms();
 if(prev_px>84||prev_ix>84||laser_timer>0)
  draw_rocket_at(ROCKET_X,GROUND_Y);
 if(item_active)draw_item_at(item_x,item_y,item_kind);
 if(carrying>=0)draw_item_at(player_x,player_y-9,carrying);
 for(i=0;i<4;i++)if(alien_alive[i])
  draw_alien_at(alien_x[i],alien_y[i]);
 if(invuln_timer==0||(frame_no%6)<3)
  draw_player_at(player_x,player_y);
 prev_px=player_x;prev_py=player_y;
 prev_item=item_active;prev_ix=item_x;prev_iy=item_y;
 prev_carry=carrying;
 for(i=0;i<4;i++){prev_ax[i]=alien_x[i];prev_ay[i]=alien_y[i];}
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
 score=0;hi_score=0;level=1;lives=3;paused=0;frame_no=0;
 games=0;hud_dirty=0;sound_timer=0;
 msg_code=0;msg_drawn=-1;msg_timer=0;
 rng_state=0xACE1;
 player_x=20;player_y=GROUND_Y-12;player_vx=0;player_vy=0;
 grounded=1;facing=1;carrying=-1;rocket_parts=0;fuel=0;
 parts_needed=3;fuel_needed=6;substate=0;sub_timer=0;
 kills=0;delivered=0;thrusting=0;
 item_active=0;item_kind=0;item_x=0;item_y=0;item_falling=0;
 aliens_alive=0;laser_timer=0;laser_dir=1;laser_y=0;laser_x=0;
 fire_cd=0;spawn_timer=30;item_timer=60;invuln_timer=0;
 game_state=0;control_joystick_mode=0;
 {int i;for(i=0;i<4;i++){alien_x[i]=0;alien_y[i]=0;
  alien_vx[i]=1;alien_alive[i]=0;prev_ax[i]=0;prev_ay[i]=0;}}
 prev_px=20;prev_py=GROUND_Y-12;prev_item=0;prev_carry=-1;
 prev_ix=0;prev_iy=0;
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
