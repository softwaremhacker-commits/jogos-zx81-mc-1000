/*
 * BYTE-MAN ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * SUBSTITUTO DECLARADO: Mr. Do! nao teve edicao ZX81
 * (arcade Universal 1982; no Sinclair, so o homebrew
 * Mr Do! de ZX Spectrum 48K/128K, 2019, e clones como
 * Magic Meanies). No lugar dele, classico ZX81 confirmado
 * em descricao publica e ainda nao convertido no conjunto:
 * Byte-Man (Mindseye, ZX81 16K, codigo de maquina; citado
 * na Sinclair Programs de dezembro de 1983 entre os jogos
 * "previously available from Mindseye" e em catalogo
 * publico como Byte Man/Space Fighter/Bomber e Byteman,
 * Mindseye ZX81 16K), o come-pontos de labirinto da casa.
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das regras publicas do genero: comer
 * todos os pontos do labirinto fugindo dos fantasmas,
 * energizadores nos cantos que os deixam assustados e
 * comiveis em cadeia, fruta bonus e tunel lateral.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou som
 * do original foi copiado; labirinto, desenhos e sons sao
 * originais, feitos para o MC-1000. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 27 do conjunto ZX 81 - MC 1000. Motor no padrao
 * da sequencia 26 (space-panic): modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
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
#define C_WALL    2
#define C_PLAYER  1
#define C_GHOST   3
#define C_DOT     1
#define C_FRUIT   3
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
#define C_FRUIT   3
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
 * Labirinto de 16x20 casas com tunel lateral: comer todos
 * os 166 pontos (162 comuns de 10 e 4 energizadores de 50
 * nos cantos) para limpar o nivel, fugindo de 4 fantasmas
 * com personalidades (persegue, embosca a frente, flanqueia
 * e timido). Energizador deixa os fantasmas assustados por
 * ~7 s (menos nos niveis altos): come-los vale 200, 400,
 * 800 e 1600 em cadeia; o comido volta ao centro e renasce.
 * Fruta bonus aparece no meio apos 70 pontos comidos, por
 * ~9 s, valendo 100 x nivel. 3 vidas, vida extra a 10000.
 * Encostar em fantasma normal mata e relanca o nivel com
 * os pontos restantes. */
#define COLS 16
#define ROWS 20
#define MAX_G 4
#define MAZE_Y 16

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 nivel */
int level, lives, score, hi_score;
int px, py, pdir, pwant;
int dots_left, dots_eaten, ghosts_eaten, deaths, completed;
int paused, fright_timer, fright_chain, fruit_active;
int fruit_timer, fruit_taken, grace_timer, games;
int state_timer, frame_no, next_bonus_life;
unsigned char gx[MAX_G], gy[MAX_G], gdir[MAX_G];
unsigned char gstate[MAX_G];   /* 0 normal 1 assustado 2 renascendo */
int gtimer[MAX_G];
unsigned char cell[COLS * ROWS]; /* 0 vazio 1 parede 2 ponto 3 energ. */
static int hud_dirty, sound_timer;
static unsigned int rng_state;

static const char *maze[ROWS] = {
    "################",
    "#o..#......#..o#",
    "#.##.#.##.#.##.#",
    "#..............#",
    "##.#.##..##.#.##",
    "##.#.#....#.#.##",
    "#....#.##.#....#",
    "#.##...##...##.#",
    "#.#.##....##.#.#",
    "....###..###....",
    "#.#.##....##.#.#",
    "#.##...##...##.#",
    "#....#.##.#....#",
    "##.#.#....#.#.##",
    "##.#.##..##.#.##",
    "#..............#",
    "#.##.#.##.#.##.#",
    "#o..#......#..o#",
    "#....##..##....#",
    "################"
};
/* direcoes: 0 dir 1 esq 2 baixo 3 cima */
static const signed char dir_x[4] = {1, -1, 0, 0};
static const signed char dir_y[4] = {0, 0, 1, -1};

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

static int is_wall(int col, int row)
{
    if (row < 0 || row >= ROWS)
        return 1;
    if (col < 0 || col >= COLS)
        return row != 9;               /* so o tunel sai */
    return cell[row * COLS + col] == 1;
}

