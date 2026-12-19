/*
 * REVERSI ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ----------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do Reversi
 * para Sinclair ZX81 16K (Sinclair Research, 1982, Mine
 * of Information: tabuleiro 8x8 com coordenadas A-H na
 * horizontal e 1-8 na vertical, tabela de pontos e nove
 * niveis de jogo). Regras publicas do Reversi/Othello:
 * quatro discos centrais, pretas (lado 0) comecam, lance
 * so vale se prender um ou mais discos do adversario em
 * linha reta (horizontal, vertical ou diagonal) entre o
 * disco novo e outro disco proprio, virando todos os
 * presos; sem lance legal, passa a vez; sem lance dos
 * dois lados (ou tabuleiro cheio), vence quem tiver
 * mais discos. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado; desenhos, sons
 * e o adversario (negamax com poda alfa-beta, tabela
 * posicional e mobilidade na raiz) sao originais, feitos para o
 * hardware do MC-1000. Adaptacoes declaradas no README
 * (cursor com lances legais marcados no lugar de digitar
 * coordenadas, tres niveis no lugar dos nove, modos 2
 * jogadores e demonstracao).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 16 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-15: modo de jogo do MC-1000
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
#define C_BOARD   0
#define C_GRID    4
#define C_P0      3
#define C_P0_IN   1
#define C_P1      1
#define C_P1_IN   3
#define C_CURSOR  1
#define C_HINT    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_BOARD   1
#define C_GRID    0
#define C_P0      1
#define C_P0_IN   0
#define C_P1      0
#define C_P1_IN   1
#define C_CURSOR  0
#define C_HINT    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_BOARD   0
#define C_GRID    2
#define C_P0      3
#define C_P0_IN   1
#define C_P1      1
#define C_P1_IN   3
#define C_CURSOR  1
#define C_HINT    3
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
 * Reversi/Othello 8x8. Casas 0..63 (linha*8+coluna, linha
 * 0 no topo, coordenadas A-H e 1-8 como no original).
 * Discos: 0 vazio, 1 lado 0 (pretas, comeca), 2 lado 1
 * (brancas). Lance so vale prendendo discos do adversario
 * em linha reta entre o disco novo e outro proprio; todos
 * os presos viram. Sem lance legal passa a vez; sem lance
 * dos dois lados vence quem tiver mais discos (empate se
 * igual). Adversario: negamax com poda alfa-beta, tabela
 * posicional (cantos valem muito, casas ao lado do canto
 * vazio sao ruins), mobilidade na raiz e discos no
 * fim; profundidade por nivel 2/4/6 e busca exata com ate
 * 8 casas vazias nos niveis 2-3; no nivel facil ele as
 * vezes joga um lance legal qualquer. */
int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
int mode;                       /* 1 contra CPU 2 dois jog 3 demo */
int level;                      /* 1 facil 2 normal 3 forte */
unsigned char board[64];
int turn;                       /* lado da vez: 0 ou 1 */
int cursor;                     /* casa do cursor 0..63 */
int moves_done, illegal, games, winner;  /* winner 2 = empate */
int pieces_left[2];             /* discos de cada lado */
int last_to, last_flips;
int passes, pass_side;          /* pass_side: quem passou, -1 nao */
int score, hi_score;
static unsigned int rng_state;
static int cpu_delay;
static int eval0;               /* avaliacao posicional p/ lado 0 */
static int cnt[2];

static unsigned int rng_next(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return rng_state >> 8;
}

static const signed char wtab[64] = {
    120,-20, 20,  5,  5, 20,-20,120,
    -20,-40, -5, -5, -5, -5,-40,-20,
     20, -5, 15,  3,  3, 15, -5, 20,
      5, -5,  3,  3,  3,  3, -5,  5,
      5, -5,  3,  3,  3,  3, -5,  5,
     20, -5, 15,  3,  3, 15, -5, 20,
    -20,-40, -5, -5, -5, -5,-40,-20,
    120,-20, 20,  5,  5, 20,-20,120
};
static const signed char dir_r[8] = {-1,-1,-1,0,0,1,1,1};
static const signed char dir_c[8] = {-1,0,1,-1,1,-1,0,1};

