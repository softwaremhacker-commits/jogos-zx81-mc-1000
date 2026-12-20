/*
 * GROUND ATTACK ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -----------------------------------------------------
 * Edicao ZX81 confirmada em descricao publica: anuncio da
 * Silversoft na Sinclair User de setembro de 1983 anuncia
 * "GROUND ATTACK (ZX) - Finally... a version of the
 * Spectrum best seller for ZX81 owners, true to the
 * original", listado a 3.95 libras na lista ZX81. As
 * regras publicas (anuncio da versao Spectrum, da qual a
 * ZX81 se diz fiel): jogo tipo Scramble, pilotar a nave
 * por cavernas tortuosas destruindo lancadores de misseis
 * e depositos de combustivel inimigos, com lasers,
 * bombas, explosoes, pontuacao continua, foguetes,
 * depositos de combustivel e alienigenas aereos.
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir dessas regras publicas. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do original
 * foi copiado; desenhos e sons sao originais, feitos para
 * o MC-1000. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 29 do conjunto ZX 81 - MC 1000. Motor no padrao
 * do conjunto: modo de jogo do MC-1000 (-subtype=gaming,
 * TLOAD, pagina de variaveis reinicializada, placar
 * espelhado, IRQ da ROM nao encadeada, tick proprio de
 * 368 Hz), matriz do teclado direto pelo AY-3-8910 com
 * reg7 reescrito a cada varredura, desenho incremental
 * (terreno por faixas de diferenca entre colunas), quem
 * comeca escolhe teclado/joystick (Q e o baixo do
 * joystick 1). Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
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
#define C_GHOST   3
#define C_DOT     1
#define C_LOOT    1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_GHOST   0
#define C_DOT     0
#define C_FRUIT   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PLAYER  1
#define C_GHOST   3
#define C_DOT     1
#define C_LOOT    1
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
 * Ground Attack (Silversoft, ZX81): tipo Scramble. A nave
 * voa sem parar da esquerda para a direita sobre a
 * superficie e depois pelas cavernas; laser para a frente
 * e bombas para os alvos do solo: lancadores de misseis
 * (que disparam foguetes) e depositos de combustivel
 * (destruir reabastece; o combustivel cai sem parar).
 * Alienigenas aereos vem de frente. Bater no terreno, num
 * alienigena, num foguete ou ficar sem combustivel custa
 * uma das 3 vidas e relanca o setor. Vencer o setor leva
 * ao seguinte, mais estreito e rapido. */
#define MAX_T 8
#define MAX_A 4
#define MAX_K 4
#define MAX_S 4
#define MAX_B 2
#define SECTOR_LEN 220

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 setor */
int level, lives, score, hi_score;
int px, py, speed_sel;
int fuel, distance, targets_down, kills, deaths, completed;
int paused, frame_no, games, state_timer;
int scroll_timer, alien_timer, rocket_timer;
int laser_cool, bomb_cool, spawn_count, last_spawn;
unsigned char top_h[32], bot_h[32];
unsigned char tx[MAX_T], ty[MAX_T], ttype[MAX_T], talive[MAX_T];
unsigned char ax[MAX_A], ay[MAX_A], aalive[MAX_A];
unsigned char kx[MAX_K], ky[MAX_K], kalive[MAX_K];
unsigned char sx[MAX_S], sy[MAX_S], salive[MAX_S];
unsigned char bx[MAX_B], by[MAX_B], balive[MAX_B];
signed char bvx[MAX_B], bvy[MAX_B];
static int hud_dirty, sound_timer;
static int gen_top, gen_bot, gen_center;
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

static void draw_hud(void)
{
    char buf[40], num[10];
    int bar;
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
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "S");
    num_to_str(num, level); scat(buf, num);
    mini_text(36, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(52, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 13, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 1, buf, C_TXT, 1);
    scopy(buf, "SET ");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(56, 1, buf, C_TXT, 1);
    scopy(buf, "VD ");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(96, 1, buf, C_TXT, 1);
    draw_text_xy(2, 8, "COMB", C_TXT, 1);
    bar = fuel / 16;
    if (bar > 62) bar = 62;
    if (bar < 0) bar = 0;
    rect(20, 8, 64, 4, C_TXT);
    rect(21, 9, 62, 2, C_BG);
    if (bar > 0)
        rect(21, 9, bar, 2, fuel < 200 ? C_GHOST : C_WALL);
#endif
    hud_dirty = 0;
}

