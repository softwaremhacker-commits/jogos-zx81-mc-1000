/*
 * HOPPER ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -----------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: Hopper,
 * Personal Software Services (PSS), ZX81 16K (1981/82),
 * clone de Frogger descrito pelo editor como trafego de
 * velocidades variadas, rodovia de 4 faixas, troncos,
 * crocodilos, vitorias-regias (lily pads) e bonus
 * decrescente, em codigo de maquina; resenha publica
 * registra teclas de cursor e ausencia de som no ZX81.
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir dessas regras publicas. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do original
 * foi copiado; desenhos e sons sao originais (o som e
 * adaptacao: o ZX81 nao tinha). Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 34 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so as fileiras que se
 * movem sao redesenhadas), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). Tres
 * versoes do mesmo fonte: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, letras de bloco; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000. Sem soma de
 * comparacoes booleanas (sccz80 miscompila).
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
#if defined(SG6)
#define C_BG      2
#define C_TXT     1
#define C_WATER   2
#define C_BANK    0
#define C_ROAD    4
#define C_LOG     3
#define C_CROC    0
#define C_PAD     0
#define C_CAR1    1
#define C_CAR2    3
#define C_FROG    1
#define C_EYE     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WATER   1
#define C_BANK    1
#define C_ROAD    0
#define C_LOG     0
#define C_CROC    0
#define C_PAD     0
#define C_CAR1    1
#define C_CAR2    1
#define C_FROG    0
#define C_EYE     1
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WATER   2
#define C_BANK    0
#define C_ROAD    3
#define C_LOG     3
#define C_CROC    0
#define C_PAD     0
#define C_CAR1    1
#define C_CAR2    2
#define C_FROG    1
#define C_EYE     3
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
    if (ex == 0 && ew >= 64) {   /* fileira inteira: direto no byte */
        for (j = 0; j < eh; j++) {
            int yy = ey + j;
            unsigned char *p;
            unsigned char mask;
            if (yy < 0 || yy >= 48)
                continue;
            p = sg_target + sg_row_off[yy];
            mask = (yy % 3 == 0) ? 0x30 : (yy % 3 == 1) ? 0x0C : 0x03;
            for (i = 0; i < 32; i++) {
                if (c >= 4)
                    p[i] &= (unsigned char)~mask;
                else
                    p[i] = (unsigned char)((c << 6) | (p[i] & 0x3F) | mask);
            }
        }
        return;
    }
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
    {5,7,5,5,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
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
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;    /* joystick sobe */
        if (y1 & 0x04) {                    /* joystick desce (Q) */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;  /* joystick esq */
        if (y1 & 0x10) input |= MOVE_RIGHT; /* joystick dir */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir (cursor) */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;   /* 5 */
        if (scan_line(0xBF) & 0x10) {                     /* 6 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;     /* 7 */
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;  /* 8 */
    }
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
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
 * Hopper (PSS, ZX81 16K): o sapo sai da margem de baixo,
 * atravessa a rodovia de 4 faixas com trafego de
 * velocidades variadas, descansa na margem do meio e
 * cruza o rio sobre troncos, crocodilos (a cabeca mata)
 * e vitorias-regias, ate pousar numa das 5 vitorias-
 * regias-casa do topo. Bonus decrescente por travessia:
 * zerar o bonus custa um sapo. Cinco casas cheias
 * avancam o nivel e aceleram as faixas. */
#define NLANES 8
#define NHOMES 5
static const int lane_dir[NLANES]    = {1,-1,1,-1,-1,1,-1,1};
static const int lane_len[NLANES]    = {40,40,32,16,16,24,16,16};
static const int lane_period[NLANES] = {64,72,56,32,48,64,40,56};
static const int lane_div[NLANES]    = {3,3,2,3,3,4,2,3};
static const int lane_type[NLANES]   = {0,1,0,2,3,4,3,3};
static const int lane_off0[NLANES]   = {0,20,8,0,10,0,16,4};
static const int pad_x[NHOMES]       = {12,36,60,84,108};
int game_state;
int level, score, hi_score, lives;
int fx, frow, bonus, best_row;
int homes_mask, homes_count, homes_total;
int deaths, hops, last_death, games;
int paused, frame_no, state_timer;
int lane_off[NLANES];
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int prev_dir, hold_frames, bonus_tick;
static void mirror_score(void){*(volatile unsigned char*)0x0123=(unsigned char)score;*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);if(score>hi_score)hi_score=score;}
static void add_score(int n){score+=n;if(score>32000)score=32000;mirror_score();hud_dirty=1;}
static void draw_small_centered(int y,const char*s){
#ifdef SG6
 int x=(64-slen(s)*4)/2; if(x<0)x=0; draw_text_xy(x,y,s,C_TXT,1);
#else
 int x=(128-slen(s)*4)/2; if(x<0)x=0; draw_text_xy(x,y,s,C_TXT,1);
#endif
}
#ifdef SG6
static const unsigned char mini[36][3]={{2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},{5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},{2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},{5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},{7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},{7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}};
static void mini_text(int x,int y,const char*s,unsigned char c){int r,col;for(;*s;s++){const unsigned char*g=0;if(*s>='A'&&*s<='Z')g=mini[*s-'A'];if(*s>='0'&&*s<='9')g=mini[26+*s-'0'];if(g)for(r=0;r<3;r++)for(col=0;col<3;col++)if(g[r]&(4>>col))sg_plot_el(x+col,y+r,c);x+=4;}}
static void mini_centered(int y,const char*s){int x=(64-slen(s)*4)/2;if(x<0)x=0;mini_text(x,y,s,C_TXT);}
#endif
static int row_y(int r){return 16+r*14;}
static int rel_mod(int a,int p){a%=p;if(a<0)a+=p;return a;}
static int lane_of_row(int r){
 if(r>=1&&r<=4)return r-1;
 if(r>=6&&r<=9)return r-2;
 return -1;}
static int supported(int lane,int cx){
 return rel_mod(cx-lane_off[lane],lane_period[lane])<lane_len[lane];}
static int croc_head(int lane,int cx){int rel;
 rel=rel_mod(cx-lane_off[lane],lane_period[lane]);
 if(rel>=lane_len[lane])return 0;
 if(lane_dir[lane]<0)return rel<8;
 return rel>=lane_len[lane]-8;}
static int road_hit(int lane){int rel;
 rel=rel_mod(fx-lane_off[lane],lane_period[lane]);
 if(rel<lane_len[lane])return 1;
 return rel>lane_period[lane]-8;}
static void orect(int x,int y,int w,int h,unsigned char c){
 if(x<0){w+=x;x=0;}
 if(w>0)rect(x,y,w,h,c);}
static void draw_frog_at(int x,int y){
 rect(x+1,y+3,6,7,C_FROG);
 rect(x+1,y+1,6,4,C_FROG);
#ifndef SG6
 rect(x+2,y+2,2,2,C_EYE);rect(x+5,y+2,2,2,C_EYE);
 rect(x,y+9,2,3,C_FROG);rect(x+6,y+9,2,3,C_FROG);
#endif
}
static void draw_object(int lane,int x,int y){int len=lane_len[lane];
 int type=lane_type[lane];
 if(type==0){                       /* tronco */
  orect(x,y+2,len,9,C_LOG);
#ifndef SG6
  orect(x+6,y+2,2,9,C_WATER);orect(x+len-8,y+2,2,9,C_WATER);
  orect(x+2,y+5,len-4,2,C_EYE);
#endif
 }else if(type==1){                 /* crocodilo */
  orect(x,y+3,len,7,C_CROC);
  if(lane_dir[lane]<0){orect(x,y+1,10,11,C_CROC);
#ifndef SG6
   orect(x+2,y+3,2,2,C_TXT);orect(x,y+8,8,2,C_TXT);
#endif
  }else{orect(x+len-10,y+1,10,11,C_CROC);
#ifndef SG6
   orect(x+len-4,y+3,2,2,C_TXT);orect(x+len-8,y+8,8,2,C_TXT);
#endif
  }
 }else if(type==2){                 /* vitoria-regia */
  orect(x,y+3,len,7,C_PAD);
#ifndef SG6
  orect(x+len/2-2,y+4,4,4,C_TXT);
#endif
 }else if(type==4){                 /* caminhao */
  orect(x,y+1,len-8,10,C_CAR2);
  if(lane_dir[lane]<0)orect(x,y+4,8,7,C_CAR1);
  else orect(x+len-8,y+4,8,7,C_CAR1);
#ifndef SG6
  orect(x+3,y+10,3,3,C_EYE);orect(x+len-6,y+10,3,3,C_EYE);
#endif
 }else{                             /* carro */
  orect(x,y+4,len,7,(lane&1)?C_CAR1:C_CAR2);
  orect(x+4,y+1,len-8,4,(lane&1)?C_CAR1:C_CAR2);
#ifndef SG6
  orect(x+5,y+2,len-10,2,C_WATER);
  orect(x+2,y+10,3,3,C_EYE);orect(x+len-5,y+10,3,3,C_EYE);
#endif
 }}
static void draw_row(int r){int y=row_y(r),lane,i,x;
 if(r==0){                          /* casas no topo */
  rect(0,y,128,13,C_WATER);
  for(i=0;i<NHOMES;i++){
   rect(pad_x[i]-8,y+2,16,10,C_PAD);
#ifndef SG6
   rect(pad_x[i]-2,y+5,4,4,C_TXT);
#endif
   if(homes_mask&(1<<i))draw_frog_at(pad_x[i]-4,y+1);
  }
 }else if(r==5||r==10){             /* margens seguras */
  rect(0,y,128,13,C_BANK);
#ifndef SG6
  for(i=0;i<8;i++)rect(4+i*16,y+3+(i&1)*6,4,2,C_TXT);
#endif
 }else if(r>=1&&r<=4){              /* rio */
  rect(0,y,128,13,C_WATER);
#ifndef SG6
  for(i=0;i<4;i++)rect(6+i*32+(r&1)*10,y+11,8,1,C_TXT);
#endif
  lane=lane_of_row(r);
  for(x=lane_off[lane]-lane_period[lane];x<128;x+=lane_period[lane])
   draw_object(lane,x,y);
 }else{                             /* rodovia */
  rect(0,y,128,13,C_ROAD);
#ifndef SG6
  for(i=0;i<8;i++)rect(i*16+2,y+12,8,1,C_TXT);
#endif
  lane=lane_of_row(r);
  for(x=lane_off[lane]-lane_period[lane];x<128;x+=lane_period[lane])
   draw_object(lane,x,y);
 }
 if(frow==r&&(game_state==2||game_state==0))
  draw_frog_at(fx,y+1);
}
static void draw_hud(void){char buf[40],num[10];
#ifdef SG6
 rect_el(0,0,64,4,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);mini_text(1,0,buf,C_TXT);
 scopy(buf,"V");num_to_str(num,lives);scat(buf,num);mini_text(24,0,buf,C_TXT);
 scopy(buf,"C");num_to_str(num,homes_count);scat(buf,num);scat(buf,"5");mini_text(36,0,buf,C_TXT);
 scopy(buf,"B");num_to_str(num,bonus);scat(buf,num);mini_text(48,0,buf,C_TXT);
 rect_el(1,3,bonus/10,1,C_TXT);
#else
 rect(0,0,128,15,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);draw_text_xy(2,1,buf,C_TXT,1);
 scopy(buf,"VIDAS ");num_to_str(num,lives);scat(buf,num);draw_text_xy(48,1,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);draw_text_xy(92,1,buf,C_TXT,1);
 scopy(buf,"CASAS ");num_to_str(num,homes_count);scat(buf,num);scat(buf,"/5 BONUS ");
 num_to_str(num,bonus);scat(buf,num);draw_text_xy(2,8,buf,C_TXT,1);
 rect(84,9,bonus/8,3,C_TXT);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
#ifdef SG6
 if(code==1)return "CASA +BONUS";
 if(code==2)return "ATROPELADO";
 if(code==3)return "AFOGOU";
 if(code==4)return "CROCODILO";
 if(code==5)return "SEM TEMPO";
 if(code==6)return "CORRENTEZA";
 if(code==7)return "CASA OCUPADA";
#else
 if(code==1)return "CASA! BONUS SOMADO";
 if(code==2)return "AI! ATROPELADO";
 if(code==3)return "AGUA! AFOGOU";
 if(code==4)return "CABECA DO CROCODILO!";
 if(code==5)return "BONUS ESGOTADO";
 if(code==6)return "LEVADO PELA CORRENTEZA";
 if(code==7)return "CASA OCUPADA OU AGUA";
#endif
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,45,64,3,4);if(msg_code)mini_centered(45,msg_text(msg_code));
#else
 rect(0,172,128,12,C_BG);if(msg_code)draw_small_centered(175,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){msg_code=code;msg_timer=frames;}
static void draw_scene(void){int r;clear_screen();draw_hud();
 for(r=0;r<=10;r++)draw_row(r);
 msg_drawn=-1;draw_msg();}
static void respawn(void){fx=60;frow=10;best_row=10;bonus=300;
 bonus_tick=0;prev_dir=0;hold_frames=0;hud_dirty=1;}
static void setup_level(int lv){int i;level=lv;
 homes_mask=0;homes_count=0;
 for(i=0;i<NLANES;i++)
  lane_off[i]=rel_mod(lane_off0[i]+(lv-1)*13,lane_period[i]);
 respawn();frame_no=0;paused=0;msg_code=0;msg_timer=0;
 hud_dirty=1;}
static void setup_game(void){score=0;lives=5;
 deaths=0;hops=0;homes_total=0;last_death=0;games++;
 setup_level(1);mirror_score();game_state=2;draw_scene();sfx_enc();}
static void draw_title(void){char buf[40],num[10];int r;
 setup_level(1);fx=60;frow=5;clear_screen();
 for(r=0;r<=10;r++)draw_row(r);
#ifdef SG6
 mini_centered(0,"HOPPER");
 mini_centered(45,"M FOGO H AJUDA");
#else
 draw_line(0,"HOPPER",C_TXT);
 scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
 draw_small_centered(172,buf);
 draw_small_centered(182,"M OU FOGO COMECA  H AJUDA");
#endif
}
static void draw_help(void){clear_screen();draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(12,"ATRAVESSE A RODOVIA");
 draw_small_centered(19,"CRUZE O RIO NOS");
 draw_small_centered(26,"TRONCOS E CROCODILOS");
 draw_small_centered(33,"5 CASAS NO TOPO");
 draw_small_centered(40,"M FOGO VOLTA");
#else
 draw_small_centered(36,"ATRAVESSE A RODOVIA DE");
 draw_small_centered(48,"4 FAIXAS E CRUZE O RIO");
 draw_small_centered(60,"SOBRE TRONCOS, CROCODILOS");
 draw_small_centered(72,"E VITORIAS-REGIAS");
 draw_small_centered(84,"CABECA DO CROCODILO MATA");
 draw_small_centered(96,"POUSE NAS 5 CASAS DO TOPO");
 draw_small_centered(108,"BONUS CAI COM O TEMPO");
 draw_small_centered(124,"5 6 7 8 PULA  ENTER PAUSA");
 draw_small_centered(136,"T TITULO");
#endif
}
static void draw_num_line(int row,const char*label,int v){char buf[40],num[10];scopy(buf,label);num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);draw_num_line(3,"NIVEL ",level);
 draw_num_line(4,"CASAS ",homes_total);draw_num_line(5,"RECORD ",hi_score);
#ifdef SG6
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(150,"M OU FOGO VOLTA");
#endif
}
static void draw_level_msg(void){clear_screen();draw_line(1,"NIVEL LIMPO!",C_TXT);
 draw_num_line(3,"PROXIMO NIVEL ",level);draw_num_line(4,"VIDAS ",lives);
 draw_num_line(5,"PONTOS ",score);}
