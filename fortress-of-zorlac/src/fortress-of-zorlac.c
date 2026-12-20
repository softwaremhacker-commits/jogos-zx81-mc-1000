/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 55
 * era SHINOBI, mas nao se confirmou edicao ZX81 dele
 * em descricoes publicas: Shinobi (Sega, arcade 1987)
 * consta convertido para ZX Spectrum 48K/128K (Virgin
 * Games, 1989) e outras maquinas, sem ZX81 nas listas
 * de plataformas. Por isso esta conversao e de outro
 * classico ZX81 confirmado e ainda nao convertido no
 * conjunto (conferido contra os 216 slugs do
 * repositorio e as pastas ja criadas da sequencia 55):
 * FORTRESS OF ZORLAC.
 *
 * FORTRESS OF ZORLAC ZX81 -> CCE MC-1000
 * --------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Fortress of Zorlac (Timex Computer Corporation,
 * 1982, ZX81/TS1000 16K) e um tiro espacial parecido
 * com Yars' Revenge: o alienigena Zorlac fica a
 * direita protegido por uma fortaleza de tres
 * muralhas giratorias e quatro canhoes fixos
 * indestrutiveis; a nave comeca a esquerda, move-se
 * em todas as direcoes e precisa abrir um buraco nas
 * muralhas para acertar o alienigena, que tambem se
 * move; os canhoes miram automaticamente na nave, a
 * fortaleza avanca devagar sobre o jogador, acertar
 * Zorlac enfurece-o e passa ao nivel seguinte mais
 * rapido, pontos por blocos da muralha e pelo
 * alienigena (cinquenta vezes um bloco), conforme o
 * nivel de habilidade 1 a 5 e a distancia, com cinco
 * naves. Recriacao original, escrita do zero em C
 * (z88dk, +mc1000), a partir dessa descricao. Nenhuma
 * ROM foi baixada e nenhum codigo, texto, desenho ou
 * som de edicao alguma foi copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 55 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (nave,
 * muralhas, alienigena, tiros e HUD so redesenham
 * quando mudam), quem comeca escolhe teclado/joystick
 * (Q e baixo do joystick 1). Tres versoes: CG6
 * colorida (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos, placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS abaixo de $4000
 * (16 KB). Sem soma de comparacoes booleanas.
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
#define C_BG     4
#define C_TXT    1
#define C_STAR   1
#define C_WALL   3
#define C_ALIEN    0
#define C_WALL2    1
#define C_SHIP   1
#define C_SHIP2    3
#define C_TORP   1
#define C_GUN  0
#define C_BULLET 3
#define C_EYE    4
#define C_PANEL  4
#define C_PTXT   1
#define C_DARK  4
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_STAR   0
#define C_WALL   0
#define C_ALIEN    0
#define C_WALL2    1
#define C_SHIP   0
#define C_SHIP2    0
#define C_TORP   0
#define C_GUN  0
#define C_BULLET 0
#define C_EYE    1
#define C_PANEL  0
#define C_PTXT   1
#define C_DARK  1
#define BG_BYTE  0xFF
#else
#define C_BG     2
#define C_TXT    1
#define C_STAR   1
#define C_WALL   3
#define C_ALIEN    0
#define C_WALL2    1
#define C_SHIP   1
#define C_SHIP2    3
#define C_TORP   1
#define C_GUN  0
#define C_BULLET 3
#define C_EYE    2
#define C_PANEL  3
#define C_PTXT   1
#define C_DARK  2
#define BG_BYTE  0xAA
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

#ifndef SG6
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
 * Y5 (0xDF): M=02   Y4 (0xEF): espaco=08.
 * Matriz completa p/ teclas de evento: linha r pelo
 * latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco) /
 * 01234567 / 89:;,-./ */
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
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0xDF) & 0x02) {         /* M = atira */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = atira */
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

static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* zumbi no poco */
    {128,5,96,5,64,5,48,12},            /* onda limpa */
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
 * FORTRESS OF ZORLAC: nave a esquerda, Zorlac a
 * direita atras de tres muralhas elipticas giratorias
 * (12+16+20 blocos) e quatro canhoes fixos
 * indestrutiveis que miram na nave. O torpedo abre
 * buraco nas muralhas; acertar Zorlac (que sobe e
 * desce dentro da fortaleza) passa ao nivel seguinte
 * mais rapido. A fortaleza avanca devagar para a
 * esquerda. Cinco naves, habilidade 1 a 5 (D no
 * titulo) afeta velocidade e pontos: bloco vale
 * habilidade x (2 + x/24) conforme a distancia da
 * borda esquerda, Zorlac vale cinquenta blocos.
 * Adaptacoes declaradas: formula exata dos pontos,
 * desenho eliptico das muralhas, recuo da fortaleza
 * ao perder nave (dano nas muralhas fica) e breve
 * invulnerabilidade ao renascer. */
#define MAXB 6
#define GUNS 4

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int ships, level, aliens_hit, blocks_broken, deaths;
int shots_fired, gun_shots, wall_alive;
int player_x, player_y;
int fortress_x, alien_y, torp_active;
int paused, frame_no, invuln;
static int alien_dir, alien_timer, rot_timer, advance_timer;
static int rot_off[3];
static unsigned char wall_on[3][20];
static const unsigned char ring_n[3] = {12, 16, 20};
static const signed char off_x[3][40] = {
    {13,13,12,11,10,8,7,5,4,2,0,-2,-4,-5,-7,-8,-10,-11,-12,-13,
     -13,-13,-12,-11,-10,-8,-7,-5,-4,-2,0,2,4,5,7,8,10,11,12,13},
    {19,19,17,16,15,13,10,8,5,3,0,-3,-5,-8,-10,-13,-15,-16,-17,-19,
     -19,-19,-17,-16,-15,-13,-10,-8,-5,-3,0,3,5,8,10,13,15,16,17,19},
    {25,25,23,21,20,17,14,10,7,4,0,-4,-7,-10,-14,-17,-20,-21,-23,-25,
     -25,-25,-23,-21,-20,-17,-14,-10,-7,-4,0,4,7,10,14,17,20,21,23,25}
};
static const signed char off_y[3][40] = {
    {0,3,6,8,11,13,16,17,18,20,20,20,18,17,16,13,11,8,6,3,
     0,-3,-6,-8,-11,-13,-16,-17,-18,-20,-20,-20,-18,-17,-16,-13,-11,-8,-6,-3},
    {0,5,9,13,16,20,24,26,28,30,30,30,28,26,24,20,16,13,9,5,
     0,-5,-9,-13,-16,-20,-24,-26,-28,-30,-30,-30,-28,-26,-24,-20,-16,-13,-9,-5},
    {0,7,12,17,22,27,32,35,37,40,40,40,37,35,32,27,22,17,12,7,
     0,-7,-12,-17,-22,-27,-32,-35,-37,-40,-40,-40,-37,-35,-32,-27,-22,-17,-12,-7}
};
static const unsigned char ang_base[3][20] = {
    {0,3,6,10,13,16,20,23,26,30,33,36,0,0,0,0,0,0,0,0},
    {0,2,5,7,10,12,15,17,20,22,25,27,30,32,35,37,0,0,0,0},
    {0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38}
};
static int torp_x, torp_y, torp_prev_x, torp_prev_y;
static int bullet_x[MAXB], bullet_y[MAXB];
static int bullet_vx[MAXB], bullet_vy[MAXB];
static int bullet_on[MAXB], bullet_prev_x[MAXB], bullet_prev_y[MAXB];
static int gun_timer[GUNS];
static const unsigned char gun_y[GUNS] = {30, 74, 118, 162};
static int prev_px, prev_py, prev_alien_y, prev_fort_x;
static int sfx_timer, msg_timer, hud_dirty, anim;
static int fire_prev_u, seed_counter;
static unsigned int rng_state;
static char msg[32];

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
    hud_dirty = 1;
}
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}
static void set_msg(const char *s)
{
    scopy(msg, s);
    msg_timer = 150;
    hud_dirty = 1;
}
static int block_pts(void)
{
    return skill * (2 + player_x / 24);
}

