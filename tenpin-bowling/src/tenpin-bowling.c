/*
 * TENPIN BOWLING ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do Tenpin do
 * Sinclair ZX81 (Phipps Associates, coletanea The
 * Nowotnik Puzzle and Other Diversions, de David
 * Nowotnik: pista no topo da tela, cartoes de pontos
 * para um ou dois jogadores abaixo, partida em dez
 * frames, forca da entrega indicada pelo jogador --
 * entrega mais forte e menos precisa, mas derruba mais
 * pinos ao acertar -- e pontuacao fiel ao boliche, com
 * strikes e spares) e das regras publicas do tenpin
 * bowling. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado; desenhos,
 * modelo de queda dos pinos e sons sao originais, feitos
 * para o hardware do MC-1000. Adaptacoes declaradas no
 * README (mira posicional + medidor de forca oscilante +
 * efeito durante a rolagem).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 17 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-16: modo de jogo do MC-1000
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
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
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
 * (SG6 ainda 4=preto); MONO 0=preto 1=branco logicos */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_LANE    1
#define C_GUTTER  2
#define C_PIN     3
#define C_PIN_IN  1
#define C_BALL    2
#define C_LINE    0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_LANE    1
#define C_GUTTER  0
#define C_PIN     0
#define C_PIN_IN  1
#define C_BALL    0
#define C_LINE    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_LANE    1
#define C_GUTTER  2
#define C_PIN     3
#define C_PIN_IN  1
#define C_BALL    2
#define C_LINE    0
#define BG_BYTE   0xAA
#endif

/* ---------------- desenho basico ------------------------------- */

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
 * Tenpin bowling, 1 ou 2 jogadores, 10 frames, pontuacao
 * fiel: strike = 10 + proximas 2 bolas, spare = 10 +
 * proxima, decimo frame com bolas de bonus e reposicao
 * de pinos pelas regras (strike repoe, spare repoe p/ a
 * terceira, apos strike+bola comum a terceira vai nos
 * pinos restantes). Entrega em duas etapas como no
 * original: posicao/mira na pista e forca de 1 a 10 --
 * forca maior derruba mais pinos na cadeia de quedas,
 * mas desvia mais a bola (e pode ir p/ a canaleta);
 * durante a rolagem O/P dao um leve efeito (hook).
 * Pinos em triangulo 1-2-3-4; a bola acerta os pinos no
 * seu caminho e cada pino caido pode derrubar os
 * vizinhos, com probabilidade crescente com a forca
 * (cantos 7 e 10 sao mais duros). */
int game_state;   /* 0 titulo 1 ajuda 2 mira 3 forca 4 rola
                     5 pinos caem 6 pausa 7 fim */
int mode;                   /* jogadores: 1 ou 2 */
int cur_player, frame_no, ball_no;
int pins_mask;              /* bit i = pino i de pe */
unsigned char rolls[2][21];
int roll_count[2];
int total_score[2];
int ball_pins[3];           /* pinos das bolas do frame atual */
int last_knocked, games, winner;    /* winner 2 = empate */
int aim_x, strength;
static int strength_dir, phase_timer;
static int ball_x, ball_y, entry_x, hook;
static int prev_aim_x;
static int knocked_mask, fall_list[10], fall_n, fall_i;
static int gutter;
static unsigned int rng_state;
static char msg[24];

static unsigned int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return rng_state >> 8;
}

static const unsigned char pin_x[10] =
    {64, 58, 70, 52, 64, 76, 46, 58, 70, 82};
static const unsigned char pin_y[10] =
    {42, 34, 34, 26, 26, 26, 18, 18, 18, 18};

static int pins_standing(void)
{
    int i, n = 0;
    for (i = 0; i < 10; i++)
        if (pins_mask & (1 << i))
            n++;
    return n;
}

