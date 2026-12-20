/*
 * Z-XTRICATOR ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o titulo pedido, Quest Adventure
 * (Hewson Consultants, 1983, Kim Topley), e so do ZX
 * Spectrum 48K, sem edicao ZX81 confirmada nas descricoes
 * publicas. Substituto: Z-XTRICATOR, classico hi-res da
 * Software Farm para ZX81 16K (1984), ainda nao convertido
 * no conjunto. Regras das descricoes publicas: shooter
 * lateral tipo Defender, so para a direita; laser contra
 * os inimigos; poucas superbombas (Super Zapper) que
 * destroem todos os inimigos; resgatar os prisioneiros no
 * chao voando perto deles, com a gravidade puxando a nave
 * para baixo. Recriacao original, escrita do zero em C
 * (z88dk, +mc1000); nenhuma ROM foi baixada e nenhum
 * codigo, desenho ou som do original foi copiado.
 * Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 30 do conjunto ZX 81 - MC 1000. Padrao das
 * sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick (Q e baixo do joystick 1). Tres
 * versoes: CG6 colorida (128x192, CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6). BSS abaixo
 * de $4000 (16 KB). Sem soma de comparacoes booleanas.
 */

#include <string.h>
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
#define C_SHIP    0
#define C_ENEMY   3
#define C_GROUND  0
#define C_PRIS    1
#define C_BULLET  1
#elif defined(MONO)
#define C_BG      0
#define C_TXT     1
#define C_SHIP    1
#define C_ENEMY   1
#define C_GROUND  1
#define C_PRIS    1
#define C_BULLET  1
#define BG_BYTE   0x00
#else
#define C_BG      2
#define C_TXT     1
#define C_SHIP    0
#define C_ENEMY   3
#define C_GROUND  0
#define C_PRIS    1
#define C_BULLET  1
#define BG_BYTE   0xAA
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
    ld      (hl), 0x00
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
 * Z-XTRICATOR: voo lateral so para a direita sobre o chao.
 * Laser nos inimigos, superbomba (Super Zapper) limitada
 * que destroi todos os inimigos da tela, prisioneiros no
 * chao resgatados voando baixo e perto, gravidade puxando
 * a nave para baixo. Ondas: resgatar 5 prisioneiros sobe
 * a onda (inimigos mais frequentes, +1 bomba). 3 vidas;
 * colisao, tiro inimigo ou chao custam uma vida. */
#define GROUND_Y 168
#define MAXE 6
#define MAXB 4
#define MAXEB 3

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, lives, wave, bombs;
int px, py, vy, paused, frame_no, games, deaths;
int rescued, kills, missed, wave_rescued;
int shots_fired, bombs_used, invuln, scroll_x;
int prisoner_x, prisoner_alive;
unsigned char ex[MAXE], ey[MAXE], ealive[MAXE], etype[MAXE];
unsigned char bx[MAXB], by[MAXB], balive[MAXB];
unsigned char ebx[MAXEB], eby[MAXEB], ebalive[MAXEB];
static int hud_dirty, msg_id, msg_timer, sound_timer;
static int spawn_timer, pris_timer, fire_cool, ebullet_timer;
static int ppx, ppy, ppris_x, ppris_alive;
static unsigned char pex[MAXE], pey[MAXE], pealive[MAXE];
static unsigned char pbx[MAXB], pby[MAXB], pbalive[MAXB];
static unsigned char pebx[MAXEB], peby[MAXEB], pebalive[MAXEB];
static int star_x[10], pstar_x[10], stripe_x[8], pstripe_x[8];
static unsigned int rng_state;

static const char *msg_text[5] = {
    "", "RESGATADO!", "ZAPPER!", "NOVA ONDA!", "PERDIDO!"
};
static const int enemy_pts[3] = {100, 150, 200};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void add_score(int pts)
{
    score += pts;
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    hud_dirty = 1;
}

