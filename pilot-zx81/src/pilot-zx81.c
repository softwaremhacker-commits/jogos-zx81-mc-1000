/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 52
 * era SENSIBLE SOCCER, mas nao se confirmou edicao
 * ZX81 dele em descricoes publicas: Sensible Soccer
 * (Sensible Software, 1992) consta para Amiga, Atari
 * ST, MS-DOS e consoles de 16 bits, sem ZX81 nem
 * outro micro de 8 bits nas listas de plataformas.
 * O primeiro substituto cogitado, Star Soccer, ja
 * estava reservado por outro pedido da sequencia 52
 * (pasta star-soccer existente, ao lado de
 * soccer-zx81, battle-of-britain e tyrant-of-athens),
 * por isso esta conversao e de outro classico ZX81
 * confirmado e ainda nao convertido no conjunto
 * (conferido contra os slugs do repositorio e as
 * pastas da sequencia 52, sem repetir os 204
 * anteriores nem os outros pedidos da sequencia 52
 * -- Match Day, Emlyn Hughes International Soccer e
 * Kick Off): PILOT.
 *
 * PILOT ZX81 -> CCE MC-1000
 * -------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Pilot (Hewson Consultants, inicio dos anos 1980),
 * simulador de voo em BASIC para o ZX81, lancado
 * pouco depois do Flight Simulation da Psion: voo
 * noturno de aviao leve guiado por instrumentos
 * (horizonte artificial, ILS, ADF para o farol,
 * velocidade, altitude, rumo e combustivel), com
 * inclinacao, subida e descida, leme rudimentar,
 * trem de pouso e flaps que causam dano se baixados
 * rapido demais, e uma cordilheira de morros que a
 * noite nao se ve -- so se sente ao bater nela.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000). Nenhuma ROM foi baixada e nenhum codigo,
 * texto, desenho ou som de edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 52 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (horizonte,
 * luzes da pista e instrumentos), quem comeca escolhe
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
int key_thr_up, key_thr_dn;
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
    key_thr_up = 0; key_thr_dn = 0;
    if (!control_joystick_mode) {
        if (scan_line(0xFE) & 0x04) key_thr_up = 1;  /* P acelera */
        if (scan_line(0x7F) & 0x02) key_thr_dn = 1;  /* O reduz */
    }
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



/* ---------------- o jogo ----------------------------------------
 * PILOT: voo noturno por instrumentos ate pousar na
 * pista leste-oeste (rumo 270). Comeca a 9 milhas, a
 * 2000 pes, com uma cordilheira invisivel de 1650 pes
 * entre voce e a pista (com um vale estreito no
 * alinhamento). Horizonte artificial, ILS (lateral e
 * rampa), ADF p/ o farol da pista, velocidade,
 * altitude, rumo, DME e combustivel no painel. Trem
 * e flap baixados rapido demais danificam; abaixo da
 * velocidade de estol o nariz cai. Pouso bom: trem
 * baixado, asas niveladas, velocidade baixa e razao
 * de descida suave sobre a pista. D no titulo escolhe
 * o nivel de 0 a 20 de 5 em 5 (vento cruzado e menos
 * combustivel -- adaptacao declarada). */
#if defined(SG6)
#define C_SKY    4
#define C_GND    2
#define C_HOR    1
#define C_LIGHT  1
#define C_PANEL  4
#define C_PTXT   1
#define C_WARN   3
#define C_NEEDLE 3
#elif defined(MONO)
#define C_SKY    1
#define C_GND    0
#define C_HOR    0
#define C_LIGHT  0
#define C_PANEL  0
#define C_PTXT   1
#define C_WARN   0
#define C_NEEDLE 0
#else
#define C_SKY    2
#define C_GND    0
#define C_HOR    1
#define C_LIGHT  1
#define C_PANEL  3
#define C_PTXT   1
#define C_WARN   3
#define C_NEEDLE 3
#endif

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int altitude, speed, heading, pos_x, pos_y, fuel;
int gear_down, flap_down, throttle, bank, pitch;
int landed, won, paused, frame_no, damage, distance, vspeed;
static int pos_x_acc, pos_y_acc, alt_acc, wind_acc;
static int sfx_timer, msg_timer, panel_timer;
int joy_charge;
static int prev_hor_y, prev_bank_draw;
static int light_x[8], light_y[8], n_lights;
static unsigned int rng_state;
static char msg[32];
static char msg_short[16];