/* quantos discos virariam se side jogasse em sq (0 = ilegal) */
static int flips_count(int sq, int side)
{
    int r = sq >> 3, c = sq & 7, d, total = 0;
    int mine = side + 1, opp = 2 - side;
    if (board[sq])
        return 0;
    for (d = 0; d < 8; d++) {
        int rr = r + dir_r[d], cc = c + dir_c[d], n = 0;
        while (rr >= 0 && rr < 8 && cc >= 0 && cc < 8
               && board[rr * 8 + cc] == opp) {
            n++;
            rr += dir_r[d];
            cc += dir_c[d];
        }
        if (n > 0 && rr >= 0 && rr < 8 && cc >= 0 && cc < 8
            && board[rr * 8 + cc] == mine)
            total += n;
    }
    return total;
}

#define MAXPLY 16
#define MAXMOVES 32
static unsigned char mv_list[MAXPLY][MAXMOVES];
static unsigned char flip_list[MAXPLY][MAXMOVES];
static int flip_n[MAXPLY];
static unsigned char cand_mark[64];
static int cand_stamp;

/* lances legais de side em mv_list[ply], melhores casas
 * primeiro (ordena pela tabela posicional). So testa casas
 * vazias vizinhas de disco do adversario (candidatas): varrer
 * as 64 casas em todo no da busca era lento demais. */
static int gen_moves(int ply, int side)
{
    int sq, n = 0, i, j, d;
    int opp = 2 - side;
    if (++cand_stamp > 250) {
        int i;
        for (i = 0; i < 64; i++)
            cand_mark[i] = 0;
        cand_stamp = 1;
    }
    for (sq = 0; sq < 64; sq++) {
        int r, c;
        if (board[sq] != opp)
            continue;
        r = sq >> 3;
        c = sq & 7;
        for (d = 0; d < 8; d++) {
            int rr = r + dir_r[d], cc = c + dir_c[d], t;
            if (rr < 0 || rr > 7 || cc < 0 || cc > 7)
                continue;
            t = rr * 8 + cc;
            if (board[t] || cand_mark[t] == cand_stamp)
                continue;
            cand_mark[t] = cand_stamp;
            if (n < MAXMOVES && flips_count(t, side) > 0)
                mv_list[ply][n++] = (unsigned char)t;
        }
    }
    for (i = 1; i < n; i++) {
        unsigned char v = mv_list[ply][i];
        j = i - 1;
        while (j >= 0 && wtab[mv_list[ply][j]] < wtab[v]) {
            mv_list[ply][j + 1] = mv_list[ply][j];
            j--;
        }
        mv_list[ply][j + 1] = v;
    }
    return n;
}

static int count_moves(int side)
{
    return gen_moves(MAXPLY - 1, side);
}

/* joga sq para side virando os presos; guarda os virados em
 * flip_list[ply] p/ desfazer e atualiza eval0/cnt */
static int apply_at(int ply, int sq, int side)
{
    int r = sq >> 3, c = sq & 7, d, sign = side == 0 ? 1 : -1;
    int mine = side + 1, opp = 2 - side, n = 0;
    board[sq] = (unsigned char)mine;
    eval0 += sign * wtab[sq];
    cnt[side]++;
    for (d = 0; d < 8; d++) {
        int rr = r + dir_r[d], cc = c + dir_c[d], k = 0;
        while (rr >= 0 && rr < 8 && cc >= 0 && cc < 8
               && board[rr * 8 + cc] == opp) {
            k++;
            rr += dir_r[d];
            cc += dir_c[d];
        }
        if (k > 0 && rr >= 0 && rr < 8 && cc >= 0 && cc < 8
            && board[rr * 8 + cc] == mine) {
            int r2 = r + dir_r[d], c2 = c + dir_c[d], i;
            for (i = 0; i < k; i++) {
                int s2 = r2 * 8 + c2;
                board[s2] = (unsigned char)mine;
                flip_list[ply][n++] = (unsigned char)s2;
                eval0 += sign * 2 * wtab[s2];
                cnt[side]++;
                cnt[1 - side]--;
                r2 += dir_r[d];
                c2 += dir_c[d];
            }
        }
    }
    flip_n[ply] = n;
    return n;
}

