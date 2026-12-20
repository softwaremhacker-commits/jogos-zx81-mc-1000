/*
 * GALAXY JAILBREAK ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Substituto declarado do Battlezone na sequencia 25: nao
 * houve edicao ZX81 do Battlezone (as fontes publicas listam
 * arcade, Atari 2600/8-bit/ST, Apple II, VIC-20, C64, IBM PC
 * e ZX Spectrum 1984 da Quicksilva; nenhum ZX81). Galaxy
 * Jailbreak e classico ZX81 confirmado (Romik Software,
 * 1983, ZX81 16K, catalogo publico e resenhas da epoca).
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas: base missil
 * embaixo que move e atira (ate cinco misseis), generais
 * alienigenas presos numa area murada no alto, soldados que
 * surgem por hiperespaco e removem tijolos da parede,
 * generais soltos que passam a bombardear a base, 50
 * pontos por general (que vira soldados) e 20 por soldado.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou som
 * do original foi copiado; desenhos e sons sao originais,
 * feitos para o MC-1000. Adaptacoes declaradas no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 25 do conjunto ZX 81 - MC 1000. Motor no padrao
 * da sequencia 24 (berzerk): modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick. Tres versoes do mesmo fonte: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO, 256x192,
 * preto sobre branco, $80=$9E) e blocos SG6 (-DSG6,
 * 64x48 elementos, $80=$60, letras de bloco; A/S global,
 * sem misturar texto com blocos; EMU1000 nao renderiza
 * SG6). Limite duro 16 KB: BSS abaixo de $4000.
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
#define C_WALL    2
#define C_BASE  0
#define C_SOLD   1
#define C_GEN    3
#define C_SHOT    1
#define C_BOMB   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_BASE  0
#define C_SOLD   0
#define C_GEN    0
#define C_SHOT    0
#define C_BOMB   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    1
#define C_BASE  0
#define C_SOLD   1
#define C_GEN    3
#define C_SHOT    1
#define C_BOMB   3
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
 * Base missil embaixo (move esquerda/direita, ate 5 misseis
 * por vez). No alto, a prisao: parede de tijolos (grade
 * 10x5) com 4 generais alienigenas dentro, andando. Soldados
 * alienigenas surgem por hiperespaco fora da prisao, voam
 * ate a parede e removem um tijolo ao bater nela (e somem).
 * Com um tijolo faltando, um general escapa pela brecha,
 * passa a voar sobre o campo e a soltar bombas na base.
 * Soldado vale 20, general vale 50 e, ao ser atingido,
 * vira ate cinco soldados (limite das vagas). Limpar a onda
 * (nenhum general e nenhum soldado) reconstroi a prisao no
 * nivel seguinte, mais rapido. Bomba na base custa 1 das 3
 * vidas (vida extra a cada 5000). Coordenadas logicas
 * 128x192 nas tres versoes; desenho incremental. */
#define MAX_G 4
#define MAX_S 8
#define MAX_M 5
#define MAX_B 4
#define JX 24
#define JY 24
#define BASE_Y 176

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 transicao */
int level, lives, score, hi_score;
int px, paused, shots_fired, deaths, completed;
int kills_soldiers, kills_generals, escaped_total;
int generals_alive, soldiers_alive, bricks_left;
int frame_no, grace_timer, games, state_timer, next_bonus_life;
int spawn_timer, fire_cool;
unsigned char gx[MAX_G], gy[MAX_G], galive[MAX_G], gesc[MAX_G];
signed char gdx[MAX_G], gdy[MAX_G];
unsigned char sx[MAX_S], sy[MAX_S], salive[MAX_S];
unsigned char stx[MAX_S], sty[MAX_S], sinside[MAX_S];
unsigned char mx_[MAX_M], my_[MAX_M], mactive[MAX_M];
unsigned char bx_[MAX_B], by_[MAX_B], bactive[MAX_B];
unsigned char bricks[50];
static int hud_dirty, sound_timer;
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

