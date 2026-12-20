/*
 * THE VALLEY ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: o manual
 * da ASP/Argus Press Software (1983) lista o ZX81 entre as
 * versoes e da os controles por numerais como teclado
 * numerico; o jogo nasceu como listagem na Computing Today
 * de abril de 1982 e foi comercializado para varios micros.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000), das descricoes publicas: cinco classes, vale
 * com caminho seguro entre castelos, floresta, pantano e
 * Torre Negra, combate em tempo real com golpes e magias,
 * Amuleto de Alarian, seis pedras e Elmo de Evanna.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou som
 * do original foi copiado. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 28 do conjunto ZX 81 - MC 1000. Padrao das
 * sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). Tres
 * versoes: CG6 colorida (128x192, CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6). BSS abaixo
 * de $4000 (16 KB). Sem soma de comparacoes booleanas.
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
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    3
#define C_PLAYER  0
#define C_MON   1
#define C_ACC    1
#define C_TREAS    1
#define C_DANGER   3
#define BG_BYTE   0xAA
#define C_LINE 1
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
 * THE VALLEY: escolha 1 de 5 classes (mago, pensador,
 * barbaro, guerreiro, clerigo) com tetos distintos de
 * combate/psi/stamina. O vale tem caminho seguro entre dois
 * castelos seguros e simbolos de floresta, pantano e Torre
 * Negra. Floresta/pantano tem lago com ilha (covil de
 * Vounim / Templo de Y'Nagioth); sai-se pela borda apos
 * ficar ~5 turnos. Torre: varios andares, escadas nos
 * cantos, portal so no terreo. Encontros fora do caminho:
 * atacar/recuar as vezes, golpe na cabeca/corpo/membros em
 * tempo real, magias Sleepit/Psi-Lance/Crispit com os
 * requisitos do manual; espectros (forca fisica 0) so caem
 * com magia. Amuleto de Alarian no templo, 6 pedras na
 * ordem na torre (3o andar em diante, com o amuleto), Elmo
 * de Evanna no covil so com rating > 25; voltar ao castelo
 * com o elmo vence. Rating 0-28 pela experiencia+tesouro.
 * Castelo restaura combate/psi ao nivel base ou encerra a
 * expedicao (salvar em fita nao implementado). */
#define COLS 16
#define ROWS 20
#define GY0 16

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int scenario;     /* 0 vale 1 floresta 2 pantano 3 torre 4 templo 5 covil */
int floor_no, lives, score, hi_score;
int px, py, facing, paused;
int cls, combat, psi, stamina, treasure, experience, turns;
int amulet, stones, helm, rating, kills, deaths, completed;
int games, frame_no, pickups, encounters, spells_cast, retreats;
int in_combat, mon_kind, mon_str, mon_psi, combat_phase;
int castle_prompt, rating_show, reincarnated, won;
unsigned char cave[COLS * ROWS];
static int hud_dirty, sound_timer, msg_id, msg_timer;
static int last_cell, unsafe_steps, entered_turn, spell_mode;
static int combat_timer, combat_cool, prev_cx, prev_cy;
static unsigned int rng_state;

