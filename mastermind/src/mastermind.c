/*
 * MASTERMIND MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * PENDENCIA DECLARADA: a busca em descricoes publicas nao
 * estava disponivel nesta sessao (ferramenta de busca
 * falhou nas tentativas), entao a edicao do Mastermind no
 * Sinclair ZX81 e as regras de uma edicao especifica NAO
 * puderam ser confirmadas; confirmar antes de publicar.
 * O jogo implementa as regras classicas e universais do
 * Mastermind (senha de cores): codigo secreto de 4 pinos
 * entre 6 cores, com repeticao; 10 tentativas; pino
 * "preto" por cor certa no lugar certo e pino "branco"
 * por cor certa no lugar errado, sem duplicar contagem;
 * 4 pretos vencem, esgotar as tentativas perde e revela
 * o codigo. Recriacao 100% original: desenhos, sons e
 * textos criados para o MC-1000; nenhuma ROM foi baixada
 * e nenhum codigo ou arte de qualquer edicao foi copiado.
 * Adaptacoes declaradas no README: pontos, rodadas sem
 * fim com recorde, pausa e suporte a joystick.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 20 do conjunto ZX 81 - MC 1000. Motor no padrao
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
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_FRAME  2
#define C_TXT2     1
#define C_ACCENT    3
#define C_CELL    2
#define C_GOOD    0
#define C_BAD     3
#define C_CURSOR  3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_FRAME  0
#define C_TXT2     0
#define C_ACCENT    0
#define C_CELL    1
#define C_GOOD    0
#define C_BAD     1
#define C_CURSOR  0
#define BG_BYTE   0xFF
#else
#define C_BG      0
#define C_TXT     1
#define C_FRAME  2
#define C_TXT2     1
#define C_ACCENT    3
#define C_CELL    2
#define C_GOOD    1
#define C_BAD     3
#define C_CURSOR  3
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
    return row * 6 + 1;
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
    if (!control_joystick_mode) {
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
    }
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
 * Mastermind (senha de cores): o computador sorteia um
 * codigo secreto de 4 pinos entre 6 cores (1 a 6), com
 * repeticao permitida. O jogador tem 10 tentativas; a
 * cada palpite confirmado recebe pinos de retorno: um
 * pino "preto" para cada cor certa no lugar certo e um
 * pino "branco" para cada cor certa no lugar errado
 * (contagem sem duplicar: cada pino do codigo conta uma
 * vez so). Quatro pretos vencem a rodada; esgotar as 10
 * tentativas perde e o codigo e revelado. Pontos: cada
 * palpite vale 10 por preto e 5 por branco; vencer da
 * bonus de 50 + 10 por tentativa que sobrou. Rodadas sem
 * fim, placar acumulado, vitorias/derrotas e recorde.
 * Teclado: 1-6 poem a cor, DEL apaga, ENTER confirma.
 * Joystick: cursor sobre a paleta (6 cores, DEL e OK) e
 * fogo escolhe. Quem comeca escolhe o dispositivo. */
#define MAXTRY 10
#ifdef SG6
#define PAL_COLS 8
#else
#define PAL_COLS 4
#endif

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim da rodada */
int score, hi_score, round_no, wins, losses;
int attempts, cursor, cur_len, last_black, last_white;
int secret[4], guess[4];
int hist_guess[40], hist_black[10], hist_white[10];
int paused, message_code, last_won, games;
static int hud_dirty;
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
    ld bc, 63
    ld (hl), 0
    ldir
    pop hl
    pop de
    pop bc