/* seno x100 a cada 10 graus */
static const signed char sin10[36] = {
    0,17,34,50,64,77,87,94,98,100,98,94,87,77,64,50,34,17,
    0,-17,-34,-50,-64,-77,-87,-94,-98,-100,-98,-94,-87,-77,
    -64,-50,-34,-17
};
static int sin_deg(int deg)
{
    int idx;
    while (deg < 0) deg += 360;
    while (deg >= 360) deg -= 360;
    idx = deg / 10;
    return sin10[idx];
}
static int cos_deg(int deg) { return sin_deg(deg + 90); }
static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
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
        if (score > 65000U) score = 65000U;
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
    msg_timer = 180;
}
static int stall_speed(void) { return flap_down ? 60 : 70; }
static int in_hills(void)
{
    return pos_x > 300 && pos_x < 460
        && (pos_y < -70 || pos_y > 70);
}

/* desenho incremental do para-brisa noturno */
static void draw_stars_band(int y0, int y1)
{
    int i, x, y;
    for (i = 0; i < 40; i++) {
        x = (i * 37 + 11) % 128;
        y = (i * 23 + 5) % 104;
        if (y >= y0 && y < y1)
            rect(x, y, 1, 1, C_LIGHT);
    }
}
static int horizon_y(void)
{
    return clampi(58 + pitch * 9, 18, 100);
}
static void draw_horizon(int erase)
{
    int hy = erase ? prev_hor_y : horizon_y();
    int bk = erase ? prev_bank_draw : bank;
    int x;
    unsigned char c = erase ? C_SKY : C_HOR;
    for (x = 0; x < 128; x += 4) {
        int y = hy + (x - 64) * bk / 16;
        if (y >= 14 && y < 112)
            rect(x, y, 4, 2, c);
    }
    if (!erase) {
        /* solo abaixo do horizonte */
        rect(0, hy + 14, 128, 112 - hy - 14 > 0
             ? 112 - hy - 14 : 0, C_GND);
        prev_hor_y = hy;
        prev_bank_draw = bk;
    }
}
static void erase_lights(void)
{
    int i;
    for (i = 0; i < n_lights; i++)
        rect(light_x[i], light_y[i], 3, 2, C_SKY);
    n_lights = 0;
}
static void draw_runway_lights(void)
{
    int i, cx, cy, spread;
    erase_lights();
    if (pos_x > 520 || pos_x < -260)
        return;
    if (iabs(heading - 270) > 60 && iabs(heading - 90) > 60)
        return;
    cx = clampi(64 - pos_y / 3, 8, 112);
    cy = clampi(104 - altitude / 28, 62, 106);
    spread = clampi(300 - pos_x / 2, 30, 118);
    for (i = 0; i < 4; i++) {
        int t = i * spread / 4;
        int y = cy + i * 3;
        light_x[n_lights] = cx - t / 2;
        light_y[n_lights] = y;
        n_lights++;
        light_x[n_lights] = cx + t / 2;
        light_y[n_lights] = y;
        n_lights++;
    }
    for (i = 0; i < n_lights; i++)
        rect(light_x[i], light_y[i], 3, 2, C_LIGHT);
}

