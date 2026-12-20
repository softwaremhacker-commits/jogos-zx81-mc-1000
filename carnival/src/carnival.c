/*
 * CARNIVAL ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas: ha edicao
 * ZX81 confirmada em catalogo publico (Sinclair Library:
 * "Carnival", ZX81 16K, editora nao registrada), ao lado
 * da edicao Spectrum 48K da Eclipse (1984) e do arcade
 * de 1980. As regras seguem as descricoes publicas do
 * classico: galeria de tiro com tres fileiras de alvos
 * (corujas, coelhos, patos, letras B-O-N-U-S e placas de
 * balas) correndo em sentidos alternados, rifle na base
 * com balas contadas, roda de 8 cachimbos no topo, painel
 * especial de mais/menos, nota musical que liga/desliga
 * a musica, patos que escapam e comem 10 balas e, ao
 * limpar a galeria, a fase bonus do urso.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou
 * som do original foi copiado; desenhos e sons sao
 * originais, feitos para o MC-1000. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 26 do conjunto ZX 81 - MC 1000. Motor no padrao
 * da sequencia 25 (phoenix): modo de jogo do MC-1000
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
#define C_SHIELDC    2
#define C_PLAYER  0
#define C_BIRD   3
#define C_MOTHER    1
#define C_SHOT    1
#define C_BOMB   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_SHIELDC    0
#define C_PLAYER  0
#define C_BIRD   0
#define C_MOTHER    0
#define C_SHOT    0
#define C_BOMB   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_SHIELDC    1
#define C_PLAYER  0
#define C_BIRD   3
#define C_MOTHER    1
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
 * Galeria de tiro: rifle na base (y=164) que se move na
 * horizontal e atira para cima, um tiro por vez, com
 * balas contadas (65 na 1a galeria, 55 nas seguintes;
 * placas "5"/"10" dao balas extras; sobra de balas vale
 * 50 cada ao limpar). Tres fileiras de alvos correndo em
 * sentidos alternados (topo esquerda->direita, meio ao
 * contrario, baixo esquerda->direita; quem sai de uma
 * fileira desce para a seguinte e quem sai da de baixo
 * volta ao topo): corujas e coelhos valem 50/30/10
 * conforme a fileira (+10 por galeria), as letras
 * B-O-N-U-S na ordem dao o bonus (valor fixado ao acertar
 * o B, maior quanto mais alvos ja derrubados; letra fora
 * de ordem cancela), patos que escapam da fileira de
 * baixo voam ate a fileira de balas e comem 10 (pato em
 * voo abatido vale 0). No topo: roda de 8 cachimbos
 * girando (valor cai a cada tiro que nao acerta cachimbo;
 * dois da mesma cor em tiros seguidos valem 4x), painel
 * especial a esquerda (+/- pontos ou balas) e nota
 * musical a direita (atira para ligar/desligar a musica).
 * Limpar alvos e cachimbos abre a fase do urso: 1 a 4
 * ursos atravessam em andares, cada acerto vale 50,
 * inverte o rumo e acelera; municao livre nessa fase.
 * Acabar as balas na galeria encerra o jogo. */
#define MAX_T 28
#define MAX_BEAR 4
#define GUN_Y 164
#define ROW_Y0 52
#define T_OWL 0
#define T_RABBIT 1
#define T_DUCK 2
#define T_LETTER 3
#define T_SIGN 4

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 recado */
int level, score, hi_score;        /* level = galeria */
int px, py;
int bullets, kills, deaths, completed, paused, shots_fired;
int targets_alive, targets_initial, ducks_eaten, ducks_spawned;
int bonus_next, bonus_value, bonus_dead, bonus_awarded;
int pipes_mask, pipe_value, pipe_phase, pipe_timer;
int last_pipe_color, pipe_hits;
int panel_active, panel_kind, panel_sign, panel_value;
int panel_timer, music_on, phase, msg_kind, pending_phase;
int bears_alive, bear_hits;
int bullet_active, bullet_x, bullet_y;
int grace_timer, games, state_timer, frame_no;
unsigned char tx[MAX_T], ty[MAX_T], talive[MAX_T];
unsigned char ttype[MAX_T], trow[MAX_T], tmode[MAX_T];
unsigned char tval[MAX_T];
signed char tdir[MAX_T];
unsigned char pipe_x[8], pipe_y[8];
unsigned char bear_x[MAX_BEAR], bear_y[MAX_BEAR];
unsigned char bear_alive[MAX_BEAR];
signed char bear_dir[MAX_BEAR], bear_speed[MAX_BEAR];
static int hud_dirty, sound_timer, duck_timer, music_timer;
static int music_step;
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
    if (score < 0)
        score = 0;
    mirror_score();
    hud_dirty = 1;
}

