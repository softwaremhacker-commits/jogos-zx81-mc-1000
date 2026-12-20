/*
 * LUNAR RESCUE ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Substituto declarado do Pooyan na sequencia 27: o
 * Pooyan (arcade de 1982) nao teve edicao ZX81 nem
 * Spectrum nas listas publicas de plataformas (arcade,
 * Atari 2600/8-bit, C64, Dragon, MSX, Apple II, Famicom
 * e outros, sem Sinclair). No lugar entra o Lunar
 * Rescue, classico com edicao ZX81 confirmada em
 * catalogo publico (Sinclair Library: "Lunar Rescue",
 * Mikro-Gen Ltd, 1982, ZX81 16K; MobyGames tambem lista
 * a edicao ZX81 de 1982), a partir do arcade de 1979.
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas das regras:
 * o modulo sai da nave-mae, desce pelo campo de
 * asteroides com combustivel contado para o retrofoguete,
 * pousa numa plataforma (50/100/150 conforme o tamanho,
 * plataforma usada some), embarca um dos seis astronautas
 * e sobe atirando nos discos voadores (30/50) que soltam
 * bombas, para acoplar de volta na baia da nave-mae;
 * raspar o casco derruba o astronauta, errar a nave
 * explode o modulo. Fim da onda paga o combustivel que
 * sobrou, o valor por astronauta resgatado (50/100/150/
 * 300 conforme a onda) e 500 por resgatar os seis.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou
 * som do original foi copiado; desenhos e sons sao
 * originais, feitos para o MC-1000. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 27 do conjunto ZX 81 - MC 1000. Motor no padrao
 * da sequencia 26 (carnival): modo de jogo do MC-1000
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
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_LANDER  0
#define C_HAZARD  3
#define C_MOTHER  1
#define C_PAD     0
#define C_ASTRO   1
#define C_SAUCER  3
#define C_SHOT    1
#define C_BOMB    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_LANDER  0
#define C_HAZARD  0
#define C_MOTHER  0
#define C_PAD     0
#define C_ASTRO   0
#define C_SAUCER  0
#define C_SHOT    0
#define C_BOMB    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_LANDER  0
#define C_HAZARD  3
#define C_MOTHER  1
#define C_PAD     0
#define C_ASTRO   1
#define C_SAUCER  3
#define C_SHOT    1
#define C_BOMB    3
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
    if (w <= 0 || h <= 0 || x >= 128 || y >= 192)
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
static const unsigned char sfx_notes[4][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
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
    if (kind == 3) {
        ay_noise(12, 8);
        beep(510, 9, 6);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(0)
#define sfx_fanfare() sfx(2)
#define sfx_doom()    sfx(3)


/* ---------------- o jogo ----------------------------------------
 * Resgate lunar em duas metades com o mesmo botao. Descida
 * (phase 0): o modulo sai da baia da nave-mae (M/fogo solta,
 * ou a nave ejeta sozinha), cai em velocidade constante por
 * seis fileiras de asteroides, so desvia para os lados e o
 * botao vira retrofoguete que freia gastando o combustivel
 * da onda (800, sem reabastecer entre os seis resgates).
 * Pousar numa das seis plataformas vale 50/100/150 conforme
 * a largura, a plataforma some e um astronauta embarca
 * (phase 2). Subida (phase 1): os asteroides viram quatro
 * fileiras de discos (pequeno 50, grande 30) que soltam
 * bombas; o modulo sobe sozinho, o botao atira (um tiro por
 * vez) e acelera a subida, sem gastar combustivel. Da onda
 * 2 um cometa cruza a subida na diagonal. Acoplar exige
 * entrar pela baia: raspar o casco derruba o astronauta
 * (phase 3, sem perder vida), errar a nave explode o modulo.
 * Bater em asteroide/disco/bomba/cometa ou pousar fora da
 * plataforma tambem custa uma das 3 vidas (extra aos 3000).
 * Fechar os seis (resgatados ou perdidos) paga o combustivel
 * restante, o valor por resgatado da onda (50/100/150/300)
 * e 500 se forem os seis, e abre a onda seguinte, mais
 * rapida. */
