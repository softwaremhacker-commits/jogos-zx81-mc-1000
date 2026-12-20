/*
 * INVASION FORCE ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * SUBSTITUTO DECLARADO: Moon Cresta nao tem edicao ZX81
 * confirmada nas descricoes publicas (arcade Nichibutsu
 * 1980; conversoes Incentive p/ ZX Spectrum, C64, BBC,
 * Amstrad CPC, Dragon 32 e X68000). No lugar entra o
 * classico ZX81 confirmado INVASION FORCE (Artic
 * Computing, ZX81 16K, 1982), ainda nao convertido no
 * conjunto. Recriacao original, escrita do zero em C
 * (z88dk, alvo +mc1000), a partir das descricoes
 * publicas: nave-mae alienigena enorme no topo com
 * esquadra de bombardeiros a frente (1000 pontos cada),
 * parede/campo de forca movendo-se da direita para a
 * esquerda tapando a linha de tiro - e preciso furar
 * buracos no campo para acertar o que esta atras, e as
 * areas escuras do campo reparam a nave-mae; bombardeiro
 * abatido quebra em fragmentos que valem pontos extras;
 * dois niveis de jogo. Nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som do original foi copiado;
 * desenhos e sons sao originais, feitos para o MC-1000.
 * Adaptacoes declaradas no README.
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

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_FIELD    2
#define C_PLAYER  0
#define C_BOMBER   3
#define C_MOTH    1
#define C_SHOT    1
#define C_BOMB   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_FIELD    0
#define C_PLAYER  0
#define C_BOMBER   0
#define C_MOTH    0
#define C_SHOT    0
#define C_BOMB   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_FIELD    1
#define C_PLAYER  0
#define C_BOMBER   3
#define C_MOTH    1
#define C_SHOT    1
#define C_BOMB   3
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
    return 1 + row * 6;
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
    if (y1 & 0x04) input_down_held = 1; /* Q / joystick baixo */
    if (y1 & 0x01) input_down_held = 1; /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08)                        /* espaco */
        input_down_held = 1;
    if (input_fire_key) input |= MOVE_FIRE;
    if (!control_joystick_mode) {       /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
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
 * Base na parte inferior (y=172), move so na horizontal, um
 * tiro por vez. No topo, a nave-mae enorme cruza devagar com
 * casco de varios tiros; a frente dela, 6 bombardeiros em
 * duas fileiras cruzam a tela e soltam bombas. Entre a base
 * e os alienigenas corre o CAMPO DE FORCA (y=92..99): faixa
 * de 16 celulas que desliza da direita para a esquerda.
 * Celula solida tapa o tiro: o tiro fura um buraco (10 pts)
 * e so pelo buraco o tiro alcanca bombardeiros e nave-mae.
 * Celula ESCURA atingida repara a nave-mae (+1 de casco, ate
 * o maximo da onda) e volta a ser solida. Bomba inimiga que
 * bate em celula solida tambem abre buraco e se apaga.
 * Bombardeiro abatido vale 1000 e quebra em 2 fragmentos que
 * caem em diagonal: fragmento abatido vale 100, fragmento
 * que toca a base mata. Destruir a nave-mae fecha a onda e
 * soma o bonus restante (comeca em 2000 e cai com o tempo
 * depois que os bombardeiros acabam; adaptacao declarada).
 * Dois niveis de jogo (D no titulo): 1 normal, 2 dificil
 * (campo mais rapido, bombas mais frequentes e rapidas).
 * 3 vidas, vida extra a cada 10000. Morrer relanca a onda. */
#define MAX_B 6
#define MAX_BOMB 6
#define MAX_FRAG 8
#define SHIP_Y 172
#define MOTH_Y 36
#define FIELD_Y 92

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 onda */
int level, difficulty, lives, score, hi_score;
int px, py;
int kills, deaths, completed, paused, shots_fired;
int bombers_alive, bombers_initial;
int moth_x, moth_dir, moth_hp, moth_hp_max, moth_alive;
int field_shift, field_dir, field_holes, field_blocks;
int repairs, frag_kills, bonus;
int bullet_active, bullet_x, bullet_y;
int grace_timer, games, state_timer, frame_no;
int next_bonus_life;
unsigned char bx[MAX_B], by[MAX_B], balive[MAX_B];
signed char bvx[MAX_B];
unsigned char field_cell[16];   /* 0 buraco 1 solida 2 escura */
unsigned char bomb_active[MAX_BOMB], bomb_x[MAX_BOMB];
unsigned char bomb_y[MAX_BOMB];
unsigned char frag_active[MAX_FRAG], frag_x[MAX_FRAG];
unsigned char frag_y[MAX_FRAG];
signed char frag_vx[MAX_FRAG];
static int hud_dirty, sound_timer, bomb_cool, field_timer;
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
        next_bonus_life += 10000;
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

static int count_bombers(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_B; i++)
        if (balive[i])
            n++;
    bombers_alive = n;
    return n;
}

