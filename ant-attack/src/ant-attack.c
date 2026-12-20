/*
 * ANT ATTACK ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -----------------------------------------------------
 * Troca declarada: o pedido da sequencia 32 era
 * Antiquity Jones, mas as descricoes publicas mostram
 * esse titulo (Paul Jenkinson, 2012, plataforma AGD em
 * busca do calice perdido) so para ZX Spectrum 48K/128K,
 * sem edicao ZX81 confirmavel. Substituto: Ant Attack
 * (Bob's Stuff, ZX81 16K, 2013, com a bencao de Sandy
 * White), ainda nao convertido e confirmado em
 * descricoes publicas: escolher menino ou menina, entrar
 * na cidade murada de Antescher, achar o parceiro
 * imobilizado e sair com ele pelo portao antes que o
 * relogio zere, fugindo das formigas gigantes e usando
 * granadas que tambem ferem humanos; dez resgates dao a
 * medalha de ouro. Recriacao original em C (z88dk,
 * +mc1000) a partir dessas descricoes; nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som foi copiado.
 * Adaptacoes (vista de cima, sem pulo/escalada/vistas
 * isometricas) no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 32 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo (-subtype=gaming,
 * TLOAD, pagina reinicializada, placar espelhado, IRQ
 * da ROM nao encadeada, tick proprio de 368 Hz), matriz
 * direto pelo AY com reg7 reescrito a cada varredura,
 * desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). Tres
 * versoes: CG6 colorida 128x192/4 cores ($80=$98), fiel
 * RG6/HGR mono 256x192 ($80=$9E) e blocos SG6 64x48
 * ($80=$60, letras de bloco; A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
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

/* ---------------- o jogo ----------------------------------------
 * Ant Attack (Bob's Stuff, ZX81, 2013): menino ou menina
 * entra em Antescher, acha o parceiro, sai com ele pelo
 * portao antes do relogio zerar, fugindo das formigas e
 * usando granadas; dez resgates dao a medalha de ouro.
 * Adaptacoes de grade/ritmo/pontos no README. */
