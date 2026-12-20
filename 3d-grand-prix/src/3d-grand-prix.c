/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 47
 * era UNDERWURLDE, mas nao se confirmou edicao ZX81 dele
 * em descricoes publicas: Underwurlde (Ultimate Play The
 * Game, 1984) consta para ZX Spectrum e Commodore 64,
 * sem ZX81 nas listas de plataformas. Por isso esta
 * conversao e de outro classico ZX81 confirmado e ainda
 * nao convertido no conjunto (conferido contra a lista
 * do repositorio, sem repetir os 184 anteriores nem os
 * outros da sequencia 47 -- Sabre Wulf, Knight Lore e
 * Jet Set Willy): 3D GRAND PRIX.
 *
 * 3D GRAND PRIX ZX81 -> CCE MC-1000
 * ---------------------------------
 * Edicao ZX81 16K confirmada em descricoes publicas da
 * epoca (DK'Tronics, 1983): corrida de Formula 1 em
 * primeira pessoa numa pista gerada, largando em 18o
 * com luz vermelha/verde; instrumentos com marcha (6),
 * giros (ate 15000), posicao, velocidade (maxima 180),
 * combustivel (50 galoes no inicio) e volta; 5 voltas;
 * placa a direita avisa a velocidade da curva e passar
 * rapido demais pode dar aviso, rodada ou batida (uma
 * vida so); o tempo e informado duas vezes por volta e
 * a chuva reduz o freio; parar no trecho xadrez faz
 * pit stop, reabastece e limpa defeitos como freio
 * falhando ou acelerador travado. Recriacao original,
 * escrita do zero em C (z88dk, +mc1000). Nenhuma ROM foi
 * baixada e nenhum codigo, texto, desenho ou som de
 * edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 47 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (faixas da
 * pista, adversario, carro e painel; a pista so e
 * redesenhada quando a curva muda), quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). Tres
 * versoes: CG6 colorida (128x192, CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * $80=$9E) e blocos SG6 (-DSG6, 64x48, $80=$60; A/S
 * global, sem misturar texto com blocos, placar em
 * letras de bloco; EMU1000 nao renderiza SG6). BSS
 * abaixo de $4000 (16 KB). Sem soma de comparacoes
 * booleanas.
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
#define C_PLAYER  1
#define C_ANT   3
#define C_DOT     1
#define C_LOOT    1
#define C_CAP    0
#define C_GREN     1
#define C_PAD     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_ANT   0
#define C_DOT     0
#define C_FRUIT   0
#define C_CAP    0
#define C_GREN     0
#define C_PAD     0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PLAYER  1
#define C_ANT   3
#define C_DOT     1
#define C_LOOT    1
#define C_CAP    1
#define C_GREN     1
#define C_PAD     3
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,4,2,1,1},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/\\";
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
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    input_down_held = 0;
    if (y1 & 0x04) {                     /* Q / joystick desce */
        input |= MOVE_DOWN;
        input_down_held = 1;
    }
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;  /* 6 */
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
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif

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
static void txt2(int y, int ysg, const char *s)
{
#ifdef SG6
    char buf[16];
    int i;
    for (i = 0; i < 15 && s[i]; i++)
        buf[i] = s[i];
    buf[i] = 0;
    mini_centered(ysg, buf);
    (void)y;
#else
    draw_small_centered(y, s);
    (void)ysg;
#endif
}
static void txt3(int y, int ysg, const char *s, const char *curto)
{
#ifdef SG6
    mini_centered(ysg, curto);
    (void)y; (void)s;
#else
    draw_small_centered(y, s);
    (void)ysg; (void)curto;
#endif
}
static void big_title(const char *s)
{
#ifdef SG6
    mini_centered(1, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 4, s, C_TXT, 2);
#endif
}
static void num_buf(char *buf, const char *pre, int v,
                    const char *post)
{
    char num[10];
    scopy(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
    scat(buf, post);
}

/* ---------------- o programa ------------------------------------
 * 3D Grand Prix: corrida de Formula 1 em primeira pessoa.
 * Largada em 18o com luz vermelha/verde, 5 voltas em
 * pista gerada, 6 marchas, giros ate 15000, velocidade
 * maxima 180, 50 galoes de combustivel, placas de curva
 * com velocidade aconselhada (rapido demais: aviso,
 * rodada ou batida -- uma vida so), tempo mudando duas
 * vezes por volta (chuva reduz o freio), boxes no trecho
 * xadrez para reabastecer e limpar defeitos (freio ou
 * acelerador travado) e ultrapassagens para subir na
 * classificacao. D no titulo escolhe a dificuldade de
 * 0 a 20, de 5 em 5 (adaptacao). */
#if defined(SG6)
#define C_GRASS 0
#define C_ROAD  1
#define C_LINE  3
#define C_CAR   3
#define C_OPP   2
#define C_DARK  3
#define C_PANEL 4
#define C_PTXT  1
#define C_SIGN  1
#elif defined(MONO)
#define C_GRASS 1
#define C_ROAD  0
#define C_LINE  1
#define C_CAR   1
#define C_OPP   1
#define C_DARK  0
#define C_PANEL 0
#define C_PTXT  1
#define C_SIGN  1
#else
#define C_GRASS 0
#define C_ROAD  1
#define C_LINE  3
#define C_CAR   3
#define C_OPP   2
#define C_DARK  3
#define C_PANEL 3
#define C_PTXT  1
#define C_SIGN  1
#endif

#define LAP_LEN 1200
#define RACE_LAPS 5

int game_state;                 /* 0 titulo 1 ajuda 2 corrida 3 fim */
unsigned int score;
int skill, start_skill;
int gear, speed, revs, fuel, lap, position, dist;
int car_x, light_timer, race_time, weather, fault;
int bend_active, bend_advice, bend_dir, bend_left, next_bend;
int opp_active, opp_gap, opp_lane, opp_speed;
int warnings, won, paused, frame_no, pit_flag;
static int prev_input, fire_prev_g, sfx_timer;
static int dist_acc, opp_acc, accel_acc, rev_hot, msg_timer;
static int old_car_x, old_opp_x, old_opp_y, old_opp_w, dash_phase;
static int hud_timer, weather_at, spin_timer;
static unsigned int rng_state;
static char msg[32];
static char msg_short[16];

static const unsigned char gear_max[6] = {30, 60, 90, 120, 150, 180};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}

