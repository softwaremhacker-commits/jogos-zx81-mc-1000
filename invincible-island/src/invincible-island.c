/*
 * INVINCIBLE ISLAND ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: o original
 * de Peter Cooke (Richard Shepherd Software, 1983) e do
 * ZX Spectrum 48K; a edicao ZX81 e o porte nao oficial de
 * 2022 da Mancave Software para ZX81 16K (motor MATE,
 * parser de duas palavras, sem graficos, todos os locais
 * e quase todos os itens, cerca de 95% do original).
 * Regras confirmadas: explorador naufragado na ilha dos
 * Xaro, busca dos Sete Pergaminhos de Xaro e do tesouro
 * escondido, fuga vivo da ilha, pontuacao ate 100,
 * movimento norte/sul/leste/oeste entre locais, comandos
 * verbo+substantivo (ex.: TAKE AXE), stockade e pagoda
 * como locais-chave, machado, fraseario para decifrar
 * pergaminhos, comida necessaria (na edicao ZX81 nao se
 * pode come-la) e bote (dinghy) para escapar.
 * Recriacao original, escrita do zero em C (z88dk,
 * +mc1000), a partir dessas descricoes. Nenhuma ROM foi
 * baixada e nenhum codigo, texto, desenho ou som do
 * original foi copiado. Adaptacoes no README: aventura
 * grafica de exploracao em mapa unico (sem parser de
 * texto), itens e pergaminhos recolhidos ao entrar.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 32 do conjunto ZX 81 - MC 1000. Modo de jogo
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
 * INVINCIBLE ISLAND: explorador naufragado na ilha dos Xaro.
 * Mapa unico 16x11: praia, selva, stockade (cerca com portao),
 * pagoda, caverna, ponte sobre o rio e o bote na praia.
 * Objetivo: recolher os 7 pergaminhos de Xaro, decifra-los
 * com o fraseario, abrir a pagoda, pegar o tesouro e fugir
 * de bote. Pontos: 10 por pergaminho decifrado (70), 20 pelo
 * tesouro, 10 pela fuga = 100. Machado corta arvores que
 * fecham caminho; a comida abre o portao do stockade (o
 * guarda aceita a oferta; nao se come a comida, como na
 * edicao ZX81); cobras ferem ao pisar. Vida 100; sem vida,
 * a expedicao acaba. */
#define MW 16
#define MH 11

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, hp, pos_x, pos_y;
int parchments, deciphered, has_axe, has_book, has_food;
int has_treasure, won, deaths, completed, paused, frame_no;
int games, moves, status_show;
unsigned char map_tiles[MW * MH];
static int hud_dirty, scene_dirty, sound_timer, msg_id;
static int msg_timer, move_cool;
static unsigned int rng_state;

static const char *msg_text[12] = {
    "", "PERGAMINHO!", "MACHADO!", "FRASEARIO!",
    "COMIDA!", "TESOURO!", "SEM MACHADO",
    "FECHADO", "COBRA! -15", "SEM TESOURO",
    "DECIFRADO!", "AGUA"
};

/* ~ agua  . areia/caminho  T arvore  # cerca/parede
 * G portao do stockade  D porta da pagoda  = ponte
 * , selva aberta  C caverna (chao) */
static const char *map_rows[MH] = {
    "~~~~~~~~~~~~~~~~",
    "~,,,.TT..#####~~",
    "~.,..,T..#...#~~",
    "~.,TT....#...#~~",
    "~....==....#D#~~",
    "~.TT.~~..~~,,,,~",
    "~....~...~~,TT,~",
    "~.####G#....TT.~",
    "~.#....#..,,,,.~",
    "~.#....#....,..~",
    "~~~~~~~~~~~~~~~~"
};
/* itens: tipo 1 pergaminho 2 machado 3 fraseario 4 comida
 * 5 tesouro 6 bote 7 cobra ; x,y */
#define N_ITEMS 14
static const unsigned char item_def[N_ITEMS][3] = {
    {1, 4, 1}, {1, 8, 2}, {1, 13, 9}, {1, 3, 8},
    {1, 6, 8}, {1, 14, 5}, {1, 10, 9},
    {2, 8, 9}, {3, 5, 3}, {4, 12, 8},
    {5, 11, 2}, {6, 1, 9}, {7, 11, 6}, {7, 8, 6}
};
unsigned char item_taken[N_ITEMS];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int tile_at(int x, int y)
{
    if (x < 0 || x >= MW || y < 0 || y >= MH)
        return '~';
    return map_tiles[y * MW + x];
}