static void add_score(int n)
{
    score += n;
    mirror_score();
    hud_dirty = 1;
    if (score >= next_bonus_life) {
        next_bonus_life += 5000;
        if (lives < 6) {
            lives++;
            sfx_fanfare();
        }
    }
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

static int is_perimeter(int cx, int cy)
{
    if (cy == 0 || cy == 4) return 1;
    if (cx == 0 || cx == 9) return 1;
    return 0;
}

static void count_all(void)
{
    int i, n = 0, m = 0, b = 0;
    for (i = 0; i < MAX_G; i++)
        if (galive[i]) n++;
    for (i = 0; i < MAX_S; i++)
        if (salive[i]) m++;
    for (i = 0; i < 50; i++)
        if (bricks[i]) b++;
    generals_alive = n;
    soldiers_alive = m;
    bricks_left = b;
}

static void draw_hud(void)
{
    char buf[40], num[10];
    count_all();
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
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "N");
    num_to_str(num, level); scat(buf, num);
    mini_text(28, 0, buf, C_TXT);
    scopy(buf, "G");
    num_to_str(num, generals_alive); scat(buf, num);
    mini_text(40, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(52, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "NV");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(56, 2, buf, C_TXT, 1);
    scopy(buf, "GN");
    num_to_str(num, generals_alive); scat(buf, num);
    draw_text_xy(84, 2, buf, C_TXT, 1);
    scopy(buf, "VD");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(108, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_brick(int cx, int cy)
{
    int x = JX + cx * 8, y = JY + cy * 8;
    rect(x, y, 8, 8, C_BG);
    if (bricks[cy * 10 + cx]) {
        rect(x, y + 1, 8, 6, C_WALL);
        rect(x + 3, y + 1, 1, 6, C_BG);
    }
}

static void draw_base_at(int x)
{
    rect(x - 7, BASE_Y + 6, 15, 5, C_BASE);
    rect(x - 3, BASE_Y + 2, 7, 4, C_BASE);
    rect(x - 1, BASE_Y - 4, 3, 6, C_TXT);
}

static void erase_base_at(int x)
{
    rect(x - 7, BASE_Y - 4, 15, 15, C_BG);
}

static void draw_general_at(int x, int y)
{
#ifdef SG6
    int ex = x >> 1, ey = y >> 2;
    rect_el(ex - 2, ey, 5, 2, C_GEN);
    sg_plot_el(ex - 2, ey - 1, C_GEN);
    sg_plot_el(ex, ey - 1, C_GEN);
    sg_plot_el(ex + 2, ey - 1, C_GEN);
    sg_plot_el(ex - 1, ey, C_BG);
    sg_plot_el(ex + 1, ey, C_BG);
    return;
#endif
    rect(x - 4, y - 1, 9, 6, C_GEN);
    rect(x - 4, y - 5, 2, 4, C_GEN);
    rect(x - 1, y - 5, 2, 4, C_GEN);
    rect(x + 3, y - 5, 2, 4, C_GEN);
    rect(x - 2, y + 1, 1, 1, C_BG);
    rect(x + 2, y + 1, 1, 1, C_BG);
}

static void erase_general_at(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 2, (y >> 2) - 1, 5, 3, C_BG);
#else
    rect(x - 4, y - 5, 9, 10, C_BG);
#endif
}

static void draw_soldier_at(int x, int y)
{
#ifdef SG6
    int ex = x >> 1, ey = y >> 2;
    rect_el(ex - 2, ey, 4, 2, C_SOLD);
    sg_plot_el(ex - 1, ey, C_BG);
    sg_plot_el(ex + 1, ey, C_BG);
    return;
#endif
    rect(x - 3, y - 2, 7, 5, C_SOLD);
    rect(x - 1, y - 4, 3, 2, C_SOLD);
    rect(x - 1, y, 1, 1, C_BG);
    rect(x + 1, y, 1, 1, C_BG);
}

static void erase_soldier_at(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 2, y >> 2, 4, 2, C_BG);
#else
    rect(x - 3, y - 4, 7, 7, C_BG);
#endif
}

static void redraw_bricks_near(int x, int y)
{
    int cx, cy;
    for (cy = 0; cy < 5; cy++)
        for (cx = 0; cx < 10; cx++)
            if (bricks[cy * 10 + cx]
                && JX + cx * 8 - x > -14 && JX + cx * 8 - x < 14
                && JY + cy * 8 - y > -14 && JY + cy * 8 - y < 14)
                draw_brick(cx, cy);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAX_G; i++)
        if (galive[i]) draw_general_at(gx[i], gy[i]);
    for (i = 0; i < MAX_S; i++)
        if (salive[i]) draw_soldier_at(sx[i], sy[i]);
    draw_base_at(px);
}