static void set_msg(int id)
{
    msg_id = id;
    msg_timer = 90;
    hud_dirty = 1;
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
/* letras de bloco 3x3 derivadas da fonte 3x5 (linhas
 * 0, 2 e 4): o placar SG6 nao mistura texto com blocos */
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
    rect(0, 0, 128, 12, C_BG);
    rect(0, 180, 128, 12, C_GROUND);
    buf[0] = 0; hud_pair(buf, "P", score);
    mini_text(1, 0, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "V", lives);
    hud_pair(buf, " O", wave);
    mini_text(40, 0, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "B", bombs);
    hud_pair(buf, " R", wave_rescued);
    scat(buf, "/5");
    if (msg_timer > 0) {
        scat(buf, " ");
        scat(buf, msg_text[msg_id]);
    }
    mini_text(1, 45, buf, C_BG);
#else
    rect(0, 0, 128, 12, C_BG);
    rect(0, 180, 128, 12, C_GROUND);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "VID ", lives);
    draw_text_xy(58, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "OND ", wave);
    draw_text_xy(94, 2, buf, C_TXT, 1);
    buf[0] = 0; hud_pair(buf, "BOM ", bombs);
    hud_pair(buf, " RES ", wave_rescued);
    scat(buf, "/5");
    if (msg_timer > 0) {
        scat(buf, " ");
        scat(buf, msg_text[msg_id]);
    }
    draw_text_xy(2, 182, buf, C_BG, 1);
#endif
    hud_dirty = 0;
}

/* ---------------- desenho incremental --------------------------- */

static void draw_ground(void)
{
    int i;
    rect(0, GROUND_Y, 128, 24, C_GROUND);
    for (i = 0; i < 8; i++) {
        stripe_x[i] = i * 16 - (scroll_x & 15);
        rect(stripe_x[i], GROUND_Y + 8, 7, 3, C_BG);
        pstripe_x[i] = stripe_x[i];
    }
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 10; i++) {
        star_x[i] = (i * 37 + 11 - (scroll_x >> 1)) & 127;
        rect(star_x[i], 18 + (i * 29) % 130, 1, 1, C_TXT);
        pstar_x[i] = star_x[i];
    }
}

static void draw_ship_at(int x, int y)
{
    if (invuln > 0 && (frame_no & 4) && game_state == 2)
        return;                     /* pisca invulneravel */
    rect(x - 3, y + 3, 3, 1, C_ENEMY);      /* chama */
    rect(x, y + 2, 10, 3, C_SHIP);          /* fuselagem */
    rect(x + 10, y + 3, 4, 1, C_TXT);       /* bico */
    rect(x + 3, y, 4, 2, C_TXT);            /* cabine */
    rect(x + 1, y + 5, 5, 2, C_ENEMY);      /* asa */
}

static void draw_enemy_at(int i, int x, int y)
{
    if (etype[i] == 0) {                    /* drone */
        rect(x + 2, y, 6, 2, C_ENEMY);
        rect(x, y + 2, 10, 3, C_ENEMY);
        rect(x + 4, y + 5, 2, 2, C_TXT);
    } else if (etype[i] == 1) {             /* cacador */
        rect(x + 3, y, 4, 7, C_ENEMY);
        rect(x, y + 2, 10, 3, C_TXT);
        rect(x + 4, y + 3, 2, 1, C_ENEMY);
    } else {                                /* disco rapido */
        rect(x + 3, y, 4, 2, C_TXT);
        rect(x, y + 2, 11, 2, C_ENEMY);
        rect(x + 2, y + 4, 7, 1, C_TXT);
    }
}

static void draw_prisoner_at(int x)
{
    int y = GROUND_Y - 13;
    rect(x + 1, y, 3, 3, C_PRIS);           /* cabeca */
    rect(x, y + 3, 1, 4, C_PRIS);           /* bracos erguidos */
    rect(x + 4, y + 3, 1, 4, C_PRIS);
    rect(x + 1, y + 4, 3, 5, C_ENEMY);      /* tronco */
    rect(x + 1, y + 9, 1, 4, C_PRIS);       /* pernas */
    rect(x + 3, y + 9, 1, 4, C_PRIS);
}