static void draw_small_centered(int y, const char *s)
{
    int x = (128 - slen(s) * 4) / 2;
#ifdef SG6
    x = (64 - slen(s) * 4) / 2;
#endif
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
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

static int count_targets(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_T; i++)
        if (talive[i])
            n++;
    targets_alive = n;
    return n;
}

static int count_bears(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_BEAR; i++)
        if (bear_alive[i])
            n++;
    bears_alive = n;
    return n;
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

static void draw_hud(void)
{
    count_targets();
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
    hud_item(36, "G", level);
    hud_item(48, "B", bullets);
#else
    rect(0, 0, 128, 12, C_BG);
    hud_item(2, "PTS ", score);
    hud_item(62, "GAL ", level);
    hud_item(98, "BAL ", bullets);
#endif
    hud_dirty = 0;
}

/* fileira de balas na base: um ponto por bala (ate 64) */
static void draw_bullet_row(void)
{
    int i, n = bullets;
    if (n > 64) n = 64;
    if (n < 0) n = 0;
    rect(0, 178, 128, 6, C_BG);
    for (i = 0; i < n; i++)
        rect(2 + i * 2, 180, 1, 3, C_TXT);
}


/* desenhos por tabela (dx,dy,w,h,cor; w=0 encerra) p/ caber
 * nos 16 KB: cada retangulo vira 5 bytes de tabela */
static void draw_shape(int x, int y, const signed char *t,
                       int flip, int over)
{
    int dx;
    while (t[2]) {
        dx = flip ? -t[0] - t[2] : t[0];
        rect(x + dx, y + t[1], t[2], t[3],
             (unsigned char)(over >= 0 ? over : t[4]));
        t += 5;
    }
}
static const signed char gun_shape[] = {
    -1,-12,3,12,C_PLAYER, -2,-14,5,3,C_TXT,
    -7,0,15,4,C_PLAYER, -4,4,9,3,C_BIRD, 0,0,0,0,0
};
static const signed char owl_shape[] = {
    -4,-5,9,11,C_BIRD, -3,-3,2,2,C_TXT, 2,-3,2,2,C_TXT,
    -1,0,3,2,C_MOTHER, -4,6,2,2,C_MOTHER, 3,6,2,2,C_MOTHER,
    0,0,0,0,0
};
static const signed char rabbit_shape[] = {
    -3,-7,2,6,C_PLAYER, 2,-7,2,6,C_PLAYER,
    -4,-1,9,7,C_PLAYER, -2,1,2,2,C_TXT, 2,1,2,2,C_TXT,
    0,0,0,0,0
};
static const signed char duck_shape[] = {
    -5,-2,11,6,C_MOTHER, 2,-6,5,5,C_MOTHER, 6,-4,3,2,C_BIRD,
    -7,-5,3,4,C_MOTHER, -2,0,5,2,C_BIRD, 0,0,0,0,0
};
static const signed char bear_shape[] = {
    -9,-3,19,8,C_TXT, 5,-8,7,7,C_TXT, 5,-10,3,3,C_TXT,
    12,-5,3,3,C_BIRD, -7,5,4,5,C_TXT, 4,5,4,5,C_TXT,
    -2,-1,5,3,C_BIRD, 0,0,0,0,0
};
static const signed char box_shape[] = {
    -5,-6,11,12,0, -4,-5,9,10,C_BG, 0,0,0,0,0
};

static void draw_gun_at(int x, int y)
{
    draw_shape(x, y, gun_shape, 0, -1);
}