static void draw_scene(void)
{
    int cx, cy;
    clear_screen();
    for (cy = 0; cy < 5; cy++)
        for (cx = 0; cx < 10; cx++)
            if (bricks[cy * 10 + cx])
                draw_brick(cx, cy);
    rect(0, BASE_Y + 11, 128, 1, C_TXT);
    draw_hud();
    draw_entities();
}

static void spawn_soldier_at(int x, int y, int inside)
{
    int i, tries, cx, cy;
    for (i = 0; i < MAX_S; i++)
        if (!salive[i]) {
            salive[i] = 1;
            sx[i] = (unsigned char)x;
            sy[i] = (unsigned char)y;
            sinside[i] = (unsigned char)inside;
            stx[i] = 64; sty[i] = JY;
            for (tries = 0; tries < 20; tries++) {
                cx = rnd() % 10;
                cy = rnd() % 5;
                if (is_perimeter(cx, cy) && bricks[cy * 10 + cx]) {
                    stx[i] = (unsigned char)(JX + cx * 8 + 4);
                    sty[i] = (unsigned char)(JY + cy * 8 + 4);
                    break;
                }
            }
            draw_soldier_at(sx[i], sy[i]);
            hud_dirty = 1;
            return;
        }
}

static void load_level(void)
{
    int i, cx, cy;
    for (cy = 0; cy < 5; cy++)
        for (cx = 0; cx < 10; cx++)
            bricks[cy * 10 + cx] =
                (unsigned char)is_perimeter(cx, cy);
    for (i = 0; i < MAX_G; i++) {
        galive[i] = 1;
        gesc[i] = 0;
        gx[i] = (unsigned char)(38 + i * 17);
        gy[i] = 44;
        gdx[i] = (i & 1) ? -1 : 1;
        gdy[i] = (i & 2) ? -1 : 1;
    }
    for (i = 0; i < MAX_S; i++) salive[i] = 0;
    for (i = 0; i < MAX_M; i++) mactive[i] = 0;
    for (i = 0; i < MAX_B; i++) bactive[i] = 0;
    px = 64;
    spawn_timer = 150;
    grace_timer = 60;
    fire_cool = 0;
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
    count_all();
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    kills_soldiers = 0;
    kills_generals = 0;
    escaped_total = 0;
    deaths = 0;
    completed = 0;
    shots_fired = 0;
    next_bonus_life = 5000;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_level();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "GALAXY", C_TXT);
    draw_line(1, "JAILBREAK", C_TXT);
#ifdef SG6
    for (i = 0; i < 10; i++) {
        rect(JX + i * 8, 52, 8, 6, C_WALL);
        rect(JX + i * 8, 80, 8, 6, C_WALL);
    }
    draw_general_at(48, 68);
    draw_general_at(80, 68);
    draw_soldier_at(14, 68);
    draw_soldier_at(114, 68);
    draw_small_centered(24, "GENERAIS PRESOS");
    draw_small_centered(30, "ROEM O MURO");
    draw_small_centered(36, "H AJUDA");
    draw_small_centered(42, "M/FOGO COMECA");
