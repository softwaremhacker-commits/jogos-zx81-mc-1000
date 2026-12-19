/*
 * ARTIST MC-1000 - conversao para o CCE MC-1000
 * ---------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do Artist
 * (J.K. Greye Software, Sinclair ZX81 16K, 1981, terceiro
 * programa da Games Tape 2, com Starfighter e Pyramid):
 * programa de desenho em que se desenha com um cursor
 * movido pelas mesmas teclas de 1 a 9 do Starfighter
 * (etiqueta de comandos compartilhada), o desenho pode
 * ser guardado em uma de 10 memorias para recuperar
 * depois e, no original, copiado para a impressora
 * Sinclair. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som original foi copiado; ferramentas,
 * cores e sons sao originais, feitos para o hardware do
 * MC-1000. A copia para impressora nao e reproduzida
 * (sem impressora Sinclair no MC-1000); em troca ha
 * ferramentas que o original nao tinha (linha, retangulo,
 * circulo, preenchimento, pincel, desfazer), declaradas
 * no README.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 13 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-12: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental. Tres versoes do mesmo
 * fonte: CG6 colorida (principal, 128x192, 4 cores CSS=0,
 * porta $80=$98: fundo azul, tintas verde/amarela/
 * vermelha), fiel monocromatica RG6/HGR (-DMONO, 256x192,
 * preto sobre branco, $80=$9E, como no ZX81; as tres
 * tintas viram preto cheio/metade de cima/metade de baixo) e blocos
 * SG6 (-DSG6, 64x48 elementos, $80=$60, letras de bloco;
 * A/S global, sem misturar texto com blocos; EMU1000 nao
 * renderiza SG6). Tela de desenho de 38x30 celulas nas
 * tres versoes; as 10 memorias guardam a tela empacotada
 * a 2 bits por celula (285 bytes cada), para caber nos
 * 16 KB de fabrica: BSS abaixo de $4000 (ver README).
 * Sem soma de comparacoes booleanas (o sccz80 miscompila
 * esse padrao).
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
#define C_FRAME   0
#define C_CURSOR  3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_FRAME   0
#define C_CURSOR  0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_FRAME   0
#define C_CURSOR  3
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


/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned char font[41][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {0,2,0,2,0}, {1,1,2,4,4},
    {1,2,2,2,1},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-:?/";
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
    int r, col, px, py;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        py = y;
        for (r = 0; r < 5; r++) {
            px = x;
            for (col = 0; col < 3; col++) {
                if (g[r] & (4 >> col)) {
#ifdef SG6
                    sg_plot_el(px, py, c);
#elif defined(MONO)
                    rect_raw(px, py, scale, scale, c ? 3 : 0);
#else
                    rect_raw(px, py, scale, scale, c);
#endif
                }
                px += scale;
            }
            py += scale;
        }
        x += scale << 2;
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

/* Entrada do Artist: no teclado, as teclas de 1 a 9 movem
 * o cursor nas oito direcoes (7 8 9 em cima, 4 e 6 nos
 * lados, 1 2 3 embaixo), como no original, que usava a
 * mesma etiqueta de comandos do Starfighter; 5 carimba a
 * caneta no lugar e 0/espaco alterna caneta abaixada/
 * erguida. Q/A/O/P tambem movem. No joystick, direcoes
 * movem e fogo alterna a caneta (as teclas de ferramenta
 * continuam valendo). Quem comeca escolhe o modo: 0/espaco
 * = teclado, fogo = joystick (a tecla 9 divide a linha do
 * fogo, por isso nao comeca). Digitos 0-7 ficam na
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
    /* teclado: Q sobe, A desce, O/P lados, espaco fogo */
    if (y1 & 0x04) input |= MOVE_UP;       /* Q */
    if (y1 & 0x01) input |= MOVE_DOWN;     /* A */
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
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
    if (digit_down(5)) input |= 32;        /* carimba a caneta */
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
    {
        int i;
        ay_write(7, AY_MIXER);
        for (i = 0; i < 3; i++)
            ay_tone(i, 0, 0);
        ay_noise(16, 0);
    }
    sfx_timer = 0;
}