static void draw_target_at(int i)
{
    int x = tx[i], y = ty[i];
    char s[3];
    if (ttype[i] == T_OWL)
        draw_shape(x, y, owl_shape, 0, -1);
    else if (ttype[i] == T_RABBIT)
        draw_shape(x, y, rabbit_shape, 0, -1);
    else if (ttype[i] == T_DUCK)
        draw_shape(x, y, duck_shape, tdir[i] < 0, -1);
    else if (ttype[i] == T_LETTER) {
        draw_shape(x, y, box_shape, 0, -1);
        s[0] = (char)tval[i]; s[1] = 0;
#ifndef SG6
        draw_text_xy(x - 2, y - 3, s, C_MOTHER, 1);
#else
        mini_text((x >> 1) - 1, (y >> 2) - 1, s, C_MOTHER);
#endif
    } else {                                /* placa de balas */
        draw_shape(x, y, box_shape, 0, -1);
        num_to_str(s, tval[i]);
#ifndef SG6
        draw_text_xy(x - (tval[i] > 9 ? 4 : 2), y - 3, s,
                     C_PLAYER, 1);
#else
        mini_text((x >> 1) - (tval[i] > 9 ? 3 : 1),
                  (y >> 2) - 1, s, C_PLAYER);
#endif
    }
}

static const signed char pipe_off[16][2] = {
    {0,-13},{5,-12},{9,-9},{12,-5},{13,0},{12,5},{9,9},{5,12},
    {0,13},{-5,12},{-9,9},{-12,5},{-13,0},{-12,-5},{-9,-9},
    {-5,-12}
};
static const unsigned char pipe_col[4] = {
    C_BIRD, C_MOTHER, C_PLAYER, C_SHIELDC
};

static void pipe_positions(void)
{
    int i, k;
    for (i = 0; i < 8; i++) {
        k = (pipe_phase + i * 2) & 15;
        pipe_x[i] = (unsigned char)(64 + pipe_off[k][0]);
        pipe_y[i] = (unsigned char)(27 + pipe_off[k][1]);
    }
}

static const signed char pipe_shape[] = {
    -3,-2,7,5,0, -1,-4,3,2,0, 0,0,0,0,0
};
static void draw_wheel(void)
{
    int i;
    char buf[12], num[10];
    rect(46, 12, 37, 32, C_BG);
    rect(62, 25, 5, 5, C_TXT);              /* eixo */
    pipe_positions();
    for (i = 0; i < 8; i++) {
        if (!(pipes_mask & (1 << i)))
            continue;
        draw_shape(pipe_x[i], pipe_y[i], pipe_shape, 0,
                   pipe_col[i >> 1]);
        if ((i >> 1) == 3)
            rect(pipe_x[i] - 1, pipe_y[i] - 1, 3, 2, C_TXT);
    }
    scopy(buf, "C ");
    num_to_str(num, pipe_value); scat(buf, num);
#ifndef SG6
    draw_text_xy(52, 45, buf, C_TXT, 1);
#else
    mini_text(26, 11, buf, C_TXT);
#endif
}

static void draw_bonus_panel(void)
{
    int i;
    char s[2];
    rect(86, 12, 42, 12, C_BG);
    for (i = 0; i < 5; i++) {
        s[0] = "BONUS"[i]; s[1] = 0;
#ifndef SG6
        draw_text_xy(88 + i * 8, 14, s,
                     (!bonus_dead && i < bonus_next)
                         ? C_MOTHER : C_TXT, 1);
#else
        mini_text(44 + i * 4, 3, s,
                  (!bonus_dead && i < bonus_next)
                      ? C_MOTHER : C_TXT);
#endif
    }
}

static void draw_panel(void)
{
    char buf[16], num[10];
    rect(1, 12, 30, 24, C_BG);
    if (!panel_active)
        return;
    rect(2, 13, 28, 22, panel_sign > 0 ? C_PLAYER : C_BIRD);
    rect(4, 15, 24, 18, C_BG);
    scopy(buf, panel_sign > 0 ? "+" : "-");
    num_to_str(num, panel_value); scat(buf, num);
    scat(buf, panel_kind ? "B" : "P");
#ifndef SG6
    draw_text_xy(6, 21, buf, C_TXT, 1);
#else
    mini_text(3, 5, buf, C_TXT);
#endif
}

static const signed char note_shape[] = {
    12,-14,2,10,0, 12,-14,6,3,0, 7,-5,7,5,0, 0,0,0,0,0
};
static void draw_note(void)
{
    rect(104, 26, 24, 18, C_BG);
    draw_shape(104, 42, note_shape, 0,
               music_on ? C_MOTHER : C_TXT);
    if (!music_on)
        rect(106, 27, 20, 2, C_BIRD);
}

static void draw_bear_at(int i)
{
    draw_shape(bear_x[i], bear_y[i], bear_shape,
               bear_dir[i] < 0, -1);
}

