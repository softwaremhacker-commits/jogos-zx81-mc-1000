/*
 * NIGHT GUNNER MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * SUBSTITUTO DECLARADO: Cosmic Dogfight nao foi confirmado
 * como jogo de ZX81 (busca publica e lista de jogos do
 * ZX81 sem o titulo). O classico confirmado convertido e
 * Night Gunner (Digital Integration, Sinclair ZX81, 1982),
 * a partir de descricoes publicas: voce e o artilheiro e
 * bombardeiro de um bombardeiro noturno; na ida e na volta
 * defende o aviao dos cacas atacantes com a mira, atirando
 * um pouco a frente do alvo (tiro de deflexao, pois ha
 * atraso entre o disparo e a chegada das balas); baloes de
 * barragem e o bombardeiro bonus que cruza o ceu tambem
 * valem pontos; no alvo, bombardeia forcas terrestres;
 * o dano ao aviao e indicado no painel e cada missao fica
 * mais dura. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som original foi copiado; desenhos, valores
 * e sons sao originais para o MC-1000.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 * Sequencia 13 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-12: modo de jogo (gaming/TLOAD, pagina
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz direto pelo
 * AY-3-8910 com reg7 reescrito, desenho incremental. Tres
 * versoes: CG6 colorida ($80=$98), fiel RG6/HGR (-DMONO,
 * $80=$9E) e blocos SG6 (-DSG6, $80=$60; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000. Sem soma de
 * comparacoes booleanas (sccz80 miscompila esse padrao).
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_STAR    1
#define C_CROSS   3
#define C_EH      0
#define C_EX      3
#define C_EO      1
#define C_LASER   3
#define C_FRAME   0
#define C_ENERGY  0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_STAR    0
#define C_CROSS   0
#define C_EH      0
#define C_EX      0
#define C_EO      0
#define C_LASER   0
#define C_FRAME   0
#define C_ENERGY  0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_STAR    1
#define C_CROSS   3
#define C_EH      0
#define C_EX      3
#define C_EO      1
#define C_LASER   3
#define C_FRAME   0
#define C_ENERGY  0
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

static void plot(int x, int y, unsigned char c)
{
    rect(x, y, 1, 1, c);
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

static void plot(int x, int y, unsigned char c)
{
    sg_plot_el(x >> 1, y >> 2, c);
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

static const unsigned char font[53][5] = {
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
    {3,6,2,3,6}, {5,2,7,2,5}, {0,2,7,2,0}, {0,0,0,0,2},
    {0,0,0,2,4}, {7,1,3,0,2}, {1,1,2,4,4}, {5,1,2,4,5},
    {1,2,2,2,1}, {4,2,2,2,4}, {4,2,1,2,4}, {1,2,4,2,1},
    {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:$*+.,?/%()><=";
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
static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    rect(x + col * scale, y + r * scale,
                         scale, scale, c);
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

/* Entrada: no teclado, as teclas de 1 a 9
 * movem a mira nas oito direcoes (7 8 9 em cima, 4 e 6 nos
 * lados, 1 2 3 embaixo; 5 recentra) e 0 dispara, como no
 * original; Q/A/O/P e M/espaco tambem servem. No joystick,
 * direcoes e fogo. Quem comeca escolhe o modo: 0/M/espaco
 * = teclado, fogo = joystick (a tecla 9 divide a linha do
 * fogo, por isso nao comeca partida). Digitos 0-7 ficam na
 * coluna 4 da matriz (mascara $10, linha = digito), 8 na
 * linha 0 e 9 na linha 1 da coluna 5 (mascara $20). */
static int digit_down(int d)
{
    if (d <= 7)
        return (scan_line((unsigned char)~(1 << d)) & 0x10) != 0;
    return (scan_line((unsigned char)~(1 << (d - 8))) & 0x20) != 0;
}

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
        return input;
    }
    /* teclado: Q sobe, A desce, O/P lados, M/espaco fogo */
    if (y1 & 0x04) input |= MOVE_UP;       /* Q */
    if (y1 & 0x01) input |= MOVE_DOWN;     /* A */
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
    /* teclas de 1 a 9: oito direcoes, 5 recentra, 0 dispara */
    if (digit_down(7)) input |= MOVE_UP | MOVE_LEFT;
    if (digit_down(8)) input |= MOVE_UP;
    if (digit_down(9)) input |= MOVE_UP | MOVE_RIGHT;
    if (digit_down(4)) input |= MOVE_LEFT;
    if (digit_down(6)) input |= MOVE_RIGHT;
    if (digit_down(1)) input |= MOVE_DOWN | MOVE_LEFT;
    if (digit_down(2)) input |= MOVE_DOWN;
    if (digit_down(3)) input |= MOVE_DOWN | MOVE_RIGHT;
    if (digit_down(5)) input |= 32;        /* recentra a mira */
    if (digit_down(0)) {
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    return input;
}

