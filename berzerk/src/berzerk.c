/*
 * BERZERK ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas: ha edicao
 * ZX81 16K confirmada em descricao publica (fita de seis
 * jogos para ZX81 16K resenhada no Sinclair User n. 20,
 * com Berzerk descrito como escapar de robos; e o clone
 * Berzxerk, ZX81 16K, 2018, consta de catalogo publico).
 * As regras seguem as descricoes publicas do classico:
 * labirinto de paredes eletrificadas (tocar mata), robos
 * que perseguem e atiram, 50 pontos por robo destruido
 * (tiro, parede, colisao entre robos ou Otto), bonus de
 * 10 por robo ao limpar o labirinto, saidas nos quatro
 * lados e o Otto invencivel, que entra pela mesma porta
 * do jogador e o persegue quicando atraves das paredes.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho,
 * labirinto ou som do original foi copiado; labirintos,
 * desenhos e sons sao originais, feitos para o MC-1000.
 * Adaptacoes declaradas no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 24 do conjunto ZX 81 - MC 1000. Motor no padrao
 * da sequencia 18 (androids): modo de jogo do MC-1000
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
#define C_PLAYER  0
#define C_ROBOT   3
#define C_OTTO    1
#define C_SHOT    1
#define C_RSHOT   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_ROBOT   0
#define C_OTTO    0
#define C_SHOT    0
#define C_RSHOT   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    1
#define C_PLAYER  0
#define C_ROBOT   3
#define C_OTTO    1
#define C_SHOT    1
#define C_RSHOT   3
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
 * Campo 16x15 celulas de 8x12 px logicos sob o HUD de 12 px
 * (y=12..191; no SG6 cada celula e 4x3 elementos). '#' parede
 * eletrificada: tocar mata jogador e robo. Saidas no meio dos
 * quatro lados; sair avanca ao proximo labirinto entrando pelo
 * lado oposto. Robos perseguem (tentam contornar a parede pelo
 * outro eixo; encurralados nela, morrem), atiram em 8 direcoes
 * a partir do 2o labirinto e morrem por tiro, parede, colisao
 * entre si, tiro de outro robo ou Otto: 50 pontos cada, mais
 * bonus de 10 por robo ao limpar o labirinto. Otto invencivel
 * entra pela porta do jogador apos um tempo (menor com poucos
 * robos e nos niveis altos), quica atraves das paredes e mata
 * no contato. Jogador nao corre e atira ao mesmo tempo: com o
 * fogo apertado ele para e atira na direcao indicada (8
 * direcoes, diagonais incluidas). 3 vidas, vida extra a cada
 * 5000 pontos. Tres labirintos originais em ciclo. */
#define COLS 16
#define ROWS 15
#define FIELD_Y 12
#define CELL_H 12
#define MAX_R 8
#define MAX_PB 2
#define MAX_RB 4

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 nivel */
int level, lives, score, hi_score;
int px, py, fdx, fdy;
int kills, deaths, completed, paused, shots_fired;
int bonus_awarded, kills_in_maze, robots_initial, robots_alive;
int otto_active, otto_x, otto_y, otto_timer, grace_timer;
int entry_x, entry_y, next_bonus_life;
int games, state_timer, frame_no;
unsigned char rx[MAX_R], ry[MAX_R], ralive[MAX_R], rcool[MAX_R];
unsigned char pb_active[MAX_PB], pb_x[MAX_PB], pb_y[MAX_PB];
signed char pb_dx[MAX_PB], pb_dy[MAX_PB];
unsigned char rb_active[MAX_RB], rb_x[MAX_RB], rb_y[MAX_RB];
signed char rb_dx[MAX_RB], rb_dy[MAX_RB];
unsigned char rb_owner[MAX_RB];
static int cur_maze;
static int hud_dirty, sound_timer;
static unsigned int rng_state;

