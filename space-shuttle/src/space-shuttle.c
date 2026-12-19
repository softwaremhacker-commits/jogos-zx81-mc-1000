/*
 * SPACE SHUTTLE MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Space
 * Shuttle do Sinclair ZX81 (Accord Data International,
 * 1983, 16K, confirmado no catalogo Sinclair Library;
 * programas ZX81/TS1000 de navegacao do onibus espacial
 * tambem sao descritos publicamente): pilotar o onibus
 * espacial no lancamento ate a orbita, no encontro com
 * um satelite e no pouso final. Nenhuma ROM foi baixada
 * e nenhum codigo, desenho ou som do original foi
 * copiado; regras detalhadas, desenhos, valores e sons
 * sao originais, feitos para o hardware do MC-1000
 * (tres fases por missao, detritos, vento no pouso).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 14 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-13: modo de jogo do MC-1000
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
 * Sem soma de comparacoes booleanas (sccz80).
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
 * Tela logica 128x192, HUD no topo. Missao em tres fases:
 * 0 lancamento (subir ate a orbita), 1 encontro (capturar o
 * satelite devagar), 2 pouso (descer suave na pista, com
 * vento). Posicoes em ponto fixo de 1/16 px (x_fp/y_fp,
 * vx/vy idem). Detritos tiram casco; bater ou ficar sem
 * casco custa uma vida. */
#define GROUND_Y 180
#define SH_W 16
#define SH_H 16
#define REST_Y 164

/* estados: 0 titulo 1 jogo 2 ajuda 3 fim 4 pausa/mensagem */
int game_state;
int shuttle_x, shuttle_y, x_fp, y_fp, vx, vy;
int sat_x, sat_y, sat_fp, sat_vx;
int score, hi_score, lives, mission, phase;
int fuel, hull, wind, phase_timer;
int crashes, captures, landings, launches, thrusts;
int debris_hits, extra_lives, msg_kind;
int debris_x[3], debris_y[3];

static int frame_no, prev_fire, pending, pause_timer;
static int thrust_on, hit_cooldown, fuel_tick;
static int hud_score, hud_fuel, hud_hull, hud_lives;
static int next_extra = 2000;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int iabs(int v)
{
    return v < 0 ? -v : v;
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

static void add_score(int pts)
{
    score += pts;
    while (score >= next_extra) {
        lives++;
        extra_lives++;
        next_extra += 2000;
    }
    mirror_score();
}

/* ---------------- desenho da cena ------------------------------- */

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 28; i++)
        plot((i * 37 + mission * 11) % 128,
             20 + ((i * 53 + phase * 29) % 140), C_TXT);
}

static void draw_static(void)
{
    int i;
    draw_stars();
    if (phase != 1) {
        rect(0, GROUND_Y, 128, 12, C_GROUND);
        rect(0, GROUND_Y, 128, 1, C_TXT);
        if (phase == 0) {
            rect(50, GROUND_Y, 28, 3, C_TXT);   /* plataforma */
            rect(44, 128, 3, 52, C_BOMB);       /* torre */
            rect(44, 128, 10, 3, C_BOMB);
        } else {
            rect(40, GROUND_Y, 48, 4, C_TXT);   /* pista */
            for (i = 0; i < 6; i++)
                rect(44 + i * 8, GROUND_Y + 1, 4, 2, C_BG);
        }
    } else {
        rect(0, 184, 128, 8, C_GROUND);         /* Terra embaixo */
        rect(0, 184, 128, 2, C_TXT);
    }
    for (i = 0; i < 3; i++) {                   /* detritos */
        int dx = debris_x[i], dy = debris_y[i];
        rect(dx, dy + 3, 8, 2, C_FLAME);
        rect(dx + 3, dy, 2, 8, C_FLAME);
    }
}

static void draw_shuttle(void)
{
    int x = shuttle_x, y = shuttle_y;
    rect(x + 6, y, 4, 4, C_TXT);                /* nariz */
    rect(x + 5, y + 4, 6, 8, C_TXT);            /* fuselagem */
    rect(x + 7, y + 5, 2, 3, C_BG);             /* janela */
    rect(x, y + 9, 5, 4, C_PLANE);              /* asa esq */
    rect(x + 11, y + 9, 5, 4, C_PLANE);         /* asa dir */
    rect(x + 7, y + 9, 2, 4, C_PLANE);          /* leme */
    rect(x + 4, y + 12, 8, 3, C_PLANE);         /* motores */
    if (thrust_on) {
        rect(x + 6, y + 15, 4, 3, C_FLAME);     /* chama */
        plot(x + 7, y + 18, C_BOMB);
        plot(x + 8, y + 18, C_BOMB);
    }
}

