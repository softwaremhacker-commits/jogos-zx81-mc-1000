/*
 * SPACE PANIC ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas: ha edicao
 * ZX81 confirmada em descricao publica - Panic, listagem
 * da revista MicroHobby n. 23 (setembro de 1985), depois
 * adaptada com caracteres redefinidos como Panic HR
 * (ZX81 16K, catalogo publico), implementacao do classico
 * de cavar buracos para os trabalhadores mutantes cairem
 * e bater neles ate cairem e morrerem. O classico e o
 * arcade Space Panic (Universal, 1980): plataformas e
 * escadas, cavar buracos, prender os alienigenas e bater
 * com a pa para derruba-los; os mais fortes precisam cair
 * mais andares, com buracos alinhados; quem escapa fica
 * mais forte; oxigenio limitado. Nenhuma ROM foi baixada
 * e nenhum codigo, desenho ou som do original foi
 * copiado; desenhos e sons sao originais, feitos para o
 * MC-1000. Adaptacoes no README.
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
#define C_SHIELDC    3
#define C_PLAYER  0
#define C_BIRD   1
#define C_MOTHER    0
#define C_SHOT    1
#define C_BOMB   3
#define C_FLOORLINE 3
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
#define C_FLOORLINE 0
#else
#define C_BG      2
#define C_TXT     1
#define C_SHIELDC    3
#define C_PLAYER  0
#define C_BIRD   1
#define C_MOTHER    1
#define C_SHOT    1
#define C_BOMB   3
#define BG_BYTE   0xAA
#define C_FLOORLINE 1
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
    if (scan_line(0xDF) & 0x02) {                      /* M = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0xFE) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xDF) & 0x20) input |= MOVE_DOWN;  /* 6 */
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
 * Cinco andares ligados por escadas (duas por vao). O
 * mineiro anda, sobe/desce escadas e usa a pa na casa a
 * frente: cava buraco no chao, tampa buraco vazio ou bate
 * no alienigena preso. Alienigena que pisa no buraco fica
 * preso por ~8 s; se escapar, tampa o buraco e fica mais
 * forte (forca 1..3, cor muda). Batido, cai: cada andar
 * caido conta um; buracos alinhados nos andares de baixo
 * fazem cair mais. Morre se cair andares >= forca, senao
 * pousa e volta a cacar. O chao do ultimo andar nao se
 * cava. Cair pelo proprio buraco e atalho seguro. Oxigenio
 * limitado por nivel. Pontos: 100 x andares da queda fatal
 * + 50 x (forca-1). 3 vidas, vida extra a cada 5000. */
#define MAX_A 6
#define FLOORS 5
#define COLS 16

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 nivel */
int level, lives, score, hi_score;
int px, py, prow, facing, pstate, ptarget;
int kills, deaths, completed, paused, digs, hits;
int aliens_alive, aliens_initial, oxygen, holes_dug;
int grace_timer, games, state_timer, frame_no;
int next_bonus_life;
unsigned char ax[MAX_A], ay[MAX_A], arow[MAX_A];
unsigned char aalive[MAX_A], astate[MAX_A];
unsigned char astrength[MAX_A], afall[MAX_A];
int atimer[MAX_A];
unsigned char hole[FLOORS * COLS];
static int hud_dirty, sound_timer, dig_cool;
static unsigned int rng_state;

static const unsigned char floor_y[FLOORS] = {44, 76, 108, 140, 172};
static const unsigned char ladder_col[4][2] = {
    {2, 13}, {5, 10}, {2, 13}, {5, 10}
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

static int count_aliens(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_A; i++)
        if (aalive[i])
            n++;
    aliens_alive = n;
    return n;
}

static int count_holes(void)
{
    int i, n = 0;
    for (i = 0; i < FLOORS * COLS; i++)
        if (hole[i])
            n++;
    holes_dug = n;
    return n;
}

static unsigned char alien_color(int i)
{
#ifdef MONO
    (void)i;
    return C_BIRD;
#else
    if (astrength[i] >= 3) return 3;       /* vermelho: forca 3 */
    if (astrength[i] == 2) return 0;       /* verde: forca 2 */
    return 1;                              /* amarelo: forca 1 */
#endif
}

static void draw_oxygen_bar(void)
{
    int w = oxygen / 90;                   /* 2700 -> 30 */
    if (w > 30) w = 30;
    if (w < 0) w = 0;
#ifdef SG6
    rect_el(34, 46, 16, 1, C_BG);
    rect_el(34, 46, w / 2, 1, C_TXT);
#else
    rect(84, 188, 32, 2, C_BG);
    rect(84, 188, w, 2, C_TXT);
#endif
}