static void shot_sfx(int period){ay_tone(1,period,8);sound_timer=3;}
static void game_over(void){game_state=3;mirror_score();draw_end();sfx_doom();}
static void level_cleared(void){add_score(500);level++;
 if(lives<9)lives++;game_state=4;state_timer=50;draw_level_msg();sfx_fanfare();}
static int die(int cause){deaths++;lives--;last_death=cause;hud_dirty=1;
 set_msg(cause+1,90);
 if(lives<=0){game_over();return 1;}
 respawn();draw_scene();sfx_bad();return 1;}
static int check_hazards(void){int lane;
 if(frow>=1&&frow<=4){lane=lane_of_row(frow);
  if(!supported(lane,fx+4))return die(2);
  if(lane_type[lane]==1&&croc_head(lane,fx+4))return die(3);
 }else if(frow>=6&&frow<=9){lane=lane_of_row(frow);
  if(road_hit(lane))return die(1);}
 return 0;}
static int hop(int dir){int old_row=frow,i,pad;
 hops++;
 if(dir&MOVE_UP){if(frow>0)frow--;}
 else if(dir&MOVE_DOWN){if(frow<10)frow++;}
 else if(dir&MOVE_LEFT){fx-=8;if(fx<0)fx=0;}
 else if(dir&MOVE_RIGHT){fx+=8;if(fx>120)fx=120;}
 shot_sfx(160);
 if(frow<best_row){best_row=frow;add_score(10);}
 if(frow==0){pad=-1;
  for(i=0;i<NHOMES;i++)
   if(fx+4>=pad_x[i]-7&&fx+4<=pad_x[i]+7)pad=i;
  if(pad<0||(homes_mask&(1<<pad)))return die(6);
  homes_mask|=1<<pad;homes_count++;homes_total++;
  add_score(100+bonus);set_msg(1,90);hud_dirty=1;
  if(homes_count>=NHOMES){level_cleared();return 1;}
  respawn();draw_scene();sfx_enc();return 1;}
 if(check_hazards())return 1;
 draw_row(old_row);
 if(frow!=old_row)draw_row(frow);
 return 0;}