static void erase_area(int x, int y, int w, int h)
{
    static const unsigned char guide[4] = {61, 85, 109, 174};
    int i;
    rect(x, y, w, h, C_BG);
    for (i = 0; i < 4; i++)
        if (y < guide[i] + 2 && y + h > guide[i])
            rect(x, guide[i], w, i == 3 ? 2 : 1, C_TXT);
}

static int near_pt(int x, int y, int cx, int cy, int r)
{
    return x - cx > -r && x - cx < r
        && y - cy > -r && y - cy < r;
}

static void draw_entities_near(int cx, int cy)
{
    int i;
    if (phase == 1) {
        for (i = 0; i < MAX_BEAR; i++)
            if (bear_alive[i]
                && near_pt(bear_x[i], bear_y[i], cx, cy, 20))
                draw_bear_at(i);
    } else {
        for (i = 0; i < MAX_T; i++)
            if (talive[i]
                && near_pt(tx[i], ty[i], cx, cy, 13))
                draw_target_at(i);
        if (cy < 50) {
            if (cx > 38 && cx < 90)
                draw_wheel();
            if (cx < 38)
                draw_panel();
            if (cx > 80) {
                draw_bonus_panel();
                draw_note();
            }
        }
    }
    if (bullet_active
        && near_pt(bullet_x, bullet_y, cx, cy, 12))
        rect(bullet_x - 1, bullet_y - 4, 2, 7, C_SHOT);
    if (near_pt(px, py, cx, cy, 16))
        draw_gun_at(px, py);
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    rect(0, 61, 128, 1, C_TXT);
    rect(0, 85, 128, 1, C_TXT);
    rect(0, 109, 128, 1, C_TXT);
    rect(0, 174, 128, 2, C_TXT);
    draw_hud();
    if (phase == 0) {
        draw_wheel();
        draw_panel();
        draw_bonus_panel();
        draw_note();
    }
    if (phase == 1) {
        for (i = 0; i < MAX_BEAR; i++)
            if (bear_alive[i])
                draw_bear_at(i);
    } else {
        for (i = 0; i < MAX_T; i++)
            if (talive[i])
                draw_target_at(i);
    }
    if (bullet_active)
        rect(bullet_x - 1, bullet_y - 4, 2, 7, C_SHOT);
    draw_gun_at(px, py);
    draw_bullet_row();
}

/* composicao da galeria: 8 alvos por fileira. Letras
 * espalhadas, placas so nas fileiras de cima/meio. */
static const unsigned char gallery_type[24] = {
    T_OWL, T_RABBIT, T_LETTER, T_OWL, T_SIGN, T_RABBIT,
    T_LETTER, T_DUCK,
    T_RABBIT, T_LETTER, T_OWL, T_DUCK, T_RABBIT, T_SIGN,
    T_OWL, T_LETTER,
    T_DUCK, T_OWL, T_RABBIT, T_LETTER, T_OWL, T_RABBIT,
    T_DUCK, T_OWL
};
static const unsigned char gallery_val[24] = {
    0,0,'B',0,5,0,'O',0,
    0,'N',0,0,0,10,0,'U',
    0,0,0,'S',0,0,0,0
};

static void load_gallery(void)
{
    int i, row, col;
    phase = 0;
    for (i = 0; i < MAX_T; i++) {
        talive[i] = 0;
        tmode[i] = 0;
        tval[i] = 0;
    }
    for (i = 0; i < 24; i++) {
        row = i >> 3;
        col = i & 7;
        talive[i] = 1;
        ttype[i] = gallery_type[i];
        tval[i] = gallery_val[i];
        trow[i] = (unsigned char)row;
        ty[i] = (unsigned char)(ROW_Y0 + row * 24);
        tdir[i] = row == 1 ? -1 : 1;
        tx[i] = (unsigned char)(tdir[i] > 0
            ? 10 + col * 16 : 118 - col * 16);
    }
    targets_initial = 24;
    ducks_spawned = 0;
    duck_timer = 700;
    bonus_next = 0;
    bonus_value = 0;
    bonus_dead = 0;
    pipes_mask = 0xFF;
    pipe_value = 90;
    pipe_phase = 0;
    pipe_timer = 4;
    last_pipe_color = -1;
    pipe_hits = 0;
    panel_active = 0;
    panel_timer = 350;
    bullets = level == 1 ? 65 : 55;
    px = 64;
    py = GUN_Y;
    bullet_active = 0;
    for (i = 0; i < MAX_BEAR; i++)
        bear_alive[i] = 0;
    bears_alive = 0;
    grace_timer = 30;
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
    count_targets();
    draw_scene();
}