static void undo_at(int ply, int sq, int side)
{
    int sign = side == 0 ? 1 : -1, i;
    board[sq] = 0;
    eval0 -= sign * wtab[sq];
    cnt[side]--;
    for (i = 0; i < flip_n[ply]; i++) {
        int s2 = flip_list[ply][i];
        board[s2] = (unsigned char)(2 - side);
        eval0 -= sign * 2 * wtab[s2];
        cnt[side]--;
        cnt[1 - side]++;
    }
}

/* avaliacao da folha: posicional (incremental em eval0) e
 * discos, mais no fim. A mobilidade entra so na raiz
 * (cpu_pick): contar lances dos dois lados em toda folha
 * deixava o nivel normal com dezenas de segundos. */
static int evaluate(int side)
{
    int empties = 64 - cnt[0] - cnt[1];
    int disc = cnt[side] - cnt[1 - side];
    int pos = side == 0 ? eval0 : -eval0;
    if (empties < 12)
        return pos + disc * 8;
    return pos + disc;
}

static int negamax(int ply, int depth, int side,
                   int alpha, int beta)
{
    int n, i, best, val;
    if (depth == 0)
        return evaluate(side);
    n = gen_moves(ply, side);
    if (n == 0) {
        if (count_moves(1 - side) == 0) {
            int disc = cnt[side] - cnt[1 - side];
            if (disc > 0)
                return 10000 + disc * 10;
            if (disc < 0)
                return -10000 + disc * 10;
            return 0;
        }
        return -negamax(ply + 1, depth - 1, 1 - side,
                        -beta, -alpha);
    }
    best = -30000;
    for (i = 0; i < n; i++) {
        int sq = mv_list[ply][i];
        apply_at(ply, sq, side);
        val = -negamax(ply + 1, depth - 1, 1 - side,
                       -beta, -alpha);
        undo_at(ply, sq, side);
        if (val > best)
            best = val;
        if (val > alpha)
            alpha = val;
        if (alpha >= beta)
            break;
    }
    return best;
}

static void recount(void)
{
    int sq;
    pieces_left[0] = 0;
    pieces_left[1] = 0;
    eval0 = 0;
    for (sq = 0; sq < 64; sq++) {
        if (board[sq] == 1) {
            pieces_left[0]++;
            eval0 += wtab[sq];
        } else if (board[sq] == 2) {
            pieces_left[1]++;
            eval0 -= wtab[sq];
        }
    }
    cnt[0] = pieces_left[0];
    cnt[1] = pieces_left[1];
    score = pieces_left[0];
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(moves_done & 0xFF);
}

/* escolhe o lance da CPU; devolve a casa ou -1 sem lance */
static int cpu_pick(int side)
{
    int n, i, depth, empties, best_sq, best_val, alpha;
    recount();
    n = gen_moves(0, side);
    if (n == 0)
        return -1;
    if (level == 1 && rng_next() % 3 == 0)
        return mv_list[0][rng_next() % n];
    depth = level == 1 ? 2 : level == 2 ? 4 : 6;
    empties = 64 - cnt[0] - cnt[1];
    if (level > 1 && empties <= 8)
        depth = empties + 4;
    if (depth > 10)
        depth = 10;
    best_sq = mv_list[0][0];
    best_val = -30000;
    alpha = -30000;
    for (i = 0; i < n; i++) {
        int sq = mv_list[0][i], val;
        apply_at(0, sq, side);
        val = -negamax(1, depth - 1, 1 - side, -30000, -alpha);
        val += (count_moves(side) - count_moves(1 - side)) * 6;
        undo_at(0, sq, side);
        if (val > best_val) {
            best_val = val;
            best_sq = sq;
        }
        if (val > alpha)
            alpha = val;
    }
    return best_sq;
}

/* ---------------- desenho da partida --------------------------- */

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
#define SQW 13
#define SQH 13
#define BX 12
#define BY 24
static void txt_at(int x, int y, const char *s, unsigned char c)
{
    draw_text_xy(x, y, s, c, 1);
}

