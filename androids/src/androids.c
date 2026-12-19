/*
 * ANDROIDS ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Androids
 * para Sinclair ZX81 16K (Computer Rentals Ltd, 1982;
 * edicao Timex modelo 06-4001 descrita publicamente):
 * labirinto/shoot'em up para um jogador; atravessar o
 * labirinto ate achar a saida evitando os androides que
 * tentam matar o jogador; o laser guarda sete tiros e o
 * escudo aguenta cinco impactos; ambos recarregam ao
 * passar sobre quadrados especiais (azuis recarregam o
 * laser, vermelhos o escudo); ha portas (quadrados
 * ciano) pelas quais o jogador passa mas os androides
 * nao. Nenhuma ROM foi baixada e nenhum codigo, desenho,
 * labirinto ou som do original foi copiado; labirintos,
 * desenhos e sons sao originais, feitos para o MC-1000.
 * Adaptacoes declaradas no README: portas verdes na CG6/
 * SG6 (a paleta CSS=0 nao tem ciano), 3 vidas, androides
 * que perseguem e atiram, pausa e suporte a joystick.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 18 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental. Tres versoes do mesmo
 * fonte: CG6 colorida (principal, 128x192, 4 cores CSS=0,
 * porta $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * 256x192, preto sobre branco, $80=$9E) e blocos SG6
 * (-DSG6, 64x48 elementos, $80=$60, letras de bloco; A/S
 * global, sem misturar texto com blocos; EMU1000 nao
 * renderiza SG6). Limite duro 16 KB: BSS abaixo de $4000.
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
#define C_PLAYER  1
#define C_ANDROID 3
#define C_DOOR    0
#define C_EXIT    0
#define C_LASER   2
#define C_SHIELD  3
#define C_SHOT    1
#define C_ASHOT   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_ANDROID 0
#define C_DOOR    0
#define C_EXIT    0
#define C_LASER   0
#define C_SHIELD  0
#define C_SHOT    0
#define C_ASHOT   0
#define BG_BYTE   0xFF
#else
#define C_BG      0
#define C_TXT     1
#define C_WALL    2
#define C_PLAYER  1
#define C_ANDROID 3
#define C_DOOR    1
#define C_EXIT    1
#define C_LASER   2
#define C_SHIELD  3
#define C_SHOT    1
#define C_ASHOT   3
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
 * Campo 16x15 celulas de 8x12 px logicos sob o HUD de 12 px
 * (y=12..191; no SG6 cada celula e 4x3 elementos). '#'
 * parede, 'D' porta (jogador e tiro do jogador passam,
 * androides e tiros deles nao), 'X' saida, 'L' quadrado
 * azul de recarga do laser, 'E' quadrado vermelho de
 * recarga do escudo, 'A' largada de androide, 'S' largada
 * do jogador. Laser com 7 tiros, escudo de 5 impactos.
 * Dois labirintos originais, espelhados nos niveis pares;
 * androides ativos: 3 no nivel 1, +1 por nivel ate 6,
 * mais rapidos e atirando mais nos niveis altos. */
#define COLS 16
#define ROWS 15
#define FIELD_Y 12
#define CELL_H 12
#define MAX_AND 6

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 nivel */
int level, lives, score, hi_score;
int px, py, facing, ammo, shield, invuln;
int kills, deaths, completed, paused, recharges;
int games, state_timer, frame_no;
int ax[MAX_AND], ay[MAX_AND], aalive[MAX_AND], acool[MAX_AND];
int bullet_active, bullet_x, bullet_y, bullet_dir;
int abullet_active[2], abullet_x[2], abullet_y[2];
int abullet_dx[2], abullet_dy[2];
static unsigned char grid[COLS * ROWS];
static int start_x, start_y, exit_cx, exit_cy, n_androids;
static int spawn_x[MAX_AND], spawn_y[MAX_AND], n_spawns;
static int hud_dirty, sound_timer;
static unsigned int rng_state;

