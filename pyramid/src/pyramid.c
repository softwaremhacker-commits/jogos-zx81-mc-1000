/*
 * PYRAMID MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Pyramid
 * (J.K. Greye Software, Sinclair ZX81 16K, segundo programa
 * da Games Tape 2, com Starfighter e Artist): o classico
 * quebra-cabeca da piramide de nove camadas que deve ser
 * movida da base A para a base B passando pela C, camada
 * por camada, com minimo de 511 movimentos; as teclas
 * A, B e C escolhem as bases e o computador move a camada
 * do topo. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado; desenhos e sons
 * sao originais, feitos para o hardware do MC-1000.
 * Adaptacoes declaradas no README (escolha de 3 a 9
 * camadas, desfazer, recomecar e cursor de joystick).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 13 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-12: modo de jogo do MC-1000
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

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_PEG     1
#define C_BASE    0
#define C_MARK    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_PEG     0
#define C_BASE    0
#define C_MARK    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_PEG     1
#define C_BASE    0
#define C_MARK    3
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
 * Torre de Hanoi como no original: piramide de camadas na
 * base A, mover para a base B usando a C, uma camada por
 * vez, nunca uma maior sobre uma menor. Padrao fiel: 9
 * camadas, minimo de 511 movimentos. Adaptacoes declaradas:
 * escolher 3 a 9 camadas no titulo (partida mais curta),
 * desfazer com U, recomecar com R e cursor de joystick. */
#define BASE_Y 160
#define LAYER_H 10
#define MAX_LAYERS 9

/* estados: 0 titulo 1 jogo 2 ajuda 3 vitoria */
int game_state;
int layers, moves, min_moves, selected, cursor_pad;
int illegal, undos, wins, best_excess, score, hi_score;
int stack_h[3];
int disk_pad[10];               /* indice = tamanho 1..9 */
static int stack_disk[3][9];
static unsigned char hist_from[1024];
static unsigned char hist_to[1024];
static int hist_len;
static const int pad_x[3] = {22, 64, 106};
static const char pad_name[3] = {'A', 'B', 'C'};

static void mirror_score(void)
{
    int v = moves;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    v = best_excess;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0124 = (unsigned char)v;
    score = moves;
    hi_score = best_excess;
}

static unsigned char layer_color(int size)
{
#if defined(MONO)
    (void)size;
    return 0;
#else
    int m = size % 3;
    if (m == 0) return 0;       /* verde */
    if (m == 1) return 3;       /* vermelho */
    return 1;                   /* amarelo */
#endif
}

static void draw_disk(int size, int cx, int y)
{
    int w = 7 + size * 3;       /* 10..34 */
    rect(cx - w / 2, y, w, LAYER_H - 2, layer_color(size));
#ifdef MONO
    if (size & 1)
        rect(cx - w / 2 + 2, y + 3, w - 4, 2, 1);
#else
    rect(cx - w / 2 + 2, y + 2, w - 4, 2, C_TXT);
#endif
}

static void draw_pads(void)
{
    int p, i, y;
    for (p = 0; p < 3; p++) {
        rect(pad_x[p] - 1, 72, 3, BASE_Y - 72, C_PEG);
        rect(pad_x[p] - 19, BASE_Y, 38, 4, C_BASE);
        if (p == cursor_pad && game_state == 1) {
            rect(pad_x[p] - 4, 58, 9, 3, C_MARK);
            rect(pad_x[p] - 2, 61, 5, 3, C_MARK);
            rect(pad_x[p], 64, 1, 3, C_MARK);
        }
        if (p == selected)
            rect(pad_x[p] - 19, BASE_Y + 6, 38, 3, C_MARK);
        for (i = 0; i < stack_h[p]; i++) {
            int size = stack_disk[p][i];
            y = BASE_Y - (i + 1) * LAYER_H;
            if (p == selected && i == stack_h[p] - 1)
                y = 40;         /* camada erguida */
            draw_disk(size, pad_x[p], y);
        }
        {
            char buf[2];
            buf[0] = pad_name[p];
            buf[1] = 0;
#ifdef SG6
            draw_text_xy(pad_x[p] / 2 - 1, 42, buf, C_TXT, 1);
#else
            draw_text_xy(pad_x[p] - 4, BASE_Y + 12, buf,
                         C_TXT, 2);
#endif
        }
    }
}

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    scopy(buf, "MOV ");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, "/"); num_to_str(num, min_moves); scat(buf, num);
    draw_text_xy(0, 0, buf, C_TXT, 1);