static int count_holes(void)
{
    int i, n = 0;
    for (i = 0; i < 16; i++)
        if (field_cell[i] == 0)
            n++;
    field_holes = n;
    return n;
}

static void draw_hp_bar(void)
{
    int w = 0;
    if (moth_hp_max > 0)
        w = moth_hp * 32 / moth_hp_max;
    if (w < 0) w = 0;
    if (w > 32) w = 32;
#ifdef SG6
    rect_el(1, 46, 16, 1, C_BG);
    rect_el(1, 46, w / 2, 1, C_MOTH);
#else
    rect(2, 189, 32, 2, C_BG);
    rect(2, 189, w, 2, C_MOTH);
#endif
}

static void draw_hud(void)
{
    char buf[40], num[10];
    count_bombers();
#ifdef SG6
#asm
    push bc
    push de
    push hl
    ld hl, 0x8000
    ld de, 0x8001
    ld bc, 31
    ld (hl), 0
    ldir
    pop hl
    pop de
    pop bc
#endasm
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 1, buf, C_TXT);
    scopy(buf, "O");
    num_to_str(num, level); scat(buf, num);
    mini_text(40, 1, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(54, 1, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "ONDA ");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(62, 2, buf, C_TXT, 1);
    scopy(buf, "VD ");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(104, 2, buf, C_TXT, 1);
#endif
    draw_hp_bar();
    hud_dirty = 0;
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 28; i++)
        rect((i * 37 + 11) % 126, 16 + (i * 53) % 148, 1, 1, C_TXT);
}

static void draw_ship_at(int x, int y)
{
    rect(x - 1, y - 6, 3, 8, C_PLAYER);
    rect(x - 6, y + 1, 13, 4, C_PLAYER);
    rect(x - 9, y + 4, 5, 3, C_PLAYER);
    rect(x + 5, y + 4, 5, 3, C_PLAYER);
    rect(x - 1, y + 1, 3, 3, C_TXT);
}

static void draw_bomber_at(int i)
{
    int x = bx[i], y = by[i];
    int flap = (frame_no >> 2) & 1;
    rect(x - 7, y - 3, 15, 5, C_BOMBER);
    rect(x - 3, y - 6, 7, 4, C_BOMBER);
    rect(x - 1, y - 5, 3, 3, C_TXT);
    rect(x - 9, y + 2 - flap * 2, 4, 3, C_BOMBER);
    rect(x + 6, y + 2 - flap * 2, 4, 3, C_BOMBER);
    rect(x - 1, y + 2, 3, 3, C_TXT);
}

static void draw_mother_y(int my)
{
    int i;
    rect(moth_x - 44, my - 2, 89, 10, C_MOTH);
    rect(moth_x - 30, my - 10, 61, 9, C_MOTH);
    rect(moth_x - 12, my - 16, 25, 7, C_MOTH);
    rect(moth_x - 3, my - 14, 7, 6, C_BOMBER);
    for (i = 0; i < 7; i++)
        rect(moth_x - 36 + i * 12, my + 2, 5, 4, C_BOMBER);
    rect(moth_x - 40, my + 8, 7, 5, C_MOTH);
    rect(moth_x + 34, my + 8, 7, 5, C_MOTH);
    rect(moth_x - 4, my + 8, 9, 5, C_MOTH);
}