#define MAX_E 24
#define MAX_BOMB 3
#define MOTHER_Y 16
#define GROUND_Y 176

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 recado */
int level, score, hi_score;        /* level = onda */
int px, py, mx;                    /* modulo e nave-mae */
int lives, fuel, rescued, lost, astronauts_left, aboard;
int deaths, completed, paused, shots_fired, saucers_killed;
int dockings, clips, crashes, launches, landings;
int phase, docked, launch_timer, board_timer, fall_timer;
int pads_alive, entities_alive, bombs_alive, comet_active;
int shot_active, shot_x, shot_y, comet_x, comet_y;
int astro_x, astro_y, extra_life;
int grace_timer, state_timer, frame_no;
int bomb_timer, comet_timer;
int ex[MAX_E], ey[MAX_E];
unsigned char ealive[MAX_E], etype[MAX_E], erow[MAX_E];
signed char edir[MAX_E];
unsigned char pad_x[6], pad_y[6], pad_w[6];
unsigned char pad_val[6], pad_alive[6];
unsigned char bomb_x[MAX_BOMB], bomb_y[MAX_BOMB];
unsigned char bomb_alive[MAX_BOMB];
static int hud_dirty, fuel_dirty, sound_timer;
static int fall_counter, rise_counter, mdir, last_bonus;
static int pending_level, comet_dx, comet_dy;
static unsigned int rng_state;

static const unsigned char pad_def_x[6] = {4, 34, 56, 72, 94, 106};
static const unsigned char pad_def_y[6] = {166, 158, 166, 158, 166, 166};
static const unsigned char pad_def_w[6] = {24, 16, 10, 16, 10, 20};
static const unsigned char pad_def_v[6] = {50, 100, 150, 100, 150, 50};
static const unsigned char astro_home[6] = {32, 54, 70, 92, 108, 102};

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
    if (score < 0)
        score = 0;
    if (score > 30000)
        score = 30000;
    if (!extra_life && score >= 3000) {
        extra_life = 1;
        lives++;
    }
    mirror_score();
    hud_dirty = 1;
}

/* linha pequena centrada, y em pixels logicos nas tres versoes */
static void center_line(int y, const char *s)
{
    int x;
#ifdef SG6
    x = (64 - slen(s) * 4) / 2;
    y = y >> 2;
#else
    x = (128 - slen(s) * 4) / 2;
#endif
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
}