static unsigned char ghost_color(int i)
{
#ifdef MONO
    (void)i;
    return C_GHOST;
#else
    if (gstate[i] == 1)
        return (fright_timer < 60 && (frame_no & 4)) ? 1 : 0;
    if (i == 0) return 3;              /* vermelho */
    if (i == 1) return 0;              /* verde */
    if (i == 2) return 1;              /* amarelo */
    return 3;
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
    scopy(buf, "N");
    num_to_str(num, level); scat(buf, num);
    mini_text(36, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(52, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "NIV ");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(64, 2, buf, C_TXT, 1);
    scopy(buf, "VD ");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(104, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_cell(int col, int row)
{
    int x = col * 8, y = MAZE_Y + row * 8;
    unsigned char c = cell[row * COLS + col];
    if (c == 1) {
        rect(x, y, 8, 8, C_WALL);
        rect(x + 1, y + 1, 6, 6, C_BG);
    } else if (c == 2) {
        rect(x + 3, y + 3, 2, 2, C_DOT);
    } else if (c == 3) {
        if ((frame_no & 8) == 0)
            rect(x + 2, y + 2, 4, 4, C_DOT);
    }
}

static void draw_fruit(void)
{
    int x = 6 * 8 + 4, y = MAZE_Y + 12 * 8 + 4;
    rect(x - 1, y - 4, 2, 3, C_PLAYER);        /* cabinho */
    rect(x - 3, y - 1, 7, 5, C_FRUIT);         /* fruta */
    rect(x - 2, y, 2, 2, C_BG);
}

static void draw_player_at(int x, int y)
{
    int open = (frame_no >> 1) & 1;
    rect(x - 3, y - 3, 7, 7, C_PLAYER);
    rect(x - 3, y - 3, 2, 2, C_BG);
    rect(x + 2, y - 3, 2, 2, C_BG);
    rect(x - 3, y + 2, 2, 2, C_BG);
    rect(x + 2, y + 2, 2, 2, C_BG);
    if (open) {                                /* boca */
        if (pdir == 0) rect(x + 1, y - 1, 3, 3, C_BG);
        else if (pdir == 1) rect(x - 3, y - 1, 3, 3, C_BG);
        else if (pdir == 2) rect(x - 1, y + 1, 3, 3, C_BG);
        else rect(x - 1, y - 3, 3, 3, C_BG);
    }
}

static void draw_ghost_at(int i)
{
    int x = gx[i], y = gy[i];
    unsigned char c = ghost_color(i);
    if (gstate[i] == 2) {                      /* so os olhos */
        rect(x - 3, y - 2, 2, 3, C_TXT);
        rect(x + 1, y - 2, 2, 3, C_TXT);
        return;
    }
    rect(x - 3, y - 3, 7, 7, c);
    rect(x - 3, y - 3, 2, 2, C_BG);
    rect(x + 2, y - 3, 2, 2, C_BG);
    if ((frame_no >> 2) & 1) {                 /* saia ondulada */
        rect(x - 3, y + 3, 2, 1, C_BG);
        rect(x + 2, y + 3, 2, 1, C_BG);
    } else {
        rect(x - 1, y + 3, 3, 1, C_BG);
    }
    if (gstate[i] == 1) {
        rect(x - 2, y - 1, 2, 2, C_TXT);
        rect(x + 1, y - 1, 2, 2, C_TXT);
        rect(x - 2, y + 2, 5, 1, C_TXT);
    } else {
        rect(x - 3, y - 2, 3, 3, C_TXT);
        rect(x + 1, y - 2, 3, 3, C_TXT);
        rect(x - 2 + dir_x[gdir[i]], y - 1 + dir_y[gdir[i]],
             2, 2, C_BG);
        rect(x + 2 + dir_x[gdir[i]], y - 1 + dir_y[gdir[i]],
             2, 2, C_BG);
    }
}

static void draw_entities(void)
{
    int i;
    if (fruit_active)
        draw_fruit();
    for (i = 0; i < MAX_G; i++)
        draw_ghost_at(i);
    draw_player_at(px, py);
}

/* apaga area e repoe casas + entidades proximas (incremental) */
static void erase_area(int x, int y, int w, int h)
{
    int col, row, i;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (w <= 0 || h <= 0)
        return;
    rect(x, y, w, h, C_BG);
    for (row = (y - MAZE_Y) / 8 - 1; row <= (y + h - MAZE_Y) / 8 + 1;
         row++)
        for (col = x / 8 - 1; col <= (x + w) / 8 + 1; col++)
            if (col >= 0 && col < COLS && row >= 0 && row < ROWS
                && col * 8 + 8 > x && col * 8 < x + w
                && MAZE_Y + row * 8 + 8 > y
                && MAZE_Y + row * 8 < y + h)
                draw_cell(col, row);
    if (fruit_active && 52 - x > -12 && 52 - x < w + 12
        && MAZE_Y + 100 - y > -12 && MAZE_Y + 100 - y < h + 12)
        draw_fruit();
    for (i = 0; i < MAX_G; i++)
        if (gx[i] - x > -12 && gx[i] - x < w + 12
            && gy[i] - y > -12 && gy[i] - y < h + 12)
            draw_ghost_at(i);
    if (px - x > -12 && px - x < w + 12
        && py - y > -12 && py - y < h + 12)
        draw_player_at(px, py);
}

static void draw_scene(void)
{
    int col, row;
    clear_screen();
    for (row = 0; row < ROWS; row++)
        for (col = 0; col < COLS; col++)
            draw_cell(col, row);
    draw_hud();
    draw_entities();
}

static void place_actors(void)
{
    px = 60;
    py = MAZE_Y + 15 * 8 + 4;
    pdir = 1;
    pwant = 1;
    gx[0] = 60; gy[0] = MAZE_Y + 8 * 8 + 4; gdir[0] = 1;
    gx[1] = 68; gy[1] = MAZE_Y + 9 * 8 + 4; gdir[1] = 0;
    gx[2] = 60; gy[2] = MAZE_Y + 9 * 8 + 4; gdir[2] = 1;
    gx[3] = 68; gy[3] = MAZE_Y + 8 * 8 + 4; gdir[3] = 0;
    fright_timer = 0;
    fright_chain = 0;
    grace_timer = 30;
}

static void load_level(int fresh)
{
    int col, row, i;
    if (fresh) {
        dots_left = 0;
        dots_eaten = 0;
        fruit_active = 0;
        fruit_timer = 0;
        for (row = 0; row < ROWS; row++)
            for (col = 0; col < COLS; col++) {
                char ch = maze[row][col];
                unsigned char c = 0;
                if (ch == '#') c = 1;
                else if (ch == '.') c = 2;
                else if (ch == 'o') c = 3;
                cell[row * COLS + col] = c;
                if (c >= 2)
                    dots_left++;
            }
    }
    for (i = 0; i < MAX_G; i++) {
        gstate[i] = 0;
        gtimer[i] = 0;
    }
    place_actors();
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    ghosts_eaten = 0;
    deaths = 0;
    completed = 0;
    fruit_taken = 0;
    next_bonus_life = 10000;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_level(1);
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int col, row, i;
    clear_screen();
#ifdef SG6
    draw_small_centered(0, "BYTE-MAN");
#else
    draw_line(0, "BYTE-MAN", C_TXT);
#endif
    for (row = 0; row < ROWS; row++)
        for (col = 0; col < COLS; col++) {
            char ch = maze[row][col];
            cell[row * COLS + col] =
                ch == '#' ? 1 : ch == '.' ? 2 : ch == 'o' ? 3 : 0;
        }
    for (row = 3; row < ROWS; row++)
        for (col = 0; col < COLS; col++)
            draw_cell(col, row);
    place_actors();
    for (i = 0; i < MAX_G; i++)
        gstate[i] = 0;
    fruit_active = 1;
    draw_entities();
    fruit_active = 0;
#ifdef SG6
    draw_small_centered(45, "H AJUDA M/FOGO");
#else
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(179, buf);
    draw_small_centered(186, "H AJUDA M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P MOVE");
    draw_small_centered(18, "I Q SOBE/DESCE");
    draw_small_centered(24, "COMA OS PONTOS");
    draw_small_centered(30, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "O P OU 5 8: ESQ/DIR");
    draw_small_centered(54, "I Q OU 7 6: SOBE/DESCE");
    draw_small_centered(68, "COMA TODOS OS PONTOS");
    draw_small_centered(82, "ENERGIZADOR ASSUSTA");
    draw_small_centered(96, "FANTASMA: 200 A 1600");
    draw_small_centered(110, "FRUTA BONUS NO MEIO");
    draw_small_centered(124, "TUNEL LATERAL ESCAPA");
    draw_small_centered(138, "ENTER/M/FOGO PAUSA");
    draw_small_centered(152, "T ABANDONA");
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
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " FANT ");
    num_to_str(num, ghosts_eaten); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_level_msg(void)
{
    clear_screen();
    draw_line(1, "NIVEL LIMPO!", C_TXT);
    draw_num_line(3, "NIVEL ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void level_cleared(void)
{
    completed++;
    level++;
    game_state = 4;
    state_timer = 50;
    draw_level_msg();
    sfx_fanfare();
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
    load_level(0);                 /* pontos restantes ficam */
}

static int at_center(int x, int y)
{
    return ((x - 4) & 7) == 0 && ((y - MAZE_Y - 4) & 7) == 0;
}

static int can_go(int x, int y, int dir)
{
    int col = x / 8, row = (y - MAZE_Y) / 8;
    return !is_wall(col + dir_x[dir], row + dir_y[dir]);
}

static void eat_at_player(void)
{
    int col = px / 8, row = (py - MAZE_Y) / 8;
    unsigned char c;
    int i, dur;
    if (col < 0 || col >= COLS || row < 0 || row >= ROWS)
        return;
    if (!at_center(px, py))
        return;
    c = cell[row * COLS + col];
    if (c < 2)
        return;
    cell[row * COLS + col] = 0;
    dots_left--;
    dots_eaten++;
    if (c == 3) {
        add_score(50);
        dur = 210 - level * 20;
        if (dur < 60) dur = 60;
        fright_timer = dur;
        fright_chain = 0;
        for (i = 0; i < MAX_G; i++)
            if (gstate[i] == 0) {
                gstate[i] = 1;
                gdir[i] = (unsigned char)(gdir[i] ^ 1);
            }
        shot_sfx(120);
    } else {
        add_score(10);
        shot_sfx((dots_eaten & 1) ? 300 : 380);
    }
    if (dots_eaten == 70 && !fruit_active) {
        fruit_active = 1;
        fruit_timer = 270;
        erase_area(44, MAZE_Y + 92, 17, 17);
    }
    if (dots_left <= 0)
        level_cleared();
}

static void step_player(int input)
{
    int ox = px, oy = py;
    if (input & MOVE_RIGHT) pwant = 0;
    if (input & MOVE_LEFT) pwant = 1;
    if (input & MOVE_DOWN) pwant = 2;
    if (input & MOVE_UP) pwant = 3;
    if (at_center(px, py)) {
        if (can_go(px, py, pwant))
            pdir = pwant;
        if (!can_go(px, py, pdir)) {
            eat_at_player();
            return;
        }
    }
    px += dir_x[pdir];
    py += dir_y[pdir];
    if (px < -4) px = 131;                 /* tunel */
    if (px > 131) px = -4;
    erase_area(ox - 5, oy - 5, 11, 11);
    eat_at_player();
}

static void ghost_target(int i, int *tx, int *ty)
{
    int dx, dy;
    if (i == 0) {                          /* persegue */
        *tx = px; *ty = py;
    } else if (i == 1) {                   /* embosca 4 casas */
        *tx = px + dir_x[pdir] * 32;
        *ty = py + dir_y[pdir] * 32;
    } else if (i == 2) {                   /* flanqueia */
        *tx = px - dir_x[pdir] * 24;
        *ty = py - dir_y[pdir] * 24;
    } else {                               /* timido */
        dx = gx[i] - px;
        dy = gy[i] - py;
        if (dx * dx + dy * dy > 2304) {
            *tx = px; *ty = py;
        } else {
            *tx = 12; *ty = MAZE_Y + 156;
        }
    }
}

static void step_ghost(int i)
{
    int ox = gx[i], oy = gy[i];
    int d, best, bestd, tx, ty, rev;
    if (gstate[i] == 2) {                  /* renascendo */
        if (--gtimer[i] <= 0) {
            gstate[i] = 0;
            erase_area(ox - 5, oy - 5, 11, 11);
        }
        return;
    }
    if (grace_timer > 0)
        return;
    /* ritmo: assustado mais lento; nivel alto mais rapido */
    if (gstate[i] == 1) {
        if ((frame_no & 1) == 0)
            return;
    } else if (level < 3 && ((frame_no + i) & 3) == 3) {
        return;
    }
    if (at_center(gx[i], gy[i])) {
        rev = gdir[i] ^ 1;
        if (gstate[i] == 1) {              /* foge ao acaso */
            best = -1;
            for (d = 0; d < 4; d++)
                if (d != rev && can_go(gx[i], gy[i], d)
                    && (rnd() & 1))
                    best = d;
            if (best < 0)
                for (d = 0; d < 4; d++)
                    if (d != rev && can_go(gx[i], gy[i], d))
                        best = d;
            if (best >= 0)
                gdir[i] = (unsigned char)best;
            else if (can_go(gx[i], gy[i], rev))
                gdir[i] = (unsigned char)rev;
        } else {
            ghost_target(i, &tx, &ty);
            best = -1;
            bestd = 30000;
            for (d = 0; d < 4; d++) {
                int nx, ny, dist;
                if (d == rev)
                    continue;
                if (!can_go(gx[i], gy[i], d))
                    continue;
                nx = gx[i] + dir_x[d] * 8 - tx;
                ny = gy[i] + dir_y[d] * 8 - ty;
                dist = nx * nx + ny * ny;
                if (dist < bestd) {
                    bestd = dist;
                    best = d;
                }
            }
            if (best >= 0)
                gdir[i] = (unsigned char)best;
            else if (can_go(gx[i], gy[i], rev))
                gdir[i] = (unsigned char)rev;
        }
        if (!can_go(gx[i], gy[i], gdir[i]))
            return;
    }
    gx[i] = (unsigned char)(gx[i] + dir_x[gdir[i]]);
    gy[i] = (unsigned char)(gy[i] + dir_y[gdir[i]]);
    if (gx[i] > 128 && dir_x[gdir[i]] > 0)
        gx[i] = 4;
    if (gx[i] == 255)
        gx[i] = 124;
    erase_area(ox - 5, oy - 5, 11, 11);
}

static void check_collisions(void)
{
    int i, dx, dy;
    if (fruit_active) {
        dx = px - 52;
        dy = py - (MAZE_Y + 100);
        if (dx > -7 && dx < 7 && dy > -7 && dy < 7) {
            fruit_active = 0;
            fruit_taken++;
            add_score(100 * level);
            sfx_enc();
            erase_area(44, MAZE_Y + 92, 17, 17);
        }
    }
    for (i = 0; i < MAX_G; i++) {
        if (gstate[i] == 2)
            continue;
        dx = gx[i] - px;
        dy = gy[i] - py;
        if (dx > -6 && dx < 6 && dy > -6 && dy < 6) {
            if (gstate[i] == 1) {
                int pts = 200 << fright_chain;
                if (fright_chain < 3)
                    fright_chain++;
                ghosts_eaten++;
                add_score(pts);
                sfx_enc();
                gx[i] = 64;
                gy[i] = MAZE_Y + 9 * 8 + 4;
                gstate[i] = 2;
                gtimer[i] = 90;
                erase_area(px - 8, py - 8, 17, 17);
            } else if (grace_timer <= 0) {
                die_player();
                return;
            }
        }
    }
}

static void step_game(int input)
{
    int i;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (fright_timer > 0 && --fright_timer <= 0) {
        for (i = 0; i < MAX_G; i++)
            if (gstate[i] == 1) {
                gstate[i] = 0;
                erase_area(gx[i] - 5, gy[i] - 5, 11, 11);
            }
    }
    if (fruit_active && --fruit_timer <= 0) {
        fruit_active = 0;
        erase_area(44, MAZE_Y + 92, 17, 17);
    }
    step_player(input);
    if (game_state != 2)
        return;
    for (i = 0; i < MAX_G; i++) {
        step_ghost(i);
        if (game_state != 2)
            return;
    }
    check_collisions();
    if (game_state != 2)
        return;
    if ((frame_no & 7) == 0)               /* energizadores piscam */
        draw_entities();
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
    px = 60; py = MAZE_Y + 15 * 8 + 4; pdir = 1; pwant = 1;
    dots_left = 0; dots_eaten = 0; ghosts_eaten = 0;
    deaths = 0; completed = 0; fruit_taken = 0;
    paused = 0; fright_timer = 0; fright_chain = 0;
    fruit_active = 0; fruit_timer = 0; grace_timer = 0;
    games = 0; state_timer = 0; frame_no = 0;
    next_bonus_life = 10000;
    hud_dirty = 0; sound_timer = 0;
    for (i = 0; i < MAX_G; i++) {
        gx[i] = 60; gy[i] = MAZE_Y + 8 * 8 + 4; gdir[i] = 1;
        gstate[i] = 0; gtimer[i] = 0;
    }
    for (i = 0; i < COLS * ROWS; i++)
        cell[i] = 0;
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
                load_level(1);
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
            } else if (fire_edge) {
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
                step_game(input);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
