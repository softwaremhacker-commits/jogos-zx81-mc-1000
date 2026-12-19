/*
 * BOMBER MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do classico do
 * Sinclair ZX81 Bomber (Psion, 1982, lado B da fita de
 * Space Raiders): um aviao atravessa a tela da esquerda
 * para a direita, desce um pouco a cada passagem e solta
 * bombas para arrasar os arranha-ceus da cidade antes de
 * bater neles. Limpar a cidade avanca de fase, com predios
 * mais altos e aviao mais rapido. Nenhuma ROM foi baixada
 * e nenhum codigo, desenho ou som do original foi copiado;
 * cidade, desenhos e sons sao originais, feitos para o
 * hardware do MC-1000. Adaptacoes declaradas no README
 * (explosao que derruba dois andares e atinge os vizinhos,
 * vento nas fases seguintes e O/P como acelerador/freio
 * leve). Titulo substituto da sequencia 12: "Zucchini"
 * nao se confirmou como jogo de ZX81 nas descricoes
 * publicas consultadas.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 12 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-11: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, letras de bloco; A/S global, sem misturar texto
 * com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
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
#define C_BLDG    0
#define C_WIN     1
#define C_PLANE   3
#define C_BOMB    1
#define C_GROUND  0
#define C_FLAME   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_BLDG    0
#define C_WIN     1
#define C_PLANE   0
#define C_BOMB    0
#define C_GROUND  0
#define C_FLAME   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_BLDG    0
#define C_WIN     1
#define C_PLANE   3
#define C_BOMB    1
#define C_GROUND  0
#define C_FLAME   3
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

static const int sfx_notes[5][8] = {
    {192,2,128,2,0,0,0,0},              /* ok */
    {500,4,0,0,0,0,0,0},                /* erro */
    {384,2,256,2,170,4,0,0},            /* encontro */
    {256,5,192,5,128,5,96,12},          /* vitoria */
    {128,6,192,6,384,14,764,8}          /* morte */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i], 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 4) {
        ay_noise(12, 8);
        beep(764, 9, 6);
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
 * Tela logica 128x192: HUD no topo, cidade de 16 predios de
 * 8 px de largura sobre o solo em y=184, andares de 8 px.
 * O aviao entra pela esquerda, desce 6 px a cada passagem e
 * solta uma bomba por vez; a explosao derruba dois andares
 * do predio atingido e um dos vizinhos. Bater num predio
 * custa uma vida; arrasar a cidade avanca de fase. */
#define GROUND_Y 184
#define FLOOR_H 8
#define NCOL 16
#define PLANE_W 16
#define PLANE_H 8
#define START_Y 20
#define DESCENT 6

/* estados: 0 titulo 1 jogo 2 ajuda 3 fim 4 pausa/mensagem */
int game_state;
int plane_x, plane_y;
int bomb_on, bomb_x, bomb_y, bomb_vx_fp, bomb_vy;
int score, hi_score, lives, level, cycles;
int floors_left, crashes, bombs_dropped, hits;
int deaths, extra_lives, msg_kind, pause_timer;
int wind, throttle;
int building_h[NCOL];

static int frame_no, prev_fire, pending, plane_acc, bomb_acc;
static int bomb_grav, redraw_needed;
static int next_extra = 5000;
static unsigned int rng_state;

static unsigned int rnd(void)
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

static int building_top(int col)
{
    return GROUND_Y - building_h[col] * FLOOR_H;
}

static void recount_floors(void)
{
    int i;
    floors_left = 0;
    for (i = 0; i < NCOL; i++)
        floors_left += building_h[i];
}

/* ---------------- desenho da cena ------------------------------- */

static void draw_building(int col)
{
    int x = col * 8, top = building_top(col), y;
    if (building_h[col] <= 0)
        return;
    rect(x, top, 8, GROUND_Y - top, C_BLDG);
    rect(x, top, 8, 1, C_TXT);
    /* janelas acesas em padrao fixo por predio/andar */
    for (y = top + 3; y < GROUND_Y - 2; y += FLOOR_H) {
        if ((col * 5 + y) & 4)
            rect(x + 1, y, 2, 2, C_WIN);
        if ((col * 3 + y) & 2)
            rect(x + 5, y, 2, 2, C_WIN);
    }
}

static void draw_static(void)
{
    int i;
    rect(0, GROUND_Y, 128, 8, C_GROUND);
    rect(0, GROUND_Y, 128, 1, C_TXT);
    for (i = 0; i < NCOL; i++)
        draw_building(i);
}

static void draw_plane(void)
{
    int x = plane_x, y = plane_y;
    int prop = (frame_no >> 1) & 1;
    rect(x + 2, y + 3, 12, 3, C_PLANE);         /* fuselagem */
    rect(x + 11, y + 2, 3, 2, C_TXT);          /* cabine */
    rect(x + 6, y + 1, 4, 2, C_PLANE);         /* asa */
    rect(x, y, 3, 3, C_PLANE);                 /* cauda */
    rect(x + 4, y + 6, 6, 1, C_TXT);           /* trem/bomba */
    if (prop)
        rect(x + 15, y, 1, 8, C_TXT);          /* helice */
    else
        rect(x + 15, y + 2, 1, 4, C_TXT);
}

static void draw_bomb(void)
{
    if (!bomb_on)
        return;
    rect(bomb_x, bomb_y, 3, 5, C_BOMB);
    rect(bomb_x, bomb_y, 3, 1, C_FLAME);
    plot(bomb_x + 1, bomb_y + 6, C_FLAME);
}

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect(0, 0, 128, 24, C_BG);
    num_to_str(buf, score);
    scat(buf, " V"); num_to_str(num, lives); scat(buf, num);
    scat(buf, " F"); num_to_str(num, level); scat(buf, num);
    scat(buf, " P"); num_to_str(num, floors_left); scat(buf, num);
    draw_text_xy(0, 0, buf, C_TXT, 1);
#else
    rect(0, 0, 128, 16, C_BG);
    scopy(buf, "PT ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " VID "); num_to_str(num, lives); scat(buf, num);
    scat(buf, " F"); num_to_str(num, level); scat(buf, num);
    draw_text_xy(2, 1, buf, C_TXT, 1);
    scopy(buf, "ANDARES ");
    num_to_str(num, floors_left); scat(buf, num);
    if (wind > 0) scat(buf, " VENTO >");
    if (wind < 0) scat(buf, " VENTO <");
    draw_text_xy(2, 9, buf, C_TXT, 1);
#endif
}

/* Fundo salvo sob aviao e bomba (bytes da VRAM), como nas
 * sequencias anteriores: restaurar e mais barato que
 * redesenhar a cidade a cada quadro. */
struct bg_save {
    int bx, by, bw, bh, valid;
    unsigned char data[96];
};
static struct bg_save bg_plane, bg_bomb;

static void bg_geometry(struct bg_save *b, int x, int y,
                        int w, int h)
{
    int x0 = x - 4, x1 = x + w + 4;
    int y0 = y - 2, y1 = y + h + 2;
    if (x0 < 0) x0 = 0;
    if (x1 > 128) x1 = 128;
    if (y0 < 0) y0 = 0;
    if (y1 > 192) y1 = 192;
    b->bx = x0 >> 2;
    b->bw = ((x1 + 3) >> 2) - b->bx;
#ifdef SG6
    b->by = y0 / 12;
    b->bh = (y1 - 1) / 12 - b->by + 1;
#else
    b->by = y0;
    b->bh = y1 - y0;
#endif
}

static void bg_save_at(struct bg_save *b, int x, int y,
                       int w, int h)
{
    int r, k = 0;
    unsigned char *src;
    bg_geometry(b, x, y, w, h);
    src = (unsigned char *)0x8000 + (b->by << 5) + b->bx;
    for (r = 0; r < b->bh; r++) {
        memcpy(b->data + k, src, b->bw);
        k += b->bw;
        src += 32;
    }
    b->valid = 1;
}

static void bg_restore(struct bg_save *b)
{
    int r, k = 0;
    unsigned char *dst;
    if (!b->valid)
        return;
    dst = (unsigned char *)0x8000 + (b->by << 5) + b->bx;
    for (r = 0; r < b->bh; r++) {
        memcpy(dst, b->data + k, b->bw);
        k += b->bw;
        dst += 32;
    }
    b->valid = 0;
}

static void draw_actors(void)
{
    if (bomb_on) {
        bg_save_at(&bg_bomb, bomb_x, bomb_y, 3, 7);
        draw_bomb();
    } else
        bg_bomb.valid = 0;
    bg_save_at(&bg_plane, plane_x, plane_y, PLANE_W, PLANE_H);
    draw_plane();
}

static void draw_scene(void)
{
    clear_screen();
    draw_static();
    draw_hud();
    bg_plane.valid = 0;
    bg_bomb.valid = 0;
    draw_actors();
}

/* ---------------- telas ----------------------------------------- */

static void draw_title(void)
{
    int i;
    clear_screen();
    draw_line(0, "BOMBER", C_TXT);
    draw_line(1, "ZX81 1982", C_TXT);
    /* cidadezinha de enfeite no titulo */
    for (i = 0; i < NCOL; i++)
        building_h[i] = 1 + ((i * 7) % 3);
    draw_static();
    draw_line(3, "ARRASSE CIDADE", C_TXT);
    draw_line(4, "ANTES DE BATER", C_TXT);
    draw_line(5, "DESCE POR VOLTA", C_TXT);
    draw_line(6, "M SOLTA BOMBA", C_TXT);
    draw_line(7, "O FREIA P ACEL", C_TXT);
    draw_line(8, "H AJUDA", C_TXT);
    draw_line(9, "M/FOGO COMECA", C_TXT);
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "BOMBA DERRUBA 2", C_TXT);
    draw_line(3, "ANDARES E VIZINHOS", C_TXT);
    draw_line(4, "ANDAR VALE 10", C_TXT);
    draw_line(5, "CIDADE LIMPA FASE", C_TXT);
    draw_line(6, "VENTO EMPURRA BOMBA", C_TXT);
    draw_line(7, "EXTRA AOS 5000", C_TXT);
    draw_line(9, "M OU FOGO VOLTA", C_TXT);
}

