/*
 * ROCKET MAN MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do classico do
 * Sinclair ZX81 16K Rocket Man (Software Farm, 1984, de
 * Julian Chappell): os diamantes ficam em salientes a
 * esquerda, separados das plataformas e escadas da direita
 * por um trecho de agua com tubaroes; recolha latas de
 * combustivel nas plataformas, ligue a mochila-foguete e
 * voe ate os diamantes sem ficar sem combustivel sobre a
 * agua, fugindo do Bubloid que persegue o jogador. Seis
 * fases com arranjos diferentes; nas fases 4 a 6 a mochila
 * e as latas viram um abutre e pernas de carneiro. Tres
 * tipos de Bubloid se revezam, cada um mais rapido. Lata
 * vale 100, diamante 1000 e ha vida extra a cada 10000
 * pontos, entregue ao completar a fase. Nenhuma ROM foi
 * baixada e nenhum codigo, desenho ou som do original foi
 * copiado; arranjos, desenhos e sons sao originais, feitos
 * para o hardware do MC-1000.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 11 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-10: modo de jogo do MC-1000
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
#define C_PLAT    0
#define C_LADDER  1
#define C_PLAYER  3
#define C_SKIN    1
#define C_DIAMOND 1
#define C_CAN     3
#define C_BUB     2
#define C_WATER   2
#define C_FLAME   1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_PLAT    0
#define C_LADDER  0
#define C_PLAYER  0
#define C_SKIN    1
#define C_DIAMOND 0
#define C_CAN     0
#define C_BUB     0
#define C_WATER   0
#define C_FLAME   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_PLAT    0
#define C_LADDER  1
#define C_PLAYER  3
#define C_SKIN    1
#define C_DIAMOND 1
#define C_CAN     3
#define C_BUB     0
#define C_WATER   0
#define C_FLAME   1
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
 * Tela logica 128x192: HUD no topo, tres salientes com
 * diamantes a esquerda (x 2..22), agua com tubaroes embaixo
 * e a partir de x 24, cinco plataformas com escadas a
 * direita. Arranjos originais por fase. */
#define WATER_Y 176
#define PLAYER_W 8
#define PLAYER_H 12

static const unsigned char plat_y[5] = {48, 76, 104, 132, 160};
static const unsigned char plat_x0[6][5] = {
    {64, 56, 70, 58, 54}, {58, 72, 56, 76, 54},
    {72, 54, 78, 56, 60}, {60, 78, 54, 70, 54},
    {76, 56, 66, 54, 64}, {54, 68, 58, 80, 56}
};
static const unsigned char plat_x1[6][5] = {
    {124, 110, 126, 112, 126}, {112, 126, 108, 126, 120},
    {126, 104, 126, 110, 126}, {118, 126, 106, 124, 112},
    {126, 108, 122, 106, 126}, {104, 126, 112, 126, 118}
};
static const unsigned char ladder_x[6][4] = {
    {80, 96, 84, 100}, {92, 84, 96, 88},
    {88, 92, 84, 96}, {96, 88, 92, 84},
    {92, 84, 88, 96}, {84, 96, 88, 92}
};
static const unsigned char ledge_row[3] = {0, 2, 4};
/* posicao da lata/perna em cada fileira, por fase */
static const unsigned char can_pos[6][4] = {
    {87, 64, 99, 74},
    {98, 97, 70, 83},
    {91, 66, 85, 68},
    {92, 111, 66, 99},
    {99, 62, 83, 70},
    {60, 115, 98, 107},
};

/* estados: 0 titulo 1 jogo 2 ajuda 3 fim 4 pausa/mensagem */
int game_state;
int player_x, player_y;
int bub_x, bub_y;
int score, hi_score, lives, level, cycles;
int fuel, diamonds, flying, climbing, facing;
int deaths, extra_lives, msg_kind, pause_timer;
int invuln_timer, bub_type;

