/*
 * JOUST ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas: ha edicao
 * ZX81 16K confirmada em catalogo publico (Joust, 1984,
 * Steven Reid, ZX81 16K) e o proprio autor descreve a
 * versao ZX81 em BASIC, com plataformas, alguns avestruzes
 * inimigos e ovo caindo ao derrotar um deles. As regras
 * seguem as descricoes publicas do classico: bater asas
 * para voar, a lanca mais alta vence o duelo, o derrotado
 * vira ovo que choca se nao for recolhido, plataformas
 * sobre lava mortal e o pterodactilo tardio. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do original
 * foi copiado; arena, desenhos e sons sao originais,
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
#define C_PLAT    2
#define C_PLAYER  0
#define C_ENEMY   3
#define C_PTERO    1
#define C_EGG    1
#define C_LAVA   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_PLAT    0
#define C_PLAYER  0
#define C_ENEMY   0
#define C_PTERO    0
#define C_EGG    0
#define C_LAVA   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_PLAT    1
#define C_PLAYER  0
#define C_ENEMY   3
#define C_PTERO    1
#define C_EGG    1
#define C_LAVA   3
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
 * Arena de plataformas sobre lava (y>=182 mata). O jogador
 * bate asas (fogo/cima) para ganhar altura, esquerda/direita
 * aceleram com inercia, as bordas laterais dao a volta.
 * Duelo: quem esta mais alto (lanca mais alta) vence; empate
 * rebate os dois. Inimigo derrotado vira ovo: recolher vale
 * 250, ignorar choca um cavaleiro novo (mais rapido). Bounder
 * vale 500, Hunter (da onda 3) 750. Onda limpa quando nao
 * restam inimigos, ovos nem fila de entrada. Pterodactilo
 * tardio: so morre para lanca alinhada e nao mais baixa
 * (1000); nos outros contatos mata. 3 vidas, vida extra a
 * cada 10000. Renasce na plataforma central com invulnera-
 * bilidade breve. Sem a mao do troll da lava (declarado). */
#define MAX_E 4
#define LAVA_Y 182
#define NPLAT 6

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 onda */
int level, lives, score, hi_score;
int px, py, vx, vy, facing, grounded;
int kills, deaths, completed, paused, flaps;
int eggs_collected, enemies_alive, enemies_initial;
int spawn_queue, invuln_timer, ptero_active;
int ptero_x, ptero_y, ptero_vx, ptero_timer;
int next_bonus_life, games, state_timer, frame_no;
unsigned char ex[MAX_E], ey[MAX_E], ealive[MAX_E], etype[MAX_E];
signed char evx[MAX_E], evy[MAX_E], efacing[MAX_E];
unsigned char ecool[MAX_E];
unsigned char egg_active[MAX_E], egg_x[MAX_E], egg_y[MAX_E];
signed char egg_vy[MAX_E];
unsigned char egg_timer[MAX_E], egg_grounded[MAX_E];
static int hud_dirty, sound_timer, flap_cool, joust_cool;
static unsigned int rng_state;

static const unsigned char plat_x[NPLAT] = {0, 92, 44, 8, 84, 44};
static const unsigned char plat_y[NPLAT] = {60, 60, 92, 132, 132, 164};
static const unsigned char plat_w[NPLAT] = {36, 36, 40, 36, 36, 40};
static const unsigned char spawn_x[MAX_E] = {18, 110, 26, 102};
static const unsigned char spawn_y[MAX_E] = {52, 52, 124, 124};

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
        next_bonus_life += 10000;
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

static int count_enemies(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_E; i++)
        if (ealive[i])
            n++;
    enemies_alive = n;
    return n;
}

static int count_eggs(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_E; i++)
        if (egg_active[i])
            n++;
    return n;
}

