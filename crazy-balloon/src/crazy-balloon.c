/*
 * CRAZY BALLOON ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir da descricao publica do Crazy Balloon
 * para Sinclair ZX81 16K publicado na Sinclair Programs de
 * dezembro de 1983 (p. 28), de Glyn Emmett: manobrar o balao
 * pelo campo minado com as teclas 5 a 8, evitando as minas
 * mortais e a cerca eletrica que cerca o campo; contato com
 * mina custa uma das 3 vidas; ao chegar ao nivel 10 ganha-se
 * uma vida extra; resgatar os feridos rende pontos extras
 * (50) e completar o nivel rende o bonus regressivo (comeca
 * em 1000). O movimento e continuo na direcao escolhida ate
 * outra tecla mudar o rumo, como no original. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho, labirinto ou som do
 * original foi copiado (a listagem da revista nao foi usada
 * como fonte de codigo nem de mapa); labirintos, desenhos e
 * sons sao originais, feitos para o MC-1000. Acrescentados e
 * declarados no README: balanco lateral do balao, mina
 * patrulha, mina intermitente, escolha de velocidade, pausa
 * e suporte a joystick.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 17 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-16: modo de jogo do MC-1000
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
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    2
#define C_MINE    3
#define C_BALLOON 1
#define C_BAL_IN  3
#define C_GOAL    0
#define C_RESCUE  1
#define C_PATROL  3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_MINE    1
#define C_BALLOON 0
#define C_BAL_IN  1
#define C_GOAL    0
#define C_RESCUE  0
#define C_PATROL  0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_MINE    3
#define C_BALLOON 1
#define C_BAL_IN  3
#define C_GOAL    0
#define C_RESCUE  1
#define C_PATROL  3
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
 * Campo 16x15 celulas de 8x12 px logicos sob o HUD de 12 px
 * (y=12..191; no SG6 cada celula e 4x3 elementos, alinhada
 * a celula de caractere, sem heranca de cor entre fileiras). '#' mina/cerca, 'G' pouso,
 * '!' ferido, 'F' mina intermitente, 'S' largada. Balao com
 * centro (bx,by) em px, caixa de colisao 5x5 e balanco
 * lateral de +-1 px perpendicular ao rumo (sway). Direcao
 * persistente: 0 parado, 1 cima, 2 direita, 3 baixo,
 * 4 esquerda. Mina patrulha horizontal numa fileira livre. */
#define COLS 16
#define ROWS 15
#define FIELD_Y 12
#define CELL_H 12

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 nivel */
int level, lives, score, hi_score, bonus;
int bx, by, dir, sway, sway_phase;
int rescued, deaths, completed, paused, speed_sel;
int flash_on, patrol_x, patrol_dir, extra_given;
int games, state_timer, move_acc, frame_no;
static unsigned char grid[COLS * ROWS];
static int start_x, start_y, patrol_y, patrol_min, patrol_max;
static int old_bx, old_by, old_px, hud_dirty;

static const char *mazes[4][ROWS] = {
{ "################","#GG....#.......#","#......#..!....#",
  "#.####.#.#####.#","#....#...#...#.#","####.#.#####.#.#",
  "#....#.....#.#.#","#.########.#.#.#","#.......F#...#.#",
  "#.##########.###","#......!.......#","###.##########.#",
  "#...#..........#","#...#......#.S.#","################" },
{ "################","#.......#....GG#","#....!..#......#",
  "#.#####.#.####.#","#.#...#...#....#","#.#.#####.#.####",
  "#.#.#.....#....#","#.#.#.########.#","#.#...#F.......#",
  "###.##########.#","#.......!......#","#.##########.###",
  "#..........#...#","#.S.#......#...#","################" },
{ "################","#GG....#.......#","#......##..!...#",
  "#.####.#.#####.#","#....#...#...#.#","####.#.#####.#.#",
  "#...#......#.#.#","#.########.#.#.#","#.......F#...#.#",
  "#.##########.###","#......!.......#","###.##########.#",
  "#...#..........#","#...#......#.S.#","################" },
{ "################","#.......#....GG#","#...!..##......#",
  "#.#####.#.####.#","#.#...#...#....#","#.#.#####.#.####",
  "#.#.#......#...#","#.#.#.########.#","#.#...#F.......#",
  "###.##########.#","#.......!......#","#.##########.###",
  "#..........#...#","#.S.#......#...#","################" }
};
/* fileira da patrulha por labirinto (celula) */
static const unsigned char patrol_row[4] = { 10, 10, 12, 12 };
static const signed char sway_tab[16] = {
    0,1,1,1,0,-1,-1,-1,0,1,1,1,0,-1,-1,-1
};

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
#endif