#endasm
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 1, buf, C_TXT);
    scopy(buf, "R");
    num_to_str(num, round_no); scat(buf, num);
    mini_text(26, 1, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, wins); scat(buf, num);
    scat(buf, "D");
    num_to_str(num, losses); scat(buf, num);
    mini_text(42, 1, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "ROD ");
    num_to_str(num, round_no); scat(buf, num);
    draw_text_xy(52, 2, buf, C_TXT, 1);
    scopy(buf, "V");
    num_to_str(num, wins); scat(buf, num);
    scat(buf, " D");
    num_to_str(num, losses); scat(buf, num);
    draw_text_xy(96, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* pino de cor 1..6 em coordenadas logicas 128x192, 12x12.
 * CG6/SG6 so tem 4 cores de pino + fundo, entao as cores
 * 4-6 levam padrao (moldura/centro) e TODAS levam o numero
 * impresso: a identidade e o numero, a cor ajuda. Na mono
 * fiel, pino branco de moldura preta com o numero. */
static void draw_peg(int x, int y, int color)
{
    char s[2];
#ifdef SG6
    /* SG6: x,y em elementos; pino = bloco solido 6x3 na cor
     * (5 e 6 bipartidos); o numero vai na paleta */
    {
        unsigned char c1, c2;
        if (color == 1)      { c1 = 1; c2 = 1; }
        else if (color == 2) { c1 = 2; c2 = 2; }
        else if (color == 3) { c1 = 3; c2 = 3; }
        else if (color == 4) { c1 = 0; c2 = 0; }
        else if (color == 5) { c1 = 1; c2 = 2; }
        else                 { c1 = 3; c2 = 1; }
        rect_el(x, y, 6, 3, c1);
        if (c2 != c1)
            rect_el(x + 3, y, 3, 3, c2);
        return;
    }
#endif
    unsigned char main_c, inner_c, num_c;
    s[0] = (char)('0' + color);
    s[1] = 0;
#if defined(MONO)
    main_c = C_BG; inner_c = C_BG; num_c = C_TXT;
    rect(x, y, 12, 12, C_TXT);
    rect(x + 1, y + 1, 10, 10, main_c);
#else
    if (color == 1)      { main_c = 1; inner_c = 1; num_c = 2; }
    else if (color == 2) { main_c = 2; inner_c = 2; num_c = 1; }
    else if (color == 3) { main_c = 3; inner_c = 3; num_c = 1; }
    else if (color == 4) { main_c = 0; inner_c = 0; num_c = 1; }
    else if (color == 5) { main_c = 1; inner_c = 2; num_c = 3; }
    else                 { main_c = 3; inner_c = 1; num_c = 2; }
    if (color == 4) {
        rect(x, y, 12, 12, 1);          /* moldura amarela */
        rect(x + 2, y + 2, 8, 8, 0);    /* miolo verde */
    } else {
        rect(x, y, 12, 12, main_c);
        if (inner_c != main_c)
            rect(x + 3, y + 3, 6, 6, inner_c);
    }
#endif
    draw_text_xy(x + 4, y + 3, s, num_c, 1);
}

static void draw_empty_slot(int x, int y, int current)
{
#ifdef SG6
    rect_el(x, y, 7, 3, C_BG);
    rect_el(x, y + 2, 6, 1, current ? C_CURSOR : C_FRAME);
#else
    rect(x, y, 12, 12, C_BG);
    rect(x, y, 12, 1, current ? C_CURSOR : C_FRAME);
    rect(x, y + 11, 12, 1, current ? C_CURSOR : C_FRAME);
    rect(x, y, 1, 12, current ? C_CURSOR : C_FRAME);
    rect(x + 11, y, 1, 12, current ? C_CURSOR : C_FRAME);
#endif
}

/* pino de retorno: kind 2=preto(lugar) 1=branco(cor) 0=vazio */
static void draw_feedback_peg(int x, int y, int kind)
{
#ifdef SG6
    if (kind == 2)
        rect_el(x, y, 4, 1, 2);
    else if (kind == 1) {
        rect_el(x, y, 4, 1, 1);
        sg_plot_el(x + 1, y, C_BG);
        sg_plot_el(x + 2, y, C_BG);
    } else
        sg_plot_el(x + 1, y, C_FRAME);
#elif defined(MONO)
    if (kind == 2)
        rect(x, y, 6, 6, C_TXT);
    else if (kind == 1) {
        rect(x, y, 6, 6, C_TXT);
        rect(x + 1, y + 1, 4, 4, C_BG);
    } else
        rect(x + 2, y + 2, 2, 2, C_TXT);
#else
    if (kind == 2)
        rect(x, y, 6, 6, 2);            /* azul = preto */
    else if (kind == 1) {
        rect(x, y, 6, 6, 1);            /* amarelo vazado */
        rect(x + 2, y + 2, 2, 2, C_BG);
    } else
        rect(x + 2, y + 2, 2, 2, C_FRAME);
#endif
}

static const char *message_text(void)
{
    if (message_code == 1) return "FALTAM PINOS";
    if (message_code == 2) return "PALPITE OK";
    if (message_code == 3) return "CODIGO CHEIO";
    return "MONTE O CODIGO";
}

static void draw_row(int r)
{
    int i, y;
    char s[3];
    s[0] = (char)('0' + (r + 1) / 10);
    s[1] = (char)('0' + (r + 1) % 10);
    s[2] = 0;
#ifdef SG6
    y = 6 + r * 3;
    rect_el(0, y, 6, 3, C_BG);
    rect_el(2, y, 2, 3, r == attempts ? C_CURSOR : C_FRAME);
    for (i = 0; i < 4; i++) {
        int x = 9 + i * 9;
        if (r < attempts)
            draw_peg(x, y, hist_guess[r * 4 + i]);
        else if (r == attempts && game_state == 2) {
            if (i < cur_len)
                draw_peg(x, y, guess[i]);
            else
                draw_empty_slot(x, y, i == cur_len);
        } else
            draw_empty_slot(x, y, 0);
    }
    for (i = 0; i < 4; i++) {
        int kind = 0;
        if (r < attempts) {
            if (i < hist_black[r])
                kind = 2;
            else if (i < hist_black[r] + hist_white[r])
                kind = 1;
        }
        draw_feedback_peg(47 + (i & 1) * 7,
                          y + (i >> 1) * 2, kind);
    }
#else
    y = 14 + r * 13;
    draw_text_xy(2, y + 3, s,
                 r == attempts ? C_CURSOR : C_TXT, 1);
    for (i = 0; i < 4; i++) {
        int x = 18 + i * 16;
        if (r < attempts)
            draw_peg(x, y, hist_guess[r * 4 + i]);
        else if (r == attempts && game_state == 2) {
            if (i < cur_len)
                draw_peg(x, y, guess[i]);
            else
                draw_empty_slot(x, y, i == cur_len);
        } else
            draw_empty_slot(x, y, 0);
    }
    for (i = 0; i < 4; i++) {
        int kind = 0;
        if (r < attempts) {
            if (i < hist_black[r])
                kind = 2;
            else if (i < hist_black[r] + hist_white[r])
                kind = 1;
        }
        draw_feedback_peg(90 + (i & 1) * 9,
                          y + (i >> 1) * 7, kind);
    }
#endif
}

static void draw_board(void)
{
    int r;
    for (r = 0; r < MAXTRY; r++)
        draw_row(r);
}

/* paleta: celulas 0-5 cores, 6=DEL, 7=OK (grade 4x2;
 * no SG6, uma fileira de 8) */
static void draw_palette_cell(int idx)
{
#ifdef SG6
    int x = 1 + idx * 8;
    char s[2];
    rect_el(x - 1, 39, 8, 7, C_BG);
    if (idx < 6) {
        draw_peg(x, 39, idx + 1);
        s[0] = (char)('1' + idx);
        s[1] = 0;
        mini_text(x + 1, 42, s, C_TXT);
    } else
        mini_text(x, 39, idx == 6 ? "DEL" : "OK", C_TXT);
    if (control_joystick_mode && cursor == idx)
        rect_el(x, 45, 6, 1, C_CURSOR);
#else
    int x = 22 + (idx & 3) * 26;
    int y = 156 + (idx >> 2) * 16;
    rect(x - 2, y - 2, 16, 16, C_BG);
    if (idx < 6) {
        draw_peg(x, y, idx + 1);
    } else {
        draw_text_xy(x, y + 3, idx == 6 ? "DEL" : "OK",
                     C_TXT, 1);
    }
    if (control_joystick_mode && cursor == idx)
        rect(x - 2, y + 13, 16, 2, C_CURSOR);
#endif
}

static void draw_palette(void)
{
    int i;
    for (i = 0; i < 8; i++)
        draw_palette_cell(i);
}

static void draw_message(void)
{
#ifdef SG6
    rect_el(0, 36, 64, 3, C_BG);
    mini_text((64 - slen(message_text()) * 4) / 2, 36,
              message_text(), C_TXT);
#else
    rect(0, 144, 128, 9, C_BG);
    draw_small_centered(145, message_text());
#endif
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_board();
    draw_message();
    draw_palette();
}

static void start_round(void)
{
    int i;
    for (i = 0; i < 4; i++)
        secret[i] = (int)(rnd() % 6) + 1;
    for (i = 0; i < 40; i++)
        hist_guess[i] = 0;
    for (i = 0; i < 10; i++) {
        hist_black[i] = 0;
        hist_white[i] = 0;
    }
    attempts = 0;
    cur_len = 0;
    last_black = 0;
    last_white = 0;
    cursor = 0;
    paused = 0;
    message_code = 0;
    game_state = 2;
    draw_scene();
}

static void setup_game(void)
{
    score = 0;
    round_no = 1;
    wins = 0;
    losses = 0;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    mirror_score();
    start_round();
    sfx_enc();
}

static void draw_secret_row(int y)
{
    int i;
#ifdef SG6
    for (i = 0; i < 4; i++)
        draw_peg(15 + i * 9, y, secret[i]);
#else
    for (i = 0; i < 4; i++)
        draw_peg(34 + i * 16, y, secret[i]);
#endif
}

static void end_round(int won)
{
    last_won = won;
    game_state = 3;
    if (won) {
        wins++;
        score += 50 + 10 * (MAXTRY - attempts);
        mirror_score();
        draw_scene();
        sfx_fanfare();
    } else {
        losses++;
        mirror_score();
        draw_scene();
        sfx_doom();
    }
#ifdef SG6
    rect_el(4, 17, 56, 15, C_BG);
    draw_small_centered(18, won ? "CODIGO ABERTO!" : "SEM TENTATIVAS");
    draw_secret_row(25);
    mini_text(4, 29, "M FOGO PROXIMA", C_TXT);
#else
    rect(10, 66, 108, 48, C_BG);
    draw_line(4, won ? "CODIGO ABERTO!" : "SEM TENTATIVAS",
              C_TXT);
    draw_secret_row(88);
    draw_small_centered(104, "M/ESPACO/FOGO PROXIMA");
#endif
    draw_hud();
}

static void put_color(int color)
{
    if (game_state != 2 || color < 1 || color > 6)
        return;
    if (cur_len >= 4) {
        message_code = 3;
        draw_message();
        sfx_bad();
        return;
    }
    guess[cur_len] = color;
    cur_len++;
    message_code = 0;
    draw_row(attempts);
    draw_message();
    sfx_ok();
}

static void delete_last(void)
{
    if (game_state != 2 || cur_len <= 0)
        return;
    cur_len--;
    message_code = 0;
    draw_row(attempts);
    draw_message();
    sfx_bad();
}

static void confirm_guess(void)
{
    int i, j, black = 0, white = 0;
    int used_s[4], used_g[4];
    if (game_state != 2)
        return;
    if (cur_len < 4) {
        message_code = 1;
        draw_message();
        sfx_bad();
        return;
    }
    for (i = 0; i < 4; i++) {
        used_s[i] = 0;
        used_g[i] = 0;
    }
    for (i = 0; i < 4; i++)
        if (guess[i] == secret[i]) {
            black++;
            used_s[i] = 1;
            used_g[i] = 1;
        }
    for (i = 0; i < 4; i++) {
        if (used_g[i])
            continue;
        for (j = 0; j < 4; j++) {
            if (used_s[j])
                continue;
            if (guess[i] == secret[j]) {
                white++;
                used_s[j] = 1;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++)
        hist_guess[attempts * 4 + i] = guess[i];
    hist_black[attempts] = black;
    hist_white[attempts] = white;
    last_black = black;
    last_white = white;
    attempts++;
    cur_len = 0;
    score += 10 * black + 5 * white;
    message_code = 2;
    mirror_score();
    draw_row(attempts - 1);
    if (attempts < MAXTRY)
        draw_row(attempts);
    draw_message();
    draw_hud();
    if (black == 4)
        end_round(1);
    else if (attempts >= MAXTRY)
        end_round(0);
    else
        sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "MASTERMIND", C_TXT);
#ifdef SG6
    for (i = 0; i < 6; i++)
        draw_peg(8 + i * 8, 9, i + 1);
    draw_small_centered(15, "ZX81");
    draw_small_centered(21, "CODIGO DE 4");
    draw_small_centered(27, "10 TENTATIVAS");
    draw_small_centered(35, "H AJUDA");
    draw_small_centered(41, "M/FOGO COMECA");
#else
    for (i = 0; i < 6; i++)
        draw_peg(16 + i * 16, 34, i + 1);
    draw_line(3, "ZX81", C_TXT);
    draw_small_centered(86, "DESCUBRA O CODIGO");
    draw_small_centered(98, "4 PINOS 6 CORES");
    draw_small_centered(110, "10 TENTATIVAS");
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(130, buf);
    draw_small_centered(150, "H AJUDA");
    draw_small_centered(168, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(10, "CODIGO DE 4");
    draw_small_centered(15, "CORES 1 A 6");
    draw_small_centered(20, "REPETICAO VALE");
    draw_small_centered(25, "AZUL: NO LUGAR");
    draw_small_centered(30, "AMAR: SO A COR");
    draw_small_centered(35, "1-6 POE COR");
    draw_small_centered(40, "ENTER CONFIRMA");
    draw_small_centered(45, "M OU FOGO VOLTA");
#else
    draw_line(2, "CODIGO DE 4", C_TXT);
    draw_line(3, "CORES 1 A 6", C_TXT);
    draw_line(4, "REPETICAO VALE", C_TXT);
    draw_line(5, "10 TENTATIVAS", C_TXT);
#ifdef MONO
    draw_line(6, "PRETO: NO LUGAR", C_TXT);
    draw_line(7, "BRANCO: SO A COR", C_TXT);
#else
    draw_line(6, "AZUL: NO LUGAR", C_TXT);
    draw_line(7, "AMARELO: SO A COR", C_TXT);
#endif
    draw_line(8, "1-6 POE A COR", C_TXT);
    draw_line(9, "ENTER CONFIRMA", C_TXT);
    draw_line(10, "DEL APAGA P PAUSA", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
#endif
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
    int prev_fire = 0, prev_input = 0, hold_frames = 0;
    score = 0; hi_score = 0; round_no = 1;
    wins = 0; losses = 0; attempts = 0; cursor = 0;
    cur_len = 0; last_black = 0; last_white = 0;
    paused = 0; message_code = 0;
    last_won = 0; games = 0;
    hud_dirty = 0;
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
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if (ev_char == '9') {
                    round_no++;
                    start_round();
                }
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                round_no++;
                start_round();
            }
            if (ev_char == '0') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'P' && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    rect(34, 76, 60, 16, C_BG);
                    draw_small_centered(82, "PAUSA");
#else
                    rect_el(22, 24, 20, 6, C_BG);
                    draw_small_centered(24, "PAUSA");
#endif
                } else
                    draw_scene();
            } else if (ev_char == '0' && !control_joystick_mode) {
                game_state = 0;
                draw_title();
            } else if (!paused) {
                if (control_joystick_mode) {
                    int dirs = input & (MOVE_UP | MOVE_DOWN
                                        | MOVE_LEFT | MOVE_RIGHT);
                    int new_dirs = dirs & ~prev_input;
                    int move = 0;
                    if (dirs == 0)
                        hold_frames = 0;
                    else
                        hold_frames++;
                    if (new_dirs)
                        move = new_dirs;
                    else if (hold_frames > 14
                             && (hold_frames & 7) == 0)
                        move = dirs;
                    if (move) {
                        int old = cursor;
                        if (move & MOVE_RIGHT)
                            cursor = cursor % PAL_COLS
                                == PAL_COLS - 1
                                ? cursor - (PAL_COLS - 1)
                                : cursor + 1;
                        else if (move & MOVE_LEFT)
                            cursor = cursor % PAL_COLS == 0
                                ? cursor + (PAL_COLS - 1)
                                : cursor - 1;
                        else if (move & MOVE_DOWN)
                            cursor = cursor + PAL_COLS > 7
                                ? cursor
                                : cursor + PAL_COLS;
                        else if (move & MOVE_UP)
                            cursor = cursor - PAL_COLS < 0
                                ? cursor
                                : cursor - PAL_COLS;
                        if (cursor > 7) cursor = 7;
                        if (cursor < 0) cursor = 0;
                        draw_palette_cell(old);
                        draw_palette_cell(cursor);
                    }
                    if (fire_edge) {
                        if (cursor < 6)
                            put_color(cursor + 1);
                        else if (cursor == 6)
                            delete_last();
                        else
                            confirm_guess();
                    }
                    prev_input = dirs;
                } else {
                    if (ev_char >= '1' && ev_char <= '6')
                        put_color(ev_char - '0');
                    else if (ev_char == ']')
                        delete_last();
                    else if (ev_char == '[')
                        confirm_guess();
                }
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