static int standing;        /* -1 ar, 0..4 plataforma, 10..12 saliente */
static int can_x[4], can_on[4], dia_on[3];
static int frame_no, prev_fire, pending, bub_timer, bub_age;
static int fuel_tick, walk_anim, climb_lad, collected;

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

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw <= bx) return 0;
    if (bx + bw <= ax) return 0;
    if (ay + ah <= by) return 0;
    if (by + bh <= ay) return 0;
    return 1;
}

/* ---------------- desenho da cena ------------------------------- */

static void draw_static(void)
{
    int i, x;
    /* agua com ondas e barbatana de tubarao */
    rect(0, WATER_Y, 128, 16, C_WATER);
    for (x = 2; x < 128; x += 16)
        rect(x, WATER_Y + 3, 5, 1, C_TXT);
    for (x = 7; x < 128; x += 22)
        rect(x, WATER_Y + 9, 5, 1, C_TXT);
    rect(34, WATER_Y - 4, 2, 4, C_TXT);
    rect(36, WATER_Y - 2, 2, 2, C_TXT);
    rect(88, WATER_Y - 4, 2, 4, C_TXT);
    rect(90, WATER_Y - 2, 2, 2, C_TXT);
    /* salientes dos diamantes */
    for (i = 0; i < 3; i++) {
        int y = plat_y[ledge_row[i]];
        rect(2, y, 21, 4, C_PLAT);
        rect(2, y, 21, 1, C_TXT);
        rect(4, y + 4, 3, 6, C_PLAT);
    }
    /* plataformas */
    for (i = 0; i < 5; i++) {
        int x0 = plat_x0[level - 1][i];
        int x1 = plat_x1[level - 1][i];
        rect(x0, plat_y[i], x1 - x0, 4, C_PLAT);
        rect(x0, plat_y[i], x1 - x0, 1, C_TXT);
    }
    /* escadas entre plataformas vizinhas */
    for (i = 0; i < 4; i++) {
        int lx = ladder_x[level - 1][i];
        int y;
        rect(lx, plat_y[i], 1, plat_y[i + 1] - plat_y[i], C_LADDER);
        rect(lx + 5, plat_y[i], 1, plat_y[i + 1] - plat_y[i],
             C_LADDER);
        for (y = plat_y[i] + 4; y < plat_y[i + 1]; y += 6)
            rect(lx, y, 6, 1, C_LADDER);
    }
}

static void draw_diamond(int x, int y)
{
    rect(x + 3, y, 2, 1, C_DIAMOND);
    rect(x + 1, y + 1, 6, 2, C_DIAMOND);
    rect(x, y + 3, 8, 2, C_DIAMOND);
    rect(x + 1, y + 5, 6, 2, C_DIAMOND);
    rect(x + 3, y + 7, 2, 1, C_DIAMOND);
}

static void draw_can(int x, int y)
{
    if (level >= 4) {                   /* perna de carneiro */
        rect(x, y, 6, 4, C_CAN);
        rect(x + 4, y + 4, 2, 3, C_SKIN);
        rect(x + 3, y + 7, 4, 1, C_SKIN);
    } else {                            /* lata de combustivel */
        rect(x + 2, y, 2, 2, C_TXT);
        rect(x, y + 2, 6, 6, C_CAN);
        rect(x + 1, y + 4, 4, 1, C_TXT);
    }
}

static void draw_items(void)
{
    int i;
    for (i = 0; i < 3; i++)
        if (dia_on[i])
            draw_diamond(9, plat_y[ledge_row[i]] - 10);
    for (i = 0; i < 4; i++)
        if (can_on[i])
            draw_can(can_x[i], plat_y[i] - 8);
}

static void draw_bubloid(void)
{
    unsigned char c = C_BUB;
    if (bub_type == 1) c = C_CAN;
    if (bub_type == 2) c = C_TXT;
#ifdef MONO
    c = C_BUB;
#endif
    rect(bub_x + 2, bub_y, 6, 2, c);
    rect(bub_x, bub_y + 2, 10, 6, c);
    rect(bub_x + 2, bub_y + 8, 6, 2, c);
    rect(bub_x + 2, bub_y + 3, 2, 2, C_BG);
    rect(bub_x + 6, bub_y + 3, 2, 2, C_BG);
    rect(bub_x + 3, bub_y + 7, 4, 1, C_BG);
}