/* 1 laser 2 explosao 3 fuga/impacto 4 replay 5 fim */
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

/* ---------------- o programa de desenho -------------------------
 * Tela de 38x30 celulas. Cada celula vale 0 (fundo) ou 1, 2
 * e 3 (as tres tintas). A tela corrente, a copia de desfazer
 * e as 10 memorias do original ficam empacotadas a 2 bits
 * por celula: 38*30/4 = 285 bytes cada, 3600 bytes no total,
 * para caber nos 16 KB. Caneta em tres modos: erguida (so
 * move), desenhando (D) e apagando (E); 0/espaco/fogo
 * alterna desenhando/erguida. Ferramentas desta conversao:
 * cor (C), pincel 1-3 (B), linha (L), retangulo (R), circulo
 * (K), preenchimento (F), inverter tintas (N), limpar (X
 * duas vezes) e desfazer (U). Guardar (S) e recuperar (G)
 * pedem em seguida o numero da memoria, de 0 a 9. */
#define CW 38
#define CH 30
#define PACKED 285

/* estados: 0 titulo 1 desenhando 2 ajuda 3 ajuda da tela */
int game_state;
int cursor_x, cursor_y;
int pen_mode;                 /* 0 erguida 1 desenha 2 apaga */
int ink;                      /* tinta corrente, 1 a 3 */
int brush;                    /* pincel, 1 a 3 */
int score;                    /* celulas com tinta na tela */
int mem_mask;                 /* bit n = memoria n ocupada */
int mem_count;
int pending_op;               /* 0 nada 1 guardar 2 recuperar */
int tool_mode;                /* 0 nada 1 linha 2 retang. 3 circulo 4 limpar */
int anchor_x, anchor_y;

static unsigned char canvas[PACKED];
static unsigned char undo_buf[PACKED];
static unsigned char memories[10][PACKED];
static int undo_valid;
static int prev_fire, prev_stamp, move_timer;
static int cursor_shown, blink_timer;
static int hud_dirty;

static int cell_get_buf(const unsigned char *buf, int x, int y);
static void cell_set_buf(unsigned char *buf, int x, int y, int v);
#asm
_cell_get_buf:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    ld e,l
    ld d,h
    add hl,hl
    add hl,hl
    add hl,de
    ld a,(ix+6)
    ld e,a
    ld d,0
    add hl,de
    ld a,l
    and 3
    add a,a
    ld c,a
    srl h
    rr l
    srl h
    rr l
    ld e,(ix+8)
    ld d,(ix+9)
    add hl,de
    ld a,(hl)
    ld b,c
    inc b
cgb_sh:
    dec b
    jr z,cgb_done
    srl a
    jr cgb_sh
cgb_done:
    and 3
    ld l,a
    ld h,0
    pop ix
    ret
_cell_set_buf:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+6)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    ld e,l
    ld d,h
    add hl,hl
    add hl,hl
    add hl,de
    ld a,(ix+8)
    ld e,a
    ld d,0
    add hl,de
    ld a,l
    and 3
    add a,a
    ld c,a
    ld a,3
    ld b,c
    inc b
csb_m:
    dec b
    jr z,csb_md
    add a,a
    jr csb_m
csb_md:
    ld d,a
    ld a,(ix+4)
    and 3
    ld b,c
    inc b
csb_v:
    dec b
    jr z,csb_vd
    add a,a
    jr csb_v
csb_vd:
    ld e,a
    srl h
    rr l
    srl h
    rr l
    push de
    ld e,(ix+10)
    ld d,(ix+11)
    add hl,de
    pop de
    ld a,d
    cpl
    and (hl)
    or e
    ld (hl),a
    pop ix
    ret