#ifndef SG6
/* texto pequeno rapido: faixas por linha do glifo */
static void fast_text(int x, int y, const char *s,
                      unsigned char c)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++) {
            col = 0;
            while (col < 3) {
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (col == 0 ? 4
                                       : col == 1 ? 2 : 1)))
                        col++;
                    rect(x + start, y + r, col - start, 1, c);
                } else {
                    col++;
                }
            }
        }
        x += 4;
    }
}
#endif
static void draw_panel(void)
{
    char buf[40];
    char num[10];
    int glide, lat;
    /* incremental: apaga so as faixas de texto e o ILS */
    rect(0, 114, 94, 62, C_PANEL);
    rect(94, 114, 34, 34, C_PANEL);
    rect(0, 178, 128, 14, C_PANEL);
    /* ILS: caixa com agulhas lateral e de rampa */
    rect(96, 118, 26, 26, C_SKY);
    rect(108, 118, 2, 26, C_PTXT);
    rect(96, 130, 26, 2, C_PTXT);
    lat = clampi(pos_y / 12, -11, 11);
    glide = altitude - (pos_x > 0 ? pos_x * 2 : 0);
    glide = clampi(glide / 60, -11, 11);
    rect(108 + lat, 119, 2, 24, C_NEEDLE);
    rect(97, 130 - glide, 24, 2, C_NEEDLE);
#ifdef SG6
    num_buf(buf, "ALT", altitude, " V");
    num_to_str(num, speed); scat(buf, num);
    mini_text(2, 29, buf, C_PTXT);
    num_buf(buf, "R", heading, " D");
    num_to_str(num, distance); scat(buf, num);
    mini_text(2, 33, buf, C_PTXT);
    num_buf(buf, "C", fuel, gear_down ? " TREM" : "");
    if (flap_down) scat(buf, " FLAP");
    mini_text(2, 37, buf, C_PTXT);
    if (speed < stall_speed())
        mini_text(2, 41, "ESTOL", C_WARN);
    else if (in_hills() && altitude < 1850)
        mini_text(2, 41, "MORROS", C_WARN);
#else
    num_buf(buf, "ALT ", altitude, " VEL ");
    num_to_str(num, speed); scat(buf, num);
    fast_text(4, 118, buf, C_PTXT);
    num_buf(buf, "RUMO ", heading, " DME ");
    num_to_str(num, distance); scat(buf, num);
    scat(buf, "/10");
    fast_text(4, 130, buf, C_PTXT);
    num_buf(buf, "COMB ", fuel, gear_down ? " TREM" : "");
    if (flap_down) scat(buf, " FLAP");
    fast_text(4, 142, buf, C_PTXT);
    num_buf(buf, "RAZAO ", vspeed, "");
    fast_text(4, 154, buf, C_PTXT);
    if (speed < stall_speed())
        fast_text(4, 166, "ESTOL", C_WARN);
    else if (in_hills() && altitude < 1850)
        fast_text(4, 166, "MORROS A FRENTE", C_WARN);
    else if (fuel <= 0)
        fast_text(4, 166, "SEM COMBUSTIVEL", C_WARN);
#endif
    /* barra de combustivel */
    rect(4, 180, 60, 5, C_SKY);
    if (fuel > 0)
        rect(4, 180, clampi(fuel * 60 / 100, 0, 60), 5,
             C_LIGHT);
    num_buf(buf, "PTS ", (int)score, "");
#ifdef SG6
    mini_text(40, 41, buf, C_PTXT);
#else
    fast_text(76, 180, buf, C_PTXT);
#endif
}
static void draw_msg(void)
{
    rect(0, 0, 128, 14, C_SKY);
    if (msg_timer > 0)
        txt3(4, 0, msg, msg_short);
    else
        txt3(4, 0, "POUSE NO RUMO 270", "RUMO 270");
}
static void draw_scene(void)
{
    clear_screen();
    rect(0, 0, 128, 112, C_SKY);
    draw_stars_band(0, 112);
    n_lights = 0;
    draw_horizon(0);
    draw_runway_lights();
    rect(0, 112, 128, 80, C_PANEL);
    draw_panel();
    draw_msg();
}