static const char *mazes[2][ROWS] = {
{ "################","#X....#....A...#","#.##..#..####..#",
  "#..#..D....#E..#","#..#.#####.#.###","#....#...#.#A..#",
  "####.#.#.#.###.#","#L...#.#...#A..#","#.####.#####D#.#",
  "#.#....A...#.#.#","#.#.######.#.#.#","#...#....#A..#.#",
  "#.###.##.#####.#","#L..A..#..S..E.#","################" },
{ "################","#...A....#....X#","#.#####..#..##.#",
  "#.#...#..D..#..#","#.#.#.#####..E.#","#...#.....#A#..#",
  "#####.###.#.##.#","#L....#...#....#","#.#####.#####D##",
  "#.#...A.....#..#","#.#.#######.#A.#","#...#.....#.#A.#",
  "###.#.###.#.##.#","#S..#..E..#..AL#","################" }
};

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
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "N");
    num_to_str(num, level); scat(buf, num);
    mini_text(24, 0, buf, C_TXT);
    scopy(buf, "L");
    num_to_str(num, ammo); scat(buf, num);
    mini_text(34, 0, buf, C_TXT);
    scopy(buf, "E");
    num_to_str(num, shield); scat(buf, num);
    mini_text(44, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(54, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "NV");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(48, 2, buf, C_TXT, 1);
    scopy(buf, "L");
    num_to_str(num, ammo); scat(buf, num);
    draw_text_xy(72, 2, buf, C_TXT, 1);
    scopy(buf, "E");
    num_to_str(num, shield); scat(buf, num);
    draw_text_xy(88, 2, buf, C_TXT, 1);
    scopy(buf, "VD");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(104, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_cell(int cx, int cy)
{
    unsigned char c = grid[cy * COLS + cx];
#ifdef SG6
    int ex = cx * 4, ey = 3 + cy * 3;
    rect_el(ex, ey, 4, 3, C_BG);
    if (c == '#') {
        rect_el(ex, ey, 4, 3, C_WALL);
    } else if (c == 'D') {
        rect_el(ex, ey, 4, 3, C_DOOR);
        rect_el(ex + 1, ey + 1, 2, 1, C_BG);
    } else if (c == 'X') {
        rect_el(ex, ey, 4, 3,
                (frame_no & 16) ? C_EXIT : C_ANDROID);
        sg_plot_el(ex + 1, ey + 1, C_BG);
        sg_plot_el(ex + 2, ey + 1, C_BG);
    } else if (c == 'L' || c == 'E') {
        rect_el(ex, ey, 4, 3, c == 'L' ? C_LASER : C_SHIELD);
        sg_plot_el(ex + 1, ey + 1, C_TXT);
        sg_plot_el(ex + 2, ey + 1, C_TXT);
    }
#else
    int x = cx * 8, y = FIELD_Y + cy * CELL_H;
    rect(x, y, 8, CELL_H, C_BG);
    if (c == '#') {
        rect(x, y, 8, CELL_H, C_WALL);
        rect(x + 1, y + 2, 6, 1, C_BG);
        rect(x + 1, y + 6, 6, 1, C_BG);
        rect(x + 1, y + 10, 6, 1, C_BG);
    } else if (c == 'D') {
        rect(x, y, 8, CELL_H, C_DOOR);
        rect(x + 2, y + 2, 4, 8, C_BG);
        rect(x + 3, y + 5, 2, 2, C_DOOR);
    } else if (c == 'X') {
        rect(x, y, 8, CELL_H,
             (frame_no & 16) ? C_EXIT : C_ANDROID);
        draw_text_xy(x + 2, y + 3, "X", C_BG, 1);
    } else if (c == 'L' || c == 'E') {
        rect(x, y, 8, CELL_H, c == 'L' ? C_LASER : C_SHIELD);
        rect(x + 1, y + 1, 1, 1, C_TXT);
        rect(x + 6, y + 1, 1, 1, C_TXT);
        rect(x + 1, y + 10, 1, 1, C_TXT);
        rect(x + 6, y + 10, 1, 1, C_TXT);
        draw_text_xy(x + 2, y + 3, c == 'L' ? "L" : "E",
                     C_TXT, 1);
    }
#endif
}

static void draw_player_at(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 1, (y >> 2) - 1, 3, 2, C_PLAYER);
    sg_plot_el(x >> 1, (y >> 2) + 1, C_PLAYER);
#else
    rect(x - 2, y - 5, 5, 3, C_PLAYER);        /* cabeca */
    rect(x - 1, y - 4, 1, 1, C_BG);
    rect(x + 1, y - 4, 1, 1, C_BG);
    rect(x - 3, y - 2, 7, 4, C_PLAYER);        /* tronco */
    rect(x - 3, y + 2, 2, 3, C_PLAYER);        /* pernas */
    rect(x + 1, y + 2, 2, 3, C_PLAYER);
    if (facing == 1) rect(x, y - 8, 1, 3, C_TXT);
    if (facing == 3) rect(x, y + 5, 1, 3, C_TXT);
    if (facing == 4) rect(x - 6, y - 1, 3, 1, C_TXT);
    if (facing == 2) rect(x + 4, y - 1, 3, 1, C_TXT);
#endif
}

static void draw_android_at(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 1, (y >> 2) - 1, 3, 2, C_ANDROID);
    sg_plot_el(x >> 1, (y >> 2) - 2, C_ANDROID);
    sg_plot_el(x >> 1, (y >> 2) + 1, C_ANDROID);
#else
    rect(x, y - 7, 1, 2, C_ANDROID);           /* antena */
    rect(x - 3, y - 5, 7, 4, C_ANDROID);       /* cabeca */
    rect(x - 2, y - 4, 1, 1, C_TXT);
    rect(x + 1, y - 4, 1, 1, C_TXT);
    rect(x - 2, y - 1, 5, 4, C_ANDROID);       /* tronco */
    rect(x - 1, y, 3, 2, C_TXT);
    rect(x - 3, y + 3, 2, 2, C_ANDROID);
    rect(x + 1, y + 3, 2, 2, C_ANDROID);
#endif
}