#endasm

#define cell_get(x, y) cell_get_buf(canvas, (x), (y))
#define cell_set(x, y, v) cell_set_buf(canvas, (x), (y), (v))

static void mirror_score(void)
{
    int v = score;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    *(volatile unsigned char *)0x0124 = (unsigned char)mem_count;
}

static int count_cells(void)
{
    int i, n = 0;
    unsigned char b;
    for (i = 0; i < PACKED; i++) {
        b = canvas[i];
        while (b) {
            if (b & 3)
                n++;
            b >>= 2;
        }
    }
    return n;
}

static void recount(void)
{
    score = count_cells();
    mirror_score();
}

static void snapshot_undo(void)
{
    memcpy(undo_buf, canvas, PACKED);
    undo_valid = 1;
}

/* ---------------- desenho das celulas -------------------------- */

static unsigned char ink_color(int v)
{
#if defined(SG6)
    static const unsigned char colors[4] = {C_BG, 0, 1, 3};
#elif defined(MONO)
    static const unsigned char colors[4] = {C_BG, 0, 0, 0};
#else
    static const unsigned char colors[4] = {C_BG, 0, 1, 3};
#endif
    return colors[v];
}

#ifndef SG6
static void raw_rect(int x, int y, int w, int h, unsigned char c)
{
#ifdef MONO
    rect_raw(x, y, w, h, c ? 3 : 0);
#else
    rect_raw(x, y, w, h, c);
#endif
}
#endif

static void draw_cell(int x, int y)
{
    int v = cell_get(x, y);
#ifdef SG6
    sg_plot_el(13 + x, 10 + y, ink_color(v));
#elif defined(MONO)
    /* fiel: tinta 1 cheia, 2 metade de cima, 3 metade de baixo */
    if (v == 2 || v == 3) {
        raw_rect(26 + x * 2, 36 + y * 4, 2, 2, v == 2 ? 0 : C_BG);
        raw_rect(26 + x * 2, 38 + y * 4, 2, 2, v == 2 ? C_BG : 0);
    } else {
        raw_rect(26 + x * 2, 36 + y * 4, 2, 4, ink_color(v));
    }
#else
    raw_rect(26 + x * 2, 36 + y * 4, 2, 4, ink_color(v));
#endif
}

static void draw_cells_around(int cx, int cy)
{
    int x, y;
    for (y = cy - 1; y <= cy + 1; y++)
        for (x = cx - 1; x <= cx + 1; x++)
            if (x >= 0 && x < CW && y >= 0 && y < CH)
                draw_cell(x, y);
}

static void draw_cursor(void)
{
#ifdef SG6
    sg_plot_el(13 + cursor_x, 10 + cursor_y, C_CURSOR);
#else
    int x = 26 + cursor_x * 2;
    int y = 36 + cursor_y * 4;
    raw_rect(x - 2, y - 1, 6, 1, C_CURSOR);
    raw_rect(x - 2, y + 4, 6, 1, C_CURSOR);
    raw_rect(x - 2, y - 1, 1, 6, C_CURSOR);
    raw_rect(x + 3, y - 1, 1, 6, C_CURSOR);
#endif
    cursor_shown = 1;
}

static void erase_cursor(void)
{
    if (cursor_shown)
        draw_cells_around(cursor_x, cursor_y);
    cursor_shown = 0;
}

static void draw_frame(void)
{
#ifdef SG6
    int i;
    for (i = 0; i < CW + 2; i++) {
        sg_plot_el(12 + i, 9, C_FRAME);
        sg_plot_el(12 + i, 40, C_FRAME);
    }
    for (i = 0; i < CH + 2; i++) {
        sg_plot_el(12, 9 + i, C_FRAME);
        sg_plot_el(51, 9 + i, C_FRAME);
    }
#else
    raw_rect(23, 33, 82, 2, C_FRAME);
    raw_rect(23, 157, 82, 2, C_FRAME);
    raw_rect(23, 33, 2, 126, C_FRAME);
    raw_rect(103, 33, 2, 126, C_FRAME);
#endif
}

