/*
 * SABOTAGE ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -----------------------------------------------------
 * Troca declarada: o pedido da sequencia 30 era Earth
 * Defence, mas as descricoes publicas mostram edicao so
 * para ZX Spectrum (Artic Computing, 1983/84; ficha com
 * "OTHER VERSIONS: None"), sem edicao ZX81 confirmavel.
 * Substituto: Sabotage (Macronics Systems, ZX81 16K,
 * 1982), confirmado em descricoes publicas: sabotador
 * contra guarda num deposito de caixas de municao, o
 * computador jogando o lado nao escolhido; sabotador com
 * 10 cargas e reacao em cadeia entre caixas que se tocam
 * (caixa 10 pontos, guarda na explosao 800, pego na
 * propria explosao -500, tiro ao alinhar com o guarda em
 * linha/coluna aberta); guarda encurralando o sabotador
 * antes do alvo principal (caixa destruida -20, fracasso
 * do sabotador 500). Recriacao original, escrita do zero
 * em C (z88dk, alvo +mc1000), a partir dessas regras
 * publicas. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado; desenhos e
 * sons sao originais, feitos para o MC-1000. Adaptacoes
 * no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 30 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so celulas que mudam),
 * quem comeca escolhe teclado/joystick (Q e o baixo do
 * joystick 1). Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000.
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
#define C_WALL    0
#define C_PLAYER  1
#define C_GHOST   3
#define C_DOT     1
#define C_LOOT    1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_GHOST   0
#define C_DOT     0
#define C_FRUIT   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PLAYER  1
#define C_GHOST   3
#define C_DOT     1
#define C_LOOT    1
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
    if (scan_line(0xDF) & 0x02) {                      /* M = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;  /* 6 */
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
 * Sabotage (Macronics, ZX81 16K, 1982): sabotador contra
 * guarda num deposito de caixas de municao; o computador
 * joga o lado nao escolhido. Sabotador: 10 cargas, planta
 * e foge; caixa que explode detona as que tocam nela
 * (reacao em cadeia); caixa vale 10, guarda na explosao
 * 800, ser pego na propria explosao custa 500, e alinhar
 * com o guarda em linha/coluna aberta leva tiro. Guarda:
 * encurralar o sabotador antes do alvo principal; caixa
 * destruida tira 20, sabotador fracassado rende 500.
 * Adaptacoes de escala/ritmo no README. */
#define GW 28
#define GH 17
#define GX 8
#define GY 32

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 rodada 5 lado */
int role;         /* 0 sabotador 1 guarda */
int role_sel;
int level, lives, score, hi_score, hi_sab, hi_guard;
int px, py, ax, ay;
int charges, boxes_left, boxes_down, captures, deaths, shots;
int guard_down, completed, games, paused, frame_no, state_timer;
int charge_active, charge_x, charge_y, charge_timer;
int prime_x, prime_y, prime_down;
int ai_timer, ai_state, stun_timer, shot_timer, move_timer;
int fire_prev, fire_cool, msg_code;
unsigned char grid[GW * GH];
static int hud_dirty, sound_timer, msg_drawn;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int iabs(int v) { return v < 0 ? -v : v; }
static int cheb(int x1, int y1, int x2, int y2)
{
    int dx = iabs(x1 - x2), dy = iabs(y1 - y2);
    return dx > dy ? dx : dy;
}
static int manh(int x1, int y1, int x2, int y2)
{
    return iabs(x1 - x2) + iabs(y1 - y2);
}
static unsigned char cell_at(int x, int y)
{
    if (x < 0 || y < 0 || x >= GW || y >= GH)
        return 1;
    return grid[y * GW + x];
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score)
        hi_score = score;
    if (role == 0) {
        if (score > hi_sab) hi_sab = score;
    } else {
        if (score > hi_guard) hi_guard = score;
    }
}