static void draw_field(void)
{
    int i, x, idx;
    rect(0, FIELD_Y, 128, 8, C_BG);
    for (i = 0; i < 17; i++) {
        x = i * 8 - (field_shift & 7);
        idx = (i + (field_shift >> 3)) & 15;
        if (field_cell[idx] == 1) {
            rect(x, FIELD_Y, 7, 8, C_FIELD);
            rect(x + 1, FIELD_Y + 2, 5, 1, C_BG);
            rect(x + 1, FIELD_Y + 5, 5, 1, C_BG);
        } else if (field_cell[idx] == 2) {
            rect(x, FIELD_Y, 7, 8, C_BOMBER);
            rect(x + 2, FIELD_Y + 2, 3, 4, C_BG);
        }
    }
    count_holes();
}

static void draw_entities(void)
{
    int i;
    if (moth_alive)
        draw_mother_y(MOTH_Y);
    for (i = 0; i < MAX_B; i++)
        if (balive[i])
            draw_bomber_at(i);
    draw_field();
    for (i = 0; i < MAX_BOMB; i++)
        if (bomb_active[i])
            rect(bomb_x[i] - 1, bomb_y[i] - 2, 3, 5, C_BOMB);
    for (i = 0; i < MAX_FRAG; i++)
        if (frag_active[i])
            rect(frag_x[i] - 2, frag_y[i] - 2, 5, 5, C_BOMBER);
    if (bullet_active)
        rect(bullet_x - 1, bullet_y - 3, 2, 6, C_SHOT);
    draw_ship_at(px, py);
}

static void erase_area(int x, int y, int w, int h)
{
    int i, sx, sy;
    rect(x, y, w, h, C_BG);
    for (i = 0; i < 28; i++) {
        sx = (i * 37 + 11) % 126;
        sy = 16 + (i * 53) % 148;
        if (sx >= x && sx < x + w && sy >= y && sy < y + h)
            rect(sx, sy, 1, 1, C_TXT);
    }
    if (y < FIELD_Y + 8 && y + h > FIELD_Y)
        draw_field();
    if (y + h > 186)
        rect(x, 186, w, 2, C_TXT);
}

static void draw_entities_near(int cx, int cy)
{
    int i;
    if (moth_alive && moth_x - cx > -60 && moth_x - cx < 60
        && cy < 70)
        draw_mother_y(MOTH_Y);
    for (i = 0; i < MAX_B; i++)
        if (balive[i] && bx[i] - cx > -22 && bx[i] - cx < 22
            && by[i] - cy > -18 && by[i] - cy < 18)
            draw_bomber_at(i);
    /* campo ja redesenhado pelo erase_area quando preciso */
    for (i = 0; i < MAX_BOMB; i++)
        if (bomb_active[i] && bomb_x[i] - cx > -8
            && bomb_x[i] - cx < 8 && bomb_y[i] - cy > -10
            && bomb_y[i] - cy < 10)
            rect(bomb_x[i] - 1, bomb_y[i] - 2, 3, 5, C_BOMB);
    for (i = 0; i < MAX_FRAG; i++)
        if (frag_active[i] && frag_x[i] - cx > -8
            && frag_x[i] - cx < 8 && frag_y[i] - cy > -10
            && frag_y[i] - cy < 10)
            rect(frag_x[i] - 2, frag_y[i] - 2, 5, 5, C_BOMBER);
    if (bullet_active && bullet_x - cx > -8 && bullet_x - cx < 8
        && bullet_y - cy > -12 && bullet_y - cy < 12)
        rect(bullet_x - 1, bullet_y - 3, 2, 6, C_SHOT);
    if (px - cx > -24 && px - cx < 24 && py - cy > -24
        && py - cy < 24)
        draw_ship_at(px, py);
}

