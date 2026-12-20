/*
 * BLACK STAR ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Substituto declarado do Gorf na sequencia 26: nao se
 * confirmou edicao ZX81 do Gorf nas descricoes publicas
 * (o classico de 1981 consta para arcade e conversoes
 * domesticas posteriores, sem ZX81; no Sinclair, so
 * Spectrum, muito depois). O substituto e um classico
 * ZX81 confirmado em descricao publica: Black Star,
 * da Quicksilva (1983), escrito por M. Sudworth.
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas: voo em
 * primeira pessoa pelo vale/trincheira da base Black
 * Star, mira que se move para os lados, bombas em
 * numero limitado sobre os dutos de energia que passam,
 * acelerar ou frear a nave (mais rapido alcanca mais
 * dutos antes do limite de tempo, mas gasta mais
 * combustivel), radar com as naves que vem atras e
 * mostradores de tempo, bombas, combustivel, potencia,
 * velocidade e pontos; ao fim de uma passagem, nova
 * passagem pelo vale. Nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som do original foi copiado;
 * desenhos e sons sao originais, feitos para o MC-1000.
 * Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 26 do conjunto ZX 81 - MC 1000. Motor no
 * padrao da sequencia 25 (phoenix): modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick. Tres versoes do mesmo fonte: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO, 256x192,
 * preto sobre branco, $80=$9E) e blocos SG6 (-DSG6,
 * 64x48 elementos, $80=$60, letras de bloco; A/S global,
 * sem misturar texto com blocos; EMU1000 nao renderiza
 * SG6). Limite duro 16 KB: BSS abaixo de $4000.
 * Sem soma de comparacoes booleanas (sccz80 miscompila).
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
#define C_WALL    3
#define C_FLOOR   0
#define C_STRIPE  2
#define C_DUCT    1
#define C_SIGHT   1
#define C_BOMB    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_FLOOR   1
#define C_STRIPE  0
#define C_DUCT    0
#define C_SIGHT   0
#define C_BOMB    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    3
#define C_FLOOR   0
#define C_STRIPE  1
#define C_DUCT    1
#define C_SIGHT   3
#define C_BOMB    3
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
    /* Quem comeca escolhe o dispositivo: no modo joystick
     * valem as linhas do joystick 1 (Y1: I sobe=acelera,
     * Q desce=freia, Y esquerda, 1 direita, 9 fogo); no
     * modo teclado valem O/P (ou 5/8), 7 acelera, 6 freia
     * e M atira. Nao misturar: Q e a mesma linha do
     * "baixo" do joystick. */
    int input = 0;
    input_down_held = 0;
    input_fire_joy = 0;
    input_fire_key = 0;
    if (control_joystick_mode) {
        unsigned char y1 = scan_line(0xFD);
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) { input |= MOVE_DOWN; input_down_held = 1; }
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (y1 & 0x20) { input |= MOVE_FIRE; input_fire_joy = 1; }
    } else {
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;    /* 5 */
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;   /* 8 */
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;      /* 7 */
        if (scan_line(0xBF) & 0x10) {                      /* 6 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (scan_line(0xDF) & 0x02) {                      /* M */
            input |= MOVE_FIRE;
            input_fire_key = 1;
        }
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
 * Voo em primeira pessoa pelo vale da base Black Star.
 * A mira (px, y=138) move-se para os lados; 7/cima acelera
 * e 6/baixo freia (velocidade 1..5). Os dutos de energia
 * surgem longe, no centro do vale, e passam cada vez
 * maiores: bomba (uma por vez, estoque limitado) que cair
 * sobre um duto o destroi e pontua mais quanto maior a
 * velocidade. Duto que passa alinhado com a mira bate na
 * nave. A distancia da passagem avanca com a velocidade;
 * o tempo e o combustivel correm sempre, e o combustivel
 * gasta mais depressa quanto maior a velocidade -- correr
 * alcanca mais dutos e fecha a passagem antes do limite,
 * mas pode secar o tanque. O radar (canto superior) mostra
 * o perseguidor que vem atras: devagar ele alcanca e tira
 * potencia, rapido ele fica para tras. Completar a
 * distancia fecha a passagem (bonus pelo tempo restante) e
 * a proxima vem mais longa e com perseguidor mais bravo.
 * Potencia 3; tempo ou combustivel zerados custam potencia
 * e relancam a passagem. Pontos: duto 100 + 25 por ponto
 * de velocidade, bonus de passagem 500 + 10 por segundo
 * restante; potencia extra a cada 5000 pontos. */
#define MAX_D 4
#define SIGHT_Y 138
#define HORIZON 64

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 passagem */
int level, lives, score, hi_score;
int px, py;
int kills, deaths, completed, paused, shots_fired;
int speed, fuel, timer_sec, bombs, distance, run_len;
int ducts_hit, ducts_alive, pursuer_dist, pursuer_active;
int bomb_active, bomb_x, bomb_y;
int grace_timer, games, state_timer, frame_no;
int next_bonus_life;
unsigned char talive[MAX_D];
signed char tlane[MAX_D];
int tz[MAX_D];
static int hud_dirty, sound_timer, speed_cool, fuel_acc;
static int frame_sec, stripe_y[5];
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score)
        hi_score = score;
}

