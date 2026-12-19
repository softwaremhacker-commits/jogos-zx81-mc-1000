/*
 * OTHELLO ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do Othello para
 * Sinclair ZX81 16K (ZX81 Othello, Vortex Software, 1981;
 * tambem CDS Microsystems, 1982; a Sinclair publicou a
 * versao Mine of Information/Games of Skill como Reversi,
 * 1982, "also known as Othello"). Regras publicas do
 * Othello (a forma padronizada do Reversi vitoriano):
 * tabuleiro 8x8, abertura fixa cruzada no centro (brancas
 * em D4/E5, pretas em D5/E4), pretas jogam primeiro, cada
 * lance coloca um disco virando todos os discos adversarios
 * encurralados em linha reta (horizontal, vertical ou
 * diagonal) entre o disco novo e um disco proprio; sem
 * lance legal, passa a vez (nunca por escolha); termina
 * quando nenhum dos dois pode jogar e vence quem tiver
 * mais discos. Diferenca p/ o Reversi original (1883): la
 * a abertura nao era fixa (os jogadores colocavam os 4
 * discos centrais) e conjuntos antigos podiam encerrar o
 * jogo quando um lado ficava sem lance; o Othello fixa a
 * abertura, padroniza os 64 discos e impoe a passagem.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou som
 * do original foi copiado; desenhos, sons e o adversario
 * (minimax com poda alfa-beta, pesos posicionais e busca
 * exata no fim) sao originais, feitos para o MC-1000.
 * Adaptacoes declaradas no README (cursor com lances
 * legais marcados, modos 2 jogadores e demonstracao, cores
 * das pretas/brancas no CG6/SG6).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 16 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-15: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, letras de bloco; A/S global, sem misturar texto
 * com blocos; EMU1000 nao renderiza SG6).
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
 * (SG6 ainda 4=preto). Pretas: vermelhas no CG6/SG6 (nao ha
 * preto no CSS=0), pretas no MONO. Brancas: amarelas no
 * CG6/SG6, brancas no MONO (0=preto 1=branco logicos). */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_LIGHT   1
#define C_DARK    0
#define C_P0      3
#define C_P0_IN   1
#define C_P1      1
#define C_P1_IN   1
#define C_CURSOR  1
#define C_SEL     1
#define C_HINT    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_LIGHT   1
#define C_DARK    1
#define C_P0      0
#define C_P0_IN   1
#define C_P1      1
#define C_P1_IN   0
#define C_CURSOR  0
#define C_SEL     0
#define C_HINT    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_LIGHT   0
#define C_DARK    2
#define C_P0      3
#define C_P0_IN   1
#define C_P1      1
#define C_P1_IN   3
#define C_CURSOR  1
#define C_SEL     1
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
 * Othello 8x8. Casas 0..63 (linha*8+coluna, linha 0 no topo
 * = fileira 8). Discos: 0 vazio, 1 pretas (lado 0, voce,
 * joga primeiro), 2 brancas (lado 1). Abertura fixa:
 * brancas D4(35)/E5(28), pretas D5(27)/E4(36). Lance legal
 * vira todos os discos encurralados nas 8 direcoes; sem
 * lance legal passa a vez; fim quando nenhum lado joga,
 * vence a maioria de discos (empate possivel). Adversario:
 * minimax com poda alfa-beta e pesos posicionais (cantos
 * valem muito, casas X/C ao lado do canto vazio punidas
 * pelo peso fixo), profundidade por nivel 2/3/4 e busca
 * exata quando restam 9 casas ou menos; no nivel facil ele
 * as vezes joga um lance legal qualquer. */
int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
int mode;                       /* 1 contra CPU 2 dois jog 3 demo */
int level;                      /* 1 facil 2 normal 3 forte */
unsigned char board[64];
int turn;                       /* lado da vez: 0 pretas 1 brancas */
int cursor;                     /* casa do cursor 0..63 */
int moves_done, illegal, games, winner;  /* winner 2 = empate */
int passes;                     /* passagens forcadas na partida */
int last_pass;                  /* lado que passou por ultimo, -1 */
int captures[2];                /* discos virados por cada lado */
int pieces_left[2];             /* discos de cada lado no tabuleiro */
int last_to, last_flips;
int score, hi_score;
static unsigned int rng_state;
static int cpu_delay;
static int eval0;               /* pesos posicionais, pretas - brancas */
static int disc[2];

