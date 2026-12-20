/*
 * 3D3D ZX81 MC-1000 - conversao (sequencia 45)
 * ----------------------------------------------------
 * TROCA DECLARADA: o titulo pedido era Black Widow,
 * mas as descricoes publicas NAO confirmam edicao
 * ZX81: Black Widow e o twin-stick vetorial da Atari
 * para fliperama (copyright 1982, lancado em 1983),
 * sem conversoes domesticas da epoca - as listas de
 * plataformas trazem so Arcade (e coletaneas/remake
 * modernos), nenhum ZX81. Entra em seu lugar 3D 3D!,
 * classico ZX81 confirmado e ainda nao convertido:
 * a lista de jogos do ZX81 registra "3D 3D! 1981
 * DK'Tronics" e as descricoes publicas dizem que e o
 * labirinto em primeira pessoa de Jeff Minter dentro
 * de um cubo, com coordenadas e mapa na tela, pocos
 * para subir e descer entre os niveis e a saida no
 * decimo nivel do cubo.
 * Recriacao original escrita do zero em C (z88dk, alvo
 * +mc1000). Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado (o som e
 * adaptacao: o ZX81 nao tinha). Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 45 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so redesenha quando
 * algo muda), quem comeca escolhe teclado/joystick
 * (Q e o baixo do joystick 1). Tres versoes do mesmo
 * fonte: CG6 colorida (principal, 128x192, 4 cores
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, 256x192, preto sobre branco, $80=$9E) e
 * blocos SG6 (-DSG6, 64x48 elementos, $80=$60, letras
 * de bloco; A/S global, sem misturar texto com blocos;
 * EMU1000 nao renderiza SG6). Limite duro 16 KB: BSS
 * abaixo de $4000. Sem soma de comparacoes booleanas
 * (sccz80 miscompila).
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

/* cores do corredor 3D */
#if defined(SG6)
#define C_CEIL 4
#define C_FLOOR 0
#define C_OPEN 4
#define C_DOOR 1
#elif defined(MONO)
#define C_CEIL 1
#define C_FLOOR 1
#define C_OPEN 1
#define C_DOOR 0
#else
#define C_CEIL 2
#define C_FLOOR 0
#define C_OPEN 2
#define C_DOOR 1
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
static const unsigned char sg_row_mask[48] = {
    0x30,0x0C,0x03,0x30,0x0C,0x03,0x30,0x0C,0x03,0x30,0x0C,0x03,
    0x30,0x0C,0x03,0x30,0x0C,0x03,0x30,0x0C,0x03,0x30,0x0C,0x03,
    0x30,0x0C,0x03,0x30,0x0C,0x03,0x30,0x0C,0x03,0x30,0x0C,0x03,
    0x30,0x0C,0x03,0x30,0x0C,0x03,0x30,0x0C,0x03,0x30,0x0C,0x03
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
            mask = sg_row_mask[yy];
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
            mask = sg_row_mask[yy];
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
    int r;
    const unsigned char *g;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++) {
            unsigned char bits = g[r];
            if (!bits)
                continue;
#ifdef SG6
            if (bits & 4) sg_plot_el(x, y + r, c);
            if (bits & 2) sg_plot_el(x + 1, y + r, c);
            if (bits & 1) sg_plot_el(x + 2, y + r, c);
#else
            if (scale > 1) {
                if (bits & 4)
                    rect(x, y + r * scale, scale, scale, c);
                if (bits & 2)
                    rect(x + scale, y + r * scale,
                         scale, scale, c);
                if (bits & 1)
                    rect(x + 2 * scale, y + r * scale,
                         scale, scale, c);
            } else {
                if (bits & 4) plot_raw(x, y + r, c);
                if (bits & 2) plot_raw(x + 1, y + r, c);
                if (bits & 1) plot_raw(x + 2, y + r, c);
            }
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
 * 3D 3D! (ZX81, DK'Tronics, 1981), de Jeff Minter:
 * labirinto em primeira pessoa dentro de um cubo, com
 * coordenadas e mapa na tela, pocos para subir e descer
 * entre os niveis e a saida no decimo nivel do cubo.
 * Recriacao original a partir dessas descricoes
 * publicas, desenhos proprios. Adaptacoes declaradas
 * no README: cubo de 8x8x10 gerado por semente (9
 * labirintos, sempre soluveis), mapa so do explorado,
 * saida na celula do canto do nivel 10, pontuacao por
 * passos/tempo e som pelo AY (o ZX81 nao tinha). */
int game_state;
int score, hi_score, paused, frame_no, games;
int maze_no;
int pos_x, pos_y, pos_z, dir;
int steps, turns, bumps, seconds, final_score;
int msg_code;
unsigned char walls[640];
static unsigned char parent_bit[640];
static int hud_dirty, sound_timer, msg_timer, view_dirty;
static int move_cool, sec_frames;
static unsigned int rng_state;
#define VX 8
#ifdef SG6
#define VY 48
#define VH 96
#else
#define VY 26
#define VH 104
#endif
#define VW 112
static const int dir_dx[4] = {0, 1, 0, -1};
static const int dir_dy[4] = {-1, 0, 1, 0};
static const int dir_bit[4] = {8, 1, 4, 2};   /* N L S O */
static const char *dir_name[4] = {"NORTE", "LESTE", "SUL", "OESTE"};
static int idx3(int x, int y, int z)
{
    return (z << 6) | (y << 3) | x;
}
static void mirror_score(void)
{
    if (game_state == 3)
        score = final_score;
    else
        score = (pos_z + 1) * 1000 - steps;
    if (score < 0) score = 0;
    *(volatile unsigned char*)0x0123 = (unsigned char)score;
    *(volatile unsigned char*)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
static void draw_small_centered(int y, const char *s)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2; if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#else
    int x = (128 - slen(s) * 4) / 2; if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#endif
}
static unsigned int rnd(void)
{
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 9;
    rng_state ^= rng_state << 8;
    return rng_state;
}
static void blip(int period)
{
    ay_tone(1, period, 7);
    sound_timer = 2;
}
static int key_held(char ch)
{
    int c, r;
    if (ch >= '0' && ch <= '7') { c = 4; r = ch - '0'; }
    else if (ch >= '8' && ch <= '9') { c = 5; r = ch - '8'; }
    else { c = (ch - '@') >> 3; r = (ch - '@') & 7; }
    if (rows_now[r] & (1 << c))
        return 1;
    return 0;
}
/* gera o cubo 8x8x10: arvore geradora em 3D (DFS), logo
 * toda celula e alcancavel e a saida sempre existe */
static void gen_maze(void)
{
    int i, cur, x, y, z, n, pick, nidx;
    int nb_idx[6], nb_bit[6], nb_opp[6];
    for (i = 0; i < 640; i++)
        walls[i] = 0;
    rng_state = (unsigned int)(0xACE1 + maze_no * 7919);
    walls[0] = 64;
    parent_bit[0] = 0;
    cur = 0;
    for (;;) {
        x = cur & 7;
        y = (cur >> 3) & 7;
        z = cur >> 6;
        n = 0;
        if (x < 7 && !(walls[cur + 1] & 64)) {
            nb_idx[n] = cur + 1; nb_bit[n] = 1; nb_opp[n] = 2; n++;
        }
        if (x > 0 && !(walls[cur - 1] & 64)) {
            nb_idx[n] = cur - 1; nb_bit[n] = 2; nb_opp[n] = 1; n++;
        }
        if (y < 7 && !(walls[cur + 8] & 64)) {
            nb_idx[n] = cur + 8; nb_bit[n] = 4; nb_opp[n] = 8; n++;
        }
        if (y > 0 && !(walls[cur - 8] & 64)) {
            nb_idx[n] = cur - 8; nb_bit[n] = 8; nb_opp[n] = 4; n++;
        }
        if (z < 9 && !(walls[cur + 64] & 64)) {
            nb_idx[n] = cur + 64; nb_bit[n] = 16; nb_opp[n] = 32; n++;
        }
        if (z > 0 && !(walls[cur - 64] & 64)) {
            nb_idx[n] = cur - 64; nb_bit[n] = 32; nb_opp[n] = 16; n++;
        }
        if (n > 0) {
            pick = (int)(rnd() % (unsigned int)n);
            nidx = nb_idx[pick];
            walls[cur] |= (unsigned char)nb_bit[pick];
            walls[nidx] |= (unsigned char)(nb_opp[pick] | 64);
            parent_bit[nidx] = (unsigned char)nb_opp[pick];
            cur = nidx;
        } else if (cur == 0) {
            break;
        } else {
            /* volta pela passagem de onde veio */
            int back = parent_bit[cur];
            if (back == 1) cur += 1;
            else if (back == 2) cur -= 1;
            else if (back == 4) cur += 8;
            else if (back == 8) cur -= 8;
            else if (back == 16) cur += 64;
            else cur -= 64;
        }
    }
    for (i = 0; i < 640; i++)
        walls[i] &= (unsigned char)~64;
    walls[0] |= 64;               /* visitada: a inicial */
}
static const char *msg_text(int code)
{
    if (code == 1) return "PAREDE";
    if (code == 2) return "POCO SOBE M";
    if (code == 3) return "POCO DESCE N";
    if (code == 4) return "SEM POCO AQUI";
    if (code == 5) return "NIVEL NOVO";
    if (code == 6) return "SAIDA AQUI";
    if (code == 7) return "SOBE E DESCE";
    return "";
}
static void set_msg(int code, int frames)
{
    msg_code = code;
    msg_timer = frames;
#ifdef SG6
    view_dirty = 1;
#else
    hud_dirty = 1;
#endif
}
static void shaft_msg(void)
{
    int w = walls[idx3(pos_x, pos_y, pos_z)];
    if ((w & 16) && (w & 32))
        set_msg(7, 9999);
    else if (w & 16)
        set_msg(2, 9999);
    else if (w & 32)
        set_msg(3, 9999);
    else if (pos_z == 9)
        set_msg(6, 9999);
    else
        set_msg(0, 9999);
}
/* ---- vista em primeira pessoa: quadros encaixados ---- */
static const int frame_ix[6] = {0, 16, 28, 37, 44, 49};
#ifdef SG6
static const int frame_iy[6] = {0, 13, 23, 30, 37, 42};
#else
static const int frame_iy[6] = {0, 14, 25, 33, 40, 45};
#endif
static void frame_rect(int d, int *fx, int *fy, int *fw, int *fh)
{
    *fx = VX + frame_ix[d];
    *fy = VY + frame_iy[d];
    *fw = VW - 2 * frame_ix[d];
    *fh = VH - 2 * frame_iy[d];
}
static void draw_frame_edge(int d, unsigned char c)
{
    int fx, fy, fw, fh;
    frame_rect(d, &fx, &fy, &fw, &fh);
    rect(fx, fy, fw, 2, c);
    rect(fx, fy + fh - 2, fw, 2, c);
    rect(fx, fy, 2, fh, c);
    rect(fx + fw - 2, fy, 2, fh, c);
}
/* painel lateral em degraus entre os quadros d e d+1 */
static void draw_side(int d, int left, unsigned char c)
{
    int fx0, fy0, fw0, fh0, fx1, fy1, fw1, fh1;
    int k, xa, xb, top, bot;
    frame_rect(d, &fx0, &fy0, &fw0, &fh0);
    frame_rect(d + 1, &fx1, &fy1, &fw1, &fh1);
    for (k = 0; k < 4; k++) {
        if (left) {
            xa = fx0 + (((fx1 - fx0) * k) >> 2);
            xb = fx0 + (((fx1 - fx0) * (k + 1)) >> 2);
        } else {
            xa = fx0 + fw0 - (((fx1 - fx0) * (k + 1)) >> 2);
            xb = fx0 + fw0 - (((fx1 - fx0) * k) >> 2);
        }
        top = fy0 + (((fy1 - fy0) * k) >> 2);
        bot = fy0 + fh0 - (((fy1 - fy0) * k) >> 2);
        if (xb > xa && bot > top)
            rect(xa, top, xb - xa, bot - top, c);
    }
}
static void draw_view_text(int logical_y, const char *s)
{
#ifdef SG6
    draw_small_centered(logical_y / 4, s);
#else
    draw_small_centered(logical_y, s);
#endif
}
static void draw_view(void)
{
    int d, maxd, cx, cy, w, fx, fy, fw, fh, i;
    int cellx[5], celly[5];
    rect(VX, VY, VW, VH / 2, C_CEIL);
    rect(VX, VY + VH / 2, VW, VH / 2, C_FLOOR);
    cx = pos_x; cy = pos_y;
    maxd = 0;
    for (d = 0; d < 5; d++) {
        cellx[d] = cx;
        celly[d] = cy;
        if (d == 4)
            break;
        w = walls[idx3(cx, cy, pos_z)];
        if (!(w & dir_bit[dir]))
            break;
        cx += dir_dx[dir];
        cy += dir_dy[dir];
        maxd = d + 1;
    }
    for (d = maxd; d >= 0; d--) {
        int leftdir = (dir + 3) & 3;
        int rightdir = (dir + 1) & 3;
        w = walls[idx3(cellx[d], celly[d], pos_z)];
        draw_side(d, 1,
                  (w & dir_bit[leftdir]) ? C_OPEN : C_WALL);
        draw_side(d, 0,
                  (w & dir_bit[rightdir]) ? C_OPEN : C_WALL);
        if (!(w & dir_bit[dir])) {
            /* parede de frente no plano do quadro d+1 */
            frame_rect(d + 1, &fx, &fy, &fw, &fh);
            rect(fx, fy, fw, fh, C_WALL);
            {
                int step = fh / 6;
                for (i = 1; i < 6; i++)
                    rect(fx + 2, fy + step * i, fw - 4, 1,
                         C_CEIL);
            }
            rect(fx + fw / 2 - 1, fy + 2, 2, fh - 4, C_CEIL);
        } else if (d == maxd) {
            frame_rect(d + 1, &fx, &fy, &fw, &fh);
            if (pos_z == 9 && cellx[d] + dir_dx[dir] == 7
                && celly[d] + dir_dy[dir] == 7) {
                /* porta da saida logo a frente */
                rect(fx, fy, fw, fh, C_DOOR);
                rect(fx + (fw >> 2), fy + fh / 5, fw >> 1,
                     fh - fh / 5, C_PLAYER);
                draw_view_text(fy + 2, "SAIDA");
            } else {
                rect(fx, fy, fw, fh, C_OPEN);
            }
        }
        draw_frame_edge(d, C_TXT);
    }
    /* pocos da celula atual: buraco no teto e/ou no chao */
    w = walls[idx3(pos_x, pos_y, pos_z)];
    if (w & 16) {
        rect(VX + 40, VY + 2, 32, 12, C_OPEN);
        rect(VX + 40, VY + 2, 32, 2, C_DOOR);
        rect(VX + 52, VY + 2, 2, 12, C_DOOR);
        rect(VX + 60, VY + 2, 2, 12, C_DOOR);
        draw_view_text(VY + 16, "SOBE");
    }
    if (w & 32) {
        rect(VX + 40, VY + VH - 14, 32, 12, C_OPEN);
        rect(VX + 40, VY + VH - 4, 32, 2, C_DOOR);
        rect(VX + 52, VY + VH - 14, 2, 12, C_DOOR);
        rect(VX + 60, VY + VH - 14, 2, 12, C_DOOR);
        draw_view_text(VY + VH - 24, "DESCE");
    }
    if (pos_z == 9 && pos_x == 7 && pos_y == 7)
        draw_view_text(VY + VH / 2, "SAIDA");
}
static int map_px, map_py, map_pz, map_full_mode;
static void draw_map_cell(int x, int y)
{
    int w = walls[idx3(x, y, pos_z)];
#ifdef SG6
    if (pos_z == 9 && x == 7 && y == 7)
        sg_plot_el(3 + x, 38 + y, 1);
    else if (w & 64)
        sg_plot_el(3 + x, 38 + y, (w & 48) ? 1 : 0);
    else if (!map_full_mode)
        sg_plot_el(3 + x, 38 + y, 4);
    if (x == pos_x && y == pos_y)
        sg_plot_el(3 + x, 38 + y, 3);
#else
    {
        int px = 8 + x * 7, py = 136 + y * 7;
        if (!map_full_mode)
            rect(px, py, 7, 7, C_BG);
        if (pos_z == 9 && x == 7 && y == 7)
            rect(px, py, 7, 7, C_DOOR);
        else if (w & 64)
            rect(px, py, 7, 7, C_FLOOR);
        else
            return;
        if (!(w & 8)) rect(px, py, 7, 1, C_TXT);
        if (!(w & 4)) rect(px, py + 6, 7, 1, C_TXT);
        if (!(w & 2)) rect(px, py, 1, 7, C_TXT);
        if (!(w & 1)) rect(px + 6, py, 1, 7, C_TXT);
        if (w & 16) rect(px + 2, py + 1, 3, 2, C_DOOR);
        if (w & 32) rect(px + 2, py + 4, 3, 2, C_PLAYER);
        if (x == pos_x && y == pos_y) {
            rect(px + 2, py + 2, 3, 3, C_PLAYER);
            rect(px + 3 + dir_dx[dir] * 2,
                 py + 3 + dir_dy[dir] * 2, 1, 1, C_TXT);
        }
    }
#endif
}
static void draw_map_full(void)
{
    int x, y;
#ifdef SG6
    rect_el(2, 37, 10, 10, 4);
    draw_text_xy(14, 37, "MAPA", C_TXT, 1);
#else
    rect(6, 134, 58, 58, C_BG);
    draw_text_xy(8, 186, "MAPA", C_TXT, 1);
#endif
    map_full_mode = 1;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            draw_map_cell(x, y);
    map_full_mode = 0;
    map_px = pos_x; map_py = pos_y; map_pz = pos_z;
}
static void draw_map_update(void)
{
    if (map_pz != pos_z) {
        draw_map_full();
        return;
    }
    draw_map_cell(map_px, map_py);
    draw_map_cell(pos_x, pos_y);
    map_px = pos_x; map_py = pos_y;
}
static void draw_static(void)
{
#ifndef SG6
    rect(68, 146, 60, 46, C_BG);
    draw_text_xy(68, 150, "7 FRENTE 6 TRAS", C_TXT, 1);
    draw_text_xy(68, 162, "5 8 VIRAM", C_TXT, 1);
    draw_text_xy(68, 174, "M SOBE N DESCE", C_TXT, 1);
#endif
}
static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect_el(0, 0, 64, 12, 4);
    scopy(buf, "3D3D N"); num_to_str(num, pos_z + 1);
    scat(buf, num); scat(buf, "/10");
    draw_text_xy(1, 0, buf, C_TXT, 1);
    scopy(buf, "X"); num_to_str(num, pos_x + 1); scat(buf, num);
    scat(buf, " Y"); num_to_str(num, pos_y + 1); scat(buf, num);
    scat(buf, " P"); num_to_str(num, steps); scat(buf, num);
    draw_text_xy(1, 6, buf, C_TXT, 1);
    rect_el(14, 43, 24, 5, 4);
    draw_text_xy(14, 43, dir_name[dir], C_TXT, 1);
    if (msg_code)
        draw_small_centered(31, msg_text(msg_code));
#else
    rect(0, 0, 128, 16, C_BG);
    scopy(buf, "3D3D N"); num_to_str(num, pos_z + 1);
    scat(buf, num); scat(buf, "/10 X");
    num_to_str(num, pos_x + 1); scat(buf, num);
    scat(buf, " Y"); num_to_str(num, pos_y + 1); scat(buf, num);
    scat(buf, " "); scat(buf, dir_name[dir]);
    draw_text_xy(4, 2, buf, C_TXT, 1);
    scopy(buf, "PASSOS "); num_to_str(num, steps); scat(buf, num);
    scat(buf, " TEMPO "); num_to_str(num, seconds); scat(buf, num);
    scat(buf, " LAB "); num_to_str(num, maze_no); scat(buf, num);
    draw_text_xy(4, 10, buf, C_TXT, 1);
    rect(68, 134, 60, 10, C_BG);
    if (msg_code)
        draw_text_xy(68, 136, msg_text(msg_code), C_TXT, 1);
#endif
    hud_dirty = 0;
}
/* desenho incremental: a vista so redesenha quando o
 * jogador vira ou anda; o mapa so nas celulas que
 * mudaram (inteiro so ao trocar de nivel); o relogio
 * so mexe no HUD */
static void draw_scene(void)
{
    draw_view();
    if (view_dirty >= 2)
        draw_map_full();
    else
        draw_map_update();
    draw_hud();
    view_dirty = 0;
}
static void setup_game(void)
{
    games++;
    gen_maze();
    pos_x = 0; pos_y = 0; pos_z = 0;
    dir = 1;
    if (!(walls[0] & 1)) {
        if (walls[0] & 4) dir = 2;
        else if (walls[0] & 16) dir = 1;
        else dir = 2;
    }
    steps = 0; turns = 0; bumps = 0; seconds = 0;
    final_score = 0;
    frame_no = 0; paused = 0; move_cool = 14;
    sec_frames = 0;
    game_state = 2;
    shaft_msg();
    mirror_score();
    clear_screen();
    draw_static();
    view_dirty = 2;
    draw_scene();
    sfx_enc();
}
static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "3D3D", C_TXT);
#ifndef SG6
    /* cubo em fios: dois quadros deslocados e arestas */
    rect(34, 44, 52, 52, C_FLOOR);
    rect(34, 44, 52, 2, C_TXT); rect(34, 94, 52, 2, C_TXT);
    rect(34, 44, 2, 52, C_TXT); rect(84, 44, 2, 52, C_TXT);
    rect(50, 30, 52, 52, C_CEIL);
    rect(50, 30, 52, 2, C_DOOR); rect(50, 80, 52, 2, C_DOOR);
    rect(50, 30, 2, 52, C_DOOR); rect(100, 30, 2, 52, C_DOOR);
    for (i = 0; i < 8; i++) {
        rect(34 + i * 2, 44 - i * 2, 3, 3, C_TXT);
        rect(84 + i * 2, 44 - i * 2, 3, 3, C_TXT);
        rect(34 + i * 2, 94 - i * 2, 3, 3, C_TXT);
        rect(84 + i * 2, 94 - i * 2, 3, 3, C_TXT);
    }
    rect(92, 36, 6, 6, C_PLAYER);
    draw_small_centered(106, "LABIRINTO NO CUBO");
    draw_small_centered(118, "SAIDA NO NIVEL 10");
    scopy(buf, "V LABIRINTO ");
    num_to_str(num, maze_no); scat(buf, num);
    draw_small_centered(136, buf);
    draw_small_centered(152, "M FOGO COMECA");
    draw_small_centered(168, "H AJUDA");