#ifndef SG6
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

static void draw_hud(void)
{
    char buf[40];
    char num[10];
    rect(0, 0, 128, 16, C_PANEL);
#ifdef SG6
    num_buf(buf, "PTS", (int)score, " N");
    num_to_str(num, ships); scat(buf, num);
    scat(buf, " L");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " H");
    num_to_str(num, skill); scat(buf, num);
    mini_text(0, 0, buf, C_PTXT);
#else
    num_buf(buf, "PTS ", (int)score, " NAVES ");
    num_to_str(num, ships); scat(buf, num);
    scat(buf, " NIVEL ");
    num_to_str(num, level); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    if (msg_timer > 0) {
        fast_text(2, 10, msg, C_PTXT);
    } else {
        num_buf(buf, "HAB ", skill, " MURALHA ");
        num_to_str(num, wall_alive); scat(buf, num);
        fast_text(2, 10, buf, C_PTXT);
    }
#endif
    hud_dirty = 0;
}

static void block_pos(int ring, int i, int cx, int cy,
                      int *bx, int *by)
{
    int a = ang_base[ring][i] + rot_off[ring];
    if (a >= 40) a -= 40;
    *bx = cx + off_x[ring][a];
    *by = cy + off_y[ring][a];
}

static void draw_block(int ring, int i, int cx, int cy,
                       unsigned char c)
{
    int bx, by;
    block_pos(ring, i, cx, cy, &bx, &by);
    rect(bx - 2, by - 2, 5, 5, c);
    if (c != C_BG)
        rect(bx, by, 1, 1, C_DARK);
}