static const char *pen_name(void)
{
    static const char *const names[3] = {"MOVE", "DESENHA", "APAGA"};
    return names[pen_mode];
}

static void draw_digit(int x, int y, int v, unsigned char c)
{
    char buf[2];
    buf[0] = (char)('0' + v % 10);
    buf[1] = 0;
    draw_text_xy(x, y, buf, c, 1);
}

/* redesenho leve: so placar e coordenadas (movimento e traco
 * nao redesenham o HUD inteiro, que e caro em rects) */
static void draw_hud_digits(void)
{
#ifndef SG6
    static const unsigned char xs[8] =
        {18, 22, 26, 30, 74, 78, 90, 94};
    int vals[8];
    int i;
    vals[0] = score / 1000;
    vals[1] = score / 100;
    vals[2] = score / 10;
    vals[3] = score;
    vals[4] = cursor_x / 10;
    vals[5] = cursor_x;
    vals[6] = cursor_y / 10;
    vals[7] = cursor_y;
    raw_rect(18, 12, 16, 5, C_BG);
    raw_rect(74, 12, 8, 5, C_BG);
    raw_rect(90, 12, 8, 5, C_BG);
    for (i = 0; i < 8; i++)
        draw_digit(xs[i], 12, vals[i], C_TXT);
#endif
    hud_dirty = 0;
}

static void draw_hud(void)
{
#ifdef SG6
    rect(0, 0, 128, 36, C_BG);
    rect(0, 172, 128, 20, C_BG);
    draw_text_xy(0, 0, "ARTIST", C_TXT, 1);
    draw_text_xy(28, 0, pen_name(), C_TXT, 1);
    draw_text_xy(0, 43, "COR  PIN  MEM", C_TXT, 1);
    draw_digit(12, 43, ink, C_TXT);
    draw_digit(32, 43, brush, C_TXT);
    draw_digit(52, 43, mem_count, C_TXT);
    {
        static const char *const prompts[5] = {
            0, "GUARDAR 0-9", "PEGAR 0-9", "FORMA: MOVA",
            "X LIMPA MESMO"
        };
        int kind = pending_op ? pending_op :
                   tool_mode == 4 ? 4 : tool_mode ? 3 : 0;
        if (kind)
            draw_text_xy(0, 6, prompts[kind], C_CURSOR, 1);
    }
#else
    raw_rect(0, 0, 128, 32, C_BG);
    draw_text_xy(2, 2, "ARTIST         COR  PIN", C_TXT, 1);
    draw_text_xy(30, 2, pen_name(), C_TXT, 1);
    draw_digit(74, 2, ink, C_TXT);
    draw_digit(94, 2, brush, C_TXT);
    draw_text_xy(2, 12, "CEL      MEM /10 X   Y", C_TXT, 1);
    draw_digit(50, 12, mem_count, C_TXT);
    draw_hud_digits();
    {
        static const char *const prompts[7] = {
            "D DESENHA E APAGA H AJUDA",
            "GUARDAR EM QUAL? 0-9", "PEGAR DE QUAL? 0-9",
            "LINHA: MOVA E L", "RETANGULO: MOVA E R",
            "CIRCULO: MOVA E K", "X DE NOVO LIMPA"
        };
        int kind = pending_op ? pending_op :
                   tool_mode ? 2 + tool_mode : 0;
        draw_text_xy(2, 22, prompts[kind],
                     kind ? C_CURSOR : C_TXT, 1);
    }
#endif
    hud_dirty = 0;
}