static void mirror_score(void)
{
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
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
    hud_pair(buf, "P", deciphered);
    scat(buf, "/7 V");
    hud_pair(buf, "", hp);
    mini_text(1, 0, buf, C_TXT);
    buf[0] = 0;
    hud_pair(buf, "", score);
    mini_text(52, 0, buf, C_TXT);
    if (msg_timer > 0)
        mini_text(1, 45, msg_text[msg_id], C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    rect(0, 176, 128, 16, C_BG);
    buf[0] = 0;
    hud_pair(buf, "PERG ", deciphered);
    scat(buf, "/7 VIDA ");
    hud_pair(buf, "", hp);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    buf[0] = 0;
    hud_pair(buf, "PTS ", score);
    if (has_axe) scat(buf, " MACH");
    if (has_book) scat(buf, " FRASE");
    if (has_food) scat(buf, " COMIDA");
    if (has_treasure) scat(buf, " TESOURO");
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
        if (t == '~') base = 2;
        else if (t == '.') base = C_TXT;
        else if (t == '#' || t == '=') base = C_WALL;
        else if (t == 'G' || t == 'D') base = C_DANGER;
        else if (t == 'T') base = 0;
        rect_el(x * 4, 3 + y * 3, 4, 3, base);
        for (i = 0; i < N_ITEMS; i++) {
            if (item_taken[i]) continue;
            if (item_def[i][1] != x || item_def[i][2] != y)
                continue;
            sg_plot_el(x * 4 + 1, 4 + y * 3,
                       item_def[i][0] == 7 ? C_DANGER : C_TXT);
            sg_plot_el(x * 4 + 2, 4 + y * 3,
                       item_def[i][0] == 7 ? C_DANGER : C_TXT);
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
    unsigned char base = C_BG;
    if (t == '~') base = C_ACC;
    else if (t == '.') base = C_TXT;
    else if (t == '#') base = C_WALL;
    else if (t == '=') base = C_WALL;
    else if (t == 'G' || t == 'D') base = C_DANGER;
#ifdef MONO
    base = (t == '.' || t == ',') ? C_BG : C_TXT;
    if (t == ',') base = C_BG;
#endif
    rect(gx, gy, 8, 14, base);
    if (t == 'T') {
        rect(gx + 1, gy + 1, 6, 8, C_ACC);
        rect(gx + 3, gy + 9, 2, 5, C_WALL);
    } else if (t == '~') {
        rect(gx + 1, gy + 6, 6, 2, C_TXT);
    } else if (t == ',') {
        rect(gx + 1, gy + 10, 2, 3, C_ACC);
        rect(gx + 5, gy + 3, 2, 3, C_ACC);
    } else if (t == '#') {
        rect(gx + 1, gy + 1, 6, 2, C_BG);
        rect(gx + 1, gy + 11, 6, 2, C_BG);
    } else if (t == 'G' || t == 'D') {
        rect(gx + 2, gy + 2, 4, 10, C_BG);
        rect(gx + 3, gy + 6, 2, 2, C_TXT);
    } else if (t == '=') {
        rect(gx, gy + 3, 8, 2, C_TXT);
        rect(gx, gy + 9, 8, 2, C_TXT);
    }
    for (i = 0; i < N_ITEMS; i++) {
        if (item_taken[i]) continue;
        if (item_def[i][1] != x || item_def[i][2] != y) continue;
        switch (item_def[i][0]) {
        case 1: /* pergaminho */
            rect(gx + 1, gy + 4, 6, 5, C_TXT);
            rect(gx + 2, gy + 6, 4, 1, C_DANGER);
            break;
        case 2: /* machado */
            rect(gx + 3, gy + 2, 2, 10, C_WALL);
            rect(gx + 1, gy + 2, 5, 3, C_TXT);
            break;
        case 3: /* fraseario */
            rect(gx + 1, gy + 3, 6, 8, C_DANGER);
            rect(gx + 2, gy + 5, 4, 1, C_TXT);
            break;
        case 4: /* comida */
            rect(gx + 2, gy + 5, 4, 4, C_DANGER);
            rect(gx + 3, gy + 3, 2, 2, C_ACC);
            break;
        case 5: /* tesouro */
            rect(gx + 1, gy + 6, 6, 5, C_TXT);
            rect(gx + 3, gy + 3, 2, 3, C_DANGER);
            break;
        case 6: /* bote */
            rect(gx, gy + 8, 8, 3, C_WALL);
            rect(gx + 3, gy + 2, 2, 6, C_TXT);
            break;
        case 7: /* cobra */
            rect(gx + 1, gy + 9, 6, 2, C_DANGER);
            rect(gx + 5, gy + 6, 2, 3, C_DANGER);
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
    for (i = 0; i < N_ITEMS; i++)
        item_taken[i] = 0;
    pos_x = 1;
    pos_y = 8;
    hp = 100;
    score = 0;
    parchments = 0;
    deciphered = 0;
    has_axe = 0;
    has_book = 0;
    has_food = 0;
    has_treasure = 0;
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
    draw_line(0, "INVINCIBLE", C_TXT);
    draw_line(1, "ISLAND", C_TXT);
#ifdef SG6
    draw_line(2, "ILHA DOS XARO", C_TXT);
    draw_line(3, "7 PERGAMINHOS", C_TXT);
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_line(4, buf, C_TXT);
    draw_line(5, "H AJUDA", C_TXT);
    draw_line(6, "M/FOGO COMECA", C_TXT);
#else
    draw_small_centered(cy(64), "ILHA DOS XARO");
    draw_small_centered(cy(80), "7 PERGAMINHOS");
    draw_small_centered(cy(96), "TESOURO E FUGA");
    buf[0] = 0; hud_pair(buf, "REC ", hi_score);
    draw_small_centered(cy(116), buf);
    draw_small_centered(cy(140), "H AJUDA");
    draw_small_centered(cy(164), "M/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    static const char *lines[6] = {
        "OPIQ MOVE", "MACHADO CORTA",
        "COMIDA ABRE", "FRASEARIO LE",
        "PAGODA 7 PERG", "BOTE ESCAPA"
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
    draw_line(0, won ? "FUGA!" : "FIM DE JOGO", C_TXT);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_line(1, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "PERG ", deciphered);
    scat(buf, "/7");
    draw_line(2, buf, C_TXT);
    draw_line(3, has_treasure ? "TESOURO SIM" : "SEM TESOURO",
              C_TXT);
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

static void recount_deciphered(void)
{
    int want = has_book ? parchments : 0;
    if (want > deciphered) {
        score += (want - deciphered) * 10;
        deciphered = want;
        mirror_score();
    }
}

static void enter_tile(void)
{
    int i;
    for (i = 0; i < N_ITEMS; i++) {
        if (item_taken[i]) continue;
        if (item_def[i][1] != pos_x || item_def[i][2] != pos_y)
            continue;
        switch (item_def[i][0]) {
        case 1:
            item_taken[i] = 1;
            parchments++;
            if (has_book) {
                recount_deciphered();
                set_msg(10);
            } else
                set_msg(1);
            sfx_fanfare();
            break;
        case 2:
            item_taken[i] = 1;
            has_axe = 1;
            set_msg(2);
            sfx_ok();
            break;
        case 3:
            item_taken[i] = 1;
            has_book = 1;
            recount_deciphered();
            set_msg(3);
            sfx_fanfare();
            break;
        case 4:
            item_taken[i] = 1;
            has_food = 1;
            set_msg(4);
            sfx_ok();
            break;
        case 5:
            item_taken[i] = 1;
            has_treasure = 1;
            score += 20;
            mirror_score();
            set_msg(5);
            sfx_fanfare();
            break;
        case 6: /* bote: so escapa com o tesouro */
            if (has_treasure) {
                score += 10;
                mirror_score();
                end_game(1);
                return;
            }
            set_msg(9);
            sfx_bad();
            break;
        case 7:
            item_taken[i] = 1;
            hp -= 15;
            set_msg(8);
            sfx_bad();
            if (hp <= 0) {
                hp = 0;
                end_game(0);
                return;
            }
            break;
        }
    }
    hud_dirty = 1;
}

static void try_move(int dx, int dy)
{
    int nx = pos_x + dx, ny = pos_y + dy, t, ox = pos_x, oy = pos_y;
    t = tile_at(nx, ny);
    if (t == '~' || t == '#') {
        set_msg(t == '~' ? 11 : 7);
        sfx_bad();
        return;
    }
    if (t == 'T') {
        if (!has_axe) {
            set_msg(6);
            sfx_bad();
            return;
        }
        map_tiles[ny * MW + nx] = ',';
        set_msg(2);
        sfx_ok();
    }
    if (t == 'G') {
        if (!has_food) {
            set_msg(7);
            sfx_bad();
            return;
        }
        has_food = 0;
        map_tiles[ny * MW + nx] = '.';
        set_msg(4);
        sfx_ok();
    }
    if (t == 'D') {
        if (deciphered < 7) {
            set_msg(7);
            sfx_bad();
            return;
        }
        map_tiles[ny * MW + nx] = '.';
        set_msg(10);
        sfx_fanfare();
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
            enter_tile();
            if (game_state == 2 && hud_dirty)
                draw_hud();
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
        enter_tile();
        if (game_state == 2 && hud_dirty)
            draw_hud();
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
    pos_x = 1;
    pos_y = 8;
    parchments = 0;
    deciphered = 0;
    has_axe = 0;
    has_book = 0;
    has_food = 0;
    has_treasure = 0;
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