/* total (provisorio durante o jogo, exato no fim) */
static int compute_total(int p)
{
    int idx = 0, total = 0, f, rc = roll_count[p];
    for (f = 0; f < 9; f++) {
        if (idx >= rc)
            return total;
        if (rolls[p][idx] == 10) {
            total += 10;
            if (idx + 1 < rc) total += rolls[p][idx + 1];
            if (idx + 2 < rc) total += rolls[p][idx + 2];
            idx += 1;
        } else if (idx + 1 < rc) {
            total += rolls[p][idx] + rolls[p][idx + 1];
            if (rolls[p][idx] + rolls[p][idx + 1] == 10
                && idx + 2 < rc)
                total += rolls[p][idx + 2];
            idx += 2;
        } else {
            total += rolls[p][idx];
            return total;
        }
    }
    while (idx < rc)
        total += rolls[p][idx++];
    return total;
}

/* acumulado ate o frame f, ou -1 se o bonus ainda nao saiu */
static int cumulative_after(int p, int f_target)
{
    int idx = 0, total = 0, f, rc = roll_count[p];
    for (f = 0; f < 9; f++) {
        if (idx >= rc)
            return -1;
        if (rolls[p][idx] == 10) {
            if (idx + 2 >= rc)
                return -1;
            total += 10 + rolls[p][idx + 1] + rolls[p][idx + 2];
            idx += 1;
        } else if (idx + 1 < rc) {
            if (rolls[p][idx] + rolls[p][idx + 1] == 10) {
                if (idx + 2 >= rc)
                    return -1;
                total += 10 + rolls[p][idx + 2];
            } else
                total += rolls[p][idx] + rolls[p][idx + 1];
            idx += 2;
        } else
            return -1;
        if (f == f_target)
            return total;
    }
    /* decimo: so com o frame fechado */
    if (f_target == 9) {
        int rest = rc - idx;
        if (rest >= 3)
            return total + rolls[p][idx] + rolls[p][idx + 1]
                   + rolls[p][idx + 2];
        if (rest == 2 && rolls[p][idx] < 10
            && rolls[p][idx] + rolls[p][idx + 1] < 10)
            return total + rolls[p][idx] + rolls[p][idx + 1];
        return -1;
    }
    return -1;
}

static void refresh_scores(void)
{
    total_score[0] = compute_total(0);
    total_score[1] = compute_total(1);
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(total_score[0] & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(frame_no + 1);
}

/* ---------------- desenho -------------------------------------- */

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

#ifndef SG6
static void txt_at(int x, int y, const char *s, unsigned char c)
{
    draw_text_xy(x, y, s, c, 1);
}
#else
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},          /* A-Z */
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},          /* 0-4 */
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}           /* 5-9 */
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

static void draw_pin(int i, int standing)
{
    int x = pin_x[i], y = pin_y[i];
    if (!standing) {
#ifndef SG6
        rect(x - 3, y + 3, 7, 2, C_LINE);
#endif
        return;
    }
#ifdef SG6
    rect(x - 3, y - 4, 7, 9, C_PIN);        /* bloco unico */
#else
    rect(x - 1, y - 5, 3, 3, C_PIN);        /* cabeca */
    rect(x - 2, y - 2, 5, 2, C_PIN_IN);     /* faixa */
    rect(x - 3, y, 7, 5, C_PIN);            /* corpo */
    rect(x - 1, y + 1, 2, 3, C_PIN_IN);
#endif
}

static void draw_ball_at(int x, int y)
{
    rect(x - 3, y - 4, 7, 1, C_BALL);
    rect(x - 4, y - 3, 9, 7, C_BALL);
    rect(x - 3, y + 4, 7, 1, C_BALL);
    rect(x - 1, y - 2, 2, 2, C_PIN_IN);     /* furos/brilho */
    rect(x + 2, y + 1, 1, 1, C_PIN_IN);
}

static void draw_lane(void)
{
    int i;
    rect(30, 12, 68, 128, C_GUTTER);        /* canaletas */
    rect(38, 12, 52, 128, C_LANE);          /* pista */
#ifndef SG6
    rect(38, 12, 1, 128, C_LINE);
    rect(89, 12, 1, 128, C_LINE);
    rect(38, 54, 52, 1, C_LINE);            /* linha dos pinos */
    rect(38, 128, 52, 1, C_LINE);           /* linha de falta */
    for (i = 0; i < 5; i++)                 /* setas da pista */
        rect(46 + i * 9, 96 - (i == 2 ? 8 : i == 1 || i == 3
             ? 4 : 0), 2, 6, C_LINE);
#endif
    for (i = 0; i < 10; i++)
        draw_pin(i, (pins_mask & (1 << i)) != 0);
}