static const signed char dir_x[4] = {1, -1, 0, 0};
static const signed char dir_y[4] = {0, 0, -1, 1};
static const char *cls_name[5] = {
    "MAGO", "PENSADOR", "BARBARO", "GUERREIRO", "CLERIGO"
};
static const unsigned char cls_combat[5] = {30, 40, 80, 65, 50};
static const unsigned char cls_psi[5] = {90, 70, 20, 35, 55};
static const unsigned char cls_sta[5] = {60, 70, 90, 80, 75};
static const char *mon_name[12] = {
    "ORC", "GOBLIN", "HARPIA", "DIABRETE", "LOBO",
    "CENTAURO", "MINOTAURO", "GIGANTE", "KRAKEN", "DRAGAO",
    "ESPECTRO", "ESPECTRO ANEL"
};
static const unsigned char mon_base_str[12] = {
    18, 24, 22, 28, 20, 34, 42, 55, 48, 70, 0, 0
};
static const unsigned char mon_base_psi[12] = {
    0, 0, 0, 30, 0, 0, 0, 0, 20, 40, 60, 85
};
static const char *msg_text[12] = {
    "", "TESOURO!", "PODER!", "FIQUE 5 TURNOS",
    "AMULETO!", "PEDRA!",
    "ELMO!", "CASTELO SEGURO", "SEM EFEITO!",
    "MAGIA FALHOU", "REENCARNADO!", "AGUA -1"
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void update_rating(void)
{
    rating = experience / 400 + treasure / 50;
    if (rating > 28) rating = 28;
    score = experience + treasure;
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void set_msg(int id)
{
    msg_id = id;
    msg_timer = 120;
    hud_dirty = 1;
}

static int pcx(void) { return px / 8; }
static int pcy(void) { return (py - GY0) / 8; }

static unsigned char cell_at(int x, int y)
{
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS)
        return 1;
    return cave[y * COLS + x];
}

static void set_cell(int x, int y, unsigned char v)
{
    if (x >= 0 && x < COLS && y >= 0 && y < ROWS)
        cave[y * COLS + x] = v;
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
        ((volatile unsigned char *)0x8000)[448 + i] = 0;
    }
    buf[0] = 0; hud_pair(buf, "T", treasure);
    mini_text(1, 0, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "X", experience);
    mini_text(24, 0, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "R", rating);
    mini_text(52, 0, buf, C_TXT);
    buf[0] = 0;
    hud_pair(buf, "C", combat);
    hud_pair(buf, " P", psi);
    hud_pair(buf, " S", stamina);
    mini_text(1, 45, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    rect(0, 176, 128, 16, C_BG);
    buf[0] = 0; hud_pair(buf, "TES ", treasure);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "EXP ", experience);
    draw_text_xy(48, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "RAT ", rating);
    draw_text_xy(96, 2, buf, C_TXT, 1);
    buf[0] = 0;
    hud_pair(buf, "COM ", combat);
    hud_pair(buf, " PSI ", psi);
    hud_pair(buf, " STA ", stamina);
    draw_text_xy(2, 178, buf, C_TXT, 1);
    if (msg_timer > 0)
        draw_text_xy(2, 186, msg_text[msg_id], C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* desenho das celulas por tabela: dx,dy,w,h,cor(logica)
 * 0 fundo 1 texto 2 parede 3 jogador 4 destaque 5 tesouro
 * 6 perigo; 255 termina a celula */
static const unsigned char cell_art[] = {
    255,                                        /* 0 chao */
    3,4,2,4,2, 1,0,6,5,3, 255,                 /* 1 arvore */
    2,3,4,3,5, 3,1,2,2,5, 255,                 /* 2 tesouro */
    3,0,2,8,4, 0,3,8,2,4, 255,                 /* 3 poder */
    1,2,6,6,1, 1,0,2,2,1, 5,0,2,2,1, 3,5,2,3,0, 255,
    3,4,2,4,2, 0,0,8,5,3, 255,                 /* 5 floresta */
    0,2,8,2,4, 0,5,8,2,4, 3,0,2,2,3, 255,     /* 6 pantano */
    2,0,4,8,2, 1,0,6,2,2, 3,3,2,2,5, 255,     /* 7 torre */
    1,2,6,6,2, 3,0,2,2,5, 3,4,2,4,0, 255,     /* 8 templo */
    1,0,6,8,4, 3,2,2,6,0, 255,                 /* 9 portal */
    1,6,6,1,4, 3,4,4,1,4, 5,2,2,1,4, 3,0,2,2,1, 255,
    1,2,6,1,4, 3,4,4,1,4, 5,6,2,1,4, 255,     /* 11 desce */
    0,0,8,8,4, 1,2,3,1,1, 4,5,3,1,1, 255,     /* 12 agua */
    2,2,4,4,5, 3,3,2,2,6, 3,0,2,2,1, 255,     /* 13 amuleto */
    0,3,8,2,5, 255                             /* 16 caminho */
};
static const unsigned char cell_cols[7] = {
    C_BG, C_TXT, C_WALL, C_PLAYER, C_ACC, C_TREAS, C_DANGER
};
/* deslocamento de cada celula em cell_art (14/15=reliquia,
 * 16=caminho, 17=borda) */
static const unsigned char cell_off[18] = {
    0, 1, 12, 23, 34, 55, 66, 82, 98, 114, 125, 146, 162,
    178, 178, 178, 194, 114
};
static void draw_cell(int x, int y)
{
    int gx = x * 8, gy = GY0 + y * 8;
    const unsigned char *a = cell_art + cell_off[cell_at(x, y)];
    rect(gx, gy, 8, 8, C_BG);
    while (*a != 255) {
        int dx = *a++;
        int dy = *a++;
        int w = *a++;
        int h = *a++;
        rect(gx + dx, gy + dy, w, h, cell_cols[*a++]);
    }
}

static void draw_player(void)
{
    rect(px - 2, py - 4, 5, 3, C_TREAS);
    rect(px - 2, py - 1, 5, 4, C_PLAYER);
    rect(px - 2, py + 3, 2, 2, C_PLAYER);
    rect(px + 1, py + 3, 2, 2, C_PLAYER);
    rect(px + dir_x[facing] * 4 - 1, py + dir_y[facing] * 4 - 1,
         2, 2, C_TXT);
}

static void erase_cell(int cx, int cy)
{
    /* desenho incremental: so a celula anterior e o jogador */
    if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS)
        draw_cell(cx, cy);
    draw_player();
}

static void draw_scene(void)
{
    int x, y;
    clear_screen();
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            draw_cell(x, y);
    draw_hud();
    draw_player();
}

static void scatter(int n, unsigned char what, int seed)
{
    int i, x, y;
    for (i = 0; i < n; i++) {
        x = 1 + (seed + i * 5) % 14;
        y = 1 + (seed * 3 + i * 7) % 18;
        if (cell_at(x, y) == 0)
            set_cell(x, y, what);
    }
}

static void fill_cells(int x0, int y0, int x1, int y1,
                       unsigned char v)
{
    int x, y;
    for (y = y0; y <= y1; y++)
        for (x = x0; x <= x1; x++)
            set_cell(x, y, v);
}

static void build_scenario(void)
{
    unsigned char border = (scenario == 1 || scenario == 2)
        ? 17 : 1;
    fill_cells(0, 0, 15, 19, 0);
    fill_cells(0, 0, 15, 0, border);
    fill_cells(0, 19, 15, 19, border);
    fill_cells(0, 0, 0, 19, border);
    fill_cells(15, 0, 15, 19, border);
    if (scenario == 0) {                       /* o vale */
        fill_cells(1, 10, 14, 10, 16);
        scatter(14, 1, 3);
        scatter(5, 2, 7);
        scatter(2, 3, 11);
        set_cell(1, 10, 4);
        set_cell(14, 10, 4);
        set_cell(4, 4, 5);
        set_cell(11, 4, 6);
        set_cell(8, 15, 7);
        set_cell(2, 10, 16);
    } else if (scenario == 1 || scenario == 2) {
        scatter(26, 1, scenario * 4 + 1);
        fill_cells(5, 7, 10, 12, 12);          /* lago */
        fill_cells(6, 8, 9, 11, 0);            /* ilha */
        scatter(4, 2, 5 + scenario);
        scatter(1, 3, 9);
        set_cell(8, 9, 8);
    } else if (scenario == 3) {                /* Torre Negra */
        scatter(10, 1, floor_no * 3 + 2);
        scatter(3, 2, floor_no + 4);
        if (floor_no == 1)
            set_cell(2, 18, 9);
        if (floor_no < 8)
            set_cell(floor_no & 1 ? 14 : 1, 1, 10);
        if (floor_no > 1)
            set_cell(floor_no & 1 ? 1 : 14, 18, 11);
        if (amulet && stones < 6 && floor_no == stones + 3)
            set_cell(8, 9, 14);
    } else {                                   /* templo/covil */
        scatter(12, 1, scenario * 6);
        scatter(4, 2, scenario + 2);
        set_cell(1, 18, 9);
        if (scenario == 4 && !amulet)
            set_cell(8, 3, 13);
        if (scenario == 5 && !helm && rating > 25)
            set_cell(8, 3, 15);
    }
    if (cell_at(pcx(), pcy()) == 1)
        set_cell(pcx(), pcy(), 0);
}

static void enter_scenario(int sc, int cx, int cy)
{
    scenario = sc;
    px = cx * 8 + 4;
    py = GY0 + cy * 8 + 4;
    facing = 0;
    build_scenario();
    last_cell = pcy() * COLS + pcx();
    prev_cx = cx;
    prev_cy = cy;
    entered_turn = turns;
    unsafe_steps = 0;
    hud_dirty = 1;
    draw_scene();
}

static void setup_game(void)
{
    combat = cls_combat[cls];
    psi = cls_psi[cls];
    stamina = cls_sta[cls];
    treasure = 0;
    experience = 0;
    turns = 0;
    amulet = 0;
    stones = 0;
    helm = 0;
    rating = 0;
    kills = 0;
    pickups = 0;
    encounters = 0;
    spells_cast = 0;
    retreats = 0;
    in_combat = 0;
    castle_prompt = 0;
    rating_show = 0;
    reincarnated = 0;
    won = 0;
    paused = 0;
    frame_no = 0;
    msg_timer = 0;
    floor_no = 1;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    update_rating();
    enter_scenario(0, 2, 10);
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    scenario = 0;
    px = 20;
    py = GY0 + 84;
    facing = 0;
    draw_line(0, "THE VALLEY", C_TXT);
#ifdef SG6
    for (i = 0; i < 5; i++) {
        scopy(buf, i == cls ? "- " : "  ");
        num_to_str(num, i + 1); scat(buf, num);
        scat(buf, " "); scat(buf, cls_name[i]);
        draw_line(1 + i, buf, C_TXT);
    }
    draw_line(6, "H AJUDA", C_TXT);
    draw_line(7, "M/FOGO COMECA", C_TXT);
#else
    draw_small_centered(cy(28), "CLASSE 1-5");
    for (i = 0; i < 5; i++) {
        scopy(buf, i == cls ? "- " : "  ");
        num_to_str(num, i + 1); scat(buf, num);
        scat(buf, " "); scat(buf, cls_name[i]);
        draw_small_centered(cy(46 + i * 12), buf);
    }
    draw_small_centered(cy(124), "RELIQUIAS DO VALE");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(cy(142), buf);
    draw_small_centered(cy(170), "H AJUDA M COMECA");
#endif
}

static void draw_help(void)
{
    static const char *lines[5] = {
        "O P I Q MOVE",
        "CAMINHO SEGURO",
        "A R H B L",
        "S MAGIA 1 2 3",
        "E RATING"
    };
    int i;
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    for (i = 0; i < 5; i++)
        draw_line(1 + i, lines[i], C_TXT);
    draw_line(6, "M VOLTA", C_TXT);
#else
    for (i = 0; i < 5; i++)
        draw_small_centered(cy(40 + i * 16), lines[i]);
    draw_small_centered(cy(172), "M OU FOGO VOLTA");
#endif
}

static void draw_num_line(int row, const char *label, int v)
{
    char buf[40], num[10];
    scopy(buf, label);
    num_to_str(num, v); scat(buf, num);
    draw_line(row, buf, C_TXT);
}

static void draw_end(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, won ? "VALE SALVO!" : "FIM DE JOGO", C_TXT);
    draw_num_line(2, "RATING ", rating);
    buf[0] = 0;
    hud_pair(buf, "TES ", treasure);
    hud_pair(buf, " EXP ", experience);
    draw_line(4, buf, C_TXT);
    draw_num_line(5, "TURNOS ", turns);
    draw_num_line(6, "RECORD ", hi_score);
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
}