#else
    scopy(buf, "MOV ");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, " MIN "); num_to_str(num, min_moves); scat(buf, num);
    scat(buf, " CAM "); num_to_str(num, layers); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    if (selected >= 0) {
        scopy(buf, "DE ");
        num[0] = pad_name[selected]; num[1] = 0; scat(buf, num);
        scat(buf, " PARA ?");
    } else
        scopy(buf, "A B OU C: ORIGEM");
    draw_text_xy(2, 12, buf, C_TXT, 1);
    draw_text_xy(2, 184, "U DESFAZ R RECOMECA", C_TXT, 1);
#endif
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_pads();
}

static void setup_game(void)
{
    int i;
    moves = 0;
    illegal = 0;
    undos = 0;
    selected = -1;
    cursor_pad = 0;
    hist_len = 0;
    min_moves = (1 << layers) - 1;
    for (i = 0; i < 3; i++)
        stack_h[i] = 0;
    for (i = layers; i >= 1; i--) {
        stack_disk[0][stack_h[0]++] = i;
        disk_pad[i] = 0;
    }
    mirror_score();
    game_state = 1;
    draw_scene();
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

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "PYRAMID", C_TXT);
    draw_line(1, "ZX81 TAPE 2", C_TXT);
    scopy(buf, "CAMADAS ");
    num_to_str(num, layers); scat(buf, num);
    scat(buf, " MIN ");
    num_to_str(num, (1 << layers) - 1); scat(buf, num);
#ifdef SG6
    scopy(buf, "CAM ");
    num_to_str(num, layers); scat(buf, num);
    scat(buf, " MIN ");
    num_to_str(num, (1 << layers) - 1); scat(buf, num);
    draw_small_centered(12, buf);
#else
    draw_small_centered(36, buf);
    draw_small_centered(46, "O/P CAMADAS H AJUDA");
    draw_small_centered(184, "M/FOGO COMECA");
#endif
    /* piramide de enfeite na base A, como na partida */
    stack_h[0] = 0; stack_h[1] = 0; stack_h[2] = 0;
    for (i = layers; i >= 1; i--)
        stack_disk[0][stack_h[0]++] = i;
    selected = -1;
    cursor_pad = 0;
    draw_pads();
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "MOVA A PIRAMIDE", C_TXT);
    draw_line(3, "DE A PARA B VIA C", C_TXT);
    draw_line(4, "UMA CAMADA POR VEZ", C_TXT);
    draw_line(5, "MAIOR NAO VAI SOBRE", C_TXT);
    draw_line(6, "MENOR. 9 CAMADAS:", C_TXT);
    draw_line(7, "MINIMO 511 MOV", C_TXT);
    draw_line(8, "A B C OU 1 2 3", C_TXT);
    draw_line(9, "U DESFAZ R RECOMECA", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
}

static void draw_win(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_pads();
    draw_line(0, "PIRAMIDE EM B!", C_TXT);
    scopy(buf, "MOV ");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, " MIN ");
    num_to_str(num, min_moves); scat(buf, num);
    draw_line(1, buf, C_TXT);
    if (moves == min_moves)
        draw_line(2, "PERFEITO!", C_TXT);
    else {
        scopy(buf, "EXCESSO ");
        num_to_str(num, moves - min_moves); scat(buf, num);
        draw_line(2, buf, C_TXT);
    }
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
}