static void add_score(int n)
{
    if (n > 0) {
        score += (unsigned int)n;
        if (score > 65000U)
            score = 65000U;
    }
    mirror_score();
}

static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}

static void set_msg(const char *s, const char *curto)
{
    scopy(msg, s);
    scopy(msg_short, curto);
    msg_timer = 150;
}

/* ---------------- desenho da pista ------------------------------ */

static int road_center(int y)
{
    int c = 64;
    if (bend_active)
        c += bend_dir * (150 - y) / 6;
    c -= (car_x - 64) / 5;
    return c;
}

static int road_half(int y)
{
    return 9 + (y - 44) * 43 / 106;
}

static void draw_road(void)
{
    int y, c, h;
    rect(0, 40, 128, 112, C_GRASS);
    for (y = 44; y < 150; y += 6) {
        c = road_center(y + 3);
        h = road_half(y + 3);
        rect(c - h, y, h * 2, 6, C_ROAD);
        rect(c - h, y, 2, 6, C_LINE);
        rect(c + h - 2, y, 2, 6, C_LINE);
    }
    /* arquibancadas / montanhas no horizonte */
    rect(2, 34, 30, 6, C_OPP);
    rect(96, 34, 30, 6, C_OPP);
    rect(8, 28, 18, 6, C_DARK);
    rect(102, 28, 18, 6, C_DARK);
}

static void draw_sign(void)
{
    char buf[16];
    if (!bend_active)
        return;
    rect(104, 52, 22, 20, C_SIGN);
    rect(113, 72, 4, 16, C_DARK);
    num_buf(buf, "", bend_advice, "");
#ifdef SG6
    mini_text(53, 14, buf, 3);
#else
    draw_text_xy(106, 58, buf, C_DARK, 1);
#endif
    if (bend_dir < 0)
        rect(98, 58, 6, 4, C_LINE);
    else
        rect(126, 58, 2, 4, C_LINE);
}