static void draw_header(void)
{
    char buf[40], num[10];
    rect(0, 0, 128, 11, C_BG);
#ifdef SG6
    scopy(buf, "J");
    num_to_str(num, cur_player + 1); scat(buf, num);
    scat(buf, " F");
    num_to_str(num, frame_no + 1); scat(buf, num);
    scat(buf, " B");
    num_to_str(num, ball_no + 1); scat(buf, num);
    scat(buf, " ");
    num_to_str(num, total_score[cur_player]); scat(buf, num);
    mini_text((64 - slen(buf) * 4) / 2, 0, buf, C_TXT);
    return;
#endif
    scopy(buf, "JOG");
    num_to_str(num, cur_player + 1); scat(buf, num);
    scat(buf, " FRAME ");
    num_to_str(num, frame_no + 1); scat(buf, num);
    scat(buf, " BOLA ");
    num_to_str(num, ball_no + 1); scat(buf, num);
#ifndef SG6
    txt_at(2, 2, buf, C_TXT);
    if (mode == 2) {
        num_to_str(buf, total_score[0]);
        scat(buf, " X ");
        num_to_str(num, total_score[1]); scat(buf, num);
        txt_at(128 - slen(buf) * 4 - 2, 2, buf, C_TXT);
    } else {
        scopy(buf, "TOTAL ");
        num_to_str(num, total_score[0]); scat(buf, num);
        txt_at(80, 2, buf, C_TXT);
    }
#endif
}

static void draw_meter(void)
{
    int i;
    char buf[16], num[10];
#ifdef SG6
    rect_el(12, 35, 40, 5, 4);
    scopy(buf, "FORCA ");
    num_to_str(num, strength); scat(buf, num);
    mini_text((64 - slen(buf) * 4) / 2, 36, buf, C_TXT);
#else
    rect(0, 140, 128, 8, C_BG);
    txt_at(2, 141, "FORCA", C_TXT);
    for (i = 0; i < 10; i++)
        rect(28 + i * 7, 141, 6, 5,
             i < strength ? C_PIN : C_LINE);
    num_to_str(buf, strength);
    txt_at(102, 141, buf, C_TXT);
#endif
    (void)i;
}

static char mark_char(int v)
{
    if (v == 0) return '-';
    if (v == 10) return 'X';
    return (char)('0' + v);
}

/* marcas de um frame ("X", "7/", "9-", decimo ate 3) */
static void frame_marks(int p, int f, char *dst)
{
    int idx = 0, i, rc = roll_count[p];
    dst[0] = 0;
    for (i = 0; i < f && i < 9; i++) {
        if (idx >= rc)
            return;
        idx += rolls[p][idx] == 10 ? 1 : 2;
    }
    if (idx >= rc)
        return;
    if (f < 9) {
        if (rolls[p][idx] == 10) {
            scopy(dst, " X");
            return;
        }
        dst[0] = mark_char(rolls[p][idx]);
        dst[1] = ' ';
        dst[2] = 0;
        if (idx + 1 < rc)
            dst[1] = rolls[p][idx] + rolls[p][idx + 1] == 10
                     ? '/' : mark_char(rolls[p][idx + 1]);
        return;
    }
    /* decimo */
    dst[0] = mark_char(rolls[p][idx]);
    dst[1] = 0;
    if (idx + 1 < rc) {
        int a = rolls[p][idx], b = rolls[p][idx + 1];
        dst[1] = (a < 10 && a + b == 10) ? '/' : mark_char(b);
        dst[2] = 0;
    }
    if (idx + 2 < rc) {
        int a = rolls[p][idx], b = rolls[p][idx + 1];
        int c = rolls[p][idx + 2];
        dst[2] = (a == 10 && b < 10 && b + c == 10)
                 ? '/' : mark_char(c);
        dst[3] = 0;
    }
}