#define GW 28
#define GH 17
#define GX 8
#define GY 32
#define PAD_X 1
#define PAD_Y 15
#define MAXG 5

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 rodada */
int level, health, score, hi_score;
int px, py, cap_x, cap_y, cap_home_x, cap_home_y;
int has_cap, grenades, time_left, kills, rescues, deaths;
int throws, blast_kills, completed, games, paused, frame_no;
int state_timer, ant_count, ai_timer, move_timer;
int fire_prev, fire_cool, msg_code, msg_timer;
int player_girl, face_dx, face_dy, invuln, medal;
int gx[MAXG], gy[MAXG], gstun[MAXG];
unsigned char grid[GW * GH];
static int hud_dirty, sound_timer, msg_drawn;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static int iabs(int v) { return v < 0 ? -v : v; }
static int cheb(int x1, int y1, int x2, int y2)
{
    int dx = iabs(x1 - x2), dy = iabs(y1 - y2);
    return dx > dy ? dx : dy;
}
static int manh(int x1, int y1, int x2, int y2)
{
    return iabs(x1 - x2) + iabs(y1 - y2);
}
static unsigned char cell_at(int x, int y)
{
    if (x < 0 || y < 0 || x >= GW || y >= GH)
        return 1;
    return grid[y * GW + x];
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
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif

static void draw_hud(void)
{
    char buf[40], num[10];
    int tx = has_cap ? PAD_X : cap_x;
    int ty = has_cap ? PAD_Y : cap_y;
#ifdef SG6
    rect_el(0, 0, 64, 4, C_BG);
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 1, buf, C_TXT);
    scopy(buf, "T");
    num_to_str(num, time_left); scat(buf, num);
    mini_text(22, 1, buf, C_TXT);
    scopy(buf, "S");
    num_to_str(num, health); scat(buf, num);
    mini_text(38, 1, buf, C_TXT);
    scopy(buf, "G");
    num_to_str(num, grenades); scat(buf, num);
    mini_text(48, 1, buf, C_TXT);
#else
    rect(0, 0, 128, 14, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(4, 2, buf, C_TXT, 1);
    scopy(buf, "RELOGIO ");
    num_to_str(num, time_left); scat(buf, num);
    draw_text_xy(44, 2, buf, C_TXT, 1);
    scopy(buf, "RESG ");
    num_to_str(num, rescues); scat(buf, num);
    scat(buf, "/10");
    draw_text_xy(90, 2, buf, C_TXT, 1);
    scopy(buf, "SAUDE ");
    num_to_str(num, health); scat(buf, num);
    draw_text_xy(4, 9, buf, C_TXT, 1);
    scopy(buf, "GRAN ");
    num_to_str(num, grenades); scat(buf, num);
    draw_text_xy(44, 9, buf, C_TXT, 1);
    scopy(buf, has_cap ? "SAIA " : "BUSQUE ");
    if (ty < py) scat(buf, "N");
    if (ty > py) scat(buf, "S");
    if (tx > px) scat(buf, "L");
    if (tx < px) scat(buf, "O");
    if (tx == px && ty == py) scat(buf, "AQUI");
    draw_text_xy(84, 9, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* ---------------- desenho das celulas --------------------------- */
static void draw_cell(int cx, int cy)
{
    int x = GX + cx * 4, y = GY + cy * 8;
    unsigned char v = cell_at(cx, cy);
#ifdef SG6
    if (v == 1)
        rect(x, y, 4, 8, C_WALL);
    else if (v == 3)
        rect(x, y, 4, 8, C_PAD);
    else
        rect(x, y, 4, 8, C_BG);
#else
    rect(x, y, 4, 8, C_BG);
    if (v == 1) {                       /* bloco da cidade */
        rect(x, y + 1, 4, 6, C_WALL);
        rect(x + 1, y + 3, 2, 2, C_BG);
    } else if (v == 3) {                /* portao de Antescher */
        rect(x, y, 1, 8, C_PAD);
        rect(x + 3, y, 1, 8, C_PAD);
        rect(x, y, 4, 2, C_PAD);
    }
#endif
}

/* tipo: 0 jogador 1 formiga 2 parceiro (silhueta oposta) */
static void draw_actor(int type, int cx, int cy)
{
    int x = GX + cx * 4, y = GY + cy * 8;
    int girl;
    unsigned char c = type == 1 ? C_ANT
                    : type == 2 ? C_CAP : C_PLAYER;
    if (cx < 0 || cy < 0 || cx >= GW || cy >= GH)
        return;
    draw_cell(cx, cy);
#ifdef SG6
    rect(x, y, 4, 8, c);
#else
    if (type == 1) {                    /* formiga gigante */
        rect(x, y, 1, 2, c);            /* antenas */
        rect(x + 3, y, 1, 2, c);
        rect(x + 1, y + 2, 2, 2, c);    /* cabeca */
        rect(x, y + 4, 4, 2, c);        /* torax/abdomen */
        rect(x, y + 6, 1, 2, c);        /* patas */
        rect(x + 3, y + 6, 1, 2, c);
        rect(x + 1, y + 7, 2, 1, c);
    } else {
        girl = type == 0 ? player_girl : !player_girl;
        rect(x + 1, y, 2, 2, c);        /* cabeca */
        if (girl) {
            rect(x, y + 1, 1, 3, c);    /* cabelo */
            rect(x + 3, y + 1, 1, 3, c);
            rect(x + 1, y + 2, 2, 2, c);
            rect(x, y + 4, 4, 2, c);    /* saia */
            rect(x, y + 6, 1, 2, c);
            rect(x + 3, y + 6, 1, 2, c);
        } else {
            rect(x + 1, y + 2, 2, 3, c);
            rect(x, y + 3, 1, 2, c);
            rect(x + 3, y + 3, 1, 2, c);
            rect(x, y + 5, 1, 3, c);    /* pernas */
            rect(x + 3, y + 5, 1, 3, c);
        }
    }
#endif
}

static void draw_actors(void)
{
    int i;
    draw_actor(2, cap_x, cap_y);
    for (i = 0; i < ant_count; i++)
        if (!(gstun[i] > 0 && (frame_no >> 2) & 1))
            draw_actor(1, gx[i], gy[i]);
    draw_actor(0, px, py);
}

static void draw_border(void)
{
    rect(GX - 2, GY - 2, GW * 4 + 4, 2, C_TXT);
    rect(GX - 2, GY + GH * 8, GW * 4 + 4, 2, C_TXT);
    rect(GX - 2, GY - 2, 2, GH * 8 + 4, C_TXT);
    rect(GX + GW * 4, GY - 2, 2, GH * 8 + 4, C_TXT);
}

static const char *msg_text(int code)
{
#ifdef SG6
    if (code == 1) return "ACHE O PARCEIRO";
    if (code == 2) return "SAIA PELO PORTAO";
    if (code == 3) return "FORMIGA +50";
    if (code == 4) return "EXPLOSAO";
    if (code == 5) return "SEM GRANADAS";
    if (code == 6) return "MORDIDA -25";
    if (code == 7) return "DEVORADO";
    if (code == 8) return "TEMPO ESGOTADO";
#else
    if (code == 1) return "ACHE O PARCEIRO EM ANTESCHER!";
    if (code == 2) return "ELE SEGUE VOCE! SAIA PELO PORTAO";
    if (code == 3) return "FORMIGA MORTA +50";
    if (code == 4) return "GRANADA!";
    if (code == 5) return "SEM GRANADAS";
    if (code == 6) return "MORDIDA! SAUDE -25";
    if (code == 7) return "DEVORADO! TENTE DE NOVO";
    if (code == 8) return "RELOGIO ZEROU!";
#endif
    return "";
}
static void set_msg(int code)
{
    msg_code = code;
    msg_timer = 90;
}
static void draw_msg(void)
{
    if (msg_code == msg_drawn)
        return;
    msg_drawn = msg_code;
#ifdef SG6
    rect_el(0, 44, 64, 4, C_BG);
    if (msg_code)
        mini_centered(44, msg_text(msg_code));
#else
    rect(0, 172, 128, 12, C_BG);
    if (msg_code)
        draw_small_centered(174, msg_text(msg_code));
#endif
}

static void draw_buildings(void)
{
    int cx, cy;
    unsigned char *p = grid;
    for (cy = 0; cy < GH; cy++)
        for (cx = 0; cx < GW; cx++, p++)
            if (*p)
                draw_cell(cx, cy);
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_border();
    draw_buildings();
    draw_cell(PAD_X, PAD_Y);   /* SG6: cor por byte, por ultimo */
    draw_actors();
    msg_drawn = -1;
    draw_msg();
}

/* ---------------- geracao da cidade ----------------------------- */
static int near_pad(int cx, int cy)
{
    return cheb(cx, cy, PAD_X, PAD_Y) <= 2;
}
static int street_free(int cx, int cy)
{
    if (cx < 0 || cy < 0 || cx >= GW || cy >= GH)
        return 0;
    return grid[cy * GW + cx] == 0;
}

static void place_ants(void)
{
    static const signed char spots[MAXG][2] = {
        {26,1},{26,15},{14,1},{1,1},{14,15}
    };
    int i, x, y;
    ant_count = 1 + level;  /* 2 a 5 formigas */
    if (ant_count > MAXG)
        ant_count = MAXG;
    for (i = 0; i < MAXG; i++) {
        x = spots[i][0]; y = spots[i][1];
        while (!street_free(x, y) && x > 0)
            x--;
        while (!street_free(x, y) && y < GH - 1)
            y++;
        while (manh(x, y, cap_home_x, cap_home_y) < 4
               && y < GH - 1)
            y++;
        gx[i] = x; gy[i] = y; gstun[i] = 0;
    }
}

static void generate(void)
{
    int i, cx, cy, shape, n, k, ok, tries;
    static const signed char shapes[4][4][2] = {
        {{0,0},{1,0},{0,1},{1,1}},
        {{0,0},{1,0},{2,0},{2,0}},
        {{0,0},{0,1},{0,2},{0,2}},
        {{0,0},{1,0},{0,1},{0,2}}
    };
    static const unsigned char shape_n[4] = {4, 3, 3, 4};
    for (i = 0; i < GW * GH; i++)
        grid[i] = 0;
    for (i = 0; i < 80; i++) {
        cx = 1 + (int)(rnd() % (GW - 4));
        cy = 1 + (int)(rnd() % (GH - 4));
        shape = (int)(rnd() % 4);
        n = shape_n[shape];
        ok = 1;
        for (k = 0; k < n && ok; k++) {
            int x = cx + shapes[shape][k][0];
            int y = cy + shapes[shape][k][1];
            int dx, dy;
            if (near_pad(x, y))
                ok = 0;
            if (x >= GW - 4 && y <= 3)
                ok = 0;         /* canto nordeste livre */
            for (dy = -1; dy <= 1 && ok; dy++)
                for (dx = -1; dx <= 1 && ok; dx++)
                    if (cell_at(x + dx, y + dy) != 0)
                        ok = 0;
        }
        if (!ok)
            continue;
        for (k = 0; k < n; k++) {
            int x = cx + shapes[shape][k][0];
            int y = cy + shapes[shape][k][1];
            grid[y * GW + x] = 1;
        }
    }
    grid[PAD_Y * GW + PAD_X] = 3;
    /* parceiro cada vez mais longe do portao a cada resgate */
    cap_home_x = GW - 2; cap_home_y = 1;
    for (tries = 0; tries < 400; tries++) {
        int want = 12 + level * 2;
        cx = (int)(rnd() % GW);
        cy = (int)(rnd() % GH);
        if (want > 34) want = 34;
        if (street_free(cx, cy)
            && manh(cx, cy, PAD_X, PAD_Y) >= want) {
            cap_home_x = cx; cap_home_y = cy;
            break;
        }
    }
}

static void reset_positions(int fresh_clock)
{
    px = PAD_X; py = PAD_Y;
    cap_x = cap_home_x; cap_y = cap_home_y;
    has_cap = 0;
    grenades = 20;
    health = 100;
    if (fresh_clock)
        time_left = 1001;
    face_dx = 1; face_dy = 0;
    invuln = 60;
    place_ants();
    ai_timer = 20;
    move_timer = 0;
    fire_prev = 0;
    fire_cool = 0;
    paused = 0;
    set_msg(1);
    hud_dirty = 1;
}

static void setup_round(int new_game)
{
    if (new_game) {
        level = 1;
        score = 0;
        kills = 0;
        medal = 0;
        rescues = 0;
        deaths = 0;
        throws = 0;
        blast_kills = 0;
        completed = 0;
        games++;
    }
    frame_no = 0;
    generate();
    reset_positions(1);
    mirror_score();
    game_state = 2;
    draw_scene();
}

static void setup_game(void)
{
    rng_state = 0xACE1U + (unsigned int)ticks
              + (unsigned int)games * 977U;
    setup_round(1);
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    level = 2;
    generate();
    reset_positions(1);
    clear_screen();
#ifdef SG6
    draw_small_centered(0, "ANT ATTACK");
#else
    draw_text_xy(20, 2, "ANT ATTACK", C_TXT, 2);
#endif
    draw_border();
    draw_buildings();
    draw_cell(PAD_X, PAD_Y);
    draw_actors();
#ifdef SG6
    mini_centered(44, "B G M FOGO");
#else
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    scat(buf, player_girl ? "  VOCE E A MENINA"
                           : "  VOCE E O MENINO");
    draw_small_centered(172, buf);
    draw_small_centered(180, "B MENINO G MENINA M FOGO H");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "ACHE O PARCEIRO");
    draw_small_centered(19, "SAIA PELO PORTAO");
    draw_small_centered(26, "GRANADA MATA FORMIGA");
    draw_small_centered(33, "M FOGO VOLTA");
#else
    draw_small_centered(40, "ENTRE EM ANTESCHER PELO PORTAO");
    draw_small_centered(54, "PERTO DO PARCEIRO ELE SEGUE VOCE");
    draw_small_centered(68, "SAIA COM ELE ANTES DO RELOGIO");
    draw_small_centered(82, "PONTOS TEMPO X RESGATE");
    draw_small_centered(96, "10 RESGATES MEDALHA DE OURO");
    draw_small_centered(118, "7 6 5 8 MOVE  M GRANADA");
    draw_small_centered(132, "ENTER PAUSA  T TITULO  M VOLTA");
    draw_small_centered(150, "GRANADA TAMBEM FERE HUMANOS");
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
    clear_screen();
    draw_line(0, medal ? "MEDALHA DE OURO" : "FIM DE JOGO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    draw_num_line(3, "RESGATES ", rescues);
    draw_num_line(4, "FORMIGAS ", kills);
    draw_num_line(5, "RECORD ", hi_score);
#ifdef SG6
    draw_small_centered(44, "M FOGO VOLTA");
#else
    draw_small_centered(150, "M OU FOGO VOLTA");
#endif
}

static void draw_round_msg(void)
{
    clear_screen();
    draw_line(1, "RESGATADO!", C_TXT);
    draw_num_line(3, "RESGATES ", rescues);
    draw_num_line(4, "PONTOS ", score);
    draw_line(5, "OUTRO ESPERA...", C_TXT);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void game_over(void)
{
    game_state = 3;
    mirror_score();
    draw_end();
    sfx_doom();
}

static void round_won(void)
{
    completed++;
    rescues++;
    if (rescues >= 10) {
        medal = 1;
        game_over();
        return;
    }
    level++;
    game_state = 4;
    state_timer = 50;
    draw_round_msg();
    sfx_fanfare();
}

/* morrer nao encerra: volta ao portao com saude e
 * granadas cheias, mas o relogio continua de onde estava */
static void die_attempt(int code)
{
    if (game_state != 2)
        return;
    deaths++;
    hud_dirty = 1;
    sfx_doom();
    if (time_left <= 0) {
        game_over();
        return;
    }
    reset_positions(0);
    set_msg(code);
    draw_scene();
}

/* ---------------- movimento e IA -------------------------------- */
static int can_enter(int x, int y)
{
    if (x < 0 || y < 0 || x >= GW || y >= GH)
        return 0;
    return grid[y * GW + x] != 1;
}
static const signed char dirs[4][2] = {
    {1,0},{-1,0},{0,1},{0,-1}
};

static void check_ant_contact(void)
{
    int i, bite;
    if (game_state != 2 || invuln > 0)
        return;
    for (i = 0; i < ant_count; i++) {
        bite = 0;
        if (gstun[i] <= 0 && gx[i] == px && gy[i] == py)
            bite = 1;
        if (has_cap && gstun[i] <= 0
            && gx[i] == cap_x && gy[i] == cap_y)
            bite = 1;
        if (bite) {
            health -= 25;
            invuln = 90;
            gstun[i] = 240;     /* formiga recua atordoada */
            hud_dirty = 1;
            set_msg(6);
            sfx_bad();
            draw_actors();
            if (health <= 0)
                die_attempt(7);
            return;
        }
    }
}

static void ant_step(int i)
{
    int k, ox = gx[i], oy = gy[i], best = 999;
    int bx = ox, by = oy, cur, tx, ty;
    if (gstun[i] > 0)
        return;
    /* formigas cacam os dois humanos; sem o parceiro a
     * tiracolo, cacam o jogador */
    tx = px; ty = py;
    if (has_cap && manh(ox, oy, cap_x, cap_y)
                   < manh(ox, oy, px, py)) {
        tx = cap_x; ty = cap_y;
    }
    cur = manh(ox, oy, tx, ty);
    for (k = 0; k < 4; k++) {
        int nx = ox + dirs[k][0], ny = oy + dirs[k][1];
        int d;
        if (!can_enter(nx, ny))
            continue;
        d = manh(nx, ny, tx, ty);
        if (d < best && d <= cur + 1) {
            best = d; bx = nx; by = ny;
        }
    }
    gx[i] = bx; gy[i] = by;
    if (bx != ox || by != oy) {
        draw_cell(ox, oy);
        draw_actors();
        check_ant_contact();
    }
}

/* granada: voa 3 celulas na direcao encarada (para no
 * bloco) e explode em 3x3; mata formigas (+50) e fere
 * humanos na area (-50 de saude) */
static void player_fire(void)
{
    int i, k, tx = px, ty = py, hit = 0, hurt = 0;
    if (fire_cool > 0)
        return;
    fire_cool = 12;
    if (grenades <= 0) {
        set_msg(5);
        sfx_bad();
        return;
    }
    grenades--;
    throws++;
    hud_dirty = 1;
    shot_sfx(180);
    for (k = 0; k < 3; k++) {
        if (!can_enter(tx + face_dx, ty + face_dy))
            break;
        tx += face_dx; ty += face_dy;
    }
    rect(GX + (tx - 1) * 4, GY + (ty - 1) * 8, 12, 24, C_TXT);
    for (i = 0; i < ant_count; i++) {
        if (gx[i] >= 0 && cheb(gx[i], gy[i], tx, ty) <= 1) {
            gx[i] = -5; gy[i] = -5;
            gstun[i] = 30000;
            kills++;
            blast_kills++;
            hit = 1;
            add_score(50);
        }
    }
    if (cheb(px, py, tx, ty) <= 1)
        hurt = 1;
    if (has_cap && cheb(cap_x, cap_y, tx, ty) <= 1)
        hurt = 1;
    draw_scene();
    if (hurt) {
        health -= 50;
        invuln = 90;
        hud_dirty = 1;
        set_msg(4);
        sfx_bad();
        if (health <= 0) {
            die_attempt(7);
            return;
        }
    } else
        set_msg(hit ? 3 : 4);
    draw_msg();
    if (hud_dirty)
        draw_hud();
}

static void on_player_cell(void)
{
    if (!has_cap && manh(px, py, cap_x, cap_y) <= 3) {
        has_cap = 1;
        set_msg(2);
        sfx_enc();
        hud_dirty = 1;
    }
    if (has_cap && px == PAD_X && py == PAD_Y
        && manh(cap_x, cap_y, PAD_X, PAD_Y) <= 2) {
        add_score(time_left * level);
        round_won();
    }
}

static void step_game(int input, int fire_held)
{
    int dx = 0, dy = 0, ox, oy, period, i;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (fire_cool > 0) fire_cool--;
    for (i = 0; i < MAXG; i++)
        if (gstun[i] > 0) gstun[i]--;
    if (invuln > 0) invuln--;
    if (frame_no % 6 == 0) {
        time_left--;
        if (time_left % 5 == 0)
            hud_dirty = 1;      /* HUD nao redesenha a cada tick */
        if (time_left <= 0) {
            time_left = 0;
            set_msg(8);
            game_over();
            return;
        }
    }
    if (msg_timer > 0 && --msg_timer == 0 && msg_code != 2)
        msg_code = 0;

    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    else if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    if (move_timer > 0)
        move_timer--;
    if (dx != 0 || dy != 0) {
        face_dx = dx; face_dy = dy;
    }
    if ((dx != 0 || dy != 0) && move_timer <= 0) {
        ox = px; oy = py;
        if (can_enter(px + dx, py + dy)) {
            px += dx; py += dy;
            if (has_cap) {
                draw_cell(cap_x, cap_y);
                cap_x = ox; cap_y = oy;
            }
            draw_cell(ox, oy);
            draw_actors();
            hud_dirty = 1;      /* bussola do HUD */
            on_player_cell();
            if (game_state != 2)
                return;
            check_ant_contact();
            if (game_state != 2)
                return;
        }
        move_timer = 3;
    }

    if (fire_held && !fire_prev)
        player_fire();
    fire_prev = fire_held;
    if (game_state != 2)
        return;

    period = 10 - level;
    if (has_cap)
        period--;
    if (period < 5) period = 5;
    if (--ai_timer <= 0) {
        ai_timer = period;
        for (i = 0; i < ant_count; i++) {
            ant_step(i);
            if (game_state != 2)
                return;
        }
    }
    if ((frame_no & 7) == 0)
        draw_actors();          /* formiga atordoada pisca */
    draw_msg();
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
    int i;
    level = 1;
    health = 100;
    player_girl = 0; face_dx = 1; face_dy = 0;
    invuln = 0; medal = 0;
    score = 0;
    hi_score = 0;
    px = PAD_X; py = PAD_Y;
    cap_x = GW - 2; cap_y = 1;
    cap_home_x = GW - 2; cap_home_y = 1;
    has_cap = 0; grenades = 20; time_left = 1001;
    kills = 0; rescues = 0; deaths = 0;
    throws = 0; blast_kills = 0; completed = 0; games = 0;
    paused = 0; frame_no = 0; state_timer = 0;
    ant_count = 2; ai_timer = 20; move_timer = 0;
    fire_prev = 0; fire_cool = 0; msg_code = 0; msg_timer = 0;
    for (i = 0; i < MAXG; i++) {
        gx[i] = GW - 2; gy[i] = 1; gstun[i] = 0;
    }
    hud_dirty = 0; sound_timer = 0; msg_drawn = -1;
    rng_state = 0xACE1U;
    game_state = 0;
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
        int input, fire_held;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        if (game_state == 0) {
            if (ev_char == 'B') {
                player_girl = 0;
                draw_title();
            } else if (ev_char == 'G') {
                player_girl = 1;
                draw_title();
            } else if (ev_char == 'H') {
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
            if (--state_timer <= 0)
                setup_round(0);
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
                step_game(input, fire_held);
            }
        }
        frame_wait();
    }
    return 0;
}