static void hud_text(int x, const char *s)
{
#ifdef SG6
    mini_text(x >> 1, 0, s, C_TXT);
#else
    draw_text_xy(x, 2, s, C_TXT, 1);
#endif
}

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    if (hud_dirty == 2) {
        rect_el(44, 0, 20, 3, C_BG);
        scopy(buf, "B");
        num_to_str(num, bonus); scat(buf, num);
        mini_text(44, 0, buf, C_TXT);
        hud_dirty = 0;
        return;
    }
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
    mini_text(24, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(36, 0, buf, C_TXT);
    scopy(buf, "B");
    num_to_str(num, bonus); scat(buf, num);
    mini_text(44, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    hud_text(2, buf);
    scopy(buf, "NV");
    num_to_str(num, level); scat(buf, num);
    hud_text(52, buf);
    scopy(buf, "VD");
    num_to_str(num, lives); scat(buf, num);
    hud_text(76, buf);
    scopy(buf, "B");
    num_to_str(num, bonus); scat(buf, num);
    hud_text(100, buf);
#endif
    hud_dirty = 0;
}

static void draw_cell(int cx, int cy)
{
#ifdef SG6
    int ex = cx * 4, ey = 3 + cy * 3;
    unsigned char c = grid[cy * COLS + cx];
    rect_el(ex, ey, 4, 3, C_BG);
    if (c == '#') {
        rect_el(ex, ey, 4, 3, C_WALL);
    } else if (c == 'G') {
        rect_el(ex, ey, 4, 3, C_GOAL);
    } else if (c == '!') {
        sg_plot_el(ex + 1, ey, C_RESCUE);
        sg_plot_el(ex + 1, ey + 1, C_RESCUE);
        sg_plot_el(ex + 2, ey + 2, C_RESCUE);
    } else if (c == 'F') {
        if (flash_on)
            rect_el(ex + 1, ey, 2, 3, C_MINE);
        else
            sg_plot_el(ex + 1, ey, C_WALL);
    }
#else
    int x = cx * 8, y = FIELD_Y + cy * CELL_H;
    unsigned char c = grid[cy * COLS + cx];
    rect(x, y, 8, CELL_H, C_BG);
    if (c == '#') {
        rect(x, y, 8, CELL_H, C_WALL);
        rect(x + 3, y + 3, 2, 2, C_MINE);
        rect(x + 1, y + 1, 1, 1, C_MINE);
        rect(x + 6, y + 1, 1, 1, C_MINE);
        rect(x + 1, y + 6, 1, 1, C_MINE);
        rect(x + 6, y + 6, 1, 1, C_MINE);
    } else if (c == 'G') {
        rect(x, y, 8, CELL_H, C_GOAL);
        #ifdef MONO
        draw_text_xy(x + 2, y + 3, "G", C_BG, 1);
#else
        draw_text_xy(x + 2, y + 3, "G", C_TXT, 1);
#endif
    } else if (c == '!') {
        rect(x + 3, y + 1, 2, 2, C_RESCUE);
        rect(x + 2, y + 3, 4, 1, C_RESCUE);
        rect(x + 3, y + 4, 2, 3, C_RESCUE);
        rect(x + 2, y + 7, 1, 1, C_RESCUE);
        rect(x + 5, y + 7, 1, 1, C_RESCUE);
    } else if (c == 'F') {
        if (flash_on) {
            rect(x + 2, y + 2, 4, 4, C_MINE);
            rect(x + 3, y, 2, 8, C_MINE);
            rect(x, y + 3, 8, 2, C_MINE);
        } else {
            rect(x + 3, y + 3, 2, 2, C_WALL);
        }
    }
#endif
}

static void draw_balloon_at(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 1, (y >> 2) - 1, 3, 2, C_BALLOON);
    sg_plot_el(x >> 1, (y >> 2) + 1, C_BALLOON);
#else
    rect(x - 2, y - 4, 5, 1, C_BALLOON);
    rect(x - 3, y - 3, 7, 4, C_BALLOON);
    rect(x - 2, y + 1, 5, 1, C_BALLOON);
    rect(x - 1, y - 3, 2, 3, C_BAL_IN);
    rect(x, y + 2, 1, 2, C_TXT);
    rect(x - 1, y + 4, 3, 2, C_BAL_IN);
#endif
}

static void erase_area(int x, int y)
{
    int cx, cy;
    rect(x - 4, y - 5, 9, 12, C_BG);
    for (cy = (y - 5 - FIELD_Y) / CELL_H; cy <= (y + 6 - FIELD_Y) / CELL_H; cy++)
        for (cx = (x - 4) >> 3; cx <= (x + 4) >> 3; cx++)
            if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS)
                draw_cell(cx, cy);
}