/* labirintos em bitmask: bit cx da linha cy = parede */
static const unsigned int maze_bits[3][ROWS] = {
    { 0xFEFF,0x8001,0x9C39,0x8001,0x8421,0x8421,0x87E1,0x0000,0x87E1,0x8421,0x8421,0x8001,0x9C39,0x8001,0xFEFF },
    { 0xFEFF,0x8001,0x9009,0x97E9,0x9009,0x8661,0x8421,0x0000,0x8421,0x8661,0x9009,0x97E9,0x9009,0x8001,0xFEFF },
    { 0xFEFF,0x8001,0x9999,0x8001,0xBC3D,0x8001,0x93C9,0x0000,0x93C9,0x8001,0xBC3D,0x8001,0x9999,0x8001,0xFEFF },
};
static const unsigned char spawn_x[MAX_R] =
    { 28, 100, 28, 100, 20, 108, 20, 108 };
static const unsigned char spawn_y[MAX_R] =
    { 30, 30, 174, 174, 78, 78, 126, 126 };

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

static int count_robots(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_R; i++)
        if (ralive[i])
            n++;
    robots_alive = n;
    return n;
}

static void draw_hud(void)
{
    char buf[40], num[10];
    count_robots();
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
    scopy(buf, "R");
    num_to_str(num, robots_alive); scat(buf, num);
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
    scopy(buf, "RB");
    num_to_str(num, robots_alive); scat(buf, num);
    draw_text_xy(84, 2, buf, C_TXT, 1);
    scopy(buf, "VD");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(108, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_cell(int cx, int cy)
{
    unsigned char c = (maze_bits[cur_maze][cy] & (1 << cx)) ? '#' : '.';
#ifdef SG6
    int ex = cx * 4, ey = 3 + cy * 3;
    rect_el(ex, ey, 4, 3, C_BG);
    if (c == '#') {
        rect_el(ex, ey, 4, 3, C_WALL);
        sg_plot_el(ex + 1, ey + 1, C_BG);
        sg_plot_el(ex + 2, ey + 1, C_BG);
    }
#else
    int x = cx * 8, y = FIELD_Y + cy * CELL_H;
    rect(x, y, 8, CELL_H, C_BG);
    if (c == '#') {
        rect(x, y, 8, CELL_H, C_WALL);
        rect(x + 1, y + 2, 6, 1, C_BG);
        rect(x + 1, y + 6, 6, 1, C_BG);
        rect(x + 1, y + 10, 6, 1, C_BG);
    }
#endif
}


#ifndef SG6
/* sprites 7x11 em bitmap (economiza codigo dos rects) */
static const unsigned char spr_player[11] =
    {0x3E,0x3E,0x3E,0x7F,0x7F,0x7F,0x7F,0x36,0x36,0x36,0};
static const unsigned char spr_player_acc[11] =
    {0,0x14,0,0,0,0,0,0,0,0,0};
static const unsigned char spr_robot[11] =
    {0x08,0x08,0x7F,0x7F,0x7F,0x3E,0x3E,0x3E,0x3E,0x36,0x36};
static const unsigned char spr_robot_acc[11] =
    {0,0,0,0x14,0,0,0x1C,0x1C,0,0,0};
static const unsigned char spr_otto[11] =
    {0x3E,0x7F,0x7F,0x7F,0x7F,0x7F,0x7F,0x7F,0x3E,0,0};
static const unsigned char spr_otto_acc[11] =
    {0,0,0x14,0x14,0,0,0x22,0x1C,0,0,0};
static void draw_sprite7(int x, int y,
                         const unsigned char *body,
                         const unsigned char *acc,
                         unsigned char bc, unsigned char ac)
{
    int r, c, start, k;
    const unsigned char *tab;
    unsigned char col;
    for (k = 0; k < 2; k++) {
        tab = k ? acc : body;
        col = k ? ac : bc;
        for (r = 0; r < 11; r++) {
            start = -1;
            for (c = 0; c < 8; c++) {
                int on = c < 7 && (tab[r] & (0x40 >> c));
                if (on && start < 0)
                    start = c;
                if (!on && start >= 0) {
                    rect(x - 3 + start, y - 5 + r,
                         c - start, 1, col);
                    start = -1;
                }
            }
        }
    }
}
#endif

static void draw_player_at(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 1, (y >> 2) - 1, 3, 2, C_PLAYER);
    sg_plot_el(x >> 1, (y >> 2) + 1, C_PLAYER);
#else
    draw_sprite7(x, y, spr_player, spr_player_acc,
                 C_PLAYER, C_BG);
    rect(x + fdx * 5 - 1, y + fdy * 5 - 1, 2, 2, C_TXT);
#endif
}

static void draw_robot_at(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 1, (y >> 2) - 1, 3, 2, C_ROBOT);
    sg_plot_el(x >> 1, (y >> 2) - 2, C_ROBOT);
    sg_plot_el(x >> 1, (y >> 2) + 1, C_ROBOT);
#else
#ifdef MONO
    draw_sprite7(x, y, spr_robot, spr_robot_acc, C_ROBOT, C_BG);
#else
    draw_sprite7(x, y, spr_robot, spr_robot_acc, C_ROBOT, C_TXT);
#endif
#endif
}