/* disco na casa (x,y = canto da casa) */
static void draw_piece(int sq)
{
    int p = board[sq];
    int x = BX + (sq & 7) * SQW, y = BY + (sq >> 3) * SQH;
    unsigned char body, inner;
    if (p == 0)
        return;
    if (p == 1) {
        body = C_P0; inner = C_P0_IN;
    } else {
        body = C_P1; inner = C_P1_IN;
    }
    rect(x + 4, y + 2, 5, 1, body);
    rect(x + 3, y + 3, 7, 1, body);
    rect(x + 2, y + 4, 9, 5, body);
    rect(x + 3, y + 9, 7, 1, body);
    rect(x + 4, y + 10, 5, 1, body);
    /* contorno e miolo */
    rect(x + 4, y + 2, 5, 1, inner);
    rect(x + 4, y + 10, 5, 1, inner);
    rect(x + 2, y + 4, 1, 5, inner);
    rect(x + 10, y + 4, 1, 5, inner);
    rect(x + 5, y + 5, 3, 3, inner);
}
#else /* SG6 */
#define SQW 4
#define SQH 6
#define BX 16
#define BY 0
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

static void draw_piece(int sq)
{
    int p = board[sq];
    int x = BX + (sq & 7) * SQW, y = BY + (sq >> 3) * SQH;
    unsigned char body;
    if (p == 0)
        return;
    body = p == 1 ? C_P0 : C_P1;
    /* pilula central: disco cheio fundia com o vizinho */
    rect_el(x + 1, y, 2, 6, body);
}
#endif

static void square_name(char *dst, int sq)
{
    dst[0] = (char)('A' + (sq & 7));
    dst[1] = (char)('1' + (sq >> 3));
    dst[2] = 0;
}

static const char *side_name(int side)
{
    if (mode == 1)
        return side == 0 ? "VOCE" : "CPU";
    if (mode == 3)
        return side == 0 ? "CPU1" : "CPU2";
    return side == 0 ? "JOG1" : "JOG2";
}

/* lances legais da vez (cache p/ redesenho incremental do
 * cursor: redesenhar a tela toda a cada movimento do
 * cursor levava mais de um segundo) */
static unsigned char hint_to[MAXMOVES];
static int hint_n;

static void update_hints(void)
{
    int i, n;
    hint_n = 0;
    if (game_state != 2)
        return;
    n = gen_moves(MAXPLY - 1, turn);
    for (i = 0; i < n; i++)
        hint_to[hint_n++] = mv_list[MAXPLY - 1][i];
}

static int is_hint(int sq)
{
    int i;
    for (i = 0; i < hint_n; i++)
        if (hint_to[i] == sq)
            return 1;
    return 0;
}

/* casa completa: fundo, grade, marca, disco e cursor */
static void draw_square(int sq)
{
    int x = BX + (sq & 7) * SQW;
    int y = BY + (sq >> 3) * SQH;
#ifdef SG6
    /* cor e por celula 2x3: sob o disco o fundo e preto */
    rect_el(x, y, SQW, SQH, board[sq] ? 4 : C_BOARD);
#else
    rect(x, y, SQW, SQH, C_BOARD);
    rect(x, y, SQW, 1, C_GRID);
    rect(x, y, 1, SQH, C_GRID);
    if ((sq & 7) == 7)
        rect(x + SQW - 1, y, 1, SQH, C_GRID);
    if ((sq >> 3) == 7)
        rect(x, y + SQH - 1, SQW, 1, C_GRID);
#endif
    if (is_hint(sq))
#ifdef SG6
        rect_el(x + 1, y + 2, 2, 2, C_HINT);
#else
        rect(x + 5, y + 5, 3, 3, C_HINT);
#endif
    draw_piece(sq);
    if (sq == cursor) {
#ifdef SG6
        rect_el(x, y, SQW, 1, C_CURSOR);
        rect_el(x, y + SQH - 1, SQW, 1, C_CURSOR);
        rect_el(x, y, 1, SQH, C_CURSOR);
        rect_el(x + SQW - 1, y, 1, SQH, C_CURSOR);
#else
        rect(x, y, SQW, 2, C_CURSOR);
        rect(x, y + SQH - 2, SQW, 2, C_CURSOR);
        rect(x, y, 2, SQH, C_CURSOR);
        rect(x + SQW - 2, y, 2, SQH, C_CURSOR);
#endif
    }
}