static unsigned int rng_next(void)
{
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 9;
    rng_state ^= rng_state << 8;
    return rng_state;
}

static const signed char weight[64] = {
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

#define MAXPLY 14
#define MAXMOVES 32
static unsigned char mv_to[MAXPLY][MAXMOVES];
static unsigned char flip_stack[MAXPLY][32];
static unsigned char flip_n[MAXPLY];

/* quantos discos o lance sq do lado side viraria; se ply>=0
 * guarda a lista em flip_stack[ply] (sem mexer no tabuleiro) */
static int flips_count(int sq, int side, int ply)
{
    int r = sq >> 3, c = sq & 7, d, n = 0;
    int mine = side + 1, theirs = 2 - side;
    if (board[sq])
        return 0;
    for (d = 0; d < 8; d++) {
        int rr = r + dir_r[d], cc = c + dir_c[d], run = 0;
        while (rr >= 0 && rr < 8 && cc >= 0 && cc < 8
               && board[rr * 8 + cc] == theirs) {
            run++;
            rr += dir_r[d];
            cc += dir_c[d];
        }
        if (run > 0 && rr >= 0 && rr < 8 && cc >= 0 && cc < 8
            && board[rr * 8 + cc] == mine) {
            int i, r2 = r, c2 = c;
            for (i = 0; i < run; i++) {
                r2 += dir_r[d];
                c2 += dir_c[d];
                if (ply >= 0)
                    flip_stack[ply][n] = (unsigned char)(r2 * 8 + c2);
                n++;
            }
        }
    }
    if (ply >= 0)
        flip_n[ply] = (unsigned char)n;
    return n;
}

static int gen_moves(int ply, int side)
{
    int sq, n = 0;
    for (sq = 0; sq < 64 && n < MAXMOVES; sq++)
        if (!board[sq] && flips_count(sq, side, -1) > 0)
            mv_to[ply][n++] = (unsigned char)sq;
    return n;
}

static void apply_move(int ply, int sq, int side)
{
    int i, sign = side == 0 ? 1 : -1;
    flips_count(sq, side, ply);
    board[sq] = (unsigned char)(side + 1);
    disc[side]++;
    eval0 += sign * weight[sq];
    for (i = 0; i < flip_n[ply]; i++) {
        int f = flip_stack[ply][i];
        board[f] = (unsigned char)(side + 1);
        disc[side]++;
        disc[1 - side]--;
        eval0 += 2 * sign * weight[f];
    }
}

static void undo_move(int ply, int sq, int side)
{
    int i, sign = side == 0 ? 1 : -1;
    board[sq] = 0;
    disc[side]--;
    eval0 -= sign * weight[sq];
    for (i = 0; i < flip_n[ply]; i++) {
        int f = flip_stack[ply][i];
        board[f] = (unsigned char)(2 - side);
        disc[side]--;
        disc[1 - side]++;
        eval0 -= 2 * sign * weight[f];
    }
}

static int leaf_eval(int root)
{
    int empties = 64 - disc[0] - disc[1];
    int dw = empties <= 12 ? 20 : 2;
    int v = eval0 + dw * (disc[0] - disc[1]);
    return root == 0 ? v : -v;
}

static int search(int ply, int depth, int side, int root,
                  int alpha, int beta)
{
    int i, n, best;
    if (depth <= 0 || ply >= MAXPLY - 1)
        return leaf_eval(root);
    n = gen_moves(ply, side);
    if (n == 0) {
        if (gen_moves(ply, 1 - side) == 0) {
            int diff = disc[root] - disc[1 - root];
            if (diff > 0)
                return 1000 + diff * 100;
            if (diff < 0)
                return -1000 + diff * 100;
            return 0;
        }
        /* passagem forcada: o outro lado joga de novo */
        return search(ply + 1, depth - 1, 1 - side, root,
                      alpha, beta);
    }
    if (side == root) {
        best = -30000;
        for (i = 0; i < n; i++) {
            int sq = mv_to[ply][i], v;
            apply_move(ply, sq, side);
            v = search(ply + 1, depth - 1, 1 - side, root,
                       alpha, beta);
            undo_move(ply, sq, side);
            if (v > best)
                best = v;
            if (best > alpha)
                alpha = best;
            if (alpha >= beta)
                break;
        }
    } else {
        best = 30000;
        for (i = 0; i < n; i++) {
            int sq = mv_to[ply][i], v;
            apply_move(ply, sq, side);
            v = search(ply + 1, depth - 1, 1 - side, root,
                       alpha, beta);
            undo_move(ply, sq, side);
            if (v < best)
                best = v;
            if (best < beta)
                beta = best;
            if (alpha >= beta)
                break;
        }
    }
    return best;
}

static int cpu_pick(int side)
{
    int i, n, depth, best = -30000, best_sq = -1, empties;
    n = gen_moves(0, side);
    if (n == 0)
        return -1;
    if (level == 1 && (rng_next() & 3) == 0)
        return mv_to[0][rng_next() % (unsigned int)n];
    depth = level == 1 ? 2 : level == 2 ? 3 : 4;
    empties = 64 - disc[0] - disc[1];
    if (empties <= 9)
        depth = empties + 2;    /* fim exato, com passagens */
    for (i = 0; i < n; i++) {
        int sq = mv_to[0][i], v;
        apply_move(0, sq, side);
        v = search(1, depth - 1, 1 - side, side, -30000, 30000);
        undo_move(0, sq, side);
        v += (int)(rng_next() & 3);     /* desempate leve */
        if (v > best) {
            best = v;
            best_sq = sq;
        }
    }
    return best_sq;
}

static void recount(void)
{
    int sq;
    pieces_left[0] = 0;
    pieces_left[1] = 0;
    eval0 = 0;
    for (sq = 0; sq < 64; sq++)
        if (board[sq]) {
            int side = board[sq] - 1;
            pieces_left[side]++;
            eval0 += side == 0 ? weight[sq] : -weight[sq];
        }
    disc[0] = pieces_left[0];
    disc[1] = pieces_left[1];
    score = pieces_left[0];
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(moves_done & 0xFF);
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
    unsigned char body, inner, edge;
    if (p == 0)
        return;
    if (p == 1) {
        body = C_P0; inner = C_P0_IN; edge = C_P0_IN;
    } else {
        body = C_P1; inner = C_P1_IN; edge = C_P1_IN;
    }
    rect(x + 4, y + 2, 4, 1, body);
    rect(x + 3, y + 3, 6, 1, body);
    rect(x + 2, y + 4, 8, 5, body);
    rect(x + 3, y + 9, 6, 1, body);
    rect(x + 4, y + 10, 4, 1, body);
    /* contorno */
    rect(x + 4, y + 2, 5, 1, edge);
    rect(x + 4, y + 10, 5, 1, edge);
    rect(x + 2, y + 4, 1, 5, edge);
    rect(x + 10, y + 4, 1, 5, edge);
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
    rect_el(x + 1, y, 2, 1, body);
    rect_el(x, y + 1, 4, 4, body);
    rect_el(x + 1, y + 5, 2, 1, body);
    rect_el(x + 1, y + 2, 2, 2, 4);     /* centro preto */
}
#endif

static void square_name(char *dst, int sq)
{
    dst[0] = (char)('A' + (sq & 7));
    dst[1] = (char)('8' - (sq >> 3));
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

static const char *color_name(int side)
{
    return side == 0 ? "PRETAS" : "BRANCAS";
}

static void draw_board_cells(int bx, int by, int cw, int ch)
{
    int r, c;
    for (r = 0; r < 8; r++) {
#ifdef SG6
        rect_el(bx, by + r * ch, 8 * cw, ch, C_LIGHT);
#else
        rect(bx, by + r * ch, 8 * cw, ch, C_LIGHT);
#endif
        for (c = (r & 1) ? 0 : 1; c < 8; c += 2)
#ifdef SG6
            rect_el(bx + c * cw, by + r * ch, cw, ch, C_DARK);
#else
            rect(bx + c * cw, by + r * ch, cw, ch, C_DARK);
#endif
    }
}

/* lances legais do lado da vez (cache p/ redesenho
 * incremental do cursor) */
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
        hint_to[hint_n++] = mv_to[MAXPLY - 1][i];
}

static int is_hint(int sq)
{
    int i;
    for (i = 0; i < hint_n; i++)
        if (hint_to[i] == sq)
            return 1;
    return 0;
}

/* casa completa: fundo, dica, disco e molduras */
static void draw_square(int sq)
{
    int x = BX + (sq & 7) * SQW;
    int y = BY + (sq >> 3) * SQH;
    unsigned char col =
        (((sq >> 3) + (sq & 7)) & 1) ? C_DARK : C_LIGHT;
#ifdef SG6
    /* cor e por celula 2x3: sob o disco o fundo e preto */
    rect_el(x, y, SQW, SQH, board[sq] ? 4 : col);
#else
    rect(x, y, SQW, SQH, col);
#ifdef MONO
    /* grade preta sobre o branco, como no ZX81 */
    rect(x, y, SQW, 1, C_TXT);
    rect(x, y, 1, SQH, C_TXT);
    if ((sq & 7) == 7)
        rect(x + SQW - 1, y, 1, SQH, C_TXT);
    if ((sq >> 3) == 7)
        rect(x, y + SQH - 1, SQW, 1, C_TXT);
#endif
#endif
    if (!board[sq] && is_hint(sq))
#ifdef SG6
        rect_el(x + 1, y + 2, 2, 2, C_HINT);
#else
        rect(x + 5, y + 5, 3, 3, C_HINT);
#endif
    draw_piece(sq);
    if (sq == last_to && sq != cursor) {
#ifdef SG6
        sg_plot_el(x, y, C_SEL);
        sg_plot_el(x + SQW - 1, y, C_SEL);
        sg_plot_el(x, y + SQH - 1, C_SEL);
        sg_plot_el(x + SQW - 1, y + SQH - 1, C_SEL);
#else
        rect(x, y, 4, 2, C_SEL);
        rect(x + SQW - 4, y, 4, 2, C_SEL);
        rect(x, y + SQH - 2, 4, 2, C_SEL);
        rect(x + SQW - 4, y + SQH - 2, 4, 2, C_SEL);
#endif
    }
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
    scopy(buf, "OTHELLO ");
    num_to_str(num, pieces_left[0]); scat(buf, num);
    scat(buf, " X ");
    num_to_str(num, pieces_left[1]); scat(buf, num);
    scat(buf, " LANCE ");
    num_to_str(num, moves_done); scat(buf, num);
    txt_at(2, 2, buf, C_TXT);
    if (last_pass >= 0) {
        scopy(buf, side_name(last_pass));
        scat(buf, " PASSOU! VEZ ");
        scat(buf, side_name(turn));
    } else {
        scopy(buf, "VEZ: ");
        scat(buf, side_name(turn));
        scat(buf, " ");
        scat(buf, color_name(turn));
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
    if (last_pass >= 0)
        mini_text(0, 25, "PASS", C_TXT);
    if (last_to >= 0) {
        square_name(nm, last_to);
        mini_text(52, 1, nm, C_TXT);
        num_to_str(buf, last_flips);
        mini_text(52, 5, buf, C_TXT);
    }
#else
    draw_board_cells(BX, BY, SQW, SQH);
#ifdef MONO
    for (c = 0; c <= 8; c++)
        rect(BX + c * SQW - (c == 8 ? 1 : 0), BY, 1, 8 * SQH,
             C_TXT);
    for (r = 0; r <= 8; r++)
        rect(BX, BY + r * SQH - (r == 8 ? 1 : 0), 8 * SQW, 1,
             C_TXT);
#endif
    for (sq = 0; sq < 64; sq++)
        if (board[sq] || sq == cursor || sq == last_to
            || is_hint(sq))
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
    txt_at(2, 164, "PONTO LANCE T TITULO", C_TXT);
    for (c = 0; c < 8; c++) {
        buf[0] = (char)('A' + c);
        buf[1] = 0;
        txt_at(BX + c * SQW + 5, BY + 8 * SQH + 2, buf, C_TXT);
    }
    for (r = 0; r < 8; r++) {
        buf[0] = (char)('8' - r);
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
    board[27] = 1;                      /* D5 pretas */
    board[36] = 1;                      /* E4 pretas */
    board[28] = 2;                      /* E5 brancas */
    board[35] = 2;                      /* D4 brancas */
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    setup_board();
    draw_line(0, "OTHELLO", C_TXT);
    draw_line(1, "ZX81 REVERSI", C_TXT);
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
        draw_board_cells(BX, 18, 4, 3);
#else
        draw_board_cells(24, 88, 10, 10);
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
    draw_small_centered(12, "PRETAS COMECAM");
    draw_small_centered(18, "ENCURRALA E VIRA");
    draw_small_centered(24, "TODAS AS LINHAS");
    draw_small_centered(30, "SEM LANCE PASSA");
    draw_small_centered(36, "MAIORIA VENCE");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "PRETAS COMECAM", C_TXT);
    draw_line(3, "ENCURRALA DISCOS", C_TXT);
    draw_line(4, "EM LINHA RETA", C_TXT);
    draw_line(5, "E VIRA TODOS", C_TXT);
    draw_line(6, "SEM LANCE PASSA", C_TXT);
    draw_line(7, "A VEZ, SEM ESCOLHA", C_TXT);
    draw_line(8, "FIM: NINGUEM JOGA", C_TXT);
    draw_line(9, "MAIORIA VENCE", C_TXT);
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
    scat(buf, " PASS ");
    num_to_str(num, passes); scat(buf, num);
    draw_line(5, buf, C_TXT);
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
}

/* ---------------- fluxo da partida ------------------------------ */

static void finish_game(void)
{
    recount();
    if (pieces_left[0] > pieces_left[1])
        winner = 0;
    else if (pieces_left[1] > pieces_left[0])
        winner = 1;
    else
        winner = 2;
    games++;
    game_state = 3;
    draw_end();
    if (winner == 2)
        sfx_enc();
    else
        sfx_fanfare();
}

/* executa um lance ja validado e resolve a vez, com
 * passagem forcada e fim de jogo */
static void do_move(int sq)
{
    int side = turn, next = 1 - turn, n;
    recount();                          /* sincroniza eval/disc */
    last_flips = flips_count(sq, side, -1);
    apply_move(0, sq, side);
    captures[side] += last_flips;
    last_to = sq;
    moves_done++;
    recount();
    if (gen_moves(MAXPLY - 1, next) > 0) {
        turn = next;
        last_pass = -1;
    } else if (gen_moves(MAXPLY - 1, side) > 0) {
        turn = side;                    /* adversario passa */
        passes++;
        last_pass = next;
    } else {
        finish_game();
        return;
    }
    n = gen_moves(MAXPLY - 1, turn);
    if (n > 0)
        cursor = mv_to[MAXPLY - 1][0];
    cpu_delay = mode == 3 ? 4 : 10;
    draw_scene();
    if (last_pass >= 0)
        sfx_enc();
    else
        sfx_ok();
}

static void cpu_turn(void)
{
    int sq;
    recount();
    sq = cpu_pick(turn);
    if (sq < 0) {                       /* nao deve acontecer */
        finish_game();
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
    if (flips_count(cursor, turn, -1) > 0)
        do_move(cursor);
    else {
        illegal++;
        sfx_bad();
    }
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
    cursor = 34;                        /* C4, lance legal */
    moves_done = 0;
    illegal = 0;
    winner = -1;
    passes = 0;
    last_pass = -1;
    captures[0] = 0;
    captures[1] = 0;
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
    cursor = 34;
    moves_done = 0;
    illegal = 0;
    games = 0;
    winner = -1;
    passes = 0;
    last_pass = -1;
    captures[0] = 0;
    captures[1] = 0;
    pieces_left[0] = 2;
    pieces_left[1] = 2;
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