static void do_move(int from, int to)
{
    int size = stack_disk[from][stack_h[from] - 1];
    stack_h[from]--;
    stack_disk[to][stack_h[to]++] = size;
    disk_pad[size] = to;
    if (hist_len < 1024) {
        hist_from[hist_len] = (unsigned char)from;
        hist_to[hist_len] = (unsigned char)to;
        hist_len++;
    }
    moves++;
    selected = -1;
    cursor_pad = to;
    mirror_score();
    if (stack_h[1] == layers) {
        int excess = moves - min_moves;
        wins++;
        if (best_excess < 0 || excess < best_excess)
            best_excess = excess;
        mirror_score();
        game_state = 3;
        draw_win();
        sfx_fanfare();
    } else {
        draw_scene();
        sfx_ok();
    }
}

static void pick_pad(int p)
{
    cursor_pad = p;
    if (selected < 0) {
        if (stack_h[p] == 0) {
            illegal++;
            draw_scene();
            sfx_bad();
            return;
        }
        selected = p;
        draw_scene();
        sfx_enc();
        return;
    }
    if (p == selected) {        /* cancela */
        selected = -1;
        draw_scene();
        sfx_bad();
        return;
    }
    if (stack_h[p] > 0
        && stack_disk[p][stack_h[p] - 1]
           < stack_disk[selected][stack_h[selected] - 1]) {
        illegal++;              /* maior sobre menor: mantem */
        draw_scene();
        sfx_bad();
        return;
    }
    do_move(selected, p);
}

static void undo_move(void)
{
    int from, to, size;
    if (hist_len == 0) {
        sfx_bad();
        return;
    }
    hist_len--;
    from = hist_from[hist_len];
    to = hist_to[hist_len];
    size = stack_disk[to][stack_h[to] - 1];
    stack_h[to]--;
    stack_disk[from][stack_h[from]++] = size;
    disk_pad[size] = from;
    if (moves > 0)
        moves--;
    undos++;
    selected = -1;
    cursor_pad = from;
    mirror_score();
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
    layers = 9;                 /* fiel ao original */
    moves = 0;
    min_moves = 511;
    selected = -1;
    cursor_pad = 0;
    wins = 0;
    best_excess = -1;
    score = 0;
    hi_score = -1;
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
                game_state = 2;
                draw_help();
            } else if (ev_char >= '3' && ev_char <= '8') {
                layers = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'O') {
                if (layers > 3) layers--;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'P') {
                if (layers < 9) layers++;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                /* fogo do joystick (tecla 9 divide a linha) */
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 2 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 1) {
            if (control_joystick_mode) {
                if ((input & MOVE_LEFT) && !(prev_joy & MOVE_LEFT)) {
                    if (cursor_pad > 0) cursor_pad--;
                    draw_scene();
                } else if ((input & MOVE_RIGHT)
                           && !(prev_joy & MOVE_RIGHT)) {
                    if (cursor_pad < 2) cursor_pad++;
                    draw_scene();
                } else if ((input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE))
                    pick_pad(cursor_pad);
            } else if (ev_char == 'A' || ev_char == '1')
                pick_pad(0);
            else if (ev_char == 'B' || ev_char == '2')
                pick_pad(1);
            else if (ev_char == 'C' || ev_char == '3')
                pick_pad(2);
            else if (ev_char == 'U')
                undo_move();
            else if (ev_char == 'R')
                setup_game();
            else if (ev_char == 'O') {
                if (cursor_pad > 0) cursor_pad--;
                draw_scene();
            } else if (ev_char == 'P') {
                if (cursor_pad < 2) cursor_pad++;
                draw_scene();
            } else if (ev_char == 'M' || ev_char == '\\')
                pick_pad(cursor_pad);
        }
        frame_wait();
    }
    return 0;
}