static void draw_walls(int cx, int cy)
{
    int r, i;
    for (r = 0; r < 3; r++)
        for (i = 0; i < ring_n[r]; i++)
            if (wall_on[r][i])
                draw_block(r, i, cx, cy,
                           (r & 1) ? C_WALL2 : C_WALL);
}

static void erase_walls(int cx, int cy)
{
    int r, i;
    for (r = 0; r < 3; r++)
        for (i = 0; i < ring_n[r]; i++)
            if (wall_on[r][i])
                draw_block(r, i, cx, cy, C_BG);
}

static void draw_alien_at(int x, int y)
{
    rect(x - 6, y - 8, 13, 4, C_ALIEN);
    rect(x - 8, y - 4, 17, 9, C_ALIEN);
    rect(x - 6, y + 5, 13, 4, C_ALIEN);
    rect(x - 5, y - 6, 3, 3, C_EYE);
    rect(x + 3, y - 6, 3, 3, C_EYE);
    rect(x - 4, y + 1, 9, 2, C_EYE);
    rect(x - 7, y - 11, 3, 3, C_WALL);
    rect(x + 5, y - 11, 3, 3, C_WALL);
}

static void draw_ship_at(int x, int y)
{
    rect(x - 5, y - 1, 10, 3, C_SHIP);
    rect(x + 5, y, 4, 1, C_SHIP);
    rect(x - 3, y - 4, 5, 3, C_SHIP2);
    rect(x - 3, y + 2, 5, 3, C_SHIP2);
    rect(x - 1, y - 2, 3, 1, C_DARK);
    if ((anim >> 1) & 1)
        rect(x - 8, y, 3, 1, C_WALL);
}

static void draw_guns(void)
{
    int i;
    for (i = 0; i < GUNS; i++) {
        rect(120, gun_y[i] - 4, 8, 9, C_GUN);
        rect(114, gun_y[i] - 1, 6, 3, C_GUN);
        rect(122, gun_y[i] - 2, 3, 3, C_DARK);
    }
}

static void draw_stars(int min_y)
{
    int i;
    unsigned int s = 0x1234U;
    for (i = 0; i < 42; i++) {
        int x, y;
        s = s * 25173U + 13849U;
        x = (int)((s >> 8) % 126) + 1;
        s = s * 25173U + 13849U;
        y = 18 + (int)((s >> 8) % 170);
        if (y < min_y)
            continue;
        rect(x, y, 1, 1, C_STAR);
    }
}