static void draw_hud(void)
{
    char buf[40], num[10];
    count_enemies();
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
    scopy(buf, "E");
    num_to_str(num, enemies_alive + spawn_queue); scat(buf, num);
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
    scopy(buf, "IN");
    num_to_str(num, enemies_alive + spawn_queue); scat(buf, num);
    draw_text_xy(84, 2, buf, C_TXT, 1);
    scopy(buf, "VD");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(108, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_platform(int i)
{
#ifdef SG6
    rect_el(plat_x[i] >> 1, plat_y[i] >> 2,
            plat_w[i] >> 1, 1, C_PLAT);
#else
    rect(plat_x[i], plat_y[i], plat_w[i], 4, C_PLAT);
    rect(plat_x[i] + 2, plat_y[i] + 1, plat_w[i] - 4, 1, C_BG);
#endif
}

static void draw_lava(void)
{
    int x;
    rect(0, LAVA_Y, 128, 192 - LAVA_Y, C_LAVA);
    for (x = 4; x < 128; x += 12)
        rect(x, LAVA_Y + 2, 5, 2, C_TXT);
}

static void draw_bird(int x, int y, int dir, unsigned char body,
                      int wing_up)
{
#ifdef SG6
    int ex = x >> 1, ey = y >> 2;
    rect_el(ex - 2, ey, 5, 2, body);
    rect_el(dir > 0 ? ex + 3 : ex - 4, ey - 1, 2, 1, body);
    rect_el(dir > 0 ? ex + 5 : ex - 7, ey - 1, 3, 1, C_TXT);
    rect_el(ex - 1, wing_up ? ey - 1 : ey + 1, 3, 1, C_BG);
    sg_plot_el(ex, ey - 1, C_TXT);
    sg_plot_el(ex - 1, ey + 2, C_TXT);
    sg_plot_el(ex + 1, ey + 2, C_TXT);
    return;
#endif
    /* corpo, cauda, pescoco, cabeca, lanca, asa, pernas, cavaleiro */
    rect(x - 5, y - 1, 10, 5, body);
    rect(x - dir * 7 - 1, y - 3, 3, 3, body);
    rect(x + dir * 4 - 1, y - 6, 3, 6, body);
    rect(x + dir * 5 - 1, y - 8, 4, 3, body);
    rect(dir > 0 ? x + 6 : x - 13, y - 7, 7, 1, C_TXT);
    if (wing_up)
        rect(x - 3, y - 5, 6, 2, C_TXT);
    else
        rect(x - 3, y + 1, 6, 2, C_TXT);
    rect(x - 3, y + 4, 1, 3, C_TXT);
    rect(x + 2, y + 4, 1, 3, C_TXT);
    rect(x - 1, y - 7, 3, 5, C_TXT);
    rect(x - 1, y - 9, 3, 2, body);
}

static void draw_player_at(int x, int y)
{
    if (invuln_timer > 0 && (frame_no & 4) && game_state == 2)
        return;                 /* pisca ao renascer */
    draw_bird(x, y, facing, C_PLAYER, vy < 0);
}

static void draw_enemy_at(int i)
{
    draw_bird(ex[i], ey[i], efacing[i],
              etype[i] ? C_PTERO : C_ENEMY, evy[i] < 0);
}

static void draw_egg_at(int i)
{
#ifdef SG6
    rect_el((egg_x[i] >> 1) - 1, (egg_y[i] >> 2) - 1,
            2, 2, C_EGG);
    return;
#endif
    rect(egg_x[i] - 2, egg_y[i] - 3, 5, 6, C_EGG);
    rect(egg_x[i] - 1, egg_y[i] - 1, 1, 1, C_BG);
    rect(egg_x[i] + 1, egg_y[i] + 1, 1, 1, C_BG);
}

static void draw_ptero_at(int x, int y)
{
    int dir = ptero_vx >= 0 ? 1 : -1;
    int wing = (frame_no >> 2) & 1;
#ifdef SG6
    {
        int ex = x >> 1, ey = y >> 2;
        rect_el(ex - 3, ey, 7, 1, C_PTERO);
        rect_el(dir > 0 ? ex + 4 : ex - 7, ey, 3, 1, C_TXT);
        rect_el(ex - 4, wing ? ey - 1 : ey + 1, 3, 1, C_PTERO);
        rect_el(ex + 1, wing ? ey - 1 : ey + 1, 3, 1, C_PTERO);
    }
    return;
#endif
    rect(x - 7, y - 1, 14, 4, C_PTERO);
    rect(dir > 0 ? x + 7 : x - 14, y - 2, 7, 1, C_TXT);
    rect(x + dir * 5 - 1, y - 4, 3, 3, C_PTERO);
    if (wing) {
        rect(x - 9, y - 6, 6, 2, C_PTERO);
        rect(x + 3, y - 6, 6, 2, C_PTERO);
    } else {
        rect(x - 9, y + 3, 6, 2, C_PTERO);
        rect(x + 3, y + 3, 6, 2, C_PTERO);
    }
}

static void erase_area(int x, int y)
{
    int i;
    rect(x - 14, y - 10, 29, 20, C_BG);
    for (i = 0; i < NPLAT; i++)
        if (plat_y[i] > y - 12 && plat_y[i] < y + 12
            && plat_x[i] < x + 15
            && plat_x[i] + plat_w[i] > x - 15)
            draw_platform(i);
    if (y + 10 > LAVA_Y)
        draw_lava();
    if (y - 10 < 12)
        hud_dirty = 1;
}

static void draw_entities_near_ex(int x, int y, int skip)
{
    int i;
    for (i = 0; i < MAX_E; i++) {
        if (ealive[i] && i != skip
            && ex[i] - x > -16 && ex[i] - x < 16
            && ey[i] - y > -14 && ey[i] - y < 14)
            draw_enemy_at(i);
        if (egg_active[i]
            && egg_x[i] - x > -16 && egg_x[i] - x < 16
            && egg_y[i] - y > -14 && egg_y[i] - y < 14)
            draw_egg_at(i);
    }
    if (ptero_active
        && ptero_x - x > -18 && ptero_x - x < 18
        && ptero_y - y > -14 && ptero_y - y < 14)
        draw_ptero_at(ptero_x, ptero_y);
    if (px - x > -16 && px - x < 16
        && py - y > -14 && py - y < 14)
        draw_player_at(px, py);
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    for (i = 0; i < NPLAT; i++)
        draw_platform(i);
    draw_lava();
    draw_hud();
    for (i = 0; i < MAX_E; i++) {
        if (ealive[i])
            draw_enemy_at(i);
        if (egg_active[i])
            draw_egg_at(i);
    }
    if (ptero_active)
        draw_ptero_at(ptero_x, ptero_y);
    draw_player_at(px, py);
}

static void spawn_enemy(int i)
{
    ex[i] = spawn_x[i];
    ey[i] = spawn_y[i];
    evx[i] = i & 1 ? -1 : 1;
    evy[i] = 0;
    efacing[i] = i & 1 ? -1 : 1;
    etype[i] = (level >= 3 && (i & 1) == 0) ? 1 : 0;
    ecool[i] = 10 + i * 7;
    ealive[i] = 1;
}

static void load_wave(void)
{
    int i, total = 2 + level;
    enemies_initial = total;
    spawn_queue = total;
    for (i = 0; i < MAX_E; i++) {
        ealive[i] = 0;
        egg_active[i] = 0;
        if (spawn_queue > 0) {
            spawn_enemy(i);
            spawn_queue--;
        }
    }
    px = 64; py = 86; vx = 0; vy = 0; facing = 1; grounded = 1;
    ptero_active = 0;
    ptero_timer = 1500;
    invuln_timer = 60;
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
    count_enemies();
    draw_scene();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    kills = 0;
    deaths = 0;
    completed = 0;
    flaps = 0;
    eggs_collected = 0;
    next_bonus_life = 10000;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_wave();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "JOUST", C_TXT);
    draw_line(1, "ZX81 DUELO", C_TXT);
#ifdef SG6
    draw_bird(28, 64, 1, C_PLAYER, 1);
    draw_bird(92, 56, -1, C_ENEMY, 0);
    rect(16, 76, 96, 4, C_PLAT);
    draw_small_centered(24, "LANCA ALTA VENCE");
    draw_small_centered(30, "RECOLHA OS OVOS");
    draw_small_centered(36, "H AJUDA");
    draw_small_centered(42, "M/FOGO COMECA");
#else
    draw_bird(40, 78, 1, C_PLAYER, 1);
    draw_bird(88, 70, -1, C_ENEMY, 0);
    rect(16, 96, 96, 4, C_PLAT);
    rect(16, 97, 92, 1, C_BG);
    draw_small_centered(110, "LANCA MAIS ALTA VENCE");
    draw_small_centered(122, "RECOLHA OS OVOS");
    draw_small_centered(134, "CUIDADO COM A LAVA");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(148, buf);
    draw_small_centered(166, "H AJUDA");
    draw_small_centered(180, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P DIRECAO");
    draw_small_centered(18, "M BATE ASAS");
    draw_small_centered(24, "ALTO VENCE");
    draw_small_centered(30, "OVO VALE 250");
    draw_small_centered(36, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "O P OU 5 8: DIRECAO");
    draw_small_centered(54, "M/ESPACO/Q: BATE ASAS");
    draw_small_centered(68, "FOGO/CIMA NO JOYSTICK");
    draw_small_centered(82, "LANCA MAIS ALTA VENCE");
    draw_small_centered(96, "EMPATE REBATE OS DOIS");
    draw_small_centered(110, "OVO RECOLHIDO: 250");
    draw_small_centered(124, "OVO ESQUECIDO CHOCA");
    draw_small_centered(138, "LAVA MATA");
    draw_small_centered(152, "PTERODACTILO: 1000");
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
    scopy(buf, "ONDA ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " VITORIAS ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_wave_msg(void)
{
    clear_screen();
    draw_line(1, "ONDA LIMPA!", C_TXT);
    draw_num_line(3, "ONDA ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static void tone_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void die_player(void)
{
    if (game_state != 2 || invuln_timer > 0)
        return;
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3;
        mirror_score();
        draw_end();
        return;
    }
    erase_area(px, py);
    draw_entities_near_ex(px, py, -1);
    px = 64; py = 86; vx = 0; vy = 0; facing = 1; grounded = 1;
    invuln_timer = 90;
    hud_dirty = 1;
    draw_player_at(px, py);
}

static void kill_enemy(int i)
{
    if (!ealive[i])
        return;
    ealive[i] = 0;
    kills++;
    erase_area(ex[i], ey[i]);
    egg_active[i] = 1;
    egg_x[i] = ex[i];
    egg_y[i] = ey[i];
    egg_vy[i] = 0;
    egg_timer[i] = 240;
    egg_grounded[i] = 0;
    draw_egg_at(i);
    draw_entities_near_ex(ex[i], ey[i], i);
    add_score(etype[i] ? 750 : 500);
    tone_sfx(70);
    hud_dirty = 1;
}

/* fisica vertical com plataformas; devolve 1 se pousou */
static int apply_gravity(int *x, int *y, int *vyv, int *grnd)
{
    int i, prev_feet = *y + 6;
    if (*grnd) {
        for (i = 0; i < NPLAT; i++)
            if (prev_feet == plat_y[i]
                && *x >= plat_x[i] - 2
                && *x <= plat_x[i] + plat_w[i] + 2)
                return 1;
        *grnd = 0;
    }
    if ((frame_no & 1) == 0 && *vyv < 3)
        (*vyv)++;
    *y += *vyv;
    if (*vyv >= 0) {
        for (i = 0; i < NPLAT; i++)
            if (prev_feet <= plat_y[i]
                && *y + 6 >= plat_y[i]
                && *x >= plat_x[i] - 2
                && *x <= plat_x[i] + plat_w[i] + 2) {
                *y = plat_y[i] - 6;
                *vyv = 0;
                *grnd = 1;
                return 1;
            }
    } else {
        for (i = 0; i < NPLAT; i++)
            if (*y - 9 < plat_y[i] + 4
                && prev_feet - 15 >= plat_y[i] + 4
                && *x >= plat_x[i] - 2
                && *x <= plat_x[i] + plat_w[i] + 2) {
                *y = plat_y[i] + 13;
                *vyv = 0;
                break;
            }
    }
    if (*y < 20) {
        *y = 20;
        if (*vyv < 0)
            *vyv = 0;
    }
    return 0;
}

static int wrap_x(int x)
{
    if (x < 0)
        return x + 128;
    if (x >= 128)
        return x - 128;
    return x;
}

static void step_player(int input, int flap_held)
{
    int ox = px, oy = py, dir = 0;
    if (input & MOVE_LEFT) dir = -1;
    if (input & MOVE_RIGHT) dir = 1;
    if (dir != 0)
        facing = dir;
    if (flap_cool > 0)
        flap_cool--;
    if (flap_held && flap_cool == 0) {
        vy = -3;
        grounded = 0;
        flap_cool = 7;
        flaps++;
        tone_sfx(160);
    }
    if (grounded) {
        vx = dir;
    } else if (dir != 0 && (frame_no % 3) == 0) {
        vx += dir;
        if (vx > 2) vx = 2;
        if (vx < -2) vx = -2;
    }
    if ((input & MOVE_DOWN) && !grounded && vy < 3
        && (frame_no & 1))
        vy++;
    px = wrap_x(px + vx);
    apply_gravity(&px, &py, &vy, &grounded);
    if (px != ox || py != oy || (frame_no & 3) == 0) {
        erase_area(ox, oy);
        draw_entities_near_ex(ox, oy, -1);
        draw_player_at(px, py);
    }
    if (py + 6 >= LAVA_Y)
        die_player();
}

static void step_enemies(void)
{
    int i;
    for (i = 0; i < MAX_E; i++) {
        int ox, oy, x, y, v, grnd, target_y, maxv;
        if (!ealive[i]) {
            if (spawn_queue > 0 && !egg_active[i]
                && (frame_no % 90) == 0) {
                spawn_enemy(i);
                spawn_queue--;
                draw_enemy_at(i);
                hud_dirty = 1;
            }
            continue;
        }
        ox = ex[i]; oy = ey[i];
        x = ex[i]; y = ey[i]; v = evy[i]; grnd = 0;
        if (ecool[i] > 0)
            ecool[i]--;
        target_y = py - 6 + (i * 5) % 13;
        if (etype[i])
            target_y = py - 10;
        if (y > target_y && ecool[i] == 0) {
            v = -3;
            ecool[i] = etype[i] ? 9 : 13;
        }
        maxv = etype[i] ? 2 : 1;
        if ((frame_no + i) % 4 == 0) {
            int dx = px - x;
            if (dx > 64) dx -= 128;
            if (dx < -64) dx += 128;
            if (dx > 4 && evx[i] < maxv)
                evx[i]++;
            else if (dx < -4 && evx[i] > -maxv)
                evx[i]--;
            if (evx[i] > 0) efacing[i] = 1;
            if (evx[i] < 0) efacing[i] = -1;
        }
        x = wrap_x(x + evx[i]);
        apply_gravity(&x, &y, &v, &grnd);
        if (y + 6 >= LAVA_Y) {          /* inimigo na lava: ovo */
            ex[i] = (unsigned char)x;
            ey[i] = LAVA_Y - 12;
            kill_enemy(i);
            continue;
        }
        ex[i] = (unsigned char)x;
        ey[i] = (unsigned char)y;
        evy[i] = (signed char)v;
        if (x != ox || y != oy) {
            erase_area(ox, oy);
            draw_entities_near_ex(ox, oy, i);
            draw_enemy_at(i);
        }
    }
}

static void step_eggs(void)
{
    int i;
    for (i = 0; i < MAX_E; i++) {
        int ox, oy, x, y, v, grnd;
        if (!egg_active[i])
            continue;
        ox = egg_x[i]; oy = egg_y[i];
        x = egg_x[i]; y = egg_y[i];
        v = egg_vy[i]; grnd = egg_grounded[i];
        if (!grnd) {
            apply_gravity(&x, &y, &v, &grnd);
            if (y + 6 >= LAVA_Y) {
                egg_active[i] = 0;
                erase_area(ox, oy);
                draw_entities_near_ex(ox, oy, -1);
                hud_dirty = 1;
                continue;
            }
            egg_y[i] = (unsigned char)y;
            egg_vy[i] = (signed char)v;
            egg_grounded[i] = (unsigned char)grnd;
            if (y != oy) {
                erase_area(ox, oy);
                draw_entities_near_ex(ox, oy, -1);
                draw_egg_at(i);
            }
        }
        if (egg_timer[i] > 0)
            egg_timer[i]--;
        if (egg_timer[i] == 0) {        /* choca cavaleiro novo */
            egg_active[i] = 0;
            erase_area(egg_x[i], egg_y[i]);
            spawn_enemy(i);
            ex[i] = egg_x[i];
            ey[i] = egg_y[i] > 24 ? egg_y[i] - 4 : egg_y[i];
            etype[i] = 1;
            draw_enemy_at(i);
            draw_entities_near_ex(egg_x[i], egg_y[i], i);
            tone_sfx(110);
            hud_dirty = 1;
            continue;
        }
        if (px - egg_x[i] > -9 && px - egg_x[i] < 9
            && py - egg_y[i] > -9 && py - egg_y[i] < 9) {
            egg_active[i] = 0;
            eggs_collected++;
            erase_area(egg_x[i], egg_y[i]);
            draw_entities_near_ex(egg_x[i], egg_y[i], -1);
            draw_player_at(px, py);
            add_score(250);
            tone_sfx(90);
        }
    }
}

static void step_ptero(void)
{
    int ox, oy;
    if (!ptero_active) {
        if (--ptero_timer <= 0) {
            ptero_active = 1;
            ptero_vx = px < 64 ? 2 : -2;
            ptero_x = ptero_vx > 0 ? 4 : 124;
            ptero_y = py;
            draw_ptero_at(ptero_x, ptero_y);
            sfx_bad();
            hud_dirty = 1;
        }
        return;
    }
    ox = ptero_x; oy = ptero_y;
    ptero_x = wrap_x(ptero_x + ptero_vx);
    if ((frame_no & 1) == 0) {
        if (ptero_y < py) ptero_y++;
        else if (ptero_y > py) ptero_y--;
    }
    if (ptero_y < 22) ptero_y = 22;
    if (ptero_y > LAVA_Y - 10) ptero_y = LAVA_Y - 10;
    erase_area(ox, oy);
    draw_entities_near_ex(ox, oy, -1);
    draw_ptero_at(ptero_x, ptero_y);
    if (px - ptero_x > -11 && px - ptero_x < 11
        && py - ptero_y > -8 && py - ptero_y < 8) {
        int toward = (ptero_x > px && facing > 0)
            || (ptero_x < px && facing < 0)
            || ptero_x == px;
        if (py <= ptero_y + 1 && toward) {
            ptero_active = 0;
            ptero_timer = 1800;
            erase_area(ptero_x, ptero_y);
            draw_entities_near_ex(ptero_x, ptero_y, -1);
            draw_player_at(px, py);
            add_score(1000);
            sfx_enc();
        } else
            die_player();
    }
}

static void step_jousts(void)
{
    int i;
    if (joust_cool > 0) {
        joust_cool--;
        return;
    }
    for (i = 0; i < MAX_E; i++) {
        if (!ealive[i])
            continue;
        if (px - ex[i] > -10 && px - ex[i] < 10
            && py - ey[i] > -8 && py - ey[i] < 8) {
            if (py < ey[i] - 2) {
                kill_enemy(i);
                vy = -2;
            } else if (ey[i] < py - 2) {
                die_player();
            } else {
                /* empate: rebate os dois */
                vx = px < ex[i] ? -2 : 2;
                evx[i] = (signed char)-vx;
                vy = -2;
                evy[i] = -2;
                grounded = 0;
                joust_cool = 12;
                tone_sfx(240);
            }
            return;
        }
    }
}

static void step_game(int input, int flap_held)
{
    frame_no++;
    if (invuln_timer > 0)
        invuln_timer--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    step_player(input, flap_held);
    if (game_state != 2)
        return;
    step_enemies();
    step_eggs();
    step_ptero();
    if (game_state != 2)
        return;
    step_jousts();
    if (game_state != 2)
        return;
    if (count_enemies() == 0 && count_eggs() == 0
        && spawn_queue == 0) {
        completed++;
        level++;
        game_state = 4;
        state_timer = 50;
        draw_wave_msg();
        sfx_fanfare();
        return;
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
    int prev_fire = 0;
    level = 1;
    lives = 3;
    score = 0;
    hi_score = 0;
    px = 40; py = 78; vx = 0; vy = 0; facing = 1; grounded = 0;
    kills = 0; deaths = 0; completed = 0; flaps = 0;
    eggs_collected = 0;
    enemies_alive = 0; enemies_initial = 0; spawn_queue = 0;
    invuln_timer = 0;
    ptero_active = 0; ptero_x = 64; ptero_y = 60;
    ptero_vx = 2; ptero_timer = 1500;
    next_bonus_life = 10000;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    hud_dirty = 0; sound_timer = 0; flap_cool = 0; joust_cool = 0;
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
        int input, fire_held, flap_held;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        flap_held = fire_held || (input & MOVE_UP) != 0;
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
                load_wave();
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
                step_game(input, flap_held);
            }
        }
        prev_fire = fire_held;
        (void)prev_fire;
        frame_wait();
    }
    return 0;
}