static void draw_hud(void)
{
    char buf[40], num[10];
    count_aliens();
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
    mini_text(36, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(52, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "NIV ");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(64, 2, buf, C_TXT, 1);
    scopy(buf, "VD ");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(104, 2, buf, C_TXT, 1);
    draw_text_xy(52, 186, "O2", C_TXT, 1);
#endif
    draw_oxygen_bar();
    hud_dirty = 0;
}

/* cenario: chao de cada andar com buracos, escadas */
static void draw_floor_row(int r)
{
    int c;
    rect(0, floor_y[r], 128, 4, C_SHIELDC);
    rect(0, floor_y[r] + 4, 128, 1, C_FLOORLINE);
    for (c = 0; c < COLS; c++)
        if (hole[r * COLS + c])
            rect(c * 8, floor_y[r] - 1, 8, 7, C_BG);
}

static void draw_ladder(int gap, int k)
{
    int x = ladder_col[gap][k] * 8 + 2;
    int y0 = floor_y[gap], y1 = floor_y[gap + 1];
    int y;
    rect(x, y0, 1, y1 - y0, C_MOTHER);
    rect(x + 3, y0, 1, y1 - y0, C_MOTHER);
    for (y = y0 + 4; y < y1; y += 6)
        rect(x, y, 4, 1, C_MOTHER);
}

static void draw_scenery(void)
{
    int r, g, k;
    for (g = 0; g < 4; g++)
        for (k = 0; k < 2; k++)
            draw_ladder(g, k);
    for (r = 0; r < FLOORS; r++)
        draw_floor_row(r);
}

static void draw_player_at(int x, int y)
{
    int step = (frame_no >> 2) & 1;
    rect(x - 2, y - 13, 5, 4, C_TXT);          /* capacete */
    rect(x - 2, y - 9, 5, 6, C_PLAYER);        /* tronco */
    if (step) {
        rect(x - 3, y - 3, 3, 3, C_PLAYER);
        rect(x + 1, y - 3, 3, 3, C_PLAYER);
    } else {
        rect(x - 1, y - 3, 3, 3, C_PLAYER);
    }
    if (facing > 0) {                          /* pa a frente */
        rect(x + 3, y - 8, 4, 1, C_TXT);
        rect(x + 6, y - 7, 2, 3, C_TXT);
    } else {
        rect(x - 6, y - 8, 4, 1, C_TXT);
        rect(x - 7, y - 7, 2, 3, C_TXT);
    }
}

static void draw_alien_at(int i)
{
    int x = ax[i], y = ay[i];
    unsigned char c = alien_color(i);
    int wob = (frame_no >> 2) & 1;
    if (astate[i] == 1) {                      /* preso: so a cabeca */
        rect(x - 3, y - 6, 7, 6, c);
        rect(x - 2, y - 4, 2, 2, C_BG);
        rect(x + 1, y - 4, 2, 2, C_BG);
        rect(x - 5, y - 2, 2, 2, c);
        rect(x + 4, y - 2, 2, 2, c);
        return;
    }
    rect(x - 3, y - 13 + wob, 7, 5, c);        /* cabeca grande */
    rect(x - 2, y - 11 + wob, 2, 2, C_BG);
    rect(x + 1, y - 11 + wob, 2, 2, C_BG);
    rect(x - 2, y - 8 + wob, 5, 5, c);         /* corpo */
    rect(x - 5, y - 7 + wob, 2, 4, c);
    rect(x + 4, y - 7 + wob, 2, 4, c);
    rect(x - 3, y - 3, 3, 3, c);
    rect(x + 1, y - 3, 3, 3, c);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAX_A; i++)
        if (aalive[i])
            draw_alien_at(i);
    draw_player_at(px, py);
}

/* trecho de chao/escada dentro da area apagada (desenho
 * incremental: nada de redesenhar o andar inteiro) */
static void draw_floor_seg(int r, int x, int w)
{
    int c;
    rect(x, floor_y[r], w, 4, C_SHIELDC);
    rect(x, floor_y[r] + 4, w, 1, C_FLOORLINE);
    for (c = 0; c < COLS; c++)
        if (hole[r * COLS + c] && c * 8 + 8 > x && c * 8 < x + w)
            rect(c * 8, floor_y[r] - 1, 8, 7, C_BG);
}

static void draw_ladder_seg(int gap, int k, int y, int h)
{
    int x = ladder_col[gap][k] * 8 + 2;
    int ry;
    rect(x, y, 1, h, C_MOTHER);
    rect(x + 3, y, 1, h, C_MOTHER);
    for (ry = floor_y[gap] + 4; ry < floor_y[gap + 1]; ry += 6)
        if (ry >= y && ry < y + h)
            rect(x, ry, 4, 1, C_MOTHER);
}