static void draw_entities(void)
{
    int i;
    if (player_x != prev_px || player_y != prev_py
        || ((anim >> 1) & 1) != ((anim >> 1) & 1)) {
        if (prev_px > -30)
            rect(prev_px - 8, prev_py - 5, 18, 11, C_BG);
        draw_ship_at(player_x, player_y);
        prev_px = player_x;
        prev_py = player_y;
    } else if ((anim & 3) == 0) {
        draw_ship_at(player_x, player_y);
    }
    if (alien_y != prev_alien_y || fortress_x != prev_fort_x) {
        if (prev_alien_y > -30)
            rect(prev_fort_x - 9, prev_alien_y - 12, 19, 22,
                 C_BG);
        draw_alien_at(fortress_x, alien_y);
        prev_alien_y = alien_y;
        prev_fort_x = fortress_x;
    }
    if (torp_active) {
        if (torp_prev_x > -30)
            rect(torp_prev_x, torp_prev_y - 1, 7, 3, C_BG);
        rect(torp_x, torp_y - 1, 6, 2, C_TORP);
        torp_prev_x = torp_x;
        torp_prev_y = torp_y;
    }
    for (i = 0; i < MAXB; i++) {
        if (!bullet_on[i])
            continue;
        if (bullet_prev_x[i] > -30)
            rect(bullet_prev_x[i] - 1, bullet_prev_y[i] - 1,
                 4, 4, C_BG);
        rect(bullet_x[i] >> 4, bullet_y[i] >> 4, 3, 3,
             C_BULLET);
        bullet_prev_x[i] = bullet_x[i] >> 4;
        bullet_prev_y[i] = bullet_y[i] >> 4;
    }
    draw_guns();
}

static void draw_field(void)
{
    int i;
    clear_screen();
    draw_stars(18);
    draw_hud();
    draw_guns();
    draw_walls(fortress_x, 104);
    draw_alien_at(fortress_x, alien_y);
    prev_px = -40;
    prev_py = -40;
    prev_alien_y = alien_y;
    prev_fort_x = fortress_x;
    torp_prev_x = -40;
    for (i = 0; i < MAXB; i++) {
        bullet_prev_x[i] = -40;
        bullet_prev_y[i] = -40;
    }
    draw_entities();
}

