/*
 * BOUNCING BERT ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -----------------------------------------------------
 * Troca declarada: o titulo pedido para esta vaga da
 * sequencia 33 era Farmer Jack, mas ele nao e ZX81: as
 * descricoes publicas mostram a trilogia Farmer Jack
 * (Bob Smith / Cronosoft, 2006-2008) so para ZX Spectrum
 * 48K/128K, sem edicao ZX81 confirmavel. O substituto e
 * Bouncing Bert (Software Farm, ZX81 16K, 1985), ainda
 * nao convertido e confirmado em descricoes publicas
 * (resenha da epoca reproduzida no Spectrum Computing e
 * lista de jogos ZX81): Bert, personagem grande que anda
 * para frente e para tras e pula, deve ir de plataforma
 * em plataforma coletar tres chaves e devolve-las ao
 * inicio; ervas daninhas e caveiras mortais sao os
 * perigos; tudo em escala grande, so uma parte do cenario
 * aparece na tela de cada vez. Recriacao original,
 * escrita do zero em C (z88dk, alvo +mc1000), a partir
 * dessas regras publicas. Nenhuma ROM foi baixada e
 * nenhum codigo, desenho ou som do original foi copiado;
 * desenhos e sons sao originais. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 33 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so o que se move e
 * redesenhado; a camera redesenha a cena ao rolar),
 * quem comeca escolhe teclado/joystick (Q e o baixo do
 * joystick 1). Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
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
 * Bouncing Bert (Software Farm, ZX81 16K, 1985): Bert
 * grande anda e pula de plataforma em plataforma, coleta
 * tres chaves (uma de cada vez) e devolve cada uma ao
 * inicio; ervas daninhas e caveiras matam; cenario maior
 * que a tela, camera segue Bert. */
#define WORLD_W 400
#define BERT_W 10
#define BERT_H 14
#define NPLAT 16
#define NKEYS 3
#define NSKULL 2
#define NWEED 5
static const int plat_x[NPLAT] = {0,84,158,232,306,30,86,142,196,252,306,352,58,150,238,330};
static const int plat_y[NPLAT] = {168,168,168,168,168,140,116,140,112,140,112,140,88,84,84,84};
static const int plat_w[NPLAT] = {70,60,60,60,94,36,36,36,36,36,36,40,32,32,32,32};
static const int key_home_x[NKEYS] = {70,162,342};
static const int key_home_y[NKEYS] = {78,74,74};
static const int weed_x[NWEED] = {104,262,160,318,44};
static const int weed_y[NWEED] = {160,160,132,104,132};
int game_state;
int level, score, hi_score, lives;
int px, py, vy, camx, facing, on_ground;
int keys_done, carrying, carry_idx;
int deaths, jumps, pickups, deposits, games;
int paused, frame_no, state_timer, invuln;
int key_taken[NKEYS];
int skull_x[NSKULL], skull_y[NSKULL], skull_vx[NSKULL];
int skull_lo[NSKULL], skull_hi[NSKULL];
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int jump_held_prev, weed_count, skull_tick;
static unsigned int rng_state;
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
static void draw_hud(void){char buf[40],num[10];
#ifdef SG6
 rect_el(0,0,64,4,C_BG);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);mini_text(1,1,buf,C_TXT);
 scopy(buf,"V");num_to_str(num,lives);scat(buf,num);mini_text(26,1,buf,C_TXT);
 scopy(buf,"C");num_to_str(num,keys_done);scat(buf,num);scat(buf,"/3");mini_text(38,1,buf,C_TXT);
 scopy(buf,"N");num_to_str(num,level);scat(buf,num);mini_text(54,1,buf,C_TXT);
#else
 rect(0,0,128,14,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);draw_text_xy(2,2,buf,C_TXT,1);
 scopy(buf,"VIDAS ");num_to_str(num,lives);scat(buf,num);draw_text_xy(52,2,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);draw_text_xy(94,2,buf,C_TXT,1);
 scopy(buf,"CHAVES ");num_to_str(num,keys_done);scat(buf,num);scat(buf,"/3");
 if(carrying)scat(buf," LEVANDO 1");
 draw_text_xy(2,9,buf,C_TXT,1);