static int eff_div(int lane){int d=lane_div[lane];
 if(level>=2&&(lane&1)==0)d--;
 if(level>=4)d--;
 if(d<1)d=1;
 return d;}
static void step_game(int input){
 int dir,i,lane,dirty_rows;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 if(++bonus_tick>=6){bonus_tick=0;bonus--;
  if(bonus%10==0)hud_dirty=1;
  if(bonus<=0){die(4);return;}}
 dir=input&15;
 if(dir&&dir!=prev_dir){hold_frames=0;prev_dir=dir;
  if(hop(dir))return;}
 else if(dir){hold_frames++;
  if(hold_frames>=24&&(hold_frames%12)==0)
   if(hop(dir))return;}
 else hold_frames=0;
 prev_dir=dir;
 dirty_rows=0;
 for(lane=0;lane<NLANES;lane++){
  if(frame_no%eff_div(lane))continue;
  lane_off[lane]=rel_mod(lane_off[lane]+lane_dir[lane],
                         lane_period[lane]);
  dirty_rows|=1<<(lane<4?lane+1:lane+2);
  if(lane_of_row(frow)==lane&&frow>=1&&frow<=4){
   fx+=lane_dir[lane];
   if(fx<-4||fx>124){die(5);return;}}}
 if(check_hazards())return;
 for(i=0;i<=10;i++)
  if(dirty_rows&(1<<i))draw_row(i);
 draw_msg();if(hud_dirty)draw_hud();}