static void draw_pit_strip(void)
{
    int i;
    if (!pit_flag)
        return;
    for (i = 0; i < 12; i++) {
        if (i & 1)
            rect(16 + i * 8, 140, 8, 6, C_DARK);
        else
            rect(16 + i * 8, 140, 8, 6, C_LINE);
    }
}

static void draw_dashes(int erase)
{
    int i, y, c;
    unsigned char col;
    col = erase ? C_ROAD : C_LINE;
    for (i = 0; i < 6; i++) {
        y = 52 + i * 18 + dash_phase;
        if (y > 146)
            y -= 108;
        c = road_center(y);
        rect(c - 1, y, 3, 8, col);
    }
}

static void draw_car_at(int x, int y, int w, unsigned char body)
{
    int h;
    h = w * 2 / 5;
    if (h < 4) h = 4;
    rect(x - w / 2, y, w, h, body);              /* corpo */
    rect(x - w / 4, y - h / 2, w / 2, h / 2, body); /* cockpit */
    rect(x - w / 8, y - h / 2 - 3, w / 4, 4, C_LINE); /* capacete */
    rect(x - w / 2 - 3, y + h - 4, 6, 6, C_DARK);  /* rodas */
    rect(x + w / 2 - 3, y + h - 4, 6, 6, C_DARK);
    rect(x - w / 2, y - 2, w, 3, C_DARK);        /* aerofolio */
}

static void erase_car_at(int x, int y, int w)
{
    rect(x - w / 2 - 4, y - w / 5 - 6, w + 8, w * 2 / 5 + 12,
         C_ROAD);
}

static int opp_screen_x(void)
{
    return road_center(100) + opp_lane;
}

static int opp_screen_y(void)
{
    int g = opp_gap;
    if (g > 200) g = 200;
    return 138 - g * 70 / 200;
}

static int opp_screen_w(void)
{
    int g = opp_gap;
    if (g > 200) g = 200;
    return 38 - g * 30 / 200;
}

static void draw_hud(void)
{
    char buf[32];
    char num[10];
    rect(0, 152, 128, 40, C_PANEL);
#ifdef SG6
    num_buf(buf, "POS", position, " V");
    num_to_str(num, lap); scat(buf, num); scat(buf, " M");
    num_to_str(num, gear); scat(buf, num);
    mini_centered(40, buf);
    num_buf(buf, "VEL", speed, " COMB");
    num_to_str(num, fuel / 10); scat(buf, num);
    mini_centered(44, buf);
#else
    num_buf(buf, "POS ", position, "  VOLTA ");
    num_to_str(num, lap); scat(buf, num); scat(buf, "/5");
    draw_text_xy((128 - slen(buf) * 4) / 2, 154, buf, C_PTXT, 1);
    num_buf(buf, "VEL ", speed, "  MARCHA ");
    num_to_str(num, gear); scat(buf, num);
    draw_text_xy((128 - slen(buf) * 4) / 2, 164, buf, C_PTXT, 1);
    num_buf(buf, "GIROS ", revs / 100, "00 COMB ");
    num_to_str(num, fuel / 10); scat(buf, num);
    draw_text_xy((128 - slen(buf) * 4) / 2, 174, buf, C_PTXT, 1);
    num_buf(buf, "PONTOS ", (int)score, "");
    if (weather == 2) scat(buf, " CHUVA");
    else if (weather == 1) scat(buf, " NUBLADO");
    else scat(buf, " SOL");
    draw_text_xy((128 - slen(buf) * 4) / 2, 184, buf, C_PTXT, 1);
#endif
}

static void draw_msg(void)
{
    rect(0, 0, 128, 14, C_BG);
    if (msg_timer > 0)
        txt3(3, 0, msg, msg_short);
    else if (light_timer > 0)
        txt3(3, 0, "LUZ VERMELHA - ESPERE", "LUZ VERMELHA");
    else if (bend_active) {
        char buf[32];
        num_buf(buf, "CURVA - MAX ", bend_advice, "");
        txt3(3, 0, buf, "CURVA");
    } else if (pit_flag)
        txt3(3, 0, "BOXES - PARE NO XADREZ", "BOXES");
}

