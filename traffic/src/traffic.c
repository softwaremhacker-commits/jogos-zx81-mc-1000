/*
 * TRAFFIC ZX81 MC-1000 - conversao (sequencia 46)
 * ----------------------------------------------------
 * TROCA DECLARADA: o titulo pedido era Bruce Lee,
 * mas as descricoes publicas NAO confirmam edicao
 * ZX81: Bruce Lee (Datasoft, 1984) saiu para Atari
 * 8-bit, C64, Apple II, IBM PC, PC-88, BBC, MSX,
 * Amstrad CPC e ZX Spectrum (U.S. Gold) - nenhum
 * ZX81 nas listas de plataformas. Como os outros
 * titulos da sequencia 46 (Chuckie Egg, Lunar
 * Jetman e Atic Atac) ja estavam ocupados, entra
 * em seu lugar Traffic, classico ZX81 confirmado
 * e ainda nao convertido: as descricoes publicas
 * registram "Traffic 1984" para o ZX81, jogo de
 * telas fixas em que se atravessa faixas cheias de
 * veiculos que andam para a esquerda ou direita,
 * subindo pelos vaos sem ser atingido (ser
 * atingido encerra o jogo), descer diminui os
 * pontos, com 3 niveis de habilidade e velocidade
 * escolhivel de 1 a 255 (1 a mais rapida).
 * Recriacao original escrita do zero em C (z88dk,
 * alvo +mc1000). Nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som do original foi copiado
 * (o som e adaptacao: o ZX81 nao tinha).
 * Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 46 do conjunto ZX 81 - MC 1000. Motor
 * no padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM
 * nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7
 * reescrito a cada varredura, desenho incremental
 * (so a faixa exposta de cada veiculo e o jogador
 * quando anda), quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1). Tres
 * versoes do mesmo fonte: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6,
 * 64x48 elementos, $80=$60, letras de bloco; A/S
 * global, sem misturar texto com blocos; EMU1000
 * nao renderiza SG6). Limite duro 16 KB: BSS
 * abaixo de $4000. Sem soma de comparacoes
 * booleanas (sccz80 miscompila).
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
 * Traffic (ZX81, 1984): atravessar faixas de veiculos
 * que andam para a esquerda ou direita, subindo pelos
 * vaos; ser atingido encerra o jogo; descer diminui os
 * pontos; 3 niveis de habilidade e velocidade
 * escolhivel (1 a mais rapida). Recriacao original a
 * partir dessas descricoes publicas, desenhos proprios.
 * Adaptacoes declaradas no README: 8 faixas por tela,
 * telas seguintes mais rapidas e cheias, velocidade
 * comprimida para 1..9, pontuacao por faixa/tela e som
 * pelo AY (o ZX81 nao tinha). */
int game_state;
int score, hi_score, paused, frame_no, games;
int skill, speed_no;
int player_x, player_row, screen_no, crossings;
int veh_x[24], veh_len[24], veh_lane[24], veh_dir[24];
int veh_count, max_row;
static int hud_dirty, sound_timer, move_cool, veh_timer;
static int old_px, old_row;
static unsigned int rng_state;

#define C_ROAD C_BG
#define C_SIDE C_FIELD