static void draw_sat(void)
{
    if (phase != 1)
        return;
    rect(sat_x, sat_y + 2, 5, 5, C_BOMB);       /* painel esq */
    rect(sat_x + 9, sat_y + 2, 5, 5, C_BOMB);   /* painel dir */
    rect(sat_x + 5, sat_y + 3, 4, 3, C_TXT);    /* corpo */
    plot(sat_x + 6, sat_y, C_FLAME);
    plot(sat_x + 7, sat_y + 1, C_FLAME);
}

static void draw_hud(void)
{
    char buf[40], num[10];
    const char *names[3];
    names[0] = "LANC"; names[1] = "ENCONTRO"; names[2] = "POUSO";
#ifdef SG6
    rect(0, 0, 128, 24, C_BG);
    num_to_str(buf, score);
    scat(buf, " V"); num_to_str(num, lives); scat(buf, num);
    scat(buf, " M"); num_to_str(num, mission); scat(buf, num);
    draw_text_xy(0, 0, buf, C_TXT, 1);
    scopy(buf, names[phase]);
    scat(buf, " C"); num_to_str(num, fuel); scat(buf, num);
    scat(buf, " H"); num_to_str(num, hull); scat(buf, num);
    draw_text_xy(0, 6, buf, C_TXT, 1);
#else
    rect(0, 0, 128, 16, C_BG);
    scopy(buf, "PT ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " VID "); num_to_str(num, lives); scat(buf, num);
    scat(buf, " M"); num_to_str(num, mission); scat(buf, num);
    draw_text_xy(2, 1, buf, C_TXT, 1);
    scopy(buf, names[phase]);
    scat(buf, " COMB "); num_to_str(num, fuel); scat(buf, num);
    scat(buf, " CAS "); num_to_str(num, hull); scat(buf, num);
    if (phase == 2 && wind > 0) scat(buf, " >");
    if (phase == 2 && wind < 0) scat(buf, " <");
    draw_text_xy(2, 9, buf, C_TXT, 1);
#endif
}

/* Fundo salvo sob nave e satelite (bytes da VRAM), como nas
 * sequencias anteriores. */
struct bg_save {
    int bx, by, bw, bh, valid;
    unsigned char data[224];
};
static struct bg_save bg_sh, bg_sat;

static void bg_geometry(struct bg_save *b, int x, int y,
                        int w, int h)
{
    int x0 = x - 4, x1 = x + w + 4;
    int y0 = y - 2, y1 = y + h + 4;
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
    if (phase == 1) {
        bg_save_at(&bg_sat, sat_x, sat_y, 14, 9);
        draw_sat();
    } else
        bg_sat.valid = 0;
    bg_save_at(&bg_sh, shuttle_x, shuttle_y, SH_W, SH_H + 3);
    draw_shuttle();
}

static void draw_scene(void)
{
    clear_screen();
    draw_static();
    hud_score = score; hud_fuel = fuel;
    hud_hull = hull; hud_lives = lives;
    draw_hud();
    bg_sh.valid = 0;
    bg_sat.valid = 0;
    draw_actors();
}

/* ---------------- telas ----------------------------------------- */

static void draw_title(void)
{
    clear_screen();
    phase = 0;
    mission = 1;
    debris_x[0] = 6; debris_y[0] = 40;
    debris_x[1] = 114; debris_y[1] = 40;
    debris_x[2] = 6; debris_y[2] = 148;
    draw_static();
    shuttle_x = 56; shuttle_y = REST_Y; thrust_on = 0;
    draw_shuttle();
    draw_line(0, "SPACE SHUTTLE", C_TXT);
    draw_line(1, "ZX81 1983", C_TXT);
    draw_line(3, "LANCAMENTO", C_TXT);
    draw_line(4, "ENCONTRO", C_TXT);
    draw_line(5, "POUSO NA PISTA", C_TXT);
    draw_line(7, "H AJUDA", C_TXT);
    draw_line(8, "M/FOGO COMECA", C_TXT);
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "Q/M PROPULSAO", C_TXT);
    draw_line(3, "O/P DIRECAO", C_TXT);
    draw_line(4, "A FREIA", C_TXT);
    draw_line(5, "SUBA A ORBITA", C_TXT);
    draw_line(6, "PEGUE SATELITE", C_TXT);
    draw_line(7, "DEVAGAR!", C_TXT);
    draw_line(8, "POUSE SUAVE", C_TXT);
    draw_line(9, "EVITE DETRITOS", C_TXT);
    draw_line(10, "M/FOGO VOLTA", C_TXT);
}