static void draw_canvas_all(void)
{
    int x, y;
    clear_screen();
    draw_frame();
    for (y = 0; y < CH; y++)
        for (x = 0; x < CW; x++)
            if (cell_get(x, y))
                draw_cell(x, y);
    draw_hud();
#ifndef SG6
    draw_text_xy(2, 174, "S GUARDA G PEGA U DESFAZ",
                 C_TXT, 1);
#endif
    cursor_shown = 0;
    draw_cursor();
}

static void draw_lines(const char *const *lines, int n)
{
    int i;
    clear_screen();
    for (i = 0; i < n; i++)
        if (lines[i])
            draw_line(i, lines[i], C_TXT);
}

static void draw_title(void)
{
    static const char *const lines[] = {
        "ARTIST", "ZX81 1981", 0, "DESENHE COM O", "CURSOR",
        "10 MEMORIAS", 0, "1 A 9 MOVE", "D DESENHA",
        "E APAGA M MOVE", "H AJUDA", "0 OU FOGO ABRE"
    };
    draw_lines(lines, 12);
}

static void draw_help(void)
{
    static const char *const lines[] = {
        "AJUDA", 0, "1-9 QAOP MOVE", "0 CANETA 5 PINCA",
        "C COR B PINCEL", "L LINHA R RETANG", "K CIRC F ENCHE",
        "S GUARDA G PEGA", "U DESFAZ N INVERTE",
        "X X LIMPA TELA", "M OU FOGO VOLTA"
    };
    draw_lines(lines, 11);
}

/* ---------------- ferramentas ---------------------------------- */

static void stamp_at(int cx, int cy, int v)
{
    int x, y, old;
    int x0 = cx - (brush - 1) / 2;
    int y0 = cy - (brush - 1) / 2;
    for (y = y0; y < y0 + brush; y++)
        for (x = x0; x < x0 + brush; x++) {
            if (x < 0 || x >= CW || y < 0 || y >= CH)
                continue;
            old = cell_get(x, y);
            if (old == v)
                continue;
            cell_set(x, y, v);
            draw_cell(x, y);
            if (v && !old) {
                score++;
            } else if (!v && old) {
                score--;
            }
        }
    mirror_score();
    if (hud_dirty < 1)
        hud_dirty = 1;
}

static void stamp_pen(void)
{
    if (pen_mode == 1)
        stamp_at(cursor_x, cursor_y, ink);
    else if (pen_mode == 2)
        stamp_at(cursor_x, cursor_y, 0);
    else
        stamp_at(cursor_x, cursor_y, ink);   /* 5 carimba */
}

static void set_pen(int mode)
{
    if (pen_mode == mode)
        return;
    if (mode != 0)
        snapshot_undo();        /* U desfaz o traco inteiro */
    pen_mode = mode;
    hud_dirty = 2;
    sfx_start(1);
    if (mode != 0)
        stamp_pen();
}

static void plot_cell_ink(int x, int y)
{
    int saved = brush;
    brush = 1;
    stamp_at(x, y, ink);
    brush = saved;
}

static void draw_line_cells(int x0, int y0, int x1, int y1)
{
    int dx = x1 - x0, dy = y1 - y0;
    int sx = 1, sy = 1, err, e2;
    if (dx < 0) { dx = -dx; sx = -1; }
    if (dy < 0) { dy = -dy; sy = -1; }
    err = dx - dy;
    for (;;) {
        plot_cell_ink(x0, y0);
        if (x0 == x1 && y0 == y1)
            break;
        e2 = err * 2;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 < dx)  { err += dx; y0 += sy; }
    }
}

static int isqrt_int(int v)
{
    int r = 0;
    while ((r + 1) * (r + 1) <= v)
        r++;
    return r;
}