static void add_score(int n)
{
    score += n;
    mirror_score();
    hud_dirty = 1;
    if (score >= next_bonus_life) {
        next_bonus_life += 5000;
        if (lives < 6) {
            lives++;
            sfx_fanfare();
        }
    }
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
#endif

/* fundo do vale: ceu, paredes e piso em perspectiva.
 * Meia-largura do piso cresce do horizonte para a base. */
static int floor_half(int y)
{
    if (y < HORIZON)
        return 0;
    return 6 + (y - HORIZON) / 2;
}

/* apaga um retangulo restaurando o fundo do vale: por
 * linha, intersecta com as zonas (ceu, parede, piso,
 * parede, ceu) e desenha so os trechos -- desenho
 * incremental sem custo por pixel */
static void erase_area(int x, int y, int w, int h)
{
    int j, fh, z0[5], z1[5], k, a, b;
    unsigned char zc[5];
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    for (j = 0; j < h; j++) {
        int yy = y + j;
        if (yy < HORIZON || yy > 185) {
            rect(x, yy, w, 1, C_BG);
            continue;
        }
        fh = floor_half(yy);
        z0[0] = 0;          z1[0] = 64 - fh - 12; zc[0] = C_BG;
        z0[1] = z1[0];      z1[1] = 64 - fh;      zc[1] = C_WALL;
        z0[2] = z1[1];      z1[2] = 64 + fh;      zc[2] = C_FLOOR;
        z0[3] = z1[2];      z1[3] = 64 + fh + 12; zc[3] = C_WALL;
        z0[4] = z1[3];      z1[4] = 128;          zc[4] = C_BG;
        for (k = 0; k < 5; k++) {
            a = z0[k] > x ? z0[k] : x;
            b = z1[k] < x + w ? z1[k] : x + w;
            if (b > a)
                rect(a, yy, b - a, 1, zc[k]);
        }
    }
    if (y < 64) {
        int i;
        for (i = 0; i < 24; i++) {
            int sx = (i * 37 + 11) % 126;
            int sy = 24 + (i * 29) % 36;
            if (sx >= x && sx < x + w && sy >= y && sy < y + h)
                rect(sx, sy, 1, 1, C_TXT);
        }
    }
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 24; i++)
        rect((i * 37 + 11) % 126, 24 + (i * 29) % 36, 1, 1, C_TXT);
}

static void draw_valley(void)
{
    int y, fh;
    for (y = HORIZON; y <= 185; y += 2) {
        fh = floor_half(y);
        rect(64 - fh - 12, y, 12, 2, C_WALL);
        rect(64 - fh, y, fh * 2, 2, C_FLOOR);
        rect(64 + fh, y, 12, 2, C_WALL);
    }
    rect(0, 186, 128, 2, C_TXT);
}