static void draw_msg(void)
{
    const char *s = "";
    if (msg_kind == 1) s = "ORBITA OK +200";
    if (msg_kind == 2) s = "SATELITE OK!";
    if (msg_kind == 3) s = "POUSO OK!";
    if (msg_kind == 4) s = "BATEU!";
    if (msg_kind == 5) s = "TEMPO ESGOTADO";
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
    scopy(buf, "MISSOES ");
    num_to_str(num, landings); scat(buf, num);
    draw_line(6, buf, C_TXT);
    draw_line(8, "M/FOGO VOLTA", C_TXT);
}

/* ---------------- partida --------------------------------------- */

static void setup_phase(int p)
{
    int i;
    phase = p;
    rng_state = (unsigned int)(4321 + mission * 913 + p * 371);
    vx = 0; vy = 0; thrust_on = 0; hit_cooldown = 0;
    phase_timer = 2700;
    wind = 0;
    if (p == 0) {
        x_fp = 56 << 4; y_fp = REST_Y << 4; fuel = 120;
    } else if (p == 1) {
        x_fp = 20 << 4; y_fp = 96 << 4; fuel = 80;
        sat_fp = 84 << 4; sat_y = 72;
        sat_vx = 6 + mission * 2;
        if (sat_vx > 14) sat_vx = 14;
    } else {
        x_fp = 16 << 4; y_fp = 28 << 4; fuel = 60;
        vx = 14;
        if (mission >= 2)
            wind = (int)((mission * 5) % 3) - 1;
    }
    shuttle_x = x_fp >> 4; shuttle_y = y_fp >> 4;
    sat_x = sat_fp >> 4;
    for (i = 0; i < 3; i++) {
        debris_x[i] = 8 + (rnd() % 104);
        debris_y[i] = 40 + (rnd() % 104);
        if (iabs(debris_x[i] - shuttle_x) < 24)
            debris_x[i] = (debris_x[i] + 56) % 112;
        if (phase == 1 && iabs(debris_y[i] - sat_y) < 16)
            debris_y[i] += 32;
    }
    draw_scene();
}

static void new_game(void)
{
    score = 0;
    lives = 3;
    mission = 1;
    hull = 100;
    crashes = 0;
    captures = 0;
    landings = 0;
    launches = 0;
    thrusts = 0;
    debris_hits = 0;
    extra_lives = 0;
    next_extra = 2000;
    mirror_score();
    game_state = 1;
    setup_phase(0);
}

static void start_pause(int kind, int action, int frames)
{
    msg_kind = kind;
    pending = action;   /* 1 encontro 2 pouso 3 prox missao
                           4 renasce 5 fim */
    pause_timer = frames;
    game_state = 4;
    draw_scene();
    draw_msg();
}

static void crash(int kind)
{
    crashes++;
    lives--;
    thrust_on = 0;
    sfx_doom();
    if (lives < 0) {
        if (score > hi_score) hi_score = score;
        mirror_score();
        start_pause(kind, 5, 80);
    } else {
        hull = 100;
        start_pause(kind, 4, 80);
    }
}

static void damage(int pts)
{
    hull -= pts;
    hit_cooldown = 90;
    sfx_bad();
    if (hull <= 0) {
        hull = 0;
        crash(4);
    }
}