static void end_game(int victory)
{
    if (game_state != 2)
        return;
    won = victory;
    in_combat = 0;
    castle_prompt = 0;
    update_rating();
    if (victory) {
        completed++;
        sfx_fanfare();
    } else {
        deaths++;
        sfx_doom();
    }
    game_state = 3;
    draw_end();
}

static void hurt_player(int dmg)
{
    stamina -= dmg;
    if (dmg > 10 && combat > 5)
        combat -= 2;
    hud_dirty = 1;
    if (stamina <= 0) {
        if (amulet && stones >= 6 && !reincarnated) {
            reincarnated = 1;
            stamina = cls_sta[cls] / 2;
            set_msg(10);
            in_combat = 0;
            floor_no = 1;
            enter_scenario(0, 2, 10);
            sfx_fanfare();
        } else
            end_game(0);
    }
}

static void draw_combat(void)
{
    char buf[40], num[10];
    rect(8, 52, 112, 76, C_BG);
    rect(8, 52, 112, 2, C_DANGER);
    rect(8, 126, 112, 2, C_DANGER);
    scopy(buf, "FORCA "); num_to_str(num, mon_str); scat(buf, num);
    scat(buf, " PSI "); num_to_str(num, mon_psi); scat(buf, num);
#ifdef SG6
    draw_line(2, mon_name[mon_kind], C_TXT);
    draw_line(3, buf, C_TXT);
    draw_line(4, combat_phase == 0 ? "A ATACA R RECUA"
        : spell_mode ? "MAGIA 1 2 3" : "H B L GOLPE", C_TXT);
    if (combat_phase != 0 && !spell_mode)
        draw_line(5, "S MAGIA", C_TXT);
#else
    draw_small_centered(cy(60), mon_name[mon_kind]);
    draw_small_centered(cy(74), buf);
    draw_small_centered(cy(88), combat_phase == 0
        ? "A ATACA  R RECUA"
        : spell_mode ? "1 SLEEPIT 2 LANCE 3 CRISP"
        : "H CABECA B CORPO L MEMBROS");
    if (combat_phase != 0 && !spell_mode)
        draw_small_centered(cy(100), "S MAGIA");
#endif
    draw_hud();
}

