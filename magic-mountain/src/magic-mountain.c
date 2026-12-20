/*
 * MAGIC MOUNTAIN ZX81 -> CCE MC-1000
 * ----------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * aventura de texto da Phipps Associates (1982, Mike
 * Farley), ZX81 16K, terceira da fita com Greedy Gulch
 * e Pharaoh's Tomb (a versao Spectrum 48K, com
 * graficos, veio em 1983). Regras confirmadas: ao pe
 * da montanha, caminhos a leste, oeste e para baixo
 * (direcoes N/S/E/W/D); objetivo e o Pergaminho da
 * Sabedoria, com placar de progresso ate 1600; chapeu
 * de mago; porta de aco puxada para o cofre com moeda
 * de ouro que sempre volta; anao vende foices pela
 * moeda; labirinto com tapete magico e palavra RETURN;
 * caixa; foice no bambu vira cana que puxa a corda
 * fora de alcance sobre a fenda; sapatos macios;
 * aranha venenosa guardando garrafa rolhada, lagarto
 * na caixa come a aranha; alcapao com livro ("rise
 * and shine"); cobertores amarrados viram corda ate a
 * lanterna; genio da garrafa move as pedras; espada
 * mata o dragao; chaves e codigo ABC; remos e bote
 * cruzam o rio ate o pergaminho e a fuga. Recriacao
 * original, escrita do zero em C (z88dk, +mc1000), a
 * partir dessas descricoes. Nenhuma ROM foi baixada e
 * nenhum codigo, texto, desenho ou som do original foi
 * copiado. Adaptacao: aventura grafica de exploracao
 * em mapa unico, sem parser.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 35 do conjunto ZX 81 - MC 1000. Modo de jogo
 * do MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so casas alteradas e
 * HUD), quem comeca escolhe teclado/joystick (Q e baixo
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
 * MAGIC MOUNTAIN: ao pe da montanha, caminhos a leste,
 * oeste e para baixo. Chapeu de mago, porta de aco
 * puxada (M/fogo ao lado) e moeda de ouro do cofre (ela
 * sempre volta ao cofre); anao vende foice pela moeda;
 * labirinto ao sul guarda o tapete magico (M/fogo sem
 * alvo ao lado diz RETURN e volta ao cofre); foice no
 * bambu vira cana; cana puxa a corda sobre a fenda e
 * sapatos macios balancam por ela; lagarto na caixa
 * come a aranha que guarda a garrafa rolhada; alcapao
 * esconde o livro; cobertores amarrados viram corda
 * para subir a lanterna e a espada no escuro; genio da
 * garrafa move as pedras; espada mata o dragao; chaves
 * abrem a porta (codigo ABC); remos e bote cruzam o
 * rio ate o Pergaminho da Sabedoria; volte ao pe da
 * montanha para escapar. 16 marcos de 100 = 1600 pts,
 * como o placar de progresso do original. Vida 100. */
#define MW 16
#define MH 11

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, hp, pos_x, pos_y;
int items_found, has_hat, has_coin, has_scythe, has_casket;
int has_carpet, has_cane, has_shoes, has_matches, has_lizard;
int has_bottle, has_book, has_blankets, has_lantern;
int lantern_lit, has_sword, has_keys, has_oars, has_scroll;
int door_open, spider_done, dragon_done, rocks_done, trap_open;
int won, deaths, completed, paused;
int frame_no, games, moves, status_show;
unsigned char map_tiles[MW * MH];
static int hud_dirty, scene_dirty, sound_timer, msg_id;
static int msg_timer, move_cool;
static unsigned int rng_state, ms_done;

static const char *msg_text[24] = {
    "", "OBJETO!", "CHAPEU MAGO", "PORTA ABERTA",
    "MOEDA OURO", "FOICE!", "MOEDA VOLTA", "TAPETE MAGICO",
    "RETURN!", "CANA!", "SAPATOS", "FENDA! -10",
    "LAGARTO!", "ARANHA! -25", "GARRAFA", "LIVRO!",
    "COBERTORES", "LANTERNA", "ESCURO", "ESPADA!",
    "GENIO MOVE", "DRAGAO! -25", "PERGAMINHO", "TRANCADO"
};