#ifndef SG6
static void draw_header(void)
{
    char buf[40], num[10];
    rect(0, 0, 128, 22, C_BG);
    scopy(buf, "REVERSI  ");
    num_to_str(num, pieces_left[0]); scat(buf, num);
    scat(buf, " X ");
    num_to_str(num, pieces_left[1]); scat(buf, num);
    scat(buf, "  LANCE ");
    num_to_str(num, moves_done); scat(buf, num);
    txt_at(2, 2, buf, C_TXT);
    scopy(buf, "VEZ: ");
    scat(buf, side_name(turn));
    if (pass_side >= 0) {
        scat(buf, " - ");
        scat(buf, side_name(pass_side));
        scat(buf, " PASSOU");
    }
    txt_at(2, 12, buf, C_TXT);
}
#endif

static void draw_scene(void)
{
    char buf[40], num[10], nm[4];
    int sq, r, c;
    clear_screen();
    recount();
    update_hints();
#ifdef SG6
    for (sq = 0; sq < 64; sq++)
        draw_square(sq);
    num_to_str(buf, pieces_left[0]);
    mini_text(0, 1, buf, C_TXT);
    mini_text(0, 5, "X", C_TXT);
    num_to_str(buf, pieces_left[1]);
    mini_text(0, 9, buf, C_TXT);
    mini_text(0, 17, side_name(turn), C_TXT);
    if (pass_side >= 0)
        mini_text(0, 25, "PASS", C_TXT);
    if (last_to >= 0) {
        square_name(nm, last_to);
        mini_text(52, 1, nm, C_TXT);
        num_to_str(buf, last_flips);
        mini_text(52, 5, buf, C_TXT);
    }
#else
    rect(BX, BY, 8 * SQW, 8 * SQH, C_BOARD);
    for (c = 0; c <= 8; c++)
        rect(BX + c * SQW - (c == 8 ? 1 : 0), BY, 1, 8 * SQH,
             C_GRID);
    for (r = 0; r <= 8; r++)
        rect(BX, BY + r * SQH - (r == 8 ? 1 : 0), 8 * SQW, 1,
             C_GRID);
    for (sq = 0; sq < 64; sq++)
        if (board[sq] || sq == cursor || is_hint(sq))
            draw_square(sq);
    draw_header();
    if (last_to >= 0) {
        scopy(buf, "ULTIMO ");
        square_name(nm, last_to); scat(buf, nm);
        scat(buf, " VIROU ");
        num_to_str(num, last_flips); scat(buf, num);
        txt_at(2, 142, buf, C_TXT);
    }
    txt_at(2, 154, "O/P/Q/A+ENTER JOGA", C_TXT);
    txt_at(2, 164, "MARCAS = LEGAIS T TITULO", C_TXT);
    for (c = 0; c < 8; c++) {
        buf[0] = (char)('A' + c);
        buf[1] = 0;
        txt_at(BX + c * SQW + 5, BY + 8 * SQH + 2, buf, C_TXT);
    }
    for (r = 0; r < 8; r++) {
        buf[0] = (char)('1' + r);
        buf[1] = 0;
        txt_at(2, BY + r * SQH + 4, buf, C_TXT);
    }
#endif
}