/* ---------------- desenho da cena ------------------------------- */

static int near(int ax2, int ay2, int bx2, int by2,
                int rx2, int ry2)
{
    int dx = ax2 - bx2, dy = ay2 - by2;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx < rx2 && dy < ry2;
}

static void draw_terrain_col(int col)
{
    int x = col * 4;
    if (top_h[col] > 14)
        rect(x, 14, 4, top_h[col] - 14, C_WALL);
    rect(x, bot_h[col], 4, 192 - bot_h[col], C_WALL);
}

/* partes: dx,dy,w,h,cor (0 principal 1 fundo 2 texto 3 perigo) */
static const signed char ship_parts[5][5] = {
    {-7,-1,11,3,0},{4,-2,4,2,0},{-7,-5,3,4,0},
    {-2,2,6,2,0},{1,-3,3,2,1}
};
static const signed char fuel_parts[3][5] = {
    {-4,0,9,8,0},{-4,3,9,2,3},{-1,-2,3,2,0}
};
static const signed char launch_parts[3][5] = {
    {-5,5,11,3,0},{-2,-3,4,8,0},{-1,-6,2,3,2}
};
static const signed char alien_parts[4][5] = {
    {-5,-2,11,4,0},{-3,-4,6,2,0},{-3,-1,2,2,1},{2,-1,2,2,1}
};
static void draw_parts(int x, int y,
                       const signed char (*parts)[5], int n,
                       unsigned char main_c)
{
    int i;
    for (i = 0; i < n; i++) {
        unsigned char c = main_c;
        if (parts[i][4] == 1) c = C_BG;
        if (parts[i][4] == 2) c = C_TXT;
        if (parts[i][4] == 3) c = C_GHOST;
        rect(x + parts[i][0], y + parts[i][1],
             parts[i][2], parts[i][3], c);
    }
}

static void draw_ship(void)
{
    draw_parts(px, py, ship_parts, 5, C_PLAYER);
    if ((frame_no >> 1) & 1)
        rect(px - 10, py, 3, 1, C_GHOST);
}

static void draw_target(int i)
{
    if (ttype[i] == 1)
        draw_parts(tx[i], ty[i], fuel_parts, 3, C_DOT);
    else
        draw_parts(tx[i], ty[i], launch_parts, 3, C_GHOST);
}

static void draw_alien(int i)
{
    draw_parts(ax[i], ay[i], alien_parts, 4, C_GHOST);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAX_T; i++)
        if (talive[i])
            draw_target(i);
    for (i = 0; i < MAX_A; i++)
        if (aalive[i])
            draw_alien(i);
    for (i = 0; i < MAX_K; i++)
        if (kalive[i]) {
            rect(kx[i] - 1, ky[i] - 4, 3, 7, C_TXT);
            rect(kx[i] - 2, ky[i] + 3, 5, 2, C_GHOST);
        }
    for (i = 0; i < MAX_S; i++)
        if (salive[i])
            rect(sx[i], sy[i] - 1, 6, 2, C_TXT);
    for (i = 0; i < MAX_B; i++)
        if (balive[i])
            rect(bx[i] - 2, by[i] - 2, 4, 4, C_TXT);
    draw_ship();
}

/* apaga uma caixa e repoe o terreno que a cruza e a nave;
 * as demais entidades se redesenham no proprio passo e no
 * redesenho periodico */
static void erase_area(int x, int y, int w, int h)
{
    int col;
    if (x < 0) { w += x; x = 0; }
    if (y < 14) { h += y - 14; y = 14; }
    if (w <= 0 || h <= 0)
        return;
    rect(x, y, w, h, C_BG);
    for (col = x / 4; col < 32 && col * 4 < x + w; col++) {
        int cx = col * 4;
        if (top_h[col] > y)
            rect(cx, y, 4,
                 (top_h[col] < y + h ? top_h[col] : y + h) - y,
                 C_WALL);
        if (bot_h[col] < y + h) {
            int sy2 = bot_h[col] > y ? bot_h[col] : y;
            rect(cx, sy2, 4, y + h - sy2, C_WALL);
        }
    }
    if (px - x > -14 && px - x < w + 14
        && py - y > -10 && py - y < h + 10)
        draw_ship();
}

static void draw_scene(void)
{
    int col;
    clear_screen();
    for (col = 0; col < 32; col++)
        draw_terrain_col(col);
    draw_hud();
    draw_entities();
}