static void finish_tool(void)
{
    int x, y, r, dx, dy;
    snapshot_undo();
    if (tool_mode == 1) {
        draw_line_cells(anchor_x, anchor_y, cursor_x, cursor_y);
    } else if (tool_mode == 2) {
        int x0 = anchor_x < cursor_x ? anchor_x : cursor_x;
        int x1 = anchor_x < cursor_x ? cursor_x : anchor_x;
        int y0 = anchor_y < cursor_y ? anchor_y : cursor_y;
        int y1 = anchor_y < cursor_y ? cursor_y : anchor_y;
        for (x = x0; x <= x1; x++) {
            plot_cell_ink(x, y0);
            plot_cell_ink(x, y1);
        }
        for (y = y0; y <= y1; y++) {
            plot_cell_ink(x0, y);
            plot_cell_ink(x1, y);
        }
    } else if (tool_mode == 3) {
        dx = cursor_x - anchor_x;
        dy = cursor_y - anchor_y;
        r = isqrt_int(dx * dx + dy * dy);
        if (r < 1) r = 1;
        for (y = anchor_y - r; y <= anchor_y + r; y++)
            for (x = anchor_x - r; x <= anchor_x + r; x++) {
                int d2;
                dx = x - anchor_x;
                dy = y - anchor_y;
                d2 = dx * dx + dy * dy;
                if (d2 >= r * r && d2 < (r + 1) * (r + 1))
                    plot_cell_ink(x, y);
            }
    }
    tool_mode = 0;
    recount();
    hud_dirty = 2;
    sfx_start(4);
}

static void flood_fill(void)
{
    int target = cell_get(cursor_x, cursor_y);
    int sentinel = 0;
    int x, y, changed, pass;
    int x0, x1, y0, y1, sx0, sx1, sy0, sy1;
    if (target == ink) {
        sfx_start(5);
        return;
    }
    snapshot_undo();
    /* marca a regiao com um valor sentinela (nem alvo nem
     * tinta) por varreduras alternadas ida/volta, sem pilha,
     * so dentro da caixa envolvente da regiao, e no fim
     * troca a sentinela pela tinta */
    while (sentinel == target || sentinel == ink)
        sentinel++;
    cell_set(cursor_x, cursor_y, sentinel);
    x0 = x1 = cursor_x;
    y0 = y1 = cursor_y;
    for (pass = 0; pass < CW + CH; pass++) {
        changed = 0;
        sx0 = x0 > 0 ? x0 - 1 : 0;
        sx1 = x1 < CW - 1 ? x1 + 1 : CW - 1;
        sy0 = y0 > 0 ? y0 - 1 : 0;
        sy1 = y1 < CH - 1 ? y1 + 1 : CH - 1;
        for (y = sy0; y <= sy1; y++)
            for (x = sx0; x <= sx1; x++) {
                int cx = (pass & 1) ? sx0 + sx1 - x : x;
                int cy = (pass & 1) ? sy0 + sy1 - y : y;
                if (cell_get(cx, cy) != target)
                    continue;
                if ((cx > 0 && cell_get(cx - 1, cy) == sentinel) ||
                    (cx < CW - 1 &&
                     cell_get(cx + 1, cy) == sentinel) ||
                    (cy > 0 && cell_get(cx, cy - 1) == sentinel) ||
                    (cy < CH - 1 &&
                     cell_get(cx, cy + 1) == sentinel)) {
                    cell_set(cx, cy, sentinel);
                    if (cx < x0) x0 = cx;
                    if (cx > x1) x1 = cx;
                    if (cy < y0) y0 = cy;
                    if (cy > y1) y1 = cy;
                    changed = 1;
                }
            }
        if (!changed)
            break;
    }
    for (y = y0; y <= y1; y++)
        for (x = x0; x <= x1; x++)
            if (cell_get(x, y) == sentinel)
                cell_set(x, y, ink);
    recount();
    draw_canvas_all();
    sfx_start(4);
}

static void invert_canvas(void)
{
    int i;
    unsigned char b, t;
    snapshot_undo();
    for (i = 0; i < PACKED; i++) {
        b = canvas[i];
        t = b & 0x55;
        canvas[i] = (unsigned char)
            ((~t & 0x55) | ((((b >> 1) & 0x55) ^ t) << 1 & 0xAA));
    }
    recount();
    draw_canvas_all();
    sfx_start(4);
}