#else
    for (i = 0; i < 10; i++) {
        rect(JX + i * 8, 64, 8, 6, C_WALL);
        rect(JX + i * 8, 96, 8, 6, C_WALL);
    }
    draw_general_at(48, 84);
    draw_general_at(80, 84);
    draw_soldier_at(14, 84);
    draw_soldier_at(114, 84);
    draw_base_at(64);
    draw_small_centered(112, "GENERAIS PRESOS");
    draw_small_centered(124, "SOLDADOS ROEM O MURO");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(138, buf);
    draw_small_centered(152, "H AJUDA");
    draw_small_centered(164, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P MOVE A BASE");
    draw_small_centered(18, "M ATIRA ATE 5");
    draw_small_centered(24, "SOLDADO VALE 20");
    draw_small_centered(30, "GENERAL VALE 50");
    draw_small_centered(36, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "O P OU 5 8 MOVE");
    draw_small_centered(54, "M/ESPACO/FOGO ATIRA");
    draw_small_centered(68, "ATE 5 MISSEIS");
    draw_small_centered(82, "SOLDADO ROEM TIJOLO");
    draw_small_centered(96, "GENERAL FOGE E BOMBA");
    draw_small_centered(110, "SOLDADO: 20 PONTOS");
    draw_small_centered(124, "GENERAL: 50 PONTOS");
    draw_small_centered(138, "GENERAL VIRA SOLDADOS");
    draw_small_centered(152, "LIMPE A ONDA TODA");
    draw_small_centered(172, "M OU FOGO VOLTA");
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
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " GN ");
    num_to_str(num, kills_generals); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void die_player(void)
{
    int i;
    deaths++;
    lives--;
    hud_dirty = 1;
    sfx_doom();
    for (i = 0; i < MAX_B; i++) bactive[i] = 0;
    for (i = 0; i < MAX_M; i++) mactive[i] = 0;
    if (lives <= 0) {
        lives = 0;
        mirror_score();
        game_state = 3;
        draw_end();
        return;
    }
    px = 64;
    grace_timer = 120;
    draw_scene();
}

static void wave_clear(void)
{
    completed++;
    add_score(100 * level);
    level++;
    sfx_fanfare();
    game_state = 4;
    state_timer = 60;
    clear_screen();
    draw_line(2, "ONDA LIMPA", C_TXT);
    draw_num_line(4, "NIVEL ", level);
}

static void check_wave(void)
{
    count_all();
    if (game_state == 2 && generals_alive == 0
        && soldiers_alive == 0)
        wave_clear();
}

static void kill_soldier(int i)
{
    salive[i] = 0;
    erase_soldier_at(sx[i], sy[i]);
    redraw_bricks_near(sx[i], sy[i]);
    kills_soldiers++;
    add_score(20);
    hud_dirty = 1;
}

static void kill_general(int i)
{
    int k, x = gx[i], y = gy[i];
    galive[i] = 0;
    erase_general_at(x, y);
    redraw_bricks_near(x, y);
    kills_generals++;
    add_score(50);
    hud_dirty = 1;
    for (k = 0; k < 5; k++)
        spawn_soldier_at(x + (k - 2) * 8, y + ((k & 1) ? 6 : -6),
                         gesc[i] ? 0 : 1);
    sfx_enc();
}

static void fire_missile(void)
{
    int i;
    if (fire_cool > 0)
        return;
    for (i = 0; i < MAX_M; i++)
        if (!mactive[i]) {
            mactive[i] = 1;
            mx_[i] = (unsigned char)px;
            my_[i] = BASE_Y - 6;
            shots_fired++;
            fire_cool = 7;
            ay_tone(1, 300, 8);
            sound_timer = 3;
            return;
        }
}

static void drop_bomb(int x, int y)
{
    int i;
    for (i = 0; i < MAX_B; i++)
        if (!bactive[i]) {
            bactive[i] = 1;
            bx_[i] = (unsigned char)x;
            by_[i] = (unsigned char)(y + 6);
            return;
        }
}

