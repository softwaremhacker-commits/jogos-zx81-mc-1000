/*
 * DUNGEONS OF DOOM ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: listas de
 * jogos do ZX81 e o arquivo Sinclair registram Dungeons of
 * Doom (Temptation Software Ltd, 1982, ZX81 16K); resenha da
 * epoca do pacote ZX81 da Temptation descreve o jogo de
 * labirinto para ate quatro jogadores, com cerca de 400
 * salas e 600 corredores, quadrados pretos ao norte, sul,
 * leste, oeste, acima e abaixo, em BASIC. As regras seguem
 * tambem o manual publico da conversao posterior para o
 * Spectrum 48K do mesmo jogo (a resenha nota o ar de jogo
 * ZX81 convertido): cubo de 10x10x10 = 1000 locais, salas
 * (6 tipos) e corredores (12 tipos), cada sala com tesouro
 * ou monstro, 100 pontos de vida e 10 magias por jogador,
 * movimento em duas partes, status sem gastar o turno, E
 * mata o jogador, U/D so com o aviso na tela, porta secreta
 * que bate atras ao usar a escada, subir do nivel 1 chega
 * ao solo e encerra, combate C/S/R com reacao rapida (mais
 * rapida quanto mais fundo), tesouro recolhido ao entrar e
 * o segundo jogo Escape from the Underworld (subir e fugir).
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000), a partir dessas descricoes. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som do original foi
 * copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 31 do conjunto ZX 81 - MC 1000. Padrao das
 * sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (diagrama e HUD so quando
 * mudam), quem comeca escolhe teclado/joystick (Q e baixo
 * do joystick 1). Tres versoes: CG6 colorida (128x192,
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, $80=$9E) e blocos SG6 (-DSG6, 64x48, $80=$60;
 * A/S global, sem misturar texto com blocos; EMU1000 nao
 * renderiza SG6). BSS abaixo de $4000 (16 KB).
 * Sem soma de comparacoes booleanas.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   1
#define C_ACC    0
#define C_TREAS    1
#define C_DANGER   3
#define C_LINE 3
#define C_UNEXP 4
#define C_BOUND 3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_MON   0
#define C_ACC    0
#define C_TREAS    0
#define C_DANGER   0
#define BG_BYTE   0xFF
#define C_LINE 0
#define C_UNEXP 0
#define C_BOUND 0
#else
#define C_BG      0
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  1
#define C_MON   1
#define C_ACC    2
#define C_TREAS    1
#define C_DANGER   3
#define BG_BYTE   0x00
#define C_LINE 1
#define C_UNEXP 2
#define C_BOUND 3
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
    ld      (hl), 0x00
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

static const unsigned char font[43][5] = {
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
    if (scan_line(0xDF) & 0x02) {                      /* M = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xFE) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xDF) & 0x20) input |= MOVE_DOWN;  /* 6 */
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
 * DUNGEONS OF DOOM: 1 a 4 jogadores em turnos num cubo de
 * 10x10x10 locais gerado a cada partida (salas de 6 tipos e
 * corredores de 12 tipos, ~400/600). Cada sala guarda um
 * tesouro ou um monstro e fica vazia depois. A tela mostra
 * o local central e os vizinhos (frente acima, tras abaixo,
 * esquerda, direita, acima no canto superior esquerdo e
 * abaixo no inferior direito); quadrado cheio = inexplorado,
 * limite do cubo marcado. Cada jogador comeca com 100 de
 * vida e 10 magias. Modo DUNGEONS: descer aos niveis fundos
 * atras de tesouro e pontos; modo ESCAPE (Escape from the
 * Underworld): comecar no nivel 10 e subir ate o solo.
 * Movimento so por saida existente; U/D so onde ha escada
 * (aviso na tela) e a porta secreta bate atras: nao se volta
 * pela escada recem-usada. Subir do nivel 1 chega ao solo e
 * encerra a expedicao daquele jogador (no ESCAPE, vence).
 * Tesouro e recolhido ao entrar. Monstro exige reacao
 * rapida: C combate (geralmente mata, mas pode ferir mesmo
 * matando), S magia da morte (nem sempre funciona), R recua
 * ao local anterior (quase sempre sem ataque); hesitar e
 * ser atacado, e mais fundo o prazo e menor. S fora de
 * combate mostra o status sem gastar o turno; E mata o
 * jogador (preso sem saida, ou todos encerram). Vence quem
 * tiver mais pontos ao fim (mortos e saidos contam). */