static void clear_canvas(void)
{
    snapshot_undo();
    memset(canvas, 0, PACKED);
    tool_mode = 0;
    recount();
    draw_canvas_all();
    sfx_start(3);
}

static void do_undo(void)
{
    int i;
    unsigned char t;
    if (!undo_valid) {
        sfx_start(5);
        return;
    }
    for (i = 0; i < PACKED; i++) {
        t = canvas[i];
        canvas[i] = undo_buf[i];
        undo_buf[i] = t;
    }
    recount();
    draw_canvas_all();
    sfx_start(2);
}

static void store_memory(int slot)
{
    memcpy(memories[slot], canvas, PACKED);
    if (!(mem_mask & (1 << slot))) {
        mem_mask |= (1 << slot);
        mem_count++;
    }
    mirror_score();
    hud_dirty = 2;
    sfx_start(2);
}

static void recall_memory(int slot)
{
    if (!(mem_mask & (1 << slot))) {
        sfx_start(5);           /* memoria vazia: nao apaga */
        hud_dirty = 2;
        return;
    }
    snapshot_undo();
    memcpy(canvas, memories[slot], PACKED);
    recount();
    draw_canvas_all();
    sfx_start(3);
}

static void new_canvas(void)
{
    memset(canvas, 0, PACKED);
    memset(memories, 0, sizeof(memories));
    undo_valid = 0;
    cursor_x = CW / 2;
    cursor_y = CH / 2;
    pen_mode = 0;
    ink = 3;
    brush = 1;
    score = 0;
    mem_mask = 0;
    mem_count = 0;
    pending_op = 0;
    tool_mode = 0;
    prev_fire = 1;
    prev_stamp = 1;
    move_timer = 0;
    blink_timer = 0;
    mirror_score();
    game_state = 1;
    draw_canvas_all();
}

/* ---------------- atualizacao ---------------------------------- */

static void handle_key(int ch)
{
    if (pending_op) {
        if (ch >= '0' && ch <= '9') {
            int slot = ch - '0';
            int op = pending_op;
            pending_op = 0;
            move_timer = 12;    /* o digito nao move o cursor */
            prev_fire = 1;      /* nem alterna a caneta */
            prev_stamp = 1;     /* nem carimba (slot 5) */
            if (op == 1)
                store_memory(slot);
            else
                recall_memory(slot);
            hud_dirty = 2;
        } else if (ch) {
            pending_op = 0;     /* outra tecla cancela */
            hud_dirty = 2;
        }
        return;
    }
    if (ch != 'X' && tool_mode == 4)
        tool_mode = 0;
    if (ch == '[') {            /* ENTER alterna a caneta */
        if (pen_mode == 1)
            set_pen(0);
        else
            set_pen(1);
    } else if (ch == 'D') {
        set_pen(1);
    } else if (ch == 'E') {
        set_pen(2);
    } else if (ch == 'M' || ch == 'V') {
        set_pen(0);
    } else if (ch == 'C') {
        ink++;
        if (ink > 3) ink = 1;
        hud_dirty = 2;
        sfx_start(1);
    } else if (ch == 'B') {
        brush++;
        if (brush > 3) brush = 1;
        hud_dirty = 2;
        sfx_start(1);
    } else if (ch == 'L' || ch == 'R' || ch == 'K') {
        int tool = ch == 'L' ? 1 : ch == 'R' ? 2 : 3;
        if (tool_mode == tool) {
            finish_tool();
        } else {
            tool_mode = tool;
            anchor_x = cursor_x;
            anchor_y = cursor_y;
            hud_dirty = 2;
            sfx_start(1);
        }
    } else if (ch == 'F') {
        flood_fill();
    } else if (ch == 'N') {   /* iNverte (I e o joystick) */
        invert_canvas();
    } else if (ch == 'U' || ch == ']') {
        do_undo();
    } else if (ch == 'X') {
        if (tool_mode == 4)
            clear_canvas();
        else {
            tool_mode = 4;
            hud_dirty = 2;
            sfx_start(5);
        }
    } else if (ch == 'S') {
        pending_op = 1;
        hud_dirty = 2;
        sfx_start(1);
    } else if (ch == 'G') {
        pending_op = 2;
        hud_dirty = 2;
        sfx_start(1);
    } else if (ch == 'H') {
        game_state = 3;
        draw_help();
    }
}