static void erase_area(int x, int y)
{
    int cx, cy;
    rect(x - 7, y - 8, 15, 17, C_BG);
    for (cy = (y - 8 - FIELD_Y) / CELL_H;
         cy <= (y + 8 - FIELD_Y) / CELL_H; cy++)
        for (cx = (x - 7) >> 3; cx <= (x + 7) >> 3; cx++)
            if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS
                && grid[cy * COLS + cx] != '.')
                draw_cell(cx, cy);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < n_androids; i++)
        if (aalive[i])
            draw_android_at(ax[i], ay[i]);
    if (bullet_active)
        rect(bullet_x - 1, bullet_y - 1, 3, 3, C_SHOT);
    for (i = 0; i < 2; i++)
        if (abullet_active[i])
            rect(abullet_x[i] - 1, abullet_y[i] - 1, 3, 3,
                 C_ASHOT);
    if (!(invuln > 0 && (frame_no & 4)))
        draw_player_at(px, py);
}

static void draw_entities_near(int x, int y)
{
    int i;
    for (i = 0; i < n_androids; i++)
        if (aalive[i]
            && ax[i] - x > -12 && ax[i] - x < 12
            && ay[i] - y > -14 && ay[i] - y < 14)
            draw_android_at(ax[i], ay[i]);
    if (px - x > -12 && px - x < 12
        && py - y > -14 && py - y < 14
        && !(invuln > 0 && (frame_no & 4)))
        draw_player_at(px, py);
}

static void draw_scene(void)
{
    int cx, cy;
    clear_screen();
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    draw_hud();
    draw_entities();
}

static void load_level(void)
{
    int cx, cy, i, m = ((level - 1) >> 1) & 1;
    int mirror = (level & 1) == 0;
    n_spawns = 0;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++) {
            char c = mazes[m][cy][mirror ? COLS - 1 - cx : cx];
            grid[cy * COLS + cx] = (unsigned char)c;
            if (c == 'S') {
                start_x = cx * 8 + 4;
                start_y = FIELD_Y + cy * CELL_H + 6;
                grid[cy * COLS + cx] = '.';
            } else if (c == 'X') {
                exit_cx = cx; exit_cy = cy;
            } else if (c == 'A') {
                if (n_spawns < MAX_AND) {
                    spawn_x[n_spawns] = cx * 8 + 4;
                    spawn_y[n_spawns] =
                        FIELD_Y + cy * CELL_H + 6;
                    n_spawns++;
                }
                grid[cy * COLS + cx] = '.';
            }
        }
    n_androids = 2 + level;
    if (n_androids > MAX_AND) n_androids = MAX_AND;
    if (n_androids > n_spawns) n_androids = n_spawns;
    for (i = 0; i < MAX_AND; i++) {
        ax[i] = spawn_x[i % n_spawns];
        ay[i] = spawn_y[i % n_spawns];
        aalive[i] = i < n_androids;
        acool[i] = 70 + i * 41;
    }
    px = start_x; py = start_y;
    facing = 1;
    ammo = 7;
    shield = 5;
    invuln = 0;
    bullet_active = 0;
    abullet_active[0] = 0;
    abullet_active[1] = 0;
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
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
    recharges = 0;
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
    draw_line(0, "ANDROIDS", C_TXT);
    draw_line(1, "ZX81 LABIRINTO", C_TXT);