static void draw_title_scene(void)
{
    int i;
    rect(0, 104, 128, 50, C_BG);
    draw_stars(106);
    anim = 0;
#ifdef SG6
    draw_ship_at(18, 146);
    rect(24, 145, 8, 2, C_TORP);
    draw_walls(92, 146);
    draw_alien_at(92, 146);
#else
    draw_ship_at(18, 130);
    rect(24, 129, 8, 2, C_TORP);
    draw_walls(92, 130);
    draw_alien_at(92, 130);
#endif
    for (i = 0; i < 2; i++) {
        int y = i ? 148 : 112;
        rect(120, y - 4, 8, 9, C_GUN);
        rect(114, y - 1, 6, 3, C_GUN);
    }
}
static void draw_title(void)
{
    char buf[40];
    char buf2[20];
    clear_screen();
    big_title("ZORLAC");
    txt3(20, 5, "FORTRESS OF", "FORTRESS OF");
    txt3(30, 9, "ABRA A MURALHA GIRATORIA", "ABRA E ACERTE");
    txt3(44, 13, "ACERTE O ZORLAC", "");
    num_buf(buf, "HABILIDADE ", start_skill, " - D MUDA");
    num_buf(buf2, "HAB ", start_skill, " D MUDA");
    txt3(58, 15, buf, buf2);
    txt3(72, 19, "M COMECA NO TECLADO", "M TECLADO");
    txt3(82, 23, "FOGO COMECA NO JOYSTICK", "FOGO JOYSTICK");
#ifndef SG6
    txt2(94, 30, "H AJUDA");
#endif
    draw_title_scene();
#ifdef SG6
    rect(0, 158, 128, 34, C_BG);
    mini_centered(40, "PREPARADO POR");
    mini_centered(44, "MARCELO C SILVA");
    sg_plot_el(62, 46, C_TXT);
#elif defined(MONO)
    rect(0, 154, 128, 38, C_BG);
    draw_text_xy(38, 162, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 172, "MARCELO COELHO SILVA", 0, 1);
    rect(103, 176, 2, 2, 0);
#else
    rect(0, 154, 128, 38, 3);
    txt2(162, 40, "PREPARADO POR");
    txt3(172, 44, "MARCELO COELHO SILVA", "MARCELO C SILVA");
    rect(103, 176, 2, 2, C_TXT);
#endif
}
static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt3(40, 8, "5 8 7 6 OU SETAS MOVEM", "5 8 7 6 MOVEM");
    txt3(56, 12, "M OU FOGO ATIRA TORPEDO", "FOGO ATIRA");
    txt3(72, 16, "3 MURALHAS GIRAM", "3 MURALHAS GIRAM");
    txt3(88, 20, "4 CANHOES INDESTRUTIVEIS", "4 CANHOES FIXOS");
    txt3(104, 24, "A FORTALEZA AVANCA", "FORTALEZA AVANCA");
    txt3(120, 28, "ZORLAC VALE 50 BLOCOS", "ZORLAC 50 BLOCOS");
    txt3(136, 32, "5 NAVES HAB 1 A 5", "5 NAVES HAB 1-5");
    txt3(156, 38, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

static void reset_walls(void)
{
    int r, i;
    wall_alive = 0;
    for (r = 0; r < 3; r++) {
        rot_off[r] = r * 7;
        for (i = 0; i < 20; i++) {
            wall_on[r][i] = i < ring_n[r] ? 1 : 0;
            if (wall_on[r][i])
                wall_alive++;
        }
    }
}

static void clear_shots(void)
{
    int i;
    torp_active = 0;
    torp_prev_x = -40;
    for (i = 0; i < MAXB; i++) {
        bullet_on[i] = 0;
        bullet_prev_x[i] = -40;
    }
}

static void setup_level(int rebuild)
{
    int i;
    if (rebuild)
        reset_walls();
    fortress_x = 100;
    alien_y = 104;
    alien_dir = 1;
    alien_timer = 0;
    rot_timer = 0;
    advance_timer = 0;
    player_x = 12;
    player_y = 104;
    clear_shots();
    for (i = 0; i < GUNS; i++)
        gun_timer[i] = 70 + i * 45;
    invuln = 60;
    fire_prev_u = 1;
    hud_dirty = 1;
    draw_field();
}

static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    score = 0;
    mirror_score();
    skill = start_skill;
    ships = 5;
    level = 1;
    aliens_hit = 0;
    blocks_broken = 0;
    deaths = 0;
    shots_fired = 0;
    gun_shots = 0;
    paused = 0;
    anim = 0;
    set_msg("ABRA A MURALHA E ACERTE ZORLAC");
    game_state = 2;
    setup_level(1);
}

static void end_game(const char *why)
{
    char buf[40];
    char num[10];
    game_state = 3;
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    txt2(44, 10, why);
    num_buf(buf, "PTS ", (int)score, " NIVEL ");
    num_to_str(num, level); scat(buf, num);
    txt2(64, 16, buf);
    num_buf(buf, "ZORLAC ", aliens_hit, " BLOCOS ");
    num_to_str(num, blocks_broken); scat(buf, num);
    txt2(80, 21, buf);
    txt3(104, 27, "M OU FOGO JOGA DE NOVO", "M JOGA DE NOVO");
    txt3(120, 32, "X VOLTA AO TITULO", "X TITULO");
    sfx_doom();
}
static void to_title(void)
{
    int i;
    game_state = 0;
    paused = 0;
    fortress_x = 92;
    alien_y = 130;
    reset_walls();
    for (i = 0; i < MAXB; i++)
        bullet_on[i] = 0;
    torp_active = 0;
    draw_title();
}
static void die(const char *why)
{
    deaths++;
    ships--;
    sfx_doom();
    if (ships <= 0) {
        end_game(why);
        return;
    }
    set_msg(why);
    setup_level(0);
}