static void update_canvas(int input)
{
    int dx = 0, dy = 0, fire, stamp;
    sfx_tick();
    if (ev_char)
        handle_key(ev_char);
    if (game_state != 1)
        return;                 /* ajuda abriu */
    fire = (input & MOVE_FIRE) != 0;
    if (fire && !prev_fire && !pending_op) {
        if (pen_mode == 1)
            set_pen(0);
        else
            set_pen(1);
    }
    prev_fire = fire;
    stamp = (input & 32) != 0;
    if (stamp && !prev_stamp && !pending_op)
        stamp_pen();
    prev_stamp = stamp;
    if (input & MOVE_LEFT) dx = -1;
    if (input & MOVE_RIGHT) dx = 1;
    if (input & MOVE_UP) dy = -1;
    if (input & MOVE_DOWN) dy = 1;
    if ((dx || dy) && !pending_op) {
        if (move_timer > 0) {
            move_timer--;
        } else {
            int nx = cursor_x + dx;
            int ny = cursor_y + dy;
            if (nx < 0) nx = 0;
            if (nx >= CW) nx = CW - 1;
            if (ny < 0) ny = 0;
            if (ny >= CH) ny = CH - 1;
            if (nx != cursor_x || ny != cursor_y) {
                erase_cursor();
                cursor_x = nx;
                cursor_y = ny;
                if (pen_mode != 0)
                    stamp_pen();
                draw_cursor();
                blink_timer = 0;
                if (hud_dirty < 1)
                    hud_dirty = 1;
            }
            move_timer = 2;     /* ~10 celulas por segundo */
        }
    } else {
        if (move_timer > 0 && pending_op)
            move_timer--;
        else if (!dx && !dy)
            move_timer = 0;
    }
    blink_timer++;
    if (blink_timer >= 16) {
        blink_timer = 0;
        if (cursor_shown)
            erase_cursor();
        else
            draw_cursor();
    }
    if (hud_dirty == 2)
        draw_hud();
    else if (hud_dirty == 1 && blink_timer == 0)
        draw_hud_digits();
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
    game_state = 0;
    score = 0;
    mem_count = 0;
    pen_mode = 0;
    ink = 3;
    brush = 1;
    cursor_x = CW / 2;
    cursor_y = CH / 2;
    control_joystick_mode = 0;
    prev_fire = 0;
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
        poll_input();
        input = read_input();
        fire_any = input_fire_key || input_fire_joy;
        fire_edge = fire_any && !prev_any;
        prev_any = fire_any;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 2;
                draw_help();
            } else if (ev_char == '0' || ev_char == '\\') {
                control_joystick_mode = 0;
                new_canvas();
            } else if (fire_edge && input_fire_joy) {
                control_joystick_mode = 1;
                new_canvas();
            }
        } else if (game_state >= 2) {
            if (fire_edge || ev_char == 'M' || ev_char == '0') {
                if (game_state == 3) {
                    game_state = 1;
                    prev_fire = 1;
                    draw_canvas_all();
                } else {
                    game_state = 0;
                    draw_title();
                }
            }
        } else if (game_state == 1) {
            update_canvas(input);
        }
        frame_wait();
    }
    return 0;
}