static void draw_scene(void)
{
    clear_screen();
    draw_stars();
    rect(0, 186, 128, 2, C_TXT);
    draw_hud();
    draw_entities();
}

static const unsigned char field_pat[16] = {
    1,1,2,1,1,1,2,1,1,1,2,1,1,1,2,1
};

static void load_wave(void)
{
    int i;
    for (i = 0; i < MAX_B; i++) {
        balive[i] = 1;
        bx[i] = 22 + (i % 3) * 42;
        by[i] = i < 3 ? 58 : 74;
        bvx[i] = (i & 1) ? -1 : 1;
    }
    bombers_initial = MAX_B;
    moth_x = 64;
    moth_dir = 1;
    moth_hp_max = 8 + level * 2 + (difficulty - 1) * 4;
    moth_hp = moth_hp_max;
    moth_alive = 1;
    for (i = 0; i < 16; i++)
        field_cell[i] = field_pat[i];
    field_shift = 0;
    field_dir = 1;
    field_timer = 0;
    bonus = 2000;
    px = 64;
    py = SHIP_Y;
    bullet_active = 0;
    for (i = 0; i < MAX_BOMB; i++)
        bomb_active[i] = 0;
    for (i = 0; i < MAX_FRAG; i++)
        frag_active[i] = 0;
    grace_timer = 30;
    bomb_cool = 50;
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
    count_bombers();
    count_holes();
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
    repairs = 0;
    frag_kills = 0;
    field_blocks = 0;
    next_bonus_life = 10000;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_wave();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_stars();
    draw_line(0, "INVASION", C_TXT);
    draw_line(1, "FORCE", C_TXT);
    moth_x = 64; moth_alive = 1;
#ifdef SG6
    draw_mother_y(72);
#else
    draw_mother_y(66);
#endif
    for (i = 0; i < 16; i++)
        field_cell[i] = field_pat[i];
    field_shift = 0;
    draw_field();
    px = 64;
#ifdef SG6
    py = 124;
#else
    py = 140;
#endif
    draw_ship_at(px, py);
#ifdef SG6
    scopy(buf, "D NIVEL ");
    num_to_str(num, difficulty); scat(buf, num);
    draw_small_centered(36, buf);
    draw_small_centered(42, "H AJUDA M/FOGO");
#else
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(156, buf);
    scopy(buf, "D: NIVEL ");
    num_to_str(num, difficulty); scat(buf, num);
    if (difficulty == 1) scat(buf, " NORMAL");
    else scat(buf, " DIFICIL");
    draw_small_centered(166, buf);
    draw_small_centered(176, "H AJUDA");
    draw_small_centered(186, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P MOVE");
    draw_small_centered(18, "M ATIRA");
    draw_small_centered(24, "FURE O CAMPO");
    draw_small_centered(30, "M OU FOGO VOLTA");
#else
    draw_small_centered(36, "O P OU 5 8 MOVE A BASE");
    draw_small_centered(48, "M/FOGO ATIRA (1 TIRO)");
    draw_small_centered(60, "O CAMPO DE FORCA DESLIZA");
    draw_small_centered(72, "FURE BURACOS P/ ATIRAR");
    draw_small_centered(84, "CELULA ESCURA REPARA A");
    draw_small_centered(96, "NAVE-MAE: EVITE ACERTAR");
    draw_small_centered(108, "BOMBARDEIRO VALE 1000");
    draw_small_centered(120, "FRAGMENTO VALE 100");
    draw_small_centered(132, "DESTRUA A NAVE-MAE P/");
    draw_small_centered(144, "FECHAR A ONDA E O BONUS");
    draw_small_centered(162, "D NO TITULO: NIVEL 1/2");
    draw_small_centered(176, "M OU FOGO VOLTA");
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
    scopy(buf, "ONDA ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " ABATES ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_wave_msg(void)
{
    clear_screen();
    draw_line(1, "NAVE-MAE CAIU!", C_TXT);
    draw_num_line(3, "ONDA ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void wave_cleared(void)
{
    completed++;
    if (bonus > 0)
        add_score(bonus);
    level++;
    game_state = 4;
    state_timer = 50;
    draw_wave_msg();
    sfx_fanfare();
}

static void spawn_fragments(int x, int y)
{
    int i, made = 0;
    for (i = 0; i < MAX_FRAG && made < 2; i++) {
        if (!frag_active[i]) {
            frag_active[i] = 1;
            frag_x[i] = (unsigned char)(x + (made ? 6 : -6));
            frag_y[i] = (unsigned char)y;
            frag_vx[i] = made ? 1 : -1;
            made++;
        }
    }
}

static void kill_bomber(int i)
{
    if (!balive[i])
        return;
    balive[i] = 0;
    kills++;
    spawn_fragments(bx[i], by[i]);
    erase_area(bx[i] - 12, by[i] - 9, 25, 17);
    draw_entities_near(bx[i], by[i]);
    add_score(1000);
    sfx_enc();
    count_bombers();
}

static void die_player(void)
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
    load_wave();
}

static void drop_bomb(int x, int y)
{
    int i;
    if (bomb_cool > 0)
        return;
    for (i = 0; i < MAX_BOMB; i++)
        if (!bomb_active[i]) {
            bomb_active[i] = 1;
            bomb_x[i] = (unsigned char)x;
            bomb_y[i] = (unsigned char)y;
            bomb_cool = 40 - difficulty * 8 - level * 2;
            if (bomb_cool < 14) bomb_cool = 14;
            return;
        }
}

static int field_index_at(int x)
{
    return ((x + field_shift) >> 3) & 15;
}

static void step_bullet(void)
{
    int i, k, dx, idx;
    if (!bullet_active)
        return;
    for (k = 0; k < 2 && bullet_active; k++) {
        erase_area(bullet_x - 3, bullet_y - 6, 7, 13);
        bullet_y -= 3;
        if (bullet_y < 14) {
            bullet_active = 0;
            break;
        }
        /* campo de forca */
        if (bullet_y >= FIELD_Y - 2 && bullet_y <= FIELD_Y + 9) {
            idx = field_index_at(bullet_x);
            if (field_cell[idx] == 1) {
                field_cell[idx] = 0;
                bullet_active = 0;
                draw_field();
                add_score(10);
                shot_sfx(300);
                break;
            }
            if (field_cell[idx] == 2) {
                field_cell[idx] = 1;
                bullet_active = 0;
                repairs++;
                if (moth_alive && moth_hp < moth_hp_max)
                    moth_hp++;
                draw_field();
                draw_hp_bar();
                shot_sfx(500);
                break;
            }
        }
        /* fragmentos (podem estar abaixo ou acima do campo) */
        for (i = 0; i < MAX_FRAG; i++) {
            if (!frag_active[i])
                continue;
            dx = bullet_x - frag_x[i];
            if (dx > -6 && dx < 6
                && bullet_y - frag_y[i] > -6
                && bullet_y - frag_y[i] < 6) {
                frag_active[i] = 0;
                frag_kills++;
                bullet_active = 0;
                erase_area(frag_x[i] - 4, frag_y[i] - 4, 9, 9);
                draw_entities_near(frag_x[i], frag_y[i]);
                add_score(100);
                shot_sfx(200);
                break;
            }
        }
        if (!bullet_active)
            break;
        if (bullet_y < FIELD_Y) {
            for (i = 0; i < MAX_B; i++) {
                if (!balive[i])
                    continue;
                dx = bullet_x - bx[i];
                if (dx > -9 && dx < 9
                    && bullet_y - by[i] > -8
                    && bullet_y - by[i] < 8) {
                    bullet_active = 0;
                    kill_bomber(i);
                    break;
                }
            }
            if (!bullet_active)
                break;
            if (moth_alive && bullet_y <= MOTH_Y + 14
                && bullet_y >= MOTH_Y - 18
                && bullet_x - moth_x > -46
                && bullet_x - moth_x < 46) {
                bullet_active = 0;
                moth_hp--;
                hud_dirty = 1;
                if (moth_hp <= 0) {
                    moth_alive = 0;
                    kills++;
                    wave_cleared();
                    return;
                }
                shot_sfx(400);
                erase_area(moth_x - 46, MOTH_Y - 18, 93, 34);
                draw_mother_y(MOTH_Y);
                draw_entities_near(moth_x, MOTH_Y);
                break;
            }
        }
        if (bullet_active)
            draw_entities_near(bullet_x, bullet_y);
    }
    if (bullet_active)
        rect(bullet_x - 1, bullet_y - 3, 2, 6, C_SHOT);
}

static void step_enemies(void)
{
    int i, ox, oy;
    /* campo desliza da direita para a esquerda */
    if (field_dir != 0) {
        field_timer++;
        if (field_timer >= (difficulty == 2 ? 3 : 5)) {
            field_timer = 0;
            field_shift = (field_shift + field_dir) & 127;
            draw_field();
        }
    }
    if (moth_alive && moth_dir != 0 && (frame_no & 3) == 0) {
        erase_area(moth_x - 46, MOTH_Y - 18, 93, 34);
        moth_x += moth_dir;
        if (moth_x > 80) moth_dir = -1;
        if (moth_x < 48) moth_dir = 1;
        draw_mother_y(MOTH_Y);
        draw_entities_near(moth_x, MOTH_Y);
    }
    for (i = 0; i < MAX_B; i++) {
        if (!balive[i])
            continue;
        ox = bx[i];
        oy = by[i];
        if ((frame_no + i) & 1) {
            bx[i] = (unsigned char)(bx[i] + bvx[i]);
            if (bx[i] > 114) bvx[i] = -1;
            if (bx[i] < 14) bvx[i] = 1;
        }
        if (grace_timer == 0 && rnd() < 2 + difficulty + level)
            drop_bomb(bx[i], by[i] + 6);
        if (ox != bx[i] || (frame_no & 7) == 0) {
            erase_area(ox - 12, oy - 9, 25, 17);
            if (balive[i])
                draw_bomber_at(i);
            draw_entities_near(bx[i], by[i]);
        }
    }
    if (grace_timer == 0 && count_bombers() == 0
        && moth_alive && (frame_no % 20) == 0
        && rnd() < 30 + difficulty * 20)
        drop_bomb(moth_x, MOTH_Y + 14);
    if (count_bombers() == 0 && bonus > 0
        && (frame_no % 10) == 0)
        bonus -= 10;
}

static void step_bombs(void)
{
    int i, vy, idx;
    vy = difficulty == 2 || level > 1 ? 3 : 2;
    for (i = 0; i < MAX_BOMB; i++) {
        if (!bomb_active[i])
            continue;
        erase_area(bomb_x[i] - 3, bomb_y[i] - 5, 7, 11);
        bomb_y[i] = (unsigned char)(bomb_y[i] + vy);
        if (bomb_y[i] > 184) {
            bomb_active[i] = 0;
            continue;
        }
        if (bomb_y[i] >= FIELD_Y - 2
            && bomb_y[i] <= FIELD_Y + 9) {
            idx = field_index_at(bomb_x[i]);
            if (field_cell[idx] != 0) {
                field_cell[idx] = 0;
                bomb_active[i] = 0;
                field_blocks++;
                draw_field();
                shot_sfx(500);
                continue;
            }
        }
        if (bomb_x[i] - px > -7 && bomb_x[i] - px < 7
            && bomb_y[i] - py > -8 && bomb_y[i] - py < 8) {
            bomb_active[i] = 0;
            die_player();
            return;
        }
        rect(bomb_x[i] - 1, bomb_y[i] - 2, 3, 5, C_BOMB);
        draw_entities_near(bomb_x[i], bomb_y[i]);
    }
}

static void step_fragments(void)
{
    int i;
    for (i = 0; i < MAX_FRAG; i++) {
        if (!frag_active[i])
            continue;
        erase_area(frag_x[i] - 4, frag_y[i] - 4, 9, 9);
        frag_y[i] = (unsigned char)(frag_y[i] + 1);
        frag_x[i] = (unsigned char)(frag_x[i] + frag_vx[i]);
        if (frag_x[i] < 4 || frag_x[i] > 124)
            frag_vx[i] = (signed char)-frag_vx[i];
        if (frag_y[i] > 184) {
            frag_active[i] = 0;
            continue;
        }
        if (frag_y[i] >= FIELD_Y - 2
            && frag_y[i] <= FIELD_Y + 9
            && field_cell[field_index_at(frag_x[i])] != 0) {
            frag_active[i] = 0;
            draw_field();
            continue;
        }
        if (frag_x[i] - px > -8 && frag_x[i] - px < 8
            && frag_y[i] - py > -9 && frag_y[i] - py < 9) {
            frag_active[i] = 0;
            die_player();
            return;
        }
        rect(frag_x[i] - 2, frag_y[i] - 2, 5, 5, C_BOMBER);
        draw_entities_near(frag_x[i], frag_y[i]);
    }
}

static void step_game(int input, int fire_edge)
{
    int dx = 0, ox;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (bomb_cool > 0)
        bomb_cool--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (input & MOVE_LEFT) dx = -2;
    if (input & MOVE_RIGHT) dx = 2;
    if (dx != 0) {
        ox = px;
        px += dx;
        if (px < 12) px = 12;
        if (px > 116) px = 116;
        if (px != ox) {
            erase_area(ox - 12, py - 9, 25, 19);
            draw_ship_at(px, py);
            draw_entities_near(px, py);
        }
    }
    if (fire_edge && !bullet_active) {
        bullet_active = 1;
        bullet_x = px;
        bullet_y = py - 8;
        shots_fired++;
        shot_sfx(90);
    }
    step_bullet();
    if (game_state != 2)
        return;
    step_enemies();
    if (game_state != 2)
        return;
    step_bombs();
    if (game_state != 2)
        return;
    step_fragments();
    if (game_state != 2)
        return;
    if ((frame_no % 10) == 0)
        draw_hp_bar();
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
    difficulty = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    px = 64; py = SHIP_Y;
    kills = 0; deaths = 0; completed = 0; shots_fired = 0;
    bombers_alive = 0; bombers_initial = 0;
    moth_x = 64; moth_dir = 1; moth_hp = 0; moth_hp_max = 0;
    moth_alive = 1;
    field_shift = 0; field_dir = 1; field_holes = 0;
    field_blocks = 0; repairs = 0; frag_kills = 0; bonus = 0;
    bullet_active = 0; bullet_x = 0; bullet_y = 0;
    grace_timer = 0;
    next_bonus_life = 10000;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    hud_dirty = 0; sound_timer = 0; bomb_cool = 0;
    field_timer = 0;
    for (i = 0; i < MAX_B; i++) {
        bx[i] = 0; by[i] = 0; balive[i] = 0; bvx[i] = 1;
    }
    for (i = 0; i < 16; i++)
        field_cell[i] = field_pat[i];
    for (i = 0; i < MAX_BOMB; i++) {
        bomb_active[i] = 0; bomb_x[i] = 0; bomb_y[i] = 0;
    }
    for (i = 0; i < MAX_FRAG; i++) {
        frag_active[i] = 0; frag_x[i] = 0; frag_y[i] = 0;
        frag_vx[i] = 1;
    }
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
            } else if (ev_char == 'D') {
                difficulty = difficulty == 1 ? 2 : 1;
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
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                game_state = 2;
                load_wave();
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