static unsigned int rnd(void)
{
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 9;
    rng_state ^= rng_state << 8;
    return rng_state;
}
static void mirror_score(void)
{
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
static void blip(int period)
{
    ay_tone(1, period, 7);
    sound_timer = 2;
}
static int row_y(int row) { return 168 - row * 16; }
#ifdef SG6
/* faixas de 3 elementos = uma celula SG6 (2x3, cor
 * unica por celula): HUD 0-5, calcada 6-8, faixas
 * 9-32, calcada 33-35, legenda 36-47 */
static int lane_ey(int lane) { return 30 - lane * 3; }
static int player_ey(int row) { return 33 - row * 3; }
#endif
static unsigned char veh_color(int i)
{
#ifdef MONO
    (void)i; return C_TXT;
#else
    static const unsigned char cols[4] = {1, 3, 0, 1};
    return cols[i & 3];
#endif
}
static void draw_vehicle_at(int i, int x)
{
#ifdef SG6
    int ey = lane_ey(veh_lane[i]);
    int ex = (x >> 1) & ~1, ew = (veh_len[i] >> 1) & ~1;
    unsigned char c = veh_color(i);
    if (ex + ew <= 0 || ex >= 64) return;
    if (ex < 0) { ew += ex; ex = 0; }
    if (ex + ew > 64) ew = 64 - ex;
    rect_el(ex, ey + 1, ew, 2, c);
    if (ew > 6) rect_el(ex + 2, ey, ew - 6, 1, c);
    return;
#else
    int y = row_y(veh_lane[i] + 1) + 3;
    int len = veh_len[i];
    unsigned char c = veh_color(i);
    if (x + len <= 0 || x >= 128) return;
    /* corpo, cabine e rodas (desenho proprio) */
    rect(x, y + 3, len, 6, c);
    rect(x + 4, y, len - 10, 4, c);
    rect(x + 6, y + 1, len - 14, 2, C_ROAD);
    rect(x + 3, y + 9, 4, 2, C_TXT);
    rect(x + len - 7, y + 9, 4, 2, C_TXT);
    if (veh_dir[i] > 0)
        rect(x + len - 2, y + 4, 2, 3, C_TXT);
    else
        rect(x, y + 4, 2, 3, C_TXT);
#endif
}
static void erase_vehicle_strip(int i, int oldx, int newx)
{
#ifdef SG6
    int ey = lane_ey(veh_lane[i]);
    if (newx > oldx)
        rect_el((oldx >> 1) & ~1, ey, 2, 3, 4);
    else if (newx < oldx)
        rect_el((((oldx + veh_len[i]) >> 1) - 2) & ~1,
                ey, 2, 3, 4);
    return;
#else
    int y = row_y(veh_lane[i] + 1) + 3;
    if (newx > oldx)
        rect(oldx, y, newx - oldx, 11, C_ROAD);
    else if (newx < oldx)
        rect(newx + veh_len[i], y, oldx - newx, 11, C_ROAD);
#endif
}
static void draw_player_at(int x, int row)
{
#ifdef SG6
    int ex = x >> 1, ey = player_ey(row);
    rect_el(ex + 1, ey, 2, 1, C_TXT);
    rect_el(ex + 1, ey + 1, 2, 1, C_PLAYER);
    rect_el(ex, ey + 2, 2, 1, C_PLAYER);
    rect_el(ex + 2, ey + 2, 2, 1, C_PLAYER);
    return;
#else
    int y = row_y(row);
    /* pedestre: cabeca, tronco, pernas alternadas */
    rect(x + 2, y + 1, 4, 4, C_TXT);
    rect(x + 2, y + 5, 4, 5, C_PLAYER);
    if (frame_no & 8) {
        rect(x + 1, y + 10, 2, 5, C_PLAYER);
        rect(x + 5, y + 10, 2, 4, C_PLAYER);
    } else {
        rect(x + 1, y + 10, 2, 4, C_PLAYER);
        rect(x + 5, y + 10, 2, 5, C_PLAYER);
    }
#endif
}
static void erase_player_at(int x, int row)
{
    unsigned char bg = C_ROAD;
    if (row == 0 || row == 9) bg = C_SIDE;
#ifdef SG6
    rect_el(x >> 1, player_ey(row), 4, 3, bg);
#else
    rect(x, row_y(row), 8, 16, bg);
#endif
}
static void draw_hud(void)
{
    char buf[40], num[10];
    rect(0, 0, 128, 20, C_ROAD);
    scopy(buf, "PONTOS "); num_to_str(num, score);
    scat(buf, num); scat(buf, " TELA ");
    num_to_str(num, screen_no); scat(buf, num);
#ifdef SG6
    scopy(buf, "P"); num_to_str(num, score);
    scat(buf, num); scat(buf, " T");
    num_to_str(num, screen_no); scat(buf, num);
    scat(buf, " N"); num_to_str(num, skill);
    scat(buf, num); scat(buf, " V");
    num_to_str(num, speed_no); scat(buf, num);
    draw_small_centered(0, buf);
#else
    draw_small_centered(3, buf);
    scopy(buf, "NIVEL "); num_to_str(num, skill);
    scat(buf, num); scat(buf, " VELOC ");
    num_to_str(num, speed_no); scat(buf, num);
    scat(buf, " RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(12, buf);
#endif
    hud_dirty = 0;
}
static void draw_scene(void)
{
    int i, x;
    clear_screen();
#ifdef SG6
    rect_el(0, 6, 64, 3, C_SIDE);
    rect_el(0, 33, 64, 3, C_SIDE);
    draw_small_centered(37, "CRUZE AS FAIXAS");
    draw_small_centered(43, "ENTER PAUSA");
    for (i = 0; i < veh_count; i++)
        draw_vehicle_at(i, veh_x[i]);
    draw_player_at(player_x, player_row);
    old_px = player_x; old_row = player_row;
    draw_hud();
    return;
#endif
    rect(0, 24, 128, 16, C_SIDE);          /* calcada de cima */
    rect(0, 40, 128, 128, C_ROAD);         /* as 8 faixas */
    rect(0, 168, 128, 16, C_SIDE);         /* calcada de baixo */
    rect(0, 184, 128, 8, C_ROAD);
    for (i = 1; i < 8; i++)
        for (x = 2; x < 128; x += 12)
            rect(x, 40 + i * 16 - 1, 6, 1, C_TXT);
    rect(0, 39, 128, 1, C_TXT);
    rect(0, 168, 128, 1, C_TXT);
    for (i = 0; i < veh_count; i++)
        draw_vehicle_at(i, veh_x[i]);
    draw_player_at(player_x, player_row);
    old_px = player_x; old_row = player_row;
    draw_hud();
}
static void gen_screen(void)
{
    int lane, k, n, i, spacing;
    veh_count = 0;
    n = skill + 1;
    if (screen_no >= 4 && n < 3) n++;
    for (lane = 0; lane < 8; lane++) {
        spacing = 128 / n;
        for (k = 0; k < n; k++) {
            i = veh_count++;
            veh_lane[i] = lane;
            veh_dir[i] = (lane & 1) ? -1 : 1;
            veh_len[i] = 16 + (int)(rnd() % 3) * 6;
            veh_x[i] = k * spacing
                + (int)(rnd() % (unsigned int)(spacing - 30))
                + lane * 3;
            if (veh_x[i] > 120) veh_x[i] -= 128;
        }
    }
}
static void setup_game(void)
{
    games++;
    score = 0; screen_no = 1; crossings = 0;
    player_x = 60; player_row = 0; max_row = 0;
    paused = 0; move_cool = 0; veh_timer = 0;
    rng_state = (unsigned int)(0xACE1 + games * 977
                               + skill * 131 + speed_no * 17);
    gen_screen();
    game_state = 2;
    mirror_score();
    draw_scene();
    sfx_ok();
}
static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "TRAFFIC", C_TXT);
#ifndef SG6
    rect(0, 52, 128, 44, C_ROAD);
    rect(0, 48, 128, 4, C_SIDE);
    rect(0, 96, 128, 4, C_SIDE);
    for (i = 2; i < 128; i += 12)
        rect(i, 73, 6, 1, C_TXT);
    veh_lane[0] = 0; veh_len[0] = 28; veh_dir[0] = 1;
    veh_lane[1] = 0; veh_len[1] = 22; veh_dir[1] = -1;
    /* veiculos de enfeite nas linhas do desenho */
    rect(14, 60, 28, 7, C_PLAYER);
    rect(20, 56, 16, 5, C_PLAYER);
    rect(80, 80, 22, 7, C_TXT);
    rect(85, 76, 12, 5, C_TXT);
    rect(10, 104, 4, 4, C_TXT);
    rect(10, 108, 4, 5, C_PLAYER);
    rect(9, 113, 2, 5, C_PLAYER);
    rect(13, 113, 2, 5, C_PLAYER);
    rect(0, 48, 128, 1, C_TXT);
    rect(0, 99, 128, 1, C_TXT);
    draw_small_centered(108, "ATRAVESSE AS FAIXAS");
    draw_small_centered(120, "SEM SER ATROPELADO");
    scopy(buf, "V NIVEL "); num_to_str(num, skill);
    scat(buf, num); scat(buf, " B VELOC ");
    num_to_str(num, speed_no); scat(buf, num);
    draw_small_centered(138, buf);
    draw_small_centered(154, "M FOGO COMECA");
    draw_small_centered(168, "H AJUDA");
#else
    rect_el(0, 13, 64, 12, 4);
    rect_el(0, 12, 64, 1, 0);
    rect_el(0, 25, 64, 1, 0);
    rect_el(6, 16, 14, 3, 3);
    rect_el(40, 21, 12, 3, 1);
    scopy(buf, "V NIVEL "); num_to_str(num, skill);
    scat(buf, num);
    draw_small_centered(29, buf);
    scopy(buf, "B VELOC "); num_to_str(num, speed_no);
    scat(buf, num);
    draw_small_centered(35, buf);
    draw_small_centered(41, "M FOGO H AJUDA");
#endif
    (void)i;
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(9, "CRUZE 8 FAIXAS");
    draw_small_centered(15, "SUBIR DA PONTOS");
    draw_small_centered(21, "DESCER TIRA PONTOS");
    draw_small_centered(27, "5 8 LADOS 7 SOBE");
    draw_small_centered(33, "6 DESCE");
    draw_small_centered(39, "M FOGO VOLTA");
#else
    draw_small_centered(40, "ATRAVESSE AS 8 FAIXAS");
    draw_small_centered(54, "SUBINDO PELOS VAOS");
    draw_small_centered(68, "SER ATINGIDO ENCERRA");
    draw_small_centered(82, "SUBIR DA PONTOS");
    draw_small_centered(96, "DESCER TIRA PONTOS");
    draw_small_centered(110, "5 8 LADOS 7 SOBE 6 DESCE");
    draw_small_centered(124, "V NIVEL 1 A 3");
    draw_small_centered(138, "B VELOCIDADE 1 RAPIDA");
    draw_small_centered(152, "ENTER PAUSA A ABANDONA");
    draw_small_centered(166, "TELA NOVA MAIS RAPIDA");
#endif
}
static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "ATROPELADO", C_TXT);
    scopy(buf, "PONTOS "); num_to_str(num, score);
    scat(buf, num);
    draw_line(2, buf, C_TXT);
    scopy(buf, "TELAS "); num_to_str(num, crossings);
    scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "RECORDE "); num_to_str(num, hi_score);
    scat(buf, num);