/* # parede  . chao  F pe da montanha  D porta de aco
 * B bambu  d anao  ~ fenda  S aranha  c penhasco
 * R pedras  G dragao  L porta trancada  r rio
 * T alcapao */
static const char *map_rows[MH] = {
    "################",
    "#..#....#.#.#..#",
    "#..D....#.#.R..#",
    "#..#....~.#c#..#",
    "#B##....~.#.#..#",
    "#....F..~.S.##G#",
    "#...#...~.#.#..#",
    "#...#d..~.#T#L##",
    "#...#...~.#.#.##",
    "#.......~.#.#r.#",
    "################"
};
/* itens: 1 chapeu 2 moeda 3 caixa 4 tapete 5 sapatos
 * 6 fosforos 7 lagarto 8 garrafa 9 livro 10 cobertores
 * 11 lanterna 12 espada 13 chaves 14 remos 15 pergaminho */
#define N_ITEMS 15
static const unsigned char item_def[N_ITEMS][3] = {
    {1, 5, 4}, {2, 1, 2}, {3, 1, 5}, {4, 6, 8},
    {5, 7, 5}, {6, 7, 9}, {7, 9, 2}, {8, 11, 5},
    {9, 11, 8}, {10, 11, 9}, {11, 11, 1}, {12, 11, 2},
    {13, 14, 1}, {14, 13, 8}, {15, 14, 9}
};
unsigned char item_taken[N_ITEMS];
static unsigned char item_counted[N_ITEMS];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int tile_at(int x, int y)
{
    if (x < 0 || x >= MW || y < 0 || y >= MH)
        return '#';
    return map_tiles[y * MW + x];
}

static void mirror_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

/* 16 marcos de 100 pts = 1600, placar de progresso */
static void milestone(int id)
{
    if (!(ms_done & (1U << id))) {
        ms_done |= (1U << id);
        score += 100;
        mirror_score();
    }
}