static void erase_sprites(void)
{
    int i;
    for (i = 0; i < 10; i++)
        rect(pstar_x[i], 18 + (i * 29) % 130, 1, 1, C_BG);
    for (i = 0; i < 8; i++)
        rect(pstripe_x[i], GROUND_Y + 8, 7, 3, C_GROUND);
    if (ppris_alive)
        rect(ppris_x - 1, GROUND_Y - 14, 8, 14, C_BG);
    for (i = 0; i < MAXE; i++)
        if (pealive[i])
            rect(pex[i] - 1, pey[i] - 1, 13, 9, C_BG);
    for (i = 0; i < MAXB; i++)
        if (pbalive[i])
            rect(pbx[i], pby[i], 7, 1, C_BG);
    for (i = 0; i < MAXEB; i++)
        if (pebalive[i])
            rect(pebx[i], peby[i], 5, 1, C_BG);
    rect(ppx - 4, ppy - 1, 19, 9, C_BG);
    if (ppy + 8 > GROUND_Y)
        rect(ppx - 4, GROUND_Y, 19, 12, C_GROUND);
}

static void draw_sprites(void)
{
    int i;
    draw_stars();
    for (i = 0; i < 8; i++) {
        stripe_x[i] = i * 16 - (scroll_x & 15);
        rect(stripe_x[i], GROUND_Y + 8, 7, 3, C_BG);
        pstripe_x[i] = stripe_x[i];
    }
    if (prisoner_alive)
        draw_prisoner_at(prisoner_x);
    ppris_x = prisoner_x;
    ppris_alive = prisoner_alive;
    for (i = 0; i < MAXE; i++) {
        if (ealive[i])
            draw_enemy_at(i, ex[i], ey[i]);
        pex[i] = ex[i]; pey[i] = ey[i]; pealive[i] = ealive[i];
    }
    for (i = 0; i < MAXB; i++) {
        if (balive[i])
            rect(bx[i], by[i], 7, 1, C_BULLET);
        pbx[i] = bx[i]; pby[i] = by[i]; pbalive[i] = balive[i];
    }
    for (i = 0; i < MAXEB; i++) {
        if (ebalive[i])
            rect(ebx[i], eby[i], 5, 1, C_ENEMY);
        pebx[i] = ebx[i]; peby[i] = eby[i];
        pebalive[i] = ebalive[i];
    }
    draw_ship_at(px, py);
    ppx = px; ppy = py;
}

static void draw_scene(void)
{
    clear_screen();
    draw_ground();
    draw_sprites();
    draw_hud();
}

/* ---------------- telas ----------------------------------------- */