static void draw_player(void)
{
    int x = player_x, y = player_y;
    if (invuln_timer > 0 && (frame_no & 4) && game_state == 1)
        return;                         /* pisca ao renascer */
    if (level >= 4) {                   /* abutre */
        int flap = (frame_no >> 2) & 1;
        rect(x + 2, y + 4, 5, 4, C_PLAYER);     /* corpo */
        rect(x + 6, y + 2, 3, 3, C_SKIN);       /* cabeca */
        plot(x + 9, y + 3, C_TXT);              /* bico */
        if (flying && flap) {
            rect(x - 3, y, 6, 2, C_PLAYER);
            rect(x + 5, y, 6, 2, C_PLAYER);
        } else {
            rect(x - 3, y + 5, 6, 2, C_PLAYER);
            rect(x + 5, y + 5, 6, 2, C_PLAYER);
        }
        rect(x + 3, y + 8, 1, 4, C_TXT);
        rect(x + 5, y + 8, 1, 4, C_TXT);
        return;
    }
    /* mochila-foguete atras */
    rect(x + (facing > 0 ? 0 : 6), y + 3, 2, 6, C_TXT);
    if (flying) {
        rect(x + (facing > 0 ? 0 : 6), y + 9, 2, 3, C_FLAME);
        plot(x + (facing > 0 ? 0 : 7), y + 12, C_CAN);
    }
    rect(x + 2, y, 4, 3, C_SKIN);               /* cabeca */
    rect(x + 2, y, 4, 1, C_CAN);                /* capacete */
    rect(x + 2, y + 3, 4, 5, C_PLAYER);         /* tronco */
    if (climbing || flying) {
        rect(x + 2, y + 8, 1, 4, C_PLAYER);
        rect(x + 5, y + 8, 1, 4, C_PLAYER);
    } else if (walk_anim & 1) {
        rect(x + 1, y + 8, 2, 4, C_PLAYER);
        rect(x + 5, y + 8, 2, 3, C_PLAYER);
    } else {
        rect(x + 2, y + 8, 2, 3, C_PLAYER);
        rect(x + 5, y + 8, 2, 4, C_PLAYER);
    }
}

static void draw_fuel_bar(void);

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect(0, 0, 128, 28, C_BG);
    num_to_str(buf, score);
    scat(buf, " V"); num_to_str(num, lives); scat(buf, num);
    scat(buf, " F"); num_to_str(num, level); scat(buf, num);
    scat(buf, " D"); num_to_str(num, diamonds); scat(buf, num);
    draw_text_xy(0, 0, buf, C_TXT, 1);
#else
    rect(0, 0, 128, 16, C_BG);
    scopy(buf, "PT ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " VID "); num_to_str(num, lives); scat(buf, num);
    scat(buf, " F"); num_to_str(num, level); scat(buf, num);
    scat(buf, " D"); num_to_str(num, diamonds); scat(buf, "-3");
    draw_text_xy(2, 1, buf, C_TXT, 1);
    draw_text_xy(104, 8, level >= 4 ? "CARNE" : "COMB", C_TXT, 1);
#endif
    draw_fuel_bar();
}

static void draw_fuel_bar(void)
{
#ifdef SG6
    rect(2, 24, 100, 4, C_TXT);
    if (fuel > 0)
        rect(2, 24, fuel, 4, C_CAN);
#else
    rect(2, 12, 100, 3, C_TXT);
    if (fuel > 0)
        rect(2, 12, fuel, 3, C_CAN);
#endif
}

/* Fundo salvo sob cada ator (bytes da VRAM): restaurar e
 * muito mais barato que redesenhar o cenario a cada quadro.
 * CG6/RG6: byte = 4 pixels logicos, fileira = y. SG6: byte
 * = celula de 2x3 elementos, fileira de celulas = y/12. */