/* ---------------- telas de texto -------------------------------- */

static void draw_title_scene(void)
{
    int i;
#ifdef SG6
    rect(0, 112, 128, 40, C_SKY);
#else
    rect(0, 104, 128, 48, C_SKY);
#endif
    draw_stars_band(104, 112);
    rect(0, 138, 128, 14, C_GND);
    for (i = 0; i < 6; i++) {
        rect(14 + i * 18, 134 - i, 3, 2, C_LIGHT);
        rect(110 - i * 18, 134 - i, 3, 2, C_LIGHT);
    }
    /* aviao visto de frente */
    rect(52, 120, 24, 3, C_HOR);
    rect(62, 114, 4, 12, C_HOR);
    rect(58, 126, 12, 2, C_HOR);
}
static void draw_title(void)
{
    char buf[40];
    clear_screen();
    big_title("PILOT");
    txt3(38, 9, "VOO NOTURNO POR", "VOO NOTURNO");
    txt3(50, 13, "INSTRUMENTOS", "INSTRUMENTOS");
    num_buf(buf, "NIVEL ", start_skill, " - D MUDA");
    txt2(62, 17, buf);
    txt3(74, 21, "M COMECA NO TECLADO", "M TECLADO");
    txt3(84, 25, "FOGO COMECA NO JOYSTICK", "FOGO JOYSTICK");
#ifndef SG6
    txt2(96, 30, "H AJUDA");
#endif
    draw_title_scene();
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
    txt3(40, 8, "5 8 INCLINAM 7 DESCE", "5 8 INCLINA");
    txt3(56, 12, "6 SOBE P O MOTOR", "6 SOBE P O MOTOR");
    txt3(72, 16, "G TREM F FLAP", "G TREM F FLAP");
    txt3(88, 20, "MORROS INVISIVEIS", "MORROS OCULTOS");
    txt3(104, 24, "VALE NO ALINHAMENTO", "VALE NO CENTRO");
    txt3(120, 28, "ILS NO PAINEL", "ILS NO PAINEL");
    txt3(136, 32, "POUSE SUAVE E DEVAGAR", "POUSE SUAVE");
    txt3(156, 38, "ENTER PAUSA X TITULO", "ENTER PAUSA X SAI");
}

/* ---------------- voo ------------------------------------------- */

