/*
 * LUNAR LANDER ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao 100% original, escrita do zero em C (z88dk,
 * alvo +mc1000), das regras classicas do pouso lunar
 * associadas ao Lunar Lander do Sinclair ZX81: descer o
 * modulo sobre a plataforma plana do terreno lunar
 * gastando combustivel nos propulsores, com velocidade
 * vertical e horizontal baixas no toque; tocar fora da
 * plataforma ou rapido demais destroi o modulo. Nenhuma
 * ROM foi baixada e nenhum codigo, desenho ou som de
 * qualquer edicao original foi copiado; terreno, desenhos
 * e sons sao originais, feitos para o MC-1000.
 * Ressalva: a confirmacao publica da edicao ZX81 e de
 * suas regras especificas nao foi possivel nesta sessao
 * (a busca publica falhou); as regras implementadas sao
 * as classicas do genero, declaradas no README, e a
 * conferencia da edicao fica pendente antes de publicar.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 19 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias anteriores: modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental. Tres versoes do mesmo
 * fonte: CG6 colorida (principal, 128x192, 4 cores CSS=0,
 * porta $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * 256x192 logico 128x192, preto sobre branco, $80=$9E) e
 * blocos SG6 (-DSG6, 64x48 elementos, $80=$60, letras de
 * bloco; A/S global, sem misturar texto com blocos;
 * EMU1000 nao renderiza SG6). Limite 16 KB: BSS < $4000.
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

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_SKY     4
#define C_GROUND  0
#define C_SHIP    1
#define C_FLAME   3
#define C_PAD     3
#define C_STAR    1
#define C_WARN    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_SKY     1
#define C_GROUND  0
#define C_SHIP    0
#define C_FLAME   0
#define C_PAD     0
#define C_STAR    0
#define C_WARN    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_SKY     2
#define C_GROUND  0
#define C_SHIP    1
#define C_FLAME   3
#define C_PAD     3
#define C_STAR    1
#define C_WARN    3
#define BG_BYTE   0x00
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
    ld      (hl), 0x00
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
    if (!control_joystick_mode) {       /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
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
 * Pouso lunar: modulo com gravidade, propulsor principal e
 * laterais, combustivel limitado, terreno irregular com uma
 * plataforma plana. Pouso vale se os pes tocarem dentro da
 * plataforma com velocidade vertical <= 30 e horizontal
 * entre -18 e 18 (unidades de 1/32 px por quadro, ~30 fps);
 * fora da plataforma ou rapido demais, o modulo se perde.
 * 3 vidas; cada pouso avanca de nivel (plataforma menor a
 * partir do nivel 2, menos combustivel, vento lateral do
 * nivel 3). Pontos: 100 + 25/nivel + combustivel/10 +
 * bonus de suavidade (30 - vy) * 2. Coordenadas logicas
 * 128x192 nas tres versoes. */
#define COLS 16
#define SHIP_W 12
#define SHIP_H 10
#define CEIL_Y 22
#define SAFE_VY 30
#define SAFE_VX 18

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 mensagem */
int level, lives, score, hi_score;
int fuel, vx, vy, wind, thrust_on;
int ship_x, ship_y, ship_x32, ship_y32;
int pad_x, pad_w, pad_y, altitude;
int landed, crashed, landings, crashes;
int paused, games, state_timer, frame_no;
static int heights[COLS];
static int star_x[24], star_y[24];
static int old_x, old_y, old_flame, msg_kind, hud_dirty;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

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

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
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
    mini_text(0, 1, buf, C_TXT);
    scopy(buf, "N");
    num_to_str(num, level); scat(buf, num);
    mini_text(24, 1, buf, C_TXT);
    scopy(buf, "C");
    num_to_str(num, fuel); scat(buf, num);
    mini_text(34, 1, buf, fuel > 150 ? C_TXT : C_WARN);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(54, 1, buf, C_TXT);