#endif
 hud_dirty=0;}
static void draw_platforms(void){int i,sx,w;
 for(i=0;i<NPLAT;i++){sx=plat_x[i]-camx;w=plat_w[i];
  if(sx+w<0||sx>=128)continue;
  if(sx<0){w+=sx;sx=0;} if(sx+w>128)w=128-sx;
  rect(sx,plat_y[i],w,4,C_WALL);
#ifndef SG6
  rect(sx,plat_y[i]+4,w,2,C_GHOST);
#endif
 }
 sx=4-camx;
 if(sx>=0&&sx<120){rect(sx,140,2,28,C_TXT);rect(sx+2,140,8,6,C_GHOST);}}
static void draw_key_at(int wx,int wy){int sx=wx-camx;if(sx<-8||sx>=128)return;
#ifdef SG6
 rect(sx,wy,8,8,C_TXT);
#else
 rect(sx,wy,4,4,C_TXT);rect(sx+1,wy+1,2,2,C_BG);
 rect(sx+4,wy+1,6,2,C_TXT);rect(sx+8,wy+3,2,3,C_TXT);rect(sx+5,wy+3,2,2,C_TXT);
#endif
}
static void draw_keys(void){int i;for(i=0;i<NKEYS;i++)if(!key_taken[i])draw_key_at(key_home_x[i],key_home_y[i]);}
static void draw_weeds(void){int i,sx;for(i=0;i<weed_count;i++){sx=weed_x[i]-camx;if(sx<-8||sx>=128)continue;
#ifdef SG6
 rect(sx,weed_y[i],8,8,C_GHOST);
#else
 rect(sx+3,weed_y[i],2,8,C_WALL);rect(sx,weed_y[i]+2,2,6,C_WALL);
 rect(sx+6,weed_y[i]+2,2,6,C_WALL);rect(sx+2,weed_y[i]-2,4,3,C_GHOST);
#endif
}}
static void draw_skull(int i){int sx=skull_x[i]-camx;if(sx<-10||sx>=128)return;
#ifdef SG6
 rect(sx,skull_y[i],8,8,C_TXT);
#else
 rect(sx+1,skull_y[i],8,7,C_TXT);rect(sx+3,skull_y[i]+7,4,3,C_TXT);
 rect(sx+2,skull_y[i]+3,2,2,C_BG);rect(sx+6,skull_y[i]+3,2,2,C_BG);
#endif
}
static void draw_skulls(void){int i;for(i=0;i<NSKULL;i++)draw_skull(i);}
static void draw_bert(void){int sx=px-camx;
 if(invuln>0&&(frame_no&4))return;
#ifdef SG6
 rect(sx,py,BERT_W,BERT_H,C_PLAYER);
#else
 rect(sx+2,py,6,5,C_TXT);
 if(facing>0)rect(sx+6,py+2,2,2,C_BG);else rect(sx+2,py+2,2,2,C_BG);
 rect(sx+1,py+5,8,5,C_GHOST);
 if(carrying)rect(sx+8,py+6,4,2,C_TXT);
 if(!on_ground){rect(sx+1,py+10,3,4,C_GHOST);rect(sx+6,py+10,3,4,C_GHOST);}
 else if(frame_no&8){rect(sx,py+10,3,4,C_GHOST);rect(sx+7,py+10,3,4,C_GHOST);}
 else{rect(sx+2,py+10,3,4,C_GHOST);rect(sx+5,py+10,3,4,C_GHOST);}
#endif
}
static const char*msg_text(int code){
 if(code==1)return "CHAVE! LEVE AO INICIO";
 if(code==2)return "CHAVE ENTREGUE!";
 if(code==3)return "AI! CUIDADO";
 if(code==4)return "ULTIMA CHAVE!";
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,44,64,4,C_BG);if(msg_code)mini_centered(44,msg_text(msg_code));
#else
 rect(0,182,128,10,C_BG);if(msg_code)draw_small_centered(184,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){msg_code=code;msg_timer=frames;}