static void setup_board(void)
{
    int sq;
    for (sq = 0; sq < 64; sq++)
        board[sq] = 0;
    board[27] = 2;              /* D4 brancas */
    board[28] = 1;              /* E4 pretas */
    board[35] = 1;              /* D5 pretas */
    board[36] = 2;              /* E5 brancas */
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    setup_board();
    draw_line(0, "REVERSI", C_TXT);
    draw_line(1, "REVERSI ZX81", C_TXT);
#ifdef SG6
    scopy(buf, "MODO ");
    num_to_str(num, mode); scat(buf, num);
    scat(buf, " NIVEL ");
    num_to_str(num, level); scat(buf, num);
    draw_small_centered(13, buf);
    draw_small_centered(43, "1-3 MODO D H");
#else
    scopy(buf, "MODO ");
    num_to_str(num, mode); scat(buf, num);
    scat(buf, mode == 1 ? " CONTRA CPU" :
              mode == 2 ? " 2 JOGADORES" : " DEMO CPU X CPU");
    draw_small_centered(52, buf);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, level == 1 ? " FACIL" :
              level == 2 ? " NORMAL" : " FORTE");
    draw_small_centered(62, buf);
    draw_small_centered(74, "1-3 MODO D NIVEL H");
    draw_small_centered(184, "M/ESPACO/FOGO COMECA");
#endif
    /* tabuleiro de enfeite na posicao inicial */
    {
        int sq;
#ifdef SG6
        rect_el(BX, 18, 32, 24, C_BOARD);
#else
        rect(24, 88, 80, 80, C_BOARD);
#endif
        for (sq = 0; sq < 64; sq++) {
            int p = board[sq];
            unsigned char body;
            if (p == 0)
                continue;
            body = p == 1 ? C_P0 : C_P1;
#ifdef SG6
            rect_el(BX + (sq & 7) * 4 + 1, 18 + (sq >> 3) * 3,
                    2, 3, body);
#else
            rect(24 + (sq & 7) * 10 + 2, 88 + (sq >> 3) * 10 + 2,
                 6, 6, body);
#endif
        }
    }
}

static void draw_help(void)
{
    clear_screen();
#ifdef SG6
    draw_line(0, "AJUDA", C_TXT);
    draw_small_centered(12, "4 NO CENTRO");
    draw_small_centered(18, "PRETAS COMECAM");
    draw_small_centered(24, "PRENDA E VIRE");
    draw_small_centered(30, "SEM LANCE PASSA");
    draw_small_centered(36, "MAIS DISCOS VENCE");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "4 NO CENTRO", C_TXT);
    draw_line(3, "PRETAS COMECAM", C_TXT);
    draw_line(4, "PRENDA E VIRE", C_TXT);
    draw_line(5, "LINHA RETA VALE", C_TXT);
    draw_line(6, "SEM LANCE PASSA", C_TXT);
    draw_line(7, "MAIS DISCOS", C_TXT);
    draw_line(8, "VENCE NO FIM", C_TXT);
    draw_line(9, "MARCAS = LEGAIS", C_TXT);
    draw_line(10, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    if (winner == 2)
        scopy(buf, "EMPATE!");
    else {
        scopy(buf, "VENCE ");
        scat(buf, side_name(winner));
        scat(buf, "!");
    }
    draw_line(2, buf, C_TXT);
    scopy(buf, "DISCOS ");
    num_to_str(num, pieces_left[0]); scat(buf, num);
    scat(buf, " X ");
    num_to_str(num, pieces_left[1]); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "LANCES ");
    num_to_str(num, moves_done); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "PASSAGENS ");
    num_to_str(num, passes); scat(buf, num);
    draw_line(6, buf, C_TXT);
    draw_line(8, "M OU FOGO VOLTA", C_TXT);
}

/* ---------------- fluxo da partida ------------------------------ */

static void finish_game(int w)
{
    winner = w;
    games++;
    game_state = 3;
    recount();
    draw_end();
    if (w == 2)
        sfx_enc();
    else
        sfx_fanfare();
}

/* joga sq (ja validado) p/ o lado da vez, vira os presos,
 * passa a vez ou registra a passagem e confere o fim */