/* ---------------- som pelo AY-3-8910 (nao bloqueante) -------- */

static int sfx_timer, sfx_kind, sfx_period;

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
    sfx_timer = 0;
}

/* 1 tiro 2 explosao 3 impacto 4 missao 5 fim */
static void sfx_start(int kind)
{
    if (sfx_timer > 0 && sfx_kind == 2 && kind == 1)
        return;
    sfx_kind = kind;
    if (kind == 1) { sfx_timer = 6;  sfx_period = 140; }
    if (kind == 2) { sfx_timer = 18; sfx_period = 420; }
    if (kind == 3) { sfx_timer = 14; sfx_period = 300; }
    if (kind == 4) { sfx_timer = 30; sfx_period = 220; }
    if (kind == 5) { sfx_timer = 40; sfx_period = 180; }
}

static void sfx_tick(void)
{
    if (sfx_timer <= 0)
        return;
    sfx_timer--;
    if (sfx_timer <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
        return;
    }
    if (sfx_kind == 1)
        sfx_period += 45;
    else if (sfx_kind == 4)
        sfx_period -= 4;
    else
        sfx_period += 12;
    if (sfx_period < 60) sfx_period = 60;
    if (sfx_period > 900) sfx_period = 900;
    ay_tone(0, sfx_period, 11);
    if (sfx_kind == 2 || sfx_kind == 3)
        ay_noise(9, 12);
}

/* ---------------- o jogo ----------------------------------------
 * Duas fases por missao. DEFESA (TT, tempo ao alvo): cacas
 * (tipo 0, 100 pts) aproximam-se e crescem; se completam o
 * ataque, tiram 25 do casco. Baloes de barragem (tipo 1,
 * 50) derivam devagar. Bombardeiro bonus (tipo 2, 200)
 * cruza o ceu. O tiro tem atraso de deflexao: o impacto
 * vale onde a mira estava ao disparar, 5 quadros depois.
 * BOMBARDEIO (BT): alvos terrestres (tipo 3 fabrica e
 * tipo 4 tanque, 150) passam embaixo; M/espaco/fogo solta
 * uma bomba que cai ate o ponto mirado (acerto 150, perto
 * 50); 6 bombas por missao. Flak: ficar parado na mira
 * atrai a artilharia (-5 de casco); ziguezaguear protege.
 * Casco zero derruba o aviao. Missao cumprida: +25 de
 * reparo e missao seguinte mais dura (cacas mais rapidos
 * e numerosos). Valores desta conversao. */
#define MAX_ENEMY 4
#define NSTARS 42
#define AREA_X0 10
#define AREA_X1 117
#define AREA_Y0 34
#define AREA_Y1 162

/* estados: 0 titulo 1 jogo 2 ajuda 3 fim 4 pausa/mensagem */
int game_state;
int score, hi_score, hull, mission, phase, phase_timer;
int shots, kills, ammo, targets_hit, msg_kind;
int cross_x, cross_y;
int enemy_count;
int enemy_x[MAX_ENEMY], enemy_y[MAX_ENEMY];
int enemy_type[MAX_ENEMY], enemy_state[MAX_ENEMY];
int enemy_age[MAX_ENEMY], enemy_life[MAX_ENEMY];