#define MC_PLAY ((volatile unsigned char*)0x0104)
#define MC_PLAYMX ((volatile unsigned char*)0x0105)
#define MC_HEAD ((volatile unsigned char*)0x0106)
#define MC_RCRDPT ((volatile unsigned int*)0x0109)
#define MC_RECORD ((volatile unsigned char*)0x010B)
#define MC_JOB ((volatile unsigned char*)0x0120)
#define MC_SCOREA ((volatile unsigned char*)0x0123)
#define MC_SCOREB ((volatile unsigned char*)0x0124)
#define MC_JOBM ((volatile unsigned char*)0x0130)
#define MC_DSNAM ((volatile unsigned int*)0x0163)
#define MC_DENAM ((volatile unsigned int*)0x0165)
static void gaming_mode_init(void){int i;
 volatile unsigned char*page=(volatile unsigned char*)0x0100;
 for(i=0;i<256;i++)page[i]=0xFF;
 *MC_PLAY=0x01;*MC_PLAYMX=0x01;*MC_HEAD=0x00;*MC_RCRDPT=0x010B;
 for(i=0;i<16;i++)MC_RECORD[i]=0;
 *MC_JOB=0xC9;*MC_SCOREA=0;*MC_SCOREB=0;*MC_JOBM=0xC9;
 page[0x39]=0;page[0x42]=0;page[0x4B]=0;page[0x5E]=0;
 *MC_DSNAM=0x8000;*MC_DENAM=0x8200;}