static void do_move(int sq)
{
    int flips;
    recount();                  /* sincroniza eval0/cnt */
    flips = apply_at(MAXPLY - 1, sq, turn);
    last_to = sq;
    last_flips = flips;
    moves_done++;
    pass_side = -1;
    recount();
    if (count_moves(1 - turn) > 0) {
        turn = 1 - turn;
    } else if (count_moves(turn) > 0) {
        pass_side = 1 - turn;   /* adversario sem lance: passa */
        passes++;
    } else {
        int w = 2;
        if (pieces_left[0] > pieces_left[1])
            w = 0;
        else if (pieces_left[1] > pieces_left[0])
            w = 1;
        finish_game(w);
        return;
    }
    /* cursor vai p/ o primeiro lance legal da nova vez */
    {
        int s2;
        cursor = sq;
        for (s2 = 0; s2 < 64; s2++)
            if (flips_count(s2, turn) > 0) {
                cursor = s2;
                break;
            }
    }
    cpu_delay = mode == 3 ? 4 : 10;
    draw_scene();
    if (sq == 0 || sq == 7 || sq == 56 || sq == 63)
        sfx_fanfare();
    else if (flips >= 5)
        sfx_enc();
    else
        sfx_ok();
}

static void cpu_turn(void)
{
    int sq = cpu_pick(turn);
    if (sq < 0) {               /* nao deve acontecer */
        int w = pieces_left[0] > pieces_left[1] ? 0 :
                pieces_left[1] > pieces_left[0] ? 1 : 2;
        finish_game(w);
        return;
    }
    do_move(sq);
}

static int human_turn(void)
{
    if (mode == 2)
        return 1;
    if (mode == 1 && turn == 0)
        return 1;
    return 0;
}

/* ENTER/fogo na casa do cursor: joga se for lance legal */
static void activate(void)
{
    if (flips_count(cursor, turn) > 0) {
        do_move(cursor);
        return;
    }
    illegal++;
    sfx_bad();
}

static void move_cursor(int dc, int dr)
{
    int r = (cursor >> 3) + dr;
    int c = (cursor & 7) + dc;
    int old = cursor;
    if (r < 0) r = 0;
    if (r > 7) r = 7;
    if (c < 0) c = 0;
    if (c > 7) c = 7;
    cursor = r * 8 + c;
    if (cursor != old) {
        draw_square(old);
        draw_square(cursor);
    }
}

static void setup_game(void)
{
    setup_board();
    turn = 0;
    cursor = 37;                /* F5, um dos lances legais */
    moves_done = 0;
    illegal = 0;
    winner = -1;
    passes = 0;
    pass_side = -1;
    last_to = -1;
    last_flips = 0;
    cpu_delay = 10;
    rng_state ^= (unsigned int)(ticks * 40503U + 0xACE1U);
    if (rng_state == 0)
        rng_state = 0xACE1U;
    game_state = 2;
    recount();
    draw_scene();
    sfx_enc();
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
    level = 2;
    turn = 0;
    cursor = 37;
    moves_done = 0;
    illegal = 0;
    games = 0;
    winner = -1;
    passes = 0;
    pass_side = -1;
    last_to = -1;
    last_flips = 0;
    score = 0;
    hi_score = 0;
    cpu_delay = 0;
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
            } else if (ev_char >= '1' && ev_char <= '3') {
                mode = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'D') {
                level = level == 3 ? 1 : level + 1;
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
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (!human_turn()) {
                if (cpu_delay > 0)
                    cpu_delay--;
                else
                    cpu_turn();
            } else if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT))
                    move_cursor(-1, 0);
                else if ((input & MOVE_RIGHT)
                         && !(prev_joy & MOVE_RIGHT))
                    move_cursor(1, 0);
                else if ((input & MOVE_UP)
                         && !(prev_joy & MOVE_UP))
                    move_cursor(0, -1);
                else if ((input & MOVE_DOWN)
                         && !(prev_joy & MOVE_DOWN))
                    move_cursor(0, 1);
                else if ((input & MOVE_FIRE)
                         && !(prev_joy & MOVE_FIRE))
                    activate();
            } else if (ev_char == 'O')
                move_cursor(-1, 0);
            else if (ev_char == 'P')
                move_cursor(1, 0);
            else if (ev_char == 'Q')
                move_cursor(0, -1);
            else if (ev_char == 'A')
                move_cursor(0, 1);
            else if (ev_char == '[' || ev_char == 'M'
                     || ev_char == '\\')
                activate();
            else if (ev_char == 'T') {
                game_state = 0;
                draw_title();
            }
        }
        frame_wait();
    }
    return 0;
}