struct bg_save {
    int bx, by, bw, bh, valid;
    unsigned char data[112];
};
static struct bg_save bg_player, bg_bub;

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
    bg_save_at(&bg_bub, bub_x, bub_y, 10, 10);
    draw_bubloid();
    bg_save_at(&bg_player, player_x, player_y,
               PLAYER_W, PLAYER_H);
    draw_player();
}

static void draw_scene(void)
{
    clear_screen();
    draw_static();
    draw_items();
    draw_hud();
    bg_player.valid = 0;
    bg_bub.valid = 0;
    draw_actors();
}


/* ---------------- telas ----------------------------------------- */

static void draw_title(void)
{
    clear_screen();
    draw_line(0, "ROCKET MAN", C_TXT);
    draw_line(1, "ZX81 1984", C_TXT);
    draw_diamond(16, 52);
    draw_diamond(104, 52);
    draw_line(3, "PEGUE DIAMANTES", C_TXT);
    draw_line(4, "RECOLHA LATAS", C_TXT);
    draw_line(5, "VOE NA AGUA", C_TXT);
    draw_line(6, "FUJA DO BUBLOID", C_TXT);
    draw_line(8, "Q A O P MOVE", C_TXT);
    draw_line(9, "M LIGA FOGUETE", C_TXT);
    draw_line(10, "H AJUDA", C_TXT);
    draw_line(11, "M/FOGO COMECA", C_TXT);
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "LATAS VALEM 100", C_TXT);
    draw_line(3, "DIAMANTE 1000", C_TXT);
    draw_line(4, "SEM COMBUSTIVEL", C_TXT);
    draw_line(5, "NA AGUA SPLASH", C_TXT);
    draw_line(6, "FASE 4-6 ABUTRE", C_TXT);
    draw_line(7, "PERNAS CARNEIRO", C_TXT);
    draw_line(8, "EXTRA AOS 10000", C_TXT);
    draw_line(10, "M OU FOGO VOLTA", C_TXT);
}