static void start_combat(void)
{
    int diff = scenario == 3 ? floor_no : scenario;
    encounters++;
    mon_kind = (int)(rnd() % 8);
    if (scenario == 2 && (rnd() & 3) == 0)
        mon_kind = 8;                          /* Kraken */
    if (scenario == 3 && floor_no >= 5 && (rnd() & 3) == 0)
        mon_kind = 9;                          /* Dragao */
    if ((scenario >= 3) && (rnd() % 5) == 0)
        mon_kind = 10 + (rnd() & 1);          /* espectros */
    mon_str = mon_base_str[mon_kind] + diff * 4;
    if (mon_base_str[mon_kind] == 0)
        mon_str = 0;
    mon_psi = mon_base_psi[mon_kind] + diff * 3;
    in_combat = 1;
    spell_mode = 0;
    combat_phase = (rnd() & 1) ? 0 : 1;        /* surpresa ou nao */
    combat_timer = 150;
    combat_cool = 10;
    sfx_enc();
    draw_combat();
}

static void finish_combat(int exp_gain)
{
    in_combat = 0;
    spell_mode = 0;
    experience += exp_gain;
    update_rating();
    draw_scene();
}

static void monster_hits(void)
{
    int dmg;
    if (mon_str == 0) {                        /* espectro: psi */
        if (mon_psi <= 0) {
            finish_combat(50);                 /* esgotou-se */
            return;
        }
        mon_psi -= 15;
        dmg = 4 + (int)(rnd() % 6);
    } else {
        dmg = 2 + (int)(rnd() % 8) + mon_str / 12;
        if ((int)(rnd() % 100) < combat / 2)
            dmg = 0;                           /* esquivou */
    }
    if (dmg > 0) {
        sfx_bad();
        hurt_player(dmg);
    } else
        sfx_ok();
    combat_timer = 150;
    if (game_state == 2 && in_combat)
        draw_combat();
}