static void draw_scene(void)
{
    clear_screen();
    draw_road();
    draw_sign();
    draw_pit_strip();
    draw_dashes(0);
    if (opp_active)
        draw_car_at(opp_screen_x(), opp_screen_y(),
                    opp_screen_w(), C_OPP);
    draw_car_at(car_x, 122, 40, C_CAR);
    old_car_x = car_x;
    old_opp_x = opp_screen_x();
    old_opp_y = opp_screen_y();
    old_opp_w = opp_screen_w();
    draw_hud();
    draw_msg();
}

/* ---------------- telas de texto -------------------------------- */

static void draw_footer(const char *s, const char *curto)
{
#ifdef SG6
    rect(0, 178, 128, 14, C_BG);
    mini_centered(44, curto);
    (void)s;
#else
    draw_small_centered(182, s);
    (void)curto;
#endif
}

static void draw_title_scene(void)
{
    rect(0, 124, 128, 28, C_GRASS);
    rect(14, 138, 100, 14, C_ROAD);
    rect(14, 138, 100, 2, C_LINE);
#ifdef MONO
    draw_car_at(64, 112, 44, 0);
#else
    draw_car_at(64, 112, 44, C_CAR);
#endif
}

static void draw_title(void)
{
    char buf[32];
    clear_screen();
    big_title("3D GRAND");
#ifdef SG6
    mini_centered(5, "PRIX");
#else
    draw_line(1, "PRIX", C_TXT);
#endif
    car_x = 64;
    bend_active = 0;
    pit_flag = 0;
    draw_title_scene();
    txt3(52, 9, "5 VOLTAS - 18 CARROS", "5 VOLTAS");
    txt3(62, 13, "6 MARCHAS - MAX 180", "6 MARCHAS");
    num_buf(buf, "NIVEL ", start_skill, " - D MUDA");
    txt2(74, 17, buf);
    txt3(86, 21, "M COMECA NO TECLADO", "M TECLADO");
    txt3(96, 25, "FOGO COMECA NO JOYSTICK", "FOGO JOYSTICK");
#ifndef SG6
    txt2(106, 30, "H AJUDA");
#endif
#ifdef SG6
    rect(0, 158, 128, 34, C_BG);
    mini_centered(40, "PREPARADO POR");
    mini_centered(44, "MARCELO C SILVA");
#elif defined(MONO)
    rect(0, 152, 128, 40, C_BG);
    draw_text_xy(38, 162, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 172, "MARCELO COELHO SILVA", 0, 1);
#else
    rect(0, 152, 128, 40, C_BG);
    txt2(162, 40, "PREPARADO POR");
    txt3(172, 44, "MARCELO COELHO SILVA", "MARCELO C SILVA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt3(40, 8, "ESPERE A LUZ VERDE", "LUZ VERDE");
    txt3(56, 12, "7 ACELERA 6 FREIA", "7 ACEL 6 FREIA");
    txt3(72, 16, "5/8 DIRECAO M MARCHA", "5/8 DIR M MARCHA");
    txt3(88, 20, "GIROS ATE 15000", "GIROS 15000");
    txt3(104, 24, "PLACA AVISA A CURVA", "PLACA DA CURVA");
    txt3(120, 28, "PARE NO XADREZ - BOXES", "BOXES NO XADREZ");
    txt3(136, 32, "CHUVA PIORA O FREIO", "CHUVA - FREIO");
    txt3(156, 38, "ENTER PAUSA X TITULO", "ENTER PAUSA X SAI");
}

/* ---------------- corrida --------------------------------------- */

static void spawn_opp(void)
{
    opp_active = 1;
    opp_gap = 190;
    opp_lane = (int)(rnd() % 41) - 20;
    opp_speed = 75 + lap * 8 + skill + (int)(rnd() % 25);
    if (opp_speed > 165)
        opp_speed = 165;
}

static void start_game(void)
{
    game_state = 2;
    score = 0;
    mirror_score();
    skill = start_skill;
    gear = 1;
    speed = 0;
    revs = 3000;
    fuel = 500;
    lap = 1;
    position = 18;
    dist = 0;
    car_x = 64;
    light_timer = 90;
    race_time = 0;
    weather = 0;
    fault = 0;
    bend_active = 0;
    bend_advice = 0;
    bend_dir = 1;
    bend_left = 0;
    next_bend = 320;
    warnings = 0;
    won = 0;
    paused = 0;
    pit_flag = 1;
    dist_acc = 0;
    opp_acc = 0;
    accel_acc = 0;
    rev_hot = 0;
    msg_timer = 0;
    spin_timer = 0;
    hud_timer = 0;
    weather_at = 500;
    dash_phase = 0;
    rng_state = (unsigned int)(0xACE1U + frame_no * 257U);
    spawn_opp();
    opp_gap = 120;
    scopy(msg, "");
    scopy(msg_short, "");
    draw_scene();
}

static void end_game(int venceu, const char *why,
                     const char *curto)
{
    char buf[32];
    game_state = 3;
    won = venceu;
    if (venceu) {
        add_score((19 - position) * 200);
        add_score(fuel / 10 * 5);
    }
    clear_screen();
    big_title(venceu ? "CHEGADA" : "FIM");
    txt3(56, 12, why, curto);
    num_buf(buf, "POSICAO FINAL ", position, "");
    txt3(76, 18, buf, buf);
    num_buf(buf, "VOLTA ", lap, " DE 5");
    txt3(92, 22, buf, buf);
    num_buf(buf, "PONTOS ", (int)score, "");
    txt3(108, 26, buf, buf);
    car_x = 64;
    bend_active = 0;
    pit_flag = 0;
    draw_title_scene();
    draw_footer("M/FOGO DE NOVO - X TITULO", "M DE NOVO X SAI");
    if (venceu)
        sfx_fanfare();
    else
        sfx_doom();
}

static void to_title(void)
{
    game_state = 0;
    paused = 0;
    draw_title();
}

static void crash(const char *why, const char *curto)
{
    end_game(0, why, curto);
}

static void update_race(int input, int fire_edge)
{
    int old_msg_timer;
    race_time++;
    old_msg_timer = msg_timer;
    if (msg_timer > 0)
        msg_timer--;

    if (light_timer > 0) {
        light_timer--;
        if (light_timer == 0) {
            set_msg("LUZ VERDE - VAI", "LUZ VERDE");
            blip(96);
            draw_msg();
        }
        if ((frame_no & 15) == 0)
            draw_hud();
        return;
    }

    if (spin_timer > 0) {
        spin_timer--;
        speed = 0;
        if ((frame_no & 7) == 0) {
            erase_car_at(old_car_x, 122, 40);
            draw_car_at(car_x, 122, 40,
                        (spin_timer & 8) ? C_OPP : C_CAR);
            old_car_x = car_x;
        }
        if (spin_timer == 0) {
            gear = 1;
            draw_scene();
        }
        return;
    }

    /* direcao */
    if (input & MOVE_LEFT) {
        car_x -= 2;
        if (car_x < 12) car_x = 12;
    }
    if (input & MOVE_RIGHT) {
        car_x += 2;
        if (car_x > 116) car_x = 116;
    }

    /* marcha: fogo sobe; reduz sozinho se cair demais */
    if (fire_edge && gear < 6) {
        gear++;
        blip(160 - gear * 12);
    }
    if (gear > 1 && speed < gear_max[gear - 2] - 25)
        gear--;

    /* acelerador / freio */
    if ((input & MOVE_UP) || fault == 2) {
        if (fuel > 0) {
            accel_acc += 6;
            if (gear >= 5)
                accel_acc -= 2;
            while (accel_acc >= 4) {
                accel_acc -= 4;
                if (speed < gear_max[gear - 1])
                    speed++;
            }
            if ((frame_no & 15) == 0 && fuel > 0)
                fuel--;
        }
    } else if (input & MOVE_DOWN) {
        int brake = 3;
        if (weather == 2)
            brake = 2;
        if (fault == 1)
            brake = 1;
        speed -= brake;
        if (speed < 0)
            speed = 0;
    } else if ((frame_no & 3) == 0 && speed > 0) {
        speed--;
    }

    /* fora da pista desacelera */
    if (car_x < 24 || car_x > 104) {
        if (speed > 40 && (frame_no & 1) == 0)
            speed--;
    }

    /* giros */
    revs = 3000 + speed * 40 / gear * 10; /* sem overflow */
    if (revs > 15000)
        revs = 15000;
    if (revs >= 14800 && (input & MOVE_UP)) {
        rev_hot++;
        if (rev_hot > 150) {
            crash("MOTOR ESTOUROU", "MOTOR QUEBROU");
            return;
        }
    } else if (rev_hot > 0) {
        rev_hot--;
    }

    /* avanco */
    dist_acc += speed;
    while (dist_acc >= 90) {
        dist_acc -= 90;
        dist++;
        if (bend_active && bend_left > 0)
            bend_left--;
    }

    /* clima duas vezes por volta */
    if (dist >= weather_at) {
        weather_at += 600;
        weather = (int)(rnd() % 3);
        if (weather == 2)
            set_msg("CHUVA - FREIO FRACO", "CHUVA");
        else if (weather == 1)
            set_msg("TEMPO NUBLADO", "NUBLADO");
        else
            set_msg("SOL NA PISTA", "SOL");
        draw_msg();
    }

    /* curva */
    if (!bend_active && dist >= next_bend && dist < LAP_LEN - 160) {
        bend_active = 1;
        bend_left = 130;
        bend_dir = (rnd() & 1) ? 1 : -1;
        bend_advice = 60 + (int)(rnd() % 3) * 30 - skill / 2;
        if (bend_advice < 50)
            bend_advice = 50;
        draw_road();
        draw_sign();
        draw_pit_strip();
        draw_msg();
        blip(220);
    }
    if (bend_active) {
        int tol = 30;
        if (weather == 2)
            tol = 15;
        if (speed > bend_advice + tol + 25) {
            crash("BATIDA NA CURVA", "BATIDA");
            return;
        }
        if (speed > bend_advice + tol && bend_left < 90) {
            warnings++;
            if (warnings >= 3) {
                crash("RODOU E BATEU", "BATIDA");
                return;
            }
            set_msg("AVISO - RODOU NA CURVA", "RODOU");
            spin_timer = 60;
            speed = 0;
            bend_active = 0;
            next_bend = dist + 340;
            draw_msg();
            return;
        }
        if (bend_left <= 0) {
            bend_active = 0;
            next_bend = dist + 300 + (int)(rnd() % 120);
            add_score(25);
            draw_road();
            draw_pit_strip();
            draw_msg();
        }
    }

    /* boxes: trecho xadrez perto do fim da volta */
    {
        int was_pit = pit_flag;
        pit_flag = 0;
        if (dist > LAP_LEN - 170)
            pit_flag = 1;
        if (pit_flag != was_pit) {
            draw_road();
            draw_sign();
            draw_pit_strip();
            draw_msg();
        }
        if (pit_flag && speed == 0 && lap >= 1 && dist > 200) {
            if (fuel < 500 || fault != 0) {
                fuel = 500;
                fault = 0;
                set_msg("BOXES - TANQUE CHEIO", "BOXES OK");
                sfx_ok();
                draw_msg();
            }
        }
    }

    /* defeito aleatorio a partir da volta 2 */
    if (fault == 0 && lap >= 2 && (rnd() % 4000) == 0) {
        fault = 1 + (int)(rnd() % 2);
        if (fault == 1)
            set_msg("DEFEITO - FREIO FRACO", "FREIO FRACO");
        else
            set_msg("DEFEITO - ACELERADOR TRAVADO",
                    "ACELERADOR");
        draw_msg();
    }

    /* adversario */
    if (opp_active) {
        opp_acc += opp_speed - speed;
        while (opp_acc >= 90) {
            opp_acc -= 90;
            opp_gap++;
        }
        while (opp_acc <= -90) {
            opp_acc += 90;
            opp_gap--;
        }
        if (opp_gap > 260) {
            /* escapou: outro a frente */
            spawn_opp();
        } else if (opp_gap <= 0) {
            int dx = car_x - (64 + opp_lane);
            if (dx < 0) dx = -dx;
            if (dx < 22) {
                if (speed - opp_speed > 45) {
                    crash("BATIDA NO CARRO A FRENTE",
                          "BATIDA");
                    return;
                }
                set_msg("TOQUE - RODOU", "TOQUE");
                spin_timer = 60;
                speed = 0;
                if (position < 18)
                    position++;
                spawn_opp();
                draw_msg();
                return;
            }
            if (position > 1) {
                position--;
                add_score(100);
                set_msg("ULTRAPASSAGEM", "PASSOU");
                blip(128);
            }
            spawn_opp();
            draw_msg();
        }
    }

    /* volta / chegada */
    if (dist >= LAP_LEN) {
        dist -= LAP_LEN;
        lap++;
        next_bend = 320;
        weather_at = 500;
        bend_active = 0;
        if (lap > RACE_LAPS) {
            lap = RACE_LAPS;
            end_game(1, "VOCE COMPLETOU A CORRIDA",
                     "COMPLETOU");
            return;
        }
        add_score(250);
        set_msg("NOVA VOLTA", "NOVA VOLTA");
        draw_scene();
        return;
    }

    if (fuel <= 0 && speed == 0 && !pit_flag) {
        crash("SEM COMBUSTIVEL", "SEM COMBUSTIVEL");
        return;
    }

    /* desenho incremental: faixas, adversario, carro, painel */
    draw_dashes(1);
    dash_phase = (dist >> 2) % 18;
    erase_car_at(old_opp_x, old_opp_y, old_opp_w);
    erase_car_at(old_car_x, 122, 40);
    draw_dashes(0);
    draw_pit_strip();
    if (opp_active)
        draw_car_at(opp_screen_x(), opp_screen_y(),
                    opp_screen_w(), C_OPP);
    draw_car_at(car_x, 122, 40, C_CAR);
    old_car_x = car_x;
    old_opp_x = opp_screen_x();
    old_opp_y = opp_screen_y();
    old_opp_w = opp_screen_w();

    hud_timer++;
    if (hud_timer >= 10) {
        hud_timer = 0;
        draw_hud();
        if (old_msg_timer > 0 && msg_timer == 0)
            draw_msg();
    }
    /* som do motor */
    if ((frame_no & 7) == 0 && speed > 0 && sfx_timer == 0)
        ay_tone(1, 500 - revs / 40, 4);
    if (speed == 0)
        ay_tone(1, 0, 0);
}

static void redraw_state(void)
{
    if (game_state == 2)
        draw_scene();
}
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
    score = 0;
    skill = 0;
    start_skill = 0;
    gear = 1;
    speed = 0;
    revs = 0;
    fuel = 500;
    lap = 1;
    position = 18;
    dist = 0;
    car_x = 64;
    light_timer = 0;
    race_time = 0;
    weather = 0;
    fault = 0;
    bend_active = 0;
    bend_advice = 0;
    bend_dir = 1;
    bend_left = 0;
    next_bend = 320;
    opp_active = 0;
    opp_gap = 0;
    opp_lane = 0;
    opp_speed = 0;
    warnings = 0;
    won = 0;
    paused = 0;
    frame_no = 0;
    pit_flag = 0;
    prev_input = 0;
    fire_prev_g = 0;
    sfx_timer = 0;
    rng_state = 0xACE1U;
    scopy(msg, "");
    scopy(msg_short, "");
    control_joystick_mode = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);
#elif defined(MONO)
    z80_outp(0x80, 0x9E);
#else
    z80_outp(0x80, 0x98);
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
        int input, fire_held, fire_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (!paused)
            frame_no++;
        if (sfx_timer > 0) {
            sfx_timer--;
            if (sfx_timer == 0) {
                ay_tone(0, 0, 0);
                ay_noise(16, 0);
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_skill += 5;
                if (start_skill > 20)
                    start_skill = 0;
                draw_title();
                blip(192);
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_game();
                fire_prev_g = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'X' && !control_joystick_mode) {
                ay_tone(1, 0, 0);
                to_title();
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused)
                    txt2(90, 22, "PAUSA");
                else
                    redraw_state();
            } else if (!paused) {
                update_race(input, fire_edge);
            }
        } else if (game_state == 3) {
            ay_tone(1, 0, 0);
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'))) {
                start_game();
                fire_prev_g = 1;
            }
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