static void fire_torpedo(void)
{
    if (torp_active)
        return;
    torp_active = 1;
    torp_x = player_x + 9;
    torp_y = player_y;
    torp_prev_x = -40;
    shots_fired++;
    blip(128);
}

static void gun_fire(int g)
{
    int i, dx, dy, dist;
    for (i = 0; i < MAXB; i++)
        if (!bullet_on[i])
            break;
    if (i >= MAXB)
        return;
    dx = player_x - 114;
    dy = player_y - gun_y[g];
    dist = iabs(dx);
    if (iabs(dy) > dist)
        dist = iabs(dy);
    if (dist < 1)
        dist = 1;
    bullet_on[i] = 1;
    bullet_x[i] = 114 << 4;
    bullet_y[i] = gun_y[g] << 4;
    bullet_vx[i] = dx * 34 / dist;
    bullet_vy[i] = dy * 34 / dist;
    bullet_prev_x[i] = -40;
    gun_shots++;
    blip(384);
}

static int hits_wall(int x, int y, int rad, int destroy)
{
    int r, i, bx, by;
    for (r = 0; r < 3; r++)
        for (i = 0; i < ring_n[r]; i++) {
            if (!wall_on[r][i])
                continue;
            block_pos(r, i, fortress_x, 104, &bx, &by);
            if (iabs(x - bx) <= rad && iabs(y - by) <= rad) {
                if (destroy) {
                    wall_on[r][i] = 0;
                    wall_alive--;
                    blocks_broken++;
                    draw_block(r, i, fortress_x, 104, C_BG);
                    add_score(block_pts());
                    set_msg("BLOCO DESTRUIDO");
                    sfx_enc();
                }
                return 1;
            }
        }
    return 0;
}