static void set_msg(int id)
{
    msg_id = id;
    msg_timer = 150;
    hud_dirty = 1;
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
    hud_pair(buf, "O", items_found);
    scat(buf, "/15 V");
    hud_pair(buf, "", hp);
    mini_text(1, 0, buf, C_TXT);
    buf[0] = 0;
    hud_pair(buf, "", score);
    mini_text(48, 0, buf, C_TXT);
    if (msg_timer > 0)
        mini_text(1, 45, msg_text[msg_id], C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    rect(0, 176, 128, 16, C_BG);
    buf[0] = 0;
    hud_pair(buf, "OBJ ", items_found);
    scat(buf, "/15 VIDA ");
    hud_pair(buf, "", hp);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    buf[0] = 0;
    hud_pair(buf, "PTS ", score);
    scat(buf, "/1600");
    if (has_scroll) scat(buf, " VOLTE!");
    else if (lantern_lit) scat(buf, " LUZ");
    draw_text_xy(2, 178, buf, C_TXT, 1);
    if (msg_timer > 0)
        draw_text_xy(72, 2, msg_text[msg_id], C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* casa 8x14 logicos, mapa em y=14..168 */
static void draw_tile(int x, int y)
{
    int gx = x * 8, gy = 14 + y * 14, t = tile_at(x, y), i;
#ifdef SG6
    {
        unsigned char base = 0;
        if (t == 'F' || t == '~' || t == 'r') base = 2;
        else if (t == '.') base = C_TXT;
        else if (t == '#' || t == 'B' || t == 'R')
            base = C_WALL;
        else if (t == 'S' || t == 'G' || t == 'L')
            base = C_DANGER;
        else if (t == 'D' || t == 'T' || t == 'c')
            base = 2;
        else if (t == 'd') base = 0;
        rect_el(x * 4, 3 + y * 3, 4, 3, base);
        for (i = 0; i < N_ITEMS; i++) {
            if (item_taken[i]) continue;
            if (item_def[i][1] != x || item_def[i][2] != y)
                continue;
            sg_plot_el(x * 4 + 1, 4 + y * 3,
                       item_def[i][0] == 15 ? C_DANGER
                                            : C_TXT);
            sg_plot_el(x * 4 + 2, 4 + y * 3,
                       item_def[i][0] == 15 ? C_DANGER
                                            : C_TXT);
        }
        if (x == pos_x && y == pos_y) {
            sg_plot_el(x * 4 + 1, 3 + y * 3, C_DANGER);
            sg_plot_el(x * 4 + 2, 3 + y * 3, C_DANGER);
            sg_plot_el(x * 4 + 1, 4 + y * 3, C_DANGER);
            sg_plot_el(x * 4 + 2, 4 + y * 3, C_DANGER);
        }
        return;
    }
#endif
    unsigned char base = C_TXT;
    if (t == 'F' || t == '~' || t == 'r') base = C_ACC;
    else if (t == '#') base = C_WALL;
    else if (t == 'B' || t == 'R') base = C_WALL;
    else if (t == 'S' || t == 'G' || t == 'L')
        base = C_DANGER;
    else if (t == 'D' || t == 'T' || t == 'c') base = C_ACC;
    else if (t == 'd') base = C_BG;
#ifdef MONO
    base = (t == '.' || t == 'F') ? C_BG : C_TXT;
#endif
    rect(gx, gy, 8, 14, base);
    if (t == 'F') {
        rect(gx + 3, gy + 1, 2, 4, C_TXT);
        rect(gx + 1, gy + 5, 6, 3, C_TXT);
        rect(gx, gy + 8, 8, 3, C_BG);
    } else if (t == '#') {
        rect(gx + 1, gy + 1, 6, 2, C_BG);
        rect(gx + 1, gy + 11, 6, 2, C_BG);
    } else if (t == 'D' || t == 'L') {
        rect(gx + 2, gy + 2, 4, 10, C_BG);
        rect(gx + 3, gy + 6, 2, 2, C_TXT);
    } else if (t == 'B') {
        rect(gx + 1, gy, 2, 14, C_BG);
        rect(gx + 5, gy, 2, 14, C_BG);
    } else if (t == 'd') {
        rect(gx + 2, gy + 2, 4, 4, C_TXT);
        rect(gx + 1, gy + 6, 6, 6, C_DANGER);
    } else if (t == '~' || t == 'r') {
        rect(gx, gy + 4, 8, 2, C_TXT);
        rect(gx, gy + 9, 8, 2, C_TXT);
    } else if (t == 'S') {
        rect(gx + 2, gy + 4, 4, 6, C_BG);
        rect(gx, gy + 2, 2, 2, C_BG);
        rect(gx + 6, gy + 2, 2, 2, C_BG);
        rect(gx, gy + 10, 2, 2, C_BG);
        rect(gx + 6, gy + 10, 2, 2, C_BG);
    } else if (t == 'G') {
        rect(gx + 1, gy + 3, 6, 8, C_BG);
        rect(gx + 2, gy + 5, 2, 2, C_DANGER);
        rect(gx + 5, gy + 5, 2, 2, C_DANGER);
    } else if (t == 'R') {
        rect(gx + 1, gy + 4, 6, 7, C_BG);
    } else if (t == 'c') {
        rect(gx + 3, gy, 2, 14, C_TXT);
        rect(gx + 1, gy + 4, 6, 2, C_TXT);
        rect(gx + 1, gy + 9, 6, 2, C_TXT);
    } else if (t == 'T') {
        rect(gx + 1, gy + 5, 6, 5, C_BG);
        rect(gx + 3, gy + 7, 2, 2, C_TXT);
    }
    for (i = 0; i < N_ITEMS; i++) {
        if (item_taken[i]) continue;
        if (item_def[i][1] != x || item_def[i][2] != y) continue;
        switch (item_def[i][0]) {
        case 1: /* chapeu de mago */
            rect(gx + 3, gy + 1, 2, 6, C_ACC);
            rect(gx + 1, gy + 7, 6, 2, C_ACC);
            break;
        case 2: /* moeda de ouro */
            rect(gx + 2, gy + 4, 4, 6, C_TXT);
            break;
        case 3: /* caixa */
            rect(gx + 1, gy + 5, 6, 6, C_WALL);
            rect(gx + 1, gy + 7, 6, 2, C_BG);
            break;
        case 4: /* tapete magico */
            rect(gx, gy + 6, 8, 4, C_DANGER);
            rect(gx + 1, gy + 7, 6, 2, C_TXT);
            break;
        case 5: /* sapatos macios */
            rect(gx + 1, gy + 8, 3, 3, C_BG);
            rect(gx + 4, gy + 8, 3, 3, C_BG);
            break;
        case 6: /* fosforos */
            rect(gx + 2, gy + 5, 4, 4, C_DANGER);
            break;
        case 7: /* lagarto */
            rect(gx + 1, gy + 6, 6, 3, C_BG);
            rect(gx + 6, gy + 4, 2, 2, C_BG);
            break;
        case 8: /* garrafa rolhada */
            rect(gx + 3, gy + 2, 2, 4, C_BG);
            rect(gx + 2, gy + 6, 4, 6, C_BG);
            break;
        case 9: /* livro */
            rect(gx + 2, gy + 3, 4, 8, C_BG);
            rect(gx + 3, gy + 4, 2, 6, C_TXT);
            break;
        case 10: /* cobertores */
            rect(gx + 1, gy + 5, 6, 6, C_ACC);
            rect(gx + 1, gy + 7, 6, 2, C_TXT);
            break;
        case 11: /* lanterna */
            rect(gx + 2, gy + 3, 4, 8, C_TXT);
            rect(gx + 3, gy + 5, 2, 4, C_DANGER);
            break;
        case 12: /* espada */
            rect(gx + 3, gy + 1, 2, 9, C_BG);
            rect(gx + 1, gy + 9, 6, 2, C_TXT);
            break;
        case 13: /* chaves */
            rect(gx + 1, gy + 6, 6, 2, C_TXT);
            rect(gx + 5, gy + 8, 2, 3, C_TXT);
            break;
        case 14: /* remos */
            rect(gx + 1, gy + 3, 2, 8, C_WALL);
            rect(gx + 5, gy + 3, 2, 8, C_WALL);
            break;
        default: /* pergaminho da sabedoria */
            rect(gx + 2, gy + 2, 4, 10, C_TXT);
            rect(gx + 3, gy + 4, 2, 6, C_DANGER);
            break;
        }
    }
    if (x == pos_x && y == pos_y) {
        rect(gx + 2, gy + 1, 4, 3, C_DANGER);
        rect(gx + 1, gy + 4, 6, 5, C_DANGER);
        rect(gx + 1, gy + 9, 2, 4, C_DANGER);
        rect(gx + 5, gy + 9, 2, 4, C_DANGER);
        rect(gx + 3, gy + 2, 2, 1, C_BG);
    }
}

static void draw_scene(void)
{
    int x, y;
    clear_screen();
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            draw_tile(x, y);
    draw_hud();
    scene_dirty = 0;
}

static void setup_game(void)
{
    int i, x, y;
    rng_state = 0xACE1U + (unsigned int)ticks
        + (unsigned int)games * 977U;
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            map_tiles[y * MW + x] =
                (unsigned char)map_rows[y][x];
    for (i = 0; i < N_ITEMS; i++) {
        item_taken[i] = 0;
        item_counted[i] = 0;
    }
    pos_x = 5;
    pos_y = 5;
    hp = 100;
    score = 0;
    ms_done = 0;
    items_found = 0;
    has_hat = 0; has_coin = 0; has_scythe = 0;
    has_casket = 0; has_carpet = 0; has_cane = 0;
    has_shoes = 0; has_matches = 0; has_lizard = 0;
    has_bottle = 0; has_book = 0; has_blankets = 0;
    has_lantern = 0; lantern_lit = 0; has_sword = 0;
    has_keys = 0; has_oars = 0; has_scroll = 0;
    door_open = 0; spider_done = 0; dragon_done = 0;
    rocks_done = 0; trap_open = 0;
    won = 0;
    moves = 0;
    paused = 0;
    frame_no = 0;
    status_show = 0;
    msg_timer = 0;
    move_cool = 0;
    games++;
    game_state = 2;
    mirror_score();
    draw_scene();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, "MAGIC", C_TXT);
    draw_line(1, "MOUNTAIN", C_TXT);
#ifdef SG6
    draw_line(2, "PERGAMINHO", C_TXT);
    draw_line(3, "DA SABEDORIA", C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(4, buf, C_TXT);
    draw_line(5, "H AJUDA", C_TXT);
    draw_line(6, "M/FOGO COMECA", C_TXT);
#else
    draw_small_centered(cy(64), "PE DA MONTANHA");
    draw_small_centered(cy(80), "PERGAMINHO DA");
    draw_small_centered(cy(96), "SABEDORIA");
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_small_centered(cy(116), buf);
    draw_small_centered(cy(140), "H AJUDA");
    draw_small_centered(cy(164), "M/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    static const char *lines[6] = {
        "OPIQ MOVE", "CHAPEU E PORTA",
        "MOEDA E FOICE", "CANA E CORDA",
        "LAGARTO X ARANHA", "GENIO E DRAGAO"
    };
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    for (i = 0; i < 6; i++)
        draw_line(1 + i, lines[i], C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#else
    for (i = 0; i < 6; i++)
        draw_small_centered(cy(36 + i * 16), lines[i]);
    draw_small_centered(cy(172), "M VOLTA");
#endif
}

static void draw_end(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, won ? "SABEDORIA!" : "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_line(1, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "OBJ ", items_found);
    scat(buf, "/15");
    draw_line(2, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(5, buf, C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static void end_game(int victory)
{
    if (game_state != 2)
        return;
    won = victory;
    status_show = 0;
    if (victory) {
        completed++;
        sfx_fanfare();
    } else {
        deaths++;
        sfx_doom();
    }
    mirror_score();
    game_state = 3;
    draw_end();
}

static void check_lantern(void)
{
    if (!lantern_lit && has_lantern && has_matches) {
        lantern_lit = 1;
        set_msg(17);
        sfx_fanfare();
    }
}

static void hurt(int dmg, int msg)
{
    hp -= dmg;
    set_msg(msg);
    sfx_bad();
    if (hp <= 0) {
        hp = 0;
        end_game(0);
    }
    hud_dirty = 1;
}

static void enter_tile(void)
{
    int i, t = tile_at(pos_x, pos_y);
    if (t == 'F' && has_scroll) {      /* escapou! */
        milestone(15);
        end_game(1);
        return;
    }
    if (t == '~')
        milestone(6);                  /* balancou na corda */
    if (t == 'r')
        milestone(13);                 /* remou o bote */
    for (i = 0; i < N_ITEMS; i++) {
        if (item_taken[i]) continue;
        if (item_def[i][1] != pos_x || item_def[i][2] != pos_y)
            continue;
        if (item_def[i][0] == 7 && !has_casket) {
            set_msg(1);                /* lagarto sem caixa */
            sfx_bad();
            continue;
        }
        if (item_def[i][0] == 12 && !lantern_lit) {
            set_msg(18);               /* espada no escuro */
            sfx_bad();
            continue;
        }
        item_taken[i] = 1;
        if (!item_counted[i]) {
            item_counted[i] = 1;
            items_found++;
        }
        switch (item_def[i][0]) {
        case 1: has_hat = 1; milestone(0); set_msg(2); break;
        case 2: has_coin = 1; milestone(2); set_msg(4); break;
        case 3: has_casket = 1; set_msg(1); break;
        case 4: has_carpet = 1; milestone(4); set_msg(7); break;
        case 5: has_shoes = 1; set_msg(10); break;
        case 6: has_matches = 1; set_msg(1); break;
        case 7: has_lizard = 1; milestone(7); set_msg(12); break;
        case 8: has_bottle = 1; milestone(9); set_msg(14); break;
        case 9: has_book = 1; milestone(10); set_msg(15); break;
        case 10: has_blankets = 1; set_msg(16); break;
        case 11: has_lantern = 1; set_msg(17); break;
        case 12: has_sword = 1; set_msg(19); break;
        case 13: has_keys = 1; set_msg(1); break;
        case 14: has_oars = 1; set_msg(1); break;
        case 15: has_scroll = 1; milestone(14); set_msg(22); break;
        }
        sfx_ok();
        check_lantern();
        mirror_score();
    }
    hud_dirty = 1;
}

static void interact(void)
{
    static const signed char dirs[4][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };
    int i, ox, oy;
    for (i = 0; i < 4; i++) {
        int nx = pos_x + dirs[i][0];
        int ny = pos_y + dirs[i][1];
        int t = tile_at(nx, ny);
        if (t == 'D' && has_hat) {     /* puxa a porta */
            map_tiles[ny * MW + nx] = '.';
            door_open = 1;
            milestone(1);
            draw_tile(nx, ny);
            set_msg(3);
            sfx_enc();
            if (hud_dirty) draw_hud();
            return;
        }
        if (t == 'd' && has_coin) {    /* anao vende foice */
            has_coin = 0;
            has_scythe = 1;
            milestone(3);
            item_taken[1] = 0;         /* moeda volta ao cofre */
            draw_tile(1, 2);
            set_msg(5);
            sfx_enc();
            if (hud_dirty) draw_hud();
            return;
        }
        if (t == 'B' && has_scythe && !has_cane) {
            has_cane = 1;              /* foice no bambu */
            milestone(5);
            set_msg(9);
            sfx_enc();
            if (hud_dirty) draw_hud();
            return;
        }
        if (t == 'T' && !trap_open) {  /* levanta alcapao */
            map_tiles[ny * MW + nx] = '.';
            trap_open = 1;
            draw_tile(nx, ny);
            set_msg(15);
            sfx_enc();
            if (hud_dirty) draw_hud();
            return;
        }
        if (t == 'R' && has_bottle) {  /* genio move pedras */
            map_tiles[ny * MW + nx] = '.';
            rocks_done = 1;
            milestone(11);
            draw_tile(nx, ny);
            set_msg(20);
            sfx_enc();
            if (hud_dirty) draw_hud();
            return;
        }
    }
    if (has_carpet) {                  /* SAY RETURN */
        ox = pos_x; oy = pos_y;
        pos_x = 2; pos_y = 2;          /* cofre */
        set_msg(8);
        sfx_enc();
        draw_tile(ox, oy);
        draw_tile(pos_x, pos_y);
        if (hud_dirty) draw_hud();
        return;
    }
    enter_tile();
    if (game_state == 2 && hud_dirty)
        draw_hud();
}

static void try_move(int dx, int dy)
{
    int nx = pos_x + dx, ny = pos_y + dy, t, ox = pos_x, oy = pos_y;
    t = tile_at(nx, ny);
    if (t == '#' || t == 'B' || t == 'd' || t == 'T'
        || t == 'R' || t == 'D') {
        sfx_bad();
        return;
    }
    if (t == '~' && !(has_cane && has_shoes)) {
        hurt(10, 11);                  /* fenda sem corda */
        return;
    }
    if (t == 'S') {
        if (!has_lizard) {
            hurt(25, 13);              /* aranha venenosa */
            return;
        }
        has_lizard = 0;                /* lagarto come aranha */
        spider_done = 1;
        milestone(8);
        map_tiles[ny * MW + nx] = '.';
        set_msg(12);
        sfx_enc();
    }
    if (t == 'c' && !has_blankets) {
        set_msg(16);
        sfx_bad();
        return;
    }
    if (t == 'G') {
        if (!has_sword) {
            hurt(25, 21);              /* dragao */
            return;
        }
        dragon_done = 1;
        milestone(12);
        map_tiles[ny * MW + nx] = '.';
        set_msg(19);
        sfx_enc();
    }
    if (t == 'L') {
        if (!has_keys) {
            set_msg(23);
            sfx_bad();
            return;
        }
        map_tiles[ny * MW + nx] = '.'; /* codigo ABC */
        set_msg(3);
        sfx_ok();
    }
    if (t == 'r' && !has_oars) {
        set_msg(1);
        sfx_bad();
        return;
    }
    pos_x = nx;
    pos_y = ny;
    moves++;
    ay_tone(1, 200, 6);
    sound_timer = 2;
    enter_tile();
    if (game_state != 2)
        return;
    draw_tile(ox, oy);
    draw_tile(pos_x, pos_y);
    if (hud_dirty)
        draw_hud();
}

static void step_game(int input, int fire_edge, int ev)
{
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (msg_timer > 0 && --msg_timer == 0)
        hud_dirty = 1;
    if (move_cool > 0)
        move_cool--;
    if (control_joystick_mode) {
        if (move_cool > 0) {
        } else if (input & MOVE_LEFT) {
            try_move(-1, 0); move_cool = 30;
        } else if (input & MOVE_RIGHT) {
            try_move(1, 0); move_cool = 30;
        } else if (input & MOVE_UP) {
            try_move(0, -1); move_cool = 30;
        } else if (input & MOVE_DOWN) {
            try_move(0, 1); move_cool = 30;
        } else if (fire_edge) {
            interact();
        }
    } else if (ev == 'O' || ev == '5') {
        try_move(-1, 0);
    } else if (ev == 'P' || ev == '8') {
        try_move(1, 0);
    } else if (ev == 'I' || ev == '7') {
        try_move(0, -1);
    } else if (ev == 'Q' || ev == '6') {
        try_move(0, 1);
    } else if (ev == 'M' || ev == '\\') {
        interact();
    }
    if (hud_dirty && game_state == 2)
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
    score = 0;
    hi_score = 0;
    hp = 100;
    pos_x = 5;
    pos_y = 5;
    items_found = 0;
    has_hat = 0; has_coin = 0; has_scythe = 0;
    has_casket = 0; has_carpet = 0; has_cane = 0;
    has_shoes = 0; has_matches = 0; has_lizard = 0;
    has_bottle = 0; has_book = 0; has_blankets = 0;
    has_lantern = 0; lantern_lit = 0; has_sword = 0;
    has_keys = 0; has_oars = 0; has_scroll = 0;
    door_open = 0; spider_done = 0; dragon_done = 0;
    rocks_done = 0; trap_open = 0; ms_done = 0;
    won = 0;
    deaths = 0;
    completed = 0;
    paused = 0;
    frame_no = 0;
    games = 0;
    moves = 0;
    status_show = 0;
    hud_dirty = 0;
    scene_dirty = 0;
    sound_timer = 0;
    msg_id = 0;
    msg_timer = 0;
    move_cool = 0;
    for (i = 0; i < MW * MH; i++)
        map_tiles[i] = '.';
    for (i = 0; i < N_ITEMS; i++)
        item_taken[i] = 0;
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