#else
    rect(0, 0, 128, 8, C_SKY);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " NV");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " VD");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(2, 1, buf, C_TXT, 1);
    rect(0, 8, 128, 8, C_SKY);
    scopy(buf, "COMB ");
    num_to_str(num, fuel); scat(buf, num);
    draw_text_xy(2, 9, buf, fuel > 150 ? C_TXT : C_WARN, 1);
    scopy(buf, "VX");
    num_to_str(num, vx); scat(buf, num);
    draw_text_xy(52, 9, buf,
                 (vx > SAFE_VX || vx < -SAFE_VX) ? C_WARN : C_TXT, 1);
    scopy(buf, "VY");
    num_to_str(num, vy); scat(buf, num);
    draw_text_xy(88, 9, buf, vy > SAFE_VY ? C_WARN : C_TXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_stars(void)
{
    int i;
    for (i = 0; i < 24; i++)
        rect(star_x[i], star_y[i], 1, 1, C_STAR);
}

static void draw_terrain_col(int col, int from_y)
{
    int top = heights[col];
    if (from_y > top)
        top = from_y;
    if (top < 192) {
#ifdef SG6
        rect_el(col * 4, top >> 2, 4, 48 - (top >> 2), C_GROUND);
#else
        rect(col * 8, top, 8, 192 - top, C_GROUND);
#endif
    }
}

static void draw_pad(void)
{
#ifdef SG6
    rect_el(pad_x >> 1, (pad_y - 2) >> 2, pad_w >> 1, 1, C_PAD);
#elif defined(MONO)
    rect(pad_x, pad_y - 4, pad_w, 2, C_GROUND);
    rect(pad_x, pad_y - 2, pad_w, 2, C_SKY);
    rect(pad_x, pad_y, 2, 4, C_SKY);
    rect(pad_x + pad_w - 2, pad_y, 2, 4, C_SKY);
#else
    rect(pad_x, pad_y - 2, pad_w, 2, C_PAD);
    rect(pad_x, pad_y, 2, 4, C_PAD);
    rect(pad_x + pad_w - 2, pad_y, 2, 4, C_PAD);
#endif
}

static void draw_terrain(void)
{
    int c;
    for (c = 0; c < COLS; c++)
        draw_terrain_col(c, 0);
    draw_pad();
}

static void draw_ship_at(int x, int y, int flame)
{
    if (flame) {
        rect(x + 5, y + SHIP_H, 2, 4 + (frame_no & 2), C_FLAME);
        rect(x + 4, y + SHIP_H, 1, 2, C_FLAME);
        rect(x + 7, y + SHIP_H, 1, 2, C_FLAME);
    }
    rect(x + 4, y, 4, 3, C_SHIP);          /* cupula */
    rect(x + 2, y + 3, 8, 4, C_SHIP);      /* corpo */
    rect(x + 5, y + 4, 2, 2, C_SKY);       /* janela */
    rect(x + 1, y + 7, 2, 3, C_SHIP);      /* pernas */
    rect(x + 9, y + 7, 2, 3, C_SHIP);
    rect(x, y + 9, 4, 1, C_SHIP);          /* pes */
    rect(x + 8, y + 9, 4, 1, C_SHIP);
}

static void erase_ship(void)
{
    int c, i, x0 = old_x - 1, y0 = old_y, x1 = old_x + 13;
    int y1 = old_y + 17;
    rect(x0, y0, 15, 17, C_SKY);
    for (i = 0; i < 24; i++)
        if (star_x[i] >= x0 && star_x[i] < x1
            && star_y[i] >= y0 && star_y[i] < y1)
            rect(star_x[i], star_y[i], 1, 1, C_STAR);
    for (c = 0; c < COLS; c++)
        if (c * 8 < x1 && c * 8 + 8 > x0 && heights[c] < y1)
            draw_terrain_col(c, y0);
    if (pad_x < x1 && pad_x + pad_w > x0 && pad_y - 2 < y1)
        draw_pad();
    if (y0 < 16)
        hud_dirty = 1;
}

static void draw_scene(void)
{
    clear_screen();
    rect(0, 0, 128, 192, C_SKY);
    draw_stars();
    draw_terrain();
    draw_hud();
    draw_ship_at(ship_x, ship_y, thrust_on);
    old_x = ship_x;
    old_y = ship_y;
    old_flame = thrust_on;
}

static void gen_terrain(void)
{
    int c, h, pad_col, pad_cols;
    rng_state = (unsigned int)(0xACE1U + level * 997
                               + landings * 131 + crashes * 17
                               + games * 31);
    h = 162;
    for (c = 0; c < COLS; c++) {
        h += (int)(rnd() % 21) - 10;
        if (h < 146) h = 146;
        if (h > 182) h = 182;
        heights[c] = h;
    }
    for (c = 0; c < 24; c++) {
        star_x[c] = (int)(rnd() % 126) + 1;
        star_y[c] = 20 + (int)(rnd() % 110);
    }
    pad_w = level <= 1 ? 24 : 16;
    pad_cols = pad_w / 8;
    pad_col = 2 + (int)(rnd() % (unsigned int)(12 - pad_cols));
    pad_x = pad_col * 8;
    pad_y = heights[pad_col];
    if (pad_y < 154) pad_y = 154;
    if (pad_y > 176) pad_y = 176;
    for (c = 0; c < pad_cols; c++)
        heights[pad_col + c] = pad_y;
}

static void setup_level(void)
{
    gen_terrain();
    fuel = 900 - 40 * (level - 1);
    if (fuel < 520) fuel = 520;
    wind = 0;
    if (level >= 3)
        wind = (level & 1) ? 1 : -1;
    ship_x = pad_x < 64 ? 100 : 16;
    ship_y = 34;
    ship_x32 = ship_x * 32;
    ship_y32 = ship_y * 32;
    vx = pad_x < 64 ? -12 : 12;
    vy = 0;
    thrust_on = 0;
    landed = 0;
    crashed = 0;
    altitude = pad_y - (ship_y + SHIP_H);
    hud_dirty = 1;
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    landings = 0;
    crashes = 0;
    paused = 0;
    games++;
    mirror_score();
    game_state = 2;
    setup_level();
}

static void draw_title(void)
{
    level = 1;
    gen_terrain();
    ship_x = pad_x + (pad_w - SHIP_W) / 2;
    ship_y = pad_y - 2 - SHIP_H;
    thrust_on = 0;
    clear_screen();
    rect(0, 0, 128, 192, C_SKY);
    draw_stars();
    draw_terrain();
    draw_ship_at(ship_x, ship_y, 0);
    draw_line(0, "LUNAR", C_TXT);
    draw_line(1, "LANDER", C_TXT);
#ifdef SG6
    draw_line(3, "POUSE NA BASE", C_TXT);
    draw_line(4, "H AJUDA", C_TXT);
    draw_line(5, "M OU FOGO", C_TXT);
#else
    draw_line(3, "POUSE NA BASE", C_TXT);
    draw_line(4, "DEVAGAR", C_TXT);
    draw_line(5, "H AJUDA", C_TXT);
    draw_line(6, "M COMECA", C_TXT);
    draw_line(7, "FOGO JOYSTICK", C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
    rect(0, 0, 128, 192, C_SKY);
    draw_stars();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "O P LADOS", C_TXT);
    draw_line(2, "M PROPULSOR", C_TXT);
    draw_line(3, "Q TAMBEM SOBE", C_TXT);
    draw_line(4, "POUSE DEVAGAR", C_TXT);
    draw_line(5, "NA PLATAFORMA", C_TXT);
    draw_line(6, "ENTER PAUSA", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static void draw_game_over(void)
{
    char buf[24], num[10];
    clear_screen();
    rect(0, 0, 128, 192, C_SKY);
    draw_stars();
    draw_terrain();
    draw_line(0, "FIM DE JOGO", C_TXT);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(2, buf, C_TXT);
    scopy(buf, "RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_line(5, "M TITULO", C_TXT);
}

static void finish_attempt(int ok)
{
    ay_noise(16, 0);
    thrust_on = 0;
    if (ok) {
        int bonus = 100 + 25 * level + fuel / 10
            + (SAFE_VY - vy) * 2;
        if (bonus < 0) bonus = 0;
        score += bonus;
        landings++;
        landed = 1;
        mirror_score();
        draw_scene();
        draw_line(2, "POUSO BOM", C_TXT);
        sfx_fanfare();
    } else {
        int i;
        crashes++;
        crashed = 1;
        lives--;
        for (i = 0; i < 8; i++)
            rect(ship_x + (int)(rnd() % 14) - 1,
                 ship_y + (int)(rnd() % 12), 3, 3, C_FLAME);
        draw_line(2, "MODULO PERDIDO", C_TXT);
        sfx_doom();
    }
    msg_kind = ok ? 1 : 2;
    game_state = 4;
    state_timer = 75;
}

static void step_game(int input, int fire_held)
{
    int left, right, surf, col_l, col_r, bottom;
    frame_no++;
    left = (input & MOVE_LEFT) != 0;
    right = (input & MOVE_RIGHT) != 0;
    thrust_on = 0;
    if ((input & MOVE_UP) || fire_held)
        thrust_on = 1;
    if (fuel <= 0) {
        thrust_on = 0;
        left = 0;
        right = 0;
    }
    vy += 1;                              /* gravidade */
    if (thrust_on) {
        vy -= 3;
        fuel -= 2;
    }
    if ((frame_no & 1) == 0) {
        if (left) {
            vx -= 1;
            fuel -= 1;
        }
        if (right) {
            vx += 1;
            fuel -= 1;
        }
    }
    if (wind != 0 && (frame_no % 6) == 0)
        vx += wind;
    if (fuel < 0) fuel = 0;
    if (vx > 72) vx = 72;
    if (vx < -72) vx = -72;
    if (vy > 96) vy = 96;
    if (vy < -72) vy = -72;
    ship_x32 += vx;
    ship_y32 += vy;
    if (ship_x32 < 2 * 32) {
        ship_x32 = 2 * 32;
        vx = 0;
    }
    if (ship_x32 > 114 * 32) {
        ship_x32 = 114 * 32;
        vx = 0;
    }
    if (ship_y32 < CEIL_Y * 32) {
        ship_y32 = CEIL_Y * 32;
        if (vy < 0) vy = 0;
    }
    ship_x = ship_x32 >> 5;
    ship_y = ship_y32 >> 5;
    col_l = (ship_x + 1) >> 3;
    col_r = (ship_x + 10) >> 3;
    if (col_l < 0) col_l = 0;
    if (col_l > 15) col_l = 15;
    if (col_r < 0) col_r = 0;
    if (col_r > 15) col_r = 15;
    surf = heights[col_l] < heights[col_r]
        ? heights[col_l] : heights[col_r];
    bottom = ship_y + SHIP_H;
    altitude = surf - bottom;
    if (bottom >= surf) {
        int on_pad = ship_x + 1 >= pad_x
            && ship_x + 11 <= pad_x + pad_w
            && surf == pad_y;
        ship_y = surf - SHIP_H;
        if (on_pad)
            ship_y = pad_y - 2 - SHIP_H;
        ship_y32 = ship_y * 32;
        erase_ship();
        draw_ship_at(ship_x, ship_y, 0);
        old_x = ship_x;
        old_y = ship_y;
        old_flame = 0;
        if (on_pad && vy <= SAFE_VY
            && vx >= -SAFE_VX && vx <= SAFE_VX)
            finish_attempt(1);
        else
            finish_attempt(0);
        return;
    }
    if (ship_x != old_x || ship_y != old_y
        || thrust_on != old_flame
        || (thrust_on && (frame_no & 2) == 0)) {
        erase_ship();
        draw_ship_at(ship_x, ship_y, thrust_on);
        old_x = ship_x;
        old_y = ship_y;
        old_flame = thrust_on;
    }
    ay_noise(8, thrust_on ? 5 : 0);
    if ((frame_no & 7) == 0 || hud_dirty)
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
    fuel = 900;
    vx = 0; vy = 0; wind = 0; thrust_on = 0;
    ship_x = 16; ship_y = 34;
    ship_x32 = ship_x * 32;
    ship_y32 = ship_y * 32;
    pad_x = 0; pad_w = 24; pad_y = 160; altitude = 0;
    landed = 0; crashed = 0; landings = 0; crashes = 0;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    msg_kind = 0; hud_dirty = 0;
    old_x = ship_x; old_y = ship_y; old_flame = 0;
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
        int input, fire_held;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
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
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                if (msg_kind == 1) {
                    level++;
                    game_state = 2;
                    setup_level();
                } else if (lives > 0) {
                    game_state = 2;
                    setup_level();
                } else {
                    game_state = 3;
                    draw_game_over();
                }
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                ay_noise(16, 0);
                game_state = 0;
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                ay_noise(16, 0);
                if (paused)
                    draw_line(3, "PAUSA", C_TXT);
                else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_held);
            }
        }
        frame_wait();
    }
    return 0;
}