static void draw_scene(void){clear_screen();draw_hud();
#ifndef SG6
 rect(0,16,128,1,C_TXT);
#endif
 draw_platforms();draw_keys();draw_weeds();draw_skulls();draw_bert();
 msg_drawn=-1;draw_msg();}
static void setup_level(int lv){int i;level=lv;
 px=14;py=168-BERT_H;vy=0;camx=0;facing=1;on_ground=1;
 keys_done=0;carrying=0;carry_idx=-1;
 for(i=0;i<NKEYS;i++)key_taken[i]=0;
 skull_x[0]=176;skull_y[0]=158;skull_lo[0]=162;skull_hi[0]=206;
 skull_x[1]=330;skull_y[1]=158;skull_lo[1]=310;skull_hi[1]=378;
 for(i=0;i<NSKULL;i++)skull_vx[i]=1;
 weed_count=2+lv;if(weed_count>NWEED)weed_count=NWEED;
 invuln=30;frame_no=0;paused=0;jump_held_prev=0;skull_tick=0;
 msg_code=0;msg_timer=0;hud_dirty=1;}
static void setup_game(void){score=0;lives=3;
 deaths=0;jumps=0;pickups=0;deposits=0;games++;
 rng_state=0xACE1U+(unsigned int)ticks+(unsigned int)games*977U;
 setup_level(1);mirror_score();game_state=2;draw_scene();sfx_enc();}
static void draw_title(void){char buf[40],num[10];
 setup_level(1);px=52;camx=0;clear_screen();
#ifdef SG6
 draw_small_centered(1,"BOUNCING BERT");
#else
 draw_line(0,"BOUNCING BERT",C_TXT);
#endif
 draw_platforms();draw_keys();draw_weeds();draw_skulls();draw_bert();
#ifdef SG6
 mini_centered(14,"M FOGO H AJUDA");
#else
 scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
 draw_small_centered(118,buf);
 draw_small_centered(132,"M OU FOGO COMECA  H AJUDA");
#endif
}
static void draw_help(void){clear_screen();draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(12,"PEGUE 3 CHAVES");
 draw_small_centered(19,"UMA DE CADA VEZ");
 draw_small_centered(26,"DEVOLVA AO INICIO");
 draw_small_centered(33,"ERVA E CAVEIRA MATAM");
 draw_small_centered(40,"M FOGO VOLTA");
#else
 draw_small_centered(40,"BERT PULA DE PLATAFORMA");
 draw_small_centered(54,"EM PLATAFORMA E COLETA");
 draw_small_centered(68,"AS 3 CHAVES, UMA POR VEZ");
 draw_small_centered(82,"DEVOLVA CADA UMA AO INICIO");
 draw_small_centered(96,"ERVAS E CAVEIRAS MATAM");
 draw_small_centered(110,"5 8 ANDA  7 OU M PULA");
 draw_small_centered(124,"ENTER PAUSA  T TITULO");
#endif
}
static void draw_num_line(int row,const char*label,int v){char buf[40],num[10];scopy(buf,label);num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);draw_num_line(3,"NIVEL ",level);
 draw_num_line(4,"CHAVES ",deposits);draw_num_line(5,"RECORD ",hi_score);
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
static void level_cleared(void){add_score(300+lives*50);level++;
 if(lives<5)lives++;game_state=4;state_timer=50;draw_level_msg();sfx_fanfare();}
static int overlap(int x1,int y1,int w1,int h1,int x2,int y2,int w2,int h2){
 if(x1+w1<=x2||x2+w2<=x1)return 0;
 if(y1+h1<=y2||y2+h2<=y1)return 0;return 1;}
static int die(void){deaths++;lives--;hud_dirty=1;
 if(carrying&&carry_idx>=0)key_taken[carry_idx]=0;
 carrying=0;carry_idx=-1;
 if(lives<=0){game_over();return 1;}
 px=14;py=168-BERT_H;vy=0;camx=0;on_ground=1;invuln=90;
 set_msg(3,60);draw_scene();sfx_bad();return 0;}