/* apaga area e repoe cenario + entidades proximas */
static void erase_area(int x, int y, int w, int h)
{
    int r, g, k, i;
    rect(x, y, w, h, C_BG);
    for (g = 0; g < 4; g++)
        for (k = 0; k < 2; k++) {
            int lx = ladder_col[g][k] * 8 + 2;
            if (lx + 4 > x && lx < x + w
                && floor_y[g + 1] > y && floor_y[g] < y + h) {
                int y0 = y > floor_y[g] ? y : floor_y[g];
                int y1 = y + h < floor_y[g + 1]
                    ? y + h : floor_y[g + 1];
                draw_ladder_seg(g, k, y0, y1 - y0);
            }
        }
    for (r = 0; r < FLOORS; r++)
        if (floor_y[r] + 5 > y && floor_y[r] - 1 < y + h)
            draw_floor_seg(r, x, w);
    for (i = 0; i < MAX_A; i++)
        if (aalive[i] && ax[i] - x > -12 && ax[i] - x < w + 12
            && ay[i] - y > -18 && ay[i] - y < h + 18)
            draw_alien_at(i);
    if (px - x > -12 && px - x < w + 12
        && py - y > -18 && py - y < h + 18)
        draw_player_at(px, py);
}

static void draw_scene(void)
{
    clear_screen();
    draw_scenery();
    draw_hud();
    draw_entities();
}