static void draw_title(void)
{
    char buf[40];
    clear_screen();
    draw_line(0, "Z-XTRICATOR", C_TXT);
#ifdef SG6
    draw_line(1, "RESGATE OS", C_SHIP);
    draw_line(2, "PRISIONEIROS", C_SHIP);
    rect(0, GROUND_Y, 128, 24, C_GROUND);
    buf[0] = 0;
    hud_pair(buf, "RECORDE ", hi_score);
    draw_small_centered(19, buf);
    draw_small_centered(25, "M TECLADO");
    draw_small_centered(31, "FOGO JOYSTICK");
    draw_small_centered(37, "H AJUDA");
#else
    draw_line(2, "RESGATE OS", C_SHIP);
    draw_line(3, "PRISIONEIROS", C_SHIP);
    draw_ship_at(30, 84);
    etype[0] = 0;
    draw_enemy_at(0, 86, 76);
    etype[1] = 2;
    draw_enemy_at(1, 96, 100);
    rect(0, GROUND_Y, 128, 24, C_GROUND);
    draw_prisoner_at(14);
    draw_prisoner_at(104);
    buf[0] = 0;
    hud_pair(buf, "RECORDE ", hi_score);
#endif
#ifndef SG6
    draw_small_centered(128, buf);
    draw_small_centered(140, "M OU ESPACO TECLADO");
    draw_small_centered(150, "FOGO JOYSTICK");
    draw_small_centered(160, "H AJUDA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "O P ESQ DIR", C_TXT);
    draw_line(2, "I SOBE Q DESCE", C_TXT);
    draw_line(3, "M LASER B ZAPPER", C_TXT);
    draw_line(4, "VOE BAIXO E PERTO", C_SHIP);
    draw_line(5, "P/ RESGATAR", C_SHIP);
    draw_line(6, "GRAVIDADE PUXA", C_ENEMY);
#ifdef SG6
    draw_small_centered(42, "M VOLTA");
#else
    draw_line(7, "ENTER PAUSA", C_TXT);
    draw_small_centered(150, "M VOLTA AO TITULO");
#endif
}

static void draw_end(void)
{
    char buf[40];
    clear_screen();
    draw_line(1, "FIM DE JOGO", C_ENEMY);
    buf[0] = 0; hud_pair(buf, "PTS ", score);
    draw_line(3, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RESGATES ", rescued);
    draw_line(4, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "ABATES ", kills);
    draw_line(5, buf, C_TXT);
    buf[0] = 0; hud_pair(buf, "RECORDE ", hi_score);
    draw_line(6, buf, C_SHIP);
    rect(0, GROUND_Y, 128, 24, C_GROUND);
#ifdef SG6
    draw_small_centered(42, "M TITULO");
#else
    draw_small_centered(150, "M VOLTA AO TITULO");
#endif
}

/* ---------------- logica ---------------------------------------- */

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAXE; i++) ealive[i] = 0;
    for (i = 0; i < MAXB; i++) balive[i] = 0;
    for (i = 0; i < MAXEB; i++) ebalive[i] = 0;
    prisoner_alive = 0;
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    wave = 1;
    bombs = 3;
    px = 20; py = 60; vy = 0;
    rescued = 0; kills = 0; missed = 0; wave_rescued = 0;
    shots_fired = 0; bombs_used = 0; deaths = 0;
    invuln = 60;
    scroll_x = 0;
    paused = 0;
    frame_no = 0;
    msg_id = 0; msg_timer = 0;
    spawn_timer = 40;
    pris_timer = 30;
    fire_cool = 0;
    ebullet_timer = 120;
    games++;
    rng_state = 0xACE1U;
    clear_entities();
    game_state = 2;
    add_score(0);
    draw_scene();
    sfx_enc();
}

static void end_game(void)
{
    game_state = 3;
    draw_end();
    sfx_doom();
}

static void lose_life(void)
{
    int i;
    lives--;
    deaths++;
    hud_dirty = 1;
    if (lives <= 0) {
        end_game();
        return;
    }
    px = 20; py = 50; vy = 0;
    invuln = 120;
    for (i = 0; i < MAXEB; i++) ebalive[i] = 0;
    draw_scene();
    sfx_bad();
}

static void fire_laser(void)
{
    int i;
    if (fire_cool > 0)
        return;
    for (i = 0; i < MAXB; i++) {
        if (!balive[i]) {
            balive[i] = 1;
            bx[i] = (unsigned char)(px + 14);
            by[i] = (unsigned char)(py + 3);
            shots_fired++;
            fire_cool = 8;
            ay_tone(1, 160, 8);
            sound_timer = 3;
            return;
        }
    }
}

static void use_bomb(void)
{
    int i, n = 0;
    if (bombs <= 0) {
        sfx_bad();
        return;
    }
    bombs--;
    bombs_used++;
    for (i = 0; i < MAXE; i++) {
        if (ealive[i]) {
            ealive[i] = 0;
            kills++;
            n++;
            add_score(enemy_pts[etype[i]]);
        }
    }
    for (i = 0; i < MAXEB; i++) ebalive[i] = 0;
    set_msg(2);
    hud_dirty = 1;
    /* clarão do Zapper: moldura, depois cena limpa */
    rect(0, 12, 128, 3, C_TXT);
    rect(0, GROUND_Y - 3, 128, 3, C_TXT);
    beep(90, 12, 4);
    draw_scene();
    (void)n;
}