static void step_missiles(void)
{
    int i, k, cx, cy;
    for (i = 0; i < MAX_M; i++) {
        if (!mactive[i])
            continue;
        rect(mx_[i] - 1, my_[i] - 4, 3, 6, C_BG);
        redraw_bricks_near(mx_[i], my_[i]);
        my_[i] -= 4;
        if (my_[i] < 14) {
            mactive[i] = 0;
            continue;
        }
        cx = (mx_[i] - JX) / 8;
        cy = (my_[i] - JY) / 8;
        if (mx_[i] >= JX && mx_[i] < JX + 80
            && my_[i] >= JY && my_[i] < JY + 40
            && bricks[cy * 10 + cx]) {
            mactive[i] = 0;
            draw_brick(cx, cy);
            continue;
        }
        for (k = 0; k < MAX_S; k++)
            if (salive[k]
                && mx_[i] - sx[k] > -5 && mx_[i] - sx[k] < 5
                && my_[i] - sy[k] > -5 && my_[i] - sy[k] < 5) {
                mactive[i] = 0;
                kill_soldier(k);
                sfx_ok();
                break;
            }
        if (!mactive[i])
            continue;
        for (k = 0; k < MAX_G; k++)
            if (galive[k]
                && mx_[i] - gx[k] > -6 && mx_[i] - gx[k] < 6
                && my_[i] - gy[k] > -6 && my_[i] - gy[k] < 6) {
                mactive[i] = 0;
                kill_general(k);
                break;
            }
        if (mactive[i])
            rect(mx_[i] - 1, my_[i] - 4, 3, 6, C_SHOT);
    }
}

static void step_bombs(void)
{
    int i;
    for (i = 0; i < MAX_B; i++) {
        if (!bactive[i])
            continue;
        rect(bx_[i] - 2, by_[i] - 2, 5, 5, C_BG);
        by_[i] += 2 + (level > 3 ? 1 : 0);
        if (by_[i] >= BASE_Y + 10) {
            bactive[i] = 0;
            continue;
        }
        if (grace_timer == 0
            && bx_[i] - px > -8 && bx_[i] - px < 8
            && by_[i] > BASE_Y - 6 && by_[i] < BASE_Y + 10) {
            bactive[i] = 0;
            die_player();
            return;
        }
        rect(bx_[i] - 2, by_[i] - 2, 5, 5, C_BOMB);
    }
}

static void step_generals(void)
{
    int i, speed_mask, period;
    speed_mask = level >= 4 ? 0 : 1;
    period = 150 - (level < 6 ? level * 12 : 72);
    for (i = 0; i < MAX_G; i++) {
        if (!galive[i])
            continue;
        if ((frame_no & speed_mask) == 0) {
            erase_general_at(gx[i], gy[i]);
            gx[i] += gdx[i];
            gy[i] += gdy[i];
            if (gesc[i]) {
                if (gx[i] < 10) { gx[i] = 10; gdx[i] = 1; }
                if (gx[i] > 118) { gx[i] = 118; gdx[i] = -1; }
                if (gy[i] < 16) { gy[i] = 16; gdy[i] = 1; }
                if (gy[i] > 110) { gy[i] = 110; gdy[i] = -1; }
            } else {
                if (gx[i] < JX + 14) { gx[i] = JX + 14; gdx[i] = 1; }
                if (gx[i] > JX + 66) { gx[i] = JX + 66; gdx[i] = -1; }
                if (gy[i] < JY + 14) { gy[i] = JY + 14; gdy[i] = 1; }
                if (gy[i] > JY + 26) { gy[i] = JY + 26; gdy[i] = -1; }
            }
            redraw_bricks_near(gx[i], gy[i]);
            draw_general_at(gx[i], gy[i]);
        }
        if (gesc[i] && grace_timer == 0
            && ((frame_no + i * 37) % period) == 0)
            drop_bomb(gx[i], gy[i]);
    }
}