static void draw_msg(void)
{
    const char *s = "";
    if (msg_kind == 1) s = "BATEU NO PREDIO!";
    if (msg_kind == 2) s = "CIDADE ARRASADA!";
    if (msg_kind == 3) s = "VIDA EXTRA!";
    rect(0, 84, 128, 16, C_BG);
    draw_line(5, s, C_TXT);
}

static void draw_over(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(2, "FIM DE JOGO", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(5, buf, C_TXT);
    draw_line(8, "M OU FOGO VOLTA", C_TXT);
}

/* ---------------- partida --------------------------------------- */

static void reset_plane(void)
{
    plane_x = -PLANE_W;
    plane_y = START_Y;
    plane_acc = 0;
    bomb_on = 0;
    throttle = 0;
}

static void setup_level(void)
{
    int i, spread;
    rng_state = (unsigned int)(1234 + level * 777 + cycles * 331);
    spread = 5 + level;
    if (spread > 8) spread = 8;
    for (i = 0; i < NCOL; i++)
        building_h[i] = 3 + (rnd() % spread);
    wind = 0;
    if (level >= 2)
        wind = (int)((level * 7) % 3) - 1;
    recount_floors();
    reset_plane();
    draw_scene();
}

static void new_game(void)
{
    score = 0;
    lives = 3;
    level = 1;
    cycles = 0;
    crashes = 0;
    deaths = 0;
    bombs_dropped = 0;
    hits = 0;
    extra_lives = 0;
    next_extra = 5000;
    mirror_score();
    game_state = 1;
    setup_level();
}

static void start_pause(int kind, int action, int frames)
{
    msg_kind = kind;
    pending = action;           /* 1 renasce 2 proxima fase 3 fim */
    pause_timer = frames;
    game_state = 4;
    draw_scene();
    draw_msg();
}

static void crash(void)
{
    crashes++;
    deaths++;
    lives--;
    bomb_on = 0;
    sfx_doom();
    if (lives < 0) {
        if (score > hi_score) hi_score = score;
        mirror_score();
        start_pause(1, 3, 70);
    } else
        start_pause(1, 1, 70);
}

static void level_complete(void)
{
    int gained = 0;
    score += 100 * level;               /* bonus da cidade */
    while (score >= next_extra) {
        lives++;
        extra_lives++;
        next_extra += 5000;
        gained = 1;
    }
    mirror_score();
    sfx_fanfare();
    start_pause(gained ? 3 : 2, 2, 90);
}

static int speed_fp(void)
{
    int s = 4 + level - 1 + cycles + throttle;
    if (s < 2) s = 2;
    if (s > 9) s = 9;
    return s;
}

static void drop_bomb(void)
{
    if (bomb_on || plane_x < 0)
        return;
    bomb_on = 1;
    bomb_x = plane_x + 7;
    bomb_y = plane_y + PLANE_H;
    bomb_vx_fp = speed_fp() + wind;
    bomb_vy = 1;
    bomb_acc = 0;
    bomb_grav = 0;
    bombs_dropped++;
    sfx_bad();
}

static void explode(int col)
{
    int i, destroyed = 0;
    hits++;
    for (i = col - 1; i <= col + 1; i++) {
        int take;
        if (i < 0 || i >= NCOL)
            continue;
        take = (i == col) ? 2 : 1;
        if (take > building_h[i])
            take = building_h[i];
        building_h[i] -= take;
        destroyed += take;
    }
    score += destroyed * 10;
    mirror_score();
    recount_floors();
    redraw_needed = 1;
    sfx_enc();
    if (floors_left <= 0)
        level_complete();
}

static void update_bomb(void)
{
    int col;
    if (!bomb_on)
        return;
    bomb_acc += bomb_vx_fp;
    while (bomb_acc >= 4) {
        bomb_x++;
        bomb_acc -= 4;
    }
    while (bomb_acc < 0) {
        bomb_x--;
        bomb_acc += 4;
    }
    if (++bomb_grav >= 4) {
        bomb_grav = 0;
        if (bomb_vy < 5)
            bomb_vy++;
    }
    bomb_y += bomb_vy;
    if (bomb_x < 0 || bomb_x >= 128) {
        bomb_on = 0;
        redraw_needed = 1;
        return;
    }
    col = bomb_x >> 3;
    if (building_h[col] > 0
        && bomb_y + 6 >= building_top(col)) {
        bomb_on = 0;
        explode(col);
        return;
    }
    if (bomb_y + 6 >= GROUND_Y) {
        bomb_on = 0;
        redraw_needed = 1;
        sfx_bad();
    }
}

static void update_game(int input)
{
    int fire_now = control_joystick_mode
        ? input_fire_joy : input_fire_key;
    int col;

    frame_no++;
    redraw_needed = 0;

    if (input & MOVE_LEFT) {
        if (throttle > -2 && (frame_no & 7) == 0)
            throttle--;
    }
    if (input & MOVE_RIGHT) {
        if (throttle < 2 && (frame_no & 7) == 0)
            throttle++;
    }
    if (fire_now && !prev_fire)
        drop_bomb();
    prev_fire = fire_now;
    if (game_state != 1)
        return;

    plane_acc += speed_fp();
    while (plane_acc >= 4) {
        plane_x++;
        plane_acc -= 4;
    }
    if (plane_x >= 128) {
        plane_x = -PLANE_W;
        plane_y += DESCENT;
        if (plane_y + PLANE_H >= GROUND_Y) {
            crash();
            return;
        }
    }

    update_bomb();
    if (game_state != 1)
        return;
    if (redraw_needed) {
        draw_scene();
        return;
    }

    /* bateu num predio? nariz e centro do aviao */
    if (plane_x + PLANE_W > 0 && plane_x < 128) {
        col = (plane_x + PLANE_W - 1) >> 3;
        if (col >= 0 && col < NCOL && building_h[col] > 0
            && plane_y + PLANE_H >= building_top(col)) {
            crash();
            return;
        }
        col = (plane_x + 8) >> 3;
        if (col >= 0 && col < NCOL && building_h[col] > 0
            && plane_y + PLANE_H >= building_top(col)) {
            crash();
            return;
        }
    }

    bg_restore(&bg_plane);
    bg_restore(&bg_bomb);
    draw_actors();
}

static void update_pause(void)
{
    if (--pause_timer > 0)
        return;
    if (pending == 1) {
        reset_plane();
        game_state = 1;
        draw_scene();
    } else if (pending == 2) {
        level++;
        if (level > 9) {
            level = 1;
            cycles++;
        }
        game_state = 1;
        setup_level();
    } else {
        game_state = 3;
        draw_over();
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
    lives = 3;
    level = 1;
    game_state = 0;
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
            } else if (fire_edge && input_fire_key) {
                control_joystick_mode = 0;
                prev_fire = 1;
                new_game();
            } else if (fire_edge && input_fire_joy) {
                control_joystick_mode = 1;
                prev_fire = 1;
                new_game();
            }
        } else if (game_state == 2) {
            if (fire_edge) {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 1) {
            update_game(input);
        } else if (game_state == 4) {
            update_pause();
        } else if (game_state == 3) {
            if (fire_edge) {
                game_state = 0;
                draw_title();
            }
        }
        frame_wait();
    }
    return 0;
}