static void update_game(int input)
{
    int fire_now = control_joystick_mode
        ? input_fire_joy : input_fire_key;
    int i, cx, cy;

    frame_no++;
    if (hit_cooldown > 0) hit_cooldown--;

    if (input & MOVE_LEFT) vx -= 2;
    if (input & MOVE_RIGHT) vx += 2;
    thrust_on = 0;
    if (((input & MOVE_UP) || fire_now) && fuel > 0) {
        vy -= 3;
        thrust_on = 1;
        thrusts++;
        if (++fuel_tick >= 3) {
            fuel_tick = 0;
            fuel--;
        }
    }
    if (input & MOVE_DOWN) vy += 2;
    prev_fire = fire_now;

    if (phase != 1)
        vy += 1;                        /* gravidade */
    if (phase == 2 && wind != 0 && (frame_no & 15) == 0)
        vx += wind;
    if ((frame_no & 7) == 0) {          /* arrasto leve */
        if (vx > 0) vx--;
        if (vx < 0) vx++;
        if (phase == 1) {
            if (vy > 0) vy--;
            if (vy < 0) vy++;
        }
    }
    if (vx > 40) vx = 40;
    if (vx < -40) vx = -40;
    if (vy > 40) vy = 40;
    if (vy < -48) vy = -48;

    x_fp += vx;
    y_fp += vy;
    if (x_fp < 0) { x_fp = 0; vx = 0; }
    if (x_fp > (112 << 4)) { x_fp = 112 << 4; vx = 0; }
    if (y_fp < (20 << 4)) { y_fp = 20 << 4; if (vy < 0) vy = 0; }
    shuttle_x = x_fp >> 4;
    shuttle_y = y_fp >> 4;

    if (phase == 1) {
        sat_fp += sat_vx;
        if (sat_fp < (6 << 4)) { sat_fp = 6 << 4; sat_vx = -sat_vx; }
        if (sat_fp > (108 << 4)) {
            sat_fp = 108 << 4; sat_vx = -sat_vx;
        }
        sat_x = sat_fp >> 4;
        sat_y = 72 + ((frame_no >> 4) & 7) - 4;
        if (shuttle_y > 164) {
            y_fp = 164 << 4; shuttle_y = 164; vy = 0;
        }
    }

    /* detritos */
    cx = shuttle_x + 8; cy = shuttle_y + 8;
    if (hit_cooldown == 0) {
        for (i = 0; i < 3; i++) {
            if (iabs(cx - (debris_x[i] + 4)) < 10
                && iabs(cy - (debris_y[i] + 4)) < 10) {
                debris_hits++;
                damage(25);
                if (game_state != 1)
                    return;
                vx = -vx;
                break;
            }
        }
    }

    /* objetivos por fase */
    if (phase == 0 && shuttle_y <= 30) {
        launches++;
        add_score(200);
        sfx_fanfare();
        start_pause(1, 1, 80);
        return;
    }
    if (phase == 1
        && iabs(cx - (sat_x + 7)) < 12
        && iabs(cy - (sat_y + 4)) < 10) {
        if (iabs(vx) <= 20 && iabs(vy) <= 20) {
            captures++;
            add_score(300);
            sfx_fanfare();
            start_pause(2, 2, 80);
        } else if (hit_cooldown == 0) {
            damage(25);
            if (game_state != 1)
                return;
            vx = -vx;
            vy = -vy;
        }
        if (game_state != 1)
            return;
    }
    if (shuttle_y >= REST_Y && phase != 1) {
        shuttle_y = REST_Y;
        y_fp = REST_Y << 4;
        if (phase == 0) {
            if (vy > 26)
                crash(4);
            else
                vy = 0;
            if (game_state != 1)
                return;
        } else {
            if (shuttle_x >= 40 && shuttle_x <= 72
                && vy <= 22 && iabs(vx) <= 20) {
                landings++;
                add_score(400 + fuel);
                hull += 25;
                if (hull > 100) hull = 100;
                sfx_fanfare();
                start_pause(3, 3, 90);
            } else
                crash(4);
            return;
        }
    }

    if (--phase_timer <= 0) {
        crash(5);
        return;
    }

    bg_restore(&bg_sh);
    bg_restore(&bg_sat);
    if (score != hud_score || hull != hud_hull
        || lives != hud_lives || (frame_no % 45) == 0) {
        hud_score = score; hud_fuel = fuel;
        hud_hull = hull; hud_lives = lives;
        draw_hud();
    }
    draw_actors();
}

static void update_pause(void)
{
    if (--pause_timer > 0)
        return;
    if (pending == 1) {
        setup_phase(1);
        game_state = 1;
    } else if (pending == 2) {
        setup_phase(2);
        game_state = 1;
    } else if (pending == 3) {
        mission++;
        setup_phase(0);
        game_state = 1;
    } else if (pending == 4) {
        setup_phase(phase);
        game_state = 1;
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
    mission = 1;
    phase = 0;
    hull = 100;
    fuel = 120;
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