static void draw_msg(void)
{
    const char *s = "";
    if (msg_kind == 1) s = "SPLASH!";
    if (msg_kind == 2) s = "O BUBLOID PEGOU!";
    if (msg_kind == 3) s = "FASE COMPLETA!";
    if (msg_kind == 4) s = "VIDA EXTRA!";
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

static void reset_actors(void)
{
    player_x = 110;
    if (player_x > plat_x1[level - 1][4] - 12)
        player_x = plat_x1[level - 1][4] - 12;
    player_y = plat_y[4] - PLAYER_H;
    standing = 4;
    flying = 0;
    climbing = 0;
    facing = -1;
    bub_x = 30;
    bub_y = 24;
    bub_timer = 0;
    bub_age = 0;
    invuln_timer = 75;
}

static void setup_level(void)
{
    int i;
    diamonds = 0;
    fuel = 25;
    bub_type = (level - 1) % 3;
    for (i = 0; i < 3; i++)
        dia_on[i] = 1;
    for (i = 0; i < 4; i++) {
        can_on[i] = 1;
        can_x[i] = can_pos[level - 1][i];
    }
    reset_actors();
    draw_scene();
}

static void new_game(void)
{
    score = 0;
    lives = 3;
    level = 1;
    cycles = 0;
    deaths = 0;
    extra_lives = 0;
    mirror_score();
    game_state = 1;
    setup_level();
}

static int next_extra = 10000;

static void start_pause(int kind, int action, int frames)
{
    msg_kind = kind;
    pending = action;           /* 1 renasce 2 proxima fase 3 fim */
    pause_timer = frames;
    game_state = 4;
    draw_scene();
    draw_msg();
}

static void die(int kind)
{
    deaths++;
    lives--;
    flying = 0;
    climbing = 0;
    sfx_doom();
    if (lives < 0) {
        if (score > hi_score) hi_score = score;
        mirror_score();
        start_pause(kind, 3, 70);
    } else
        start_pause(kind, 1, 70);
}

static void level_complete(void)
{
    int gained = 0;
    while (score >= next_extra) {
        lives++;
        extra_lives++;
        next_extra += 10000;
        gained = 1;
    }
    sfx_fanfare();
    start_pause(gained ? 4 : 3, 2, 90);
}

static void collect(void)
{
    int i;
    for (i = 0; i < 4; i++)
        if (can_on[i]
            && overlap(player_x, player_y, PLAYER_W, PLAYER_H,
                       can_x[i], plat_y[i] - 8, 6, 8)) {
            can_on[i] = 0;
            collected = 1;
            fuel += 30;
            if (fuel > 100) fuel = 100;
            score += 100;
            mirror_score();
            sfx_ok();
            draw_hud();
        }
    for (i = 0; i < 3; i++)
        if (dia_on[i]
            && overlap(player_x, player_y, PLAYER_W, PLAYER_H,
                       9, plat_y[ledge_row[i]] - 10, 8, 8)) {
            dia_on[i] = 0;
            collected = 1;
            diamonds++;
            score += 1000;
            mirror_score();
            sfx_fanfare();
            draw_hud();
            if (diamonds >= 3) {
                level_complete();
                return;
            }
        }
}

/* superficie sob os pes: devolve codigo ou -1 */
static int surface_at(int feet, int cx)
{
    int i;
    for (i = 0; i < 5; i++)
        if (feet == plat_y[i] && cx >= plat_x0[level - 1][i]
            && cx < plat_x1[level - 1][i])
            return i;
    for (i = 0; i < 3; i++)
        if (feet == plat_y[ledge_row[i]] && cx >= 2 && cx < 23)
            return 10 + i;
    return -1;
}

static int ladder_near_idx(int i)
{
    int lx, cx = player_x + 4;
    if (i < 0 || i > 3) return 0;
    lx = ladder_x[level - 1][i];
    if (cx >= lx - 2 && cx <= lx + 8)
        return 1;
    return 0;
}

static void update_player(int input)
{
    int fire_now = control_joystick_mode
        ? input_fire_joy : input_fire_key;
    int feet;

    if (fire_now && !prev_fire) {
        if (flying) {
            flying = 0;
        } else if (fuel > 0) {
            flying = 1;
            climbing = 0;
            standing = -1;
            player_y -= 5;      /* impulso da ignicao */
            sfx_enc();
        }
    }
    prev_fire = fire_now;

    if (flying) {
        if (++fuel_tick >= 2) {
            fuel_tick = 0;
            if (fuel > 0) fuel--;
            draw_fuel_bar();
        }
        if (fuel <= 0)
            flying = 0;
        if (input & MOVE_LEFT) { player_x -= 2; facing = -1; }
        if (input & MOVE_RIGHT) { player_x += 2; facing = 1; }
        if (input & MOVE_UP) player_y -= 2;
        else if (input & MOVE_DOWN) player_y += 2;
        else player_y += 1;             /* afunda devagar */
        if (player_y < 18) player_y = 18;
        feet = player_y + PLAYER_H;
        if (!(input & MOVE_UP)) {
            int s = surface_at(feet, player_x + 4);
            if (s < 0) s = surface_at(feet - 1, player_x + 4);
            if (s >= 0 && feet >= plat_y[0]) {
                /* pousa na superficie alcancada */
                int row = s >= 10 ? ledge_row[s - 10] : s;
                player_y = plat_y[row] - PLAYER_H;
                standing = s;
                flying = 0;
            }
        }
    } else if (climbing) {
        int lad = climb_lad;
        if (input & MOVE_UP) player_y -= 1;
        if (input & MOVE_DOWN) player_y += 1;
        feet = player_y + PLAYER_H;
        if (feet <= plat_y[lad]) {
            player_y = plat_y[lad] - PLAYER_H;
            standing = lad;
            climbing = 0;
        } else if (feet >= plat_y[lad + 1]) {
            player_y = plat_y[lad + 1] - PLAYER_H;
            standing = lad + 1;
            climbing = 0;
        }
        if (input & MOVE_LEFT) facing = -1;
        if (input & MOVE_RIGHT) facing = 1;
    } else if (standing >= 0) {
        if (input & MOVE_LEFT) {
            player_x -= 2; facing = -1; walk_anim++;
        }
        if (input & MOVE_RIGHT) {
            player_x += 2; facing = 1; walk_anim++;
        }
        feet = player_y + PLAYER_H;
        if ((input & MOVE_UP) && standing >= 1 && standing <= 4
            && ladder_near_idx(standing - 1)) {
            climb_lad = standing - 1;
            climbing = 1;
            player_x = ladder_x[level - 1][climb_lad] - 1;
            standing = -1;
        } else if ((input & MOVE_DOWN) && standing >= 0
                   && standing <= 3
                   && ladder_near_idx(standing)) {
            climb_lad = standing;
            climbing = 1;
            player_x = ladder_x[level - 1][climb_lad] - 1;
            standing = -1;
        }
        if (!climbing
            && surface_at(feet, player_x + 4) < 0)
            standing = -1;              /* saiu da borda: cai */
    } else {
        /* queda livre, com controle lateral */
        if (input & MOVE_LEFT) { player_x -= 1; facing = -1; }
        if (input & MOVE_RIGHT) { player_x += 1; facing = 1; }
        player_y += 2;
        feet = player_y + PLAYER_H;
        {
            int s = surface_at(feet, player_x + 4);
            if (s < 0) s = surface_at(feet - 1, player_x + 4);
            if (s >= 0) {
                int row = s >= 10 ? ledge_row[s - 10] : s;
                player_y = plat_y[row] - PLAYER_H;
                standing = s;
            }
        }
    }

    if (player_x < 0) player_x = 0;
    if (player_x > 120) player_x = 120;
    if (player_y < 18) player_y = 18;

    if (player_y + PLAYER_H >= WATER_Y) {
        die(1);                         /* splash */
        return;
    }
    collect();
}

static void update_bubloid(void)
{
    int period = 4 - bub_type;
    if (level >= 4) period--;
    if (cycles > 0) period--;
    if (period < 2) period = 2;
    bub_age++;
    if (bub_age < 90) period += 2;      /* acelera no comeco */
    if (++bub_timer < period)
        return;
    bub_timer = 0;
    if (bub_x + 5 < player_x + 4) bub_x++;
    else if (bub_x + 5 > player_x + 4) bub_x--;
    if (bub_y + 5 < player_y + 6) bub_y++;
    else if (bub_y + 5 > player_y + 6) bub_y--;
    if (bub_x < 0) bub_x = 0;
    if (bub_x > 118) bub_x = 118;
    if (bub_y < 18) bub_y = 18;
    if (bub_y > WATER_Y - 12) bub_y = WATER_Y - 12;
}

static void update_game(int input)
{
    frame_no++;
    if (invuln_timer > 0) invuln_timer--;
    collected = 0;
    update_player(input);
    if (game_state != 1)
        return;
    if (collected) {
        draw_scene();           /* item some do fundo salvo */
        return;
    }
    update_bubloid();
    /* apaga e redesenha no fim do quadro, para o ator nao
     * ficar apagado durante o calculo (cintilacao) */
    bg_restore(&bg_player);
    bg_restore(&bg_bub);
    draw_actors();
    if (invuln_timer <= 0
        && overlap(player_x + 1, player_y + 1, 6, 10,
                   bub_x + 1, bub_y + 1, 8, 8))
        die(2);
}

static void update_pause(void)
{
    if (--pause_timer > 0)
        return;
    if (pending == 1) {
        if (fuel < 30) fuel = 30;
        reset_actors();
        game_state = 1;
        draw_scene();
    } else if (pending == 2) {
        level++;
        if (level > 6) {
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
                next_extra = 10000;
                new_game();
            } else if (fire_edge && input_fire_joy) {
                control_joystick_mode = 1;
                prev_fire = 1;
                next_extra = 10000;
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