static int duct_x(int i)
{
    int prog = 90 - tz[i];
    return 64 + (int)tlane[i] * prog / 30;
}

static int duct_y(int i)
{
    return 72 + (90 - tz[i]);
}

static int duct_size(int i)
{
    return 3 + (90 - tz[i]) / 10;
}

static void draw_duct_at(int i)
{
    int x = duct_x(i), y = duct_y(i), s = duct_size(i);
    rect(x - s / 2, y - s / 2, s, s, C_DUCT);
    rect(x - 1, y - 1, 2, 2, C_BOMB);
}

static void draw_sight_at(int x, int y)
{
    rect(x - 7, y, 5, 2, C_SIGHT);
    rect(x + 3, y, 5, 2, C_SIGHT);
    rect(x, y - 7, 2, 5, C_SIGHT);
    rect(x, y + 3, 2, 5, C_SIGHT);
    rect(x - 1, y - 1, 3, 3, C_SIGHT);
}

static void draw_radar(void)
{
    int by;
    rect(102, 24, 24, 24, C_BG);
    rect(102, 24, 24, 2, C_TXT);
    rect(102, 46, 24, 2, C_TXT);
    rect(102, 24, 2, 24, C_TXT);
    rect(124, 24, 2, 24, C_TXT);
    rect(113, 26, 2, 20, C_WALL);
    if (pursuer_active) {
        by = 44 - pursuer_dist / 6;
        if (by < 27) by = 27;
        if (by > 43) by = 43;
        rect(112, by, 4, 3, C_BOMB);
    }
    rect(112, 42, 4, 3, C_SIGHT);
}

static void draw_fuel_bar(void)
{
#ifdef SG6
    rect_el(1, 46, 32, 1, C_BG);
    rect_el(1, 46, fuel / 4, 1, C_DUCT);
#else
    rect(2, 189, 64, 2, C_BG);
    rect(2, 189, fuel * 64 / 100, 2, C_DUCT);
#endif
}

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
#asm
    push bc
    push de
    push hl
    ld hl, 0x8000
    ld de, 0x8001
    ld bc, 63
    ld (hl), 0
    ldir
    pop hl
    pop de
    pop bc
#endasm
    scopy(buf, "P"); num_to_str(num, score); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "V"); num_to_str(num, level); scat(buf, num);
    mini_text(36, 0, buf, C_TXT);
    scopy(buf, "E"); num_to_str(num, lives); scat(buf, num);
    mini_text(52, 0, buf, C_TXT);
    scopy(buf, "B"); num_to_str(num, bombs); scat(buf, num);
    mini_text(1, 4, buf, C_TXT);
    scopy(buf, "S"); num_to_str(num, speed); scat(buf, num);
    mini_text(16, 4, buf, C_TXT);
    scopy(buf, "T"); num_to_str(num, timer_sec); scat(buf, num);
    mini_text(28, 4, buf, C_TXT);
    scopy(buf, "D"); num_to_str(num, ducts_hit); scat(buf, num);
    mini_text(40, 4, buf, C_TXT);
#else
    rect(0, 0, 128, 22, C_BG);
    scopy(buf, "PTS "); num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "PASS "); num_to_str(num, level); scat(buf, num);
    draw_text_xy(56, 2, buf, C_TXT, 1);
    scopy(buf, "POT "); num_to_str(num, lives); scat(buf, num);
    draw_text_xy(100, 2, buf, C_TXT, 1);
    scopy(buf, "BOMB "); num_to_str(num, bombs); scat(buf, num);
    draw_text_xy(2, 12, buf, C_TXT, 1);
    scopy(buf, "VEL "); num_to_str(num, speed); scat(buf, num);
    draw_text_xy(44, 12, buf, C_TXT, 1);
    scopy(buf, "TEMPO "); num_to_str(num, timer_sec); scat(buf, num);
    draw_text_xy(76, 12, buf, C_TXT, 1);