static void draw_otto_at(int x, int y)
{
    int bounce = (frame_no >> 2) & 3;
    if (bounce == 3) bounce = 1;
    y -= bounce;
#ifdef SG6
    rect_el((x >> 1) - 2, (y >> 2) - 1, 4, 3, C_OTTO);
    sg_plot_el((x >> 1) - 1, (y >> 2), C_BG);
    sg_plot_el((x >> 1) + 1, (y >> 2), C_BG);
    sg_plot_el(x >> 1, (y >> 2) + 1, C_BG);
#else
    draw_sprite7(x, y, spr_otto, spr_otto_acc, C_OTTO, C_BG);
#endif
}

static int row_at(int y)
{
    int yy = y - FIELD_Y, cy = 0;
    if (yy >= 96) { yy -= 96; cy += 8; }
    if (yy >= 48) { yy -= 48; cy += 4; }
    if (yy >= 24) { yy -= 24; cy += 2; }
    if (yy >= 12) cy++;
    return cy;
}

static void erase_area(int x, int y)
{
    int cx, cy;
    rect(x - 6, y - 7, 13, 15, C_BG);
    for (cy = row_at(y - 7); cy <= row_at(y + 7); cy++)
        for (cx = (x - 6) >> 3; cx <= (x + 6) >> 3; cx++)
            if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS
                && (maze_bits[cur_maze][cy] & (1 << cx)))
                draw_cell(cx, cy);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAX_R; i++)
        if (ralive[i])
            draw_robot_at(rx[i], ry[i]);
    for (i = 0; i < MAX_PB; i++)
        if (pb_active[i])
            rect(pb_x[i] - 1, pb_y[i] - 1, 3, 3, C_SHOT);
    for (i = 0; i < MAX_RB; i++)
        if (rb_active[i])
            rect(rb_x[i] - 1, rb_y[i] - 1, 3, 3, C_RSHOT);
    if (otto_active)
        draw_otto_at(otto_x, otto_y);
    draw_player_at(px, py);
}

static void draw_entities_near_ex(int x, int y, int skip)
{
    int i;
    for (i = 0; i < MAX_R; i++)
        if (ralive[i] && i != skip
            && rx[i] - x > -13 && rx[i] - x < 13
            && ry[i] - y > -15 && ry[i] - y < 15)
            draw_robot_at(rx[i], ry[i]);
    if (otto_active
        && otto_x - x > -14 && otto_x - x < 14
        && otto_y - y > -16 && otto_y - y < 16)
        draw_otto_at(otto_x, otto_y);
    if (px - x > -13 && px - x < 13
        && py - y > -15 && py - y < 15)
        draw_player_at(px, py);
}

static void draw_entities_near(int x, int y)
{
    draw_entities_near_ex(x, y, -1);
}