/* ---------------- geracao do terreno ---------------------------- */

static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

/* avanca o gerador um passo; d = distancia de fase */
static void gen_step(int d)
{
    int gap, want_top, want_bot;
    gen_center += (int)(rnd() % 5) - 2;
    gen_center = clampi(gen_center, 72, 118);
    if (d < 50) {                       /* superficie aberta */
        want_top = 14;
        want_bot = 158 + (int)(rnd() % 9) - 4;
    } else {
        if (d < 130)
            gap = 100 - level * 4;
        else if (d < 200)
            gap = 84 - level * 4;
        else
            gap = 70 - level * 3;
        if (gap < 54) gap = 54;
        want_top = gen_center - gap / 2;
        want_bot = gen_center + gap / 2;
    }
    /* mudanca suave: no maximo 3 por coluna */
    gen_top += clampi(want_top - gen_top, -3, 3);
    gen_bot += clampi(want_bot - gen_bot, -3, 3);
    gen_top = clampi(gen_top, 14, 120);
    gen_bot = clampi(gen_bot, gen_top + 50, 188);
}

static void spawn_target(int x, int type)
{
    int i, col = clampi(x / 4, 0, 31);
    for (i = 0; i < MAX_T; i++)
        if (!talive[i]) {
            talive[i] = 1;
            ttype[i] = (unsigned char)type;
            tx[i] = (unsigned char)x;
            ty[i] = (unsigned char)(bot_h[col] - 8);
            return;
        }
}

static void fill_terrain(void)
{
    int col;
    gen_top = 14;
    gen_bot = 162;
    gen_center = 95;
    for (col = 0; col < 32; col++) {
        gen_step(20 + col);
        top_h[col] = (unsigned char)gen_top;
        bot_h[col] = (unsigned char)gen_bot;
    }
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAX_T; i++) talive[i] = 0;
    for (i = 0; i < MAX_A; i++) aalive[i] = 0;
    for (i = 0; i < MAX_K; i++) kalive[i] = 0;
    for (i = 0; i < MAX_S; i++) salive[i] = 0;
    for (i = 0; i < MAX_B; i++) balive[i] = 0;
}