static void strike(int zone)                   /* 0 cab 1 corpo 2 memb */
{
    int hit_chance = zone == 0 ? 45 : zone == 1 ? 75 : 60;
    int dmg;
    if (mon_str == 0) {
        set_msg(8);
        sfx_bad();
        monster_hits();
        return;
    }
    if ((int)(rnd() % 100) >= hit_chance + combat / 4) {
        sfx_bad();
        monster_hits();
        return;
    }
    dmg = 4 + combat / 6 + (int)(rnd() % 8);
    if (zone == 0) dmg += 8;
    if (zone == 2) dmg = dmg * 2 / 3;
    mon_str -= dmg;
    ay_tone(1, 160, 8);
    sound_timer = 3;
    if (mon_str <= 0) {
        kills++;
        sfx_fanfare();
        finish_combat(80 + mon_base_str[mon_kind] * 3
                      + (scenario == 3 ? floor_no * 40 : 0));
        return;
    }
    monster_hits();
}

static void cast_spell(int n)
{
    int cost, dmg;
    spells_cast++;
    spell_mode = 0;
    if (n == 1) {                              /* Sleepit */
        if (stamina <= 5) {
            set_msg(9);
            monster_hits();
            return;
        }
        stamina -= 5;
        kills++;
        sfx_ok();
        finish_combat(40 + mon_base_str[mon_kind]);
        return;
    }
    cost = n == 2 ? 20 : 30;
    dmg = n == 2 ? 25 : 60;
    if ((n == 2 && (psi < 49 || experience < 1000
                    || mon_psi == 0))
        || (n == 3 && (psi <= 77 || experience < 5000))) {
        set_msg(9);
        sfx_bad();
        monster_hits();
        return;
    }
    psi -= cost;
    mon_psi -= dmg + 15;
    if (mon_str > 0)
        mon_str -= dmg;
    ay_tone(1, 90, 10);
    sound_timer = 5;
    if ((mon_base_str[mon_kind] == 0 && mon_psi <= 0)
        || (mon_base_str[mon_kind] > 0 && mon_str <= 0)) {
        kills++;
        sfx_fanfare();
        finish_combat(n == 2 ? 300 : 200);
        return;
    }
    monster_hits();
}