static void draw_scene(void)
{
    int cx, cy;
    clear_screen();
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    /* marcadores das quatro saidas */
    rect(0, 100, 3, 5, C_TXT);
    rect(125, 100, 3, 5, C_TXT);
    rect(66, FIELD_Y, 5, 3, C_TXT);
    rect(66, 189, 5, 3, C_TXT);
    draw_hud();
    draw_entities();
}

static void load_level(void)
{
    int i, m = (level - 1) % 3;
    int off = (level - 1) % MAX_R;
    cur_maze = m;
    robots_initial = 3 + level;
    if (robots_initial > MAX_R) robots_initial = MAX_R;
    for (i = 0; i < MAX_R; i++) {
        rx[i] = spawn_x[(i + off) % MAX_R];
        ry[i] = spawn_y[(i + off) % MAX_R];
        ralive[i] = i < robots_initial;
        rcool[i] = 90 + i * 37;
    }
    px = entry_x; py = entry_y;
    fdx = 0; fdy = 0;
    if (entry_x < 32) fdx = 1;
    else if (entry_x > 96) fdx = -1;
    else if (entry_y < 64) fdy = 1;
    else fdy = -1;
    for (i = 0; i < MAX_PB; i++) pb_active[i] = 0;
    for (i = 0; i < MAX_RB; i++) rb_active[i] = 0;
    otto_active = 0;
    otto_x = entry_x; otto_y = entry_y;
    otto_timer = 900 - robots_initial * 60 - level * 30;
    if (otto_timer < 360) otto_timer = 360;
    grace_timer = 45;
    bonus_awarded = 0;
    kills_in_maze = 0;
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
    count_robots();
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
    shots_fired = 0;
    next_bonus_life = 5000;
    entry_x = 12; entry_y = 102;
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
    clear_screen();
    draw_line(0, "BERZERK", C_TXT);
    draw_line(1, "ZX81 ROBOS", C_TXT);
#ifdef SG6
    draw_robot_at(36, 70);
    draw_otto_at(64, 70);
    draw_player_at(92, 70);
    draw_small_centered(24, "FUJA DOS ROBOS");
    draw_small_centered(30, "OTTO INVENCIVEL");
    draw_small_centered(36, "H AJUDA");
    draw_small_centered(42, "M/FOGO COMECA");
#else
    draw_robot_at(32, 84);
    draw_otto_at(64, 84);
    draw_player_at(96, 84);
    rect(16, 104, 96, 4, C_WALL);
    draw_small_centered(118, "FUJA DOS ROBOS");
    draw_small_centered(130, "PAREDE MATA!");
    draw_small_centered(142, "OTTO E INVENCIVEL");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(156, buf);
    draw_small_centered(170, "H AJUDA");
    draw_small_centered(182, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "PAREDE MATA");
    draw_small_centered(18, "ROBO VALE 50");
    draw_small_centered(24, "SAIA DO LABIRINTO");
    draw_small_centered(30, "OTTO INVENCIVEL");
    draw_small_centered(36, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "Q A O P OU 5 6 7 8");
    draw_small_centered(54, "DIAGONAIS VALEM");
    draw_small_centered(68, "M/ESPACO/FOGO ATIRA");
    draw_small_centered(82, "PARADO AO ATIRAR");
    draw_small_centered(96, "PAREDE ELETRIFICADA");
    draw_small_centered(110, "ROBO DESTRUIDO: 50");
    draw_small_centered(124, "LIMPAR: BONUS 10/ROBO");
    draw_small_centered(138, "SAIDAS NOS 4 LADOS");
    draw_small_centered(152, "OTTO E INVENCIVEL");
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
    scat(buf, " ROBOS ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_level_msg(void)
{
    clear_screen();
    draw_line(1, "ESCAPOU!", C_TXT);
    draw_num_line(3, "NIVEL ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static unsigned char cell_at_px(int x, int y)
{
    int cx = x >> 3, cy = row_at(y);
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return '#';
    return (maze_bits[cur_maze][cy] & (1 << cx)) ? '#' : '.';
}

static int touches_wall(int x, int y)
{
    if (cell_at_px(x - 2, y - 3) == '#') return 1;
    if (cell_at_px(x + 2, y - 3) == '#') return 1;
    if (cell_at_px(x - 2, y + 3) == '#') return 1;
    if (cell_at_px(x + 2, y + 3) == '#') return 1;
    return 0;
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void kill_robot(int i)
{
    if (!ralive[i])
        return;
    ralive[i] = 0;
    kills++;
    kills_in_maze++;
    erase_area(rx[i], ry[i]);
    draw_entities_near(rx[i], ry[i]);
    add_score(50);
    if (count_robots() == 0 && !bonus_awarded) {
        bonus_awarded = 1;
        add_score(10 * robots_initial);
        sfx_fanfare();
    }
    hud_dirty = 1;
}

static void die_player(void)
{
    if (game_state != 2)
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
    load_level();               /* mesmo labirinto, mesma porta */
}

static void exit_maze(int side)  /* 0 esq 1 dir 2 cima 3 baixo */
{
    completed++;
    level++;
    if (side == 1) { entry_x = 12; entry_y = 102; }
    else if (side == 0) { entry_x = 116; entry_y = 102; }
    else if (side == 2) { entry_x = 68; entry_y = 180; }
    else { entry_x = 68; entry_y = 24; }
    game_state = 4;
    state_timer = 50;
    draw_level_msg();
    sfx_fanfare();
}

static void fire_bullet(void)
{
    int i;
    for (i = 0; i < MAX_PB; i++)
        if (!pb_active[i]) {
            pb_active[i] = 1;
            pb_dx[i] = fdx;
            pb_dy[i] = fdy;
            pb_x[i] = px + fdx * 6;
            pb_y[i] = py + fdy * 6;
            shots_fired++;
            shot_sfx(90);
            return;
        }
}

static int los_clear(int x0, int y0, int x1, int y1)
{
    int i, x = x0, y = y0;
    int dx = (x1 - x0) >> 4, dy = (y1 - y0) >> 4;
    for (i = 0; i < 15; i++) {
        x += dx;
        y += dy;
        if (cell_at_px(x, y) == '#')
            return 0;
    }
    return 1;
}

static void robot_shoot(int i)
{
    int s, dx = px - rx[i], dy = py - ry[i];
    int adx = dx >= 0 ? dx : -dx;
    int ady = dy >= 0 ? dy : -dy;
    int sx = 0, sy = 0, sp = level >= 6 ? 3 : 2;
    if (adx < 6) {
        sy = dy >= 0 ? sp : -sp;
    } else if (ady < 6) {
        sx = dx >= 0 ? sp : -sp;
    } else if (adx - ady > -9 && adx - ady < 9) {
        sx = dx >= 0 ? sp - 1 : -(sp - 1);
        sy = dy >= 0 ? sp - 1 : -(sp - 1);
    } else {
        return;
    }
    for (s = 0; s < MAX_RB; s++)
        if (!rb_active[s]) {
            rb_active[s] = 1;
            rb_x[s] = rx[i];
            rb_y[s] = ry[i];
            rb_dx[s] = sx;
            rb_dy[s] = sy;
            rb_owner[s] = (unsigned char)i;
            shot_sfx(220);
            return;
        }
}

static void step_robots(void)
{
    int i, j, mask = level >= 5 ? 1 : 3;
    if (grace_timer > 0)
        return;
    for (i = 0; i < MAX_R; i++) {
        int dx, dy, adx, ady, nx, ny, moved;
        if (!ralive[i])
            continue;
        if (rcool[i] > 0)
            rcool[i]--;
        if (rcool[i] == 0 && level >= 2
            && los_clear(rx[i], ry[i], px, py)) {
            robot_shoot(i);
            rcool[i] = 140 - level * 10 + (rnd() & 31);
            if (rcool[i] < 50) rcool[i] = 50;
        }
        if (((frame_no + i) & mask) != 0)
            continue;
        dx = px - rx[i];
        dy = py - ry[i];
        adx = dx >= 0 ? dx : -dx;
        ady = dy >= 0 ? dy : -dy;
        nx = rx[i]; ny = ry[i];
        if (adx >= ady && dx != 0)
            nx += dx > 0 ? 1 : -1;
        else if (dy != 0)
            ny += dy > 0 ? 1 : -1;
        moved = 0;
        if (!touches_wall(nx, ny)) {
            moved = 1;
        } else {
            /* tenta contornar pelo outro eixo */
            int ax2 = rx[i], ay2 = ry[i];
            if (nx != rx[i] && dy != 0)
                ay2 += dy > 0 ? 1 : -1;
            else if (ny != ry[i] && dx != 0)
                ax2 += dx > 0 ? 1 : -1;
            if ((ax2 != rx[i] || ay2 != ry[i])
                && !touches_wall(ax2, ay2)) {
                nx = ax2; ny = ay2;
                moved = 1;
            }
        }
        if (!moved) {
            kill_robot(i);      /* encurralado na parede */
            continue;
        }
        {
            int ox = rx[i], oy = ry[i];
            rx[i] = nx; ry[i] = ny;
            erase_area(ox, oy);
        }
        draw_robot_at(rx[i], ry[i]);
        draw_entities_near_ex(rx[i], ry[i], i);
    }
    /* colisao robo x robo: os dois explodem */
    for (i = 0; i < MAX_R; i++)
        if (ralive[i])
            for (j = i + 1; j < MAX_R; j++)
                if (ralive[j]
                    && rx[i] - rx[j] > -6 && rx[i] - rx[j] < 6
                    && ry[i] - ry[j] > -7 && ry[i] - ry[j] < 7) {
                    kill_robot(i);
                    kill_robot(j);
                    break;
                }
}

static void step_otto(void)
{
    int i, mask = level >= 6 ? 0 : 1;
    if (!otto_active) {
        if (grace_timer == 0 && --otto_timer <= 0) {
            otto_active = 1;
            otto_x = entry_x;
            otto_y = entry_y;
            draw_otto_at(otto_x, otto_y);
            sfx_bad();
        }
        return;
    }
    if ((frame_no & mask) == 0) {
        int ox = otto_x, oy = otto_y;
        if (px > otto_x) otto_x++;
        else if (px < otto_x) otto_x--;
        if (py > otto_y) otto_y++;
        else if (py < otto_y) otto_y--;
        erase_area(ox, oy);
        draw_entities_near(ox, oy);
        draw_otto_at(otto_x, otto_y);
    }
    if ((frame_no & 7) == 0) {  /* quique */
        erase_area(otto_x, otto_y);
        draw_entities_near(otto_x, otto_y);
        draw_otto_at(otto_x, otto_y);
    }
    for (i = 0; i < MAX_R; i++)
        if (ralive[i]
            && otto_x - rx[i] > -7 && otto_x - rx[i] < 7
            && otto_y - ry[i] > -8 && otto_y - ry[i] < 8)
            kill_robot(i);
    if (otto_x - px > -7 && otto_x - px < 7
        && otto_y - py > -8 && otto_y - py < 8)
        die_player();
}

static void step_bullets(void)
{
    int i, s, k;
    for (s = 0; s < MAX_PB; s++) {
        if (!pb_active[s])
            continue;
        for (k = 0; k < 2 && pb_active[s]; k++) {
            erase_area(pb_x[s], pb_y[s]);
            pb_x[s] += pb_dx[s] * 2;
            pb_y[s] += pb_dy[s] * 2;
            if (cell_at_px(pb_x[s], pb_y[s]) == '#') {
                pb_active[s] = 0;
                break;
            }
            if (otto_active
                && pb_x[s] - otto_x > -6
                && pb_x[s] - otto_x < 6
                && pb_y[s] - otto_y > -7
                && pb_y[s] - otto_y < 7) {
                pb_active[s] = 0;   /* Otto e invencivel */
                shot_sfx(400);
                break;
            }
            for (i = 0; i < MAX_R; i++)
                if (ralive[i]
                    && pb_x[s] - rx[i] > -5
                    && pb_x[s] - rx[i] < 5
                    && pb_y[s] - ry[i] > -6
                    && pb_y[s] - ry[i] < 6) {
                    pb_active[s] = 0;
                    kill_robot(i);
                    sfx_enc();
                    break;
                }
        }
        if (pb_active[s])
            rect(pb_x[s] - 1, pb_y[s] - 1, 3, 3, C_SHOT);
        draw_entities_near(pb_x[s], pb_y[s]);
    }
    for (s = 0; s < MAX_RB; s++) {
        if (!rb_active[s])
            continue;
        erase_area(rb_x[s], rb_y[s]);
        rb_x[s] += rb_dx[s];
        rb_y[s] += rb_dy[s];
        if (cell_at_px(rb_x[s], rb_y[s]) == '#') {
            rb_active[s] = 0;
        } else if (rb_x[s] - px > -4 && rb_x[s] - px < 4
                   && rb_y[s] - py > -5 && rb_y[s] - py < 5) {
            rb_active[s] = 0;
            die_player();
            return;
        } else {
            for (i = 0; i < MAX_R; i++)
                if (ralive[i] && i != rb_owner[s]
                    && rb_x[s] - rx[i] > -5
                    && rb_x[s] - rx[i] < 5
                    && rb_y[s] - ry[i] > -6
                    && rb_y[s] - ry[i] < 6) {
                    rb_active[s] = 0;
                    kill_robot(i);  /* fogo amigo tambem paga */
                    break;
                }
        }
        if (rb_active[s])
            rect(rb_x[s] - 1, rb_y[s] - 1, 3, 3, C_RSHOT);
        draw_entities_near(rb_x[s], rb_y[s]);
    }
}

static void step_game(int input, int fire_edge, int fire_held)
{
    int dx = 0, dy = 0, nx, ny, i;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (input & MOVE_LEFT) dx = -1;
    if (input & MOVE_RIGHT) dx = 1;
    if (input & MOVE_UP) dy = -1;
    if (input & MOVE_DOWN) dy = 1;
    if (dx != 0 || dy != 0) {
        fdx = dx;
        fdy = dy;
    }
    if (fire_held) {
        if (fire_edge)
            fire_bullet();
        erase_area(px, py);
        draw_entities_near(px, py);
    } else if (dx != 0 || dy != 0) {
        int ox = px, oy = py;
        nx = px + dx;
        ny = py + dy;
        if (nx <= 4 && ny > 90 && ny < 114) {
            exit_maze(0);
            return;
        }
        if (nx >= 124 && ny > 90 && ny < 114) {
            exit_maze(1);
            return;
        }
        if (ny <= 16 && nx > 56 && nx < 80) {
            exit_maze(2);
            return;
        }
        if (ny >= 188 && nx > 56 && nx < 80) {
            exit_maze(3);
            return;
        }
        if (touches_wall(nx, ny)) {
            die_player();       /* parede eletrificada */
            return;
        }
        px = nx; py = ny;
        erase_area(ox, oy);
        draw_entities_near(px, py);
    }
    step_bullets();
    if (game_state != 2)
        return;
    step_robots();
    if (game_state != 2)
        return;
    step_otto();
    if (game_state != 2)
        return;
    for (i = 0; i < MAX_R; i++)
        if (ralive[i]
            && px - rx[i] > -6 && px - rx[i] < 6
            && py - ry[i] > -7 && py - ry[i] < 7) {
            die_player();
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
    px = 96; py = 84; fdx = 1; fdy = 0;
    kills = 0; deaths = 0; completed = 0; shots_fired = 0;
    bonus_awarded = 0; kills_in_maze = 0;
    robots_initial = 0; robots_alive = 0;
    otto_active = 0; otto_x = 64; otto_y = 84; otto_timer = 0;
    grace_timer = 0;
    entry_x = 12; entry_y = 102;
    next_bonus_life = 5000;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    hud_dirty = 0; sound_timer = 0;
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
