/*
 * BINGO ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * PENDENCIA DECLARADA: a busca em descricoes publicas
 * falhou nesta sessao e a edicao do Bingo no Sinclair
 * ZX81 nao pode ser confirmada (precedente das sequencias
 * 19/20: titulo mantido pelas regras classicas, confirmar
 * a edicao antes de publicar). Implementacao 100%
 * original das regras classicas do bingo britanico de
 * 90 bolas: cartela 3x9 com 15 numeros (5 por linha,
 * colunas por dezena), sorteio sem reposicao e premios de
 * linha, duas linhas e cartela cheia. Nenhuma ROM foi
 * baixada e nenhum codigo ou arte de original foi copiado.
 * Adaptacoes declaradas no README: 3 cartelas adversarias
 * do computador, marcacao manual da sua cartela (sortear
 * sem marcar perde o numero), creditos e valores de
 * premio, pausa e suporte a joystick.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 21 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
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
#define C_GALLOW  2
#define C_MAN     1
#define C_ROPE    3
#define C_CELL    2
#define C_GOOD    0
#define C_BAD     3
#define C_CURSOR  3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_GALLOW  0
#define C_MAN     0
#define C_ROPE    0
#define C_CELL    1
#define C_GOOD    0
#define C_BAD     1
#define C_CURSOR  0
#define BG_BYTE   0xFF
#else
#define C_BG      0
#define C_TXT     1
#define C_GALLOW  2
#define C_MAN     1
#define C_ROPE    3
#define C_CELL    2
#define C_GOOD    1
#define C_BAD     3
#define C_CURSOR  3
#define BG_BYTE   0x00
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
    return row * 6 + 1;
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
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (!control_joystick_mode) {
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {                      /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (input_fire_key) input |= MOVE_FIRE;
    }
    if (!control_joystick_mode) {       /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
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
 * Bingo britanico classico de 90 bolas: cartela 3x9 com 15
 * numeros (5 por linha; colunas por dezena: 1-9, 10-19,
 * ..., 80-90). Voce joga contra 3 cartelas do computador.
 * Cada partida custa 10 creditos. M/espaco (teclado) ou
 * fogo (joystick) sorteia a proxima bola, sem reposicao;
 * as cartelas do computador marcam sozinhas, mas a sua
 * nao: se a bola estiver na sua cartela, aperte B (ou
 * empurre o joystick para cima) para marcar antes do
 * proximo sorteio -- sortear sem marcar perde aquele
 * numero para sempre. Premios, nesta ordem: primeira
 * linha completa 30, duas linhas 60, cartela cheia 150
 * (encerra a partida). Empate na mesma bola paga aos dois;
 * na cartela cheia, se o computador fechar e voce ainda
 * puder fechar marcando a mesma bola, a partida espera a
 * sua marcacao. Creditos abaixo de 10: a banca renova
 * para 100. Partidas sem fim, vitorias/derrotas e recorde
 * de creditos da sessao. */
int game_state;   /* 0 titulo 1 ajuda 2 partida 3 fim */
int score, hi_score, round_no, wins, losses, games;
int balls_drawn, last_ball, pending_mark, missed_count;
int player_marked, full_winner, paused, message_code;
int cards[108];          /* 4 cartelas x 27 casas, 0 = vazio */
int marked_cells[108];
int missed_cells[27];    /* so a cartela do jogador */
int marked_counts[4], line_counts[4];
int prize_winner[3];     /* -1 ninguem 0 voce 1 cpu 2 ambos */
int prize_ball[3];
static int ball_order[90];
static int cpu_full_pending;
static unsigned int rng_state;