static void combat_key(int ev, int input, int fire_edge)
{
    int act = 0;   /* 1 atacar 2 recuar 3-5 golpe 6 magia 7-9 spell */
    if (combat_cool > 0)
        return;
    if (control_joystick_mode) {
        if (fire_edge && (input & MOVE_LEFT)) act = 2;
        else if (input & MOVE_UP) act = 3;
        else if (input & MOVE_DOWN) act = 5;
        else if (fire_edge && (input & MOVE_RIGHT)) act = 7;
        else if (fire_edge) act = combat_phase == 0 ? 1 : 4;
    } else if (ev == 'A') act = 1;
    else if (ev == 'R') act = 2;
    else if (ev == 'H') act = 3;
    else if (ev == 'B') act = 4;
    else if (ev == 'L') act = 5;
    else if (ev == 'S') act = 6;
    else if (ev >= '1' && ev <= '3') act = 6 + ev - '0';
    if (!act)
        return;
    combat_cool = 12;
    if (combat_phase == 0) {
        if (act == 1) {
            combat_phase = 1;
            draw_combat();
        } else if (act == 2) {
            if (!control_joystick_mode && (rnd() & 3) == 0) {
                set_msg(8);
                combat_phase = 1;
                monster_hits();
            } else {
                retreats++;
                finish_combat(0);
            }
        }
        return;
    }
    if (spell_mode) {
        if (act >= 7)
            cast_spell(act - 6);
        return;
    }
    if (act >= 3 && act <= 5)
        strike(act - 3);
    else if (act == 6) {
        spell_mode = 1;
        draw_combat();
    } else if (act == 7 && control_joystick_mode)
        cast_spell(1);
}

static void draw_rating(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, "RATING", C_TXT);
    draw_num_line(1, "", rating);
    buf[0] = 0;
    scat(buf, "AMULETO ");
    scat(buf, amulet ? "SIM" : "NAO");
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "PEDRAS ", stones);
    buf[0] = 0;
    scat(buf, "ELMO ");
    scat(buf, helm ? "SIM" : "NAO");
    draw_line(5, buf, C_TXT);
    draw_num_line(6, "TURNOS ", turns);
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
}