#ifdef SG6
    draw_android_at(48, 70);
    draw_player_at(80, 70);
    draw_small_centered(24, "ACHE A SAIDA X");
    draw_small_centered(30, "H AJUDA");
    draw_small_centered(36, "M/FOGO COMECA");
#else
    draw_android_at(44, 84);
    draw_player_at(84, 84);
    rect(20, 104, 88, 4, C_WALL);
    rect(56, 104, 16, 4, C_DOOR);
    draw_small_centered(118, "ACHE A SAIDA X");
    draw_small_centered(130, "LASER 7 ESCUDO 5");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(146, buf);
    draw_small_centered(162, "H AJUDA");
    draw_small_centered(180, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "ACHE A SAIDA X");
    draw_small_centered(18, "LASER 7 TIROS");
    draw_small_centered(24, "ESCUDO 5 IMPACTOS");
    draw_small_centered(30, "L RECARREGA LASER");
    draw_small_centered(36, "E RECARREGA ESCUDO");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(2, "ATRAVESSE O LABIRINTO", C_TXT);
    draw_line(3, "E ACHE A SAIDA X", C_TXT);
    draw_line(4, "Q A O P OU 5 6 7 8", C_TXT);
    draw_line(5, "M OU ESPACO ATIRA", C_TXT);
    draw_line(6, "LASER: 7 TIROS", C_TXT);
    draw_line(7, "ESCUDO: 5 IMPACTOS", C_TXT);
    draw_line(8, "QUADRADO L RECARREGA", C_TXT);
    draw_line(9, "QUADRADO E RECARREGA", C_TXT);
    draw_line(10, "PORTA: SO VOCE PASSA", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(2, buf, C_TXT);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " ABAT ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(4, buf, C_TXT);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_level_msg(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(1, "SAIDA ACHADA!", C_TXT);
    scopy(buf, "NIVEL ");
    num_to_str(num, level); scat(buf, num);
    draw_line(3, buf, C_TXT);
    scopy(buf, "VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    draw_line(4, buf, C_TXT);
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(5, buf, C_TXT);
}

static unsigned char cell_at_px(int x, int y)
{
    int cx = x >> 3, cy = (y - FIELD_Y) / CELL_H;
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return '#';
    return grid[cy * COLS + cx];
}

static int can_stand(int x, int y, int is_player)
{
    int xs[2], ys[2], i, j;
    xs[0] = x - 2; xs[1] = x + 2;
    ys[0] = y - 3; ys[1] = y + 3;
    for (j = 0; j < 2; j++)
        for (i = 0; i < 2; i++) {
            unsigned char c = cell_at_px(xs[i], ys[j]);
            if (c == '#')
                return 0;
            if (c == 'D' && !is_player)
                return 0;
        }
    return 1;
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void hit_player(void)
{
    if (invuln > 0 || game_state != 2)
        return;
    shield--;
    hud_dirty = 1;
    if (shield > 0) {
        invuln = 60;
        sfx_bad();
        draw_scene();
        return;
    }
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3;
        mirror_score();
        draw_end();
        return;
    }
    load_level();               /* relanca: laser e escudo cheios */
}

static void complete_level(void)
{
    score += 250 + 50 * level;
    completed++;
    level++;
    mirror_score();
    game_state = 4;
    state_timer = 60;
    draw_level_msg();
    sfx_fanfare();
}

static void fire_bullet(void)
{
    if (bullet_active || ammo <= 0)
        return;
    ammo--;
    hud_dirty = 1;
    bullet_active = 1;
    bullet_dir = facing;
    bullet_x = px;
    bullet_y = py;
    if (facing == 1) bullet_y -= 7;
    if (facing == 3) bullet_y += 7;
    if (facing == 4) bullet_x -= 6;
    if (facing == 2) bullet_x += 6;
    shot_sfx(90);
}

static int los_clear(int x0, int y0, int x1, int y1)
{
    int steps = 16, i, x, y;
    for (i = 1; i < steps; i++) {
        x = x0 + (x1 - x0) * i / steps;
        y = y0 + (y1 - y0) * i / steps;
        if (cell_at_px(x, y) == '#'
            || cell_at_px(x, y) == 'D')
            return 0;
    }
    return 1;
}

static void android_shoot(int i)
{
    int s;
    for (s = 0; s < 2; s++)
        if (!abullet_active[s]) {
            int dx = px - ax[i], dy = py - ay[i];
            abullet_active[s] = 1;
            abullet_x[s] = ax[i];
            abullet_y[s] = ay[i];
            abullet_dx[s] = 0;
            abullet_dy[s] = 0;
            if (dx > 3) abullet_dx[s] = 2;
            else if (dx < -3) abullet_dx[s] = -2;
            else if (dy > 0) abullet_dy[s] = 2;
            else abullet_dy[s] = -2;
            if (abullet_dx[s] != 0 && dy > 3)
                abullet_dy[s] = 1;
            if (abullet_dx[s] != 0 && dy < -3)
                abullet_dy[s] = -1;
            shot_sfx(220);
            return;
        }
}

static void step_androids(void)
{
    int i, period = level >= 6 ? 2 : level >= 3 ? 3 : 4;
    for (i = 0; i < n_androids; i++) {
        int dx, dy, first, second, k, moved;
        if (!aalive[i])
            continue;
        if (acool[i] > 0)
            acool[i]--;
        dx = px - ax[i];
        dy = py - ay[i];
        if (acool[i] == 0
            && dx > -96 && dx < 96 && dy > -96 && dy < 96
            && los_clear(ax[i], ay[i], px, py)) {
            android_shoot(i);
            acool[i] = 100 - level * 6 + (rnd() & 31);
            if (acool[i] < 45) acool[i] = 45;
        }
        if (((frame_no + i) % period) != 0)
            continue;
        {
            int adx = dx >= 0 ? dx : -dx;
            int ady = dy >= 0 ? dy : -dy;
            if (adx >= ady) {
                first = dx >= 0 ? 1 : 3;
                second = dy >= 0 ? 2 : 0;
            } else {
                first = dy >= 0 ? 2 : 0;
                second = dx >= 0 ? 1 : 3;
            }
        }
        moved = 0;
        for (k = 0; k < 4 && !moved; k++) {
            int d = k == 0 ? first : k == 1 ? second
                : (first + k) & 3;
            int nx = ax[i];
            int ny = ay[i];
            if (d == 0) ny--;
            else if (d == 1) nx++;
            else if (d == 2) ny++;
            else nx--;
            if (can_stand(nx, ny, 0)) {
                int ox = ax[i], oy = ay[i];
                ax[i] = nx; ay[i] = ny;
                erase_area(ox, oy);
                moved = 1;
            }
        }
        if (moved) {
            draw_android_at(ax[i], ay[i]);
            draw_entities_near(ax[i], ay[i]);
        }
    }
}

static void step_bullets(void)
{
    int i, s, k;
    static const signed char bdx[5] = {0, 0, 3, 0, -3};
    static const signed char bdy[5] = {0, -3, 0, 3, 0};
    if (bullet_active) {
        for (k = 0; k < 2 && bullet_active; k++) {
            erase_area(bullet_x, bullet_y);
            bullet_x += bdx[bullet_dir];
            bullet_y += bdy[bullet_dir];
            if (cell_at_px(bullet_x, bullet_y) == '#') {
                bullet_active = 0;
                break;
            }
            for (i = 0; i < n_androids; i++)
                if (aalive[i]
                    && bullet_x - ax[i] > -5
                    && bullet_x - ax[i] < 5
                    && bullet_y - ay[i] > -6
                    && bullet_y - ay[i] < 6) {
                    aalive[i] = 0;
                    kills++;
                    score += 100;
                    mirror_score();
                    hud_dirty = 1;
                    bullet_active = 0;
                    erase_area(ax[i], ay[i]);
                    sfx_enc();
                    break;
                }
        }
        if (bullet_active)
            rect(bullet_x - 1, bullet_y - 1, 3, 3, C_SHOT);
        draw_entities_near(bullet_x, bullet_y);
    }
    for (s = 0; s < 2; s++) {
        if (!abullet_active[s])
            continue;
        erase_area(abullet_x[s], abullet_y[s]);
        abullet_x[s] += abullet_dx[s];
        abullet_y[s] += abullet_dy[s];
        if (cell_at_px(abullet_x[s], abullet_y[s]) == '#'
            || cell_at_px(abullet_x[s], abullet_y[s]) == 'D') {
            abullet_active[s] = 0;
        } else if (abullet_x[s] - px > -4
                   && abullet_x[s] - px < 4
                   && abullet_y[s] - py > -5
                   && abullet_y[s] - py < 5) {
            abullet_active[s] = 0;
            hit_player();
            return;
        }
        if (abullet_active[s])
            rect(abullet_x[s] - 1, abullet_y[s] - 1, 3, 3,
                 C_ASHOT);
        draw_entities_near(abullet_x[s], abullet_y[s]);
    }
}

static void step_game(int input, int fire_edge)
{
    int dir = 0, nx, ny, cx, cy;
    static const signed char dx[5] = {0, 0, 1, 0, -1};
    static const signed char dy[5] = {0, -1, 0, 1, 0};
    frame_no++;
    if (invuln > 0) {
        invuln--;
        if ((invuln & 3) == 0) {
            erase_area(px, py);
            draw_entities_near(px, py);
        }
    }
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if ((frame_no & 31) == 0) {
        draw_cell(exit_cx, exit_cy);
        draw_entities();
    }
    if (input & MOVE_UP) dir = 1;
    else if (input & MOVE_DOWN) dir = 3;
    else if (input & MOVE_LEFT) dir = 4;
    else if (input & MOVE_RIGHT) dir = 2;
    if (dir != 0) {
        facing = dir;
        nx = px + dx[dir];
        ny = py + dy[dir];
        {
            int ox = px, oy = py;
            if (can_stand(nx, ny, 1)) {
                px = nx; py = ny;
            }
            erase_area(ox, oy);
        }
        draw_entities_near(px, py);
    }
    if (fire_edge)
        fire_bullet();
    step_bullets();
    if (game_state != 2)
        return;
    step_androids();
    /* contato com androide */
    {
        int i;
        for (i = 0; i < n_androids; i++)
            if (aalive[i]
                && px - ax[i] > -6 && px - ax[i] < 6
                && py - ay[i] > -7 && py - ay[i] < 7) {
                hit_player();
                return;
            }
    }
    /* recargas e saida pela celula do centro */
    cx = px >> 3;
    cy = (py - FIELD_Y) / CELL_H;
    if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS) {
        unsigned char c = grid[cy * COLS + cx];
        if (c == 'L' && ammo < 7) {
            ammo = 7;
            grid[cy * COLS + cx] = '.';
            recharges++;
            score += 10;
            mirror_score();
            hud_dirty = 1;
            draw_cell(cx, cy);
            draw_entities();
            sfx_ok();
        } else if (c == 'E' && shield < 5) {
            shield = 5;
            grid[cy * COLS + cx] = '.';
            recharges++;
            score += 10;
            mirror_score();
            hud_dirty = 1;
            draw_cell(cx, cy);
            draw_entities();
            sfx_ok();
        } else if (c == 'X') {
            complete_level();
            return;
        }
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
    px = 84; py = 174; facing = 1;
    ammo = 7; shield = 5; invuln = 0;
    kills = 0; deaths = 0; completed = 0; recharges = 0;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    bullet_active = 0;
    abullet_active[0] = 0; abullet_active[1] = 0;
    n_androids = 0; n_spawns = 0;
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
                step_game(input, fire_edge);
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