static void load_bears(void)
{
    int i, n = level;
    phase = 1;
    if (n > MAX_BEAR) n = MAX_BEAR;
    for (i = 0; i < MAX_BEAR; i++) {
        bear_alive[i] = i < n ? 1 : 0;
        bear_y[i] = (unsigned char)(56 + i * 26);
        bear_dir[i] = i & 1 ? -1 : 1;
        bear_x[i] = bear_dir[i] > 0 ? 12 : 116;
        bear_speed[i] = 1;
    }
    bear_hits = 0;
    px = 64;
    py = GUN_Y;
    bullet_active = 0;
    grace_timer = 20;
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
    count_bears();
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    score = 0;
    kills = 0;
    deaths = 0;
    completed = 0;
    shots_fired = 0;
    ducks_eaten = 0;
    bonus_awarded = 0;
    bear_hits = 0;
    music_on = 1;
    music_step = 0;
    music_timer = 0;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_gallery();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "CARNIVAL", C_TXT);
    draw_line(1, "GALERIA ZX81", C_TXT);
    phase = 0;
    pipes_mask = 0xFF;
    pipe_value = 90;
    pipe_phase = 2;
    for (i = 0; i < 6; i++) {
        talive[i] = 1;
        ttype[i] = i % 3;
        tdir[i] = 1;
        tx[i] = (unsigned char)(16 + i * 20);
        ty[i] = 80;
        draw_target_at(i);
        talive[i] = 0;
    }
    rect(0, 92, 128, 1, C_TXT);
    px = 64; py = 116;
    draw_gun_at(px, py);
    bullets = 40;
    draw_bullet_row();
#ifdef SG6
    draw_small_centered(33, "H AJUDA");
    draw_small_centered(38, "M/FOGO COMECA");