static void draw_castle(void)
{
    rect(8, 56, 112, 64, C_BG);
    rect(8, 56, 112, 2, C_TREAS);
#ifdef SG6
    draw_line(3, "CASTELO SEGURO", C_TXT);
    draw_line(4, "E REENTRA", C_TXT);
    draw_line(5, "L DEIXA O VALE", C_TXT);
#else
    draw_small_centered(cy(66), "CASTELO SEGURO");
    draw_small_centered(cy(84), "E: REENTRAR");
    draw_small_centered(cy(100), "L: DEIXAR O VALE");
#endif
    draw_hud();
}

static int blocked(int x, int y)
{
    return cell_at((x - 3) / 8, (y - 3 - GY0) / 8) == 1
        || cell_at((x + 3) / 8, (y - 3 - GY0) / 8) == 1
        || cell_at((x - 3) / 8, (y + 3 - GY0) / 8) == 1
        || cell_at((x + 3) / 8, (y + 3 - GY0) / 8) == 1;
}

static void step_player(int input)
{
    int ox = px, oy = py;
    if ((frame_no & 1) == 0)
        return;
    if (input & MOVE_LEFT) {
        facing = 1;
        if (!blocked(px - 1, py)) px--;
    }
    if (input & MOVE_RIGHT) {
        facing = 0;
        if (!blocked(px + 1, py)) px++;
    }
    if (input & MOVE_UP) {
        facing = 2;
        if (!blocked(px, py - 1)) py--;
    }
    if (input & MOVE_DOWN) {
        facing = 3;
        if (!blocked(px, py + 1)) py++;
    }
    if (px != ox || py != oy)
        erase_cell(ox / 8, (oy - GY0) / 8);
}

static int stay_ok(void)
{
    if (turns - entered_turn >= 5)
        return 1;
    set_msg(3);
    return 0;
}

static void check_cell(void)
{
    int cx = pcx(), cy = pcy();
    int idx = cy * COLS + cx;
    unsigned char c = cell_at(cx, cy);
    if (idx == last_cell)
        return;
    prev_cx = last_cell % COLS;
    prev_cy = last_cell / COLS;
    last_cell = idx;
    turns++;
    if (c == 2 || c == 3 || (c >= 13 && c <= 15)) {         /* coletaveis */
        if (c == 2) {
            treasure += 20 + (int)(rnd() % 40);
            update_rating();
        } else if (c == 3) {
            if (combat < cls_combat[cls] + 20) combat += 5;
            if (psi < cls_psi[cls] + 20) psi += 5;
            if (stamina < cls_sta[cls]) stamina += 10;
            sfx_ok();
        } else {
            if (c == 13) amulet = 1;
            if (c == 14) stones++;
            if (c == 15) helm = 1;
            sfx_fanfare();
        }
        pickups++;
        set_cell(cx, cy, scenario == 0 && cy == 10 ? 16 : 0);
        set_msg(c == 2 ? 1 : c == 3 ? 2 : c - 9);
        erase_cell(cx, cy);
        return;
    }
    if (scenario == 0 && c >= 5 && c <= 7) {
        if (c == 7) floor_no = 1;
        enter_scenario(c - 4, 8, 18);
        return;
    }
    if ((scenario == 1 || scenario == 2) && c == 8) {
        if (cell_at(prev_cx, prev_cy) == 12) {
            set_msg(8);                        /* so da terra */
            px = prev_cx * 8 + 4;
            py = GY0 + prev_cy * 8 + 4;
            last_cell = prev_cy * COLS + prev_cx;
            draw_scene();
            return;
        }
        enter_scenario(scenario == 1 ? 5 : 4, 8, 18);
        return;
    }
    if ((scenario == 1 || scenario == 2) && c == 17) {
        if (!stay_ok()) {
            enter_scenario(scenario, 8, 18);
            return;
        }
        enter_scenario(0, scenario == 1 ? 4 : 11, 6);
        return;
    }
    if (c == 9 && stay_ok()) {
        if (scenario == 3)
            enter_scenario(0, 8, 17);
        else
            enter_scenario(scenario == 4 ? 2 : 1, 8, 12);
        return;
    }
    if (scenario == 3 && c == 10 && floor_no < 8) {
        floor_no++;
        enter_scenario(3, (floor_no & 1) ? 1 : 14, 18);
        return;
    }
    if (scenario == 3 && c == 11 && floor_no > 1) {
        floor_no--;
        enter_scenario(3, (floor_no & 1) ? 14 : 1, 1);
        return;
    }
    if (scenario == 0 && c == 4) {
        if (helm) {
            experience += 2000;
            end_game(1);
            return;
        }
        castle_prompt = 1;
        set_msg(7);
        draw_castle();
        return;
    }
    if (c == 12) {
        set_msg(11);
        hurt_player(1);
        if (game_state != 2)
            return;
    }
    if (scenario == 0 && c == 16)
        return;                                /* seguro */
    if (++unsafe_steps >= 6) {
        unsafe_steps = 0;
        start_combat();
    }
}