int main(void){int i;
 level=1;score=0;hi_score=0;lives=5;
 deaths=0;hops=0;homes_total=0;last_death=0;games=0;
 paused=0;frame_no=0;state_timer=0;
 hud_dirty=0;sound_timer=0;msg_code=0;msg_drawn=-1;msg_timer=0;
 prev_dir=0;hold_frames=0;bonus_tick=0;
 for(i=0;i<NLANES;i++)lane_off[i]=lane_off0[i];
 homes_mask=0;homes_count=0;fx=60;frow=10;bonus=300;best_row=10;
 setup_level(1);game_state=0;control_joystick_mode=0;
#ifdef SG6
 sg_target=(unsigned char*)0x8000;
#endif
 __asm__("\tdi\n");gaming_mode_init();
#if defined(SG6)
 z80_outp(0x80,0x60);
#elif defined(MONO)
 z80_outp(0x80,0x9E);
#else
 z80_outp(0x80,0x98);
#endif
 ay_init();
 *(unsigned char*)0x0038=0xC3;
 *(unsigned int*)0x0039=(unsigned int)tick_isr;
 ticks=0;next_frame=0;input_reset();
 __asm__("\tei\n");draw_title();
 for(;;){int input,back;
  poll_input();input=read_input();
  back=control_joystick_mode?ev_char=='9':ev_char=='M'||ev_char=='\\';
  if(game_state==0){
   if(ev_char=='H'){game_state=1;draw_help();}
   else if(ev_char=='M'||ev_char=='\\'||ev_char=='['){control_joystick_mode=0;setup_game();}
   else if(ev_char=='9'){control_joystick_mode=1;setup_game();}
  }else if(game_state==1){
   if(ev_char=='M'||ev_char=='\\'||ev_char=='9'){game_state=0;draw_title();}
  }else if(game_state==3){
   if(back){game_state=0;draw_title();}
  }else if(game_state==4){
   if(--state_timer<=0){setup_level(level);game_state=2;draw_scene();}
  }else if(game_state==2){
   if(ev_char=='T'){game_state=0;draw_title();}
   else if(ev_char=='['){paused=paused?0:1;
    if(paused){
#ifndef SG6
     draw_small_centered(88,"PAUSA");
#else
     mini_text(24,22,"PAUSA",C_TXT);
#endif
    }else draw_scene();
   }else if(!paused)step_game(input);
  }
  frame_wait();}
 return 0;}