static void load_level(void)
{
    int i;
    for (i = 0; i < FLOORS * COLS; i++)
        hole[i] = 0;
    aliens_initial = 2 + level;
    if (aliens_initial > MAX_A) aliens_initial = MAX_A;
    for (i = 0; i < MAX_A; i++) {
        aalive[i] = 0;
        astate[i] = 0;
        afall[i] = 0;
        atimer[i] = 0;
        astrength[i] = 1;
    }
    for (i = 0; i < aliens_initial; i++) {
        aalive[i] = 1;
        arow[i] = (unsigned char)(i % 3);      /* andares de cima */
        ax[i] = (unsigned char)(84 + (i % 2) * 28 - (i / 2) * 16);
        ay[i] = floor_y[arow[i]];
        astrength[i] = 1;
        if (level >= 2 && i == aliens_initial - 1)
            astrength[i] = 2;
        if (level >= 4 && i == 0)
            astrength[i] = 3;
        if (level >= 3 && i == 1)
            astrength[i] = 2;
    }
    px = 24;
    prow = FLOORS - 1;
    py = floor_y[prow];
    facing = 1;
    pstate = 0;
    ptarget = prow;
    oxygen = 2700;
    grace_timer = 30;
    dig_cool = 0;
    frame_no = 0;
    paused = 0;
    hud_dirty = 1;
    count_aliens();
    count_holes();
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
    digs = 0;
    hits = 0;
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
#ifdef SG6
    draw_small_centered(1, "SPACE PANIC");
#else
    draw_line(0, "SPACE", C_TXT);
    draw_line(1, "PANIC", C_TXT);
#endif
    for (i = 0; i < FLOORS * COLS; i++)
        hole[i] = 0;
    hole[2 * COLS + 8] = 1;
    draw_scenery();
    /* alienigena preso e mineiro com a pa, de enfeite */
    aalive[0] = 1; astate[0] = 1; astrength[0] = 1;
    ax[0] = 8 * 8 + 4; ay[0] = floor_y[2];
    draw_alien_at(0);
    aalive[0] = 0;
    aalive[1] = 1; astate[1] = 0; astrength[1] = 3;
    ax[1] = 104; ay[1] = floor_y[1];
    draw_alien_at(1);
    aalive[1] = 0;
    px = 56; py = floor_y[2]; facing = 1;
    draw_player_at(px, py);
#ifdef SG6
    draw_small_centered(37, "H AJUDA M/FOGO");
#else
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(179, buf);
    draw_small_centered(186, "H AJUDA M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "O P MOVE");
    draw_small_centered(18, "I Q ESCADA");
    draw_small_centered(24, "M CAVA/BATE");
    draw_small_centered(30, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "O P OU 5 8 MOVE");
    draw_small_centered(54, "I Q OU 7 6: ESCADAS");
    draw_small_centered(68, "M/FOGO: PA NA CASA A FRENTE");
    draw_small_centered(82, "CAVA, TAMPA OU BATE NO PRESO");
    draw_small_centered(96, "PRESO ESCAPA E FICA FORTE");
    draw_small_centered(110, "FORTE CAI MAIS ANDARES");
    draw_small_centered(124, "ALINHE OS BURACOS");
    draw_small_centered(138, "ULTIMO CHAO NAO SE CAVA");
    draw_small_centered(152, "OLHO NO OXIGENIO");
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
    scat(buf, " MORTOS ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_level_msg(void)
{
    clear_screen();
    draw_line(1, "NIVEL LIMPO!", C_TXT);
    draw_num_line(3, "NIVEL ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void level_cleared(void)
{
    completed++;
    level++;
    game_state = 4;
    state_timer = 50;
    draw_level_msg();
    sfx_fanfare();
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
    load_level();
}

static int is_ladder_col(int gap, int col)
{
    if (ladder_col[gap][0] == col) return 1;
    if (ladder_col[gap][1] == col) return 1;
    return 0;
}

/* pa na casa a frente: bate, tampa ou cava */
static void use_shovel(void)
{
    int col = px / 8 + facing;
    int i;
    if (dig_cool > 0 || pstate != 0)
        return;
    if (col < 0 || col >= COLS)
        return;
    dig_cool = 8;
    for (i = 0; i < MAX_A; i++) {
        if (aalive[i] && astate[i] == 1 && arow[i] == prow
            && ax[i] / 8 == col) {
            hits++;
            hole[prow * COLS + col] = 0;   /* buraco fecha na queda */
            astate[i] = 2;                 /* caindo */
            afall[i] = 0;
            count_holes();
            shot_sfx(160);
            erase_area(col * 8 - 2, floor_y[prow] - 16, 12, 24);
            return;
        }
    }
    if (hole[prow * COLS + col]) {
        hole[prow * COLS + col] = 0;
        count_holes();
        shot_sfx(320);
        erase_area(col * 8 - 2, floor_y[prow] - 8, 12, 16);
        return;
    }
    if (prow >= FLOORS - 1) {              /* ultimo chao nao cava */
        shot_sfx(500);
        return;
    }
    if (is_ladder_col(prow, col)) {        /* nem onde a escada desce */
        shot_sfx(500);
        return;
    }
    hole[prow * COLS + col] = 1;
    digs++;
    count_holes();
    shot_sfx(240);
    erase_area(col * 8 - 2, floor_y[prow] - 8, 12, 16);
}

static void kill_alien(int i, int depth)
{
    int pts = 100 * depth + 50 * (astrength[i] - 1);
    aalive[i] = 0;
    kills++;
    erase_area(ax[i] - 8, ay[i] - 16, 17, 24);
    add_score(pts);
    sfx_enc();
    if (count_aliens() == 0)
        level_cleared();
}

static void step_player(int input, int fire_edge)
{
    int ox = px, oy = py;
    if (pstate == 1) {                     /* escada ou queda */
        if (py < floor_y[ptarget]) py += 2;
        else if (py > floor_y[ptarget]) py -= 2;
        if (py == floor_y[ptarget]) {
            prow = ptarget;
            pstate = 0;
        }
        erase_area(ox - 9, oy - 16, 19, 20);
        return;
    }
    if (input & MOVE_LEFT) {
        facing = -1;
        px -= 1;
    }
    if (input & MOVE_RIGHT) {
        facing = 1;
        px += 1;
    }
    if (px < 6) px = 6;
    if (px > 121) px = 121;
    if ((input & MOVE_UP) && prow > 0
        && is_ladder_col(prow - 1, px / 8)) {
        px = (px / 8) * 8 + 4;
        ptarget = prow - 1;
        pstate = 1;
    } else if ((input & MOVE_DOWN) && prow < FLOORS - 1
               && is_ladder_col(prow, px / 8)) {
        px = (px / 8) * 8 + 4;
        ptarget = prow + 1;
        pstate = 1;
    }
    if (pstate == 0 && prow < FLOORS - 1
        && hole[prow * COLS + px / 8]) {
        ptarget = prow + 1;                /* cai pelo buraco */
        pstate = 1;
        shot_sfx(200);
    }
    if (px != ox || pstate == 1)
        erase_area(ox - 9, oy - 16, 19, 24);
    if (fire_edge)
        use_shovel();
}

static void step_aliens(void)
{
    int i;
    for (i = 0; i < MAX_A; i++) {
        int ox, oy, target, gap, k, best, d;
        if (!aalive[i] || game_state != 2)
            continue;
        ox = ax[i];
        oy = ay[i];
        if (astate[i] == 1) {              /* preso no buraco */
            if (--atimer[i] <= 0) {
                hole[arow[i] * COLS + ax[i] / 8] = 0;
                count_holes();
                if (astrength[i] < 3)
                    astrength[i]++;        /* escapa mais forte */
                astate[i] = 0;
                ay[i] = floor_y[arow[i]];
                shot_sfx(420);
                erase_area(ox - 8, oy - 16, 17, 24);
            }
            continue;
        }
        if (astate[i] == 2) {              /* caindo apos a pancada */
            ay[i] += 3;
            if (ay[i] >= floor_y[arow[i] + 1]) {
                int nr = arow[i] + 1;
                afall[i]++;
                if (nr < FLOORS - 1 && hole[nr * COLS + ax[i] / 8]) {
                    arow[i] = (unsigned char)nr;  /* segue caindo */
                    ay[i] = floor_y[nr];
                } else {
                    arow[i] = (unsigned char)nr;
                    ay[i] = floor_y[nr];
                    if (afall[i] >= astrength[i]) {
                        kill_alien(i, afall[i]);
                        continue;
                    }
                    astate[i] = 0;         /* pousou e sobreviveu */
                    shot_sfx(380);
                }
            }
            erase_area(ox - 8, oy - 16, 17, 20);
            continue;
        }
        if (grace_timer > 0)
            continue;
        /* cacando: mesmo andar vai ao mineiro; senao, a escada */
        if (arow[i] == prow) {
            target = px;
        } else {
            gap = arow[i] < prow ? arow[i] : arow[i] - 1;
            best = ladder_col[gap][0] * 8 + 4;
            d = best - ax[i];
            if (d < 0) d = -d;
            for (k = 1; k < 2; k++) {
                int cand = ladder_col[gap][k] * 8 + 4;
                int dd = cand - ax[i];
                if (dd < 0) dd = -dd;
                if (dd < d) {
                    d = dd;
                    best = cand;
                }
            }
            target = best;
            if (ax[i] == target) {         /* na escada: sobe/desce */
                astate[i] = 3;
                afall[i] = (unsigned char)
                    (arow[i] < prow ? arow[i] + 1 : arow[i] - 1);
            }
        }
        if (astate[i] == 3) {              /* na escada */
            int ty = floor_y[afall[i]];
            if (ay[i] < ty) ay[i] += 1;
            else if (ay[i] > ty) ay[i] -= 1;
            if (ay[i] == ty) {
                arow[i] = afall[i];
                astate[i] = 0;
            }
            erase_area(ox - 8, oy - 16, 17, 24);
            continue;
        }
        if (((frame_no + i) & 1) == 0 || level >= 3) {
            if (ax[i] < target) ax[i]++;
            else if (ax[i] > target) ax[i]--;
        }
        if (arow[i] < FLOORS - 1
            && hole[arow[i] * COLS + ax[i] / 8]) {
            ax[i] = (unsigned char)((ax[i] / 8) * 8 + 4);
            astate[i] = 1;                 /* caiu no buraco */
            atimer[i] = 240;
            ay[i] = floor_y[arow[i]];
            shot_sfx(120);
        }
        if (ox != ax[i] || oy != ay[i] || (frame_no & 7) == 0)
            erase_area(ox - 8, oy - 16, 17, 24);
        if (aalive[i] && astate[i] == 0 && arow[i] == prow
            && pstate == 0
            && ax[i] - px > -7 && ax[i] - px < 7) {
            die_player();
            return;
        }
    }
}

static void step_game(int input, int fire_edge)
{
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (dig_cool > 0)
        dig_cool--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (--oxygen <= 0) {
        oxygen = 0;
        die_player();
        return;
    }
    step_player(input, fire_edge);
    step_aliens();
    if (game_state != 2)
        return;
    if ((frame_no % 15) == 0)
        draw_oxygen_bar();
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
    px = 24; py = floor_y[FLOORS - 1]; prow = FLOORS - 1;
    facing = 1; pstate = 0; ptarget = prow;
    kills = 0; deaths = 0; completed = 0; digs = 0; hits = 0;
    aliens_alive = 0; aliens_initial = 0; oxygen = 2700;
    holes_dug = 0;
    grace_timer = 0;
    next_bonus_life = 5000;
    paused = 0; games = 0; state_timer = 0; frame_no = 0;
    hud_dirty = 0; sound_timer = 0; dig_cool = 0;
    for (i = 0; i < MAX_A; i++) {
        ax[i] = 0; ay[i] = 0; arow[i] = 0; aalive[i] = 0;
        astate[i] = 0; astrength[i] = 1; afall[i] = 0;
        atimer[i] = 0;
    }
    for (i = 0; i < FLOORS * COLS; i++)
        hole[i] = 0;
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