static void update_game(int input, int fire_held)
{
    int i, period, range;
    anim++;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            hud_dirty = 1;
    }
    if (invuln > 0)
        invuln--;

    /* nave em todas as direcoes */
    if (input & MOVE_LEFT) player_x -= 2;
    if (input & MOVE_RIGHT) player_x += 2;
    if (input & MOVE_UP) player_y -= 2;
    if (input & MOVE_DOWN) player_y += 2;
    player_x = clampi(player_x, 6, 112);
    player_y = clampi(player_y, 22, 186);
    if (fire_held && !fire_prev_u)
        fire_torpedo();
    fire_prev_u = fire_held;

    /* muralhas giram (sentidos alternados) */
    period = 10 - skill - level;
    if (period < 3) period = 3;
    if (++rot_timer >= period) {
        rot_timer = 0;
        erase_walls(fortress_x, 104);
        rot_off[0] = (rot_off[0] + 1) % 40;
        rot_off[1] = (rot_off[1] + 39) % 40;
        rot_off[2] = (rot_off[2] + 1) % 40;
        draw_walls(fortress_x, 104);
    }

    /* Zorlac sobe e desce dentro da fortaleza */
    period = 6 - skill / 2 - level / 2;
    if (period < 2) period = 2;
    if (++alien_timer >= period) {
        alien_timer = 0;
        range = 9 + level;
        if (range > 13) range = 13;
        alien_y += alien_dir;
        if (alien_y > 104 + range) {
            alien_y = 104 + range;
            alien_dir = -1;
        }
        if (alien_y < 104 - range) {
            alien_y = 104 - range;
            alien_dir = 1;
        }
    }

    /* a fortaleza avanca devagar sobre o jogador */
    if (++advance_timer >= 240) {
        advance_timer = 0;
        if (fortress_x > 74) {
            erase_walls(fortress_x, 104);
            rect(fortress_x - 9, alien_y - 12, 19, 22, C_BG);
            fortress_x--;
            draw_walls(fortress_x, 104);
            draw_alien_at(fortress_x, alien_y);
            prev_alien_y = alien_y;
            prev_fort_x = fortress_x;
            set_msg("A FORTALEZA AVANCA");
        }
    }

    /* canhoes miram e atiram */
    for (i = 0; i < GUNS; i++) {
        if (--gun_timer[i] <= 0) {
            period = 170 - skill * 14 - level * 12;
            if (period < 55) period = 55;
            gun_timer[i] = period + (int)(rnd() % 50);
            gun_fire(i);
        }
    }
    for (i = 0; i < MAXB; i++) {
        int bx, by;
        if (!bullet_on[i])
            continue;
        bullet_x[i] += bullet_vx[i];
        bullet_y[i] += bullet_vy[i];
        bx = bullet_x[i] >> 4;
        by = bullet_y[i] >> 4;
        if (bx < 0 || bx > 126 || by < 17 || by > 190) {
            bullet_on[i] = 0;
            if (bullet_prev_x[i] > -30)
                rect(bullet_prev_x[i] - 1,
                     bullet_prev_y[i] - 1, 4, 4, C_BG);
            bullet_prev_x[i] = -40;
            continue;
        }
        if (invuln == 0 && iabs(bx - player_x) < 6
            && iabs(by - player_y) < 6) {
            die("CANHAO ACERTOU A NAVE");
            return;
        }
    }

    /* torpedo */
    if (torp_active) {
        int step;
        for (step = 0; step < 2 && torp_active; step++) {
            torp_x += 2;
            if (torp_x > 124) {
                torp_active = 0;
                break;
            }
            if (hits_wall(torp_x + 5, torp_y, 3, 1)) {
                torp_active = 0;
                break;
            }
            for (i = 0; i < GUNS; i++)
                if (torp_x + 5 >= 114
                    && iabs(torp_y - gun_y[i]) < 5) {
                    torp_active = 0;
                    set_msg("CANHAO INDESTRUTIVEL");
                    sfx_bad();
                    break;
                }
            if (!torp_active)
                break;
            if (torp_x + 5 >= fortress_x - 7
                && torp_x < fortress_x + 7
                && iabs(torp_y - alien_y) < 8) {
                aliens_hit++;
                add_score(50 * block_pts());
                level++;
                sfx_fanfare();
                set_msg("ZORLAC ENFURECIDO");
                setup_level(1);
                return;
            }
        }
        if (!torp_active && torp_prev_x > -30) {
            rect(torp_prev_x, torp_prev_y - 1, 7, 3, C_BG);
            torp_prev_x = -40;
        }
    }

    /* colisoes da nave */
    if (invuln == 0) {
        if (hits_wall(player_x, player_y, 5, 0)) {
            die("BATEU NA MURALHA");
            return;
        }
        if (iabs(player_x - fortress_x) < 12
            && iabs(player_y - alien_y) < 12) {
            die("ZORLAC PEGOU A NAVE");
            return;
        }
        for (i = 0; i < GUNS; i++)
            if (player_x > 108
                && iabs(player_y - gun_y[i]) < 7) {
                die("BATEU NO CANHAO");
                return;
            }
    }

    draw_entities();
    if (hud_dirty)
        draw_hud();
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
    int i;
    game_state = 0;
    score = 0;
    skill = 1;
    start_skill = 1;
    ships = 5;
    level = 1;
    aliens_hit = 0;
    blocks_broken = 0;
    deaths = 0;
    shots_fired = 0;
    gun_shots = 0;
    player_x = 12;
    player_y = 104;
    fortress_x = 92;
    alien_y = 130;
    torp_active = 0;
    paused = 0;
    frame_no = 0;
    invuln = 0;
    alien_dir = 1;
    alien_timer = 0;
    rot_timer = 0;
    advance_timer = 0;
    reset_walls();
    clear_shots();
    for (i = 0; i < GUNS; i++)
        gun_timer[i] = 90;
    prev_px = -40;
    prev_py = -40;
    prev_alien_y = -40;
    prev_fort_x = 92;
    sfx_timer = 0;
    msg_timer = 0;
    hud_dirty = 0;
    anim = 0;
    fire_prev_u = 0;
    seed_counter = 0;
    rng_state = 0xACE1U;
    scopy(msg, "");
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
                start_skill++;
                if (start_skill > 5)
                    start_skill = 1;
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
                    draw_field();
            } else if (!paused) {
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