static void step_game(int input, int fire_edge, int ev)
{
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (msg_timer > 0 && --msg_timer == 0)
        hud_dirty = 1;
    if (rating_show) {
        if (ev == 'M' || ev == '9' || ev == 'E'
            || ev == '\\') {
            rating_show = 0;
            draw_scene();
        }
        return;
    }
    if (castle_prompt) {
        if (ev == 'L'
            || (control_joystick_mode && fire_edge
                && (input & MOVE_DOWN))) {
            castle_prompt = 0;
            end_game(helm ? 1 : 0);
            if (!helm)
                won = 0;
            return;
        }
        if (ev == 'E' || ev == 'M'
            || (control_joystick_mode && fire_edge)) {
            castle_prompt = 0;
            if (combat < cls_combat[cls])
                combat = cls_combat[cls];
            if (psi < cls_psi[cls])
                psi = cls_psi[cls];
            enter_scenario(0, pcx() < 8 ? 2 : 13, 10);
        }
        return;
    }
    if (in_combat) {
        if (combat_cool > 0)
            combat_cool--;
        combat_key(ev, input, fire_edge);
        if (in_combat && game_state == 2) {
            if (--combat_timer <= 0)
                monster_hits();
            else if ((frame_no & 31) == 0)
                draw_combat();
        }
        if (hud_dirty && game_state == 2 && !in_combat)
            draw_hud();
        return;
    }
    if (ev == 'E') {
        rating_show = 1;
        update_rating();
        draw_rating();
        return;
    }
    step_player(input);
    check_cell();
    if (hud_dirty && game_state == 2 && !in_combat
        && !castle_prompt)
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
    scenario = 0; floor_no = 1;
    lives = 1;
    score = 0;
    hi_score = 0;
    px = 12; py = GY0 + 12; facing = 0;
    cls = 3; combat = 65; psi = 35; stamina = 80;
    treasure = 0; experience = 0; turns = 0;
    amulet = 0; stones = 0; helm = 0; rating = 0; won = 0;
    kills = 0; deaths = 0; completed = 0; games = 0;
    pickups = 0; encounters = 0; spells_cast = 0; retreats = 0;
    in_combat = 0; mon_kind = 0; mon_str = 0; mon_psi = 0;
    combat_phase = 0; castle_prompt = 0; rating_show = 0;
    reincarnated = 0;
    paused = 0; frame_no = 0;
    hud_dirty = 0; sound_timer = 0;
    msg_id = 0; msg_timer = 0; last_cell = 0;
    unsafe_steps = 0; entered_turn = 0; spell_mode = 0;
    combat_timer = 0; combat_cool = 0; prev_cx = 0; prev_cy = 0;
    for (i = 0; i < COLS * ROWS; i++)
        cave[i] = 0;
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
            } else if (ev_char >= '1' && ev_char <= '5') {
                cls = ev_char - '1';
                draw_title();
            } else if (ev_char == 'O' || ev_char == 'Y') {
                cls = (cls + 4) % 5;
                draw_title();
            } else if (ev_char == 'P') {
                cls = (cls + 1) % 5;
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