static void draw_scorecard(void)
{
    int p, f;
    char buf[16], num[10];
#ifdef SG6
    /* cartao em duas linhas de mini-fonte: marcas dos
     * frames 1-5 e 6-10 + total de cada jogador */
    rect_el(0, 40, 64, 8, 4);
    for (p = 0; p < mode; p++) {
        int y = 40 + p * 4;
        scopy(buf, "J");
        num_to_str(num, p + 1); scat(buf, num);
        mini_text(0, y, buf, C_TXT);
        for (f = 0; f < 10; f++) {
            char mk[8];
            frame_marks(p, f, mk);
            /* so a marca principal por frame no SG6 */
            buf[0] = mk[0] == ' ' ? mk[1] : mk[0];
            if (buf[0] == 0) buf[0] = '-';
            buf[1] = 0;
            if (buf[0] != '-')
                mini_text(10 + f * 4, y, buf, C_TXT);
        }
        num_to_str(buf, total_score[p]);
        mini_text(52, y, buf, C_TXT);
    }
#else
    for (p = 0; p < mode; p++) {
        int y = mode == 1 ? 150 : 148 + p * 22;
        int h = mode == 1 ? 38 : 20;
        rect(0, y, 128, h, C_BG);
        for (f = 0; f < 10; f++) {
            int x = 4 + f * 12;
            char mk[8];
            int cum;
            rect(x, y, 12, h, C_LANE);
            rect(x, y, 12, 1, C_LINE);
            rect(x, y + h - 1, 12, 1, C_LINE);
            rect(x, y, 1, h, C_LINE);
            if (f == 9)
                rect(x + 11, y, 1, h, C_LINE);
            if (p == cur_player && f == frame_no
                && game_state != 7)
                rect(x, y, 12, 2, C_PIN);
            frame_marks(p, f, mk);
            txt_at(f == 9 ? x : x + 2, y + 3, mk, C_LINE);
            cum = cumulative_after(p, f);
            if (cum >= 0) {
                num_to_str(buf, cum);
                txt_at(x + (12 - slen(buf) * 4) / 2,
                       y + h - 9, buf, C_LINE);
            }
        }
    }
#endif
}

static void draw_scene(void)
{
    clear_screen();
    refresh_scores();
    draw_header();
    draw_lane();
    if (game_state == 2) {
#ifndef SG6
        int y;
        for (y = 116; y > 58; y -= 8)       /* guia de mira */
            rect(aim_x, y, 1, 4, C_LINE);
#endif
        draw_ball_at(aim_x, 122);
    } else if (game_state == 3) {
        draw_ball_at(aim_x, 122);
    } else if (game_state == 4 || game_state == 5) {
        draw_ball_at(ball_x, ball_y);
    }
    draw_meter();
    draw_scorecard();
    if (msg[0]) {
#ifdef SG6
        if (game_state != 3) {
            rect_el(0, 35, 64, 5, 4);
            mini_text((64 - slen(msg) * 4) / 2, 36, msg, C_TXT);
        }
#else
        rect(0, 130, 128, 9, C_BG);
        draw_small_centered(131, msg);
#endif
    }
}

/* redesenho leve da mira: so pista, guia, bola e mensagem
 * (a cena inteira com o cartao engolia teclas) */
static void draw_aim(void)
{
    int y;
#ifdef SG6
    /* so a faixa da guia/bola anterior (pista inteira em
     * blocos era lenta demais e engolia teclas) */
    rect(prev_aim_x - 5, 54, 11, 86, C_LANE);
    (void)y;
    draw_ball_at(aim_x, 122);
#else
    draw_lane();
    for (y = 116; y > 58; y -= 8)
        rect(aim_x, y, 1, 4, C_LINE);
    draw_ball_at(aim_x, 122);
    rect(0, 130, 128, 9, C_BG);
    draw_small_centered(131, msg);
#endif
    prev_aim_x = aim_x;
}

static void set_msg(const char *s)
{
    scopy(msg, s);
}