static int enemy_vx[MAX_ENEMY], enemy_vy[MAX_ENEMY];
static int enemy_px[MAX_ENEMY], enemy_py[MAX_ENEMY];
static int enemy_ps[MAX_ENEMY];
static int star_x[NSTARS], star_y[NSTARS], star_on[NSTARS];
static int frame_no, prev_fire, pause_timer, spawn_timer;
static int cooldown, tracer_timer, tracer_x, tracer_y;
static int shot_timer, shot_x, shot_y;
static int bomb_state, bomb_x, bomb_y, bomb_tx, bomb_ty;
static int flak_timer, still_timer, hud_dirty, shake;
static int pcross_x, pcross_y, ground_off;
static unsigned int rng_state;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    int v = score / 10;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    v = hi_score / 10;
    if (v > 255) v = 255;
    *(volatile unsigned char *)0x0124 = (unsigned char)v;
}

static int enemy_size(int i)
{
    int s;
    if (enemy_type[i] >= 3) return 18;
    if (enemy_type[i] == 2) return 20;
    if (enemy_type[i] == 1) return 14;
    s = 7 + (enemy_age[i] * 13) / enemy_life[i];
    if (s > 20) s = 20;
    return s;
}

static unsigned char enemy_color(int type)
{
    if (type == 0) return C_EX;
    if (type == 1) return C_EO;
    if (type == 2) return C_EH;
    if (type == 3) return C_EX;
    return C_EH;
}

static int enemy_value(int type)
{
    if (type == 0) return 100;
    if (type == 1) return 50;
    if (type == 2) return 200;
    return 150;
}

/* ---------------- desenho -------------------------------------- */

static void draw_stars(void)
{
    int i;
    for (i = 0; i < NSTARS; i++)
        if (star_on[i])
            plot(star_x[i], star_y[i], C_STAR);
}

static void draw_frame(void)
{
    rect(4, 26, 120, 2, C_FRAME);
    rect(4, 168, 120, 2, C_FRAME);
    rect(4, 26, 2, 144, C_FRAME);
    rect(122, 26, 2, 144, C_FRAME);
    rect(0, 172, 128, 20, C_FRAME);
    /* silhueta do bombardeiro no painel, cor = dano */
    rect(52, 180, 24, 4, hull > 50 ? C_TXT :
         hull > 25 ? C_EO : C_EX);
    rect(60, 176, 8, 12, hull > 50 ? C_TXT :
         hull > 25 ? C_EO : C_EX);
    rect(8, 178, 18, 8, C_BG);
    rect(102, 178, 18, 8, C_BG);
    plot(16, 182, C_TXT);
    plot(111, 182, C_TXT);
}

static void draw_ground(void)
{
    int i, x;
    rect(6, 118, 116, 50, C_EH);
    for (i = 0; i < 8; i++) {
        x = 6 + ((i * 16 + ground_off) % 116);
        rect(x, 122 + (i % 3) * 14, 8, 2, C_BG);
    }
    rect(6, 118, 116, 2, C_TXT);
}