#else
    rect_el(14, 14, 26, 14, 0);
    rect_el(14, 14, 26, 1, 1); rect_el(14, 27, 26, 1, 1);
    rect_el(14, 14, 2, 14, 1); rect_el(38, 14, 2, 14, 1);
    rect_el(24, 10, 26, 14, 2);
    rect_el(24, 10, 26, 1, 1); rect_el(24, 23, 26, 1, 1);
    rect_el(24, 10, 2, 14, 1); rect_el(48, 10, 2, 14, 1);
    rect_el(44, 12, 4, 2, 3);
    scopy(buf, "V LABIRINTO ");
    num_to_str(num, maze_no); scat(buf, num);
    draw_small_centered(31, buf);
    draw_small_centered(37, "M FOGO H AJUDA");
    draw_small_centered(43, "SAIDA NIVEL 10");
#endif
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(9, "CUBO 8X8X10");
    draw_small_centered(15, "SAIDA NIVEL 10");
    draw_small_centered(21, "7 FRENTE 6 TRAS");
    draw_small_centered(27, "5 8 VIRAM");
    draw_small_centered(33, "M SOBE N DESCE");
    draw_small_centered(39, "M FOGO VOLTA");
#else
    draw_small_centered(40, "LABIRINTO DENTRO DO CUBO");
    draw_small_centered(54, "8X8 EM 10 NIVEIS");
    draw_small_centered(68, "ACHE A SAIDA NO NIVEL 10");
    draw_small_centered(82, "MAPA SO DO EXPLORADO");
    draw_small_centered(96, "7 FRENTE 6 TRAS 5 8 VIRA");
    draw_small_centered(110, "M OU FOGO SOBE O POCO");
    draw_small_centered(124, "N DESCE FOGO+BAIXO TAMBEM");
    draw_small_centered(138, "V ESCOLHE O LABIRINTO");
    draw_small_centered(152, "ENTER PAUSA A ABANDONA");
    draw_small_centered(166, "MENOS PASSOS MAIS PONTOS");