static const unsigned char patterns[6][27] = {
    {1,0,1,1,0,1,0,0,1, 1,1,1,0,1,0,0,0,1, 1,0,0,1,0,0,1,1,1},
    {0,1,0,0,1,1,1,0,1, 0,1,1,1,1,0,0,1,0, 1,0,0,0,1,1,0,1,1},
    {1,0,1,0,0,0,1,1,1, 1,1,1,0,0,1,0,1,0, 0,0,1,1,1,1,0,1,0},
    {1,1,1,0,1,0,0,1,0, 1,1,1,0,0,0,0,1,1, 0,0,1,1,0,1,1,1,0},
    {0,1,1,1,0,0,0,1,1, 1,0,0,1,1,0,1,1,0, 1,0,0,0,0,1,1,1,1},
    {1,1,1,0,0,0,1,0,1, 0,0,1,1,1,0,1,1,0, 0,1,1,0,1,1,1,0,0}
};
static const int prize_value[3] = {30, 60, 150};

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
/* digito estreito 2x3 p/ caber dois numa casa de 6 */
static const unsigned char tiny_digit[10][3] = {
    {3,2,3},{1,1,1},{3,1,2},{3,1,3},{2,3,1},
    {3,2,1},{2,3,3},{3,1,1},{3,3,3},{3,3,1}
};
static void tiny_num2(int x, int y, int n, unsigned char c)
{
    int r, col, d;
    if (n >= 10) {
        d = n / 10;
        for (r = 0; r < 3; r++)
            for (col = 0; col < 2; col++)
                if (tiny_digit[d][r] & (2 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 3;
    } else
        x += 1;
    d = n % 10;
    for (r = 0; r < 3; r++)
        for (col = 0; col < 2; col++)
            if (tiny_digit[d][r] & (2 >> col))
                sg_plot_el(x + col, y + r, c);
}
#endif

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
    scopy(buf, "C");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "B");
    num_to_str(num, balls_drawn); scat(buf, num);
    mini_text(24, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, wins); scat(buf, num);
    scat(buf, "D");
    num_to_str(num, losses); scat(buf, num);
    mini_text(48, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "CRED ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "BOLA ");
    num_to_str(num, balls_drawn); scat(buf, num);
    scat(buf, "/90");
    draw_text_xy(56, 2, buf, C_TXT, 1);
    scopy(buf, "V");
    num_to_str(num, wins); scat(buf, num);
    scat(buf, " D");
    num_to_str(num, losses); scat(buf, num);
    draw_text_xy(102, 2, buf, C_TXT, 1);
#endif
}

static const char *message_text(void)
{
    if (message_code == 1) return "MARQUE COM B!";
    if (message_code == 2) return "NAO TEM";
    if (message_code == 3) return "MARCADO!";
    if (message_code == 4) return "PERDEU O NUMERO";
    if (message_code == 5) return "LINHA! +30";
    if (message_code == 6) return "2 LINHAS! +60";
    if (message_code == 7) return "CARTELA CHEIA!";
    if (message_code == 8) return "CPU FEZ LINHA";
    if (message_code == 9) return "SEM MARCA";
    if (message_code == 10) return "CPU 2 LINHAS";
    return "SORTEIE A BOLA";
}

static void draw_prizes(void)
{
    char buf[40];
    int i;
    static const char *names[3] = {"LIN", "2LI", "CHE"};
#ifdef SG6
    for (i = 0; i < 3; i++) {
        scopy(buf, names[i]);
        scat(buf, prize_winner[i] < 0 ? " -" :
             prize_winner[i] == 1 ? " CPU" : " VOCE");
        mini_text(26, 5 + i * 4, buf,
                  prize_winner[i] < 0 ? C_TXT :
                  prize_winner[i] == 1 ? C_BAD : C_GOOD);
    }
#else
    for (i = 0; i < 3; i++) {
        char num[10];
        scopy(buf, names[i]);
        scat(buf, " ");
        num_to_str(num, prize_value[i]); scat(buf, num);
        scat(buf, prize_winner[i] < 0 ? " -" :
             prize_winner[i] == 1 ? " CPU" : " VOCE");
        draw_text_xy(52, 18 + i * 10, buf,
                     prize_winner[i] < 0 ? C_TXT :
                     prize_winner[i] == 1 ? C_BAD : C_TXT, 1);
    }
#endif
}

static void draw_ball(void)
{
    char buf[10];
#ifdef SG6
    rect_el(2, 5, 18, 11, C_CELL);
    rect_el(4, 7, 14, 7, C_BG);
    if (last_ball > 0) {
        num_to_str(buf, last_ball);
        draw_text_xy(last_ball < 10 ? 10 : 8, 8, buf, C_TXT, 1);
    } else
        draw_text_xy(10, 8, "?", C_TXT, 1);
    mini_text(4, 17, "BOLA", C_TXT);
#else
#ifdef MONO
    rect(4, 16, 40, 34, C_TXT);
#else
    rect(4, 16, 40, 34, C_CELL);
#endif
    rect(8, 20, 32, 26, C_BG);
    if (last_ball > 0) {
        num_to_str(buf, last_ball);
        draw_text_xy(last_ball < 10 ? 19 : 13, 24, buf, C_TXT, 3);
    } else
        draw_text_xy(19, 24, "?", C_TXT, 3);
    draw_text_xy(12, 52, "BOLA", C_TXT, 1);
#endif
}

static void draw_cpu(void)
{
    char buf[40], num[10];
    int i;
#ifdef SG6
    for (i = 1; i < 4; i++) {
        scopy(buf, "CPU");
        num_to_str(num, i); scat(buf, num);
        scat(buf, " ");
        num_to_str(num, marked_counts[i]); scat(buf, num);
        scat(buf, "/15");
        mini_text(2, 21 + (i - 1) * 4, buf, C_TXT);
        rect_el(42, 21 + (i - 1) * 4, marked_counts[i], 2, C_GOOD);
    }
#else
    for (i = 1; i < 4; i++) {
        int y = 62 + (i - 1) * 11;
        scopy(buf, "CPU");
        num_to_str(num, i); scat(buf, num);
        scat(buf, " ");
        num_to_str(num, marked_counts[i]); scat(buf, num);
        scat(buf, "/15 LIN ");
        num_to_str(num, line_counts[i]); scat(buf, num);
        draw_text_xy(4, y, buf, C_TXT, 1);
        rect(84, y, 30, 5, C_CELL);
        rect(84, y, marked_counts[i] * 2, 5, C_BAD);
    }
#endif
}

static void draw_card(void)
{
    int r, c;
#ifdef SG6
    draw_small_centered(32, message_text());
    for (r = 0; r < 3; r++)
        for (c = 0; c < 9; c++) {
            int idx = r * 9 + c;
            int x = 4 + c * 6, y = 37 + r * 4;
            unsigned char col = C_TXT;
            if (cards[idx] == 0)
                continue;
            if (marked_cells[idx])
                col = C_GOOD;
            else if (missed_cells[idx])
                col = C_BAD;
            else if (pending_mark && cards[idx] == last_ball)
                col = C_CELL;
            tiny_num2(x, y, cards[idx], col);
        }
#else
    draw_text_xy(4, 96, "SUA CARTELA", C_TXT, 1);
    draw_text_xy(64, 96, message_text(), C_TXT, 1);
    for (r = 0; r < 3; r++)
        for (c = 0; c < 9; c++) {
            int idx = r * 9 + c;
            int x = 1 + c * 14, y = 106 + r * 20;
            unsigned char bg, fg;
            char buf[10];
            if (cards[idx] == 0) {
#ifdef MONO
                rect(x, y, 13, 18, C_TXT);
#else
                rect(x, y, 13, 18, C_BG);
#endif
                continue;
            }
            if (marked_cells[idx]) {
                bg = C_BAD; fg = C_TXT;
#ifdef MONO
                bg = C_TXT; fg = C_BG;
#endif
            } else if (missed_cells[idx]) {
                bg = C_CELL; fg = C_BAD;
#ifdef MONO
                bg = C_BG; fg = C_TXT;
#endif
            } else if (pending_mark && cards[idx] == last_ball) {
                bg = C_TXT; fg = C_CELL;
#ifdef MONO
                bg = C_TXT; fg = C_BG;
#endif
            } else {
                bg = C_CELL; fg = C_TXT;
#ifdef MONO
                bg = C_BG;
#endif
            }
            rect(x, y, 13, 18, bg);
            num_to_str(buf, cards[idx]);
            /* digitos condensados: 3 de largura, 10 de altura */
            {
                int d0 = cards[idx] >= 10 ? buf[0] - '0' : -1;
                int d1 = buf[cards[idx] >= 10 ? 1 : 0] - '0';
                int gx = d0 >= 0 ? x + 3 : x + 5;
                int rr, cc;
                const unsigned char *g;
                if (d0 >= 0) {
                    g = glyph_for((char)('0' + d0));
                    for (rr = 0; rr < 5; rr++)
                        for (cc = 0; cc < 3; cc++)
                            if (g[rr] & (4 >> cc))
                                rect(gx + cc, y + 4 + rr * 2,
                                     1, 2, fg);
                    gx += 4;
                }
                g = glyph_for((char)('0' + d1));
                for (rr = 0; rr < 5; rr++)
                    for (cc = 0; cc < 3; cc++)
                        if (g[rr] & (4 >> cc))
                            rect(gx + cc, y + 4 + rr * 2, 1, 2, fg);
            }
            if (missed_cells[idx]) {
                int k;
                for (k = 0; k < 5; k++)
                    rect(x + 1 + k * 2, y + 15 - k * 3, 2, 2, fg);
            }
        }
    draw_small_centered(170, "M SORTEIA  B MARCA");
    draw_small_centered(180, "ENTER PAUSA 0 SAI");
#endif
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_ball();
    draw_prizes();
    draw_cpu();
    draw_card();
}

static void recount(int card)
{
    int r, c, lines = 0, marked = 0;
    for (r = 0; r < 3; r++) {
        int full = 1, any = 0;
        for (c = 0; c < 9; c++) {
            int idx = card * 27 + r * 9 + c;
            if (cards[idx] != 0) {
                any = 1;
                if (marked_cells[idx])
                    marked++;
                else
                    full = 0;
            }
        }
        if (any && full)
            lines++;
    }
    marked_counts[card] = marked;
    line_counts[card] = lines;
    if (card == 0)
        player_marked = marked;
}

static void check_prizes(int card)
{
    int level;
    recount(card);
    for (level = 1; level <= 3; level++) {
        if (line_counts[card] < level)
            continue;
        if (prize_winner[level - 1] >= 0
            && prize_ball[level - 1] != balls_drawn)
            continue;
        if (prize_winner[level - 1] < 0) {
            prize_winner[level - 1] = card == 0 ? 0 : 1;
            prize_ball[level - 1] = balls_drawn;
        } else if ((card == 0 && prize_winner[level - 1] == 1)
                   || (card != 0 && prize_winner[level - 1] == 0))
            prize_winner[level - 1] = 2;
        else
            continue;
        if (card == 0) {
            score += prize_value[level - 1];
            mirror_score();
            message_code = 4 + level;
        } else if (message_code < 5 || message_code > 7)
            message_code = level == 1 ? 8 : 10;
    }
}

static void end_match(int player_won)
{
    full_winner = player_won ? 0 : 1;
    game_state = 3;
    if (player_won) {
        wins++;
        message_code = 7;
    } else
        losses++;
    mirror_score();
    draw_scene();
#ifdef SG6
    rect_el(8, 13, 48, 12, C_BG);
    draw_small_centered(14, player_won ? "BINGO! VOCE" : "CPU FECHOU");
    draw_small_centered(20, "M/FOGO OUTRA");
#else
    rect(14, 66, 100, 34, C_BG);
    draw_line(4, player_won ? "BINGO!" : "CPU FECHOU", C_TXT);
    draw_small_centered(92, "M/ESPACO/FOGO OUTRA");
#endif
    draw_hud();
    if (player_won)
        sfx_fanfare();
    else
        sfx_doom();
}

static void make_card(int card)
{
    int pat = rnd() % 6;
    int colperm[9], rowperm[3];
    int i, r, c;
    for (i = 0; i < 9; i++) colperm[i] = i;
    for (i = 8; i > 0; i--) {
        int j = rnd() % (i + 1), t = colperm[i];
        colperm[i] = colperm[j]; colperm[j] = t;
    }
    for (i = 0; i < 3; i++) rowperm[i] = i;
    for (i = 2; i > 0; i--) {
        int j = rnd() % (i + 1), t = rowperm[i];
        rowperm[i] = rowperm[j]; rowperm[j] = t;
    }
    for (i = 0; i < 27; i++) {
        cards[card * 27 + i] = 0;
        marked_cells[card * 27 + i] = 0;
    }
    for (c = 0; c < 9; c++) {
        int src = colperm[c];
        int count = 0, lo, span, picked[3], k;
        for (r = 0; r < 3; r++)
            if (patterns[pat][r * 9 + src])
                count++;
        lo = c == 0 ? 1 : c * 10;
        span = c == 0 ? 9 : c == 8 ? 11 : 10;
        for (k = 0; k < count; k++) {
            int n, dup;
            do {
                dup = 0;
                n = lo + rnd() % span;
                for (i = 0; i < k; i++)
                    if (picked[i] == n)
                        dup = 1;
            } while (dup);
            picked[k] = n;
        }
        for (k = 0; k < count; k++)
            for (i = k + 1; i < count; i++)
                if (picked[i] < picked[k]) {
                    int t = picked[k];
                    picked[k] = picked[i]; picked[i] = t;
                }
        {
            int rows_list[3], a, b;
            k = 0;
            for (r = 0; r < 3; r++)
                if (patterns[pat][r * 9 + src])
                    rows_list[k++] = rowperm[r];
            for (a = 0; a < count; a++)
                for (b = a + 1; b < count; b++)
                    if (rows_list[b] < rows_list[a]) {
                        int t = rows_list[a];
                        rows_list[a] = rows_list[b];
                        rows_list[b] = t;
                    }
            for (k = 0; k < count; k++)
                cards[card * 27 + rows_list[k] * 9 + c] = picked[k];
        }
    }
}

static void start_match(void)
{
    int i, card;
    if (score < 10)
        score = 100;
    score -= 10;
    mirror_score();
    rng_state ^= (unsigned int)ticks + 0x9E37U;
    for (card = 0; card < 4; card++) {
        make_card(card);
        marked_counts[card] = 0;
        line_counts[card] = 0;
    }
    for (i = 0; i < 27; i++)
        missed_cells[i] = 0;
    for (i = 0; i < 90; i++)
        ball_order[i] = i + 1;
    for (i = 89; i > 0; i--) {
        int j = rnd() % (i + 1), t = ball_order[i];
        ball_order[i] = ball_order[j]; ball_order[j] = t;
    }
    for (i = 0; i < 3; i++) {
        prize_winner[i] = -1;
        prize_ball[i] = 0;
    }
    balls_drawn = 0;
    last_ball = 0;
    pending_mark = 0;
    missed_count = 0;
    player_marked = 0;
    full_winner = -1;
    cpu_full_pending = 0;
    paused = 0;
    message_code = 0;
    game_state = 2;
    draw_scene();
}

static void setup_game(void)
{
    score = 100;
    round_no = 1;
    wins = 0;
    losses = 0;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    start_match();
    sfx_enc();
}

static void draw_ball_action(void)
{
    int card, i;
    if (game_state != 2 || balls_drawn >= 90)
        return;
    if (pending_mark) {
        for (i = 0; i < 27; i++)
            if (cards[i] == last_ball && !marked_cells[i]) {
                missed_cells[i] = 1;
                missed_count++;
            }
        pending_mark = 0;
        message_code = 4;
        if (cpu_full_pending) {
            draw_scene();
            end_match(0);
            return;
        }
    }
    last_ball = ball_order[balls_drawn];
    balls_drawn++;
    message_code = 2;
    pending_mark = 0;
    for (i = 0; i < 27; i++)
        if (cards[i] == last_ball)
            pending_mark = 1;
    if (pending_mark)
        message_code = 1;
    for (card = 1; card < 4; card++) {
        for (i = 0; i < 27; i++)
            if (cards[card * 27 + i] == last_ball)
                marked_cells[card * 27 + i] = 1;
        check_prizes(card);
        if (line_counts[card] >= 3)
            cpu_full_pending = 1;
    }
    recount(0);
    draw_scene();
    beep(180, 10, 2);
    if (cpu_full_pending && !pending_mark)
        end_match(0);
    else if (balls_drawn >= 90 && !pending_mark)
        end_match(0);
}

static void mark_action(void)
{
    int i;
    if (game_state != 2)
        return;
    if (!pending_mark) {
        message_code = 9;
        draw_scene();
        sfx_bad();
        return;
    }
    for (i = 0; i < 27; i++)
        if (cards[i] == last_ball)
            marked_cells[i] = 1;
    pending_mark = 0;
    message_code = 3;
    check_prizes(0);
    draw_scene();
    sfx_ok();
    if (line_counts[0] >= 3)
        end_match(1);
    else if (cpu_full_pending)
        end_match(0);
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "BINGO", C_TXT);
#ifdef SG6
    draw_small_centered(10, "ZX81 90 BOLAS");
    for (i = 0; i < 5; i++) {
        rect_el(7 + i * 11, 17, 9, 9, C_CELL);
        rect_el(8 + i * 11, 18, 7, 7, C_BG);
        num_to_str(buf, (i + 1) * 17);
        draw_text_xy(9 + i * 11, 19, buf, C_TXT, 1);
    }
    draw_small_centered(30, "H AJUDA");
    draw_small_centered(37, "M/FOGO COMECA");
    draw_small_centered(43, "B MARCA");
#else
    draw_small_centered(28, "ZX81 - 90 BOLAS");
    for (i = 0; i < 5; i++) {
#ifdef MONO
        rect(9 + i * 23, 44, 19, 19, C_TXT);
#else
        rect(9 + i * 23, 44, 19, 19, C_CELL);
#endif
        rect(11 + i * 23, 46, 15, 15, C_BG);
        num_to_str(buf, (i + 1) * 17);
        draw_text_xy(13 + i * 23, 49, buf, C_TXT, 2);
    }
    draw_small_centered(76, "LINHA 30  2 LINHAS 60");
    draw_small_centered(88, "CARTELA CHEIA 150");
    draw_small_centered(100, "PARTIDA: 10 CREDITOS");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(122, buf);
    draw_small_centered(140, "H AJUDA");
    draw_small_centered(156, "M/ESPACO/FOGO COMECA");
    draw_small_centered(170, "B MARCA O NUMERO");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(10, "M/FOGO SORTEIA");
    draw_small_centered(16, "B/CIMA MARCA");
    draw_small_centered(22, "SEM MARCAR PERDE");
    draw_small_centered(28, "LINHA 30 CHEIA 150");
    draw_small_centered(34, "ENTER PAUSA 0 SAI");
    draw_small_centered(41, "M OU FOGO VOLTA");
#else
    draw_line(2, "CARTELA 3X9 15 NUM", C_TXT);
    draw_line(3, "M SORTEIA A BOLA", C_TXT);
    draw_line(4, "B MARCA NA CARTELA", C_TXT);
    draw_line(5, "SORTEAR SEM MARCAR", C_TXT);
    draw_line(6, "PERDE O NUMERO", C_TXT);
    draw_line(7, "LINHA 30 2LIN 60", C_TXT);
    draw_line(8, "CHEIA 150 E VENCE", C_TXT);
    draw_line(9, "JOY: FOGO SORTEIA", C_TXT);
    draw_line(10, "CIMA MARCA", C_TXT);
    draw_line(11, "ENTER PAUSA 0 SAI", C_TXT);
    draw_line(13, "M OU FOGO VOLTA", C_TXT);
#endif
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
    int prev_fire = 0, prev_up = 0;
    score = 100; hi_score = 0; round_no = 1;
    wins = 0; losses = 0; games = 0;
    balls_drawn = 0; last_ball = 0; pending_mark = 0;
    missed_count = 0; player_marked = 0; full_winner = -1;
    paused = 0; message_code = 0; cpu_full_pending = 0;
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
        int input, fire_held, fire_edge, up_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        up_edge = (input & MOVE_UP) && !prev_up;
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
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if (ev_char == '9') {
                    round_no++;
                    start_match();
                }
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                round_no++;
                start_match();
            }
            if (ev_char == '0') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == '[' && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    rect(34, 76, 60, 16, C_BG);
                    draw_small_centered(82, "PAUSA");
#else
                    rect_el(22, 20, 20, 6, C_BG);
                    draw_small_centered(20, "PAUSA");
#endif
                } else
                    draw_scene();
            } else if (ev_char == '0' && !control_joystick_mode) {
                game_state = 0;
                draw_title();
            } else if (!paused) {
                if (control_joystick_mode) {
                    if (up_edge)
                        mark_action();
                    else if (fire_edge)
                        draw_ball_action();
                } else {
                    if (ev_char == 'B')
                        mark_action();
                    else if (ev_char == 'M' || ev_char == '\\')
                        draw_ball_action();
                }
            }
        }
        prev_fire = fire_held;
        prev_up = (input & MOVE_UP) != 0;
        frame_wait();
    }
    return 0;
}