#else
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(140, buf);
    draw_small_centered(152, "H AJUDA");
    draw_small_centered(164, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P MOVE");
    draw_small_centered(18, "M ATIRA");
    draw_small_centered(24, "PATO COME BALAS");
    draw_small_centered(30, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "O P OU 5 8 MOVE O RIFLE");
    draw_small_centered(56, "M/FOGO ATIRA - BALAS CONTADAS");
    draw_small_centered(72, "FILEIRAS VALEM 50 30 10");
    draw_small_centered(88, "LETRAS BONUS NA ORDEM");
    draw_small_centered(104, "PATO QUE ESCAPA COME 10 BALAS");
    draw_small_centered(120, "CACHIMBOS: PAR DA MESMA COR VALE 4X");
    draw_small_centered(136, "PAINEL + OU - E NOTA DA MUSICA");
    draw_small_centered(152, "LIMPE TUDO: FASE DO URSO");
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
    draw_line(1, "SEM BALAS", C_TXT);
    draw_num_line(3, "PONTOS ", score);
    scopy(buf, "GALERIA ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " ALVOS ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(4, buf, C_TXT);
    draw_num_line(5, "RECORD ", hi_score);
    draw_line(7, "M OU FOGO VOLTA", C_TXT);
}

static void draw_stage_msg(void)
{
    clear_screen();
    if (msg_kind == 0) {
        draw_line(1, "GALERIA LIMPA!", C_TXT);
        draw_line(3, "FASE DO URSO", C_TXT);
    } else {
        draw_line(1, "URSO FOI EMBORA", C_TXT);
        draw_line(3, "NOVA GALERIA", C_TXT);
    }
    draw_num_line(5, "GALERIA ", level);
    draw_num_line(6, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

/* valsa original curta, periodos do AY */
static const unsigned char waltz[12] = {
    96, 128, 128, 85, 128, 128, 96, 128, 128, 72, 96, 0
};

static void step_music(void)
{
    if (!music_on || game_state != 2) {
        ay_tone(2, 0, 0);
        return;
    }
    if (--music_timer <= 0) {
        music_timer = 11;
        if (waltz[music_step])
            ay_tone(2, waltz[music_step] * 2, 5);
        else
            ay_tone(2, 0, 0);
        music_step++;
        if (music_step >= 12)
            music_step = 0;
    }
}

static void gallery_cleared(void)
{
    int leftover = bullets;
    completed++;
    if (leftover > 0)
        add_score(leftover * 50);
    msg_kind = 0;
    pending_phase = 1;
    game_state = 4;
    state_timer = 55;
    draw_stage_msg();
    sfx_fanfare();
}

static void bears_done(void)
{
    level++;
    msg_kind = 1;
    pending_phase = 0;
    game_state = 4;
    state_timer = 55;
    draw_stage_msg();
    sfx_fanfare();
}

static void game_over(void)
{
    if (game_state != 2)
        return;
    deaths++;
    game_state = 3;
    ay_tone(2, 0, 0);
    mirror_score();
    draw_end();
    sfx_doom();
}

static void check_gallery_clear(void)
{
    if (phase == 0 && game_state == 2
        && count_targets() == 0 && pipes_mask == 0)
        gallery_cleared();
}

static void hit_target(int i)
{
    int row_pts;
    talive[i] = 0;
    kills++;
    erase_area(tx[i] - 7, ty[i] - 8, 15, 17);
    draw_entities_near(tx[i], ty[i]);
    if (tmode[i] == 1) {                    /* pato em voo: 0 */
        shot_sfx(300);
        return;
    }
    row_pts = (trow[i] == 0 ? 50 : trow[i] == 1 ? 30 : 10)
        + (level - 1) * 10;
    if (ttype[i] == T_SIGN) {
        bullets += tval[i];
        hud_dirty = 1;
        draw_bullet_row();
        sfx_ok();
    } else if (ttype[i] == T_LETTER) {
        add_score(row_pts);
        if (!bonus_dead
            && tval[i] == (unsigned char)"BONUS"[bonus_next]) {
            if (bonus_next == 0)
                bonus_value = 200 + kills * 20;
            bonus_next++;
            if (bonus_next >= 5) {
                add_score(bonus_value);
                bonus_awarded++;
                sfx_fanfare();
            } else
                sfx_enc();
        } else if (!bonus_dead) {
            bonus_dead = 1;
            sfx_bad();
        }
        draw_bonus_panel();
    } else {
        add_score(row_pts);
        sfx_enc();
    }
    count_targets();
}

static void step_bullet(void)
{
    int i, k, dx, hit_pipe;
    if (!bullet_active)
        return;
    for (k = 0; k < 2 && bullet_active; k++) {
        erase_area(bullet_x - 3, bullet_y - 7, 7, 15);
        bullet_y -= 3;
        if (bullet_y < 13) {
            bullet_active = 0;
            if (phase == 0) {
                if (pipe_value > 10)
                    pipe_value--;
                last_pipe_color = -1;
                draw_wheel();
            }
            break;
        }
        hit_pipe = 0;
        if (phase == 1) {
            for (i = 0; i < MAX_BEAR; i++) {
                if (!bear_alive[i])
                    continue;
                dx = bullet_x - bear_x[i];
                if (dx > -12 && dx < 12
                    && bullet_y - bear_y[i] > -12
                    && bullet_y - bear_y[i] < 9) {
                    bullet_active = 0;
                    bear_hits++;
                    bear_dir[i] = bear_dir[i] > 0 ? -1 : 1;
                    if (bear_speed[i] < 3)
                        bear_speed[i]++;
                    erase_area(bear_x[i] - 15,
                               bear_y[i] - 12, 31, 24);
                    draw_bear_at(i);
                    add_score(50);
                    sfx_enc();
                    break;
                }
            }
        } else {
            for (i = 0; i < MAX_T; i++) {
                if (!talive[i])
                    continue;
                dx = bullet_x - tx[i];
                if (dx > -7 && dx < 7
                    && bullet_y - ty[i] > -8
                    && bullet_y - ty[i] < 8) {
                    bullet_active = 0;
                    hit_target(i);
                    break;
                }
            }
            if (bullet_active && bullet_y < 46) {
                pipe_positions();
                for (i = 0; i < 8; i++) {
                    if (!(pipes_mask & (1 << i)))
                        continue;
                    dx = bullet_x - pipe_x[i];
                    if (dx > -6 && dx < 6
                        && bullet_y - pipe_y[i] > -7
                        && bullet_y - pipe_y[i] < 7) {
                        bullet_active = 0;
                        hit_pipe = 1;
                        pipes_mask &= ~(1 << i);
                        pipe_hits++;
                        if (last_pipe_color == (i >> 1))
                            add_score(pipe_value * 4);
                        else
                            add_score(pipe_value);
                        last_pipe_color = i >> 1;
                        draw_wheel();
                        sfx_ok();
                        break;
                    }
                }
            }
            if (bullet_active && panel_active
                && bullet_x >= 2 && bullet_x < 30
                && bullet_y >= 13 && bullet_y < 35) {
                bullet_active = 0;
                panel_active = 0;
                panel_timer = 500;
                if (panel_kind == 0)
                    add_score(panel_sign * panel_value);
                else {
                    bullets += panel_sign * panel_value;
                    if (bullets < 0)
                        bullets = 0;
                    hud_dirty = 1;
                    draw_bullet_row();
                }
                draw_panel();
                if (panel_sign > 0)
                    sfx_ok();
                else
                    sfx_bad();
            }
            if (bullet_active && bullet_x >= 104
                && bullet_x < 128 && bullet_y >= 26
                && bullet_y < 44) {
                bullet_active = 0;
                music_on = music_on ? 0 : 1;
                if (!music_on)
                    ay_tone(2, 0, 0);
                draw_note();
                shot_sfx(200);
            }
        }
        if (!bullet_active && phase == 0 && !hit_pipe) {
            /* tiro que nao acerta cachimbo derruba o valor
             * e quebra a sequencia da mesma cor */
            if (pipe_value > 10)
                pipe_value--;
            last_pipe_color = -1;
            draw_wheel();
        }
        if (bullet_active)
            draw_entities_near(bullet_x, bullet_y);
    }
    if (bullet_active)
        rect(bullet_x - 1, bullet_y - 4, 2, 7, C_SHOT);
    check_gallery_clear();
}

static void spawn_duck(void)
{
    int i;
    for (i = 0; i < MAX_T; i++) {
        if (!talive[i]) {
            talive[i] = 1;
            ttype[i] = T_DUCK;
            tmode[i] = 0;
            trow[i] = 0;
            tdir[i] = 1;
            tx[i] = 6;
            ty[i] = ROW_Y0;
            ducks_spawned++;
            count_targets();
            return;
        }
    }
}

static void step_targets(void)
{
    int i, ox, oy, period;
    period = level >= 3 ? 2 : 3;
    for (i = 0; i < MAX_T; i++) {
        if (!talive[i])
            continue;
        ox = tx[i];
        oy = ty[i];
        if (tmode[i] == 1) {                /* pato em voo */
            if ((frame_no & 1) == 0) {
                ty[i] += 2;
                if (px > tx[i] && tx[i] < 120)
                    tx[i]++;
                else if (px < tx[i] && tx[i] > 8)
                    tx[i]--;
            }
            if (ty[i] >= 170) {
                talive[i] = 0;
                ducks_eaten++;
                bullets -= 10;
                if (bullets < 0)
                    bullets = 0;
                hud_dirty = 1;
                erase_area(ox - 7, oy - 8, 15, 17);
                draw_entities_near(ox, oy);
                draw_bullet_row();
                sfx_bad();
                count_targets();
                continue;
            }
        } else if (((frame_no + i) % period) == 0) {
            tx[i] = (unsigned char)(tx[i] + tdir[i]);
            if (tdir[i] > 0 && tx[i] > 121) {
                if (trow[i] < 2) {
                    trow[i]++;
                    tdir[i] = -1;
                    tx[i] = 121;
                    ty[i] = (unsigned char)
                        (ROW_Y0 + trow[i] * 24);
                } else if (ttype[i] == T_DUCK) {
                    tmode[i] = 1;           /* escapa voando */
                    tx[i] = 112;
                } else {
                    trow[i] = 0;
                    tx[i] = 7;
                    ty[i] = ROW_Y0;
                }
            } else if (tdir[i] < 0 && tx[i] < 7) {
                if (trow[i] < 2) {
                    trow[i]++;
                    tdir[i] = 1;
                    tx[i] = 7;
                    ty[i] = (unsigned char)
                        (ROW_Y0 + trow[i] * 24);
                } else if (ttype[i] == T_DUCK) {
                    tmode[i] = 1;
                    tx[i] = 16;
                } else {
                    trow[i] = 0;
                    tx[i] = 121;
                    ty[i] = ROW_Y0;
                }
            }
            /* pato da fileira de baixo pode escapar antes */
            if (ttype[i] == T_DUCK && trow[i] == 2
                && grace_timer == 0 && rnd() < 1)
                tmode[i] = 1;
        }
        if (ox != tx[i] || oy != ty[i]) {
            erase_area(ox - 7, oy - 8, 15, 17);
            if (talive[i])
                draw_target_at(i);
            draw_entities_near(tx[i], ty[i]);
        }
    }
    /* patos novos entram com o tempo, mais rapido se
     * o jogador demora (teto por galeria) */
    if (grace_timer == 0 && targets_alive > 3
        && ducks_spawned < 4 + level * 2) {
        if (--duck_timer <= 0) {
            spawn_duck();
            duck_timer = 650 - level * 60;
            if (duck_timer < 220)
                duck_timer = 220;
        }
    }
    /* roda de cachimbos gira */
    if (--pipe_timer <= 0) {
        pipe_timer = 5;
        pipe_phase = (pipe_phase + 1) & 15;
        if (pipes_mask)
            draw_wheel();
    }
    /* painel especial aparece e some; valor positivo cai */
    if (panel_active) {
        if (panel_sign > 0 && (frame_no % 6) == 0
            && panel_value > 0) {
            panel_value -= panel_kind ? 1 : 10;
            if (panel_value < 0)
                panel_value = 0;
            draw_panel();
        }
        if (--panel_timer <= 0) {
            panel_active = 0;
            panel_timer = 450;
            draw_panel();
        }
    } else if (grace_timer == 0 && --panel_timer <= 0) {
        panel_active = 1;
        panel_kind = rnd() & 1;
        panel_sign = (rnd() & 1) ? 1 : -1;
        panel_value = panel_kind ? 5 + (rnd() % 3) * 5
                                 : 100 + (rnd() % 5) * 50;
        panel_timer = 260;
        draw_panel();
    }
}

static void step_bears(void)
{
    int i, ox;
    for (i = 0; i < MAX_BEAR; i++) {
        if (!bear_alive[i])
            continue;
        ox = bear_x[i];
        if ((frame_no & 1) == 0)
            bear_x[i] = (unsigned char)
                (bear_x[i] + bear_dir[i] * bear_speed[i]);
        if (bear_x[i] > 122 || bear_x[i] < 6) {
            bear_alive[i] = 0;
            erase_area(ox - 15, bear_y[i] - 12, 31, 24);
            draw_entities_near(ox, bear_y[i]);
            count_bears();
            continue;
        }
        if (ox != bear_x[i]) {
            erase_area(ox - 15, bear_y[i] - 12, 31, 24);
            draw_bear_at(i);
            draw_entities_near(bear_x[i], bear_y[i]);
        }
    }
    if (count_bears() == 0 && game_state == 2)
        bears_done();
}

static void step_game(int input, int fire_edge)
{
    int dx = 0, ox;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    step_music();
    if (input & MOVE_LEFT) dx = -2;
    if (input & MOVE_RIGHT) dx = 2;
    if (dx != 0) {
        ox = px;
        px += dx;
        if (px < 10) px = 10;
        if (px > 118) px = 118;
        if (px != ox) {
            erase_area(ox - 10, py - 16, 21, 26);
            draw_gun_at(px, py);
            draw_entities_near(px, py);
        }
    }
    if (fire_edge && !bullet_active) {
        if (phase == 1 || bullets > 0) {
            bullet_active = 1;
            bullet_x = px;
            bullet_y = py - 16;
            shots_fired++;
            if (phase == 0) {
                bullets--;
                hud_dirty = 1;
                draw_bullet_row();
            }
            shot_sfx(90);
        }
    }
    step_bullet();
    if (game_state != 2)
        return;
    if (phase == 0) {
        step_targets();
        check_gallery_clear();
        if (game_state == 2 && bullets <= 0
            && !bullet_active)
            game_over();
    } else {
        step_bears();
    }
    if (game_state != 2)
        return;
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
    int prev_fire = 0;
    level = 1;
    px = 64; py = GUN_Y;
    pipes_mask = 0xFF; pipe_value = 90; pipe_timer = 4;
    last_pipe_color = -1; panel_sign = 1; panel_timer = 350;
    music_on = 1; duck_timer = 700;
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
                if (pending_phase == 1)
                    load_bears();
                else
                    load_gallery();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0;
                ay_tone(2, 0, 0);
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(128, "PAUSA");
#else
                    mini_text(24, 32, "PAUSA", C_TXT);
#endif
                } else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_edge);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