#endif
}
static void draw_num_line(int row, const char *label, int v)
{
    char buf[40], num[10];
    scopy(buf, label); num_to_str(num, v); scat(buf, num);
    draw_line(row, buf, C_TXT);
}
static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "SAIU DO CUBO", C_TXT);
    draw_num_line(2, "PASSOS ", steps);
    draw_num_line(3, "TEMPO ", seconds);
    draw_num_line(4, "PAREDES ", bumps);
    draw_num_line(5, "PONTOS ", final_score);
    scopy(buf, "RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
#ifdef SG6
    draw_small_centered(38, buf);
    draw_small_centered(43, "M FOGO VOLTA");
#else
    draw_small_centered(140, buf);
    draw_small_centered(156, "M OU FOGO VOLTA");
#endif
}
static void game_won(void)
{
    final_score = 10000 - steps * 10 - seconds * 5
                - bumps * 25;
    if (final_score < 100) final_score = 100;
    if (final_score > hi_score) hi_score = final_score;
    game_state = 3;
    mirror_score();
    draw_end();
    sfx_fanfare();
}
static void after_move(void)
{
    steps++;
    walls[idx3(pos_x, pos_y, pos_z)] |= 64;
    mirror_score();
    shaft_msg();
    if (view_dirty < 1)
        view_dirty = 1;
    if (pos_z == 9 && pos_x == 7 && pos_y == 7)
        game_won();
}
static void try_move(int d)
{
    int w = walls[idx3(pos_x, pos_y, pos_z)];
    if (w & dir_bit[d]) {
        pos_x += dir_dx[d];
        pos_y += dir_dy[d];
        blip(128);
        after_move();
    } else {
        bumps++;
        set_msg(1, 45);
        sfx_bad();
        view_dirty = 1;
    }
}
static void try_shaft(int up)
{
    int w = walls[idx3(pos_x, pos_y, pos_z)];
    if (up && (w & 16)) {
        pos_z++;
        view_dirty = 2;
        set_msg(5, 60);
        sfx_enc();
        after_move();
    } else if (!up && (w & 32)) {
        pos_z--;
        view_dirty = 2;
        set_msg(5, 60);
        sfx_enc();
        after_move();
    } else {
        bumps++;
        set_msg(4, 45);
        sfx_bad();
        view_dirty = 1;
    }
}
static void step_game(int input)
{
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (++sec_frames >= 30) {
        sec_frames = 0;
        seconds++;
        hud_dirty = 1;
    }
    if (msg_timer > 0 && msg_timer < 9000
        && --msg_timer == 0)
        shaft_msg();
    if (pos_z == 9 && pos_x == 7 && pos_y == 7) {
        game_won();
        return;
    }
    if (move_cool > 0) {
        move_cool--;
    } else if (control_joystick_mode
               && (input & MOVE_FIRE) && (input & MOVE_DOWN)) {
        try_shaft(0);
        move_cool = 14;
    } else if (input & MOVE_FIRE) {
        try_shaft(1);
        move_cool = 14;
    } else if (!control_joystick_mode && key_held('N')) {
        try_shaft(0);
        move_cool = 14;
    } else if (input & MOVE_UP) {
        try_move(dir);
        move_cool = 14;
    } else if (input & MOVE_DOWN) {
        try_move((dir + 2) & 3);
        move_cool = 14;
    } else if (input & MOVE_LEFT) {
        dir = (dir + 3) & 3;
        turns++;
        blip(192);
        shaft_msg();
        view_dirty = 1;
        move_cool = 14;
    } else if (input & MOVE_RIGHT) {
        dir = (dir + 1) & 3;
        turns++;
        blip(160);
        shaft_msg();
        view_dirty = 1;
        move_cool = 14;
    }
    /* desenho incremental: so redesenha quando algo muda
     * (passo, virada, mensagem ou o segundo do relogio) */
    if (game_state == 2 && view_dirty)
        draw_scene();
    else if (game_state == 2 && hud_dirty)
        draw_hud();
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
 msg_code = 0; msg_timer = 0; view_dirty = 0;
 maze_no = 1;
 pos_x = 0; pos_y = 0; pos_z = 0; dir = 1;
 steps = 0; turns = 0; bumps = 0; seconds = 0;
 final_score = 0; move_cool = 0; sec_frames = 0;
 rng_state = 0xACE1;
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
   else if (ev_char == 'V') {
    maze_no = (maze_no >= 9) ? 1 : maze_no + 1;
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
     draw_small_centered(74, "PAUSA");
#else
     draw_text_xy(22, 19, "PAUSA", C_TXT, 1);
#endif
    } else { view_dirty = 1; draw_scene(); }
   } else if (!paused) {
    step_game(input);
   }
  }
  frame_wait();
 }
 return 0;
}