#ifdef SG6
/* fonte mini 3x3 so com os glifos do HUD (F O P R V e digitos) */
static const char mini_chars[] = "FOPRV0123456789";
static const unsigned char mini[15][3] = {
    {7,6,4},{2,5,2},{6,7,4},{6,7,5},{5,2,2},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col, i;
    const unsigned char *g;
    for (; *s; s++) {
        g = 0;
        for (i = 0; mini_chars[i]; i++)
            if (mini_chars[i] == *s)
                g = mini[i];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void count_all(void)
{
    int i;
    entities_alive = 0;
    pads_alive = 0;
    bombs_alive = 0;
    for (i = 0; i < MAX_E; i++)
        if (ealive[i])
            entities_alive++;
    for (i = 0; i < 6; i++)
        if (pad_alive[i])
            pads_alive++;
    for (i = 0; i < MAX_BOMB; i++)
        if (bomb_alive[i])
            bombs_alive++;
}

static void hud_item(int x, const char *label, int v)
{
    char buf[16], num[10];
    scopy(buf, label);
    num_to_str(num, v); scat(buf, num);
#ifdef SG6
    mini_text(x, 0, buf, C_TXT);
#else
    draw_text_xy(x, 2, buf, C_TXT, 1);
#endif
}

static void draw_fuel_bar(void)
{
    int w = fuel / 8;
    unsigned char c;
    if (w > 100) w = 100;
    if (w < 0) w = 0;
    c = fuel > 300 ? C_LANDER : fuel > 120 ? C_TXT : C_HAZARD;
    rect(0, 185, 128, 7, C_BG);
#ifdef SG6
    mini_text(1, 46, "F", C_TXT);
#else
    draw_text_xy(2, 186, "F", C_TXT, 1);
#endif
    rect(24, 186, 100, 4, C_TXT);
    rect(25, 187, 98, 2, C_BG);
    if (w > 2)
        rect(25, 187, w - 2, 2, c);
}

static void draw_hud(void)
{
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
    hud_item(1, "P", score);
    hud_item(33, "O", level);
    hud_item(41, "V", lives);
    hud_item(49, "R", rescued);
#else
    rect(0, 0, 128, 12, C_BG);
    hud_item(2, "PTS ", score);
    hud_item(58, "OND ", level);
    hud_item(94, "V ", lives);
#endif
    draw_fuel_bar();
    hud_dirty = 0;
    fuel_dirty = 0;
}

/* desenhos por tabela (dx,dy,w,h,cor; w=0 encerra) p/ caber
 * nos 16 KB: cada retangulo vira 5 bytes de tabela */
static void draw_shape(int x, int y, const signed char *t)
{
    while (t[2]) {
        rect(x + t[0], y + t[1], t[2], t[3],
             (unsigned char)t[4]);
        t += 5;
    }
}
static const signed char lander_shape[] = {
    -6,2,13,4,C_LANDER, -4,-2,9,4,C_TXT,
    -2,-6,5,4,C_HAZARD, -6,6,4,4,C_HAZARD,
    3,6,4,4,C_HAZARD, 0,0,0,0,0
};
static const signed char asteroid_shape[] = {
    -5,-4,11,8,C_HAZARD, -3,-8,7,4,C_TXT,
    -1,-2,3,4,C_BG, 0,0,0,0,0
};
static const signed char saucer_small[] = {
    -7,0,15,4,C_SAUCER, -4,-4,9,4,C_TXT,
    -2,-8,5,4,C_SAUCER, -5,4,4,4,C_TXT,
    2,4,4,4,C_TXT, 0,0,0,0,0
};
static const signed char saucer_large[] = {
    -9,0,19,4,C_SAUCER, -5,-4,11,4,C_TXT,
    -7,4,4,4,C_TXT, 4,4,4,4,C_TXT, 0,0,0,0,0
};
static const signed char astro_shape[] = {
    -3,-12,7,4,C_TXT, -3,-8,7,4,C_ASTRO,
    -3,-4,3,4,C_ASTRO, 1,-4,3,4,C_ASTRO, 0,0,0,0,0
};
static const signed char comet_shape[] = {
    -4,-4,9,8,C_TXT, -2,-2,5,4,C_HAZARD, 0,0,0,0,0
};

static void draw_lander_at(int x, int y)
{
    draw_shape(x, y, lander_shape);
}

static void draw_entity_at(int i)
{
    if (etype[i] == 0)
        draw_shape(ex[i], ey[i], asteroid_shape);
    else if (etype[i] == 1)
        draw_shape(ex[i], ey[i], saucer_small);
    else
        draw_shape(ex[i], ey[i], saucer_large);
}

static void draw_mother(void)
{
    rect(mx - 16, MOTHER_Y - 4, 32, 4, C_MOTHER);
    rect(mx - 28, MOTHER_Y, 56, 10, C_MOTHER);
    rect(mx - 22, MOTHER_Y + 3, 44, 3, C_BG);
    rect(mx - 28, MOTHER_Y + 10, 20, 4, C_MOTHER);
    rect(mx + 8, MOTHER_Y + 10, 20, 4, C_MOTHER);
    rect(mx - 6, MOTHER_Y + 8, 12, 6, C_BG);   /* baia */
    rect(mx - 8, MOTHER_Y + 8, 2, 6, C_HAZARD);
    rect(mx + 6, MOTHER_Y + 8, 2, 6, C_HAZARD);
}

static void draw_pad_one(int i)
{
    char buf[8];
    if (!pad_alive[i])
        return;
    rect(pad_x[i], pad_y[i] + 4, pad_w[i],
         GROUND_Y - pad_y[i] - 4, C_PAD);
    rect(pad_x[i], pad_y[i],
         pad_w[i], 4,
         pad_val[i] >= 150 ? C_HAZARD
         : pad_val[i] >= 100 ? C_TXT : C_LANDER);
#ifndef SG6
    num_to_str(buf, pad_val[i]);
    draw_text_xy(pad_x[i] + pad_w[i] / 2 - 6,
                 pad_y[i] - 8, buf, C_TXT, 1);
#endif
    draw_shape(astro_home[i], GROUND_Y, astro_shape);
}

static void draw_pads(void)
{
    int i;
    rect(0, GROUND_Y, 128, 9, C_PAD);
    for (i = 0; i < 8; i++)
        rect(6 + i * 16, GROUND_Y + 3, 5, 2, C_BG);
    for (i = 0; i < 6; i++)
        draw_pad_one(i);
}

static int near_pt(int x, int y, int cx, int cy, int r)
{
    return x - cx > -r && x - cx < r
        && y - cy > -r && y - cy < r;
}

static void draw_entities_near(int cx, int cy, int r)
{
    int i;
    if (cy < 48)
        draw_mother();
    for (i = 0; i < MAX_E; i++)
        if (ealive[i] && near_pt(ex[i], ey[i], cx, cy, r))
            draw_entity_at(i);
    if (cy > 138) {
        rect(cx > 18 ? cx - 18 : 0, GROUND_Y, 36, 9, C_PAD);
        for (i = 0; i < 6; i++)
            if (near_pt(pad_x[i] + pad_w[i] / 2, cy, cx, cy, 26))
                draw_pad_one(i);
    }
    for (i = 0; i < MAX_BOMB; i++)
        if (bomb_alive[i]
            && near_pt(bomb_x[i], bomb_y[i], cx, cy, r))
            rect(bomb_x[i] - 1, bomb_y[i] - 3, 3, 7, C_BOMB);
    if (comet_active && near_pt(comet_x, comet_y, cx, cy, r))
        draw_shape(comet_x, comet_y, comet_shape);
    if (shot_active && near_pt(shot_x, shot_y, cx, cy, r))
        rect(shot_x - 1, shot_y - 3, 2, 7, C_SHOT);
    if (phase == 2 || phase == 3)
        draw_shape(astro_x, astro_y, astro_shape);
    draw_lander_at(px, py);
}

static void erase_area(int x, int y, int w, int h)
{
    rect(x, y, w, h, C_BG);
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_mother();
    draw_pads();
    draw_entities_near(64, 96, 200);
}

static void clear_projectiles(void)
{
    int i;
    shot_active = 0;
    comet_active = 0;
    for (i = 0; i < MAX_BOMB; i++)
        bomb_alive[i] = 0;
    bomb_timer = 60;
    comet_timer = 150;
    count_all();
}

static void reset_entities(int ascent)
{
    int r, c, i = 0, rows;
    rows = ascent ? 4 : 6;
    for (i = 0; i < MAX_E; i++)
        ealive[i] = 0;
    i = 0;
    for (r = 0; r < rows; r++)
        for (c = 0; c < 4; c++) {
            ealive[i] = 1;
            etype[i] = ascent ? ((r & 1) ? 2 : 1) : 0;
            erow[i] = (unsigned char)r;
            ey[i] = ascent ? 56 + r * 18 : 52 + r * 16;
            ex[i] = (ascent ? 14 : 12) + c * 32
                + (r & 1) * (ascent ? 12 : 14);
            if (ex[i] > (ascent ? 116 : 120))
                ex[i] -= ascent ? 104 : 112;
            edir[i] = (r & 1) ? -1 : 1;
            i++;
        }
    count_all();
}

static void start_descent(void)
{
    phase = 0;
    docked = 1;
    aboard = 0;
    launch_timer = 360;
    px = mx;
    py = MOTHER_Y + 11;
    grace_timer = 10;
    fall_counter = 0;
    rise_counter = 0;
    clear_projectiles();
    reset_entities(0);
    hud_dirty = 1;
    draw_scene();
}

static void init_pads(void)
{
    int i;
    for (i = 0; i < 6; i++) {
        pad_x[i] = pad_def_x[i];
        pad_y[i] = pad_def_y[i];
        pad_w[i] = pad_def_w[i];
        pad_val[i] = pad_def_v[i];
        pad_alive[i] = 1;
    }
    count_all();
}

static void load_wave(void)
{
    fuel = 800;
    rescued = 0;
    lost = 0;
    astronauts_left = 6;
    aboard = 0;
    mx = 64;
    mdir = 1;
    init_pads();
    start_descent();
}

static void setup_game(void)
{
    level = 1;
    score = 0;
    lives = 3;
    deaths = 0;
    completed = 0;
    shots_fired = 0;
    saucers_killed = 0;
    dockings = 0;
    clips = 0;
    crashes = 0;
    launches = 0;
    landings = 0;
    extra_life = 0;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_wave();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "LUNAR RESCUE", C_TXT);
    mx = 64;
    px = 64;
    py = 44;
    phase = 0;
    docked = 0;
    fuel = 800;
    init_pads();
    reset_entities(0);
    for (i = 8; i < MAX_E; i++)
        ealive[i] = 0;
    clear_projectiles();
    for (i = 0; i < 8; i++)
        draw_entity_at(i);
    draw_lander_at(px, py);
    draw_pads();
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    center_line(88, buf);
    center_line(112, "H AJUDA");
    center_line(136, "M/FOGO COMECA");
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    center_line(48, "O P MOVE");
    center_line(72, "M SOLTA/FREIA");
    center_line(96, "SUBIDA: M ATIRA");
    center_line(144, "ENTRE PELA BAIA");
#else
    center_line(48, "O P OU 5 8 MOVE");
    center_line(72, "DESCIDA: M FREIA/GASTA FUEL");
    center_line(96, "POUSE 50 100 150");
    center_line(120, "SUBIDA: M ATIRA NOS DISCOS");
    center_line(144, "ACOPLE PELA BAIA - ENTER PAUSA");
#endif
    center_line(168, "M OU FOGO VOLTA");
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
    scopy(buf, "ONDA ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " RESG ");
    num_to_str(num, rescued); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_stage_msg(void)
{
    clear_screen();
    draw_line(1, "ONDA COMPLETA!", C_TXT);
    draw_num_line(3, "BONUS ", last_bonus);
    draw_num_line(4, "ONDA ", pending_level);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void game_over(void)
{
    if (game_state != 2)
        return;
    game_state = 3;
    ay_tone(2, 0, 0);
    mirror_score();
    draw_end();
    sfx_doom();
}

static int check_wave_end(void)
{
    if (game_state != 2 || astronauts_left > 0 || aboard)
        return 0;
    last_bonus = fuel + rescued
        * (level <= 1 ? 50 : level == 2 ? 100
           : level == 3 ? 150 : 300);
    if (rescued >= 6)
        last_bonus += 500;
    completed++;
    add_score(last_bonus);
    pending_level = level + 1;
    game_state = 4;
    state_timer = 55;
    ay_tone(2, 0, 0);
    draw_stage_msg();
    sfx_fanfare();
    return 1;
}

static void die(void)
{
    deaths++;
    if (aboard) {
        lost++;
        aboard = 0;
    }
    lives--;
    hud_dirty = 1;
    sfx_doom();
    if (lives <= 0) {
        game_over();
        return;
    }
    if (check_wave_end())
        return;
    start_descent();
}

static void dock_success(void)
{
    dockings++;
    rescued++;
    aboard = 0;
    hud_dirty = 1;
    sfx_enc();
    if (check_wave_end())
        return;
    start_descent();
}

static void clip_hull(void)
{
    clips++;
    lost++;
    aboard = 0;
    phase = 3;
    fall_timer = 24;
    astro_x = px;
    astro_y = py + 10;
    docked = 1;
    px = mx;
    py = MOTHER_Y + 11;
    clear_projectiles();
    hud_dirty = 1;
    draw_scene();
    sfx_bad();
}

static void land_on_pad(int i)
{
    pad_alive[i] = 0;
    landings++;
    px = pad_x[i] + pad_w[i] / 2;
    py = pad_y[i] - 6;
    astronauts_left--;
    aboard = 1;
    phase = 2;
    board_timer = 30;
    astro_x = astro_home[i];
    astro_y = GROUND_Y;
    count_all();
    add_score(pad_val[i]);
    draw_scene();
    sfx_ok();
}

static void launch(void)
{
    docked = 0;
    launches++;
    px = mx;
    py = MOTHER_Y + 22;
    grace_timer = 12;
    fall_counter = 0;
    draw_scene();
    shot_sfx(160);
}

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    return ax < bx + bw && bx < ax + aw
        && ay < by + bh && by < ay + ah;
}

static int lander_hits_entity(int i)
{
    if (etype[i] == 0)
        return overlap(px - 5, py - 5, 11, 11,
                       ex[i] - 3, ey[i] - 2, 7, 5);
    return overlap(px - 5, py - 5, 11, 11,
                   ex[i] - 6, ey[i] - 3, 13, 7);
}

static void move_mother(void)
{
    int ox = mx;
    if (frame_no & 1)
        return;
    mx += mdir * 2;
    if (mx < 32) {
        mx = 32;
        mdir = 1;
    }
    if (mx > 96) {
        mx = 96;
        mdir = -1;
    }
    if (mx == ox)
        return;
    draw_mother();
    if (mx > ox)
        erase_area(ox - 28, MOTHER_Y - 4, mx - ox, 18);
    else
        erase_area(mx + 28, MOTHER_Y - 4, ox - mx, 18);
    if (docked) {
        px = mx;
        py = MOTHER_Y + 11;
        draw_lander_at(px, py);
    } else if (py < 48)
        draw_lander_at(px, py);
}

static void move_lander(int nx, int ny)
{
    int ox = px, oy = py, i, hit = 0;
    if (nx < 6) nx = 6;
    if (nx > 122) nx = 122;
    if (nx == ox && ny == oy)
        return;
    px = nx;
    py = ny;
    draw_lander_at(px, py);
    if (nx > ox)
        erase_area(ox - 6, oy - 6, nx - ox, 16);
    else if (nx < ox)
        erase_area(nx + 7, oy - 6, ox - nx, 16);
    if (ny > oy)
        erase_area(ox - 6, oy - 6, 13, ny - oy);
    else if (ny < oy)
        erase_area(ox - 6, ny + 10, 13, oy - ny);
    if (oy < 44)
        draw_mother();
    if (oy > 138) {
        rect(ox > 18 ? ox - 18 : 0, GROUND_Y, 36, 9, C_PAD);
        for (i = 0; i < 6; i++)
            if (near_pt(pad_x[i] + pad_w[i] / 2, oy, ox, oy, 26))
                draw_pad_one(i);
        hit = 1;
    }
    if (hit || oy < 44)
        draw_lander_at(px, py);
}

static void step_entities(void)
{
    int i, period, ox, edge;
    period = level >= 3 ? 2 : 3;
    for (i = 0; i < MAX_E; i++) {
        if (!ealive[i])
            continue;
        if ((frame_no + erow[i]) % period != 0)
            continue;
        ox = ex[i];
        ex[i] += edir[i] * 2;
        if (phase == 0) {
            if (ex[i] < 4 || ex[i] > 124) {
                erase_area(ox - 10, ey[i] - 8, 21, 17);
                ex[i] = ex[i] < 4 ? 124 : 4;
                draw_entity_at(i);
                continue;
            }
        } else {
            if (ex[i] < 10) {
                ex[i] = 10;
                edir[i] = 1;
            }
            if (ex[i] > 118) {
                ex[i] = 118;
                edir[i] = -1;
            }
        }
        if (ex[i] == ox)
            continue;
        draw_entity_at(i);
        edge = etype[i] == 0 ? 5 : etype[i] == 1 ? 7 : 9;
        if (ex[i] > ox)
            erase_area(ox - edge, ey[i] - 8, 2, 13);
        else
            erase_area(ox + edge - 1, ey[i] - 8, 2, 13);
        if (near_pt(px, py, ex[i], ey[i], 16))
            draw_lander_at(px, py);
    }
}

static void step_shot(void)
{
    int i;
    if (!shot_active)
        return;
    erase_area(shot_x - 2, shot_y - 4, 5, 9);
    shot_y -= 6;
    if (shot_y < 34) {
        shot_active = 0;
        draw_entities_near(shot_x, 40, 18);
        return;
    }
    for (i = 0; i < MAX_E; i++) {
        if (!ealive[i] || etype[i] == 0)
            continue;
        if (shot_x >= ex[i] - 7 && shot_x <= ex[i] + 7
            && shot_y <= ey[i] + 4 && shot_y + 6 >= ey[i] - 5) {
            ealive[i] = 0;
            shot_active = 0;
            saucers_killed++;
            erase_area(ex[i] - 10, ey[i] - 8, 21, 17);
            add_score(etype[i] == 1 ? 50 : 30);
            count_all();
            shot_sfx(70);
            draw_entities_near(ex[i], ey[i], 18);
            return;
        }
    }
    rect(shot_x - 1, shot_y - 3, 2, 7, C_SHOT);
}

static void step_bombs(void)
{
    int i, slot;
    if (--bomb_timer <= 0) {
        slot = -1;
        for (i = 0; i < MAX_BOMB; i++)
            if (!bomb_alive[i])
                slot = i;
        if (slot >= 0)
            for (i = 0; i < MAX_E; i++) {
                if (ealive[i] && etype[i] && ey[i] < py - 12
                    && ex[i] > px - 24 && ex[i] < px + 24) {
                    bomb_alive[slot] = 1;
                    bomb_x[slot] = (unsigned char)ex[i];
                    bomb_y[slot] = (unsigned char)(ey[i] + 7);
                    count_all();
                    break;
                }
            }
        bomb_timer = 70 - level * 5;
        if (bomb_timer < 40)
            bomb_timer = 40;
        bomb_timer += (int)(rnd() & 15);
    }
    for (i = 0; i < MAX_BOMB; i++) {
        if (!bomb_alive[i])
            continue;
        erase_area(bomb_x[i] - 2, bomb_y[i] - 4, 5, 9);
        bomb_y[i] += 3;
        if (bomb_y[i] > GROUND_Y - 2) {
            bomb_alive[i] = 0;
            count_all();
            draw_entities_near(bomb_x[i], bomb_y[i], 18);
            continue;
        }
        rect(bomb_x[i] - 1, bomb_y[i] - 3, 3, 7, C_BOMB);
        if (near_pt(px, py, bomb_x[i], bomb_y[i], 14))
            draw_lander_at(px, py);
    }
}

static void step_comet(void)
{
    if (level < 2)
        return;
    if (!comet_active) {
        if (--comet_timer <= 0) {
            comet_active = 1;
            if (rnd() & 1) {
                comet_x = 8;
                comet_dx = 3;
            } else {
                comet_x = 120;
                comet_dx = -3;
            }
            comet_y = 42;
            comet_dy = 2;
            draw_shape(comet_x, comet_y, comet_shape);
        }
        return;
    }
    erase_area(comet_x - 5, comet_y - 5, 11, 11);
    comet_x += comet_dx;
    comet_y += comet_dy;
    if (comet_x < 2 || comet_x > 126 || comet_y > GROUND_Y) {
        comet_active = 0;
        comet_timer = 180;
        draw_entities_near(comet_x, comet_y, 18);
        return;
    }
    draw_shape(comet_x, comet_y, comet_shape);
    if (near_pt(px, py, comet_x, comet_y, 14))
        draw_lander_at(px, py);
}

static void check_descent_end(void)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (!pad_alive[i])
            continue;
        if (px >= pad_x[i] && px < pad_x[i] + pad_w[i]
            && py + 6 >= pad_y[i] && py + 6 <= pad_y[i] + 4) {
            land_on_pad(i);
            return;
        }
    }
    if (py + 6 >= GROUND_Y) {
        crashes++;
        die();
    }
}

static void step_game(int input, int fire_edge, int fire_held)
{
    int dx = 0, i, nx, ny;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (input & MOVE_LEFT) dx = -3;
    if (input & MOVE_RIGHT) dx = 3;

    if (phase == 2) {                       /* embarque */
        erase_area(astro_x - 4, astro_y - 14, 9, 16);
        if (astro_x < px - 2)
            astro_x += 2;
        else if (astro_x > px + 2)
            astro_x -= 2;
        else
            astro_x = px;
        draw_shape(astro_x, astro_y, astro_shape);
        draw_entities_near(astro_x, astro_y - 4, 18);
        if (--board_timer <= 0 || astro_x == px) {
            phase = 1;
            grace_timer = 15;
            rise_counter = 0;
            clear_projectiles();
            reset_entities(1);
            draw_scene();
            sfx_enc();
        }
    } else if (phase == 3) {                /* astronauta cai */
        erase_area(astro_x - 4, astro_y - 14, 9, 16);
        astro_y += 3;
        if (astro_y < GROUND_Y)
            draw_shape(astro_x, astro_y, astro_shape);
        draw_entities_near(astro_x, astro_y - 4, 18);
        if (--fall_timer <= 0) {
            if (!check_wave_end())
                start_descent();
        }
    } else if (phase == 0 && docked) {
        move_mother();
        if (fire_edge || --launch_timer <= 0)
            launch();
    } else if (phase == 0) {                /* descida */
        move_mother();
        nx = px + dx;
        ny = py;
        if (fire_held && fuel > 0) {
            int old10 = fuel / 10;
            fuel -= 6;
            if (fuel < 0)
                fuel = 0;
            if (fuel / 20 != old10 / 2)
                fuel_dirty = 1;
            if (++fall_counter >= 2) {
                fall_counter = 0;
                ny = py + 1;
            }
        } else {
            fall_counter = 0;
            ny = py + 2;
        }
        move_lander(nx, ny);
        step_entities();
        if (game_state != 2 || phase != 0)
            return;
        if (grace_timer <= 0) {
            for (i = 0; i < MAX_E; i++) {
                if (ealive[i] && lander_hits_entity(i)) {
                    die();
                    return;
                }
            }
        }
        check_descent_end();
    } else if (phase == 1) {                /* subida */
        if (py >= 60)
            move_mother();
        if (fire_edge && !shot_active) {
            shot_active = 1;
            shot_x = px;
            shot_y = py - 9;
            shots_fired++;
            shot_sfx(90);
        }
        nx = px + dx;
        ny = py;
        if (fire_held) {
            ny = py - 2;
            rise_counter = 0;
        } else if (++rise_counter >= 2) {
            rise_counter = 0;
            ny = py - 1;
        }
        move_lander(nx, ny);
        step_shot();
        step_entities();
        step_bombs();
        step_comet();
        if (game_state != 2 || phase != 1)
            return;
        if (grace_timer <= 0) {
            for (i = 0; i < MAX_E; i++) {
                if (ealive[i] && lander_hits_entity(i)) {
                    die();
                    return;
                }
            }
            for (i = 0; i < MAX_BOMB; i++) {
                if (bomb_alive[i]
                    && overlap(px - 5, py - 5, 11, 11,
                               bomb_x[i] - 1, bomb_y[i] - 3,
                               3, 7)) {
                    die();
                    return;
                }
            }
            if (comet_active
                && overlap(px - 5, py - 5, 11, 11,
                           comet_x - 3, comet_y - 3, 7, 7)) {
                die();
                return;
            }
        }
        if (py <= MOTHER_Y + 22) {
            int d = px - mx;
            if (d < 0)
                d = -d;
            if (d <= 6)
                dock_success();
            else if (d <= 28)
                clip_hull();
            else
                die();
            return;
        }
    }
    if (game_state == 2 && hud_dirty)
        draw_hud();
    else if (game_state == 2 && fuel_dirty) {
        draw_fuel_bar();
        fuel_dirty = 0;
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
    int prev_fire = 0;
    level = 1;
    lives = 3;
    mdir = 1;
    rng_state = 0xACE1U;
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
    input_reset();
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input, fire_held, fire_edge, started = 0;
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
                started = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
                started = 1;
            }
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                level = pending_level;
                game_state = 2;
                load_wave();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0;
                ay_tone(2, 0, 0);
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused)
                    center_line(96, "PAUSA");
                else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_edge, fire_held);
            }
        }
        prev_fire = started ? 1 : fire_held;
        frame_wait();
    }
    return 0;
}