static void draw_title(void)
{
    int i;
    char buf[32], num[10];
    clear_screen();
    msg[0] = 0;
    draw_line(0, "TENPIN", C_TXT);
    draw_line(1, "BOWLING", C_TXT);
    draw_line(2, "TENPIN ZX81", C_TXT);
    /* triangulo de pinos de enfeite */
    pins_mask = 0x3FF;
#ifdef SG6
    rect_el(14, 18, 36, 16, C_LANE);
#else
    rect(34, 66, 60, 52, C_LANE);
#endif
    for (i = 0; i < 10; i++) {
        int x = pin_x[i], y = pin_y[i] + 52;
#ifdef SG6
        rect(x - 3, y - 4, 7, 9, C_PIN);
#else
        rect(x - 1, y - 5, 3, 3, C_PIN);
        rect(x - 2, y - 2, 5, 2, C_PIN_IN);
        rect(x - 3, y, 7, 5, C_PIN);
#endif
    }
    draw_ball_at(64, 112);
    scopy(buf, "JOGADORES ");
    num_to_str(num, mode); scat(buf, num);
#ifdef SG6
    draw_small_centered(36, buf);
    draw_small_centered(42, "1/2 H M COMECA");
#else
    draw_small_centered(128, buf);
    draw_small_centered(140, "1/2 JOGADORES H AJUDA");
    draw_small_centered(152, "10 FRAMES STRIKE SPARE");
    draw_small_centered(176, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_small_centered(12, "O/P MIRA M TRAVA");
    draw_small_centered(18, "FORCA 1 A 10");
    draw_small_centered(24, "FORTE DESVIA MAIS");
    draw_small_centered(30, "O/P EFEITO NA BOLA");
    draw_small_centered(36, "STRIKE SPARE BONUS");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "O/P MIRA", C_TXT);
    draw_line(3, "M TRAVA A MIRA", C_TXT);
    draw_line(4, "FORCA 1 A 10", C_TXT);
    draw_line(5, "FORTE DESVIA", C_TXT);
    draw_line(6, "MAS DERRUBA MAIS", C_TXT);
    draw_line(7, "O/P EFEITO", C_TXT);
    draw_line(8, "NA ROLAGEM", C_TXT);
    draw_line(9, "CANALETA = 0", C_TXT);
    draw_line(10, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (mode == 1)
        scopy(buf, "TOTAL FINAL");
    else if (winner == 2)
        scopy(buf, "EMPATE!");
    else {
        scopy(buf, "VENCE JOG");
        num_to_str(num, winner + 1); scat(buf, num);
        scat(buf, "!");
    }
    draw_line(2, buf, C_TXT);
    scopy(buf, "JOG1 ");
    num_to_str(num, total_score[0]); scat(buf, num);
    draw_line(4, buf, C_TXT);
    if (mode == 2) {
        scopy(buf, "JOG2 ");
        num_to_str(num, total_score[1]); scat(buf, num);
        draw_line(5, buf, C_TXT);
    }
    if (total_score[0] == 300 || total_score[1] == 300)
        draw_line(6, "JOGO PERFEITO!", C_TXT);
    draw_line(8, "M OU FOGO VOLTA", C_TXT);
}

/* ---------------- fluxo da partida ------------------------------ */

static void reset_rack(void)
{
    pins_mask = 0x3FF;
}

static void start_aim(void)
{
    aim_x = 64;
    prev_aim_x = 64;
    strength = 1;
    strength_dir = 1;
    game_state = 2;
    set_msg("O/P MIRA M TRAVA");
    draw_scene();
}

static void setup_game(void)
{
    int p, i;
    for (p = 0; p < 2; p++) {
        roll_count[p] = 0;
        total_score[p] = 0;
        for (i = 0; i < 21; i++)
            rolls[p][i] = 0;
    }
    cur_player = 0;
    frame_no = 0;
    ball_no = 0;
    ball_pins[0] = ball_pins[1] = ball_pins[2] = 0;
    last_knocked = 0;
    winner = -1;
    reset_rack();
    rng_state ^= (unsigned int)(ticks * 40503U + 0xBEEFU);
    if (rng_state == 0)
        rng_state = 0xBEEFU;
    refresh_scores();
    start_aim();
    sfx_enc();
}

static void finish_game(void)
{
    refresh_scores();
    if (mode == 1)
        winner = 0;
    else if (total_score[0] > total_score[1])
        winner = 0;
    else if (total_score[1] > total_score[0])
        winner = 1;
    else
        winner = 2;
    games++;
    game_state = 7;
    msg[0] = 0;
    draw_end();
    sfx_fanfare();
}

/* proximo frame/jogador; devolve 0 se a partida acabou */
static int advance_frame(void)
{
    ball_no = 0;
    ball_pins[0] = ball_pins[1] = ball_pins[2] = 0;
    reset_rack();
    if (mode == 2 && cur_player == 0) {
        cur_player = 1;
        return 1;
    }
    cur_player = 0;
    frame_no++;
    return frame_no < 10;
}

/* registra a bola e decide o proximo passo */
static void record_roll(void)
{
    int knocked = last_knocked;
    rolls[cur_player][roll_count[cur_player]++] =
        (unsigned char)knocked;
    ball_pins[ball_no] = knocked;
    refresh_scores();
    if (frame_no < 9) {
        if (ball_no == 0 && knocked < 10) {
            ball_no = 1;
            start_aim();
            return;
        }
        if (!advance_frame()) {
            finish_game();
            return;
        }
        start_aim();
        return;
    }
    /* decimo frame */
    if (ball_no == 0) {
        ball_no = 1;
        if (knocked == 10)
            reset_rack();
        start_aim();
        return;
    }
    if (ball_no == 1) {
        if (ball_pins[0] == 10 || ball_pins[0] + ball_pins[1] == 10) {
            ball_no = 2;
            if (ball_pins[0] == 10 && ball_pins[1] == 10)
                reset_rack();
            else if (ball_pins[0] < 10)
                reset_rack();           /* spare: pinos novos */
            /* strike + comum: terceira nos restantes */
            start_aim();
            return;
        }
        if (!advance_frame()) {
            finish_game();
            return;
        }
        start_aim();
        return;
    }
    if (!advance_frame()) {
        finish_game();
        return;
    }
    start_aim();
}

/* modelo de queda: bola acerta os pinos no caminho e cada
 * pino caido tenta derrubar os vizinhos */
static void compute_knock(void)
{
    int i, j, queue[10], qh = 0, qt = 0;
    knocked_mask = 0;
    gutter = 0;
    if (entry_x < 40 || entry_x > 88) {
        gutter = 1;
        last_knocked = 0;
        fall_n = 0;
        return;
    }
    for (i = 0; i < 10; i++) {
        int dx;
        if (!(pins_mask & (1 << i)))
            continue;
        dx = pin_x[i] - entry_x;
        if (dx < 0) dx = -dx;
        if (dx <= 4
            || (dx <= 6 && (int)(rng_next() % 100)
                < 30 + strength * 6)) {
            knocked_mask |= 1 << i;
            queue[qt++] = i;
        }
    }
    while (qh < qt) {
        i = queue[qh++];
        for (j = 0; j < 10; j++) {
            int dx, dy, p;
            if (!(pins_mask & (1 << j)))
                continue;
            if (knocked_mask & (1 << j))
                continue;
            dx = pin_x[j] - pin_x[i];
            if (dx < 0) dx = -dx;
            dy = pin_y[j] - pin_y[i];
            if (dy < 0) dy = -dy;
            if (dx > 12 || dy > 8)
                continue;
            p = 28 + strength * 7;
            if (j == 6 || j == 9)
                p -= 22;                /* cantos duros */
            if (p > 95) p = 95;
            if ((int)(rng_next() % 100) < p) {
                knocked_mask |= 1 << j;
                queue[qt++] = j;
            }
        }
    }
    fall_n = 0;
    for (i = 0; i < 10; i++)
        if (knocked_mask & (1 << i))
            fall_list[fall_n++] = i;
    last_knocked = fall_n;
}

static void release_ball(void)
{
    int range = strength - 1;           /* forte desvia mais */
    int drift = 0;
    if (range > 0)
        drift = (int)(rng_next() % (unsigned int)(2 * range + 1))
                - range;
    entry_x = aim_x + drift;
    hook = 0;
    ball_x = aim_x;
    ball_y = 122;
    game_state = 4;
    set_msg("");
    draw_scene();
}

static void ball_arrived(void)
{
    entry_x = ball_x;
    compute_knock();
    pins_mask &= ~knocked_mask;
    fall_i = 0;
    phase_timer = 0;
    game_state = 5;
    if (gutter)
        set_msg("CANALETA!");
    else if (last_knocked == 10)
        set_msg("STRIKE!");
    else if (ball_no == 1 && frame_no < 9
             && ball_pins[0] + last_knocked == 10)
        set_msg("SPARE!");
    else if (frame_no == 9 && ball_no == 1
             && ball_pins[0] < 10
             && ball_pins[0] + last_knocked == 10)
        set_msg("SPARE!");
    else {
        char num[10];
        scopy(msg, "");
        num_to_str(num, last_knocked);
        scat(msg, num);
        scat(msg, last_knocked == 1 ? " PINO" : " PINOS");
    }
    draw_scene();
    if (last_knocked > 0) {
        ay_noise(8, 10);
        beep(180, 8, 3);
        ay_noise(16, 0);
    } else
        sfx_bad();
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
    mode = 1;
    cur_player = 0;
    frame_no = 0;
    ball_no = 0;
    pins_mask = 0x3FF;
    roll_count[0] = roll_count[1] = 0;
    total_score[0] = total_score[1] = 0;
    ball_pins[0] = ball_pins[1] = ball_pins[2] = 0;
    last_knocked = 0;
    games = 0;
    winner = -1;
    aim_x = 64;
    strength = 1;
    strength_dir = 1;
    phase_timer = 0;
    msg[0] = 0;
    rng_state = 0xBEEFU;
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
        int input, prev_joy;
        static int prev_input;
        poll_input();
        input = read_input();
        prev_joy = prev_input;
        prev_input = input;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == '1' || ev_char == '2') {
                mode = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 7) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {           /* mira */
            int moved = 0;
            if (control_joystick_mode) {
                if (input & MOVE_LEFT) {
                    aim_x -= 1;
                    moved = 1;
                } else if (input & MOVE_RIGHT) {
                    aim_x += 1;
                    moved = 1;
                }
                if (aim_x < 34) aim_x = 34;
                if (aim_x > 94) aim_x = 94;
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE)) {
                    game_state = 3;
                    strength = 1;
                    strength_dir = 1;
                    phase_timer = 0;
                    set_msg("M SOLTA A BOLA");
                    draw_meter();
                } else if (moved)
                    draw_aim();
            } else if (ev_char == 'O') {
                aim_x -= 2;
                if (aim_x < 34) aim_x = 34;
                draw_aim();
            } else if (ev_char == 'P') {
                aim_x += 2;
                if (aim_x > 94) aim_x = 94;
                draw_aim();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                game_state = 3;
                strength = 1;
                strength_dir = 1;
                phase_timer = 0;
                set_msg("M SOLTA A BOLA");
                draw_meter();
            } else if (ev_char == 'T') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 3) {           /* forca */
            phase_timer++;
            if (phase_timer >= 4) {
                phase_timer = 0;
                strength += strength_dir;
                if (strength >= 10) {
                    strength = 10;
                    strength_dir = -1;
                } else if (strength <= 1) {
                    strength = 1;
                    strength_dir = 1;
                }
                draw_meter();
            }
            if (control_joystick_mode) {
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    release_ball();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[')
                release_ball();
            else if (ev_char == 'T') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4) {           /* rolagem */
            int target_x, step;
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && hook > -6)
                    hook--;
                else if ((input & MOVE_RIGHT) && hook < 6)
                    hook++;
            } else if (ev_char == 'O' && hook > -6)
                hook--;
            else if (ev_char == 'P' && hook < 6)
                hook++;
            rect(ball_x - 5, ball_y - 5, 11, 11, C_LANE);
            ball_y -= 4;
            target_x = entry_x + hook;
            step = target_x - ball_x;
            if (step > 2) step = 2;
            if (step < -2) step = -2;
            ball_x += step;
            if (ball_x < 34) ball_x = 34;
            if (ball_x > 94) ball_x = 94;
            if (ball_y <= 46) {
                ball_y = 46;
                ball_arrived();
            } else
                draw_ball_at(ball_x, ball_y);
        } else if (game_state == 5) {           /* pinos caem */
            phase_timer++;
            if (phase_timer >= 16) {
                phase_timer = 0;
                game_state = 6;
                phase_timer = 0;
            }
        } else if (game_state == 6) {           /* pausa */
            phase_timer++;
            if (phase_timer >= 14)
                record_roll();
        }
        frame_wait();
    }
    return 0;
}