#define EX_L 1
#define EX_R 2
#define EX_F 4
#define EX_B 8
#define EX_U 16
#define EX_D 32

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int mode_escape, n_players, cur_player;
int score, hi_score, hp, spells, level_no, pos_x, pos_y;
int in_combat, mon_kind, turns, kills, treasures;
int deaths, completed, won, paused, frame_no, games;
int status_show, winner;
unsigned char pl_x[4], pl_y[4], pl_z[4], pl_hp[4];
unsigned char pl_spells[4], pl_alive[4], pl_done[4];
unsigned char pl_px[4], pl_py[4], pl_pz[4];
int pl_score[4];
/* cubo empacotado p/ caber em 16 KB: 1 byte por local
 * (bits 0-5 saidas, bits 6-7 conteudo 0 vazio 1 tesouro
 * 2 monstro), explorados em bitset, sala/corredor por
 * hash deterministico do indice (~40% salas) */
unsigned char cell_data[1000];
unsigned char cell_seen[125];
static int hud_dirty, scene_dirty, sound_timer, msg_id;
static int msg_timer, combat_timer, combat_cool;
static unsigned int rng_state;

static const char *mon_name[8] = {
    "BASILISCO", "HOBGOBLIN", "ORC", "GOBLIN",
    "TROLL", "OGRO", "VAMPIRO", "DRAGAO"
};
static const char *msg_text[10] = {
    "", "TESOURO!", "PAREDE", "SEM ESC",
    "MORTO!", "FALHOU", "RECUOU",
    "FERIDO!", "BATEU", "SOLO!"
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int idx3(int x, int y, int z)
{
    return z * 100 + y * 10 + x;
}

static int exits_of(int id) { return cell_data[id] & 63; }
static int content_of(int id) { return (cell_data[id] >> 6) & 3; }
static void set_content(int id, int v)
{
    cell_data[id] = (unsigned char)((cell_data[id] & 63) | (v << 6));
}
static int seen_of(int id)
{
    return (cell_seen[id >> 3] >> (id & 7)) & 1;
}
static void set_seen(int id)
{
    cell_seen[id >> 3] |= (unsigned char)(1 << (id & 7));
}
static int is_room_id(int id)
{
    unsigned int h = ((unsigned int)id * 40503U) >> 8;
    return (int)(h & 255U) < 102;
}

static void mirror_score(void)
{
    score = pl_score[cur_player];
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void sync_mirror(void)
{
    hp = pl_hp[cur_player];
    spells = pl_spells[cur_player];
    level_no = pl_z[cur_player] + 1;
    pos_x = pl_x[cur_player];
    pos_y = pl_y[cur_player];
    mirror_score();
}

static void set_msg(int id)
{
    msg_id = id;
    msg_timer = 150;
    hud_dirty = 1;
    scene_dirty = 1;
}

static int cy(int y)
{
#ifdef SG6
    return y / 4;
#else
    return y;
#endif
}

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

#ifdef SG6
/* letras de bloco 3x3 derivadas da fonte 3x5 (linhas
 * 0, 2 e 4): o placar SG6 nao mistura texto com blocos */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (g[r * 2] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void hud_pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void draw_hud(void)
{
    char buf[40];
#ifdef SG6
    int i;
    for (i = 0; i < 32; i++) {
        ((volatile unsigned char *)0x8000)[i] = 0;
        ((volatile unsigned char *)0x8000)[480 + i] = 0;
    }
    buf[0] = 0;
    hud_pair(buf, "P", cur_player + 1);
    hud_pair(buf, " N", level_no);
    hud_pair(buf, " V", hp);
    mini_text(1, 0, buf, C_TXT);
    buf[0] = 0;
    hud_pair(buf, "M", spells);
    hud_pair(buf, " ", score);
    mini_text(44, 0, buf, C_TXT);
    if (msg_timer > 0)
        mini_text(1, 45, msg_text[msg_id], C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    rect(0, 176, 128, 16, C_BG);
    buf[0] = 0;
    hud_pair(buf, "JOG ", cur_player + 1);
    hud_pair(buf, " NIV ", level_no);
    hud_pair(buf, " VIDA ", hp);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    buf[0] = 0;
    hud_pair(buf, "MAG ", spells);
    hud_pair(buf, " PTS ", score);
    draw_text_xy(2, 178, buf, C_TXT, 1);
    if (msg_timer > 0)
        draw_text_xy(64, 178, msg_text[msg_id], C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* um quadrado do diagrama: (gx,gy) canto, 36x36 logicos.
 * kind: 0 limite, 1 inexplorado, 2 local conhecido.
 * exits desenha as aberturas; is_center marca o jogador. */
static void draw_square(int gx, int gy, int kind, int exits,
                        int is_room, int is_center, int content)
{
    rect(gx, gy, 36, 36, C_BG);
    if (kind == 0) {                    /* limite do cubo */
        rect(gx, gy, 36, 36, C_BOUND);
        rect(gx + 4, gy + 4, 28, 28, C_BG);
        rect(gx + 8, gy + 16, 20, 4, C_BOUND);
        return;
    }
    if (kind == 1) {                    /* inexplorado: cheio */
        rect(gx + 2, gy + 2, 32, 32, C_UNEXP);
        rect(gx + 2, gy + 2, 32, 2, C_WALL);
        rect(gx + 2, gy + 32, 32, 2, C_WALL);
        return;
    }
    /* local conhecido: sala larga ou corredor estreito */
    if (is_room) {
        rect(gx + 2, gy + 2, 32, 32, C_WALL);
        rect(gx + 6, gy + 6, 24, 24, C_BG);
    } else {
        rect(gx + 10, gy + 2, 16, 32, C_WALL);
        rect(gx + 13, gy + 5, 10, 26, C_BG);
        rect(gx + 2, gy + 10, 32, 16, C_WALL);
        rect(gx + 5, gy + 13, 26, 10, C_BG);
    }
    /* aberturas nas saidas */
    if (exits & EX_L) rect(gx, gy + 14, 8, 8, C_BG);
    if (exits & EX_R) rect(gx + 28, gy + 14, 8, 8, C_BG);
    if (exits & EX_F) rect(gx + 14, gy, 8, 8, C_BG);
    if (exits & EX_B) rect(gx + 14, gy + 28, 8, 8, C_BG);
    if (exits & EX_U) {                 /* escada sobe */
        rect(gx + 8, gy + 16, 8, 10, C_TREAS);
        rect(gx + 10, gy + 18, 4, 6, C_BG);
    }
    if (exits & EX_D) {                 /* escada desce */
        rect(gx + 20, gy + 16, 8, 10, C_DANGER);
        rect(gx + 22, gy + 18, 4, 6, C_BG);
    }
    if (content == 1) {                 /* tesouro */
        rect(gx + 14, gy + 14, 8, 8, C_TREAS);
        rect(gx + 16, gy + 12, 4, 4, C_TREAS);
    } else if (content == 2) {          /* monstro */
        rect(gx + 13, gy + 11, 10, 12, C_DANGER);
        rect(gx + 15, gy + 14, 2, 2, C_BG);
        rect(gx + 19, gy + 14, 2, 2, C_BG);
    }
    if (is_center) {                    /* o jogador */
        rect(gx + 15, gy + 13, 6, 4, C_PLAYER);
        rect(gx + 14, gy + 17, 8, 7, C_PLAYER);
        rect(gx + 14, gy + 24, 3, 4, C_PLAYER);
        rect(gx + 19, gy + 24, 3, 4, C_PLAYER);
    }
}

static void draw_neighbor(int gx, int gy, int x, int y, int z)
{
    int id;
    if (x < 0 || x > 9 || y < 0 || y > 9 || z < 0 || z > 9) {
        draw_square(gx, gy, 0, 0, 0, 0, 0);
        return;
    }
    id = idx3(x, y, z);
    if (!seen_of(id)) {
        draw_square(gx, gy, 1, 0, 0, 0, 0);
        return;
    }
    draw_square(gx, gy, 2, exits_of(id),
                is_room_id(id), 0, content_of(id));
}

static void draw_scene(void)
{
    int x = pl_x[cur_player], y = pl_y[cur_player];
    int z = pl_z[cur_player], id = idx3(x, y, z);
    char buf[40];
    clear_screen();
    /* frente acima, tras abaixo, esquerda/direita,
     * acima no canto sup. esq., abaixo no inf. dir. */
    draw_neighbor(6, 28, x, y, z - 1);
    draw_neighbor(46, 28, x, y + 1, z);
    draw_neighbor(6, 68, x - 1, y, z);
    draw_square(46, 68, 2, exits_of(id),
                is_room_id(id), 1, content_of(id));
    draw_neighbor(86, 68, x + 1, y, z);
    draw_neighbor(46, 108, x, y - 1, z);
    draw_neighbor(86, 108, x, y, z + 1);
#ifdef SG6
    if (in_combat) {
        buf[0] = 0;
        scat(buf, mon_name[mon_kind]);
        scat(buf, " C S R");
        draw_line(6, buf, C_TXT);
    } else {
        buf[0] = 0;
        scat(buf, is_room_id(id) ? "SALA" : "CORREDOR");
        if (exits_of(id) & EX_U) scat(buf, " U");
        if (exits_of(id) & EX_D) scat(buf, " D");
        draw_line(6, buf, C_TXT);
    }
#else
    if (in_combat) {
        draw_small_centered(cy(150), mon_name[mon_kind]);
        draw_small_centered(cy(162), "C S R REAJA!");
    } else {
        draw_small_centered(cy(150),
            is_room_id(id) ? "SALA" : "CORREDOR");
        buf[0] = 0;
        if (exits_of(id) & EX_U) scat(buf, "U SOBE  ");
        if (exits_of(id) & EX_D) scat(buf, "D DESCE");
        if (buf[0]) draw_small_centered(cy(162), buf);
    }
#endif
    draw_hud();
    scene_dirty = 0;
}

static void connect_cells(int x, int y, int z,
                          int dx, int dy, int dz, int bit, int back)
{
    cell_data[idx3(x, y, z)] |= (unsigned char)bit;
    cell_data[idx3(x + dx, y + dy, z + dz)] |= (unsigned char)back;
}

static void generate_cube(void)
{
    int x, y, z, id;
    for (id = 0; id < 125; id++)
        cell_seen[id] = 0;
    for (id = 0; id < 1000; id++) {
        cell_data[id] = 0;
        if (is_room_id(id))
            set_content(id, (rnd() & 1) ? 1 : 2);
    }
    for (z = 0; z < 10; z++)
        for (y = 0; y < 10; y++)
            for (x = 0; x < 10; x++) {
                if (x < 9 && (int)(rnd() % 100) < 75)
                    connect_cells(x, y, z, 1, 0, 0, EX_R, EX_L);
                if (y < 9 && (int)(rnd() % 100) < 75)
                    connect_cells(x, y, z, 0, 1, 0, EX_F, EX_B);
                if (z < 9 && (int)(rnd() % 100) < 18)
                    connect_cells(x, y, z, 0, 0, 1, EX_D, EX_U);
                /* espinha garantida: fileira da frente e
                 * coluna da esquerda ligam cada nivel, e a
                 * escada do canto liga os niveis (a geracao
                 * do original podia prender o jogador; aqui
                 * prender so acontece pela porta que bate) */
                if (y == 0 && x < 9)
                    connect_cells(x, y, z, 1, 0, 0, EX_R, EX_L);
                if (x == 0 && y < 9)
                    connect_cells(x, y, z, 0, 1, 0, EX_F, EX_B);
                if (x == 0 && y == 0 && z < 9)
                    connect_cells(x, y, z, 0, 0, 1, EX_D, EX_U);
                /* escadas para o solo no nivel 1 */
                if (z == 0 && (int)(rnd() % 100) < 18)
                    cell_data[idx3(x, y, z)] |= EX_U;
            }
    cell_data[idx3(0, 0, 0)] |= EX_U;
}

static void setup_game(void)
{
    int i, z0 = mode_escape ? 9 : 0;
    rng_state = 0xACE1U + (unsigned int)ticks
        + (unsigned int)games * 977U;
    generate_cube();
    for (i = 0; i < 4; i++) {
        pl_x[i] = (unsigned char)i;   /* largada lado a lado */
        pl_y[i] = 0;
        pl_z[i] = (unsigned char)z0;
        pl_px[i] = pl_x[i];
        pl_py[i] = 0;
        pl_pz[i] = (unsigned char)z0;
        pl_hp[i] = 100;
        pl_spells[i] = 10;
        pl_alive[i] = 1;
        pl_done[i] = 0;
        pl_score[i] = 0;
        set_content(idx3(i, 0, z0), 0);
        if (i < n_players)
            set_seen(idx3(i, 0, z0));
    }
    cur_player = 0;
    turns = 0;
    kills = 0;
    treasures = 0;
    in_combat = 0;
    status_show = 0;
    paused = 0;
    frame_no = 0;
    msg_timer = 0;
    games++;
    game_state = 2;
    sync_mirror();
    scene_dirty = 1;
    draw_scene();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, "DUNGEONS", C_TXT);
    draw_line(1, "OF DOOM", C_TXT);
#ifdef SG6
    buf[0] = 0; hud_pair(buf, "JOG ", n_players);
    draw_line(2, buf, C_TXT);
    draw_line(3, mode_escape ? "G FUGA" : "G DESCER", C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(4, buf, C_TXT);
    draw_line(5, "1-4 JOG", C_TXT);
    draw_line(6, "H AJUDA", C_TXT);
    draw_line(7, "M/FOGO COMECA", C_TXT);
#else
    buf[0] = 0; hud_pair(buf, "JOG ", n_players);
    draw_small_centered(cy(68), buf);
    draw_small_centered(cy(84),
        mode_escape ? "G ESCAPE FUGA" : "G DESCER");
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_small_centered(cy(104), buf);
    draw_small_centered(cy(128), "1-4 JOG");
    draw_small_centered(cy(148), "H AJUDA");
    draw_small_centered(cy(170), "M/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    static const char *lines[5] = {
        "OPIQ MOVE",
        "U/D ESCADA",
        "C S R LUTA",
        "S STATUS E MORRE",
        "TESOURO"
    };
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    for (i = 0; i < 5; i++)
        draw_line(1 + i, lines[i], C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    for (i = 0; i < 5; i++)
        draw_small_centered(cy(40 + i * 16), lines[i]);
    draw_small_centered(cy(172), "M VOLTA");
#endif
}

static void draw_status(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, "STATUS", C_TXT);
    buf[0] = 0; hud_pair(buf, "JOG ", cur_player + 1);
    draw_line(1, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "NIV ", level_no);
    draw_line(2, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "VIDA ", hp);
    draw_line(3, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "MAG ", spells);
    draw_line(4, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_line(5, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "TURN ", turns);
    draw_line(6, buf, C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static void draw_end(void)
{
    char buf[40];
    int i;
    clear_screen();
    draw_line(0, won ? "FUGA!" : "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "VENCE ", winner + 1);
    draw_line(1, buf, C_TXT);
    for (i = 0; i < n_players; i++) {
        buf[0] = 0;
        hud_pair(buf, "P", i + 1);
        hud_pair(buf, " ", pl_score[i]);
        scat(buf, pl_alive[i] ? (pl_done[i] ? " SAI" : " VIV")
                              : " MOR");
        draw_line(2 + i, buf, C_TXT);
    }
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(6, buf, C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static int active_players(void)
{
    int i, n = 0;
    for (i = 0; i < n_players; i++)
        if (pl_alive[i] && !pl_done[i])
            n++;
    return n;
}

static void end_game(int victory)
{
    int i;
    if (game_state != 2)
        return;
    won = victory;
    in_combat = 0;
    status_show = 0;
    winner = 0;
    for (i = 1; i < n_players; i++)
        if (pl_score[i] > pl_score[winner])
            winner = i;
    if (victory) {
        completed++;
        winner = cur_player;
        sfx_fanfare();
    } else
        sfx_doom();
    sync_mirror();
    game_state = 3;
    draw_end();
}

/* passa o turno ao proximo jogador ativo; encerra se
 * nao restar nenhum */
static void next_turn(void)
{
    int i;
    turns++;
    if (active_players() == 0) {
        end_game(0);
        return;
    }
    for (i = 0; i < 4; i++) {
        cur_player = (cur_player + 1) % n_players;
        if (pl_alive[cur_player] && !pl_done[cur_player])
            break;
    }
    sync_mirror();
    scene_dirty = 1;
    hud_dirty = 1;
}

static void hurt_player(int dmg)
{
    if (dmg >= pl_hp[cur_player]) {
        pl_hp[cur_player] = 0;
        pl_alive[cur_player] = 0;
        deaths++;
        in_combat = 0;
        sync_mirror();
        sfx_doom();
        next_turn();
        return;
    }
    pl_hp[cur_player] =
        (unsigned char)(pl_hp[cur_player] - dmg);
    sync_mirror();
    hud_dirty = 1;
}

static void monster_attacks(void)
{
    int dmg = 3 + (int)(rnd() % 8) + pl_z[cur_player] * 2;
    set_msg(7);
    sfx_bad();
    hurt_player(dmg);
    if (game_state == 2 && in_combat) {
        combat_timer = 240 - pl_z[cur_player] * 15;
        scene_dirty = 1;
    }
}

static void start_combat(void)
{
    int x = pl_x[cur_player], y = pl_y[cur_player];
    int z = pl_z[cur_player];
    mon_kind = (x + y * 3 + z * 5) % 8;
    in_combat = 1;
    combat_cool = 10;
    combat_timer = 240 - z * 15;   /* mais fundo, mais rapido */
    sfx_enc();
    scene_dirty = 1;
}

static void resolve_kill(int by_spell)
{
    int z = pl_z[cur_player];
    set_content(idx3(pl_x[cur_player], pl_y[cur_player], z), 0);
    in_combat = 0;
    kills++;
    pl_score[cur_player] += 20 + z * 10 + (by_spell ? 0 : 5);
    set_msg(4);
    sfx_fanfare();
    sync_mirror();
    next_turn();
}

static void combat_act(int act)  /* 1 C, 2 S magia, 3 R recua */
{
    int me, injury, fighter;
    if (combat_cool > 0)
        return;
    combat_cool = 12;
    if (act == 3) {                       /* recuar */
        in_combat = 0;
        pl_x[cur_player] = pl_px[cur_player];
        pl_y[cur_player] = pl_py[cur_player];
        pl_z[cur_player] = pl_pz[cur_player];
        set_msg(6);
        sfx_ok();
        sync_mirror();
        if ((int)(rnd() % 100) < 15) {    /* nem sempre escapa */
            me = cur_player;
            hurt_player(2 + (int)(rnd() % 6)
                        + pl_z[cur_player]);
            if (game_state != 2 || !pl_alive[me])
                return;      /* morte ja passou o turno */
        }
        next_turn();
        return;
    }
    if (act == 2) {                       /* magia da morte */
        if (pl_spells[cur_player] == 0) {
            set_msg(5);
            sfx_bad();
            monster_attacks();
            return;
        }
        pl_spells[cur_player]--;
        sync_mirror();
        if ((int)(rnd() % 100) < 70) {
            resolve_kill(1);
            return;
        }
        set_msg(5);                       /* nem sempre funciona */
        monster_attacks();
        return;
    }
    /* combate: geralmente mata, pode ferir mesmo matando */
    if ((int)(rnd() % 100) < 80) {
        injury = (int)(rnd() % 100) < 45
            ? 2 + (int)(rnd() % 8) + pl_z[cur_player] : 0;
        resolve_kill(0);
        if (injury && game_state == 2) {
            /* o ferimento e do jogador que lutou, ja com o
             * turno passado: aplica sem trocar de novo */
            fighter = (cur_player + n_players - 1) % n_players;
            if (pl_alive[fighter]) {
                if (injury >= pl_hp[fighter]) {
                    pl_hp[fighter] = 0;
                    pl_alive[fighter] = 0;
                    deaths++;
                    if (active_players() == 0) {
                        end_game(0);
                        return;
                    }
                } else
                    pl_hp[fighter] = (unsigned char)
                        (pl_hp[fighter] - injury);
            }
            sync_mirror();
            scene_dirty = 1;
        }
        return;
    }
    monster_attacks();
}

/* resultado de entrar num local: tesouro, monstro ou turno */
static void enter_cell(void)
{
    int x = pl_x[cur_player], y = pl_y[cur_player];
    int z = pl_z[cur_player], id = idx3(x, y, z);
    set_seen(id);
    sync_mirror();
    scene_dirty = 1;
    if (content_of(id) == 1) {          /* tesouro automatico */
        set_content(id, 0);
        treasures++;
        pl_score[cur_player] += 10 + z * 10
            + (int)(rnd() % 20);
        set_msg(1);
        sfx_fanfare();
        sync_mirror();
        next_turn();
        return;
    }
    if (content_of(id) == 2) {          /* monstro: reagir! */
        start_combat();
        return;
    }
    next_turn();
}

static void try_move(int dx, int dy, int bit)
{
    int x = pl_x[cur_player], y = pl_y[cur_player];
    int z = pl_z[cur_player];
    if (!(exits_of(idx3(x, y, z)) & bit)) {
        set_msg(2);
        sfx_bad();
        return;
    }
    pl_px[cur_player] = (unsigned char)x;
    pl_py[cur_player] = (unsigned char)y;
    pl_pz[cur_player] = (unsigned char)z;
    pl_x[cur_player] = (unsigned char)(x + dx);
    pl_y[cur_player] = (unsigned char)(y + dy);
    ay_tone(1, 200, 6);
    sound_timer = 2;
    enter_cell();
}

static void try_stairs(int up)
{
    int x = pl_x[cur_player], y = pl_y[cur_player];
    int z = pl_z[cur_player], id = idx3(x, y, z);
    if (up && z == 0 && (exits_of(id) & EX_U)) {
        /* subir do nivel 1: solo, expedicao encerrada */
        pl_done[cur_player] = 1;
        pl_score[cur_player] += mode_escape ? 100 : 25;
        set_msg(9);
        sync_mirror();
        if (mode_escape) {
            end_game(1);
            return;
        }
        sfx_fanfare();
        next_turn();
        return;
    }
    if (up && !(exits_of(id) & EX_U)) {
        set_msg(3);
        sfx_bad();
        return;
    }
    if (!up && !(exits_of(id) & EX_D)) {
        set_msg(3);
        sfx_bad();
        return;
    }
    pl_px[cur_player] = (unsigned char)x;
    pl_py[cur_player] = (unsigned char)y;
    pl_pz[cur_player] = (unsigned char)z;
    z += up ? -1 : 1;
    pl_z[cur_player] = (unsigned char)z;
    /* porta secreta bate atras: sem voltar por esta escada */
    cell_data[idx3(x, y, z)] &=
        (unsigned char)~(up ? EX_D : EX_U);
    set_msg(8);
    sfx_ok();
    enter_cell();
}

static void kill_current(void)            /* tecla E */
{
    pl_hp[cur_player] = 0;
    pl_alive[cur_player] = 0;
    deaths++;
    in_combat = 0;
    sync_mirror();
    sfx_doom();
    next_turn();
}

static void step_game(int input, int fire_edge, int ev)
{
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (msg_timer > 0 && --msg_timer == 0)
        hud_dirty = 1;
    if (status_show) {
        if (ev == 'M' || ev == '9' || ev == 'S' || ev == '\\') {
            status_show = 0;
            scene_dirty = 1;
        }
        if (scene_dirty)
            draw_scene();
        return;
    }
    if (in_combat) {
        int act = 0;
        if (combat_cool > 0)
            combat_cool--;
        if (control_joystick_mode) {
            if (fire_edge && (input & MOVE_LEFT)) act = 3;
            else if (fire_edge && (input & MOVE_RIGHT)) act = 2;
            else if (fire_edge) act = 1;
        } else if (ev == 'C') act = 1;
        else if (ev == 'S') act = 2;
        else if (ev == 'R') act = 3;
        if (act)
            combat_act(act);
        if (game_state == 2 && in_combat) {
            if (--combat_timer <= 0)
                monster_attacks();
        }
        if (scene_dirty && game_state == 2)
            draw_scene();
        else if (hud_dirty && game_state == 2)
            draw_hud();
        return;
    }
    if (combat_cool > 0)
        combat_cool--;
    if (control_joystick_mode) {
        if (combat_cool > 0) {
            /* espera entre passos do joystick */
        } else if (fire_edge && (input & MOVE_UP)) {
            try_stairs(1);
        } else if (fire_edge && (input & MOVE_DOWN)) {
            try_stairs(0);
        } else if (fire_edge) {
            status_show = 1;
            draw_status();
            return;
        } else if (input & MOVE_LEFT) {
            try_move(-1, 0, EX_L);
            combat_cool = 20;
        } else if (input & MOVE_RIGHT) {
            try_move(1, 0, EX_R);
            combat_cool = 20;
        } else if (input & MOVE_UP) {
            try_move(0, 1, EX_F);
            combat_cool = 20;
        } else if (input & MOVE_DOWN) {
            try_move(0, -1, EX_B);
            combat_cool = 20;
        }
    } else if (ev == 'O' || ev == '5') {
        try_move(-1, 0, EX_L);
    } else if (ev == 'P' || ev == '8') {
        try_move(1, 0, EX_R);
    } else if (ev == 'I' || ev == '7') {
        try_move(0, 1, EX_F);
    } else if (ev == 'Q' || ev == '6') {
        try_move(0, -1, EX_B);
    } else if (ev == 'U') {
        try_stairs(1);
    } else if (ev == 'D') {
        try_stairs(0);
    } else if (ev == 'S') {               /* status, sem turno */
        status_show = 1;
        draw_status();
        return;
    } else if (ev == 'E') {
        kill_current();
    }
    if (scene_dirty && game_state == 2 && !status_show)
        draw_scene();
    else if (hud_dirty && game_state == 2 && !status_show)
        draw_hud();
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
    int prev_fire = 0, i;
    mode_escape = 0;
    n_players = 1;
    cur_player = 0;
    score = 0;
    hi_score = 0;
    hp = 100;
    spells = 10;
    level_no = 1;
    pos_x = 0;
    pos_y = 0;
    in_combat = 0;
    mon_kind = 0;
    turns = 0;
    kills = 0;
    treasures = 0;
    deaths = 0;
    completed = 0;
    won = 0;
    paused = 0;
    frame_no = 0;
    games = 0;
    status_show = 0;
    winner = 0;
    hud_dirty = 0;
    scene_dirty = 0;
    sound_timer = 0;
    msg_id = 0;
    msg_timer = 0;
    combat_timer = 0;
    combat_cool = 0;
    for (i = 0; i < 4; i++) {
        pl_x[i] = 0;
        pl_y[i] = 0;
        pl_z[i] = 0;
        pl_px[i] = 0;
        pl_py[i] = 0;
        pl_pz[i] = 0;
        pl_hp[i] = 100;
        pl_spells[i] = 10;
        pl_alive[i] = 1;
        pl_done[i] = 0;
        pl_score[i] = 0;
    }
    for (i = 0; i < 1000; i++)
        cell_data[i] = 0;
    for (i = 0; i < 125; i++)
        cell_seen[i] = 0;
    rng_state = 0xACE1U;
    game_state = 0;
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
        int input, fire_held, fire_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char >= '1' && ev_char <= '4') {
                n_players = ev_char - '0';
                draw_title();
            } else if (ev_char == 'G') {
                mode_escape = mode_escape ? 0 : 1;
                draw_title();
            } else if (ev_char == 'O' || ev_char == 'Y') {
                n_players = n_players > 1 ? n_players - 1 : 4;
                draw_title();
            } else if (ev_char == 'P') {
                n_players = n_players < 4 ? n_players + 1 : 1;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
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
                in_combat = 0;
                status_show = 0;
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_edge, ev_char);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