static void draw_patrol(void)
{
#ifdef SG6
    rect_el((patrol_x >> 1) - 1, patrol_y >> 2, 3, 1, C_PATROL);
    sg_plot_el(patrol_x >> 1, (patrol_y >> 2) - 1, C_PATROL);
    sg_plot_el(patrol_x >> 1, (patrol_y >> 2) + 1, C_PATROL);
#else
    rect(patrol_x - 3, patrol_y - 1, 7, 3, C_PATROL);
    rect(patrol_x - 1, patrol_y - 3, 3, 7, C_PATROL);
    rect(patrol_x - 1, patrol_y - 1, 3, 3, C_TXT);
#endif
}

static void draw_scene(void)
{
    int cx, cy;
    clear_screen();
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    draw_hud();
    draw_patrol();
    draw_balloon_at(bx, by);
    old_bx = bx; old_by = by; old_px = patrol_x;
}

static void load_level(void)
{
    int cx, cy, m = (level - 1) & 3;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++) {
            char c = mazes[m][cy][cx];
            grid[cy * COLS + cx] = (unsigned char)c;
            if (c == 'S') {
                start_x = cx * 8 + 4;
                start_y = FIELD_Y + cy * CELL_H + 6;
                grid[cy * COLS + cx] = '.';
            }
        }
    patrol_y = FIELD_Y + patrol_row[m] * CELL_H + 6;
    patrol_min = 12;
    patrol_max = 116;
    patrol_x = patrol_min;
    patrol_dir = 1;
    bx = start_x; by = start_y;
    dir = 0;
    sway = 0; sway_phase = 0;
    bonus = 1000;
    flash_on = 1;
    frame_no = 0;
    move_acc = 0;
    paused = 0;
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    rescued = 0;
    deaths = 0;
    completed = 0;
    extra_given = 0;
    games++;
    game_state = 2;
    mirror_score();
    load_level();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "CRAZY BALLOON", C_TXT);
    draw_line(1, "ZX81 CAMPO MINADO", C_TXT);
#ifdef SG6
    draw_balloon_at(64, 70);
    scopy(buf, "VEL ");
    num_to_str(num, speed_sel); scat(buf, num);
    draw_small_centered(24, buf);
    draw_small_centered(30, "1-3 VEL H AJUDA");
    draw_small_centered(36, "M OU FOGO COMECA");
#else
    draw_balloon_at(64, 84);
    rect(20, 110, 88, 6, C_WALL);
    rect(30, 112, 2, 2, C_MINE);
    rect(60, 112, 2, 2, C_MINE);
    rect(90, 112, 2, 2, C_MINE);
    scopy(buf, "VELOCIDADE ");
    num_to_str(num, speed_sel); scat(buf, num);
    draw_small_centered(128, buf);
    draw_small_centered(140, "1-3 VELOCIDADE H AJUDA");
    draw_small_centered(152, "RECORD ");
    num_to_str(num, hi_score);
    draw_small_centered(162, num);
    draw_small_centered(180, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "ATRAVESSE O CAMPO");
    draw_small_centered(18, "ATE O POUSO G");
    draw_small_centered(24, "MINA E CERCA MATAM");
    draw_small_centered(30, "RESGATE VALE 50");
    draw_small_centered(36, "NIVEL 10 VIDA EXTRA");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(2, "ATRAVESSE O CAMPO", C_TXT);
    draw_line(3, "MINADO ATE O POUSO G", C_TXT);
    draw_line(4, "O BALAO NAO PARA:", C_TXT);
    draw_line(5, "5 ESQ 8 DIR 6 BAIXO", C_TXT);
    draw_line(6, "7 CIMA OU Q A O P", C_TXT);
    draw_line(7, "MINA E CERCA MATAM", C_TXT);
    draw_line(8, "RESGATE VALE 50 PTS", C_TXT);
    draw_line(9, "BONUS CAI COM O TEMPO", C_TXT);
    draw_line(10, "NIVEL 10: VIDA EXTRA", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(2, buf, C_TXT);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " RESG ");
    num_to_str(num, rescued); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_level_msg(void)
{
    char buf[40], num[10];
    clear_screen();
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    draw_line(2, buf, C_TXT);
    scopy(buf, "VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    if (level == 10 && extra_given)
        draw_line(6, "VIDA EXTRA!", C_TXT);
}

static unsigned char cell_at_px(int x, int y)
{
    int cx = x >> 3, cy = (y - FIELD_Y) / CELL_H;
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return '#';
    return grid[cy * COLS + cx];
}

static int deadly_at(int x, int y)
{
    unsigned char c = cell_at_px(x, y);
    if (c == '#')
        return 1;
    if (c == 'F' && flash_on)
        return 1;
    return 0;
}

static void die(void)
{
    deaths++;
    lives--;
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3;
        draw_end();
        return;
    }
    bx = start_x; by = start_y;
    dir = 0;
    sway = 0;
    draw_scene();
}