static void step_game(int input,int fire_held){
 int dx=0,ox,oy,ocam,i,jump_now;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(invuln>0)invuln--;
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 ox=px;oy=py;ocam=camx;
 if(input&MOVE_LEFT){dx=-2;facing=-1;}
 if(input&MOVE_RIGHT){dx=2;facing=1;}
 px+=dx;if(px<0)px=0;if(px>WORLD_W-BERT_W)px=WORLD_W-BERT_W;
 jump_now=fire_held;
 if(input&MOVE_UP)jump_now=1;
 if(jump_now&&!jump_held_prev&&on_ground){vy=-8;on_ground=0;jumps++;shot_sfx(96);}
 jump_held_prev=jump_now;
 if(!on_ground||dx!=0){int feet_old=py+BERT_H;
  vy+=1;if(vy>7)vy=7;py+=vy;on_ground=0;
  if(vy>=0)for(i=0;i<NPLAT;i++){
   if(px+BERT_W>plat_x[i]&&px<plat_x[i]+plat_w[i]
      &&feet_old<=plat_y[i]+1&&py+BERT_H>=plat_y[i]){
    py=plat_y[i]-BERT_H;vy=0;on_ground=1;break;}}}
 if(py>186){if(die())return;ox=px;oy=py;ocam=camx;}
 skull_tick++;
 if(skull_tick>=(level>=3?1:2)){skull_tick=0;
  for(i=0;i<NSKULL;i++){skull_x[i]+=skull_vx[i];
   if(skull_x[i]<=skull_lo[i]||skull_x[i]>=skull_hi[i])skull_vx[i]=-skull_vx[i];}}
 camx=px-59;if(camx<0)camx=0;if(camx>WORLD_W-128)camx=WORLD_W-128;
 if(!carrying){for(i=0;i<NKEYS;i++){
   if(!key_taken[i]&&overlap(px,py,BERT_W,BERT_H,key_home_x[i],key_home_y[i],10,8)){
    key_taken[i]=1;carrying=1;carry_idx=i;pickups++;add_score(50);
    set_msg(keys_done==2?4:1,90);sfx_ok();draw_scene();
    ox=px;oy=py;ocam=camx;break;}}}
 else if(px<26&&py+BERT_H>=168){
  carrying=0;carry_idx=-1;keys_done++;deposits++;add_score(200);hud_dirty=1;
  if(keys_done>=NKEYS){level_cleared();return;}
  set_msg(2,90);sfx_enc();}
 if(invuln<=0){
  for(i=0;i<weed_count;i++)
   if(overlap(px,py,BERT_W,BERT_H,weed_x[i],weed_y[i],8,8)){
    if(die())return;ox=px;oy=py;ocam=camx;break;}
  if(game_state==2&&invuln<=0)
   for(i=0;i<NSKULL;i++)
    if(overlap(px,py,BERT_W,BERT_H,skull_x[i],skull_y[i],10,10)){
     if(die())return;ox=px;oy=py;ocam=camx;break;}}
 if(camx!=ocam)draw_scene();
 else if(ox!=px||oy!=py||(frame_no&7)==0){
  rect(ox-camx,oy,BERT_W+4,BERT_H,C_BG);
  draw_platforms();draw_keys();draw_weeds();draw_skulls();draw_bert();}
 else draw_skulls();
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
 level=1;score=0;hi_score=0;lives=3;
 deaths=0;jumps=0;pickups=0;deposits=0;games=0;
 paused=0;frame_no=0;state_timer=0;invuln=0;
 hud_dirty=0;sound_timer=0;msg_code=0;msg_drawn=-1;msg_timer=0;
 jump_held_prev=0;weed_count=3;skull_tick=0;rng_state=0xACE1U;
 for(i=0;i<NKEYS;i++)key_taken[i]=0;
 for(i=0;i<NSKULL;i++){skull_x[i]=0;skull_y[i]=0;skull_vx[i]=1;skull_lo[i]=0;skull_hi[i]=0;}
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
 for(;;){int input,fire_held,back;
  poll_input();input=read_input();
  fire_held=control_joystick_mode?input_fire_joy:input_fire_key;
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
   }else if(!paused)step_game(input,fire_held);
  }
  frame_wait();}
 return 0;}