#endif
    draw_fuel_bar();
    hud_dirty = 0;
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        int fh = floor_half(stripe_y[i]);
        if (fh > 4)
            rect(64 - fh, stripe_y[i], fh * 2, 2, C_STRIPE);
    }
    for (i = MAX_D - 1; i >= 0; i--)
        if (talive[i])
            draw_duct_at(i);
    if (bomb_active)
        rect(bomb_x - 1, bomb_y - 2, 3, 5, C_BOMB);
    draw_sight_at(px, py);
    draw_radar();
}

static void draw_entities_near(int cx, int cy)
{
    int i;
    for (i = 0; i < MAX_D; i++)
        if (talive[i] && duct_x(i) - cx > -20
            && duct_x(i) - cx < 20 && duct_y(i) - cy > -20
            && duct_y(i) - cy < 20)
            draw_duct_at(i);
    if (bomb_active && bomb_x - cx > -10 && bomb_x - cx < 10
        && bomb_y - cy > -12 && bomb_y - cy < 12)
        rect(bomb_x - 1, bomb_y - 2, 3, 5, C_BOMB);
    if (px - cx > -16 && px - cx < 16 && py - cy > -16
        && py - cy < 16)
        draw_sight_at(px, py);
}

static void draw_scene(void)
{
    clear_screen();
    draw_stars();
    draw_valley();
    draw_hud();
    draw_entities();
}

static int count_ducts(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_D; i++)
        if (talive[i])
            n++;
    ducts_alive = n;
    return n;
}

static void spawn_duct(int i, int z)
{
    talive[i] = 1;
    tz[i] = z;
    tlane[i] = (signed char)((int)(rnd() % 5) - 2) * 12;
}