static void load_sector(void)
{
    px = 24;
    py = 90;
    distance = 0;
    fuel = 1000;
    frame_no = 0;
    paused = 0;
    scroll_timer = 4;
    alien_timer = 120;
    rocket_timer = 90;
    laser_cool = 0;
    bomb_cool = 0;
    spawn_count = 0;
    last_spawn = -20;
    clear_entities();
    fill_terrain();
    spawn_target(90, 0);                /* lancador a vista */
    spawn_target(114, 1);               /* combustivel a vista */
    hud_dirty = 1;
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    targets_down = 0;
    kills = 0;
    deaths = 0;
    completed = 0;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_sector();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
#ifdef SG6
    draw_small_centered(0, "GROUND ATTACK");
#else
    draw_line(0, "GROUND", C_TXT);
    draw_line(1, "ATTACK", C_TXT);
#endif
    level = 1;
    clear_entities();
    fill_terrain();
    spawn_target(90, 0);
    spawn_target(114, 1);
    px = 24; py = 90;
    frame_no = 0;
    {
        int col;
        for (col = 0; col < 32; col++)
            draw_terrain_col(col);
    }
    draw_entities();
#ifdef SG6
    draw_small_centered(26, "1-3 VEL H AJUDA");
    draw_small_centered(32, "M FOGO COMECA");
#else
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    scat(buf, " VEL ");
    num_to_str(num, speed_sel); scat(buf, num);
    draw_small_centered(118, buf);
    draw_small_centered(126, "1-3 VELOCIDADE H AJUDA");
    draw_small_centered(134, "7 6 5 8 MOVE M LASER B BOMBA");
    draw_small_centered(150, "M OU FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "VOE PELAS CAVERNAS");
    draw_small_centered(18, "M LASER B BOMBA");
    draw_small_centered(24, "COMBUSTIVEL ACABA");
    draw_small_centered(30, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "VOE SEM PARAR PELA CAVERNA");
    draw_small_centered(54, "7 6 5 8 OU O P: MOVE");
    draw_small_centered(68, "M ESPACO: LASER B: BOMBA");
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
    scopy(buf, "SETOR ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " ALVOS ");
    num_to_str(num, targets_down); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_sector_msg(void)
{
    clear_screen();
    draw_line(1, "SETOR LIMPO!", C_TXT);
    draw_num_line(3, "SETOR ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void sector_cleared(void)
{
    completed++;
    level++;
    add_score(500);
    game_state = 4;
    state_timer = 50;
    draw_sector_msg();
    sfx_fanfare();
}

static void game_over(void)
{
    game_state = 3;
    mirror_score();
    draw_end();
}

static void die_player(void)
{
    if (game_state != 2)
        return;
    deaths++;
    lives--;
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) {
        game_over();
        return;
    }
    load_sector();
}

static void target_down(int i)
{
    int was_fuel = ttype[i] == 1;
    talive[i] = 0;
    targets_down++;
    if (was_fuel) {
        fuel += 300;
        if (fuel > 1000) fuel = 1000;
        add_score(80);
    } else
        add_score(100);
    shot_sfx(140);
    erase_area(tx[i] - 7, ty[i] - 8, 15, 17);
}

/* rola o terreno uma coluna (4 px) para a esquerda */
static void scroll_terrain(void)
{
    int col, i;
    unsigned char old_top[32], old_bot[32];
    for (i = 0; i < MAX_T; i++)
        if (talive[i])
            rect(tx[i] - 7, ty[i] - 8, 15, 17, C_BG);
    for (col = 0; col < 32; col++) {
        old_top[col] = top_h[col];
        old_bot[col] = bot_h[col];
    }
    for (col = 0; col < 31; col++) {
        top_h[col] = top_h[col + 1];
        bot_h[col] = bot_h[col + 1];
    }
    gen_step(distance + 52);
    top_h[31] = (unsigned char)gen_top;
    bot_h[31] = (unsigned char)gen_bot;
    /* faixas de diferenca por coluna */
    for (col = 0; col < 32; col++) {
        int x = col * 4;
        if (top_h[col] > old_top[col])
            rect(x, old_top[col], 4,
                 top_h[col] - old_top[col], C_WALL);
        else if (top_h[col] < old_top[col])
            rect(x, top_h[col], 4,
                 old_top[col] - top_h[col], C_BG);
        if (bot_h[col] < old_bot[col])
            rect(x, bot_h[col], 4,
                 old_bot[col] - bot_h[col], C_WALL);
        else if (bot_h[col] > old_bot[col])
            rect(x, old_bot[col], 4,
                 bot_h[col] - old_bot[col], C_BG);
    }
    for (i = 0; i < MAX_T; i++)
        if (talive[i]) {
            if (tx[i] < 6) {
                talive[i] = 0;
                continue;
            }
            tx[i] = (unsigned char)(tx[i] - 4);
            ty[i] = (unsigned char)
                (bot_h[clampi(tx[i] / 4, 0, 31)] - 8);
        }
    distance++;
    /* novo alvo na borda direita de vez em quando */
    if (distance - last_spawn > 14 && (rnd() % 100) < 75) {
        last_spawn = distance;
        spawn_count++;
        spawn_target(122, (spawn_count % 3 == 0) ? 1 : 0);
    }
    for (i = 0; i < MAX_T; i++)
        if (talive[i]) {
            col = clampi(tx[i] / 4, 1, 30);
            draw_terrain_col(col - 1);
            draw_terrain_col(col);
            draw_terrain_col(col + 1);
        }
    for (i = 0; i < MAX_T; i++)
        if (talive[i])
            draw_target(i);
    draw_ship();
}

static int ship_crashed(void)
{
    int cols[3], i;
    cols[0] = clampi((px - 6) / 4, 0, 31);
    cols[1] = clampi(px / 4, 0, 31);
    cols[2] = clampi((px + 6) / 4, 0, 31);
    for (i = 0; i < 3; i++) {
        if (py - 4 < top_h[cols[i]])
            return 1;
        if (py + 4 > bot_h[cols[i]])
            return 1;
    }
    return 0;
}

static void step_game(int input, int fire_held, int bomb_held)
{
    int i, ox, oy;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (laser_cool > 0) laser_cool--;
    if (bomb_cool > 0) bomb_cool--;

    /* combustivel cai sem parar */
    if ((frame_no & 1) == 0) {
        fuel--;
        if (fuel <= 0) {
            fuel = 0;
            die_player();
            return;
        }
    }

    /* movimento da nave */
    ox = px; oy = py;
    if (input & MOVE_LEFT) px -= 2;
    if (input & MOVE_RIGHT) px += 2;
    if (input & MOVE_UP) py -= 2;
    if ((input & MOVE_DOWN) && !bomb_held) py += 2;
    px = clampi(px, 12, 72);
    py = clampi(py, 20, 184);
    if (px != ox || py != oy)
        erase_area(ox - 11, oy - 7, 23, 15);
    if (ship_crashed()) {
        die_player();
        return;
    }

    /* laser */
    if (fire_held && !bomb_held && laser_cool == 0) {
        for (i = 0; i < MAX_S; i++)
            if (!salive[i]) {
                salive[i] = 1;
                sx[i] = (unsigned char)(px + 8);
                sy[i] = (unsigned char)py;
                laser_cool = 7;
                shot_sfx(300);
                break;
            }
    }
    /* bomba */
    if (bomb_held && bomb_cool == 0) {
        for (i = 0; i < MAX_B; i++)
            if (!balive[i]) {
                balive[i] = 1;
                bx[i] = (unsigned char)(px + 4);
                by[i] = (unsigned char)(py + 4);
                bvx[i] = 2;
                bvy[i] = 1;
                bomb_cool = 22;
                shot_sfx(420);
                break;
            }
    }

    /* rolagem */
    if (--scroll_timer <= 0) {
        scroll_timer = 6 - speed_sel;
        scroll_terrain();
        if (distance >= SECTOR_LEN) {
            sector_cleared();
            return;
        }
        if (ship_crashed()) {
            die_player();
            return;
        }
    }

    /* tiros de laser */
    for (i = 0; i < MAX_S; i++) {
        int col, hit = 0, j;
        if (!salive[i])
            continue;
        ox = sx[i]; oy = sy[i];
        sx[i] = (unsigned char)(sx[i] + 4);
        col = clampi(sx[i] / 4, 0, 31);
        if (sx[i] > 124 || sy[i] < top_h[col]
            || sy[i] > bot_h[col])
            hit = 1;
        for (j = 0; j < MAX_T && !hit; j++)
            if (talive[j] && near(sx[i], sy[i], tx[j], ty[j] + 1, 7, 9)) {
                hit = 1;
                salive[i] = 0;
                erase_area(ox - 2, oy - 3, 12, 7);
                target_down(j);
            }
        for (j = 0; j < MAX_A && !hit; j++)
            if (aalive[j] && near(sx[i], sy[i], ax[j], ay[j], 7, 6)) {
                hit = 1;
                salive[i] = 0;
                aalive[j] = 0;
                kills++;
                add_score(50);
                shot_sfx(180);
                erase_area(ox - 2, oy - 3, 12, 7);
                erase_area(ax[j] - 7, ay[j] - 6, 15, 13);
            }
        for (j = 0; j < MAX_K && !hit; j++)
            if (kalive[j] && near(sx[i], sy[i], kx[j], ky[j], 5, 7)) {
                hit = 1;
                salive[i] = 0;
                kalive[j] = 0;
                kills++;
                add_score(30);
                shot_sfx(200);
                erase_area(ox - 2, oy - 3, 12, 7);
                erase_area(kx[j] - 4, ky[j] - 6, 9, 13);
            }
        if (salive[i]) {
            if (hit)
                salive[i] = 0;
            erase_area(ox - 2, oy - 3, 12, 7);
        }
    }

    /* bombas */
    for (i = 0; i < MAX_B; i++) {
        int col, j, boom = 0;
        if (!balive[i])
            continue;
        ox = bx[i]; oy = by[i];
        if ((frame_no & 3) == 0 && bvy[i] < 4)
            bvy[i]++;
        bx[i] = (unsigned char)(bx[i] + bvx[i]);
        by[i] = (unsigned char)(by[i] + bvy[i]);
        col = clampi(bx[i] / 4, 0, 31);
        if (bx[i] > 126 || by[i] >= bot_h[col] - 2
            || by[i] <= top_h[col] + 2)
            boom = 1;
        for (j = 0; j < MAX_T; j++)
            if (talive[j] && near(bx[i], by[i], tx[j], ty[j] + 1, 8, 10)) {
                boom = 1;
                balive[i] = 0;
                erase_area(ox - 4, oy - 4, 11, 11);
                target_down(j);
                break;
            }
        if (balive[i] && boom) {
            balive[i] = 0;
            shot_sfx(480);
            erase_area(ox - 4, oy - 4, 11, 11);
        } else if (balive[i])
            erase_area(ox - 4, oy - 4, 11, 11);
    }

    /* alienigenas */
    if (--alien_timer <= 0) {
        int gap;
        alien_timer = 130 - level * 8 - speed_sel * 10;
        if (alien_timer < 55) alien_timer = 55;
        for (i = 0; i < MAX_A; i++)
            if (!aalive[i]) {
                gap = bot_h[31] - top_h[31] - 24;
                if (gap < 8) gap = 8;
                aalive[i] = 1;
                ax[i] = 122;
                ay[i] = (unsigned char)
                    (top_h[31] + 12 + (rnd() % gap));
                break;
            }
    }
    for (i = 0; i < MAX_A; i++) {
        if (!aalive[i])
            continue;
        ox = ax[i]; oy = ay[i];
        ax[i] = (unsigned char)(ax[i] - 1
              - (speed_sel > 2 ? 1 : 0));
        if ((frame_no & 7) == 0)
            ay[i] = (unsigned char)(ay[i]
                  + ((frame_no >> 3) & 1 ? 1 : -1));
        if (ax[i] < 6) {
            aalive[i] = 0;
            erase_area(ox - 7, oy - 6, 15, 13);
            continue;
        }
        if (near(ax[i], ay[i], px, py, 10, 7)) {
            die_player();
            return;
        }
        erase_area(ox - 7, oy - 6, 15, 13);
    }

    /* foguetes dos lancadores */
    if (--rocket_timer <= 0) {
        rocket_timer = 100 - level * 7 - speed_sel * 8;
        if (rocket_timer < 45) rocket_timer = 45;
        for (i = 0; i < MAX_T; i++)
            if (talive[i] && ttype[i] == 0
                && tx[i] > px + 16 && tx[i] < 118) {
                int j;
                for (j = 0; j < MAX_K; j++)
                    if (!kalive[j]) {
                        kalive[j] = 1;
                        kx[j] = tx[i];
                        ky[j] = (unsigned char)(ty[i] - 8);
                        shot_sfx(260);
                        break;
                    }
                break;
            }
    }
    for (i = 0; i < MAX_K; i++) {
        int col;
        if (!kalive[i])
            continue;
        ox = kx[i]; oy = ky[i];
        ky[i] = (unsigned char)(ky[i] - 2);
        col = clampi(kx[i] / 4, 0, 31);
        if (ky[i] < top_h[col] + 4 || ky[i] < 18) {
            kalive[i] = 0;
            erase_area(ox - 4, oy - 6, 9, 13);
            continue;
        }
        if (near(kx[i], ky[i], px, py, 8, 7)) {
            die_player();
            return;
        }
        erase_area(ox - 4, oy - 6, 9, 13);
    }

    /* colisao com alvo do solo */
    for (i = 0; i < MAX_T; i++)
        if (talive[i] && near(tx[i], ty[i] + 1, px, py, 10, 9)) {
            die_player();
            return;
        }

    if ((frame_no & 15) == 0)
        draw_entities();
    if (hud_dirty || (frame_no % 20) == 0)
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

/* tecla B segurada (bomba no teclado): linha 2, coluna 0 */
static int read_bomb_key(void)
{
    if (control_joystick_mode)
        return 0;
    return (scan_line(0xFB) & 0x01) != 0;
}

int main(void)
{
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    px = 24; py = 90; speed_sel = 2;
    fuel = 1000; distance = 0;
    targets_down = 0; kills = 0; deaths = 0; completed = 0;
    paused = 0; frame_no = 0; games = 0; state_timer = 0;
    scroll_timer = 4; alien_timer = 120; rocket_timer = 90;
    laser_cool = 0; bomb_cool = 0;
    spawn_count = 0; last_spawn = -20;
    hud_dirty = 0; sound_timer = 0;
    clear_entities();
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
        int input, fire_held, bomb_held;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        bomb_held = read_bomb_key();
        if (control_joystick_mode && input_fire_joy
            && (input & MOVE_DOWN))
            bomb_held = 1;      /* baixo+fogo solta bomba */
        if (game_state == 0) {
            if (ev_char >= '1' && ev_char <= '3') {
                speed_sel = ev_char - '0';
                draw_title();
                sfx_ok();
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
            if (--state_timer <= 0) {
                game_state = 2;
                load_sector();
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
                step_game(input, fire_held, bomb_held);
            }
        }
        frame_wait();
    }
    return 0;
}