static void start_game(void)
{
    score = 0;
    mirror_score();
    skill = start_skill;
    pos_x = 900;
    pos_y = (int)(rnd() % 81) - 40;
    pos_x_acc = 0; pos_y_acc = 0; alt_acc = 0; wind_acc = 0;
    altitude = 2000;
    speed = 95;
    heading = 270;
    throttle = 5;
    bank = 0; pitch = 0;
    gear_down = 0; flap_down = 0;
    fuel = 100 - skill;
    damage = 0;
    landed = 0; won = 0; paused = 0;
    vspeed = 0;
    distance = 90;
    joy_charge = 0;
    set_msg("APROXIMACAO FINAL", "APROXIMACAO");
    game_state = 2;
    draw_scene();
}
static void end_game(int venceu, const char *why,
                     const char *curto)
{
    char buf[40];
    won = venceu;
    game_state = 3;
    clear_screen();
    draw_line(0, venceu ? "POUSOU" : "FIM DE JOGO", C_TXT);
    txt3(44, 10, why, curto);
    num_buf(buf, "PTS ", (int)score, "");
    txt2(64, 16, buf);
    num_buf(buf, "COMB ", fuel, " DANO ");
    {
        char num[10];
        num_to_str(num, damage);
        scat(buf, num);
    }
    txt2(80, 21, buf);
    txt3(104, 27, "M OU FOGO JOGA DE NOVO", "M JOGA DE NOVO");
    txt3(120, 32, "X VOLTA AO TITULO", "X TITULO");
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
static void toggle_gear(void)
{
    gear_down = gear_down ? 0 : 1;
    if (gear_down && speed > 110) {
        damage += 40;
        set_msg("TREM DANIFICADO", "DANO NO TREM");
        sfx_bad();
    } else {
        set_msg(gear_down ? "TREM BAIXADO" : "TREM RECOLHIDO",
                gear_down ? "TREM BAIXADO" : "TREM RECOLHIDO");
        blip(192);
    }
    draw_msg();
    draw_panel();
}
static void toggle_flap(void)
{
    flap_down = flap_down ? 0 : 1;
    if (flap_down && speed > 95) {
        damage += 40;
        set_msg("FLAP DANIFICADO", "DANO NO FLAP");
        sfx_bad();
    } else {
        set_msg(flap_down ? "FLAP BAIXADO" : "FLAP RECOLHIDO",
                flap_down ? "FLAP BAIXADO" : "FLAP RECOLHIDO");
        blip(160);
    }
    draw_msg();
    draw_panel();
}
static void update_game(int input, int fire_held)
{
    int target, step;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) draw_msg();
    }
    /* inclinacao e arfagem (manche: 7 desce, 6 sobe) */
    if (input & MOVE_LEFT) bank = -2;
    else if (input & MOVE_RIGHT) bank = 2;
    else if (bank > 0) bank--;
    else if (bank < 0) bank++;
    if (input & MOVE_UP) pitch = -2;
    else if (input & MOVE_DOWN) pitch = 2;
    else if (pitch > 0) pitch--;
    else if (pitch < 0) pitch++;
    if (speed < stall_speed())
        pitch = -2;                     /* estol: nariz cai */
    heading += bank;
    while (heading < 0) heading += 360;
    while (heading >= 360) heading -= 360;
    /* motor */
    if (!control_joystick_mode) {
        if (key_thr_up && throttle < 10 && (frame_no % 4) == 0)
            throttle++;
        if (key_thr_dn && throttle > 0 && (frame_no % 4) == 0)
            throttle--;
    } else {
        /* joystick: toque no fogo = trem, segurar = flap;
         * motor segue o rumo vertical nao -- use cima/baixo
         * p/ arfagem e o fogo; motor automatico de cruzeiro
         * ajustado pela arfagem (adaptacao) */
        if (fire_held) {
            if (joy_charge < 99) joy_charge++;
        } else if (joy_charge > 0) {
            if (joy_charge >= 12) toggle_flap();
            else toggle_gear();
            joy_charge = 0;
            if (game_state != 2) return;
        }
        if ((frame_no % 6) == 0) {
            if (pitch > 0 && throttle < 8) throttle++;
            if (pitch < 0 && throttle > 2) throttle--;
        }
    }
    if (fuel <= 0) {
        fuel = 0;
        throttle = 0;
    } else if ((frame_no % 45) == 0) {
        fuel -= 1 + throttle / 5;
        if (fuel < 0) fuel = 0;
    }
    /* velocidade tende ao alvo do motor */
    target = 45 + throttle * 9 - pitch * 6
        - (gear_down ? 5 : 0) - (flap_down ? 8 : 0);
    if (speed < target) speed++;
    else if (speed > target) speed--;
    if (speed > 160) speed = 160;
    if (speed < 30) speed = 30;
    /* razao e altitude */
    vspeed = pitch * 220;
    if (speed < stall_speed()) vspeed -= 500;
    alt_acc += vspeed;
    while (alt_acc >= 60) { altitude += 1; alt_acc -= 60; }
    while (alt_acc <= -60) { altitude -= 1; alt_acc += 60; }
    if (altitude > 4000) altitude = 4000;
    /* deslocamento no mapa (tempo acelerado) */
    step = speed;
    pos_x_acc += sin_deg(heading) * step;
    pos_y_acc += -cos_deg(heading) * step;
    while (pos_x_acc >= 3000) { pos_x++; pos_x_acc -= 3000; }
    while (pos_x_acc <= -3000) { pos_x--; pos_x_acc += 3000; }
    while (pos_y_acc >= 3000) { pos_y++; pos_y_acc -= 3000; }
    while (pos_y_acc <= -3000) { pos_y--; pos_y_acc += 3000; }
    /* vento cruzado do nivel */
    wind_acc += skill;
    while (wind_acc >= 60) { pos_y++; wind_acc -= 60; }
    distance = (iabs(pos_x) + iabs(pos_y)) / 10;
    if (damage >= 100) {
        crash("AVIAO DANIFICADO", "DANIFICADO");
        return;
    }
    /* morros invisiveis */
    if (in_hills() && altitude <= 1650) {
        crash("BATEU NOS MORROS", "MORROS");
        return;
    }
    /* contato com o solo */
    if (altitude <= 0) {
        int on_strip = pos_x <= 30 && pos_x >= -230
            && pos_y >= -28 && pos_y <= 28;
        int aligned = (heading >= 245 && heading <= 295)
            || (heading >= 65 && heading <= 115);
        altitude = 0;
        if (!on_strip) {
            crash("POUSO FORA DA PISTA", "FORA DA PISTA");
            return;
        }
        if (!gear_down) {
            crash("POUSO SEM TREM", "SEM TREM");
            return;
        }
        if (!aligned || bank != 0) {
            crash("POUSO DESALINHADO", "DESALINHADO");
            return;
        }
        if (speed > 95) {
            crash("POUSO RAPIDO DEMAIS", "RAPIDO DEMAIS");
            return;
        }
        if (vspeed < -650) {
            crash("POUSO DURO DEMAIS", "DURO DEMAIS");
            return;
        }
        landed = 1;
        add_score(500 + fuel * 3 - damage * 2
                  + (95 - speed) * 2);
        end_game(1, "POUSO SEGURO", "POUSO SEGURO");
        return;
    }
    if (pos_x < -700 || pos_x > 1600
        || pos_y < -900 || pos_y > 900) {
        crash("PERDEU-SE NA NOITE", "PERDIDO");
        return;
    }
    /* desenho incremental */
    if (horizon_y() != prev_hor_y || bank != prev_bank_draw) {
        draw_horizon(1);
        rect(0, 14, 128, 98, C_SKY);
        draw_stars_band(14, 112);
        draw_horizon(0);
        draw_runway_lights();
    } else if ((frame_no % 6) == 0) {
        draw_runway_lights();
    }
    panel_timer++;
    if (panel_timer >= 15) {
        panel_timer = 0;
        draw_panel();
    }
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
    altitude = 2000; speed = 95; heading = 270;
    pos_x = 900; pos_y = 0; fuel = 100;
    gear_down = 0; flap_down = 0; throttle = 5;
    bank = 0; pitch = 0;
    landed = 0; won = 0; paused = 0; frame_no = 0;
    damage = 0; distance = 90; vspeed = 0;
    pos_x_acc = 0; pos_y_acc = 0; alt_acc = 0; wind_acc = 0;
    sfx_timer = 0; msg_timer = 0; panel_timer = 0;
    joy_charge = 0;
    prev_hor_y = 58; prev_bank_draw = 0;
    n_lights = 0;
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
        static int fire_prev_g;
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
                to_title();
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused)
                    txt2(60, 14, "PAUSA");
                else
                    draw_scene();
            } else if (!paused) {
                if (!control_joystick_mode && ev_char == 'G')
                    toggle_gear();
                else if (!control_joystick_mode
                         && ev_char == 'F')
                    toggle_flap();
                if (game_state == 2)
                    update_game(input, fire_held);
            }
        } else if (game_state == 3) {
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
        frame_wait();
    }
    return 0;
}