static void load_run(void)
{
    int i;
    for (i = 0; i < MAX_D; i++)
        spawn_duct(i, 90 - i * 20);
    for (i = 0; i < 5; i++)
        stripe_y[i] = HORIZON + 4 + i * 24;
    px = 64;
    py = SIGHT_Y;
    speed = 3;
    fuel = 100;
    timer_sec = 45;
    bombs = 20;
    distance = 0;
    run_len = 700 + level * 150;
    ducts_hit = 0;
    pursuer_dist = 100;
    pursuer_active = 0;
    bomb_active = 0;
    grace_timer = 30;
    frame_no = 0;
    frame_sec = 0;
    fuel_acc = 0;
    speed_cool = 0;
    paused = 0;
    hud_dirty = 1;
    count_ducts();
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    kills = 0;
    deaths = 0;
    completed = 0;
    shots_fired = 0;
    next_bonus_life = 5000;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_run();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_stars();
    draw_valley();
    for (i = 0; i < 5; i++)
        stripe_y[i] = HORIZON + 4 + i * 24;
    talive[0] = 1; tz[0] = 30; tlane[0] = -12;
    talive[1] = 1; tz[1] = 55; tlane[1] = 12;
    talive[2] = 0; talive[3] = 0;
    px = 64; py = SIGHT_Y;
    pursuer_active = 1; pursuer_dist = 60;
    draw_entities();
    talive[0] = 0; talive[1] = 0;
    draw_line(0, "BLACK STAR", C_TXT);
    draw_line(1, "ZX81 VALE", C_TXT);
#ifdef SG6
    draw_small_centered(12, "H M/FOGO COMECA");
#else
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(36, buf);
    draw_small_centered(46, "H AJUDA");
    draw_small_centered(56, "M/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P MIRA");
    draw_small_centered(18, "7 6 VELOCIDADE");
    draw_small_centered(24, "M BOMBA NOS DUTOS");
    draw_small_centered(30, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "O P OU 5 8 MOVE A MIRA");
    draw_small_centered(54, "7 ACELERA 6 FREIA");
    draw_small_centered(68, "M/FOGO SOLTA BOMBA");
    draw_small_centered(82, "BOMBA NO DUTO: PONTOS");
    draw_small_centered(96, "DUTO NA MIRA: BATE");
    draw_small_centered(110, "RAPIDO GASTA COMBUSTIVEL");
    draw_small_centered(124, "RADAR: QUEM VEM ATRAS");
    draw_small_centered(138, "FECHE A PASSAGEM A TEMPO");
    draw_small_centered(152, "SEM TEMPO/COMB: POTENCIA");
    draw_small_centered(172, "M OU FOGO VOLTA");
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
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    scopy(buf, "PASS ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " DUTOS ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_stage_msg(void)
{
    clear_screen();
    draw_line(1, "PASSAGEM FEITA!", C_TXT);
    draw_num_line(3, "PASSAGEM ", level);
    draw_num_line(4, "DUTOS ", ducts_hit);
    draw_num_line(5, "POTENCIA ", lives);
    draw_num_line(6, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void run_cleared(void)
{
    completed++;
    add_score(500 + timer_sec * 10);
    level++;
    game_state = 4;
    state_timer = 50;
    draw_stage_msg();
    sfx_fanfare();
}

/* dano: perde potencia; sem potencia, fim. relanca=1 volta
 * ao inicio da passagem (tempo/combustivel), senao segue
 * no mesmo ponto com tregua. */
static void hit_player(int relanca)
{
    if (game_state != 2)
        return;
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3;
        mirror_score();
        draw_end();
        return;
    }
    if (relanca) {
        load_run();
        return;
    }
    grace_timer = 60;
    pursuer_dist = 100;
    speed = 3;
    hud_dirty = 1;
    draw_scene();
}

static void step_bomb(void)
{
    int i;
    if (!bomb_active)
        return;
    erase_area(bomb_x - 3, bomb_y - 5, 7, 11);
    bomb_y += 4;
    if (bomb_y > 182) {
        bomb_active = 0;
        draw_entities_near(bomb_x, bomb_y);
        return;
    }
    for (i = 0; i < MAX_D; i++) {
        int dx, dy;
        if (!talive[i])
            continue;
        dx = bomb_x - duct_x(i);
        dy = bomb_y - duct_y(i);
        if (dx > -9 && dx < 9 && dy > -9 && dy < 9) {
            int x = duct_x(i), y = duct_y(i);
            talive[i] = 0;
            bomb_active = 0;
            kills++;
            ducts_hit++;
            erase_area(x - 10, y - 10, 21, 21);
            spawn_duct(i, 90 + (int)(rnd() % 20));
            count_ducts();
            add_score(100 + speed * 25);
            sfx_enc();
            draw_entities_near(x, y);
            return;
        }
    }
    rect(bomb_x - 1, bomb_y - 2, 3, 5, C_BOMB);
    draw_entities_near(bomb_x, bomb_y);
}

static void step_ducts(void)
{
    int i;
    for (i = 0; i < MAX_D; i++) {
        int ox, oy, os;
        if (!talive[i])
            continue;
        ox = duct_x(i);
        oy = duct_y(i);
        os = duct_size(i);
        tz[i] -= speed;
        if (tz[i] <= 0) {
            /* passou: alinhado com a mira, bate na nave */
            int hit = 0;
            if (ox - px > -10 && ox - px < 10 && grace_timer == 0)
                hit = 1;
            erase_area(ox - os / 2 - 2, oy - os / 2 - 2,
                       os + 4, os + 4);
            spawn_duct(i, 90 + (int)(rnd() % 20));
            count_ducts();
            draw_entities_near(ox, oy);
            if (hit) {
                hit_player(0);
                return;
            }
            continue;
        }
        erase_area(ox - os / 2 - 2, oy - os / 2 - 2,
                   os + 4, os + 4);
        draw_duct_at(i);
        draw_entities_near(ox, oy);
    }
}

static void step_stripes(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        int fh = floor_half(stripe_y[i]);
        if (fh > 4)
            rect(64 - fh, stripe_y[i], fh * 2, 2, C_FLOOR);
        stripe_y[i] += speed * 2;
        if (stripe_y[i] > 183)
            stripe_y[i] = HORIZON + 2;
        fh = floor_half(stripe_y[i]);
        if (fh > 4)
            rect(64 - fh, stripe_y[i], fh * 2, 2, C_STRIPE);
    }
}

static void step_game(int input, int fire_edge)
{
    int dx = 0, ox;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (speed_cool > 0)
        speed_cool--;
    if ((input & MOVE_UP) && speed_cool == 0 && speed < 5) {
        speed++;
        speed_cool = 8;
        hud_dirty = 1;
        shot_sfx(140);
    }
    if ((input & MOVE_DOWN) && speed_cool == 0 && speed > 1) {
        speed--;
        speed_cool = 8;
        hud_dirty = 1;
        shot_sfx(300);
    }
    if (input & MOVE_LEFT) dx = -2;
    if (input & MOVE_RIGHT) dx = 2;
    if (dx != 0) {
        ox = px;
        px += dx;
        if (px < 20) px = 20;
        if (px > 108) px = 108;
        if (px != ox) {
            erase_area(ox - 9, py - 9, 19, 19);
            draw_sight_at(px, py);
            draw_entities_near(px, py);
        }
    }
    if (fire_edge && !bomb_active && bombs > 0) {
        bomb_active = 1;
        bomb_x = px;
        bomb_y = py + 8;
        bombs--;
        shots_fired++;
        hud_dirty = 1;
        shot_sfx(90);
    }
    step_stripes();
    step_bomb();
    if (game_state != 2)
        return;
    step_ducts();
    if (game_state != 2)
        return;
    draw_sight_at(px, py);
    /* distancia, tempo e combustivel */
    distance += speed;
    if (distance >= run_len) {
        run_cleared();
        return;
    }
    fuel_acc += speed;
    if (fuel_acc >= 90) {
        fuel_acc -= 90;
        fuel--;
        hud_dirty = 1;
        if (fuel <= 0) {
            fuel = 0;
            hit_player(1);
            return;
        }
    }
    if (++frame_sec >= 30) {
        frame_sec = 0;
        timer_sec--;
        hud_dirty = 1;
        if (timer_sec <= 0) {
            timer_sec = 0;
            hit_player(1);
            return;
        }
    }
    /* perseguidor do radar */
    if (!pursuer_active && distance > 200) {
        pursuer_active = 1;
        pursuer_dist = 100;
    }
    if (pursuer_active && grace_timer == 0) {
        if (speed >= 4)
            pursuer_dist += 1;
        else if (speed <= 2)
            pursuer_dist -= 2;
        else if ((frame_no & 1) == 0)
            pursuer_dist -= 1;
        if (pursuer_dist > 110)
            pursuer_dist = 110;
        if (pursuer_dist <= 0) {
            hit_player(0);
            return;
        }
    }
    if ((frame_no % 6) == 0)
        draw_radar();
    if (hud_dirty)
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
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    px = 64; py = SIGHT_Y;
    kills = 0; deaths = 0; completed = 0; shots_fired = 0;
    speed = 3; fuel = 100; timer_sec = 45; bombs = 20;
    distance = 0; run_len = 850;
    ducts_hit = 0; ducts_alive = 0;
    pursuer_dist = 100; pursuer_active = 0;
    bomb_active = 0; bomb_x = 0; bomb_y = 0;
    grace_timer = 0;
    next_bonus_life = 5000;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    hud_dirty = 0; sound_timer = 0; speed_cool = 0;
    fuel_acc = 0; frame_sec = 0;
    for (i = 0; i < MAX_D; i++) {
        talive[i] = 0; tlane[i] = 0; tz[i] = 90;
    }
    for (i = 0; i < 5; i++)
        stripe_y[i] = HORIZON + 4 + i * 24;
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
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                game_state = 2;
                load_run();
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
                step_game(input, fire_edge);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