static void try_escape(void)
{
    int i, cx, cy, missing = 0;
    for (cy = 0; cy < 5; cy++)
        for (cx = 0; cx < 10; cx++)
            if (is_perimeter(cx, cy) && !bricks[cy * 10 + cx])
                missing = 1;
    if (!missing)
        return;
    for (i = 0; i < MAX_G; i++)
        if (galive[i] && !gesc[i]) {
            gesc[i] = 1;
            escaped_total++;
            erase_general_at(gx[i], gy[i]);
            gy[i] = 16;
            gdy[i] = 1;
            redraw_bricks_near(gx[i], gy[i]);
            draw_general_at(gx[i], gy[i]);
            sfx_bad();
            hud_dirty = 1;
            return;
        }
}

static void step_soldiers(void)
{
    int i, cx, cy, dx, dy;
    if (grace_timer == 0 && --spawn_timer <= 0) {
        spawn_timer = 240 - (level < 6 ? level * 24 : 144);
        count_all();
        if (soldiers_alive < 2 + level && generals_alive > 0) {
            int side = rnd() & 1;
            spawn_soldier_at(side ? 10 : 118,
                             20 + (rnd() % 60), 0);
        }
    }
    for (i = 0; i < MAX_S; i++) {
        if (!salive[i])
            continue;
        if (frame_no & 1)
            continue;
        dx = stx[i] - sx[i];
        dy = sty[i] - sy[i];
        if (dx > -4 && dx < 4 && dy > -4 && dy < 4) {
            cx = (stx[i] - JX) / 8;
            cy = (sty[i] - JY) / 8;
            if (cx >= 0 && cx < 10 && cy >= 0 && cy < 5
                && bricks[cy * 10 + cx]) {
                bricks[cy * 10 + cx] = 0;
                erase_soldier_at(sx[i], sy[i]);
                draw_brick(cx, cy);
                salive[i] = 0;
                hud_dirty = 1;
                sfx_bad();
                try_escape();
                continue;
            }
            salive[i] = 0;
            erase_soldier_at(sx[i], sy[i]);
            redraw_bricks_near(sx[i], sy[i]);
            hud_dirty = 1;
            continue;
        }
        erase_soldier_at(sx[i], sy[i]);
        if (dx > 0) sx[i]++;
        else if (dx < 0) sx[i]--;
        if (dy > 0) sy[i]++;
        else if (dy < 0) sy[i]--;
        redraw_bricks_near(sx[i], sy[i]);
        draw_soldier_at(sx[i], sy[i]);
    }
}

static void step_game(int input, int fire_edge, int fire_held)
{
    int dx = 0;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (fire_cool > 0)
        fire_cool--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (input & MOVE_LEFT) dx = -2;
    if (input & MOVE_RIGHT) dx = 2;
    if (dx != 0) {
        int nx = px + dx;
        if (nx < 10) nx = 10;
        if (nx > 118) nx = 118;
        if (nx != px) {
            erase_base_at(px);
            px = nx;
            draw_base_at(px);
        }
    }
    if (fire_held)
        fire_missile();
    (void)fire_edge;
    step_missiles();
    step_soldiers();
    step_generals();
    step_bombs();
    if (game_state != 2)
        return;
    check_wave();
    if (game_state == 2) {
        int i;
        for (i = 0; i < MAX_G; i++)
            if (galive[i]) draw_general_at(gx[i], gy[i]);
        for (i = 0; i < MAX_S; i++)
            if (salive[i]) draw_soldier_at(sx[i], sy[i]);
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
    int prev_fire = 0, i;
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    px = 64;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    grace_timer = 0; spawn_timer = 0; fire_cool = 0;
    kills_soldiers = 0; kills_generals = 0; escaped_total = 0;
    deaths = 0; completed = 0; shots_fired = 0;
    generals_alive = 0; soldiers_alive = 0; bricks_left = 0;
    next_bonus_life = 5000;
    hud_dirty = 0; sound_timer = 0;
    rng_state = 0xACE1U;
    game_state = 0;
    control_joystick_mode = 0;
    for (i = 0; i < MAX_G; i++) { galive[i] = 0; gesc[i] = 0; }
    for (i = 0; i < MAX_S; i++) salive[i] = 0;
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
                step_game(input, fire_edge, fire_held);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