static void spawn_enemy(void)
{
    int i;
    for (i = 0; i < MAXE; i++) {
        if (!ealive[i]) {
            ealive[i] = 1;
            ex[i] = 116;
            ey[i] = (unsigned char)(18 + rnd() % 118);
            etype[i] = (unsigned char)(rnd() % 3);
            return;
        }
    }
}

static void rescue_prisoner(void)
{
    prisoner_alive = 0;
    pris_timer = 150;
    rescued++;
    wave_rescued++;
    add_score(250);
    if (wave_rescued >= 5) {
        wave_rescued = 0;
        wave++;
        bombs++;
        set_msg(3);
        hud_dirty = 1;
        sfx_fanfare();
    } else {
        set_msg(1);
        sfx_ok();
    }
    hud_dirty = 1;
}

static int overlap(int ax, int ay, int aw, int ah,
                   int bx2, int by2, int bw, int bh)
{
    if (ax + aw <= bx2) return 0;
    if (bx2 + bw <= ax) return 0;
    if (ay + ah <= by2) return 0;
    if (by2 + bh <= ay) return 0;
    return 1;
}

static void step_game(int input, int fire_edge, int ev)
{
    int i, j, speed;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (msg_timer > 0 && --msg_timer == 0)
        hud_dirty = 1;
    if (fire_cool > 0)
        fire_cool--;
    if (invuln > 0)
        invuln--;

    /* bomba: B/X no teclado; baixo+fogo no joystick */
    if (!control_joystick_mode && (ev == 'B' || ev == 'X')) {
        use_bomb();
        return;
    }
    if (control_joystick_mode && fire_edge
        && (input & MOVE_DOWN)) {
        use_bomb();
        return;
    }
    if (input & MOVE_FIRE)
        fire_laser();

    erase_sprites();

    /* nave: gravidade puxa para baixo; I e o empuxo */
    if (input & MOVE_UP) {
        py -= 3;
        vy = 0;
    } else {
        if (vy < 14)
            vy++;
        if (vy > 9)
            py += 2;
        else if (vy > 3)
            py += 1;
        if (input & MOVE_DOWN)
            py += 2;
    }
    if (input & MOVE_LEFT)
        px -= 2;
    if (input & MOVE_RIGHT)
        px += 2;
    if (px < 6) px = 6;
    if (px > 70) px = 70;
    if (py < 14) py = 14;

    speed = 1;
    if (input & MOVE_RIGHT)
        speed = 2;
    scroll_x += speed;

    /* prisioneiro no chao, rolando para a esquerda */
    if (prisoner_alive) {
        if ((frame_no & 1) == 0) {
            if (prisoner_x > speed)
                prisoner_x -= speed;
            else
                prisoner_x = 0;
        }
        if (prisoner_x <= 2) {
            prisoner_alive = 0;
            missed++;
            pris_timer = 150;
            set_msg(4);
        } else if (py > 126
                   && px + 14 > prisoner_x - 6
                   && px < prisoner_x + 12) {
            rescue_prisoner();
            if (game_state != 2)
                return;
        }
    } else if (--pris_timer <= 0) {
        prisoner_alive = 1;
        prisoner_x = 118;
    }

    /* inimigos */
    if (--spawn_timer <= 0) {
        spawn_enemy();
        spawn_timer = 95 - wave * 8;
        if (spawn_timer < 38)
            spawn_timer = 38;
    }
    for (i = 0; i < MAXE; i++) {
        if (!ealive[i])
            continue;
        if ((frame_no & 1) == 0) {
            int step = etype[i] == 2 ? 2 : 1;
            if (ex[i] > step + speed - 1)
                ex[i] = (unsigned char)(ex[i] - step);
            else
                ealive[i] = 0;
        }
        if (!ealive[i])
            continue;
        if (etype[i] == 0 && (frame_no & 3) == 0) {
            if ((frame_no >> 4) & 1) {
                if (ey[i] < 150) ey[i]++;
            } else if (ey[i] > 16)
                ey[i]--;
        }
        if (etype[i] == 1 && frame_no % 3 == 0) {
            if (ey[i] < py && ey[i] < 152) ey[i]++;
            else if (ey[i] > py && ey[i] > 15) ey[i]--;
        }
    }
    /* tiro inimigo periodico */
    if (--ebullet_timer <= 0) {
        ebullet_timer = 110 - wave * 6;
        if (ebullet_timer < 55)
            ebullet_timer = 55;
        for (i = 0; i < MAXE; i++) {
            if (ealive[i] && ex[i] > 40 && ex[i] < 112) {
                for (j = 0; j < MAXEB; j++) {
                    if (!ebalive[j]) {
                        ebalive[j] = 1;
                        ebx[j] = (unsigned char)(ex[i] - 5);
                        eby[j] = (unsigned char)(ey[i] + 3);
                        i = MAXE;
                        break;
                    }
                }
            }
        }
    }

    /* laser */
    for (i = 0; i < MAXB; i++) {
        if (!balive[i])
            continue;
        if (bx[i] > 120) {
            balive[i] = 0;
            continue;
        }
        bx[i] = (unsigned char)(bx[i] + 4);
        for (j = 0; j < MAXE; j++) {
            if (ealive[j]
                && overlap(bx[i], by[i], 7, 1,
                           ex[j], ey[j], 11, 7)) {
                balive[i] = 0;
                ealive[j] = 0;
                kills++;
                add_score(enemy_pts[etype[j]]);
                ay_noise(10, 9);
                ay_tone(1, 300, 9);
                sound_timer = 4;
                break;
            }
        }
    }
    /* tiros inimigos */
    for (i = 0; i < MAXEB; i++) {
        if (!ebalive[i])
            continue;
        if (ebx[i] < 4) {
            ebalive[i] = 0;
            continue;
        }
        ebx[i] = (unsigned char)(ebx[i] - 3);
        if (invuln == 0
            && overlap(ebx[i], eby[i], 5, 1, px, py, 14, 7)) {
            ebalive[i] = 0;
            lose_life();
            return;
        }
    }
    /* colisao com inimigo e com o chao */
    if (py + 7 >= GROUND_Y) {
        lose_life();
        return;
    }
    if (invuln == 0) {
        for (i = 0; i < MAXE; i++) {
            if (ealive[i]
                && overlap(px, py, 14, 7, ex[i], ey[i], 11, 7)) {
                ealive[i] = 0;
                lose_life();
                return;
            }
        }
    }

    draw_sprites();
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
    int prev_fire = 0, i;
    game_state = 0;
    score = 0; hi_score = 0; lives = 3; wave = 1; bombs = 3;
    px = 20; py = 60; vy = 0; paused = 0; frame_no = 0;
    games = 0; deaths = 0;
    rescued = 0; kills = 0; missed = 0; wave_rescued = 0;
    shots_fired = 0; bombs_used = 0; invuln = 0; scroll_x = 0;
    prisoner_x = 0; prisoner_alive = 0;
    hud_dirty = 0; msg_id = 0; msg_timer = 0; sound_timer = 0;
    spawn_timer = 0; pris_timer = 0; fire_cool = 0;
    ebullet_timer = 0;
    ppx = px; ppy = py; ppris_x = 0; ppris_alive = 0;
    for (i = 0; i < MAXE; i++) {
        ex[i] = 0; ey[i] = 0; ealive[i] = 0; etype[i] = 0;
        pex[i] = 0; pey[i] = 0; pealive[i] = 0;
    }
    for (i = 0; i < MAXB; i++) {
        bx[i] = 0; by[i] = 0; balive[i] = 0;
        pbx[i] = 0; pby[i] = 0; pbalive[i] = 0;
    }
    for (i = 0; i < MAXEB; i++) {
        ebx[i] = 0; eby[i] = 0; ebalive[i] = 0;
        pebx[i] = 0; peby[i] = 0; pebalive[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        star_x[i] = 0; pstar_x[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        stripe_x[i] = 0; pstripe_x[i] = 0;
    }
    rng_state = 0xACE1U;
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