#ifdef SG6
    draw_small_centered(32, buf);
    draw_small_centered(40, "M FOGO VOLTA");
#else
    draw_small_centered(120, buf);
    draw_small_centered(146, "M OU FOGO VOLTA");
#endif
}
static void game_over(void)
{
    if (score > hi_score) hi_score = score;
    game_state = 3;
    mirror_score();
    draw_end();
    sfx_doom();
}
static int collision(void)
{
    int i;
    if (player_row < 1 || player_row > 8) return 0;
    for (i = 0; i < veh_count; i++) {
        if (veh_lane[i] != player_row - 1) continue;
        if (player_x + 7 >= veh_x[i]
            && player_x <= veh_x[i] + veh_len[i] - 1)
            return 1;
    }
    return 0;
}
static void next_screen(void)
{
    crossings++;
    screen_no++;
    score += 100;
    player_x = 60; player_row = 0; max_row = 0;
    gen_screen();
    mirror_score();
    draw_scene();
    sfx_fanfare();
}
static void step_game(int input)
{
    int i, period, oldx, moved;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    /* veiculos: periodo em quadros por passo de 2 px;
     * velocidade 1 e a mais rapida, como no original */
    period = speed_no - (skill - 1) - (screen_no - 1) / 2;
    if (period < 1) period = 1;
    if (++veh_timer >= period) {
        veh_timer = 0;
        for (i = 0; i < veh_count; i++) {
            oldx = veh_x[i];
            veh_x[i] += veh_dir[i] * 2;
            if (veh_x[i] > 128) veh_x[i] = -veh_len[i];
            if (veh_x[i] + veh_len[i] < 0) veh_x[i] = 128;
            if (veh_x[i] == oldx + veh_dir[i] * 2) {
#ifdef SG6
                /* apaga o veiculo inteiro e redesenha:
                 * a faixa exposta em elementos pares
                 * deixava rastro na SG6 */
                {
                    int ex = (oldx >> 1) & ~1;
                    int ew = (veh_len[i] >> 1) & ~1;
                    if (ex < 0) { ew += ex; ex = 0; }
                    if (ex + ew > 64) ew = 64 - ex;
                    if (ew > 0)
                        rect_el(ex,
                            lane_ey(veh_lane[i]),
                            ew, 3, 4);
                }
                draw_vehicle_at(i, veh_x[i]);
#else
                draw_vehicle_at(i, veh_x[i]);
                erase_vehicle_strip(i, oldx, veh_x[i]);
#endif
            } else {
                /* voltou pela outra borda: limpa e desenha */
#ifdef SG6
                {
                    int ex = (oldx >> 1) & ~1;
                    int ew = (veh_len[i] >> 1) & ~1;
                    if (ex < 0) { ew += ex; ex = 0; }
                    if (ex + ew > 64) ew = 64 - ex;
                    if (ew > 0)
                        rect_el(ex,
                            lane_ey(veh_lane[i]),
                            ew, 3, 4);
                }
#else
                rect(oldx, row_y(veh_lane[i] + 1) + 3,
                     veh_len[i], 11, C_ROAD);
#endif
                draw_vehicle_at(i, veh_x[i]);
            }
        }
        if (player_row >= 1 && player_row <= 8)
            draw_player_at(player_x, player_row);
    }
    moved = 0;
    if (move_cool > 0) {
        move_cool--;
    } else if (input & MOVE_UP) {
        if (player_row < 9) {
            player_row++;
            moved = 1;
            if (player_row > max_row) {
                max_row = player_row;
                score += 10;
                hud_dirty = 1;
            }
            blip(160);
        }
        move_cool = 5;
    } else if (input & MOVE_DOWN) {
        if (player_row > 0) {
            player_row--;
            moved = 1;
            score -= 10;            /* descer tira pontos */
            if (score < 0) score = 0;
            hud_dirty = 1;
            blip(220);
        }
        move_cool = 5;
    } else if (input & MOVE_LEFT) {
        if (player_x > 0) { player_x -= 4; moved = 1; }
        move_cool = 3;
    } else if (input & MOVE_RIGHT) {
        if (player_x < 120) { player_x += 4; moved = 1; }
        move_cool = 3;
    }
    if (moved) {
        erase_player_at(old_px, old_row);
        draw_player_at(player_x, player_row);
        old_px = player_x; old_row = player_row;
        mirror_score();
    }
    if (player_row >= 9) { next_screen(); return; }
    if (collision()) { game_over(); return; }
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
 skill = 1; speed_no = 3;
 player_x = 60; player_row = 0; screen_no = 1;
 crossings = 0; veh_count = 0; max_row = 0;
 move_cool = 0; veh_timer = 0; rng_state = 0xACE1;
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
    skill = (skill >= 3) ? 1 : skill + 1;
    draw_title();
   } else if (ev_char == 'B') {
    speed_no = (speed_no >= 9) ? 1 : speed_no + 1;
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
     draw_small_centered(90, "PAUSA");
#else
     draw_text_xy(22, 37, "PAUSA", C_TXT, 1);
#endif
    } else { draw_scene(); }
   } else if (!paused) {
    step_game(input);
   }
  }
  frame_wait();
 }
 return 0;
}