static void complete_level(void)
{
    score += bonus;
    completed++;
    level++;
    if (level == 10 && !extra_given) {
        lives++;
        extra_given = 1;
    }
    mirror_score();
    game_state = 4;
    state_timer = 60;
    draw_level_msg();
    sfx_fanfare();
}

static void step_game(void)
{
    int nx, ny, cx, cy, i;
    static const signed char dx[5] = {0, 0, 1, 0, -1};
    static const signed char dy[5] = {0, -1, 0, 1, 0};
    frame_no++;
    if ((frame_no & 1) == 0 && bonus > 0) {
        bonus--;
        if ((frame_no & 31) == 0 && hud_dirty == 0)
            hud_dirty = 2;       /* so o bonus */
    }
    if ((frame_no % 45) == 0) {
        flash_on = flash_on ? 0 : 1;
        for (cy = 0; cy < ROWS; cy++)
            for (cx = 0; cx < COLS; cx++)
                if (grid[cy * COLS + cx] == 'F')
                    draw_cell(cx, cy);
        draw_balloon_at(bx, by);
    }
    /* patrulha: 1 px a cada 2 quadros, mais rapida nos niveis altos */
    if ((frame_no & 1) == 0 || level >= 6) {
        erase_area(patrol_x, patrol_y);
        patrol_x += patrol_dir;
        if (patrol_x >= patrol_max)
            patrol_dir = -1;
        if (patrol_x <= patrol_min)
            patrol_dir = 1;
        draw_patrol();
        draw_balloon_at(bx, by);
    }
    if (dir != 0) {
        sway_phase = (sway_phase + 1) & 15;
        sway = sway_tab[sway_phase];
        move_acc++;
        i = speed_sel == 1 ? 3 : speed_sel == 2 ? 2 : 1;
        if (level >= 8 && i > 1)
            i--;
        if (move_acc >= i) {
            move_acc = 0;
            nx = bx + dx[dir];
            ny = by + dy[dir];
            if (dir == 1 || dir == 3)
                nx += sway;
            else
                ny += sway;
            erase_area(bx, by);
            bx = nx; by = ny;
            draw_patrol();
            draw_balloon_at(bx, by);
        }
    }
    /* colisoes da caixa 5x5 */
    if (deadly_at(bx - 2, by - 2) || deadly_at(bx + 2, by - 2)
        || deadly_at(bx - 2, by + 2) || deadly_at(bx + 2, by + 2)) {
        die();
        return;
    }
    if (bx - patrol_x > -6 && bx - patrol_x < 6
        && by - patrol_y > -6 && by - patrol_y < 6) {
        die();
        return;
    }
    cx = bx >> 3;
    cy = (by - FIELD_Y) / CELL_H;
    if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS) {
        unsigned char c = grid[cy * COLS + cx];
        if (c == '!') {
            grid[cy * COLS + cx] = '.';
            rescued++;
            score += 50;
            mirror_score();
            hud_dirty = 1;
            draw_cell(cx, cy);
            draw_balloon_at(bx, by);
            sfx_ok();
        } else if (c == 'G') {
            complete_level();
            return;
        }
    }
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
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    bonus = 1000;
    bx = 108; by = 174; dir = 0; sway = 0; sway_phase = 0;
    rescued = 0; deaths = 0; completed = 0;
    paused = 0; speed_sel = 2;
    flash_on = 1; patrol_x = 12; patrol_dir = 1;
    extra_given = 0; games = 0; state_timer = 0;
    move_acc = 0; frame_no = 0;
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
        int input;
        static int prev_input;
        poll_input();
        input = read_input();
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char >= '1' && ev_char <= '3') {
                speed_sel = ev_char - '0';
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
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                game_state = 2;
                load_level();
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
                if (control_joystick_mode) {
                    if (input & MOVE_UP) dir = 1;
                    else if (input & MOVE_RIGHT) dir = 2;
                    else if (input & MOVE_DOWN) dir = 3;
                    else if (input & MOVE_LEFT) dir = 4;
                } else {
                    if (ev_char == '7' || ev_char == 'Q') dir = 1;
                    else if (ev_char == '8' || ev_char == 'P') dir = 2;
                    else if (ev_char == '6' || ev_char == 'A') dir = 3;
                    else if (ev_char == '5' || ev_char == 'O') dir = 4;
                }
                step_game();
            }
        }
        prev_input = input;
        (void)prev_input;
        frame_wait();
    }
    return 0;
}