static void draw_hull_bar(void);
static void draw_score_line(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect(0, 0, 128, 20, C_BG);
    num_to_str(buf, score);
    scat(buf, " M"); num_to_str(num, mission); scat(buf, num);
    scat(buf, phase ? " BT" : " TT");
    num_to_str(num, phase_timer / 30); scat(buf, num);
    draw_text_xy(0, 0, buf, C_TXT, 1);
#else
    rect(0, 0, 128, 8, C_BG);
    scopy(buf, "PT ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " MIS "); num_to_str(num, mission); scat(buf, num);
    scat(buf, phase ? " BT " : " TT ");
    num_to_str(num, phase_timer / 30); scat(buf, num);
    if (phase) {
        scat(buf, " B"); num_to_str(num, ammo); scat(buf, num);
    }
    draw_text_xy(2, 1, buf, C_TXT, 1);
#endif
}

static void draw_hud(void)
{
    rect(0, 0, 128, 24, C_BG);
    draw_score_line();
#ifndef SG6
    draw_text_xy(2, 9, "CASCO", C_TXT, 1);
    draw_text_xy(2, 16, phase ? "BOMBARDEIO" : "DEFESA",
                 C_TXT, 1);
#endif
    draw_hull_bar();
    hud_dirty = 0;
}

static void draw_hull_bar(void)
{
#ifdef SG6
    rect(34, 20, 90, 4, C_TXT);
    if (hull > 0)
        rect(34, 20, (hull * 90) / 100, 4,
             hull > 25 ? C_ENERGY : C_CROSS);
#else
    rect(34, 9, 90, 5, C_TXT);
    if (hull > 0)
        rect(34, 9, (hull * 90) / 100, 5,
             hull > 25 ? C_ENERGY : C_CROSS);
#endif
}

static void erase_box(int x, int y, int s)
{
    int i;
    unsigned char bg = C_BG;
    if (phase && y > 112) bg = C_EH;
    rect(x - s / 2 - 2, y - s / 2 - 2, s + 4, s + 4, bg);
    if (!phase)
        for (i = 0; i < NSTARS; i++)
            if (star_on[i])
                if (star_x[i] >= x - s / 2 - 2)
                    if (star_x[i] <= x + s / 2 + 2)
                        if (star_y[i] >= y - s / 2 - 2)
                            if (star_y[i] <= y + s / 2 + 2)
                                plot(star_x[i], star_y[i],
                                     C_STAR);
}

static void draw_enemy(int i)
{
    int s = enemy_size(i);
    int x = enemy_x[i], y = enemy_y[i];
    unsigned char c = enemy_color(enemy_type[i]);
    if (enemy_state[i] == 2) {          /* explosao */
        int r = 4 + (12 - enemy_age[i]);
        rect(x - r, y, r * 2, 2, C_CROSS);
        rect(x, y - r, 2, r * 2, C_TXT);
        rect(x - r / 2, y - r / 2, 2, 2, C_TXT);
        rect(x + r / 2, y - r / 2, 2, 2, C_CROSS);
        rect(x - r / 2, y + r / 2, 2, 2, C_CROSS);
        rect(x + r / 2, y + r / 2, 2, 2, C_TXT);
        return;
    }
    if (enemy_type[i] == 1) {           /* balao de barragem */
        rect(x - 5, y - 7, 11, 9, c);
        rect(x - 2, y + 2, 5, 3, c);
        rect(x, y + 5, 1, 6, C_TXT);
        return;
    }
    if (enemy_type[i] == 3) {           /* fabrica */
        rect(x - 9, y - 4, 18, 8, c);
        rect(x + 4, y - 12, 4, 9, c);
        rect(x - 6, y - 2, 3, 3, C_TXT);
        rect(x, y - 2, 3, 3, C_TXT);
        return;
    }
    if (enemy_type[i] == 4) {           /* tanque */
        rect(x - 8, y - 2, 17, 5, c);
        rect(x - 3, y - 6, 8, 4, c);
        rect(x + 5, y - 5, 8, 2, c);
        return;
    }
    /* caca (0) e bombardeiro bonus (2): asas e casco */
    rect(x - s / 2, y - 1, s, 3, c);
    rect(x - 1, y - s / 2, 3, s, c);
    rect(x - s / 2, y - s / 2, 3, 3, c);
    rect(x + s / 2 - 2, y - s / 2, 3, 3, c);
    if (enemy_type[i] == 2) {
        rect(x - s / 2, y + s / 2 - 2, 4, 3, c);
        rect(x + s / 2 - 3, y + s / 2 - 2, 4, 3, c);
    }
}

static void draw_cross(int x, int y, unsigned char c)
{
    rect(x - 7, y, 5, 1, c);
    rect(x + 3, y, 5, 1, c);
    rect(x, y - 7, 1, 5, c);
    rect(x, y + 3, 1, 5, c);
    plot(x, y, c);
}

static void draw_tracer(int erase)
{
    int i, steps = 16;
    unsigned char c = erase ? C_BG : C_LASER;
    if (phase && tracer_y > 112 && erase) c = C_EH;
    for (i = 0; i <= steps; i++) {
        int x1 = 16 + ((tracer_x - 16) * i) / steps;
        int y1 = 178 + ((tracer_y - 178) * i) / steps;
        int x2 = 111 + ((tracer_x - 111) * i) / steps;
        plot(x1, y1, c);
        plot(x2, y1, c);
    }
    if (erase)
        draw_frame();
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    if (phase)
        draw_ground();
    else
        draw_stars();
    draw_frame();
    draw_hud();
    for (i = 0; i < MAX_ENEMY; i++) {
        enemy_ps[i] = 0;
        if (enemy_state[i]) {
            draw_enemy(i);
            enemy_px[i] = enemy_x[i];
            enemy_py[i] = enemy_y[i];
            enemy_ps[i] = enemy_size(i);
        }
    }
    draw_cross(cross_x, cross_y, C_CROSS);
    pcross_x = cross_x;
    pcross_y = cross_y;
}

static void draw_title(void)
{
    clear_screen();
    draw_stars();
    draw_line(0, "NIGHT GUNNER", C_TXT);
    draw_line(1, "ZX81 1982", C_TXT);
    draw_line(3, "DEFENDA O", C_TXT);
    draw_line(4, "AVIAO E BOMBE", C_TXT);
    draw_line(5, "CACA100 BALAO50", C_TXT);
    draw_line(6, "BONUS 200", C_TXT);
    draw_line(8, "QAOP MIRA", C_TXT);
    draw_line(9, "M ESPACO ATIRA", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
    draw_line(11, "M FOGO COMECA", C_TXT);
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "TIRO DEMORA", C_TXT);
    draw_line(3, "ATIRE A FRENTE", C_TXT);
    draw_line(4, "CACA QUE PASSA", C_TXT);
    draw_line(5, "TIRA 25 CASCO", C_TXT);
    draw_line(6, "NO ALVO SOLTE", C_TXT);
    draw_line(7, "6 BOMBAS 150", C_TXT);
    draw_line(8, "PARADO ATRAI", C_TXT);
    draw_line(9, "FLAK ZIGUEZAGUE", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
}

static void draw_msg(void)
{
    char buf[24], num[10];
    rect(0, 84, 128, 24, C_BG);
    if (msg_kind == 1) {
        draw_line(5, "ALVO A VISTA", C_TXT);
        draw_line(6, "BOMBARDEIE!", C_TXT);
    } else if (msg_kind == 2) {
        scopy(buf, "MISSAO ");
        num_to_str(num, mission); scat(buf, num);
        scat(buf, " OK");
        draw_line(5, buf, C_TXT);
        draw_line(6, "REPARO +25", C_TXT);
    }
}

static void draw_over(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_stars();
    draw_line(2, "AVIAO DERRUBADO", C_TXT);
    draw_line(3, "FIM DE JOGO", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(6, buf, C_TXT);
    scopy(buf, "ABATES ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(7, buf, C_TXT);
    draw_line(9, "M OU FOGO VOLTA", C_TXT);
}

/* ---------------- partida --------------------------------------- */

static void init_stars(void)
{
    int i;
    for (i = 0; i < NSTARS; i++) {
        star_x[i] = 8 + (rng() % 112);
        star_y[i] = 30 + (rng() % 136);
        star_on[i] = 1;
    }
}

static void clear_enemies(void)
{
    int i;
    for (i = 0; i < MAX_ENEMY; i++) {
        enemy_state[i] = 0;
        enemy_ps[i] = 0;
    }
    enemy_count = 0;
}

static void start_phase(int p)
{
    phase = p;
    clear_enemies();
    shot_timer = 0;
    bomb_state = 0;
    tracer_timer = 0;
    spawn_timer = 20;
    still_timer = 0;
    flak_timer = 120;
    if (p == 0)
        phase_timer = 1200;             /* TT: 40 s */
    else {
        phase_timer = 900;              /* BT: 30 s */
        ammo = 6;
    }
    game_state = 1;
    draw_scene();
}

static void new_game(void)
{
    score = 0;
    hull = 100;
    mission = 1;
    shots = 0;
    kills = 0;
    targets_hit = 0;
    cross_x = 64;
    cross_y = 98;
    cooldown = 0;
    prev_fire = 1;
    shake = 0;
    ground_off = 0;
    mirror_score();
    start_phase(0);
}

static void game_over(void)
{
    if (score > hi_score)
        hi_score = score;
    mirror_score();
    sfx_start(5);
    game_state = 3;
    draw_over();
}

static void mission_done(void)
{
    score += 250;
    hull += 25;
    if (hull > 100) hull = 100;
    mirror_score();
    msg_kind = 2;
    pause_timer = 80;
    sfx_start(4);
    game_state = 4;
    draw_scene();
    draw_msg();
    mission++;
}

static void spawn_enemy(void)
{
    int i, r;
    for (i = 0; i < MAX_ENEMY; i++)
        if (!enemy_state[i])
            break;
    if (i >= MAX_ENEMY)
        return;
    enemy_age[i] = 0;
    enemy_ps[i] = 0;
    if (phase) {
        enemy_type[i] = (rng() % 2) ? 3 : 4;
        enemy_x[i] = 124;
        enemy_y[i] = 132 + (rng() % 28);
        enemy_vx[i] = -1;
        enemy_vy[i] = 0;
        enemy_life[i] = 9999;
    } else {
        r = rng() % 10;
        enemy_type[i] = r < 6 ? 0 : r < 9 ? 1 : 2;
        enemy_vx[i] = (int)(rng() % 3) - 1;
        enemy_vy[i] = (int)(rng() % 3) - 1;
        if (enemy_type[i] == 0) {
            enemy_x[i] = 22 + (rng() % 84);
            enemy_y[i] = 48 + (rng() % 100);
            enemy_life[i] = 260 - mission * 22;
            if (enemy_life[i] < 120) enemy_life[i] = 120;
        } else if (enemy_type[i] == 1) {
            enemy_x[i] = 20 + (rng() % 88);
            enemy_y[i] = 44 + (rng() % 70);
            enemy_vx[i] = (rng() % 2) ? 1 : -1;
            enemy_vy[i] = 0;
            enemy_life[i] = 700;
        } else {
            enemy_x[i] = (rng() % 2) ? 14 : 114;
            enemy_y[i] = 50 + (rng() % 60);
            enemy_vx[i] = enemy_x[i] < 64 ? 1 : -1;
            enemy_vy[i] = 0;
            enemy_life[i] = 700;
        }
    }
    enemy_state[i] = 1;
    enemy_count++;
}

static void kill_enemy(int i, int value)
{
    score += value;
    kills++;
    if (enemy_type[i] >= 3)
        targets_hit++;
    enemy_state[i] = 2;
    enemy_age[i] = 12;
    enemy_count--;
    sfx_start(2);
    hud_dirty = 2;
    mirror_score();
}

static void fire_guns(void)
{
    shots++;
    cooldown = 9;
    tracer_x = cross_x;
    tracer_y = cross_y;
    tracer_timer = 4;
    shot_x = cross_x;                   /* deflexao: impacto */
    shot_y = cross_y;                   /* 5 quadros depois  */
    shot_timer = 5;
    sfx_start(1);
}

static void resolve_shot(void)
{
    int i, best = -1, best_d = 999;
    for (i = 0; i < MAX_ENEMY; i++) {
        int dx, dy, d, reach;
        if (enemy_state[i] != 1)
            continue;
        if (enemy_type[i] >= 3)
            continue;
        dx = shot_x - enemy_x[i];
        if (dx < 0) dx = -dx;
        dy = shot_y - enemy_y[i];
        if (dy < 0) dy = -dy;
        reach = enemy_size(i) / 2 + 4;
        if (dx <= reach)
            if (dy <= reach) {
                d = dx + dy;
                if (d < best_d) {
                    best_d = d;
                    best = i;
                }
            }
    }
    if (best >= 0)
        kill_enemy(best, enemy_value(enemy_type[best]));
}

static void drop_bomb(void)
{
    if (ammo <= 0 || bomb_state)
        return;
    ammo--;
    shots++;
    cooldown = 12;
    bomb_state = 1;
    bomb_tx = cross_x;
    bomb_ty = cross_y;
    bomb_x = cross_x;
    bomb_y = cross_y - 34;
    if (bomb_y < 30) bomb_y = 30;
    hud_dirty = 2;
    sfx_start(1);
}

static void resolve_bomb(void)
{
    int i, best = -1, best_d = 999;
    for (i = 0; i < MAX_ENEMY; i++) {
        int dx, dy, d;
        if (enemy_state[i] != 1)
            continue;
        if (enemy_type[i] < 3)
            continue;
        dx = bomb_tx - enemy_x[i];
        if (dx < 0) dx = -dx;
        dy = bomb_ty - enemy_y[i];
        if (dy < 0) dy = -dy;
        d = dx + dy;
        if (d < best_d) {
            best_d = d;
            best = i;
        }
    }
    sfx_start(3);
    shake = 5;
    if (best >= 0 && best_d <= 14)
        kill_enemy(best, 150);
    else if (best >= 0 && best_d <= 26) {
        score += 50;                    /* perto: dano parcial */
        hud_dirty = 2;
        mirror_score();
    }
}

static void update_game(int input)
{
    int i, moved;
    frame_no++;
    sfx_tick();
    moved = 0;
    if (input & 32) {
        cross_x = 64;
        cross_y = 98;
        moved = 1;
    }
    if (input & MOVE_LEFT) { cross_x -= 3; moved = 1; }
    if (input & MOVE_RIGHT) { cross_x += 3; moved = 1; }
    if (input & MOVE_UP) { cross_y -= 3; moved = 1; }
    if (input & MOVE_DOWN) { cross_y += 3; moved = 1; }
    if (cross_x < AREA_X0) cross_x = AREA_X0;
    if (cross_x > AREA_X1) cross_x = AREA_X1;
    if (cross_y < AREA_Y0) cross_y = AREA_Y0;
    if (cross_y > AREA_Y1) cross_y = AREA_Y1;
    if (moved) still_timer = 0;
    else still_timer++;
    if (cooldown > 0) cooldown--;
    if ((input & MOVE_FIRE) && !prev_fire && cooldown <= 0) {
        if (phase)
            drop_bomb();
        else
            fire_guns();
    }
    prev_fire = (input & MOVE_FIRE) != 0;
    if (shot_timer > 0) {
        shot_timer--;
        if (shot_timer == 0)
            resolve_shot();
    }
    if (bomb_state) {
        bomb_y += 3;
        if (bomb_y >= bomb_ty) {
            bomb_state = 0;
            erase_box(bomb_x, bomb_y - 3, 8);
            resolve_bomb();
        }
    }
    phase_timer--;
#ifndef SG6
    if ((frame_no % 30) == 0)
        hud_dirty = 2;
#endif
    spawn_timer--;
    if (spawn_timer <= 0) {
        int cap = 1 + mission;
        if (cap > MAX_ENEMY) cap = MAX_ENEMY;
        if (phase) cap = MAX_ENEMY;
        if (enemy_count < cap)
            spawn_enemy();
        spawn_timer = phase ? 90 : 70 - mission * 6;
        if (spawn_timer < 28) spawn_timer = 28;
    }
    if (phase) {
        ground_off = (ground_off + 1) % 16;
        flak_timer--;
        if (flak_timer <= 0) {
            flak_timer = 110 - mission * 8;
            if (flak_timer < 55) flak_timer = 55;
            if (still_timer > 45) {     /* parado atrai flak */
                hull -= 5;
                shake = 5;
                hud_dirty = 1;
                sfx_start(3);
            }
        }
    }
    for (i = 0; i < MAX_ENEMY; i++) {
        if (!enemy_state[i])
            continue;
        if (enemy_state[i] == 2) {
            enemy_age[i]--;
            if (enemy_age[i] <= 0) {
                erase_box(enemy_px[i], enemy_py[i],
                          enemy_ps[i] + 14);
                enemy_state[i] = 0;
                enemy_ps[i] = 0;
            }
            continue;
        }
        enemy_age[i]++;
        if (enemy_type[i] >= 3) {
            if ((frame_no & 1) == 0)
                enemy_x[i] += enemy_vx[i];
            if (enemy_x[i] < 8) {
                erase_box(enemy_px[i], enemy_py[i],
                          enemy_ps[i]);
                enemy_state[i] = 0;
                enemy_ps[i] = 0;
                enemy_count--;
            }
            continue;
        }
        if (enemy_type[i] == 2) {
            if ((frame_no & 1) == 0)
                enemy_x[i] += enemy_vx[i];
            if (enemy_x[i] < 10 || enemy_x[i] > 118) {
                erase_box(enemy_px[i], enemy_py[i],
                          enemy_ps[i]);
                enemy_state[i] = 0;
                enemy_ps[i] = 0;
                enemy_count--;
            }
            continue;
        }
        if ((frame_no & 3) == 0) {
            enemy_x[i] += enemy_vx[i];
            enemy_y[i] += enemy_vy[i];
            if (enemy_x[i] < 18) { enemy_x[i] = 18; enemy_vx[i] = 1; }
            if (enemy_x[i] > 109) { enemy_x[i] = 109; enemy_vx[i] = -1; }
            if (enemy_y[i] < 44) { enemy_y[i] = 44; enemy_vy[i] = 1; }
            if (enemy_y[i] > 152) { enemy_y[i] = 152; enemy_vy[i] = -1; }
        }
        if (enemy_age[i] >= enemy_life[i]) {
            erase_box(enemy_px[i], enemy_py[i], enemy_ps[i]);
            enemy_state[i] = 0;
            enemy_ps[i] = 0;
            enemy_count--;
            if (enemy_type[i] == 0) {   /* caca completou */
                hull -= 25;             /* o ataque         */
                shake = 8;
                hud_dirty = 1;
                sfx_start(3);
            }
        }
    }
    if (!phase && (frame_no & 7) == 0) {
        i = rng() % NSTARS;
        star_on[i] = !star_on[i];
        plot(star_x[i], star_y[i],
             star_on[i] ? C_STAR : C_BG);
    }
    if (tracer_timer > 0) {
        tracer_timer--;
        if (tracer_timer == 0)
            draw_tracer(1);
    }
#ifndef SG6
    if (phase && (frame_no & 3) == 0)
        draw_ground();
#endif
    draw_cross(pcross_x, pcross_y, phase && pcross_y > 112 ?
               C_EH : C_BG);
    for (i = 0; i < MAX_ENEMY; i++) {
        if (enemy_ps[i])
            erase_box(enemy_px[i], enemy_py[i], enemy_ps[i]);
        if (enemy_state[i]) {
            draw_enemy(i);
            enemy_px[i] = enemy_x[i];
            enemy_py[i] = enemy_y[i];
            enemy_ps[i] = enemy_state[i] == 2 ?
                enemy_size(i) + 14 : enemy_size(i);
        } else
            enemy_ps[i] = 0;
    }
    if (bomb_state) {
        erase_box(bomb_x, bomb_y - 3, 8);
        rect(bomb_x - 1, bomb_y - 3, 3, 6, C_TXT);
        plot(bomb_tx, bomb_ty, C_CROSS);
    }
    if (shake > 0) {
        shake--;
        draw_frame();
    }
    if (tracer_timer > 0)
        draw_tracer(0);
    draw_cross(cross_x, cross_y, C_CROSS);
    pcross_x = cross_x;
    pcross_y = cross_y;
    if (hud_dirty == 2) {
        draw_score_line();
        draw_hull_bar();
        hud_dirty = 0;
    } else if (hud_dirty == 1) {
        draw_hull_bar();
        hud_dirty = 0;
    }
    if (hull <= 0) {
        hull = 0;
        game_over();
        return;
    }
    if (!phase && phase_timer <= 0) {
        msg_kind = 1;
        pause_timer = 70;
        sfx_start(4);
        game_state = 4;
        draw_scene();
        draw_msg();
        return;
    }
    if (phase && (phase_timer <= 0 ||
                  (ammo <= 0 && !bomb_state))) {
        mission_done();
        return;
    }
}

static void update_pause(void)
{
    sfx_tick();
    pause_timer--;
    if (pause_timer <= 0) {
        if (msg_kind == 1)
            start_phase(1);
        else
            start_phase(0);
    }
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
    hi_score = 0;
    score = 0;
    hull = 100;
    mission = 1;
    phase = 0;
    game_state = 0;
    control_joystick_mode = 0;
    prev_fire = 0;
    rng_state = 0x5EED;
    init_stars();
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
        int input, fire_any, fire_edge;
        static int prev_any;
        if (game_state != 1 && game_state != 4)
            poll_input();
        input = read_input();
        fire_any = input_fire_key || input_fire_joy;
        fire_edge = fire_any && !prev_any;
        prev_any = fire_any;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 2;
                draw_help();
            } else if (ev_char == '0' || ev_char == 'M' ||
                       ev_char == '\\') {
                control_joystick_mode = 0;
                prev_fire = 1;
                new_game();
            } else if (fire_edge && input_fire_joy) {
                control_joystick_mode = 1;
                prev_fire = 1;
                new_game();
            }
        } else if (game_state == 2) {
            if (fire_edge || ev_char == '0') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 1) {
            update_game(input);
        } else if (game_state == 4) {
            update_pause();
        } else if (game_state == 3) {
            if (fire_edge || ev_char == '0') {
                game_state = 0;
                draw_title();
            }
        }
        frame_wait();
    }
    return 0;
}