static void add_score(int n)
{
    score += n;
    mirror_score();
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
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect_el(0, 0, 64, 4, C_BG);
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 1, buf, C_TXT);
    scopy(buf, "C");
    num_to_str(num, charges); scat(buf, num);
    mini_text(34, 1, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(48, 1, buf, C_TXT);
    mini_text(60, 1, role == 0 ? "S" : "G", C_TXT);
#else
    rect(0, 0, 128, 14, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "CARG ");
    num_to_str(num, charges); scat(buf, num);
    draw_text_xy(52, 2, buf, C_TXT, 1);
    scopy(buf, "VD ");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(92, 2, buf, C_TXT, 1);
    draw_text_xy(2, 9, role == 0 ? "SABOTADOR" : "GUARDA",
                 C_TXT, 1);
    scopy(buf, "CX ");
    num_to_str(num, boxes_left); scat(buf, num);
    draw_text_xy(52, 9, buf, C_TXT, 1);
    scopy(buf, "NIV ");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(92, 9, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* ---------------- desenho das celulas --------------------------- */

static void draw_cell(int cx, int cy)
{
    int x = GX + cx * 4, y = GY + cy * 8;
    unsigned char v = cell_at(cx, cy);
#ifdef SG6
    if (v == 1)
        rect(x, y, 4, 8, C_WALL);
    else if (v == 2)
        rect(x, y, 4, 8, C_GHOST);
    else if (v == 3)
        rect(x, y, 4, 8, C_TXT);
    else
        rect(x, y, 4, 8, C_BG);
#else
    rect(x, y, 4, 8, C_BG);
    if (v == 1 || v == 2) {
        rect(x, y + 1, 4, 6, v == 2 ? C_GHOST : C_WALL);
        rect(x + 1, y + 3, 2, 2, C_BG);
        if (v == 2)
            rect(x + 1, y, 2, 1, C_TXT);
    } else if (v == 3) {
        rect(x, y, 4, 8, C_GHOST);
        rect(x + 1, y + 2, 2, 4, C_TXT);
    }
#endif
    if (charge_active && cx == charge_x && cy == charge_y) {
#ifdef SG6
        rect(x, y, 4, 8, (frame_no >> 3) & 1 ? C_GHOST : C_TXT);
#else
        rect(x + 1, y + 2, 2, 4,
             (frame_no >> 3) & 1 ? C_GHOST : C_TXT);
        rect(x + 1, y, 2, 2, C_TXT);
#endif
    }
}

static void draw_actor(int is_guard, int cx, int cy)
{
    int x = GX + cx * 4, y = GY + cy * 8;
    unsigned char c = is_guard ? C_GHOST : C_PLAYER;
    draw_cell(cx, cy);
#ifdef SG6
    rect(x, y, 4, 8, c);
#else
    if (is_guard) {
        rect(x, y, 4, 2, c);            /* quepe */
        rect(x + 1, y + 2, 2, 2, c);    /* cabeca */
        rect(x, y + 4, 4, 3, c);        /* corpo largo */
        rect(x, y + 7, 1, 1, c);
        rect(x + 3, y + 7, 1, 1, c);
    } else {
        rect(x + 1, y, 2, 2, c);        /* cabeca */
        rect(x + 1, y + 2, 2, 4, c);    /* corpo */
        rect(x, y + 3, 1, 2, c);
        rect(x + 3, y + 3, 1, 2, c);
        rect(x, y + 7, 1, 1, c);
        rect(x + 3, y + 7, 1, 1, c);
    }
#endif
}

static void draw_actors(void)
{
    draw_actor(role == 1, px, py);
    draw_actor(role == 0, ax, ay);
}

static void draw_border(void)
{
    rect(GX - 2, GY - 2, GW * 4 + 4, 2, C_TXT);
    rect(GX - 2, GY + GH * 8, GW * 4 + 4, 2, C_TXT);
    rect(GX - 2, GY - 2, 2, GH * 8 + 4, C_TXT);
    rect(GX + GW * 4, GY - 2, 2, GH * 8 + 4, C_TXT);
}

static const char *msg_text(int code)
{
    if (code == 1) return "CORRA DA CARGA!";
    if (code == 2) return "GUARDA NA MIRA!";
    if (code == 3) return "CARGA PLANTADA!";
    if (code == 4) return "ERROU O TIRO";
    if (code == 5) return "ALVO PRINCIPAL!";
    return "";
}

static void draw_msg(void)
{
    if (msg_code == msg_drawn)
        return;
    msg_drawn = msg_code;
#ifdef SG6
    rect_el(0, 44, 64, 4, C_BG);
    if (msg_code)
        mini_centered(44, msg_text(msg_code));
#else
    rect(0, 172, 128, 12, C_BG);
    if (msg_code)
        draw_small_centered(174, msg_text(msg_code));
#endif
}

/* so as caixas sobre o fundo ja limpo: redesenhar as 476
 * celulas levava segundos e comia teclas */
static void draw_boxes(void)
{
    int cx, cy;
    unsigned char *p = grid;
    for (cy = 0; cy < GH; cy++)
        for (cx = 0; cx < GW; cx++, p++)
            if (*p)
                draw_cell(cx, cy);
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_border();
    draw_boxes();
    if (role == 1)
        draw_cell(prime_x, prime_y);   /* SG6: cor por byte */
    draw_actors();
    msg_drawn = -1;
    draw_msg();
}

/* ---------------- geracao do deposito --------------------------- */

static int near_spawn(int cx, int cy)
{
    if (cheb(cx, cy, 1, GH - 2) <= 2) return 1;
    if (cheb(cx, cy, GW - 2, 1) <= 2) return 1;
    return 0;
}

static void generate(void)
{
    int i, cx, cy, shape, n, k, ok;
    static const signed char shapes[4][4][2] = {
        {{0,0},{1,0},{0,1},{1,1}},
        {{0,0},{1,0},{2,0},{2,0}},
        {{0,0},{0,1},{0,2},{0,2}},
        {{0,0},{1,0},{0,1},{0,2}}
    };
    static const unsigned char shape_n[4] = {4, 3, 3, 4};
    for (i = 0; i < GW * GH; i++)
        grid[i] = 0;
    boxes_left = 0;
    for (i = 0; i < 90 && boxes_left < 96; i++) {
        cx = 1 + (int)(rnd() % (GW - 4));
        cy = 1 + (int)(rnd() % (GH - 4));
        shape = (int)(rnd() % 4);
        n = shape_n[shape];
        ok = 1;
        for (k = 0; k < n && ok; k++) {
            int x = cx + shapes[shape][k][0];
            int y = cy + shapes[shape][k][1];
            int dx, dy;
            if (near_spawn(x, y))
                ok = 0;
            for (dy = -1; dy <= 1 && ok; dy++)
                for (dx = -1; dx <= 1 && ok; dx++)
                    if (cell_at(x + dx, y + dy) != 0)
                        ok = 0;
        }
        if (!ok)
            continue;
        for (k = 0; k < n; k++) {
            int x = cx + shapes[shape][k][0];
            int y = cy + shapes[shape][k][1];
            if (grid[y * GW + x] == 0) {
                grid[y * GW + x] = 1;
                boxes_left++;
            }
        }
    }
    /* alvo principal: caixa perto do centro */
    prime_x = GW / 2; prime_y = GH / 2; prime_down = 0;
    {
        int best = 999, x, y;
        for (y = 0; y < GH; y++)
            for (x = 0; x < GW; x++)
                if (grid[y * GW + x] == 1) {
                    int d = manh(x, y, GW / 2, GH / 2);
                    if (d < best) {
                        best = d; prime_x = x; prime_y = y;
                    }
                }
        if (role == 1)
            grid[prime_y * GW + prime_x] = 2;
    }
}

static void place_actors(void)
{
    if (role == 0) {
        px = 1; py = GH - 2; ax = GW - 2; ay = 1;
    } else {
        px = GW - 2; py = 1; ax = 1; ay = GH - 2;
    }
}

static void setup_round(int new_game)
{
    if (new_game) {
        level = 1;
        lives = 3;
        score = role == 1 ? 1000 : 0;
        boxes_down = 0;
        captures = 0;
        deaths = 0;
        shots = 0;
        guard_down = 0;
        completed = 0;
        games++;
    }
    charges = 10;
    charge_active = 0;
    charge_timer = 0;
    ai_state = 0;
    ai_timer = 10;
    stun_timer = 0;
    shot_timer = 0;
    move_timer = 0;
    fire_prev = 0;
    fire_cool = 0;
    frame_no = 0;
    paused = 0;
    msg_code = 0;
    generate();
    place_actors();
    mirror_score();
    hud_dirty = 1;
    game_state = 2;
    draw_scene();
}

static void setup_game(int chosen_role)
{
    role = chosen_role;
    hi_score = role == 1 ? hi_guard : hi_sab;
    rng_state = 0xACE1U + (unsigned int)ticks
              + (unsigned int)games * 977U;
    setup_round(1);
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    role = 1;                   /* alvo principal a vista */
    generate();
    place_actors();
    clear_screen();
#ifdef SG6
    draw_small_centered(0, "SABOTAGE");
#else
    draw_line(0, "SABOTAGE", C_TXT);
#endif
    draw_border();
    draw_boxes();
    draw_cell(prime_x, prime_y);
    draw_actors();
#ifdef SG6
    mini_centered(44, "M FOGO H AJUDA");
#else
    scopy(buf, "RECORD S ");
    num_to_str(num, hi_sab); scat(buf, num);
    scat(buf, " G ");
    num_to_str(num, hi_guard); scat(buf, num);
    draw_small_centered(172, buf);
    draw_small_centered(180, "M OU FOGO COMECA  H AJUDA");
#endif
}

static void draw_role(void)
{
    clear_screen();
    draw_line(0, "ESCOLHA O LADO", C_TXT);
    draw_line(2, role_sel == 0 ? "> SABOTADOR" : "  SABOTADOR",
              role_sel == 0 ? C_TXT : C_WALL);
    draw_line(3, role_sel == 1 ? "> GUARDA" : "  GUARDA",
              role_sel == 1 ? C_TXT : C_WALL);
#ifdef SG6
    draw_small_centered(30, "ESQ DIR MUDA");
    draw_small_centered(37, "M FOGO CONFIRMA");
#else
    draw_small_centered(102, "ESQUERDA DIREITA MUDA");
    draw_small_centered(118, "M OU FOGO CONFIRMA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "CAIXA VALE 10");
    draw_small_centered(19, "CADEIA DETONA");
    draw_small_centered(26, "FUJA DA CARGA");
    draw_small_centered(33, "M FOGO VOLTA");
#else
    draw_small_centered(40, "SABOTADOR: 10 CARGAS, CAIXA 10");
    draw_small_centered(54, "GUARDA NA EXPLOSAO 800, PEGO -500");
    draw_small_centered(68, "ALINHADO COM O GUARDA: TIRO");
    draw_small_centered(90, "GUARDA: CAIXA PERDIDA -20");
    draw_small_centered(104, "CAPTURE ANTES DO ALVO VERMELHO");
    draw_small_centered(126, "7 6 5 8 MOVE  M PLANTA/ATIRA");
    draw_small_centered(140, "ENTER PAUSA  T TITULO  M VOLTA");
#endif
}

static void draw_num_line(int row, const char *label, int v)
{
    char buf[40], num[10];
    scopy(buf, label);
    num_to_str(num, v); scat(buf, num);
    draw_line(row, buf, C_TXT);
}

static void draw_end(void)
{
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    draw_line(1, role == 0 ? "SABOTADOR" : "GUARDA", C_TXT);
    draw_num_line(3, "PONTOS ", score);
    draw_num_line(4, "CAIXAS ", boxes_down);
    draw_num_line(5, "CAPTURAS ", captures + guard_down);
    draw_num_line(6, "RECORD ", hi_score);
#ifdef SG6
    draw_small_centered(44, "M FOGO VOLTA");
#else
    draw_small_centered(150, "M OU FOGO VOLTA");
#endif
}

static void draw_round_msg(void)
{
    clear_screen();
    draw_line(1, "MISSAO FEITA!", C_TXT);
    draw_num_line(3, "NIVEL ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void game_over(void)
{
    game_state = 3;
    mirror_score();
    draw_end();
    sfx_doom();
}

static void round_won(void)
{
    completed++;
    level++;
    if (lives < 3)
        lives++;
    game_state = 4;
    state_timer = 50;
    draw_round_msg();
    sfx_fanfare();
}

static void lose_life(void)
{
    if (game_state != 2)
        return;
    deaths++;
    lives--;
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) {
        game_over();
        return;
    }
    charge_active = 0;
    shot_timer = 0;
    stun_timer = 30;
    place_actors();
    draw_scene();
}

/* captura do sabotador pelo guarda (jogador guarda) ou
 * guarda derrubado: rodada vencida com bonus */
static void capture_win(void)
{
    captures++;
    add_score(500);
    round_won();
}

/* ---------------- movimento e IA -------------------------------- */

static int can_enter(int x, int y)
{
    if (x < 0 || y < 0 || x >= GW || y >= GH)
        return 0;
    return grid[y * GW + x] == 0;
}

static void check_overlap(void)
{
    if (game_state != 2)
        return;
    if (px == ax && py == ay) {
        if (role == 0)
            lose_life();
        else
            capture_win();
    }
}

static const signed char dirs[4][2] = {
    {1,0},{-1,0},{0,1},{0,-1}
};

/* um passo guloso rumo ao alvo; avoid=1 foge da carga */
static void ai_step_toward(int tx, int ty, int avoid)
{
    int i, ox = ax, oy = ay, best = 999, bx = ax, by = ay;
    int cur = manh(ax, ay, tx, ty);
    for (i = 0; i < 4; i++) {
        int nx = ax + dirs[i][0], ny = ay + dirs[i][1];
        int d;
        if (!can_enter(nx, ny))
            continue;
        if (avoid && charge_active
            && cheb(nx, ny, charge_x, charge_y) <= 1)
            continue;
        d = manh(nx, ny, tx, ty);
        if (d < best && d <= cur + 1) {
            best = d; bx = nx; by = ny;
        }
    }
    ax = bx; ay = by;
    if (ax != ox || ay != oy) {
        draw_cell(ox, oy);
        draw_actors();
        check_overlap();
    }
}

static void ai_step_away(int cx, int cy)
{
    int i, best = -1, bx = ax, by = ay, ox = ax, oy = ay;
    for (i = 0; i < 4; i++) {
        int nx = ax + dirs[i][0], ny = ay + dirs[i][1];
        int d;
        if (!can_enter(nx, ny))
            continue;
        d = manh(nx, ny, cx, cy);
        if (d > best) {
            best = d; bx = nx; by = ny;
        }
    }
    ax = bx; ay = by;
    if (ax != ox || ay != oy) {
        draw_cell(ox, oy);
        draw_actors();
        check_overlap();
    }
}

static int aligned_clear(int x1, int y1, int x2, int y2)
{
    int x, y, step;
    if (x1 == x2) {
        step = y2 > y1 ? 1 : -1;
        for (y = y1 + step; y != y2; y += step)
            if (grid[y * GW + x1] != 0)
                return 0;
        return 1;
    }
    if (y1 == y2) {
        step = x2 > x1 ? 1 : -1;
        for (x = x1 + step; x != x2; x += step)
            if (grid[y1 * GW + x] != 0)
                return 0;
        return 1;
    }
    return 0;
}

static int ai_adjacent_box(void)
{
    int i;
    for (i = 0; i < 4; i++)
        if (cell_at(ax + dirs[i][0], ay + dirs[i][1]) != 0)
            return 1;
    return 0;
}

static void ai_act(void)
{
    if (stun_timer > 0)
        return;
    if (role == 0) {
        /* guarda persegue; foge da carga no fim do pavio */
        if (charge_active && charge_timer < 45
            && cheb(ax, ay, charge_x, charge_y) <= 3)
            ai_step_away(charge_x, charge_y);
        else
            ai_step_toward(px, py, 0);
    } else {
        /* sabotador procura caixa, planta e foge */
        if (charge_active) {
            if (cheb(ax, ay, charge_x, charge_y) <= 2)
                ai_step_away(charge_x, charge_y);
            return;
        }
        if (charges <= 0)
            return;
        if (ai_adjacent_box()) {
            charge_active = 1;
            charge_x = ax; charge_y = ay;
            charge_timer = 90;
            charges--;
            hud_dirty = 1;
            msg_code = 3;
            shot_sfx(200);
            draw_actors();
            return;
        }
        {
            int tx = prime_x, ty = prime_y, x, y, best = 999;
            if ((10 - charges) % 3 != 2) {
                for (y = 0; y < GH; y++)
                    for (x = 0; x < GW; x++)
                        if (grid[y * GW + x] != 0) {
                            int d = manh(ax, ay, x, y);
                            if (d < best) {
                                best = d; tx = x; ty = y;
                            }
                        }
            }
            ai_step_toward(tx, ty, 0);
        }
    }
}

/* ---------------- explosao em cadeia ---------------------------- */

static void explode(void)
{
    int count = 0, prime_hit = 0, changed = 1;
    int player_blast = 0, ai_blast = 0, x, y, i;
    charge_active = 0;
    /* nucleo: caixas no 3x3 da carga; depois a cadeia se
     * propaga por varreduras (caixa que toca caixa acesa
     * tambem detona), sem fila em BSS */
    for (y = charge_y - 1; y <= charge_y + 1; y++)
        for (x = charge_x - 1; x <= charge_x + 1; x++)
            if (x >= 0 && y >= 0 && x < GW && y < GH
                && grid[y * GW + x] != 0) {
                if (grid[y * GW + x] == 2)
                    prime_hit = 1;
                grid[y * GW + x] = 3;
            }
    while (changed) {
        changed = 0;
        for (y = 0; y < GH; y++)
            for (x = 0; x < GW; x++)
                if (grid[y * GW + x] != 0
                    && grid[y * GW + x] != 3) {
                    for (i = 0; i < 4; i++) {
                        int nx = x + dirs[i][0];
                        int ny = y + dirs[i][1];
                        if (nx >= 0 && ny >= 0 && nx < GW
                            && ny < GH
                            && grid[ny * GW + nx] == 3) {
                            if (grid[y * GW + x] == 2)
                                prime_hit = 1;
                            grid[y * GW + x] = 3;
                            changed = 1;
                            break;
                        }
                    }
                }
    }
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            if (grid[y * GW + x] == 3)
                count++;
    if (cheb(px, py, charge_x, charge_y) <= 1)
        player_blast = 1;
    if (cheb(ax, ay, charge_x, charge_y) <= 1)
        ai_blast = 1;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            if (grid[y * GW + x] == 3) {
                if (cheb(px, py, x, y) <= 1)
                    player_blast = 1;
                if (cheb(ax, ay, x, y) <= 1)
                    ai_blast = 1;
                draw_cell(x, y);
            }
    ay_noise(10, 10);
    shot_sfx(480);
    for (i = 0; i < 10; i++)
        frame_wait();
    ay_noise(16, 0);
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            if (grid[y * GW + x] == 3) {
                grid[y * GW + x] = 0;
                draw_cell(x, y);
            }
    boxes_left -= count;
    boxes_down += count;
    hud_dirty = 1;
    draw_cell(charge_x, charge_y);
    draw_actors();
    msg_code = 0;
    if (prime_hit)
        prime_down = 1;
    if (role == 0) {
        add_score(count * 10);
        if (ai_blast) {
            guard_down++;
            add_score(800);
            ax = GW - 2; ay = 1;
            stun_timer = 90;
            draw_scene();
        }
        if (player_blast) {
            add_score(-500);
            lose_life();
            return;
        }
        if (boxes_left <= 0) {
            add_score(500);
            round_won();
            return;
        }
        if (charges <= 0) {
            game_over();
            return;
        }
    } else {
        add_score(-20 * count);
        if (prime_hit) {
            msg_code = 5;
            game_over();
            return;
        }
        if (ai_blast) {
            capture_win();
            return;
        }
        if (player_blast) {
            lose_life();
            return;
        }
        if (charges <= 0) {
            capture_win();      /* sabotador fracassou */
            return;
        }
    }
}

/* ---------------- passo do jogo --------------------------------- */

static void player_fire(void)
{
    if (role == 0) {
        if (charges > 0 && !charge_active) {
            charge_active = 1;
            charge_x = px; charge_y = py;
            charge_timer = 90;
            charges--;
            hud_dirty = 1;
            msg_code = 1;
            shot_sfx(200);
            draw_actors();
        }
    } else {
        int x, y;
        if (fire_cool > 0)
            return;
        fire_cool = 15;
        shots++;
        shot_sfx(300);
        /* tracante ate o sabotador, se alinhado */
        if (aligned_clear(px, py, ax, ay)
            && manh(px, py, ax, ay) <= 12) {
            if (px == ax) {
                y = py < ay ? py : ay;
                rect(GX + px * 4 + 1, GY + y * 8 + 4, 2,
                     iabs(ay - py) * 8, C_TXT);
            } else {
                x = px < ax ? px : ax;
                rect(GX + x * 4 + 2, GY + py * 8 + 3,
                     iabs(ax - px) * 4, 2, C_TXT);
            }
            capture_win();
            return;
        }
        msg_code = 4;
    }
}

static void step_game(int input, int fire_held)
{
    int dx = 0, dy = 0, ox, oy, period;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (fire_cool > 0) fire_cool--;
    if (stun_timer > 0) stun_timer--;
    if (role == 1 && frame_no % 60 == 0)
        add_score(-1);          /* guarda perde com o tempo */

    /* movimento do jogador, celula a celula */
    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    else if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    if (move_timer > 0)
        move_timer--;
    if ((dx != 0 || dy != 0) && move_timer <= 0) {
        ox = px; oy = py;
        if (can_enter(px + dx, py + dy)) {
            px += dx; py += dy;
            draw_cell(ox, oy);
            draw_actors();
            check_overlap();
            if (game_state != 2)
                return;
        }
        move_timer = 4;
    }

    if (fire_held && !fire_prev)
        player_fire();
    fire_prev = fire_held;
    if (game_state != 2)
        return;

    /* IA */
    period = 8 - level;
    if (period < 5) period = 5;
    if (--ai_timer <= 0) {
        ai_timer = period;
        ai_act();
        if (game_state != 2)
            return;
    }

    /* tiro do guarda alinhado (jogador sabotador) */
    if (role == 0 && stun_timer <= 0
        && aligned_clear(ax, ay, px, py)
        && manh(ax, ay, px, py) <= 9
        && manh(ax, ay, px, py) > 1) {
        shot_timer++;
        msg_code = 2;
        if (shot_timer >= 24) {
            shots++;
            shot_timer = 0;
            lose_life();
            return;
        }
    } else {
        shot_timer = 0;
        if (msg_code == 2)
            msg_code = charge_active ? 1 : 0;
    }

    /* pavio da carga */
    if (charge_active) {
        charge_timer--;
        if ((frame_no & 7) == 0)
            draw_actors();
        if (charge_timer <= 0) {
            explode();
            return;
        }
    } else if (role == 0 && charges <= 0) {
        game_over();
        return;
    }

    if (msg_code == 4 && frame_no % 45 == 0)
        msg_code = 0;
    draw_msg();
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

/* tecla B segurada (bomba no teclado): linha 2, coluna 0 */

int main(void)
{
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    hi_sab = 0;
    hi_guard = 0;
    role = 0;
    role_sel = 0;
    px = 1; py = GH - 2; ax = GW - 2; ay = 1;
    charges = 10;
    boxes_left = 0; boxes_down = 0; captures = 0;
    deaths = 0; shots = 0; guard_down = 0; completed = 0;
    games = 0; paused = 0; frame_no = 0; state_timer = 0;
    charge_active = 0; charge_x = 0; charge_y = 0;
    charge_timer = 0;
    prime_x = 0; prime_y = 0; prime_down = 0;
    ai_timer = 10; ai_state = 0; stun_timer = 0;
    shot_timer = 0; move_timer = 0;
    fire_prev = 0; fire_cool = 0; msg_code = 0;
    hud_dirty = 0; sound_timer = 0; msg_drawn = -1;
    rng_state = 0xACE1U;
    game_state = 0;
    control_joystick_mode = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);
#elif defined(MONO)
    z80_outp(0x80, 0x9E);
#else
    z80_outp(0x80, 0x98);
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
            ? input_fire_joy : input_fire_key;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                role_sel = 0;
                game_state = 5;
                draw_role();
                sfx_ok();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                role_sel = 0;
                game_state = 5;
                draw_role();
                sfx_ok();
            }
        } else if (game_state == 5) {
            if (ev_char == '5' || ev_char == 'O'
                || ev_char == 'Y' || ev_char == '7'
                || ev_char == 'I') {
                role_sel = 0;
                draw_role();
                sfx_ok();
            } else if (ev_char == '8' || ev_char == 'P'
                       || ev_char == '1' || ev_char == '6'
                       || ev_char == 'Q') {
                role_sel = 1;
                draw_role();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[' || ev_char == '9') {
                setup_game(role_sel);
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4) {
            if (--state_timer <= 0)
                setup_round(0);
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
                step_game(input, fire_held);
            }
        }
        frame_wait();
    }
    return 0;
}
